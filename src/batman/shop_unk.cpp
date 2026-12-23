// batman/shop_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

extern "C" void FUN_00691d10(i32 a, void *s);

struct Unk004e5600AngVec {
  i32 x;
  i32 y;
  i32 z;
};

// FUNCTION: LEGOBATMAN 0x004e5600
static void FUN_004e5600(i32 matrix, i32 x, i32 y, i32 z) {
  Unk004e5600AngVec angles;
  angles.x = x;
  angles.y = y;
  angles.z = z;
  FUN_00691d10(matrix, &angles);
}

// Keeps FUN_004e5600 alive and static (its callers are not in this file).
void Unk_InlineUser_004e5600(i32 *p) {
  FUN_004e5600(p[0], p[1], p[2], p[3]);
  FUN_004e5600(p[4], p[5], p[6], p[7]);
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004e5760
static void NuMtxRotateYInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x004e5860
static void NuMtxRotateZInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004e5520
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004e55e0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004e5630
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x004e5660
static void NuMtxRotateXInline(f32 *m, i32 a);

#if 0
#include "../nu2api/nu3d/nuspecial.h"

struct shopitem_s {
    char name[0x40];
    char special_name[0x20];
    i16 item_id;
    u8 type;
    u8 unlocked;
    i32 price;
    nuhspecial_s special;
};

struct GAMESAVE_s Game;

void PlaySfx(char *name, nuvec_s *pos);

static f32 pickedbing;

NUVEC SubShelfPos[7] = {};

#endif
static i32 g_unk009ccc10 = 0;
// FUNCTION: LEGOBATMAN 0x004e5960
bool FUN_004e5960() { return g_unk009ccc10 != 0; }

// FUNCTION: LEGOBATMAN 0x004e5970
void FUN_004e5970(char *s, i32 b, f32 t) {
  *(f32 *)(s + 0x1328) = *(f32 *)(s + 0x132c) = t;
  *(i32 *)(s + 0x1330) = b;
}
void PlaySfx(char *name, nuvec_s *pos);
void GameCam_HitJudder(void);
void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 flag);

struct ShopArg {
  char pad0[0x53b0];
  char *p;
};
struct ShopSub {
  char pad0[0x1334];
  i32 mode;
};
struct InteractiveDisplay;
InteractiveDisplay *IsDisplayOfClassInteractiveMode(char const *name);

struct Unk004e59a0Ent {
  i16 id;
  u8 b2;
  char pad3[5];
  u32 f8;
};

extern Unk004e59a0Ent *g_unk009ccd18;
extern i32 g_unk009ccca0;
extern i32 g_unk00ab08fc;
extern i32 COMPLETIONPOINTS;
extern i32 g_unk00ab08c8;

// FUNCTION: LEGOBATMAN 0x004e59a0
void Unk_004e59a0(Unk004e59a0Ent *e) {
  g_unk009ccd18 = e;
  g_unk009ccca0 = 0;
  if (e != 0) {
    while (e->id != -1 && g_unk009ccca0 < 0x40) {
      if (e->f8 == 0) {
        e->b2 = 0;
      }
      if (e->f8 > 0 && e->b2 != 3 && e->b2 != 4) {
        COMPLETIONPOINTS += g_unk00ab08fc;
        g_unk00ab08c8 += g_unk00ab08fc;
      }
      g_unk009ccca0++;
      e++;
    }
  }
}

extern char *g_unk009c59cc;

// FUNCTION: LEGOBATMAN 0x004e5a30
i32 FUN_004e5a30(void) {
  for (i32 i = 0; i < g_unk009ccca0; i++) {
    u8 t = g_unk009ccd18[i].b2;
    if (t != 0 && t != 4) {
      if ((((__int64)1 << (i % 32)) &
           (u64) * (u32 *)(g_unk009c59cc + 0x7b80 + (i / 32) * 4)) == 0)
        return 0;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004e5ae0
i32 FUN_004e5ae0(ShopArg *a) {
  ShopSub *s = (ShopSub *)a->p;
  if (s == 0) {
    return 0;
  }
  if (s->mode == 3) {
    return 0;
  }
  if (s->mode == 4) {
    return 0;
  }
  return IsDisplayOfClassInteractiveMode("ShopComputer") == 0;
}

// FUNCTION: LEGOBATMAN 0x004e5b30
void Shop_BuyCheatFx() {
  PlaySfx("Shop_BuyCheat", 0);
  GameCam_HitJudder();
  NewRumbleAllPlayers(0.0f, 0.0f, 2, 1);
}
struct ShopSrc {
  u16 a;
  char pad2[2];
  u32 b;
  char pad8[0x1c - 8];
};
struct ShopDst {
  char pad0[0x60];
  u16 a;
  char pad62[2];
  u32 b;
  char pad68[0x74 - 0x68];
};
struct ShopObj {
  char pad0[0xc7c];
  ShopDst *dst;
};
extern ShopSrc *g_unk009c58ec;
extern u16 g_unk009c58f2;

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
i32 NuAtan2D(f32 dx, f32 dy);
struct nugspline_s *NuSplineFind(struct nugscn_s *scene, char *name);

struct Unk4e5b70Spline {
  i16 count;
  char pad2[6];
  nuvec_s *pts;
};

struct Unk4e5b70Shop {
  char pad0[0xc90];
  Unk4e5b70Spline *top;
  Unk4e5b70Spline *bottom;
  Unk4e5b70Spline *codes;
  char padc9c[0xfc0 - 0xc9c];
  nuvec_s shelf_pos[6];
  nuvec_s sub_pos[7];
  char pad105c[0x13f4 - 0x105c];
  u16 angle;
};

// FUNCTION: LEGOBATMAN 0x004e5b70
static __declspec(noinline) void FUN_004e5b70(char *name) {
  Unk4e5b70Shop *s = (Unk4e5b70Shop *)((ShopArg *)g_unk00960894)->p;
  if (s == 0)
    return;
  s->top = (Unk4e5b70Spline *)NuSplineFind(g_unk00960894->scn140, name);
  s->bottom = (Unk4e5b70Spline *)NuSplineFind(g_unk00960894->scn140, name);
  s->codes = (Unk4e5b70Spline *)NuSplineFind(g_unk00960894->scn140, name);
  if (s->top == 0 || s->bottom == 0 || s->codes == 0)
    return;
  i32 n1 = s->top->count;
  i32 n2 = s->bottom->count;
  i32 i;
  nuvec_s first;
  nuvec_s last;
  nuvec_s d;
  memset(s->sub_pos, 0, sizeof(s->sub_pos));
  memset(s->shelf_pos, 0, sizeof(s->shelf_pos));
  for (i = 0; i < n1; i++)
    s->shelf_pos[i] = s->top->pts[i];
  for (i = 0; i < n2; i++)
    s->sub_pos[i] = s->bottom->pts[i];
  first = s->top->pts[0];
  last = s->top->pts[n1];
  NuVecSub(&d, &last, &first);
  s->angle = (u16)NuAtan2D(d.x, d.z);
}

// FUNCTION: LEGOBATMAN 0x004e5d80
static void FUN_004e5d80(ShopObj *o) {
  i32 i = 0;
  for (; i < g_unk009c58f2; i++) {
    ShopSrc *s = g_unk009c58ec;
    u32 b = s[i].b;
    u16 a = s[i].a;
    o->dst[i].a = a;
    o->dst[i].b = b;
  }
}
// FUNCTION: LEGOBATMAN 0x004e5e00
static void FUN_004e5e00(struct nugscn_s *scene, char *name, i32 count,
                         struct nugspline_s **out, u16 *angle) {
  *out = NuSplineFind(scene, name);
  if (*out != 0) {
    if (((Unk4e5b70Spline *)*out)->count != count) {
      *out = 0;
      return;
    }
    nuvec_s *pts = ((Unk4e5b70Spline *)*out)->pts;
    *angle = NuAtan2D(pts[5].x - pts[0].x, pts[5].z - pts[0].z) - 0x4000;
  }
}

// Keeps FUN_004e5e00 alive and static until its caller is in this file.
void Unk_InlineUser_004e5e00(struct nugscn_s *scene, char *name, i32 count,
                             struct nugspline_s **out, u16 *angle) {
  FUN_004e5e00(scene, name, count, out, angle);
  FUN_004e5e00(scene, name, count, out + 1, angle + 1);
}

int NuSpecialFind(void *scene, void *out, char *name, int flag);
extern "C" void NuSpecialSetVisibility(void *special_ptr, i32 visible);

i32 NuAtan2D(f32 dx, f32 dy);
void *NuSplineFind(void *scene, char *name);

struct ShopCheatData {
  char pad0[4];
  i16 *text;
  u64 flags;
};
struct ShopCheat {
  ShopCheatData *data;
  u32 price;
  char pad8[7];
  i8 area;
  char *name;
  i16 *desc;
  char pad18;
  i8 brick;
  char pad1a[2];
};
struct ShopCheatSystem {
  ShopCheat *cheats;
  i32 count;
};
struct ShopListItem {
  char pad0[0x40];
  char name[0x20];
  u16 id;
  u8 type;
  u8 unlocked;
  u32 price;
  char special[0xc];
};

extern ShopCheatSystem *CheatSystem;
extern "C" void UnlockCheat(i32 cheat);
extern "C" i32 Cheat_SetOn(void *cheat, i32 on, i32 unused);

// FUNCTION: LEGOBATMAN 0x004e5e80
void __fastcall Shop_Init(char *s) {
  char name[32];
  i32 i;
  *(i32 *)(s + 0x628) = 0;
  for (i = 0; i < CheatSystem->count; i++) {
    u64 flags = CheatSystem->cheats[i].data->flags;
    if ((flags & 0x1000000) == 0 && (flags & 0x2000000) == 0) {
      NuStrCpy((*(ShopListItem **)(s + 0xc74))[*(i32 *)(s + 0x628)].name,
               CheatSystem->cheats[i].name);
      NuSpecialFind(
          g_unk00960894->scn140,
          (*(ShopListItem **)(s + 0xc74))[*(i32 *)(s + 0x628)].special,
          (*(ShopListItem **)(s + 0xc74))[*(i32 *)(s + 0x628)].name, 1);
      (*(ShopListItem **)(s + 0xc74))[*(i32 *)(s + 0x628)].id = (u16)i;
      (*(ShopListItem **)(s + 0xc74))[*(i32 *)(s + 0x628)].type = 2;
      (*(ShopListItem **)(s + 0xc74))[*(i32 *)(s + 0x628)].unlocked = 0;
      if (((u64)1 << (*(i32 *)(s + 0x628) % 32)) &
          *(u32 *)(g_unk009c59cc + 0x7b98 + (*(i32 *)(s + 0x628) / 32) * 4)) {
        (*(ShopListItem **)(s + 0xc74))[*(i32 *)(s + 0x628)].unlocked = 1;
        UnlockCheat(i);
        if ((CheatSystem->cheats[i].data->flags & 0x4000000) != 0) {
          Cheat_SetOn(CheatSystem->cheats[i].data, 1, 1);
        }
      }
      (*(ShopListItem **)(s + 0xc74))[*(i32 *)(s + 0x628)].price =
          CheatSystem->cheats[i].price;
      *(u16 *)(*(char **)(s + 0xc78) + *(i32 *)(s + 0x628) * 2) =
          (u16)(10922.0 + qrand() * (f64)(1.0f / 65535.0f) * 10922.0);
      *(i32 *)(s + 0x628) = *(i32 *)(s + 0x628) + 1;
    }
  }
  for (i = 0; i < *(i32 *)(s + 0x628); i++) {
    NuStrCpy(name, (*(ShopListItem **)(s + 0xc74))[i].name);
    NuStrCat(name, "b");
    NuSpecialFind(g_unk00960894->scn140, s + 0x2b8 + i * 0xc, name, 1);
  }
  {
    void *scene = (void *)g_unk00960894->scn140;
    char *spl = (char *)NuSplineFind(scene, "extras_spline");
    *(char **)(s + 0x60c) = spl;
    if (spl != 0) {
      if (*(i16 *)spl != 7) {
        *(char **)(s + 0x60c) = 0;
      } else {
        f32 *pts = *(f32 **)(spl + 8);
        *(i16 *)(s + 0x624) =
            NuAtan2D(pts[0xf] - pts[0], pts[0x11] - pts[2]) - 0x4000;
      }
    }
  }
  *(void **)(s + 0x610) = NuSplineFind(g_unk00960894->scn140, "extras_cam");
  *(void **)(s + 0x614) = NuSplineFind(g_unk00960894->scn140, "extras");
  NuSpecialFind(g_unk00960894->scn140, s + 0x618, "extras_blank", 1);
}

// FUNCTION: LEGOBATMAN 0x004e62b0
static void FUN_004e62b0(char *s) {
  char name[32];
  i32 i;
  *(i32 *)(s + 0x9ac) = 0;
  for (i = 0; i < CheatSystem->count; i++) {
    if ((CheatSystem->cheats[i].data->flags & 0x2000000) != 0) {
      NuStrCpy((*(ShopListItem **)(s + 0xc8c))[*(i32 *)(s + 0x9ac)].name,
               CheatSystem->cheats[i].name);
      NuSpecialFind(
          g_unk00960894->scn140,
          (*(ShopListItem **)(s + 0xc8c))[*(i32 *)(s + 0x9ac)].special,
          (*(ShopListItem **)(s + 0xc8c))[*(i32 *)(s + 0x9ac)].name, 1);
      (*(ShopListItem **)(s + 0xc8c))[*(i32 *)(s + 0x9ac)].id = (u16)i;
      (*(ShopListItem **)(s + 0xc8c))[*(i32 *)(s + 0x9ac)].type = 5;
      (*(ShopListItem **)(s + 0xc8c))[*(i32 *)(s + 0x9ac)].unlocked = 0;
      if (((u64)1 << (*(i32 *)(s + 0x9ac) % 32)) &
          *(u32 *)(g_unk009c59cc + 0x7ba8 + (*(i32 *)(s + 0x9ac) / 32) * 4)) {
        (*(ShopListItem **)(s + 0xc8c))[*(i32 *)(s + 0x9ac)].unlocked = 1;
        UnlockCheat(i);
        if ((CheatSystem->cheats[i].data->flags & 0x2000000) != 0) {
          Cheat_SetOn(CheatSystem->cheats[i].data, 1, 1);
        }
      }
      (*(ShopListItem **)(s + 0xc8c))[*(i32 *)(s + 0x9ac)].price =
          CheatSystem->cheats[i].price;
      *(i32 *)(s + 0x9ac) = *(i32 *)(s + 0x9ac) + 1;
    }
  }
  for (i = 0; i < *(i32 *)(s + 0x9ac); i++) {
    NuStrCpy(name, (*(ShopListItem **)(s + 0xc8c))[i].name);
    NuStrCat(name, "b");
    NuSpecialFind(g_unk00960894->scn140, s + 0x64c + i * 0xc, name, 1);
  }
  {
    void *scene = (void *)g_unk00960894->scn140;
    char *spl = (char *)NuSplineFind(scene, "extras_spline");
    *(char **)(s + 0x9a0) = spl;
    if (spl != 0) {
      if (*(i16 *)spl != 7) {
        *(char **)(s + 0x9a0) = 0;
      } else {
        f32 *pts = *(f32 **)(spl + 8);
        *(i16 *)(s + 0x9a8) =
            NuAtan2D(pts[0xf] - pts[0], pts[0x11] - pts[2]) - 0x4000;
      }
    }
  }
  *(void **)(s + 0x9a4) = NuSplineFind(g_unk00960894->scn140, "extras_cam");
}

// FUNCTION: LEGOBATMAN 0x004e6610
void FUN_004e6610(char *obj) {
  char *sp = obj + 0x104;
  void *spline;
  for (char c = 'a'; c <= 'z'; c++, sp += 12) {
    char name[16];
    memset(name, 0, sizeof(name));
    NuSPrintf(name, "shop_%c", c);
    if (NuSpecialFind(g_unk00960894->scn140, sp, name, 1)) {
      NuSpecialSetVisibility(sp, 0);
    }
  }
  sp = obj + 0x23c;
  for (char c = '0'; c <= '9'; c++, sp += 12) {
    char name[16];
    memset(name, 0, sizeof(name));
    NuSPrintf(name, "shop_%c", c);
    if (NuSpecialFind(g_unk00960894->scn140, sp, name, 1)) {
      NuSpecialSetVisibility(sp, 0);
    }
  }
  spline = NuSplineFind(g_unk00960894->scn140, "codes_spline");
  *(void **)(obj + 0xfc) = spline;
  if (spline != 0) {
    if (*(i16 *)spline != 6) {
      *(void **)(obj + 0xfc) = 0;
    } else {
      f32 *pts = *(f32 **)((char *)spline + 8);
      *(i16 *)(obj + 0x2b4) =
          NuAtan2D(pts[15] - pts[0], pts[17] - pts[2]) - 0x4000;
    }
  }
  WORLDINFO_s *world = g_unk00960894;
  *(void **)(obj + 0x100) = NuSplineFind(world->scn140, "codes_cam");
}

// FUNCTION: LEGOBATMAN 0x004e6800
void FUN_004e6800(char *obj) {
  char *sp = obj + 0x84;
  for (char c = '0'; c <= '9'; c++, sp += 0xc) {
    char name[16];
    memset(name, 0, sizeof(name));
    NuSPrintf(name, "cutscene_%c", c);
    if (NuSpecialFind(g_unk00960894->scn140, sp, name, 1)) {
      NuSpecialSetVisibility(sp, 0);
    }
  }
}
extern f32 FRAMETIME;
extern f32 HubEpisodeTitleY;
extern f32 HubEpisodeSubtitleY;
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha);

struct Unk004e68c0Shop {
  char pad0[0x1320];
  char *cheat_name;
  f32 cheat_timer;
};

// FUNCTION: LEGOBATMAN 0x004e68c0
static void Unk004e68c0() {
  Unk004e68c0Shop *s = (Unk004e68c0Shop *)((ShopArg *)g_unk00960894)->p;
  if (s != 0 && s->cheat_timer > 0.0f) {
    if (s->cheat_name != 0 && s->cheat_timer < 3.1499998569488525 &&
        NuFmod(s->cheat_timer, 0.35f) < 0.175f) {
      SmartTextEx(s->cheat_name, 0.0f,
                  (f32)((HubEpisodeTitleY + HubEpisodeSubtitleY) * 0.5), 1.0f,
                  0.8f, 0.8f, 0.8f, 0, 0, 255, 0, 1.7f, 1, 0, 0, 128);
    }
    s->cheat_timer -= FRAMETIME;
  }
}

extern "C" void FUN_00691d20(void *m, void *s);
int NuSpecialExistsFn(void *sp);
int NuSpecialDrawAt(void *sp, void *mtx);

struct V3 {
  f32 x, y, z;
};

extern "C" i32 CollectIDUnlocked(i32 id);
extern "C" void NuMtxSetScale(void *m, void *s);
extern "C" void NuMtxTranslate(void *m, void *v);
extern "C" i32 NuSpecialDrawAtAlpha(void *sp, void *m, f32 alpha);
extern f32 g_unk00a96020;
// GLOBAL: LEGOBATMAN 0x00acb81c
extern char *CDataList;
extern char *WORLD;

// FUNCTION: LEGOBATMAN 0x004e6a00
static void FUN_004e6a00(char *item, f32 *pos, f32 scale, f32 ypush, u16 xrot,
                         u16 yrot, u16 zrot) {
  char *s = *(char **)(WORLD + 0x53b0);
  if (s != 0) {
    pos[2] = (f32)(pos[2] + (f64)0.4f);
    if (*(i32 *)(s + 0x63c) > 0) {
      if (NuSpecialExistsFn(s + 0xc) != 0) {
        i32 id;
        i32 unavail;
        f32 alpha;
        f32 sc[3];
        f32 m[16];
        i32 icon;
        if (item == s + 0xa30) {
          item = *(char **)(s + 0xc7c) -
                 (i32)(NuFmod(g_unk00a96020,
                              (f32)(*(i32 *)(s + 0x63c) * (f64)0.2f)) /
                       (f64)-0.2f) *
                     0x74;
        }
        id = *(u16 *)(item + 0x60);
        unavail = 1;
        if (CollectIDUnlocked(id) != 0 && item[0x63] == 1) {
          unavail = 0;
        }
        alpha = CollectIDUnlocked(id) != 0 ? 1.0f : 0.5f;
        sc[0] = sc[1] = sc[2] = (f32)(scale * 3.0);
        NuMtxSetScale(m, sc);
        pos[0] = (f32)(pos[0] - (f64)0.02f);
        pos[2] = (f32)(pos[2] - (f64)0.4f);
        NuMtxTranslate(m, pos);
        m[13] = m[13] + ypush;
        NuSpecialDrawAtAlpha(s + 0xc, m, 1.0f);
        sc[0] = sc[1] = sc[2] = scale;
        NuMtxSetScale(m, sc);
        NuMtxRotateXInline(m, xrot);
        NuMtxRotateYInline(m, yrot);
        NuMtxRotateZInline(m, zrot);
        pos[0] = (f32)(pos[0] + (f64)0.02f);
        NuMtxTranslate(m, pos);
        m[13] = m[13] + ypush;
        icon = *(i16 *)(CDataList + id * 0x48 + 0x16);
        if (icon != -1) {
          if (unavail != 0) {
            icon = icon + 1;
          }
          if (((char *)((WORLDINFO_s *)WORLD)->lev_objs)[icon * 16 + 0xe]) {
            NuSpecialDrawAtAlpha(
                (char *)((WORLDINFO_s *)WORLD)->lev_objs + icon * 16, m, alpha);
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004e6c90
static void FUN_004e6c90(void *sp, f32 *pos, f32 scale, f32 ypush, u16 xrot,
                         u16 yrot, u16 zrot, f32 extra) {
  f32 s[3];
  i32 r[3];
  f32 m[16];
  if (pos != 0 && NuSpecialExistsFn(sp) != 0) {
    r[0] = xrot;
    r[1] = yrot;
    r[2] = zrot;
    FUN_00691d10((i32)m, r);
    s[0] = s[1] = s[2] = scale;
    if (extra != 0.0f) {
      s[0] = extra + scale;
    }
    FUN_00691d20(m, s);
    *(V3 *)(m + 12) = *(V3 *)pos;
    m[13] = m[13] + ypush;
    NuSpecialDrawAt(sp, m);
  }
}
// FUNCTION: LEGOBATMAN 0x004e6d80
static void Shop_DrawItem(char *item, f32 *pos, f32 scale, f32 alpha,
                          i32 opaque, f32 ypush, u16 xrot, u16 yrot, u16 zrot) {
  f32 s[3];
  i32 r[3];
  f32 m[16];
  if (item != 0 && pos != 0 && NuSpecialExistsFn(item + 0x68) != 0) {
    r[0] = xrot;
    r[1] = yrot;
    r[2] = zrot;
    FUN_00691d10((i32)m, r);
    s[0] = s[1] = s[2] = scale;
    FUN_00691d20(m, s);
    *(V3 *)(m + 12) = *(V3 *)pos;
    m[13] = m[13] + ypush;
    if (opaque != 0) {
      NuSpecialDrawAt(item + 0x68, m);
    } else {
      NuSpecialDrawAtAlpha(item + 0x68, m, alpha);
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00943e7c
extern f32 g_unk00943e7c;
// GLOBAL: LEGOBATMAN 0x00943e80
extern f32 g_unk00943e80;
// GLOBAL: LEGOBATMAN 0x00943e84
extern f32 g_unk00943e84;
// GLOBAL: LEGOBATMAN 0x009ccd98
extern f32 g_unk009ccd98;

// FUNCTION: LEGOBATMAN 0x004e6e80
void FUN_004e6e80(char *s) {
  Shop_DrawItem(s + 0x9bc, (f32 *)(s + 0xfc0), *(f32 *)(s + 0x10f4), 1.0f, 1,
                *(f32 *)(s + 0x10ac) + g_unk00943e84, 0, *(u16 *)(s + 0x13f4),
                0);
  FUN_004e6a00(s + 0xa30, (f32 *)(s + 0xfcc), *(f32 *)(s + 0x10f8),
               *(f32 *)(s + 0x10b0) + g_unk009ccd98, 0, *(u16 *)(s + 0x13f4),
               0);
  Shop_DrawItem(s + 0xaa4, (f32 *)(s + 0xfd8), *(f32 *)(s + 0x10fc), 1.0f, 1,
                *(f32 *)(s + 0x10b4) + g_unk00943e80, 0, *(u16 *)(s + 0x13f4),
                0);
  FUN_004e6c90(s + 0x54, (f32 *)(s + 0xfe4), *(f32 *)(s + 0x1100),
               *(f32 *)(s + 0x10b8) + g_unk00943e7c, 0, *(u16 *)(s + 0x13f4), 0,
               0.0f);
  Shop_DrawItem(s + 0xb18, (f32 *)(s + 0xfe4), *(f32 *)(s + 0x1100), 1.0f, 0,
                *(f32 *)(s + 0x10b8) + g_unk00943e7c, 0, *(u16 *)(s + 0x13f4),
                0);
  Shop_DrawItem(s + 0xb8c, (f32 *)(s + 0xff0), *(f32 *)(s + 0x1104), 1.0f, 1,
                *(f32 *)(s + 0x10bc), 0, *(u16 *)(s + 0x13f4), 0);
}

struct Unk5d51e0Hint;
void FUN_005d50f0(i16 id, f32 duration, f32 repeat);
void FUN_005d51e0(Unk5d51e0Hint *h, i32 force, i32 arg3);
extern f32 g_unk00943cd8;
extern f32 g_unk00ac6f34;
extern f32 g_unk00ac6f38;
// GLOBAL: LEGOBATMAN 0x00ac6f24
extern Unk5d51e0Hint *g_unk00ac6f24;

// STUB: LEGOBATMAN 0x004e8190
i32 BuyShopItem(char *shop, ShopListItem *items, i32 index, i32 charge) {
  u32 *bits = NULL;
  u8 *type = &items[index].type;
  if (*type == 0) {
    bits = (u32 *)(g_unk009c59cc + 0x7b80);
  } else if (*type == 1) {
    bits = (u32 *)(g_unk009c59cc + 0x7b88);
  } else if (*type == 2) {
    bits = (u32 *)(g_unk009c59cc + 0x7b98);
    if ((CheatSystem->cheats[(*(ShopListItem **)(shop + 0xc74))[index].id]
             .data->flags &
         0x4000000) != 0) {
      Cheat_SetOn(
          CheatSystem->cheats[(*(ShopListItem **)(shop + 0xc74))[index].id]
              .data,
          1, 1);
    }
  } else if (*type == 4) {
    PlaySfx("MenuSelect", 0);
    return 1;
  } else if (*type == 5) {
    bits = (u32 *)(g_unk009c59cc + 0x7ba8);
    Cheat_SetOn(
        CheatSystem->cheats[(*(ShopListItem **)(shop + 0xc8c))[index].id].data,
        1, 1);
  }
  if (bits != NULL) {
    bits[index / 32] |= (u32)((u64)1 << (index % 32));
  }
  if (charge != 0) {
    *(u32 *)(g_unk009c59cc + 0x7bd0) -= items[index].price;
  }
  *(f32 *)(shop + 0x13f0) = g_unk00943cd8;
  items[index].unlocked = 1;
  if (*type == 0) {
    g_unk00ac6f34 = 0.0f;
    g_unk00ac6f38 = 0.0f;
    FUN_005d50f0(
        g_unk009ccd18
            [(*(ShopListItem **)(shop + 0xc80))[*(i32 *)(shop + 0x1344)].id]
                .id,
        6.0f, 2.0f);
    FUN_005d51e0(g_unk00ac6f24, 1, 1);
  }
  if (charge != 0) {
    PlaySfx("Shop_BuyCheat", 0);
    GameCam_HitJudder();
    NewRumbleAllPlayers(0.0f, 0.0f, 2, 1);
  }
  return 1;
}

struct Unk4e70a0V3 {
  u32 x, y, z;
};
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

extern "C" u32 CRC_ProcessStringIgnoreCase(const char *str);
i32 CutScenePlayer_GetId_0061d740(void);
void *CutScenePlayer_Active_0061d730(void);
extern "C" i32 Collection_Got(i32 id);
extern "C" void *__cdecl memset(void *p, int c, size_t n);
extern char **TTab;
extern char **g_unk00960af4;
// GLOBAL: LEGOBATMAN 0x00a958ac
extern void *g_unk00a958ac;
// GLOBAL: LEGOBATMAN 0x009c59cc
extern char *g_unk009c59cc;
// GLOBAL: LEGOBATMAN 0x00acb81c
extern char *g_unk00acb81c;
extern i32 g_unk00acb6c0;
// GLOBAL: LEGOBATMAN 0x009ccbd4
extern i32 g_unk009ccbd4;
// GLOBAL: LEGOBATMAN 0x009ccbdc
extern f32 g_unk009ccbdc;
// GLOBAL: LEGOBATMAN 0x009ccc14
extern f32 g_unk009ccc14;
// GLOBAL: LEGOBATMAN 0x009cccfc
extern f32 g_unk009cccfc;
// GLOBAL: LEGOBATMAN 0x009ccd0c
extern f32 g_unk009ccd0c;
// GLOBAL: LEGOBATMAN 0x009ccc04
extern f32 g_unk009ccc04;
// GLOBAL: LEGOBATMAN 0x009ccbd0
extern f32 g_unk009ccbd0;
// GLOBAL: LEGOBATMAN 0x009ccc30
static i32 g_unk009ccc30 = 0;
// GLOBAL: LEGOBATMAN 0x008510bc
extern f32 g_unk008510bc;
// GLOBAL: LEGOBATMAN 0x00851104
extern f32 g_unk00851104;
// GLOBAL: LEGOBATMAN 0x0085d17c
extern f32 g_unk0085d17c;
// GLOBAL: LEGOBATMAN 0x00851488
extern f32 g_unk00851488;
// GLOBAL: LEGOBATMAN 0x00851b14
extern f32 g_unk00851b14;
extern i32 g_unk009ccca0;
extern i32 g_unk00943cd4;
extern i32 g_unk009ccce8;
extern Unk004e59a0Ent *g_unk009ccd18;
extern f32 g_unk00943ce0;

static void Unk4e70a0Ring(char *s, i32 ids, i32 pos, i32 n, i32 src) {
  i32 i;
  for (i = 0; i < 7; i++) {
    *(i32 *)(s + ids + i * 4) = (n + i - 3) % n;
    *(Unk4e70a0V3 *)(s + pos + i * 12) = *(Unk4e70a0V3 *)(s + src + i * 12);
  }
}

// STUB: LEGOBATMAN 0x004e70a0
void FUN_004e70a0(char *world) {
  char *s = *(char **)(world + 0x53b0);
  char *items;
  i32 code_count = 0;
  i32 i;
  u32 *codes;
  if (s == 0) {
    memset(*(void **)(world + 0x53c4), 0, 0x7e18);
    s = (char *)GameBufferAlloc((variptr_u *)(world + 0x104),
                                (variptr_u *)(world + 0x108), 0x1404);
    *(char **)(world + 0x53b0) = s;
    memset(s, 0, 0x1404);
    *(void **)(s + 0xc80) = GameBufferAlloc(
        (variptr_u *)(world + 0x104), (variptr_u *)(world + 0x108), 0x1d00);
    *(void **)(s + 0xc7c) = GameBufferAlloc(
        (variptr_u *)(world + 0x104), (variptr_u *)(world + 0x108), 0x3a00);
    *(void **)(s + 0xc74) = GameBufferAlloc(
        (variptr_u *)(world + 0x104), (variptr_u *)(world + 0x108), 0x202c);
    *(void **)(s + 0xc78) = GameBufferAlloc((variptr_u *)(world + 0x104),
                                            (variptr_u *)(world + 0x108), 0x8e);
    *(void **)(s + 0xc84) = GameBufferAlloc(
        (variptr_u *)(world + 0x104), (variptr_u *)(world + 0x108), 0x658);
    *(void **)(s + 0xc88) = GameBufferAlloc(
        (variptr_u *)(world + 0x104), (variptr_u *)(world + 0x108), 0x3a00);
    *(void **)(s + 0xc8c) = GameBufferAlloc(
        (variptr_u *)(world + 0x104), (variptr_u *)(world + 0x108), 0x1d00);
  }
  NuStrCpy(s + 0x9bc, "Hint");
  s[0xa1e] = 0;
  NuStrCpy(s + 0x9fc, "info");
  NuSpecialFind(g_unk00a958ac, s + 0xa24, "info", 1);
  s[0xa92] = 1;
  s[0xa30] = 0;
  s[0xa70] = 0;
  *(i32 *)(s + 0xa98) = 0;
  *(i32 *)(s + 0xa9c) = 0;
  *(i32 *)(s + 0xaa0) = 0;
  NuStrCpy(s + 0xaa4, "Extra");
  s[0xb06] = 2;
  NuStrCpy(s + 0xae4, "tool_box");
  NuSpecialFind(*(void **)(world + 0x140), s + 0xb0c, "tool_box", 1);
  NuStrCpy(s + 0xb18, "Code");
  s[0xb7a] = 3;
  NuStrCpy(s + 0xb58, "shop_question");
  NuSpecialFind(*(void **)(world + 0x140), s + 0xb80, "shop_question", 1);
  NuStrCpy(s + 0xb8c, "Cut Scenes");
  s[0xbee] = 4;
  NuStrCpy(s + 0xbcc, "FMV");
  NuSpecialFind(*(void **)(world + 0x140), s + 0xbf4, "fmv", 1);
  NuStrCpy(s + 0xc00, "Suit Upgrades");
  s[0xc62] = 5;
  NuStrCpy(s + 0xc40, "tool_box");
  NuSpecialFind(*(void **)(world + 0x140), s + 0xc68, "tool_box", 1);
  *(i32 *)(s + 0x13f8) = 0;
  *(i32 *)(s + 0x13fc) = 0;
  *(i32 *)(s + 0x1400) = 0;
  codes = (u32 *)(s + 0xca0);
  memset(codes, 0, 0x31c);
  *(i32 *)(s + 0x63c) = 0;
  {
    i32 off = 0;
    for (i = 0; i < (i32)g_unk009c58f2; i++, off += 0x1c) {
      char *e;
      if (off >= 0xe00) {
        break;
      }
      e = (char *)g_unk009c58ec + off;
      if (e != 0) {
        i32 id = *(i16 *)e;
        i32 n = *(i32 *)(s + 0x63c);
        items = *(char **)(s + 0xc7c);
        items[n * 0x74 + 0x62] = 1;
        items[*(i32 *)(s + 0x63c) * 0x74 + 0x63] = 0;
        n = *(i32 *)(s + 0x63c);
        if (((u64)1 << (n % 32)) &
            (u64) * (u32 *)(g_unk009c59cc + (n / 32) * 4 + 0x7b88)) {
          (*(char **)(s + 0xc7c))[n * 0x74 + 0x63] = 1;
        } else if (Collection_Got(id) != 0) {
          (*(char **)(s + 0xc7c))[*(i32 *)(s + 0x63c) * 0x74 + 0x63] = 1;
          n = *(i32 *)(s + 0x63c);
          *(u32 *)(g_unk009c59cc + (n / 32) * 4 + 0x7b88) |=
              (u32)((u64)1 << (n % 32));
        }
        {
          char *ent = g_unk00acb81c + id * 0x48;
          char *dst = *(char **)(s + 0xc7c) + *(i32 *)(s + 0x63c) * 0x74;
          if (*(i32 *)ent != -1) {
            NuStrCpy(dst, TTab[*(i32 *)ent]);
          } else {
            NuStrCpy(dst, ent + 0xc);
          }
        }
        {
          i32 *z = (i32 *)(*(char **)(s + 0xc7c) + *(i32 *)(s + 0x63c) * 0x74 +
                           0x68);
          z[0] = 0;
          z[1] = 0;
          z[2] = 0;
        }
        if (code_count < 199) {
          *codes = CRC_ProcessStringIgnoreCase(e + 0xc);
          code_count++;
          codes++;
        }
        *(i32 *)(s + 0x63c) += 1;
      }
    }
  }
  FUN_004e5d80((ShopObj *)s);
  {
    char *sp = (char *)NuSplineFind(*(void **)(world + 0x140), "characters");
    *(void **)(s + 0x62c) = sp;
    if (sp != 0) {
      if (*(i16 *)sp != 7) {
        *(void **)(s + 0x62c) = 0;
      } else {
        f32 *pts = *(f32 **)(sp + 8);
        f32 dy = pts[0x11] - pts[2];
        f32 dx = pts[0xf] - pts[0];
        *(i16 *)(s + 0x638) = (i16)(NuAtan2D(dx, dy) - 0x4000);
      }
    }
  }
  *(void **)(s + 0x630) = NuSplineFind(*(void **)(world + 0x140), "char_cam");
  *(void **)(s + 0x634) = NuSplineFind(*(void **)(world + 0x140), "characters");
  Shop_Init(*(char **)(world + 0x53b0));
  *(i32 *)(s + 0x13f8) = code_count;
  for (i = 0; i < *(i32 *)(s + 0x628); i++) {
    if (code_count < 199) {
      u16 id = *(u16 *)(*(char **)(s + 0xc74) + i * 0x74 + 0x60);
      *codes = CRC_ProcessStringIgnoreCase(*g_unk00960af4 + id * 28 + 8);
      code_count++;
      codes++;
    }
  }
  *(i32 *)(s + 0x13fc) = code_count;
  NuSpecialFind(*(void **)(world + 0x140), s + 0xc, "library_icon", 1);
  NuSpecialFind(*(void **)(world + 0x140), s + 0x18, "info_blank", 1);
  NuSpecialFind(*(void **)(world + 0x140), s + 0x24, "fmv_blank", 1);
  NuSpecialFind(*(void **)(world + 0x140), s + 0x3c, "shop_film1", 1);
  NuSpecialFind(*(void **)(world + 0x140), s + 0x30, "shop_film1b", 1);
  NuSpecialFind(*(void **)(world + 0x140), s + 0x48, "tool_blank", 1);
  NuSpecialFind(*(void **)(world + 0x140), s + 0x54, "code_blank", 1);
  NuSpecialFind(g_unk00a958ac, s + 0x60, "question_icon", 1);
  NuSpecialFind(*(void **)(world + 0x140), s + 0x6c, "shop_upArrow", 1);
  NuSpecialFind(*(void **)(world + 0x140), s + 0x78, "cutscene_base", 1);
  FUN_004e6800(*(char **)(world + 0x53b0));
  FUN_004e62b0(*(char **)(world + 0x53b0));
  for (i = 0; i < *(i32 *)(s + 0x9ac); i++) {
    if (code_count < 199) {
      u16 id = *(u16 *)(*(char **)(s + 0xc8c) + i * 0x74 + 0x60);
      *codes = CRC_ProcessStringIgnoreCase(*g_unk00960af4 + id * 28 + 8);
      code_count++;
      codes++;
    }
  }
  *(i32 *)(s + 0x1400) = code_count;
  FUN_004e6610(*(char **)(world + 0x53b0));
  for (i = 0; i < g_unk009ccca0; i++) {
    char *it;
    char *src;
    i32 *d;
    (*(char **)(s + 0xc80))[i * 0x74 + 0x62] = 0;
    *(u16 *)(*(char **)(s + 0xc80) + i * 0x74 + 0x60) = (u16)i;
    *(i32 *)(*(char **)(s + 0xc80) + i * 0x74 + 0x64) =
        *(i32 *)((char *)g_unk009ccd18 + i * 12 + 8);
    (*(char **)(s + 0xc80))[i * 0x74 + 0x63] = 0;
    if (((u64)1 << (i % 32)) &
        (u64) * (u32 *)(g_unk009c59cc + (i / 32) * 4 + 0x7b80)) {
      (*(char **)(s + 0xc80))[i * 0x74 + 0x63] = 1;
    }
    it = *(char **)(s + 0xc80) + i * 0x74;
    if (*(i32 *)(it + 0x64) == 0) {
      it[0x63] = 1;
    }
    src = s + 0x104 + i * 12;
    d = (i32 *)(*(char **)(s + 0xc80) + i * 0x74 + 0x68);
    d[0] = *(i32 *)src;
    d[1] = *(i32 *)(src + 4);
    d[2] = *(i32 *)(src + 8);
  }
  {
    char *sp = (char *)NuSplineFind(*(void **)(world + 0x140), "shop_cam");
    *(void **)(s + 0x9b0) = sp;
    if (sp != 0) {
      *(void **)(s + 0x9b4) = *(char **)(sp + 8);
      *(char **)(s + 0x9b8) = *(char **)(sp + 8) + 0xc;
    } else {
      *(i32 *)(s + 0x9b4) = 0;
      *(i32 *)(s + 0x9b8) = 0;
    }
  }
  FUN_004e5b70("shop_cam1");
  if (*(i32 *)(s + 0x63c) > 0) {
    char *pts = *(char **)(s + 0x62c);
    for (i = 0; i < 7; i++) {
      i32 n = *(i32 *)(s + 0x63c);
      *(i32 *)(s + 0x1354 + i * 4) = (i + n - 3) % n;
      if (pts != 0) {
        *(Unk4e70a0V3 *)(s + 0x1178 + i * 12) =
            *(Unk4e70a0V3 *)(*(char **)(pts + 8) + i * 12);
      } else {
        *(Unk4e70a0V3 *)(s + 0x1178 + i * 12) =
            *(Unk4e70a0V3 *)(s + 0x1008 + i * 12);
      }
    }
  }
  if (g_unk009ccca0 > 0) {
    Unk4e70a0Ring(s, 0x1338, 0x1124, g_unk009ccca0, 0x1008);
  }
  if (*(i32 *)(s + 0x628) > 0) {
    Unk4e70a0Ring(s, 0x1370, 0x11cc, *(i32 *)(s + 0x628), 0x1008);
  }
  for (i = 0; i < 7; i++) {
    *(i32 *)(s + 0x138c + i * 4) = (i + 11) % 14;
    *(Unk4e70a0V3 *)(s + 0x1220 + i * 12) =
        *(Unk4e70a0V3 *)(s + 0x1008 + i * 12);
  }
  g_unk00943cd4 = CutScenePlayer_GetId_0061d740();
  for (i = 0; i < g_unk00943cd4; i++) {
    i32 off = i * 0x74;
    char *c;
    if (off >= 0x3a00) {
      break;
    }
    c = *(char **)(s + 0xc88);
    c[off + 0x62] = 4;
    *(u16 *)(*(char **)(s + 0xc88) + off + 0x60) = (u16)i;
    *(i32 *)(*(char **)(s + 0xc88) + off + 0x64) = 0;
    *(Unk4e70a0V3 *)(*(char **)(s + 0xc88) + off + 0x68) =
        *(Unk4e70a0V3 *)(s + 0xbf4);
    (*(char **)(s + 0xc88))[off + 0x63] = 0;
  }
  *(void **)(s + 0x644) = NuSplineFind(*(void **)(world + 0x140), "cut_cam");
  *(void **)(s + 0x640) = NuSplineFind(*(void **)(world + 0x140), "cut_cam");
  if (g_unk00acb6c0 == 0 && g_unk00943cd4 > 0) {
    Unk4e70a0Ring(s, 0x13a8, 0x1274, g_unk00943cd4, 0x1008);
  }
  if (*(i32 *)(s + 0x9ac) > 0) {
    Unk4e70a0Ring(s, 0x13c4, 0x12c8, *(i32 *)(s + 0x9ac), 0x1008);
  }
  g_unk009ccbd4 = 0;
  g_unk009ccbdc = g_unk008510bc;
  g_unk009ccc14 = 1.0f;
  g_unk009cccfc = g_unk00851104;
  g_unk009ccce8 = g_unk00acb6c0 != 0 ? g_unk009ccc30 : 0;
  g_unk009ccd0c = g_unk00851104;
  g_unk009ccc04 = 1.0f;
  g_unk009ccbd0 = 1.0f;
  {
    f32 *n = &g_unk00943ce0;
    *(f32 *)(s + 0x10c4) = n[0];
    *(f32 *)(s + 0x10c8) = n[2];
    *(f32 *)(s + 0x10cc) = n[1];
    *(f32 *)(s + 0x10d0) = 1.0f;
    *(f32 *)(s + 0x10d4) = n[4];
    *(f32 *)(s + 0x10d8) = n[5];
    *(f32 *)(s + 0x10dc) = n[0] * n[6];
    *(f32 *)(s + 0x10e0) = n[2] * n[7];
    *(f32 *)(s + 0x10e4) = n[1] * n[8];
    *(f32 *)(s + 0x10e8) = 1.0f;
    *(f32 *)(s + 0x10ec) = n[4] * n[10];
    *(f32 *)(s + 0x10f0) = n[5] * n[11];
    *(f32 *)(s + 0x107c) = n[12];
    *(f32 *)(s + 0x1080) = n[13];
    *(f32 *)(s + 0x1084) = n[14];
    *(f32 *)(s + 0x1088) = n[15];
    *(f32 *)(s + 0x108c) = n[17];
    *(f32 *)(s + 0x1090) = n[18];
    *(f32 *)(s + 0x1094) = 0.0f;
    *(f32 *)(s + 0x1098) = 0.0f;
    *(f32 *)(s + 0x109c) = g_unk0085d17c;
    *(f32 *)(s + 0x10a8) = g_unk0085d17c;
    *(f32 *)(s + 0x10a0) = 0.0f;
    *(f32 *)(s + 0x10a4) = 0.0f;
    for (i = 0; i < 6; i++) {
      *(f32 *)(s + 0x10f4 + i * 4) = *(f32 *)(s + 0x10c4 + i * 4);
      *(f32 *)(s + 0x10ac + i * 4) = *(f32 *)(s + 0x1094 + i * 4);
    }
    *(f32 *)(s + 0x105c) = n[19];
    *(f32 *)(s + 0x1060) = n[20];
  }
  *(f32 *)(s + 0x1068) = g_unk00851488;
  *(f32 *)(s + 0x106c) = g_unk00851b14;
  *(f32 *)(s + 0x1070) = g_unk00851b14;
  *(f32 *)(s + 0x1078) = g_unk00851b14;
  *(f32 *)(s + 0x1074) = g_unk00851b14;
  *(i32 *)(s + 0x110c) = 0;
  *(i32 *)(s + 0x1110) = 0;
  *(i32 *)(s + 0x1114) = 0;
  *(i32 *)(s + 0x1118) = 0;
  *(i32 *)(s + 0x111c) = 0;
  *(i32 *)(s + 0x1120) = 0;
  *(void **)(s + 0x131c) = CutScenePlayer_Active_0061d730();
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_shop_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_shop_unk(f32 *v, f32 a, i32 i) {
  NuMtxRotateYInline(v + 16, i);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_004e5660(f32 *v, i32 i) {
  NuMtxRotateXInline(v + 16, i);
  NuMtxRotateZInline(v + 16, i);
}

extern i32 g_unk009ccca0;
extern i32 g_unk00943cd4;

extern i32 g_unk009ccce8;

// FUNCTION: LEGOBATMAN 0x004e8160
static __declspec(noinline) i32 FUN_004e8160(ShopListItem *items, i32 index) {
  return *(u32 *)(g_unk009c59cc + 0x7bd0) >= items[index].price;
}

// Keeps FUN_004e8160 alive and static until its caller is in this file.
i32 Unk_InlineUser_004e8160(ShopListItem *items, i32 index) {
  return FUN_004e8160(items, index);
}

struct Unk4e83f0Obj {
  char pad0[0x60];
  u16 f60;
};
extern "C" i32 FUN_005d5150(void *p);

// FUNCTION: LEGOBATMAN 0x004e83f0
static __declspec(noinline) i32 FUN_004e83f0(Unk4e83f0Obj *o) {
  void *e = g_unk009ccd18 ? &g_unk009ccd18[o->f60] : 0;
  if (e == 0) {
    return 1;
  }
  return FUN_005d5150(e);
}

extern "C" void FUN_004e8190(char *shop, char *items, i32 idx, i32 flag);
extern "C" void FUN_005bde60(i32 pts);
extern "C" i32 FUN_006409e0(i32 id);
extern "C" i32 FUN_0061d770(i32 index);
i32 FUN_0061d8d0(i32 index);
extern "C" i32 thunk_FUN_00499cf0(void *world);
typedef int (*Unk4ecaa0Fn)(int);
static Unk4ecaa0Fn g_unk009ccc38 = 0;
extern Unk4ecaa0Fn g_unk009ccd00[];
static int g_unk009ccc90 = 0;
extern void (*g_unk009ccc18[])();
static int g_unk009ccca4 = 0;
static void (*g_unk009ccc88)() = 0;
extern i32 g_unk009ccd14;
extern "C" i32 Collection_Got(i32 id);
extern "C" i32 CheatUnlocked(i32 cheat);
extern "C" void GameAudio_PlaySfx(i32 id, void *pos, i32 a, i32 b);
extern const f32 g_unk008510f4;
extern f32 g_unk009cca78, g_unk009ccc28;
extern i32 g_unk00acb820, g_unk00acb6c0, g_unk009c96e4;
extern i32 g_unk00ab08d0, g_unk00ab08f8;
extern u32 g_unk00acb6f0[3], g_unk00acb700[3], g_unk00943dd0[3];
extern char *g_unk00ab3960, *g_unk00ab3964;
static i32 g_unk009ccc94[3] = {0}, g_unk009ccc3c[3] = {0};
static i32 g_unk009ccc34 = 0, g_unk009ccd10 = 0, g_unk009ccc0c = 0,
           g_unk009ccc24 = 0, g_unk009ccc8c = 0;

// STUB: LEGOBATMAN 0x004e8430
i32 SelectSubItem(char *shop, char *items, i32 idx) {
  char *world = (char *)WorldInfo_CurrentlyActive();
  char *it = items + idx * 0x74;
  u16 id;
  switch (*(u8 *)(it + 0x62)) {
  case 0:
    id = *(u16 *)(it + 0x60);
    if (it[0x63] == 1 || *(u32 *)(it + 0x64) == 0) {
      return 1;
    }
    if (FUN_004e83f0((Unk4e83f0Obj *)it) == 0) {
      GameAudio_PlaySfx(0x45, 0, 0, 0);
      g_unk009ccc28 = g_unk008510f4;
      return 0;
    }
    if (*(u32 *)(it + 0x64) <= *(u32 *)(g_unk009c59cc + 0x7bd0)) {
      char t = *((char *)g_unk009ccd18 + 2 + id * 0xc);
      if (t != 0 && t != 3 && t != 4) {
        FUN_005bde60(g_unk00ab08fc);
      }
      FUN_004e8190(shop, items, idx, 1);
      return 1;
    }
    break;
  case 1:
    if (it[0x63] == 1) {
      return 0;
    }
    id = *(u16 *)(it + 0x60);
    if (id >= g_unk00acb820 || Collection_Got(id) != 0) {
      return 0;
    }
    if (CollectIDUnlocked(id) == 0) {
      GameAudio_PlaySfx(0x45, 0, 0, 0);
      g_unk009ccc28 = g_unk008510f4;
      return 0;
    }
    if (*(u32 *)(it + 0x64) <= *(u32 *)(g_unk009c59cc + 0x7bd0)) {
      if (FUN_006409e0(id) == 0) {
        return 1;
      }
      FUN_005bde60(g_unk00ab08d0);
      FUN_004e8190(shop, items, idx, 1);
      return 1;
    }
    break;
  case 2:
  case 5:
    id = *(u16 *)(it + 0x60);
    if (it[0x63] == 1 || CheatUnlocked(id) != 0) {
      return 0;
    }
    {
      char a = *(*(char **)CheatSystem + 0xf + id * 0x1c);
      if (a != -1 && (g_unk009c59cc[a * 0xc + 0x77df] & 1) == 0) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
        g_unk009ccc28 = g_unk008510f4;
        return 0;
      }
    }
    if (*(u32 *)(it + 0x64) <= *(u32 *)(g_unk009c59cc + 0x7bd0)) {
      UnlockCheat(id);
      FUN_005bde60(g_unk00ab08f8);
      FUN_004e8190(shop, items, idx, 1);
      return 1;
    }
    break;
  case 4: {
    char *p;
    if (FUN_0061d770(idx) == 0) {
      PlaySfx("MenuNoEntry", 0);
      g_unk009ccc28 = g_unk008510f4;
      return 0;
    }
    g_unk00acb6c0 = (thunk_FUN_00499cf0(world) != 0) + 1;
    p = g_unk00ab3960 ? g_unk00ab3960 + 0x5c : (char *)g_unk00943dd0;
    g_unk00acb6f0[0] = ((u32 *)p)[0];
    g_unk00acb6f0[1] = ((u32 *)p)[1];
    g_unk00acb6f0[2] = ((u32 *)p)[2];
    p = g_unk00ab3964 ? g_unk00ab3964 + 0x5c : (char *)g_unk00943dd0;
    g_unk00acb700[0] = ((u32 *)p)[0];
    g_unk00acb700[1] = ((u32 *)p)[1];
    g_unk00acb700[2] = ((u32 *)p)[2];
    g_unk009ccc94[0] = (i32)g_unk009ccc18[0];
    g_unk009ccc3c[0] = (i32)g_unk009ccd00[0];
    g_unk009ccc34 = (i32)g_unk009ccc38;
    g_unk009ccc94[1] = (i32)g_unk009ccc18[1];
    g_unk009ccc3c[1] = (i32)g_unk009ccd00[1];
    g_unk009ccc94[2] = (i32)g_unk009ccc18[2];
    g_unk009ccc3c[2] = (i32)g_unk009ccd00[2];
    g_unk009ccd10 = (i32)g_unk009ccc88;
    g_unk009ccc0c = g_unk009ccc10;
    g_unk009ccc30 = g_unk009ccce8;
    *(i32 *)(shop + 0x13e0) = *(i32 *)(shop + 0x1104);
    g_unk009ccc24 = g_unk009ccc90;
    *(i32 *)(shop + 0x13e4) = *(i32 *)(shop + 0x10bc);
    g_unk009ccc8c = g_unk009ccca4;
    g_unk009ccc38 = 0;
    g_unk009ccc18[0] = 0;
    g_unk009ccd00[0] = 0;
    g_unk009ccc18[1] = 0;
    g_unk009ccd00[1] = 0;
    g_unk009ccc18[2] = 0;
    g_unk009ccd00[2] = 0;
    g_unk009ccc90 = 0;
    g_unk009ccca4 = 0;
    g_unk009ccd14 = 0;
    FUN_004e8190(shop, items, idx, 0);
    *(i32 *)(shop + 0x13f0) = 0;
    if (world != 0 && *(char **)(world + 0x53c4) != 0) {
      char *saved = *(char **)(world + 0x53c4);
      *(i32 *)(saved + 0x7be4) = *(i32 *)(g_unk009c59cc + 0x7be4);
      if (memcmp(saved, g_unk009c59cc, 0x7e18) != 0) {
        g_unk009c96e4 = 1;
      }
      FUN_0061d8d0(idx);
    }
    return 1;
  }
  default:
    return -1;
  }
  g_unk009cca78 = g_unk008510f4;
  return -1;
}

// FUNCTION: LEGOBATMAN 0x004e8a30
i32 GetUnk009ccce8() { return g_unk009ccce8; }

// FUNCTION: LEGOBATMAN 0x004e8a40
extern i32 g_unk009ccbd4;
i32 GetUnk009ccbd4() { return g_unk009ccbd4; }

extern i16 g_unk009cd940, g_unk009cd724, g_unk009cd948, g_unk009cd944,
    g_unk009cd830, g_unk009cd94c, g_unk009cd6c8;
extern char **TTab;

// FUNCTION: LEGOBATMAN 0x004e8a50
char *FUN_004e8a50(i32 n) {
  if (n == 0) {
    return TTab[g_unk009cd940];
  }
  if (n == 1) {
    return TTab[g_unk009cd724];
  }
  if (n == 2) {
    return TTab[g_unk009cd948];
  }
  if (n == 3) {
    return TTab[g_unk009cd944];
  }
  if (n == 4) {
    return TTab[g_unk009cd830];
  }
  if (n == 5) {
    return TTab[g_unk009cd94c];
  }
  return TTab[g_unk009cd6c8];
}

// FUNCTION: LEGOBATMAN 0x004e8b10
void Unk_004e8b10(void) {}

// FUNCTION: LEGOBATMAN 0x004e8b20
extern i32 g_unk009ccca8;
i32 *GetUnk009ccca8Ptr() { return &g_unk009ccca8; }

// FUNCTION: LEGOBATMAN 0x004e8b30
extern i32 g_unk009ccc48;
i32 *GetUnk009ccc48Ptr() { return &g_unk009ccc48; }

// FUNCTION: LEGOBATMAN 0x004e8b40
extern i32 g_unk00943d74;
i32 *GetUnk00943d74Ptr() { return &g_unk00943d74; }

extern void (*g_unk009ccc88)();
extern i32 g_unk009ccd2c;
// FUNCTION: LEGOBATMAN 0x004e8b50
i32 FUN_004e8b50() {
  if (g_unk009ccc88 == Unk004e68c0)
    return g_unk009ccd2c;
  return -1;
}

struct Unk004e8b70Item {
  char pad0[0x60];
  u16 id;
  char pad62[6];
  char name[0xc];
};
struct Unk004e8b70Shop {
  char pad0[0xc74];
  Unk004e8b70Item *items2;
  char padc78[4];
  Unk004e8b70Item *items1;
  Unk004e8b70Item *items0;
  char padc84[4];
  Unk004e8b70Item *items4;
  Unk004e8b70Item *items5;
};

// FUNCTION: LEGOBATMAN 0x004e8b70
i32 FUN_004e8b70(i32 kind, i32 index, char *obj) {
  Unk004e8b70Shop *p = *(Unk004e8b70Shop **)(obj + 0x53b0);
  if (p != 0) {
    switch (kind) {
    case 0:
      return p->items0[index].id;
    case 1:
      return p->items1[index].id;
    case 2:
      return p->items2[index].id;
    case 4:
      return p->items4[index].id;
    case 5:
      return p->items5[index].id;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x004e8c40
char *FUN_004e8c40(i32 kind, i32 index, char *obj) {
  Unk004e8b70Shop *p = *(Unk004e8b70Shop **)(obj + 0x53b0);
  if (p != 0) {
    switch (kind) {
    case 0:
      return p->items0[index].name;
    case 1:
      return p->items1[index].name;
    case 2:
      return p->items2[index].name;
    case 4:
      return p->items4[index].name;
    case 5:
      return p->items5[index].name;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004e8d00
i32 Unk004e8d00(i32 kind, char *obj) {
  char *p = *(char **)(obj + 0x53b0);
  if (p == 0) {
    return 0;
  }
  switch (kind) {
  case 0:
    return g_unk009ccca0;
  case 1:
    return *(i32 *)(p + 0x63c);
  case 2:
    return *(i32 *)(p + 0x628);
  case 4:
    return g_unk00943cd4;
  case 5:
    return *(i32 *)(p + 0x9ac);
  }
  return 0;
}

extern i32 g_unk009ccd48;

// FUNCTION: LEGOBATMAN 0x004e8d80
i32 GetUnk009ccd48() { return g_unk009ccd48; }

extern i32 g_unk009ccd14;

typedef int (*Unk4ecaa0Fn)(int);
extern Unk4ecaa0Fn g_unk009ccc38;
extern Unk4ecaa0Fn g_unk009ccd00[];
extern int g_unk009ccc90;
extern void (*g_unk009ccc18[])();
extern int g_unk009ccca4;

extern i32 g_unk009ccd14, g_unk009ccd2c;
f32 SeekLinearF(f32 current, f32 target, f32 step);

extern i32 g_unk009ccce8, g_unk009ccd30, g_unk009ccd34, g_unk009ccd38;
extern f32 g_unk009ccbe4;
extern char g_str00859e14[];
i32 SelectSubItem(void *shop, i32 a, i32 b);

extern char *WORLD;
extern "C" i32 FUN_0061d770(i32 index);
extern "C" i32 CollectIDUnlocked(i32 id);
extern "C" i32 Collection_Got(i32 id);

struct Unk004e8d90Item {
  char pad0[0x60];
  u16 id;
  u8 type;
  u8 unlocked;
  i32 price;
  char pad68[0xc];
};
struct Unk004e8d90Shop {
  char pad0[0xc74];
  Unk004e8d90Item *i74;
  i32 pad78;
  Unk004e8d90Item *i7c;
  Unk004e8d90Item *i80;
  i32 pad84;
  Unk004e8d90Item *i88;
  Unk004e8d90Item *i8c;
  char pad90[0x131c - 0xc90];
  i32 f131c;
  char pad1320[0x1344 - 0x1320];
  i32 f1344;
  char pad1348[0x13d0 - 0x1348];
  i32 f13d0;
};

// FUNCTION: LEGOBATMAN 0x004e8d90
i32 FUN_004e8d90(i32 kind, i32 idx) {
  Unk004e8d90Shop *p;
  i32 r = 0;
  if (WORLD == 0) {
    return -1;
  }
  p = *(Unk004e8d90Shop **)(WORLD + 0x53b0);
  if (p == 0) {
    return -1;
  }
  switch (kind) {
  case 0:
    if (p->i80[idx].unlocked == 1) {
      r = 0;
    } else {
      r = p->i80[idx].price;
    }
    if (!FUN_004e83f0((Unk4e83f0Obj *)&p->i80[idx])) {
      r = -1;
    }
    break;
  case 1:
    if (p->i7c[idx].unlocked != 1 && !Collection_Got(p->i7c[idx].id)) {
      r = p->i7c[idx].price;
    } else {
      r = 0;
    }
    if (!CollectIDUnlocked(p->i7c[idx].id)) {
      r = -1;
    }
    break;
  case 2:
    if (p->i74[idx].unlocked == 1) {
      r = 0;
    } else {
      r = p->i74[idx].price;
    }
    {
      u32 id = p->i74[idx].id;
      char c = *(char *)(*(char **)CheatSystem + id * 28 + 0xf);
      if (c != (char)-1 && !(*(u8 *)(g_unk009c59cc + c * 12 + 0x77df) & 1)) {
        r = -1;
      }
    }
    break;
  case 4:
    r = FUN_0061d770(p->i88[idx].id) ? 0 : -1;
    break;
  case 5:
    if (p->i8c[idx].unlocked == 1) {
      r = 0;
    } else {
      r = p->i8c[idx].price;
    }
    {
      u32 id = p->i8c[idx].id;
      char c = *(char *)(*(char **)CheatSystem + id * 28 + 0xf);
      if (c != (char)-1 && !(*(u8 *)(g_unk009c59cc + c * 12 + 0x77df) & 1)) {
        r = -1;
      }
    }
    break;
  }
  return r;
}

// GLOBAL: LEGOBATMAN 0x009ccbd8
static i32 g_unk009ccbd8;
// GLOBAL: LEGOBATMAN 0x009ccbd0
extern f32 g_unk009ccbd0;
// GLOBAL: LEGOBATMAN 0x009ccbe8
extern f32 g_unk009ccbe8;
// GLOBAL: LEGOBATMAN 0x009ccbec
extern f32 g_unk009ccbec;
// GLOBAL: LEGOBATMAN 0x009ccbf0
extern f32 g_unk009ccbf0;
// GLOBAL: LEGOBATMAN 0x009ccbf8
extern f32 g_unk009ccbf8;
// GLOBAL: LEGOBATMAN 0x009ccbfc
extern f32 g_unk009ccbfc;
// GLOBAL: LEGOBATMAN 0x009ccc00
extern f32 g_unk009ccc00;
// GLOBAL: LEGOBATMAN 0x00850fa4
extern f32 g_unk00850fa4;

void CutScenePlayer_GetText(i32 id, char *title, char *subtitle, i32 mode);
i32 Cheat_GetRealRedBrickIndex(i32 slot, i32 flag);
extern i16 g_unk009cd6c8;
extern i16 g_unk009cd770;

// Fills the name and subtitle lines of the highlighted shelf item and notes
// its price.
// STUB: LEGOBATMAN 0x004e8f50
static void DrawSubItemMenu2D(void) {
  char title[128];
  char subtitle[128];
  i32 buyable = 0;
  i32 show_name = 0;
  i32 has_sub = 0;
  memset(title, 0, sizeof(title));
  memset(subtitle, 0, sizeof(subtitle));
  g_unk009ccd48 = 0;
  Unk004e8d90Shop *p = *(Unk004e8d90Shop **)(WORLD + 0x53b0);
  if (p == 0) {
    return;
  }
  Unk004e8d90Item *item = 0;
  char *name = 0;
  char *sub = 0;
  if (g_unk009ccce8 == 1) {
    i32 idx = g_unk009ccd34;
    item = &p->i7c[idx];
    g_unk009ccbd4 = idx;
    name = (char *)item;
    if (item->unlocked == 1 || Collection_Got(item->id)) {
      show_name = 1;
      buyable = 0;
    } else {
      if (CollectIDUnlocked(item->id)) {
        show_name = 1;
        buyable = 1;
      } else {
        show_name = 1;
        g_unk009ccd48 = -1;
      }
    }
  } else if (g_unk009ccce8 == 0) {
    i32 idx = p->f1344;
    item = &p->i80[idx];
    g_unk009ccbd4 = idx;
    name = title;
    NuSPrintf(name, "- %i -", p->f1344 + 1);
    show_name = 1;
    has_sub = 0;
    if (item->unlocked == 1) {
      show_name = 0;
      buyable = 0;
    } else if ((u32)item->price > 0) {
      if (FUN_004e83f0((Unk4e83f0Obj *)item)) {
        buyable = 1;
      } else {
        g_unk009ccd48 = -1;
      }
    } else {
      buyable = 0;
    }
  } else if (g_unk009ccce8 == 2) {
    i32 idx = g_unk009ccd30;
    item = &p->i74[idx];
    g_unk009ccbd4 = idx;
    i32 id = item->id;
    i16 *tp = CheatSystem->cheats[id].data->text;
    NuStrCpy(subtitle, TTab[tp ? *tp : g_unk009cd6c8]);
    name = subtitle;
    if (item->unlocked == 1) {
      show_name = 1;
      buyable = 0;
    } else {
      i8 c = CheatSystem->cheats[id].area;
      if (c != -1 && !(*(u8 *)(g_unk009c59cc + c * 12 + 0x77df) & 1)) {
        NuSPrintf(title, "%s %i", TTab[g_unk009cd770],
                  Cheat_GetRealRedBrickIndex(CheatSystem->cheats[id].brick, 0) +
                      1);
        show_name = 1;
        g_unk009ccd48 = -1;
      } else {
        show_name = 1;
        buyable = 1;
      }
    }
  } else if (g_unk009ccce8 == 4) {
    i32 id;
    g_unk009ccbd4 = id = g_unk009ccd38;
    i32 available = FUN_0061d770(id);
    g_unk009ccd48 = 0;
    CutScenePlayer_GetText(id, title, subtitle, available);
    show_name = 1;
    name = title;
    sub = subtitle[0] ? subtitle : 0;
    if (available && p->f131c != 0) {
      has_sub = 1;
    } else {
      has_sub = 0;
      g_unk009ccd48 = -1;
    }
  } else if (g_unk009ccce8 == 5) {
    i32 idx = p->f13d0;
    item = &p->i8c[idx];
    i32 id = item->id;
    g_unk009ccbd4 = idx;
    i16 *tp = CheatSystem->cheats[id].desc;
    NuStrCpy(title, TTab[tp ? *tp : g_unk009cd6c8]);
    sub = title;
    tp = CheatSystem->cheats[id].data->text;
    NuStrCpy(subtitle, TTab[tp ? *tp : g_unk009cd6c8]);
    name = subtitle;
    if (item->unlocked == 1) {
      show_name = 1;
      has_sub = 1;
      buyable = 0;
    } else {
      i8 c = CheatSystem->cheats[id].area;
      if (c != -1 && !(*(u8 *)(g_unk009c59cc + c * 12 + 0x77df) & 1)) {
        NuSPrintf(title, "%s %i", TTab[g_unk009cd770],
                  Cheat_GetRealRedBrickIndex(CheatSystem->cheats[id].brick, 1) +
                      1);
        show_name = 1;
        g_unk009ccd48 = -1;
      } else {
        show_name = 1;
        has_sub = 1;
        buyable = 1;
      }
    }
  }
  *(u8 *)&g_unk009ccc48 = 0;
  *(u8 *)&g_unk009ccca8 = 0;
  if (g_unk009ccbe4 > 0.0f) {
    if (show_name) {
      if (sub && has_sub) {
        NuStrCpy((char *)&g_unk009ccc48, sub);
      }
      NuStrCpy((char *)&g_unk009ccca8, name);
    }
    if (buyable && item) {
      g_unk009ccd48 = item->price;
    }
  }
}

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

// Shifts the sub-shelf one item right and slides the items across
// (MoveSubItemsRight in saga).
// FUNCTION: LEGOBATMAN 0x004e94e0
static i32 FUN_004e94e0(char *shop, char *pos, char *grid, i32 count) {
  i32 *ids = (i32 *)grid;
  V3 *positions = (V3 *)pos;
  f32 t;
  f32 phase;
  f32 reverse_phase;
  if (*(f32 *)(shop + 0x1328) <= 0.0f) {
    for (i32 i = 0; i < 6; ++i) {
      ids[i] = ids[i + 1];
    }
    ++ids[6];
    if (ids[6] >= count) {
      ids[6] = 0;
    }
    positions[0] = ((V3 *)(shop + 0x1008))[0];
    positions[1] = ((V3 *)(shop + 0x1008))[1];
    positions[2] = ((V3 *)(shop + 0x1008))[2];
    positions[3] = ((V3 *)(shop + 0x1008))[3];
    positions[4] = ((V3 *)(shop + 0x1008))[4];
    positions[5] = ((V3 *)(shop + 0x1008))[5];
    positions[6] = ((V3 *)(shop + 0x1008))[6];
    *(f32 *)(shop + 0x1328) = 0.0f;
    g_unk009ccc04 = g_unk009ccc14;
    g_unk009ccbd8 = 0;
    g_unk009ccd0c = g_unk009cccfc;
    g_unk009ccbd0 = g_unk009ccc14;
    *(f32 *)(shop + 0x1070) = *(f32 *)(shop + 0x106c);
    *(f32 *)(shop + 0x1074) = *(f32 *)(shop + 0x1068);
    *(f32 *)(shop + 0x1078) = *(f32 *)(shop + 0x106c);
    g_unk009ccbe8 = 0.0f;
    g_unk009ccbec = g_unk008510bc;
    g_unk009ccbf0 = g_unk00850fa4;
    g_unk009ccbf8 = g_unk00850fa4;
    g_unk009ccbfc = g_unk008510bc;
    g_unk009ccc00 = 0.0f;
    return 1;
  }
  t = 1.0f - *(f32 *)(shop + 0x1328) / *(f32 *)(shop + 0x132c);
  phase = t;
  reverse_phase = 1.0f - t;
  t = 1.0f - (NuSinApprox(0x4000 - (i32)((f64)t * -32768.0)) + 1.0f) * 0.5f;
  V3 *shelf = (V3 *)(shop + 0x1008);
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[1].x = shelf[1].x + (shelf[0].x - shelf[1].x) * t;
  positions[1].y = shelf[1].y + (shelf[0].y - shelf[1].y) * t;
  positions[1].z = shelf[1].z + (shelf[0].z - shelf[1].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[2].x = shelf[2].x + (shelf[1].x - shelf[2].x) * t;
  positions[2].y = shelf[2].y + (shelf[1].y - shelf[2].y) * t;
  positions[2].z = shelf[2].z + (shelf[1].z - shelf[2].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[3].x = shelf[3].x + (shelf[2].x - shelf[3].x) * t;
  positions[3].y = shelf[3].y + (shelf[2].y - shelf[3].y) * t;
  positions[3].z = shelf[3].z + (shelf[2].z - shelf[3].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[4].x = shelf[4].x + (shelf[3].x - shelf[4].x) * t;
  positions[4].y = shelf[4].y + (shelf[3].y - shelf[4].y) * t;
  positions[4].z = shelf[4].z + (shelf[3].z - shelf[4].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[5].x = shelf[5].x + (shelf[4].x - shelf[5].x) * t;
  positions[5].y = shelf[5].y + (shelf[4].y - shelf[5].y) * t;
  positions[5].z = shelf[5].z + (shelf[4].z - shelf[5].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[6].x = shelf[6].x + (shelf[5].x - shelf[6].x) * t;
  positions[6].y = shelf[6].y + (shelf[5].y - shelf[6].y) * t;
  positions[6].z = shelf[6].z + (shelf[5].z - shelf[6].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  g_unk009ccd0c = g_unk009cccfc + (g_unk009ccc14 - g_unk009cccfc) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  g_unk009ccbd0 = g_unk009ccc14 + (g_unk009cccfc - g_unk009ccc14) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  *(f32 *)(shop + 0x1074) =
      *(f32 *)(shop + 0x1068) +
      (*(f32 *)(shop + 0x106c) - *(f32 *)(shop + 0x1068)) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  *(f32 *)(shop + 0x1078) =
      *(f32 *)(shop + 0x106c) +
      (*(f32 *)(shop + 0x1068) - *(f32 *)(shop + 0x106c)) * t;
  g_unk009ccbe8 = reverse_phase;
  g_unk009ccc00 = phase;
  return 0;
}

// Shifts the sub-shelf one item left and slides the items across
// (MoveSubItemsLeft in saga).
// FUNCTION: LEGOBATMAN 0x004e9d70
static i32 FUN_004e9d70(char *shop, char *pos, char *grid, i32 count) {
  i32 *ids = (i32 *)grid;
  V3 *positions = (V3 *)pos;
  f32 t;
  f32 phase;
  f32 reverse_phase;
  if (*(f32 *)(shop + 0x1328) <= 0.0f) {
    for (i32 i = 6; i > 0; --i) {
      ids[i] = ids[i - 1];
    }
    --ids[0];
    if (ids[0] < 0) {
      ids[0] = count - 1;
    }
    positions[0] = ((V3 *)(shop + 0x1008))[0];
    positions[1] = ((V3 *)(shop + 0x1008))[1];
    positions[2] = ((V3 *)(shop + 0x1008))[2];
    positions[3] = ((V3 *)(shop + 0x1008))[3];
    positions[4] = ((V3 *)(shop + 0x1008))[4];
    positions[5] = ((V3 *)(shop + 0x1008))[5];
    positions[6] = ((V3 *)(shop + 0x1008))[6];
    *(f32 *)(shop + 0x1328) = 0.0f;
    g_unk009ccc04 = g_unk009ccc14;
    g_unk009ccbd8 = 0;
    g_unk009ccd0c = g_unk009cccfc;
    g_unk009ccbd0 = g_unk009ccc14;
    *(f32 *)(shop + 0x1070) = *(f32 *)(shop + 0x106c);
    *(f32 *)(shop + 0x1074) = *(f32 *)(shop + 0x1068);
    *(f32 *)(shop + 0x1078) = *(f32 *)(shop + 0x106c);
    g_unk009ccbe8 = 0.0f;
    g_unk009ccbec = g_unk008510bc;
    g_unk009ccbf0 = g_unk00850fa4;
    g_unk009ccbf8 = g_unk00850fa4;
    g_unk009ccbfc = g_unk008510bc;
    g_unk009ccc00 = 0.0f;
    return 1;
  }
  t = 1.0f - *(f32 *)(shop + 0x1328) / *(f32 *)(shop + 0x132c);
  phase = t;
  reverse_phase = 1.0f - t;
  t = 1.0f - (NuSinApprox(0x4000 - (i32)((f64)t * -32768.0)) + 1.0f) * 0.5f;
  V3 *shelf = (V3 *)(shop + 0x1008);
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[5].x = shelf[5].x + (shelf[6].x - shelf[5].x) * t;
  positions[5].y = shelf[5].y + (shelf[6].y - shelf[5].y) * t;
  positions[5].z = shelf[5].z + (shelf[6].z - shelf[5].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[4].x = shelf[4].x + (shelf[5].x - shelf[4].x) * t;
  positions[4].y = shelf[4].y + (shelf[5].y - shelf[4].y) * t;
  positions[4].z = shelf[4].z + (shelf[5].z - shelf[4].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[3].x = shelf[3].x + (shelf[4].x - shelf[3].x) * t;
  positions[3].y = shelf[3].y + (shelf[4].y - shelf[3].y) * t;
  positions[3].z = shelf[3].z + (shelf[4].z - shelf[3].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[2].x = shelf[2].x + (shelf[3].x - shelf[2].x) * t;
  positions[2].y = shelf[2].y + (shelf[3].y - shelf[2].y) * t;
  positions[2].z = shelf[2].z + (shelf[3].z - shelf[2].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[1].x = shelf[1].x + (shelf[2].x - shelf[1].x) * t;
  positions[1].y = shelf[1].y + (shelf[2].y - shelf[1].y) * t;
  positions[1].z = shelf[1].z + (shelf[2].z - shelf[1].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[0].x = shelf[0].x + (shelf[1].x - shelf[0].x) * t;
  positions[0].y = shelf[0].y + (shelf[1].y - shelf[0].y) * t;
  positions[0].z = shelf[0].z + (shelf[1].z - shelf[0].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  g_unk009ccc04 = g_unk009ccc14 + (g_unk009cccfc - g_unk009ccc14) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  g_unk009ccd0c = g_unk009cccfc + (g_unk009ccc14 - g_unk009cccfc) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  *(f32 *)(shop + 0x1070) =
      *(f32 *)(shop + 0x106c) +
      (*(f32 *)(shop + 0x1068) - *(f32 *)(shop + 0x106c)) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  *(f32 *)(shop + 0x1074) =
      *(f32 *)(shop + 0x1068) +
      (*(f32 *)(shop + 0x106c) - *(f32 *)(shop + 0x1068)) * t;
  g_unk009ccbe8 = phase;
  g_unk009ccc00 = reverse_phase;
  return 0;
}

// Shifts the grid down one row and slides the items across.
// FUNCTION: LEGOBATMAN 0x004ea600
static i32 FUN_004ea600(char *shop, char *pos, char *grid, i32 count) {
  i32 *ids = (i32 *)grid;
  V3 *positions = (V3 *)pos;
  f32 t;
  f32 reverse_phase;
  f32 phase;
  if (*(f32 *)(shop + 0x1328) <= 0.0f) {
    for (i32 i = 0; i < 6; ++i) {
      ids[i] = ids[i + 1] + 5;
      if (ids[i] >= count) {
        ids[i] = ids[i - 1] - 5;
      }
    }
    if (ids[0] != ids[3] - 3) {
      ids[0] = ids[3] - 3;
    }
    if (ids[6] != ids[3] + 3) {
      ids[6] = ids[3] + 3;
    }
    positions[0] = ((V3 *)(shop + 0x1008))[0];
    positions[1] = ((V3 *)(shop + 0x1008))[1];
    positions[2] = ((V3 *)(shop + 0x1008))[2];
    positions[3] = ((V3 *)(shop + 0x1008))[3];
    positions[4] = ((V3 *)(shop + 0x1008))[4];
    positions[5] = ((V3 *)(shop + 0x1008))[5];
    positions[6] = ((V3 *)(shop + 0x1008))[6];
    *(f32 *)(shop + 0x1328) = 0.0f;
    g_unk009ccc04 = g_unk009ccc14;
    g_unk009ccbd8 = 0;
    g_unk009ccd0c = g_unk009cccfc;
    g_unk009ccbd0 = g_unk009ccc14;
    *(f32 *)(shop + 0x1070) = *(f32 *)(shop + 0x106c);
    *(f32 *)(shop + 0x1074) = *(f32 *)(shop + 0x1068);
    *(f32 *)(shop + 0x1078) = *(f32 *)(shop + 0x106c);
    g_unk009ccbe8 = 0.0f;
    g_unk009ccbec = g_unk008510bc;
    g_unk009ccbf0 = g_unk00850fa4;
    g_unk009ccbf8 = g_unk00850fa4;
    g_unk009ccbfc = g_unk008510bc;
    g_unk009ccc00 = 0.0f;
    return 1;
  }
  t = 1.0f - *(f32 *)(shop + 0x1328) / *(f32 *)(shop + 0x132c);
  phase = t;
  reverse_phase = 1.0f - t;
  t = 1.0f - (NuSinApprox(0x4000 - (i32)((f64)t * -32768.0)) + 1.0f) * 0.5f;
  V3 *shelf = (V3 *)(shop + 0x1008);
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[1].x = shelf[1].x + (shelf[0].x - shelf[1].x) * t;
  positions[1].y = shelf[1].y + (shelf[0].y - shelf[1].y) * t;
  positions[1].z = shelf[1].z + (shelf[0].z - shelf[1].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[2].x = shelf[2].x + (shelf[1].x - shelf[2].x) * t;
  positions[2].y = shelf[2].y + (shelf[1].y - shelf[2].y) * t;
  positions[2].z = shelf[2].z + (shelf[1].z - shelf[2].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[3].x = shelf[3].x + (shelf[2].x - shelf[3].x) * t;
  positions[3].y = shelf[3].y + (shelf[2].y - shelf[3].y) * t;
  positions[3].z = shelf[3].z + (shelf[2].z - shelf[3].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[4].x = shelf[4].x + (shelf[3].x - shelf[4].x) * t;
  positions[4].y = shelf[4].y + (shelf[3].y - shelf[4].y) * t;
  positions[4].z = shelf[4].z + (shelf[3].z - shelf[4].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[5].x = shelf[5].x + (shelf[4].x - shelf[5].x) * t;
  positions[5].y = shelf[5].y + (shelf[4].y - shelf[5].y) * t;
  positions[5].z = shelf[5].z + (shelf[4].z - shelf[5].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[6].x = shelf[6].x + (shelf[5].x - shelf[6].x) * t;
  positions[6].y = shelf[6].y + (shelf[5].y - shelf[6].y) * t;
  positions[6].z = shelf[6].z + (shelf[5].z - shelf[6].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  g_unk009ccd0c = g_unk009cccfc + (g_unk009ccc14 - g_unk009cccfc) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  g_unk009ccbd0 = g_unk009ccc14 + (g_unk009cccfc - g_unk009ccc14) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  *(f32 *)(shop + 0x1074) =
      *(f32 *)(shop + 0x1068) +
      (*(f32 *)(shop + 0x106c) - *(f32 *)(shop + 0x1068)) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  *(f32 *)(shop + 0x1078) =
      *(f32 *)(shop + 0x106c) +
      (*(f32 *)(shop + 0x1068) - *(f32 *)(shop + 0x106c)) * t;
  g_unk009ccbe8 = reverse_phase;
  g_unk009ccc00 = phase;
  return 0;
}

// Shifts the grid up one row and slides the items across.
// FUNCTION: LEGOBATMAN 0x004eaf10
static i32 FUN_004eaf10(char *shop, char *pos, char *grid) {
  i32 *ids = (i32 *)grid;
  V3 *positions = (V3 *)pos;
  f32 t;
  f32 phase;
  f32 reverse_phase;
  if (*(f32 *)(shop + 0x1328) <= 0.0f) {
    for (i32 i = 6; i > 0; --i) {
      ids[i] = ids[i - 1] - 5;
      if (ids[i] < 0) {
        ids[i] = ids[i + 1] + 5;
      }
    }
    if (ids[0] != ids[3] - 3) {
      ids[0] = ids[3] - 3;
    }
    if (ids[6] != ids[3] + 3) {
      ids[6] = ids[3] + 3;
    }
    positions[0] = ((V3 *)(shop + 0x1008))[0];
    positions[1] = ((V3 *)(shop + 0x1008))[1];
    positions[2] = ((V3 *)(shop + 0x1008))[2];
    positions[3] = ((V3 *)(shop + 0x1008))[3];
    positions[4] = ((V3 *)(shop + 0x1008))[4];
    positions[5] = ((V3 *)(shop + 0x1008))[5];
    positions[6] = ((V3 *)(shop + 0x1008))[6];
    *(f32 *)(shop + 0x1328) = 0.0f;
    g_unk009ccc04 = g_unk009ccc14;
    g_unk009ccbd8 = 0;
    g_unk009ccd0c = g_unk009cccfc;
    g_unk009ccbd0 = g_unk009ccc14;
    *(f32 *)(shop + 0x1070) = *(f32 *)(shop + 0x106c);
    *(f32 *)(shop + 0x1074) = *(f32 *)(shop + 0x1068);
    *(f32 *)(shop + 0x1078) = *(f32 *)(shop + 0x106c);
    g_unk009ccbe8 = 0.0f;
    g_unk009ccbec = g_unk008510bc;
    g_unk009ccbf0 = g_unk00850fa4;
    g_unk009ccbf8 = g_unk00850fa4;
    g_unk009ccbfc = g_unk008510bc;
    g_unk009ccc00 = 0.0f;
    return 1;
  }
  t = 1.0f - *(f32 *)(shop + 0x1328) / *(f32 *)(shop + 0x132c);
  phase = t;
  reverse_phase = 1.0f - t;
  t = 1.0f - (NuSinApprox(0x4000 - (i32)((f64)t * -32768.0)) + 1.0f) * 0.5f;
  V3 *shelf = (V3 *)(shop + 0x1008);
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[5].x = shelf[5].x + (shelf[6].x - shelf[5].x) * t;
  positions[5].y = shelf[5].y + (shelf[6].y - shelf[5].y) * t;
  positions[5].z = shelf[5].z + (shelf[6].z - shelf[5].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[4].x = shelf[4].x + (shelf[5].x - shelf[4].x) * t;
  positions[4].y = shelf[4].y + (shelf[5].y - shelf[4].y) * t;
  positions[4].z = shelf[4].z + (shelf[5].z - shelf[4].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[3].x = shelf[3].x + (shelf[4].x - shelf[3].x) * t;
  positions[3].y = shelf[3].y + (shelf[4].y - shelf[3].y) * t;
  positions[3].z = shelf[3].z + (shelf[4].z - shelf[3].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[2].x = shelf[2].x + (shelf[3].x - shelf[2].x) * t;
  positions[2].y = shelf[2].y + (shelf[3].y - shelf[2].y) * t;
  positions[2].z = shelf[2].z + (shelf[3].z - shelf[2].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[1].x = shelf[1].x + (shelf[2].x - shelf[1].x) * t;
  positions[1].y = shelf[1].y + (shelf[2].y - shelf[1].y) * t;
  positions[1].z = shelf[1].z + (shelf[2].z - shelf[1].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  positions[0].x = shelf[0].x + (shelf[1].x - shelf[0].x) * t;
  positions[0].y = shelf[0].y + (shelf[1].y - shelf[0].y) * t;
  positions[0].z = shelf[0].z + (shelf[1].z - shelf[0].z) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  g_unk009ccc04 = g_unk009ccc14 + (g_unk009cccfc - g_unk009ccc14) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  g_unk009ccd0c = g_unk009cccfc + (g_unk009ccc14 - g_unk009cccfc) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  *(f32 *)(shop + 0x1070) =
      *(f32 *)(shop + 0x106c) +
      (*(f32 *)(shop + 0x1068) - *(f32 *)(shop + 0x106c)) * t;
  t = MAX(0.0f, MIN(t, 1.0f));
  *(f32 *)(shop + 0x1074) =
      *(f32 *)(shop + 0x1068) +
      (*(f32 *)(shop + 0x106c) - *(f32 *)(shop + 0x1068)) * t;
  g_unk009ccbe8 = phase;
  g_unk009ccc00 = reverse_phase;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004eb810
void FUN_004eb810(char *s) {
  i32 a, b;
  switch (g_unk009ccce8) {
  case 1:
    a = *(i32 *)(s + 0xc7c);
    b = g_unk009ccd34;
    break;
  case 2:
    a = *(i32 *)(s + 0xc74);
    b = g_unk009ccd30;
    break;
  case 4:
    a = *(i32 *)(s + 0xc88);
    b = g_unk009ccd38;
    break;
  case 0:
    a = *(i32 *)(s + 0xc80);
    b = *(i32 *)(s + 0x1344);
    break;
  case 5:
    a = *(i32 *)(s + 0xc8c);
    b = *(i32 *)(s + 0x13d0);
    break;
  default:
    return;
  }
  if (a == 0 || b == -1)
    return;
  i32 r = SelectSubItem(s, a, b);
  if (r == -1) {
    PlaySfx("Shop_NotEnufMuny", 0);
    return;
  }
  if (r == 1)
    g_unk009ccbe4 = 0.0f;
}

// GLOBAL: LEGOBATMAN 0x009ccbe0
extern f32 g_unk009ccbe0;
// GLOBAL: LEGOBATMAN 0x00943cd8
extern f32 g_unk00943cd8;
// GLOBAL: LEGOBATMAN 0x00943cdc
extern f32 g_unk00943cdc;
// GLOBAL: LEGOBATMAN 0x00943ce0
extern f32 g_unk00943ce0;
// GLOBAL: LEGOBATMAN 0x00943cf0
extern f32 g_unk00943cf0;
// GLOBAL: LEGOBATMAN 0x00943cf4
extern f32 g_unk00943cf4;
// GLOBAL: LEGOBATMAN 0x009ccc04
extern f32 g_unk009ccc04;
// GLOBAL: LEGOBATMAN 0x009ccd0c
extern f32 g_unk009ccd0c;
// GLOBAL: LEGOBATMAN 0x00960af4
extern char **g_unk00960af4;
// GLOBAL: LEGOBATMAN 0x00aca894
extern char *g_unk00aca894;
extern "C" i32 CheatUnlocked(i32 cheat);
i32 FUN_0061d770(i32 id);
void FUN_004e6d80(char *item, f32 *pos, f32 scale, f32 alpha, i32 opaque,
                  f32 ypush, u16 xrot, u16 yrot, u16 zrot);

// name is a pairing hint (saga-pc-guess, DrawSubItems): verify
// STUB: LEGOBATMAN 0x004eb900
void FUN_004eb900(void) {
  f32 bing = 0.0f;
  f32 bing_scale;
  f32 item_scale = 0.0f;
  f32 normal_push = 0.0f;
  f32 scale;
  f32 ypush;
  char *items = 0;
  char *positions = 0;
  i32 *ids = 0;
  u16 rotation = 0;
  i32 slot;
  char *s = *(char **)(WORLD + 0x53b0);
  if (s == 0)
    return;
  if (*(f32 *)(s + 0x13f0) > 0.0f) {
    bing = *(f32 *)(s + 0x13f0) / g_unk00943cd8;
    *(f32 *)(s + 0x13f0) = *(f32 *)(s + 0x13f0) - FRAMETIME;
  } else {
    *(f32 *)(s + 0x13f0) = 0.0f;
  }
  bing_scale =
      (f32)(1.0 - ((f64)NuSinApprox(
                       0x4000 - (i32)((f64) * (f32 *)(s + 0x13f0) * -32768.0)) +
                   1.0) *
                      0.5);
  switch (g_unk009ccce8) {
  case 0:
    items = *(char **)(s + 0xc80);
    item_scale = g_unk00943ce0;
    positions = s + 0x1338;
    ids = (i32 *)(s + 0x1124);
    normal_push = *(f32 *)(s + 0x106c);
    break;
  case 4:
    items = *(char **)(s + 0xc88);
    item_scale = g_unk00943cf0;
    positions = s + 0x13a8;
    ids = (i32 *)(s + 0x1274);
    normal_push = *(f32 *)(s + 0x106c);
    break;
  case 5:
    items = *(char **)(s + 0xc8c);
    item_scale = g_unk00943cf4;
    positions = s + 0x13c4;
    ids = (i32 *)(s + 0x12c8);
    normal_push = *(f32 *)(s + 0x106c);
    break;
  }
  for (slot = 0; slot < 7; slot++) {
    char *item;
    f32 *pos;
    if ((g_unk009ccbd8 == 1 && slot == 6) || (g_unk009ccbd8 == 2 && slot == 0))
      continue;
    rotation = 0;
    if (slot == 0) {
      scale = g_unk009ccbe0 * item_scale * g_unk009ccbe8;
      ypush = normal_push * g_unk009ccbe8;
    } else if (slot == 6) {
      scale = g_unk009ccbe0 * item_scale * g_unk009ccc00;
      ypush = normal_push * g_unk009ccc00;
    } else if (g_unk009ccbd8 == 1 && slot == 5) {
      scale = g_unk009ccbe0 * item_scale * g_unk009ccc00;
      ypush = normal_push * g_unk009ccc00;
    } else if (g_unk009ccbd8 == 2 && slot == 1) {
      scale = g_unk009ccbe0 * item_scale * g_unk009ccbe8;
      ypush = normal_push * g_unk009ccbe8;
    } else if (slot == 2) {
      scale = g_unk009ccc04 * item_scale * g_unk009ccbe0;
      ypush = *(f32 *)(s + 0x1070);
    } else if (slot == 3) {
      if (*(f32 *)(s + 0x13f0) >= 0.0f)
        rotation = (u16)(i32)((f64)(-bing) * 65536.0);
      scale = g_unk009ccd0c * item_scale * g_unk009ccbe0 +
              g_unk00943cdc * bing_scale;
      ypush = *(f32 *)(s + 0x1074);
    } else if (slot == 4) {
      scale = g_unk009ccbd0 * item_scale * g_unk009ccbe0;
      ypush = *(f32 *)(s + 0x1078);
    } else {
      scale = g_unk009ccbe0 * item_scale;
      ypush = normal_push;
    }
    item = items + ids[slot] * 0x74;
    pos = (f32 *)(positions + slot * 12);
    switch (g_unk009ccce8) {
    case 0:
      if (item[0x63] == 1) {
        if (*(f32 *)(s + 0x13f0) > 0.0f) {
          if (slot == 3)
            rotation +=
                (u16)(i32)((f64)NuFmod(g_unk00a96020, 4.0f) * 0.25 * 65536.0);
          else
            rotation =
                (u16)(i32)((f64)NuFmod(g_unk00a96020, 4.0f) * 0.25 * 65536.0);
        } else {
          rotation =
              (u16)(i32)((f64)NuFmod(g_unk00a96020, 4.0f) * 0.25 * 65536.0);
        }
      }
      if (item[0x63] != 1)
        rotation = 0;
      rotation += *(u16 *)(s + 0x13f4);
      if ((items + ids[slot] * 0x74)[0x63] == 1) {
        FUN_004e6c90(s + 0xa24, pos, scale, ypush, 0, rotation, 0, 0.0f);
      } else {
        FUN_004e6c90(s + 0x18, pos, scale, ypush, 0, rotation, 0, 0.0f);
        FUN_004e6c90(s + 0xb80, pos, scale, ypush, 0, rotation, 0, 0.0f);
      }
      break;
    case 4: {
      i32 id = *(u16 *)(item + 0x60);
      char *blank = s + 0x24;
      char *film = s + 0x30;
      if (*(char **)(s + 0x131c) != 0 && FUN_0061d770(id) != 0) {
        i32 episode;
        episode =
            *(i8 *)(g_unk00aca894 +
                    *(i16 *)(**(char ***)(s + 0x131c) + id * 0x48) * 0x150 +
                    0xaa);
        blank = s + 0x48;
        if (episode != -1 && (episode & 1))
          blank = s + 0x54;
        rotation =
            (u16)(id * 0x1555 - (u16)(i32)((f64)NuFmod(g_unk00a96020, 4.0f) *
                                           0.25 * -65536.0));
        film = s + 0x3c;
      }
      if (item[0x63] != 1)
        rotation = 0;
      rotation += *(u16 *)(s + 0x13f4);
      FUN_004e6c90(blank, pos, scale, ypush, 0, rotation, 0, 0.0f);
      FUN_004e6c90(film, pos, scale, ypush, 0, rotation, 0, 0.0f);
      break;
    }
    case 5:
      if (item[0x63] == 1) {
        if (*(f32 *)(s + 0x13f0) > 0.0f) {
          if (slot == 3)
            rotation +=
                (u16)(i32)((f64)NuFmod(g_unk00a96020, 4.0f) * 0.25 * 65536.0);
          else
            rotation =
                (u16)(i32)((f64)NuFmod(g_unk00a96020, 4.0f) * 0.25 * 65536.0);
        } else {
          rotation =
              (u16)(i32)((f64)NuFmod(g_unk00a96020, 4.0f) * 0.25 * 65536.0);
        }
      }
      if (item[0x63] != 1)
        rotation = 0;
      rotation += *(u16 *)(s + 0x13f4);
      FUN_004e6c90(s + 0x48, pos, scale, ypush, 0, rotation, 0, 0.0f);
      if (item[0x63] == 1) {
        FUN_004e6d80(item, pos, scale, 1.0f, 1, ypush, 0, rotation, 0);
      } else {
        i32 id = *(u16 *)(item + 0x60);
        i32 area;
        if (CheatUnlocked(id) != 0 ||
            (area = *(u8 *)(*g_unk00960af4 + id * 28 + 0xf)) == 0xff ||
            (g_unk009c59cc[(i32)(i8)area * 12 + 0x77df] & 1) != 0) {
          FUN_004e6d80(item, pos, scale, 1.0f, 1, ypush, 0, rotation, 0);
        } else if (NuSpecialExistsFn(s + (ids[slot] + 0x3a) * 12) != 0) {
          FUN_004e6c90(s + (ids[slot] + 0x3a) * 12, pos, scale, ypush, 0,
                       rotation, 0, 0.0f);
        }
      }
      break;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004ec310
void FUN_004ec310(void) {
  char *s = *(char **)(WORLD + 0x53b0);
  if (s != 0 && *(char **)(s + 0x640) != 0) {
    V3 pos = **(V3 **)(*(char **)(s + 0x640) + 8);
    i32 n = g_unk009ccd38;
    pos.z = (f32)(pos.z - (f64)4.4838f);
    pos.y = (f32)(pos.y - (f64)0.1f);
    n++;
    FUN_004e6c90(s + 0x78, &pos.x, 1.375f, 0.0f, 0, 0x8000, 0, 0.201f);
    if (n < 10) {
      if (n == 1) {
        pos.x = (f32)(pos.x + (f64)0.04f);
        FUN_004e6c90(s + 0x84 + n * 12, &pos.x, 1.375f, 0.0f, 0, 0x8000, 0,
                     0.0f);
      } else {
        FUN_004e6c90(s + 0x84 + n * 12, &pos.x, 1.375f, 0.0f, 0, 0x8000, 0,
                     0.0f);
      }
    } else {
      pos.x = (f32)(pos.x - (f64)0.23f);
      FUN_004e6c90(s + 0x84 + (n % 10) * 12, &pos.x, 1.375f, 0.0f, 0, 0x8000, 0,
                   0.0f);
      pos.x = (f32)(pos.x + (f64)0.5f);
      FUN_004e6c90(s + 0x84 + (n / 10) * 12, &pos.x, 1.375f, 0.0f, 0, 0x8000, 0,
                   0.0f);
    }
  }
}

extern "C" i32 CheatUnlocked(i32 cheat);
extern "C" void NuMtxSetRotationY(void *m, i32 a);
extern "C" void NuMtxTranslate(void *m, void *v);
extern f32 g_unk00a96020;

// FUNCTION: LEGOBATMAN 0x004ec4d0
void FUN_004ec4d0(void) {
  char *w = (char *)WorldInfo_CurrentlyActive();
  char *p = *(char **)(WORLD + 0x53b0);
  if (p != 0 && *(short **)(p + 0x614) != 0) {
    i32 n = **(short **)(p + 0x614);
    i32 ang;
    i32 k;
    if (n > *(i32 *)(p + 0x628)) {
      n = *(i32 *)(p + 0x628);
    }
    ang = (u16)(i32)(NuFmod(g_unk00a96020, 5.0f) / 5.0 * 65536.0);
    for (k = 0; k < n; k++, ang += 0xaaa) {
      Unk004e8d90Item *e = &((Unk004e8d90Shop *)p)->i74[k];
      void *sp[2];
      struct M {
        f32 a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, q;
      } mtx;
      u32 id = e->id;
      u16 a;
      sp[0] = 0;
      sp[1] = 0;
      if (e->unlocked == 1) {
        sp[0] = e->pad68;
        sp[1] = p + 0x618;
        a = (u16)ang;
      } else {
        if (!CheatUnlocked(id)) {
          char c = *(char *)(*(char **)CheatSystem + id * 28 + 0xf);
          if (c != -1 && !(*(u8 *)(g_unk009c59cc + c * 12 + 0x77df) & 1)) {
            continue;
          }
        }
        sp[0] = &((WORLDINFO_s *)w)->lev_objs[0xb4].special;
        a = (*(u16 **)(p + 0xc78))[k];
      }
      NuMtxSetRotationY(&mtx, a);
      NuMtxTranslate(&mtx, &(*(V3 **)(*(char **)(p + 0x614) + 8))[k]);
      for (i32 j = 0; j < 2; j++) {
        if (sp[j] != 0 && NuSpecialExistsFn(sp[j]) != 0) {
          NuSpecialDrawAt(sp[j], &mtx);
        }
      }
    }
  }
}

extern i32 g_unk009ccd14;

struct Unk004ec710Spline {
  i32 pad0[2];
  V3 *pts;
};
struct Unk004ec710Shop {
  char pad0[0x62c];
  Unk004ec710Spline *spline;
  char pad630[0x638 - 0x630];
  u16 yrot;
  u16 pad63a;
  i32 num;
  char pad640[0xc7c - 0x640];
  Unk004e8d90Item *items;
  char padc80[0x1328 - 0xc80];
  f32 time;
  f32 dur;
  i32 mode;
};

// STUB: LEGOBATMAN 0x004ec710
void FUN_004ec710(void) {
  Unk004ec710Shop *p = *(Unk004ec710Shop **)(WORLD + 0x53b0);
  if (p != 0 && p->spline != 0) {
    i32 cur = (p->num + g_unk009ccd34 - 3) % p->num;
    for (i32 i = 0; i < 7; i++, cur = (cur + 1) % p->num) {
      V3 *c = &p->spline->pts[i];
      V3 pos = *c;
      i32 mode;
      if (g_unk009ccd14 != 0 && p->time > 0.0f &&
          ((mode = p->mode) == 1 || mode == 2)) {
        i32 t = (i32)(p->time / p->dur * -32768.0);
        f32 k = (f32)(1.0 - (1.0 - ((f64)NuSinApprox(0x4000 - t) + 1.0) * 0.5));
        if (mode == 1) {
          if (i == 0) {
            continue;
          }
          V3 *o = &p->spline->pts[i - 1];
          pos.x = (o->x - c->x) * k + c->x;
          pos.y = (o->y - c->y) * k + c->y;
          pos.z = (o->z - c->z) * k + c->z;
        } else if (mode == 2) {
          if (i == 6) {
            continue;
          }
          V3 *o = &p->spline->pts[i + 1];
          pos.x = (o->x - c->x) * k + c->x;
          pos.y = (o->y - c->y) * k + c->y;
          pos.z = (o->z - c->z) * k + c->z;
        }
      } else if (i == 0 || i == 6) {
        continue;
      }
      FUN_004e6a00((char *)&p->items[cur], &pos.x, 0.4f, 0.0f, 0, p->yrot, 0);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004ec990
static void FUN_004ec990(void) {
  if (*(char **)(WORLD + 0x53b0) != 0) {
    switch (g_unk009ccce8) {
    default:
      FUN_004eb900();
      break;
    case 4:
      FUN_004ec310();
      break;
    case 2:
      FUN_004ec4d0();
      break;
    case 1:
      FUN_004ec710();
      break;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004ec9e0
void FUN_004ec9e0(ShopArg *a) {
  char *p = a->p;
  if (p) {
    f32 *f;
    i32 i;
    for (i = 0, f = (f32 *)(p + 0x110c); i < 6; i++, f++) {
      f32 t = (g_unk009ccd14 && i == g_unk009ccd2c) ? 1.0f : 0.0f;
      f32 s = (*f < t) ? 10.0f : 5.0f;
      s = FRAMETIME * s;
      *f = SeekLinearF(*f, t, s);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004ecaa0
static int FUN_004ecaa0(int x, char *p) {
  i32 result;
  if (g_unk009ccc38 != 0) {
    result = g_unk009ccc38(x);
    switch (result) {
    case 0:
      return 1;
    case 1:
      if (*(int *)(p + 0x1334) != -1)
        return 1;
      g_unk009ccc38 = g_unk009ccd00[g_unk009ccc90];
      g_unk009ccd00[g_unk009ccc90] = 0;
      --g_unk009ccc90;
      if (g_unk009ccc90 < 0) {
        g_unk009ccc90 = 0;
      }
      g_unk009ccc88 = g_unk009ccc18[g_unk009ccca4];
      g_unk009ccc18[g_unk009ccca4] = 0;
      g_unk009ccc10 = 0;
      --g_unk009ccca4;
      if (g_unk009ccca4 < 0) {
        g_unk009ccca4 = 0;
      }
      break;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004ecb50
void Unk004ecb50() {
  if (g_unk009ccd14 != 0) {
    void (*fn)() = g_unk009ccc88;
    *(u8 *)&g_unk009ccc48 = 0;
    *(u8 *)&g_unk009ccca8 = 0;
    if (fn != 0) {
      fn();
    }
  }
}

extern char *WORLD;

extern i32 g_unk009ccd30;
extern i32 g_unk009ccd34;
extern i32 g_unk009ccd38;
extern u16 g_unk00943d78;

// STUB: LEGOBATMAN 0x004ecb80
i32 __fastcall FUN_004ecb80(char *s) {
  Unk004e8d90Item *e;
  u32 id;
  switch (g_unk009ccce8) {
  case 1:
    e = &((Unk004e8d90Shop *)s)->i7c[g_unk009ccd34];
    id = e->id;
    if (e->unlocked != 1 && *(u32 *)(g_unk009c59cc + 0x7bd0) >= (u32)e->price &&
        !Collection_Got(id) && CollectIDUnlocked(id)) {
      return 1;
    }
    break;
  case 0:
    e = &((Unk004e8d90Shop *)s)->i80[*(i32 *)(s + 0x1344)];
    if (*(u32 *)(g_unk009c59cc + 0x7bd0) >= (u32)e->price && e->unlocked != 1) {
      return FUN_004e83f0((Unk4e83f0Obj *)e) != 0;
    }
    break;
  case 2:
    e = &((Unk004e8d90Shop *)s)->i74[*(i32 *)(s + 0x137c)];
    if (*(u32 *)(g_unk009c59cc + 0x7bd0) >= (u32)e->price) {
      char c = *(char *)(*(char **)CheatSystem + e->id * 28 + 0xf);
      if (c == -1 || (*(u8 *)(g_unk009c59cc + c * 12 + 0x77df) & 1)) {
        if (!CheatUnlocked(e->id) && e->unlocked != 1) {
          return 1;
        }
      }
    }
    break;
  default:
    break;
  case 4:
    if (FUN_0061d770(*(i32 *)(s + 0x13b4))) {
      return 1;
    }
    break;
  case 5:
    e = &((Unk004e8d90Shop *)s)->i8c[*(i32 *)(s + 0x13d0)];
    if (*(u32 *)(g_unk009c59cc + 0x7bd0) >= (u32)e->price) {
      char c = *(char *)(*(char **)CheatSystem + e->id * 28 + 0xf);
      if (c == -1 || (*(u8 *)(g_unk009c59cc + c * 12 + 0x77df) & 1)) {
        if (!CheatUnlocked(e->id) && e->unlocked != 1) {
          return 1;
        }
      }
    }
    break;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004ecdb0
void Unk004ecdb0() {
  g_unk009ccd2c = 0;
  g_unk009ccd30 = 0;
  g_unk009ccd34 = 0;
  g_unk009ccd38 = 0;
  memset(&g_unk00943d74, 'A', 6);
}

// FUNCTION: LEGOBATMAN 0x004ecde0
void Unk004ecde0(i32 mode, char *world) {
  char *p = world != 0 ? *(char **)(world + 0x53b0) : 0;
  if (mode != 0)
    return;
  for (i32 i = 0; i < g_unk009c58f2 && i < 128; i++) {
    if (p != 0)
      (*(ShopListItem **)(p + 0xc7c))[i].unlocked = 1;
    ((u32 *)(g_unk009c59cc + 0x7b88))[i / 32] |= (u32)((u64)1 << (i % 32));
  }
}

// FUNCTION: LEGOBATMAN 0x004ecea0
void Unk004ecea0(i32 index) {
  char *p = *(char **)(WORLD + 0x53b0);
  if (p != 0) {
    *(u8 *)(*(char **)(p + 0xc74) + index * 0x74 + 0x63) = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x004eced0
void Unk004eced0(i32 index) {
  char *p = *(char **)(WORLD + 0x53b0);
  if (p != 0) {
    *(u8 *)(*(char **)(p + 0xc8c) + index * 0x74 + 0x63) = 1;
  }
}

extern const f32 g_unk008510d4;
extern f32 g_unk009ccbe0;
extern f32 g_unk009ccd1c;
static i32 g_unk009ccd20 = 0;
extern i32 g_unk009ccbd8;

extern char *g_unk009c59cc;

// FUNCTION: LEGOBATMAN 0x004ecf00
void FUN_004ecf00(i32 i) {
  u8 t = g_unk009ccd18[i].b2;
  if (t == 3 || t == 4)
    return;
  *(u32 *)(g_unk009c59cc + 0x7b80 + (i / 32) * 4) |=
      (u32)((__int64)1 << (i % 32));
  char *p = *(char **)(WORLD + 0x53b0);
  if (p)
    *(char *)(*(char **)(p + 0xc80) + i * 0x74 + 0x63) = 1;
}

extern i32 CollectIDUnlocked(i32 id);
extern i32 Collection_Got(i32 id);

static __forceinline i32 Unk004ed1e0Help(i32 index) {
  if (WORLD == 0) {
    return -1;
  }
  Unk004e8d90Shop *p = *(Unk004e8d90Shop **)(WORLD + 0x53b0);
  if (p == 0) {
    return -1;
  }
  i32 r;
  if (p->i7c[index].unlocked != 1 && !Collection_Got(p->i7c[index].id)) {
    r = p->i7c[index].price;
  } else {
    r = 0;
  }
  if (!CollectIDUnlocked(p->i7c[index].id)) {
    r = -1;
  }
  return r;
}

struct ShopStickEdges {
  u8 pressed[4];
  u8 held[4];
  u8 menu_a;
  u8 menu_b;
};
extern f32 FRAMETIME;
extern i32 g_unkaca68c;
extern i32 g_unkaca690;
extern f32 g_unkaca684;
extern f32 g_unkaca688;
extern f32 g_unk0085d30c;
extern f32 g_unk008510a4;
extern i32 FUN_0040268a(void);

// The auto-repeat delay; its constructor gives the guarded static init.
struct ShopRepeatDelay {
  f32 time;
  ShopRepeatDelay() : time(0.0f) {}
};

// GLOBAL: LEGOBATMAN 0x00aca684
extern f32 g_unk00aca684;

// FUNCTION: LEGOBATMAN 0x004ecf90
void FUN_004ecf90(void) {
  for (i32 i = 0; i < g_unk009ccca0; i++) {
    FUN_004ecf00(i);
  }
}

// FUNCTION: LEGOBATMAN 0x004ecfc0
void FUN_004ecfc0(i32 i) {
  char *p = *(char **)(WORLD + 0x53b0);
  if (p != 0) {
    (*(ShopListItem **)(p + 0xc84))[i].unlocked = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x004ecff0
f32 Unk_004ecff0(void) { return g_unk00aca684; }

// GLOBAL: LEGOBATMAN 0x00aca688
extern f32 g_unk00aca688;

// FUNCTION: LEGOBATMAN 0x004ed000
f32 Unk_004ed000(void) { return g_unk00aca688; }

// FUNCTION: LEGOBATMAN 0x004ed010
static void ShopStickEdges_Get(ShopStickEdges *out) {
  memset(out, 0, 10);
  static f32 timer;
  static ShopRepeatDelay delay;
  timer = FRAMETIME + timer;
  out->menu_a = g_unkaca68c != 0;
  out->menu_b = g_unkaca690 != 0;
  f32 x = g_unkaca684;
  f32 y = g_unkaca688;
  if (timer >= delay.time && FUN_0040268a() == 0) {
    if (x < 0.0f) {
      out->pressed[0] = 1;
      out->held[0] = 1;
    } else if (x > 0.0f) {
      out->pressed[1] = 1;
      out->held[1] = 1;
    } else if (y < 0.0f) {
      out->pressed[3] = 1;
      out->held[3] = 1;
    } else if (y > 0.0f) {
      out->pressed[2] = 1;
      out->held[2] = 1;
    }
    if (out->pressed[0] || out->pressed[1] || out->pressed[2] ||
        out->pressed[3]) {
      if (delay.time == 0.0f) {
        delay.time = 0.5f;
      } else if (delay.time == 0.5f) {
        delay.time = 0.2f;
      }
      timer = 0.0f;
    } else {
      delay.time = 0.0f;
    }
  } else if (x == 0.0f && y == 0.0f) {
    delay.time = 0.0f;
  }
}

// STUB: LEGOBATMAN 0x004ed1e0
i32 FUN_004ed1e0(i32 index, i32 *out) {
  *out = 0;
  if (WORLD == 0 || *(char **)(WORLD + 0x53b0) == 0) {
    return -1;
  }
  char *p = *(char **)(WORLD + 0x53b0);
  if (*(i32 *)(p + 0xc7c) == 0) {
    return -1;
  }
  *out = (Unk004ed1e0Help(index) == 0);
  return *(u16 *)(*(char **)(p + 0xc7c) + index * 0x74 + 0x60);
}

struct Unk5d51e0Hint;
struct Unk4e94e0Row {
  u32 w[21];
};
struct ShopStickIn {
  u8 p0, p1, p2, p3, h0, h1, h2, h3, a, b;
};
void GameCam_Blend(GAMECAMERA_s *cam, f32 duration, f32 curve, i32 mode);
extern "C" void GameAudio_PlaySfx(i32 id, void *pos, i32 a, i32 b);
extern i32 g_unk009ccce8;
extern i32 g_unk009ccd30;
void FUN_004022fc(char *shop);
void FUN_005d50f0(i16 id, f32 duration, f32 repeat);
void FUN_005d51e0(Unk5d51e0Hint *h, i32 force, i32 arg3);
void Hint_CancelCurrent(void);
i32 AddGameDebris(void *system, i32 type, nuvec_s *position);
int qrand(void);
// GLOBAL: LEGOBATMAN 0x00ac6f04
extern i16 g_unk00ac6f04;
// GLOBAL: LEGOBATMAN 0x00ac6f34
extern f32 g_unk00ac6f34;
// GLOBAL: LEGOBATMAN 0x00ac6f38
extern f32 g_unk00ac6f38;
// GLOBAL: LEGOBATMAN 0x00960a28
extern i32 g_unk00960a28;
// GLOBAL: LEGOBATMAN 0x00960a2c
extern i16 g_unk00960a2c[];
// GLOBAL: LEGOBATMAN 0x00851124
extern f32 g_unk00851124;
// GLOBAL: LEGOBATMAN 0x00851108
extern f32 g_unk00851108;
// GLOBAL: LEGOBATMAN 0x008510bc
extern f32 g_unk008510bc;
// GLOBAL: LEGOBATMAN 0x0085d0f8
extern f32 g_unk0085d0f8;
// GLOBAL: LEGOBATMAN 0x009ccca0
extern i32 g_unk009ccca0;
extern Unk004e59a0Ent *g_unk009ccd18;
extern i32 g_unk009ccd34, g_unk009ccd38;
extern f32 g_unk009ccbe4;
extern f32 g_unk009ccbe8;
extern f32 g_unk009ccc00;

static void Unk4ed2d0Debris(char *s, i32 a, i32 b, f32 scale) {
  nuvec_s v;
  v.x = *(f32 *)(s + a);
  v.y = *(f32 *)(s + a + 4) + scale;
  v.z = *(f32 *)(s + a + 8);
  AddGameDebris(*(void **)(WORLD + 0x138),
                g_unk00960a2c[qrand() % (0xffff / g_unk00960a28 + 1)], &v);
  v.x = *(f32 *)(s + b);
  v.y = *(f32 *)(s + b + 4) + scale;
  v.z = *(f32 *)(s + b + 8);
  AddGameDebris(*(void **)(WORLD + 0x138),
                g_unk00960a2c[qrand() % (0xffff / g_unk00960a28 + 1)], &v);
}

// STUB: LEGOBATMAN 0x004ed2d0
i32 FUN_004ed2d0(void) {
  f32 factor = 0.0f;
  f32 scale = 0.0f;
  char *items;
  char *grid;
  char *pos;
  i32 *cnt;
  ShopStickIn in;
  i32 moved = 0, left = 0, right = 0, cancel = 0, confirm = 0;
  i32 mode;
  char *s = *(char **)(WORLD + 0x53b0);
  if (s == 0) {
    return 1;
  }
  ShopStickEdges_Get((ShopStickEdges *)&in);
  if (*(f32 *)(s + 0xfbc) > 0.0f) {
    *(f32 *)(s + 0xfbc) = *(f32 *)(s + 0xfbc) - FRAMETIME;
    g_unk009ccbe4 = 0.0f;
  }
  if (*(i32 *)(s + 0x13ec) != 0) {
    g_unk009ccbe4 = 0.0f;
  }
  mode = g_unk009ccce8;
  if (mode == 0) {
    items = *(char **)(s + 0xc80);
    grid = s + 0x1338;
    pos = s + 0x1124;
    cnt = &g_unk009ccca0;
    if (*(f32 *)(s + 0xfbc) > 0.0f) {
      Hint_CancelCurrent();
      scale = *(f32 *)(s + 0x106c);
    } else {
      char *it = items + *(i32 *)(grid + 0xc) * 0x74;
      if (it[0x63] == 1 || *(u32 *)(it + 0x64) == 0) {
        u16 id = *(u16 *)(it + 0x60);
        if (g_unk00ac6f04 != *(i16 *)((char *)g_unk009ccd18 + id * 12)) {
          g_unk00ac6f34 = 0.0f;
          g_unk00ac6f38 = 0.0f;
          FUN_005d50f0(
              *(i16 *)((char *)g_unk009ccd18 +
                       *(u16 *)(items + *(i32 *)(s + 0x1344) * 0x74 + 0x60) *
                           12),
              6.0f, 2.0f);
        }
        FUN_005d51e0((Unk5d51e0Hint *)&g_unk00ac6f04, 1, 1);
        scale = *(f32 *)(s + 0x106c);
      } else {
        Hint_CancelCurrent();
        scale = *(f32 *)(s + 0x106c);
      }
    }
  } else if (mode == 1) {
    scale = *(f32 *)(s + 0x106c);
    items = *(char **)(s + 0xc7c);
    grid = s + 0x1354;
    pos = s + 0x1178;
    cnt = (i32 *)(s + 0x63c);
  } else if (mode == 2) {
    items = *(char **)(s + 0xc74);
    scale = *(f32 *)(s + 0x106c);
    grid = s + 0x1370;
    pos = s + 0x11cc;
    cnt = (i32 *)(s + 0x628);
  } else if (mode == 4) {
    items = *(char **)(s + 0xc88);
    scale = *(f32 *)(s + 0x106c);
    grid = s + 0x13a8;
    pos = s + 0x1274;
    cnt = &g_unk00943cd4;
  } else if (mode == 5) {
    items = *(char **)(s + 0xc8c);
    scale = *(f32 *)(s + 0x106c);
    grid = s + 0x13c4;
    pos = s + 0x12c8;
    cnt = (i32 *)(s + 0x9ac);
  } else {
    cnt = 0;
    grid = 0;
    items = 0;
    pos = 0;
  }
  if (*(f32 *)(s + 0x1328) >= 0.0f) {
    factor = *(f32 *)(s + 0x1328) - FRAMETIME;
    *(f32 *)(s + 0x1328) = factor;
    if (factor < 0.0f) {
      g_unk009ccbe4 = 0.0f;
    }
  }
  if (*(i32 *)(s + 0x13e8) != 0) {
    factor = 1.0f - *(f32 *)(s + 0x1328) / *(f32 *)(s + 0x132c);
    factor =
        1.0f -
        (NuSinApprox(0x4000 - (i32)((f64)factor * -32768.0)) + 1.0f) * 0.5f;
    if (*(i32 *)(s + 0x13e8) == 1) {
      factor = MAX(0.0f, MIN(factor, 1.0f));
      g_unk009ccbe0 = 0.0f + factor;
    } else if (*(i32 *)(s + 0x13e8) == -1) {
      factor = MAX(0.0f, MIN(factor, 1.0f));
      g_unk009ccbe0 = (f32)(1.0f + (factor * -1.0));
    }
  }
  if (g_unk009ccbd8 != 0) {
    if (g_unk009ccbd8 == 1) {
      moved = FUN_004e9d70(s, pos, grid, *cnt);
      if (*(f32 *)(s + 0x1328) == 0.0f) {
        GameAudio_PlaySfx(0x42, 0, 0, 0);
        if (moved != 0 && items != 0 &&
            items[*(i32 *)(grid + 0xc) * 0x74 + 0x62] == 0 &&
            items[*(i32 *)(grid + 0xc) * 0x74 + 0x63] == 1) {
          FUN_004022fc(s);
        }
        if (g_unk009ccce8 == 2) {
          g_unk009ccd30--;
          if (g_unk009ccd30 < 0) {
            g_unk009ccd30 = *(i32 *)(s + 0x628) - 1;
          }
          GameCam_Blend(g_unk0095f624, g_unk00851124, 0.0f, 1);
        } else if (g_unk009ccce8 == 1) {
          g_unk009ccd34--;
          if (g_unk009ccd34 < 0) {
            g_unk009ccd34 = *(i32 *)(s + 0x63c) - 1;
          }
          GameCam_Blend(g_unk0095f624, g_unk00851124, 0.0f, 1);
        } else if (g_unk009ccce8 == 4) {
          g_unk009ccd38--;
          if (g_unk009ccd38 < 0) {
            g_unk009ccd38 = g_unk00943cd4 - 1;
          }
          GameCam_Blend(g_unk0095f624, g_unk00851124, 0.0f, 1);
        }
      }
    } else if (g_unk009ccbd8 == 2) {
      moved = FUN_004e94e0(s, pos, grid, *cnt);
      if (*(f32 *)(s + 0x1328) == 0.0f) {
        GameAudio_PlaySfx(0x42, 0, 0, 0);
        if (moved != 0 && items != 0 &&
            items[*(i32 *)(grid + 0xc) * 0x74 + 0x62] == 0 &&
            items[*(i32 *)(grid + 0xc) * 0x74 + 0x63] == 1) {
          FUN_004022fc(s);
        }
        if (g_unk009ccce8 == 2) {
          g_unk009ccd30++;
          if (g_unk009ccd30 >= *(i32 *)(s + 0x628)) {
            g_unk009ccd30 = 0;
          }
          GameCam_Blend(g_unk0095f624, g_unk00851124, 0.0f, 1);
        } else if (g_unk009ccce8 == 1) {
          g_unk009ccd34++;
          if (g_unk009ccd34 >= *(i32 *)(s + 0x63c)) {
            g_unk009ccd34 = 0;
          }
          GameCam_Blend(g_unk0095f624, g_unk00851124, 0.0f, 1);
        } else if (g_unk009ccce8 == 4) {
          g_unk009ccd38++;
          if (g_unk009ccd38 >= g_unk00943cd4) {
            g_unk009ccd38 = 0;
          }
          GameCam_Blend(g_unk0095f624, g_unk00851124, 0.0f, 1);
        }
      }
    } else if (g_unk009ccbd8 == 4) {
      if (g_unk009ccce8 == 2) {
        moved = FUN_004ea600(s, pos, grid, *cnt);
      } else if (g_unk009ccce8 == 4) {
        moved = FUN_004e9d70(s, pos, grid, *cnt);
      }
      if (*(f32 *)(s + 0x1328) == 0.0f) {
        GameAudio_PlaySfx(0x42, 0, 0, 0);
        if (moved != 0 && items != 0 &&
            items[*(i32 *)(grid + 0xc) * 0x74 + 0x62] == 0 &&
            items[*(i32 *)(grid + 0xc) * 0x74 + 0x63] == 1) {
          FUN_004022fc(s);
        }
        if (g_unk009ccce8 == 2) {
          g_unk009ccd30 += 6;
          GameCam_Blend(g_unk0095f624, g_unk00851124, 0.0f, 1);
        }
      }
    } else if (g_unk009ccbd8 == 3) {
      if (g_unk009ccce8 == 2) {
        moved = FUN_004eaf10(s, pos, grid);
      } else if (g_unk009ccce8 == 4) {
        moved = FUN_004e94e0(s, pos, grid, *cnt);
      }
      if (*(f32 *)(s + 0x1328) == 0.0f) {
        GameAudio_PlaySfx(0x42, 0, 0, 0);
        if (moved != 0 && items != 0 &&
            items[*(i32 *)(grid + 0xc) * 0x74 + 0x62] == 0 &&
            items[*(i32 *)(grid + 0xc) * 0x74 + 0x63] == 1) {
          FUN_004022fc(s);
        }
        if (g_unk009ccce8 == 2) {
          g_unk009ccd30 -= 6;
          GameCam_Blend(g_unk0095f624, g_unk00851124, 0.0f, 1);
        }
      }
    }
  }
  if (*(f32 *)(s + 0x1328) < 0.0f) {
    *(i32 *)(s + 0x13e8) = 0;
    if (in.h0) {
      left = 1;
    } else if (in.h1) {
      right = 1;
    } else if (!in.h3 && !in.h2) {
      if (in.a) {
        confirm = 1;
      } else if (in.b) {
        cancel = 1;
      }
    }
  }
  if (*(i32 *)(s + 0x13ec) == 0) {
    if (left) {
      g_unk009ccbe8 = 0.0f;
      g_unk009ccc00 = 1.0f;
      g_unk009ccbec = g_unk008510bc;
      g_unk009ccbf0 = g_unk00850fa4;
      g_unk009ccbf8 = g_unk00850fa4;
      g_unk009ccbfc = g_unk008510bc;
      Unk4ed2d0Debris(s, 0x1008, 0x1050, scale);
      g_unk009ccbd8 = 1;
      *(f32 *)(s + 0x132c) = g_unk0085d0f8;
      *(i32 *)(s + 0x1330) = 2;
      *(f32 *)(s + 0x1328) = g_unk0085d0f8;
      *(f32 *)(s + 0xfbc) = g_unk0085d30c;
    } else if (right) {
      g_unk009ccbe8 = 0.0f;
      g_unk009ccc00 = 1.0f;
      g_unk009ccbec = g_unk008510bc;
      g_unk009ccbf0 = g_unk00850fa4;
      g_unk009ccbf8 = g_unk00850fa4;
      g_unk009ccbfc = g_unk008510bc;
      Unk4ed2d0Debris(s, 0x1050, 0x1008, scale);
      g_unk009ccbd8 = 2;
      *(f32 *)(s + 0x132c) = g_unk0085d0f8;
      *(i32 *)(s + 0x1330) = 1;
      *(f32 *)(s + 0x1328) = g_unk0085d0f8;
      *(f32 *)(s + 0xfbc) = g_unk0085d30c;
    }
    if (cancel) {
      *(f32 *)(s + 0x132c) = g_unk0085d0f8;
      *(f32 *)(s + 0x1328) = g_unk0085d0f8;
      *(i32 *)(s + 0x13e8) = -1;
      *(i32 *)(s + 0x1330) = 0;
      *(i32 *)(s + 0x13ec) = 1;
      GameAudio_PlaySfx(0x44, 0, 0, 0);
    }
    if (confirm) {
      FUN_004022fc(s);
    }
  }
  if (*(i32 *)(s + 0x13ec) != 0 && *(f32 *)(s + 0x1328) < 0.0f) {
    *(f32 *)(s + 0x1328) = g_unk0085d0f8;
    *(f32 *)(s + 0x132c) = g_unk0085d0f8;
    *(i32 *)(s + 0x13ec) = 0;
    *(i32 *)(s + 0x13e8) = -1;
    *(i32 *)(s + 0x1330) = 0;
    g_unk009ccd20 = -1;
    GameCam_Blend(g_unk0095f624, g_unk00851108, 0.0f, 1);
    g_unk009ccbe4 = 0.0f;
    return 1;
  }
  return 2;
}

// GLOBAL: LEGOBATMAN 0x009ccdac
extern f32 g_unk009ccdac;
// GLOBAL: LEGOBATMAN 0x009ccda8
extern i32 g_unk009ccda8;
// GLOBAL: LEGOBATMAN 0x009ccd24
extern i32 g_unk009ccd24;
// GLOBAL: LEGOBATMAN 0x009ccc08
extern i32 g_unk009ccc08;
// GLOBAL: LEGOBATMAN 0x00943e88
extern f32 g_unk00943e88;
// GLOBAL: LEGOBATMAN 0x00943d3c
extern char g_unk00943d3c[];
// GLOBAL: LEGOBATMAN 0x0085d0f8
extern f32 g_unk0085d0f8;
// GLOBAL: LEGOBATMAN 0x0085d310
extern f32 g_unk0085d310;
// GLOBAL: LEGOBATMAN 0x00ab08f0
extern i32 g_unk00ab08f0;
extern u8 *Game_CharacterSave;
extern "C" u32 CRC_ProcessStringIgnoreCase(const char *str);
void AddToCompletionPoints(u32 points);
extern "C" i32 FUN_006409e0(i32 id);
extern "C" i32 CheatUnlocked(i32 cheat);
extern "C" void UnlockCheat(i32 cheat);
extern "C" i32 Cheat_SetOn(void *cheat, i32 on, i32 unused);
extern "C" void GameAudio_PlaySfx(i32 id, void *pos, i32 a, i32 b);
void Shop_BuyCheatFx();
extern i32 g_unk00ab08d0, g_unk00ab08f8;
extern char **g_unk00960af4;
extern char *g_unk009c59cc;
extern i16 g_unk009cd6c8;
extern char **TTab;
extern char *CDataList;

// STUB: LEGOBATMAN 0x004ee0a0
i32 FUN_004ee0a0(void) {
  ShopStickIn in;
  char code[7];
  i32 down = 0, up = 0, right = 0, left = 0, confirm = 0, cancel = 0;
  char *s = *(char **)(WORLD + 0x53b0);
  if (s == 0) {
    return 1;
  }
  ShopStickEdges_Get((ShopStickEdges *)&in);
  if (*(f32 *)(s + 0x1328) >= 0.0f) {
    *(f32 *)(s + 0x1328) = *(f32 *)(s + 0x1328) - FRAMETIME;
  }
  if (*(f32 *)(s + 0x13f0) > 0.0f) {
    *(f32 *)(s + 0x13f0) = *(f32 *)(s + 0x13f0) - FRAMETIME;
  }
  if (g_unk009ccdac >= 0.0f) {
    g_unk009ccdac = g_unk009ccdac - FRAMETIME;
  }
  g_unk009ccda8 = 0;
  i32 ease = *(i32 *)(s + 0x13e8);
  if (ease != 0) {
    f32 factor = 1.0f - *(f32 *)(s + 0x1328) / *(f32 *)(s + 0x132c);
    factor =
        1.0f -
        (NuSinApprox(0x4000 - (i32)((f64)factor * -32768.0)) + 1.0f) * 0.5f;
    if (ease == 1) {
      factor = MAX(0.0f, MIN(factor, 1.0f));
      g_unk009ccbe0 = 0.0f + factor;
    } else if (ease == -1) {
      factor = MAX(0.0f, MIN(factor, 1.0f));
      g_unk009ccbe0 = (f32)(1.0f + (factor * -1.0));
    }
  }
  if (*(f32 *)(s + 0x1328) <= 0.0f) {
    g_unk009ccd24 = 0;
    *(i32 *)(s + 0x13e8) = 0;
    if (in.h0) {
      left = 1;
    } else if (in.h1) {
      right = 1;
    } else if (in.h3) {
      if (g_unk009ccdac <= 0.0f || in.p3) {
        down = 1;
      }
    } else if (in.h2) {
      if (g_unk009ccdac <= 0.0f || in.p2) {
        up = 1;
      }
    }
    if (in.a) {
      confirm = 1;
    } else if (in.b) {
      cancel = 1;
    }
    if (down) {
      g_unk009ccc08--;
      g_unk009ccdac = g_unk00943e88;
      if (g_unk009ccc08 < 0) {
        g_unk009ccc08 = 0x23;
      }
      g_unk009ccd24 = 0;
      ((char *)&g_unk00943d74)[g_unk009ccd2c] = g_unk00943d3c[g_unk009ccc08];
      GameAudio_PlaySfx(0x42, 0, 0, 0);
    } else if (up) {
      g_unk009ccc08++;
      g_unk009ccdac = g_unk00943e88;
      if (g_unk009ccc08 >= 0x24) {
        g_unk009ccc08 = 0;
      }
      g_unk009ccd24 = 0;
      ((char *)&g_unk00943d74)[g_unk009ccd2c] = g_unk00943d3c[g_unk009ccc08];
      GameAudio_PlaySfx(0x42, 0, 0, 0);
    } else if (left || right) {
      i32 col = g_unk009ccd2c;
      g_unk009ccd20 = col;
      if (left) {
        col--;
        if (col < 0) {
          col = 0;
        }
      } else {
        col++;
        if (col > 5) {
          col = 5;
        }
      }
      g_unk009ccd2c = col;
      char c = ((char *)&g_unk00943d74)[col];
      g_unk009ccd24 = 0;
      if (c == 0) {
        g_unk009ccc08 = 0;
      } else {
        for (i32 i = 0; i < 0x24; i++) {
          if (c == g_unk00943d3c[i]) {
            g_unk009ccc08 = i;
            break;
          }
        }
      }
      if (g_unk009ccd20 != g_unk009ccd2c) {
        *(i32 *)(s + 0x1330) = left ? 1 : 2;
        *(f32 *)(s + 0x1328) = g_unk0085d0f8;
        *(f32 *)(s + 0x132c) = g_unk0085d0f8;
        *(i32 *)(s + 0x13e8) = 1;
        GameAudio_PlaySfx(0x42, 0, 0, 0);
      }
    }
    if (cancel) {
      *(f32 *)(s + 0x1328) = g_unk0085d0f8;
      *(f32 *)(s + 0x132c) = g_unk0085d0f8;
      GameAudio_PlaySfx(0x44, 0, 0, 0);
      g_unk009ccd24 = 0;
      g_unk009ccc08 = 0;
      *(i32 *)(s + 0x13e8) = -1;
      *(i32 *)(s + 0x1330) = 0;
      *(i32 *)(s + 0x13ec) = 1;
    } else if (confirm) {
      i32 i;
      i32 n;
      u32 crc;
      ((char *)&g_unk00943d74)[g_unk009ccd2c] = g_unk00943d3c[g_unk009ccc08];
      *(u32 *)code = g_unk00943d74;
      *(u16 *)(code + 4) = g_unk00943d78;
      code[6] = 0;
      crc = CRC_ProcessStringIgnoreCase(code);
      for (i = 0; i < 0xc7; i++) {
        u32 e = *(u32 *)(s + 0xca0 + i * 4);
        if (e != 0 && crc == e) {
          g_unk009ccd24 = 1;
          break;
        }
      }
      if (i >= 0xc7) {
        PlaySfx("Shop_NotEnufMuny", 0);
        *(i32 *)(s + 0x1320) = 0;
      } else {
        i32 nc = *(i32 *)(s + 0x13f8);
        i32 ne = *(i32 *)(s + 0x13fc);
        if (i < nc) {
          u16 id = *(u16 *)(*(char **)(s + 0xc7c) + i * 0x74 + 0x60);
          if (Game_CharacterSave != 0 && (Game_CharacterSave[id] & 2) == 0) {
            if (FUN_006409e0(
                    *(u16 *)(*(char **)(s + 0xc7c) + i * 0x74 + 0x60)) != 0) {
              AddToCompletionPoints(g_unk00ab08d0);
            }
            PlaySfx("Shop_BuyCheat", 0);
            GameCam_HitJudder();
            NewRumbleAllPlayers(0.0f, 0.0f, 2, 1);
          } else {
            PlaySfx("Shop_NotEnufMuny", 0);
          }
          id = *(u16 *)(*(char **)(s + 0xc7c) + i * 0x74 + 0x60);
          *(char **)(s + 0x1320) = TTab[*(i32 *)(CDataList + id * 0x48)];
        } else if (i < ne) {
          n = i - nc;
          u16 id = *(u16 *)(*(char **)(s + 0xc74) + n * 0x74 + 0x60);
          if (CheatUnlocked(id) == 0) {
            UnlockCheat(id);
            *(*(char **)(s + 0xc74) + (i - *(i32 *)(s + 0x13f8)) * 0x74 +
              0x63) = 1;
            AddToCompletionPoints(g_unk00ab08f8);
            char *cp = *(char **)g_unk00960af4 + id * 0x1c + 0xf;
            if (*cp != -1 && (g_unk009c59cc[*cp * 0xc + 0x77df] & 1) == 0) {
              g_unk009c59cc[*cp * 0xc + 0x77df] |= 1;
              AddToCompletionPoints(g_unk00ab08f0);
            }
            n = i - *(i32 *)(s + 0x13f8);
            *(u32 *)(g_unk009c59cc + 0x7b98 + (n / 32) * 4) |=
                (u32)((__int64)1 << (n % 32));
            PlaySfx("Shop_BuyCheat", 0);
            GameCam_HitJudder();
            NewRumbleAllPlayers(0.0f, 0.0f, 2, 1);
          } else {
            PlaySfx("Shop_NotEnufMuny", 0);
          }
          i16 *tp =
              *(i16 **)(*(char **)(*(char **)g_unk00960af4 + id * 0x1c) + 4);
          *(char **)(s + 0x1320) = TTab[tp ? *tp : g_unk009cd6c8];
        } else if (i < *(i32 *)(s + 0x1400)) {
          n = i - ne;
          u16 id = *(u16 *)(*(char **)(s + 0xc8c) + n * 0x74 + 0x60);
          if (CheatUnlocked(id) == 0) {
            UnlockCheat(id);
            *(*(char **)(s + 0xc8c) + (i - *(i32 *)(s + 0x13fc)) * 0x74 +
              0x63) = 1;
            AddToCompletionPoints(g_unk00ab08f8);
            char *cp = *(char **)g_unk00960af4 + id * 0x1c + 0xf;
            if (*cp != -1 && (g_unk009c59cc[*cp * 0xc + 0x77df] & 1) == 0) {
              g_unk009c59cc[*cp * 0xc + 0x77df] |= 1;
              AddToCompletionPoints(g_unk00ab08f0);
            }
            n = i - *(i32 *)(s + 0x13fc);
            *(u32 *)(g_unk009c59cc + 0x7ba8 +
                     ((i - *(i32 *)(s + 0x13fc)) / 32) * 4) |=
                (u32)((__int64)1 << (n % 32));
            Cheat_SetOn(*(char **)(*(char **)g_unk00960af4 + id * 0x1c), 1, 1);
            Shop_BuyCheatFx();
          } else {
            PlaySfx("Shop_NotEnufMuny", 0);
          }
          i16 *tp =
              *(i16 **)(*(char **)(*(char **)g_unk00960af4 + id * 0x1c) + 4);
          *(char **)(s + 0x1320) = TTab[tp ? *tp : g_unk009cd6c8];
        }
        *(f32 *)(s + 0x13f0) = g_unk00943cd8;
        *(f32 *)(s + 0x1324) = g_unk0085d310;
      }
    }
  }
  if (*(i32 *)(s + 0x13ec) != 0 && *(f32 *)(s + 0x1328) < 0.0f) {
    *(f32 *)(s + 0x1328) = g_unk0085d0f8;
    *(f32 *)(s + 0x132c) = g_unk0085d0f8;
    *(i32 *)(s + 0x13ec) = 0;
    *(i32 *)(s + 0x13e8) = -1;
    *(i32 *)(s + 0x1330) = 0;
    g_unk009ccbe4 = 0.0f;
    g_unk009ccd20 = -1;
    GameCam_Blend(g_unk0095f624, 1.0f, 0.0f, 1);
    return 1;
  }
  return 2;
}

extern f32 g_unk00943d64, g_unk00943d68, g_unk00943d6c, g_unk00943d70;
extern i32 g_unk00ad6974;

// FUNCTION: LEGOBATMAN 0x004eebe0
void FUN_004eebe0(void) {
  char *s = *(char **)(WORLD + 0x53b0);
  if (s != 0 && *(i32 *)(s + 0xfc) != 0) {
    i32 i;
    i32 idx[6];
    for (i = 0; i < 6; i++) {
      f32 f;
      V3 pos;
      if (((char *)&g_unk00943d74)[i] <= 'Z' &&
          ((char *)&g_unk00943d74)[i] >= 'A') {
        idx[i] = ((char *)&g_unk00943d74)[i] - 'A';
      } else if (((char *)&g_unk00943d74)[i] <= '9' &&
                 ((char *)&g_unk00943d74)[i] >= '0') {
        idx[i] = ((char *)&g_unk00943d74)[i] - 0x16;
      } else {
        idx[i] = 0;
      }
      f = g_unk00943d64 +
          ((f32 *)(s + 0x110c))[i] * (g_unk00943d68 - g_unk00943d64);
      pos = ((V3 *)*(char **)(*(char **)(s + 0xfc) + 8))[i];
      f32 p = ((f32 *)(s + 0x110c))[i];
      pos.y = p * g_unk00943d70 + pos.y;
      FUN_004e6c90(s + 0x54, &pos.x, f, 0.0f, 0, *(u16 *)(s + 0x2b4), 0, 0.0f);
      FUN_004e6c90(s + 0x104 + idx[i] * 12, &pos.x, f, 0.0f, 0,
                   *(u16 *)(s + 0x2b4), 0, 0.0f);
      if (g_unk009ccd14 != 0 && i == g_unk009ccd2c &&
          g_unk009ccc38 == (Unk4ecaa0Fn)0x4ee0a0 && *(i32 *)(s + 0x13ec) == 0) {
        V3 pos2 = pos;
        f32 t = *(f32 *)(s + 0x132c) == 0.0f
                    ? 1.0f
                    : 1.0f - *(f32 *)(s + 0x1328) / *(f32 *)(s + 0x132c);
        t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
        if (t > 0.0f) {
          pos.y =
              (f32)(pos.y + (f64)0.1f + (g_unk00ad6974 != 0 ? 0.005f : 0.0f));
          FUN_004e6c90(s + 0x6c, &pos.x, g_unk00943d6c, 0.0f, 0,
                       *(u16 *)(s + 0x2b4), 0, 0.0f);
          pos.y =
              (f32)(pos2.y - (f64)0.12f - (g_unk00ad6974 != 0 ? 0.005f : 0.0f));
          FUN_004e6c90(s + 0x6c, &pos.x, g_unk00943d6c, 0.0f, 0,
                       (u16)(*(u16 *)(s + 0x2b4) + 0x8000), 0x8000, 0.0f);
        }
      }
    }
  }
}

static i32 g_unk009ccc2c = 0;
extern i32 g_unk009ccdb0, g_unk009ccdb4;

// STUB: LEGOBATMAN 0x004eef50
i32 FUN_004eef50(i32 x) {
  char *s = *(char **)(WORLD + 0x53b0);
  i32 entry = g_unk009ccce8;
  i32 picked = entry;
  i32 selection = -1;
  i32 cancel = 0;
  if (s == 0) {
    return 0;
  }
  ShopStickEdges in;
  ShopStickEdges_Get(&in);
  if (*(f32 *)(s + 0x1328) >= 0.0f) {
    *(f32 *)(s + 0x1328) -= FRAMETIME;
    g_unk009ccbe4 = 0.0f;
  }
  if (*(i32 *)(s + 0x13ec) != 0) {
    g_unk009ccbe4 = 0.0f;
  }
  g_unk009ccdb4 = 0;
  Hint_CancelCurrent();
  *(f32 *)(s + 0xfbc) = 0.2f;
  if (*(f32 *)(s + 0x1328) < 0.0f) {
    if (in.pressed[0]) {
      picked = g_unk009ccce8 - 1;
      if (picked < 0) {
        picked = 5;
      }
    } else if (in.pressed[1]) {
      picked = g_unk009ccce8 + 1;
      if (picked >= 6) {
        picked = 0;
      }
    } else if (in.menu_a) {
      selection = g_unk009ccce8;
    } else if (in.menu_b) {
      cancel = 1;
    }
  }
  if (picked != entry) {
    g_unk009ccdb0 = 0;
    g_unk009ccd20 = g_unk009ccce8;
    g_unk009ccce8 = picked;
    if (picked < 0) {
      g_unk009ccce8 = 0;
    } else if (picked > 5) {
      g_unk009ccce8 = 5;
    }
    *(f32 *)(s + 0x132c) = 0.001f;
    *(f32 *)(s + 0x1328) = 0.001f;
    *(i32 *)(s + 0x1330) = 0;
    GameAudio_PlaySfx(0x42, 0, 0, 0);
    g_unk009ccbe4 = 0.0f;
    GameCam_Blend(g_unk0095f624, 0.3f, 0.0f, 1);
  }
  if (selection != -1) {
    if (selection != g_unk009ccce8) {
      g_unk009ccce8 = selection;
      GameAudio_PlaySfx(0x42, 0, 0, 0);
      g_unk009ccbe4 = 0.0f;
    }
    *(f32 *)(s + 0x132c) = 0.001f;
    *(f32 *)(s + 0x1328) = 0.001f;
    *(i32 *)(s + 0x1330) = 0;
    g_unk009ccd20 = g_unk009ccce8;
    g_unk009ccce8 = -1;
    g_unk009ccdb0 = 1;
    GameAudio_PlaySfx(0x43, 0, 0, 0);
    GameCam_Blend(g_unk0095f624, 0.6f, 0.0f, 1);
    g_unk009ccbe4 = 0.0f;
  }
  if (cancel != 0) {
    *(f32 *)(s + 0x132c) = 0.001f;
    *(i32 *)(s + 0x13ec) = 1;
    *(f32 *)(s + 0x1328) = 0.001f;
    *(i32 *)(s + 0x1330) = 0;
    g_unk009ccd20 = g_unk009ccce8;
    g_unk009ccce8 = -1;
    GameAudio_PlaySfx(0x44, 0, 0, 0);
  }
  if (*(f32 *)(s + 0x1328) >= 0.0f) {
    i32 last = g_unk009ccd20;
    if ((last != g_unk009ccce8 || g_unk009ccc2c != 0) && g_unk009ccdb0 == 0) {
      f32 phase = *(f32 *)(s + 0x1328) / *(f32 *)(s + 0x132c);
      f32 factor = 1.0f - phase;
      factor = (f32)(1.0 -
                     ((f64)NuSinApprox(0x4000 - (i32)((f64)factor * -32768.0)) +
                      1.0) *
                         0.5);
      f32 forward =
          (f32)(1.0 - ((f64)NuSinApprox(0x4000 - (i32)((f64)phase * -32768.0)) +
                       1.0) *
                          0.5);
      if (last != -1 && last <= 6) {
        factor = MAX(0.0f, MIN(factor, 1.0f));
        *(f32 *)(s + 0x10f4 + last * 4) = (*(f32 *)(s + 0x10c4 + last * 4) -
                                           *(f32 *)(s + 0x10dc + last * 4)) *
                                              factor +
                                          *(f32 *)(s + 0x10dc + last * 4);
        forward = MAX(0.0f, MIN(forward, 1.0f));
        *(f32 *)(s + 0x10ac + last * 4) = (*(f32 *)(s + 0x107c + last * 4) -
                                           *(f32 *)(s + 0x1094 + last * 4)) *
                                              forward +
                                          *(f32 *)(s + 0x1094 + last * 4);
      }
      if (g_unk009ccce8 != -1 && last != -1) {
        factor = MAX(0.0f, MIN(factor, 1.0f));
        *(f32 *)(s + 0x10f4 + g_unk009ccce8 * 4) =
            (*(f32 *)(s + 0x10dc + g_unk009ccce8 * 4) -
             *(f32 *)(s + 0x10c4 + g_unk009ccce8 * 4)) *
                factor +
            *(f32 *)(s + 0x10c4 + g_unk009ccce8 * 4);
        forward = MAX(0.0f, MIN(forward, 1.0f));
        *(f32 *)(s + 0x10ac + g_unk009ccce8 * 4) =
            (*(f32 *)(s + 0x1094 + g_unk009ccce8 * 4) -
             *(f32 *)(s + 0x107c + g_unk009ccce8 * 4)) *
                forward +
            *(f32 *)(s + 0x107c + g_unk009ccce8 * 4);
      }
    }
  } else {
    g_unk009ccc2c = 0;
  }
  if (g_unk009ccdb0 != 0 && *(f32 *)(s + 0x1328) <= 0.0f) {
    g_unk009ccbe0 = 0.0f;
    g_unk009ccce8 = g_unk009ccd20;
    g_unk009ccdb0 = 0;
    g_unk009ccc90++;
    if (*(u8 *)(s + g_unk009ccce8 * 0x74 + 0xa1e) == 3) {
      g_unk009ccd00[g_unk009ccc90] = g_unk009ccc38;
      *(f32 *)(s + 0x132c) = 0.001f;
      *(f32 *)(s + 0x1328) = 0.001f;
      *(i32 *)(s + 0x13e8) = 1;
      *(i32 *)(s + 0x1330) = 0;
      *(i32 *)(s + 0x1320) = 0;
      g_unk009ccd20 = -1;
      g_unk009ccc38 = (Unk4ecaa0Fn)0x4ee0a0;
      g_unk009ccc18[++g_unk009ccca4] = g_unk009ccc88;
      g_unk009ccc88 = Unk004e68c0;
      g_unk009ccc10 = (i32)FUN_004eebe0;
    } else {
      *(f32 *)(s + 0x132c) = 0.001f;
      *(i32 *)(s + 0x13e8) = 1;
      *(f32 *)(s + 0x1328) = 0.001f;
      *(i32 *)(s + 0x1330) = 0;
      g_unk009ccd00[g_unk009ccc90] = g_unk009ccc38;
      g_unk009ccc38 = (Unk4ecaa0Fn)0x4ed2d0;
      g_unk009ccc18[++g_unk009ccca4] = g_unk009ccc88;
      g_unk009ccc88 = DrawSubItemMenu2D;
      g_unk009ccc10 = (i32)FUN_004ec990;
    }
  }
  if (*(i32 *)(s + 0x13ec) != 0 && *(f32 *)(s + 0x1328) < 0.0f) {
    g_unk009ccc38 = 0;
    return 0;
  }
  return 2;
}

// FUNCTION: LEGOBATMAN 0x004ef7a0
i32 FUN_004ef7a0(i32 a) {
  char *p = *(char **)(WORLD + 0x53b0);
  if (p == 0) {
    return 0;
  }
  *(i32 *)(p + 0x1334) = a;
  if (a == -1) {
    return 0;
  }
  g_unk009ccce8 = a;
  g_unk009ccd20 = a;
  g_unk009ccd1c = g_unk008510d4;
  g_unk009ccbe0 = 0.0f;
  i32 i = g_unk009ccc90 + 1;
  *(f32 *)(p + 0x1328) = 0.0f;
  *(i32 *)(p + 0x13e8) = 0;
  g_unk009ccd00[i] = 0;
  g_unk009ccc90 = i;
  i = g_unk009ccca4 + 1;
  g_unk009ccc18[i] = 0;
  g_unk009ccca4 = i;
  g_unk009ccbd8 = 0;
  if (*(u8 *)(p + g_unk009ccce8 * 0x74 + 0xa1e) == 3) {
    if (*(i32 *)(p + 0xfc) == 0) {
      return 0;
    }
    *(i32 *)(p + 0x1320) = 0;
    g_unk009ccd20 = -1;
    g_unk009ccc38 = (Unk4ecaa0Fn)0x4ee0a0;
    g_unk009ccc10 = 0x4eebe0;
    g_unk009ccc88 = (void (*)())0x4e68c0;
    return 1;
  }
  g_unk009ccc38 = (Unk4ecaa0Fn)0x4ed2d0;
  g_unk009ccc10 = (i32)FUN_004ec990;
  g_unk009ccc88 = DrawSubItemMenu2D;
  return 1;
}

extern f32 g_unk00943d34, g_unk00943d38;
extern f32 g_unk009ccc28;

// FUNCTION: LEGOBATMAN 0x004ef8e0
i32 FUN_004ef8e0(i32 x) {
  char *s = *(char **)(WORLD + 0x53b0);
  if (s == 0) {
    return 1;
  }
  FUN_004e5d80((ShopObj *)s);
  g_unk009ccbe8 = 0.0f;
  g_unk009ccbec = 0.4f;
  g_unk009ccbf0 = 0.8f;
  g_unk009ccbf8 = 0.8f;
  g_unk009ccbfc = 0.4f;
  g_unk009ccc00 = 0.0f;
  if (g_unk009ccbe4 < 1.0f) {
    g_unk009ccbe4 += FRAMETIME * 2.0f;
    if (g_unk009ccbe4 > 1.0f) {
      g_unk009ccbe4 = 1.0f;
    }
  }
  g_unk009ccc28 = SeekLinearF(g_unk009ccc28, 1.0f, (f32)(FRAMETIME * 3.0));
  *(f32 *)(s + 0x106c) = g_unk00943d34;
  *(f32 *)(s + 0x1068) = g_unk00943d38;
  if (g_unk009ccc38 == 0 || g_unk00acb6c0 != 0) {
    if (g_unk00acb6c0 != 0) {
      g_unk00acb6c0 = 0;
      g_unk009ccc38 = (Unk4ecaa0Fn)g_unk009ccc34;
      for (i32 i = 0; i < 3; i++) {
        g_unk009ccc18[i] = (void (*)())g_unk009ccc94[i];
        g_unk009ccd00[i] = (Unk4ecaa0Fn)g_unk009ccc3c[i];
      }
      g_unk009ccc88 = (void (*)())g_unk009ccd10;
      g_unk009ccc10 = g_unk009ccc0c;
      g_unk009ccc90 = g_unk009ccc24;
      g_unk009ccca4 = g_unk009ccc8c;
      g_unk009ccce8 = g_unk009ccc30;
      *(f32 *)(s + 0x1104) = *(f32 *)(s + 0x13e0);
      *(f32 *)(s + 0x10bc) = *(f32 *)(s + 0x13e4);
    } else {
      i32 picked = g_unk009ccd20;
      *(f32 *)(s + 0x132c) = 0.001f;
      *(i32 *)(s + 0x13ec) = 0;
      *(f32 *)(s + 0x1328) = 0.001f;
      *(i32 *)(s + 0x1330) = 0;
      g_unk009ccc38 = FUN_004eef50;
      g_unk009ccc2c = 1;
      g_unk009ccce8 = picked;
      g_unk009ccd20 = 0;
      g_unk009ccc88 = (void (*)())0x4e8b10;
      g_unk009ccc90 = 0;
      g_unk009ccca4 = 0;
      g_unk009ccd00[0] = 0;
      g_unk009ccc18[0] = 0;
    }
  }
  return FUN_004ecaa0(x, s) != 0;
}

struct InteractiveDisplayManager {
  static void *IsDisplayOfClassRegistered(char const *name);
};
extern i32 g_unk009ccd14;
extern i32 g_unk009ccce8;
extern i32 g_unk00943ccc, g_unk00943cd0, g_unk00943cc4, g_unk00943cc8;
extern i8 *GameCam;
void FUN_00401c99(char *p, i32 a);
void FUN_004eebe0(void);
void FUN_004ec4d0(void);
void FUN_004ec710(void);
void FUN_004ec310(void);
void SetLevelLights(void *set, f32 scale);

// FUNCTION: LEGOBATMAN 0x004efba0
void FUN_004efba0(char *w) {
  char *p = *(char **)(w + 0x53b0);
  if (p == 0) {
    return;
  }
  if (InteractiveDisplayManager::IsDisplayOfClassRegistered("ShopComputer") !=
      0) {
    return;
  }
  if (g_unk009ccd14 != 0) {
    if (g_unk009ccc10 != 0) {
      ((void (*)())g_unk009ccc10)();
    }
    FUN_00401c99(p, g_unk009ccce8);
  } else if (g_unk00943ccc != -1 && GameCam[1] == g_unk00943ccc) {
    FUN_004eebe0();
  } else if (g_unk00943cd0 != -1 && GameCam[1] == g_unk00943cd0) {
    FUN_004ec4d0();
  } else if (g_unk00943cc4 != -1 && GameCam[1] == g_unk00943cc4) {
    FUN_004ec710();
  } else if (g_unk00943cc8 != -1 && GameCam[1] == g_unk00943cc8) {
    FUN_004ec310();
  }
  SetLevelLights(*(void **)(w + 0x2af4), 1.0f);
}

// GLOBAL: LEGOBATMAN 0x009cd878
extern "C" i16 g_unk009cd878;
// GLOBAL: LEGOBATMAN 0x009cd8bc
extern "C" i16 g_unk009cd8bc;
// GLOBAL: LEGOBATMAN 0x009cd8c0
extern i16 g_unk009cd8c0;
// GLOBAL: LEGOBATMAN 0x009cd8f4
extern i16 g_unk009cd8f4;
// GLOBAL: LEGOBATMAN 0x009cd8f8
extern "C" i16 g_unk009cd8f8;
// GLOBAL: LEGOBATMAN 0x009cda70
extern "C" i16 g_unk009cda70;
// GLOBAL: LEGOBATMAN 0x00aca818
extern u8 HubMissionActive0;
// GLOBAL: LEGOBATMAN 0x00aca819
extern u8 HubMissionActive1;

void DrawPlayerIconPrompts(i32 active0, i32 select0, f32 alpha0, i32 other0,
                           i32 back0, i32 alternate0, i32 selecting0,
                           i32 active1, i32 select1, f32 alpha1, i32 other1,
                           i32 back1, i32 alternate1, i32 selecting1);

// FUNCTION: LEGOBATMAN 0x004efca0
void FUN_004efca0(void) {
  i32 select = -1;
  i32 back = -1;
  f32 alpha = 1.0f;
  char *s = *(char **)(WORLD + 0x53b0);
  if (s == 0) {
    return;
  }
  if (g_unk009ccc38 == FUN_004eef50) {
    back = g_unk009cd878;
    select = g_unk009cd8bc;
  } else if (g_unk009ccc38 == (Unk4ecaa0Fn)FUN_004ed2d0) {
    if (g_unk009ccce8 == 4) {
      select = g_unk009cd8f4;
    } else {
      select = g_unk009cd8f8;
    }
    if (!FUN_004ecb80(s)) {
      alpha = 0.25f;
    }
    back = g_unk009cd8c0;
  } else if (g_unk009ccc38 == (Unk4ecaa0Fn)FUN_004ee0a0) {
    back = g_unk009cd8c0;
    select = g_unk009cd8bc;
  }
  if (select != -1 || back != -1) {
    DrawPlayerIconPrompts(HubMissionActive0, select, alpha, -1, back, -1,
                          g_unk009cda70, HubMissionActive1, select, alpha, -1,
                          back, -1, g_unk009cda70);
  }
}

struct Unk004efda0Obj {
  char pad0[8];
  V3 *pos;
};
struct Unk004efda0List {
  i16 count;
  char pad2[6];
  V3 *points;
};

// FUNCTION: LEGOBATMAN 0x004efda0
i32 FUN_004efda0(V3 *pos, V3 *target) {
  char *p = *(char **)(WORLD + 0x53b0);
  if (p == 0) {
    return 0;
  }
  i32 mode = ((ShopSub *)p)->mode;
  if (mode != -1) {
    Unk004efda0Obj *obj;
    if (mode == 1) {
      obj = *(Unk004efda0Obj **)(p + 0x630);
    } else if (mode == 4) {
      obj = *(Unk004efda0Obj **)(p + 0x644);
    } else if (mode == 2) {
      obj = *(Unk004efda0Obj **)(p + 0x610);
      Unk004efda0List *list = *(Unk004efda0List **)(p + 0x614);
      if (list != 0 && g_unk009ccd30 < list->count) {
        if (target != 0) {
          *target = list->points[g_unk009ccd30];
        }
        if (pos != 0) {
          *pos = *obj->pos;
        }
        return 1;
      }
    } else if (mode == 3) {
      obj = *(Unk004efda0Obj **)(p + 0x100);
    } else {
      return 0;
    }
    if (obj == 0) {
      return 0;
    }
    if (pos != 0) {
      *pos = obj->pos[0];
    }
    if (target != 0) {
      *target = obj->pos[1];
    }
    return 1;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004efee0
void Unk_004efee0(void) {}
