// gameapi/unk_0065c4a0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "anim_unk.h"
#include "gameapi_types.h"

// FUNCTION: LEGOBATMAN 0x0065c4a0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0065c4a0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

extern i32 g_unk00960574;

// FUNCTION: LEGOBATMAN 0x0065c4c0
i32 Unk_0065c4c0(char *obj) {
  char *p = *(char **)(obj + 0x1144);
  if (p != 0 && (*(u8 *)(p + 0x14) & 0x10) != 0) {
    return 1;
  }
  char *a = *(char **)(*(char **)(obj + 0x54) + 0x24);
  if ((*(u32 *)(a + 0x148) & 0x40000000) != 0) {
    return 1;
  }
  return (*(u8 *)(a + 0x144) >> 4) & 1;
}

// FUNCTION: LEGOBATMAN 0x0065c500
i32 Unk_0065c500(char *obj) {
  if (g_unk00960574 != -1 && *(signed char *)(obj + 0x9db) == g_unk00960574 &&
      *(char *)(obj + 0x9d9) == 0) {
    return 1;
  }
  return 0;
}

extern f32 g_unk009677fc;
extern f32 g_unk00967800;

struct nuvec_s;
struct GameObject_s;
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void HitRumble(GameObject_s *object);
struct Obj0065c530 {
  char pad0[0x80];
  char pos[0x908];
  f32 f988;
  char pad98c[0x4d];
  char b9d9;
};

// FUNCTION: LEGOBATMAN 0x0065c530
void FUN_0065c530(Obj0065c530 *obj) {
  obj->f988 = 1.0f;
  obj->b9d9 = 2;
  GameAudio_PlaySfx(0xbb, (nuvec_s *)obj->pos, 0, 0);
  HitRumble((GameObject_s *)obj);
}

extern f32 FRAMETIME;
struct Obj631c70;
void FUN_00631c70(Obj631c70 *obj);
struct Obj0065c570 {
  char pad0[0x988];
  f32 f988;
  char pad98c[0x4d];
  char b9d9;
  void Tick();
};

// FUNCTION: LEGOBATMAN 0x0065c570
void Obj0065c570::Tick() {
  f32 t = f988 - FRAMETIME;
  f988 = t;
  if (t <= 0.0f) {
    b9d9 = 0;
    FUN_00631c70((Obj631c70 *)this);
  }
}

// FUNCTION: LEGOBATMAN 0x0065c5b0
f32 Unk_0065c5b0(char *obj) {
  char *a = *(char **)(obj + 0x54);
  if ((*(u32 *)(a + 4) & 0x2000) == 0 &&
      (*(u32 *)(*(char **)(a + 0x24) + 0x148) & 0x10000000) == 0)
    return g_unk009677fc;
  return g_unk00967800;
}

// GLOBAL: LEGOBATMAN 0x00869f28
extern const f64 g_unk00869f28;

struct Obj0065c5e0 {
  u8 pad0[0x60];
  f32 f60;
  u8 pad64[0xa8 - 0x64];
  f32 fa8;
  u8 padac[0x220 - 0xac];
  f32 f220;
  u8 pad224[0x1524 - 0x224];
  f32 f1524;
  f32 f1528;
  i32 Check();
};

// FUNCTION: LEGOBATMAN 0x0065c5e0
i32 Obj0065c5e0::Check() {
  f32 x = f1524 * fa8 + f60;
  f32 y = f1528 * fa8 + f60;
  f32 d = f220 - x;
  if (d > 0.0f) {
    f32 s = Unk_0065c5b0((char *)this);
    y = (y - x) * s;
    y = y + g_unk00869f28;
    return y < d;
  }
  return 0;
}

extern f32 FRAMETIME;
extern i16 ClimbDefault;
extern i16 g_unk00961a94;
extern i16 g_unk00961a98;
extern i16 g_unk00961aa0;
extern i16 (*g_unk00ad1dc4)(void *);
struct Obj65c720Tab {
  char pad0[0xc];
  i32 *tbl;
};
struct Obj65c720Aux {
  char pad0[0x28];
  f32 f28;
};
struct Obj65c720 {
  char pad0[8];
  char pkt[0x48];
  Obj65c720Tab *p50;
  char pad54[0x964 - 0x54];
  f32 f964;
  char pad968[0x998 - 0x968];
  f32 f998;
  char pad99c[0x9d0 - 0x99c];
  i16 f9d0;
  char pad9d2[0x112c - 0x9d2];
  Obj65c720Aux *p112c;
};

// GLOBAL: LEGOBATMAN 0x00851038
extern const f64 g_unk00851038;

// FUNCTION: LEGOBATMAN 0x0065c6a0
static f32 Unk_0065c6a0(char *obj) {
  f32 s;
  f32 t;
  char *a = *(char **)(obj + 0x54);
  if ((*(u32 *)(a + 4) & 0x2000) == 0 &&
      (*(u32 *)(*(char **)(a + 0x24) + 0x148) & 0x10000000) == 0)
    s = g_unk009677fc;
  else
    s = g_unk00967800;
  t = *(f32 *)(obj + 0x220) -
      (*(f32 *)(obj + 0x188) - *(f32 *)(obj + 0x17c)) * s;
  t = t - (*(f32 *)(obj + 0x21c) + g_unk00851038);
  if (t > 1.0f)
    t = 1.0f;
  return t;
}

// FUNCTION: LEGOBATMAN 0x0065c720
void FUN_0065c720(Obj65c720 *p) {
  if (p->f964 > 0.0f) {
    p->f998 = 0.0f;
    if (g_unk00961aa0 != -1 && p->p50->tbl[g_unk00961aa0] != 0)
      p->f9d0 = g_unk00961aa0;
    else if (g_unk00961a98 != -1 && p->p50->tbl[g_unk00961a98] != 0)
      p->f9d0 = g_unk00961a98;
    else
      p->f9d0 = g_unk00961a94;
  } else {
    if (p->f998 > 0.0f) {
      if (AnimPlaying((ANIMPACKET_s *)p->pkt, p->f9d0, 0, 0))
        p->f998 = p->f998 - FRAMETIME;
    } else {
      if (p->p112c->f28 > 0.0f && g_unk00961a98 != -1 &&
          p->p50->tbl[g_unk00961a98] != 0) {
        p->f9d0 = g_unk00961a98;
        p->f998 = 0.3f;
      } else {
        p->f9d0 = g_unk00961a94;
        p->f998 = 0.2f;
      }
    }
    if (p->p50->tbl[p->f9d0] == 0) {
      if (g_unk00ad1dc4)
        p->f9d0 = g_unk00ad1dc4(p);
      if ((u16)p->f9d0 == 0xffff || p->p50->tbl[p->f9d0] == 0) {
        p->f9d0 = g_unk009618d0;
        if (p->f9d0 == -1 || p->p50->tbl[p->f9d0] == 0)
          p->f9d0 = ClimbDefault;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0065c880
i32 FUN_0065c880(char *obj) {
  if ((*(u32 *)(*(char **)(obj + 0x54) + 4) & 0x2000) == 0 &&
      *(u8 *)(obj + 0x24d) != 0 && *(u8 *)(obj + 0x9db) == 0xff &&
      (*(u8 *)(obj + 0x253) != 0 ||
       (*(u8 *)(obj + 0x24f) == 4 &&
        *(f32 *)(obj + 0x17c) < *(f32 *)(obj + 0x220)))) {
    if (*(f32 *)(obj + 0x220) - (*(f32 *)(obj + 0x1524) * *(f32 *)(obj + 0xa8) +
                                 *(f32 *)(obj + 0x60)) >
        *(f32 *)(obj + 0x1e0) * 0.5) {
      return 1;
    }
  }
  return 0;
}

struct Pad0065c900 {
  int x;
};
struct Stats0065c900 {
  char pad0[0xb0];
  f32 fb0;
};
struct Info0065c900 {
  char pad0[0x24];
  Stats0065c900 *p24;
};
struct Obj0065c900 {
  char pad0[0x54];
  Info0065c900 *p54;
  char pad1[0x6c - 0x58];
  f32 f6c;
  char pad2[0x1fc - 0x70];
  u32 flags;
  char pad3[0x112c - 0x200];
  Pad0065c900 **pads;
};
void NewRumble(Pad0065c900 *pad, f32 strength, i32 b);
void NewBuzzFrames(Pad0065c900 *pad, i32 frames, i32 b);

// FUNCTION: LEGOBATMAN 0x0065c900
void FUN_0065c900(Obj0065c900 *o) {
  if (o != 0 && (o->flags & 0x80) != 0) {
    f32 t = o->f6c;
    f32 a;
    *(u32 *)&a = *(u32 *)&t & 0x7fffffff;
    f32 v = (f32)(a / o->p54->p24->fb0 * 0.15f + 0.25);
    if (v > 1.0f) {
      v = 1.0f;
    }
    NewRumble(*o->pads, v, 0);
    NewBuzzFrames(*o->pads, 1, 0);
  }
}

struct Model0065c990 {
  char pad0[0xc];
  void **anims; // 0x0c
};
struct Obj0065c990 {
  char pad0[8];
  char packet[0x50 - 8];    // 0x08
  CHARACTERMODEL_s *model;  // 0x50
  char pad54[0x9d0 - 0x54]; //
  i16 anim;                 // 0x9d0
};

// GLOBAL: LEGOBATMAN 0x00961ac4
extern i16 g_unk00961ac4;

// FUNCTION: LEGOBATMAN 0x0065c990
i32 Unk_0065c990(Obj0065c990 *o) {
  if (g_unk00961ac4 != -1 &&
      ((Model0065c990 *)o->model)->anims[g_unk00961ac4] != 0) {
    f32 *time = AnimPlaying((ANIMPACKET_s *)o->packet, g_unk00961ac4, 1, 1);
    if (time != 0) {
      f32 start = AnimListFrame(o->model, o->anim, 0);
      f32 end = AnimListFrame(o->model, o->anim, 1);
      if (!(start >= 1.0f && end >= 1.0f && start < end))
        return 1;
      if (*time >= start && *time <= end)
        return 1;
    }
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0065ca80
i32 Unk0065ca80(char *obj, f32 *out) {
  f32 z;
  out[0] = *(f32 *)(obj + 0x1458);
  z = *(f32 *)(obj + 0x1460);
  out[2] = z;
  if (out[0] == 0.0f && z == 0.0f) {
    return 0;
  }
  return 1;
}

struct AnimInfo0065cc10 {
  char pad0[0xb0];
  f32 speed;
};

struct AnimSet0065cc10 {
  char pad0[0x24];
  AnimInfo0065cc10 *info;
};

struct Obj0065cc10 {
  char pad0[0x50];
  void *model;
  AnimSet0065cc10 *anims;
};

extern i16 g_anim0065cc10;
f32 AnimSpeedZ(void *model, i32 animation);

extern u8 g_unk0096274c[];
struct Vec0065cad0 {
  f32 x, y, z;
};
extern Vec0065cad0 v000;
extern i32 (*g_unk00967808)(char *obj, Vec0065cad0 *v);

// FUNCTION: LEGOBATMAN 0x0065cad0
i32 FUN_0065cad0(char *obj) {
  Vec0065cad0 v;
  if ((*(u8 *)(obj + 0x1fc) & 0x80) != 0 && g_unk00960574 != -1 &&
      *(signed char *)(obj + 0x9db) == g_unk00960574) {
    if (*(signed char *)(obj + 0x24f) >= 0) {
      if (*(signed char *)(obj + 0x24f) < 0x11 &&
          (g_unk0096274c[*(signed char *)(obj + 0x24f) * 28] & 8) != 0) {
        v = v000;
        if (g_unk00967808 != 0 && g_unk00967808(obj, &v) != 0) {
          u16 a = (u16)NuAtan2D(v.x, v.z);
          f32 d = NuFsqrt(v.x * v.x + v.z * v.z);
          *(f32 *)(obj + 0x1440) +=
              NuSinApprox(a) * d *
              *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xb0);
          *(f32 *)(obj + 0x1448) +=
              NuSinApprox(a + 0x4000) * d *
              *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xb0);
          return 1;
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0065cc10
f32 Obj_GetAnimSpeed(Obj0065cc10 *obj) {
  f32 speed = AnimSpeedZ(obj->model, g_anim0065cc10);
  if (!(speed <= 0.0f)) {
    return speed;
  }
  return (f32)(obj->anims->info->speed * 0.6666666865348816);
}

// GLOBAL: LEGOBATMAN 0x00ad1db4
extern i32 g_unk00ad1db4;
// GLOBAL: LEGOBATMAN 0x00ad1db8
extern i32 g_unk00ad1db8;
// GLOBAL: LEGOBATMAN 0x00ad1dbc
extern f32 g_unk00ad1dbc;
// GLOBAL: LEGOBATMAN 0x00ad1dc0
extern i32 (*g_unk00ad1dc0)(char *obj);
// GLOBAL: LEGOBATMAN 0x00a96020
extern f32 g_unk00a96020;
// GLOBAL: LEGOBATMAN 0x00aca588
extern i32 g_unk00aca588;
// GLOBAL: LEGOBATMAN 0x00960488
extern i32 g_unk00960488;
// GLOBAL: LEGOBATMAN 0x0096048c
extern i32 g_unk0096048c;
// GLOBAL: LEGOBATMAN 0x00960494
extern i32 g_unk00960494;
// GLOBAL: LEGOBATMAN 0x0096049c
extern i32 g_unk0096049c;
// GLOBAL: LEGOBATMAN 0x009604a0
extern i32 g_unk009604a0;
// GLOBAL: LEGOBATMAN 0x009604c4
extern i32 g_unk009604c4;
// GLOBAL: LEGOBATMAN 0x00960578
extern i32 g_unk00960578;
// GLOBAL: LEGOBATMAN 0x0095f728
extern u32 g_unk0095f728;
// GLOBAL: LEGOBATMAN 0x0095f72c
extern u32 g_unk0095f72c;
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;
// GLOBAL: LEGOBATMAN 0x009665f0
extern i32 g_unk009665f0;
// GLOBAL: LEGOBATMAN 0x009665f4
extern i32 g_unk009665f4;
// GLOBAL: LEGOBATMAN 0x009665f8
extern i32 g_unk009665f8;
// GLOBAL: LEGOBATMAN 0x00960894
extern char *g_unk00960894;
// GLOBAL: LEGOBATMAN 0x00961a9c
extern i16 g_unk00961a9c;

struct APIDEBRISSYS_s;
struct ANIMPACKET_s;
struct CHARACTERMODEL_s;
i32 AddGameDebrisXYZ(APIDEBRISSYS_s *system, i32 type, f32 x, f32 y, f32 z);
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 w);
f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
f32 SeekLinearF(f32 current, f32 target, f32 step);
void FUN_005cf760(char *obj, i32 type, i32 sfx);
void Player_ClearContext(GameObject_s *object, i32 mode);
void FastWeaponIn(GameObject_s *object, i32 force_sound);
void FUN_0063a750(char *obj, void *target, f32 a, f32 b);
void FUN_004010e6(char *obj, f32 *pos, i32 flag);
void FUN_0040222f(char *obj, i32 flag);
struct Opp0065cc60 {
  u32 a, b, c, d;
};
void SelectOpponent(void *obj, f32 range, f32 angle, i32 a, i32 b,
                    Opp0065cc60 *out, u32 flags);

#define O65_DEBRIS(type)                                                       \
  AddGameDebrisXYZ(*(APIDEBRISSYS_s **)(g_unk00960894 + 0x138), type,          \
                   *(f32 *)(o + 0x80), *(f32 *)(o + 0x220),                    \
                   *(f32 *)(o + 0x88))

// FUNCTION: LEGOBATMAN 0x0065cc60
// Per w climb/ledge-grab update for a character (the ledge-hang state is
// context g_unk00960574).
void FUN_0065cc60(char *o) {
  f32 hi, span, k8, kc, k18;
  i32 hang, step;
  i32 who;
  if (g_unk00ad1db4 != 0 || g_unk00960574 == -1)
    return;
  hi = (*(f32 *)(o + 0x1524) * *(f32 *)(o + 0xa8)) + *(f32 *)(o + 0x60);
  {
    f32 lo = *(f32 *)(o + 0x1528) * *(f32 *)(o + 0xa8) + *(f32 *)(o + 0x60);
    span = lo - hi;
  }
  if ((*(u32 *)(*(char **)(o + 0x54) + 4) & 0x2000) == 0 &&
      (*(u32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x148) &
       0x10000000) == 0) {
    k8 = 0.25f;
    k18 = 0.875f;
    kc = 0.625f;
  } else {
    k8 = 0.15f;
    k18 = 0.9f;
    kc = 0.5f;
  }
  step = ((*(u32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x13c) &
           0x4000000) != 0 ||
          (*(u32 *)(*(char **)(o + 0x54) + 4) & 0x2000) != 0)
             ? 1
             : 0;
  hang = (*(i8 *)(o + 0x24f) >= 0 && *(i8 *)(o + 0x24f) < 0x11 &&
          (g_unk0096274c[*(i8 *)(o + 0x24f) * 28] & 8) != 0)
             ? 1
             : 0;
  if ((hang || *(i8 *)(o + 0x24f) == 6) && *(f32 *)(o + 0x220) > hi &&
      hi - (*(f32 *)(o + 0x60) - *(f32 *)(o + 0x90)) >= *(f32 *)(o + 0x220)) {
    if (*(f32 *)(o + 0x6c) < -1.0f) {
      O65_DEBRIS(hang ? g_unk009665f0 : g_unk009665f8);
    }
    FUN_0065c900((Obj0065c900 *)o);
  }
  who = *(i8 *)(o + 0x9db);
  if (who == g_unk00960574) {
    f32 t;
    *(f32 *)(o + 0x127c) = 0.0f;
    t = *(f32 *)(o + 0x98c) + FRAMETIME;
    *(f32 *)(o + 0x98c) = t;
    if (*(i8 *)(o + 0x24f) == 6 && !step) {
      *(u8 *)(o + 0x9db) = 0xff;
    } else if (!hang && *(i8 *)(o + 0x24f) != 6) {
      *(u8 *)(o + 0x9db) = 0xff;
    } else {
      char *def = *(char **)(o + 0x54);
      if ((*(u32 *)(def + 4) & 0x2000) == 0 && t >= 0.6f &&
          (*(u32 *)(*(char **)(def + 0x24) + 0x144) & 0x2000) == 0 &&
          (*(u32 *)(*(char **)(o + 0x112c) + 8) & g_unk0095f728) != 0 &&
          hi + k18 * span > *(f32 *)(o + 0x220)) {
        FUN_005cf760(o, 0, 0x62);
        if (g_unk00ad1dbc > 0.0f)
          *(f32 *)(o + 0x6c) = g_unk00ad1dbc;
        *(u32 *)(o + 0x1310) |= 0x8000;
        O65_DEBRIS(hang ? g_unk009665f0 : g_unk009665f8);
        FUN_004010e6(o, (f32 *)(o + 0x80), 1);
        if (g_unk00ad1dc0 != 0 && g_unk00ad1dc0(o) != 0)
          *(u32 *)(o + 0x9e4) |= 0x40000;
      } else {
        if (*(u8 *)(o + 0x24d) != 0 && hi + kc * span > *(f32 *)(o + 0x220)) {
          if (((Obj0065c5e0 *)o)->Check() == 0) {
            char *c2 = *(char **)(def + 0x24);
            if ((*(u32 *)(c2 + 0x148) & 0x2000000) == 0 &&
                (*(u32 *)(c2 + 0x14c) & 0x2000) == 0) {
              *(u8 *)(o + 0x9db) = 0xff;
            } else {
              *(u8 *)(o + 0x24d) = 0;
              *(f32 *)(o + 0x6c) = -1.0f;
            }
          }
        } else if (hi + k8 * span > *(f32 *)(o + 0x220)) {
          char *c2 = *(char **)(def + 0x24);
          if ((*(u32 *)(c2 + 0x148) & 0x2000000) == 0 &&
              (*(u32 *)(c2 + 0x14c) & 0x2000) == 0) {
            *(u8 *)(o + 0x9db) = 0xff;
            O65_DEBRIS(hang ? g_unk009665f0 : g_unk009665f8);
          }
        }
      }
    }
    if (*(u8 *)(o + 0x9db) == 0xff) {
      FUN_0065c900((Obj0065c900 *)o);
      return;
    }
    if (*(i8 *)(o + 0x9db) != g_unk00960574)
      return;
    {
      f32 w;
      u8 st = *(u8 *)(o + 0x9d9);
      if (st == 2) {
        ((Obj0065c570 *)o)->Tick();
      } else if (st == 1) {
        f32 *p;
        *(f32 *)(o + 0x964) = 0.0f;
        p = AnimPlaying((ANIMPACKET_s *)(o + 8), *(i16 *)(o + 0x9d0), 1, 0);
        if (p != 0) {
          i32 done = 0;
          w = AnimListFrame(*(CHARACTERMODEL_s **)(o + 0x50),
                            *(i16 *)(o + 0x9d0), 0);
          u32 flags = *(u32 *)(o + 0x9e4);
          u32 bit6 = (flags >> 6) & 1;
          f32 t2;
          if (bit6 == 0 && w >= 1.0f && *p >= w)
            done = 1;
          t2 = *(f32 *)(o + 0x978) - FRAMETIME;
          *(f32 *)(o + 0x978) = t2;
          if (t2 <= 0.0f) {
            *(u8 *)(o + 0x9d9) = 0;
            if (bit6 == 0)
              done = 1;
          }
          if (done) {
            *(u32 *)(o + 0x9e4) = flags | 0x40;
            FUN_0063a750(o, *(void **)(o + 0x9a8), 0.5f, 0.5f);
          }
        }
      } else {
        if ((*(u32 *)(*(char **)(o + 0x112c) + 8) & g_unk0095f72c) != 0 &&
            *(f32 *)(o + 0x968) == 0.0f && st == 0 && g_unk00961a9c != -1 &&
            (*(i32 **)(*(char **)(o + 0x50) + 0xc))[g_unk00961a9c] != 0 &&
            AnimPlaying((ANIMPACKET_s *)(o + 8), g_unk00961a9c, 1, 1) == 0) {
          Opp0065cc60 opp;
          *(f32 *)(o + 0x964) = 0.0f;
          *(u8 *)(o + 0x9d9) = 1;
          *(i16 *)(o + 0x9d0) = g_unk00961a9c;
          *(u32 *)(o + 0x9e4) &= 0xffffffbf;
          *(f32 *)(o + 0x978) = AnimDuration(
              *(i16 *)(o + 0x15b0), *(i16 *)(o + 0x9d0), 0.0f, 0.0f, 1);
          SelectOpponent(o, 2.0f, 0.75f, 1, 0, &opp, 3);
          *(u32 *)(o + 0x9a8) = opp.a;
          *(u32 *)(o + 0x9ac) = opp.b;
          *(u32 *)(o + 0x9b0) = opp.c;
        } else if (*(f32 *)(o + 0x964) > 0.0f) {
          f32 v;
          u32 b26;
          if ((*(u32 *)(*(char **)(o + 0x112c) + 8) & g_unk0095f728) != 0)
            *(u32 *)(o + 0x1418) |= 0x4000000;
          v = Unk_0065c6a0(o);
          if (v < *(f32 *)(o + 0x1e0) * 0.75) {
            *(f32 *)(o + 0x964) = 0.0f;
          } else {
            if (*(f32 *)(o + 0x964) > 2.5f)
              w = 1.0f - (*(f32 *)(o + 0x964) - 2.5) * 2.0;
            else if (*(f32 *)(o + 0x964) > 0.5f)
              w = 1.0f;
            else
              w = *(f32 *)(o + 0x964) * 2.0;
            b26 = (*(u32 *)(o + 0x1418) >> 26) & 1;
            *(f32 *)(o + 0x968) = v * w;
            if (b26 && *(f32 *)(o + 0x964) * 2.0 > w)
              *(f32 *)(o + 0x964) = 0.5f;
            if ((*(u32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x144) &
                 0x10) == 0 ||
                *(f32 *)(o + 0x964) * 2.0 > w || b26)
              *(f32 *)(o + 0x964) = *(f32 *)(o + 0x964) - FRAMETIME;
          }
        } else {
          if ((*(u8 *)(o + 0x9d9) == 0 &&
               (*(u32 *)(*(char **)(o + 0x112c) + 8) & g_unk0095f730) != 0 &&
               (*(u32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x148) &
                0x40000000) != 0 &&
               Unk_0065c4c0(o) == 0 && g_unk00ad1db8 != 0) ||
              ((*(u32 *)(*(char **)(o + 0x112c) + 8) & g_unk0095f728) != 0 &&
               (*(u8 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x144) &
                0x10) != 0)) {
            if (((*(u32 *)(*(char **)(o + 0x54) + 4) & 0x40002010) == 0 &&
                 (*(u32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x13c) &
                  0x800) == 0) ||
                (*(u8 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x144) &
                 0x10) != 0) {
              f32 v = Unk_0065c6a0(o);
              *(f32 *)(o + 0x968) = v;
              if ((*(u32 *)(*(char **)(o + 0x112c) + 8) & g_unk0095f728) != 0)
                *(u32 *)(o + 0x1418) &= 0xfbffffff;
              if (v > *(f32 *)(o + 0x1e0)) {
                *(f32 *)(o + 0x964) = 3.0f;
                if ((*(u8 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x144) &
                     0x10) != 0)
                  GameAudio_PlaySfx(0xbd, (nuvec_s *)(o + 0x80), 0, 0);
              }
            }
          }
        }
      }
    }
    if (*(u8 *)(o + 0x9d9) != 1)
      FUN_0065c720((Obj65c720 *)o);
    if (*(f32 *)(o + 0x964) <= 0.0f)
      *(f32 *)(o + 0x968) = 0.0f;
    return;
  }
  if (*(u8 *)(o + 0x257) == 0 &&
      (g_unk00960488 == -1 || who != g_unk00960488) &&
      (hang || (*(i8 *)(o + 0x24f) == 6 && step)) &&
      hi + k8 * span < *(f32 *)(o + 0x220) &&
      ((Obj0065c5e0 *)o)->Check() != 0 &&
      !(*(u8 *)(o + 0x24d) != 0 && hi + kc * span > *(f32 *)(o + 0x220)) &&
      !(g_unk0096049c != -1 && who == g_unk0096049c &&
        *(f32 *)(o + 0x6c) > 0.0f) &&
      !(g_unk0096048c != -1 && who == g_unk0096048c) &&
      !(g_unk009604a0 != -1 && who == g_unk009604a0) &&
      !(g_unk00960494 != -1 && who == g_unk00960494 &&
        *(f32 *)(o + 0x188) - 0.025 >= *(f32 *)(o + 0x220)) &&
      !(g_unk009604c4 != -1 && who == g_unk009604c4)) {
    *(f32 *)(o + 0x127c) += FRAMETIME;
    if (Unk_0065c4c0(o) != 0 &&
        (g_unk00960578 == -1 ||
         (who != g_unk00960578 && (*(u32 *)(o + 0x1418) & 0x4000) == 0)) &&
        (*(u8 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x144) & 0x10) ==
            0) {
      if ((*(u32 *)(o + 0x1310) & 0x2000000) == 0)
        FUN_0065c900((Obj0065c900 *)o);
      if (g_unk0096049c != -1 && *(i8 *)(o + 0x9db) == g_unk0096049c)
        *(u8 *)(o + 0x9db) = 0xff;
      if (*(u8 *)(o + 0x9db) == 0xff && *(f32 *)(o + 0x127c) >= 0.3f &&
          (*(u32 *)(*(char **)(o + 0x112c) + 4) & g_unk0095f728) != 0 &&
          (*(u8 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x144) & 0x10) ==
              0) {
        *(f32 *)(o + 0x6c) =
            SeekLinearF(*(f32 *)(o + 0x6c), 0.6f, (f32)(FRAMETIME * 3.0));
      }
      GameAudio_PlaySfx(0xb2, (nuvec_s *)(o + 0x80), 0, 0);
      return;
    }
    Player_ClearContext((GameObject_s *)o, 0);
    *(u8 *)(o + 0x9dc) = *(u8 *)(o + 0x9db);
    *(u8 *)(o + 0x9db) = (u8)g_unk00960574;
    *(f32 *)(o + 0x98c) = 0.0f;
    *(f32 *)(o + 0x998) = 0.0f;
    *(f32 *)(o + 0x964) = 0.0f;
    *(f32 *)(o + 0x968) = 0.0f;
    *(u8 *)(o + 0x9d9) = 0;
    FUN_0065c720((Obj65c720 *)o);
    FastWeaponIn((GameObject_s *)o, 0);
    FUN_0040222f(o, 0);
    if (g_unk00a96020 >= 0.1f) {
      FUN_0065c900((Obj0065c900 *)o);
      if (g_unk00aca588 != 0) {
        GameAudio_PlaySfx(0x61, (nuvec_s *)(o + 0x80), 0, 0);
        O65_DEBRIS(g_unk009665f4);
      }
    }
    return;
  }
  *(f32 *)(o + 0x127c) = 0.0f;
  if ((*(u32 *)(o + 0x1310) & 0x2000000) != 0 && Unk_0065c4c0(o) != 0 &&
      (g_unk009604c4 == -1 || who != g_unk009604c4)) {
    FUN_005cf760(o, 0, 0x62);
    if (g_unk00ad1dbc > 0.0f)
      *(f32 *)(o + 0x6c) = g_unk00ad1dbc;
    *(u32 *)(o + 0x1310) |= 0x8000;
    if (hang || (*(i8 *)(o + 0x24f) == 6 && step)) {
      O65_DEBRIS(hang ? g_unk009665f0 : g_unk009665f8);
    }
  }
}
