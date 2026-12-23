// gameapi/unk_005d4570.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "area_unk.h"
#include "gameapi_types.h"

// FUNCTION: LEGOBATMAN 0x005d4570
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005d4610
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005d4570(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  NuVec4Set(v, a, a, a, a);
}

#include <stddef.h>

#include "../nu2api/nucore/nustring.h"

i32 Text_ExpandButtonString(char *input, char *output);

// from saga-pc legoapi/text.cpp
// FUNCTION: LEGOBATMAN 0x005d4630
void Text_ExpandAllButtonStrings(char *input, char *output) {
  char token[256];
  char expanded[64];

  *output = '\0';
  while (*input != '\0') {
    i32 token_length;
    if (*input == '[') {
      token[0] = *input;
      token_length = 1;
      while (input[token_length] != '\0' && input[token_length] != ']') {
        token[token_length] = input[token_length];
        ++token_length;
      }
      if (input[token_length] != '\0') {
        token[token_length++] = ']';
        token[token_length] = '\0';
        token_length = NuStrLen(token);
        if (token_length > 0 && Text_ExpandButtonString(token, expanded) != 0) {
          char *character = expanded;
          while (*character != '\0') {
            *output = *character;
            output[1] = '\0';
            ++character;
            ++output;
          }
          NuStrCat(output, expanded);
          input += token_length;
          continue;
        }
      }
      *output = *input;
      output[1] = '\0';
      ++output;
      ++input;
    } else {
      *output = *input;
      output[1] = '\0';
      ++output;
      ++input;
    }
  }
  *output = '\0';
}

// TCS layout, from saga-pc legoapi/menus/core/hint.h

// TCS layout, from saga-pc legoapi/menus/core/hint.h

// from saga-pc legoapi/hint.cpp
// FUNCTION: LEGOBATMAN 0x005d4750
i32 Hint_CurrentId(void) {
  return hintsys.active_hint != NULL ? hintsys.active_hint->id : -1;
}

// FUNCTION: LEGOBATMAN 0x005d4770
HINT *Hint_FindHint(i32 id) {
  HINT *h;
  if (id != -1) {
    h = hintsys.hints;
    if (h != NULL) {
      while (h->id != -1) {
        if (h->id == id) {
          return h;
        }
        h++;
      }
    }
  }
  return NULL;
}

extern HINT *g_unk00ac6f24;
extern char **TTab;

// FUNCTION: LEGOBATMAN 0x005d47b0
i32 Hint_isAvailable(i32 id) {
  HINT *h;
  if (g_unk00ac6f24 == NULL || g_unk00ac6f24->id != id) {
    if (id >= 0 && TTab[id] != NULL) {
      h = Hint_FindHint(id);
      if (h != NULL && h->unknown_15[1] == 0 && !(h->cooldown > 0.0f)) {
        return 1;
      }
    }
  }
  return 0;
}

extern i32 g_unk00ac6f20;

// FUNCTION: LEGOBATMAN 0x005d4800
u32 Hint_isComplete(i32 id) {
  if (g_unk00ac6f20 != 0) {
    HINT *h = Hint_FindHint(id);
    if (h != NULL) {
      return ((u8 *)h)[0x16];
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005d4830
unsigned int Unk_GetByte16_005d4830(const unsigned char *p) { return p[0x16]; }

struct IDISPLAY;
class InteractiveDisplayManager {
public:
  static IDISPLAY *IsDisplayOfClassInteractiveMode(char const *name);
};
f32 CurrentHintAlpha(void);
void Text_ExpandAllButtonStrings(char *src, char *dst);
float NuFmod(float a, float b);
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha);
i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y,
                             f32 scale_z, u16 rotate_x, u16 rotate_y,
                             u16 rotate_z, nuhspecial_s *special,
                             i32 rotate_order);
// GLOBAL: LEGOBATMAN 0x00a97d70
extern f32 g_unk00a97d70; // FadeSys.fade
// GLOBAL: LEGOBATMAN 0x00943814
extern f32 g_unk00943814; // ICONX
// GLOBAL: LEGOBATMAN 0x00a95ff8
extern f32 g_unk00a95ff8;
// GLOBAL: LEGOBATMAN 0x00a96020
extern f32 g_unk00a96020;
// GLOBAL: LEGOBATMAN 0x00ad697c
extern f32 SmartTextLongestWidth;
// GLOBAL: LEGOBATMAN 0x00960ed8
extern u8 g_unk00960ed8[][3]; // HintRGB
// GLOBAL: LEGOBATMAN 0x009631e0
extern i32 g_unk009631e0;
// GLOBAL: LEGOBATMAN 0x009631e4
extern i32 g_unk009631e4;
// GLOBAL: LEGOBATMAN 0x009631e8
extern i32 g_unk009631e8;

// from saga-pc legogame/gamehint.cpp (DrawHint_LSW)
// FUNCTION: LEGOBATMAN 0x005d4840
void DrawHint_005d4840(HINT *hint, i32 max_lines) {
  f32 alpha;
  nuvec_s position;
  f32 icon_x;
  f32 pulse;
  f32 base;
  f32 wave_x;
  i32 alignment;
  i32 colour_index;
  i32 red;
  i32 green;
  i32 blue;
  char expanded[1024];
  if (InteractiveDisplayManager::IsDisplayOfClassInteractiveMode(
          "ShopComputer") ||
      hint == NULL || g_unk00a97d70 != 0.0f) {
    return;
  }
  alpha = CurrentHintAlpha();
  if (!(alpha > 0.0f)) {
    return;
  }
  position.y =
      (g_unk00960894->current_level->flags & 0x400) != 0 ? 0.0f : -0.7f;
  if ((hint->flags & 2) != 0) {
    alignment = 0;
    position.x = 0.0f;
  } else {
    alignment = 2;
    position.x = (f32)((f64)(-g_unk00943814) + (f64)0.09f);
  }
  icon_x = -g_unk00943814;
  if (TTab[hint->id] != NULL) {
    Text_ExpandAllButtonStrings(TTab[hint->id], expanded);
    pulse = NuSinApprox(
                (u16)(i32)((f64)NuFmod(g_unk00a95ff8, 0.5f) * 2.0 * 65536.0)) *
                0.5 +
            0.5;
    colour_index = hint->colour_index;
    if (hint->colour_index == -1) {
      colour_index = hintsys.state;
    }
    base = (f32)g_unk00960ed8[colour_index][0];
    red =
        (i32)((((f64)base + 255.0) * 0.5 - (f64)base) * (f64)pulse + (f64)base);
    base = (f32)g_unk00960ed8[colour_index][1];
    green =
        (i32)((((f64)base + 255.0) * 0.5 - (f64)base) * (f64)pulse + (f64)base);
    base = (f32)g_unk00960ed8[colour_index][2];
    blue =
        (i32)((((f64)base + 255.0) * 0.5 - (f64)base) * (f64)pulse + (f64)base);
    if (max_lines == -1) {
      max_lines = 3;
    }
    if (alignment == 0) {
      SmartTextEx(expanded, position.x, position.y, 1.0f, 0.5f, 0.5f, 0.5f, 0,
                  red, green, blue, 1.4f, max_lines, NULL, 0,
                  (u8)(i32)((f64)alpha * 128.0));
      icon_x = (f32)(-((f64)SmartTextLongestWidth * 0.5) - (f64)0.075f);
    } else {
      SmartTextEx(expanded, position.x, position.y, 1.0f, 0.5f, 0.5f, 0.5f,
                  alignment, red, green, blue,
                  (f32)(2.0 - (1.0 + (f64)position.x) - (f64)0.15f), max_lines,
                  NULL, 0, (u8)(i32)((f64)alpha * 128.0));
    }
  }
  i32 obj = g_unk009631e0;
  if (obj != -1 && g_unk00960894->lev_objs[g_unk009631e0].active == 0) {
    obj = -1;
  }
  if (g_unk00960894->area != NULL) {
    if ((g_unk00960894->area->flags & 0x4000) != 0 && g_unk009631e4 != -1 &&
        g_unk00960894->lev_objs[g_unk009631e4].active != 0) {
      obj = g_unk009631e4;
    } else if ((g_unk00960894->area->flags & 0x8000) != 0 &&
               g_unk009631e8 != -1 &&
               g_unk00960894->lev_objs[g_unk009631e8].active != 0) {
      obj = g_unk009631e8;
    }
  }
  if (obj == -1) {
    return;
  }
  wave_x = (f32)(((f64)icon_x - (f64)-1.1f) *
                     (f64)NuSinApprox((i32)((f64)alpha * 16384.0)) -
                 (f64)1.1f);
  DrawPanel3DObjectNoAlpha(
      wave_x, position.y, 1.0f, 0.5f, 0.5f, 0.5f, 0,
      (u16)(i32)((f64)NuFmod(g_unk00a96020, 2.5f) / 2.5 * 65536.0), 0,
      &g_unk00960894->lev_objs[obj].special, 2);
  if (alignment == 0) {
    DrawPanel3DObjectNoAlpha(
        -wave_x, position.y, 1.0f, 0.5f, 0.5f, 0.5f, 0,
        (u16)(i32)((f64)NuFmod(g_unk00a96020, 2.5f) / 2.5 * 65536.0), 0,
        &g_unk00960894->lev_objs[obj].special, 2);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/hint.cpp
// FUNCTION: LEGOBATMAN 0x005d4d70
extern "C" void HintSys_Dismiss(void) {
  hintsys.state = 2;
  hintsys.display_elapsed = 0.0f;
  hintsys.active_hint = NULL;
}

// from saga-pc legoapi/hint.cpp
extern void *g_unk00ac6f00;
extern i32 g_unk00ac6f20, g_unk00ac6f2c, g_unk00ac6f30;
extern u8 g_unk00ac6f29;
extern f32 g_unk00ac6f34;

// FUNCTION: LEGOBATMAN 0x005d4d90
void HintSys_Setup_005d4d90(void *fn, i32 a, i32 b, i32 c) {
  g_unk00ac6f00 = fn;
  if (fn == 0) {
    g_unk00ac6f00 = (void *)DrawHint_005d4840;
  }
  g_unk00ac6f34 = 0.0f;
  g_unk00ac6f20 = a;
  g_unk00ac6f2c = b;
  g_unk00ac6f30 = c;
  g_unk00ac6f29 = 2;
  g_unk00ac6f24 = 0;
}

// from saga-pc legoapi/hint.cpp
// FUNCTION: LEGOBATMAN 0x005d4de0
void Hint_CancelCurrent(void) {
  HINT *hint = hintsys.active_hint;
  if (hint != NULL) {
    if (hint->display_duration != 0.0f &&
        (f64)hint->display_duration - 0.5 > hintsys.display_elapsed) {
      hintsys.display_elapsed = (f32)((f64)hint->display_duration - 0.5);
    }
    hint->cooldown = 0.0f;
  }
}

// from saga-pc legoapi/hint.cpp
// FUNCTION: LEGOBATMAN 0x005d4e20
void Hint_Reset(void) {
  HINT *hint = hintsys.hints;
  if (hint == NULL) {
    return;
  }
  while (hint->id != -1) {
    hint->cooldown = 0.0f;
    ++hint;
  }
  hintsys.display_elapsed = 0.0f;
  hintsys.state = 2;
  hintsys.alpha = 0.0f;
  hintsys.active_hint = NULL;
}

struct HintEnt005d4ee0 {
  i16 id;
  char pad2[0x12];
  i16 f14;
  u8 f16;
  char pad17[5];
};

// FUNCTION: LEGOBATMAN 0x005d4e60
void Hint_ResetHint(i32 hint_id, i32 reset_completed) {
  HintEnt005d4ee0 *hint = (HintEnt005d4ee0 *)g_unk00ac6f20;
  if (hint == 0) {
    return;
  }
  while (hint->id != -1) {
    if (hint->id == hint_id) {
      if (reset_completed == 1) {
        hint->f16 = 0;
      }
      g_unk00ac6f34 = 0.0f;
      return;
    }
    ++hint;
  }
}

// FUNCTION: LEGOBATMAN 0x005d4ea0
void Hint_ClearHintsAndDoneFlags(void) {
  HintEnt005d4ee0 *e = (HintEnt005d4ee0 *)g_unk00ac6f20;
  g_unk009c9f54 = 0;
  g_unk009c9f50 = 0;
  if (e != 0) {
    while (e->id != -1) {
      e->f16 = 0;
      e->f14 = 0;
      e++;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005d4ee0
void Unk_005d4ee0() {
  HintEnt005d4ee0 *e = (HintEnt005d4ee0 *)g_unk00ac6f20;
  g_unk009c9f54 = 0;
  g_unk009c9f50 = 0;
  if (e != 0) {
    while (e->id != -1) {
      e->f16 = 0;
      e->f14 = 0;
      e++;
    }
  }
}

// from saga-pc legoapi/hint.cpp
// FUNCTION: LEGOBATMAN 0x005d4f20
extern "C" void Hint_SaveBits(i32 index, i32 set) {
  i32 word = index / 32;
  if (word < hintsys.save_word_count) {
    if (set == 1) {
      hintsys.save_bits[word] |= 1 << (index & 31);
    } else {
      hintsys.save_bits[word] &= ~(1 << (index & 31));
    }
  }
}

// from saga-pc legoapi/hint.cpp
// FUNCTION: LEGOBATMAN 0x005d4f60
void Hint_SaveGameState(HINT *hint) {
  HINT *candidate;
  i32 index;
  if (hintsys.hints == NULL || hintsys.save_bits == NULL) {
    return;
  }
  for (candidate = hintsys.hints, index = 0; candidate->id != -1;
       ++candidate, ++index) {
    if ((u16)candidate->id == (u16)hint->id) {
      if (index / 32 < hintsys.save_word_count) {
        hintsys.save_bits[index / 32] |= 1u << (index & 31);
      }
      return;
    }
  }
}

// from saga-pc legoapi/hint.cpp
// FUNCTION: LEGOBATMAN 0x005d4fd0
void Hint_SaveAllGameState(void) {
  HINT *hint = hintsys.hints;
  i32 index;
  if (hint == NULL || hintsys.save_bits == NULL) {
    return;
  }
  for (index = 0; hint->id != -1; ++hint, ++index) {
    if (((u8 *)hint)[0x16]) {
      Hint_SaveBits(index, 1);
    } else {
      Hint_SaveBits(index, 0);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005d5050
void Unk_005d5050() {
  HintEnt005d4ee0 *e = (HintEnt005d4ee0 *)g_unk00ac6f20;
  if (e != 0 && g_unk00ac6f2c != 0) {
    i32 i = 0;
    while (e->id != -1) {
      i32 word = i / 32;
      if (word >= g_unk00ac6f30) {
        break;
      }
      e->f16 = (((u32 *)g_unk00ac6f2c)[word] & (1 << (i % 32))) != 0;
      e++;
      i++;
    }
  }
}

// from saga-pc legoapi/hint.cpp
// FUNCTION: LEGOBATMAN 0x005d50c0
void Hint_Draw(i32 viewport) {
  if (hintsys.active_hint != NULL && hintsys.draw_fn != NULL) {
    hintsys.draw_fn(hintsys.active_hint, viewport);
  }
}

void Hint_SetHint(HINT *, i32, i32);

HINT *Hint_FindHint(i32);

extern char **TTab;

extern float g_HintFloat_00ac6f38;
// FUNCTION: LEGOBATMAN 0x005d50e0
void Unk_ClearHintFloat_005d50e0(void) { g_HintFloat_00ac6f38 = 0.0f; }

extern HINT g_unk00ac6f04;

// FUNCTION: LEGOBATMAN 0x005d50f0
void FUN_005d50f0(i16 id, f32 duration, f32 repeat) {
  g_unk00ac6f04.id = id;
  g_unk00ac6f04.display_duration = duration;
  g_unk00ac6f04.repeat_delay = repeat;
  g_unk00ac6f04.flags = 0;
  g_unk00ac6f04.colour_index = -1;
  g_unk00ac6f04.cooldown = 0.0f;
  g_unk00ac6f04.price = 0;
  g_unk00ac6f04.update_fn = 0;
  *(u16 *)&g_unk00ac6f04.completed = 0;
  g_unk00ac6f04.unknown_15[1] = 0;
  g_unk00ac6f24 = &g_unk00ac6f04;
}

struct Unk5d51e0Hint {
  char pad0[2];
  u8 flags;
  char pad3[0x9];
  f32 repeat_delay;
  char pad10[4];
  u16 count;
  u8 completed;
  char pad17;
  f32 cooldown;
};
extern f32 g_unk00ac6f38;

struct Sel005d5150 {
  char pad0[2];
  char kind;
  char pad1;
  void *p;
};
extern char *Game_AreaSave;
i32 Game_100PercentComplete();
int CollectIDUnlocked(int);
int FUN_0040189d();

// FUNCTION: LEGOBATMAN 0x005d5150
int FUN_005d5150(Sel005d5150 *s) {
  char k = s->kind;
  if (k == 1) {
    if (s->p != 0) {
      char *a = *(char **)s->p;
      if (a != 0) {
        if (Game_AreaSave[(unsigned)(unsigned char)a[0x84] * 12 + 3] == 0) {
          return 0;
        }
      }
    }
  } else if (k == 2) {
    unsigned short *q = (unsigned short *)s->p;
    if (q != 0 && *q != 0xffff) {
      if (CollectIDUnlocked((short)*q) == 0) {
        return 0;
      }
    }
  } else if (k == 3) {
    if (Game_100PercentComplete() == 0) {
      return 0;
    }
  } else if (k == 4) {
    if (Game_100PercentComplete() == 0) {
      return 0;
    }
    if (FUN_0040189d() == 0) {
      return 0;
    }
  }
  return 1;
}
// write it here

// FUNCTION: LEGOBATMAN 0x005d51e0
void FUN_005d51e0(Unk5d51e0Hint *h, i32 force, i32 arg3) {
  if (g_unk00ac6f24 != NULL && (Unk5d51e0Hint *)g_unk00ac6f24 == h) {
    return;
  }
  if (h != NULL) {
    if (force == 0) {
      if (h->completed != 0 && arg3 == 0) {
        return;
      }
      if (h->cooldown > 0.0f) {
        return;
      }
    }
    g_unk00ac6f38 = g_unk00ac6f34 = 0.0f;
  } else {
    g_unk00ac6f24 = NULL;
    return;
  }
  g_unk00ac6f24 = (HINT *)h;
  if (force == 0) {
    h->count += 1;
    if (h->flags & 1) {
      h->completed = 1;
      Hint_SaveGameState((HINT *)h);
    }
  }
  i32 r;
  do {
    r = qrand() / 0x4000;
  } while (r == g_unk00ac6f29);
  g_unk00ac6f29 = (u8)r;
  g_unk00ac6f38 = 0.0f;
  h->cooldown = h->repeat_delay;
}

// from saga-pc legoapi/hint.cpp
// FUNCTION: LEGOBATMAN 0x005d52a0
void Hint_SetHintFromId(i32 hint_id, i32 force, i32 allow_completed) {
  HINT *hint;
  if (hintsys.active_hint != NULL && hintsys.active_hint->id == hint_id) {
    return;
  }
  if (hint_id < 0 || TTab[hint_id] == NULL) {
    hintsys.active_hint = NULL;
    return;
  }
  hint = Hint_FindHint(hint_id);
  if (hint != NULL) {
    Hint_SetHint(hint, force, allow_completed);
  }
}

struct Unk005d5330View {
  char pad[0x14];
  u16 f14;
  u8 f16;
};

// FUNCTION: LEGOBATMAN 0x005d52f0
void Hint_SetComplete(i32 id) {
  if (id != -1) {
    Unk005d5330View *h = (Unk005d5330View *)Hint_FindHint(id);
    if (h != NULL && h->f16 == 0 && h->f14 != 0) {
      h->f16 = 1;
      Hint_SaveGameState((HINT *)h);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005d5330
void Unk_005d5330(Unk005d5330View *h) {
  if (h != NULL && h->f16 == 0 && h->f14 != 0) {
    h->f16 = 1;
    Hint_SaveGameState((HINT *)h);
  }
}

struct MISSIONSYS_s;
struct MISSIONDATA_s;
MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);
WORLDINFO_s *WorldInfo_CurrentlyActive();
i32 GetMenuID();
float SeekLinearF(float current, float target, float step);

// GLOBAL: LEGOBATMAN 0x00960d94
extern i32 g_unk00960d94;
extern i32 CUTSTOPGAME;
extern i32 MiniCutCam;
extern i32 g_unk00ab0898;
extern i32 BonusArea;
extern i32 ChallengeMode;
extern f32 g_unk00a97d70;
extern f32 g_unk00aca890;
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00acb6c4
extern i32 (*g_unk00acb6c4)(void);
// GLOBAL: LEGOBATMAN 0x00ac6f44
extern f32 (*g_unk00ac6f44)(void);

// from saga-pc legoapi/hint.cpp (Hint_Process)
// STUB: LEGOBATMAN 0x005d5360
void FUN_005d5360(f32 elapsed) {
  i32 available = 1;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  HINT *hint;
  f32 target;
  f32 step;

  if (hintsys.hints == NULL) {
    return;
  }

  if (g_unk00960d94 == 0 || CUTSTOPGAME != 0 || MiniCutCam == 1 ||
      MiniCutCam == 2 || MiniCutCam == 3 || g_unk00ab0898 != 0 ||
      BonusArea != 0 ||
      (world->area != NULL && (world->area->flags & 0x104) != 0) ||
      GetMenuID() != -1 || g_unk00a97d70 != 0.0f ||
      (world->area != NULL && (world->area->flags & 0x40) != 0 &&
       g_unk00acb6c4 != NULL && g_unk00acb6c4() != 0)) {
    available = 0;
  }
  if (ChallengeMode != 0 || Mission_Active(NULL) != NULL ||
      g_unk00aca890 > 0.0f) {
    available = 0;
  }
  if (g_unk00a97d70 != 0.0f) {
    available = 0;
  }

  for (hint = hintsys.hints; hint->id != -1; ++hint) {
    if (hintsys.active_hint != hint && hint->cooldown > 0.0f) {
      hint->cooldown -= elapsed;
    }
    if (!available || hintsys.active_hint != NULL || hint->unknown_15[1] != 0 ||
        hint->update_fn == NULL) {
      continue;
    }
    if (hint->update_fn(hint) == 0 || hint->cooldown > 0.0f ||
        hint->unknown_15[1] == 1 ||
        ((world->current_level->flags & 0x1000000) != 0 &&
         (hint->flags & 4) == 0)) {
      continue;
    }
    FUN_005d51e0((Unk5d51e0Hint *)hint, 0, 0);
  }

  target = g_unk00aca890 > 0.0f
               ? 0.0f
               : (g_unk00ac6f44 != NULL ? g_unk00ac6f44() : 1.0f);
  step = FRAMETIME * 3.0;
  hintsys.alpha = SeekLinearF(hintsys.alpha, target, step);
  hint = hintsys.active_hint;
  if (hint != NULL) {
    hintsys.display_elapsed += elapsed;
    if (hint->display_duration > 0.0f &&
        hintsys.display_elapsed >= hint->display_duration) {
      hintsys.active_hint = NULL;
    }
  }
}
