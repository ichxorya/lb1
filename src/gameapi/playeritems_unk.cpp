// gameapi/playeritems_unk.cpp: placed by tools/new.py; file name unproven.

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numusic/sfx_id.h"
#include "anim_unk.h"
#include "area_unk.h"
#include "gameapi_types.h"
#include <stdlib.h>
#include <string.h>

struct PLAYERITEMTYPE_s;

// Types are 0x118 bytes each.
struct PLAYERITEMTYPESYS_s {
  u8 *types; // 0x00
  i32 count; // 0x04
};

// GLOBAL: LEGOBATMAN 0x00ac9ff0
static PLAYERITEMTYPESYS_s *PlayerItemTypeSys = 0;

// FUNCTION: LEGOBATMAN 0x005ed990
static void Unk005ed990(...) {}
PLAYERITEMTYPESYS_s *PlayerItemTypeSys_Load(char *file, nugscn_s *scene,
                                            variptr_u *buffer,
                                            variptr_u *buffer_end);

// GLOBAL: LEGOBATMAN 0x009629c4
extern i32 g_unk009629c4;
// GLOBAL: LEGOBATMAN 0x00aca554
extern AREADATA *ADataList;

// FUNCTION: LEGOBATMAN 0x005ed9a0
// Report function, compiled out. The dead store keeps the callers' calls: VC8
// drops calls to a function with no side effect at all.
void Unk_005ed9a0(char *fmt, ...) {
  if (0)
    *fmt = 0;
}
// GLOBAL: LEGOBATMAN 0x00aca8f8
extern i32 g_unk00aca8f8;

struct Unk5edb40Type {
  char pad0[0x30];
  u64 flags;
};
struct Unk5edb40Item {
  char pad0[8];
  Unk5edb40Type *type;
  char pad0c[0x24 - 0xc];
  u8 f24;
  u8 f25;
};

// GLOBAL: LEGOBATMAN 0x00962148
extern f32 g_playeritem_962148;

// FUNCTION: LEGOBATMAN 0x005edb00
static i32 Unk_005edb00(Unk5edb40Item *item) {
  if (g_playeritem_962148 > 0.0f && (item->type->flags & 1) != 0 &&
      (item->f25 & 1) == 0 && item->f24 == 0)
    return 1;
  return 0;
}

// Keeps Unk_005edb00 alive and static until its caller is in this file.
void Unk_InlineUser_005edb00(Unk5edb40Item **items, i32 *out) {
  out[0] = Unk_005edb00(items[0]);
  out[1] = Unk_005edb00(items[1]);
}

// FUNCTION: LEGOBATMAN 0x005edb40
static __declspec(noinline) i32 Unk_005edb40(Unk5edb40Item *item) {
  if (g_unk00aca8f8 != 0 &&
      ((item->f25 & 1) != 0 || (item->type->flags & 0x2020001) != 0))
    return 1;
  return 0;
}

struct Unk5edb70A {
  char pad0[0xf6];
  u16 f6;
};
struct Unk5edb70B {
  u32 flags;
  u32 f4;
};

// FUNCTION: LEGOBATMAN 0x005edb70
static __declspec(noinline) u32 PlayerItems_CombineFlags(Unk5edb70A *a,
                                                         Unk5edb70B *b) {
  u32 r = 0;
  if (a)
    r = a->f6;
  if (b && (b->flags & 0x100000))
    r |= b->f4;
  return r;
}

struct UnkItemSlot {
  i32 f0, f4, f8, fc, f10, flags;
};

// GLOBAL: LEGOBATMAN 0x00ac9ce8
extern UnkItemSlot g_unk00ac9ce8[32];

struct Unk5edc20World {
  char pad0[0x120];
  u32 f120;
  char pad124[0x5228 - 0x124];
  u32 f5228;
  char pad522c[4];
  char *f5230;
};
extern Unk5edc20World *WORLD;

struct Unk5edb90Id {
  u32 flags;
  u32 f4;
};
struct Unk5edb90Bits {
  u32 world : 10;
  u32 index : 10;
  u32 valid : 1;
};

// FUNCTION: LEGOBATMAN 0x005edb90
i32 FUN_005edb90(Unk5edb90Id *out, Unk5edc20World *world, char *item) {
  if (out) {
    memset(out, 0, 8);
    if (world == 0)
      world = WORLD;
    if (item && world && world->f5230) {
      ((Unk5edb90Bits *)out)->world = world->f120;
      ((Unk5edb90Bits *)out)->index = (item - world->f5230) / 0x12c;
      out->f4 = *(u16 *)(item + 0xaa);
      ((Unk5edb90Bits *)out)->valid = 1;
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005edc20
char *FUN_005edc20(Unk5edc20World *world, u32 *id) {
  if (world == 0) {
    world = WORLD;
    if (world == 0)
      return 0;
  }
  if (id != 0) {
    u32 v = *id;
    if ((v & 0x100000) && (v & 0x3ff) == world->f120 &&
        ((v >> 10) & 0x3ff) < world->f5228) {
      return world->f5230 + ((v >> 10) & 0x3ff) * 0x12c;
    }
  }
  return 0;
}

extern i32 g_unk00aca008;

// FUNCTION: LEGOBATMAN 0x005edc80
void FUN_005edc80() {
  memset(g_unk00ac9ce8, 0, 0x300);
  g_unk00aca008 = 0;
}

// FUNCTION: LEGOBATMAN 0x005edca0
UnkItemSlot *FUN_005edca0(void) {
  UnkItemSlot *s = g_unk00ac9ce8;
  i32 i = 0;
  i32 one = 1;
  do {
    if (!(s->flags & one)) {
      memset(s, 0, 0x18);
      *(i16 *)((char *)s + 0x12) = -1;
      return s;
    }
    i += one;
    s++;
  } while (i < 32);
  return 0;
}

struct UnkSrcView {
  u32 a;
  u32 b;
};
struct UnkDstView {
  char pad0[4];
  u32 f4;
  u32 f8;
  char pad1[8];
  u16 f14;
};

extern i32 g_unk00aca89c;
extern i32 HIGHGAMEOBJECT;
struct Unk639100Obj;
extern Unk639100Obj *g_unk00ab364c;
extern i32 g_unk00aca008;
extern char *Player[8];
extern "C" i32 DeletePlatinst(i32 index);

struct Unk005edce0Ent {
  u32 a;
  u32 b;
  u32 c;
  f32 d;
  u16 e;
  u16 id;
  u16 flags;
};

// FUNCTION: LEGOBATMAN 0x005edce0
void FUN_005edce0(void) {
  i32 i;
  if (g_unk00aca89c != 0) {
    g_unk00aca008 = 1;
    char *o = (char *)g_unk00ab364c;
    for (i = 0; i < HIGHGAMEOBJECT; i++) {
      if (*(u8 *)(o + 0x1fc) & 1) {
        u16 pi = *(u16 *)(o + 0xb54);
        if (pi != 0xffff) {
          DeletePlatinst((i16)pi);
          *(u16 *)(o + 0xb54) = 0xffff;
          *(u8 *)(o + 0xb57) = 0;
        }
      }
      o += 0x1648;
    }
  } else {
    g_unk00aca008 = 0;
  }
  Unk005edce0Ent *ents = &((Unk005edce0Ent *)g_unk00ac9ce8)[1];
  for (i32 k = 0; k < 8; k++, ents += 4) {
    {
      u16 f = ents[-1].flags;
      if ((f & 1) && !(f & 2)) {
        ents[-1].flags = f & 0xfffe;
      }
    }
    {
      u16 f = ents[0].flags;
      if ((f & 1) && !(f & 2)) {
        ents[0].flags = f & 0xfffe;
      }
    }
    {
      u16 f = ents[1].flags;
      if ((f & 1) && !(f & 2)) {
        ents[1].flags = f & 0xfffe;
      }
    }
    {
      u16 f = ents[2].flags;
      if ((f & 1) && !(f & 2)) {
        ents[2].flags = f & 0xfffe;
      }
    }
  }
  for (i = 0; i < 8; i++) {
    char *pl = Player[i];
    if (pl != 0 && (*(u32 *)(pl + 0x1fc) & 1) &&
        (*(u32 *)(pl + 0x1fc) & 0x1000)) {
      NULISTHDR *list = (NULISTHDR *)(pl + 0xb18);
      for (NULISTLNK *n = NuListGetHead(list); n != 0;
           n = NuListGetNext(list, n)) {
        u8 nf = *((u8 *)n + 0x25);
        if ((nf & 1) && !(nf & 2)) {
          continue;
        }
        Unk005edce0Ent *e = (Unk005edce0Ent *)FUN_005edca0();
        if (e == 0) {
          continue;
        }
        e->flags |= 1;
        e->a = *(u32 *)((u8 *)n + 8);
        e->b = *(u32 *)((u8 *)n + 0xc);
        e->c = *(u32 *)((u8 *)n + 0x10);
        e->id = *(i8 *)(pl + 0x24c);
        e->d = *(f32 *)((u8 *)n + 0x20);
        {
          u8 t = *((u8 *)n + 0x26);
          if (t == 2 || t == 3) {
            e->flags |= 4;
          }
        }
        if (*(void **)(pl + 0xb20) == (void *)n) {
          e->flags |= 8;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005edec0
void FUN_005edec0(UnkSrcView *src) {
  if (src && (src->a & 0x100000)) {
    UnkDstView *d = (UnkDstView *)FUN_005edca0();
    if (d) {
      d->f14 |= 1;
      d->f4 = src->a;
      d->f8 = src->b;
      d->f14 |= 2;
    }
  }
}

struct BTWorld_s;
extern i32 BoltType_FindIDByName(char *name, BTWorld_s *world);

struct Unk5edf00Type {
  char pad0[0x20];
  char name[0x10];
  u64 flags;
  char pad38[0xfb - 0x38];
  u8 id;
  char padFC[0x118 - 0xfc];
};

// FUNCTION: LEGOBATMAN 0x005edf00
void FUN_005edf00(BTWorld_s *world) {
  if (g_unk009629c4 != -1) {
    PLAYERITEMTYPESYS_s *area =
        *(PLAYERITEMTYPESYS_s **)((u8 *)&ADataList[g_unk009629c4] + 0xb0);
    if (area != 0) {
      Unk5edf00Type *t = (Unk5edf00Type *)area->types;
      for (i32 i = 0; i < area->count; i++, t++) {
        if ((t->flags & 1) != 0) {
          t->id = (u8)BoltType_FindIDByName(t->name, world);
        }
      }
    }
  }
  if (PlayerItemTypeSys != 0) {
    Unk5edf00Type *t = (Unk5edf00Type *)PlayerItemTypeSys->types;
    for (i32 i = 0; i < PlayerItemTypeSys->count; i++, t++) {
      if ((t->flags & 1) != 0) {
        t->id = (u8)BoltType_FindIDByName(t->name, world);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005ee0f0
i16 PlayerItemType_FindIXFromName(char *name) {
  if (g_unk009629c4 != -1) {
    PLAYERITEMTYPESYS_s *area =
        *(PLAYERITEMTYPESYS_s **)((u8 *)&ADataList[g_unk009629c4] + 0xb0);
    if (area != 0) {
      u8 *t = area->types;
      for (i16 i = 0; i < area->count; i++, t += 0x118) {
        if (NuStrICmp(name, (char *)t) == 0) {
          return t[0xfe];
        }
      }
    }
  }
  if (PlayerItemTypeSys != 0) {
    u8 *t = PlayerItemTypeSys->types;
    for (i16 i = 0; i < PlayerItemTypeSys->count; i++, t += 0x118) {
      if (NuStrICmp(name, (char *)t) == 0) {
        return t[0xfe];
      }
    }
  }
  return -1;
}

extern i32 NuSpecialCompare(void *a, void *b);

// FUNCTION: LEGOBATMAN 0x005edfb0
u8 *FUN_005edfb0(i32 level_object) {
  if (g_unk009629c4 != -1) {
    PLAYERITEMTYPESYS_s *area =
        *(PLAYERITEMTYPESYS_s **)((u8 *)&ADataList[g_unk009629c4] + 0xb0);
    if (area != 0) {
      u8 *t = area->types;
      for (i32 i = 0; i < area->count; i++, t += 0x118) {
        if (*(i16 *)(t + 0xc8) == level_object) {
          return t;
        }
      }
    }
  }
  if (PlayerItemTypeSys != 0) {
    u8 *t = PlayerItemTypeSys->types;
    for (i32 i = 0; i < PlayerItemTypeSys->count; i++, t += 0x118) {
      if (*(i16 *)(t + 0xc8) == level_object) {
        return t;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005ee030
u8 *PlayerItemType_FindFromSpecial(void *special) {
  if (special == 0) {
    return 0;
  }
  if (g_unk009629c4 != -1) {
    PLAYERITEMTYPESYS_s *area =
        *(PLAYERITEMTYPESYS_s **)((u8 *)&ADataList[g_unk009629c4] + 0xb0);
    if (area != 0) {
      u8 *t = area->types;
      for (i32 i = 0; i < area->count; i++, t += 0x118) {
        if (NuSpecialCompare(special, t + 0x100) != 0) {
          return t;
        }
      }
    }
  }
  if (PlayerItemTypeSys != 0) {
    u8 *t = PlayerItemTypeSys->types;
    for (i32 i = 0; i < PlayerItemTypeSys->count; i++, t += 0x118) {
      if (NuSpecialCompare(special, t + 0x100) != 0) {
        return t;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005ee1a0
__declspec(noinline) PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix) {
  if (ix < 0) {
    return 0;
  }
  PLAYERITEMTYPESYS_s *global = PlayerItemTypeSys;
  if (g_unk009629c4 != -1) {
    PLAYERITEMTYPESYS_s *area =
        *(PLAYERITEMTYPESYS_s **)((u8 *)&ADataList[g_unk009629c4] + 0xb0);
    if (area != 0) {
      i32 local = ix;
      if (global != 0) {
        local -= global->count;
      }
      if (local >= 0 && local < area->count) {
        return (PLAYERITEMTYPE_s *)(area->types + local * 0x118);
      }
    }
  }
  if (global != 0 && ix < global->count) {
    return (PLAYERITEMTYPE_s *)(global->types + ix * 0x118);
  }
  return 0;
}

struct Unk5ee210Loc {
  i16 id;
  u16 mask;
  f32 off0, off1, off2;
  i32 rot0, rot1, rot2;
  f32 scale;
  u8 flags;
  u8 pad21, pad22, pad23;
};
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
i16 DefinedLocators_FindIX(char *name);

static __forceinline void Unk5ee210Init(Unk5ee210Loc *l) {
  memset(l, 0, sizeof(*l));
  l->scale = 1.0f;
  l->id = -1;
}

// FUNCTION: LEGOBATMAN 0x005ee210
i16 PlayerItemTypeSys_ParseLocator(NUFPAR *par, PLAYERITEMTYPE_s *type,
                                   i32 mode) {
  Unk5ee210Loc local;
  Unk5ee210Loc *loc = &local;
  Unk5ee210Init(loc);
  if (NuFParGetLine(par) != 0) {
    do {
      if (NuFParGetWord(par) == 0)
        continue;
      if (NuStrICmp(par->word_buf, "}") == 0)
        break;
      if (NuStrICmp(par->word_buf, "locator") == 0) {
        if (NuFParGetWord(par) == 0)
          continue;
        i32 ix = DefinedLocators_FindIX(par->word_buf);
        if (ix < 0)
          continue;
        switch (mode) {
        case 0:
          loc = (Unk5ee210Loc *)((u8 *)type + 0x5c);
          if (loc->id == ix)
            goto set;
          break;
        case 1: {
          Unk5ee210Loc *a = (Unk5ee210Loc *)((u8 *)type + 0x80);
          Unk5ee210Loc *b = (Unk5ee210Loc *)((u8 *)type + 0xa4);
          loc = 0;
          for (i32 j = 0; j < 2; j++) {
            Unk5ee210Loc *s = (Unk5ee210Loc *)((u8 *)type + 0x80) + j;
            if (s->id == ix)
              loc = s;
          }
          if (loc != 0)
            goto set;
          i8 *cnt = (i8 *)type + 0xfd;
          if (*cnt >= 2)
            goto set;
          loc = (Unk5ee210Loc *)((u8 *)type + 0x80 + *cnt * 0x24);
          (*cnt)++;
          break;
        }
        default:
          goto set;
        }
        Unk5ee210Init(loc);
      set:
        loc->id = ix;
      } else if (NuStrICmp(par->word_buf, "maya_offset") == 0) {
        for (i32 i = 0; i < 3; i++) {
          f32 f = NuFParGetFloat(par) * 0.1f;
          (&loc->off0)[i] = f;
          if (f != 0.0f)
            loc->flags |= 1;
        }
        loc->off2 = -loc->off2;
      } else if (NuStrICmp(par->word_buf, "offset") == 0) {
        for (i32 i = 0; i < 3; i++) {
          f32 f = NuFParGetFloat(par);
          (&loc->off0)[i] = f;
          if (f != 0.0f)
            loc->flags |= 1;
        }
      } else if (NuStrICmp(par->word_buf, "maya_rot") == 0) {
        for (i32 i = 0; i < 3; i++) {
          (&loc->rot0)[i] = (i32)(NuFParGetInt(par) * 182.04444885253906);
          if ((&loc->rot0)[i] != 0)
            loc->flags |= 2;
        }
        loc->rot0 = -loc->rot0;
        loc->rot1 = -loc->rot1;
      } else if (NuStrICmp(par->word_buf, "rot") == 0) {
        for (i32 i = 0; i < 3; i++) {
          (&loc->rot0)[i] = (i32)(NuFParGetInt(par) * 182.04444885253906);
          if ((&loc->rot0)[i] != 0)
            loc->flags |= 2;
        }
      } else if (NuStrICmp(par->word_buf, "scale") == 0) {
        loc->scale = NuFParGetFloat(par);
      } else if (NuStrICmp(par->word_buf, "also_occupies") == 0) {
        if (NuFParGetWord(par) != 0) {
          i32 ix = DefinedLocators_FindIX(par->word_buf);
          if (ix < 0) {
            Unk_005ed9a0(par->word_buf);
          } else if (ix > 0x10) {
            Unk_005ed9a0(par->word_buf);
          } else {
            loc->mask |= (u16)(1 << ix);
          }
        }
      }
    } while (NuFParGetLine(par) != 0);
    if (loc->id != -1)
      loc->mask |= (u16)(1 << loc->id);
  }
  return loc->id;
}

// Same layout as PLAYERITEMTYPE_s below; this is the whole of it.
struct ItemTypeDef {
  char name[0x20];         // 0x00
  char bolt_type[0x10];    // 0x20
  u64 flags;               // 0x30
  f32 hold_time;           // 0x38
  f32 respawn_time;        // 0x3c
  f32 lifetime;            // 0x40
  nuvec_s special_offset;  // 0x44
  nuvec_s shoot_offset;    // 0x50
  Unk5ee210Loc hold;       // 0x5c
  Unk5ee210Loc putaway[2]; // 0x80
  i16 level_object;        // 0xc8
  i16 throw_action;
  i16 bash_action;
  i16 idle_action;
  i16 in_action;
  i16 out_action;
  i16 shoot_action;
  i16 shootback_action;
  i16 shootleft_action;
  i16 shootright_action;
  i16 run_action;
  i16 walk_action;
  i16 tiptoe_action;
  i16 jump_action;
  i16 land_action; // 0xe4
  i16 sfx_pickup;
  i16 sfx_putdown;
  i16 sfx_shoot;
  i16 sfx_smash;
  i16 sfx_update;
  i16 sfx_putaway;
  i16 sfx_takeout;
  i16 sfx_bash;     // 0xf4
  u16 plug_mask;    // 0xf6
  i16 terrain_id;   // 0xf8
  u8 max_ammo;      // 0xfa
  u8 bolt_id;       // 0xfb
  u8 rating;        // 0xfc
  i8 putaway_count; // 0xfd
  u8 index;         // 0xfe
  u8 padff;
  nuhspecial_s special; // 0x100
  i16 gdeb_kill[3];     // 0x10c
  i16 pdeb_kill[3];     // 0x112
};
struct ItemTypeDefs {
  ItemTypeDef *types;
  i32 count;
};

int NuFileOpen(char *path, int mode);
void NuFileClose(int file);
NUFPAR *NuFParOpen(int file_handle);
void NuFParClose(NUFPAR *parser);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
i32 ActionFromName(const char *name);
i32 PARTLookupType(char *name);
i32 LookupDebrisEffect(char *name);
i32 LevelObject_FindIndexFromName(char *name);
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 flag);
// GLOBAL: LEGOBATMAN 0x00a958ac
extern nugscn_s *g_unk00a958ac;

// FUNCTION: LEGOBATMAN 0x005ee5a0
PLAYERITEMTYPESYS_s *PlayerItemTypeSys_Load(char *file, nugscn_s *scene,
                                            variptr_u *buffer,
                                            variptr_u *buffer_end) {
  ItemTypeDefs *types = 0;
  i32 handle = NuFileOpen(file, 0);
  if (handle != 0) {
    i32 count = 0;
    NUFPAR *par = NuFParOpen(handle);
    if (par != 0) {
      while (NuFParGetLine(par) != 0) {
        if (NuFParGetWord(par) != 0 &&
            NuStrICmp("item_type", par->word_buf) == 0) {
          count++;
        }
      }
      NuFParClose(par);
      if (count != 0) {
        types = (ItemTypeDefs *)GameBufferAlloc(buffer, buffer_end,
                                                sizeof(ItemTypeDefs));
        if (types != 0) {
          types->types = (ItemTypeDef *)GameBufferAlloc(
              buffer, buffer_end, count * sizeof(ItemTypeDef));
          if (types->types != 0) {
            par = NuFParOpen(handle);
            if (par != 0) {
              i32 in_type = 0;
              while (NuFParGetLine(par) != 0) {
                if (NuFParGetWord(par) == 0) {
                  continue;
                }
                if (in_type != 0) {
                  if (NuStrICmp(par->word_buf, "}") == 0) {
                    if (NuStrLen(types->types[types->count].name) != 0) {
                      if (types->types[types->count].hold.id != -1) {
                        if (types->types[types->count].hold.id ==
                            DefinedLocators_FindIX("left_hand")) {
                          types->types[types->count].flags |= 0x400;
                        } else {
                          types->types[types->count].flags |= 0x800;
                        }
                      }
                      types->types[types->count].index = types->count;
                      if (PlayerItemTypeSys != 0) {
                        types->types[types->count].index +=
                            PlayerItemTypeSys->count;
                      }
                      types->count++;
                    }
                    in_type = 0;
                  } else if (NuStrICmp(par->word_buf, "obj") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      NuStrNCpy(types->types[types->count].name, par->word_buf,
                                0x20);
                      if (PlayerItemTypeSys != 0) {
                        ItemTypeDef *base =
                            (ItemTypeDef *)PlayerItemType_FindFromIx(
                                PlayerItemType_FindIXFromName(par->word_buf));
                        if (base != 0) {
                          types->types[types->count] = *base;
                        }
                      }
                      if (NuSpecialFind(scene,
                                        &types->types[types->count].special,
                                        par->word_buf, 1) == 0) {
                        NuSpecialFind(g_unk00a958ac,
                                      &types->types[types->count].special,
                                      "defaultitem", 1);
                      }
                      types->types[types->count].level_object =
                          LevelObject_FindIndexFromName(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "reference") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      if (PlayerItemTypeSys != 0) {
                        ItemTypeDef *base =
                            (ItemTypeDef *)PlayerItemType_FindFromIx(
                                PlayerItemType_FindIXFromName(par->word_buf));
                        if (base != 0) {
                          char name[0x20];
                          NuStrNCpy(name, types->types[types->count].name,
                                    0x20);
                          i16 level_object =
                              types->types[types->count].level_object;
                          nuhspecial_s special =
                              types->types[types->count].special;
                          types->types[types->count] = *base;
                          NuStrNCpy(types->types[types->count].name, name,
                                    0x20);
                          types->types[types->count].level_object =
                              level_object;
                          types->types[types->count].special = special;
                        }
                      }
                    }
                  } else if (NuStrICmp(par->word_buf, "maya_special_offset") ==
                             0) {
                    types->types[types->count].special_offset.x =
                        NuFParGetFloat(par) * 0.1f;
                    types->types[types->count].special_offset.y =
                        NuFParGetFloat(par) * 0.1f;
                    types->types[types->count].special_offset.z =
                        NuFParGetFloat(par) * -0.1f;
                  } else if (NuStrICmp(par->word_buf, "special_offset") == 0) {
                    types->types[types->count].special_offset.x =
                        NuFParGetFloat(par);
                    types->types[types->count].special_offset.y =
                        NuFParGetFloat(par);
                    types->types[types->count].special_offset.z =
                        NuFParGetFloat(par);
                  } else if (NuStrICmp(par->word_buf, "maya_shoot_offset") ==
                             0) {
                    types->types[types->count].shoot_offset.x =
                        NuFParGetFloat(par) * 0.1f;
                    types->types[types->count].shoot_offset.y =
                        NuFParGetFloat(par) * 0.1f;
                    types->types[types->count].shoot_offset.z =
                        NuFParGetFloat(par) * -0.1f;
                  } else if (NuStrICmp(par->word_buf, "shoot_offset") == 0) {
                    types->types[types->count].shoot_offset.x =
                        NuFParGetFloat(par);
                    types->types[types->count].shoot_offset.y =
                        NuFParGetFloat(par);
                    types->types[types->count].shoot_offset.z =
                        NuFParGetFloat(par);
                  } else if (NuStrICmp(par->word_buf, "max_ammo") == 0) {
                    types->types[types->count].max_ammo = NuFParGetInt(par);
                  } else if (NuStrICmp(par->word_buf, "rating") == 0) {
                    types->types[types->count].rating = NuFParGetInt(par);
                  } else if (NuStrICmp(par->word_buf, "hold_time") == 0) {
                    types->types[types->count].hold_time = NuFParGetFloat(par);
                  } else if (NuStrICmp(par->word_buf, "respawn_time") == 0) {
                    types->types[types->count].respawn_time =
                        NuFParGetFloat(par);
                  } else if (NuStrICmp(par->word_buf, "lifetime") == 0) {
                    types->types[types->count].lifetime = NuFParGetFloat(par);
                  } else if (NuStrICmp(par->word_buf, "throw_action") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types[types->count].throw_action =
                          ActionFromName(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "bash_action") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types[types->count].bash_action =
                          ActionFromName(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "idle_action") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types[types->count].idle_action =
                          ActionFromName(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "in_action") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types[types->count].in_action =
                          ActionFromName(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "out_action") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types[types->count].out_action =
                          ActionFromName(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "shoot_action") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types[types->count].shoot_action =
                          ActionFromName(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "shootback_action") ==
                             0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types[types->count].shootback_action =
                          ActionFromName(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "shootleft_action") ==
                             0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types[types->count].shootleft_action =
                          ActionFromName(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "shootright_action") ==
                             0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types[types->count].shootright_action =
                          ActionFromName(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "run_action") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types[types->count].run_action =
                          ActionFromName(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "walk_action") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types[types->count].walk_action =
                          ActionFromName(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "tiptoe_action") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types[types->count].tiptoe_action =
                          ActionFromName(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "jump_action") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types[types->count].jump_action =
                          ActionFromName(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "land_action") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types[types->count].land_action =
                          ActionFromName(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "bolttype") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      NuStrNCpy(types->types[types->count].bolt_type,
                                par->word_buf, 0x10);
                    }
                  } else if (NuStrICmp(par->word_buf, "plug_id") == 0) {
                    u32 id = NuFParGetInt(par);
                    if (id >= 1 && id <= 16) {
                      types->types[types->count].plug_mask |= 1 << (id - 1);
                    }
                  } else if (NuStrICmp(par->word_buf, "terrain_id") == 0) {
                    types->types[types->count].terrain_id = NuFParGetInt(par);
                  } else if (NuStrICmp(par->word_buf, "gdeb_kill") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      for (i32 i = 0; i < 3; i++) {
                        if (types->types[types->count].gdeb_kill[i] == -1) {
                          types->types[types->count].gdeb_kill[i] =
                              LookupDebrisEffect(par->word_buf);
                          break;
                        }
                      }
                    }
                  } else if (NuStrICmp(par->word_buf, "pdeb_kill") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      for (i32 i = 0; i < 3; i++) {
                        if (types->types[types->count].pdeb_kill[i] == -1) {
                          types->types[types->count].pdeb_kill[i] =
                              PARTLookupType(par->word_buf);
                          break;
                        }
                      }
                    }
                  } else if (NuStrICmp(par->word_buf, "sfx_pickup") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types[types->count].sfx_pickup =
                          GetSfxId(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "sfx_putdown") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types[types->count].sfx_putdown =
                          GetSfxId(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "sfx_shoot") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types[types->count].sfx_shoot =
                          GetSfxId(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "sfx_smash") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types[types->count].sfx_smash =
                          GetSfxId(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "sfx_update") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types[types->count].sfx_update =
                          GetSfxId(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "sfx_putaway") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types[types->count].sfx_putaway =
                          GetSfxId(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "sfx_takeout") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types[types->count].sfx_takeout =
                          GetSfxId(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "sfx_bash") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types[types->count].sfx_bash =
                          GetSfxId(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "gun") == 0) {
                    types->types[types->count].flags |= 0x1;
                  } else if (NuStrICmp(par->word_buf, "bash") == 0) {
                    types->types[types->count].flags |= 0x4;
                  } else if (NuStrICmp(par->word_buf, "throw") == 0) {
                    types->types[types->count].flags |= 0x2;
                  } else if (NuStrICmp(par->word_buf, "smash") == 0) {
                    types->types[types->count].flags |= 0x8;
                  } else if (NuStrICmp(par->word_buf, "dig") == 0) {
                    types->types[types->count].flags |= 0x10;
                  } else if (NuStrICmp(par->word_buf, "mechanic") == 0) {
                    types->types[types->count].flags |= 0x20;
                  } else if (NuStrICmp(par->word_buf, "paddle") == 0) {
                    types->types[types->count].flags |= 0x40;
                  } else if (NuStrICmp(par->word_buf, "banana") == 0) {
                    types->types[types->count].flags |= 0x100;
                  } else if (NuStrICmp(par->word_buf, "torch") == 0) {
                    types->types[types->count].flags |= 0x80;
                  } else if (NuStrICmp(par->word_buf, "crank_handle") == 0) {
                    types->types[types->count].flags |= 0x200;
                  } else if (NuStrICmp(par->word_buf, "explode") == 0) {
                    types->types[types->count].flags |= 0x1000;
                  } else if (NuStrICmp(par->word_buf, "damage") == 0) {
                    types->types[types->count].flags |= 0x2000;
                  } else if (NuStrICmp(par->word_buf, "cannot_be_put_away") ==
                             0) {
                    types->types[types->count].flags |= 0x4000;
                  } else if (NuStrICmp(par->word_buf, "hide_inside") == 0) {
                    types->types[types->count].flags |= 0x8000;
                  } else if (NuStrICmp(par->word_buf, "metal") == 0) {
                    types->types[types->count].flags |= 0x10000;
                  } else if (NuStrICmp(par->word_buf, "spear") == 0) {
                    types->types[types->count].flags |= 0x20000;
                  } else if (NuStrICmp(par->word_buf, "machinegun") == 0) {
                    types->types[types->count].flags |= 0x40001;
                  } else if (NuStrICmp(par->word_buf, "book") == 0) {
                    types->types[types->count].flags |= 0x100000;
                  } else if (NuStrICmp(par->word_buf, "supercarry") == 0) {
                    types->types[types->count].flags |= 0x80000;
                  } else if (NuStrICmp(par->word_buf, "whip") == 0) {
                    types->types[types->count].flags |= 0x200000;
                  } else if (NuStrICmp(par->word_buf, "no_bounce") == 0) {
                    types->types[types->count].flags |= 0x400000;
                  } else if (NuStrICmp(par->word_buf, "can_destroy_shiny") ==
                             0) {
                    types->types[types->count].flags |= 0x800000;
                  } else if (NuStrICmp(par->word_buf, "throw_cant_stun") == 0) {
                    types->types[types->count].flags |= 0x1000000;
                  } else if (NuStrICmp(par->word_buf, "sword") == 0) {
                    types->types[types->count].flags |= 0x2000000;
                  } else if (NuStrICmp(par->word_buf, "can_pickup_thrown") ==
                             0) {
                    types->types[types->count].flags |= 0x4000000;
                  } else if (NuStrICmp(par->word_buf,
                                       "can_throw_with_attack_button") == 0) {
                    types->types[types->count].flags |= 0x8000000;
                  } else if (NuStrICmp(par->word_buf, "ai_can_throw") == 0) {
                    types->types[types->count].flags |= 0x10000002;
                  } else if (NuStrICmp(par->word_buf, "dont_drop_when_die") ==
                             0) {
                    types->types[types->count].flags |= 0x20000000;
                  } else if (NuStrICmp(par->word_buf,
                                       "cannot_snatch_off_opponent") == 0) {
                    types->types[types->count].flags |= 0x8000000000ull;
                  } else if (NuStrICmp(par->word_buf, "cannot_whip_grab") ==
                             0) {
                    types->types[types->count].flags |= 0x40000000;
                  } else if (NuStrICmp(par->word_buf, "explode_on_impact") ==
                             0) {
                    types->types[types->count].flags |= 0x80000000;
                  } else if (NuStrICmp(par->word_buf, "combo") == 0) {
                    types->types[types->count].flags |= 0x100000000ull;
                  } else if (NuStrICmp(par->word_buf, "target_auto_collects") ==
                             0) {
                    types->types[types->count].flags |= 0x200000000ull;
                  } else if (NuStrICmp(par->word_buf, "can_shoot_and_run") ==
                             0) {
                    types->types[types->count].flags |= 0x400000000ull;
                  } else if (NuStrICmp(par->word_buf, "pickup_glow") == 0) {
                    types->types[types->count].flags |= 0x800000000ull;
                  } else if (NuStrICmp(par->word_buf, "pickup_show") == 0) {
                    types->types[types->count].flags |= 0x1000000000ull;
                  } else if (NuStrICmp(par->word_buf, "party_cant_use") == 0) {
                    types->types[types->count].flags |= 0x2000000000ull;
                  } else if (NuStrICmp(par->word_buf, "wrong_grail") == 0) {
                    types->types[types->count].flags |= 0x4000000000ull;
                  } else if (NuStrICmp(par->word_buf, "can_shoot_shiny") == 0) {
                    types->types[types->count].flags |= 0x10000000000ull;
                  } else if (NuStrICmp(par->word_buf,
                                       "pushbackactiveplayers") == 0) {
                    types->types[types->count].flags |= 0x20000000000ull;
                  } else if (NuStrICmp(par->word_buf, "hold_locator") == 0) {
                    PlayerItemTypeSys_ParseLocator(
                        par, (PLAYERITEMTYPE_s *)&types->types[types->count],
                        0);
                  } else if (NuStrICmp(par->word_buf, "putaway_locator") == 0) {
                    if (types->types[types->count].putaway_count < 2) {
                      PlayerItemTypeSys_ParseLocator(
                          par, (PLAYERITEMTYPE_s *)&types->types[types->count],
                          1);
                    } else {
                      PlayerItemTypeSys_ParseLocator(par, 0, 2);
                    }
                  }
                } else if (NuStrICmp(par->word_buf, "item_type") == 0) {
                  in_type = 1;
                  memset(&types->types[types->count], 0, sizeof(ItemTypeDef));
                  types->types[types->count].throw_action = -1;
                  types->types[types->count].bash_action = -1;
                  types->types[types->count].idle_action = -1;
                  types->types[types->count].in_action = -1;
                  types->types[types->count].out_action = -1;
                  types->types[types->count].shoot_action = -1;
                  types->types[types->count].shootback_action = -1;
                  types->types[types->count].shootleft_action = -1;
                  types->types[types->count].shootright_action = -1;
                  types->types[types->count].run_action = -1;
                  types->types[types->count].walk_action = -1;
                  types->types[types->count].tiptoe_action = -1;
                  types->types[types->count].jump_action = -1;
                  types->types[types->count].land_action = -1;
                  types->types[types->count].hold_time = 5.0f;
                  types->types[types->count].respawn_time = 10.0f;
                  for (i32 i = 0; i < 3; i++) {
                    types->types[types->count].gdeb_kill[i] = -1;
                    types->types[types->count].pdeb_kill[i] = -1;
                  }
                  types->types[types->count].sfx_pickup = -1;
                  types->types[types->count].sfx_putdown = -1;
                  types->types[types->count].sfx_shoot = -1;
                  types->types[types->count].sfx_smash = -1;
                  types->types[types->count].sfx_update = -1;
                  types->types[types->count].sfx_putaway = -1;
                  types->types[types->count].sfx_takeout = -1;
                  types->types[types->count].sfx_bash = -1;
                  types->types[types->count].terrain_id = -1;
                  types->types[types->count].hold.id = -1;
                  for (i32 j = 0; j < 2; j++) {
                    types->types[types->count].putaway[j].id = -1;
                  }
                }
              }
              NuFParClose(par);
            }
          }
        }
      }
    }
    NuFileClose(handle);
  }
  return (PLAYERITEMTYPESYS_s *)types;
}

// FUNCTION: LEGOBATMAN 0x005f0250
void PlayerItemTypeSys_LoadGlobal(char *file, nugscn_s *scene,
                                  variptr_u *buffer, variptr_u *buffer_end) {
  if (PlayerItemTypeSys != 0)
    Unk005ed990(file);
  PlayerItemTypeSys = PlayerItemTypeSys_Load(file, scene, buffer, buffer_end);
}

struct Unk5f06a0View {
  char pad0[0x238];
  i32 field238;
};

void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);

// PlayerItemType_FindFromIx, inlined at the loop tail only.
static __forceinline PLAYERITEMTYPE_s *Unk_FindFromIxInline(i32 ix) {
  if (ix < 0) {
    return 0;
  }
  PLAYERITEMTYPESYS_s *global = PlayerItemTypeSys;
  if (g_unk009629c4 != -1) {
    PLAYERITEMTYPESYS_s *area =
        *(PLAYERITEMTYPESYS_s **)((u8 *)&ADataList[g_unk009629c4] + 0xb0);
    if (area != 0) {
      i32 local = ix;
      if (global != 0) {
        local -= global->count;
      }
      if (local >= 0 && local < area->count) {
        return (PLAYERITEMTYPE_s *)(area->types + local * 0x118);
      }
    }
  }
  if (global != 0 && ix < global->count) {
    return (PLAYERITEMTYPE_s *)(global->types + ix * 0x118);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005f0290
void FUN_005f0290(i32 unused, i32 *ids, i32 *count, i32 maximum) {
  i32 ix = 0;
  PLAYERITEMTYPE_s *t = PlayerItemType_FindFromIx(0);
  while (t != 0) {
    u16 *s = (u16 *)t;
    if (s[0xe6 / 2] != 0xffff)
      AddLevelSfxFromId((i16)s[0xe6 / 2], ids, count, maximum);
    if (s[0xe8 / 2] != 0xffff)
      AddLevelSfxFromId((i16)s[0xe8 / 2], ids, count, maximum);
    if (s[0xea / 2] != 0xffff)
      AddLevelSfxFromId((i16)s[0xea / 2], ids, count, maximum);
    if (s[0xec / 2] != 0xffff)
      AddLevelSfxFromId((i16)s[0xec / 2], ids, count, maximum);
    if (s[0xee / 2] != 0xffff)
      AddLevelSfxFromId((i16)s[0xee / 2], ids, count, maximum);
    if (s[0xf0 / 2] != 0xffff)
      AddLevelSfxFromId((i16)s[0xf0 / 2], ids, count, maximum);
    if (s[0xf2 / 2] != 0xffff)
      AddLevelSfxFromId((i16)s[0xf2 / 2], ids, count, maximum);
    if (s[0xf4 / 2] != 0xffff)
      AddLevelSfxFromId((i16)s[0xf4 / 2], ids, count, maximum);
    ix++;
    t = Unk_FindFromIxInline(ix);
  }
}

// FUNCTION: LEGOBATMAN 0x005f0480
void PlayerItem_ReleaseBlowup(u32 *id, u32 flag) {
  if (id != 0) {
    char *p = FUN_005edc20(WORLD, id);
    if (p != 0) {
      u16 v = *(u16 *)(p + 0x122);
      if (v & 0x20) {
        *(u16 *)(p + 0x122) = v ^ (((flag << 5) ^ v) & 0x20);
      }
      *(u32 *)(p + 0xa0) &= 0xdfffffff;
      memset(id, 0, 8);
    }
  }
}

extern f32 FRAMETIME;
extern i32 g_unk00aca8f8;
extern f32 g_unk00ac9fe8;
extern i32 g_unk00ac9fec;

// FUNCTION: LEGOBATMAN 0x005f0420
void FUN_005f0420(void) {
  g_unk00ac9fec = 0;
  if (g_unk00aca8f8 != 0) {
    g_unk00ac9fe8 = 1.0f;
    return;
  }
  f32 z = 0.0f;
  if (g_unk00ac9fe8 > z) {
    g_unk00ac9fe8 = g_unk00ac9fe8 - FRAMETIME;
    if (g_unk00ac9fe8 < z) {
      g_unk00ac9fe8 = z;
      g_unk00ac9fec = 1;
    }
  }
}

struct Unk5f04d0Inner {
  u8 pad0[0x30];
  i32 f30;
  u8 pad34[0xe8 - 0x34];
  u16 fe8;
};
struct Unk5f04d0Obj {
  u8 pad0[0xcc];
  i32 fcc;
  u8 pad0d0[0x104 - 0xd0];
  i32 f104;
  u8 pad108[0x1ac - 0x108];
  i32 f1ac;
  u8 pad1b0[0x20c - 0x1b0];
  u16 f20c;
  u8 pad20e[0x220 - 0x20e];
  i32 f220;
  u8 pad224[0x230 - 0x224];
  i32 f230;
  i32 f234;
  i32 f238;
  u8 pad23c[0x244 - 0x23c];
  Unk5f04d0Inner *f244;
};

extern i32 (*g_unk00ac9ff4)(Unk5f04d0Obj *, i32);
extern const f64 g_unk008513a0;
extern "C" void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags,
                                      i32 b);
extern "C" void PartRandomizeSeedsUnk(char *p);
extern "C" i32 FUN_005ae160(void);
static f32 NuFabs(f32 f);
extern "C" i32 Unk_ObjAction00402685(void *a, i32 b, i32 c, i32 d, i32 e,
                                     i32 f);
extern "C" NUANG NuAngSub(NUANG a, NUANG b);
extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

// FUNCTION: LEGOBATMAN 0x005f04d0
i32 FUN_005f04d0(Unk5f04d0Obj *p, i32 v) {
  if (p->f238 == v)
    return 1;
  u64 flags = *(u64 *)((u8 *)p->f244 + 0x30);
  if (flags & 0x80000000) {
    if (g_unk00ac9ff4) {
      g_unk00ac9ff4(p, 0);
    }
    return 1;
  }
  if ((flags & 0x8000) || (flags & 0x100) ||
      Unk_ObjAction00402685(*(void **)((u8 *)p + 0xd4), v,
                            *(u16 *)((u8 *)p + 0x214),
                            *(i32 *)((u8 *)p + 0x228), 0, 1) != 2 ||
      (*(u64 *)((u8 *)p->f244 + 0x30) & 0x2020000) == 0) {
    if (p->f244->fe8 != 0xffff) {
      GameAudio_PlaySfxById((i16)p->f244->fe8, (nuvec_s *)((u8 *)p + 0x30), 0,
                            0);
    }
    if ((*(u64 *)((u8 *)p->f244 + 0x30) & 0x2020000) == 0) {
      *(u32 *)((u8 *)p + 0x10c) |= 0x80;
      PartRandomizeSeedsUnk((char *)p);
    }
    NUANG ang = NuAngSub(0xa000, qrand() / 4);
    NuVecRotateY((nuvec_s *)((u8 *)p + 0x80), (nuvec_s *)((u8 *)p + 0x80), ang);
    *(f32 *)((u8 *)p + 0x80) *= 0.25;
    *(i32 *)((u8 *)p + 0x1c0) = 0;
    *(f32 *)((u8 *)p + 0x88) *= 0.25;
    *(f32 *)((u8 *)p + 0x84) = NuFabs(*(f32 *)((u8 *)p + 0x84));
  }
  *(i32 *)((u8 *)p + 0x1b4) = 0;
  return 1;
}

struct Unk5f0650Data {
  char pad0[0x3c];
  f32 f3c;
};
struct Unk5f0650Obj {
  char pad0[0x100];
  f32 f100;
  char pad104[0x148 - 0x104];
  u32 f148;
  char pad14c[0x1c0 - 0x14c];
  i32 f1c0;
  char pad1c4[0x21a - 0x1c4];
  u8 f21a;
  char pad21b[0x23d - 0x21b];
  u8 f23d;
  char pad23e[0x244 - 0x23e];
  Unk5f0650Data *f244;
};

// FUNCTION: LEGOBATMAN 0x005f0650
void FUN_005f0650(Unk5f0650Obj *obj) {
  Unk5f0650Data *d = obj->f244;
  if (d != 0) {
    obj->f23d = 0;
    if (d->f3c != 0.0f) {
      if ((obj->f21a & 0x10) != 0)
        obj->f100 = d->f3c;
      else
        obj->f100 = 1.0f;
    } else {
      obj->f100 = 0.0f;
    }
    obj->f1c0 = 0;
  } else {
    obj->f148 &= ~1;
  }
}

// FUNCTION: LEGOBATMAN 0x005f06a0
__declspec(noinline) void SetUnk5f06a0Field238(Unk5f06a0View *p, i32 v) {
  if (p != 0)
    p->field238 = v;
}

extern const f32 g_unk00851af4;
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);

struct Unk5f06c0Data {
  char pad0[0x30];
  u64 flags;
  char pad38[0xe8 - 0x38];
  i16 sfx;
};
struct Unk5f06c0Obj {
  char pad0[0x30];
  nuvec_s f30;
  char pad3c[0x80 - 0x3c];
  nuvec_s vel;
  char pad8c[0x244 - 0x8c];
  Unk5f06c0Data *f244;
};

// FUNCTION: LEGOBATMAN 0x005f06c0
void FUN_005f06c0(Unk5f06c0Obj *obj) {
  Unk5f06c0Data *d = obj->f244;
  if ((d->flags & 0x2000000) != 0)
    NuVecScale(&obj->vel, &obj->vel, g_unk00851af4);
  if (d->sfx != -1)
    GameAudio_PlaySfxById(d->sfx, &obj->f30, 0, 0);
}

struct Unk5f10c0Inner {
  char pad0[0xfb];
  signed char f_fb;
};
struct Unk5f10c0Mid {
  char pad0[8];
  Unk5f10c0Inner *inner;
};
struct Unk5f10c0View {
  char pad0[0xb20];
  Unk5f10c0Mid *mid;
};

struct Unk5f0f60Slot {
  char pad0[0x82];
  u16 f82;
  char pad84[0x24 - 4];
};
struct Unk5f0f60Inner {
  char pad0[0x82];
  Unk5f0f60Slot slots_[1];
};
struct Unk5f0f60Ptr {
  char pad0[2];
  u16 f2;
};
struct Unk5f0f60Node {
  NULISTLNK link;
  char pad8[0x14 - 8];
  Unk5f0f60Ptr *p14;
  char pad18[0x26 - 0x18];
  u8 b26;
};
struct Unk5f0f60Cnt {
  char pad0[0xfd];
  signed char b_fd;
};
struct Unk5f0f60Item {
  char pad0[8];
  Unk5f0f60Cnt *p8;
};

void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuMtxSetRotationX(numtx_s *m, i32 a);
void NuMtxRotateY(numtx_s *m, i32 a);
void NuMtxPreRotateY(numtx_s *m, i32 a);
extern f32 FRAMETIME;

struct Unk5f0720 {
  char pad0[0x30];
  nuvec_s pos;
  char pad1[0x80 - 0x3c];
  nuvec_s vel;
  char pad2[0xe8 - 0x8c];
  f32 f_e8;
  char pad3[0x140 - 0xec];
  u16 ang;
  char pad4[0x23d - 0x142];
  u8 flag;
};

// FUNCTION: LEGOBATMAN 0x005f0720
void FUN_005f0720(Unk5f0720 *o, f32 dt) {
  nuvec_s p;
  p.x = o->pos.x;
  p.y = o->pos.y;
  p.z = o->pos.z;
  nuvec_s v;
  nuvec_s n;
  u16 a;
  u16 b;
  if (o->flag) {
    n.x = -o->vel.x;
    n.y = -o->vel.y;
    n.z = -o->vel.z;
    a = NuAtan2D(n.x, n.z);
    NuVecRotateY(&v, &n, -(i32)a);
    b = (u16)(NuAtan2D(-v.y, v.z) + 0x4000);
  } else {
    a = NuAtan2D(o->vel.x, o->vel.z);
    NuVecRotateY(&v, &o->vel, -(i32)a);
    b = (u16)(NuAtan2D(-v.y, v.z) + 0x4000);
  }
  NuMtxSetRotationX((numtx_s *)o, b);
  NuMtxRotateY((numtx_s *)o, a);
  o->ang += (u16)(i32)(FRAMETIME * 131072.0);
  NuMtxPreRotateY((numtx_s *)o, o->ang);
  o->pos.x = o->vel.x * dt + p.x;
  o->pos.y = o->vel.y * dt + p.y;
  o->pos.z = o->vel.z * dt + p.z;
  o->vel.y += dt * o->f_e8;
}

void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 a, i32 b, i32 damage,
                      GameObject_s *obj, i32 c);
i32 Plug_Plug(void *p, i32 a, i32 b);
// GLOBAL: LEGOBATMAN 0x00962154
extern f32 g_unk00962154;
// GLOBAL: LEGOBATMAN 0x00962158
extern f32 g_unk00962158;
// GLOBAL: LEGOBATMAN 0x0096215c
extern f32 g_unk0096215c;
// GLOBAL: LEGOBATMAN 0x00962160
extern u32 g_unk00962160;

struct Unk5f08a0Type {
  char pad0[0x30];
  u64 flags;
  char pad38[0xf6 - 0x38];
  u16 f6;
};
struct Unk5f08a0Obj {
  char pad0[0x30];
  nuvec_s pos;
  char pad3c[0x70 - 0x3c];
  nuvec_s prev;
  char pad7c[4];
  nuvec_s vel;
  char pad8c[0xbc - 0x8c];
  nuvec_s src;
  nuvec_s dst;
  i32 fd4;
  void *fd8;
  char pad_dc[0xfc - 0xdc];
  f32 fc;
  char pad100[0x140 - 0x100];
  u16 ang;
  char pad142[0x148 - 0x142];
  u32 f148;
  char pad14c[0x1b4 - 0x14c];
  void *f1b4;
  char pad1b8[0x230 - 0x1b8];
  u32 f230[2];
  char pad238[0x23c - 0x238];
  u8 kind;
  char pad23d[0x244 - 0x23d];
  Unk5f08a0Type *type;
};
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
static __inline f32 PlayerItems_Fdiv(f32 a, f32 b) {
  if (a == 0.0f || b == 0.0f)
    return 0.0f;
  return a / b;
}
static f32 NuSinApprox(i32 angle);

// FUNCTION: LEGOBATMAN 0x005f08a0
void FUN_005f08a0(Unk5f08a0Obj *o) {
  nuvec_s d;
  nuvec_s w;
  nuvec_s v;
  NuVecSub(&d, &o->src, &o->dst);
  f32 t = NuVecMag(&d) / g_unk00962158;
  if (o->fc > t) {
    if (o->type != 0) {
      if (o->kind == 3) {
        if (o->fd8 != 0) {
          u32 c = PlayerItems_CombineFlags((Unk5edb70A *)o->type,
                                           (Unk5edb70B *)o->f230);
          if (Plug_Plug(o->fd8, o->fd4, c) != 0) {
            FUN_005edec0((UnkSrcView *)o->f230);
            PlayerItem_ReleaseBlowup(o->f230, 0);
            o->f148 &= ~1;
          }
        }
      } else {
        if ((o->type->flags & 0x100) == 0) {
          if ((g_unk00962160 & (o->kind == 2)) == 0)
            goto done;
          if (o->fd8 == 0)
            goto done;
          GizmoBlowupBlowup((GIZMOBLOWUP_s *)o->fd8, 1, -1, 0, 0, 0);
        }
        o->f148 &= ~1;
        if (g_unk00ac9ff4)
          g_unk00ac9ff4((Unk5f04d0Obj *)o, 0);
      }
    }
  done:
    if ((o->type->flags & 0x2020000) != 0)
      o->f1b4 = (void *)FUN_005f0720;
    else
      o->f1b4 = 0;
    return;
  }
  f32 k = 1.0f - o->fc / t;
  f32 u = g_unk00962154 * t;
  NuVecScale(&w, &d, o->fc * g_unk00962158 / (t * g_unk00962158));
  w.y = NuSinApprox((i32)(k * 32768.0)) * u + w.y;
  if ((o->type->flags & 0x2020000) != 0) {
    u16 a = NuAtan2D(w.x, w.z);
    NuVecRotateY(&v, &w, -(i32)a);
    u16 b = (u16)(NuAtan2D(-v.y, v.z) + 0x4000);
    NuMtxSetRotationX((numtx_s *)o, b);
    NuMtxRotateY((numtx_s *)o, a);
    o->ang += (u16)(i32)(FRAMETIME * 131072.0);
    NuMtxPreRotateY((numtx_s *)o, o->ang);
  } else {
    NuMtxSetRotationX((numtx_s *)o, ((i32)(o->fc * g_unk0096215c) << 16) / 360);
  }
  o->pos.x = w.x + o->dst.x;
  o->pos.y = o->dst.y + w.y;
  o->pos.z = o->dst.z + w.z;
  o->vel.x = PlayerItems_Fdiv(o->pos.x - o->prev.x, FRAMETIME);
  o->vel.y = PlayerItems_Fdiv(o->pos.y - o->prev.y, FRAMETIME);
  o->vel.z = PlayerItems_Fdiv(o->pos.z - o->prev.z, FRAMETIME);
}
struct Unk5f0ec0Pad;
void NewBuzzFrames(Unk5f0ec0Pad *pad, i32 frames, i32 unused);
i32 GameAudio_GetPlrSfxBits(void *object_ptr);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

struct Unk5f0ec0Type {
  char pad0[0xe6];
  i16 sfx;
};
struct Unk5f0ec0Obj {
  char pad0[0x80];
  nuvec_s pos;
  char pad8c[0x112c - 0x8c];
  Unk5f0ec0Pad **pad;
};
struct nuhspecial_s;
struct MkdCam;
// GLOBAL: LEGOBATMAN 0x00ac9ffc
extern void (*g_unk00ac9ffc)(i32, void *, void *, f32);
// GLOBAL: LEGOBATMAN 0x009631cc
extern i32 g_unk009631cc;
// GLOBAL: LEGOBATMAN 0x00966734
extern f32 g_unk00966734[];
// GLOBAL: LEGOBATMAN 0x00a96020
extern f32 g_unk00a96020;
// GLOBAL: LEGOBATMAN 0x0095f624
extern MkdCam *GameCam;
// GLOBAL: LEGOBATMAN 0x00a361b0
extern u8 *Part;
i32 FUN_005f7d00(void *p);
void SetLevelLights(void *set, f32 scale);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
void NuMtxSetRotationZ(numtx_s *m, i32 a);
void NuMtxMulR(numtx_s *m, numtx_s *m0, numtx_s *m1);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
f32 NuFmod(f32 a, f32 b);
i32 FUN_0073c990(f32 v);

struct Unk5f0c80Type {
  char pad0[0x30];
  u64 flags;
};
struct Unk5f0c80Raw {
  u32 d[16];
};
struct Unk5f0c80Part {
  Unk5f0c80Raw mtx;
  f32 f30[3];
  char pad4c[0x148 - 0x4c];
  u32 f148;
  u32 f14c;
  nuhspecial_s *f150;
  char pad154[0x21a - 0x154];
  u8 f21a;
  char pad21b;
  f32 f21c;
  char pad220[0x244 - 0x220];
  Unk5f0c80Type *type;
};

// FUNCTION: LEGOBATMAN 0x005f0c80
i32 FUN_005f0c80(Unk5f0c80Part *p) {
  i32 r = FUN_005f7d00(p);
  if (r != 0) {
    if (g_unk00ac9ffc != 0)
      g_unk00ac9ffc(0, p, p->type, p->f21c);
    if ((p->f148 & 2) != 0 && (p->f21a & 4) != 0 && p->type != 0 &&
        (p->type->flags & 0x800000000ULL) != 0) {
      p->f148 &= ~0x200;
      if (p->f14c != 0) {
        u32 num = (u32)((u8 *)p - (u8 *)Part) / 0x250;
        Unk5f0c80Raw mraw = p->mtx;
        u32 idx = num & 3;
        numtx_s *m = (numtx_s *)&mraw;
        SetLevelLights(*(void **)((u8 *)WORLD + 0x2af4), g_unk00966734[idx]);
        if (NuSpecialDrawAt((nuhspecial_s *)&p->f150, m) != 0) {
          p->f148 |= 0x600;
          if ((p->type->flags & 0x1000000000ULL) != 0 && g_unk009631cc != -1 &&
              *(char *)(*(u8 **)((u8 *)WORLD + 0x2b04) + 0xe +
                        g_unk009631cc * 0x10) != 0) {
            f32 sign = (num & 1) ? 1.0f : -1.0f;
            NuMtxSetRotationZ(
                m, (i32)((f32)(i32)((idx << 14) -
                                    (u16)(NuFmod(g_unk00a96020, 15.0f) / 15.0 *
                                          65536.0)) *
                         sign));
            NuMtxMulR(m, m, (numtx_s *)((u8 *)GameCam + 0xb8));
            NuMtxTranslate(m, (nuvec_s *)((u8 *)p + 0x30));
            NuSpecialDrawAt((nuhspecial_s *)(*(u8 **)((u8 *)WORLD + 0x2b04) +
                                             g_unk009631cc * 0x10),
                            m);
          }
        }
        SetLevelLights(*(void **)((u8 *)WORLD + 0x2af4), 1.0f);
      }
      r = 0;
    }
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x005f0ec0
static void Unk_005f0ec0(Unk5f0ec0Obj *obj, Unk5f0ec0Type *type) {
  if (type == 0 || type->sfx == -1)
    GameAudio_PlaySfx(0x92, &obj->pos, GameAudio_GetPlrSfxBits(obj), 0);
  else
    GameAudio_PlaySfxById(type->sfx, &obj->pos, 0, 0);
  NewBuzzFrames(*obj->pad, 1, 0);
}

// FUNCTION: LEGOBATMAN 0x005f0f20
static void Unk_005f0f20(Unk5f0ec0Obj *obj) {
  GameAudio_PlaySfx(0x91, &obj->pos, GameAudio_GetPlrSfxBits(obj), 0);
  NewBuzzFrames(*obj->pad, 1, 0);
}

// Keeps Unk_005f0f20 alive and static until its caller is in this file.
void Unk_InlineUser_005f0f20(Unk5f0ec0Obj **objs) {
  Unk_005f0f20(objs[0]);
  Unk_005f0f20(objs[1]);
}

// FUNCTION: LEGOBATMAN 0x005f0f60
i32 FUN_005f0f60(u8 *obj, Unk5f0f60Item *item) {
  if (obj != 0 && item != 0) {
    for (i32 i = 0; i < item->p8->b_fd; i++) {
      NULISTHDR *list = (NULISTHDR *)(obj + 0xb18);
      Unk5f0f60Node *n;
      for (n = (Unk5f0f60Node *)NuListGetHead(list); n != 0;
           n = (Unk5f0f60Node *)NuListGetNext(list, &n->link)) {
        if (item != (Unk5f0f60Item *)n && (n->b26 == 0 || n->b26 == 1) &&
            n->p14 != 0 &&
            (n->p14->f2 & *(u16 *)((u8 *)item->p8 + i * 0x24 + 0x82)) != 0)
          break;
      }
      if (n == 0)
        return i;
    }
  }
  return -1;
}

struct Unk5f1000Type {
  char pad0[0x30];
  u64 flags;
};
struct Unk5f1000Node {
  NULISTLNK link;
  Unk5f1000Type *type; // 0x08
  char padc[0x26 - 0xc];
  u8 b26;
};
struct Unk5f1000Obj {
  char pad0[0xb18];
  NULISTHDR list; // 0xb18
  char padb20[0xb38 - 0xb20];
  u64 flags; // 0xb38
};

// FUNCTION: LEGOBATMAN 0x005f1000
NULISTLNK *FUN_005f1000(Unk5f1000Obj *obj, u64 required, u64 excluded,
                        i32 skip_held) {
  if (obj != 0 && (obj->flags & required) == required) {
    NULISTHDR *list = &obj->list;
    NULISTLNK *n = NuListGetHead(list);
    while (n != 0) {
      NULISTLNK *next = NuListGetNext(list, n);
      Unk5f1000Node *node = (Unk5f1000Node *)n;
      if (skip_held == 0 || (node->b26 != 0 && node->b26 != 1)) {
        u64 flags = node->type->flags;
        if ((flags & required) == required &&
            (excluded == 0 || (flags & excluded) != excluded)) {
          return n;
        }
      }
      n = next;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005f10c0
i32 GetUnk5f10c0(Unk5f10c0View *p) {
  if (p != 0 && p->mid != 0 && p->mid->inner != 0)
    return p->mid->inner->f_fb;
  return -1;
}

struct Unk5f10f0Inner {
  char pad0[0x30];
  __int64 f30;
};
struct Unk5f10f0Mid {
  char pad0[8];
  Unk5f10f0Inner *inner;
};
struct Unk5f10f0View {
  char pad0[0xb20];
  Unk5f10f0Mid *mid;
};

// FUNCTION: LEGOBATMAN 0x005f10f0
__int64 GetUnk5f10f0(Unk5f10f0View *p) {
  if (p != 0 && p->mid != 0 && p->mid->inner != 0)
    return p->mid->inner->f30;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005f1120
unsigned __int64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *object) {
  if (object != 0)
    return object->carried_item_flags;
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00962144
extern i32 g_unk00962144;

// GLOBAL: LEGOBATMAN 0x009604d0
extern i32 LEGOCONTEXT_WEAPONIN;

// GLOBAL: LEGOBATMAN 0x009604d4
extern i32 LEGOCONTEXT_WEAPONOUT;

struct GIZMOPICKUPSYS_s {
  GIZMOPICKUPTYPE_s *types; // 0x00
  u8 pad4[0xb - 4];
  signed char gizmo_type_id;  // 0x0b
  signed char alternate_type; // 0x0c
  u8 padd;
  signed char other_type; // 0x0e
};

struct WORLDINFO_s;
struct Unk_WorldInfo5220Entry;
typedef void (*Pk635620Fn)(WORLDINFO_s *, Unk_WorldInfo5220Entry *, i32,
                           GameObject_s *, i32);
// GLOBAL: LEGOBATMAN 0x00aca430
extern i32 g_unk00aca430;
void PlaySfx(char *name, nuvec_s *pos);
struct GAMEPAD_s;
i32 Techno_FindOperator(void *target, GAMEPAD_s **pad,
                        GameObject_s **operator_);

// GLOBAL: LEGOBATMAN 0x009652e4
extern GIZMOPICKUPSYS_s *GizmoPickupSys;

struct PLAYERITEMTYPE_s {
  u32 pad0[0x30 / 4];
  u64 flags; // 0x30
  u32 pad38[(0xf8 - 0x38) / 4];
  i16 wf8; // 0xf8
};

// Carried-item list nodes: the item's type at +8.

// FUNCTION: LEGOBATMAN 0x005f1140
i32 PlayerItems_DontPickUpItemType(GameObject_s *obj, PLAYERITEMTYPE_s *type) {
  if ((type->flags & 0x2000000000ull) != 0 && *((u8 *)obj + 0x24c) != 0xff)
    return 1;
  if ((type->flags & 0x81) != 0)
    return 0;
  if ((*(u64 *)((u8 *)obj + 0xb38) & type->flags) == type->flags) {
    NULISTHDR *list = (NULISTHDR *)((u8 *)obj + 0xb18);
    for (PLAYERITEM_s *node = (PLAYERITEM_s *)NuListGetHead(list); node != 0;
         node = (PLAYERITEM_s *)NuListGetNext(list, &node->link)) {
      if (node->type == type)
        return 1;
    }
  }
  return 0;
}

struct Unk005f1f50Inner {
  char pad0[0x30];
  u64 flags;
};
struct Unk005f1f50Mid {
  char pad0[8];
  Unk005f1f50Inner *inner;
};
struct Unk005f1f50Obj {
  char pad0[0x9db];
  i8 b9db;
  char pad9dc[0xb20 - 0x9dc];
  Unk005f1f50Mid *mid;
};
extern i32 g_unk00960584;

struct Unk5f1810View {
  char pad0[0xb50];
  u16 field;
};

// FUNCTION: LEGOBATMAN 0x005f11e0
void FUN_005f11e0(u8 *obj) {
  NULISTHDR *list = (NULISTHDR *)(obj + 0xb18);
  *(u64 *)(obj + 0xb40) = 0;
  for (u8 *node = (u8 *)NuListGetHead(list); node != 0;
       node = (u8 *)NuListGetNext(list, (NULISTLNK *)node)) {
    if (node[0x26] == 2) {
      *(u64 *)(obj + 0xb40) |= *(u64 *)(*(u8 **)(node + 8) + 0x30);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005f1240
__int64 PlayerItems_GetField64(char *p) {
  if (p)
    return *(__int64 *)(p + 0xb40);
  return 0;
}

struct Unk5f1330Mid {
  int pad0[2];
  int f8;
};
struct Unk5f1330Obj {
  char pad0[0xb20];
  Unk5f1330Mid *mid;
};

// FUNCTION: LEGOBATMAN 0x005f1260
PLAYERITEM_s *FUN_005f1260(GameObject_s *obj, u64 mask) {
  NULISTHDR *list = (NULISTHDR *)((u8 *)obj + 0xb18);
  for (PLAYERITEM_s *node = (PLAYERITEM_s *)NuListGetHead(list); node != 0;
       node = (PLAYERITEM_s *)NuListGetNext(list, &node->link)) {
    if (*((u8 *)node + 0x26) == 2 && (node->type->flags & mask) == mask)
      return node;
  }
  return 0;
}

struct Unk5f12c0Type {
  char pad0[0x30];
  u64 flags;
  char pad38[0xfc - 0x38];
  i8 fc;
};
struct Unk5f12c0Node {
  NULISTLNK link;
  Unk5f12c0Type *type;
};

// FUNCTION: LEGOBATMAN 0x005f12c0
i32 FUN_005f12c0(u8 *obj, i32 mask) {
  i32 best = 0;
  NULISTHDR *list = (NULISTHDR *)(obj + 0xb18);
  for (Unk5f12c0Node *node = (Unk5f12c0Node *)NuListGetHead(list); node != 0;
       node = (Unk5f12c0Node *)NuListGetNext(list, &node->link)) {
    Unk5f12c0Type *t = node->type;
    if ((t->flags & (i64)mask) == (i64)mask && t->fc > best)
      best = t->fc;
  }
  return best;
}

// FUNCTION: LEGOBATMAN 0x005f1330
Unk5f1330Mid *PlayerItems_CurrentItem(Unk5f1330Obj *p) {
  if (p) {
    Unk5f1330Mid *m = p->mid;
    if (m && m->f8 != 0)
      return m;
  }
  return 0;
}

struct Unk5f1350Data {
  char pad0[0xc8];
  i16 sc8;
};
struct Unk5f1350Item {
  char pad0[8];
  Unk5f1350Data *data;
};
struct Unk5f1350Obj {
  char pad0[0xb20];
  Unk5f1350Item *item;
};

// FUNCTION: LEGOBATMAN 0x005f1350
i16 FUN_005f1350(Unk5f1350Obj *obj) {
  if (obj != 0 && obj->item != 0 && obj->item->data != 0)
    return obj->item->data->sc8;
  return -1;
}

struct Unk5f1480Inner {
  char pad0[8];
  struct Unk5f1480Flags *p8;
  char pad0c[0x24 - 0xc];
  u8 b24;
};
struct Unk5f1480Flags {
  char pad0[0x30];
  u64 f30;
};
struct Unk5f1480Obj {
  char pad0[0xb20];
  Unk5f1480Inner *inner;
};

struct Unk5f13d0Item {
  char pad0[0x30];
  u64 f30;
  char pad38[0xf6 - 0x38];
  u16 sf6;
};
struct Unk5f13d0Ext {
  u32 flags;
  u32 val;
};
struct Unk5f13d0Node {
  char pad0[8];
  Unk5f13d0Item *item;
  Unk5f13d0Ext ext;
};
struct Unk5f13d0Obj {
  char pad0[0xb18];
  NULISTHDR list;
  char pad_list[0xb38 - 0xb18 - sizeof(NULISTHDR)];
  u64 f38;
  char pad40[0xb50 - 0xb40];
  u16 s50;
  u16 s52;
};

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);

// FUNCTION: LEGOBATMAN 0x005f1380
void FUN_005f1380(char *o) {
  if (o != 0) {
    memset(o, 0, 0x138);
    NULISTHDR *l = (NULISTHDR *)(o + 0xf0);
    char *n = o;
    for (int i = 6; i != 0; i--) {
      NuListAppend(l, (NULISTLNK *)n);
      n += 0x28;
    }
    *(u16 *)(o + 0x134) = 0xffff;
  }
}

// FUNCTION: LEGOBATMAN 0x005f13d0
void FUN_005f13d0(Unk5f13d0Obj *o) {
  if (o != 0) {
    o->f38 = 0;
    o->s50 = 0;
    for (Unk5f13d0Node *n = (Unk5f13d0Node *)NuListGetHead(&o->list); n != 0;
         n = (Unk5f13d0Node *)NuListGetNext(&o->list, (NULISTLNK *)n)) {
      o->f38 |= n->item->f30;
      u32 v = 0;
      Unk5f13d0Ext *e = &n->ext;
      if (n->item != 0) {
        v = n->item->sf6;
      }
      if (e != 0 && (e->flags & 0x100000) != 0) {
        v |= e->val;
      }
      o->s50 |= (u16)v;
      if ((n->item->f30 & 2) != 0) {
        o->s52 |= (u16)v;
      }
    }
    FUN_005f11e0((u8 *)o);
  }
}

// FUNCTION: LEGOBATMAN 0x005f1480
i32 FUN_005f1480(Unk5f1480Obj *o) {
  if (o != 0 && o->inner != 0 && o->inner->p8 != 0 &&
      (o->inner->p8->f30 & 1) != 0) {
    return o->inner->b24 > 0;
  }
  return 0;
}

f32 NuVecXZDist(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x005f14c0
i32 FUN_005f14c0(nuvec_s *a, nuvec_s *b, nuvec_s *out) {
  if (a == NULL || b == NULL || out == NULL) {
    return 0;
  }
  nuvec_s d;
  f32 dist = NuVecXZDist(b, a, &d);
  if (dist > 0.01f) {
    d.y = b->y - a->y;
    out->x = d.x * 1.5 / dist;
    out->z = d.z * 1.5 / dist;
    f32 t = dist / 1.5;
    out->y = (d.y * 2.0 + 5.0 * t * t) / (t * 2.0);
    return 1;
  }
  return 0;
}

struct Sub2400 {
  char pad0[0x208];
  i8 f208;
};
struct Sub54 {
  char pad0[0x24];
  Sub2400 *f24;
};
struct Sub50 {
  char pad0[0x14];
  i32 f14[1];
};
struct Src005f1580 {
  char pad0[0x50];
  Sub50 *f50;
  Sub54 *f54;
  char pad1[0x80 - 0x58];
  nuvec_s f80;
  char pad2[0xbc8 - 0x8c];
  char fbc8[1];
};
struct Dst005f1580 {
  char pad0[0x30];
  nuvec_s f30;
  char pad1[0x80 - 0x3c];
  nuvec_s f80;
  char pad2[0x10c - 0x8c];
  u32 f10c;
  char pad3[0x148 - 0x110];
  u32 f148;
  char pad4[0x238 - 0x14c];
  Src005f1580 *f238;
  char pad5;
  u8 f23d;
  char pad6[0x248 - 0x23e];
  f32 f248;
};

// FUNCTION: LEGOBATMAN 0x005f1580
i32 FUN_005f1580(Src005f1580 *src, Dst005f1580 *dst) {
  if (src == 0 || dst == 0) {
    return 0;
  }
  i32 idx = src->f54->f24->f208;
  nuvec_s *p;
  if (idx != -1 && src->f50->f14[idx] != 0) {
    p = (nuvec_s *)(src->fbc8 + idx * 0x40);
  } else {
    p = &src->f80;
  }
  dst->f23d = 0;
  if (FUN_005f14c0(&dst->f30, p, &dst->f80) == 0) {
    return 0;
  }
  dst->f148 &= ~2;
  dst->f248 = 0.5f;
  dst->f10c |= 0x400;
  dst->f238 = src;
  dst->f23d = 1;
  return 1;
}

struct V5f1620 {
  char pad0[0x30];
  nuvec_s f30;
  char pad1[0x80 - 0x3c];
  nuvec_s f80;
  char pad2[0xe0 - 0x8c];
  f32 fe0;
  char pad3[0x148 - 0xe4];
  u32 f148;
  char pad4[0x17c - 0x14c];
  f32 f17c;
  char pad5[0x188 - 0x180];
  f32 f188;
  char pad6[0x1dc - 0x18c];
  f32 f1dc;
  char pad7[0x21a - 0x1e0];
  u8 f21a;
  char pad8[0x244 - 0x21b];
  u32 *f244;
  char pad9[0x24c - 0x248];
  u8 f24c;
  char pad10[3];
};
struct V5f1620b {
  char pad0[0x5a];
  u16 f5a;
};
extern f32 g_unk00851344;
extern u8 *Part;
extern i32 MAXPARTS;
extern const f64 g_unk00851bb8;
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x005f1620
V5f1620 *FUN_005f1620(V5f1620 *ref, f32 range, f32 extra, V5f1620 *only) {
  f32 t;
  f32 d;
  f32 best;
  V5f1620 *result = 0;
  nuvec_s vec;
  if (range > 0.0f)
    best = range * range;
  else
    best = g_unk00851344;
  V5f1620 *part = (V5f1620 *)Part;
  for (i32 i = 0; i < MAXPARTS; i++, part++) {
    if (only != 0) {
      part = only;
      i = MAXPARTS;
    }
    if ((part->f148 & 1) == 0)
      continue;
    if ((part->f21a & 4) == 0 || (part->f21a & 0x10) == 0)
      continue;
    u64 fl = *(u64 *)(part->f244 + 0x30 / 4);
    if ((fl & 0x2000000000ULL) != 0 && ref->f24c != 0xff)
      continue;
    if ((fl & 0x40000000ULL) != 0)
      continue;
    if ((ref->f188 - ref->f17c) * g_unk00851bb8 + ref->f188 < part->f30.y)
      continue;
    if (ref->f17c > part->f30.y)
      continue;
    d = NuVecXZDistSqr(&ref->f80, &part->f30, &vec);
    if (!(d < best))
      continue;
    if (range > 0.0f) {
      t = range + (ref->f1dc + part->fe0);
      if (t * t <= d)
        continue;
      if (extra > 0.0f) {
        t = (ref->f1dc + part->fe0) + extra;
        if (t * t > d)
          continue;
      }
    }
    NuVecRotateY(&vec, &vec, -((V5f1620b *)ref)->f5a);
    if (vec.z >= 0.0f)
      continue;
    best = d;
    result = part;
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x005f1810
u16 GetUnk5f1810(Unk5f1810View *p) {
  if (p != 0)
    return p->field;
  return 0;
}

struct Unk5f1830View {
  u8 unk_00[0xb52];
  u16 field; // 0xb52
};

// FUNCTION: LEGOBATMAN 0x005f1830
u16 FUN_005f1830(Unk5f1830View *p) {
  if (p != 0)
    return p->field;
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00ac7390
extern i32 g_unk00ac7390;
// GLOBAL: LEGOBATMAN 0x00aca00c
extern i32 (*g_unk00aca00c)(void *, void *);
// GLOBAL: LEGOBATMAN 0x00aca010
extern i32 (*g_unk00aca010)(void *, void *);
// GLOBAL: LEGOBATMAN 0x009604c0
extern i32 g_unk009604c0;
// GLOBAL: LEGOBATMAN 0x009604c4
extern i32 g_unk009604c4;
// GLOBAL: LEGOBATMAN 0x00960524
extern i32 g_unk00960524;
// GLOBAL: LEGOBATMAN 0x00961104
extern i32 blowup_gizmotype_id;
struct Unk0063a2f0Slot {
  char pad0[8];
  u64 flags;
};
// GLOBAL: LEGOBATMAN 0x0094176c
extern Unk0063a2f0Slot *CInfo;
i32 RotDiff(u16 current, u16 target);
extern "C" i32 TerrainPlatId(void);
void *Plug_FindNearest(void *list, nuvec_s *pos, f32 *out_dist, i32 filter,
                       i32 id, i32 x);
i32 NewRayCastScaleYMask(nuvec_s *origin, nuvec_s *dir, f32 a, f32 b, i32 c,
                         u32 mask);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern nuvec_s v001;

// STUB: LEGOBATMAN 0x005f1850
i32 FUN_005f1850(u8 *obj, i32 mask) {
  nuvec_s delta;
  nuvec_s origin;
  nuvec_s dir;
  nuvec_s diff2;
  nuvec_s diff;
  nuvec_s target;
  u8 kind = 0;
  u8 *found = 0;
  u8 *giz;
  i32 hasB = 0;
  f32 best;
  i32 hasA = 0;
  f32 dist;
  i32 plat;
  i32 type;
  u8 *p;
  i32 i;
  NULISTHDR *list = (NULISTHDR *)(obj + 0xb18);
  NULISTLNK *n = NuListGetHead(list);
  if (n == 0)
    goto fail;
  for (; n != 0; n = NuListGetNext(list, n)) {
    u64 fl = *(u64 *)(*(u8 **)((u8 *)n + 8) + 0x30);
    if (fl & (i64)mask) {
      if (fl & 0x100)
        hasA = 1;
      else
        hasB = 1;
    }
  }
  if (hasA == 0 && hasB == 0)
    goto fail;
  NuVecRotateY(&dir, &v001, *(u16 *)(obj + 0x5a));
  best = 16.0f;
  if (*(u16 *)(obj + 0xb52) != 0) {
    p = (u8 *)Plug_FindNearest(*(void **)((u8 *)WORLD + 0x52f8),
                               (nuvec_s *)(obj + 0x80), &dist, 1,
                               *(u16 *)(obj + 0xb52), 0);
    if (p != 0 && !(p[0x24] & 2) && dist < 16.0f && dist > 0.74f * 0.74f) {
      dist =
          NuVecDistSqr((nuvec_s *)(p + 0x10), (nuvec_s *)(obj + 0x80), &diff);
      if (dir.z * diff.z + dir.x * diff.x > 0.0) {
        NuVecSub(&diff2, (nuvec_s *)(p + 0x10), (nuvec_s *)(obj + 0x80));
        if ((u16)abs(RotDiff(*(u16 *)(obj + 0x5a),
                             NuAtan2D(diff2.x, diff2.z))) < 0x1555) {
          best = dist;
          kind = 3;
          found = p;
        }
      }
    }
  }
  p = (u8 *)Obj;
  if (g_unk00aca8f8 == 0 && (hasA != 0 || hasB != 0)) {
    for (i = 0; i < HIGHGAMEOBJECT; i++, p += 0x1648) {
      i32 c;
      if (p[0x1430] & 1)
        continue;
      if (!(*(u32 *)(p + 0x1fc) & 1) || !(*(u32 *)(p + 0x1fc) & 0x1000))
        continue;
      if (p[0x257] != 0)
        continue;
      c = (i8)p[0x9db];
      if (CInfo[c].flags & 0x8000)
        continue;
      if (p[0x254] == 0 || p == obj || c == g_unk009604c0 ||
          c == g_unk00960524 || c == g_unk009604c4)
        continue;
      if (*(u32 *)(obj + 0x1f8) & 0x10004)
        continue;
      if (!((*(u32 *)(p + 0x1f8) ^ *(u32 *)(obj + 0x1f8)) & 0x10001) &&
          hasA == 0)
        continue;
      if (g_unk00aca00c != 0 && g_unk00aca00c(obj, p) != 0)
        continue;
      dist =
          NuVecDistSqr((nuvec_s *)(p + 0x80), (nuvec_s *)(obj + 0x80), &diff);
      if (best > dist && dist > 0.74f * 0.74f &&
          dir.z * diff.z + dir.x * diff.x > 0.0) {
        NuVecSub(&diff2, (nuvec_s *)(p + 0x80), (nuvec_s *)(obj + 0x80));
        if ((u16)abs(RotDiff(*(u16 *)(obj + 0x5a),
                             NuAtan2D(diff2.x, diff2.z))) < 0x1555) {
          best = dist;
          kind = 1;
          found = p;
        }
      }
    }
  }
  giz = *(u8 **)((u8 *)WORLD + 0x2b0c);
  giz = *(u8 **)giz + blowup_gizmotype_id * 0x14;
  if (giz != 0 && hasA == 0) {
    u8 **e = *(u8 ***)(giz + 0xc);
    for (i = 0; i < *(i32 *)(giz + 4); i++, e += 2) {
      p = *e;
      u32 fl = *(u32 *)(p + 0xa0);
      if ((fl & 1) || !(fl & 0x4000) || !(fl & 0x800000) || (fl & 0x20000000) ||
          !(fl & 0x8000))
        continue;
      if (g_unk00ac7390 == 0 && *(u16 *)(p + 0xa8) != 0)
        continue;
      if (g_unk00aca010 != 0 && g_unk00aca010(obj, p) != 0)
        continue;
      if ((p[0xa4] & 0x42) &&
          !(PlayerItems_GetAllCarriedItemFlags((GameObject_s *)obj) & 0x800000))
        continue;
      if (!(*(u32 *)(*(u8 **)(p + 0xb0) + 0x7c) & 0x8080) || hasB == 0)
        continue;
      dist =
          NuVecDistSqr((nuvec_s *)(p + 0x58), (nuvec_s *)(obj + 0x80), &diff);
      if (best > dist && dist > 0.74f * 0.74f &&
          dir.z * diff.z + dir.x * diff.x > 0.0) {
        NuVecSub(&diff2, (nuvec_s *)(p + 0x58), (nuvec_s *)(obj + 0x80));
        if ((u16)abs(RotDiff(*(u16 *)(obj + 0x5a),
                             NuAtan2D(diff2.x, diff2.z))) < 0x1555) {
          best = dist;
          kind = 2;
          found = p;
        }
      }
    }
  }
  if (kind == 3) {
    target.x = *(f32 *)(found + 0x10);
    target.y = *(f32 *)(found + 0x14);
    target.z = *(f32 *)(found + 0x18);
    plat = -1;
    type = 3;
    if (found[0x24] & 1)
      goto accept;
  } else if (kind == 1) {
    target.x = *(f32 *)(found + 0x80);
    plat = -1;
    type = 1;
    target.y = (*(f32 *)(found + 0x194) + *(f32 *)(found + 0x84)) * 0.5;
    target.z = *(f32 *)(found + 0x88);
    if (*(u32 *)(found + 0x1414) & 0x2000000)
      goto accept;
  } else if (kind == 2) {
    target.x = *(f32 *)(found + 0x58);
    target.y = *(f32 *)(found + 0x5c);
    target.z = *(f32 *)(found + 0x60);
    plat = *(i16 *)(found + 0x10e);
    type = 2;
    if (found[0x123] & 1)
      goto accept;
  } else {
    goto fail;
  }
  origin.x = *(f32 *)(obj + 0x80);
  origin.y = (*(f32 *)(obj + 0x194) + *(f32 *)(obj + 0x84)) * 0.5;
  origin.z = *(f32 *)(obj + 0x88);
  NuVecSub(&delta, &target, &origin);
  if (NewRayCastScaleYMask(&origin, &delta, 0.0f, 1.0f, 0, 0x1f) != 0) {
    if (plat == -1 || TerrainPlatId() != plat)
      goto fail;
  }
  if (type == -1)
    goto fail;
accept:
  *(u8 **)(obj + 0xb24) = found;
  obj[0xb28] = (u8)type;
  return 1;
fail:
  *(u8 **)(obj + 0xb24) = 0;
  obj[0xb28] = 0;
  return 0;
}

struct Unk5f1f20View {
  char pad0[0xa0];
  u32 flags;
};

// FUNCTION: LEGOBATMAN 0x005f1f20
static __declspec(noinline) i32 Unk5f1f20(Unk5f1f20View *p) {
  if (p != NULL && !(p->flags & 1) && (p->flags & 0x800000) &&
      (p->flags & 0x4000) && !(p->flags & 0x20000000)) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005f1f50
void Unk005f1f50(Unk005f1f50Obj *obj) {
  if (g_unk00960584 != -1 && obj->b9db == g_unk00960584) {
    if (obj->mid != 0 && obj->mid->inner != 0 &&
        (obj->mid->inner->flags & 0x8000) != 0) {
      obj->mid = 0;
    }
    obj->b9db = -1;
  }
}

struct Unk005f1fa0Info {
  char pad0[0xde];
  u16 id;
};
struct Unk005f1fa0Ref {
  char pad0[8];
  Unk005f1fa0Info *info;
};
struct Unk005f1fa0Obj {
  char pad0[0x5a];
  u16 angle;
  char pad5c[0x9bc - 0x5c];
  Unk005f1fa0Ref *ref;
  char pad9c0[0x9d0 - 0x9c0];
  u16 id9d0;
  char pad9d2[0x9d9 - 0x9d2];
  u8 b9d9;
  char pad9da[0x112c - 0x9da];
  void *pad;
};
u16 GamePad_InputAngle(void *object, void *pad);

// FUNCTION: LEGOBATMAN 0x005f1fa0
i32 Unk005f1fa0(Unk005f1fa0Obj *obj) {
  if (obj->b9d9 == 1) {
    if (obj->id9d0 == obj->ref->info->id) {
      obj->angle = GamePad_InputAngle(obj, obj->pad);
    }
    return 1;
  }
  return 0;
}

struct LightList005f2830 {
  NuDynamicLight **lights;
  u8 pad4;
  u8 flag5;
  u8 flag6;
};

struct Unk005f2190Mtx {
  f32 m[16];
};
struct Unk005f2190Item {
  char pad0[4];
  f32 pos[3];
  f32 rot[3];
  Unk005f2190Item *info14;
};
struct Unk005f2190Item14 {
  i16 idx;
};
struct Unk005f2190Info {
  char pad0[0x10];
  f32 rot[3];
  u32 pad1c;
  u8 flags20;
};
struct Unk005f2190Item2 {
  char pad0[0x14];
  Unk005f2190Info *info;
};
struct Unk005f2190Cfg {
  char pad0[0x24];
  i8 *table;
};
struct Unk005f2190Obj {
  char pad0[0x50];
  i32 *slots;
  struct {
    char pad0[0x24];
    char *chr;
  } *cfg;
  char pad58[0xb98 - 0x58];
  Unk005f2190Mtx mtx[1];
};
extern "C" void FUN_00691d10(void *a, void *s);
void NuMtxMulR(void *m, void *m0, void *m1);
void NuMtxTranslate(void *m, void *v);

struct Unk5f1Vec {
  f32 x, y, z;
};
struct Unk5f1Tgt {
  char pad0[8];
  char *p8;
  char pad1[0x58 - 0xc];
  f32 x;
  f32 pad5c;
  f32 z;
};
extern "C" f32 NuVecNorm(Unk5f1Vec *out, Unk5f1Vec *v);
extern "C" i32 AnimSpeedXZ(void *model, i32 animation, f32 *x, f32 *z);
extern "C" f32 AnimSpeedZ(void *model, i32 animation);
extern "C" void NuVecRotateY2(Unk5f1Vec *v, Unk5f1Vec *v0, i32 a);
static f32 NuSinApprox(i32 angle);

// FUNCTION: LEGOBATMAN 0x005f1ff0
i32 FUN_005f1ff0(char *o) {
  Unk5f1Vec *vel = (Unk5f1Vec *)(o + 0x1440);
  *(f32 *)(o + 0x1440) = 0.0f;
  *(f32 *)(o + 0x1448) = 0.0f;
  if (*(u8 *)(o + 0x9d9) == 0) {
    Unk5f1Tgt *t = *(Unk5f1Tgt **)(o + 0x9bc);
    if (t != NULL) {
      Unk5f1Vec p;
      if (*(u8 *)(o + 0x9e1) != 0) {
        p.x = t->x;
        p.z = t->z;
      } else {
        Unk5f1Vec d;
        d.x = *(f32 *)(o + 0x5c) - t->x;
        d.y = 0.0f;
        d.z = *(f32 *)(o + 0x64) - t->z;
        NuVecNorm(&d, &d);
        Unk5f1Tgt *t2 = *(Unk5f1Tgt **)(o + 0x9bc);
        d.x = d.x * 0.245f;
        d.z = d.z * 0.245f;
        p.x = t2->x + d.x;
        p.z = t2->z + d.z;
      }
      vel->x = (p.x - *(f32 *)(o + 0x5c)) * 5.0;
      *(f32 *)(o + 0x1448) = (p.z - *(f32 *)(o + 0x64)) * 5.0;
    } else {
      Unk5f1Vec v;
      if (AnimSpeedXZ(*(void **)(o + 0x50), *(i16 *)(o + 0x9d0), &v.x, &v.z)) {
        NuVecRotateY((nuvec_s *)vel, (nuvec_s *)&v, *(u16 *)(o + 0x5a));
      }
    }
  } else if (*(u8 *)(o + 0x9d9) == 1) {
    Unk5f1Tgt *t = *(Unk5f1Tgt **)(o + 0x9bc);
    if (*(u16 *)(o + 0x9d0) == *(u16 *)(t->p8 + 0xde)) {
      f32 s = AnimSpeedZ(*(void **)(o + 0x50), *(i16 *)(o + 0x9d0));
      if (s <= 0.0f) {
        s = *(f32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0xac);
      }
      i32 ang = *(u16 *)(o + 0x5a);
      vel->x = NuSinApprox(ang) * s;
      *(f32 *)(o + 0x1448) = NuSinApprox(ang + 0x4000) * s;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005f2190
static void FUN_005f2190(Unk005f2190Obj *self, Unk005f2190Item2 *item,
                         Unk005f2190Mtx *out) {
  Unk005f2190Obj *const _t = self;
  if (_t != NULL && item != NULL && out != NULL) {
    i32 idx;
    if (item->info != NULL) {
      idx = *(i8 *)(*(char **)((char *)_t->cfg + 0x24) + *(i16 *)item->info +
                    0x1dc);
    } else {
      idx = *(i8 *)(*(char **)((char *)_t->cfg + 0x24) + 0x208);
    }
    if (idx != -1 && _t->slots[idx + 5] != 0) {
      *out = _t->mtx[idx];
      if (item->info->flags20 & 2) {
        Unk005f2190Mtx tmp;
        FUN_00691d10(&tmp, item->info->rot);
        nuvec_s trans = *(nuvec_s *)&out->m[12];
        NuMtxMulR(out, &tmp, out);
        *(nuvec_s *)&out->m[12] = trans;
      }
      if (item->info->flags20 & 1) {
        NuMtxTranslate(out, (char *)item->info + 4);
      }
    } else {
      *out = *(Unk005f2190Mtx *)((char *)_t + 0xb8);
    }
  }
}

extern f32 g_unk00851344;
extern nuvec_s v001;
extern i32 MAXPARTS;
extern u8 *Part;
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
i32 PlayerItems_DontPickUpItemType(void *obj, void *type);

// FUNCTION: LEGOBATMAN 0x005f2270
static u8 *FUN_005f2270(u8 *obj, u8 *only) {
  nuvec_s diff;
  nuvec_s rot;
  NuVecRotateY(&rot, &v001, *(u16 *)(obj + 0x5a));
  u8 *p = Part;
  u8 *result = NULL;
  f32 best = g_unk00851344;
  for (i32 i = 0; i < MAXPARTS; i++, p += 0x250) {
    if (only != NULL) {
      p = only;
      i = MAXPARTS;
    }
    if ((*(u32 *)(p + 0x148) & 1) && (*(u32 *)(p + 0x148) & 2) &&
        (p[0x21a] & 4) && *(u8 **)(p + 0x244) != NULL && (p[0x21a] & 0x10)) {
      u8 *type = *(u8 **)(p + 0x244);
      if (!((*(u32 *)(*(u8 **)(*(u8 **)(obj + 0x54) + 0x24) + 0x148) & 0x200) &&
            !(*(u32 *)(obj + 0x1418) & 0x400000) &&
            (*(u64 *)(type + 0x30) & 0x200000)) &&
          PlayerItems_DontPickUpItemType(obj, type) == 0) {
        f32 dist =
            NuVecDistSqr((nuvec_s *)(p + 0x30), (nuvec_s *)(obj + 0x80), &diff);
        if (dist < best) {
          f32 r = *(f32 *)(obj + 0x1dc) + *(f32 *)(p + 0xe0) + 0.25;
          if (r * r > dist && diff.x * rot.x + diff.z * rot.z > 0.0) {
            best = dist;
            result = p;
          }
        }
      }
    }
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x005f23e0
i32 FUN_005f23e0(char *obj) {
  if (*(u8 *)(obj + 0x9d9) == 7) {
    *(f32 *)(obj + 0x1440) =
        (*(f32 *)(obj + 0x94c) - *(f32 *)(obj + 0x5c)) * 5.0;
    *(f32 *)(obj + 0x1448) =
        (*(f32 *)(obj + 0x954) - *(f32 *)(obj + 0x64)) * 5.0;
    return 1;
  }
  return 0;
}

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

i32 FaceOpponent(GameObject_s *object, nuvec_s *position);

// FUNCTION: LEGOBATMAN 0x005f2420
i32 FUN_005f2420(char *obj) {
  u8 m = *(u8 *)(obj + 0x9d9);
  if (m == 3) {
    FaceOpponent((GameObject_s *)obj, 0);
    return 1;
  }
  if (m == 2) {
    if (*(i32 *)(obj + 0x9bc) != 0) {
      char *p = *(char **)(obj + 0x9ac);
      if (p != 0) {
        p += 0x58;
      } else {
        p = *(char **)(obj + 0x9a8);
        if (p != 0) {
          p += 0x80;
        } else {
          if (*(i32 *)(obj + 0x9b0) != 0)
            return 0;
          p = *(char **)(obj + 0x9b4);
          if (p == 0)
            return 0;
          p += 0x10;
        }
      }
      if (p != 0) {
        *(i16 *)(obj + 0x5a) =
            (i16)NuAtan2D(*(f32 *)p - *(f32 *)(obj + 0x5c),
                          *(f32 *)(p + 8) - *(f32 *)(obj + 0x64));
        return 1;
      }
    }
  } else if (m == 1) {
    char *t = *(char **)(obj + 0x9bc);
    if (t != 0 && (*(u8 *)(t + 0x148) & 1)) {
      *(i16 *)(obj + 0x5a) =
          (i16)NuAtan2D(*(f32 *)(t + 0x30) - *(f32 *)(obj + 0x5c),
                        *(f32 *)(t + 0x38) - *(f32 *)(obj + 0x64));
      return 1;
    }
  } else if (m == 0) {
    char *t = *(char **)(obj + 0x9bc);
    if (t != 0) {
      u32 f = *(u32 *)(t + 0xa0);
      if ((f & 0x800000) && (f & 0x4000) && !(f & 1)) {
        *(i16 *)(obj + 0x5a) =
            (i16)NuAtan2D(*(f32 *)(t + 0x58) - *(f32 *)(obj + 0x5c),
                          *(f32 *)(t + 0x60) - *(f32 *)(obj + 0x64));
        return 1;
      }
    }
  } else if (m == 6) {
    char *t = *(char **)(obj + 0x9b8);
    if (t != 0) {
      *(i16 *)(obj + 0x5a) =
          (i16)NuAtan2D(*(f32 *)(t + 0x10) - *(f32 *)(obj + 0x5c),
                        *(f32 *)(t + 0x18) - *(f32 *)(obj + 0x64));
    }
  }
  return 0;
}

struct Unk005f25e0Opts {
  char pad0[0xc];
  u8 flag; // 0xc
};
struct Unk005f25e0Msg {
  char pad0[0xf4];
  u8 r, g, b, a; // 0xf4
};
// GLOBAL: LEGOBATMAN 0x00ab0578
extern Unk005f25e0Opts *g_unk00ab0578;
// GLOBAL: LEGOBATMAN 0x00962178
extern i32 g_unk00962178;
extern const char *g_unk00a957fc;
extern const char *g_unk00a95800;
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
              u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);

// FUNCTION: LEGOBATMAN 0x005f25e0
void FUN_005f25e0(Unk005f25e0Msg *message, nuvec_s *position, f32 scale) {
  f32 size = g_unk00ab0578 != 0 && g_unk00ab0578->flag != 0 ? 0.85f : 1.0f;
  size *= 0.15f;
  if (g_unk00962178 != 0) {
    Text3DEx((char *)g_unk00a95800, position->x, position->y + scale * 0.18f,
             position->z, scale, scale, scale, 0, message->r, message->g,
             message->b, message->a);
    Text3DEx((char *)g_unk00a957fc, position->x, position->y - scale * 0.18f,
             position->z, scale, scale, scale, 0, message->r, message->g,
             message->b, message->a);
  }
  Text3DEx(">", position->x - size * scale, position->y, position->z, scale,
           scale, scale, 0, message->r, message->g, message->b, message->a);
  Text3DEx("<", position->x + size * scale, position->y, position->z, scale,
           scale, scale, 0, message->r, message->g, message->b, message->a);
}

// FUNCTION: LEGOBATMAN 0x005f27d0
char *FUN_005f27d0(variptr_u *buf, variptr_u *buf_end, i32 count) {
  if (buf == 0 || buf_end == 0 || count == 0)
    return 0;
  char *p = (char *)GameBufferAlloc(buf, buf_end, 8);
  if (p != 0) {
    void *a = GameBufferAlloc(buf, buf_end, count * 4);
    *(void **)p = a;
    if (a != 0) {
      p[4] = (char)count;
      return p;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005f2830
void LightList_DestroyAll(LightList005f2830 *list) {
  i32 i = 0;
  if (list != 0) {
    while (list->lights[i] != 0) {
      NuDynamicLight::destroy(list->lights[i]);
      list->lights[i] = 0;
      i++;
    }
    list->flag5 = 0;
    list->flag6 = 0;
  }
}

void NuMtxSetTranslation(numtx_s *m, nuvec_s *v);
i32 FUN_006f2490(nuvec_s *min, nuvec_s *max, numtx_s *m, f32 r, i32 z);

struct Unk00492cb0 {
  u32 f0;
  u8 f4;
  u8 f5;
  char pad6[0x30 - 6];
  f32 f30;
  f32 f34;
  char pad38[0x48 - 0x38];
  nuvec_s col;
  void SetPos(const f32 *v);
};
Unk00492cb0 *FUN_0072afd0(void);

struct Unk5f2880Set {
  Unk00492cb0 **entries;
  i8 cap;
  i8 count;
  i8 cur;
};
struct Unk5f2880Mtx {
  f32 m[16];
};

// FUNCTION: LEGOBATMAN 0x005f2880
void Unk_005f2880(Unk5f2880Set *set, f32 *pos, f32 r, u32 color) {
  nuvec_s c;
  f32 *pos_local = pos;
  nuvec_s lo;
  nuvec_s hi;
  Unk5f2880Mtx m;
  c.x = (f32)(color & 0xff) / 255.0;
  c.y = (f32)((color >> 8) & 0xff) / 255.0;
  c.z = (f32)((color >> 16) & 0xff) / 255.0;
  if (set != 0 && pos_local != 0 && set->cur != set->cap) {
    lo.x = pos_local[0] - r;
    lo.y = pos_local[1] - r;
    lo.z = pos_local[2] - r;
    hi.x = pos_local[0] + r;
    hi.y = pos_local[1] + r;
    hi.z = pos_local[2] + r;
    NuMtxSetTranslation((numtx_s *)&m, (nuvec_s *)pos_local);
    if (FUN_006f2490(&lo, &hi, 0, 0.0f, 0) != 0) {
      if (set->cur == set->count) {
        set->entries[set->cur] = FUN_0072afd0();
        if (set->entries[set->cur] == 0)
          return;
        set->entries[set->cur]->f5 = 1;
        set->entries[set->cur]->f0 = 1;
        set->count++;
      }
      set->entries[set->cur]->f4 = 1;
      Unk00492cb0 *e = set->entries[set->cur];
      e->f30 = r * 0.5;
      e->f34 = r;
      set->entries[set->cur]->SetPos(pos_local);
      set->entries[set->cur]->col = c;
      set->cur++;
    }
  }
}

extern f32 g_unk0096217c[];
extern char GAMERAND[];
f32 NuFloatRand(void *rand);
f32 SeekLinearF(f32 current, f32 target, f32 step);

// FUNCTION: LEGOBATMAN 0x005f2a00
void FUN_005f2a00(f32 step) {
  for (i32 i = 0; i < 4; i++) {
    if (g_unk0096217c[i * 2] == g_unk0096217c[i * 2 + 1]) {
      g_unk0096217c[i * 2] = NuFloatRand(GAMERAND);
    }
    g_unk0096217c[i * 2 + 1] =
        SeekLinearF(g_unk0096217c[i * 2 + 1], g_unk0096217c[i * 2], step);
  }
}

extern float DAT_00962180[][2];

// FUNCTION: LEGOBATMAN 0x005f2a60
u32 FUN_005f2a60(int idx) {
  int i = idx % 4;
  i32 g = (i32)(DAT_00962180[i][0] * -140.0);
  i32 b = (i32)(DAT_00962180[i][0] * -15.0);
  i32 a = (i32)(DAT_00962180[i][0] * 70.0);
  i32 r = ((0x73 - g) << 8) & 0xff00;
  r |= (-16 - b) & 0xff;
  return ((a | -256) << 16) | r;
}

struct Unk5f2ad0Type {
  char pad0[0x30];
  u64 flags;
  char pad38[0xfe - 0x38];
  u8 bit;
};
struct Unk5f2ad0Terr {
  char pad0[0x1bac];
  i32 f1bac;
};
struct Unk5f2ad0Ctl {
  char pad0[0x148];
  u32 f148;
};
struct Unk5f2ad0Mid {
  char pad0[0x24];
  Unk5f2ad0Ctl *f24;
};
struct Unk5f2ad0Player {
  char pad0[0x54];
  Unk5f2ad0Mid *f54;
  char pad58[0x80 - 0x58];
  nuvec_s f80;
  char pad8c[0x1dc - 0x8c];
  f32 f1dc;
  char pad1e0[0x1fc - 0x1e0];
  u32 f1fc;
  char pad200[0x24c - 0x200];
  char pad24c[0x251 - 0x24c];
  char pad251[0x257 - 0x251];
  u8 f257;
};
struct Unk5f2ad0Obj {
  char pad0[0x30];
  nuvec_s f30;
  char pad3c[0xd4 - 0x3c];
  Unk5f2ad0Player *fd4;
  char padd8[0xe4 - 0xd8];
  f32 fe4;
  char pade8[0x10c - 0xe8];
  u32 f10c;
  char pad110[0x148 - 0x110];
  u32 f148;
  char pad14c[0x1b4 - 0x14c];
  void *f1b4;
  char pad1b8[0x21a - 0x1b8];
  u8 f21a;
  char pad21b;
  f32 f21c;
  char pad220[0x230 - 0x220];
  u32 f230[2];
  Unk5f2ad0Player *f238;
  char pad23c[0x244 - 0x23c];
  Unk5f2ad0Type *type;
  f32 f248;
};

// GLOBAL: LEGOBATMAN 0x00851078
extern const f64 g_unk00851078;
// GLOBAL: LEGOBATMAN 0x009f78f4
extern Unk5f2ad0Terr *g_unk009f78f4;
// GLOBAL: LEGOBATMAN 0x00aca004
extern void (*g_unk00aca004)(Unk5f2ad0Type *, Unk5f2ad0Obj *, i32);
extern int g_playeritem_960550;
struct GIZMOBLOWUP_s;
struct PLAYERITEM_s;
struct PLAYERITEMTYPE_s;
PLAYERITEM_s *PlayerItems_AddItem(GameObject_s *obj, PLAYERITEMTYPE_s *type,
                                  GIZMOBLOWUP_s *blowup, i32 held, i32 current,
                                  i32 def, f32 f);
// GLOBAL: LEGOBATMAN 0x00aca000
extern void (*g_unk00aca000)(i32, i32, void *, void *, f32, i32, i32);

// FUNCTION: LEGOBATMAN 0x005f2ad0
void FUN_005f2ad0(Unk5f2ad0Obj *p) {
  Unk5f2ad0Type *type = p->type;
  if (type == 0)
    return;
  if (p->f30.y < (f32)g_unk009f78f4->f1bac - g_unk00851078) {
  clear:
    p->f148 &= ~1;
    PlayerItem_ReleaseBlowup(p->f230, 1);
    return;
  }
  if ((p->f10c & 0x400) != 0 && p->f1b4 != (void *)FUN_005f08a0) {
    f32 t = p->f248 - FRAMETIME;
    p->f248 = t;
    if (t < 0.0f) {
      p->f248 = 0.0f;
      p->f10c &= ~0x400;
    }
  }
  if (p->f21c > 0.0f) {
    f32 t = p->f21c - FRAMETIME;
    p->f21c = t;
    if (t <= 0.0f) {
      p->f21c = 0.0f;
      if ((type->flags & 0x1000) != 0) {
        if (g_unk00aca004 != 0)
          g_unk00aca004(type, p, 0);
        goto clear;
      }
    }
  }
  Unk5f2ad0Player *pl = p->fd4;
  if (pl != 0 && (p->f21a & 0x80) != 0 && type->bit < 0x40) {
    u64 bit = 1ULL << type->bit;
    *(u64 *)((u8 *)pl + 0xb48) |= bit;
  }
  if (g_unk00aca000 != 0)
    g_unk00aca000(0, 0, p, type, p->f21c, (i32)p, (i32)p % 5);
  if ((p->f148 & 2) == 0 && (p->f21a & 0x10) != 0) {
    Unk5f2ad0Player *o = p->f238;
    if (o != 0 && (o->f1fc & 1) != 0 && (o->f1fc & 0x1000) != 0 &&
        o->f257 == 0 &&
        (g_playeritem_960550 == -1 ||
         *((char *)o + 0x9db) != g_playeritem_960550 ||
         (*((u8 *)o + 0x9d9) != 1 && *((u8 *)o + 0x9d9) != 0)) &&
        ((o->f54->f24->f148 & 0x200) == 0 ||
         (*(u32 *)((u8 *)o + 0x1418) & 0x400000) != 0 ||
         (type->flags & 0x200000) == 0)) {
      nuvec_s d;
      f32 dist = NuVecXZDistSqr(&p->f30, &o->f80, &d);
      f32 r = o->f1dc + p->fe4;
      if (dist < r * r) {
        char *id = FUN_005edc20(WORLD, p->f230);
        if (PlayerItems_AddItem((GameObject_s *)o, (PLAYERITEMTYPE_s *)type,
                                (GIZMOBLOWUP_s *)id, 1, 1, 0, p->f21c) != 0)
          p->f148 &= ~1;
      }
    }
  }
}

struct Unk5f3720Anim {
  i16 id;
};
struct Unk5f3720Sub24 {
  char pad0[0x1dc];
  i8 f1dc[0x2c];
  i8 f208;
};
struct Unk5f3720Sub54 {
  char pad0[0x24];
  Unk5f3720Sub24 *f24;
};
struct Unk5f3720Sub50 {
  char pad0[0x14];
  i32 f14[1];
};
struct Unk5f3720Type {
  u32 pad0[0x30 / 4];
  u64 flags;
};
struct Unk5f3720Id {
  u32 a;
  u32 b;
};
struct Unk5f3720Item {
  char pad0[8];
  Unk5f3720Type *type;
  Unk5f3720Id id;
  Unk5f3720Anim *anim;
  char pad18[8];
  f32 f20;
  char pad24[1];
  u8 f25;
};
struct Unk5f3720Obj {
  char pad0[0x50];
  Unk5f3720Sub50 *f50;
  Unk5f3720Sub54 *f54;
  char pad58[2];
  u16 ang;
  char pad5c[0x68 - 0x5c];
  f32 f68;
  char pad6c[4];
  f32 f70;
  char pad74[0x80 - 0x74];
  nuvec_s pos;
  char pad8c[0x17c - 0x8c];
  f32 f17c;
  char pad180[8];
  f32 f188;
  char pad18c[0xb98 - 0x18c];
  Unk5f2880Mtx mtx[1];
};
struct Unk5f3720Mtx {
  nuvec_s r0;
  f32 w0;
  nuvec_s r1;
  f32 w1;
  nuvec_s r2;
  f32 w2;
  nuvec_s t;
  f32 w3;
};
// GLOBAL: LEGOBATMAN 0x00851120
extern const f32 g_unk00851120;
// GLOBAL: LEGOBATMAN 0x009623b4
extern u32 g_unk009623b4;
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
i32 NewRayCastScaleYMask(nuvec_s *origin, nuvec_s *dir, f32 a, f32 b, i32 c,
                         u32 mask);
struct Unk5f3520Res;
Unk5f3520Res *FUN_005f2d70(i32 a, void *b, nuvec_s *c, void *d, void *e, i32 f,
                           i32 g, void *h, f32 i);

// GLOBAL: LEGOBATMAN 0x00ac9ff8
extern void *g_unk00ac9ff8;
// GLOBAL: LEGOBATMAN 0x00963234
extern i32 g_unk00963234;
void FUN_005f0650(Unk5f0650Obj *);
void FUN_005f06c0(Unk5f06c0Obj *);
struct Unk5f2d70Add {
  void *matrix;
  nuvec_s *position;
  void *velocity;
  void *owner;
  void *recipient;
  f32 start_radius;
  f32 end_radius;
  f32 gravity;
  f32 bounce;
  void *special;
  i32 part_id;
  u32 flags;
  void *fn30;
  void *fn34;
  void *fn38;
  void *fn3c;
  void *collision_fn;
  void *kill_fn;
  void *fn48;
  void *fn4c;
  void *stop_fn;
  void *fn54;
  void *draw_fn;
  u32 p5c;
  u32 p60;
  u32 p64;
  u32 p68;
  u32 p6c;
  u32 p70;
  u32 p74;
  u32 p78;
  u32 p7c;
  u32 p80;
  u32 p84;
  u32 p88;
  u32 p8c;
  u32 p90;
  u32 p94;
  u32 p98;
  f32 frametime;
  u32 pa0;
  u32 pa4;
  u32 pa8;
  u32 pac;
  u32 pb0;
  u32 pb4;
  u32 pb8;
  u32 pbc;
  u32 pc0;
  u32 pc4;
  u32 pc8;
  u32 pcc;
  u32 pd0;
  u32 pd4;
};
struct Unk5f2d70Tgt {
  char *p;
  u8 kind;
};
struct Unk5f2d70Type {
  char pad0[0x30];
  u64 flags;
  char pad38[0xc8 - 0x38];
  i16 partId;
  char padca[0x100 - 0xca];
  char special[4];
};
struct Unk5f2d70Part {
  char pad0[0x30];
  nuvec_s pos;
  char pad3c[0xbc - 0x3c];
  nuvec_s src;
  char padc8[0xd8 - 0xc8];
  char *fd8;
  char padDC[0x10c - 0xdc];
  u32 f10c;
  char pad110[0x148 - 0x110];
  u32 f148;
  char pad14c[0x1b4 - 0x14c];
  void *f1b4;
  char pad1b8[4];
  void *f1bc;
  char pad1c0[0x21a - 0x1c0];
  u8 f21a;
  char pad21b;
  f32 f21c;
  char pad220[0x228 - 0x220];
  u32 f228;
  f32 f22c;
  u32 f230[2];
  i32 f238;
  u8 kind;
  char pad23d[0x244 - 0x23d];
  void *type;
  f32 f248;
};
extern Unk5f2d70Add Default_ADDPART;
Unk5f2d70Part *AddPart(Unk5f2d70Add *params);
i32 ObjHitObj_Flags(GameObject_s *object);
void NuSpecialGetRadius(void *sp, nuvec_s *center, f32 *radius);

// FUNCTION: LEGOBATMAN 0x005f2d70
Unk5f3520Res *FUN_005f2d70(i32 a, void *b, nuvec_s *c, void *d, void *e, i32 f,
                           i32 g, void *h, f32 i) {
  Unk5f2d70Add p = Default_ADDPART;
  Unk5f2d70Type *type = (Unk5f2d70Type *)d;
  Unk5f2d70Tgt *tgt = (Unk5f2d70Tgt *)g;
  Unk5f2d70Part *part = 0;
  nuvec_s center;
  char *giz;
  if (b != 0 && c != 0) {
    giz = FUN_005edc20(WORLD, (u32 *)e);
    p.matrix = b;
    p.velocity = c;
    NuSpecialGetRadius(type->special, &center, &p.start_radius);
    p.end_radius = p.start_radius;
    p.start_radius = p.start_radius * 0.75;
    p.special = type->special;
    p.gravity = (-5.0f);
    p.flags = 0x8000290;
    p.owner = (void *)a;
    p.part_id = type->partId;
    if (f & 2) {
      p.flags |= 2;
      if (type->flags & 0x400000) {
        p.flags |= 0x101;
      } else if (p.part_id == g_unk00963234) {
        p.flags |= 1;
      }
    }
    if (type->flags & 0x2020000) {
      p.flags = (p.flags & ~0x80) | 0x100;
      if (type->flags & 0x20000) {
        p.end_radius = p.end_radius * 0.75;
        p.start_radius = p.start_radius * 0.75;
      }
    }
    p.collision_fn = g_unk00ac9ff8;
    p.frametime = FRAMETIME;
    p.fn48 = (void *)FUN_005f2ad0;
    p.stop_fn = (void *)FUN_005f0650;
    p.draw_fn = (void *)FUN_005f0c80;
    p.kill_fn = (void *)g_unk00ac9ff4;
    part = AddPart(&p);
    if (part != 0) {
      part->kind = 0;
      if (tgt != 0 && tgt->p != 0) {
        part->f1b4 = (void *)FUN_005f08a0;
        if (tgt->kind == 1) {
          part->src = *(nuvec_s *)(tgt->p + 0x80);
          part->fd8 = tgt->p;
        } else if (tgt->kind == 2) {
          part->f10c |= 0x400;
          part->f248 = 0.0f;
          part->src = *(nuvec_s *)(tgt->p + 0x58);
          part->fd8 = tgt->p;
        } else if (tgt->kind == 3) {
          part->src = *(nuvec_s *)(tgt->p + 0x10);
          part->fd8 = tgt->p;
          part->f248 = 0.0f;
          part->f10c |= 0x400;
        }
        part->kind = tgt->kind;
      } else if (type->flags & 0x2020000) {
        part->f1b4 = (void *)FUN_005f0720;
      }
      part->f22c = 2000000.0f;
      part->f1bc = (void *)FUN_005f06c0;
      part->f228 = ObjHitObj_Flags((GameObject_s *)a);
      if (type->flags & 0x1000000)
        part->f228 |= 0x10000;
      part->f148 &= ~0x20000;
      FUN_005edb90((Unk5edb90Id *)part->f230, WORLD, giz);
      part->f21a |= 4;
      part->f21c = i;
      part->type = type;
      part->f238 = (i32)h;
      part->f148 &= ~0x18000;
      if (f & 2) {
        part->f21a |= 8;
        part->f228 |= 0x20000;
      }
      if (f & 1)
        part->f21a |= 0x10;
      if (giz != 0) {
        GizmoBlowupBlowup((GIZMOBLOWUP_s *)giz, 0, 7, -1, 0, 1);
        *(u32 *)(giz + 0xa0) |= 0x20000000;
        *(u16 *)(giz + 0x122) |= 1;
      }
      if ((type->flags & 0x80) && i > 0.0f) {
        u32 idx = FUN_005f2a60(((i32)(giz - WORLD->f5230) / 0x12c) % 4);
        Unk_005f2880(*(Unk5f2880Set **)((char *)WORLD + 0x53a0), &part->pos.x,
                     1.0f, idx);
      }
    }
  }
  return (Unk5f3520Res *)part;
}

// FUNCTION: LEGOBATMAN 0x005f3160
void FUN_005f3160(GameObject_s *obj, PLAYERITEM_s *item) {
  Unk5f3720Obj *o = (Unk5f3720Obj *)obj;
  Unk5f3720Item *it = (Unk5f3720Item *)item;
  i32 hit = 0;
  void *h = 0;
  Unk5f3720Mtx m;
  nuvec_s u;
  f32 *f = &it->f20;
  if (obj == 0 || item == 0)
    return;
  i32 idx = o->f54->f24->f208;
  nuvec_s v;
  nuvec_s dir;
  if (idx != -1 && o->f50->f14[idx] != 0) {
    *(Unk5f2880Mtx *)&m = o->mtx[idx];
    NuVecNorm((Unk5f1Vec *)&m.r0, (Unk5f1Vec *)&m.r0);
    NuVecNorm((Unk5f1Vec *)&m.r1, (Unk5f1Vec *)&m.r1);
    NuVecNorm((Unk5f1Vec *)&m.r2, (Unk5f1Vec *)&m.r2);
    v.x = o->pos.x;
    v.y = (o->f188 - o->f17c) * 0.75 + o->f17c;
    v.z = o->pos.z;
    NuVecSub(&dir, &m.t, &v);
    if (NewRayCastScaleYMask(&v, &dir, 0.0f, 1.0f, 0, g_unk009623b4 | 0x1f) !=
        0)
      hit = 1;
  } else {
    NuMtxSetTranslation((numtx_s *)&m, &o->pos);
  }
  i32 ang = o->ang;
  u.x = NuSinApprox(ang) * 2.0 + o->f68;
  u.z = NuSinApprox(ang + 0x4000) * 2.0 + o->f70;
  u.y = g_unk00851120;
  if (hit != 0) {
    i32 a = NuAtan2D(o->pos.x - m.t.x, o->pos.z - m.t.z);
    u.x = NuSinApprox(a) * 2.0;
    u.z = NuSinApprox(a + 0x4000) * 2.0;
    m.t.x = o->pos.x;
    m.t.z = o->pos.z;
  }
  {
    struct {
      void *p;
      u8 kind;
      u8 p1, p2, p3;
    } s;
    memset(&s, 0, sizeof s);
    if (*(void **)((char *)o + 0x9ac) != 0) {
      s.kind = 2;
      s.p = *(void **)((char *)o + 0x9ac);
    } else if (*(void **)((char *)o + 0x9a8) != 0) {
      void *p = *(void **)((char *)o + 0x9a8);
      s.p = p;
      s.kind = 1;
      if (*((u8 *)o + 0xb56) != 0 || (it->type->flags & 0x200000000ull) != 0)
        h = p;
    } else if (*(void **)((char *)o + 0x9b4) != 0) {
      s.kind = 3;
      s.p = *(void **)((char *)o + 0x9b4);
    }
    Unk5f3520Res *r =
        FUN_005f2d70((i32)obj, &m, &u, it->type, &it->id, 2, (i32)&s, h, *f);
    if (r != 0) {
      if (it->f25 & 1)
        *((u8 *)r + 0x21a) |= 0x80;
      if ((it->type->flags & 0x4000000) != 0 || h != 0)
        *((u8 *)r + 0x21a) |= 0x10;
    }
    GameAudio_PlaySfx(0x91, &o->pos, GameAudio_GetPlrSfxBits(obj), 0);
    NewBuzzFrames(**(Unk5f0ec0Pad ***)((char *)o + 0x112c), 1, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x005f3420
void FUN_005f3420(u8 *obj, u8 *p, u8 v) {
  if (obj != 0 && p != 0) {
    p[0x26] = v;
    FUN_005f11e0(obj);
  }
}

void PlayerItems_RemoveItem(GameObject_s *obj, PLAYERITEM_s *item, i32 drop);

struct Unk5f3520Res {
  char pad0[0x10c];
  u32 f10c;
  char pad110[0x23d - 0x110];
  u8 f23d;
  char pad23e[0x248 - 0x23e];
  f32 f248;
};

struct Unk5f3520Inner {
  char pad0[0x106];
  u8 f106;
};

struct Unk5f3520Target {
  char pad0[0x30];
  nuvec_s f30;
  char pad3c[0xb0 - 0x3c];
  Unk5f3520Inner *fb0;
};

struct Unk5f3520Sub {
  char pad0[0x24];
  struct {
    char pad0[0x208];
    i8 f208;
  } *f24;
};

struct Unk5f3520Src {
  char pad0[0x50];
  struct {
    char pad0[0x14];
    u32 f14[1];
  } *f50;
  Unk5f3520Sub *f54;
};

struct Unk5f3520Type {
  char pad0[0x40];
  f32 f40;
};

// FUNCTION: LEGOBATMAN 0x005f3520
Unk5f3520Res *FUN_005f3520(Unk5f3520Src *src, Unk5f3520Target *dst) {
  Unk5edb90Id id;
  nuvec_s vec;
  Unk5f3520Type *type;
  if (src && dst && dst->fb0 && dst->fb0->f106 != 0xff) {
    type = (Unk5f3520Type *)PlayerItemType_FindFromIx((i8)dst->fb0->f106);
    if (type && FUN_005edb90(&id, WORLD, (char *)dst)) {
      i32 ix = src->f54->f24->f208;
      nuvec_s *from;
      if (ix != -1 && src->f50->f14[ix] != 0)
        from = (nuvec_s *)((char *)src + ix * 64 + 0xbc8);
      else
        from = (nuvec_s *)((char *)src + 0x80);
      if (FUN_005f14c0(&dst->f30, from, &vec)) {
        Unk5f3520Res *r =
            FUN_005f2d70(0, dst, &vec, type, &id, 1, 0, src, type->f40);
        if (r) {
          Unk_005f0ec0((Unk5f0ec0Obj *)src, (Unk5f0ec0Type *)type);
          r->f248 = 0.5f;
          r->f10c |= 0x400;
          r->f23d = 1;
        }
        return r;
      }
    }
  }
  return 0;
}

struct Unk5f3630Entry {
  char pad0[4];
  u8 f4;
};
struct Unk5f3630Set {
  Unk5f3630Entry **entries;
  i8 pad4;
  i8 count;
  u8 f6;
};

// FUNCTION: LEGOBATMAN 0x005f3630
void Unk_005f3630(Unk5f3630Set *set) {
  FUN_005f2a00(FRAMETIME);
  if (set != 0) {
    i32 i = 0;
    if (set->count > 0) {
      do {
        set->entries[i]->f4 = 0;
        i++;
      } while (i < set->count);
    }
    set->f6 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005f3670
void PlayerItems_RemoveItems(GameObject_s *obj, i32 a, i32 b, i32 drop,
                             unsigned __int64 mask) {
  PLAYERITEM_s *node;
  PLAYERITEM_s *next;
  for (node = (PLAYERITEM_s *)NuListGetHead((NULISTHDR *)((u8 *)obj + 0xb18));
       node != 0; node = next) {
    next = (PLAYERITEM_s *)NuListGetNext((NULISTHDR *)((u8 *)obj + 0xb18),
                                         &node->link);
    u8 f = *((u8 *)node + 0x25) & 1;
    if ((f && a) || (!(*((u8 *)node + 0x25) & 1) && b)) {
      if (mask == 0 || (node->type->flags & mask) != 0)
        PlayerItems_RemoveItem(obj, node, drop);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005f3700
void FUN_005f3700(GameObject_s *obj, i32 drop) {
  if (obj != 0)
    PlayerItems_RemoveItem(obj, *(PLAYERITEM_s **)((u8 *)obj + 0xb20), drop);
}

struct nuvec_s;
int PlayerItems_DropItem(GameObject_s *, PLAYERITEM_s *, int, nuvec_s *);

static f32 NuSinApprox(i32 angle);
extern f32 g_unk0096216c;

// FUNCTION: LEGOBATMAN 0x005f3720
int PlayerItems_DropItem(GameObject_s *obj, PLAYERITEM_s *item, int drop,
                         nuvec_s *vec) {
  i32 hit = 0;
  Unk5f3720Obj *o = (Unk5f3720Obj *)obj;
  Unk5f3720Item *it = (Unk5f3720Item *)item;
  if (obj == 0 || item == 0)
    return 0;
  f32 f = it->f20;
  Unk5f3720Id id = it->id;
  Unk5f3720Type *type = it->type;
  i32 idx;
  if (it->anim != 0)
    idx = o->f54->f24->f1dc[it->anim->id];
  else
    idx = o->f54->f24->f208;
  PlayerItems_RemoveItem(obj, item, 0);
  Unk5f3720Mtx m;
  nuvec_s v;
  nuvec_s dir;
  nuvec_s u;
  if (idx != -1 && o->f50->f14[idx] != 0) {
    *(Unk5f2880Mtx *)&m = o->mtx[idx];
    NuVecNorm((Unk5f1Vec *)&m.r0, (Unk5f1Vec *)&m.r0);
    NuVecNorm((Unk5f1Vec *)&m.r1, (Unk5f1Vec *)&m.r1);
    NuVecNorm((Unk5f1Vec *)&m.r2, (Unk5f1Vec *)&m.r2);
    v.x = o->pos.x;
    v.y = (o->f188 - o->f17c) * 0.75 + o->f17c;
    v.z = o->pos.z;
    NuVecSub(&dir, &m.t, &v);
    if (NewRayCastScaleYMask(&v, &dir, 0.0f, 1.0f, 0, g_unk009623b4 | 0x1f) !=
        0)
      hit = 1;
  } else {
    NuMtxSetTranslation((numtx_s *)&m, &o->pos);
  }
  if (vec != 0) {
    u = *vec;
  } else {
    i32 ang = o->ang;
    u.x = NuSinApprox(ang) * 0.5 + o->f68;
    u.z = NuSinApprox(ang + 0x4000) * 0.5 + o->f70;
    u.y = 0.5f;
  }
  if (hit != 0) {
    i32 a = NuAtan2D(o->pos.x - m.t.x, o->pos.z - m.t.z);
    u.x = NuSinApprox(a) * 0.5;
    u.z = NuSinApprox(a + 0x4000) * 0.5;
    m.t.x = o->pos.x;
    m.t.z = o->pos.z;
  }
  i32 mode = 0;
  if ((type->flags & 0x8000) != 0)
    mode = 2;
  else if (drop != 0)
    mode = 1;
  return (i32)FUN_005f2d70(0, &m, &u, type, &id, mode, 0, 0, f);
}

// FUNCTION: LEGOBATMAN 0x005f39c0
void PlayerItems_DropItems(GameObject_s *obj, unsigned __int64 need,
                           unsigned __int64 exclude, i32 all, i32 drop) {
  if (obj != 0 && need != 0) {
    NULISTHDR *list = (NULISTHDR *)((u8 *)obj + 0xb18);
    PLAYERITEM_s *node;
    PLAYERITEM_s *next;
    for (node = (PLAYERITEM_s *)NuListGetHead(list); node != 0; node = next) {
      next = (PLAYERITEM_s *)NuListGetNext(list, &node->link);
      if (all != 0 || (*((u8 *)node + 0x25) & 1) == 0) {
        unsigned __int64 f = node->type->flags;
        if ((f & need) != 0 && (f & exclude) == 0) {
          if (*((u8 *)obj + 0x24c) == 0xff && (f & 1) != 0) {
            nuvec_s v;
            u16 ang = qrand();
            v.x = NuSinApprox(ang) * g_unk0096216c + *(f32 *)((u8 *)obj + 0x68);
            v.z = NuSinApprox(ang + 0x4000) * g_unk0096216c +
                  *(f32 *)((u8 *)obj + 0x70);
            v.y = g_unk0096216c;
            PlayerItems_DropItem(obj, node, drop, &v);
          } else {
            PlayerItems_DropItem(obj, node, drop, 0);
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005f3ae0
int PlayerItems_DropCurrentItem(GameObject_s *obj, int a, nuvec_s *v) {
  if (obj != 0)
    return PlayerItems_DropItem(obj, *(PLAYERITEM_s **)((char *)obj + 0xb20), a,
                                v);
  return 0;
}

struct PlayerItemCountView {
  char pad0[8];
  int f8;
  char pad0c[0x18 - 0xc];
  f32 f18;
  char pad1c[0x24 - 0x1c];
  u8 count;
  u8 flags;
};
struct PlayerItemOwnerView {
  char pad0[0xb20];
  PlayerItemCountView *item;
};
extern int g_playeritem_960550;
void ResetAnimPacket(void *packet, i32 animation);

// FUNCTION: LEGOBATMAN 0x005f3b10
static i32 FUN_005f3b10(u8 *obj, u8 *item, i32 a) {
  if (g_playeritem_962148 > 0.0f &&
      ((*(u64 *)(*(u8 **)(item + 8) + 0x30)) & 1) != 0 &&
      (item[0x25] & 1) == 0 && item[0x24] == 0) {
    if (PlayerItems_DropItem((GameObject_s *)obj, (PLAYERITEM_s *)item, 0, 0) !=
        0) {
      return 1;
    }
  }
  if ((*(u8 **)(item + 8))[0xfd] != 0) {
    i32 idx = FUN_005f0f60(obj, (Unk5f0f60Item *)item);
    if (idx == -1) {
      if (a != 0) {
        if ((item[0x25] & 1) == 0) {
          if (PlayerItems_DropItem((GameObject_s *)obj, (PLAYERITEM_s *)item, 1,
                                   0) == 0) {
            return 0;
          }
        } else {
          return 0;
        }
      }
    } else {
      u8 *slot;
      if (obj != 0) {
        item[0x26] = 0;
        FUN_005f11e0(obj);
      }
      slot = *(u8 **)(item + 8) + idx * 0x24 + 0x80;
      *(u8 **)(item + 0x14) = slot;
      *(f32 *)(item + 0x1c) = *(f32 *)(slot + 0x1c);
    }
  } else {
    if (obj != 0) {
      item[0x26] = 0;
      FUN_005f11e0(obj);
    }
    *(u8 **)(item + 0x14) = 0;
  }
  if (*(u8 **)(obj + 0xb20) == item) {
    *(u8 **)(obj + 0xb20) = 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005f3bf0
void FUN_005f3bf0(u8 *obj) {
  u8 *item;
  if (*(char *)(obj + 0x9db) != g_playeritem_960550) {
    return;
  }
  u8 t = obj[0x9d9];
  if (t == 4) {
    item = *(u8 **)(obj + 0x9bc);
    if (item != NULL && (item[0x27] & 1)) {
      if (FUN_005f3b10(obj, item, *(char *)(obj + 0x9e1)) == 0) {
        FUN_005f3420(obj, *(u8 **)(obj + 0x9bc), 2);
      }
      *(u8 **)(obj + 0x9bc) = NULL;
    }
    *(char *)(obj + 0x9db) = -1;
    ResetAnimPacket(obj + 8, -1);
  } else if (t == 5) {
    if (*(u8 **)(obj + 0x9bc) != NULL) {
      (*(u8 **)(obj + 0x9bc))[0x26] = 2;
      FUN_005f11e0(obj);
      *(char *)(obj + 0x9db) = -1;
      ResetAnimPacket(obj + 8, -1);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005f44e0
void PlayerItems_Consume(PlayerItemOwnerView *obj, u8 amount) {
  if (obj == NULL) {
    return;
  }
  if (obj->item == NULL || obj->item->f8 == 0 || (obj->item->flags & 1) ||
      obj->item->count == 0) {
    return;
  }
  obj->item->count -= amount;
  if (obj->item->count <= 0) {
    if (g_playeritem_962148 > 0.0f) {
      obj->item->f18 = g_playeritem_962148;
    } else {
      PlayerItems_DropCurrentItem((GameObject_s *)obj, 0, NULL);
    }
  }
}

f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
// GLOBAL: LEGOBATMAN 0x00960550
extern u8 g_unk00960550;
// GLOBAL: LEGOBATMAN 0x00961aa4
extern i16 g_unk00961aa4;
// GLOBAL: LEGOBATMAN 0x00961aa8
extern i16 g_unk00961aa8;

// FUNCTION: LEGOBATMAN 0x005f3ca0
static int Unk_005f3ca0(GameObject_s *obj, PLAYERITEM_s *item, int a, int b) {
  u8 *o = (u8 *)obj;
  u8 *it = (u8 *)item;
  if (o != 0 && it != 0) {
    if (g_playeritem_962148 > 0.0f &&
        ((*(u64 *)(*(u8 **)(it + 8) + 0x30)) & 1) != 0 && (it[0x25] & 1) == 0 &&
        it[0x24] == 0 && PlayerItems_DropItem(obj, item, 0, 0) != 0)
      return 1;
    if ((*(u64 *)(*(u8 **)(it + 8) + 0x30) & 0x4000) != 0) {
      if (b != 0 && (it[0x25] & 1) == 0 &&
          PlayerItems_DropItem(obj, item, 1, 0) != 0)
        return 1;
      return 0;
    }
    if (a != 0)
      FUN_005f3bf0(o);
    if (it[0x26] != 0 && it[0x26] != 1) {
      if (a != 0) {
        FUN_005f3420(o, it, 1);
        o[0x9db] = g_unk00960550;
        o[0x9d9] = 4;
        o[0x9e1] = (u8)b;
        u16 anim = *(u16 *)(*(u8 **)(it + 8) + 0xd0);
        if (anim != 0xffff)
          *(u16 *)(o + 0x9d0) = anim;
        else
          *(i16 *)(o + 0x9d0) = g_unk00961aa4;
        f32 d = AnimDuration(*(i16 *)(o + 0x15b0), *(i16 *)(o + 0x9d0), 0.0f,
                             0.0f, 1);
        *(f32 *)(o + 0x98c) = d;
        if (d <= 0.0f)
          *(f32 *)(o + 0x98c) = 0.5f;
        *(u8 **)(o + 0x9bc) = it;
        i16 sfx = *(i16 *)(*(u8 **)(it + 8) + 0xf0);
        if (sfx != -1)
          GameAudio_PlaySfxById(sfx, (nuvec_s *)(o + 0x80), 0, 0);
      } else {
        i16 sfx = *(i16 *)(*(u8 **)(it + 8) + 0xf0);
        if (sfx != -1)
          GameAudio_PlaySfxById(sfx, (nuvec_s *)(o + 0x80), 0, 0);
        return FUN_005f3b10(o, it, b);
      }
    }
  }
  return 1;
}

struct Unk5f3e70Type {
  char pad0[0x5e];
  u16 mask;
};

// FUNCTION: LEGOBATMAN 0x005f3e70
int PlayerItems_CanAddItem_005f3e70(GameObject_s *obj, Unk5f3e70Type *type,
                                    PLAYERITEM_s *skip) {
  if (obj == 0 || type == 0) {
    return 0;
  }
  int result = 1;
  NULISTHDR *list = (NULISTHDR *)((u8 *)obj + 0xb18);
  PLAYERITEM_s *node = (PLAYERITEM_s *)NuListGetHead(list);
  PLAYERITEM_s *next;
  for (; node != 0; node = next) {
    next = (PLAYERITEM_s *)NuListGetNext(list, &node->link);
    if (skip != node) {
      u8 k = *((u8 *)node + 0x26);
      if (k == 2 || k == 3) {
        if (type->mask & ((Unk5f3e70Type *)node->type)->mask) {
          if (Unk_005f3ca0(obj, node, 0, 1) == 0) {
            result = 0;
          }
        }
      }
    }
  }
  return result;
}

struct Unk5f3f00Bits {
  u32 lo : 25;
  u32 b25 : 1;
};

// STUB: LEGOBATMAN 0x005f3f00
u8 *Unk_005f3f00(u8 *obj, u8 *item, i32 c, i32 b) {
  if (obj != 0 && item != 0 &&
      !(g_playeritem_962148 > 0.0f &&
        ((*(u64 *)(*(u8 **)(item + 8) + 0x30)) & 1) != 0 &&
        (item[0x25] & 1) == 0 && item[0x24] == 0) &&
      Unk_005edb40((Unk5edb40Item *)item) == 0) {
    FUN_005f3bf0(obj);
    ((Unk5f3f00Bits *)(item + 0x24))->b25 = 1;
    if (*(i16 *)(*(u8 **)(item + 8) + 0x5c) != -1) {
      FUN_005f3bf0(obj);
      if (item[0x26] == 2) {
        *(f32 *)(item + 0x18) = *(f32 *)(*(u8 **)(item + 8) + 0x38);
      } else if (PlayerItems_CanAddItem_005f3e70((GameObject_s *)obj,
                                                 *(Unk5f3e70Type **)(item + 8),
                                                 (PLAYERITEM_s *)item) != 0) {
        i16 sfx;
        if (b != 0) {
          FUN_005f3420(obj, item, 3);
          obj[0x9db] = g_unk00960550;
          obj[0x9d9] = 5;
          *(u8 **)(obj + 0x9bc) = item;
          obj[0x9e1] = (u8)c;
          u16 anim = *(u16 *)(*(u8 **)(item + 8) + 0xd2);
          if (anim != 0xffff)
            *(u16 *)(obj + 0x9d0) = anim;
          else
            *(i16 *)(obj + 0x9d0) = g_unk00961aa8;
          f32 d = AnimDuration(*(i16 *)(obj + 0x15b0), *(i16 *)(obj + 0x9d0),
                               0.0f, 0.0f, 1);
          *(f32 *)(obj + 0x98c) = d;
          if (d <= 0.0f)
            *(f32 *)(obj + 0x98c) = 0.5f;
          sfx = *(i16 *)(*(u8 **)(item + 8) + 0xf2);
          if (sfx != -1)
            GameAudio_PlaySfxById(sfx, (nuvec_s *)(obj + 0x80), 0, 0);
        } else {
          FUN_005f3420(obj, item, 2);
          u8 *type = *(u8 **)(item + 8);
          *(u8 **)(item + 0x14) = type + 0x5c;
          *(f32 *)(item + 0x18) = *(f32 *)(type + 0x38);
          sfx = *(i16 *)(type + 0xf2);
          if (sfx != -1)
            GameAudio_PlaySfxById(sfx, (nuvec_s *)(obj + 0x80), 0, 0);
        }
      }
      if (item[0x26] == 2) {
        if (c != 0)
          *(u8 **)(obj + 0xb20) = item;
        return item;
      }
    }
  }
  return 0;
}

struct Unk5f40d0Type {
  u32 pad0[0x30 / 4];
  u64 flags;
  u32 pad38[(0x5c - 0x38) / 4];
  i16 anim;
  u16 pad5e;
  u32 pad60[(0xfc - 0x60) / 4];
  i8 prio;
  u8 pad_fd;
  u8 bit;
};
struct Unk5f40d0Item {
  NULISTLNK link;
  Unk5f40d0Type *type;
  u32 pad0c[(0x25 - 0xc) / 4];
  u8 pad24[1];
  u8 flags25;
  u8 state;
};

// FUNCTION: LEGOBATMAN 0x005f40d0
u8 *Unk_005f40d0(u8 *obj, u64 need, u64 excl, i32 c, i32 b) {
  if (obj != 0) {
    i32 best = -1;
    Unk5f40d0Item *cand = 0;
    if ((*(u64 *)(obj + 0xb38) & need) == need) {
      NULISTHDR *list = (NULISTHDR *)(obj + 0xb18);
      Unk5f40d0Item *node = (Unk5f40d0Item *)NuListGetHead(list);
      Unk5f40d0Item *next;
      if (node != 0) {
        do {
          next = (Unk5f40d0Item *)NuListGetNext(list, &node->link);
          Unk5f40d0Type *t = node->type;
          if ((t->flags & need) == need &&
              (excl == 0 || (t->flags & excl) != excl)) {
            u64 held = *(u64 *)(obj + 0xb48);
            if ((held == 0 || (node->flags25 & 1) == 0 || t->bit >= 0x40 ||
                 ((1ull << t->bit) & held) == 0) &&
                t->anim != -1 &&
                (cand == 0 ||
                 (((node->flags25 & 1) == 0 || (cand->flags25 & 1) != 0) &&
                  (((node->flags25 & 1) == 0 && (cand->flags25 & 1) != 0) ||
                   t->prio > best || node->state == 2 || node->state == 3)))) {
              best = t->prio;
              cand = node;
            }
          }
          node = next;
        } while (next != 0);
        if (cand != 0)
          return Unk_005f3f00(obj, (u8 *)cand, c, b);
      }
    }
  }
  return 0;
}

extern "C" void NuListRemove(NULISTHDR *list, NULISTLNK *node);
extern "C" i32 NewPlatPickupInst(void *object, i32 type);
extern "C" void PlatInstRotate(i32 id, i32 rotate);

struct Unk5f4270Sub24 {
  char pad0[0x148];
  u32 f148;
  char pad14c[0x1dc - 0x14c];
  i8 f1dc[0x2c];
  i8 f208;
};
struct Unk5f4270Sub54 {
  char pad0[0x24];
  Unk5f4270Sub24 *f24;
};
struct Unk5f4270Sub50 {
  char pad0[0x14];
  i32 f14[1];
};
struct Unk5f4270Type {
  char pad0[0x30];
  u64 flags;
  char pad38[0x40 - 0x38];
  f32 f40;
  char pad44[0xf8 - 0x44];
  i16 ff8;
  u8 ffa;
};
struct Unk5f4270Anim {
  i16 id;
  char pad2[0x1c - 2];
  f32 f1c;
};
struct Unk5f4270Item {
  u32 w0, w1;
  Unk5f4270Type *type;
  u32 w3, w4;
  Unk5f4270Anim *anim;
  u32 w6;
  f32 w7;
  f32 f20;
  u8 f24, f25, f26, f27;
};
struct Unk5f4270Obj {
  char pad0[0x50];
  Unk5f4270Sub50 *f50;
  Unk5f4270Sub54 *f54;
  char pad58[0xb10 - 0x58];
  NULISTHDR freeItems;
  NULISTHDR items;
};

// FUNCTION: LEGOBATMAN 0x005f4270
PLAYERITEM_s *PlayerItems_AddItem(GameObject_s *obj, PLAYERITEMTYPE_s *type,
                                  GIZMOBLOWUP_s *blowup, i32 held, i32 current,
                                  i32 def, f32 f) {
  u8 *o = (u8 *)obj;
  Unk5f4270Obj *ob = (Unk5f4270Obj *)obj;
  Unk5f4270Type *t = (Unk5f4270Type *)type;
  if (obj == 0 || type == 0)
    return 0;
  if ((ob->f54->f24->f148 & 0x80000000) != 0)
    return 0;
  if (PlayerItems_DontPickUpItemType(obj, type) != 0)
    return 0;
  if (def == 0) {
    NULISTLNK *n = NuListGetHead(&ob->items);
    while (n != 0) {
      NULISTLNK *next = NuListGetNext(&ob->items, n);
      Unk5f4270Item *it = (Unk5f4270Item *)n;
      if ((it->f25 & 1) == 0 && ((t->flags ^ it->type->flags) & 0x400) == 0) {
        if (it->type->flags & 1)
          PlayerItems_DropItem(obj, (PLAYERITEM_s *)n, 0, 0);
        else
          PlayerItems_DropItem(obj, (PLAYERITEM_s *)n, 1, 0);
      }
      n = next;
    }
  }
  Unk5f4270Item *it = (Unk5f4270Item *)NuListGetHead(&ob->freeItems);
  if (it != 0) {
    NuListRemove(&ob->freeItems, (NULISTLNK *)it);
    memset(it, 0, 40);
    NuListAppend(&ob->items, (NULISTLNK *)it);
    it->f27 |= 1;
    it->type = t;
    FUN_005edb90((Unk5edb90Id *)&it->w3, WORLD, (char *)blowup);
    it->f24 = t->ffa;
    if (def != 0)
      it->f25 |= 1;
    if (*(i8 *)(o + 0x24c) != -1) {
      if (f > 0.0f)
        it->f20 = f;
      else
        it->f20 = it->type->f40;
    }
    if (((held != 0 || current != 0) &&
         Unk_005f3f00(o, (u8 *)it, current, 0) != 0) ||
        FUN_005f3b10(o, (u8 *)it, 1) != 0) {
      if (it->anim != 0)
        it->w7 = it->anim->f1c;
      FUN_005f13d0((Unk5f13d0Obj *)obj);
      if ((it->type->flags & 0x8000) != 0 && it->type->ff8 != -1) {
        if (*(i16 *)(o + 0xb54) != -1) {
          DeletePlatinst(*(i16 *)(o + 0xb54));
          *(i16 *)(o + 0xb54) = -1;
          o[0xb57] = 0;
        }
        i32 idx;
        if (it->anim != 0)
          idx = ob->f54->f24->f1dc[it->anim->id];
        else
          idx = ob->f54->f24->f208;
        if (idx != -1 && ob->f50->f14[idx] != 0) {
          *(i16 *)(o + 0xb54) =
              NewPlatPickupInst(o + idx * 0x40 + 0xb98, it->type->ff8);
          if (*(i16 *)(o + 0xb54) != -1) {
            PlatInstRotate(*(i16 *)(o + 0xb54), 1);
            o[0xb57] = 1;
          }
        }
      }
      return (PLAYERITEM_s *)it;
    }
  }
  return 0;
}

struct Unk5f4550Anim {
  i16 id;
};
struct Unk5f4550Sub24 {
  char pad0[0x1dc];
  i8 f1dc[0x2c];
  i8 f208;
};
struct Unk5f4550Sub54 {
  char pad0[0x24];
  Unk5f4550Sub24 *f24;
};
struct Unk5f4550Sub50 {
  char pad0[0x14];
  i32 f14[1];
};
struct Unk5f4550Type {
  u32 pad0[0x30 / 4];
  u64 flags;
};
struct Unk5f4550Item {
  NULISTLNK link;
  Unk5f4550Type *type;
  u32 pad0c[(0x14 - 0xc) / 4];
  Unk5f4550Anim *f14;
  u32 pad18[(0x26 - 0x18) / 4];
  u8 pad24[2];
  u8 state;
};
struct Unk5f4550Obj {
  char pad0[0x50];
  Unk5f4550Sub50 *f50;
  Unk5f4550Sub54 *f54;
  char pad58[0x80 - 0x58];
  nuvec_s f80;
  char pad8c[0xbc8 - 0x8c];
  char fbc8[1];
};

// FUNCTION: LEGOBATMAN 0x005f4550
i32 FUN_005f4550(Unk5f4550Obj *a, u8 *b, i32 c) {
  if (a != 0 && b != 0) {
    nuvec_s v;
    nuvec_s *pv = 0;
    Unk5f4550Item *best = 0;
    if ((*(u32 *)(b + 0x140c) & 0x80000000) == 0 && b[0x24c] == 0xff) {
      NULISTHDR *list = (NULISTHDR *)(b + 0xb18);
      Unk5f4550Item *node = (Unk5f4550Item *)NuListGetHead(list);
      Unk5f4550Item *next;
      for (; node != 0; node = next) {
        next = (Unk5f4550Item *)NuListGetNext(list, &node->link);
        if (node->state == 2 && (node->type->flags & 0x8000000000ull) == 0 &&
            PlayerItems_DontPickUpItemType(
                (GameObject_s *)a, (PLAYERITEMTYPE_s *)node->type) == 0) {
          if (c != -1) {
            u64 m = (u64)(i64)c;
            if ((node->type->flags & m) != m)
              continue;
          }
          if (best == 0 || (node->type->flags & 1) != 0)
            best = node;
        }
      }
      if (best != 0) {
        Unk5f4550Anim *an = best->f14;
        Unk5f4550Obj *ob = (Unk5f4550Obj *)b;
        i32 i1;
        if (an != 0)
          i1 = ob->f54->f24->f1dc[an->id];
        else
          i1 = ob->f54->f24->f208;
        nuvec_s *p1;
        if (i1 != -1 && ob->f50->f14[i1] != 0)
          p1 = (nuvec_s *)(ob->fbc8 + i1 * 0x40);
        else
          p1 = &ob->f80;
        i32 i2;
        if (an != 0)
          i2 = a->f54->f24->f1dc[an->id];
        else
          i2 = a->f54->f24->f208;
        nuvec_s *p2;
        if (i2 != -1 && a->f50->f14[i2] != 0)
          p2 = (nuvec_s *)(a->fbc8 + i2 * 0x40);
        else
          p2 = &a->f80;
        if (FUN_005f14c0(p1, p2, &v) != 0)
          pv = &v;
        i32 d = PlayerItems_DropItem((GameObject_s *)b, (PLAYERITEM_s *)best, 1,
                                     pv);
        if (d != 0)
          SetUnk5f06a0Field238((Unk5f06a0View *)d, (i32)a);
        return d;
      }
    }
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00960584
extern i8 g_unk00960584b;
extern "C" void PlatOnOff(i32 index, i32 enabled);
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;
struct Unk5f4730Anim {
  char pad0[0xce];
  i16 sce;
  char padd0[2];
  i16 sd2;
  char padd4[0xde - 0xd4];
  i16 sde;
};
struct Unk5f4730Inner {
  char pad0[0x106];
  i8 b106;
};
struct Unk5f4730Gizmo {
  char pad0[8];
  Unk5f4730Anim *anim;
  char padc[0x27 - 0xc];
  u8 b27;
  char pad28[0xa0 - 0x28];
  u32 fa0;
  char pada4[0xb0 - 0xa4];
  Unk5f4730Inner *fb0;
  char padb4[0x122 - 0xb4];
  u16 f122;
};
struct Unk5f4730Ctl {
  char pad0[8];
  u32 f8;
  char padc[0x28 - 0xc];
  f32 f28;
};
struct Unk5f4730Info {
  char pad0[0xa0];
  f32 fa0;
};
struct Unk5f4730Mid {
  char pad0[0x24];
  Unk5f4730Info *p24;
};
struct Unk5f4730Obj {
  char pad0[0x50];
  void *p50;
  Unk5f4730Mid *p54;
  u16 w58;
  u16 w5a;
  char pad5c[0x68 - 0x5c];
  nuvec_s vel;
  char pad74[0xa8 - 0x74];
  f32 fa8;
  char pada8[0x1fc - 0xac];
  u32 f1fc;
  char pad200[0x246 - 0x200];
  u16 w246;
  char pad248[0x98c - 0x248];
  f32 f98c;
  char pad990[0x998 - 0x990];
  f32 f998;
  char pad99c[0x9b8 - 0x99c];
  void *p9b8;
  Unk5f4730Gizmo *p9bc;
  char pad9c0[0x9d0 - 0x9c0];
  i16 s9d0;
  char pad9d2[0x9d9 - 0x9d2];
  u8 b9d9;
  char pad9da;
  i8 b9db;
  char pad9dc[0x9e4 - 0x9dc];
  u32 f9e4;
  char pad9e8[0xb54 - 0x9e8];
  i16 sb54;
  char padb56;
  u8 bb57;
  char padb58[0x112c - 0xb58];
  Unk5f4730Ctl *p112c;
  char pad1130[0x15b0 - 0x1130];
  i16 s15b0;
};

// FUNCTION: LEGOBATMAN 0x005f4730
static void FUN_005f4730(Unk5f4730Obj *o) {
  i32 ready = 0;
  if (*(i32 *)&g_unk00960584b != -1 && o->b9db == *(i32 *)&g_unk00960584b) {
    f32 reach = o->p54->p24->fa0 * o->fa8;
    f32 dist = o->vel.x * o->vel.x + o->vel.y * o->vel.y + o->vel.z * o->vel.z;
    if (dist <= reach * reach) {
      PlatOnOff(o->sb54, 1);
      o->bb57 = 1;
    } else {
      PlatOnOff(o->sb54, 0);
      o->bb57 = 0;
      if (!(o->f1fc & 0x80))
        ready = 1;
    }
    if (o->b9d9 == 0) {
      f32 af;
      f32 *ap;
      if (o->p9bc != 0 && Unk5f1f20((Unk5f1f20View *)o->p9bc) == 0) {
        o->p9bc = 0;
        o->b9db = -1;
        return;
      }
      o->f98c = o->f98c - FRAMETIME;
      af = AnimListFrame((CHARACTERMODEL_s *)o->p50, o->s9d0, 0);
      ap = AnimPlaying((ANIMPACKET_s *)((char *)o + 8), o->s9d0, 1, 0);
      if ((af > 1.0f && ap != 0 && *ap >= af) || o->f98c <= 0.0f) {
        Unk5f4730Gizmo *g = o->p9bc;
        if (g != 0) {
          PLAYERITEMTYPE_s *t = PlayerItemType_FindFromIx(g->fb0->b106);
          if (t != 0) {
            void *item =
                PlayerItems_AddItem((GameObject_s *)o, t, (GIZMOBLOWUP_s *)g, 1,
                                    1, 0, *(f32 *)((char *)t + 0x40));
            if (item != 0) {
              o->p9b8 = item;
              o->p9bc->fa0 |= 0x20000000;
              o->p9bc->f122 |= 1;
              GizmoBlowupBlowup((GIZMOBLOWUP_s *)o->p9bc, 0, 7, -1, 0, 1);
              o->p9bc = 0;
            }
          }
        }
      }
      if (o->f98c <= 0.0f) {
        Unk5f4730Gizmo *n = (Unk5f4730Gizmo *)o->p9b8;
        o->p9bc = n;
        if (n == 0) {
          o->b9db = -1;
          return;
        }
        o->b9d9 = 1;
        o->s9d0 = n->anim->sce;
        o->f998 = 0.1f;
        o->w58 = o->w246;
        o->w5a = o->w246;
      }
    } else if (o->b9d9 == 1) {
      Unk5f4730Gizmo *g = o->p9bc;
      if (g == 0 || !(g->b27 & 1) || g->anim == 0) {
        o->b9db = -1;
        return;
      }
      if (ready == 0 && !(o->p112c->f8 & g_unk0095f730)) {
        if (o->f998 > 0.0f) {
          o->f998 = o->f998 - FRAMETIME;
        } else {
          i32 anim;
          if (o->p112c->f28 > 0.0f) {
            anim = g->anim->sde;
          } else {
            anim = g->anim->sce;
            o->w58 = o->w246;
            o->w5a = o->w246;
          }
          if (anim != o->s9d0) {
            o->f998 = 0.2f;
            o->s9d0 = anim;
          }
        }
        return;
      }
      o->b9d9 = 2;
      i16 sd2 = g->anim->sd2;
      o->s9d0 = sd2;
      o->f9e4 &= ~0x40;
      o->f98c = AnimDuration(o->s15b0, o->s9d0, 0.0f, 0.0f, 1);
      if (o->f98c <= 0.0f)
        o->f98c = 0.5f;
    } else if (o->b9d9 == 2) {
      f32 af;
      f32 *ap;
      o->f98c = o->f98c - FRAMETIME;
      af = AnimListFrame((CHARACTERMODEL_s *)o->p50, o->s9d0, 0);
      ap = AnimPlaying((ANIMPACKET_s *)((char *)o + 8), o->s9d0, 1, 0);
      if ((af > 1.0f && ap != 0 && *ap >= af) || o->f98c <= 0.0f) {
        Unk5f4730Gizmo *g = o->p9bc;
        if (g != 0 && (g->b27 & 1)) {
          if (PlayerItems_DropItem((GameObject_s *)o, (PLAYERITEM_s *)g, 0, 0))
            o->p9bc = 0;
        }
      }
      if (o->f98c <= 0.0f)
        o->b9db = -1;
    }
  }
}

// Keeps FUN_005f2270 alive and static until its caller (0x005f56d0) is in
// this file.
u8 *Unk_InlineUser_005f2270(u8 *obj, u8 *only) {
  return FUN_005f2270(obj, only);
}

// Keeps FUN_005f4730 alive and static until its caller (0x005f56d0) is in
// this file.
void Unk_InlineUser_005f4730(Unk5f4730Obj *o) { FUN_005f4730(o); }

struct Unk5f4b50Slot {
  PLAYERITEMTYPE_s *type;
  u32 id;
  u32 f4;
  f32 f8;
  u16 fc;
  i16 player;
  u16 flags;
  u16 pad16;
};
struct Unk5f4b50Obj {
  char pad0[0x1fc];
  u32 f1fc;
  char pad200[0x9bc - 0x200];
  void *f9bc;
  char pad9c0[0x9d9 - 0x9c0];
  u8 b9d9;
  char pad9da;
  i8 b9db;
};
struct Unk5f4b50Type {
  char pad0[0x30];
  u64 flags;
};
struct Unk5f4b50Node {
  char pad0[8];
  Unk5f4b50Type *type;
};
struct Unk5f4b50Res {
  char pad0[0xc];
  u32 fc;
  u32 f10;
};
// GLOBAL: LEGOBATMAN 0x00960584
extern i8 g_unk00960584b;

// FUNCTION: LEGOBATMAN 0x005f4b50
void FUN_005f4b50(Unk5edc20World *world) {
  Unk5f4b50Slot *slot = (Unk5f4b50Slot *)g_unk00ac9ce8;
  for (i32 i = 0; i < 32; i++, slot++) {
    u32 *id = &slot->id;
    if (slot->flags & 1) {
      char *item = FUN_005edc20(world, id);
      if (g_unk00aca008 != 0 && slot->player != -1) {
        GameObject_s *obj = (GameObject_s *)Player[slot->player];
        Unk5f4b50Res *r = (Unk5f4b50Res *)PlayerItems_AddItem(
            obj, slot->type, (GIZMOBLOWUP_s *)item, (slot->flags >> 2) & 1,
            (slot->flags >> 3) & 1, 0, slot->f8);
        if (r != 0) {
          r->fc = *id;
          r->f10 = slot->f4;
        }
      }
      if (item != 0)
        *(u32 *)(item + 0xa0) |= 0x20000000;
    }
  }
  if (g_unk00aca008 == 0) {
    i32 i;
    char *base = (char *)g_unk00ab364c;
    for (i = 0; i < HIGHGAMEOBJECT; i++) {
      char *e = base + i * 0x1648;
      if ((e[0x1fc] & 1) && (i8)e[0x24c] == -1) {
        NULISTHDR *list = (NULISTHDR *)(e + 0xb18);
        NULISTLNK *node = NuListGetHead(list);
        while (node != 0) {
          char *item = FUN_005edc20(world, (u32 *)((char *)node + 0xc));
          if (item != 0)
            *(u32 *)(item + 0xa0) |= 0x20000000;
          node = NuListGetNext(list, node);
        }
      }
    }
  }
  for (i32 j = 0; j < 8; j++) {
    Unk5f4b50Obj *p = (Unk5f4b50Obj *)Player[j];
    if (p != 0 && (p->f1fc & 1)) {
      FUN_005f13d0((Unk5f13d0Obj *)p);
      if (p->f1fc & 0x1000) {
        NULISTHDR *list = (NULISTHDR *)((char *)p + 0xb18);
        NULISTLNK *node = NuListGetHead(list);
        while (node != 0) {
          if (((Unk5f4b50Node *)node)->type->flags & 0x8000) {
            p->b9db = g_unk00960584b;
            p->b9d9 = 1;
            p->f9bc = node;
            break;
          }
          node = NuListGetNext(list, node);
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005f4d80
static void FUN_005f4d80(GameObject_s *obj, int flag, int arg) {
  NULISTHDR *list = (NULISTHDR *)((u8 *)obj + 0xb18);
  NULISTLNK *next;
  for (NULISTLNK *n = NuListGetHead(list); n != 0; n = next) {
    PLAYERITEM_s *node = (PLAYERITEM_s *)n;
    next = NuListGetNext(list, n);
    if (!(*((u8 *)node + 0x27) & 2)) {
      if (flag != 0) {
        if (*((char *)obj + 0x9db) != g_playeritem_960550 ||
            *((u8 *)obj + 0x9d9) != 4) {
          Unk_005f3ca0(obj, node, 1, arg);
        } else if (*(PLAYERITEM_s **)((char *)obj + 0x9bc) != node)
          Unk_005f3ca0(obj, node, 0, arg);
      } else
        Unk_005f3ca0(obj, node, 0, arg);
    }
  }
}

struct Unk5f52c0Inner {
  char pad0[0x1cc];
  short ix;
};
struct Unk5f52c0Mid {
  char pad0[0x24];
  Unk5f52c0Inner *inner;
};
struct Unk5f52c0Obj {
  char pad0[0x54];
  Unk5f52c0Mid *mid;
};
i32 CurrentAnim(ANIMPACKET_s *packet);
// GLOBAL: LEGOBATMAN 0x0096214c
extern f32 g_unk0096214c;
// GLOBAL: LEGOBATMAN 0x00962150
extern i32 g_unk00962150;
// GLOBAL: LEGOBATMAN 0x00960584
extern i8 g_unk00960584b;
struct Unk63a200Ent;
// GLOBAL: LEGOBATMAN 0x00942cb0
extern Unk63a200Ent *g_unk00942cb0;
struct Unk5f4e00Seek {
  char pad0[0x1c];
  f32 f1c;
};
struct Unk5f4e00Type {
  char pad0[4];
  u32 f4;
  char pad8[0x30 - 8];
  u64 flags;
  f32 f38;
  char pad3c[4];
  f32 f40;
  char pad44[0x5c - 0x44];
  Unk5f4e00Seek f5c;
};
struct Unk5f4e00Node {
  char pad0[8];
  Unk5f4e00Type *type;
  u32 fc;
  char pad10[4];
  Unk5f4e00Seek *p14;
  f32 f18;
  f32 f1c;
  f32 f20;
  u8 b24;
  u8 b25;
  u8 b26;
  u8 b27;
};
struct Unk5f4e00Slot {
  char pad0[4];
  u32 f4;
};
struct Unk5f4e00Mid {
  char pad0[8];
  Unk5f4e00Slot **slots;
};
struct Unk5f4e00Cfg {
  char pad0[0x24];
  struct Unk5f4e00Cfg2 *p24;
};
struct Unk5f4e00Cfg2 {
  char pad0[0x148];
  u32 f148;
};
struct Unk5f4e00Obj {
  char pad0[0x3e];
  i16 s3e;
  char pad40[0x50 - 0x40];
  Unk5f4e00Mid *p50;
  Unk5f4e00Cfg *p54;
  char pad58[0x24c - 0x58];
  u8 b24c;
  char pad24d[0x9bc - 0x24d];
  Unk5f4e00Node *p9bc;
  char pad9c0[0x9d9 - 0x9c0];
  u8 b9d9;
  char pad9da;
  i8 b9db;
  char pad9dc[0xb20 - 0x9dc];
  Unk5f4e00Node *pb20;
  char padb24[0xb48 - 0xb24];
  u32 fb48;
  u32 fb4c;
};

// STUB: LEGOBATMAN 0x005f4e00
void FUN_005f4e00(GameObject_s *obj) {
  u8 *o = (u8 *)obj;
  Unk5f4e00Obj *ob = (Unk5f4e00Obj *)obj;
  NULISTHDR *list = (NULISTHDR *)(o + 0xb18);
  Unk5f4e00Node *n;
  Unk5f4e00Node *next;
  Unk005f2190Mtx loc;
  i32 flag = 0;
  i32 count = 0;
  if (!(ob->p54->p24->f148 & 0x80000000)) {
    i32 ca = CurrentAnim((ANIMPACKET_s *)(o + 8));
    if (ca != -1) {
      Unk5f4e00Slot **slot = &ob->p50->slots[ca];
      if (ob->p50->slots[ca] != 0 && ((*slot)->f4 & 0x100000)) {
        flag = 1;
        FUN_005f4d80(obj, 0, 1);
      }
    }
    for (n = (Unk5f4e00Node *)NuListGetHead(list); n != 0; n = next) {
      count++;
      next = (Unk5f4e00Node *)NuListGetNext(list, (NULISTLNK *)n);
      n->b27 &= 0xfd;
      if (0.0f < n->f20) {
        f32 t = n->f20 - FRAMETIME;
        n->f20 = t;
        if (!(t > 0.0f)) {
          n->f20 = 0.0f;
          FUN_005f2190((Unk005f2190Obj *)obj, (Unk005f2190Item2 *)n, &loc);
          u64 tf = n->type->flags;
          if (tf & 0x1000) {
            PlayerItem_ReleaseBlowup(&n->fc, 1);
            if (g_unk00aca004 != 0)
              g_unk00aca004((Unk5f2ad0Type *)n->type, (Unk5f2ad0Obj *)&loc, 0);
            PlayerItems_RemoveItem(obj, (PLAYERITEM_s *)n, 1);
          } else if (tf & 0x80) {
            PlayerItems_DropItem(obj, (PLAYERITEM_s *)n, 0, 0);
          }
        }
      }
    }
    for (n = (Unk5f4e00Node *)NuListGetHead(list); n != 0; n = next) {
      next = (Unk5f4e00Node *)NuListGetNext(list, (NULISTLNK *)n);
      u32 busy = (u32)n->type->flags & 0x8000;
      i32 cur = *(i32 *)&g_unk00960584b;
      if (busy != 0 && (i32)ob->b9db != cur) {
        PlayerItems_DropItem(obj, (PLAYERITEM_s *)n, 0, 0);
        continue;
      }
      if (cur != -1 && (i32)ob->b9db == cur && busy == 0) {
        f32 step = g_unk0096214c * FRAMETIME;
        n->f1c = SeekLinearF(n->f1c, 0.0f, step);
      } else {
        i32 sel = ob->b9db;
        i32 act = *(i32 *)&g_unk00960550;
        if (ob->b9db == act && ob->b9d9 == 4 && ob->p9bc == n)
          goto seek_done;
        if (sel == act && ob->b9d9 == 5 && ob->p9bc == n)
          goto seek_done;
        {
          f32 step = g_unk0096214c * FRAMETIME;
          f32 target = 0.0f;
          if (n->p14 != 0)
            target = n->p14->f1c;
          n->f1c = SeekLinearF(n->f1c, target, step);
        }
      }
    seek_done:
      if (g_unk00aca000 != 0)
        g_unk00aca000((i32)obj, (i32)n, o + 0xb8, n->type, n->f20, 0, count);
      if (flag != 0)
        continue;
      switch (n->b26) {
      case 1:
        if ((i32)ob->b9db == *(i32 *)&g_unk00960550 && ob->b9d9 == 4 &&
            ob->p9bc == n)
          break;
        if (FUN_005f3b10((u8 *)obj, (u8 *)n, 1) == 0) {
          n->b26 = 2;
          FUN_005f11e0(o);
        }
        break;
      case 2:
        if (g_unk00aca8f8 != 0 &&
            ((n->b25 & 1) || ((u32)n->type->flags & 0x2020001))) {
          Unk_005f3ca0((GameObject_s *)obj, (PLAYERITEM_s *)n, 1, 1);
          break;
        }
        if (0.0f < g_playeritem_962148 && ((u32)n->type->flags & 1) &&
            !(n->b25 & 1) && n->b24 == 0) {
          f32 t = n->f18 - FRAMETIME;
          n->f18 = t;
          if (!(t > 0.0f))
            PlayerItems_DropItem(obj, (PLAYERITEM_s *)n, 0, 0);
          break;
        }
        if (ob->b24c != 0xff && 0.0f < n->type->f38) {
          f32 t = n->f18 - FRAMETIME;
          n->f18 = t;
          if (!(t > 0.0f) &&
              (((u32 *)g_unk00942cb0)[ob->s3e * 2 + 1] & 0x200) &&
              g_unk00962150 != 0 && 0.0f == n->type->f40) {
            n->f18 = 0.0f;
            Unk_005f3ca0((GameObject_s *)obj, (PLAYERITEM_s *)n, 1, 0);
          }
        }
        break;
      case 3:
        if ((i32)ob->b9db == *(i32 *)&g_unk00960550 && ob->b9d9 == 5 &&
            ob->p9bc == n)
          break;
        n->b26 = 2;
        FUN_005f11e0(o);
        n->p14 = &n->type->f5c;
        n->f18 = n->type->f38;
        break;
      }
    }
    if (ob->pb20 != 0) {
      if (ob->pb20->type == 0 || ob->pb20->b26 == 0)
        ob->pb20 = 0;
    }
    if (ob->pb20 == 0) {
      n = (Unk5f4e00Node *)NuListGetHead(list);
      for (; n != 0; n = (Unk5f4e00Node *)NuListGetNext(list, (NULISTLNK *)n)) {
        if (n->b26 == 2) {
          ob->pb20 = n;
          break;
        }
      }
    }
    FUN_005f11e0(o);
    ob->fb48 = 0;
    ob->fb4c = 0;
  }
}

struct Unk5f52c0Type {
  char pad0[0x40];
  f32 f40;
};
PLAYERITEM_s *PlayerItems_AddItem(GameObject_s *obj, PLAYERITEMTYPE_s *type,
                                  GIZMOBLOWUP_s *blowup, i32 held, i32 current,
                                  i32 def, f32 f);

// FUNCTION: LEGOBATMAN 0x005f52c0
void FUN_005f52c0(GameObject_s *obj, i32 current) {
  PLAYERITEMTYPE_s *type =
      PlayerItemType_FindFromIx(((Unk5f52c0Obj *)obj)->mid->inner->ix);
  if (type != 0) {
    NULISTHDR *list = (NULISTHDR *)((u8 *)obj + 0xb18);
    PLAYERITEM_s *node = (PLAYERITEM_s *)NuListGetHead(list);
    PLAYERITEM_s *next;
    for (; node != 0; node = next) {
      next = (PLAYERITEM_s *)NuListGetNext(list, &node->link);
      if (type == node->type) {
        PlayerItems_RemoveItem(obj, node, 1);
      }
    }
    PlayerItems_AddItem(obj, type, 0, 1, current, 1,
                        ((Unk5f52c0Type *)type)->f40);
  }
}

struct Unk5f5350Inner {
  char pad0[0x106];
  i8 f106;
};
struct Unk5f5350TgtA {
  char pad0[0x58];
  nuvec_s pos;
  char pad64[0xa8 - 0x64];
  u8 fa8;
  char pada9[0xb0 - 0xa9];
  Unk5f5350Inner *fb0;
};
struct Unk5f5350Type {
  char pad0[0x30];
  u64 flags;
  char pad38[0xc8 - 0x38];
  i16 fc8;
  char padca[6];
  u16 fd0;
};
struct Unk5f5350TgtB {
  char pad0[0x30];
  nuvec_s pos;
  char pad3c[0x244 - 0x3c];
  Unk5f5350Type *f244;
};
struct Unk5f5350Sub {
  char pad0[0x148];
  i32 f148;
};
struct Unk5f5350Mid {
  char pad0[0x24];
  Unk5f5350Sub *f24;
};
struct Unk5f5350Obj {
  char pad0[0x54];
  Unk5f5350Mid *f54;
  char pad58[2];
  u16 ang;
  f32 f5c;
  char pad60[4];
  f32 f64;
  char pad68[0x84 - 0x68];
  f32 f84;
  char pad88[0x98c - 0x88];
  f32 f98c;
  char pad990[0x9bc - 0x990];
  void *f9bc;
  char pad9c0[0x9d0 - 0x9c0];
  i16 f9d0;
  char pad9d2[0x9d9 - 0x9d2];
  u8 f9d9;
  char pad9da;
  u8 f9db;
  char pad9dc[0x9e1 - 0x9dc];
  u8 f9e1;
  char pad9e2[2];
  u32 f9e4;
  char pad9e8[0x1418 - 0x9e8];
  u32 f1418;
  char pad141c[0x15b0 - 0x141c];
  i16 f15b0;
};
// GLOBAL: LEGOBATMAN 0x00963238
extern i32 g_unk00963238;
// GLOBAL: LEGOBATMAN 0x00961ab0
extern i16 g_unk00961ab0;
// GLOBAL: LEGOBATMAN 0x00961ab4
extern i16 g_unk00961ab4;
// GLOBAL: LEGOBATMAN 0x00961ab8
extern i16 g_unk00961ab8;
// GLOBAL: LEGOBATMAN 0x00961abc
extern i16 g_unk00961abc;

static __forceinline f32 Unk5f5350Dur(Unk5f5350Obj *o) {
  return AnimDuration(o->f15b0, o->f9d0, 0.0f, 0.0f, 1);
}

// STUB: LEGOBATMAN 0x005f5350
i32 FUN_005f5350(GameObject_s *obj, Unk5f5350TgtA *a, Unk5f5350TgtB *b) {
  Unk5f5350Obj *o = (Unk5f5350Obj *)obj;
  u32 fl = o->f54->f24->f148;
  if ((fl & 0x80000000) != 0)
    return 0;
  Unk5f5350Type *t;
  nuvec_s *pos;
  f32 dur;
  if (a != 0) {
    i8 ix = a->fb0->f106;
    t = (Unk5f5350Type *)PlayerItemType_FindFromIx(ix);
    if (t == 0)
      return 0;
    nuvec_s *p = &a->pos;
    if (ix == -1 || (a->fa8 & 4) == 0)
      return 0;
    if ((fl & 0x200) != 0 && (o->f1418 & 0x400000) == 0 &&
        (t->flags & 0x200000) != 0)
      return 0;
    if ((t->flags & 0x8000) != 0) {
      o->f9db = g_unk00960584b;
      o->f9e4 &= 0xf7ffffff;
      o->f9d9 = 0;
      o->f9bc = a;
      o->f9e1 = 0;
      if (g_unk00963238 != -1 && t->fc8 == g_unk00963238)
        o->f9e1 = 1;
      o->f9d0 = t->fd0;
      o->ang = NuAtan2D(p->x - o->f5c, a->pos.z - o->f64);
      o->f9e4 &= 0xffffffbf;
      dur = Unk5f5350Dur(o);
      o->f98c = dur;
      if (dur <= 0.0f)
        o->f98c = 0.5f;
      return 1;
    }
    if (PlayerItems_CanAddItem_005f3e70(obj, (Unk5f3e70Type *)t, 0) == 0)
      return 0;
    pos = p;
    o->f9db = g_unk00960550;
    o->f9d9 = 0;
    o->f9bc = a;
    o->ang = NuAtan2D(pos->x - o->f5c, a->pos.z - o->f64);
  } else {
    if (b == 0 || (t = b->f244) == 0)
      return 0;
    pos = &b->pos;
    if (PlayerItems_CanAddItem_005f3e70(obj, (Unk5f3e70Type *)t, 0) == 0)
      return 0;
    o->f9db = g_unk00960550;
    o->f9d9 = 1;
    o->f9bc = b;
    o->ang = NuAtan2D(pos->x - o->f5c, b->pos.z - o->f64);
  }
  if ((t->flags & 0x8000) != 0) {
    o->f9d0 = t->fd0;
  } else if (pos && pos->y > o->f84) {
    if ((t->flags & 0x400) != 0)
      o->f9d0 = g_unk00961ab8;
    else
      o->f9d0 = g_unk00961ab0;
  } else {
    if ((t->flags & 0x400) != 0)
      o->f9d0 = g_unk00961abc;
    else
      o->f9d0 = g_unk00961ab4;
  }
  o->f9e4 &= 0xffffffbf;
  o->f98c = AnimDuration(o->f15b0, o->f9d0, 0.0f, 0.0f, 1);
  if (o->f98c <= 0.0f)
    o->f98c = 0.5f;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005f5680
void FUN_005f5680(GameObject_s *obj) {
  if (*((u8 *)obj + 0x24c) == 0xff)
    PlayerItems_DropItems(obj, (unsigned __int64)-1, 0x20000000, 1, 1);
  else
    PlayerItems_DropItems(obj, 0x8001, 0x20000000, 0, 0);
}

struct PIItemType {
  char pad0[0x30];
  u64 flags; // 0x30
  f32 f38;   // 0x38
  char pad3c[4];
  f32 f40; // 0x40
  char pad44[0x5c - 0x44];
  Unk5f4e00Seek held_seek; // 0x5c
  char pad7c[0x9c - 0x7c];
  f32 holstered_scale; // 0x9c
  char pada0[0xca - 0xa0];
  u16 throw_anim; // 0xca
  u16 swing_anim; // 0xcc
  char padce[0xf4 - 0xce];
  u16 hit_sfx; // 0xf4
  char padf6[0xfd - 0xf6];
  u8 bfd;   // 0xfd
  u8 index; // 0xfe
};
struct PIItemId {
  u32 flags;
  u32 plug_flags;
};
struct PIItem {
  NULISTLNK link;
  PIItemType *type;    // 0x08
  PIItemId id;         // 0x0c
  Unk5f4e00Seek *seek; // 0x14
  f32 f18;             // 0x18
  f32 scale;           // 0x1c
  f32 f20;             // 0x20
  u8 b24;              // 0x24
  u8 b25;              // 0x25
  u8 state;            // 0x26, 2 in the hand
  u8 b27;              // 0x27, 1 valid, 2 in use
};
struct PIBlowup {
  char pad0[0x68];
  f32 f68; // 0x68
  char pad6c[0x74 - 0x6c];
  f32 f74; // 0x74
  char pad78[0xa0 - 0x78];
  u32 flags; // 0xa0
  u8 ba4;    // 0xa4
  char pada5[0xb0 - 0xa5];
  Unk5f5350Inner *kind; // 0xb0
  char padb4[0x122 - 0xb4];
  u16 f122; // 0x122
};
struct PIPart {
  char pad0[0x148];
  u8 b148; // 0x148
  char pad149[0x1c4 - 0x149];
  void *f1c4; // 0x1c4
  char pad1c8[0x21c - 0x1c8];
  f32 f21c; // 0x21c
  char pad220[0x230 - 0x220];
  u32 id; // 0x230
  char pad234[0x244 - 0x234];
  PIItemType *type; // 0x244
};
struct PIPlug {
  char pad0[0x10];
  nuvec_s pos; // 0x10
  char pad1c[0x22 - 0x1c];
  u16 plug_flags; // 0x22
  char pad24[0x2c - 0x24];
  i16 plugged; // 0x2c
  char pad2e[0x40 - 0x2e];
  f32 radius; // 0x40
  char pad44[0x8b - 0x44];
  u8 b8b; // 0x8b
};
struct PITargets {
  GameObject_s *opponent;
  PIBlowup *blowup;
  void *p8;
  void *part;
};
struct PIPad {
  nupad_s *pad;
  char pad4[0x28 - 4];
  f32 stick; // 0x28
};
struct PIModel {
  char pad0[0xc];
  void **anims; // 0x0c
};
struct PIObj {
  char pad0[8];
  char anim_packet[0x50 - 8]; // 0x08
  PIModel *model;             // 0x50
  Unk5f4e00Cfg *config;       // 0x54
  char pad58[2];
  u16 angle;   // 0x5a
  nuvec_s pos; // 0x5c
  char pad68[0x80 - 0x68];
  nuvec_s collision_position; // 0x80
  char pad8c[0x17c - 0x8c];
  f32 f17c; // 0x17c
  char pad180[0x188 - 0x180];
  f32 f188; // 0x188
  char pad18c[0x1fc - 0x18c];
  u8 flags; // 0x1fc
  char pad1fd[0x24d - 0x1fd];
  u8 ground_flags; // 0x24d
  char pad24e[0x98c - 0x24e];
  f32 timer; // 0x98c
  char pad990[0x9a8 - 0x990];
  PITargets targets; // 0x9a8
  PIPlug *plug;      // 0x9b8
  void *item;        // 0x9bc, item, blowup or part
  char pad9c0[0x9d0 - 0x9c0];
  i16 anim; // 0x9d0
  char pad9d2[0x9d9 - 0x9d2];
  u8 stage; // 0x9d9
  char pad9da;
  i8 context; // 0x9db
  char pad9dc[0x9e1 - 0x9dc];
  i8 b9e1; // 0x9e1
  char pad9e2[2];
  u32 f9e4; // 0x9e4
  char pad9e8[0xb18 - 0x9e8];
  NULISTHDR items;  // 0xb18
  PIItem *current;  // 0xb20
  void *aim_target; // 0xb24
  u8 aim_type;      // 0xb28
  char padb29[0xb38 - 0xb29];
  u64 item_flags; // 0xb38
  char padb40[0xb48 - 0xb40];
  u64 thrown; // 0xb48
  char padb50[0xb64 - 0xb50];
  void *queued; // 0xb64
  char padb68[0xb82 - 0xb68];
  u8 queued_type; // 0xb82
  char padb83;
  f32 fb84; // 0xb84
  char padb88[0x112c - 0xb88];
  PIPad *pad; // 0x112c
  char pad1130[0x1418 - 0x1130];
  u32 f1418; // 0x1418
  char pad141c[0x1420 - 0x141c];
  u8 b1420; // 0x1420
  char pad1421[0x15b0 - 0x1421];
  i16 character; // 0x15b0
};

#define PIOBJ(object) ((PIObj *)(object))

// GLOBAL: LEGOBATMAN 0x00961990
extern i16 g_unk00961990;
// GLOBAL: LEGOBATMAN 0x00961aac
extern i16 g_unk00961aac;
// GLOBAL: LEGOBATMAN 0x00961ad8
extern i16 g_unk00961ad8;
// GLOBAL: LEGOBATMAN 0x00962170
extern f32 g_unk00962170;
// GLOBAL: LEGOBATMAN 0x00962174
extern f32 g_unk00962174;
// GLOBAL: LEGOBATMAN 0x00965604
extern f32 g_unk00965604;

struct PART_s;
struct CONTEXTOPPONENT;
struct Unk0062bf50;
struct Unk0062bff0Obj;
struct Unk0062bff0Target;
struct Unk0062c0f0Obj;
struct Unk0062c0f0Target;
struct Unk0062c160Obj;
struct Unk0062c160Target;
struct ViewA_005a7d20;
struct ViewB_005a7d20;

i32 IsUnk0062bf50Clear(Unk0062bf50 *p, i32 item);
Unk0062bff0Target *FUN_0062bff0(Unk0062bff0Obj *o);
Unk0062c0f0Target *FUN_0062c0f0(Unk0062c0f0Obj *o);
Unk0062c160Target *FUN_0062c160(Unk0062c160Obj *o);
i32 Unk_0062c5b0(char *obj);
void FUN_0062c880(char *obj, i32 item, i32 flag);
i32 ObjLandReady(char *obj);
void KillPart(PART_s *part, i32 reason);
void FUN_005a7d20(ViewA_005a7d20 *a, ViewB_005a7d20 *b);
i32 FUN_004c56e0(char *obj);
void NewBuzz(nupad_s *pad, f32 duration, i32);
void NewRumble(nupad_s *pad, f32 strength, i32);
void ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage,
               i32 flags, i32 a, i32 b);
i32 ObjOpponentStillThere(GameObject_s *object, GameObject_s *opponent,
                          f32 range);
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void SelectOpponent(GameObject_s *obj, f32 range, f32 extra_radius, i32 mode,
                    i32 gizmo_first, CONTEXTOPPONENT *ctx, u32 flags);

// The carried items' move and its buttons. While the move runs it steps the
// stage: 0 / 1 pick up a blowup / a part, 2 throw, 3 swing, 4 put away, 5 take
// out, 6 put into a plug, 7 hand over. Otherwise mode 0 plugs or swings the
// held item, mode 1 aims and throws, mode 2 swaps between the hand and the
// back.
// STUB: LEGOBATMAN 0x005f56d0
void FUN_005f56d0(GameObject_s *obj, u32 attack_pressed, u32 use_pressed,
                  i32 mode) {
  i32 plug_flags = 0;
  i32 attack;
  i32 use;
  f32 start;
  f32 end;
  f32 from;
  f32 to;
  f32 dist;
  f32 *frame;
  if (*(i32 *)&g_unk00960550 == -1) {
    return;
  }
  if (PIOBJ(obj)->config->p24->f148 & 0x80000000) {
    return;
  }
  if (mode == 0) {
    FUN_005f4730((Unk5f4730Obj *)obj);
  }
  if (PIOBJ(obj)->fb84 > 0.0f) {
    PIOBJ(obj)->fb84 -= FRAMETIME;
    if (PIOBJ(obj)->fb84 < 0.0f) {
      PIOBJ(obj)->fb84 = 0.0f;
    }
  }
  attack = 0;
  use = 0;
  if (PIOBJ(obj)->context == *(i32 *)&g_unk00960550) {
    if (mode != 0) {
      return;
    }
    if (PIOBJ(obj)->stage == 0 || PIOBJ(obj)->stage == 1) {
      PIOBJ(obj)->timer -= FRAMETIME;
      start = AnimListFrame((CHARACTERMODEL_s *)PIOBJ(obj)->model,
                            PIOBJ(obj)->anim, 0);
      frame = AnimPlaying((ANIMPACKET_s *)PIOBJ(obj)->anim_packet,
                          PIOBJ(obj)->anim, 1, 0);
      if ((start > 1.0f && frame != NULL && *frame >= start) ||
          PIOBJ(obj)->timer <= 0.0f) {
        if (PIOBJ(obj)->stage == 0) {
          PIBlowup *blowup = ((PIBlowup *)PIOBJ(obj)->item);
          if (blowup != NULL) {
            if (Unk5f1f20((Unk5f1f20View *)blowup)) {
              PIItemType *type =
                  (PIItemType *)PlayerItemType_FindFromIx(blowup->kind->f106);
              if (type != NULL) {
                PIItem *item = (PIItem *)PlayerItems_AddItem(
                    obj, (PLAYERITEMTYPE_s *)type, (GIZMOBLOWUP_s *)blowup, 1,
                    1, 0, type->f40);
                if (item != NULL) {
                  ((PIBlowup *)PIOBJ(obj)->item)->flags |= 0x20000000;
                  ((PIBlowup *)PIOBJ(obj)->item)->f122 |= 1;
                  GizmoBlowupBlowup((GIZMOBLOWUP_s *)PIOBJ(obj)->item, 0, 7, -1,
                                    0, 1);
                  PIOBJ(obj)->item = NULL;
                  if (PIOBJ(obj)->f9e4 & 0x8000000) {
                    PlayerItem_ReleaseBlowup(&item->id.flags, 1);
                  }
                  Unk_005f0ec0((Unk5f0ec0Obj *)obj, (Unk5f0ec0Type *)type);
                  item->b27 |= 4;
                  if (item->type->flags & 7) {
                    PIOBJ(obj)->fb84 = 5.0f;
                  }
                }
              }
            } else {
              PIOBJ(obj)->item = NULL;
            }
          }
        } else if (PIOBJ(obj)->stage == 1) {
          PIPart *part = ((PIPart *)PIOBJ(obj)->item);
          if (part != NULL && (part->b148 & 1)) {
            PIItemType *type = part->type;
            if (type != NULL) {
              GIZMOBLOWUP_s *blowup = (GIZMOBLOWUP_s *)FUN_005edc20(
                  (Unk5edc20World *)g_unk00960894, &part->id);
              PIItem *item = (PIItem *)PlayerItems_AddItem(
                  obj, (PLAYERITEMTYPE_s *)type, blowup, 1, 1, 0, part->f21c);
              if (item != NULL) {
                ((PIPart *)PIOBJ(obj)->item)->f1c4 = NULL;
                KillPart((PART_s *)PIOBJ(obj)->item, 2);
                PIOBJ(obj)->item = NULL;
                Unk_005f0ec0((Unk5f0ec0Obj *)obj, (Unk5f0ec0Type *)type);
                item->b27 |= 4;
                if (item->type->flags & 7) {
                  PIOBJ(obj)->fb84 = 5.0f;
                }
              }
            }
          }
        }
        if (PIOBJ(obj)->timer <= 0.0f) {
          PIOBJ(obj)->context = -1;
        }
      } else if (PIOBJ(obj)->stage == 0) {
        if (PIOBJ(obj)->item != NULL &&
            !Unk5f1f20((Unk5f1f20View *)PIOBJ(obj)->item)) {
          PIOBJ(obj)->item = NULL;
        }
      } else if (PIOBJ(obj)->stage == 1) {
        if (PIOBJ(obj)->item != NULL &&
            !(((PIPart *)PIOBJ(obj)->item)->b148 & 1)) {
          PIOBJ(obj)->item = NULL;
        }
      }
    } else if (PIOBJ(obj)->stage == 4) {
      PIOBJ(obj)->timer -= FRAMETIME;
      start = AnimListFrame((CHARACTERMODEL_s *)PIOBJ(obj)->model,
                            PIOBJ(obj)->anim, 0);
      end = AnimListFrame((CHARACTERMODEL_s *)PIOBJ(obj)->model,
                          PIOBJ(obj)->anim, 1);
      frame = AnimPlaying((ANIMPACKET_s *)PIOBJ(obj)->anim_packet,
                          PIOBJ(obj)->anim, 1, 0);
      PIItem *item = ((PIItem *)PIOBJ(obj)->item);
      if (item != NULL && item->type != NULL && item->seek != NULL) {
        f32 t;
        from = item->seek->f1c;
        to = item->type->bfd ? item->type->holstered_scale : 0.0f;
        if (start >= 1.0f && end >= 1.0f && end > start) {
          if (frame != NULL) {
            t = (*frame - start) / (end - start);
            if (t > 1.0f) {
              t = 1.0f;
            } else if (t < 0.0f) {
              t = 0.0f;
            }
            item->scale = (1.0f - t) * from + t * to;
          } else {
            item->scale = from;
          }
        } else {
          ((PIItem *)PIOBJ(obj)->item)->scale =
              SeekLinearF(item->scale, to, g_unk0096214c * FRAMETIME);
        }
      }
      if ((end > 1.0f && frame != NULL && *frame >= end) ||
          PIOBJ(obj)->timer <= 0.0f) {
        item = ((PIItem *)PIOBJ(obj)->item);
        if (item != NULL && (item->b27 & 1)) {
          if (!FUN_005f3b10((u8 *)obj, (u8 *)item, PIOBJ(obj)->b9e1)) {
            FUN_005f3420((u8 *)obj, (u8 *)PIOBJ(obj)->item, 2);
          }
          PIOBJ(obj)->item = NULL;
        }
        if (PIOBJ(obj)->timer <= 0.0f) {
          PIOBJ(obj)->context = -1;
        }
      }
    } else if (PIOBJ(obj)->stage == 5) {
      PIOBJ(obj)->timer -= FRAMETIME;
      start = AnimListFrame((CHARACTERMODEL_s *)PIOBJ(obj)->model,
                            PIOBJ(obj)->anim, 0);
      end = AnimListFrame((CHARACTERMODEL_s *)PIOBJ(obj)->model,
                          PIOBJ(obj)->anim, 1);
      frame = AnimPlaying((ANIMPACKET_s *)PIOBJ(obj)->anim_packet,
                          PIOBJ(obj)->anim, 1, 0);
      PIItem *item = ((PIItem *)PIOBJ(obj)->item);
      if (item != NULL && item->type != NULL) {
        f32 t;
        from = item->type->bfd ? item->type->holstered_scale : 0.0f;
        to = item->type->held_seek.f1c;
        if (start >= 1.0f && end >= 1.0f && end > start) {
          if (frame != NULL) {
            t = (*frame - start) / (end - start);
            if (t > 1.0f) {
              t = 1.0f;
            } else if (t < 0.0f) {
              t = 0.0f;
            }
            item->scale = (1.0f - t) * from + t * to;
          } else {
            item->scale = from;
          }
        } else {
          ((PIItem *)PIOBJ(obj)->item)->scale =
              SeekLinearF(item->scale, to, g_unk0096214c * FRAMETIME);
        }
      }
      if ((start > 1.0f && frame != NULL && *frame >= start) ||
          PIOBJ(obj)->timer <= 0.0f) {
        item = ((PIItem *)PIOBJ(obj)->item);
        if (item != NULL && (item->b27 & 1) &&
            item->seek != &item->type->held_seek) {
          FUN_005f3420((u8 *)obj, (u8 *)item, 2);
          ((PIItem *)PIOBJ(obj)->item)->f18 =
              ((PIItem *)PIOBJ(obj)->item)->type->f38;
          if (PIOBJ(obj)->b9e1) {
            PIOBJ(obj)->current = ((PIItem *)PIOBJ(obj)->item);
          }
          ((PIItem *)PIOBJ(obj)->item)->seek =
              &((PIItem *)PIOBJ(obj)->item)->type->held_seek;
        }
        if (PIOBJ(obj)->timer <= 0.0f) {
          PIOBJ(obj)->context = -1;
        }
      }
    } else if (PIOBJ(obj)->stage == 6) {
      PIOBJ(obj)->timer -= FRAMETIME;
      start = AnimListFrame((CHARACTERMODEL_s *)PIOBJ(obj)->model,
                            PIOBJ(obj)->anim, 0);
      frame = AnimPlaying((ANIMPACKET_s *)PIOBJ(obj)->anim_packet,
                          PIOBJ(obj)->anim, 1, 0);
      if ((start > 1.0f && frame != NULL && *frame >= start) ||
          PIOBJ(obj)->timer <= 0.0f) {
        if (PIOBJ(obj)->item != NULL &&
            (((PIItem *)PIOBJ(obj)->item)->b27 & 1) &&
            PIOBJ(obj)->plug != NULL) {
          ((PIItem *)PIOBJ(obj)->item)->b27 |= 2;
          PIPlug *plug = PIOBJ(obj)->plug;
          if (plug->plugged == 0) {
            PIItem *item = ((PIItem *)PIOBJ(obj)->item);
            PIItemId id = item->id;
            u32 flags = PlayerItems_CombineFlags((Unk5edb70A *)item->type,
                                                 (Unk5edb70B *)&id);
            PlayerItems_RemoveItem(obj, (PLAYERITEM_s *)item, 0);
            PIOBJ(obj)->item = NULL;
            Plug_Plug(plug, (i32)obj, flags);
            FUN_005edec0((UnkSrcView *)&id);
            PlayerItem_ReleaseBlowup(&id.flags, 0);
          }
        }
        if (PIOBJ(obj)->timer <= 0.0f) {
          PIOBJ(obj)->context = -1;
        }
      }
    } else if (PIOBJ(obj)->stage == 3) {
      PIOBJ(obj)->timer -= FRAMETIME;
      start = AnimListFrame((CHARACTERMODEL_s *)PIOBJ(obj)->model,
                            PIOBJ(obj)->anim, 0);
      frame = AnimPlaying((ANIMPACKET_s *)PIOBJ(obj)->anim_packet,
                          PIOBJ(obj)->anim, 1, 0);
      if ((start > 1.0f && frame != NULL && *frame >= start) ||
          PIOBJ(obj)->timer <= 0.0f) {
        if (PIOBJ(obj)->item != NULL &&
            (((PIItem *)PIOBJ(obj)->item)->b27 & 1)) {
          Unk_005f3f00((u8 *)obj, (u8 *)PIOBJ(obj)->item, 1, 0);
          ((PIItem *)PIOBJ(obj)->item)->b27 |= 2;
          PIBlowup *blowup = PIOBJ(obj)->targets.blowup;
          if (blowup != NULL) {
            if (!(blowup->flags & 1) && (blowup->flags & 0x4000) &&
                (blowup->flags & 0x800000) &&
                !(PIOBJ(obj)->f188 < blowup->f68) &&
                !(PIOBJ(obj)->f17c > blowup->f74)) {
              if (GizmoBlowupBlowup((GIZMOBLOWUP_s *)blowup, 1, 1, 1, 0, 1)) {
                u16 sfx = ((PIItem *)PIOBJ(obj)->item)->type->hit_sfx;
                if (sfx != 0xffff) {
                  GameAudio_PlaySfxById((i16)sfx,
                                        &PIOBJ(obj)->collision_position, 0, 0);
                }
                NewBuzz(PIOBJ(obj)->pad->pad, 0.1f, 0);
              }
              NewRumble(PIOBJ(obj)->pad->pad, 0.5f, 0);
            }
          } else if (ObjOpponentStillThere(obj, PIOBJ(obj)->targets.opponent,
                                           g_unk00965604)) {
            ObjHitObj(obj, PIOBJ(obj)->targets.opponent, 1,
                      ObjHitObj_Flags(obj) | 0x2000, 0, 1);
            if (((PIItem *)PIOBJ(obj)->item)->type->flags & 8) {
              if (g_unk00aca004 != NULL) {
                Unk005f2190Mtx hand;
                FUN_005f2190((Unk005f2190Obj *)obj,
                             (Unk005f2190Item2 *)PIOBJ(obj)->item, &hand);
                g_unk00aca004(
                    (Unk5f2ad0Type *)((PIItem *)PIOBJ(obj)->item)->type,
                    (Unk5f2ad0Obj *)&hand, (i32)obj);
              }
              PlayerItem_ReleaseBlowup(&((PIItem *)PIOBJ(obj)->item)->id.flags,
                                       1);
              PlayerItems_RemoveItem(obj, (PLAYERITEM_s *)PIOBJ(obj)->item, 1);
            }
            PIOBJ(obj)->item = NULL;
          }
        }
        if (PIOBJ(obj)->timer <= 0.0f) {
          PIOBJ(obj)->context = -1;
        }
      }
    } else if (PIOBJ(obj)->stage == 2) {
      if (PIOBJ(obj)->item != NULL && (((PIItem *)PIOBJ(obj)->item)->b27 & 1)) {
        ((PIItem *)PIOBJ(obj)->item)->b27 |= 2;
        if (PIOBJ(obj)->targets.blowup != NULL) {
          FUN_0062c880((char *)obj, (i32)PIOBJ(obj)->targets.blowup, 9);
        } else if (PIOBJ(obj)->targets.opponent != NULL) {
          FUN_0062c880((char *)obj, (i32)PIOBJ(obj)->targets.opponent, 8);
        } else if (PIOBJ(obj)->targets.part != NULL) {
          FUN_0062c880((char *)obj, (i32)PIOBJ(obj)->targets.part, 10);
        }
        PIOBJ(obj)->timer -= FRAMETIME;
        start = AnimListFrame((CHARACTERMODEL_s *)PIOBJ(obj)->model,
                              PIOBJ(obj)->anim, 0);
        frame = AnimPlaying((ANIMPACKET_s *)PIOBJ(obj)->anim_packet,
                            PIOBJ(obj)->anim, 1, 0);
        if ((start > 1.0f && frame != NULL && *frame >= start) ||
            PIOBJ(obj)->timer <= 0.0f) {
          FUN_005f3160(obj, (PLAYERITEM_s *)PIOBJ(obj)->item);
          PIItem *item = ((PIItem *)PIOBJ(obj)->item);
          if (item->b25 & 1) {
            if (item->type->index < 0x40) {
              PIOBJ(obj)->thrown |= (u64)1 << item->type->index;
            }
            FUN_005f3b10((u8 *)obj, (u8 *)item, 0);
          } else {
            PlayerItems_RemoveItem(obj, (PLAYERITEM_s *)item, 0);
          }
          PIOBJ(obj)->item = NULL;
          if (PIOBJ(obj)->timer <= 0.0f) {
            PIOBJ(obj)->timer = 0.0f;
            PIOBJ(obj)->stage = 0xff;
            PIOBJ(obj)->context = -1;
          }
        }
      } else {
        PIOBJ(obj)->context = -1;
      }
    } else if (PIOBJ(obj)->stage == 7) {
      if (PIOBJ(obj)->item != NULL && (((PIItem *)PIOBJ(obj)->item)->b27 & 1)) {
        ((PIItem *)PIOBJ(obj)->item)->b27 |= 2;
      }
      PIOBJ(obj)->timer -= FRAMETIME;
      start = AnimListFrame((CHARACTERMODEL_s *)PIOBJ(obj)->model,
                            PIOBJ(obj)->anim, 0);
      frame = AnimPlaying((ANIMPACKET_s *)PIOBJ(obj)->anim_packet,
                          PIOBJ(obj)->anim, 1, 0);
      if ((start > 1.0f && frame != NULL && *frame >= start) ||
          PIOBJ(obj)->timer <= 0.0f) {
        if (PIOBJ(obj)->item != NULL &&
            (((PIItem *)PIOBJ(obj)->item)->b27 & 1) &&
            PIOBJ(obj)->plug != NULL) {
          PIPlug *plug = PIOBJ(obj)->plug;
          if (!(plug->b8b & 0x10)) {
            PIItemId id = ((PIItem *)PIOBJ(obj)->item)->id;
            FUN_005a7d20((ViewA_005a7d20 *)plug, (ViewB_005a7d20 *)obj);
            FUN_005edec0((UnkSrcView *)&id);
            PlayerItems_RemoveItem(obj, (PLAYERITEM_s *)PIOBJ(obj)->item, 0);
          }
          PIOBJ(obj)->item = NULL;
        }
        if (PIOBJ(obj)->timer <= 0.0f) {
          PIOBJ(obj)->context = -1;
        }
      }
    }
  } else {
    if (PIOBJ(obj)->ground_flags != 0 && ObjLandReady((char *)obj)) {
      if (attack_pressed) {
        attack = 1;
      } else if (use_pressed) {
        use = 1;
      }
    }
    if (mode == 0) {
      if ((PIOBJ(obj)->flags & 0x80) && PIOBJ(obj)->ground_flags != 0 &&
          ObjLandReady((char *)obj)) {
        if (IsUnk0062bf50Clear((Unk0062bf50 *)obj, 0xe)) {
          plug_flags = GetUnk5f1810((Unk5f1810View *)obj);
          if ((u16)plug_flags) {
            PIPlug *plug = (PIPlug *)Plug_FindNearest(
                *(void **)((char *)g_unk00960894 + 0x52f8),
                &PIOBJ(obj)->collision_position, &dist, 1, plug_flags, 0);
            if (plug != NULL && dist < plug->radius * plug->radius) {
              FUN_0062c880((char *)obj, (i32)plug, 0xe);
            }
          }
        }
        if (use) {
          Unk0062c160Target *target = FUN_0062c160((Unk0062c160Obj *)obj);
          if (target != NULL) {
            PIPlug *plug = (PIPlug *)Plug_FindNearest(
                *(void **)((char *)g_unk00960894 + 0x52f8),
                &PIOBJ(obj)->collision_position, &dist, 1, plug_flags,
                (i32)target);
            if (plug != NULL && dist < plug->radius * plug->radius) {
              for (PIItem *item = (PIItem *)NuListGetHead(&PIOBJ(obj)->items);
                   item != NULL; item = (PIItem *)NuListGetNext(
                                     &PIOBJ(obj)->items, &item->link)) {
                if (plug->plug_flags &
                    PlayerItems_CombineFlags((Unk5edb70A *)item->type,
                                             (Unk5edb70B *)&item->id)) {
                  if (Unk_005f3f00((u8 *)obj, (u8 *)item, 1, 1)) {
                    PIOBJ(obj)->context = g_unk00960550;
                    PIOBJ(obj)->stage = 6;
                    PIOBJ(obj)->item = item;
                    PIOBJ(obj)->plug = plug;
                    PIOBJ(obj)->anim = g_unk00961aac;
                    PIOBJ(obj)->angle =
                        NuAtan2D(plug->pos.x - PIOBJ(obj)->pos.x,
                                 plug->pos.z - PIOBJ(obj)->pos.z);
                    f32 length = AnimDuration(PIOBJ(obj)->character,
                                              PIOBJ(obj)->anim, 0.0f, 0.0f, 1);
                    PIOBJ(obj)->timer = length;
                    if (length <= 0.0f) {
                      PIOBJ(obj)->timer = 0.5f;
                    }
                    use = 0;
                    attack = 0;
                  }
                  break;
                }
              }
            }
          }
        }
      }
      if (use || attack) {
        PIItem *item;
        if (attack &&
            (PlayerItems_GetAllCarriedItemFlags(obj) & 0x100000000ull) &&
            ((PlayerItems_GetField64((char *)obj) & 0x100000000ull) ||
             !(PlayerItems_GetAllCarriedItemFlags(obj) & 1))) {
          item = (PIItem *)Unk_005f40d0((u8 *)obj, 0x100000000ull, 0, 1, 0);
          if (item != NULL && FUN_004c56e0((char *)obj)) {
            item->b27 |= 2;
            return;
          }
        }
        if (PlayerItems_GetAllCarriedItemFlags(obj) & 4) {
          PITargets targets;
          SelectOpponent(obj, g_unk00962170, g_unk00962174, 1,
                         PIOBJ(obj)->b1420 == 5, (CONTEXTOPPONENT *)&targets,
                         3);
          item = NULL;
          if (targets.opponent != NULL || targets.blowup != NULL) {
            item = (PIItem *)Unk_005f40d0((u8 *)obj, 4, 0, 1, 0);
          } else if (attack) {
            if ((PlayerItems_GetField64((char *)obj) & 4) &&
                !(PlayerItems_GetAllCarriedItemFlags(obj) & 0x8000001)) {
              item = (PIItem *)Unk_005f40d0((u8 *)obj, 4, 0, 1, 1);
            } else if (PlayerItems_GetAllCarriedItemFlags(obj) & 0x80) {
              item = (PIItem *)Unk_005f40d0((u8 *)obj, 4, 0, 1, 1);
            }
          }
          if (item != NULL) {
            PIOBJ(obj)->targets = targets;
            PIOBJ(obj)->stage = 3;
            PIOBJ(obj)->item = item;
            if (item->type != NULL && item->type->swing_anim != 0xffff &&
                PIOBJ(obj)->model->anims[(i16)item->type->swing_anim] != NULL) {
              PIOBJ(obj)->anim = item->type->swing_anim;
            } else {
              // The original assigns it twice.
              PIOBJ(obj)->anim = g_unk00961990;
              PIOBJ(obj)->anim = g_unk00961990;
            }
            PIOBJ(obj)->f9e4 &= ~0x40;
            f32 length = AnimDuration(PIOBJ(obj)->character, PIOBJ(obj)->anim,
                                      0.0f, 0.0f, 1);
            PIOBJ(obj)->timer = length;
            if (length <= 0.0f) {
              PIOBJ(obj)->timer = 0.5f;
            }
            PIOBJ(obj)->context = g_unk00960550;
            item->b27 |= 2;
            use = 0;
          }
        }
      }
    } else if (mode == 1) {
      i32 need;
      u64 carried = PIOBJ(obj)->item_flags;
      if (PIOBJ(obj)->flags & 0x80) {
        need = 2;
      } else {
        need = 0x10000000;
      }
      if ((carried & need) && PIOBJ(obj)->ground_flags != 0 &&
          ObjLandReady((char *)obj)) {
        i32 kind = 0xb;
        WorldInfo_CurrentlyActive();
        FUN_005f1850((u8 *)obj, need);
        i32 target = (i32)PIOBJ(obj)->aim_target;
        if (target != 0 && PIOBJ(obj)->aim_type == 1) {
          kind = 8;
        } else if (target != 0 && PIOBJ(obj)->aim_type == 2) {
          kind = 9;
        } else if (target != 0 && PIOBJ(obj)->aim_type == 3) {
          kind = 10;
        }
        if (kind == 0xb && (PlayerItems_GetField64((char *)obj) & 2)) {
          FUN_0062c880((char *)obj, (i32)1, 0xb);
        } else {
          FUN_0062c880((char *)obj, (i32)target, kind);
        }

        if (attack) {
          need |= 0x8000000;
        }
        if ((use || attack) && PIOBJ(obj)->queued != NULL) {
          PIItem *item;
          PIBlowup *blowup;
          if (PIOBJ(obj)->queued_type == 9 &&
              (blowup = (PIBlowup *)FUN_0062bff0((Unk0062bff0Obj *)obj)) !=
                  NULL) {
            if (blowup->kind->f106 == -1) {
              item = (PIItem *)Unk_005f40d0((u8 *)obj, need, 0x100, 1, 1);
            } else if (blowup->ba4 & 0x42) {
              item =
                  (PIItem *)Unk_005f40d0((u8 *)obj, need | 0x800000, 0, 1, 1);
            } else {
              item = (PIItem *)Unk_005f40d0((u8 *)obj, need | 0x100, 0, 1, 1);
            }
          } else if (PIOBJ(obj)->queued_type == 8 ||
                     PIOBJ(obj)->queued_type == 10) {
            item = (PIItem *)Unk_005f40d0((u8 *)obj, need, 0, 1, 1);
          } else if (PIOBJ(obj)->queued_type == 11 &&
                     (!(PIOBJ(obj)->config->p24->f148 & 0x200) ||
                      (PIOBJ(obj)->f1418 & 0x400000) || attack ||
                      (PlayerItems_GetField64((char *)obj) & 2))) {
            item = (PIItem *)Unk_005f40d0((u8 *)obj, need, 0, 1, 1);
          } else {
            return;
          }
          if (item != NULL &&
              !(item->type->index < 0x40 &&
                (((u64)1 << item->type->index) & PIOBJ(obj)->thrown))) {
            PIOBJ(obj)->context = g_unk00960550;
            PIOBJ(obj)->f9e4 &= ~0x20000;
            PIOBJ(obj)->stage = 2;
            PIOBJ(obj)->item = item;
            if (item->type != NULL && item->type->throw_anim != 0xffff &&
                PIOBJ(obj)->model->anims[(i16)item->type->throw_anim] != NULL) {
              PIOBJ(obj)->anim = item->type->throw_anim;
            } else {
              PIOBJ(obj)->anim = g_unk00961ad8;
            }
            f32 length = AnimDuration(PIOBJ(obj)->character, PIOBJ(obj)->anim,
                                      0.0f, 0.0f, 1);
            PIOBJ(obj)->timer = length;
            if (length <= 0.0f) {
              PIOBJ(obj)->timer = 0.5f;
            }
            memset(&PIOBJ(obj)->targets, 0, sizeof(PIOBJ(obj)->targets));
            if (PIOBJ(obj)->queued != NULL) {
              if (PIOBJ(obj)->queued_type == 8 &&
                  (g_unk00aca00c == NULL ||
                   !g_unk00aca00c(obj, PIOBJ(obj)->queued))) {
                PIOBJ(obj)->targets.opponent =
                    (GameObject_s *)PIOBJ(obj)->queued;
              } else if (PIOBJ(obj)->queued_type == 9) {
                PIOBJ(obj)->targets.blowup = (PIBlowup *)PIOBJ(obj)->queued;
              } else if (PIOBJ(obj)->queued_type == 10) {
                PIOBJ(obj)->targets.part = PIOBJ(obj)->queued;
              }
            }
          }
        }
      }
    }
  }
  if (mode == 0) {
    if ((PIOBJ(obj)->flags & 0x80) && PIOBJ(obj)->ground_flags != 0 &&
        ObjLandReady((char *)obj)) {
      if (IsUnk0062bf50Clear((Unk0062bf50 *)obj, 0xd)) {
        u8 *part = FUN_005f2270((u8 *)obj, NULL);
        if (part != NULL) {
          FUN_0062c880((char *)obj, (i32)part, 0xd);
        }
      }
      if (use) {
        u8 *part = (u8 *)FUN_0062c0f0((Unk0062c0f0Obj *)obj);
        if (part != NULL) {
          part = FUN_005f2270((u8 *)obj, part);
          if (part != NULL) {
            FUN_005f5350(obj, NULL, (Unk5f5350TgtB *)part);
          }
        }
      }
    }
  } else if (mode == 2 && PIOBJ(obj)->context != *(i32 *)&g_unk00960550 &&
             (!(PIOBJ(obj)->config->p24->f148 & 0x200) ||
              (PIOBJ(obj)->f1418 & 0x400000))) {
    FUN_0062c880((char *)obj, (i32)1, 0x21);
    if (Unk_0062c5b0((char *)obj) && use && (PIOBJ(obj)->flags & 0x80)) {
      PIItem *held = NULL;
      PIItem *stowed = NULL;
      for (PIItem *item = (PIItem *)NuListGetHead(&PIOBJ(obj)->items);
           item != NULL;
           item = (PIItem *)NuListGetNext(&PIOBJ(obj)->items, &item->link)) {
        if (item->state == 2) {
          if (held == NULL ||
              ((held->type->flags & 1) && !(item->type->flags & 1))) {
            held = item;
          }
        } else if (item->state == 0 && !(item->type->flags & 1)) {
          if (stowed == NULL || ((stowed->b25 & 1) && (item->b25 & 1))) {
            stowed = item;
          }
        }
      }
      i32 standing = PIOBJ(obj)->pad->stick > 0.0f ? 0 : 1;
      if (held != NULL) {
        Unk_005f3ca0(obj, (PLAYERITEM_s *)held, standing, 0);
      } else if (stowed != NULL) {
        Unk_005f3f00((u8 *)obj, (u8 *)stowed, 1, standing);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00635020
u32 GizmoPickups_TotalScore(void *world) {
  Unk_WorldInfo5220 *system = ((WORLDINFO_s *)world)->p5220;
  Unk_WorldInfo5220Entry *pickup = system->list;
  u32 score = 0;
  if (pickup != 0) {
    for (i32 i = 0; i < system->count; ++i, ++pickup)
      score += GizmoPickupSys->types[pickup->type_index].score;
  }
  return score;
}

// FUNCTION: LEGOBATMAN 0x00635070
i32 GizmoPickup_NumberOfType(WORLDINFO_s *world, i32 type_index,
                             char type_code) {
  Unk_WorldInfo5220 *runtime = world->p5220;
  Unk_WorldInfo5220Entry *pickup = runtime->list;
  i32 count = 0;
  if (type_code == 0 && type_index == -1)
    return 0;
  for (i32 index = 0; index < runtime->count; ++index, ++pickup) {
    if (type_code != 0) {
      if (pickup->type_code == type_code)
        count++;
    } else if (pickup->type_index == type_index) {
      count++;
    }
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x006350d0
Unk_WorldInfo5220Entry *GizmoPickup_FindByName(WORLDINFO_s *world, char *name) {
  if (world != 0 && name != 0) {
    Unk_WorldInfo5220Entry *pickup = world->p5220->list;
    if (pickup != 0) {
      for (i32 index = 0; index < world->p5220->count; ++index, ++pickup) {
        if (NuStrICmp(pickup->name, name) == 0)
          return pickup;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00635130
void GizmoPickup_TurnOnPickup(Unk_WorldInfo5220Entry *pickup, i32 on) {
  if (pickup != 0) {
    if (on != 0) {
      pickup->enabled = 1;
      pickup->visible = 1;
      pickup->activated = 1;
    } else {
      pickup->enabled = 0;
      pickup->visible = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00635150
i32 GizmoPickup_BeenTurnedOn(Unk_WorldInfo5220Entry *pickup) {
  return pickup != 0 ? pickup->activated : 0;
}

// FUNCTION: LEGOBATMAN 0x00635170
void GizmoPickups_PostLoad(void *a, void *b) {}

struct Pk635180Ent {
  char pad0[8];
  f32 x;
  f32 y;
  f32 z;
  char pad14[4];
  u16 flags;
  char pad1a[0xb];
  u8 player;
  char pad26[6];
};
struct Pk635180Set {
  Pk635180Ent *ents;
  i32 pad4;
  i32 count;
};
struct Pk635180Area {
  char pad0[0x5220];
  Pk635180Set *set;
};
struct Pk635180Type {
  char pad0[0xf];
  u8 off;
  char pad10[0x24];
  f32 radius;
  char pad38[4];
};
struct Pk635180Sys {
  Pk635180Type *types;
};
extern Pk635180Sys *g_unk009652e4;
extern f32 AreaPickupScale;

// FUNCTION: LEGOBATMAN 0x00635180
Pk635180Ent *GizmoPickup_InBox(Pk635180Area *area, i32 player, f32 *centre,
                               f32 *half) {
  Pk635180Set *set = area->set;
  Pk635180Ent *e = set->ents;
  if (e == 0) {
    return 0;
  }
  Pk635180Type *t = &g_unk009652e4->types[player];
  if (t->off == 0) {
    f32 r = t->radius * AreaPickupScale;
    nuvec_s min;
    nuvec_s max;
    min.x = centre[0] - r;
    max.x = half[0] + r;
    min.y = centre[1] - r;
    max.y = half[1] + r;
    min.z = centre[2] - r;
    max.z = half[2] + r;
    for (i32 i = 0; i < set->count; i++, e++) {
      if (e->player == player && (e->flags & 2) && (e->flags & 4) &&
          !(e->flags & 8) &&
          !(e->x < min.x || e->x > max.x || e->z < min.z || e->z > max.z ||
            e->y < min.y || e->y > max.y)) {
        return e;
      }
    }
  }
  return 0;
}

struct Pk6352d0Char {
  u32 pad0;
  u32 flags; // 0x04
};
struct Pk6352d0Obj {
  char pad0[0x54];
  Pk6352d0Char *cd; // 0x54
  char pad58[0x80 - 0x58];
  nuvec_s position; // 0x80
  char pad8c[0xac - 0x8c];
  f32 collision_radius; // 0xac
  char padb0[0x178 - 0xb0];
  nuvec_s min; // 0x178
  nuvec_s max; // 0x184
  char pad190[0x1dc - 0x190];
  f32 radius; // 0x1dc
  f32 height; // 0x1e0
  char pad1e4[0x1158 - 0x1e4];
  i32 rider; // 0x1158
  char pad115c[0x1278 - 0x115c];
  f32 powerup_time; // 0x1278
};

// GLOBAL: LEGOBATMAN 0x009652e0
extern f32 g_unk009652e0;
// GLOBAL: LEGOBATMAN 0x009652cc
extern f32 AreaPickupScale;
// GLOBAL: LEGOBATMAN 0x00acd9c0
extern i32 (*g_unk00acd9c0)(Pk6352d0Obj *, f32 *);
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 g_unk00aca574;
unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);
i32 SphereSphereOverlapScaleY(nuvec_s *position_a, float radius_a,
                              float scale_a, nuvec_s *position_b,
                              float radius_b, float scale_b);

// FUNCTION: LEGOBATMAN 0x006352d0
static Unk_WorldInfo5220Entry *
GizmoPickups_CollideList(Pk6352d0Obj *obj, Unk_WorldInfo5220Entry *pickups,
                         i32 count) {
  if (pickups == 0)
    return 0;
  i32 collide_2d = (obj->cd->flags & 0x2000) != 0 && g_unk00aca574 != 0;
  f32 collide_scale = 1.0f;
  if (g_unk00acd9c0 != 0)
    collide_2d = g_unk00acd9c0(obj, &collide_scale);
  i32 magnet = Cheats_CheckFlags(0x8000) != 0 || obj->powerup_time > 0.0f;
  f32 normal = AreaPickupScale;
  f32 scaled = normal;
  if (magnet != 0)
    scaled = g_unk009652e0 * normal;
  scaled *= collide_scale;
  if (collide_2d != 0 && g_unk00aca574 != 0)
    scaled += scaled;
  Unk_WorldInfo5220Entry *p = pickups;
  for (i32 i = 0; i < count; i++, p++) {
    GIZMOPICKUPTYPE_s *type = &GizmoPickupSys->types[p->type_index];
    if ((type->flags & 0x10) || !(p->state & 1) || (p->state & 8) ||
        !(p->state & 2) || (!(p->state & 0x10) && !(p->b15 & 4)))
      continue;
    if ((p->state & 0x40) && GizmoPickupSys->alternate_type != -1)
      type = &GizmoPickupSys->types[GizmoPickupSys->alternate_type];
    else if ((p->state & 0x100) && GizmoPickupSys->other_type != -1)
      type = &GizmoPickupSys->types[GizmoPickupSys->other_type];
    if (type->pad_0xf[0] != 0)
      continue;
    if (p->b15 & 4)
      return p;
    f32 radius_y;
    f32 radius_x;
    if (type->score > 0) {
      radius_x = type->f34 * scaled;
      if (magnet != 0)
        radius_y = type->f38 * scaled;
      else
        radius_y = type->f18 * scaled;
    } else {
      radius_x = type->f34 * normal;
      if (magnet != 0)
        radius_y = type->f38 * normal;
      else
        radius_y = type->f18 * normal;
    }
    nuvec_s *pos = &p->position;
    if (obj->min.x > pos->x + radius_x || obj->max.x < pos->x - radius_x ||
        obj->min.z > pos->z + radius_x || obj->max.z < pos->z - radius_x)
      continue;
    i32 flat = collide_2d;
    if (flat != 0 && (type->flags & 0x80))
      flat = 0;
    if (flat == 0) {
      if (obj->min.y > pos->y + radius_y || obj->max.y < pos->y - radius_y)
        continue;
      if (flat == 0 && obj->rider == 0) {
        if (SphereSphereOverlapScaleY(pos, radius_x, radius_y, &obj->position,
                                      obj->collision_radius, obj->height))
          return p;
        continue;
      }
    }
    f32 dx = pos->x - obj->position.x;
    f32 dz = pos->z - obj->position.z;
    radius_x += obj->radius;
    f32 radius = radius_x;
    if (!(dx * dx + dz * dz >= radius * radius))
      return p;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00635620
Unk_WorldInfo5220Entry *GizmoPickups_Collide(WORLDINFO_s *world,
                                             GameObject_s *object, i32 unused) {
  if (world == 0 || (*(u32 *)((u8 *)object + 0x1f8) & 0x40000) != 0)
    return 0;
  i32 temporary;
  Unk_WorldInfo5220Entry *pickup = GizmoPickups_CollideList(
      (Pk6352d0Obj *)object, world->p5220->temp_list, 64);
  if (pickup != 0) {
    temporary = 1;
  } else {
    temporary = 0;
    pickup = GizmoPickups_CollideList((Pk6352d0Obj *)object, world->p5220->list,
                                      world->p5220->count);
  }
  if (pickup != 0) {
    Techno_FindOperator(object, 0, &object);
    pickup->state |= 8;
    if (temporary != 0)
      pickup->state &= 0xfffe;
    i32 type_index =
        (pickup->state & 0x40) && GizmoPickupSys->alternate_type != -1
            ? GizmoPickupSys->alternate_type
        : (pickup->state & 0x100) && GizmoPickupSys->other_type != -1
            ? GizmoPickupSys->other_type
            : pickup->type_index;
    // The collection sound name is at +0x08 of the type.
    if (*(char **)GizmoPickupSys->types[type_index].pad_0x8 != 0)
      PlaySfx(*(char **)GizmoPickupSys->types[type_index].pad_0x8,
              &pickup->position);
    Pk635620Fn fn =
        *(Pk635620Fn *)((u8 *)&GizmoPickupSys->types[type_index] + 0x28);
    if (fn != 0)
      fn(world, pickup, type_index, object, 0);
    if ((GizmoPickupSys->types[type_index].flags & 0x40) &&
        GizmoPickupSys->types[type_index].score == 0)
      g_unk00aca430++;
    return pickup;
  }
  return 0;
}

struct MiniKitMsg {
  char *text;
  char text_buffer[0x90];
  nuvec_s position;
  char pad_a0[0x54];
  u8 red;
  u8 green;
  u8 blue;
  u8 alpha;
  char pad_f8[7];
  u8 parameter_fb;
  u8 parameter_fc;
};
struct MkdLevel {
  char pad[0xdd];
  u8 reflection_range;
};
struct MkdWorld {
  char pad[0x12c];
  MkdLevel *current_level;
};
struct MkdCam {
  char pad[0x11c];
  nuvec_s position;
};
extern const char *g_unk00a957fc;
extern const char *g_unk00a95800;
extern MkdCam *GameCam;
extern "C" f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
extern "C" void NuVecNeg(nuvec_s *out, nuvec_s *v);
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
              u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
i32 FUN_0073c990(f64 v);
// FUNCTION: LEGOBATMAN 0x00635760
void GameMsg_Draw_MiniKitDetector(MiniKitMsg *message, nuvec_s *position,
                                  f32 scale) {
  f32 excess = g_unk00851344;
  nuvec_s screen = *position;
  i32 clipped = 0;
  f32 y;
  f32 distance;
  i32 alpha;
  if (message->parameter_fb != 0) {
    NuVecNeg(&screen, &screen);
    clipped = 1;
    screen.x = screen.x < 0.0f ? -0.825f : 0.825f;
    screen.y = screen.y < 0.0f ? -0.825f : 0.825f;
  }
  if (screen.x >= 0.825f) {
    excess = screen.x - 0.825f;
    screen.x = 0.825f;
    clipped = 1;
    NuStrCpy(message->text_buffer, ">");
  } else if (screen.x <= -0.825f) {
    excess = -0.825f - screen.x;
    screen.x = -0.825f;
    clipped = 1;
    NuStrCpy(message->text_buffer, "<");
  }
  if (screen.y >= 0.825f) {
    y = screen.y - 0.825f;
    screen.y = 0.825f;
    if (clipped == 0 || (excess != 1.0e9 && y > excess)) {
      clipped = 1;
      NuStrCpy(message->text_buffer,
               g_unk00a957fc != NULL ? g_unk00a957fc : "?");
    }
  } else if (screen.y <= -0.825f) {
    y = -0.825f - screen.y;
    screen.y = -0.825f;
    if (clipped == 0 || (excess != 1.0e9 && y > excess)) {
      clipped = 1;
      NuStrCpy(message->text_buffer,
               g_unk00a95800 != NULL ? g_unk00a95800 : "?");
    }
  }
  distance = NuVecDist(&message->position, &GameCam->position, NULL);
  distance = distance / (f32)((MkdWorld *)WorldInfo_CurrentlyActive())
                            ->current_level->reflection_range;
  if (distance > 1.0f) {
    distance = 1.0f;
  }
  if (distance < 0.25f) {
    alpha = 0x80;
  } else if (distance < 0.75f) {
    alpha = (i32)((1.0f - (distance - 0.25f) * 2.0f) * 64.0f + 64.0f);
  } else {
    alpha = 0x40;
  }
  if (clipped != 0) {
    message->red = 0xff;
    if (message->parameter_fb != 0) {
      message->blue = 0;
      message->green = 0;
    } else {
      message->blue = 0xff;
      message->green = 0xff;
    }
    message->parameter_fc = 0;
  } else {
    message->red = 0;
    message->green = 0xff;
    message->blue = 0;
    message->parameter_fc = 4;
  }
  message->alpha = (u8)alpha;
  Text3DEx(message->text != NULL ? message->text : message->text_buffer,
           screen.x, screen.y, screen.z, scale, scale, scale,
           message->parameter_fc, message->red, message->green, message->blue,
           alpha);
}

// FUNCTION: LEGOBATMAN 0x00635c80
void ResetCoinPacket(COINPACKET_s *packet) {
  if (packet != 0) {
    packet->scale = 1.0f;
    packet->double_score_timer = 0.0f;
    packet->active = 1;
  }
}

#include "../batman/leveldata_unk.h"

// GLOBAL: LEGOBATMAN 0x00ab0898
extern i32 SuperStory;

// FUNCTION: LEGOBATMAN 0x00635de0
i32 CoinsGoToMainTotal() {
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  if (world->area != 0 && (world->area->flags & 0x40) != 0)
    return 1;
  if (SuperStory != 0)
    return 1;
  if (world->area != 0 && (world->area->flags & 0x100) != 0)
    return 1;
  if (world->current_level != 0 && (world->current_level->flags & 0x400) != 0)
    return 1;
  return 0;
}

struct Unk00635e30Obj {
  char pad0[0xe];
  u8 active;
  u8 padf;
};

void Text_MakeScore(u32 score, char *text);
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
              u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
i32 DrawPanel3DObject(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y,
                      f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                      void *special, i32 rotate_order, f32 alpha);
static f32 NuSinApprox(i32 angle);
extern f32 g_unk00965308, g_unk0096530c, g_unk00965310, g_unk00ad7290;
extern i32 g_unk00965318, g_unk0096531c;
// GLOBAL: LEGOBATMAN 0x00965304
extern f32 g_unk00965304;
// GLOBAL: LEGOBATMAN 0x009631d4
extern i32 g_unk009631d4;
// GLOBAL: LEGOBATMAN 0x00acd9c4
extern f32 g_unk00acd9c4[2];

// FUNCTION: LEGOBATMAN 0x00635e30
void CoinTotal_Draw(i32 total, f32 y, f32 scale, i32 remember_positions,
                    f32 icon_phase, i32 red, i32 green, i32 blue) {
  char text[32];
  f32 size;
  f32 x;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  Text_MakeScore((u32)total, text);
  size = g_unk00965308 * scale;
  Text3DEx(text, 0.0f, y + g_unk00965304, 1.0f, size, size, size, 0, red, green,
           blue, (u8)(i32)((f64)icon_phase * 128.0));
  i32 angle = (i32)((f64)icon_phase * 16384.0);
  size = g_unk0096530c * scale * NuSinApprox(angle);
  if ((*(Unk00635e30Obj **)((char *)world + 0x2b04))[g_unk00965318].active !=
      0) {
    x = (f32)(-((f64)g_unk00ad7290 * 0.5) - (f64)(g_unk00965310 * scale));
    if (remember_positions != 0) {
      g_unk00acd9c4[0] = x;
    }
    DrawPanel3DObject(
        x, y, 1.0f, size, size, size, 0, 0, 0,
        &(*(Unk00635e30Obj **)((char *)world + 0x2b04))[g_unk00965318], 0,
        1.0f);
  }
  i32 object = g_unk0096531c;
  if ((*(Unk00635e30Obj **)((char *)world + 0x2b04))[object].active != 0) {
    x = (f32)((f64)(g_unk00965310 * scale) + (f64)g_unk00ad7290 * 0.5);
    if (remember_positions != 0) {
      g_unk00acd9c4[1] = x;
    } else {
      object = g_unk009631d4;
    }
    DrawPanel3DObject(x, y, 1.0f, size, size, size, 0, 0, 0,
                      &(*(Unk00635e30Obj **)((char *)world + 0x2b04))[object],
                      0, 1.0f);
  }
}

#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include <stddef.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005ed9b0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005ed9d0
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x005eda10
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005edab0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005edac0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x005edae0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct CHARPLATFORM_s {
  nuhspecial_s special; // 0x00
  i16 object_id;        // 0x0c
  i16 platform_id;      // 0x0e
  GameObject_s *object; // 0x10
};

struct CHARPLATFORMSYS_s {
  nugscn_s *scene; // 0x00
  i32 platform_count;
  CHARPLATFORM_s platforms[1];
};

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 CharIDFromName(char *name);
void NuFParDestroy(NUFPAR *parser);

extern i32 ChallengeMode;
struct MISSIONDATA *Mission_Active(struct MISSIONSYS *ms);
i32 Arcade_GetMode(u32 *flags);

struct Unk00636080Obj {
  char pad0[0x30];
  nuvec_s pos;
  char pad3c[0x13e - 0x3c];
  u16 s13e;
};
void NuMtxSetRotationY(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);

struct Unk00636060Msg {
  u8 unk_00[0x88];
  f32 x; // 0x88
  u8 unk_8c[0x101 - 0x8c];
  i8 index; // 0x101
};

// name is a pairing hint (Mac order): verify
// FUNCTION: LEGOBATMAN 0x00636060
void GameMsg_DrawAdjustNewPos_CoinToTotal(Unk00636060Msg *msg) {
  msg->x = g_unk00acd9c4[msg->index];
}

// FUNCTION: LEGOBATMAN 0x00636080
void PartUpdate_Heart(Unk00636080Obj *o) {
  nuvec_s pos = o->pos;
  o->s13e = (u16)(i32)((f64)o->s13e + FRAMETIME * 16384.0);
  NuMtxSetRotationY((numtx_s *)o, o->s13e);
  NuMtxTranslate((numtx_s *)o, &pos);
}

extern u32 g_unkab0880;
extern u32 g_unkaca57c;
extern u32 g_unkacd9cc;
i32 FUN_0048da20(char *world, i32 *o1, i32 *o2, i32 *o3, i32 *o4, i32 *o5,
                 i32 *o6, i32 *o7);

struct Cfg00636110 {
  char pad0[0x7c];
  u32 f7c;
  char pad1[0xb4 - 0x80];
  u32 fb4;
};
struct Obj00636110 {
  char pad0[0x130];
  Cfg00636110 *cfg;
};

// FUNCTION: LEGOBATMAN 0x00636110
void SetBonusCoinTarget(Obj00636110 *w) {
  u32 v;
  if ((w->cfg != 0 && (v = w->cfg->fb4) > 0) || (v = g_unkacd9cc) != 0) {
    g_unkab0880 = v;
    return;
  }
  i32 t;
  v = FUN_0048da20((char *)w, &t, 0, 0, 0, 0, 0, 0);
  g_unkab0880 = v;
  if (g_unkaca57c != 0 && w->cfg != 0 && (w->cfg->f7c & 0x40000) != 0) {
    v = (u32)t;
    g_unkab0880 = v;
  }
  if (v > 1000000) {
    g_unkab0880 = 1000000;
  }
  if (netclient != 0) {
    g_unkab0880 = 1000000;
  }
}

// FUNCTION: LEGOBATMAN 0x006361a0
i32 CanDrawCoins(u32 arg) {
  void *p = *(void **)(arg + 0x130);
  if ((p == 0 || (*(u32 *)((u8 *)p + 0x7c) & 0x140) == 0) && SuperStory == 0 &&
      ChallengeMode == 0 && Mission_Active(0) == 0 &&
      Arcade_GetMode(&arg) != 0) {
    return 0;
  }
  return 1;
}

struct PlatEnt3c {
  char pad0[0x18];
  char name2[0x10];
  char name[8];
  void *g30;
  void *g34;
  u32 f38;
};
struct PlatSys3c {
  PlatEnt3c *items;
  i32 count;
};
struct PlatWorld {
  char pad0[0x2b0c];
  void *gizmo_sys;
  char pad2b10[0x51c8 - 0x2b10];
  PlatSys3c *sys;
};
void *GizmoFindByName(void *gizmo_sys, i32 type_id, char *name);
extern i32 pickup_gizmotype_id;

struct MiniKitScene {
  char pad0[0x54];
  void **anim_data;
};
struct MiniKitSpecial {
  MiniKitScene *scene;
  i32 pad4;
  i32 pad8;
};
struct MiniKitInstAnim {
  char pad0[0x5c];
  u16 anim_index;
};
struct MiniKit {
  MiniKitSpecial special;
  MiniKitInstAnim *inst_anim;
  void *anim_data;
  f32 end_frame;
  char special_name[16];
  char pickup_name[8];
  void *at_gizmo;
  void *pickup;
  u32 flags;
};
struct MiniKitSys {
  MiniKit *items;
  i32 count;
};
struct MiniKitWorld {
  char pad0[0x104];
  u32 buf;
  char pad108[0x140 - 0x108];
  void *scn140;
  char pad144[0x51c8 - 0x144];
  MiniKitSys *minikits;
};
i32 NuSpecialExistsFn(nuhspecial_s *sp);
extern "C++" void *NuSpecialGetInstAnim(void *sp);
extern "C" float NuAnimEndFrame_0070b990(void *animation_data);

// FUNCTION: LEGOBATMAN 0x00636200
void SpecialMiniKits_Configure(MiniKitWorld *world, char *config) {
  MiniKit *cursor;
  MiniKitSys temporary;
  NUFPAR *parser;
  world->minikits = NULL;
  if (world->scn140 == NULL) {
    return;
  }
  parser = NuFParCreateMem("specialminikits", config, 0xffff);
  if (parser == NULL) {
    return;
  }
  world->buf = (world->buf + 3U) & ~3U;
  memset(&temporary, 0, sizeof(temporary));
  temporary.items = (MiniKit *)world->buf;
  cursor = temporary.items;
  while (NuFParGetLine(parser) != 0 && NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "specialminikit") != 0) {
      continue;
    }
    memset(cursor, 0, sizeof(*cursor));
    cursor->flags |= 1;
    while (NuFParGetWord(parser) != 0) {
      if (NuStrICmp(parser->word_buf, "pickup") == 0) {
        if (NuFParGetWord(parser) != 0 &&
            NuStrLen(parser->word_buf) < (i32)sizeof(cursor->pickup_name)) {
          NuStrCpy(cursor->pickup_name, parser->word_buf);
        }
      } else if (NuStrICmp(parser->word_buf, "at_object") == 0) {
        if (NuFParGetWord(parser) != 0) {
          NuSpecialFind((nugscn_s *)world->scn140,
                        (nuhspecial_s *)&cursor->special, parser->word_buf, 1);
          cursor->flags &= ~0x20;
        }
      } else if (NuStrICmp(parser->word_buf, "at_gizmo") == 0) {
        if (NuFParGetWord(parser) != 0 &&
            NuStrLen(parser->word_buf) < (i32)sizeof(cursor->special_name)) {
          NuStrCpy(cursor->special_name, parser->word_buf);
          cursor->flags |= 0x20;
        }
      } else if (NuStrICmp(parser->word_buf, "draw_at_start") == 0) {
        cursor->flags = (cursor->flags & ~1U) | 2;
      } else if (NuStrICmp(parser->word_buf, "draw_while_animating") == 0) {
        cursor->flags = (cursor->flags & ~1U) | 4;
      } else if (NuStrICmp(parser->word_buf, "draw_at_end") == 0) {
        cursor->flags = (cursor->flags & ~1U) | 8;
      } else if (NuStrICmp(parser->word_buf, "orientate") == 0) {
        cursor->flags |= 0x10;
      }
    }
    if (cursor->pickup_name[0] == '\0') {
      continue;
    }
    if ((cursor->flags & 0x20) == 0 &&
        NuSpecialExistsFn((nuhspecial_s *)&cursor->special) != 0) {
    } else if ((cursor->flags & 0x20) == 0 || cursor->special_name[0] == '\0') {
      continue;
    }
    if (NuSpecialExistsFn((nuhspecial_s *)&cursor->special) != 0) {
      cursor->inst_anim =
          (MiniKitInstAnim *)NuSpecialGetInstAnim(&cursor->special);
      if (cursor->inst_anim != NULL) {
        cursor->anim_data =
            cursor->special.scene->anim_data[cursor->inst_anim->anim_index];
        cursor->end_frame = NuAnimEndFrame_0070b990(cursor->anim_data);
      }
    }
    ++temporary.count;
    ++cursor;
  }
  NuFParDestroy(parser);
  if (temporary.count <= 0) {
    return;
  }
  world->buf = (u32)cursor;
  world->minikits = (MiniKitSys *)world->buf;
  *world->minikits = temporary;
  world->buf = (world->buf + sizeof(MiniKitSys) + 3U) & ~3U;
}

// FUNCTION: LEGOBATMAN 0x00636520
void FUN_00636520(PlatWorld *world) {
  if (world->sys != NULL && ((u8 *)GizmoPickupSys)[0xb] != 0xff) {
    PlatEnt3c *e = world->sys->items;
    for (i32 i = 0; i < world->sys->count; i++, e++) {
      e->g34 = GizmoFindByName(world->gizmo_sys, pickup_gizmotype_id, e->name);
      if (e->f38 & 0x20) {
        e->g30 = GizmoFindByName(world->gizmo_sys, -1, e->name2);
      }
    }
  }
}

struct Unk636d00Sys {
  int a, b, c;
};
struct Unk636d00Obj {
  char pad0[0x5220];
  Unk636d00Sys *sys;
};
struct Unk636930Item {
  char name[8];
  nuvec_s position; // 0x08
  char pad14[4];
  u16 flags; // 0x18
  char pad1a[0x25 - 0x1a];
  u8 type_index; // 0x25
  u16 rotation;  // 0x26
  f32 timer;     // 0x28
};
struct Unk636930Gizmo {
  u8 *object;
  u8 pad4[2];
  u8 type_id; // 0x06
};
struct Owner00652b90;
struct SC_COUNTER;
struct SC_WORLD2;
struct SC_PICKUP {
  char pad0[4];
  Unk636930Gizmo *position_gizmo;
};
struct SUPERCOUNTER;
struct MISSIONSYS_s;
extern MISSIONSYS_s *MissionSys;
// GLOBAL: LEGOBATMAN 0x00a97d70
extern f32 g_unk00a97d70;
// GLOBAL: LEGOBATMAN 0x00a96028
extern f32 g_unk00a96028;
// GLOBAL: LEGOBATMAN 0x00a9602c
extern u32 PickupFlickerFrame;
// GLOBAL: LEGOBATMAN 0x009c5828
extern i32 MiniCutCam;
// GLOBAL: LEGOBATMAN 0x00967a14
extern i32 turret_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x00960a3c
extern i32 g_unk00960a3c;
i32 Missions_PickupsOff(MISSIONSYS_s *ms);
void SuperCounters_ResetProcessed(Owner00652b90 *o);
SC_COUNTER *SuperCounter_FindFromNameAndLevel(char *name, SC_WORLD2 *world,
                                              SC_PICKUP **pickup_out);
i32 SuperCounter_AnyCollected(SUPERCOUNTER *counter, WORLDINFO_s *world);
void MiniKitDetector(nuvec_s *position);
void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume);

void NuMtxSetScale(numtx_s *m, nuvec_s *s);
void NuMtxRotateX(numtx_s *m, i32 a);
void NuMtxPreScale(numtx_s *m, nuvec_s *s);
i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
struct GIZMOSYS_s;
struct GIZMO_s;
i32 GizmoGetVisibility(GIZMOSYS_s *sys, GIZMO_s *gizmo);
void *GizmoGetPos(GIZMOSYS_s *sys, GIZMO_s *gizmo);

// FUNCTION: LEGOBATMAN 0x006365a0
void SpecialMiniKits_Draw(MiniKitWorld *world) {
  MiniKit *item;
  nuvec_s scale;
  nuvec_s *position;
  numtx_s matrix;
  scale.x = AreaPickupScale;
  scale.y = AreaPickupScale;
  scale.z = AreaPickupScale;
  if (world->minikits == NULL || GizmoPickupSys->gizmo_type_id == -1 ||
      ((u8 *)&GizmoPickupSys->types[GizmoPickupSys->gizmo_type_id])[0xf] != 0) {
    return;
  }
  u16 spin = (u16)(i32)((f64)NuFmod(g_unk00a96020, 4.0f) * 0.25 * 65536.0);
  u16 tilt = (u16)(i32)((f64)NuSinApprox(spin * 2) * 1820.0);
  item = world->minikits->items;
  for (i32 index = 0; index < world->minikits->count; ++index, ++item) {
    if ((item->flags & 0x20) != 0) {
      if (item->at_gizmo == NULL) {
        continue;
      }
      if (GizmoGetVisibility(*(GIZMOSYS_s **)((u8 *)world + 0x2b0c),
                             (GIZMO_s *)item->at_gizmo) == 0) {
        continue;
      }
      position = (nuvec_s *)GizmoGetPos(*(GIZMOSYS_s **)((u8 *)world + 0x2b0c),
                                        (GIZMO_s *)item->at_gizmo);
      if (position == NULL) {
        continue;
      }
      NuMtxSetScale(&matrix, &scale);
      NuMtxTranslate(&matrix, position);
    } else {
      if (NuSpecialGetVisibilityFn((nuhspecial_s *)&item->special) == 0) {
        continue;
      }
      if ((item->flags & 1) == 0 && item->inst_anim != NULL &&
          item->anim_data != NULL) {
        u8 *animation = (u8 *)item->inst_anim;
        if (!(((item->flags & 2) != 0 && (animation[0x50] & 8) == 0 &&
               *(f32 *)(animation + 0x4c) <= 1.0f) ||
              ((item->flags & 8) != 0 && (animation[0x50] & 8) == 0 &&
               *(f32 *)(animation + 0x4c) >= item->end_frame) ||
              ((item->flags & 4) != 0 && (animation[0x50] & 1) != 0))) {
          continue;
        }
      }
      position = NuSpecialGetDrawPos((nuhspecial_s *)&item->special);
      matrix = *NuSpecialGetDrawMtx((nuhspecial_s *)&item->special);
      NuVecNorm((nuvec_s *)&matrix, (nuvec_s *)&matrix);
      NuVecNorm((nuvec_s *)((f32 *)&matrix + 4),
                (nuvec_s *)((f32 *)&matrix + 4));
      NuVecNorm((nuvec_s *)((f32 *)&matrix + 8),
                (nuvec_s *)((f32 *)&matrix + 8));
      NuMtxPreScale(&matrix, &scale);
    }
    if (item->pickup == NULL) {
      continue;
    }
    u8 *pickup = *(u8 **)item->pickup;
    GIZMOPICKUPTYPE_s *type;
    if ((pickup[0x18] & 0x40) != 0 && GizmoPickupSys->alternate_type != -1) {
      type = &GizmoPickupSys->types[GizmoPickupSys->alternate_type];
    } else {
      type = &GizmoPickupSys->types[pickup[0x25]];
    }
    if (type == NULL) {
      continue;
    }
    if ((item->flags & 0x10) == 0) {
      NuMtxSetScale(&matrix, &scale);
      NuMtxRotateY(&matrix, spin);
      NuMtxRotateX(&matrix, tilt);
      NuMtxTranslate(&matrix, position);
    }
    NuSpecialDrawAt((nuhspecial_s *)(*(u8 **)((u8 *)world + 0x2b04) +
                                     *(i16 *)((u8 *)type + 0x10) * 0x10),
                    &matrix);
  }
}

struct nuvec_s;
extern nuvec_s g_unk0095fd20;
int FUN_0048dc20(void);
void AddPickups(i32 type, i32 a, i32 b, i32 c, nuvec_s *pos, nuvec_s *vel,
                f32 f, i32 d, f32 g, f32 h, GameObject_s *obj, i32 e, i32 k);

// FUNCTION: LEGOBATMAN 0x00636890
void AddMiscPickups(nuvec_s *pos, i32 d, i32 type, i32 b, i32 e) {
  if (b != 0) {
    AddPickups(type, 0, b, 0, pos, &g_unk0095fd20, DAT_00850fac, d, 1.0f,
               2000000.0f, 0, e, 0);
  } else {
    AddPickups(type, FUN_0048dc20(), 0, 0, pos, &g_unk0095fd20, DAT_00850fac, d,
               1.0f, 2000000.0f, 0, e, 0);
  }
}

struct Unk636930Counter {
  u8 pad0[0x51b];
  u8 processed_flags; // 0x51b
};
struct Unk636930Type {
  u8 pad0[0xf];
  u8 disabled; // 0x0f
  u8 pad10[0x24 - 0x10];
  void (*update_fn)(Unk636d00Obj *, Unk636930Item *); // 0x24
};

// FUNCTION: LEGOBATMAN 0x00636930
static void FUN_00636930(Unk636d00Obj *world, Unk636930Item *pickup, i32 count,
                         i32 play_nearby) {
  i32 detectors;
  i32 index;
  i32 eligible;
  i32 complete;
  f32 nearest_distance;
  nuvec_s *nearest;
  GIZMOPICKUPTYPE_s *type;
  SC_COUNTER *counter;
  SC_PICKUP *counter_pickup;
  Unk636930Gizmo *gizmo;
  i32 effect_flags;
  nuvec_s position;
  f32 distance;
  f32 timer;
  if (pickup == NULL || Missions_PickupsOff(MissionSys)) {
    return;
  }
  nearest_distance = 10000.0f;
  nearest = NULL;
  detectors = 0;
  if (play_nearby && g_unk00a97d70 == 0.0f &&
      NuFmod(g_unk00a96028, 0.2f) < (f64)0.1f) {
    if (Cheats_CheckFlags(0x200)) {
      detectors = 1;
    }
    if (Cheats_CheckFlags(0x40000)) {
      detectors |= 2;
    }
  }
  SuperCounters_ResetProcessed((Owner00652b90 *)world);
  for (index = 0; index < count; ++index, ++pickup) {
    if (!(pickup->flags & 1)) {
      continue;
    }
    pickup->rotation += FRAMETIME * 16384.0;
    pickup->flags |= 0x20;
    if ((pickup->flags & 0x40) && GizmoPickupSys->alternate_type != -1) {
      type = &GizmoPickupSys->types[GizmoPickupSys->alternate_type];
    } else if ((pickup->flags & 0x100) && GizmoPickupSys->other_type != -1) {
      type = &GizmoPickupSys->types[GizmoPickupSys->other_type];
    } else {
      type = &GizmoPickupSys->types[pickup->type_index];
    }
    if (!(pickup->flags & 8) && ((Unk636930Type *)type)->disabled == 0) {
      effect_flags = type->flags;
      if (effect_flags & 0x2c) {
        eligible = 1;
        counter = SuperCounter_FindFromNameAndLevel(
            pickup->name, (SC_WORLD2 *)world, &counter_pickup);
        if (counter != NULL) {
          complete = 0;
          if ((!(pickup->flags & 2) || !(pickup->flags & 4)) &&
              !(((Unk636930Counter *)counter)->processed_flags & 1) &&
              counter_pickup->position_gizmo != NULL) {
            gizmo = counter_pickup->position_gizmo;
            if (gizmo->type_id == turret_gizmotype_id) {
              if (gizmo->object[0x13a] & 0x20) {
                complete = 1;
              }
            } else if (gizmo->type_id == blowup_gizmotype_id) {
              if (gizmo->object[0xa0] & 1) {
                complete = 1;
              }
            } else if (gizmo->type_id == g_unk00960a3c) {
              if (gizmo->object[0x71] == 2) {
                complete = 1;
              }
            }
          }
          if (complete ||
              SuperCounter_AnyCollected((SUPERCOUNTER *)counter,
                                        (WORLDINFO_s *)world) ||
              ((((Unk636930Counter *)counter)->processed_flags & 1) &&
               (((Unk636930Counter *)counter)->processed_flags & 2))) {
            eligible = 0;
          }
          ((Unk636930Counter *)counter)->processed_flags |= 2;
        }
        if (eligible) {
          if (((detectors & 1) && (effect_flags & 4)) ||
              ((detectors & 2) && (effect_flags & 8))) {
            position.x = pickup->position.x;
            position.y = pickup->position.y + 0.2f;
            position.z = pickup->position.z;
            MiniKitDetector(&position);
          }
          if (play_nearby) {
            distance = NuVecDistSqr(&pickup->position,
                                    (nuvec_s *)((u8 *)GameCam + 0x11c), NULL);
            if (distance < nearest_distance) {
              nearest_distance = distance;
              nearest = &pickup->position;
            }
          }
        }
      }
    }
    if (pickup->timer > 0.0f) {
      if (pickup->timer <= 2.0f) {
        if (pickup->timer <= 0.0f) {
          pickup->flags &= ~2;
        } else if (PickupFlickerFrame % 6 >= 3) {
          pickup->flags &= ~0x20;
        }
      }
      if (MiniCutCam != 2) {
        timer = pickup->timer - FRAMETIME;
        pickup->timer = timer;
        if (timer < 0.0f) {
          pickup->flags &= ~1;
        }
      }
    }
    if (((Unk636930Type *)type)->disabled == 0 && !(pickup->flags & 8) &&
        (pickup->flags & 2) && (pickup->flags & 4) &&
        ((Unk636930Type *)type)->update_fn != NULL) {
      ((Unk636930Type *)type)->update_fn(world, pickup);
    }
  }
  if (nearest != NULL) {
    f32 volume = 1.0f - NuFsqrt(nearest_distance) / 10.0;
    if (volume < 0.1f) {
      volume = 0.1f;
    }
    GameAudio_PlaySfxAndSetVolume(0x37, nearest, volume);
  }
}

// FUNCTION: LEGOBATMAN 0x00636d00
void FUN_00636d00(Unk636d00Obj *o) {
  if (o != 0) {
    FUN_00636930(o, (Unk636930Item *)o->sys->a, o->sys->c, 1);
    FUN_00636930(o, (Unk636930Item *)o->sys->b, 0x40, 0);
  }
}

// from saga legoapi/characters/core/charplatforms.cpp
// FUNCTION: LEGOBATMAN 0x00638f90
void CharPlatforms_Configure(WORLDINFO_s *world, char *config) {
  world->char_platform_sys = NULL;
  if (world->scn140 == NULL)
    return;

  NUFPAR *parser = NuFParCreateMem("CharPlatforms", config, 0xffff);
  if (parser == NULL)
    return;

  world->buf104.addr = (world->buf104.addr + 3) & ~3;
  CHARPLATFORMSYS_s *system = (CHARPLATFORMSYS_s *)world->buf104.void_ptr;
  world->char_platform_sys = system;
  system->scene = world->scn140;
  world->char_platform_sys->platform_count = 0;

  while (NuFParGetLine(parser) != 0) {
    if (NuFParGetWord(parser) == 0)
      break;
    if (NuStrICmp(parser->word_buf, "char_platform") != 0 ||
        NuFParGetWord(parser) == 0)
      continue;

    system = world->char_platform_sys;
    CHARPLATFORM_s *platform = &system->platforms[system->platform_count];
    platform->object_id = CharIDFromName(parser->word_buf);
    if (platform->object_id == -1 || NuFParGetWord(parser) == 0)
      continue;
    if (NuSpecialFind(world->scn140, &platform->special, parser->word_buf, 1) ==
        0)
      continue;

    platform->platform_id = -1;
    platform->object = NULL;
    world->char_platform_sys->platform_count++;
  }

  NuFParDestroy(parser);
  if (world->char_platform_sys->platform_count > 0) {
    world->buf104.addr = (world->buf104.addr + sizeof(CHARPLATFORMSYS_s) +
                          (world->char_platform_sys->platform_count - 1) *
                              sizeof(CHARPLATFORM_s) +
                          3) &
                         ~3;
  } else {
    world->char_platform_sys = NULL;
  }
}

struct CharPlatformEntry {
  u8 pad00[2];
  i16 plat_id;
  GameObject_s *object;
  u8 pad08[0x0c];
};

struct CharPlatformSys {
  u8 pad00[4];
  i32 count;
  u8 pad08[0x0c];
  CharPlatformEntry entries[1];
};

struct Unk639100Obj {
  char pad0[0x1fc];
  u32 flags;
  char pad200[0x15bc - 0x200];
  i16 plat;
  char pad15be[0x1648 - 0x15be];
};
struct Unk639100Entry {
  char pad0[0xc];
  i16 id;
  i16 plat;
  GameObject_s *object;
};
struct Unk639100Sys {
  char pad0[4];
  i32 count;
  Unk639100Entry entries[1];
};
extern i32 HIGHGAMEOBJECT;
extern Unk639100Obj *g_unk00ab364c;
extern "C" i32 FindPlatInst(i32 instance);
extern i32 NuSpecialGetInstanceix(void *handle);
extern "C" void NuSpecialSetVisibility(void *special_ptr, i32 visible);
GameObject_s *FindGameObject(i32 character_id, u32 required_flags,
                             i32 alive_only, i32 vehicle_only,
                             i32 non_level_only);

// FUNCTION: LEGOBATMAN 0x00639100
void FUN_00639100(Unk639100Sys *sys) {
  if (sys != 0) {
    Unk639100Obj *o = g_unk00ab364c;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
      if ((o->flags & 1) != 0) {
        o->plat = -1;
      }
    }
    i32 i = 0;
    if (i < sys->count) {
      Unk639100Entry *e = sys->entries;
      do {
        NuSpecialSetVisibility(e, 0);
        e->plat = (i16)FindPlatInst(NuSpecialGetInstanceix(e));
        e->object = 0;
        if (e->plat != -1) {
          GameObject_s *g = FindGameObject(e->id, 0, 0, 0, 1);
          if (g != 0) {
            *(i16 *)((char *)g + 0x15bc) = e->plat;
            e->object = g;
          }
        }
        i++;
        e++;
      } while (i < sys->count);
    }
  }
}

struct Unk6391b0Obj {
  char pad0[0x50];
  char *p50;
  char *p54;
  char pad58[0xb8 - 0x58];
  f32 mtx[16];
  char padf8[0x1fc - 0xf8];
  u32 flags;
  char pad200[0x257 - 0x200];
  char b257;
  char pad258[0x1310 - 0x258];
  u32 f1310;
  char pad1314[0x15bc - 0x1314];
  i16 plat;
  char pad15be[0x1648 - 0x15be];
};
struct Unk6391b0Mtx {
  f32 m[16];
};

extern f32 g_unk00a96020;
extern Unk6391b0Mtx *NuSpecialGetDrawMtx(void *sp);
extern void NuSpecialUpdate(void *sp);

// FUNCTION: LEGOBATMAN 0x006391b0
void FUN_006391b0(Unk639100Sys *sys) {
  if (sys == 0) {
    return;
  }
  for (i32 i = 0; i < sys->count; i++) {
    Unk639100Entry *e = &sys->entries[i];
    if (e->id == -1) {
      continue;
    }
    i32 vis = 0;
    Unk6391b0Obj *o = (Unk6391b0Obj *)g_unk00ab364c;
    for (i32 j = 0; j < HIGHGAMEOBJECT; j++, o++) {
      if ((o->flags & 1) && (o->flags & 0x1000) && o->b257 == 0 &&
          o->plat == e->plat) {
        Unk6391b0Mtx *m = NuSpecialGetDrawMtx(e);
        if (m != 0) {
          f32 *src;
          if ((o->f1310 & 0x20) &&
              *(char *)(*(char **)(o->p54 + 0x24) + 0x222) != -1 &&
              *(i32 *)(o->p50 +
                       *(char *)(*(char **)(o->p54 + 0x24) + 0x222) * 4 +
                       0x14) != 0) {
            src = (f32 *)((char *)o + 0xb98 +
                          *(char *)(*(char **)(o->p54 + 0x24) + 0x222) * 64);
          } else {
            src = o->mtx;
          }
          *m = *(Unk6391b0Mtx *)src;
          f32 t = g_unk00a96020 + g_unk00a96020;
          if (t < 1.0f) {
            m->m[13] = m->m[13] - (1.0f - t);
          }
          NuSpecialUpdate(e);
        }
        vis = 1;
        break;
      }
    }
    NuSpecialSetVisibility(e, vis);
  }
}

// FUNCTION: LEGOBATMAN 0x006392e0
GameObject_s *CharPlatform_FindObjFromPlatID(CharPlatformSys *sys,
                                             i32 plat_id) {
  if (sys == 0) {
    return 0;
  }
  for (i32 i = 0; i < sys->count; i++) {
    if (sys->entries[i].object != 0 && sys->entries[i].plat_id == plat_id) {
      return sys->entries[i].object;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006394f0
i32 FaceOpponent(GameObject_s *object, nuvec_s *position) {
  if (position == 0) {
    GameObject_s *target = object->force_target;
    if (target != 0) {
      if (!(target->flags1fc & 1) || !(target->flags1fc & 0x1000)) {
        return 0;
      }
      if (target->b257 != 0) {
        return 0;
      }
      position = &target->position;
    } else {
      if (object->blowup_target == 0) {
        return 0;
      }
      position = &object->blowup_target->mid_position;
    }
  }
  if (position != 0) {
    object->facing_angle = NuAtan2D(position->x - object->position.x,
                                    position->z - object->position.z);
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00639670
void SetWeaponOut(GameObject_s *object) {
  if (g_unk00962144 == 0) {
    char context = object->b9db;
    if (context != -1 &&
        (context == LEGOCONTEXT_WEAPONIN || context == LEGOCONTEXT_WEAPONOUT)) {
      object->b9db = -1;
    }
    object->weapon_scale = 1.0f;
    object->flags130c |= 0x80000;
    object->weapon_scale_state = 0;
  }
}

i32 CurrentAnim(ANIMPACKET_s *packet);
i32 GameAudio_GetPlrSfxBits(void *object_ptr);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

// GLOBAL: LEGOBATMAN 0x00ace08c
extern i32 WeaponInOut_NoAIJediSfx;

static __forceinline void FastWeaponOutSfx(GameObject_s *object) {
  if (object->weapon_scale_state == 1)
    return;
  i32 current_animation = CurrentAnim((ANIMPACKET_s *)((u8 *)object + 8));
  if (current_animation != -1) {
    if (((Unk_GameObject50_08_204 **)object->p50->p08)[current_animation] !=
            0 &&
        (((Unk_GameObject50_08_204 **)object->p50->p08)[current_animation]
             ->flags4 &
         0x100000) != 0)
      return;
  }
  u32 model_flags = object->p54->model_flags;
  if ((model_flags & 8) != 0) {
    if (object->b24c != -1 || WeaponInOut_NoAIJediSfx == 0) {
      GameAudio_PlaySfx(0x53, &object->v80, GameAudio_GetPlrSfxBits(object), 1);
    }
  } else if ((model_flags & 0x80) != 0) {
    GameAudio_PlaySfx(0x5b, &object->v80, 0, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x006396c0
void FastWeaponOut(GameObject_s *object, i32 force_sound) {
  if (g_unk00962144 == 0) {
    char context = object->b9db;
    if (context != -1 &&
        (context == LEGOCONTEXT_WEAPONIN || context == LEGOCONTEXT_WEAPONOUT)) {
      object->b9db = -1;
    }
    if (force_sound != 0 && object->weapon_scale == 0.0f)
      FastWeaponOutSfx(object);
    object->weapon_scale_rate = 5.0f;
    object->weapon_scale_state = 1;
  }
}

extern i32 (*Fighting_WeaponOutActionFn)(GameObject_s *);
extern "C" float NuAnimEndFrame(void *animation_data);
f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
// FUNCTION: LEGOBATMAN 0x006397b0

void SlowWeaponOut(GameObject_s *object) {
  i32 action;
  f32 end;
  f32 start;
  f32 finish;
  if (g_unk00962144 == 0) {
    if (LEGOCONTEXT_WEAPONOUT != -1 && Fighting_WeaponOutActionFn != NULL) {
      action = Fighting_WeaponOutActionFn(object);
      if (action != -1 && ((void **)object->p50->p0c)[action] != NULL) {
        end = NuAnimEndFrame(((void **)object->p50->p0c)[action]);
        start = AnimListFrame((CHARACTERMODEL_s *)object->p50, action, 0);
        if (start < 1.0f) {
          start = 1.0f;
        }
        if (start >= 1.0f && start < end) {
          finish = AnimListFrame((CHARACTERMODEL_s *)object->p50, action, 1);
          if (finish > end) {
            finish = end;
          }
          if (finish > start) {
            object->b9db = (i8)LEGOCONTEXT_WEAPONOUT;
            object->s9d0 = (i16)action;
            object->f98c =
                AnimDuration(object->type15b0, (i16)action, 0.0f, 0.0f, 1);
            object->weapon_scale = 0.0f;
            return;
          }
        }
      }
    }
    FastWeaponOut(object, 1);
  }
}

void ResetCharacterIdle(GameObject_s *object, i32 mode, i32 animation);
static __forceinline f32 DecTimer(f32 *p) {
  *p -= FRAMETIME;
  return *p;
}
// FUNCTION: LEGOBATMAN 0x00639900
void WeaponOutCode(GameObject_s *object) {
  f32 start;
  f32 end;
  f32 *time;
  if (g_unk00962144 != 0 || LEGOCONTEXT_WEAPONOUT == -1 ||
      object->b9db != LEGOCONTEXT_WEAPONOUT) {
    return;
  }
  if (object->p112c->f28 > 0.0f &&
      (*((u8 *)object->p54->p24 + 0x147) & 1) == 0) {
    if (object->weapon_scale == 0.0f && object->weapon_scale_state != 1) {
      FastWeaponOut(object, 0);
    }
    object->b9db = -1;
    return;
  }
  if ((((u8 *)object)[0x39] && *(i16 *)((u8 *)object + 0x3c) != object->s9d0) ||
      (!((u8 *)object)[0x39] &&
       *(i16 *)((u8 *)object + 0x3e) != object->s9d0)) {
    object->weapon_scale = 0.0f;
    return;
  }
  start = AnimListFrame((CHARACTERMODEL_s *)object->p50, object->s9d0, 0);
  object->f98c -= FRAMETIME;
  if (object->f98c <= 0.0f) {
    object->b9db = -1;
    if (object->weapon_scale != 0.0f) {
      return;
    }
  } else {
    if (object->weapon_scale != 0.0f || object->weapon_scale_state == 1 ||
        object->requested_anim != object->s9d0) {
      return;
    }
    time = ((u8 *)object)[0x39] ? (f32 *)((u8 *)object + 0x1c)
                                : (f32 *)((u8 *)object + 8);
    if (!(*time >= start)) {
      return;
    }
  }
  end = AnimListFrame((CHARACTERMODEL_s *)object->p50, object->s9d0, 1);
  object->weapon_scale_state = 1;
  object->weapon_scale_rate =
      1.0f / AnimDuration(object->type15b0, object->s9d0, start, end, 0);
  if ((object->p54->model_flags & 8) != 0) {
    if (object->b24c != -1 || WeaponInOut_NoAIJediSfx == 0) {
      GameAudio_PlaySfx(0x53, &object->v80, GameAudio_GetPlrSfxBits(object), 1);
    }
  } else {
    GameAudio_PlaySfx(0x5b, &object->v80, 0, 1);
  }
  ResetCharacterIdle(object, 1, object->s162c);
}

// FUNCTION: LEGOBATMAN 0x00639b10
void KeepWeaponOut(GameObject_s *object) {
  if (g_unk00962144 == 0) {
    object->weapon_scale = 1.0f;
    object->flags130c |= 0x80000;
    object->weapon_scale_state = 0;
    object->flags140c |= 0x100;
  }
}

// FUNCTION: LEGOBATMAN 0x00639b50
void SetWeaponIn(GameObject_s *object) {
  if (g_unk00962144 == 0) {
    char context = object->b9db;
    if (context != -1 &&
        (context == LEGOCONTEXT_WEAPONIN || context == LEGOCONTEXT_WEAPONOUT)) {
      object->b9db = -1;
    }
    object->weapon_scale = 0.0f;
    object->flags130c &= ~0x80000;
    object->weapon_scale_state = 0;
  }
}

static __forceinline void FastWeaponInSfx(GameObject_s *object) {
  if (object->weapon_scale_state == 2)
    return;
  i32 current_animation = CurrentAnim((ANIMPACKET_s *)((u8 *)object + 8));
  if (current_animation != -1) {
    if (((Unk_GameObject50_08_204 **)object->p50->p08)[current_animation] !=
            0 &&
        (((Unk_GameObject50_08_204 **)object->p50->p08)[current_animation]
             ->flags4 &
         0x200000) != 0)
      return;
  }
  u32 model_flags = object->p54->model_flags;
  if ((model_flags & 8) != 0) {
    if (object->b24c != -1 || WeaponInOut_NoAIJediSfx == 0) {
      GameAudio_PlaySfx(0x52, &object->v80, GameAudio_GetPlrSfxBits(object), 1);
    }
  } else if ((model_flags & 0x80) != 0) {
    GameAudio_PlaySfx(0x5a, &object->v80, 0, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x00639ba0
void FastWeaponIn(GameObject_s *object, i32 force_sound) {
  if (g_unk00962144 == 0) {
    char context = object->b9db;
    if (context != -1 &&
        (context == LEGOCONTEXT_WEAPONIN || context == LEGOCONTEXT_WEAPONOUT)) {
      object->b9db = -1;
    }
    if (force_sound != 0 && object->weapon_scale == 1.0f)
      FastWeaponInSfx(object);
    object->weapon_scale_rate = 5.0f;
    object->weapon_scale_state = 2;
  }
}

void Unk00574270(i32 index);
void PlayerItem_ReleaseBlowup(nuvec_s *pos, i32 drop);
void Unk005f13d0(GameObject_s *obj);
extern "C" void NuListRemove(NULISTHDR *list, NULISTLNK *node);
extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);

// FUNCTION: LEGOBATMAN 0x005f3440
void PlayerItems_RemoveItem(GameObject_s *obj, PLAYERITEM_s *item, i32 drop) {
  if (obj != 0 && item != 0 && (item->flags & 1) != 0) {
    PLAYERITEMTYPE_s *type = item->type;
    if ((type->flags & 0x8000) != 0 && type->wf8 != -1 &&
        *(i16 *)((u8 *)obj + 0xb54) != -1) {
      Unk00574270(*(i16 *)((u8 *)obj + 0xb54));
      *(i16 *)((u8 *)obj + 0xb54) = -1;
      *((u8 *)obj + 0xb57) = 0;
    }
    if (*(PLAYERITEM_s **)((u8 *)obj + 0xb20) == item)
      *(PLAYERITEM_s **)((u8 *)obj + 0xb20) = 0;
    if (drop != 0)
      PlayerItem_ReleaseBlowup(&item->pos, drop);
    NuListRemove((NULISTHDR *)((u8 *)obj + 0xb18), &item->link);
    memset(item, 0, sizeof(*item));
    NuListAppend((NULISTHDR *)((u8 *)obj + 0xb10), &item->link);
    Unk005f13d0(obj);
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_playeritems_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
}

extern i32 g_unk00960480;
extern u32 g_unk0095f72c;
extern f32 FRAMETIME;

struct Unk0063a2f0Def {
  char pad0[0x13c];
  u32 flags;
};
struct Unk0063a2f0Inner {
  char pad0[0x24];
  Unk0063a2f0Def *def;
};
struct Unk0063a2f0Obj {
  char pad0[0x54];
  Unk0063a2f0Inner *inner;
  char pad58[0x9db - 0x58];
  i8 b9db;
  char pad9dc[3];
  u8 b9df;
};
extern i32 g_unk009604a8;

i32 FUN_004c1bd0(void *);
i32 GameAudio_GetPlrSfxBits(void *object_ptr);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
struct Unk0063a2a0Obj {
  char pad0[0x80];
  nuvec_s v80;
  char pad8c[0x9a8 - 0x8c];
  void *p9a8;
};

struct Unk63a200Sys {
  char pad0[8];
  i32 count;
};
struct Unk63a200Ent {
  i32 a;
  u32 flags;
};
struct Unk63a200Fl {
  char pad0[0xc];
  i32 *flags;
};
struct Unk63a200Obj {
  char pad0[0x50];
  Unk63a200Fl *p50;
  char pad54[0x9d0 - 0x54];
  i16 s9d0;
  char pad9d2[0x12fc - 0x9d2];
  i16 s12fc;
};
extern Unk63a200Sys *apicharsys;
extern Unk63a200Ent *g_unk00942cb0;

struct Obj0063a110 {
  char pad0[0x11d8];
  f32 f11d8;
  f32 f11dc;
  char pad1[0x130c - 0x11e0];
  u32 f130c;
  char pad2[0x131d - 0x1310];
  u8 f131d;
};

extern i32 (*Fighting_WeaponInActionFn)(GameObject_s *);

// FUNCTION: LEGOBATMAN 0x00639c90
void SlowWeaponIn(GameObject_s *object) {
  i32 action;
  f32 end;
  f32 start;
  f32 finish;
  if (g_unk00962144 == 0) {
    if (LEGOCONTEXT_WEAPONIN != -1) {
      action = -1;
      if (Fighting_WeaponInActionFn != NULL) {
        action = Fighting_WeaponInActionFn(object);
      }
      if (((void **)object->p50->p0c)[action] != NULL) {
        end = NuAnimEndFrame(((void **)object->p50->p0c)[action]);
        start = AnimListFrame((CHARACTERMODEL_s *)object->p50, action, 0);
        if (start < 1.0f) {
          start = 1.0f;
        }
        if (start >= 1.0f && start < end) {
          finish = AnimListFrame((CHARACTERMODEL_s *)object->p50, action, 1);
          if (finish > end) {
            finish = end;
          }
          if (finish > start) {
            object->b9db = (i8)LEGOCONTEXT_WEAPONIN;
            object->s9d0 = (i16)action;
            object->f98c =
                AnimDuration(object->type15b0, (i16)action, 0.0f, 0.0f, 1);
            object->weapon_scale = 1.0f;
            return;
          }
        }
      }
    }
    FastWeaponIn(object, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x00639dd0
void WeaponInCode(GameObject_s *object) {
  f32 start;
  f32 left;
  f32 *time;
  if (g_unk00962144 != 0 || LEGOCONTEXT_WEAPONIN == -1 ||
      object->b9db != LEGOCONTEXT_WEAPONIN) {
    return;
  }
  if (object->p112c->f28 > 0.0f &&
      (*((u8 *)object->p54->p24 + 0x147) & 1) == 0) {
    if (object->weapon_scale == 1.0f && object->weapon_scale_state != 2) {
      FastWeaponIn(object, 0);
    }
    object->b9db = -1;
    return;
  }
  if ((((u8 *)object)[0x39] && *(i16 *)((u8 *)object + 0x3c) != object->s9d0) ||
      (!((u8 *)object)[0x39] &&
       *(i16 *)((u8 *)object + 0x3e) != object->s9d0)) {
    object->weapon_scale = 1.0f;
    return;
  }
  start = AnimListFrame((CHARACTERMODEL_s *)object->p50, object->s9d0, 0);
  left = object->f98c - FRAMETIME;
  object->f98c = left;
  if (left <= 0.0f) {
    object->b9db = -1;
    if (object->weapon_scale != 1.0f) {
      return;
    }
  } else {
    if (object->weapon_scale != 1.0f || object->weapon_scale_state == 2 ||
        object->requested_anim != object->s9d0) {
      return;
    }
    time = ((u8 *)object)[0x39] ? (f32 *)((u8 *)object + 0x1c)
                                : (f32 *)((u8 *)object + 8);
    if (!(*time >= start)) {
      return;
    }
  }
  f32 end = AnimListFrame((CHARACTERMODEL_s *)object->p50, object->s9d0, 1);
  object->weapon_scale_state = 2;
  object->weapon_scale_rate =
      1.0f / AnimDuration(object->type15b0, object->s9d0, start, end, 0);
  if ((object->p54->model_flags & 8) != 0) {
    if (object->b24c != -1 || WeaponInOut_NoAIJediSfx == 0) {
      GameAudio_PlaySfx(0x52, &object->v80, GameAudio_GetPlrSfxBits(object), 1);
    }
  } else {
    GameAudio_PlaySfx(0x5a, &object->v80, 0, 1);
  }
  ResetCharacterIdle(object, 1, object->s162c);
}

// FUNCTION: LEGOBATMAN 0x0063a110
void FUN_0063a110(Obj0063a110 *o) {
  if (g_unk00962144 != 0) {
    return;
  }
  switch (o->f131d) {
  case 1:
    o->f11d8 = SeekLinearF(o->f11d8, 1.0f, o->f11dc * FRAMETIME);
    if (o->f11d8 >= 1.0f) {
      o->f130c |= 0x80000;
      o->f131d = 0;
    }
    break;
  case 2:
    o->f11d8 = SeekLinearF(o->f11d8, 0.0f, o->f11dc * FRAMETIME);
    if (o->f11d8 <= 0.0f) {
      o->f130c &= ~0x80000;
      o->f131d = 0;
    }
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x00639fe0
void FUN_00639fe0(GameObject_s *object) {
  if (g_unk00962144 != 0) {
    return;
  }
  object->flags130c &= ~0x80000;
  object->weapon_scale = 0.0f;
  object->flags140c &= ~0x100;
  object->weapon_scale_state = 0;
}

// FUNCTION: LEGOBATMAN 0x0063a020
void FUN_0063a020(GameObject_s *object) {
  if (g_unk00962144 != 0) {
    return;
  }
  char context = object->b9db;
  if (context != -1 &&
      (context == LEGOCONTEXT_WEAPONOUT || context == LEGOCONTEXT_WEAPONIN)) {
    return;
  }
  i32 anim = CurrentAnim((ANIMPACKET_s *)((u8 *)object + 8));
  if (anim == -1) {
    return;
  }
  if (((Unk_GameObject50_08_204 **)object->p50->p08)[anim] == 0) {
    return;
  }
  u32 f = ((Unk_GameObject50_08_204 **)object->p50->p08)[anim]->flags4;
  if (f & 0x100000) {
    if (!(object->weapon_scale > 0.0f)) {
      return;
    }
    if (*((u8 *)object + 0x38) & 4) {
      if (*((u8 *)object + 0x39) != 0) {
        FastWeaponIn(object, 0);
        return;
      }
    } else if (object->weapon_scale_state == 2) {
      return;
    }
    SetWeaponIn(object);
  } else if (f & 0x200000) {
    if (!(object->weapon_scale < 1.0f)) {
      return;
    }
    if (*((u8 *)object + 0x38) & 4) {
      if (*((u8 *)object + 0x39) != 0) {
        FastWeaponOut(object, 0);
        return;
      }
    } else if (object->weapon_scale_state == 1) {
      return;
    }
    SetWeaponOut(object);
  }
}

// FUNCTION: LEGOBATMAN 0x0063a200
i32 NewBlockAction(Unk63a200Obj *obj) {
  i32 list[3];
  i32 n = 0;
  i32 i;
  for (i = 0; n < 3 && i < apicharsys->count; i++) {
    if ((g_unk00942cb0[i].flags & 8) && obj->p50->flags[i] != 0) {
      list[n] = i;
      n++;
    }
  }
  if (n == 0)
    return 0;
  i32 v;
  if (n > 1) {
    do {
      v = list[qrand() / (0xffff / n + 1)];
    } while (v == obj->s12fc);
  } else {
    v = list[0];
  }
  obj->s12fc = (i16)v;
  obj->s9d0 = (i16)v;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0063a2a0
void FUN_0063a2a0(Unk0063a2a0Obj *obj) {
  if (obj->p9a8 != NULL && FUN_004c1bd0(obj->p9a8) != 0) {
    GameAudio_PlaySfx(0x54, &obj->v80, GameAudio_GetPlrSfxBits(obj->p9a8), 0);
  }
}

// FUNCTION: LEGOBATMAN 0x0063a2f0
i32 FUN_0063a2f0(Unk0063a2f0Obj *obj) {
  i32 id = obj->b9db;
  if ((CInfo[id].flags & 0x10000) != 0) {
    return 1;
  }
  if (g_unk0096049c != -1 && id == g_unk0096049c && obj->b9df == 3) {
    return 1;
  }
  if ((obj->inner->def->flags & 0x8000) && g_unk009604a8 != 0 &&
      id == g_unk009604a8) {
    return 1;
  }
  return 0;
}

struct Unk0063a360Obj {
  char pad0[0x50];
  void *model;           // 0x50
  Unk0063a2f0Inner *p54; // 0x54
  char pad58[2];
  u16 facing; // 0x5a
  char pad5c[0x80 - 0x5c];
  nuvec_s v80; // 0x80
  char pad8c[0xac - 0x8c];
  f32 radius; // 0xac
  char padb0[0x1dc - 0xb0];
  f32 bounds_radius; // 0x1dc
  char pad1e0[0x9a8 - 0x1e0];
  Unk0063a360Obj *force_target; // 0x9a8
  char *blowup;                 // 0x9ac
  char pad9b0[0x9d0 - 0x9b0];
  i16 s9d0; // 0x9d0
  char pad9d2[0x9db - 0x9d2];
  i8 b9db; // 0x9db
  char pad9dc[3];
  u8 b9df; // 0x9df
  char pad9e0[0x1440 - 0x9e0];
  f32 velocity_x; // 0x1440
  f32 f1444;
  f32 velocity_z; // 0x1448
};
extern i32 g_unk0096049c;
extern "C" f32 NuFsqrt(f32 f);

// FUNCTION: LEGOBATMAN 0x0063a360
i32 StepBackFromTarget(Unk0063a360Obj *object) {
  nuvec_s *target_position;
  char *blowup = object->blowup;
  f32 inner_distance;
  f32 outer_distance;
  f32 speed;
  f32 distance_squared;
  f32 blend;
  if (blowup != 0) {
    target_position = (nuvec_s *)(blowup + 0x58);
    if (g_unk009604a8 != -1 && object->b9db == g_unk009604a8) {
      inner_distance = object->radius * 1.75 + *(f32 *)(blowup + 0xb4);
      outer_distance = object->radius * 2.25 + *(f32 *)(blowup + 0xb4);
    } else if (g_unk0096049c != -1 && object->b9db == g_unk0096049c &&
               object->b9df == 3) {
      inner_distance = object->radius * 0.75 + *(f32 *)(blowup + 0xb4);
      outer_distance = object->radius * 2.25 + *(f32 *)(blowup + 0xb4);
    } else {
      inner_distance = object->radius * 0.75 + *(f32 *)(blowup + 0xb4);
      outer_distance = object->radius * 1.25 + *(f32 *)(blowup + 0xb4);
    }
  } else {
    if ((object->p54->def->flags & 0x8000) == 0 || object->force_target == 0) {
      return 0;
    }
    if ((g_unk009604a8 == -1 || object->b9db != g_unk009604a8) &&
        (g_unk0096049c == -1 || object->b9db != g_unk0096049c ||
         object->b9df != 3)) {
      return 0;
    }
    target_position = &object->force_target->v80;
    inner_distance =
        object->bounds_radius * 1.75 + object->force_target->bounds_radius;
    outer_distance =
        object->bounds_radius * 2.25 + object->force_target->bounds_radius;
  }
  if (target_position == 0) {
    return 0;
  }
  speed = AnimSpeedZ(object->model, object->s9d0);
  if (speed == 0.0f) {
    return 0;
  }
  distance_squared = NuVecXZDistSqr(&object->v80, target_position, 0);
  if (distance_squared >= outer_distance * outer_distance) {
    return 0;
  }
  if (inner_distance * inner_distance >= distance_squared) {
    blend = 1.0f;
  } else {
    blend = 1.0f - (NuFsqrt(distance_squared) - inner_distance) /
                       (outer_distance - inner_distance);
  }
  speed = (-speed - speed) * blend + speed;
  object->velocity_x = NuSinApprox(object->facing) * speed;
  object->velocity_z = speed * NuSinApprox(object->facing + 0x4000);
  return 1;
}

struct Unk0063a5a0View {
  char pad0[0x80];
  nuvec_s v80;
  char pad8c[0x9a8 - 0x8c];
  void *p9a8;
  char pad9ac[0x9e4 - 0x9ac];
  u32 f9e4;
  char pad9e8[0x131e - 0x9e8];
  u8 b131e;
  u8 b131f;
};
i32 Player_HasDoubleWeaponDamage(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x0063a5a0
void FUN_0063a5a0(Unk0063a5a0View *o, u8 v) {
  o->f9e4 |= 0x40;
  o->b131e |= 5;
  o->b131f = v;
  if (*((u8 *)o + 0x1fc) & 0x80) {
    if (Player_HasDoubleWeaponDamage((GameObject_s *)o) != 0) {
      o->b131f += o->b131f;
    }
  }
  if (o->p9a8 != NULL && FUN_004c1bd0(o->p9a8) != 0) {
    GameAudio_PlaySfx(0x54, &o->v80, GameAudio_GetPlrSfxBits(o->p9a8), 0);
  }
}

struct nuvec_s;
void FUN_005a0300(i32 sfx_id, char *obj, nuvec_s *position, i32 unused);
extern i32 (*g_unk00ace090)(char *);

// FUNCTION: LEGOBATMAN 0x0063a620
void FUN_0063a620(char *obj) {
  if (g_unk00ace090 != NULL) {
    if (g_unk00ace090(obj) == 2) {
      *(f32 *)(obj + 0x1270) = 0.0f;
      *(u8 *)(obj + 0x9db) = 0xff;
    } else if (g_unk00960480 != -1 &&
               NewBlockAction((Unk63a200Obj *)obj) != 0) {
      u8 c = (u8)g_unk00960480;
      *(f32 *)(obj + 0x98c) = g_unk00851124;
      *(u8 *)(obj + 0x9db) = c;
      FUN_005a0300(0, obj, NULL, 1);
    } else {
      *(u8 *)(obj + 0x9db) = 0xff;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0063a690
void FUN_0063a690(char *obj) {
  if (g_unk00960480 != -1 && *(i8 *)(obj + 0x9db) == g_unk00960480) {
    if (*(f32 *)(obj + 0x98c) > 0.0f) {
      *(f32 *)(obj + 0x98c) = *(f32 *)(obj + 0x98c) - FRAMETIME;
    } else if ((*(u32 *)(*(char **)(obj + 0x112c) + 4) & g_unk0095f72c) == 0) {
      *(i8 *)(obj + 0x9db) = -1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0063a6f0
void FUN_0063a6f0(char *obj) {
  if (g_unk00960480 != -1 && *(i8 *)(obj + 0x9db) == g_unk00960480) {
    if (*(f32 *)(obj + 0x98c) > 0.0f) {
      *(f32 *)(obj + 0x98c) = *(f32 *)(obj + 0x98c) - FRAMETIME;
    } else if ((*(u32 *)(*(char **)(obj + 0x112c) + 4) & g_unk0095f72c) == 0) {
      *(i8 *)(obj + 0x9db) = -1;
    }
  }
}

i32 CollectMatching(Unk5e7600Obj *obj, Unk5e7600Ent *ents, i32 n, u32 mask,
                    i16 *out, i32 max);

struct Unk63acd0Inner {
  char pad0[0x14e];
  u8 b14e;
};
struct Unk63acd0Link {
  char pad0[0x24];
  Unk63acd0Inner *p24;
};
struct Unk63acd0Obj {
  char pad0[0x50];
  Unk5e7600Obj *p50;
  Unk63acd0Link *p54;
};

struct Unk63a750Anim {
  u8 pad0[0xa];
  u8 locator;
};
struct Unk63a750Model {
  u8 pad0[8];
  Unk63a750Anim **anims;
};
struct Unk63a750CharData {
  u8 pad0[0xb0];
  f32 movement_speed; // 0xb0
  u8 padb4[0x13c - 0xb4];
  u32 flags13c;
  u8 pad140[0x148 - 0x140];
  u32 flags148;
  u8 pad14c[0x1b4 - 0x14c];
  u16 sfx;
};
struct Unk63a750Def {
  u8 pad0[4];
  u32 flags4;
  u8 pad8[0x24 - 8];
  Unk63a750CharData *data;
};
struct Unk63a750Blowup {
  u8 pad0[0x58];
  nuvec_s mid_position; // 0x58
  u8 pad64[0x68 - 0x64];
  f32 min_y; // 0x68
  u8 pad6c[0x74 - 0x6c];
  f32 max_y; // 0x74
  u8 pad78[0xa0 - 0x78];
  u32 status; // 0xa0
};
struct Unk63a750Obj {
  u8 pad0[0x50];
  Unk63a750Model *model; // 0x50
  Unk63a750Def *def;     // 0x54
  u8 pad58[0x5a - 0x58];
  u16 facing; // 0x5a
  u8 pad5c[0x68 - 0x5c];
  f32 velocity_x; // 0x68
  u8 pad6c[0x70 - 0x6c];
  f32 velocity_z; // 0x70
  u8 pad74[0x80 - 0x74];
  nuvec_s position; // 0x80
  u8 pad8c[0xa4 - 0x8c];
  f32 scale; // 0xa4
  u8 pada8[0x17c - 0xa8];
  f32 min_y; // 0x17c
  u8 pad180[0x188 - 0x180];
  f32 max_y; // 0x188
  u8 pad18c[0x1fc - 0x18c];
  u32 flags; // 0x1fc
  u8 pad200[0x24c - 0x200];
  i8 player_index; // 0x24c
  u8 pad24d[0x257 - 0x24d];
  u8 b257;
  u8 pad258[0x9ac - 0x258];
  Unk63a750Blowup *blowup; // 0x9ac
  u8 pad9b0[0x9d0 - 0x9b0];
  i16 context_animation; // 0x9d0
  u8 pad9d2[0x9da - 0x9d2];
  u8 multiplier_count; // 0x9da
  i8 context;          // 0x9db
  u8 pad9dc[0x9df - 0x9dc];
  u8 movement_state; // 0x9df
  u8 pad9e0[0x9e4 - 0x9e0];
  u32 context_flags; // 0x9e4
  u8 pad9e8[0xb88 - 0x9e8];
  Unk63a750Anim *pb88;
  u8 padb8c[0x112c - 0xb8c];
  nupad_s **pad; // 0x112c
  u8 pad1130[0x1310 - 0x1130];
  u32 runtime_flags; // 0x1310
  u8 pad1314[0x1327 - 0x1314];
  u8 attack_locator; // 0x1327
  u8 pad1328[0x1410 - 0x1328];
  u32 f1410;
  u8 pad1414[0x1534 - 0x1414];
  f32 f1534;
  u8 pad1538[0x15b0 - 0x1538];
  u16 w15b0;
};

struct FlagView;
struct Obj005dfb50;
struct AiAlertObj;
u32 Jump_CheckFlags(FlagView *o);
i32 CannotKill(Obj005dfb50 *obj);
void AiSetAlert(AiAlertObj *obj, nuvec_s *pos, int flag);
void HitRumble(GameObject_s *object);
void ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage,
               i32 flags, i32 a, i32 b);
i32 ObjOpponentStillThere(GameObject_s *object, GameObject_s *opponent,
                          f32 gap);
void NewRumble(nupad_s *pad, f32 strength, i32);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32);
void GameCam_HitJudder(void);
void ScoreMultiplier_IncrementMultiplier(GameObject_s *object, i32 amount,
                                         i32 max, f32 time);
void ScoreMultiplier_DrawGameMessage(GameObject_s *object, GameObject_s *other);
// GLOBAL: LEGOBATMAN 0x009604ac
extern i32 g_unk009604ac;
// GLOBAL: LEGOBATMAN 0x00ace0a0
extern i32 (*g_unk00ace0a0)(Unk63a750Obj *, Unk63a750Obj *);
// GLOBAL: LEGOBATMAN 0x00ace0a4
extern void (*g_unk00ace0a4)(Unk63a750Obj *, nuvec_s *);
// GLOBAL: LEGOBATMAN 0x00ace0a8
extern void (*g_unk00ace0a8)(Unk63a750Obj *, Unk63a750Obj *);
// GLOBAL: LEGOBATMAN 0x00ace0ac
extern i32 g_unk00ace0ac;
// GLOBAL: LEGOBATMAN 0x00ace0b0
extern i32 g_unk00ace0b0;
// GLOBAL: LEGOBATMAN 0x009364b8
extern u16 g_unk009364b8;
// GLOBAL: LEGOBATMAN 0x00ac7454
extern i32 g_unk00ac7454;
// GLOBAL: LEGOBATMAN 0x0096561c
extern i32 g_unk0096561c;
// GLOBAL: LEGOBATMAN 0x00965620
extern f32 g_unk00965620;
// GLOBAL: LEGOBATMAN 0x00ab3994
extern u8 *g_unk00ab3994;

// FUNCTION: LEGOBATMAN 0x0063a750
nuvec_s *FUN_0063a750(Unk63a750Obj *attacker, Unk63a750Obj *target, f32 unused,
                      f32 gap) {
  nuvec_s *hit_position = NULL;
  i32 hit_flag = 0;
  attacker->context_flags |= 0x40;
  if ((attacker->flags & 0x80) && g_unk009604ac != -1 &&
      attacker->context == g_unk009604ac &&
      attacker->model->anims[attacker->context_animation] != NULL) {
    attacker->attack_locator =
        attacker->model->anims[attacker->context_animation]->locator;
  }

  if (target != NULL) {
    if ((target->flags & 1) && (target->flags & 0x1000) && target->b257 == 0 &&
        !(attacker->max_y < target->min_y) &&
        !(attacker->min_y > target->max_y)) {
      if (g_unk00960480 != -1 && target->context == g_unk00960480) {
        NewBlockAction((Unk63a200Obj *)target);
        hit_position = &target->position;
        if (g_unk00ace0a8 != NULL) {
          g_unk00ace0a8(attacker, target);
        }
      } else if ((target->flags & 0x80) &&
                 ((g_unk009604ac != -1 && target->context == g_unk009604ac &&
                   !(attacker->def->flags4 & 0x40000000)) ||
                  (g_unk0096049c != -1 && target->context == g_unk0096049c &&
                   attacker->movement_state == 3))) {
      } else if (ObjOpponentStillThere((GameObject_s *)attacker,
                                       (GameObject_s *)target, gap)) {
        i32 damage = 1;
        if (g_unk00ace0a0 != NULL) {
          damage = g_unk00ace0a0(attacker, target);
        }
        if (damage != -1 && Cheats_CheckFlags(0x800) != 0) {
          damage *= 2;
        }
        if (target->player_index == -1 &&
            (attacker->def->data->flags13c & 0x800000)) {
          damage = -1;
        }
        if (attacker->w15b0 == g_unk009364b8) {
          damage = 2;
        }
        if (!(CInfo[target->context].flags & 0x80)) {
          if (!Jump_CheckFlags((FlagView *)target) &&
              !CannotKill((Obj005dfb50 *)target)) {
            if (attacker->def->data->sfx != 0xffff) {
              GameAudio_PlaySfxById((i16)attacker->def->data->sfx,
                                    &target->position, 0, 0);
              g_unk00ac7454 = 1;
            }
            ObjHitObj((GameObject_s *)attacker, (GameObject_s *)target, damage,
                      ObjHitObj_Flags((GameObject_s *)attacker) | 0x40, 0, 1);
          } else {
            HitRumble((GameObject_s *)attacker);
            HitRumble((GameObject_s *)target);
            if (!(CInfo[target->context].flags & 0x80000000)) {
              target->facing =
                  NuAtan2D(attacker->position.x - target->position.x,
                           attacker->position.z - target->position.z);
            }
          }
          hit_position = &target->position;
        }
        if (!(target->flags & 2)) {
          f32 impulse = target->def->data->movement_speed;
          if (attacker->scale > 1.0f) {
            impulse /= attacker->scale;
          }
          u16 angle = attacker->facing;
          if (attacker->context_flags & 0x80) {
            angle += 0x8000;
          }
          target->velocity_x += NuSinApprox(angle) * impulse;
          target->velocity_z += NuSinApprox(angle + 0x4000) * impulse;
        }
        if ((attacker->flags & 0x80) && target->player_index == -1 &&
            !(target->f1534 > 0.0f) && !(target->f1410 & 0x4000000) &&
            ((g_unk00ace0ac && (attacker->def->data->flags148 & 0x100000)) ||
             (g_unk00ace0b0 && (attacker->def->data->flags148 & 0x200000)))) {
          if (attacker->multiplier_count < 0xff) {
            attacker->multiplier_count++;
          }
          if (attacker->multiplier_count > 1 || attacker->pb88->locator > 1) {
            ScoreMultiplier_IncrementMultiplier((GameObject_s *)attacker, 1,
                                                g_unk0096561c, g_unk00965620);
          }
          hit_flag = 1;
          if (g_unk00ab3994 != NULL &&
              attacker->multiplier_count > *g_unk00ab3994) {
            *g_unk00ab3994 = attacker->multiplier_count;
          }
          ScoreMultiplier_DrawGameMessage((GameObject_s *)attacker,
                                          (GameObject_s *)target);
        }
      } else if (attacker->def->data->sfx != 0xffff) {
        GameAudio_PlaySfxById((i16)attacker->def->data->sfx,
                              &attacker->position, 0, 0);
      }
    }
  } else {
    Unk63a750Blowup *blowup = attacker->blowup;
    if (blowup != NULL && !(blowup->status & 1) && (blowup->status & 0x4000) &&
        (blowup->status & 0x800000) && !(attacker->max_y < blowup->min_y) &&
        !(attacker->min_y > blowup->max_y)) {
      AiSetAlert((AiAlertObj *)attacker, &attacker->position, 1);
      hit_position = &attacker->blowup->mid_position;
      if (GizmoBlowupBlowup((GIZMOBLOWUP_s *)attacker->blowup, 1, 1, 1, NULL,
                            1)) {
        NewBuzzFrames(*attacker->pad, 2, 0);
      }
      NewRumble(*attacker->pad, 0.25f, 0);
    }
  }

  if (attacker->movement_state == 1 && hit_flag == 0) {
    attacker->multiplier_count = 0;
  }
  if (hit_position != NULL) {
    attacker->runtime_flags |= 0x800;
    if (attacker->flags & 0x80) {
      GameCam_HitJudder();
    }
  } else {
    attacker->runtime_flags &= ~0x800;
  }
  if (g_unk00ace0a4 != NULL) {
    g_unk00ace0a4(attacker, hit_position);
  }
  return hit_position;
}

// FUNCTION: LEGOBATMAN 0x0063acd0
i32 FUN_0063acd0(Unk63acd0Obj *obj, i32 idx, Unk5e7600Ent *ents, i32 n,
                 i16 *out, i32 max) {
  if (idx != -1 && n > 0 && (ents[idx].mask & 0x10) &&
      obj->p50->flags[idx] != 0) {
    i32 *flags = obj->p50->flags;
    i32 j = (idx + 1) % n;
    for (i32 k = 0; k < n; k++) {
      if ((ents[j].mask & 0x10) && flags[j] != 0 && (obj->p54->p24->b14e & 1)) {
        *out = (i16)j;
        return 1;
      }
      j = (j + 1) % n;
    }
  }
  return CollectMatching(obj->p50, ents, n, 0x10, out, max);
}

extern i32 g_unk009605b0;
void FUN_005dd5a0(char *obj, f32 *vec, i32 a, f32 f, char *p0, char *p1, i32 b,
                  i32 c, i32 d);

// FUNCTION: LEGOBATMAN 0x0063ad70
void FUN_0063ad70(char *obj, char *target, i32 idx) {
  f32 local[3];
  f32 zero = 0.0f;
  i32 has = (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[idx] != 0;
  if (target) {
    if (*(f32 *)(obj + 0x1270) > zero) {
      i32 g = g_unk009605b0;
      if (g != -1) {
        *(f32 *)(obj + 0x1270) = zero;
        *(u8 *)(obj + 0x9db) = (u8)g;
        if (has) {
          *(i16 *)(obj + 0x9d0) = (i16)idx;
        }
      }
      *(i16 *)(obj + 0x5a) =
          (i16)NuAtan2D(*(f32 *)(target + 0x58) - *(f32 *)(obj + 0x5c),
                        *(f32 *)(target + 0x60) - *(f32 *)(obj + 0x64));
      FUN_005dd5a0(obj, local, 1, *(f32 *)(obj + 0x1dc) * 2.0f, obj + 0x178,
                   obj + 0x184, 0, 4, 0);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0063ae50
void Unk_0063ae50(void) {}
