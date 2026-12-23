// gameapi/unk_00642690.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/numem.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gameapi_types.h"
#include <stdlib.h>

// FUNCTION: LEGOBATMAN 0x00642690
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x006426b0
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x006426e0
static i16 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x00642820
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006428c0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006428d0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00642690(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[5] = NuFsign(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_006426e0(f32 a) { return NuASin(a); }

// GLOBAL: LEGOBATMAN 0x00966734
extern f32 g_unk00966734[4];
// GLOBAL: LEGOBATMAN 0x00966744
extern f32 g_unk00966744;
// GLOBAL: LEGOBATMAN 0x00966748
extern f32 g_unk00966748;
// GLOBAL: LEGOBATMAN 0x00a96028
extern f32 g_unk00a96028;
// GLOBAL: LEGOBATMAN 0x00a96020
extern f32 GameTimeElapsed;

// FUNCTION: LEGOBATMAN 0x006428f0
void FUN_006428f0(i32 flag, f32 s) {
  f32 t;
  f32 *p;
  if (s > 1.0f) {
    s = 1.0f;
  } else if (s < 0.0f) {
    s = 0.0f;
  }
  if (flag != 0) {
    t = NuFmod(g_unk00a96028, 0.5f);
    g_unk00966734[0] =
        NuSinApprox((i32)((t + t) * 65536.0)) * g_unk00966748 + g_unk00966744;
    g_unk00966734[1] = g_unk00966734[0];
    if (s < 1.0f) {
      g_unk00966734[0] = (g_unk00966734[0] - 1.0f) * s + 1.0f;
    }
    t = NuFmod(GameTimeElapsed, 1.5f);
    g_unk00966734[2] =
        NuSinApprox((i32)(t / 1.5 * 65536.0)) * g_unk00966748 + g_unk00966744;
    g_unk00966734[3] = g_unk00966734[0];
    return;
  }
  t = NuFmod(g_unk00a96028, 0.5f);
  p = g_unk00966734;
  do {
    *p = NuSinApprox((i32)((t + t) * 65536.0)) * g_unk00966748 + g_unk00966744;
    t = (f32)(t + 0.125);
    if (t >= 0.5f) {
      t = (f32)(t - 0.5);
    }
    if (s < 1.0f) {
      *p = (*p - 1.0f) * s + 1.0f;
    }
    p++;
  } while ((i32)p < (i32)&g_unk00966744);
}

struct Slot00ad1080 {
  u8 active;
  char pad1[0xf];
  void *ptr;
  char pad14[0xc];
};
extern Slot00ad1080 g_unk00ad1080[1];
// FUNCTION: LEGOBATMAN 0x00642ac0
Slot00ad1080 *Unk_00642ac0(void *p) {
  if (!p)
    return 0;
  for (i32 i = 0; i < 1; i++) {
    if (g_unk00ad1080[i].active && g_unk00ad1080[i].ptr == p)
      return &g_unk00ad1080[i];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00642b40
Slot00ad1080 *Unk_00642b40() {
  for (i32 i = 0; i < 1; i++) {
    if (!g_unk00ad1080[i].active)
      return &g_unk00ad1080[i];
  }
  return 0;
}

struct Unk00ad1080 {
  char active;
  char pad1[7];
  void *p[2];
  char pad2[16];
};

// FUNCTION: LEGOBATMAN 0x00642b00
Unk00ad1080 *SuperCarry_FindCoopCarryByObj(void *key) {
  if (!key)
    return 0;
  for (i32 i = 0; i < 2; i++) {
    if (((Unk00ad1080 *)g_unk00ad1080)[i].active &&
        (((Unk00ad1080 *)g_unk00ad1080)[i].p[0] == key ||
         ((Unk00ad1080 *)g_unk00ad1080)[i].p[1] == key))
      return &((Unk00ad1080 *)g_unk00ad1080)[i];
  }
  return 0;
}

i32 ObjLandReady(char *obj);
extern i32 (*g_unk00ad10a0)(char *);

struct Unk00642b70Slot {
  u8 active;
  u8 b1;
  char pad2[2];
  f32 f4;
  void *p[2];
  i32 f10;
  char pad14[0xc];
};
#define g_slots ((Unk00642b70Slot *)g_unk00ad1080)

// FUNCTION: LEGOBATMAN 0x00642b70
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
i32 RotDiff(u16 current, u16 target);
extern "C" void NuSpecialGetBounds(void *special, nuvec_s *min, nuvec_s *max);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
// GLOBAL: LEGOBATMAN 0x00850ff8
extern double g_unk00850ff8;

// FUNCTION: LEGOBATMAN 0x00642c00
u32 FUN_00642c00(char *obj, void *special, u16 target, f32 *out, f32 *out2,
                 i16 *rot, f32 *size) {
  nuvec_s mn;
  nuvec_s mx;
  nuvec_s d;
  if (out == 0 || out2 == 0 || rot == 0 || size == 0) {
    return 0;
  }
  NuSpecialGetBounds(special, &mn, &mx);
  i32 raw = RotDiff(*(u16 *)(obj + 0x5a), target);
  i32 diff = abs(raw);
  if (diff < 0x2000) {
    *rot = 0;
  } else if (diff > 0x6000) {
    *rot = (i16)0x8000;
  } else {
    u16 r = raw < 0 ? 0xc000 : 0x4000;
    *rot = r;
  }
  NuVecSub(&d, &mx, &mn);
  i16 s = *(i16 *)(obj + 0x9ca);
  if (s == 0x4000 || s == -0x4000) {
    if (d.x * g_unk00850ff8 > d.z) {
      *(i16 *)(obj + 0x9ca) = s + 0x4000;
    }
  } else if (d.z * g_unk00850ff8 > d.x) {
    *(i16 *)(obj + 0x9ca) = s + 0x4000;
  }
  if (*rot == 0) {
    out[0] = 0.0f;
    out[1] = -mn.y;
    out[2] = -mn.z;
    *size = NuFabs(mn.z) + NuFabs(mx.z);
  } else if (*rot == -0x8000) {
    out[0] = 0.0f;
    out[1] = -mn.y;
    out[2] = mx.z;
    *size = NuFabs(mn.z) + NuFabs(mx.z);
  } else if (*rot == -0x4000) {
    out[0] = 0.0f;
    out[1] = -mn.y;
    out[2] = mx.x;
    *size = NuFabs(mn.x) + NuFabs(mx.x);
  } else {
    *rot = 0x4000;
    out[0] = 0.0f;
    out[1] = -mn.y;
    out[2] = -mn.x;
    *size = NuFabs(mn.x) + NuFabs(mx.x);
  }
  out2[0] = out[0];
  out2[1] = (mx.y - mn.y) * 0.5 + out[1];
  out2[2] = out[2];
  return target;
}

extern f32 g_unk009ca98c;
extern f32 g_unk00850fac;
extern i32 g_unk00ad10a4;
extern u32 ClimbTypes[][7];
extern "C" void NewTerrPlatformsOff(void);
extern "C" i32 ShadowInfo(void);
extern "C" i32 EShadowInfo(void);
f32 GameShadow(struct GameObject_s *object, struct nuvec_s *position,
               f32 probe_height, i32 terrain_mask);
// GLOBAL: LEGOBATMAN 0x00960894
// GLOBAL: LEGOBATMAN 0x00960a28
// GLOBAL: LEGOBATMAN 0x00960a2c
// GLOBAL: LEGOBATMAN 0x00960e14
// GLOBAL: LEGOBATMAN 0x009696f0
extern char *g_unk00960894;
extern i32 g_unk00960a28;
extern i16 g_unk00960a2c[];
extern i32 g_unk00960e14;
extern double g_unk008510a8;
struct Unk642e40Mtx {
  u32 w[16];
};
extern Unk642e40Mtx g_unk009696f0;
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
void FUN_005d9840(char *a, char *b, i32 c, i32 d, i32 e);

// FUNCTION: LEGOBATMAN 0x00642e40
static i32 FUN_00642e40(f32 *from, char *inner, char *pos, u16 rot, char flag) {
  f32 dist;
  f32 a[3];
  f32 c[3];
  char *hit =
      Plug_FindNearest(*(void **)(g_unk00960894 + 0x52f8), (nuvec_s *)pos,
                       &dist, 1, *(u16 *)(inner + 0xaa), 0);
  if (hit != 0 && dist < *(f32 *)(hit + 0x40) * *(f32 *)(hit + 0x40)) {
    if (from != 0) {
      i32 i;
      a[0] = from[0];
      a[1] = from[1] + g_unk008510a8;
      a[2] = from[2];
      i = 0;
      if (g_unk00960a28 > 0) {
        do {
          f32 t = (f32)i / (g_unk00960a28 - 1);
          c[0] = t * (*(f32 *)(hit + 0x10) - a[0]) + a[0];
          c[1] = a[1] + t * (*(f32 *)(hit + 0x14) - a[1]);
          c[2] = a[2] + (*(f32 *)(hit + 0x18) - a[2]) * t;
          AddVariableShotDebrisEffect(
              *(i32 *)(*(char **)(*(char **)(g_unk00960894 + 0x138) + 8) +
                       g_unk00960a2c[i] * 0x14),
              c, 1, 0, 0);
          AddVariableShotDebrisEffect(
              *(i32 *)(*(char **)(*(char **)(g_unk00960894 + 0x138) + 8) +
                       g_unk00960a2c[i] * 0x14),
              a, 1, 0, 0);
          i++;
        } while (i < g_unk00960a28);
      }
    }
    Plug_MakeDrawMtx(hit, inner);
    Plug_Plug(hit, 0, *(u16 *)(inner + 0xaa));
    *(i32 *)(hit + 0x28) =
        (i32)(inner - *(char **)(g_unk00960894 + 0x5230)) / 300;
    Hint_SetComplete(g_unk00960e14);
    FUN_005d9840(hit + 0x10, inner, 0, 3, 0);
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
struct nuhspecial_s;
struct numtx_s;
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

struct GAMECAMERA_s;
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis,
                    nuvec_s *source);
i32 qrand(void);
void KillPart(void *part, i32 reason);
i32 GizmoBlowupBlowup(void *blowup, i32 effects, i32 hit_type, i32 a, void *b,
                      i32 c);
void GizmoBlowupAddDefaultExplosionDebris(nuvec_s *position);
struct GIZMOBLOWUP_s;
struct GameObject_s;
void GizmoBlowUp_AddEffects(nuvec_s *position, GIZMOBLOWUP_s *blowup, i32 count,
                            i32 flags, GameObject_s *object);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);

// Per-frame hit handling of a thrown part: bounces it, or breaks it (and its
// blowup), then shakes the camera by the impact speed.
// FUNCTION: LEGOBATMAN 0x006430b0
void FUN_006430b0(char *obj) {
  f32 speed = NuVecMag((nuvec_s *)(obj + 0x80));
  char *inner = *(char **)(obj + 0x228);
  GameAudio_PlaySfx(0x97, obj + 0x30, 0, 0);
  if (*(u32 *)(obj + 0x148) & 0x8000) {
    KillPart(obj, 0);
    if (inner != 0) {
      GizmoBlowupBlowup(inner, 0, -1, 0, 0, 0);
    }
  } else if (*(f32 *)(obj + 0xfc) >= 3.0f && *(f32 *)(obj + 0xb4) > 0.5f) {
    KillPart(obj, 0);
  } else if (inner != 0 && (*(u8 *)(inner + 0xa8) & 1)) {
    i32 info = -1;
    NewTerrPlatformsOff();
    if (GameShadow(0, (nuvec_s *)(obj + 0x30), g_unk009ca98c, -1) !=
        2000000.0) {
      info = ShadowInfo();
      EShadowInfo();
    }
    if (((*(u32 *)(obj + 0x148) & 0x10) ||
         ((u32)info <= 0x1f && (ClimbTypes[info][0] & 0x40450)) ||
         (*(i8 *)(obj + 0x219) >= 0 && *(i8 *)(obj + 0x219) < 0x20 &&
          (ClimbTypes[*(i8 *)(obj + 0x219)][0] & 0x40450))) &&
        *(f32 *)(obj + 0x22c) < 5.0f) {
      nuvec_s v;
      NuMemCpy(&v, obj + 0x80, 0xc);
      v.y = 0.0f;
      NuVecNorm(&v, &v);
      NuVecScale(&v, &v, (5.0 - *(f32 *)(obj + 0x22c)) * 0.1f);
      NuVecAdd((nuvec_s *)(obj + 0x80), &v, (nuvec_s *)(obj + 0x80));
      *(f32 *)(obj + 0x84) += 0.6f;
      *(f32 *)(obj + 0x22c) += 1.0f;
      return;
    }
    if (*(f32 *)(obj + 0x22c) == 5.0f) {
      *(f32 *)(obj + 0x22c) += 1.0f;
    }
    f32 m[16];
    nuvec_s mn;
    nuvec_s mx;
    NuSpecialGetBounds(*(char **)(inner + 0xb0) + 0x30, &mn, &mx);
    NuMemCpy(m, obj, 0x40);
    f32 y = *(f32 *)(obj + 0xe0) + mn.y;
    m[13] -= y;
    NuMemCpy(inner, m, 0x40);
    NuMemCpy(obj, m, 0x40);
    KillPart(obj, 0);
    if (g_unk00ad10a4 != 0 || *(f32 *)(obj + 0x22c) > 5.0f) {
      GizmoBlowupBlowup(inner, 0, -1, 0, 0, 0);
      GizmoBlowupAddDefaultExplosionDebris((nuvec_s *)(obj + 0x30));
      GizmoBlowUp_AddEffects((nuvec_s *)(obj + 0x30), (GIZMOBLOWUP_s *)inner, 1,
                             3, 0);
    }
  }
  if (speed >= 4.0f) {
    speed = 1.0f;
  } else {
    speed *= 0.25;
  }
  if (speed > 0.0f) {
    GameCam_Judder(0, speed * 0.3f, qrand() < 0x8000 ? 0 : 2,
                   (nuvec_s *)(obj + 0x30));
  }
}

// Draws the object's special on the object's matrix, its bottom lifted to the
// matrix origin.
// FUNCTION: LEGOBATMAN 0x006433f0
i32 FUN_006433f0(char *obj) {
  f32 m[16];
  nuvec_s mn;
  nuvec_s mx;
  char *special = *(char **)(*(char **)(obj + 0x228) + 0xb0) + 0x30;
  NuSpecialGetBounds(special, &mn, &mx);
  NuMemCpy(m, obj, 0x40);
  f32 y = *(f32 *)(obj + 0xe0) + mn.y;
  m[13] -= y;
  NuSpecialDrawAt((nuhspecial_s *)special, (numtx_s *)m);
  return 0;
}

void FUN_005d9840(char *a, char *b, i32 c, i32 d, i32 e);
i32 GizmoBlowupBlowup(void *blowup, i32 effects, i32 hit_type, i32 a, void *b,
                      i32 c);
void GizmoBlowupAddDefaultExplosionDebris(nuvec_s *position);

// FUNCTION: LEGOBATMAN 0x00643460
void FUN_00643460(char *obj) {
  char *inner = *(char **)(obj + 0x228);
  i32 layer = -1;
  i32 info = 0;
  char *pos;
  NewTerrPlatformsOff();
  if (GameShadow(0, (nuvec_s *)(pos = obj + 0x30), g_unk009ca98c, -1) !=
      2000000.0) {
    info = ShadowInfo();
    layer = EShadowInfo();
  }
  if ((*(u32 *)(obj + 0x148) & 0x10) ||
      ((u32)info <= 0x1f && (ClimbTypes[info][0] & 0x1001)) || layer == 3 ||
      layer == 6) {
    *(f32 *)(inner + 0xdc) = g_unk00850fac;
    *(u32 *)(inner + 0xa0) |= 0x800000;
    FUN_00642e40(0, inner, inner + 0x40, *(u16 *)(obj + 0x13e), 0);
    GizmoBlowupBlowup(inner, 0, -1, 0, 0, 0);
    FUN_005d9840(pos, inner, 1, 3, 0);
    GizmoBlowupAddDefaultExplosionDebris((nuvec_s *)pos);
    return;
  }
  if (g_unk00ad10a4 == 0 && !(*(u8 *)(inner + 0xa8) & 4) &&
      !(*(u32 *)(inner + 0xa0) & 0x40000000)) {
    FUN_00642e40((f32 *)pos, inner, pos, *(u16 *)(obj + 0x13e), 0);
    return;
  }
  FUN_00642e40((f32 *)pos, inner, pos, *(u16 *)(obj + 0x13e), 0);
  if ((*(u32 *)(obj + 0x148) & 0x8000) || g_unk00ad10a4 != 0) {
    FUN_005d9840(pos, inner, 0, 0xf, 0);
  }
}

extern f32 g_unk00852224;
extern double g_unk00850ff8;
extern f32 EShadY;
extern u32 ClimbTypes[][7];
void KillPart(void *part, i32 reason);
void PushAway(nuvec_s *pos, f32 a, i32 b, i32 c, i32 d, i32 e, i32 f, f32 g,
              i32 h);

// FUNCTION: LEGOBATMAN 0x006435c0
void FUN_006435c0(char *obj) {
  f32 shady = g_unk00852224;
  NewTerrPlatformsOff();
  nuvec_s *pos = (nuvec_s *)(obj + 0x30);
  f32 ground = GameShadow(0, pos, g_unk009ca98c, -1);
  if (ground != 2000000.0) {
    shady = EShadY;
    if (shady != 2000000.0) {
      i32 layer = EShadowInfo();
      u32 flags;
      if ((u32)layer <= 0x10 && !((flags = *(u32 *)(obj + 0x148)) & 0x8000) &&
          *(f32 *)(obj + 0x34) < shady) {
        u32 ct = *(volatile u32 *)&ClimbTypes[layer][0];
        if ((ct & 9) != 0 || layer == 9) {
          *(u32 *)(obj + 0x148) = flags | 0x8000;
        }
      }
    }
  }
  PushAway(pos, *(f32 *)(obj + 0xe0) * g_unk00850ff8, 0, 0, 0, 0, 0,
           g_unk00851400, 5);
  if (*(f32 *)(obj + 0xfc) >= 6.0f) {
    char *inner = *(char **)(obj + 0x228);
    if (ground != 2000000.0 && shady == 2000000.0) {
      *(f32 *)(obj + 0x34) = ground + *(f32 *)(obj + 0xe0);
    }
    KillPart(obj, 0);
    if (inner) {
      GizmoBlowupBlowup(inner, 0, -1, 0, 0, 0);
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00966754
extern u16 g_unk00966754;
// GLOBAL: LEGOBATMAN 0x00966758
extern u16 g_unk00966758;
// GLOBAL: LEGOBATMAN 0x008510a8
extern double g_unk008510a8;
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, void *m);
void NuMtxSetRotationX(void *m, i32 a);
void NuMtxSetRotationZ(void *m, i32 a);
void NuMtxRotateY(void *m, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// GLOBAL: LEGOBATMAN 0x009604fc
extern i32 g_unk009604fc;
// GLOBAL: LEGOBATMAN 0x0096671c
extern i32 g_unk0096671c;
// GLOBAL: LEGOBATMAN 0x00ab3648
extern i32 g_unk00ab3648;
// GLOBAL: LEGOBATMAN 0x00ab364c
extern char *g_unk00ab364c;
void QuatInterpolateRotationMatrix(void *result, void *first, void *second,
                                   f32 t);
void NewRumble(void *pad, f32 strength, i32 a);

// FUNCTION: LEGOBATMAN 0x00643720
i32 SuperCarry_BlowUp(i32 key, i32 arg) {
  u32 sv[3];
  Unk642e40Mtx A;
  Unk642e40Mtx B;
  Unk642e40Mtx C;
  char *p;
  char *b;
  i32 i;
  i32 idx;
  f32 *fa = (f32 *)A.w;
  f32 *fb = (f32 *)B.w;
  f32 *fc = (f32 *)C.w;
  if (key == 0) {
    return 0;
  }
  for (i = 0; i < g_unk00ab3648; i++) {
    b = g_unk00ab364c + i * 0x1648;
    p = b + 0x9bc;
    if (!(*(i8 *)(p + 0x1f) == g_unk009604fc && *(i32 *)p == key)) {
      continue;
    }
    idx = *(i8 *)(*(char **)(*(char **)(b + 0x54) + 0x24) + 0x208);
    if (idx != -1 && *(i32 *)(*(char **)(b + 0x50) + idx * 4 + 0x14) != 0) {
      if (g_unk0096671c != 0) {
        if (g_unk00966720 != 0) {
          NuMtxSetRotationY(&A, *(u16 *)(b + 0x9ca));
        } else {
          A = g_unk009696f0;
          A.w[0] = *(u32 *)(b + 0x94c);
          A.w[1] = *(u32 *)(b + 0x950);
          A.w[2] = *(u32 *)(b + 0x954);
          A.w[4] = *(u32 *)(b + 0x958);
          A.w[5] = *(u32 *)(b + 0x95c);
          A.w[6] = *(u32 *)(b + 0x960);
          A.w[8] = *(u32 *)(b + 0x964);
          A.w[9] = *(u32 *)(b + 0x968);
          A.w[10] = *(u32 *)(b + 0x96c);
        }
        NuMtxRotateY(&A, *(u16 *)(b + 0x246));
        NuMtxTranslate(&A, (nuvec_s *)(b + idx * 0x40 + 0xbc8));
      } else {
        A = *(Unk642e40Mtx *)(b + idx * 0x40 + 0xb98);
      }
      idx = *(i8 *)(*(char **)(*(char **)(b + 0x54) + 0x24) + 0x209);
      if (idx != -1 && *(i32 *)(*(char **)(b + 0x50) + idx * 4 + 0x14) != 0) {
        sv[0] = A.w[12];
        sv[1] = A.w[13];
        sv[2] = A.w[14];
        if (g_unk0096671c == 0) {
          C = A;
          fc[12] = fc[13] = fc[14] = 0.0f;
          B = *(Unk642e40Mtx *)(b + idx * 0x40 + 0xb98);
          fb[12] = fb[13] = fb[14] = 0.0f;
          QuatInterpolateRotationMatrix(&A, &C, &B, 0.5f);
        }
        fa[12] = (*(f32 *)(b + idx * 0x40 + 0xbc8) + *(f32 *)&sv[0]) * 0.5;
        fa[13] = (*(f32 *)(b + idx * 0x40 + 0xbcc) + *(f32 *)&sv[1]) * 0.5;
        fa[14] = (*(f32 *)(b + idx * 0x40 + 0xbd0) + *(f32 *)&sv[2]) * 0.5;
      }
    } else {
      if (g_unk00966720 != 0) {
        NuMtxSetRotationY(&A, *(u16 *)(b + 0x9ca));
      } else {
        A = g_unk009696f0;
        A.w[0] = *(u32 *)(b + 0x94c);
        A.w[1] = *(u32 *)(b + 0x950);
        A.w[2] = *(u32 *)(b + 0x954);
        A.w[4] = *(u32 *)(b + 0x958);
        A.w[5] = *(u32 *)(b + 0x95c);
        A.w[6] = *(u32 *)(b + 0x960);
        A.w[8] = *(u32 *)(b + 0x964);
        A.w[9] = *(u32 *)(b + 0x968);
        A.w[10] = *(u32 *)(b + 0x96c);
      }
      NuMtxRotateY(&A, *(u16 *)(b + 0x246));
      NuMtxTranslate(&A, (nuvec_s *)(b + 0x80));
    }
    FUN_00642b70(b);
    *(u32 *)(b + 0x130c) |= 0x2000000;
    *(u8 *)(b + 0x9db) = 0xff;
    NewRumble(**(void ***)(b + 0x112c), 0.6f, 0);
    FUN_005d9840((char *)&A.w[12], *(char **)(b + 0x9bc), 0, arg, 0);
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00643aa0
void FUN_00643aa0(char *obj, void *m, nuvec_s *out) {
  nuvec_s v;
  nuvec_s mn;
  nuvec_s mx;
  nuvec_s d;
  NuVecRotateY(out, (nuvec_s *)(obj + 0x94c), *(u16 *)(obj + 0x246));
  NuSpecialGetBounds((char *)*(char **)(*(char **)(obj + 0x9bc) + 0xb0) + 0x30,
                     &mn, &mx);
  NuVecSub(&d, &mx, &mn);
  i32 deg;
  if ((d.x + d.z) * g_unk008510a8 > d.y) {
    deg = g_unk00966754;
  } else {
    deg = g_unk00966758;
  }
  NuVecScale(&d, &d, 0.5f);
  u16 s9ca = *(u16 *)(obj + 0x9ca);
  mn.x = -d.x;
  mn.y = -d.y;
  mn.z = -d.z;
  mx.x = d.x;
  mx.y = d.y;
  mx.z = d.z;
  if (s9ca == 0) {
    NuMtxSetRotationX(m, ((i16)deg * -0x10000) / 0x168);
    NuVecMtxTransform(&v, &mx, m);
    NuVecSub(&v, &v, &mx);
    NuVecRotateY(&v, &v, *(u16 *)(obj + 0x246));
    NuVecAdd(out, out, &v);
  } else if (s9ca == 0x4000) {
    NuMtxSetRotationZ(m, ((i16)deg * -0x10000) / 0x168);
    mn.y = mx.y;
    NuVecMtxTransform(&v, &mn, m);
    NuVecSub(&v, &v, &mn);
    NuVecRotateY(&v, &v, *(u16 *)(obj + 0x246) - 0xc000);
    NuVecAdd(out, out, &v);
  } else if (s9ca == 0x8000) {
    NuMtxSetRotationX(m, ((i16)deg * 0x10000) / 0x168);
    mn.y = mx.y;
    NuVecMtxTransform(&v, &mn, m);
    NuVecSub(&v, &v, &mn);
    NuVecRotateY(&v, &v, *(u16 *)(obj + 0x246) - 0x8000);
    NuVecAdd(out, out, &v);
  } else {
    NuMtxSetRotationZ(m, ((i16)deg * 0x10000) / 0x168);
    NuVecMtxTransform(&v, &mx, m);
    NuVecSub(&v, &v, &mx);
    NuVecRotateY(&v, &v, *(u16 *)(obj + 0x246) - 0x4000);
    NuVecAdd(out, out, &v);
  }
  NuMtxRotateY(m, s9ca);
}

// FUNCTION: LEGOBATMAN 0x00643d10
void FUN_00643d10(char *obj, f32 *out, f32 offset) {
  char *p = *(char **)(*(char **)(obj + 0x54) + 0x24);
  i32 a = *(signed char *)(p + 0x208);
  if (a != -1 && *(i32 *)(*(char **)(obj + 0x50) + a * 4 + 0x14) != 0) {
    u32 *s = (u32 *)(obj + 0xbc8 + (a << 6));
    ((u32 *)out)[0] = s[0];
    ((u32 *)out)[1] = s[1];
    ((u32 *)out)[2] = s[2];
    i32 b = *(signed char *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x209);
    if (b != -1 && *(i32 *)(*(char **)(obj + 0x50) + b * 4 + 0x14) != 0) {
      char *t = obj + (b << 6);
      out[0] = (*(f32 *)(t + 0xbc8) - out[0]) * 0.5 + out[0];
      out[1] = (*(f32 *)(t + 0xbcc) - out[1]) * 0.5 + out[1];
      out[2] = (*(f32 *)(t + 0xbd0) - out[2]) * 0.5 + out[2];
    }
  } else {
    ((u32 *)out)[0] = *(u32 *)(obj + 0x80);
    ((u32 *)out)[1] = *(u32 *)(obj + 0x84);
    ((u32 *)out)[2] = *(u32 *)(obj + 0x88);
  }
  if (offset != 0.0f) {
    out[0] = NuSinApprox(*(u16 *)(obj + 0x246)) * offset + out[0];
    out[2] = NuSinApprox(*(u16 *)(obj + 0x246) + 0x4000) * offset + out[2];
  }
}

struct nuvec_s;
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// FUNCTION: LEGOBATMAN 0x00643e20
void FUN_00643e20(char *obj, f32 *out, f32 *add) {
  f32 v[3];
  ((u32 *)out)[0] = *(u32 *)(obj + 0x80);
  ((u32 *)out)[1] = *(u32 *)(obj + 0x84);
  ((u32 *)out)[2] = *(u32 *)(obj + 0x88);
  FUN_00643d10(obj, out, 0.0f);
  if (g_unk00966720 != 0) {
    if (add != 0) {
      NuVecRotateY((nuvec_s *)v, (nuvec_s *)(obj + 0x958),
                   *(u16 *)(obj + 0x246));
      NuVecAdd((nuvec_s *)add, (nuvec_s *)out, (nuvec_s *)v);
    }
    NuVecRotateY((nuvec_s *)v, (nuvec_s *)(obj + 0x94c), *(u16 *)(obj + 0x246));
    NuVecAdd((nuvec_s *)out, (nuvec_s *)out, (nuvec_s *)v);
  }
}

struct GameObject_s;
struct PART_s;
struct ADDPART_s {
  u32 w[0x36];
};
// GLOBAL: LEGOBATMAN 0x0095e070
extern ADDPART_s Default_ADDPART;
// GLOBAL: LEGOBATMAN 0x00960e10
extern i32 g_unk00960e10;
// GLOBAL: LEGOBATMAN 0x00966704
extern f32 g_unk00966704;
// GLOBAL: LEGOBATMAN 0x00966708
extern f32 g_unk00966708;
// GLOBAL: LEGOBATMAN 0x0096670c
extern f32 g_unk0096670c;
// GLOBAL: LEGOBATMAN 0x00966710
extern f32 g_unk00966710;
// GLOBAL: LEGOBATMAN 0x00966714
extern f32 g_unk00966714;
// GLOBAL: LEGOBATMAN 0x00966718
extern f32 g_unk00966718;
// GLOBAL: LEGOBATMAN 0x00851338
extern double g_unk00851338;
// GLOBAL: LEGOBATMAN 0x008510a8
extern double g_unk008510a8;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
void NuMtxMulR(void *m, void *m0, void *m1);
PART_s *AddPart(ADDPART_s *part);
i32 ObjHitObj_Flags(GameObject_s *object);
i32 FUN_006433f0(char *obj);

// Throws a part (hat/shield style) from the object, placing it on the matrix
// of the object's first or second attach node and aiming it by mode.
// STUB: LEGOBATMAN 0x00643ec0
void FUN_00643ec0(char *obj, i32 mode) {
  Unk642e40Mtx A;
  Unk642e40Mtx B;
  Unk642e40Mtx C;
  f32 *fa = (f32 *)A.w;
  f32 *fb = (f32 *)B.w;
  f32 *fc = (f32 *)C.w;
  nuvec_s w;
  nuvec_s v;
  nuvec_s vel;
  u32 p[3];
  f32 h;
  f32 speed;
  i32 idx;
  Unk00ad1080 *e = SuperCarry_FindCoopCarryByObj(obj);
  if (e != 0 && *((u8 *)e + 1) != 0) {
    return;
  }
  if ((*(u8 *)(obj + 0x1fc) & 0x80) && mode == 0) {
    Hint_SetComplete(g_unk00960e10);
  }
  *(u32 *)(obj + 0x9e4) |= 0x20000000;
  idx = *(i8 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x208);
  if (mode == 2) {
    Unk642e40Mtx R;
    FUN_00643aa0(obj, &A, &v);
    FUN_00643d10(obj, (f32 *)&w, 0.0f);
    NuVecAdd(&w, &w, &v);
    NuMtxSetRotationY(&R, *(u16 *)(obj + 0x9ca) + *(u16 *)(obj + 0x246));
    A = R;
    fa[12] = w.x;
    fa[13] = w.y;
    fa[14] = w.z;
  } else {
    if (idx != -1 && *(i32 *)(*(char **)(obj + 0x50) + idx * 4 + 0x14) != 0) {
      if (g_unk0096671c != 0) {
        if (g_unk00966720 != 0) {
          NuMtxSetRotationY(&A, *(u16 *)(obj + 0x9ca));
        } else {
          A = g_unk009696f0;
          A.w[0] = *(u32 *)(obj + 0x94c);
          A.w[1] = *(u32 *)(obj + 0x950);
          A.w[2] = *(u32 *)(obj + 0x954);
          A.w[4] = *(u32 *)(obj + 0x958);
          A.w[5] = *(u32 *)(obj + 0x95c);
          A.w[6] = *(u32 *)(obj + 0x960);
          A.w[8] = *(u32 *)(obj + 0x964);
          A.w[9] = *(u32 *)(obj + 0x968);
          A.w[10] = *(u32 *)(obj + 0x96c);
        }
        NuMtxRotateY(&A, *(u16 *)(obj + 0x246));
        NuMtxTranslate(&A, (nuvec_s *)(obj + idx * 0x40 + 0xbc8));
      } else {
        A = *(Unk642e40Mtx *)(obj + idx * 0x40 + 0xb98);
      }
      idx = *(i8 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x209);
      if (idx != -1 && *(i32 *)(*(char **)(obj + 0x50) + idx * 4 + 0x14) != 0) {
        p[0] = A.w[12];
        p[1] = A.w[13];
        p[2] = A.w[14];
        if (g_unk0096671c == 0) {
          C = A;
          fc[12] = fc[13] = fc[14] = 0.0f;
          B = *(Unk642e40Mtx *)(obj + idx * 0x40 + 0xb98);
          fb[12] = fb[13] = fb[14] = 0.0f;
          QuatInterpolateRotationMatrix(&A, &C, &B, 0.5f);
        }
        fa[12] = (*(f32 *)(obj + idx * 0x40 + 0xbc8) + *(f32 *)&p[0]) * 0.5;
        fa[13] = (*(f32 *)(obj + idx * 0x40 + 0xbcc) + *(f32 *)&p[1]) * 0.5;
        fa[14] = (*(f32 *)(obj + idx * 0x40 + 0xbd0) + *(f32 *)&p[2]) * 0.5;
      }
    } else {
      if (g_unk00966720 != 0) {
        NuMtxSetRotationY(&A, *(u16 *)(obj + 0x9ca));
      } else {
        A = g_unk009696f0;
        A.w[0] = *(u32 *)(obj + 0x94c);
        A.w[1] = *(u32 *)(obj + 0x950);
        A.w[2] = *(u32 *)(obj + 0x954);
        A.w[4] = *(u32 *)(obj + 0x958);
        A.w[5] = *(u32 *)(obj + 0x95c);
        A.w[6] = *(u32 *)(obj + 0x960);
        A.w[8] = *(u32 *)(obj + 0x964);
        A.w[9] = *(u32 *)(obj + 0x968);
        A.w[10] = *(u32 *)(obj + 0x96c);
      }
      NuMtxRotateY(&A, *(u16 *)(obj + 0x246));
      NuMtxTranslate(&A, (nuvec_s *)(obj + 0x80));
    }
    if (g_unk0096671c == 0) {
      u32 tx = A.w[12], ty = A.w[13], tz = A.w[14];
      B.w[0] = *(u32 *)(obj + 0x94c);
      B.w[1] = *(u32 *)(obj + 0x950);
      B.w[2] = *(u32 *)(obj + 0x954);
      B.w[4] = *(u32 *)(obj + 0x958);
      B.w[5] = *(u32 *)(obj + 0x95c);
      B.w[6] = *(u32 *)(obj + 0x960);
      B.w[8] = *(u32 *)(obj + 0x964);
      B.w[9] = *(u32 *)(obj + 0x968);
      B.w[10] = *(u32 *)(obj + 0x96c);
      NuMtxMulR(&A, &B, &A);
      A.w[12] = tx;
      A.w[13] = ty;
      A.w[14] = tz;
    } else if (g_unk00966720 != 0) {
      NuVecRotateY(&v, (nuvec_s *)(obj + 0x94c), *(u16 *)(obj + 0x246));
      NuMtxTranslate(&A, &v);
    }
  }
  h = GameShadow(0, (nuvec_s *)&fa[12], 1.0f, -1);
  if (h != g_unk00851338) {
    if (fa[13] < h) {
      fa[13] = h + g_unk008510a8;
    }
  }
  ADDPART_s part = Default_ADDPART;
  part.w[0] = (u32)&A;
  if (mode == 0) {
    *(u32 *)(*(char **)(obj + 0x9bc) + 0xa0) |= 0x40000000;
    speed = g_unk00966704;
  } else if (mode == 1) {
    speed = g_unk0096670c;
  } else {
    speed = g_unk00966710;
  }
  vel.x = NuSinApprox(*(u16 *)(obj + 0x58)) * speed;
  vel.z = NuSinApprox(*(u16 *)(obj + 0x58) + 0x4000) * speed;
  if (mode == 3) {
    vel.y = g_unk00966714;
  } else {
    vel.y = g_unk00966708;
  }
  part.w[2] = (u32)&vel;
  {
    char *g = *(char **)(obj + 0x9bc);
    part.w[0x24 / 4] = *(i32 *)(g + 0xb0) + 0x30;
    *(f32 *)&part.w[0x18 / 4] = *(f32 *)(g + 0xb4);
    part.w[0x2c / 4] = 0x8011;
    *(f32 *)&part.w[0x14 / 4] = *(f32 *)&part.w[0x18 / 4];
    if (g_unk00ad10a4 != 0 || (*(u8 *)(g + 0xa8) & 4)) {
      part.w[0x2c / 4] = 0x8111;
    }
  }
  *(f32 *)&part.w[0x9c / 4] = FRAMETIME;
  part.w[0xa8 / 4] = (u32)(obj + 0x530);
  *(f32 *)&part.w[0x1c / 4] = g_unk00966718;
  part.w[0xc / 4] = (u32)obj;
  *(f32 *)&part.w[0x20 / 4] = 0.5f;
  part.w[0x4c / 4] = (u32)&FUN_006435c0;
  part.w[0x3c / 4] = (u32)&FUN_006430b0;
  part.w[0x44 / 4] = (u32)&FUN_00643460;
  part.w[0x58 / 4] = (u32)&FUN_006433f0;
  PART_s *ps = AddPart(&part);
  if (ps != 0) {
    *(i32 *)((char *)ps + 0x228) = ObjHitObj_Flags((GameObject_s *)obj);
    *(u32 *)((char *)ps + 0x228) = *(u32 *)(obj + 0x9bc);
    *(u16 *)((char *)ps + 0x13e) = *(u16 *)(obj + 0x9ca) + *(u16 *)(obj + 0x5a);
  }
  GameAudio_PlaySfx(0x91, obj + 0x80, 0, 0);
}

// FUNCTION: LEGOBATMAN 0x00644560
i32 FUN_00644560(char *obj, i32 flag) {
  if (g_unk00ad10a0 != 0 && g_unk00ad10a0(obj) != 0 &&
      (*(u8 *)(obj + 0x1fc + 0) & 0x80)) {
    if (flag == 0 || (*(u8 *)(obj + 0x24d) != 0 && ObjLandReady(obj) != 0)) {
      return 1;
    }
  }
  return 0;
}
