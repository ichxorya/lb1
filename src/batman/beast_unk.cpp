// batman/, file unknown (between Move_CHARACTER and Move_BEAST).

#include "../gameapi/gameapi_types.h"
#include "../gameapi/gameobject_unk.h"
#include "../gameapi/sfx_unk.h"
#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "batman_types.h"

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
struct Unk4cd9a0World {
  char pad0[0x130];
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
  u32 padb8[(0xd8 - 0xb8) / 4];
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

struct Unk4cfe00Info {
  char pad0[0x28];
  f32 f28;
  char pad2c[0x5a - 0x2c];
  u8 b5a;
};
void FUN_0040207c(GameObject_s *obj);
i32 Unk005cfd70(char *obj);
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
template <class T> static __forceinline T &At(void *o, i32 off) {
  return *(T *)((char *)o + off);
}
// GLOBAL: LEGOBATMAN 0x009cb0bc
extern f32 g_unk009cb0bc;
// GLOBAL: LEGOBATMAN 0x009cb0b8
extern f32 g_unk009cb0b8;
// GLOBAL: LEGOBATMAN 0x00960894
extern char *g_unk00960894;
// GLOBAL: LEGOBATMAN 0x009ca80c
extern i32 g_unk009ca80c;
// GLOBAL: LEGOBATMAN 0x009ca810
extern i32 g_unk009ca810;
// GLOBAL: LEGOBATMAN 0x009ca878
extern i32 g_unk009ca878;
// GLOBAL: LEGOBATMAN 0x009ca85c
extern i32 g_unk009ca85c;
// GLOBAL: LEGOBATMAN 0x009ca860
extern i32 g_unk009ca860;
// GLOBAL: LEGOBATMAN 0x009ca864
extern i32 g_unk009ca864;
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 g_unk00aca574;
// GLOBAL: LEGOBATMAN 0x00936438
extern u16 g_unk00936438;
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
// GLOBAL: LEGOBATMAN 0x0095f728
extern u32 g_unk0095f728;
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
// GLOBAL: LEGOBATMAN 0x0085cc4c
extern const f32 g_unk0085cc4c;
// GLOBAL: LEGOBATMAN 0x008510f4
extern const f32 g_unk008510f4;
// GLOBAL: LEGOBATMAN 0x008514cc
extern const f32 g_unk008514cc;
// GLOBAL: LEGOBATMAN 0x008514d0
extern const f32 g_unk008514d0;
// GLOBAL: LEGOBATMAN 0x00851b4c
extern const f32 g_unk00851b4c;
// GLOBAL: LEGOBATMAN 0x00851108
extern const f32 g_unk00851108;
// GLOBAL: LEGOBATMAN 0x008538c8
extern const f32 g_unk008538c8;
// GLOBAL: LEGOBATMAN 0x0085c9c0
extern const f32 g_unk0085c9c0;
// GLOBAL: LEGOBATMAN 0x008515b0
extern const f32 g_unk008515b0;
// GLOBAL: LEGOBATMAN 0x0085c9c8
extern const f32 g_unk0085c9c8;
// GLOBAL: LEGOBATMAN 0x00850fac
extern const f32 g_unk00850fac;
// GLOBAL: LEGOBATMAN 0x00854238
extern const f32 g_unk00854238;
// GLOBAL: LEGOBATMAN 0x00854284
extern const f32 g_unk00854284;
// GLOBAL: LEGOBATMAN 0x00852304
extern const f32 g_unk00852304;
// GLOBAL: LEGOBATMAN 0x00851ae8
extern const f64 g_unk00851ae8;
// GLOBAL: LEGOBATMAN 0x008513f0
extern const f64 g_unk008513f0;
// GLOBAL: LEGOBATMAN 0x00851018
extern const f64 g_unk00851018;
// GLOBAL: LEGOBATMAN 0x00851130
extern const f64 g_unk00851130;
// GLOBAL: LEGOBATMAN 0x00858a78
extern const f64 g_unk00858a78;
// GLOBAL: LEGOBATMAN 0x0085cc40
extern const f64 g_unk0085cc40;
// GLOBAL: LEGOBATMAN 0x00851078
extern const f64 g_unk00851078;
// GLOBAL: LEGOBATMAN 0x008510a8
extern const f64 g_unk008510a8;
// GLOBAL: LEGOBATMAN 0x008543e8
extern const f64 g_unk008543e8;
// GLOBAL: LEGOBATMAN 0x00851bb8
extern const f64 g_unk00851bb8;
// GLOBAL: LEGOBATMAN 0x00852290
extern const f64 g_unk00852290;
// GLOBAL: LEGOBATMAN 0x00851088
extern const f64 g_unk00851088;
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

// FUNCTION: LEGOBATMAN 0x004cff90
i32 Unk_004cff90(void) { return 0; }

// STUB: LEGOBATMAN 0x004cffa0
void FUN_004cffa0(void *obj, f32 *arg2, f32 lim, f32 rate, f32 *arg5) {
  char *o = (char *)obj;
  f32 sv = g_unk009cb0bc;
  f32 v, B, t, tmp;
  f32 *p, *pe;
  i32 mode = 0, flag = 0;
  u32 fl;
  u16 a;
  char id;
  char *r54, *r24, *other, *w12c;
  f32 oldvel;
  f32 zero = 0.0f;

  g_unk009cb0bc = 0.0f;
  a = At<u16>(o, 0x15b0);
  w12c = *(char **)(g_unk00960894 + 0x12c);
  if (a == g_unk00936438 && (i32)w12c == g_unk009ca80c &&
      At<u8>(o, 0x24c) == 0xff && At<char>(o, 0x9db) == 0x4f) {
    lim = 1.0f;
    mode = 1;
  } else if (a == g_unk009364d4 && (i32)w12c == g_unk009ca810 &&
             At<u8>(o, 0x24c) == 0xff && At<char>(o, 0x9db) == 0x4f) {
    lim = g_unk0085cc4c;
    mode = 1;
  } else if (a == g_unk009364d8 && (i32)w12c == g_unk009ca878 &&
             At<u8>(o, 0x24c) == 0xff && At<char>(o, 0x9db) == 0x4f) {
    if (FUN_0050d6a0() == 1) {
      lim = g_unk008510f4;
      mode = 1;
    }
  }
  r54 = At<char *>(o, 0x54);
  r24 = *(char **)(r54 + 0x24);
  if (At<u32>(r24, 0x14c) & 0x2000) {
    char b = At<char>(o, 0x251);
    if (b >= 0 && b < 0x20 && (g_unk009623cc[b][0] & 0x200))
      lim = g_unk008514cc;
  }
  if (At<u16>(o, 0x15b0) == g_unk00936518 && At<i32>(o, 0x1164) == 2 &&
      At<u16>(At<char *>(o, 0x1160), 0x15b0) == g_unk00936514)
    return;
  if (At<i32>(o, 0x137c) != 0 || (At<u8>(o, 0x1fc) & 0x20) != 0 ||
      At<i32>(o, 0x15f4) != 0)
    return;
  if (mode == 0) {
    char c = At<char>(o, 0x9db);
    if (CInfo[c].flags & 0x400) {
      if (c != 0x44)
        return;
      if (g_unk00961a88 != 0xffff && At<u16>(o, 0x9d0) == g_unk00961a88) {
      } else {
        if ((u16)g_unk009618d0 == 0xffff ||
            At<u16>(o, 0x9d0) != (u16)g_unk009618d0)
          return;
      }
    }
  }
  id = At<char>(o, 0x9db);
  if (id == 0x5f && (At<u32>(o, 0x9e4) & 0x200))
    return;
  if (id == 0x62 && !IsByte9e1NotEight(o))
    return;
  if (id == 0x4b) {
    if (!Unk_0065c4c0(o))
      return;
    if (g_unk00960578 != -1) {
      if (id == g_unk00960578 || (At<u32>(o, 0x1418) & 0x4000))
        return;
    }
    v = g_unk008514d0;
    p = &v;
  } else if (0.0f < At<f32>(o, 0x127c)) {
    if (!Unk_0065c4c0(o)) {
      p = arg2;
    } else {
      if (g_unk00851124 <= At<f32>(o, 0x127c) && id == -1 &&
          (At<u32>(At<char *>(o, 0x112c), 4) & g_unk0095f728) &&
          !(At<u8>(r24, 0x144) & 0x10))
        return;
      if (At<u8>(o, 0x24d) == 0 && At<f32>(o, 0x6c) < 0.0f) {
        if (At<f32>(o, 0x6c) < g_unk008514d0)
          At<f32>(o, 0x6c) = g_unk008514d0;
        v = g_unk008514d0;
        p = &v;
      } else {
        p = arg2;
      }
    }
  } else {
    p = arg2;
  }
  fl = At<u32>(o, 0x1fc);
  if ((fl & 4) || (At<u8>(o, 0x1410) & 8) || id == 0x2c)
    return;
  if (At<u8>(o, 0x130c) & 0x20) {
    At<f32>(o, 0x6c) = 0.0f;
    return;
  }
  if (!(At<u32>(r54, 4) & 0x2000) && (id == 0x23 || id == 0x24)) {
    At<f32>(o, 0x6c) = 0.0f;
    return;
  }
  w12c = *(char **)(g_unk00960894 + 0x12c);
  if ((At<u32>(w12c, 0x64) & 0x40000) && p == 0 && At<f32>(r24, 0xb8) == 0.0f)
    return;
  if (At<u8>(o, 0x15c2) == 4)
    return;
  if (id == 0x22 || id == 0x42 ||
      (id == 0x1c && (other = At<char *>(o, 0x9a8)) != 0 &&
       ((At<u8>(other, 0x130c) & 0x80) || (At<u32>(other, 0x130c) & 0x100)))) {
    pe = arg5;
    if (id == 0x22) {
      lim = g_unk009cb0b8;
      rate = g_unk00851b4c;
    } else if (id == 0x42) {
      lim = g_unk00942e14;
      rate = g_unk00851b4c;
    } else {
      u32 c = At<u32>(other, 0x130c);
      if (At<u8>(other, 0x9d9) == 1)
        return;
      if (!(c & 0x400) && !((c & 0x100) && (At<u32>(r24, 0x13c) & 0x4000))) {
        B = At<f32>(other, 0x1a0);
        pe = &B;
        lim = (f32)((At<f32>(other, 0x194) - At<f32>(other, 0x1a0)) *
                    g_unk00851130);
        rate = g_unk00851b4c;
      }
    }
    if (At<f32>(o, 0x155c) != (f32)g_unk00851ae8)
      lim = At<f32>(o, 0x155c);
    if (lim != 0.0f) {
      if (0.0f < At<f32>(o, 0x122c)) {
        if (At<char>(r24, 0x22b) == 2 && (fl & 0x80)) {
          if (At<f32>(o, 0x1244) != 0.0f) {
            mode = 2;
            if (!(g_unk00851108 > At<f32>(o, 0x122c)))
              At<f32>(o, 0x1244) =
                  (f32)(At<f32>(o, 0x1244) - FRAMETIME * g_unk008513f0);
          }
        } else {
          lim = (f32)(lim - At<f32>(o, 0x122c) * g_unk00851018);
        }
      }
    }
  } else if (id == 0x5d && At<f32>(o, 0x988) != (f32)g_unk00851ae8 &&
             At<u8>(o, 0x9d9) != 2) {
    t = (f32)((At<f32>(o, 0x60) - At<f32>(o, 0x988)) * At<f32>(r24, 0xb8) *
              g_unk00858a78);
    At<f32>(o, 0x6c) = SeekValF(At<f32>(o, 0x6c), t, g_unk00851b4c);
    return;
  } else {
    pe = arg5;
  }
  if (id != 0x33) {
    u8 d = At<u8>(o, 0x24d);
    if ((d & 1) && At<u8>(o, 0x15c0) == 0 && At<f32>(o, 0x6c) == 0.0f) {
      if (NuSinApprox(0x438e) < (f64)At<f32>(o, 0x1450)) {
        d &= 0xfe;
        At<u8>(o, 0x24d) = d;
      }
    }
    if (lim == 0.0f && (At<u8>(o, 0x24d) & 1)) {
      At<f32>(o, 0x6c) = 0.0f;
      return;
    }
    id = At<char>(o, 0x9db);
  }
  flag = 0;
  if (p) {
    v = *p;
    goto L_vel;
  }
  if (At<f32>(o, 0x21c) != 0.0f && lim != 0.0f) {
    if (id == 0x2b)
      goto L_after;
    if (mode == 2) {
      At<f32>(o, 0x1224) = At<f32>(o, 0x21c);
      t = (f32)((At<f32>(o, 0x60) - At<f32>(o, 0x1244)) *
                At<f32>(r54 ? *(char **)(r54 + 0x24) : 0, 0xb8) *
                g_unk00858a78);
      At<f32>(o, 0x6c) = SeekValF(At<f32>(o, 0x6c), t, rate);
      return;
    }
    u8 k = At<u8>(o, 0x24f);
    if ((k == 7 || k == 0x10) &&
        (g_unk00aca574 != 0 || !(At<u8>(r24, 0x13c) & 0x40) ||
         At<i32>(o, 0x1158) != 0)) {
      a = At<u16>(o, 0x15b0);
      if (a == g_unk009364cc && (i32)w12c == g_unk009ca85c &&
          At<u8>(o, 0x24c) == 0xff)
        At<f32>(o, 0x220) = g_unk0085c9c0;
      if (a == g_unk009364cc && (i32)w12c == g_unk009ca860 &&
          At<u8>(o, 0x24c) == 0xff)
        At<f32>(o, 0x220) = g_unk008515b0;
      if (a == g_unk009364cc && (i32)w12c == g_unk009ca864 &&
          At<u8>(o, 0x24c) == 0xff)
        At<f32>(o, 0x220) = g_unk0085c9c8;
      FUN_004b8940(o, &tmp);
      v = At<f32>(o, 0x220) + tmp;
      if (At<f32>(o, 0x155c) != (f32)g_unk00851ae8)
        v = At<f32>(o, 0x155c) + v;
      v = FUN_004b8690(o) + v;
      if (At<u8>(o, 0x254) == 0 && g_unk008538c8 < FRAMETIME) {
        t = (f32)((At<f32>(o, 0x84) - v) * At<f32>(r24, 0xb8) /
                  (g_unk008538c8 * g_unk0085cc40));
        At<f32>(o, 0x6c) = SeekValF(At<f32>(o, 0x6c), t, rate);
        return;
      }
      t = At<f32>(o, 0x84) - v;
      At<f32>(o, 0x6c) =
          SeekValF(At<f32>(o, 0x6c),
                   (f32)(t * At<f32>(r24, 0xb8) * g_unk00858a78), rate);
      return;
    }
    if (pe && *pe != At<f32>(o, 0x21c))
      v = *pe;
    else
      v = At<f32>(o, 0x21c);
    if (At<f32>(o, 0x220) != 0.0f && v < At<f32>(o, 0x220) && k != 5 &&
        k != 7 && k != 0x10)
      v = At<f32>(o, 0x220);
    B = FUN_004b8690(o);
    v = v + sv + B;
    lim = lim + B;
    tmp = At<f32>(o, 0x1ac);
    if (!(At<u32>(r24, 0x144) & 0x20000) && 1.0f <= g_unk00a95fa4 &&
        !((f32)(lim * g_unk00851078) + tmp < v)) {
      id = At<char>(o, 0x9db);
      v = 0.0f;
      goto L_after;
    }
    At<f32>(o, 0x1224) = tmp;
    t = At<f32>(r24, 0xb8);
    if (At<u8>(o, 0x254) == 0 && g_unk008538c8 < FRAMETIME) {
      t = (f32)(((f32)(tmp + lim) - v) * t / (g_unk008538c8 * g_unk0085cc40));
      At<f32>(o, 0x6c) = SeekValF(At<f32>(o, 0x6c), t, rate);
      return;
    }
    t = (f32)(((tmp + lim) - v) * t * g_unk00858a78);
    At<f32>(o, 0x6c) = SeekValF(At<f32>(o, 0x6c), t, rate);
    return;
  }
  if (id != 0)
    goto L_after;
  if (At<u8>(o, 0x9df) == 4) {
    v = g_unk00960be0;
    goto L_vel;
  }
  if (At<u8>(o, 0x9df) == 5) {
    if (At<u8>(o, 0x251) == 0x1a) {
      At<u8>(o, 0x131c) = 3;
      At<f32>(o, 0x1210) = 0.0f;
    } else if (!(At<u32>(At<char *>(o, 0x112c), 4) & g_unk0095f728)) {
      if (At<u8>(o, 0x131c) == 2)
        At<u8>(o, 0x131c) = 3;
      At<f32>(o, 0x1210) = 0.0f;
    } else {
      u8 s = At<u8>(o, 0x131c);
      if (s == 3) {
        v = g_unk008514d0;
        goto L_vel;
      }
      if (s == 2) {
        At<f32>(o, 0x6c) = 0.0f;
        return;
      }
      flag = 1;
    }
  }
L_after:
  if ((At<u32>(o, 0x1418) & 0x20000) && At<u8>(o, 0x15c0) == 1)
    v = (f32)(At<f32>(*(char **)(At<char *>(o, 0x54) + 0x24), 0xb8) *
              g_unk008513f0);
  else
    v = At<f32>(*(char **)(At<char *>(o, 0x54) + 0x24), 0xb8);
  if (id == 0x2b) {
    u8 e = At<u8>(o, 0x9df);
    if (e == 3)
      v = -v;
    else if (e == 2)
      v = g_unk00942e10;
    else if (e == 4)
      v = g_unk00854238;
  } else if (g_unk00aca574 != 0 && id == 0x70 && (At<u32>(o, 0x9e4) & 0x200) &&
             !(g_unk00851120 > At<f32>(o, 0x98c))) {
    t = (f32)(At<f32>(o, 0x98c) - g_unk00852290 + g_unk00851088);
    if (g_unk00850fac < t)
      t = g_unk00850fac;
    v = t * v;
  }
  if (At<u8>(o, 0x24d) == 0 && At<u8>(o, 0x15c0) != 0) {
    t = (f32)(At<f32>(o, 0x60) - At<f32>(o, 0x1524) * At<f32>(o, 0xa8) +
              (At<f32>(o, 0x1528) - At<f32>(o, 0x1524)) * g_unk00851018 *
                  At<f32>(o, 0xa8));
    if (At<f32>(o, 0x8ac) > t && At<u8>(o, 0x39) == 0 &&
        ((i32 *)At<char *>(At<char *>(o, 0x50), 0xc))[At<i16>(o, 0x3e)] != 0 &&
        IsAFallAnim(At<i16>(o, 0x3e)))
      goto L_dbl;
  }
  if (0.0f < At<f32>(o, 0x1570)) {
  L_dbl:
    v = v + v;
    if (g_unk00854284 < v)
      v = g_unk00854284;
  }
L_vel:
  oldvel = At<f32>(o, 0x6c);
  if (At<u8>(o, 0x24d) == 0 || At<u8>(o, 0x24d) == 2)
    At<f32>(o, 0x6c) = FRAMETIME * v + At<f32>(o, 0x6c);
  if (id == 0x2b) {
    if (At<u8>(o, 0x9df) == 3) {
      if (At<f32>(o, 0x6c) < g_unk008510a8)
        At<f32>(o, 0x6c) = g_unk008514cc;
    } else if (At<f32>(o, 0x6c) > g_unk008543e8) {
      At<f32>(o, 0x6c) = g_unk00852304;
    }
  }
  if (flag && zero < oldvel && !(zero < At<f32>(o, 0x6c))) {
    r24 = *(char **)(At<char *>(o, 0x54) + 0x24);
    if (zero < At<f32>(r24, 0xdc)) {
      At<f32>(o, 0x6c) = 0.0f;
      t = At<f32>(r24, 0xdc);
      At<f32>(o, 0x1210) = t;
      if (!(fl & 0x80))
        At<f32>(o, 0x1210) = (f32)(t * g_unk00851bb8);
      At<u8>(o, 0x131c) = 2;
    } else {
      At<u8>(o, 0x131c) = 3;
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

// Keeps FUN_004ccf50 alive and static until its caller (0x004d7ae0) is in this
// file.
void Unk_InlineUser_004ccf50(PooObj *object) { FUN_004ccf50(object); }
