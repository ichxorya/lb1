// batman/, file unknown (between Move_CHARACTER and Move_BEAST).

#include "../gameapi/gameapi_types.h"
#include "../gameapi/gameobject_unk.h"
#include "../gameapi/sfx_unk.h"
#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "batman_types.h"
#include <stddef.h>
#include <stdlib.h>

void PartStop_Flickerer(PART_s *part);

// FUNCTION: LEGOBATMAN 0x004ccf20
void PartStop_Poo(PART_s *part) {
  PartStop_Flickerer(part);
  PlaySfx("lego_PLOP", &part->pos);
}

// GLOBAL: LEGOBATMAN 0x00936f10
extern CHEAT_s g_unk00936f10[];

i32 Cheat_IsOn(CHEAT_s *cheat);
void *AddGameMessage(char *text, nuvec_s *position, float scale,
                     nuvec_s *target_position, float target_scale,
                     unsigned char red, unsigned char green, unsigned char blue,
                     u32 flags, float duration);

// GLOBAL: LEGOBATMAN 0x0094176c
extern CHARCONTEXTINFO *CInfo;

struct Unk4cd9a0Ent {
  char pad0[0x12c];
  i32 f12c;
  char pad130[0x528 - 0x130];
  i32 f528; // 0x528, tractor beam debris effect
};
struct Unk4cd9a0Sys {
  char pad0[8];
  Unk4cd9a0Ent *ent;
};
struct PooLevObj {
  nuhspecial_s special; // 0x00
  i16 platform_id;      // 0x0c
  u8 active;            // 0x0e
  u8 pad0f;
};
struct Unk4cd9a0Area {
  u8 pad0[0x7c];
  u8 flags; // 0x7c, bit 0: vehicle area
};
struct GravityLevel;
struct Unk4cd9a0World {
  char pad0[0x12c];
  GravityLevel *level; // 0x12c
  Unk4cd9a0Area *area; // 0x130
  char pad134[4];
  Unk4cd9a0Sys *sys;
  char pad13c[0x2b04 - 0x13c];
  PooLevObj *lev_objs; // 0x2b04
};
extern Unk4cd9a0World *WORLD;
extern f32 FRAMETIME;

struct SmartBombPads {
  nupad_s *bound_pad;
  u32 buttons_held;    // 0x04
  u32 buttons_pressed; // 0x08
};
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;

struct PooGameCharData {
  u8 pad0[0x148];
  u32 flags148; // 0x148
  u8 pad14c[0x21b - 0x14c];
  i8 poo_locator; // 0x21b
};
struct PooTopData {
  u8 pad0[0x24];
  PooGameCharData *game_character; // 0x24
};
struct PooModel {
  u8 pad0[0x14];
  void *points_of_interest[1]; // 0x14
};
struct PooObj {
  u8 pad0[0x50];
  PooModel *model;  // 0x50
  PooTopData *data; // 0x54
  u8 pad58[0x80 - 0x58];
  nuvec_s collision_position; // 0x80
  u8 pad8c[0x1dc - 0x8c];
  f32 radius; // 0x1dc
  u8 pad1e0[0x1fc - 0x1e0];
  u8 flags_1fc; // 0x1fc
  u8 pad1fd[0x246 - 0x1fd];
  u16 angle; // 0x246
  u8 pad248[0x24c - 0x248];
  i8 player_index; // 0x24c
  u8 on_ground;    // 0x24d
  u8 pad24e[0x98c - 0x24e];
  f32 context_timer; // 0x98c
  u8 pad990[0x998 - 0x990];
  f32 duration; // 0x998
  u8 pad99c[0x9d0 - 0x99c];
  i16 context_anim; // 0x9d0
  u8 pad9d2[0x9db - 0x9d2];
  i8 context; // 0x9db
  u8 pad9dc[0xb98 - 0x9dc];
  numtx_s joint_matrices[16]; // 0xb98
  u8 padf98[0x112c - 0xf98];
  SmartBombPads *pad; // 0x112c
  u8 pad1130[0x1228 - 0x1130];
  f32 volume; // 0x1228
  u8 pad122c[0x162c - 0x122c];
  i16 anim162c; // 0x162c
};
struct PooAddPart {
  numtx_s *matrix; // 0x00
  u32 pad4;
  nuvec_s *velocity; // 0x08
  void *owner;       // 0x0c
  u32 pad10;
  f32 radius;  // 0x14
  f32 radius2; // 0x18
  f32 gravity; // 0x1c
  u32 pad20;
  nuhspecial_s *special; // 0x24
  i32 id;                // 0x28
  u32 flags;             // 0x2c
  u32 pad30[8];
  void (*stop_fn)(PART_s *part); // 0x50
  u32 pad54;
  i32 (*draw_fn)(PART_s *part); // 0x58
  u32 pad5c[(0x9c - 0x5c) / 4];
  f32 time_step; // 0x9c
  u32 pada0[(0xb4 - 0xa0) / 4];
  f32 fb4; // 0xb4
  u32 padb8[(0xd4 - 0xb8) / 4];
  u8 fd4; // 0xd4
  u8 padd5;
  u16 padd6;
};
// GLOBAL: LEGOBATMAN 0x0095e070
extern PooAddPart Default_ADDPART;
// GLOBAL: LEGOBATMAN 0x00963240
extern i32 g_unk00963240;
// GLOBAL: LEGOBATMAN 0x009cb078
extern nuvec_s poopos[2];
void PlaySfxAndSetVolume(char *name, nuvec_s *pos, f32 volume);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);
PART_s *AddPart(PooAddPart *params);
PART_s *FindPart(nuvec_s *position, i32 player, void *owner);
i32 ObjHitObj_Flags(GameObject_s *object);
f32 SeekLinearF(f32 current, f32 target, f32 step);
i32 FUN_005f7d00(PART_s *part);
void AddPickups(i32 type, i32 a, i32 b, i32 c, nuvec_s *pos, nuvec_s *vel,
                f32 f, i32 d, f32 g, f32 h, GameObject_s *obj, i32 e, i32 k);

// FUNCTION: LEGOBATMAN 0x004ccf50
static void FUN_004ccf50(PooObj *object) {
  if (g_unk00963240 != -1 && WORLD->lev_objs[g_unk00963240].active != 0) {
    nuvec_s position;
    i32 locator = object->data->game_character->poo_locator;
    if (locator != -1 && object->model->points_of_interest[locator] != 0) {
      position = *(nuvec_s *)((f32 *)&object->joint_matrices[locator] + 12);
    } else {
      i32 angle = object->angle;
      position.x =
          object->collision_position.x - NuSinApprox(angle) * object->radius;
      position.y = object->collision_position.y;
      position.z =
          object->collision_position.z - NuCosApprox(angle) * object->radius;
    }

    if (object->context == 0x37) {
      f32 previous = object->context_timer;
      object->context_timer = object->context_timer + FRAMETIME;
      if (object->context_timer >= object->duration) {
        object->context = -1;
      } else {
        f32 half = object->duration * 0.5;
        if (previous < half && object->context_timer >= half) {
          PlaySfx("Lego_Poo", &position);
          nuvec_s velocity;
          velocity.x = (f32)qrand() * (f64)(1.0f / 65535.0f) - 0.5 -
                       NuSinApprox(object->angle);
          velocity.y = (f32)qrand() * (f64)(1.0f / 65535.0f) - 0.5;
          velocity.z = (f32)qrand() * (f64)(1.0f / 65535.0f) - 0.5 -
                       NuCosApprox(object->angle);
          if (Cheat_IsOn(&g_unk00936f10[11])) {
            nuvec_s direction;
            NuVecNorm(&direction, &velocity);
            f32 random = (f32)qrand() * (f64)(1.0f / 65535.0f);
            i32 count = random < (f64)0.2f   ? 1000
                        : random < (f64)0.8f ? 100
                                             : 10;
            AddPickups(count, 0, 0, 0, &position, &direction, 0.0f, -1, 1.0f,
                       2000000.0f, 0, 0, 0);
          }
          if (Cheat_IsOn(&g_unk00936f10[1])) {
            PooAddPart params = Default_ADDPART;
            nuvec_s center;
            numtx_s matrix;
            NuMtxSetRotationXInline((f32 *)&matrix, qrand());
            NuMtxRotateYInline((f32 *)&matrix, qrand());
            NuMtxRotateZInline((f32 *)&matrix, qrand());
            NuMtxTranslate(&matrix, &position);
            params.matrix = &matrix;
            params.velocity = &velocity;
            NuSpecialGetRadius(&WORLD->lev_objs[g_unk00963240].special, &center,
                               &params.radius);
            params.radius2 = params.radius;
            params.gravity = -6.0f;
            params.id = g_unk00963240;
            params.special = &WORLD->lev_objs[g_unk00963240].special;
            params.time_step = FRAMETIME;
            params.fb4 = 5.0f;
            params.flags = 0x390;
            params.owner = object;
            params.stop_fn = PartStop_Poo;
            params.draw_fn = FUN_005f7d00;
            PART_s *part = AddPart(&params);
            if (part != 0) {
              *(PooObj **)((u8 *)part + 0xd4) = object;
              *(i32 *)((u8 *)part + 0x228) =
                  ObjHitObj_Flags((GameObject_s *)object);
            }
          }
        }
      }
    } else if ((object->pad->buttons_pressed & g_unk0095f730) != 0 &&
               (object->data->game_character->flags148 & 0x800) != 0 &&
               object->context == -1 && object->on_ground != 0 &&
               (object->flags_1fc & 0x80) != 0 &&
               (Cheat_IsOn(&g_unk00936f10[1]) ||
                Cheat_IsOn(&g_unk00936f10[11]))) {
      object->context_timer = 0.0f;
      object->context = 0x37;
      object->context_anim = object->anim162c;
      object->duration = 0.6f;
    }

    if (object->player_index != 0 && object->player_index != 1) {
      object->volume = 0.0f;
      return;
    }
    PART_s *part = FindPart(0, -1, object);
    object->volume =
        SeekLinearF(object->volume, part != 0 ? 1.0f : 0.0f, FRAMETIME);
    if (object->volume > 0.0f) {
      poopos[object->player_index] = position;
      PlaySfxAndSetVolume("FliesLp", &poopos[object->player_index],
                          object->volume);
    }
  }
}

struct BeastView {
  u8 pad0[0x42];
  i16 anim; // 0x42
  u8 pad1[0x50 - 0x44];
  u8 *p50;
  u8 *p54;
  u8 pad2[0x112c - 0x58];
  u8 *p112c;
  u8 pad3[0x1630 - 0x1130];
  u16 a1630;
  u16 a1632;
};

static __inline i32 Beast_HasAnim(i32 *table, i16 anim) {
  if (table[anim] != 0)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004cd5e0
static void Beast_ChooseAnim(BeastView *obj) {
  i32 *table = *(i32 **)(obj->p50 + 0xc);
  u16 a = obj->a1630;
  u16 b = obj->a1632;
  i32 has_a = Beast_HasAnim(table, a);
  i32 has_b = Beast_HasAnim(table, b);
  if (has_a && !has_b) {
    obj->anim = a;
    return;
  }
  if (!has_a) {
    if (has_b)
      obj->anim = b;
    return;
  }
  u8 *p24 = *(u8 **)(obj->p54 + 0x24);
  if (*(f32 *)(obj->p112c + 0x28) <=
      (*(f32 *)(p24 + 0xb0) + *(f32 *)(p24 + 0xac)) * 0.5)
    obj->anim = a;
  else
    obj->anim = b;
}

struct Unk4cdfd0Anim {
  char pad0[8];
  u32 f8[1];
};
struct Unk4cdfd0Info {
  char pad0[8];
  u32 **anims;
};
struct Unk4cdfd0Obj {
  char pad0[8];
  char packet[0x48];
  Unk4cdfd0Info *info;
  char pad54[0x10f0];
  i32 f1144;
  char pad1148[0x8c];
  f32 f11d4;
  char pad11d8[0x3d8];
  u16 f15b0;
};
extern f32 FRAMETIME;
extern u16 g_unk00936454;
i32 CurrentAnim(void *packet);
f32 SeekLinearF(f32 current, f32 target, f32 step);

struct Unk4cdef0Obj {
  char pad0[0x80];
  f32 v80[3];
  char pad8c[0x200 - 0x8c];
  nuvec_s velocity; // 0x200
  char pad20c[0x244 - 0x20c];
  u16 pitch_angle; // 0x244
  u16 angle_246;
  u16 roll_angle; // 0x248
  char pad24a[0x94c - 0x24a];
  u32 v94c[3];
  char pad958[0x98c - 0x958];
  f32 f98c;
  f32 f990;
  char pad994[0x9db - 0x994];
  u8 b9db;
};
f32 NuVecDistSqr(void *a, void *b, void *d);
void FUN_004cdb70(Unk4cdef0Obj *o, void *p);
struct SfxView {
  char pad0[0x80];
  f32 pos[3];
  char pad8c[0x98c - 0x8c];
  f32 f98c;
  f32 f990;
  char pad994[0x998 - 0x994];
  f32 f998;
  char pad99c[0x9d0 - 0x99c];
  i16 s9d0;
  char pad9d2[0x9db - 0x9d2];
  u8 b9db;
  char pad9dc[0x162c - 0x9dc];
  i16 s162c;
};
extern f32 g_942e40;
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void HitRumble(GameObject_s *object);

// Stand-in for 0x004bd3b0 (lives in jumping_unk.cpp): gives FUN_004cdef0 its
// register convention.
static void Jump_StartSfx(SfxView *o) {
  i16 anim = o->s162c;
  o->b9db = 0x2a;
  o->s9d0 = anim;
  o->f998 = g_942e40;
  o->f98c = g_942e40;
  o->f990 = o->f98c;
  GameAudio_PlaySfx(0xbb, (nuvec_s *)o->pos, 0, 0);
  HitRumble((GameObject_s *)o);
}

struct SmartBombCharData {
  u8 pad0[4];
  u32 model_flags; // 0x04
};
struct SmartBombObj {
  char pad0[0x54];
  SmartBombCharData *character_data; // 0x54
  char pad58[0x80 - 0x58];
  nuvec_s collision_position; // 0x80
  char pad8c[0x1fc - 0x8c];
  u8 flags_1fc; // 0x1fc
  char pad1fd[0x112c - 0x1fd];
  SmartBombPads *pad; // 0x112c
  char pad1130[0x11e8 - 0x1130];
  f32 combo_input_timer; // 0x11e8
  char pad11ec[0x15b0 - 0x11ec];
  i16 id; // 0x15b0
};
struct GAMECAMERA_s;
struct CollectEntry_s;
struct EXPLOSION;
// GLOBAL: LEGOBATMAN 0x0095f624
extern GAMECAMERA_s *GameCam;
// GLOBAL: LEGOBATMAN 0x009652cc
extern f32 AreaPickupScale;
// GLOBAL: LEGOBATMAN 0x008514cc
extern const f32 g_unk008514cc;
i32 InCollectList_Index(i32 id, CollectEntry_s *list, i32 count);
EXPLOSION *AddExplosion(nuvec_s *position, f32 radius, f32 strength,
                        GameObject_s *object, i32 a, i32 flags, i32 b);
void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 a);
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis,
                    nuvec_s *source);
void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration,
                      f32 speed);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 a);

// FUNCTION: LEGOBATMAN 0x004cd690
static void SmartBombCode(SmartBombObj *object) {
  SmartBombObj *self = object;
  if (!Cheat_IsOn(&g_unk00936f10[22]) || (object->flags_1fc & 0x80) == 0 ||
      (object->character_data->model_flags & 0x2000) == 0 ||
      InCollectList_Index(object->id, 0, 0) == -1) {
    self->combo_input_timer = 0.0f;
    return;
  }
  if (self->combo_input_timer == 0.0f) {
    if ((object->pad->buttons_pressed & g_unk0095f730) != 0)
      self->combo_input_timer += FRAMETIME;
    return;
  }
  if ((object->pad->buttons_held & g_unk0095f730) == 0)
    return;
  i32 old_phase = (i32)((f64)self->combo_input_timer / (f64)0.2f);
  self->combo_input_timer += FRAMETIME;
  if (self->combo_input_timer >= 2.0f) {
    self->combo_input_timer = 0.0f;
    AddExplosion(&object->collision_position, (f32)((f64)AreaPickupScale * 7.5),
                 1.0f, 0, -1, 0x4021, -1);
    NewRumbleAllPlayers(1.0f, g_unk008514cc, 0, 0);
    f32 sign = qrand() < 0x8000 ? -1.0f : 1.0f;
    GameCam_Judder(GameCam, (f32)((f64)sign * 1.5), 2, 0);
    GameCam_NewShake(GameCam, 2.0f, 1.0f, 1.0f);
    GameAudio_PlaySfx(0x83, 0, 0, 0);
  } else {
    PlaySfxAndSetVolume("JForceUse", 0,
                        (f32)((f64)self->combo_input_timer * 3.0 * 0.5));
    if ((i32)((f64)self->combo_input_timer / (f64)0.2f) != old_phase)
      NewBuzzFrames(object->pad->bound_pad, 2, 0);
  }
}

// Keeps SmartBombCode alive and static until its caller (0x4d7ae0) is in this
// file.
void Unk_InlineUser_004cd690(SmartBombObj *object) { SmartBombCode(object); }

void PlaySfxByIdAndSetVolume(i32 sfx_id, nuvec_s *position, f32 volume);

// FUNCTION: LEGOBATMAN 0x004cd940
static void AnimationWeaponEffect(GameObject_s *object) {
  if (!(object->weapon_scale > 0.0f))
    return;
  i32 sound;
  if ((object->p54->model_flags & 4) != 0)
    sound = GetSfxId("SaberLoopB");
  else
    sound = GetSfxId("SaberLoopJ");
  PlaySfxByIdAndSetVolume(sound, &object->v80, object->weapon_scale);
}

// Keeps AnimationWeaponEffect alive and static until its other callers are in
// this file.
void Unk_InlineUser_004cd940(GameObject_s *object) {
  AnimationWeaponEffect(object);
}

struct Unk4cd9a0Obj {
  char pad0[0x80];
  f32 v80[3];
  char pad8c[0x98 - 0x8c];
  f32 v98[3];
  char padA4[0x1e8 - 0xa4];
  u64 f1e8;
  u64 f1f0;
  char pad1f8[4];
  u8 f1fc;
  char pad1fd[0x24c - 0x1fd];
  u8 b24c;
  char pad24d[0x1158 - 0x24d];
  i32 f1158;
  char pad115c[0x154c - 0x115c];
  f32 f154c;
  char pad1550[0x15c7 - 0x1550];
  i8 b15c7;
};
extern Unk4cd9a0Obj *Player[2];
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
void AddVariableShotDebrisEffect(i32 effect, f32 *pos, i32 a, i32 b, i32 c);
void ObjHitObj(void *a, void *b, i32 c, i32 d, i32 e, i32 f);

// FUNCTION: LEGOBATMAN 0x004cd9a0
static void FUN_004cd9a0(Unk4cd9a0Obj *obj) {
  if (obj->b15c7 > 1) {
    if (obj->f1158 != 0 && obj->b24c == 0xff) {
      u8 mask = 0x80;
      for (i32 i = 0; i < 2; i++) {
        Unk4cd9a0Obj *p = Player[i];
        if (p != 0 && (p->f1fc & mask) && p->f1158 != 0 &&
            (p->f1f0 & obj->f1e8) != 0) {
          if (obj->f154c <= 0.0f) {
            ObjHitObj(p, obj, 1, 1, 0, 1);
          }
        }
      }
    }
    return;
  }
  i32 effect = WORLD->sys->ent->f12c;
  if (effect != -1) {
    i32 n = ParticlesPerSecond(5.0f, FRAMETIME);
    while (n > 0) {
      f32 r = (f32)qrand() * 1.5259021893143654e-05;
      f32 pos[3];
      pos[0] = (obj->v98[0] - obj->v80[0]) * r + obj->v80[0];
      pos[1] = (obj->v98[1] - obj->v80[1]) * r + obj->v80[1];
      pos[2] = (obj->v98[2] - obj->v80[2]) * r + obj->v80[2];
      AddVariableShotDebrisEffect(effect, pos, 1, 0, 0);
      n--;
    }
  }
}

// Keeps FUN_004cd9a0 alive and static until its caller (0x4d7ae0) is in this
// file.
void Unk_InlineUser_004cd9a0(Unk4cd9a0Obj *obj) { FUN_004cd9a0(obj); }

struct NURAND_s;
// GLOBAL: LEGOBATMAN 0x0095fd58
extern NURAND_s GAMERAND;
// GLOBAL: LEGOBATMAN 0x00942e98
extern u8 disorientAxis;
f32 NuFloatRand(NURAND_s *rand);
u16 SeekRot(u16 current, u16 target, f32 rate);

// FUNCTION: LEGOBATMAN 0x004cdb70
void FUN_004cdb70(Unk4cdef0Obj *obj, void *destination) {
  i32 elapsed = (i32)obj->f98c;
  if (elapsed % 2 == 0) {
    f32 seconds = (f32)elapsed;
    if (obj->f990 != seconds) {
      obj->f990 = seconds;
      disorientAxis = 0;
      while ((disorientAxis & 5) == 0) {
        if (NuFloatRand(&GAMERAND) < 0.5f)
          disorientAxis |= 1;
        if (NuFloatRand(&GAMERAND) < 0.5f)
          disorientAxis |= 2;
        if (NuFloatRand(&GAMERAND) < 0.5f)
          disorientAxis |= 4;
      }
    }
  }

  if ((disorientAxis & 1) != 0)
    obj->pitch_angle =
        SeekRot(obj->pitch_angle, (u16)(obj->pitch_angle + 0x4000), 3.0f);
  if ((disorientAxis & 2) != 0)
    obj->angle_246 =
        SeekRot(obj->angle_246, (u16)(obj->angle_246 + 0x4000), 3.0f);
  if ((disorientAxis & 4) != 0)
    obj->roll_angle =
        SeekRot(obj->roll_angle, (u16)(obj->roll_angle + 0x4000), 3.0f);

  nuvec_s delta;
  f32 distance_squared = NuVecDistSqr(obj->v80, obj->v94c, (void *)&delta);
  f32 speed = 75.0 / (distance_squared / 6.0 + 1.0);
  f32 ratio = (delta.x + (f64)0.01f) / (delta.z + (f64)0.01f);
  nuvec_s velocity;
  velocity.x = (1.0f - 1.0f / ratio) * speed;
  velocity.y = 0.0f;
  velocity.z = 1.0f / ratio * speed;
  if (velocity.x > 100.0)
    velocity.x = 100.0f;
  else if (velocity.z > 100.0)
    velocity.z = 100.0f;
  if ((delta.x < 0.0f && velocity.x > 0.0f) ||
      (delta.x > 0.0f && velocity.x < 0.0f))
    velocity.x = -velocity.x;
  if ((delta.z < 0.0f && velocity.z > 0.0f) ||
      (delta.z > 0.0f && velocity.z < 0.0f))
    velocity.z = -velocity.z;
  obj->velocity = velocity;
}

// FUNCTION: LEGOBATMAN 0x004cdef0
void FUN_004cdef0(Unk4cdef0Obj *obj, u32 *pos, f32 range) {
  if (pos != 0) {
    if (obj->b9db != 0x40) {
      obj->f98c = 0.0f;
    }
    obj->b9db = 0x40;
    obj->v94c[0] = pos[0];
    obj->v94c[1] = pos[1];
    obj->v94c[2] = pos[2];
  }
  if (obj->b9db == 0x40) {
    FUN_004cdb70(obj, obj->v94c);
    obj->f98c = obj->f98c + FRAMETIME;
    f32 d = NuVecDistSqr(obj->v80, obj->v94c, 0);
    if (d > range * 1.5 && obj->f98c > 3.0f) {
      obj->b9db = 0xff;
      Jump_StartSfx((SfxView *)obj);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004cdfd0
void FUN_004cdfd0(Unk4cdfd0Obj *obj) {
  if (obj->f1144 != 0) {
    i32 anim = CurrentAnim(obj->packet);
    if (anim != -1) {
      f64 step = FRAMETIME * 5.0;
      u32 flags = obj->info->anims[anim][1];
      if (flags & 0x100000) {
        obj->f11d4 = SeekLinearF(obj->f11d4, 0.0f, step);
      } else if (flags & 0x200000) {
        obj->f11d4 = SeekLinearF(obj->f11d4, 1.0f, step);
      } else {
        obj->f11d4 = SeekLinearF(obj->f11d4, 1.0f, step);
      }
    }
  } else if (obj->f15b0 == g_unk00936454) {
    obj->f11d4 = 1.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x004ce0c0
static void FUN_004ce0c0(GameObject_s *obj) {
  i32 *actions = (i32 *)obj->p50->p0c;
  if (actions[43] != 0)
    obj->requested_anim = 0x2b;
  else if (actions[5] != 0)
    obj->requested_anim = 5;
  else
    obj->requested_anim = obj->s162c;
}

struct CHARACTER_MODEL_LAYERS;
struct MINIANIMPACKET_s;
struct DETONATOR_s;
struct SMObj0062f070;
struct MvAnim004cab90;
struct Unk004caa70;
struct Unk4ce100Model {
  u8 pad0[0xc];
  i32 *action_animations; // 0x0c
  u8 pad10[0x6c - 0x10];
};
struct Unk4ce100CharSys {
  u8 pad0[0x18];
  Unk4ce100Model *models; // 0x18
  i16 *model_index;       // 0x1c
};
// GLOBAL: LEGOBATMAN 0x00a94740
extern Unk4ce100CharSys *apicharsys;
// GLOBAL: LEGOBATMAN 0x00960528
extern i32 g_unk00960528;
// GLOBAL: LEGOBATMAN 0x0096052c
extern i32 g_unk0096052c;
// GLOBAL: LEGOBATMAN 0x00936438
extern u16 g_unk00936438;
// GLOBAL: LEGOBATMAN 0x00936534
extern u16 g_unk00936534;
// GLOBAL: LEGOBATMAN 0x009363d4
extern i16 g_unk009363d4;
// GLOBAL: LEGOBATMAN 0x0093643c
extern i16 g_unk0093643c;
// GLOBAL: LEGOBATMAN 0x0095f728
extern u32 g_unk0095f728;
// GLOBAL: LEGOBATMAN 0x00960f94
extern f32 g_unk00960f94;
// GLOBAL: LEGOBATMAN 0x00967804
extern i32 (*g_unk00967804)(GameObject_s *);
i32 Techno_FindOperator(void *target, Unk_GameObject112c **pad,
                        GameObject_s **operator_object);
void SpecialMove_PickAnim_0062f070(SMObj0062f070 *obj);
u32 ActionInfoFlags(i32 action);
DETONATOR_s *Detonator_FindOldest(GameObject_s *owner, f32 range);
void UpdateMiniAnimPacket(CHARACTER_MODEL_LAYERS *model,
                          MINIANIMPACKET_s *mini_packet, f32 frame_step,
                          f32 movement_speed, f32 blend_step);
void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *position, i32 count,
                                       f32 time, i16 z_rotation, i16 y_rotation,
                                       struct numtx_s *particle_orientation);
void FUN_0040207c(GameObject_s *obj);
i32 Unk005cfd70(char *obj);
i32 Unk_0065c4c0(char *obj);
static void FUN_004cab90(MvAnim004cab90 *o);
static void Unk004caa70Pick(Unk004caa70 *self, f32 x, i32 flag);
static __declspec(noinline) void SetDefaultCharacterAnim(GameObject_s *object);
struct MoveUnk4cc880Obj {
  void Update();
};

// FUNCTION: LEGOBATMAN 0x004ce100
void FUN_004ce100(GameObject_s *obj) {
  Unk_GameObject112c *pad = obj->p112c;
  i32 operated = Techno_FindOperator(obj, &pad, 0);
  if ((CInfo[obj->b9db].flags & 0x10) != 0) {
    obj->requested_anim = obj->s9d0;
  } else if (*(i32 *)((char *)obj + 0x13c4) != 0) {
    FUN_004ce0c0(obj);
  } else if (obj->b9db == 8) {
    obj->requested_anim = 0xb;
  } else if (obj->b9db == 0x64) {
    obj->requested_anim = 0xe1;
  } else if ((g_unk00960528 != -1 && obj->b9db == g_unk00960528) ||
             (g_unk0096052c != -1 && obj->b9db == g_unk0096052c)) {
    SpecialMove_PickAnim_0062f070((SMObj0062f070 *)obj);
  } else {
    SetDefaultCharacterAnim(obj);
    if (obj->b9db == 0) {
      ((MoveUnk4cc880Obj *)obj)->Update();
    } else if (Unk005cfd70((char *)obj) != 0) {
      obj->requested_anim = 5;
    } else if (obj->b9db == -1 && obj->b131c == 1) {
      if (pad->f28 > 0.0f)
        obj->requested_anim = 0x25;
      else
        obj->requested_anim = 0xf;
    } else if (obj->requested_anim != 5) {
      if ((pad->flags5a & 2) == 0 && pad->f28 > 0.0f) {
        if (g_unk00967804(obj) != 0 && ((i32 *)obj->p50->p0c)[224] != 0) {
          obj->requested_anim = 0xe0;
        } else if ((obj->b1fc & 0x80) == 0 &&
                   *((u8 *)obj->p54->p24 + 0x22b) == 1) {
          Unk004caa70Pick((Unk004caa70 *)obj, pad->f28, 0);
        } else {
          Unk004caa70Pick((Unk004caa70 *)obj, pad->f28,
                          (*(u32 *)((u8 *)obj->p54->p24 + 0x13c) & 8) == 0);
        }
      }
    }
    if (obj->requested_anim == 5) {
      if (*(f32 *)((char *)obj + 0x127c) > 0.0f &&
          Unk_0065c4c0((char *)obj) != 0) {
        if ((*(u32 *)((char *)pad + 4) & g_unk0095f728) != 0 &&
            ((i32 *)obj->p50->p0c)[369] != 0)
          obj->requested_anim = 0x171;
        else if (((i32 *)obj->p50->p0c)[370] != 0)
          obj->requested_anim = 0x172;
      }
    } else if (obj->requested_anim == 0x17b ||
               (*(u16 *)((char *)obj + 0x15b0) == g_unk00936438 &&
                (ActionInfoFlags(obj->requested_anim) & 0x200) != 0)) {
      if (((i32 *)obj->p50->p0c)[386] != 0 &&
          *(f32 *)((char *)obj + 0x126c) >= g_unk00960f94 &&
          Detonator_FindOldest(obj, 0.0f) != 0)
        obj->requested_anim = 0x182;
    }
    FUN_004cab90((MvAnim004cab90 *)obj);
  }
  FUN_0040207c(obj);
  i16 anim = obj->requested_anim;
  if (anim == 5 || ((obj->p54->model_flags & 0x20) != 0 &&
                    (anim == 0x28 || anim == 0x4b || anim == 0x4c))) {
    obj->f123c += FRAMETIME;
  } else {
    obj->f123c = 0.0f;
  }
  if (*(u16 *)((char *)obj + 0x15b0) == g_unk00936438) {
    i32 index = apicharsys->model_index[g_unk0093643c];
    if (index != -1) {
      if (anim == -1 || apicharsys->models[index].action_animations[anim] == 0)
        *(i16 *)((char *)obj + 0xa1a) = obj->s162c;
      else
        *(i16 *)((char *)obj + 0xa1a) = anim;
      UpdateMiniAnimPacket((CHARACTER_MODEL_LAYERS *)&apicharsys->models[index],
                           (MINIANIMPACKET_s *)((char *)obj + 0x9f8),
                           FRAMETIME * 30.0, 0.0f, FRAMETIME);
    }
  } else if (obj->p1144 != 0 && (*((u8 *)obj->p1144 + 0x14) & 2) != 0) {
    i32 index = apicharsys->model_index[g_unk009363d4];
    if (index != -1) {
      if (obj->b9db == 0x4f) {
        *(i16 *)((char *)obj + 0xa1a) = 0x2d;
      } else if (obj->b9db == 0 && obj->b9df == 4) {
        *(i16 *)((char *)obj + 0xa1a) = 0x21;
      } else if (obj->b9db == 0xe) {
        *(i16 *)((char *)obj + 0xa1a) = 0x22;
        AddVariableShotDebrisEffectTimed1(WORLD->sys->ent->f12c, &obj->v80, 10,
                                          FRAMETIME, 0, 0, 0);
      } else {
        *(i16 *)((char *)obj + 0xa1a) = 0x2c;
      }
      UpdateMiniAnimPacket((CHARACTER_MODEL_LAYERS *)&apicharsys->models[index],
                           (MINIANIMPACKET_s *)((char *)obj + 0x9f8),
                           FRAMETIME * 30.0, 0.0f, FRAMETIME);
    }
  }
  if (((obj->b1fc & 0x80) != 0 || operated != 0) &&
      (*(u32 *)((char *)pad + 4) & g_unk0095f730) != 0) {
    i16 special = *(i16 *)((u8 *)obj->p54->p24 + 0x238);
    if (special != -1 && *(u16 *)((char *)obj + 0x15b0) == g_unk00936534 &&
        (obj->requested_anim == 1 || obj->requested_anim == 0xf ||
         obj->requested_anim == 0x14))
      obj->requested_anim = special;
  }
}

extern char g_unk00937100[];
// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *g_unk00ab3980;
void GetRotationAngles(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);
void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *position, i32 count,
                                       f32 time, i16 z_rotation, i16 y_rotation,
                                       struct numtx_s *particle_orientation);
void NuVecNeg(nuvec_s *out, nuvec_s *v);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void SeekVec(nuvec_s *result, nuvec_s *current, nuvec_s *target, f32 rate);
void NewRumble(nupad_s *pad, float strength, i32 a);
void NewBuzz(nupad_s *pad, float duration, i32 a);

// FUNCTION: LEGOBATMAN 0x004ce720
void TractorBeamCode(GameObject_s *object) {
  f32 range;
  f32 range_squared;
  i32 index;
  if (object == 0 || WORLD->area == 0 || (WORLD->area->flags & 1) == 0) {
    return;
  }
  if ((object->flags1fc & 0x80) == 0) {
    return;
  }
  if (!Cheat_IsOn((CHEAT_s *)g_unk00937100) && !(object->f1278 > 0.0f)) {
    return;
  }
  if ((object->p54->model_flags & 0x2000) == 0) {
    return;
  }
  range = object->radius * 10.0;
  range_squared = range * range;
  for (index = 0; index < HIGHGAMEOBJECT; ++index) {
    GameObject_s *candidate = &Obj[index];
    nuvec_s direction;
    f32 distance;
    f32 collision_range;
    f32 collision_squared;
    if (candidate == 0 || (candidate->flags1fc & 1) == 0 ||
        (candidate->flags1fc & 0x1000) == 0 ||
        (candidate->p54->model_flags & 4) == 0 ||
        (candidate->flags1418 & 0x20) != 0 ||
        (candidate->flags140c & 0x80000000) != 0 || candidate->b24c != -1 ||
        candidate->b24d != 0) {
      continue;
    }
    distance = NuVecDistSqr(&candidate->v80, &object->v80, &direction);
    collision_range = candidate->radius + object->radius;
    collision_squared = collision_range * collision_range;
    if (distance <= collision_squared) {
      ObjHitObj(0, candidate, -1, 0, 0, 1);
      NewRumble(object->p112c->pad0, 0.5f, 0);
      NewBuzz(object->p112c->pad0, 0.1f, 0);
      continue;
    }
    if (range_squared > distance) {
      u16 z;
      u16 y;
      f32 seek_rate;
      GetRotationAngles(&direction, &z, &y);
      AddVariableShotDebrisEffectTimed1(
          WORLD->sys->ent->f528, &object->position, 90, FRAMETIME, z, y, 0);
      seek_rate =
          (1.0 + NuSinApprox((i32)((1.0 - distance / range_squared) * 16384.0 +
                                   32768.0) +
                             0x4000)) *
          25.0;
      NuVecNeg(&direction, &direction);
      NuVecAdd(&direction, &direction, &object->velocity);
      SeekVec(&candidate->velocity, &candidate->velocity, &direction,
              seek_rate);
      direction.x = 1.0e9f;
      direction.y = 1.0e9f;
      direction.z = 1.0e9f;
      FUN_004cdef0((Unk4cdef0Obj *)candidate, (u32 *)&direction, range);
    }
  }
  PlaySfx("env_tractorbeam_lp", &g_unk00ab3980->v80);
}

f32 InverseLerpFactor(f32 a, f32 b, f32 c);
i32 RotDiff(u16 current, u16 target);
extern "C" f32 NuFsqrt(f32 f);
void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecScale(nuvec_s *out, nuvec_s *v, float s);
void NuMtxSetRotationX(numtx_s *m, i32 a);
void NuMtxSetRotationY(numtx_s *m, i32 a);
void NuMtxSetRotationZ(numtx_s *m, i32 a);
void NuMtxRotateY(numtx_s *m, i32 a);
void AddVariableShotDebrisEffectTimed5(
    i32 effect_index, nuvec_s *position, nuvec_s *momentum,
    nuvec_s *position_delta, i32 count, f32 duration,
    numtx_s *emitter_orientation, numtx_s *particle_orientation, u16 a, i8 b);
f32 *AnimPlaying(struct ANIMPACKET_s *packet, i32 animation, i32 target,
                 i32 source);
void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume);
void FUN_0050db90(struct Unk0050db90Obj *obj, struct Unk0050db90Out *out);
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 g_unk00aca574;
// GLOBAL: LEGOBATMAN 0x00aca588
extern i32 g_unk00aca588;
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;
// GLOBAL: LEGOBATMAN 0x009ca854
extern void *g_unk009ca854;
// GLOBAL: LEGOBATMAN 0x009ca8d8
extern Unk4cd9a0Area *g_unk009ca8d8;
// GLOBAL: LEGOBATMAN 0x00936508
extern u16 g_unk00936508;
// GLOBAL: LEGOBATMAN 0x0093650c
extern u16 g_unk0093650c;
// GLOBAL: LEGOBATMAN 0x0093648c
extern u16 g_unk0093648c;
// GLOBAL: LEGOBATMAN 0x00936488
extern u16 g_unk00936488;
// GLOBAL: LEGOBATMAN 0x00936478
extern u16 g_unk00936478;
// GLOBAL: LEGOBATMAN 0x00936474
extern u16 g_unk00936474;
// GLOBAL: LEGOBATMAN 0x00936484
extern u16 g_unk00936484;
// GLOBAL: LEGOBATMAN 0x00936544
extern u16 g_unk00936544;

struct Unk4ceac0Effect {
  i32 effect; // 0x00
  u8 pad4[0x14 - 4];
};

// FUNCTION: LEGOBATMAN 0x004ceac0
void Animate_VEHICLE(GameObject_s *object) {
  f32 rate = 0.0f;
  f32 t;
  Unk_GameObject112c *pad = object->p112c;
  Techno_FindOperator(object, &pad, 0);
  if ((CInfo[object->b9db].flags & 0x10) != 0 &&
      ((void **)object->p50->p0c)[object->s9d0] != 0) {
    object->requested_anim = object->s9d0;
  } else if ((object->p54->p24->flags13c & 0x100000) == 0 &&
             g_unk00aca574 == 0) {
    if (object->s162c != -1 &&
        ((void **)object->p50->p0c)[object->s162c] != 0) {
      object->requested_anim = object->s162c;
    } else {
      object->requested_anim = *(i16 *)((char *)object + 0x1632);
    }
  } else {
    if (*(i16 *)((char *)object + 0x1632) != -1 &&
        ((void **)object->p50->p0c)[*(i16 *)((char *)object + 0x1632)] != 0) {
      object->requested_anim = *(i16 *)((char *)object + 0x1632);
    } else {
      object->requested_anim = object->s162c;
    }
    rate = (f32)RotDiff(*(u16 *)((char *)object + 0x15aa), object->u246) /
           FRAMETIME;
    if (pad->f28 > 0.0f || (object->p54->p24->flags14c & 1) != 0) {
      t = InverseLerpFactor(NuFsqrt(object->velocity.x * object->velocity.x +
                                    object->velocity.z * object->velocity.z),
                            object->p54->p24->tiptoe_speed,
                            object->p54->p24->run_speed);
      f32 max_turn = (*(f32 *)((char *)object->p54->p24 + 0x10c) -
                      *(f32 *)((char *)object->p54->p24 + 0x108)) *
                         t +
                     *(f32 *)((char *)object->p54->p24 + 0x108);
      rate = (f32)RotDiff(*(u16 *)((char *)object + 0x15aa), object->u246) /
             FRAMETIME;
      i32 turn = (i32)rate;
      i32 threshold =
          g_unk00aca588 != 0 ||
                  ((object->p54->p24->flags14c & 1) != 0 && pad->f28 <= 0.0f)
              ? (i32)(max_turn * 16384.0 * 2.0)
              : (i32)(max_turn * 16384.0);
      if (turn < -threshold && ((void **)object->p50->p0c)[0x26] != 0) {
        object->requested_anim = 0x26;
      } else if (turn > threshold && ((void **)object->p50->p0c)[0x4f] != 0) {
        object->requested_anim = 0x4f;
      }
    }
    if (*(u16 *)((char *)object + 0x15b0) == g_unk00936508) {
      if (object->requested_anim == 0x26) {
        if ((*(u32 *)((char *)pad + 4) & g_unk0095f730) != 0 &&
            ((void **)object->p50->p0c)[0x5a] != 0) {
          object->requested_anim = 0x5a;
        }
      } else if (object->requested_anim == 0x4f) {
        if ((*(u32 *)((char *)pad + 4) & g_unk0095f730) != 0 &&
            ((void **)object->p50->p0c)[0x5b] != 0) {
          object->requested_anim = 0x5b;
        }
      } else {
        object->requested_anim = 3;
        if ((*(u32 *)((char *)pad + 4) & g_unk0095f730) != 0 &&
            ((void **)object->p50->p0c)[0x17] != 0) {
          object->requested_anim = 0x17;
        }
      }
      if (pad->f28 > 0.0f && (object->flags1310 & 0x20) != 0 &&
          (((SmartBombPads *)pad)->buttons_held & g_unk0095f730) != 0 &&
          AnimPlaying((struct ANIMPACKET_s *)((char *)object + 8),
                      object->requested_anim, 0, 0) != 0) {
        i32 id = qrand() / 0x2000 + 0x4d;
        if (WORLD->lev_objs[id].active != 0 &&
            object->p50->locator_present[0] != 0 &&
            ParticlesPerSecond(5.0f, FRAMETIME) > 0) {
          numtx_s matrix;
          nuvec_s velocity;
          NuMtxSetRotationX(&matrix, qrand());
          NuMtxSetRotationY(&matrix, qrand());
          NuMtxSetRotationZ(&matrix, qrand());
          NuMtxTranslate(&matrix, (nuvec_s *)&object->locator_mtx[0].m[12]);
          NuVecRotateX(
              &velocity, &v001,
              (i32) -
                  ((f32)qrand() * (f64)(1.0f / 65535.0f) * 3640.0f + 3640.0f));
          NuVecRotateY(&velocity, &velocity, object->u246 + 0x8000);
          velocity.x += (f32)qrand() * (f64)(1.0f / 65535.0f) - 0.5;
          velocity.z += (f32)qrand() * (f64)(1.0f / 65535.0f) - 0.5;
          NuVecScale(&velocity, &velocity, 1.5f);
          PooAddPart params = Default_ADDPART;
          params.radius = 0.1f;
          params.radius2 = 0.1f;
          params.gravity = -10.0f;
          params.matrix = &matrix;
          params.velocity = &velocity;
          params.special = &WORLD->lev_objs[id].special;
          params.flags = 0x90;
          if (qrand() < 0x8000) {
            params.flags |= 0x100;
          }
          params.time_step = FRAMETIME;
          params.fd4 = 1;
          params.fb4 = 4.0f;
          params.stop_fn = PartStop_Flickerer;
          params.draw_fn = FUN_005f7d00;
          AddPart(&params);
        }
      }
    }
  }

  if ((*(u16 *)((char *)object + 0x15b0) == g_unk0093650c ||
       *(u16 *)((char *)object + 0x15b0) == g_unk0093648c ||
       *(u16 *)((char *)object + 0x15b0) == g_unk00936488 ||
       *(u16 *)((char *)object + 0x15b0) == g_unk00936478 ||
       *(u16 *)((char *)object + 0x15b0) == g_unk00936474 ||
       *(u16 *)((char *)object + 0x15b0) == g_unk00936484) &&
      object->requested_anim == 1 && pad->f28 > 0.0f &&
      ((void **)object->p50->p0c)[3] != 0) {
    object->requested_anim = 3;
  }
  if (*(u16 *)((char *)object + 0x15b0) == g_unk00936544 &&
      *(void **)((char *)WORLD + 0x12c) == g_unk009ca854) {
    FUN_0050db90((struct Unk0050db90Obj *)object,
                 (struct Unk0050db90Out *)((char *)object + 8));
  }

  if (WORLD->area != 0 && WORLD->area == g_unk009ca8d8 &&
      (object->b24c != -1 || (object->flags140c & 0x80000000) != 0)) {
    f32 volume = 0.0f;
    if (object->b24d != 0) {
      i32 max_turn;
      f32 speed;
      if (object->b9db == 0x2a) {
        max_turn = 0x10000;
        rate = 65536.0f;
        speed = 1.0f;
      } else {
        t = InverseLerpFactor(NuFsqrt(object->velocity.x * object->velocity.x +
                                      object->velocity.z * object->velocity.z),
                              0.0f, object->p54->p24->run_speed);
        if (t > 1.0f) {
          t = 1.0f;
        }
        f32 limit = *(f32 *)((char *)object->p54->p24 + 0x108) +
                    (*(f32 *)((char *)object->p54->p24 + 0x10c) -
                     *(f32 *)((char *)object->p54->p24 + 0x108)) *
                        t;
        max_turn = (i32)(limit * 65536.0f);
        rate = NuFabs(rate);
        speed = object->f1254;
        if (speed < 0.0f) {
          speed = 0.0f;
        } else if (speed > 1.0f) {
          speed = 1.0f;
        }
        if (*(f32 *)((char *)object->p54->p24 + 0x108) >
            *(f32 *)((char *)object->p54->p24 + 0x10c)) {
          speed = 1.0f - speed * 0.5;
        }
      }
      f32 max_abs = NuFabs((f32)max_turn);
      if (rate > 0.0f && max_abs > 0.0f) {
        volume = rate / max_abs;
        if (volume < 0.35f) {
          volume = 0.0f;
        } else {
          volume = (volume - (f64)0.35f) / (f64)0.65f;
          if (volume > 1.0f) {
            volume = 1.0f;
          }
        }
      }
      if ((object->b1fc & 0x80) == 0) {
        volume *= 0.5;
      }
      volume = speed * volume;
    }
    GameAudio_PlaySfxAndSetVolume(0xc5, &object->lower_position, volume);
  }

  if (g_unk00aca574 != 0 && object->b24c != -1 && object->b9db == 0x70) {
    numtx_s matrix;
    NuMtxSetRotationX(&matrix, 0x4000);
    NuMtxRotateY(&matrix, object->u246);
    i32 effects[2] = {0x81, 0x82};
    f32 counts[2] = {100.0f, 30.0f};
    for (i32 i = 0; i < 20; i++) {
      if ((*(u32 *)((char *)object->p54->p24 + 0x178) & (1 << i)) != 0 &&
          object->p50->locator_present[i] != 0) {
        for (i32 j = 0; j < 2; j++) {
          if (effects[j] != -1) {
            AddVariableShotDebrisEffectTimed5(
                ((Unk4ceac0Effect *)WORLD->sys->ent)[effects[j]].effect,
                (nuvec_s *)&object->locator_mtx[i].m[12], 0, &object->velocity,
                (i32)counts[j], FRAMETIME, &matrix, 0, 20000, 0);
          }
        }
      }
    }
  }
}

struct Unk4cfe00Info {
  char pad0[0x28];
  f32 f28;
  char pad2c[0x5a - 0x2c];
  u8 b5a;
};
struct MvActInfo004cab90 {
  u32 f0;
  u32 flags;
};
// GLOBAL: LEGOBATMAN 0x00a94780
extern MvActInfo004cab90 *APIActionInfo;
i32 GetAnimBlendMode(void);

struct MvAnim004cab90 {
  char pad0[0x39];
  u8 b39;
  char pad3a[0x40 - 0x3a];
  i16 cur40;
  i16 req42;
  char pad44[0x1218 - 0x44];
  f32 f1218;
  f32 f121c;
  char pad1220[0x1300 - 0x1220];
  i16 s1300;
  i16 s1302;
};

// Stand-in for 0x004cab90 (lives in move_unk.cpp): gives Animate_BEAST and
// FUN_004cfbb0 its register convention.
static void FUN_004cab90(MvAnim004cab90 *o) {
  if (GetAnimBlendMode() == 1) {
    return;
  }
  i16 none = -1;
  i16 b = o->s1302;
  if (b == none && o->req42 != o->cur40) {
    i16 req = o->req42;
    i16 cur = o->cur40;
    u32 rf = APIActionInfo[req].flags;
    if (((rf & 7) != 0 || req == 1 || req == 0x19) &&
        (APIActionInfo[cur].flags & 7) != 0 && (rf & 4) == 0) {
      i16 pend = o->s1300;
      if (pend != none) {
        f32 t = o->f1218 - FRAMETIME;
        o->f1218 = t;
        if (t > 0.0f) {
          o->req42 = pend;
        } else {
          o->s1300 = none;
        }
      } else {
        o->f1218 = 0.1f;
        if (o->b39 == 0) {
          if (cur == 3 && (req == 0 || req == 4 || req == 1)) {
            o->req42 = cur;
            o->s1300 = cur;
          } else if (cur == 0x17 &&
                     (req == 0x40 || req == 0x3f || req == 0x19)) {
            o->req42 = cur;
            o->s1300 = cur;
          }
        }
      }
    } else {
      o->f1218 = 0.1f;
      o->s1300 = none;
    }
  } else {
    o->f1218 = 0.1f;
    o->s1300 = none;
  }
  if (o->s1300 == none && o->req42 != o->cur40) {
    i16 req = o->req42;
    i16 cur = o->cur40;
    u32 rf = APIActionInfo[req].flags;
    if ((rf & 7) != 0 && (cur == 1 || cur == 0x19) && (rf & 4) == 0) {
      if (b != none) {
        f32 t = o->f121c - FRAMETIME;
        o->f121c = t;
        if (t > 0.0f) {
          o->req42 = b;
        } else {
          o->f121c = -1.0f;
        }
      } else {
        o->f1218 = 0.1f;
        if (o->b39 == 0 && (cur == 1 || cur == 0x19) && (rf & 3) != 0) {
          o->req42 = cur;
          o->s1302 = cur;
        }
      }
      return;
    }
  }
  o->s1302 = none;
  o->f121c = 0.1f;
}

// FUNCTION: LEGOBATMAN 0x004cf630
void Animate_BEAST(GameObject_s *obj) {
  u64 flags = CInfo[obj->b9db].flags;
  Unk4cfe00Info *info = *(Unk4cfe00Info **)((char *)obj + 0x112c);
  if ((flags & 0x10) != 0) {
    obj->requested_anim = obj->s9d0;
  } else {
    ((MoveUnk4cc9f0Obj *)obj)->Update();
    if (Unk005cfd70((char *)obj) != 0) {
      obj->requested_anim = 5;
    } else if (obj->requested_anim != 5) {
      if (((*(Unk4cfe00Info **)((char *)obj + 0x112c))->b5a & 2) == 0 &&
          info->f28 > 0.0f) {
        Beast_ChooseAnim((BeastView *)obj);
        if (obj->requested_anim == 0 && (obj->flags1310 & 4) != 0) {
          obj->requested_anim = 0x40;
        }
      }
    }
    if (*(f32 *)((u8 *)obj->p54->p24 + 0xb0) !=
            *(f32 *)((u8 *)obj->p54->p24 + 0xac) &&
        *(f32 *)((u8 *)obj->p54->p24 + 0xb0) !=
            *(f32 *)((u8 *)obj->p54->p24 + 0xa8)) {
      FUN_004cab90((MvAnim004cab90 *)obj);
    }
    if (obj->requested_anim == 5 && ((i32 *)obj->p50->p0c)[5] == 0) {
      obj->requested_anim = obj->s162c;
    }
  }
  FUN_0040207c(obj);
  u16 anim = obj->requested_anim;
  if (anim == 5 || ((obj->p54->model_flags & 0x20) != 0 &&
                    (anim == 0x28 || anim == 0x4b || anim == 0x4c))) {
    obj->f123c += FRAMETIME;
  } else {
    obj->f123c = 0.0f;
  }
}

// from saga legoapi/characters/motion/gameanim.cpp
// FUNCTION: LEGOBATMAN 0x004cf7c0
void Animate_CANNON(GameObject_s *obj) {
  if ((CInfo[obj->b9db].flags & 0x10) != 0)
    obj->requested_anim = obj->s9d0;
  else
    obj->requested_anim = obj->s162c;
}

// FUNCTION: LEGOBATMAN 0x004cf810
void Animate_DEFAULT(GameObject_s *obj) { obj->requested_anim = obj->s162c; }

struct Unk004caa70Lim {
  char pad0[0xa8];
  f32 a8;
  f32 ac;
  f32 b0;
};
struct Unk004caa70Inner {
  char pad0[0x24];
  Unk004caa70Lim *lim;
};
struct Unk004caa70Tbl {
  char pad0[0xc];
  i32 *table;
};
struct Unk004caa70 {
  char pad0[0x42];
  i16 state;
  char pad44[0x50 - 0x44];
  Unk004caa70Tbl *tbl;
  Unk004caa70Inner *inner;
  char pad58[0x162e - 0x58];
  i16 s0;
  i16 s1;
  i16 s2;
};

// Stand-in for 0x004caa70 (lives in move_unk.cpp): gives Animate_JEDI its
// register convention.
static void Unk004caa70Pick(Unk004caa70 *self, f32 x, i32 flag) {
  if (flag != 0 && (self->inner->lim->ac + self->inner->lim->a8) * 0.5 >= x) {
    self->state = self->s0;
  } else if ((self->inner->lim->b0 + self->inner->lim->ac) * 0.5 >= x) {
    self->state = self->s1;
  } else {
    self->state = self->s2;
  }
  for (i32 i = 0; self->tbl->table[self->state] == 0 && i < 3; i++) {
    if (self->state == self->s0) {
      self->state = self->s1;
    } else if (self->state == self->s1) {
      self->state = self->s2;
    } else if (self->state == self->s2) {
      self->state = self->s1;
    }
  }
}

// Stand-in for 0x004cc9f0 (lives in move_unk.cpp): gives Animate_JEDI its
// register convention (ecx stays live across the call).
static __declspec(noinline) void SetDefaultCharacterAnim(GameObject_s *object) {
  u8 *o = (u8 *)object;
  object->requested_anim = 5;
  if (object->b9db == 0x2b)
    return;
  if (object->b24d != 0 || *(f32 *)(o + 0x11c0) > 0.0f ||
      ((i32 *)object->p50->p0c)[5] == 0 ||
      (object->f123c < (f64)0.2f && *(f32 *)(o + 0x1230) != 2000000.0 &&
       *(f32 *)(o + 0x1230) < 0.25f && object->velocity.y < 0.0f)) {
    if (!(*(f32 *)((u8 *)object->p54->p24 + 0xbc) > 0.0f) ||
        object->b24d != 0 || ((i32 *)object->p50->p0c)[5] == 0)
      object->requested_anim = object->s162c;
  }
}

// GLOBAL: LEGOBATMAN 0x00ac757c
extern i32 (*g_unk00ac757c)(char *, i32);

// FUNCTION: LEGOBATMAN 0x004cf830
void Animate_JEDI(GameObject_s *object) {
  GameObject_s *self = object;
  if ((object->flags130c & 0x4000000) != 0) {
    if (((object->flags130c & 0x80000) != 0 ||
         object->weapon_scale_state == 1) &&
        ((i32 *)object->p50->p0c)[39] != 0)
      object->requested_anim = 0x27;
    else
      object->requested_anim = 0xb;
  } else {
    u64 flags = CInfo[object->b9db].flags;
    if ((flags & 0x10) != 0) {
      object->requested_anim = object->s9d0;
    } else {
      SetDefaultCharacterAnim(object);
      if (object->b9db == 0) {
        ((MoveUnk4cc880Obj *)object)->Update();
      } else if (Unk005cfd70((char *)object) != 0) {
        object->requested_anim = 5;
      } else if (object->b9db == 0x1b && (object->flags130c & 0x80) == 0 &&
                 (object->flags130c & 0x500) == 0) {
        object->requested_anim = ((i32 *)object->p50->p0c)[39] != 0 ? 39 : 11;
      } else if (object->b9db == 0x1b || object->b9db == 0x1d ||
                 object->b9db == 0x12 || object->b9db == 8) {
        if (((object->flags130c & 0x80000) != 0 ||
             object->weapon_scale_state == 1) &&
            ((i32 *)object->p50->p0c)[39] != 0)
          object->requested_anim = 0x27;
        else
          object->requested_anim = 0xb;
      } else if (object->requested_anim != 5) {
        if ((object->p112c->flags5a & 2) == 0 && object->p112c->f28 > 0.0f) {
          if (g_unk00967804(object) != 0 &&
              ((i32 *)object->p50->p0c)[224] != 0) {
            object->requested_anim = 0xe0;
          } else {
            Unk004caa70Pick((Unk004caa70 *)object, object->p112c->f28,
                            (*(u32 *)((u8 *)object->p54->p24 + 0x13c) & 8) ==
                                0);
          }
        } else if (((object->flags130c & 0x80000) != 0 ||
                    object->weapon_scale_state == 1) &&
                   ((i32 *)object->p50->p0c)[25] != 0) {
          object->requested_anim = 0x19;
        }
      }
      if (g_unk00ac757c != 0 && g_unk00ac757c((char *)object, 0)) {
        switch (object->requested_anim) {
        case 1:
          object->requested_anim = 0x75;
          break;
        case 4:
          object->requested_anim = 0x71;
          break;
        case 0:
          object->requested_anim = 0x72;
          break;
        case 3:
          object->requested_anim = 0x73;
          break;
        case 5:
          object->requested_anim = 0x74;
          break;
        }
      }
      FUN_004cab90((MvAnim004cab90 *)object);
    }
  }
  FUN_0040207c(object);
  u16 anim = object->requested_anim;
  if (anim == 5 || ((object->p54->model_flags & 0x20) != 0 &&
                    (anim == 0x28 || anim == 0x4b || anim == 0x4c))) {
    self->f123c += FRAMETIME;
  } else {
    self->f123c = 0.0f;
  }
  AnimationWeaponEffect(object);
}

struct Unk4cfbb0Sub {
  char pad0[0x14];
  i32 f14;
};
struct Unk4cfbb0Res {
  char pad0[0xc];
  Unk4cfbb0Sub *p;
};

// FUNCTION: LEGOBATMAN 0x004cfbb0
void FUN_004cfbb0(GameObject_s *obj) {
  if ((CInfo[obj->b9db].flags & 0x10) != 0) {
    obj->requested_anim = obj->s9d0;
    return;
  }
  if (obj->b9db == 0x1e &&
      (*(Unk4cfbb0Res **)((char *)obj + 0x50))->p->f14 != 0) {
    obj->requested_anim = 5;
    return;
  }
  ((MoveUnk4cc9f0Obj *)obj)->Update();
  if (Unk005cfd70((char *)obj) != 0) {
    obj->requested_anim = 5;
    FUN_004cab90((MvAnim004cab90 *)obj);
  } else {
    if (obj->requested_anim != 5) {
      Unk4cfe00Info *info = *(Unk4cfe00Info **)((char *)obj + 0x112c);
      if ((info->b5a & 2) == 0 && info->f28 > 0.0f) {
        Beast_ChooseAnim((BeastView *)obj);
      }
    }
    FUN_004cab90((MvAnim004cab90 *)obj);
  }
}

i32 RotDiff(u16 current, u16 target);
extern "C" f32 NuFsqrt(f32 f);

// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 g_unk00aca574;

// STUB: LEGOBATMAN 0x004cfc70
void FUN_004cfc70(GameObject_s *obj) {
  Unk_GameObject112c *info = obj->p112c;
  if ((CInfo[obj->b9db].flags & 0x10) != 0 &&
      ((void **)obj->p50->p0c)[obj->s9d0] != 0) {
    obj->requested_anim = obj->s9d0;
  } else if ((obj->flags1310 & 0x10000000) != 0 && g_unk00aca574 == 0) {
    if (obj->s162c != -1 && ((void **)obj->p50->p0c)[obj->s162c] != 0) {
      obj->requested_anim = obj->s162c;
    } else {
      obj->requested_anim = *(i16 *)((char *)obj + 0x1632);
    }
  } else {
    i16 anim = *(i16 *)((char *)obj + 0x1632);
    if (anim == -1 || ((void **)obj->p50->p0c)[anim] == 0) {
      anim = obj->s162c;
    }
    obj->requested_anim = anim;
    NuFsqrt(obj->velocity.x * obj->velocity.x +
            obj->velocity.z * obj->velocity.z);
    RotDiff(*(u16 *)((char *)obj + 0x15aa), obj->u246);
    if (info->f28 > (f64)0.8f && ((void **)obj->p50->p0c)[0x26] != 0) {
      obj->requested_anim = 0x26;
    } else if (info->f28 > (f64)0.8f && ((void **)obj->p50->p0c)[0x4f] != 0) {
      obj->requested_anim = 0x4f;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004cfe00
void Animate_SpecialHalf(GameObject_s *obj) {
  Unk4cfe00Info *info;
  obj->requested_anim = obj->s162c;
  info = *(Unk4cfe00Info **)((char *)obj + 0x112c);
  if ((info->b5a & 2) == 0 && info->f28 > 0.0f) {
    obj->requested_anim = *(u16 *)((char *)obj + 0x1630);
  }
  FUN_0040207c(obj);
}

// FUNCTION: LEGOBATMAN 0x004cfe50
void Cheat_SpecialHits(float damage, nuvec_s *position) {
  char *hits[14] = {"Pow!",   "Smack!", "Bing!",   "KaPow!", "Krakt!",
                    "Zowie!", "Clank!", "Crunch!", "Zap!",   "Slap!",
                    "Zoink!", "Splat!", "Biff!",   "Crack!"};
  if (damage != 0.0f && Cheat_IsOn(&g_unk00936f10[8]))
    AddGameMessage(hits[qrand() / (0xffff / 14 + 1)], position, 0.0f, 0, 2.0f,
                   0xff, 0xff, 0xff, 0x47, 0.2f);
}

// Vertical (gravity) velocity update for a game object, raw offsets only.
// GLOBAL: LEGOBATMAN 0x009cb0bc
extern f32 g_unk009cb0bc;
// GLOBAL: LEGOBATMAN 0x009cb0b8
extern f32 g_unk009cb0b8;
// GLOBAL: LEGOBATMAN 0x009ca80c
extern GravityLevel *g_unk009ca80c;
// GLOBAL: LEGOBATMAN 0x009ca810
extern GravityLevel *g_unk009ca810;
// GLOBAL: LEGOBATMAN 0x009ca878
extern GravityLevel *g_unk009ca878;
// GLOBAL: LEGOBATMAN 0x009ca85c
extern GravityLevel *g_unk009ca85c;
// GLOBAL: LEGOBATMAN 0x009ca860
extern GravityLevel *g_unk009ca860;
// GLOBAL: LEGOBATMAN 0x009ca864
extern GravityLevel *g_unk009ca864;
// GLOBAL: LEGOBATMAN 0x009364d4
extern u16 g_unk009364d4;
// GLOBAL: LEGOBATMAN 0x009364d8
extern u16 g_unk009364d8;
// GLOBAL: LEGOBATMAN 0x009364cc
extern u16 g_unk009364cc;
// GLOBAL: LEGOBATMAN 0x00936518
extern u16 g_unk00936518;
// GLOBAL: LEGOBATMAN 0x00936514
extern u16 g_unk00936514;
// GLOBAL: LEGOBATMAN 0x00961a88
extern u16 g_unk00961a88;
// GLOBAL: LEGOBATMAN 0x00960578
extern i32 g_unk00960578;
// GLOBAL: LEGOBATMAN 0x009623cc
extern u32 g_unk009623cc[][7];
// GLOBAL: LEGOBATMAN 0x00942e14
extern f32 g_unk00942e14;
// GLOBAL: LEGOBATMAN 0x00942e10
extern f32 g_unk00942e10;
// GLOBAL: LEGOBATMAN 0x00960be0
extern f32 g_unk00960be0;
// GLOBAL: LEGOBATMAN 0x00a95fa4
extern f32 g_unk00a95fa4;
// GLOBAL: LEGOBATMAN 0x008514cc
extern const f32 g_unk008514cc;
// GLOBAL: LEGOBATMAN 0x00851b4c
extern const f32 g_unk00851b4c;
f32 NuSinApprox(i32 angle);
// Stand-in for 0x004b8660 (lives in jumping_unk.cpp): gives FUN_004cffa0 its
// register convention.
static i32 IsAFallAnim(i32 animation) {
  if (animation == 5) {
    return 1;
  }
  if (animation == 40) {
    return 1;
  }
  if (animation == 75) {
    return 1;
  }
  if (animation == 76) {
    return 1;
  }
  return animation == 116;
}
f32 SeekValF(f32 current, f32 target, f32 rate);
i32 FUN_0050d6a0(void);
f32 FUN_004b8690(void *obj);
f32 FUN_004b8940(void *obj, f32 *out);
i32 IsByte9e1NotEight(void *obj);
i32 Unk_0065c4c0(char *obj);

struct GravityLevel {
  char pad0[0x64 - 0x0];
  u32 flags; // 0x64
};
struct GravityType {
  char pad0[0xb8 - 0x0];
  f32 gravity; // 0xb8
  char padbc[0xdc - 0xbc];
  f32 jump_hold_duration; // 0xdc
  char pade0[0x13c - 0xe0];
  u32 flags13c; // 0x13c
  char pad140[0x144 - 0x140];
  u32 flags144; // 0x144
  char pad148[0x14c - 0x148];
  u32 flags14c; // 0x14c
  char pad150[0x22b - 0x150];
  i8 hover_fall_mode; // 0x22b
};
struct GravityData {
  char pad0[0x4 - 0x0];
  u32 model_flags; // 0x4
  char pad8[0x24 - 0x8];
  GravityType *type; // 0x24
};
struct GravityModel {
  char pad0[0xc - 0x0];
  void **anims; // 0xc
};
// What ApplyGravity (0x004cffa0) reads, names after the saga GAMEOBJECT.
struct GravityObj {
  char pad0[0x39 - 0x0];
  u8 anim_blending; // 0x39
  char pad3a[0x3e - 0x3a];
  i16 animation; // 0x3e
  char pad40[0x50 - 0x40];
  GravityModel *model; // 0x50
  GravityData *data;   // 0x54
  char pad58[0x5c - 0x58];
  nuvec_s position; // 0x5c
  nuvec_s velocity; // 0x68
  char pad74[0x84 - 0x74];
  f32 collision_y; // 0x84
  char pad88[0xa8 - 0x88];
  f32 scale; // 0xa8
  char padac[0x194 - 0xac];
  f32 upper_y; // 0x194
  char pad198[0x1a0 - 0x198];
  f32 lower_y; // 0x1a0
  char pad1a4[0x1ac - 0x1a4];
  f32 origin_y; // 0x1ac
  char pad1b0[0x1fc - 0x1b0];
  u32 flags1fc; // 0x1fc
  char pad200[0x21c - 0x200];
  f32 floor_height; // 0x21c
  f32 water_height; // 0x220
  char pad224[0x24c - 0x224];
  u8 b24c;         // 0x24c
  u8 ground_flags; // 0x24d
  char pad24e[0x24f - 0x24e];
  u8 ground_layer; // 0x24f
  char pad250[0x251 - 0x250];
  i8 surface; // 0x251
  char pad252[0x254 - 0x252];
  u8 draw_result; // 0x254
  char pad255[0x8ac - 0x255];
  f32 contact_y; // 0x8ac
  char pad8b0[0x988 - 0x8b0];
  f32 hover_target_y; // 0x988
  f32 f98c;           // 0x98c
  char pad990[0x9a8 - 0x990];
  GravityObj *force_target; // 0x9a8
  char pad9ac[0x9d0 - 0x9ac];
  u16 action; // 0x9d0
  char pad9d2[0x9d9 - 0x9d2];
  u8 context_phase; // 0x9d9
  char pad9da[0x9db - 0x9da];
  i8 context; // 0x9db
  char pad9dc[0x9df - 0x9dc];
  u8 jump_kind; // 0x9df
  char pad9e0[0x9e4 - 0x9e0];
  u32 flags9e4; // 0x9e4
  char pad9e8[0x112c - 0x9e8];
  SmartBombPads *pad; // 0x112c
  char pad1130[0x1158 - 0x1130];
  i32 takeover_source; // 0x1158
  char pad115c[0x1160 - 0x115c];
  GravityObj *p1160; // 0x1160
  i32 i1164;         // 0x1164
  char pad1168[0x1210 - 0x1168];
  f32 jump_timer; // 0x1210
  char pad1214[0x1224 - 0x1214];
  f32 terrain_offset; // 0x1224
  char pad1228[0x122c - 0x1228];
  f32 fall_recovery_timer; // 0x122c
  char pad1230[0x1244 - 0x1230];
  f32 fall_hover_height; // 0x1244
  char pad1248[0x127c - 0x1248];
  f32 f127c; // 0x127c
  char pad1280[0x130c - 0x1280];
  u32 flags130c; // 0x130c
  char pad1310[0x131c - 0x1310];
  u8 jump_state; // 0x131c
  char pad131d[0x137c - 0x131d];
  i32 i137c; // 0x137c
  char pad1380[0x1410 - 0x1380];
  u8 b1410; // 0x1410
  char pad1411[0x1418 - 0x1411];
  u32 flags1418; // 0x1418
  char pad141c[0x1450 - 0x141c];
  f32 surface_normal_y; // 0x1450
  char pad1454[0x1524 - 0x1454];
  f32 bottom; // 0x1524
  f32 top;    // 0x1528
  char pad152c[0x155c - 0x152c];
  f32 hover_override; // 0x155c
  char pad1560[0x1570 - 0x1560];
  f32 fall_timer; // 0x1570
  char pad1574[0x15b0 - 0x1574];
  u16 character; // 0x15b0
  char pad15b2[0x15c0 - 0x15b2];
  u8 contact_count; // 0x15c0
  char pad15c1[0x15c2 - 0x15c1];
  u8 movement_mode; // 0x15c2
  char pad15c3[0x15f4 - 0x15c3];
  i32 i15f4; // 0x15f4
};

// FUNCTION: LEGOBATMAN 0x004cff90
i32 Unk_004cff90(void) { return 0; }

// STUB: LEGOBATMAN 0x004cffa0
// Saga ApplyGravity.
void FUN_004cffa0(void *obj, f32 *gravity, f32 hover_height, f32 seek_rate,
                  f32 *ground_height) {
  GravityObj *object = (GravityObj *)obj;
  GravityObj *target;
  f32 acceleration;
  f32 target_ground_height;
  f32 target_velocity;
  f32 floor_height;
  f32 offset;
  f32 pull;
  f32 middle;
  f32 origin_height;
  f32 previous_velocity;
  f32 duration;
  u32 flags;
  i32 special = 0;
  i32 hover_mode = 0;
  i32 hold_jump;

  f32 extra_hover_offset = g_unk009cb0bc;
  g_unk009cb0bc = 0.0f;
  if (object->character == g_unk00936438 && WORLD->level == g_unk009ca80c &&
      object->b24c == 0xff && object->context == 0x4f) {
    special = 1;
    hover_height = 1.0f;
  } else if (object->character == g_unk009364d4 &&
             WORLD->level == g_unk009ca810 && object->b24c == 0xff &&
             object->context == 0x4f) {
    special = 1;
    hover_height = 1.4f;
  } else if (object->character == g_unk009364d8 &&
             WORLD->level == g_unk009ca878 && object->b24c == 0xff &&
             object->context == 0x4f) {
    if (FUN_0050d6a0() == 1) {
      special = 1;
      hover_height = 1.5f;
    }
  }
  if ((object->data->type->flags14c & 0x2000) != 0 && object->surface >= 0 &&
      object->surface < 0x20 &&
      (g_unk009623cc[object->surface][0] & 0x200) != 0) {
    hover_height = 0.1f;
  }
  if (object->character == g_unk00936518 && object->i1164 == 2 &&
      object->p1160->character == g_unk00936514) {
    return;
  }
  if (object->i137c != 0 || (object->flags1fc & 0x20) != 0 ||
      object->i15f4 != 0) {
    return;
  }
  if (special == 0 && (CInfo[object->context].flags & 0x400) != 0 &&
      (object->context != 0x44 ||
       ((g_unk00961a88 == 0xffff || object->action != g_unk00961a88) &&
        ((u16)g_unk009618d0 == 0xffff ||
         object->action != (u16)g_unk009618d0)))) {
    return;
  }
  if (object->context == 0x5f && (object->flags9e4 & 0x200) != 0) {
    return;
  }
  if (object->context == 0x62 && !IsByte9e1NotEight(object)) {
    return;
  }
  if (object->context == 0x4b) {
    if (!Unk_0065c4c0((char *)object)) {
      return;
    }
    if (g_unk00960578 != -1 && (object->context == g_unk00960578 ||
                                (object->flags1418 & 0x4000) != 0)) {
      return;
    }
    acceleration = -1.0f;
    gravity = &acceleration;
  } else if (object->f127c > 0.0f && Unk_0065c4c0((char *)object)) {
    if (object->f127c >= 0.3f && object->context == -1 &&
        (object->pad->buttons_held & g_unk0095f728) != 0 &&
        (object->data->type->flags144 & 0x10) == 0) {
      return;
    }
    if (object->ground_flags == 0 && object->velocity.y < 0.0f) {
      if (object->velocity.y < -1.0f) {
        object->velocity.y = -1.0f;
      }
      acceleration = -1.0f;
      gravity = &acceleration;
    }
  }
  flags = object->flags1fc;
  if ((flags & 4) != 0 || (object->b1410 & 8) != 0 || object->context == 0x2c) {
    return;
  }
  if ((object->flags130c & 0x20) != 0 ||
      ((object->data->model_flags & 0x2000) == 0 &&
       (object->context == 0x23 || object->context == 0x24))) {
    object->velocity.y = 0.0f;
    return;
  }
  if ((WORLD->level->flags & 0x40000) != 0 && gravity == NULL &&
      !object->data->type->gravity) {
    return;
  }
  if (object->movement_mode == 4) {
    return;
  }

  i8 context = object->context;
  if (context == 0x22) {
    hover_height = g_unk009cb0b8;
    seek_rate = 8.0f;
  } else if (context == 0x42) {
    hover_height = g_unk00942e14;
    seek_rate = 8.0f;
  } else if (context == 0x1c && object->force_target != NULL &&
             ((object->force_target->flags130c & 0x80) != 0 ||
              (object->force_target->flags130c & 0x100) != 0)) {
    target = object->force_target;
    if (target->context_phase == 1) {
      return;
    }
    if ((target->flags130c & 0x400) == 0 &&
        ((target->flags130c & 0x100) == 0 ||
         (object->data->type->flags13c & 0x4000) == 0)) {
      target_ground_height = target->lower_y;
      ground_height = &target_ground_height;
      hover_height = (target->upper_y - target->lower_y) * 0.75;
      seek_rate = 8.0f;
    }
  } else if (context == 0x5d && object->hover_target_y != 1.0e9 &&
             object->context_phase != 2) {
    target_velocity = (object->position.y - object->hover_target_y) *
                      object->data->type->gravity * 0.333f;
    object->velocity.y = SeekValF(object->velocity.y, target_velocity, 8.0f);
    return;
  }

  if (object->hover_override != 1.0e9) {
    hover_height = object->hover_override;
  }
  if (hover_height != 0.0f && object->fall_recovery_timer > 0.0f) {
    if (object->data->type->hover_fall_mode == 2 && (flags & 0x80) != 0) {
      if (object->fall_recovery_timer > 0.0f &&
          object->fall_hover_height != 2.0e6) {
        hover_mode = 2;
        if (object->fall_recovery_timer >= 0.6f) {
          object->fall_hover_height =
              object->fall_hover_height - FRAMETIME * 3.0;
        }
      }
    } else {
      hover_height = hover_height - object->fall_recovery_timer * 0.5;
    }
  }
  if (context != 0x33) {
    if ((object->ground_flags & 1) != 0 && object->contact_count == 0 &&
        !object->velocity.y && object->surface_normal_y > NuSinApprox(0x438e)) {
      object->ground_flags &= ~1;
    }
    if (!hover_height && (object->ground_flags & 1) != 0) {
      object->velocity.y = 0.0f;
      return;
    }
  }

  hold_jump = 0;
  if (gravity != NULL) {
    acceleration = *gravity;
  } else {
    if (object->floor_height != 2.0e6 && hover_height != 0.0f) {
      if (context == 0x2b) {
        goto default_gravity;
      }
      if (hover_mode == 2) {
        object->terrain_offset = 0.0f;
        target_velocity = (object->position.y - object->fall_hover_height) *
                          object->data->type->gravity * 0.333f;
        object->velocity.y =
            SeekValF(object->velocity.y, target_velocity, seek_rate);
        return;
      }
      if ((object->ground_layer == 7 || object->ground_layer == 0x10) &&
          (g_unk00aca574 != 0 || (object->data->type->flags13c & 0x40) == 0 ||
           object->takeover_source != 0)) {
        if (object->character == g_unk009364cc &&
            WORLD->level == g_unk009ca85c && object->b24c == 0xff) {
          object->water_height = 14.0f;
        }
        if (object->character == g_unk009364cc &&
            WORLD->level == g_unk009ca860 && object->b24c == 0xff) {
          object->water_height = 20.0f;
        }
        if (object->character == g_unk009364cc &&
            WORLD->level == g_unk009ca864 && object->b24c == 0xff) {
          object->water_height = 40.0f;
        }
        FUN_004b8940(object, &target_velocity);
        floor_height = object->water_height + target_velocity;
        if (object->hover_override != 1.0e9) {
          floor_height = object->hover_override + floor_height;
        }
        floor_height += FUN_004b8690(object);
        if (object->draw_result != 0 || FRAMETIME < 0.016666668f) {
          target_velocity = (object->collision_y - floor_height) *
                            object->data->type->gravity * 0.333f;
        } else {
          target_velocity = (object->collision_y - floor_height) *
                            object->data->type->gravity / (FRAMETIME * 180.0);
        }
        object->velocity.y =
            SeekValF(object->velocity.y, target_velocity, seek_rate);
        return;
      }
      floor_height = ground_height != NULL && *ground_height != 2.0e6
                         ? *ground_height
                         : object->floor_height;
      if (object->water_height != 2.0e6 &&
          object->water_height > floor_height && object->ground_layer != 5 &&
          object->ground_layer != 7 && object->ground_layer != 0x10) {
        floor_height = object->water_height;
      }
      floor_height += extra_hover_offset;
      offset = FUN_004b8690(object);
      floor_height += offset;
      hover_height += offset;
      origin_height = object->origin_y;
      if ((object->data->type->flags144 & 0x20000) != 0 ||
          !(g_unk00a95fa4 >= 1.0f) ||
          !((f32)(hover_height * 5.0) + floor_height < origin_height)) {
        object->terrain_offset = hover_height;
        pull = object->data->type->gravity;
        if (object->draw_result != 0 || FRAMETIME < 0.016666668f) {
          target_velocity =
              (origin_height - (floor_height + hover_height)) * pull * 0.333f;
        } else {
          target_velocity = (origin_height - (floor_height + hover_height)) *
                            pull / (FRAMETIME * 180.0);
        }
        object->velocity.y =
            SeekValF(object->velocity.y, target_velocity, seek_rate);
        return;
      }
      goto default_gravity;
    }

    if (context == 0 && object->jump_kind == 4) {
      acceleration = g_unk00960be0;
      goto check_fall;
    }
    if (context == 0 && object->jump_kind == 5) {
      i32 released = 0;
      if (object->surface == 0x1a) {
        object->jump_state = 3;
        released = 1;
      }
      if (released || (object->pad->buttons_held & g_unk0095f728) == 0) {
        if (object->jump_state == 2) {
          object->jump_state = 3;
        }
        object->jump_timer = 0.0f;
      } else if (object->jump_state == 3) {
        acceleration = -1.0f;
        goto check_fall;
      } else if (object->jump_state == 2) {
        object->velocity.y = 0.0f;
        return;
      } else {
        hold_jump = 1;
      }
    }
  default_gravity:
    if ((object->flags1418 & 0x20000) != 0 && object->contact_count == 1) {
      acceleration = object->data->type->gravity * 3.0;
    } else {
      acceleration = object->data->type->gravity;
    }
    if (context == 0x2b) {
      if (object->jump_kind == 3) {
        acceleration = -acceleration;
      } else if (object->jump_kind == 2) {
        acceleration = g_unk00942e10;
      } else if (object->jump_kind == 4) {
        acceleration = -2.0f;
      }
    } else if (g_unk00aca574 != 0 && context == 0x70 &&
               (object->flags9e4 & 0x200) != 0 && object->f98c >= 2.0f) {
      f32 scale = object->f98c - 2.0 + 1.0;
      if (scale > 5.0f) {
        scale = 5.0f;
      }
      acceleration = scale * acceleration;
    }
  check_fall:
    if ((object->ground_flags == 0 && object->contact_count != 0 &&
         object->contact_y <
             (middle = (object->position.y - object->bottom * object->scale) +
                       (object->top - object->bottom) * 0.5 * object->scale) &&
         object->anim_blending == 0 &&
         object->model->anims[object->animation] != NULL &&
         IsAFallAnim(object->animation) != 0) ||
        object->fall_timer > 0.0f) {
      acceleration += acceleration;
      if (acceleration > -5.0f) {
        acceleration = -5.0f;
      }
    }
  }
  previous_velocity = object->velocity.y;
  if (object->ground_flags == 0 || object->ground_flags == 2) {
    object->velocity.y = FRAMETIME * acceleration + object->velocity.y;
  }
  if (context == 0x2b) {
    if (object->jump_kind == 3) {
      if (object->velocity.y < (f64)0.1f) {
        object->velocity.y = 0.1f;
      }
    } else if (object->velocity.y > (f64)-0.1f) {
      object->velocity.y = -0.1f;
    }
  }
  if (hold_jump && previous_velocity > 0.0f && object->velocity.y <= 0.0f) {
    if (object->data->type->jump_hold_duration > 0.0f) {
      object->velocity.y = 0.0f;
      duration = object->data->type->jump_hold_duration;
      object->jump_timer = duration;
      if ((flags & 0x80) == 0) {
        object->jump_timer = duration * 1.5;
      }
      object->jump_state = 2;
    } else {
      object->jump_state = 3;
    }
  }
}

extern i32 g_9cb0c0;
// GLOBAL: LEGOBATMAN 0x00851084
extern f32 g_unk00851084;

// FUNCTION: LEGOBATMAN 0x004d0f60
void FUN_004d0f60(GameObject_s *obj) {
  Unk_GameObject54 *character = obj->p54;
  if (character->model_flags == 0x2000) {
    u8 *data = (u8 *)character->p24;
    if ((*(u32 *)(data + 0x144) & 0x20000) == 0) {
      if (*(f32 *)(data + 0xbc) > 0.0f) {
        f32 height = FUN_004b8940(obj, 0);
        if (height != 0.0f || g_9cb0c0 != 0) {
          FUN_004cffa0(obj, 0, height, g_unk00851084, 0);
          return;
        }
      }
      f32 height =
          obj->b9db == 0x17 ? 0.0f : *(f32 *)((u8 *)obj->p54->p24 + 0xbc);
      FUN_004cffa0(obj, 0, height, g_unk00851b4c, 0);
    }
  } else if (obj->b24d != 0 ||
             *(f32 *)((char *)obj + 0x1210) >=
                 *(f32 *)((u8 *)character->p24 + 0xdc) ||
             obj->surface == 0x1a) {
    u8 *data = (u8 *)character->p24;
    if (data[0x22b] == 2 && *(u8 *)((char *)obj + 0x131c) == 1) {
      FUN_004cffa0(obj, 0, *(f32 *)(data + 0xbc), g_unk00851b4c, 0);
    } else {
      FUN_004cffa0(obj, 0, 0.0f, g_unk00851b4c, 0);
    }
  }
}

// ---- 0x004d1100

struct __declspec(align(16)) Unk4d1100VuVec {
  f32 x, y, z, w;
  Unk4d1100VuVec(f32 ax, f32 ay, f32 az) {
    x = ax;
    y = ay;
    z = az;
    w = 1.0f;
  }
  void Norm() {
    NuVecNorm((nuvec_s *)this, (nuvec_s *)this);
    w = 1.0f;
  }
  Unk4d1100VuVec operator*(f32 s) const {
    return Unk4d1100VuVec(x * s, y * s, z * s);
  }
};

struct Unk4d1100GameChar {
  u8 pad00[0xac];
  f32 walk_speed;       // 0xac
  f32 run_speed;        // 0xb0
  f32 backwards_factor; // 0xb4
  u8 padb8[0xc4 - 0xb8];
  f32 jump_duration; // 0xc4
  u8 padc8[0xd8 - 0xc8];
  f32 velocity_seek_rate; // 0xd8
  u8 paddc[0x108 - 0xdc];
  f32 turn_rate; // 0x108
  f32 f10c;      // 0x10c, turn rate at run speed
  u8 pad110[0x118 - 0x110];
  f32 jump_move_speed_scale; // 0x118
  u8 pad11c[0x130 - 0x11c];
  f32 banking; // 0x130
  f32 f134;    // 0x134, the same for 0x132e in a vehicle area
  u8 pad138[0x13c - 0x138];
  u32 flags13c; // 0x13c
  u8 pad140[0x144 - 0x140];
  u32 flags144; // 0x144
  u32 flags148; // 0x148
  u32 flags14c; // 0x14c
};
struct Unk4d1100CharData {
  u8 pad00[4];
  u32 model_flags; // 0x04
  u8 pad08[0x24 - 8];
  Unk4d1100GameChar *game_character; // 0x24
};
struct Unk4d1100AnimConfig {
  u8 pad00[4];
  u8 flags; // 0x04, 2 = cycles
};
struct Unk4d1100Model {
  u8 pad00[8];
  Unk4d1100AnimConfig **animation_configs; // 0x08
  void **animation_data;                   // 0x0c
};
struct Unk4d1100Pad {
  nupad_s *bound_pad; // 0x00
  u32 buttons_held;   // 0x04
  u8 pad08[0x26 - 8];
  u16 input_angle;     // 0x26
  f32 input_magnitude; // 0x28
  u8 pad2c[0x54 - 0x2c];
  nuvec_s *operator_data; // 0x54
  u8 pad58[0x5a - 0x58];
  u8 flags5a; // 0x5a
};
// What +0x9bc points at; its type goes with the context.
union Unk4d1100Attached {
  struct {
    u8 pad00[0x28];
    f32 yaw28; // 0x28, degrees
    u8 pad2c[0x34 - 0x2c];
    f32 speed34; // 0x34
    u8 pad38[0x44 - 0x38];
    u8 flags44; // 0x44
  } tube;
  struct {
    u8 pad00[0x40];
    nuvec_s floor_position; // 0x40
  } lever;
  struct {
    u8 pad00[0x76];
    u8 flags76; // 0x76
  } buildit;
  struct {
    u8 pad00[0x58];
    nuvec_s position; // 0x58
  } context6d;
  struct {
    u8 pad00[0x28];
    nuvec_s position; // 0x28
    u8 pad34[0x72 - 0x34];
    u16 state72; // 0x72
  } context64;
  struct {
    u8 pad00[0x9c];
    nuvec_s hook_origin; // 0x9c
    u8 pada8[0xd0 - 0xa8];
    nuvec_s rider_target_position; // 0xd0
    u8 paddc[0xe0 - 0xdc];
    u16 pitch_adjustment; // 0xe0
    u8 pade2[0xe8 - 0xe2];
    u8 flagse8; // 0xe8
  } zipup;
};
struct Unk4d1100Bolt {
  u8 pad00[0x88];
  nuvec_s position; // 0x88
  u8 pad94[0x102 - 0x94];
  u8 active; // 0x102
};
struct Unk4d1100Part {
  u8 pad00[0x30];
  nuvec_s position; // 0x30
  u8 pad3c[0x148 - 0x3c];
  u8 active; // 0x148, 1 = in use
};
struct Unk4d1100Climb {
  u8 pad00[0x14];
  u8 flags14; // 0x14
};
struct Unk4d1100Push {
  void *surface; // 0x00
  u8 pad04[0x14 - 4];
  i16 kind14; // 0x14
};
struct Unk4d1100Grabber {
  u8 pad00[0x654];
  f32 turn_scale; // 0x654
  u8 pad658[0x680 - 0x658];
  u16 angle_min; // 0x680
  u16 angle_max; // 0x682
  u8 pad684[0x68a - 0x684];
  u16 last_angle; // 0x68a
  u8 pad68c[0x694 - 0x68c];
  u32 flags694; // 0x694
};
struct Unk4d1100Debris {
  u8 pad00[0x1e0];
  i32 effect1e0; // 0x1e0
};
struct Unk4d1100DebrisSys {
  u8 pad00[8];
  Unk4d1100Debris *entries; // 0x08
};
struct Unk4d1100World {
  u8 pad00[0x138];
  Unk4d1100DebrisSys *debris; // 0x138
  u8 pad13c[0x4800 - 0x13c];
  Unk4d1100Grabber *grabber; // 0x4800
};
struct Unk4d1100Camera {
  u8 pad00[0x11c];
  nuvec_s position; // 0x11c
  u8 pad128[0x1fc - 0x128];
  u16 input_yaw; // 0x1fc
};
struct Unk4d1100Level {
  u8 pad00[0x148];
  f32 f148; // 0x148
  f32 f14c; // 0x14c
};
struct Unk4d1100Action {
  u8 pad00[4];
  u32 flags; // 0x04
};

struct Unk4d1100Obj {
  u8 pad00[8];
  u8 anim_packet[0x10];  // 0x08
  f32 blend_source_time; // 0x18
  u8 pad1c[0x38 - 0x1c];
  u8 anim_flags;              // 0x38
  u8 blending;                // 0x39
  i16 blend_source_animation; // 0x3a
  u8 pad3c[0x50 - 0x3c];
  Unk4d1100Model *character_model;   // 0x50
  Unk4d1100CharData *character_data; // 0x54
  u16 facing_angle;                  // 0x58
  u16 movement_facing_angle;         // 0x5a
  nuvec_s position;                  // 0x5c
  nuvec_s velocity;                  // 0x68
  u8 pad74[0x80 - 0x74];
  nuvec_s collision_position; // 0x80
  nuvec_s start_position;     // 0x8c
  nuvec_s initial_position;   // 0x98
  u8 pada4[0xac - 0xa4];
  f32 collision_radius; // 0xac
  u8 padb0[0x178 - 0xb0];
  nuvec_s collision_min;  // 0x178
  nuvec_s collision_max;  // 0x184
  nuvec_s upper_position; // 0x190
  nuvec_s lower_position; // 0x19c
  u8 pad1a8[0x1f8 - 0x1a8];
  u32 flags1f8;               // 0x1f8
  u32 flags1fc;               // 0x1fc
  nuvec_s movement_direction; // 0x200
  u8 pad20c[0x220 - 0x20c];
  f32 water_height; // 0x220
  u8 pad224[0x244 - 0x224];
  u16 pitch_angle;    // 0x244
  u16 movement_angle; // 0x246
  u16 roll_angle;     // 0x248
  u8 pad24a[0x24c - 0x24a];
  i8 player_index; // 0x24c
  u8 ground_flags; // 0x24d
  u8 pad24e[0x251 - 0x24e];
  i8 floor_surface; // 0x251
  u8 pad252[0x257 - 0x252];
  u8 dead; // 0x257
  u8 pad258[0x94c - 0x258];
  nuvec_s external_force;   // 0x94c
  nuvec_s context_position; // 0x958
  f32 f964;                 // 0x964
  f32 f968;                 // 0x968
  u8 pad96c[0x988 - 0x96c];
  f32 f988;          // 0x988
  f32 context_timer; // 0x98c
  u8 pad990[0x9a0 - 0x990];
  f32 airborne_action_timer; // 0x9a0
  u8 pad9a4[0x9a8 - 0x9a4];
  void *force_target; // 0x9a8
  u8 pad9ac[0x9bc - 0x9ac];
  Unk4d1100Attached *attached; // 0x9bc
  u8 pad9c0[0x9c8 - 0x9c0];
  u16 saved_pitch; // 0x9c8
  u8 pad9ca[0x9d0 - 0x9ca];
  i16 context_animation; // 0x9d0
  u8 pad9d2[0x9d9 - 0x9d2];
  u8 context_phase;     // 0x9d9
  u8 pad9da;            // 0x9da
  i8 character_context; // 0x9db
  u8 pad9dc;            // 0x9dc
  u8 context_variant;   // 0x9dd
  i8 special_move;      // 0x9de
  u8 movement_state;    // 0x9df
  u8 pad9e0[4];
  u32 context_flags; // 0x9e4
  u8 pad9e8[0x1108 - 0x9e8];
  nuvec_s attack_target_position; // 0x1108
  u8 pad1114[0x112c - 0x1114];
  Unk4d1100Pad *pad; // 0x112c
  u8 pad1130[0x1138 - 0x1130];
  Unk4d1100Part *incoming_part; // 0x1138
  Unk4d1100Part *blocked_part;  // 0x113c
  Unk4d1100Part *force_part;    // 0x1140
  Unk4d1100Climb *p1144;        // 0x1144
  u8 pad1148[0x119c - 0x1148];
  Unk4d1100Obj *block_attacker; // 0x119c
  Unk4d1100Obj *incoming_melee; // 0x11a0
  u8 pad11a4[0x11a8 - 0x11a4];
  Unk4d1100Bolt *incoming_bolt; // 0x11a8
  Unk4d1100Bolt *blocked_bolt;  // 0x11ac
  u8 pad11b0[0x11e4 - 0x11b0];
  f32 delayed_turn_timer; // 0x11e4
  u8 pad11e8[0x1220 - 0x11e8];
  f32 directional_seek_multiplier; // 0x1220
  u8 pad1224[0x1254 - 0x1224];
  f32 speed_boost; // 0x1254
  u8 pad1258[0x127c - 0x1258];
  f32 f127c; // 0x127c
  u8 pad1280[0x12f4 - 0x1280];
  u16 delayed_turn_target_angle; // 0x12f4
  u16 force_heading;             // 0x12f6
  u16 current_input_angle;       // 0x12f8
  u8 pad12fa[0x1304 - 0x12fa];
  u16 movement_lean_angle;  // 0x1304
  u16 secondary_lean_angle; // 0x1306
  u16 tertiary_lean_angle;  // 0x1308
  u8 pad130a[0x130c - 0x130a];
  u32 flags130c; // 0x130c
  u8 pad1310[0x1319 - 0x1310];
  u8 block_latch; // 0x1319
  u8 pad131a[0x131c - 0x131a];
  u8 jump_variant_state; // 0x131c
  u8 pad131d[0x132e - 0x131d];
  u16 lean132e; // 0x132e
  u8 pad1330[0x133c - 0x1330];
  f32 seek_scale133c; // 0x133c
  u8 pad1340[0x1350 - 0x1340];
  void *p1350; // 0x1350
  u8 pad1354[0x13c4 - 0x1354];
  nuvec_s *context_target_position; // 0x13c4
  u8 pad13c8[0x1404 - 0x13c8];
  f32 max_y_rot_seek; // 0x1404
  u8 pad1408[0x140c - 0x1408];
  u32 flags140c; // 0x140c
  u32 flags1410; // 0x1410
  u32 flags1414; // 0x1414
  u32 flags1418; // 0x1418
  u8 pad141c[0x1440 - 0x141c];
  nuvec_s target_velocity; // 0x1440
  u8 pad144c[0x1568 - 0x144c];
  f32 animation_speed_multiplier; // 0x1568
  u8 pad156c[0x1578 - 0x156c];
  Unk4d1100Push *push1578; // 0x1578
  u8 pad157c[0x15aa - 0x157c];
  u16 previous_movement_angle; // 0x15aa
  u8 pad15ac[0x15b0 - 0x15ac];
  u16 id15b0; // 0x15b0
  u8 pad15b2[0x15c2 - 0x15b2];
  u8 movement_mode; // 0x15c2
};

// GLOBAL: LEGOBATMAN 0x00960498
extern i32 g_unk00960498;
// GLOBAL: LEGOBATMAN 0x00960528
extern i32 g_unk00960528;
// GLOBAL: LEGOBATMAN 0x0096052c
extern i32 g_unk0096052c;
// GLOBAL: LEGOBATMAN 0x0095fd20
extern nuvec_s g_unk0095fd20;
// GLOBAL: LEGOBATMAN 0x0095fc20
extern i32 g_unk0095fc20;
// GLOBAL: LEGOBATMAN 0x009c5a04
extern i32 g_unk009c5a04;
// GLOBAL: LEGOBATMAN 0x009cb0a0
extern nuvec_s *ForceBackPos;
// GLOBAL: LEGOBATMAN 0x009cb0ac
extern i32 g_unk009cb0ac;
// GLOBAL: LEGOBATMAN 0x00942cb0
extern Unk4d1100Action *g_unk00942cb0;
// GLOBAL: LEGOBATMAN 0x00960314
extern i32 BonusWinner;
// GLOBAL: LEGOBATMAN 0x00936440
extern u16 g_unk00936440;
// GLOBAL: LEGOBATMAN 0x00abe2f0
extern f32 g_unk00abe2f0;
// GLOBAL: LEGOBATMAN 0x00960be4
extern f32 g_unk00960be4;
// GLOBAL: LEGOBATMAN 0x0096560c
extern f32 g_unk0096560c;
// GLOBAL: LEGOBATMAN 0x00aca828
extern Unk4d1100Level *g_unk00aca828;
// GLOBAL: LEGOBATMAN 0x00941748
extern f32 g_unk00941748;
// GLOBAL: LEGOBATMAN 0x0094175c
extern f32 g_unk0094175c;
// GLOBAL: LEGOBATMAN 0x0094344c
extern f32 g_unk0094344c;
// GLOBAL: LEGOBATMAN 0x00943450
extern f32 g_unk00943450;
// GLOBAL: LEGOBATMAN 0x00961b24
extern i16 g_unk00961b24;
// GLOBAL: LEGOBATMAN 0x009677f8
extern f32 g_unk009677f8;
// GLOBAL: LEGOBATMAN 0x00ad1fd8
extern i32 g_unk00ad1fd8;
// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;
// GLOBAL: LEGOBATMAN 0x009623c8
extern TERRSURFACE_s TerSurface[32];

struct WORLDINFO_s;
struct Unk5d7ee0Node;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
i32 Techno_FindOperator(void *target, Unk4d1100Pad **pad,
                        Unk4d1100Obj **operator_object);
void FUN_004b9810(Unk4d1100Obj *object, i32 unused, Unk4d1100Obj **vehicle);
i32 MovingBackwards(Unk4d1100Obj *object);
i32 GameAudio_GetSfxId(i32 sfx);
void PlaySfxById(i32 sfx_id, nuvec_s *position);
extern "C" f32 NuFsqrt(f32 f);
u16 GamePad_InputAngle(Unk4d1100Obj *object, Unk4d1100Pad *pad);
i32 RotDiff(u16 current, u16 target);
i32 RotatingSameDirection(u16 a, u16 b, u16 c);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *difference);
void SeekRotToFacing(Unk4d1100Obj *object);
void SeekRotToBack(Unk4d1100Obj *object);
void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
i32 NuAtan2D(f32 dx, f32 dy);
void *FUN_00601460(void *grabber, void *out);
i32 FaceOpponent(Unk4d1100Obj *object, nuvec_s *position);
i32 FUN_004f4280(Unk4d1100Obj *object);
i32 Move_FaceTarget(Unk4d1100Obj *object);
void GizGetBuildItPlayerPos(Unk4d1100Obj *player, nuvec_s *position,
                            nuvec_s *target);
void GizBuildItPushAwayFromStart(Unk4d1100Obj *player,
                                 Unk4d1100Attached *buildit);
i32 FUN_006451c0(Unk4d1100Obj *object, u16 target);
void FUN_00659c10(Unk4d1100Obj *object);
i32 FUN_005f2420(Unk4d1100Obj *object);
i32 Unk005f1fa0(Unk4d1100Obj *object);
i32 SuperCarry_Carrying(Unk4d1100Obj *object);
i32 WhipObjCheck(Unk4d1100Obj *object);
u32 FUN_0062eed0(Unk4d1100Obj *object);
u32 FUN_0062f2b0(Unk4d1100Obj *object);
i32 SpecialMove_HasNextPhase(Unk4d1100Obj *object);
f32 InverseLerpFactor(f32 a, f32 b, f32 c);
i32 FUN_005e5a20(Unk4d1100Obj *object);
i32 FUN_00659d40(Unk4d1100Obj *object, u16 input);
i32 FUN_0065a0a0(Unk4d1100Obj *object);
i32 FUN_005e2c60(Unk4d1100Obj *object);
i32 FUN_00678170(Unk4d1100Obj *object);
i32 FUN_00608980(Unk4d1100Obj *object);
i32 Unk5e1e80_Calc(Unk4d1100Obj *object);
i32 FUN_00637430(Unk4d1100Obj *object);
i32 Unk_ClimbVelocity_005e4790(Unk4d1100Obj *object);
i32 FUN_005e4080(Unk4d1100Obj *object, u16 input);
void Techno_SetUnk15c2(Unk4d1100Obj *object);
i32 FUN_005adc70(Unk4d1100Obj *object);
extern "C" void Hat_GetAbsTargetPos(Unk4d1100Attached *machine,
                                    nuvec_s *position, i32 a);
i32 FUN_005a7cc0(Unk4d1100Obj *object);
i32 Unk_0040c410(Unk4d1100Obj *object);
i32 SteerTowardsTarget(Unk4d1100Obj *object);
i32 FUN_004f2810(Unk4d1100Obj *object);
i32 FUN_0064bfd0(Unk4d1100Obj *object);
i32 FUN_005d0910(Unk4d1100Obj *object);
i32 FUN_00644dc0(Unk4d1100Obj *object, f32 speed, u16 target);
i32 FUN_005f1ff0(Unk4d1100Obj *object);
void FUN_0062ffc0(Unk4d1100Obj *object);
void FUN_00630320(Unk4d1100Obj *object);
void FUN_0042fec0(Unk4d1100Obj *object);
i32 AnimSpeedXZ(Unk4d1100Model *model, i32 animation, f32 *x, f32 *z);
f32 AnimSpeedZ(Unk4d1100Model *model, i32 animation);
f32 AnimStopFrame(Unk4d1100Model *model, i32 animation);
f32 *AnimPlaying(void *packet, i32 animation, i32 target, i32 source);
extern "C" f32 NuAnimEndFrame(void *animation_data);
i32 FUN_0063a2f0(Unk4d1100Obj *object);
i32 StepBackFromTarget(Unk4d1100Obj *object);
unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);
i32 FUN_005f9ce0(Unk4d1100Obj *object, u16 input, f32 speed, f32 a, f32 b);
i32 FUN_005f23e0(Unk4d1100Obj *object);
void FUN_005d7a10(nuvec_s *points, f32 duration, u32 colour, void **handle,
                  i32 mode, void *owner);
i32 ForcePushed_SetTargetMom(Unk4d1100Obj *object, f32 *seek_rate);
f32 Obj_GetAnimSpeed(Unk4d1100Obj *object);
f32 FUN_0065f200(void *surf, nuvec_s *pos, nuvec_s *out, i32 *outA, i32 *outB,
                 f32 *frac, f32 *frac2, f32 *total);
void FUN_006757a0(Unk4d1100Obj *object, nuvec_s *out);
f32 Unk_0065c5b0(Unk4d1100Obj *object);
void FUN_005f9e70(Unk4d1100Obj *object, f32 *vec);
i32 WorldApplyOffset(f32 *pos);
i32 FUN_0065cad0(Unk4d1100Obj *object);
i32 FUN_005de070(void *world, Unk4d1100Obj *object);

struct BeastWalkChar {
  u8 pad00[0xa8];
  f32 tiptoe_speed; // 0xa8
  f32 walk_speed;   // 0xac
  f32 run_speed;    // 0xb0
};
struct BeastWalkCharData {
  u8 pad00[0x24];
  BeastWalkChar *game_character; // 0x24
};
struct BeastWalkView {
  u8 pad00[0x54];
  BeastWalkCharData *character_data; // 0x54
  u8 pad58[0x112c - 0x58];
  Unk4d1100Pad *pad; // 0x112c
};

// Stand-in for 0x004b9c60 (lives in jumping_unk.cpp): gives FUN_004d1100 its
// register convention.
static __declspec(noinline) f32 MovementWalkingSpeedPC(BeastWalkView *object,
                                                       f32 scale) {
  f32 speed = (object->character_data->game_character->run_speed * scale) / 3.0;
  if (object->pad->input_magnitude <=
      (object->character_data->game_character->tiptoe_speed +
       object->character_data->game_character->walk_speed) *
          0.5) {
    return speed;
  }
  if (object->pad->input_magnitude <=
      (object->character_data->game_character->walk_speed +
       object->character_data->game_character->run_speed) *
          0.5) {
    speed += speed;
  } else {
    speed *= 3.0;
  }
  return speed;
}

#define WORLD_4D1100 ((Unk4d1100World *)WORLD)

// Moves and turns a player-controlled character that walks where the stick
// points. Batman's version of saga legogame/move.cpp MovePlayer_DIRECTIONAL.
// FUNCTION: LEGOBATMAN 0x004d1100
void FUN_004d1100(Unk4d1100Obj *object) {
  Unk4d1100Pad *pad;
  Unk4d1100Obj *operator_object;
  Unk4d1100World *world;
  i32 current_animation;
  u16 input_angle;
  f32 desired_speed;
  f32 turn_override;
  i32 heading_handled;
  u64 context_flags;
  i32 direct_turn;
  i32 move_vertical;
  i32 separate_seek_rates;
  nuvec_s seek_rates;
  i32 secondary_lean;
  f32 turn_rate;
  f32 stop_frame;
  f32 speed_x;
  f32 speed_z;
  u16 pitch;
  u16 roll;
  nuvec_s position;
  nuvec_s *focus;
  nuvec_s target;

  pad = object->pad;
  operator_object = object;
  current_animation = CurrentAnim(object->anim_packet);
  turn_override = 0.0f;
  speed_x = 0.0f;
  speed_z = 0.0f;
  heading_handled = 0;
  direct_turn = 0;
  separate_seek_rates = 0;
  world = (Unk4d1100World *)WorldInfo_CurrentlyActive();
  Techno_FindOperator(object, &pad, &operator_object);
  desired_speed = pad->input_magnitude /
                  operator_object->character_data->game_character->run_speed *
                  object->character_data->game_character->run_speed;

  if ((object->flags130c & 0x20) != 0 && object->character_context != 0x23 &&
      object->character_context != 0x24) {
    Unk4d1100Obj *vehicle;
    FUN_004b9810(object, 0, &vehicle);
    if (vehicle != NULL) {
      object->facing_angle = object->movement_facing_angle =
          object->movement_angle = vehicle->movement_angle;
      object->velocity = vehicle->velocity;
      object->speed_boost = vehicle->speed_boost;
      object->movement_lean_angle = 0;
      object->tertiary_lean_angle = 0;
      object->secondary_lean_angle = 0;
      object->roll_angle = 0;
      object->pitch_angle = 0;
    }
    return;
  }

  object->flags130c &= ~0x40000000;
  if (MovingBackwards(object) || (object->flags1410 & 0x80000) != 0) {
    object->flags1410 |= 0x40000;
  }
  if (object->character_context == 0x35) {
    if (object->ground_flags != 0) {
      object->character_context = -1;
    } else {
      PlaySfxById(GameAudio_GetSfxId(0x90), &object->collision_position);
      object->context_flags |= 0x200;
    }
  }
  turn_rate = 8.0f;
  input_angle = GamePad_InputAngle(object, pad);
  object->flags130c |= 0x800000;
  object->current_input_angle = input_angle;

  if (object->delayed_turn_timer > 0.0f) {
    if (pad->input_magnitude > 0.0f) {
      object->delayed_turn_target_angle = input_angle;
    }
    object->delayed_turn_timer -= FRAMETIME;
    if (object->delayed_turn_timer <= 0.0f) {
      object->movement_facing_angle = object->delayed_turn_target_angle;
    }
  } else if (object->character_model != NULL &&
             (object->character_model->animation_data[12] != NULL ||
              object->character_model->animation_data[119] != NULL) &&
             (object->character_context == -1 ||
              object->character_context == 1) &&
             pad->input_magnitude > 0.0f) {
    if (abs(RotDiff(object->movement_facing_angle, input_angle)) > 0x6aaa) {
      object->delayed_turn_timer = 0.2f;
      object->delayed_turn_target_angle = input_angle;
    }
  }

  if (object->character_context == 0x33 &&
      (object->character_data->game_character->flags13c & 0x200) != 0) {
    object->movement_mode = 2;
  } else if (object->character_context == 0x43 &&
             object->context_variant == 5) {
    SeekRotToFacing(object);
  } else if (object->character_context == g_unk00960498 &&
             object->context_variant == 5 && object->p1144 != NULL &&
             (object->p1144->flags14 & 0x40) != 0) {
    SeekRotToBack(object);
  } else if ((object->character_data->model_flags & 0x100100) == 0x100000) {
    if (object->movement_state == 1) {
      object->pitch_angle = 0;
      object->roll_angle = 0;
    } else {
      if (object->character_context == 0x44 ||
          object->character_context == 0x6e ||
          object->character_context == 0x6f) {
        object->pitch_angle =
            SeekRot(object->pitch_angle, object->saved_pitch, 8.0f);
        object->roll_angle = SeekRot(object->roll_angle, 0, 8.0f);
      } else {
        object->movement_mode = 0;
        if (object->character_context == 0x47) {
          Unk4d1100Attached *attached;
          pitch = object->saved_pitch;
          attached = object->attached;
          if (attached != NULL && (attached->zipup.flagse8 & 1) != 0) {
            pitch -= (i16)((f32)(object->context_timer / 1.5) *
                           attached->zipup.pitch_adjustment);
          }
        } else {
          pitch = 0;
        }
        object->pitch_angle = SeekRot(object->pitch_angle, pitch, 8.0f);
        object->roll_angle = SeekRot(object->roll_angle, 0, 8.0f);
      }
    }
  } else if ((object->character_data->game_character->flags148 & 0x8000000) !=
             0) {
    object->movement_mode = 2;
    if (pad->input_magnitude > 0.0f && WORLD_4D1100->grabber != NULL &&
        (WORLD_4D1100->grabber->flags694 & 0x200) == 0) {
      NuVecRotateX(&position, &g_unk0095fd20,
                   (i32)(desired_speed /
                         object->character_data->game_character->run_speed *
                         2730.0f));
      NuVecRotateY(&position, &position, input_angle);
      FindAnglesZX(&position, &pitch, &roll);
    } else {
      roll = 0;
      pitch = 0;
    }
    object->pitch_angle = SeekRot(object->pitch_angle, pitch, 8.0f);
    object->roll_angle = SeekRot(object->roll_angle, roll, 8.0f);
  }

  context_flags = CInfo[object->character_context].flags;
  if ((context_flags & 0x40) != 0) {
    if (object->velocity.x != 0.0f || object->velocity.z != 0.0f) {
      object->movement_facing_angle =
          NuAtan2D(object->velocity.x, object->velocity.z);
    }
  } else if ((context_flags & 0x4000) != 0) {
    object->movement_facing_angle =
        ((Unk4d1100Camera *)GameCam)->input_yaw + 0x8000;
  } else if ((object->character_data->game_character->flags148 & 0x8000000) !=
             0) {
    if (WORLD_4D1100->grabber != NULL) {
      if ((WORLD_4D1100->grabber->flags694 & 0x200) != 0) {
        u16 low = WORLD_4D1100->grabber->angle_min;
        u16 high = WORLD_4D1100->grabber->angle_max;
        if (pad->input_angle > 0x91c7 && pad->input_angle < 0xee38) {
          input_angle = object->facing_angle + 0x1555;
        } else if (pad->input_angle > 0x11c7 && pad->input_angle < 0x6e38) {
          input_angle = object->facing_angle - 0x1555;
        } else {
          input_angle = object->movement_facing_angle;
        }
        if (pad->input_magnitude > 0.0f) {
          u16 wanted;
          u16 current;
          i32 to_low;
          i32 to_high;
          if (low > high) {
            u16 offset = -low;
            high += offset;
            wanted = input_angle + offset;
            low = 0;
            current = object->facing_angle + offset;
          } else {
            wanted = input_angle;
            current = object->facing_angle;
          }
          to_low = (u16)RotDiff(wanted, low);
          to_high = (u16)RotDiff(high, wanted);
          if (low == 0 && high == 0) {
            object->movement_facing_angle = input_angle;
          } else if (wanted >= low && wanted <= high && current >= low &&
                     current <= high) {
            if ((wanted > current && wanted - current < 0x8000) ||
                (wanted < current && current - wanted < 0x8000)) {
              object->movement_facing_angle = input_angle;
            } else {
              object->movement_facing_angle = object->facing_angle;
            }
          } else if (to_low > to_high && high - current < 0x638e) {
            object->movement_facing_angle = WORLD_4D1100->grabber->angle_max;
          } else if (to_low < to_high && current - low < 0x638e) {
            object->movement_facing_angle = WORLD_4D1100->grabber->angle_min;
          }
        }
      } else {
        focus = (nuvec_s *)FUN_00601460(WORLD_4D1100->grabber, NULL);
        object->movement_facing_angle =
            NuAtan2D(focus->x - object->collision_position.x,
                     focus->z - object->collision_position.z);
      }
    }
  } else if ((object->character_data->game_character->flags144 & 0x1000) == 0 &&
             object->character_context != 0x3d &&
             object->character_context != 0x15 &&
             object->character_context != 0x5a &&
             object->character_context != 0xf &&
             object->character_context != 0x68 &&
             object->character_context != 0x64 &&
             object->character_context != 0x1f &&
             object->character_context != 0x3c &&
             (object->character_context != 0x17 ||
              (object->flags1418 & 4) != 0) &&
             object->character_context != 0x41 &&
             object->character_context != 0xb &&
             (object->character_context != 0 ||
              (object->movement_state != 6 && object->movement_state != 7 &&
               object->movement_state != 9) ||
              (object->context_flags & 0x8000) != 0) &&
             object->character_context != 0x47 &&
             (object->character_context != 0x29 ||
              object->character_model->animation_data[0x57] != NULL ||
              (object->character_data->game_character->flags148 & 1) != 0) &&
             ((object->flags1410 & 0x20000000) != 0 ||
              CurrentAnim(object->anim_packet) != 5) &&
             object->character_context != 0x35) {
    if ((object->character_context == 0x46 ||
         object->character_context == 0x6b ||
         object->character_context == 0x6c) &&
        (object->context_phase == 1 || g_unk0095fc20 == 1)) {
    } else if ((object->flags1fc & 0x80) != 0 &&
               object->character_context == 0x1b &&
               (object->flags130c & 0x200) == 0) {
      if (object->context_phase == 1) {
        object->movement_facing_angle = input_angle;
      } else {
        FaceOpponent(object, NULL);
      }
      turn_override = 0.333f;
    } else if (object->character_context == 0x54) {
      heading_handled = FUN_004f4280(object);
    } else if (object->character_context == 0x1c) {
      heading_handled = Move_FaceTarget(object);
    } else if ((g_unk009c5a04 != 0 && object->character_context == 0x16) ||
               object->character_context == 0x1b) {
      FaceOpponent(object, NULL);
    } else if (object->character_context == 0x22) {
      if (ForceBackPos != NULL) {
        FaceOpponent(object, ForceBackPos);
      }
    } else if (object->character_context == 0x1d) {
      if (object->force_part != NULL && (object->force_part->active & 1) != 0) {
        object->movement_facing_angle = NuAtan2D(
            object->force_part->position.x - object->collision_position.x,
            object->force_part->position.z - object->collision_position.z);
      }
    } else if (object->character_context == 8 ||
               object->character_context == 0x12) {
      if ((object->flags1f8 & 0x40000) == 0) {
        object->movement_facing_angle = object->force_heading;
      }
    } else if (object->character_context == 0x2d) {
      if ((object->flags1f8 & 0x40000) == 0) {
        GizGetBuildItPlayerPos(object, NULL, &position);
        if ((object->attached->buildit.flags76 & 0x20) != 0) {
          GizBuildItPushAwayFromStart(object, object->attached);
        }
        object->movement_facing_angle = NuAtan2D(
            position.x - object->position.x, position.z - object->position.z);
      }
    } else if (object->character_context == 0x10 &&
               (object->context_flags & 0x40) == 0) {
      if (FaceOpponent(object, NULL) != 0) {
        object->movement_facing_angle += 0x8000;
      }
    } else if (object->character_context == 0x33) {
      if (object->velocity.x != 0.0f || object->velocity.z != 0.0f) {
        object->movement_facing_angle =
            NuAtan2D(object->velocity.x, object->velocity.z);
      }
    } else if (object->character_context == 5) {
      if ((object->context_flags & 0xc) == 0) {
        FaceOpponent(object, NULL);
      }
    } else if (object->character_context == 0x26) {
      if (object->special_move == -1 && (object->context_flags & 0x40) == 0 &&
          FaceOpponent(object, NULL) != 0 &&
          (object->context_flags & 0x80) != 0) {
        object->movement_facing_angle += 0x8000;
      }
    } else if (object->character_context == 0x4b &&
               object->context_phase == 1 && FaceOpponent(object, NULL) != 0) {
    } else if (object->character_context == 0x58) {
      heading_handled = FUN_006451c0(object, input_angle);
    } else if (object->character_context == 0x6d &&
               object->context_phase == 0 && object->attached != NULL) {
      position.x = object->attached->context6d.position.x - object->position.x;
      position.y = 0.0f;
      position.z = object->attached->context6d.position.z - object->position.z;
      if (position.x * position.x + position.z * position.z > 0.0001f) {
        object->movement_facing_angle = NuAtan2D(position.x, position.z);
      }
    } else if ((CInfo[object->character_context].flags & 0x2000) != 0) {
      FUN_00659c10(object);
    } else if (object->character_context == 0xa &&
               (g_unk00942cb0[object->context_animation].flags & 0xe000) != 0) {
      object->movement_facing_angle =
          NuAtan2D(object->attack_target_position.x - object->position.x,
                   object->attack_target_position.z - object->position.z);
      u32 action_flags =
          ((Unk4d1100Action *)APIActionInfo)[object->context_animation].flags;
      if ((action_flags & 0x2000) != 0) {
        object->movement_facing_angle += 0x4000;
      } else if ((action_flags & 0x4000) != 0) {
        object->movement_facing_angle -= 0x4000;
      } else {
        object->movement_facing_angle += 0x8000;
      }
    } else if (object->character_context == 0xc) {
      if (object->block_latch == 0) {
        focus = NULL;
        if (object->blocked_bolt != NULL) {
          if (object->blocked_bolt->active != 0) {
            focus = &object->blocked_bolt->position;
          }
        } else if (object->block_attacker != NULL) {
          if ((object->block_attacker->flags1fc & 0x1000) != 0 &&
              object->block_attacker->dead == 0) {
            focus = &object->block_attacker->position;
          }
        } else if (object->blocked_part != NULL &&
                   (object->blocked_part->active & 1) != 0) {
          focus = &object->blocked_part->position;
        }
        if (focus != NULL) {
          object->movement_facing_angle = NuAtan2D(
              focus->x - object->position.x, focus->z - object->position.z);
        }
      }
    } else if (object->character_context == 0x18) {
      focus = NULL;
      if (object->incoming_bolt != NULL) {
        if (object->incoming_bolt->active != 0) {
          focus = &object->incoming_bolt->position;
        }
      } else if (object->incoming_melee != NULL) {
        if ((object->incoming_melee->flags1fc & 0x1000) != 0 &&
            object->incoming_melee->dead == 0) {
          focus = &object->incoming_melee->position;
        }
      } else if (object->incoming_part != NULL &&
                 (object->incoming_part->active & 1) != 0) {
        focus = &object->incoming_part->position;
      }
      if (focus != NULL) {
        object->movement_facing_angle = NuAtan2D(focus->x - object->position.x,
                                                 focus->z - object->position.z);
      }
    } else if (object->character_context == 0x25 &&
               object->context_animation != 0x58) {
      FaceOpponent(object, NULL);
    } else if (object->character_context == 0 && object->movement_state == 3) {
      FaceOpponent(object, NULL);
    } else if (object->character_context == 0x66 && FUN_005f2420(object) != 0) {
    } else if (object->character_context == 0x6d && Unk005f1fa0(object) != 0) {
    } else if (object->context_target_position != NULL) {
      FaceOpponent(object, object->context_target_position);
      object->movement_facing_angle += 0x8000;
    } else if (pad->operator_data != NULL &&
               (CInfo[object->character_context].flags & 1) == 0 &&
               (g_unk00960578 == -1 ||
                (object->character_context != g_unk00960578 &&
                 (object->flags1418 & 0x4000) == 0))) {
      focus = pad->operator_data;
      object->movement_facing_angle = NuAtan2D(focus->x - object->position.x,
                                               focus->z - object->position.z);
    } else if (object->player_index != -1 &&
               object->player_index == BonusWinner) {
      object->movement_facing_angle = NuAtan2D(
          ((Unk4d1100Camera *)GameCam)->position.x - object->position.x,
          ((Unk4d1100Camera *)GameCam)->position.z - object->position.z);
    } else if (pad->input_magnitude > 0.0f &&
               ((((CInfo[object->character_context].flags & 1) == 0 ||
                  ((object->id15b0 == g_unk00936440 ||
                    object->id15b0 == g_unk00936454) &&
                   object->character_context == 0xa)) &&
                 (g_unk00960578 == -1 ||
                  (object->character_context != g_unk00960578 &&
                   (object->flags1418 & 0x4000) == 0))) ||
                SuperCarry_Carrying(object) || WhipObjCheck(object) ||
                (object->character_context == 0x20 &&
                 (object->flags140c & 0x1000) != 0)) &&
               object->delayed_turn_timer <= 0.0f &&
               object->character_context != 0x13 &&
               (object->flags1414 & 0x1000) == 0 &&
               (object->character_context != 0 ||
                (object->context_flags & 0x8000) != 0 ||
                object->movement_state == 0 || object->movement_state == 5 ||
                object->movement_state == 8) &&
               (object->character_context != g_unk00960528 ||
                FUN_0062eed0(object) != 0)) {
      if ((object->flags1fc & 0x80) != 0 || object->character_context != -1 ||
          object->ground_flags != 0 ||
          IsAFallAnim(CurrentAnim(object->anim_packet)) == 0) {
        object->movement_facing_angle = input_angle;
      }
      if (object->character_context == 0x20 &&
          (object->flags140c & 0x1000) != 0) {
        object->movement_facing_angle += 0x8000;
      }
    }
  }

  if (heading_handled == 0) {
    if (object->character_context == 0x33 ||
        (object->flags1410 & 0x4000) != 0) {
      direct_turn = 1;
    } else {
      direct_turn = 0;
    }
    if (SuperCarry_Carrying(object)) {
      turn_rate = object->f988 * 8.0f;
    } else if (object->character_context != 0x1c &&
               object->character_context != 0x26 &&
               object->character_context != 0x33) {
      if (turn_override != 0.0f) {
        turn_rate = turn_override * 8.0f;
      } else {
        f32 factor = InverseLerpFactor(
            NuFsqrt(object->velocity.x * object->velocity.x +
                    object->velocity.z * object->velocity.z),
            0.0f, object->character_data->game_character->run_speed);
        factor = (object->character_data->game_character->f10c -
                  object->character_data->game_character->turn_rate) *
                     factor +
                 object->character_data->game_character->turn_rate;
        turn_rate = factor * 8.0f;
      }
    }
    if ((object->flags1410 & 0x80000) != 0 &&
        (CInfo[object->character_context].flags & 1) == 0 &&
        (g_unk00960578 == -1 || (object->character_context != g_unk00960578 &&
                                 (object->flags1418 & 0x4000) == 0))) {
      object->movement_facing_angle += 0x8000;
    }
    if ((object->flags1410 & 0x4000) != 0) {
      object->movement_angle = object->facing_angle =
          object->movement_facing_angle;
    } else if ((direct_turn == 0 &&
                (turn_override != 0.0f ||
                 (CInfo[object->character_context].flags & 0x200000000ULL) !=
                     0 ||
                 (object->character_data->game_character->flags13c & 0x100) !=
                     0 ||
                 (object->character_context == 0xa &&
                  (object->character_data->game_character->flags14c &
                   0x800000) != 0) ||
                 SuperCarry_Carrying(object) ||
                 (g_unk00abe2f0 != 0.0f && object->character_context == 0x4f) ||
                 SpecialMove_HasNextPhase(object) || WhipObjCheck(object))) ||
               FUN_0062f2b0(object) != 0) {
      if ((object->character_data->game_character->flags13c & 0x100) == 0) {
        if (object->character_context == 0x4b) {
          turn_rate *= 0.333f;
        } else if (object->character_context == 0x62) {
          turn_rate *= 0.5f;
        } else if (g_unk00abe2f0 != 0.0f && object->character_context == 0x4f) {
          turn_rate = g_unk00960be4 * turn_rate;
        } else if (object->character_context == 0xa) {
          turn_rate *= 0.275f;
        } else if (SpecialMove_HasNextPhase(object)) {
          turn_rate *= 0.5f;
        }
      }
      if (object->max_y_rot_seek > 0.0f && turn_rate > object->max_y_rot_seek) {
        turn_rate = object->max_y_rot_seek;
      }
      object->facing_angle =
          TurnRot(object->facing_angle, object->movement_facing_angle,
                  (i32)(turn_rate * 16384.0f), NULL);
      object->movement_angle =
          SeekRot(object->movement_angle, object->facing_angle, 10.0f);
      object->movement_facing_angle = object->facing_angle;
    } else if ((object->character_data->game_character->flags148 & 0x8000000) !=
                   0 &&
               world->grabber != NULL &&
               (world->grabber->flags694 & 0x200) != 0) {
      Unk4d1100Grabber *grabber = world->grabber;
      if (object->pad->input_magnitude == 0.0f) {
        object->facing_angle =
            SeekRot(object->facing_angle, object->movement_facing_angle,
                    grabber->turn_scale * turn_rate);
        object->movement_angle = object->facing_angle;
        if (grabber->turn_scale > 0.0f) {
          grabber->turn_scale -= FRAMETIME * 2.0f;
          if (grabber->turn_scale < 0.0f) {
            grabber->turn_scale = 0.0f;
            grabber->last_angle = object->facing_angle;
          }
        }
      } else if (grabber->last_angle != object->facing_angle &&
                 !RotatingSameDirection(object->facing_angle,
                                        grabber->last_angle,
                                        object->movement_facing_angle)) {
        object->facing_angle =
            SeekRot(object->facing_angle, grabber->last_angle,
                    world->grabber->turn_scale * turn_rate);
        object->movement_facing_angle = grabber->last_angle;
        object->movement_angle = object->facing_angle;
        world->grabber->turn_scale -= FRAMETIME * 4.0f;
        if (world->grabber->turn_scale < 0.0f) {
          world->grabber->turn_scale = 0.0f;
          grabber->last_angle = object->facing_angle;
        }
      } else {
        grabber->last_angle = object->movement_facing_angle;
        object->facing_angle =
            SeekRot(object->facing_angle, object->movement_facing_angle,
                    world->grabber->turn_scale * turn_rate);
        object->movement_angle = object->facing_angle;
        if (world->grabber->turn_scale < 1.0f) {
          world->grabber->turn_scale += FRAMETIME * 2.0f;
          if (world->grabber->turn_scale > 1.0f) {
            world->grabber->turn_scale = 1.0f;
          }
        }
      }
    } else {
      if (object->max_y_rot_seek > 0.0f && turn_rate > object->max_y_rot_seek) {
        turn_rate = object->max_y_rot_seek;
      }
      object->facing_angle = SeekRot(object->facing_angle,
                                     object->movement_facing_angle, turn_rate);
      object->movement_angle = object->facing_angle;
    }
  }

  if (FUN_005e5a20(object)) {
    if ((object->attached->tube.flags44 & 0x20) != 0) {
      i32 angle = (i32)(object->attached->tube.yaw28 * 182.04444885253906);
      f32 cosine;
      f32 *out = &cosine;
      *out = NuCosApprox(angle);
      Unk4d1100VuVec direction(NuSinApprox(angle), 0.0f, cosine);
      direction.Norm();
      object->target_velocity =
          *(nuvec_s *)&(direction * object->attached->tube.speed34);
    } else {
      object->target_velocity.y = object->attached->tube.speed34;
    }
  } else {
    object->target_velocity.y = 0.0f;
  }
  move_vertical = 0;
  seek_rates.x = object->character_data->game_character->velocity_seek_rate;
  if (object->movement_direction.x != 0.0f ||
      object->movement_direction.z != 0.0f) {
    object->target_velocity.x = object->movement_direction.x;
    object->target_velocity.z = object->movement_direction.z;
    object->movement_direction.z = 0.0f;
    object->movement_direction.x = 0.0f;
    object->flags130c |= 0x40000000;
  } else if (g_unk00960578 != -1 &&
             (object->character_context == g_unk00960578 ||
              (object->flags1418 & 0x4000) != 0)) {
    object->position = object->start_position;
    object->collision_position = object->initial_position;
    object->target_velocity.x = SeekValF(object->target_velocity.x, 0.0f, 5.0f);
    object->target_velocity.z = SeekValF(object->target_velocity.z, 0.0f, 5.0f);
  } else if (object->character_context == 0x57) {
    object->position = object->start_position;
    object->collision_position = object->initial_position;
    object->velocity = v000;
  } else if (object->character_context == 0x45) {
    move_vertical = FUN_00659d40(object, input_angle);
  } else if (object->character_context == 0x78) {
    move_vertical = FUN_0065a0a0(object);
  } else if (object->character_context == 0x55) {
    move_vertical = FUN_005e2c60(object);
  } else if (object->character_context == 0x69) {
    move_vertical = FUN_00678170(object);
  } else if (object->character_context == 0x62 &&
             (object->context_flags & 0x100000) != 0) {
    move_vertical = FUN_00608980(object);
  } else if (object->character_context == 0x5b) {
    move_vertical = Unk5e1e80_Calc(object);
  } else if (object->character_context == 0x67) {
    move_vertical = FUN_00637430(object);
  } else if (object->character_context == 0x27 ||
             object->character_context == 0x28 ||
             object->character_context == 0x59) {
    object->velocity.x = object->target_velocity.x =
        NuSinApprox(object->movement_facing_angle);
    object->velocity.z = object->target_velocity.z =
        NuCosApprox(object->movement_facing_angle);
    if (object->push1578 != NULL && object->push1578->kind14 == g_unk00ad1fd8) {
      nuvec_s nearest;
      nuvec_s offset;
      i32 a;
      i32 b;
      f32 distance;
      f32 length;
      FUN_0065f200(object->push1578->surface, &object->collision_position,
                   &nearest, &a, &b, NULL, NULL, NULL);
      NuVecSub(&offset, &nearest, &object->collision_position);
      distance = NuVecMag(&offset);
      NuVecScale(&offset, &offset, 10.0f);
      length = NuVecMag(&offset);
      if (length * FRAMETIME > distance) {
        NuVecScale(&offset, &offset, distance / length);
      }
      NuVecAdd(&object->target_velocity, &object->target_velocity, &offset);
      object->push1578 = NULL;
    }
  } else if (object->character_context == 0x4e) {
    move_vertical = Unk_ClimbVelocity_005e4790(object);
  } else if (object->character_context == 0x43) {
    move_vertical = FUN_005e4080(object, input_angle);
    if (object->context_variant != 5) {
      seek_rates.x = seek_rates.y = seek_rates.z = 10.0f;
    }
  } else if (object->character_context == 0x46 ||
             object->character_context == 0x6b ||
             object->character_context == 0x6c) {
    Techno_SetUnk15c2(object);
    move_vertical = FUN_005adc70(object);
  } else if (object->character_context == 0x4a) {
    if ((object->flags1f8 & 0x40000) == 0) {
      target = object->attached->lever.floor_position;
      turn_rate = object->f988 * 10.0f + 5.0f;
      object->target_velocity.x = (target.x - object->position.x) * turn_rate;
      object->target_velocity.z = (target.z - object->position.z) * turn_rate;
    }
  } else if (object->character_context == 0xb) {
    if ((object->flags1f8 & 0x40000) == 0) {
      Hat_GetAbsTargetPos(object->attached, &target, 1);
      turn_rate = object->f988 * 10.0f + 5.0f;
      object->target_velocity.x = (target.x - object->position.x) * turn_rate;
      object->target_velocity.z = (target.z - object->position.z) * turn_rate;
    }
  } else if (object->character_context == 0x51) {
    move_vertical = FUN_005a7cc0(object);
  } else if (object->character_context == 0x53) {
    move_vertical = Unk_0040c410(object);
  } else if (object->character_context == 0x5c) {
    move_vertical = SteerTowardsTarget(object);
  } else if (object->character_context == 0x4c) {
    move_vertical = FUN_004f2810(object);
  } else if (object->character_context == 0x44 ||
             object->character_context == 0x6e ||
             object->character_context == 0x6f) {
    move_vertical = FUN_0064bfd0(object);
  } else if (object->character_context == 0x4f) {
    move_vertical = FUN_005d0910(object);
    seek_rates.y = seek_rates.x;
    seek_rates.x = seek_rates.z = 2.0f;
    separate_seek_rates = 1;
  } else if (object->character_context == 0x58) {
    move_vertical = FUN_00644dc0(object, desired_speed, input_angle);
  } else if (object->character_context == 0x6d) {
    move_vertical = FUN_005f1ff0(object);
  } else if (object->character_context == g_unk00960528 &&
             object->special_move != -1) {
    FUN_0062ffc0(object);
  } else if (object->character_context == g_unk0096052c &&
             object->special_move != -1 && object->force_target != NULL) {
    FUN_00630320(object);
  } else if (object->character_context == 0x71) {
    FUN_0042fec0(object);
  } else if (object->character_context != 5 &&
             !((object->flags1418 & 0x20000) != 0 &&
               object->character_context == -1) &&
             AnimSpeedXZ(object->character_model, current_animation, &speed_x,
                         &speed_z)) {
    if (!(FUN_0063a2f0(object) && StepBackFromTarget(object))) {
      f32 *frame;
      position.x = speed_x * object->animation_speed_multiplier;
      position.z = speed_z * object->animation_speed_multiplier;
      if ((object->flags1418 & 0x20000) != 0 &&
          object->character_context == 0x26) {
        position.x *= g_unk0096560c;
        position.z *= g_unk0096560c;
      }
      stop_frame = AnimStopFrame(object->character_model, current_animation);
      frame = AnimPlaying(object->anim_packet, current_animation, 1, 0);
      if ((stop_frame > 1.0f && frame != NULL && *frame >= stop_frame) ||
          (frame != NULL && object->ground_flags != 0 &&
           object->character_model->animation_data[current_animation] != NULL &&
           (object->character_model->animation_configs[current_animation]
                ->flags &
            2) == 0 &&
           (object->anim_flags & 1) != 0)) {
        object->target_velocity.x = 0.0f;
        object->target_velocity.z = 0.0f;
        if (!(object->ground_flags != 0 && object->floor_surface >= 0 &&
              object->floor_surface < 32 &&
              (TerSurface[object->floor_surface].f0 < 1.0f ||
               Cheats_CheckFlags(0x20000000) != 0))) {
          object->velocity.x = 0.0f;
          object->velocity.z = 0.0f;
        }
      } else {
        u16 angle;
        angle =
            (object->character_data->game_character->flags13c & 0x100) != 0 &&
                    direct_turn == 0
                ? object->facing_angle
                : object->movement_facing_angle;
        position.y = object->target_velocity.y;
        NuVecRotateY(&object->target_velocity, &position, angle);
      }
    }
  } else if (object->character_context == 0x33) {
    move_vertical = FUN_005f9ce0(object, input_angle, desired_speed,
                                 g_unk00aca828->f148, g_unk00aca828->f14c);
  } else if (object->character_context == 0x5a) {
    if (object->context_phase > 0 || (object->flags1fc & 2) != 0 ||
        g_unk009cb0ac == 0) {
      object->target_velocity.x = 0.0f;
      object->target_velocity.z = 0.0f;
    } else {
      object->target_velocity.x = -NuSinApprox(object->movement_facing_angle) *
                                  object->external_force.z;
      object->target_velocity.z = -NuCosApprox(object->movement_facing_angle) *
                                  object->external_force.z;
    }
  } else if (object->character_context == 0x66 && FUN_005f23e0(object) != 0) {
  } else {
    context_flags = CInfo[object->character_context].flags;
    if ((context_flags & 2) != 0) {
      object->target_velocity.x = 0.0f;
      object->target_velocity.z = 0.0f;
    } else if (object->character_context == 0x21) {
      object->target_velocity.x =
          -NuSinApprox(object->movement_facing_angle) * g_unk00941748;
      object->target_velocity.z =
          -NuCosApprox(object->movement_facing_angle) * g_unk00941748;
    } else if (object->character_context == 0x5f) {
      nuvec_s direction;
      nuvec_s points[2];
      object->target_velocity.x = object->external_force.x;
      object->target_velocity.z = object->external_force.z;
      direction = object->target_velocity;
      NuVecNorm(&direction, &direction);
      NuVecScale(&direction, &direction, object->collision_radius * 2.0f);
      NuVecAdd(&direction, &object->collision_position, &direction);
      points[0] = direction;
      points[0].y = object->upper_position.y - 0.1f;
      points[1] = direction;
      points[1].y = object->lower_position.y + 0.1f;
      FUN_005d7a10(points, 0.18f, 0xff5a4040, &object->p1350, 0, object);
    } else if (object->character_context == 0x22) {
      object->target_velocity.x =
          -NuSinApprox(object->movement_facing_angle) * g_unk0094175c;
      object->target_velocity.z =
          -NuCosApprox(object->movement_facing_angle) * g_unk0094175c;
    } else if (object->character_context == 0 && object->movement_state == 3) {
      if (StepBackFromTarget(object) == 0) {
        object->target_velocity.x =
            NuSinApprox(object->movement_facing_angle) * object->f988;
        object->target_velocity.z =
            NuCosApprox(object->movement_facing_angle) * object->f988;
      }
    } else if (object->character_context == 0xc ||
               object->character_context == 0x18) {
      if (object->incoming_bolt != NULL && desired_speed > 0.0f &&
          (pad->flags5a & 2) == 0 &&
          (object->character_context == 0x18 || object->block_latch == 0)) {
        object->target_velocity.x =
            NuSinApprox(input_angle) *
            object->character_data->game_character->run_speed;
        object->target_velocity.z =
            NuCosApprox(input_angle) *
            object->character_data->game_character->run_speed;
      } else {
        object->target_velocity.x = object->target_velocity.z = 0.0f;
      }
    } else if (object->character_context == 0x17 ||
               object->character_context == 0x41 ||
               object->character_context == 0x1f ||
               object->character_context == 0x3c ||
               (object->character_context == 0x29 &&
                object->character_model->animation_data[0x57] == NULL)) {
      object->target_velocity.x = 0.0f;
      object->target_velocity.z = 0.0f;
    } else if (object->character_context == 0x2d) {
      position = object->position;
      GizGetBuildItPlayerPos(object, &position, NULL);
      object->target_velocity.x = (position.x - object->position.x) * 3.0f;
      object->target_velocity.z = (position.z - object->position.z) * 3.0f;
    } else if (object->character_context == 0x64) {
      NuVecSub(&position, &object->attached->context64.position,
               &object->position);
      object->movement_facing_angle = NuAtan2D(position.x, position.z);
      if (position.x * position.x + position.z * position.z < 0.09f) {
        object->target_velocity.x = -NuSinApprox(object->movement_facing_angle);
        object->target_velocity.z = -NuCosApprox(object->movement_facing_angle);
      } else if (object->attached->context64.state72 == 0) {
        object->target_velocity.x = 0.0f;
        object->target_velocity.z = 0.0f;
      } else if (object->attached->context64.state72 == 1) {
        object->target_velocity.x = 0.0f;
        object->target_velocity.z = 0.0f;
      }
    } else if (object->character_context == 0x1c) {
      move_vertical = ForcePushed_SetTargetMom(object, &seek_rates.x);
    } else if (object->character_context == 0x19 ||
               object->character_context == 1 ||
               object->character_context == 2 ||
               object->character_context == 3 ||
               object->character_context == 4 ||
               object->character_context == 0xd ||
               object->character_context == 0xe ||
               object->character_context == 9 ||
               object->character_context == 0xa ||
               object->character_context == 0x16 ||
               object->character_context == 0x1d ||
               object->character_context == 0x1b ||
               object->character_context == 0x12 ||
               object->character_context == 8 ||
               object->character_context == 0x13 ||
               object->character_context == 0x14 ||
               (object->character_context == 0 &&
                object->movement_state == 4)) {
      if ((context_flags & 0x10) != 0) {
        AnimSpeedXZ(object->character_model, object->context_animation,
                    &position.x, &position.z);
        position.y = object->target_velocity.y;
        NuVecRotateY(&object->target_velocity, &position,
                     object->movement_facing_angle);
      } else {
        object->target_velocity.x = object->target_velocity.z = 0.0f;
      }
    } else if (object->character_context == 5) {
      if ((object->context_flags & 0x1c) == 0) {
        if (StepBackFromTarget(object) == 0) {
          AnimSpeedXZ(object->character_model, object->context_animation,
                      &position.x, &position.z);
          position.y = object->target_velocity.y;
          NuVecRotateY(&object->target_velocity, &position,
                       object->movement_facing_angle);
        }
      } else {
        object->target_velocity.x = 0.0f;
        object->velocity.x = 0.0f;
        object->target_velocity.z = 0.0f;
        object->velocity.z = 0.0f;
      }
    } else if (object->character_context == 0 &&
               (object->movement_state == 2 ||
                ((object->context_flags & 0x8000) == 0 &&
                 (object->movement_state == 6 || object->movement_state == 7 ||
                  object->movement_state == 9)))) {
      if (object->movement_state == 6 &&
          object->context_timer >=
              object->character_data->game_character->jump_duration) {
        turn_rate = object->velocity.x = object->velocity.z = 0.0f;
      } else if (object->movement_state == 6 || object->movement_state == 7 ||
                 object->movement_state == 9) {
        turn_rate = object->airborne_action_timer;
      } else {
        turn_rate = (object->context_flags & 0x2000) != 0
                        ? -object->character_data->game_character->run_speed
                        : object->character_data->game_character->run_speed;
      }
      object->target_velocity.x =
          NuSinApprox(object->movement_facing_angle) * turn_rate;
      object->target_velocity.z =
          NuCosApprox(object->movement_facing_angle) * turn_rate;
    } else if (object->character_context == 0x15) {
      AnimSpeedXZ(object->character_model, object->context_animation,
                  &position.x, &position.z);
      position.y = object->target_velocity.y;
      NuVecRotateY(&object->target_velocity, &position,
                   object->movement_facing_angle);
    } else if (object->character_context == 0x49) {
      object->target_velocity.x =
          (object->context_position.x - object->position.x) * 8.0f;
      object->target_velocity.z =
          (object->context_position.z - object->position.z) * 8.0f;
    } else if (object->character_context == 0xf) {
    } else if (object->character_context == 0x47) {
      if (object->movement_state == 1) {
        object->target_velocity = v000;
        object->velocity = object->target_velocity;
      } else {
        Unk4d1100Attached *attached = object->attached;
        if ((attached->zipup.flagse8 & 1) != 0) {
          SeekVec(&object->position, &object->position,
                  &attached->zipup.rider_target_position, g_unk00943450);
        } else {
          NuVecSub(&object->target_velocity, &attached->zipup.hook_origin,
                   &object->position);
          NuVecNorm(&object->target_velocity, &object->target_velocity);
          NuVecScale(&object->target_velocity, &object->target_velocity, 2.0f);
        }
      }
      move_vertical = 1;
    } else if (object->character_context == 0x10) {
      if (object->context_animation == 0x29) {
        AnimSpeedXZ(object->character_model, 0x29, &position.x, &position.z);
        position.y = object->target_velocity.y;
        NuVecRotateY(&object->target_velocity, &position,
                     object->movement_facing_angle);
      } else {
        turn_rate = object->character_data->game_character->run_speed;
        object->target_velocity.x =
            NuSinApprox(object->movement_facing_angle) * turn_rate;
        object->target_velocity.z =
            NuCosApprox(object->movement_facing_angle) * turn_rate;
      }
    } else if (object->character_context == 0x31 &&
               (object->flags1fc & 0x80) != 0) {
      object->target_velocity.x =
          NuSinApprox(object->movement_facing_angle) *
          object->character_data->game_character->run_speed;
      object->target_velocity.z =
          NuCosApprox(object->movement_facing_angle) *
          object->character_data->game_character->run_speed;
    } else if ((pad->flags5a & 2) != 0) {
      object->target_velocity.x = 0.0f;
      object->target_velocity.z = 0.0f;
    } else if (object->character_context == 0x35) {
      object->target_velocity.x = 0.0f;
      object->target_velocity.z = 0.0f;
    } else if (object->character_context == 0x11 &&
               (object->attached->tube.flags44 & 0x20) != 0) {
    } else if (pad->input_magnitude > 0.0f ||
               (object->character_context == 0x4b && object->f964 > 0.0f) ||
               CurrentAnim(object->anim_packet) == 0 ||
               CurrentAnim(object->anim_packet) == 0 ||
               CurrentAnim(object->anim_packet) == 0x40) {
      u16 angle;
      if ((object->flags1410 & 0x20000000) == 0 &&
          IsAFallAnim(CurrentAnim(object->anim_packet)) != 0) {
        turn_rate = 0.0f;
      } else if ((object->flags1418 & 0x20000) != 0 &&
                 (turn_rate = AnimSpeedZ(object->character_model,
                                         g_unk00961b24)) > 0.0f) {
      } else if (object->character_context == 0x4b) {
        turn_rate = Obj_GetAnimSpeed(object);
      } else if (g_unk00967804((GameObject_s *)object)) {
        turn_rate = AnimSpeedZ(object->character_model, 0xe0);
        if (turn_rate <= 0.0f) {
          turn_rate = object->character_data->game_character->run_speed * 0.5f;
        }
      } else {
        turn_rate = desired_speed;
        if ((object->character_data->game_character->flags148 & 0x100) != 0) {
          if (object->jump_variant_state == 1) {
            turn_rate = MovementWalkingSpeedPC((BeastWalkView *)object, 1.0f);
          } else {
            turn_rate = object->character_data->game_character->walk_speed;
          }
        }
      }
      if (object->character_context == 0 && object->movement_state == 0) {
        turn_rate *=
            object->character_data->game_character->jump_move_speed_scale;
      }
      if ((object->flags1410 & 0x40000) != 0) {
        turn_rate *= object->character_data->game_character->backwards_factor;
      }
      angle =
          direct_turn == 0 &&
                  ((CInfo[object->character_context].flags & 0x200000000ULL) !=
                       0 ||
                   (object->character_data->game_character->flags13c & 0x100) !=
                       0 ||
                   (g_unk00abe2f0 != 0.0f && object->character_context == 0x4f))
              ? object->facing_angle
              : input_angle;
      object->target_velocity.x = NuSinApprox(angle) * turn_rate;
      object->target_velocity.z = NuCosApprox(angle) * turn_rate;
    } else if (object->blending != 0 &&
               !((object->flags1418 & 0x20000) != 0 &&
                 object->character_context == -1) &&
               AnimSpeedXZ(object->character_model,
                           object->blend_source_animation, &speed_x,
                           &speed_z) &&
               ((object->character_model
                     ->animation_configs[object->blend_source_animation]
                     ->flags &
                 2) != 0 ||
                object->blend_source_time <
                    NuAnimEndFrame(object->character_model->animation_data
                                       [object->blend_source_animation]))) {
      if ((object->blend_source_animation >= 0x2e &&
           object->blend_source_animation <= 0x3b) ||
          ((stop_frame = AnimStopFrame(object->character_model,
                                       object->blend_source_animation)) >
               0.0f &&
           object->blend_source_time >= stop_frame)) {
        object->target_velocity.x = 0.0f;
        object->target_velocity.z = 0.0f;
        if (!(object->ground_flags != 0 && object->floor_surface >= 0 &&
              object->floor_surface < 32 &&
              (TerSurface[object->floor_surface].f0 < 1.0f ||
               Cheats_CheckFlags(0x20000000) != 0))) {
          object->velocity.x = 0.0f;
          object->velocity.z = 0.0f;
        }
      } else {
        u16 angle;
        angle = direct_turn == 0 &&
                        ((CInfo[object->character_context].flags &
                          0x200000000ULL) != 0 ||
                         (object->character_data->game_character->flags13c &
                          0x100) != 0 ||
                         (g_unk00abe2f0 != 0.0f &&
                          object->character_context == 0x4f))
                    ? object->facing_angle
                    : object->movement_facing_angle;
        position.x = speed_x * object->animation_speed_multiplier;
        position.y = object->target_velocity.y;
        position.z = speed_z * object->animation_speed_multiplier;
        NuVecRotateY(&object->target_velocity, &position, angle);
      }
    } else {
      object->target_velocity.x = 0.0f;
      object->target_velocity.z = 0.0f;
    }
  }

  if ((object->flags1410 & 0x80000) != 0) {
    NuVecRotateY(&object->target_velocity, &object->target_velocity, 0x8000);
  } else if ((object->character_data->game_character->flags13c & 0x100) != 0) {
    FUN_006757a0(object, &object->target_velocity);
  }

  if (object->character_context == 0x4b) {
    f32 height;
    height = (object->collision_max.y - object->collision_min.y) *
                 Unk_0065c5b0(object) +
             object->collision_min.y;
    height += object->f968;
    object->target_velocity.y = (object->water_height - height) * 3.0f;
    if (Unk_0065c4c0((char *)object) != 0 &&
        (g_unk00960578 == -1 || (object->character_context != g_unk00960578 &&
                                 (object->flags1418 & 0x4000) == 0))) {
      if ((object->pad->buttons_held & g_unk0095f730) != 0) {
        if (object->upper_position.y < object->water_height) {
          object->target_velocity.y = 0.6f;
        }
        move_vertical = 1;
      } else {
        object->target_velocity.y = 0.0f;
      }
    } else {
      move_vertical = 1;
    }
    seek_rates.y = object->character_data->game_character->velocity_seek_rate;
    seek_rates.x = seek_rates.z = g_unk009677f8;
  } else if (separate_seek_rates == 0) {
    if (move_vertical != 0) {
      seek_rates.y = seek_rates.z = seek_rates.x;
    } else {
      seek_rates.y = object->character_data->game_character->velocity_seek_rate;
      seek_rates.z = seek_rates.x;
    }
  }
  FUN_005f9e70(object, &seek_rates.x);
  if (object->f127c > 0.0f && Unk_0065c4c0((char *)object) != 0) {
    NuVecScale(&seek_rates, &seek_rates, 0.075f);
  }

  if (object->character_context == 0x2b) {
    if (object->context_timer < 0.5f) {
      turn_rate = 1.0f - object->context_timer * 2.0f;
      object->target_velocity.x = object->target_velocity.x * turn_rate;
      object->target_velocity.z *= turn_rate;
      if (object->movement_state == 2 || object->movement_state == 4) {
        object->target_velocity.x *= 0.25f;
        object->target_velocity.z *= 0.25f;
      }
    } else {
      object->target_velocity.x = object->target_velocity.z = 0.0f;
    }
    if (object->movement_state == 2 || object->movement_state == 4) {
      i32 effect;
      NewRumble(pad->bound_pad, qrand() * (1.0f / 65535.0f) * 0.25f, 0);
      effect = WORLD_4D1100->debris->entries->effect1e0;
      if (effect != -1) {
        i32 count;
        count = ParticlesPerSecond(60.0f, FRAMETIME);
        if (count > 0) {
          position.x = object->collision_position.x;
          position.y = object->water_height;
          position.z = object->collision_position.z;
          AddVariableShotDebrisEffect(effect, &position.x, count, 0, 0);
        }
      }
    }
  }
  if ((object->flags1418 & 0x800000) == 0 &&
      (object->flags130c & 0x40000000) == 0 && object->ground_flags != 0 &&
      object->floor_surface != -1 &&
      (TerSurface[object->floor_surface].flags & 0x100) != 0) {
    WorldApplyOffset(&object->target_velocity.x);
  }
  FUN_0065cad0(object);

  if (!(move_vertical != 0 || FUN_005e5a20(object))) {
    if ((object->flags130c & 8) != 0 && object->ground_flags != 0) {
      f32 current_speed;
      f32 target_speed;
      current_speed = NuVecMag(&object->velocity);
      target_speed = NuVecMag(&object->target_velocity);
      if (target_speed > 0.0f) {
        turn_rate = current_speed / target_speed;
        if (turn_rate > 1.0f) {
          turn_rate = 1.0f - (turn_rate - 1.0f);
        }
      } else {
        turn_rate = 0.0f;
      }
      if (turn_rate < 0.7f) {
        turn_rate = 5.0f;
      } else if (turn_rate < 0.8f) {
        turn_rate = 4.0f;
      } else if (turn_rate < 0.9f) {
        turn_rate = 3.0f;
      } else if (turn_rate < 1.0f) {
        turn_rate = 2.0f - (turn_rate - 0.9f) / 0.1f;
      } else {
        turn_rate = 1.0f;
      }
      object->directional_seek_multiplier = SeekLinearF(
          object->directional_seek_multiplier, turn_rate, FRAMETIME * 5.0f);
      if (object->directional_seek_multiplier > 1.0f) {
        seek_rates.x *= object->directional_seek_multiplier;
        seek_rates.z *= object->directional_seek_multiplier;
      }
    } else {
      object->directional_seek_multiplier = 1.0f;
    }
    if (object->character_context == 0x26) {
      object->velocity.x = object->target_velocity.x;
      object->velocity.z = object->target_velocity.z;
    } else {
      object->velocity.x =
          SeekValF(object->velocity.x, object->target_velocity.x,
                   seek_rates.x * object->seek_scale133c);
      object->velocity.z =
          SeekValF(object->velocity.z, object->target_velocity.z,
                   seek_rates.z * object->seek_scale133c);
    }
  } else {
    if (object->character_context == 0x47 && object->attached != NULL &&
        (object->attached->zipup.flagse8 & 1) != 0) {
      seek_rates.x *= g_unk0094344c;
      seek_rates.y *= g_unk0094344c;
      seek_rates.z *= g_unk0094344c;
    }
    object->velocity.x =
        SeekValF(object->velocity.x, object->target_velocity.x, seek_rates.x);
    object->velocity.y =
        SeekValF(object->velocity.y, object->target_velocity.y, seek_rates.y);
    object->velocity.z =
        SeekValF(object->velocity.z, object->target_velocity.z, seek_rates.z);
  }

  if (object->character_data->game_character->banking > 0.0f) {
    i32 lean =
        (i32)(RotDiff(object->previous_movement_angle, object->movement_angle) *
              object->character_data->game_character->banking / FRAMETIME);
    object->movement_lean_angle =
        SeekRot(object->movement_lean_angle, lean, 5.0f);
  } else if (object->character_context == 0x4f && g_unk00abe2f0 != 0.0f) {
    i32 lean =
        (i32)(RotDiff(object->previous_movement_angle, object->movement_angle) *
              g_unk00abe2f0 / FRAMETIME);
    object->movement_lean_angle =
        SeekRot(object->movement_lean_angle, lean, 5.0f);
  } else {
    object->movement_lean_angle = 0;
  }
  if (g_unk00aca574 != 0 && (object->flags1fc & 0x80) != 0 &&
      object->character_data->game_character->f134 > 0.0f) {
    i32 lean =
        (i32)(RotDiff(object->previous_movement_angle, object->movement_angle) *
              object->character_data->game_character->f134 / FRAMETIME);
    object->lean132e = SeekRot(object->lean132e, lean, 5.0f);
  } else {
    object->lean132e = 0;
  }
  if (object->character_context == 0x3d && object->context_animation != 0x85) {
    secondary_lean = object->context_phase == 0 ? -0x31c7 : 0x3c71;
  } else if (object->character_context == 0x2f &&
             object->context_animation == 5) {
    secondary_lean = -0x4000;
  } else {
    secondary_lean = 0;
  }
  object->secondary_lean_angle =
      SeekRot(object->secondary_lean_angle, secondary_lean, 5.0f);
  FUN_005de070(WORLD, object);
}

// Keeps FUN_004ccf50 alive and static until its caller (0x004d7ae0) is in this
// file.
void Unk_InlineUser_004ccf50(PooObj *object) { FUN_004ccf50(object); }
