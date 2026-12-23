// batman/unk_004dbbc0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include <string.h>

// FUNCTION: LEGOBATMAN 0x004dbbc0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004dbc80
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004dbca0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x004dbcd0
static void NuPrim2DAddCLR(u32 c);
// FUNCTION: LEGOBATMAN 0x004dbd60
static void NuPrimPushCoordSystemInline(i32 cs);
// FUNCTION: LEGOBATMAN 0x004dbd80
static void NuPrimPopCoordSystemInline(void);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004dbbc0(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_004dbcd0(f32 *v, i32 i) { NuPrim2DAddCLR((u32)i); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_004dbd60(f32 *v, i32 i) {
  NuPrimPushCoordSystemInline(i);
  NuPrimPopCoordSystemInline();
}

void Arcade_ResetPanel();

extern f32 goldbricktime;

extern f32 CoinTotalScale;

extern f32 cointotaltime;

extern f32 DrawCoinTotalTime;

extern f32 RedBrickScale;

extern f32 DrawRedBrickTime;

extern f32 redbrickslidetime;

extern f32 BuildUpScale;

extern f32 builduptime;

extern f32 DrawBuildUpTime;

extern f32 MiniKitScale;

extern f32 DrawMiniKitTime;

extern f32 statstime;

extern i32 dat_00aca904;
extern f32 dat_00aca890;

extern f32 g_unk009437d8;
extern f32 g_unk009437dc;
extern f32 g_unk009c8f24[];

// GLOBAL: LEGOBATMAN 0x00a958bc
extern i32 g_unk00a958bc;
// GLOBAL: LEGOBATMAN 0x00a958b8
extern i32 g_unk00a958b8;

// FUNCTION: LEGOBATMAN 0x004dbdb0
i32 Unk_004dbdb0(void) { return g_unk00a958bc - g_unk00a958b8; }

// GLOBAL: LEGOBATMAN 0x00a958c0
extern i32 g_unk00a958c0;

// FUNCTION: LEGOBATMAN 0x004dbdc0
i32 Unk_004dbdc0(void) { return g_unk00a958c0 - g_unk00a958b8; }

// FUNCTION: LEGOBATMAN 0x004dbdd0
f32 FUN_004dbdd0(i32 index) {
  if (index == -1) {
    return g_unk009437d8;
  }
  if (index != 0 && index != 1) {
    return g_unk009437d8;
  }
  return g_unk009437d8 +
         (g_unk009437dc - g_unk009437d8) *
             (1.0f -
              (NuSinApprox(0x4000 - (i32)(g_unk009c8f24[index] * -32768.0)) +
               1.0f) *
                  0.5);
}

// GLOBAL: LEGOBATMAN 0x00943808
extern f32 STATSPOSY;
// GLOBAL: LEGOBATMAN 0x00943834
extern i32 g_unk00943834;
// GLOBAL: LEGOBATMAN 0x00943838
extern i32 g_unk00943838;
// GLOBAL: LEGOBATMAN 0x0094383c
extern i32 g_unk0094383c;
// GLOBAL: LEGOBATMAN 0x00943840
extern i32 g_unk00943840;
// GLOBAL: LEGOBATMAN 0x00943844
extern i32 g_unk00943844;
// GLOBAL: LEGOBATMAN 0x00943848
extern i32 g_unk00943848;
// GLOBAL: LEGOBATMAN 0x0094384c
extern f32 g_unk0094384c;
// GLOBAL: LEGOBATMAN 0x00943850
extern f32 g_unk00943850;
// GLOBAL: LEGOBATMAN 0x00943854
extern f32 g_unk00943854;
// GLOBAL: LEGOBATMAN 0x00943858
extern f32 g_unk00943858;
extern i32 menu_flash;
extern f32 g_unk00a95ff8;
extern f32 g_unk00a97d70;
extern char **TTab;
int PcInput_GetCtrlStringPlayer();
void PcInput_SetCtrlStringPlayer(signed char v);
extern "C" i32 PcInput_PortIsUC(i32 port);
i32 NuPadGetPort(i32 i);
i32 GetMenuID();
i32 Text_ExpandButtonString(char *input, char *output);
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
              u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                       f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                       u8 green, u8 blue);
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha);

// GLOBAL: LEGOBATMAN 0x009ccad8
extern i32 g_unk009ccad8;

// FUNCTION: LEGOBATMAN 0x004dbe60
void Unk_004dbe60(void) { g_unk009ccad8 = 1; }

// GLOBAL: LEGOBATMAN 0x00ad6974
extern i32 g_unk00ad6974;

// FUNCTION: LEGOBATMAN 0x004dc880
static void GetHubPromptColour(i32 *red, i32 *green, i32 *blue) {
  *red = g_unk00ad6974 != 0 ? g_unk00943840 : g_unk00943834;
  *green = g_unk00ad6974 != 0 ? g_unk00943844 : g_unk00943838;
  *blue = g_unk00ad6974 != 0 ? g_unk00943848 : g_unk0094383c;
}

// Keeps GetHubPromptColour alive and static (the exe has no direct call to it).
void Unk_InlineUser_004dc880(i32 *a, i32 *b, i32 *c) {
  GetHubPromptColour(a, b, c);
  GetHubPromptColour(b, c, a);
  GetHubPromptColour(c, a, b);
}

// FUNCTION: LEGOBATMAN 0x004dc8e0
void DrawPlayerIconPrompts(i32 active0, i32 select0, f32 alpha0, i32 other0,
                           i32 back0, i32 alternate0, i32 selecting0,
                           i32 active1, i32 select1, f32 alpha1, i32 other1,
                           i32 back1, i32 alternate1, i32 selecting1) {
  if (g_unk00a97d70 != 0.0f) {
    return;
  }
  const i32 last_device = PcInput_GetCtrlStringPlayer();
  const i32 active[2] = {active0, active1};
  const i32 select[2] = {select0, select1};
  const i32 other[2] = {other0, other1};
  const i32 back[2] = {back0, back1};
  const i32 alternate[2] = {alternate0, alternate1};
  const f32 alpha[2] = {alpha0, alpha1};
  GetMenuID();
  const f32 max_width = g_unk00943858;
  const i32 selecting[2] = {-1, -1};
  const f32 spacing = g_unk00943850;
  for (i32 player = 0; player < 2; ++player) {
    const i32 is_uc = PcInput_PortIsUC(NuPadGetPort(player));
    PcInput_SetCtrlStringPlayer(player);
    f32 y = STATSPOSY;
    i32 count = 0;
    if (select[player] != -1) {
      count = 1;
    }
    if (other[player] != -1) {
      count++;
    }
    if (back[player] != -1) {
      count++;
    }
    if (alternate[player] != -1) {
      count++;
    }
    if (selecting[player] != -1) {
      count++;
    }
    if (count == 5) {
      y = (f32)(spacing * 3.5 + y);
    } else if (count == 4) {
      y = (f32)(spacing * 2.5 + y);
    } else if (count == 3) {
      y = (f32)(spacing * 1.5 + y);
    } else if (count == 2) {
      y = (f32)(spacing * 0.5 + y);
    }
    f32 x;
    f32 x2;
    i32 align;
    if (player == 0) {
      x = -g_unk0094384c;
      align = 2;
      x2 = -g_unk00943854;
    } else {
      x = g_unk0094384c;
      align = 8;
      x2 = g_unk00943854;
    }
    const f32 scale = (f32)(NuSinApprox((u16)(i32)(NuFmod(g_unk00a95ff8, 0.5f) *
                                                   2.0f * 65536.0)) *
                                (f64)0.05f +
                            0.5);
    if (active[player] == 0) {
      continue;
    }
    y += spacing;
    char text[256];
    char label[256];
    if (select[player] != -1) {
      const i32 green = menu_flash != 0 ? 191 : 255;
      y -= spacing;
      NuStrCpy(text, "[[accept]]");
      if (!is_uc) {
        NuSPrintf(label, "%s ~0%s", TTab[select[player]], text);
        SmartTextEx(label, x, y, 1.0f, 0.4f, 0.4f, 0.4f, align, 0, green, 0,
                    max_width, 1, NULL, 0, (u8)(i32)(alpha[player] * 128.0));
      } else {
        Text3DEx(text, x, y, 1.0f, scale, scale, scale, 0, 255, 255, 255,
                 (u8)(i32)(alpha[player] * 128.0));
        SmartTextEx(TTab[select[player]], x2, y, 1.0f, 0.4f, 0.4f, 0.4f, align,
                    0, green, 0, max_width, 1, NULL, 0,
                    (u8)(i32)(alpha[player] * 128.0));
      }
    }
    if (alternate[player] != -1) {
      y -= spacing;
      i32 red;
      i32 green;
      i32 blue;
      red = menu_flash != 0 ? g_unk00943840 : g_unk00943834;
      green = menu_flash != 0 ? g_unk00943844 : g_unk00943838;
      blue = menu_flash != 0 ? g_unk00943848 : g_unk0094383c;
      Text_ExpandButtonString("[O]", text);
      if (!is_uc) {
        NuSPrintf(label, "%s ~0%s", TTab[alternate[player]], text);
        SmartTextEx(label, x, y, 1.0f, 0.4f, 0.4f, 0.4f, align, red, green,
                    blue, max_width, 1, NULL, 0,
                    (u8)(i32)(alpha[player] * 128.0));
      } else {
        Text3D(text, x, y, 1.0f, scale, scale, scale, 0, 255, 255, 255);
        SmartTextEx(TTab[alternate[player]], x2, y, 1.0f, 0.4f, 0.4f, 0.4f,
                    align, red, green, blue, max_width, 1, NULL, 0, 128);
      }
    }
    if (other[player] != -1) {
      y -= spacing;
      const i32 red = menu_flash != 0 ? 192 : 255;
      const i32 green = menu_flash != 0 ? 143 : 191;
      Text_ExpandButtonString("[S]", text);
      if (!is_uc) {
        NuSPrintf(label, "%s ~0%s", TTab[other[player]], text);
        SmartTextEx(label, x, y, 1.0f, 0.4f, 0.4f, 0.4f, align, red, green, 0,
                    max_width, 1, NULL, 0, (u8)(i32)(alpha[player] * 128.0));
      } else {
        Text3D(text, x, y, 1.0f, scale, scale, scale, 0, 255, 255, 255);
        SmartTextEx(TTab[other[player]], x2, y, 1.0f, 0.4f, 0.4f, 0.4f, align,
                    red, green, 0, max_width, 1, NULL, 0,
                    (u8)(i32)(alpha[player] * 128.0));
      }
    }
    if (back[player] != -1) {
      const i32 red = menu_flash != 0 ? 191 : 255;
      y -= spacing;
      NuStrCpy(text, "[[back]]");
      if (!is_uc) {
        NuSPrintf(label, "%s ~0%s", TTab[back[player]], text);
        SmartTextEx(label, x, y, 1.0f, 0.4f, 0.4f, 0.4f, align, red, 0, 0,
                    max_width, 1, NULL, 0, (u8)(i32)(alpha[player] * 128.0));
      } else {
        Text3D(text, x, y, 1.0f, scale, scale, scale, 0, 255, 255, 255);
        SmartTextEx(TTab[back[player]], x2, y, 1.0f, 0.4f, 0.4f, 0.4f, align,
                    red, 0, 0, max_width, 1, NULL, 0, 128);
      }
    }
    if (selecting[player] != -1) {
      y -= spacing;
      SmartTextEx(TTab[selecting[player]], x, y, 1.0f, 0.4f, 0.4f, 0.4f, align,
                  menu_flash != 0 ? 196 : 255, 0, menu_flash != 0 ? 196 : 255,
                  max_width, 1, NULL, 0, 128);
    }
  }
  PcInput_SetCtrlStringPlayer(last_device);
}

struct NUGSPLINE;
struct WorldView04de700 {
  char pad0[0x124];
  i32 area_index;
  char pad0b[4];
  struct {
    char pad[0x64];
    u32 flags;
  } *f12c;
  struct {
    char pad[0x7c];
    u32 flags;
    char pad2[0x98 - 0x80];
    u32 true_hero_targets[2];
  } *f130;
  char pad1[0x2b04 - 0x134];
  char *level_objects;
  struct SplineSet {
    NUGSPLINE *camera_splines[24];
  } *splines;
};
extern WorldView04de700 *WORLD;
struct Unk4dbe70Coins {
  i32 coins;
};
struct Unk4dbe70Pl {
  char pad[0xb88];
  Unk4dbe70Coins *coin_packet;
  char pad2[0x120c - 0xb8c];
  f32 hud_icon_timer;
};
extern char *g_unk009c59cc;
extern f32 g_unk00ad10dc;
extern i32 g_unk00ab093c;
extern i32 g_unk00ab0940;
extern i32 g_unk00ab0898;
extern i32 g_unk00ab084c;
extern i32 g_unk00a97d30;
extern i32 g_unk009c5828;
extern i32 g_unk00acb714;
extern i32 g_unk009cae58;
extern char *g_unk0095f624;
extern i32 g_unk00ab0854;
extern i32 g_unk00ab086c;
extern Unk4dbe70Pl *g_unk00ab3960[2];
extern i32 g_unk00ab0950;
extern i32 g_unk00ab0894;
extern i32 g_unk00ab090c;
extern i32 g_unk00aca420;
extern i16 g_unk009cd6ec;
extern i16 g_unk009cd6f0;
extern u16 g_unk009c8f2c[2];
extern f32 FRAMETIME;
extern f32 g_unk00a97d70;
extern char **TTab;
i32 FindGameMsgs(i32 type, i32 unused, i32 clear, i32 player, void *a, void *b);
f32 CurrentHintAlpha(void);
void AddFancyMessage(char *text, float x, float y, float scale, float duration,
                     i32 message_id, i32 colour_type);
i32 MenuAutosaveBusyCheck(void);
void Arcade_UpdatePanel(i32 paused);
f32 SeekLinearF(f32 current, f32 target, f32 step);

struct Unk4dbe70Save {
  char pad0[0x77d8];
  struct {
    u8 true_hero_complete[2];
    char pad2[5];
    u8 red_brick_collected : 1;
    char pad8[4];
  } area_save[1];
};

// FUNCTION: LEGOBATMAN 0x004dbe70
void FUN_004dbe70(void) {
  f32 target;
  i32 freeplay;
  u32 maximum;
  i32 i;
  if ((WORLD->f12c->flags & 2) == 0) {
    return;
  }
  if (g_unk00a97d70 == 0.0f && g_unk00acb714 == 0 && g_unk009c5828 == 0 &&
      g_unk009cae58 == 0 &&
      !(WORLD->f130 != 0 && (WORLD->f130->flags & 0x40) != 0 &&
        g_unk0095f624[0x214] == 4)) {
    target = 1.0f;
  } else if (g_unk009c5828 != 0) {
    target = FindGameMsgs(-1, 1, 0, -1, 0, 0) != 0 ? 1.0f : 0.0f;
  } else {
    target = 0.0f;
  }
  statstime = SeekLinearF(statstime, target, FRAMETIME);
  if (g_unk00ab0898 != 0) {
    DrawMiniKitTime = 0.0f;
    MiniKitScale = 1.0f;
    BuildUpScale = 1.0f;
    RedBrickScale = 1.0f;
    DrawBuildUpTime = 0.0f;
    builduptime = 0.0f;
    redbrickslidetime = 0.0f;
    DrawRedBrickTime = 0.0f;
  } else {
    if (g_unk00ab084c != 0) {
      DrawMiniKitTime = 2.0f;
    }
    if (DrawMiniKitTime > 0.0f) {
      DrawMiniKitTime -= FRAMETIME;
    }
    if (g_unk00a97d70 == 0.0f && g_unk00acb714 == 0 &&
        (g_unk00ab093c != 0 || g_unk00ab0940 != 0 || DrawMiniKitTime > 0.0f) &&
        g_unk00a97d30 == 0) {
      target = 1.0f;
    } else {
      target = 0.0f;
    }
    if (g_unk00ab084c != 0) {
      f32 hint_alpha = CurrentHintAlpha();
      if (hint_alpha > 0.0f) {
        target *= 1.0f - hint_alpha;
      }
    }
    g_unk00ad10dc = SeekLinearF(g_unk00ad10dc, target, FRAMETIME);
    MiniKitScale = SeekLinearF(MiniKitScale, 1.0f, (f32)(5.0 * (f64)FRAMETIME));
    if (g_unk00ab084c != 0) {
      DrawBuildUpTime = 0.0f;
      builduptime = 0.0f;
      BuildUpScale = 1.0f;
      RedBrickScale = 1.0f;
      redbrickslidetime = 0.0f;
      DrawRedBrickTime = 0.0f;
    } else {
      if (DrawRedBrickTime > 0.0f) {
        DrawRedBrickTime -= FRAMETIME;
      }
      if (g_unk00a97d70 == 0.0f && g_unk00acb714 == 0 &&
          (g_unk00ab093c != 0 ||
           (g_unk00ab0940 != 0 &&
            (g_unk00aca420 != 0 ||
             (WORLD->area_index != -1 && ((Unk4dbe70Save *)g_unk009c59cc)
                                                 ->area_save[WORLD->area_index]
                                                 .red_brick_collected != 0))) ||
           DrawRedBrickTime > 0.0f) &&
          g_unk00a97d30 == 0) {
        target = 1.0f;
      } else {
        target = 0.0f;
      }
      redbrickslidetime = SeekLinearF(redbrickslidetime, target, FRAMETIME);
      RedBrickScale =
          SeekLinearF(RedBrickScale, 1.0f, (f32)(5.0 * (f64)FRAMETIME));
      if (DrawBuildUpTime > 0.0f) {
        DrawBuildUpTime -= FRAMETIME;
      }
      if (g_unk00a97d70 == 0.0f && g_unk00acb714 == 0 &&
          (g_unk00ab093c != 0 || g_unk00ab0940 != 0 || DrawBuildUpTime > 0.0f ||
           g_unk00ab0854 != 0) &&
          g_unk00a97d30 == 0) {
        target = 1.0f;
      } else {
        target = 0.0f;
      }
      builduptime = SeekLinearF(builduptime, target, FRAMETIME);
      freeplay = g_unk00ab0950 != 0 ? 0 : g_unk00ab0894;
      if (WORLD->f130 != 0 && (WORLD->f130->flags & 0x10) != 0) {
        if ((g_unk00ab090c != 0 &&
             ((Unk4dbe70Save *)g_unk009c59cc)
                     ->area_save[WORLD->area_index]
                     .true_hero_complete[freeplay] == 0) ||
            (g_unk00ab090c == 0 &&
             ((Unk4dbe70Save *)g_unk009c59cc)
                     ->area_save[WORLD->area_index]
                     .true_hero_complete[0] == 0 &&
             ((Unk4dbe70Save *)g_unk009c59cc)
                     ->area_save[WORLD->area_index]
                     .true_hero_complete[1] == 0)) {
          maximum = WORLD->f130->true_hero_targets[freeplay];
          if (maximum > 0) {
            if (g_unk00ab0854 == 0) {
              g_unk00ab086c = 0;
              if (g_unk00ab3960[0] != 0 && g_unk00ab3960[0]->coin_packet != 0) {
                g_unk00ab086c = g_unk00ab3960[0]->coin_packet->coins;
              }
              if (g_unk00ab3960[1] != 0 && g_unk00ab3960[1]->coin_packet != 0) {
                g_unk00ab086c += g_unk00ab3960[1]->coin_packet->coins;
              }
              if ((u32)g_unk00ab086c >= maximum) {
                BuildUpScale = 2.5f;
                g_unk00ab0854 = 1;
                if ((WORLD->f130->flags & 0x4000) != 0) {
                  AddFancyMessage(TTab[g_unk009cd6ec], 0.0f, 0.0f, 1.0f, 1.0f,
                                  1, 0);
                } else {
                  AddFancyMessage(TTab[g_unk009cd6f0], 0.0f, 0.0f, 1.0f, 1.0f,
                                  1, 0);
                }
              }
            }
            BuildUpScale =
                SeekLinearF(BuildUpScale, 1.0f, (f32)(3.0 * (f64)FRAMETIME));
          }
        }
      }
    }
  }
  if (g_unk00ab0898 != 0 && (WORLD->f12c->flags & 0x2000) != 0) {
    DrawCoinTotalTime = 1.0f;
  }
  if (DrawCoinTotalTime > 0.0f) {
    DrawCoinTotalTime -= FRAMETIME;
  }
  if (g_unk00a97d70 == 0.0f && g_unk00acb714 == 0 &&
      (g_unk00ab093c != 0 || g_unk00ab0940 != 0 || DrawCoinTotalTime > 0.0f) &&
      g_unk00a97d30 == 0) {
    target = 1.0f;
  } else {
    target = 0.0f;
  }
  cointotaltime = SeekLinearF(cointotaltime, target, FRAMETIME);
  CoinTotalScale =
      SeekLinearF(CoinTotalScale, 1.0f, (f32)(3.0 * (f64)FRAMETIME));
  if (WORLD->f130 != 0 && (WORLD->f130->flags & 0x40) != 0) {
    target = (g_unk00ab093c != 0 || g_unk00ab0940 != 0) &&
                     MenuAutosaveBusyCheck() == 0
                 ? 1.0f
                 : 0.0f;
    goldbricktime = SeekLinearF(goldbricktime, target, FRAMETIME);
  } else {
    goldbricktime = 0.0f;
  }
  Arcade_UpdatePanel(g_unk00ab093c != 0 || g_unk00ab0940 != 0);
  if (g_unk00ab093c == 0 && g_unk00ab0940 == 0) {
    g_unk009c8f2c[0] =
        (u16)(i32)((f64)g_unk009c8f2c[0] + (f64)FRAMETIME * 16384.0);
    g_unk009c8f2c[1] =
        (u16)(i32)((f64)g_unk009c8f2c[1] + (f64)FRAMETIME * 16384.0);
  }
  for (i = 0; i < 2; ++i) {
    target = 0.0f;
    if (g_unk00ab093c == 0 && g_unk00ab3960[i] != 0 &&
        g_unk00ab3960[i]->hud_icon_timer <= 0.0f) {
      target = 1.0f;
    }
    g_unk009c8f24[i] =
        SeekLinearF(g_unk009c8f24[i], target, FRAMETIME + FRAMETIME);
  }
}

// FUNCTION: LEGOBATMAN 0x004dd4d0
void PanelAddWobble(f32 *value) {
  if (dat_00aca904 != 0) {
    *value += NuSinApprox((i32)(dat_00aca890 * 16384.0)) * 0.1f;
  }
}

struct NUGSPLINE;
i32 OutSideSplineArea(NUVEC *position, NUGSPLINE *spline, NUVEC *edge_end,
                      NUVEC *a, i32 b);

extern f32 g_unk00965308;
extern f32 g_unk0094385c;
extern double g_unk00851110;
void Text_MakeTime(float time, i32 show_hours, i32 show_minutes,
                   i32 show_centiseconds, char *text);
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
              u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);

// FUNCTION: LEGOBATMAN 0x004dd510
void FUN_004dd510(f32 y, f32 time, f32 limit, i32 flag, i32 show_hours) {
  char time_buf[256];
  char text[256];
  Text_MakeTime(time, show_hours, 1, 1, time_buf);
  u32 g;
  if (limit <= 0.0f || time < limit) {
    g = 0xbf;
  } else {
    g = 0x1f;
  }
  f32 scale = g_unk00965308;
  Text3DEx(time_buf, 0.0f, y, 1.0f, scale, scale, scale, 0, 0xff, g, 0, 0x80);
  if (limit > 0.0f) {
    Text_MakeTime(limit, show_hours, 1, 1, time_buf);
    NuStrCpy(text, (char *)0x854448);
    NuStrCat(text, time_buf);
    NuStrCat(text, (char *)0x854444);
    scale = g_unk00965308 * g_unk00851110;
    f32 x = flag == 0 ? -g_unk0094385c : g_unk0094385c;
    x += y;
    Text3DEx(text, 0.0f, x, 1.0f, scale, scale, scale, 0, 0xff, 0xff, 0xff,
             0x30);
  }
}

extern f32 g_unk00a97d70;
extern f32 g_unk009cca6c;
extern f32 g_unk009ccaa8;
extern f32 g_unk009cca78;
extern f32 g_unk00943808;
extern f32 g_unk0094380c;
extern f32 g_unk00965314;
extern f32 g_unk00943860;
extern f32 g_unk00a96030;
extern u32 g_unk00ab0858;
extern i32 g_unk00ab0870;
extern i32 g_unk00960304;
void Text_MakeScore(u32 score, char *text);
void FUN_00635e30(i32 total, f32 y, f32 scale, i32 remember, f32 phase, i32 red,
                  i32 green, i32 blue);

// FUNCTION: LEGOBATMAN 0x004dd750
static i32 FUN_004dd750(i32 source, i32 hide_target) {
  char text[64];
  char auxiliary[64];
  if (g_unk00a97d70 != 0.0f) {
    return 0;
  }
  if ((WORLD->f12c->flags & 2) == 0) {
    return 0;
  }
  f32 time = source == 2 ? g_unk009cca6c : g_unk009ccaa8;
  f32 y = (g_unk00943808 - g_unk0094380c) * NuSinApprox((i32)(time * 16384.0)) +
          g_unk0094380c;
  y += g_unk00965314;
  g_unk00943860 = y;
  i32 red = 255;
  i32 green = 191;
  i32 blue = 0;
  i32 total;
  if (source == 1) {
    f32 neg = -y;
    PanelAddWobble(&neg);
    char *ep = g_unk009c59cc + g_unk00960304 * 12;
    FUN_004dd510(neg, g_unk00a96030, *(f32 *)(ep + 0x7b38), 0, 1);
    total = g_unk00ab0858;
    u32 target = *(u32 *)(g_unk009c59cc + g_unk00960304 * 12 + 0x7b3c);
    if (target > 0) {
      if (hide_target == 0) {
        Text_MakeScore(target, auxiliary);
        NuStrCpy(text, (char *)0x854448);
        NuStrCat(text, auxiliary);
        NuStrCat(text, (char *)0x854444);
        f32 s = g_unk00965308 * g_unk00851110;
        Text3DEx(text, 0.0f, y + g_unk0094385c, 1.0f, s, s, s, 0, 255, 255, 255,
                 48);
      }
      if (g_unk00ab0858 >
          *(u32 *)(g_unk009c59cc + g_unk00960304 * 12 + 0x7b3c)) {
        red = 63;
        green = 255;
        blue = 31;
      }
    }
  } else {
    total = source == 2 ? g_unk00ab0870 : *(i32 *)(g_unk009c59cc + 0x7bd0);
  }
  FUN_00635e30(total, y, g_unk009cca78, 1, 1.0f, red, green, blue);
  return 1;
}

extern i32 g_unk00943864;
extern f32 g_unk00943868;
extern f32 g_unk0094386c;
extern f32 g_unk00943870;
extern f32 g_unk00a95ff8;
i32 DrawPanel3DObject(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y,
                      f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                      void *special, i32 rotate_order, f32 alpha);

// FUNCTION: LEGOBATMAN 0x004dda50
void FUN_004dda50(f32 x, f32 y, i32 count, i32 total, f32 scale_x, f32 scale_y,
                  f32 alpha, u16 angle) {
  f32 fraction = (f32)(g_unk00943864 * count) / (f32)total;
  const i32 filled = (i32)fraction;
  fraction = NuFmod(fraction, 1.0f);
  i32 object = 145 - (i32)(g_unk00a95ff8 * 10.0);
  const f32 spacing =
      g_unk00943868 * g_unk00943870 * scale_y * NuSinApprox(angle + 16384);
  f32 cursor = (f32)(x - (g_unk00943864 - 1) * spacing * .5);
  for (i32 i = 0; i < g_unk00943864; ++i) {
    if (count == total) {
      ++object;
      if (object > 145) {
        object = 136;
      }
    } else if (i < filled) {
      object = 145;
    } else if (i == filled) {
      object = (i32)(fraction * 9.0 + 136.0);
    } else {
      object = 136;
    }
    const f32 size = g_unk0094386c * g_unk00943870 * scale_x * scale_y;
    DrawPanel3DObject(
        cursor, y, (f32)((g_unk00943864 - i - 1) * .0010000000474974513 + 1.0),
        size, size, size, 0, 0, 0, WORLD->level_objects + object * 16, 0,
        alpha);
    cursor += spacing;
  }
}

extern i32 g_unk00ad1178;
extern i8 g_unk0093f558;
extern i32 g_unk0093f4dc[];
extern i32 g_unk00ad1168[];
extern i32 g_unk00ad6974;

struct PanelObjView_004dfc30 {
  u8 pad0[0x1fc];
  u8 b1fc;
  u8 pad1fd[0x24c - 0x1fd];
  u8 player_slot; // 0x24c
  u8 pad24d[0x257 - 0x24d];
  char b257;
  u8 pad258[0xb88 - 0x258];
  struct PlayerCoinPacket_004de8f0 *coin_packet; // 0xb88
  u8 padb8c[0x1144 - 0xb8c];
  struct IconDrawName *name; // 0x1144
  u8 pad1148[0x1158 - 0x1148];
  void *takeover_source; // 0x1158
  u8 pad115c[0x120c - 0x115c];
  f32 hud_icon_timer; // 0x120c
  u8 pad1210[0x140c - 0x1210];
  u32 flags140c; // 0x140c
  u8 pad1410[0x1418 - 0x1410];
  u32 flags1418; // 0x1418
  u8 pad141c[0x1544 - 0x141c];
  f32 invulnerable_timer; // 0x1544
  u8 pad1548[0x15b0 - 0x1548];
  i16 type15b0; // 0x15b0
  u8 pad15b2[0x15c6 - 0x15b2];
  u8 max_hitpoints;       // 0x15c6
  signed char current_hp; // 0x15c7
};
struct HeartSlot_004ddc80 {
  f32 x, y, z;
  f32 scale;
  f32 alpha;
  i32 object;
};
struct PanelOptions_004ddc80 {
  u8 pad0[0xc];
  u8 widescreen;
};
struct nuhspecial_s;
i32 GetMenuID();
void NuMtxSetScale(numtx_s *m, nuvec_s *s);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
i32 DrawPanel3DObjectMtx(nuhspecial_s *special, numtx_s *matrix, float alpha);

extern i32 g_unk009ccadc;
// GLOBAL: LEGOBATMAN 0x009606b0
extern f32 g_unk009606b0;
// GLOBAL: LEGOBATMAN 0x009606b4
extern f32 g_unk009606b4;
// GLOBAL: LEGOBATMAN 0x00943874
extern f32 g_unk00943874;
// GLOBAL: LEGOBATMAN 0x009c59fc
extern u8 g_unk009c59fc;
// GLOBAL: LEGOBATMAN 0x00ab0578
extern PanelOptions_004ddc80 *g_unk00ab0578;
// GLOBAL: LEGOBATMAN 0x00ab3990
extern i32 g_unk00ab3990;
// GLOBAL: LEGOBATMAN 0x009364d0
extern i16 g_unk009364d0;
// GLOBAL: LEGOBATMAN 0x009ca870
extern void *g_unk009ca870;
// GLOBAL: LEGOBATMAN 0x009453e8
extern i32 g_unk009453e8;
// GLOBAL: LEGOBATMAN 0x009cca74
extern f32 g_unk009cca74;
// GLOBAL: LEGOBATMAN 0x009ccac4
extern f32 g_unk009ccac4;
extern f32 g_unk00a95ff0;
// GLOBAL: LEGOBATMAN 0x009606c8
extern HeartSlot_004ddc80 g_unk009606c8;
// GLOBAL: LEGOBATMAN 0x009606e0
extern HeartSlot_004ddc80 g_unk009606e0;
extern u32 g_unk009606f8;

// from saga-pc legogame/panel.cpp DrawHitPoints
// STUB: LEGOBATMAN 0x004ddc80
i32 FUN_004ddc80(PanelObjView_004dfc30 *obj, f32 x, f32 y, f32 scale,
                 f32 scale_factor, i32 alignment, f32 alpha, i32 pulse_enabled,
                 void *slot_pointer) {
  HeartSlot_004ddc80 *slot = (HeartSlot_004ddc80 *)slot_pointer;
  i32 two_rows;
  if ((obj->flags140c & 0x80000000) != 0) {
    two_rows = g_unk009ccadc != 0;
    g_unk009ccadc = 0;
  } else {
    two_rows = 0;
  }
  i32 heart;
  if (obj->takeover_source != 0) {
    if (WORLD != 0 && WORLD->f130 != 0 && (WORLD->f130->flags & 0x40) != 0) {
      return 0;
    }
    heart = 0xac;
  } else {
    heart = 0xab;
  }
  if (*(u8 *)(WORLD->level_objects + heart * 16 + 0xe) == 0) {
    return 0;
  }
  i32 result = 1;
  if (slot != 0) {
    slot->object = -1;
  }
  i32 hitpoints;
  i32 current;
  if (obj->max_hitpoints > 0) {
    hitpoints = obj->max_hitpoints;
    current = obj->current_hp;
    if (g_unk00ab3990 != 0 && (obj->b1fc & 0x80) != 0 &&
        obj->takeover_source == 0) {
      i32 odd = (hitpoints & 1) != 0 && hitpoints == current ? 0 : current & 1;
      current = current / 2 + odd;
      hitpoints = (hitpoints & 1) != 0 ? hitpoints / 2 + 1 : hitpoints / 2;
    } else if (obj->type15b0 == g_unk009364d0 && WORLD->f12c == g_unk009ca870 &&
               g_unk009453e8 > 0) {
      hitpoints = hitpoints / g_unk009453e8;
      current = current % g_unk009453e8 != 0 ? current / g_unk009453e8 + 1
                                             : current / g_unk009453e8;
    }
  } else {
    hitpoints = 1;
    current = 1;
  }
  if (two_rows != 0 && hitpoints < 2) {
    two_rows = 0;
  }
  i32 transitioning;
  if ((obj->player_slot == 0 || obj->player_slot == 1) && hitpoints > 1 &&
      obj->b257 != 0 && obj->invulnerable_timer > 0.0f &&
      obj->invulnerable_timer < 1.0f) {
    transitioning = 1;
    current = (i32)((1.0f - obj->invulnerable_timer) * (f32)obj->max_hitpoints);
  } else {
    transitioning = 0;
  }
  f32 spacing = g_unk009606b0 * scale;
  if (GetMenuID() == 4) {
    if (g_unk009c59fc != 0) {
      spacing *= g_unk00943874;
    }
  } else if (g_unk00ab0578 != 0 && g_unk00ab0578->widescreen != 0) {
    spacing *= g_unk00943874;
  }
  if (alignment == 0) {
    if (two_rows != 0) {
      x -= (f32)(hitpoints / 2 - 1) * spacing * 0.5;
    } else {
      x -= (f32)(hitpoints - 1) * spacing * 0.5;
    }
  } else if (alignment == 8) {
    spacing = -spacing;
  }
  nuvec_s translation;
  nuvec_s object_scale;
  nuvec_s scaled;
  f32 row_offset = g_unk009606b4 * scale;
  f32 row_y = y;
  translation.y = g_unk009ccac4 * y;
  scaled.z = scale;
  object_scale.z = scale;
  f32 start_x = x;
  for (i32 i = 0; i < hitpoints; i++) {
    numtx_s matrix;
    f32 draw_alpha;
    if (two_rows == 1 && i >= hitpoints / 2) {
      two_rows = 2;
      translation.y -= row_offset;
      row_y -= row_offset;
      x = start_x;
    }
    translation.z = 1.001f;
    object_scale.y = scale;
    object_scale.x = scale;
    if (i < current) {
      draw_alpha = 1.0f;
      if (pulse_enabled != 0 && transitioning == 0 && current > 0 &&
          i == current - 1) {
        f32 pulse = i == 0 && current == 1 ? 0.5f : 0.2f;
        f64 base = pulse;
        pulse = (f32)(base - (NuFmod(g_unk00a95ff0, 0.5f) * 2.0f) * base);
        pulse = pulse + 1.0;
        object_scale.x *= pulse;
        object_scale.y *= pulse;
        translation.z = 0.999f;
      }
    } else {
      draw_alpha = 0.5f;
    }
    draw_alpha = 0.99f < draw_alpha * alpha ? 0.99f : draw_alpha * alpha;
    if (slot != 0) {
      if (i < current) {
        slot->x = x;
        slot->object = heart;
        slot->y = row_y;
        result = 2;
        slot->z = translation.z;
        slot->scale = object_scale.x;
        slot->alpha = draw_alpha;
      }
    }
    if (slot == 0 || slot == &g_unk009606c8 || slot == &g_unk009606e0 ||
        slot == (HeartSlot_004ddc80 *)&g_unk009606f8) {
      if (scale_factor != 1.0f) {
        scaled.x = object_scale.x * scale_factor;
        scaled.y = object_scale.y * scale_factor;
        NuMtxSetScale(&matrix, &scaled);
      } else {
        NuMtxSetScale(&matrix, &object_scale);
      }
      translation.x = g_unk009cca74 * x;
      NuMtxTranslate(&matrix, &translation);
      DrawPanel3DObjectMtx((nuhspecial_s *)(WORLD->level_objects + heart * 16),
                           &matrix, draw_alpha);
    }
    x += spacing;
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x004de370
void FUN_004de370(f32 y, i32 active0, i32 active1, f32 alpha, i32 *scores) {
  i32 in_arcade = g_unk00ad1178 != 0 &&
                  (WORLD->f130 == 0 || (WORLD->f130->flags & 0x40) == 0);
  i32 goal = in_arcade ? g_unk0093f4dc[g_unk0093f558] : 0;
  char text[32];
  if (!(in_arcade != 0 && goal > 0 && g_unk00ad1168[0] == goal - 1 &&
        g_unk00ad6974 != 0)) {
    NuSPrintf(text, "%i", scores[0]);
    Text3DEx(text, -0.015f, y, 1.0f, .7f, .7f, .7f, 8, 255, 255, 255,
             (u8)(i32)((active0 != 0 ? 128 : 32) * alpha));
  }
  Text3DEx(":", 0.0f, y, 1.0f, .7f, .7f, .7f, 0, 255, 191, 0,
           (u8)(i32)(alpha * 128.0));
  if (!(in_arcade != 0 && goal > 0 && g_unk00ad1168[1] == goal - 1 &&
        g_unk00ad6974 != 0)) {
    NuSPrintf(text, "%i", scores[1]);
    Text3DEx(text, 0.015f, y, 1.0f, .7f, .7f, .7f, 2, 255, 255, 255,
             (u8)(i32)((active1 != 0 ? 128 : 32) * alpha));
  }
  if (in_arcade != 0 && goal > 0) {
    NuSPrintf(text, "(%i)", goal);
    Text3DEx(text, 0.0f, (f32)(y - .125), 1.0f, .5f, .5f, .5f, 0, 255, 255, 255,
             64);
  }
}

// FUNCTION: LEGOBATMAN 0x004de700
i32 FUN_004de700(char *obj) {
  if (WORLD->f12c->flags & 0x800) {
    return 1;
  }
  for (i32 i = 19; i <= 23; ++i) {
    if (WORLD->splines->camera_splines[i] != 0) {
      if (OutSideSplineArea((NUVEC *)(obj + 0x80),
                            WORLD->splines->camera_splines[i], 0, 0, 0) == 0) {
        return 1;
      }
    }
  }
  return 0;
}

i32 FUN_0073c990(f32 v);
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha);
extern f32 g_unk00a96028, g_unk009437cc, g_unk009437d0;
extern char **TTab;
extern i16 g_unk009cd9d4;

// FUNCTION: LEGOBATMAN 0x004de7a0
f32 FUN_004de7a0(void) {
  i32 angle = (i32)(NuFmod(g_unk00a96028, 0.5f) * 2.0f * 65536.0);
  return (f32)(NuSinApprox(angle) * (f64)0.2f + 0.5);
}

// FUNCTION: LEGOBATMAN 0x004de800
void FUN_004de800(f32 a) {
  i32 angle = (i32)(NuFmod(g_unk00a96028, 0.5f) * 2.0f * 65536.0);
  f32 s = (f32)(NuSinApprox(angle) * (f64)0.2f + 0.5);
  i32 alpha = (i32)(s * 128.0 * a);
  SmartTextEx(TTab[g_unk009cd9d4], 0.0f, g_unk009437cc, 1.0f, g_unk009437d0,
              g_unk009437d0, g_unk009437d0, 0, 0xff, 0xff, 0xff, 1.5f, 1, 0, 0,
              alpha);
}
struct PlayerCoinPacket_004de8f0 {
  u32 coins;
  f32 scale;
  i16 last_coin;
};
struct ArcadeMode_004de8f0 {
  i32 target;
  i32 unk4[2];
};
struct GameObject_s;
struct IconDrawName;
struct MISSIONDATA;
struct MISSIONSYS;
struct WORLDINFO_s;
i32 Arcade_GetMode(u32 *flags);
u32 Cheat_MultiplyScore(u32 score);
void DrawMiniKitCount(f32 time, f32 scale, i32 amount, i32 total);
i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y,
                             f32 scale_z, u16 rotate_x, u16 rotate_y,
                             u16 rotate_z, nuhspecial_s *special,
                             i32 rotate_order);
void FUN_0061f8f0(i32 id, IconDrawName *name, f32 x, f32 y, f32 z, f32 scale,
                  i32 special_index, f32 alpha_a, f32 alpha_b, i32 draw_icon,
                  nuhspecial_s *special);
i32 CanDrawCoins(u32 arg);
char *GameObj_GetName(i32 model, GameObject_s *object, char *buffer,
                      i32 use_file_name);
i32 GizmoPickup_NumberOfType(WORLDINFO_s *world, i32 type_index,
                             char type_code);
void Hub_DrawImportantBrick(i32 object, f32 x, f32 y, f32 alpha, i32 count,
                            i32 total);
MISSIONDATA *Mission_Active(MISSIONSYS *ms);
u32 TrueHeroBarActive();
// GLOBAL: LEGOBATMAN 0x00960308
extern i32 pause_i_pad;
// GLOBAL: LEGOBATMAN 0x00943814
extern f32 ICONX;
// GLOBAL: LEGOBATMAN 0x00943810
extern f32 MissionPlayerIconSize;
// GLOBAL: LEGOBATMAN 0x009437e8
extern f32 MissionDropInAlpha;
// GLOBAL: LEGOBATMAN 0x009437e0
extern f32 g_unk009437e0;
// GLOBAL: LEGOBATMAN 0x00963cc8
extern i32 drawcharicon_i_panel;
// GLOBAL: LEGOBATMAN 0x00936488
extern i16 g_unk00936488;
// GLOBAL: LEGOBATMAN 0x0093648c
extern i16 g_unk0093648c;
// GLOBAL: LEGOBATMAN 0x009437b4
extern f32 HudNameOffsetX;
// GLOBAL: LEGOBATMAN 0x009437b8
extern f32 HudNameOffsetY;
// GLOBAL: LEGOBATMAN 0x009437b0
extern f32 HudNameWideWidth;
// GLOBAL: LEGOBATMAN 0x009437ac
extern f32 HudNameWidth;
// GLOBAL: LEGOBATMAN 0x0094379c
extern f32 HudNameScale;
// GLOBAL: LEGOBATMAN 0x009437a0
extern i32 HudNameRed;
// GLOBAL: LEGOBATMAN 0x009437a4
extern i32 HudNameGreen;
// GLOBAL: LEGOBATMAN 0x009437a8
extern i32 HudNameBlue;
// GLOBAL: LEGOBATMAN 0x009437bc
extern i32 HudPausePromptEnabled;
// GLOBAL: LEGOBATMAN 0x009437c0
extern f32 HudPausePromptOffsetY;
// GLOBAL: LEGOBATMAN 0x009437c4
extern i32 HudPausePromptRed;
// GLOBAL: LEGOBATMAN 0x009437c8
extern i32 HudPausePromptGreen;
// GLOBAL: LEGOBATMAN 0x009ccacc
extern u8 HudPausePromptBlue;
// GLOBAL: LEGOBATMAN 0x009cd868
extern i16 g_unk009cd868;
// GLOBAL: LEGOBATMAN 0x009606a4
extern f32 PANEL_HITPOINTSX;
// GLOBAL: LEGOBATMAN 0x009606a8
extern f32 PANEL_HEARTY;
// GLOBAL: LEGOBATMAN 0x009606ac
extern f32 HEARTSIZE;
// GLOBAL: LEGOBATMAN 0x009437e4
extern f32 HudDropInX;
// GLOBAL: LEGOBATMAN 0x009437ec
extern f32 HudDropInScale;
// GLOBAL: LEGOBATMAN 0x0099e4ac
extern char *apitxt_PCPRESSSTARTP1;
// GLOBAL: LEGOBATMAN 0x0099e4b0
extern char *apitxt_PCPRESSSTARTP2;
// GLOBAL: LEGOBATMAN 0x00a9600c
extern f32 g_unk00a9600c;
// GLOBAL: LEGOBATMAN 0x00aca448
extern i32 g_unk00aca448[2];
// GLOBAL: LEGOBATMAN 0x0093f4f4
extern ArcadeMode_004de8f0 g_unk0093f4f4[];
// GLOBAL: LEGOBATMAN 0x0093f550
extern i8 g_unk0093f550;
// GLOBAL: LEGOBATMAN 0x009437f8
extern f32 HudScoreX;
// GLOBAL: LEGOBATMAN 0x009437f0
extern f32 PANEL_COINX;
// GLOBAL: LEGOBATMAN 0x009437f4
extern f32 PANEL_COINY;
// GLOBAL: LEGOBATMAN 0x00943804
extern f32 HudScoreScale;
// GLOBAL: LEGOBATMAN 0x00965304
extern f32 HudCoinAdjustY;
// GLOBAL: LEGOBATMAN 0x00943800
extern f32 PANEL_COINSCALE_END;
// GLOBAL: LEGOBATMAN 0x00aca438
extern i32 g_unk00aca438;
// GLOBAL: LEGOBATMAN 0x00aca42c
extern i32 g_unk00aca42c;
// GLOBAL: LEGOBATMAN 0x0094381c
extern f32 REDBRICKPOSX;
// GLOBAL: LEGOBATMAN 0x00943820
extern f32 REDBRICKPOSY;
// GLOBAL: LEGOBATMAN 0x00943824
extern f32 REDBRICKPOS2X;
// GLOBAL: LEGOBATMAN 0x00943828
extern f32 REDBRICKPOS2Y;
// GLOBAL: LEGOBATMAN 0x00943818
extern f32 PANEL_REDBRICKSCALE;
// GLOBAL: LEGOBATMAN 0x00a96008
extern f32 DoubleScoreTime;
// GLOBAL: LEGOBATMAN 0x00aca578
extern i32 BonusArea;
// GLOBAL: LEGOBATMAN 0x00ab0878
extern i32 g_unk00ab0878[];
// GLOBAL: LEGOBATMAN 0x00ab0930
extern i32 GOLDBRICKPOINTS;
// GLOBAL: LEGOBATMAN 0x00ab0904
extern i32 COMPLETIONPOINTS;
// GLOBAL: LEGOBATMAN 0x00ab0970
extern char VersionName[64];

// from saga-pc legogame/panel.cpp DrawPlayerHud
// FUNCTION: LEGOBATMAN 0x004de8f0
void FUN_004de8f0(i32 paused) {
  f32 width;
  f32 x;
  f32 y;
  f32 scale;
  u32 arcade_flags;
  f32 status_y;
  i32 raised_hearts;
  i32 flash_alpha;
  i32 old_input_device;
  i32 player;
  char text[256];
  char auxiliary[128];
  if (g_unk00a97d70 != 0.0f || (WORLD->f12c->flags & 2) == 0) {
    return;
  }
  Arcade_GetMode(&arcade_flags);
  status_y =
      (STATSPOSY - g_unk0094380c) * NuSinApprox((i32)(statstime * 16384.0)) +
      g_unk0094380c;
  raised_hearts = CanDrawCoins((u32)WORLD);
  GetMenuID();
  flash_alpha = (i32)(NuSinApprox((u16)(i32)(NuFmod(g_unk00a95ff8, 0.5f) *
                                             2.0f * 65536.0)) *
                          16.0 +
                      96.0);
  if (paused != 0 && VersionName[0] != 0) {
    Text3DEx(VersionName, -0.85f, status_y + g_unk009437e0, 1.0f, 0.3f, 0.3f,
             0.3f, 2, 255, 255, 255, (u8)flash_alpha);
  }
  old_input_device = PcInput_GetCtrlStringPlayer();
  for (player = 0; player < 2; ++player) {
    PanelObjView_004dfc30 *object;
    f32 base_alpha;
    f32 alpha;
    i32 alignment;
    i32 frame_model;
    i32 visible;
    i32 icon_alpha;
    PcInput_SetCtrlStringPlayer(player);
    object = (PanelObjView_004dfc30 *)g_unk00ab3960[player];
    if (object != NULL) {
      base_alpha =
          paused != 0 && player != pause_i_pad && (object->b1fc & 0x80) != 0
              ? 0.5f
              : 1.0f;
      if (player == 0) {
        alignment = 2;
        x = -ICONX;
        frame_model = 133;
      } else {
        alignment = 8;
        x = ICONX;
        frame_model = 132;
      }
      alpha = (object->b1fc & 0x80) != 0 ? 1.0f : MissionDropInAlpha;
      alpha *= base_alpha;
      icon_alpha = (i32)(alpha * 128.0);
      drawcharicon_i_panel = player;
      i32 id;
      if (object->takeover_source != NULL && (object->flags1418 & 0x800) == 0) {
        id = ((PanelObjView_004dfc30 *)object->takeover_source)->type15b0;
      } else {
        id = object->type15b0;
      }
      if (id == g_unk00936488) {
        id = g_unk0093648c;
      }
      visible = object->hud_icon_timer <= 0.0f ||
                (object->hud_icon_timer < 2.0f &&
                 NuFmod(object->hud_icon_timer, 0.4f) < (f64)0.2f);
      FUN_0061f8f0(id, object->name, x, status_y, 0.0f, MissionPlayerIconSize,
                   frame_model, alpha, alpha, visible, NULL);
      if (player == 0) {
        x = -(ICONX + HudNameOffsetX);
      } else {
        x = ICONX + HudNameOffsetX;
      }
      if ((object->b1fc & 0x80) != 0 &&
          (paused != 0 ||
           (object->hud_icon_timer > 0.0f && object->hud_icon_timer < 2.0f &&
            NuFmod(object->hud_icon_timer, 0.4f) < (f64)0.2f))) {
        y = status_y + HudNameOffsetY;
        i32 name_alpha = (i32)(base_alpha * 128.0);
        width = g_unk009c59cc[0x10] != 0 ? HudNameWideWidth : HudNameWidth;
        SmartTextEx(GameObj_GetName(-1, (GameObject_s *)object, auxiliary, 1),
                    x, y, 1.0f, HudNameScale, HudNameScale, HudNameScale,
                    alignment | 1, (u8)HudNameRed, (u8)HudNameGreen,
                    (u8)HudNameBlue, width, 2, NULL, 0, name_alpha);
      }
      if (HudPausePromptEnabled != 0 && paused != 0 && player == pause_i_pad) {
        const f32 width =
            g_unk009c59cc[0x10] != 0 ? HudNameWideWidth : HudNameWidth;
        SmartTextEx(TTab[g_unk009cd868], x, status_y + HudPausePromptOffsetY,
                    1.0f, HudNameScale, HudNameScale, HudNameScale,
                    alignment | 1, (u8)HudPausePromptRed,
                    (u8)HudPausePromptGreen, HudPausePromptBlue, width, 1, NULL,
                    0, flash_alpha);
      }
      if (paused == 0 && g_unk00a97d70 == 0.0f && (object->b1fc & 0x80) != 0) {
        u32 multiplier = Cheat_MultiplyScore(1);
        if (multiplier > 1) {
          NuSPrintf(text, "x%i", multiplier);
          Text3DEx(text, player == 0 ? -ICONX : ICONX,
                   status_y + HudPausePromptOffsetY, 1.0f, 0.3f, 0.35f, 0.35f,
                   1, 255, 0, 255, (u8)flash_alpha);
        }
      }
      if ((object->b1fc & 0x80) != 0) {
        x = player == 0 ? -PANEL_HITPOINTSX : PANEL_HITPOINTSX;
        if (raised_hearts != 0) {
          y = status_y;
        } else {
          y = status_y + PANEL_HEARTY;
        }
        FUN_004ddc80(object, x, y, HEARTSIZE, 1.0f, alignment, alpha, 1,
                     &(&g_unk009606c8)[player]);
      } else if (paused == 0 && g_unk00acb714 == 0) {
        y = NuFmod(g_unk00a9600c, 1.5f) >= 0.5f ? MissionDropInAlpha : 0.0f;
        i32 drop_alpha = (i32)(y * 128.0);
        if (drop_alpha > 0) {
          x = player == 0 ? -HudDropInX : HudDropInX;
          if (raised_hearts != 0) {
            y = status_y;
          } else {
            y = status_y + PANEL_HEARTY;
          }
          SmartTextEx(
              player == 0 ? apitxt_PCPRESSSTARTP1 : apitxt_PCPRESSSTARTP2, x, y,
              1.0f, HudDropInScale, HudDropInScale, HudDropInScale, alignment,
              255, 255, 255, 0.375f, 1, NULL, 0, drop_alpha);
        }
      }
      if (raised_hearts == 0) {
        PlayerCoinPacket_004de8f0 *packet;
        i32 model;

        if ((arcade_flags & 2) != 0) {
          f32 scale;
          NuSPrintf(text, "%i/%i", g_unk00aca448[player],
                    g_unk0093f4f4[g_unk0093f550].target);
          base_alpha = player == 0 ? -HudScoreX : HudScoreX;
          x = player == 0 ? -PANEL_COINX : PANEL_COINX;
          scale = object->coin_packet->scale * HudScoreScale;
          y = status_y + PANEL_COINY;
          Text3DEx(text, base_alpha, y + HudCoinAdjustY, 1.0f, scale, scale,
                   scale, alignment, 255, 191, 0, (u8)icon_alpha);
          model = 35;
          if (*(u8 *)(WORLD->level_objects + model * 16 + 0xe) != 0) {
            packet = object->coin_packet;
            scale = packet->scale * PANEL_COINSCALE_END;
            DrawPanel3DObject(x, y, 1.0f, scale, scale, scale, 0, 0, 0,
                              WORLD->level_objects + model * 16, 0, alpha);
          }
        } else {
          if (object->coin_packet == NULL) {
            continue;
          }
          Text_MakeScore(object->coin_packet->coins, text);
          base_alpha = player == 0 ? -HudScoreX : HudScoreX;
          x = player == 0 ? -PANEL_COINX : PANEL_COINX;
          scale = object->coin_packet->scale * HudScoreScale;
          y = status_y + PANEL_COINY;
          Text3DEx(text, base_alpha, y + HudCoinAdjustY, 1.0f, scale, scale,
                   scale, alignment, 255, 191, 0, (u8)icon_alpha);
          packet = object->coin_packet;
          model = packet->last_coin;
          if (model >= 150 && model <= 153) {
            model -= 4;
          } else if (model >= 158 && model <= 161) {
            model -= 4;
          } else if (model >= 166 && model <= 169) {
            model -= 4;
          } else if (model >= 184 && model <= 187) {
            model += 4;
          }
          if (*(u8 *)(WORLD->level_objects + model * 16 + 0xe) != 0) {
            scale = packet->scale * PANEL_COINSCALE_END;
            DrawPanel3DObject(x, y, 1.0f, scale, scale, scale, 0, 0, 0,
                              WORLD->level_objects + model * 16, 0, alpha);
          }
        }
      }
    }
  }
  if (MenuAutosaveBusyCheck() == 0) {
    if (WORLD->f130 != NULL) {
      u32 maximum = TrueHeroBarActive();
      if (maximum > 0) {
        status_y = (STATSPOSY - g_unk0094380c) *
                       NuSinApprox((i32)(builduptime * 16384.0)) +
                   g_unk0094380c;
        y = status_y + PANEL_COINY;
        FUN_004dda50(0.0f, y, g_unk00ab0854 != 0 ? maximum : g_unk00ab086c,
                     maximum, 1.0f, BuildUpScale, 1.0f, 0);
      }
      if (g_unk00ab0898 == 0 && Mission_Active(NULL) == NULL &&
          g_unk00ad1178 == 0 &&
          ((WORLD->f130->flags & 0x10) != 0 ||
           ((WORLD->f12c->flags & 0x200) != 0 &&
            GizmoPickup_NumberOfType((WORLDINFO_s *)WORLD, 4, 0) > 0))) {
        if (g_unk00ab084c != 0) {
          DrawMiniKitCount(g_unk00ad10dc, MiniKitScale, g_unk00aca438, 10);
        } else {
          DrawMiniKitCount(g_unk00ad10dc, MiniKitScale, g_unk00aca42c, 10);
        }
      }
      if (g_unk00ab0898 == 0 && g_unk00ab084c == 0 &&
          Mission_Active(NULL) == NULL && g_unk00ad1178 == 0 &&
          (WORLD->f130->flags & 0x10) != 0 &&
          (g_unk00aca420 == 2 || ((Unk4dbe70Save *)g_unk009c59cc)
                                         ->area_save[WORLD->area_index]
                                         .red_brick_collected != 0) &&
          redbrickslidetime > 0.0f) {
        y = NuSinApprox((i32)(redbrickslidetime * 16384.0));
        const f32 brick_x = (REDBRICKPOSX - REDBRICKPOS2X) * y + REDBRICKPOS2X;
        status_y = (REDBRICKPOSY - REDBRICKPOS2Y) * y + REDBRICKPOS2Y;
        u16 angle =
            (u16)(0x1555 -
                  (u16)(i32)(-(NuFmod(g_unk00a95ff0, 4.0f) * 0.25) * 65536.0));
        u16 pitch = (u16)(i32)(NuSinApprox(angle * 2) * 1820.0);
        y = PANEL_REDBRICKSCALE * RedBrickScale;
        DrawPanel3DObjectNoAlpha(
            brick_x, status_y, 1.0f, y, y, y, pitch, angle, 0,
            (nuhspecial_s *)(WORLD->level_objects + 180 * 16), 2);
      }
    }
    if (DoubleScoreTime > 0.0f) {
      FUN_004de800(DoubleScoreTime);
    }
  }
  if (BonusArea != 0 && WORLD->f130 != NULL &&
      (WORLD->f130->flags & 0x104) == 4) {
    FUN_004de370(
        status_y,
        g_unk00ab3960[0] != NULL &&
            (((PanelObjView_004dfc30 *)g_unk00ab3960[0])->b1fc & 0x80) != 0,
        g_unk00ab3960[1] != NULL &&
            (((PanelObjView_004dfc30 *)g_unk00ab3960[1])->b1fc & 0x80) != 0,
        1.0f, g_unk00ad1178 != 0 ? g_unk00ad1168 : g_unk00ab0878);
  }
  if (WORLD->f130 != NULL && (WORLD->f130->flags & 0x40) != 0 &&
      goldbricktime > 0.0f) {
    if (GOLDBRICKPOINTS > 0) {
      y = (-STATSPOSY - -g_unk0094380c) *
              NuSinApprox((i32)(goldbricktime * 16384.0)) -
          g_unk0094380c;
      Hub_DrawImportantBrick(181, 0.0f, y, 1.0f,
                             *(u8 *)(g_unk009c59cc + 0x7bd6), GOLDBRICKPOINTS);
    } else {
      NuSPrintf(text, "%.1f%%",
                (f32)(*(u16 *)(g_unk009c59cc + 0x7bd4) * 100) /
                    COMPLETIONPOINTS);
      const f32 y = dat_00aca904 != 0 ? 0.1f : 0.0f;
      Text3DEx(text, 0.0f, y - STATSPOSY, 1.0f, 0.5f, 0.5f, 0.5f, 0, 255, 255,
               255,
               (u8)(i32)(NuSinApprox((i32)(goldbricktime * 16384.0)) * 96.0));
    }
  }
  PcInput_SetCtrlStringPlayer(old_input_device);
}

// from saga-pc legogame/panel.cpp
// FUNCTION: LEGOBATMAN 0x004dfbc0
void Panel_Clear() {
  statstime = 0.0f;
  DrawMiniKitTime = 0.0f;
  MiniKitScale = 1.0f;
  DrawBuildUpTime = 0.0f;
  builduptime = 0.0f;
  BuildUpScale = 1.0f;
  redbrickslidetime = 0.0f;
  DrawRedBrickTime = 0.0f;
  RedBrickScale = 1.0f;
  DrawCoinTotalTime = 0.0f;
  cointotaltime = 0.0f;
  CoinTotalScale = 1.0f;
  goldbricktime = 0.0f;
  Arcade_ResetPanel();
}

extern f64 g_unk00851018;
extern f32 g_unk009cca6c;
extern i32 g_unk009ccae0;
extern i32 g_unk009ccadc;
extern f32 BOSSHEARTY;
extern f32 BOSSHEARTSIZE;
extern f32 g_unk009606c0;
extern f32 g_unk009606c4;
extern f32 g_unk00a97d70;
extern u32 g_unk009606f8;
void FUN_0061f8f0(i32 id, i32 zero, f32 x, f32 y, f32 z, f32 scale, i32 a,
                  f32 alpha0, f32 alpha1, i32 one, void *special);

// FUNCTION: LEGOBATMAN 0x004dfc30
static i32 FUN_004dfc30(PanelObjView_004dfc30 *obj,
                        PanelObjView_004dfc30 *other) {
  f32 alpha;
  if (obj != 0 && obj->b257 == 0 && (obj->b1fc & 0x80) == 0) {
    if (g_unk00a97d70 == 0.0f) {
      alpha = g_unk009ccae0 != 0 ? 1.0f : g_unk009cca6c;
      if (other != 0) {
        FUN_0061f8f0(obj->type15b0, 0, -g_unk009606c4 * g_unk00851018,
                     g_unk009606c0, 0.0f, g_unk009606c4, 0x86, alpha, alpha, 1,
                     0);
        FUN_0061f8f0(other->type15b0, 0, g_unk009606c4 * g_unk00851018,
                     g_unk009606c0, 0.0f, g_unk009606c4, 0x86, alpha, alpha, 1,
                     0);
      } else {
        FUN_0061f8f0(obj->type15b0, 0, 0.0f, g_unk009606c0, 0.0f, g_unk009606c4,
                     0x86, alpha, alpha, 1, 0);
      }
      FUN_004ddc80(obj, 0.0f, BOSSHEARTY, BOSSHEARTSIZE, 1.0f, 0, alpha, 1,
                   &g_unk009606f8);
      return 1;
    }
    g_unk009ccadc = 0;
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00ab39c4
extern i32 g_unk_00ab39c4;
// GLOBAL: LEGOBATMAN 0x00ab39c8
extern i32 g_unk_00ab39c8;
// FUNCTION: LEGOBATMAN 0x004dfe10
void Unk_SetPair_004dfe10(i32 a, i32 b) {
  g_unk_00ab39c4 = a;
  g_unk_00ab39c8 = b;
}

extern i32 g_unk0094c070;
extern i32 g_unk009d0efc;
extern f32 g_unk00943794;
extern f32 g_unk00943798;
extern f32 g_unk00943898;
extern f32 g_unk0094389c;
extern f32 PANEL3DMULX;
extern f32 PANEL3DMULY;

void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
              u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
f32 SeekLinearF(f32 current, f32 target, f32 step);
extern f32 FRAMETIME;
extern f32 g_unk0094388c;
extern f32 g_unk00943890;
extern f32 g_unk00943894;
extern f32 g_unk009606c0;
extern f32 g_unk00a97d70;

extern f32 g_unk00943878;
extern f32 g_unk009606c4;
extern f32 g_unk00943880;
extern f32 g_unk00943884;
#include "../nu2api/nu3d/nuhspecial.h"
void FUN_0061f8f0(i32 id, struct IconDrawName *name, f32 x, f32 y, f32 z,
                  f32 scale, i32 special_index, f32 alpha_a, f32 alpha_b,
                  i32 draw_icon, NUHSPECIAL *special);
extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                       f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                       u8 green, u8 blue);

static i8 meleeTarg_maxCount[4];
static f32 meleeTarg_alpha[4];
static f32 meleeTarg_flashTime[4];
static i8 meleeTarg_localCount[4];
static f32 meleeTarg_scaleSize[4];

// GLOBAL: LEGOBATMAN 0x0094387c
extern f32 g_unk0094387c;

// FUNCTION: LEGOBATMAN 0x004dfe30
void FUN_004dfe30(i16 *targets, char *defeated, f32 *values, i32 count,
                  f32 y_offset) {
  i32 row_counts[3];
  i32 row;
  i32 i;
  f32 size;
  f32 spacing;
  f32 offset;
  f32 x;
  f32 y;
  if (g_unk00a97d70 != 0.0f || count <= 0) {
    return;
  }
  memset(row_counts, 0, sizeof(row_counts));
  row = 0;
  for (i = 0; i < count; ++i) {
    if (targets[i] == -1) {
      ++row;
    } else {
      ++row_counts[row];
    }
  }
  size = g_unk009606c4 * g_unk00943878;
  spacing = g_unk00943880 * g_unk00943878;
  offset = g_unk00943878 * g_unk00943884;
  x = (f32) - ((row_counts[0] - 1) * (f64)spacing * 0.5);
  y = g_unk0094387c - offset;
  y += y_offset;
  row = 0;
  for (i = 0; i < count; ++i) {
    if (targets[i] == -1) {
      ++row;
      ++i;
      y += offset;
      x = (f32) - (row_counts[row] * (f64)spacing * 0.5);
      if ((((row_counts[row] - row_counts[row - 1] % 2) + row) & 1) == 0) {
        x = (f32)((f64)spacing * 0.5 + x);
      }
    }
    FUN_0061f8f0(targets[i], 0, x, y, 0.0f, size, 0x86, values[i], values[i], 1,
                 0);
    x += spacing;
  }
}

// FUNCTION: LEGOBATMAN 0x004e05c0
void FUN_004e05c0(i16 *targets, u8 *dimmed, f32 *values, i32 count) {
  f32 size;
  f32 spacing;
  f32 offset;
  f32 x;
  i32 i;
  if (g_unk00a97d70 != 0.0f || count <= 0) {
    return;
  }
  size = g_unk009606c4 * g_unk00943878;
  spacing = g_unk00943880 * 0.5 * g_unk00943878;
  offset = g_unk00943884 * 0.5 * g_unk00943878;
  x = (f64)(1 - count) * spacing * 0.5;
  for (i = 0; i < count; ++i) {
    f32 y = (i & 1) != 0 ? offset + g_unk0094387c : g_unk0094387c - offset;
    if (values != 0) {
      FUN_0061f8f0(targets[i], 0, x, y, 0.0f, size, 0x86, values[i], values[i],
                   1, 0);
    } else {
      f32 alpha = dimmed[i] != 0 ? 0.25f : 1.0f;
      FUN_0061f8f0(targets[i], 0, x, y, 0.0f, size, 0x86, alpha, alpha, 1, 0);
    }
    x += spacing;
  }
}

// FUNCTION: LEGOBATMAN 0x004e0060
void FUN_004e0060(i16 *targets, u8 *counts, i32 count, u8 reset,
                  void *special) {
  char text[4];
  f32 icon_scale;
  f32 step;
  f32 text_offset;
  f32 x;
  f32 y;
  f32 alpha_target;
  i32 red;
  i32 green;
  i32 i;
  u8 target_count;
  if (count < 1 || count > 4) {
    return;
  }
  if (reset != 0) {
    memset(meleeTarg_localCount, 0, sizeof(meleeTarg_localCount));
    memset(meleeTarg_flashTime, 0, sizeof(meleeTarg_flashTime));
    memset(meleeTarg_scaleSize, 0, sizeof(meleeTarg_scaleSize));
    memset(meleeTarg_alpha, 0, sizeof(meleeTarg_alpha));
    memset(meleeTarg_maxCount, 0, sizeof(meleeTarg_maxCount));
    for (i = 0; i < count; i++) {
      target_count = counts[i];
      meleeTarg_localCount[i] = target_count;
      meleeTarg_maxCount[i] = target_count;
      meleeTarg_scaleSize[i] = 0.5f;
      meleeTarg_alpha[i] = 1.0f;
    }
    return;
  }
  if (g_unk00a97d70 != 0.0f) {
    return;
  }
  icon_scale = g_unk009606c4 * g_unk00943878;
  step = g_unk00943880 * g_unk00943878 * 2.0f;
  text_offset = (f32)(g_unk00943884 * g_unk00943878 * 1.0099999904632568);
  x = (f32) - ((count - 1) * step * 0.5);
  y = (f32)(0.550000011920929 -
            g_unk00943884 * 0.6000000238418579 * g_unk00943878);
  for (i = 0; i < count; i++) {
    NuSPrintf(text, "%i", meleeTarg_localCount[i]);
    if (counts[i] != meleeTarg_localCount[i] &&
        meleeTarg_flashTime[i] == 0.0f) {
      meleeTarg_flashTime[i] = 0.01f;
    }
    if (meleeTarg_flashTime[i] != 0.0f) {
      meleeTarg_flashTime[i] += FRAMETIME;
      if (meleeTarg_flashTime[i] < 0.375) {
        green = (i32)(meleeTarg_flashTime[i] / 0.375 * 255.0);
        red = (i32)(255.0 - meleeTarg_flashTime[i] / 0.375 * 255.0);
        meleeTarg_scaleSize[i] =
            SeekLinearF(meleeTarg_scaleSize[i], 0.0f, 0.1f);
      } else if (meleeTarg_flashTime[i] < 0.625f) {
        green = 255;
        red = 0;
        meleeTarg_localCount[i] = counts[i];
      } else if (meleeTarg_flashTime[i] < 1.0f) {
        green = (i32)(255.0 - (meleeTarg_flashTime[i] - 0.5) * 2.0 * 255.0);
        red = (i32)((meleeTarg_flashTime[i] - 0.5) * 2.0 * 255.0);
        meleeTarg_scaleSize[i] =
            SeekLinearF(meleeTarg_scaleSize[i], 0.5f, 0.1f);
      } else {
        green = 0;
        meleeTarg_flashTime[i] = 0.0f;
        red = 255;
        meleeTarg_scaleSize[i] =
            SeekLinearF(meleeTarg_scaleSize[i], 0.5f, 0.1f);
      }
    } else {
      green = 0;
      red = 255;
    }
    if (meleeTarg_localCount[i] > 0) {
      Text3D(text, x, y + text_offset, 0.0f, meleeTarg_scaleSize[i],
             meleeTarg_scaleSize[i], meleeTarg_scaleSize[i], 0, red, green, 0);
    }
    alpha_target =
        (f32)meleeTarg_localCount[i] / (f32)meleeTarg_maxCount[i] * 2.0f;
    meleeTarg_alpha[i] = SeekLinearF(meleeTarg_alpha[i], alpha_target, 0.005f);
    if (special != 0) {
      FUN_0061f8f0(targets[i], 0, x, y, 0.0f, icon_scale, 0x86,
                   meleeTarg_alpha[i], meleeTarg_alpha[i], 1, special);
    } else {
      FUN_0061f8f0(targets[i], 0, x, y, 0.0f, icon_scale, 0x86,
                   meleeTarg_alpha[i], meleeTarg_alpha[i], 1, 0);
    }
    x += step;
  }
}

struct nuhspecial_s;
i32 NuSpecialExistsFn(nuhspecial_s *special);
u32 TrueHeroBarActive();
// GLOBAL: LEGOBATMAN 0x00943888
extern f32 g_unk00943888;
// GLOBAL: LEGOBATMAN 0x00ab0850
extern f32 g_unk00ab0850;
// GLOBAL: LEGOBATMAN 0x008510d4
extern f32 g_unk008510d4;

// FUNCTION: LEGOBATMAN 0x004e07b0
void FUN_004e07b0(i16 *ids, u8 *flags, f32 *alphas, i32 count, void *normal,
                  void *special) {
  i32 i = 0;
  i32 has_special = 0;
  f32 y;
  f32 base;
  f32 x;
  f32 step;
  f32 icon_scale;
  if (g_unk00a97d70 == 0.0f && count > 0) {
    if (special != 0 && NuSpecialExistsFn((nuhspecial_s *)special) != 0) {
      has_special = 1;
    }

    icon_scale = g_unk009606c4 * g_unk00943878;
    step = g_unk00943880 * g_unk00943878;
    base = g_unk00943808;
    y = base;
    if (TrueHeroBarActive() > 0) {
      f32 sine = NuSinApprox(0x4000 - (i32)(g_unk00ab0850 * -32768.0));
      y = (f32)((1.0 - (sine + 1.0) * 0.5) *
                    ((f32)(g_unk00943888 + g_unk00943808) - base) +
                base);
    }
    x = (f32)((1 - count) * step * 0.5);
    for (; i < count; i++) {
      if (alphas != 0) {
        if (has_special != 0 && flags[i] != 0) {
          FUN_0061f8f0(ids[i], 0, x, y, 0.0f, icon_scale, 0x86, alphas[i],
                       alphas[i], 1, special);
        } else {
          FUN_0061f8f0(ids[i], 0, x, y, 0.0f, icon_scale, 0x86, alphas[i],
                       alphas[i], 1, normal);
        }
      } else {
        f32 a = flags[i] != 0 ? g_unk008510d4 : 1.0f;
        FUN_0061f8f0(ids[i], 0, x, y, 0.0f, icon_scale, 0x86, a, a, 1, 0);
        if (has_special != 0 && flags[i] != 0) {
          FUN_0061f8f0(ids[i], 0, x, y, 0.0f, icon_scale, 0x86, a, a, 1,
                       special);
        } else {
          FUN_0061f8f0(ids[i], 0, x, y, 0.0f, icon_scale, 0x86, a, a, 1,
                       normal);
        }
      }
      x += step;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004e0af0
void FUN_004e0af0(i32 value, i32 flag, i32 reset) {
  char buf[16];
  if (reset != 0) {
    g_unk00943890 = 1.0f;
    g_unk00943894 = 0.0f;
    return;
  }
  if (flag != 0) {
    g_unk00943890 = 2.0f;
  }
  g_unk00943890 = SeekLinearF(g_unk00943890, 1.0f, FRAMETIME + FRAMETIME);
  if (g_unk00a97d70 == 0.0f) {
    if (g_unk00943894 < 1.0f) {
      g_unk00943894 = g_unk00943894 + (FRAMETIME + FRAMETIME);
      if (g_unk00943894 > 1.0f) {
        g_unk00943894 = 1.0f;
      }
    }
    NuSPrintf(buf, "%d", value);
    f32 t = g_unk0094388c * g_unk00943890;
    Text3DEx(buf, 0.0f, g_unk009606c0, 1.0f, t, t, t, 0, 0xff, 0, 0xff,
             (u8)(i32)(g_unk00943894 * 128.0));
  }
}

// FUNCTION: LEGOBATMAN 0x004e0cc0
void Unk_SetPanel3DMul_004e0cc0(i32 flag) {
  f32 w;
  f32 h;
  if (flag) {
    i32 mode = g_unk0094c070;
    if (mode == 3) {
      mode = g_unk009d0efc;
    }
    if (mode == 2) {
      w = 700.0f;
      h = 407.0f;
    } else {
      w = g_unk00943898;
      h = g_unk0094389c;
    }
  } else {
    w = 640.0f;
    h = 448.0f;
  }
  PANEL3DMULX = (f32)(640.0 / (640.0 / w * g_unk00943794));
  PANEL3DMULY = (f32)(224.0 / (224.0 / h * g_unk00943798));
}

class InteractiveDisplayManager {
public:
  void UpdateInternal(f32 dt);
  static void Render(i32 scene);
  static InteractiveDisplayManager m_oSingleton;
};
struct FadeSystem {
  void Update();
  void Draw();
};
struct Unk4e2520Disp {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10(i32 a);
};
extern FadeSystem g_unk00a97d6c;
extern Unk4e2520Disp *g_unk00ad2a50;
extern void *g_unk00aca8a8;
extern i32 g_unk029dcd40;
extern i32 g_unk00b0bab8[];
extern f32 FRAMETIME;
extern f32 g_unk009cadec;
extern i32 g_unk00a97cec;
void NuRndrBeginScene(i32 flags);
void NuRndrEndScene(void);
void SetQFont2D(void);
void FUN_0063e140(f32 a);
void NuRndrClear(i32 clear_flags, i32 background_colour, f32 alpha);
extern "C" void DrawPauseFade(void);
void Unk00402635(void);
void FUN_006ef3d0(i32 mode);
void FUN_006f5b20(i32 a, i32 b, i32 c);
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);

// GLOBAL: LEGOBATMAN 0x00acad64
extern i32 g_unk00acad64;

// FUNCTION: LEGOBATMAN 0x004e0d80
i32 Unk_004e0d80(void) { return g_unk00acad64; }

struct GIZMOSYS_s;
struct WorldView005c9920;
struct GAMECAMERA_s;
struct Unk004e0d90Player {
  char pad0[0x5c];
  nuvec_s position; // 0x5c
  char pad68[0x80 - 0x68];
  nuvec_s collision_position; // 0x80
  char pad8c[0x1fc - 0x8c];
  u8 flags_1fc;
};
struct Unk004e0d90Pad {
  i32 *bound_pad;
  char pad4[0x5c];
};
struct Unk004e0d90Level {
  char pad0[0x64];
  u32 flags; // 0x64
  char pad68[0x84 - 0x68];
  void (*draw_panel)(WorldView04de700 *world); // 0x84
};
struct Unk004e0d90Area {
  char pad0[0x8c];
  u16 challenge_trial_time; // 0x8c
  char pad8e[0xbc - 0x8e];
};
struct Unk004e0d90Mission { // size 0x18
  i16 find_character;
  char pad2[0xe];
  u16 time; // 0x10
  char pad12[6];
};
struct Unk004e0d90ActiveMission {
  char pad0[0x12];
  i8 index; // 0x12
};
struct Unk004e0d90MissionSys {
  Unk004e0d90Mission *missions;
  Unk004e0d90ActiveMission *active_mission;
  f32 time_elapsed; // 0x08
};
struct Unk004e0d90CharModel { // size 0x6c
  i16 character_id;
  char pad2[0x62];
  u32 model_size; // 0x64
  u32 anim_size;  // 0x68
};
struct Unk004e0d90CharSys {
  char pad0[0x10];
  i32 count; // 0x10
  char pad14[4];
  Unk004e0d90CharModel *models; // 0x18
};
struct Unk004e0d90CharData { // size 0x48
  char pad0[8];
  char *directory; // 0x08
  char *file;      // 0x0c
  char pad10[0x38];
};

// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;
// GLOBAL: LEGOBATMAN 0x00acb714
extern i32 CUTSTOPGAME;
// GLOBAL: LEGOBATMAN 0x0095f624
extern GAMECAMERA_s *GameCam;
// GLOBAL: LEGOBATMAN 0x00a97d30
extern i32 g_unk00a97d30; // screendump
// GLOBAL: LEGOBATMAN 0x00ab0888
extern i32 g_unk00ab0888; // save_paused
// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 Paused;
// GLOBAL: LEGOBATMAN 0x009cac30
extern i32 g_unk009cac30;
// GLOBAL: LEGOBATMAN 0x00ab39dc
extern volatile i32 g_unk00ab39dc; // waiting_for_level
// GLOBAL: LEGOBATMAN 0x00ab39d4
extern f32 g_unk00ab39d4;
// GLOBAL: LEGOBATMAN 0x00acafd0
extern i32 g_unk00acafd0;
// GLOBAL: LEGOBATMAN 0x00940f40
extern i32 g_unk00940f40;
// GLOBAL: LEGOBATMAN 0x009cac38
extern i32 g_unk009cac38;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x00a96388
extern Unk004e0d90Pad g_unk00a96388[];
// GLOBAL: LEGOBATMAN 0x0099e498
extern char *g_unk0099e498;
// GLOBAL: LEGOBATMAN 0x00aca8bc
extern Unk004e0d90Level *g_unk00aca8bc; // the status level
// GLOBAL: LEGOBATMAN 0x00960314
extern i32 BonusWinner;
// GLOBAL: LEGOBATMAN 0x009cae74
extern i32 g_unk009cae74;
// GLOBAL: LEGOBATMAN 0x00acb07c
extern f32 g_unk00acb07c;
// GLOBAL: LEGOBATMAN 0x009cda88
extern i16 g_unk009cda88;
// GLOBAL: LEGOBATMAN 0x00ab0898
extern i32 SuperStory;
// GLOBAL: LEGOBATMAN 0x00ad1178
extern i32 g_unk00ad1178;
// GLOBAL: LEGOBATMAN 0x00ab0940
extern i32 NetPaused;
// GLOBAL: LEGOBATMAN 0x00ab0880
extern u32 g_unkab0880;
// GLOBAL: LEGOBATMAN 0x00a95fd0
extern f32 g_unk00a95fd0;
// GLOBAL: LEGOBATMAN 0x00ab084c
extern i32 ChallengeMode;
// GLOBAL: LEGOBATMAN 0x00aca554
extern Unk004e0d90Area *ADataList;
// GLOBAL: LEGOBATMAN 0x00ab085c
extern f32 g_unk00ab085c;
// GLOBAL: LEGOBATMAN 0x00a96074
extern i32 FPSDISPLAY;
// GLOBAL: LEGOBATMAN 0x00acb838
extern i32 g_unk00acb838;
// GLOBAL: LEGOBATMAN 0x00acb83c
extern i32 g_unk00acb83c;
// GLOBAL: LEGOBATMAN 0x00acd7f8
extern Unk004e0d90MissionSys *MissionSys;
// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;
// GLOBAL: LEGOBATMAN 0x00ab3984
extern GameObject_s *player2;
// GLOBAL: LEGOBATMAN 0x00ab0950
extern i32 g_unk00ab0950;
// GLOBAL: LEGOBATMAN 0x00a94740
extern Unk004e0d90CharSys *apicharsys;
// GLOBAL: LEGOBATMAN 0x00acb81c
extern Unk004e0d90CharData *CDataList;
// GLOBAL: LEGOBATMAN 0x009cae2c
extern i32 g_unk009cae2c; // ShowPlayerCoordinate
// GLOBAL: LEGOBATMAN 0x009cabf4
extern i32 g_unk009cabf4;
// GLOBAL: LEGOBATMAN 0x00a95ff0
extern f32 g_unk00a95ff0;
// GLOBAL: LEGOBATMAN 0x00943830
extern f32 g_unk00943830;
// GLOBAL: LEGOBATMAN 0x0094382c
extern f32 g_unk0094382c;
// GLOBAL: LEGOBATMAN 0x009ccad4
extern f32 g_unk009ccad4;
// GLOBAL: LEGOBATMAN 0x009ccad0
extern f32 g_unk009ccad0;
// GLOBAL: LEGOBATMAN 0x00a96128
extern NUMTX *g_unk00a96128; // pNuCam

void FUN_005d39a0(nuvec_s *camera_position, nuvec_s *camera_right,
                  nuvec_s *camera_direction);
void LevelStreaming_DrawDebugText(int idx, float time);
void LevelStreaming_DrawDebugDestination(WorldView005c9920 *world);
i32 GamePad_InputAllowed(i32 player, i32 check_active);
i32 FUN_006c1050(void);
void FUN_004ab2f0(void);
void DrawGameMessages(void);
void FUN_0060f640(void);
void Arcade_DrawPanel(i32 paused);
GameObject_s *Mission_FindTarget(MISSIONSYS *ms, u64 *mask);
float NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
extern "C" f32 NuFsqrt(f32 f);
void CS_DrawSubtitle(void);
void CS_DrawSubtitles(void);
void FUN_00616870(void);
void DebrisDraw(i32 unused, i32 pass);
void GizmoSysPanelDraw(GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time);
void Hint_Draw(i32 viewport);
void DrawMenu(i32 paused);
void FUN_006f1e80(i32 a);

#define PLAYER(object) ((Unk004e0d90Player *)(object))
#define LEVEL (*(Unk004e0d90Level **)((char *)WORLD + 0x12c))
#define ACTIVE_MISSION (MissionSys->missions[MissionSys->active_mission->index])

// from saga-pc legogame/panel.cpp
// FUNCTION: LEGOBATMAN 0x004e0d90
void DrawPanel(void) {
  nuvec_s coordinate_positions[8] = {v000, v000};
  char text[512];
  char bonus_score[128];
  char first_text[256];
  char second_text[256];
  f32 alpha;
  f32 remaining;
  f32 y;
  i32 paused;
  i32 player_index;
  i32 removed_controller;
  i32 menu = GetMenuID();
  SetQFont2D();
  if (CUTSTOPGAME == 0) {
    FUN_005d39a0((nuvec_s *)((char *)GameCam + 0x11c),
                 (nuvec_s *)((char *)GameCam + 0xf8),
                 (nuvec_s *)((char *)GameCam + 0x110));
  }
  if (g_unk00a97d30 != 0) {
    paused = g_unk00ab0888;
  } else {
    paused = Paused;
  }
  if (g_unk009cac30 != 0 && paused == 0 && (LEVEL->flags & 2) != 0) {
    return;
  }
  const i32 loading_level = g_unk00ab39dc;
  if (loading_level != -1) {
    LevelStreaming_DrawDebugText(loading_level, g_unk00ab39d4);
    if (g_unk00acafd0 != 0) {
      goto draw_menu;
    }
  } else if (g_unk00940f40 == 0 || g_unk009cac38 != 0) {
    LevelStreaming_DrawDebugDestination((WorldView005c9920 *)WORLD);
  }
  removed_controller = -1;
  alpha = NuSinApprox((i32)(g_unk00a95ff8 * 65536.0)) * 0.25;
  if (Player[0] != NULL && (PLAYER(Player[0])->flags_1fc & 0x80) != 0 &&
      GamePad_InputAllowed(0, 1) != 0 &&
      (LEVEL == NULL || (LEVEL->flags & 0xe0) == 0) && FUN_006c1050() == 0) {
    removed_controller = *g_unk00a96388[0].bound_pad;
    NuSPrintf(first_text, g_unk0099e498, removed_controller + 1,
              removed_controller + 1);
    SmartTextEx(first_text, 0.0f, 0.5f, 1.0f, 0.4f, 0.4f, 0.4f, 0, 63, 127, 255,
                1.5f, 4, NULL, 0, (u8)((alpha + 0.75) * 128.0));
  }
  if (Player[1] != NULL && (PLAYER(Player[1])->flags_1fc & 0x80) != 0 &&
      GamePad_InputAllowed(1, 1) != 0 &&
      (LEVEL == NULL || (LEVEL->flags & 0xe0) == 0) && FUN_006c1050() == 0) {
    removed_controller = *g_unk00a96388[1].bound_pad;
    NuSPrintf(second_text, g_unk0099e498, removed_controller + 1,
              removed_controller + 1);
    SmartTextEx(second_text, 0.0f, -0.5f, 1.0f, 0.4f, 0.4f, 0.4f, 0, 0, 255, 0,
                1.5f, 4, NULL, 0, (u8)((0.75 - alpha) * 128.0));
  }
  if (removed_controller == -1) {
    if (LEVEL == g_unk00aca8bc || (LEVEL->flags & 0x400) != 0) {
      if (LEVEL->draw_panel != NULL) {
        LEVEL->draw_panel(WORLD);
      }
      if (g_unk00ab0950 != 0) {
        FUN_004ab2f0();
      }
      DrawGameMessages();
      goto draw_menu;
    }
    if (BonusWinner != -1) {
      goto draw_menu;
    }
    if (menu != 0x11 && menu != 0x12 && menu != 0x13 && menu != 0x10 &&
        CUTSTOPGAME == 0) {
      i32 hide_target;
      if ((menu != 0xc || g_unk00acad64 != 0) &&
          (menu != 0xd || g_unk009cae74 != 0) && menu != 0xe && menu != 8 &&
          menu != 0xf) {
        FUN_004de8f0(paused);
      }
      if (dat_00aca904 != 0) {
        FUN_0060f640();
      }
      if (g_unk00acb07c > 0.0f) {
        alpha =
            (NuSinApprox((i32)(NuFmod(g_unk00a95ff8, 0.25f) * 4.0 * 65536.0)) *
                 0.25 +
             0.75) *
            g_unk00acb07c;
        SmartTextEx(TTab[g_unk009cda88], 0.0f, 0.5f, 1.0f, 0.6f, 0.6f, 0.6f, 0,
                    255, 255, 255, 1.7f, 1, NULL, 0, (i32)(alpha * 96.0));
      }
      hide_target = g_unk_00ab39c4 != 0
                        ? FUN_004dfc30((PanelObjView_004dfc30 *)g_unk_00ab39c4,
                                       (PanelObjView_004dfc30 *)g_unk_00ab39c8)
                        : 0;
      if (WORLD->f130 != NULL && (WORLD->f130->flags & 0x40) != 0) {
        FUN_004dd750(0, hide_target);
      } else if (SuperStory != 0) {
        if ((LEVEL->flags & 0x2000) != 0) {
          FUN_004dd750(1, hide_target);
        }
      } else if (BonusArea != 0) {
        if (g_unk00ad1178 != 0) {
          Arcade_DrawPanel(Paused != 0 || NetPaused != 0);
        } else {
          if ((WORLD->f130->flags & 0x100) != 0 &&
              FUN_004dd750(2, hide_target) != 0 && g_unk00943860 != 2000000.0) {
            f32 scale;
            Text_MakeScore(g_unkab0880, bonus_score);
            NuStrCpy(text, "(");
            NuStrCat(text, bonus_score);
            NuStrCat(text, ")");
            scale = g_unk00965308 * 0.7f;
            Text3DEx(text, 0.0f, g_unk0094385c + g_unk00943860, 1.0f, scale,
                     scale, scale, 0, 255, 255, 255, 48);
          }
          if (g_unk00a97d70 == 0.0f && (LEVEL->flags & 2) != 0) {
            y = -((g_unk00943808 - g_unk0094380c) *
                      NuSinApprox((i32)(g_unk009cca6c * 16384.0)) +
                  g_unk0094380c);
            PanelAddWobble(&y);
            FUN_004dd510(
                y, g_unk00a95fd0,
                *(f32 *)(g_unk009c59cc + WORLD->area_index * 12 + 0x77e0), 0,
                1);
          }
        }
      } else if (ChallengeMode != 0) {
        remaining = (f32)ADataList[WORLD->area_index].challenge_trial_time -
                    g_unk00ab085c;
        if (remaining < 0.0f) {
          remaining = 0.0f;
        }
        Text_MakeTime(remaining, 0, 1, 1, text);
        Text3D(text, 0.0f,
               (g_unk00943808 - g_unk0094380c) *
                       NuSinApprox((i32)(g_unk009cca6c * 16384.0)) +
                   g_unk0094380c,
               1.0f, 0.6f, 0.6f, 0.6f, 0, 255, 191, 0);
      } else if (Mission_Active(NULL) != NULL) {
        y = (g_unk00943808 - g_unk0094380c) *
                NuSinApprox((i32)(g_unk009cca6c * 16384.0)) +
            g_unk0094380c;
        remaining = (f32)ACTIVE_MISSION.time - MissionSys->time_elapsed;
        if (remaining < 0.0f) {
          remaining = 0.0f;
        }
        Text_MakeTime(remaining, 0, 1, 1, text);
        Text3D(text, 0.0f, y, 1.0f, 0.6f, 0.6f, 0.6f, 0, 255, 191, 0);
        if (paused == 0) {
          GameObject_s *target =
              Mission_FindTarget((MISSIONSYS *)MissionSys, NULL);
          if (target != NULL && player != NULL) {
            alpha = NuSinApprox(
                        (u16)(NuFmod(g_unk00a96028, 0.5f) * 2.0f * 65536.0)) *
                        0.2f +
                    0.8f;
            f32 distance =
                NuVecDistSqr(&PLAYER(player)->collision_position,
                             &PLAYER(target)->collision_position, NULL);
            if (player2 != NULL) {
              f32 second =
                  NuVecDistSqr(&PLAYER(player2)->collision_position,
                               &PLAYER(target)->collision_position, NULL);
              if (second < distance) {
                distance = second;
              }
            }
            distance = NuFsqrt(distance);
            if (distance > 10.0f) {
              distance = 10.0f;
            }
            alpha = (1.0 - distance / 10.0) * alpha;
            FUN_0061f8f0(ACTIVE_MISSION.find_character, 0, 0.0f, 0.055f - y,
                         0.0f, 0.25f, 0x86, alpha, alpha, 1, 0);
          }
        }
      }
    }
  }
  if (FPSDISPLAY != 0) {
    NuSPrintf(text, "fps: %d", (i32)(1.0f / FRAMETIME));
    Text3D(text, 0.85f, -0.85f, 1.0f, 0.4f, 0.4f, 0.4f, 12, 255, 255, 255);
  }
  if (g_unk00acb838 != 0) {
    u8 red;
    u8 green;
    u8 opacity;
    i32 index;
    u32 model_size;
    u32 anim_size;
    i32 level_used;
    i32 level_size;
    f32 used;
    f32 total;
    y = 0.0f;
    y -= -0.2f;
    used =
        (f32)(g_unk00acb83c > Unk_004dbdc0() ? g_unk00acb83c : Unk_004dbdb0());
    total = (f32)Unk_004dbdc0();
    if (used > total) {
      red = 255;
      green = 0;
    } else {
      red = 0;
      green = 255;
    }
    NuSPrintf(text, "Character Buffer Used: %.2fMB / %.2fMB", used / 1048576.0,
              total / 1048576.0);
    opacity = NuFmod(g_unk00a95ff8, 0.25f) < 0.125f ? 0x50 : 0x30;
    SmartTextEx(text, 0.0f, y, 1.0f, 0.6f, 0.6f, 0.6f, 0, red, green, 0, 1.7f,
                1, NULL, 0, opacity);
    y -= 0.1f;
    if (g_unk00acb83c > Unk_004dbdc0()) {
      Unk004e0d90CharData *character =
          &CDataList[apicharsys->models[apicharsys->count - 1].character_id];
      NuSPrintf(text, "Last Character Loaded: ''%s\\%s''", character->directory,
                character->file);
    } else {
      NuStrCpy(text, "All Characters Loaded");
    }
    SmartTextEx(text, 0.0f, y, 1.0f, 0.5f, 0.5f, 0.5f, 0, red, green, 0, 1.7f,
                1, NULL, 0, opacity);
    y -= 0.1f;
    model_size = 0;
    anim_size = 0;
    for (index = 0; index < apicharsys->count; ++index) {
      model_size += apicharsys->models[index].model_size;
      anim_size += apicharsys->models[index].anim_size;
    }
    NuSPrintf(text, "Model Data Size: %.2fMB", (f32)model_size / 1048576.0);
    SmartTextEx(text, 0.0f, y, 1.0f, 0.5f, 0.5f, 0.5f, 0, red, green, 0, 1.7f,
                1, NULL, 0, opacity);
    y -= 0.1f;
    NuSPrintf(text, "Anim Data Size: %.2fMB", (f32)anim_size / 1048576.0);
    SmartTextEx(text, 0.0f, y, 1.0f, 0.5f, 0.5f, 0.5f, 0, red, green, 0, 1.7f,
                1, NULL, 0, opacity);
    y -= 0.1f;
    level_used = WORLD != NULL ? *(i32 *)((char *)WORLD + 0x104) -
                                     *(i32 *)((char *)WORLD + 0x100)
                               : 0;
    level_size = WORLD != NULL ? *(i32 *)((char *)WORLD + 0x108) -
                                     *(i32 *)((char *)WORLD + 0x100)
                               : 0;
    NuSPrintf(text, "Level Buffer Used: %.2fMB / %.2fMB",
              level_used / 1048576.0, level_size / 1048576.0);
    y -= 0.1f;
    SmartTextEx(text, 0.0f, y, 1.0f, 0.6f, 0.6f, 0.6f, 0, red, green, 0, 1.7f,
                1, NULL, 0, opacity);
  }
  if (CUTSTOPGAME != 0) {
    CS_DrawSubtitles();
    CS_DrawSubtitle();
  } else {
    FUN_00616870();
    if (LEVEL->draw_panel != NULL || (LEVEL->flags & 2) != 0) {
      for (player_index = 0; player_index < 8; ++player_index) {
        if (Player[player_index] != NULL &&
            (PLAYER(Player[player_index])->flags_1fc & 0x80) != 0 &&
            g_unk009cae2c != 0) {
          NuSPrintf(text, "X:%.2f Y:%.2f Z:%.2f",
                    PLAYER(Player[player_index])->position.x,
                    PLAYER(Player[player_index])->position.y,
                    PLAYER(Player[player_index])->position.z);
          Text3DEx(text, coordinate_positions[player_index].x,
                   coordinate_positions[player_index].y, 1.0f, 0.4f, 0.5f, 0.5f,
                   0, 255, 191, 0, 48);
        }
      }
      DebrisDraw(paused, 4);
      if (removed_controller == -1 && LEVEL->draw_panel != NULL) {
        LEVEL->draw_panel(WORLD);
      }
      GizmoSysPanelDraw(*(GIZMOSYS_s **)((char *)WORLD + 0x2b0c), WORLD,
                        FRAMETIME);
      if (paused == 0) {
        Hint_Draw(-1);
        DrawGameMessages();
      }
    }
  }

draw_menu:
  if (removed_controller == -1) {
    if (g_unk009cabf4 == 0) {
      DrawMenu(paused);
    }
  }
  if (g_unk009ccad8 != 0 && WORLD->level_objects[0xe] != 0) {
    f32 bob = NuSinApprox(
        (u16)(NuFmod(g_unk00a95ff0, 0.77f) / 0.77f * 65536.0) + 0x4000);
    DrawPanel3DObject(
        NuSinApprox((u16)(NuFmod(g_unk00a95ff0, 1.1f) / 1.1f * 65536.0)) *
                0.01f +
            g_unk009ccad0,
        bob * 0.01f - 0.05f + g_unk009ccad4, 1.0f, g_unk0094382c, g_unk0094382c,
        g_unk0094382c, 0, 0, 0, WORLD->level_objects, 0,
        (NuSinApprox((i32)(NuFmod(g_unk00a95ff8, 0.5f) * 2.0f * 65536.0)) *
             0.2f +
         0.8f) *
            g_unk00943830);
  }
  g_unk009ccad8 = 0;
  if (GameCam != NULL) {
    *g_unk00a96128 = *(NUMTX *)((char *)GameCam + 0xb8);
  }
  FUN_006f1e80((i32)g_unk00a96128);
}

// FUNCTION: LEGOBATMAN 0x004e2520
void FUN_004e2520(void) {
  NuRndrBeginScene(1);
  SetQFont2D();
  FUN_0063e140(1.0f);
  InteractiveDisplayManager::m_oSingleton.UpdateInternal(FRAMETIME);
  InteractiveDisplayManager::Render(0);
  NuRndrEndScene();
  NuRndrBeginScene(1);
  SetQFont2D();
  FUN_0063e140(1.0f);
  NuRndrClear(0xe00, 0xff000000, 1.0f);
  DrawPauseFade();
  Unk00402635();
  g_unk00a97d6c.Update();
  g_unk00ad2a50->v10(0);
  NuRndrEndScene();
  g_unk00a97d6c.Draw();
  if (WORLD != 0 && (void *)WORLD->f12c == g_unk00aca8a8) {
    i32 colour = (i32)((1.0f - g_unk009cadec) * 255.0);
    NuRndrBeginScene(1);
    NuPrimPushCoordSystemInline(2);
    FUN_006f5b20(16, 5, g_unk00a97cec);
    colour <<= 24;
    NuPrim2DAddCLR(colour);
    NuPrim2DAddXYZ(0.0f, 0.0f, 0.0f);
    NuPrim2DAddCLR(colour);
    NuPrim2DAddXYZ(1.0f, 1.0f, 0.0f);
    NuPrimFlushCount();
    NuPrimPopCoordSystemInline();
    NuRndrEndScene();
  }
}
