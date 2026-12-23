// gameapi/menu_unk.cpp: menu system setup (saga legoapi/menus/screens/
// gamemenuall.cpp); after AIBugPit.cpp, before apisave.c. File name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gameapi_types.h"
#include <stdio.h>
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006bec30
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006becd0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x006becf0
static void NuPrim2DAddCLR(u32 c);
// FUNCTION: LEGOBATMAN 0x006bed60
static void NuPrimPushCoordSystemInline(i32 cs);
// FUNCTION: LEGOBATMAN 0x006bed70
static void NuPrimPopCoordSystemInline(void);

typedef struct MENUFNINFO_s {
  u32 data[5];
  i16 memory_x;
  i16 memory_y;
  u32 data2;
} MENUFNINFO;

typedef struct numtl_s {
  u8 pad0[0x40];
  u32 filter_mode : 4; // 0x40
  u32 alpha_mode : 2;
  u32 attrib6 : 2;
  u32 attrib8 : 2;
  u32 attrib10 : 2;
  u32 attrib12 : 2;
  u32 z_mode : 2;
  u32 attrib16 : 2;
  u32 attrib18 : 1;
  u32 attrib19 : 13;
} NUMTL;

// GLOBAL: LEGOBATMAN 0x0099e4e0
extern MENUFNINFO MenuInfo[0x64]; // first 0x1f reserved
// GLOBAL: LEGOBATMAN 0x0099e38c
extern i32 MenusUsed;
// GLOBAL: LEGOBATMAN 0x0099e388
extern i32 MenuLanguages;
// GLOBAL: LEGOBATMAN 0x00ad7352
static u8 g_unk00ad7352 = 0;
extern u8 g_unk00ad7350;
extern u8 g_unk00ad7351;
extern u8 g_unk00ad7353;
extern u8 g_unk00ad7354;
extern u8 g_unk00ad7355;
extern u8 g_unk00ad7356;
// GLOBAL: LEGOBATMAN 0x00ad69cc
static i32 g_unk00ad69cc = 0;
// GLOBAL: LEGOBATMAN 0x00ad6988
extern char MenuHeader[];
// GLOBAL: LEGOBATMAN 0x0099e3d4
static u8 MENUHEADERR = 0x7f;
// GLOBAL: LEGOBATMAN 0x0099e3d5
static u8 MENUHEADERG = 0xff;
// GLOBAL: LEGOBATMAN 0x00ad6978
static i32 header_r = 0;
// GLOBAL: LEGOBATMAN 0x00ad6984
static i32 header_g = 0;
// GLOBAL: LEGOBATMAN 0x0099e3a8
extern void (*drawslotinfofn)(f32, f32, i32, i32);
// GLOBAL: LEGOBATMAN 0x00ad7308
extern i32 MenuFadeEnabled;
// GLOBAL: LEGOBATMAN 0x00ad731c
extern i32 MenuDrawDropShadows;
// GLOBAL: LEGOBATMAN 0x00ad7330
extern NUMTL *MenuFadeMtl;

NUMTL *NuMtlCreate(i32 count);
void NuMtlUpdate(NUMTL *mtl);
void FUN_0051fd10(i32 unk);

extern i32 g_shadowMethod;
extern i32 g_menuShadowsLocked;

// GLOBAL: LEGOBATMAN 0x009d0f08
extern i32 g_menuMultisampleMode;
// GLOBAL: LEGOBATMAN 0x009d0f0c
extern u8 g_menuMultisampleAvailable;
// GLOBAL: LEGOBATMAN 0x009d0f10
extern i32 g_menuMultisampleLevels[5];

struct MenuFlagsView {
  char pad0[0x471];
  char a;
  char b;
  int Check();
};

// FUNCTION: LEGOBATMAN 0x006bedb0
int MenuFlagsView::Check() { return b && a; }

struct MenuFlagsView2 {
  char pad0[0x477];
  char a;
  char b;
  int Check();
};

// FUNCTION: LEGOBATMAN 0x006bedd0
int MenuFlagsView2::Check() { return b && a; }

extern i32 g_unk0094c070, g_unk0094c074, g_unk0094c0a8;
extern u8 g_unk0094c0a4, g_unk0094c097, g_unk0094c096, g_unk0094c09a,
    g_unk0094c099, g_unk0094c0b2, g_unk0094c0b1, g_unk0094c0bc, g_unk0094c0b6,
    g_unk0094c0b5, g_unk0094c0b8, g_unk0094c0b7;

struct Unk6befa0 {
  i32 f0, f4, f8, fc, f10, f14, f18, f1c, f20, f24;
  void Fill();
  void Apply();
  bool Differs();
};

struct Unk005329c0View {
  i32 FUN_005329c0();
};
extern char g_unk0094bc40[];

struct Unk_006bedf0_s {
  u8 unk_00[0x47d];
  u8 value; // 0x47d
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x006bedf0
u8 Unk_006bedf0_s::Get() { return value; }

struct Unk_006bee00_s {
  u8 unk_00[0x478];
  u8 value; // 0x478
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x006bee00
void Unk_006bee00_s::Set(u8 v) { value = v; }

struct Unk_006bee10_s {
  u8 unk_00[0x480];
  i32 value; // 0x480
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x006bee10
void Unk_006bee10_s::Set(i32 v) { value = v; }

struct Unk_006bee30_s {
  u8 unk_00[0x638];
  i32 value; // 0x638
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006bee30
i32 Unk_006bee30_s::Get() { return value; }

// TCS layout; only the fields the function below reads are kept.
struct PC_DEVICE_BACKEND {
  u8 unk_00[0x63c];
  u8 multisample_enabled;     // 0x63c
  u8 pad63d[3];               // 0x63d
  i32 multisample_quality[5]; // 0x640
  bool SupportsMultisample(i32 type) {
    return multisample_enabled && multisample_quality[type] != -1;
  }
  u8 SupportsAnyMultisample();
};

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOBATMAN 0x006bee40
u8 PC_DEVICE_BACKEND::SupportsAnyMultisample() {
  for (i32 index = 0; index != 5; index++) {
    if (index != 0 && SupportsMultisample(index)) {
      return 1;
    }
  }
  return 0;
}

struct Unk_006bee70_s {
  u8 unk_00[0x668];
  i32 value; // 0x668
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006bee70
i32 Unk_006bee70_s::Get() { return value; }

struct Unk_006bee80_s {
  u8 unk_00[0x66c];
  u8 value; // 0x66c
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x006bee80
u8 Unk_006bee80_s::Get() { return value; }

struct Unk_006bee90_s {
  u8 unk_00[0x670];
  i32 value; // 0x670
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006bee90
i32 Unk_006bee90_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x006beea0
bool Unk6befa0::Differs() {
  i32 both97;
  i32 both9a;
  if (f0 != g_unk0094c070)
    return true;
  if ((f4 == 1) != g_unk0094c0a4)
    return true;
  if (f8 != g_unk0094c0a8)
    return true;
  if ((fc == 1) != (u8)(both97 = g_unk0094c097 && g_unk0094c096))
    return true;
  if ((f10 == 1) != (u8)(both9a = g_unk0094c09a && g_unk0094c099))
    return true;
  if ((f14 == 1) != (u8)((MenuFlagsView *)g_unk0094bc40)->Check())
    return true;
  if ((f18 == 1) != g_unk0094c0bc)
    return true;
  if (f1c != g_unk0094c074)
    return true;
  if ((f20 == 1) != (u8)((Unk005329c0View *)g_unk0094bc40)->FUN_005329c0())
    return true;
  if ((f24 == 1) != (u8)((MenuFlagsView2 *)g_unk0094bc40)->Check())
    return true;
  return false;
}

// FUNCTION: LEGOBATMAN 0x006befa0
void Unk6befa0::Fill() {
  f0 = g_unk0094c070;
  f4 = g_unk0094c0a4 != 0;
  f8 = g_unk0094c0a8;
  i32 v = g_unk0094c097 && g_unk0094c096;
  fc = (u8)v != 0;
  v = g_unk0094c09a && g_unk0094c099;
  f10 = (u8)v != 0;
  v = g_unk0094c0b2 && g_unk0094c0b1;
  f14 = (u8)v != 0;
  f18 = g_unk0094c0bc != 0;
  f1c = g_unk0094c074;
  v = g_unk0094c0b6 && g_unk0094c0b5;
  f20 = (u8)v;
  v = g_unk0094c0b8 && g_unk0094c0b7;
  f24 = (u8)v;
}

struct Unk6bf090Settings {
  void SetV(i32 v);
  void FUN_00524330();
};
extern i32 g_unk009d0efc, g_unk00adf658;

// FUNCTION: LEGOBATMAN 0x006bf090
void Unk6befa0::Apply() {
  Unk6befa0 *s = this;
  ((Unk6bf090Settings *)g_unk0094bc40)->SetV(s->f0);
  ((Unk6bf090Settings *)g_unk0094bc40)->FUN_00524330();
  i32 t = g_unk0094c070;
  if (t == 3)
    t = g_unk009d0efc;
  g_unk00adf658 = t;
  g_unk0094c0a4 = s->f4 == 1;
  g_unk0094c0a8 = s->f8;
  g_unk0094c097 = s->fc == 1;
  g_unk0094c09a = s->f10 == 1;
  g_unk0094c0b2 = s->f14 == 1;
  g_unk0094c0bc = s->f18 == 1;
  g_unk0094c074 = s->f1c;
  g_unk0094c0b6 = s->f20 == 1;
  g_unk0094c0b8 = s->f24 == 1;
  ((Unk6bf090Settings *)g_unk0094bc40)->FUN_00524330();
}

// GLOBAL: LEGOBATMAN 0x00ad7294
extern Unk6befa0 g_unk00ad7294;

// FUNCTION: LEGOBATMAN 0x006bf140
void Unk_006bf140(void) { g_unk00ad7294.Fill(); }

// FUNCTION: LEGOBATMAN 0x006bf150
void Unk_006bf150(void) {}

// FUNCTION: LEGOBATMAN 0x006bf160
i32 MenuCanChangeMultisample(void) {
  i32 i;
  for (i = 0; i != 5; i++) {
    if (i != 0 && g_menuMultisampleAvailable != 0 &&
        g_menuMultisampleLevels[i] != -1) {
      if (g_menuMultisampleMode == 6) {
        break;
      }
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006bf1a0
i32 MenuCanChangeShadows(void) {
  return g_menuShadowsLocked == 0 || g_shadowMethod == 1;
}

// FUNCTION: LEGOBATMAN 0x006bf1c0
void Unk_006bf1c0(void) { g_unk00ad7294.Fill(); }

// FUNCTION: LEGOBATMAN 0x006bf1d0
void Unk_006bf1d0(void) {}

// FUNCTION: LEGOBATMAN 0x006bf210
void Unk_006bf210(void) {}

// FUNCTION: LEGOBATMAN 0x006bf220
void Unk_006bf220(i16 *menu) { menu[5] = 0; }

// FUNCTION: LEGOBATMAN 0x006bf230
void Unk_006bf230(void) {}

// FUNCTION: LEGOBATMAN 0x006bf240
void Unk_006bf240(i16 *menu) { menu[5] = 0; }

// FUNCTION: LEGOBATMAN 0x006bf250
void Unk_006bf250(void) {}

// FUNCTION: LEGOBATMAN 0x006bf260
void Unk_006bf260(void) {}

// FUNCTION: LEGOBATMAN 0x006bf270
void Unk_006bf270(void) {}

// FUNCTION: LEGOBATMAN 0x006bf280
void Unk_006bf280(void) {}

// FUNCTION: LEGOBATMAN 0x006bf290
void Unk_006bf290(void) {}

// FUNCTION: LEGOBATMAN 0x006bf2a0
void MenuInitialiseEx(MENUFNINFO *menu_info, i32 menu_id_count,
                      i32 language_count,
                      void (*draw_save_slots_info_fn)(f32, f32, i32, i32),
                      i32 is_fade_enabled, i32 is_shadow_enabled) {
  char menus_used_str[64];

  if (menu_id_count + 0x1f > 0x64)
    menu_id_count = 0x45;
  for (i32 i = 0; i < menu_id_count; i++)
    MenuInfo[0x1f + i] = menu_info[i];

  MenusUsed = menu_id_count + 0x1f;
  sprintf(menus_used_str, "Menus used: %d", MenusUsed);

  MenuLanguages = language_count;
  g_unk00ad69cc = g_unk00ad7352;
  MenuHeader[0] = '\0';
  header_r = MENUHEADERR;
  header_g = MENUHEADERG;

  if (draw_save_slots_info_fn != 0)
    drawslotinfofn = draw_save_slots_info_fn;

  MenuFadeEnabled = is_fade_enabled;
  MenuDrawDropShadows = is_shadow_enabled;

  MenuFadeMtl = NuMtlCreate(1);
  MenuFadeMtl->z_mode = 3;
  MenuFadeMtl->alpha_mode = 1;
  MenuFadeMtl->attrib16 = 2;
  MenuFadeMtl->attrib8 = 1;
  MenuFadeMtl->attrib10 = 1;
  MenuFadeMtl->attrib18 = 1;
  MenuFadeMtl->filter_mode = 1;
  NuMtlUpdate(MenuFadeMtl);
  FUN_0051fd10(-1);
}

// GLOBAL: LEGOBATMAN 0x00ad69d0
extern GAMEMENU_s GameMenu[10];
// GLOBAL: LEGOBATMAN 0x0099e380
extern i32 MenuSFX;
// GLOBAL: LEGOBATMAN 0x0099e384
extern i32 GameMenuLevel;

// from saga-pc gameapi/gamemenuall.cpp
struct menu_s;

// GLOBAL: LEGOBATMAN 0x0099e3ac
extern void (*drawslotsfn)(struct menu_s *, f32);

// FUNCTION: LEGOBATMAN 0x006bf410
void MenuInitialise(MENUFNINFO *menu_info, i32 menu_id_count,
                    i32 language_count,
                    void (*draw_save_slots_fn)(struct menu_s *, f32),
                    i32 is_fade_enabled, i32 is_shadow_enabled) {
  MenuInitialiseEx(menu_info, menu_id_count, language_count, NULL,
                   is_fade_enabled, is_shadow_enabled);
  if (draw_save_slots_fn != NULL) {
    drawslotsfn = draw_save_slots_fn;
  }
}

u8 MENUNORMALR = 255;

u8 MENUNORMALG = 127;

u8 MENUNORMALB = 0;

u8 MENUENTRYR = 0;

u8 MENUENTRYG = 127;

u8 MENUENTRYB = 255;

static u8 MENUHEADERB = 0xff;

u8 MENUWARNR = 255;

u8 MENUWARNG = 0;

u8 MENUWARNB = 0;

u8 MENUFLASH0R = 0;

u8 MENUFLASH0G = 255;

u8 MENUFLASH0B = 255;

u8 MENUFLASH1R = 127;

u8 MENUFLASH1G = 0;

u8 MENUFLASH1B = 255;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006bf450
void MenuSetColours(u8 normal_r, u8 normal_g, u8 normal_b, u8 entry_r,
                    u8 entry_g, u8 entry_b, u8 header_r, u8 header_g,
                    u8 header_b, u8 warn_r, u8 warn_g, u8 warn_b, u8 flash0_r,
                    u8 flash0_g, u8 flash0_b, u8 flash1_r, u8 flash1_g,
                    u8 flash1_b) {
  MENUNORMALR = normal_r;
  MENUNORMALG = normal_g;
  g_unk00ad7350 = normal_b;
  MENUENTRYR = entry_r;
  MENUENTRYG = entry_g;
  MENUENTRYB = entry_b;
  g_unk00ad7352 = header_r;
  MENUHEADERR = header_g;
  MENUHEADERG = header_b;
  MENUHEADERB = warn_r;
  g_unk00ad7353 = warn_g;
  g_unk00ad7354 = warn_b;
  MENUFLASH0R = flash0_r;
  MENUFLASH0G = flash0_g;
  MENUFLASH0B = flash0_b;
  MENUFLASH1R = flash1_r;
  MENUFLASH1G = flash1_g;
  MENUFLASH1B = flash1_b;
}

// GLOBAL: LEGOBATMAN 0x00ad7310
extern f32 menu_pulsate_speed;

// FUNCTION: LEGOBATMAN 0x006bf500
void MenuSetPulsateSpeed(f32 speed) { menu_pulsate_speed = speed; }

struct menu_s;

// GLOBAL: LEGOBATMAN 0x00ad7318
extern void (*predrawfn)(menu_s *menu);
// GLOBAL: LEGOBATMAN 0x0099e3b0
extern void (*headerdrawfn)(void);

// FUNCTION: LEGOBATMAN 0x006bf530
void MenuSetPreDrawFn(void (*fn)(menu_s *menu)) { predrawfn = fn; }

// FUNCTION: LEGOBATMAN 0x006bf540
void MenuSetHeaderDrawFn(void (*fn)(void)) { headerdrawfn = fn; }

// from saga legoapi/menus/screens/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006bf550
void MenuReset(void) {
  memset(GameMenu, 0, sizeof(GameMenu));
  GameMenu[0].menu = -1;
  MenuSFX = -1;
  GameMenuLevel = 0;
  FUN_0051fd10(-1);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_menu_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_006becf0(f32 *v, i32 i) { NuPrim2DAddCLR((u32)i); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_006bed60(f32 *v, i32 i) {
  NuPrimPushCoordSystemInline(i);
  NuPrimPopCoordSystemInline();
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

extern "C" i32 saveload_slotused[];

extern i32 memcard_slot;

extern i32 SAVESLOTS;

extern i32 Menu_InHeaderSave;

extern int g_Unk0099e390;
extern int g_Unk0099e394;
extern int g_Unk0099e398;
extern int g_Unk0099e39c;

// FUNCTION: LEGOBATMAN 0x006bf590
void MenuRegisterSoundFX(int a, int b, int c, int d) {
  g_Unk0099e390 = a;
  g_Unk0099e394 = b;
  g_Unk0099e398 = c;
  g_Unk0099e39c = d;
}

// FUNCTION: LEGOBATMAN 0x006bf5c0
// does not compile yet: C2039: 'memory_x' : is not a member of 'MENUFNINFO_s'

// from saga-pc gameapi/gamemenuall.cpp
void MenuRememberCursor(MENU *menu) {
  if (menu->menu == -1) {
    return;
  }
  if (MenuInfo[menu->menu].memory_x != -1) {
    MenuInfo[menu->menu].memory_x = menu->selected_column;
  }
  if (MenuInfo[menu->menu].memory_y != -1) {
    MenuInfo[menu->menu].memory_y = menu->selected_row;
  }
}

extern i32 g_menuback_sfx;
// GLOBAL: LEGOBATMAN 0x00ad7304
extern i32 MenuA;
// GLOBAL: LEGOBATMAN 0x00ad72e8
extern i32 MenuValidated;
// GLOBAL: LEGOBATMAN 0x00ad72c8
extern i32 MenuStopDraw;
// GLOBAL: LEGOBATMAN 0x00ad7300
extern f32 MenuAlpha;
// GLOBAL: LEGOBATMAN 0x00ad7338
extern i32 CurrentMenuId;
typedef void (*MENUEXITFN)(MENU *);

// FUNCTION: LEGOBATMAN 0x006bf620
MENU *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused) {
  MENU *menu = 0;
  i32 index;
  i32 selected = -1;
  i32 previous_index;
  FUN_0051fd10(1);
  CurrentMenuId = menu_id;
  for (index = 0; index < MenusUsed; index++) {
    if ((i32)MenuInfo[index].data[0] == menu_id) {
      selected = index;
      break;
    }
  }
  ((MENU *)&GameMenu[GameMenuLevel])->state_bc = 0;
  previous_index = ((MENU *)&GameMenu[GameMenuLevel])->menu;
  MenuRememberCursor((MENU *)&GameMenu[GameMenuLevel]);
  if (selected != -1) {
    GameMenuLevel++;
    if (GameMenuLevel >= 10) {
      GameMenuLevel--;
    }
    menu = (MENU *)&GameMenu[GameMenuLevel];
    menu->menu_time = 0.0f;
    menu->time_04 = 0.0f;
    menu->first_column = 0;
    menu->first_row = 0;
    menu->last_column = 0;
    menu->last_row = 0;
    menu->state = 0;
    menu->draw_item = 0;
    menu->state_b8 = 1;
    menu->state_b4 = 1;
    menu->state_b0 = 0;
    menu->state_c0 = 0;
    menu->enter_state = 0;
    menu->previous_menu = (i8)previous_index;
    menu->menu = (i16)selected;
    MenuStopDraw = 1;
    if ((i32)MenuInfo[menu->menu].data[0] != -1 &&
        ((MENUEXITFN)MenuInfo[menu->menu].data[2]) != 0) {
      ((MENUEXITFN)MenuInfo[menu->menu].data[2])(menu);
    }
    menu->last_row = (i16)((i16)menu->draw_item - 1);
    MenuStopDraw = 0;
    if (menu_y >= menu->first_row && menu_y <= menu->last_row) {
      menu->selected_row = (i16)menu_y;
    } else {
      menu->selected_row = 0;
    }
    menu->selected_column = 0;
    if (((MENUEXITFN)MenuInfo[menu->menu].data[1]) != 0) {
      ((MENUEXITFN)MenuInfo[menu->menu].data[1])(menu);
    }
    if (MenuInfo[menu->menu].memory_x != -1) {
      menu->selected_column = MenuInfo[menu->menu].memory_x;
    }
    if (menu->selected_column < menu->first_column) {
      menu->selected_column = menu->first_column;
    } else if (menu->selected_column > menu->last_column) {
      menu->selected_column = menu->last_column;
    }
    if (menu_y >= menu->first_row && menu_y <= menu->last_row) {
      menu->selected_row = (i16)menu_y;
    } else {
      if (MenuInfo[menu->menu].memory_y != -1) {
        menu->selected_row = MenuInfo[menu->menu].memory_y;
      }
      if (menu->selected_row < menu->first_row) {
        menu->selected_row = menu->first_row;
      } else if (menu->selected_row > menu->last_row) {
        menu->selected_row = menu->last_row;
      }
    }
    menu->menu_time = 0.0f;
    menu->time_04 = 0.0f;
    menu->flags_17 = -1;
    menu->transition_duration = 0.0f;
    menu->transition_time = 0.0f;
  } else {
    ((MENU *)&GameMenu[GameMenuLevel])->menu = -1;
  }
  MenuAlpha = 0.0f;
  MenuA = 0;
  MenuValidated = 0;
  return menu;
}
// FUNCTION: LEGOBATMAN 0x006bf8a0
void BackupMenu(void) {
  i32 level = GameMenuLevel;
  if (level != 0) {
    MENU *menu = (MENU *)&GameMenu[level];
    MENU *view = menu;
    MENU *parent;
    if (((MENUEXITFN)MenuInfo[menu->menu].data[4]) != NULL) {
      ((MENUEXITFN)MenuInfo[menu->menu].data[4])(menu);
      level = GameMenuLevel;
    }
    MenuRememberCursor(menu);
    view->menu = -1;
    view->state_b4 = 0;
    view->state_b8 = 1;
    view->state_bc = 0;
    --level;
    parent = (MENU *)&GameMenu[level];
    parent->state_b8 = 1;
    parent->menu_time = 0.0f;
    parent->state_b4 = 1;
    GameMenuLevel = level;
    parent->state_b0 = 0;
    parent->state_c0 = 0;
    if (parent->menu != -1 &&
        ((MENUEXITFN)MenuInfo[parent->menu].data[1]) != NULL) {
      ((MENUEXITFN)MenuInfo[parent->menu].data[1])(parent);
      level = GameMenuLevel;
    }
    if (MenuSFX == -1) {
      MenuSFX = g_menuback_sfx;
    }
    MenuAlpha = 0.0f;
    MenuA = 0;
    MenuValidated = 0;
    if (level == 0) {
      FUN_0051fd10(-1);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006bf9b0
void BackupMenuNoFn(void) {
  i32 level = GameMenuLevel;
  if (level != 0) {
    MENU *menu = (MENU *)&GameMenu[level];
    MENU *view = menu;
    MENU *parent;
    if (((MENUEXITFN)MenuInfo[menu->menu].data[4]) != NULL) {
      ((MENUEXITFN)MenuInfo[menu->menu].data[4])(menu);
      level = GameMenuLevel;
    }
    MenuRememberCursor(menu);
    view->state_b4 = 0;
    view->state_b8 = 1;
    view->state_bc = 0;
    --level;
    parent = (MENU *)&GameMenu[level];
    view->menu = -1;
    parent->menu_time = 0.0f;
    GameMenuLevel = level;
    parent->state_b8 = 1;
    parent->state_b4 = 1;
    parent->state_b0 = 0;
    parent->state_c0 = 0;
    if (MenuSFX == -1) {
      MenuSFX = g_menuback_sfx;
    }
    if (level == 0) {
      FUN_0051fd10(-1);
    }
    MenuA = 0;
    MenuAlpha = 0.0f;
    MenuValidated = 0;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006bfa90
void MenuRepeat(i32 *held, i32 *repeat, f32 *repeat_time, u8 *repeat_count,
                f32 interval, f32 elapsed) {
  if (*held != 0) {
    if (*repeat_time > 0.0f) {
      *repeat_time -= elapsed;
      if (*repeat_time <= 0.0f) {
        *repeat = 1;
        *repeat_time = interval;
        ++*repeat_count;
      }
    }
  } else {
    *repeat_time = 0.5f;
    *repeat_count = 0;
  }
}

// GLOBAL: LEGOBATMAN 0x00ad72d8
extern i32 MenuResult;
// GLOBAL: LEGOBATMAN 0x00ad730c
extern i32 menu_pulsate_angle;
// GLOBAL: LEGOBATMAN 0x00ad7314
extern f32 menu_pulsate;
// GLOBAL: LEGOBATMAN 0x00ad734c
extern f32 sfx_wait;
// GLOBAL: LEGOBATMAN 0x0099e3a4
extern f32 g_menuPromptAlphaMin;
// GLOBAL: LEGOBATMAN 0x00ad733c
extern i32 MenuSuppressUpHeld;
// GLOBAL: LEGOBATMAN 0x00ad7340
extern i32 MenuSuppressDownHeld;
// GLOBAL: LEGOBATMAN 0x00ad7344
extern i32 MenuSuppressLeftHeld;
// GLOBAL: LEGOBATMAN 0x00ad7348
extern i32 MenuSuppressRightHeld;
// GLOBAL: LEGOBATMAN 0x0099e390
extern i32 MENUSFX_MENUMOVE;

typedef void (*MENUUPDATEFN)(MENU *menu);

struct nuvec_s;
void PlaySfxById(i32 sfx_id, nuvec_s *position);

// FUNCTION: LEGOBATMAN 0x006bfaf0
i32 FUN_006bfaf0(u32 primary_held, u32 primary_pressed, u32 alternate_held,
                 u32 alternate_pressed, f32 elapsed, u32 confirm_mask,
                 u32 cancel_mask, u32 start_mask, u32 select_mask) {
  i32 previous_item = 0;
  MENU *menu;
  u32 held;
  u32 pressed;
  i32 up_pressed;
  i32 down_pressed;
  i32 left_pressed;
  i32 right_pressed;
  i32 up_held;
  i32 down_held;
  i32 left_held;
  i32 right_held;
  i32 confirm_pressed;
  i32 cancel_pressed;
  u32 start_pressed;
  u32 select_pressed;
  u32 action_04_pressed;
  u32 action_08_pressed;
  i32 output_up_pressed;
  i32 output_down_pressed;
  i32 column_count;
  i32 row_count;
  i32 row_clamped;
  i16 first_column;
  i16 last_column;
  i16 first_row;
  i16 last_row;

  MenuResult = 0;
  if (MenuValidated == 0) {
    return 0;
  }

  menu = (MENU *)&GameMenu[GameMenuLevel];
  if (MenuFadeEnabled != 0) {
    if (MenuAlpha < 1.0f) {
      MenuAlpha += elapsed + elapsed;
      if (MenuAlpha > 1.0f) {
        MenuAlpha = 1.0f;
      }
    }
  } else {
    MenuAlpha = 1.0f;
  }

  MenuA = (i32)(NuSinApprox((i32)(MenuAlpha * 16384.0)) * 128.0);

  if (menu_pulsate_speed > 0.0f) {
    menu_pulsate_angle += (i32)(elapsed * 65536.0 * menu_pulsate_speed);
    menu_pulsate = (NuSinApprox(menu_pulsate_angle) + 1.0) * 0.5;
  } else {
    menu_pulsate = 0.0f;
  }
  MenuSFX = -1;
  if (sfx_wait > 0.0f) {
    sfx_wait -= elapsed;
  }
  if (menu->menu == -1) {
    return 0;
  }

  held = primary_held;
  pressed = primary_pressed;
  if ((held & 0xf000) == 0) {
    held |= alternate_held;
  }
  if ((pressed & 0xf000) == 0) {
    pressed |= alternate_pressed;
  }

  if (MenuAlpha < g_menuPromptAlphaMin) {
    held = 0;
    pressed = 0;
  }

  up_pressed = pressed & 0x1000;
  down_pressed = pressed & 0x4000;
  left_pressed = pressed & 0x8000;
  right_pressed = pressed & 0x2000;
  up_held = held & 0x1000;
  if (MenuSuppressUpHeld != 0) {
    if (up_held != 0) {
      up_held = 0;
    } else {
      MenuSuppressUpHeld = 0;
    }
  }
  down_held = held & 0x4000;
  if (MenuSuppressDownHeld != 0) {
    if (down_held != 0) {
      down_held = 0;
    } else {
      MenuSuppressDownHeld = 0;
    }
  }
  left_held = held & 0x8000;
  if (MenuSuppressLeftHeld != 0) {
    if (left_held != 0) {
      left_held = 0;
    } else {
      MenuSuppressLeftHeld = 0;
    }
  }
  right_held = held & 0x2000;
  if (MenuSuppressRightHeld != 0) {
    if (right_held != 0) {
      right_held = 0;
    } else {
      MenuSuppressRightHeld = 0;
    }
  }

  action_04_pressed = pressed & 4;
  action_08_pressed = pressed & 8;
  confirm_pressed = pressed & confirm_mask;
  cancel_pressed = pressed & cancel_mask;
  start_pressed = pressed & start_mask;
  select_pressed = pressed & select_mask;
  if (menu->time_04 == 0.0f) {
    confirm_pressed = cancel_pressed = 0;
  }

  if (up_pressed != 0 && down_pressed != 0) {
    up_pressed = down_pressed = 0;
  }
  if (left_pressed != 0 && right_pressed != 0) {
    left_pressed = right_pressed = 0;
  }
  if (up_held != 0 && down_held != 0) {
    up_held = down_held = 0;
  }
  if (left_held != 0 && right_held != 0) {
    left_held = right_held = 0;
  }
  if (action_04_pressed != 0 && action_08_pressed != 0) {
    action_04_pressed = action_08_pressed = 0;
  }

  output_up_pressed = up_pressed;
  output_down_pressed = down_pressed;
  if (menu->input_disabled != 0) {
    up_pressed = 0;
    down_pressed = 0;
    start_pressed = 0;
    confirm_pressed = 0;
    cancel_pressed = 0;
  }

  MenuRepeat(&up_held, &up_pressed, &menu->repeat_up_time,
             &menu->repeat_up_count, 0.1f, elapsed);
  MenuRepeat(&down_held, &down_pressed, &menu->repeat_down_time,
             &menu->repeat_down_count, 0.1f, elapsed);
  MenuRepeat(&left_held, &left_pressed, &menu->repeat_left_time,
             &menu->repeat_left_count, 0.1f, elapsed);
  MenuRepeat(&right_held, &right_pressed, &menu->repeat_right_time,
             &menu->repeat_right_count, 0.1f, elapsed);

  first_column = menu->first_column;
  last_column = menu->last_column;
  column_count = last_column - first_column + 1;
  first_row = menu->first_row;
  last_row = menu->last_row;
  row_count = last_row - first_row + 1;
  if (menu->transition_time < menu->transition_duration) {
    confirm_pressed = cancel_pressed = 0;
    menu->transition_time += elapsed;
    if (menu->transition_time >= menu->transition_duration) {
      menu->transition_time = menu->transition_duration;
      if (menu->flags_17 != -1) {
        NewMenuBatte(menu->flags_17, -1, -1);
      }
    }
  } else {
    row_clamped = 0;
    previous_item = menu->selected_row;
    if (menu->selected_row < first_row) {
      menu->selected_row = first_row;
      row_clamped = 1;
    } else if (menu->selected_row > last_row) {
      menu->selected_row = last_row;
      row_clamped = 1;
    } else if (*(u8 *)&MenuInfo[menu->menu].data2 != 0) {
      if (down_pressed != 0) {
        if (++menu->selected_row > last_row) {
          menu->selected_row = first_row;
        }
      } else if (up_pressed != 0) {
        if (--menu->selected_row < first_row) {
          menu->selected_row = last_row;
        }
      }
    } else if (down_pressed != 0 && menu->selected_row < last_row) {
      ++menu->selected_row;
    } else if (up_pressed != 0 && menu->selected_row > first_row) {
      --menu->selected_row;
    }
    if (menu->selected_row != previous_item) {
      menu->time_04 = 0.0f;
      if (row_clamped == 0) {
        MenuSFX = MENUSFX_MENUMOVE;
      }
    }
    if (menu->state == 1 || (menu->state == 2 && menu->selected_row == 0) ||
        (menu->state == 3 && menu->selected_row != last_row)) {
      previous_item = menu->selected_column;
      if (menu->selected_column < menu->first_column) {
        menu->selected_column = menu->first_column;
      } else if (menu->selected_column > menu->last_column) {
        menu->selected_column = menu->last_column;
      }
      if (right_pressed != 0 && menu->selected_column < menu->last_column) {
        ++menu->selected_column;
      } else if (left_pressed != 0 &&
                 menu->selected_column > menu->first_column) {
        --menu->selected_column;
      }
      if (menu->selected_column != previous_item) {
        MenuSFX = MENUSFX_MENUMOVE;
        menu->time_04 = 0.0f;
      }
    }
  }
  menu->selected_item = menu->selected_row;
  menu->selected_item_column = menu->selected_column;
  menu->previous_item = previous_item;
  menu->buttons_held = held;
  menu->buttons_pressed = pressed;
  menu->column_count = column_count;
  menu->row_count = row_count;
  menu->up_pressed = output_up_pressed;
  menu->down_pressed = output_down_pressed;
  menu->left_pressed = left_pressed;
  menu->right_pressed = right_pressed;
  menu->confirm_pressed = confirm_pressed;
  menu->cancel_pressed = cancel_pressed;
  menu->up_held = up_held;
  menu->down_held = down_held;
  menu->left_held = left_held;
  menu->right_held = right_held;
  menu->start_pressed = start_pressed;
  menu->select_pressed = select_pressed;
  menu->action_04_pressed = action_04_pressed;
  menu->action_08_pressed = action_08_pressed;
  menu->menu_time += elapsed;
  menu->time_04 += elapsed;

  if ((MENUUPDATEFN)MenuInfo[menu->menu].data[3] != 0) {
    ((MENUUPDATEFN)MenuInfo[menu->menu].data[3])(menu);
  }
  if (MenuSFX != -1 && menu->input_disabled == 0) {
    PlaySfxById(MenuSFX, 0);
    MenuSFX = -1;
  }
  return MenuResult;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c01d0
extern "C" i32 GameMenuIsOpen(void) {
  return GameMenu[GameMenuLevel].menu != -1;
}

extern i32 memcard_loadcorrupt;

extern i32 memcard_loadfailed;

extern i32 memcard_loadstarted;

extern i32 memcard_loadneeded;

extern i32 MenuLoadStarted;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c01f0
extern "C" void MenuRequestLoad(void) {
  MenuLoadStarted = 1;
  memcard_loadneeded = 1;
  memcard_loadstarted = 0;
  memcard_loadfailed = 0;
  memcard_loadcorrupt = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c0220
extern "C" void MenuRequestSave(void) {
  memcard_saveneeded = 1;
  memcard_savestarted = 0;
  memcard_savefailed = 0;
}

// GLOBAL: LEGOBATMAN 0x0099efd8
extern i32 SAVESIZE;
// GLOBAL: LEGOBATMAN 0x0099efdc
extern i32 SAVESIZE_ADDITIONAL;
// GLOBAL: LEGOBATMAN 0x00969014
extern i32 saveload_freespace;
// GLOBAL: LEGOBATMAN 0x00969010
extern i32 saveload_cardtype;
// GLOBAL: LEGOBATMAN 0x00969018
extern i32 saveload_cardformatted;
// GLOBAL: LEGOBATMAN 0x00ad3440
extern i32 saveload_filecorrupt;
// GLOBAL: LEGOBATMAN 0x00ad342c
extern i32 saveload_savepresent;
// GLOBAL: LEGOBATMAN 0x00ad742c
extern i32 memcard_slotsused;
// GLOBAL: LEGOBATMAN 0x00ad72d4
extern i32 MenuSaveOccurred;
// GLOBAL: LEGOBATMAN 0x00ad7404
extern i32 memcard_cardchanged;
// GLOBAL: LEGOBATMAN 0x00ad7320
extern i32 Menu_DisableCancel;
// GLOBAL: LEGOBATMAN 0x00ad72ec
extern i32 Menu_InSaveFlow;
// GLOBAL: LEGOBATMAN 0x00ad72fc
extern i32 Menu_LastFlow;
// GLOBAL: LEGOBATMAN 0x00ad7324
extern i32 lastslot;
// GLOBAL: LEGOBATMAN 0x00ad7328
extern i32 slideright;
// GLOBAL: LEGOBATMAN 0x00ad732c
extern i32 slideleft;
// GLOBAL: LEGOBATMAN 0x0099e42c
extern char *apitxt_SAVEGAME;

// FUNCTION: LEGOBATMAN 0x006c0240
void MenuEnterSave(MENU *menu) {
  MenuSaveOccurred = 0;
  memcard_cardchanged = 0;
  Menu_DisableCancel = 0;
  Menu_InSaveFlow = 1;
  Menu_LastFlow = 2;
  lastslot = 0;
  if (SAVESLOTS <= 6) {
    menu->last_column = (i16)(SAVESLOTS - 1);
    for (i32 i = 0; i < SAVESLOTS; i++) {
      if (saveload_slotused[i] == 0) {
        menu->selected_column = (i16)i;
        lastslot = menu->selected_column;
        break;
      }
    }
  } else {
    menu->last_column = (i16)memcard_slotsused;
    if (memcard_slotsused == SAVESLOTS ||
        saveload_freespace < SAVESIZE_ADDITIONAL) {
      --menu->last_column;
    }
    menu->selected_column = menu->last_column;
    lastslot = menu->selected_column;
  }
  menu->state = 2;
  slideleft = slideright = 0;
  NuStrCpy(MenuHeader, apitxt_SAVEGAME);
  menu->last_row = 1;
  g_unk00ad69cc = g_unk00ad7352;
  header_r = MENUHEADERR;
  header_g = MENUHEADERG;
  if (saveload_cardtype != 2) {
    NewMenuBatte(0x3ea, -1, -1);
  } else if (saveload_filecorrupt != 0) {
    NewMenuBatte(0x3fc, -1, -1);
  } else if (saveload_cardformatted == 0) {
    NewMenuBatte(0x3ee, 1, -1);
  } else if (saveload_savepresent == 0 && saveload_freespace < SAVESIZE) {
    NewMenuBatte(0x3eb, -1, -1);
  } else if (Menu_InHeaderSave != 0) {
    memcard_slot = -1;
    NewMenuBatte(0x3f0, 1, -1);
  }
}

// FUNCTION: LEGOBATMAN 0x006c03f0
void Unk_006c03f0(void) {}

// FUNCTION: LEGOBATMAN 0x006c0400
void Unk_006c0400(void) {}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c0410
void MenuEnterSaveConfirm(MENU *menu) {
  i32 slot = Menu_InHeaderSave != 0 ? SAVESLOTS : memcard_slot;
  Menu_Overwriteflag = saveload_slotused[slot] != 0;
}

extern i32 memcard_autosavedisabled;

extern i32 memcard_autosaveenabled;

extern i32 MenuASCancelFinished;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c0460
void MenuEnterAutoSaveCancel(MENU *menu) {
  if (MenuASCancelFinished == 0) {
    memcard_autosaveenabled = 0;
    memcard_autosavedisabled = 0;
    menu->last_row = 0;
  }
}

// GLOBAL: LEGOBATMAN 0x0096901c
extern i32 g_saveSlotPrev;
// GLOBAL: LEGOBATMAN 0x00ad72cc
extern i32 MenuLoadOccurred;
// GLOBAL: LEGOBATMAN 0x00ad72f0
extern i32 g_unk00ad72f0;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c0480
void FUN_006c0480(MENU *menu) {
  memcard_cardchanged = 0;
  memcard_autosaveenabled = 0;
  memcard_autosavedisabled = 0;
  g_saveSlotPrev = -1;
  i32 last_column = SAVESLOTS <= 6 ? SAVESLOTS : memcard_slotsused;
  menu->last_column = (i16)(last_column - 1);
  menu->state = 2;
  menu->last_row = 1;
  slideleft = slideright = lastslot = 0;
  g_unk00ad72f0 = 1;
  Menu_LastFlow = 3;
  MenuLoadOccurred = 0;
  MenuLoadStarted = 0;
  if (saveload_filecorrupt != 0) {
    NewMenuBatte(0x3fc, -1, -1);
  } else if (saveload_cardtype != 2) {
    NewMenuBatte(0x3ec, -1, -1);
  } else if (saveload_savepresent == 0 || saveload_cardformatted == 0) {
    NewMenuBatte(0x3ed, -1, -1);
  }
}

void BackupMenu(void);

// FUNCTION: LEGOBATMAN 0x006c0550
void Unk_006c0550(void) { memcard_cardchanged = 0; }

// GLOBAL: LEGOBATMAN 0x00ad72e0
extern i32 g_unk00ad72e0;

// FUNCTION: LEGOBATMAN 0x006c0560
void Unk_006c0560(void) {
  g_unk00ad72e0 = 0;
  memcard_cardchanged = 0;
}

// FUNCTION: LEGOBATMAN 0x006c05c0
void Unk_006c05c0(void) { Menu_InSaveFlow = 0; }

// FUNCTION: LEGOBATMAN 0x006c05d0
void Unk_006c05d0(void) { g_unk00ad72f0 = 0; }

// GLOBAL: LEGOBATMAN 0x00ad72f4
extern i32 g_unk00ad72f4;

// FUNCTION: LEGOBATMAN 0x006c05e0
void Unk_006c05e0(void) { g_unk00ad72f4 = 0; }

// FUNCTION: LEGOBATMAN 0x006c05f0
void Unk_006c05f0(void) {}

// FUNCTION: LEGOBATMAN 0x006c0600
void Unk_006c0600(void) {}

// FUNCTION: LEGOBATMAN 0x006c0610
void Unk_006c0610(void) {}

// FUNCTION: LEGOBATMAN 0x006c0620
void Unk_006c0620(void) {}

// FUNCTION: LEGOBATMAN 0x006c0630
void Unk_006c0630(void) {}

// FUNCTION: LEGOBATMAN 0x006c0640
void Unk_006c0640(void) {}

// FUNCTION: LEGOBATMAN 0x006c0650
void Unk_006c0650(void) {}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c0710
extern "C" void MenuUpdateDoNotRemoveCard(MENU *menu) {
  if (menu->menu_time > 2.0f && saveload_status == 1) {
    BackupMenu();
  }
}

extern f32 memcard_formatresult_delay;

// FUNCTION: LEGOBATMAN 0x006c0740
void MenuUpdateNotEnoughSpace(MENU *menu) {
  if (menu->confirm_pressed != 0 && menu->selected_row == menu->last_row) {
    MenuSFX = g_Unk0099e394;
    BackupMenuNoFn();
    NewMenuBatte(0x3f8, 1, -1);
  }
}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c0780
void MenuUpdateNoMemoryCard(MENU *menu) {
  if (menu->confirm_pressed != 0) {
    MenuSFX = g_Unk0099e394;
    if (menu->selected_row == 0) {
      BackupMenu();
    } else {
      BackupMenuNoFn();
      NewMenuBatte(0x3f9, 1, -1);
    }
  }
  if (menu->cancel_pressed != 0) {
    MenuSFX = g_Unk0099e394;
    BackupMenuNoFn();
    NewMenuBatte(0x3f9, 1, -1);
  }
}

// FUNCTION: LEGOBATMAN 0x006c07f0
void Unk_006c07f0(void) {}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c08f0
void MenuUpdateFormatting(MENU *menu) {
  if (memcard_formatme != 0) {
    memcard_formatmessage_delay = 1.5f;
  }
  if (memcard_formatme != 0 || memcard_formatting != 0 ||
      memcard_formatmessage_delay > 0.0f) {
    memcard_formatresult_delay = 1.5f;
    if (memcard_formatme != 0 && memcard_cardchanged != 0) {
      memcard_formatme = 0;
      memcard_formatfailed = 1;
    }
  }
  if (memcard_formatresult_delay <= 0.0f) {
    BackupMenu();
  }
}

// GLOBAL: LEGOBATMAN 0x00ad73ac
extern i32 memcard_deletestarted;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c0960
void MenuUpdateDeleteConfirm(MENU *menu) {
  if (menu->confirm_pressed != 0) {
    MenuSFX = g_Unk0099e394;
    if (menu->selected_row == 1) {
      BackupMenu();
    } else {
      memcard_slot = -1;
      memcard_deleteneeded = 1;
      memcard_deletestarted = 0;
      BackupMenuNoFn();
      BackupMenuNoFn();
      NewMenuBatte(0x3f7, 0, -1);
    }
  } else if (menu->cancel_pressed != 0) {
    MenuSFX = g_Unk0099e394;
    BackupMenu();
  }
}

extern f32 memcard_deleteresult_delay;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c09e0
void MenuUpdateDeleting(MENU *menu) {
  if (memcard_deleteneeded != 0 || memcard_deletemessage_delay > 0.0f) {
    memcard_deleteresult_delay = 1.5f;
    if (memcard_deleteneeded != 0 && memcard_cardchanged != 0) {
      memcard_deleteneeded = 0;
      memcard_deletefailed = 1;
    }
  }
  if (memcard_deleteresult_delay <= 0.0f) {
    BackupMenu();
  }
}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c0a40
void MenuUpdateSaveConfirm(MENU *menu) {
  if (menu->confirm_pressed != 0) {
    MenuSFX = g_Unk0099e394;
    if (menu->selected_row == 1) {
      BackupMenu();
    } else {
      memcard_saveneeded = 1;
      memcard_savestarted = 0;
      memcard_savefailed = 0;
      BackupMenuNoFn();
      NewMenuBatte(0x3f1, 0, -1);
    }
  } else if (menu->cancel_pressed != 0) {
    BackupMenu();
    MenuSFX = g_Unk0099e394;
  }
}

// GLOBAL: LEGOBATMAN 0x00ad7388
extern i32 memcard_savestarted;
// GLOBAL: LEGOBATMAN 0x00ad73d4
extern f32 memcard_savemessage_delay;
// GLOBAL: LEGOBATMAN 0x00ad73e8
extern f32 memcard_saveresult_delay;
// GLOBAL: LEGOBATMAN 0x00ad7414
extern i32 g_saveUnk00ad7414;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c0ab0
void MenuUpdateSaving(MENU *menu) {
  if (memcard_saveneeded != 0) {
    memcard_savemessage_delay = 1.5f;
  }
  if (memcard_saveneeded != 0 || memcard_savestarted != 0 ||
      memcard_savemessage_delay > 0.0f) {
    memcard_saveresult_delay = 1.5f;
    if (memcard_saveneeded != 0 &&
        (memcard_cardchanged != 0 || saveload_cardtype == -1)) {
      memcard_saveneeded = 0;
      memcard_savefailed = 1;
    }
  }
  if (memcard_saveresult_delay <= 0.0f) {
    if (memcard_savefailed != 0) {
      BackupMenu();
    } else if (g_saveUnk00ad7414 != 0 && g_saveSlotPrev != -1) {
      BackupMenuNoFn();
      BackupMenuNoFn();
      NewMenuBatte(0x3f2, 1, -1);
    } else {
      BackupMenuNoFn();
      BackupMenu();
    }
  }
}

void FUN_006c0480(MENU *menu);
// GLOBAL: LEGOBATMAN 0x00ad33f0
extern i32 g_unk00ad33f0[];
// GLOBAL: LEGOBATMAN 0x00ad7368
extern i32 g_unk00ad7368;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c0c20
void FUN_006c0c20(MENU *menu) {
  if (memcard_cardchanged != 0 || saveload_cardtype != 2) {
    FUN_006c0480(menu);
    return;
  }
  if (menu->confirm_pressed != 0) {
    MenuSFX = g_Unk0099e394;
    if (menu->selected_row == 0) {
      g_unk00ad7368 = menu->selected_column - menu->first_column;
      if (g_unk00ad33f0[g_unk00ad7368] != 0) {
        NewMenuBatte(0x3f5, 1, -1);
      } else {
        MenuSFX = g_Unk0099e39c;
      }
    } else if (menu->selected_row == menu->last_row) {
      NewMenuBatte(0x3f9, 1, -1);
    }
  }
}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c0cb0
void MenuUpdateLoadConfirm(MENU *menu) {
  if (menu->confirm_pressed != 0) {
    MenuSFX = g_Unk0099e394;
    if (menu->selected_row == 1) {
      BackupMenu();
    } else {
      MenuLoadStarted = 1;
      memcard_loadneeded = 1;
      memcard_loadstarted = 0;
      memcard_loadfailed = 0;
      memcard_loadcorrupt = 0;
      BackupMenuNoFn();
      NewMenuBatte(0x3f6, 0, -1);
    }
  } else if (menu->cancel_pressed != 0) {
    MenuSFX = g_Unk0099e394;
    BackupMenu();
  }
}

// GLOBAL: LEGOBATMAN 0x00ad73d0
extern f32 memcard_loadmessage_delay;
// GLOBAL: LEGOBATMAN 0x00ad73e4
extern f32 memcard_loadresult_delay;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c0d30
void MenuUpdateLoading(MENU *menu) {
  if (memcard_loadneeded != 0) {
    memcard_loadmessage_delay = 1.5f;
  }
  if (memcard_loadneeded != 0 || memcard_loadstarted != 0 ||
      memcard_loadmessage_delay > 0.0f) {
    memcard_loadresult_delay = 1.5f;
    if (memcard_loadneeded != 0 &&
        (memcard_cardchanged != 0 || saveload_cardtype == -1)) {
      memcard_loadneeded = 0;
      memcard_loadfailed = 1;
    }
  }
  if (memcard_loadresult_delay <= 0.0f) {
    if (memcard_loadfailed == 0 && memcard_loadcorrupt == 0) {
      if (g_saveUnk00ad7414 != 0 && g_saveSlotPrev != -1) {
        BackupMenuNoFn();
        BackupMenuNoFn();
        NewMenuBatte(0x3f2, 1, -1);
        return;
      }
      BackupMenuNoFn();
    }
    BackupMenu();
  }
}

// FUNCTION: LEGOBATMAN 0x006c0df0
void Unk_006c0df0(MENU *menu) {
  if (menu->confirm_pressed != 0) {
    if (menu->selected_row == 0) {
      BackupMenuNoFn();
      BackupMenu();
      MenuSFX = g_Unk0099e394;
    } else {
      BackupMenu();
      MenuSFX = g_Unk0099e394;
    }
  } else if (menu->cancel_pressed != 0) {
    BackupMenu();
    MenuSFX = g_Unk0099e394;
  }
}

// FUNCTION: LEGOBATMAN 0x006c0e40
void Unk_006c0e40(MENU *menu) {
  if (menu->confirm_pressed != 0) {
    if (menu->selected_row == 0) {
      BackupMenuNoFn();
      BackupMenu();
      MenuSFX = g_Unk0099e394;
    } else {
      BackupMenu();
      MenuSFX = g_Unk0099e394;
    }
  } else if (menu->cancel_pressed != 0) {
    BackupMenu();
    MenuSFX = g_Unk0099e394;
  }
}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c0e90
void FUN_006c0e90(MENU *menu) {
  if (menu->confirm_pressed != 0) {
    if (menu->selected_row == 0) {
      MenuSFX = g_Unk0099e394;
      if ((i32)MenuInfo[((MENU *)&GameMenu[GameMenuLevel - 1])->menu].data[0] ==
          0x3e8) {
        BackupMenuNoFn();
        NewMenuBatte(0x3f8, 1, -1);
      } else if ((i32)MenuInfo[((MENU *)&GameMenu[GameMenuLevel - 1])->menu]
                     .data[0] == 0x3f4) {
        BackupMenuNoFn();
        NewMenuBatte(0x3f9, 1, -1);
      } else {
        BackupMenu();
      }
    } else {
      MenuSFX = g_Unk0099e394;
      BackupMenuNoFn();
      NewMenuBatte(0x3ee, 1, -1);
    }
  } else if (menu->cancel_pressed != 0) {
    MenuSFX = g_Unk0099e394;
    BackupMenuNoFn();
    NewMenuBatte(0x3ee, 1, -1);
  }
}

// GLOBAL: LEGOBATMAN 0x00ad341c
extern i32 g_unk00ad341c;

// FUNCTION: LEGOBATMAN 0x006c0f40
void FUN_006c0f40(MENU *menu) {
  g_unk00ad72e0 = 3;
  menu->previous_item = g_unk00ad72e0;
  switch (g_unk00ad72e0) {
  case 7:
    if (menu->confirm_pressed != 0) {
      g_unk00ad72e0 = 3;
      MenuSFX = g_Unk0099e394;
      BackupMenu();
      return;
    }
    break;
  case 0:
    if (g_unk00ad341c == 1) {
      g_unk00ad72f4 = 1;
      Menu_LastFlow = 1;
    }
    break;
  }
  if (g_unk00ad72e0 == 3) {
    BackupMenu();
    return;
  }
  if (g_unk00ad72e0 != menu->previous_item) {
    if (g_unk00ad72e0 != 0) {
      MenuAlpha = 0.0f;
      MenuA = 0;
    }
    menu->time_04 = 0.0f;
  }
}

extern i32 memcard_autosaveinprogress;
extern i32 memcard_autosaveneeded;
extern f32 g_unk00ad73e8;
extern f32 g_unk00ad739c;
extern i32 g_unk00ad72e8;
struct MenuIdxA {
  i16 menu;
  char pad[0xde];
};
struct MenuIdB {
  i32 id;
  char pad[0x18];
};
extern MenuIdxA g_unk00ad69e4[];
extern MenuIdB g_unk0099e4e0[];

// GLOBAL: LEGOBATMAN 0x00ad7368
extern i32 g_unk00ad7368;

// FUNCTION: LEGOBATMAN 0x006c0fc0
i32 Unk_006c0fc0(void) { return g_unk00ad7368; }

// FUNCTION: LEGOBATMAN 0x006c0fd0
i32 MenuAutosaveBusyCheck(void) {
  i32 i = g_unk0099e384;
  if (i == -1)
    return 0;
  if (memcard_autosaveinprogress == 0 && memcard_autosaveneeded == 0) {
    if (!(g_unk00ad73e8 > 0.0f) && !(g_unk00ad739c > 0.0f)) {
      if (g_unk00ad72e8 == 0)
        return 0;
      i32 id = g_unk0099e4e0[g_unk00ad69e4[i].menu].id;
      if (id < 1000)
        return 0;
      if (id >= 1031)
        return 0;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006c1050
i32 FUN_006c1050(void) {
  if (memcard_autosaveinprogress == 0 && memcard_autosaveneeded == 0) {
    if (!(g_unk00ad73e8 > 0.0f) && !(g_unk00ad739c > 0.0f)) {
      if (g_unk00ad72e8 == 0)
        return 0;
      switch (g_unk0099e4e0[g_unk00ad69e4[g_unk0099e384].menu].id) {
      case 1001:
      case 1007:
      case 1009:
      case 1014:
      case 1015:
        return 1;
      default:
        return 0;
      }
    }
  }
  return 1;
}

extern void NuStringTableSetBank(unsigned int value);
extern void NuStringTableSetFormat(int value);
extern int NuStringTableLoadCSV(char *filepath, VARIPTR *buf, VARIPTR buf_end,
                                char *label, char *language);
extern unsigned short *NuStringTableGetByName(char *name);
extern unsigned short *g_txt_GAMENAME;
extern unsigned short *g_txt_GAMETITLE;
extern unsigned short *g_txt_GAMESUBTITLE;
extern unsigned short *g_txt_GEN_YES;
extern unsigned short *g_txt_GEN_NO;
extern unsigned short *g_txt_GEN_OK;
extern unsigned short *g_txt_GEN_CANCEL;
extern unsigned short *g_txt_GEN_RETRY;
extern unsigned short *g_txt_GEN_SLOT;
extern unsigned short *g_txt_GEN_PRESENT;
extern unsigned short *g_txt_GEN_EMPTY;
extern unsigned short *g_txt_GEN_NOSPACE;
extern unsigned short *g_txt_GEN_CONTINUE;
extern unsigned short *g_txt_GEN_SAVEGAME;
extern unsigned short *g_txt_GEN_LOADGAME;
extern unsigned short *g_txt_GEN_DELETEGAME;
extern unsigned short *g_txt_GEN_GAMESAVED;
extern unsigned short *g_txt_GEN_GAMEOVERWRITTEN;
extern unsigned short *g_txt_GEN_GAMELOADED;
extern unsigned short *g_txt_GEN_DELETING;
extern unsigned short *g_txt_GEN_FORMATTING;
extern unsigned short *g_txt_GEN_CORRUPTLOAD;
extern unsigned short *g_txt_GEN_CONFIRMLOAD;
extern unsigned short *g_txt_GEN_CONFIRMSAVE;
extern unsigned short *g_txt_GEN_CONFIRMOVERWRITE;
extern unsigned short *g_txt_GEN_DOYOUWANTTOSTART;
extern unsigned short *g_txt_GEN_DOYOUWANTTOABORT;
extern unsigned short *g_txt_GEN_DOYOUWANTTOABORTLOAD;
extern unsigned short *g_txt_GEN_DOYOUWANTTOABORTFORMAT;
extern unsigned short *g_txt_GEN_CONTINUEWITHOUTSAVING;
extern unsigned short *g_txt_GEN_GAMEOVERWRITING;
extern unsigned short *g_txt_GEN_NEWSAVE;
extern unsigned short *g_txt_GEN_CONTINUEWITHOUTLOADING;
extern unsigned short *g_txt_GEN_COMPLETED;
extern unsigned short *g_txt_GEN_SELECT;
extern unsigned short *g_txt_GEN_BACK;
extern unsigned short *g_txt_GEN_VIBRATION;
extern unsigned short *g_txt_GEN_CONFIRMDELETE;
extern unsigned short *g_txt_GEN_PROGRESS;
extern unsigned short *g_txt_GEN_TIMEPLAYED;
extern unsigned short *g_txt_GEN_PCPRESSSTART;
extern unsigned short *g_txt_GEN_PCPRESSSTARTFE;
extern unsigned short *g_txt_GEN_PCPRESSSTARTP1;
extern unsigned short *g_txt_GEN_PCPRESSSTARTP2;
extern unsigned short *g_txt_GEN_OVERWRITEWARNING;
extern unsigned short *g_txt_GEN_CONFIRMDISABLESAVE;
extern unsigned short *g_txt_PC_GAMESAVING;
extern unsigned short *g_txt_PC_GAMELOADING;
extern unsigned short *g_txt_PC_FAILEDTOLOAD;
extern unsigned short *g_txt_PC_FAILEDTOSAVE;
extern unsigned short *g_txt_PC_FAILEDTOOVERWRITE;
extern unsigned short *g_txt_PC_NODATAAVAILABLE;
extern unsigned short *g_txt_PC_AUTOSAVE_ENABLED;
extern unsigned short *g_txt_PC_FORMATTINGCOMPLETE;
extern unsigned short *g_txt_PC_DELETECOMPLETE;
extern unsigned short *g_txt_PC_NOTENOUGHSPACE;
extern unsigned short *g_txt_PC_CONTROLLERREMOVED;

struct PrimMtl;
void FUN_006f5b20(u32 primitive_type, u32 vertex_format, PrimMtl *material);
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);
// GLOBAL: LEGOBATMAN 0x00ad7478
extern i32 MenuMemCardFade;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c1140
void MenuDrawMemCardFade(void) {
  if (FUN_006c1050()) {
    if (MenuMemCardFade < 0x80) {
      MenuMemCardFade += 8;
    }
  } else if (MenuMemCardFade > 0) {
    MenuMemCardFade -= 5;
  }
  if (MenuMemCardFade > 0) {
    NuPrimPushCoordSystemInline(2);
    FUN_006f5b20(0x10, 5, (PrimMtl *)MenuFadeMtl);
    NuPrim2DAddCLR(MenuMemCardFade << 24);
    NuPrim2DAddXYZ(0.0f, 0.0f, 0.0f);
    NuPrim2DAddCLR(MenuMemCardFade << 24);
    NuPrim2DAddXYZ(1.0f, 1.0f, 0.0f);
    NuPrimFlushCount();
    NuPrimPopCoordSystemInline();
  }
}

// FUNCTION: LEGOBATMAN 0x006c1200
void MenuLoadTechnicalStrings(char *filepath, char *language, VARIPTR *buffer,
                              VARIPTR buffer_end) {
  NuStringTableSetBank(2);
  NuStringTableSetFormat(0);
  NuStringTableLoadCSV(filepath, buffer, buffer_end, "LABEL", language);
  g_txt_GAMENAME = NuStringTableGetByName("GAMENAME");
  g_txt_GAMETITLE = NuStringTableGetByName("GAMETITLE");
  g_txt_GAMESUBTITLE = NuStringTableGetByName("GAMESUBTITLE");
  g_txt_GEN_YES = NuStringTableGetByName("GEN_YES");
  g_txt_GEN_NO = NuStringTableGetByName("GEN_NO");
  g_txt_GEN_OK = NuStringTableGetByName("GEN_OK");
  g_txt_GEN_CANCEL = NuStringTableGetByName("GEN_CANCEL");
  g_txt_GEN_RETRY = NuStringTableGetByName("GEN_RETRY");
  g_txt_GEN_SLOT = NuStringTableGetByName("GEN_SLOT");
  g_txt_GEN_PRESENT = NuStringTableGetByName("GEN_PRESENT");
  g_txt_GEN_EMPTY = NuStringTableGetByName("GEN_EMPTY");
  g_txt_GEN_NOSPACE = NuStringTableGetByName("GEN_NOSPACE");
  g_txt_GEN_CONTINUE = NuStringTableGetByName("GEN_CONTINUE");
  g_txt_GEN_SAVEGAME = NuStringTableGetByName("GEN_SAVEGAME");
  g_txt_GEN_LOADGAME = NuStringTableGetByName("GEN_LOADGAME");
  g_txt_GEN_DELETEGAME = NuStringTableGetByName("GEN_DELETEGAME");
  g_txt_GEN_GAMESAVED = NuStringTableGetByName("GEN_GAMESAVED");
  g_txt_GEN_GAMEOVERWRITTEN = NuStringTableGetByName("GEN_GAMEOVERWRITTEN");
  g_txt_GEN_GAMELOADED = NuStringTableGetByName("GEN_GAMELOADED");
  g_txt_GEN_DELETING = NuStringTableGetByName("GEN_DELETING");
  g_txt_GEN_FORMATTING = NuStringTableGetByName("GEN_FORMATTING");
  g_txt_GEN_CORRUPTLOAD = NuStringTableGetByName("GEN_CORRUPTLOAD");
  g_txt_GEN_CONFIRMLOAD = NuStringTableGetByName("GEN_CONFIRMLOAD");
  g_txt_GEN_CONFIRMSAVE = NuStringTableGetByName("GEN_CONFIRMSAVE");
  g_txt_GEN_CONFIRMOVERWRITE = NuStringTableGetByName("GEN_CONFIRMOVERWRITE");
  g_txt_GEN_DOYOUWANTTOSTART = NuStringTableGetByName("GEN_DOYOUWANTTOSTART");
  g_txt_GEN_DOYOUWANTTOABORT = NuStringTableGetByName("GEN_DOYOUWANTTOABORT");
  g_txt_GEN_DOYOUWANTTOABORTLOAD =
      NuStringTableGetByName("GEN_DOYOUWANTTOABORTLOAD");
  g_txt_GEN_DOYOUWANTTOABORTFORMAT =
      NuStringTableGetByName("GEN_DOYOUWANTTOABORTFORMAT");
  g_txt_GEN_CONTINUEWITHOUTSAVING =
      NuStringTableGetByName("GEN_CONTINUEWITHOUTSAVING");
  g_txt_GEN_GAMEOVERWRITING = NuStringTableGetByName("GEN_GAMEOVERWRITING");
  g_txt_GEN_NEWSAVE = NuStringTableGetByName("GEN_NEWSAVE");
  g_txt_GEN_CONTINUEWITHOUTLOADING =
      NuStringTableGetByName("GEN_CONTINUEWITHOUTLOADING");
  g_txt_GEN_COMPLETED = NuStringTableGetByName("GEN_COMPLETED");
  g_txt_GEN_SELECT = NuStringTableGetByName("GEN_SELECT");
  g_txt_GEN_BACK = NuStringTableGetByName("GEN_BACK");
  g_txt_GEN_VIBRATION = NuStringTableGetByName("GEN_VIBRATION");
  g_txt_GEN_CONFIRMDELETE = NuStringTableGetByName("GEN_CONFIRMDELETE");
  g_txt_GEN_PROGRESS = NuStringTableGetByName("GEN_PROGRESS");
  g_txt_GEN_TIMEPLAYED = NuStringTableGetByName("GEN_TIMEPLAYED");
  g_txt_GEN_PCPRESSSTART = NuStringTableGetByName("GEN_PCPRESSSTART");
  g_txt_GEN_PCPRESSSTARTFE = NuStringTableGetByName("GEN_PCPRESSSTARTFE");
  g_txt_GEN_PCPRESSSTARTP1 = NuStringTableGetByName("GEN_PCPRESSSTARTP1");
  g_txt_GEN_PCPRESSSTARTP2 = NuStringTableGetByName("GEN_PCPRESSSTARTP2");
  g_txt_GEN_OVERWRITEWARNING = NuStringTableGetByName("GEN_OVERWRITEWARNING");
  g_txt_GEN_CONFIRMDISABLESAVE =
      NuStringTableGetByName("GEN_CONFIRMDISABLESAVE");
  g_txt_PC_GAMESAVING = NuStringTableGetByName("PC_GAMESAVING");
  g_txt_PC_GAMELOADING = NuStringTableGetByName("PC_GAMELOADING");
  g_txt_PC_FAILEDTOLOAD = NuStringTableGetByName("PC_FAILEDTOLOAD");
  g_txt_PC_FAILEDTOSAVE = NuStringTableGetByName("PC_FAILEDTOSAVE");
  g_txt_PC_FAILEDTOOVERWRITE = NuStringTableGetByName("PC_FAILEDTOOVERWRITE");
  g_txt_PC_NODATAAVAILABLE = NuStringTableGetByName("PC_NODATAAVAILABLE");
  g_txt_PC_AUTOSAVE_ENABLED = NuStringTableGetByName("PC_AUTOSAVE_ENABLED");
  g_txt_PC_FORMATTINGCOMPLETE = NuStringTableGetByName("PC_FORMATTINGCOMPLETE");
  g_txt_PC_DELETECOMPLETE = NuStringTableGetByName("PC_DELETECOMPLETE");
  g_txt_PC_NOTENOUGHSPACE = NuStringTableGetByName("PC_NOTENOUGHSPACE");
  g_txt_PC_CONTROLLERREMOVED = NuStringTableGetByName("PC_CONTROLLERREMOVED");
}
