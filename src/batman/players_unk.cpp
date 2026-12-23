// batman/, file unknown: player activation (0x0043d430); saga keeps these in
// legoapi/characters/core/players.cpp.

#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gizmo_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "batman_types.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

// TCS layout, from saga-pc nu2api/numath/nuang.h
typedef i32 NUANG;

void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);

void NuVecRotateZ(NUVEC *out, NUVEC *input, NUANG angle);

struct Unk43d5b0 {
  char pad0[0x50];
  char **p50;
  char pad54[0x98c - 0x54];
  f32 f98c;
  char pad990[0x998 - 0x990];
  f32 f998;
  char pad99c[0x9d0 - 0x99c];
  i16 s9d0;
  char pad9d2[0x9db - 0x9d2];
  char c9db;
  char pad9dc[0x15b0 - 0x9dc];
  i16 s15b0;
};

f32 _AnimDuration(i32 a, i32 b, f32 c, f32 d, i32 e);

// FUNCTION: LEGOBATMAN 0x0043d5b0
void FUN_0043d5b0(Unk43d5b0 *p) {
  p->c9db = -1;
  if (*(i32 *)(p->p50[3] + 0x200) != 0) {
    p->c9db = 0x41;
    p->s9d0 = 0x80;
    p->f98c = _AnimDuration(p->s15b0, 0x80, 0.0f, 0.0f, 1);
    p->f998 = 0.0f;
  }
}

struct Unk43d630Obj {
  char pad0[0x1fc];
  u8 pad1fc : 7;
  u8 player_controlled : 1; // 0x1fc bit 7
  char pad1fd[0x11d8 - 0x1fd];
  f32 weapon_scale; // 0x11d8
  char pad11dc[0x130c - 0x11dc];
  u32 pad130c : 19;
  u32 weapon_animation : 1; // 0x130c bit 19
  char pad1310[0x13e4 - 0x1310];
  f32 timer; // 0x13e4
};
struct GameObject_s;
GameObject_s *Player_FindByID(i32 id);
// GLOBAL: LEGOBATMAN 0x0093af94
extern f32 DEFENDTIME;

// from saga-pc legogame/game_obj.cpp
// FUNCTION: LEGOBATMAN 0x0043d630
void FindPlayerAndSetWeapon(i32 id, i32 weapon) {
  Unk43d630Obj *object = (Unk43d630Obj *)Player_FindByID(id);
  if (object == NULL) {
    return;
  }
  object->weapon_animation = weapon;
  if (weapon != 0) {
    object->weapon_scale = 1.0f;
    if (!object->player_controlled) {
      object->timer = DEFENDTIME;
    }
  } else {
    object->weapon_scale = 0.0f;
  }
}

struct Unk43d6a0GameChar {
  char pad0[0x144];
  u32 flags144;
  char pad148[0x158 - 0x148];
  u32 layer_mask;
  u32 layer_mask_medium;
  u32 layer_mask_low;
  u32 layer_mask_dead;
  char pad168[4];
  f32 layer_distance_medium;
  f32 layer_distance_low;
};
struct Unk43d6a0Data {
  char pad0[0x24];
  Unk43d6a0GameChar *gc;
  char pad28[0x48 - 0x28];
};
struct Unk43d6a0CharSys {
  char pad0[0x20];
  Unk43d6a0Data *char_data;
};
struct Unk43d6a0Level {
  char pad0[0xd9];
  u8 blob_shadow_fade_near;
  u8 blob_shadow_fade_far;
};
struct Unk43d6a0Obj {
  char pad0[0x50];
  i16 *model;
  Unk43d6a0Data *data;
  char pad58[0x257 - 0x58];
  u8 dead;
  char pad258[0x1550 - 0x258];
  f32 distance;
  f32 shadow_opacity;
  char pad1558[0x1584 - 0x1558];
  u32 layers;
  u32 extra_layers;
  u32 hidden_layers;
  u8 lod;
};
extern u32 PickupFlickerFrame;
extern Unk43d6a0CharSys *apicharsys;
extern "C" u32 FUN_004269a0(u32 bits, void *obj);

// from saga-pc legogame/game_obj.cpp
// FUNCTION: LEGOBATMAN 0x0043d6a0
void FUN_0043d6a0(Unk43d6a0Obj *object) {
  Unk43d6a0GameChar *data;
  u32 mask;

  if (PickupFlickerFrame != 0 &&
      object->distance < ((Unk43d6a0Level *)g_unk00960894->current_level)
                             ->blob_shadow_fade_far) {
    if (object->distance > ((Unk43d6a0Level *)g_unk00960894->current_level)
                               ->blob_shadow_fade_near) {
      object->shadow_opacity =
          1.0f -
          (object->distance - ((Unk43d6a0Level *)g_unk00960894->current_level)
                                  ->blob_shadow_fade_near) /
              (((Unk43d6a0Level *)g_unk00960894->current_level)
                   ->blob_shadow_fade_far -
               ((Unk43d6a0Level *)g_unk00960894->current_level)
                   ->blob_shadow_fade_near);
    } else {
      object->shadow_opacity = 1.0f;
    }
  } else {
    object->shadow_opacity = 0.0f;
  }
  if (PickupFlickerFrame > 0) {
    data = object->data->gc;
    if ((data->flags144 & 0x8000) == 0) {
      if (object->dead != 0 &&
          (mask = apicharsys->char_data[*object->model].gc->layer_mask_dead) !=
              0) {
        object->lod = 4;
        object->layers = mask;
      } else if (object->distance > data->layer_distance_low) {
        object->layers = data->layer_mask_low;
        object->lod = 3;
      } else if (object->distance > data->layer_distance_medium) {
        object->layers = data->layer_mask_medium;
        object->lod = 2;
      } else {
        object->layers = data->layer_mask;
        object->lod = 1;
      }
      object->layers =
          (object->extra_layers | object->layers) & ~object->hidden_layers;
      object->layers = FUN_004269a0(object->layers, object);
    }
  }
}

// from saga-pc legogame/game_obj.cpp
// FUNCTION: LEGOBATMAN 0x0043d880
void SetKillPartMom(NUVEC *momentum) {
  momentum->x = 0.0f;
  momentum->y = 1.0f;
  momentum->z = 0.0f;
  NuVecRotateZ(momentum, momentum, qrand());
  NuVecRotateX(momentum, momentum, qrand());
}

struct APIDEBRISSYS_s;
i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);

// FUNCTION: LEGOBATMAN 0x0043d8c0
static void FUN_0043d8c0(void *part) {
  nuvec_s *position = (nuvec_s *)((char *)part + 0x30);
  AddGameDebris((APIDEBRISSYS_s *)g_unk00960894->p138, 0x78, position);
}

// FUNCTION: LEGOBATMAN 0x0043d8f0
static void FUN_0043d8f0(void *part) {
  nuvec_s *position = (nuvec_s *)((char *)part + 0x30);
  AddGameDebris((APIDEBRISSYS_s *)g_unk00960894->p138, 0x78, position);
  AddGameDebris((APIDEBRISSYS_s *)g_unk00960894->p138, 0x79, position);
  AddGameDebris((APIDEBRISSYS_s *)g_unk00960894->p138, 0x7a, position);
}

// from saga-pc legogame/game_obj.cpp (TiePart_KillExplode)
// FUNCTION: LEGOBATMAN 0x0043d950
static void FUN_0043d950(void *part) {
  nuvec_s *position = (nuvec_s *)((char *)part + 0x30);
  AddGameDebris((APIDEBRISSYS_s *)g_unk00960894->p138, 0x71, position);
  AddGameDebris((APIDEBRISSYS_s *)g_unk00960894->p138, 0x72, position);
}

// FUNCTION: LEGOBATMAN 0x0043d9a0
static void FUN_0043d9a0(void *part) {
  nuvec_s *position = (nuvec_s *)((char *)part + 0x30);
  AddGameDebris((APIDEBRISSYS_s *)g_unk00960894->p138, 0x78, position);
}

struct Unk43eb20Stat {
  char pad0[0x12c];
  f32 thresh;
};
struct Unk43eb20Tgt {
  char pad0[0x54];
};
struct Unk43eb20Hold {
  char pad0[0x24];
  Unk43eb20Stat *stat;
};
struct Unk43eb20Tgt2 {
  char pad0[0x54];
  Unk43eb20Hold *hold;
};
struct Unk43eb20Obj {
  char pad0[0x24c];
  u8 b24c;
  char pad1[0x9db - 0x24d];
  char b9db;
  char pad2[0x140c - 0x9dc];
  u32 f140c;
  char pad3[0x1418 - 0x1410];
  u32 f1418;
};

void FUN_0043de90(GameObject_s *go, i32 animation, i32 excluded, i32 mode,
                  f32 vertical_scale, i32 use_reset_velocity, u16 *angle,
                  f32 amp);
struct Unk43eab0Obj {
  char pad0[0x1160];
  void *f1160;
};

struct Unk43d9d0Fx {
  char pad0[0x960];
  i32 f960;
};
struct Unk43d9d0P8 {
  char pad0[8];
  Unk43d9d0Fx *p8;
};
struct Unk43d9d0World {
  char pad0[0x138];
  Unk43d9d0P8 *p138;
};
struct Unk43d9d0Obj {
  f32 mtx[12];
  f32 px, py, pz;
  char pad3c[0x80 - 0x3c];
  f32 dx, dy, dz;
  char pad8c[0x140 - 0x8c];
  u16 f140;
};
extern f32 FRAMETIME;
extern Unk43d9d0World *g_unk43d9d0World;
void NuMtxRotateZ(void *m, i32 a);
extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, f32 *pos,
                                                  i32 count, f32 time, i32 a,
                                                  i32 b, i32 c);

// FUNCTION: LEGOBATMAN 0x0043d9d0
static void FUN_0043d9d0(Unk43d9d0Obj *o, f32 f) {
  f32 t[3];
  t[0] = o->dx * f + o->px;
  t[1] = o->dy * f + o->py;
  t[2] = o->dz * f + o->pz;
  NuMtxRotateZ(o, o->f140);
  o->px = t[0];
  o->py = t[1];
  o->pz = t[2];
  AddVariableShotDebrisEffectTimed1(g_unk43d9d0World->p138->p8->f960, t, 10,
                                    FRAMETIME, 0, 0, 0);
}

// GLOBAL: LEGOBATMAN 0x0093ae68
static i32 g_unk0093ae68 = 200000;
extern f32 g_unk0093af4c;
extern f32 g_unk0093af50[];
void NuMtxPreTranslate(void *m, void *t);
extern "C" void AddVariableShotDebrisEffectTimed3(i32 effect, void *pos,
                                                  f32 *vec, i32 count, f32 time,
                                                  i32 a, i32 b);

// FUNCTION: LEGOBATMAN 0x0043da90
void FUN_0043da90(Unk43d9d0Obj *o, f32 f) {
  f32 v[3];
  *(i32 *)((char *)o + 0x134) = g_unk0093ae68;
  o->f140 = (u16)((f32)g_unk0093ae68 * FRAMETIME);
  NuMtxPreTranslate(o, g_unk0093af50);
  FUN_0043d9d0(o, f);
  v[0] = o->dx * g_unk0093af4c;
  v[1] = o->dy * g_unk0093af4c;
  v[2] = o->dz * g_unk0093af4c;
  AddVariableShotDebrisEffectTimed3(g_unk43d9d0World->p138->p8->f960, &o->px, v,
                                    10, FRAMETIME, 0, 0);
}

// from saga-pc legogame/game_obj.cpp (TiePart_Move)
// FUNCTION: LEGOBATMAN 0x0043db90
static void FUN_0043db90(Unk43d9d0Obj *o, f32 f) {
  *(i32 *)((char *)o + 0x134) = -32768;
  o->f140 = (u16)(i32)(-32768.0 * FRAMETIME);
  FUN_0043d9d0(o, f);
}

// KillParts view of the object tree (offsets from the disassembly).
struct KnMtx {
  f32 m[16];
};
struct KnPartParams {
  KnMtx *matrix;          // 0x00
  u32 pad04;              // 0x04
  nuvec_s *velocity;      // 0x08
  u32 pad0c[2];           // 0x0c
  f32 f14;                // 0x14
  f32 f18;                // 0x18
  f32 gravity;            // 0x1c
  f32 bounce;             // 0x20
  void *special;          // 0x24
  u32 pad28;              // 0x28
  u32 flags;              // 0x2c
  u32 pad30;              // 0x30
  void *move;             // 0x34
  u32 pad38;              // 0x38
  void (*impact)(void *); // 0x3c
  u32 pad40;              // 0x40
  void (*kill)(void *);   // 0x44
  u32 pad48[2];           // 0x48
  void (*stop)(void *);   // 0x50
  u32 pad54;              // 0x54
  void (*draw)(void *);   // 0x58
  u32 pad5c[(0x9c - 0x5c) / 4];
  f32 time_step;  // 0x9c
  u32 pada0;      // 0xa0
  void *lighting; // 0xa4
  u32 pada8[(0xb4 - 0xa8) / 4];
  f32 fade_time; // 0xb4
  u32 padb8[(0xd4 - 0xb8) / 4];
  u8 bd4; // 0xd4
  u8 padd5;
  u16 padd6;
};
struct KnGameChar {
  void *make_layer_list; // 0x00
  u32 pad04[(0x14 - 4) / 4];
  u32 special14[3]; // 0x14
  u32 pad20[(0xb0 - 0x20) / 4];
  f32 run_speed; // 0xb0
  u32 padb4[(0xbc - 0xb4) / 4];
  f32 fbc; // 0xbc
  u32 pad0c0[(0x13c - 0xc0) / 4];
  u32 flags13c; // 0x13c
  u32 pad140;
  u32 flags144; // 0x144
  u32 pad148;
  u32 pad14c[(0x164 - 0x14c) / 4];
  i32 layer_mask_dead; // 0x164
  u32 pad168[(0x228 - 0x168) / 4];
  u8 pad228;
  i8 b229; // 0x229
  u8 pad22a;
  u8 b22b; // 0x22b
};
struct KnCharData {
  u32 pad0;
  u32 model_flags; // 0x04
  u32 pad08[(0x24 - 8) / 4];
  KnGameChar *gc; // 0x24
};
struct KnRenderPart {
  u32 pad0;
  void **specials; // 0x04
  u32 pad8[3];
};
struct KnHierarchy {
  u32 pad0[0x168 / 4];
  i32 joint_count; // 0x168
  u32 pad16c[(0x194 - 0x16c) / 4];
  KnRenderPart *render_parts; // 0x194
};
struct KnModel {
  u32 pad0;
  KnHierarchy *hier; // 0x04
};
struct KnMiniPiece {
  u32 special[3]; // 0x00
  KnMtx matrix;   // 0x0c
  u32 pad4c[(0x68 - 0x4c) / 4];
};
struct KnMiniKit {
  u32 pad0;
  KnMiniPiece *pieces; // 0x04
  u8 count;            // 0x08
};
struct KnObj {
  u32 pad0[2];
  u32 packet[(0x50 - 8) / 4]; // 0x08
  KnModel *model;             // 0x50
  KnCharData *cd;             // 0x54
  u32 pad58[(0x68 - 0x58) / 4];
  f32 vx, vy, vz; // 0x68
  u32 pad74[(0x80 - 0x74) / 4];
  nuvec_s pos80; // 0x80
  u32 pad8c[(0xb8 - 0x8c) / 4];
  KnMtx world; // 0xb8
  u32 pad0f8[(0x22c - 0xf8) / 4];
  f32 speed; // 0x22c
  u32 pad230[(0x530 - 0x230) / 4];
  u32 light_data[1]; // 0x530
  u32 pad534[(0x9d8 - 0x534) / 4];
  u16 pad9d8;
  u8 pad9da;
  i8 b9db; // 0x9db
  u32 pad9dc[(0x128c - 0x9dc) / 4];
  f32 rvx, rvy, rvz; // 0x128c
  u32 pad1298[(0x140c - 0x1298) / 4];
  u32 f140c; // 0x140c
  u32 pad1410[(0x1418 - 0x1410) / 4];
  u32 f1418; // 0x1418
  u32 pad141c[(0x1574 - 0x141c) / 4];
  u32 f1574; // 0x1574
  u32 pad1578[(0x1584 - 0x1578) / 4];
  u32 layers1584; // 0x1584
  u32 pad1588[(0x1590 - 0x1588) / 4];
  u8 b1590; // 0x1590
  u8 pad1591[3];
  u32 pad1594[(0x15b0 - 0x1594) / 4];
  i16 s15b0; // 0x15b0
};

// GLOBAL: LEGOBATMAN 0x0095e070
extern KnPartParams Default_ADDPART;
// GLOBAL: LEGOBATMAN 0x00ad05d8
extern u32 ZeroRTL;
// GLOBAL: LEGOBATMAN 0x00ad1158
extern KnMiniKit **Char_MiniKit;
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 g_unk00aca574;
// GLOBAL: LEGOBATMAN 0x009ca938
extern void *g_unk009ca938;
// GLOBAL: LEGOBATMAN 0x009ca900
extern void *g_unk009ca900;

extern "C" {
void EvalModelAnim(void *model, void *packet, void *world, KnMtx *joints,
                   void *a, void *b, void *c, u32 layer_mask);
void NuMtxMul(KnMtx *out, KnMtx *a, KnMtx *b);
void *AddPart(KnPartParams *params);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
}
struct nuhspecial_s;
static f32 NuSinApprox(i32 angle);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
u64 Cheats_CheckFlags(u64 flags);
void PartStop_Flickerer(void *);
void FUN_005f7bb0(void *);
void FUN_005f7d00(void *);
i32 NuSpecialExistsFn(nuhspecial_s *sp);
void *CharScene_FindHSpecial(WORLDINFO_s *world, i32 id);
void AddPartDebris(void *sys, i32 index, nuvec_s *position);
void FUN_005f83e0(KnObj *obj, i32 animation, i32 excluded, i32 mode,
                  f32 vertical_scale, i32 use_reset_velocity, u16 *angle,
                  f32 amp, u8 arg28);
void KillParts_VEHICLE(KnPartParams *params, i32 part, i32 mode, KnObj *obj,
                       i32 variant, u16 xrot, u16 yrot, nuvec_s *velocity);
void FUN_00612960(KnObj *obj, i32 animation, i32 mode, f32 vertical_scale);

// FUNCTION: LEGOBATMAN 0x0043de90
void FUN_0043de90(GameObject_s *go, i32 animation, i32 excluded, i32 mode,
                  f32 vertical_scale, i32 use_reset_velocity, u16 *angle,
                  f32 amp) {
  KnObj *obj = (KnObj *)go;
  KnPartParams params;
  KnMtx matrix;
  KnMtx joints[64];
  nuvec_s momentum;
  i16 render_indices[32];
  u32 layers;
  i32 count;
  i32 k;
  i32 part_index;
  i32 variant = -1;
  u16 rot_a;
  u16 rot_b;
  if ((obj->cd->model_flags & 0x2000000) != 0 ||
      (obj->cd->gc->flags13c & 0x8000) != 0) {
    return;
  }
  GameAudio_PlaySfx(0x72, &obj->pos80, 0, 0);
  rot_a = (u16)(qrand() * (1.0f / 65535.0f) * 25486.0f - 12743.0f);
  rot_b = (u16)(qrand() * (1.0f / 65535.0f) * 16384.0f - 8192.0f);
  part_index = 0;
  if ((obj->cd->gc->flags144 & 0x40000000) != 0) {
    layers = obj->layers1584;
  } else {
    obj->b1590 = 4;
    layers = obj->cd->gc->layer_mask_dead;
    layers = FUN_004269a0(layers, obj);
  }
  if (animation != -1) {
    layers = 1u << animation;
  } else if (excluded != -1) {
    layers &= ~(1u << excluded);
  }
  EvalModelAnim(obj->model, obj->packet, &obj->world, joints, 0, 0, 0, layers);
  if ((obj->cd->model_flags & 0x4000000) != 0) {
    KnMiniKit *kit = Char_MiniKit[obj->s15b0];
    if (kit != 0) {
      for (k = 0; k < kit->count; k++) {
        void *part;
        if (NuSpecialExistsFn((nuhspecial_s *)&kit->pieces[k])) {
          matrix = kit->pieces[k].matrix;
          NuMtxMul(&matrix, &matrix, &obj->world);
          SetKillPartMom(&momentum);
          NuVecScale(&momentum, &momentum, 3.0f);
          momentum.y += 5.0;
          params = Default_ADDPART;
          momentum.x += obj->vx * 0.75;
          momentum.y += obj->vy * 0.75;
          momentum.z += obj->vz * 0.75;
          params.matrix = &matrix;
          params.velocity = &momentum;
          params.f18 = params.f14 = 0.2f;
          params.gravity = -10.0f;
          params.special = &kit->pieces[k];
          if (Cheats_CheckFlags(1)) {
            params.lighting = &ZeroRTL;
          } else {
            params.lighting = obj->light_data;
          }
          params.time_step = FRAMETIME;
          params.flags = mode == 0 ? 0x480 : 0x90;
          params.bd4 = 1;
          params.stop = PartStop_Flickerer;
          params.draw = FUN_005f7d00;
          params.impact = FUN_005f7bb0;
          part = AddPart(&params);
          if (part != 0) {
            *(f32 *)((char *)part + 0x100) =
                qrand() * (1.0f / 65535.0f) * 2.0f + 7.0f;
          }
        }
      }
    }
    return;
  }
  if (obj->f1574 != 0 ||
      NuSpecialExistsFn((nuhspecial_s *)&obj->cd->gc->special14)) {
    excluded = obj->cd->gc->b229;
  }
  FUN_005f83e0(obj, animation, excluded, mode, vertical_scale,
               use_reset_velocity, angle, amp, 1);
  if ((obj->cd->gc->flags144 & 0x400) != 0 && g_unk00aca574 != 0 &&
      (obj->cd->model_flags & 0x2000) != 0 && obj->cd->gc->fbc > 0.0f) {
    void *special = CharScene_FindHSpecial(g_unk00960894, obj->s15b0);
    if (special != 0) {
      void *part;
      matrix = obj->world;
      SetKillPartMom(&momentum);
      NuVecScale(&momentum, &momentum, 4.0f);
      momentum.y += 6.0;
      params = Default_ADDPART;
      momentum.x += obj->vx * 0.75;
      momentum.y += obj->vy * 0.75;
      momentum.z += obj->vz * 0.75;
      params.matrix = &matrix;
      params.velocity = &momentum;
      params.f14 = 0.8f;
      params.f18 = 0.4f;
      params.gravity = -10.0f;
      params.special = special;
      if (Cheats_CheckFlags(1)) {
        params.lighting = &ZeroRTL;
      } else {
        params.lighting = obj->light_data;
      }
      params.time_step = FRAMETIME;
      params.flags = mode == 0 ? 0x480 : 0x90;
      params.bd4 = 1;
      params.stop = PartStop_Flickerer;
      params.draw = FUN_005f7d00;
      params.impact = FUN_005f7bb0;
      part = AddPart(&params);
      if (part != 0) {
        *(f32 *)((char *)part + 0x100) =
            qrand() * (1.0f / 65535.0f) * 2.0f + 3.0f;
      }
    }
  } else {
    if ((obj->cd->gc->flags144 & 0x40000000) != 0) {
      layers = obj->layers1584;
    } else {
      layers = obj->cd->gc->layer_mask_dead;
      layers = FUN_004269a0(layers, obj);
    }
    if (animation != -1) {
      layers = 1u << animation;
    } else if (excluded != -1) {
      layers &= ~(1u << excluded);
    }
    EvalModelAnim(obj->model, obj->packet, &obj->world, joints, 0, 0, 0,
                  layers);
    count = ((i32 (*)(KnModel *, i16 *, u32))obj->cd->gc->make_layer_list)(
        obj->model, render_indices, layers);
    for (k = 0; k < count; k++) {
      i16 layer = render_indices[k];
      KnRenderPart *rp;
      i32 joint;
      if (layer == -1) {
        continue;
      }
      if (animation != -1 && layer != animation) {
        continue;
      }
      if (excluded != -1 && layer == excluded) {
        continue;
      }
      rp = &obj->model->hier->render_parts[layer];
      if (rp->specials == 0) {
        continue;
      }
      for (joint = 0; joint < obj->model->hier->joint_count;
           joint++, part_index++) {
        if (rp->specials[joint] == 0) {
          continue;
        }
        momentum.x = 0.0f;
        momentum.y = 1.0f;
        momentum.z = 0.0f;
        NuVecRotateZ(&momentum, &momentum, qrand());
        NuVecRotateX(&momentum, &momentum, qrand());
        momentum.y += vertical_scale;
        if (animation != -1) {
          momentum.y += 1.0;
        }
        if ((obj->cd->model_flags & 0x2000) != 0) {
          momentum.x += obj->vx * 0.75;
          momentum.y += obj->vy * 0.75;
          momentum.z += obj->vz * 0.75;
        } else if (use_reset_velocity != 0) {
          momentum.x += obj->rvx * 0.75;
          momentum.y += obj->rvy * 0.75;
          momentum.z += obj->rvz * 0.75;
        } else if (angle != 0) {
          momentum.x += NuSinApprox(*angle) * 2.0f;
          momentum.z += NuSinApprox(*angle + 0x4000) * 2.0f;
        }
        NuMtxMul(&matrix, &joints[joint], &obj->world);
        params = Default_ADDPART;
        params.f18 = params.f14 = 0.1f;
        params.gravity = -5.0f;
        params.matrix = &matrix;
        params.velocity = &momentum;
      }
    }
  }
  if (g_unk00aca574 != 0) {
    if (g_unk00960894->area != g_unk009ca938 &&
        g_unk00960894->area != g_unk009ca900) {
      if ((obj->f140c & 0x10) != 0) {
        variant = 3;
      }
      if ((obj->f140c & 8) != 0) {
        if (g_unk00960578 == -1 ||
            (obj->b9db != g_unk00960578 && (obj->f1418 & 0x4000) == 0)) {
          variant = 2;
        }
      }
    } else if (g_unk00960894->area == g_unk009ca938 ||
               g_unk00960894->area == g_unk009ca900) {
      variant = qrand() / 21846;
    }
    if (variant >= 0) {
      KillParts_VEHICLE(&params, part_index, mode, obj, variant, rot_a, rot_b,
                        &momentum);
    }
  }
  if (obj->cd->gc->b22b == 0) {
    FUN_00612960(obj, animation, mode, vertical_scale);
  }
  if (g_unk00960578 != -1 &&
      (obj->b9db == g_unk00960578 || (obj->f1418 & 0x4000) != 0)) {
    AddPartDebris(*(void **)((char *)g_unk00960894 + 0x13c), 3, &obj->pos80);
  }
}

extern nuvec_s g_unk0095fd20;
extern nuvec_s v000;
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void PlaySfx(char *name, nuvec_s *position);

// from saga-pc legogame/game_obj.cpp (KillParts_TIEFIGHTER)
// FUNCTION: LEGOBATMAN 0x0043dc00
void KillParts_VEHICLE(KnPartParams *params, i32 part, i32 mode, KnObj *obj,
                       i32 variant, u16 xrot, u16 yrot, nuvec_s *velocity) {
  if (mode != 0) {
    params->flags = 0x10;
  } else {
    params->flags = 0x400;
  }
  if ((f64)obj->speed / obj->cd->gc->run_speed <= 0.25 && g_unk00aca574 == 0) {
    params->flags = 0x90;
    params->stop = PartStop_Flickerer;
    params->draw = FUN_005f7d00;
    params->impact = FUN_005f7bb0;
    params->gravity = -8.0f;
    params->velocity = velocity;
    AddPart(params);
    return;
  }
  switch (variant) {
  default:
    params->bounce = 0.5f;
    params->flags = 0x191;
    params->kill = FUN_0043d8c0;
    params->draw = FUN_005f7d00;
    params->impact = FUN_0043d9a0;
    params->velocity = velocity;
    break;
  case 0: {
    nuvec_s spin;
    params->flags = 0x111;
    spin.x = obj->vx * 0.75;
    spin.y = obj->vx * 0.75;
    spin.z = obj->vz * 0.75;
    if (part == 5) {
      NuVecRotateX(&spin, &spin, -yrot);
      NuVecRotateY(&spin, &spin, -xrot);
      params->move = (void *)FUN_0043db90;
    } else {
      NuVecRotateX(&spin, &spin, yrot);
      NuVecRotateY(&spin, &spin, xrot);
      params->move = (void *)FUN_0043da90;
    }
    params->fade_time = 2.0f;
    params->kill = FUN_0043d8c0;
    params->impact = FUN_0043d9a0;
    params->velocity = &spin;
    PlaySfx("Tie_Spins", &obj->pos80);
    break;
  }
  case 2:
    params->flags = 0x11;
    params->kill = FUN_0043d8f0;
    params->fade_time = FRAMETIME;
    params->velocity = &v000;
    break;
  case 3:
    params->flags = 0x11;
    params->kill = FUN_0043d950;
    params->fade_time = FRAMETIME;
    params->velocity = &g_unk0095fd20;
    break;
  }
  AddPart(params);
}

// FUNCTION: LEGOBATMAN 0x0043eab0
void FUN_0043eab0(Unk43eab0Obj *o, int a, f32 f) {
  FUN_0043de90((GameObject_s *)o, -1, -1, a, f, 0, 0, 0.0f);
  if (o->f1160)
    FUN_0043de90((GameObject_s *)o->f1160, -1, -1, a, f, 0, 0, 0.0f);
}

// FUNCTION: LEGOBATMAN 0x0043eb20
i32 FUN_0043eb20(u32 flags, Unk43eb20Obj *o, Unk43eb20Tgt2 *t) {
  if (t && (flags & 0x40) && o->b24c == 0xff && (o->f140c & 0x80000000) == 0) {
    char c = o->b9db;
    if (c != 0x74 && c != 0x30) {
      if (g_unk00960578 == -1 ||
          (c != g_unk00960578 && (o->f1418 & 0x4000) == 0)) {
        f32 r = (f32)(qrand() * 1.52587890625e-05 * 100.0);
        if (!(r > t->hold->stat->thresh)) {
          return 1;
        }
      }
    }
  }
  return 0;
}

struct nupad_s;
struct BOLT_s;
void NewRumble(nupad_s *pad, f32 strength, i32 frames);
void NewBuzz(nupad_s *pad, f32 duration, i32 mode);
void PlaySfx(char *name, nuvec_s *position);
i32 GameAudio_GetPlrSfxBits(void *object);
void FUN_00443e60(GameObject_s *object, nuvec_s *position, i32 a);
void TakeHitRumble(GameObject_s *object);
extern "C" i32 Player_HasInvincibility(GameObject_s *object);
extern i32 MiniCutCam;
// GLOBAL: LEGOBATMAN 0x00941744
extern f32 g_unk00941744;

// from saga-pc legogame/game_obj.cpp
// FUNCTION: LEGOBATMAN 0x0043ebf0
void ObjHitShield(GameObject_s *attacker, GameObject_s *target, i32 damage,
                  BOLT_s *bolt) {
  i32 health;
  f32 first_rumble;
  f32 second_rumble;
  char *a = (char *)attacker;
  char *t = (char *)target;
  if (a != 0 && !(a[0x1fc] & 1)) {
    a = 0;
  }
  if (*(f32 *)(t + 0x11cc) == 1.0f && *(f32 *)(t + 0x11d0) > 0.0f) {
    if (a != 0 && !(a[0x1fc] & 0x80) && *(i8 *)(a + 0x9db) != 0x39) {
      damage = 0;
    }
  }
  if (a != 0 && (a[0x1fc] & 0x80)) {
    FUN_00443e60((GameObject_s *)a, (nuvec_s *)(a + 0x80), 1);
  }
  GameAudio_PlaySfx(0x56, (nuvec_s *)(t + 0x80), GameAudio_GetPlrSfxBits(a), 0);
  if (t[0x1fc] & 0x80) {
    TakeHitRumble((GameObject_s *)t);
  }
  if (MiniCutCam != 0 && (t[0x1fc] & 0x80)) {
    damage = 0;
  }
  if (*(u8 *)(t + 0x1321) > 0 && damage > 0) {
    if ((t[0x1fc] & 0x80) && Player_HasInvincibility((GameObject_s *)t)) {
      damage = 0;
    }
    health = *(u8 *)(t + 0x1321) - damage;
    if (health <= 0) {
      PlaySfx("DDekaFlicker", (nuvec_s *)(t + 0x80));
      *(f32 *)(t + 0x11d0) = 0.5f;
      *(u8 *)(t + 0x1321) = 0;
      *(f32 *)(t + 0x11cc) = 0.0f;
      first_rumble = 0.8f;
      second_rumble = 0.3f;
    } else {
      PlaySfx("DDekaHit", (nuvec_s *)(t + 0x80));
      first_rumble = 0.5f;
      *(u8 *)(t + 0x1321) = (u8)health;
      second_rumble = 0.0f;
      *(f32 *)(t + 0x11d0) = g_unk00941744;
    }
    if (a != 0) {
      if (first_rumble > 0.0f) {
        NewRumble(**(nupad_s ***)(a + 0x112c), first_rumble, 0);
      }
      if (second_rumble > 0.0f) {
        NewRumble(**(nupad_s ***)(a + 0x112c), second_rumble, 0);
      }
    }
    return;
  }
  if (a != 0) {
    NewBuzz(**(nupad_s ***)(a + 0x112c), 0.1f, 0);
  }
}

struct APIOBJECT_s;
struct MvPair;
struct Unk631670Obj;
struct DETONATOR_s;
struct EXPLOSION;
i32 Move_CanGrabPair(MvPair *a, MvPair *b);
i32 FUN_00597080(APIOBJECT_s *first, APIOBJECT_s *second);
i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 b,
              i32 c, i32 d);
EXPLOSION *FUN_00415d00(nuvec_s *position, i32 flags, f32 radius);
DETONATOR_s *Detonator_FindCharacterDetonator(GameObject_s *character);
i32 FUN_00631670(Unk631670Obj *a, Unk631670Obj *b);
extern i16 g_unk009364f4, g_unk009364a0, g_unk00936408;
extern i32 g_unk0096058c;
extern WORLDINFO_s *WORLD;

#include <stdlib.h>

struct CHEAT_s;
struct GAMECAMERA_s;
struct TORPEDOPACKET;
struct ADAPTIVEDIFFICULTY;
struct Unk0048df00Obj;
struct Unk4c6fa0Obj;
struct Unk63a200Obj;
struct Unk5ccee0Obj;
struct Unk5f1330Obj;
struct ANIMPACKET_s;
struct CHARACTERMODEL_s;

// Item type as the hit sound reads it.
struct Unk0043ee70ItemType {
  u8 pad0[0x30];
  u64 flags; // 0x30
  u8 pad38[0xf4 - 0x38];
  i16 hit_sfx; // 0xf4, -1 = none
};
struct Unk5f1330Mid {
  i32 pad0[2];
  Unk0043ee70ItemType *type; // 0x08
};

struct Unk0043ee70Level {
  u8 pad0[0x64];
  u32 flags; // 0x64
};

i32 Unk_00499190(void);
i32 ObjHitObj_Flags(GameObject_s *object);
i32 RotDiff(u16 current, u16 target);
i32 NewBlockAction(Unk63a200Obj *obj);
i32 StunGameObject(GameObject_s *object, GameObject_s *attacker, f32 duration,
                   i32 flags);
void SetFlicker(GameObject_s *object, f32 duration);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 flags);
void PlayHurtSfx(GameObject_s *object);
i32 Unk_005d7750(GameObject_s *owner);
i32 GetUnk0093618c(void);
Unk5f1330Mid *PlayerItems_CurrentItem(Unk5f1330Obj *p);
extern "C" u32 AnimFlags(CHARACTERMODEL_s *model, i32 animation);
extern "C" void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
void GameAudio_PlaySfxById(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void PlayerTakeHit(GameObject_s *obj, GameObject_s *att);
i32 DeactivatePlayer(GameObject_s *obj, f32 time, GameObject_s *by);
i32 Player_HasFastBuild(GameObject_s *player);
void GizBuildIt_SetToStart(Unk5ccee0Obj *obj, i32 a, i32 b);
void Player_ClearContext(GameObject_s *obj, i32 a);
void FUN_004c6fa0(Unk4c6fa0Obj *obj, i32 arg);
void LoseHat(GameObject_s *object);
u32 FUN_0048df00(Unk0048df00Obj *obj, i32 type);
void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups,
                nuvec_s *position, nuvec_s *direction, f32 unused,
                i32 player_id, f32 speed, f32 lifetime, GameObject_s *owner,
                i32 random_type, i32 bonus);
void FUN_004c1120(GameObject_s *object);
void KillRumble(GameObject_s *object);
void HitRumble(GameObject_s *object);
i32 PlayDoomedSfx(GameObject_s *object);
void FUN_005a0200(char *obj);
void LoseHitPoints(GameObject_s *obj, i32 count);
i32 Cheat_IsOn(CHEAT_s *cheat);
i32 FUN_0048dc20(void);
void DropTorpedoPickups(TORPEDOPACKET *packet, i32 count);
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, NUVEC *source);
f32 FUN_00431ac0(ADAPTIVEDIFFICULTY *c, f32 delta);
void Arcade_Kill(i32 player_index, i32 killed_player);

extern CHARCONTEXTINFO *CInfo;
extern GAMECAMERA_s *GameCam;
extern i32 Arcade;
extern i32 BonusArea;
// GLOBAL: LEGOBATMAN 0x00aca8f8
extern i32 g_unk00aca8f8;
// One-shot arguments of the next ObjHitObj call.
// GLOBAL: LEGOBATMAN 0x00ac7444
extern f32 g_unk00ac7444;
// GLOBAL: LEGOBATMAN 0x00ac7448
extern f32 g_unk00ac7448;
// GLOBAL: LEGOBATMAN 0x00ac744c
extern BOLT_s *g_unk00ac744c;
// GLOBAL: LEGOBATMAN 0x00ac7450
extern i32 g_unk00ac7450;
// GLOBAL: LEGOBATMAN 0x00ac7454
extern i32 g_unk00ac7454;
// GLOBAL: LEGOBATMAN 0x00ac7458
extern i32 g_unk00ac7458;
// GLOBAL: LEGOBATMAN 0x00ac745c
extern i32 g_unk00ac745c;
// GLOBAL: LEGOBATMAN 0x00ac7460
extern i32 g_unk00ac7460;
// GLOBAL: LEGOBATMAN 0x00ac7464
extern i16 *g_unk00ac7464;
// GLOBAL: LEGOBATMAN 0x00960528
extern i32 g_unk00960528;
// GLOBAL: LEGOBATMAN 0x00acb68c
extern i32 g_unk00acb68c;
// GLOBAL: LEGOBATMAN 0x00936e34
extern i32 g_unk00936e34;
// GLOBAL: LEGOBATMAN 0x00961c4c
extern i32 g_unk00961c4c;
// GLOBAL: LEGOBATMAN 0x00960518
extern i32 g_unk00960518;
// GLOBAL: LEGOBATMAN 0x00960514
extern i32 g_unk00960514;
// GLOBAL: LEGOBATMAN 0x009604a8
extern i32 g_unk009604a8;
// GLOBAL: LEGOBATMAN 0x00960480
extern i32 g_unk00960480;
// GLOBAL: LEGOBATMAN 0x0093ae6c
extern i32 g_unk0093ae6c;
// GLOBAL: LEGOBATMAN 0x0093ae70
extern f32 g_unk0093ae70;
// GLOBAL: LEGOBATMAN 0x009364a4
extern i16 g_unk009364a4;
// GLOBAL: LEGOBATMAN 0x009364d4
extern i16 g_unk009364d4;
// GLOBAL: LEGOBATMAN 0x00936494
extern i16 g_unk00936494;
// GLOBAL: LEGOBATMAN 0x009c5a04
extern i32 g_unk009c5a04;
// GLOBAL: LEGOBATMAN 0x009c5a00
extern i32 g_unk009c5a00;
// GLOBAL: LEGOBATMAN 0x00960314
extern i32 BonusWinner;
// GLOBAL: LEGOBATMAN 0x009cb0b0
extern i32 g_unk009cb0b0;
// GLOBAL: LEGOBATMAN 0x00942e4c
extern f32 g_unk00942e4c;
// GLOBAL: LEGOBATMAN 0x00942e50
extern f32 g_unk00942e50;
// GLOBAL: LEGOBATMAN 0x00ab0854
extern i32 g_unk00ab0854;
// GLOBAL: LEGOBATMAN 0x00ab0874
extern f32 BuildUpScale;
// GLOBAL: LEGOBATMAN 0x00ab0848
extern f32 DrawBuildUpTime;
// GLOBAL: LEGOBATMAN 0x00ab0850
extern f32 g_unk00ab0850;
// GLOBAL: LEGOBATMAN 0x00937030
extern CHEAT_s g_unk00937030;
// GLOBAL: LEGOBATMAN 0x00936e3c
extern f32 g_unk00936e3c;
// GLOBAL: LEGOBATMAN 0x00936e40
extern f32 g_unk00936e40;
// GLOBAL: LEGOBATMAN 0x009c59d4
extern ADAPTIVEDIFFICULTY adaptivedifficulty;
// GLOBAL: LEGOBATMAN 0x0093af60
extern u8 g_unk0093af60[3];

static __forceinline i32 PlayerSlotBits(GameObject_s *object) {
  return object && (object->b24c == 0 || object->b24c == 1) ? 1 << object->b24c
                                                            : 0;
}

// A hit by attacker (may be NULL) on target: shields, blocking, stun, sounds,
// hit points, and death with its pickups. damage -1 kills. Returns 0 for no
// hit, 1 for a hit, 2 for a kill.
// from saga-pc legogame/game_obj.cpp
// FUNCTION: LEGOBATMAN 0x0043ee70
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage,
              i32 flags, i32 probe, i32 ignored) {
  i32 result;
  i32 reaction_trigger;
  i32 no_hurt;
  i32 no_impact;
  i32 no_rumble;
  i32 no_reaction;
  i32 original_damage; // before the rules below change it
  i32 sabre;
  i32 stun;
  i32 health;
  i32 coins;
  i32 hearts;
  i32 reaction_result;
  i16 *parts_angle;
  BOLT_s *bolt;
  u16 angle;
  f32 random_unit;
  f32 vertical_scale;
  f32 amplitude;

  if (WORLD && WORLD->area && (WORLD->area->flags & 0x40) && target &&
      target->p54 && NuStrIStr(target->p54->file, "dummychar")) {
    return 0;
  }
  if (!target || !(target->flags1fc & 1) || !(target->flags1fc & 0x1000) ||
      target->b257 || target->f1544 > 0.0f) {
    return 0;
  }
  if (g_unk00aca8f8) {
    return 0;
  }
  result = 0;
  reaction_trigger = 0;
  no_hurt = g_unk00ac7450;
  no_impact = g_unk00ac7454;
  no_rumble = g_unk00ac7458;
  vertical_scale = g_unk00ac745c ? 1.0f : 0.0f;
  no_reaction = g_unk00ac7460;
  parts_angle = g_unk00ac7464;
  random_unit = qrand() * 1.5259021893143654e-05;
  original_damage = damage;
  g_unk00ac7450 = 0;
  g_unk00ac7454 = 0;
  g_unk00ac7458 = 0;
  g_unk00ac745c = 0;
  g_unk00ac7464 = NULL;
  g_unk00ac7460 = 0;
  bolt = g_unk00ac744c;
  g_unk00ac744c = NULL;
  amplitude = 0.0f;
  if (vertical_scale == 0.0f && (target->p54->p24->flags14c & 0x80000000)) {
    vertical_scale = 2.25f;
  }
  if (!flags) {
    flags = ObjHitObj_Flags(attacker);
  }
  if (Unk_00499190() && (target->flags1fc & 0x80)) {
    return 0;
  }
  if (target->p54->p24->flags13c & 0x8000) {
    return 0;
  }
  if (target->b9db == 0x5f || target->b9db == 0x60 || target->b9db == 0x75) {
    return 0;
  }
  if (!(damage == -1 && (flags & 0x200))) {
    if (target->b9db == 0 && (target->b9df == 4 || target->b9df == 3)) {
      return 0;
    }
    if (target->b9db == 0xe || target->b9db == 0xd) {
      return 0;
    }
    if (target->s9d0 == 0x59 && target->b9db == 1 &&
        (target->p54->p24->flags13c & 0x800000)) {
      return 0;
    }
  }
  if (g_unk00960528 != -1 && (target->flags1fc & 0x80) &&
      target->b9db == g_unk00960528 && target->special_move != -1) {
    return 0;
  }
  if (CInfo[target->b9db].flags & 0x400000000ULL) {
    return 0;
  }
  if (attacker && !(attacker->flags1fc & 1)) {
    attacker = NULL;
  }
  if (target->b24c != -1) {
    g_unk00acb68c = 0;
  }
  if (g_unk00936e34) {
    if (target->b9db == 0x51 || target->b9db == 0x4c) {
      damage = 0;
    }
    if (WORLD->area == g_unk009ca938 && bolt &&
        *((u8 *)bolt + 0x103) == g_unk00961c4c && !(target->f1534 > 0.0f) &&
        (!(target->flags1410 & 0x4000000) ||
         (target->invulnerable_except & flags))) {
      flags |= 1;
    }
  }
  if (attacker) {
    if (attacker->flags1fc & 0x80) {
      FUN_00443e60(attacker, &target->v80, 1);
    }
    if (attacker->flags1418 & 0x800) {
      attacker->flags1f8 = (attacker->flags1f8 & ~4) | 0x10000;
    }
  }
  if (damage > 0 || damage == -1) {
    target->flags140c |= 1;
    if (flags & 0x80) {
      target->flags140c |= 8;
    }
  }
  sabre = flags & 0x100;
  if (sabre) {
    if ((CInfo[target->b9db].flags & 0x4000000) ||
        (target->b9db != -1 &&
         (target->b9db == g_unk00960518 || target->b9db == g_unk00960514))) {
      if (abs(RotDiff(attacker->facing_angle, target->facing_angle)) > 0x4000 &&
          !(g_unk009604a8 != -1 && attacker->b9db == g_unk009604a8 &&
            attacker->pad10[0] == 6)) {
        if (target->flags1fc & 0x80) {
          NewRumble(target->p112c->pad0, 0.75f, 0);
        }
        if (g_unk00960480 != -1 && target->b9db == g_unk00960480) {
          NewBlockAction((Unk63a200Obj *)target);
        }
        return 0;
      }
    }
  }
  stun = flags & 0x40000;
  if (!stun && target->f11cc >= 1.0f) {
    i32 shield_damage;
    if (sabre) {
      if (damage == -1 ||
          (g_unk009604a8 != -1 && attacker->b9db == g_unk009604a8 &&
           attacker->pad10[0] == 6)) {
        shield_damage = target->shield_hitpoints;
      } else {
        shield_damage = original_damage;
      }
    } else {
      shield_damage = 0;
    }
    ObjHitShield(attacker, target, shield_damage, bolt);
    return 0;
  }
  if (target->flags140c & 0x80000000) {
    if (damage > 1 || damage < 0) {
      damage = 1;
    }
    if (target->type15b0 == g_unk009364a0 && !(flags & 0x4000)) {
      damage = 0;
    }
  } else if (attacker && sabre && attacker->b9db == 5 &&
             attacker->pad10[0] == 6) {
    if (target->b24c == -1) {
      damage = -1;
    }
  } else if (g_unk00960578 != -1 &&
             (target->b9db == g_unk00960578 || (target->flags1418 & 0x4000))) {
    damage = -1;
  }
  if (stun) {
    if (!StunGameObject(target, attacker, g_unk0093ae70, flags)) {
      return 0;
    }
    SetFlicker(target, 0.4f);
    if (attacker && (attacker->flags1fc & 0x80)) {
      NewBuzzFrames(attacker->p112c->pad0, 2, 0);
    }
    PlayHurtSfx(target);
    damage = 0;
    no_impact = 1;
    result = 1;
  } else if ((target->flags140c & 0x800000) && (flags & 0x80)) {
    damage = 0;
  } else if (!(flags & 1)) {
    if ((flags & 2) && !(target->flags1fc & 0x80) &&
        !(((Unk0043ee70Level *)WORLD->current_level)->flags & 0x1000000) &&
        !Unk_005d7750(target) && target->type15b0 != g_unk009364a4) {
      if (!(target->flags140c & 0x80000000) && !(flags & 0x10000) &&
          g_unk0093ae6c != 0 && attacker && attacker->b24c != -1 &&
          target->b24c == -1 && !(target->flags1fc & 2) &&
          target->b9db != 0x5a) {
        if (flags & 0x80) {
          reaction_trigger = 1;
        } else {
          attacker->pad18[0x1593 - 0x1588] =
              (attacker->pad18[0x1593 - 0x1588] + 1) % g_unk0093ae6c;
          if (attacker->pad18[0x1593 - 0x1588] == 0) {
            reaction_trigger = 1;
          } else {
            damage = 0;
          }
        }
      } else {
        damage = 0;
      }
    } else if ((flags & 4) && (target->flags1f8 & 0x400) &&
               !(target->flags1f8 & 0x10005) &&
               !(((Unk0043ee70Level *)WORLD->current_level)->flags &
                 0x1000000) &&
               target->f135c == 0.0f) {
      damage = 0;
    } else if ((flags & 8) && !(flags & 4) && (target->flags1fc & 0x80) &&
               !(((Unk0043ee70Level *)WORLD->current_level)->flags &
                 0x1000000)) {
      damage = 0;
    } else if (MiniCutCam && (target->flags1fc & 0x80)) {
      damage = 0;
    } else if ((i32)target->p112c == GetUnk0093618c()) {
      damage = 0;
    } else if ((target->flags1580 & 0x10) && !target->p1158) {
      damage = 0;
    } else if ((flags & 4) && !(target->flags1fc & 0x80) &&
               (!(target->flags140c & 0x80000000) || (flags & 0x8000)) &&
               (!attacker || !(attacker->p54->p24->flags13c & 0x800000)) &&
               !g_unk009c5a04 && g_unk0093ae6c != 0 && !(flags & 0x10000) &&
               attacker && (!(target->flags1fc & 2) || (flags & 0x8000)) &&
               target->b9db != 0x5a) {
      if (flags & 0x8000) {
        reaction_trigger = 1;
      } else {
        attacker->pad18[0x1593 - 0x1588] =
            (attacker->pad18[0x1593 - 0x1588] + 1) % g_unk0093ae6c;
        if (attacker->pad18[0x1593 - 0x1588] == 0) {
          reaction_trigger = 1;
        }
      }
    }
  }
  if (reaction_trigger && no_reaction) {
    reaction_trigger = 0;
  }
  if (attacker) {
    target->last_attacker = attacker;
  }
  if (attacker && (attacker->flags1fc & 0x80) &&
      AIScriptSetBaseScriptStateByName((AISCRIPTPROCESS_s *)target->process290,
                                       "TakenHitFromPlayer")) {
    AIScriptProcess(WORLD->aiSys2bf8, target,
                    (AISCRIPTPROCESS_s *)target->process290,
                    (AISCRIPTPROCESS_s *)target->process290, FRAMETIME);
  } else if (AIScriptSetBaseScriptStateByName(
                 (AISCRIPTPROCESS_s *)target->process290, "TakenHit")) {
    AIScriptProcess(WORLD->aiSys2bf8, target,
                    (AISCRIPTPROCESS_s *)target->process290,
                    (AISCRIPTPROCESS_s *)target->process290, FRAMETIME);
  }
  if (!stun) {
    if (!no_impact && !bolt) {
      Unk5f1330Mid *item = NULL;
      if (attacker && (flags & 0x2100)) {
        item = PlayerItems_CurrentItem((Unk5f1330Obj *)attacker);
        if (!(sabre ? item->type->flags & 0x100000000ULL
                    : item->type->flags & 4)) {
          item = NULL;
        }
      }
      if (g_unk00aca574) {
        GameAudio_PlaySfx(0x3b, &target->v80, PlayerSlotBits(attacker), 0);
      } else if (item && item->type->hit_sfx != -1) {
        GameAudio_PlaySfxById(item->type->hit_sfx, &target->v80, 0, 0);
      } else if (flags & 0x40) {
        if (attacker && attacker->b9db == 0x26 &&
            (AnimFlags((CHARACTERMODEL_s *)attacker->p50, attacker->s9d0) &
             0x1000000)) {
          GameAudio_PlaySfx(0x70, &target->v80, 0, 0);
        } else {
          GameAudio_PlaySfx(0x6d, &target->v80, PlayerSlotBits(attacker), 0);
        }
      } else if (attacker) {
        if (attacker->p54->model_flags & 8) {
          GameAudio_PlaySfx(0x56, &target->v80,
                            GameAudio_GetPlrSfxBits(attacker), 0);
        } else {
          GameAudio_PlaySfx(0x6d, &target->v80, 0, 0);
        }
      }
    }
    if ((target->f1534 > 0.0f || ((target->flags1410 & 0x4000000) &&
                                  !(target->invulnerable_except & flags))) &&
        !(flags & 1)) {
      if (target->still_do_take_hit_anim) {
        PlayerTakeHit(target, attacker);
      }
    } else if (target->b9db == 0x15 && (target->flags140c & 0x80000000)) {
      if (target->type15b0 == g_unk009364d4) {
        if (target->f1534 <= 0.0f) {
          target->f1534 = 0.4f;
        }
      } else {
        target->f1534 = 2.5f;
      }
    } else if ((target->p54->model_flags & 0x10) && !target->current_hp &&
               (flags & 0x40) && random_unit > 0.75f) {
      DeactivatePlayer(target, 5.0f, NULL);
    } else if (damage == -1 || target->flicker_time <= 0.0f ||
               (attacker && (attacker->flags1fc & 0x80))) {
      if (target->b9db == 0x2d && !Player_HasFastBuild(target)) {
        GizBuildIt_SetToStart((Unk5ccee0Obj *)target->techno, 1, 1);
      }
      Player_ClearContext(target, 0);
      FUN_004c6fa0((Unk4c6fa0Obj *)target, 1);
      if (!g_unk009c5a00) {
        LoseHat(target);
      }
      if (damage != -1 &&
          (!target->current_hp ||
           ((target->flags1fc & 0x80) && Player_HasInvincibility(target)))) {
        PlayerTakeHit(target, attacker);
        if (target->flags1fc & 0x80) {
          TakeHitRumble(target);
        }
      } else {
        if (damage == -1) {
          health = 0;
        } else {
          health = target->current_hp - damage;
          if (health < 0) {
            health = 0;
          }
        }
        if (health <= 0 && (target->flags1580 & 0x10)) {
          coins = 0;
          if ((target->flags1fc & 0x80) && target->score_multiplier &&
              *(u32 *)target->score_multiplier > 0 && BonusWinner == -1) {
            coins = FUN_0048df00((Unk0048df00Obj *)target, 1);
          }
          AddPickups(coins, 0, 0, 0, &target->v80, NULL, 2.0f,
                     attacker ? attacker->b24c : -1, 1.0f, 2000000.0f, attacker,
                     1, 0);
          DeactivatePlayer(target, 1000000000.0f, NULL);
          target->current_hp = target->hitpoints;
          SetFlicker(target, 0.4f);
        } else if (((target->p54->model_flags & 0x40000000) ||
                    (target->p54->p24->flags14c & 0x800)) &&
                   (health <= 0 || target->b9db == 0x17)) {
          coins = 0;
          if ((target->flags1fc & 0x80) && target->score_multiplier &&
              *(u32 *)target->score_multiplier > 0 && BonusWinner == -1) {
            coins = FUN_0048df00((Unk0048df00Obj *)target, 1);
          }
          AddPickups(coins, 0, 0, 0, &target->v80, NULL, 2.0f,
                     attacker ? attacker->b24c : -1, 1.0f, 2000000.0f, attacker,
                     1, 0);
          if (target->b9db != 0x17) {
            SetFlicker(target, 0.4f);
          }
          Player_ClearContext(target, 1);
          target->current_hp = target->hitpoints;
        } else if (health <= 0 && !(target->flags140c & 0x80000000)) {
          if (probe) {
            result = 2;
          } else if (target->b9db == 0x5d) {
            FUN_004c1120(target);
            target->current_hp = 1;
          } else if (g_unk009cb0b0 &&
                     FUN_0043eb20(flags, (Unk43eb20Obj *)target,
                                  (Unk43eb20Tgt2 *)attacker)) {
            f32 speed;
            LoseHat(target);
            target->b9db = 0x5f;
            target->s9d0 = 0xb9;
            if (((void **)target->p50->p0c)[0xb9] == NULL) {
              target->s9d0 = 5;
            }
            target->f98c = 0.0f;
            target->current_hp = 1;
            target->f998 = 2.0f;
            angle = NuAtan2D(target->v80.x - attacker->v80.x,
                             target->v80.z - attacker->v80.z);
            speed = (qrand() * 1.5259021893143654e-05 * 0.2f + 0.9f) *
                    g_unk00942e4c;
            *(f32 *)&target->pad8a0[0x94c - 0x8a0] = NuSinApprox(angle) * speed;
            *(f32 *)&target->pad954[0] = NuSinApprox(angle + 0x4000) * speed;
            *(u16 *)&target->facing_angle = angle + 0x8000;
            if (attacker->b24c == 0 || attacker->b24c == 1) {
              target->pad9e2[0] = attacker->b24c;
            } else {
              target->pad9e2[0] = 0xff;
            }
            target->flags9e4 &= ~0x200;
            target->velocity.y =
                (qrand() * 1.5259021893143654e-05 * 0.3f + 0.2f) *
                g_unk00942e50;
            *(f32 *)&target->pad8a0[0x94c - 0x8a0] *= 2.0;
            *(f32 *)&target->pad954[0] *= 2.0;
            ResetAnimPacket((ANIMPACKET_s *)target->pad08, -1);
            SetFlicker(target, 0.4f);
            if ((attacker->flags1fc & 0x80) && !no_rumble) {
              KillRumble(attacker);
            }
            if (!PlayDoomedSfx(target)) {
              FUN_005a0200((char *)target);
            }
          } else if (reaction_trigger &&
                     (reaction_result = StunGameObject(
                          target, attacker, g_unk0093ae70, flags)) != 0) {
            target->current_hp = 1;
            SetFlicker(target, 0.4f);
            if (reaction_result == 2 && attacker &&
                (attacker->flags1fc & 0x80) && !no_rumble) {
              KillRumble(attacker);
            }
          } else {
            LoseHitPoints(target, target->current_hp);
            hearts = 0;
            coins = 0;
            if (target->b24c != -1) {
              if (target->flags1fc & 0x80) {
                if (target->score_multiplier &&
                    *(u32 *)target->score_multiplier > 0 && BonusWinner == -1) {
                  coins = FUN_0048df00((Unk0048df00Obj *)target, 1);
                }
                if (!g_unk00ab0854) {
                  BuildUpScale = 1.5f;
                }
                DrawBuildUpTime = 1.0f;
                g_unk00ab0850 = 1.0f;
              }
            } else if (!(target->flags1fc & 0x80)) {
              if (BonusArea) {
                coins = *(u16 *)&target->p54->p24->pad2[0];
              } else if (Cheat_IsOn(&g_unk00937030)) {
                coins = 350;
              } else if (g_unk00960578 != -1 &&
                         (target->b9db == g_unk00960578 ||
                          (target->flags1418 & 0x4000))) {
                coins =
                    (50 - (i32)(qrand() * -0.0004577706567943096)) / 10 * 10;
              } else {
                coins = 0;
              }
              if ((attacker && attacker->type15b0 != g_unk00936494) ||
                  target->type15b0 != g_unk00936494) {
                hearts = FUN_0048dc20();
              }
            }
            if (coins > 0 || hearts) {
              AddPickups(coins, hearts, 0, 0, &target->v80, NULL, 2.0f, -1,
                         1.0f, 2000000.0f, attacker, !BonusArea && coins < 2500,
                         BonusArea ? 1 : 0);
            }
            if (target->torpedo &&
                (!WORLD->area || !(WORLD->area->flags & 4))) {
              DropTorpedoPickups((TORPEDOPACKET *)target->torpedo,
                                 *(u8 *)target->torpedo);
            }
            if (parts_angle) {
              amplitude = 2.0f;
            } else if (attacker && (flags & 0x40) && g_unk00ac7444 != 0.0f) {
              angle = NuAtan2D(target->position.x - attacker->position.x,
                               target->position.z - attacker->position.z);
              parts_angle = (i16 *)&angle;
              amplitude = g_unk00ac7444;
            } else if (attacker && (flags & 0x200) && g_unk00ac7448 != 0.0f) {
              angle = NuAtan2D(target->position.x - attacker->position.x,
                               target->position.z - attacker->position.z);
              parts_angle = (i16 *)&angle;
              amplitude = g_unk00ac7448;
            } else {
              parts_angle = NULL;
            }
            FUN_0043de90(target, -1, -1, 1, vertical_scale, 0,
                         (u16 *)parts_angle, amplitude);
            KillGameObject(target, 2, 0);
            if (target->flags1fc & 0x80) {
              GameCam_Judder(GameCam, 0.2f, 0, NULL);
            }
            if (attacker && (attacker->flags1fc & 0x80) &&
                (target->flags1f8 & 1) &&
                !(target->p54->model_flags & 0x80000) && (flags & 4)) {
              FUN_00431ac0(&adaptivedifficulty, g_unk00936e3c);
            } else if ((target->flags1fc & 0x80) && (flags & 2)) {
              FUN_00431ac0(&adaptivedifficulty, g_unk00936e40);
            }
            result = 2;
          }
        } else {
          if (target->flags1fc & 0x80) {
            TakeHitRumble(target);
          }
          LoseHitPoints(target, target->current_hp - health);
          if (damage) {
            if (AIScriptSetBaseScriptStateByName(
                    (AISCRIPTPROCESS_s *)target->process290, "LostHitPoints")) {
              AIScriptProcess(WORLD->aiSys2bf8, target,
                              (AISCRIPTPROCESS_s *)target->process290,
                              (AISCRIPTPROCESS_s *)target->process290,
                              FRAMETIME);
            }
            SetFlicker(target, 0.4f);
          }
          result = 1;
          PlayerTakeHit(target, attacker);
          if (target->b24c != -1 && damage > 0) {
            target->shield_state -= damage;
            if (target->shield_state < 1) {
              target->shield_state = 1;
            }
            if ((target->p54->model_flags & 0x20) && target->b258) {
              i32 index = target->shield_state - 1;
              if (index > 2) {
                index = 2;
              }
              index = g_unk0093af60[2 - index];
              if (target->p50->locator_present[index]) {
                AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, -1,
                              (nuvec_s *)&target->locator_mtx[index].m[12]);
              }
            }
          }
        }
      }
      if (!no_hurt && result != 2 && target->b9db != 0x17) {
        PlayHurtSfx(target);
      }
    }
    if (attacker && (attacker->flags1fc & 0x80)) {
      if (!no_rumble) {
        if (result == 2) {
          KillRumble(attacker);
        } else {
          HitRumble(attacker);
        }
      }
      if (!(flags & 0x4000) && result == 2 &&
          (attacker->b24c == 0 || attacker->b24c == 1) && Arcade) {
        Arcade_Kill(attacker->b24c, target->b24c);
      }
    }
    if (target->type15b0 == g_unk00936494) {
      FUN_00415d00(&target->position, 7, 1.0f);
    }
  }
  return result;
}

struct Unk440960Flags {
  u32 pad0 : 3;
  u32 explodes : 1; // kills instead of exploding
  u32 pad4 : 3;
  u32 crushes : 1;
};

static __forceinline void ClampCollisionSpeed(GameObject_s *o) {
  f32 maximum_velocity = o->p54->p24->run_speed * 1.25;
  if (maximum_velocity < 1.0f) {
    maximum_velocity = 1.0f;
  }
  f32 velocity_squared =
      o->velocity.x * o->velocity.x + o->velocity.z * o->velocity.z;
  f32 maximum_squared = maximum_velocity * maximum_velocity;
  if (velocity_squared > maximum_squared) {
    f32 scale = maximum_velocity / NuFsqrt(velocity_squared);
    o->velocity.x *= scale;
    o->velocity.z *= scale;
  }
}

// from saga-pc legogame/game_obj.cpp
// FUNCTION: LEGOBATMAN 0x00440960
i32 Collide2Objects(APIOBJECT_s *first_api, APIOBJECT_s *second_api) {
  GameObject_s *first = (GameObject_s *)first_api;
  APIOBJECT_s *second_api_local = second_api;
  GameObject_s *second = (GameObject_s *)second_api_local;
  f32 first_vertical_velocity = first->velocity.y;
  f32 second_vertical_velocity = second->velocity.y;
  GameObject_s *a = first->objptr;
  GameObject_s *b = second->objptr;
  i32 result = Move_CanGrabPair((MvPair *)a, (MvPair *)b);
  if (result != 0) {
    result = (b->collide_mask & a->collide_with) ||
                     (b->collide_with & a->collide_mask)
                 ? 1
                 : 2;
    first->collide_with |= second->collide_mask;
    second->collide_with |= first->collide_mask;
    return result;
  }
  result = FUN_00597080(first_api, second_api_local);
  if (result == 2) {
    i32 flags = 1;
    if (WORLD == 0 || WORLD->area == 0 || (WORLD->area->flags & 4) == 0) {
      Unk440960Flags info = *(Unk440960Flags *)&a->p54->p24->flags144;
      if ((info.crushes && info.explodes && !(b->flags1fc & 0x80)) ||
          (info.crushes && !info.explodes && !(b->flags140c & 0x80000000))) {
        if (a->type15b0 == g_unk009364f4) {
          flags |= 0x20;
        }
        if (info.explodes) {
          KillGameObject(a, 2, 1);
        } else {
          FUN_00415d00(&a->position, flags, 1.0f);
        }
        if (b->type15b0 == g_unk009364a0 && b->b9db == g_unk0096058c) {
          ObjHitObj(0, b, -1, 1, 0, 0);
        }
      }
      info = *(Unk440960Flags *)&b->p54->p24->flags144;
      if ((info.crushes && info.explodes && !(a->flags1fc & 0x80)) ||
          (info.crushes && !info.explodes && !(a->flags140c & 0x80000000))) {
        if (b->type15b0 == g_unk009364f4) {
          flags |= 0x20;
        }
        if (info.explodes) {
          KillGameObject(b, 2, 1);
        } else {
          FUN_00415d00(&b->position, flags, 1.0f);
        }
        if (a->type15b0 == g_unk009364a0 && a->b9db == g_unk0096058c) {
          ObjHitObj(0, a, -1, 1, 0, 0);
        }
      }
    }
    if (a->type15b0 == g_unk00936408) {
      DETONATOR_s *detonator = Detonator_FindCharacterDetonator(a);
      if (detonator != 0 && *(GameObject_s **)((char *)detonator + 0x24) != b) {
        KillGameObject(a, 2, 0);
      }
    }
    if (b->type15b0 == g_unk00936408) {
      DETONATOR_s *detonator = Detonator_FindCharacterDetonator(b);
      if (detonator != 0 && *(GameObject_s **)((char *)detonator + 0x24) != a) {
        KillGameObject(b, 2, 0);
      }
    }
    if (g_unk00aca574 == 0) {
      if ((a->p54->p24->flags13c & 0x1000) &&
          ((b->p54->p24->flags14c & 0x10) ||
           first->horizontal_velocity_magnitude >
               a->p54->p24->run_speed * 0.5) &&
          FUN_00631670((Unk631670Obj *)a, (Unk631670Obj *)b)) {
      } else if ((b->p54->p24->flags13c & 0x1000) &&
                 ((a->p54->p24->flags14c & 0x10) ||
                  second->horizontal_velocity_magnitude >
                      b->p54->p24->run_speed * 0.5) &&
                 FUN_00631670((Unk631670Obj *)b, (Unk631670Obj *)a)) {
      } else if (second_vertical_velocity < 0.0f &&
                 (a->p54->p24->flags13c & 0x40) && a->platform_id == -1) {
        first->velocity.y =
            first->velocity.y + (second_vertical_velocity * 0.5);
      } else if (first_vertical_velocity < 0.0f &&
                 (b->p54->p24->flags13c & 0x40) && b->platform_id == -1) {
        second->velocity.y += first_vertical_velocity * 0.5;
      }
    }
  }
  ClampCollisionSpeed(first);
  ClampCollisionSpeed(second);
  return result;
}

// CollideGameObjects: the techno (context 0x46) as this function reads it.
struct Unk440fd0Target {
  u8 pad0[0x1c];
  u8 b1c; // 0x1c
  u8 b1d; // 0x1d
  u8 b1e; // 0x1e
  u8 pad1f[0x54 - 0x1f];
  GameObject_s *user; // 0x54
  u8 pad58[0xe8 - 0x58];
  u8 be8; // 0xe8
};

struct Unk440fd0Data {
  u8 pad0[0xbc];
  f32 hover_height; // 0xbc
  u8 padc0[0x13c - 0xc0];
  u32 flags13c; // 0x13c
  u8 pad140[0x14c - 0x140];
  u32 flags14c; // 0x14c
  u8 pad150[0x222 - 0x150];
  i8 platform_locator; // 0x222
};

struct Unk440fd0CharacterData {
  u8 pad0[0x24];
  Unk440fd0Data *game_character; // 0x24
};

// GameObject_s with the fields CollideGameObjects needs.
struct Unk440fd0Obj {
  u8 pad0[0x50];
  Unk_GameObject50 *p50;                  // 0x50
  Unk440fd0CharacterData *character_data; // 0x54
  u8 pad58[0x80 - 0x58];
  nuvec_s collision_position; // 0x80
  u8 pad8c[0x178 - 0x8c];
  nuvec_s collision_min; // 0x178
  nuvec_s collision_max; // 0x184
  u8 pad190[0x1f8 - 0x190];
  u32 flags1f8;             // 0x1f8
  u32 flags1fc;             // 0x1fc
  f32 movement_direction_x; // 0x200
  u8 pad204[4];
  f32 movement_direction_z; // 0x208
  u8 pad20c[0x24a - 0x20c];
  u16 supporting_platform_id; // 0x24a
  i8 player_index;            // 0x24c
  i8 ground_flags;            // 0x24d
  u8 pad24e[0x254 - 0x24e];
  u8 model_draw_result; // 0x254
  u8 pad255[2];
  u8 dead; // 0x257
  u8 pad258;
  u8 object_id; // 0x259
  u8 pad25a[0x268 - 0x25a];
  unsigned __int64 collision_exclusion_bits; // 0x268
  u8 pad270[0x9a8 - 0x270];
  Unk440fd0Obj *force_target; // 0x9a8
  u8 pad9ac[0x9bc - 0x9ac];
  Unk440fd0Target *context_target; // 0x9bc
  u8 pad9c0[0x9d9 - 0x9c0];
  u8 context_phase; // 0x9d9
  u8 pad9da;
  i8 context; // 0x9db
  u8 pad9dc[2];
  i8 special_move; // 0x9de
  u8 pad9df[0xb54 - 0x9df];
  i16 sb54; // 0xb54
  u8 padb56;
  u8 bb57; // 0xb57
  u8 padb58[0x1160 - 0xb58];
  Unk440fd0Obj *coupled_trailer; // 0x1160
  i32 i1164;                     // 0x1164
  u8 pad1168[0x11b8 - 0x1168];
  Unk440fd0Obj *airborne_collision_target; // 0x11b8
  u8 pad11bc[0x1250 - 0x11bc];
  f32 platform_push_timer; // 0x1250
  u8 pad1254[0x130c - 0x1254];
  u32 flags130c; // 0x130c
  u8 pad1310[0x1414 - 0x1310];
  u32 flags1414; // 0x1414
  u32 pad1418 : 24;
  u32 no_object_collision : 1; // 0x1418 bit 24
  u8 pad141c[0x15b8 - 0x141c];
  u16 terrain_platform_id; // 0x15b8
  u8 pad15ba[2];
  i16 platform_id; // 0x15bc
  u8 pad15be[0x15c1 - 0x15be];
  u8 b15c1; // 0x15c1
  u8 pad15c2[0x1648 - 0x15c2];
};

extern CHARCONTEXTINFO *CInfo;
extern i32 HIGHGAMEOBJECT;
extern GameObject_s *g_unk00ab364c;
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x00960528
extern i32 g_unk00960528;
float NuVecNorm(f32 *out, f32 *v);
i32 GameObjectNearFloor(GameObject_s *object, f32 height, f32 *distance);
void APIObjectCollisions(i32 count, APIOBJECT_s **objects, nuvec_s *minimums,
                         nuvec_s *maximums,
                         i32 (*collide)(APIOBJECT_s *, APIOBJECT_s *));

// from saga-pc legogame/game_obj.cpp
// STUB: LEGOBATMAN 0x00440fd0
void CollideGameObjects(WORLDINFO_s *world) {
  i32 index;
  i32 player;
  i32 collision_count = 0;
  u32 player_slot_mask = 0;
  u32 hover_mask = 0;
  u32 no_hover_mask = 0;
  u32 player_collision_mask = 0;
  u32 flattened_mask = 0;
  u32 target_mask = 0;
  Unk440fd0Obj *object;
  Unk440fd0Obj *selected_player;
  APIOBJECT_s *collision_objects[64];
  APIOBJECT_s **object_cursor;
  nuvec_s collision_minimums[64];
  nuvec_s collision_maximums[64];
  nuvec_s *minimum_cursor;
  nuvec_s *maximum_cursor;
  nuvec_s direction;
  Unk440fd0Data *data;
  unsigned __int64 bit;
  u32 flags;
  u32 is_player;
  i8 context;
  if (world->i124 != -1 && (world->area->flags & 0x80)) {
    return;
  }
  for (index = 0, object = (Unk440fd0Obj *)g_unk00ab364c;
       index < HIGHGAMEOBJECT; ++index, ++object) {
    flags = object->flags1fc;
    if (!(flags & 1)) {
      continue;
    }
    bit = (unsigned __int64)1 << object->object_id;
    if (object->player_index != -1) {
      player_slot_mask |= bit;
    }
    if (object->character_data->game_character->hover_height > 0.0f) {
      hover_mask |= bit;
    } else {
      no_hover_mask |= bit;
    }
    data = object->character_data->game_character;
    is_player = (flags >> 7) & 1;
    if ((is_player || (object->flags1414 & 0x200000)) &&
        !(data->flags13c & 0x40)) {
      player_collision_mask |= bit;
    }
    if (object->context == 0x3d && !is_player) {
      flattened_mask |= bit;
    }
    if (object->context == 0x46 && object->context_target != 0 &&
        (object->context_target->b1e & 4)) {
      target_mask |= bit;
    }
  }
  object_cursor = collision_objects;
  minimum_cursor = collision_minimums;
  maximum_cursor = collision_maximums;
  for (index = 0, object = (Unk440fd0Obj *)g_unk00ab364c;
       index < HIGHGAMEOBJECT; ++index, ++object) {
    object->flags1f8 &= ~0x100000;
    if (!(object->flags1fc & 1) || !(object->flags1fc & 0x1000) ||
        object->dead != 0 || object->model_draw_result == 0 ||
        object->b15c1 < 2) {
      continue;
    }
    context = object->context;
    if ((CInfo[context].flags & 0x8000) || context == 0x3b || context == 0x3c ||
        context == 0xf || context == 0x68 || context == 0x39) {
      continue;
    }
    if (context == g_unk0096052c && object->special_move != -1) {
      continue;
    }
    if (context == 0x1f && object->context_phase == 1) {
      continue;
    }
    data = object->character_data->game_character;
    if ((data->flags13c & 0x8000) || object->no_object_collision ||
        (data->flags14c & 0x8000000) || (object->flags130c & 0x20) ||
        (context == 0x47 && (object->context_target->be8 & 1))) {
      continue;
    }
    if (object->i1164 == 2 && object->coupled_trailer != 0) {
      continue;
    }
    *minimum_cursor++ = object->collision_min;
    *maximum_cursor++ = object->collision_max;
    *object_cursor++ = (APIOBJECT_s *)object;
    ++collision_count;
    object->collision_exclusion_bits = 0;
    data = object->character_data->game_character;
    if (data->flags13c & 0x1000) {
      object->collision_exclusion_bits = flattened_mask;
    }
    if (object->platform_id != -1) {
      i8 locator = object->character_data->game_character->platform_locator;
      if (locator == -1 || object->p50->locator_present[locator] == 0) {
        object->collision_exclusion_bits |= player_collision_mask;
        for (player = 0; player < 8; ++player) {
          selected_player = (Unk440fd0Obj *)Player[player];
          if (selected_player == 0 || !(selected_player->flags1fc & 1) ||
              !(selected_player->flags1fc & 0x1000) ||
              object == selected_player || (object->flags1fc & 2) ||
              !(selected_player->platform_push_timer > 0.0f) ||
              selected_player->supporting_platform_id !=
                  (u16)object->platform_id ||
              (selected_player->terrain_platform_id ==
                   (u16)object->platform_id &&
               (selected_player->ground_flags != 0 ||
                GameObjectNearFloor((GameObject_s *)selected_player, 3.0f, 0) !=
                    0))) {
            continue;
          }
          direction.x = object->collision_position.x -
                        selected_player->collision_position.x;
          direction.y = 0.0f;
          direction.z = object->collision_position.z -
                        selected_player->collision_position.z;
          NuVecNorm(&direction.x, &direction.x);
          object->movement_direction_x = direction.x;
          object->movement_direction_z = direction.z;
        }
      }
    }
    if (object->context == 0 && object->airborne_collision_target != 0) {
      object->collision_exclusion_bits |=
          (unsigned __int64)1 << object->airborne_collision_target->object_id;
    }
    if (object->context == 0x46 && object->context_target != 0) {
      if (object->context_target->b1e & 4) {
        object->collision_exclusion_bits |= target_mask;
      } else if (object->context_target->b1c != 0 &&
                 object->context_target->user != 0 &&
                 object->context_target->b1d == 0) {
        object->collision_exclusion_bits |=
            object->context_target->user->collide_mask;
      }
    }
    if (object->sb54 != -1 && object->bb57 != 0) {
      object->collision_exclusion_bits = (unsigned __int64)-1;
    }
    if (object->context == g_unk00960528 && object->special_move != -1 &&
        object->force_target != 0) {
      object->collision_exclusion_bits |= (unsigned __int64)1
                                          << object->force_target->object_id;
    }
    if (g_unk00aca574 != 0) {
      if (object->player_index != -1) {
        if (object->character_data->game_character->hover_height != 0.0f) {
          object->collision_exclusion_bits |= hover_mask;
        } else {
          object->collision_exclusion_bits |= ~player_slot_mask & hover_mask;
        }
      } else {
        if (object->character_data->game_character->hover_height != 0.0f) {
          object->collision_exclusion_bits |=
              (hover_mask & player_slot_mask) | no_hover_mask;
        } else {
          object->collision_exclusion_bits |= ~player_slot_mask & hover_mask;
        }
      }
    }
    if (object->context == 0x26 &&
        !(object->character_data->game_character->flags13c & 0x1000)) {
      object->flags1f8 |= 0x100000;
    }
  }
  APIObjectCollisions(collision_count, collision_objects, collision_minimums,
                      collision_maximums, Collide2Objects);
}

struct GAMEMESSAGE_s;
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
  void (*end_fn)(GAMEMESSAGE_s *); // 0x38
  u32 pad3c[4];
  i8 player; // 0x4c
  u8 b4d;
  u8 b4e;
  u8 b4f;
} ADDGAMEMSG;

// UpdateGameObjects: the game object and character config as this function
// reads them.
struct UgoObj;
struct UgoCfg {
  u8 pad0[0x13c - 0x0];
  u32 flags13c; // 0x13c
  u8 pad1[0x14c - 0x140];
  union {
    u32 flags14c;
    struct {
      u32 : 25;
      u32 b14c_25 : 1;
    };
  }; // 0x14c
  u8 pad2[0x180 - 0x150];
  f32 update_distance[4]; // 0x180
  u8 update_interval[4];  // 0x190
  u8 pad3[0x21a - 0x194];
  i8 ride_locator; // 0x21a
  u8 pad4[0x22b - 0x21b];
  u8 variant; // 0x22b
  u8 pad5[0x237 - 0x22c];
  u8 b237; // 0x237
};
struct UgoCharData {
  u8 pad0[0x4 - 0x0];
  u32 model_flags; // 0x4
  u8 pad1[0x24 - 0x8];
  UgoCfg *cfg; // 0x24
  u8 pad2[0x3c - 0x28];
  f32 model_scale; // 0x3c
  u8 pad3[0x4c - 0x40];
};
struct UgoGroup {
  u8 pad0[0x50 - 0x0];
  u8 flags; // 0x50
  u8 pad1[0x54 - 0x51];
};
struct UgoSock {
  u8 pad0[0x1 - 0x0];
  i8 index;    // 0x1
  i16 segment; // 0x2
  u8 pad1[0x38 - 0x4];
};
struct UgoLocator {
  u8 pad0[0x30 - 0x0];
  nuvec_s pos; // 0x30
  u8 pad1[0x40 - 0x3c];
};
struct UgoObj {
  u8 pad0[0x50 - 0x0];
  char *p50;       // 0x50
  UgoCharData *cd; // 0x54
  u8 pad1[0x5c - 0x58];
  nuvec_s position; // 0x5c
  nuvec_s velocity; // 0x68
  u8 pad2[0x80 - 0x74];
  nuvec_s v80; // 0x80
  nuvec_s v8c; // 0x8c
  u8 pad3[0xa8 - 0x98];
  f32 scale; // 0xa8
  u8 pad4[0x190 - 0xac];
  nuvec_s upper_position; // 0x190
  u8 pad5[0x1dc - 0x19c];
  f32 radius; // 0x1dc
  f32 height; // 0x1e0
  u8 pad6[0x1f8 - 0x1e4];
  u32 : 10;
  u32 b1f8_10 : 1; // 0x1f8
  u32 : 7;
  u32 b1f8_18 : 1;
  u32 : 0;
  u32 b1fc_0 : 1; // 0x1fc
  u32 : 1;
  u32 b1fc_2 : 1;
  u32 : 4;
  u32 b1fc_7 : 1;
  u32 : 4;
  u32 b1fc_12 : 1;
  u32 : 1;
  u32 jumping : 1;
  u32 : 0;
  u8 pad7[0x24a - 0x200];
  i16 platform;    // 0x24a
  i8 player_index; // 0x24c
  i8 b24d;         // 0x24d
  u8 pad8[0x254 - 0x24e];
  u8 drawn; // 0x254
  u8 pad9[0x257 - 0x255];
  u8 dead; // 0x257
  u8 pad10[0x259 - 0x258];
  u8 index; // 0x259
  u8 pad11[0x3d4 - 0x25a];
  UgoGroup *group; // 0x3d4
  u8 pad12[0x870 - 0x3d8];
  UgoSock sock; // 0x870
  u8 pad13[0x9d9 - 0x8a8];
  u8 b9d9; // 0x9d9
  u8 pad14[0x9db - 0x9da];
  i8 context; // 0x9db
  u8 pad15[0x9e8 - 0x9dc];
  f32 f9e8; // 0x9e8
  u8 pad16[0x9ed - 0x9ec];
  u8 b9ed; // 0x9ed
  u8 pad17[0x9f4 - 0x9ee];
  u8 sock_angles[4]; // 0x9f4
  u8 pad18[0xb88 - 0x9f8];
  struct COINPACKET_s *coin_packet; // 0xb88
  u8 pad19[0xb98 - 0xb8c];
  UgoLocator locator[21]; // 0xb98
  u8 pad20[0x10f0 - 0x10d8];
  nuvec_s screen_position; // 0x10f0
  u8 pad21[0x112c - 0x10fc];
  char *pad112c;          // 0x112c
  UgoSock *previous_sock; // 0x1130
  u8 pad22[0x1158 - 0x1134];
  void *p1158; // 0x1158
  u8 pad23[0x11d0 - 0x115c];
  f32 f11d0; // 0x11d0
  u8 pad24[0x11f4 - 0x11d4];
  f32 f11f4; // 0x11f4
  f32 f11f8; // 0x11f8
  f32 f11fc; // 0x11fc
  f32 f1200; // 0x1200
  u8 pad25[0x120c - 0x1204];
  f32 f120c; // 0x120c
  u8 pad26[0x1260 - 0x1210];
  f32 arrow_blend; // 0x1260
  u8 pad27[0x1278 - 0x1264];
  f32 f1278; // 0x1278
  u8 pad28[0x1284 - 0x127c];
  f32 f1284;              // 0x1284
  f32 f1288;              // 0x1288
  nuvec_s reset_velocity; // 0x128c
  u8 pad29[0x130a - 0x1298];
  u16 looping_sfx; // 0x130a
  union {
    u32 flags130c;
    struct {
      u32 : 5;
      u32 b130c_5 : 1;
    };
  }; // 0x130c
  u32 : 1;
  u32 b1310_1 : 1; // 0x1310
  u32 : 0;
  u8 pad30[0x133c - 0x1314];
  f32 f133c; // 0x133c
  u8 pad31[0x137c - 0x1340];
  void *movement_spline; // 0x137c
  u8 pad32[0x13c4 - 0x1380];
  void *p13c4; // 0x13c4
  u8 pad33[0x13e4 - 0x13c8];
  f32 f13e4; // 0x13e4
  u8 pad34[0x140c - 0x13e8];
  u32 b140c_0 : 5; // 0x140c
  u32 : 13;
  u32 b140c_18 : 1;
  u32 : 7;
  u32 b140c_26 : 1;
  u32 b140c_27 : 1;
  u32 : 3;
  u32 b140c_31 : 1;
  u8 pad35[0x1414 - 0x1410];
  union {
    u32 flags1414;
    struct {
      u32 : 5;
      u32 b1414_5 : 1;
      u32 b1414_6 : 1;
      u32 b1414_7 : 1;
      u32 b1414_8 : 1;
      u32 : 2;
      u32 b1414_11 : 1;
      u32 : 18;
      u32 b1414_30 : 1;
    };
  }; // 0x1414
  u32 : 16;
  u32 b1418_16 : 1; // 0x1418
  u8 pad36[0x152c - 0x141c];
  f32 collision_scale; // 0x152c
  u8 pad37[0x1534 - 0x1530];
  f32 f1534; // 0x1534
  u8 pad38[0x153c - 0x1538];
  f32 death_timer; // 0x153c
  f32 death_delay; // 0x1540
  u8 pad39[0x154c - 0x1544];
  f32 flicker_time; // 0x154c
  u8 pad40[0x1560 - 0x1550];
  f32 scale_override; // 0x1560
  u8 pad41[0x15b0 - 0x1564];
  i16 type15b0; // 0x15b0
  u8 pad42[0x15b6 - 0x15b2];
  i16 room; // 0x15b6
  u8 pad43[0x15c1 - 0x15b8];
  u8 b15c1; // 0x15c1
  u8 pad44[0x15f4 - 0x15c2];
  void (*move_fn)(UgoObj *object); // 0x15f4
  u8 pad45[0x1604 - 0x15f8];
  f32 ai_elapsed;         // 0x1604
  nuvec_s saved_position; // 0x1608
  f32 ai_vvel;            // 0x1614
  u8 pad46[0x1628 - 0x1618];
  u8 *trigger_set; // 0x1628
  u8 pad47[0x1648 - 0x162c];
};
// GLOBAL: LEGOBATMAN 0x009ce749
extern i8 g_unk009ce749;
// GLOBAL: LEGOBATMAN 0x009ce74a
extern i8 g_unk009ce74a;
// GLOBAL: LEGOBATMAN 0x00ab3708
extern f32 g_unk00ab3708;
// GLOBAL: LEGOBATMAN 0x00ab370c
extern f32 g_unk00ab370c;
// GLOBAL: LEGOBATMAN 0x00acb6b4
extern f32 g_unk00acb6b4[2];
// GLOBAL: LEGOBATMAN 0x0093af74
extern f32 g_unk0093af74;
// GLOBAL: LEGOBATMAN 0x009cf40c
extern i32 g_unk009cf40c;
// GLOBAL: LEGOBATMAN 0x00936e68
extern i8 (*g_unk00936e68)[4];
extern i32 g_9c59d4;
extern char g_937260[];
struct CHEAT_s;
i32 Cheat_IsOn(CHEAT_s *cheat);
u64 Cheats_CheckFlags(u64 flags);
extern f32 g_unk009657e0;
// GLOBAL: LEGOBATMAN 0x009657e4
extern f32 g_unk009657e4;
// GLOBAL: LEGOBATMAN 0x00aca208
extern i32 g_unk00aca208;
extern i32 HIGHGAMEOBJECT;
extern GameObject_s *g_unk00ab364c;
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x0093ae58
extern i32 g_unk0093ae58;
extern CHARCONTEXTINFO *CInfo;
struct GAMECAMERA_s;
extern GAMECAMERA_s *GameCam;
// GLOBAL: LEGOBATMAN 0x009c5b30
extern f32 g_unk009c5b30;
// GLOBAL: LEGOBATMAN 0x009c5b34
extern f32 g_unk009c5b34;
extern i32 g_unk00960574;
extern i32 g_unk00ab0938;
extern i32 FreePlay;
extern i32 g_unk00aca574;
// GLOBAL: LEGOBATMAN 0x009cb0cc
extern f32 g_unk009cb0cc;
// GLOBAL: LEGOBATMAN 0x00942e38
extern f32 g_unk00942e38;
// GLOBAL: LEGOBATMAN 0x00942e3c
extern f32 g_unk00942e3c;
extern nuvec_s plr_lastpos;
extern f32 g_unk00a97d70;
extern i32 g_unk009cca68;
// GLOBAL: LEGOBATMAN 0x00a96003
extern i8 g_unk00a96003;
extern char *g_unk00936e70;
// GLOBAL: LEGOBATMAN 0x00960c98
extern ADDGAMEMSG AddGameMsg_Default;
// GLOBAL: LEGOBATMAN 0x0093ae60
extern f32 g_unk0093ae60;
extern f32 g_unk00a96028;
extern f32 g_unk00a96020;
extern GameObject_s *g_unk009c9f58;
extern GameObject_s *g_unk009c9f5c;
extern f32 g_unk009c9f60;
extern i32 g_unk009c9f64;
extern u8 g_unk00960694[][3];
extern u8 *MissionSys;
extern f32 FRAMETIME;
extern u32 PickupFlickerFrame;

struct RUMBLE_PACKET_RESOURCE;
struct Obj005dfad0;
void RegenerateHearts(Obj005dfad0 *obj);
f32 SeekLinearF(f32 current, f32 target, f32 rate);
void Player_ToggleCharacter(GameObject_s *object, i32 direction, i32 sound);
struct Unk_WorldInfo5220Entry;
Unk_WorldInfo5220Entry *GizmoPickups_Collide(WORLDINFO_s *world,
                                             GameObject_s *object, i32 unused);
struct NUGSCN_s;
i16 NuPortalWhichRoom(NUGSCN_s *scene, nuvec_s *position);
struct Unk4b7950Arg;
struct Unk4d9290;
struct LgoObj;
struct TechnoFlagView;
struct TECHNO_s;
struct SOCKSYS_s;
struct SOCKPOSITION_s;
typedef struct MISSIONSYS_s MISSIONSYS;
typedef struct MISSIONDATA_s MISSIONDATA;
MISSIONDATA *Mission_Active(MISSIONSYS *ms);
void FUN_004b7950(Unk4b7950Arg *self);
void SetPlayer(void);
void FUN_00449ff0(void);
void GameAntinode_Update(void *sys);
TECHNO_s *Technos_FindControllingTechno(GameObject_s *object);
void SetFlicker(GameObject_s *object, f32 duration);
void MovePlayer_NETWORK(GameObject_s *object);
void MovePlayer(GameObject_s *object);
void FUN_0041f150(GameObject_s *object);
void PowerupTimerTick(char *object);
void Jump_AvgPlayerValue(void);
void TerrainPlayer(GameObject_s *object);
void FUN_00424090(char *object);
void FUN_004b8eb0(GameObject_s *object);
void FUN_004cff80(GameObject_s *object);
void FUN_004d9290(Unk4d9290 *object);
void GameObjectOrigin(GameObject_s *object);
void UpdateLastSafePosition(GameObject_s *object);
void ReleaseTakeOver(GameObject_s *object, i32 unk);
i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);
void ScaleGameObject(GameObject_s *object);
void GameObjectDimensions(GameObject_s *object);
u32 Techno_GetFlag25(TechnoFlagView *t);
void AddSurfaceRipples(GameObject_s *object);
void FUN_00439850(char *object);
void NuCameraTransformScreenClip(f32 *screen, f32 *world, i32 count, f32 *mtx);
void FUN_0041eb50(GameObject_s *object);
void Doors_Check(WORLDINFO_s *world, GameObject_s *object);
i32 FUN_004de700(char *object);
void UpdateCoinPacket(COINPACKET_s *packet, i32 active, i32 player_index);
void ResetCoinPacket(COINPACKET_s *packet);
void UpdateRumble(RUMBLE_PACKET_RESOURCE *rumble);
void ComplexSockPosition(SOCKSYS_s *sock_sys, nuvec_s *position, i32 sock,
                         i32 segment, SOCKPOSITION_s *result);
void ComplexSockAngles(u8 *angles);
void LightGameObject(LgoObj *object, void *lights);
void *AddGameMsg(ADDGAMEMSG *message);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void GameAudio_PlaySfxById(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void PlaySfx(char *name, nuvec_s *position);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
void RememberPlayerIDs(i32 a, i32 b, i32 c);
i32 TagCode(GameObject_s *to, GameObject_s *from, i32 a, i32 b, i32 c);
float NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

#define UGO_GAME(object) ((GameObject_s *)(object))

static __forceinline void UgoTickTimers(UgoObj *object) {
  if (object->f11d0 > 0.0f)
    object->f11d0 -= FRAMETIME;
  if (object->f11f4 > 0.0f)
    object->f11f4 -= FRAMETIME;
  if (object->f11f8 > 0.0f)
    object->f11f8 -= FRAMETIME;
  if (object->f11fc > 0.0f)
    object->f11fc -= FRAMETIME;
  if (object->f1200 > 0.0f)
    object->f1200 -= FRAMETIME;
}

static __forceinline void UgoMove(UgoObj *object) {
  if (object->move_fn != 0)
    object->move_fn(object);
  else if (object->movement_spline != 0)
    FUN_0041f150(UGO_GAME(object));
  else
    MovePlayer(UGO_GAME(object));
}

static __forceinline void UgoUpdateRoom(WORLDINFO_s *world, UgoObj *object) {
  if (object->b140c_26 && !object->b1fc_2) {
    object->room = -1;
    if (object->b140c_27 && world->scn140 != 0)
      object->room = NuPortalWhichRoom((NUGSCN_s *)world->scn140, &object->v80);
  }
}

static __forceinline void UgoTerrain(UgoObj *object) {
  TerrainPlayer(UGO_GAME(object));
  object->saved_position = object->position;
  object->ai_vvel =
      NuFdiv(object->position.y - object->v8c.y, object->ai_elapsed);
}

static __forceinline i32 UgoMustDie(UgoObj *object) {
  return g_unk00aca574 == 0 && object->context == g_unk00960574 &&
         (object->cd->model_flags & 0x2000) &&
         !(object->cd->cfg->flags14c & 0x6000);
}

static __forceinline void UgoDie(UgoObj *object) {
  ReleaseTakeOver(UGO_GAME(object), 0);
  FUN_0043de90(UGO_GAME(object), -1, -1, 1, 0.0f, 0, 0, 0.0f);
  KillGameObject(UGO_GAME(object), 2, 0);
}

static __forceinline void UgoScale(UgoObj *object) {
  object->collision_scale =
      object->dead == 1 ? 1.0f - object->death_timer / object->death_delay
                        : 1.0f;
  if (object->scale_override != 1000000000.0f)
    object->collision_scale = object->scale_override;
  object->scale = object->cd->model_scale * object->collision_scale;
  ScaleGameObject(UGO_GAME(object));
  GameObjectDimensions(UGO_GAME(object));
}

static __forceinline i32 UgoInPhase(UgoObj *object, i32 context) {
  return object->context == context && object->b9d9 == 1;
}

static __forceinline i32 UgoCanCollect(UgoObj *object) {
  return object->context != 0x2b && !UgoInPhase(object, 0xf) &&
         !UgoInPhase(object, 0x68);
}

static __forceinline void UgoEndUpdate(UgoObj *object) {
  if (object->b15c1 < 0xff)
    object->b15c1++;
  NuCameraTransformScreenClip((f32 *)&object->screen_position,
                              (f32 *)&object->v80, 1, 0);
  FUN_0043d6a0((Unk43d6a0Obj *)object);
}

static __forceinline void UgoRidePosition(UgoObj *object, nuvec_s *position) {
  i32 locator = object->cd->cfg->ride_locator;
  if (locator != -1 && *(i32 *)(object->p50 + 0x14 + locator * 4) != 0)
    *position = object->locator[locator].pos;
  else
    *position = object->upper_position;
}

// FUNCTION: LEGOBATMAN 0x00441740
void UpdateGameObjects(WORLDINFO_s *world) {
  nuvec_s position;
  nuvec_s delta;
  ADDGAMEMSG message;
  char text[128];
  UgoObj *object;
  f32 frame_time;
  i32 i;
  i32 first = 0;
  i32 second = 0;

  for (i = 0; i < 8; i++) {
    if (Player[i] != 0 &&
        (((UgoObj *)Player[i])->cd->cfg->flags13c & 0x1000000)) {
      if (((UgoObj *)Player[i])->cd->cfg->b237 == g_unk009ce749)
        first = 1;
      else if (((UgoObj *)Player[i])->cd->cfg->b237 == g_unk009ce74a)
        second = 1;
      break;
    }
  }
  if (first) {
    if (g_unk00ab3708 < 1.0f) {
      g_unk00ab3708 += FRAMETIME;
      if (g_unk00ab3708 > 1.0f)
        g_unk00ab3708 = 1.0f;
    }
  } else if (g_unk00ab3708 > 0.0f) {
    g_unk00ab3708 -= FRAMETIME;
    if (g_unk00ab3708 < 0.0f)
      g_unk00ab3708 = 0.0f;
  }
  if (second) {
    if (g_unk00ab370c < 1.0f) {
      g_unk00ab370c += FRAMETIME;
      if (g_unk00ab370c > 1.0f)
        g_unk00ab370c = 1.0f;
    }
  } else if (g_unk00ab370c > 0.0f) {
    g_unk00ab370c -= FRAMETIME;
    if (g_unk00ab370c < 0.0f)
      g_unk00ab370c = 0.0f;
  }
  g_unk00acb6b4[0] = g_unk00acb6b4[1] = 0.0f;

  SetPlayer();
  g_unk0093af74 = 1.0f;
  g_unk009cf40c = 0;
  if (Cheat_IsOn((CHEAT_s *)g_937260)) {
    i32 setting = g_unk00936e68[g_9c59d4][3];
    if (setting == 1)
      g_unk0093af74 *= 0.5;
    else if (setting == -1)
      g_unk0093af74 *= 2.0;
  }
  g_unk009657e0 = SeekLinearF(g_unk009657e0,
                              (f32)(qrand() * (1.0f / 65535.0f) * 0.5 + 0.75),
                              (f32)(FRAMETIME * 2.0));
  if (g_unk009657e0 == g_unk009657e4)
    g_unk009657e4 = (f32)(qrand() * (1.0f / 65535.0f) * 0.5 + 0.75);
  g_unk00aca208 = 0;

  object = (UgoObj *)g_unk00ab364c;
  for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
    if (!object->b1fc_0 || !object->b1fc_12)
      continue;
    if (object->b1414_6 != 0)
      object->ai_elapsed = 0.0f;
    object->ai_elapsed += FRAMETIME;
    u32 interval = 1;
    if (g_unk0093ae58 != 0 && object->b1f8_10) {
      if (object->b140c_31 || object->b1414_8 ||
          (CInfo[object->context].flags & 0x200) || object->platform != -1) {
        interval = 1;
      } else if (object->p1158 != 0 && object->context == 0x3b) {
        interval = 1;
      } else if (Technos_FindControllingTechno(UGO_GAME(object)) != 0) {
        interval = 1;
      } else if (object->trigger_set != 0 && (object->trigger_set[0x250] & 2)) {
        interval = 1;
      } else if (object->group != 0 && (object->group->flags & 8)) {
        interval = 1;
      } else if (world->p2ad8[object->room] == 0 || object->drawn == 0) {
        interval = 10;
      } else if (object->b24d == 0) {
        interval = 1;
      } else {
        f32 distance = NuVecDistSqr(&object->v80,
                                    (nuvec_s *)((u8 *)GameCam + 0x11c), &delta);
        for (i32 tier = 0; tier < 4; ++tier) {
          if (object->cd->cfg->update_interval[tier] == 0)
            break;
          if (object->cd->cfg->update_distance[tier] *
                  object->cd->cfg->update_distance[tier] <
              distance) {
            interval = object->cd->cfg->update_interval[tier];
            break;
          }
        }
      }
    }
    if (interval == 1)
      object->b1414_7 = 1;
    else
      object->b1414_7 = 0;
    if ((object->index + PickupFlickerFrame) % interval == 0) {
      object->b1414_6 = 1;
      if (object->b1f8_10 && !object->b1f8_18)
        object->position = object->saved_position;
    } else {
      object->b1414_6 = 0;
    }
  }

  GameAntinode_Update(*(void **)((u8 *)world + 0x5280));
  FUN_00449ff0();

  object = (UgoObj *)g_unk00ab364c;
  for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
    if (!object->b1fc_0 || !object->b1fc_12 || !object->b1f8_10)
      continue;
    object->jumping = object->context == 0;
    object->flicker_time -= FRAMETIME;
    if (object->flicker_time < -1.0f)
      SetFlicker(UGO_GAME(object), 0.0f);
    UgoTickTimers(object);
    object->f133c = 1.0f;
    if (object->b1f8_18) {
      MovePlayer_NETWORK(UGO_GAME(object));
    } else if (object->b1414_6 != 0) {
      frame_time = FRAMETIME;
      FRAMETIME = object->ai_elapsed;
      object->b130c_5 = 0;
      if (object->f1534 > 0.0f)
        object->f1534 -= FRAMETIME;
      object->f1278 = 0.0f;
      UgoMove(object);
      UgoUpdateRoom(world, object);
      FRAMETIME = frame_time;
    }
    if (object->cd->cfg->variant == 5) {
      if (object->drawn != 0) {
        if (!object->b1414_11 && g_unk009c5b30 <= 0.0f) {
          PlaySfx("veh_tie_by", &object->v80);
          g_unk009c5b30 = (f32)(qrand() * (1.0f / 65535.0f) * 0.5 + 0.5);
        }
      } else if (object->b1414_11 && g_unk009c5b34 <= 0.0f) {
        PlaySfx("veh_tie_by", &object->v80);
        g_unk009c5b34 = (f32)(qrand() * (1.0f / 65535.0f) * 0.5 + 0.5);
      }
    }
    if ((i16)object->looping_sfx >= 0)
      GameAudio_PlaySfxById((i16)object->looping_sfx, &object->v80, 0, 0);
  }

  for (i = 0; i < 8; i++) {
    object = (UgoObj *)Player[i];
    if (object == 0 || !object->b1fc_0 || !object->b1fc_12)
      continue;
    object->b130c_5 =
        g_unk00aca574 != 0 && g_unk00ab0938 != 0 &&
        (object->player_index == 0 || object->player_index == 1) &&
        !object->b1fc_7;
    if (object->f120c > 0.0f)
      object->f120c -= FRAMETIME;
    if (object->f9e8 > 0.0f)
      object->f9e8 -= FRAMETIME;
    if (object->f1534 > 0.0f)
      object->f1534 -= FRAMETIME;
    PowerupTimerTick((char *)object);
    if (object->b1fc_7 && (object->f1278 > 0.0f || Cheats_CheckFlags(0x1000) ||
                           object->cd->cfg->b14c_25))
      RegenerateHearts((Obj005dfad0 *)object);
    object->b1414_30 = 0;
    if (object->f133c < 1.0f)
      object->f133c = SeekLinearF(object->f133c, 1.0f, FRAMETIME);
    f32 decay = 1.0f;
    if (object->flicker_time > 0.0f && object->b1fc_7 &&
        Cheat_IsOn((CHEAT_s *)g_937260)) {
      i32 setting = g_unk00936e68[g_9c59d4][2];
      if (setting == 1)
        decay = 2.0f;
      else if (setting == -1)
        decay = 0.5f;
    }
    object->flicker_time -= FRAMETIME * decay;
    if (object->flicker_time < -1.0f)
      SetFlicker(UGO_GAME(object), 0.0f);
    UgoTickTimers(object);
    object->jumping = object->context == 0;
    if (object->b1f8_18) {
      MovePlayer_NETWORK(UGO_GAME(object));
    } else {
      if (object->b1fc_7) {
        if (*(i32 *)object->pad112c != 0) {
          UpdateRumble((RUMBLE_PACKET_RESOURCE *)(object->pad112c + 0x40));
          Player_ToggleCharacter(UGO_GAME(object), 0, 1);
        }
      } else if (FreePlay != 0) {
        Player_ToggleCharacter(UGO_GAME(object), 0, 0);
      }
      UgoMove(object);
    }
    UgoUpdateRoom(world, object);
  }
  g_unk009cb0cc = -1000.0f;
  Jump_AvgPlayerValue();

  object = (UgoObj *)g_unk00ab364c;
  for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
    if (object->b1fc_0 && object->b1fc_12 && object->b1f8_10) {
      if (!object->b1418_16) {
        if (object->b1414_6 != 0) {
          frame_time = FRAMETIME;
          FRAMETIME = object->ai_elapsed;
          UgoTerrain(object);
          FRAMETIME = frame_time;
        } else {
          FUN_004b8eb0(UGO_GAME(object));
          FUN_004cff80(UGO_GAME(object));
          FUN_004d9290((Unk4d9290 *)object);
          if (!object->b1f8_18) {
            object->position.x += object->velocity.x * FRAMETIME;
            object->position.y += object->ai_vvel * FRAMETIME;
            object->position.z += object->velocity.z * FRAMETIME;
          } else {
            GameObjectOrigin(UGO_GAME(object));
          }
        }
      }
      FUN_00424090((char *)object);
      object->p13c4 = 0;
      if (world->sock_sys != 0 && object->b140c_18) {
        ComplexSockPosition((SOCKSYS_s *)world->sock_sys, &object->position,
                            object->sock.index, object->sock.segment,
                            (SOCKPOSITION_s *)&object->sock);
        ComplexSockAngles(object->sock_angles);
      } else {
        object->sock.segment = -1;
        object->sock.index = -1;
      }
      if (UgoMustDie(object))
        object->b1414_5 = 1;
      UpdateLastSafePosition(UGO_GAME(object));
      if (UgoMustDie(object))
        UgoDie(object);
      UgoScale(object);
      if (object->dead == 0 && UgoCanCollect(object) &&
          Techno_GetFlag25((TechnoFlagView *)object))
        GizmoPickups_Collide(world, UGO_GAME(object), 1);
      AddSurfaceRipples(UGO_GAME(object));
      UgoEndUpdate(object);
    }
    object->b140c_0 = 0;
    if (object->f13e4 > 0.0f)
      object->f13e4 -= FRAMETIME;
  }

  g_unk00942e38 = 0.0f;
  for (i = 0; i < 8; i++) {
    object = (UgoObj *)Player[i];
    if (object == 0 || !object->b1fc_0 || !object->b1fc_12)
      continue;
    if (g_unk00aca574 != 0 || (object->cd->model_flags & 0x2000)) {
      object->reset_velocity = object->velocity;
      object->f1284 =
          NuFsqrt(object->reset_velocity.x * object->reset_velocity.x +
                  object->reset_velocity.y * object->reset_velocity.y +
                  object->reset_velocity.z * object->reset_velocity.z);
    }
    if (!object->b1418_16)
      UgoTerrain(object);
    FUN_00424090((char *)object);
    object->p13c4 = 0;
    if (g_unk00aca574 != 0 || (object->cd->model_flags & 0x2000))
      object->f1288 = NuFsqrt(object->velocity.x * object->velocity.x +
                              object->velocity.y * object->velocity.y +
                              object->velocity.z * object->velocity.z);
    if (object->previous_sock != 0)
      *object->previous_sock = object->sock;
    if (world->sock_sys != 0 && (object->b1fc_7 || g_unk00aca574 != 0)) {
      ComplexSockPosition((SOCKSYS_s *)world->sock_sys, &object->position,
                          object->sock.index, object->sock.segment,
                          (SOCKPOSITION_s *)&object->sock);
      ComplexSockAngles(object->sock_angles);
    } else {
      object->sock.segment = -1;
      object->sock.index = -1;
      if (object->previous_sock != 0) {
        object->previous_sock->segment = -1;
        object->previous_sock->index = -1;
      }
    }
    if (object == (UgoObj *)Player[0]) {
      if (object->sock.index != -1)
        g_unk00942e38 = *(f32 *)(*(u8 **)world->sock_sys +
                                 object->sock.index * 0x184 + 0x70);
      g_unk00942e3c = g_unk00942e38;
      if (g_unk009cb0cc != -1000.0f)
        g_unk00942e38 = g_unk009cb0cc;
    }
    if (UgoMustDie(object))
      object->b1414_5 = 1;
    UpdateLastSafePosition(UGO_GAME(object));
    if (UgoMustDie(object))
      UgoDie(object);
    if (object->sock.index != -1) {
      plr_lastpos = object->v8c;
      if (object->previous_sock != 0 && object->previous_sock->index == -1)
        *object->previous_sock = object->sock;
    } else {
      plr_lastpos = object->position;
    }
    FUN_0041eb50(UGO_GAME(object));
    Doors_Check(world, UGO_GAME(object));
    UgoScale(object);
    if (object->b1fc_7 && g_unk00a97d70 == 0.0f && FUN_004de700((char *)object))
      g_unk009cca68 |= 1 << object->player_index;
    UpdateCoinPacket(object->coin_packet, object->b1fc_7, object->player_index);
    if (object->b1fc_7 && object->dead == 0 && UgoCanCollect(object))
      GizmoPickups_Collide(world, UGO_GAME(object), 1);
    else
      ResetCoinPacket(object->coin_packet);
    AddSurfaceRipples(UGO_GAME(object));
    FUN_00439850((char *)object);
    UgoEndUpdate(object);
  }

  i32 start;
  if (g_unk00a96003 == -1)
    start = 0;
  else
    start = g_unk00a96003 * HIGHGAMEOBJECT / 3;
  object = (UgoObj *)g_unk00ab364c;
  for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
    if (world->p2ad8[object->room] == 0 || !object->b1fc_0 || !object->b1fc_12)
      continue;
    f32 target = object->b1310_1 ? 1.0f : 0.0f;
    object->arrow_blend =
        SeekLinearF(object->arrow_blend, target, FRAMETIME + FRAMETIME);
    if (object->drawn == 0)
      continue;
    if (i >= start && i < HIGHGAMEOBJECT)
      LightGameObject((LgoObj *)object, (void *)world->rtl_set);
    if (object->arrow_blend > 0.0f) {
      UgoRidePosition(object, &position);
      f32 arrow_offset = (f32)(object->height * 0.5);
      if (arrow_offset < (f64)0.21f)
        arrow_offset = 0.21f;
      position.y += arrow_offset;
      u8 id = object->index & 7;
      u16 phase_base = (u16)(id << 13);
      arrow_offset = (f32)(object->radius * (f64)0.05f);
      position.x =
          NuSinApprox((u16)(i32)(NuFmod(g_unk00a96020, 1.5f) / 1.5 * 65536.0) +
                      phase_base) *
              arrow_offset +
          position.x;
      position.y = NuSinApprox((u16)(i32)(NuFmod(g_unk00a96020, 1.174f) /
                                          (f64)1.174f * 65536.0) +
                               phase_base) *
                       (arrow_offset * 0.75) +
                   position.y;
      position.z = NuSinApprox((u16)(i32)(NuFmod(g_unk00a96020, 1.259f) /
                                          (f64)1.259f * 65536.0) +
                               phase_base) *
                       arrow_offset +
                   position.z;
      NuStrCpy(text, g_unk00936e70);
      message = AddGameMsg_Default;
      message.scale = g_unk0093ae60;
      message.text = text;
      message.position = &position;
      message.alpha =
          (u8)(i32)((NuSinApprox((u16)(i32)(NuFmod(g_unk00a96028, 0.5f) * 2.0 *
                                            65536.0)) *
                         24.0 +
                     104.0) *
                    object->arrow_blend);
      message.flags = 0x1083;
      message.b4f = 4;
      AddGameMsg(&message);
    }
  }
  CollideGameObjects(world);

  if (g_unk009c9f64 != 0) {
    i32 result = 0;
    UgoObj *to = (UgoObj *)g_unk009c9f58;
    UgoObj *from;
    if (to != 0 && (from = (UgoObj *)g_unk009c9f5c) != 0 && to != from &&
        to->b1fc_0 && to->b1fc_12 && to->dead == 0 && !(to->b9ed & 2) &&
        from->b1fc_0 && from->b1fc_12 && from->dead == 0 && !(from->b9ed & 2)) {
      result = TagCode(UGO_GAME(to), UGO_GAME(from), 0, 0, 1);
      if (result == 1) {
        GameAudio_PlaySfx(0x33, &((UgoObj *)g_unk009c9f58)->v80, 0, 0);
        GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
        RememberPlayerIDs(
            0, Player[0] != 0 ? ((UgoObj *)Player[0])->type15b0 : -1,
            Player[1] != 0 ? ((UgoObj *)Player[1])->type15b0 : -1);
        ((UgoObj *)g_unk009c9f58)->f120c = 2.0f;
        ((UgoObj *)g_unk009c9f5c)->f120c = 2.0f;
      }
    }
    if (result != 2) {
      g_unk009c9f58 = 0;
      g_unk009c9f60 = 0.0f;
      g_unk009c9f5c = 0;
      g_unk009c9f64 = 0;
    }
  } else if (g_unk009c9f60 > 0.0f) {
    g_unk009c9f60 -= FRAMETIME;
    if (g_unk009c9f60 < 0.0f || g_unk009c9f58 == 0 || g_unk009c9f5c == 0 ||
        !((UgoObj *)g_unk009c9f58)->b1fc_0 ||
        !((UgoObj *)g_unk009c9f58)->b1fc_12 ||
        ((UgoObj *)g_unk009c9f58)->dead != 0 ||
        (((UgoObj *)g_unk009c9f58)->b9ed & 2) ||
        !((UgoObj *)g_unk009c9f5c)->b1fc_0 ||
        !((UgoObj *)g_unk009c9f5c)->b1fc_12 ||
        ((UgoObj *)g_unk009c9f5c)->dead != 0 ||
        (((UgoObj *)g_unk009c9f5c)->b9ed & 2)) {
      g_unk009c9f60 = 0.0f;
      g_unk009c9f58 = 0;
      g_unk009c9f5c = 0;
      g_unk009c9f64 = 0;
    }
  }

  i32 show[2];
  show[0] = show[1] = 0;
  if ((g_unk00ab0938 != 0 ||
       (WORLD->area != 0 &&
        ((*(u32 *)((u8 *)WORLD->area + 0x7c) & 4) | 0x100) == 4)) &&
      Player[0] != 0 && ((UgoObj *)Player[0])->b1fc_7 && Player[1] != 0 &&
      ((UgoObj *)Player[1])->b1fc_7) {
    show[0] = show[1] = 1;
  }
  for (i = 0; i < 2; ++i) {
    object = (UgoObj *)Player[i];
    if (object == 0 || show[i] == 0 || object->dead != 0)
      continue;
    if (object->f120c > 0.0f && g_unk00ab0938 == 0)
      continue;
    if (show[i] == 2) {
      UgoRidePosition(object, &position);
      position.y = (f32)(object->height * 0.5 + position.y);
    } else {
      position.x = object->v80.x;
      position.y = (f32)(object->height * 1.5 + object->v80.y);
      position.z = object->v80.z;
    }
    message = AddGameMsg_Default;
    message.scale = 0.666f;
    message.text = g_unk00936e70;
    message.position = &position;
    message.red = g_unk00960694[i][0];
    message.green = g_unk00960694[i][1];
    message.blue = g_unk00960694[i][2];
    u16 phase = (u16)(i32)(NuFmod(g_unk00a96028, 0.5f) * 2.0 * 65536.0);
    message.alpha = (u8)(i32)(NuSinApprox(phase) * 48.0 + 80.0);
    message.flags = 0x83;
    message.b4f = 4;
    AddGameMsg(&message);
  }
  if (MissionSys != 0 && Mission_Active((MISSIONSYS *)MissionSys) != 0 &&
      *(i32 *)(MissionSys + 4) != 0)
    FUN_004b7950((Unk4b7950Arg *)MissionSys);
}

// FUNCTION: LEGOBATMAN 0x00443b90
void Unk_00443b90(void) {}

// FUNCTION: LEGOBATMAN 0x005bbf00
i32 Unk_005bbf00(void) { return 0; }

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005c39c0
static f32 NuVecMagInline(f32 *v);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005c39f0
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x005c3e00
static __declspec(noinline) void NuPrim2DAddCLR(u32 c);
// FUNCTION: LEGOBATMAN 0x005c3e70
static void NuPrim2DAddUVInline(f32 u, f32 v);
// FUNCTION: LEGOBATMAN 0x005c3e90
static void NuPrim2DAddXYZInline(f32 x, f32 y, f32 z);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005bba70
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// The players TU's sin/cos copies (callers 0x5c1d80 and LoseHitPoints; the
// copies sit before SetPlayerIDs, which is in gameapi/gameobjects_unk.cpp).
// FUNCTION: LEGOBATMAN 0x005c11d0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005c1270
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005c3660
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x005c38a0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x005c3920
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);

// Header static (copies at 0x5129a0, 0x5145f0, 0x60fc10, 0x671e10): dst =
// a * b with an affine result (column 3 = 0, 0, 0, 1), through a 16-byte
// aligned temporary.
// FUNCTION: LEGOBATMAN 0x005c3b60
// differs: x87 operand order in some products (the open NuMtxMul puzzle).
static void MtxMulAffineUnk005c3b60(f32 *dst, f32 *a, f32 *b) {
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
  NuMtxCopyInline(dst, t);
}

// Two 16-byte float types with their copy assignment out of line.
struct Unk005c3d20Vec4 {
  f32 x, y, z, w;
  Unk005c3d20Vec4 &operator=(const Unk005c3d20Vec4 &v);
};

// FUNCTION: LEGOBATMAN 0x005c3d20
Unk005c3d20Vec4 &Unk005c3d20Vec4::operator=(const Unk005c3d20Vec4 &v) {
  x = v.x;
  y = v.y;
  z = v.z;
  w = v.w;
  return *this;
}

struct Unk005c3d40Vec4 {
  f32 x, y, z, w;
  Unk005c3d40Vec4 &operator=(const Unk005c3d40Vec4 &v);
};

// FUNCTION: LEGOBATMAN 0x005c3d40
Unk005c3d40Vec4 &Unk005c3d40Vec4::operator=(const Unk005c3d40Vec4 &v) {
  x = v.x;
  y = v.y;
  z = v.z;
  w = v.w;
  return *this;
}

// The NUVEC4 of ref/saga-pc's nuvec4.h, which has the operators.
struct Unk005c3d60Vec4 {
  f32 x, y, z, w;
  Unk005c3d60Vec4 &operator*=(f32 s) {
    x *= s;
    y *= s;
    z *= s;
    return *this;
  }
  Unk005c3d60Vec4 &operator/=(f32 s);
};

// FUNCTION: LEGOBATMAN 0x005c3d60
Unk005c3d60Vec4 &Unk005c3d60Vec4::operator/=(f32 s) {
  return *this *= 1.0f / s;
}

// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

void Player_ClearContext(GameObject_s *obj, i32 a);
void Player_ResetContexts(GameObject_s *obj);
void NewBuzz(nupad_s *pad, f32 duration, i32 mode);

// FUNCTION: LEGOBATMAN 0x0043d430
i32 DeactivatePlayer(GameObject_s *obj, f32 time, GameObject_s *by) {
  f32 saved;
  AISCRIPTPROCESS_s *process;
  if (obj->b9db != 0x17 || obj->f98c < time) {
    saved = obj->f11cc;
    Player_ClearContext(obj, 1);
    if (obj->b9db != 0x3e) {
      Player_ResetContexts(obj);
      obj->f11cc = saved;
      process = (AISCRIPTPROCESS_s *)obj->process290;
      obj->b9db = 0x17;
      if (AIScriptSetBaseScriptStateByName(process, "BeenDeactivated"))
        AIScriptProcess(g_unk00960894->aiSys2bf8, obj, process, process,
                        FRAMETIME);
      if (obj->p50->p0c->p204 && !(obj->p50->p08->p204->flags4 & 2))
        obj->s9d0 = 0x81;
      else if (obj->p50->p0c->p104)
        obj->s9d0 = 0x41;
      else
        obj->s9d0 = obj->s162c;
      obj->f98c = time;
      obj->f998 = 0.0f;
      obj->b9df = 0;
      obj->f988 = 0.0f;
      NewBuzz(obj->p112c->pad0, 0.1f, 0);
      return 1;
    }
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];

typedef struct MISSIONSYS_s MISSIONSYS;
typedef struct MISSIONDATA_s MISSIONDATA;
MISSIONDATA *Mission_Active(MISSIONSYS *ms);

// GLOBAL: LEGOBATMAN 0x00ab0894
extern i32 FreePlay;
// GLOBAL: LEGOBATMAN 0x00ab084c
extern i32 ChallengeMode;
// GLOBAL: LEGOBATMAN 0x00ad1178
extern i32 Arcade;

extern "C" char EdFileReadChar(void);

extern "C" void EdFileRead(void *buf, i32 len);

// Empty debug hooks (0x5bba50 and 0x5bba60 are lone `ret`s); the Mac has
// _NuError and _NuDebugMsg at this spot.
static void NuErrorUnk005bba50(...) {}
static void NuDebugMsgUnk005bba60(...) {}

// from saga legoapi/gizmo/base/gizmo.cpp
// FUNCTION: LEGOBATMAN 0x005bba90
i32 GizmoFileReadName(char *name) {
  i32 name_length = EdFileReadChar();
  if (name_length != 0) {
    EdFileRead(name, name_length);
    return 1;
  }
  return 0;
}

struct GIZMO_s;

// Default_ADDGIZMOTYPE's output callbacks.
// FUNCTION: LEGOBATMAN 0x005bbac0
static i32 DefaultGizmo_GetOutput(GIZMO_s *gizmo, i32 a, i32 b) { return 0; }

// FUNCTION: LEGOBATMAN 0x005bbad0
static char *DefaultGizmo_GetOutputName(GIZMO_s *gizmo, i32 output) {
  return "default";
}

// FUNCTION: LEGOBATMAN 0x005bbae0
static i32 DefaultGizmo_GetNumOutputs(GIZMO_s *gizmo) { return 1; }

// from saga legoapi/gizmo/base/gizmo.cpp
// FUNCTION: LEGOBATMAN 0x005bbaf0
void *GizmoBufferAlloc(variptr_u *buffer, variptr_u *buffer_end, i32 size) {
  void *ptr = NULL;
  if (buffer != NULL && buffer_end != NULL) {
    if (buffer->addr + size < buffer_end->addr) {
      ptr = (void *)((buffer->addr + 15) & ~15);
      buffer->addr = ((buffer->addr + 15) & ~15) + size;
      memset(ptr, 0, size);
    } else {
      NuErrorUnk005bba50();
    }
  } else {
    NuErrorUnk005bba50();
  }
  return ptr;
}

typedef struct GIZMOTYPE_s {
  char name[0x20];   // 0x00
  char prefix[8];    // 0x20
  i16 progress_size; // 0x28
  u16 pad2a;
  GIZMOFNS fns;  // 0x2c
  void **buffer; // 0x9c
} GIZMOTYPE;

typedef struct GIZMOTYPES_s {
  i32 count;        // 0x00
  i32 unk4;         // 0x04
  GIZMOTYPE *types; // 0x08
} GIZMOTYPES;

// GLOBAL: LEGOBATMAN 0x00ab07f4
extern GIZMOTYPES *gizmotypes;

typedef ADDGIZMOTYPE *(*REGISTERGIZMOTYPEFN)(i32 type_id);

// GLOBAL: LEGOBATMAN 0x00960118
ADDGIZMOTYPE Default_ADDGIZMOTYPE = {
    NULL,
    NULL,
    -1,
    {NULL, NULL, NULL, NULL, NULL, NULL, NULL, DefaultGizmo_GetOutput,
     DefaultGizmo_GetOutputName, DefaultGizmo_GetNumOutputs}};

// from saga legoapi/gizmo/base/gizmo.cpp
// FUNCTION: LEGOBATMAN 0x005bbb40
void RegisterGizmoTypes(variptr_u *buffer, variptr_u *buffer_end,
                        REGISTERGIZMOTYPEFN *register_gizmo_type_fns,
                        i32 unknown) {
  i32 ntypes = 0;
  if (gizmotypes != NULL) {
    NuErrorUnk005bba50();
    return;
  }
  if (register_gizmo_type_fns == NULL || *register_gizmo_type_fns == NULL)
    return;
  while (register_gizmo_type_fns[ntypes] != NULL)
    ntypes++;
  if (ntypes == 0)
    return;
  gizmotypes =
      (GIZMOTYPES *)GizmoBufferAlloc(buffer, buffer_end, sizeof(GIZMOTYPES));
  if (gizmotypes == NULL)
    return;
  gizmotypes->unk4 = unknown;
  gizmotypes->types = (GIZMOTYPE *)GizmoBufferAlloc(buffer, buffer_end,
                                                    ntypes * sizeof(GIZMOTYPE));
  if (gizmotypes->types == NULL)
    return;
  gizmotypes->count = ntypes;
  GIZMOTYPE *gizmo = gizmotypes->types;
  for (i32 n = 0; n < gizmotypes->count; n++, gizmo++) {
    ADDGIZMOTYPE *addgizmo = register_gizmo_type_fns[n](n);
    if (*addgizmo->prefix != '\0' && n > 0) {
      for (i32 i = 0; i < n; i++) {
        GIZMOTYPE *other = &gizmotypes->types[i];
        if (other->prefix[0] != '\0' &&
            NuStrICmp(addgizmo->prefix, other->prefix) == 0)
          NuErrorUnk005bba50(addgizmo->name, other->name);
      }
    }
    NuStrCpy(gizmo->name, addgizmo->name);
    NuStrNCpy(gizmo->prefix, addgizmo->prefix, sizeof(gizmo->prefix));
    gizmo->progress_size = addgizmo->progress_size;
    gizmo->fns.get_max_gizmos_fn = addgizmo->fns.get_max_gizmos_fn;
    gizmo->fns.add_gizmos_fn = addgizmo->fns.add_gizmos_fn;
    gizmo->fns.early_update_fn = addgizmo->fns.early_update_fn;
    gizmo->fns.late_update_fn = addgizmo->fns.late_update_fn;
    gizmo->fns.draw_fn = addgizmo->fns.draw_fn;
    gizmo->fns.panel_draw_fn = addgizmo->fns.panel_draw_fn;
    gizmo->fns.get_gizmo_name_fn = addgizmo->fns.get_gizmo_name_fn;
    gizmo->fns.get_output_fn = addgizmo->fns.get_output_fn;
    gizmo->fns.get_output_name_fn = addgizmo->fns.get_output_name_fn;
    gizmo->fns.get_num_outputs_fn = addgizmo->fns.get_num_outputs_fn;
    gizmo->fns.activate_fn = addgizmo->fns.activate_fn;
    gizmo->fns.activate_rev_fn = addgizmo->fns.activate_rev_fn;
    gizmo->fns.set_visibility_fn = addgizmo->fns.set_visibility_fn;
    gizmo->fns.get_visibility_fn = addgizmo->fns.get_visibility_fn;
    gizmo->fns.get_pos_fn = addgizmo->fns.get_pos_fn;
    gizmo->fns.using_special_fn = addgizmo->fns.using_special_fn;
    gizmo->fns.bolt_hit_plat_fn = addgizmo->fns.bolt_hit_plat_fn;
    gizmo->fns.get_best_bolt_target_fn = addgizmo->fns.get_best_bolt_target_fn;
    gizmo->fns.bolt_hit_fn = addgizmo->fns.bolt_hit_fn;
    gizmo->fns.allocate_progress_data_fn =
        addgizmo->fns.allocate_progress_data_fn;
    gizmo->fns.clear_progress_fn = addgizmo->fns.clear_progress_fn;
    gizmo->fns.store_progress_fn = addgizmo->fns.store_progress_fn;
    gizmo->fns.reset_fn = addgizmo->fns.reset_fn;
    gizmo->fns.reserve_buffer_space_fn = addgizmo->fns.reserve_buffer_space_fn;
    gizmo->fns.load_fn = addgizmo->fns.load_fn;
    gizmo->fns.pre_load_fn = addgizmo->fns.pre_load_fn;
    gizmo->fns.post_load_fn = addgizmo->fns.post_load_fn;
    gizmo->fns.add_level_sfx_fn = addgizmo->fns.add_level_sfx_fn;
    if (gizmo->fns.allocate_progress_data_fn != NULL && gizmotypes->unk4 != 0) {
      gizmo->buffer =
          (void **)GizmoBufferAlloc(buffer, buffer_end, gizmotypes->unk4 * 4);
      if (gizmo->buffer != NULL) {
        for (i32 i = 0; i < gizmotypes->unk4; i++)
          gizmo->buffer[i] =
              gizmo->fns.allocate_progress_data_fn(buffer, buffer_end);
      }
    }
  }
}

typedef struct GIZMOSET_s {
  GIZMOTYPE *type; // 0x00
  i32 count;       // 0x04
  i32 max_count;   // 0x08
  GIZMO *gizmos;   // 0x0c
  void *data;      // 0x10
} GIZMOSET;

struct GIZMOSYS_s {
  GIZMOSET *sets;  // 0x00
  char *error_log; // 0x04
  u16 flags;       // 0x08
};

// GLOBAL: LEGOBATMAN 0x00960114
extern i32 gizmoerrorlogsize;

// from saga legoapi/gizmo/base/gizmo_sys.cpp
// FUNCTION: LEGOBATMAN 0x005bbdd0
GIZMOSYS_s *CreateGizmoSys(void *world, variptr_u *buf, variptr_u *buf_end) {
  GIZMOSYS_s *gizmo_sys = NULL;
  if (gizmotypes != NULL) {
    gizmo_sys =
        (GIZMOSYS_s *)GizmoBufferAlloc(buf, buf_end, sizeof(GIZMOSYS_s));
    if (gizmo_sys != NULL) {
      gizmo_sys->sets = (GIZMOSET *)GizmoBufferAlloc(
          buf, buf_end, gizmotypes->count * sizeof(GIZMOSET));
      if (gizmo_sys->sets != NULL) {
        GIZMOTYPE *type = gizmotypes->types;
        GIZMOSET *set = gizmo_sys->sets;
        for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
          set->type = type;
          if (type->fns.get_max_gizmos_fn != NULL)
            set->max_count = type->fns.get_max_gizmos_fn(world);
          if (set->max_count != 0)
            set->gizmos = (GIZMO *)GizmoBufferAlloc(
                buf, buf_end, set->max_count * sizeof(GIZMO));
          if (type->fns.reserve_buffer_space_fn != NULL)
            set->data = type->fns.reserve_buffer_space_fn(world);
        }
      }
      if (gizmoerrorlogsize != 0)
        gizmo_sys->error_log =
            (char *)GizmoBufferAlloc(buf, buf_end, gizmoerrorlogsize);
    }
  }
  return gizmo_sys;
}

// Register-convention statics (sys in edx), only called by LoadGizmoSys.
// FUNCTION: LEGOBATMAN 0x005bbf10
static void GizmoSysUnk005bbf10(GIZMOSYS_s *gizmo_sys, void *world) {
  if (gizmotypes == NULL || gizmo_sys == NULL)
    return;
  GIZMOTYPE *type = gizmotypes->types;
  GIZMOSET *set = gizmo_sys->sets;
  for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
    if (type->fns.pre_load_fn != NULL)
      type->fns.pre_load_fn(world, set->data);
  }
}

// FUNCTION: LEGOBATMAN 0x005bbf70
static void GizmoSysPostLoadUnk005bbf70(GIZMOSYS_s *gizmo_sys, void *world) {
  if (gizmotypes == NULL || gizmo_sys == NULL)
    return;
  GIZMOTYPE *type = gizmotypes->types;
  GIZMOSET *set = gizmo_sys->sets;
  for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
    if (type->fns.post_load_fn != NULL)
      type->fns.post_load_fn(world, set->data);
  }
}

// from saga legoapi/audio/sfx.cpp
// FUNCTION: LEGOBATMAN 0x005bbfd0
void AddLevelSfxGizmoSys(GIZMOSYS_s *gizmo_sys, void *world, i32 *sfx_ids,
                         i32 *sfx_count, i32 max_sfx_count) {
  if (gizmotypes == NULL || gizmo_sys == NULL)
    return;
  GIZMOTYPE *type = gizmotypes->types;
  GIZMOSET *set = gizmo_sys->sets;
  for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
    if (type->fns.add_level_sfx_fn != NULL)
      type->fns.add_level_sfx_fn(world, set->data, sfx_ids, sfx_count,
                                 max_sfx_count);
  }
}

// FUNCTION: LEGOBATMAN 0x005bc040
void GizmoSysClearLevelProgress(void *world, i32 progress_index) {
  if (gizmotypes == NULL)
    return;
  GIZMOTYPE *type = gizmotypes->types;
  for (i32 i = 0; i < gizmotypes->count; i++, type++) {
    if (type->fns.clear_progress_fn != NULL)
      type->fns.clear_progress_fn(world,
                                  type->buffer != NULL && progress_index >= 0 &&
                                          progress_index < gizmotypes->unk4
                                      ? type->buffer[progress_index]
                                      : NULL);
  }
}

// from saga legoapi/gizmo/base/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x005bc0a0
void GizmoSysStoreProgress(GIZMOSYS_s *gizmo_sys, void *world,
                           i32 progress_index) {
  GizmoSysClearLevelProgress(world, progress_index);
  if (gizmotypes == NULL || gizmo_sys == NULL)
    return;
  GIZMOTYPE *type = gizmotypes->types;
  GIZMOSET *set = gizmo_sys->sets;
  for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
    if (type->fns.store_progress_fn != NULL) {
      if (type->buffer != NULL && progress_index >= 0)
        type->fns.store_progress_fn(world, set->data,
                                    type->buffer[progress_index]);
      else
        type->fns.store_progress_fn(world, set->data, NULL);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005bc130
void GizmoSysReset(GIZMOSYS_s *gizmo_sys, void *world, i32 progress_index) {
  if (gizmotypes == NULL || gizmo_sys == NULL)
    return;
  GIZMOTYPE *type = gizmotypes->types;
  GIZMOSET *set = gizmo_sys->sets;
  for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
    if (type->fns.reset_fn != NULL) {
      if (type->buffer != NULL && progress_index >= 0)
        type->fns.reset_fn(world, set->data, type->buffer[progress_index]);
      else
        type->fns.reset_fn(world, set->data, NULL);
    }
  }
}

// from saga legoapi/gizmo/base/gizmo.cpp
// FUNCTION: LEGOBATMAN 0x005bc1b0
void GizmoSysEarlyUpdate(GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time) {
  if (gizmotypes == NULL || gizmo_sys == NULL)
    return;
  GIZMOTYPE *type = gizmotypes->types;
  GIZMOSET *set = gizmo_sys->sets;
  for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
    if (type->fns.early_update_fn != NULL)
      type->fns.early_update_fn(world, set->data, delta_time);
  }
}

// FUNCTION: LEGOBATMAN 0x005bc220
void GizmoSysLateUpdate(GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time) {
  if (gizmotypes == NULL || gizmo_sys == NULL)
    return;
  GIZMOTYPE *type = gizmotypes->types;
  GIZMOSET *set = gizmo_sys->sets;
  for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
    if (type->fns.late_update_fn != NULL)
      type->fns.late_update_fn(world, set->data, delta_time);
  }
}

// FUNCTION: LEGOBATMAN 0x005bc290
void GizmoSysDraw(GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time) {
  if (gizmotypes == NULL || gizmo_sys == NULL)
    return;
  GIZMOTYPE *type = gizmotypes->types;
  GIZMOSET *set = gizmo_sys->sets;
  for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
    if (type->fns.draw_fn != NULL)
      type->fns.draw_fn(world, set->data, delta_time);
  }
}

// FUNCTION: LEGOBATMAN 0x005bc300
void GizmoSysPanelDraw(GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time) {
  if (gizmotypes == NULL || gizmo_sys == NULL)
    return;
  GIZMOTYPE *type = gizmotypes->types;
  GIZMOSET *set = gizmo_sys->sets;
  for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
    if (type->fns.panel_draw_fn != NULL)
      type->fns.panel_draw_fn(world, set->data, delta_time);
  }
}

// FUNCTION: LEGOBATMAN 0x005bc370
i32 GizmoGetTypeIDByName(GIZMOSYS_s *gizmo_sys, char *name) {
  if (gizmotypes != 0 && gizmo_sys != 0 && name != 0) {
    for (i32 i = 0; i < gizmotypes->count; i++) {
      if (NuStrCmp(gizmotypes->types[i].name, name) == 0) {
        return i;
      }
    }
  }

  return -1;
}

// from saga legoapi/gizmo/base/gizmo.cpp
// FUNCTION: LEGOBATMAN 0x005bc3d0
i32 ResetGizmoType(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name) {
  if (type_id == -1 && name != NULL)
    type_id = GizmoGetTypeIDByName(gizmo_sys, name);
  if (type_id != -1) {
    GIZMOSET *set = &gizmo_sys->sets[type_id];
    set->count = 0;
    memset(set->gizmos, 0, set->max_count * sizeof(GIZMO));
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005bc430
GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object) {
  if (gizmotypes == NULL || gizmo_sys == NULL)
    return NULL;
  if (name != NULL)
    type_id = GizmoGetTypeIDByName(gizmo_sys, name);
  if (type_id >= 0 && type_id < gizmotypes->count) {
    GIZMOSET *set = &gizmo_sys->sets[type_id];
    if (set->count < set->max_count) {
      GIZMO *gizmo = &set->gizmos[set->count];
      if (gizmo != NULL) {
        if (object != NULL)
          gizmo->object = object;
        gizmo->user_index = 0;
        gizmo->type_id = (u8)type_id;
        set->count++;
        return gizmo;
      }
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005bc4a0
GIZMO *GizmoFindByData(GIZMOSYS_s *gizmo_sys, i32 type_id, void *data) {
  if (gizmotypes != NULL && gizmo_sys != NULL && data != NULL) {
    if (type_id >= 0 && type_id <= gizmotypes->count) {
      GIZMOTYPE &type = gizmotypes->types[type_id];
      GIZMOSET &set = gizmo_sys->sets[type_id];
      if (type.fns.get_gizmo_name_fn != NULL) {
        GIZMO *gizmo = set.gizmos;
        for (i32 i = 0; i < set.count; ++i, ++gizmo) {
          if (gizmo->object == data)
            return gizmo;
        }
        return NULL;
      }
    } else {
      GIZMOTYPE *type = gizmotypes->types;
      GIZMOSET *set = gizmo_sys->sets;
      for (i32 type_index = 0; type_index < gizmotypes->count;
           ++type_index, ++type, ++set) {
        if (type->fns.get_gizmo_name_fn != NULL) {
          GIZMO *gizmo = set->gizmos;
          for (i32 i = 0; i < set->count; ++i, ++gizmo) {
            if (gizmo->object == data)
              return gizmo;
          }
        }
      }
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005bc570
GIZMO *GizmoFindByName(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name) {
  if (gizmotypes != 0 && gizmo_sys != 0 && name != 0) {
    if (type_id >= 0 && type_id <= gizmotypes->count) {
      GIZMOTYPE &type = gizmotypes->types[type_id];
      GIZMOSET &set = gizmo_sys->sets[type_id];
      if (type.fns.get_gizmo_name_fn != 0) {
        GIZMO *gizmo = set.gizmos;
        for (i32 i = 0; i < set.count; ++i, ++gizmo) {
          char *gizmo_name = type.fns.get_gizmo_name_fn(gizmo);
          if (NuStrICmp(gizmo_name, name) == 0) {
            return gizmo;
          }
        }
      }
    } else {
      GIZMOTYPE *type = gizmotypes->types;
      GIZMOSET *set = gizmo_sys->sets;
      for (i32 type_index = 0; type_index < gizmotypes->count;
           ++type_index, ++type, ++set) {
        if (type->fns.get_gizmo_name_fn != 0) {
          GIZMO *gizmo = set->gizmos;
          for (i32 gizmo_index = 0; gizmo_index < set->count;
               ++gizmo_index, ++gizmo) {
            char *gizmo_name = type->fns.get_gizmo_name_fn(gizmo);
            if (NuStrICmp(gizmo_name, name) == 0) {
              return gizmo;
            }
          }
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005bc670
char *GizmoGetName(GIZMO *gizmo) {
  GIZMOTYPES *types = gizmotypes;
  if (types != NULL && gizmo != NULL && gizmo->type_id < types->count) {
    GIZMOGETGIZMONAMEFN get_name =
        types->types[gizmo->type_id].fns.get_gizmo_name_fn;
    if (get_name != NULL)
      return get_name(gizmo);
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005bc6b0
i32 GizmoGetNumOutputs(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo) {
  if (gizmotypes == NULL || gizmo_sys == NULL || gizmo == NULL)
    return 0;
  if (gizmo->type_id >= gizmotypes->count ||
      gizmotypes->types[gizmo->type_id].fns.get_num_outputs_fn == NULL)
    return 1;
  return gizmotypes->types[gizmo->type_id].fns.get_num_outputs_fn(gizmo);
}

// FUNCTION: LEGOBATMAN 0x005bc700
i32 GizmoGetOutput(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo, i32 a, i32 b) {
  if (gizmotypes == NULL || gizmo_sys == NULL || gizmo == NULL)
    return 0;
  if (gizmo->type_id >= gizmotypes->count ||
      gizmotypes->types[gizmo->type_id].fns.get_output_fn == NULL)
    return 0;
  return gizmotypes->types[gizmo->type_id].fns.get_output_fn(gizmo, a, b);
}

// FUNCTION: LEGOBATMAN 0x005bc750
char *GizmoGetOutputName(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo, i32 output) {
  if (gizmotypes == NULL || gizmo_sys == NULL || gizmo == NULL)
    return NULL;
  if (gizmo->type_id >= gizmotypes->count ||
      gizmotypes->types[gizmo->type_id].fns.get_output_name_fn == NULL)
    return "default";
  return gizmotypes->types[gizmo->type_id].fns.get_output_name_fn(gizmo,
                                                                  output);
}

// FUNCTION: LEGOBATMAN 0x005bc7a0
void GizmoActivate(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo, i32 active, i32 b) {
  if (gizmotypes == NULL || gizmo_sys == NULL || gizmo == NULL ||
      gizmo->type_id >= gizmotypes->count)
    return;
  if (gizmotypes->types[gizmo->type_id].fns.activate_fn == NULL)
    return;
  GIZMOTYPE *type = &gizmotypes->types[gizmo->type_id];
  if (active != 0 && type->fns.set_visibility_fn != NULL)
    type->fns.set_visibility_fn(gizmo, 1);
  type->fns.activate_fn(gizmo, active);
}

// FUNCTION: LEGOBATMAN 0x005bc800
void GizmoSetVisibility(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo, i32 visible,
                        i32 b) {
  if (gizmotypes == NULL || gizmo_sys == NULL || gizmo == NULL ||
      gizmo->type_id >= gizmotypes->count ||
      gizmotypes->types[gizmo->type_id].fns.set_visibility_fn == NULL)
    return;
  if (visible == 0 && gizmotypes->types[gizmo->type_id].fns.activate_fn != NULL)
    gizmotypes->types[gizmo->type_id].fns.activate_fn(gizmo, visible);
  gizmotypes->types[gizmo->type_id].fns.set_visibility_fn(gizmo, visible);
}

// FUNCTION: LEGOBATMAN 0x005bc870
i32 GizmoGetVisibility(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo) {
  if (gizmotypes == NULL || gizmo_sys == NULL || gizmo == NULL ||
      gizmo->type_id >= gizmotypes->count ||
      gizmotypes->types[gizmo->type_id].fns.get_visibility_fn == NULL)
    return 0;
  return gizmotypes->types[gizmo->type_id].fns.get_visibility_fn(gizmo);
}

// FUNCTION: LEGOBATMAN 0x005bc8b0
void *GizmoGetPos(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo) {
  if (gizmotypes != NULL && gizmo != NULL) {
    GIZMOGETPOSFN get_pos = gizmotypes->types[gizmo->type_id].fns.get_pos_fn;
    if (get_pos != NULL)
      return get_pos(gizmo);
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005bc8f0
i32 GizmoGetGizmosUsingSpecial(GIZMOSYS_s *gizmo_sys, void *world,
                               GIZMO **result, i32 capacity, char *name) {
  i32 count = 0;
  if (gizmo_sys != NULL && gizmotypes != NULL && result != NULL) {
    for (i32 i = 0; i < gizmotypes->count && count < capacity; i++) {
      i32 (*using_special)(void *, void *, i32, char *) =
          gizmotypes->types[i].fns.using_special_fn;
      if (using_special != NULL) {
        i32 added =
            using_special(result + count, world, capacity - count, name);
        if (added == -1) {
          count = capacity;
        } else {
          count += added;
          if (count > capacity) {
            NuErrorUnk005bba50();
            return capacity;
          }
        }
      }
    }
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x005bc980
i32 GizmoGetGuid(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo) { return -1; }

extern "C" void EdFileSetMedia(i32 media);
extern "C" i32 EdFileOpen(char *filepath, i32 mode);
extern "C" void EdFileWrite(void *data, i32 len);
extern "C" void EdFileWriteInt(i32 value);
extern "C" void EdFileWriteChar(char value);
extern "C" i32 EdFileClose(void);
i32 NuFileExists(char *name);
i32 NuFileCopy(char *dst, char *src);
struct RiaScene;
struct PortalRefOut {
  RiaScene *scene;
  char *a;
  char *b;
};
i32 NuGScnNumSpecials(RiaScene *scene);
void NuGScnGetSpecial(PortalRefOut *out, RiaScene *scene, i32 idx);
char *NuSpecialGetName(nuhspecial_s *sp);
struct GIZACTIONDEFN_s {
  char *name; // 0x00
  u8 pad4[8];
};
// GLOBAL: LEGOBATMAN 0x00ad1bcc
extern "C" GIZACTIONDEFN_s *gizactiondefs;
// GLOBAL: LEGOBATMAN 0x00960240
extern i32 GizmoInfoVersion;
// GLOBAL: LEGOBATMAN 0x00967aec
extern i32 gizspecial_gizmotype_id;

// from saga-pc legoapi/gizmo.cpp
// FUNCTION: LEGOBATMAN 0x005bc990
i32 GizmoSysWriteInfo(GIZMOSYS_s *gizmo_sys, char *path, nugscn_s *scene) {
  nuhspecial_s special;
  char backup[256];
  GIZMOTYPE *type;
  GIZMOSET *set;
  GIZMO *entry;
  GIZACTIONDEFN_s *definition;
  char *name;
  i32 type_index;
  i32 gizmo_index;
  i32 output_index;
  i32 length;
  i32 outputs;
  i32 count;
  if (gizmotypes != NULL) {
    if (NuFileExists(path)) {
      sprintf(backup, "%s.bak", path);
      NuFileCopy(backup, path);
    }
    EdFileSetMedia(1);
    if (EdFileOpen(path, 1)) {
      EdFileWriteInt(GizmoInfoVersion);
      EdFileWriteInt(gizmotypes->count);
      if (gizmotypes->count != 0) {
        type = gizmotypes->types;
        set = gizmo_sys->sets;
        for (type_index = 0; type_index < gizmotypes->count;
             ++type_index, ++type, ++set) {
          length = strlen(type->name) + 1;
          EdFileWriteInt(length);
          if (length != 0) {
            EdFileWrite(type->name, length);
          }
          if (GizmoInfoVersion >= 4) {
            length = NuStrLen(type->prefix) + 1;
            EdFileWriteChar((char)length);
            if (length != 0) {
              EdFileWrite(type->prefix, length);
            }
          }
          EdFileWriteInt(set->count);
          entry = set->gizmos;
          for (gizmo_index = 0; gizmo_index < set->count;
               ++gizmo_index, ++entry) {
            name = GizmoGetName(entry);
            length = name != NULL ? strlen(name) + 1 : 0;
            EdFileWriteInt(length);
            if (length != 0) {
              EdFileWrite(name, length);
            }
            outputs = GizmoGetNumOutputs(gizmo_sys, entry);
            EdFileWriteInt(outputs);
            for (output_index = 0; output_index < outputs; ++output_index) {
              name = GizmoGetOutputName(gizmo_sys, entry, output_index);
              length = name != NULL ? strlen(name) + 1 : 0;
              EdFileWriteInt(length);
              if (length != 0) {
                EdFileWrite(name, length);
              }
            }
          }
        }
      }
      if (GizmoInfoVersion == 1) {
        if (gizactiondefs != NULL) {
          definition = gizactiondefs;
          while (definition->name != NULL) {
            GIZACTIONDEFN_s *cursor;
            count = 0;
            for (cursor = gizactiondefs; cursor->name != NULL; ++cursor) {
              ++count;
            }
            EdFileWriteInt(count);
            for (cursor = gizactiondefs; cursor->name != NULL; ++cursor) {
              length = strlen(cursor->name) + 1;
              EdFileWriteInt(length);
              if (length != 0) {
                EdFileWrite(cursor->name, length);
              }
            }
          }
        }
      }
      if (GizmoInfoVersion >= 3) {
        if (GizmoInfoVersion >= 4 && gizspecial_gizmotype_id != -1) {
          GIZMO gizmo;
          type = &gizmotypes->types[gizspecial_gizmotype_id];
          length = NuStrLen(type->prefix) + 1;
          EdFileWriteChar((char)length);
          if (length != 0) {
            EdFileWrite(type->prefix, length);
          }
          gizmo.type_id = (u8)gizspecial_gizmotype_id;
          outputs = GizmoGetNumOutputs(gizmo_sys, &gizmo);
          EdFileWriteChar((char)outputs);
          for (output_index = 0; output_index < outputs; ++output_index) {
            name = GizmoGetOutputName(gizmo_sys, &gizmo, output_index);
            length = name != NULL ? NuStrLen(name) + 1 : 0;
            EdFileWriteInt(length);
            if (length != 0) {
              EdFileWrite(name, length);
            }
          }
        }
        count = NuGScnNumSpecials((RiaScene *)scene);
        EdFileWriteInt(count);
        for (output_index = 0; output_index < count; ++output_index) {
          NuGScnGetSpecial((PortalRefOut *)&special, (RiaScene *)scene,
                           output_index);
          name = NuSpecialGetName(&special);
          length = strlen(name) + 1;
          EdFileWriteInt(length);
          EdFileWrite(name, length);
        }
      }
      EdFileClose();
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005bced0
i32 GizmoIsNameUnique(GIZMOSYS_s *gizmo_sys, char *name) {
  if (gizmo_sys != NULL && name != NULL) {
    GIZMOTYPE *type = gizmotypes->types;
    GIZMOSET *set = gizmo_sys->sets;
    for (i32 type_index = 0; type_index < gizmotypes->count;
         ++type_index, ++type, ++set) {
      if (type->fns.get_gizmo_name_fn == NULL)
        continue;
      GIZMO *gizmo = set->gizmos;
      for (i32 gizmo_index = 0; gizmo_index < set->count;
           ++gizmo_index, ++gizmo) {
        if (NuStrICmp(name, type->fns.get_gizmo_name_fn(gizmo)) == 0)
          return 0;
      }
    }
  }
  return 1;
}

unsigned char NuToUpper(unsigned char c);

// FUNCTION: LEGOBATMAN 0x005bcf60
i32 GizmoNameUsesPrefix(char *name, char *prefix) {
  if (name == NULL || prefix == NULL)
    return 0;
  while (*name != '\0') {
    if (NuToUpper(*name) != NuToUpper(*prefix))
      return 0;
    ++prefix;
    ++name;
  }
  return 1;
}

// from saga legoapi/gizmo/base/gizmo.cpp
// FUNCTION: LEGOBATMAN 0x005bcfc0
i32 GizmoGetUniqueName(GIZMOSYS_s *gizmo_sys, char *prefix, char *name,
                       char *result, i32 result_size) {
  i32 suffix_number = 1;
  if (gizmo_sys != NULL && name != NULL && result != NULL) {
    for (i32 type_index = 0; type_index < gizmotypes->count; ++type_index) {
      if (NuStrICmp(prefix, gizmotypes->types[type_index].prefix) != 0 &&
          GizmoNameUsesPrefix(name, gizmotypes->types[type_index].prefix))
        return 0;
    }
    char suffix[16];
    char shortened_name[64];
    i32 name_length = NuStrLen(name);
    for (; suffix_number < 999; ++suffix_number) {
      sprintf(suffix, "%d", suffix_number);
      i32 suffix_length = NuStrLen(suffix);
      if (name_length + suffix_length >= result_size) {
        name_length = result_size - suffix_length;
        if (name_length <= 0)
          return 0;
        NuStrNCpy(shortened_name, name, name_length);
        name = shortened_name;
      }
      sprintf(result, "%s%s", name, suffix);
      if (GizmoIsNameUnique(gizmo_sys, result))
        return 1;
    }
  }
  return 0;
}

struct BOLT_s;

// FUNCTION: LEGOBATMAN 0x005bd130
i32 GizmoSys_BoltHitPlat(GIZMOSYS_s *gizmo_sys, void *world, BOLT_s *bolt,
                         unsigned char *hit) {
  if (gizmotypes != NULL && gizmo_sys != NULL && bolt != NULL) {
    GIZMOTYPE *type = gizmotypes->types;
    GIZMOSET *set = gizmo_sys->sets;
    for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
      if (type->fns.bolt_hit_plat_fn != NULL &&
          type->fns.bolt_hit_plat_fn(world, set->data, bolt, hit) != 0)
        return 1;
    }
  }
  return 0;
}

// Register-convention static (sys in esi), inlined into LoadGizmoSys.
// FUNCTION: LEGOBATMAN 0x005bd1b0
static void GizmoSysUnk005bd1b0(GIZMOSYS_s *gizmo_sys) {
  if (gizmo_sys != NULL && gizmo_sys->error_log != NULL)
    memset(gizmo_sys->error_log, 0, gizmoerrorlogsize);
  gizmo_sys->flags &= ~3;
}

int NuStrNCat(char *dst, const char *src, int n);

// Register-convention static: text in edi, gizmo_sys on the stack (ebx is
// never a parameter register, see common.h). The two length locals put
// gizmo_sys in ebx instead of esi.
// FUNCTION: LEGOBATMAN 0x005bd1e0
static void GizmoSys_WriteToErrorLog(GIZMOSYS_s *gizmo_sys, char *text) {
  if (gizmo_sys == NULL || gizmo_sys->error_log == NULL || text == NULL)
    return;
  i32 log_len = NuStrLen(gizmo_sys->error_log);
  i32 text_len = NuStrLen(text);
  if (log_len + text_len < gizmoerrorlogsize)
    NuStrNCat(gizmo_sys->error_log, text, gizmoerrorlogsize);
  else
    gizmo_sys->flags |= 1;
}

struct nugscn_s;
struct nuhspecial_s;
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name);

// from saga legoapi/gizmo/base/gizmo.cpp
// FUNCTION: LEGOBATMAN 0x005bd230
i32 Gizmo_FindNuSpecial(nugscn_s *scene, nuhspecial_s *special, char *name,
                        i32 flags, GIZMOSYS_s *gizmo_sys, char *prefix,
                        char *suffix) {
  if (NuSpecialFind(scene, special, name, flags) != 0)
    return 1;
  if (gizmo_sys == NULL || gizmo_sys->error_log == NULL ||
      (gizmo_sys->flags & 4) == 0)
    return 0;
  GizmoSys_WriteToErrorLog(gizmo_sys, name);
  if (prefix != NULL) {
    GizmoSys_WriteToErrorLog(gizmo_sys, "\t\t");
    GizmoSys_WriteToErrorLog(gizmo_sys, prefix);
  }
  if (suffix != NULL) {
    GizmoSys_WriteToErrorLog(gizmo_sys, "\t\t");
    GizmoSys_WriteToErrorLog(gizmo_sys, suffix);
  }
  GizmoSys_WriteToErrorLog(gizmo_sys, "\n");
  return 0;
}

extern "C" void EdFileSetMedia(i32 media);
extern "C" i32 EdFileOpen(char *filepath, i32 mode);
extern "C" i32 EdFileReadInt(void);
extern "C" i32 EdFileClose(void);

// from saga legoapi/gizmo/base/gizmo_sys.cpp
// FUNCTION: LEGOBATMAN 0x005bd2d0
void LoadGizmoSys(GIZMOSYS_s *gizmo_sys, void *world, char *config_file) {
  char gizmo_name[32];
  char path[256];
  if (gizmo_sys == NULL)
    return;
  GizmoSysUnk005bbf10(gizmo_sys, world);
  gizmo_sys->flags |= 4;
  GizmoSysUnk005bd1b0(gizmo_sys);
  if (gizmotypes != NULL) {
    sprintf(path, "%s.giz", config_file);
    EdFileSetMedia(1);
    if (EdFileOpen(path, 0) != 0) {
      EdFileReadInt();
      i32 name_length = EdFileReadInt();
      while (name_length != 0) {
        if (name_length > 31)
          NuErrorUnk005bba50();
        memset(gizmo_name, 0, sizeof(gizmo_name));
        EdFileRead(gizmo_name, name_length);
        NuDebugMsgUnk005bba60(gizmo_name);
        i32 data_length = EdFileReadInt();
        i32 type_id = GizmoGetTypeIDByName(gizmo_sys, gizmo_name);
        if (type_id >= 0 && data_length > 0 && type_id < gizmotypes->count &&
            gizmotypes->types[type_id].fns.load_fn != NULL) {
          GIZMOSET *set = &gizmo_sys->sets[type_id];
          if (gizmotypes->types[type_id].fns.load_fn(world, set->data) != 0) {
            NuDebugMsgUnk005bba60(gizmo_name);
            name_length = EdFileReadInt();
            continue;
          }
        }
        NuDebugMsgUnk005bba60(gizmo_name);
        while (data_length != 0) {
          EdFileReadChar();
          data_length--;
        }
        name_length = EdFileReadInt();
      }
      EdFileClose();
    }
  }
  GizmoSysPostLoadUnk005bbf70(gizmo_sys, world);
  gizmo_sys->flags &= ~4;
}

struct GIZFLOW_s {
  u8 pad0[0xd];
  u8 pointers_need_reset; // 0x0d
};

void ResetGizFlowPointers(GIZFLOW_s *giz_flow);

// from saga legoapi/gizmo/base/gizmo_sys.cpp
// FUNCTION: LEGOBATMAN 0x005bd480
void GizmoSysAddGizmos(GIZMOSYS_s *gizmo_sys, GIZFLOW_s *giz_flow,
                       void *world) {
  if (gizmotypes != NULL && gizmo_sys != NULL) {
    GIZMOTYPE *type = gizmotypes->types;
    GIZMOSET *set = gizmo_sys->sets;
    for (i32 type_id = 0; type_id < gizmotypes->count;
         ++type_id, ++set, ++type) {
      ResetGizmoType(gizmo_sys, type_id, NULL);
      if (type->fns.add_gizmos_fn != NULL)
        type->fns.add_gizmos_fn(gizmo_sys, type_id, world, set->data);
    }
  }
  if (giz_flow != NULL && giz_flow->pointers_need_reset != 0)
    ResetGizFlowPointers(giz_flow);
}

// from saga legoapi/gizmo/base/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x005bd530
i32 GizmoTypeGetProgress(GIZMOSYS_s *gizmo_sys, void *world, i32 progress_index,
                         i32 type_id, char *name, void **result) {
  if (type_id == -1 && name != NULL)
    type_id = GizmoGetTypeIDByName(gizmo_sys, name);
  if (type_id == -1)
    return 0;
  GIZMOTYPE *type = &gizmotypes->types[type_id];
  if (type->buffer != NULL && progress_index >= 0 &&
      progress_index < gizmotypes->unk4)
    *result = type->buffer[progress_index];
  else
    *result = NULL;
  if (type->progress_size == -1) {
    NuErrorUnk005bba50();
    return 0;
  }
  return type->progress_size;
}

// from saga legoapi/gizmo/base/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x005bd5b0
void GizmoTypeStoreProgress(GIZMOSYS_s *gizmo_sys, void *world,
                            i32 progress_index, i32 type_id, char *name) {
  if (type_id == -1 && name != NULL)
    type_id = GizmoGetTypeIDByName(gizmo_sys, name);
  if (type_id == -1)
    return;
  GIZMOTYPE *type = &gizmotypes->types[type_id];
  GIZMOSET *set = &gizmo_sys->sets[type_id];
  void *progress;
  if (type->buffer != NULL && progress_index >= 0 &&
      progress_index < gizmotypes->unk4)
    progress = type->buffer[progress_index];
  else
    progress = NULL;
  if (type->fns.clear_progress_fn != NULL)
    type->fns.clear_progress_fn(world, progress);
  if (type->fns.store_progress_fn != NULL)
    type->fns.store_progress_fn(world, set->data, progress);
}

// from saga legoapi/gizmo/base/gizmo.cpp
// FUNCTION: LEGOBATMAN 0x005bd640
void GizmoActivateReverse(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo, i32 reverse,
                          i32 visibility, i32 c) {
  i32 command = 2;
  if (visibility != 0)
    command = 6;
  if (gizmo == NULL || gizmotypes == NULL ||
      gizmotypes->types[gizmo->type_id].fns.activate_rev_fn == NULL)
    return;
  command |= 1;
  if (gizmotypes->types[gizmo->type_id].fns.activate_rev_fn(gizmo, reverse,
                                                            command) == 0)
    return;
  command &= ~1;
  gizmotypes->types[gizmo->type_id].fns.activate_rev_fn(gizmo, reverse,
                                                        command);
  if (visibility != 0)
    GizmoSetVisibility(gizmo_sys, gizmo, reverse == 0, 1);
}

// FUNCTION: LEGOBATMAN 0x005c1860
GameObject_s *Player_FindByID(i32 id) {
  for (i32 i = 0; i < 8; i++) {
    GameObject_s *object = Player[i];
    if (object != 0 && (object->flags1fc & 1) && (object->flags1fc & 0x1000) &&
        object->type15b0 == id)
      return object;
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00ab3710
extern PLAYERSTARTENTRY PlayerStart[8];

// FUNCTION: LEGOBATMAN 0x005c18b0
nuvec_s *Player_StartPos(GameObject_s *obj) {
  i32 index;
  if (obj->b24c >= 0 && obj->b24c < 8) {
    index = obj->b24c;
  } else {
    index = obj->b259;
  }
  index %= 8;
  return PlayerStart[index].pos != 0 ? PlayerStart[index].pos
                                     : PlayerStart[0].pos;
}

struct CHARACTERDATA_s {
  u8 pad0[4];
  u32 model_flags; // 0x04
  u8 pad8[0x16 - 8];
  i16 icon_special; // 0x16
  u8 pad18[0x48 - 0x18];
};

// GLOBAL: LEGOBATMAN 0x00acb81c
extern CHARACTERDATA_s *CDataList;

struct Unk00a94740Entry {
  u8 pad0[0xc];
  i32 *abilities; // 0x0c
  u8 pad10[0x6c - 0x10];
};

struct Unk00a94740 {
  i32 count; // 0x00, AvailableToPlayer loop bound
  u8 pad4[0x18 - 4];
  Unk00a94740Entry *entries; // 0x18
  i16 *character_entry;      // 0x1c, -1 = none
};

// GLOBAL: LEGOBATMAN 0x00a94740
extern Unk00a94740 *g_unk00a94740;
// GLOBAL: LEGOBATMAN 0x00961a44
extern i16 g_unk00961a44;

// FUNCTION: LEGOBATMAN 0x005c1aa0
i32 CanPullLevers(i32 character_id) {
  u32 flags = CDataList[character_id].model_flags;
  if ((flags & 0x01000010) == 0x01000010)
    return 0;
  if (flags & 0x00040088)
    return 1;
  if (g_unk00961a44 != 0) {
    i16 entry = g_unk00a94740->character_entry[character_id];
    if (entry != -1 &&
        g_unk00a94740->entries[entry].abilities[g_unk00961a44] != 0)
      return 1;
  }
  return 0;
}

void Unk005cc1a0(GameObject_s *object, i32 a);
void Unk00659fb0(GameObject_s *object);
void Unk00606d20(GameObject_s *object);
void Unk00645490(GameObject_s *object);
void Unk0062fc50(GameObject_s *object);
void Unk0066d9c0(GameObject_s *object);
void Unk005f1f50(GameObject_s *object);
void Unk005ba400(GameObject_s *object);
void Unk005fed80(GameObject_s *object);

// GLOBAL: LEGOBATMAN 0x00ab39a8
extern void (*Player_ClearContextFn)(GameObject_s *object, i32 mode);

// FUNCTION: LEGOBATMAN 0x005c1b10
void Player_ClearContext(GameObject_s *object, i32 mode) {
  Unk005cc1a0(object, 0);
  Unk00659fb0(object);
  if (Player_ClearContextFn != 0)
    Player_ClearContextFn(object, mode);
  Unk00606d20(object);
  Unk00645490(object);
  Unk0062fc50(object);
  object->flags1310 &= ~0x6000;
  Unk0066d9c0(object);
  Unk005f1f50(object);
  Unk005ba400(object);
  Unk005fed80(object);
}

// GLOBAL: LEGOBATMAN 0x009604c0
extern i32 g_unk009604c0;

void ReleaseTakeOver(GameObject_s *object, i32 unk);

// FUNCTION: LEGOBATMAN 0x005c1b80
void Player_ResetContexts(GameObject_s *object) {
  object->f9e8 = 0.0f;
  object->b9ec = -1;
  if (object->flags130c & 0x80000)
    object->weapon_scale = 1.0f;
  else
    object->weapon_scale = 0.0f;
  object->weapon_scale_rate = 5.0f;
  object->f11cc = 0.0f;
  object->weapon_scale_state = 0;
  object->f11d4 = 0.0f;
  object->b9db = -1;
  object->f11c4 = 0.0f;
  object->b9e0 = 0;
  object->b9df = 0;
  object->p112c->flags5a &= ~4;
  object->p112c->flags5a &= ~0x10;
  object->flags130c &= ~0x400;
  object->i11bc = 0;
  object->i11b0 = 0;
  i32 r = qrand();
  object->f11f0 = 0.0f;
  object->f1204 = 0.0f;
  object->f1208 = 0.0f;
  object->f11d0 = 0.0f;
  object->b132b = r / 0x8000;
  object->f1228 = 0.0f;
  object->f123c = 0.0f;
  object->s12fc = -1;
  object->s1300 = -1;
  object->s1302 = -1;
  object->s9d2 = 0;
  object->b9d8 = 0;
  object->b131c = 0;
  if (object->b9db == g_unk009604c0)
    ReleaseTakeOver(object, 1);
  object->f1250 = 0.0f;
  object->f1264 = 0.0f;
  object->f1270 = 0.0f;
  object->f1274 = 0.0f;
}

// GLOBAL: LEGOBATMAN 0x00ab39ac
extern void (*SetPlayerControlFn)(GameObject_s *object);
// GLOBAL: LEGOBATMAN 0x00ab399c
extern f32 g_unk00ab399c[2];

struct Flags1fc {
  u32 low : 7;
  u32 active : 1; // bit 7
  u32 high : 24;
};

// FUNCTION: LEGOBATMAN 0x005c1cc0
void SetPlayerControl(GameObject_s *object, i32 on) {
  ((Flags1fc *)&object->flags1fc)->active = on;
  if (SetPlayerControlFn != 0)
    SetPlayerControlFn(object);
  if ((object->flags1fc & 0x80) && (object->b24c == 0 || object->b24c == 1))
    g_unk00ab399c[object->b24c] = 0.0f;
}

struct GAMECAMERA_s {
  u8 pad0[0x1fc];
  u16 input_yaw; // 0x1fc
};

// GLOBAL: LEGOBATMAN 0x0095f624
extern GAMECAMERA_s *GameCam;

i32 RotDiff(u16 current, u16 target);

// FUNCTION: LEGOBATMAN 0x005c1d20
i32 MovingBackwards(GameObject_s *object) {
  Unk_GameObject112c *pad = object->p112c;
  i32 difference;
  if (pad->operator_data != 0 && pad->f28 != 0.0f) {
    difference =
        RotDiff(object->p112c->input_angle + GameCam->input_yaw, object->u246);
    if (difference < -0x4000 || difference > 0x4000) {
      return 1;
    }
  }
  return 0;
}

extern CHARCONTEXTINFO *CInfo;
extern i32 HIGHGAMEOBJECT;
extern GameObject_s *g_unk00ab364c;
f32 SeekValF(f32 current, f32 target, f32 rate);

// from saga-pc legoapi/players.cpp (PushAway)
// FUNCTION: LEGOBATMAN 0x005c1d80
void PushAway(nuvec_s *position, f32 radius, i32 minimum, i32 maximum,
              i32 object_, i32 excluded, i32 excluded_count,
              f32 speed_multiplier, i32 flags) {
  GameObject_s *object = (GameObject_s *)object_;
  i32 count;
  nuvec_s bounds_min;
  nuvec_s bounds_max;
  nuvec_s target;
  if (object == NULL) {
    object = g_unk00ab364c;
    count = HIGHGAMEOBJECT;
  } else {
    count = 1;
  }
  if (minimum == 0 || maximum == 0) {
    bounds_min.x = position->x - radius;
    bounds_min.y = position->y - radius;
    bounds_min.z = position->z - radius;
    bounds_max.x = position->x + radius;
    bounds_max.y = position->y + radius;
    bounds_max.z = position->z + radius;
    minimum = (i32)&bounds_min;
    maximum = (i32)&bounds_max;
  }
  for (i32 i = 0; i < count; ++i, ++object) {
    i32 found = 0;
    if (excluded != 0) {
      for (i32 j = 0; j < excluded_count; ++j) {
        if (object == ((GameObject_s **)excluded)[j]) {
          found = 1;
        }
      }
    }
    if (found) {
      continue;
    }
    u32 state = object->flags1fc;
    if (!(state & 1) || !(state & 0x1000) || object->b257 != 0 ||
        (object->flags130c & 0x20) != 0) {
      continue;
    }
    if ((state & 2) && !(flags & 0x40)) {
      continue;
    }
    if (flags & 4) {
      if (!(state & 0x80)) {
        continue;
      }
    } else if (flags & 8) {
      if (state & 0x80) {
        continue;
      }
    }
    if (flags & 0x10) {
      if (object->b24c == -1) {
        continue;
      }
    } else if (flags & 0x20) {
      if (object->b24c != -1) {
        continue;
      }
    }
    if ((flags & 2) && object->b24d == 0) {
      continue;
    }
    if (CInfo[object->b9db].flags & 0x40000000) {
      continue;
    }
    if (object->p54->p24->flags13c & 0x8000) {
      continue;
    }
    nuvec_s *low = (nuvec_s *)minimum;
    nuvec_s *high = (nuvec_s *)maximum;
    if (low->x > object->collision_max.x || high->x < object->collision_min.x ||
        low->z > object->collision_max.z || high->z < object->collision_min.z) {
      continue;
    }
    if ((flags & 1) && (low->y > object->collision_max.y ||
                        high->y < object->collision_min.y)) {
      continue;
    }
    f32 combined_radius = object->radius + radius;
    f32 dx = object->position.x - position->x;
    f32 dz = object->position.z - position->z;
    combined_radius *= combined_radius;
    if (dx * dx + dz * dz < combined_radius) {
      u16 angle;
      if (dx == 0.0f && dz == 0.0f) {
        angle = qrand();
      } else {
        angle = NuAtan2D(dx, dz);
      }
      f32 speed = object->p54->p24->run_speed * speed_multiplier;
      if (speed < 1.0f) {
        speed = 1.0f;
      } else if (speed > 5.0f) {
        speed = 5.0f;
      }
      target.x = speed * NuSinApprox(angle);
      target.z = speed * NuSinApprox(angle + 0x4000);
      object->velocity.x = SeekValF(object->velocity.x, target.x, 10.0f);
      object->velocity.z = SeekValF(object->velocity.z, target.z, 10.0f);
    }
  }
}

float NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// from saga-pc legoapi/players.cpp (FindNearestPlayerToVec)
// FUNCTION: LEGOBATMAN 0x005c2110
bool FindNearestPlayerToVec(nuvec_s *position, GameObject_s **found,
                            f32 &distance, bool check_ability, u32 ability) {
  *found = NULL;
  distance = 0.0f;
  for (i32 i = 0; i < 8; i++) {
    if (Player[i] != NULL && (Player[i]->b1fc & 0x80)) {
      f32 d = NuVecDistSqr(&Player[i]->position, position, NULL);
      if (d < distance || *found == NULL) {
        if (!check_ability || (Player[i]->p54->p24->flags13c & ability)) {
          distance = d;
          *found = Player[i];
        }
      }
    }
  }
  return *found ? true : false;
}

// Mac body compared: furthest active player, optionally with an ability bit.
// FUNCTION: LEGOBATMAN 0x005c21b0
bool FindFurthestPlayerFromVec(nuvec_s *position, GameObject_s **found,
                               f32 &distance, bool check_ability, u32 ability) {
  *found = NULL;
  distance = 0.0f;
  for (i32 i = 0; i < 8; i++) {
    if (Player[i] != NULL && (Player[i]->b1fc & 0x80)) {
      f32 d = NuVecDistSqr(&Player[i]->position, position, NULL);
      if (d > distance || *found == NULL) {
        if (!check_ability || (Player[i]->p54->p24->flags13c & ability)) {
          distance = d;
          *found = Player[i];
        }
      }
    }
  }
  return *found ? true : false;
}

struct Unk005c2250Area {
  u8 pad0[0x7c];
  u8 flags7c; // 0x7c
};
struct Unk005c2250World {
  u8 pad0[0x130];
  Unk005c2250Area *area; // 0x130
};
struct Unk005c2250Pad {
  u32 pad0;
  u32 buttons_held;    // 0x04
  u32 buttons_pressed; // 0x08
};
struct Unk005c2250Model {
  i16 id;     // 0x00
  u8 flags02; // 0x02
  u8 pad3[0x6c - 3];
};
struct Unk005c2250CharSys {
  u8 pad0[0x10];
  i32 count; // 0x10
  u8 pad14[4];
  Unk005c2250Model *models; // 0x18
};
struct Unk005c2250CharData {
  u8 pad0[4];
  u32 model_flags; // 0x04
  u8 pad8[4];
  char *file; // 0x0c
  u8 pad10[0x34 - 0x10];
  f32 bottom; // 0x34
  f32 top;    // 0x38
  u8 pad3c[0x48 - 0x3c];
};
struct Unk005c2250GameChar {
  u8 pad0[0xbc];
  f32 hover_height; // 0xbc
  u8 padc0[0x13c - 0xc0];
  u32 flags13c; // 0x13c
  u8 pad140[0x148 - 0x140];
  u32 flags148; // 0x148
  u8 pad14c[0x240 - 0x14c];
};
struct Unk005c2250CharData54 {
  u8 pad0[0x18];
  void (*move_fn)(GameObject_s *); // 0x18
};
struct Unk005c2250TerLayer {
  u32 flags;
  u32 pad4[6];
};
struct Unk005c2250AreaSave {
  u8 pad0[6];
  u8 minikit_complete; // 0x06
  u8 pad7[5];
};
struct Unk005c2250FreePlay {
  i16 id;
  i16 pad2;
};
struct Unk005c2250Block {
  u32 words[0x27];
};

WORLDINFO_s *WorldInfo_CurrentlyActive(void);
i32 Customiser_GetSlotState_00610300(i32 i);
struct Unk631c30Obj;
i32 FUN_00631c30(Unk631c30Obj *o);
i32 GetUnk0093618c(void);
void Hint_SetComplete(i32 id);
struct CollectEntry_s;
i32 InCollectList_Index(i32 id, CollectEntry_s *list, i32 count);
i32 AreaFromMiniKitID(i32 minikitId);
i32 Collection_Got(i32 id);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
i32 NewPlayerCharacter(char *object, i32 id, i32 old_id, i32 unused);
void RememberPlayerIDs(i32 a, i32 b, i32 c);
void Move_DEFAULT(GameObject_s *object);
struct GAMECHARACTERDATA_s;
extern struct GAMECHARACTERDATA_s *GCDataList;

// GLOBAL: LEGOBATMAN 0x00ab39b0
extern i32 FULLDEBUGTOGGLE;
// GLOBAL: LEGOBATMAN 0x00ab39b4
extern i32 LIFTPLAYER;
// GLOBAL: LEGOBATMAN 0x00ab39b8
extern i32 (*Player_ToggleSubCharacterFn)(GameObject_s *, i32, i32);
// GLOBAL: LEGOBATMAN 0x00ab39bc
extern void (*Player_ToggledCharacterFn)(GameObject_s *, i32);
// GLOBAL: LEGOBATMAN 0x00a97d70
extern f32 g_unk00a97d70;
// GLOBAL: LEGOBATMAN 0x0096069c
extern f32 TOGGLEHOLDTIME;
// GLOBAL: LEGOBATMAN 0x009606a0
extern f32 TOGGLEREPEATTIME;
// GLOBAL: LEGOBATMAN 0x009604fc
extern i32 LEGOCONTEXT_SUPERCARRY;
// GLOBAL: LEGOBATMAN 0x0096049c
extern i32 g_unk0096049c;
// GLOBAL: LEGOBATMAN 0x009604e0
extern i32 g_unk009604e0;
// GLOBAL: LEGOBATMAN 0x0095f738
extern u32 GAMEPAD_TOGGLELEFT;
// GLOBAL: LEGOBATMAN 0x0095f73c
extern u32 g_unk0095f73c;
// GLOBAL: LEGOBATMAN 0x0095f770
extern u32 GAMEPAD_LIFT;
// GLOBAL: LEGOBATMAN 0x00960db8
extern i32 LEGOHINT_FREEPLAYTOGGLE;
// GLOBAL: LEGOBATMAN 0x009ca950
extern i32 FreePlayModelCount;
// GLOBAL: LEGOBATMAN 0x009ca018
extern Unk005c2250FreePlay g_unk009ca018[];
// GLOBAL: LEGOBATMAN 0x00aca578
extern i32 BonusArea;
// GLOBAL: LEGOBATMAN 0x00aca594
extern u8 *g_unk00aca594;
// GLOBAL: LEGOBATMAN 0x0096274c
extern Unk005c2250TerLayer g_unk0096274c[];

// from saga-pc legoapi/players.cpp
// FUNCTION: LEGOBATMAN 0x005c2250
void Player_ToggleCharacter(GameObject_s *object, i32 direction, i32 sound) {
  f32 hold_time = object->f1234;
  Unk005c2250World *world = (Unk005c2250World *)WorldInfo_CurrentlyActive();
  i32 old_id;
  i32 left;
  i32 right;
  i32 index;
  i32 attempts;
  i32 id;
  i32 collected;
  i32 area;
  i32 allowed;
  u32 left_mask;
  u32 right_mask;
  i32 saved;
  Unk005c2250Block block;
  i32 in_freeplay;
  i32 i;

  FULLDEBUGTOGGLE = 0;
  if ((world->area != NULL && (world->area->flags7c & 0x40) &&
       Customiser_GetSlotState_00610300(0) != 2 &&
       Customiser_GetSlotState_00610300(1) != 2) ||
      g_unk00a97d70 != 0.0f || (CInfo[object->b9db].flags & 0x100) != 0 ||
      FUN_00631c30((Unk631c30Obj *)object) != 0 || object->p1158 != NULL ||
      (object->p54->p24->flags148 & 0x20000000) != 0 || FreePlay == 0) {
    return;
  }
  if ((MiniCutCam != 0 && (object->flags1fc & 0x80) &&
       !(object->flags1fc & 0x100)) ||
      object->b257 != 0 || (i32)object->p112c == GetUnk0093618c()) {
    object->f1234 = TOGGLEHOLDTIME;
    return;
  }
  if (LEGOCONTEXT_SUPERCARRY != -1 && object->b9db == LEGOCONTEXT_SUPERCARRY &&
      (object->b9d9 == 1 || object->b9d9 == 0 || object->b9d9 == 4)) {
    return;
  }
  if ((object->p54->p24->flags13c & 0x400000) && g_unk0096049c != -1 &&
      object->b9db == g_unk0096049c && object->b9e0 > 1) {
    return;
  }
  old_id = object->type15b0;
  if (direction != 0) {
    left = 0;
    right = 0;
    if (direction >= 1) {
      right = 1;
    } else {
      left = 1;
    }
  } else {
    left_mask = GAMEPAD_TOGGLELEFT;
    right_mask = g_unk0095f73c;
    if (LIFTPLAYER != 0) {
      left_mask &= ~GAMEPAD_LIFT;
      right_mask &= ~GAMEPAD_LIFT;
    }
    left = ((Unk005c2250Pad *)object->p112c)->buttons_pressed & left_mask;
    right = ((Unk005c2250Pad *)object->p112c)->buttons_pressed & right_mask;
    if (left != 0 && right != 0) {
      right = 0;
      left = 0;
    }
    if (left == 0 && right == 0 && (object->flags1fc & 0x80)) {
      left = ((Unk005c2250Pad *)object->p112c)->buttons_held & left_mask;
      right = ((Unk005c2250Pad *)object->p112c)->buttons_held & right_mask;
      if (left != 0 && right != 0) {
        right = 0;
        left = 0;
      }
      if (left == 0 && right == 0) {
        object->f1234 = TOGGLEHOLDTIME;
      } else {
        hold_time = object->f1234 - FRAMETIME;
        object->f1234 = hold_time;
        if (object->f1234 <= 0.0f) {
          object->f1234 = TOGGLEREPEATTIME;
        } else {
          right = 0;
          left = 0;
        }
      }
    }
    hold_time = object->f1234;
    if (left == 0 && right == 0) {
      return;
    }
  }
  allowed = 0;
  if (Player_ToggleSubCharacterFn != NULL &&
      Player_ToggleSubCharacterFn(object, left, sound) != 0) {
    if (object->flags1fc & 0x80) {
      Hint_SetComplete(LEGOHINT_FREEPLAYTOGGLE);
    }
    return;
  }
  for (index = 0; index < ((Unk005c2250CharSys *)g_unk00a94740)->count;
       ++index) {
    if (object->type15b0 ==
        ((Unk005c2250CharSys *)g_unk00a94740)->models[index].id) {
      break;
    }
  }
  if (index == ((Unk005c2250CharSys *)g_unk00a94740)->count) {
    return;
  }
  attempts = 0;
  do {
    if (left != 0) {
      if (--index == -1) {
        index = ((Unk005c2250CharSys *)g_unk00a94740)->count - 1;
      }
    } else if (++index == ((Unk005c2250CharSys *)g_unk00a94740)->count) {
      index = 0;
    }
    id = ((Unk005c2250CharSys *)g_unk00a94740)->models[index].id;
    ++attempts;
    if (NuStrICmp("Clown_Goon", ((Unk005c2250CharData *)CDataList)[id].file) ==
        0) {
      printf("Way-hay\n");
    }
    in_freeplay = 0;
    for (i = 0; i < FreePlayModelCount; i++) {
      if (g_unk009ca018[i].id == id) {
        in_freeplay = 1;
        break;
      }
    }
    collected = InCollectList_Index(id, NULL, 0);
    if (!(((Unk005c2250CharSys *)g_unk00a94740)->models[index].flags02 & 1)) {
      continue;
    }
    if (collected == -1 &&
        !(((Unk005c2250GameChar *)GCDataList)[id].flags13c & 0x80000000) &&
        !(((Unk005c2250GameChar *)GCDataList)[id].flags148 & 0x10) &&
        !(g_unk00aca574 != 0 && BonusArea != 0 &&
          Cheats_CheckFlags(0x100) != 0 &&
          (((Unk005c2250GameChar *)GCDataList)[id].flags148 & 0x20))) {
      continue;
    }
    if (g_unk00aca574 != 0) {
      if (!(((Unk005c2250CharData *)CDataList)[id].model_flags & 0x2000) &&
          !(BonusArea != 0 &&
            (((Unk005c2250CharData *)CDataList)[id].model_flags & 0x4000000)) &&
          !(((Unk005c2250GameChar *)GCDataList)[id].flags13c & 0x80000000) &&
          !(BonusArea != 0 && Cheats_CheckFlags(0x100) != 0 &&
            (((Unk005c2250GameChar *)GCDataList)[id].flags148 & 0x20))) {
        continue;
      }
      if (BonusArea != 0) {
        area = AreaFromMiniKitID(id);
        if (area != -1) {
          if (g_unk00aca594 == NULL ||
              ((Unk005c2250AreaSave *)g_unk00aca594)[area].minikit_complete ==
                  0) {
            continue;
          }
        } else if (!(((Unk005c2250GameChar *)GCDataList)[id].flags13c &
                     0x80000000) &&
                   !(BonusArea != 0 && Cheats_CheckFlags(0x100) != 0 &&
                     (((Unk005c2250GameChar *)GCDataList)[id].flags148 &
                      0x20))) {
          continue;
        }
        if (object->b24f >= 0 && object->b24f < 17 &&
            (g_unk0096274c[object->b24f].flags & 1) &&
            ((Unk005c2250GameChar *)GCDataList)[id].hover_height <= 0.0f) {
          continue;
        }
      }
    } else if ((((Unk005c2250CharData *)CDataList)[id].model_flags & 0x2000) ||
               (((Unk005c2250GameChar *)GCDataList)[id].flags13c & 0x40)) {
      continue;
    }
    if (BonusArea == 0 || g_unk00aca574 == 0) {
      if (!in_freeplay &&
          (((Unk005c2250GameChar *)GCDataList)[id].flags13c & 0x80000000)) {
        if (!(object->flags1fc & 0x80)) {
          continue;
        }
        if (Cheats_CheckFlags(0x100) == 0) {
          continue;
        }
      } else {
        if (!(object->flags1fc & 0x80) && collected == -1 &&
            !(((Unk005c2250GameChar *)GCDataList)[id].flags148 & 0x10)) {
          continue;
        }
        if (!(((Unk005c2250GameChar *)GCDataList)[id].flags148 & 0x10) &&
            (collected == -1 || Collection_Got(id) == 0)) {
          continue;
        }
      }
    }
    if (object->f21c != 2000000.0f && object->f224 != 2000000.0f &&
        ((Unk005c2250CharData54 *)object->p54)->move_fn != Move_DEFAULT &&
        ((Unk005c2250CharData *)CDataList)[id].top -
                ((Unk005c2250CharData *)CDataList)[id].bottom >=
            (f32)((f64)object->f224 - object->f21c)) {
      GameAudio_PlaySfx(0x45, &object->v80, 0, 0);
      continue;
    }
    allowed = 1;
  } while (attempts <= ((Unk005c2250CharSys *)g_unk00a94740)->count &&
           allowed == 0 && id != object->type15b0);
  if (attempts >= ((Unk005c2250CharSys *)g_unk00a94740)->count ||
      allowed == 0) {
    return;
  }
  if (object->flags1fc & 0x80) {
    Hint_SetComplete(LEGOHINT_FREEPLAYTOGGLE);
    if (g_unk00aca574 == 0) {
      GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
    }
  }
  saved = 0;
  if (object->b9db == g_unk009604e0 &&
      (((Unk005c2250CharData *)CDataList)[id].model_flags & 0x100000)) {
    saved = 1;
    block = *(Unk005c2250Block *)((char *)object + 0x94c);
  }
  NewPlayerCharacter((char *)object, id, old_id, 1);
  RememberPlayerIDs(0, Player[0] != NULL ? Player[0]->type15b0 : -1,
                    Player[1] != NULL ? Player[1]->type15b0 : -1);
  if (Player_ToggledCharacterFn != NULL) {
    Player_ToggledCharacterFn(object, left);
  }
  if (saved) {
    *(Unk005c2250Block *)((char *)object + 0x94c) = block;
  }
  object->f1234 = hold_time;
  if (sound != 0) {
    if (left != 0) {
      GameAudio_PlaySfx(0x34, &object->v80, 0, 0);
    } else if (right != 0) {
      GameAudio_PlaySfx(0x35, &object->v80, 0, 0);
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;
// GLOBAL: LEGOBATMAN 0x00ab3984
extern GameObject_s *player2;

struct HINT_s {
  u8 pad0[0x16];
  u8 b16; // 0x16, PlayerToggle_UpdateHint: nonzero = no toggle hint
};

// FUNCTION: LEGOBATMAN 0x005c2b40
i32 PlayerToggle_UpdateHint(HINT_s *hint) {
  if ((g_unk00960894->area != NULL && (g_unk00960894->area->flags & 0x40)) ||
      hint->b16 != 0 || FreePlay == 0 ||
      (player != NULL && (player->b1fc & 0x80) && player->p1158 != NULL) ||
      (player2 != NULL && (player2->b1fc & 0x80) && player2->p1158 != NULL))
    return 0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005c2bb0
i32 Players_BothActive() {
  if (Player[0] != 0 && (Player[0]->flags1fc & 0x80) && Player[1] != 0 &&
      (Player[1]->flags1fc & 0x80)) {
    return 1;
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00936f10
extern CHEAT_s g_unk00936f10[];
// GLOBAL: LEGOBATMAN 0x00960b08
extern i32 g_unk00960b08;
// GLOBAL: LEGOBATMAN 0x00960674
extern i32 g_unk00960674;
// GLOBAL: LEGOBATMAN 0x00960678
extern i32 g_unk00960678;

i32 Cheat_IsOn(CHEAT_s *cheat);

unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);

struct Unk_GameObject1144 {
  u8 pad0[0x14];
  u8 flags14; // 0x14
};

// GLOBAL: LEGOBATMAN 0x00960b10
extern i32 g_unk00960b10;

// FUNCTION: LEGOBATMAN 0x005c2be0
i32 Player_HasInvincibility(GameObject_s *object) {
  if (Cheats_CheckFlags(0x80) != 0)
    return 1;
  if (object != 0 && object->f1278 > 0.0f)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005c2c20
i32 Player_HasFastBuild(GameObject_s *player) {
  if (Cheats_CheckFlags(0x4000) != 0)
    return 1;
  if (player != 0 && player->f1278 > 0.0f)
    return 1;
  return (player->p54->p24->b150 >> 1) & 1;
}

// FUNCTION: LEGOBATMAN 0x005c2c70
i32 Player_HasDeflectBolts(GameObject_s *object) {
  if (Cheats_CheckFlags(0x80000) != 0)
    return 1;
  if (object->p1144 != 0 && (object->p1144->flags14 & 4) &&
      g_unk00960b10 != 0 && Cheat_IsOn(&g_unk00936f10[g_unk00960b10]))
    return 1;
  if (object->f1278 > 0.0f)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005c2ce0
i32 Player_HasDoubleBoltDamage(GameObject_s *object) {
  if (Cheats_CheckFlags(2) != 0)
    return 1;
  if (object != 0 && object->f1278 > 0.0f)
    return 1;
  return 0;
}

typedef struct BOLT_s {
  u8 pad0[0xf0];
  unsigned __int64 flags; // 0xf0
} BOLT_s;

// FUNCTION: LEGOBATMAN 0x005c2d10
i32 Player_HasDoubleBoltDamage_FromBolt(BOLT_s *bolt) {
  i32 player;
  if (bolt->flags & 1)
    player = 0;
  else if (bolt->flags & 2)
    player = 1;
  else
    return 0;
  return Player_HasDoubleBoltDamage(Player[player]);
}

// FUNCTION: LEGOBATMAN 0x005c2d90
i32 Player_HasDoubleWeaponDamage(GameObject_s *object) {
  if (Cheats_CheckFlags(0x400) != 0)
    return 1;
  if (object != 0 && object->f1278 > 0.0f)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005c2dd0
i32 Player_HasFastDig(GameObject_s *object) {
  if (Cheats_CheckFlags(0x8000000) != 0)
    return 1;
  if (object != 0 && object->f1278 > 0.0f)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005c2e10
i32 Player_HasFastMech(GameObject_s *object) {
  if (Cheats_CheckFlags(0x10000000) != 0)
    return 1;
  if (object != 0 && object->f1278 > 0.0f)
    return 1;
  return 0;
}

float NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x005c2e50
i32 ActivePlayerInRange(nuvec_s *position, float range_squared,
                        float *distance_squared) {
  f32 distance;
  i32 i;
  for (i = 0; i < 8; i++) {
    if (Player[i] != 0 && (Player[i]->flags1fc & 0x80) &&
        (distance = NuVecDistSqr(&Player[i]->v80, position, 0)) <
            range_squared) {
      if (distance_squared != 0)
        *distance_squared = distance;
      return 1;
    }
  }
  return 0;
}

// Mac: GAMECHARACTERDATA_s, 0x240 bytes. CanPullLevers gates on flags13c
// bit 4; AvailableToPlayer tests flags13c bit 31 and the weapon byte.
typedef struct GAMECHARACTERDATA_s {
  u8 pad0[0x13c];
  u32 flags13c; // 0x13c
  u8 pad140[0x22b - 0x140];
  i8 weapon22b; // 0x22b
  u8 pad22c[0x240 - 0x22c];
} GCDATA;

// GLOBAL: LEGOBATMAN 0x00acb82c
extern GCDATA *GCDataList;

i32 InStory(void);
i32 Suits_CollectedFlags(u32 flags);

// FUNCTION: LEGOBATMAN 0x005c2ed0
i32 AvailableToPlayer(u32 character_flags, u32 ability_flags, u32 flags1144,
                      i32 weapon, i32 (*fn)(GAMECHARACTERDATA_s *),
                      i32 require_all) {
  i32 i;
  for (i = 0; i < 8; i++) {
    GameObject_s *obj = Player[i];
    Unk_GameObject54 *cd;
    if (obj == NULL || (cd = obj->p54) == NULL)
      continue;
    if (flags1144 != 0) {
      if (obj->p1144 != NULL &&
          (*(u32 *)&obj->p1144->flags14 & flags1144) == flags1144) {
        if (!require_all)
          return 1;
      } else if (require_all)
        continue;
    }
    if (character_flags != 0) {
      if ((cd->model_flags & character_flags) == character_flags) {
        if (!require_all)
          return 1;
      } else if (require_all)
        continue;
    }
    if (ability_flags != 0) {
      if ((cd->p24->flags13c & ability_flags) == ability_flags) {
        if (!require_all)
          return 1;
      } else if (require_all)
        continue;
    }
    if (weapon != -1) {
      if (((GCDATA *)cd->p24)->weapon22b == weapon) {
        if (!require_all)
          return 1;
      } else if (require_all)
        continue;
    }
    if (fn != NULL) {
      if (fn((GCDATA *)cd->p24))
        return 1;
    } else if (require_all)
      return 1;
  }
  if (!InStory()) {
    for (i = 0; i < g_unk00a94740->count; i++) {
      if (g_unk00a94740->character_entry[i] == -1)
        continue;
      if ((GCDataList[i].flags13c & 0x80000000) && !Cheats_CheckFlags(0x100))
        continue;
      if (flags1144 != 0) {
        if (Suits_CollectedFlags(flags1144)) {
          if (!require_all)
            return 1;
        } else if (require_all)
          continue;
      }
      if (character_flags != 0) {
        if ((CDataList[i].model_flags & character_flags) == character_flags) {
          if (!require_all)
            return 1;
        } else if (require_all)
          continue;
      }
      if (ability_flags != 0) {
        if ((GCDataList[i].flags13c & ability_flags) == ability_flags) {
          if (!require_all)
            return 1;
        } else if (require_all)
          continue;
      }
      if (weapon != -1) {
        if (GCDataList[i].weapon22b == weapon) {
          if (!require_all)
            return 1;
        } else if (require_all)
          continue;
      }
      if (fn != NULL) {
        if (fn(&GCDataList[i]))
          return 1;
      } else if (require_all)
        return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005c30e0
i32 GetMaxHitPoints(GameObject_s *obj) {
  if (obj->b24c != -1 && g_unk00960b08 != -1 &&
      Cheat_IsOn(&g_unk00936f10[g_unk00960b08]))
    return g_unk00960678;
  return g_unk00960674;
}

// FUNCTION: LEGOBATMAN 0x005c3120
void SetHitPoints(GameObject_s *obj, i32 hp) {
  obj->current_hp = (u8)hp;
  if ((i8)hp > (i32)(u32)obj->hitpoints) {
    obj->current_hp = obj->hitpoints;
  }
}

// FUNCTION: LEGOBATMAN 0x005c3150
void Players_UpdateHitPoints(void) {
  i32 maxhp;
  i32 i;
  if (g_unk00960b08 != -1 && Cheat_IsOn(&g_unk00936f10[g_unk00960b08]))
    maxhp = g_unk00960678;
  else
    maxhp = g_unk00960674;
  for (i = 0; i < 8; i++) {
    if (Player[i] != 0) {
      if (maxhp > Player[i]->hitpoints)
        Player[i]->current_hp =
            Player[i]->current_hp * maxhp / Player[i]->hitpoints;
      Player[i]->hitpoints = (u8)maxhp;
      if (Player[i]->current_hp > Player[i]->hitpoints)
        Player[i]->current_hp = Player[i]->hitpoints;
    }
  }
}

struct GAMEMESSAGE_s {
  u8 pad000[0x101];
  i8 player; // 0x101, 0/1 = that player's pad, else all players
};

// 0x60 bytes per player; only the pad pointer is evidenced.
struct Unk00a96388 {
  nupad_s *pad; // 0x00
  u8 pad04[0x60 - 4];
};

// GLOBAL: LEGOBATMAN 0x00a96388
extern Unk00a96388 g_unk00a96388[];

void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 flags);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 flags);

// FUNCTION: LEGOBATMAN 0x005c32c0
void LoseHP_EndDelay(GAMEMESSAGE_s *message) {
  i8 player = message->player;
  if (player != 0 && player != 1)
    NewRumbleAllPlayers(0.0f, 0.0f, 1, 0);
  else
    NewBuzzFrames(g_unk00a96388[player].pad, 1, 0);
}

// Mac: struct HEARTPOS (0x18 bytes: the heart LoseHitPoints sends flying).
typedef struct HEARTPOS_s {
  u32 pad00[3];
  f32 scale; // 0x0c
  u32 pad10;
  i32 index; // 0x14, into WORLD->lev_objs
} HEARTPOS;

// GLOBAL: LEGOBATMAN 0x00960c98
extern ADDGAMEMSG AddGameMsg_Default;
// GLOBAL: LEGOBATMAN 0x009cca6c
extern f32 g_unk009cca6c;
// GLOBAL: LEGOBATMAN 0x00943808
extern f32 STATSPOSY;
// GLOBAL: LEGOBATMAN 0x0094380c
extern f32 g_unk0094380c;
// GLOBAL: LEGOBATMAN 0x009606a4
extern f32 PANEL_HITPOINTSX;
// GLOBAL: LEGOBATMAN 0x009606a8
extern f32 PANEL_HEARTY;
// GLOBAL: LEGOBATMAN 0x009606ac
extern f32 HEARTSIZE;
// GLOBAL: LEGOBATMAN 0x009606b8
extern f32 BOSSHEARTY;
// GLOBAL: LEGOBATMAN 0x009606bc
extern f32 BOSSHEARTSIZE;
// GLOBAL: LEGOBATMAN 0x00960710
extern f32 LOSEHEARTMSGTIME;
// GLOBAL: LEGOBATMAN 0x00960714
extern f32 LOSEHEARTMSGSCALE2;
// GLOBAL: LEGOBATMAN 0x00ab39c4
extern GameObject_s *drawbosshitpoints;
// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 Paused;
// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOBATMAN 0x00960308
extern i32 pause_i_pad;

void *AddGameMsg(ADDGAMEMSG *message);
i32 CanDrawCoins(WORLDINFO_s *world);
i32 DrawHitPoints(GameObject_s *obj, f32 x, f32 y, f32 size, f32 a, i32 type,
                  f32 scale, i32 b, HEARTPOS *pos);

// FUNCTION: LEGOBATMAN 0x005c3310
void LoseHitPoints(GameObject_s *obj, i32 count) {
  ADDGAMEMSG msg;
  HEARTPOS heart;
  HEARTPOS *pos;
  f32 bob, x, y, size, scale, delay;
  i32 coins, type, player;

  if (count < 1)
    return;
  delay = 0.0f;
  msg = AddGameMsg_Default;
  bob = g_unk0094380c;
  bob += (STATSPOSY - g_unk0094380c) *
         NuSinApprox((i32)(g_unk009cca6c * 16384.0f));
  coins = CanDrawCoins(WORLD);
  heart.index = -1;
  if (obj == Player[0] && (obj->flags1fc & 0x80)) {
    player = 0;
    x = -PANEL_HITPOINTSX;
    pos = &heart;
    type = 2;
    y = coins ? bob : PANEL_HEARTY + bob;
    size = HEARTSIZE;
    scale = 1.0f;
    if (Paused && pause_i_pad != player)
      scale = 0.5f;
  } else if (obj == Player[1] && (obj->flags1fc & 0x80)) {
    player = 1;
    x = PANEL_HITPOINTSX;
    pos = &heart;
    type = 8;
    y = coins ? bob : PANEL_HEARTY + bob;
    size = HEARTSIZE;
    scale = 1.0f;
    if (Paused && pause_i_pad != player)
      scale = 0.5f;
  } else if ((obj->flags140c & 0x80000000) && obj == drawbosshitpoints) {
    x = 0.0f;
    pos = &heart;
    type = 0;
    y = BOSSHEARTY;
    size = BOSSHEARTSIZE;
    scale = 1.0f;
    player = -1;
  } else {
    pos = NULL;
  }
  for (; count > 0; count--) {
    if (obj->current_hp <= 0)
      return;
    if (pos != NULL) {
      if (DrawHitPoints(obj, x, y, size, 1.0f, type, scale, 1, pos) == 2) {
        void *gm;
        msg.p28 = (u8 *)&WORLD->lev_objs[pos->index];
        msg.position = pos;
        msg.scale = pos->scale;
        msg.target_scale = LOSEHEARTMSGSCALE2 * pos->scale;
        msg.flags = 0x1c020;
        msg.alpha = 0x80;
        msg.duration = LOSEHEARTMSGTIME;
        msg.end_fn = LoseHP_EndDelay;
        msg.delay = delay;
        msg.player = player;
        gm = AddGameMsg(&msg);
        if (gm != NULL && delay == 0.0f)
          LoseHP_EndDelay((GAMEMESSAGE_s *)gm);
        delay += 0.1f;
      }
    }
    obj->current_hp--;
  }
}

// FUNCTION: LEGOBATMAN 0x005c35b0
i32 CanPullLeversUnk005c35b0(i32 character_id) {
  if (GCDataList[character_id].flags13c & 0x10)
    return 0;
  return CanPullLevers(character_id) != 0;
}

// GLOBAL: LEGOBATMAN 0x00ab08ac
extern STATUSCOLLECT_s *Game_CompletionSave;
// GLOBAL: LEGOBATMAN 0x00ab39c0
extern i32 g_unk00ab39c0;

// The two customisable character ids (saga CharacterCustomiser).
// GLOBAL: LEGOBATMAN 0x00acad34
extern Unk00acad34 *g_unk00acad34;

// saga misc/supportall.cpp body (player, 100% flag, customiser ids) behind
// one more Batman global; Mac file order puts SuperWeirdo here.
// FUNCTION: LEGOBATMAN 0x005c35e0
i32 SuperWeirdo(GameObject_s *object) {
  if (g_unk00ab39c0 != 0 && (object->b1fc & 0x80) &&
      Game_CompletionSave != NULL && (Game_CompletionSave->flags & 1) &&
      g_unk00acad34 != NULL &&
      (object->type15b0 == g_unk00acad34->id_weirdo1 ||
       object->type15b0 == g_unk00acad34->id_weirdo2))
    return 1;
  return 0;
}

extern "C" void *NuSpecialGetMtl(nuhspecial_s *special, int index);

struct IDMTL_s {
  u8 pad0[0x74];
  u16 tid; // 0x74
};

struct VuVec;
struct numtl_s;

struct IDVEC_s {
  f32 x, y, z, w;
};

struct __declspec(align(16)) IDVEC2_s {
  f32 x, y, z, w;
};
struct IDSub0 {
  f32 Unk00401e97();
  u8 pad[0x10];
};
struct InteractiveDisplay {
  void Unk005c6df0(f32 *pos, f32 *target);
  static void *GetFirstSpecialMaterial(nugscn_s *scene, char *name);
  void RenderRectangle(VuVec const &pos, f32 width, f32 height,
                       u32 const &colour, numtl_s *mtl, f32 depth) const;
  void RenderSquare(VuVec const &pos, f32 size, u32 const &colour, numtl_s *mtl,
                    f32 depth) const;
  i32 Unk005c3ed0(WORLDINFO_s *world);
  void UpdateWhiteNoise(f32 dt);
  void RenderWhiteNoise(f32 alpha) const;
  void UpdateInGameSurfaceData();

  // vtable 0x0085d75c, see src/batman/unk_004f6ca0.cpp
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
  virtual void Update(f32 dt);                                             // 10
  virtual void Render();                                                   // 11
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

  void UpdateBackgroundAlpha(f32 dt);
  void *GetCharacterIconMaterial(WORLDINFO_s *world, i32 character,
                                 i32 alt) const;
  void Unk005c5e50(i32 slot, f32 x, f32 y, f32 depth, f32 h, i32 frame,
                   f32 alpha, f32 alpha2, i32 u0, i32 u1);
  i32 RenderText(char *str, f32 *pos, f32 lh, i32 p5, u8 p6, u8 p7, u8 p8,
                 u8 p9, u8 wrap, i32 nodraw);
  void Unk005c5070(f32 *c, f32 r, i32 p4, i32 segs, void *mtl, u32 colour);
  void RenderSolidCircle(IDVEC2_s *c, f32 r, i32 segs, void *mtl, u32 colour);
  void Unk005c5660(f32 *pts, i32 count, i32 p3, f32 width, f32 p5, void *mtl,
                   u32 colour, i32 closed, i32 aspect, f32 *cap_a, f32 *cap_b);
  void Unk005c7400(f32 *a, f32 *b, f32 f, i32 c, void *d, f32 *e, f32 *g);
  void *GetFrameMaterial(WORLDINFO_s *world, i32 index) const;
  void Unk005c3f20(const IDVEC_s &v);
  static const char *Unk005c3f50();
  char *Unk005c3f60();
  IDMTL_s *Unk005c3f70() const;
  char *Unk005c3f80();
  void RenderStrobePattern();
  void RenderInterlacePattern();
  void RenderOverlay();
  void RenderBackground(u8 p2, u8 p3, u8 p4, numtl_s *mtl);
  u8 Unk005c3f90() const;
  void Unk005c47e0(IDVEC2_s *pos, IDVEC2_s *size, u32 colour, numtl_s *mtl,
                   f32 depth, i32 flag) const;
  void RenderRectangle(IDVEC2_s *pos, f32 a, f32 b, u32 *colour, numtl_s *mtl,
                       f32 depth) const;
  void Unk005c3fd0(void *a, void *b);
  __declspec(noinline) void Unk005c45a0(f32 x, f32 y, f32 z) const;

  u8 pad4[0x10 - 4];
  char level_name[0x40];      // 0x010
  char transition_name[0x40]; // 0x050
  nuhspecial_s special90;     // 0x090
  f32 f9c;                    // 0x09c
  f32 fa0;                    // 0x0a0
  u8 pad0a4[0xb0 - 0xa4];
  f32 vb0[4];    // 0x0b0
  f32 vc0[4];    // 0x0c0
  IDSub0 sub0d0; // 0x0d0
  f32 e0[4];     // 0x0e0
  f32 f0[4];     // 0x0f0
  IDVEC_s v100;  // 0x100
  f32 v110[4];   // 0x110
  f32 m120[16];  // 0x120
  f32 m160[16];  // 0x160
  f32 f1a0;      // 0x1a0
  u8 pad1a4[0x1b0 - 0x1a4];
  f32 v1b0[4];               // 0x1b0
  f32 v1c0[4];               // 0x1c0
  f32 v1d0[4];               // 0x1d0
  f32 v1e0[4];               // 0x1e0
  f32 v1f0[4];               // 0x1f0
  IDVEC_s v200;              // 0x200
  IDVEC_s v210;              // 0x210
  f32 f220;                  // 0x220
  i32 i224;                  // 0x224
  i32 i228;                  // 0x228
  f32 f22c;                  // 0x22c
  i32 i230;                  // 0x230
  f32 f234;                  // 0x234
  f32 f238;                  // 0x238, strobe phase
  char texture_name_a[0x40]; // 0x23c
  char texture_name_b[0x40]; // 0x27c
  IDMTL_s *mtl_a;            // 0x2bc
  IDMTL_s *mtl_b;            // 0x2c0
  IDMTL_s *interlace_mtl;    // 0x2c4
  IDMTL_s *strobe_mtl;       // 0x2c8
  IDMTL_s *white_noise_mtl;  // 0x2cc
  u16 noise[50];             // 0x2d0
  f32 f334;                  // 0x334
  f32 f338;                  // 0x338
  i32 i33c;                  // 0x33c
};

struct IDWorldScene_s {
  u8 pad0[0x140];
  nugscn_s *scene; // 0x140
};

i32 NuSpecialExistsFn(nuhspecial_s *sp);

// FUNCTION: LEGOBATMAN 0x005c3ed0
i32 InteractiveDisplay::Unk005c3ed0(WORLDINFO_s *world) {
  nuhspecial_s *sp = &special90;
  if (!NuSpecialExistsFn(sp) || ((IDWorldScene_s *)world)->scene != sp->scene) {
    if (!NuSpecialFind(((IDWorldScene_s *)world)->scene, sp, transition_name,
                       1))
      return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005c4080
void *InteractiveDisplay::GetFirstSpecialMaterial(nugscn_s *scene, char *name) {
  nuhspecial_s special;
  NuSpecialFind(scene, &special, name, 0);
  return NuSpecialGetMtl(&special, 0);
}

class DynamicTextureManager {
public:
  u16 Unk0067aae0(char *name, WORLDINFO_s *world);
};

// GLOBAL: LEGOBATMAN 0x00ad2d78
extern DynamicTextureManager g_unk00ad2d78;

void NuMtlUpdate(IDMTL_s *mtl);

// FUNCTION: LEGOBATMAN 0x005c3f20
void InteractiveDisplay::Unk005c3f20(const IDVEC_s &v) {
  v100.x = v.x;
  v100.y = v.y;
  v100.z = v.z;
  v100.w = v.w;
}

// FUNCTION: LEGOBATMAN 0x005c3f50
const char *InteractiveDisplay::Unk005c3f50() {
  return "stuff/interactivedisplay/common/interlacepattern";
}

// FUNCTION: LEGOBATMAN 0x005c3f60
char *InteractiveDisplay::Unk005c3f60() { return texture_name_a; }

// FUNCTION: LEGOBATMAN 0x005c3f70
IDMTL_s *InteractiveDisplay::Unk005c3f70() const { return mtl_a; }

// FUNCTION: LEGOBATMAN 0x005c3f80
char *InteractiveDisplay::Unk005c3f80() { return texture_name_b; }

// FUNCTION: LEGOBATMAN 0x005c3f90
u8 InteractiveDisplay::Unk005c3f90() const { return (u8)(f234 * 128.0f); }

void Unk00716660(void *a, void *b, i32 c, i32 d);

// FUNCTION: LEGOBATMAN 0x005c3fd0
void InteractiveDisplay::Unk005c3fd0(void *a, void *b) {
  Unk00716660(a, b, 1, 0);
}

// FUNCTION: LEGOBATMAN 0x005c3ff0
void InteractiveDisplay::DumpLevel(WORLDINFO_s *world) {
  if (NuStrICmp((char *)world, level_name) == 0) {
    if (GetUsesInterlacePattern() && interlace_mtl != 0) {
      interlace_mtl->tid = 0;
      NuMtlUpdate(interlace_mtl);
    }
    if (mtl_a != 0) {
      mtl_a->tid = 0;
      NuMtlUpdate(mtl_a);
    }
    if (mtl_b != 0) {
      mtl_b->tid = 0;
      NuMtlUpdate(mtl_b);
    }
    i228 = 0;
  }
}

extern WORLDINFO_s *WORLD;

unsigned int NuRandInt(void);

void NuCameraTransformScreenClip(NUVEC *screen, NUVEC *world, i32 count,
                                 NUMTX *matrix);

struct IDProj {
  u32 pad0[0x9c / 4];
  f32 f9c, fa0;
  u32 pad1[3];
  f32 pos[3];
  u32 pad2;
  f32 c[3];
  u32 pad3;
  f32 d[3];
  u32 pad4;
  f32 e[3];
  u32 pad5;
  f32 fallback[4];
  u32 pad6[4];
  f32 g[3];
  u32 pad7[0x94 / 4];
  f32 pos2[3];
  u32 pad8;
  f32 c2[3];
  u32 pad9;
  f32 d2[3];
  u32 pad10;
  f32 e2[3];
  u32 pad11;
  f32 g2[3];
  void Unk005c40b0(f32 *out, f32 *in);
  void Unk005c4310(f32 *out, f32 x, f32 y, f32 z);
  void Unk005c4550(f32 *screen, f32 x, f32 y, f32 z);
};

f32 NuVecNorm(nuvec_s *out, nuvec_s *v);

// FUNCTION: LEGOBATMAN 0x005c40b0
void IDProj::Unk005c40b0(f32 *out, f32 *in) {
  f32 len = e[0] * e[0] + e[1] * e[1] + e[2] * e[2];
  if (f9c != 0.0f && fa0 != 0.0f && len != 0.0f) {
    __declspec(align(16)) f32 v[4];
    __declspec(align(16)) f32 p[4];
    __declspec(align(16)) f32 a[4];
    NuVecScaleInline(v, d, in[1]);
    NuVecScaleInline(a, c, in[0]);
    NuVecAddInline(p, a, v);
    NuVecSubInline(v, g, p);
    NuVecNorm(v, v);
    f32 inv = 1.0f / NuVecDotInline(v, e);
    NuVecScaleInline(v, v, inv);
    __declspec(align(16)) f32 r[4];
    NuVecAddInline(r, pos, p);
    out[0] = r[0];
    out[1] = r[1];
    out[2] = r[2];
    out[3] = r[3];
    f32 f = (f64)0.05f + in[2] * (f64)0.05f;
    __declspec(align(16)) f32 q[4];
    NuVecScaleInline(q, v, f);
    NuVecAddInline(out, out, q);
    out[3] = 1.0f;
    return;
  }
  out[0] = fallback[0];
  out[1] = fallback[1];
  out[2] = fallback[2];
  out[3] = fallback[3];
}

// GLOBAL: LEGOBATMAN 0x00960820
extern f32 g_unk00960820[4];

// FUNCTION: LEGOBATMAN 0x005c4310
void IDProj::Unk005c4310(f32 *out, f32 x, f32 y, f32 z) {
  f32 len = e[0] * e[0] + e[1] * e[1] + e[2] * e[2];
  if (f9c != 0.0f && fa0 != 0.0f && len != 0.0f) {
    __declspec(align(16)) f32 v[4];
    __declspec(align(16)) f32 p[4];
    __declspec(align(16)) f32 a[4];
    NuVecScaleInline(v, d2, y);
    NuVecScaleInline(a, c2, x);
    NuVecAddInline(p, a, v);
    NuVecSubInline(v, g2, p);
    NuVecNorm(v, v);
    f32 inv = 1.0f / NuVecDotInline(v, e2);
    NuVecScaleInline(v, v, inv);
    NuVecAddInline(a, pos2, p);
    out[3] = a[3];
    f32 f = (f64)0.05f + z * (f64)0.05f;
    NuVecScaleInline(p, v, f);
    NuVecAddInline(out, p, a);
    return;
  }
  out[0] = g_unk00960820[0];
  out[1] = g_unk00960820[1];
  out[2] = g_unk00960820[2];
  out[3] = g_unk00960820[3];
}

// FUNCTION: LEGOBATMAN 0x005c4550
void IDProj::Unk005c4550(f32 *screen, f32 x, f32 y, f32 z) {
  __declspec(align(16)) f32 out[4];
  __declspec(align(16)) f32 in[4];
  in[0] = x;
  in[1] = y;
  in[2] = z;
  in[3] = 1.0f;
  Unk005c40b0(out, in);
  NuCameraTransformScreenClip(screen, out, 1, 0);
}

void __stdcall FUN_005c4310(f32 *out, f32 x, f32 y, f32 z);

// FUNCTION: LEGOBATMAN 0x005c45a0
void InteractiveDisplay::Unk005c45a0(f32 x, f32 y, f32 z) const {
  __declspec(align(16)) f32 out[4];
  FUN_005c4310(out, x, y, z);
  (*g_unk029dcd34)->x = out[0];
  (*g_unk029dcd34)->y = out[1];
  (*g_unk029dcd34)->z = out[2];
  (*g_unk029dcd34)++;
  g_unk029dcd38++;
}

// FUNCTION: LEGOBATMAN 0x005c4610
int FUN_005c4610(float *a, float *b) {
  __declspec(align(16)) float d[4];
  d[0] = b[0] - a[0];
  d[1] = b[1] - a[1];
  d[2] = b[2] - a[2];
  d[3] = b[3] - a[3];
  if (a[0] > 1.0f || a[1] > 1.0f || b[0] < 0.0f || b[1] < 0.0f)
    return 1;
  if (b[0] > 1.0f) {
    b[0] = 1.0f;
    b[2] = (1.0f - a[0]) * d[2] / d[0] + a[2];
  }
  if (b[1] > 1.0f) {
    b[1] = 1.0f;
    b[3] = (1.0f - a[1]) * d[3] / d[1] + a[3];
  }
  if (a[0] < 0.0f) {
    a[0] = 0.0f;
    a[2] = b[2] - b[0] * d[2] / d[0];
  }
  if (a[1] < 0.0f) {
    a[1] = 0.0f;
    a[3] = b[3] - b[1] * d[3] / d[1];
  }
  return 0;
}

// STUB: LEGOBATMAN 0x005c4740
void Unk_RotateScaledAround(f32 *v, f32 *c, i32 angle, f32 k) {
  v[0] -= c[0];
  v[1] -= c[1];
  v[0] *= k;
  f32 xk = v[0];
  f32 a = NuSinApprox(angle + 0x4000);
  f32 b = NuSinApprox(angle);
  f32 nx = xk * a - v[1] * b;
  v[1] = v[0] * b + v[1] * a;
  v[0] = nx / k;
  v[0] = v[0] + c[0];
  v[1] = v[1] + c[1];
}

// GLOBAL: LEGOBATMAN 0x00960870
extern f32 g_unk00960870[4];

void FUN_006f5cc0(i32 a, i32 b, void *c, void *d);
void NuPrimFlushCount2(void);

struct IDV4 {
  f32 x, y, z, w;
};

// Mac: RenderRectangle too; make match cannot tell a call to it from 0x5c4b20.
// FUNCTION: LEGOBATMAN 0x005c47e0
void InteractiveDisplay::Unk005c47e0(IDVEC2_s *pos, IDVEC2_s *size, u32 colour,
                                     numtl_s *mtl, f32 depth, i32 flag) const {
  IDVEC2_s a = *pos;
  IDVEC2_s b = *size;
  IDVEC2_s p0, p2;
  IDVEC2_s center, ah, bh;
  f32 m[16];
  p0.x = a.x;
  p0.y = b.y;
  p0.z = a.z;
  p0.w = b.w;
  p2.x = b.x;
  p2.y = a.y;
  p2.z = b.z;
  p2.w = a.w;
  bh.x = b.x * 0.5;
  bh.y = b.y * 0.5;
  ah.x = a.x * 0.5;
  ah.y = a.y * 0.5;
  center.x = ah.x + bh.x;
  center.y = ah.y + bh.y;
  center.z = center.w = 0.0f;
  if (flag) {
    f32 k = GetDisplayAspectRatio();
    Unk_RotateScaledAround(&a.x, &center.x, flag, k);
    Unk_RotateScaledAround(&b.x, &center.x, flag, k);
    Unk_RotateScaledAround(&p0.x, &center.x, flag, k);
    Unk_RotateScaledAround(&p2.x, &center.x, flag, k);
  } else {
    if (FUN_005c4610(&a.x, &b.x))
      return;
    p0.x = a.x;
    p0.y = b.y;
    p2.x = b.x;
    p2.y = a.y;
  }
  NuMtxCopyInline(m, (f32 *)((char *)this + 0x160));
  FUN_006f5cc0(0xc, 7, mtl, m);
  NuPrim2DAddUVInline(a.z, a.w);
  NuPrim2DAddCLR(colour);
  Unk005c45a0(a.x, a.y, depth);
  NuPrim2DAddUVInline(b.z, a.w);
  NuPrim2DAddCLR(colour);
  Unk005c45a0(p2.x, p2.y, depth);
  NuPrim2DAddUVInline(a.z, b.w);
  NuPrim2DAddCLR(colour);
  Unk005c45a0(p0.x, p0.y, depth);
  NuPrim2DAddUVInline(b.z, a.w);
  NuPrim2DAddCLR(colour);
  Unk005c45a0(p2.x, p2.y, depth);
  NuPrim2DAddUVInline(b.z, b.w);
  NuPrim2DAddCLR(colour);
  Unk005c45a0(b.x, b.y, depth);
  NuPrim2DAddUVInline(a.z, b.w);
  NuPrim2DAddCLR(colour);
  Unk005c45a0(p0.x, p0.y, depth);
  NuPrimFlushCount2();
}

// FUNCTION: LEGOBATMAN 0x005c4b20
void InteractiveDisplay::RenderRectangle(IDVEC2_s *pos, f32 a, f32 b,
                                         u32 *colour, numtl_s *mtl,
                                         f32 depth) const {
  f64 width = g_unk00960870[0];
  __declspec(align(16)) IDV4 e = *(IDV4 *)g_unk00960870;
  IDVEC2_s *centre = pos;
  f32 k = width / GetDisplayAspectRatio();
  e.x = k * a;
  e.y = e.y * b;
  __declspec(align(16)) IDV4 half;
  half.x = e.x * 0.5;
  half.y = e.y * 0.5;
  __declspec(align(16)) IDV4 min;
  min.x = centre->x - half.x;
  min.y = centre->y - half.y;
  min.z = min.w = 0.0f;
  half.x = e.x * 0.5;
  half.y = e.y * 0.5;
  e.x = centre->x + half.x;
  e.y = centre->y + half.y;
  e.z = e.w = 1.0f;
  Unk005c47e0((IDVEC2_s *)&min, (IDVEC2_s *)&e, *colour, mtl, depth, 0);
}

// Mac: class VuVec; the clipper's operators (xyz only).
struct __declspec(align(16)) ClipVec {
  f32 x, y, z, w;
  ClipVec operator-(const ClipVec &o) const {
    ClipVec r;
    r.x = x - o.x;
    r.y = y - o.y;
    r.z = z - o.z;
    return r;
  }
  ClipVec operator*(f32 s) const {
    ClipVec r;
    r.x = x * s;
    r.y = y * s;
    r.z = z * s;
    return r;
  }
  ClipVec operator/(f32 s) const {
    ClipVec r;
    f32 inv = 1.0f / s;
    r.x = x * inv;
    r.y = y * inv;
    r.z = z * inv;
    return r;
  }
  ClipVec operator+(const ClipVec &o) const {
    ClipVec r;
    r.x = o.x + x;
    r.y = o.y + y;
    r.z = o.z + z;
    return r;
  }
  ClipVec &operator=(const ClipVec &o) {
    x = o.x;
    y = o.y;
    z = o.z;
    w = o.w;
    return *this;
  }
};

// STUB: LEGOBATMAN 0x005c4c60
i32 FUN_005c4c60(f32 *pa, f32 *pb) {
  ClipVec &a = *(ClipVec *)pa;
  ClipVec &b = *(ClipVec *)pb;
  ClipVec d;
  d.x = b.x - a.x;
  d.y = b.y - a.y;
  d.z = b.z - a.z;
  if ((a.x > 1.0f && b.x > 1.0f) || (a.y > 1.0f && b.y > 1.0f) ||
      (a.x < 0.0f && b.x < 0.0f) || (a.y < 0.0f && b.y < 0.0f)) {
    return 1;
  }
  if (a.y >= 0.0f && b.y < 0.0f) {
    b = d * (0.0f - a.y) / d.y + a;
    return 2;
  }
  if (b.y >= 0.0f && a.y < 0.0f) {
    a = d * (0.0f - b.y) / (a.y - b.y) + b;
    return 2;
  }
  if (a.y <= 1.0f && b.y > 1.0f) {
    b = a + d * (1.0f - a.y) / d.y;
    return 2;
  }
  if (b.y <= 1.0f && a.y > 1.0f) {
    a = b + d * (1.0f - b.y) / (a.y - b.y);
    return 2;
  }
  if (a.x >= 0.0f && b.x < 0.0f) {
    b = a + d * (0.0f - a.x) / d.x;
    return 2;
  }
  if (b.x >= 0.0f && a.x < 0.0f) {
    a = b + d * (0.0f - b.x) / (a.x - b.x);
    return 2;
  }
  if (a.x <= 1.0f && b.x > 1.0f) {
    b = a + d * (1.0f - a.x) / d.x;
    return 2;
  }
  if (b.x <= 1.0f && a.x > 1.0f) {
    a = b + d * (1.0f - b.x) / (a.x - b.x);
    return 2;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005c5070
void InteractiveDisplay::Unk005c5070(f32 *c, f32 r, i32 p4, i32 segs, void *mtl,
                                     u32 colour) {
  if (!(r <= 0.0f)) {
    i32 step = 0x10000 / segs;
    FUN_006f5cc0(0xe, 5, mtl, (char *)this + 0x160);
    i32 a = 0;
    i32 b = step;
    do {
      __declspec(align(16)) f32 p[4];
      f32 q[4];
      p[0] = c[0];
      p[1] = c[1];
      p[2] = c[2];
      p[3] = c[3];
      q[0] = c[0];
      q[1] = c[1];
      q[2] = c[2];
      q[3] = c[3];
      p[0] = (f64)(NuSinApprox((0x4000 - step) + b) * r) /
                 GetDisplayAspectRatio() +
             p[0];
      p[1] = NuSinApprox(a) * r + p[1];
      q[0] =
          (f64)(NuSinApprox(b + 0x4000) * r) / GetDisplayAspectRatio() + q[0];
      q[1] = NuSinApprox(b) * r + q[1];
      if (FUN_005c4c60(p, q) != 1) {
        NuPrim2DAddCLR(colour);
        Unk005c45a0(p[0], p[1], f22c);
        NuPrim2DAddCLR(colour);
        Unk005c45a0(q[0], q[1], f22c);
      }
      a += step;
      b += step;
    } while (a < 0x10000);
    NuPrimFlushCount2();
  }
}

// FUNCTION: LEGOBATMAN 0x005c5220
void InteractiveDisplay::RenderSolidCircle(IDVEC2_s *c, f32 r, i32 segs,
                                           void *mtl, u32 colour) {
  __declspec(align(16)) f32 m[16];
  if (segs < 3) {
    segs = 3;
  }
  NuMtxCopyInline(m, (f32 *)((char *)this + 0x160));
  FUN_006f5cc0(0xc, 5, mtl, m);
  i32 step = 0x10000 / segs;
  i32 a = 0;
  i32 b = step;
  do {
    __declspec(align(16)) f32 cc[4];
    __declspec(align(16)) f32 p[4];
    __declspec(align(16)) f32 q[4];
    cc[0] = c->x;
    cc[1] = c->y;
    cc[2] = c->z;
    cc[3] = c->w;
    p[0] = c->x;
    p[1] = c->y;
    p[2] = c->z;
    p[3] = c->w;
    q[0] = c->x;
    q[1] = c->y;
    q[2] = c->z;
    q[3] = c->w;
    p[0] =
        (f64)(NuSinApprox((0x4000 - step) + b) * r) / GetDisplayAspectRatio() +
        p[0];
    p[1] = NuSinApprox(a) * r + p[1];
    q[0] = (f64)(NuSinApprox(b + 0x4000) * r) / GetDisplayAspectRatio() + q[0];
    q[1] = NuSinApprox(b) * r + q[1];
    __declspec(align(16)) IDV4 pb = *(IDV4 *)p;
    __declspec(align(16)) IDV4 qb = *(IDV4 *)q;
    if (FUN_005c4c60(cc, p) == 0 || FUN_005c4c60(cc, q) == 0) {
      p[0] = pb.x;
      p[1] = pb.y;
      p[2] = pb.z;
      p[3] = pb.w;
      q[0] = qb.x;
      q[1] = qb.y;
      q[2] = qb.z;
      q[3] = qb.w;
    }
    __declspec(align(16)) f32 out0[4];
    NuPrim2DAddCLR(colour);
    ((IDProj *)this)->Unk005c4310(out0, cc[0], cc[1], f22c);
    (*g_unk029dcd34)->x = out0[0];
    (*g_unk029dcd34)->y = out0[1];
    (*g_unk029dcd34)->z = out0[2];
    (*g_unk029dcd34)++;
    g_unk029dcd38++;
    __declspec(align(16)) f32 out1[4];
    NuPrim2DAddCLR(colour);
    ((IDProj *)this)->Unk005c4310(out1, p[0], p[1], f22c);
    (*g_unk029dcd34)->x = out1[0];
    (*g_unk029dcd34)->y = out1[1];
    (*g_unk029dcd34)->z = out1[2];
    (*g_unk029dcd34)++;
    g_unk029dcd38++;
    __declspec(align(16)) f32 out2[4];
    NuPrim2DAddCLR(colour);
    ((IDProj *)this)->Unk005c4310(out2, q[0], q[1], f22c);
    (*g_unk029dcd34)->x = out2[0];
    (*g_unk029dcd34)->y = out2[1];
    (*g_unk029dcd34)->z = out2[2];
    (*g_unk029dcd34)++;
    g_unk029dcd38++;
    a += step;
    b += step;
  } while (a < 0x10000);
  NuPrimFlushCount2();
}

// FUNCTION: LEGOBATMAN 0x005c55a0
void FUN_005c55a0(i32 unused, f32 *dir, f32 *p1, f32 *p2) {
  f32 t;
  __declspec(align(16)) f32 v[3];
  p2[2] = p1[2];
  t = p1[1] + p2[1];
  t = t * 0.5;
  t = (t - p2[1]) / dir[1];
  v[0] = dir[0] * t;
  v[1] = dir[1] * t;
  v[2] = dir[2] * t;
  p2[0] = p2[0] + v[0];
  p2[1] = p2[1] + v[1];
  p2[2] = p2[2] + v[2];
  v[0] = dir[0] * t;
  v[1] = dir[1] * t;
  v[2] = dir[2] * t;
  p1[0] = p1[0] - v[0];
  p1[1] = p1[1] - v[1];
  p1[2] = p1[2] - v[2];
}

// STUB: LEGOBATMAN 0x005c5660
void InteractiveDisplay::Unk005c5660(f32 *pts, i32 count, i32 p3, f32 width,
                                     f32 p5, void *mtl, u32 colour, i32 closed,
                                     i32 aspect, f32 *cap_a, f32 *cap_b) {
  i32 started = 0;
  i32 i = 0;
  f32 *p = pts;
  while (i < (closed ? count : count - 1)) {
    __declspec(align(16)) IDV4 dir;
    IDV4 a, b, a2, b2, d, v;
    f32 out[4];
    i32 cur = i;
    i32 next = (i + 1) % count;
    i++;
    a = *(IDV4 *)(pts + cur * 4);
    b = *(IDV4 *)(pts + next * 4);
    if (FUN_005c4c60(&b.x, &a.x) == 1) {
      continue;
    }
    d.x = b.x - a.x;
    d.y = b.y - a.y;
    d.z = b.z - a.z;
    if (0.0f == d.x && 0.0f == d.y && 0.0f == d.z) {
      continue;
    }
    NuVecNorm(&d.x, &d.x);
    d.w = 1.0f;
    dir = d;
    if (aspect) {
      dir.x = (f64)d.x / GetDisplayAspectRatio();
      NuVecScaleInline(&v.x, &dir.x, width);
      NuVecAddInline(&a.x, &v.x, &a.x);
      NuVecAddInline(&b.x, &v.x, &b.x);
      dir.x = GetDisplayAspectRatio() * dir.x;
    }
    f32 k = dir.x;
    a2 = a;
    b2 = b;
    dir.x = (f64)(dir.y * -1.0) / GetDisplayAspectRatio();
    dir.y = k;
    NuVecScaleInline(&v.x, &dir.x, width);
    NuVecSubInline(&a.x, &a.x, &v.x);
    NuVecSubInline(&b.x, &b.x, &v.x);
    NuVecAddInline(&a2.x, &v.x, &a2.x);
    NuVecAddInline(&b2.x, &v.x, &b2.x);
    if (cap_a) {
      FUN_005c55a0((i32)cap_a, &d.x, &a.x, &a2.x);
    }
    if (cap_b) {
      FUN_005c55a0((i32)cap_b, &d.x, &b.x, &b2.x);
    }
    if (!started) {
      FUN_006f5cc0(0xc, 5, mtl, (char *)this + 0x160);
      started = 1;
    }
    f32 z = f22c;
    NuPrim2DAddCLR(colour);
    ((IDProj *)this)->Unk005c4310(out, a2.x, a2.y, z);
    (*g_unk029dcd34)->x = out[0];
    (*g_unk029dcd34)->y = out[1];
    (*g_unk029dcd34)->z = out[2];
    (*g_unk029dcd34)++;
    g_unk029dcd38++;
    NuPrim2DAddCLR(colour);
    ((IDProj *)this)->Unk005c4310(out, a.x, a.y, z);
    (*g_unk029dcd34)->x = out[0];
    (*g_unk029dcd34)->y = out[1];
    (*g_unk029dcd34)->z = out[2];
    (*g_unk029dcd34)++;
    g_unk029dcd38++;
    NuPrim2DAddCLR(colour);
    ((IDProj *)this)->Unk005c4310(out, b.x, b.y, z);
    (*g_unk029dcd34)->x = out[0];
    (*g_unk029dcd34)->y = out[1];
    (*g_unk029dcd34)->z = out[2];
    (*g_unk029dcd34)++;
    g_unk029dcd38++;
    NuPrim2DAddCLR(colour);
    ((IDProj *)this)->Unk005c4310(out, a2.x, a2.y, z);
    (*g_unk029dcd34)->x = out[0];
    (*g_unk029dcd34)->y = out[1];
    (*g_unk029dcd34)->z = out[2];
    (*g_unk029dcd34)++;
    g_unk029dcd38++;
    NuPrim2DAddCLR(colour);
    ((IDProj *)this)->Unk005c4310(out, b.x, b.y, z);
    (*g_unk029dcd34)->x = out[0];
    (*g_unk029dcd34)->y = out[1];
    (*g_unk029dcd34)->z = out[2];
    (*g_unk029dcd34)++;
    g_unk029dcd38++;
    NuPrim2DAddCLR(colour);
    ((IDProj *)this)->Unk005c4310(out, b2.x, b2.y, z);
    (*g_unk029dcd34)->x = out[0];
    (*g_unk029dcd34)->y = out[1];
    (*g_unk029dcd34)->z = out[2];
    (*g_unk029dcd34)++;
    g_unk029dcd38++;
  }
  if (started) {
    NuPrimFlushCount2();
  }
}

class DynamicMaterialManager {
public:
  void *GetMaterial(char const *a, char const *b, int c);
  static i32 IsDynamicMaterial(numtl_s *mtl);
};

struct VUFNT;
extern VUFNT *InteractiveDisplayQFont3DZ;
void Unk006c3d00(VUFNT *font, char *text, f32 a, f32 b, f32 c, f32 d, f32 e,
                 i32 f, u32 colour, numtx_s *mtx, i32 g);

// FUNCTION: LEGOBATMAN 0x005c6020
i32 InteractiveDisplay::RenderText(char *str, f32 *pos, f32 lh, i32 p5, u8 p6,
                                   u8 p7, u8 p8, u8 p9, u8 wrap, i32 nodraw) {
  char buf[128];
  i32 count = 0;
  if (str == 0)
    return 0;
  if (wrap != 0) {
    i32 len = NuStrLen(str);
    IDV4 curv = *(IDV4 *)pos;
    f32 *cur = &curv.x;
    if (len > 0) {
      i32 w = wrap;
      do {
        count++;
        i32 n;
        if (w < len) {
          n = w;
        } else {
          n = len;
          if (len != w)
            goto copy;
        }
        {
          i32 k = n - 1;
          char c = str[n - 1];
          while (c != ' ' && k > 0) {
            k--;
            c = str[k];
          }
          if (k != 0)
            n = k + 1;
        }
      copy:
        NuStrNCpy(buf, str, n + 1);
        if (nodraw == 0)
          RenderText(buf, cur, lh, p5, p6, p7, p8, p9, 0, 0);
        len -= n;
        cur[1] = cur[1] + lh;
        str += n;
      } while (len > 0);
    }
    return count;
  }
  __declspec(align(16)) IDV4 v = *(IDV4 *)pos;
  __declspec(align(16)) f32 out[4];
  __declspec(align(16)) f32 m[16];
  v.z = f22c;
  ((IDProj *)this)->Unk005c40b0(out, &v.x);
  NuMtxCopyInline(m, (f32 *)this + 0x48);
  m[12] = out[0];
  m[13] = out[1];
  m[14] = out[2];
  m[15] = 1.0f;
  f32 s = GetTextScaleMultiplier() * *(f32 *)((char *)this + 0xa0) * lh;
  if (nodraw == 0) {
    DynamicMaterialManager::IsDynamicMaterial(0);
    Unk006c3d00(InteractiveDisplayQFont3DZ, str, 0.0f, 0.0f, 0.0f, s, s, p5,
                (((p9 << 8 | p8) << 8) | p7) << 8 | p6, (numtx_s *)m, 0);
  }
  return 1;
}

struct NearestPlayerView {
  char pad0[0xb0];
  NUVEC pos;
  f32 NearestPlayerDist();
};

// STUB: LEGOBATMAN 0x005c6270
f32 NearestPlayerView::NearestPlayerDist() {
  f32 a = 0.0f;
  __declspec(align(16)) NUVEC p;
  __declspec(align(16)) NUVEC d;
  if (Player[0]) {
    p = Player[0]->position;
    NuVecSubInline(&d.x, &pos.x, &p.x);
    a = NuFsqrt(NuVecDotInline(&d.x, &d.x));
  }
  if (Player[1]) {
    p = Player[1]->position;
    NuVecSubInline(&d.x, &pos.x, &p.x);
    f32 b = NuFsqrt(NuVecDotInline(&d.x, &d.x));
    if (Player[0]) {
      a = a < b ? a : b;
    } else {
      a = b;
    }
  }
  return a;
}

extern f64 g_unk0085e5e0;
extern f64 g_unk008543d8;
extern f64 g_unk0086a1e8;
extern f64 g_unk00866ad0;
f32 *NuCameraGetAxes(void);
i32 FUN_0073c990(f64 v);

struct __declspec(align(16)) Unk005c63c0V {
  f32 x, y, z, w;
};

// FUNCTION: LEGOBATMAN 0x005c63c0
void __stdcall FUN_005c63c0(f32 *m, f32 *out) {
  f32 s1 = NuSinApprox(
      0x4000 - (i32)((f32)(NuCameraGetAxes()[16] * 0.5) * g_unk0085e5e0));
  Unk005c63c0V v[2];
  f32 temp16;
  f64 r;

  temp16 =
      NuSinApprox((i32)((f32)(NuCameraGetAxes()[16] * 0.5) * g_unk008543d8)) /
      s1;
  r = temp16;
  v[0].x = r * g_unk0086a1e8;
  v[0].y = r;
  v[1].x = r * g_unk00866ad0;
  v[1].y = r * (-1.0);
  f32 *p = &v[0].x;
  m[0] = p[0];
  m[1] = p[1];
  m[2] = 1.0f;
  m[3] = 1.0f;
  m[8] = v[1].x;
  m[9] = v[1].y;
  m[10] = 1.0f;
  m[11] = 1.0f;
  NuVec4Copy(m + 4, m + 8);
  m[5] = m[1];
  NuVec4Copy(m + 12, m);
  m[13] = m[9];
  memcpy(out, NuCameraGetAxes(), 64);
}

// FUNCTION: LEGOBATMAN 0x005c65f0
void InteractiveDisplay::UpdateWhiteNoise(f32 dt) {
  if (GetUsesWhiteNoise()) {
    for (i32 i = 0; i < 50; i++) {
      noise[i] = 0;
      if (!(f334 < 1.0f && NuRandFloat() > f334))
        noise[i] = (i32)(NuRandInt() >> 25) * 64 / 128 + 64;
    }
  }
}

struct IDSTROBEMTL_s {
  u8 pad0[0x54];
  f32 r, g, b;
};

// GLOBAL: LEGOBATMAN 0x00960880
extern u8 g_unk00960880;

// Vertex colour tinted by the material unless it is dynamic.
static __forceinline u32 TintedColour(IDSTROBEMTL_s *m, u8 r, u8 g, u8 b,
                                      u8 a) {
  i32 dyn = DynamicMaterialManager::IsDynamicMaterial((numtl_s *)m);
  if (m != 0 && !dyn) {
    r = (u8)(r * m->r);
    g = (u8)(g * m->g);
    b = (u8)(b * m->b);
  }
  return ((a << 8 | b) << 8 | g) << 8 | r;
}

// STUB: LEGOBATMAN 0x005c6660
void InteractiveDisplay::RenderWhiteNoise(f32 alpha) const {
  if (GetUsesWhiteNoise()) {
    u8 a = (u8)(alpha * 128.0);
    const u16 *p = noise;
    f32 y = 0.0f;
    for (i32 n = 50; n != 0; n--) {
      if (*p != 0) {
        u16 s = *p;
        IDSTROBEMTL_s *m = (IDSTROBEMTL_s *)white_noise_mtl;
        u32 colour = TintedColour(m, (u8)s, (u8)s, (u8)s, a);
        IDVEC2_s pos, size;
        pos.x = 0.0f;
        pos.y = y;
        pos.z = 0.0f;
        pos.w = y;
        size.x = pos.x + 1.0;
        f32 h = pos.y + (f64)0.02f;
        size.y = h;
        size.z = pos.z + (f64)0.02f;
        size.w = h;
        Unk005c47e0(&pos, &size, colour, (numtl_s *)white_noise_mtl, f22c, 0);
      }
      p++;
      y = y + (f64)0.02f;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005c6840
void InteractiveDisplay::RenderBackground(u8 p2, u8 p3, u8 p4, numtl_s *mtl) {
  if (mtl == 0)
    mtl = (numtl_s *)mtl_a;
  u8 a = (u8)(f234 * 128.0);
  u32 colour = TintedColour((IDSTROBEMTL_s *)mtl, p2, p3, p4, a);
  IDVEC2_s pos = {0.0f, 0.0f, 0.0f, 0.0f};
  IDVEC2_s size = {1.0f, 1.0f, 1.0f, 1.0f};
  Unk005c47e0(&pos, &size, colour, mtl, f22c, 0);
}

// FUNCTION: LEGOBATMAN 0x005c69c0
void InteractiveDisplay::RenderOverlay() {
  if (mtl_b->tid != 0) {
    u8 a = (u8)(f234 * 128.0);
    u32 colour = TintedColour((IDSTROBEMTL_s *)mtl_b, 128, 128, 128, a);
    IDVEC2_s pos = {0.0f, 0.0f, 0.0f, 0.0f};
    IDVEC2_s size = {1.0f, 1.0f, 1.0f, 1.0f};
    Unk005c47e0(&pos, &size, colour, (numtl_s *)mtl_b, f22c, 0);
    f22c = f22c + (f64)0.05f;
  }
}

// FUNCTION: LEGOBATMAN 0x005c6b30
void InteractiveDisplay::RenderInterlacePattern() {
  if (GetUsesInterlacePattern()) {
    u32 colour = TintedColour((IDSTROBEMTL_s *)interlace_mtl, 128, 128, 128,
                              g_unk00960880);
    IDVEC2_s pos = {0.0f, 0.0f, 0.0f, 0.0f};
    IDVEC2_s size = {1.0f, 1.0f, 1.0f, 100.0f};
    Unk005c47e0(&pos, &size, colour, (numtl_s *)interlace_mtl, f22c, 0);
    f22c = f22c + (f64)0.05f;
  }
}

// (f64)1.2f in the original's constant pool; a literal narrows to a dword load.
// GLOBAL: LEGOBATMAN 0x0086a1f8
extern const f64 g_unk0086a1f8;

// FUNCTION: LEGOBATMAN 0x005c6c80
void InteractiveDisplay::RenderStrobePattern() {
  u32 colour = TintedColour((IDSTROBEMTL_s *)strobe_mtl, 16, 16, 16, 4);
  f32 t = -0.2f;
  do {
    IDVEC2_s pos = {0.0f, 0.0f, 0.0f, 0.0f};
    IDVEC2_s size = {1.0f, 1.0f, 1.0f, 1.0f};
    f32 y = t + f238;
    pos.y = y;
    size.y = y + (f64)0.075f;
    Unk005c47e0(&pos, &size, colour, (numtl_s *)strobe_mtl, f22c, 0);
    t = t + (f64)0.2f;
  } while (t < g_unk0086a1f8);
}

// FUNCTION: LEGOBATMAN 0x005c6de0
void InteractiveDisplay::UpdateBackgroundAlpha(f32 dt) { f234 = 1.0f; }

nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);

// STUB: LEGOBATMAN 0x005c6df0
void InteractiveDisplay::Unk005c6df0(f32 *pos, f32 *target) {
  IDVEC2_s v;
  IDVEC2_s tg;
  IDVEC2_s u;
  if (i228 == 0) {
    return;
  }
  tg.x = v100.x;
  tg.y = v100.y;
  tg.z = v100.z;
  if (fa0 > 0.001f && f9c > 0.001f) {
    f32 t = sub0d0.Unk00401e97();
    f32 s1;
    t = t > 0.01f ? t : 0.01f;
    s1 = NuSinApprox(0x4000 -
                     (i32)((f32)(NuCameraGetAxes()[16] * 0.5) * g_unk0085e5e0));
    t = (f64)t / (NuSinApprox((i32)((f32)(NuCameraGetAxes()[16] * 0.5) *
                                    g_unk008543d8)) /
                  s1 * 2.0);
    IDVEC2_s s;
    NuVecScaleInline(&s.x, e0, f220 * t);
    NuVecAddInline(&u.x, f0, &s.x);
    NuVec4Copy(&v.x, &u.x);
  } else {
    f32 *sp = (f32 *)NuSpecialGetPos(&special90);
    u.x = sp[0];
    u.y = sp[1];
    u.z = sp[2];
    tg.x = u.x;
    tg.y = u.y;
    tg.z = u.z;
    NuVec4Set(&v.x, pos[0], pos[1], pos[2], 1.0f);
    NuVecSubInline(&v.x, &v.x, &u.x);
    NuVec4NormInline(&v.x, &v.x);
    NuVecAddInline(&v.x, &u.x, &v.x);
  }
  if (IsCameraTransitioning()) {
    f32 t = !(f338 > 1.0f) ? f338 : 1.0f;
    t = IsInteractiveMode() ? 1.0f - t : t;
    __declspec(align(16)) f32 a[4];
    __declspec(align(16)) f32 c[4];
    __declspec(align(16)) f32 b[4];
    IDVEC2_s e;
    a[0] = target[0];
    a[2] = target[2];
    b[0] = pos[0];
    b[1] = pos[1];
    b[2] = pos[2];
    c[0] = a[0] - tg.x;
    c[2] = a[2] - tg.z;
    a[0] = c[0] * t;
    a[2] = c[2] * t;
    c[0] = tg.x + a[0];
    c[2] = tg.z + a[2];
    tg.x = c[0];
    tg.z = c[2];
    NuVecSubInline(&e.x, b, &v.x);
    NuVecScaleInline(b, &e.x, t);
    NuVecAddInline(&e.x, &v.x, b);
    v.x = e.x;
    v.y = e.y;
    v.z = e.z;
    tg.y = v.y;
  }
  *(nuvec_s *)pos = *(nuvec_s *)&v.x;
  *(nuvec_s *)target = *(nuvec_s *)&tg.x;
}

i32 NuSpecialExistsFn(nuhspecial_s *sp);

// FUNCTION: LEGOBATMAN 0x005c5d80
void *InteractiveDisplay::GetCharacterIconMaterial(WORLDINFO_s *world,
                                                   i32 character,
                                                   i32 alt) const {
  void *mtl = 0;
  i32 index = CDataList[character].icon_special;
  if (alt)
    index++;
  if (index != -1 && NuSpecialExistsFn(&world->lev_objs[index].special))
    mtl = NuSpecialGetMtl(&world->lev_objs[index].special, 0);
  return mtl;
}

// FUNCTION: LEGOBATMAN 0x005c5df0
void *InteractiveDisplay::GetFrameMaterial(WORLDINFO_s *world,
                                           i32 index) const {
  void *mtl = 0;
  if (index > -1 && NuSpecialExistsFn(&world->lev_objs[index].special))
    mtl = NuSpecialGetMtl(&world->lev_objs[index].special, 0);
  return mtl;
}

struct Unk00512cf0Mtl;
u32 Unk_00512cf0(u8 r, u8 g, u8 b, u8 a, Unk00512cf0Mtl *mtl, i32 flag);

// FUNCTION: LEGOBATMAN 0x005c5e50
void InteractiveDisplay::Unk005c5e50(i32 slot, f32 x, f32 y, f32 depth, f32 h,
                                     i32 frame, f32 alpha, f32 alpha2, i32 u0,
                                     i32 u1) {
  if (WORLD != 0) {
    u8 a = (u8)(alpha * 255.0);
    f32 hh = h * 0.5;
    f32 w = hh / GetDisplayAspectRatio();
    IDVEC2_s pos, size;
    pos.x = x - w;
    pos.y = y - hh;
    pos.z = 0.0f;
    pos.w = 0.0f;
    size.x = w + x;
    size.y = hh + y;
    size.z = 1.0f;
    size.w = 1.0f;
    void *m = GetFrameMaterial(WORLD, frame);
    if (m != 0) {
      Unk005c47e0(&pos, &size,
                  Unk_00512cf0(0xff, 0xff, 0xff, (u8)(alpha2 * 255.0),
                               (Unk00512cf0Mtl *)m, 0),
                  (numtl_s *)m, depth, 0);
    }
    i32 idx = *(i16 *)((char *)CDataList + slot * 0x48 + 0x16);
    if (idx != -1) {
      LEVEL_OBJECT_RUNTIME_s **pp = &WORLD->lev_objs;
      i32 off = idx * 16;
      if (NuSpecialExistsFn((nuhspecial_s *)((char *)*pp + off))) {
        void *m2 = NuSpecialGetMtl((nuhspecial_s *)((char *)*pp + off), 0);
        if (m2 != 0) {
          Unk005c47e0(
              &pos, &size,
              Unk_00512cf0(0xff, 0xff, 0xff, a, (Unk00512cf0Mtl *)m2, 0),
              (numtl_s *)m2, depth, 0);
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005c64e0
i32 InteractiveDisplay::IsVisible() const {
  if (WORLD == 0)
    return 0;
  if (NuStrICmp(level_name, (char *)WORLD) != 0)
    return 0;
  if (i228 == 0)
    return 0;
  if (i224 == 0)
    return 0;
  if ((v200.x < -1.0f && v210.x < -1.0f) || (v200.x > 1.0f && v210.x > 1.0f) ||
      (v200.y < -1.0f && v210.y < -1.0f) || (v200.y > 1.0f && v210.y > 1.0f) ||
      (v200.z < 0.0f && v210.z < 0.0f) || (v200.z > 1.0f && v210.z > 1.0f))
    return 0;
  return 1;
}

struct VUFNT;
VUFNT *NuQFntDuplicate(VUFNT *font, i32 flags, i32 render_plane, variptr_u *buf,
                       variptr_u *buf_end);

// GLOBAL: LEGOBATMAN 0x00ab39cc
extern VUFNT *InteractiveDisplayQFont3DZ;
// GLOBAL: LEGOBATMAN 0x00ad7434
extern VUFNT *g_unk00ad7434;

// GLOBAL: LEGOBATMAN 0x00969630
extern f32 g_unk00969630[16];

// FUNCTION: LEGOBATMAN 0x005c71c0
void __fastcall Unk_005c71c0(f32 *dst) { NuMtxCopyInline(dst, g_unk00969630); }

// GLOBAL: LEGOBATMAN 0x00ad2af8
extern DynamicMaterialManager g_dynamicMaterialManager;

// FUNCTION: LEGOBATMAN 0x005c71d0
void InteractiveDisplay::InitializePerm(char *name, variptr_u *buf,
                                        variptr_u *end) {
  if (InteractiveDisplayQFont3DZ == 0 && g_unk00ad7434 != 0)
    InteractiveDisplayQFont3DZ =
        NuQFntDuplicate(g_unk00ad7434, 0x4c, 2, buf, end);
  if (GetUsesWhiteNoise())
    white_noise_mtl = (IDMTL_s *)g_dynamicMaterialManager.GetMaterial(0, 0, 4);
  if (GetUsesStrobePattern())
    strobe_mtl = (IDMTL_s *)g_dynamicMaterialManager.GetMaterial(0, 0, 6);
  if (GetUsesInterlacePattern())
    interlace_mtl = (IDMTL_s *)g_dynamicMaterialManager.GetMaterial(
        "stuff/interactivedisplay/common/interlacepattern", level_name, 5);
  mtl_a = (IDMTL_s *)g_dynamicMaterialManager.GetMaterial(texture_name_a,
                                                          level_name, 1);
  if (GetUsesOverlayTexture())
    mtl_b = (IDMTL_s *)g_dynamicMaterialManager.GetMaterial(texture_name_b,
                                                            level_name, 7);
  f238 = 0.0f;
  i224 = 0;
  i228 = 0;
  f338 = 1000.0f;
  i33c = 0;
  f220 = 1.0f;
  f334 = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x005c7300
void InteractiveDisplay::InitializeLevel(WORLDINFO_s *world) {
  if (NuStrICmp((char *)world, level_name) == 0) {
    if (GetUsesInterlacePattern() && interlace_mtl != 0) {
      interlace_mtl->tid = g_unk00ad2d78.Unk0067aae0(
          "stuff/interactivedisplay/common/interlacepattern", world);
      NuMtlUpdate(interlace_mtl);
    }
    if (mtl_a != 0) {
      mtl_a->tid = g_unk00ad2d78.Unk0067aae0(texture_name_a, world);
      NuMtlUpdate(mtl_a);
    }
    if (mtl_b != 0) {
      mtl_b->tid = g_unk00ad2d78.Unk0067aae0(texture_name_b, world);
      NuMtlUpdate(mtl_b);
    }
    i224 = 0;
    i228 = Unk005c3ed0(world);
    f338 = 1000.0f;
    i33c = 0;
    f334 = 1.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x005c7400
void InteractiveDisplay::Unk005c7400(f32 *a, f32 *b, f32 f, i32 c, void *d,
                                     f32 *e, f32 *g) {
  __declspec(align(16)) f32 v[8];
  v[0] = a[0];
  v[1] = a[1];
  v[2] = a[2];
  v[3] = a[3];
  v[4] = b[0];
  v[5] = b[1];
  v[6] = b[2];
  v[7] = b[3];
  Unk005c5660(v, 2, 1, f, 1.0f, d, c, 0, 0, e, g);
}

// FUNCTION: LEGOBATMAN 0x005c7480
void InteractiveDisplay::Render() { RenderWhiteNoise(1.0f); }

// GLOBAL: LEGOBATMAN 0x009607d0
extern f32 g_unk009607d0[3];
extern "C" void NuSpecialGetBounds(nuhspecial_s *special, f32 *a, f32 *b);
void NuVecCross(nuvec_s *out, const nuvec_s *left, const nuvec_s *right);
void NuMtxTranspose(numtx_s *m, numtx_s *m0);
extern "C" numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
void GetUnk716ae0(nuvec_s *out);

struct IDU4 {
  u32 a, b, c, d;
};
struct IDM16 {
  f32 m[16];
};

// Mac: class VuVec (16 bytes, 16-aligned) and its inline operators, as far as
// they are used here.
struct __declspec(align(16)) VuVec {
  f32 x, y, z, w;
  VuVec() {}
  VuVec(f32 x, f32 y, f32 z, f32 w) { NuVec4Set(&this->x, x, y, z, w); }
  VuVec &operator=(const VuVec &v) {
    NuVec4Copy(&x, (f32 *)&v.x);
    return *this;
  }
  VuVec operator+(const VuVec &v) const {
    VuVec r;
    NuVecAddInline(&r.x, (f32 *)&x, (f32 *)&v.x);
    return r;
  }
  VuVec operator-(const VuVec &v) const {
    VuVec r;
    NuVecSubInline(&r.x, (f32 *)&x, (f32 *)&v.x);
    return r;
  }
  VuVec operator*(f32 s) const {
    VuVec r;
    NuVecScaleInline(&r.x, (f32 *)&x, s);
    return r;
  }
  VuVec operator^(const VuVec &v) const {
    VuVec r;
    NuVecCrossInline(&r.x, (f32 *)&x, (f32 *)&v.x);
    return r;
  }
  VuVec operator*(const numtx_s &m) const {
    VuVec r;
    NuVecMtxTransformInline(&r.x, (f32 *)&x, (f32 *)&m);
    return r;
  }
  VuVec &operator*=(f32 s) {
    NuVecScaleInline(&x, &x, s);
    return *this;
  }
  f32 Dot(const VuVec &v) const {
    return NuVecDotInline((f32 *)&x, (f32 *)&v.x);
  }
  f32 LengthSq() const { return NuVecMagSqrInline((f32 *)&x); }
  f32 Length() const { return NuFsqrt(LengthSq()); }
  void Normalise() { NuVec4NormInline(&x, &x); }
};
struct __declspec(align(16)) VuMtx {
  f32 m[16];
  VuMtx() {}
  VuMtx(const f32 *s) { NuMtxCopyInline(m, (f32 *)s); }
  VuMtx operator*(const VuMtx &b) const {
    VuMtx r;
    MtxMulAffineUnk005c3b60(r.m, (f32 *)m, (f32 *)b.m);
    return r;
  }
  VuMtx &operator=(const VuMtx &s) {
    NuMtxCopyInline(m, (f32 *)s.m);
    return *this;
  }
  void SetRotX(i32 angle) {
    f32 c = NuSinApprox(angle + 0x4000);
    f32 s = NuSinApprox(angle);
    m[0] = 1.0f;
    m[1] = 0.0f;
    m[2] = 0.0f;
    NuVec4Set(m + 4, 0.0f, c, s, m[7]);
    NuVec4Set(m + 8, 0.0f, -s, c, m[11]);
  }
  void SetRotY(i32 angle) {
    f32 c = NuSinApprox(angle + 0x4000);
    f32 s = NuSinApprox(angle);
    m[0] = c;
    m[1] = 0.0f;
    m[2] = -s;
    NuVec4Set(m + 4, 0.0f, 1.0f, 0.0f, m[7]);
    NuVec4Set(m + 8, s, 0.0f, c, m[11]);
  }
};
// NuACos of nutrig, inlined.
static inline i16 NuACosInline(f32 cos) { return 0x4000 - NuASin(cos); }

// A 16-byte vector member viewed as the class.
#define IDV(v) (*(VuVec *)(v))

// FUNCTION: LEGOBATMAN 0x005c7490
// Rebuilds the in-game screen quad: transforms the four corners of the
// special's bounds, derives the edge/normal vectors, the camera facing flag
// and the yaw/pitch matrix that places the surface in view space.
void InteractiveDisplay::UpdateInGameSurfaceData() {
  VuVec P[4];
  VuVec Q[4];
  i32 i;
  if (i228 != 0) {
    NuSpecialGetBounds(&special90, &P[3].x, &P[1].x);
    P[2] = P[1];
    P[2].y = P[3].y;
    P[0] = P[3];
    P[0].y = P[1].y;
    *(IDM16 *)m160 = *(IDM16 *)NuSpecialGetDrawMtx(&special90);
  } else {
    FUN_005c63c0(&P[0].x, m160);
  }
  for (i = 0; i < 4; i++) {
    P[i].w = 1.0f;
    Q[i] = P[i] * *(numtx_s *)m160;
  }
  IDV(v1b0) = i230 != 0 ? P[1] : P[0];
  IDV(v1c0) = P[1] - P[0];
  IDV(v1d0) = P[3] - P[0];
  IDV(vb0) = i230 != 0 ? Q[1] : Q[0];
  IDV(vc0) = Q[1] - Q[0];
  IDV(&sub0d0) = Q[3] - Q[0];
  if (i230 != 0) {
    IDV(v1c0) *= -1.0f;
    IDV(vc0) *= -1.0f;
  }
  IDV(f0) = IDV(vb0) + (IDV(vc0) + IDV(&sub0d0)) * 0.5f;
  IDV(&v100) = IDV(f0);
  VuVec cam;
  GetUnk716ae0((nuvec_s *)&cam);
  IDV(v1e0) = IDV(v1c0) ^ IDV(v1d0);
  IDV(v1e0).Normalise();
  IDV(v110) = cam - IDV(vb0);
  v110[3] = 1.0f;
  IDV(e0) = IDV(vc0) ^ IDV(&sub0d0);
  IDV(e0).Normalise();
  i224 = IDV(e0).Dot(IDV(v110)) > 0.0f ? 1 : 0;
  VuVec corner = IDV(&sub0d0) + (IDV(vb0) + IDV(vc0));
  NuCameraTransformScreenClip(&v200.x, vb0, 1, 0);
  NuCameraTransformScreenClip(&v210.x, &corner.x, 1, 0);
  f1a0 = IDV(v1d0).Length();
  fa0 = IDV(&sub0d0).Length();
  f9c = IDV(vc0).Length();
  VuVec n(e0[0], 0.0f, e0[2], 1.0f);
  n.Normalise();
  i32 yaw = NuACosInline(n.Dot(IDV(g_unk009607d0)));
  yaw = (e0[2] < 0.0f ? 1 : -1) * yaw - 0x4000;
  VuMtx yaw_mtx(g_unk00969630);
  yaw_mtx.SetRotY(yaw);
  f32 cos_pitch = IDV(e0).Dot(n);
  i32 pitch = NuACosInline(cos_pitch);
  pitch = (e0[1] > 0.0f ? 1 : -1) * pitch;
  VuMtx pitch_mtx(g_unk00969630);
  pitch_mtx.SetRotX(pitch);
  *(VuMtx *)m120 = pitch_mtx * yaw_mtx;
  VuMtx local, inverse;
  NuMtxCopyInline(local.m, m160);
  *(IDU4 *)&local.m[12] = *(IDU4 *)g_unk00960820;
  local.m[15] = 1.0f;
  NuMtxTranspose((numtx_s *)inverse.m, (numtx_s *)local.m);
  IDV(v1f0) = IDV(v110) * *(numtx_s *)inverse.m;
  if (IsInteractiveMode() != 0 ||
      (IsCameraTarget() != 0 && IsCameraTransitioning() == 0)) {
    VuVec origin;
    origin = IDV(m160 + 12);
    VuVec world;
    world = IDV(v1f0) * *(numtx_s *)m160;
    f32 dy = world.y - origin.y;
    v1f0[1] += v110[1] - dy;
  }
}

// FUNCTION: LEGOBATMAN 0x005c7fa0
void InteractiveDisplay::Update(f32 dt) {
  UpdateInGameSurfaceData();
  f234 = 1.0f;
  UpdateWhiteNoise(dt);
  if (GetUsesStrobePattern()) {
    f238 += dt * 0.2f;
    f238 = f238 > 0.2f ? 0.0f : f238;
  }
  if (IsInteractiveMode() != i33c) {
    f338 = 0.0f;
    i33c = IsInteractiveMode();
  } else {
    f338 += dt;
  }
}

// Mac order: RenderRectangle(VuVec const&, float, float, ...), RenderSquare.
// FUNCTION: LEGOBATMAN 0x005c4c30
void InteractiveDisplay::RenderSquare(VuVec const &pos, f32 size,
                                      u32 const &colour, numtl_s *mtl,
                                      f32 depth) const {
  RenderRectangle(pos, size, size, colour, mtl, depth);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_players_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  v[5] = NuFsign(a);
  NuVec4Copy(v + 4, v);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_players_unk(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
  MtxMulAffineUnk005c3b60(v, v + 16, v + 32);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_3_players_unk(f32 *v, f32 a, i32 i) {
  v[48] = NuVecMagInline(v);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_005c3e00(f32 *v, i32 i) { NuPrim2DAddCLR((u32)i); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_005c3e70(f32 *v, i32 i) {
  NuPrim2DAddUVInline(v[0], v[1]);
  NuPrim2DAddXYZInline(v[0], v[1], v[2]);
}

// FUNCTION: LEGOBATMAN 0x005c8050
void Unk_005c8050(void) {}
