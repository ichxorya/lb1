// gameapi/carrying_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "gameapi_types.h"
#include "gameobject_unk.h"
#include <string.h>

// GLOBAL: LEGOBATMAN 0x009604fc
extern i32 LEGOCONTEXT_SUPERCARRY;

// FUNCTION: LEGOBATMAN 0x00645450
i32 SuperCarry_Carrying(GameObject_s *object) {
  if (LEGOCONTEXT_SUPERCARRY != -1 && object->b9db == LEGOCONTEXT_SUPERCARRY) {
    if (object->b9d9 == 2 || object->b9d9 == 3 || object->b9d9 == 6)
      return 1;
  }
  return 0;
}

struct GIZMOBLOWUPTYPE_s;

struct GIZMOBLOWUP_s {
  u8 pad0[0xb0];
  GIZMOBLOWUPTYPE_s *type; // 0xb0
};

struct Unk645490Tech {
  char pad0[0xa0];
  u32 fa0;
  char pad1[0x122 - 0xa4];
  u8 b122;
};
struct Unk645490Obj {
  char pad0[0x9bc];
  Unk645490Tech *tech;
  char pad1[0x9db - 0x9c0];
  char b9db;
  char pad2[0x9e4 - 0x9dc];
  u32 f9e4;
};
struct Unk00642b70Slot {
  u8 active;
  u8 b1;
  char pad2[2];
  f32 f4;
  void *p[2];
  i32 f10;
  char pad14[0xc];
};
extern char g_unk00ad1080[];
#define g_slots ((Unk00642b70Slot *)g_unk00ad1080)

// Stand-in for 0x00642b70 (lives in unk_00642690.cpp): gives FUN_00645490 its
// register convention.
static i32 FUN_00642b70(void *key) {
  i32 i;
  i32 which;
  for (i = 0; i < 1; i++) {
    if (g_slots[i].active) {
      if (g_slots[i].p[0] == key) {
        which = 0;
        goto found;
      }
      if (g_slots[i].p[1] == key) {
        which = 1;
        goto found;
      }
    }
  }
  return 0;
found:
  g_slots[i].p[which] = 0;
  g_slots[i].b1 = 0;
  if (g_slots[i].p[which == 0] == 0) {
    g_slots[i].active = 0;
    g_slots[i].f4 = 0.0f;
    g_slots[i].f10 = 0;
  }
  return 1;
}
void FUN_00643ec0(void *obj, i32 mode);

// FUNCTION: LEGOBATMAN 0x00645490
void FUN_00645490(Unk645490Obj *o) {
  if (LEGOCONTEXT_SUPERCARRY != -1) {
    if (o->b9db == LEGOCONTEXT_SUPERCARRY) {
      Unk645490Tech *t = o->tech;
      if (t != 0 && (t->b122 & 1) && (t->fa0 & 0x50800000) == 0 &&
          (o->f9e4 & 0x20000000) == 0) {
        FUN_00642b70(o);
        FUN_00643ec0(o, 1);
        o->b9db = (char)0xff;
      }
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00ad10b8
extern i32 g_unk00ad10b8;

// FUNCTION: LEGOBATMAN 0x006454f0
i32 FUN_006454f0(void) { return g_unk00ad10b8 != 0; }

// FUNCTION: LEGOBATMAN 0x00645500
GIZMOBLOWUP_s *SuperCarry_CarryingType(GameObject_s *object,
                                       GIZMOBLOWUPTYPE_s *type) {
  if (LEGOCONTEXT_SUPERCARRY != -1 && object->b9db == LEGOCONTEXT_SUPERCARRY &&
      type != 0) {
    // 0x9bc holds the carried blowup while super-carrying.
    GIZMOBLOWUP_s *blowup = (GIZMOBLOWUP_s *)object->techno;
    if (blowup != 0 && blowup->type == type && object->b9d9 != 4 &&
        object->b9d9 != 1)
      return blowup;
  }
  return 0;
}

#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00646f60
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00647000
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct HUBMINIKITPIECE_s {
  nuhspecial_s special; // 0x00
  numtx_s matrix;       // 0x0c
  u8 pad4c[0x64 - 0x4c];
  u8 direction; // 0x64
  u8 pad65[2];
  u8 direction_index; // 0x67
};

struct MINIKIT {
  nugscn_s *gscn;            // 0x00
  HUBMINIKITPIECE_s *pieces; // 0x04
  u8 piece_count;            // 0x08
  i8 field_0x9;              // 0x09
  i16 id;                    // 0x0a
  nuhspecial_s shadow;       // 0x0c
};

struct MiniKitCharData_s {
  u8 pad0[0xc];
  char *file; // 0x0c
  u8 pad10[0x48 - 0x10];
};

// GLOBAL: LEGOBATMAN 0x00acb81c
extern MiniKitCharData_s *CDataList;
// GLOBAL: LEGOBATMAN 0x00966804
extern char *minikit_direction_names[6];

int sprintf(char *buf, const char *fmt, ...);
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);
numtx_s *NuSpecialGetInstanceMtx(nuhspecial_s *special);

extern MINIKIT **Char_MiniKit;

// from saga-pc legoapi/minikits.cpp
// FUNCTION: LEGOBATMAN 0x00647020
void MiniKits_Init(VARIPTR *buffer, VARIPTR *end) {
  buffer->addr = (buffer->addr + 3) & ~3u;
  Char_MiniKit = (MINIKIT **)buffer->void_ptr;
  buffer->addr += (u32)CHARCOUNT * 4u;
}

extern char g_unk0096683c[];
extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);
extern "C" nugscn_s *NuGScnRead(variptr_u *buf, variptr_u buf_end, char *path);

// FUNCTION: LEGOBATMAN 0x00647050
void MiniKit_Load(MINIKIT *minikit, i32 id, variptr_u *buf,
                  variptr_u *buf_end) {
  char path[256];
  minikit->gscn = 0;
  minikit->pieces = 0;
  minikit->piece_count = 0;
  minikit->field_0x9 = -1;
  minikit->id = (i16)id;
  if (id != -1) {
    i32 plane;
    NuStrCpy(path, g_unk0096683c);
    NuStrCat(path, CDataList[id].file);
    NuStrCat(path, "\\");
    NuStrCat(path, CDataList[id].file);
    NuStrCat(path, ".gsc");
    buf->addr = (buf->addr + 3) & ~3;
    plane = NuMtlSetCurrentRenderPlane(1);
    minikit->gscn = NuGScnRead(buf, *buf_end, path);
    NuMtlSetCurrentRenderPlane(plane);
  }
}

struct PulseMsg_s {
  char *text;     // 0x00
  void *position; // 0x04
  u32 pad8;
  f32 scale; // 0x0c
  u32 pad10;
  u8 r, g, b; // 0x14
  u8 alpha;   // 0x17
  u32 flags;  // 0x18
  u32 pad1c[12];
  u16 w4c;
  u8 b4e;
  u8 b4f;
};

extern PulseMsg_s AddGameMsg_Default;
extern char *g_unk00a95800;
void *AddGameMsg(PulseMsg_s *message);

// FUNCTION: LEGOBATMAN 0x00645550
void *AddPulseGameMsg(void *position, f32 intensity) {
  PulseMsg_s msg;
  msg = AddGameMsg_Default;
  msg.scale = 2.5f;
  msg.text = g_unk00a95800;
  msg.position = position;
  msg.flags = 0x87;
  msg.b4f = 4;
  msg.alpha =
      (u8)(i32)((f32)(u8)(i32)(NuSinApprox(
                                   (u16)(i32)(NuFmod(g_unk00a96028, 0.5f) *
                                              2.0f * 65536.0f)) *
                                   48.0 +
                               80.0) *
                intensity);
  return AddGameMsg(&msg);
}

struct Unk645660Item {
  char pad0[0xb0];
  char *type; // special lives at +0x30
};
struct Unk645660Obj {
  char pad0[0x80];
  nuvec_s pos; // 0x80
  char pad8c[0x1fc - 0x8c];
  u32 flags1fc;
  char pad200[0x9bc - 0x200];
  Unk645660Item *item; // 0x9bc
  char pad9c0[0x9ca - 0x9c0];
  u16 angle; // 0x9ca
  char pad9cc[0x9d9 - 0x9cc];
  u8 b9d9;
  char pad9da;
  char b9db;
};

// GLOBAL: LEGOBATMAN 0x00ad10c0
extern u32 g_unk00ad10c0;
// GLOBAL: LEGOBATMAN 0x008514cc
extern f32 g_unk008514cc;
// GLOBAL: LEGOBATMAN 0x00851084
extern f32 g_unk00851084;
// GLOBAL: LEGOBATMAN 0x009623b4
extern u32 g_unk009623b4;

void FUN_00643e20(char *obj, f32 *out, f32 *add);
extern "C" void NuSpecialGetBounds(void *special, nuvec_s *min, nuvec_s *max);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
f32 NuVecMag(nuvec_s *v);
i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement, f32 radius,
                         f32 scale_y, i32 scan_flags, u32 terrain_mask);
void PushAway(nuvec_s *pos, f32 a, i32 b, i32 c, i32 d, i32 e, i32 f, f32 g,
              i32 h);

// FUNCTION: LEGOBATMAN 0x00645660
void FUN_00645660(Unk645660Obj *obj) {
  Unk645660Item *item = obj->item;
  nuvec_s out, add, diff, mx, mn, pt;
  if (LEGOCONTEXT_SUPERCARRY == -1)
    return;
  if (obj->b9db != LEGOCONTEXT_SUPERCARRY)
    return;
  if (item == 0)
    return;
  if (obj->b9d9 == 0)
    return;
  nuvec_s *pos = &obj->pos;
  FUN_00643e20((char *)obj, &out.x, &add.x);
  NuSpecialGetBounds(item->type + 0x30, &mn, &mx);
  pt.y = mn.y;
  if (obj->angle != 0 && obj->angle != 0x8000) {
    f32 t;
    NuVecRotateY(&mn, &mn, 0x4000);
    NuVecRotateY(&mx, &mx, 0x4000);
    t = mn.z;
    mn.z = mx.z;
    mx.z = t;
  }
  g_unk00ad10c0 = g_unk00ad10c0 + 1;
  switch (g_unk00ad10c0 % 3) {
  case 0:
    pt.x = mn.x;
    pt.z = (mx.z - mn.x) * (f64)0.65f + mn.z;
    break;
  case 1:
    pt.x = mx.x;
    pt.z = (mx.z - mn.x) * (f64)0.65f + mn.z;
    break;
  case 2:
    pt.x = (mx.x - mn.x) * 0.5 + mn.x;
    pt.z = mx.z * (f64)1.2f;
    break;
  }
  NuVecRotateY(&pt, &pt, -obj->angle);
  NuVecMtxTransform(&pt, &pt, (numtx_s *)item);
  NuVecAdd(&pt, &pt, &add);
  PushAway(&add, g_unk008514cc, 0, 0, 0, (i32)&obj, 1, g_unk00851084, 5);
  if (obj->flags1fc & 0x80) {
    NuVecSub(&diff, &pt, pos);
    NuVecMag(&diff);
    if (NewRayCastScaleYMask(&obj->pos, &diff, 0.0f, 1.0f, 0,
                             g_unk009623b4 | 0x1f) != 0) {
      NuVecAdd(&diff, pos, &diff);
      PushAway(&diff, g_unk00851084, 0, 0, (i32)obj, 0, 0, g_unk00851084, 1);
    }
  }
}

struct Unk006458d0Techno {
  numtx_s mtx; // 0x00
  u8 pad40[0x58 - 0x40];
  nuvec_s v58; // 0x58
  u8 pad64[0xb0 - 0x64];
  char *type; // 0xb0, special lives at +0x30
};

// The carry slot of unk_00642690.cpp (g_unk00ad1080).
struct Unk00ad1080 {
  u8 active;
  u8 b1;
  u8 pad2[2];
  f32 f4;
  GameObject_s *p[2];
  i32 f10;
  nuvec_s v14;
};

// GLOBAL: LEGOBATMAN 0x00966720
extern i32 g_unk00966720;
// GLOBAL: LEGOBATMAN 0x0096671c
extern i32 g_unk0096671c;
// GLOBAL: LEGOBATMAN 0x00966750
extern i32 g_unk00966750;
// GLOBAL: LEGOBATMAN 0x00ab0598
extern i32 dco_locatorposonly;
// GLOBAL: LEGOBATMAN 0x009ca98c
extern f32 g_unk009ca98c;
struct WORLDINFO_s;
// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *g_unk00960894;

Unk00ad1080 *SuperCarry_FindCoopCarryByObj(void *key);
void FUN_00643aa0(char *obj, void *m, nuvec_s *out);
void FUN_00643d10(char *obj, f32 *out, f32 offset);
void NuVecScale(nuvec_s *out, nuvec_s *v, float s);
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
void NuMtxSetIdentity(numtx_s *m);
void NuMtxRotateX(numtx_s *m, i32 a);
void NuMtxRotateY(numtx_s *m, i32 a);
void QuatInterpolateRotationMatrix(NUMTX *result, NUMTX *first, NUMTX *second,
                                   f32 fraction);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
void DrawObjectOnCharacter(WORLDINFO_s *world, GameObject_s *gobj,
                           i32 object_id, nuhspecial_s *special, i32 locator,
                           i32 second_locator, numtx_s *joints, i32 reflect,
                           u32 layers, numtx_s *rotation, nuvec_s *translation,
                           f32 scale, f32 scale_y, i32 flags, numtx_s *out);

// FUNCTION: LEGOBATMAN 0x006458d0
void FUN_006458d0(GameObject_s *obj) {
  if (!(obj->flags130c & 0x2000000)) {
    if (LEGOCONTEXT_SUPERCARRY == -1 || obj->b9db != LEGOCONTEXT_SUPERCARRY)
      return;
    if (!((obj->b9d9 == 0 && (obj->flags9e4 & 0x40)) ||
          (obj->b9d9 == 1 && !(obj->flags9e4 & 0x40)) || obj->b9d9 == 2 ||
          obj->b9d9 == 3 || obj->b9d9 == 6 || obj->b9d9 == 7 ||
          (obj->b9d9 == 4 && !(obj->flags9e4 & 0x40)) ||
          (obj->b9d9 == 5 && !(obj->flags9e4 & 0x40))))
      return;
  }
  Unk00ad1080 *slot = SuperCarry_FindCoopCarryByObj(obj);
  numtx_s mtx;
  nuvec_s off;
  nuvec_s v;
  if (g_unk00966720 != 0) {
    FUN_00643aa0((char *)obj, &mtx, &off);
    if (slot != 0) {
      nuvec_s pos;
      GameObject_s *other = slot->p[0] != obj ? slot->p[0] : slot->p[1];
      NuVecSub(&v, (nuvec_s *)((char *)obj + 0xc08),
               (nuvec_s *)((char *)obj + 0xbc8));
      NuVecScale(&v, &v, 0.5f);
      NuVecAdd(&v, (nuvec_s *)((char *)obj + 0xbc8), &v);
      if (slot->b1 == 0) {
        pos.y = v.y;
        f32 len = slot->f4 + (f64)0.1f;
        f32 c = NuSinApprox(obj->u246 + 0x4000);
        f32 s = NuSinApprox(obj->u246);
        pos.x = 0.0f * c + v.x + len * s;
        pos.z = len * c + v.z - 0.0f * s;
        pos.y = GameShadow(0, &pos, g_unk009ca98c, 0);
        slot->v14 = pos;
      } else {
        NuVecSub(&pos, (nuvec_s *)((char *)other + 0xc08),
                 (nuvec_s *)((char *)other + 0xbc8));
        NuVecScale(&pos, &pos, 0.5f);
        NuVecAdd(&pos, (nuvec_s *)((char *)other + 0xbc8), &pos);
      }
      f32 ratio = (v.y - pos.y) / slot->f4;
      g_unk00966750 = (i16)NuASin(ratio);
      off.y -= (v.y - pos.y) * 0.5;
      NuMtxRotateX(&mtx, g_unk00966750);
      ((Unk006458d0Techno *)obj->techno)->v58 = pos;
      ((Unk006458d0Techno *)obj->techno)->v58.y = v.y;
      ((Unk006458d0Techno *)obj->techno)->mtx = mtx;
    }
  } else {
    mtx = numtx_identity;
    nuvec_s *r = (nuvec_s *)((char *)obj + 0x94c);
    *(nuvec_s *)&mtx.m00 = r[0];
    *(nuvec_s *)&mtx.m10 = r[1];
    *(nuvec_s *)&mtx.m20 = r[2];
  }
  if (g_unk0096671c != 0) {
    NuMtxRotateY(&mtx, obj->u246);
    if (obj->b9d9 != 0)
      ((Unk006458d0Techno *)obj->techno)->mtx = mtx;
    dco_locatorposonly = 1;
  }
  if (obj->b9d9 == 0 && obj->techno != 0 && (obj->flags9e4 & 0x40)) {
    numtx_s from;
    numtx_s to;
    nuvec_s pos;
    Unk006458d0Techno *techno = (Unk006458d0Techno *)obj->techno;
    pos = *(nuvec_s *)&techno->mtx.m30;
    NuMtxSetIdentity(&from);
    techno = (Unk006458d0Techno *)obj->techno;
    *(nuvec_s *)&from.m00 = *(nuvec_s *)&techno->mtx.m00;
    *(nuvec_s *)&from.m10 = *(nuvec_s *)&techno->mtx.m10;
    *(nuvec_s *)&from.m20 = *(nuvec_s *)&techno->mtx.m20;
    FUN_00643d10((char *)obj, &v.x, 0.0f);
    NuVecAdd(&v, &v, &off);
    to = mtx;
    to.m30 = to.m31 = to.m32 = 0.0f;
    f32 t;
    if (*(f32 *)((char *)obj + 0x970) <= 0.0f) {
      t = 1.0f;
    } else {
      if (*(f32 *)((char *)obj + 0x970) > 0.25f) {
        f32 lo = *(f32 *)((char *)obj + 0x970) - 0.25;
        t = 1.0f - (obj->f98c - lo) / (*(f32 *)((char *)obj + 0x970) - lo);
      } else {
        t = 1.0f - obj->f98c / *(f32 *)((char *)obj + 0x970);
      }
      if (t > 1.0f)
        t = 1.0f;
    }
    QuatInterpolateRotationMatrix(&mtx, &from, &to, t);
    mtx.m30 = (v.x - pos.x) * t + pos.x;
    mtx.m31 = NuSinApprox((i32)(t * 32768.0)) * (f64)0.1f +
              ((v.y - pos.y) * t + pos.y);
    mtx.m32 = (v.z - pos.z) * t + pos.z;
    NuSpecialDrawAt(
        (nuhspecial_s *)(((Unk006458d0Techno *)obj->techno)->type + 0x30),
        &mtx);
  } else if (slot != 0) {
    if ((slot->b1 != 0 && slot->p[0] == obj) || slot->b1 == 0) {
      char *data = *(char **)((char *)obj->p54 + 0x24);
      DrawObjectOnCharacter(
          g_unk00960894, obj, -1,
          (nuhspecial_s *)(((Unk006458d0Techno *)obj->techno)->type + 0x30),
          *(signed char *)(data + 0x208), *(signed char *)(data + 0x209),
          (numtx_s *)obj->locator_mtx, *(u8 *)((char *)obj + 0x15c4),
          obj->u1584, &mtx, &off, 1.0f, 1.0f, 0, 0);
    }
  } else {
    char *data = *(char **)((char *)obj->p54 + 0x24);
    DrawObjectOnCharacter(
        g_unk00960894, obj, -1,
        (nuhspecial_s *)(((Unk006458d0Techno *)obj->techno)->type + 0x30),
        *(signed char *)(data + 0x208), *(signed char *)(data + 0x209),
        (numtx_s *)obj->locator_mtx, *(u8 *)((char *)obj + 0x15c4), obj->u1584,
        &mtx, &off, 1.0f, 1.0f, 0, 0);
  }
  dco_locatorposonly = 0;
}

#define OF(o, T, off) (*(T *)((char *)(o) + (off)))

struct Unk642e40Mtx {
  u32 w[16];
};
struct ANIMPACKET_s;
struct CHARACTERMODEL_s;
struct JObj;

// GLOBAL: LEGOBATMAN 0x0095f728
extern u32 g_unk0095f728; // jump button
// GLOBAL: LEGOBATMAN 0x0095f72c
extern u32 g_unk0095f72c; // action button
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730; // special button
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern f32 g_unk0095fd2c[3];
// GLOBAL: LEGOBATMAN 0x00960a28
extern i32 g_unk00960a28;
// GLOBAL: LEGOBATMAN 0x00960a2c
extern i16 g_unk00960a2c[];
// GLOBAL: LEGOBATMAN 0x00960e0c
extern i32 g_unk00960e0c;
// GLOBAL: LEGOBATMAN 0x00960e14
extern i32 g_unk00960e14;
// GLOBAL: LEGOBATMAN 0x00960e44
extern i32 g_unk00960e44;
// GLOBAL: LEGOBATMAN 0x00961980
extern i16 LEGOACT_SUPERCARRY_IDLE;
// GLOBAL: LEGOBATMAN 0x00961984
extern i16 LEGOACT_SUPERCARRY_WALK;
// GLOBAL: LEGOBATMAN 0x00961988
extern i16 LEGOACT_SUPERCARRY_THROW;
// GLOBAL: LEGOBATMAN 0x0096198c
extern i16 LEGOACT_SUPERCARRY_PUTDOWN;
// GLOBAL: LEGOBATMAN 0x00961990
extern i16 LEGOACT_SUPERCARRY_BASH;
// GLOBAL: LEGOBATMAN 0x00961994
extern i16 LEGOACT_SUPERCARRY_JUMP;
// GLOBAL: LEGOBATMAN 0x00961998
extern i16 LEGOACT_SUPERCARRY_LAND;
// GLOBAL: LEGOBATMAN 0x0096199c
extern i16 g_unk0096199c; // falling
// GLOBAL: LEGOBATMAN 0x009619a0
extern i16 LEGOACT_SUPERCARRY_FALLLAND;
// GLOBAL: LEGOBATMAN 0x00965604
extern f32 PUNCHGAP;
// GLOBAL: LEGOBATMAN 0x00966724
extern i32 SuperCarry_PutDownDrop;
// GLOBAL: LEGOBATMAN 0x00966728
extern f32 SUPERCARRY_JUMPSPEED;
// GLOBAL: LEGOBATMAN 0x0096672c
extern f32 g_unk0096672c; // boss lock-on range
// GLOBAL: LEGOBATMAN 0x00966730
extern f32 g_unk00966730; // boss lock-off range
// GLOBAL: LEGOBATMAN 0x009696f0
extern Unk642e40Mtx g_unk009696f0;
// GLOBAL: LEGOBATMAN 0x009cb0d4
extern i32 g_unk009cb0d4; // objopponent_ignoreaiopponent
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00ad10a0
extern i32 (*CanSuperCarryFn)(GameObject_s *object);
// GLOBAL: LEGOBATMAN 0x00ad10a4
extern i32 g_unk00ad10a4;
// GLOBAL: LEGOBATMAN 0x00ad10a8
extern i32 g_unk00ad10a8; // SuperCarry_UseActionButton
// GLOBAL: LEGOBATMAN 0x00ad10ac
extern i32 g_unk00ad10ac; // throwing allowed
// GLOBAL: LEGOBATMAN 0x00ad10b0
extern i32 g_unk00ad10b0; // bashing allowed
// GLOBAL: LEGOBATMAN 0x00ad10b4
extern i32 g_unk00ad10b4; // jumping allowed
// GLOBAL: LEGOBATMAN 0x00ad10bc
extern i32 g_unk00ad10bc;
// GLOBAL: LEGOBATMAN 0x00864eb0
extern f32 g_unk00864eb0;
// GLOBAL: LEGOBATMAN 0x008513a0
extern f64 g_unk008513a0;
// GLOBAL: LEGOBATMAN 0x00851130
extern f64 g_unk00851130;
extern void *Player[];

char *Plug_FindNearest(void *list, nuvec_s *pos, f32 *out_dist, i32 filter,
                       u32 mask, void *only);
void AddVariableShotDebrisEffect(i32 effect, f32 *pos, i32 a, i32 b, i32 c);
void Plug_MakeDrawMtx(void *plug, void *matrix);
i32 Plug_Plug(void *p, i32 a, i32 b);
void Hint_SetComplete(i32 id);
void GameAudio_PlaySfx(i32 sfx, void *position, i32 flags, i32 volume);
void GizmoBlowup_SetVisibility(void *blowup, i32 vis);
void NuMtxSetRotationY(void *m, i32 a);
void NuMtxTranslate(void *m, nuvec_s *v);
void GizmoBlowUp_AddEffects(nuvec_s *position, GIZMOBLOWUP_s *blowup, i32 count,
                            i32 flags, GameObject_s *object);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);
i32 PlayerItems_DontPickUpItemType(GameObject_s *obj, void *type);

// Stand-in for 0x00642e40 (lives in unk_00642690.cpp): gives FUN_00645f20 its
// register convention.
static i32 FUN_00642e40(f32 *from, char *inner, char *pos, u16 rot, char flag) {
  f32 dist;
  f32 a[3];
  f32 c[3];
  char *hit =
      Plug_FindNearest(OF(g_unk00960894, void *, 0x52f8), (nuvec_s *)pos, &dist,
                       1, *(u16 *)(inner + 0xaa), 0);
  if (hit != 0 && dist < *(f32 *)(hit + 0x40) * *(f32 *)(hit + 0x40)) {
    if (from != 0) {
      i32 i;
      a[0] = from[0];
      a[1] = from[1] + (f64)0.1f;
      a[2] = from[2];
      i = 0;
      if (g_unk00960a28 > 0) {
        do {
          f32 t = (f32)i / (g_unk00960a28 - 1);
          c[0] = t * (*(f32 *)(hit + 0x10) - a[0]) + a[0];
          c[1] = a[1] + t * (*(f32 *)(hit + 0x14) - a[1]);
          c[2] = a[2] + (*(f32 *)(hit + 0x18) - a[2]) * t;
          AddVariableShotDebrisEffect(
              *(i32 *)(*(char **)(OF(g_unk00960894, char *, 0x138) + 8) +
                       g_unk00960a2c[i] * 0x14),
              c, 1, 0, 0);
          AddVariableShotDebrisEffect(
              *(i32 *)(*(char **)(OF(g_unk00960894, char *, 0x138) + 8) +
                       g_unk00960a2c[i] * 0x14),
              a, 1, 0, 0);
          i++;
        } while (i < g_unk00960a28);
      }
    }
    Plug_MakeDrawMtx(hit, inner);
    Plug_Plug(hit, 0, *(u16 *)(inner + 0xaa));
    *(i32 *)(hit + 0x28) =
        (i32)(inner - OF(g_unk00960894, char *, 0x5230)) / 300;
    Hint_SetComplete(g_unk00960e14);
    GizmoBlowUp_AddEffects((nuvec_s *)(hit + 0x10), (GIZMOBLOWUP_s *)inner, 0,
                           3, 0);
    GameAudio_PlaySfx(0x51, hit + 0x10, 0, 0);
    if (*(u8 *)(hit + 0x26) & 8) {
      GizmoBlowup_SetVisibility(inner, 1);
    } else {
      GizmoBlowup_SetVisibility(inner, 0);
    }
    *(u32 *)(inner + 0xa0) = (*(u32 *)(inner + 0xa0) & 0x9fffffff) | 0x10010000;
    return 1;
  }
  if (flag == 0) {
    if (g_unk00966720 != 0) {
      NuMtxSetRotationY(inner, rot);
      *(u16 *)(inner + 0xf6) = rot;
    } else {
      *(Unk642e40Mtx *)inner = g_unk009696f0;
    }
    NuMtxTranslate(inner, (nuvec_s *)pos);
    *(u32 *)(inner + 0xa0) = (*(u32 *)(inner + 0xa0) & 0x9fffffff) | 0x800000;
    GizmoBlowup_SetVisibility(inner, 1);
    *(u32 *)(inner + 0xa0) |= 0x10000;
  }
  return 0;
}

// Stand-in for 0x00644ab0 (lives in lighting_unk.cpp): gives FUN_00645f20 its
// register convention.
static char *FUN_00644ab0(GameObject_s *obj, char *w, char *p2) {
  struct {
    f32 best;
    char *found;
  } res;
  nuvec_s dv;
  nuvec_s rot;
  char *e;
  i32 i;
  res.best = g_unk00864eb0;
  NuVecRotateY(&rot, (nuvec_s *)g_unk0095fd2c, OF(obj, u16, 0x5a));
  e = OF(w, char *, 0x5230);
  i = 0;
  res.found = 0;
  if (e == 0)
    goto done;
  i32 n = OF(w, i32, 0x5228);
  if (i < n) {
    do {
      if (p2 != 0) {
        e = p2;
        i = n;
      }
      u32 fl = OF(e, u32, 0xa0);
      if ((fl & 1) == 0 && (fl & 0x800000) != 0 && (fl & 0x4000) != 0 &&
          (fl & 0x8000) != 0 && (OF(e, u16, 0xa8) & 5) != 0 &&
          (OF(e, i16, 0x10e) == -1 ||
           OF(obj, i16, 0x15b8) != OF(e, i16, 0x10e))) {
        u32 pf = OF(OF(OF(obj, void *, 0x54), void *, 0x24), u32, 0x148);
        void *it;
        if (((pf & 0x80000000) == 0 || (OF(e, u16, 0xa8) & 4) == 0) &&
            ((pf & 0x200) == 0 || (OF(obj, u32, 0x1418) & 0x400000) != 0 ||
             (it = PlayerItemType_FindFromIx(
                  OF(OF(e, char *, 0xb0), i8, 0x106))) == 0 ||
             (OF(it, u64, 0x30) & 0x200000) == 0) &&
            ((OF(e, u8, 0xa8) & 4) == 0 ||
             (it = PlayerItemType_FindFromIx(
                  OF(OF(e, char *, 0xb0), i8, 0x106))) == 0 ||
             PlayerItems_DontPickUpItemType(obj, it) == 0) &&
            !(OF(e, f32, 0x68) > OF(obj, f32, 0x194))) {
          f32 d = NuVecDistSqr((nuvec_s *)(e + 0x58),
                               (nuvec_s *)((char *)obj + 0x80), &dv);
          if (d < res.best) {
            f32 r = OF(obj, f32, 0x1dc) + OF(e, f32, 0xb4) + g_unk008513a0;
            if (d < r * r) {
              if (dv.x * rot.x + dv.z * rot.z > g_unk00851130) {
                res.best = d;
                res.found = e;
              } else if ((OF(e, u8, 0xa8) & 4) != 0) {
                f32 t = d * 2.0f;
                if (t < res.best) {
                  res.best = t;
                  res.found = e;
                }
              }
            }
          }
        }
      }
      n = OF(w, i32, 0x5228);
      i++;
      e += 0x12c;
    } while (i < n);
  }
  if (Player[0] != 0 && Player[1] != 0 &&
      ((void *)obj == Player[0] || (void *)obj == Player[1])) {
    void *o = Player[OF(obj, i8, 0x24c) == 0];
    if (OF(o, i8, 0x9db) == LEGOCONTEXT_SUPERCARRY) {
      e = OF(o, char *, 0x9bc);
      if ((OF(e, u8, 0xa8) & 2) != 0) {
        f32 d = NuVecDistSqr((nuvec_s *)(e + 0x58),
                             (nuvec_s *)((char *)obj + 0x80), &dv);
        if (d < res.best) {
          f32 r = OF(obj, f32, 0x1dc) + OF(e, f32, 0xb4) + g_unk008513a0;
          if (d < r * r && rot.z * dv.z + rot.x * dv.x > g_unk00851130) {
            res.found = e;
          }
        }
      }
    }
  }
done:
  return res.found;
}

i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage,
              i32 flags, i32 a, i32 b);
JObj *FUN_004bfee0(JObj *object, f32 range, f32 extra_radius,
                   i32 allow_untargeted, i32 mode, i32 player_filter);
f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                 f32 end_frame, i32 subtract_blend_out);
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
void PlayJumpSfx(GameObject_s *object, i32 type);
void PlayLandSfx(GameObject_s *object, i32 type, i32 unk);
void NewRumble(nupad_s *pad, f32 strength, i32 frames);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 unused);
GameObject_s *FindNearestBoss(nuvec_s *position, f32 range,
                              GameObject_s *exclude);
void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action,
                         u8 action2, f32 parameter);
i32 ObjLandReady(char *obj);
i32 FUN_0062b910(void *world, void *obj);
i32 FUN_0062bf50(void *obj, i32 item);
char *FUN_0062bff0(void *obj);
void FUN_0062c880(char *obj, i32 a, i32 b);
i32 ObjOpponentStillThere(GameObject_s *object, GameObject_s *opponent,
                          f32 gap);
void SuperCarry_PickUpBlowUp(GameObject_s *obj);
void SuperCarry_Start(GameObject_s *obj, void *blowup, i32 immediate);
i32 NuAtan2D(f32 dx, f32 dy);

#define HAS_ANIM(object, action) (((void **)(object)->p50->p0c)[action] != 0)

// The bits of GameObject_s 0x1fc and 0x9e4 this file tests one at a time.
struct CarryFlags1fc {
  u32 : 7;
  u32 active_player : 1; // bit 7
  u32 : 24;
};
struct CarryFlags9e4 {
  u32 : 6;
  u32 event_done : 1; // bit 6
  u32 : 8;
  u32 fell : 1; // bit 15
  u32 : 6;
  u32 has_boss_target : 1; // bit 22
  u32 : 9;
};

// from saga-pc legoapi/carrying.cpp (SuperCarry_MoveCode)
// FUNCTION: LEGOBATMAN 0x00645f20
void FUN_00645f20(WORLDINFO_s *world, GameObject_s *object) {
  nuvec_s offset;
  nuvec_s position;
  if (LEGOCONTEXT_SUPERCARRY == -1) {
    return;
  }
  if (object->b9db == LEGOCONTEXT_SUPERCARRY) {
    f32 *frame = 0;
    if (OF(object, CarryFlags1fc, 0x1fc).active_player) {
      GameObjectSetCanUse(object, 0, 8, 0, 0.5f);
    } else if (object->use_action != 8) {
      FUN_00645490((Unk645490Obj *)object);
      return;
    }
    if (g_unk00ad10bc != 0 &&
        (object->b9d9 == 2 || object->b9d9 == 3 || object->b9d9 == 6)) {
      if (!OF(object, CarryFlags9e4, 0x9e4).has_boss_target) {
        object->force_target =
            FindNearestBoss(&object->position, g_unk0096672c, object);
        if (object->force_target != 0) {
          OF(object, CarryFlags9e4, 0x9e4).has_boss_target = 1;
        }
      } else {
        object->force_target =
            FindNearestBoss(&object->position, g_unk00966730, object);
        if (object->force_target == 0) {
          OF(object, CarryFlags9e4, 0x9e4).has_boss_target = 0;
        }
      }
    }
    if (HAS_ANIM(object, object->s9d0)) {
      frame = AnimPlaying(&OF(object, ANIMPACKET_s, 8), object->s9d0, 1, 0);
      if (frame == 0) {
        return;
      }
    }
    switch (object->b9d9) {
    case 0: {
      i32 event = 0;
      if (!OF(object, CarryFlags9e4, 0x9e4).event_done) {
        char *blowup = (char *)object->techno;
        object->facing_angle = NuAtan2D(OF(blowup, f32, 0x58) - object->v80.x,
                                        OF(blowup, f32, 0x60) - object->v80.z);
        if (frame != 0) {
          f32 marker =
              AnimListFrame((CHARACTERMODEL_s *)object->p50, object->s9d0, 0);
          if (marker >= 1.0f && *frame >= marker) {
            event = 1;
          }
        }
      }
      object->f98c -= FRAMETIME;
      if (object->f98c <= 0.0f) {
        object->b9d9 = 2;
        object->s9d0 = LEGOACT_SUPERCARRY_IDLE;
        if (!OF(object, CarryFlags9e4, 0x9e4).event_done) {
          event = 1;
        }
      }
      if (event) {
        object->flags9e4 |= 0x40;
        SuperCarry_PickUpBlowUp(object);
        OF(object, f32, 0x970) = object->f98c;
      }
      return;
    }
    case 1: {
      i32 event = 0;
      if (!OF(object, CarryFlags9e4, 0x9e4).event_done) {
        if (frame != 0) {
          f32 marker =
              AnimListFrame((CHARACTERMODEL_s *)object->p50, object->s9d0, 0);
          if (marker >= 1.0f && *frame >= marker) {
            event = 1;
          }
        } else if (SuperCarry_PutDownDrop != 0) {
          event = 1;
        }
      }
      object->f98c -= FRAMETIME;
      if (object->f98c <= 0.0f) {
        FUN_00642b70(object);
        object->b9db = -1;
        if (!OF(object, CarryFlags9e4, 0x9e4).event_done) {
          event = 1;
        }
      }
      if (event) {
        object->flags9e4 |= 0x40;
        NewBuzzFrames(object->p112c->pad0, 1, 0);
        FUN_00643d10((char *)object, &position.x, 0.1f);
        if (SuperCarry_PutDownDrop != 0) {
          if (!FUN_00642e40(&position.x, (char *)object->techno,
                            (char *)object + 0x970,
                            OF(object, u16, 0x9ca) + object->facing_angle, 1)) {
            FUN_00643ec0(object, 3);
          }
        } else {
          FUN_00642e40(&position.x, (char *)object->techno,
                       (char *)object + 0x970,
                       OF(object, u16, 0x9ca) + object->facing_angle, 0);
        }
      }
      return;
    }
    case 2:
    case 3: {
      i32 throw_object = 0;
      i32 put_down = 0;
      object->f98c = object->f98c + FRAMETIME;
      if (object->b24d != 0) {
        if (FUN_0062bf50(object, 0xf)) {
          f32 dist;
          char *plug =
              Plug_FindNearest(OF(g_unk00960894, void *, 0x52f8), &object->v80,
                               &dist, 1, OF(object->techno, u16, 0xaa), 0);
          if (plug != 0 && dist < OF(plug, f32, 0x40) * OF(plug, f32, 0x40)) {
            FUN_0062c880((char *)object, (i32)plug, 0xf);
          }
        }
        if (g_unk00ad10a8 != 0) {
          if (object->p112c->buttons8 & g_unk0095f72c) {
            throw_object = 1;
          } else if (object->p112c->buttons8 & g_unk0095f730) {
            put_down = 1;
          }
        } else if (object->p112c->buttons8 & g_unk0095f730) {
          if (g_unk00ad10b0 != 0 || g_unk00ad10ac != 0) {
            if (object->p112c->f28 > 0.0f) {
              throw_object = 1;
            } else {
              put_down = 1;
              if (g_unk00ad10a4 != 0) {
                throw_object = 1;
              }
            }
          } else {
            put_down = 1;
          }
        }
        if (throw_object || put_down) {
          if ((throw_object || g_unk00ad10a8 == 0) && g_unk00ad10b0 != 0 &&
              LEGOACT_SUPERCARRY_BASH != -1 &&
              HAS_ANIM(object, LEGOACT_SUPERCARRY_BASH)) {
            g_unk009cb0d4 = 1;
            object->force_target = (GameObject_s *)FUN_004bfee0(
                (JObj *)object, 1.0f, PUNCHGAP, 1, 0, 1);
            if (object->force_target == 0) {
              g_unk009cb0d4 = 1;
              object->force_target = (GameObject_s *)FUN_004bfee0(
                  (JObj *)object, 1.0f, PUNCHGAP, 1, 0, 2);
            }
            if (object->force_target != 0) {
              object->b9d9 = 5;
              object->s9d0 = LEGOACT_SUPERCARRY_BASH;
              object->flags9e4 &= ~0x40;
              object->f98c =
                  AnimDuration(object->type15b0, object->s9d0, 0.0f, 0.0f, 1);
              if (object->f98c <= 0.0f) {
                object->f98c = 0.5f;
              }
              return;
            }
          }
          if (throw_object && g_unk00ad10ac != 0) {
            if (SuperCarry_FindCoopCarryByObj(object)) {
              return;
            }
            if (LEGOACT_SUPERCARRY_THROW != -1 &&
                HAS_ANIM(object, LEGOACT_SUPERCARRY_THROW)) {
              object->b9d9 = 4;
              object->s9d0 = LEGOACT_SUPERCARRY_THROW;
              object->flags9e4 &= ~0x40;
              object->f98c =
                  AnimDuration(object->type15b0, object->s9d0, 0.0f, 0.0f, 1);
              if (object->f98c <= 0.0f) {
                object->f98c = 0.5f;
              }
            } else {
              FUN_00642b70(object);
              object->b9db = -1;
              object->flags130c |= 0x2000000;
              NewRumble(object->p112c->pad0, 0.6f, 0);
            }
            return;
          }
          if (put_down && g_unk00ad10a4 == 0 && object->f21c != 2000000.0f &&
              object->lower_position.y - object->f21c < 0.1f &&
              FUN_0062b910(world, object) == 0) {
            if (LEGOACT_SUPERCARRY_PUTDOWN != -1 &&
                HAS_ANIM(object, LEGOACT_SUPERCARRY_PUTDOWN)) {
              object->b9d9 = 1;
              object->s9d0 = LEGOACT_SUPERCARRY_PUTDOWN;
              object->flags9e4 &= ~0x40;
              object->f98c =
                  AnimDuration(object->type15b0, object->s9d0, 0.0f, 0.0f, 1);
              if (object->f98c <= 0.0f) {
                object->f98c = 0.5f;
              }
              OF(object, f32, 0x970) = object->lower_position.x;
              OF(object, f32, 0x974) = object->f21c;
              OF(object, f32, 0x978) = object->lower_position.z;
              NuVecRotateY(&offset, &OF(object, nuvec_s, 0x94c), object->u246);
              OF(object, nuvec_s, 0x970).x =
                  offset.x + OF(object, nuvec_s, 0x970).x;
              OF(object, nuvec_s, 0x970).z =
                  OF(object, nuvec_s, 0x970).z + offset.z;
            } else {
              FUN_00642b70(object);
              FUN_00643d10((char *)object, &position.x, 0.1f);
              if (SuperCarry_PutDownDrop != 0) {
                if (!FUN_00642e40(&position.x, (char *)object->techno,
                                  (char *)object + 0x970,
                                  OF(object, u16, 0x9ca) + object->facing_angle,
                                  1)) {
                  FUN_00643ec0(object, 3);
                }
              } else {
                FUN_00642e40(&position.x, (char *)object->techno,
                             (char *)object + 0x970,
                             OF(object, u16, 0x9ca) + object->facing_angle, 0);
              }
              object->b9db = -1;
            }
            return;
          }
        }
      }
      if (g_unk00ad10b4 != 0 && LEGOACT_SUPERCARRY_JUMP != -1 &&
          (OF(object->p54->p24, u32, 0x144) & 0x2000) == 0 &&
          (object->p112c->buttons8 & g_unk0095f728) != 0 && object->b24d != 0) {
        object->b9d9 = 6;
        object->s9d0 = HAS_ANIM(object, LEGOACT_SUPERCARRY_JUMP)
                           ? LEGOACT_SUPERCARRY_JUMP
                           : LEGOACT_SUPERCARRY_WALK;
        object->f98c = 0.0f;
        object->velocity.y = SUPERCARRY_JUMPSPEED;
        if (HAS_ANIM(object, object->s9d0)) {
          object->f998 =
              AnimDuration(object->type15b0, object->s9d0, 0.0f, 0.0f, 0);
        } else {
          object->f998 =
              (-object->velocity.y / OF(object->p54->p24, f32, 0xb8)) * 2.0f;
        }
        object->flags9e4 &= ~0x8000;
        object->f998 += 0.1f;
        object->b24d = 0;
        OF(object, u16, 0x159c) = 0;
        OF(object, f32, 0x9a4) = object->collision_min.y;
        ResetAnimPacket(&OF(object, ANIMPACKET_s, 8), -1);
        PlayJumpSfx(object, 0);
        return;
      }
      if (object->p112c->f28 > 0.0f) {
        object->b9d9 = 3;
        object->s9d0 = LEGOACT_SUPERCARRY_WALK;
      } else {
        object->b9d9 = 2;
        object->s9d0 = LEGOACT_SUPERCARRY_IDLE;
      }
      if (OF(object, f32, 0x1230) > 0.2f && g_unk0096199c != -1 &&
          HAS_ANIM(object, g_unk0096199c)) {
        object->s9d0 = g_unk0096199c;
      }
      return;
    }
    case 4: {
      i32 event;
      if (object->f98c <= 0.0f && OF(object, CarryFlags9e4, 0x9e4).event_done) {
        object->b9db = -1;
        return;
      }
      event = 0;
      if (frame != 0 && !OF(object, CarryFlags9e4, 0x9e4).event_done) {
        f32 marker =
            AnimListFrame((CHARACTERMODEL_s *)object->p50, object->s9d0, 0);
        if (marker >= 1.0f && *frame >= marker) {
          event = 1;
        }
      }
      object->f98c -= FRAMETIME;
      if (object->f98c <= 0.0f) {
        if (!OF(object, CarryFlags9e4, 0x9e4).event_done) {
          event = 1;
        } else {
          object->b9db = -1;
        }
      }
      if (!event) {
        return;
      }
      object->flags9e4 |= 0x40;
      object->flags130c |= 0x2000000;
      NewRumble(object->p112c->pad0, 0.6f, 0);
      return;
    }
    case 5: {
      i32 event;
      if (object->f98c <= 0.0f && OF(object, CarryFlags9e4, 0x9e4).event_done) {
        object->b9db = -1;
        return;
      }
      event = 0;
      if (frame != 0 && !OF(object, CarryFlags9e4, 0x9e4).event_done) {
        f32 marker =
            AnimListFrame((CHARACTERMODEL_s *)object->p50, object->s9d0, 0);
        if (marker >= 1.0f && *frame >= marker) {
          event = 1;
        }
      }
      object->f98c -= FRAMETIME;
      if (object->f98c <= 0.0f) {
        if (!OF(object, CarryFlags9e4, 0x9e4).event_done) {
          event = 1;
        } else {
          object->b9db = -1;
        }
      }
      if (!event) {
        return;
      }
      object->flags9e4 |= 0x40;
      if (ObjOpponentStillThere(object, object->force_target, PUNCHGAP)) {
        ObjHitObj(object, object->force_target, 1, 0x2000, 0, 1);
      } else if (object->b9db != -1 && object->f98c > 0.0f) {
        object->flags9e4 &= ~0x40;
      }
      if (OF(object, CarryFlags9e4, 0x9e4).event_done) {
        GIZMOBLOWUP_s *blowup;
        i32 effect;
        FUN_00643e20((char *)object, &position.x, 0);
        blowup = (GIZMOBLOWUP_s *)object->techno;
        effect = 3;
        if (OF(blowup, f32, 0xbc) > 0.0f) {
          effect = 0xb;
        }
        GizmoBlowUp_AddEffects(&position, blowup, 0, effect, 0);
        NewRumble(object->p112c->pad0, 0.6f, 0);
        NewBuzzFrames(object->p112c->pad0, 2, 0);
      }
      return;
    }
    case 6: {
      object->f98c += FRAMETIME;
      if (object->f98c >= object->f998) {
        object->flags9e4 |= 0x8000;
      }
      if (object->f98c >= 0.1f) {
        if (object->b24d != 0) {
          i32 fell = OF(object, CarryFlags9e4, 0x9e4).fell;
          if (fell || object->p112c->f28 == 0.0f) {
            object->b9d9 = 7;
            if (fell && LEGOACT_SUPERCARRY_FALLLAND != -1 &&
                HAS_ANIM(object, LEGOACT_SUPERCARRY_FALLLAND)) {
              object->s9d0 = LEGOACT_SUPERCARRY_FALLLAND;
            } else {
              object->s9d0 = LEGOACT_SUPERCARRY_LAND;
            }
            if (object->s9d0 != -1 && HAS_ANIM(object, object->s9d0)) {
              object->f98c =
                  AnimDuration(object->type15b0, object->s9d0, 0.0f, 0.0f, 1);
              if (object->f98c <= 0.0f) {
                object->f98c = 0.5f;
              }
              ResetAnimPacket(&OF(object, ANIMPACKET_s, 8), -1);
              object->velocity.x = object->velocity.z = 0.0f;
              NewBuzzFrames(object->p112c->pad0,
                            object->s9d0 == LEGOACT_SUPERCARRY_FALLLAND ? 2 : 1,
                            0);
              PlayLandSfx(object, 0, 0);
              return;
            }
          }
          if (object->p112c->f28 > 0.0f) {
            object->b9d9 = 3;
            object->s9d0 = LEGOACT_SUPERCARRY_WALK;
          } else {
            object->b9d9 = 2;
            object->s9d0 = LEGOACT_SUPERCARRY_IDLE;
          }
        } else if (OF(object, CarryFlags9e4, 0x9e4).fell &&
                   object->f98c >= object->f998 + 0.1f && g_unk0096199c != -1 &&
                   HAS_ANIM(object, g_unk0096199c)) {
          object->s9d0 = g_unk0096199c;
        }
      }
      return;
    }
    case 7:
      object->f98c -= FRAMETIME;
      if (object->f98c <= 0.0f || (!OF(object, CarryFlags9e4, 0x9e4).fell &&
                                   object->p112c->f28 > 0.0f)) {
        if (object->p112c->f28 > 0.0f) {
          object->b9d9 = 3;
          object->s9d0 = LEGOACT_SUPERCARRY_WALK;
        } else {
          object->b9d9 = 2;
          object->s9d0 = LEGOACT_SUPERCARRY_IDLE;
        }
      }
      return;
    }
  } else {
    char *target;
    char *blowup;
    if (CanSuperCarryFn == 0 || CanSuperCarryFn(object) == 0) {
      return;
    }
    if ((object->b1fc & 0x80) == 0) {
      return;
    }
    if (object->b24d == 0 || ObjLandReady((char *)object) == 0) {
      return;
    }
    if (SuperCarry_FindCoopCarryByObj(object)) {
      FUN_00642b70(object);
    }
    if (FUN_0062bf50(object, 0xc)) {
      blowup = FUN_00644ab0(object, (char *)world, 0);
      if (blowup != 0) {
        FUN_0062c880((char *)object, (i32)blowup, 0xc);
      }
    }
    target = FUN_0062bff0(object);
    if (target == 0) {
      return;
    }
    blowup = FUN_00644ab0(object, (char *)world, target);
    if (blowup == 0) {
      return;
    }
    if ((OF(object->p112c, u32, 4) & g_unk0095f730) != 0) {
      SuperCarry_Start(object, blowup, 0);
      if ((object->b1fc & 0x80) != 0 && (OF(blowup, u8, 0xa8) & 1) != 0) {
        Hint_SetComplete(g_unk00960e0c);
        if ((object->p54->model_flags & 0x40000000) != 0) {
          Hint_SetComplete(g_unk00960e44);
        }
      }
    } else if ((object->b1fc & 0x80) != 0 && (OF(blowup, u8, 0xa8) & 1) != 0) {
      g_unk00ad10b8 = 1;
    }
  }
}

// from saga legoapi/gizmo/base/gizmo_sys.cpp
// FUNCTION: LEGOBATMAN 0x00646f50
void Unk_00646f50(void) {}

// FUNCTION: LEGOBATMAN 0x00647150
void MiniKit_InitPieces(MINIKIT *minikit, i32 count, variptr_u *buf,
                        variptr_u *buf_end) {
  i32 direction_counts[6];
  i32 index;
  i32 direction;
  char name[64];
  if (minikit->gscn != NULL) {
    for (direction = 0; direction < 6; ++direction) {
      direction_counts[direction] = 0;
    }
    buf->addr = (buf->addr + 3) & ~3u;
    minikit->pieces = (HUBMINIKITPIECE_s *)buf->addr;
    minikit->piece_count = 0;
    for (index = 0; index < count; ++index) {
      for (direction = 0; direction < 6; ++direction) {
        sprintf(name, "%s_%s_%i", CDataList[minikit->id].file,
                minikit_direction_names[direction], index);
        if (NuSpecialFind(minikit->gscn,
                          &minikit->pieces[minikit->piece_count].special, name,
                          1) != 0) {
          minikit->pieces[minikit->piece_count].matrix =
              *NuSpecialGetInstanceMtx(
                  &minikit->pieces[minikit->piece_count].special);
          minikit->pieces[minikit->piece_count].direction = (u8)direction;
          minikit->pieces[minikit->piece_count].direction_index =
              (u8)direction_counts[direction]++;
          ++minikit->piece_count;
        }
      }
    }
    sprintf(name, "%s_shadow", CDataList[minikit->id].file);
    NuSpecialFind(minikit->gscn, &minikit->shadow, name, 1);
    if (minikit->piece_count > 0) {
      buf->addr += minikit->piece_count * sizeof(HUBMINIKITPIECE_s);
    } else {
      minikit->pieces = NULL;
    }
  } else {
    minikit->field_0x9 = -1;
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_carrying_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  NuVec4Set(v, a, a, a, a);
}

#include "../batman/worldinfo_unk.h"
#include <stddef.h>

extern "C" void NuRndrEndReflectionRender(void);

extern "C" void NuRndrStartReflectionRender(i32 value);

i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane,
                     numtx_s *result);

int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

void NuMtxMul(numtx_s *m, numtx_s *m0, numtx_s *m1);

int NuSpecialExistsFn(nuhspecial_s *sp);

// from saga-pc legoapi/minikits.cpp
// FUNCTION: LEGOBATMAN 0x00647310
void CharMiniKit_Draw(i32 id, NUMTX *matrix, i32 reflection_axis,
                      f32 reflection_plane, f32 reflection_height) {
  MINIKIT *kit;
  i32 i;
  if (Char_MiniKit == NULL) {
    return;
  }
  kit = Char_MiniKit[id];
  if (kit == NULL) {
    return;
  }
  for (i = 0; i < kit->piece_count; ++i) {
    NUMTX draw_matrix;
    NUMTX reflected;
    if (NuSpecialExistsFn(&kit->pieces[i].special) == 0) {
      continue;
    }
    draw_matrix = kit->pieces[i].matrix;
    NuMtxMul(&draw_matrix, &draw_matrix, matrix);
    NuSpecialDrawAt(&kit->pieces[i].special, &draw_matrix);
    if (reflection_axis != 0 && reflection_plane != 2000000.0f &&
        MatrixReflection(&draw_matrix, reflection_axis, reflection_plane,
                         reflection_height, &reflected) != 0) {
      NuRndrStartReflectionRender(0);
      NuSpecialDrawAt(&kit->pieces[i].special, &reflected);
      NuRndrEndReflectionRender();
    }
  }
}

struct GameCharData00647430 {
  u8 pad0[0x144];
  u32 flags; // 0x144
  u8 pad148[0x240 - 0x148];
};
struct MiniKitList00647430 {
  i16 id; // 0x00
  u8 pad2[0x1c - 2];
};
struct MiniKitCollection00647430 {
  MiniKitList00647430 *list; // 0x00
  u8 pad4[2];
  u16 count; // 0x06
};
// GLOBAL: LEGOBATMAN 0x00acb82c
extern GameCharData00647430 *g_unk00acb82c;
// GLOBAL: LEGOBATMAN 0x00ad10cc
extern i32 g_unk00ad10cc;
// GLOBAL: LEGOBATMAN 0x00a958bc
extern i32 g_unk00a958bc;
// GLOBAL: LEGOBATMAN 0x00a958c0
extern variptr_u g_unk00a958c0;
// GLOBAL: LEGOBATMAN 0x00ad1158
extern MINIKIT **Char_MiniKit;
struct APICHARACTERMODEL *APICharacterLoaded(i32 character_id);

// from saga-pc legoapi/minikits.cpp (CharacterMiniKits_Load)
// FUNCTION: LEGOBATMAN 0x00647430
void CharacterMiniKits_Load(MiniKitCollection00647430 *collection, char *world,
                            variptr_u *buf, variptr_u *buf_end) {
  i32 i;
  i32 id;
  u32 table_size;
  char path[256];
  if (Char_MiniKit == NULL) {
    return;
  }
  g_unk00ad10cc = g_unk00a958bc;
  for (i = 0; i < CHARCOUNT; ++i) {
    Char_MiniKit[i] = NULL;
  }
  buf->addr = (buf->addr + 3) & ~3;
  *(MINIKIT ***)(world + 0x29c8) = (MINIKIT **)buf->addr;
  table_size = CHARCOUNT * sizeof(MINIKIT *);
  memset(*(MINIKIT ***)(world + 0x29c8), 0, table_size);
  buf->addr += table_size;
  for (i = 0; i < collection->count; ++i) {
    id = collection->list[i].id;
    if ((g_unk00acb82c[id].flags & 0x400000) != 0 ||
        APICharacterLoaded(id) == NULL) {
      continue;
    }
    (*(MINIKIT ***)(world + 0x29c8))[id] = (MINIKIT *)buf->addr;
    buf->addr += 0x18;
    NuStrCpy(path, "chars\\minikits\\");
    NuStrCat(path, CDataList[id].file);
    NuStrCat(path, "\\");
    NuStrCat(path, CDataList[id].file);
    NuStrCat(path, ".gsc");
    buf->addr = (buf->addr + 3) & ~3;
    if (i >= 18) {
      (*(MINIKIT ***)(world + 0x29c8))[id]->gscn =
          NuGScnRead((variptr_u *)&g_unk00a958bc, g_unk00a958c0, path);
    } else {
      (*(MINIKIT ***)(world + 0x29c8))[id]->gscn =
          NuGScnRead(buf, *buf_end, path);
    }
    (*(MINIKIT ***)(world + 0x29c8))[id]->id = (i16)id;
    if ((*(MINIKIT ***)(world + 0x29c8))[id]->gscn != 0) {
      MiniKit_InitPieces((*(MINIKIT ***)(world + 0x29c8))[id], 10, buf,
                         buf_end);
      Char_MiniKit[id] = (*(MINIKIT ***)(world + 0x29c8))[id];
    } else {
      (*(MINIKIT ***)(world + 0x29c8))[id] = NULL;
      buf->addr -= 0x18;
    }
  }
}

struct AreaData006477f0 {
  char pad0[0x7c];
  u32 flags;
  char pad1[0xbc - 0x80];
};
extern AreaData006477f0 *ADataList;
extern int AREACOUNT;

struct Unk647660Flags {
  char pad0[0x7c];
  u32 flags;
};
struct Unk647660Obj {
  char pad0[0x130];
  Unk647660Flags *f130;
  char pad134[0x297c - 0x134];
  void *p297c;
  i32 i2980;
  u8 b2984;
  char pad2985[0x29c8 - 0x2985];
  i32 **p29c8;
};
void NuGScnRemove(void *p);

// FUNCTION: LEGOBATMAN 0x00647660
void CharacterMiniKits_Dump(Unk647660Obj *o) {
  i32 i;
  if (o->p297c) {
    NuGScnRemove(o->p297c);
    o->p297c = 0;
    o->i2980 = 0;
    o->b2984 = 0;
  }
  if (o->p29c8) {
    if (o->f130 && (o->f130->flags & 5) == 5) {
      if (Char_MiniKit) {
        for (i = 0; i < CHARCOUNT; i++) {
          if (o->p29c8[i] && *o->p29c8[i]) {
            NuGScnRemove((void *)*o->p29c8[i]);
            *o->p29c8[i] = 0;
          }
          Char_MiniKit[i] = 0;
        }
        g_unk00a958bc = g_unk00ad10cc;
      }
    } else {
      for (i = 0; i < AREACOUNT; i++) {
        if (o->p29c8[i] && *o->p29c8[i]) {
          NuGScnRemove((void *)*o->p29c8[i]);
          *o->p29c8[i] = 0;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006477f0
int AllMiniKitsDone(char *p, u32 mask) {
  if (!p) {
    return 1;
  }
  u32 m = mask | 0x10;
  for (int i = 0; i < AREACOUNT; i++) {
    if ((m & ADataList[i].flags) == m && p[6 + i * 12] == 0) {
      return 0;
    }
  }
  return 1;
}

i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y,
                             f32 scale_z, u16 rotate_x, u16 rotate_y,
                             u16 rotate_z, nuhspecial_s *special,
                             i32 rotate_order);
extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                       f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                       u8 green, u8 blue);
WORLDINFO_s *WorldInfo_CurrentlyActive();
float NuFmod(float a, float b);
extern i32 ChallengeMode;
// GLOBAL: LEGOBATMAN 0x009631bc
extern i32 g_unk009631bc;
extern i32 g_unk009631c0;
// GLOBAL: LEGOBATMAN 0x009631c4
extern i32 g_unk009631c4;
// GLOBAL: LEGOBATMAN 0x009631c8
extern i32 g_unk009631c8;
// GLOBAL: LEGOBATMAN 0x0096681c
extern f32 g_unk0096681c;
// GLOBAL: LEGOBATMAN 0x00966820
extern f32 g_unk00966820;
// GLOBAL: LEGOBATMAN 0x00966824
extern f32 g_unk00966824;
// GLOBAL: LEGOBATMAN 0x00966828
extern f32 g_unk00966828;
extern f32 g_unk0096682c;
// GLOBAL: LEGOBATMAN 0x00966830
extern f32 g_unk00966830;
// GLOBAL: LEGOBATMAN 0x00966834
extern f32 g_unk00966834;
// GLOBAL: LEGOBATMAN 0x00966838
extern f32 g_unk00966838;

// from saga-pc legoapi/minikits.cpp (_DrawMiniKitCount)
// FUNCTION: LEGOBATMAN 0x00647850
void DrawMiniKitCount(f32 time, f32 scale, i32 amount, i32 total) {
  i32 ids[3];
  ids[1] = -1;
  ids[2] = -1;
  if (ChallengeMode != 0) {
    ids[0] = g_unk009631bc;
  } else {
    ids[0] = g_unk009631c0;
    ids[1] = g_unk009631c4;
    ids[2] = g_unk009631c8;
  }
  if (ids[0] == -1 || time <= 0.0f) {
    return;
  }
  f32 factor = NuSinApprox((i32)(time * 16384.0));
  f32 x = (g_unk0096681c - g_unk00966824) * factor + g_unk00966824;
  f32 y = (((g_unk00966820 - g_unk00966828))) * factor + g_unk00966828;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  for (i32 i = 0; i < 3; i++) {
    if (world->lev_objs[ids[i]].active != 0) {
      u16 pitch;
      u16 angle;
      u16 roll;
      if (i == 0) {
        angle = (u16)(i32)(NuFmod(g_unk00a95ff0, 4.0f) * 0.25 * 65536.0);
        pitch = (u16)(i32)(NuSinApprox(angle * 2) * 1820.0);
        roll = 0;
      } else {
        angle = 0;
        pitch = 0;
        if (i == 1) {
          roll = (u16)(i32)(NuFmod(g_unk00a95ff0, 15.0f) / 15.0 * -65536.0);
        } else {
          roll = (u16)(i32)(NuFmod(g_unk00a95ff0, 15.0f) / 15.0 * 65536.0);
        }
      }
      factor = g_unk0096682c * scale;
      DrawPanel3DObjectNoAlpha(x, y + g_unk00966830, 1.0f, factor, factor,
                               factor, pitch, angle, roll,
                               &world->lev_objs[ids[i]].special, 2);
    }
  }
  char text[32];
  sprintf(text, "%i/%i", amount, total);
  factor = g_unk00966834 * scale;
  Text3D(text, x, y + g_unk00966838, 1.0f, factor, factor, factor, 0, 255, 0,
         127);
}

struct Unk00647eb0Msg {
  char pad0[0xe2];
  u16 fe2;
  char pade4[0xfa - 0xe4];
  u16 ffa;
};
i32 FindGameMsgs(i32 type, i32 unused, i32 clear, i32 player, void *buf,
                 Unk00647eb0Msg **out);

struct Unk00647b60Obj {
  char pad0[0xc0];
  f32 fc0;
  char padc4[0xe0 - 0xc4];
  u16 fe0;
  u16 fe2;
  char pade4[0xfa - 0xe4];
  u16 ffa;
};
extern f32 FRAMETIME;

// FUNCTION: LEGOBATMAN 0x00647b60
void FUN_00647b60(Unk00647b60Obj *o) {
  o->fe2 = (u16)(i32)((f32)o->ffa / o->fc0 * FRAMETIME +
                      (FRAMETIME * 16384.0 + (f64)o->fe2));
  o->fe0 = (u16)(i32)(NuSinApprox(o->fe2 * 2) * 1820.0);
}

void NewRumbleAllPlayers(float strength, float duration, i32 frames, i32);
struct GAMECAMERA_s;
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, NUVEC *source);
void EndChallenge(i32 mode, i32 b);
// GLOBAL: LEGOBATMAN 0x0095f624
extern GAMECAMERA_s *GameCam;
// GLOBAL: LEGOBATMAN 0x00ad10c8
extern f32 g_unk00ad10c8;
// GLOBAL: LEGOBATMAN 0x00aca424
extern i32 g_unk00aca424;
// GLOBAL: LEGOBATMAN 0x00aca42c
extern i32 g_unk00aca42c;
// GLOBAL: LEGOBATMAN 0x00aca434
extern i32 g_unk00aca434;
// GLOBAL: LEGOBATMAN 0x00aca438
extern i32 g_unk00aca438;

struct Unk00647dd0Msg {
  char pad0[0xe6];
  u16 icon;
};

// from saga-pc legoapi/minikits.cpp (MiniKit_GameMsg_End)
// FUNCTION: LEGOBATMAN 0x00647dd0
void FUN_00647dd0(Unk00647dd0Msg *message) {
  g_unk00ad10c8 = 2.0f;
  if (WorldInfo_CurrentlyActive()->area != NULL && (i16)message->icon != -1) {
    if ((i16)message->icon == g_unk009631c0) {
      ++g_unk00aca42c;
      if (g_unk00aca42c > g_unk00aca424) {
        g_unk00aca42c = g_unk00aca424;
      }
    } else if ((i16)message->icon == g_unk009631bc &&
               g_unk00aca438 < g_unk00aca434) {
      ++g_unk00aca438;
      if (g_unk00aca438 == g_unk00aca434 && g_unk00aca434 >= 10) {
        EndChallenge(2, 1);
      }
    }
  }
  GameAudio_PlaySfx(0x39, NULL, 0, 0);
  NewRumbleAllPlayers(0.6f, 0.0f, 0, 0);
  GameCam_Judder(GameCam, -0.2f, 0, NULL);
}

// FUNCTION: LEGOBATMAN 0x00647eb0
void FUN_00647eb0(void) {
  Unk00647eb0Msg *msgs[0x80];
  i32 n = FindGameMsgs(5, 0, 0, -1, 0, msgs);
  for (i32 i = 0; i < n; i++) {
    msgs[i]->fe2 = (u16)(i32)(NuFmod(g_unk00a95ff0, 4.0f) * 0.25 * 65536.0);
    msgs[i]->ffa = 0;
  }
}

struct Unk00647f80Save {
  char pad0[5];
  u8 count5;
  char pad6[6];
};
struct Unk00647f80Rec {
  char name[8];
  i16 idx;
  char pada[2];
};
struct Unk00647f80Entry {
  char names[0x50];
  u8 n;
  char pad51[3];
};
extern Unk00647f80Save *g_unk00aca594;
extern Unk00647f80Entry *g_unk00aca8fc;
extern Unk00647f80Rec g_unk00ad10e0[];

// FUNCTION: LEGOBATMAN 0x00647f80
void FUN_00647f80(i32 idx) {
  if (idx != -1 && g_unk00aca594 != 0 && g_unk00aca8fc != 0) {
    for (i32 i = 0; i < g_unk00aca428; i++) {
      if (g_unk00aca594[idx].count5 < 10)
        g_unk00aca594[idx].count5++;
      i32 k = g_unk00ad10e0[i].idx;
      if (g_unk00aca8fc[k].n < 10) {
        NuStrCpy(g_unk00aca8fc[k].names + g_unk00aca8fc[k].n * 8,
                 g_unk00ad10e0[i].name);
        g_unk00aca8fc[k].n++;
      }
    }
  }
}

struct Unk00648040Ent {
  void *ptr;
  i32 val;
  u8 flag;
  char pad[0x0f];
};
struct Unk00648040Obj {
  char pad[0x2994];
  Unk00648040Ent ents[2];
};
void NuGScnRemove(void *p);

// FUNCTION: LEGOBATMAN 0x00648040
void FUN_00648040(Unk00648040Obj *o) {
  for (i32 i = 0; i < 2; i++) {
    if (o->ents[i].ptr != 0) {
      NuGScnRemove(o->ents[i].ptr);
      o->ents[i].ptr = 0;
      o->ents[i].val = 0;
      o->ents[i].flag = 0;
    }
  }
}
