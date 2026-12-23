// batman/unk_004d5280.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include <stddef.h>
#include <stdlib.h>
struct WORLDINFO_s;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
struct GameObject_s;

// FUNCTION: LEGOBATMAN 0x004d5280
i32 Unk_004d5280(GameObject_s *) {
  WorldInfo_CurrentlyActive();
  return 0;
}

#include "../nu2api/numath/nuvec.h"
struct GameObject_s;
struct DragWorld {
  char pad0[0x130];
  char *area;
};
extern DragWorld *WORLD;
extern f32 FRAMETIME;
extern char *AREA_9ca8e8, *AREA_9ca928, *AREA_9ca900, *AREA_9ca938;
void DropInOutCode(GameObject_s *o);
void ApplyGravity(GameObject_s *o, void *a, f32 b, f32 c, void *d);
i32 KillGameObject(void *obj, i32 a, i32 b);
void Unk_00401438(GameObject_s *o);
f32 Unk_0065c5b0(char *obj);
f32 SeekValF(f32 current, f32 target, f32 rate);
char *FUN_005de890(WORLDINFO_s *w, nuvec_s *pos, f32 r, i32 flags);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

struct ANIMPACKET_s;
struct CHARACTERMODEL_s;
struct BoltTypeKw_s;
struct BTWorld_s;
struct GizmoBlowUp_s;
struct MoveBoltSys {
  char pad0[0x14];
  void (*shoot_origin)(GameObject_s *object, nuvec_s *origin); // 0x14
  void (*shoot_direction)(GameObject_s *object, nuvec_s *direction,
                          BoltTypeKw_s *bolt); // 0x18
};
// GLOBAL: LEGOBATMAN 0x00962094
extern MoveBoltSys *BoltSys;
// GLOBAL: LEGOBATMAN 0x00961c20
extern i32 g_unk00961c20;
i32 PlayerItems_GetSlotValue(GameObject_s *o, i32 fallback);
BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);
GameObject_s *TargetGameObject(GameObject_s *object, nuvec_s *position,
                               nuvec_s *direction, f32 radius,
                               f32 range_squared, u32 model_mask,
                               i32 directional, i32 require_drawn, i32 bolt_id,
                               f32 min_range_squared, GameObject_s *only,
                               i32 any_side);
i32 FUN_004cb620(char *a, char *b);
i32 FUN_0048a980(void *gizmo_sys, DragWorld *world, GameObject_s *object,
                 nuvec_s *origin, nuvec_s *direction, f32 range,
                 f32 range_squared, i32 target_mode, i32 zero, i32 bolt_id);
void *FUN_005ddcd0(GameObject_s *object, nuvec_s *origin, nuvec_s *direction,
                   f32 range, f32 range_squared, i32 target_mode, i32 zero,
                   i32 bolt_id, i32 zero2);
void *FUN_005f80c0(GameObject_s *object, nuvec_s *origin, nuvec_s *direction,
                   f32 range, f32 range_squared, i32 target_mode, i32 bolt_id);
void FUN_004cb750(GameObject_s *object, void *blowup);
void FUN_004cb7e0(GameObject_s *object, void *part);
f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                 f32 end_frame, i32 loop);
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
void SetWeaponOut(GameObject_s *o);
void SetWeaponIn(GameObject_s *o);
void NewBuzzFrames(u32 *pad, i32 frames, i32 unused);
void FUN_005f44e0(GameObject_s *o, i32 mode);
i32 FaceOpponent(GameObject_s *o, nuvec_s *position);
i32 FUN_005f1480(GameObject_s *o);
void FUN_005cf760(char *o, i32 type, i32 sfx);
void *FUN_005e8470(GameObject_s *o, i32 check_owner, i32 mark_hit);
void NuVecRotateY(nuvec_s *out, nuvec_s *v, i32 angle);

struct CInfoEntry {
  u64 pad0;
  u64 flags; // 0x08
};
// GLOBAL: LEGOBATMAN 0x0094176c
extern CInfoEntry *CInfo;
struct BladeInfo {
  i16 glow; // 0x02 from table start
  i16 hit_effect;
  i16 effect_6;
  i16 effect_8;
  u8 colour[3];
  u8 padb[5];
};
// GLOBAL: LEGOBATMAN 0x00941772
extern BladeInfo BladeTab[];
// GLOBAL: LEGOBATMAN 0x00960578
extern i32 g_unk00960578;
// GLOBAL: LEGOBATMAN 0x00960be4
extern f32 g_unk00960be4;
// GLOBAL: LEGOBATMAN 0x00abe2f0
extern f32 g_unk00abe2f0;
struct SndBank;
i32 FUN_005a2640(u8 *obj, SndBank *bank, i32 id);
i32 SuperCarry_Carrying(GameObject_s *o);
i32 SpecialMove_HasNextPhase(GameObject_s *object);
i32 SuperWeirdo(GameObject_s *object);
u16 SeekRot(u16 current, u16 target, f32 rate);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *difference);
void Torpedo_UpdateJobbies(GameObject_s *o);
void FUN_0062fd70(GameObject_s *o);
void Tag_Check(GameObject_s *o);
void ForcePushCode(GameObject_s *o, i32 a, i32 b);
void ForceGlowCode(GameObject_s *o, i32 model);
void TorpedoCode(GameObject_s *o, i32 a, f32 b);
void Unk_0066d180(GameObject_s *o);
void TractorBeamCode(GameObject_s *o);
void APIObjectVelocities(GameObject_s *object);
void GameObjectOrigin(GameObject_s *object);
void AddSurfaceRipples(GameObject_s *o);

#define OF(T, off) (*(T *)(object + (off)))

// ForcePushCode (0x4c7390) and ForceGlowCode (0x4ca4a0) are register-convention
// statics of other files.
// from saga-pc legogame/move.cpp MovePlayer_NETWORK
// STUB: LEGOBATMAN 0x004d5290
void MovePlayer_NETWORK(GameObject_s *o) {
  char *object = (char *)o;
  f32 turn_override = 0.0f;
  f32 turn_rate = 8.0f;
  i32 direct_turn;
  i32 glow_model;
  if (*(u32 *)(OF(char *, 0x54) + 4) & 0x2000) {
    OF(u8, 0x1325) = (u8)FUN_005a2640(
        (u8 *)object, (SndBank *)*(void **)((char *)WORLD + 0x29cc),
        *(i32 *)((char *)WORLD + 0x120));
  }
  if ((OF(u8, 0x1fc) & 0x80) && OF(u8, 0x9db) == 0x1b &&
      !(OF(u32, 0x130c) & 0x200)) {
    if (OF(u8, 0x9d9) != 1) {
      FaceOpponent(o, 0);
    }
    turn_override = 0.333f;
  }
  if (OF(u8, 0x9db) == 0x33 || (OF(u32, 0x1410) & 0x4000)) {
    direct_turn = 1;
  } else {
    direct_turn = 0;
  }
  if (SuperCarry_Carrying(o)) {
    turn_rate = OF(f32, 0x988) * 8.0f;
  } else if (OF(u8, 0x9db) != 0x1c && OF(u8, 0x9db) != 0x26 &&
             OF(u8, 0x9db) != 0x33) {
    if (turn_override != 0.0f) {
      turn_rate = turn_override * 8.0f;
    } else {
      turn_rate = *(f32 *)(*(char **)(OF(char *, 0x54) + 0x24) + 0x108) * 8.0f;
    }
  }
  if ((OF(u32, 0x1410) & 0x80000) && !(CInfo[OF(i8, 0x9db)].flags & 1) &&
      (g_unk00960578 == -1 ||
       (OF(i8, 0x9db) != g_unk00960578 && !(OF(u32, 0x1418) & 0x4000)))) {
    OF(u16, 0x5a) += 0x8000;
  }
  if (OF(u32, 0x1410) & 0x4000) {
    OF(u16, 0x58) = OF(u16, 0x5a);
    OF(u16, 0x246) = OF(u16, 0x5a);
  } else if (!direct_turn &&
             (turn_override != 0.0f ||
              (CInfo[OF(i8, 0x9db)].flags & 0x200000000ULL) ||
              (*(u32 *)(*(char **)(OF(char *, 0x54) + 0x24) + 0x13c) & 0x100) ||
              (OF(u8, 0x9db) == 0xa &&
               (*(u32 *)(*(char **)(OF(char *, 0x54) + 0x24) + 0x14c) &
                0x800000)) ||
              (g_unk00abe2f0 != 0.0f && OF(u8, 0x9db) == 0x4f) ||
              SpecialMove_HasNextPhase(o) || SuperCarry_Carrying(o))) {
    if (OF(u8, 0x9db) == 0x4b) {
      turn_rate *= 0.333f;
    } else if (g_unk00abe2f0 != 0.0f && OF(u8, 0x9db) == 0x4f) {
      turn_rate = g_unk00960be4 * turn_rate;
    } else if (SpecialMove_HasNextPhase(o)) {
      turn_rate *= 0.5f;
    }
    OF(u16, 0x58) =
        TurnRot(OF(u16, 0x58), OF(u16, 0x5a), (i32)(turn_rate * 16384.0f), 0);
    OF(u16, 0x246) = SeekRot(OF(u16, 0x246), OF(u16, 0x58), 10.0f);
    OF(u16, 0x5a) = OF(u16, 0x58);
  } else {
    OF(u16, 0x58) = SeekRot(OF(u16, 0x58), OF(u16, 0x5a), turn_rate);
    OF(u16, 0x246) = OF(u16, 0x58);
  }
  if (OF(void *, 0x114c) != NULL && (OF(u32, 0x1fc) & 0x1000) &&
      OF(u8, 0x257) == 0 && !(OF(u8, 0x130c) & 0x20)) {
    Torpedo_UpdateJobbies(o);
  }
  FUN_0062fd70(o);
  if (SuperWeirdo(o) && !(*(u8 *)(OF(char *, 0x54) + 4) & 8)) {
    glow_model = 0xc2;
  } else {
    glow_model = OF(i8, 0x1334) == -1 ? 0xc2 : BladeTab[OF(i8, 0x1334)].glow;
    if (glow_model == -1) {
      glow_model = 0xc2;
    }
  }
  Tag_Check(o);
  ForcePushCode(o, 0, 0);
  OF(f32, 0xb78) = 1.0f;
  ForceGlowCode(o, glow_model);
  TorpedoCode(o, 0, 0.0f);
  WorldInfo_CurrentlyActive();
  OF(f32, 0x218) = OF(f32, 0x21c);
  OF(u32, 0x1410) &= ~0x40000;
  OF(nuvec_s, 0x8c) = OF(nuvec_s, 0x5c);
  OF(nuvec_s, 0x98) = OF(nuvec_s, 0x80);
  OF(u8, 0x24e) = OF(u8, 0x24d);
  OF(u16, 0x15aa) = OF(u16, 0x246);
  Unk_0066d180(o);
  if (OF(u8, 0x24c) != 0xff) {
    TractorBeamCode(o);
  }
  {
    u32 flags = OF(u32, 0x1fc);
    OF(f32, 0x74) = OF(f32, 0x68);
    OF(f32, 0x78) = OF(f32, 0x6c);
    OF(f32, 0x7c) = OF(f32, 0x70);
    OF(u32, 0x1410) &= ~0x4000;
    OF(u32, 0x1fc) = (flags & ~4) | 0x10000;
    OF(i16, 0x15ba) = -1;
    OF(nuvec_s, 0x1440) = OF(nuvec_s, 0x68);
  }
  APIObjectVelocities(o);
  GameObjectOrigin(o);
  AddSurfaceRipples(o);
}

// Stand-in for 0x4c0be0 (lives in jumping_unk.cpp): gives StartQuickShoot and
// DodgeCode their register convention (object esi, bolt edi).
static void FUN_004c0be0(char *object, u8 *bolt, i32 bolt_id, i32 flags) {
  if ((OF(u32, 0x1f8) & 0x40000) != 0 && OF(u8, 0x24c) != 0xff) {
    return;
  }
  if ((*(u32 *)(OF(u8 *, 0x54) + 4) & 0x2000) != 0) {
    NewBuzzFrames(*(u32 **)OF(u8 *, 0x112c), 1, 0);
  } else {
    NewBuzzFrames(*(u32 **)OF(u8 *, 0x112c), 2, 0);
  }
  OF(u8, 0x1328) = (u8)bolt_id;
  OF(u8, 0x131a) = (u8)flags;
  OF(u32, 0x140c) |= 0x8000;
  if (bolt != NULL) {
    OF(u8, 0x1329) = bolt[0xfe];
  }
  if (*(u32 *)(*(u8 **)(OF(u8 *, 0x54) + 0x24) + 0x148) & 0x4000) {
    SetWeaponIn((GameObject_s *)object);
  }
  FUN_005f44e0((GameObject_s *)object, 1);
}

// Stand-in for 0x4c2000 (lives in jumping_unk.cpp): gives DodgeCode its
// register convention (object esi).
static void FUN_004c2000(char *object) {
  i32 previous_animation = OF(i16, 0x9d0);
  char *bolt = OF(char *, 0x11a8);
  nuvec_s perpendicular = *(nuvec_s *)(bolt + 0xac);
  f32 side;
  f32 duration;
  NuVecRotateY(&perpendicular, &perpendicular, 0x4000);
  if ((OF(u32, 0x130c) & 0x4000) != 0) {
    OF(i16, 0x9d0) = OF(u16, 0x12fe) == 0x26 ? 0x4f : 0x26;
  } else {
    side = (OF(f32, 0x80) - *(f32 *)(bolt + 0x88)) * perpendicular.x +
           (OF(f32, 0x88) - *(f32 *)(bolt + 0x90)) * perpendicular.z;
    if (side < 0.0f) {
      OF(i16, 0x9d0) = 0x4f;
    } else {
      OF(i16, 0x9d0) = 0x26;
    }
  }
  OF(u16, 0x12fe) = OF(i16, 0x9d0);
  if (((void **)*(char **)(OF(char *, 0x50) + 0xc))[OF(i16, 0x9d0)] != 0) {
    duration = AnimDuration(OF(i16, 0x15b0), OF(i16, 0x9d0), 0.0f, 0.0f, 0);
    OF(f32, 0x98c) = duration;
    if (duration > 0.0f) {
      OF(u8, 0x9db) = 0x25;
      OF(u32, 0x9ac) = 0;
      OF(u32, 0x9b0) = 0;
      OF(u8, 0x9d7) = 0;
      ResetAnimPacket((ANIMPACKET_s *)(object + 8), -1);
      if (OF(i16, 0x9d0) == 0x58 &&
          *(f32 *)(OF(char *, 0x112c) + 0x28) > 0.0f) {
        OF(void *, 0x9a8) = 0;
      } else {
        OF(void *, 0x9a8) = *(void **)(bolt + 4);
        if (FaceOpponent((GameObject_s *)object, 0)) {
          OF(u16, 0x246) = OF(u16, 0x5a);
          OF(u16, 0x58) = OF(u16, 0x5a);
        }
      }
    }
  }
  if (OF(u8, 0x9db) != 0x25) {
    OF(i16, 0x9d0) = previous_animation;
  }
}

// from saga-pc legogame/move.cpp
// FUNCTION: LEGOBATMAN 0x004d57f0
void StartQuickShoot(GameObject_s *o, i32 action) {
  char *object = (char *)o;
  i32 bolt_id;
  nuvec_s direction;
  f32 range;
  f32 range_squared;
  GameObject_s *target;
  OF(u32, 0x130c) &= ~0x800;
  bolt_id = PlayerItems_GetSlotValue(o, g_unk00961c20);
  BoltTypeKw_s *bolt = BoltType_FindByID(bolt_id, (BTWorld_s *)WORLD);
  BoltSys->shoot_direction(o, &direction, bolt);
  range =
      *(f32 *)((char *)BoltType_FindByID(bolt_id, (BTWorld_s *)WORLD) + 0x10) *
      (f64) *
      (f32 *)((char *)BoltType_FindByID(bolt_id, (BTWorld_s *)WORLD) + 0x14);
  range_squared = range * range;
  target = TargetGameObject(o, (nuvec_s *)(object + 0x80), &direction, range,
                            range_squared, 0, 1, 0, bolt_id, 0.0f, NULL, 0);
  if (target != NULL) {
    FUN_004cb620(object, (char *)target);
  } else if ((OF(u8, 0x1fc) & 0x80) != 0 &&
             FUN_0048a980(*(void **)((char *)WORLD + 0x2b0c), WORLD, o,
                          (nuvec_s *)(object + 0x80), &direction, range,
                          range_squared, 1, 0, bolt_id) == 0) {
    void *blowup = FUN_005ddcd0(o, (nuvec_s *)(object + 0x80), &direction,
                                range, range_squared, 1, 0, bolt_id, 0);
    if (blowup != NULL) {
      FUN_004cb750(o, blowup);
    } else {
      void *part = FUN_005f80c0(o, (nuvec_s *)(object + 0x80), &direction,
                                range, range_squared, 1, bolt_id);
      if (part != NULL) {
        FUN_004cb7e0(o, part);
      } else {
        target = TargetGameObject(o, (nuvec_s *)(object + 0x80), &direction,
                                  range, range_squared, 0x200, 1, 0, bolt_id,
                                  0.0f, NULL, 0);
        if (target != NULL) {
          FUN_004cb620(object, (char *)target);
        }
      }
    }
  }
  OF(u8, 0x9db) = 0xa;
  OF(i16, 0x9d0) = action;
  {
    f32 duration = AnimDuration(OF(i16, 0x15b0), OF(i16, 0x9d0), 0.0f, 0.0f,
                                action != 0x57);
    OF(f32, 0x998) = OF(f32, 0x98c) = duration;
  }
  ResetAnimPacket((ANIMPACKET_s *)(object + 8), -1);
  OF(u8, 0x38) |= 0x10;
  FUN_004c0be0(object, NULL, PlayerItems_GetSlotValue(o, g_unk00961c20),
               AnimListFrame(OF(CHARACTERMODEL_s *, 0x50), OF(i16, 0x9d0), 1) >
                       1.0f
                   ? 1
                   : 3);
  OF(f32, 0x1204) = 0.0f;
  ++OF(u8, 0x1324);
  SetWeaponOut(o);
}

// from saga-pc legogame/move.cpp
// FUNCTION: LEGOBATMAN 0x004d5af0
static void DodgeCode(char *object, i32 action_pressed, i32 jump_pressed) {
  if (OF(u8, 0x9db) == 0x25) {
    if (action_pressed != 0) {
      OF(u8, 0x9d7) = 2;
    } else if (jump_pressed != 0 && OF(i16, 0x9d0) == 0x58) {
      OF(u8, 0x9d7) = 1;
    }
    if (AnimPlaying((ANIMPACKET_s *)(object + 8), OF(i16, 0x9d0), 1, 0) ==
        NULL) {
      return;
    }
    f32 remaining = OF(f32, 0x98c) - FRAMETIME;
    OF(f32, 0x98c) = remaining;
    if (!(remaining <= 0.0f)) {
      return;
    }
    OF(u8, 0x9db) = 0xff;
    ResetAnimPacket((ANIMPACKET_s *)(object + 8), -1);
    OF(f32, 0x70) = 0.0f;
    OF(f32, 0x68) = 0.0f;
    if (FaceOpponent((GameObject_s *)object, NULL) != 0) {
      OF(u16, 0x246) = OF(u16, 0x5a);
      OF(u16, 0x58) = OF(u16, 0x5a);
    }
    if (OF(u8, 0x9d7) == 2 && FUN_005f1480((GameObject_s *)object) != 0) {
      if (OF(i16, 0x9d0) == 0x58 &&
          *(f32 *)(OF(char *, 0x112c) + 0x28) > 0.0f) {
        SetWeaponOut((GameObject_s *)object);
        FUN_004c0be0(
            object, NULL,
            PlayerItems_GetSlotValue((GameObject_s *)object, g_unk00961c20), 3);
      } else {
        StartQuickShoot((GameObject_s *)object, OF(i16, 0x1638));
      }
      OF(f32, 0x1204) =
          AnimDuration(OF(i16, 0x15b0), OF(i16, 0x9d0), 0.0f, 0.0f, 1);
      return;
    }
    if (OF(u8, 0x9d7) == 1 && OF(u8, 0x24d) != 0) {
      FUN_005cf760(object, 0, -1);
    }
    return;
  }
  if ((OF(u8, 0x1fc) & 0x80) == 0 || OF(u8, 0x24d) == 0 ||
      (OF(u8, 0x9db) != 0xff &&
       (OF(u8, 0x9db) != 0xa || OF(i16, 0x9d0) == 0x57))) {
    return;
  }
  char *data = *(char **)(OF(char *, 0x54) + 0x24);
  if (!((f64) * (f32 *)(OF(char *, 0x112c) + 0x28) <=
        ((f64) * (f32 *)(data + 0xb0) + *(f32 *)(data + 0xac)) * 0.5)) {
    return;
  }
  void *bolt = FUN_005e8470((GameObject_s *)object, 1, 1);
  OF(void *, 0x11a8) = bolt;
  if (bolt != NULL && action_pressed != 0) {
    FUN_004c2000(object);
  }
}

struct NetCharView;
struct Unk4c6fa0Obj;
struct HeadObj;
struct MovePart;
struct GAMECAMERA_s;
struct nupad_s;
// GLOBAL: LEGOBATMAN 0x00942e60
extern f32 g_unk00942e60;
// GLOBAL: LEGOBATMAN 0x00942e64
extern f32 g_unk00942e64;
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;
// GLOBAL: LEGOBATMAN 0x00ab3980
extern char *player;
// GLOBAL: LEGOBATMAN 0x0095f624
extern GAMECAMERA_s *GameCam;
i32 NetCharMatches(NetCharView *p, i32 v);
i32 qrand(void);
void NewRumble(nupad_s *pad, f32 strength, i32 frames);
void SeekVec(nuvec_s *result, nuvec_s *current, nuvec_s *target, f32 rate);
void SetHeadTarget(HeadObj *o, nuvec_s *target, i8 prio, f32 a4, f32 a5,
                   f32 a6);
void BobaRocket_Move(MovePart *part, f32 elapsed);
void PartRandomizeSeedsUnk(char *p);
void FUN_004c6fa0(Unk4c6fa0Obj *obj, i32 arg);
void *FUN_005f7d90(char *object, nuvec_s *position, f32 radius, i32 flags,
                   f32 range);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
void PlaySfx(char *name, nuvec_s *position);

// from saga-pc legogame/move.cpp
// FUNCTION: LEGOBATMAN 0x004d5d60
static void ForceDeflectCode(char *object, i32 pressed, i32 held) {
  char *assist = NULL;
  i32 waiting = NetCharMatches((NetCharView *)object, 0x1d);
  char *part;
  if (OF(u8, 0x9db) == 0x1d) {
    OF(u32, 0x130c) |= 0x100000;
    OF(f32, 0x98c) += FRAMETIME;
    if (OF(u8, 0x1fc) & 0x80) {
      NewRumble(*OF(nupad_s **, 0x112c),
                (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.6f), 0);
    }
    if (OF(char *, 0x1140) != NULL) {
      nuvec_s direction;
      nuvec_s velocity;
      *(u32 *)(OF(char *, 0x1140) + 0x228) |= 1;
      *(u32 *)(OF(char *, 0x1140) + 0x10c) &= ~0x4000;
      if ((f64)OF(f32, 0x98c) < (f64)0.2f) {
        *(f32 *)(OF(char *, 0x1140) + 0x84) =
            SeekValF(*(f32 *)(OF(char *, 0x1140) + 0x84), g_unk00942e60 * 0.5,
                     g_unk00942e64 + g_unk00942e64);
      }
      part = OF(char *, 0x1140);
      if (*(char **)(part + 0xd4) != NULL &&
          *(i8 *)(*(char **)(part + 0xd4) + 0x24c) == -1) {
        NuVecSub(&direction, (nuvec_s *)(*(char **)(part + 0xd4) + 0x80),
                 (nuvec_s *)(part + 0x30));
        NuVecNorm(&direction, &direction);
      } else {
        NuVecRotateY(&direction, &v001, OF(u16, 0x58));
      }
      NuVecScale(&velocity, &direction, g_unk00942e60);
      SeekVec((nuvec_s *)(OF(char *, 0x1140) + 0x80),
              (nuvec_s *)(OF(char *, 0x1140) + 0x80), &velocity, g_unk00942e64);
      OF(char *, 0xb68) = OF(char *, 0x1140);
      OF(u8, 0xb83) = 3;
      SetHeadTarget((HeadObj *)object, (nuvec_s *)(OF(char *, 0x1140) + 0x30),
                    3, 1.0f, 0.0f, 0.0f);
      if (*(void **)(OF(char *, 0x1140) + 0x1b4) == (void *)&BobaRocket_Move) {
        *(void **)(OF(char *, 0x1140) + 0x1b4) = NULL;
        *(void **)(OF(char *, 0x1140) + 0x1b8) = NULL;
        *(u32 *)(OF(char *, 0x1140) + 0x10c) &= ~0x4000;
        *(u32 *)(OF(char *, 0x1140) + 0x10c) |= 0x80;
        PartRandomizeSeedsUnk(OF(char *, 0x1140));
      }
    }
    if ((held != 0 || (OF(u32, 0x1410) & 0x1000) != 0) &&
        OF(char *, 0x1140) != NULL && (f64)OF(f32, 0x998) >= (f64)0.2f &&
        OF(f32, 0x98c) < 1.5f) {
      f32 remaining = OF(f32, 0x998) - FRAMETIME;
      OF(f32, 0x998) = remaining;
      if ((f64)remaining <= (f64)0.2f) {
        OF(f32, 0x998) = 0.2f;
      }
      return;
    }
    OF(f32, 0x998) -= FRAMETIME;
    if (OF(f32, 0x998) <= 0.0f) {
      FUN_004c6fa0((Unk4c6fa0Obj *)object, 0);
    }
    return;
  }
  if (((OF(u32, 0x1fc) >> 7) & 1) == 0 && (OF(u32, 0x1410) & 0x1000) != 0 &&
      player != NULL) {
    assist = *(char **)(player + 0x1140);
  }
  if (((OF(u32, 0x1fc) >> 7) & 1) == 0 && assist == NULL) {
    return;
  }
  if (OF(u8, 0x24d) == 0) {
    return;
  }
  if (OF(i8, 0x9db) != -1 && (CInfo[OF(i8, 0x9db)].flags & 4) == 0 &&
      OF(i8, 0x9db) != 6 && OF(i8, 0x9db) != 7 &&
      !NetCharMatches((NetCharView *)object, 0x1d)) {
    return;
  }
  if (waiting) {
    part = OF(char *, 0x1140);
  } else if (assist != NULL) {
    part = assist;
  } else {
    f32 radius =
        OF(f32, 0x1e0) > OF(f32, 0x1dc) ? OF(f32, 0x1e0) : OF(f32, 0x1dc);
    part = (char *)FUN_005f7d90(object, (nuvec_s *)(object + 0x80), radius,
                                0x800a, 4.0f);
  }
  if (part == NULL) {
    return;
  }
  OF(u32, 0x130c) |= 0x100000;
  OF(char *, 0xb68) = part;
  OF(u8, 0xb83) = 3;
  SetHeadTarget((HeadObj *)object, (nuvec_s *)(part + 0x30), 3, 1.0f, 0.0f,
                0.0f);
  if (pressed == 0 && assist == NULL && !waiting) {
    return;
  }
  OF(char *, 0x1140) = part;
  *(f32 *)(part + 0xe8) = 0.0f;
  *(u32 *)(OF(char *, 0x1140) + 0x10c) |= 0x10000;
  OF(f32, 0x98c) = 0.0f;
  OF(f32, 0x998) = 0.3f;
  OF(void *, 0x9a8) = NULL;
  OF(void *, 0x9ac) = NULL;
  OF(void *, 0x9b0) = NULL;
  OF(u8, 0x9db) = 0x1d;
  {
    i32 mask = 1 << OF(u8, 0x24c);
    if (*(i8 *)(OF(char *, 0x1140) + 0x216) == -1) {
      *(i8 *)(OF(char *, 0x1140) + 0x216) = (i8)mask;
    } else {
      *(i8 *)(OF(char *, 0x1140) + 0x216) |= mask;
    }
  }
  GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
  PlaySfx("JForcePush", (nuvec_s *)(object + 0x80));
}

#include "../nu2api/numath/numtx.h"

struct PART_s;
struct BoltObj_s;
struct JObj;
struct FlagView;
struct Unk42f3a0;
struct Unk004fdce0Obj;
struct Unk5d7ee0Node;
struct Unk631040Obj;
struct APIDEBRISSYS_s;
struct Unk004d6360Special {
  u32 words[4];
};
// The parameter block of AddPart (gameapi/unk_00584780.cpp).
struct AddPartParams { // size 0xd8
  NUMTX *matrix;       // 0x00
  nuvec_s *position;
  nuvec_s *velocity;
  char *owner;             // 0x0c
  GameObject_s *recipient; // 0x10
  f32 start_radius;
  f32 end_radius;
  f32 gravity; // 0x1c
  f32 bounce;
  Unk004d6360Special *special; // 0x24
  i32 part_id;
  u32 flags; // 0x2c
  void *callback_30;
  void (*move_fn)(MovePart *part, f32 elapsed); // 0x34
  void (*deflect_fn)(char *part);               // 0x38
  void *impact_fn;
  void (*collision_fn)(PART_s *part); // 0x40
  void (*kill_fn)(MovePart *part);    // 0x44
  void *callbacks_48[5];
  i32 words_5c[16];
  f32 time_step; // 0x9c
  u32 hostility_group;
  i32 words_a4[4];
  f32 fade_time; // 0xb4
  u32 words_b8[8];
};
// GLOBAL: LEGOBATMAN 0x0095e070
extern AddPartParams Default_ADDPART;
// GLOBAL: LEGOBATMAN 0x00ab3648
extern i32 HIGHGAMEOBJECT;
// GLOBAL: LEGOBATMAN 0x00ab364c
extern GameObject_s *Obj;
// GLOBAL: LEGOBATMAN 0x00961c14
extern i32 g_unk00961c14;
// GLOBAL: LEGOBATMAN 0x00aca580
extern i32 g_unk00aca580;
// GLOBAL: LEGOBATMAN 0x00962144
extern i32 g_unk00962144;
// GLOBAL: LEGOBATMAN 0x00ace09c
extern i32 g_unk00ace09c;
// GLOBAL: LEGOBATMAN 0x00ace098
extern i32 g_unk00ace098;
// GLOBAL: LEGOBATMAN 0x00960528
extern i32 g_unk00960528;
// GLOBAL: LEGOBATMAN 0x00942e78
extern f32 rocket_speed;
// GLOBAL: LEGOBATMAN 0x009364fc
extern u16 g_unk009364fc;
// GLOBAL: LEGOBATMAN 0x009cb098
extern i32 testlaser_type;
// GLOBAL: LEGOBATMAN 0x0094174c
extern f32 testlaser_sizew;
// GLOBAL: LEGOBATMAN 0x00941750
extern f32 testlaser_sizel;
// GLOBAL: LEGOBATMAN 0x00941754
extern f32 testlaser_sizewab;
// GLOBAL: LEGOBATMAN 0x00941758
extern f32 testlaser_endw;
// GLOBAL: LEGOBATMAN 0x009623b4
extern u32 g_unk009623b4;
// GLOBAL: LEGOBATMAN 0x009cb094
extern f32 g_unk009cb094;
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 g_unk00aca574;
// GLOBAL: LEGOBATMAN 0x009363c4
extern u16 g_unk009363c4;
// GLOBAL: LEGOBATMAN 0x0093a4c4
extern i32 g_unk0093a4c4[2];
// GLOBAL: LEGOBATMAN 0x00aca588
extern i32 g_unk00aca588;

void Bolt_Shoot(BoltObj_s *object, i32 type_id, i32 fire_flags);
void FUN_004fdce0(Unk004fdce0Obj *obj);
f32 StreakTimeFloatFromChar(u8 time);
void FUN_005d7a10(nuvec_s *points, f32 duration, u32 colour,
                  Unk5d7ee0Node **handle, i32 mode, void *owner);
__int64 PlayerItems_GetField64(char *p);
i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
void Cheat_SpecialHits(float damage, nuvec_s *position);
void FUN_00439d10(char *obj);
void FUN_0040e1e0(char *object, i32 mode);
void FUN_00643ec0(char *obj, i32 mode);
void NuMtxSetRotationX(numtx_s *m, i32 a);
void NuMtxPreRotateX(numtx_s *m, i32 a);
void NuMtxRotateY(numtx_s *m, i32 a);
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
void BobaRocket_Kill(MovePart *part);
void Unk_004cb370(char *part);
void FUN_005f8a10(PART_s *part);
PART_s *AddPart(AddPartParams *parameters);
i32 ObjHitObj_Flags(GameObject_s *object);
void FUN_004fa390(GameObject_s *object);
void FUN_004fa900(GameObject_s *object, i32 mode, f32 spread, i32 idx);
char *FUN_0042f3a0(Unk42f3a0 *o);
void NuLgtLaser(i32 type, f32 width, f32 segment_length, f32 width_wobble,
                nuvec_s *start, nuvec_s *delta, u32 colour, f32 end_width,
                f32 length);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
void AddVariableShotDebrisEffect(i32 effect, nuvec_s *position, i32 count,
                                 i16 z_rotation, i16 y_rotation);
void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *position, i32 count,
                                       f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation);
void AddVariableShotDebrisEffectTimed5(i32 effect_index, nuvec_s *position,
                                       nuvec_s *momentum,
                                       nuvec_s *position_delta, i32 count,
                                       f32 duration, NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation,
                                       u16 render_priority, i8 timed_flags);
i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement, f32 radius,
                         f32 scale_y, i32 scan_flags, u32 terrain_mask);
f32 NewRayCastGetTOFI(void);
u32 Jump_CheckFlags(FlagView *o);
i32 GameAudio_GetSfxId(i32 sfx);
void FUN_005a0300(i32 sfx_id, char *obj, nuvec_s *position, i32 unused);
i32 GetMenuID();
void AddDebrisEffect(i32 *handle, i32 effect_index, f32 x, f32 y, f32 z);
void DebrisPosOrientationMtx(i32 handle, NUMTX *source);
void DebFreeInstantly(i32 *handle);
void FUN_0048b7b0(char *world, nuvec_s *pos);
void Unk631040(Unk631040Obj *obj, f32 *m, nuvec_s *out);
i32 RotDiff(u16 current, u16 target);

struct GameDebrisEntry {
  i32 effect;
  char pad4[0x10];
};
struct GameDebrisSys {
  char pad0[8];
  GameDebrisEntry *entries; // 0x08
};
// The game's own character data (character_data + 0x24).
struct Unk004d6360GameChar {
  char pad0[0xb0];
  f32 run_speed; // 0xb0
  char padb4[0x13c - 0xb4];
  u32 flags_13c;
  char pad140[4];
  u32 flags_144;
  char pad148[4];
  u32 flags_14c;
  char pad150[0x178 - 0x150];
  u32 spark_joints; // 0x178: one bit per point of interest
  char pad17c[0x1f4 - 0x17c];
  i8 streak_colours[4];
  i8 streak_joints[4][2];
  u8 streak_times[4];
  char pad204[0x210 - 0x204];
  i8 foot_joints[2]; // 0x210
  i8 rocket_joint;   // 0x212
};
struct Unk004d6360CharData {
  char pad0[4];
  u32 model_flags;
  char pad8[0x24 - 8];
  Unk004d6360GameChar *game_character;
};
struct Unk004d6360Anim {
  char pad0[0xa];
  i8 locator;
};
struct Unk004d6360Model {
  char pad0[8];
  Unk004d6360Anim **animations;
  char padc[8];
  void *points_of_interest[20]; // 0x14
};
#define GAMECHAR (OF(Unk004d6360CharData *, 0x54)->game_character)
#define POI(joint) (OF(Unk004d6360Model *, 0x50)->points_of_interest[joint])
#define LOCATOR(joint) (((NUMTX *)(object + 0xb98))[joint])
#define LOCATOR_POS(joint) (*(nuvec_s *)&LOCATOR(joint).m30)
#define DEBRIS_SYS (*(GameDebrisSys **)((char *)WORLD + 0x138))
#define DEBRIS_EFFECT(index) (DEBRIS_SYS->entries[index].effect)
#define LEVEL_OBJECTS (*(Unk004d6360Special **)((char *)WORLD + 0x2b04))

// Stand-in for 0x4c3830 (lives in batman/jumping_unk.cpp): gives the blade
// loop below its register convention.
static i32 GetBladeJoints(JObj *go, i32 joints[2], i32 blade,
                          i32 *streak_blade) {
  char *object = (char *)go;
  i32 local_blade;
  if (OF(u8, 0x258) == 0 || (OF(u32, 0x130c) & 0x20000000) == 0) {
    return 0;
  }
  i32 *out = streak_blade ? streak_blade : &local_blade;
  streak_blade = out;
  *streak_blade = blade;
  joints[0] = GAMECHAR->streak_joints[*out][0];
  if (joints[0] == -1 || POI(joints[0]) == NULL) {
    return 0;
  }
  joints[1] = GAMECHAR->streak_joints[*streak_blade][1];
  if (joints[1] == -1 || POI(joints[1]) == NULL) {
    return 0;
  }
  return 1;
}

// Stand-in for 0x4c4d10 (same file), for the same reason.
struct StreakObj;
void FUN_004c3ab0(StreakObj *object, i32 blade, i32 effect);
static __declspec(noinline) void FUN_004c4d10(char *object, i32 effect) {
  if (OF(u8, 0x9db) == 0 && OF(u8, 0x9df) == 3) {
    OF(u8, 0x131e) |= 2;
  }
  FUN_004c3ab0((StreakObj *)object, 0, effect);
}

static __forceinline u32 PackColour(i32 r, i32 g, i32 b, i32 a) {
  return (a << 24) | ((b & 0xff) << 16) | ((g & 0xff) << 8) | (r & 0xff);
}

// from saga-pc legogame/move.cpp GameObjectStuffAfterAnimation
// FUNCTION: LEGOBATMAN 0x004d6360
void FUN_004d6360(void) {
  nuvec_s points[2];
  nuvec_s point;
  i32 joints[2];
  nuvec_s position;
  nuvec_s velocity;
  nuvec_s corners[4];
  NUMTX matrix;
  nuvec_s delta;
  nuvec_s direction;
  AddPartParams part;
  i32 i;
  f32 value;
  f32 rate;
  char *object = (char *)Obj;

  for (i = 0; i < HIGHGAMEOBJECT; ++i, object += 0x1648) {
    i32 drawn;
    if ((OF(u32, 0x1fc) & 1) == 0 || (OF(u32, 0x1fc) & 0x1000) == 0 ||
        OF(u8, 0x257) != 0 || OF(u8, 0x258) == 0) {
      continue;
    }
    if (OF(u8, 0x254) != 0) {
      drawn = 1;
    } else {
      drawn = 0;
    }
    if (drawn || (OF(u8, 0x1580) & 4) != 0) {
      if (OF(char *, 0x13b8) != NULL &&
          (*(u8 *)(OF(char *, 0x13b8) + 0x1fc) & 1) == 0) {
        OF(char *, 0x13b8) = NULL;
      }
      if (OF(i8, 0x1328) != -1) {
        Bolt_Shoot((BoltObj_s *)object, OF(i8, 0x1328), OF(u8, 0x131a));
        if (OF(i8, 0x1328) == g_unk00961c14) {
          OF(u32, 0x9e4) |= 0x40;
        }
      }
      if ((OF(u32, 0x130c) & 0x10000000) != 0 &&
          ((OF(u8, 0x1fc) & 0x80) != 0 || OF(i8, 0x24c) == -1)) {
        FUN_004fdce0((Unk004fdce0Obj *)object);
      }
    }
    if (drawn && (OF(u8, 0x1310) & 0x20) != 0) {
      if ((OF(Unk004d6360CharData *, 0x54)->model_flags & 0x2000) != 0) {
        if ((OF(u8, 0x9db) == 0x70 && g_unk00aca580 != 0) ||
            OF(u8, 0x9db) != 0x17) {
          i32 streak;
          for (streak = 0; streak < 4; ++streak) {
            joints[0] = GAMECHAR->streak_joints[streak][0];
            if (joints[0] == -1 || POI(joints[0]) == NULL) {
              continue;
            }
            joints[1] = GAMECHAR->streak_joints[streak][1];
            if (joints[1] == -1 || POI(joints[1]) == NULL) {
              continue;
            }
            i32 r, g, b;
            i32 colour;
            points[0] = LOCATOR_POS(joints[0]);
            points[1] = LOCATOR_POS(joints[1]);
            colour = GAMECHAR->streak_colours[streak];
            if (colour != -1) {
              r = BladeTab[colour].colour[0];
              g = BladeTab[colour].colour[1];
              b = BladeTab[colour].colour[2];
            } else {
              r = g = b = 0xff;
            }
            OF(u32, 0x1fc) |= 0x200000;
            FUN_005d7a10(
                points, StreakTimeFloatFromChar(GAMECHAR->streak_times[streak]),
                PackColour(r, g, b, 0xff),
                &((Unk5d7ee0Node **)(object + 0x117c))[streak * 2], 0, object);
          }
        }
      } else if (g_unk00962144 != 0) {
        if ((PlayerItems_GetField64(object) & 0x100000000) != 0) {
          FUN_004c4d10(object, OF(i8, 0x1334) != -1
                                   ? BladeTab[OF(i8, 0x1334)].hit_effect
                                   : -1);
        }
      } else if ((OF(Unk004d6360CharData *, 0x54)->model_flags & 8) != 0) {
        FUN_004c4d10(object, OF(i8, 0x1334) != -1
                                 ? BladeTab[OF(i8, 0x1334)].hit_effect
                                 : -1);
      }
    }
    if ((OF(u8, 0x1fc) & 0x80) != 0 && OF(i8, 0x1327) != -1) {
      if (g_unk00ace09c != 0) {
        AddGameDebris((APIDEBRISSYS_s *)DEBRIS_SYS,
                      ((OF(u32, 0x1310) & 0x800) | 0x22000) >> 11,
                      &LOCATOR_POS(OF(i8, 0x1327)));
      }
      Cheat_SpecialHits((f32)((OF(u32, 0x1310) >> 11) & 1),
                        &LOCATOR_POS(OF(i8, 0x1327)));
    }
    if (g_unk00ace098 != 0 && (OF(u8, 0x1fc) & 0x80) != 0 &&
        (OF(i8, 0x9db) == 0x26 || OF(i8, 0x9db) == g_unk00960528)) {
      i32 joint;
      if (OF(Unk004d6360Model *, 0x50)->animations[OF(i16, 0x9d0)] != NULL &&
          (joint = OF(Unk004d6360Model *, 0x50)
                       ->animations[OF(i16, 0x9d0)]
                       ->locator) != -1 &&
          ((OF(u8, 0x9e4) & 0x40) == 0 || OF(i8, 0x1327) != -1)) {
        i32 r, g, b, a;
        i32 colour;
        f32 time;
        points[0] = points[1] = LOCATOR_POS(joint);
        points[0].y += OF(f32, 0x1e0) * 0.1f;
        points[1].y -= OF(f32, 0x1e0) * 0.1f;
        colour = GAMECHAR->streak_colours[0];
        if (colour != -1) {
          r = BladeTab[colour].colour[0];
          g = BladeTab[colour].colour[1];
          b = BladeTab[colour].colour[2];
        } else {
          r = g = b = 0xff;
        }
        if (OF(u8, 0x9db) == 0x26) {
          time = 0.15f;
          a = 0xbf;
        } else {
          time = 0.25f;
          a = 0xff;
        }
        FUN_005d7a10(points, time, PackColour(r, g, b, a),
                     (Unk5d7ee0Node **)(object + 0x117c), 0, object);
      }
    }
    if (OF(i8, 0x132a) != -1) {
      FUN_00439d10(object);
    }
    if (OF(u8, 0x1326) != 0) {
      FUN_0040e1e0(object, OF(u8, 0x1326));
    }
    if ((OF(u32, 0x130c) & 0x2000000) != 0) {
      FUN_00643ec0(object, 0);
    }
    if ((OF(u8, 0x130c) & 0x10) != 0) {
      i32 joint = drawn ? GAMECHAR->rocket_joint : -1;
      if (joint != -1 && POI(joint) != NULL) {
        matrix = LOCATOR(joint);
      } else {
        NuMtxSetRotationX(&matrix, 0x1555);
        NuMtxRotateY(&matrix, OF(u16, 0x246) + 0x8000);
        matrix.m30 = OF(f32, 0x80);
        matrix.m31 = OF(f32, 0x84);
        matrix.m32 = OF(f32, 0x88);
      }
      velocity.x = 0.0f;
      velocity.y = 0.0f;
      velocity.z = -1.0f;
      NuVecMtxRotate(&velocity, &velocity, &matrix);
      {
        f32 range;
        PART_s *created;
        part = Default_ADDPART;
        part.matrix = &matrix;
        part.velocity = &velocity;
        part.start_radius = 0.1f;
        part.end_radius = 0.1f;
        part.part_id = 207;
        part.special = &LEVEL_OBJECTS[207];
        part.flags = 0xc11b;
        if ((OF(u8, 0x1fc) & 0x80) == 0) {
          part.flags = 0xc31b;
        }
        part.owner = object;
        part.hostility_group = OF(u8, 0x259);
        part.kill_fn = BobaRocket_Kill;
        part.move_fn = BobaRocket_Move;
        part.deflect_fn = Unk_004cb370;
        part.collision_fn = FUN_005f8a10;
        part.time_step = FRAMETIME;
        part.gravity = 0.0f;
        part.fade_time =
            (f32)((OF(u8, 0x1fc) & 0x80) != 0
                      ? 4.0 + 2.0 * (qrand() * (f64)(1.0f / 65535.0f))
                      : 10.0);
        BoltSys->shoot_direction((GameObject_s *)object, &direction, NULL);
        range = part.fade_time * rocket_speed;
        part.recipient = TargetGameObject(
            (GameObject_s *)object, (nuvec_s *)(object + 0x80), &direction,
            range, range * range, 0, 1, 0, -1, 0.0f, NULL, 0);
        created = AddPart(&part);
        if (created != NULL) {
          *(i32 *)((char *)created + 0x228) =
              ObjHitObj_Flags((GameObject_s *)object);
        }
      }
    }
    if ((OF(u32, 0x1310) & 0x20000) != 0 && (GAMECHAR->flags_144 & 2) == 0 &&
        OF(u16, 0x15b0) != g_unk009364fc) {
      FUN_004fa390((GameObject_s *)object);
    }
    if ((OF(u32, 0x1310) & 0x20000) != 0 && (GAMECHAR->flags_144 & 2) != 0) {
      FUN_004fa900((GameObject_s *)object, 3, 6.0f, 0xd0);
    }
    if ((OF(u32, 0x1310) & 0x20000) != 0 && OF(u16, 0x15b0) == g_unk009364fc) {
      FUN_004fa900((GameObject_s *)object, 1, 6.0f, 0xd0);
    }
    if ((OF(u32, 0x130c) & 0x8000000) != 0 && OF(char *, 0x9a8) != NULL) {
      char *target = OF(char *, 0x9a8);
      nuvec_s *origin = (nuvec_s *)FUN_0042f3a0((Unk42f3a0 *)object);
      f32 length = NuVecDist((nuvec_s *)(target + 0x80), origin, &position);
      NuLgtLaser(testlaser_type, testlaser_sizew, testlaser_sizel,
                 testlaser_sizewab, origin, &position, 0xff808040u,
                 testlaser_endw, length);
    }
    if (drawn && (OF(Unk004d6360CharData *, 0x54)->model_flags & 8) != 0 &&
        OF(f32, 0x11d8) == 1.0f) {
      i32 blade;
      for (blade = 0; blade < 4; ++blade) {
        if (GetBladeJoints((JObj *)object, joints, blade, NULL) != 0) {
          i32 effect;
          i32 count;
          points[0] = LOCATOR_POS(joints[0]);
          points[1] = LOCATOR_POS(joints[1]);
          if (OF(i8, 0x1330 + blade) != -1 && OF(u8, 0x9db) == 5 &&
              (OF(u8, 0x9e4) & 4) == 0 && (OF(u8, 0x9e4) & 8) == 0 &&
              (OF(u8, 0x9e4) & 0x10) == 0 &&
              (OF(u8, 0x9d4) == 2 || OF(u8, 0x9d4) == 6)) {
            i32 index;
            if (OF(u8, 0x9d4) == 6) {
              index = BladeTab[OF(i8, 0x1330 + blade)].hit_effect;
            } else {
              index = BladeTab[OF(i8, 0x1330 + blade)].effect_6;
            }
            effect = DEBRIS_EFFECT(index);
            if (effect != -1) {
              count = ParticlesPerSecond(100.0f, FRAMETIME);
              if (count > 0) {
                value = qrand() * (1.0f / 65535.0f);
                point.x = points[0].x + (points[1].x - points[0].x) * value;
                point.y = points[0].y + (points[1].y - points[0].y) * value;
                point.z = points[0].z + (points[1].z - points[0].z) * value;
                AddVariableShotDebrisEffect(effect, &point, count, 0, 0);
              }
            }
          }
          if ((OF(u8, 0x1fc) & 0x80) != 0) {
            i32 hit = 0;
            i32 side;
            for (side = 0; side < 2; ++side) {
              i32 other = 1 - side;
              NuVecSub(&delta, &points[other], &points[side]);
              if (NewRayCastScaleYMask(&points[side], &delta, 0.0f, 1.0f, 0,
                                       g_unk009623b4 | 0x1f) != 0) {
                f32 fraction = NewRayCastGetTOFI();
                point.x = points[side].x +
                          (points[other].x - points[side].x) * fraction;
                point.y = points[side].y +
                          (points[other].y - points[side].y) * fraction;
                point.z = points[side].z +
                          (points[other].z - points[side].z) * fraction;
                effect = OF(i8, 0x1334) == -1
                             ? -1
                             : BladeTab[OF(i8, 0x1334)].effect_8;
                if (effect != -1) {
                  effect = DEBRIS_EFFECT(effect);
                  if (effect != -1) {
                    count = ParticlesPerSecond(50.0f, FRAMETIME);
                    if (count > 0) {
                      AddVariableShotDebrisEffect(effect, &point, count, 0, 0);
                    }
                  }
                }
                hit = 1;
              }
            }
            if (hit && g_unk009cb094 <= 0.0f && OF(u8, 0x39) == 0 &&
                OF(u8, 0x9db) != 5 && OF(u8, 0x9db) != 0x10 &&
                OF(u8, 0x9db) != 0xd && OF(u8, 0x9db) != 0xe &&
                !Jump_CheckFlags((FlagView *)object)) {
              FUN_005a0300(GameAudio_GetSfxId(0x57), object, &point, 1);
              g_unk009cb094 = (qrand() * (1.0f / 65535.0f)) * 0.3f + 0.3f;
              if (GetMenuID() == -1) {
                NewRumble(*OF(nupad_s **, 0x112c),
                          (qrand() * (1.0f / 65535.0f)) * 0.2f + 0.2f, 0);
              }
            }
          }
        }
      }
    }
    if (g_unk00aca574 != 0 && (OF(i8, 0x24c) == 0 || OF(i8, 0x24c) == 1)) {
      i32 index = OF(i8, 0x24c);
      if (OF(u16, 0x15b0) == g_unk009363c4 && (OF(u8, 0x1fc) & 0x80) != 0 &&
          (OF(u8, 0x1310) & 0x20) != 0 && POI(4) != NULL &&
          OF(f32, 0xa8) == 1.0f) {
        if (g_unk0093a4c4[index] == -1) {
          AddDebrisEffect(&g_unk0093a4c4[index], DEBRIS_EFFECT(124), 0.0f, 0.0f,
                          0.0f);
        } else {
          matrix = LOCATOR(2);
          NuMtxPreRotateX(&matrix, 0x4000);
          DebrisPosOrientationMtx(g_unk0093a4c4[index], &matrix);
        }
      } else {
        DebFreeInstantly(&g_unk0093a4c4[index]);
      }
    }
    if (OF(f32, 0x1278) > 0.0f && OF(u8, 0x257) == 0) {
      value = OF(f32, 0x1dc) * (0.5 + qrand() * (1.0f / 65535.0f) * 0.5);
      u16 angle = (u16)qrand();
      position.x = OF(f32, 0x5c) + value * NuSinApprox(angle);
      position.y = (OF(f32, 0x60) + OF(f32, 0x1524) * OF(f32, 0xa8)) + 0.05f;
      position.z = OF(f32, 0x64) + value * NuSinApprox(angle + 0x4000);
      FUN_0048b7b0((char *)WORLD, &position);
    }
    if ((OF(u8, 0x1fc) & 0x80) != 0) {
      i32 joint;
      for (joint = 0; joint < 20; ++joint) {
        if ((GAMECHAR->spark_joints & (1 << joint)) != 0 &&
            POI(joint) != NULL) {
          AddVariableShotDebrisEffectTimed1(DEBRIS_EFFECT(119),
                                            &LOCATOR_POS(joint), 50, FRAMETIME,
                                            0, 0, NULL);
        }
      }
    }
    if (g_unk00aca588 != 0 && OF(u8, 0x9db) == 0x4b && OF(u8, 0x253) != 0 &&
        OF(f32, 0x220) != 2000000.0 && (OF(u8, 0x1310) & 0x20) != 0) {
      i32 count = 0;
      i32 joint = GAMECHAR->foot_joints[0];
      i32 index;
      if (joint != -1 && POI(joint) != NULL) {
        points[count++] = LOCATOR_POS(joint);
      }
      joint = GAMECHAR->foot_joints[1];
      if (joint != -1 && POI(joint) != NULL) {
        points[count++] = LOCATOR_POS(joint);
      }
      if (count == 0) {
        points[0].x =
            OF(f32, 0x5c) - NuSinApprox(OF(u16, 0x246)) * OF(f32, 0x1dc);
        points[0].y = OF(f32, 0x220);
        points[0].z = OF(f32, 0x64) -
                      NuSinApprox(OF(u16, 0x246) + 0x4000) * OF(f32, 0x1dc);
        count = 1;
      }
      rate = (f32)(OF(i8, 0x24c) != -1 ? 100 : 50);
      if (OF(u8, 0x9db) != 0x2a) {
        rate *= OF(f32, 0x1254);
      }
      for (index = 0; index < count; ++index) {
        NUMTX orientation;
        NuMtxSetRotationX(&orientation, 0x4000);
        NuMtxRotateY(&orientation, OF(u16, 0x246));
        AddVariableShotDebrisEffectTimed5(
            DEBRIS_EFFECT(94), &points[index], NULL, (nuvec_s *)(object + 0x68),
            (i32)rate, FRAMETIME, &orientation, NULL, 20000, 0);
      }
    }
    if (OF(u8, 0x24d) != 0 && (GAMECHAR->flags_13c & 0x200000) != 0) {
      i32 count;
      i32 effect;
      i32 index;
      Unk631040((Unk631040Obj *)object, NULL, corners);
      if ((GAMECHAR->flags_14c & 0x100) != 0) {
        NuVecAdd(&points[0], &corners[2], &corners[3]);
        NuVecScale(&points[0], &points[0], 0.5f);
        count = 1;
      } else {
        points[0] = corners[2];
        points[1] = corners[3];
        count = 2;
      }
      if (OF(u8, 0x24f) == 6) {
        effect = g_unk00aca574 != 0 ? 0x5d : 0x60;
      } else if (OF(u8, 0x251) == 0x10 && WORLD->area != NULL &&
                 (*(u32 *)(WORLD->area + 0x7c) & 0x180001) == 1) {
        effect = g_unk00aca574 != 0 ? 0x5e : 0x61;
      } else {
        effect = g_unk00aca574 != 0 ? 0x5c : 0x5f;
      }
      if (OF(u8, 0x9db) == 0x70) {
        rate = 50.0f;
      } else {
        rate = (f32)(abs(RotDiff(OF(u16, 0x15aa), OF(u16, 0x246))) /
                     (f32)(FRAMETIME * 32768.0) * 50.0);
        if (rate < 10.0f) {
          rate = 10.0f;
        } else if (rate > 50.0f) {
          rate = 50.0f;
        }
        rate = *(f32 *)(OF(char *, 0x112c) + 0x28) / GAMECHAR->run_speed * rate;
        if (count == 2) {
          rate = (f32)(rate * 0.5);
        }
      }
      for (index = 0; index < count; ++index) {
        AddVariableShotDebrisEffectTimed1(DEBRIS_EFFECT(effect), &points[index],
                                          (i32)rate, FRAMETIME, 0, 0, NULL);
      }
    }
  }
}

struct PlayerPad {
  u32 pad0;
  u32 lo;
  u32 hi;
};
// GLOBAL: LEGOBATMAN 0x0095f728
extern u32 g_unk0095f728;
// GLOBAL: LEGOBATMAN 0x0095f72c
extern u32 g_unk0095f72c;
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 g_unk00aca574;
// GLOBAL: LEGOBATMAN 0x00936458
extern u16 g_unk00936458;
// GLOBAL: LEGOBATMAN 0x0093642c
extern u16 g_unk0093642c;
// GLOBAL: LEGOBATMAN 0x00936f80
extern char g_unk00936f80[];
// GLOBAL: LEGOBATMAN 0x00937100
extern char g_unk00937100[];
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x009ca88c
extern char *g_unk009ca88c;
// GLOBAL: LEGOBATMAN 0x009cb0a8
extern void (*g_unk009cb0a8)(GameObject_s *object);
// GLOBAL: LEGOBATMAN 0x009cb0c0
extern i32 g_unk009cb0c0;
// GLOBAL: LEGOBATMAN 0x00aca580
extern i32 g_unk00aca580;
struct VehCharData {
  char pad0[0x13c];
  u32 flags; // 0x13c
  char pad140[0x240 - 0x140];
};
// GLOBAL: LEGOBATMAN 0x00acb82c
extern VehCharData *g_unk00acb82c;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern char *Player[8];
struct VehJoint {
  f32 rotation_x, rotation_y, rotation_z;
  char pad0c[0x24];
  u8 joint_index; // 0x30
  u8 flags;       // 0x31
  char pad32[2];
};

struct GRAPPLE;
struct Unk415bc0Obj;
struct Unk43d5b0;
i32 Techno_FindOperator(void *object, PlayerPad **pad, GameObject_s **out);
void KeepWeaponOut(GameObject_s *o);
void FUN_0042de40(GameObject_s *o);
f32 FUN_004b8940(GameObject_s *o, i32 a);
void FUN_004cffa0(GameObject_s *o, i32 a, f32 b, f32 c, i32 d);
void FUN_005051d0(char *self);
void FUN_004bd420(GameObject_s *o, i32 jump_pressed, i32 jump_held,
                  PlayerPad *pad, i32 allow_loop);
void FUN_004bdc20(GameObject_s *o, i32 a, PlayerPad *pad);
void FUN_004cdef0(GameObject_s *o, i32 a, f32 range);
i32 FUN_004fb660(GameObject_s *o, i32 alt);
void FUN_004cc1e0(GameObject_s *o, i32 pressed, f32 time);
i32 Cheat_IsOn(void *cheat);
void TractorBeamCode(GameObject_s *o);
void FUN_0065cc60(GameObject_s *o);
void FUN_005e5850(GameObject_s *o, void *w);
void FUN_004fe0c0(GameObject_s *o, i32 held, f32 time);
void FUN_005d0400(GameObject_s *o);
void FUN_00631120(GameObject_s *o);
void FUN_004317e0(GameObject_s *o, f32 dt);
void FUN_004c2340(GameObject_s *o, u32 a, u32 b, i32 c, i32 d, f32 e);
void FUN_00675b60(GameObject_s *o, i32 a, i32 b, i32 c);
void EngineNoiseCode(GameObject_s *o, i32 flag, i32 amount);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
void AddVariableShotDebrisEffect(i32 effect, nuvec_s *position, i32 count,
                                 i16 z_rotation, i16 y_rotation);
i32 GCData_GetSfxId(i32 index);
void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32);
i32 RotDiff(u16 current, u16 target);
GRAPPLE *DynamicGrapple_Attach(void *object, u8 value);
i32 FUN_005de070(void *w, GameObject_s *o);
void FUN_004c5300(GameObject_s *o);

// Stand-in for 0x4bf320 (lives in batman/jumping_unk.cpp): gives Move_VEHICLE
// its register convention.
i32 DeactivatePlayer(GameObject_s *obj, f32 time, GameObject_s *by);
void FUN_0043d5b0(Unk43d5b0 *p);
i32 FUN_004bf140(GameObject_s *candidate, GameObject_s *object);
extern i32 g_unk00ab3648;
extern char *g_unk00ab364c;
extern i32 g_unk009cb0e4;
extern f32 Unk009612e4;
u32 Unk_004bf280(GameObject_s *candidate, GameObject_s *object);
static void FUN_004bf320(GameObject_s *go) {
  char *object = (char *)go;
  if (OF(u8, 0x9db) == 0x41) {
    if (AnimPlaying((ANIMPACKET_s *)(object + 8), OF(i16, 0x9d0), 1, 0) == 0) {
      return;
    }
    OF(f32, 0x98c) += FRAMETIME;
    OF(f32, 0x988) -= FRAMETIME;
    if (OF(f32, 0x988) <= 0.0f) {
      OF(u8, 0x9db) = 0xff;
    }
    return;
  }
  if (OF(u32, 0x1580) & 0x10) {
    if (OF(i32, 0x1158) == 0 && !(OF(u8, 0x1fc) & 0x80) &&
        Techno_FindOperator(object, 0, 0) == 0) {
      if (OF(u8, 0x9db) != 0x3e && OF(u8, 0x9db) != 0x2b &&
          OF(u8, 0x9db) != 0x4b) {
        if (OF(u8, 0x9db) == 0x17) {
          OF(f32, 0x988) = 1000000000.0f;
        } else {
          DeactivatePlayer(go, 1000000000.0f, 0);
        }
      }
    } else if (OF(u8, 0x9db) == 0x17) {
      FUN_0043d5b0((Unk43d5b0 *)object);
    }
  }
  if (OF(u8, 0x9db) != 0x17) {
    return;
  }
  f32 *playing = 0;
  if (((void **)*(char **)(OF(char *, 0x50) + 0xc))[OF(i16, 0x9d0)] != 0) {
    playing = AnimPlaying((ANIMPACKET_s *)(object + 8), OF(i16, 0x9d0), 1, 0);
    if (playing == 0) {
      return;
    }
  }
  OF(f32, 0x98c) += FRAMETIME;
  if (playing != 0) {
    if (OF(i16, 0x9d0) == 0x81) {
      f64 elapsed = OF(f32, 0x98c);
      if (AnimDuration(OF(i16, 0x15b0), 0x81, 0.0f, 0.0f, 1) <= elapsed) {
        OF(i16, 0x9d0) = 0x41;
        if (OF(f32, 0x988) != 1000000000.0) {
          OF(f32, 0x988) -= OF(f32, 0x98c);
        }
        OF(f32, 0x98c) = 0.0f;
      }
    } else {
      f64 elapsed = OF(f32, 0x98c);
      if (AnimDuration(OF(i16, 0x15b0), OF(i16, 0x9d0), 0.0f, 0.0f, 1) <=
              elapsed &&
          g_unk00aca580 == 0) {
        FUN_0043d5b0((Unk43d5b0 *)object);
        return;
      }
    }
  }
  if (OF(f32, 0x988) != 1000000000.0 && OF(f32, 0x98c) > OF(f32, 0x988)) {
    FUN_0043d5b0((Unk43d5b0 *)object);
  }
  if (!(OF(f32, 0x988) > 0.0f)) {
    return;
  }
  OF(f32, 0x988) -= FRAMETIME;
  if (!(OF(f32, 0x988) <= 0.0f)) {
    return;
  }
  f32 range;
  f32 duration;
  i32 kind;
  if (OF(u8, 0x9df) == 2) {
    kind = 2;
    range = 3.0f;
    duration = Unk009612e4;
  } else {
    if (g_unk009cb0e4 == 0 || OF(u8, 0x9df) != 1) {
      return;
    }
    kind = 1;
    range = 1.0f;
    duration = 5.0f;
  }
  range *= range;
  i32 count = 0;
  char *targets[10];
  char *candidate = g_unk00ab364c;
  for (i32 i = 0; i < g_unk00ab3648 && count < 10; ++i, candidate += 0x1640) {
    if (kind == 1) {
      if (!FUN_004bf140((GameObject_s *)candidate, go)) {
        continue;
      }
    } else if (kind == 2) {
      if (!Unk_004bf280((GameObject_s *)candidate, go)) {
        continue;
      }
    } else {
      continue;
    }
    if (NuVecDistSqr((nuvec_s *)(candidate + 0x80), (nuvec_s *)(object + 0x80),
                     0) < range) {
      targets[count++] = candidate;
    }
  }
  i32 selected;
  if (count > 1) {
    selected = qrand() / (0xffff / count + 1);
  } else if (count == 1) {
    selected = 0;
  } else {
    selected = -1;
  }
  if (selected == -1) {
    return;
  }
  char *target = targets[selected];
  if (DeactivatePlayer((GameObject_s *)target, duration, 0)) {
    target[0x9df] = (char)kind;
    *(f32 *)(target + 0x988) =
        (f32)(qrand() * (f64)(1.0f / 65535.0f) * (f64)0.3f + (f64)0.2f);
  }
}

// Stand-in for 0x4be500 (lives in batman/jumping_unk.cpp): gives Move_VEHICLE
// its register convention.
f32 FUN_004ba060(GameObject_s *go, f32 x);
static void FUN_004be500(GameObject_s *go) {
  char *object = (char *)go;
  char *pad = OF(char *, 0x112c);
  f32 speed;
  i32 i;
  if (OF(u8, 0x9db) == 0x70) {
    speed = 1.0f;
  } else {
    speed = FUN_004ba060(go, *(f32 *)(pad + 0x28));
    if (speed > 1.0f) {
      speed = 1.0f;
    }
  }
  speed = speed * 0.75 + 0.75;
  if (OF(u8, 0x9db) == 0x70) {
    speed = speed * 1.75;
  }
  OF(f32, 0x1260) =
      SeekValF(OF(f32, 0x1260), speed, OF(f32, 0x1260) < speed ? 8.0f : 3.0f);
  for (i = 0; i < 4; ++i) {
    OF(u8, 0x1264 + i) = (u8)(qrand() >> 8);
  }
}

// Stand-in for 0x4be680 (lives in batman/jumping_unk.cpp): gives Move_VEHICLE
// its register convention.
f32 FUN_004b87f0(char *p);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *difference);
void NuVecRotateX(nuvec_s *out, nuvec_s *v, i32 angle);
static void FUN_004be680(GameObject_s *go) {
  char *object = (char *)go;
  f32 hover;
  if (OF(u8, 0x9db) != 0x2c) {
    return;
  }
  hover = FUN_004b87f0(object);
  if (hover == 2000000.0) {
    hover = 0.0f;
  }
  OF(u8, 0x24f) = 0;
  switch (OF(u8, 0x9d7)) {
  case 0:
    if (OF(f32, 0x60) >= hover) {
      OF(u8, 0x9d7) = 1;
    } else {
      OF(u16, 0x244) = 0xc000;
      OF(u16, 0x248) = 0;
      OF(f32, 0x68) = OF(f32, 0x6c) = 0.0f;
      OF(f32, 0x70) =
          (f32)(*(f32 *)(*(char **)(OF(char *, 0x54) + 0x24) + 0xd4) * 0.5);
      break;
    }
  case 1:
    OF(u16, 0x244) = TurnRot(OF(u16, 0x244), 0, 0x10000, 0);
    OF(u16, 0x248) = 0;
    OF(f32, 0x68) = OF(f32, 0x6c) = 0.0f;
    OF(f32, 0x70) =
        (f32)(*(f32 *)(*(char **)(OF(char *, 0x54) + 0x24) + 0xd4) * 0.5);
    if (OF(u16, 0x244) == 0) {
      OF(u8, 0x9d7) = 2;
      OF(f32, 0x8c) = OF(f32, 0x60);
      OF(f32, 0x98c) = 0.0f;
    }
    break;
  case 2: {
    f32 time;
    f32 blend;
    OF(f32, 0x98c) += FRAMETIME;
    time = OF(f32, 0x98c);
    if (time >= 1.0f) {
      OF(u8, 0x9db) = 0xff;
      time = 1.0f;
    }
    OF(f32, 0x6c) = OF(f32, 0x68) = 0.0f;
    OF(u16, 0x248) = OF(u16, 0x244) = 0;
    OF(f32, 0x70) =
        (f32)((1.0 - time) *
                  ((f64) * (f32 *)(*(char **)(OF(char *, 0x54) + 0x24) + 0xd4) *
                   0.5) +
              (f64)time * *(f32 *)(*(char **)(OF(char *, 0x54) + 0x24) + 0xd4));
    blend =
        (f32)(1.0 -
              (1.0 + (f64)NuSinApprox(0x4000 - (i32)(time * -32768.0))) * 0.5);
    OF(f32, 0x60) = (1.0f - blend) * OF(f32, 0x8c) + blend * hover;
    break;
  }
  default:
    OF(u8, 0x9db) = 0xff;
    break;
  }
  NuVecRotateX((nuvec_s *)(object + 0x68), (nuvec_s *)(object + 0x68),
               OF(u16, 0x244));
  NuVecRotateY((nuvec_s *)(object + 0x68), (nuvec_s *)(object + 0x68),
               OF(u16, 0x246));
}

// Stand-in for 0x4cbb70 (lives in batman/move_unk.cpp): gives Move_VEHICLE its
// register convention. Shortened.
i32 FUN_00631c30(GameObject_s *o);
i32 Techno_GetFlag25(GameObject_s *o);
static void FireCode(GameObject_s *go, i32 pressed, i32 held, f32 fire_delay,
                     f32 delay_threshold) {
  char *object = (char *)go;
  nuvec_s origin;
  nuvec_s direction;
  i32 bolt_id;
  if (OF(f32, 0x1204) > 0.0f) {
    OF(f32, 0x1204) -= FRAMETIME;
  }
  if (OF(i8, 0x9db) != -1 && FUN_00631c30(go) == 0 && OF(u8, 0x9db) != 0x36 &&
      OF(u8, 0x9db) != 0x3a && OF(u8, 0x9db) != 0x4b) {
    return;
  }
  if ((delay_threshold > 0.0f && OF(f32, 0x1204) >= delay_threshold) ||
      (pressed == 0 && (held == 0 || !(OF(f32, 0x1204) <= 0.0f)))) {
    return;
  }
  bolt_id = PlayerItems_GetSlotValue(go, g_unk00961c20);
  BoltTypeKw_s *bolt = BoltType_FindByID(bolt_id, (BTWorld_s *)WORLD);
  if ((OF(u8, 0x1fc) & 0x80) != 0 || Techno_GetFlag25(go) != 0) {
    BoltSys->shoot_direction(go, &direction, bolt);
    i32 animation = OF(i16, 0x9d0);
    OF(i16, 0x9d0) = 2;
    BoltSys->shoot_origin(go, &origin);
    GameObject_s *target = TargetGameObject(go, &origin, &direction, 0.0f, 0.0f,
                                            0, 1, 0, bolt_id, 0.0f, NULL, 0);
    if (target != NULL) {
      FUN_004cb620(object, (char *)target);
    } else if (FUN_0048a980(*(void **)((char *)WORLD + 0x2b0c), WORLD, go,
                            &origin, &direction, 0.0f, 0.0f, 1, 0,
                            bolt_id) == 0) {
      void *blowup =
          FUN_005ddcd0(go, &origin, &direction, 0.0f, 0.0f, 1, 0, bolt_id, 0);
      if (blowup != NULL) {
        FUN_004cb750(go, blowup);
      } else {
        void *part =
            FUN_005f80c0(go, &origin, &direction, 0.0f, 0.0f, 1, bolt_id);
        if (part != NULL) {
          FUN_004cb7e0(go, part);
        }
      }
    }
    OF(i16, 0x9d0) = (i16)animation;
  } else if ((OF(u32, 0x1410) & 0x1000) != 0) {
    OF(u32, 0x1410) |= 0x800;
  }
  FUN_004c0be0(object, NULL, bolt_id, 3);
  OF(f32, 0x1204) = fire_delay;
  OF(u8, 0x15c4) = OF(u8, 0x15c4) == 0;
}

// Stand-in for 0x4cd690 (lives in batman/beast_unk.cpp): gives Move_VEHICLE
// its register convention.
struct CollectEntry_s;
i32 InCollectList_Index(i32 id, CollectEntry_s *list, i32 count);
struct EXPLOSION;
EXPLOSION *AddExplosion(nuvec_s *position, float radius, float strength,
                        GameObject_s *object, i32 effect, i32 flags, i32 b);
void NewRumbleAllPlayers(float strength, float duration, i32 frames, i32);
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, NUVEC *source);
void GameCam_NewShake(GAMECAMERA_s *camera, float amount, float duration,
                      float speed);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void PlaySfxAndSetVolume(char *name, nuvec_s *position, f32 volume);
struct CHEAT_s {
  char *name;
  u32 pad4;
  u64 flags;
};
extern CHEAT_s g_unk00936f10[];
extern f32 AreaPickupScale;
extern const f32 g_unk008514cc;
static void SmartBombCode(GameObject_s *go) {
  char *object = (char *)go;
  if (!Cheat_IsOn(&g_unk00936f10[22]) || (OF(u8, 0x1fc) & 0x80) == 0 ||
      (*(u32 *)(OF(char *, 0x54) + 4) & 0x2000) == 0 ||
      InCollectList_Index(OF(i16, 0x15b0), 0, 0) == -1) {
    OF(f32, 0x11e8) = 0.0f;
    return;
  }
  if (OF(f32, 0x11e8) == 0.0f) {
    if ((OF(PlayerPad *, 0x112c)->hi & g_unk0095f730) != 0)
      OF(f32, 0x11e8) += FRAMETIME;
    return;
  }
  if ((OF(PlayerPad *, 0x112c)->lo & g_unk0095f730) == 0)
    return;
  i32 old_phase = (i32)((f64)OF(f32, 0x11e8) / (f64)0.2f);
  OF(f32, 0x11e8) += FRAMETIME;
  if (OF(f32, 0x11e8) >= 2.0f) {
    OF(f32, 0x11e8) = 0.0f;
    AddExplosion((nuvec_s *)(object + 0x80), (f32)((f64)AreaPickupScale * 7.5),
                 1.0f, 0, -1, 0x4021, -1);
    NewRumbleAllPlayers(1.0f, g_unk008514cc, 0, 0);
    f32 sign = qrand() < 0x8000 ? -1.0f : 1.0f;
    GameCam_Judder(GameCam, (f32)((f64)sign * 1.5), 2, 0);
    GameCam_NewShake(GameCam, 2.0f, 1.0f, 1.0f);
    GameAudio_PlaySfx(0x83, 0, 0, 0);
  } else {
    PlaySfxAndSetVolume("JForceUse", 0,
                        (f32)((f64)OF(f32, 0x11e8) * 3.0 * 0.5));
    if ((i32)((f64)OF(f32, 0x11e8) / (f64)0.2f) != old_phase)
      NewBuzzFrames((u32 *)OF(PlayerPad *, 0x112c), 2, 0);
  }
}

// Stand-in for 0x4cd9a0 (lives in batman/beast_unk.cpp): gives Move_VEHICLE
// its register convention.
void ObjHitObj(void *a, void *b, i32 c, i32 d, i32 e, i32 f);
static void FUN_004cd9a0(GameObject_s *go) {
  char *object = (char *)go;
  if (OF(i8, 0x15c7) > 1) {
    if (OF(i32, 0x1158) != 0 && OF(u8, 0x24c) == 0xff) {
      u8 mask = 0x80;
      for (i32 i = 0; i < 2; i++) {
        char *p = Player[i];
        if (p != 0 && (*(u8 *)(p + 0x1fc) & mask) &&
            *(i32 *)(p + 0x1158) != 0 &&
            (*(u64 *)(p + 0x1f0) & OF(u64, 0x1e8)) != 0) {
          if (OF(f32, 0x154c) <= 0.0f) {
            ObjHitObj(p, object, 1, 1, 0, 1);
          }
        }
      }
    }
    return;
  }
  i32 effect =
      *(i32 *)(*(char **)(*(char **)((char *)WORLD + 0x138) + 8) + 0x12c);
  if (effect != -1) {
    i32 n = ParticlesPerSecond(5.0f, FRAMETIME);
    while (n > 0) {
      f32 r = (f32)qrand() * 1.5259021893143654e-05;
      nuvec_s pos;
      pos.x = (OF(f32, 0x98) - OF(f32, 0x80)) * r + OF(f32, 0x80);
      pos.y = (OF(f32, 0x9c) - OF(f32, 0x84)) * r + OF(f32, 0x84);
      pos.z = (OF(f32, 0xa0) - OF(f32, 0x88)) * r + OF(f32, 0x88);
      AddVariableShotDebrisEffect(effect, &pos, 1, 0, 0);
      n--;
    }
  }
}

#define VEH_DATA (*(char **)(OF(char *, 0x54) + 0x24))

static inline i32 VehPlayerSfxBits(char *object) {
  if ((OF(u8, 0x1fc) & 0x80) && (OF(u8, 0x24c) == 0 || OF(u8, 0x24c) == 1)) {
    return 1 << OF(u8, 0x24c);
  }
  return 0;
}

#define VEH_JOINT ((VehJoint *)(object + 0x1470))

// from saga-pc legogame/move.cpp
// FUNCTION: LEGOBATMAN 0x004d7ae0
void Move_VEHICLE(GameObject_s *go) {
  char *object = (char *)go;
  PlayerPad *pad = OF(PlayerPad *, 0x112c);
  Techno_FindOperator(go, &pad, NULL);
  KeepWeaponOut(go);
  FUN_0042de40(go);
  if (OF(u32, 0x130c) & 0x20) {
    return;
  }
  if (!(*(u32 *)(VEH_DATA + 0x144) & 0x20000)) {
    f32 hover;
    if (*(f32 *)(VEH_DATA + 0xbc) > 0.0f) {
      hover = FUN_004b8940(go, 0);
      if (hover != 0.0f || g_unk009cb0c0 != 0) {
        FUN_004cffa0(go, 0, hover, 10.0f, 0);
        goto gravity_done;
      }
    }
    hover = OF(u8, 0x9db) != 0x17 ? *(f32 *)(VEH_DATA + 0xbc) : 0.0f;
    FUN_004cffa0(go, 0, hover, 8.0f, 0);
  gravity_done:
    if ((*(u32 *)(VEH_DATA + 0x14c) & 0x100) && OF(f32, 0x6c) > 0.0f &&
        OF(f32, 0x21c) != 2000000.0 &&
        (OF(u8, 0x9db) != 0x70 || !(OF(u32, 0x9e4) & 0x200) ||
         !(OF(u32, 0x9e4) & 0x40))) {
      f32 height = OF(f32, 0x1524) * OF(f32, 0xa8) + OF(f32, 0x60);
      height -= OF(f32, 0x21c);
      if (height > 0.75f) {
        OF(f32, 0x6c) = 0.0f;
      } else {
        OF(f32, 0x6c) *= 1.0 - height / 0.75;
      }
    }
  }
  FUN_004bf320(go);
  if (OF(u16, 0x15b0) == g_unk00936458 &&
      *(char **)((char *)WORLD + 0x12c) == g_unk009ca88c) {
    FUN_005051d0(object);
  }
  if ((*(f32 *)(VEH_DATA + 0xbc) > 0.0f || g_unk00aca574 != 0) &&
      !(*(u32 *)(VEH_DATA + 0x13c) & 0x10000)) {
    FUN_004bd420(go, pad->hi & g_unk0095f728, pad->lo & g_unk0095f728, pad, 1);
    FUN_004bdc20(go, 0, pad);
    FUN_004cdef0(go, 0, 225.0f);
  }
  if ((*(u32 *)(OF(char *, 0x54) + 4) & 0x10000000) &&
      !(*(u32 *)(VEH_DATA + 0x144) & 0x4000)) {
    if (*(u32 *)(VEH_DATA + 0x144) & 2) {
      FUN_004fb660(go, 0);
    } else {
      FireCode(go, pad->hi & g_unk0095f72c, pad->lo & g_unk0095f72c, 0.2f,
               0.1f);
    }
  }
  if (*(u32 *)(VEH_DATA + 0x13c) & 0x400) {
    FUN_004cc1e0(go, pad->hi & g_unk0095f730, 0.5f);
  }
  if (WORLD->area != NULL && (*(u8 *)(WORLD->area + 0x7c) & 1) &&
      (OF(u8, 0x1fc) & 0x80) &&
      (Cheat_IsOn(g_unk00937100) || OF(f32, 0x1278) > 0.0f)) {
    TractorBeamCode(go);
  }
  FUN_004be500(go);
  FUN_004be680(go);
  FUN_0065cc60(go);
  FUN_005e5850(go, WORLD);
  FUN_004fe0c0(go, pad->lo & g_unk0095f730, 0.5f);
  SmartBombCode(go);
  FUN_005d0400(go);
  FUN_00631120(go);
  FUN_004317e0(go, FRAMETIME);
  f32 time = (OF(u8, 0x1fc) & 0x80) ? 1.0f : 2.0f;
  FUN_004c2340(go, pad->hi & g_unk0095f72c, 0, 0, 1, time);
  FUN_00675b60(go, 0, 0, 0);
  f32 volume = 0.0f;
  i32 deactivated = OF(u8, 0x9db) == 0x17;
  if (*(u32 *)(VEH_DATA + 0x14c) & 0x20) {
    volume = OF(f32, 0x22c) / *(f32 *)(VEH_DATA + 0xb0);
  } else if (!deactivated) {
    if (OF(u8, 0x1fc) & 0x80) {
      volume = NuFabs(OF(f32, 0x1254));
    } else {
      volume = OF(f32, 0x228) / *(f32 *)(VEH_DATA + 0xb0);
    }
  }
  EngineNoiseCode(go, deactivated, (i32)volume);
  if (((((OF(u32, 0x1fc) >> 7) & 1) && OF(i8, 0x15c7) == 1) ||
       (((OF(u32, 0x1fc) >> 7) & 1) == 0 && OF(i8, 0x15c7) < 2)) &&
      *(u8 *)(VEH_DATA + 0x22b) == 5 &&
      !(*(u32 *)(OF(char *, 0x54) + 4) & 0x4000000)) {
    i32 effect =
        *(i32 *)(*(char **)(*(char **)((char *)WORLD + 0x138) + 8) + 0x44c);
    if (effect != -1) {
      i32 count = ParticlesPerSecond(50.0f, FRAMETIME);
      while (count > 0) {
        nuvec_s position;
        volume = (f32)(qrand() * (f64)(1.0f / 65535.0f));
        position.x = OF(f32, 0x80) + (OF(f32, 0x98) - OF(f32, 0x80)) * volume;
        position.y = OF(f32, 0x84) + (OF(f32, 0x9c) - OF(f32, 0x84)) * volume;
        position.z = OF(f32, 0x88) + (OF(f32, 0xa0) - OF(f32, 0x88)) * volume;
        AddVariableShotDebrisEffect(effect, &position, 1, 0, 0);
        --count;
      }
    }
  }
  if ((OF(u8, 0x1fc) & 0x80) && Cheat_IsOn(g_unk00936f80) &&
      ((pad->hi & g_unk0095f730) ||
       (!g_unk00aca574 && (pad->hi & g_unk0095f72c)))) {
    i32 sfx = GCData_GetSfxId(OF(i16, 0x15b0));
    if (sfx != -1) {
      GameAudio_PlaySfxById(sfx, (nuvec_s *)(object + 0x80),
                            VehPlayerSfxBits(object), 0);
    }
  }
  if (g_unk00acb82c[OF(i16, 0x15b0)].flags & 0x100000) {
    VEH_JOINT[0].rotation_x = 0.0f;
    VEH_JOINT[0].joint_index = 0;
    VEH_JOINT[0].flags = 1;
    VEH_JOINT[0].rotation_y =
        (f32)(-((f64)RotDiff(OF(u16, 0x15aa), OF(u16, 0x246)) *
                9.58738019107841e-05 / (6.0 * (f64)FRAMETIME)));
    VEH_JOINT[0].rotation_z = 0.0f;
    VEH_JOINT[1] = VEH_JOINT[0];
    VEH_JOINT[1].joint_index = 1;
    OF(u8, 0x15c5) = 2;
  }
  if (OF(u8, 0x24c) == 0xff && (*(u32 *)(VEH_DATA + 0x13c) & 0x40) &&
      (*(u8 *)(VEH_DATA + 0x148) & 0x80)) {
    DynamicGrapple_Attach(go, 0);
  }
  if (OF(u16, 0x15b0) == g_unk0093642c) {
    FUN_004cd9a0(go);
  }
  if (FUN_005de070(WORLD, go) != 0 && g_unk009cb0a8 != NULL) {
    g_unk009cb0a8(go);
  }
  FUN_004c5300(go);
}
#undef VEH_JOINT
#undef VEH_DATA
static void ForcePushed_MoveCode(GameObject_s *go);
static void BeastStartFallCode(GameObject_s *go);
void FUN_004be910(GameObject_s *o);
void FUN_005f9b90(GameObject_s *o);
void FUN_00631960(GameObject_s *o);
void FUN_004c9e70(GameObject_s *o);
void FUN_004ccf50(GameObject_s *o);
void FUN_005d0dd0(GameObject_s *o, u32 a, u32 b, i32 c, u32 d, u32 e, i32 f);
void FUN_00645f20(void *w, GameObject_s *o);
void FUN_006386f0(char *object, i32 flag);
i32 NuAtan2D(f32 x, f32 z);
extern "C" f32 *_AnimPlaying(void *packet, i32 anim, i32 target, i32 source);
extern i32 g_unk00ac7454;
// GLOBAL: LEGOBATMAN 0x00965498
extern i32 g_unk00965498;
// GLOBAL: LEGOBATMAN 0x0095f734
extern u32 g_unk0095f734;

// Stand-in for 0x4bfd50 (lives in batman/jumping_unk.cpp): gives the movement
// functions here its register convention.
static void BeastCrushCode(GameObject_s *go) {
  char *object = (char *)go;
  if (OF(u8, 0x9db) != 0x3f) {
    return;
  }
  OF(f32, 0x98c) -= FRAMETIME;
  if (OF(f32, 0x98c) <= 0.0f) {
    OF(u8, 0x9db) = 0xff;
    if (OF(u32, 0x9e4) & 0x40) {
      return;
    }
  } else {
    f32 *frame =
        AnimPlaying((ANIMPACKET_s *)(object + 8), OF(i16, 0x9d0), 1, 0);
    if (frame == NULL) {
      return;
    }
    f32 event = AnimListFrame(OF(CHARACTERMODEL_s *, 0x50), OF(i16, 0x9d0), 0);
    if (!(event >= 1.0f && *frame >= event)) {
      return;
    }
  }
  if (OF(void *, 0x9a8) != NULL) {
    KillGameObject(OF(void *, 0x9a8), 2, 0);
  }
  OF(u32, 0x1310) &= ~4;
  OF(u32, 0x9e4) |= 0x40;
}

// Stand-in for 0x4bfa00 (lives in batman/jumping_unk.cpp): gives the movement
// functions here its register convention.
static void FUN_004bfa00(GameObject_s *go) {
  char *o = (char *)go;
  f32 previous;
  f32 time;
  char *target;
  i16 animation;
  if (*(u8 *)(o + 0x9db) != 0x38) {
    return;
  }
  previous = *(f32 *)(o + 0x98c);
  time = *(f32 *)(o + 0x98c) + FRAMETIME;
  *(f32 *)(o + 0x98c) = time;
  if (*(f32 *)(o + 0x998) <= time ||
      ((animation = *(i16 *)(o + 0x9d0)) != 0x1f &&
       *(char **)(o + 0x9a8) == NULL)) {
    goto clear;
  }
  target = *(char **)(o + 0x9a8);
  if (target == NULL || (*(u8 *)(o + 0x9e4) & 0x40) != 0) {
    return;
  }
  if (((void **)*(char **)(*(char **)(o + 0x50) + 0xc))[animation] != NULL) {
    f32 *frame = _AnimPlaying(o + 8, animation, 1, 0);
    f32 start;
    f32 end;
    if (frame == NULL) {
      return;
    }
    start =
        AnimListFrame(*(CHARACTERMODEL_s **)(o + 0x50), *(i16 *)(o + 0x9d0), 1);
    if (!(start >= 1.0f)) {
      return;
    }
    if (!(*frame >= start)) {
      return;
    }
    end =
        AnimListFrame(*(CHARACTERMODEL_s **)(o + 0x50), *(i16 *)(o + 0x9d0), 2);
    if (!(end >= 1.0f)) {
      return;
    }
    if (!(*frame <= end)) {
      return;
    }
  } else {
    f32 halfway = (f32)(*(f32 *)(o + 0x998) * 0.5);
    if (!(previous < halfway)) {
      return;
    }
    if (!(halfway <= time)) {
      return;
    }
  }
  i32 joint = *(i8 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x1ec);
  if (*(u8 *)(o + 0x258) != 0 && joint != -1 &&
      *(void **)(*(char **)(o + 0x50) + 0x14 + joint * 4) != NULL &&
      NuVecDistSqr((nuvec_s *)(o + 0xbc8 + joint * 0x40),
                   (nuvec_s *)(target + 0x80), NULL) > (f64)(0.7f * 0.7f)) {
    return;
  }
  if ((*(u32 *)(*(char **)(*(char **)(target + 0x54) + 0x24) + 0x13c) &
       0x8000) == 0) {
    *(u32 *)(o + 0x9e4) |= 0x40;
    GameAudio_PlaySfx(0x6d, (nuvec_s *)(target + 0x80), 0, 0);
    g_unk00ac7454 = 1;
    ObjHitObj(go, target, 2, 0, 0, 1);
    u16 angle = (u16)NuAtan2D(*(f32 *)(target + 0x80) - *(f32 *)(o + 0x80),
                              *(f32 *)(target + 0x88) - *(f32 *)(o + 0x88));
    nuvec_s direction;
    time = *(f32 *)(*(char **)(*(char **)(target + 0x54) + 0x24) + 0xac);
    direction.x = NuSinApprox(angle);
    direction.z = NuSinApprox(angle + 0x4000);
    *(f32 *)(target + 0x68) = direction.x * time + *(f32 *)(target + 0x68);
    *(f32 *)(target + 0x70) = time * direction.z + *(f32 *)(target + 0x70);
  }
  return;
clear:
  *(u8 *)(o + 0x9db) = 0xff;
}

// FUNCTION: LEGOBATMAN 0x004d8380
void Move_BEAST(GameObject_s *go) {
  char *object = (char *)go;
  FUN_0042de40(go);
  if (!(OF(u8, 0x130c) & 0x20)) {
    if (OF(u8, 0x9db) == 0x73) {
      f32 time = OF(f32, 0x98c) - FRAMETIME;
      OF(f32, 0x98c) = time;
      if (time <= 0.0f) {
        OF(u8, 0x9db) = 0xff;
      }
    }
    FUN_004cffa0(go, 0, 0.0f, 8.0f, 0);
    KeepWeaponOut(go);
    FUN_004be910(go);
    FUN_0065cc60(go);
    FUN_005f9b90(go);
    FUN_00631960(go);
    ForcePushed_MoveCode(go);
    FUN_004c9e70(go);
    if (g_unk00965498 != 0) {
      FUN_006386f0(object, OF(PlayerPad *, 0x112c)->hi & g_unk0095f728);
    } else {
      FUN_006386f0(object, OF(PlayerPad *, 0x112c)->hi & g_unk0095f734);
    }
    FUN_004bf320(go);
    FUN_004317e0(go, FRAMETIME);
    BeastStartFallCode(go);
    BeastCrushCode(go);
    FUN_004bfa00(go);
    f32 time = (OF(u8, 0x1fc) & 0x80) ? 1.0f : 2.0f;
    FUN_004c2340(go, OF(PlayerPad *, 0x112c)->hi & g_unk0095f72c, 0, 0, 1,
                 time);
    FUN_004ccf50(go);
    FUN_00675b60(go, 0, 0, 0);
    EngineNoiseCode(go, OF(u8, 0x9db) == 0x17,
                    (i32) * (f32 *)(OF(char *, 0x112c) + 0x28));
    FUN_00645f20(WORLD, go);
    PlayerPad *pad = OF(PlayerPad *, 0x112c);
    FUN_005d0dd0(go, pad->hi & g_unk0095f728, pad->lo & g_unk0095f728, 0x80, 0,
                 0, -1);
    FUN_005de070(WORLD, go);
  }
}

void FUN_00500590(void *w, GameObject_s *o, u32 a, f32 b);
// GLOBAL: LEGOBATMAN 0x00943454
extern f32 g_unk00943454;

// FUNCTION: LEGOBATMAN 0x004d85a0
void Move_CANNON(GameObject_s *go) {
  char *object = (char *)go;
  KeepWeaponOut(go);
  f32 hover = OF(u8, 0x9db) == 0x17
                  ? 0.0f
                  : *(f32 *)(*(char **)(OF(char *, 0x54) + 0x24) + 0xbc);
  ApplyGravity(go, NULL, hover, 8.0f, NULL);
  FUN_004bf320(go);
  FUN_004317e0(go, FRAMETIME);
  FUN_00500590(WORLD, go,
               (g_unk0095f730 | g_unk0095f72c) & OF(PlayerPad *, 0x112c)->lo,
               10.0f);
  if ((OF(u8, 0x140c) & 0x80) != 0) {
    char *bolt = (char *)BoltType_FindByID(
        PlayerItems_GetSlotValue(go, g_unk00961c20), (BTWorld_s *)WORLD);
    if (bolt != 0 && ((*(u64 *)(bolt + 0x58) & 0x80000000) != 0 ||
                      (*(u64 *)(bolt + 0x58) & 0x40000000000) != 0)) {
      FireCode(go,
               OF(PlayerPad *, 0x112c)->hi & (g_unk0095f730 | g_unk0095f72c),
               OF(PlayerPad *, 0x112c)->lo & (g_unk0095f730 | g_unk0095f72c),
               g_unk00943454, g_unk00943454);
    } else {
      FireCode(go, OF(PlayerPad *, 0x112c)->hi & g_unk0095f72c, 0, 0.4f, 0.4f);
    }
  }
  FUN_00675b60(go, 0, 0, 0);
  if (*(f32 *)(OF(char *, 0x112c) + 0x28) > 0.0f) {
    if (abs(RotDiff(OF(u16, 0x15aa), OF(u16, 0x246))) > FRAMETIME * 910.0) {
      PlaySfx("R2Move", (nuvec_s *)(object + 0x80));
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004d87c0
void Move_DRAGBOMB(GameObject_s *object) {
  char *o = (char *)object;
  WORLDINFO_s *wi = WorldInfo_CurrentlyActive();
  DropInOutCode(object);
  if (*(u32 *)(o + 0x130c) & 0x20) {
    return;
  }
  if (WORLD->area == AREA_9ca8e8 || WORLD->area == AREA_9ca928 ||
      WORLD->area == AREA_9ca900 ||
      (WORLD->area == AREA_9ca938 && *(u8 *)(o + 0x9db) == 0xff)) {
    f32 a;
    f32 b;
    a = (*(f32 *)(o + 0x188) - *(f32 *)(o + 0x17c)) * Unk_0065c5b0(o) +
        *(f32 *)(o + 0x17c);
    a = *(f32 *)(o + 0x968) + a;
    if (WORLD->area != AREA_9ca938) {
      b = *(f32 *)(o + 0x220);
    } else {
      b = 0.5f;
    }
    if (b < 200.0) {
      *(f32 *)(o + 0x1444) = (b - a) * 3.0;
    }
    *(f32 *)(o + 0x6c) =
        SeekValF(*(f32 *)(o + 0x6c), *(f32 *)(o + 0x1444), 10.0f);
  } else {
    ApplyGravity(object, 0, 0.0f, 0.0f, 0);
  }
  if (!(*(u32 *)(o + 0x1414) & 0x1000)) {
    char *p = FUN_005de890(wi, (nuvec_s *)(o + 0x5c), 5.99f, 0);
    if (p && (*(u32 *)(p + 0xa4) & 0x4000000)) {
      nuvec_s d;
      nuvec_s t;
      t = *(nuvec_s *)(p + 0x58);
      NuVecSub(&d, &t, (nuvec_s *)(o + 0x5c));
      NuVecNorm(&d, &d);
      NuVecScale(&d, &d, 50.0f);
      *(f32 *)(o + 0x68) =
          SeekValF(*(f32 *)(o + 0x68), d.x,
                   *(f32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0xd8));
      *(f32 *)(o + 0x70) =
          SeekValF(*(f32 *)(o + 0x70), d.z,
                   *(f32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0xd8));
      if (NuVecDistSqr(&t, (nuvec_s *)(o + 0x80), 0) < 0.5f) {
        KillGameObject(object, 2, 0);
      }
    }
  }
  if (*(i16 *)(o + 0x24a) != -1 && *(u8 *)(o + 0x9db) != 0xff) {
    KillGameObject(object, 2, 0);
  }
  if (WORLD && WORLD->area && (*(u8 *)(WORLD->area + 0x7c) & 4)) {
    Unk_00401438(object);
  }
  if (*(u8 *)(o + 0x9db) == 0x34) {
    f32 timer = *(f32 *)(o + 0x98c) + FRAMETIME;
    *(f32 *)(o + 0x98c) = timer;
    if (timer > 10.0f) {
      KillGameObject(object, 2, 1);
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00936454
extern u16 g_unk00936454;
// GLOBAL: LEGOBATMAN 0x00aca578
extern i32 BonusArea;
// GLOBAL: LEGOBATMAN 0x0094345c
extern f32 g_unk0094345c;
// GLOBAL: LEGOBATMAN 0x009ca828
extern char *g_unk009ca828;
// GLOBAL: LEGOBATMAN 0x009364dc
extern u16 g_unk009364dc;
// GLOBAL: LEGOBATMAN 0x009364e0
extern u16 g_unk009364e0;
// GLOBAL: LEGOBATMAN 0x009c5a00
extern i32 g_unk009c5a00;
// GLOBAL: LEGOBATMAN 0x00ac74f0
extern i32 g_unk00ac74f0;
// GLOBAL: LEGOBATMAN 0x009ca7b4
extern char *g_unk009ca7b4;
// GLOBAL: LEGOBATMAN 0x009ca7b8
extern char *g_unk009ca7b8;
// GLOBAL: LEGOBATMAN 0x00936438
extern u16 g_unk00936438;
// GLOBAL: LEGOBATMAN 0x009372e0
extern char g_unk009372e0[];
// GLOBAL: LEGOBATMAN 0x00962144
extern i32 g_unk00962144;
// GLOBAL: LEGOBATMAN 0x00936440
extern u16 g_unk00936440;
// GLOBAL: LEGOBATMAN 0x00936434
extern u16 g_unk00936434;
// GLOBAL: LEGOBATMAN 0x009364f8
extern u16 g_unk009364f8;
// GLOBAL: LEGOBATMAN 0x00960574
extern i32 g_unk00960574;
// GLOBAL: LEGOBATMAN 0x00960528
extern i32 g_unk00960528;

i32 Techno_FindOperator(void *object, PlayerPad **pad, GameObject_s **out);
void KeepWeaponOut(GameObject_s *o);
void FUN_0042de40(GameObject_s *o);
void FUN_00637200(GameObject_s *o);
void FUN_004ccc30(void);
void FUN_004cdfd0(GameObject_s *o);
void FUN_004cffa0(GameObject_s *o, i32 a, f32 b, f32 c, i32 d);
void FUN_004c11f0(GameObject_s *o, i32 a);
extern "C" void NewTerrPlatformsOff(void);
f32 GameShadow(GameObject_s *o, nuvec_s *pos, f32 h, i32 mask);
extern "C" i32 ShadowInfo(void);
void FUN_00663fb0(void *w, GameObject_s *o);
void FUN_004f2340(void *w, GameObject_s *o);
void FUN_004be910(GameObject_s *o);
void FUN_0065cc60(GameObject_s *o);
i32 SuperCarry_Carrying(GameObject_s *o);
void FUN_00645660(GameObject_s *o, i32 a);
void FUN_005f9b90(GameObject_s *o);
void FUN_00631960(GameObject_s *o);
void FUN_005e4500(GameObject_s *o);
void FUN_005e1490(void *w, GameObject_s *o);
void FUN_005e25e0(GameObject_s *o);
void FUN_005e3850(GameObject_s *o);
void FUN_0064b630(GameObject_s *o, u32 a);
void ForcePushCode(GameObject_s *o, i32 a, i32 b);
void FUN_004c9e70(GameObject_s *o);
void FUN_005e5850(GameObject_s *o, void *w);
void FUN_004317e0(char *obj, f32 dt);
i32 FUN_0065a100(GameObject_s *o, PlayerPad *pad);
void FUN_0065a600(GameObject_s *o, i32 a);
void FUN_005d0160(GameObject_s *o);
void TakeOverCode(GameObject_s *o, i32 a);
void FUN_0062fd70(char *obj);
void FUN_00630910(GameObject_s *o, u32 a, u32 b, i32 c, f32 d);
void FUN_005d0400(GameObject_s *o);
void FUN_005fd990(GameObject_s *o, u32 a, u32 b);
void FUN_005d0dd0(GameObject_s *o, u32 a, u32 b, i32 c, u32 d, u32 e, i32 f);
void GizPanel_MoveCode(void *w, GameObject_s *o, u32 a);
void FUN_005ac180(GameObject_s *o);
i32 FUN_004fb2d0(GameObject_s *object);
void FUN_00645f20(void *w, GameObject_s *o);
void FUN_00665380(GameObject_s *o);
i32 FUN_005de070(void *w, GameObject_s *o);
void WeaponOutCode(GameObject_s *o);
void FUN_00639dd0(GameObject_s *o);
void FUN_0063a110(GameObject_s *o);
void FUN_0063a690(GameObject_s *o);
void FUN_0062b9a0(void *w, GameObject_s *o);
void FUN_006073a0(GameObject_s *o, i32 a);
void FUN_005f56d0(GameObject_s *o, u32 a, u32 b, i32 c);
void HatTimerUpdate(GameObject_s *o);
struct TechnoHoldWorld;
struct TechnoHoldPlayer;
void FUN_005a8400(TechnoHoldWorld *world, TechnoHoldPlayer *player);
void BuildIt_MoveCode(GameObject_s *o);
void FUN_0063ca10(GameObject_s *o);
void FUN_00676fc0(GameObject_s *o, u32 a);
void Lever_MoveCode(void *w, GameObject_s *o);
i32 Cheat_IsOn(CHEAT_s *cheat);
void FUN_005d6d10(void *w, GameObject_s *o);
void FUN_004f37e0(void *w, GameObject_s *o);
void FUN_00500590(void *w, GameObject_s *o, u32 a, f32 b);
void FUN_0066d190(GameObject_s *o, u32 a);
u64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *o);
void FUN_004c1c60(GameObject_s *o, u32 a, u32 b, i32 c, i32 d);
void FUN_004c2340(GameObject_s *o, u32 a, u32 b, i32 c, i32 d, f32 e);
void FUN_0040ca00(void *w, GameObject_s *o);
i32 FUN_004d9330(GameObject_s *o, u32 a, i32 b, i32 c, i32 d, i32 e);
void FUN_0040fc20(GameObject_s *o);
void FUN_004cc4b0(GameObject_s *o, u32 a, i32 b);
void FUN_004cb910(void);
void ElectricShock_MoveCode(GameObject_s *go, int unused, int pressed);
void FUN_004b6540(GameObject_s *o, u32 a);
void FUN_0042f4e0(GameObject_s *o, u32 a, u32 b);
void FUN_004ca4a0(GameObject_s *o, i32 a);
void FUN_00675b60(GameObject_s *o, i32 a, i32 b, i32 c);
void HeadMovement(GameObject_s *o);
void CloakMovement(GameObject_s *o);
void HairMovement(GameObject_s *o);

f32 SeekLinearF(f32 current, f32 target, f32 step);
void ConstantRumble(GameObject_s *object, f32 strength, f32 duration);
i32 Cheat_PowerUpActive(i32 index);
void PlaySfxAndSetVolume(char *name, nuvec_s *position, f32 volume);
void FindForcePushTarget(GameObject_s *o, i32 activate, i32 target_filter);
void ComboRotateCode(GameObject_s *o, i32 action_held);
void ForceThrowCode(GameObject_s *o, i32 pressed);
void ForceGlowCode(GameObject_s *o, i32 model);
void FUN_004c6ae0(GameObject_s *o, i32 held, i32 pressed);
void FUN_004c65f0(GameObject_s *o, i32 pressed, i32 held);
void FUN_004c5860(GameObject_s *o, u32 a, u32 b, u32 c, u32 d);
void FUN_004c4d40(void);
void FUN_005cfe60(GameObject_s *o, i32 a);
extern char g_unk00937060[];
extern i16 *Unk00ac7464;
extern i32 Unk009cb0e0;
extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
extern i32 g_unk00ad1178;
void NewBuzz(void *pad, f32 time, i32 frames);
void GameCam_HitJudder(void);
i32 Move_CanGrab(GameObject_s *a, GameObject_s *b, GameObject_s *c);
void Arcade_PadLight(i32 player);

// Stand-in for 0x4c8de0 (lives in batman/move_unk.cpp): gives the movement
// functions here its register convention.
static void ForcePushed_MoveCode(GameObject_s *go) {
  char *object = (char *)go;
  if (OF(u8, 0x9db) != 0x1c) {
    return;
  }
  char *source = OF(char *, 0x9a8);
  if (source == NULL || *(u8 *)(source + 0x9db) != 0x1b ||
      (*(u32 *)(source + 0x130c) & 0x100) != 0 ||
      (OF(u32, 0x130c) & 0x80) != 0 || (OF(u32, 0x130c) & 0x200) != 0) {
    return;
  }
  i16 angle;
  if (OF(u8, 0x9e1) == 4 && Cheat_IsOn(g_unk00937060)) {
    if ((*(u64 *)(source + 0x1e8) & OF(u64, 0x1f0)) != 0) {
      angle = (i16)NuAtan2D(*(f32 *)(source + 0x80) - OF(f32, 0x80),
                            *(f32 *)(source + 0x88) - OF(f32, 0x88));
      Unk00ac7464 = &angle;
      ObjHitObj(NULL, go, -1, 0, 0, 1);
      NewRumble(*(nupad_s **)(source + 0x112c), 0.5f, 0);
      NewBuzz(*(void **)(source + 0x112c), 0.1f, 0);
      GameCam_HitJudder();
    }
  } else if (Unk009cb0e0 != 0) {
    char *target = (char *)Obj;
    for (i32 index = 0; index < HIGHGAMEOBJECT; ++index, target += 0x1648) {
      if (!Move_CanGrab((GameObject_s *)target, go, (GameObject_s *)source)) {
        continue;
      }
      if ((*(u64 *)(target + 0x1e8) & OF(u64, 0x1f0)) == 0) {
        continue;
      }
      angle = (i16)NuAtan2D(*(f32 *)(target + 0x80) - OF(f32, 0x80),
                            *(f32 *)(target + 0x88) - OF(f32, 0x88));
      Unk00ac7464 = &angle;
      ObjHitObj(NULL, (GameObject_s *)target, -1, 0, 0, 1);
      if ((*(i8 *)(source + 0x24c) == 0 || *(i8 *)(source + 0x24c) == 1) &&
          *(i8 *)(target + 0x24c) == -1 && g_unk00ad1178 != 0) {
        Arcade_PadLight(*(i8 *)(source + 0x24c));
      }
      NewRumble(*(nupad_s **)(source + 0x112c), 0.5f, 0);
      NewBuzz(*(void **)(source + 0x112c), 0.1f, 0);
      GameCam_HitJudder();
    }
  }
}

// Stand-in for 0x4ccb30 (lives in batman/move_unk.cpp): gives the movement
// functions here its register convention.
static void BeastStartFallCode(GameObject_s *go) {
  char *object = (char *)go;
  if (OF(u8, 0x9db) == 0xff && OF(u8, 0x9dc) == 0 && OF(u8, 0x24d) != 0 &&
      OF(u8, 0x24e) == 0 && OF(f32, 0x127c) <= 0.0f) {
    if ((OF(f32, 0x10e4) >= 0.2f || (OF(u32, 0x1418) & 0x2000) != 0) &&
        ((OF(u32, 0x1418) & 0x2000) != 0 ||
         *(f32 *)(OF(char *, 0x112c) + 0x28) == 0.0f ||
         ((OF(u32, 0x1fc) & 0x80) == 0 &&
          *(i32 *)(*(char **)(OF(char *, 0x50) + 4) + 0x164) != 0))) {
      FUN_005cfe60(go, -1);
    }
  }
  if (OF(u8, 0x24d) != 0) {
    OF(u32, 0x1418) &= ~0x2000;
  }
}

// FUNCTION: LEGOBATMAN 0x004d8b20
void FUN_004d8b20(GameObject_s *object) {
  FUN_0042de40(object);
  if ((*(u32 *)((char *)object + 0x130c) & 0x20) == 0) {
    ApplyGravity(object, NULL, 0.0f, 0.0f, NULL);
  }
}

// Callees at 0x4bf320, 0x4c6ae0, 0x4c9750, 0x4ca4a0, 0x4c5860, 0x4c65f0,
// 0x4ccb30 and 0x4c8de0 are register-convention statics of other files.
// STUB: LEGOBATMAN 0x004d8b60
void Move_JEDI(GameObject_s *object) {
  char *o = (char *)object;
  u32 action_pressed = (*(PlayerPad **)(o + 0x112c))->hi & g_unk0095f72c;
  u32 action_held = (*(PlayerPad **)(o + 0x112c))->lo & g_unk0095f72c;
  u32 jump_held = (*(PlayerPad **)(o + 0x112c))->lo & g_unk0095f728;
  u32 jump_pressed = (*(PlayerPad **)(o + 0x112c))->hi & g_unk0095f728;
  u32 special_pressed = (*(PlayerPad **)(o + 0x112c))->hi & g_unk0095f730;
  u32 special_held = (*(PlayerPad **)(o + 0x112c))->lo & g_unk0095f730;
  i32 glow_model;
  i32 hit_effect;
  u32 jump_animations;
  f32 force_volume;
  i32 effect;
  FUN_0042de40(object);
  if ((*(u32 *)(o + 0x130c) & 0x20) != 0) {
    return;
  }
  ApplyGravity(object, NULL, 0.0f, 8.0f, NULL);
  hit_effect =
      *(i8 *)(o + 0x1334) != -1 ? BladeTab[*(i8 *)(o + 0x1334)].hit_effect : -1;
  glow_model =
      SuperWeirdo(object) && (*(u8 *)(*(char **)(o + 0x54) + 4) & 8) == 0 ? 0xc2
      : *(i8 *)(o + 0x1334) != -1 ? BladeTab[*(i8 *)(o + 0x1334)].glow
                                  : -1;
  FUN_005a8400((TechnoHoldWorld *)WORLD, (TechnoHoldPlayer *)object);
  FUN_004f2340(WORLD, object);
  FUN_004be910(object);
  FUN_0065cc60(object);
  FUN_005f9b90(object);
  FUN_00631960(object);
  FUN_005e4500(object);
  FUN_005e1490(WORLD, object);
  if (g_unk00ac74f0 != 0) {
    FUN_005e25e0(object);
  }
  FUN_005e3850(object);
  FUN_0064b630(object, jump_pressed);
  ForcePushed_MoveCode(object);
  FUN_004c9e70(object);
  FUN_005e5850(object, WORLD);
  FUN_004bf320(object);
  FUN_004317e0(object, FRAMETIME);
  FUN_0065a600(object, 0);
  FUN_005d0160(object);
  TakeOverCode(object, (*(PlayerPad **)(o + 0x112c))->hi & g_unk0095f734);
  FUN_005d0400(object);
  jump_animations = 0x1b;
  if ((*(u32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x13c) & 0x400000) !=
      0) {
    jump_animations |= 0x100;
  }
  FUN_005d0dd0(object, jump_pressed, jump_held, jump_animations, action_pressed,
               action_held, hit_effect);
  GizPanel_MoveCode(WORLD, object, special_pressed);
  FUN_005fd990(object, special_pressed, jump_pressed);
  BuildIt_MoveCode(object);
  Lever_MoveCode(WORLD, object);
  if ((*(u32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x144) & 0x8000000) ==
      0) {
    ForceDeflectCode(o, special_pressed, special_held);
    ForcePushCode(object, special_pressed, special_held);
    FindForcePushTarget(object, special_pressed, 1);
    ForceThrowCode(object, special_pressed);
    FUN_004c6ae0(object, special_held, special_pressed);
    FindForcePushTarget(object, special_pressed, 2);
    ForceGlowCode(object, glow_model);
  }
  if ((*(u32 *)(*(char **)(o + 0x54) + 4) & 0x40000) != 0) {
    FUN_0066d190(object, special_pressed);
  }
  FUN_004fb2d0(object);
  if (*(char **)(o + 0x1144) != NULL &&
      (*(u8 *)(*(char **)(o + 0x1144) + 0x14) & 4) != 0) {
    FUN_005d6d10(WORLD, object);
  }
  ComboRotateCode(object, action_held);
  WeaponOutCode(object);
  FUN_00639dd0(object);
  FUN_0063a110(object);
  FUN_0063a690(object);
  FUN_004c1c60(object, action_pressed, action_held, jump_pressed, 0);
  FUN_004c65f0(object, action_pressed, action_held);
  FUN_004c5860(object, action_pressed, action_held, jump_pressed,
               special_pressed);
  FUN_004c4d40();
  if ((*(u32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x13c) & 0x8000) !=
      0) {
    effect =
        *(i32 *)(*(char **)(*(char **)((char *)WORLD + 0x138) + 8) + 0x4ec);
    if (effect != -1) {
      AddVariableShotDebrisEffectTimed1(effect, (nuvec_s *)(o + 0x80), 6,
                                        FRAMETIME, 0, 0, NULL);
    }
  }
  BeastStartFallCode(object);
  HeadMovement(object);
  CloakMovement(object);
  HairMovement(object);
  force_volume = (*(u8 *)(o + 0x9db) == 0x1b && *(u8 *)(o + 0x9d9) == 1) ||
                         *(u8 *)(o + 0x9db) == 0x1d || *(u8 *)(o + 0x9db) == 8
                     ? 1.0f
                     : 0.0f;
  *(f32 *)(o + 0x1228) =
      SeekLinearF(*(f32 *)(o + 0x1228), force_volume, FRAMETIME);
  if (*(f32 *)(o + 0x1228) > 0.0f) {
    PlaySfxAndSetVolume("JForceUse", (nuvec_s *)(o + 0x80),
                        *(f32 *)(o + 0x1228));
  }
  if ((*(u8 *)(o + 0x1fc) & 0x80) != 0 && force_volume == 1.0f &&
      !Cheat_PowerUpActive(*(i8 *)(o + 0x24c))) {
    ConstantRumble(object, (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.5f),
                   (f32)((f64) * (u8 *)(o + 0x259) * 0.3f));
  }
}

void FUN_004c9e70(GameObject_s *o);
// GLOBAL: LEGOBATMAN 0x00936468
extern i16 id_BAT;
// static: the original stores it late, as VC8 does for a file-local global.
// GLOBAL: LEGOBATMAN 0x009cb0bc
static f32 g_unk009cb0bc = 0.0f;
// GLOBAL: LEGOBATMAN 0x00942eac
extern f32 g_unk00942eac;

// FUNCTION: LEGOBATMAN 0x004d90f0
void FUN_004d90f0(GameObject_s *go) {
  char *object = (char *)go;
  FUN_0042de40(go);
  if ((OF(u8, 0x130c) & 0x20) != 0) {
    return;
  }
  if (OF(u8, 0x9db) == 0x17) {
    ApplyGravity(go, NULL, 0.0f, 8.0f, NULL);
  } else if (OF(i16, 0x15b0) == id_BAT && OF(u8, 0x24f) == 3) {
    g_unk009cb0bc = g_unk00942eac;
    ApplyGravity(go, NULL, *(f32 *)(*(char **)(OF(char *, 0x54) + 0x24) + 0xbc),
                 8.0f, NULL);
  } else {
    ApplyGravity(go, NULL, *(f32 *)(*(char **)(OF(char *, 0x54) + 0x24) + 0xbc),
                 8.0f, NULL);
  }
  FUN_0065cc60(go);
  if (OF(i16, 0x15b0) != id_BAT) {
    FUN_005f9b90(go);
  }
  FUN_00631960(go);
  ForcePushed_MoveCode(go);
  FUN_004c9e70(go);
  FUN_005e5850(go, WORLD);
  FUN_004bf320(go);
  FUN_004317e0(go, FRAMETIME);
  BeastStartFallCode(go);
  FUN_005de070(WORLD, go);
}

// FUNCTION: LEGOBATMAN 0x004d9250
void Move_BARMAN(GameObject_s *object) {
  FUN_0042de40(object);
  ApplyGravity(object, NULL, 0.0f, 0.0f, NULL);
}

// STUB: LEGOBATMAN 0x004dabe0
void FUN_004dabe0(GameObject_s *object) {
  char *c = (char *)object;
  PlayerPad *pad = *(PlayerPad **)(c + 0x112c);
  GameObject_s *op;
  u32 pa;
  u32 pb;
  u32 pa_2c;
  u32 pb_28;
  u32 pa_28;
  u32 pa_30;
  u32 pb_2c;
  u32 pb_30;
  u32 pb_34;
  char *k;
  char *w;
  u32 bit;
  u32 carried;
  Techno_FindOperator(object, &pad, 0);
  pa = pad->lo;
  pb = pad->hi;
  pa_2c = pa & g_unk0095f72c;
  pb_2c = pb & g_unk0095f72c;
  pb_28 = pb & g_unk0095f728;
  pa_28 = pa & g_unk0095f728;
  pb_30 = pb & g_unk0095f730;
  pa_30 = pa & g_unk0095f730;
  pb_34 = pb & g_unk0095f734;
  if (*(u16 *)(c + 0x15b0) == g_unk00936454) {
    KeepWeaponOut(object);
  }
  FUN_0042de40(object);
  FUN_00637200(object);
  FUN_004ccc30();
  FUN_004cdfd0(object);
  if (*(u8 *)(c + 0x9db) == 0x73) {
    f32 t = *(f32 *)(c + 0x98c) - FRAMETIME;
    *(f32 *)(c + 0x98c) = t;
    if (t <= 0.0f) {
      *(u8 *)(c + 0x9db) = 0xff;
    }
  }
  if (BonusArea && g_unk00aca574 &&
      (*(u32 *)(*(char **)(c + 0x54) + 4) & 0x4000000) &&
      *(char **)(c + 0x114c)) {
    **(char **)(c + 0x114c) = 0;
  }
  if (*(u32 *)(c + 0x130c) & 0x20) {
    return;
  }
  bit = (*(u32 *)(c + 0x1fc) >> 7) & 1;
  if (bit) {
    k = *(char **)(*(char **)(c + 0x54) + 0x24);
    if (k[0x22b] == 2 && *(u8 *)(c + 0x9db) != 0x2b &&
        *(u8 *)(c + 0x131c) == 1) {
      f32 v = *(f32 *)(c + 0x22c) / *(f32 *)(k + 0xb0) * FRAMETIME +
              *(f32 *)(c + 0x1210);
      *(f32 *)(c + 0x1210) = v;
      if (*(u8 *)(c + 0x24d)) {
        *(u8 *)(c + 0x131c) = 0;
        *(u8 *)(c + 0x9db) = 0xff;
      } else {
        k = *(char **)(*(char **)(c + 0x54) + 0x24);
        if (v >= *(f32 *)(k + 0xdc) || *(u8 *)(c + 0x251) == 0x1a) {
          FUN_004c11f0(object, 0);
        } else {
          *(f32 *)(c + 0x6c) = 0.0f;
          goto after_move;
        }
      }
    }
  }
  k = *(char **)(*(char **)(c + 0x54) + 0x24);
  if (k[0x22b] == 2 && *(u8 *)(c + 0x131c) == 1) {
    FUN_004cffa0(object, 0, *(f32 *)(k + 0xbc), 8.0f, 0);
  } else {
    FUN_004cffa0(object, 0, 0.0f, 8.0f, 0);
  }
  bit = (*(u32 *)(c + 0x1fc) >> 7) & 1;
  if (!bit && *(u8 *)(c + 0x9db) == 0x35) {
    if (*(f32 *)(c + 0x6c) < g_unk0094345c) {
      *(f32 *)(c + 0x6c) = g_unk0094345c;
    }
  }
after_move:
  w = (char *)WORLD;
  if (*(char **)(w + 0x12c) == g_unk009ca828 &&
      (*(u16 *)(c + 0x15b0) == g_unk009364dc ||
       *(u16 *)(c + 0x15b0) == g_unk009364e0) &&
      bit) {
    NewTerrPlatformsOff();
    if (GameShadow(0, (nuvec_s *)(c + 0x5c), 5.0f, -1) != 2000000.0) {
      if (ShadowInfo() == 0xe) {
        *(f32 *)(c + 0x6c) = -3.0f;
      }
    }
  }
  FUN_00663fb0(w, object);
  FUN_004f2340(w, object);
  FUN_004be910(object);
  FUN_0065cc60(object);
  if (g_unk009c5a00 && (*(u8 *)(c + 0x1fc) & 0x80) &&
      *(u8 *)(c + 0x9db) == 0x58 && SuperCarry_Carrying(object)) {
    FUN_00645660(object, 1);
  }
  FUN_005f9b90(object);
  FUN_00631960(object);
  FUN_005e4500(object);
  FUN_005e1490(w, object);
  if (g_unk00ac74f0) {
    FUN_005e25e0(object);
  }
  FUN_005e3850(object);
  FUN_0064b630(object, pa_30);
  ForcePushCode(object, pb_30, pb_34);
  ForcePushed_MoveCode(object);
  FUN_004c9e70(object);
  FUN_005e5850(object, w);
  FUN_004bf320(object);
  FUN_004317e0(object, FRAMETIME);
  if (FUN_0065a100(object, pad)) {
    pb_30 = 0;
  }
  FUN_0065a600(object, 0);
  FUN_005d0160(object);
  if (w && (*(char **)(w + 0x12c) == g_unk009ca7b4 ||
            *(char **)(w + 0x12c) == g_unk009ca7b8)) {
    if ((Player[0] && *(u8 *)(Player[0] + 0x9db) == 0x3c) ||
        (Player[1] && *(u8 *)(Player[1] + 0x9db) == 0x3c)) {
      TakeOverCode(object, 0);
    } else {
      TakeOverCode(object, pb_34);
    }
  } else if (*(u8 *)(c + 0x9db) != 0x72) {
    TakeOverCode(object, pb_34);
  }
  FUN_0062fd70(object);
  FUN_00630910(object,
               (g_unk0095f730 | g_unk0095f728 | g_unk0095f72c) & pad->hi,
               (g_unk0095f728 | g_unk0095f72c) & pad->lo, 0, 0.0f);
  FUN_005d0400(object);
  FUN_005fd990(object, pb_30, pa_30);
  k = *(char **)(*(char **)(c + 0x54) + 0x24);
  if (*(u32 *)(k + 0x144) & 0x2000) {
    FUN_005d0dd0(object, 0, 0, 0x80, 0, 0, -1);
  } else {
    i32 f = (*(u32 *)(k + 0x13c) & 0x400000) ? 0x109 : 8;
    FUN_005d0dd0(object, pa_30, pa_28, f, pb_2c, pa_2c, -1);
  }
  GizPanel_MoveCode(w, object, pb_30);
  if (*(u32 *)(*(char **)(c + 0x54) + 4) & 0x100000) {
    FUN_005ac180(object);
  }
  FUN_004fb2d0(object);
  FUN_00645f20(w, object);
  FUN_00665380(object);
  FUN_005de070(w, object);
  WeaponOutCode(object);
  FUN_00639dd0(object);
  FUN_0063a110(object);
  FUN_0063a690(object);
  FUN_0062b9a0(w, object);
  k = *(char **)(*(char **)(c + 0x54) + 0x24);
  if ((*(u32 *)(k + 0x148) & 0x200) && !(*(u32 *)(c + 0x1418) & 0x400000)) {
    FUN_006073a0(object, 0);
  }
  FUN_005f56d0(object, pb_2c, pb_30, 0);
  HatTimerUpdate(object);
  FUN_005a8400((TechnoHoldWorld *)w, (TechnoHoldPlayer *)object);
  BuildIt_MoveCode(object);
  FUN_0063ca10(object);
  FUN_00676fc0(object, pb_30);
  Lever_MoveCode(w, object);
  {
    char *e = *(char **)(c + 0x1144);
    if ((e && (e[0x14] & 4)) || *(u16 *)(c + 0x15b0) == g_unk00936438 ||
        (e && (e[0x14] & 0x20) && Cheat_IsOn(g_unk009372e0))) {
      FUN_005d6d10(w, object);
    }
    e = *(char **)(c + 0x1144);
    if (e && (e[0x14] & 8)) {
      FUN_004f37e0(w, object);
    }
  }
  if (!(*(u8 *)(*(char **)(c + 0x54) + 4) & 8)) {
    FUN_00500590(w, object, pa_30 | pb_30, 2.0f);
  }
  FUN_0066d190(object, pb_30);
  FUN_005f56d0(object, pb_2c, pb_30, 1);
  k = *(char **)(*(char **)(c + 0x54) + 0x24);
  if (*(u32 *)(k + 0x148) & 0x800000) {
    FUN_004f37e0(w, object);
  }
  carried = 0;
  if (g_unk00962144) {
    if (PlayerItems_GetAllCarriedItemFlags(object) & 1) {
      carried = 1;
    }
  } else {
    carried = (*(u32 *)(c + 0x140c) >> 6) & 1;
  }
  FUN_004c1c60(object, pb_2c, pa_2c, 0, carried);
  {
    i32 flag = carried && *(u16 *)(c + 0x15b0) != g_unk00936454 &&
               *(u16 *)(c + 0x15b0) != g_unk00936440 &&
               *(u16 *)(c + 0x15b0) != g_unk00936434;
    FUN_004c2340(object, pb_2c, pa_2c, flag, 0, 0.0f);
  }
  DodgeCode(c, pb_2c, pb_28);
  FUN_0040ca00(w, object);
  {
    BoltTypeKw_s *bolt = BoltType_FindByID(
        PlayerItems_GetSlotValue(object, g_unk00961c20), (BTWorld_s *)w);
    u64 bf;
    if (bolt && (bf = *(u64 *)((char *)bolt + 0x58), (bf & 0x40080000000ULL)) &&
        ((*(u8 *)(c + 0x1fc) & 0x80) || *(u8 *)(c + 0x1420) == 9)) {
      u8 st = *(u8 *)(c + 0x9db);
      if (st == 0xff) {
        FUN_004d9330(object, pb_30, 0, 0, 1, 0);
      } else if (st == 0xa) {
        if ((u32)(bf >> 32) & 0x400) {
          FUN_004d9330(object, pb_30, 0, 0, 1, 0);
        } else if (st == 0xa) {
          FUN_004d9330(object, pa_30 | pb_30, 0, 0, 1, 0);
        }
      }
    } else {
      u32 nf;
      k = *(char **)(*(char **)(c + 0x54) + 0x24);
      nf = (~(*(u32 *)(k + 0x14c) >> 0x1c)) & 1;
      if (*(u16 *)(c + 0x15b0) == g_unk009364f8) {
        u8 st = *(u8 *)(c + 0x9db);
        if (st == 0xff || st == 0xa) {
          FUN_004d9330(object, carried | pb_2c, 0, 0, 1, 0);
        }
      } else {
        if (!FUN_004d9330(object, pb_2c, nf, pb_30, 1, 0) &&
            *(u32 *)(c + 0x1148)) {
          FUN_0040fc20(object);
        }
      }
    }
  }
  k = *(char **)(*(char **)(c + 0x54) + 0x24);
  if (*(u32 *)(k + 0x144) & 0x80000) {
    FUN_004cc4b0(object, pad->hi & g_unk0095f730, 0);
  }
  FUN_004cb910();
  BeastStartFallCode(object);
  BeastCrushCode(object);
  FUN_004bfa00(object);
  ElectricShock_MoveCode(object, pb_2c, pb_30);
  FUN_004b6540(object, pb_30);
  FUN_0042f4e0(object, pb_2c, pb_30);
  FUN_004ca4a0(object, 0xca);
  k = *(char **)(*(char **)(c + 0x54) + 0x24);
  if ((*(u32 *)(k + 0x148) & 0x200) && !(*(u32 *)(c + 0x1418) & 0x400000)) {
    FUN_006073a0(object, 1);
  }
  FUN_005f56d0(object, pb_2c, pb_30, 2);
  k = *(char **)(*(char **)(c + 0x54) + 0x24);
  if ((*(u32 *)(k + 0x148) & 0x200) && !(*(u32 *)(c + 0x1418) & 0x400000)) {
    FUN_006073a0(object, 2);
  }
  if (*(u8 *)(c + 0x1fc) & 0x80) {
    if (g_unk00960574 != -1 && *(i8 *)(c + 0x9db) == g_unk00960574) {
      FUN_00675b60(object, 0, 1, 0);
    } else if (g_unk00960528 != -1 && *(i8 *)(c + 0x9db) == g_unk00960528 &&
               (i32) * (u8 *)(c + 0x9d9) != -1) {
      FUN_00675b60(object, 0, 0, 1);
    } else {
      k = *(char **)(*(char **)(c + 0x54) + 0x24);
      if (*(u32 *)(k + 0x14c) & 0x40000000) {
        FUN_00675b60(object, 0, 0, 0);
      }
    }
  } else {
    k = *(char **)(*(char **)(c + 0x54) + 0x24);
    if (*(u32 *)(k + 0x14c) & 0x40000000) {
      FUN_00675b60(object, 0, 0, 0);
    }
  }
  HeadMovement(object);
  CloakMovement(object);
  HairMovement(object);
  if (*(u8 *)(c + 0x9db) == 0x5d && *(u8 *)(c + 0x9d9) == 2) {
    f32 v = *(f32 *)(c + 0x998) - (FRAMETIME + FRAMETIME);
    *(f32 *)(c + 0x998) = v;
    if (v <= 0.0f) {
      *(u8 *)(c + 0x9db) = 0xff;
    }
  }
}
