// batman/, file unknown: inline virtuals of the level-object classes,
// emitted between 0x4f6c80 and 0x4f7530 (before LoadPerm2).

#include "../gameapi/apiobject_load.h"
#include "../gameapi/cutscene/cutscene_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "batman_types.h"
#include "leveldata_unk.h"
#include <string.h>

struct SpecialSlot {
  u32 v[3];
};
extern void *g_unk009ccedc;
extern SpecialSlot g_unk009ccee0[2];
extern char g_unk009440e8[2][0x20];
extern "C" int NuSpecialFind(void *scene, SpecialSlot *out, char *name,
                             int flag);

struct SpecialE {
  f32 f0, f1, f2, pad0c, f4, f5, f6, pad1c;
  i32 i20;
  f32 f24;
  i32 i28, i2c, i30, i34, i38;
  f32 f3c;
  i32 i40;
  char pad44[0xc];
};
struct SpecialInit {
  char pad0[0x10];
  SpecialE e[16];
  char pad510[4];
  f32 f514, f518, f51c, f520, f524, f528, f52c, f530, f534, f538, f53c, f540,
      f544;
  SpecialInit();
};
extern f32 g_unk008515b0, g_unk00851108, g_unk0085d410, g_unk0085d418,
    g_unk0085d41c, g_unk00859ad4, g_unk00944260;

struct ClearView2 {
  i32 i0;
  char pad4[8];
  char a[0x22c];
  char pad238[0x258 - 0x238];
  char b[0x22c];
  i32 i484;
  void Clear();
};

// FUNCTION: LEGOBATMAN 0x004f4450
i32 Unk_004f4450(i32 a, i32 b) { return b; }

// FUNCTION: LEGOBATMAN 0x004f4460
void Unk_004f4460(void) {}

// FUNCTION: LEGOBATMAN 0x004f4470
void ClearView2::Clear() {
  memset(b, 0, 0x22c);
  i0 = 0;
  i484 = 0;
  memset(a, 0, 0x22c);
}

struct Unk_004f44c0_s {
  u8 unk_00[0x10];
  char name[1]; // 0x10
  void SetName(const char *src);
};

// FUNCTION: LEGOBATMAN 0x004f44c0
void Unk_004f44c0_s::SetName(const char *src) { NuStrCpy(name, src); }

struct Unk_004f44e0_s {
  u8 unk_00[0x4];
  i32 field_04; // 0x4
  u8 unk_08[0x1c];
  i32 field_24; // 0x24
  Unk_004f44e0_s();
};

// FUNCTION: LEGOBATMAN 0x004f44e0
Unk_004f44e0_s::Unk_004f44e0_s() {
  field_04 = 0;
  field_24 = 0;
}

struct Unk_004f44f0_s {
  f32 v00[3]; // 0x00
  u8 pad0c[0x10 - 0x0c];
  f32 f10, f14, f18; // 0x10
  u8 pad1c[0x20 - 0x1c];
  i32 f20;           // 0x20
  f32 f24;           // 0x24
  i32 f28, f2c, f30; // 0x28
  i32 f34, f38;      // 0x34
  f32 f3c;           // 0x3c
  i32 f40;           // 0x40
  Unk_004f44f0_s();
};

// FUNCTION: LEGOBATMAN 0x004f44f0
Unk_004f44f0_s::Unk_004f44f0_s() {
  v00[0] = v00[1] = v00[2] = 0.0f;
  f20 = 0;
  f18 = 0.0f;
  f28 = 0;
  f14 = 0.0f;
  f2c = -1;
  f10 = 0.0f;
  f30 = 0;
  f34 = 0;
  f24 = 20.0f;
  f38 = -1;
  f3c = 1.0f;
  f40 = 0;
}

// FUNCTION: LEGOBATMAN 0x004f4540
SpecialInit::SpecialInit() {
  f32 zero = 0.0f;
  f32 twenty = 20.0f;
  f32 one = 1.0f;
  SpecialE *p = e;
  i32 i = 15;
  do {
    p->i20 = 0;
    p->f2 = zero;
    p->i28 = 0;
    p->f1 = zero;
    p->i2c = -1;
    p->f0 = zero;
    p->i30 = 0;
    p->f6 = zero;
    p->i34 = 0;
    p->f5 = zero;
    p->i38 = -1;
    p->f4 = zero;
    p->i40 = 0;
    p->f24 = twenty;
    p->f3c = one;
    p++;
  } while (--i >= 0);
  f518 = g_unk0085d41c;
  f51c = g_unk0085d418;
  f520 = g_unk00851108;
  f524 = g_unk0085d410;
  f514 = one;
  f528 = g_unk00944260;
  f52c = g_unk00859ad4;
  f530 = one;
  f540 = one;
  f534 = zero;
  f538 = zero;
  f53c = zero;
  f544 = zero;
}

// FUNCTION: LEGOBATMAN 0x004f4650
void ClearSpecialSlots(void) {
  g_unk009ccee0[0].v[0] = 0;
  g_unk009ccee0[0].v[1] = 0;
  g_unk009ccee0[0].v[2] = 0;
  g_unk009ccee0[1].v[0] = 0;
  g_unk009ccee0[1].v[1] = 0;
  g_unk009ccee0[1].v[2] = 0;
}

extern char g_unk0094409c[];
extern "C" void *_NuGScnRead(u32 *p, i32 a, char *name);

// FUNCTION: LEGOBATMAN 0x004f4680
i32 FUN_004f4680(u32 *p, i32 a) {
  *p = (*p + 3) & ~3;
  void *s = _NuGScnRead(p, a, g_unk0094409c);
  g_unk009ccedc = s;
  return s != 0;
}

// FUNCTION: LEGOBATMAN 0x004f46c0
void FindSpecialSlots(void) {
  SpecialSlot *out = g_unk009ccee0;
  i32 name = (i32)g_unk009440e8;
  for (; name < (i32)g_unk009440e8 + 0x40; name += 0x20, out++) {
    memset(out, 0, sizeof(*out));
    if (g_unk009ccedc != 0) {
      NuSpecialFind(g_unk009ccedc, out, (char *)name, 1);
    }
  }
}

struct HintMtx {
  f32 m[4][4];
};
struct HintVec {
  f32 x, y, z;
};
extern "C" void NuVecRotateX(HintVec *v, HintVec *v0, i32 a);
extern "C" void NuVecRotateY(HintVec *v, HintVec *v0, i32 a);
extern "C" i32 NuSpecialExistsFn(SpecialSlot *sp);
extern "C" void NuMtxSetScale(HintMtx *m, HintVec *s);
extern "C" void NuMtxRotateX(HintMtx *m, i32 a);
extern "C" void NuMtxRotateY(HintMtx *m, i32 a);
extern "C" void NuMtxRotateZ(HintMtx *m, i32 a);
extern "C" void NuMtxTranslate(HintMtx *m, HintVec *v);
extern void DrawPanel3DObjectMtxNoAlpha(SpecialSlot *sp, HintMtx *m);
extern void FUN_0063e140(f32 v);
// GLOBAL: LEGOBATMAN 0x00944140
extern f32 g_unk00944140;
// GLOBAL: LEGOBATMAN 0x0094413c
extern f32 g_unk0094413c;
// GLOBAL: LEGOBATMAN 0x00944134
extern u16 g_unk00944134;
// GLOBAL: LEGOBATMAN 0x00944138
extern u16 g_unk00944138;
// GLOBAL: LEGOBATMAN 0x00944144
extern f32 g_unk00944144;
// GLOBAL: LEGOBATMAN 0x00944128
extern HintVec g_unk00944128;
// GLOBAL: LEGOBATMAN 0x009440dc
extern HintVec g_unk009440dc;
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern HintVec g_unk0095fd2c;
// GLOBAL: LEGOBATMAN 0x009cca74
extern f32 g_unk009cca74;
// GLOBAL: LEGOBATMAN 0x009ccac4
extern f32 g_unk009ccac4;

// FUNCTION: LEGOBATMAN 0x004f4720
void FUN_004f4720(f32 t, f32 p) {
  HintMtx m;
  HintVec v;
  i32 i;
  if (p == 0.0f || p >= g_unk0094413c + g_unk00944140 || g_unk009ccedc == 0) {
    return;
  }
  NuVecRotateX(&v, &g_unk0095fd2c, g_unk00944134);
  NuVecRotateY(&v, &v, g_unk00944138);
  FUN_0063e140(g_unk00944144);
  for (i = 0; i < 2; i++) {
    if (NuSpecialExistsFn(&g_unk009ccee0[i])) {
      NuMtxSetScale(&m, &g_unk009440dc);
      if (i == 1) {
        NuMtxRotateZ(&m,
                     (u16)(i32)((f64)NuFmod(t, 0.3f) / (f64)0.3f * 65536.0));
      }
      NuMtxRotateZ(&m, (i32)(NuSinApprox((u16)(i32)((f64)NuFmod(t, 3.321f) /
                                                    (f64)3.321f * 65536.0)) *
                             1638.0));
      if (p < g_unk0094413c) {
        f32 r = p / g_unk0094413c;
        f32 s = 1.0f - NuSinApprox((i32)(r * 16384.0));
        NuMtxRotateZ(&m, (i32)(-s * 65536.0));
      } else if (p > g_unk0094413c) {
        f32 r = (p - g_unk0094413c) /
                ((g_unk00944140 + g_unk0094413c) - g_unk0094413c);
        f32 s = 1.0f - NuSinApprox(0x4000 - (i32)(r * -16384.0));
        NuMtxRotateZ(&m, (i32)(-s * 49152.0));
      }
      NuMtxRotateX(&m, (i32)(NuSinApprox((u16)(i32)((f64)NuFmod(t, 2.888f) /
                                                    (f64)2.888f * 65536.0)) *
                             1092.0));
      NuMtxRotateY(&m, (i32)(NuSinApprox((u16)(i32)((f64)NuFmod(t, 4.123f) /
                                                    (f64)4.123f * 65536.0)) *
                             546.0));
      NuMtxRotateX(&m, g_unk00944134);
      NuMtxRotateY(&m, g_unk00944138);
      NuMtxTranslate(&m, &g_unk00944128);
      m.m[3][0] += NuSinApprox((u16)(i32)((f64)NuFmod(t, 4.321f) / (f64)4.321f *
                                          65536.0)) *
                   0.025f;
      m.m[3][1] += NuSinApprox((u16)(i32)((f64)NuFmod(t, 4.999f) / (f64)4.999f *
                                          65536.0)) *
                   0.025f;
      m.m[3][2] += NuSinApprox((u16)(i32)((f64)NuFmod(t, 8.662f) / (f64)8.662f *
                                          65536.0)) *
                   0.025f;
      f32 s;
      if (p < g_unk0094413c) {
        f32 r = p / g_unk0094413c;
        s = 1.0f - NuSinApprox((i32)(r * 16384.0));
        m.m[3][0] = m.m[3][0] - s;
        s = (f32)(s * 3.0);
        m.m[3][0] -= v.x * s;
        m.m[3][1] -= v.y * s;
        m.m[3][2] -= v.z * s;
      } else if (p > g_unk0094413c) {
        f32 r = (p - g_unk0094413c) /
                ((g_unk00944140 + g_unk0094413c) - g_unk0094413c);
        f32 q = 1.0f - NuSinApprox(0x4000 - (i32)(r * -16384.0));
        s = q + q;
        m.m[3][0] += v.x * s;
        m.m[3][1] += v.y * s;
        m.m[3][2] += v.z * s;
      }
      m.m[3][0] *= g_unk009cca74;
      m.m[3][1] *= g_unk009ccac4;
      DrawPanel3DObjectMtxNoAlpha(&g_unk009ccee0[i], &m);
    }
  }
}

struct SpecialMtx {
  u32 v[16];
};
extern void *g_unk009cd0c8;
// GLOBAL: LEGOBATMAN 0x00944058
extern char g_unk00944058[];
extern char g_unk00944078[];
extern "C" SpecialMtx *NuSpecialGetDrawMtx(SpecialSlot *sp);

struct Unk4f4ea0Game {
  char pad0[0x10];
  u8 f10;
};
struct Unk4f4ea0Cam {
  char pad0[0x48];
  f32 f48;
};
extern Unk4f4ea0Game *g_unk009c59cc;
extern u32 g_unk0094c070;
extern Unk4f4ea0Cam *pNuCam;
extern f32 g_unk009d0f00;

extern void NuGScnRemove(void *);
extern f32 g_unk00944148, g_unk0094414c;

// FUNCTION: LEGOBATMAN 0x004f4e40
void FUN_004f4e40() {
  if (g_unk009ccedc != 0) {
    NuGScnRemove(g_unk009ccedc);
    g_unk009ccedc = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x004f4e70
f32 Unk_004f4e70(f32 a) {
  f32 total = g_unk00944148 + (g_unk00944148 + a) + g_unk0094414c;
  return total;
}

// FUNCTION: LEGOBATMAN 0x004f4ea0
void FUN_004f4ea0() {
  if (g_unk009c59cc->f10 != 0) {
    f32 r;
    switch (g_unk0094c070) {
    case 1:
      r = 16.0f / 9.0f;
      break;
    case 2:
      r = 1.6f;
      break;
    case 3:
      r = g_unk009d0f00;
      break;
    case 0:
      r = 4.0f / 3.0f;
      break;
    default:
      r = 4.0f / 3.0f;
      break;
    }
    pNuCam->f48 = 1.0f / r;
  } else {
    pNuCam->f48 = 0.75f;
  }
}

struct Unk4f5000Tbl {
  char pad0[8];
  const char *name;
  int pad0c;
};
extern Unk4f5000Tbl g_unk00944158[4];
void Unk_004f4330(char *name);

struct Unk4f5000Ent {
  char pad0[0x40];
  char *name; // 0x40
  char pad44[0x50 - 0x44];
  Unk4f5000Tbl *tbl; // 0x50
  i32 f54;
  char pad58[0x5c - 0x58];
  u8 f5c;
  char pad5d;
  u8 f5e;
  char pad5f;
  u8 f60;
  char pad61[0x64 - 0x61];
};
struct Unk4f5000List {
  Unk4f5000Ent *base;
  u16 count;
};
struct Unk4f5000Obj {
  char pad0[0x18];
  Unk4f5000List *list;
  i32 *p1c;
};

// FUNCTION: LEGOBATMAN 0x004f4f40
static Unk4f5000Tbl *Unk4f5000Find(const char *name) {
  for (i32 j = 0; j < 4; j++) {
    if (NuStrICmp(name, g_unk00944158[j].name) == 0)
      return &g_unk00944158[j];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f4fa0
static void Unk4f5000Init(Unk4f5000Obj *obj, Unk4f5000Ent *e) {
  e->f5c |= 2;
  e->tbl = Unk4f5000Find(e->name);
  if (e->tbl == 0)
    Unk_004f4330(e->name);
  i32 *pp = obj->p1c;
  if (e->f5e != 0 && e->f54 < 0xff) {
    e->f60 = (u8)e->f54;
    e->f54 = e->f54 * 0x64 + *pp;
  } else {
    e->f60 = 0xff;
  }
}

// Keeps Unk4f5000Init alive and static until its other caller is in this file.
void Unk_InlineUser_004f4fa0(Unk4f5000Obj *obj, Unk4f5000Ent *e) {
  Unk4f5000Init(obj, e);
}

// FUNCTION: LEGOBATMAN 0x004f5000
void Unk4f5000(Unk4f5000Obj *obj) {
  Unk4f5000List *list = obj->list;
  for (i32 i = 0; i < list->count; i++) {
    Unk4f5000Init(obj, &list->base[i]);
  }
}

static void *g_unk009cd0c0;
extern void FUN_004f5d40();

extern i32 g_unk0095eb8c;
extern i32 g_unk00a96070;
char *Text_GetLanguagePath(i32 language);

// FUNCTION: LEGOBATMAN 0x004f5d90
static void Legal_GetName(char *buf) {
  i32 flag = g_unk00a96070;
  NuStrCpy(buf, "legal");
  if (!flag && (g_unk0095eb8c == 2 || g_unk0095eb8c == 3)) {
    NuStrCat(buf, "_us");
  } else if (!flag && g_unk0095eb8c == 5) {
    NuStrCat(buf, "_usfrench");
  } else if (!flag && g_unk0095eb8c == 6) {
    NuStrCat(buf, "_usspanish");
  } else {
    NuStrCat(buf, "_");
    NuStrCat(buf, Text_GetLanguagePath(g_unk0095eb8c));
  }
}

struct BatIdentChar {
  void *result;
  char *dir;
  char *file;
  int pad;
};
extern int g_unk00944150;
extern BatIdentChar g_unk00944158b[4];
static int g_unk009cd0b8;
extern void *g_unk009ccf08;
extern void *g_unk009ccf0c;
extern void *g_unk009ccefc;
extern void *g_unk009ccf00;
extern f32 g_unk009cd078, g_unk009cd07c, g_unk009cd080, g_unk009cd084;
extern f32 g_unk009cd088, g_unk009cd08c, g_unk009cd090, g_unk009cd094;
extern u8 g_unk009cd098, g_unk009cd099;
extern f32 g_unk009ccf68, g_unk009ccf64, g_unk009ccf60;
extern f32 g_unk00a95fe4;
extern i32 g_unk009cd0a0;
extern f32 g_unk009cd0bc;
extern void *g_unk009ccef8;
void *FUN_006ce9a0(const char *name, u32 *p, void **end, int flag);
void *FUN_00732530(char *name, u32 *p, void *end);
void NuGCutSceneFixUp(void *asset, void *gscene, void *extra_scene, i32 page);
void *FUN_006ceef0(void *asset, int a, int b, const char *name, u32 *p, int c,
                   int d);
void *FUN_0058bd60(const char *name, u32 *p, void *end);
void *edrtlBurnoutLoad(const char *name, u32 *p, void *end);

struct ShModel {
  char pad0[0x168];
  i32 c168;
  char pad16c[0x24];
  i32 c190;
};
struct ShSrc {
  ShModel *model;
  i32 pad4, pad8;
  u32 mask;
};
struct ShEntry {
  ShSrc *src;
  i32 pad4, pad8;
  f32 t;
  i32 pad10, pad14;
};
struct ShRec {
  char pad0[0x48];
  void *anim;
  void *shadow;
  char pad50[0xc];
  u8 f5c;
};
struct ShBase {
  char pad0[0x18];
  char *base;
};
struct ShQ {
  char pad0[0x18];
  i32 *recs;
  char pad1c[0x25];
  u8 f41;
};
struct ShOwner {
  char pad0[0x18];
  f32 mtx[16];
  char pad58[0];
};
struct ShObj {
  char pad0[0x18];
  char mtx[0x40];
  ShQ *q;
  char pad5c[0x2c];
  u8 f88;
  char pad89[0x1b];
  ShEntry **entries;
};
extern void FUN_006cc110(void *rec, f32 t, void *mtx, i32 *flag, void *a,
                         void *b, void *c, f32 *scale, u32 *mask);
extern void FUN_00713060(void *model, i32 a, i32 b, void *buf);
extern void NuHGobjEvalAnim2(void *model, void *anim, f32 t, i32 a, i32 b,
                             void *buf);
extern void *FUN_007133c0(i32 count, u16 *list, void *shadow, f32 t);
extern void EnableShadowMapRendering(i32 enable);
extern void ResetShadowMapRendering(void);
extern void FUN_0063e330(void *c, f32 f, void *a, void *buf);
extern void FUN_006cd190(u8 a, u8 b);
extern void NuMtxMul(void *m, void *m0, void *m1);
extern void FUN_0073ab20(void *model, void *mtx, i32 count, u16 *list,
                         void *buf, void *shadow, u32 flag);

// FUNCTION: LEGOBATMAN 0x004f5110
static __declspec(noinline) i32 FUN_004f5110(ShModel *model, u16 *list,
                                             u32 mask) {
  i32 count = 0;
  u32 bit = 1;
  for (i32 i = 0; i < 32 && model->c190 > i; i++) {
    if ((mask & bit) != 0) {
      *list++ = (u16)i;
      ++count;
    }
    bit <<= 1;
  }
  return count;
}

// Keeps FUN_004f5110 alive and static until its caller is known.
i32 Unk_InlineUser_004f5110(u16 *list, u32 mask, ShModel *model) {
  return FUN_004f5110(model, list, mask);
}

// FUNCTION: LEGOBATMAN 0x004f5150
void Unk_004f5150(i32 idx, ShObj *obj, f32 t) {
  u16 list[32];
  f32 c1044[0x400]; // 64 matrices
  f32 mtx[16];
  i32 m1088, m108c, m1090;
  i32 flag;
  f32 scale = 1.0f;
  u32 mask = 0xffffffff;
  ShEntry *ent = &(*obj->entries)[idx];
  ShSrc *src = ent->src;
  if (src != 0) {
    ShQ *q = obj->q;
    ShRec *rec = (ShRec *)((char *)*q->recs + idx * 100);
    ShModel *model = src->model;
    if (model != 0) {
      FUN_006cc110(rec, t, mtx, &flag, &m1088, &m108c, &m1090, &scale, &mask);
      if (flag != 0) {
        if (mask == 0xffffffff) {
          mask = src->mask;
        }
        i32 count = 0;
        u16 *p = list;
        u32 bit = 1;
        for (i32 i = 0; i < 32 && model->c190 > i; i++) {
          if ((mask & bit) != 0) {
            *p++ = (u16)i;
            ++count;
          }
          bit <<= 1;
        }
        if (count >= 1) {
          void *shadow;
          ent->t = t;
          void *anim = rec->anim;
          void *data = rec->shadow;
          if (anim != 0) {
            NuHGobjEvalAnim2(model, anim, t, 0, 0, c1044);
          } else {
            FUN_00713060(model, 0, 0, c1044);
          }
          if (data != 0) {
            shadow = FUN_007133c0(count, list, data, ent->t);
          } else {
            shadow = 0;
          }
          EnableShadowMapRendering(0);
          FUN_0063e330(&mtx[12], 1.0f, g_unk009ccefc, 0);
          if (model->c168 > 1) {
            FUN_006cd190(q->f41, 1);
          }
          if ((obj->f88 & 0x80) != 0) {
            NuMtxMul(mtx, mtx, obj->mtx);
          }
          FUN_0073ab20(model, mtx, count, list, c1044, shadow, rec->f5c & 8);
          ResetShadowMapRendering();
        }
      }
    }
  }
}

extern void GCutsceneSetCallback_ad7590(void *fn);
extern void GCutsceneSetCallback_ad7598(void *fn);
extern void GCutsceneSetCallback_ad759c(void *fn);
extern void GCutsceneSetCallback_ad75a4(void *fn);
extern void GCutsceneSetCallback_ad75a8(void *fn);
extern void GCutsceneSetCallback_ad75b4(void *fn);
extern void FUN_0061b320(void);
extern void FUN_0061b750(void);

// FUNCTION: LEGOBATMAN 0x004f53f0
void FUN_004f53f0(void) {
  GCutsceneSetCallback_ad7590((void *)Unk_004f5150);
  GCutsceneSetCallback_ad759c((void *)Unk4f5000);
  GCutsceneSetCallback_ad75a8((void *)FUN_0061b320);
  GCutsceneSetCallback_ad75a4((void *)FUN_0061b750);
  GCutsceneSetCallback_ad7598(0);
  GCutsceneSetCallback_ad75b4(0);
}

static __inline void *AsPtr_004f5440(i32 x) { return (void *)x; }
// FUNCTION: LEGOBATMAN 0x004f5440
static void LoadPermData(u32 *p, i32 end) {
  char buf[0x80];
  if (g_unk00944150 != 0) {
    g_unk009cd0b8 = 1;
    *p = (*p + 3) & ~3;
    g_unk009ccf08 =
        FUN_006ce9a0("cut\\ident\\batident.cu2", p, (void **)&end, 0);
    if (g_unk009ccf08 == 0) {
      g_unk00944150 = 0;
    } else {
      g_unk009cd0b8 = 2;
      for (i32 i = 0; i < 4; i++) {
        BatIdentChar *c = &g_unk00944158b[i];
        *p = (*p + 3) & ~3;
        NuStrCpy(buf, "chars\\");
        NuStrCat(buf, c->dir);
        NuStrCat(buf, "\\");
        NuStrCat(buf, c->file);
        NuStrCat(buf, ".ghg");
        c->result = FUN_00732530(buf, p, AsPtr_004f5440(end));
      }
      g_unk009cd0b8 = 3;
      *p = (*p + 3) & ~3;
      void *scn =
          _NuGScnRead(p, end, "levels\\ttbatident\\ttbatident\\ttbatident.gsc");
      g_unk009ccef8 = scn;
      NuGCutSceneFixUp(g_unk009ccf08, scn, 0, -1);
      g_unk009ccf0c = FUN_006ceef0(g_unk009ccf08, 0, 0, "ttbatident", p, 0, 0);
      if (g_unk009ccf0c == 0) {
        g_unk00944150 = 0;
      } else {
        g_unk009cd0b8 = 4;
        g_unk009ccefc =
            FUN_0058bd60("levels\\ttbatident\\ttbatident\\ttbatident.rtl", p,
                         AsPtr_004f5440(end));
        g_unk009ccf00 =
            edrtlBurnoutLoad("levels\\ttbatident\\ttbatident\\ttbatident.bur",
                             p, AsPtr_004f5440(end));
        g_unk009cd078 = 775.0f;
        g_unk009cd07c = 790.0f;
        g_unk009cd098 = 0;
        g_unk009cd099 = 0;
        g_unk009cd080 = 800.0f;
        g_unk009cd0b8 = 5;
        g_unk009cd084 = 815.0f;
        g_unk009cd088 = 0.0f;
        g_unk009cd08c = 0.0f;
        g_unk009cd090 = 0.0f;
        g_unk009cd094 = 0.0f;
        g_unk009ccf68 = 30.0f;
        *(f32 *)((char *)g_unk009ccf0c + 0x98) = g_unk00a95fe4 * 30.0;
        *(u32 *)((char *)g_unk009ccf0c + 0x88) &= ~8u;
        g_unk009ccf64 = 0.0f;
        g_unk009ccf60 = 0.0f;
        g_unk009cd0a0 = -1;
        g_unk00ad7555 = 0;
      }
    }
  }
  if (g_unk00944150 == 0) {
    g_unk009cd0bc = 999.999f;
  }
}

// FUNCTION: LEGOBATMAN 0x004f6080
static int FUN_004f6080(SpecialMtx *mtx, SpecialSlot *out) {
  char name[0x40];
  memset(out, 0, sizeof(*out));
  if (g_unk009cd0c0 != 0) {
    Legal_GetName(name);
    if (NuSpecialFind(g_unk009cd0c0, out, name, 1) != 0) {
      *mtx = *NuSpecialGetDrawMtx(out);
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f6130
void FUN_004f6130() {
  if (g_unk009cd0c0 != 0) {
    NuGScnRemove(g_unk009cd0c0);
    g_unk009cd0c0 = 0;
  }
  if (g_unk009ccedc != 0) {
    NuGScnRemove(g_unk009ccedc);
    g_unk009ccedc = 0;
  }
  FUN_004f5d40();
}

struct Slot944158 {
  void *p;
  char pad[12];
};
extern Slot944158 g_slots944158[4];
extern void *g_unk009ccef8;
extern void FUN_00732690(void *);

// FUNCTION: LEGOBATMAN 0x004f5d40
void FUN_004f5d40() {
  Slot944158 *s = g_slots944158;
  do {
    if (s->p != 0)
      FUN_00732690(s->p);
    s++;
  } while ((i32)s < (i32)(g_slots944158 + 4));
  if (g_unk009ccef8 != 0) {
    NuGScnRemove(g_unk009ccef8);
    g_unk009ccef8 = 0;
  }
}

extern f32 g_unk00944148, g_unk0094414c, g_unk0094419c, g_unk00944198;
extern volatile i32 g_unk009cced8; // set by the loading thread
extern char *g_unk00944154;
extern i32 g_unk009ccf04;
extern i32 g_unk00a28b4c, g_unk00a28b50;
extern f32 g_unk00a95fe0;
extern f32 g_unk009cd0b4;
extern u32 g_unk00a963f0;
extern volatile i32 g_unk00944098;
extern void FUN_006cf0c0(void *cutscene);
extern void instNuGCutSceneStart(void *cutscene);
extern void rtlFrameUpdate(f32 frame_time);
extern void FUN_00738160(void *scene, f32 t);
extern void FUN_006d1e40(i32 a, i32 b, f32 c);
extern i32 instNuGCutSceneIsFinished(void *cutscene);
extern void FUN_006d1200(void *cutscene);

// FUNCTION: LEGOBATMAN 0x004f5740
void Unk_004f5740(f32 a, f32 b) {
  f32 p;
  if (g_unk00944150 == 0) {
    return;
  }
  if (g_unk009cd0b8 == 5 && g_unk009cced8 != 0 &&
      a >= (p = g_unk00944148 + 5.0 + g_unk00944148 + g_unk0094414c) &&
      b >= (p = g_unk00944148 + 4.0 + g_unk00944148 + g_unk0094414c)) {
    FUN_006cf0c0(g_unk009ccf0c);
    instNuGCutSceneStart(g_unk009ccf0c);
    g_unk009cd0b8 = 6;
    if (g_unk00944154 != 0) {
      g_unk009cd0a0 = music_man.GetTrackHandle(0x10, g_unk00944154);
    } else {
      g_unk009cd0a0 = -1;
    }
    if (g_unk00a28b4c == 0 && g_unk00a28b50 == 0 && g_unk009cd0a0 != -1 &&
        music_man.SelectTrackByHandle(0x10, g_unk009cd0a0) != 0 &&
        music_man.PlayTrack(0x10, 0) == 1) {
      music_man.SetFader(1.0f, 0.0f);
      *(f32 *)((char *)g_unk009ccf0c + 0x98) = 0.0f;
      g_unk009ccf04 = 1;
    } else {
      g_unk009ccf04 = 0;
    }
  }
  if (g_unk009cd0b8 == 6) {
    rtlFrameUpdate(g_unk00a95fe0);
    g_unk009ccf60 = g_unk009ccf60 + g_unk00a95fe0;
    if (g_unk009ccf04 != 0 && music_man.GetStatus(0x10, 0) != 4 &&
        g_unk009ccf60 < 3.0f) {
      *(f32 *)((char *)g_unk009ccf0c + 0x98) = 0.0f;
    } else {
      g_unk009ccf04 = 0;
      *(f32 *)((char *)g_unk009ccf0c + 0x98) = g_unk009ccf68 * g_unk00a95fe0;
    }
    if (g_unk009ccef8 != 0) {
      FUN_00738160(g_unk009ccef8, g_unk00a95fe0 * 60.0);
    }
    FUN_006d1e40(0, 0, 1.0f);
    if (instNuGCutSceneIsFinished(g_unk009ccf0c) != 0) {
      g_unk009cd0b8 = 7;
    } else if (g_unk009ccf60 >= g_unk00944198) {
      g_unk009cd0b4 = g_unk009cd0b4 + g_unk00a95fe0;
      if ((g_unk00a96390 & g_unk0095f750) != 0 ||
          (g_unk00a963f0 & g_unk0095f750) != 0) {
        FUN_006d1200(g_unk009ccf0c);
        g_unk009cd0b8 = 7;
        music_man.StopAll(0);
        if (g_unk00944098 == 0) {
          g_unk0094419c = 0.0f;
        }
      }
    }
  }
  if (g_unk009cd0b8 == 7) {
    g_unk009cd0bc = g_unk009cd0bc + g_unk00a95fe0;
  }
  if (g_unk0094419c >= 0.0f) {
    g_unk0094419c = g_unk0094419c + g_unk00a95fe0;
  }
}

struct Cam4f5ae0 {
  u32 m[16];
  f32 f40;
  f32 pad44, pad48;
  f32 f4c, f50;
};
extern SpecialMtx g_unk00ad7490;
extern u8 g_unk00ad7555;
extern f32 g_unk00ad755c;
extern f32 g_unk008570a4, g_unk0085d59c, g_unk0085d410;
extern i32 g_unk00a97cf0;
extern f32 NuCameraFocalLenToFOV(f32 focal_length);
extern void FUN_006f1e80(void *cam);
extern void FUN_0063e140(f32 v);
extern void NuGCutSceneSysRender(i32 a);
extern void FUN_006f04f0(void *p);
extern void FUN_0061ce10(void *p);
void FUN_0071af80(i32 a, i32 b, i32 c, i32 d, u32 e, i32 f);

struct F90View {
  char pad[0x90];
  f32 f90;
};
struct F8View {
  char pad[8];
  f32 f8;
};
// FUNCTION: LEGOBATMAN 0x004f5ae0
void Unk_004f5ae0(void) {
  if (g_unk00944150 != 0 && g_unk009cd0b8 == 6 && g_unk00ad7555 != 0) {
    *(SpecialMtx *)pNuCam = g_unk00ad7490;
    if (g_unk00ad755c > 0.0f) {
      ((Cam4f5ae0 *)pNuCam)->f40 = NuCameraFocalLenToFOV(g_unk00ad755c);
      if (g_unk009c59cc->f10 != 0) {
        ((Cam4f5ae0 *)pNuCam)->f40 = ((Cam4f5ae0 *)pNuCam)->f40 * 0.75;
      }
    } else {
      ((Cam4f5ae0 *)pNuCam)->f40 = g_unk0085d410;
    }
    FUN_004f4ea0();
    ((Cam4f5ae0 *)pNuCam)->f4c = g_unk008570a4;
    ((Cam4f5ae0 *)pNuCam)->f50 = g_unk0085d59c;
    FUN_006f1e80(pNuCam);
    FUN_0063e140(1.0f);
    NuGCutSceneSysRender(0);
    if (g_unk009ccef8 != 0) {
      FUN_0063e140(1.0f);
      FUN_006f04f0(g_unk009ccef8);
    }
    f32 lim = 30.0;
    if (((F90View *)g_unk009ccf0c)->f90 < 30.0) {
      FUN_0071af80(
          0, 0, 0x2800, 0xe00,
          (u32)((1.0 - (((F90View *)g_unk009ccf0c)->f90 - 1.0) / 29.0) * 128.0)
              << 24,
          g_unk00a97cf0);
    } else {
      f32 e = ((F8View *)g_unk009ccf08)->f8 - lim;
      if (((F90View *)g_unk009ccf0c)->f90 > e) {
        FUN_0071af80(
            0, 0, 0x2800, 0xe00,
            (u32)(((((F90View *)g_unk009ccf0c)->f90 - e) / lim) * 128.0) << 24,
            g_unk00a97cf0);
      } else {
        FUN_0061ce10(&g_unk009ccf08);
      }
    }
  }
}

extern i32 NuLanguageGet(void);
extern i32 g_unk0095eb8c;
extern i32 g_unk00a958d8;
extern i32 g_unk00a958a0;
extern void *g_unk009cd0c8;
extern i32 g_unk009cd0c4;
extern f32 g_unk009cd0d8;
extern f32 g_unk0085ac48;

// FUNCTION: LEGOBATMAN 0x004f5e40
void Unk_004f5e40(void) {
  char path[0x80];
  char name[0x40];
  u32 cur;
  i32 end;
  if (g_unk009cd0c0 == 0 && g_unk009cd0c4 == 0) {
    end = g_unk00a958d8;
    cur = end - 0x400000;
    if (g_unk00944150 != 0) {
      cur = end - (end - g_unk00a958a0) / 2;
    }
    g_unk0095eb8c = NuLanguageGet();
    Legal_GetName(name);
    NuStrCpy(path, "stuff\\legal\\");
    NuStrCat(path, "PC");
    NuStrCat(path, "\\");
    NuStrCat(path, name);
    NuStrFixExt(path, path, "gsc", 0x80);
    cur = (cur + 3) & ~3u;
    g_unk009cd0c0 = _NuGScnRead(&cur, end, path);
    NuStrCpy(path, "stuff\\legal\\");
    NuStrCat(path, "PC");
    NuStrCat(path, "\\");
    NuStrCat(path, g_unk00944058);
    NuStrCat(path, ".gsc");
    cur = (cur + 3) & ~3u;
    g_unk009cd0c8 = _NuGScnRead(&cur, end, path);
    cur = (cur + 3) & ~3u;
    g_unk009ccedc = _NuGScnRead(&cur, end, g_unk0094409c);
    if (g_unk009ccedc != 0) {
      FindSpecialSlots();
    } else {
      g_unk009cd0d8 = g_unk0085ac48;
    }
    g_unk009cd0c4 = 1;
    LoadPermData(&cur, end);
  }
}

// FUNCTION: LEGOBATMAN 0x004f6180
static int FindSpecialMtx_004f6180(SpecialSlot *out, SpecialMtx *mtx) {
  memset(out, 0, sizeof(*out));
  if (g_unk009cd0c8 != 0 &&
      NuSpecialFind(g_unk009cd0c8, out, g_unk00944078, 1) != 0) {
    *mtx = *NuSpecialGetDrawMtx(out);
    return 1;
  }
  return 0;
}

struct nugscn_s;
nugscn_s *NuGScnRead(variptr_u *buf, variptr_u buf_end, char *path);
extern variptr_u things_buffer;
extern variptr_u things_buffer_end;

typedef union variptr_u VARIPTR;
union PartVariPtr;
struct RIPPLE_SET;
struct BTSys_s;
struct AISYS_s;

// The fields of NUMTL that LoadPerm1 writes.
struct UnkMtl4f6230 {
  u8 pad00[0x40];
  u32 attribs;
  u32 attribs2;
  u8 pad48[0x54 - 0x48];
  f32 diffuse_r, diffuse_g, diffuse_b;
  u8 pad60[0x70 - 0x60];
  f32 opacity;
  i16 texture_id;
};

struct numtl_s;
i32 rtlInitDynamic(VARIPTR *buffer, VARIPTR end, i32 max_lights);
void DebrisSetup(VARIPTR *buffer, VARIPTR buffer_end, char *texture_name,
                 i32 chunk_count, i32 key_count, i32 effect_count);
void Unk_SetGlobal_00560ba0(i32 v);
void Unk_SetGlobal_0055fe60(i32 v);
void edgraSetup(VARIPTR *buffer, VARIPTR *end, i32 clumps,
                i32 individual_clumps, i32 units_per_clump);
numtl_s *NuMtlCreateEx(i32 count, u32 plane);
void NuMtlUpdate(numtl_s *mtl);
extern "C" void NuLgtSetArcMat(i32 mat, f32 a, f32 b, f32 c, f32 d);
void FUN_006e6fc0();
void InitParts(i32 count, PartVariPtr *buffer, PartVariPtr end);
void FUN_00562be0(void);
int NuStrCpy(char *dst, const char *src);
int NuFileExists(char *name);
i32 edppLoadPage(char *path, i8 flag, struct NUGSCN_s *scene);
struct APIDEBRISSYS_s;
APIDEBRISSYS_s *InitGameDebris(variptr_u *cursor, variptr_u end, i32 count,
                               i32 flags, char **names, i32 page);
void FUN_005d8480(u32 *cursor, void *tex, char *path);
void FUN_005ff920(char *name, VARIPTR *buffer, void **tex);
void InitRipples(RIPPLE_SET **result, VARIPTR *buffer, VARIPTR *unused_end,
                 i32 count);
void FUN_00649e40(void *a, u32 *cursor, i32 *c);
void InitGrappleMtls(variptr_u *buffer, variptr_u *buffer_end);
void CharShadows_InitMaterial(variptr_u *buffer, variptr_u buffer_end);
i32 qrand(void);
void FUN_006ed4e0(u8 *random);
void CreateUsefulMaterials(void);
void edgraClumpsReset(void);
void EdResetPages(void);
void NuTexAnimProgSysInit(void);
i32 NuTexAnimProgReadCFG(char *path, VARIPTR *buffer, VARIPTR end);
void InitTexAnimScripts(char *dir, char *file, variptr_u *buffer,
                        variptr_u end);
void LoadThingsScene();
void FloorTarget_Init(char *name, f32 period, char *name2, f32 period2,
                      f32 cycle);
void FUN_00620950(char *path, void *buf, void *buf_end);
void BackDrop_Init(char *path, VARIPTR *buffer, VARIPTR *end);
extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);
void edpartSetParticlePage(i32 page);
struct NUGSCN;
i32 edpartLoadPage(char *path, i8 mode, NUGSCN *scene);
void PlayerItemTypeSys_LoadGlobal(char *file, nugscn_s *scene,
                                  variptr_u *buffer, variptr_u *buffer_end);
void AIScriptLoadAll(char *path, VARIPTR *buf, VARIPTR *buf_end, AISYS_s *sys);
void BoltSys_Init(char *path, BTSys_s *system, void *buf, void *buf_end);

// GLOBAL: LEGOBATMAN 0x0095dee4
extern f32 debris_thinning_level;
// GLOBAL: LEGOBATMAN 0x029f3d50
extern NUVEC g_unk029f3d50;
// GLOBAL: LEGOBATMAN 0x00abe184
extern i32 Grass_Available;
// GLOBAL: LEGOBATMAN 0x009cd0cc
extern UnkMtl4f6230 *g_unk009cd0cc;
// GLOBAL: LEGOBATMAN 0x009f79d4
extern UnkMtl4f6230 *g_unk009f79d4;
// GLOBAL: LEGOBATMAN 0x009665e4
extern i32 g_unk009665e4;
// GLOBAL: LEGOBATMAN 0x009665e8
extern i32 g_unk009665e8;
// GLOBAL: LEGOBATMAN 0x0093a4d0
extern char *g_unk0093a4d0[];
// GLOBAL: LEGOBATMAN 0x00ab057c
extern i32 g_unk00ab057c;
// GLOBAL: LEGOBATMAN 0x009c5b24
extern RIPPLE_SET *g_unk009c5b24;
// GLOBAL: LEGOBATMAN 0x009622f8
extern i32 g_unk009622f8;
// GLOBAL: LEGOBATMAN 0x00a958ac
extern nugscn_s *things_scene;
// GLOBAL: LEGOBATMAN 0x00935c04
extern char g_unk00935c04[];

// FUNCTION: LEGOBATMAN 0x004f61f0
static __declspec(noinline) void Unk_004f61f0() {
  if (g_unk009cd0c8 != 0) {
    NuGScnRemove(g_unk009cd0c8);
    g_unk009cd0c8 = 0;
  }
}

// Keeps Unk_004f61f0 alive and static until its caller is in this file.
void Unk_InlineUser_004f61f0() { Unk_004f61f0(); }

// FUNCTION: LEGOBATMAN 0x004f6220
void Unk_004f6220(void) {}

// FUNCTION: LEGOBATMAN 0x004f6230
void LoadPerm1(void) {
  char path[0x100];
  u8 shadow_random[0x800];
  i32 i;

  rtlInitDynamic(&things_buffer, *(VARIPTR *)&g_unk00a958d8, 0x40);
  *(u32 *)&things_buffer = (*(u32 *)&things_buffer + 3) & ~3u;
  DebrisSetup(&things_buffer, things_buffer_end, "stuff\\particle", 0x100,
              0x100, 0xc0);
  Unk_SetGlobal_00560ba0(0);
  debris_thinning_level = 1.0f;
  Unk_SetGlobal_0055fe60((i32)&g_unk029f3d50);
  if (Grass_Available != 0)
    edgraSetup(&things_buffer, *(VARIPTR **)&things_buffer_end, 0x80, 0x10,
               0x20);
  g_unk009cd0cc = (UnkMtl4f6230 *)NuMtlCreateEx(1, 10);
  g_unk009cd0cc->diffuse_b = 1.0f;
  g_unk009cd0cc->diffuse_g = 1.0f;
  g_unk009cd0cc->diffuse_r = 1.0f;
  g_unk009cd0cc->attribs = (g_unk009cd0cc->attribs & ~0x1000u) | 0x2000u;
  g_unk009cd0cc->attribs = (g_unk009cd0cc->attribs & ~0x8000u) | 0x4000u;
  g_unk009cd0cc->attribs = (g_unk009cd0cc->attribs & ~0x20u) | 0x10u;
  g_unk009cd0cc->opacity = 0.999f;
  g_unk009cd0cc->attribs = (g_unk009cd0cc->attribs & ~0xdu) | 2u;
  g_unk009cd0cc->attribs = (g_unk009cd0cc->attribs & ~0x200u) | 0x100u;
  g_unk009cd0cc->attribs = (g_unk009cd0cc->attribs & ~0x800u) | 0x400u;
  g_unk009cd0cc->texture_id = g_unk009f79d4->texture_id;
  g_unk009cd0cc->attribs2 = (g_unk009cd0cc->attribs2 & ~2u) | 1u;
  NuMtlUpdate((numtl_s *)g_unk009cd0cc);
  NuLgtSetArcMat((i32)g_unk009cd0cc, 0.0f, 0.50390625f, 0.25f, 0.5625f);
  FUN_006e6fc0();
  ((void (*)(i32, variptr_u *, variptr_u *))InitParts)(0x40, &things_buffer,
                                                       &things_buffer_end);
  FUN_00562be0();
  NuStrCpy(path, "stuff\\general.ptl");
  if (NuFileExists(path) != 0)
    g_unk009665e4 = edppLoadPage(path, 0, NULL);
  NuStrCpy(path, "stuff\\char.ptl");
  if (NuFileExists(path) != 0)
    g_unk009665e8 = edppLoadPage(path, 5, NULL);
  g_unk00ab057c = (i32)((APIDEBRISSYS_s *
                         (*)(variptr_u *, variptr_u *, i32, i32, char **, i32))
                            InitGameDebris)(&things_buffer, &things_buffer_end,
                                            0x190, 0x89, g_unk0093a4d0, 0);
  FUN_005d8480((u32 *)&things_buffer, *(void **)&things_buffer_end,
               "stuff\\streak.pnt");
  *(u32 *)&things_buffer = (*(u32 *)&things_buffer + 3) & ~3u;
  FUN_005ff920("rope", &things_buffer, (void **)&things_buffer_end);
  InitRipples(&g_unk009c5b24, &things_buffer, &things_buffer_end, 0x40);
  FUN_00649e40("stuff\\streak.pnt", (u32 *)&things_buffer,
               (i32 *)&things_buffer_end);
  InitGrappleMtls(&things_buffer, &things_buffer_end);
  CharShadows_InitMaterial(&things_buffer, things_buffer_end);
  for (i = 0; i < 0x800; i++)
    shadow_random[i] = (u8)(qrand() >> 8);
  FUN_006ed4e0(shadow_random);
  CreateUsefulMaterials();
  edgraClumpsReset();
  EdResetPages();
  NuTexAnimProgSysInit();
  if (NuTexAnimProgReadCFG("stuff\\ats\\ats.txt", &things_buffer,
                           things_buffer_end) != 0)
    InitTexAnimScripts("stuff\\ats", "ats.txt", &things_buffer,
                       things_buffer_end);
  LoadThingsScene();
  FloorTarget_Init("target", 5.0f, NULL, 0.0f, 0.5f);
  FUN_00620950("chars\\defined_locators.txt", &things_buffer,
               &things_buffer_end);
  if (g_unk009c5a04 != 0)
    BackDrop_Init("stuff\\starfield.gsc", &things_buffer, &things_buffer_end);
  NuMtlSetCurrentRenderPlane(15);
  edpartSetParticlePage(g_unk009665e4);
  NuStrCpy(path, "stuff\\general.par");
  if (NuFileExists(path) != 0)
    g_unk009622f8 = edpartLoadPage(path, 0, (NUGSCN *)things_scene);
  NuMtlSetCurrentRenderPlane(0);
  PlayerItemTypeSys_LoadGlobal("Chars\\PlayerItemTypes.txt", things_scene,
                               &things_buffer, &things_buffer_end);
  AIScriptLoadAll("scripts", &things_buffer, &things_buffer_end, NULL);
  BoltSys_Init("Stuff\\BoltTypes.txt", (BTSys_s *)g_unk00935c04, &things_buffer,
               &things_buffer_end);
}

extern nugscn_s *g_unk00a958b4;
extern char *g_unk00940f38;
extern char *g_unk0093837c;

// FUNCTION: LEGOBATMAN 0x004f67d0
void LoadPermLoadSaveIconScene(void) {
  if (g_unk009c5a04 != 0) {
    g_unk0093837c = g_unk00940f38;
    g_unk00a958b4 =
        NuGScnRead(&things_buffer, things_buffer_end, "stuff\\pc_bits.gsc");
  } else {
    g_unk00a958b4 =
        NuGScnRead(&things_buffer, things_buffer_end, "stuff\\save_icon.gsc");
  }
}

// FUNCTION: LEGOBATMAN 0x004f6840
int Ret6_004f6840() { return 6; }

// FUNCTION: LEGOBATMAN 0x004f6850
int Ret6_004f6850() { return 6; }

extern f32 g_unk00944148;
extern f32 g_unk0094414c;

extern i32 g_unk00a97ce8;
void FUN_0071af80(i32 a, i32 b, i32 c, i32 d, u32 e, i32 f);

// FUNCTION: LEGOBATMAN 0x004f6860
void FUN_004f6860(i32 unused, i32 unused2, f32 v) {
  u32 c = ((u32)(i32)(v * 100.0) << 24) | 0xffffff;
  FUN_0071af80(0, 0, 0x2800, 0xe20, c, g_unk00a97ce8);
}

void Text_LoadFont(char *path, variptr_u *buf, variptr_u *buf_end);

// FUNCTION: LEGOBATMAN 0x004f68d0
void Unk_004f68d0(variptr_u *buf, variptr_u *buf_end) {
  if (g_unk0095eb8c == 0) {
    Text_LoadFont("stuff\\text\\batman_font_j", buf, buf_end);
  } else {
    Text_LoadFont("stuff\\text\\batman_font", buf, buf_end);
  }
}

// FUNCTION: LEGOBATMAN 0x004f6920
void Unk_004f6920(variptr_u *buf, variptr_u *buf_end) {
  if (g_unk0095eb8c == 0) {
    Text_LoadFont("stuff\\text\\batman_font_j", buf, buf_end);
  } else {
    Text_LoadFont("stuff\\text\\batman_font", buf, buf_end);
  }
}

// FUNCTION: LEGOBATMAN 0x004f6970
f32 FUN_004f6970(f32 t, f32 a) {
  if (t > 0.0f) {
    f32 total = g_unk00944148 + (g_unk00944148 + a) + g_unk0094414c;
    if (total > t) {
      if (t < g_unk00944148)
        return t / g_unk00944148;
      f32 u = g_unk00944148 + a;
      if (u > t)
        return 1.0f;
      f32 v = u + g_unk00944148;
      if (v > t)
        return 1.0f - (t - u) / (v - u);
    }
  }
  return 0.0f;
}

struct Unk4f6a50 {
  int f0, f4, f8;
  char b0[0x22c];
  char pad238[8];
  int f240, f244, f248, f24c, f250;
  char f254;
  char pad255[3];
  char b258[0x22c];
  int f484;
  Unk4f6a50 *FUN_004f6a50();
};
// FUNCTION: LEGOBATMAN 0x004f6a50
Unk4f6a50 *Unk4f6a50::FUN_004f6a50() {
  f240 = 0;
  f244 = 0;
  f24c = 0;
  f250 = 0;
  f4 = 0;
  f8 = 0;
  f254 = 0;
  memset(b258, 0, 0x22c);
  f0 = 0;
  f484 = 0;
  memset(b0, 0, 0x22c);
  return this;
}

struct Unk4f6ad0 {
  int f0, f4, f8;
  char b0[0x22c];
  int f238, f23c, f240, f244, f248, f24c, f250;
  char f254;
  char pad255[3];
  char b258[0x22c];
  int f484;
  void FUN_004f6ad0(int *cursor, int unused, int size);
};
// FUNCTION: LEGOBATMAN 0x004f6ad0
void Unk4f6ad0::FUN_004f6ad0(int *cursor, int unused, int size) {
  *cursor = (*cursor + 0xf) & ~0xf;
  f238 = *cursor;
  *cursor += size;
  f23c = *cursor;
  int *a = &f238;
  f240 = (int)a;
  f244 = (int)&f23c;
  f24c = 0;
  f250 = f23c - *a;
  f4 = 0;
  f8 = 0;
  f254 = 0;
  f248 = 0;
  memset(b258, 0, 0x22c);
  f0 = 0;
  f484 = 0;
  memset(b0, 0, 0x22c);
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004f6be0
static f32 NuVecMagSqrInline(f32 *v);
// FUNCTION: LEGOBATMAN 0x004f6c10
static f32 NuVecMagInline(f32 *v);

struct NuVec {
  f32 x, y, z;
  f32 LengthSquared() const;
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x004f6c50
f32 NuVec::LengthSquared() const { return x * x + y * y + z * z; }

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004f4340
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004f4400
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004f4420
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// The Mac names end in A: windows.h maps GetClassName to GetClassNameA.

struct WORLDINFO_s;
union variptr_u;

// Mac: class VuVec (16 bytes, the display corners and axes).
struct VuVec {
  f32 x, y, z, w;
  f32 LengthSq() const { return x * x + y * y + z * z; }
  f32 Length() const { return NuFsqrt(LengthSq()); }
};

// Mac: WorldMapInfo (0x554 bytes on both), constructed in WorldMapBase.
struct WorldMapInfo {
  WorldMapInfo();
  u8 pad000[0x528];
  f32 pointer_radius; // 0x528
  u8 pad52c[0x554 - 0x52c];
};

// Slot order from the PC vtable at 0x0085d75c; names of the inline ones from
// the Mac emission order (ActivateLevel, GetDoesLevelLoadRender,
// GetUsesStrobePattern, GetUsesWhiteNoise, GetUsesInterlacePattern,
// GetUsesOverlayTexture, RenderWhenPaused, IsCameraTarget, IsInteractiveMode,
// LoadSettings, GetTextScaleMultiplier, IsCameraTransitioning), which the PC
// emission order follows.
class InteractiveDisplay {
public:
  InteractiveDisplay();
  char *Unk004f7000();
  i32 Unk004f6d40() const;
  f32 Unk005c6270() const;

  virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end); // 0
  virtual void InitializeLevel(WORLDINFO_s *world);                        // 1
  virtual void ActivateLevel(WORLDINFO_s *world);                          // 2
  virtual void DumpLevel(WORLDINFO_s *world);                              // 3
  virtual i32 GetDoesLevelLoadRender() const;                              // 4
  virtual const char *GetClassNameA() const;                               // 5
  virtual i32 GetUsesStrobePattern() const;                                // 6
  virtual i32 GetUsesWhiteNoise() const;                                   // 7
  virtual i32 GetUsesInterlacePattern() const;                             // 8
  virtual i32 GetUsesOverlayTexture() const;                               // 9
  virtual void Vfn10();                                                    // 10
  virtual void Vfn11();                                                    // 11
  virtual i32 ShouldUpdate() const;                                        // 12
  virtual i32 IsVisible() const;                                           // 13
  virtual i32 RenderWhenPaused() const;                                    // 14
  virtual i32 IsCameraTarget() const;                                      // 15
  virtual i32 IsInteractiveMode() const;                                   // 16
  virtual f32 GetDisplayAspectRatio() const;                               // 17
  virtual void LoadSettings(char *name);                                   // 18
  virtual f32 GetTextScaleMultiplier() const;                              // 19
  virtual void Vfn20();                                                    // 20
  virtual i32 IsCameraTransitioning() const;                               // 21

  u8 pad004[0x10 - 4];
  char level_name[0x40];      // 0x010
  char transition_name[0x40]; // 0x050
  u8 pad090[0x1c0 - 0x90];
  VuVec v1c0; // 0x1c0
  VuVec v1d0; // 0x1d0
  u8 pad1e0[0x220 - 0x1e0];
  f32 f220; // 0x220
  u8 pad224[0x228 - 0x224];
  i32 i228; // 0x228
  u8 pad22c[0x230 - 0x22c];
  i32 i230; // 0x230
  f32 f234; // 0x234
  u8 pad238[0x338 - 0x238];
  f32 transition; // 0x338
};

// vtable 0x0085d7e4: overrides slots 8 and 16, adds 22..24.
class WorldMapBase : public InteractiveDisplay {
public:
  WorldMapBase();
  virtual const char *GetClassNameA() const;
  virtual i32 GetUsesInterlacePattern() const;
  virtual i32 IsInteractiveMode() const;
  virtual char *GetPointerSpecialName(WORLDINFO_s *world, i32 pointer) const;
  virtual f32 GetPointerRadiusWithMaxScale() const;
  virtual f32 GetPointerRadiusWithScale() const;

  f32 Unk004f6fb0() const;
  i32 Unk004f7070() const;

  u8 pad33c[0x340 - 0x33c];
  i32 i340; // 0x340
  i32 i344; // 0x344
  i32 mode; // 0x348, 1 = interactive, 2 = playback
  u8 pad34c[0x360 - 0x34c];
  WorldMapInfo info; // 0x360
  f32 f8b4;          // 0x8b4
};

// vtable 0x0085d874.
class WorldMap : public WorldMapBase {
public:
  WorldMap();
  virtual i32 GetDoesLevelLoadRender() const;
  virtual const char *GetClassNameA() const;
  virtual i32 GetUsesInterlacePattern() const;
  virtual i32 GetUsesOverlayTexture() const;
  virtual i32 GetUsesWhiteNoise() const;
  virtual i32 IsCameraTransitioning() const;
  virtual i32 IsCameraTarget() const;
  virtual f32 GetPointerRadiusWithMaxScale() const;
  virtual f32 GetPointerRadiusWithScale() const;
  virtual f32 GetTextScaleMultiplier() const;
  virtual i32 IsVisible() const;

  u8 pad8b8[0x984 - 0x8b8];
  f32 pointer_scale; // 0x984
  u8 pad988[0x990 - 0x988];
  i32 i990; // 0x990
};

// vtable 0x0085d96c.
class SecurityCamera : public InteractiveDisplay {
public:
  SecurityCamera();
  virtual const char *GetClassNameA() const;
  virtual i32 GetUsesInterlacePattern() const;
  virtual i32 GetUsesOverlayTexture() const;
  virtual i32 GetUsesWhiteNoise() const;
  virtual i32 IsCameraTarget() const;
  virtual i32 RenderWhenPaused() const;

  void InitializePerm(i32 type, variptr_u *buf, variptr_u *end);
  u8 pad33c[0x3ec - 0x33c];
  i32 kind; // 0x3ec
};

// vtable 0x0085d8f4: Mac inline order IsVillainMode, IsInteractiveMode,
// GetClassNameA, GetUsesWhiteNoise, GetUsesInterlacePattern,
// GetUsesOverlayTexture, (GetHighlightedMenuItemId), RenderWhenPaused,
// IsCameraTransitioning.
// Seven of these from 0x390; one plus six is what the ctor's code needs.
struct ShopSlot_004f7210 {
  i32 a;
  u8 pad04[0x20 - 4];
  i32 b;
  u8 pad24[4];
  ShopSlot_004f7210() {
    a = 0;
    b = 0;
  }
};
class ShopComputer : public InteractiveDisplay {
public:
  ShopComputer();
  virtual const char *GetClassNameA() const;
  virtual i32 GetUsesWhiteNoise() const;
  virtual i32 GetUsesInterlacePattern() const;
  virtual i32 GetUsesOverlayTexture() const;
  virtual i32 RenderWhenPaused() const;
  virtual i32 IsInteractiveMode() const;
  virtual i32 IsCameraTransitioning() const;
  virtual i32 IsVillainMode() const; // 22

  u8 pad33c[0x340 - 0x33c];
  i32 villain_mode; // 0x340
  u8 pad344[0x390 - 0x344];
  ShopSlot_004f7210 s0;
  ShopSlot_004f7210 slot[6];
};

i32 GetMenuID();

// GLOBAL: LEGOBATMAN 0x009cf570
extern i32 g_unk009cf570; // security camera type the camera follows

// vtable 0x0085d9f4: overrides slots 12 (ShouldUpdate) and 13 (IsVisible);
// the bodies are identical, the base vtable fixes which is which.
class LightFlickerOverlay : public InteractiveDisplay {
public:
  LightFlickerOverlay();
  i32 Unk004f74d0() const;
  virtual const char *GetClassNameA() const;
  virtual i32 IsVisible() const;
  virtual i32 ShouldUpdate() const;
};

// Raw view of WORLD->area (0x130) and its flags byte (0x7c).
struct LFO_AREADATA {
  u8 pad[0x7c];
  u8 flags; // 0x7c, 0x40 = lights flicker
};
struct LFO_WORLD {
  u8 pad[0x130];
  LFO_AREADATA *area; // 0x130
};

extern WORLDINFO_s *WORLD; // 0x00960894

// FUNCTION: LEGOBATMAN 0x004f6b80
InteractiveDisplay::InteractiveDisplay() {
  f220 = 1.0f;
  NuStrCpy(level_name, "");
  memset(transition_name, 0, sizeof(transition_name));
  f234 = 0.0f;
  i230 = 0;
}

// FUNCTION: LEGOBATMAN 0x004f6c80
void InteractiveDisplay::ActivateLevel(WORLDINFO_s *world) {}

// FUNCTION: LEGOBATMAN 0x004f6c90
i32 InteractiveDisplay::GetDoesLevelLoadRender() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f6ca0
const char *InteractiveDisplay::GetClassNameA() const {
  return "InteractiveDisplay";
}

// FUNCTION: LEGOBATMAN 0x004f6cb0
i32 InteractiveDisplay::GetUsesStrobePattern() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f6cc0
i32 InteractiveDisplay::GetUsesWhiteNoise() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f6cd0
i32 InteractiveDisplay::GetUsesInterlacePattern() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f6ce0
i32 InteractiveDisplay::GetUsesOverlayTexture() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f6cf0
i32 InteractiveDisplay::RenderWhenPaused() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f6d00
i32 InteractiveDisplay::IsCameraTarget() const {
  if (IsInteractiveMode() || IsCameraTransitioning())
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f6d30
i32 InteractiveDisplay::IsInteractiveMode() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f6d40
i32 InteractiveDisplay::Unk004f6d40() const { return i228; }

// FUNCTION: LEGOBATMAN 0x004f6d50
f32 InteractiveDisplay::GetDisplayAspectRatio() const {
  return v1d0.LengthSq() != 0.0f ? v1c0.Length() / v1d0.Length() : 1.0f;
}

// FUNCTION: LEGOBATMAN 0x004f6e60
void InteractiveDisplay::LoadSettings(char *name) {}

// FUNCTION: LEGOBATMAN 0x004f6e70
f32 InteractiveDisplay::GetTextScaleMultiplier() const { return 4.5f; }

// FUNCTION: LEGOBATMAN 0x004f6e80
i32 InteractiveDisplay::IsCameraTransitioning() const {
  if (transition < 1.0f)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f6ea0
i32 InteractiveDisplay::ShouldUpdate() const {
  if (i228 && !NuStrICmp((char *)WORLD, level_name))
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f6ee0
WorldMapBase::WorldMapBase() {
  f8b4 = 0.0f;
  i344 = -1;
  i340 = 0;
}

// FUNCTION: LEGOBATMAN 0x004f6f70
const char *WorldMapBase::GetClassNameA() const { return "WorldMapBase"; }

// FUNCTION: LEGOBATMAN 0x004f6f80
i32 WorldMapBase::GetUsesInterlacePattern() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f6f90
i32 WorldMapBase::IsInteractiveMode() const { return mode == 1; }

// FUNCTION: LEGOBATMAN 0x004f6fa0
char *WorldMapBase::GetPointerSpecialName(WORLDINFO_s *world,
                                          i32 pointer) const {
  return "";
}

// FUNCTION: LEGOBATMAN 0x004f6fb0
f32 WorldMapBase::Unk004f6fb0() const { return info.pointer_radius; }

// FUNCTION: LEGOBATMAN 0x004f6fc0
f32 WorldMapBase::GetPointerRadiusWithMaxScale() const {
  return info.pointer_radius;
}

// FUNCTION: LEGOBATMAN 0x004f6fd0
f32 WorldMapBase::GetPointerRadiusWithScale() const {
  return info.pointer_radius;
}

// FUNCTION: LEGOBATMAN 0x004f6fe0
WorldMap::WorldMap() {}

// FUNCTION: LEGOBATMAN 0x004f7000
char *InteractiveDisplay::Unk004f7000() { return level_name; }

// FUNCTION: LEGOBATMAN 0x004f7010
i32 Unk004f7010() { return 0; }

// FUNCTION: LEGOBATMAN 0x004f7020
i32 WorldMap::GetDoesLevelLoadRender() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f7030
const char *WorldMap::GetClassNameA() const { return "WorldMap"; }

// FUNCTION: LEGOBATMAN 0x004f7040
i32 WorldMap::GetUsesInterlacePattern() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7050
i32 WorldMap::GetUsesOverlayTexture() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7060
i32 WorldMap::GetUsesWhiteNoise() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7070
i32 WorldMapBase::Unk004f7070() const { return mode == 2; }

// FUNCTION: LEGOBATMAN 0x004f7080
i32 WorldMap::IsCameraTransitioning() const {
  if (transition < 1.0f && i990 == 0)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f70b0
i32 WorldMap::IsCameraTarget() const {
  if (IsInteractiveMode() || IsCameraTransitioning() || mode == 2)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f70f0
f32 WorldMap::GetPointerRadiusWithMaxScale() const {
  return info.pointer_radius * 1.5f;
}

// FUNCTION: LEGOBATMAN 0x004f7110
f32 WorldMap::GetPointerRadiusWithScale() const {
  return pointer_scale * info.pointer_radius;
}

// FUNCTION: LEGOBATMAN 0x004f7130
f32 WorldMap::GetTextScaleMultiplier() const {
  return NuStrIStr((char *)level_name, "batcave_f") ? 2.75f : 4.5f;
}

struct Unk00acb71c {
  u8 pad00[0x54];
  f32 f54; // 0x54
};

// GLOBAL: LEGOBATMAN 0x00acb71c
extern Unk00acb71c *g_unk00acb71c;

// FUNCTION: LEGOBATMAN 0x004f7170
i32 Unk004f7170() {
  if (g_unk00acb71c && g_unk00acb71c->f54 > 0.0f)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f71a0
i32 WorldMap::IsVisible() const {
  if (g_unk00acb71c && g_unk00acb71c->f54 > 0.0f)
    return 0;
  if (InteractiveDisplay::IsVisible() &&
      (IsInteractiveMode() || mode == 2 || IsCameraTransitioning()))
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f7210
ShopComputer::ShopComputer() : InteractiveDisplay() {}

// FUNCTION: LEGOBATMAN 0x004f72e0
i32 ShopComputer::IsVillainMode() const { return villain_mode; }

// FUNCTION: LEGOBATMAN 0x004f72f0
i32 ShopComputer::IsInteractiveMode() const {
  if (GetMenuID() == 13 && Unk005c6270() < 3.0f)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f7330
const char *ShopComputer::GetClassNameA() const { return "ShopComputer"; }

// FUNCTION: LEGOBATMAN 0x004f7340
i32 ShopComputer::GetUsesWhiteNoise() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7350
i32 ShopComputer::GetUsesInterlacePattern() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7360
i32 ShopComputer::GetUsesOverlayTexture() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7370
i32 ShopComputer::RenderWhenPaused() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7380
i32 ShopComputer::IsCameraTransitioning() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f7390
SecurityCamera::SecurityCamera() {}

// FUNCTION: LEGOBATMAN 0x004f73f0
const char *SecurityCamera::GetClassNameA() const { return "SecurityCamera"; }

// FUNCTION: LEGOBATMAN 0x004f7400
i32 SecurityCamera::GetUsesInterlacePattern() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7410
i32 SecurityCamera::GetUsesOverlayTexture() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7420
i32 SecurityCamera::GetUsesWhiteNoise() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7430
i32 SecurityCamera::IsCameraTarget() const { return g_unk009cf570 == kind; }

// FUNCTION: LEGOBATMAN 0x004f7450
i32 SecurityCamera::RenderWhenPaused() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7460
LightFlickerOverlay::LightFlickerOverlay() {}

// FUNCTION: LEGOBATMAN 0x004f74c0
const char *LightFlickerOverlay::GetClassNameA() const {
  return "LightFlickerOverlay";
}

// FUNCTION: LEGOBATMAN 0x004f74d0
i32 LightFlickerOverlay::Unk004f74d0() const {
  if (WORLD != 0 && ((LFO_WORLD *)WORLD)->area != 0 &&
      (((LFO_WORLD *)WORLD)->area->flags & 0x40))
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f7500
i32 LightFlickerOverlay::ShouldUpdate() const {
  if (WORLD != 0 && ((LFO_WORLD *)WORLD)->area != 0 &&
      (((LFO_WORLD *)WORLD)->area->flags & 0x40))
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f7530
i32 LightFlickerOverlay::IsVisible() const {
  if (WORLD != 0 && ((LFO_WORLD *)WORLD)->area != 0 &&
      (((LFO_WORLD *)WORLD)->area->flags & 0x40))
    return 1;
  return 0;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_004f6ca0(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_unk_004f6ca0(f32 *v, f32 a, i32 i) {
  v[48] = NuVecMagInline(v);
  v[49] = NuVecMagSqrInline(v);
}

inline void *operator new(size_t, void *p) { return p; }
#define PERMPTR (*(u32 *)&things_buffer)
#define PERMALIGN (PERMPTR = (PERMPTR + 15) & ~15u)
class InteractiveDisplayManager {
public:
  static void InitializePerm(variptr_u *buf, variptr_u *end);
  static void AddDisplay(InteractiveDisplay *display);
};

// FUNCTION: LEGOBATMAN 0x004f7560
void LoadPerm2(void) {
  WorldMap *maps[6];
  ShopComputer *shops[2];
  SecurityCamera *cams[2];
  LightFlickerOverlay *flicker;
  i32 i;
  InteractiveDisplayManager::InitializePerm(&things_buffer, &things_buffer_end);
  for (i = 0; i < 6; i++) {
    PERMALIGN;
    maps[i] = new ((void *)PERMPTR) WorldMap();
    PERMPTR += 0x9f0;
  }
  maps[0]->InitializePerm(
      "stuff\\interactivedisplay\\worldmap\\worldmap_hero1.txt", &things_buffer,
      &things_buffer_end);
  maps[1]->InitializePerm(
      "stuff\\interactivedisplay\\worldmap\\worldmap_hero2.txt", &things_buffer,
      &things_buffer_end);
  maps[2]->InitializePerm(
      "stuff\\interactivedisplay\\worldmap\\worldmap_hero3.txt", &things_buffer,
      &things_buffer_end);
  maps[3]->InitializePerm(
      "stuff\\interactivedisplay\\worldmap\\worldmap_villain1.txt",
      &things_buffer, &things_buffer_end);
  maps[4]->InitializePerm(
      "stuff\\interactivedisplay\\worldmap\\worldmap_villain2.txt",
      &things_buffer, &things_buffer_end);
  maps[5]->InitializePerm(
      "stuff\\interactivedisplay\\worldmap\\worldmap_villain3.txt",
      &things_buffer, &things_buffer_end);
  for (i = 0; i < 6; i++)
    InteractiveDisplayManager::AddDisplay(maps[i]);
  for (i = 0; i < 2; i++) {
    PERMALIGN;
    shops[i] = new ((void *)PERMPTR) ShopComputer();
    PERMPTR += 0x520;
  }
  shops[0]->InitializePerm(
      "stuff\\interactivedisplay\\shopcomputer\\shopcomputer_hero.txt",
      &things_buffer, &things_buffer_end);
  shops[1]->InitializePerm(
      "stuff\\interactivedisplay\\shopcomputer\\shopcomputer_villain.txt",
      &things_buffer, &things_buffer_end);
  for (i = 0; i < 2; i++)
    InteractiveDisplayManager::AddDisplay(shops[i]);
  for (i = 0; i < 2; i++) {
    PERMALIGN;
    cams[i] = new ((void *)PERMPTR) SecurityCamera();
    PERMPTR += 0x410;
  }
  cams[0]->InitializePerm(1, &things_buffer, &things_buffer_end);
  cams[1]->InitializePerm(2, &things_buffer, &things_buffer_end);
  for (i = 0; i < 2; i++)
    InteractiveDisplayManager::AddDisplay(cams[i]);
  PERMALIGN;
  flicker = new ((void *)PERMPTR) LightFlickerOverlay();
  PERMPTR += 0x360;
  flicker->InitializePerm("", &things_buffer, &things_buffer_end);
  InteractiveDisplayManager::AddDisplay(flicker);
}

typedef union variptr_u VARIPTR;
struct nufpcomjmp_s;
struct SPECIALMOVEFIXUP_s;
struct Unk640420View;

struct UnkCollection4f7920 {
  u8 pad00[0x16];
  u8 flags;
  u8 pad17;
};

struct UnkLevelMusic4f7920 {
  u8 pad00[0x130];
  i32 track1_alt, track1;
  i32 track2_alt, track2;
  i32 track20_alt, track20;
  u8 pad148[0x150 - 0x148];
};

void ExtraCharacterFixUpAfterConfig(void);
void CharFlagsUpdate_00433600();
void AnimInclude_Init(char *filename, VARIPTR *mem, VARIPTR *mem2);
void Unk_LoadActionIndex(char *filename, char **arena);
void CharConfig_ConfigureAll(i32 count, nufpcomjmp_s *commands);
void SetPlayerIDs(i32 id0, i32 id1);
void Collection_Init(void *a, void *b, Unk640420View *c, u16 count, f32 f);
void FUN_006404a0(char *name, void *list, UnkCollection4f7920 *collection,
                  i32 flags0, i32 flags1, i32 a, i32 b, i32 count,
                  variptr_u *buffer, variptr_u *buffer_end, i32 c, f32 scale,
                  i32 (*check)(i32));
i32 Collection_CheckDrivingVehicleFn(i32 id);
i32 Collection_CheckFloatingVehicleFn(i32 id);
i32 Collection_CheckFlyingVehicleFn(i32 id);
void Areas_ConfigurePlayersAndResidents(variptr_u *buffer);
void SpecialMoves_Configure(char *filename, variptr_u *buffer,
                            variptr_u *buffer_end, SPECIALMOVEFIXUP_s *fixup);
void initHose();

// GLOBAL: LEGOBATMAN 0x00936288
extern char g_unk00936288[];
// GLOBAL: LEGOBATMAN 0x00936570
extern char g_unk00936570[];
// GLOBAL: LEGOBATMAN 0x009c58a0
extern UnkCollection4f7920 g_unk009c58a0;
// GLOBAL: LEGOBATMAN 0x009c58b8
extern UnkCollection4f7920 g_unk009c58b8;
// GLOBAL: LEGOBATMAN 0x009c58d4
extern UnkCollection4f7920 g_unk009c58d4;
// GLOBAL: LEGOBATMAN 0x009c58ec
extern UnkCollection4f7920 g_unk009c58ec;
// GLOBAL: LEGOBATMAN 0x009c5904
extern UnkCollection4f7920 g_unk009c5904;
// GLOBAL: LEGOBATMAN 0x009c591c
extern UnkCollection4f7920 g_unk009c591c;
// GLOBAL: LEGOBATMAN 0x009c5934
extern UnkCollection4f7920 g_unk009c5934;
// GLOBAL: LEGOBATMAN 0x009cd804
extern i32 g_unk009cd804[];
// GLOBAL: LEGOBATMAN 0x00ad0bd8
extern i32 g_unk00ad0bd8[];
// GLOBAL: LEGOBATMAN 0x0096067c
extern i32 PlayerID[2];
// GLOBAL: LEGOBATMAN 0x00963fc4
extern i32 g_unk00963fc4;
// GLOBAL: LEGOBATMAN 0x00a94750
extern i32 g_unk00a94750;
// GLOBAL: LEGOBATMAN 0x0096595c
extern f32 g_unk0096595c;
// GLOBAL: LEGOBATMAN 0x00acd808
extern SPECIALMOVEFIXUP_s *g_unk00acd808;
// GLOBAL: LEGOBATMAN 0x00aca894
extern LEVELDATA_s *LDataList;
// GLOBAL: LEGOBATMAN 0x00aca8a4
extern i32 LEVELCOUNT;

#define LEVELMUSIC(i) (((UnkLevelMusic4f7920 *)LDataList)[i])

// FUNCTION: LEGOBATMAN 0x004f7920
void Unk_004f7920() {
  LoadPerm2();
  AnimInclude_Init("chars\\animincludes.txt", &things_buffer,
                   &things_buffer_end);
  ((void (*)(char *, variptr_u *, variptr_u *))Unk_LoadActionIndex)(
      "chars\\animindexes.txt", &things_buffer, &things_buffer_end);
  CharConfig_ConfigureAll(1, (nufpcomjmp_s *)g_unk00936288);
  SetPlayerIDs(PlayerID[0], PlayerID[1]);
  ExtraCharacterFixUpAfterConfig();
  g_unk00a94750 = g_unk00963fc4 == 0;
  APILoadCharacterModels((APICHARACTERMODELLIST_s *)g_unk00936570, 1,
                         &things_buffer, things_buffer_end, 1, 0, 0, 1);
  g_unk0096595c = g_unk00850fa4;
  Collection_Init("All", NULL, (Unk640420View *)g_unk00ad0bd8, 0xf,
                  g_unk0096595c);
  FUN_006404a0("Characters", g_unk009cd804, &g_unk009c58b8, 0, 0x4002000, 0, 0,
               0xc, &things_buffer, &things_buffer_end, 0, g_unk0096595c, NULL);
  FUN_006404a0("Vehicles", NULL, &g_unk009c58d4, 0x2000, 0x4000000, 0, 0, 7,
               &things_buffer, &things_buffer_end, 0, g_unk0096595c, NULL);
  FUN_006404a0("Minikits", NULL, &g_unk009c591c, 0x4000000, 0, 0, 0, 0xc,
               &things_buffer, &things_buffer_end, 0, g_unk0096595c, NULL);
  FUN_006404a0("Shop", NULL, &g_unk009c58ec, 0, 0, 0, 1, 0xa, &things_buffer,
               &things_buffer_end, 0, g_unk0096595c, NULL);
  FUN_006404a0("DrivingVehicles", NULL, &g_unk009c58a0, 0x2000, 0x4000000, 0, 0,
               4, &things_buffer, &things_buffer_end, 0, g_unk0096595c,
               Collection_CheckDrivingVehicleFn);
  FUN_006404a0("FloatingVehicles", NULL, &g_unk009c5934, 0x2000, 0x4000000, 0,
               0, 5, &things_buffer, &things_buffer_end, 0, g_unk0096595c,
               Collection_CheckFloatingVehicleFn);
  FUN_006404a0("FlyingVehicles", NULL, &g_unk009c5904, 0x2000, 0x4000000, 0, 0,
               5, &things_buffer, &things_buffer_end, 0, g_unk0096595c,
               Collection_CheckFlyingVehicleFn);
  g_unk009c58d4.flags |= 1;
  g_unk009c591c.flags |= 1;
  g_unk009c58a0.flags |= 1;
  g_unk009c5934.flags |= 1;
  g_unk009c5904.flags |= 1;
  ((void (*)(variptr_u *, variptr_u *))Areas_ConfigurePlayersAndResidents)(
      &things_buffer, &things_buffer_end);
  SpecialMoves_Configure("chars\\specialmoves.txt", &things_buffer,
                         &things_buffer_end, g_unk00acd808);
  CharFlagsUpdate_00433600();
  for (i32 i = 0; i < LEVELCOUNT; i++) {
    if (LDataList[i].flags & 0x400) {
      LEVELMUSIC(i).track1 = music_man.GetTrackHandle(1, "Level_Complete");
      LEVELMUSIC(i).track1_alt = LEVELMUSIC(i).track1;
      LEVELMUSIC(i).track2 = music_man.GetTrackHandle(2, "Level_Complete");
      LEVELMUSIC(i).track2_alt = LEVELMUSIC(i).track2;
      LEVELMUSIC(i).track20 = music_man.GetTrackHandle(0x20, "Level_Complete");
      LEVELMUSIC(i).track20_alt = LEVELMUSIC(i).track20;
    }
  }
  initHose();
}

class FadeBase;
class FadeSystem {
public:
  void Init();
  i32 AddFade(FadeBase *fade);
};
class Customiser {
public:
  static void Configure(char *file, VARIPTR *buffer, VARIPTR *buffer_end, i32 a,
                        i32 b, i32 c, i32 d, i32 e, i32 (*find)(char *));
};
struct vufnt_s;
struct PC_CONTROL_ITEM;
struct PC_CONTROL_CONFIG {
  struct vufnt_s *font;
  void (*draw_background)(f32, f32, f32);
  PC_CONTROL_ITEM **rows;
  void (*play_sound)(i32);
  const char *blocked_keys;
};
typedef struct nusound_filename_info_s nusound_filename_info_s;
struct SFX_FILE_INFO;
struct TEXTENTRY;
struct LEVELOBJECT;
struct LEVELSPLINE;
struct CHARACTERDATA;
struct CHARFIXUP;
struct CHARVARIANT;
struct CHEATENTRY_s;
struct AREAX;
struct EpisodeRec;
struct ACTIONINFO_s;
struct EXTRAACTIONDATA_s;
struct APICHARDATA;
struct GIZAIMESSAGESYS;

void Text_LoadFont(char *path, variptr_u *buf, variptr_u *buf_end);
void Text_InitStringTable(i32 count, variptr_u *buf, variptr_u *buf_end);
void Text_InitTable(TEXTENTRY *entry, i32 first, i32 last);
void Text_LoadStrings(variptr_u *buf, variptr_u *buf_end);
void Text_InitDefaultStrings(void);
void NuStringFilterLoad(char *path, VARIPTR *buf, VARIPTR buf_end);
nusound_filename_info_s *ConfigureMusic(char *file, VARIPTR *bufferStart,
                                        VARIPTR *bufferEnd);
void SfxSetFileTable(SFX_FILE_INFO *records);
void InitSfx(VARIPTR *cursor, VARIPTR end, const char *file);
void FUN_005a5470(i32 a, i32 b);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
void FUN_004a77c0(u32 *p);
void LevelObjects_InitForGame(LEVELOBJECT *tab, VARIPTR *buf, VARIPTR *buf_end,
                              i32 max, i32 name_table_size);
void LevelSplines_InitForGame(LEVELSPLINE *splines);
void SfxThingManager_Create(void);
void RegisterLswGizmoTypes(variptr_u *buffer, variptr_u *buffer_end);
void GameAnimSys_AllocateLevelProgressData(variptr_u *buf, variptr_u *buf_end,
                                           i32 capacity, i32 level_count);
void FUN_00481af0(void);
void Status_LoadVec(void);
void FUN_00477ec0(void);
void SetProceduralAnimationFn(void *function);
CHARACTERDATA *ConfigureCharacterList(char *file, VARIPTR *buffer_start,
                                      VARIPTR *buffer_end, i32 maximum,
                                      i32 *count_out, i32 game_stride,
                                      void **game_out);
void CharScenes_Init(VARIPTR *buf, VARIPTR *buf_end);
void IconScenes_Init(char *path, VARIPTR *buf, VARIPTR *buf_end);
void FixUpCharacters(CHARFIXUP *fixup);
void MiniKits_Init(VARIPTR *buffer, VARIPTR *end);
void CharacterBitsAlloc(u32 *cursor);
void CharVariants_Init(CHARVARIANT *variants, i32 count);
void CheatSys_Init(CHEATENTRY_s *list);
LEVELDATA_s *Levels_ConfigureList(char *path, VARIPTR *buffer,
                                  VARIPTR *buffer_end, i32 max_count,
                                  i32 *count_out, void (*fixup)(LEVELDATA_s *));
void FixUpLevels(void);
AREAX *Areas_ConfigureList(char *path, variptr_u *buffer, variptr_u *buffer_end,
                           i32 max_count, i32 *count_out);
void FUN_004ab9d0();
EpisodeRec *Episodes_ConfigureList(char *path, VARIPTR *buffer,
                                   VARIPTR *buffer_end, i32 max_count,
                                   i32 *count_out);
i32 LevelObject_FindIndexFromName(char *name);
void FUN_00434120();
void InitGameAfterConfig();
void CutScenes_ConfigureList(char *filename, VARIPTR *buffer, VARIPTR end);
void CutScenePlayer_Configure(char *file, VARIPTR *buffer, VARIPTR *end,
                              i16 *a4, i16 *a5, i16 *a6, i16 *a7, i16 *a8,
                              i16 *a9, i16 *a10);
void APICharacterSysInit(VARIPTR *cursor, VARIPTR end, i32 character_count,
                         i32 model_capacity, i32 model_id_capacity,
                         i32 animation_capacity, APICHARDATA *characters,
                         void *lights);
void SetActionInfo(ACTIONINFO_s *action_info,
                   EXTRAACTIONDATA_s *extra_action_data);
void CharPivot_Init(char *file, VARIPTR *buf);
GIZAIMESSAGESYS *CreateGizAIMessageSys(VARIPTR *buffer, VARIPTR *buffer_end,
                                       i32 count);
void LoadVersionName(char *file);
void Game_Configure(char *file, variptr_u *buf, variptr_u buf_end,
                    i32 max_supercounters);
void CopyTables_005f9580(u8 **cursor);
void Unk_00674c30(void);
void Unk_004db8e0(void);
void PcControlRegister(PC_CONTROL_CONFIG *config, VARIPTR *buffer,
                       VARIPTR *end);
extern "C" i32 PcInput_SetValue_0051dfd0(i32 value);
void PcInput_SetValue_0051ff70(i32 v);
void FUN_004f6860(i32 unused, i32 unused2, f32 v);
i32 PcInputCommandAllowed(i32 port, i32 command);
void FUN_00408830(i32 v);
void FUN_004373d0();
void FUN_004ab800(LEVELDATA_s *level);
extern "C" void FUN_0063e9b0(struct Unk63e9b0Owner *object);
void FUN_006c1e90();
void FUN_0070b420();

// GLOBAL: LEGOBATMAN 0x0095eb8c
extern i32 g_unk0095eb8c;
// GLOBAL: LEGOBATMAN 0x009cd0d0
extern volatile i32 g_unk009cd0d0;
// GLOBAL: LEGOBATMAN 0x009443b8
extern char g_unk009443b8[];
// GLOBAL: LEGOBATMAN 0x009cd0d4
extern volatile i32 g_unk009cd0d4;
// GLOBAL: LEGOBATMAN 0x00a958fc
extern nusound_filename_info_s *g_unk00a958fc;
// GLOBAL: LEGOBATMAN 0x009cb1ec
extern void *g_unk009cb1ec;
// GLOBAL: LEGOBATMAN 0x009cb1e4
extern void *g_unk009cb1e4;
// GLOBAL: LEGOBATMAN 0x009cb1e8
extern i32 g_unk009cb1e8;
// GLOBAL: LEGOBATMAN 0x00a97d6c
extern FadeSystem g_unk00a97d6c;
// GLOBAL: LEGOBATMAN 0x0095f8f0
extern FadeBase g_unk0095f8f0;
// GLOBAL: LEGOBATMAN 0x0095f8f8
extern FadeBase g_unk0095f8f8;
// GLOBAL: LEGOBATMAN 0x0095f900
extern FadeBase g_unk0095f900;
// GLOBAL: LEGOBATMAN 0x0095f908
extern FadeBase g_unk0095f908;
// GLOBAL: LEGOBATMAN 0x0095f910
extern FadeBase g_unk0095f910;
// GLOBAL: LEGOBATMAN 0x0095f918
extern FadeBase g_unk0095f918;
// GLOBAL: LEGOBATMAN 0x0095f920
extern FadeBase g_unk0095f920;
// GLOBAL: LEGOBATMAN 0x009cabec
extern FadeSystem *g_unk009cabec;
// GLOBAL: LEGOBATMAN 0x00936e34
extern i32 g_unk00936e34;
// GLOBAL: LEGOBATMAN 0x00ad10a4
extern i32 g_unk00ad10a4;
// GLOBAL: LEGOBATMAN 0x00962144
extern i32 g_unk00962144;
// GLOBAL: LEGOBATMAN 0x00938378
extern char g_unk00938378[];
// GLOBAL: LEGOBATMAN 0x009381d8
extern char g_unk009381d8[];
// GLOBAL: LEGOBATMAN 0x00944054
extern Unk4f6ad0 *g_unk00944054;
// GLOBAL: LEGOBATMAN 0x00ab06e0
extern void (*g_unk00ab06e0)();
// GLOBAL: LEGOBATMAN 0x00acb820
extern i32 CHARCOUNT;
// GLOBAL: LEGOBATMAN 0x00acb82c
extern void *g_unk00acb82c;
// GLOBAL: LEGOBATMAN 0x00acb81c
extern CHARACTERDATA *g_unk00acb81c;
// GLOBAL: LEGOBATMAN 0x00936578
extern char g_unk00936578[];
// GLOBAL: LEGOBATMAN 0x009363bc
extern i16 g_unk009363bc;
// GLOBAL: LEGOBATMAN 0x009363c0
extern i16 g_unk009363c0;
// GLOBAL: LEGOBATMAN 0x009363b0
extern i16 g_unk009363b0[2];
// GLOBAL: LEGOBATMAN 0x00937394
extern char g_unk00937394[];
// GLOBAL: LEGOBATMAN 0x00937dc8
extern char g_unk00937dc8[];
// GLOBAL: LEGOBATMAN 0x00aca554
extern AREAX *g_unk00aca554;
// GLOBAL: LEGOBATMAN 0x00aca560
extern i32 g_unk00aca560;
// GLOBAL: LEGOBATMAN 0x00ad11c0
extern EpisodeRec *g_unk00ad11c0;
// GLOBAL: LEGOBATMAN 0x00ad11c4
extern i32 g_unk00ad11c4;
// GLOBAL: LEGOBATMAN 0x009363b4
extern i16 g_unk009363b4;
// GLOBAL: LEGOBATMAN 0x009363b8
extern i16 g_unk009363b8;
// GLOBAL: LEGOBATMAN 0x009cd834
extern i16 g_unk009cd834;
// GLOBAL: LEGOBATMAN 0x009cd838
extern i16 g_unk009cd838;
// GLOBAL: LEGOBATMAN 0x009cd83c
extern i16 g_unk009cd83c;
// GLOBAL: LEGOBATMAN 0x009cd840
extern i16 g_unk009cd840;
// GLOBAL: LEGOBATMAN 0x009cd844
extern i16 g_unk009cd844;
// GLOBAL: LEGOBATMAN 0x009cd848
extern i16 g_unk009cd848;
// GLOBAL: LEGOBATMAN 0x009cd84c
extern i16 g_unk009cd84c;
// GLOBAL: LEGOBATMAN 0x00942cb0
extern ACTIONINFO_s *g_unk00942cb0;
// GLOBAL: LEGOBATMAN 0x00942cb8
extern char g_unk00942cb8[];
// GLOBAL: LEGOBATMAN 0x00ad210c
extern GIZAIMESSAGESYS *gizaimessagesys;
// GLOBAL: LEGOBATMAN 0x00ad2a50
extern void *g_unk00ad2a50;
// GLOBAL: LEGOBATMAN 0x00ad7448
extern vufnt_s *g_unk00ad7448;
// GLOBAL: LEGOBATMAN 0x00ad7434
extern vufnt_s *g_unk00ad7434;
// GLOBAL: LEGOBATMAN 0x00944098
extern volatile i32 g_unk00944098;

#define THINGS_BUF (&things_buffer)
#define THINGS_END (&things_buffer_end)

// FUNCTION: LEGOBATMAN 0x004f7d80
void Unk_004f7d80(i32 show_legal) {
  if (g_unk0095eb8c == 0)
    Text_LoadFont("stuff\\text\\batman_font_j", THINGS_BUF, THINGS_END);
  else
    Text_LoadFont("stuff\\text\\batman_font", THINGS_BUF, THINGS_END);
  while (g_unk009cd0d0 != 3) {
  }
  Text_InitStringTable(0x3e8, THINGS_BUF, THINGS_END);
  Text_InitTable((TEXTENTRY *)g_unk009443b8, 0, 0x3e7);
  Text_LoadStrings(THINGS_BUF, THINGS_END);
  Text_InitDefaultStrings();
  g_unk009cd0d4 = 1;
  if (show_legal != 0)
    Unk_004f5e40();
  NuStringFilterLoad("stuff\\text\\badwords.txt", THINGS_BUF,
                     things_buffer_end);
  g_unk00a958fc = ConfigureMusic("audio\\music.txt", THINGS_BUF, THINGS_END);
  SfxSetFileTable((SFX_FILE_INFO *)g_unk00a958fc);
  InitSfx(THINGS_BUF, things_buffer_end, "Audio\\Audio.cfg");
  g_unk009cced8 = 1;
  FUN_005a5470((i32)THINGS_BUF, *(i32 *)THINGS_END);
  g_unk009cb1ec = GameBufferAlloc(THINGS_BUF, THINGS_END, 0x80);
  g_unk009cb1e4 = GameBufferAlloc(THINGS_BUF, THINGS_END, 0x80);
  g_unk009cb1e8 = 0;
  ((void (*)(variptr_u *, variptr_u))FUN_004a77c0)(THINGS_BUF,
                                                   things_buffer_end);
  g_unk00a97d6c.Init();
  g_unk00a97d6c.AddFade(&g_unk0095f8f0);
  g_unk00a97d6c.AddFade(&g_unk0095f8f8);
  g_unk00a97d6c.AddFade(&g_unk0095f900);
  g_unk00a97d6c.AddFade(&g_unk0095f908);
  g_unk00a97d6c.AddFade(&g_unk0095f918);
  g_unk00a97d6c.AddFade(&g_unk0095f910);
  g_unk00a97d6c.AddFade(&g_unk0095f920);
  g_unk009cabec = &g_unk00a97d6c;
  if (g_unk00936e34 != 0) {
    g_unk00ad10a4 = 1;
    g_unk00962144 = 0;
  }
  LevelObjects_InitForGame((LEVELOBJECT *)g_unk00938378, THINGS_BUF, THINGS_END,
                           0x2ee, 0x1f40);
  LevelSplines_InitForGame((LEVELSPLINE *)g_unk009381d8);
  LoadPermLoadSaveIconScene();
  g_unk00944054->FUN_004f6ad0((int *)THINGS_BUF, (int)THINGS_END, 0x200);
  SfxThingManager_Create();
  RegisterLswGizmoTypes(THINGS_BUF, THINGS_END);
  GameAnimSys_AllocateLevelProgressData(THINGS_BUF, THINGS_END, 0x280, 0xc);
  ((void (*)(variptr_u *, variptr_u *))FUN_00481af0)(THINGS_BUF, THINGS_END);
  Status_LoadVec();
  g_unk00ab06e0 = FUN_004373d0;
  FUN_00477ec0();
  SetProceduralAnimationFn(FUN_0070b420);
  g_unk00acb81c =
      ConfigureCharacterList("chars\\chars.txt", THINGS_BUF, THINGS_END, 0x148,
                             &CHARCOUNT, 0x240, &g_unk00acb82c);
  CharScenes_Init(THINGS_BUF, THINGS_END);
  IconScenes_Init("stuff\\icons\\", THINGS_BUF, THINGS_END);
  FixUpCharacters((CHARFIXUP *)g_unk00936578);
  MiniKits_Init(THINGS_BUF, THINGS_END);
  CharacterBitsAlloc((u32 *)THINGS_BUF);
  g_unk009363b0[0] = g_unk009363bc;
  g_unk009363b0[1] = g_unk009363c0;
  SetPlayerIDs(g_unk009363b0[0], g_unk009363b0[1]);
  CharVariants_Init((CHARVARIANT *)g_unk00937394, 0xe);
  CheatSys_Init((CHEATENTRY_s *)g_unk00937dc8);
  LDataList = Levels_ConfigureList("levels\\levels.txt", THINGS_BUF, THINGS_END,
                                   0x16d, &LEVELCOUNT, FUN_004ab800);
  FixUpLevels();
  g_unk00aca554 = Areas_ConfigureList("levels\\areas.txt", THINGS_BUF,
                                      THINGS_END, 0x48, &g_unk00aca560);
  FUN_004ab9d0();
  g_unk00ad11c0 = Episodes_ConfigureList("levels\\episodes.txt", THINGS_BUF,
                                         THINGS_END, 6, &g_unk00ad11c4);
  Customiser::Configure("chars\\weirdo\\customiser_data.txt", THINGS_BUF,
                        THINGS_END, g_unk009363b4, g_unk009363b8, 0xc, 0x12,
                        0xf, LevelObject_FindIndexFromName);
  FUN_00434120();
  InitGameAfterConfig();
  CutScenes_ConfigureList("cut\\cutscenes.txt", THINGS_BUF, things_buffer_end);
  CutScenePlayer_Configure("cut\\clips.txt", THINGS_BUF, THINGS_END,
                           &g_unk009cd834, &g_unk009cd838, &g_unk009cd83c,
                           &g_unk009cd840, &g_unk009cd844, &g_unk009cd848,
                           &g_unk009cd84c);
  APICharacterSysInit(THINGS_BUF, things_buffer_end, CHARCOUNT, 0x30, 0x1a3,
                      0x900, (APICHARDATA *)g_unk00acb81c, FUN_0063e9b0);
  SetActionInfo(g_unk00942cb0, (EXTRAACTIONDATA_s *)g_unk00942cb8);
  ((void (*)(char *, variptr_u *, variptr_u))CharPivot_Init)(
      "chars\\pivots.txt", THINGS_BUF, things_buffer_end);
  gizaimessagesys = CreateGizAIMessageSys(THINGS_BUF, THINGS_END, 0x40);
  *(u32 *)THINGS_BUF = (*(u32 *)THINGS_BUF + 0xf) & ~0xfu;
  LoadVersionName("stuff\\version.txt");
  if (g_unk009c5a04 != 0)
    BackDrop_Init("stuff\\starfield.gsc", THINGS_BUF, THINGS_END);
  LoadPerm1();
  Unk_004f7920();
  Game_Configure("stuff\\game.txt", THINGS_BUF, things_buffer_end, 1);
  ((void (*)(variptr_u *, variptr_u))CopyTables_005f9580)(THINGS_BUF,
                                                          things_buffer_end);
  ((void(__fastcall *)(void *))Unk_00674c30)(g_unk00ad2a50);
  Unk_004db8e0();

  PC_CONTROL_CONFIG config;
  memset(&config, 0, sizeof(config));
  vufnt_s *font = g_unk00ad7448;
  u8 keys[4] = {0x3b, 0x3c, 1, 0};
  config.font = font != NULL ? font : g_unk00ad7434;
  config.draw_background = (void (*)(f32, f32, f32))FUN_004f6860;
  config.rows = NULL;
  config.play_sound = FUN_00408830;
  config.blocked_keys = (const char *)keys;
  PcControlRegister(&config, THINGS_BUF, THINGS_END);
  PcInput_SetValue_0051dfd0((i32)FUN_006c1e90);
  PcInput_SetValue_0051ff70((i32)PcInputCommandAllowed);
  things_buffer.void_ptr = (void *)((things_buffer.addr + 0xf) & ~0xf);
  g_unk00944098 = 1;
}

struct Unk004b3560Pad;
struct TIMER;
struct MENU;
struct APIOBJECTSYS_s;
struct vufnt_s;
struct BGPROCREQ;
extern "C" void CreateFadeMaterials(void);
APIOBJECTSYS_s *APIObjectSysInit(i32 size, variptr_u *buf, variptr_u *buf_end);
void Unk_005a0e30(void);
void Unk_SetPanel3DMul_004e0cc0(i32 flag);
i32 NuQFntSetCoordinateSystem(i32 mode);
BGPROCREQ *bgPostRequest(void *fn, void *param, void *data, int size);
void NuFrameBegin(void);
f32 NuFrameEnd(void);
void ReadPads(void);
void FUN_004b3560(Unk004b3560Pad *pad, i32 check_buttons);
void UpdateTimer(TIMER *timer);
void FUN_005360e0();
void __fastcall NuMusic_Process_005380f0(NuMusic *music, f32 delta);
vufnt_s *Text_IsFontLoaded(void);
MENU *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);
i32 NuRndrBeginScene(i32 flags);
void NuRndrEndScene(void);
void NuRndrGradClear(i32 clear_flags, i32 top_colour, i32 bottom_colour,
                     f32 depth);
void FUN_004a9c60(f32 a);
i32 NuSpecialDrawAtAlpha(SpecialSlot *handle, HintMtx *matrix, f32 alpha);
void DrawMenu(i32 paused);
void IntroText_Draw(f32 alpha);
void CutScenes_InitSystem(i32 system);

// GLOBAL: LEGOBATMAN 0x009cced4
extern i32 g_unk009cced4;
// GLOBAL: LEGOBATMAN 0x009cced0
extern APIOBJECTSYS_s *g_unk009cced0;
// GLOBAL: LEGOBATMAN 0x00940f40
extern i32 g_unk00940f40;
// GLOBAL: LEGOBATMAN 0x009cac38
extern i32 g_unk009cac38;
// GLOBAL: LEGOBATMAN 0x009696f0
extern SpecialMtx g_unk009696f0; // identity
// GLOBAL: LEGOBATMAN 0x00ab0950
extern i32 g_unk00ab0950;
// GLOBAL: LEGOBATMAN 0x00a97ba8
extern i32 g_unk00a97ba8;
// GLOBAL: LEGOBATMAN 0x00a96388
extern Unk004b3560Pad g_unk00a96388;
// GLOBAL: LEGOBATMAN 0x00a95ff8
extern f32 g_unk00a95ff8;
// GLOBAL: LEGOBATMAN 0x00ad6974
extern i32 g_unk00ad6974;
// GLOBAL: LEGOBATMAN 0x00a97d70
extern f32 g_unk00a97d70;
// GLOBAL: LEGOBATMAN 0x0099e384
extern i32 GameMenuLevel;
// GLOBAL: LEGOBATMAN 0x00ad341c
extern i32 saveload_status;
// GLOBAL: LEGOBATMAN 0x00a9601c
extern f32 g_unk00a9601c;
// GLOBAL: LEGOBATMAN 0x00acb714
extern i32 CUTSTOPGAME;
// GLOBAL: LEGOBATMAN 0x00936f04
extern i32 g_unk00936f04[];

// The start-up screens: shows the legal/logo objects, each faded in, held and
// faded out in turn, while Unk_004f7d80 loads the permanent data in the
// background. Without them the data is loaded in the foreground.
// FUNCTION: LEGOBATMAN 0x004f84b0
void FUN_004f84b0(void) {
  WORLDINFO_s *world;
  FUN_004f53f0();
  CreateFadeMaterials();
  if (g_unk009cced4 == 0) {
    g_unk009cced0 = APIObjectSysInit(0x1648, THINGS_BUF, THINGS_END);
  }
  ((void (*)(i32))Unk_005a0e30)(1);
  g_unk00944098 = 0;
  g_unk009cced8 = 0;
  world = WORLD;
  WORLD = NULL;
  if (g_unk00940f40 != 0 && g_unk009cac38 == 0) {
    SpecialSlot save_icon;
    SpecialSlot legal;
    SpecialSlot logo;
    HintMtx save_icon_mtx;
    SpecialMtx legal_mtx;
    SpecialMtx logo_mtx;
    HintVec scale;
    f32 save_icon_time;
    f32 menu_time;
    f32 card_time;
    f32 legal_time;
    f32 logo_time;
    f32 intro_time;
    f32 elapsed;
    f32 fade_out;
    f32 alpha;
    g_unk00a95fe0 = g_unk00a95fe4;
    elapsed = 0.0f;
    fade_out = g_unk0094414c;
    *(SpecialMtx *)pNuCam = g_unk009696f0;
    ((Cam4f5ae0 *)pNuCam)->f4c = 0.15f;
    ((Cam4f5ae0 *)pNuCam)->f50 = 10000.0f;
    FUN_006f1e80(pNuCam);
    Unk_SetPanel3DMul_004e0cc0(g_unk009c59cc->f10);
    NuQFntSetCoordinateSystem(3);
    memset(&save_icon, 0, sizeof(save_icon));
    scale.x = scale.y = scale.z = 0.125f;
    NuMtxSetScale(&save_icon_mtx, &scale);
    save_icon_mtx.m[3][2] = 1.0f;
    save_icon_time = Unk_004f4e70(2.5f);
    g_unk009cd0d0 = 3;
    menu_time = 0.0f;
    card_time = 0.0f;
    if (g_unk00ab0950 != 0) {
      card_time = Unk_004f4e70(0.2f);
    }
    memset(&legal, 0, sizeof(legal));
    legal_time = 0.0f;
    if (g_unk00a96070 == 0) {
      logo_time = 0.0f;
    } else {
      logo_time = Unk_004f4e70(4.0f);
    }
    g_unk009cd0d8 = 0.0f;
    memset(&logo, 0, sizeof(logo));
    memset(g_unk009ccee0, 0, sizeof(g_unk009ccee0));
    intro_time = Unk_004f4e70(3.0f);
    bgPostRequest((void *)Unk_004f7d80, NULL, NULL, 0);
    while (g_unk00944098 == 0 || fade_out > 0.0f) {
      NuFrameBegin();
      g_unk00a97ba8 = 1;
      ReadPads();
      FUN_004b3560(&g_unk00a96388, 0);
      Unk_004f5740(legal_time, logo_time);
      if (g_unk009ccedc != NULL && legal_time >= Unk_004f4e70(5.0f) &&
          logo_time >= Unk_004f4e70(4.0f) &&
          g_unk009cd0d8 < g_unk0094413c + g_unk00944140 + 0.1f) {
        if (g_unk009cd0d8 < g_unk0094413c) {
          g_unk009cd0d8 += g_unk00a95fe0;
          if (g_unk009cd0d8 > g_unk0094413c) {
            g_unk009cd0d8 = g_unk0094413c;
          }
        } else if (g_unk00944098 != 0) {
          g_unk009cd0d8 += g_unk00a95fe0;
        }
      }
      elapsed += g_unk00a95fe0;
      UpdateTimer((TIMER *)&g_unk00a95ff0);
      g_unk00ad6974 = NuFmod(g_unk00a95ff8, 0.2f) < 0.1f ? 1 : 0;
      if (g_unk00a28b4c == 0) {
        FUN_005360e0();
        NuMusic_Process_005380f0(&music_man, g_unk00a95fe0);
      }
      if (save_icon_time < Unk_004f4e70(2.5f) && g_unk00a958b4 != NULL) {
        if (save_icon_time == 0.0f && !NuSpecialExistsFn(&save_icon)) {
          if (!NuSpecialFind(g_unk00a958b4, &save_icon, g_unk0093837c, 1)) {
            save_icon_time = Unk_004f4e70(2.5f);
          }
        } else {
          save_icon_time += g_unk00a95fe0;
          if (save_icon_time > Unk_004f4e70(2.5f)) {
            save_icon_time = Unk_004f4e70(2.5f);
          }
        }
      }
      if (menu_time < g_unk00944148 + g_unk0094414c &&
          save_icon_time >= Unk_004f4e70(2.5f) && Text_IsFontLoaded()) {
        if (g_unk009cd0d0 == 0) {
          NewMenuBatte(7, 0, -1);
          g_unk00a97d70 = -1.0f;
          g_unk009cd0d0 = 1;
        }
        if (g_unk009cd0d0 == 1 && GameMenuLevel == 0) {
          g_unk009cd0d0 = 2;
        }
        if (g_unk009cd0d0 == 2) {
          menu_time += g_unk00a95fe0;
          if (menu_time >= g_unk00944148 + g_unk0094414c) {
            g_unk009cd0d0 = 3;
          }
        }
      }
      if (card_time < Unk_004f4e70(0.2f) &&
          save_icon_time >= Unk_004f4e70(2.5f) && g_unk009cd0d0 == 3 &&
          g_unk009cd0d4 != 0 && saveload_status == 1 && GameMenuLevel == 0) {
        card_time += g_unk00a95fe0;
        if (card_time >= Unk_004f4e70(0.2f)) {
          card_time = Unk_004f4e70(0.2f);
        }
      }
      if (legal_time < Unk_004f4e70(5.0f) &&
          save_icon_time >= Unk_004f4e70(2.5f) && g_unk009cd0d0 == 3 &&
          card_time >= Unk_004f4e70(0.2f) && g_unk009cd0c4 != 0) {
        if (legal_time == 0.0f && !NuSpecialExistsFn(&legal)) {
          if (g_unk009cd0c0 == NULL || !FUN_004f6080(&legal_mtx, &legal)) {
            legal_time = Unk_004f4e70(5.0f);
          }
        } else {
          legal_time += g_unk00a95fe0;
          if (legal_time > Unk_004f4e70(5.0f)) {
            legal_time = Unk_004f4e70(5.0f);
          }
        }
      }
      if (logo_time < Unk_004f4e70(4.0f) &&
          save_icon_time >= Unk_004f4e70(2.5f) && g_unk009cd0d0 == 3 &&
          card_time >= Unk_004f4e70(0.2f) && legal_time >= Unk_004f4e70(5.0f) &&
          g_unk009cd0c4 != 0) {
        if (logo_time == 0.0f && !NuSpecialExistsFn(&logo)) {
          if (g_unk009cd0c8 == NULL ||
              !FindSpecialMtx_004f6180(&logo, &logo_mtx)) {
            logo_time = Unk_004f4e70(4.0f);
          }
        } else {
          logo_time += g_unk00a95fe0;
          if (logo_time > Unk_004f4e70(4.0f)) {
            logo_time = Unk_004f4e70(4.0f);
          }
        }
      }
      if (intro_time < Unk_004f4e70(3.0f) &&
          save_icon_time >= Unk_004f4e70(2.5f) && g_unk009cd0d0 == 3 &&
          card_time >= Unk_004f4e70(0.2f) && legal_time >= Unk_004f4e70(5.0f) &&
          g_unk009cd0bc >= 0.1f && logo_time >= Unk_004f4e70(4.0f) &&
          Text_IsFontLoaded() && g_unk009cd0d4 != 0) {
        intro_time += g_unk00a95fe0;
        if (intro_time > Unk_004f4e70(3.0f)) {
          intro_time = Unk_004f4e70(3.0f);
        }
      }
      if (g_unk00944098 != 0 && save_icon_time >= Unk_004f4e70(2.5f) &&
          g_unk009cd0d0 == 3 && card_time >= Unk_004f4e70(0.2f) &&
          legal_time >= Unk_004f4e70(5.0f) && logo_time >= Unk_004f4e70(4.0f) &&
          g_unk009cd0bc >= 0.1f && intro_time >= Unk_004f4e70(3.0f) &&
          g_unk009cd0d8 >= g_unk00944140 + g_unk0094413c) {
        fade_out -= g_unk00a95fe0;
        if (fade_out < 0.0f) {
          fade_out = 0.0f;
        }
      }
      NuRndrBeginScene(1);
      NuRndrGradClear(0xf00, 0x80000000, 0x80000000, 1.0f);
      Unk_004f5ae0();
      *(SpecialMtx *)pNuCam = g_unk009696f0;
      FUN_004f4ea0();
      ((Cam4f5ae0 *)pNuCam)->f4c = 0.15f;
      ((Cam4f5ae0 *)pNuCam)->f50 = 10000.0f;
      FUN_006f1e80(pNuCam);
      if (fade_out >= 0.1f && g_unk0094419c > 0.0f) {
        if (fade_out < g_unk0094414c) {
          alpha = (fade_out - 0.1f) / (g_unk0094414c - 0.1f);
        } else if (g_unk0094419c < 0.25f) {
          alpha = g_unk0094419c * 4.0f;
        } else {
          alpha = 1.0f;
        }
        alpha *=
            NuSinApprox((i32)(NuFmod(g_unk0094419c, 0.5f) * 2.0f * 65536.0f)) *
                0.1f +
            0.9f;
        FUN_004a9c60(alpha);
      }
      if (fade_out == g_unk0094414c) {
        alpha = FUN_004f6970(save_icon_time, 2.5f);
        if (alpha > 0.0f) {
          NuSpecialDrawAtAlpha(&save_icon, &save_icon_mtx, alpha);
        }
        DrawMenu(0);
        alpha = FUN_004f6970(legal_time, 5.0f);
        if (alpha > 0.0f) {
          NuSpecialDrawAtAlpha(&legal, (HintMtx *)&legal_mtx, alpha);
        }
        alpha = FUN_004f6970(logo_time, 4.0f);
        if (alpha > 0.0f) {
          NuSpecialDrawAtAlpha(&logo, (HintMtx *)&logo_mtx, alpha);
        }
        FUN_004f4720(elapsed, g_unk009cd0d8);
        alpha = FUN_004f6970(intro_time, 3.0f);
        if (alpha > 0.0f) {
          IntroText_Draw(alpha);
        }
      }
      NuRndrEndScene();
      g_unk00a95fe0 = NuFrameEnd();
      if (g_unk00a95fe0 > g_unk00a9601c && CUTSTOPGAME == 0) {
        g_unk00a95fe0 = g_unk00a9601c;
      }
    }
    FUN_004f6130();
    if (g_unk009cd0c8 != NULL) {
      NuGScnRemove(g_unk009cd0c8);
      g_unk009cd0c8 = NULL;
    }
    WORLD = world;
  } else {
    g_unk009cd0d0 = 3;
    Unk_004f7d80(0);
    if (g_unk009cd0c0 != NULL) {
      NuGScnRemove(g_unk009cd0c0);
      g_unk009cd0c0 = NULL;
    }
    FUN_004f4e40();
    FUN_004f5d40();
    if (g_unk009cd0c8 != NULL) {
      NuGScnRemove(g_unk009cd0c8);
      g_unk009cd0c8 = NULL;
    }
    WORLD = world;
  }
  CutScenes_InitSystem((i32)g_unk00936f04);
}

// FUNCTION: LEGOBATMAN 0x004f9840
void Unk_004f9840(void) {}
