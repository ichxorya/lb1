// batman/unk_004b18d0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "batman_types.h"

// FUNCTION: LEGOBATMAN 0x004b18d0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004b1990
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004b18d0(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// TCS layout, from saga-pc gameapi/gui/apimenu.h
typedef struct menu_s {     // size 0xe0
  f32 menu_time;            // 0x00
  f32 time_04;              // 0x04
  i16 selected_column;      // 0x08
  i16 selected_row;         // 0x0a
  i16 first_column;         // 0x0c
  i16 first_row;            // 0x0e
  i16 last_column;          // 0x10
  i16 last_row;             // 0x12
  i16 menu;                 // 0x14
  i8 previous_menu;         // 0x16
  i8 flags_17;              // 0x17
  f32 transition_time;      // 0x18
  f32 transition_duration;  // 0x1c
  f32 repeat_up_time;       // 0x20
  f32 repeat_down_time;     // 0x24
  f32 repeat_left_time;     // 0x28
  f32 repeat_right_time;    // 0x2c
  u8 repeat_up_count;       // 0x30
  u8 repeat_down_count;     // 0x31
  u8 repeat_left_count;     // 0x32
  u8 repeat_right_count;    // 0x33
  i32 selected_item;        // 0x34
  i32 selected_item_column; // 0x38
  i32 previous_item;        // 0x3c
  u32 buttons_held;         // 0x40
  u32 buttons_pressed;      // 0x44
  i32 column_count;         // 0x48
  i32 row_count;            // 0x4c
  i32 enter_state;          // 0x50
  i32 up_pressed;           // 0x54
  i32 down_pressed;         // 0x58
  i32 left_pressed;         // 0x5c
  i32 right_pressed;        // 0x60
  i32 confirm_pressed;      // 0x64
  i32 cancel_pressed;       // 0x68
  i32 up_held;              // 0x6c
  i32 down_held;            // 0x70
  i32 left_held;            // 0x74
  i32 right_held;           // 0x78
  u32 start_pressed;        // 0x7c
  u32 select_pressed;       // 0x80
  u32 action_04_pressed;    // 0x84
  u32 action_08_pressed;    // 0x88
  i32 draw_item;            // 0x8c
  f32 item_scale;           // 0x90
  f32 draw_x;               // 0x94
  f32 draw_y;               // 0x98
  f32 draw_z;               // 0x9c
  f32 draw_offset;          // 0xa0
  f32 centre_offset;        // 0xa4
  u8 reserved_a8[4];        // 0xa8
  i32 paused;               // 0xac
  i32 state_b0;             // 0xb0
  i32 state_b4;             // 0xb4
  i32 state_b8;             // 0xb8
  i32 state_bc;             // 0xbc
  i32 state_c0;             // 0xc0
  f32 *item_offsets;        // 0xc4
  f32 item_offset_scale;    // 0xc8
  u8 unknown_00cc[4];       // 0xcc
  f32 item_scale_x;         // 0xd0
  f32 item_spacing;         // 0xd4
  i32 input_disabled;       // 0xd8
  i32 state;                // 0xdc
} MENU;

extern i32 startnewgame;

extern i32 startnewgame_initiated;

extern i32 MenuLoadOccurred;

// TCS layout, from saga-pc nu2api/pc_options.h; only the bloom fields are
// needed for the setters below (full struct in nuwin32_unk.cpp).
typedef struct PC_WINDOW_OPTIONS { // size 0x460
  u8 pad00[0x440];                 // 0x000
  i32 bloommethod;                 // 0x440
  i32 desiredbloommethod;          // 0x444

  void SetBloomMethod(i32 value);
  void SetDesiredBloomMethod(i32 value);
} PC_WINDOW_OPTIONS;

// from saga-pc nu2api/pc_options.cpp
// FUNCTION: LEGOBATMAN 0x004b19c0
void PC_WINDOW_OPTIONS::SetBloomMethod(i32 value) { bloommethod = value; }

// from saga-pc nu2api/pc_options.cpp
// FUNCTION: LEGOBATMAN 0x004b19d0
void PC_WINDOW_OPTIONS::SetDesiredBloomMethod(i32 value) {
  desiredbloommethod = value;
}

i32 GetMenuID();
i32 NuKeyboard_db(i32 key);
extern i32 g_unk009cadf0[15];

#include "../nu2api/numath/nufloat.h"

// GLOBAL: LEGOBATMAN 0x00a95ff8
extern f32 g_unk00a95ff8;
// GLOBAL: LEGOBATMAN 0x0094105a
extern u8 g_unk0094105a;
// GLOBAL: LEGOBATMAN 0x0094105b
extern u8 g_unk0094105b;
// GLOBAL: LEGOBATMAN 0x0094105c
extern u8 g_unk0094105c;
// GLOBAL: LEGOBATMAN 0x0094105d
extern u8 g_unk0094105d;
// GLOBAL: LEGOBATMAN 0x0094105e
extern u8 g_unk0094105e;
// GLOBAL: LEGOBATMAN 0x0094105f
extern u8 g_unk0094105f;
// GLOBAL: LEGOBATMAN 0x009cae41
extern u8 g_unk009cae41;
// GLOBAL: LEGOBATMAN 0x009cae42
extern u8 g_unk009cae42;
// GLOBAL: LEGOBATMAN 0x00ad7304
extern i32 g_unk00ad7304;
// GLOBAL: LEGOBATMAN 0x00aca81c
extern u32 g_unk00aca81c;
// GLOBAL: LEGOBATMAN 0x00aca820
extern f32 g_unk00aca820;
// GLOBAL: LEGOBATMAN 0x0099e3c4
extern f32 g_unk0099e3c4;
// GLOBAL: LEGOBATMAN 0x0099e3cc
extern f32 g_unk0099e3cc;
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha);

struct Unk004b1a20Obj {
  char pad0[0x98];
  f32 y; // 0x98
};

struct Unk_004b19e0_s {
  u8 unk_00[0x448];
  i32 value; // 0x448
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x004b19e0
void Unk_004b19e0_s::Set(i32 v) { value = v; }

struct Unk_004b19f0_s {
  u8 unk_00[0x44c];
  u8 value; // 0x44c
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x004b19f0
void Unk_004b19f0_s::Set(u8 v) { value = v; }

// Draws pulsing menu text (colour and alpha lerp between two palettes).
// FUNCTION: LEGOBATMAN 0x004b1a20
void FUN_004b1a20(char *text, Unk004b1a20Obj *obj, f32 y_offset, i32 big) {
  f32 t;
  i32 red;
  i32 green;
  i32 blue;
  i32 base;
  i32 alpha;
  f32 k;
  if (text != 0) {
    t = NuSinApprox((u16)(NuFmod(g_unk00a95ff8, 0.5f) * 2.0 * 65536.0)) * 0.5 +
        0.5;
    red = (i32)(t * (g_unk0094105d - g_unk0094105a) + g_unk0094105a);
    green = (i32)(t * (g_unk0094105e - g_unk0094105b) + g_unk0094105b);
    blue = (i32)(t * (g_unk009cae42 - g_unk009cae41) + g_unk009cae41);
    base = (i32)(t * (g_unk0094105f - g_unk0094105c) + g_unk0094105c);
    alpha = (i32)(base * (g_unk00ad7304 * 0.0078125));
    k = (big != 0) ? 2.0f : 1.0f;
    SmartTextEx(text, g_unk00aca820,
                g_unk0099e3cc * (big != 0 ? 2.0f : 1.0f) + obj->y +
                    g_unk0099e3cc * y_offset,
                1.0f, g_unk0099e3c4, g_unk0099e3c4, g_unk0099e3c4,
                g_unk00aca81c, red, green, blue, 1.7f, 1, 0, 0, alpha);
  }
}

// STUB: LEGOBATMAN 0x004b1c60
void FUN_004b1c60() {
  i32 i;
  i32 id = GetMenuID();
  if (Paused == 0 && id == -1) {
    NuKeyboard_db(0x3f);
    NuKeyboard_db(0x40);
    NuKeyboard_db(0x41);
    NuKeyboard_db(0x42);
    i32 v = g_unk00a96390;
    if (v != 0) {
      for (i = 14; i > 0; i--) {
        g_unk009cadf0[i] = g_unk009cadf0[i - 1];
      }
      g_unk009cadf0[0] = v;
    }
  } else {
    memset(g_unk009cadf0, 0, 0x3c);
  }
}

extern char **TTab;
// GLOBAL: LEGOBATMAN 0x009cd850
extern "C" i16 g_unk009cd850;
// GLOBAL: LEGOBATMAN 0x009cd854
extern "C" i16 g_unk009cd854;
// GLOBAL: LEGOBATMAN 0x009cda8c
extern "C" i16 g_unk009cda8c;
// GLOBAL: LEGOBATMAN 0x009cda90
extern "C" i16 g_unk009cda90;
// GLOBAL: LEGOBATMAN 0x00ad6974
extern i32 menu_flash;
// GLOBAL: LEGOBATMAN 0x00ad7351
extern u8 g_unk00ad7351;
// GLOBAL: LEGOBATMAN 0x00ad7353
extern u8 MENUWARNG;
// GLOBAL: LEGOBATMAN 0x00ad7354
extern u8 MENUWARNB;
// GLOBAL: LEGOBATMAN 0x00ad7355
extern u8 g_unk00ad7355;
// GLOBAL: LEGOBATMAN 0x00ad7356
extern u8 g_unk00ad7356;
// GLOBAL: LEGOBATMAN 0x0099e3d2
extern u8 g_unk0099e3d2;
// GLOBAL: LEGOBATMAN 0x0099e3d3
extern u8 g_unk0099e3d3;
// GLOBAL: LEGOBATMAN 0x0099e3d6
extern u8 MENUWARNR;
// GLOBAL: LEGOBATMAN 0x0099e3d7
extern u8 g_unk0099e3d7;
// GLOBAL: LEGOBATMAN 0x0099e3d8
extern u8 g_unk0099e3d8;
// GLOBAL: LEGOBATMAN 0x0099e3d9
extern u8 g_unk0099e3d9;
// GLOBAL: LEGOBATMAN 0x0099e3da
extern u8 g_unk0099e3da;
extern "C" i32 MenuA;
// GLOBAL: LEGOBATMAN 0x00969014
extern i32 saveload_freespace;
// GLOBAL: LEGOBATMAN 0x0099efdc
extern i32 g_unk0099efdc;
// GLOBAL: LEGOBATMAN 0x00ab0904
extern i32 COMPLETIONPOINTS;
// GLOBAL: LEGOBATMAN 0x00ad33f0
extern i32 g_unk00ad33f0[];
// GLOBAL: LEGOBATMAN 0x00ad31d0
extern i32 g_unk00ad31d0[];
extern char *g_unk009c59cc;
extern "C" int NuSPrintf(char *buf, char *fmt, ...);
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
              u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
// The original passes the colours as bytes (no zero extension).
typedef void (*Unk004b1d00TextFn)(char *, f32, f32, f32, f32, f32, f32, u32, u8,
                                  u8, u8, u8);

// FUNCTION: LEGOBATMAN 0x004b1d00
void FUN_004b1d00(f32 x, f32 y, i32 highlight, i32 slot) {
  f32 spacing = (f32)(g_unk0099e3cc * 0.75);
  f32 scale = (f32)(g_unk0099e3c4 * 0.75);
  char progress[32];
  char game_name[256];
  u8 red;
  u8 green;
  u8 blue;
  if (slot == -1) {
    NuStrCpy(game_name, TTab[g_unk009cd850]);
  } else {
    NuSPrintf(game_name, "%s %i", TTab[g_unk009cd854], slot + 1);
  }
  if (highlight != 0 && menu_flash != 0) {
    red = g_unk00ad7355;
    green = g_unk0099e3d7;
    blue = g_unk0099e3d8;
  } else {
    red = g_unk0099e3d9;
    green = g_unk00ad7356;
    blue = g_unk0099e3da;
  }
  ((Unk004b1d00TextFn)Text3DEx)(game_name, x, (f32)(y - spacing * 1.5), 1.0f,
                                scale, scale, scale, 0, red, green, blue,
                                (u8)MenuA);
  if (slot == -1 || g_unk00ad33f0[slot] != 0) {
    i32 completion =
        slot == -1 ? *(u16 *)(g_unk009c59cc + 0x7bd4) : g_unk00ad31d0[slot];
    NuSPrintf(progress, "%.1f%%", (f64)(completion * 100) / COMPLETIONPOINTS);
    scale = (f32)(scale * 1.5);
    Text3DEx(progress, x, (f32)(y + spacing * 0.5), 1.0f, scale, scale, scale,
             0, g_unk00ad7351, g_unk0099e3d2, g_unk0099e3d3, (u8)MenuA);
  } else if (saveload_freespace >= g_unk0099efdc) {
    SmartTextEx(TTab[g_unk009cda90], x, (f32)(y + spacing * 0.5), 1.0f, scale,
                scale, scale, 0, 0, 0xff, 0, 0.45f, 2, 0, 0, MenuA);
  } else {
    SmartTextEx(TTab[g_unk009cda8c], x, (f32)(y + spacing * 0.5), 1.0f, scale,
                scale, scale, 0, MENUWARNR, MENUWARNG, MENUWARNB, 0.45f, 2, 0,
                0, MenuA);
  }
}

// from saga-pc legogame/menu.cpp
// GLOBAL: LEGOBATMAN 0x00941064
extern f32 MenuSaveSlotsWidth;
// GLOBAL: LEGOBATMAN 0x009cae4c
extern f32 MenuSaveSlotsStepY;
void FUN_004b1d00(f32 x, f32 y, i32 highlight, i32 slot);

// FUNCTION: LEGOBATMAN 0x004b2130
static void DrawSaveSlotsImpl(MENU *menu, f32 y) {
  f32 width = MenuSaveSlotsWidth;
  f32 step_y = MenuSaveSlotsStepY;
  f32 x = (f32)(0.0f - (MenuSaveSlotsWidth + MenuSaveSlotsWidth) * 0.5);
  y = (f32)(y + (f64)0.3f);
  for (i32 slot = 0; slot < 6; ++slot) {
    if (slot == 3) {
      x = (f32)(0.0f - (width + width) * 0.5);
      y = (f32)(y - (f64)0.35f);
    }
    FUN_004b1d00(x, y,
                 menu->selected_row == menu->first_row &&
                     menu->selected_column == slot,
                 slot);
    x += width;
    y += step_y;
  }
}

// FUNCTION: LEGOBATMAN 0x004b2230
void DrawSaveSlots(MENU *menu, f32 y) { DrawSaveSlotsImpl(menu, y); }

extern "C" int memcmp(const void *a, const void *b, unsigned int n);
void GameDrawMenuEntry(MENU *menu, char *text);
void _PCInitStrings(void);
extern char **TTab;
extern i32 menu_flash;
extern f32 dme_sy;
extern i16 tAUDIOVOLUME;
extern i16 tMUSIC;
extern i16 tON;
extern i16 tOFF;
extern i16 tACCEPT;
extern i16 tBACK;
extern i16 tOPT_EXTRA;
extern u8 TempOptions_master_volume;
extern u8 TempOptions_music_enabled;
extern char TempOptions[16];
extern char *g_unk009c59cc;
extern i32 g_unk009d58f0;
extern char *g_unk009d5898;
extern char *g_unk009d58c4;

struct OPTIONSSAVE_s {
  i32 field_0;
  u8 pad4[3];
  u8 music_enabled; // 0x7
  i32 field_8;
  i32 field_c;
};
extern char g_9c59f0[];
i32 GetParentMenuID(void);
void legoSetMusicVolume(float v);
f32 GameGetMusicVolume(OPTIONSSAVE_s *options);

static __forceinline f32 OptionsMusicVolume(OPTIONSSAVE_s *options) {
  if (options->music_enabled == 0) {
    return 0.0f;
  }
  return GameGetMusicVolume((OPTIONSSAVE_s *)g_9c59f0);
}

// FUNCTION: LEGOBATMAN 0x004b2270
static f32 FUN_004b2270(OPTIONSSAVE_s *options) {
  f32 volume = OptionsMusicVolume(options);
  legoSetMusicVolume(volume);
  return volume;
}

// Keeps FUN_004b2270 alive and static until its caller is in this file.
void Unk_InlineUser_004b2270(OPTIONSSAVE_s *a, OPTIONSSAVE_s *b, f32 *out) {
  out[0] = FUN_004b2270(a);
  out[1] = FUN_004b2270(b);
}

// from saga-pc legogame/menu.cpp
// FUNCTION: LEGOBATMAN 0x004b22b0
void FUN_004b22b0(void) {
  i32 parent = GetParentMenuID();
  if (parent == 2 || parent == 1) {
    *(OPTIONSSAVE_s *)g_9c59f0 = *(OPTIONSSAVE_s *)(g_unk009c59cc + 4);
  }
}

// FUNCTION: LEGOBATMAN 0x004b2710
void MenuDrawOptions(MENU *menu) {
  char text[256];
  i32 changed;
  menu->item_scale = 1.0f;

  NuSPrintf(text, "%s: %i/%i", TTab[tAUDIOVOLUME], TempOptions_master_volume,
            10);
  dme_sy = menu->item_scale;
  GameDrawMenuEntry(menu, text);

  NuStrCpy(text, TTab[tMUSIC]);
  NuStrCat(text, ": ");
  NuStrCat(text, TempOptions_music_enabled != 0 ? TTab[tON] : TTab[tOFF]);
  dme_sy = menu->item_scale;
  GameDrawMenuEntry(menu, text);

  GameDrawMenuEntry(menu, TTab[tOPT_EXTRA]);
  if (g_unk009d58f0 == 0) {
    _PCInitStrings();
  }
  GameDrawMenuEntry(menu, g_unk009d5898);
  if (g_unk009d58f0 == 0) {
    _PCInitStrings();
  }
  GameDrawMenuEntry(menu, g_unk009d58c4);

  changed = memcmp(TempOptions, g_unk009c59cc + 4, 16) != 0;
  if (menu->selected_row != menu->draw_item && changed && menu_flash != 0) {
    text[0] = '\0';
  } else if (changed) {
    NuStrCpy(text, TTab[tACCEPT]);
  } else {
    NuStrCpy(text, TTab[tBACK]);
  }
  dme_sy = menu->item_scale;
  GameDrawMenuEntry(menu, text);
}

struct Unk004b2a10CutObj {
  char pad0[0x88];
  u8 flags; // 0x88
  char pad89[0x90 - 0x89];
  f32 speed; // 0x90
  char pad94[4];
  f32 rate; // 0x98
};
struct CUTINFO_s {
  char pad0[4];
  Unk004b2a10CutObj *object; // 0x4
  char pad8[0x54 - 8];
  f32 speed; // 0x54
  f32 time;  // 0x58
  char pad5c[4];
  f32 frames; // 0x60
};
struct cutsys_s;
struct TIMER_s;
struct OPTIONSSAVE_s;
CUTINFO_s *CutScene_Find(cutsys_s *system, char *name);
void ResetTimer(TIMER_s *timer, f32 reset_time);
f32 GameGetMusicVolume(OPTIONSSAVE_s *options);
void legoSetMusicVolume(float v);
void MusicClearAll(void);
void FUN_0055acd0(void);
void FinishLoop(i32 frames);
struct Unk5a08a0Obj;
struct Unk5a0960Flag;
void FUN_005a0960(Unk5a08a0Obj *o, i32 same, Unk5a0960Flag *f, i32 flag);
void FUN_00674a00(char *name, void *a, void *b, f32 frametime, i32 c,
                  f32 volume, i32 flag);
void BackupMenu(void);
struct Unk004b2a10Trailer {
  char *name;
  i32 unk4;
};
// GLOBAL: LEGOBATMAN 0x00936e80
extern Unk004b2a10Trailer g_unk00936e80[];
// GLOBAL: LEGOBATMAN 0x009cae68
extern i32 g_unk009cae68;
// GLOBAL: LEGOBATMAN 0x00a958bc
extern char *g_unk00a958bc;
// GLOBAL: LEGOBATMAN 0x00a958c0
extern char *g_unk00a958c0;
// GLOBAL: LEGOBATMAN 0x009cacc4
extern i32 g_unk009cacc4;
// GLOBAL: LEGOBATMAN 0x009cace4
extern f32 g_unk009cace4;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 g_unk00a95fe0;
// GLOBAL: LEGOBATMAN 0x00a95fe4
extern f32 g_unk00a95fe4;
// GLOBAL: LEGOBATMAN 0x00a28b4c
extern i32 g_unk00a28b4c;
// GLOBAL: LEGOBATMAN 0x00a28b50
extern i32 g_unk00a28b50;
// GLOBAL: LEGOBATMAN 0x00960894
extern char *g_unk00960894;
// GLOBAL: LEGOBATMAN 0x009c59f0
extern char g_9c59f0[];
extern char *g_unk009c59cc;
// GLOBAL: LEGOBATMAN 0x00a96020
extern f32 g_unk00a96020;
// GLOBAL: LEGOBATMAN 0x009cadec
extern f32 g_unk009cadec;

// FUNCTION: LEGOBATMAN 0x004b2a10
static i32 FUN_004b2a10(MENU *menu) {
  f32 music_volume;
  if (g_unk009c59cc[0xb] == 0) {
    music_volume = 0.0f;
  } else {
    music_volume = GameGetMusicVolume((OPTIONSSAVE_s *)g_9c59f0);
  }
  if (g_unk009cacc4 != 0) {
    if (g_unk009cacc4 == 1) {
      if (g_unk009cace4 > 0.0f) {
        g_unk009cace4 -= g_unk00a95fe0;
      } else {
        g_unk009cadec += g_unk00a95fe0 * 2.0f;
        if (g_unk009cadec > 1.0f) {
          g_unk009cadec = 1.0f;
          g_unk009cacc4 = 0;
        }
      }
    } else if (g_unk009cace4 > 0.0f) {
      music_volume = 0.0f;
      g_unk009cace4 -= g_unk00a95fe0;
      if (g_unk009cace4 <= 0.0f) {
        if (g_unk00a28b4c == 0) {
          music_man.StopAll(0);
          MusicClearAll();
          FUN_0055acd0();
        }
        FUN_00674a00(g_unk00936e80[g_unk009cae68].name, &g_unk00a958bc,
                     &g_unk00a958c0, g_unk00a95fe4, 0,
                     (f32)(u8)g_unk009c59cc[0xa] / 10.0f,
                     (u8)g_unk009c59cc[0x10]);
        FinishLoop(2);
        g_unk009cae68 = 0;
        ResetTimer((TIMER_s *)&g_unk00a96020, 0.0f);
        CUTINFO_s *cut =
            CutScene_Find(*(cutsys_s **)(g_unk00960894 + 0x2af0), "titles");
        if (cut != 0 && cut->object != 0 && (cut->object->flags & 2) != 0) {
          cut->object->speed = 1.0f;
          cut->speed = cut->object->speed;
          cut->time = 0.0f;
          cut->object->rate = cut->frames * g_unk00a95fe4;
        }
        menu->menu_time = 0.0f;
        menu->time_04 = 0.0f;
        if (GetMenuID() == 1) {
          BackupMenu();
        }
        g_unk009cadec = 0.0f;
        g_unk009cacc4 = 1;
        g_unk009cace4 = 0.5f;
        if (g_unk00a28b4c == 0 && g_unk00a28b50 == 0) {
          music_man.StopAll(0);
          FUN_005a0960(*(Unk5a08a0Obj **)(g_unk00960894 + 0x12c), 0,
                       (Unk5a0960Flag *)(g_unk009c59cc + 4), 0);
        }
      }
    } else if (g_unk009cacc4 == 2) {
      g_unk009cadec -= g_unk00a95fe0 * 2.0f;
      if (g_unk009cadec <= 0.0f) {
        g_unk009cadec = 0.0f;
        g_unk009cace4 = 0.1f;
      }
      music_volume *= g_unk009cadec;
    }
    legoSetMusicVolume(music_volume);
    return 1;
  }
  legoSetMusicVolume(music_volume);
  return 0;
}

struct Unk004b2d90Opts {
  char pad0[0xc];
  u8 flag; // 0xc
};
// GLOBAL: LEGOBATMAN 0x00ab0578
extern Unk004b2d90Opts *g_unk00ab0578;
// GLOBAL: LEGOBATMAN 0x009cae6c
extern f32 g_unk009cae6c;
// GLOBAL: LEGOBATMAN 0x009cae70
extern f32 g_unk009cae70;
// GLOBAL: LEGOBATMAN 0x00941074
extern f32 g_unk00941074;
// GLOBAL: LEGOBATMAN 0x00941078
extern f32 g_unk00941078;
// GLOBAL: LEGOBATMAN 0x009ca25c
extern f32 g_unk009ca25c;
// GLOBAL: LEGOBATMAN 0x009ca260
extern f32 g_unk009ca260;
// GLOBAL: LEGOBATMAN 0x009cd85c
extern i16 g_unk009cd85c;

// FUNCTION: LEGOBATMAN 0x004b2d90
void FUN_004b2d90(void) {
  f32 v[3]; // v[2] pulse, v[0] and v[1] the two screen offsets
  v[2] =
      NuSinApprox((i32)(NuFmod(g_unk00a95ff8, 0.25f) * 4.0 * 65536.0)) * 0.25 +
      0.75;
  v[0] = (g_unk00ab0578 != 0 && g_unk00ab0578->flag != 0) ? g_unk009cae70
                                                          : g_unk009cae6c;
  v[1] = (g_unk00ab0578 != 0 && g_unk00ab0578->flag != 0) ? g_unk00941078
                                                          : g_unk00941074;
  SmartTextEx(
      TTab[g_unk009cd85c], v[1], v[0], 1.0f, 0.6f, 0.6f, 0.6f, 0, 0xff, 0xff,
      0xff, 1.0f, 1, 0, 0,
      (u32)(i64)(g_unk009cadec * 128.0 * v[2] * g_unk009ca25c * g_unk009ca260));
}

// from saga-pc legogame/menu.cpp
// FUNCTION: LEGOBATMAN 0x004b2ee0
void MenuEnterNewGame(MENU *menu) {
  if (MenuLoadOccurred == 0 && startnewgame_initiated == 0 &&
      startnewgame == 0) {
    saveload_autosave = -1;
  }
}

// GLOBAL: LEGOBATMAN 0x009cae54
extern i32 g_unk009cae54;
// GLOBAL: LEGOBATMAN 0x00941054
static f32 g_unk00941054 = -0.5f;
// GLOBAL: LEGOBATMAN 0x00ad11c4
extern i32 g_unk00ad11c4;
struct Unk00ad11c0 {
  i32 unk00;
  i16 area; // 0x4
};
// GLOBAL: LEGOBATMAN 0x00ad11c0
extern Unk00ad11c0 *g_unk00ad11c0;
struct Unk00aca554Area {
  char pad0[0x78];
  i16 name; // 0x78
  char pad7a[0xbc - 0x7a];
};
// GLOBAL: LEGOBATMAN 0x00aca554
extern Unk00aca554Area *g_unk00aca554;
extern "C" i16 g_unk009cd858, g_unk009cd938, g_unk009cda98;
// GLOBAL: LEGOBATMAN 0x00941070
extern i32 g_unk00941070;
// GLOBAL: LEGOBATMAN 0x009d5854
extern char *g_unk009d5854;
extern "C" i32 MenuA;
extern "C" i16 g_unk009cd884;
extern "C" i32 g_unk00ab0950;
extern "C" void _DrawMenuEntryEx(MENU *menu, char *text, u8 alpha);

// FUNCTION: LEGOBATMAN 0x004b32d0
void FUN_004b32d0(MENU *menu) {
  i32 menu_alpha = (i32)((f32)MenuA * g_unk009cadec);
  if (MenuLoadOccurred != 0 || g_unk009cae54 != 0) {
    return;
  }
  f32 title_alpha;
  if (g_unk00a96020 < 3.5) {
    title_alpha = 0.0f;
  } else if (g_unk00a96020 < 4.0f) {
    title_alpha = NuSinApprox((i32)((g_unk00a96020 - 3.5) * 16384.0 * 2.0));
  } else {
    title_alpha = 1.0f;
  }
  menu->draw_y = g_unk00941054 - menu->centre_offset;
  i32 alpha = (i32)((f32)menu_alpha * title_alpha);
  _DrawMenuEntryEx(menu,
                   TTab[g_unk00ab0950 != 0 && g_unk00ad11c4 > 0
                            ? (i32)g_unk00aca554[g_unk00ad11c0->area].name
                            : (i32)g_unk009cd858],
                   alpha);
  if (g_unk00ab0950 == 0) {
    _DrawMenuEntryEx(menu, TTab[g_unk009cd938], alpha);
  }
  if (g_unk00ab0950 == 0 && g_unk00941070 != -1) {
    _DrawMenuEntryEx(menu, TTab[g_unk009cda98], alpha);
  }
  _DrawMenuEntryEx(menu, TTab[g_unk009cd884], alpha);
  if (g_unk009d58f0 == 0) {
    _PCInitStrings();
  }
  _DrawMenuEntryEx(menu, g_unk009d5854, alpha);
  if (g_unk00ab0950 != 0) {
    FUN_004b2d90();
  }
}

extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                       f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                       u8 green, u8 blue);

extern i32 menu_flash;

void Text_MakeScore(u32 score, char *text);

void BackupMenu(void);

void NuPadMapPlayerToPort(int player, int port);

void ResumeGame(i32 play_sound);

extern i8 DropInPendingPlayer;

struct Unk004b3560Pad {
  i32 f0;
  u32 held;              // 0x4
  u32 pressed;           // 0x8
  u32 alternate_held;    // 0xc
  u32 alternate_pressed; // 0x10
  char pad14[0x60 - 0x14];
};
struct Unk004b3560Player {
  char pad0[0x1f8];
  u32 flags_1f8; // 0x1f8
  u32 flags_1fc; // 0x1fc
  char pad200[0x112c - 0x200];
  Unk004b3560Pad *pad; // 0x112c
};
typedef struct LANGUAGEDATA_s {
  i32 language;
  char *name;
} LANGUAGEDATA;
extern LANGUAGEDATA *Text_LanguageList;
extern i32 LANGUAGECOUNT;
void Text_SetLanguage(i32 language, i32 unused);
void BackupMenu(void);

// from saga-pc legogame/menu.cpp
// FUNCTION: LEGOBATMAN 0x004b34d0
void FUN_004b34d0(MENU *menu) {
  if (menu->confirm_pressed || menu->time_04 >= 10.0f) {
    Text_SetLanguage(Text_LanguageList[menu->selected_item].language, 1);
    BackupMenu();
  }
}

// from saga-pc legogame/menu.cpp
// FUNCTION: LEGOBATMAN 0x004b3520
void MenuDrawSelectLanguage(MENU *menu) {
  for (i32 i = 0; i < LANGUAGECOUNT; ++i) {
    GameDrawMenuEntry(menu, Text_LanguageList[i].name);
  }
}

// GLOBAL: LEGOBATMAN 0x0099e384
extern i32 g_unk0099e384;
extern char GameMenu[];
// GLOBAL: LEGOBATMAN 0x009caf28
extern u8 g_unk009caf28;
// GLOBAL: LEGOBATMAN 0x009cae30
extern "C" i32 g_unk009cae30;
// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 g_unk00ab093c;
// GLOBAL: LEGOBATMAN 0x00ab0940
extern i32 g_unk00ab0940;
// GLOBAL: LEGOBATMAN 0x00960308
extern i32 pause_i_pad;
// GLOBAL: LEGOBATMAN 0x00a96388
extern Unk004b3560Pad g_unk00a96388[2];
// GLOBAL: LEGOBATMAN 0x00aca8a8
extern i32 g_unk00aca8a8;
// GLOBAL: LEGOBATMAN 0x00aca8c0
extern i32 g_unk00aca8c0;
struct Unk004b3560Progress {
  u8 active;
  u8 pad01[0x14 - 0x1];
};
// GLOBAL: LEGOBATMAN 0x00ab365e
extern Unk004b3560Progress g_unk00ab365eProgress[2];
// GLOBAL: LEGOBATMAN 0x00ab3960
extern Unk004b3560Player *g_unk00ab3960[2];
// GLOBAL: LEGOBATMAN 0x00a97ba8
extern i32 g_unk00a97ba8;
// GLOBAL: LEGOBATMAN 0x009cabf4
extern i32 g_unk009cabf4;
// GLOBAL: LEGOBATMAN 0x00936284
extern i32 g_unk00936284;
// GLOBAL: LEGOBATMAN 0x00ad341c
extern i32 g_unk00ad341c;
// GLOBAL: LEGOBATMAN 0x00a97d70
extern f32 g_unk00a97d70;
// GLOBAL: LEGOBATMAN 0x009c5a10
extern i32 g_unk009c5a10;
// GLOBAL: LEGOBATMAN 0x00aca89c
extern i32 g_unk00aca89c;
// GLOBAL: LEGOBATMAN 0x0095f724
extern u32 g_unk0095f724;
// GLOBAL: LEGOBATMAN 0x0095f754
extern u32 g_unk0095f754;
// GLOBAL: LEGOBATMAN 0x0095f778
extern u32 g_unk0095f778;
// GLOBAL: LEGOBATMAN 0x0095f77c
extern u32 g_unk0095f77c;
// GLOBAL: LEGOBATMAN 0x0099e380
extern i32 g_unk0099e380;
// GLOBAL: LEGOBATMAN 0x00acafd0
extern i32 g_unk00acafd0;
// GLOBAL: LEGOBATMAN 0x00aca570
extern i32 g_unk00aca570;
void FUN_004b1c60();
i32 Unk_00499190();
extern "C" void TextInputSetKeyboardOverride(i32 value);
void PcInput_SetCtrlStringPlayer(signed char v);
void loadsaveCallEachFrame(void);
void ResumeGame(i32 play_sound);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
i32 FUN_006bfaf0(u32 held, u32 pressed, u32 alternate_held,
                 u32 alternate_pressed, f32 frametime, u32 select, u32 cancel,
                 u32 start, u32 back);

// FUNCTION: LEGOBATMAN 0x004b3560
void FUN_004b3560(Unk004b3560Pad *pad, i32 check_buttons) {
  MENU *menu;
  i32 menu_id = GetMenuID();
  i32 menu_active;
  i32 both_pads;
  i32 second_active;
  i32 first_active;
  i32 previous_item;
  i32 previous_column;
  i32 result;
  i32 previous_menu;
  i32 widescreen;
  if (check_buttons != 0 && g_unk00960894 != 0) {
    FUN_004b1c60();
  }
  menu_active = GetMenuID() != -1;
  if (g_unk00960894 != 0 &&
      (*(u32 *)(*(char **)(g_unk00960894 + 0x12c) + 0x64) & 0x400) != 0) {
    menu_active = 1;
  }
  if (Unk_00499190() == 0 && menu_active != 0) {
    if (g_unk009caf28 == 0) {
      TextInputSetKeyboardOverride(1);
      g_unk009caf28 = 1;
    }
  } else if (g_unk009caf28 != 0) {
    PcInput_SetCtrlStringPlayer(-1);
    TextInputSetKeyboardOverride(0);
    g_unk009caf28 = 0;
    g_unk009cae30 = 0;
  }
  menu = (MENU *)(GameMenu + g_unk0099e384 * 0xe0);
  previous_menu = menu->menu;
  both_pads = 0;
  if ((g_unk00ab093c != 0 || g_unk00ab0940 != 0) && pause_i_pad != -1) {
    pad = &g_unk00a96388[pause_i_pad];
  } else if (g_unk00960894 == 0) {
    both_pads = 1;
  } else if (menu_id != -1 &&
             *(i32 *)(g_unk00960894 + 0x12c) == g_unk00aca8a8) {
    both_pads = 0;
  } else if ((menu_id == 0x14 && g_unk00ab365eProgress[0].active != 0 &&
              g_unk00ab365eProgress[1].active != 0) ||
             (g_unk00ab3960[0] != 0 &&
              (g_unk00ab3960[0]->flags_1fc & 0x80) != 0 &&
              g_unk00ab3960[1] != 0 &&
              (g_unk00ab3960[1]->flags_1fc & 0x80) != 0)) {
    both_pads = 1;
  } else if (pad == &g_unk00a96388[0]) {
    if (*(i32 *)(g_unk00960894 + 0x12c) == g_unk00aca8c0) {
      first_active = g_unk00ab365eProgress[0].active;
      second_active = g_unk00ab365eProgress[1].active;
      if (second_active != 0 && first_active == 0) {
        pad = &g_unk00a96388[1];
      }
    } else if (g_unk00ab3960[0] != 0 && g_unk00ab3960[1] != 0) {
      first_active = (g_unk00ab3960[0]->flags_1fc >> 7) & 1;
      second_active = (g_unk00ab3960[1]->flags_1fc >> 7) & 1;
      if ((g_unk00ab3960[0]->flags_1f8 & 0x40000) != 0) {
        first_active = 0;
      }
      if ((g_unk00ab3960[1]->flags_1f8 & 0x40000) != 0) {
        second_active = 0;
      }
      if (second_active != 0 && first_active == 0) {
        pad = g_unk00ab3960[1]->pad;
      }
    } else {
      first_active = 0;
      second_active = 0;
    }
    if (first_active == 0 && second_active == 0) {
      both_pads = 1;
      g_unk00a97ba8 = 1;
    }
  }
  if (g_unk009cabf4 == 0) {
    widescreen = (u8)g_unk009c59cc[0x10];
    if (g_unk00936284 >= 0 && g_unk00ad341c != 1) {
      loadsaveCallEachFrame();
      if (g_unk00ad341c == 1) {
        g_unk009c59cc[5] = g_unk00936284 == 0;
        g_unk009c59cc[4] = g_unk009c59cc[5];
      }
    } else {
      loadsaveCallEachFrame();
    }
    g_unk009c59cc[0x10] = widescreen;
  }
  if (!(g_unk00a97d70 > 0.0f) && g_unk009c5a10 == 0 && g_unk00aca89c == 0 &&
      g_unk009cabf4 == 0) {
    u32 held;
    u32 pressed;
    u32 alternate_held;
    u32 alternate_pressed;
    if (menu_id == 1 && g_unk00a96020 < 4.0f) {
      pressed = 0;
      held = 0;
      alternate_pressed = 0;
      alternate_held = 0;
    } else if (both_pads != 0) {
      held = g_unk00a96388[0].held | g_unk00a96388[1].held;
      pressed = g_unk00a96388[0].pressed | g_unk00a96388[1].pressed;
      alternate_held =
          g_unk00a96388[0].alternate_held | g_unk00a96388[1].alternate_held;
      alternate_pressed = g_unk00a96388[0].alternate_pressed |
                          g_unk00a96388[1].alternate_pressed;
    } else {
      Unk004b3560Pad *input = pad;
      held = input->held;
      pressed = input->pressed;
      alternate_held = input->alternate_held;
      alternate_pressed = input->alternate_pressed;
    }
    previous_item = menu->selected_item;
    previous_column = menu->selected_item_column;
    result = FUN_006bfaf0(held, pressed, alternate_held, alternate_pressed,
                          g_unk00a95fe0, g_unk0095f778, g_unk0095f77c,
                          g_unk0095f724, g_unk0095f754);
    if (g_unk0099e380 == -1 && menu->selected_item != -1 &&
        menu->selected_item_column != -1 && previous_item != -1 &&
        previous_column != -1 &&
        (menu->selected_item != previous_item ||
         menu->selected_item_column != previous_column) &&
        GetMenuID() == menu_id) {
      GameAudio_PlaySfx(0x42, 0, 0, 0);
    }
    if (result == 1 && g_unk00ab093c != 0) {
      ResumeGame(1);
    }
  }
  if (previous_menu != -1 && g_unk00aca89c != 0 && g_unk00acafd0 == 0) {
    g_unk00aca570 = 1;
  }
}

extern i8 DropInConfigurationPlayer;

i32 PcControlUpdate(struct FRAME_PAD *, struct FRAME_PAD *, f32);

extern f32 FRAMETIME;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legogame/menu.cpp
// FUNCTION: LEGOBATMAN 0x004b3a80
void MenuUpdateControlSetup(MENU *) {
  i32 result = PcControlUpdate(Game_NuPad[0], Game_NuPad[1], FRAMETIME);
  if (DropInConfigurationPlayer >= 0) {
    if (result == 3) {
      DropInPendingPlayer = DropInConfigurationPlayer;
      DropInConfigurationPlayer = -1;
      ResumeGame(0);
    } else if (result == 2) {
      NuPadMapPlayerToPort(DropInConfigurationPlayer, -1);
      DropInConfigurationPlayer = -1;
      ResumeGame(0);
    }
  } else if (!result) {
    BackupMenu();
  }
}

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void FUN_004086c0(i32 a, i32 b, i32 c, i32 d);

// FUNCTION: LEGOBATMAN 0x004b3bb0
void MenuPlayBonusSfx(void) {
  GameAudio_PlaySfx(0x43, 0, 0, 0);
  FUN_004086c0(1, -1, -1, 0);
}

extern void *WORLD;
extern f32 g_unk_00aca840;
extern u8 g_unk_00aca82c;
extern f32 g_unk_009cca7c;
extern char GameMenu[];
extern const f32 g_unk_00851108;
extern const f32 g_unk_00851120;
i32 FUN_00401af0(void *world);
void FUN_00401c71(void);
void *
InteractiveDisplayManager_IsDisplayOfClassInteractiveMode(const char *name);
void MenuRememberCursor(void *menu);
void MenuReset(void);
void Hint_Reset(void);

extern f32 g_unk00a96020;
extern i32 g_unk009cacc4;
extern i32 saveload_savepresent;
i32 Unk_00522300(u32 mask, u8 flags, i32 *out1, i32 *out2, i32 check);
MENU *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);
void PcInput_SetCtrlStringPlayer(signed char v);
extern "C" i32 PcInput_RemapVirtualKeyboard(i32 port, i32 slot);
char PcInput_SelectConfiguration(i32 a, i32 b, i32 c);
void NuPadUpdatePads(void);

i32 PcControlUpdate(struct FRAME_PAD *first, struct FRAME_PAD *second,
                    f32 elapsed);
// GLOBAL: LEGOBATMAN 0x00a96384
extern struct FRAME_PAD **g_unk00a96384;

// from saga-pc legogame/menu.cpp
// FUNCTION: LEGOBATMAN 0x004b3be0
void FUN_004b3be0(MENU *unused0) {
  i32 result =
      PcControlUpdate(g_unk00a96384[0], g_unk00a96384[1], g_unk00a95fe0);
  if (result == 2) {
    BackupMenu();
  } else if (result == 3) {
    BackupMenu();
    NewMenuBatte(1, saveload_savepresent != 0, -1);
  }
}

// FUNCTION: LEGOBATMAN 0x004b3c40
void Unk_004b3c40(void) {}

// FUNCTION: LEGOBATMAN 0x004b3c50
void Unk_004b3c50(void) {}

// FUNCTION: LEGOBATMAN 0x004b3c60
void FUN_004b3c60(MENU *menu) {
  i32 kind;
  i32 value;
  if (FUN_004b2a10(menu)) {
    return;
  }
  if (menu->menu_time >= 30.0) {
    g_unk009cacc4 = 2;
    return;
  }
  if (!(g_unk00a96020 >= 3.0f)) {
    return;
  }
  PcInput_SetCtrlStringPlayer(0);
  i32 port = Unk_00522300(0, 26, &kind, &value, 1);
  if (port < 0) {
    return;
  }
  port = PcInput_RemapVirtualKeyboard(port, 0);
  NuPadMapPlayerToPort(0, port);
  NuPadUpdatePads();
  PcInput_SetCtrlStringPlayer(0);
  if (PcInput_SelectConfiguration(port, 0, -1)) {
    NewMenuBatte(1, saveload_savepresent != 0, -1);
    GameAudio_PlaySfx(0x43, 0, 0, 0);
  } else {
    NewMenuBatte(0x18, 0, -1);
    GameAudio_PlaySfx(0x43, 0, 0, 0);
  }
}

extern "C" i32 Players_BothActive();
extern "C" struct MISSIONDATA *Mission_Active(struct MISSIONSYS *ms);
extern "C" void _DrawMenuEntryEx(MENU *menu, char *text, u8 alpha);
extern "C" void FUN_0040200e(void *a, void *b, i32 c);
extern "C" i32 g_unk009cae30;
extern "C" i16 g_unk009cd86c, g_unk009cd884, g_unk009cd948, g_unk009cd8d0,
    g_unk009cd928, g_unk009cd894;
extern "C" i32 ChallengeMode, SuperStory, GAMEDEMO, MenuA;
extern "C" u8 g_unkad6970, g_unkad6971, g_unkad6972;
extern "C" f64 g_unk00851018;
struct WorldView {
  char pad0[0x12c];
  char *p12c;
  char *p130;
};
#define WORLD_V ((WorldView *)WORLD)

// GLOBAL: LEGOBATMAN 0x0094107c
extern f32 g_unk0094107c;
// GLOBAL: LEGOBATMAN 0x00941080
extern f32 g_unk00941080;
// GLOBAL: LEGOBATMAN 0x0099e4a8
extern char *g_unk0099e4a8;

// FUNCTION: LEGOBATMAN 0x004b3d60
void FUN_004b3d60(MENU *menu) {
  if (g_unk00a96020 >= 3.0f && g_unk00a96028 < 0.666f) {
    f32 y = g_unk00ab0578 != 0 && g_unk00ab0578->flag != 0 ? g_unk00941080
                                                           : g_unk0094107c;
    SmartTextEx(g_unk0099e4a8, 0.0f, y, 1.0f, g_unk0099e3c4, g_unk0099e3c4,
                g_unk0099e3c4, 0, 255, 255, 255, 1.7f, 1, 0, 0,
                (i32)((f32)g_unk00ad7304 * g_unk009cadec));
  }
  if (g_unk00ab0950 != 0 && g_unk00a96020 >= 3.0f) {
    FUN_004b2d90();
  }
}

struct Unk004b3e80Player {
  char pad0[0x112c];
  Unk004b3560Pad *pad; // 0x112c
  char pad1130[0x1410 - 0x1130];
  u32 flags_1410; // 0x1410
};
// GLOBAL: LEGOBATMAN 0x00ab3960
extern Unk004b3e80Player *Player[8];
void FUN_0042e280(i32 player, i32 resume, i32 quiet, i32 unused);
struct WORLDINFO_s;
struct LEVELDATA_s;
LEVELDATA_s *CanSaveAndExit(WORLDINFO_s *world);
i32 GameAudio_GetSfxId(i32 sfx);

// from saga-pc legogame/menu.cpp (MenuUpdatePauseMain)
// FUNCTION: LEGOBATMAN 0x004b3e80
void FUN_004b3e80(MENU *menu) {
  if (!menu->confirm_pressed) {
    return;
  }
  i32 both = Players_BothActive();
  if (g_unk009cae30) {
    both = 0;
  }
  g_unk0099e380 = GameAudio_GetSfxId(0x43);
  i32 item = menu->selected_item;
  if (item == 0) {
    ResumeGame(1);
    return;
  }
  i32 next = 2;
  if (item == 1) {
    NewMenuBatte(4, -1, -1);
    return;
  }
  if (!g_unk00ab0950) {
    next = 3;
    if (item == 2) {
      if (SuperStory || ChallengeMode || Mission_Active(0)) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      } else {
        NewMenuBatte(5, -1, -1);
      }
      return;
    }
  }
  if (both) {
    i32 drop_item = next++;
    if (item == drop_item) {
      i32 player = -1;
      for (i32 i = 0; i < 8; ++i) {
        if (Player[i] && Player[i]->pad == &g_unk00a96388[pause_i_pad]) {
          player = i;
        }
        if (Player[i]) {
          Player[i]->flags_1410 &= ~0x2000000u;
        }
      }
      if (player != -1) {
        FUN_0042e280(player, 1, 0, 0);
      }
      return;
    }
  }
  if (item == next) {
    NewMenuBatte(6, CanSaveAndExit((WORLDINFO_s *)g_unk00960894) != 0 ? 2 : 1,
                 -1);
  }
}

// FUNCTION: LEGOBATMAN 0x004b40f0
void FUN_004b40f0(MENU *menu) {
  i32 both = Players_BothActive();
  if (g_unk009cae30 != 0) {
    both = 0;
  }
  g_unkad6971 = 0;
  g_unkad6972 = 0xff;
  g_unkad6970 = 0x3f;
  GameDrawMenuEntry(menu, TTab[g_unk009cd86c]);
  GameDrawMenuEntry(menu, TTab[g_unk009cd884]);
  if (GAMEDEMO == 0) {
    if (SuperStory == 0 && ChallengeMode == 0 && Mission_Active(0) == 0) {
      GameDrawMenuEntry(menu, TTab[g_unk009cd948]);
    } else {
      _DrawMenuEntryEx(menu, TTab[g_unk009cd948],
                       (u8)(i32)(MenuA * g_unk00851018));
    }
  }
  if (both) {
    GameDrawMenuEntry(menu, TTab[g_unk009cd8d0]);
  }
  char *last_entry;
  if ((*(u32 *)(WORLD_V->p12c + 0x64) & 0x1000000) == 0) {
    if (GAMEDEMO != 0) {
      last_entry = TTab[g_unk009cd928];
    } else {
      i32 idx;
      FUN_0040200e(WORLD_V->p130, &idx, 0);
      last_entry = TTab[idx];
    }
  } else {
    last_entry = TTab[g_unk009cd894];
  }
  GameDrawMenuEntry(menu, last_entry);
}

struct WORLDINFO_s;
void Door_Reset();
void Players_InitPositions(WORLDINFO_s *world);
void NewGameMode();
i32 GameAudio_GetSfxId(i32 sfx);
void Whippers_RestartSfxUnk006058c0(WORLDINFO_s *world);
// GLOBAL: LEGOBATMAN 0x00ab089c
extern i32 ResetBits;
// GLOBAL: LEGOBATMAN 0x009c5a58
extern i32 g_unk009c5a58;

// FUNCTION: LEGOBATMAN 0x004b42e0
void FUN_004b42e0(MENU *menu) {
  if (menu->confirm_pressed != 0) {
    if (menu->selected_item == 0) {
      Door_Reset();
      Players_InitPositions((WORLDINFO_s *)g_unk00960894);
      NewGameMode();
      ResetBits |= 0x21;
      g_unk009c5a58 = 1;
      g_unk0099e380 = GameAudio_GetSfxId(0x43);
      Whippers_RestartSfxUnk006058c0((WORLDINFO_s *)g_unk00960894);
    } else {
      BackupMenu();
      g_unk0099e380 = GameAudio_GetSfxId(0x44);
    }
  } else if (menu->cancel_pressed != 0) {
    BackupMenu();
    g_unk0099e380 = GameAudio_GetSfxId(0x44);
  }
}

// GLOBAL: LEGOBATMAN 0x009cd874
extern i16 g_unk009cd874;
// GLOBAL: LEGOBATMAN 0x009cd898
extern i16 g_unk009cd898;
// GLOBAL: LEGOBATMAN 0x009cd8a8
extern i16 g_unk009cd8a8;
// GLOBAL: LEGOBATMAN 0x00ad72c8
extern i32 g_unk00ad72c8;
// GLOBAL: LEGOBATMAN 0x00941058
extern u8 g_unk00941058;
// GLOBAL: LEGOBATMAN 0x00941059
extern u8 g_unk00941059;
// GLOBAL: LEGOBATMAN 0x009cae40
extern u8 g_unk009cae40;

// FUNCTION: LEGOBATMAN 0x004b4370
void MenuDrawPauseRestart(MENU *menu) {
  if (g_unk00ad72c8 == 0) {
    SmartTextEx(TTab[g_unk009cd874], g_unk00aca820,
                (f32)(menu->draw_y - g_unk0099e3cc * 1.5), 1.0f, g_unk0099e3c4,
                g_unk0099e3c4, g_unk0099e3c4, g_unk00aca81c, g_unk00941058,
                g_unk00941059, g_unk009cae40, 1.7f, 1, 0, 0, g_unk00ad7304);
  }
  GameDrawMenuEntry(menu, TTab[g_unk009cd898]);
  GameDrawMenuEntry(menu, TTab[g_unk009cd8a8]);
}

struct LEVELDATA_s;
struct WORLDINFO_s;
LEVELDATA_s *CanSaveAndExit(WORLDINFO_s *world);

// GLOBAL: LEGOBATMAN 0x00ab0898
extern i32 g_unk00ab0898;
// GLOBAL: LEGOBATMAN 0x00ad1178
extern i32 g_unk00ad1178;
// GLOBAL: LEGOBATMAN 0x00ad1168
extern i32 g_unk00ad1168[2];
// GLOBAL: LEGOBATMAN 0x00ad3444
extern i32 g_unk00ad3444;
extern i32 pause_i_pad;
// GLOBAL: LEGOBATMAN 0x0093f558
extern char g_unk0093f558;
// GLOBAL: LEGOBATMAN 0x0093f4dc
extern i32 HubArcadePointGoals[];
// GLOBAL: LEGOBATMAN 0x009cd92c
extern i16 g_unk009cd92c;
// GLOBAL: LEGOBATMAN 0x009cd954
extern i16 g_unk009cd954;
// GLOBAL: LEGOBATMAN 0x009cd958
extern i16 g_unk009cd958;
// GLOBAL: LEGOBATMAN 0x009cd880
extern i16 g_unk009cd880;
// GLOBAL: LEGOBATMAN 0x009cd7c0
extern i16 g_unk009cd7c0;
// GLOBAL: LEGOBATMAN 0x009cd7fc
extern i16 g_unk009cd7fc;
// GLOBAL: LEGOBATMAN 0x009cd800
extern i16 g_unk009cd800;
// GLOBAL: LEGOBATMAN 0x009cd718
extern i16 g_unk009cd718;
// GLOBAL: LEGOBATMAN 0x009cd82c
extern i16 g_unk009cd82c;
// GLOBAL: LEGOBATMAN 0x009cd6c8
extern i16 g_unk009cd6c8;
// GLOBAL: LEGOBATMAN 0x009cd780
extern i16 g_unk009cd780;
// GLOBAL: LEGOBATMAN 0x009cd8c4
extern i16 g_unk009cd8c4;

// FUNCTION: LEGOBATMAN 0x004b46c0
void FUN_004b46c0(MENU *menu) {
  i32 big = (i32)CanSaveAndExit((WORLDINFO_s *)WORLD);
  f32 k = 1.5f;
  char *text;
  char *sub;
  i32 idx;

  FUN_0040200e(WORLD_V->p130, 0, (i32)&idx);
  if (big != 0) {
    text = TTab[idx];
    sub = TTab[g_unk009cd954];
    k = 2.0f;
  } else if (g_unk00ab0950 != 0) {
    text = TTab[g_unk009cd92c];
    sub = TTab[g_unk009cd954];
  } else if ((*(u32 *)(WORLD_V->p12c + 0x64) & 0x1000000) == 0) {
    text = TTab[idx];
    if (g_unk00ad1178 != 0) {
      sub = 0;
      if (pause_i_pad != -1) {
        if (HubArcadePointGoals[g_unk0093f558] > 0 &&
            g_unk00ad1168[pause_i_pad] < g_unk00ad1168[pause_i_pad == 0]) {
          sub = TTab[g_unk009cd7fc];
        } else {
          sub = TTab[g_unk009cd800];
        }
      }
    } else {
      if (g_unk00ab0898 != 0) {
        sub = TTab[g_unk009cd958];
      } else {
        sub = TTab[g_unk009cd954];
      }
    }
  } else {
    text = TTab[g_unk009cd880];
    sub = TTab[g_unk009cd7c0];
  }
  if (g_unk00ad72c8 == 0) {
    SmartTextEx(text, g_unk00aca820,
                ((Unk004b1a20Obj *)menu)->y - g_unk0099e3cc * k, 1.0f,
                g_unk0099e3c4, g_unk0099e3c4, g_unk0099e3c4, g_unk00aca81c,
                g_unk00941058, g_unk00941059, g_unk009cae40, 1.7f, 1, 0, 0,
                g_unk00ad7304);
    if (sub != 0 && menu->selected_item == menu->first_row) {
      FUN_004b1a20(sub, (Unk004b1a20Obj *)menu, k, big);
    }
  }
  if (big != 0) {
    GameDrawMenuEntry(menu, TTab[g_unk009cd718]);
    if (g_unk00ad3444 != 0 && g_unk009cd82c != g_unk009cd6c8 &&
        TTab[g_unk009cd82c] != 0) {
      GameDrawMenuEntry(menu, TTab[g_unk009cd82c]);
    } else {
      GameDrawMenuEntry(menu, TTab[g_unk009cd780]);
    }
    GameDrawMenuEntry(menu, TTab[g_unk009cd8c4]);
  } else {
    GameDrawMenuEntry(menu, TTab[g_unk009cd898]);
    GameDrawMenuEntry(menu, TTab[g_unk009cd8a8]);
  }
}

// FUNCTION: LEGOBATMAN 0x004b49e0
void FUN_004b49e0(void) {
  g_unk_00aca840 = 0.6f;
  g_unk_00aca82c = 1;
  if (FUN_00401af0(WORLD) != 0 ||
      InteractiveDisplayManager_IsDisplayOfClassInteractiveMode(
          "ShopComputer") != 0) {
    g_unk_009cca7c = 2.0f;
  }
  MenuRememberCursor(GameMenu + g_unk0099e384 * 0xe0);
  MenuReset();
  FUN_00401c71();
  Hint_Reset();
}

struct IconDrawName;
struct NUHSPECIAL;
void FUN_004efca0(void);
// GLOBAL: LEGOBATMAN 0x009cae74
extern i32 g_unk009cae74;
void FUN_0061f8f0(i32 id, IconDrawName *name, f32 x, f32 y, f32 z, f32 scale,
                  i32 special_index, f32 alpha_a, f32 alpha_b, i32 draw_icon,
                  NUHSPECIAL *special);
void DrawPlayerIconPrompts(i32 a, i32 b, f32 c, i32 d, i32 e, i32 f, i32 g,
                           i32 h, i32 i, f32 j, i32 k, i32 l, i32 m, i32 n);
i32 Hub_GetUnk009c96cc();
i32 Unk_00499e60(i32 area);
bool Hub_HasUnk009c9130();
i32 FUN_00499d70();
void CoinTotal_Draw(i32 total, f32 y, f32 scale, i32 remember_positions,
                    f32 icon_phase, i32 red, i32 green, i32 blue);
// GLOBAL: LEGOBATMAN 0x00aca818
extern u8 HubMissionActive0;
// GLOBAL: LEGOBATMAN 0x00aca819
extern u8 HubMissionActive1;
// GLOBAL: LEGOBATMAN 0x009437e8
extern f32 g_unk009437e8;
// GLOBAL: LEGOBATMAN 0x00aca814
extern i16 HubFreePlayModel[2];
// GLOBAL: LEGOBATMAN 0x00943810
extern f32 g_unk00943810;
// GLOBAL: LEGOBATMAN 0x00943814
extern f32 g_unk00943814;
// GLOBAL: LEGOBATMAN 0x00acb6dc
extern i32 g_unk00acb6dc;
// GLOBAL: LEGOBATMAN 0x009c910c
extern i32 g_unk009c910c;
// GLOBAL: LEGOBATMAN 0x00aca594
extern u8 *g_unk00aca594;
// GLOBAL: LEGOBATMAN 0x009cca7c
extern f32 g_unk_009cca7c;
// GLOBAL: LEGOBATMAN 0x009cda70
extern "C" i16 g_unk009cda70;
// GLOBAL: LEGOBATMAN 0x009cd878
extern "C" i16 g_unk009cd878;
// GLOBAL: LEGOBATMAN 0x009cd8f8
extern "C" i16 g_unk009cd8f8;
// GLOBAL: LEGOBATMAN 0x00ad7300
extern f32 g_unk00ad7300;
// GLOBAL: LEGOBATMAN 0x009cae48
extern f32 g_unk009cae48;
// GLOBAL: LEGOBATMAN 0x009c96fc
extern f32 g_unk009c96fc;
// GLOBAL: LEGOBATMAN 0x00941084
extern f32 g_unk00941084;
// GLOBAL: LEGOBATMAN 0x00941088
extern f32 g_unk00941088;
// GLOBAL: LEGOBATMAN 0x0094108c
extern f32 g_unk0094108c;
// GLOBAL: LEGOBATMAN 0x009cd8bc
extern "C" i16 g_unk009cd8bc;

// FUNCTION: LEGOBATMAN 0x004b4c50
void FUN_004b4c50(MENU *menu) {
  if (g_unk00ad72c8 == 0 && g_unk009cae74 == 0) {
    const f32 first_alpha = HubMissionActive0 != 0 ? 1.0f : g_unk009437e8;
    FUN_0061f8f0(HubFreePlayModel[0],
                 g_unk00ab3960[0] != 0
                     ? *(IconDrawName **)((u8 *)g_unk00ab3960[0] + 0x1144)
                     : 0,
                 -g_unk00943814, STATSPOSY, 0.0f, g_unk00943810, 0x85,
                 first_alpha, first_alpha, 1, 0);
    const f32 second_alpha = HubMissionActive1 != 0 ? 1.0f : g_unk009437e8;
    FUN_0061f8f0(HubFreePlayModel[1],
                 g_unk00ab3960[1] != 0
                     ? *(IconDrawName **)((u8 *)g_unk00ab3960[1] + 0x1144)
                     : 0,
                 g_unk00943814, STATSPOSY, 0.0f, g_unk00943810, 0x84,
                 second_alpha, second_alpha, 1, 0);
    FUN_004efca0();
  }
}

// FUNCTION: LEGOBATMAN 0x004b4dd0
void MenuDrawMiniKit(MENU *menu) {
  f32 alpha;
  f32 pulse;
  f32 scale;
  i32 colour;
  i32 opacity;
  f32 prompt_scale;
  i32 text_id;
  if (MenuStopDraw != 0) {
    return;
  }
  alpha = HubMissionActive0 != 0 ? 1.0f : g_unk009437e8;
  FUN_0061f8f0(HubFreePlayModel[0],
               g_unk00ab3960[0] != 0
                   ? *(IconDrawName **)((char *)g_unk00ab3960[0] + 0x1144)
                   : 0,
               -g_unk00943814, STATSPOSY, 0.0f, g_unk00943810, 0x85, alpha,
               alpha, 1, 0);
  alpha = HubMissionActive1 != 0 ? 1.0f : g_unk009437e8;
  FUN_0061f8f0(HubFreePlayModel[1],
               g_unk00ab3960[1] != 0
                   ? *(IconDrawName **)((char *)g_unk00ab3960[1] + 0x1144)
                   : 0,
               g_unk00943814, STATSPOSY, 0.0f, g_unk00943810, 0x84, alpha,
               alpha, 1, 0);
  if (g_unk00acb6dc != 0) {
    prompt_scale = FUN_00499d70() != 0 ? 1.0f : 0.25f;
    if (Unk_00499e60(g_unk009c910c) == 0 &&
        g_unk00aca594[g_unk009c910c * 12 + 6] == 0) {
      g_unk_009cca7c = 1.0f;
      text_id = g_unk009cd8f8;
    } else {
      text_id = -1;
    }
  } else {
    prompt_scale = 0.0f;
    text_id = -1;
  }
  DrawPlayerIconPrompts(HubMissionActive0, text_id, prompt_scale, -1,
                        g_unk009cd878, -1, g_unk009cda70, HubMissionActive1,
                        text_id, prompt_scale, -1, g_unk009cd878, -1,
                        g_unk009cda70);
  if (g_unk00acb6dc != 0 && MenuStopDraw == 0 && FUN_00499d70() != 0) {
    CoinTotal_Draw(Hub_GetUnk009c96cc(), g_unk009cae48, 1.5f, 0, g_unk00ad7300,
                   0xff, 0xbf, 0);
  }
  // The original tests the whole of eax here.
  if (((i32 (*)())Hub_HasUnk009c9130)() != 0) {
    NuFmod(g_unk00a95ff8, 0.5f);
    pulse =
        NuSinApprox((u16)(NuFmod(g_unk00a95ff8, 0.5f) * 2.0 * 65536.0)) * 0.05f;
    colour = menu_flash != 0 ? 191 : 255;
    opacity = (i32)(g_unk00ad7300 * 128.0);
    if (g_unk009c96fc > 0.0f) {
      opacity =
          (i32)((1.0 - NuSinApprox((i32)(g_unk009c96fc * 32768.0))) * opacity);
    }
    if (HubMissionActive0 != 0) {
      scale = (f32)(0.5 - pulse);
      Text3DEx("[[lb]]", -g_unk00943814, g_unk00941084 + STATSPOSY, 1.0f, scale,
               scale, scale, 0, 0xff, 0xff, 0xff, opacity);
      scale = (f32)(pulse + 0.5);
      Text3DEx("[[rb]]", -g_unk00943814, g_unk00941088 + STATSPOSY, 1.0f, scale,
               scale, scale, 0, 0xff, 0xff, 0xff, opacity);
      SmartTextEx(TTab[g_unk009cd8bc], -g_unk00943814,
                  g_unk0094108c + STATSPOSY, 1.0f, 0.3f, 0.3f, 0.3f, 0, colour,
                  colour, colour, 0.15f, 1, 0, 0, opacity);
    }
    if (HubMissionActive1 != 0) {
      scale = (f32)(0.5 - pulse);
      Text3DEx("[[lb]]", g_unk00943814, g_unk00941084 + STATSPOSY, 1.0f, scale,
               scale, scale, 0, 0xff, 0xff, 0xff, opacity);
      scale = (f32)(pulse + 0.5);
      Text3DEx("[[rb]]", g_unk00943814, g_unk00941088 + STATSPOSY, 1.0f, scale,
               scale, scale, 0, 0xff, 0xff, 0xff, opacity);
      SmartTextEx(TTab[g_unk009cd8bc], g_unk00943814, g_unk0094108c + STATSPOSY,
                  1.0f, 0.3f, 0.3f, 0.3f, 0, colour, colour, colour, 0.15f, 1,
                  0, 0, opacity);
    }
  }
}

struct WORLDINFO_s;
struct nuvec_s;
void FUN_0060eff0(WORLDINFO_s *world);
void PlaySfx(char *name, struct nuvec_s *position);

// from saga-pc legogame/missions.cpp
// FUNCTION: LEGOBATMAN 0x004b5790
void FUN_004b5790(MENU *menu) {
  if (menu->menu_time >= 5.0f) {
    FUN_0060eff0((WORLDINFO_s *)g_unk00960894);
  } else if (menu->menu_time >= 1.5f && BonusWinFlag == 0) {
    PlaySfx("Victory", 0);
    BonusWinFlag = 1;
  }
}

// from saga-pc legogame/menu.cpp
// FUNCTION: LEGOBATMAN 0x004b5800
void MenuDrawBonusWin(MENU *unused0) {
  if (MenuStopDraw == 0) {
    i32 green;
    i32 red;
    char text[256];
    Text_MakeScore(1000000, text);
    red = 255;
    green = 191;
    if (menu_flash != 0) {
      red = 191;
      green = 143;
    }
    Text3D(text, 0.0f, STATSPOSY, 1.0f, 1.0f, 1.0f, 1.0f, 0, red, green, 0);
  }
}

extern "C" void SmartText(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy,
                          f32 sz, i32 align, i32 red, i32 green, i32 blue,
                          f32 max_width, i32 center);

extern i16 dat_00880fc4;

extern char **TTab;

// from saga-pc legogame/missions.cpp
// FUNCTION: LEGOBATMAN 0x004b58c0
void FUN_004b58c0(MENU *menu) {
  if (menu->menu_time >= 5.0f) {
    FUN_0060eff0((WORLDINFO_s *)g_unk00960894);
  } else if (menu->menu_time >= 1.5f && BonusWinFlag == 0) {
    PlaySfx("Victory", 0);
    BonusWinFlag = 1;
  }
}

// from saga-pc legogame/menu.cpp
// FUNCTION: LEGOBATMAN 0x004b5930
void MenuDrawBonusComplete(MENU *menu) {
  i32 red;
  i32 green;
  if (MenuStopDraw != 0) {
    return;
  }
  red = 255;
  green = 191;
  if (menu_flash != 0) {
    red = 191;
    green = 143;
  }
  SmartText(TTab[dat_00880fc4], 0.0f, STATSPOSY, 1.0f, 1.0f, 1.0f, 1.0f, 0, red,
            green, 0, 1.7f, 1);
}

// FUNCTION: LEGOBATMAN 0x004b5e70
void Unk_004b5e70(void) {}
