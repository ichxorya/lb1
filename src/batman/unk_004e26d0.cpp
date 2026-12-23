// batman/unk_004e26d0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x004e26d0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004e2790
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004e27b0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004e26d0(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// GLOBAL: LEGOBATMAN 0x009ccafc
extern char g_Unk_009ccafc_bytes[2];

// FUNCTION: LEGOBATMAN 0x004e27f0
void Unk_Shift_004e27f0(void) {
  g_Unk_009ccafc_bytes[0] = g_Unk_009ccafc_bytes[1];
  g_Unk_009ccafc_bytes[1] = 0;
}

#ifndef NULL
#define NULL 0
#endif
struct CHEAT_s;
i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk009370a0;
struct nuvec_s;
struct WORLDINFO_s;
struct GameObject_s;
i32 ObjHitObj_Flags(GameObject_s *object);
u8 *FUN_00402496(void *a, i32 b, f32 c);
void AddFiniteShotDebrisEffect(i32 *handle, i32 effect, nuvec_s *position,
                               i32 count);
i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count);
void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32 b);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

// FUNCTION: LEGOBATMAN 0x004e2810
void FUN_004e2810(u8 *desc, u8 *target, u8 *owner) {
  if (desc != NULL && target != NULL) {
    i32 i;
    for (i = 0; i < 3; i++) {
      u16 e = *(u16 *)(desc + 0x10c + i * 2);
      i32 handle = -1;
      if (e != 0xffff) {
        AddFiniteShotDebrisEffect(&handle, (i16)e, (nuvec_s *)(target + 0x30),
                                  1);
      }
      e = *(u16 *)(desc + 0x112 + i * 2);
      if (e != 0xffff) {
        AddFiniteShotPART((i16)e, (nuvec_s *)(target + 0x30), 1);
      }
    }
    u16 s = *(u16 *)(desc + 0xec);
    if (s != 0xffff) {
      GameAudio_PlaySfxById((i16)s, (nuvec_s *)(target + 0x30), 0, 0);
      return;
    }
    u64 fl = *(u64 *)(desc + 0x30);
    if ((fl & 0x100) == 0) {
      GameAudio_PlaySfx(0x51, (nuvec_s *)(target + 0x30), 0, 0);
      return;
    }
    if ((fl & 0x1000) != 0) {
      i32 flags = 0;
      if (*(u16 *)(desc + 0xc8) == 0x55) {
        if (owner != NULL) {
          flags = 0x200;
          if ((owner[0x1fc] & 0x80) && Cheat_IsOn(&g_unk009370a0))
            flags = 0x1200;
        } else
          flags = 0x200;
      }
      if (owner != NULL)
        flags |= ObjHitObj_Flags((GameObject_s *)owner);
      u8 *r = FUN_00402496(target + 0x30, flags, 0.5f);
      if (r != NULL && owner != NULL) {
        u8 c = owner[0x24c];
        if (c == 0 || c == 1)
          r[0x33] = c;
      }
    }
  }
}

struct Unk5f2880Set;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
f32 NuFmin(f32 a, f32 b);
i32 FUN_0073c990(f32 v);
void Unk_005f2880(Unk5f2880Set *set, f32 *pos, f32 r, u32 color);
u32 FUN_005f2a60(int idx);
void FUN_00636f40(f32 *pos, f32 r);
// GLOBAL: LEGOBATMAN 0x00851120
extern f32 g_unk00851120;
// GLOBAL: LEGOBATMAN 0x00851018
extern f64 g_unk00851018;
// GLOBAL: LEGOBATMAN 0x00851418
extern f64 g_unk00851418;
// GLOBAL: LEGOBATMAN 0x00851590
extern f64 g_unk00851590;
// GLOBAL: LEGOBATMAN 0x00ab364c
extern char *g_unk00ab364c;

struct numtx_s {
  f32 m[16];
};
// GLOBAL: LEGOBATMAN 0x00851ae8
extern f64 g_unk00851ae8;
// GLOBAL: LEGOBATMAN 0x00960894
extern char *g_unk00960894;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x009439c4
extern i32 g_unk009439c4;
// GLOBAL: LEGOBATMAN 0x009439c8
extern i32 g_unk009439c8;
// GLOBAL: LEGOBATMAN 0x009439cc
extern i32 g_unk009439cc;
// GLOBAL: LEGOBATMAN 0x009439d0
extern i32 g_unk009439d0;
// GLOBAL: LEGOBATMAN 0x009439d4
extern f32 g_unk009439d4;
// GLOBAL: LEGOBATMAN 0x00963230
extern i32 g_unk00963230;
void NuMtxPreTranslate(numtx_s *m, nuvec_s *t);
__int64 PlayerItems_GetField64(char *p);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
void AddVariableShotDebrisEffectTimed5(i32 effect, nuvec_s *position,
                                       nuvec_s *momentum, nuvec_s *delta,
                                       i32 count, f32 duration, void *emitter,
                                       void *particle, u16 priority, i8 flags);
extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *pos,
                                                  i32 count, f32 time, i32 a,
                                                  i32 b, i32 c);
void AddVariableShotDebrisEffect(i32 effect, nuvec_s *position, i32 count,
                                 i16 z_rotation, i16 y_rotation);

#define DEBRIS_FX(off)                                                         \
  (*(i32 *)(*(char **)(*(char **)(g_unk00960894 + 0x138) + 8) + (off)))

struct AiAlertObj;
struct GIZMOBLOWUP_s;
void AiSetAlert(AiAlertObj *obj, nuvec_s *pos, int flag);
GIZMOBLOWUP_s *GizmoBlowUp_FindFromPlatID(WORLDINFO_s *world, i32 platform_id);
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type,
                      i32 damage, GameObject_s *object, i32 hit_context);
void PlayerItem_ReleaseBlowup(u32 *id, u32 flag);

struct Unk_004e29d0_Info {
  u8 pad0[0x30];
  u64 flags; // 0x30
};
struct Unk_004e29d0_Obj {
  u8 pad0[0x30];
  u8 pos[0xd4 - 0x30]; // 0x30
  AiAlertObj *alert;   // 0xd4
  u8 padd8[0x148 - 0xd8];
  u32 f148; // 0x148
  u8 pad14c[0x210 - 0x14c];
  i32 platform_id; // 0x210
  u8 pad214[0x21a - 0x214];
  u8 f21a; // 0x21a
  u8 pad21b[0x230 - 0x21b];
  u32 item_blowup[5];      // 0x230
  Unk_004e29d0_Info *info; // 0x244
};
struct Unk_004e29d0_Type {
  u8 pad0[0x7c];
  u32 flags; // 0x7c
};
struct Unk_004e29d0_Blowup {
  u8 pad0[0xa4];
  u32 flags; // 0xa4
  u8 pada8[0xb0 - 0xa8];
  Unk_004e29d0_Type *type; // 0xb0
};

// GLOBAL: LEGOBATMAN 0x009c5a00
extern i32 g_unk009c5a00;
// GLOBAL: LEGOBATMAN 0x00aca004
extern void (*g_unk00aca004)(Unk_004e29d0_Info *, Unk_004e29d0_Obj *,
                             AiAlertObj *);

// FUNCTION: LEGOBATMAN 0x004e29d0
void FUN_004e29d0(Unk_004e29d0_Obj *obj) {
  if (obj == NULL) {
    return;
  }
  Unk_004e29d0_Info *info = obj->info;
  AiAlertObj *alert = obj->alert;
  if ((obj->f21a & 8) != 0) {
    if (alert != NULL) {
      AiSetAlert(alert, (nuvec_s *)obj->pos, 0);
    }
    if (info != NULL) {
      if (obj->platform_id != -1) {
        Unk_004e29d0_Blowup *blowup =
            (Unk_004e29d0_Blowup *)GizmoBlowUp_FindFromPlatID(
                (WORLDINFO_s *)g_unk00960894, obj->platform_id);
        if (blowup != NULL) {
          i32 blowable = (g_unk009c5a00 != 0 && (blowup->flags & 0x42)) ||
                         (g_unk009c5a00 == 0 && (blowup->flags & 2));
          if ((blowable && (info->flags & 0x800000)) ||
              (!(g_unk009c5a00 != 0 && (blowup->flags & 0x42)) &&
               (blowup->type->flags & 0x8080) && (info->flags & 2))) {
            GizmoBlowupBlowup((GIZMOBLOWUP_s *)blowup, 1, -1, 0, NULL, 0);
          }
        }
      }
      if (g_unk00aca004 != NULL) {
        g_unk00aca004(info, obj, alert);
      }
    }
  }
  PlayerItem_ReleaseBlowup(obj->item_blowup, 1);
  obj->f148 &= ~1;
}

// FUNCTION: LEGOBATMAN 0x004e2b10
void FUN_004e2b10(char *owner, numtx_s *src, char *hit, f32 scale) {
  numtx_s m;
  if (hit == NULL || src == NULL) {
    return;
  }
  u64 fl = *(u64 *)(hit + 0x30);
  if ((fl & 0x80) != 0) {
    if (!(scale > 0.0f)) {
      return;
    }
    m = *src;
    NuMtxPreTranslate(&m, (nuvec_s *)(hit + 0x44));
    if (owner != NULL) {
      if ((PlayerItems_GetField64(owner) & 0x80) != 0) {
        AddVariableShotDebrisEffectTimed5(
            DEBRIS_FX(0x668), (nuvec_s *)&m.m[12], (nuvec_s *)(owner + 0x68),
            NULL, g_unk009439c4, FRAMETIME, NULL, NULL, 0, 0);
        AddVariableShotDebrisEffectTimed5(
            DEBRIS_FX(0x67c), (nuvec_s *)&m.m[12], (nuvec_s *)(owner + 0x68),
            NULL, g_unk009439c8, FRAMETIME, NULL, NULL, 0, 0);
      }
    } else {
      AddVariableShotDebrisEffectTimed1(DEBRIS_FX(0x668), (nuvec_s *)&m.m[12],
                                        g_unk009439c4, FRAMETIME, 0, 0, 0);
      AddVariableShotDebrisEffectTimed1(DEBRIS_FX(0x67c), (nuvec_s *)&m.m[12],
                                        g_unk009439c8, FRAMETIME, 0, 0, 0);
    }
    AddVariableShotDebrisEffectTimed1(DEBRIS_FX(0x690), (nuvec_s *)&m.m[12],
                                      g_unk009439cc, FRAMETIME, 0, 0, 0);
    return;
  }
  u16 type = *(u16 *)(hit + 0xc8);
  if (type == 0x57) {
    if (!(scale > 0.0f) || !(scale < g_unk00851ae8)) {
      return;
    }
    m = *src;
    NuMtxPreTranslate(&m, (nuvec_s *)(hit + 0x44));
    if (owner != NULL) {
      if (scale > 2.0f) {
        AddVariableShotDebrisEffectTimed5(
            DEBRIS_FX(0x668), (nuvec_s *)&m.m[12], (nuvec_s *)(owner + 0x68),
            NULL, g_unk009439c4, FRAMETIME, NULL, NULL, 0, 0);
        AddVariableShotDebrisEffectTimed5(
            DEBRIS_FX(0x67c), (nuvec_s *)&m.m[12], (nuvec_s *)(owner + 0x68),
            NULL, g_unk009439c8, FRAMETIME, NULL, NULL, 0, 0);
      } else {
        AddVariableShotDebrisEffectTimed1(DEBRIS_FX(0x690), (nuvec_s *)&m.m[12],
                                          g_unk009439cc, FRAMETIME, 0, 0, 0);
      }
    } else {
      if (scale > 2.0f) {
        AddVariableShotDebrisEffectTimed1(DEBRIS_FX(0x668), (nuvec_s *)&m.m[12],
                                          g_unk009439c4, FRAMETIME, 0, 0, 0);
        AddVariableShotDebrisEffectTimed1(DEBRIS_FX(0x67c), (nuvec_s *)&m.m[12],
                                          g_unk009439c8, FRAMETIME, 0, 0, 0);
      } else {
        AddVariableShotDebrisEffectTimed1(DEBRIS_FX(0x690), (nuvec_s *)&m.m[12],
                                          g_unk009439cc, FRAMETIME, 0, 0, 0);
      }
    }
    return;
  }
  if (g_unk00963230 != -1 && (i16)type == g_unk00963230) {
    m = *src;
    NuMtxPreTranslate(&m, (nuvec_s *)(hit + 0x44));
    if (g_unk009439d0 == 0) {
      return;
    }
    AddVariableShotDebrisEffectTimed1(DEBRIS_FX(0x5a0), (nuvec_s *)&m.m[12],
                                      g_unk009439d0, FRAMETIME, 0, 0, 0);
    return;
  }
  if ((fl & 0x4000000000ULL) == 0) {
    return;
  }
  if (*(i16 *)(hit + 0x10c) == -1) {
    return;
  }
  i32 n = ParticlesPerSecond(g_unk009439d4, FRAMETIME);
  m = *src;
  NuMtxPreTranslate(&m, (nuvec_s *)(hit + 0x44));
  AddVariableShotDebrisEffect(*(i16 *)(hit + 0x10c), (nuvec_s *)&m.m[12], n, 0,
                              0);
}

// FUNCTION: LEGOBATMAN 0x004e3060
void FUN_004e3060(char *actor, char *state, char *src, char *desc, f32 amount,
                  char *limit, u32 index) {
  char *world = (char *)WorldInfo_CurrentlyActive();
  if (desc == NULL) {
    return;
  }
  if (src != NULL && *(i16 *)(desc + 0xee) != -1 &&
      (amount > 0.0f || *(f32 *)(desc + 0x40) == 0.0f)) {
    GameAudio_PlaySfxById(*(i16 *)(desc + 0xee), (nuvec_s *)(src + 0x30), 0, 0);
  }
  u64 fl = *(u64 *)(desc + 0x30);
  if ((fl & 0x2000000) != 0) {
    g_Unk_009ccafc_bytes[1]++;
    return;
  }
  if ((fl & 0x80) == 0) {
    return;
  }
  f32 t = limit != NULL && *(f32 *)(limit + 0x100) > 0.0f
              ? NuFmin(*(f32 *)(limit + 0x100), amount)
              : amount;
  amount = t;
  f32 scale;
  if (g_unk00851120 > amount) {
    scale = NuSinApprox(
        (i32)(amount * g_unk00851018 * g_unk00851418 + g_unk00851590) + 0x4000);
  } else {
    scale = 1.0f;
  }
  if (actor != NULL && state != NULL) {
    u8 sf = *(u8 *)(state + 0x27);
    if ((sf & 4) == 0 && *(char *)(state + 0x26) != 0) {
      i32 slot = *(char *)(*(char **)(*(char **)(actor + 0x54) + 0x24) + 0x208);
      if (slot != -1 &&
          *(i32 *)(*(char **)(actor + 0x50) + 0x14 + slot * 4) != 0) {
        Unk_005f2880(*(Unk5f2880Set **)(world + 0x53a0),
                     (f32 *)(actor + slot * 0x40 + 0xbc8), scale,
                     FUN_005f2a60(((actor - g_unk00ab364c) / 0x1648) % 4));
        return;
      }
      Unk_005f2880(*(Unk5f2880Set **)(world + 0x53a0), (f32 *)(actor + 0x80),
                   scale, FUN_005f2a60(((actor - g_unk00ab364c) / 0x1648) % 4));
      return;
    }
    *(u8 *)(state + 0x27) = sf & 0xfb;
    return;
  }
  if (src != NULL) {
    FUN_00636f40((f32 *)(src + 0x30), 1.0f);
    if (state != NULL && (*(u8 *)(state + 0x27) & 4) != 0) {
      *(u8 *)(state + 0x27) = *(u8 *)(state + 0x27) & 0xfb;
      return;
    }
    Unk_005f2880(*(Unk5f2880Set **)(world + 0x53a0), (f32 *)(src + 0x30), scale,
                 FUN_005f2a60((i32)index % 4));
  }
}

// FUNCTION: LEGOBATMAN 0x004e3370
int Unk_ReturnZero_004e3370() { return 0; }

extern short g_Unk_009ccafc;
// FUNCTION: LEGOBATMAN 0x004e27e0
void Unk_ClearShort_004e27e0(void) { g_Unk_009ccafc = 0; }

// FUNCTION: LEGOBATMAN 0x004e3380
i32 Unk_004e3380(void) { return 0; }
