// gameapi/unk_00651200.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "gameapi_types.h"
#include "sfx_unk.h"

// FUNCTION: LEGOBATMAN 0x00651200
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00651220
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006512c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00651200(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  NuVec4Set(v, a, a, a, a);
}

#include <stddef.h>
#include <stdio.h>

// GLOBAL: LEGOBATMAN 0x00ad1a70
extern f32 CreditsAlpha;

// GLOBAL: LEGOBATMAN 0x00ad1a6c
extern i32 CreditsFlag;

static f32 Credits_Duration = 120.0f;

struct CreditsType {
  const char *name;
  i32 data[3];
  f32 width; // 0x10
  i32 data14;
};

extern CreditsType CreditsTypes[6];

// FUNCTION: LEGOBATMAN 0x006512e0
CreditsType *CreditsFindType(const char *name) {
  for (i32 i = 0; i < 6; i++) {
    if (NuStrICmp(CreditsTypes[i].name, name) == 0) {
      return &CreditsTypes[i];
    }
  }
  return NULL;
}

// GLOBAL: LEGOBATMAN 0x00ad1a60
extern f32 CreditsTime;
// GLOBAL: LEGOBATMAN 0x00ad1a68
extern f32 CreditsFinishedTime;
extern void *LastLData;
extern void *STATUS_LDATA;
void BackDrop_ResetColours(void);

struct CreditsEntry {
  char *name;
  f32 x, y, z;
  u8 b10, b11, b12, b13, b14;
  signed char type; // 0x15
  u16 flags;
};

void *GameBufferAlloc(void *buf, void *buf_end, i32 size);

struct Unk651330Parser {
  char pad0[0x910];
  char *word;
};
i32 NuFParGetWord(Unk651330Parser *parser);

// FUNCTION: LEGOBATMAN 0x00651330
static void FUN_00651330(Unk651330Parser *parser, u8 *out, i32 value) {
  if (NuFParGetWord(parser) != 0) {
    f32 scale = NuAToF(parser->word);
    if (scale > 1.0f) {
      scale = 1.0f;
    } else if (scale < 0.0f) {
      scale = 0.0f;
    }
    if (value > 0xff) {
      value = 0xff;
    } else if (value < 0) {
      value = 0;
    }
    *out = (u8)(i32)((f32)value * scale);
  }
}

// Keeps FUN_00651330 alive and static until its caller is in this file.
void Unk_InlineUser_00651330(Unk651330Parser *parser, i32 *values, u8 *out) {
  FUN_00651330(parser, out, values[0]);
  FUN_00651330(parser, out + 1, values[1]);
  FUN_00651330(parser, out + 2, values[2]);
}

// FUNCTION: LEGOBATMAN 0x006513e0
static char *CreditsCopyString(char *text, void *buf, void *buf_end) {
  char *copy = NULL;
  i32 length = NuStrLen(text);
  if (length != 0) {
    copy = (char *)GameBufferAlloc(buf, buf_end, length + 1);
    NuStrCpy(copy, text);
  }
  return copy;
}

// Keeps CreditsCopyString alive and static until its callers are in this file.
void Unk_InlineUser_006513e0(char **text, void *buf, void *buf_end) {
  text[0] = CreditsCopyString(text[0], buf, buf_end);
  text[1] = CreditsCopyString(text[1], buf, buf_end);
}

// FUNCTION: LEGOBATMAN 0x00651420
static void FUN_00651420(CreditsEntry *e, const char *name, f32 x, f32 y, f32 z,
                         u8 b0, u8 b1, u8 b2, u8 b3, u8 b4, void *buf,
                         void *buf_end) {
  char *s = NULL;
  i32 len = NuStrLen(name);
  if (len != 0) {
    s = (char *)GameBufferAlloc(buf, buf_end, len + 1);
    NuStrCpy(s, name);
  }
  e->x = x;
  e->y = y;
  e->z = z;
  e->flags &= ~1;
  e->name = s;
  e->b10 = b0;
  e->b11 = b1;
  e->b12 = b2;
  e->b13 = b3;
  e->b14 = b4;
}

// Keeps FUN_00651420 alive and static until its caller (0x6514a0) is in this
// file.
void Unk_InlineUser_00651420(CreditsEntry *e, const char *name, f32 x, f32 y,
                             f32 z, u8 *c, void *buf, void *buf_end) {
  FUN_00651420(e, name, x, y, 0.0f, c[0x10], c[0x11], c[0x12], c[0x13], 1, buf,
               buf_end);
  FUN_00651420(e + 1, name, z, y, x, c[0x10], c[0x11], c[0x12], c[0x13], 1, buf,
               buf_end);
}

// FUNCTION: LEGOBATMAN 0x00651c90
void Credits_Init(void) {
  CreditsAlpha = 1.0f;
  CreditsTime = 0.0f;
  CreditsFinishedTime = 0.0f;
  CreditsFlag = 0;
  if (LastLData != STATUS_LDATA) {
    BackDrop_ResetColours();
  }
}

struct WORLDINFO_s;
struct TextFontView;
struct TextResetView;
i32 Text_SelectFont(TextFontView *t);
void TextResetState_0059ef00(TextResetView *view);
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha);
// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *g_unk00960894;
// GLOBAL: LEGOBATMAN 0x00ad1a64
extern f32 CreditsSize;
extern void *Game_CompletionSave;
extern i32 COMPLETIONPOINTS;

// FUNCTION: LEGOBATMAN 0x00651cd0
static void FUN_00651cd0(CreditsEntry *credit, f32 time) {
  char percentage[32];
  f32 x;
  if (CreditsFlag == 0) {
    x = time / Credits_Duration * CreditsSize;
    while (credit->name != NULL) {
      if (x >= credit->y && x <= credit->y + (f64)2.2f) {
        f32 y = (f32)(-1.0 - (credit->y - x));
        i32 alpha = (i32)(credit->b13 * CreditsAlpha);
        i32 red, green, blue;
        if (credit->flags & 1) {
          Text_SelectFont((TextFontView *)g_unk00960894);
          red = green = blue = 255;
        } else {
          red = credit->b10;
          green = credit->b11;
          blue = credit->b12;
        }
        SmartTextEx(credit->name, credit->x, y, 1.0f, credit->z, credit->z,
                    credit->z, credit->b14, red, green, blue,
                    CreditsTypes[credit->type].width, 1, NULL, 0, alpha);
        if (credit->flags & 1) {
          TextResetState_0059ef00((TextResetView *)g_unk00960894);
        }
      }
      credit++;
    }
  } else {
    i32 points = Game_CompletionSave != NULL ? *(u16 *)Game_CompletionSave : 0;
    sprintf(percentage, "%.1f%%", (f64)(points * 100) / COMPLETIONPOINTS);
    x = 0.0f;
    if (CreditsFlag == 1) {
      x = (f32)((f64)0.1f + (x - (f64)0.1f) * CreditsAlpha);
    } else if (CreditsFlag == 3) {
      x = (f32)(x - (1.0 - CreditsAlpha) * (f64)0.1f);
    }
    i32 alpha = (i32)(CreditsAlpha * 128.0);
    Text_SelectFont((TextFontView *)g_unk00960894);
    alpha = (i32)(alpha * 0.25);
    SmartTextEx(percentage, x, 0.0f, 1.0f, 1.75f, 1.75f, 1.75f, 0, 255, 191, 0,
                1.7f, 1, NULL, 0, alpha);
    TextResetState_0059ef00((TextResetView *)g_unk00960894);
  }
}

// Keeps FUN_00651cd0 alive and static until its caller (0x651f30) is in this
// file.
void Unk_InlineUser_00651cd0(CreditsEntry *credit, f32 time) {
  FUN_00651cd0(credit, time);
  FUN_00651cd0(credit, time);
}

struct MENU_s {
  u8 pad0[0x44];
  u32 buttons_pressed; // 0x44
};
struct FadeSystem {
  i32 SetFade(FADETYPE const &type, u32 frames);
  i32 f0;
  f32 fade; // 0x04
};
struct LEVELDATA_s;
struct OPTIONSSAVE_s;

// GLOBAL: LEGOBATMAN 0x00ab0578
extern OPTIONSSAVE_s *Game_OptionsSave;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00aca89c
extern LEVELDATA_s *g_unk00aca89c; // NewLData
// GLOBAL: LEGOBATMAN 0x00aca8b4
extern LEVELDATA_s *g_unk00aca8b4;
// GLOBAL: LEGOBATMAN 0x00acb6e0
extern LEVELDATA_s *g_unk00acb6e0;
// GLOBAL: LEGOBATMAN 0x00a97d6c
extern FadeSystem g_unk00a97d6c;
// GLOBAL: LEGOBATMAN 0x0095f750
extern i32 g_unk0095f750; // skip buttons

f32 SetMusicVolumeFromOptions0059f3c0(OPTIONSSAVE_s *options);
void legoSetMusicVolume(float v);
void MusicClearAll(void);
void FUN_0055acd0(void);

// FUNCTION: LEGOBATMAN 0x00651f50
void Credits_UpdateMenu(MENU_s *menu) {
  f32 volume = Game_OptionsSave != NULL
                   ? SetMusicVolumeFromOptions0059f3c0(Game_OptionsSave)
                   : 1.0f;
  f32 previous_time = CreditsTime;
  if (CreditsFlag != 0) {
    f32 progress;
    legoSetMusicVolume(0.0f);
    CreditsTime += FRAMETIME;
    switch (CreditsFlag) {
    case 1:
      if (previous_time < (f64)0.1f && CreditsTime >= (f64)0.1f) {
        music_man.StopAll(0);
        MusicClearAll();
        FUN_0055acd0();
      }
      if (CreditsTime >= 1.0f) {
        CreditsFlag = 2;
        GameAudio_PlaySfx(0x3e, NULL, 0, 0);
        progress = 1.0f;
      } else {
        progress = CreditsTime;
      }
      break;
    case 2:
      if (CreditsTime >= 3.0f) {
        CreditsFlag = 3;
        CreditsTime = 0.0f;
      }
      progress = 1.0f;
      break;
    default:
      if (CreditsTime >= 1.1f) {
        FADETYPE fade_type;
        if (g_unk00acb6e0 != NULL) {
          g_unk00aca89c = g_unk00acb6e0;
          g_unk00acb6e0 = NULL;
        } else {
          g_unk00aca89c = g_unk00aca8b4;
        }
        fade_type.type = 3;
        g_unk00a97d6c.SetFade(fade_type, 0);
      }
      progress = 1.0f - CreditsTime;
      if (progress < 0.0f) {
        progress = 0.0f;
      }
      break;
    }
    CreditsAlpha = NuSinApprox((i32)(progress * 16384.0));
  } else {
    if (g_unk00a97d6c.fade == 0.0f) {
      CreditsTime += FRAMETIME;
    }
    if (CreditsFinishedTime > 0.0f) {
      CreditsFinishedTime += FRAMETIME;
      if (CreditsFinishedTime >= 1.1f) {
        CreditsFlag = 1;
        CreditsAlpha = 0.0f;
        CreditsTime = 0.0f;
      }
      if (CreditsAlpha > 0.0f) {
        CreditsAlpha -= FRAMETIME;
        if (CreditsAlpha < 0.0f) {
          CreditsAlpha = 0.0f;
        }
      }
    } else if ((menu->buttons_pressed & g_unk0095f750) != 0 ||
               CreditsTime >= Credits_Duration) {
      CreditsFinishedTime = 0.001f;
    }
    legoSetMusicVolume(CreditsAlpha * volume);
  }
}

// from saga-pc legoapi/credits.cpp
// FUNCTION: LEGOBATMAN 0x00652200
void Credits_GetInfo(f32 *duration, i32 *flag, f32 *alpha) {
  if (duration != NULL) {
    *duration = Credits_Duration;
  }
  if (flag != NULL) {
    *flag = CreditsFlag;
  }
  if (alpha != NULL) {
    *alpha = CreditsAlpha;
  }
}
