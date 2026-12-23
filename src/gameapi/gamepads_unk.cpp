// gameapi/gamepads_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "gameapi_types.h"
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0059ef50
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

extern VARIPTR superbuffer_end;

extern VARIPTR permbuffer_end;

extern VARIPTR permbuffer_base;

extern VARIPTR permbuffer_ptr;

// GLOBAL: LEGOBATMAN 0x00a958b8
extern u32 g_unk00a958b8;
// GLOBAL: LEGOBATMAN 0x00a958c0
extern u32 g_unk00a958c0;
extern i32 g_unk00935480;

// FUNCTION: LEGOBATMAN 0x0059ef70
u32 FUN_0059ef70(void) { return g_unk00a958c0 - g_unk00a958b8; }

// FUNCTION: LEGOBATMAN 0x0059ef80
i32 FUN_0059ef80(void) { return g_unk00935480; }

// from saga-pc legoapi/buffers.cpp
// FUNCTION: LEGOBATMAN 0x0059ef90
void StartPerm(void) {
  permbuffer_ptr.addr = permbuffer_base.addr;
  permbuffer_end.addr = superbuffer_end.addr;
}

extern VARIPTR permbuffer_ptr;
extern i32 permbuffer_size;
extern VARIPTR characterbuffer_ptr;
extern VARIPTR characterbuffer_base;
extern VARIPTR characterbuffer_end;
extern VARIPTR superbuffer_ptr;
extern VARIPTR superbuffer_base;
extern u32 g_wi0_start;
extern u32 g_wi0_giz;
extern u32 g_wi0_end;
extern u32 g_wi1_start;
extern u32 g_wi1_giz;
extern u32 g_wi1_end;
extern VARIPTR editbuffer_end;
extern i32 CHARACTERBUFFERSIZE;
extern i32 EDITBUFFERENDSIZE;

// FUNCTION: LEGOBATMAN 0x0059efb0
void EndPerm(void) {
  u32 aligned = (permbuffer_ptr.addr + 3U) & ~3U;
  u32 world_start;
  u32 world_mid;

  permbuffer_end.addr = aligned;
  permbuffer_size = (i32)(aligned - permbuffer_base.addr);

  characterbuffer_ptr.addr = aligned;
  characterbuffer_base.addr = aligned;
  world_start = aligned + (u32)CHARACTERBUFFERSIZE;
  characterbuffer_end.addr = world_start;
  superbuffer_ptr.addr = world_start;
  superbuffer_base.addr = world_start;

  world_mid = world_start + ((superbuffer_end.addr - world_start) >> 1);
  g_wi0_giz = world_start;
  g_wi0_start = world_start;
  g_wi0_end = world_mid;
  g_wi1_giz = world_mid;
  g_wi1_start = world_mid;
  g_wi1_end = superbuffer_end.addr;
  editbuffer_end.addr = superbuffer_end.addr - (u32)EDITBUFFERENDSIZE;
}
// GLOBAL: LEGOBATMAN 0x00ab3ae8
extern u32 g_unk00ab3ae8;
// GLOBAL: LEGOBATMAN 0x00ab3aec
extern u32 g_unk00ab3aec;
// GLOBAL: LEGOBATMAN 0x00ab3af0
extern u32 g_unk00ab3af0;
// GLOBAL: LEGOBATMAN 0x00ab8eb0
extern u32 g_unk00ab8eb0;
// GLOBAL: LEGOBATMAN 0x00ab8eb4
extern u32 g_unk00ab8eb4;
// GLOBAL: LEGOBATMAN 0x00ab8eb8
extern u32 g_unk00ab8eb8;

// FUNCTION: LEGOBATMAN 0x0059f030
void SetupWorldBuffers(i32 size, i32 mode) {
  if (size <= 0x100000) {
    size = 0x100000;
  }
  u32 end = size + g_unk00a958b8;
  g_unk00a958c0 = end;
  g_unk00ab3ae8 = end;
  g_unk00ab3aec = end;
  if (mode == 1) {
    g_unk00ab8eb4 = g_unk00ab8eb0 = g_unk00ab3af0 = g_unk00ab8eb8;
  } else {
    g_unk00ab8eb4 = g_unk00ab8eb0 = g_unk00ab3af0 =
        ((g_unk00ab8eb8 - end) >> 1) + end;
  }
}

struct Unk5a0300Info {
  char pad0[0x24];
  char *p24;
};
struct Unk5a0300Obj {
  char pad0[0x54];
  Unk5a0300Info *info;
};
struct GAMEAUDIO;
struct WORLDINFO_s;
typedef struct WORLDINFO_s WORLDINFO;
extern WORLDINFO *WORLD;
extern GAMEAUDIO *GameAudio;
void PlaySfxById(i32 sfx_id, nuvec_s *position);
void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32);

extern u16 g_unk009364b8;
extern i32 g_unk009604ac;
u32 AnimFlags(void *model, i32 animation);

struct UnkCharSysView {
  char pad0[0xc];
  i32 f0c;
  i32 f10;
  char pad14[0x14];
  i32 f28;
  i32 f2c;
  i32 f30;
};
extern "C" void *FUN_0073cb80(void *p, int v, u32 n);
extern i32 g_unk009629c4;
extern i32 g_unk00aca34c;
extern i32 g_unk00935480;
extern u32 g_unk00a958bc;
extern UnkCharSysView *apicharsys;

// FUNCTION: LEGOBATMAN 0x0059f0a0
i32 FUN_0059f0a0(i32 force) {
  if (force == 0 && g_unk009629c4 != -1 && g_unk009629c4 == g_unk00aca34c) {
    return 0;
  }
  i32 size = g_unk00935480;
  u32 base = g_unk00a958b8;
  g_unk00a958bc = base;
  if (size <= 0x100000) {
    size = 0x100000;
  }
  u32 end = size + base;
  u32 mid = ((g_unk00ab8eb8 - end) >> 1) + end;
  g_unk00a958c0 = end;
  g_unk00ab3ae8 = end;
  g_unk00ab3aec = end;
  g_unk00ab3af0 = mid;
  g_unk00ab8eb0 = mid;
  g_unk00ab8eb4 = mid;
  FUN_0073cb80((void *)base, 0, end - base);
  apicharsys->f10 = apicharsys->f0c;
  apicharsys->f30 = apicharsys->f28;
  apicharsys->f2c = apicharsys->f30;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005a0200
void FUN_005a0200(char *obj) {
  u8 player = *(u8 *)(obj + 0x24c);
  i32 mask;
  if (player == 0 || player == 1) {
    mask = 1 << player;
  } else {
    mask = 0;
  }
  if (*(i32 *)(obj + 0x1158) != 0 && *(u16 *)(obj + 0x15b0) == g_unk009364b8)
    mask = 0;
  if ((f64)qrand() * 1.5259021893143654e-05 > 0.5)
    mask = 0;
  if (g_unk009604ac != -1 && *(char *)(obj + 0x9db) == g_unk009604ac &&
      (AnimFlags(*(void **)(obj + 0x50), *(i16 *)(obj + 0x9d0)) & 0x1000000)) {
    GameAudio_PlaySfxById(*(i16 *)((char *)GameAudio + 0xe6),
                          (nuvec_s *)(obj + 0x80), mask, 0);
    return;
  }
  u16 id = *(u16 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x1b2);
  if (id != 0xffff) {
    GameAudio_PlaySfxById((i16)id, (nuvec_s *)(obj + 0x80), mask, 0);
  } else {
    GameAudio_PlaySfxById(*(i16 *)((char *)GameAudio + 0xe0),
                          (nuvec_s *)(obj + 0x80), mask, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x005a0300
void FUN_005a0300(i32 sfx_id, char *obj, nuvec_s *position, i32 unused) {
  u8 player = *(u8 *)(obj + 0x24c);
  u32 mask = 0;
  if (player == 0xff) {
    if ((*(u8 **)((char *)WORLD + 0x2ad8))[*(i16 *)(obj + 0x15b6)] == 0) {
      return;
    }
  }
  if (*(u8 *)(obj + 0x1fc) & 0x80) {
    mask = 1 << player;
  }
  if (sfx_id != -1) {
    if (position == 0) {
      position = (nuvec_s *)(obj + 0x80);
    }
    PlaySfxById(sfx_id, position);
    return;
  }
  i16 s = *(i16 *)(((Unk5a0300Obj *)obj)->info->p24 + 0x1b0);
  if (s != -1) {
    GameAudio_PlaySfxById(s, (nuvec_s *)(obj + 0x80), mask, 1);
    return;
  }
  PlaySfxById(*(i16 *)((char *)GameAudio + 0xb2), (nuvec_s *)(obj + 0x80));
}

// FUNCTION: LEGOBATMAN 0x005a1650
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005a2970
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005a2a10
static f32 NuCosApprox(i32 angle);

typedef struct nupad_s nupad_s;

typedef struct GAMEPAD_s {
  nupad_s *pad;
  u8 pad4[0x26 - 4];
  u16 input_angle; // 0x26
} GAMEPAD_s;

struct GruntCharacterData_s;

typedef struct GameObject_s {
  unsigned char pad0[0x54];
  GruntCharacterData_s *character; // 0x54
  unsigned char pad58[0x80 - 0x58];
  nuvec_s pos80; // 0x80
  unsigned char pad8c[0x19c - 0x8c];
  nuvec_s lower_position; // 0x19c
  unsigned char pad1a8[0x1fc - 0x1a8];
  u8 flags_low; // 0x1fc
  unsigned char pad1fd[0x252 - 0x1fd];
  u8 is_underwater;    // 0x252
  u8 intersects_water; // 0x253
  u8 b254;             // 0x254
  unsigned char pad255[0x257 - 0x255];
  u8 b257; // 0x257
  unsigned char pad258[0x871 - 0x258];
  char sock_id; // 0x871
  unsigned char pad872[0x896 - 0x872];
  u16 yrot; // 0x896
  unsigned char pad898[0x9db - 0x898];
  char b9db; // 0x9db
  unsigned char pad9dc[0x112c - 0x9dc];
  GAMEPAD_s *pad_gamepad; // 0x112c
  unsigned char pad1130[0x140c - 0x1130];
  u32 flags140c; // 0x140c
  unsigned char pad1410[0x1414 - 0x1410];
  u32 flags1414; // 0x1414
} GameObject_s;

void NuSoundAddRumble(nupad_s *pad, f32 duration, i32 amount, f32 unk,
                      f32 strength);

// GLOBAL: LEGOBATMAN 0x00a95fec
extern f32 DEFAULTFPS;

// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];

void PlaySfxById(i32 sfx_id, nuvec_s *position);

// GLOBAL: LEGOBATMAN 0x009e7bd8
extern nuvec_s nusound_special_positions[3];

struct GAMEAUDIO {
  i32 (*override_footstep_fn)(GameObject_s *, i32);
  i32 (*check_reverb_fn)(void);
  i16 sfx_ids[201];
};

// GLOBAL: LEGOBATMAN 0x00a95908
extern GAMEAUDIO GameAudio_Default;
// GLOBAL: LEGOBATMAN 0x0095ed94
extern GAMEAUDIO *GameAudio;

typedef struct APIOBJECT_s {
  u8 pad0[0x1fc];
  u8 flags_low; // 0x1fc
  u8 pad1fd[0x24c - 0x1fd];
  i8 player_index; // 0x24c
} APIOBJECT;

// FUNCTION: LEGOBATMAN 0x0059f160
i32 GameAudio_GetPlrSfxBits(void *object_ptr) {
  APIOBJECT *object = (APIOBJECT *)object_ptr;
  if (object != 0 && (object->flags_low & 0x80)) {
    return 1 << object->player_index;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0059f190
void GameAudio_Reset() {
  GameAudio = &GameAudio_Default;
  memset(&GameAudio_Default, 0, sizeof(GameAudio_Default));
  for (i32 i = 0; i < 201; ++i) {
    GameAudio_Default.sfx_ids[i] = -1;
  }
}

// FUNCTION: LEGOBATMAN 0x0059f1d0
void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32) {
  if (flags != 0) {
    if (flags == 1 || flags == 3) {
      nusound_special_positions[1] = *position;
      PlaySfxById(sfx_id, &nusound_special_positions[1]);
    }
    if (flags == 2 || flags == 3) {
      nusound_special_positions[2] = *position;
      PlaySfxById(sfx_id, &nusound_special_positions[2]);
    }
  } else {
    PlaySfxById(sfx_id, position);
  }
}

typedef struct GAMECAMERA_s {
  u32 pad0[0xb8 / 4];
  f32 render_mtx[16]; // 0xb8
  u32 padf8[(0x194 - 0xf8) / 4];
  nuvec_s shake_offset;    // 0x194
  nuvec_s shake_direction; // 0x1a0
  nuvec_s shake_target;    // 0x1ac
  u32 pad1b8[(0x1d0 - 0x1b8) / 4];
  f32 shake_amplitude;     // 0x1d0
  f32 shake_target_amount; // 0x1d4
  f32 shake_time;          // 0x1d8
  f32 shake_speed;         // 0x1dc
  u32 pad1e0[(0x1fc - 0x1e0) / 4];
  i32 input_yaw; // 0x1fc
} GAMECAMERA_s;

// GLOBAL: LEGOBATMAN 0x0095f624
extern GAMECAMERA_s *GameCam;

// from saga legoapi/audio/sfx.cpp
// FUNCTION: LEGOBATMAN 0x0059f260
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume) {
  if ((u32)sfx <= 200) {
    GameAudio_PlaySfxById(GameAudio->sfx_ids[sfx], position, flags, volume);
  }
}

void PlaySfxByIdAndSetVolume(i32 sfx_id, nuvec_s *position, f32 volume);

// FUNCTION: LEGOBATMAN 0x0059f280
void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume) {
  if ((u32)sfx <= 200) {
    PlaySfxByIdAndSetVolume(GameAudio->sfx_ids[sfx], position, volume);
  }
}

// FUNCTION: LEGOBATMAN 0x0059f2b0
i32 GameAudio_GetSfxId(i32 sfx) {
  if ((u32)sfx <= 200) {
    return GameAudio->sfx_ids[sfx];
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0059f2d0
void AddSfxIdUnique0059f2d0(i32 sfx, i32 *list, i32 *count, i32 max) {
  i32 id;
  i32 i;
  if (sfx > -1 && list != 0 && count != 0 && *count < max) {
    id = GameAudio_GetSfxId(sfx);
    if (id != -1) {
      for (i = 0; i < *count; i++) {
        if (list[i] == id)
          return;
      }
      list[*count] = id;
      (*count)++;
    }
  }
}

// GLOBAL: LEGOBATMAN 0x0095ed74
extern f32 sticky_attack_timeout[2];

// FUNCTION: LEGOBATMAN 0x0059f320
void GameAudio_SetActionMusicTimes(f32 initial_delay, f32 hold_time) {
  sticky_attack_timeout[0] = initial_delay;
  sticky_attack_timeout[1] = hold_time;
}

// FUNCTION: LEGOBATMAN 0x0059f340
void legoSetMusicVolume(float v) { music_man.SetClassVolume(0x23, v); }

// FUNCTION: LEGOBATMAN 0x0059f360
void legoSetCutVolume(float v) { music_man.SetClassVolume(0x10, v); }

typedef struct OPTIONSSAVE_s {
  u8 pad0[4];
  u8 b4; // 0x04
  u8 b5; // 0x05
  u8 b6; // 0x06
  u8 b7; // 0x07
} OPTIONSSAVE_s;

// FUNCTION: LEGOBATMAN 0x0059f380
f32 GameGetMusicVolume(OPTIONSSAVE_s *options) {
  f32 volume = (f32)options->b5 / 10.0f;
  return volume * ((f32)options->b6 / 10.0f);
}

struct LEVELSFXENTRY_s {
  nuvec_s position; // 0x00
  i16 id;           // 0x0c
  u8 references;    // 0x0e
  u8 pad0f;
};

struct LEVELDATA_s {
  u8 pad0[0x64];
  u32 flags; // 0x64
  u8 pad68[0xa0 - 0x68];
  i16 ambient_sfx; // 0xa0
};

typedef struct WORLDINFO_s {
  u8 pad0[0x12c];
  LEVELDATA_s *current_level; // 0x12c
  u8 pad130[0x29cc - 0x130];
  struct SOCKSYS_s *sock_sys; // 0x29cc
  u8 pad29d0[0x4824 - 0x29d0];
  LEVELSFXENTRY_s level_sfx[64]; // 0x4824
  i32 level_sfx_count;           // 0x4c24
  u8 pad4c28[0x51ec - 0x4c28];
  struct TECHNO_s *technos; // 0x51ec
  i32 ntechnos;             // 0x51f0
} WORLDINFO;

// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO *WORLD;
// GLOBAL: LEGOBATMAN 0x00aca8a8
extern LEVELDATA_s *g_unk00aca8a8;

// FUNCTION: LEGOBATMAN 0x0059f3c0
f32 SetMusicVolumeFromOptions0059f3c0(OPTIONSSAVE_s *options) {
  f32 volume = GameGetMusicVolume(options);
  if (options->b7 == 0 && WORLD->current_level == g_unk00aca8a8)
    volume = 0.0f;
  legoSetMusicVolume(volume);
  return volume;
}

void SetSfxVolume00558ea0(f32 volume);

// FUNCTION: LEGOBATMAN 0x0059f430
f32 SetSfxVolumeFromOptions0059f430(OPTIONSSAVE_s *options) {
  f32 volume = (f32)options->b4 / 10.0f;
  volume = volume * ((f32)options->b6 / 10.0f);
  SetSfxVolume00558ea0(volume);
  legoSetCutVolume(options->b6 * 0.85f / 10.0f);
  return volume;
}

// FUNCTION: LEGOBATMAN 0x0059f4b0
void ResetLevSfx(WORLDINFO_s *world) {
  for (i32 i = 0; i < 0x40; i++) {
    world->level_sfx[i].id = -1;
  }
  world->level_sfx_count = 0;
}

// GLOBAL: LEGOBATMAN 0x00ad3b60
extern nuvec_s nuvec_zero;

i32 GetSfxId(const char *name);

// FUNCTION: LEGOBATMAN 0x0059f4e0
void AddLevSfx(WORLDINFO_s *world, nuvec_s *position, char *name, i32 sfx) {
  if (sfx == -1) {
    if (name == 0)
      return;
    sfx = GetSfxId(name);
    if (sfx == -1)
      return;
  }
  i32 index;
  for (index = 0; index < world->level_sfx_count; index++) {
    if (world->level_sfx[index].id == sfx)
      break;
  }
  if (index < world->level_sfx_count) {
    if (world->level_sfx[index].references < 0xff)
      world->level_sfx[index].references++;
    return;
  }
  if (world->level_sfx_count < 64) {
    if (position != 0)
      world->level_sfx[world->level_sfx_count].position = *position;
    else
      world->level_sfx[world->level_sfx_count].position = nuvec_zero;
    world->level_sfx[world->level_sfx_count].id = (i16)sfx;
    world->level_sfx[world->level_sfx_count].references = 1;
    world->level_sfx_count++;
  }
}

// GLOBAL: LEGOBATMAN 0x00a95da4
extern f32 chattersfxwait;
// GLOBAL: LEGOBATMAN 0x0095ed98
extern i32 last_chatter_sfx;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);

// FUNCTION: LEGOBATMAN 0x0059f5c0
void ChatterSfx(GameObject_s *g, i32 a, float b) {
  if (chattersfxwait <= 0.0f && ParticlesPerSecond(2.0f, FRAMETIME) > 0 &&
      g->b257 == 0 && g->b9db == -1) {
    if (a == last_chatter_sfx && b > 0.0f) {
      chattersfxwait = b;
      last_chatter_sfx = -1;
    } else {
      PlaySfxById(a, &g->pos80);
      i32 random = qrand();
      last_chatter_sfx = a;
      chattersfxwait = (f32)random * (1.0f / 65535.0f) * 2.0f + 3.0f;
    }
  }
}

void PlaySfx(char *name, nuvec_s *position);

// FUNCTION: LEGOBATMAN 0x0059f680
void LevChatterSfx(char *name, nuvec_s *position) {
  if (chattersfxwait <= 0.0f && qrand() < 0x400) {
    PlaySfx(name, position);
    i32 random = qrand();
    chattersfxwait = (f32)random * (1.0f / 65535.0f) * 2.0f + 3.0f;
  }
}

struct Unk59f6d0Char {
  u8 pad0[0x14c];
  u8 f14c;
  u8 pad14d[0x1a8 - 0x14d];
  i16 f1a8;
  u8 pad1aa[0x1c2 - 0x1aa];
  i16 f1c2;
};

struct Unk59f6d0Obj {
  u8 pad0[0x54];
  struct {
    u8 pad0[0x24];
    Unk59f6d0Char *chr;
  } *f54;
  u8 pad58[0x80 - 0x58];
  nuvec_s pos80;
  u8 pad8c[0x1fc - 0x8c];
  u8 f1fc;
  u8 pad1fd[0x24d - 0x1fd];
  u8 f24d;
  u8 pad24e[0x259 - 0x24e];
  u8 f259;
  u8 pad25a[0x9db - 0x25a];
  i8 f9db;
  u8 pad9dc[0x1228 - 0x9dc];
  f32 f1228;
};

extern f32 g_unk008510a4;
extern f32 g_unk00851120;
extern f32 g_unk0095ed9c;
extern i32 g_unk00960588;
extern i32 g_unk00aca580;
extern f32 GameTimeElapsed;
f32 SeekLinearF(f32 current, f32 target, f32 step);
void PlaySfxByIdAndSetVolumeAndPitch(i32 sfx_id, nuvec_s *position, f32 volume,
                                     f32 pitch);

// FUNCTION: LEGOBATMAN 0x0059f6d0
void EngineNoiseCode(Unk59f6d0Obj *obj, i32 flag, i32 amount) {
  if ((*(u32 *)((u8 *)WORLD->current_level + 0x64) & 0x4e0) == 0) {
    Unk59f6d0Char *chr = obj->f54->chr;
    i32 sfx = chr->f1a8;
    if (sfx != -1) {
      f32 target = (f32)amount;
      f32 lo;
      f32 rate;
      if ((chr->f14c & 0x20) != 0) {
        lo = 0.0f;
        rate = g_unk00851120;
      } else {
        lo = g_unk008510a4;
        rate = 1.0f;
      }
      if (g_unk00aca580 != 0 && obj->f24d == 0) {
        target = 1.0f;
      } else if (target > 1.0f) {
        target = 1.0f;
      }
      f32 cur = SeekLinearF(obj->f1228, target, FRAMETIME * rate);
      obj->f1228 = cur;
      f32 volume = (1.0f - lo) * cur + lo;
      f64 k = (f64)0.6f;
      if ((obj->f1fc & 0x80) == 0) {
        volume = volume * k;
      }
      f32 base = cur * (f64)0.4f + k;
      f32 fv = ((f64)obj->f259 / 63.0 * (f64)0.05f - (f64)0.025f) + base;
      f32 pitch =
          ((f32)qrand() * 1.5259021893143654e-05 * (f64)0.03f + (f64)0.985f) *
          fv;
      if ((g_unk00960588 != -1 && obj->f9db == g_unk00960588) ||
          (g_unk00aca580 != 0 && obj->f24d == 0)) {
        pitch = g_unk0095ed9c * pitch;
      }
      PlaySfxByIdAndSetVolumeAndPitch(sfx, &obj->pos80, volume, pitch);
    }
    sfx = obj->f54->chr->f1c2;
    if (sfx != -1 && flag == 0 && GameTimeElapsed != 0.0f) {
      PlaySfxById(sfx, &obj->pos80);
    }
  }
}

struct PlayJumpObj {
  u8 pad0[0x54 - 0];
  struct {
    u8 p[4];
    u32 model_flags;
  } *character_data;
  u8 pad58[0x19c - 0x58];
  nuvec_s lower_position;
};

// FUNCTION: LEGOBATMAN 0x0059f8d0
void PlayJumpSfx(GameObject_s *object_, i32 type) {
  PlayJumpObj *object = (PlayJumpObj *)object_;
  i32 sfx;
  const u32 flags = object->character_data->model_flags;
  if ((flags & 0x40) != 0) {
    sfx = GameAudio->sfx_ids[1];
  } else if ((flags & 8) != 0) {
    switch (type) {
    case 0:
      sfx = GameAudio->sfx_ids[2];
      break;
    case 1:
      sfx = GameAudio->sfx_ids[3];
      break;
    case 3:
      sfx = GameAudio->sfx_ids[4];
      break;
    case 4:
      sfx = GameAudio->sfx_ids[5];
      break;
    case 2:
      sfx = GameAudio->sfx_ids[6];
      break;
    default:
      return;
    }
  } else {
    sfx = GameAudio->sfx_ids[0];
  }
  if (sfx != -1) {
    if ((((u8 *)object)[0x1fc] & 0x80) == 0 &&
        (*(u32 *)((u8 *)object + 0x140c) & 0x80000000) == 0) {
      PlaySfxByIdAndSetVolume(sfx, &object->lower_position, 0.5f);
    } else {
      PlaySfxById(sfx, &object->lower_position);
    }
  }
}

struct GruntGameCharacter_s {
  u8 pad0[0x13c];
  u32 flags13c; // 0x13c
  u8 pad140[0x14c - 0x140];
  u32 flags14c; // 0x14c
  u8 pad150[0x1a0 - 0x150];
  i16 sfx_die;    // 0x1a0
  i16 sfx_hurt;   // 0x1a2
  i16 sfx_doomed; // 0x1a4
  i16 sfx_grunt;  // 0x1a6
  u8 pad1a8[0x1ba - 0x1a8];
  i16 s1ba; // 0x1ba, PlayLandSfx: per-character land sfx ids (-1 = none)
  i16 s1bc; // 0x1bc
  i16 s1be; // 0x1be
  i16 s1c0; // 0x1c0
};

struct GruntCharacterData_s {
  u8 pad0[4];
  u32 model_flags; // 0x04
  u8 pad8[0x24 - 8];
  GruntGameCharacter_s *game_character; // 0x24
};

WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void PlaySfxByIdAndSetVolume(i32 sfx_id, nuvec_s *position, f32 volume);

// FUNCTION: LEGOBATMAN 0x0059f9a0
void PlayLandSfx(GameObject_s *object, i32 type, i32 unk) {
  i32 sfx;
  if (type == -1)
    return;
  if (type == 1) {
    if (object->character->game_character->s1bc != -1) {
      if ((object->character->game_character->flags13c & 0x800000) &&
          object->character->game_character->s1be != -1)
        PlaySfxById(object->character->game_character->s1be,
                    &object->lower_position);
      sfx = object->character->game_character->s1bc;
    } else {
      if ((object->character->model_flags & 8) == 0)
        return;
      sfx = GameAudio->sfx_ids[0xb];
    }
  } else if (type == 2) {
    if (object->character->game_character->s1be == -1)
      return;
    sfx = object->character->game_character->s1be;
  } else if (type == 3) {
    sfx = GameAudio->sfx_ids[0xd];
  } else if (type == 4) {
    if (object->character->game_character->s1c0 != -1)
      sfx = object->character->game_character->s1bc;
    else
      sfx = GameAudio->sfx_ids[0xe];
  } else {
    if (object->is_underwater != 0 || object->intersects_water != 0)
      return;
    i32 alternate = WorldInfo_CurrentlyActive()->current_level->flags & 0x1000;
    if (object->character->model_flags & 0x10) {
      if (alternate != 0)
        sfx = GameAudio->sfx_ids[10];
      else
        sfx = GameAudio->sfx_ids[9];
    } else {
      if (type != 0)
        return;
      if (alternate != 0)
        sfx = GameAudio->sfx_ids[8];
      else if (object->character->game_character->s1ba != -1)
        sfx = object->character->game_character->s1ba;
      else
        sfx = GameAudio->sfx_ids[7];
    }
  }
  if (sfx != -1) {
    if ((object->flags_low & 0x80) || (object->flags140c & 0x80000000))
      PlaySfxById(sfx, &object->lower_position);
    else
      PlaySfxByIdAndSetVolume(sfx, &object->lower_position, 0.5f);
  }
}

// FUNCTION: LEGOBATMAN 0x0059fe80
void PlayGruntSfx(GameObject_s *object) {
  if ((object->flags_low & 0x80) || (object->flags140c & 0x80000000) ||
      object->b254) {
    GruntCharacterData_s *character = object->character;
    GruntGameCharacter_s *game_character = character->game_character;
    i16 configured_sfx = game_character->sfx_grunt;
    i32 sfx;
    if (configured_sfx != -1 &&
        ((game_character->flags13c & 0x20000) ||
         !(object->flags1414 & 0x4000)) &&
        (!(game_character->flags13c & 0x20000) ||
         (object->flags1414 & 0x4000))) {
      sfx = configured_sfx;
    } else if (character->model_flags & 0x40000000) {
      sfx = GameAudio->sfx_ids[0x1f];
    } else {
      if ((character->model_flags & 0x4002010) ||
          (game_character->flags14c & 0x400)) {
        return;
      }
      if (object->flags1414 & 0x4000) {
        sfx = GameAudio->sfx_ids[0x20];
      } else {
        sfx = GameAudio->sfx_ids[0x21];
      }
    }
    if (sfx != -1) {
      PlaySfxById(sfx, &object->pos80);
    }
  }
}

void PlaySfx(char *name, nuvec_s *pos);
i32 GetSfxId(const char *name);

// GLOBAL: LEGOBATMAN 0x00a95dac
extern void (*ExtraHurtSfxFn)(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x0059ff50
void PlayHurtSfx(GameObject_s *object) {
  if ((object->flags_low & 0x80) || (object->flags140c & 0x80000000) ||
      object->b254) {
    GruntCharacterData_s *character = object->character;
    GruntGameCharacter_s *game_character = character->game_character;
    i16 configured_sfx = game_character->sfx_hurt;
    i32 sfx;
    if (configured_sfx != -1 &&
        ((game_character->flags13c & 0x20000) ||
         !(object->flags1414 & 0x4000)) &&
        (!(game_character->flags13c & 0x20000) ||
         (object->flags1414 & 0x4000))) {
      sfx = configured_sfx;
    } else if (character->model_flags & 0x40000000) {
      sfx = GameAudio->sfx_ids[0x22];
    } else {
      if ((character->model_flags & 0x4002010) ||
          (game_character->flags14c & 0x400)) {
        goto extra;
      }
      if (object->flags1414 & 0x4000) {
        sfx = GameAudio->sfx_ids[0x23];
      } else {
        sfx = GameAudio->sfx_ids[0x24];
      }
    }
    if (sfx != -1) {
      PlaySfxById(sfx, &object->pos80);
    }
  extra:
    if (ExtraHurtSfxFn != 0)
      ExtraHurtSfxFn(object);
  }
}

// FUNCTION: LEGOBATMAN 0x005a0030
i32 PlayDoomedSfx(GameObject_s *object) {
  if ((object->flags_low & 0x80) || (object->flags140c & 0x80000000) ||
      object->b254) {
    GruntGameCharacter_s *game_character = object->character->game_character;
    i16 configured_sfx = game_character->sfx_doomed;
    if (configured_sfx != -1 &&
        ((game_character->flags13c & 0x20000) ||
         !(object->flags1414 & 0x4000)) &&
        (!(game_character->flags13c & 0x20000) ||
         (object->flags1414 & 0x4000))) {
      PlaySfxById(configured_sfx, &object->pos80);
      return 1;
    }
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00a95db0
extern void (*ExtraDieSfxFn)(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x005a00b0
void PlayDieSfx(GameObject_s *object) {
  if ((object->flags_low & 0x80) || (object->flags140c & 0x80000000) ||
      object->b254) {
    GruntCharacterData_s *character = object->character;
    GruntGameCharacter_s *game_character = character->game_character;
    i16 configured_sfx = game_character->sfx_die;
    i32 sfx;
    if (configured_sfx != -1 &&
        ((game_character->flags13c & 0x20000) ||
         !(object->flags1414 & 0x4000)) &&
        (!(game_character->flags13c & 0x20000) ||
         (object->flags1414 & 0x4000))) {
      sfx = configured_sfx;
    } else if (game_character->flags13c & 0x800) {
      sfx = GameAudio->sfx_ids[0x25];
    } else if (character->model_flags & 0x2000) {
      if (game_character->flags14c & 0x4000) {
        sfx = GameAudio->sfx_ids[0x26];
      } else if (game_character->flags14c & 0x2000) {
        sfx = GameAudio->sfx_ids[0x27];
      } else {
        sfx = GameAudio->sfx_ids[0x25];
      }
    } else if (character->model_flags & 0x4000000) {
      sfx = GameAudio->sfx_ids[0x28];
    } else if (character->model_flags & 0x10) {
      sfx = GameAudio->sfx_ids[0x29];
    } else if (character->model_flags & 0x40000000) {
      sfx = GameAudio->sfx_ids[0x2a];
    } else {
      if (game_character->flags14c & 0x400) {
        goto extra;
      }
      if (object->flags1414 & 0x4000) {
        sfx = GameAudio->sfx_ids[0x2b];
      } else {
        sfx = GameAudio->sfx_ids[0x2c];
      }
    }
    if (sfx != -1) {
      PlaySfxById(sfx, &object->pos80);
    }
  extra:
    if (ExtraDieSfxFn != 0)
      ExtraDieSfxFn(object);
  }
}

// FUNCTION: LEGOBATMAN 0x005a03c0
void AddLevelSfxFromName(char *sfx_name, i32 *sfx_ids, i32 *sfx_count,
                         i32 max_sfx_count) {
  if (sfx_ids != 0 && sfx_count != 0 && *sfx_count < max_sfx_count) {
    i32 sfx_id = GetSfxId(sfx_name);
    if (sfx_id != -1) {
      for (i32 i = 0; i < *sfx_count; i++) {
        if (sfx_ids[i] == sfx_id)
          return;
      }
      sfx_ids[*sfx_count] = sfx_id;
      ++*sfx_count;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005a0410
void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx) {
  if (sfx_id != -1 && sfx_ids != 0 && sfx_count != 0 && *sfx_count < max_sfx) {
    for (i32 index = 0; index < *sfx_count; ++index) {
      if (sfx_ids[index] == sfx_id)
        return;
    }
    sfx_ids[*sfx_count] = sfx_id;
    ++*sfx_count;
  }
}

void SfxBitsRestore(void *tab);
void NuSound3SetReverb(i32 on);

// GLOBAL: LEGOBATMAN 0x00a95cb8
extern u8 CurrentSFXTAB[];
// GLOBAL: LEGOBATMAN 0x00acb714
extern i32 CUTSTOPGAME;

// FUNCTION: LEGOBATMAN 0x005a0460
void UpdateLevelSfx(WORLDINFO_s *world, i32 paused) {
  i32 (*check_reverb)(void);
  SfxBitsRestore(CurrentSFXTAB);
  if (paused == 0 && (check_reverb = GameAudio->check_reverb_fn) != 0 &&
      check_reverb() != 0) {
    NuSound3SetReverb(1);
  } else {
    NuSound3SetReverb(0);
    if (paused != 0)
      return;
  }
  if (CUTSTOPGAME == 0 && world->current_level->ambient_sfx != -1)
    GameAudio_PlaySfxById(world->current_level->ambient_sfx, 0, 0, 0);
}

// GLOBAL: LEGOBATMAN 0x00a95db4
extern i32 ticktock;

// FUNCTION: LEGOBATMAN 0x005a04e0
void TickTockSfx(void) {
  if (ticktock != 0) {
    PlaySfxById(GameAudio->sfx_ids[0x2d], NULL);
    ticktock = 0;
  } else {
    PlaySfxById(GameAudio->sfx_ids[0x2e], NULL);
    ticktock = 1;
  }
}

struct RepeatSfx {
  i16 sfx_id;           // 0x0
  char state;           // 0x2
  char plays_remaining; // 0x3
  f32 timer;            // 0x4
  f32 interval;         // 0x8
  nuvec_s *position;    // 0xc
};

// GLOBAL: LEGOBATMAN 0x00a95aa4
extern i32 repsfxcount;
// GLOBAL: LEGOBATMAN 0x00a95ab8
extern RepeatSfx repsfxtab[32];

// FUNCTION: LEGOBATMAN 0x005a0550
void ResetRepeatSfx(void) {
  memset(repsfxtab, 0, sizeof(repsfxtab));
  repsfxcount = 0;
  for (i32 i = 0; i < 32; i++)
    repsfxtab[0].sfx_id = -1;
}

// FUNCTION: LEGOBATMAN 0x005a0590
void PlayRepeatSfx(char *name, i32 sfx_id, f32 initial_delay, char play_count,
                   f32 interval, nuvec_s *position) {
  if (play_count == 1 && initial_delay == 0.0f) {
    if (sfx_id != -1) {
      PlaySfxById(sfx_id, position);
    } else {
      PlaySfx(name, position);
    }
    return;
  }

  if (initial_delay > 0.0f) {
    repsfxtab[repsfxcount].state = 1;
  } else {
    repsfxtab[repsfxcount].state = 2;
  }

  if (sfx_id == -1)
    sfx_id = GetSfxId(name);

  repsfxtab[repsfxcount].sfx_id = (i16)sfx_id;
  repsfxtab[repsfxcount].timer = initial_delay;
  repsfxtab[repsfxcount].plays_remaining = play_count;
  repsfxtab[repsfxcount].interval = interval;
  repsfxtab[repsfxcount].position = position;
  repsfxcount = (repsfxcount + 1) & 31;
}

// FUNCTION: LEGOBATMAN 0x005a0670
void UpdateRepeatSfx(void) {
  RepeatSfx *repeat = repsfxtab;
  for (i32 i = 0; i < 32; i++, repeat++) {
    switch (repeat->state) {
    case 1:
      if (repeat->timer > 0.0f)
        repeat->timer -= FRAMETIME;
      else
        repeat->state = 2;
      break;
    case 2:
      PlaySfxById(repeat->sfx_id, repeat->position);
      repeat->plays_remaining--;
      if (repeat->plays_remaining > 0) {
        repeat->timer = repeat->interval;
        repeat->state = 3;
      } else {
        memset(repeat, 0, sizeof(*repeat));
        repeat->state = 0;
      }
      break;
    case 3:
      if (repeat->timer > 0.0f)
        repeat->timer -= FRAMETIME;
      else
        repeat->state = 2;
      break;
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00a95d90
extern i32 (*g_unk00a95d90)(i32 a);
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;
// GLOBAL: LEGOBATMAN 0x0094eaa8
extern f32 g_unk0094eaa8;
// GLOBAL: LEGOBATMAN 0x0094eaac
extern f32 g_unk0094eaac;

// FUNCTION: LEGOBATMAN 0x005a0700
void SetDefaultAudioOptions005a0700(i32 a, OPTIONSSAVE_s *options) {
  i32 (*fn)(i32);
  options->b4 = 8;
  options->b5 = 6;
  if ((fn = g_unk00a95d90) == 0 || fn(a) == 0) {
    if (VehicleArea != 0) {
      g_unk0094eaac = 10.0f;
      g_unk0094eaa8 = 80.0f;
    } else {
      g_unk0094eaac = 2.0f;
      g_unk0094eaa8 = 15.0f;
    }
  }
  SetSfxVolumeFromOptions0059f430(options);
  SetMusicVolumeFromOptions0059f3c0(options);
}

// GLOBAL: LEGOBATMAN 0x00a95db8
extern i32 BeenAttacked;

// FUNCTION: LEGOBATMAN 0x005a0770
void NewAreaMusicChanges(void) { BeenAttacked = 0; }

__declspec(noinline) void GameCam_NewShake(GAMECAMERA_s *camera, float amount,
                                           float duration, float speed);
__declspec(noinline) void NewBuzzFrames(nupad_s *pad, i32 frames, i32);
__declspec(noinline) void NewRumbleAllPlayers(float strength, float duration,
                                              i32 frames, i32);
struct FSGame {
  u8 pad0[0x13c];
  u32 flags13c;
  u8 pad140[0x1ac - 0x140];
  u16 sfx1ac;
};
struct FSChar {
  u8 pad0[4];
  u32 flags4;
  u8 pad8[0x24 - 8];
  FSGame *game;
};
struct FSCfg {
  u8 pad0[4];
  u32 flags;
};
struct FSModel {
  u8 pad0[8];
  FSCfg **configs;
};
struct FSPadHolder {
  nupad_s *pad;
};
struct FSFlagObj {
  u8 pad0[0x14];
  u8 flags14;
};
struct FSClimb {
  u32 flags;
  u8 pad4[24];
};
struct FSObj {
  u8 pad0[0x39];
  u8 blending; // 0x39
  u8 pad3a[4];
  u16 anim_index; // 0x3e
  u8 pad40[0x50 - 0x40];
  FSModel *model; // 0x50
  FSChar *chr;    // 0x54
  u8 pad58[0x80 - 0x58];
  nuvec_s pos80; // 0x80
  u8 pad8c[0x19c - 0x8c];
  nuvec_s lower; // 0x19c
  u8 pad1a8[0x1fc - 0x1a8];
  u8 flags1fc; // 0x1fc
  u8 pad1fd[0x24a - 0x1fd];
  i16 s24a; // 0x24a
  u8 pad24c[0x24f - 0x24c];
  u8 b24f; // 0x24f
  u8 pad250[0x251 - 0x250];
  i8 surface; // 0x251
  u8 b252;    // 0x252
  u8 b253;    // 0x253
  u8 pad254[0x9db - 0x254];
  i8 player; // 0x9db
  u8 pad9dc;
  u8 b9dd; // 0x9dd
  u8 pad9de[0x112c - 0x9de];
  FSPadHolder *padh; // 0x112c
  u8 pad1130[0x1144 - 0x1130];
  FSFlagObj *p1144; // 0x1144
  u8 pad1148[0x140c - 0x1148];
  u32 f140c; // 0x140c
  u8 pad1410[0x15b8 - 0x1410];
  i16 s15b8; // 0x15b8
};

// GLOBAL: LEGOBATMAN 0x00960494
extern i32 g_unk00960494;
// GLOBAL: LEGOBATMAN 0x0096048c
extern i32 g_unk0096048c;
// GLOBAL: LEGOBATMAN 0x00960574
extern i32 g_unk00960574;
// GLOBAL: LEGOBATMAN 0x009604ec
extern i32 g_unk009604ec;
// GLOBAL: LEGOBATMAN 0x009623cc
extern FSClimb ClimbTypes[];
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;
// GLOBAL: LEGOBATMAN 0x00a95da8
extern void (*g_unk00a95da8)(void *);

void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis,
                    nuvec_s *source);

// FUNCTION: LEGOBATMAN 0x0059fb60
void PlayFootStepSfx(GameObject_s *object_) {
  FSObj *object = (FSObj *)object_;
  i32 on_platform;
  i32 sound;
  i32 alternate;
  i32 result;
  i32 (*override_footstep)(GameObject_s *, i32);
  FSCfg *config;

  sound = -1;
  if ((g_unk00960494 != -1 && object->player == g_unk00960494) ||
      (g_unk0096048c != -1 && object->player == g_unk0096048c)) {
    if (object->b9dd == 5) {
      sound = GameAudio->sfx_ids[25];
      NewBuzzFrames(object->padh->pad, 2, 0);
    } else {
      sound = GameAudio->sfx_ids[27];
    }
  } else if (g_unk00960574 != -1 && object->player == g_unk00960574) {
    sound = GameAudio->sfx_ids[28];
  } else if (g_unk009604ec != -1 && object->player == g_unk009604ec) {
    if ((object->chr->game->flags13c & 0x80000) != 0) {
      sound = GameAudio->sfx_ids[29];
    } else {
      sound = GameAudio->sfx_ids[30];
    }
  }
  if (sound == -1) {
    if (object->s15b8 != -1 || object->s24a != -1 ||
        (object->surface != -1 &&
         (ClimbTypes[object->surface].flags & 2) != 0)) {
      on_platform = 1;
    } else {
      on_platform = 0;
    }
    if (object->b24f == 6 && GameAudio->sfx_ids[26] != -1) {
      sound = GameAudio->sfx_ids[26];
    } else if (object->chr->game->sfx1ac != 0xffff) {
      sound = (i16)object->chr->game->sfx1ac;
    } else if ((override_footstep = GameAudio->override_footstep_fn) != 0 &&
               (result = override_footstep(object_, on_platform)) != -1) {
      sound = result;
    } else if (object->b252 == 0 && object->b253 == 0) {
      alternate =
          *(u32 *)(*(u8 **)((u8 *)WorldInfo_CurrentlyActive() + 0x12c) + 0x64) &
          0x1000;
      if (object->p1144 != 0 && (object->p1144->flags14 & 0x40) != 0) {
        if (alternate) {
          sound = GameAudio->sfx_ids[25];
        } else {
          sound = GameAudio->sfx_ids[24];
        }
      } else if ((object->chr->flags4 & 0x10) != 0) {
        if (alternate) {
          sound = GameAudio->sfx_ids[18];
        } else {
          sound = GameAudio->sfx_ids[17];
        }
      } else if ((object->chr->flags4 & 0x40000000) != 0) {
        sound = GameAudio->sfx_ids[21];
      } else if (alternate) {
        sound = GameAudio->sfx_ids[16];
      } else {
        sound = GameAudio->sfx_ids[15];
      }
    } else {
      sound = GameAudio->sfx_ids[19];
    }
  }
  if (sound != -1) {
    if ((object->flags1fc & 0x80) != 0 || (object->f140c & 0x80000000) != 0) {
      PlaySfxById(sound, &object->lower);
    } else {
      PlaySfxByIdAndSetVolume(sound, &object->lower, 0.5f);
    }
  }
  if (object->blending == 0 && object->anim_index != 0xffff) {
    config = object->model->configs[(i16)object->anim_index];
    if (config != 0) {
      if ((config->flags & 0x1000) != 0) {
        GameCam_Judder(GameCam, -0.25f, 0, &object->pos80);
        NewRumbleAllPlayers(0.125f, 0.0f, 1, 0);
      } else if ((config->flags & 0x2000) != 0 && VehicleArea == 0) {
        GameCam_NewShake(GameCam, 0.5f, 0.5f, 1.0f);
        NewRumbleAllPlayers(0.125f, 0.0f, 2, 0);
      }
    }
  }
  if (g_unk00a95da8 != 0) {
    g_unk00a95da8(object);
  }
}

#include "../nu2api/numath/nuvec4.h"

extern i32 NuRndrSetSpecularLightPS(const NUVEC *direction,
                                    const NUVEC4 *intensity);

// GLOBAL: LEGOBATMAN 0x029f1bdc
extern NUVEC g_unk029f1bdc;
// GLOBAL: LEGOBATMAN 0x029f1be8
extern i32 g_unk029f1be8;
// GLOBAL: LEGOBATMAN 0x029f1bec
extern NUVEC4 g_unk029f1bec;
// GLOBAL: LEGOBATMAN 0x029f1bfc
extern i32 g_unk029f1bfc;

// FUNCTION: LEGOBATMAN 0x005a1670
static void FUN_005a1670(const NUVEC *direction, const NUVEC4 *intensity) {
  if (direction != NULL) {
    g_unk029f1bdc = *direction;
    g_unk029f1be8 = 0;
  } else {
    g_unk029f1be8 = 1;
  }
  if (intensity != NULL) {
    g_unk029f1bec = *intensity;
    g_unk029f1bfc = 1;
  } else {
    g_unk029f1bfc = 0;
  }
  NuRndrSetSpecularLightPS(direction, intensity);
}

// Keeps FUN_005a1670 alive and static until its caller is in this file.
void Unk_InlineUser_005a1670(const NUVEC *direction, const NUVEC4 *intensity) {
  FUN_005a1670(direction, intensity);
}

// FUNCTION: LEGOBATMAN 0x005a1fb0
void GameCam_NewShake(GAMECAMERA_s *camera, float amount, float duration,
                      float speed) {
  if (camera == 0) {
    camera = GameCam;
  }
  camera->shake_target_amount = amount;
  camera->shake_time = duration;
  camera->shake_speed = speed;
}

struct numtx_s;
void SeekVec(nuvec_s *result, nuvec_s *current, nuvec_s *target, f32 rate);
f32 NuVecDistSqr(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
void NuVecScale(nuvec_s *out, nuvec_s *v, float s);
void NuVecRotateZ(nuvec_s *out, nuvec_s *v, i32 angle);
void NuMtxPreRotateX(numtx_s *m, i32 a);
void NuMtxPreRotateY(numtx_s *m, i32 a);
// GLOBAL: LEGOBATMAN 0x0095f66c
extern f32 GameCamShakeRadius;
// GLOBAL: LEGOBATMAN 0x0095f670
extern f32 GameCamShakeRetarget;
// GLOBAL: LEGOBATMAN 0x0095f674
extern f32 GameCamShakeDirSeek;
// GLOBAL: LEGOBATMAN 0x0095f678
extern f32 GameCamShakeOffsetSeek;

// FUNCTION: LEGOBATMAN 0x005a1fe0
void GameCam_UpdateShake(GAMECAMERA_s *camera, f32 ambient_amount) {
  nuvec_s offset;
  f32 amount;
  f32 rate;
  if (camera == 0) {
    camera = GameCam;
  }
  if (camera->shake_time > 0.0f) {
    camera->shake_time -= FRAMETIME;
  }
  if (camera->shake_time > 0.0f) {
    amount = camera->shake_target_amount;
  } else {
    amount = ambient_amount > 0.0f ? ambient_amount : 0.0f;
  }
  camera->shake_amplitude =
      SeekLinearF(camera->shake_amplitude, amount, FRAMETIME * 2.0f);
  if (NuVecDistSqr(&camera->shake_direction, &camera->shake_target, 0) <
      GameCamShakeRetarget * GameCamShakeRetarget) {
    camera->shake_target.x = 0.0f;
    camera->shake_target.y = qrand() * (1.0f / 65535.0f) * GameCamShakeRadius;
    camera->shake_target.z = 0.0f;
    NuVecRotateZ(&camera->shake_target, &camera->shake_target, qrand());
    camera->shake_target.x *= 4.0f / 3.0f;
  }
  rate = GameCamShakeDirSeek;
  if (camera->shake_time > 0.0f) {
    rate = GameCamShakeDirSeek * camera->shake_speed;
  }
  SeekVec(&camera->shake_direction, &camera->shake_direction,
          &camera->shake_target, rate);
  rate = GameCamShakeOffsetSeek;
  if (camera->shake_time > 0.0f) {
    rate = GameCamShakeOffsetSeek * camera->shake_speed;
  }
  SeekVec(&camera->shake_offset, &camera->shake_offset,
          &camera->shake_direction, rate);
  NuVecScale(&offset, &camera->shake_offset, camera->shake_amplitude);
  NuMtxPreRotateX((numtx_s *)camera->render_mtx,
                  (i32)(offset.y / GameCamShakeRadius *
                        (camera->shake_amplitude * 910.0f)));
  NuMtxPreRotateY((numtx_s *)camera->render_mtx,
                  (i32)(offset.x / GameCamShakeRadius *
                        (camera->shake_amplitude * 910.0f)));
}

// FUNCTION: LEGOBATMAN 0x005a2d10
void NewRumble(nupad_s *pad, float strength, i32) {
  if (pad != 0) {
    i32 amount = (i32)(strength * 255.0f);
    if (amount > 255)
      amount = 255;
    NuSoundAddRumble(pad, 0.0f, amount, 0.0f, strength);
  }
}

// FUNCTION: LEGOBATMAN 0x005a2d60
void NewBuzz(nupad_s *pad, float duration, i32) {
  if (pad != 0)
    NuSoundAddRumble(pad, duration, 0, 0.0f, 0.0f);
}

// FUNCTION: LEGOBATMAN 0x005a2d90
void NewBuzzFrames(nupad_s *pad, i32 frames, i32) {
  if (pad != 0)
    NuSoundAddRumble(pad, (f32)frames / DEFAULTFPS, 0, 0.0f, 0.0f);
}

// FUNCTION: LEGOBATMAN 0x005a2dd0
void NewRumbleAllPlayers(float strength, float duration, i32 frames, i32) {
  if (frames > 0) {
    f32 frame_duration = (f32)frames / DEFAULTFPS;
    if (frame_duration > duration)
      duration = frame_duration;
  }
  for (i32 i = 0; i < 8; i++) {
    GameObject_s *object = Player[i];
    if (object != 0 && (object->flags_low & 0x80)) {
      if (object->pad_gamepad->pad != 0) {
        NuSoundAddRumble(object->pad_gamepad->pad, duration,
                         (i32)(strength * 255.0f), 0.0f, strength);
      }
    }
  }
}

struct TIMER_s {
  f32 time_elapsed;
  f32 last_time_elapsed;
  f32 time_elapsed_mod_seconds;
  i32 update_count;
};
extern TIMER_s GameTimer;
// sine of a 16-bit angle (polynomial)
f32 NuSinUnk005a2970(i32 angle);

// FUNCTION: LEGOBATMAN 0x005a2e70
void PlayerRumblePulse(GameObject_s *object) {
  if (object != 0 && (object->flags_low & 0x80)) {
    NewRumble(object->pad_gamepad->pad, 1.0f, 0);
    nupad_s *pad = object->pad_gamepad->pad;
    if (pad != 0) {
      NuSoundAddRumble(pad, 0.1f, 0, 0.0f, 0.0f);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005a2ed0
void KillRumble(GameObject_s *object) {
  if (object != 0 && (object->flags_low & 0x80)) {
    NewRumble(object->pad_gamepad->pad, 0.5f, 0);
    nupad_s *pad = object->pad_gamepad->pad;
    if (pad != 0) {
      NuSoundAddRumble(pad, 2.0 / DEFAULTFPS, 0, 0.0f, 0.0f);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005a2f40
void HitRumble(GameObject_s *object) {
  if (object != 0 && (object->flags_low & 0x80)) {
    NewRumble(object->pad_gamepad->pad, 0.25f, 0);
    nupad_s *pad = object->pad_gamepad->pad;
    if (pad != 0) {
      NuSoundAddRumble(pad, 1.0f / DEFAULTFPS, 0, 0.0f, 0.0f);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005a2fb0
void TakeHitRumble(GameObject_s *object) {
  if (object != 0 && (object->flags_low & 0x80)) {
    NewRumble(object->pad_gamepad->pad, 0.5f, 0);
    nupad_s *pad = object->pad_gamepad->pad;
    if (pad != 0) {
      NuSoundAddRumble(pad, 1.0f / DEFAULTFPS, 0, 0.0f, 0.0f);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005a3020
void ConstantRumble(GameObject_s *object, float strength, float phase) {
  phase = NuFmod(phase + GameTimer.time_elapsed, 1.25f);
  f32 weight;
  if (phase < 1.0f) {
    f32 s = NuSinUnk005a2970(0x4000 - (i32)(phase * -32768.0f));
    f32 r;
    *(u32 *)&r = *(u32 *)&s & 0x7fffffff;
    weight = 1.0f - r;
  } else {
    weight = 0.0f;
  }
  strength = weight * strength;
  if (object != 0) {
    if (object->flags_low & 0x80)
      NewRumble(object->pad_gamepad->pad, strength, 0);
  } else {
    NewRumbleAllPlayers(strength, 0.0f, 0, 0);
  }
}

typedef struct TECHNO_s {
  u8 pad0[0x83];
  u8 target_mode; // 0x83
  u8 pad84[0xb8 - 0x84];
  GameObject_s *controlled_object; // 0xb8
  u8 padbc[0xcc - 0xbc];
} TECHNO;

typedef struct SOCK_s {
  u8 pad0[0x68];
  u8 flags; // 0x68
  u8 pad69[0x6e - 0x69];
  u16 input_yaw; // 0x6e
  u8 pad70[0x184 - 0x70];
} SOCK;

typedef struct SOCKSYS_s {
  SOCK *sock;
} SOCKSYS;

extern i32 readpads_always;

i32 ReadPad(i32 port);

i32 GetMenuID();

struct InputAllowedPadFlags_s {
  u8 pad00[0x70];
  u32 digital_buttons; // 0x70
  u8 pad74[0x78 - 0x74];
  u32 digital_buttons_pressed; // 0x78
  u8 pad7c[0x80 - 0x7c];
  u32 flags; // 0x80
  u8 pad84[0x90 - 0x84];
  u8 analog_right_x; // 0x90
  u8 analog_right_y; // 0x91
  u8 analog_left_x;  // 0x92
  u8 analog_left_y;  // 0x93
};

struct InputAllowedPlayer_s {
  InputAllowedPadFlags_s *pad; // 0x00
  u32 buttons_held;            // 0x04
  u32 buttons_pressed;         // 0x08
  u32 left_held;               // 0x0c
  u32 left_pressed;            // 0x10
  u32 left_previous;           // 0x14
  u32 right_held;              // 0x18
  u32 right_pressed;           // 0x1c
  u32 right_previous;          // 0x20
  u8 active;                   // 0x24
  u8 pad25[0x28 - 0x25];
  f32 f28; // 0x28
  u8 pad2c[0x60 - 0x2c];
};

// GLOBAL: LEGOBATMAN 0x00a96388
extern InputAllowedPlayer_s g_unk00a96388[];
// GLOBAL: LEGOBATMAN 0x00963088
extern i32 g_unk00963088;
// GLOBAL: LEGOBATMAN 0x00963094
extern i32 g_unk00963094;

// FUNCTION: LEGOBATMAN 0x005a3100
i32 GamePad_InputAllowed(i32 player, i32 check_active) {
  i32 menu = GetMenuID();
  if (!check_active || g_unk00a96388[player].active) {
    if (!(g_unk00a96388[player].pad->flags & 4)) {
      if (g_unk00963088 == -1 || menu != g_unk00963088) {
        if (g_unk00963094 == -1 || menu != g_unk00963094) {
          return 1;
        }
      }
    }
  }
  return 0;
}

extern i32 g_unk00963088;
extern i32 g_unk00963094;
extern i32 g_unk00aca89c;
extern f32 g_unk00a97d70;
extern i32 (*g_unk00a97bb4)(void *);
extern i32 MiniCutCam;

struct PlrA {
  char pad0[0x7c];
  u32 flags7c;
};
struct PlrB {
  char pad0[0x64];
  u32 flags64;
};
struct PlrView {
  char pad0[0x12c];
  PlrB *b;
  PlrA *a;
};
i32 GetMenuID();
void PauseGame(i32 pad_index);

// FUNCTION: LEGOBATMAN 0x005a3160
void FUN_005a3160(i32 pad, PlrView *plr) {
  if (Paused != 0)
    return;
  i32 menu = GetMenuID();

  if (g_unk00a96388[pad].active == 0)
    return;
  if ((g_unk00a96388[pad].pad->flags & 4) != 0)
    return;
  if (g_unk00963088 != -1 && menu == g_unk00963088)
    return;
  if (g_unk00963094 != -1 && menu == g_unk00963094)
    return;
  if (NewMode != 0 || g_unk00aca89c != 0)
    return;
  if (g_unk00a97d70 != 0.0f)
    return;
  if (g_unk00a97bb4 != 0 && g_unk00a97bb4(plr) != 0)
    return;
  if (MiniCutCam != 0 && MiniCutCam != 3)
    return;
  if (plr->a != 0 && (plr->a->flags7c & 2) != 0)
    return;
  if ((plr->b->flags64 & 0xe0) != 0)
    return;
  if (GetMenuID() != -1 || CUTSTOPGAME != 0 || g_unk00acb788 != 0)
    return;
  PauseGame(pad);
}

struct PadPlayerView {
  u8 pad0[0x1fc];
  u8 flags1fc;
};
i32 GamePadReadBackend(struct FRAME_PAD *pad, i32 ignored);
// GLOBAL: LEGOBATMAN 0x00ab3988
extern i32 g_unk00ab3988;
// GLOBAL: LEGOBATMAN 0x00aca8c0
extern LEVELDATA_s *g_unk00aca8c0;
// GLOBAL: LEGOBATMAN 0x00a97ba4
extern InputAllowedPadFlags_s *g_unk00a97ba4;
// GLOBAL: LEGOBATMAN 0x0095f724
extern u32 g_unk0095f724;
// GLOBAL: LEGOBATMAN 0x0095f740
extern u32 g_unk0095f740;
// GLOBAL: LEGOBATMAN 0x0095f744
extern u32 g_unk0095f744;
// GLOBAL: LEGOBATMAN 0x0095f748
extern u32 g_unk0095f748;
// GLOBAL: LEGOBATMAN 0x0095f74c
extern u32 g_unk0095f74c;

// FUNCTION: LEGOBATMAN 0x005a3260
void Unk_005a3260(void) {}

// FUNCTION: LEGOBATMAN 0x005a3270
void FUN_005a3270(f32 *v) {
  v[0] = 0.0f;
  v[1] = 0.0f;
  v[2] = 0.0f;
}

// FUNCTION: LEGOBATMAN 0x005a3280
i32 Unk_005a3280(void) { return 0; }

// from saga-pc legoapi/gamepads.cpp
// FUNCTION: LEGOBATMAN 0x005a3290
i32 ReadPad(i32 port) {
  InputAllowedPlayer_s *gamepad = &g_unk00a96388[port];
  InputAllowedPadFlags_s *pad = gamepad->pad;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  i32 mode;
  f32 axis_x;
  f32 axis_y;
  if (g_unk00a97bb4 != 0 && g_unk00a97bb4(world) != 0) {
    mode = 1;
  } else if (readpads_always != 0 || world == 0 || world->current_level == 0 ||
             world->current_level == g_unk00aca8a8 ||
             world->current_level == g_unk00aca8c0 ||
             (world->current_level->flags & 0x400) != 0) {
    mode = 2;
  } else {
    mode = 1;
    if (port < g_unk00ab3988 && Player[port] != 0) {
      mode = 2;
      if ((((PadPlayerView *)Player[port])->flags1fc & 0x80) == 0) {
        mode = 3;
      }
    }
  }

  gamepad->left_held = 0;
  gamepad->left_pressed = 0;
  gamepad->right_held = 0;
  gamepad->right_pressed = 0;
  gamepad->buttons_held = 0;
  gamepad->buttons_pressed = 0;
  if (pad == 0 || GamePadReadBackend((struct FRAME_PAD *)pad, 0) == 0) {
    if (mode != 1) {
      mode = 0;
    }
  } else if (mode != 1) {
    if (mode == 3) {
      gamepad->buttons_pressed |= pad->digital_buttons_pressed & g_unk0095f724;
    } else {
      gamepad->left_held = 0;
      axis_x = pad->analog_left_x - 127.5;
      if (axis_x < -85.0f) {
        gamepad->left_held = g_unk0095f748;
      } else if (axis_x > 85.0f) {
        gamepad->left_held = g_unk0095f74c;
      }
      axis_y = pad->analog_left_y - 127.5;
      if (axis_y < -85.0f) {
        gamepad->left_held |= g_unk0095f740;
      } else if (axis_y > 85.0f) {
        gamepad->left_held |= g_unk0095f744;
      }
      gamepad->left_pressed =
          (gamepad->left_previous ^ gamepad->left_held) & gamepad->left_held;
      gamepad->left_previous = gamepad->left_held;
      gamepad->right_held = 0;
      axis_x = pad->analog_right_x - 127.5;
      if (axis_x < -85.0f) {
        gamepad->right_held = g_unk0095f748;
      } else if (axis_x > 85.0f) {
        gamepad->right_held = g_unk0095f74c;
      }
      axis_y = pad->analog_right_y - 127.5;
      if (axis_y < -85.0f) {
        gamepad->right_held |= g_unk0095f740;
      } else if (axis_y > 85.0f) {
        gamepad->right_held |= g_unk0095f744;
      }
      gamepad->right_pressed =
          (gamepad->right_previous ^ gamepad->right_held) & gamepad->right_held;
      gamepad->right_previous = gamepad->right_held;
      gamepad->active = 1;
      gamepad->buttons_held = pad->digital_buttons;
      gamepad->buttons_pressed = pad->digital_buttons_pressed;
      g_unk00a97ba4 = gamepad->pad;
    }
  }
  return mode;
}

// from saga-pc legoapi/gamepads.cpp
// FUNCTION: LEGOBATMAN 0x005a34f0
void ReadPads(void) {
  i32 port;
  for (port = 0; port < 2; ++port) {
    ReadPad(port);
  }
  readpads_always = 0;
}

struct DoInputCharData {
  u8 pad0[0xb0];
  f32 fb0; // 0xb0
};
struct DoInputCharModel {
  u8 pad0[0x24];
  DoInputCharData *data; // 0x24
};
struct DoInputPlayer {
  u8 pad0[0x54];
  DoInputCharModel *model; // 0x54
  u8 pad58[0x5c - 0x58];
  nuvec_s position; // 0x5c
  u8 pad68[0x8c - 0x68];
  nuvec_s previous; // 0x8c
  u8 pad98[0x1fc - 0x98];
  u8 flags1fc; // 0x1fc
  u8 pad1fd[0x257 - 0x1fd];
  u8 dead; // 0x257
  u8 pad258[0x9db - 0x258];
  i8 context; // 0x9db
  u8 pad9dc[0x112c - 0x9dc];
  InputAllowedPlayer_s *gamepad; // 0x112c
  u8 pad1130[0x120c - 0x1130];
  f32 f120c; // 0x120c
  u8 pad1210[0x1534 - 0x1210];
  f32 f1534; // 0x1534
};
struct DoInputMenu {
  i16 menu;
  u8 pad2[0xe0 - 2];
};
extern "C" i32 PcInput_PortIsKeyboard(i32 port);
int NuPadGetPort(int i);
i32 NuKeyboard_db(i32 key);
i32 PlayersDropInOut(void);
void ResumeGame(i32 play_sound);
void RestoreOptions(void);
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
// GLOBAL: LEGOBATMAN 0x00acb714
extern i32 g_unk00acb714;
// GLOBAL: LEGOBATMAN 0x00ab39dc
extern i32 g_unk00ab39dc; // waiting_for_level
// GLOBAL: LEGOBATMAN 0x00acb7a4
extern i32 g_unk00acb7a4;
// GLOBAL: LEGOBATMAN 0x00ab399c
extern f32 g_unk00ab399c[2];
// GLOBAL: LEGOBATMAN 0x00960484
extern i32 g_unk00960484;
// GLOBAL: LEGOBATMAN 0x009cae30
extern "C" i32 g_unk009cae30;
// GLOBAL: LEGOBATMAN 0x009cabf4
extern i32 g_unk009cabf4;
// GLOBAL: LEGOBATMAN 0x00a96020
extern f32 g_unk00a96020;
// GLOBAL: LEGOBATMAN 0x0099e384
extern i32 GameMenuLevel;
// GLOBAL: LEGOBATMAN 0x00ad69e4
extern DoInputMenu g_unk00ad69e4[];
// GLOBAL: LEGOBATMAN 0x00ad7394
extern i32 memcard_autosavestarted;
// GLOBAL: LEGOBATMAN 0x00ad739c
extern f32 memcard_autosavepostdelay;
// GLOBAL: LEGOBATMAN 0x00ad7398
extern f32 memcard_autosavepredelay;
// GLOBAL: LEGOBATMAN 0x00a9602c
extern u32 PickupFlickerFrame;
// GLOBAL: LEGOBATMAN 0x00ab0940
extern i32 NetPaused;
// GLOBAL: LEGOBATMAN 0x00960308
extern i32 pause_i_pad;

// from saga-pc legoapi/gamepads.cpp
// STUB: LEGOBATMAN 0x005a3510
void DoInput(WORLDINFO_s *world) {
  i32 input[2];
  i32 keyboard_port;
  i32 changed;
  i32 index;
  if (world == 0) {
    world = WorldInfo_CurrentlyActive();
  }
  for (index = 0; index < 2; ++index) {
    input[index] = ReadPad(index);
  }
  keyboard_port = -1;
  if (PcInput_PortIsKeyboard(NuPadGetPort(0))) {
    keyboard_port = 0;
  }
  if (PcInput_PortIsKeyboard(NuPadGetPort(1))) {
    keyboard_port = 1;
  }
  changed = PlayersDropInOut();
  for (index = 0; index < 2; ++index) {
    InputAllowedPlayer_s *gamepad = &g_unk00a96388[index];
    InputAllowedPadFlags_s *pad = gamepad->pad;
    DoInputPlayer *player = (DoInputPlayer *)Player[index];
    f32 idle = 0.0f;
    if (g_unk00acb714 == 0 && (g_unk00ab39dc == -1 || g_unk00acb7a4 == 0) &&
        MiniCutCam == 0 &&
        (world == 0 || (world->current_level != g_unk00aca8a8 &&
                        world->current_level != g_unk00aca8c0 &&
                        !(world->current_level->flags & 0x4e0) &&
                        (world->current_level->flags & 2)))) {
      if (Paused == 0 && GetMenuID() != -1) {
        idle = 0.0f;
      } else if (player != 0 && (player->flags1fc & 0x80)) {
        if (input[index] != 1 && !player->dead && !(player->f1534 > 0.0f) &&
            !(player->f120c > 0.0f) &&
            !(NuVecDist(&player->position, &player->previous, 0) / FRAMETIME >
              player->model->data->fb0 * 0.05f) &&
            (input[index] == 0 ||
             (pad->digital_buttons == 0 && gamepad->left_held == 0 &&
              player->gamepad->f28 == 0.0f))) {
          idle = g_unk00ab399c[index] + FRAMETIME;
        }
      } else {
        idle = g_unk00ab399c[index] + FRAMETIME;
      }
    }
    g_unk00ab399c[index] = idle;

    if (g_unk00a97bb4 != 0 && g_unk00a97bb4(world) != 0) {
      continue;
    }
    if (input[index] == 0 || input[index] == 1) {
      if (player != 0 && (player->flags1fc & 0x80) &&
          (MiniCutCam == 0 || MiniCutCam == 3)) {
        FUN_005a3160(index, (PlrView *)world);
      }
      continue;
    }
    if (changed) {
      continue;
    }
    if (player != 0) {
      if (!(player->flags1fc & 0x80)) {
        continue;
      }
      if (g_unk00960484 != -1 && player->context == g_unk00960484) {
        continue;
      }
    }
    if (!(pad->digital_buttons_pressed & g_unk0095f724)) {
      if (GetMenuID() != -1) {
        continue;
      }
      i32 escape = NuKeyboard_db(1);
      if (keyboard_port >= 0) {
        if (!escape) {
          continue;
        }
      } else if (!escape && !NuKeyboard_db(14) && !NuKeyboard_db(197)) {
        continue;
      }
      g_unk009cae30 = 1;
    }
    if (player == 0 || NewMode != 0 || g_unk00aca89c != 0 ||
        g_unk00a97d70 != 0.0f || g_unk009cabf4 != 0 ||
        !(g_unk00a96020 > 0.0f) || world == 0 ||
        world->current_level == g_unk00aca8a8) {
      continue;
    }
    if (Paused == 0 && g_unk00ad69e4[GameMenuLevel].menu == -1 &&
        g_unk00acb788 == 0 && g_unk00acb714 == 0 && MiniCutCam == 0 &&
        memcard_autosavestarted == 0 && !(memcard_autosavepostdelay > 0.0f) &&
        !(memcard_autosavepredelay > 0.0f) && PickupFlickerFrame > 0) {
      PauseGame(player->gamepad - g_unk00a96388);
      changed = 1;
    } else if ((Paused != 0 || NetPaused != 0) &&
               (pause_i_pad == -1 || index == pause_i_pad)) {
      ResumeGame(1);
      RestoreOptions();
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005a3940
u16 GamePad_InputAngle(GameObject_s *object, GAMEPAD_s *pad) {
  if ((object->flags_low & 0x80) == 0 || object->sock_id == -1) {
    goto camera_relative;
  }
  if ((WORLD->sock_sys->sock[object->sock_id].flags & 0x40) != 0) {
    goto socket_relative;
  }

camera_relative:
  return pad->input_angle + GameCam->input_yaw;

socket_relative:
  return WORLD->sock_sys->sock[object->sock_id].input_yaw + object->yrot +
         pad->input_angle;
}

i32 Unk_00522300(u32 mask, u8 flags, i32 *out1, i32 *out2, i32 check);
void Unk_0051fd20(void);
i32 NuKeyboard_db(i32 key);
extern i32 g_unk00ab0950;
extern i32 g_unk00a9638c;
extern i32 g_unk00a963ec;
extern i32 g_unk00a963f0;
extern i32 g_unk00a97ba8;

// FUNCTION: LEGOBATMAN 0x005a39b0
i32 FUN_005a39b0(void) {
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  i32 skipped = 0;
  i32 pressed_device = 0;
  i32 kind;
  i32 value;
  i32 port;
  for (port = 0; port < 2; ++port) {
    ReadPad(port);
  }
  readpads_always = 0;
  if ((world == 0 && g_unk00ab0950 != 0) ||
      (world != 0 && world->current_level == g_unk00aca8a8)) {
    if (Unk_00522300(0, 0x1a, &kind, &value, 1) >= 0) {
      pressed_device = 1;
    }
  }
  if ((g_unk00a9638c & g_unk0095f750) != 0 || pressed_device != 0 ||
      (g_unk00a963ec & g_unk0095f750) != 0) {
    skipped = 1;
  }
  Unk_0051fd20();
  if (NuKeyboard_db(0x1c) != 0 || NuKeyboard_db(0x39) != 0) {
    skipped = 1;
  } else if (0 != NuKeyboard_db(1)) {
    skipped = 1;
  }
  if (skipped != 0) {
    for (port = 0; port < 2; ++port) {
      g_unk00a96388[port].buttons_held = g_unk00a96388[port].buttons_pressed =
          0;
    }
  }
  return skipped;
}

// FUNCTION: LEGOBATMAN 0x005a6550
TECHNO *Technos_FindControllingTechno(GameObject_s *object) {
  if (object != 0) {
    for (i32 index = 0; index < WORLD->ntechnos; ++index) {
      TECHNO *techno = &WORLD->technos[index];
      if (techno->target_mode == 1 && techno->controlled_object == object)
        return techno;
    }
  }
  return 0;
}

struct AISYS_s;
struct GIZMOSYS_s;
struct GIZMO_s;
struct nugscn_s;
struct nuhspecial_s;
// Views of TECHNO_s and the world as used by Technos_FindTgt.
struct TechnoTarget_s {
  u8 pad0[0x83];
  u8 target_mode; // 0x83
  u8 pad84[0x8c - 0x84];
  char target_name[0x20]; // 0x8c
  u8 special[0xc];        // 0xac
  void *controlled;       // 0xb8
};
struct TechnoWorld_s {
  u8 pad0[0x140];
  nugscn_s *scene; // 0x140
  u8 pad144[0x2b0c - 0x144];
  GIZMOSYS_s *gizmo_sys; // 0x2b0c
  u8 pad2b10[0x2bf8 - 0x2b10];
  AISYS_s *ai_sys; // 0x2bf8
};
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
GIZMO_s *GizmoFindByName(GIZMOSYS_s *sys, i32 type_id, char *name);
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);
void Unk_005a63b0(char *name);

// FUNCTION: LEGOBATMAN 0x005a65a0
void *Technos_FindTgt(TechnoTarget_s *techno) {
  void *target;
  if (techno == 0)
    return 0;
  if (techno->controlled != 0)
    return techno->controlled;
  switch (techno->target_mode) {
  case 1:
    techno->controlled = GetNamedGameObject(((TechnoWorld_s *)WORLD)->ai_sys,
                                            techno->target_name);
    if (techno->controlled == 0) {
      techno->target_mode = 0;
      Unk_005a63b0(techno->target_name);
      break;
    }
    return techno->controlled;
  case 2:
    techno->controlled = techno->special;
    if (NuSpecialFind(((TechnoWorld_s *)WORLD)->scene,
                      (nuhspecial_s *)techno->special, techno->target_name,
                      0) == 0) {
      techno->controlled = 0;
      techno->target_mode = 0;
      Unk_005a63b0(techno->target_name);
      break;
    }
    return techno->controlled;
  case 3:
    techno->controlled = GizmoFindByName(((TechnoWorld_s *)WORLD)->gizmo_sys,
                                         -1, techno->target_name);
    if (techno->controlled == 0) {
      techno->target_mode = 0;
      Unk_005a63b0(techno->target_name);
      break;
    }
    return techno->controlled;
  case 0:
    target = GetNamedGameObject(((TechnoWorld_s *)WORLD)->ai_sys,
                                techno->target_name);
    if (target == 0) {
      target = GizmoFindByName(((TechnoWorld_s *)WORLD)->gizmo_sys, -1,
                               techno->target_name);
      if (target == 0) {
        if (NuSpecialFind(((TechnoWorld_s *)WORLD)->scene,
                          (nuhspecial_s *)techno->special, techno->target_name,
                          0) == 0) {
          techno->target_mode = 0;
          techno->controlled = 0;
          return 0;
        }
        techno->controlled = techno->special;
        techno->target_mode = 2;
        return techno->special;
      }
      techno->controlled = target;
      techno->target_mode = 3;
      return target;
    }
    techno->controlled = target;
    techno->target_mode = 1;
    return target;
  default:
    techno->target_mode = 0;
    Unk_005a63b0(0);
    break;
  }
  return 0;
}

struct GIZOBSTACLE_s;
void GizObstacle_SetTechnoControlled(GIZOBSTACLE_s *obstacle, f32 control);
void Hint_SetComplete(i32 id);

void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 current, i32 a);
// GLOBAL: LEGOBATMAN 0x0095f72c
extern u32 g_unk0095f72c;
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;
// GLOBAL: LEGOBATMAN 0x0095ff24
extern i32 g_unk0095ff24;
// GLOBAL: LEGOBATMAN 0x00960e00
extern i32 g_unk00960e00;
// GLOBAL: LEGOBATMAN 0x00a97dbc
extern f32 g_unk00a97dbc[];
// GLOBAL: LEGOBATMAN 0x008513f0
extern f64 g_unk008513f0;
// GLOBAL: LEGOBATMAN 0x0085158c
extern f32 g_unk0085158c;

// FUNCTION: LEGOBATMAN 0x005a6750
// Per-frame update of a techno's analogue control value (t+0x74) from the
// controlling object's pad.
void FUN_005a6750(char *t, char *o) {
  *(f32 *)(t + 0x74) = 0.0f;
  i32 linked = 0;
  i32 hold = 0;
  if (o != 0) {
    if ((o[0x1fc] & 0x80) == 0 && o[0x1420] == 2) {
      *(f32 *)(t + 0x74) = 1.0f;
    } else {
      i32 **gizmo = *(i32 ***)(t + 0xb8);
      if (gizmo != 0 && t[0x83] == 3 && ((u8 *)gizmo)[6] == g_unk0095ff24) {
        char *g = *(char **)gizmo;
        linked = *(i32 *)(*(char **)(g + 0x34) + 0x18);
        if ((t[0x84] & 1) == 0 && g[0xc4] == 4) {
          hold = 1;
        }
      }
      switch (*(u8 *)(t + 0x82)) {
      case 0: {
        u32 b = g_unk0095f730;
        u32 m = *(u32 *)(*(char **)(o + 0x112c) + 4) & (g_unk0095f72c | b);
        if (m == b) {
          *(f32 *)(t + 0x74) = 1.0f;
        } else if (m == g_unk0095f72c) {
          *(f32 *)(t + 0x74) = -1.0f;
          if ((t[0x84] & 1) == 0) {
            Hint_SetComplete(g_unk00960e00);
          }
        } else if (hold && linked != 0) {
          *(f32 *)(t + 0x74) = -1.0f;
          t[0x8b] |= 0x20;
        }
        break;
      }
      case 1:
        *(f32 *)(t + 0x74) = (*(char **)(o + 0x112c))[0x5a] & 8 ? 1.0f : 0.0f;
        break;
      case 2:
        if ((*(u8 *)(*(char **)(t + 0x78) + 0x12) & 0x10) != 0) {
          u32 m = *(u32 *)(*(char **)(o + 0x112c) + 4) &
                  (g_unk0095f72c | g_unk0095f730);
          if (m == g_unk0095f730) {
            *(f32 *)(t + 0x74) = 1.0f;
          } else if (m == g_unk0095f72c) {
            *(f32 *)(t + 0x74) = -1.0f;
            if ((t[0x84] & 1) == 0) {
              Hint_SetComplete(g_unk00960e00);
            }
          }
        }
        if (*(f32 *)(t + 0x74) == 0.0f) {
          f32 a = *(f32 *)(*(char **)(o + 0x112c) + 0x3c);
          *(f32 *)(t + 0x74) = a;
          if (a == 0.0f && hold && linked != 0) {
            t[0x8b] |= 0x20;
            *(f32 *)(t + 0x74) = -1.0f;
          }
          if ((*(u32 *)(o + 0x9e4) & 0x200000) != 0) {
            *(f32 *)(t + 0x74) = -*(f32 *)(t + 0x74);
          }
        }
        break;
      case 3:
        *(f32 *)(t + 0x74) = *(f32 *)(*(char **)(o + 0x112c) + 0x30);
        break;
      case 4:
        *(f32 *)(t + 0x74) = *(f32 *)(*(char **)(o + 0x112c) + 0x2c);
        break;
      }
    }
  }
  if ((t[0x84] & 1) != 0 && *(f32 *)(t + 0x74) < 0.0f) {
    *(f32 *)(t + 0x74) = 0.0f;
  }
  if (*(char **)(t + 0xb8) == 0) {
    Technos_FindTgt((TechnoTarget_s *)t);
  }
  if (t[0x83] == 3 && (*(u8 *)(*(char **)(t + 0xb8) + 6)) == g_unk0095ff24) {
    char *g = **(char ***)(t + 0xb8);
    if (t[0x82] == 2 && o != 0 && (o[0x24c] == 0 || o[0x24c] == 1)) {
      f32 step;
      if (((*(u8 *)(*(char **)(t + 0x78) + 0x12) & 0x10) != 0 &&
           (*(u32 *)(*(char **)(o + 0x112c) + 4) &
            (g_unk0095f72c | g_unk0095f730)) != 0) ||
          *(f32 *)(*(char **)(o + 0x112c) + 0x3c) != 0.0f) {
        step = FRAMETIME * g_unk008513f0;
      } else {
        step = FRAMETIME + FRAMETIME;
      }
      g_unk00a97dbc[o[0x24c]] =
          SeekLinearF(g_unk00a97dbc[o[0x24c]], *(f32 *)(t + 0x74), step);
      GizObstacle_SetTechnoControlled((GIZOBSTACLE_s *)g,
                                      g_unk00a97dbc[o[0x24c]]);
    } else {
      GizObstacle_SetTechnoControlled((GIZOBSTACLE_s *)g, *(f32 *)(t + 0x74));
    }
    if (g[0xc4] != 4 && o != 0 && *(i32 *)(*(char **)(g + 0x34) + 0x18) == 2) {
      o[0x9db] = -1;
      if (*(f32 *)(t + 0x6c) > 0.0f) {
        GameCam_Blend(GameCam, g_unk0085158c, 0.0f, 1);
      }
      if ((t[0x84] & 8) != 0) {
        t[0x8b] &= 0xfe;
      }
    }
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_gamepads_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
}
