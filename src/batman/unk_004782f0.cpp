// batman/unk_004782f0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include <string.h>

// FUNCTION: LEGOBATMAN 0x004782f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004782f0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct Unk_00478320 {
  f32 a;
  f32 b;
  void SetB(f32 v);
};
// FUNCTION: LEGOBATMAN 0x00478320
void Unk_00478320::SetB(f32 v) { b = v; }

struct Unk478810Ent {
  u16 w[12];
  u8 b18;
  u8 b19;
  u8 b1a;
  u8 flags1b;
  u8 pad1c[4];
};
struct Unk478810Obj {
  u8 pad0[0x84];
  u8 b84;
};
extern Unk478810Ent *EDataList;
extern u8 *g_unk009c59cc;

struct WORLDINFO_s;

// FUNCTION: LEGOBATMAN 0x00478330
void Status_SceneName(WORLDINFO_s *world, char *out) {
  char hero[] = "stuff\\status\\hero_";
  char villain[] = "stuff\\status\\villain_";
  char name[4];
  i32 mode = 0;
  if (world == 0) {
    return;
  }
  memset(out, 0, 32);
  name[0] = name[1] = name[2] = name[3] = 0;
  if (*(u32 *)(*(char **)((char *)world + 0x130) + 0x7c) & 4) {
    if (*(u32 *)(*(char **)((char *)world + 0x130) + 0x7c) & 0x4000) {
      mode = 0;
    } else if (*(u32 *)(*(char **)((char *)world + 0x130) + 0x7c) & 0x8000) {
      mode = 1;
    }
  } else if (*(u32 *)(*(char **)((char *)world + 0x130) + 0x7c) & 0x4000) {
    mode = 2;
  } else if (*(u32 *)(*(char **)((char *)world + 0x130) + 0x7c) & 0x8000) {
    mode = 3;
  }
  switch (mode) {
  case 0:
    NuStrCpy(out, hero);
    NuSPrintf(name, "%d", qrand() / 21846 + 1);
    break;
  case 1:
    NuStrCpy(out, villain);
    NuSPrintf(name, "%d", qrand() / 21846 + 1);
    break;
  case 2:
    NuStrCpy(out, hero);
    NuSPrintf(name, "%d",
              *(char *)(*(char **)((char *)world + 0x130) + 0x8e) + 1);
    break;
  case 3:
    NuStrCpy(out, villain);
    NuSPrintf(name, "%d",
              *(char *)(*(char **)((char *)world + 0x130) + 0x8e) - 2);
    break;
  }
  NuStrCat(out, name);
}

struct Unk4785a0Special {
  i32 a;
  i32 b;
  i32 c;
};
struct Unk4785a0Ent {
  i32 id;
  i32 f4;
  char *name;
  Unk4785a0Special *special;
  char pad10[0x2c - 0x10];
};
extern Unk4785a0Ent g_unk0093d7bc[];
extern f32 g_unk0093d774;
extern f32 g_unk0093d778;
extern f32 g_unk009c61ec;
extern f32 g_unk009c61f0;
extern f32 g_unk009c61f4;
// GLOBAL: LEGOBATMAN 0x00965318
extern i32 g_unk00965318;
// GLOBAL: LEGOBATMAN 0x0096531c
extern i32 g_unk0096531c;
i32 NuSpecialFind(void *scene, Unk4785a0Special *dest, char *name, i32 flags);
i32 NuSpecialExistsFn(Unk4785a0Special *sp);
i32 NuSpecialCompare(Unk4785a0Special *a, Unk4785a0Special *b);
void NuSpecialGetBounds(Unk4785a0Special *special, f32 *min, f32 *max);

// FUNCTION: LEGOBATMAN 0x004785a0
void FUN_004785a0(char *obj) {
  i32 count = 0;
  if (obj != 0) {
    if (*(Unk4785a0Special **)(obj + 0x53c0) == 0) {
      u32 p = (*(u32 *)(obj + 0x104) + 3) & ~3u;
      *(u32 *)(obj + 0x104) = p;
      if (p + 0x6c <= *(u32 *)(obj + 0x108)) {
        *(u32 *)(obj + 0x53c0) = p;
        *(u32 *)(obj + 0x104) = p + 0x6c;
      }
    }
    Unk4785a0Special found;
    Unk4785a0Special *specials = *(Unk4785a0Special **)(obj + 0x53c0);
    for (i32 k = 0; g_unk0093d7bc[k].id != -1; k++) {
      memset(&found, 0, sizeof found);
      if (NuSpecialFind(*(void **)(obj + 0x140), &found, g_unk0093d7bc[k].name,
                        0)) {
        i32 j = 0;
        do {
          if (NuSpecialExistsFn(&specials[j])) {
            if (NuSpecialCompare(&specials[j], &found) != 0) {
              g_unk0093d7bc[k].special = &specials[j];
              break;
            }
          } else {
            count++;
            specials[j] = found;
            g_unk0093d7bc[k].special = &specials[j];
            break;
          }
          j++;
        } while (j <= count);
        nuvec_s mx;
        nuvec_s mn;
        NuSpecialGetBounds(specials, &mn.x, &mx.x);
        g_unk0093d774 = mx.x - mn.x;
        g_unk0093d778 = mx.z - mn.z;
        g_unk009c61ec = -g_unk0093d774;
        g_unk009c61f0 = -g_unk0093d778;
      }
    }
  }
}

struct Unk478770Info {
  i32 pad0[3];
  i32 kind; // 0xc
};
struct Unk478770Obj {
  u8 pad0[0x138];
  Unk478770Info *info; // 0x138
};

// FUNCTION: LEGOBATMAN 0x00478770
f32 FUN_00478770(Unk478770Obj *obj) {
  Unk478770Info *p = obj->info;
  if (p->kind != 0xc && p->kind != 0xb && p->kind != 0xa && obj->info != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004787a0
void FUN_004787a0(i32 **obj) { **obj = 0; }

// FUNCTION: LEGOBATMAN 0x004787b0
i32 FUN_004787b0(void) {
  g_unk009c61ec = -g_unk0093d774;
  g_unk00965318 = g_unk0096531c = 0xa2;
  g_unk009c61f0 = -g_unk0093d778;
  g_unk009c61f4 = -3.0f;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00478800
i32 Unk_00478800(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00478810
void FUN_00478810(Unk478810Obj *obj) {
  i32 k;
  i32 i;
  i32 n;
  if (obj == 0) {
    return;
  }
  n = EPISODECOUNT;
  i = 0;
  k = -1;
  for (; i < n; i++) {
    if (EDataList[i].flags1b & 1) {
      k++;
      if ((i16)EDataList[i].w[EDataList[i].b19 + 1] == obj->b84) {
        i32 j = -1;
        for (i = 0; i < n; i++) {
          if (EDataList[i].flags1b & 2) {
            j++;
            if (j == k) {
              g_unk009c59cc[((i16 *)EDataList)[i * 16 + 2] * 12 + 0x77da] = 1;
              return;
            }
          }
        }
        return;
      }
    }
  }
}

struct Unk478900Sel {
  i32 pad0[3];
  i32 id; // 0xc
  i16 s10;
  char pad12[0x20 - 0x12];
  i32 i20;
  f32 f24;
};
struct Unk478900Obj {
  char pad0[0xbc];
  u8 flagsbc;
  char padbd[0x130 - 0xbd];
  Unk478900Sel *p130;
  Unk478900Sel *p134;
  Unk478900Sel *p138;
};
extern i32 g_unk0093d784;
extern f32 g_unk0093d780;
extern f32 g_unk009c61f4;
extern f32 g_unk00a95fe0;
// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;
void NuMtxSetIdentity(numtx_s *m);
void NuMtxSetRotationX(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
i32 NuSpecialDrawAtAlpha(Unk4785a0Special *handle, numtx_s *matrix, f32 alpha);
f32 SeekLinearF(f32 current, f32 target, f32 step);

struct Unk47c410Kind {
  u8 pad0[0xc];
  i32 type;
};
struct StatusPacket64 {
  u8 pad0[0x20];
  u8 *area; // 0x20
  u8 pad24[0x28 - 0x24];
  u32 *score; // 0x28
  u8 pad2c[0x90 - 0x2c];
  u32 remaining[2]; // 0x90
  u32 collected[2]; // 0x98
  u8 pada0[0xb2 - 0xa0];
  u8 challenge; // 0xb2
  u8 mission;   // 0xb3
  u8 padb4[0xbc - 0xb4];
  u32 flags; // 0xbc
  u8 pad_c0;
  u8 count_c1; // 0xc1
  u8 padc2[0x138 - 0xc2];
  Unk47c410Kind *kind; // 0x138
};
void NextStatusStage(StatusPacket64 *packet);
void IncreaseScore(u32 *total, unsigned __int64 amount, i32 apply_multiplier);
int AllMiniKitsDone(char *p, u32 mask);
// GLOBAL: LEGOBATMAN 0x00aca594
extern u8 *g_unk00aca594;

// FUNCTION: LEGOBATMAN 0x00478900
void FUN_00478900(Unk478900Obj *obj) {
  i32 i = 0;
  i32 slot = -1;
  i32 hit = 0;
  nuvec_s v = v000;
  f32 w;
  f32 z = 0.0f;
  if (g_unk009c61f4 < z) {
    f32 t = (f32)((g_unk009c61f4 - -3.0) / 3.0);
    w = NuSinApprox((i32)(t * 16384.0 + 49152.0) + 0x4000);
  } else {
    f32 t = (f32)(1.0 - (g_unk009c61f4 - z) / (0.5 - z));
    w = (f32)(NuSinApprox((i32)(t * 16384.0 + 49152.0) + 0x4000) * 0.75 + 0.25);
  }
  for (; g_unk0093d7bc[i].id != -1; i++) {
    i32 s = i % 9;
    Unk478900Sel *a = obj->p138;
    if (a->s10 == -1 && obj->p134 != 0) {
      Unk478900Sel *b = obj->p134;
      if (b->s10 == -1 && obj->p130 != 0) {
        if (g_unk0093d7bc[i].id == obj->p130->id) {
          hit = 1;
          slot = s;
        }
      } else if (g_unk0093d7bc[i].id == b->id) {
        hit = 1;
        slot = s;
      }
    } else if (g_unk0093d7bc[i].id == a->id) {
      slot = s;
    }
    if (i < 9) {
      numtx_s m;
      i32 row = s % g_unk0093d784;
      i32 col = -(s / g_unk0093d784);
      NuMtxSetIdentity(&m);
      NuMtxSetRotationX(&m, -0x4000);
      v.x = row * g_unk0093d774 + g_unk009c61ec;
      v.y = col * g_unk0093d778 - g_unk009c61f0;
      v.z = (f32)(0.88f - g_unk009c61f4);
      NuMtxTranslate(&m, &v);
      NuSpecialDrawAtAlpha(g_unk0093d7bc[i].special, &m, w);
    }
  }
  if (obj->p138->i20 == -1) {
    f32 q;
    Unk478900Sel *a = obj->p138;
    f32 lim = 3.1f;
    if (hit != 0 && a->f24 < lim) {
      a->f24 = lim;
    }
    obj->p138->f24 = obj->p138->f24 + g_unk00a95fe0;
    a = obj->p138;
    if (a->f24 < 1.0f) {
      q = (f32)(1.0 -
                (NuSinApprox(0x4000 - (i32)(a->f24 * -32768.0)) + 1.0) * 0.5);
      q = (f32)(q * 0.25);
      g_unk009c61f4 = SeekLinearF(g_unk009c61f4, 0.0f, q);
    } else if (a->f24 < 2.0f) {
      q = (f32)(a->f24 - 1.0);
      q = (f32)(NuSinApprox((i32)(q * 16384.0 + 32768.0) + 0x4000) + 1.0);
      g_unk009c61ec =
          g_unk009c61ec +
          ((f32)(-slot % g_unk0093d784) * g_unk0093d774 - g_unk009c61ec) * q;
      g_unk009c61f0 =
          g_unk009c61f0 +
          ((f32) - (slot / g_unk0093d784) * g_unk0093d778 - g_unk009c61f0) * q;
    } else if (a->f24 < 2.1f && !(obj->flagsbc & 2)) {
      q = (f32)(a->f24 - 2.0);
      q = (f32)(1.0 - q / 0.1f);
      q = NuSinApprox((i32)(q * 16384.0 + 49152.0) + 0x4000);
      g_unk009c61ec =
          g_unk009c61ec +
          ((f32)(-slot % g_unk0093d784) * g_unk0093d774 - g_unk009c61ec) * q;
      g_unk009c61f0 =
          g_unk009c61f0 +
          ((f32) - (slot / g_unk0093d784) * g_unk0093d778 - g_unk009c61f0) * q;
    } else if (a->f24 < lim && !(obj->flagsbc & 2)) {
      q = (f32)(a->f24 - 2.1f);
      if (g_unk0093d780 == 1.1f) {
        a->f24 = lim;
        return;
      }
      q = (f32)(1.0 - (NuSinApprox(0x4000 - (i32)(q * -32768.0)) + 1.0) * 0.5);
      q = (f32)(q * 0.25);
      g_unk009c61f4 = SeekLinearF(g_unk009c61f4, 0.5f, q);
    } else {
      a->f24 = 0.0f;
      obj->p138->i20 = 0;
      obj->p130 = 0;
    }
  }
}

struct Unk47e300Char {
  u32 pad0[0x21];
  u8 index; // 0x84
};
struct Unk47e300Player {
  u32 pad0[8];
  Unk47e300Char *chr; // 0x20
  u32 pad24;
  u32 *total; // 0x28
  u32 pad2c[(0xa0 - 0x2c) / 4];
  i32 fa0; // 0xa0
  u32 pada4[(0xb0 - 0xa4) / 4];
  u8 prompt0; // 0xb0
  u8 prompt1; // 0xb1
};
struct Unk47e300State {
  u32 pad0[8];
  i32 state;    // 0x20
  f32 time;     // 0x24
  f32 duration; // 0x28
};

// GLOBAL: LEGOBATMAN 0x009cd8bc
extern i16 g_unk009cd8bc;
// GLOBAL: LEGOBATMAN 0x00ad1280
extern f32 g_unk00ad1280;
// GLOBAL: LEGOBATMAN 0x00ad1274
extern i32 g_unk00ad1274;
// GLOBAL: LEGOBATMAN 0x00ad12b4
extern i32 g_unk00ad12b4;
// GLOBAL: LEGOBATMAN 0x00ad1a08
extern i32 g_unk00ad1a08;
// GLOBAL: LEGOBATMAN 0x00966b58
extern i32 g_unk00966b58;
// GLOBAL: LEGOBATMAN 0x00966b5c
extern i32 g_unk00966b5c;
// GLOBAL: LEGOBATMAN 0x00943808
extern f32 g_unk00943808;
// GLOBAL: LEGOBATMAN 0x0094380c
extern f32 g_unk0094380c;
// GLOBAL: LEGOBATMAN 0x0093d7a0
static f32 g_unk0093d7a0 = 10.0f;
// GLOBAL: LEGOBATMAN 0x0093d7a4
static f32 g_unk0093d7a4 = 0.7f;
// GLOBAL: LEGOBATMAN 0x0093d7a8
static f32 g_unk0093d7a8 = 1.0f;
// GLOBAL: LEGOBATMAN 0x009c620c
static f32 g_unk009c620c;
// GLOBAL: LEGOBATMAN 0x008510b8
extern f32 g_unk008510b8;
// GLOBAL: LEGOBATMAN 0x00966b48
extern f32 g_unk00966b48;
// GLOBAL: LEGOBATMAN 0x00966b50
extern f32 g_unk00966b50;
// GLOBAL: LEGOBATMAN 0x009cca78
extern f32 g_unk009cca78;
// GLOBAL: LEGOBATMAN 0x00858948
extern f32 g_unk00858948;
// GLOBAL: LEGOBATMAN 0x008589fc
extern f32 g_unk008589fc;
// GLOBAL: LEGOBATMAN 0x009cd904
extern i16 g_unk009cd904;
// GLOBAL: LEGOBATMAN 0x009c61fc
static u16 g_unk009c61fc;
// GLOBAL: LEGOBATMAN 0x00a957f8
extern void **g_unk00a957f8;
// GLOBAL: LEGOBATMAN 0x0085231c
extern char g_unk0085231c[];

void FUN_0064f500(Unk47e300Player *player, i32 mode, f32 value);
void FUN_0064e8a0(f32 a, f32 b, f32 c, f32 d, f32 e, i32 index,
                  Unk47e300Player *player, f32 f);
void FUN_00650790(f32 a, f32 b, f32 c, f32 d, f32 e, i32 index,
                  Unk47e300Player *player, f32 f, i32 g);
void FUN_00635e30(i32 total, f32 y, f32 scale, i32 remember, f32 phase, i32 red,
                  i32 green, i32 blue);
i32 DrawPlayerIconPrompts(i32 a, i32 b, f32 c, i32 d, i32 e, i32 f, i32 g,
                          i32 h, i32 i, f32 j, i32 k, i32 l, i32 m, i32 n);
void FUN_0064c5d0(void *text, u16 angle, f32 x, f32 y, f32 scale, u32 colour,
                  i32 mode);

struct Unk478f40Type {
  u32 pad0[3];
  i32 type; // 0xc
};
// GLOBAL: LEGOBATMAN 0x00ad1278
extern f32 g_unk00ad1278;
// GLOBAL: LEGOBATMAN 0x0093d790
static f32 g_unk0093d790 = 5.0f;
// GLOBAL: LEGOBATMAN 0x00ad15ac
extern i32 g_unk00ad15ac;
// GLOBAL: LEGOBATMAN 0x00966b4c
extern f32 g_unk00966b4c;

struct Unk0047c3c0Obj;
void NextStatusStage(Unk0047c3c0Obj *obj);
void FUN_0064c5a0(void *packet, i32 mode);
void NewStatusRumbleBuzz(i32 pad, f32 duration, f32 delay, i32 mode);
void PlaySfx(char *name, nuvec_s *pos);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
extern f32 g_unk00943808;
void AddFancyMessage(char *text, float x, float y, float scale, float duration,
                     i32 message_id, i32 colour_type);

// FUNCTION: LEGOBATMAN 0x00478f30
void FUN_00478f30(i32 unused, StatusPacket64 *packet) {
  NextStatusStage(packet);
}

#define KIND(r) ((*(Unk478f40Type **)((r) + 0x138))->type)

// FUNCTION: LEGOBATMAN 0x00478f40
void TrueHero_Update(Unk47e300State *stage, void *pkt, f32 dt) {
  u8 *raw = (u8 *)pkt;
  f32 now;
  f32 *percent = (f32 *)(raw + 0x64);
  if (g_unk00ad1278 > 0.0f) {
    g_unk00ad1278 -= dt;
  } else {
    g_unk00ad1278 = 0.0f;
  }
  switch (stage->state) {
  case -1:
    return;
  case 0:
    stage->state = 1;
    stage->time = 0.0f;
    g_unk009c61fc = 0;
    stage->duration = 0.5f;
    *percent = 0.0f;
    break;
  case 1:
    stage->time += dt;
    g_unk009c61fc += (u16)(dt * 65536.0 * 4.0);
    if (stage->time >= stage->duration) {
      stage->time = 0.0f;
      stage->state = 2;
      stage->duration = 0.5f;
    }
    break;
  case 2:
    stage->time += dt;
    g_unk009c61fc += (u16)(dt * 65536.0 * 4.0);
    if (stage->time >= stage->duration) {
      NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
      stage->time = 0.0f;
      stage->state = 3;
      stage->duration = 0.5f;
      *(f32 *)(raw + 0x64) = 0.0f;
      g_unk0093d790 = 5.0f;
      if (KIND(raw) == 0x17 && raw[0xb2] == 3) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      } else if (KIND(raw) == 0x1a && raw[0xb3] == 3) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      } else {
        GameAudio_PlaySfx(0x3e, 0, 0, 0);
      }
    }
    break;
  case 3:
    g_unk009c61fc = 0;
    stage->time += dt;
    if (stage->time >= stage->duration) {
      stage->time = 0.0f;
      stage->state = 4;
      stage->duration = 0.5f;
    }
    break;
  case 4:
    stage->time += dt;
    g_unk009c61fc += (u16)(dt * 65536.0 * 4.0);
    if (stage->time >= stage->duration) {
      NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
      stage->time = 0.0f;
      stage->state = 5;
      stage->duration = 3.0f;
      if (KIND(raw) == 0x17 && raw[0xb2] == 3) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      } else if (KIND(raw) == 0x1a && raw[0xb3] == 3) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      } else {
        GameAudio_PlaySfx(0x3e, 0, 0, 0);
      }
    }
    break;
  case 5:
    FUN_0064c5a0(pkt, 3);
    if ((*(u32 *)(raw + 0xbc) & 4) == 0) {
      now = *(f32 *)(raw + 0x5c) * 100.0 / *(f32 *)(raw + 0x60);
      if (now > 99.0f) {
        now = 99.0f;
      }
    } else {
      now = 100.0f;
    }
    stage->time = stage->time + dt;
    *percent = 100.0 / stage->duration * dt + *percent;
    if (now < *percent) {
      *percent = now;
    } else if (*percent >= g_unk0093d790) {
      PlaySfx("Status_GoldBarDec", 0);
      g_unk0093d790 += 10.0;
    }
    if (stage->time > stage->duration) {
      stage->time = 0.0f;
      stage->duration = 1.0f;
      if (KIND(raw) == 2) {
        stage->state = 7;
        PlaySfx("TrueJedi_NOT", 0);
      } else {
        stage->state = 6;
        GameAudio_PlaySfx(0x3f, 0, 0, 0);
      }
    }
    break;
  case 6:
    if (stage->time == 0.0f) {
      NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
    }
  case 7:
    g_unk009c61fc = 0;
    stage->time += dt;
    if (stage->time >= stage->duration) {
      stage->time = 0.0f;
      stage->state = 8;
      stage->duration = 1.0f;
    }
    break;
  case 8:
    stage->time += dt;
    g_unk009c61fc += (u16)(dt * 65536.0 * 4.0);
    if (stage->time >= stage->duration) {
      if (KIND(raw) == 2) {
        NextStatusStage((Unk0047c3c0Obj *)pkt);
        return;
      }
      stage->time = 0.0f;
      stage->state = 9;
      stage->duration = 0.0f;
      g_unk00ad15ac = raw[0xc2];
      g_unk009c61fc = 0;
    }
    break;
  case 9:
    stage->time += dt;
    if (stage->time >= 0.0f && stage->time < 1.0f && stage->duration == 1.0f) {
      g_unk009c61fc += (u16)(dt * 65536.0 * 4.0);
      g_unk00ad1280 = 1.0f;
    } else if (stage->duration == 2.0f) {
      g_unk009c61fc = 0;
      if (stage->duration < stage->time) {
        char text[8];
        i32 n = raw[0xc2] + *(i32 *)(raw + 0xa4);
        g_unk00ad1278 = 0.5f;
        g_unk00ad15ac = n;
        g_unk00ad1280 = 0.0f;
        NuSPrintf(text, "%i/%i", n, raw[0xc4]);
        AddFancyMessage(text, 0.0f, g_unk00966b50, g_unk00966b50, 0.5f, 0, 0);
        NewStatusRumbleBuzz(-1, 0.0f, 0.1f, 0);
        GameAudio_PlaySfx(0x39, 0, 0, 0);
      } else if (stage->time >
                     stage->duration - g_unk00966b48 - g_unk00966b4c &&
                 stage->time <= stage->duration - g_unk00966b48) {
        g_unk00ad1280 =
            (stage->duration - stage->time - g_unk00966b48) / g_unk00966b4c;
      }
    } else if (stage->duration == 3.0f) {
      g_unk009c61fc = 0;
    } else if (stage->duration == 4.0f) {
      NextStatusStage((Unk0047c3c0Obj *)pkt);
    }
    if (stage->time >= stage->duration) {
      if (stage->duration == 1.0f) {
        if (KIND(raw) == 0x17 && raw[0xb2] == 3) {
          GameAudio_PlaySfx(0x45, 0, 0, 0);
        } else if (KIND(raw) == 0x1a && raw[0xb3] == 3) {
          GameAudio_PlaySfx(0x45, 0, 0, 0);
        } else {
          GameAudio_PlaySfx(0x3e, 0, 0, 0);
        }
      }
      stage->duration = stage->duration + 1.0;
      if (stage->duration == 1.0f) {
        stage->time = 0.0f;
      }
      g_unk009c61fc = 0;
    }
    break;
  }
}

struct Unk479990Flags {
  u32 pad0[0x1f];
  u32 flags; // 0x7c
};
struct Unk479990World {
  u32 pad0[0x4c];
  Unk479990Flags *p130; // 0x130
};

// GLOBAL: LEGOBATMAN 0x009cd6ec
extern i16 g_unk009cd6ec;
// GLOBAL: LEGOBATMAN 0x009cd6f0
extern i16 g_unk009cd6f0;
// GLOBAL: LEGOBATMAN 0x009cd8d8
extern i16 g_unk009cd8d8;
// GLOBAL: LEGOBATMAN 0x009cd8dc
extern i16 g_unk009cd8dc;
// GLOBAL: LEGOBATMAN 0x009cd908
extern i16 g_unk009cd908;
// GLOBAL: LEGOBATMAN 0x009cd90c
extern i16 g_unk009cd90c;
// GLOBAL: LEGOBATMAN 0x009c6204
extern f32 g_unk009c6204;
// GLOBAL: LEGOBATMAN 0x0093d788
extern f32 g_unk0093d788;
// GLOBAL: LEGOBATMAN 0x0093d78c
extern f32 g_unk0093d78c;
// GLOBAL: LEGOBATMAN 0x0093d79c
extern f32 g_unk0093d79c;

Unk479990World *WorldInfo_CurrentlyActive(void);
void FUN_0040150a(f32 x, f32 y, i32 w, i32 h, f32 a, f32 b, f32 c, i32 d);
int sprintf(char *buf, const char *fmt, ...);

static __inline f32 StatusFadeRatio(Unk47e300State *stage, f32 length) {
  f32 ratio = 0.0f;
  if (stage->duration > 1.0f && stage->time > stage->duration - length) {
    ratio = (stage->time - (stage->duration - length)) / length;
  }
  return ratio;
}
static __inline f32 StatusFadeRatio2(f32 time, f32 duration, f32 length) {
  f32 ratio = 0.0f;
  if (duration > 1.0f && time > duration - length) {
    ratio = (time - (duration - length)) / length;
  }
  return ratio;
}
// Packs an alpha byte and the panel's three colour bytes.
#define PACK_COLOUR(a, r, g, b)                                                \
  ((((((((u32)(a)) << 8) | ((r) & 0xff)) << 8) | ((g) & 0xff)) << 8) |         \
   ((b) & 0xff))
#define PANEL_COLOUR(a)                                                        \
  PACK_COLOUR(a, g_unk00ad1a08, g_unk00966b5c, g_unk00966b58)

// STUB: LEGOBATMAN 0x00479990
void TrueHero_Draw(Unk47e300State *stage, void *pkt, i32 current) {
  u8 *raw = (u8 *)pkt;
  char text[32];
  f32 full_fade = 1.0f;
  f32 scale_in = 1.0f;
  f32 scale_out = 1.0f;
  f32 title_alpha;
  f32 bar_alpha;
  f32 percent_alpha;
  f32 percent_scale;
  f32 mode_scale;
  f32 title_scale;
  f32 extra;
  u16 title_angle;
  u16 mode_angle;
  u32 percent_angle;
  Unk479990World *world;
  i32 step;
  u32 colour;
  world = WorldInfo_CurrentlyActive();
  extra = 0.0f;
  if (current == 0) {
    return;
  }
  title_alpha = 0.0f;
  bar_alpha = 0.0f;
  percent_alpha = 0.0f;
  percent_scale = 0.0f;
  mode_scale = 0.0f;
  title_scale = 0.0f;
  mode_angle = 0;
  title_angle = 0;
  percent_angle = 0;
  step = stage->state;
  switch (step) {
  case -1:
    return;
  case 0:
    percent_angle = 0;
    mode_angle = 0;
    g_unk0093d788 = 0.33f;
    title_angle = 0;
    g_unk0093d78c = -0.7f;
    title_scale = 0.0f;
    mode_scale = 0.0f;
    bar_alpha = 0.0f;
    title_alpha = 0.0f;
    break;
  case 1:
    bar_alpha =
        (f32)(1.0 -
              (NuSinApprox(0x4000 - (i32)(NuFdiv(stage->time, stage->duration) *
                                          -32768.0)) +
               1.0) *
                  0.5);
    percent_angle = g_unk009c61fc;
    mode_angle = 0;
    title_angle = 0;
    title_alpha = bar_alpha;
    percent_scale = bar_alpha;
    title_scale = 0.0f;
    mode_scale = 0.0f;
    break;
  case 2:
    bar_alpha = 1.0f;
    title_alpha = 1.0f;
    percent_scale = 1.0f;
    title_scale =
        (f32)(NuSinApprox(
                  (i32)(stage->time / stage->duration * 16384.0 + 32768.0) +
                  0x4000) +
              1.0);
    title_angle = g_unk009c61fc;
    mode_angle = 0;
    percent_angle = 0;
    mode_scale = 0.0f;
    break;
  case 3:
    mode_angle = 0;
    title_angle = 0;
    bar_alpha = 1.0f;
    percent_angle = 0;
    title_alpha = 1.0f;
    percent_scale = 1.0f;
    title_scale = 1.0f;
    mode_scale = 0.0f;
    break;
  case 4:
    bar_alpha = 1.0f;
    title_alpha = 1.0f;
    percent_scale = 1.0f;
    title_scale = 1.0f;
    mode_scale =
        (f32)(NuSinApprox(
                  (i32)(stage->time / stage->duration * 16384.0 + 32768.0) +
                  0x4000) +
              1.0);
    percent_angle = 0;
    title_angle = 0;
    mode_angle = (u16)-g_unk009c61fc;
    break;
  case 5:
    percent_angle = 0;
    mode_angle = 0;
    title_angle = 0;
    bar_alpha = 1.0f;
    title_alpha = 1.0f;
    percent_scale = 1.0f;
    mode_scale = 1.0f;
    title_scale = 1.0f;
    full_fade = stage->time;
    if (full_fade > 1.0f) {
      full_fade = 1.0f;
    }
    full_fade =
        (f32)(1.0 -
              (NuSinApprox(0x4000 - (i32)(full_fade * -32768.0)) + 1.0) * 0.5);
    break;
  case 6:
    percent_angle = 0;
    mode_angle = 0;
    title_angle = 0;
    bar_alpha = 1.0f;
    title_alpha = 1.0f;
    percent_scale = 1.0f;
    mode_scale = 1.0f;
    title_scale = 1.0f;
    if (stage->time < 1.0f) {
      full_fade = stage->time;
    } else {
      full_fade = stage->time < stage->duration ? 1.0f : 1.0f;
    }
    full_fade =
        (f32)(1.0 -
              (NuSinApprox(0x4000 - (i32)(full_fade * -32768.0)) + 1.0) * 0.5);
    if (full_fade < 1.0f) {
      scale_in = (f32)(1.0 + full_fade * 0.5);
      scale_out = (f32)(1.0 - full_fade * 0.5);
    }
    break;
  case 7:
    percent_angle = 0;
    mode_angle = 0;
    title_angle = 0;
    percent_scale = 1.0f;
    mode_scale = 1.0f;
    title_scale = 1.0f;
    bar_alpha = 1.0f;
    title_alpha = 1.0f;
    percent_alpha =
        (f32)(1.0 -
              (1.0 - (NuSinApprox(0x4000 - (i32)(stage->time / stage->duration *
                                                 -32768.0)) +
                      1.0) *
                         0.5));
    break;
  case 8:
    if (stage->time < 1.0f) {
      full_fade = 1.0f - stage->time;
    } else {
      full_fade = 0.0f;
    }
    percent_angle = g_unk009c61fc;
    title_angle = g_unk009c61fc;
    mode_angle = (u16)-g_unk009c61fc;
    full_fade = NuSinApprox((i32)(full_fade * 16384.0 + 49152.0) + 0x4000);
    bar_alpha = full_fade;
    title_alpha = full_fade;
    percent_scale = full_fade;
    mode_scale = full_fade;
    title_scale = full_fade;
    break;
  case 9:
    percent_scale = 1.0f;
    mode_scale = 1.0f;
    title_scale = 1.0f;
    if (stage->duration > 1.0f &&
        stage->time > stage->duration - g_unk00966b48) {
      extra = (stage->time - (stage->duration - g_unk00966b48)) / g_unk00966b48;
    } else {
      extra = 0.0f;
    }
    if (stage->time < 1.0f) {
      full_fade = stage->time;
    } else if (stage->time >= stage->duration) {
      full_fade = 1.0f;
      g_unk0093d79c = 1.0f;
    } else {
      full_fade = 1.0f;
    }
    break;
  }
  if (step <= 0) {
    return;
  }
  if (world->p130->flags & 0x4000) {
    NuStrCpy(text, (char *)g_unk00a957f8[g_unk009cd6ec]);
  } else {
    NuStrCpy(text, (char *)g_unk00a957f8[g_unk009cd6f0]);
  }
  colour = PANEL_COLOUR((u8)(title_alpha * 255.0));
  FUN_0064c5d0(text, title_angle, title_scale * g_unk009c6204,
               g_unk00966b50 * title_scale, title_scale, colour, 0);
  NuStrCpy(
      text,
      (char *)g_unk00a957f8[(*(u32 *)(raw + 0xbc) & 0x40) ? g_unk009cd8dc
                                                          : g_unk009cd8d8]);
  FUN_0064c5d0(text, mode_angle, mode_scale * g_unk009c6204,
               -g_unk00966b50 * mode_scale, mode_scale,
               PANEL_COLOUR((u8)(title_alpha * 255.0)), 0);
  if (stage->state == 6) {
    FUN_0064c5d0("100%%", 0, 0.0f, -0.2f, scale_in,
                 PANEL_COLOUR((u8)((1.0f - full_fade) * 64.0)), 0);
    FUN_0064c5d0("100%%", 0, 0.0f, -0.2f, scale_out,
                 PANEL_COLOUR((u8)((1.0f - full_fade) * 64.0)), 0);
  } else if (stage->state == 7) {
    sprintf(text, "%i%%", (i32) * (f32 *)(raw + 0x64));
    FUN_0064c5d0(text, percent_angle, 0.0f, -0.2f, percent_scale,
                 PANEL_COLOUR((u8)(percent_alpha * 255.0)), 0);
  } else if (stage->state < 6) {
    sprintf(text, "%i%%", (i32) * (f32 *)(raw + 0x64));
    FUN_0064c5d0(text, percent_angle, 0.0f, -0.2f, percent_scale,
                 PANEL_COLOUR((u8)(title_alpha * 255.0)), 0);
  } else if (stage->state == 9) {
    percent_alpha = stage->time;
    if (stage->time >= 0.0f && stage->time < 1.0f && stage->duration < 2.0f) {
      percent_alpha =
          (f32)(1.0 -
                (NuSinApprox(0x4000 - (i32)(percent_alpha * -32768.0)) + 1.0) *
                    0.5);
    } else {
      if (stage->time >= 0.0f && stage->time < 1.0f &&
          stage->duration >= 3.0f) {
        percent_alpha =
            (f32)(1.0 - (1.0 - (NuSinApprox(0x4000 -
                                            (i32)(percent_alpha * -32768.0)) +
                                1.0) *
                                   0.5));
      } else {
        percent_alpha = 1.0f;
      }
    }
    if (stage->duration < 5.0f) {
      f32 t = (f32)(percent_alpha * 0.333f);
      FUN_00650790(0.0f, 0.0f, 1.0f, t, t, raw[0xc2] + *(i32 *)(raw + 0xa4),
                   (Unk47e300Player *)raw, extra, g_unk00ad12b4);
      FUN_0064c5d0(
          g_unk00a957f8[((*(Unk479990Flags **)(raw + 0x20))->flags & 0x4000)
                            ? (i32)g_unk009cd908
                            : (i32)g_unk009cd90c],
          (u16)(percent_alpha * 196608.0), 0.0f, -g_unk00966b50, percent_alpha,
          PANEL_COLOUR(-1), 0);
    }
  }
  if (stage->state != 9) {
    FUN_0040150a(0.0f, percent_scale * -0.0, (i32) * (f32 *)(raw + 0x64), 100,
                 1.0f, (f32)(percent_scale * 1.5), bar_alpha, percent_angle);
  }
}

// GLOBAL: LEGOBATMAN 0x00ad125c
extern i32 g_unk00ad125c;
// GLOBAL: LEGOBATMAN 0x009c622c
static f32 g_unk009c622c;
// GLOBAL: LEGOBATMAN 0x0093dd50
extern nuvec_s g_unk0093dd50;
// GLOBAL: LEGOBATMAN 0x00a9602c
extern u32 g_unk00a9602c;

struct GAMEMESSAGE_s;
int FindGameMsgs(int type, int unused, int clear, int player,
                 GAMEMESSAGE_s *exclude, GAMEMESSAGE_s **out);
void AddGameMsgCount(nuvec_s *position, i32 count, i32 total, unsigned char red,
                     unsigned char green, unsigned char blue, float field_0xd4);
int FUN_0064e810(int unused, f32 *p);
void FUN_0064ef10(i32 count, i32 id);

struct Unk0047a600Stage {
  u8 pad0[0x20];
  i32 step; // 0x20
  f32 f24;
  f32 f28;
};

// FUNCTION: LEGOBATMAN 0x0047a600
void FUN_0047a600(Unk0047a600Stage *stage, StatusPacket64 *packet) {
  g_unk00ad1274 = packet->count_c1;
  if (packet->flags & 0x10) {
    if ((stage->step != 5 || !(stage->f24 >= stage->f28)) &&
        stage->step != -1) {
      i32 done = AllMiniKitsDone((char *)g_unk00aca594,
                                 *(u32 *)(packet->area + 0x7c) & 0xc000);
      unsigned __int64 amount;
      if (done) {
        amount = 1000000;
      } else {
        amount = 50000;
      }
      IncreaseScore(packet->score, amount, 0);
      stage->f24 = stage->f28;
      stage->step = 5;
      NextStatusStage(packet);
    }
  } else {
    NextStatusStage(packet);
  }
}

// FUNCTION: LEGOBATMAN 0x0047a6c0
void MiniKit_Update(Unk47e300State *stage, void *pkt, f32 dt) {
  u8 *raw = (u8 *)pkt;
  f32 now;
  if (g_unk00ad1278 > 0.0f) {
    g_unk00ad1278 -= dt;
  } else {
    g_unk00ad1278 = 0.0f;
  }
  switch (stage->state) {
  case 0:
    g_unk00ad125c = *(i32 *)(raw + 0xa0);
    if (g_unk00ad125c <= 0) {
      g_unk00ad1274 = g_unk009c59cc[(*(u8 **)(raw + 0x20))[0x84] * 12 + 0x77dd];
    } else {
      g_unk00ad1274 =
          g_unk009c59cc[(*(u8 **)(raw + 0x20))[0x84] * 12 + 0x77dd] -
          g_unk00ad125c;
    }
    stage->time = 0.0f;
    stage->duration = 1.0f;
    g_unk009c61fc = 0;
    stage->state = 1;
    break;
  case 1:
    g_unk009c61fc += (u16)(dt * 65536.0 * 4.0);
    stage->time += dt;
    if (stage->duration <= stage->time) {
      stage->time = 0.0f;
      if (g_unk00ad125c == 0 &&
          g_unk009c59cc[(*(u8 **)(raw + 0x20))[0x84] * 12 + 0x77de] == 0) {
        PlaySfx("TrueJedi_NOT", 0);
        stage->duration = 1.0f;
        stage->state = 4;
        g_unk009c622c = 0.0f;
      } else {
        stage->state = 2;
        stage->duration = 0.5f;
        g_unk00ad1280 = 1.0f;
        if ((KIND(raw) == 0x17 && raw[0xb2] == 3) ||
            (KIND(raw) == 0x1a && raw[0xb3] == 3)) {
          GameAudio_PlaySfx(0x45, 0, 0, 0);
        } else {
          GameAudio_PlaySfx(0x3e, 0, 0, 0);
        }
      }
    }
    break;
  case 2:
    now = stage->time + dt;
    g_unk009c61fc = 0;
    stage->time = now;
    if (stage->duration <= now) {
      stage->time = 0.0f;
      stage->duration = 0.4f;
      stage->state = 3;
      PlaySfx("Jump", 0);
    }
    break;
  case 3:
    if (g_unk00ad125c > 0) {
      f32 previous = stage->time;
      stage->time += dt;
      now = stage->duration - g_unk00966b48;
      if (previous < now && stage->time >= now) {
        NewStatusRumbleBuzz(-1, 0.0f, 0.1f, 0);
        GameAudio_PlaySfx(0x39, 0, 0, 0);
      }
      if (FUN_0064e810((int)pkt, (f32 *)stage) == 1) {
        char text[8];
        NuSPrintf(text, "%i/%i", g_unk00ad1274, raw[0xc3]);
        AddFancyMessage(text, 0.0f, -g_unk00966b50, g_unk00966b50, 0.5f, 0, 0);
        if (g_unk00ad1274 >= raw[0xc1]) {
          stage->state = 4;
          stage->duration = 1.0f;
          stage->time = 0.0f;
          g_unk009c622c = 0.0f;
        } else {
          stage->state = 2;
          stage->duration = 0.5f;
          stage->time = 0.0f;
        }
      }
    } else {
      stage->time = 0.0f;
      stage->state = 4;
      stage->duration = 3.0f;
      g_unk009c622c = 0.0f;
      AddGameMsgCount(&g_unk0093dd50, g_unk00ad1274, raw[0xc3], 0xff, 0xff,
                      0xff, 0.8f);
    }
    if (stage->state == 4) {
      if (raw[0xbc] & 0x10) {
        stage->duration = 1.0f;
        stage->state = 5;
      } else {
        PlaySfx("TrueJedi_NOT", 0);
      }
    }
    break;
  case 4:
    g_unk009c61fc = 0;
    stage->time += dt;
    if (stage->duration <= stage->time) {
      NextStatusStage((Unk0047c3c0Obj *)pkt);
    }
    break;
  case 5: {
    FUN_0064c5a0(pkt, 5);
    f32 previous = stage->time;
    stage->time += dt;
    if (stage->duration <= stage->time) {
      if (previous < stage->duration) {
        if (AllMiniKitsDone((char *)g_unk00aca594,
                            *(u32 *)(*(u8 **)(raw + 0x20) + 0x7c) & 0xc000)) {
          FUN_0064ef10(0x14, 3);
        } else {
          FUN_0064ef10(0xa, 2);
        }
        NewStatusRumbleBuzz(-1, 1.0f, 0.1f, 0);
        GameAudio_PlaySfx(0x83, 0, 0, 0);
      } else if (!FindGameMsgs(1, 0, 0, -1, 0, 0)) {
        PlaySfx("Shop_BuyCheat", 0);
        NextStatusStage((Unk0047c3c0Obj *)pkt);
      }
    } else {
      u32 frame = g_unk00a9602c;
      if (frame % 6 < 3 && (frame - 1) % 6 >= 3) {
        NewStatusRumbleBuzz(-1, 0.0f, 0.0f, 2);
      }
    }
    break;
  }
  }
}

// FUNCTION: LEGOBATMAN 0x0047ae20
void FUN_0047ae20(Unk47e300State *ctx, Unk47e300Player *player, f32 x) {
  f32 b = 1.0f;
  f32 a = 1.0f;
  f32 c = 0.0f;
  f32 d = 0.0f;
  i32 idx = 0;
  if (*(i32 *)&x == 0) {
    return;
  }
  switch (ctx->state) {
  case -1:
    return;
  case 0:
    b = 0.0f;
    g_unk009c620c = 0.0f;
    g_unk0093d7a4 = g_unk008510b8;
    g_unk0093d7a8 = g_unk0093d7a0;
    break;
  case 1:
    a = ctx->time / ctx->duration;
    b = a;
    a = (f32)(1.0 - (NuSinApprox(0x4000 - (i32)(a * -32768.0)) + 1.0) * 0.5);
    c = a;
    {
      f32 s = NuSinApprox(0x4000 -
                          (i32)(NuFdiv(ctx->time, ctx->duration) * -32768.0));
      g_unk0093d7a8 =
          (f32)(1.0 + (1.0 - (1.0 - (s + 1.0) * 0.5)) * g_unk0093d7a0);
    }
    if (player->fa0 <= 0) {
      idx = g_unk009c59cc[player->chr->index * 12 + 0x77dd];
    } else {
      idx = g_unk00ad1274;
    }
    if (idx < 0) {
      idx = 0;
    }
    break;
  case 2:
    a = 1.0f;
    b = 1.0f;
    c = 1.0f;
    {
      if (ctx->time < ctx->duration - 0.25) {
        g_unk0093d7a8 =
            (f32)(NuSinApprox(
                      (i32)(NuFdiv(ctx->time, ctx->duration - 0.25) * 16384.0 +
                            49152.0) +
                      0x4000) *
                  (f64)0.333f);
      } else {
        g_unk0093d7a8 = g_unk00858948;
      }
    }
    if (player->fa0 <= 0) {
      idx = g_unk009c59cc[player->chr->index * 12 + 0x77dd];
    } else {
      idx = g_unk00ad1274;
    }
    if (idx < 0) {
      idx = 0;
    }
    break;
  case 3:
    c = 1.0f;
    a = 1.0f;
    b = 1.0f;
    {
      if (ctx->time > ctx->duration - g_unk00966b48) {
        d = (ctx->time - (ctx->duration - g_unk00966b48)) / g_unk00966b48;
      } else {
        d = 0.0f;
      }
      g_unk0093d7a8 = 1.0f;
    }
    if (player->fa0 <= 0) {
      idx = g_unk009c59cc[player->chr->index * 12 + 0x77dd];
    } else {
      idx = g_unk00ad1274;
    }
    idx = idx + 1;
    if (idx < 0) {
      idx = 0;
    }
    {
      f32 s = NuSinApprox(0x4000 - (i32)(d * -32768.0));
      s = NuFabs(s);
      d = (f32)(1.0 + (f32)(1.0 - s) * 0.25);
    }
    break;
  case 4: {
    i32 t = g_unk00ad1274;
    b = 1.0f;
    f32 q = (f32)(ctx->time / (ctx->duration * 0.5)) - 1.0;
    a = NuFabs(q);
    c = 1.0f;
    if (player->fa0 <= 0) {
      idx = g_unk009c59cc[player->chr->index * 12 + 0x77dd];
    } else {
      idx = t;
    }
    if (t == 0) {
      g_unk0093d7a8 = 1.0f;
    } else {
      f32 s = NuSinApprox(0x4000 -
                          (i32)(NuFdiv(ctx->time, ctx->duration) * -32768.0));
      g_unk0093d7a8 = (f32)(1.0 - (s + 1.0) * 0.5);
    }
    break;
  }
  case 5:
    a = 1.0f;
    c = 1.0f;
    {
      f64 r = ctx->time / ctx->duration;
      b = (f32)(1.0f - r);
      g_unk0093d7a8 = 1.0f;
      if (player->fa0 <= 0) {
        idx = g_unk009c59cc[player->chr->index * 12 + 0x77dd];
      } else {
        idx = g_unk00ad1274;
      }
      if (ctx->time < ctx->duration) {
        f32 y = g_unk0094380c + (g_unk00943808 - g_unk0094380c) *
                                    NuSinApprox((i32)(r * 16384.0));
        FUN_00635e30(*player->total, y, g_unk009cca78, 1, 1.0f, g_unk00966b58,
                     g_unk00966b5c, g_unk00ad1a08);
      } else {
        f32 y = (g_unk00943808 - g_unk0094380c) + g_unk0094380c;
        FUN_00635e30(*player->total, y, g_unk009cca78, 1, 1.0f, g_unk00966b58,
                     g_unk00966b5c, g_unk00ad1a08);
      }
    }
    break;
  default:
    break;
  }
  if (ctx->state <= 0) {
    return;
  }
  if (ctx->state < 5 || ctx->time < ctx->duration) {
    u32 colour = ((u32)(u8)(i32)(b * 255.0) << 24) |
                 ((u32)(u8)g_unk00ad1a08 << 16) |
                 ((u32)(u8)g_unk00966b5c << 8) | (u8)g_unk00966b58;
    FUN_0064c5d0(g_unk00a957f8[g_unk009cd904], g_unk009c61fc, 0.0f,
                 c * g_unk00966b50, c, colour, 0);
  }
  if (idx == 0) {
    u32 colour = ((u32)(u8)(i32)(a * 255.0) << 24) |
                 ((u32)(u8)g_unk00ad1a08 << 16) |
                 ((u32)(u8)g_unk00966b5c << 8) | (u8)g_unk00966b58;
    FUN_0064c5d0(g_unk0085231c, idx, 0.0f, 0.0f, (f32)(c * (f64)1.2f), colour,
                 idx);
    return;
  }
  if (ctx->state < 5 || ctx->time < ctx->duration) {
    FUN_0064e8a0(0.0f, 0.0f, g_unk008589fc, g_unk00858948,
                 (f32)(g_unk0093d7a8 * (f64)0.333f), idx, player, d);
  }
}

// GLOBAL: LEGOBATMAN 0x00851108
extern f32 g_unk00851108;

i32 FUN_006409e0(i32 id);

// FUNCTION: LEGOBATMAN 0x0047b640
void FUN_0047b640(i32 unused, StatusPacket64 *packet) {
  FUN_006409e0(-1);
  NextStatusStage(packet);
}

// FUNCTION: LEGOBATMAN 0x0047b660
void FUN_0047b660(Unk47e300State *stage, void *packet, f32 elapsed) {
  switch (stage->state) {
  case 0:
    stage->state = 1;
    stage->time = 0.0f;
    stage->duration = 6.5f;
    break;
  case 1: {
    f32 previous = stage->time;
    stage->time = stage->time + elapsed;
    if (stage->time >= stage->duration) {
      NextStatusStage((Unk0047c3c0Obj *)packet);
    } else if (previous < 0.5f && stage->time >= 0.5f) {
      GameAudio_PlaySfx(0x3e, 0, 0, 0);
      NewStatusRumbleBuzz(-1, g_unk00851108, 0.0f, 0);
    } else if (previous < 4.0f && stage->time >= 4.0f) {
      PlaySfx("Char_Icon_App", 0);
    }
    break;
  }
  }
}

struct IconDrawName;
#include "../nu2api/nu3d/nuhspecial.h"
// GLOBAL: LEGOBATMAN 0x00acb81c
extern char *g_unk00acb81c;
// GLOBAL: LEGOBATMAN 0x009cd764
extern i16 g_unk009cd764;
// GLOBAL: LEGOBATMAN 0x0093d7ac
extern f32 g_unk0093d7ac;
void FUN_0061f8f0(i32 id, IconDrawName *name, f32 x, f32 y, f32 z, f32 scale,
                  i32 special_index, f32 alpha_a, f32 alpha_b, i32 draw_icon,
                  NUHSPECIAL *special);
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha);

// FUNCTION: LEGOBATMAN 0x0047b790
void FUN_0047b790(Unk47e300State *stage, void *packet, i32 current) {
  f32 icon_alpha = 0.0f;
  f32 title_alpha;
  i32 sliding;
  if (current == 0 || stage->state <= 0) {
    return;
  }
  sliding = 1;
  if (stage->time < 0.5f) {
    title_alpha = stage->time * 2.0f;
  } else if (stage->time < 3.5) {
    title_alpha = 1.0f;
  } else if (stage->time < 4.0f) {
    icon_alpha = (stage->time - 3.5) * 2.0;
    title_alpha = 1.0f - icon_alpha;
  } else {
    title_alpha = 0.0f;
    if (stage->time < 6.0f) {
      icon_alpha = 1.0f;
    } else if (stage->time < 6.5) {
      icon_alpha = 1.0f - (stage->time - 6.0) * 2.0;
      sliding = 0;
    } else {
      return;
    }
  }
  if (icon_alpha > 0.0f) {
    FUN_0061f8f0(
        -1, NULL, 0.0f,
        (sliding ? (1.0f - NuSinApprox((i32)(icon_alpha * 16384.0f))) * -0.5f
                 : 0.0f) +
            0.225f,
        0.0f, 0.4f, 0x86, icon_alpha, icon_alpha, 1, NULL);
    SmartTextEx((char *)g_unk00a957f8[*(i32 *)(g_unk00acb81c - 0x48)], 0.0f,
                -0.1f, 1.0f, 0.5f, 0.5f, 0.5f, 0, (u8)g_unk00966b58,
                (u8)g_unk00966b5c, (u8)g_unk00ad1a08, 1.7f, 1, NULL, 0,
                (i32)(icon_alpha * 128.0f));
  }
  if (title_alpha > 0.0f) {
    FUN_0064c5d0(g_unk00a957f8[g_unk009cd764], g_unk009c61fc, 0.0f, 0.225f,
                 g_unk0093d7ac,
                 ((u32)(title_alpha * 255.0) << 24) |
                     ((u32)(u8)g_unk00ad1a08 << 16) |
                     ((u32)(u8)g_unk00966b5c << 8) | (u8)g_unk00966b58,
                 0);
  }
}

// FUNCTION: LEGOBATMAN 0x0047bad0
void FUN_0047bad0(i32 unused, StatusPacket64 *packet) {
  NextStatusStage(packet);
}

// FUNCTION: LEGOBATMAN 0x0047bae0
void FUN_0047bae0(Unk47e300State *stage, void *packet, f32 elapsed) {
  if (stage->state >= 0) {
    stage->time = elapsed + stage->time;
  }
  switch (stage->state) {
  case 0:
    g_unk009c61fc = 0;
    stage->time = 0.0f;
    stage->state = 1;
    stage->duration = 0.5f;
    break;
  case 1:
    g_unk009c61fc = 0;
    if (stage->time >= stage->duration) {
      stage->time = 0.0f;
      stage->state = 2;
      stage->duration = 0.5f;
    }
    break;
  case 2:
    g_unk009c61fc += (i16)((f64)elapsed * 65536.0 * 4.0);
    if (stage->time >= stage->duration) {
      GameAudio_PlaySfx(0x3f, 0, 0, 0);
      NewStatusRumbleBuzz(-1, g_unk00851108, 0.0f, 0);
      stage->time = 0.0f;
      stage->duration = 0.5f;
      stage->state = 3;
    }
    break;
  case 3:
    g_unk009c61fc = 0;
    if (stage->time >= stage->duration) {
      stage->time = 0.0f;
      stage->state = 4;
      stage->duration = 0.5f;
    }
    break;
  case 4:
    g_unk009c61fc += (i16)((f64)elapsed * 65536.0 * 4.0);
    if (stage->time >= stage->duration) {
      GameAudio_PlaySfx(0x3f, 0, 0, 0);
      NewStatusRumbleBuzz(-1, g_unk00851108, 0.0f, 0);
      stage->time = 0.0f;
      stage->duration = 0.5f;
      stage->state = 5;
    }
    break;
  case 5:
    g_unk009c61fc = 0;
    if (stage->time >= stage->duration) {
      stage->time = 0.0f;
      stage->state = 6;
      stage->duration = 0.5f;
    }
    break;
  case 6:
    g_unk009c61fc = 0;
    if (stage->time >= stage->duration) {
      stage->time = 0.0f;
      stage->state = 7;
      stage->duration = 0.5f;
    }
    break;
  case 7:
    g_unk009c61fc += (i16)((f64)elapsed * 65536.0 * 4.0);
    if (stage->time >= stage->duration) {
      NextStatusStage((Unk0047c3c0Obj *)packet);
    }
    break;
  }
}

struct Unk47c860Panel {
  u8 pad0[0xe];
  u8 on; // 0xe
  u8 pad0f;
};
struct Unk47c860World {
  u8 pad0[0x2b04];
  Unk47c860Panel *panels; // 0x2b04
};
struct nuhspecial_s;
struct Unk47be50Text {
  u32 pad0;
  i16 *id; // 0x04
};
struct CHEATENTRY_s {
  Unk47be50Text *text; // 0x00
  u8 pad04[0x18];
};
struct CHEATSYSTEM_s {
  CHEATENTRY_s *cheats;
};
struct Unk47be50Area {
  u8 pad0[0x86];
  i8 cheat; // 0x86
};
struct Unk47be50Packet {
  u8 pad0[0x20];
  Unk47be50Area *area; // 0x20
};
// GLOBAL: LEGOBATMAN 0x00960894
extern Unk47c860World *g_unk00960894;
// GLOBAL: LEGOBATMAN 0x00960af4
extern CHEATSYSTEM_s *CheatSystem;
// GLOBAL: LEGOBATMAN 0x00a95ff0
extern f32 g_unk00a95ff0;
// GLOBAL: LEGOBATMAN 0x009cd76c
extern i16 g_unk009cd76c;
float NuFmod(float a, float b);
i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y,
                             f32 scale_z, u16 rotate_x, u16 rotate_y,
                             u16 rotate_z, nuhspecial_s *special,
                             i32 rotate_order);

// STUB: LEGOBATMAN 0x0047be50
void FUN_0047be50(Unk47e300State *stage, Unk47be50Packet *packet, i32 current) {
  if (current == 0 || stage->state <= 0) {
    return;
  }
  f32 title_scale = 0.0f;
  f32 cheat_scale = 0.0f;
  f32 title_alpha = 0.0f;
  f32 cheat_alpha = 0.0f;
  f32 brick_scale = 1.0f;
  i32 title_angle = 0;
  i32 cheat_angle = 0;
  switch (stage->state) {
  case 1:
    brick_scale =
        1.0 -
        (NuSinApprox(0x4000 - (i32)(stage->time / stage->duration * -32768.0)) +
         1.0) *
            0.5;
    title_angle = 0;
    cheat_angle = 0;
    cheat_alpha = 0.0f;
    cheat_scale = 0.0f;
    title_alpha = 0.0f;
    title_scale = 0.0f;
    break;
  case 2:
    cheat_alpha =
        1.0 -
        (NuSinApprox(0x4000 - (i32)(stage->time / stage->duration * -32768.0)) +
         1.0) *
            0.5;
    cheat_angle = g_unk009c61fc;
    title_angle = 0;
    cheat_scale = cheat_alpha;
    title_alpha = 0.0f;
    title_scale = 0.0f;
    break;
  case 3:
    cheat_alpha = 1.0f;
    title_angle = 0;
    cheat_scale = 1.0f;
    cheat_angle = 0;
    title_alpha = 0.0f;
    title_scale = 0.0f;
    break;
  case 4:
    cheat_alpha = 1.0f;
    cheat_scale = 1.0f;
    title_alpha =
        1.0 -
        (NuSinApprox(0x4000 - (i32)(stage->time / stage->duration * -32768.0)) +
         1.0) *
            0.5;
    cheat_angle = 0;
    title_angle = (u16)-g_unk009c61fc;
    title_scale = title_alpha;
    break;
  case 5:
    cheat_alpha = 1.0f;
    title_angle = 0;
    cheat_scale = 1.0f;
    cheat_angle = 0;
    title_alpha = 1.0f;
    title_scale = 1.0f;
    break;
  case 6:
    title_alpha = 1.0f;
    title_angle = 0;
    title_scale = 1.0f;
    cheat_angle = 0;
    cheat_alpha = 1.0f;
    cheat_scale = 1.0f;
    brick_scale =
        NuSinApprox((i32)(stage->time / stage->duration * 32768.0)) * 0.25 +
        1.0;
    break;
  case 7:
    title_alpha =
        1.0 - (1.0 - (NuSinApprox(0x4000 - (i32)(stage->time / stage->duration *
                                                 -32768.0)) +
                      1.0) *
                         0.5);
    cheat_angle = g_unk009c61fc;
    title_angle = (u16)-g_unk009c61fc;
    cheat_alpha = title_alpha;
    title_scale = title_alpha;
    cheat_scale = title_alpha;
    brick_scale = title_alpha;
    break;
  }
  FUN_0064c5d0(
      g_unk00a957f8[*CheatSystem->cheats[packet->area->cheat].text->id],
      cheat_angle, 0.0f, cheat_scale * g_unk00966b50, cheat_scale,
      ((u32)(cheat_alpha * 255.0) << 24) | ((u32)(u8)g_unk00ad1a08 << 16) |
          ((u32)(u8)g_unk00966b5c << 8) | (u8)g_unk00966b58,
      0);
  u16 rotation = (u16)(NuFmod(g_unk00a95ff0, 4.0f) * 0.25 * 65536.0);
  DrawPanel3DObjectNoAlpha(0.0f, 0.0f, 1.0f, brick_scale, brick_scale,
                           brick_scale,
                           (u16)(NuSinApprox(rotation * 2) * 1820.0), rotation,
                           0, (nuhspecial_s *)(g_unk00960894->panels + 180), 2);
  FUN_0064c5d0(g_unk00a957f8[g_unk009cd76c], title_angle, 0.0f,
               title_scale * -g_unk00966b50, title_scale,
               ((u32)(title_alpha * 255.0) << 24) |
                   ((u32)(u8)g_unk00ad1a08 << 16) |
                   ((u32)(u8)g_unk00966b5c << 8) | (u8)g_unk00966b58,
               0);
}

struct Unk0047c3c0Obj {
  char pad0[0x28];
  u32 *total;
  char pad2c[0x90 - 0x2c];
  u32 f90;
  u32 f94;
};
void NextStatusStage(struct StatusPacket64 *packet);

// FUNCTION: LEGOBATMAN 0x0047c3c0
void FUN_0047c3c0(i32 unused, Unk0047c3c0Obj *obj) {
  IncreaseScore(obj->total, obj->f90 + obj->f94, 0);
  obj->f90 = 0;
  obj->f94 = 0;
  NextStatusStage(obj);
}

// GLOBAL: LEGOBATMAN 0x00ad1270
extern i32 g_unk00ad1270;
// GLOBAL: LEGOBATMAN 0x009c6230
extern i32 g_unk009c6230;

// FUNCTION: LEGOBATMAN 0x0047c410
void FUN_0047c410(Unk0047a600Stage *stage, StatusPacket64 *packet, f32 dt) {
  switch (stage->step) {
  case 0:
    stage->f24 = 0.0f;
    stage->step = 1;
    stage->f28 = 1.5f;
    g_unk00ad1270 = 1;
    g_unk009c61fc = 0;
    break;
  case 1: {
    f32 previous = stage->f24;
    stage->f24 += dt;
    g_unk00ad1270 = 1;
    if (previous <= 0.5f && stage->f24 >= 0.5f) {
      if (packet->kind->type == 0x17 && packet->challenge == 3 ||
          packet->kind->type == 0x1a && packet->mission == 3) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      } else {
        GameAudio_PlaySfx(0x3e, 0, 0, 0);
      }
    }
    if (stage->f24 >= stage->f28) {
      stage->step = 2;
      if (packet->kind->type == 0x17 && packet->challenge == 3) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      } else if (packet->kind->type == 0x1a && packet->mission == 3) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      } else {
        GameAudio_PlaySfx(0x3e, 0, 0, 0);
      }
    }
    g_unk009c61fc += (u16)(dt * 65536.0 * 8.0);
    break;
  }
  case 2: {
    g_unk009c6230 = 0;
    g_unk009c61fc = 0;
    g_unk00ad1270 = 1;
    for (i32 i = 0; i < 2; i++) {
      u32 remaining = packet->remaining[i];
      if (remaining > 0) {
        i32 rate = 40;
        u32 threshold = 100;
        while (packet->remaining[i] >= threshold) {
          threshold *= 10;
          rate *= 10;
        }
        i32 amount = (i32)((f32)rate * dt);
        if ((u32)amount > remaining) {
          amount = remaining;
        } else if (amount < 1) {
          amount = 1;
        }
        packet->remaining[i] = remaining - amount;
        IncreaseScore(packet->score, amount, 0);
        if (packet->remaining[i] == 0) {
          g_unk009c6230++;
        }
      } else {
        g_unk009c6230++;
      }
    }
    PlaySfx("PickupCoin", 0);
    if (g_unk009c6230 == 2) {
      stage->step = 3;
      stage->f24 = 0.0f;
      stage->f28 = 1.0f;
      if (packet->collected[0] + packet->collected[1] == 0) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
        NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
      } else {
        PlaySfx("Shop_BuyCheat", 0);
        NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
      }
    }
    break;
  }
  case 3:
    stage->f24 += dt;
    g_unk00ad1270 = 1;
    if (stage->f24 >= stage->f28) {
      stage->f24 = 0.0f;
      stage->step = 4;
      stage->f28 = 0.5f;
    }
    break;
  case 4: {
    f32 now = stage->f24 + dt;
    stage->f24 = now;
    g_unk009c61fc += (u16)(dt * 65536.0 * 4.0);
    if (now >= stage->f28) {
      NextStatusStage(packet);
    }
    break;
  }
  }
}

struct Unk47c860Player {
  u32 pad0[10];
  u32 *total; // 0x28
  u32 pad2c[(0x90 - 0x2c) / 4];
  u32 score[2]; // 0x90
  u32 pad98[(0xb0 - 0x98) / 4];
  u8 flag[2]; // 0xb0
};

// GLOBAL: LEGOBATMAN 0x009437f0
extern f32 g_unk009437f0;
// GLOBAL: LEGOBATMAN 0x009437f4
extern f32 g_unk009437f4;
// GLOBAL: LEGOBATMAN 0x009437f8
extern f32 g_unk009437f8;
// GLOBAL: LEGOBATMAN 0x00943800
extern f32 g_unk00943800;
// GLOBAL: LEGOBATMAN 0x00943804
extern f32 g_unk00943804;
// GLOBAL: LEGOBATMAN 0x00965308
extern f32 g_unk00965308;
// GLOBAL: LEGOBATMAN 0x0096530c
extern f32 g_unk0096530c;
// GLOBAL: LEGOBATMAN 0x00965310
extern f32 g_unk00965310;
// GLOBAL: LEGOBATMAN 0x00ad7290
extern f32 g_unk00ad7290;
// GLOBAL: LEGOBATMAN 0x009cd910
extern i16 g_unk009cd910;

i32 DrawPanel3DObject(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y,
                      f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                      void *special, i32 rotate_order, f32 alpha);
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
              u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
void Text_MakeScore(u32 score, char *text);

// FUNCTION: LEGOBATMAN 0x0047c860
void FUN_0047c860(Unk47e300State *stage, Unk47c860Player *packet, i32 current) {
  f32 players_scale = 0.0f;
  f32 total_scale = 0.0f;
  f32 total_ratio = 0.0f;
  f32 title_alpha = 1.0f;
  f32 y_offset = g_unk0094380c;
  u16 title_angle = 0;
  f32 players_y;
  f32 blend;
  i32 player;
  char text[8];
  if (current == 0) {
    return;
  }
  switch (stage->state) {
  case 0:
    title_alpha = 0.0f;
    break;
  case 1:
    if (stage->time < 0.5f) {
      total_scale =
          1.0 -
          (NuSinApprox(0x4000 - (i32)((stage->time + stage->time) * -32768.0)) +
           1.0) *
              0.5;
      title_angle = g_unk009c61fc;
      players_scale = 0.0f;
    } else if (stage->time < 1.0f) {
      total_scale = 1.0f;
      players_scale =
          1.0 -
          (NuSinApprox(0x4000 - (i32)(((stage->time - 0.5) * 2.0) * -32768.0)) +
           1.0) *
              0.5;
      title_angle = 0;
    } else {
      total_scale = 1.0f;
      players_scale = 1.0f;
      title_angle = 0;
    }
    title_alpha = stage->time;
    blend = stage->time / stage->duration;
    blend = 1.0 - (NuSinApprox(0x4000 - (i32)(blend * -32768.0)) + 1.0) * 0.5;
    y_offset =
        (g_unk00943808 - g_unk0094380c) * blend + g_unk0094380c + g_unk009437f4;
    break;
  case 2:
    title_angle = 0;
    y_offset = (g_unk00943808 - g_unk0094380c) + g_unk0094380c + g_unk009437f4;
    players_scale = 1.0f;
    total_scale = 1.0f;
    break;
  case 3:
    title_angle = 0;
    y_offset = (g_unk00943808 - g_unk0094380c) + g_unk0094380c + g_unk009437f4;
    players_scale = 1.0f;
    total_scale = 1.0f;
    total_ratio = stage->time / stage->duration;
    break;
  case 4:
    title_angle = g_unk009c61fc;
    title_alpha = 1.0f - stage->time;
    players_scale =
        1.0 -
        (NuSinApprox(0x4000 -
                     (i32)((1.0f - stage->time / stage->duration) * -32768.0)) +
         1.0) *
            0.5;
    total_scale = players_scale;
    blend = stage->time / stage->duration;
    blend =
        1.0 -
        (NuSinApprox(0x4000 - (i32)((1.0f - blend) * -32768.0)) + 1.0) * 0.5;
    y_offset =
        (g_unk00943808 - g_unk0094380c) * blend + g_unk0094380c + g_unk009437f4;
    break;
  }
  if (stage->state <= 0) {
    return;
  }
  players_y = y_offset - (f64)0.01f;
  for (player = 0; player < 2; player++) {
    f32 alpha;
    f32 coin_x;
    f32 text_x;
    u32 coins;
    i32 object_index;
    if (packet->flag[player] != 0) {
      alpha = 1.0f;
    } else {
      alpha = title_alpha * 0.25;
    }
    coins = packet->score[player];
    object_index = coins >= 10000  ? 0xbc
                   : coins >= 1000 ? 0xa2
                   : coins >= 100  ? 0x9a
                                   : 0x92;
    if (player == 0) {
      coin_x = -g_unk009437f0;
      text_x = -g_unk009437f8;
    } else {
      coin_x = g_unk009437f0;
      text_x = g_unk009437f8;
    }
    if (g_unk00960894->panels[object_index].on != 0) {
      DrawPanel3DObject(coin_x, y_offset - (f64)0.04f, 1.0f, g_unk00943800,
                        g_unk00943800, g_unk00943800, 0, 0, 0,
                        &g_unk00960894->panels[object_index], 0, alpha);
    }
    Text_MakeScore(packet->score[player], text);
    FUN_0064c5d0(text, 0, (player != 0 ? 0.12f : -0.12f) + text_x, players_y,
                 g_unk00943804 + (f64)0.13f,
                 PACK_COLOUR((u8)(alpha * 255.0), (u8)g_unk00ad1a08,
                             (u8)g_unk00966b5c, (u8)g_unk00966b58),
                 player != 0 ? 8 : 2);
  }
  if (stage->state == 3) {
    char total[32];
    f64 size;
    f32 grow;
    f32 shrink;
    f32 coin_scale;
    f32 coin_size;
    Text_MakeScore(*packet->total, total);
    size = g_unk00965308 * players_scale * total_scale * 1.5;
    grow = 1.0f + total_ratio * 0.5;
    grow = grow * size;
    shrink = 1.0f - total_ratio * 0.5;
    shrink = shrink * size;
    Text3DEx(total, 0.0f, 0.0f, 1.0f, shrink, shrink, shrink, 0,
             (u8)g_unk00966b58, (u8)g_unk00966b5c, (u8)g_unk00ad1a08,
             (u8)(i32)((1.0f - total_ratio) * 128.0));
    Text3DEx(total, 0.0f, 0.0f, 1.0f, grow, grow, grow, 0, (u8)g_unk00966b58,
             (u8)g_unk00966b5c, (u8)g_unk00ad1a08,
             (u8)(i32)((1.0f - total_ratio) * 128.0));
    coin_scale = total_scale * 1.5;
    coin_size =
        g_unk0096530c * coin_scale * NuSinApprox((i32)(title_alpha * 16384.0));
    if (g_unk00960894->panels[g_unk00965318].on != 0) {
      DrawPanel3DObject(-(g_unk00ad7290 * 0.5) - coin_scale * g_unk00965310,
                        0.0f, 1.0f, coin_size, coin_size, coin_size, 0, 0, 0,
                        &g_unk00960894->panels[g_unk00965318], 0, 1.0f);
    }
    if (g_unk00960894->panels[g_unk0096531c].on != 0) {
      DrawPanel3DObject(coin_scale * g_unk00965310 + g_unk00ad7290 * 0.5, 0.0f,
                        1.0f, coin_size, coin_size, coin_size, 0, 0, 0,
                        &g_unk00960894->panels[g_unk0096531c], 0, 1.0f);
    }
  } else {
    FUN_00635e30(*packet->total, 0.0f, total_scale * 1.5, 1, title_alpha,
                 g_unk00966b58, g_unk00966b5c, g_unk00ad1a08);
  }
  if (title_alpha < 0.0f) {
    title_alpha = 0.0f;
  } else if (title_alpha > 1.0f) {
    title_alpha = 1.0f;
  }
  FUN_0064c5d0(g_unk00a957f8[g_unk009cd910], title_angle, 0.0f,
               total_scale * g_unk00966b50, total_scale,
               PACK_COLOUR((u32)(title_alpha * 255.0), (u8)g_unk00ad1a08,
                           (u8)g_unk00966b5c, (u8)g_unk00966b58),
               0);
}

// FUNCTION: LEGOBATMAN 0x0047d280
void FUN_0047d280(i32 unused, StatusPacket64 *packet) {
  if (g_unk009c59cc[0x7bd6] <= 0x3c) {
    NextStatusStage(packet);
  }
}

struct Unk47d2a0Packet {
  u8 pad0[0x28];
  u32 *total; // 0x28
  u8 pad2c[0xbc - 0x2c];
  u8 flags; // 0xbc
  u8 padbd[0xcc - 0xbd];
  u8 displayed; // 0xcc
  u8 padcd[0x140 - 0xcd];
  i16 messages[1]; // 0x140
};
void Text_MakeScore(u32 score, char *text);
void *AddGameMessage(char *text, nuvec_s *position, float scale,
                     nuvec_s *target_position, float target_scale,
                     unsigned char red, unsigned char green, unsigned char blue,
                     u32 flags, float duration);

// FUNCTION: LEGOBATMAN 0x0047d2a0
void FUN_0047d2a0(Unk47e300State *stage, Unk47d2a0Packet *packet, f32 elapsed) {
  f32 previous = stage->time;
  char text[256];
  nuvec_s position;
  f32 accumulated = elapsed + stage->time;
  stage->time = accumulated;
  switch (stage->state) {
  case 0:
    g_unk009c61fc = 0;
    stage->time = g_unk00ad1278 = 0.0f;
    stage->state = 1;
    stage->duration = 0.5f;
    break;
  case 1:
    g_unk009c61fc = 0;
    if (stage->duration <= accumulated) {
      stage->time = 0.0f;
      stage->state = 2;
      stage->duration = 0.5f;
    }
    break;
  case 2:
    g_unk009c61fc += (i16)((f64)elapsed * 65536.0 * 4.0);
    if (stage->duration <= accumulated) {
      GameAudio_PlaySfx(0x3f, 0, 0, 0);
      NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
      stage->time = 0.0f;
      stage->duration = 0.5f;
      stage->state = 3;
    }
    break;
  case 3:
    g_unk009c61fc = 0;
    if (stage->duration <= accumulated) {
      stage->time = 0.0f;
      stage->state = 4;
      stage->duration = 0.5f;
    }
    break;
  case 4:
    g_unk009c61fc += (i16)((f64)elapsed * 65536.0 * 4.0);
    if (stage->duration <= accumulated) {
      stage->time = 0.0f;
      stage->state = 5;
      stage->duration = 0.5f;
    }
    break;
  case 5:
    g_unk009c61fc = 0;
    if (stage->duration <= accumulated) {
      stage->time = 0.0f;
      stage->state = 6;
      stage->duration = 2.5f;
    }
    break;
  case 6:
    g_unk009c61fc = 0;
    if (stage->duration <= accumulated) {
      if (packet->displayed < g_unk009c59cc[0x7bd6]) {
        stage->time = 0.0f;
        stage->duration = 2.5f;
        stage->state = 6;
      } else {
        stage->time = 0.0f;
        stage->duration = 0.5f;
        stage->state = 7;
      }
    } else if (previous == 0.0f) {
      i16 message_id;
      char *message;
      GameAudio_PlaySfx(0x3f, 0, 0, 0);
      NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
      packet->displayed++;
      position.x = 0.0f;
      position.y = 0.0375f;
      position.z = 1.0f;
      message_id = packet->messages[packet->displayed];
      if (message_id == g_unk009cd6ec || message_id == g_unk009cd6f0) {
        NuStrCpy(text, (char *)g_unk00a957f8[message_id]);
        NuStrCat(text, " - ");
        NuStrCat(
            text,
            (char *)g_unk00a957f8[(packet->flags & 0x40) != 0 ? g_unk009cd8dc
                                                              : g_unk009cd8d8]);
        message = text;
      } else {
        message = (char *)g_unk00a957f8[message_id];
      }
      AddGameMessage(message, &position, 0.7f, &position, 0.7f, 255, 0, 127,
                     0x4020, 2.0f);
      if (packet->displayed > 60) {
        IncreaseScore(packet->total, 100000, 0);
        g_unk009cca78 = 1.5f;
        PlaySfx("Shop_BuyCheat", 0);
        Text_MakeScore(100000, text);
        AddFancyMessage(text, 0.0f, -g_unk00943808, 0.5f, 1.25f, 0, 0);
      }
    }
    break;
  case 7:
    g_unk009c61fc = 0;
    if (stage->duration <= accumulated) {
      stage->state = 8;
      stage->time = 0.0f;
      stage->duration = 0.5f;
    }
  case 8:
    g_unk009c61fc += (i16)((f64)elapsed * 65536.0 * 4.0);
    if (stage->time >= stage->duration) {
      NextStatusStage((StatusPacket64 *)packet);
    }
    break;
  }
}

struct Unk47d990Packet {
  u8 pad0[0x28];
  i32 *total; // 0x28
  u8 pad2c[0xa0];
  u8 displayed; // 0xcc
};
// GLOBAL: LEGOBATMAN 0x009cd7a4
extern i16 g_unk009cd7a4;
// GLOBAL: LEGOBATMAN 0x009cd7a8
extern i16 g_unk009cd7a8;
// GLOBAL: LEGOBATMAN 0x00ab0930
extern i32 GOLDBRICKPOINTS;
void FUN_0064c930(i32 current, i32 total, f32 x, f32 y, u16 angle, f32 scale,
                  u32 colour, f32 animation, f32 animation_duration);

// FUNCTION: LEGOBATMAN 0x0047d990
void FUN_0047d990(Unk47e300State *stage, Unk47d990Packet *packet, i32 current) {
  if (current == 0 || stage->state <= 0) {
    return;
  }
  f32 brick_scale = 0.0f;
  f32 count_scale = 0.0f;
  f32 title_scale = 0.0f;
  f32 count_alpha = 0.0f;
  f32 title_alpha = 0.0f;
  i32 count_angle = 0;
  i32 title_angle = 0;
  switch (stage->state) {
  case 1:
    brick_scale =
        1.0 -
        (NuSinApprox(0x4000 - (i32)(stage->time / stage->duration * -32768.0)) +
         1.0) *
            0.5;
    count_angle = 0;
    title_angle = 0;
    title_alpha = 0.0f;
    title_scale = 0.0f;
    count_alpha = 0.0f;
    count_scale = 0.0f;
    break;
  case 2:
    brick_scale = 1.0f;
    title_alpha =
        1.0 -
        (NuSinApprox(0x4000 - (i32)(stage->time / stage->duration * -32768.0)) +
         1.0) *
            0.5;
    title_angle = g_unk009c61fc;
    count_angle = 0;
    title_scale = title_alpha;
    count_alpha = 0.0f;
    count_scale = 0.0f;
    break;
  case 3:
    brick_scale = 1.0f;
    count_angle = 0;
    title_alpha = 1.0f;
    title_angle = 0;
    title_scale = 1.0f;
    count_alpha = 0.0f;
    count_scale = 0.0f;
    break;
  case 4:
    brick_scale = 1.0f;
    title_alpha = 1.0f;
    title_scale = 1.0f;
    count_alpha =
        1.0 -
        (NuSinApprox(0x4000 - (i32)(stage->time / stage->duration * -32768.0)) +
         1.0) *
            0.5;
    title_angle = 0;
    count_angle = (u16)-g_unk009c61fc;
    count_scale = count_alpha;
    break;
  case 5:
    brick_scale = 1.0f;
    count_angle = 0;
    title_alpha = 1.0f;
    title_angle = 0;
    title_scale = 1.0f;
    count_alpha = 1.0f;
    count_scale = 1.0f;
    break;
  case 6:
  case 7:
    title_alpha = 1.0f;
    count_angle = 0;
    title_scale = 1.0f;
    title_angle = 0;
    count_alpha = 1.0f;
    count_scale = 1.0f;
    if (stage->time < 0.5f) {
      brick_scale =
          NuSinApprox((i32)(stage->time / 0.5f * 32768.0)) * 0.25 + 1.0;
    } else {
      brick_scale = 1.0f;
    }
    break;
  case 8:
    count_alpha =
        1.0 - (1.0 - (NuSinApprox(0x4000 - (i32)(stage->time / stage->duration *
                                                 -32768.0)) +
                      1.0) *
                         0.5);
    title_angle = g_unk009c61fc;
    count_angle = (u16)-g_unk009c61fc;
    title_alpha = count_alpha;
    count_scale = count_alpha;
    title_scale = count_alpha;
    brick_scale = count_alpha;
    break;
  }
  i32 displayed = packet->displayed;
  if (displayed > 1) {
    FUN_0064c5d0(g_unk00a957f8[g_unk009cd7a8], title_angle, 0.0f,
                 title_scale * g_unk00966b50, title_scale,
                 ((u32)(title_alpha * 255.0) << 24) | 0xc8ff, 0);
  } else {
    FUN_0064c5d0(g_unk00a957f8[g_unk009cd7a4], title_angle, 0.0f,
                 title_scale * g_unk00966b50, title_scale,
                 ((u32)(title_alpha * 255.0) << 24) | 0xc8ff, 0);
  }
  u16 rotation = (u16)(NuFmod(g_unk00a95ff0, 4.0f) * 0.25 * 65536.0);
  DrawPanel3DObjectNoAlpha(0.0f, 0.0f, 1.0f, brick_scale, brick_scale,
                           brick_scale,
                           (u16)(NuSinApprox(rotation * 2) * 1820.0), rotation,
                           0, (nuhspecial_s *)(g_unk00960894->panels + 181), 2);
  if (stage->state == 6 && stage->time < 1.0f) {
    FUN_0064c930(displayed, GOLDBRICKPOINTS, 0.0f, -g_unk00966b50 * count_scale,
                 count_angle, count_scale, 0xbf00c8ff, stage->time, 1.0f);
  } else {
    FUN_0064c930(displayed, GOLDBRICKPOINTS, 0.0f, -g_unk00966b50 * count_scale,
                 count_angle, count_scale,
                 ((u32)(count_alpha * 255.0) << 24) | 0xc8ff, 0.0f, 0.0f);
  }
  if (g_unk009c59cc[0x7bd6] > 0x3c) {
    static const f32 phase = 1.0f;
    FUN_00635e30(*packet->total,
                 (g_unk00943808 - g_unk0094380c) * title_alpha + g_unk0094380c,
                 g_unk009cca78, 1, phase, 0xff, 0xbf, 0);
  }
}

struct HubPad { // size 0x60
  u32 pressed;
  u32 unk4;
  u32 left;
  u32 rest[21];
};
struct Unk47e030Area {
  u8 pad0[0x7c];
  u8 flags; // 0x7c
};
struct Unk47e030Packet {
  u8 pad0[0x20];
  Unk47e030Area *area; // 0x20
  u8 pad24[0xb0 - 0x24];
  u8 active[2]; // 0xb0
  u8 challenge; // 0xb2
  u8 mission;   // 0xb3
  u8 padb4[0xbc - 0xb4];
  u32 flags; // 0xbc
  u8 padc0[0xc8 - 0xc0];
  u8 choice; // 0xc8
  u8 padc9[0x12a - 0xc9];
  i16 next_area; // 0x12a
};
struct Unk47e030Save {
  u8 complete;
  u8 pad1[11];
};

// GLOBAL: LEGOBATMAN 0x00a96390
extern HubPad HubPads[2];
// GLOBAL: LEGOBATMAN 0x0095f740
extern u32 g_unk0095f740;
// GLOBAL: LEGOBATMAN 0x0095f744
extern u32 g_unk0095f744;
// GLOBAL: LEGOBATMAN 0x0095f778
extern u32 g_unk0095f778;
// GLOBAL: LEGOBATMAN 0x00ad1884
extern i32 g_unk00ad1884;

// FUNCTION: LEGOBATMAN 0x0047e030
void FUN_0047e030(Unk47e300State *ctx, Unk47e030Packet *packet, f32 elapsed) {
  i32 selected = 0;
  i32 moved_up = 0;
  i32 moved_down = 0;
  if (ctx->state == 0) {
    ctx->time = elapsed + ctx->time;
    g_unk00ad1270 = 1;
    if (ctx->time >= 0.5f) {
      for (i32 i = 0;
           i < 2 && selected == 0 && moved_up == 0 && moved_down == 0; i++) {
        HubPad *pad = &HubPads[i];
        if (packet->active[i] != 0) {
          if (pad->pressed & g_unk0095f778) {
            selected = 1;
          } else if ((!(packet->flags & 0x40) && (packet->flags & 8) &&
                      (packet->next_area == -1 ||
                       (packet->area->flags & 2) != 0 ||
                       ((Unk47e030Save *)(g_unk009c59cc +
                                          0x77da))[packet->next_area]
                               .complete != 0)) ||
                     (packet->flags & 0x100) || packet->challenge != 0 ||
                     packet->mission != 0) {
            if (g_unk00ad1884 > 0 && ((pad->left & g_unk0095f740) ||
                                      (pad->pressed & g_unk0095f740))) {
              GameAudio_PlaySfx(0x42, NULL, 0, 0);
              g_unk00ad1884--;
              moved_up = 1;
            } else if (g_unk00ad1884 < 1 && ((pad->left & g_unk0095f744) ||
                                             (pad->pressed & g_unk0095f744))) {
              GameAudio_PlaySfx(0x42, NULL, 0, 0);
              g_unk00ad1884++;
              moved_down = 1;
            }
          }
        }
      }
      if (selected != 0) {
        if ((packet->flags & 8) && packet->next_area != -1 &&
            !(packet->area->flags & 2) &&
            ((Unk47e030Save *)(g_unk009c59cc + 0x77da))[packet->next_area]
                    .complete == 0) {
          packet->choice = 1;
        } else {
          packet->choice = (u8)g_unk00ad1884;
        }
        GameAudio_PlaySfx(0x43, NULL, 0, 0);
        ctx->time = 0.0f;
        ctx->state = 1;
        ctx->duration = 0.5f;
      }
    }
  } else if (ctx->state == 1) {
    f32 t = elapsed + ctx->time;
    ctx->time = t;
    if (ctx->time > ctx->duration) {
      NextStatusStage((Unk0047c3c0Obj *)packet);
    }
  }
}

// STUB: LEGOBATMAN 0x0047e300
void FUN_0047e300(Unk47e300State *ctx, Unk47e300Player *player, i32 active) {
  f32 x;
  f32 y;
  if (active == 0) {
    return;
  }
  switch (ctx->state) {
  case -1:
    break;
  case 0:
    if (ctx->time < 0.5f) {
      x = NuSinApprox((i32)(ctx->time * 2.0f * 16384.0));
      FUN_0064f500(player, 0, x);
    } else {
      FUN_0064f500(player, 1, 1.0f);
      x = 1.0f;
      DrawPlayerIconPrompts(player->prompt0, g_unk009cd8bc, 1.0f, -1, -1, -1,
                            -1, player->prompt1, g_unk009cd8bc, 1.0f, -1, -1,
                            -1, -1);
    }
    y = NuSinApprox((i32)(x * 16384.0));
    if (x > 0.0f ? 1 : 0) {
      g_unk00ad1280 = 0.0f;
      y = (f32)(y * (f64)0.2f);
      g_unk00ad1274 = ((u8 *)g_unk009c59cc)[player->chr->index * 12 + 0x77dd];
      FUN_0064e8a0(-0.62f, -0.65f, 1.1f, y, y,
                   ((u8 *)g_unk009c59cc)[player->chr->index * 12 + 0x77dd],
                   player, 0.0f);
      FUN_00650790(0.65f, -0.65f, 1.1f, y, y,
                   ((u8 *)g_unk009c59cc)[g_unk00ad12b4 + 0x7bdc], player, 0.0f,
                   g_unk00ad12b4);
      FUN_00635e30(*player->total,
                   (g_unk00943808 - g_unk0094380c) + g_unk0094380c, 1.0f, 1, x,
                   g_unk00966b58, g_unk00966b5c, g_unk00ad1a08);
    }
    break;
  case 1:
  case 2:
    x = 1.0f - NuSinApprox((i32)(ctx->time / ctx->duration * 16384.0));
    FUN_0064f500(player, 0, x);
    y = NuSinApprox((i32)(x * 16384.0));
    if (x > 0.0f ? 1 : 0) {
      y = (f32)(y * (f64)0.2f);
      g_unk00ad1274 = ((u8 *)g_unk009c59cc)[player->chr->index * 12 + 0x77dd];
      FUN_0064e8a0(-0.62f, -0.65f, 1.1f, y, y,
                   ((u8 *)g_unk009c59cc)[player->chr->index * 12 + 0x77dd],
                   player, 0.0f);
      FUN_00650790(0.65f, -0.65f, 1.1f, y, y,
                   ((u8 *)g_unk009c59cc)[g_unk00ad12b4 + 0x7bdc], player, 0.0f,
                   g_unk00ad12b4);
      FUN_00635e30(*player->total,
                   (g_unk00943808 - g_unk0094380c) + g_unk0094380c, 1.0f, 1, x,
                   g_unk00966b58, g_unk00966b5c, g_unk00ad1a08);
    }
    break;
  default:
    return;
  }
}
