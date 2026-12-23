// gameapi/unk_006320d0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/sfx_id.h"
#include "gameapi_types.h"

// FUNCTION: LEGOBATMAN 0x006320d0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x006320f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_006320d0(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  NuVec4Set(v, a, a, a, a);
}

struct ListEntry006326a0 {
  char pad0[0xa80];
  u32 bit0 : 1;
  u32 bit1 : 1;
  char pad1[0xa84 - 0xa84 + 0];
};

struct List006326a0 {
  char *entries;
  char pad0[2];
  i16 count;
};

struct nuhspecial_s;
i32 NuSpecialExistsFn(nuhspecial_s *special);

struct V3_00632630 {
  u32 x, y, z;
};

struct EntryPos00632630 {
  V3_00632630 cur;
  V3_00632630 prev;
  char pad[0xa84 - 0x18];
};

struct EntryList00632630 {
  EntryPos00632630 *entries;
  char pad0[2];
  i16 count;
};

void *GameBufferAlloc(void *buf, void *buf_end, i32 size);

struct FUN_00632110_sys {
  char *forces;
  short count;
  short pad6;
};

struct FUN_00632110_ctx {
  char pad0[0x104];
  char buf104[4];
  char buf108[4];
  char pad10c[0x20];
  char *info;
  char pad130[0x515c];
  FUN_00632110_sys *sys;
};

// FUNCTION: LEGOBATMAN 0x00632110
void FUN_00632110(FUN_00632110_ctx *w) {
  w->sys = 0;
  if ((u8)w->info[0x11b] > 0) {
    w->sys = (FUN_00632110_sys *)GameBufferAlloc(w->buf104, w->buf108, 8);
    w->sys->pad6 = 0;
    w->sys->count = (u8)w->info[0x11b];
    w->sys->forces =
        (char *)GameBufferAlloc(w->buf104, w->buf108, w->sys->count * 0xa84);
    for (i32 i = 0; i < w->sys->count; i++) {
      *(i32 *)(w->sys->forces + i * 0xa84 + 0xa64) = -1;
      *(i32 *)(w->sys->forces + i * 0xa84 + 0xa68) = -1;
      *(i32 *)(w->sys->forces + i * 0xa84 + 0xa6c) = -1;
      *(i32 *)(w->sys->forces + i * 0xa84 + 0xa64) = -1;
      *(i32 *)(w->sys->forces + i * 0xa84 + 0xa68) = -1;
      *(i32 *)(w->sys->forces + i * 0xa84 + 0xa6c) = -1;
    }
  }
}

struct Entry006323a0 {
  char pad0[0xa60];
  u32 a;
  u32 b;
  u32 c;
  u32 d;
  char pad70[0x10];
  u32 flag : 1;
};
struct List006323a0 {
  Entry006323a0 *entries;
  char pad4[2];
  i16 count;
};

struct RailSys00632230 {
  char *entries;
  u16 count;
  i16 used;
};
struct Rail00632230World;
struct Big006326e0;
extern Big006326e0 *g_unk00ab364c;
Rail00632230World *WorldInfo_CurrentlyActive(void);
void FUN_00427de0(char *obj, i32 a, i32 b, i32 c);
void *edSpline_SplineFind(Rail00632230World *owner, char *name);

// FUNCTION: LEGOBATMAN 0x00632230
i32 RailSys_CreateRailCreature(RailSys00632230 *sys, char *obj, i32 arg) {
  char name[32];
  Rail00632230World *world = WorldInfo_CurrentlyActive();
  if (sys != 0 && sys->count != 0 && obj != 0) {
    i32 i;
    char *e = 0;
    for (i = 0; i < (i16)sys->count; i++) {
      if (!(sys->entries[i * 0xa84 + 0xa80] & 1)) {
        e = sys->entries + i * 0xa84;
        if (i >= sys->used) {
          sys->used = (i16)(i + 1);
        }
        break;
      }
    }
    if (e == 0) {
      return -1;
    }
    memset(e, 0, 0xa84);
    *(u32 *)(e + 0xa80) |= 1;
    *(i32 *)(e + 0xa64) = -1;
    *(i32 *)(e + 0xa68) = -1;
    *(i32 *)(e + 0xa6c) = -1;
    *(i32 *)(e + 0xa64) = (obj - (char *)g_unk00ab364c) / 0x1648;
    *(i32 *)(e + 0xa68) = *(i16 *)(obj + 0x15b0);
    if (arg != -1) {
      *(i32 *)(e + 0xa6c) = arg;
    }
    FUN_00427de0(obj, -1, *(i16 *)(obj + 0x15b0), 1);
    NuSPrintf(name, "rail_%d", i + 1);
    *(void **)(e + 0xa60) = edSpline_SplineFind(world, name);
    return i;
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x006323a0
void Rail_Reset(List006323a0 *list) {
  i32 i;
  if (list == 0) {
    return;
  }
  for (i = 0; i < list->count; i++) {
    u32 cd[2];
    u32 a, b;
    u8 flag;
    cd[0] = list->entries[i].c;
    cd[1] = list->entries[i].d;
    b = list->entries[i].b;
    a = list->entries[i].a;
    flag = (u8)list->entries[i].flag;
    memset(&list->entries[i], 0, sizeof(Entry006323a0));
    list->entries[i].c = cd[0];
    list->entries[i].d = cd[1];
    list->entries[i].b = b;
    list->entries[i].a = a;
    list->entries[i].flag = flag;
  }
}

struct CHARACTERMODEL_s;
struct MINIANIMPACKET_s;
void UpdateMiniAnimPacket(CHARACTERMODEL_s *model,
                          MINIANIMPACKET_s *mini_packet, f32 frame_step,
                          f32 movement_speed, f32 blend_step);
struct Obj00632480 {
  char pad0[0x1fc];
  u32 flags;
  char pad200[0x257 - 0x200];
  u8 b257;
  char pad258[0x1648 - 0x258];
};
struct Entry00632480 {
  char pad0[0x18];
  char pk1[0x24];
  char pk2[0xa64 - 0x3c];
  i32 obj;
  i32 chr;
  char pad[0xa80 - 0xa6c];
  u32 flags;
};
struct CharSys00632480 {
  char pad0[0x18];
  char *models;
  u16 *map;
};
struct List00632480 {
  char *entries;
  char pad4[2];
  i16 count;
};
extern CharSys00632480 *apicharsys;
extern f32 FRAMETIME;
extern const f64 g_unk008522b0;
extern i32 HIGHGAMEOBJECT;
extern Obj00632480 *g_objs00632480;

// FUNCTION: LEGOBATMAN 0x00632480
void RailSys_Update(List00632480 *list, f32 blend) {
  i32 i;
  if (list == 0) {
    return;
  }
  Entry00632480 *e = (Entry00632480 *)list->entries;
  for (i = 0; i < list->count; i++, e++) {
    if (e->flags & 1) {
      u32 flags = e->flags;
      Obj00632480 *o;
      i32 oi = e->obj;
      if (oi != -1 && oi < HIGHGAMEOBJECT) {
        o = &g_objs00632480[oi];
      } else {
        o = 0;
      }
      if (g_unk00a96060 > 0.0f) {
        if (o && (o->flags & 0x1000)) {
          if ((flags & 4) && o->b257) {
            e->flags = flags & ~4;
          } else {
            i32 c = e->chr;
            u16 m = apicharsys->map[c];
            if (m != 0xffff) {
              UpdateMiniAnimPacket(
                  (CHARACTERMODEL_s *)(apicharsys->models + (i16)m * 0x6c),
                  (MINIANIMPACKET_s *)e->pk1, FRAMETIME * g_unk008522b0, 1.0f,
                  blend);
              UpdateMiniAnimPacket(
                  (CHARACTERMODEL_s *)(apicharsys->models +
                                       (i16)apicharsys->map[c] * 0x6c),
                  (MINIANIMPACKET_s *)e->pk2, FRAMETIME * g_unk008522b0, 1.0f,
                  blend);
            }
          }
        } else {
          e->flags = flags & ~1;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006325e0
void Rail_ClearRailSpecials(EntryList00632630 *list, i32 index) {
  if (list && index > 0 && index < list->count) {
    memset(&list->entries[index].prev, 0, sizeof(V3_00632630));
    memset(&list->entries[index].cur, 0, sizeof(V3_00632630));
  }
}

// FUNCTION: LEGOBATMAN 0x00632630
void Rail_SetRailSpecial(EntryList00632630 *list, i32 index, u32 *pos) {
  if (list && index >= 0 && index <= list->count) {
    if (NuSpecialExistsFn((nuhspecial_s *)pos)) {
      list->entries[index].prev = list->entries[index].cur;
      list->entries[index].cur = *(V3_00632630 *)pos;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006326a0
void Rail_SetJump(List006326a0 *list, i32 index, i32 on) {
  if (list && index >= 0 && index <= list->count) {
    ((ListEntry006326a0 *)(list->entries + index * 0xa84))->bit1 = (on != 0);
  }
}

struct Entry006326e0 {
  char pad0[0xa64];
  i32 key;
  char pad1[0xa84 - 0xa68];
};
struct Big006326e0 {
  char pad0[0x1648];
};
extern Big006326e0 *g_unk00ab364c;

// FUNCTION: LEGOBATMAN 0x006326e0
i32 Rail_GetRailId(List006326a0 *list, Big006326e0 *e) {
  if (list != 0 && e != 0) {
    i32 key = e - g_unk00ab364c;
    i32 i = 0;
    i32 count = list->count;
    if (count > 0) {
      Entry006326e0 *p = (Entry006326e0 *)list->entries;
      do {
        if (p->key == key)
          return i;
        i++;
        p++;
      } while (i < count);
    }
  }
  return -1;
}

struct Entry00632740 {
  char pad0[0x18];
  char anim[2][0x24];
  char poi[2][0x500];
  char padA60[0xa68 - 0xa60];
  i32 object[2];
  char padA70[0xa84 - 0xa70];
};
struct List00632740 {
  Entry00632740 *entries;
  char pad4[2];
  i16 count;
};

// FUNCTION: LEGOBATMAN 0x00632740
i32 Rail_GetObjectId(List00632740 *list, i32 index, i32 side) {
  if (list && index >= 0 && index < list->count) {
    return list->entries[index].object[side != 0];
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00632780
char *Rail_GetMiniAnim(List00632740 *list, i32 index, i32 side) {
  if (list && index >= 0 && index < list->count) {
    return list->entries[index].anim[side != 0];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006327c0
char *Rail_GetPoiMtx(List00632740 *list, i32 index, i32 side) {
  if (list && index >= 0 && index < list->count) {
    return list->entries[index].poi[side != 0];
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00966644
extern i32 g_unk00966644;
struct Rail00632800Ent {
  char pad[0xa7c];
  f32 f7c;
};
struct DrawRailSparksWorld {
  char pad0[0x138];
  char *p138;
};
extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, f32 *pos,
                                                  i32 count, f32 time, i32 a,
                                                  i32 b, i32 c);
void ConstantRumble(void *obj, f32 a, f32 b);
void PlaySfxById(i32 sfx_id, nuvec_s *position);

// FUNCTION: LEGOBATMAN 0x00632800
void DrawRailSparks(List006326a0 *list, i32 index, char *obj) {
  u32 mask = 0;
  DrawRailSparksWorld *world =
      (DrawRailSparksWorld *)WorldInfo_CurrentlyActive();
  if (!(list != 0 && index >= 0 && index <= list->count && obj != 0))
    return;
  char *e;
  if (*(f32 *)(list->entries + index * 0xa84 + 0xa70) > 0.4000000059604645) {
    mask = 0xc;
  } else {
    e = list->entries + index * 0xa84;
    if (*(f32 *)(e + 0xa70) < (-0.4000000059604645)) {
      mask = 3;
    }
  }
  e = list->entries + index * 0xa84;
  if (((Rail00632800Ent *)e)->f7c > 4.0f) {
    mask |= 6;
  }
  if ((mask & 1) && *(i32 *)(*(char **)(obj + 0x50) + 0x1c) != 0) {
    AddVariableShotDebrisEffectTimed1(
        *(i32 *)(*(char **)(world->p138 + 8) + g_unk00966644 * 0x14),
        (f32 *)(obj + 0xc48), 0x28, FRAMETIME, 0, 0, 0);
  }
  if ((mask & 2) && *(i32 *)(*(char **)(obj + 0x50) + 0x20) != 0) {
    AddVariableShotDebrisEffectTimed1(
        *(i32 *)(*(char **)(world->p138 + 8) + g_unk00966644 * 0x14),
        (f32 *)(obj + 0xc88), 0x28, FRAMETIME, 0, 0, 0);
  }
  if ((mask & 4) && *(i32 *)(*(char **)(obj + 0x50) + 0x24) != 0) {
    AddVariableShotDebrisEffectTimed1(
        *(i32 *)(*(char **)(world->p138 + 8) + g_unk00966644 * 0x14),
        (f32 *)(obj + 0xcc8), 0x28, FRAMETIME, 0, 0, 0);
  }
  if ((mask & 8) && *(i32 *)(*(char **)(obj + 0x50) + 0x28) != 0) {
    AddVariableShotDebrisEffectTimed1(
        *(i32 *)(*(char **)(world->p138 + 8) + g_unk00966644 * 0x14),
        (f32 *)(obj + 0xd08), 0x28, FRAMETIME, 0, 0, 0);
  }
  if (mask != 0) {
    ConstantRumble(obj, 0.25f, 0.0f);
    PlaySfxById(GetSfxId("sparks"), (nuvec_s *)(obj + 0x5c));
    PlaySfxById(GetSfxId("minecart_wheels_squeal"), (nuvec_s *)(obj + 0x5c));
  }
}

// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s g_unk0095fd2c;
// GLOBAL: LEGOBATMAN 0x009651e4
extern f32 g_unk009651e4;
// GLOBAL: LEGOBATMAN 0x009651e8
extern f32 g_unk009651e8;
// GLOBAL: LEGOBATMAN 0x009651ec
extern f32 g_unk009651ec;
// GLOBAL: LEGOBATMAN 0x009651f0
extern f32 g_unk009651f0;
// GLOBAL: LEGOBATMAN 0x009652b0
extern f32 g_unk009652b0;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern char *g_unk00ab3960;
// GLOBAL: LEGOBATMAN 0x00960894
extern char *g_unk00960894;
struct GameObject_s;
struct nuinstanim_s;
struct Unk632a00Ent {
  char pad[0xa70];
  f32 f;
  f32 g;
  f32 h;
  f32 i;
  u32 flags;
};
struct Unk632a00List {
  Unk632a00Ent *entries;
  char pad4[2];
  i16 count;
};
struct Unk632a00Rd {
  char pad[0x2c];
  f32 fa;
  f32 fb;
};
f32 SeekLinearF(f32 current, f32 target, f32 step);
f32 SeekValF(f32 current, f32 target, f32 rate);
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecNeg(nuvec_s *out, nuvec_s *v);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
void NuMtxPreTranslate(numtx_s *m, nuvec_s *t);
void NuMtxPreRotateY(numtx_s *m, i32 a);
int NuSpecialExistsFn(nuhspecial_s *sp);
i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);
f32 NuSpecialGetAnimEndFrame(void *special);
void EvalAnim(nuhspecial_s *special, f32 frame, numtx_s *matrix, i32 flag);
void FUN_005de070(char *a, char *b);

// STUB: LEGOBATMAN 0x00632a00
i32 MovePlayer_Rails(GameObject_s *object) {
  char *world = (char *)WorldInfo_CurrentlyActive();
  Unk632a00List *sys = *(Unk632a00List **)(world + 0x528c);
  i32 idx;
  nuvec_s v2;
  nuvec_s d;
  nuvec_s v1;
  nuhspecial_s *sp;
  f32 fb;
  f32 fa;
  f32 step;
  Unk632a00Rd *rd;
  v1 = g_unk0095fd2c;
  rd = *(Unk632a00Rd **)((char *)object + 0x112c);
  if (sys != 0) {
    fa = rd->fa;
    fb = rd->fb;
    if (*(u32 *)(*(char **)(*(char **)((char *)object + 0x54) + 0x24) + 0x148) &
        0x20000000) {
      idx = Rail_GetRailId((List006326a0 *)sys, (Big006326e0 *)object);
      if (idx != -1) {
        v2 = g_unk0095fd2c;
        sp = (nuhspecial_s *)&sys->entries[idx];
        if (*(u8 *)((char *)object + 0x1fc) & 0x80) {
          f32 f_old = ((Unk632a00Ent *)sp)->f;
          sys->entries[idx].g = SeekLinearF(
              sys->entries[idx].g, fa, g_unk009651e4 * FRAMETIME * NuFabs(fa));
          sys->entries[idx].g =
              SeekLinearF(sys->entries[idx].g, 0.0f, g_unk009651e8 * FRAMETIME);
          sys->entries[idx].f =
              SeekValF(sys->entries[idx].f, sys->entries[idx].g, 8.0f);
          if (f_old != 0.0f && sys->entries[idx].f < 0.0005f &&
              sys->entries[idx].f > (-0.0005f)) {
            PlaySfxById(GetSfxId("minecart_rail_clunk"),
                        (nuvec_s *)((char *)object + 0x5c));
            sys->entries[idx].f = 0.0f;
          }
          if (!(sys->entries[idx].flags & 2)) {
            step = NuFabs(fb) * g_unk009651ec;
            sys->entries[idx].i = fb * -g_unk009652b0;
            sys->entries[idx].i = SeekLinearF(sys->entries[idx].i, 0.0f,
                                              g_unk009651f0 * FRAMETIME);
            sys->entries[idx].h =
                SeekValF(sys->entries[idx].h, sys->entries[idx].i, step);
            sys->entries[idx].h =
                SeekValF(sys->entries[idx].h, 4.0f, g_unk009651f0);
            if (sys->entries[idx].h < 0.0f) {
              sys->entries[idx].h = 0.0f;
            }
          }
        } else if (*(u8 *)((char *)object + 0x24c) != 0xff) {
          NuVecDist((nuvec_s *)((char *)object + 0x80),
                    (nuvec_s *)(g_unk00ab3960 + 0x80), &d);
          NuVecRotateY(&d, &d, *(u16 *)((char *)object + 0x246));
          step = g_unk009651e4 * FRAMETIME;
          sys->entries[idx].g = SeekLinearF(sys->entries[idx].g, 0.0f, step);
          sys->entries[idx].f =
              SeekValF(sys->entries[idx].f, sys->entries[idx].g, 8.0f);
          sys->entries[idx].i = 6.0f;
          sys->entries[idx].i =
              SeekLinearF(sys->entries[idx].i, 0.0f, g_unk009651f0 * FRAMETIME);
          sys->entries[idx].h =
              SeekValF(sys->entries[idx].h, sys->entries[idx].i, step);
          if (sys->entries[idx].h < 0.0f) {
            sys->entries[idx].h = 0.0f;
          }
        } else {
          NuVecDist((nuvec_s *)((char *)object + 0x80),
                    (nuvec_s *)(g_unk00ab3960 + 0x80), &d);
          NuVecRotateY(&d, &d, *(u16 *)((char *)object + 0x246));
          if (d.z < 0.0f) {
            step = g_unk009651e4 * FRAMETIME;
            sys->entries[idx].g = SeekLinearF(sys->entries[idx].g, 1.0f, step);
          } else {
            step = g_unk009651e4 * FRAMETIME;
            sys->entries[idx].g =
                SeekLinearF(sys->entries[idx].g, (-1.0f), step);
          }
          sys->entries[idx].f =
              SeekValF(sys->entries[idx].f, sys->entries[idx].g, 8.0f);
          if (d.x < 0.0f) {
            sys->entries[idx].i = g_unk009652b0;
            sys->entries[idx].i = SeekLinearF(sys->entries[idx].i, 0.0f,
                                              g_unk009651f0 * FRAMETIME);
            sys->entries[idx].h =
                SeekValF(sys->entries[idx].h, sys->entries[idx].i, step);
            sys->entries[idx].h =
                SeekValF(sys->entries[idx].h, 12.0f, g_unk009651f0);
            if (sys->entries[idx].h < 0.0f) {
              sys->entries[idx].h = 0.0f;
            }
          } else {
            sys->entries[idx].i = -g_unk009652b0;
            sys->entries[idx].i = SeekLinearF(sys->entries[idx].i, 0.0f,
                                              g_unk009651f0 * FRAMETIME);
            sys->entries[idx].h =
                SeekValF(sys->entries[idx].h, sys->entries[idx].i, step);
            sys->entries[idx].h =
                SeekValF(sys->entries[idx].h, 9.0f, g_unk009651f0);
            if (sys->entries[idx].h < 0.0f) {
              sys->entries[idx].h = 0.0f;
            }
          }
        }
        if (!(sys->entries[idx].flags & 4) && (sys->entries[idx].flags & 2) &&
            sys->entries[idx].h > 10.0f) {
          sys->entries[idx].flags |= 4;
        }
        *(u32 *)((char *)object + 0x1fc) |= 0x20;
        *(u8 *)((char *)object + 0x15c2) = 5;
        if (NuSpecialExistsFn(sp)) {
          f32 x;
          nuinstanim_s *ia =
              NuSpecialGetInstAnim((nuhspecial_s *)&sys->entries[idx]);
          if (ia != 0) {
            x = *(f32 *)((char *)ia + 0x4c) - sys->entries[idx].h;
            if (x < 1.0f) {
              if (NuSpecialExistsFn(
                      (nuhspecial_s *)((char *)&sys->entries[idx] + 0xc))) {
                sp = (nuhspecial_s *)((char *)&sys->entries[idx] + 0xc);
                x = (f32)(NuSpecialGetAnimEndFrame(sp) + (x - 2.0));
              } else {
                x = 1.0f;
              }
            }
          } else {
            x = 1.0f;
          }
          if (NuSpecialGetVisibilityFn(sp)) {
            f32 y0 = *(f32 *)((char *)object + 0x10cc);
            EvalAnim(sp, x, (numtx_s *)((char *)object + 0x1098), 1);
            NuMtxPreRotateY((numtx_s *)((char *)object + 0x1098), 0x8000);
            *(nuvec_s *)((char *)object + 0x1c0) =
                *(nuvec_s *)((char *)object + 0x10c8);
            if (sys->entries[idx].flags & 4) {
              *(f32 *)((char *)object + 0x10cc) =
                  *(f32 *)((char *)object + 0x6c) * FRAMETIME + y0;
            }
          } else {
            EvalAnim(sp, x, (numtx_s *)((char *)object + 0x1098), 1);
            NuMtxPreRotateY((numtx_s *)((char *)object + 0x1098), 0x8000);
          }
          nuvec_s *position = (nuvec_s *)((char *)object + 0x10c8);
          numtx_s mtx = *(numtx_s *)((char *)object + 0x1098);
          nuvec_s neg;
          NuVecDist(position, (nuvec_s *)((char *)object + 0x5c),
                    (nuvec_s *)((char *)object + 0x1440));
          NuVecScale((nuvec_s *)((char *)object + 0x1440),
                     (nuvec_s *)((char *)object + 0x1440), 1.0f / FRAMETIME);
          *(nuvec_s *)((char *)object + 0x8c) = *position;
          *(nuvec_s *)((char *)object + 0x5c) = *position;
          *(nuvec_s *)((char *)object + 0x1b4) = *position;
          NuVecRotateY(&v1, &v1, *(u16 *)((char *)object + 0x246) + 0x4000);
          NuVecScale(&v1, &v1, (f32)(sys->entries[idx].f * 0.3330000042915344));
          NuVecAdd((nuvec_s *)((char *)object + 0x5c),
                   (nuvec_s *)((char *)object + 0x5c), &v1);
          NuVecNeg(&neg, position);
          NuMtxPreTranslate(&mtx, &neg);
          NuVecMtxRotate(&v2, &v2, &mtx);
          {
            i32 ang = NuAtan2D(v2.x, v2.z);
            *(u16 *)((char *)object + 0x246) = (u16)ang;
            *(u16 *)((char *)object + 0x5a) = (u16)ang;
            *(u16 *)((char *)object + 0x58) = (u16)ang;
          }
          DrawRailSparks((List006326a0 *)sys, idx, (char *)object);
        } else if (NuSpecialExistsFn((nuhspecial_s *)&sys->entries[idx])) {
          NuSpecialGetVisibilityFn((nuhspecial_s *)&sys->entries[idx]);
        }
      }
      FUN_005de070(g_unk00960894, (char *)object);
      return 1;
    }
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x009651f8
extern i32 g_unk009651f8;
// GLOBAL: LEGOBATMAN 0x009651fc
extern f32 g_unk009651fc;
// GLOBAL: LEGOBATMAN 0x00965200
extern f32 g_unk00965200;
// GLOBAL: LEGOBATMAN 0x009ca98c
extern f32 g_unk009ca98c;
// GLOBAL: LEGOBATMAN 0x00acd99c
extern f32 g_unk00acd99c;
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);

// FUNCTION: LEGOBATMAN 0x00633360
void FUN_00633360(List006326a0 *list, nuvec_s *a, nuvec_s *pos, char **objs,
                  i32 count) {
  WorldInfo_CurrentlyActive();
  if (g_unk009651f8 != 0 && objs != 0) {
    nuvec_s d;
    f32 sum = 0.0f;
    i32 i;
    i32 n = 0;
    NuVecDist(pos, a, &d);
    for (i = 0; i < count; i++) {
      char *o = objs[i];
      if (o != 0 && (*(u8 *)(o + 0x1fc) & 0x80)) {
        i32 idx = Rail_GetRailId(list, (Big006326e0 *)o);
        if (idx != -1) {
          sum += *(f32 *)(list->entries + idx * 0xa84 + 0xa78);
          n++;
        }
      }
    }
    if (n != 0) {
      sum = sum / n;
      if (sum >= 15.0) {
        sum = g_unk009651fc;
      } else if (sum < 7.0) {
        sum = g_unk00965200;
      } else {
        sum = 1.0f;
      }
      g_unk00acd99c = SeekLinearF(g_unk00acd99c, sum, FRAMETIME);
      NuVecScale(&d, &d, g_unk00acd99c);
      NuVecAdd(&d, &d, a);
      f32 y = pos->y;
      *pos = d;
      pos->y = y;
      GameShadow(0, pos, g_unk009ca98c, -1);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006334e0
void Unk_006334e0(void) {}
