// gameapi/losehat_unk.cpp: LoseHat (Mac); file name unproven.

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "anim_unk.h"
#include "gameapi_types.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0065b9e0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x0065ba00
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0065baa0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Hat drop at a locator matrix; name unknown.
void Unk0065c0b0(void *mtx, nuvec_s *vel, GameObject_s *object, i32 b);

struct HatPartView {
  char pad0[0x100];
  f32 f100;
  char pad104[0x240 - 0x104];
  u32 f240;
};
struct HatObjView {
  char pad0[8];
  char packet[0x50 - 8];
  void *model;
  char pad54[0x98c - 0x54];
  f32 timer;
  char pad990[0x9bc - 0x990];
  HatPartView *part;
  char pad9c0[0x9d0 - 0x9c0];
  short anim;
  char pad9d2[0x9d8 - 0x9d2];
  unsigned char flag;
  char pad9d9[2];
  signed char slot;
  char pad9dc[0x1574 - 0x9dc];
  u32 f1574;
};
extern i32 DAT_009605a0;
extern f32 FRAMETIME;
void KillPart(void *part, i32 reason);

void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
i32 NuAngSub(i32 a, i32 b);
void PartRandomizeSeedsUnk(char *p);

// FUNCTION: LEGOBATMAN 0x0065bac0
void FUN_0065bac0(char *p) {
  *(u32 *)(p + 0x10c) |= 0x80;
  PartRandomizeSeedsUnk(p);
  i32 ang = NuAngSub(0xa000, qrand() / 4);
  f32 *v = (f32 *)(p + 0x80);
  NuVecRotateY((nuvec_s *)v, (nuvec_s *)v, ang);
  f64 q = 0.25;
  ((f32 *)(p + 0x80))[0] *= q;
  *(u32 *)(p + 0x1c0) = 0;
  *(f32 *)(p + 0x88) *= q;
  *(f32 *)(p + 0x84) = NuFabs(*(f32 *)(p + 0x84));
}

struct HatAddPart {
  void *matrix;
  u32 pad4;
  nuvec_s *velocity;
  u32 padc_0;
  u32 padc_1;
  f32 f14;
  f32 f18;
  f32 gravity;
  u32 pad20;
  char *special;
  u32 pad28;
  u32 flags;
  u32 pad30_0;
  u32 pad30_1;
  u32 pad30_2;
  void (*f3c)(void *);
  void (*f40)(void *);
  u32 pad44;
  void (*f48)(void *);
  u32 pad4c;
  void (*f50)(void *);
  u32 pad54;
  void (*f58)(void *);
  u32 pad5c_0;
  u32 pad5c_1;
  u32 pad5c_2;
  u32 pad5c_3;
  u32 pad5c_4;
  u32 pad5c_5;
  u32 pad5c_6;
  u32 pad5c_7;
  u32 pad5c_8;
  u32 pad5c_9;
  u32 pad5c_10;
  u32 pad5c_11;
  u32 pad5c_12;
  u32 pad5c_13;
  u32 pad5c_14;
  u32 pad5c_15;
  f32 time_step;
  u32 owner_byte;
  u32 pada4_0;
  u32 pada4_1;
  u32 pada4_2;
  u32 pada4_3;
  u32 pada4_4;
  u32 pada4_5;
  u32 pada4_6;
  u32 pada4_7;
  u32 pada4_8;
  u32 pada4_9;
  u32 pada4_10;
  u32 pada4_11;
  u8 fd4;
  u8 padd5a;
  u8 padd5b;
  u8 padd5c;
};
extern HatAddPart Default_ADDPART;
extern f32 DAT_008514cc;
extern f32 DAT_00854284;
void *AddPart(HatAddPart *p);
void FUN_00684ad0(nuvec_s *out, nuvec_s *v, i32 a);
void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);
void FUN_0065bb40(void *);
void FUN_005f7cc0(void *);
void FUN_005f7bb0(void *);
void FUN_005f8a10(void *);

struct HatPartDraw {
  u8 pad0[0x30];
  nuvec_s pos; // 0x30
  u8 pad3c[0x148 - 0x3c];
  u32 flags;    // 0x148
  u32 hasLight; // 0x14c
  u8 special[0x21a - 0x150];
  u8 f21a;
};

// GLOBAL: LEGOBATMAN 0x00a361b0
extern char *Part;

// GLOBAL: LEGOBATMAN 0x009631cc
extern i32 g_unk009631cc;
// GLOBAL: LEGOBATMAN 0x00966734
extern f32 g_unk00966734[];
// GLOBAL: LEGOBATMAN 0x00a96020
extern f32 g_unk00a96020;
// GLOBAL: LEGOBATMAN 0x008514d0
extern f32 g_unk008514d0;

i32 FUN_005f7d00(void *part);
void SetLevelLights(void *set, f32 scale);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
void NuMtxSetRotationZ(numtx_s *m, i32 a);
void NuMtxMulR(numtx_s *m, numtx_s *m0, numtx_s *m1);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
float NuFmod(float a, float b);

struct HatPartHit {
  u8 pad0[0x30];
  nuvec_s pos; // 0x30
  u8 pad3c[0xe4 - 0x3c];
  f32 radius; // 0xe4
  u8 pade8[0x148 - 0xe8];
  u32 flags; // 0x148
};

typedef struct ADDGAMEMSG_s {
  char *text;       // 0x00
  void *position;   // 0x04
  void *target;     // 0x08
  f32 scale;        // 0x0c
  f32 target_scale; // 0x10
  u8 red;           // 0x14
  u8 green;         // 0x15
  u8 blue;          // 0x16
  u8 alpha;         // 0x17
  u32 flags;        // 0x18
  f32 duration;     // 0x1c
  f32 delay;        // 0x20
  u32 pad24;
  void *p28; // 0x28
  u32 pad2c[3];
  void *end_fn; // 0x38
  u32 pad3c[4];
  i8 player; // 0x4c
  u8 b4d;
  u8 b4e;
  u8 b4f;
} ADDGAMEMSG;

// GLOBAL: LEGOBATMAN 0x00960c98
extern ADDGAMEMSG AddGameMsg_Default;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x009f78f4
extern void *CurTerr;
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;
// GLOBAL: LEGOBATMAN 0x00961a60
extern i16 g_unk00961a60;
// GLOBAL: LEGOBATMAN 0x009618a4
extern i16 g_unk009618a4;
// GLOBAL: LEGOBATMAN 0x008510a4
extern const f32 g_unk008510a4;
// GLOBAL: LEGOBATMAN 0x00851120
extern const f32 g_unk00851120;
// GLOBAL: LEGOBATMAN 0x00a95800
extern char *g_unk00a95800;
// GLOBAL: LEGOBATMAN 0x0095eb6c
extern char *g_unk0095eb6c;
// GLOBAL: LEGOBATMAN 0x00960694
extern u8 g_unk00960694[][3];
// GLOBAL: LEGOBATMAN 0x00a96028
extern f32 g_unk00a96028;

struct KpObj;
i32 ObjLandReady(char *obj);
extern "C" float NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
extern "C" f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                            f32 end_frame, i32 subtract_blend_out);
void LoseHat(GameObject_s *object);
void FUN_005f83e0(KpObj *obj, i32 animation, i32 excluded, i32 mode,
                  f32 vertical_scale, i32 use_reset_velocity, u16 *angle,
                  f32 amp, u8 arg28);
void *AddGameMsg(ADDGAMEMSG *message);

// FUNCTION: LEGOBATMAN 0x0065bb40
// Loose hat update: a player standing under it and facing it picks it up.
void FUN_0065bb40(void *vp) {
  HatPartHit *p = (HatPartHit *)vp;
  GameObject_s *other = 0;
  i32 found = 0;
  if (p->pos.y < *(i32 *)((char *)CurTerr + 0x1bac) - 5.0)
    p->flags &= ~1;
  if ((p->flags & 2) && DAT_009605a0 != -1) {
    for (i32 i = 0; i < 8; i++) {
      GameObject_s *obj = Player[i];
      if (obj != 0 && (obj->flags1fc & 1) && (obj->flags1fc & 0x1000) &&
          obj->b257 == 0 && (obj->flags1fc & 0x80) && obj->b24d != 0 &&
          ObjLandReady((char *)obj)) {
        nuvec_s delta;
        f32 dist = NuVecXZDistSqr(&p->pos, &obj->v80, &delta);
        f32 range = obj->radius + p->radius + 0.2f;
        if (dist < range * range) {
          nuvec_s forward;
          NuVecRotateY(&forward, &v001, (u16)obj->facing_angle);
          if (delta.x * forward.x + delta.z * forward.z > 0.0 &&
              (obj->p112c->buttons8 & g_unk0095f730))
            found = 1;
          if (found) {
            obj->b9db = (char)DAT_009605a0;
            obj->b9d8 = 0;
            obj->techno = (TECHNO_s *)p;
            obj->s9d0 = g_unk00961a60;
            f32 t = AnimDuration(obj->type15b0, obj->s9d0, 0.0f, 0.0f, 1);
            obj->f98c = t;
            if (t <= 0.0f) {
              obj->f98c = g_unk008510a4;
              obj->s9d0 = g_unk009618a4;
            }
            if (obj->hat != 0) {
              LoseHat(obj);
            } else {
              i32 locator = ((i8 *)obj->p54->p24)[0x229];
              if (locator != -1)
                FUN_005f83e0((KpObj *)obj, locator, -1, 1, 0.0f, 0, 0, 0.0f,
                             0x41);
            }
          } else {
            other = obj;
          }
        }
      }
    }
    if (other != 0 && (p->flags & 1)) {
      ADDGAMEMSG msg = AddGameMsg_Default;
      msg.text = g_unk00a95800 ? g_unk00a95800 : g_unk0095eb6c;
      msg.scale = g_unk00851120;
      msg.position = &p->pos;
      msg.flags = 0x87;
      msg.b4f = 4;
      if (Player[0] != 0 && (Player[0]->flags1fc & 0x80) && Player[1] != 0 &&
          (Player[1]->flags1fc & 0x80))
        msg.b4f = (other->b24c ? 2 : 8) | 4;
      msg.red = g_unk00960694[other->b24c][0];
      msg.green = g_unk00960694[other->b24c][1];
      msg.blue = g_unk00960694[other->b24c][2];
      msg.alpha = (u8)(i32)(NuSinApprox((
                                u16)(i32)(NuFmod(g_unk00a96028, g_unk008510a4) *
                                          2.0f * 65536.0)) *
                                48.0 +
                            80.0);
      AddGameMsg(&msg);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0065bed0
// Part draw callback: lights the part, draws its special, and draws the
// level object marker rotating beside it.
i32 FUN_0065bed0(HatPartDraw *p) {
  numtx_s m;
  f32 sign;
  i32 r = FUN_005f7d00(p);
  if (r != 0 && (p->flags & 2) != 0 && (p->f21a & 0x20) != 0) {
    p->flags &= ~0x200;
    if (p->hasLight != 0) {
      u16 t;
      u32 idx = (u32)((char *)p - Part) / 0x250;
      m = *(numtx_s *)p;
      SetLevelLights(g_unk00960894->rtl_set, g_unk00966734[(i32)(idx & 3)]);
      if (NuSpecialDrawAt((nuhspecial_s *)p->special, &m) != 0) {
        p->flags |= 0x600;
        if (g_unk009631cc != -1 &&
            g_unk00960894->lev_objs[g_unk009631cc].active != 0) {
          sign = (idx & 1) ? 1.0f : g_unk008514d0;
          t = (u16)(NuFmod(g_unk00a96020, 15.0f) / 15.0 * 65536.0);
          i32 ang = (i32)((((i32)(idx & 3) << 14) - t) * sign);
          NuMtxSetRotationZ(&m, ang);
          NuMtxMulR(&m, &m, (numtx_s *)((u8 *)g_unk0095f624 + 0xb8));
          NuMtxTranslate(&m, &p->pos);
          NuSpecialDrawAt(&g_unk00960894->lev_objs[g_unk009631cc].special, &m);
        }
      }
      SetLevelLights(g_unk00960894->rtl_set, 1.0f);
    }
    r = 0;
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x0065c0b0
void Unk0065c0b0(void *mtx, nuvec_s *vel, GameObject_s *object, i32 b) {
  HatObjView *o = (HatObjView *)object;
  nuvec_s dir;
  if (mtx == 0 || o == 0 || o->f1574 == 0)
    return;
  if (vel == 0) {
    dir.z = 0.0f;
    dir.x = 0.0f;
    dir.y = 1.0f;
    FUN_00684ad0(&dir, &dir, qrand());
    NuVecRotateX(&dir, &dir, qrand());
    vel = &dir;
  }
  HatAddPart params = Default_ADDPART;
  params.f14 = DAT_008514cc;
  params.f18 = DAT_008514cc;
  params.gravity = DAT_00854284;
  params.matrix = mtx;
  params.velocity = vel;
  params.flags = 0x42d2;
  params.special = *(char **)(o->f1574 + 0x24) + 0x14;
  params.time_step = FRAMETIME;
  params.f48 = (void (*)(void *))FUN_0065bb40;
  params.owner_byte = *(u8 *)((char *)o + 0x259);
  params.fd4 = 0x22;
  params.f50 = FUN_005f7cc0;
  params.f58 = (void (*)(void *))FUN_0065bed0;
  params.f3c = FUN_005f7bb0;
  params.f40 = FUN_005f8a10;
  char *r = (char *)AddPart(&params);
  if (r != 0)
    *(u32 *)(r + 0x240) = o->f1574;
}

// FUNCTION: LEGOBATMAN 0x0065c1e0
void HatTimerUpdate(HatObjView *o) {
  if (o->slot != DAT_009605a0)
    return;
  o->timer = o->timer - FRAMETIME;
  if (o->part != 0)
    o->part->f100 = DAT_00850fac;
  f32 a = AnimListFrame((CHARACTERMODEL_s *)o->model, o->anim, 0);
  f32 b = AnimListFrame((CHARACTERMODEL_s *)o->model, o->anim, 1);
  f32 *p = AnimPlaying((ANIMPACKET_s *)o->packet, o->anim, 1, 0);
  if ((a > 1.0f && p != 0 && *p >= a) || o->timer <= 0.0f) {
    if (o->part != 0) {
      o->f1574 = o->part->f240;
      KillPart(o->part, 2);
      o->part = 0;
    }
    if (o->timer <= 0.0f)
      o->slot = -1;
  }
  if (o->flag == 0) {
    if (b > 1.0f && p != 0 && *p >= b)
      o->flag = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x0065c320
void LoseHat(GameObject_s *object) {
  if (object->hat == 0)
    return;
  i32 locator = object->p54->p24->hat_locator;
  if (locator != -1 && object->p50->locator_present[locator] != 0) {
    Unk0065c0b0(&object->locator_mtx[locator], 0, object, 1);
    object->hat = 0;
    return;
  }
  locator = object->p54->p24->hat_locator2;
  if (locator != -1 && object->p50->locator_present[locator] != 0)
    Unk0065c0b0(&object->locator_mtx[locator], 0, object, 1);
  object->hat = 0;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_losehat_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  NuVec4Set(v, a, a, a, a);
}
