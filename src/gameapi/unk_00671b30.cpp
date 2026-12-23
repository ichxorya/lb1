// gameapi/unk_00671b30.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gameapi_types.h"

// FUNCTION: LEGOBATMAN 0x00671d10
static void MtxCopy_00671d10(f32 *dst, f32 *src) {
  dst[0] = src[0];
  dst[1] = src[1];
  dst[2] = src[2];
  dst[3] = src[3];
  dst[4] = src[4];
  dst[5] = src[5];
  dst[6] = src[6];
  dst[7] = src[7];
  dst[8] = src[8];
  dst[9] = src[9];
  dst[10] = src[10];
  dst[11] = src[11];
  dst[12] = src[12];
  dst[13] = src[13];
  dst[14] = src[14];
  dst[15] = src[15];
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00671d70
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00671dd0
static void NuMtxSetTransInline(f32 *m, f32 *v);

// 23 bytes, m in ecx, v in eax.
// FUNCTION: LEGOBATMAN 0x00671df0
static void NuMtxSetDiagInline(f32 *m, f32 *v) {
  m[0] = v[0];
  m[5] = v[1];
  m[10] = v[2];
  m[15] = v[3];
}

// FUNCTION: LEGOBATMAN 0x00671b30
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00671b50
static i32 NuAngSubInline(i32 a, i32 b);

// A second copy of NuAngSubInline's body; the header it came from is unknown.
// FUNCTION: LEGOBATMAN 0x00671b70
static i32 NuRotDiffInline(i32 a, i32 b) {
  i32 d = (a - b) & 0xffff;
  if (d >= 0x8000)
    d -= 0x10000;
  return d;
}
// FUNCTION: LEGOBATMAN 0x00671b90
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00671c30
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00671c40
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00671c60
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00671c80
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x00671ca0
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x00671cc0
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x00671ce0
static void NuVec4NormInline(f32 *out, f32 *v);
// FUNCTION: LEGOBATMAN 0x00671d00
static void NuVecCrossInline(f32 *out, f32 *a, f32 *b);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00671b30(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_00671b30(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_00671c80(f32 *v) {
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
}

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_00671ce0(f32 *v) {
  NuVec4NormInline(v, v + 4);
  NuVecCrossInline(v, v + 4, v + 8);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_00671dd0(f32 *v, i32 i) {
  NuMtxSetTransInline(v + 16, v);
}

// Keeps the angle-difference and diagonal copies above alive.
void Unk_InlineUser_00671b50(f32 *v, i32 *a, i32 i) {
  a[0] = NuAngSubInline(a[1], i);
  a[2] = NuRotDiffInline(a[3], i);
  NuMtxSetDiagInline(v + 16, v);
}

struct NuVecAng_s {
  f32 x, y, z;
  i16 ax, ay, az;
};

// FUNCTION: LEGOBATMAN 0x00671e10
static void MtxMul_00671e10(f32 *dst, f32 *a, f32 *b) {
  __declspec(align(16)) f32 t[16];
  t[0] = (a[0] * b[0]) + a[1] * b[4] + a[2] * b[8] + a[3] * b[12];
  t[1] = a[1] * b[5] + a[0] * b[1] + a[2] * b[9] + a[3] * b[13];
  t[2] = a[1] * b[6] + a[0] * b[2] + a[2] * b[10] + a[3] * b[14];
  t[3] = 0.0f;
  t[4] = a[5] * b[4] + b[0] * a[4] + a[6] * b[8] + b[12] * a[7];
  t[5] = a[5] * b[5] + a[4] * b[1] + a[6] * b[9] + b[13] * a[7];
  t[6] = a[5] * b[6] + a[4] * b[2] + a[6] * b[10] + b[14] * a[7];
  t[7] = 0.0f;
  t[8] = a[9] * b[4] + b[0] * a[8] + a[10] * b[8] + a[11] * b[12];
  t[9] = a[9] * b[5] + a[8] * b[1] + a[10] * b[9] + a[11] * b[13];
  t[10] = a[9] * b[6] + a[8] * b[2] + a[10] * b[10] + a[11] * b[14];
  t[11] = 0.0f;
  t[12] = a[13] * b[4] + b[0] * a[12] + a[14] * b[8] + a[15] * b[12];
  t[13] = a[13] * b[5] + a[12] * b[1] + a[14] * b[9] + a[15] * b[13];
  t[14] = a[13] * b[6] + a[12] * b[2] + a[14] * b[10] + a[15] * b[14];
  t[15] = 1.0f;
  MtxCopy_00671d10(dst, t);
}

// FUNCTION: LEGOBATMAN 0x00671fd0
static __declspec(noinline) u8 *FUN_00671fd0(u8 *p) { return p + 0x30; }

// Keeps FUN_00671fd0 alive and static: its callers are not known.
u8 *Unk_InlineUser_00671fd0(u8 *p) { return FUN_00671fd0(p); }

struct Mtx00671fe0 {
  f32 m[16];
  Mtx00671fe0 *FUN_00671fe0(f32 *src);
};

// FUNCTION: LEGOBATMAN 0x00671fe0
Mtx00671fe0 *Mtx00671fe0::FUN_00671fe0(f32 *src) {
  NuMtxCopyInline(m, src);
  return this;
}

// GLOBAL: LEGOBATMAN 0x0086ed24
extern char g_unk0086ed24[];

// FUNCTION: LEGOBATMAN 0x00671ff0
static i32 Customise_FindLetter(char character) {
  i32 letter;
  for (letter = 0; letter < 38; ++letter) {
    if (g_unk0086ed24[letter] == character) {
      break;
    }
  }
  if (letter >= 38) {
    return 0;
  }
  return letter;
}
// Keeps Customise_FindLetter alive and static until its callers are in this
// file.
void Unk_InlineUser_00671ff0(char *s, i32 *out) {
  out[0] = Customise_FindLetter(s[0]);
  out[1] = Customise_FindLetter(s[1]);
}

// FUNCTION: LEGOBATMAN 0x00672020
void __stdcall Vec_SetRandomZ(NuVecAng_s *v) {
  v->az = 0;
  v->z = qrand() * 1.5259021893143654e-05 * 0.5 * 0.5;
  v->ax = 0;
  v->ay = 0;
  v->y = 0.0f;
  v->x = 0.0f;
}

extern f32 FRAMETIME;
i32 RotDiff(u16 current, u16 target);

struct CustomPieceAnim {
  f32 duration;      // 0x0
  f32 elapsed;       // 0x4
  f32 hold_time;     // 0x8
  u16 start_angle;   // 0xc
  u16 target_angle;  // 0xe
  u16 current_angle; // 0x10
};

// FUNCTION: LEGOBATMAN 0x00672070
void __stdcall UpdateCustomPieceAnim(CustomPieceAnim *anim, u16 minimum,
                                     u16 maximum) {
  if (anim->elapsed < anim->duration) {
    anim->elapsed += FRAMETIME;
    if (anim->elapsed >= anim->duration) {
      anim->elapsed = anim->duration;
      anim->hold_time = qrand() * 1.5259021893143654e-05 * 0.5 + 0.5;
    }
    f32 s =
        NuSinApprox(0x4000 - (i32)(anim->elapsed / anim->duration * -32768.0));
    f64 difference = RotDiff(anim->start_angle, anim->target_angle);
    anim->current_angle =
        (u16)(difference * (1.0 - (s + 1.0) * 0.5) + anim->start_angle);
  } else {
    anim->hold_time -= FRAMETIME;
    if (anim->hold_time <= 0.0f) {
      anim->start_angle = anim->current_angle;
      f64 difference = RotDiff(minimum, maximum);
      anim->target_angle =
          (u16)(qrand() * 1.5259021893143654e-05 * difference + minimum);
      anim->elapsed = 0.0f;
      anim->duration = qrand() * 1.5259021893143654e-05 + 1.0;
    }
  }
}

struct NameFlag00672220 {
  const char *name;
  u32 a;
  u32 b;
};

extern NameFlag00672220 g_nameFlags00672220[];

struct Obj00672220 {
  char pad0[0x910];
  const char *name;
};

struct Out00672220 {
  char pad0[0x14];
  u32 a;
  u32 b;
};

// FUNCTION: LEGOBATMAN 0x00672220
void __stdcall Obj_ApplyNameFlags(Out00672220 *out, Obj00672220 *obj) {
  NameFlag00672220 *e = g_nameFlags00672220;
  if (e->name != 0) {
    do {
      if (NuStrICmp(obj->name, e->name) == 0) {
        out->a |= e->a;
        out->b |= e->b;
        return;
      }
      e++;
    } while (e->name != 0);
  }
}

struct Unk672520View {
  char pad0[0x4c];
  i32 vals[8];
  f32 weights[8];
  i32 Get(i32 i);
};

struct Unk6723b0View {
  char pad0[0x80];
  i32 v[16];
  i32 Sum();
  i32 FindNth(i32 n);
};

struct Unk672310Inner {
  char pad0[0x2c];
  char *tbl[11];
  char pad1[0x17c - 0x58];
  u8 ids[11];
};

struct Unk672310View {
  char pad0[4];
  Unk672310Inner *inner;
  u32 Mask(u16 *idx, i32 sel, i32 unused, i32 mode);
};

extern i32 GAMEDEMO;
i32 Game_100PercentComplete();
i32 InCollectList_Index(i32 id, struct CollectEntry_s *list, i32 count);
i32 Collection_Got(i32 id);
i32 FUN_00640950(i32 a, u32 mask);

struct Entry672270 {
  char pad0[4];
  u16 id;
  char pad6[0xb];
  u8 b11;
  u16 f12;
  u32 f14;
};

struct Ent00672d90 {
  char *name;
  char pad4[0xe];
  u16 f12;
};
struct Tab00672d90 {
  char pad0[0x2c];
  Ent00672d90 *t[1];
};
struct Unk672c00View;
struct Cls00672d90 {
  char pad0[4];
  Tab00672d90 *p4;
  Ent00672d90 *Get(i32 a, i32 b) {
    return (Ent00672d90 *)((char *)p4->t[a] + b * 0x2c);
  }
  i32 Fn(i32 a, i32 b);
  i32 Check(Unk672c00View *p);
  i32 Available(Entry672270 *e);
};

// FUNCTION: LEGOBATMAN 0x00672270
i32 Cls00672d90::Available(Entry672270 *e) {
  if (GAMEDEMO) {
    if (!(e->f12 & 0x10))
      goto ok;
    return 0;
  }
  if ((e->f12 & 0x180) && !Game_100PercentComplete())
    return 0;
  if (e->id != 0xffff) {
    if (InCollectList_Index((i16)e->id, 0, 0) == -1)
      goto ok;
    if (!Collection_Got((i16)e->id))
      return 0;
  }
  {
    u32 m = e->f14 & 0xc;
    if (m && !FUN_00640950(-1, m))
      return 0;
  }
  if (e->b11 != 0xff && !FUN_00640950((i8)e->b11, 0))
    return 0;
ok:
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00672310
u32 Unk672310View::Mask(u16 *idx, i32 sel, i32 unused, i32 mode) {
  u32 r = 0;
  for (i32 i = 0; i < 11; i++) {
    if (inner->ids[i] != 0xff &&
        !(inner->tbl[i][idx[i] * 0x2c + 0x12] & 0x40)) {
      if ((mode == 0 && i != sel) || (mode == 1 && i == sel)) {
        r |= 1 << inner->ids[i];
      }
    }
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x00672380
i32 Unk6723b0View::FindNth(i32 n) {
  i32 count = 0;
  for (i32 i = 0; i < 16; i++) {
    if (v[i] != 0) {
      if (count == n) {
        return i;
      }
      count++;
    }
  }
  return 16;
}

// FUNCTION: LEGOBATMAN 0x006723b0
i32 Unk6723b0View::Sum() {
  i32 s = 0;
  for (i32 i = 0; i < 16; i++)
    s += v[i];
  return s;
}

struct Unk672460View {
  char pad0[0x1bc];
  f32 f1bc[1];
  i32 Check(i32 i);
};

struct Unk6723e0Player {
  char pad0[0x1fc];
  u32 flags1fc;
  u32 Bit7() const { return (flags1fc >> 7) & 1; }
};
extern Unk6723e0Player *Player[2];

struct Unk6723e0View {
  char pad0[0x7c];
  i32 f7c;
  i32 Select(i32 arg);
};

// STUB: LEGOBATMAN 0x006723e0
i32 Unk6723e0View::Select(i32 arg) {
  u32 p1 = Player[0]->Bit7();
  Unk6723e0Player *q = Player[1];
  i32 v;

  if (p1 && (q->flags1fc & 0x80)) {
    return arg;
  }
  if (p1 > 0) {
    if ((f7c && arg == 1) || (!f7c && arg == 0)) {
      return 0;
    }
  }
  if (Player[1]->Bit7()) {
    if ((f7c && arg == 0) || (!f7c && arg == 1)) {
      return 1;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00672460
i32 Unk672460View::Check(i32 i) {
  return *(f32 *)((char *)this + i * 0x60 + 0x1bc) < 2.0f;
}

struct Unk672490View {
  char pad0[0x4c];
  i32 f4c[2];
  f32 f54[2];
  char pad5c[0x64 - 0x5c];
  f32 f64[2];
  void Fn(i32 a, i32 b);
};

// FUNCTION: LEGOBATMAN 0x00672490
void Unk672490View::Fn(i32 a, i32 b) {
  Unk6723b0View *set = (Unk6723b0View *)this;
  i32 total = set->Sum();
  for (i32 i = 0; i < total; i++) {
    if (set->FindNth(i) == b) {
      f4c[a] = b;
      f54[a] = f64[a] = (f32)i;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00672520
i32 Unk672520View::Get(i32 i) {
  if (weights[i] == 0.0f)
    return vals[i];
  return 0x10;
}

extern f32 FRAMETIME;
extern f32 g_unk0086ed50;
f32 SeekLinearF(f32 current, f32 target, f32 step);

struct Acc00672540 {
  f32 v[2];
  Acc00672540() {
    v[0] = 1.0f;
    v[1] = 1.0f;
  }
};
static const f32 kMin = 1.0f;
static const f32 kMax = 5.0f;
static const f32 kAcc = 10.0f;

struct Cls00672540 {
  char pad0[0x40];
  i32 f40[2];
  char pad48[4];
  i32 f4c[2];
  f32 f54[2];
  f32 f5c[2];
  f32 f64[2];
  f32 f6c[2];
  f32 f74[2];
  void Fn(i32 i);
};

// FUNCTION: LEGOBATMAN 0x00672540
void Cls00672540::Fn(i32 i) {
  i32 slot = i;
  f32 prev = f64[slot];
  if (f74[slot] != 0.0f) {
    i32 s;
    if (f74[slot] > 0.0f) {
      s = 1;
    } else {
      s = -1;
    }
    f54[slot] = (f32)((i32)(f64[slot] + 0.5) + s);
  }
  static Acc00672540 acc;
  double t;
  if (f74[slot] != 0.0f) {
    f32 v = kAcc * FRAMETIME + acc.v[slot];
    acc.v[slot] = v;
    acc.v[slot] = v < kMax ? v : kMax;
    if (f74[slot] != 0.0f) {
      t = f74[slot] + f64[slot];
    } else {
      t = f54[slot];
    }
  } else {
    t = f54[slot];
  }
  f32 *p = &f64[slot];
  *p = SeekLinearF(*p, t, acc.v[slot] * FRAMETIME);
  f6c[slot] = (*p - prev) / FRAMETIME;
  if (f64[slot] == f54[slot] && f74[slot] == 0.0f) {
    acc.v[slot] = kMin;
    f6c[slot] = 0.0f;
    i32 n = ((Unk6723b0View *)this)->Sum();
    while (f64[slot] < 0.0f) {
      f64[slot] = f64[slot] + (f32)n;
    }
    while ((f32)n <= f64[slot]) {
      f64[slot] = f64[slot] - (f32)n;
    }
    f54[slot] = f64[slot];
    f5c[slot] = f64[slot];
    ((Unk672490View *)this)
        ->Fn(slot, ((Unk6723b0View *)this)->FindNth((i32)f64[slot] % n));
    if (f6c[slot] == 0.0f && f4c[slot] < 11) {
      f40[slot] = f6c[slot] != 0.0f ? 0x10 : f4c[slot];
    }
  }
}

enum MenuItemType {
  MENUITEM_HAT,
  MENUITEM_HAIR,
  MENUITEM_HEAD,
  MENUITEM_WEAPON,
  MENUITEM_SPECIAL,
  MENUITEM_ARMS,
  MENUITEM_HANDS,
  MENUITEM_CAPE,
  MENUITEM_BODY,
  MENUITEM_UNDERPANTS,
  MENUITEM_LEGS,
  MENUITEM_RANDOM,
  MENUITEM_NAME,
  MENUITEM_SWAP,
  MENUITEM_TEST,
  MENUITEM_EXIT
};

struct Unk672870Vec;

struct CustomiserInternal {
  void FUN_00672980(Unk672870Vec *pos, f32 value, i32 count);
  void FUN_00672870(Unk672870Vec *pos, Unk672870Vec *fwd, Unk672870Vec *right,
                    Unk672870Vec *up);
  static char *__stdcall MenuGetItemName(MenuItemType type);
  i32 FindSetFromName(char *name);
};

// FUNCTION: LEGOBATMAN 0x00672790
char *__stdcall CustomiserInternal::MenuGetItemName(MenuItemType type) {
  switch (type) {
  case MENUITEM_HAT:
    return "Hat";
  case MENUITEM_HAIR:
    return "Hair";
  case MENUITEM_HEAD:
    return "Head";
  case MENUITEM_WEAPON:
    return "Weapon";
  case MENUITEM_SPECIAL:
    return "Special";
  case MENUITEM_ARMS:
    return "Arms";
  case MENUITEM_HANDS:
    return "Hands";
  case MENUITEM_CAPE:
    return "Cape";
  case MENUITEM_BODY:
    return "Body";
  case MENUITEM_UNDERPANTS:
    return "Underpants";
  case MENUITEM_LEGS:
    return "Legs";
  case MENUITEM_RANDOM:
    return "[Random]";
  case MENUITEM_NAME:
    return "[Name]";
  case MENUITEM_SWAP:
    return "[Swap]";
  case MENUITEM_TEST:
    return "[Test]";
  case MENUITEM_EXIT:
    return "[Exit]";
  }
  return "!UNKNOWN!";
}

extern char g_flag_00aca818;
extern char g_flag_00aca819;
extern u8 g_unk00aca818[];

struct Unk672870Vec {
  f32 x, y, z, w;
};
struct __declspec(align(16)) Unk672870Al {
  f32 x, y, z, w;
};
extern char *GameCam;

// FUNCTION: LEGOBATMAN 0x00672870
void CustomiserInternal::FUN_00672870(Unk672870Vec *pos, Unk672870Vec *fwd,
                                      Unk672870Vec *right, Unk672870Vec *up) {
  Unk672870Al v[2];
  Unk672870Al &r = v[0];
  Unk672870Al &t = v[1];
  t.x = *(f32 *)(GameCam + 0x11c);
  t.y = *(f32 *)(GameCam + 0x120);
  t.z = *(f32 *)(GameCam + 0x124);
  r.x = t.x - pos->x;
  r.y = t.y - pos->y;
  r.z = t.z - pos->z;
  fwd->x = r.x;
  fwd->y = r.y;
  fwd->z = r.z;
  fwd->w = r.w;
  *(Unk672870Vec *)&t = *fwd;
  t.y = 0.0f;
  NuVecCross((struct nuvec_s *)&r, (struct nuvec_s *)fwd, (struct nuvec_s *)&t);
  right->x = r.x;
  right->y = r.y;
  right->z = r.z;
  right->w = r.w;
  NuVecNorm((struct nuvec_s *)right, (struct nuvec_s *)right);
  right->w = 1.0f;
  NuVecCross((struct nuvec_s *)&r, (struct nuvec_s *)fwd,
             (struct nuvec_s *)right);
  up->x = r.x;
  up->y = r.y;
  up->z = r.z;
  up->w = r.w;
  NuVecNorm((struct nuvec_s *)up, (struct nuvec_s *)up);
  up->w = 1.0f;
}

struct nuvec_s;
void *AddGameMessage(char *text, nuvec_s *position, float scale,
                     nuvec_s *target_position, float target_scale,
                     unsigned char red, unsigned char green, unsigned char blue,
                     u32 flags, float duration);
extern char *g_unk00936e6c;

// FUNCTION: LEGOBATMAN 0x00672980
void CustomiserInternal::FUN_00672980(Unk672870Vec *pos, f32 value, i32 count) {
  if (count <= 10) {
    Unk672870Al fwd, right, up;
    FUN_00672870(pos, (Unk672870Vec *)&fwd, (Unk672870Vec *)&right,
                 (Unk672870Vec *)&up);
    f32 uy = up.y;
    f32 s = (f32)(value * 0.75 * 2.1f);
    Unk672870Vec d;
    f32 ux = up.x;
    d.x = ux * s;
    d.y = uy * s;
    d.z = up.z * s;
    Unk672870Vec p;
    p.x = pos->x + d.x;
    p.y = d.y + pos->y;
    p.z = pos->z + d.z;
    AddGameMessage(g_unk00936e6c, (nuvec_s *)&p, 0.75f, 0, 0.75f, 255, 255, 255,
                   0x87, 0.0f);
    Unk672870Vec q;
    q.x = pos->x - d.x;
    q.y = pos->y - d.y;
    q.z = pos->z - d.z;
    p.x = q.x;
    p.y = q.y;
    p.z = q.z;
    p.w = q.w;
    AddGameMessage(g_unk00936e70, (nuvec_s *)&p, 0.75f, 0, 0.75f, 255, 255, 255,
                   0x87, 0.0f);
  }
}

// FUNCTION: LEGOBATMAN 0x00672ad0
void __stdcall Unk_GetModes_00672ad0(i32 *a, i32 *b) {
  if (g_flag_00aca818) {
    if (!g_flag_00aca819) {
      *a = 0;
      *b = 1;
      return;
    }
  } else if (g_flag_00aca819) {
    *a = 1;
    *b = 1;
    return;
  }
  *a = 0;
  *b = 2;
}

i32 Customiser_GetSlotState_00610300(i32 i);

// FUNCTION: LEGOBATMAN 0x00672b30
i32 __stdcall Unk_NextSlotState_00672b30(i32 i) {
  return (Customiser_GetSlotState_00610300(i) + 1) % 3;
}

// GLOBAL: LEGOBATMAN 0x0086ede8
extern f32 g_unk0086ede8[];
// GLOBAL: LEGOBATMAN 0x00ad2a20
extern f32 g_unk00ad2a20[];

// FUNCTION: LEGOBATMAN 0x00672b50
static __declspec(noinline) i32 FUN_00672b50(i32 index) {
  if (g_unk00a95ff0 - g_unk00ad2a20[index] < g_unk0086ede8[index])
    return 0;
  g_unk00ad2a20[index] = g_unk00a95ff0;
  return 1;
}

// Keeps FUN_00672b50 static and in its register convention until its caller is
// in this file.
i32 Unk_InlineUser_00672b50(i32 *p) { return FUN_00672b50(p[0]); }

extern char *Game_AreaSave;
i32 AllMiniKitsDone(char *p, u32 mask);
i32 Game_100PercentComplete();

struct Unk672c00View {
  char pad0[0x12];
  u16 flags12;
  char pad14[0x14];
  i32 mode28;
};

struct Unk672b80World {
  char pad0[0x14];
  i32 f14;
  char pad18[0x130 - 0x18];
  char *p130;
  char pad134[0x5294 - 0x134];
  char *arr5294[1];
};
Unk672b80World *WorldInfo_CurrentlyActive(void);
int NuSpecialExistsFn(void *sp);

struct Unk672b80Entry {
  char pad0[4];
  char b4;
};

struct Unk672b80View {
  char pad0[4];
  Unk672b80Entry **p4;
  i32 Exists(i32 a, i32 b);
};

// FUNCTION: LEGOBATMAN 0x00672b80
i32 Unk672b80View::Exists(i32 a, i32 b) {
  if (a == 3 || a == 4) {
    return 1;
  }
  Unk672b80World *w = WorldInfo_CurrentlyActive();
  if (w == 0 || w->p130 == 0 || !(w->p130[0x7c] & 0x40)) {
    return 1;
  }
  char *base = w->arr5294[a];
  if (base == 0) {
    return 0;
  }
  char *sp = base + b * 0x24;
  if (p4[a]->b4 != 0) {
    if (NuSpecialExistsFn(sp + 4) == 0) {
      return 0;
    }
  } else if (*(i32 *)(sp + 0x14) == 0) {
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00672c00
i32 Cls00672d90::Check(Unk672c00View *p) {
  if (p->mode28 == 1 && !AllMiniKitsDone(Game_AreaSave, 0x4000)) {
    return 0;
  }
  if (p->mode28 == 2 && !AllMiniKitsDone(Game_AreaSave, 0x8000)) {
    return 0;
  }
  if ((p->flags12 & 0x180) && !Game_100PercentComplete()) {
    return 0;
  }
  return 1;
}

struct Ent00672ed0 {
  u16 w0;
  u16 w2;
  u16 w4;
  char pad6[0x3a - 6];
  u8 b3a;
};
struct Rec00672ed0 {
  char pad0[4];
  i16 s4;
  i16 s6;
  char pad8[0x12 - 8];
  u8 f12;
  char pad13[0x2c - 0x13];
};
struct Tab00672ed0 {
  char pad0[0x2c];
  Rec00672ed0 *t2c;
  Rec00672ed0 *t30;
  Rec00672ed0 *t34;
};
struct Cd00672ed0 {
  char pad0[0x16];
  i16 s16;
  char pad18[0x48 - 0x18];
};
struct Cls00672ed0 {
  char pad0[4];
  Tab00672ed0 *p4;
  i32 Fn(i32 x);
};
Ent00672ed0 *FUN_0060ff90(i32 x, i32 y);
extern Cd00672ed0 *CDataList;

i16 PlayerItemType_FindIXFromName(char *name);
PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);

// FUNCTION: LEGOBATMAN 0x00672c60
i32 CustomiserInternal::FindSetFromName(char *name) {
  if (NuStrICmp(name, "hat") == 0)
    return 0;
  if (NuStrICmp(name, "hair") == 0)
    return 1;
  if (NuStrICmp(name, "head") == 0)
    return 2;
  if (NuStrICmp(name, "cape") == 0)
    return 7;
  if (NuStrICmp(name, "body") == 0)
    return 8;
  if (NuStrICmp(name, "arm") == 0)
    return 5;
  if (NuStrICmp(name, "hand") == 0)
    return 6;
  if (NuStrICmp(name, "weapon") == 0)
    return 3;
  if (NuStrICmp(name, "special") == 0)
    return 4;
  if (NuStrICmp(name, "under_pants") == 0)
    return 9;
  if (NuStrICmp(name, "legs") == 0)
    return 10;
  return -1;
}

// STUB: LEGOBATMAN 0x00672d90
i32 Cls00672d90::Fn(i32 a, i32 b) {
  // The two checks below are members (the call sites load ecx) that ignore
  // this.
  Ent00672d90 *e = (Ent00672d90 *)((char *)p4->t[a] + b * 0x2c);
  if (g_unk009c5a00 != 0) {
    if (a == 7) {
      return 0;
    }
    if (a == 3) {
      i32 ix = PlayerItemType_FindIXFromName(e->name);
      return PlayerItemType_FindFromIx(ix) != 0;
    }
  }
  i32 ok;
  if ((e->f12 & 0x40) || ((Unk672b80View *)this)->Exists(a, b) != 0) {
    ok = 1;
  } else {
    ok = 0;
  }
  i32 c = Check((Unk672c00View *)Get(a, b));
  i32 av = Available((Entry672270 *)Get(a, b));
  if (ok && c && av) {
    return 1;
  }
  return 0;
}

struct Cls00672e50 {
  char pad0[4];
  struct {
    char pad[0x58];
    i32 cnt[1];
  } *p4;
  i32 Fn(i32 start, i32 cat, i32 step);
};

// FUNCTION: LEGOBATMAN 0x00672e50
i32 Cls00672e50::Fn(i32 start, i32 cat, i32 step) {
  i32 n = p4->cnt[cat];
  if (p4 != 0) {
    i32 i = 0;
    if (n > 0) {
      i32 cur = start;
      do {
        cur += step;
        if (step > 0 && cur >= n) {
          cur = 0;
        } else if (step < 0 && cur < 0) {
          cur = n - 1;
        }
        if (((Cls00672d90 *)this)->Fn(cat, cur) != 0) {
          break;
        }
        i++;
      } while (i < n);
      return cur;
    }
    return start;
  }
  return start;
}

// FUNCTION: LEGOBATMAN 0x00672ed0
i32 Cls00672ed0::Fn(i32 x) {
  Ent00672ed0 *e = FUN_0060ff90(x, 0);
  i32 v = -1;
  if (e->b3a != 0 && !(p4->t2c[e->w0].f12 & 0x20) &&
      !(p4->t34[e->w4].f12 & 1)) {
    v = p4->t2c[e->w0].s6;
    if (v == -1) {
      v = p4->t2c[e->w0].s4;
    }
  }
  if (v == -1) {
    v = p4->t30[e->w2].s6;
    if (v == -1) {
      v = p4->t30[e->w2].s4;
    }
  }
  if (v != -1) {
    return CDataList[v].s16;
  }
  return g_unk009631b8;
}

extern f32 g_unk00969630[16];

struct Mtx00672f60 {
  f32 m[16];
  void FUN_00672f60();
};

// FUNCTION: LEGOBATMAN 0x00672f60
void Mtx00672f60::FUN_00672f60() { MtxCopy_00671d10(m, g_unk00969630); }

// GLOBAL: LEGOBATMAN 0x00acaea4
extern i32 g_unk00acaea4[];

// FUNCTION: LEGOBATMAN 0x00672f70
i32 FUN_00672f70(i32 i) { return g_unk00acaea4[i * 3]; }

#include <stdlib.h>
// GLOBAL: LEGOBATMAN 0x009686c0
static f32 g_unk009686c0 = 1.0f;
extern f32 g_unk00ad2a20[];
extern f32 g_unk0086ede8[];
struct Vec00674140 {
  char pad[0x40];
};
extern Vec00674140 g_unk00acae30[];
i32 Customiser_GetSlotState_00610300(i32 i);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

static const f32 g_unk0086ed4c = 2.0f;

struct Slot00672f80 {
  char pad0[0x1bc];
  f32 timer;
  f32 pos[4];
  f32 tgt[4];
  i32 pad24;
  i32 val;
};

struct Cls00672f80 {
  char pad0[0x150];
  f32 f150[4][4];
  char pad190[0x1bc - 0x190];
  void Fn(f32 dt, i32 i);
};

// STUB: LEGOBATMAN 0x00672f80
void Cls00672f80::Fn(f32 dt, i32 i) {
  __declspec(align(16)) f32 a[4];
  __declspec(align(16)) f32 b[4];
  Slot00672f80 *p = (Slot00672f80 *)((char *)this + i * 0x60);
  if (*(f32 *)((char *)this + i * 0x60 + 0x1bc) >= g_unk0086ed4c) {
    p->timer = g_unk0086ed4c;
    return;
  }
  p->timer += dt;
  f64 h = p->timer * 0.5;
  f32 f = 1.0f - (NuSinApprox(0x4000 - (i32)(h * -32768.0)) + 1.0f) * 0.5;
  f32 *g = (f32 *)&g_unk00acae30[i];
  a[0] = g[0];
  a[1] = g[1];
  a[2] = g[2];
  NuVecAddInline(b, f150[i], a);
  NuVecSubInline(a, b, p->tgt);
  NuVecScaleInline(b, a, f);
  a[0] = p->tgt[0] + b[0];
  a[1] = p->tgt[1] + b[1];
  a[2] = p->tgt[2] + b[2];
  NuVec4Copy(p->pos, a);
  f32 x = (f32)p->val;
  *(i32 *)((char *)this + (i * 3 + 0xf) * 0x20) =
      (i32)(x + f * ((f32)g_unk00acaea4[i * 3] - x));
}

struct Cls00674140 {
  char pad0[0x2c];
  i32 f2c[1];
  char pad1[0x54 - 0x30];
  f32 f54[2];
  f32 f5c[6];
  f32 f74[6];
  char pad2[0xc0 - 0x8c];
  i32 fc0[2];
  i32 fc8[1];
  void Fn(i32 i, i32 d);
};

void PlaySfx(char *name, nuvec_s *position);
void NewBuzzFrames(void *pad, i32 frames, i32 a);
void FUN_00611850(i32 x, i32 y);
extern void *g_unk00a96388[];
struct Ent00673ef0 {
  char pad0[0x3a];
  u8 b3a;
};
struct Ent00673ef0 *FUN_0060ff90_2(i32 x, i32 y);
struct Cls00673ef0 {
  char pad0[4];
  struct {
    char pad[0x58];
    i32 cnt[11];
  } *p4;
  char pad8[0x7c - 8];
  i32 f7c;
  char pad80[0x188 - 0x80];
  f32 f188[1];
  void RandomizeCharacter(i32 i);
};

struct Cls00673370 {
  char pad0[4];
  struct {
    char pad[0x58];
    i32 cnt[11];
  } *p4;
  char pad8[0x80 - 8];
  i32 f80[13];
  i32 fb4;
  i32 fb8;
  i32 fbc;
  i32 fc0;
  i32 fc4;
  i32 fc8;
  i32 fcc;
  void FUN_00673130(i32 a, i32 b);
  void Fn();
};

struct Pl00673130 {
  char pad0[0x58];
  u16 a58;
  u16 a5a;
  nuvec_s pos;
  char pad68[0x15b0 - 0x68];
  i16 f15b0;
};

struct Slot00673130 {
  char pad0[0x190];
  i32 f190;
  char pad194[0x1a0 - 0x194];
  nuvec_s v1a0;
  char pad1ac[4];
  u16 f1b0;
  char pad1b2[0x1bc - 0x1b2];
  f32 timer;
  f32 pos[4];
  f32 tgt[4];
  i32 pad1e0;
  i32 val;
};

i32 FUN_00427de0(void *obj, i32 a, i32 b, i32 c);

void FUN_0060ff20(i32 i, i32 v);
// STUB: LEGOBATMAN 0x00673130
void Cls00673370::FUN_00673130(i32 a, i32 b) {
  i32 idx = ((Unk6723e0View *)this)->Select(a);
  if (idx < 0) {
    return;
  }
  Slot00673130 *s = (Slot00673130 *)((char *)this + a * 0x60);
  if (b != 0) {
    s->timer = 0.0f;
    nuvec_s *v = &((Pl00673130 *)Player[idx])->pos;
    NuVec4Set(s->pos, v->x, v->y, v->z, 1.0f);
    NuVec4Copy(s->tgt, s->pos);
    i32 g = g_unk00acaea4[a * 3];
    i32 cur = ((Pl00673130 *)Player[idx])->a58 - 0x8000;
    i32 step = g > cur ? 0x10000 : -0x10000;
    i32 n = 0;
    do {
      i32 nc = cur + step;
      n++;
      f32 dn = NuFabs((f32)(g - nc));
      f32 dc = NuFabs((f32)(g - cur));
      if (dn >= dc) {
        break;
      }
      cur = nc;
    } while (n < 100);
    i32 r = NuRandFloat() > 0.5f ? 0x10000 : -0x10000;
    *(i32 *)((char *)this + (a * 3 + 0xf) * 0x20) = cur + r;
    s->val = cur + r;
  } else {
    s->timer = g_unk0086ed4c;
  }
  FUN_00427de0(Player[idx], s->f190, ((Pl00673130 *)Player[idx])->f15b0, 0);
  ((Pl00673130 *)Player[idx])->pos = s->v1a0;
  ((Pl00673130 *)Player[idx])->a58 = s->f1b0;
  ((Pl00673130 *)Player[idx])->a5a = ((Pl00673130 *)Player[idx])->a58;
  *(i32 *)((char *)this + 0xc8 + a * 4) = 0;
  FUN_0060ff20(a, 0);
}

// FUNCTION: LEGOBATMAN 0x00673370
void Cls00673370::Fn() {
  for (i32 i = 0; i < 2; i++) {
    if (Customiser_GetSlotState_00610300(i) == 2) {
      FUN_00673130(i, 1);
    }
  }
  for (i32 i = 0; i < 16; i++) {
    f80[i] = 1;
    if (i < 11 && p4->cnt[i] == 0) {
      f80[i] = 0;
    }
  }
  fb8 = 0;
  fbc = 0;
  if (g_flag_00aca818 != 0) {
    if (g_flag_00aca819 != 0) {
      goto set;
    }
  } else {
    if (g_flag_00aca819 == 0) {
    set:
      fb4 = 0;
    }
  }
  fc4 = 0;
  fc0 = 0;
  fcc = 0;
  fc8 = 0;
}

extern f32 g_unk00968670[3];
extern char *g_unk00968568[];
extern f32 g_unk00969630[16];
extern char *WORLD;
#include "../nu2api/nu3d/nuhspecial.h"
typedef struct numtx_s numtx_s;
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);

struct Item00673420 {
  char pad0[0x12];
  u8 bits0 : 6;
  u8 none : 1;
  u8 bit7 : 1;
  char pad13[0x2c - 0x13];
};

struct Tab00673420 {
  char pad[0x2c];
  Item00673420 *tab[11];
};

Ent00672ed0 *FUN_0060ff90(i32 x, i32 y);

static __inline i32 Unk_None00673420(Tab00673420 *t, i32 type, i32 pl) {
  return t->tab[type][((u16 *)FUN_0060ff90(pl, 0))[type]].none;
}

struct Cls00673420 {
  char pad0[4];
  Tab00673420 *p4;
  char *MenuGetItemName(i32 type);
  void MenuDrawItem(nuvec_s *pos, f32 scale, i32 type, i32 pl);
};

// FUNCTION: LEGOBATMAN 0x00673420
void Cls00673420::MenuDrawItem(nuvec_s *pos, f32 scale, i32 type, i32 pl) {
  __declspec(align(16)) f32 cam[16];
  __declspec(align(16)) f32 m1[16];
  __declspec(align(16)) f32 m3[16];
  nuhspecial_s h;
  char name[32];
  NuMtxCopyInline(cam, (f32 *)(GameCam + 0xb8));
  NuMtxSetTransInline(cam, g_unk00968670);
  i32 none = 0;
  if (type < 11) {
    none = Unk_None00673420(p4, type, pl);
  }
  if (none) {
    if (type == 7) {
      NuSPrintf(name, "MenuIcon_NoCape");
    } else {
      NuSPrintf(name, "%s_None", g_unk00968568[type]);
    }
  } else {
    NuSPrintf(name, g_unk00968568[type]);
  }
  if (NuSpecialFind(*(nugscn_s **)(WORLD + 0x52ec), &h, name, 1) != 0) {
    MtxCopy_00671d10(m1, g_unk00969630);
    m1[0] = scale;
    m1[5] = scale;
    m1[10] = scale;
    m1[15] = 1.0f;
    MtxMul_00671e10(m3, m1, cam);
    MtxCopy_00671d10(m1, m3);
    NuMtxSetTransInline(m1, (f32 *)pos);
    NuSpecialDrawAtAlpha(&h, (numtx_s *)m1, 1.0f);
    return;
  }
  AddGameMessage(MenuGetItemName(type), pos, 0.15f, 0, 0.0f, 255, 255, 255,
                 0x87, 0.0f);
}

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha);
i32 DrawPanel3DObject(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y,
                      f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                      void *special, i32 rotate_order, f32 alpha);
struct GameObject_s;
char *GameObj_GetName(i32 model, GameObject_s *object, char *buffer,
                      i32 use_file_name);
i32 NuVideoGetAspect(void);
extern f32 g_unk00943814;
extern f32 g_unk00943808;
extern f32 g_unk00943810;
extern f32 g_unk0085cd30;
extern char *g_unk00936e70;
extern i32 g_unk009631a8;
extern i32 g_unk00ad6974;
extern char *g_unk00960894;

struct Cls00673610 {
  char pad0[4];
  char *p4;
  char pad8[0x18 - 8];
  f32 f18[2];
  char pad20[0x28 - 0x20];
  f32 f28;
  i32 f2c[2];
  char pad34[0x7c - 0x34];
  i32 f7c;
  char pad80[0xc0 - 0x80];
  i32 fc0[2];
  i32 fc8[2];
  void MenuDrawNames();
};

// STUB: LEGOBATMAN 0x00673610
void __fastcall Cls00673610_MenuDrawNames(Cls00673610 *self) {
  static f32 sx = g_unk00943814 - 0.1f;
  static f32 sy = -g_unk00943808;
  static f32 sx2 = g_unk00943814;
  static f32 sy2 = -g_unk00943808;
  static f32 sc = 0.375f;
  u32 col[6] = {0xff, 0, 0, 0x7f, 0xbf, 0xff};
  if (self->p4 == 0 || !(0.0f < self->f28)) {
    return;
  }
  i32 modes[2];
  Unk_GetModes_00672ad0(&modes[0], &modes[1]);
  i32 count = modes[1];
  i32 pl = modes[0];
  if (count == 1 && self->f7c != 0) {
    pl = (pl == 0);
  }
  f32 step = 0.05f;
  if (NuVideoGetAspect() != 0) {
    step = 0.2f * 0.2f;
  }
  for (i32 n = count; n > 0; n--) {
    f32 tx, px;
    if (pl == 0) {
      tx = -sx;
      px = -sx2;
    } else {
      tx = sx;
      px = sx2;
    }
    f32 cx = tx;
    u32 align = (pl != 0 ? 6 : 0) + 2;
    if (Customiser_GetSlotState_00610300(pl) == 1) {
      i32 last = 12;
      do {
        if (((char *)FUN_0060ff90(pl, 0))[0x17 + last] != ' ') {
          break;
        }
        last--;
      } while (last > 0);
      i32 rev = 12;
      for (i32 k = 0; k < 12; k++) {
        i32 ci = pl != 0 ? rev - 1 : k;
        char c[4];
        c[0] = ((char *)FUN_0060ff90(pl, 0))[0x18 + ci];
        c[1] = 0;
        i32 sel = self->f2c[pl];
        f32 w;
        if (ci == sel) {
          u32 sh = g_unk00ad6974 != 0 ? 0xff - 0x40 : 0xff;
          SmartTextEx(g_unk00936e6c, cx, sy + 0.075f, 1.0f, sc, sc, sc, align,
                      sh, sh, sh, 1.0f, 1, 0, 0, 0x80);
          SmartTextEx(g_unk00936e70, cx, sy - 0.075f, 1.0f, sc, sc, sc, align,
                      sh, sh, sh, 1.0f, 1, 0, 0, 0x80);
          w = c[0] == 'W' ? 0.7f : 1.0f;
        } else if (ci <= sel || ci < last || c[0] != ' ') {
          w = c[0] == 'W' ? 0.7f : 1.0f;
        } else {
          c[0] = '.';
          w = 1.0f;
        }
        f32 sz = (f32)(w * 0.5);
        sz = (c[0] == 'M' ? 0.9f : 1.0f) * sz;
        SmartTextEx(c, cx, sy, 1.0f, sz, 0.5f, 0.5f, align, (u8)col[pl + 2],
                    (u8)col[pl + 4], (u8)col[pl], 0.75f, 2, 0, 0,
                    (u16)(i64)(self->f28 * 128.0));
        rev--;
        cx += pl != 0 ? -step : step;
      }
    } else {
      char name[16];
      GameObj_GetName(((i16 *)(self->p4 + 0x84))[pl], 0, name, 0);
      SmartTextEx(name, tx, sy, 1.0f, 0.5f, 0.5f, 0.5f, align, (u8)col[pl + 2],
                  (u8)col[pl + 4], (u8)col[pl], 0.75f, 2, 0, 0,
                  (u16)(i64)(self->f28 * 128.0));
      if (self->fc0[pl] != 0 || self->fc8[pl] != 0) {
        SmartTextEx("waiting...", tx, sy + 0.07f, 1.0f, 0.25f, 0.25f, 0.25f,
                    align, (u8)col[pl + 2], (u8)col[pl + 4], (u8)col[pl], 0.75f,
                    2, 0, 0, (u16)(i64)(self->f28 * 128.0));
      }
    }
    f32 alpha = (1.0f - self->f18[pl]) * self->f28;
    DrawPanel3DObject(
        px, sy2, 1.0f, g_unk00943810, g_unk00943810, g_unk00943810, 0, 0, 0,
        (void *)(g_unk009631a8 * 0x10 + *(i32 *)(g_unk00960894 + 0x2b04)), 0,
        alpha);
    i32 sel = ((Cls00672ed0 *)self)->Fn(pl);
    if (sel != -1) {
      if (sel != g_unk009631b8) {
        sel++;
      }
      DrawPanel3DObject(
          px, sy2, 1.0f, g_unk00943810, g_unk00943810, g_unk00943810, 0, 0, 0,
          (void *)(sel * 0x10 + *(i32 *)(g_unk00960894 + 0x2b04)), 0, alpha);
    }
    pl++;
  }
}

f32 NuAtan2(f32 x, f32 y);

struct Cls00673be0 {
  char pad0[0x48];
  i32 f48;
  char pad4c[0x64 - 0x4c];
  f32 f64[2];
  char pad6c[0x80 - 0x6c];
  i32 f80[16];
  void Fn(i32 a);
};

// FUNCTION: LEGOBATMAN 0x00673be0
void Cls00673be0::Fn(i32 a) {
  if (f48 == 0) {
    return;
  }
  ((Cls00672540 *)this)->Fn(a);
  i32 n = ((Unk6723b0View *)this)->Sum();
  Unk672870Al p0;
  Unk672870Al pos;
  f32 *src = (f32 *)&g_unk00acae30[a];
  f32 *dst = &p0.x;
  dst[0] = src[0];
  dst[1] = src[1];
  dst[2] = src[2];
  pos.x = *(f32 *)(GameCam + 0x11c);
  pos.z = *(f32 *)(GameCam + 0x124);
  Unk672870Al dir;
  dir.x = pos.x - p0.x;
  dir.z = pos.z - p0.z;
  f32 ang = (f32)(NuAtan2(dir.x, dir.z) * 180.0 / 3.1415927410125732);
  f32 base = (f32)(ang + f64[a] * 360.0 / n);
  for (i32 j = 0; j < n; j++) {
    i32 ang1 = (i32)(base * 182.04444885253906) - j * 0x10000 / n;
    pos.x = NuSinApprox(ang1) * 0.225f;
    pos.z = NuSinApprox(ang1 + 0x4000) * 0.225f;
    pos.x = p0.x + pos.x;
    pos.y = p0.y + 0.2f;
    pos.z = p0.z + pos.z;
    i32 idx = ((Unk6723b0View *)this)->FindNth(j);
    i32 d = -((i32)(ang * -182.04444885253906) + ang1) & 0xffff;
    if (d >= 0x8000) {
      d -= 0x10000;
    }
    f32 t = d * (1.0f / 65536.0f);
    t = t * 8.0f;
    t = t + 0.5f;
    t = !(t > 0.0f) ? 0.0f : t < 1.0f ? t : 1.0f;
    f32 w = NuFabs(NuSinApprox(0x4000 - (i32)(t * -32768.0f)));
    f32 s = 1.0f - w;
    s = s * 0.7f + 0.8f;
    ((Cls00673420 *)this)->MenuDrawItem((nuvec_s *)&pos, s * 0.16f, idx, a);
    if (((Unk672520View *)this)->Get(a) == idx &&
        Customiser_GetSlotState_00610300(a) == 0) {
      ((CustomiserInternal *)this)
          ->FUN_00672980((Unk672870Vec *)&pos, s * 0.034f, idx);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00673ef0
void Cls00673ef0::RandomizeCharacter(i32 i) {
  PlaySfx("ToggleChar", (nuvec_s *)&g_unk00acae30[i]);
  i32 j;
  if (f7c != 0) {
    j = (i + 1) % 2;
  } else {
    j = i;
  }
  NewBuzzFrames(g_unk00a96388[j * 24], 1, 0);
  i32 k = 0;
  do {
    i32 n = p4->cnt[k];
    if (n >= 1) {
      i32 steps = qrand() / (0xffff / n + 1);
      i32 cur = 0;
      while (steps > 0) {
        cur = ((Cls00672e50 *)this)->Fn(cur, k, 1);
        steps--;
      }
      ((i16 *)FUN_0060ff90(i, 0))[k] = (i16)cur;
    }
    k++;
  } while (k < 11);
  i32 b;
  if (qrand() / 0x8000 == 0 && p4->cnt[1] != 0) {
    b = 0;
  } else {
    b = 1;
  }
  ((Ent00673ef0 *)FUN_0060ff90(i, 0))->b3a = (u8)b;
  FUN_00611850(i, 1);
  f188[i] = 4.0f;
}

struct Cls00674010 {
  char pad0[0x4c];
  i32 f4c[2];
  char pad1[0x6c - 0x54];
  f32 f6c[2];
  char pad2[0x7c - 0x74];
  i32 f7c;
  char pad3[0xc0 - 0x80];
  i32 fc0[2];
  i32 fc8[2];
  i32 GetOption(i32 i) {
    if (f6c[i] == 0.0f) {
      return f4c[i];
    }
    return 0x10;
  }
  void FUN_00672490(i32 a, i32 b);
  void Fn(i32 i);
};
void FUN_0060ff20(i32 i, i32 v);
void GameCam_Blend(void *camera, f32 duration, f32 curve, i32 mode);

// FUNCTION: LEGOBATMAN 0x00674010
void Cls00674010::Fn(i32 i) {
  if (Customiser_GetSlotState_00610300(i) != 0) {
    return;
  }
  if (f6c[i] != 0.0f) {
    return;
  }
  switch (GetOption(i)) {
  case 11:
    ((Cls00673ef0 *)this)->RandomizeCharacter(i);
    break;
  case 12:
    FUN_0060ff20(i, 1);
    break;
  case 13:
    f7c = (f7c + 1) % 2;
    FUN_00672490(0, 0xd);
    FUN_00672490(1, 0xd);
    GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
    NewBuzzFrames(**(void ***)((char *)Player[i] + 0x112c), 1, 0);
    break;
  case 14:
    fc8[i] = 1;
    break;
  case 15:
    fc0[i] = 1;
    break;
  default:
    return;
  }
  GameAudio_PlaySfx(0x43, (nuvec_s *)&g_unk00acae30[i], 0, 0);
}

// FUNCTION: LEGOBATMAN 0x00674140
void Cls00674140::Fn(i32 i, i32 d) {
  if (Customiser_GetSlotState_00610300(i) == 0) {
    f74[i] = 0.0f;
    if (abs(d) < 11 && d != 0) {
      fc8[i] = 0;
      fc0[i] = 0;
      f74[i] = d > 0 ? g_unk009686c0 : -g_unk009686c0;
      if (f54[i] != f5c[i]) {
        f5c[i] = f54[i];
        goto sfx;
      }
    }
    return;
  }
  if (d == 0) {
    return;
  }
  if (g_unk00a95ff0 - g_unk00ad2a20[i] < g_unk0086ede8[i]) {
    return;
  }
  g_unk00ad2a20[i] = g_unk00a95ff0;
  f2c[i] += d;
  while (f2c[i] < 0) {
    f2c[i] += 12;
  }
  f2c[i] %= 12;
sfx:
  GameAudio_PlaySfx(0x6c, (nuvec_s *)&g_unk00acae30[i], 0, 0);
}

extern char g_unk0086ed24[];
struct Cls00674230 {
  char pad0[4];
  struct {
    char pad[0x58];
    i32 cnt[11];
  } *p4;
  char pad8[0x2c - 8];
  i32 f2c[2];
  i32 f34[3];
  i32 f40[2];
  char pad48[0x4c - 0x48];
  i32 f4c[2];
  char pad54[0x6c - 0x54];
  f32 f6c[2];
  char pad74[0x188 - 0x74];
  f32 f188[2];
  void Fn(i32 i, i32 d);
};

// FUNCTION: LEGOBATMAN 0x00674230
void Cls00674230::Fn(i32 i, i32 d) {
  if (d == 0) {
    return;
  }
  if (g_unk00a95ff0 - g_unk00ad2a20[i] < g_unk0086ede8[i]) {
    return;
  }
  g_unk00ad2a20[i] = g_unk00a95ff0;
  if (Customiser_GetSlotState_00610300(i) == 0) {
    if (f6c[i] != 0.0f) {
      return;
    }
    if (f4c[i] >= 11) {
      return;
    }
    if (f6c[i] != 0.0f) {
      return;
    }
    FUN_0060ff90(i, 0);
    i32 c = f40[i];
    if (p4->cnt[c] == 0) {
      return;
    }
    i32 st = ((u16 *)FUN_0060ff90(i, 0))[c];
    i32 r = ((Cls00672e50 *)this)->Fn(st, c, d);
    if (c == 0) {
      ((Ent00673ef0 *)FUN_0060ff90(i, 0))->b3a = 1;
    } else if (c == 1) {
      ((Ent00673ef0 *)FUN_0060ff90(i, 0))->b3a = 0;
    }
    i16 *e = (i16 *)FUN_0060ff90(i, 0);
    e[c] = (i16)r;
    f188[i] = 4.0f;
  } else {
    i32 n;
    for (n = 0; n < f2c[i]; n++) {
      if (((char *)FUN_0060ff90(i, 0))[n + 0x18] == 0) {
        ((char *)FUN_0060ff90(i, 0))[n + 0x18] = ' ';
      }
    }
    char *p = (char *)FUN_0060ff90(i, 0) + f2c[i] + 0x18;
    char ch = *p;
    i32 j;
    for (j = 0; j < 0x26; j++) {
      if (g_unk0086ed24[j] == ch) {
        break;
      }
    }
    i32 k;
    if (j < 0x26) {
      k = j;
    } else {
      k = 0;
    }
    k += d;
    while (k < 0) {
      k += 0x26;
    }
    k %= 0x26;
    *p = g_unk0086ed24[k];
  }
  GameAudio_PlaySfx(0x42, (nuvec_s *)&g_unk00acae30[i], 0, 0);
}

extern f32 g_unk00ad29f4[8];
extern u32 g_unk0095f72c;
extern u32 g_unk0095f740;
extern u32 g_unk0095f744;
extern u32 g_unk0095f748;
extern u32 g_unk0095f74c;
extern u32 g_unk0095f778;
extern u32 g_unk0095f77c;

struct Cls00674420 {
  char pad0[0x6c];
  f32 f6c[2];
  f32 f74[2];
  i32 f7c;
  char pad80[0xc0 - 0x80];
  i32 fc0[2];
  i32 fc8[2];
  void Fn();
};

static __inline i32 Unk_Slot00674420(i32 k, i32 solo) {
  if ((!g_unk00aca818[0] || !g_unk00aca818[1]) && solo != 0) {
    return (k + 1) % 2;
  }
  return k;
}

// STUB: LEGOBATMAN 0x00674420
void Cls00674420::Fn() {
  u32 held = g_unk0095f72c;
  g_unk00ad29f4[7] = 0.0f;
  g_unk00ad29f4[6] = 0.0f;
  g_unk00ad29f4[5] = 0.0f;
  g_unk00ad29f4[4] = 0.0f;
  g_unk00ad29f4[3] = 0.0f;
  g_unk00ad29f4[2] = 0.0f;
  g_unk00ad29f4[1] = 0.0f;
  g_unk00ad29f4[0] = 0.0f;
  for (i32 k = 0; k != 2; k++) {
    u32 *p = (u32 *)&g_unk00a96388[2] + k * 0x18;
    u32 b = p[-1] | p[1];
    u32 a = p[2] | p[0];
    i32 sl = Unk_Slot00674420(k, f7c);
    if (Customiser_GetSlotState_00610300(sl) == 0) {
      f74[sl] = 0.0f;
    }
    if (g_unk00aca818[k] != 0) {
      if ((a & g_unk0095f740) != 0 || (b & g_unk0095f740) != 0) {
        ((Cls00674230 *)this)->Fn(sl, 1);
      } else if ((a & g_unk0095f744) != 0 || (b & g_unk0095f744) != 0) {
        ((Cls00674230 *)this)->Fn(sl, -1);
      } else if ((a & g_unk0095f748) != 0 || (b & g_unk0095f748) != 0) {
        ((Cls00674140 *)this)->Fn(sl, -1);
      } else if ((a & g_unk0095f74c) != 0 || (b & g_unk0095f74c) != 0) {
        ((Cls00674140 *)this)->Fn(sl, 1);
      } else if ((g_unk0095f778 & p[0]) != 0) {
        ((Cls00674010 *)this)->Fn(sl);
      } else if ((held & p[0]) != 0 &&
                 Customiser_GetSlotState_00610300(sl) == 0 && f6c[sl] == 0.0f) {
        fc8[sl] = 1;
      } else if ((p[0] & g_unk0095f77c) != 0) {
        if (Customiser_GetSlotState_00610300(sl) == 1) {
          FUN_0060ff20(sl, 0);
        } else {
          fc0[sl] = 1;
        }
        GameAudio_PlaySfx(0x44, (nuvec_s *)&g_unk00acae30[sl], 0, 0);
      }
    }
  }
}

struct Pl00674610 {
  char pad0[8];
  char anim[0x58 - 8];
  u16 a58;
  u16 a5a;
  f32 pos[3];
  f32 vel[3];
  char pad74[0x98c - 0x74];
  f32 f98c;
  char pad990[0x9d0 - 0x990];
  i16 f9d0;
  char pad9d2[0x15b0 - 0x9d2];
  i16 f15b0;
};

struct Slot00674610 {
  char pad0[0x190];
  i32 f190;
  char pad194[0x1a0 - 0x194];
  f32 v1a0[4];
  i32 f1b0;
  i32 f1b4;
  f32 f1b8;
};

struct Cls00674610 {
  char pad0[4];
  char *p4;
  char pad8[0xc0 - 8];
  i32 fc0[2];
  char padc8[0x150 - 0xc8];
  f32 v150[2][4];
  void FUN_00673130(i32 a, i32 b);
  void Fn(i32 a);
};

void FUN_00612090();
void ResetAnimPacket(void *packet, i32 animation);
extern "C" f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                            f32 end_frame, i32 subtract_blend_out);

struct Unk674610Vec3 {
  f32 x, y, z;
};

// FUNCTION: LEGOBATMAN 0x00674610
void Cls00674610::Fn(i32 a) {
  i32 idx = ((Unk6723e0View *)this)->Select(a);
  if (idx < 0) {
    return;
  }
  FUN_0060ff20(a, 2);
  Slot00674610 *s = (Slot00674610 *)((char *)this + a * 0x60);
  s->f190 = ((Pl00674610 *)Player[idx])->f15b0;
  f32 *from = ((Pl00674610 *)Player[idx])->pos;
  NuVec4Set(s->v1a0, from[0], from[1], from[2], 1.0f);
  s->f1b0 = ((Pl00674610 *)Player[idx])->a5a;
  s->f1b8 = 0.0f;
  s->f1b4 = 0;
  FUN_00612090();
  i16 cur = ((Pl00674610 *)Player[idx])->f15b0;
  if (((i16 *)(p4 + 0x84))[a] != cur) {
    i16 *temp17 = (i16 *)(p4 + 0x84);

    if (FUN_00427de0(Player[idx], (temp17)[a],
                     ((Pl00674610 *)Player[idx])->f15b0, 0) == 0) {
      ((Cls00673370 *)this)->FUN_00673130(a, 0);
      return;
    }
  }
  __declspec(align(16)) f32 t[4];
  f32 *g = (f32 *)&g_unk00acae30[a];
  t[0] = g[0];
  t[1] = g[1];
  t[2] = g[2];
  NuVecAddInline(t, v150[a], t);
  *(Unk674610Vec3 *)((Pl00674610 *)Player[idx])->pos = *(Unk674610Vec3 *)t;
  ((Pl00674610 *)Player[idx])->a5a = (u16)(g_unk00acaea4[a * 3] + 0x8000);
  ((Pl00674610 *)Player[idx])->a58 = ((Pl00674610 *)Player[idx])->a5a;
  *(Unk674610Vec3 *)((Pl00674610 *)Player[idx])->vel =
      *(Unk674610Vec3 *)g_unk00968670;
  fc0[idx] = 1;
  u16 anim = *(u16 *)(p4 + 0xc2 + a * 0x48);
  ResetAnimPacket(((Pl00674610 *)Player[idx])->anim, (i16)anim);
  ((Pl00674610 *)Player[idx])->f9d0 = anim;
  ((Pl00674610 *)Player[idx])->f98c = AnimDuration(
      ((Pl00674610 *)Player[idx])->f15b0, (i16)anim, 0.0f, 0.0f, 1);
}
