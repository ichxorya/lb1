// batman/, file unknown: credits / titles scene (0x004a6c60..0x004aacb0).

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nu3d/nucamera.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "batman_types.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004a6270
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004a6330
static f32 NuCosApprox(i32 angle);

struct V3 {
  int x, y, z;
};
extern V3 g_credits_v[6];
void FUN_006eaf90(V3 *a0, V3 *a1, V3 *a2, V3 *a3, V3 *a4, V3 *a5);
// FUNCTION: LEGOBATMAN 0x004a6350
static void FUN_004a6350(V3 *a0, V3 *a1, V3 *a2, V3 *a3, V3 *a4, V3 *a5) {
  g_credits_v[0] = *a0;
  g_credits_v[1] = *a2;
  g_credits_v[2] = *a4;
  g_credits_v[3] = *a1;
  g_credits_v[4] = *a3;
  g_credits_v[5] = *a5;
  FUN_006eaf90(a0, a1, a2, a3, a4, a5);
}

struct Unk4a84c0Vec {
  f32 x, y, z;
};
i32 NuRndrSetAmbientLightPS(nuvec_s *colour);
// GLOBAL: LEGOBATMAN 0x029f1b40
extern Unk4a84c0Vec g_unk029f1b40;

// FUNCTION: LEGOBATMAN 0x004a6440
static __declspec(noinline) i32 Unk_004a6440(Unk4a84c0Vec *colour) {
  g_unk029f1b40 = *colour;
  return NuRndrSetAmbientLightPS((nuvec_s *)colour);
}

// Keeps Unk_004a6440 alive and static until its caller is in this file.
i32 Unk_InlineUser_004a6440(Unk4a84c0Vec *colour) {
  return Unk_004a6440(colour);
}

// FUNCTION: LEGOBATMAN 0x004a6470
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Episode data entries indexed by WORLDINFO_s::i2974; bit 0 of +0x1b
// selects hero vs villain.
struct EDATA_s {
  u8 pad0[0x1b];
  u8 flags1b; // 0x1b
  u8 pad1[0x20 - 0x1c];
};

struct Unk_LastAData {
  u8 pad0[0x8e];
  char b8e; // 0x8e
};

// GLOBAL: LEGOBATMAN 0x00ad11c0
extern EDATA_s *EDataList;
// GLOBAL: LEGOBATMAN 0x00ad11c4
extern i32 EPISODECOUNT;
// GLOBAL: LEGOBATMAN 0x00aca558
extern Unk_LastAData *LastAData;

// GLOBAL: LEGOBATMAN 0x009ca3f0
extern nuhspecial_s Credits_Specials[];
// GLOBAL: LEGOBATMAN 0x009ca954
extern i32 Credits_SpecialCount;
// GLOBAL: LEGOBATMAN 0x00aca840
extern f32 g_unk_00aca840;
// GLOBAL: LEGOBATMAN 0x00aca844
extern f32 g_unk_00aca844;

void NuSpecialSetVisibility(nuhspecial_s *special, i32 visible);

struct Unk4a64e0Entry {
  i16 id;
  u8 b2;
  u8 b3;
};
extern Unk4a64e0Entry g_unk009ca018[];
extern i32 g_unk009ca950;
extern i16 g_unk00ab36f8[];

// GLOBAL: LEGOBATMAN 0x00a958b8
extern VARIPTR g_unk00a958b8;
// GLOBAL: LEGOBATMAN 0x00a958bc
extern VARIPTR g_unk00a958bc;
// GLOBAL: LEGOBATMAN 0x00a958c0
extern VARIPTR g_unk00a958c0;
// GLOBAL: LEGOBATMAN 0x00935480
extern i32 g_unk00935480;

// Annotated where the class is defined (unk_00512060.cpp).
struct LoadScreenDisplay {
  static i32 m_bForceAllVisible;
};

// FUNCTION: LEGOBATMAN 0x004a64a0
i32 Unk_004a64a0(void) { return g_unk00a958bc.addr - g_unk00a958b8.addr; }

// FUNCTION: LEGOBATMAN 0x004a64b0
i32 Unk_004a64b0(void) { return g_unk00a958c0.addr - g_unk00a958b8.addr; }

// FUNCTION: LEGOBATMAN 0x004a64c0
i32 Unk_004a64c0(void) { return g_unk00935480; }

// FUNCTION: LEGOBATMAN 0x004a64d0
void Unk_004a64d0(void) { LoadScreenDisplay::m_bForceAllVisible = 1; }

// FUNCTION: LEGOBATMAN 0x004a64e0
static i32 Unk_AddCreditEntry(i32 id, u8 flag) {
  i32 count;
  i32 i;
  if (id == -1) {
  full:
    return 0;
  }
  count = g_unk009ca950;
  if (count >= 0x30) {
    goto full;
  }
  if (count < 2) {
    g_unk00ab36f8[count] = (i16)id;
  }
  for (i = 0; i < count; i++) {
    if (g_unk009ca018[i].id == id) {
      return 0;
    }
  }
  g_unk009ca018[count].id = (i16)id;
  g_unk009ca018[count].b2 = 1;
  g_unk009ca018[count].b3 = flag;
  count++;
  g_unk009ca950 = count;
  g_unk009ca018[count].id = -1;
  return 1;
}

struct Unk4a6580Area {
  char dir[0x40];
  char file[0x78 - 0x40];
  i16 s78; // text id
  i16 s7a;
  union {
    u32 flags; // 0x7c
    struct {
      u32 : 2;
      u32 bonus_area : 1;
    };
  };
  u8 pad80[0x8e - 0x80];
  i8 b8e;
  u8 pad8f[0xa0 - 0x8f];
  i16 first_line; // 0xa0
  u8 line_count;  // 0xa2
  u8 pada3[0xac - 0xa3];
  Unk4a64e0Entry *hub_ids;
  void *player_item_types; // 0xb0
  u8 padb4[0xbc - 0xb4];
};
struct Unk4a6580Coll {
  u8 *list;
  u16 pad4;
  u16 count;
};
struct Unk4a84c0Cd2 {
  u8 pad0[0xa8];
  f32 fa8;
  f32 fac;
  u8 padb0[0x221 - 0xb0];
  i8 b221;
};
struct Unk4a6580Cdata {
  u32 f0;
  u32 flags;
  u32 f8;
  u32 fc;
  i32 f10;
  u8 pad14[0x24 - 0x14];
  Unk4a84c0Cd2 *p24;
  u8 pad28[0x34 - 0x28];
  f32 f34;
  u8 pad38[0x48 - 0x38];
};
struct Unk4a6580Gc {
  i32 f0;
  u8 pad4[0x140 - 4];
  i32 f140;
  u8 pad144[0x158 - 0x144];
  u32 f158;
  u8 pad15c[0x214 - 0x15c];
  i8 b214;
  u8 pad215[0x240 - 0x215];
};
struct Unk4a6580Arcade {
  u32 f0;
  u32 f4;
  u32 f8;
};
struct Unk4a6580Coll;
struct COLLECTION_s;
struct EXTRAMODEL_s;

// GLOBAL: LEGOBATMAN 0x009c90a4
extern i32 g_unk009c90a4;
// GLOBAL: LEGOBATMAN 0x0093f550
extern i8 g_unk0093f550;
// GLOBAL: LEGOBATMAN 0x0093f4f8
extern Unk4a6580Arcade g_unk0093f4f8[];
// GLOBAL: LEGOBATMAN 0x009ca014
extern i32 g_unk009ca014;
// GLOBAL: LEGOBATMAN 0x009ca158
extern i32 g_unk009ca158;
// GLOBAL: LEGOBATMAN 0x009ca1dc
extern i32 g_unk009ca1dc;
// GLOBAL: LEGOBATMAN 0x00aca554
extern Unk4a6580Area *g_unk00aca554_ad;
// GLOBAL: LEGOBATMAN 0x00acb81c
extern Unk4a6580Cdata *g_unk00acb81c;
// GLOBAL: LEGOBATMAN 0x00acb82c
extern Unk4a6580Gc *g_unk00acb82c;
// GLOBAL: LEGOBATMAN 0x00acb834
extern u32 g_unk00acb834;
// GLOBAL: LEGOBATMAN 0x009363ac
extern EXTRAMODEL_s *g_unk009363ac;
// GLOBAL: LEGOBATMAN 0x009c591c
extern char g_unk009c591c[];
// GLOBAL: LEGOBATMAN 0x00ab3960
extern char *g_unk00ab3960[8];
extern "C" i32 Collection_Got(i32 id);
i32 FUN_00640aa0(void *list, u32 mask, u32 value, void *out, void *a, void *b,
                 i32 c);
i32 Ability_InModelList(APICHARACTERMODELLIST_s *list, u32 ability, i32 *index);
void ExtraModels_MakeList(APICHARACTERMODELLIST_s *models, i32 count,
                          EXTRAMODEL_s *extra, i16 *out, i32 max);
i32 FUN_006204d0(u32 mask, u8 *list, i32 flag);
Unk4a6580Coll *VehicleArea_GetCollection(Unk4a6580Area *area);
void Unk_004a6260(i32 a);
void Unk_004a6260(i32 a, i32 b);

// Free-play roster builder (older, three-argument form of saga's
// MakeFreePlayModelList): fills the g_unk009ca018 model list, then orders it
// by category flag.
// FUNCTION: LEGOBATMAN 0x004a6580
void FUN_004a6580(i32 model1, i32 model2, i32 area, i32 level, i32 mode) {
  i32 idx;
  u32 flags;
  i32 i;
  i32 models[2];
  Unk4a64e0Entry tmp[0x30];
  i16 extra[16];
  i16 ids[328];
  if (g_unk00960894 != 0 && g_unk00960894->area != 0 &&
      (((Unk4a6580Area *)g_unk00960894->area)->flags & 0x40) != 0 &&
      g_unk009c90a4 != 0)
    flags = g_unk0093f4f8[g_unk0093f550].f0;
  else
    flags = 0;
  g_unk009ca950 = 0;
  g_unk009ca014 = 0;
  g_unk009ca158 = 0;
  if (model1 == -1) {
    model2 = -1;
    model1 = -1;
  }
  models[0] = model1;
  models[1] = model2;
  if ((g_unk00aca554_ad[area].flags & 5) == 5) {
    for (i = 0; i < 2; i++) {
      if (models[i] != -1)
        Unk_AddCreditEntry(models[i], 4);
    }
    if (g_unk009ca1dc != 0)
      FUN_00640aa0(g_unk009c591c, 0x4000000, 0x4000000, ids, 0, 0, 1);
    else
      FUN_00640aa0(g_unk009c591c, 0x4000000, 0x4000000, ids, 0, 0, 0);
    for (i = 0; ids[i] != -1; i++)
      Unk_AddCreditEntry(ids[i], 0);
    g_unk00ab36f8[1] = g_unk009ca950 == 1 ? g_unk00ab36f8[0] : g_unk00ab36f8[1];
    g_unk00ab36f8[2] = -1;
  } else {
    for (i = 0; i < 2; i++) {
      i32 m = models[i];
      if (m == -1) {
        char *p = g_unk00ab3960[i];
        if (p == 0)
          continue;
        m = *(i16 *)(p + 0x15b0);
      }
      Unk_AddCreditEntry(m, 4);
    }
    if (g_unk009ca950 == 1) {
      g_unk00ab36f8[1] = g_unk00ab36f8[0];
      g_unk00ab36f8[2] = -1;
    } else {
      g_unk00ab36f8[g_unk009ca950] = -1;
    }
  }
  if (area != -1 && (flags & 8) == 0) {
    Unk4a64e0Entry *e = g_unk00aca554_ad[area].hub_ids;
    if (e != 0) {
      while (e->id != -1) {
        Unk_AddCreditEntry(e->id, e->b3);
        g_unk009ca014++;
        e++;
      }
    }
  }
  if ((g_unk00aca554_ad[area].flags & 1) != 0) {
    i16 second;
    if ((g_unk00aca554_ad[area].flags & 4) != 0) {
      second = g_unk00ab36f8[1];
      if (second == -1 || (g_unk00acb81c[second].flags & 0x4000000) == 0 ||
          Collection_Got(second) == 0)
        g_unk00ab36f8[1] = g_unk00ab36f8[0];
    } else {
      Unk4a6580Coll *c;
      i32 n;
      i32 bonus;
      second = g_unk00ab36f8[1];
      if (second == -1 || (g_unk00acb81c[second].flags & 0x2000) == 0 ||
          Collection_Got(second) == 0)
        g_unk00ab36f8[1] = g_unk00ab36f8[0];
      c = VehicleArea_GetCollection(&g_unk00aca554_ad[area]);
      i32 k = 0;
      for (n = 0; n < c->count; n++)
        ids[k++] = *(i16 *)(c->list + n * 0x1c);
      ids[k] = -1;
      i32 m = ids[0];
      if (m != -1) {
        i16 *ip = ids;
        bonus = g_unk009ca158;
        do {
          if (Unk_AddCreditEntry(m, 0) != 0)
            bonus++;
          m = *++ip;
        } while (m != -1);
        g_unk009ca158 = bonus;
      }
    }
  } else {
    u32 bit = 1;
    for (i32 i = 0; i < 32; i++, bit <<= 1) {
      if ((g_unk00acb834 & bit) == 0)
        continue;
      if (Ability_InModelList((APICHARACTERMODELLIST_s *)g_unk009ca018, bit,
                              &idx) != 0) {
        ((void (*)(i32, i32))Unk_004a6260)(
            i, g_unk00acb81c[g_unk009ca018[idx].id].fc);
      } else {
        i32 r;
        ((void (*)(i32))Unk_004a6260)(i);
        r = FUN_006204d0(bit, (u8 *)g_unk009ca018, 0);
        if (r != -1 && Unk_AddCreditEntry(r, 8) != 0)
          g_unk009ca158 += 1;
      }
    }
  }
  ExtraModels_MakeList((APICHARACTERMODELLIST_s *)g_unk009ca018, g_unk009ca950,
                       g_unk009363ac, extra, 16);
  for (i = 0; extra[i] != -1; i++) {
    if (Unk_AddCreditEntry(extra[i], 2) != 0)
      g_unk009ca158++;
  }
  {
    i32 n;
    i32 k = 0;
    NuMemCpy(tmp, g_unk009ca018, g_unk009ca950 * 4);
    n = g_unk009ca950;
    for (i = 0; i < n; i++) {
      if (tmp[i].b3 & 0x10)
        g_unk009ca018[k++] = tmp[i];
    }
    for (i = 0; i < n; i++) {
      u8 c = tmp[i].b3;
      if ((c & 0x10) == 0 && (c == 4 || c == 2))
        g_unk009ca018[k++] = tmp[i];
    }
    for (i = 0; i < n; i++) {
      u8 c = tmp[i].b3;
      if ((c & 0x10) == 0) {
        if (c == 8) {
          g_unk009ca018[k++] = tmp[i];
        } else if (c == 0 && g_unk00acb82c[tmp[i].id].f140 != 0) {
          tmp[i].b3 = 8;
          g_unk009ca018[k++] = tmp[i];
        }
      }
    }
    for (i = 0; i < n; i++) {
      u8 c = tmp[i].b3;
      if ((c & 0x10) == 0 && c == 0)
        g_unk009ca018[k++] = tmp[i];
    }
    for (i = 0; i < n; i++) {
      u8 c = tmp[i].b3;
      if ((c & 0x10) == 0 && c == 1)
        g_unk009ca018[k++] = tmp[i];
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004a6c60
void Credits_Init_Game(WORLDINFO_s *world) {
  char name[64];

  if (world->scn148 != 0 && world->i2974 != -1) {
    Credits_SpecialCount = 0;
    for (i32 j = 0; j < 3; j++) {
      for (i32 i = 0; i < 6; i++) {
        if (EDataList[world->i2974].flags1b & 1)
          NuSPrintf(name, "hero_%i", i + 1);
        else
          NuSPrintf(name, "villain_%i", i + 1);
        if (NuSpecialFind(world->scn148,
                          &Credits_Specials[Credits_SpecialCount], name,
                          1) != 0)
          NuSpecialSetVisibility(&Credits_Specials[Credits_SpecialCount], 0);
        Credits_SpecialCount++;
      }
    }
  }
  g_unk_00aca840 = g_unk_00aca844 = 0.0f;
}

// GLOBAL: LEGOBATMAN 0x0085ad44
extern i32 g_unk0085ad44;
void Unk_00402725(void);

// FUNCTION: LEGOBATMAN 0x004a6dc0
static void Titles_GetName(char *name, char *name2) {
  switch (Text_Language) {
  case 5:
    NuStrCpy(name, "titles_french");
    if (name2 != 0)
      NuStrCpy(name2, "titles2_french");
    break;
  case 4:
    NuStrCpy(name, "titles_german");
    if (name2 != 0)
      NuStrCpy(name2, "titles2_german");
    break;
  case 7:
    NuStrCpy(name, "titles_italian");
    if (name2 != 0)
      NuStrCpy(name2, "titles2_italian");
    break;
  case 6:
    NuStrCpy(name, "titles_spanish");
    if (name2 != 0)
      NuStrCpy(name2, "titles2_spanish");
    break;
  case 10:
    NuStrCpy(name, "titles_danish");
    if (name2 != 0)
      NuStrCpy(name2, "titles2_danish");
    break;
  default:
    if (Text_Language == 3) {
      NuStrCpy(name, "titles_us");
      if (name2 != 0)
        NuStrCpy(name2, "titles2_us");
    } else {
      NuStrCpy(name, "titles_uk");
      if (name2 != 0)
        NuStrCpy(name2, "titles2_uk");
    }
    break;
  }
}

struct SCENESPECIALPROGRESS {
  u32 a;
  u32 b;
};
struct SCENEPROGRESS {
  SCENESPECIALPROGRESS specials[1];
};

int NuSpecialGetNumSpecials(nugscn_s *scene);
int NuSpecialGetFirst(nugscn_s *scene, nuhspecial_s *special, int flags);
void NuSpecialGetNext(nuhspecial_s *special);
i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);

extern nuhspecial_s g_unk009ca300[];
extern f32 g_unk009ca25c;
extern f32 g_unk009ca260;
extern f32 g_unk00a96020;
extern f32 FRAMETIME;
f32 SeekLinearF(f32 current, f32 target, f32 step);
i32 GetMenuID();
i32 NuSpecialExistsFn(nuhspecial_s *special);

// FUNCTION: LEGOBATMAN 0x004a6f40
static void Credits_TitlePath_004a6f40(char *dst) {
  char buf[0x40];
  NuStrCpy(dst, "levels\\titles\\");
  switch (Text_Language) {
  case 5:
    NuStrCpy(buf, "titles_french");
    break;
  case 4:
    NuStrCpy(buf, "titles_german");
    break;
  case 7:
    NuStrCpy(buf, "titles_italian");
    break;
  case 6:
    NuStrCpy(buf, "titles_spanish");
    break;
  case 10:
    NuStrCpy(buf, "titles_danish");
    break;
  default:
    if (Text_Language == 3)
      NuStrCpy(buf, "titles_us");
    else
      NuStrCpy(buf, "titles_uk");
    break;
  }
  NuStrCat(dst, buf);
}

// Keeps Credits_TitlePath_004a6f40 alive and static until its caller
// (0x004adf10) is in this file.
void Unk_InlineUser_004a6f40(char *a, char *b) {
  Credits_TitlePath_004a6f40(a);
  Credits_TitlePath_004a6f40(b);
}

extern i32 g_unk00ab0950;
extern i16 g_unk009363b0;
extern i16 g_unk009363b2;
extern f32 g_unk009cadec;
extern char g_unk00ab365e;
extern char g_unk00ab3672;
extern i32 g_unk009cacc4;
extern i32 g_unk009cae54;
void SetPlayerIDs(i32 id0, i32 id1);
void Door_Reset(void);
void BackDrop_ResetColours(void);

// FUNCTION: LEGOBATMAN 0x004a7030
void Titles_Init(WORLDINFO_s *world) {
  char names[2][0x40];
  i32 i;

  if (g_unk0085ad44 == 0)
    Unk_00402725();
  Titles_GetName(names[0], names[1]);
  NuStrCpy(names[0], "titles1");
  for (i = 0; i < 2; i++) {
    if (NuSpecialFind(world->scn140, &g_unk009ca300[i], names[i], 1) == 0)
      NuSpecialFind(world->scn148, &g_unk009ca300[i], names[i], 1);
  }
  g_unk009ca260 = g_unk009ca25c = 1.0f;
  if (g_unk00ab0950 != 0)
    g_unk00ab0950 = 1;
  else
    SetPlayerIDs(g_unk009363b0, g_unk009363b2);
  Door_Reset();
  g_unk009cadec = 1.0f;
  if (g_unk00ab0950 == 0) {
    g_unk00ab3672 = 0;
    g_unk00ab365e = 0;
    g_unk009cacc4 = 0;
    g_unk009cae54 = 0;
  }
  BackDrop_ResetColours();
}

// FUNCTION: LEGOBATMAN 0x004a7190
void Titles_Update(WORLDINFO_s *world) {
  if (NuSpecialExistsFn(&g_unk009ca300[0]) != 0) {
    i32 menu = GetMenuID();
    f32 target = (menu == -1 || menu == 0 || menu == 1) ? 1.0f : 0.0f;
    g_unk009ca25c = SeekLinearF(g_unk009ca25c, target, FRAMETIME + FRAMETIME);
  }
  g_unk009ca260 = SeekLinearF(g_unk009ca260, 1.0f, FRAMETIME + FRAMETIME);
  g_unk_00aca844 = (GetMenuID() == 0 && g_unk00a96020 >= 4.0f) ? 1.0f : 0.0f;
  g_unk_00aca840 =
      SeekLinearF(g_unk_00aca840, g_unk_00aca844, FRAMETIME + FRAMETIME);
}

extern NUCAMERA *g_unk00a96128;
struct TitleFade {
  f32 x, y, z, t0, t1;
};
extern TitleFade g_unk0093fa28[2];
i32 DrawPanel3DObject(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y,
                      f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                      nuhspecial_s *special, i32 rotate_order, f32 alpha);
void FUN_006f1e80(NUCAMERA *cam);
// GLOBAL: LEGOBATMAN 0x0093fa38
extern f32 g_unk0093fa38;

// FUNCTION: LEGOBATMAN 0x004a72d0
void Titles_Draw(void *world) {
  NUMTX saved;
  f32 savedFov;
  f32 alpha = g_unk009cadec * g_unk009ca260 *
              (1.0f - NuSinApprox(0x4000 - (i32)(g_unk009ca25c * -16384.0)));

  if (alpha <= 0.0f)
    return;
  savedFov = g_unk00a96128->fov;
  saved = g_unk00a96128->mtx;
  g_unk00a96128->mtx = numtx_identity;
  g_unk00a96128->fov = 0.75f;
  FUN_006f1e80(g_unk00a96128);
  for (i32 i = 0; i < 2; i++) {
    if (NuSpecialExistsFn(&g_unk009ca300[i]) != 0) {
      NUVEC pos;
      pos.x = 0.0f;
      pos.y = 0.5f;
      pos.z = 1.0f;
      f32 a;
      if (g_unk00a96020 < g_unk0093fa28[i].t1) {
        f32 f;
        if (g_unk00a96020 < g_unk0093fa28[i].t0)
          f = 1.0f;
        else if (g_unk00a96020 < g_unk0093fa28[i].t1)
          f = 1.0f - NuSinApprox((i32)((g_unk00a96020 - g_unk0093fa28[i].t0) /
                                       (g_unk0093fa38 - g_unk0093fa28[i].t0) *
                                       16384.0));
        else
          f = 0.0f;
        pos.x = g_unk0093fa28[i].x * f + 0.0;
        pos.y = g_unk0093fa28[i].y * f + 0.5;
        pos.z = g_unk0093fa28[i].z * f + 1.0f;
        a = 1.0f - f;
      } else {
        a = 1.0f;
      }
      DrawPanel3DObject(pos.x, pos.y, pos.z, 0.6f, 0.6f, 0.6f, 0, 0, 0,
                        &g_unk009ca300[i], 0, a * alpha);
    }
  }
  g_unk00a96128->mtx = saved;
  g_unk00a96128->fov = savedFov;
  FUN_006f1e80(g_unk00a96128);
}

struct UnkBitWorld {
  u8 pad0[0x2e7c];
  u32 bits[4]; // 0x2e7c
};
// FUNCTION: LEGOBATMAN 0x004a7560
i32 Unk_SetWorldFlagBit(UnkBitWorld *world, u32 index, i32 clear) {
  if (world != 0 && index < 0x80) {
    if (clear != 0)
      world->bits[index >> 5] &= ~(1 << (index & 0x1f));
    else
      world->bits[index >> 5] |= 1 << (index & 0x1f);
    return 1;
  }
  return 0;
}

extern u32 LevelProgressData;

void Particles_SetDebrisAlwaysOn(char *name, i32 on);

#include <string.h>
extern char g_credits_flags_9f7808[0x80];

// FUNCTION: LEGOBATMAN 0x004a75c0
void Credits_FillFlags(char *p) {
  if (p != NULL) {
    for (int i = 0; i < 0x80; i++) {
      g_credits_flags_9f7808[i] =
          (((u32 *)(p + 0x2e7c))[(u32)i >> 5] & (1u << (i & 0x1f))) == 0;
    }
  } else {
    memset(g_credits_flags_9f7808, 1, 0x80);
  }
}

struct Unk4a7630Progress {
  u8 pad0[0x2dbc];
  char disabled_effect_names[12][16]; // 0x2dbc
};

// FUNCTION: LEGOBATMAN 0x004a7630
i32 FUN_004a7630(Unk4a7630Progress *progress, char *name, i32 visible) {
  i32 i;

  if (progress != NULL && name != NULL && NuStrLen(name) < 16) {
    for (i = 0; i < 12; ++i) {
      if (NuStrICmp(progress->disabled_effect_names[i], name) == 0) {
        break;
      }
    }
    if (i < 12) {
      if (visible != 0) {
        progress->disabled_effect_names[i][0] = '\0';
        return 2;
      }
      return 3;
    }
    if (visible == 0) {
      for (i = 0; i < 12; ++i) {
        if (progress->disabled_effect_names[i][0] == '\0') {
          break;
        }
      }
      if (i < 12) {
        NuStrCpy(progress->disabled_effect_names[i], name);
      }
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004a7780
void CreditsClearDebris(char *obj) {
  if (obj) {
    char *p = obj + 0x2dbc;
    for (int i = 0; i < 12; i++) {
      if (*p) {
        Particles_SetDebrisAlwaysOn(p, 0);
      }
      p += 0x10;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004a77c0
void FUN_004a77c0(u32 *p) {
  *p = (*p + 0xf) & ~0xfU;
  LevelProgressData = *p;
  *p += 0x22ec0;
}

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha);
extern f32 g_unk00963450;
extern f32 g_unk0096345c;
extern f32 g_unk0093faa4;

// 0xdc-byte entries of WORLDINFO_s::processors.
struct LEVELSCRIPTPROCESS_s {
  char name[0x10]; // 0x00
  struct {
    u8 pad0[0x14];
    f32 params[4]; // 0x24
    u8 pad24[0xcc - 0x24];
  } processor; // 0x10, AISCRIPTPROCESS
};
struct LEVEL_PROGRESS_SCRIPT {
  char name[0x10];
  f32 params[4];
};
struct LEVEL_PROGRESS {
  u8 pad0[0x2828];
  LEVEL_PROGRESS_SCRIPT scripts[32]; // 0x2828
};
#define WORLD_PROGRESS(world) (*(LEVEL_PROGRESS **)((u8 *)(world) + 0x134))

void GizmoSysClearLevelProgress(void *world, i32 progress_index);
void GameAnimSys_ClearProgress(i32 index);

// FUNCTION: LEGOBATMAN 0x004a77e0
void FUN_004a77e0(i32 index, char *src) {
  if (index >= 0) {
    memset(*(char **)&LevelProgressData + index * 0x2e90, 0, 0x2e90);
    *(i32 *)(*(char **)&LevelProgressData + index * 0x2e90 + 0x2824) = 0;
    *(f32 *)(*(char **)&LevelProgressData + index * 0x2e90 + 0x2814) =
        2000000.0f;
    if (src) {
      memcpy(*(char **)&LevelProgressData + index * 0x2e90, src + 0x164,
             0x2800);
    }
  }
  GizmoSysClearLevelProgress(0, index);
  GameAnimSys_ClearProgress(index);
}

// FUNCTION: LEGOBATMAN 0x004a7890
static void FUN_004a7890(WORLDINFO_s *world, LEVELSCRIPTPROCESS_s *processor,
                         LEVEL_PROGRESS *progress) {
  i32 index;
  i32 parameter;

  if (progress == NULL || processor == NULL || NuStrLen(processor->name) == 0) {
    return;
  }
  for (index = 0; index < 32; ++index) {
    if (NuStrLen(progress->scripts[index].name) == 0) {
      NuStrCpy(WORLD_PROGRESS(world)->scripts[index].name, processor->name);
      for (parameter = 0; parameter < 4; ++parameter) {
        progress->scripts[index].params[parameter] =
            processor->processor.params[parameter];
      }
      break;
    } else if (NuStrICmp(progress->scripts[index].name, processor->name) == 0) {
      for (parameter = 0; parameter < 4; ++parameter) {
        progress->scripts[index].params[parameter] =
            processor->processor.params[parameter];
      }
      break;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004a7970
void LevelScriptReStoreProgress(WORLDINFO_s *world,
                                LEVELSCRIPTPROCESS_s *process) {
  i32 index;
  i32 parameter;
  if (WORLD_PROGRESS(world) == NULL || process == NULL ||
      NuStrLen(process->name) == 0) {
    return;
  }
  for (index = 0; index < 32; ++index) {
    if (NuStrLen(WORLD_PROGRESS(world)->scripts[index].name) == 0) {
      break;
    }
    if (NuStrICmp(WORLD_PROGRESS(world)->scripts[index].name, process->name) ==
        0) {
      for (parameter = 0; parameter < 4; ++parameter) {
        process->processor.params[parameter] =
            WORLD_PROGRESS(world)->scripts[index].params[parameter];
      }
      break;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004a7a80
static void FUN_004a7a80(WORLDINFO_s *world, LEVEL_PROGRESS *progress) {
  i32 index;
  for (index = 0; index < world->processor_count; ++index) {
    FUN_004a7890(world, &((LEVELSCRIPTPROCESS_s *)world->processors)[index],
                 progress);
  }
}

// GLOBAL: LEGOBATMAN 0x00963244
extern i32 LevSafePlatID[2];
// GLOBAL: LEGOBATMAN 0x009c9fd0
extern i32 g_unk009c9fd0[8];
// GLOBAL: LEGOBATMAN 0x009c9ff0
extern i32 g_unk009c9ff0[4];
// GLOBAL: LEGOBATMAN 0x009ca128
extern i32 g_unk009ca128[8];
// GLOBAL: LEGOBATMAN 0x009ca148
extern i32 g_unk009ca148[2];
// GLOBAL: LEGOBATMAN 0x009ca154
extern i32 g_unk009ca154;
// GLOBAL: LEGOBATMAN 0x009ca160
extern i32 g_unk009ca160[8];
// GLOBAL: LEGOBATMAN 0x009ca180
extern i32 g_unk009ca180[12];
// GLOBAL: LEGOBATMAN 0x009ca1bc
extern i32 g_unk009ca1bc[8];
// GLOBAL: LEGOBATMAN 0x009ca1e0
extern i32 g_unk009ca1e0[16];
// GLOBAL: LEGOBATMAN 0x009ca220
extern i32 g_unk009ca220;
// GLOBAL: LEGOBATMAN 0x009ca22c
extern i32 g_unk009ca22c[4];
// GLOBAL: LEGOBATMAN 0x009ca23c
extern i32 g_unk009ca23c[8];
// GLOBAL: LEGOBATMAN 0x009ca264
extern i32 g_unk009ca264[8];
// GLOBAL: LEGOBATMAN 0x009ca284
extern i32 g_unk009ca284[4];
// GLOBAL: LEGOBATMAN 0x009ca29c
extern i32 g_unk009ca29c[8];
// GLOBAL: LEGOBATMAN 0x009ca2bc
extern i32 g_unk009ca2bc[8];
// GLOBAL: LEGOBATMAN 0x009ca2dc
extern i32 g_unk009ca2dc[8];
// GLOBAL: LEGOBATMAN 0x009ca95c
extern i32 g_unk009ca95c;
// GLOBAL: LEGOBATMAN 0x00aca82c
extern i32 g_unk00aca82c[4];
// GLOBAL: LEGOBATMAN 0x00aca880
extern i32 g_unk00aca880[4];
// GLOBAL: LEGOBATMAN 0x00ad52d0
extern char g_unk00ad52d0[0x1600];

// FUNCTION: LEGOBATMAN 0x004a7b80
void ClearLevData(void) {
  memset(g_unk00aca880, 0, sizeof(g_unk00aca880));
  memset(g_unk00aca82c, 0, sizeof(g_unk00aca82c));
  memset(&g_unk_00aca840, 0, 0x40);
  memset(g_unk009ca22c, 0, sizeof(g_unk009ca22c));
  memset(g_unk009ca300, 0, 0x420);
  memset(g_unk00ad52d0, 0, sizeof(g_unk00ad52d0));
  memset(g_unk009c9ff0, 0, sizeof(g_unk009c9ff0));
  memset(g_unk009ca160, 0, sizeof(g_unk009ca160));
  memset(g_unk009ca2bc, 0, sizeof(g_unk009ca2bc));
  memset(g_unk009ca1e0, 0, sizeof(g_unk009ca1e0));
  memset(g_unk009c9fd0, 0, sizeof(g_unk009c9fd0));
  memset(g_unk009ca1bc, 0, sizeof(g_unk009ca1bc));
  memset(g_unk009ca264, 0, sizeof(g_unk009ca264));
  memset(g_unk009ca2dc, 0, sizeof(g_unk009ca2dc));
  memset(g_unk009ca23c, 0, sizeof(g_unk009ca23c));
  memset(g_unk009ca128, 0, sizeof(g_unk009ca128));
  memset(g_unk009ca180, 0, sizeof(g_unk009ca180));
  memset(g_unk009ca284, 0, sizeof(g_unk009ca284));
  memset(g_unk009ca29c, 0, sizeof(g_unk009ca29c));
  g_unk009ca148[1] = -1;
  g_unk009ca148[0] = -1;
  g_unk009ca154 = 0;
  g_unk009ca95c = 0;
  LevSafePlatID[1] = -1;
  LevSafePlatID[0] = -1;
  g_unk009ca220 = 0;
}

struct Unk4a7e70Dialog {
  char pad0[0xa0];
  i16 first_line;
  u8 line_count;
};
extern "C" void SmartTextExLimit(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                                 f32 y_scale, f32 z_scale, u32 alignment,
                                 u8 red, u8 green, u8 blue, f32 max_width,
                                 i32 max_lines, void *message_box,
                                 i32 suppress_draw, u32 alpha, i32 limit,
                                 char a18);
int TextTrueCharLength(void *src);
i32 FUN_0073c990(f32 v);
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
              u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
void PlaySfx(char *name, nuvec_s *position);
float NuFmod(float a, float b);
// GLOBAL: LEGOBATMAN 0x00a957f8
extern char **TTab;
// GLOBAL: LEGOBATMAN 0x009ca15c
extern i32 g_unk009ca15c;
// GLOBAL: LEGOBATMAN 0x009ca988
extern i32 g_unk009ca988;
// GLOBAL: LEGOBATMAN 0x009ca968
extern struct Unk4a84c0Model *g_unk009ca968;
// GLOBAL: LEGOBATMAN 0x009ca978
extern f32 g_unk009ca978;
// GLOBAL: LEGOBATMAN 0x009ca964
extern char *g_unk009ca964;
// GLOBAL: LEGOBATMAN 0x0093fa50
extern i32 g_unk0093fa50;
// GLOBAL: LEGOBATMAN 0x0093fa58
extern f32 g_unk0093fa58;
// GLOBAL: LEGOBATMAN 0x0093fa5c
extern char *g_unk0093fa5c;
// GLOBAL: LEGOBATMAN 0x0093fa60
extern i32 g_unk0093fa60;
// GLOBAL: LEGOBATMAN 0x0093fa14
extern f32 g_unk0093fa14;
// GLOBAL: LEGOBATMAN 0x0093fa18
extern f32 g_unk0093fa18;
// GLOBAL: LEGOBATMAN 0x0093fa1c
extern i32 g_unk0093fa1c;
// GLOBAL: LEGOBATMAN 0x0085158c
extern const f32 g_unk0085158c;
// GLOBAL: LEGOBATMAN 0x008510e8
extern const f64 g_unk008510e8;
// GLOBAL: LEGOBATMAN 0x0085948c
extern const f32 g_unk0085948c;
// GLOBAL: LEGOBATMAN 0x0085aa44
extern const f32 g_unk0085aa44;
// GLOBAL: LEGOBATMAN 0x0085aa48
extern const f32 g_unk0085aa48;

// FUNCTION: LEGOBATMAN 0x004a7e70
static void FUN_004a7e70(Unk4a7e70Dialog *d, i32 typing, f32 t, f32 t_end,
                         f32 clock, f32 duration) {
  char cursor[2] = "_";
  f32 fade;
  if (typing != 0) {
    if (t < 0.1f)
      return;
    fade = (t - 0.1f) / (t_end - 0.1f);
  } else {
    fade = 1.0f;
  }
  if (fade > 0.0f && (u16)d->first_line != 0xffff && TTab[d->first_line] != 0) {
    i32 prev = g_unk009ca15c;
    i32 total = 0;
    i32 blink = NuFmod(clock, g_unk0085158c) <= g_unk008510e8 ? 1 : 0;
    if (g_unk009ca968 == 0 && g_unk0093fa60 != -1) {
      if (blink == 0)
        return;
      SmartTextEx(cursor, g_unk0085aa44, g_unk0085aa48, 1.0f, g_unk0093fa58,
                  g_unk0093fa58, g_unk0093fa58, 3, 0xff, 0xff, 0xff,
                  g_unk0085948c, g_unk0093fa50, 0, 0, (u8)(fade * 128.0));
      return;
    }
    i32 lens[3];
    f32 box[7];
    for (i32 i = 0; i < d->line_count; i++) {
      lens[i] = TextTrueCharLength(TTab[d->first_line + i]);
      total += lens[i];
    }
    i32 shown = (i32)((clock - g_unk009ca978) / (duration - 3.0) * total);
    if (shown > total) {
      shown = total;
    } else if (g_unk0093fa5c != 0) {
      PlaySfx(g_unk0093fa5c, 0);
    }
    f32 y = g_unk0085aa48;
    i32 remaining = shown;
    for (i32 i = 0; i < d->line_count && remaining > 0; i++) {
      SmartTextExLimit(TTab[d->first_line + i], g_unk0085aa44, y, 1.0f,
                       g_unk0093fa58, g_unk0093fa58, g_unk0093fa58, 3, 0xff,
                       0xff, 0xff, g_unk0085948c, g_unk0093fa50, box, 0,
                       (u8)(fade * 128.0), remaining, (u8)(blink ? '_' : ' '));
      remaining -= lens[i];
      y = y - (box[5] + 0.08f);
    }
    if (typing == 0 && shown == total && g_unk009ca988 == 0 && blink != 0) {
      Text3DEx(cursor, g_unk0093fa14, g_unk0093fa18, 1.0f, g_unk0093fa58,
               g_unk0093fa58, g_unk0093fa58, g_unk0093fa1c, 0xff, 0xff, 0xff,
               (u8)(fade * 128.0));
    }
    if (shown != prev && g_unk009ca964 != 0)
      PlaySfx(g_unk009ca964, 0);
    g_unk009ca15c = shown;
  }
}

extern i32 HIGHGAMEOBJECT;
extern char *g_unk00ab364c;
extern i32 g_unk009629c4;
extern i32 g_unk00aca34c;
extern void *vehicle_scene;
extern void *area_scene;
extern void *big_icon_scene;
void FreeTorpedoPacket(void **packet);
void RemoveGameObject(char *object, i32 unused);
i32 Customiser_GetUnk00acacf4(void);
void FUN_00611070(i32 a);
void FUN_00612c20(struct CustOwner00612c20 *owner);
void APIDumpCharacterModels(i32 mode);
void IconScenes_Dump();
void CharScenes_AreaDump();
void NuGScnRemove(void *scene);
void Particles_DumpAreaPage();

struct Obj4a9b20 {
  char pad0[0x1f8];
  u32 f1f8;
  u8 f1fc;
  char pad1[0x114c - 0x1fd];
  void *f114c;
  char pad2[0x1648 - 0x1150];
};
extern Obj4a9b20 *g_unk00ab364c_arr;

struct Unk4a8340Level {
  char pad0[0x62];
  i16 index; // 0x62
  u32 f64;
  char pad68[0xab - 0x68];
  i8 area; // 0xab
  char padac[0x150 - 0xac];
};
struct Unk4a8340Entry {
  char pad0[0x7c];
  u32 flags;
  char pad80[0x94 - 0x80];
  i16 s94;
  char pad96[0xbc - 0x96];
};
extern char g_unk009ca0e0[0x48];
static Unk4a6580Cdata *g_unk009ca96c;
extern i32 g_unk0093fa60;
extern i32 g_unk0093fa64;
extern Unk4a8340Entry *ADataList;
extern i32 FreePlay;
extern Unk4a8340Level *LastLData;
extern char g_unk00ab365e;
extern char g_unk00ab3672;
extern i16 g_unk009363b4;
extern i16 g_unk009363b8;

// FUNCTION: LEGOBATMAN 0x004a8340
void FUN_004a8340(void) {
  g_unk009ca988 = 0;
  g_unk009ca968 = 0;
  g_unk009ca96c = 0;
  memset(g_unk009ca0e0, 0, 0x48);
  g_unk009ca978 = 0.0f;
  g_unk0093fa64 = -1;
  g_unk0093fa60 = -1;
  if (g_unk009629c4 != -1) {
    g_unk0093fa60 = ADataList[g_unk009629c4].s94;
    Unk4a8340Entry *e = &ADataList[g_unk009629c4];
    if (FreePlay != 0 && (e->flags & 4) == 0) {
      if (e->flags & 0x8000) {
        g_unk0093fa60 = -1;
      }
      if (LastLData != 0 && (LastLData->f64 & 0x1000000)) {
        i32 r;
        if (g_unk00ab365e != 0) {
          if (g_unk00ab3672 == 0) {
            r = 0;
          } else {
            r = qrand() / 0x8000;
          }
        } else if (g_unk00ab3672 != 0) {
          r = 1;
        } else {
          r = qrand() / 0x8000;
        }
        g_unk0093fa60 = g_unk00ab36f8[r];
        if (g_unk0093fa60 == g_unk009363b4 || g_unk0093fa60 == g_unk009363b8) {
          i32 v = g_unk00ab36f8[(r - 1) & 1];
          if (v == g_unk009363b4 || v == g_unk009363b8) {
            g_unk0093fa60 = -1;
          } else {
            g_unk0093fa60 = v;
          }
        }
      }
    }
  }
}

struct Unk4a84c0Model;
struct Unk4a84c0Mp4 {
  u8 pad0[0x1a0];
  u8 f1a0;
};
struct Unk4a84c0Model {
  i16 id;
  u8 b2;
  u8 loaded;
  Unk4a84c0Mp4 *p4;
  i32 pad8;
  i32 *anims;
};
// The first 0x280 bytes of a GameObject_s (saga APIOBJECT).
struct Unk4a84c0Api {
  i32 pad0[0x14];
  Unk4a84c0Model *model;          // 0x50
  Unk4a6580Cdata *character_data; // 0x54
  i32 pad58[0x8a];
};
struct ANIMPACKET_s;
struct CHARACTERMODEL_s;
struct Set41e6f0;
struct Unk42a990Obj;
struct Unk42a990Mtx;
Unk4a84c0Model *APICharacterLoaded(i32 character_id);
f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                 f32 end_frame, i32 flag);
void ResetAnimPacket(void *packet, i32 animation);
void SetAnimTimeRandom(void *model, void *packet);
void FUN_0059ab00(void *model, void *packet, f32 a, f32 b, f32 frametime,
                  f32 c);
i32 FUN_0059b990(void *model, void *character_data, void *animation,
                 void *matrix, void *secondary, void *reflection, void *unused,
                 void *auxiliary, void *object, u32 flags, void *joints,
                 i32 joint_count, i32 paused, f32 frametime, void *output,
                 void *callback, void *debris);
void FUN_0071af80(i32 x, i32 y, i32 w, i32 h, u32 colour, void *material);
void FUN_00425ed0(i32 slot, CHARACTERMODEL_s *model, ANIMPACKET_s *packet,
                  i32 anim, u16 angle, nuvec_s *pos, u32 layers,
                  GameObject_s *obj, nuhspecial_s *special, f32 extra_scale);
void FUN_0041e6f0(i32 *out, i32 *count, i32 a, i32 b, Set41e6f0 *set);
void FUN_0042aaf0(Unk42a990Obj *obj, i32 a2, i32 locator, Unk42a990Mtx *a4,
                  i32 a5, Unk42a990Mtx *mtx, i32 a7, i32 a8);
void NuMtxSetScale(numtx_s *m, nuvec_s *s);
void NuMtxRotateX(numtx_s *m, i32 a);
void NuMtxRotateY(numtx_s *m, i32 a);
void NuMtxRotateZ(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name);
i32 NuSpecialExistsFn(nuhspecial_s *sp);
i32 Cheat_IsOn(CHEAT_s *cheat);
i32 qrand(void);
void DrawObjectOnCharacter(WORLDINFO_s *, GameObject_s *, i32, nuhspecial_s *,
                           i32, i32, numtx_s *, i32, u32, numtx_s *, nuvec_s *,
                           f32, f32, i32, numtx_s *);

// GLOBAL: LEGOBATMAN 0x0093fa64
extern i32 g_unk0093fa64;
// GLOBAL: LEGOBATMAN 0x009ca224
extern volatile i32 g_unk009ca224;
// GLOBAL: LEGOBATMAN 0x009ca970
static Unk4a6580Gc *g_unk009ca970;
// GLOBAL: LEGOBATMAN 0x009ca97c
extern Unk4a84c0Model *g_unk009ca97c;
// GLOBAL: LEGOBATMAN 0x009ca980
extern Unk4a6580Cdata *g_unk009ca980;
// GLOBAL: LEGOBATMAN 0x009ca984
extern Unk4a6580Gc *g_unk009ca984;
// GLOBAL: LEGOBATMAN 0x00936438
extern i16 g_unk00936438;
// GLOBAL: LEGOBATMAN 0x0093643c
extern i16 g_unk0093643c;
// GLOBAL: LEGOBATMAN 0x009618a4
extern i16 g_unk009618a4;
// GLOBAL: LEGOBATMAN 0x009618ac
extern i16 g_unk009618ac;
// GLOBAL: LEGOBATMAN 0x009cabb8
static f32 g_unk009cabb8;
// GLOBAL: LEGOBATMAN 0x009cabbc
extern f32 g_unk009cabbc;
// GLOBAL: LEGOBATMAN 0x009ca116
extern i16 g_unk009ca116;
// GLOBAL: LEGOBATMAN 0x009ca118
extern i16 g_unk009ca118;
// GLOBAL: LEGOBATMAN 0x009ca11a
extern i16 g_unk009ca11a;
// GLOBAL: LEGOBATMAN 0x009c9f78
extern char g_unk009c9f78[0x48];
// GLOBAL: LEGOBATMAN 0x009c9fae
extern i16 g_unk009c9fae;
// GLOBAL: LEGOBATMAN 0x009c9fb0
extern i16 g_unk009c9fb0;
// GLOBAL: LEGOBATMAN 0x009c9fb2
extern i16 g_unk009c9fb2;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 g_unk00a95fe0;
// GLOBAL: LEGOBATMAN 0x009363fc
extern i16 g_unk009363fc;
// GLOBAL: LEGOBATMAN 0x009363e0
extern i16 g_unk009363e0;
// GLOBAL: LEGOBATMAN 0x009cca74
extern f32 g_unk009cca74;
// GLOBAL: LEGOBATMAN 0x009ccac4
extern f32 g_unk009ccac4;
// GLOBAL: LEGOBATMAN 0x0093fa8c
extern f32 g_unk0093fa8c;
// GLOBAL: LEGOBATMAN 0x0093fa90
extern f32 g_unk0093fa90;
// GLOBAL: LEGOBATMAN 0x0093fa94
extern f32 g_unk0093fa94;
// GLOBAL: LEGOBATMAN 0x0095fd38
extern Unk4a84c0Vec g_unk0095fd38;
// GLOBAL: LEGOBATMAN 0x0095ea64
extern i32 g_unk0095ea64;
// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *g_unk00960894;
// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 g_unk00ab093c;
// GLOBAL: LEGOBATMAN 0x00a958ac
extern nugscn_s *g_unk00a958ac;
// GLOBAL: LEGOBATMAN 0x009389ec
extern char *g_unk009389ec;
// GLOBAL: LEGOBATMAN 0x00936f30
extern CHEAT_s g_unk00936f30;
// GLOBAL: LEGOBATMAN 0x00a97cf0
extern i32 g_unk00a97cf0;

// FUNCTION: LEGOBATMAN 0x004a84c0
void LoadAreaData_DrawAreaVillain(Unk4a8340Entry *area, i32 fading,
                                  f32 fade_pos, f32 fade_len, f32 a_time) {
  nuvec_s dir0 = {-0.707f, -0.707f, -0.5f};
  Unk4a84c0Vec ambient = g_unk0095fd38;
  nuvec_s dir1 = {0.9f, 0.5f, -0.75f};
  nuvec_s dir2 = {0.0f, 0.0f, -1.0f};
  nuvec_s col0 = {0.707f, 0.707f, 0.707f};
  nuvec_s col1 = {0.707f, 0.707f, 0.707f};
  nuvec_s col2 = {0.1f, 0.1f, 0.1f};
  f32 sx = 0.5f;
  f32 sy = 0.5f;
  f32 sz = 0.5f;
  i32 yrot = 0;
  f32 fade;
  f32 speed;
  nuvec_s scale;
  nuvec_s pos;
  numtx_s mtx;
  nuhspecial_s special;
  i32 list[420];
  i32 count;
  Unk4a84c0Api api;
  numtx_s locators[20];
  numtx_s joints[64];
  GameObject_s obj;
  u32 layers;
  i32 i;

  if (fading != 0) {
    if (fade_pos < 0.1f) {
      fade = 0.0f;
    } else {
      fade = (fade_pos - 0.1f) / (fade_len - 0.1f);
    }
  } else {
    fade = 1.0f;
  }
  if (area != NULL && g_unk0093fa60 != -1 && g_unk009ca224 != 0) {
    g_unk009ca968 = APICharacterLoaded(g_unk0093fa60);
    if (g_unk009ca968 != NULL && g_unk009ca968->loaded != 0) {
      if (g_unk009ca978 == 0.0f) {
        g_unk009ca978 = a_time;
      }
      if (g_unk0093fa60 == g_unk00936438) {
        g_unk009ca97c = APICharacterLoaded(g_unk0093643c);
        if (g_unk009ca97c != NULL && g_unk009ca97c->loaded != 0) {
          i32 id = g_unk009ca97c->id;
          g_unk009ca980 = &g_unk00acb81c[id];
          g_unk009ca984 = &g_unk00acb82c[id];
        }
      }
      i32 id = g_unk009ca968->id;
      g_unk009ca96c = &g_unk00acb81c[id];
      g_unk009ca970 = &g_unk00acb82c[id];
      i32 *anims = (i32 *)g_unk009ca968->anims;
      if (anims != NULL) {
        if (g_unk0093fa64 == -1) {
          if (g_unk009618a4 != -1 && anims[g_unk009618a4] != 0) {
            g_unk0093fa64 = g_unk009618a4;
          } else if (anims[g_unk009618ac] != 0) {
            g_unk0093fa64 = g_unk009618ac;
          }
          if (g_unk0093fa64 != -1) {
            g_unk009cabbc =
                AnimDuration(g_unk0093fa60, g_unk0093fa64, 0.0f, 0.0f, 1);
            ResetAnimPacket(g_unk009ca0e0, g_unk0093fa64);
            ResetAnimPacket(g_unk009c9f78, -1);
            SetAnimTimeRandom(g_unk009ca968, g_unk009ca0e0);
          }
        }
        g_unk009ca118 = g_unk009ca116;
        g_unk009ca11a = g_unk0093fa64;
        speed = 0.0f;
        if (g_unk009ca96c->f10 != 0) {
          if (g_unk009ca96c->flags & 0x2000) {
            speed = g_unk009ca96c->p24->fa8;
          } else {
            speed = g_unk009ca96c->p24->fac;
          }
        }
        FUN_0059ab00(g_unk009ca968, g_unk009ca0e0, g_unk00a95fe0 * 30.0f, speed,
                     g_unk00a95fe0, 0.0f);
      }
      if (g_unk0093fa60 == g_unk00936438 && g_unk009ca97c != NULL &&
          g_unk009ca97c->anims != NULL) {
        g_unk009c9fb0 = g_unk009c9fae;
        g_unk009c9fb2 =
            g_unk009ca11a != -1 && g_unk009ca97c->anims[g_unk009ca11a] != 0
                ? g_unk009ca11a
                : g_unk009618a4;
        FUN_0059ab00(g_unk009ca97c, g_unk009c9f78, g_unk00a95fe0 * 30.0f,
                     g_unk009ca96c->p24->fac, g_unk00a95fe0, 0.0f);
      }
      if ((g_unk009ca96c->flags & 0x2000) || g_unk0093fa60 == g_unk009363fc) {
        sy = sz = sx = 0.175f;
      }
      scale.x = sx;
      scale.y = sy;
      scale.z = sz;
      if ((g_unk009ca96c->flags & 0x2000) || g_unk0093fa60 == g_unk009363fc) {
        yrot = 0x2000;
      }
      pos.x = g_unk009cca74 * 0.25f;
      pos.y = g_unk0093fa8c;
      if (area->flags & 0x80000) {
        pos.y = g_unk0093fa90;
      } else if (area->flags & 0x100000) {
        pos.y = g_unk0093fa94;
      }
      f32 y = pos.y - g_unk009ca96c->f34 * scale.y;
      pos.y = y * g_unk009ccac4;
      pos.z = 0.5f;
      NuMtxSetScale(&mtx, &scale);
      NuMtxRotateX(&mtx, 0);
      NuMtxRotateY(&mtx, yrot);
      NuMtxRotateZ(&mtx, 0);
      NuMtxTranslate(&mtx, &pos);
      g_unk009ca968->p4->f1a0 = 1;
      g_unk0095ea64 = g_unk009ca970->f0;
      layers = g_unk009ca970->f158;
      NuVecScale((nuvec_s *)&ambient, (nuvec_s *)&ambient, 0.1f);
      g_unk029f1b40 = ambient;
      NuRndrSetAmbientLightPS((nuvec_s *)&ambient);
      FUN_004a6350((V3 *)&dir0, (V3 *)&col0, (V3 *)&dir1, (V3 *)&col1,
                   (V3 *)&dir2, (V3 *)&col2);
      FUN_0059b990(g_unk009ca968, g_unk009ca96c, g_unk009ca0e0, &mtx, 0, 0, 0,
                   locators, 0, layers, 0, 0, g_unk00ab093c, g_unk00a95fe0,
                   joints, 0, g_unk00960894->p138);
      api.character_data = g_unk009ca96c;
      api.model = g_unk009ca968;
      *(Unk4a84c0Api *)&obj = api;
      if (Cheat_IsOn(&g_unk00936f30) != 0) {
        i32 locator = g_unk00acb82c[g_unk0093fa60].b214;
        NuSpecialFind(g_unk00a958ac, &special, g_unk009389ec, 0);
        DrawObjectOnCharacter(g_unk00960894, &obj, -1, &special, locator, -1,
                              locators, 0, -1, 0, 0, 1.0f, 1.0f, 0, 0);
      }
      if (g_unk0093fa60 == g_unk009363e0) {
        NuSpecialFind(g_unk00a958ac, &special, "silver_coin1", 0);
        if (NuSpecialExistsFn(&special) != 0) {
          FUN_00425ed0(g_unk0093fa60, (CHARACTERMODEL_s *)g_unk009ca968,
                       (ANIMPACKET_s *)g_unk009ca0e0, g_unk009618a4, 0,
                       (nuvec_s *)&locators[0].m30, layers, &obj, &special,
                       0.25f);
        }
      }
      if (g_unk0093fa60 == g_unk00936438 && g_unk009ca97c != NULL &&
          g_unk009ca97c->loaded != 0) {
        FUN_0042aaf0((Unk42a990Obj *)&obj, g_unk0093643c,
                     g_unk009ca96c->p24->b221, (Unk42a990Mtx *)locators, 0, 0,
                     0, (i32)g_unk009c9f78);
      }
      if (fading != 0) {
        FUN_0071af80(0, 0, 0x2800, 0xe00, (u32)((1.0f - fade) * 128.0f) << 24,
                     (void *)g_unk00a97cf0);
      } else {
        f32 t = (a_time - g_unk009ca978) * 0.6666667f;
        if (t <= 1.0f) {
          FUN_0071af80(
              0, 0, 0x2800, 0xe00,
              (u32)((1.0f -
                     NuSinApprox((i32)(t * 16384.0f + 49152.0f) + 0x4000)) *
                    128.0f)
                  << 24,
              (void *)g_unk00a97cf0);
        }
      }
      g_unk009cabb8 += g_unk00a95fe0;
      if (g_unk009cabb8 > g_unk009cabbc &&
          (g_unk0093fa60 != g_unk00936438 ||
           (g_unk009ca97c != NULL && g_unk009ca97c->loaded != 0))) {
        g_unk009cabb8 = 0.0f;
        if (g_unk009ca96c->flags & 0x2000) {
          count = 0;
          if (g_unk009ca968->anims[1] != 0) {
            list[count++] = 1;
          }
          if (g_unk009ca968->anims[3] != 0) {
            list[count++] = 3;
          }
          if (g_unk009ca968->anims[0x26] != 0) {
            list[count++] = 0x26;
          }
          if (g_unk009ca968->anims[0x4f] != 0) {
            list[count++] = 0x4f;
          }
          if (count > 0) {
            if (count > 1) {
              do {
                i = qrand() / (0xffff / count + 1);
              } while (list[i] == g_unk0093fa64);
              g_unk0093fa64 = list[i];
            } else {
              g_unk0093fa64 = list[0];
            }
            g_unk009cabbc = qrand() * 1.5259021893143654e-05f * 1.5f + 1.5f;
            return;
          }
        } else if (g_unk0093fa64 == g_unk009618a4 ||
                   (g_unk009618a4 != -1 &&
                    g_unk009ca968->anims[g_unk009618a4] == 0)) {
          FUN_0041e6f0(list, &count, g_unk0093fa64, 0,
                       (Set41e6f0 *)g_unk009ca968);
          if (count > 0) {
            do {
              g_unk0093fa64 =
                  list[count > 1 ? qrand() / (0xffff / count + 1) : 0];
            } while (count > 1 && g_unk0093fa64 == g_unk009ca118);
            g_unk009cabbc =
                AnimDuration(g_unk0093fa60, g_unk0093fa64, 0.0f, 0.0f, 1);
            return;
          }
        }
        g_unk0093fa64 = g_unk009618a4;
        g_unk009cabbc = qrand() * (2.0f / 65535.0f) + 2.0f;
      }
      return;
    }
  }
  g_unk009ca978 = 0.0f;
  g_unk009ca968 = NULL;
}

// GLOBAL: LEGOBATMAN 0x009c90c0
extern Unk4a64e0Entry Hub_ModelList[];
// GLOBAL: LEGOBATMAN 0x00aca490
extern Unk4a64e0Entry g_unk00aca490[];
// GLOBAL: LEGOBATMAN 0x00aca288
extern Unk4a64e0Entry g_unk00aca288[];
struct MISSIONDATA *Mission_Active(struct MISSIONSYS *ms);

// FUNCTION: LEGOBATMAN 0x004a9250
static void FUN_004a9250(i32 area, Unk4a64e0Entry **list,
                         Unk4a64e0Entry **story) {
  if (area != -1 && (g_unk00aca554_ad[area].flags & 0x40)) {
    *list = Hub_ModelList;
  } else if (FreePlay != 0) {
    *list = g_unk009ca018;
  } else if (Mission_Active(NULL) != NULL) {
    *list = g_unk00aca490;
  } else {
    *list = g_unk00aca288;
  }
  if (area != -1 && (g_unk00aca554_ad[area].flags & 0x40)) {
    *story = Hub_ModelList;
  } else if (Mission_Active(NULL) != NULL) {
    *story = g_unk00aca490;
  } else {
    *story = g_unk00aca288;
  }
}

struct bgprocinfo_s;
struct Unk4a9310DisplayList {
  u8 pad0[0x74];
  u32 flags; // 0x74
};
struct Unk4a9310CharEntry {
  i16 id;
  i16 pad2;
  void *ptr; // 0x04
  u8 pad8[0x6c - 8];
};
struct Unk4a9310CharSys {
  u8 pad0[0x10];
  i32 count; // 0x10
  u8 pad14[4];
  Unk4a9310CharEntry *entries; // 0x18
  i16 *remap;                  // 0x1c
};
struct PLAYERITEMTYPESYS_s;

// GLOBAL: LEGOBATMAN 0x0093fa98
extern i32 g_unk0093fa98;
// GLOBAL: LEGOBATMAN 0x009629c4
extern i32 g_unk009629c4;
// GLOBAL: LEGOBATMAN 0x00aca8c4
extern i32 g_unk00aca8c4;
// GLOBAL: LEGOBATMAN 0x00aca34c
extern i32 g_unk00aca34c;
// GLOBAL: LEGOBATMAN 0x00ab3af0
extern VARIPTR g_unk00ab3af0;
// GLOBAL: LEGOBATMAN 0x00ab8eb0
extern VARIPTR g_unk00ab8eb0;
// GLOBAL: LEGOBATMAN 0x00ab8eb8
extern VARIPTR g_unk00ab8eb8;
// GLOBAL: LEGOBATMAN 0x00a958c4
extern void *vehicle_scene;
// GLOBAL: LEGOBATMAN 0x00a958c8
extern void *area_scene;
// GLOBAL: LEGOBATMAN 0x00a958cc
extern void *big_icon_scene;
// GLOBAL: LEGOBATMAN 0x00963c98
extern char g_unk00963c98[];
// GLOBAL: LEGOBATMAN 0x00aca45c
extern APICHARACTERMODELLIST_s Area_PlayerModelList[];
// GLOBAL: LEGOBATMAN 0x00aca270
extern i32 Area_PlayerModelCount;
// GLOBAL: LEGOBATMAN 0x00aca578
extern i32 BonusArea;
// GLOBAL: LEGOBATMAN 0x009363b0
extern i16 g_9363b0;
// GLOBAL: LEGOBATMAN 0x009363b2
extern i16 g_9363b2;
// GLOBAL: LEGOBATMAN 0x00aca5a0
extern Unk4a64e0Entry *g_unk00aca5a0;
// GLOBAL: LEGOBATMAN 0x00aca5a4
extern Unk4a64e0Entry *g_unk00aca5a4;
// GLOBAL: LEGOBATMAN 0x00a94750
extern i32 g_unk00a94750;
// GLOBAL: LEGOBATMAN 0x00963fc4
extern i32 g_unk00963fc4;
// GLOBAL: LEGOBATMAN 0x00a94740
extern Unk4a9310CharSys *g_unk00a94740;
// GLOBAL: LEGOBATMAN 0x00acb83c
extern i32 g_unk00acb83c;
// GLOBAL: LEGOBATMAN 0x009ca998
extern i32 g_unk009ca998;
// GLOBAL: LEGOBATMAN 0x00ab39d0
extern i32 g_unk00ab39d0;
// GLOBAL: LEGOBATMAN 0x00ab39d8
extern i32 g_unk00ab39d8;
// GLOBAL: LEGOBATMAN 0x0093fa20
extern volatile i32 g_unk0093fa20;

i32 FUN_005fa160(i32 area);
i32 FUN_006115a0();
extern "C" void NuWin32SetDFS(i32 index);
extern "C" void *_NuGScnRead(u32 *buf, u32 end, char *path);
extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);
PLAYERITEMTYPESYS_s *PlayerItemTypeSys_Load(char *file, nugscn_s *scene,
                                            variptr_u *buffer,
                                            variptr_u *buffer_end);
struct ICONLISTENT_s;
void IconScenes_Load(ICONLISTENT_s *list, i32 unused, VARIPTR *buf_a,
                     VARIPTR *buf_end);
void Customiser_ClearFlags_00610c80(i32 keep);
void *CutScenePlayer_Active(void);
void APIResetCharacterRemap(void);
void GameLoadCharacterModels(APICHARACTERMODELLIST_s *list, i32 append,
                             VARIPTR *buf, VARIPTR *buf_end, i32 area_models,
                             i32 area, void *a, void *b);
void FUN_00732690(void *p);
void CharScenes_AreaLoad(u8 *list, VARIPTR *buf, VARIPTR buf_end);
void FUN_006125f0(i32 list, void *buf, u32 buf_end, i32 mode);
void SetupWorldBuffers(i32 size, i32 mode);
void FUN_005c9860(i32 a);

static inline void Unk_MarkSceneBuild(nugscn_s *scene) {
  if (scene != NULL && scene->display_list != NULL)
    ((Unk4a9310DisplayList *)scene->display_list)->flags |= 0x10;
}

// FUNCTION: LEGOBATMAN 0x004a9310
void LoadAreaData(bgprocinfo_s *) {
  char path[0x100];
  Unk4a64e0Entry *list;
  Unk4a64e0Entry *story;
  i32 level = g_unk00aca8c4;
  i32 area = g_unk009629c4;
  i32 reload = 0;
  i32 partial = 0;

  if (g_unk0093fa98 != 0) {
    if ((g_unk00aca554_ad[area].flags & 0x10000) == 0 &&
        FUN_005fa160(area) != 0) {
      if ((g_unk00aca554_ad[area].flags & 0x20000) != 0 &&
          (g_unk00aca554_ad[area].flags & 0x40) == 0)
        partial = 1;
    } else {
      reload = 1;
    }
  }

  if (area != -1) {
    if (area != g_unk00aca34c) {
      FUN_006115a0();
      g_unk00a958bc.addr = (g_unk00a958bc.addr + 3) & ~3;
      NuStrCpy(path, "levels\\");
      NuStrCat(path, g_unk00aca554_ad[area].dir);
      NuStrCat(path, "\\");
      NuStrCat(path, g_unk00aca554_ad[area].file);
      NuStrCat(path, ".gsc");
      NuWin32SetDFS(g_unk00aca554_ad[area].b8e + 1);
      area_scene = _NuGScnRead((u32 *)&g_unk00a958bc, g_unk00a958c0.addr, path);
      NuWin32SetDFS(0);
      Unk_MarkSceneBuild((nugscn_s *)area_scene);
      g_unk00aca554_ad[area].player_item_types = 0;
      if (area_scene != NULL) {
        NuStrCpy(path, "levels\\");
        NuStrCat(path, g_unk00aca554_ad[area].dir);
        NuStrCat(path, "\\PlayerItemTypes.txt");
        g_unk00aca554_ad[area].player_item_types = PlayerItemTypeSys_Load(
            path, (nugscn_s *)area_scene, &g_unk00a958bc, &g_unk00a958c0);
      }
    }
    if ((g_unk00aca554_ad[area].flags & 5) != 0 && area != g_unk00aca34c) {
      g_unk00a958bc.addr = (g_unk00a958bc.addr + 3) & ~3;
      vehicle_scene = _NuGScnRead((u32 *)&g_unk00a958bc, g_unk00a958c0.addr,
                                  "stuff\\vehicle_things.gsc");
      Unk_MarkSceneBuild((nugscn_s *)vehicle_scene);
    }
    if ((g_unk00aca554_ad[area].flags & 0x40) != 0 && area != g_unk00aca34c) {
      i32 plane = NuMtlSetCurrentRenderPlane(0);
      g_unk00a958bc.addr = (g_unk00a958bc.addr + 0x3f) & ~0x3f;
      big_icon_scene =
          _NuGScnRead((u32 *)&g_unk00a958bc, g_unk00a958c0.addr, g_unk00963c98);
      Unk_MarkSceneBuild((nugscn_s *)big_icon_scene);
      NuMtlSetCurrentRenderPlane(plane);
    }
  }

  if (g_unk009ca1dc != 0) {
    if ((g_unk00aca554_ad[area].flags & 1) != 0)
      FUN_004a6580(Area_PlayerModelList[0].model_id,
                   Area_PlayerModelList[1].model_id, area, level, 0);
    else if (Area_PlayerModelCount >= 2 && BonusArea == 0)
      FUN_004a6580(Area_PlayerModelList[0].model_id,
                   Area_PlayerModelList[1].model_id, area, level, 0);
    else
      FUN_004a6580(g_9363b0, g_9363b2, area, level, 0);
    list = g_unk009ca018;
    story = g_unk00aca288;
    g_unk009ca1dc = 0;
  } else {
    if (area != -1) {
      if (area != g_unk00aca34c) {
        FUN_004a9250(area, &list, &story);
      } else {
        list = 0;
        story = 0;
      }
    } else {
      FUN_004a9250(area, &list, &story);
    }
  }

  if (list != 0) {
    g_unk00aca5a0 = list;
    IconScenes_Load((ICONLISTENT_s *)list, 1, &g_unk00a958bc, &g_unk00a958c0);
    g_unk009ca224 = 1;
    Customiser_ClearFlags_00610c80(area != -1 &&
                                   (g_unk00aca554_ad[area].flags & 0x40) != 0);
    if (CutScenePlayer_Active() != NULL && g_unk00aca34c != -1 &&
        (g_unk00aca554_ad[g_unk00aca34c].flags & 0x40) != 0)
      g_unk00a94750 = 1;
    else
      g_unk00a94750 = g_unk00963fc4 == 0;
    APIResetCharacterRemap();
    g_unk009ca224 = 2;
    GameLoadCharacterModels((APICHARACTERMODELLIST_s *)list, 0, &g_unk00a958bc,
                            &g_unk00ab3af0, 1, area, g_unk00ab8eb0.void_ptr,
                            g_unk00ab8eb8.void_ptr);
    g_unk009ca224 = 3;
    g_unk00acb83c = g_unk00a958bc.addr - g_unk00a958b8.addr;
    if (reload == 0) {
      while (g_unk00a958bc.addr >= g_unk00a958c0.addr &&
             g_unk00a94740->count > 0) {
        g_unk00a958bc.void_ptr =
            g_unk00a94740->entries[g_unk00a94740->count - 1].ptr;
        FUN_00732690(g_unk00a94740->entries[g_unk00a94740->count - 1].ptr);
        g_unk00a94740
            ->remap[g_unk00a94740->entries[g_unk00a94740->count - 1].id] = -1;
        g_unk00a94740->count--;
      }
    }
    CharScenes_AreaLoad((u8 *)list, &g_unk00a958bc,
                        reload ? g_unk00ab8eb0 : g_unk00a958c0);
    if (area != -1) {
      VARIPTR end = reload ? g_unk00ab8eb0 : g_unk00a958c0;
      FUN_006125f0((i32)list, &g_unk00a958bc, end.addr,
                   (g_unk00aca554_ad[area].flags & 0x40) ? 2 : 0);
    }
    if (reload == 0 && partial == 0) {
      SetupWorldBuffers(g_unk00935480,
                        (g_unk00aca554_ad[area].flags & 8) ? 1 : 2);
    } else {
      i32 used = g_unk00a958bc.addr - g_unk00a958b8.addr;
      i32 size = g_unk00acb83c;
      if (size <= used)
        size = used;
      if ((g_unk00aca554_ad[area].flags & 0x40) != 0 && FUN_005fa160(area) == 0)
        size =
            (i32)(g_unk00ab8eb8.addr - g_unk00935480 - g_unk00a958b8.addr) / 2 +
            g_unk00935480;
      i32 cap = g_unk00a958c0.addr - g_unk00a958b8.addr;
      if ((size > cap && reload != 0) || (size < cap && partial != 0))
        SetupWorldBuffers(size, ((g_unk00aca554_ad[area].flags & 8) == 0 &&
                                 FUN_005fa160(area) != 0)
                                    ? 2
                                    : 1);
    }
  } else {
    g_unk009ca224 = 3;
  }

  if (story != 0)
    g_unk00aca5a4 = story;
  if (g_unk009ca998 != 0) {
    g_unk00ab39d8 = g_unk00aca8c4;
    g_unk00ab39d0 = 0;
    FUN_005c9860(0);
  }
  g_unk0093fa20 = 1;
}

// FUNCTION: LEGOBATMAN 0x004a9b20
void FUN_004a9b20() {
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++) {
    if (g_unk00ab364c_arr[i].f1fc & 1) {
      FreeTorpedoPacket(&g_unk00ab364c_arr[i].f114c);
      RemoveGameObject((char *)&g_unk00ab364c_arr[i], 1);
    }
  }
  if (g_unk009629c4 == -1 || g_unk009629c4 != g_unk00aca34c) {
    if (Customiser_GetUnk00acacf4() & 1) {
      FUN_00611070(0);
    }
    if (Customiser_GetUnk00acacf4() & 2) {
      FUN_00612c20(0);
    }
    APIDumpCharacterModels(0);
    IconScenes_Dump();
    CharScenes_AreaDump();
    if (big_icon_scene) {
      NuGScnRemove(big_icon_scene);
    }
    big_icon_scene = 0;
    if (area_scene) {
      NuGScnRemove(area_scene);
    }
    area_scene = 0;
    if (vehicle_scene) {
      NuGScnRemove(vehicle_scene);
    }
    vehicle_scene = 0;
    Particles_DumpAreaPage();
  }
}

// FUNCTION: LEGOBATMAN 0x004a9c60
void FUN_004a9c60(f32 a) {
  u8 alpha = (u8)(i32)(a * 64.0);
  SmartTextEx(g_unk00851578, 0.0f, g_unk00963450, 1.0f, g_unk0093faa4,
              g_unk0093faa4, g_unk0093faa4, 0, 0xff, 0xdf, 0, g_unk0096345c, 1,
              0, 0, alpha);
}

extern i32 g_unk009629c4;
extern char *g_unk009c59cc;
extern i32 g_unk00aca418, g_unk00aca420, g_unk00aca424, g_unk00aca428;
extern i32 g_unk00aca42c, g_unk00aca430, g_unk00aca434, g_unk00aca43c;
extern i32 g_unk00aca440, g_unk00aca444, g_unk00aca448, g_unk00aca44c;
extern i32 g_unk00aca450, g_unk00aca454, g_unk00aca458;
extern i32 g_unk00ab0854, g_unk00ab086c, g_unk00acb068;

// FUNCTION: LEGOBATMAN 0x004a7ad0
void FUN_004a7ad0(void) {
  i32 v;
  g_unk00aca428 = 0;
  if (g_unk009629c4 != -1) {
    v = *(u8 *)(g_unk009c59cc + g_unk009629c4 * 12 + 0x77dd);
  } else {
    v = 0;
  }
  g_unk00aca424 = v;
  g_unk00aca42c = v;
  g_unk00aca434 = 0;
  g_unk00aca450 = *(i32 *)(g_unk009c59cc + 0x7bb4);
  g_unk00aca458 &= ~1;
  g_unk00acb068 = 0;
  g_unk00ab086c = 0;
  g_unk00ab0854 = 0;
  g_unk00aca418 = 0;
  g_unk00aca420 = 0;
  g_unk00aca440 = 0;
  g_unk00aca448 = 0;
  g_unk00aca444 = 0;
  g_unk00aca44c = 0;
  g_unk00aca430 = 0;
  g_unk00aca43c = 0;
  g_unk00aca454 = 0;
}

#include <string.h>
struct SPROG_ENTRY {
  u32 frame : 11;
  u32 visible : 1;
  u32 playing : 1;
  u32 waiting : 1;
  u32 repeating : 1;
  u32 unused : 17;
  f32 tfactor;
};
struct SPROG {
  SPROG_ENTRY specials[0x500];
};
struct SPROG_SCN {
  char pad0[0x54];
  void **anim_data;
};
struct SPROG_ANIM {
  char pad0[0x40];
  f32 tfactor;
  char pad44[8];
  f32 ltime;
  u32 flags;
  f32 fparam1;
  char pad58[4];
  u16 animation_index;
};
int NuSpecialGetVisibilityFn(nuhspecial_s *sp);
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);

// FUNCTION: LEGOBATMAN 0x004a9d10
void StoreSceneProgress(SPROG_SCN *scene, SPROG *progress, i32 copy_tfactor) {
  nuhspecial_s special;
  SPROG_ANIM *animation;
  i32 count;
  i32 i;

  if (scene == NULL || progress == NULL) {
    return;
  }
  memset(progress, 0, sizeof(*progress));
  count = NuSpecialGetNumSpecials((nugscn_s *)scene);
  for (i = 0; i < count; ++i) {
    if (i != 0) {
      NuSpecialGetNext(&special);
    } else {
      NuSpecialGetFirst((nugscn_s *)scene, &special, 1);
    }
    progress->specials[i].visible = NuSpecialGetVisibilityFn(&special);
    if (scene->anim_data == NULL) {
      continue;
    }
    animation = (SPROG_ANIM *)NuSpecialGetInstAnim(&special);
    if (animation == NULL ||
        scene->anim_data[animation->animation_index] == NULL) {
      continue;
    }
    if (animation->ltime <= 2048.0f && animation->ltime >= 0.0f) {
      progress->specials[i].frame = (u32)animation->ltime;
    } else {
      progress->specials[i].frame = 1;
    }
    progress->specials[i].playing = animation->flags & 1;
    progress->specials[i].waiting = (animation->flags >> 2) & 1;
    progress->specials[i].repeating = (animation->flags >> 3) & 1;
    progress->specials[i].tfactor = animation->tfactor;
    if (copy_tfactor != 0) {
      animation->fparam1 = animation->tfactor;
    }
  }
}

struct RS_M {
  f32 m[16];
};
struct RS_ANIM {
  RS_M matrix;
  f32 tfactor;
  char pad44[8];
  f32 ltime;
  u32 flags;
  char pad54[4];
  f32 prev_eval_time;
  u16 animation_index;
  char pad5e[2];
};
struct RS_SCN {
  char pad0[0x4c];
  RS_ANIM *instance_animations;
  RS_M *instance_animation_matrices;
  void **instance_animation_data;
};
struct RS_PROG {
  SPROG_ENTRY specials[0x500];
};
extern "C" void NuAnimData2CalcMatrix(void *data, int a, f32 t, void *mtx);
numtx_s *NuSpecialGetMtx(nuhspecial_s *sp);
void NuSpecialSetDrawMtx(nuhspecial_s *sp, numtx_s *m);
void NuSpecialUpdate(nuhspecial_s *sp);

// FUNCTION: LEGOBATMAN 0x004a9ef0
void ResetScene(RS_SCN *scene, RS_PROG *progress) {
  i32 count;
  i32 i;
  nuhspecial_s special;
  RS_ANIM *animation;
  void *data;
  RS_M *base;
  u32 packed;
  if (scene == NULL || progress == NULL) {
    return;
  }
  count = NuSpecialGetNumSpecials((nugscn_s *)scene);
  if (count == 0) {
    return;
  }
  for (i = 0; i < count; ++i) {
    if (i != 0) {
      NuSpecialGetNext(&special);
    } else {
      NuSpecialGetFirst((nugscn_s *)scene, &special, 1);
    }
    packed = ((u32 *)progress)[i * 2];
    NuSpecialSetVisibility(&special, (packed >> 11) & 1);
    base = (RS_M *)NuSpecialGetMtx(&special);
    NuSpecialSetDrawMtx(&special, (numtx_s *)base);
    NuSpecialUpdate(&special);
    if (scene->instance_animation_data == NULL) {
      continue;
    }
    animation = (RS_ANIM *)NuSpecialGetInstAnim(&special);
    if (animation == NULL) {
      continue;
    }
    data = scene->instance_animation_data[animation->animation_index];
    if (data == NULL) {
      continue;
    }
    animation->ltime = (f32)(((u32 *)progress)[i * 2] & 0x7ff);
    packed = ((u32 *)progress)[i * 2];
    animation->flags = (animation->flags & ~1u) | ((packed >> 12) & 1);
    packed = ((u32 *)progress)[i * 2];
    animation->flags = (animation->flags & ~4u) | ((packed >> 11) & 4);
    packed = ((u32 *)progress)[i * 2];
    animation->flags = (animation->flags & ~8u) | ((packed >> 11) & 8);
    animation->tfactor = ((f32 *)progress)[i * 2 + 1];
    animation->prev_eval_time = animation->ltime;
    NuAnimData2CalcMatrix(data, 0, animation->ltime, &animation->matrix);
    scene->instance_animation_matrices[animation - scene->instance_animations] =
        animation->matrix;
    animation->matrix.m[12] += base->m[12];
    animation->matrix.m[13] += base->m[13];
    animation->matrix.m[14] += base->m[14];
  }
}

// FUNCTION: LEGOBATMAN 0x004aa100
extern "C" SCENESPECIALPROGRESS *FindSceneStateObj(nugscn_s *scene,
                                                   SCENEPROGRESS *progress,
                                                   nuhspecial_s *target) {
  i32 count;
  i32 i;
  nuhspecial_s special;
  if (scene != 0 && progress != 0 && target != 0) {
    count = NuSpecialGetNumSpecials(scene);
    if (count == 0) {
      return 0;
    }
    for (i = 0; i < count; ++i) {
      if (i != 0) {
        NuSpecialGetNext(&special);
      } else {
        NuSpecialGetFirst(scene, &special, 1);
      }
      if (NuSpecialCompare(&special, target)) {
        return &progress->specials[i];
      }
    }
  }
  return 0;
}

extern nuvec_s v000;

// Views of the portal fields of nugscn_s and its display list.
struct Unk4aa1b0Vec4 {
  f32 x, y, z, w;
};
struct Unk4aa1b0Bounds {
  Unk4aa1b0Vec4 center;
  Unk4aa1b0Vec4 extent;
};
struct Unk4aa1b0DisplayList {
  u8 pad0[0x74];
  u32 : 5;
  u32 material_layer_mask : 8;
  u32 : 1;
  u32 center_extent_bounds : 1; // 0x74 bit 14
};
struct Unk4aa1b0Gscn {
  u8 pad0[0xf4];
  i32 portal_instance_count; // 0xf4
  u8 padf8[0xfc - 0xf8];
  Unk4aa1b0Bounds *portal_boxes; // 0xfc
  u8 pad100[0x110 - 0x100];
  Unk4aa1b0DisplayList *display_list; // 0x110
};
#define GSCN(world) ((Unk4aa1b0Gscn *)(world)->scn140)

// FUNCTION: LEGOBATMAN 0x004aa1b0
void FUN_004aa1b0(WORLDINFO_s *world) {
  nuvec_s minimum = v000;
  nuvec_s maximum = v000;
  i32 index;

  if (world == NULL || GSCN(world) == NULL) {
    return;
  }
  for (index = 0; index < GSCN(world)->portal_instance_count * 2; index += 2) {
    nuvec_s box_minimum;
    nuvec_s box_maximum;

    if (GSCN(world)->display_list != NULL &&
        GSCN(world)->display_list->center_extent_bounds > 0) {
      box_minimum.x = (&GSCN(world)->portal_boxes->center)[index].x -
                      (&GSCN(world)->portal_boxes->center)[index + 1].x;
      box_minimum.y = (&GSCN(world)->portal_boxes->center)[index].y -
                      (&GSCN(world)->portal_boxes->center)[index + 1].y;
      box_minimum.z = (&GSCN(world)->portal_boxes->center)[index].z -
                      (&GSCN(world)->portal_boxes->center)[index + 1].z;
      box_maximum.x = (&GSCN(world)->portal_boxes->center)[index + 1].x +
                      (&GSCN(world)->portal_boxes->center)[index].x;
      box_maximum.y = (&GSCN(world)->portal_boxes->center)[index].y +
                      (&GSCN(world)->portal_boxes->center)[index + 1].y;
      box_maximum.z = (&GSCN(world)->portal_boxes->center)[index].z +
                      (&GSCN(world)->portal_boxes->center)[index + 1].z;
    } else {
      box_minimum.x = (&GSCN(world)->portal_boxes->center)[index].x;
      box_minimum.y = (&GSCN(world)->portal_boxes->center)[index].y;
      box_minimum.z = (&GSCN(world)->portal_boxes->center)[index].z;
      box_maximum.x = (&GSCN(world)->portal_boxes->center)[index + 1].x;
      box_maximum.y = (&GSCN(world)->portal_boxes->center)[index + 1].y;
      box_maximum.z = (&GSCN(world)->portal_boxes->center)[index + 1].z;
    }
    if (box_minimum.x < minimum.x) {
      minimum.x = box_minimum.x;
    }
    if (box_maximum.x > maximum.x) {
      maximum.x = box_maximum.x;
    }
    if (box_minimum.y < minimum.y) {
      minimum.y = box_minimum.y;
    }
    if (box_maximum.y > maximum.y) {
      maximum.y = box_maximum.y;
    }
    if (box_minimum.z < minimum.z) {
      minimum.z = box_minimum.z;
    }
    if (box_maximum.z > maximum.z) {
      maximum.z = box_maximum.z;
    }
  }
  *(nuvec_s *)((u8 *)world + 0x158) = maximum; // level_max
  *(nuvec_s *)((u8 *)world + 0x14c) = minimum; // level_min
}

// FUNCTION: LEGOBATMAN 0x004aacb0
void Credits_LoadImages(WORLDINFO_s *wi) {
  char name[64];
  wi->i2974 = -1;
  if (LastAData)
    wi->i2974 = LastAData->b8e;
  if (wi->i2974 == -1) {
    if (EPISODECOUNT > 0)
      wi->i2974 = qrand() / (0xffff / EPISODECOUNT + 1);
    if (wi->i2974 == -1)
      return;
  }
  NuStrCpy(name, "levels\\titles\\pictures");
  if (EDataList[wi->i2974].flags1b & 1)
    NuStrCat(name, "_1.gsc");
  else
    NuStrCat(name, "_2.gsc");
  wi->scn148 = NuGScnRead(&wi->buf104, wi->bufEnd108, name);
}

void Credits_Init(void);

// GLOBAL: LEGOBATMAN 0x00a95d88
extern char *(*g_unk00a95d88)(void);
// GLOBAL: LEGOBATMAN 0x0093fc68
extern f32 g_unk0093fc68;
// GLOBAL: LEGOBATMAN 0x0093fc6c
extern f32 g_unk0093fc6c;
// GLOBAL: LEGOBATMAN 0x009ca9a8
extern f32 g_unk009ca9a8;
// GLOBAL: LEGOBATMAN 0x009686d4
extern i32 g_unk009686d4;
extern numtx_s g_unk009ca720;

// FUNCTION: LEGOBATMAN 0x004aade0
static void Credits_InitGame2(WORLDINFO_s *world) {
  if (g_unk00a95d88 != 0) {
    char *name = g_unk00a95d88();
    if (name != 0) {
      world->current_level->music_tracks[0][1] =
          music_man.GetTrackHandle(1, name);
      world->current_level->music_tracks[0][0] =
          world->current_level->music_tracks[0][1];
      world->current_level->music_tracks[1][1] =
          music_man.GetTrackHandle(2, name);
      world->current_level->music_tracks[1][0] =
          world->current_level->music_tracks[1][1];
      world->current_level->music_tracks[2][1] =
          music_man.GetTrackHandle(0x20, name);
      world->current_level->music_tracks[2][0] =
          world->current_level->music_tracks[2][1];
    }
  }
  ((void (*)(WORLDINFO_s *))Credits_Init)(world);
  Credits_Init_Game(world);
  nuvec_s scale;
  scale.z = g_unk0093fc68;
  scale.y = g_unk0093fc68;
  scale.x = g_unk0093fc68;
  NuMtxSetScale(&g_unk009ca720, &scale);
  g_unk009ca720.m31 = g_unk009ca9a8;
  g_unk009ca720.m32 = g_unk0093fc6c;
  g_unk009686d4 = 5;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_credits_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

void Credits_GetInfo(f32 *duration, i32 *flag, f32 *alpha);
f32 SeekLinearF(f32 current, f32 target, f32 step);
extern f32 FRAMETIME;

// FUNCTION: LEGOBATMAN 0x004aaf20
void Credits_Update_Game(void) {
  i32 flag;

  Credits_GetInfo(0, &flag, 0);
  g_unk_00aca844 = (flag == 0) ? 1.0f : 0.0f;
  g_unk_00aca840 =
      SeekLinearF(g_unk_00aca840, g_unk_00aca844, FRAMETIME * 2.0f);
}

extern i32 g_unk_00aca694;

struct LEVELFIXUP;
void Levels_FixUp(LEVELFIXUP *fixup);
LEVELDATA_s *Level_FindByName(char *name, i32 *idx_out);
extern LEVELFIXUP LevelFixupTable[];
extern LEVELDATA_s *TITLES_LDATA;
extern LEVELDATA_s *STATUS_LDATA;
extern LEVELDATA_s *CREDITS_LDATA;
extern LEVELDATA_s *BatcaveLevels[6];
extern LEVELDATA_s *BatcaveLevelE;
extern LEVELDATA_s *BatcaveLevelA;
extern LEVELDATA_s *Chapter1IntroALevel;
extern LEVELDATA_s *GothamStreetsIntroLevel;
extern LEVELDATA_s *LDataList;
extern i32 LEVELCOUNT;
extern i32 TitleSeqTracks[6];
void Titles_Init(void);
void Titles_Draw(void *world);
void UpdateStatusScreen(void);
void DrawStatusScreen(void);
void Credits_Load(void);
void Credits_DrawGame(void);
void Credits_DrawPanel(void);
void Level_Thunk_401cad(void);
void Level_Thunk_401906(void);
void Level_Thunk_4017b7(void);
void Level_Thunk_4026fd(void);
void Level_Thunk_40190b(void);
void Level_Thunk_402671(void);
void Level_Thunk_401753(void);
void Level_Thunk_401299(void);
void Level_StatusUpdate2(void);

extern i32 GAMEDEMO;
char *Text_GetLanguagePath(i32 language);

// FUNCTION: LEGOBATMAN 0x004aac20
static void DemoLevelPath(char *dst) {
  i32 flag = 0;
  if (g_a96070 == flag) {
    flag = 1;
  }
  NuStrCpy(dst, "demo_");
  if (flag) {
    if (Text_Language == 5) {
      NuStrCat(dst, "usfrench");
    } else if (Text_Language == 6) {
      NuStrCat(dst, "usspanish");
    } else {
      NuStrCat(dst, "us");
    }
  } else {
    NuStrCat(dst, Text_GetLanguagePath(Text_Language));
  }
}

// GLOBAL: LEGOBATMAN 0x0093fa24
extern f32 g_unk0093fa24;
// GLOBAL: LEGOBATMAN 0x009ca720
extern numtx_s g_unk009ca720;
// GLOBAL: LEGOBATMAN 0x00ad1a60
extern f32 g_unk00ad1a60;
// GLOBAL: LEGOBATMAN 0x00ad1a6c
extern i32 g_unk00ad1a6c;
void NuMtxPreScale(numtx_s *m, nuvec_s *s);
void NuMtxPreRotateZ(numtx_s *m, i32 a);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);

// FUNCTION: LEGOBATMAN 0x004aafa0
void Credits_Draw_Game(WORLDINFO_s *world) {
  if (Credits_SpecialCount > 0 && g_unk_00aca840 > 0.0f && g_unk00ad1a6c == 0) {
    f32 time = g_unk00ad1a60;
    f32 duration;
    f32 alpha;
    Credits_GetInfo(&duration, NULL, &alpha);
    alpha = g_unk0093fa24 * g_unk_00aca840 * alpha;
    duration -= 1.0f;
    f32 interval = (f32)(((f64)duration - 1.0) / Credits_SpecialCount);
    f32 picture_duration = interval + 1.0f;
    for (i32 i = 0; i < Credits_SpecialCount; ++i) {
      f64 hold_duration = (f64)picture_duration - 1.0;
      f32 start = interval * i + 1.0;
      f32 hold_end = start + hold_duration;
      f32 end = start + picture_duration;
      if (time > start) {
        f32 fade;
        f32 fade_in_end = start + 1.0f;
        if (time < fade_in_end) {
          fade = time - start;
        } else if (time < hold_end) {
          fade = 1.0f;
        } else if (time < end) {
          fade = 1.0f - (time - hold_end);
        } else {
          fade = 0.0f;
        }
        fade *= alpha;
        if (fade > 0.0f && NuSpecialExistsFn(&Credits_Specials[i]) != 0) {
          f32 progress = (f32)(((f64)time - start) / ((f64)end - start));
          NUMTX matrix = g_unk009ca720;
          NUVEC scale;
          scale.x = scale.y = scale.z = progress * 0.2f + 1.1f;
          NuMtxPreScale(&matrix, &scale);
          NuMtxPreRotateZ(&matrix, (i32)(progress * 1092.0 - 546.0));
          matrix.m31 = progress * 0.15f - 0.075f;
          NuSpecialDrawAtAlpha(&Credits_Specials[i], &matrix, fade);
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004ab260
void FUN_004ab260(WORLDINFO_s *world) {
  char name[64];
  memset(&g_unk009ca300[0], 0, sizeof(g_unk009ca300[0]));
  if (world->scn148 != 0) {
    DemoLevelPath(name);
    NuSpecialFind(world->scn148, g_unk009ca300, name, 1);
  }
  if (GAMEDEMO != 0) {
    g_unk_00aca840 = 0.0f;
  }
}

// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
extern i32 GAMEDEMO;
extern i32 g_unk00aca89c;
i32 FUN_0073c990(f32 v);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);

// FUNCTION: LEGOBATMAN 0x004ab2f0
void FUN_004ab2f0(void) {
  f32 ft = FRAMETIME;
  g_unk_00aca840 = g_unk_00aca840 + ft;
  if (g_unk_00aca840 > 9.3f && GAMEDEMO == 1 && g_unk00aca89c == 0) {
    g_unk_00aca840 = 9.3f;
  }
  if (NuSpecialExistsFn(g_unk009ca300) != 0 && g_unk_00aca840 < 9.9f) {
    numtx_s mtx = *NuSpecialGetDrawMtx(g_unk009ca300);
    f32 alpha;
    if (g_unk_00aca840 <= 9.3f) {
      alpha = 1.0f;
    } else {
      alpha = NuSinApprox(
          0x4000 -
          (i32)(((g_unk_00aca840 - (f64)9.3f) / (f64)0.6f) * -16384.0));
    }
    NuSpecialDrawAtAlpha(g_unk009ca300, &mtx, alpha);
  }
}

// FUNCTION: LEGOBATMAN 0x004ab420
void FixUpLevels(void) {
  LEVELDATA_s *level;
  i32 index;
  Levels_FixUp(LevelFixupTable);
  level = Level_FindByName("titles", 0);
  TITLES_LDATA = level;
  if (level != 0) {
    level->fns[1] = (void (*)(void))Titles_Init;
    TITLES_LDATA->fns[4] = (void (*)(void))Titles_Update;
    TITLES_LDATA->fns[7] = (void (*)(void))Titles_Draw;
    TITLES_LDATA->flags &= ~0xa;
    TITLES_LDATA->music_tracks[0][0] = TITLES_LDATA->music_tracks[0][1] =
        music_man.GetTrackHandle(1, "titles");
    TITLES_LDATA->music_tracks[1][0] = TITLES_LDATA->music_tracks[1][1] =
        music_man.GetTrackHandle(2, "titles");
    TITLES_LDATA->music_tracks[2][0] = TITLES_LDATA->music_tracks[2][1] =
        music_man.GetTrackHandle(0x20, "titles");
    TitleSeqTracks[1] = TitleSeqTracks[0] =
        music_man.GetTrackHandle(1, "title_seq");
    TitleSeqTracks[3] = TitleSeqTracks[2] =
        music_man.GetTrackHandle(2, "title_seq");
    TitleSeqTracks[5] = TitleSeqTracks[4] =
        music_man.GetTrackHandle(0x20, "title_seq");
  }
  level = Level_FindByName("status", 0);
  STATUS_LDATA = level;
  if (level != 0) {
    level->fns[4] = (void (*)(void))UpdateStatusScreen;
    STATUS_LDATA->fns[7] = (void (*)(void))DrawStatusScreen;
    STATUS_LDATA->flags |= 0x400;
    STATUS_LDATA->flags &= ~0xa;
  }
  level = Level_FindByName("credits", 0);
  CREDITS_LDATA = level;
  if (level != 0) {
    level->flags = 0;
    CREDITS_LDATA->fns[0] = (void (*)(void))Credits_Load;
    CREDITS_LDATA->fns[1] = (void (*)(void))Credits_InitGame2;
    CREDITS_LDATA->fns[4] = (void (*)(void))Credits_Update_Game;
    CREDITS_LDATA->fns[6] = (void (*)(void))Credits_DrawGame;
    CREDITS_LDATA->fns[7] = (void (*)(void))Credits_DrawPanel;
  }
  BatcaveLevels[0] = Level_FindByName("batcave_a", 0);
  BatcaveLevels[1] = Level_FindByName("batcave_b", 0);
  BatcaveLevels[2] = Level_FindByName("batcave_c", 0);
  BatcaveLevels[3] = Level_FindByName("batcave_d", 0);
  BatcaveLevels[4] = Level_FindByName("batcave_e", 0);
  BatcaveLevels[5] = Level_FindByName("batcave_f", 0);
  BatcaveLevelA = BatcaveLevels[0];
  BatcaveLevelE = BatcaveLevels[4];
  level = LDataList;
  for (index = 0; index < LEVELCOUNT; ++index, ++level) {
    if ((level->flags & 0x1000000) != 0) {
      level->fns[0] = Level_Thunk_401cad;
      level->fns[1] = Level_Thunk_401906;
      level->fns[2] = Level_Thunk_4017b7;
      level->fns[4] = Level_Thunk_4026fd;
      level->fns[5] = 0;
      level->fns[6] = Level_Thunk_40190b;
      level->fns[7] = Level_Thunk_402671;
      level->fns[8] = Level_Thunk_401753;
      level->fns[9] = Level_Thunk_401299;
    } else if ((level->flags & 0x400) != 0 || level == STATUS_LDATA) {
      level->fns[2] = Level_StatusUpdate2;
      level->fns[4] = (void (*)(void))UpdateStatusScreen;
      level->fns[7] = (void (*)(void))DrawStatusScreen;
    }
  }
  Chapter1IntroALevel = Level_FindByName("chapter1_introa", 0);
  GothamStreetsIntroLevel = Level_FindByName("gothamstreets_intro", 0);
}

#if 0
// from saga-pc legogame/levels.cpp
extern "C" void FixUpLevels(struct level_fixup_s *fixup) {
    LEVELDATA *level;
    i32 index;
    Levels_FixUp(fixup);
    level = Level_FindByName("titles", NULL);
    TITLES_LDATA = level;
    if (level != NULL) {
        TITLES_LDATA->init = Titles_Init;
        TITLES_LDATA->update = Titles_Update;
        TITLES_LDATA->draw = Titles_Draw;
        TITLES_LDATA->flags &= ~(LEVEL_GAMEPLAY | LEVEL_TERRAIN);
        TITLES_LDATA->music_index = GetMusicIndex("titles", MusicInfo, -1);
        TITLES_LDATA->music_tracks[0] = TITLES_LDATA->music_tracks[1] = music_man.GetTrackHandle(1, "titles");
        TITLES_LDATA->music_tracks[2] = TITLES_LDATA->music_tracks[3] = music_man.GetTrackHandle(2, "titles");
        TITLES_LDATA->music_tracks[4] = TITLES_LDATA->music_tracks[5] = music_man.GetTrackHandle(0x20, "titles");
    }
    level = Level_FindByName("status", NULL);
    STATUS_LDATA = level;
    if (level != NULL) {
        STATUS_LDATA->update = UpdateStatusScreen;
        STATUS_LDATA->draw_panel = DrawStatusScreen;
        STATUS_LDATA->flags |= LEVEL_STATUS;
        STATUS_LDATA->flags &= ~(LEVEL_GAMEPLAY | LEVEL_TERRAIN);
    }
    level = Level_FindByName("credits", NULL);
    CREDITS_LDATA = level;
    if (level != NULL) {
        level->flags = 0;
        CREDITS_LDATA->load = Credits_Load;
        CREDITS_LDATA->init = Credits_Init_Game;
        CREDITS_LDATA->update = Credits_Update_Game;
        CREDITS_LDATA->draw = Credits_Draw_Game;
        CREDITS_LDATA->draw_panel = Credits_DrawPanel;
    }
    if (StartupGameFlag0 == 0) {
        if (StartupGameFlag1 != 0) {
            level = Level_FindByName("losttemple_a", NULL);
            dat_0087b2c4 = level;
            level = Level_FindByName("losttemple_c", NULL);
            UpdateSockets_LDATA = level;
            if (level != NULL) {
                UpdateSockets_LDATA->reset = LostTempleC_Reset;
                UpdateSockets_LDATA->update = LostTempleC_Update;
            }
            level = Level_FindByName("losttemple_d", NULL);
            dat_0087b2cc = level;
            level = Level_FindByName("losttemple_e", NULL);
            dat_0087b2d0 = level;
            level = Level_FindByName("losttemple_f", NULL);
            dat_0087b2d4 = level;
            level = Level_FindByName("losttemple_outrowin", NULL);
            dat_0087b2d8 = level;
            level = Level_FindByName("losttemple_outrolose", NULL);
            dat_0087b2dc = level;
            level = Level_FindByName("map", NULL);
            HUB_LDATA = level;
            if (level != NULL) {
                HUB_LDATA->load = Hub_Load;
                HUB_LDATA->init = Hub_Init;
                HUB_LDATA->reset = Hub_Reset;
                HUB_LDATA->update = Hub_Update;
                HUB_LDATA->draw = Hub_Draw3D;
                HUB_LDATA->draw_panel = Hub_DrawPanel;
            }
            level = Level_FindByName("speederchase_a", NULL);
            SPEEDERCHASEA_LDATA = level;
            if (level != NULL) {
                SPEEDERCHASEA_LDATA->init = SpeederChaseA_Init;
                SPEEDERCHASEA_LDATA->reset = SpeederChaseA_Reset;
                SPEEDERCHASEA_LDATA->update = SpeederChaseA_Update;
                SPEEDERCHASEA_LDATA->draw_panel = SpeederChaseA_Panel;
            }
            level = Level_FindByName("negotiations_a", NULL);
            NEGOTIATIONSA_LDATA = level;
            level = Level_FindByName("negotiations_b", NULL);
            NEGOTIATIONSB_LDATA = level;
            level = Level_FindByName("negotiations_c", NULL);
            NEGOTIATIONSC_LDATA = level;
            level = Level_FindByName("gungan_a", NULL);
            GUNGAN_A_LDATA = level;
            if (level != NULL) {
                GUNGAN_A_LDATA->init = GunganA_Init;
                GUNGAN_A_LDATA->update = GunganA_Update;
            }
            level = Level_FindByName("rescue_c", NULL);
            RESCUEC_LDATA = level;
            level = Level_FindByName("PodRace_Arrival1", NULL);
            WorldArchiveOneLevels[0] = level;
            level = Level_FindByName("PodRace_Arrival2", NULL);
            WorldArchiveOneLevels[1] = level;
            level = Level_FindByName("PodRace_Arrival3", NULL);
            WorldArchiveOneLevels[2] = level;
            level = Level_FindByName("PodRace_Arrival4", NULL);
            WorldArchiveOneLevels[3] = level;
            level = Level_FindByName("PodRace_Intro", NULL);
            WorldArchiveOneLevels[4] = level;
            level = Level_FindByName("PodRace_B", NULL);
            WorldArchiveOneLevels[5] = level;
            level = Level_FindByName("PodRace_C", NULL);
            WorldArchiveOneLevels[6] = level;
            level = Level_FindByName("PodRace_A", NULL);
            WorldArchiveOneLevels[7] = level;
            level = Level_FindByName("PodRace_Outro1", NULL);
            WorldArchiveOneLevels[8] = level;
            level = Level_FindByName("PodRace_Outro2", NULL);
            WorldArchiveOneLevels[9] = level;
            level = Level_FindByName("PodRace_Status", NULL);
            WorldArchiveOneLevels[10] = level;
            level = Level_FindByName("ANewHope_Intro", NULL);
            WorldArchiveThreeLevels[0] = level;
            level = Level_FindByName("ANewHope_A", NULL);
            WorldArchiveThreeLevels[1] = level;
            level = Level_FindByName("ANewHope_B", NULL);
            WorldArchiveThreeLevels[2] = level;
            level = Level_FindByName("ANewHope_Status", NULL);
            WorldArchiveThreeLevels[3] = level;
            level = Level_FindByName("podrace_b", NULL);
            PODRACEB_LDATA = level;
            if (level != NULL) {
                PODRACEB_LDATA->init = PodRaceBInit;
                PODRACEB_LDATA->reset = PodRaceBReset;
                PODRACEB_LDATA->update = PodRaceBUpdate;
                PODRACEB_LDATA->always_update = PodRaceAlwasyUpdate;
                PODRACEB_LDATA->draw_panel = PodRacePanel;
            }
            level = Level_FindByName("podrace_a", NULL);
            PODRACEA_LDATA = level;
            if (level != NULL) {
                PODRACEA_LDATA->init = PodRaceAInit;
                PODRACEA_LDATA->reset = PodRaceAReset;
                PODRACEA_LDATA->update = PodRaceA_Update;
                PODRACEA_LDATA->always_update = PodRaceA_AlwaysUpdate;
                PODRACEA_LDATA->draw = PodRaceA_Draw;
                PODRACEA_LDATA->draw_panel = PodRacePanel;
            }
            level = Level_FindByName("podrace_c", NULL);
            dat_0087b0b4 = level;
            if (level != NULL) {
                dat_0087b0b4->init = PodRaceCInit;
                dat_0087b0b4->reset = PodRaceCReset;
                dat_0087b0b4->update = PodRaceCUpdate;
                dat_0087b0b4->always_update = PodRaceAlwasyUpdate;
                dat_0087b0b4->draw_panel = PodRacePanel;
            }
            level = Level_FindByName("PodRace_Outro1", NULL);
            dat_0087b0b8 = level;
            level = Level_FindByName("podrace_status", NULL);
            dat_0087b0bc = level;
            level = Level_FindByName("PodSprint_A", NULL);
            PODSPRINTA_LDATA = level;
            if (level != NULL) {
                PODSPRINTA_LDATA->init = PodSprintA_Init;
                PODSPRINTA_LDATA->reset = PodSprintA_Reset;
                PODSPRINTA_LDATA->update = PodSprintA_Update;
                PODSPRINTA_LDATA->draw_panel = PodSprintA_Panel;
            }
            level = Level_FindByName("AnakinsFlight_B", NULL);
            ANAKINSFLIGHTB_LDATA = level;
            if (level != NULL) {
                ANAKINSFLIGHTB_LDATA->init = AnakinsFlightB_Init;
                ANAKINSFLIGHTB_LDATA->update = AnakinsFlightB_Update;
                ANAKINSFLIGHTB_LDATA->draw = AnakinsFlightB_Draw;
            }
            level = Level_FindByName("retake_b", NULL);
            RETAKEB_LDATA = level;
            level = Level_FindByName("retake_d", NULL);
            RETAKED_LDATA = level;
            level = Level_FindByName("retake_e", NULL);
            RETAKEE_LDATA = level;
            level = Level_FindByName("retake_g", NULL);
            RETAKEG_LDATA = level;
            if (level != NULL) {
                RETAKEG_LDATA->init = RetakeG_Init;
                RETAKEG_LDATA->reset = RetakeG_Reset;
                RETAKEG_LDATA->update = RetakeG_Update;
                RETAKEG_LDATA->draw_panel = RetakeG_Panel;
            }
            level = Level_FindByName("Maul_A", NULL);
            MAULA_LDATA = level;
            if (level != NULL) {
                MAULA_LDATA->init = MaulA_Init;
                MAULA_LDATA->reset = MaulA_Reset;
                MAULA_LDATA->update = MaulA_Update;
                MAULA_LDATA->draw_panel = MaulA_Panel;
            }
            level = Level_FindByName("Maul_B", NULL);
            dat_0087b0dc = level;
            level = Level_FindByName("Maul_D", NULL);
            MAULD_LDATA = level;
            if (level != NULL) {
                MAULD_LDATA->init = MaulD_Init;
                MAULD_LDATA->update = MaulD_Update;
            }
            level = Level_FindByName("Maul_E", NULL);
            MAULE_LDATA = level;
            if (level != NULL) {
                MAULE_LDATA->init = MaulE_Init;
                MAULE_LDATA->update = MaulE_Update;
            }
            level = Level_FindByName("Maul_F", NULL);
            MAULF_LDATA = level;
            if (level != NULL) {
                MAULF_LDATA->init = MaulF_Init;
                MAULF_LDATA->reset = MaulF_Reset;
                MAULF_LDATA->update = MaulF_Update;
                MAULF_LDATA->draw_panel = MaulF_Panel;
            }
            level = Level_FindByName("Jedi_B", NULL);
            JEDI_B_LDATA = level;
            if (level != NULL) {
                JEDI_B_LDATA->init = JediB_Init;
                JEDI_B_LDATA->reset = JediB_Reset;
                JEDI_B_LDATA->update = JediB_Update;
                JEDI_B_LDATA->draw_panel = JediB_DrawPanel;
            }
            level = Level_FindByName("Jedi_Outro", NULL);
            dat_0087b0f0 = level;
            level = Level_FindByName("gunship_a", NULL);
            GUNSHIPA_LDATA = level;
            if (level != NULL) {
                GUNSHIPA_LDATA->init = GunshipA_Init;
                GUNSHIPA_LDATA->update = GunshipA_Update;
                GUNSHIPA_LDATA->draw = GunshipA_Draw;
            }
            level = Level_FindByName("gunship_b", NULL);
            GUNSHIPB_LDATA = level;
            if (level != NULL) {
                GUNSHIPB_LDATA->reset = GunshipB_Reset;
            }
            level = Level_FindByName("bonus_gunship_a", NULL);
            BONUS_GUNSHIPA_LDATA = level;
            if (level != NULL) {
                BONUS_GUNSHIPA_LDATA->reset = BonusGunshipA_Reset;
                BONUS_GUNSHIPA_LDATA->update = BonusGunshipA_Update;
            }
            level = Level_FindByName("bonus_gunship_b", NULL);
            BONUS_GUNSHIPB_LDATA = level;
            if (level != NULL) {
                BONUS_GUNSHIPB_LDATA->init = BonusGunshipB_Init;
                BONUS_GUNSHIPB_LDATA->reset = BonusGunshipB_Reset;
                BONUS_GUNSHIPB_LDATA->update = BonusGunshipB_Update;
                BONUS_GUNSHIPB_LDATA->draw_panel = BonusGunshipB_Panel;
            }
            level = Level_FindByName("pursuit_a", NULL);
            CollisionVehicleExcludedLevel = level;
            if (level != NULL) {
                CollisionVehicleExcludedLevel->init = BountyHunterPursuitA_Init;
                CollisionVehicleExcludedLevel->reset = BountyHunterPursuitA_Reset;
                CollisionVehicleExcludedLevel->update = BountyHunterPursuitA_Update;
            }
            level = Level_FindByName("pursuit_b", NULL);
            BOUNTYHUNTERPURSUITB_LDATA = level;
            if (level != NULL) {
                BOUNTYHUNTERPURSUITB_LDATA->init = BountyHunterPursuitB_Init;
                BOUNTYHUNTERPURSUITB_LDATA->reset = BountyHunterPursuitB_Reset;
                BOUNTYHUNTERPURSUITB_LDATA->update = BountyHunterPursuitB_Update;
            }
            level = Level_FindByName("pursuit_c", NULL);
            BOUNTYHUNTERPURSUITC_LDATA = level;
            if (level != NULL) {
                BOUNTYHUNTERPURSUITC_LDATA->init = BountyHunterPursuitC_Init;
                BOUNTYHUNTERPURSUITC_LDATA->reset = BountyHunterPursuitC_Reset;
                BOUNTYHUNTERPURSUITC_LDATA->update = BountyHunterPursuitC_Update;
            }
            level = Level_FindByName("pursuit_d", NULL);
            BOUNTYHUNTERPURSUITD_LDATA = level;
            if (level != NULL) {
                BOUNTYHUNTERPURSUITD_LDATA->init = BountyHunterPursuitD_Init;
                BOUNTYHUNTERPURSUITD_LDATA->reset = BountyHunterPursuitD_Reset;
                BOUNTYHUNTERPURSUITD_LDATA->update = BountyHunterPursuitD_Update;
            }
            level = Level_FindByName("pursuit_e", NULL);
            BOUNTYHUNTERPURSUITE_LDATA = level;
            level = Level_FindByName("dogfight_a", NULL);
            DOGFIGHTA_LDATA = level;
            if (level != NULL) {
                DOGFIGHTA_LDATA->init = ChrisDogFightAInit;
                DOGFIGHTA_LDATA->reset = ChrisDogFightAReset;
                DOGFIGHTA_LDATA->update = ChrisDogFightAUpdate;
                DOGFIGHTA_LDATA->draw = ChrisDogFightADraw;
            }
            level = Level_FindByName("Factory_B", NULL);
            FACTORYB_LDATA = level;
            if (level != NULL) {
                FACTORYB_LDATA->init = FactoryB_Init;
                FACTORYB_LDATA->reset = FactoryB_Reset;
                FACTORYB_LDATA->update = FactoryB_Update;
                FACTORYB_LDATA->draw = FactoryB_Draw;
            }
            level = Level_FindByName("Factory_D", NULL);
            FACTORYD_LDATA = level;
            level = Level_FindByName("Factory_F", NULL);
            FACTORYF_LDATA = level;
            level = Level_FindByName("Factory_G", NULL);
            FACTORYG_LDATA = level;
            if (level != NULL) {
                FACTORYG_LDATA->init = FactoryG_Init;
                FACTORYG_LDATA->update = FactoryG_Update;
            }
            level = Level_FindByName("Dooku_C", NULL);
            DOOKUC_LDATA = level;
            if (level != NULL) {
                DOOKUC_LDATA->reset = DookuC_Reset;
                DOOKUC_LDATA->update = DookuC_Update;
                DOOKUC_LDATA->draw_panel = DookuC_DrawPanel;
            }
            level = Level_FindByName("Dooku_Outro", NULL);
            dat_0087b140 = level;
            level = Level_FindByName("Kamino_A", NULL);
            dat_0087b12c = level;
            if (level != NULL) {
                dat_0087b12c->always_update = KaminoA_AlwaysUpdate;
            }
            level = Level_FindByName("Kamino_C", NULL);
            KAMINOC_LDATA = level;
            if (level != NULL) {
                KAMINOC_LDATA->reset = KaminoC_Reset;
                KAMINOC_LDATA->init = KaminoC_Init;
                KAMINOC_LDATA->update = KaminoC_Update;
            }
            level = Level_FindByName("Kamino_Outro1", NULL);
            dat_0087b138 = level;
            if (level != NULL) {
                dat_0087b138->init = KaminoOutro_Init;
            }
            level = Level_FindByName("Kamino_A", NULL);
            dat_0087b12c = level;
            level = Level_FindByName("Kamino_C", NULL);
            KAMINOC_LDATA = level;
            level = Level_FindByName("Kamino_E", NULL);
            KAMINOE_LDATA = level;
            if (level != NULL) {
                KAMINOE_LDATA->reset = KaminoE_Reset;
                KAMINOE_LDATA->init = KaminoE_Init;
                KAMINOE_LDATA->always_update = KaminoE_AlwaysUpdate;
                KAMINOE_LDATA->update = KaminoE_Update;
                KAMINOE_LDATA->draw = KaminoE_Draw;
            }
            level = Level_FindByName("Dogfight_A", NULL);
            DOGFIGHTA_LDATA = level;
            level = Level_FindByName("Cruiser_A", NULL);
            dat_0087b164 = level;
            if (level != NULL) {
                dat_0087b164->init = CruiserAInit;
                dat_0087b164->update = CruiserAUpdate;
            }
            level = Level_FindByName("Cruiser_C", NULL);
            CRUISERC_LDATA = level;
            if (level != NULL) {
                CRUISERC_LDATA->reset = CruiserCReset;
                CRUISERC_LDATA->update = CruiserCUpdate;
                CRUISERC_LDATA->draw_panel = CruiserCPanel;
            }
            level = Level_FindByName("Cruiser_D", NULL);
            CRUISERD_LDATA = level;
            if (level != NULL) {
                CRUISERD_LDATA->init = CruiserDInit;
                CRUISERD_LDATA->reset = CruiserDReset;
                CRUISERD_LDATA->update = CruiserDUpdate;
            }
            level = Level_FindByName("Cruiser_E", NULL);
            dat_0087b170 = level;
            level = Level_FindByName("cruiser_g", NULL);
            CRUISERG_LDATA = level;
            level = Level_FindByName("Grievous_A", NULL);
            GRIEVOUSA_LDATA = level;
            if (level != NULL) {
                GRIEVOUSA_LDATA->init = GrievousA_Init;
                GRIEVOUSA_LDATA->reset = GrievousA_Reset;
                GRIEVOUSA_LDATA->update = GrievousA_Update;
            }
            level = Level_FindByName("temple_b", NULL);
            dat_0087b148 = level;
            level = Level_FindByName("temple_c", NULL);
            TEMPLEC_LDATA = level;
            if (level != NULL) {
                TEMPLEC_LDATA->always_update = TempleC_AlwaysUpdate;
            }
            level = Level_FindByName("temple_status", NULL);
            dat_0087b150 = level;
            level = Level_FindByName("Kashyyyk_A", NULL);
            dat_0087b154 = level;
            if (level != NULL) {
                dat_0087b154->init = KashyyykA_Init;
                dat_0087b154->reset = KashyyykA_Reset;
                dat_0087b154->update = KashyyykA_Update;
                dat_0087b154->draw_panel = KashyyykA_Panel;
            }
            level = Level_FindByName("Kashyyyk_B", NULL);
            KASHYYYKB_LDATA = level;
            if (level != NULL) {
                KASHYYYKB_LDATA->init = KashyyykB_Init;
                KASHYYYKB_LDATA->reset = KashyyykB_Reset;
                KASHYYYKB_LDATA->update = KashyyykB_Update;
            }
            level = Level_FindByName("Kashyyyk_C", NULL);
            KASHYYYKC_LDATA = level;
            if (level != NULL) {
                KASHYYYKC_LDATA->init = KashyyykC_Init;
                KASHYYYKC_LDATA->update = KashyyykC_Update;
            }
            level = Level_FindByName("Kashyyyk_D", NULL);
            KASHYYYKD_LDATA = level;
            if (level != NULL) {
                KASHYYYKD_LDATA->init = KashyyykD_Init;
                KASHYYYKD_LDATA->reset = KashyyykD_Reset;
                KASHYYYKD_LDATA->update = KashyyykD_Update;
            }
            level = Level_FindByName("vader_a", NULL);
            VADERA_LDATA = level;
            if (level != NULL) {
                VADERA_LDATA->init = VaderA_Init;
                VADERA_LDATA->reset = VaderA_Reset;
                VADERA_LDATA->update = VaderA_Update;
                VADERA_LDATA->draw_panel = VaderA_DrawPanel;
            }
            level = Level_FindByName("vader_b", NULL);
            dat_0087b17c = level;
            if (level != NULL) {
                dat_0087b17c->init = VaderB_Init;
                dat_0087b17c->reset = VaderB_Reset;
                dat_0087b17c->update = VaderB_Update;
                dat_0087b17c->draw_panel = VaderB_DrawPanel;
            }
            level = Level_FindByName("vader_c", NULL);
            VADERC_LDATA = level;
            if (level != NULL) {
                VADERC_LDATA->init = VaderC_Init;
                VADERC_LDATA->reset = VaderC_Reset;
                VADERC_LDATA->update = VaderC_Update;
                VADERC_LDATA->draw_panel = VaderC_DrawPanel;
            }
            level = Level_FindByName("BlockadeRunner_B", NULL);
            dat_0087b194 = level;
            if (level != NULL) {
                dat_0087b194->init = BlockadeRunnerB_Init;
                dat_0087b194->update = BlockadeRunnerB_Update;
            }
            level = Level_FindByName("BlockadeRunner_C", NULL);
            ObstacleReturnLevel = level;
            if (level != NULL) {
                ObstacleReturnLevel->init = BlockadeRunnerC_Init;
            }
            level = Level_FindByName("BlockadeRunner_D", NULL);
            BLOCKADERUNNERD_LDATA = level;
            if (level != NULL) {
                BLOCKADERUNNERD_LDATA->reset = BlockadeRunnerD_Reset;
                BLOCKADERUNNERD_LDATA->update = BlockadeRunnerD_Update;
            }
            level = Level_FindByName("moseisley_a", NULL);
            MOSEISLEYA_LDATA = level;
            level = Level_FindByName("moseisley_b", NULL);
            MOSEISLEYB_LDATA = level;
            if (level != NULL) {
                MOSEISLEYB_LDATA->init = MosEisleyB_Init;
            }
            level = Level_FindByName("moseisley_c", NULL);
            MOSEISLEYC_LDATA = level;
            level = Level_FindByName("moseisley_d", NULL);
            dat_0087b1bc = level;
            if (level != NULL) {
                dat_0087b1bc->always_update = MosEisleyD_AlwaysUpdate;
            }
            level = Level_FindByName("moseisley_e", NULL);
            dat_0087b1c0 = level;
            if (level != NULL) {
                dat_0087b1c0->init = MosEisleyE_Init;
                dat_0087b1c0->reset = MosEisleyE_Reset;
                dat_0087b1c0->update = MosEisleyE_Update;
            }
            level = Level_FindByName("tatooine_a", NULL);
            TATOOINEA_LDATA = level;
            level = Level_FindByName("tatooine_b", NULL);
            TATOOINEB_LDATA = level;
            level = Level_FindByName("tatooine_d", NULL);
            dat_0087b1a8 = level;
            level = Level_FindByName("tatooine_e", NULL);
            TATOOINEE_LDATA = level;
            level = Level_FindByName("deathstarrescue_a", NULL);
            DEATHSTARRESCUEA_LDATA = level;
            level = Level_FindByName("deathstarrescue_b", NULL);
            DEATHSTARRESCUEB_LDATA = level;
            if (level != NULL) {
                DEATHSTARRESCUEB_LDATA->init = DeathStarRescueB_Init;
                DEATHSTARRESCUEB_LDATA->update = DeathStarRescueB_Update;
                DEATHSTARRESCUEB_LDATA->always_update = DeathStarRescueB_AlwaysUpdate;
            }
            level = Level_FindByName("deathstarrescue_c", NULL);
            DEATHSTARRESCUEC_LDATA = level;
            if (level != NULL) {
                DEATHSTARRESCUEC_LDATA->always_update = DeathStarRescueC_AlwaysUpdate;
            }
            level = Level_FindByName("deathstarrescue_d", NULL);
            dat_0087b1d0 = level;
            level = Level_FindByName("deathstarrescue_e", NULL);
            DEATHSTARRESCUEE_LDATA = level;
            level = Level_FindByName("deathstarescape_a", NULL);
            DEATHSTARESCAPEA_LDATA = level;
            if (level != NULL) {
                DEATHSTARESCAPEA_LDATA->update = DeathStarEscapeA_Update;
            }
            level = Level_FindByName("deathstarescape_b", NULL);
            DEATHSTARESCAPEB_LDATA = level;
            if (level != NULL) {
                DEATHSTARESCAPEB_LDATA->init = DeathStarEscapeB_Init;
                DEATHSTARESCAPEB_LDATA->update = DeathStarEscapeB_Update;
                DEATHSTARESCAPEB_LDATA->always_update = DeathStarEscapeB_AlwaysUpdate;
                DEATHSTARESCAPEB_LDATA->draw = DeathStarEscapeB_Draw;
            }
            level = Level_FindByName("deathstarescape_c", NULL);
            DEATHSTARESCAPEC_LDATA = level;
            if (level != NULL) {
                DEATHSTARESCAPEC_LDATA->init = DeathStarEscapeC_Init;
                DEATHSTARESCAPEC_LDATA->update = DeathStarEscapeC_Update;
                DEATHSTARESCAPEC_LDATA->reset = DeathStarEscapeC_Reset;
            }
            level = Level_FindByName("deathstarescape_d", NULL);
            DEATHSTARESCAPED_LDATA = level;
            if (level != NULL) {
                DEATHSTARESCAPED_LDATA->update = DeathStarEscapeD_Update;
            }
            level = Level_FindByName("deathstarbattle_a", NULL);
            DEATHSTARBATTLEA_LDATA = level;
            level = Level_FindByName("deathstarbattle_b", NULL);
            DEATHSTARBATTLEB_LDATA = level;
            level = Level_FindByName("deathstarbattle_c", NULL);
            DEATHSTARBATTLEC_LDATA = level;
            if (level != NULL) {
                DEATHSTARBATTLEC_LDATA->always_update = DeathStarBattleC_AlwaysUpdate;
            }
            level = Level_FindByName("deathstarbattle_d", NULL);
            DEATHSTARBATTLED_LDATA = level;
            if (level != NULL) {
                DEATHSTARBATTLED_LDATA->init = DeathStarBattleDInit;
                DEATHSTARBATTLED_LDATA->update = DeathStarBattleDUpdate;
                DEATHSTARBATTLED_LDATA->draw = DeathStarBattleDDraw;
                DEATHSTARBATTLED_LDATA->reset = DeathStarBattleDReset;
            }
            level = Level_FindByName("hothbattle_a", NULL);
            HOTHBATTLEA_LDATA = level;
            if (level != NULL) {
                HOTHBATTLEA_LDATA->init = HothBattleA_Init;
                HOTHBATTLEA_LDATA->reset = HothBattleA_Reset;
                HOTHBATTLEA_LDATA->update = HothBattleA_Update;
                HOTHBATTLEA_LDATA->draw = HothBattleA_Draw;
            }
            level = Level_FindByName("hothbattle_b", NULL);
            dat_0087b200 = level;
            level = Level_FindByName("hothbattle_c", NULL);
            dat_0087b204 = level;
            if (level != NULL) {
                dat_0087b204->init = HothBattleC_Init;
                dat_0087b204->reset = HothBattleC_Reset;
                dat_0087b204->update = HothBattleC_Update;
                dat_0087b204->draw = HothBattleC_Draw;
            }
            level = Level_FindByName("hothbattle_d", NULL);
            dat_0087b208 = level;
            level = Level_FindByName("hothbattle_e", NULL);
            HOTHBATTLEE_LDATA = level;
            if (level != NULL) {
                HOTHBATTLEE_LDATA->init = HothBattleE_Init;
                HOTHBATTLEE_LDATA->update = HothBattleE_Update;
                HOTHBATTLEE_LDATA->draw = HothBattleE_Draw;
                HOTHBATTLEE_LDATA->draw_panel = HothBattleE_Panel;
            }
            level = Level_FindByName("HothBattle_Outro", NULL);
            dat_0087b210 = level;
            level = Level_FindByName("hothescape_a", NULL);
            HOTHESCAPEA_LDATA = level;
            if (level != NULL) {
                HOTHESCAPEA_LDATA->init = HothEscapeA_Init;
                HOTHESCAPEA_LDATA->update = HothEscapeA_Update;
                HOTHESCAPEA_LDATA->reset = HothEscapeA_Reset;
            }
            level = Level_FindByName("hothescape_b", NULL);
            dat_0087b218 = level;
            if (level != NULL) {
                dat_0087b218->init = HothEscapeB_Init;
                dat_0087b218->update = HothEscapeB_Update;
                dat_0087b218->reset = HothEscapeB_Reset;
            }
            level = Level_FindByName("hothescape_c", NULL);
            HOTHESCAPEC_LDATA = level;
            if (level != NULL) {
                HOTHESCAPEC_LDATA->init = HothEscapeC_Init;
                HOTHESCAPEC_LDATA->update = HothEscapeC_Update;
                HOTHESCAPEC_LDATA->always_update = HothEscapeC_AlwaysUpdate;
                HOTHESCAPEC_LDATA->reset = HothEscapeC_Reset;
            }
            level = Level_FindByName("hothescape_d", NULL);
            dat_0087b220 = level;
            if (level != NULL) {
                dat_0087b220->init = HothEscapeD_Init;
                dat_0087b220->update = HothEscapeD_Update;
                dat_0087b220->reset = HothEscapeD_Reset;
            }
            level = Level_FindByName("AsteroidChase_A", NULL);
            ASTEROIDCHASEA_LDATA = level;
            if (level != NULL) {
                ASTEROIDCHASEA_LDATA->init = AsteroidChaseA_Init;
                ASTEROIDCHASEA_LDATA->reset = AsteroidChaseA_Reset;
                ASTEROIDCHASEA_LDATA->update = AsteroidChaseA_Update;
            }
            level = Level_FindByName("AsteroidChase_B", NULL);
            dat_0087b228 = level;
            if (level != NULL) {
                dat_0087b228->init = AsteroidChaseB_Init;
                dat_0087b228->reset = AsteroidChaseB_Reset;
                dat_0087b228->update = AsteroidChaseB_Update;
            }
            level = Level_FindByName("AsteroidChase_C", NULL);
            ASTEROIDCHASEC_LDATA = level;
            if (level != NULL) {
                ASTEROIDCHASEC_LDATA->init = AsteroidChaseC_Init;
                ASTEROIDCHASEC_LDATA->reset = AsteroidChaseC_Reset;
                ASTEROIDCHASEC_LDATA->update = AsteroidChaseC_Update;
            }
            level = Level_FindByName("AsteroidChase_D", NULL);
            ASTEROIDCHASED_LDATA = level;
            if (level != NULL) {
                ASTEROIDCHASED_LDATA->init = AsteroidChaseD_Init;
                ASTEROIDCHASED_LDATA->update = AsteroidChaseD_Update;
                ASTEROIDCHASED_LDATA->draw = AsteroidChaseD_Panel;
            }
            level = Level_FindByName("AsteroidChase_Midtro", NULL);
            ASTEROIDCHASEMITRO_LDATA = level;
            level = Level_FindByName("dagobah_a", NULL);
            dat_0087b258 = level;
            level = Level_FindByName("dagobah_d", NULL);
            dat_0087b264 = level;
            level = Level_FindByName("dagobah_e", NULL);
            dat_0087b268 = level;
            level = Level_FindByName("dagobah_e", NULL);
            dat_0087b268 = level;
            if (level != NULL) {
                dat_0087b268->init = DagobahE_Init;
            }
            level = Level_FindByName("dagobah_b", NULL);
            DAGOBAHB_LDATA = level;
            if (level != NULL) {
                DAGOBAHB_LDATA->init = DagobahB_Init;
                DAGOBAHB_LDATA->reset = DagobahB_Reset;
            }
            level = Level_FindByName("dagobah_c", NULL);
            DAGOBAHC_LDATA = level;
            if (level != NULL) {
                DAGOBAHC_LDATA->init = DagobahC_Init;
                DAGOBAHC_LDATA->draw_panel = DagobahC_Panel;
            }
            level = Level_FindByName("CloudCityTrap_A", NULL);
            CLOUDCITYTRAPA_LDATA = level;
            if (level != NULL) {
                CLOUDCITYTRAPA_LDATA->init = CloudCityTrapA_Init;
                CLOUDCITYTRAPA_LDATA->update = CloudCityTrapA_Update;
                CLOUDCITYTRAPA_LDATA->reset = CloudCityTrapA_Reset;
            }
            level = Level_FindByName("CloudCityTrap_B", NULL);
            CLOUDCITYTRAPB_LDATA = level;
            if (level != NULL) {
                CLOUDCITYTRAPB_LDATA->init = CloudCityTrapB_Init;
                CLOUDCITYTRAPB_LDATA->update = CloudCityTrapB_Update;
            }
            level = Level_FindByName("CloudCityTrap_C", NULL);
            CLOUDCITYTRAPC_LDATA = level;
            if (level != NULL) {
                CLOUDCITYTRAPC_LDATA->reset = CloudCityTrapC_Reset;
                CLOUDCITYTRAPC_LDATA->update = CloudCityTrapC_Update;
                CLOUDCITYTRAPC_LDATA->draw_panel = CloudCityTrapC_Panel;
            }
            level = Level_FindByName("CloudCityTrap_Outro", NULL);
            dat_0087b250 = level;
            level = Level_FindByName("cloudcityescape_a", NULL);
            CLOUDCITYESCAPEA_LDATA = level;
            if (level != NULL) {
                CLOUDCITYESCAPEA_LDATA->init = CloudCityEscapeA_Init;
                CLOUDCITYESCAPEA_LDATA->reset = CloudCityEscapeA_Reset;
                CLOUDCITYESCAPEA_LDATA->update = CloudCityEscapeA_Update;
                CLOUDCITYESCAPEA_LDATA->draw_panel = CloudCityEscapeA_Panel;
            }
            level = Level_FindByName("cloudcityescape_b", NULL);
            dat_0087b23c = level;
            level = Level_FindByName("cloudcityescape_c", NULL);
            CLOUDCITYESCAPEC_LDATA = level;
            if (level != NULL) {
                CLOUDCITYESCAPEC_LDATA->init = CloudCityEscapeC_Init;
                CLOUDCITYESCAPEC_LDATA->update = CloudCityEscapeC_Update;
            }
            level = Level_FindByName("jabbaspalace_a", NULL);
            JABBASPALACEA_LDATA = level;
            if (level != NULL) {
                JABBASPALACEA_LDATA->init = JabbasPalaceA_Init;
                JABBASPALACEA_LDATA->reset = JabbasPalaceA_Reset;
                JABBASPALACEA_LDATA->update = JabbasPalaceA_Update;
            }
            level = Level_FindByName("jabbaspalace_b", NULL);
            JABBASPALACEB_LDATA = level;
            if (level != NULL) {
                JABBASPALACEB_LDATA->init = JabbasPalaceB_Init;
                JABBASPALACEB_LDATA->reset = JabbasPalaceB_Reset;
            }
            level = Level_FindByName("jabbaspalace_d", NULL);
            JABBASPALACED_LDATA = level;
            if (level != NULL) {
                JABBASPALACED_LDATA->reset = JabbasPalaceD_Reset;
            }
            level = Level_FindByName("jabbaspalace_e", NULL);
            JABBASPALACEE_LDATA = level;
            if (level != NULL) {
                JABBASPALACEE_LDATA->init = JabbasPalaceE_Init;
                JABBASPALACEE_LDATA->reset = JabbasPalaceE_Reset;
                JABBASPALACEE_LDATA->update = JabbasPalaceE_Update;
                JABBASPALACEE_LDATA->draw_panel = JabbasPalaceE_Panel;
            }
            level = Level_FindByName("jabbaspalace_Outro", NULL);
            dat_0087b2b0 = level;
            level = Level_FindByName("endorbattle_a", NULL);
            ENDORBATTLEA_LDATA = level;
            if (level != NULL) {
                ENDORBATTLEA_LDATA->init = EndorBattleA_Init;
                ENDORBATTLEA_LDATA->update = EndorBattleA_Update;
            }
            level = Level_FindByName("endorbattle_b", NULL);
            ENDORBATTLEB_LDATA = level;
            level = Level_FindByName("endorbattle_c", NULL);
            ENDORBATTLEC_LDATA = level;
            level = Level_FindByName("endorbattle_d", NULL);
            ENDORBATTLED_LDATA = level;
            level = Level_FindByName("DeathStar2Battle_A", NULL);
            DEATHSTAR2BATTLEA_LDATA = level;
            if (level != NULL) {
                DEATHSTAR2BATTLEA_LDATA->always_update = DeathStar2BattleA_AlwaysUpdate;
            }
            level = Level_FindByName("DeathStar2Battle_B", NULL);
            DEATHSTAR2BATTLEB_LDATA = level;
            level = Level_FindByName("DeathStar2Battle_D", NULL);
            DEATHSTAR2BATTLED_LDATA = level;
            if (level != NULL) {
                DEATHSTAR2BATTLED_LDATA->init = DeathStar2BattleD_Init;
                DEATHSTAR2BATTLED_LDATA->update = DeathStar2BattleD_Update;
            }
            level = Level_FindByName("DeathStar2Battle_E", NULL);
            DEATHSTAR2BATTLEE_LDATA = level;
            if (level != NULL) {
                DEATHSTAR2BATTLEE_LDATA->init = DeathStar2BattleFire_Init;
                DEATHSTAR2BATTLEE_LDATA->update = DeathStar2BattleFire_Update;
                DEATHSTAR2BATTLEE_LDATA->draw = DeathStar2BattleFire_Draw;
            }
            level = Level_FindByName("DeathStar2Battle_F", NULL);
            DEATHSTAR2BATTLEF_LDATA = level;
            if (level != NULL) {
                DEATHSTAR2BATTLEF_LDATA->init = DeathStar2BattleFire_Init;
                DEATHSTAR2BATTLEF_LDATA->update = DeathStar2BattleFire_Update;
                DEATHSTAR2BATTLEF_LDATA->draw = DeathStar2BattleFire_Draw;
            }
            level = Level_FindByName("DeathStar2Battle_G", NULL);
            DEATHSTAR2BATTLEG_LDATA = level;
            if (level != NULL) {
                DEATHSTAR2BATTLEG_LDATA->init = DeathStar2BattleFire_Init;
                DEATHSTAR2BATTLEG_LDATA->update = DeathStar2BattleFire_Update;
                DEATHSTAR2BATTLEG_LDATA->draw = DeathStar2BattleFire_Draw;
            }
            level = Level_FindByName("DeathStar2Battle_Midtro", NULL);
            dat_0087b284 = level;
            level = Level_FindByName("EmperorFight_A", NULL);
            EMPERORFIGHTA_LDATA = level;
            if (level != NULL) {
                EMPERORFIGHTA_LDATA->init = EmperorFightA_Init;
                EMPERORFIGHTA_LDATA->reset = EmperorFightA_Reset;
                EMPERORFIGHTA_LDATA->update = EmperorFightA_Update;
                EMPERORFIGHTA_LDATA->draw_panel = EmperorFightA_Panel;
            }
            level = Level_FindByName("SarlaccPit_A", NULL);
            SARLACCPITA_LDATA = level;
            if (level != NULL) {
                SARLACCPITA_LDATA->reset = SarlaccPitA_Reset;
                SARLACCPITA_LDATA->draw = SarlaccPitA_Draw;
            }
            level = Level_FindByName("SarlaccPit_B", NULL);
            SARLACCPITB_LDATA = level;
            if (level != NULL) {
                SARLACCPITB_LDATA->init = SarlaccPitB_Init;
                SARLACCPITB_LDATA->reset = SarlaccPitB_Reset;
                SARLACCPITB_LDATA->update = SarlaccPitB_Update;
            }
            level = Level_FindByName("SarlaccPit_C", NULL);
            SARLACCPITC_LDATA = level;
            if (level != NULL) {
                SARLACCPITC_LDATA->init = SarlaccPitC_Init;
                SARLACCPITC_LDATA->reset = SarlaccPitC_Reset;
                SARLACCPITC_LDATA->update = SarlaccPitC_Update;
            }
            level = Level_FindByName("lego_city", NULL);
            LEGOCITY_LDATA = level;
            if (level != NULL) {
                LEGOCITY_LDATA->reset = LegoCity_Reset;
                LEGOCITY_LDATA->update = LegoCity_Update;
            }
            level = Level_FindByName("new_town", NULL);
            NEWTOWN_LDATA = level;
            if (level != NULL) {
                NEWTOWN_LDATA->init = NewTown_Init;
                NEWTOWN_LDATA->reset = NewTown_Reset;
                NEWTOWN_LDATA->update = NewTown_Update;
            }
        } else {
            level = Level_FindByName("batcave_a", NULL);
            dat_0087af58 = level;
            HUB_LDATA = level;
            level = Level_FindByName("rooftops_a", NULL);
            dat_0087af5c = level;
            level = Level_FindByName("fairgroundbad_a", NULL);
            FAIRGROUNDBADA_LDATA = level;
            if (level != NULL) {
                FAIRGROUNDBADA_LDATA->init = FairgroundbadA_Init;
                FAIRGROUNDBADA_LDATA->update = FairgroundbadA_Update;
                FAIRGROUNDBADA_LDATA->draw = FairgroundbadA_Draw;
            }
        }
    }
    for (index = 0, level = LDataList; index < LEVELCOUNT; ++index, ++level) {
        if ((level->flags & LEVEL_STATUS) != 0 || level == STATUS_LDATA) {
            level->update = UpdateStatusScreen;
            level->draw_panel = DrawStatusScreen;
        }
    }
}
#endif

// FUNCTION: LEGOBATMAN 0x004ab800
void FUN_004ab800(LEVELDATA_s *level) {
  level->max_gameantinodes = 0x100;
  level->max_gizmoblowups = 0x40;
  level->max_pickups = 0x100;
  level->max_obstacle_objects = 0x80;
  level->max_buildit_objects = 0x80;
  level->maxdig_objects = 0x80;
  level->max_force_objects = 0x80;
  level->max_bombgen_objects = 0x10;

  level->max_tightropes = 10;
  level->max_gizmoblowuptypes = 0x20;
  level->max_timers = 8;
  level->max_signals = 10;
  level->max_levers = 10;
  level->max_technos = 10;
  level->max_zipups = 10;
  level->max_grapples = 10;
  level->max_obstacles = 0x20;
  level->max_buildits = 0x10;
  level->maxdig = 0x10;
  level->max_shards = 0x40;
  level->max_spinners = 4;
  level->max_minicuts = 8;
  level->max_minicutParts = 2;
  level->max_gizspecials = 0x20;
  level->max_attractos = 5;
  level->max_whippers = 0x10;
  level->max_climb_objects = 10;
  level->max_ledges = 0x60;
  level->max_securitydoors = 5;
  level->max_tubes = 5;
  level->max_gizpanels = 8;
  level->max_force = 0x20;
  level->max_pushblocks = 0x10;
  level->max_pushblock_endpos = 8;
  level->max_doors = 0x10;
  level->max_teleports = 4;
  level->max_puzzles = 2;
  level->max_gizrandoms = 8;
  level->max_torpmachines = 2;
  level->max_spinneranim_objs = 0x28;
  level->max_turrets = 0x10;
  level->max_bombgens = 8;
  level->max_plugs = 10;
  level->max_railcreatures = 0;

  level->wind_size = 512.0f;
  level->wind_speed = 3.0f;
  level->slide_speed = 1.2f;
  level->lateral_slide_speed = 1.0f;
}

struct AREAFIXUP;
void Areas_FixUp(AREAFIXUP *fixup);
extern AREAFIXUP g_unk00940990;
// FUNCTION: LEGOBATMAN 0x004ab9d0
void FUN_004ab9d0() { Areas_FixUp(&g_unk00940990); }

extern void *g_unk00aca8a8;
extern void *g_unk00aca8c0;

// FUNCTION: LEGOBATMAN 0x004ab9e0
void CreditsGetUnk004ab9e0(char *obj, i32 *out) {
  void *v = *(void **)(obj + 0x12c);
  if (v == g_unk00aca8a8) {
    *out = 0;
    return;
  }
  if (v == g_unk00aca8c0) {
    *out = 0x14;
  }
}

void GizSpinners_InitTerrain(WORLDINFO_s *world);
void Signals_InitTerrain(struct PickupHolder_s *w);
void Attractos_InitTerrain(WORLDINFO_s *world);
void Unk_00629eb0(struct Unk629eb0Obj *obj);
void Levers_InitTerrain(WORLDINFO_s *world);
void FUN_0048f030(struct Unk0048f030World *w);
void ZipUps_InitTerrain(WORLDINFO_s *world);
void Whippers_RestartSfxUnk006058c0(WORLDINFO_s *world);
void Techno_InitPickups(struct PickupWorld *world);
void FUN_005dcfe0(WORLDINFO_s *world);
void FUN_005e4b30(struct Unk5e4b30World *w);
void FUN_0060c770(struct Unk60c770World *opaque, void *progress);

// FUNCTION: LEGOBATMAN 0x004aba20
void FUN_004aba20(WORLDINFO_s *world) {
  GizSpinners_InitTerrain(world);
  Signals_InitTerrain((struct PickupHolder_s *)world);
  Attractos_InitTerrain(world);
  Unk_00629eb0((struct Unk629eb0Obj *)world);
  Levers_InitTerrain(world);
  FUN_0048f030((struct Unk0048f030World *)world);
  ZipUps_InitTerrain(world);
  Whippers_RestartSfxUnk006058c0(world);
  Techno_InitPickups((struct PickupWorld *)world);
  FUN_005dcfe0(world);
  FUN_005e4b30((struct Unk5e4b30World *)world);
  FUN_0060c770((struct Unk60c770World *)world, 0);
}

// FUNCTION: LEGOBATMAN 0x004aba90
i32 Credits_GetUnk00aca694(void) { return g_unk_00aca694; }

class InteractiveDisplayManager {
public:
  static void InitializeLevel(WORLDINFO_s *world);
  void UpdateInternal(f32 dt);
  static void Render(i32 scene);
  static InteractiveDisplayManager m_oSingleton;
};

// FUNCTION: LEGOBATMAN 0x004abaa0
void FUN_004abaa0(f32 dt) {
  InteractiveDisplayManager::m_oSingleton.UpdateInternal(dt);
}

struct CreditsObj_s {
  char pad0[0x134];
  void *p134;
};
void FUN_00644650(CreditsObj_s *obj);
void Unk00401c35(CreditsObj_s *obj, void *p, i32 a);
void FUN_005edce0(CreditsObj_s *obj);

void FUN_0041e450(char *out);
void Unk00601f70(char *a, char *b);
void GizmoSysStoreProgress(GIZMOSYS_s *gizmo_sys, void *world,
                           i32 progress_index);
void GameAnimSys_StoreProgress(GAMEANIMSYS_s *system, i32 index);
void FUN_00655110(char *src, unsigned int *dst);

struct LP2e90 {
  char pad[0x2814];
  f32 f2814;
  char pad2[0xc];
  i32 f2824;
  char pad3[0x2e90 - 0x2828];
};
extern LP2e90 *g_lp;
extern char *g_unk009c59e0;
extern i32 g_unk009ca294;
extern char *g_unk00aca554;
void FUN_005edc80(void);
struct Unk12 {
  i32 a, b, c;
};

// FUNCTION: LEGOBATMAN 0x004abac0
void FUN_004abac0(i32 area, i32 flag) {
  FUN_005edc80();
  i32 i;
  for (i = 0; i < 12; i++) {
    FUN_004a77e0(i, 0);
  }
  g_unk009ca294 = *(i32 *)(g_unk009c59cc + 0x7bb4);
  if (flag != 0 && area != -1) {
    i32 j;
    g_unk00aca42c = 0;
    *(Unk12 *)(g_unk009c59cc + area * 12 + 0x77d8) =
        *(Unk12 *)(g_unk009c59e0 + area * 12 + 0x77d8);
    for (j = 0; j < *(u8 *)(g_unk00aca554 + area * 0xbc + 0x85); j++) {
      i32 k = *(i16 *)(g_unk00aca554 + area * 0xbc + 0x60 + j * 2);
      memcpy(g_unk009c59cc + k * 0x54 + 0x14, g_unk009c59e0 + k * 0x54 + 0x14,
             0x54);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004abc30
void FUN_004abc30(char *edi, char *esi, i32 flag) {
  i32 idx;
  if (edi == 0)
    return;
  if (flag) {
    char *w = *(char **)(edi + 0x130);
    if (w == 0)
      return;
    idx = *(u8 *)(w + 0x85);
  } else {
    idx = *(signed char *)(*(char **)(edi + 0x12c) + 0xd8);
  }
  FUN_0041e450(esi);
  Unk00601f70(edi, esi);
  GizmoSysStoreProgress(*(GIZMOSYS_s **)(edi + 0x2b0c), edi, idx);
  if (esi) {
    FUN_00655110(*(char **)(edi + 0x2b10), (unsigned int *)(esi + 0x2c28));
    StoreSceneProgress(*(SPROG_SCN **)(edi + 0x140), (SPROG *)esi, 0);
  }
  GameAnimSys_StoreProgress(*(GAMEANIMSYS_s **)(edi + 0x2968), idx);
  FUN_004a7a80((WORLDINFO_s *)edi, (LEVEL_PROGRESS *)esi);
  if (esi) {
    char *p = *(char **)(edi + 0x134);
    if (esi != p) {
      NuMemCpy(esi + 0x2dbc, p + 0x2dbc, 0xc0);
    }
    struct F4abc30 {
      u32 b0 : 1;
      u32 b1 : 1;
      u32 b2 : 1;
    };
    F4abc30 *fl = (F4abc30 *)(esi + 0x2800);
    fl->b2 = *(u32 *)(edi + 0x5304);
    fl->b1 = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x004abd60
void CreditsObjRelease(CreditsObj_s *obj) {
  FUN_00644650(obj);
  if (obj != 0) {
    Unk00401c35(obj, obj->p134, 0);
  }
  FUN_005edce0(obj);
}

struct TIMER;
extern i32 g_unk009c5a08;
extern i32 g_unk009c5a0c;
extern f32 g_unk00960bc4;
extern i32 g_unk00ad1178;
#define WRLD ((char *)g_unk00960894)
extern CHEAT_s g_unk00937240;
extern i32 g_unk00960674;
extern i32 g_unk00960678;
struct Unk14 {
  u8 b;
  u8 p1;
  u16 p2;
  u32 p4, p8, pc, p10;
};
extern Unk14 g_unk00ab3660[8];
extern char *g_unk00ab3960[8];
extern TIMER g_unk00a96040;
extern TIMER g_unk00a95fd0;
extern f32 g_unk009cb090;
extern i32 g_unk00ab0840, g_unk00ab0844, g_unk00ab0878, g_unk00ab087c,
    g_unk00ab0870;
extern i32 g_unk00acaff8;
extern f32 g_unk00ac9fe8;
extern i32 g_unk00ac9fec, g_unk009c6234, g_unk009c6238, g_unk00aca8c8;
i32 Cheat_IsOn(CHEAT_s *cheat);
void SuperCounters_Reset(i32 area);
void ResetTimer(TIMER *timer, f32 reset_time);
void NewAreaMusicChanges(void);
void ClearTakeOverObjectSys(void);
void Door_Reset(void);

// FUNCTION: LEGOBATMAN 0x004abda0
void FUN_004abda0(void) {
  g_unk009c5a08 = 0;
  g_unk009c5a0c = 0;
  if (g_unk009c5a04 != 0 && WRLD != 0 && *(char **)(WRLD + 0x130) != 0 &&
      *(char *)(*(char **)(WRLD + 0x130) + 0x8e) >= 0) {
    if (*(char *)(*(char **)(WRLD + 0x130) + 0x8e) < 3) {
      g_unk009c5a08 = 1;
    } else {
      g_unk009c5a0c = 1;
    }
  }
  g_unk00960bc4 = g_unk009c5a08 != 0 || g_unk00ad1178 != 0 ? 1.14f : 0.75f;
  FUN_004abac0(g_unk009629c4, 0);
  if (WRLD != 0 && *(char **)(WRLD + 0x134) != 0 &&
      (*(u8 *)(*(char **)(WRLD + 0x134) + 0x2800) & 1) == 0) {
    memcpy(*(char **)(WRLD + 0x134), WRLD + 0x164, 0x2800);
    *(u32 *)(*(char **)(WRLD + 0x134) + 0x2800) |= 1;
  }
  SuperCounters_Reset(g_unk009629c4);
  FUN_004a7ad0();
  {
    char **q = g_unk00ab3960;
    Unk14 *p = g_unk00ab3660;
    do {
      p->b = Cheat_IsOn(&g_unk00937240) != 0 ? g_unk00960678 : g_unk00960674;
      if (*q != 0)
        (*q)[0x15c7] = (*q)[0x15c6];
      p++;
      q++;
    } while ((i32)p < (i32)&g_unk00ab3660[8]);
  }
  ResetTimer(&g_unk00a96040, 0.0f);
  memcpy(g_unk009c59e0, g_unk009c59cc, 0x7e18);
  NewAreaMusicChanges();
  g_unk009cb090 = 0.0f;
  ClearTakeOverObjectSys();
  g_unk00ab0878 = g_unk00ab0840;
  g_unk00ab087c = g_unk00ab0844;
  g_unk00ab0870 = 0;
  ResetTimer(&g_unk00a95fd0, 0.0f);
  g_unk00acaff8 = 0;
  Door_Reset();
  g_unk00ac9fe8 = 0.0f;
  g_unk00ac9fec = 0;
  g_unk009c6234 = 0;
  g_unk009c6238 = 0;
  g_unk00aca8c8 = 1;
}

struct FadeSystem {
  i32 mask; // 0x00
  f32 fade; // 0x04
  f32 rate; // 0x08
  u8 pad0c[0x30 - 0x0c];
  i32 current; // 0x30
  i32 i34;     // 0x34

  void Update();
  void Draw();
  void SetStage(char stage);
  i32 SetFade(FADETYPE const &type, u32 frames);
};
struct PC_DEVICE_BACKEND {
  f32 GetActiveAspect();
};
class InteractiveDisplay {
public:
  // GLOBAL: LEGOBATMAN 0x009cf56c
  static i32 m_bForceAllVisible;
};
struct Unk00ad2a50 {
  virtual void v00();
  virtual void v04();
  virtual void v08();
  virtual void v0c();
  virtual void v10();
  virtual void v14();
  virtual void v18();
  virtual void v1c();
  virtual void v20();
  virtual void v24();
  virtual void v28(i32 a);
};
struct Unk5a08a0Obj;
struct Unk5a0960Flag;
struct OPTIONSSAVE_s;
struct AreaExtraModel;
struct IconDrawName;
struct BGPROCREQ;

// GLOBAL: LEGOBATMAN 0x009ca98c
extern f32 g_unk009ca98c;
// GLOBAL: LEGOBATMAN 0x00aca580
extern i32 g_unk00aca580;
// GLOBAL: LEGOBATMAN 0x00aca584
extern i32 g_unk00aca584;
// GLOBAL: LEGOBATMAN 0x00aca588
extern i32 g_unk00aca588;
// GLOBAL: LEGOBATMAN 0x00aca58c
extern i32 g_unk00aca58c;
// GLOBAL: LEGOBATMAN 0x00aca590
extern i32 g_unk00aca590;
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;
// GLOBAL: LEGOBATMAN 0x00aca57c
extern i32 g_unk00aca57c;
// GLOBAL: LEGOBATMAN 0x00aca41c
extern i32 g_unk00aca41c;
// GLOBAL: LEGOBATMAN 0x009ca994
extern i32 g_unk009ca994;
// GLOBAL: LEGOBATMAN 0x009cae34
extern i32 g_unk009cae34;
// GLOBAL: LEGOBATMAN 0x009cb34c
extern i32 g_unk009cb34c;
// GLOBAL: LEGOBATMAN 0x00ab0950
extern i32 g_unk00ab0950;
// GLOBAL: LEGOBATMAN 0x00aca8bc
extern Unk4a8340Level *g_unk00aca8bc;
// GLOBAL: LEGOBATMAN 0x00ab0898
extern i32 SuperStory;
// GLOBAL: LEGOBATMAN 0x009608a8
extern volatile i32 g_unk009608a8;
// GLOBAL: LEGOBATMAN 0x009cac38
extern i32 g_unk009cac38;
// GLOBAL: LEGOBATMAN 0x00940f40
extern i32 g_unk00940f40;
// GLOBAL: LEGOBATMAN 0x00a97d6c
extern FadeSystem g_unk00a97d6c;
// GLOBAL: LEGOBATMAN 0x00940ee0
extern f32 g_unk00940ee0;
// GLOBAL: LEGOBATMAN 0x00a95fe4
extern f32 g_unk00a95fe4;
// GLOBAL: LEGOBATMAN 0x00ab39dc
extern volatile i32 g_unk00ab39dc;
// GLOBAL: LEGOBATMAN 0x00a28b4c
extern i32 g_unk00a28b4c;
// GLOBAL: LEGOBATMAN 0x00a28b50
extern i32 g_unk00a28b50;
// GLOBAL: LEGOBATMAN 0x00a95dc0
extern NuMusic music_man;
// GLOBAL: LEGOBATMAN 0x00aca564
extern Unk4a6580Area *g_unk00aca564;
// GLOBAL: LEGOBATMAN 0x009ca7b8
extern Unk4a8340Level *g_unk009ca7b8;
// GLOBAL: LEGOBATMAN 0x009ca7b0
extern Unk4a8340Level *g_unk009ca7b0;
// GLOBAL: LEGOBATMAN 0x009ca7ac
extern Unk4a8340Level *g_unk009ca7ac;
// GLOBAL: LEGOBATMAN 0x009ca7a4
extern Unk4a8340Level *g_unk009ca7a4;
// GLOBAL: LEGOBATMAN 0x00963454
extern f32 g_unk00963454;
// GLOBAL: LEGOBATMAN 0x00963458
extern f32 g_unk00963458;
// GLOBAL: LEGOBATMAN 0x00a97c54
extern f32 MainRenderTime;
// GLOBAL: LEGOBATMAN 0x009ca99c
extern i32 g_unk009ca99c;
// GLOBAL: LEGOBATMAN 0x009ca1b8
extern f32 g_unk009ca1b8; // seconds this loading screen has run
// GLOBAL: LEGOBATMAN 0x009ca150
extern f32 g_unk009ca150; // length of the fade out
// GLOBAL: LEGOBATMAN 0x009ca298
extern f32 g_unk009ca298; // what is left of it
// GLOBAL: LEGOBATMAN 0x00a97d4c
extern f32 g_unk00a97d4c;
// GLOBAL: LEGOBATMAN 0x009ca990
extern i32 g_unk009ca990;
// GLOBAL: LEGOBATMAN 0x009cd0d8
extern f32 g_unk009cd0d8;
// GLOBAL: LEGOBATMAN 0x0093faa0
extern f32 g_unk0093faa0;
// GLOBAL: LEGOBATMAN 0x0093fa54
extern f32 g_unk0093fa54;
// GLOBAL: LEGOBATMAN 0x0093fa9c
extern f32 g_unk0093fa9c;
// GLOBAL: LEGOBATMAN 0x00a95d8c
extern char *(*g_unk00a95d8c)(void);
// GLOBAL: LEGOBATMAN 0x00aca694
extern i32 g_unk00aca694;
// GLOBAL: LEGOBATMAN 0x029f3d20
extern NUCAMERA g_unk029f3d20;
// GLOBAL: LEGOBATMAN 0x00a97ba8
extern i32 g_unk00a97ba8;
// GLOBAL: LEGOBATMAN 0x00944140
extern f32 g_unk00944140;
// GLOBAL: LEGOBATMAN 0x0094413c
extern f32 g_unk0094413c;
// GLOBAL: LEGOBATMAN 0x00a95ff8
extern f32 g_unk00a95ff8;
// GLOBAL: LEGOBATMAN 0x00acb6c0
extern i32 g_unk00acb6c0;
// GLOBAL: LEGOBATMAN 0x00ab0578
extern char *g_unk00ab0578;
// GLOBAL: LEGOBATMAN 0x009d08d0
extern PC_DEVICE_BACKEND g_unk009d08d0;
// GLOBAL: LEGOBATMAN 0x00acb844
extern i32 g_unk00acb844;
// GLOBAL: LEGOBATMAN 0x0096067c
extern i32 PlayerID[2];
// GLOBAL: LEGOBATMAN 0x0099e49c
extern char *g_unk0099e49c;
// GLOBAL: LEGOBATMAN 0x00a97d10
extern f32 g_unk00a97d10;
// GLOBAL: LEGOBATMAN 0x00a97d14
extern f32 g_unk00a97d14;
// GLOBAL: LEGOBATMAN 0x00a97d18
extern f32 g_unk00a97d18;
// GLOBAL: LEGOBATMAN 0x00a97d1c
extern f32 g_unk00a97d1c;
// GLOBAL: LEGOBATMAN 0x00a97d20
extern f32 g_unk00a97d20;
// GLOBAL: LEGOBATMAN 0x0095f83c
extern f32 g_unk0095f83c;
// GLOBAL: LEGOBATMAN 0x00ad2a50
extern Unk00ad2a50 *g_unk00ad2a50;
// GLOBAL: LEGOBATMAN 0x009441a0
extern i32 (*g_unk009441a0)(void);

void Area_Configure(i32 area, i32 param, AreaExtraModel *models, i16 *s);
i32 WorldInfo_OtherLevel(WORLDINFO_s *world);
BGPROCREQ *bgPostRequest(void *fn, void *param, void *data, int size);
struct nulstnode_s *bgGetProcActive(void);
void NuFrameBegin(void);
f32 NuFrameEnd(void);
void NuSound3Update();
void __fastcall NuMusic_Process_005380f0(NuMusic *music, f32 delta);
i32 NuRndrBeginScene(i32 flags);
void NuRndrEndScene(void);
void SetQFont2D();
void LevelStreaming_DrawDebugText(int idx, float time);
f32 SetMusicVolumeFromOptions0059f3c0(OPTIONSSAVE_s *options);
void ClearSpecialSlots(void);
i32 FUN_004f4680(u32 *p, i32 a);
void FindSpecialSlots(void);
void FUN_004f4720(f32 t, f32 p);
void FUN_004f4e40(void);
void Unk_005a0e30(void);
void FUN_005a0960(Unk5a08a0Obj *o, i32 same, Unk5a0960Flag *f, i32 flag);
i32 _NuProcessSystemEvents(void);
extern "C" void NuIsRenderingPossible();
void ReadPads(void);
i32 FUN_00535bf0(void);
i32 Unk_00522300(u32 excluded, u8 kinds, i32 *kind, i32 *value,
                 i32 skip_active);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void UpdateTimer(TIMER *timer);
void legoSetMusicVolume(float v);
void BackDrop_Update(f32 dt);
void BackDrop_UpdateColours(i32 instant);
void loadsaveCallEachFrame(void);
void NuRndrGradClear(i32 clear_flags, i32 top_colour, i32 bottom_colour,
                     f32 alpha);
void ScreenSpecialsDrawJitter(f32 alpha, i32 flag);
void FUN_0061f8f0(i32 id, IconDrawName *name, f32 x, f32 y, f32 z, f32 scale,
                  i32 special_index, f32 alpha_a, f32 alpha_b, i32 draw_icon,
                  NUHSPECIAL *special);
void TextCrawl_Draw(f32 dt, i32 paragraphs, f32 alpha, char *text);
void NeedScreenGrab(i32 needed);
void FUN_005a57d0(void);
void MusicClearAll(void);
void FUN_0055acd0(void);

#define LEV(p) ((Unk4a8340Level *)(p))
#define AREA_HAS(bits)                                                         \
  (g_unk009629c4 != -1 && (g_unk00aca554_ad[g_unk009629c4].flags & (bits)) != 0)

// The loading screen: posts LoadAreaData to the background thread and draws
// until it is done. saga-pc: LoadAreaCharacters (legogame/levels.cpp).
// FUNCTION: LEGOBATMAN 0x004ac000
void FUN_004ac000(void) {
  i32 load_type = 2;
  i32 can_skip = 1;
  i32 reload_same_area = 0;
  i32 has_dialog = 0;
  i32 stream;
  i32 skip;
  i32 icon_stage;
  i32 draw_prompt;
  i32 draw_fade;
  i32 faded_in;
  i32 faded_out;
  f32 icon_time;
  f32 prompt_time;
  f32 music_volume;
  f32 dialog_time;
  f32 alpha;

  if (g_unk009629c4 == -1 || g_unk009629c4 != g_unk00aca34c) {
    Area_Configure(g_unk009629c4, g_unk00aca8c4,
                   (AreaExtraModel *)g_unk009363ac, &g_9363b0);
  }
  if (AREA_HAS(0xc000)) {
    has_dialog = 1;
  }
  g_unk00aca580 = 0;
  g_unk00aca584 = 0;
  g_unk00aca588 = 0;
  g_unk00aca58c = 0;
  g_unk00aca590 = 0;
  g_unk009ca98c = 5.0f;
  VehicleArea = 0;
  if (g_unk009629c4 != -1) {
    if ((g_unk00aca554_ad[g_unk009629c4].flags & 1) != 0) {
      VehicleArea = 1;
      if ((g_unk00aca554_ad[g_unk009629c4].flags & 0x80000) != 0) {
        g_unk00aca584 = 1;
      } else if ((g_unk00aca554_ad[g_unk009629c4].flags & 0x100000) != 0) {
        g_unk00aca588 = 1;
      } else {
        g_unk00aca580 = 1;
      }
      g_unk009ca98c = 50.0f;
    }
    if ((g_unk00aca554_ad[g_unk009629c4].flags & 0x4000) != 0) {
      g_unk00aca58c = 1;
    } else if ((g_unk00aca554_ad[g_unk009629c4].flags & 0x8000) != 0) {
      g_unk00aca590 = 1;
    }
  }
  VehicleArea = AREA_HAS(1);
  g_unk009ca98c = VehicleArea != 0 ? 50.0f : 5.0f;
  BonusArea =
      g_unk009629c4 != -1 && g_unk00aca554_ad[g_unk009629c4].bonus_area != 0;
  g_unk00aca57c = AREA_HAS(0x100);
  g_unk00aca41c = VehicleArea != 0 && BonusArea == 0;
  g_unk0093fa20 = 0;
  g_unk009ca998 = 0;
  g_unk009ca994 = 0;
  g_unk009ca224 = 0;
  ResetTimer((TIMER *)&g_unk00a96020, 0.0f);
  if (!(g_unk009629c4 != -1 && g_unk009629c4 != g_unk00aca34c &&
        (g_unk00aca554_ad[g_unk009629c4].flags & 2) == 0 &&
        g_unk009cae34 == 0 &&
        ((g_unk00aca34c != -1 &&
          (g_unk00aca554_ad[g_unk00aca34c].flags & 0x40) != 0) ||
         g_unk009cb34c != 0 ||
         (g_unk00ab0950 != 0 &&
          (LastLData == g_unk00aca8a8 || LastLData == g_unk00aca8bc))))) {
    if (SuperStory != 0 && (g_unk00aca554_ad[g_unk009629c4].flags & 2) != 0) {
      load_type = 1;
    } else if (g_unk00aca34c != -1 && LastLData != 0 &&
               (LastLData->f64 & 0x400) != 0 &&
               (g_unk009629c4 == -1 ||
                (g_unk00aca554_ad[g_unk009629c4].flags & 0x42) == 0)) {
      load_type = 2;
    } else {
      load_type = 0;
    }
    if (g_unk009629c4 != -1 && g_unk009629c4 == g_unk00aca34c) {
      reload_same_area = 1;
    }
  }
  g_unk009cb34c = 0;
  stream = 0;
  if (FUN_005fa160(g_unk009629c4) == 0) {
    stream = 1;
  } else if (!((g_unk009608a8 != -1 && g_unk009608a8 == g_unk00aca8c4) ||
               (g_unk009629c4 != -1 && g_unk009629c4 == g_unk00aca34c &&
                g_unk00960894 != 0 && g_unk00960894->i114 != 0 &&
                WorldInfo_OtherLevel(g_unk00960894) == g_unk00aca8c4))) {
    stream = 2;
  }
  if (g_unk009629c4 != -1 && g_unk009629c4 == g_unk00aca34c && stream != 0) {
    if (g_unk009cac38 == 0 && g_unk00940f40 != 0 &&
        CutScenePlayer_Active() == 0) {
      f32 time;
      Unk4a6580Area *area;

      bgPostRequest((void *)LoadAreaData, 0, 0, 0);
      g_unk00ab39d8 = g_unk00aca8c4;
      g_unk00ab39d0 = 0;
      bgPostRequest((void *)FUN_005c9860, 0, 0, 0);
      {
        FADETYPE type = {6};
        g_unk00a97d6c.SetFade(type, 2);
      }
      g_unk00a97d6c.SetStage(2);
      g_unk00a97d6c.rate = g_unk00940ee0;
      g_unk00a96128->mtx = numtx_identity;
      FUN_006f1e80(g_unk00a96128);
      time = 0.0f;
      icon_time = 0.0f;
      g_unk00a95fe0 = g_unk00a95fe4;
      area = &g_unk00aca554_ad[g_unk009629c4];
      while (bgGetProcActive() != 0 || g_unk0093fa20 == 0 ||
             g_unk00a97d6c.fade < 1.0f || g_unk00ab39dc != -1 ||
             icon_time < 2.1f) {
        NuFrameBegin();
        time += g_unk00a95fe0;
        if (g_unk00a28b4c == 0) {
          NuSound3Update();
          NuMusic_Process_005380f0(&music_man, g_unk00a95fe0);
        }
        g_unk00a97d6c.Update();
        g_unk00a97d6c.Draw();
        NuRndrBeginScene(1);
        SetQFont2D();
        if (time < 1.0f) {
          icon_time = 0.0f;
        } else if (icon_time < 2.1f) {
          icon_time += g_unk00a95fe0;
          if (icon_time >= 1.5f &&
              (bgGetProcActive() != 0 || g_unk0093fa20 == 0 ||
               g_unk00a97d6c.fade < 1.0f || g_unk00ab39dc != -1)) {
            icon_time = 1.5f;
          }
        } else {
          icon_time += g_unk00a95fe0;
        }
        if ((LDataList[g_unk00aca8c4].flags & 0x400) == 0) {
          if (icon_time < 0.5f) {
            alpha = icon_time * 2.0f;
          } else if (icon_time < 1.5f) {
            alpha = 1.0f;
          } else if (icon_time < 2.0f) {
            alpha = 1.0f - (icon_time - 1.5f) * 2.0f;
          } else {
            alpha = 0.0f;
          }
          alpha = (NuSinApprox((i32)(NuFmod(time, 0.5f) * 2.0f * 65536.0f)) *
                       (alpha * 0.1f) +
                   0.9f) *
                  alpha;
          if (alpha > 0.0f) {
            i32 text = area->s78;
            if (area == g_unk00aca564 &&
                ((g_unk009ca7b8 != 0 &&
                  g_unk00aca8c4 == g_unk009ca7b8->index) ||
                 (g_unk009ca7b0 != 0 &&
                  g_unk00aca8c4 == g_unk009ca7b0->index) ||
                 (g_unk009ca7ac != 0 &&
                  g_unk00aca8c4 == g_unk009ca7ac->index) ||
                 (g_unk009ca7a4 != 0 && g_unk00aca8c4 == g_unk009ca7a4->index &&
                  LastLData != 0 && LastLData->area == g_unk009629c4 &&
                  (LastLData == g_unk009ca7b8 || LastLData == g_unk009ca7b0 ||
                   LastLData == g_unk009ca7ac)))) {
              text = 0x232;
            }
            if (stream != 2 && CutScenePlayer_Active() == 0) {
              SmartTextEx(TTab[text], 0.0f, g_unk00963450, 1.0f,
                          g_unk00963454 * g_unk00963458, g_unk00963454,
                          g_unk00963454, 0, 0xff, 0xff, 0xff, g_unk0096345c, 1,
                          0, 0, (u8)(alpha * 64.0f));
            } else {
              FUN_004a9c60(alpha);
            }
          }
        }
        LevelStreaming_DrawDebugText(g_unk00aca8c4, time);
        NuRndrEndScene();
        g_unk00a95fe0 = NuFrameEnd();
      }
      g_unk00a97d6c.SetStage(1);
      MainRenderTime = 1.0f;
      return;
    }
    LoadAreaData(0);
    g_unk00ab39d8 = g_unk00aca8c4;
    g_unk00ab39d0 = 0;
    FUN_005c9860(0);
    return;
  }
  if (reload_same_area != 0 || g_unk009cac38 != 0 || g_unk00940f40 == 0) {
    LoadAreaData(0);
    MainRenderTime = 1.0f;
    return;
  }
  FUN_004a8340();
  g_unk009ca99c = 1;
  g_unk00a96128->mtx = numtx_identity;
  g_unk00a96128->fov = 0.75f;
  FUN_006f1e80(g_unk00a96128);
  g_unk009ca1b8 = 0.0f;
  g_unk009ca150 = load_type != 2 ? 1.1f : 1.0f;
  g_unk009ca298 = g_unk009ca150;
  g_unk00a95fe0 = g_unk00a95fe4;
  skip = 0;
  g_unk00a97d4c = 1.0f;
  prompt_time = 0.0f;
  music_volume =
      SetMusicVolumeFromOptions0059f3c0((OPTIONSSAVE_s *)(g_unk009c59cc + 4));
  if (g_unk009ca990 == 0) {
    BackDrop_ResetColours();
  }
  ClearSpecialSlots();
  if (g_unk009c5a00 != 0) {
    icon_stage = 2;
  } else {
    icon_stage = AREA_HAS(0x40) ? 0 : 2;
  }
  icon_time = 0.0f;
  g_unk009ca15c = 0;
  g_unk009cd0d8 = 999.999f;
  if (CutScenePlayer_Active() != 0 && g_unk00aca34c != -1 &&
      g_unk009629c4 != g_unk00aca34c &&
      FUN_004f4680((u32 *)&g_unk00a958bc, *(i32 *)&g_unk00a958c0) != 0) {
    FindSpecialSlots();
    g_unk009cd0d8 = 0.0f;
  }
  g_unk009ca998 = 1;
  if (CutScenePlayer_Active() == 0 && g_unk009629c4 != -1 &&
      (g_unk00aca554_ad[g_unk009629c4].flags & 0xc000) != 0 &&
      (g_unk00aca554_ad[g_unk009629c4].flags & 2) == 0) {
    can_skip = 0;
  }
  ((void (*)(i32))Unk_005a0e30)(1);
  dialog_time = g_unk0093faa0;
  if (AREA_HAS(0xc000) && g_unk00aca554_ad[g_unk009629c4].first_line != -1 &&
      TTab[g_unk00aca554_ad[g_unk009629c4].first_line] != 0) {
    i32 chars = 0;
    for (i32 i = 0; i < g_unk00aca554_ad[g_unk009629c4].line_count; i++) {
      chars += TextTrueCharLength(
          TTab[g_unk00aca554_ad[g_unk009629c4].first_line + i]);
    }
    dialog_time = chars * g_unk0093fa54 + 3.0f;
    if (dialog_time < g_unk0093fa9c) {
      dialog_time = g_unk0093fa9c;
    } else if (dialog_time > 45.0f) {
      dialog_time = 45.0f;
    }
  }
  if (g_unk009c59cc[0xb] != 0 && g_unk00a28b4c == 0 && g_unk00a28b50 == 0) {
    char *name;
    if (g_unk00a95d8c != 0 && (name = g_unk00a95d8c()) != 0) {
      music_man.SelectTrackByHandle(1, music_man.GetTrackHandle(1, name));
      if (music_man.GetTrackHandle(1, 0) != -1) {
        music_man.PlayTrack(1);
      }
    } else if (!((g_unk00aca8a8 != 0 &&
                  (g_unk00aca8c4 == LEV(g_unk00aca8a8)->index ||
                   (void *)g_unk00aca89c == g_unk00aca8a8)) ||
                 (g_unk00aca8c0 != 0 &&
                  g_unk00aca8c4 == LEV(g_unk00aca8c0)->index))) {
      FUN_005a0960((Unk5a08a0Obj *)g_unk00aca8a8, 0,
                   (Unk5a0960Flag *)(g_unk009c59cc + 4), 1);
    }
    music_man.SetFader(1.0f, 0.25f);
    NuSound3Update();
  }
  bgPostRequest((void *)LoadAreaData, 0, 0, 0);
  faded_in = 0;
  faded_out = 0;
  if (g_unk00aca694 == 0) {
    g_unk00a97d6c.SetStage(1);
  }
  while (g_unk0093fa20 == 0 || g_unk009ca298 > 0.0f) {
    _NuProcessSystemEvents();
    NuIsRenderingPossible();
    NuFrameBegin();
    FUN_006f1e80(&g_unk029f3d20);
    g_unk00a97ba8 = 1;
    ReadPads();
    draw_prompt = 0;
    if (can_skip != 0) {
      if (g_unk0093fa20 != 0) {
        skip = 1;
      }
    } else if (g_unk0093fa20 != 0 && g_unk009ca298 == g_unk009ca150 &&
               skip == 0 &&
               (FUN_00535bf0() == 0 || !(g_unk009ca1b8 < g_unk0093fa9c))) {
      i32 value;
      i32 kind;
      if (Unk_00522300(0, 0x1a, &kind, &value, 1) >= 0) {
        skip = 1;
      } else {
        draw_prompt = 1;
      }
      prompt_time += g_unk00a95fe0;
      if (skip != 0) {
        GameAudio_PlaySfx(0x43, 0, 0, 0);
      }
    }
    if (g_unk009cd0d8 < g_unk0094413c + g_unk00944140 + 0.1f) {
      if (g_unk009cd0d8 < g_unk0094413c) {
        g_unk009cd0d8 += g_unk00a95fe0;
        if (g_unk009cd0d8 > g_unk0094413c) {
          g_unk009cd0d8 = g_unk0094413c;
        }
      } else if (g_unk0093fa20 != 0) {
        g_unk009cd0d8 += g_unk00a95fe0;
      }
    }
    UpdateTimer((TIMER *)&g_unk00a95ff0);
    *(f32 *)(g_unk009c59cc + 0x7be4) =
        *(f32 *)(g_unk009c59cc + 0x7be4) + g_unk00a95fe0;
    g_unk009ca1b8 += g_unk00a95fe0;
    if (icon_stage == 0) {
      if (g_unk009ca224 >= 1) {
        icon_stage = 1;
      }
    } else if (icon_stage == 1) {
      icon_time += g_unk00a95fe0;
      if (icon_time > 0.6f && (g_unk009ca224 != 3 || g_unk0093fa20 == 0)) {
        icon_time = 0.6f;
      } else if (icon_time >= 3.9499998f) {
        icon_stage = 2;
        icon_time = 3.9499998f;
      }
    }
    if (can_skip != 0) {
      if (g_unk0093fa20 != 0 && icon_stage == 2 &&
          g_unk009cd0d8 >= g_unk00944140 + g_unk0094413c &&
          g_unk009ca298 > 0.0f) {
        if (g_unk009ca298 == g_unk009ca150) {
          music_man.SetFader(0.0f, 1.0f);
        }
        g_unk009ca298 -= g_unk00a95fe0;
        if (g_unk009ca298 < 0.0f) {
          g_unk009ca298 = 0.0f;
        }
      }
    } else {
      if (g_unk0093fa20 != 0 && icon_stage == 2 &&
          g_unk009cd0d8 >= g_unk00944140 + g_unk0094413c &&
          (has_dialog != 0 ? (g_unk009ca298 > 0.0f ? skip : 0)
                           : (g_unk009ca298 > 0.0f ? 1 : skip))) {
        if (g_unk009ca298 == g_unk009ca150) {
          music_man.SetFader(0.0f, 1.0f);
        }
        g_unk009ca298 -= g_unk00a95fe0;
        if (g_unk009ca298 < 0.0f) {
          g_unk009ca298 = 0.0f;
        }
      }
      legoSetMusicVolume(music_volume * (g_unk009ca298 / g_unk009ca150));
      BackDrop_Update(
          (g_unk0093fa20 != 0 ? g_unk009ca298 / g_unk009ca150 : 1.0f) *
          g_unk00a95fe0);
      BackDrop_UpdateColours(1);
    }
    if (g_unk00a28b4c == 0) {
      NuSound3Update();
      NuMusic_Process_005380f0(&music_man, g_unk00a95fe0);
    }
    NuMusic_Process_005380f0(&music_man, g_unk00a95fe0);
    loadsaveCallEachFrame();
    NuRndrBeginScene(1);
    draw_fade = 1;
    if (g_unk00aca694 != 0 && g_unk00acb6c0 == 0) {
      if (faded_in == 0) {
        FADETYPE type = {6};
        g_unk00a97d6c.SetFade(type, 2);
        g_unk00a97d6c.SetStage(1);
        faded_in = 1;
      }
      if (faded_out == 0 && g_unk0093fa20 != 0 &&
          g_unk009ca298 < g_unk009ca150) {
        FADETYPE type = {6};
        g_unk00a97d6c.SetFade(type, 2);
        g_unk00a97d6c.SetStage(2);
        faded_out = 1;
      }
      if (g_unk0093fa20 == 0 && !(g_unk009ca298 > 1.0f)) {
        g_unk009ca298 = 1.0f;
      }
      NuRndrGradClear(0xf00, 0x80000000, 0x80000000, 1.0f);
      InteractiveDisplay::m_bForceAllVisible = 1;
      InteractiveDisplayManager::m_oSingleton.UpdateInternal(g_unk00a95fe0);
      InteractiveDisplayManager::Render(0);
      draw_fade = 0;
    } else if (load_type != 2 && g_unk00aca694 == 0) {
      if (AREA_HAS(0x40)) {
        draw_fade = 0;
      }
      NuRndrGradClear(0xf00, 0x80000000, 0x80000000, 1.0f);
      if (load_type == 1) {
        ScreenSpecialsDrawJitter(1.0f, 1);
      }
      if (g_unk009ca298 == g_unk009ca150) {
        f32 bob =
            NuSinApprox((i32)(NuFmod(g_unk009ca1b8, 1.0f) * 65536.0f)) * 0.15f;
        if (AREA_HAS(0x40)) {
          if (g_unk009ca224 >= 1 && icon_time > 0.0f &&
              icon_time < 3.9499998f) {
            f32 base_x = 0.1425f;
            f32 icon_scale = 0.4f;
            if (g_unk00ab0578 != 0 && g_unk00ab0578[0xc] != 0) {
              base_x = 1.3333334f / g_unk009d08d0.GetActiveAspect() * 0.1425f;
              icon_scale = 0.35f;
            }
            for (i32 i = 0; i < 2; i++) {
              f32 x;
              if (!(icon_time >= 3.6999998f)) {
                if (icon_time < 0.6f) {
                  alpha = icon_time / 0.6f;
                  f32 start_x = base_x + 0.3f;
                  x = start_x +
                      (base_x - start_x) * NuSinApprox((i32)(alpha * 16384.0f));
                } else {
                  x = base_x;
                  if (icon_time < 3.1f) {
                    alpha = 1.0f;
                  } else {
                    alpha = 1.0f - (icon_time - 3.1f) / 0.5999999f;
                  }
                }
                g_unk00acb844 = 1;
                if (i == 0) {
                  FUN_0061f8f0(PlayerID[0], 0, -x, 0.16624999f, 0.0f,
                               icon_scale, 0x85, alpha, (bob + 0.85f) * alpha,
                               1, 0);
                } else {
                  FUN_0061f8f0(PlayerID[1], 0, x, -0.16624999f, 0.0f,
                               icon_scale, 0x84, alpha, (0.85f - bob) * alpha,
                               1, 0);
                }
              }
            }
          }
          draw_fade = 0;
        }
      }
    } else {
      i32 red[2];
      i32 green[2];
      i32 blue[2];
      f32 fade_in;
      red[0] = (i32)g_unk00a97d10;
      green[0] = (i32)g_unk00a97d14;
      blue[0] = (i32)g_unk00a97d18;
      red[1] = (i32)g_unk00a97d1c;
      green[1] = (i32)g_unk00a97d20;
      blue[1] = (i32)g_unk0095f83c;
      NuRndrGradClear(
          0xf00,
          (((0xffff8000 | (u8)blue[0]) << 8 | (u8)green[0]) << 8) | (u8)red[0],
          (((0xffff8000 | (u8)blue[1]) << 8 | (u8)green[1]) << 8) | (u8)red[1],
          1.0f);
      if (g_unk009ca990 == 0 && !(g_unk009ca1b8 >= 0.5f)) {
        fade_in = g_unk009ca1b8 * 2.0f;
      } else {
        fade_in = 1.0f;
      }
      ScreenSpecialsDrawJitter(fade_in, 1);
      if (g_unk0093fa20 != 0) {
        if (!(g_unk009ca298 < 0.1f)) {
          alpha = (g_unk009ca298 - 0.1f) / (g_unk009ca150 - 0.1f);
        } else {
          alpha = 0.0f;
        }
      } else {
        alpha = 1.0f;
      }
      if (alpha > 0.0f) {
        TextCrawl_Draw(g_unk00a95fe0, 0, alpha, 0);
        SetQFont2D();
      }
      if (g_unk009cd0d8 > 0.0f &&
          g_unk009cd0d8 < g_unk00944140 + g_unk0094413c) {
        FUN_004f4720(g_unk009ca1b8, g_unk009cd0d8);
      }
      draw_fade = 0;
    }
    g_unk009ca988 = 0;
    if (can_skip == 0 && draw_prompt != 0) {
      f32 wave;
      g_unk009ca988 = 1;
      wave = NuSinApprox((u16)(NuFmod(prompt_time, 1.0f) * 65536.0f) + 0x4000);
      Text3DEx(g_unk0099e49c, g_unk0093fa14, g_unk0093fa18, 1.0f, g_unk0093fa58,
               g_unk0093fa58, g_unk0093fa58, g_unk0093fa1c, 0xff, 0xff, 0xff,
               (u8)(32.0f - wave * 32.0f));
    }
    if (CutScenePlayer_Active() == 0 && AREA_HAS(0xc000)) {
      FUN_004a7e70((Unk4a7e70Dialog *)&g_unk00aca554_ad[g_unk009629c4],
                   g_unk0093fa20, g_unk009ca298, g_unk009ca150, g_unk009ca1b8,
                   dialog_time);
      if (g_unk0093fa60 != -1) {
        LoadAreaData_DrawAreaVillain(
            (Unk4a8340Entry *)&g_unk00aca554_ad[g_unk009629c4], g_unk0093fa20,
            g_unk009ca298, g_unk009ca150, g_unk009ca1b8);
      }
      if ((g_unk00aca554_ad[g_unk009629c4].first_line != -1 &&
           TTab[g_unk00aca554_ad[g_unk009629c4].first_line] != 0) ||
          g_unk0093fa60 != -1) {
        draw_fade = 0;
      }
    }
    if (!(g_unk00aca8c0 != 0 && g_unk00aca8c4 == LEV(g_unk00aca8c0)->index) &&
        draw_fade != 0) {
      if (g_unk009ca298 < g_unk009ca150) {
        if (!(g_unk009ca298 < 0.1f)) {
          alpha = (g_unk009ca298 - 0.1f) / (g_unk009ca150 - 0.1f);
        } else {
          alpha = 0.0f;
        }
      } else if (g_unk009ca1b8 < 0.2f) {
        alpha = g_unk009ca1b8 / 0.2f;
      } else {
        alpha = 1.0f;
      }
      if (alpha > 0.0f) {
        alpha =
            (NuSinApprox((i32)(NuFmod(g_unk00a95ff8, 0.5f) * 2.0f * 65536.0f)) *
                 (alpha * 0.1f) +
             0.9f) *
            alpha;
        FUN_004a9c60(alpha);
      }
    }
    NuRndrEndScene();
    g_unk00a97d6c.Update();
    g_unk00a97d6c.Draw();
    NuRndrBeginScene(1);
    g_unk00ad2a50->v28(0);
    NuRndrEndScene();
    if (g_unk0093fa20 != 0 && g_unk009ca298 < 0.1f &&
        (g_unk00a97d6c.current == -1 || g_unk00a97d6c.current == 3)) {
      FADETYPE type;
      type.type = g_unk009441a0();
      g_unk00a97d6c.SetFade(type, 0);
      NeedScreenGrab(1);
      FUN_005a57d0();
    }
    g_unk00a95fe0 = NuFrameEnd();
  }
  MainRenderTime = 1.0f;
  g_unk00a97d4c = 0.0f;
  music_man.StopAll(0);
  MusicClearAll();
  FUN_0055acd0();
  legoSetMusicVolume(music_volume);
  g_unk009ca99c = 0;
  if (g_unk009ca998 != 0) {
    g_unk009ca998 = 0;
    g_unk009ca994 = 1;
  }
  FUN_004f4e40();
}

#undef AREA_HAS
#undef LEV

struct AntVari_s;
struct BDWORLD_s;
struct BTWorld_s;
struct CSWORLD;
struct CS_WORLDINFO_s;
struct CUTSYS;
struct FUN_00632110_ctx;
struct GIZFLOW;
struct GIZFLOW_s;
struct HubMkWorld;
struct IdListInit;
struct MiniKitCollection00647430;
struct MiniKitWorld;
struct Owner004316f0;
struct RtlDirectionEntry;
struct SOCKSYS;
struct SockSysBlock;
struct Sys004316f0;
struct TWorldView;
struct Unk005a4620Obj;
struct Unk5e20e0Buf;
struct World0060ea60;
struct APIOBJECTSYS_s;
struct nufpcomjmp_s;
struct GAMEANIMSYS_s;
typedef struct WORLDINFO_s WORLDINFO;
struct MINIKIT {
  nugscn_s *gscn; // 0x00
  u8 pad4[0x18 - 4];
};

class LightningManager {
public:
  static void Lightning_Configure(WORLDINFO_s *world, char *buffer);
};
// GLOBAL: LEGOBATMAN 0x00aa0568
extern char ConfigBuffer[];
// GLOBAL: LEGOBATMAN 0x00aca8cc
extern nufpcomjmp_s *g_unk_00aca8cc;
// GLOBAL: LEGOBATMAN 0x009ca9a0
extern char g_unk009ca9a0[];
// GLOBAL: LEGOBATMAN 0x0093a4d0
extern char *g_unk0093a4d0[];
// GLOBAL: LEGOBATMAN 0x00acb820
extern i32 CHARCOUNT;
// GLOBAL: LEGOBATMAN 0x009363bc
extern i16 g_unk009363bc;
// GLOBAL: LEGOBATMAN 0x009364e8
extern i16 g_unk009364e8;
// GLOBAL: LEGOBATMAN 0x00936480
extern i16 g_unk00936480;
// GLOBAL: LEGOBATMAN 0x0093647c
extern i16 g_unk0093647c;
// GLOBAL: LEGOBATMAN 0x00ad12b4
extern i32 g_unk00ad12b4;
// GLOBAL: LEGOBATMAN 0x009c5a00
extern i32 g_unk009c5a00;
// GLOBAL: LEGOBATMAN 0x009cced4
extern i32 g_unk009cced4;
// GLOBAL: LEGOBATMAN 0x00940ee4
extern u32 g_unk00940ee4;
// GLOBAL: LEGOBATMAN 0x0093e824
extern f32 g_unk0093e824;
// GLOBAL: LEGOBATMAN 0x009c8fe8
extern f32 g_unk009c8fe8;
// GLOBAL: LEGOBATMAN 0x00ad435c
extern NULISTHDR global_aiscripts;

void Level_LoadConfigFile(WORLDINFO_s *world);
void LevelConfig_BeforeLoad(LEVELDATA *level, char *buffer,
                            nufpcomjmp_s *keywords);
void Status_SceneName(WORLDINFO_s *world, char *out);
void SaveSceneObjectAnimTFactors(nugscn_s *scene);
GAMEANIMSYS_s *GameAnimSys_Create(variptr_u *buf, variptr_u *buf_end);
void Particles_Load(WORLDINFO_s *world, char **debris_name, i32 count,
                    i32 flags);
void LoadPartFile(WORLDINFO_s *world);
void BoltTypes_Configure(BTWorld_s *world, char *config);
void *GameAntnode_CreateSys(void *world, AntVari_s *buffer, AntVari_s *end,
                            i32 count);
GIZMOSYS_s *CreateGizmoSys(void *world, variptr_u *buf, variptr_u *buf_end);
char *FUN_005f27d0(variptr_u *buf, variptr_u *buf_end, i32 count);
i32 LoadEditorSplines(WORLDINFO_s *world, char *path, variptr_u *buf,
                      variptr_u *buf_end);
void LevelObjects_InitForLevel(World0060ea60 *world);
void InitPredefinedBlowupTypes(WORLDINFO_s *world);
void GizFlock_ConfigureExtras(WORLDINFO_s *world, char const *config,
                              u32 flags);
void GizmoBlowupResetNameTable();
void LoadGizmoSys(GIZMOSYS_s *gizmo_sys, void *world, char *config_file);
void Unk_00495d30(HubMkWorld *w, variptr_u *buf, variptr_u *end);
void MiniKit_Load(MINIKIT *minikit, i32 id, variptr_u *buf, variptr_u *buf_end);
void MiniKit_InitPieces(MINIKIT *minikit, i32 count, variptr_u *buf,
                        variptr_u *buf_end);
void CutScenes_LoadLevelCharacters(WORLDINFO_s *w, char *buffer, i32 *abort);
CUTSYS *CutScenes_Load(char *config, struct nugscn_s *gscn1,
                       struct nugscn_s *gscn2, i32 param1, VARIPTR *buf,
                       VARIPTR *buf_end, i32 param2, i32 param3,
                       CS_WORLDINFO_s *world);
void CharScenes_LevelLoad(CSWORLD *world);
SockSysBlock *SockSysInit(u8 **cursor, u8 *end, void *scene);
void LevelSplines_InitForLevel(WORLDINFO_s *world);
void LevelConfig_AfterLoad(LEVELDATA *level, char *buffer,
                           nufpcomjmp_s *keywords);
void EquivalentObjects_Configure(WORLDINFO_s *world, char *config);
void Doors_Configure(WORLDINFO_s *world, char *config);
void Faders_Configure(WORLDINFO_s *world, char *config);
void CharPlatforms_Configure(WORLDINFO_s *world, char *config);
void Grabber_Configure(WORLDINFO *world, char *config);
void Pulses_Configure(WORLDINFO_s *info, char *config);
void TrafficAnimSys_Configure(TWorldView *world, char *config);
void BackdropSys_Configure(BDWORLD_s *world, char *config);
void SpecialMiniKits_Configure(MiniKitWorld *world, char *config);
void Unk_LoadSpecials(Unk005a4620Obj *obj, i32 arg);
void GizForceSFX_Configure(WORLDINFO_s *world, char *config);
extern "C" void SockSys_Configure(SOCKSYS *sock_sys, char *config, i32 unused,
                                  VARIPTR *buf, VARIPTR *buf_end,
                                  nugscn_s *gscn);
void SockSys_GenerateData(SOCKSYS *sock_sys, VARIPTR *buf, VARIPTR buf_end);
void CharacterMiniKits_Load(MiniKitCollection00647430 *collection, char *world,
                            variptr_u *buf, variptr_u *buf_end);
void *NuQFntLoadPtr(char *name, char *tex_name, i32 unused, i32 unused2,
                    u32 *cursor, u32 *limit);
void LoadTerrainFile(WORLDINFO *world);
void LoadGrassFile(WORLDINFO *world);
void *AISysLoad(void *buffer, void *buffer_end, int storage_size, void *scene,
                char *directory, char *name, char *parameter);
void *AIPathCnxControlSysCreate(VARIPTR *buffer, VARIPTR *end, i32 count);
Unk5e20e0Buf *FUN_005e20e0(void *cursor, void *end, i32 n);
void *FUN_0040a820(void *a, void *b);
void GameAIScriptAddLevelSfx(i32 a, NULISTHDR *list);
void *CreateClimbObjectSys(VARIPTR *buffer, VARIPTR *end, i32 count);
APIOBJECTSYS_s *APIObjectSysInit(i32 size, variptr_u *buf, variptr_u *buf_end);
void LoadLights(WORLDINFO_s *world, char *path);
extern "C" i32 rtlFindByUserId(RtlDirectionEntry *entries, u32 user_id);
extern "C" i32 rtlGetDirection(RtlDirectionEntry *entries, u32 index,
                               void **out);
void RippleEffects_Configure(WORLDINFO_s *world, char *config);
void PortalDoors_Configure(WORLDINFO_s *world, char *config);
void Surfaces_ConfigureOverrides(char *world, char *buffer);
void GizmoSysAddGizmos(GIZMOSYS_s *gizmo_sys, GIZFLOW_s *giz_flow, void *world);
GIZFLOW *LoadGizFlow(void *world, void *gizmo_sys, char *path, VARIPTR *buffer,
                     VARIPTR *end);
int Unk_InitIdList(IdListInit *o);
void LoadSpecialSfxFile(WORLDINFO *world);
void FUN_005c93b0(WORLDINFO *world);
i32 FUN_005c9620(WORLDINFO *world, i32 level_index);
void FUN_00632110(FUN_00632110_ctx *w);
Sys004316f0 *Unk004316f0(Owner004316f0 *o, variptr_u *buf, variptr_u *buf_end,
                         u32 count);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

#define WF(off, T) (*(T *)((char *)world + (off)))
#define LEVF(off, T) (*(T *)((char *)world->current_level + (off)))
#define AREAF(off, T) (*(T *)((char *)world->area + (off)))

// WorldInfo_Load
// FUNCTION: LEGOBATMAN 0x004adf10
void WorldInfo_Load(WORLDINFO_s *world) {
  char path[256];
  char ai_name[32];
  char title_light_path[] = "levels\\titles\\titles";
  char cam_path[256];
  void *scene;
  i32 no_gameplay;

  WF(0x110, i32) = 1;
  Level_LoadConfigFile(world);
  if (g_unk00ab39d0 != 0)
    goto abort;
  if (world->config_count > 0)
    LevelConfig_BeforeLoad(world->current_level, ConfigBuffer, g_unk_00aca8cc);
  if ((world->current_level->flags & 2) != 0 &&
      (world->current_level->flags & 0xe0) == 0)
    no_gameplay = 0;
  else
    no_gameplay = 1;
  if (g_unk00ab39d0 != 0)
    goto abort;
  if ((world->current_level->flags & 4) != 0) {
    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    if ((world->current_level->flags & 0x400) != 0) {
      Status_SceneName(world, path);
      NuStrCpy(cam_path, path);
    } else {
      NuStrCpy(path, world->config_file);
      NuStrCpy(cam_path, world->config_file);
    }
    u32 start = world->buf104.addr;
    NuStrCat(path, ".gsc");
    if ((world->current_level->flags & 0x400) == 0)
      NuWin32SetDFS(LEVF(0xaa, i8) + 1);
    world->scn140 = (nugscn_s *)_NuGScnRead((u32 *)&world->buf104,
                                            world->bufEnd108.addr, path);
    if ((world->current_level->flags & 0x400) == 0)
      NuWin32SetDFS(0);
    StoreSceneProgress((SPROG_SCN *)world->scn140, &WF(0x164, SPROG), 1);
    SaveSceneObjectAnimTFactors(world->scn140);
    if (world->scn140 != 0)
      FUN_004aa1b0(world);
    if (no_gameplay == 0) {
      world->buf104.addr = (world->buf104.addr + 3) & ~3;
      NuStrCpy(path, cam_path);
      NuStrCat(path, "_cam.gsc");
      NuWin32SetDFS(LEVF(0xaa, i8) + 1);
      WF(0x144, void *) =
          _NuGScnRead((u32 *)&world->buf104, world->bufEnd108.addr, path);
      NuWin32SetDFS(0);
    }
    WF(0x296c, u32) = world->buf104.addr - start;
    if (g_unk00ab39d0 != 0)
      goto abort;
  }
  if (world->current_level == g_unk00aca8c0) {
    Credits_LoadImages(world);
    if (g_unk00ab39d0 != 0)
      goto abort;
  }
  world->game_anim_sys = GameAnimSys_Create(&world->buf104, &world->bufEnd108);
  Particles_Load(world, g_unk0093a4d0, 400, 0x89);
  if (g_unk00ab39d0 != 0)
    goto abort;
  LoadPartFile(world);
  if (g_unk00ab39d0 != 0)
    goto abort;
  if (world->config_count > 0)
    BoltTypes_Configure((BTWorld_s *)world, ConfigBuffer);
  WF(0x5280, void *) = GameAntnode_CreateSys(
      world, (AntVari_s *)&world->buf104, (AntVari_s *)&world->bufEnd108,
      (u16)world->current_level->max_gameantinodes);
  world->gizmoSys2b0c =
      CreateGizmoSys(world, &world->buf104, &world->bufEnd108);
  WF(0x53a0, char *) = FUN_005f27d0(&world->buf104, &world->bufEnd108, 8);
  NuSPrintf(path, "%s%s", world->config_file, ".spl");
  LoadEditorSplines(world, path, &world->buf104, &world->bufEnd108);
  if (g_unk00ab0950 == 0 && (world->current_level->flags & 0x1000400) != 0 &&
      big_icon_scene == 0)
    WF(0x2978, void *) = _NuGScnRead((u32 *)&world->buf104,
                                     world->bufEnd108.addr, g_unk00963c98);
  LevelObjects_InitForLevel((World0060ea60 *)world);
  if (g_unk009c5a00 != 0)
    InitPredefinedBlowupTypes(world);
  if (world->config_count > 0)
    GizFlock_ConfigureExtras(world, ConfigBuffer,
                             APICharacterLoaded(g_unk009363bc) != 0 ||
                                 APICharacterLoaded(g_unk009364e8) != 0);
  GizmoBlowupResetNameTable();
  LoadGizmoSys(world->gizmoSys2b0c, world, world->config_file);
  if (g_unk00ab39d0 != 0)
    goto abort;
  if ((world->current_level->flags & 0x3000000) == 0x3000000 &&
      g_unk00ab0950 == 0) {
    Unk_00495d30((HubMkWorld *)world, &world->buf104, &world->bufEnd108);
    if (g_unk00ab39d0 != 0)
      goto abort;
  } else if ((world->current_level->flags & 0x400) != 0 && world->area != 0) {
    if (g_unk00ab0950 == 0 && AREAF(0x92, i16) != -1) {
      ((void (*)(MINIKIT *, i32, variptr_u *, variptr_u *, i32))MiniKit_Load)(
          &WF(0x297c, MINIKIT), AREAF(0x92, i16), &world->buf104,
          &world->bufEnd108, 0);
      if (WF(0x297c, MINIKIT).gscn != 0)
        MiniKit_InitPieces(&WF(0x297c, MINIKIT), 10, &world->buf104,
                           &world->bufEnd108);
      if (g_unk00ab39d0 != 0)
        goto abort;
    }
    if ((AREAF(0x7c, u32) & 0x8000) != 0)
      ((void (*)(MINIKIT *, i32, variptr_u *, variptr_u *, i32))MiniKit_Load)(
          &WF(0x2994, MINIKIT) + g_unk00ad12b4, g_unk00936480, &world->buf104,
          &world->bufEnd108, 0);
    else if ((AREAF(0x7c, u32) & 0x4000) != 0)
      ((void (*)(MINIKIT *, i32, variptr_u *, variptr_u *, i32))MiniKit_Load)(
          &WF(0x2994, MINIKIT) + g_unk00ad12b4, g_unk0093647c, &world->buf104,
          &world->bufEnd108, 0);
    if ((&WF(0x2994, MINIKIT))[g_unk00ad12b4].gscn != 0)
      MiniKit_InitPieces(&WF(0x2994, MINIKIT) + g_unk00ad12b4, 15,
                         &world->buf104, &world->bufEnd108);
  }
  if (world->config_count > 0)
    CutScenes_LoadLevelCharacters(world, ConfigBuffer, &g_unk00ab39d0);
  scene = area_scene;
  if (scene == 0 || world->area == 0 || (AREAF(0x7c, u32) & 0x400) == 0)
    scene = g_unk00a958ac;
  world->cutscene_sys =
      CutScenes_Load(ConfigBuffer, world->scn140, (nugscn_s *)scene,
                     world->page_pp, &world->buf104, &world->bufEnd108,
                     world->i124, world->level_idx, (CS_WORLDINFO_s *)world);
  if (g_unk00ab39d0 != 0)
    goto abort;
  world->buf104.addr = (world->buf104.addr + 3) & ~3;
  WF(0x29c4, u32) = world->buf104.addr;
  world->buf104.addr += CHARCOUNT * 0x10;
  CharScenes_LevelLoad((CSWORLD *)world);
  if (no_gameplay == 0) {
    scene = WF(0x144, void *);
    if (scene == 0)
      scene = world->scn140;
    world->sock_sys = (SOCKSYS_s *)SockSysInit(
        (u8 **)&world->buf104, (u8 *)world->bufEnd108.addr, scene);
  }
  LevelSplines_InitForLevel(world);
  if (world->config_count > 0) {
    LevelConfig_AfterLoad(world->current_level, ConfigBuffer,
                          (nufpcomjmp_s *)g_unk009ca9a0);
    EquivalentObjects_Configure(world, ConfigBuffer);
    Doors_Configure(world, ConfigBuffer);
    Faders_Configure(world, ConfigBuffer);
    CharPlatforms_Configure(world, ConfigBuffer);
    Grabber_Configure(world, ConfigBuffer);
    Pulses_Configure(world, ConfigBuffer);
    TrafficAnimSys_Configure((TWorldView *)world, ConfigBuffer);
    BackdropSys_Configure((BDWORLD_s *)world, ConfigBuffer);
    SpecialMiniKits_Configure((MiniKitWorld *)world, ConfigBuffer);
    LightningManager::Lightning_Configure(world, ConfigBuffer);
    Unk_LoadSpecials((Unk005a4620Obj *)world, (i32) "FOGEXCLUSION");
    GizForceSFX_Configure(world, ConfigBuffer);
  }
  if (world->sock_sys != 0) {
    if (world->config_count > 0)
      SockSys_Configure((SOCKSYS *)world->sock_sys, ConfigBuffer, 0,
                        &world->buf104, &world->bufEnd108, world->scn140);
    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    SockSys_GenerateData((SOCKSYS *)world->sock_sys, &world->buf104,
                         world->bufEnd108);
    if (g_unk00ab39d0 != 0)
      goto abort;
  }
  if (world->area != 0 && (AREAF(0x7c, u32) & 5) == 5 &&
      (world->current_level->flags & 0x4e0) == 0) {
    CharacterMiniKits_Load((MiniKitCollection00647430 *)g_unk009c591c,
                           (char *)world, &world->buf104, &world->bufEnd108);
    if (g_unk00ab39d0 != 0)
      goto abort;
  }
  if ((world->current_level->flags & 0x400) != 0 ||
      world->current_level == g_unk00aca8c0)
    WF(0x53ac, void *) =
        NuQFntLoadPtr("stuff\\text\\font2", "stuff\\text\\font2", 4, 1,
                      (u32 *)&world->buf104, (u32 *)&world->bufEnd108);
  if (world->current_level == g_unk00aca8a8) {
    Credits_TitlePath_004a6f40(path);
    NuStrCat(path, ".gsc");
    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    world->scn148 = (nugscn_s *)_NuGScnRead((u32 *)&world->buf104,
                                            world->bufEnd108.addr, path);
  } else if (g_unk00ab0950 != 0 && (world->current_level->flags & 0x400) != 0) {
    NuStrCpy(path, "stuff\\demoscreen\\");
    DemoLevelPath(cam_path);
    NuStrCat(path, cam_path);
    NuStrCat(path, ".gsc");
    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    world->scn148 = (nugscn_s *)_NuGScnRead((u32 *)&world->buf104,
                                            world->bufEnd108.addr, path);
  }
  u32 ter_start = world->buf104.addr;
  LoadTerrainFile(world);
  WF(0x2970, u32) = world->buf104.addr - ter_start;
  if (g_unk00ab39d0 != 0)
    goto abort;
  LoadGrassFile(world);
  if (g_unk00ab39d0 != 0)
    goto abort;
  if ((world->current_level->flags & 2) != 0 &&
      (world->current_level->flags & 0xe0) == 0)
    WF(0x2bf4, i32) = 0;
  else
    WF(0x2bf4, i32) = 1;
  if (WF(0x2bf4, i32) == 0) {
    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    NuSPrintf(ai_name, "ai");
    world->aiSys2bf8 = (AISYS_s *)AISysLoad(
        &world->buf104, &world->bufEnd108, 0x1cc00, world->scn140,
        (char *)world->current_level, world->current_level->name, ai_name);
    world->ai_path_cnx_control_sys =
        AIPathCnxControlSysCreate(&world->buf104, &world->bufEnd108, 0x20);
    world->ai_path_cnx_helper_sys =
        FUN_005e20e0(&world->buf104, &world->bufEnd108, 0x40);
    world->ai_trigger_set_sys =
        (AITRIGGERSETSYS_s *)FUN_0040a820(&world->buf104, &world->bufEnd108);
    GameAIScriptAddLevelSfx((i32)world, &global_aiscripts);
    GameAIScriptAddLevelSfx((i32)world,
                            (NULISTHDR *)((char *)world->aiSys2bf8 + 0x228));
    WF(0x478c, void *) =
        CreateClimbObjectSys(&world->buf104, &world->bufEnd108,
                             world->current_level->max_climb_objects);
  }
  g_unk0093e824 =
      world->area != 0 && (AREAF(0x7c, u8) & 1) != 0 ? 23.04f : 5.76f;
  g_unk009c8fe8 = g_unk0093e824 + g_unk0093e824;
  if (g_unk00ab39d0 != 0)
    goto abort;
  if (g_unk009cced4 == 0)
    world->api_object_sys = 0;
  else
    world->api_object_sys = (Unk_WorldApiObjSys *)APIObjectSysInit(
        0x1648, &world->buf104, &world->bufEnd108);
  if (g_unk00ab39d0 != 0)
    goto abort;
  if ((world->current_level->flags & 4) != 0) {
    LoadLights(world, world->current_level == g_unk00aca8a8
                          ? title_light_path
                          : world->config_file);
    WF(0x2af8, i32) =
        rtlFindByUserId((RtlDirectionEntry *)world->rtl_set, g_unk00940ee4);
    if (WF(0x2af8, i32) != -1)
      rtlGetDirection((RtlDirectionEntry *)world->rtl_set, WF(0x2af8, i32),
                      &WF(0x2afc, void *));
    else
      WF(0x2afc, void *) = 0;
  } else {
    WF(0x2af8, i32) = -1;
    WF(0x2afc, void *) = 0;
  }
  if (g_unk00ab39d0 != 0)
    goto abort;
  if (world->config_count > 0) {
    RippleEffects_Configure(world, ConfigBuffer);
    PortalDoors_Configure(world, ConfigBuffer);
    Surfaces_ConfigureOverrides((char *)world, ConfigBuffer);
    if (g_unk00ab39d0 != 0)
      goto abort;
  }
  GizmoSysAddGizmos(world->gizmoSys2b0c, (GIZFLOW_s *)world->p2b10, world);
  if (g_unk00ab39d0 != 0)
    goto abort;
  NuStrCpy(path, world->config_file);
  NuStrCat(path, ".git");
  world->p2b10 = LoadGizFlow(world, world->gizmoSys2b0c, path, &world->buf104,
                             &world->bufEnd108);
  if (g_unk00ab39d0 != 0)
    goto abort;
  Unk_InitIdList((IdListInit *)world);
  LoadSpecialSfxFile(world);
  if (g_unk00ab39d0 != 0) {
  abort:
    FUN_005c93b0(world);
    FUN_005c9620(world, -1);
    return;
  }
  void (*load)(void) = world->current_level->fns[0];
  if (load != 0)
    ((void (*)(WORLDINFO_s *, variptr_u *, variptr_u *))load)(
        world, &world->buf104, &world->bufEnd108);
  FUN_00632110((FUN_00632110_ctx *)world);
  Unk004316f0((Owner004316f0 *)world, &world->buf104, &world->bufEnd108, 0x10);
  InteractiveDisplayManager::InitializeLevel(world);
  if (world->current_level != 0 &&
      (world->current_level->flags & 0x8000000) != 0) {
    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    if (world->buf104.addr + 0x7e18 < world->bufEnd108.addr)
      WF(0x53c4, void *) =
          GameBufferAlloc(&world->buf104, &world->bufEnd108, 0x7e18);
  } else {
    WF(0x53c4, void *) = 0;
  }
  world->i114 = 1;
}

#undef WF
#undef LEVF
#undef AREAF

// FUNCTION: LEGOBATMAN 0x004aed70
void Unk_004aed70(void) {}

// FUNCTION: LEGOBATMAN 0x004aed80
void Unk_004aed80(void) {}
