// gameapi/area_unk.cpp: placed by tools/new.py; file name unproven.

#include "area_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "gameapi_types.h"
#include <stdio.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005f6d00
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005f6da0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005f6db0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// GLOBAL: LEGOBATMAN 0x00aca560
extern i32 AREACOUNT;

// GLOBAL: LEGOBATMAN 0x00aca554
extern AREADATA *ADataList;

typedef struct nugscn_s NUGSCN;

void NuGScnRemove(NUGSCN *scene);
i32 Unk0060fef0(void);
void Unk00611070(i32 a);
void Unk00612c20(i32 a);
void Unk0061f890(void);
void Unk0061f5e0(void);
void Unk0059a080(i32 mode);
void Unk00642490(void);

// GLOBAL: LEGOBATMAN 0x00a958cc
extern NUGSCN *big_icon_scene;
// GLOBAL: LEGOBATMAN 0x00a958c8
extern NUGSCN *area_scene;
// GLOBAL: LEGOBATMAN 0x00a958c4
extern NUGSCN *vehicle_scene;

typedef struct LEVELDATA_s {
  char dir[0x40];  // 0x00
  char name[0x24]; // 0x40
  u32 flags;       // 0x64
  u8 pad68[0xab - 0x68];
  i8 area_index; // 0xab
  u8 padac[0xd8 - 0xac];
  i8 area_level_index; // 0xd8
  u8 padd9[0x130 - 0xd9];
  i32 music_tracks[3][2]; // 0x130
  u8 pad148[0x150 - 0x148];
} LEVELDATA;

// GLOBAL: LEGOBATMAN 0x00aca894
extern LEVELDATA *LDataList;

struct PART_s {
  u32 pad0[0x100 / 4];
  f32 f100; // 0x100
  u8 pad104[0x21a - 0x104];
  u8 b21a; // 0x21a
  u8 pad21b[0x22c - 0x21b];
  f32 f22c;
};

struct nupad_s;

struct AreaCharInfoView {
  u8 pad000[0x13c];
  u32 flags13c; // 0x13c
  u8 pad140[0x236 - 0x140];
  i8 b236; // 0x236
};
struct AreaCharDataView {
  u8 pad00[4];
  u32 model_flags; // 0x04
  u8 pad08[0x24 - 8];
  AreaCharInfoView *p24; // 0x24
};
struct AreaPadView {
  nupad_s *pad0;
};
struct AreaDeflectView {
  u8 pad00[0x14];
  u8 b14; // 0x14
};

struct GameObject_s { // size 0x1648
  u8 pad000[0x54];
  AreaCharDataView *p54; // 0x54
  u8 pad058[0x80 - 0x58];
  nuvec_s v80; // 0x80
  u8 pad08c[0x178 - 0x8c];
  nuvec_s collision_min; // 0x178
  nuvec_s collision_max; // 0x184
  u8 pad190[0x1dc - 0x190];
  f32 radius; // 0x1dc
  f32 height; // 0x1e0
  u8 pad1e4[4];
  unsigned __int64 collide_mask; // 0x1e8
  u8 pad1f0[8];
  u32 flags1f8; // 0x1f8
  union {
    u32 flags1fc; // 0x1fc
    u8 b1fc;
  };
  f32 f200; // 0x200
  u8 pad204[4];
  f32 f208; // 0x208
  u8 pad20c[0x24c - 0x20c];
  char b24c; // 0x24c
  u8 pad24d[0x257 - 0x24d];
  u8 b257; // 0x257
  u8 pad258[0x9db - 0x258];
  i8 b9db; // 0x9db
  u8 pad9dc[0x112c - 0x9dc];
  AreaPadView *p112c; // 0x112c
  u8 pad1130[0x1144 - 0x1130];
  AreaDeflectView *p1144; // 0x1144
  u8 pad1148[0x11cc - 0x1148];
  f32 f11cc; // 0x11cc
  u8 pad11d0[0x1321 - 0x11d0];
  u8 shield_hitpoints; // 0x1321
  u8 pad1322[0x140c - 0x1322];
  u32 flags140c; // 0x140c
  u32 flags1410; // 0x1410
  u8 pad1414[0x142c - 0x1414];
  u32 invulnerable_except; // 0x142c
  u8 pad1430[0x1534 - 0x1430];
  f32 f1534; // 0x1534
  u8 pad1538[0x154c - 0x1538];
  f32 flicker_time; // 0x154c
  u8 pad1550[0x15c7 - 0x1550];
  i8 current_hp; // 0x15c7
  u8 pad15c8[0x1648 - 0x15c8];
};

struct EXPLOSION {
  union {
    struct {
      i32 field_0x00;
      i32 field_0x04;
    };
    unsigned __int64 hit_mask; // collide_mask bits already hit
  };
  GameObject_s *object;
  nuvec_s position;
  f32 field_0x18;
  f32 field_0x1c;
  f32 field_0x20;
  i32 field_0x24;
  i32 field_0x28;
  u16 field_0x2c;
  u16 field_0x2e;
  u16 field_0x30;
  u8 field_0x32;
  u8 field_0x33;
  u8 field_0x34;
  u8 pad35[3];
};

// GLOBAL: LEGOBATMAN 0x00aca018
extern EXPLOSION Explosion[8];
// GLOBAL: LEGOBATMAN 0x00aca1d8
extern i32 i_explosion;

i32 ObjHitObj_Flags(GameObject_s *object);

#include <string.h>

extern EXPLOSION Explosions[8];

// from saga-pc legoapi/explosions.cpp
// FUNCTION: LEGOBATMAN 0x005f6dd0
void ResetExplosions(void) {
  memset(Explosions, 0, sizeof(Explosions));
  i_explosion = 0;
}

// FUNCTION: LEGOBATMAN 0x005f6df0
EXPLOSION *AddExplosion(nuvec_s *position, float radius, float strength,
                        GameObject_s *object, i32 effect, i32 flags, i32 b) {
  EXPLOSION *explosion = &Explosion[i_explosion];
  explosion->position = *position;
  explosion->field_0x18 = radius;
  explosion->field_0x1c = 0;
  explosion->field_0x20 = strength;
  explosion->object = object;
  explosion->field_0x00 = 0;
  explosion->field_0x04 = 0;
  explosion->field_0x2c = qrand();
  explosion->field_0x2e = effect;
  explosion->field_0x24 = flags;
  explosion->field_0x28 = ObjHitObj_Flags(object);
  explosion->field_0x34 = b;
  explosion->field_0x30 = 0;
  explosion->field_0x32 = 1;
  explosion->field_0x33 = 0xff;
  if (++i_explosion == 8) {
    i_explosion = 0;
  }
  return explosion;
}

struct WORLDINFO_s {
  u8 pad0[0x80];
  char config_file[0x84]; // 0x80
  variptr_u giz_buffer;   // 0x104
  variptr_u giz_end;      // 0x108
  u8 pad10c[0x12c - 0x10c];
  LEVELDATA *current_level; // 0x12c
  u8 pad130[0x13c - 0x130];
  void *part_debris_sys; // 0x13c
  void *current_gscn;    // 0x140
  u8 pad144[0x2adc - 0x144];
  i32 page_pp;   // 0x2adc
  i32 page_part; // 0x2ae0
};

// GLOBAL: LEGOBATMAN 0x00aca1dc
extern i32 PDEBCOUNT;
// GLOBAL: LEGOBATMAN 0x00aca1e0
extern char **PDebNameList;

void edpartSetParticlePage(i32 page);
i32 NuFileExists(char *name);
i32 edpartLoadPage(char *path, i32 a, void *scene);
PARTDEBRISSYS *InitPartDebris(variptr_u *buf, variptr_u *end, i32 capacity,
                              i32 named_count, char **names, i32 page);

// FUNCTION: LEGOBATMAN 0x005f6ea0
void Unk_005f6ea0(void) {}

struct Unk5f6eb0Player {
  void *pad;
};
struct Unk5f6eb0Inner {
  char pad0[0x112c];
  Unk5f6eb0Player *player;
};
struct Unk5f6eb0Obj {
  char pad0[8];
  Unk5f6eb0Inner *inner;
  char pad0c[0x24 - 0xc];
  u32 flags;
};
void NewBuzz(void *pad, f32 duration, i32 frames);
void NewRumbleAllPlayers(f32 a, f32 b, i32 c, i32 d);
void GameCam_HitJudder(void);

// FUNCTION: LEGOBATMAN 0x005f6eb0
static void FUN_005f6eb0(Unk5f6eb0Obj *o) {
  if (o->flags & 0x40) {
    NewRumbleAllPlayers(0.5f, 0.1f, 0, 0);
    GameCam_HitJudder();
  } else if (o->inner != 0) {
    NewBuzz(o->inner->player->pad, 0.1f, 0);
  }
}

extern f32 FRAMETIME;

struct CHARCONTEXTINFO_s {
  u8 pad0[8];
  unsigned __int64 flags; // 0x08
};
// GLOBAL: LEGOBATMAN 0x0094176c
extern CHARCONTEXTINFO_s *CInfo;
// GLOBAL: LEGOBATMAN 0x00ab3648
extern i32 g_unk00ab3648;
// GLOBAL: LEGOBATMAN 0x00ab364c
extern GameObject_s *g_unk00ab364c;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x00ad1178
extern i32 Arcade;
// GLOBAL: LEGOBATMAN 0x00962244
static f32 g_unk00962244 = 2.0f;

struct APIDEBRISSYS_s;
struct BoltTypeKw_s;
struct BTWorld_s;
BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);
extern WORLDINFO_s *g_unk00960894;
struct BoltObj_s;
struct BOLT_s;
struct bolt_s { // size 0x138
  BoltTypeKw_s *type;
  BoltObj_s *owner;
  u32 pad008[(0x88 - 8) / 4];
  nuvec_s position; // 0x88
  u32 pad094[(0xf0 - 0x94) / 4];
  unsigned __int64 flags; // 0xf0
  u32 pad0f8[2];
  u16 pad100;
  u8 active;  // 0x102
  u8 type_id; // 0x103
  u32 pad104[(0x138 - 0x104) / 4];
};
typedef struct bolt_s BOLT;
struct BoltPart_s;

i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
i32 AddGameDebrisRot(APIDEBRISSYS_s *system, i32 type, nuvec_s *position,
                     i32 count, u16 z_rotation, u16 y_rotation);
void NewRumble(nupad_s *pad, float strength, i32);
i32 SphereSphereOverlapScaleY(nuvec_s *position_a, float radius_a,
                              float y_radius_a, nuvec_s *position_b,
                              float radius_b, float y_radius_b);
extern "C" f32 NuFsqrt(f32 f);
i32 qrand(void);
i32 Arcade_GetMode(u32 *flags);
void Arcade_PlayerKilled(i32 player_index, i32 extra);
void Arcade_PadLight(i32 p);
void ObjHitShield(GameObject_s *attacker, GameObject_s *target, i32 damage,
                  BOLT_s *bolt);
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage,
              i32 flags, i32 probe, i32 context);
struct Obj005dfb50;
i32 FUN_005dfb50(Obj005dfb50 *obj);
i32 Player_HasInvincibility(GameObject_s *object);
i32 GizmoBlowUp_Hit(BoltObj_s *owner, nuvec_s *points, i32 count, f32 radius,
                    nuvec_s *minimum, nuvec_s *maximum, bolt_s *bolt_ptr,
                    i32 as_bolt, u8 *hit_flags);
BoltPart_s *Bolt_HitParts(BOLT *bolt, nuvec_s *points, nuvec_s *minimum,
                          nuvec_s *maximum, f32 radius, i32 reason);

// STUB: LEGOBATMAN 0x005f6f10
void UpdateExplosion_Generic(EXPLOSION *explosion) {
  f32 progress;
  f32 radius;
  f32 inverse;
  f64 vertical_offset;
  f32 squared;
  f32 normalized;
  u16 angle;
  u32 hit_flags;
  i32 i;
  i32 count;
  i32 hit_character = 0;
  i32 damage;
  i32 vulnerable;
  u32 hit_type;
  nuvec_s position;
  nuvec_s maximum;
  nuvec_s minimum;
  nuvec_s points[3];
  GameObject_s *target;
  GameObject_s *object;
  GameObject_s *source;
  BOLT bolt;
  f32 x;
  f32 z;
  progress = explosion->field_0x1c / explosion->field_0x20;
  radius = explosion->field_0x18 * progress;
  angle = explosion->field_0x2c;
  if ((explosion->field_0x24 & 0x10) != 0) {
    vertical_offset = (f64)progress * (f64)0.1f;
    for (i = 0; i < 5; ++i) {
      count = ParticlesPerSecond(40.0f, FRAMETIME);
      f32 centre_x = explosion->position.x;
      f32 centre_y = explosion->position.y;
      f32 centre_z = explosion->position.z;
      f64 rim_x = radius * NuSinApprox(angle) + centre_x;
      f64 rim_z = radius * NuSinApprox(angle + 0x4000) + centre_z;
      position.x = rim_x;
      position.y = vertical_offset + centre_y;
      position.z = rim_z;
      AddGameDebrisRot(*(APIDEBRISSYS_s **)((u8 *)g_unk00960894 + 0x138),
                       (i16)explosion->field_0x2e, &position, count, 0, 0);
      angle += 0x3333;
    }
  }
  minimum.x = explosion->position.x - radius;
  minimum.z = explosion->position.z - radius;
  maximum.x = radius + explosion->position.x;
  maximum.z = radius + explosion->position.z;
  minimum.y = explosion->position.y - radius;
  maximum.y = radius + explosion->position.y;
  if ((explosion->field_0x24 & 0x100) == 0) {
    target = g_unk00ab364c;
    for (i = 0; i < g_unk00ab3648; ++i, ++target) {
      object = target;
      if ((object->flags1fc & 1) == 0 || (object->flags1fc & 0x1000) == 0 ||
          object->b257 != 0) {
        continue;
      }
      if ((CInfo[target->b9db].flags & 0x8000) != 0 ||
          (CInfo[target->b9db].flags & 0x20000000) != 0) {
        continue;
      }
      if ((object->p54->p24->flags13c & 0x8000) != 0) {
        continue;
      }
      if ((explosion->field_0x24 & 0x80) != 0 &&
          (object->p54->model_flags & 0x10) != 0) {
        continue;
      }
      if ((explosion->field_0x24 & 0x4000) != 0 && object->b24c != -1) {
        continue;
      }
      if ((explosion->field_0x24 & 0x20000) != 0 &&
          object->p54->p24->b236 >= 0 &&
          object->p54->p24->b236 == (i8)explosion->field_0x34 &&
          (object->p1144 == 0 || (object->p1144->b14 & 4) != 0)) {
        continue;
      }
      if ((explosion->field_0x24 & 8) == 0 &&
          ((object->collide_mask & explosion->hit_mask) != 0 ||
           explosion->object == target)) {
        continue;
      }
      if (object->collision_min.x > maximum.x ||
          object->collision_max.x < minimum.x ||
          object->collision_min.y > maximum.y ||
          object->collision_max.y < minimum.y ||
          object->collision_min.z > maximum.z ||
          object->collision_max.z < minimum.z) {
        continue;
      }
      if (!SphereSphereOverlapScaleY(&object->v80, object->radius,
                                     object->height, &explosion->position,
                                     radius, radius)) {
        continue;
      }
      if ((explosion->field_0x24 & 8) != 0) {
        x = object->v80.x - explosion->position.x;
        z = object->v80.z - explosion->position.z;
        if (x == 0.0f && z == 0.0f) {
          x = qrand() * (1.0f / 65535.0f) - 0.5;
          z = qrand() * (1.0f / 65535.0f) - 0.5;
        }
        squared = x * x + z * z;
        inverse = 1.0f / NuFsqrt(squared);
        normalized = x * inverse;
        object->f200 = normalized * g_unk00962244;
        normalized = (f32)(z * inverse);
        object->f208 = normalized * g_unk00962244;
      }
      if (hit_character || (explosion->field_0x24 & 1) == 0) {
        continue;
      }
      if ((object->collide_mask & explosion->hit_mask) != 0 ||
          target == explosion->object || target->f1534 > 0.0f ||
          ((target->flags1410 & 0x4000000) != 0 &&
           (target->invulnerable_except & 0x200) == 0)) {
        continue;
      }
      if (object->b24c != -1 && !(target->flicker_time <= 0.0f) &&
          (explosion->field_0x24 & 0x2000) == 0) {
        continue;
      }
      if (explosion->object != 0 &&
          (Arcade_GetMode(0) != 0 || (explosion->field_0x24 & 0x10010) == 0) &&
          (object->b24c != -1 || explosion->object->b24c == -1) &&
          (object->b24c == -1 ||
           (explosion->object->b24c != -1 && target->f11cc != 1.0f)) &&
          ((explosion->object->flags1f8 ^ object->flags1f8) & 1) == 0) {
        continue;
      }
      explosion->hit_mask |= object->collide_mask;
      vulnerable = 1;
      if ((f64)target->f11cc >= (f64)0.99f) {
        ObjHitShield(explosion->object, target, target->shield_hitpoints, 0);
        if ((explosion->field_0x24 & 0x20) == 0) {
          vulnerable = 0;
        }
      }
      if (vulnerable && !FUN_005dfb50((Obj005dfb50 *)target)) {
        if ((object->b1fc & 0x80) != 0 && Player_HasInvincibility(target)) {
          damage = 0;
        } else if ((explosion->field_0x24 & 0x800) != 0 &&
                   (target->flags140c & 0x80000000) == 0) {
          damage = -1;
        } else if ((explosion->field_0x24 & 0x20) != 0 &&
                   (target->flags140c & 0x80000000) == 0 &&
                   target->current_hp > 0) {
          damage = -1;
        } else {
          damage = explosion->field_0x32;
        }
        source = explosion->object;
        if (source == 0) {
          if (explosion->field_0x33 == 0) {
            source = Player[0];
          } else if (explosion->field_0x33 == 1) {
            source = Player[1];
          }
        }
        hit_flags = explosion->field_0x28 | 0x200;
        if (source != 0) {
          hit_flags |= ObjHitObj_Flags(source);
        }
        if ((explosion->field_0x24 & 0x200) != 0) {
          hit_flags |= 0x4000;
        }
        if (ObjHitObj(source, target, damage, hit_flags, 0, 1) == 2) {
          if (source != 0) {
            NewRumble(source->p112c->pad0, 0.5f, 0);
          }
          ++explosion->field_0x30;
          if ((explosion->field_0x24 & 0x200) != 0 &&
              (explosion->field_0x33 == 0 || explosion->field_0x33 == 1) &&
              Arcade != 0) {
            if (object->b24c == 0 || object->b24c == 1) {
              Arcade_PlayerKilled(object->b24c == 0, 0);
            } else if (object->b24c == -1) {
              Arcade_PadLight((i8)explosion->field_0x33);
            }
          }
        }
        FUN_005f6eb0((Unk5f6eb0Obj *)explosion);
      }
      hit_character = 1;
    }
  }
  if (!hit_character && (explosion->field_0x24 & 2) != 0) {
    if ((explosion->field_0x24 & 0x10) != 0) {
      hit_type = 3;
    } else if ((explosion->field_0x24 & 0x100) != 0) {
      hit_type = 7;
    } else if ((explosion->field_0x24 & 0x200) != 0) {
      hit_type = 8;
    } else {
      hit_type = (explosion->field_0x24 & 0x8000) != 0 ? 9 : 2;
    }
    if (GizmoBlowUp_Hit((BoltObj_s *)explosion->object, &explosion->position, 1,
                        radius, &minimum, &maximum, 0, hit_type, 0)) {
      FUN_005f6eb0((Unk5f6eb0Obj *)explosion);
      return;
    }
  }
  if (!((explosion->field_0x24 & 0x100) == 0 &&
        (explosion->field_0x24 & 4) != 0)) {
    return;
  }
  bolt.owner = (BoltObj_s *)explosion->object;
  bolt.active = 0;
  bolt.flags = 0x200;
  points[1] = explosion->position;
  bolt.position = explosion->position;
  bolt.type_id = 1;
  bolt.type = BoltType_FindByID(1, (BTWorld_s *)g_unk00960894);
  if (Bolt_HitParts(&bolt, points, &minimum, &maximum, radius, 0) != 0) {
    FUN_005f6eb0((Unk5f6eb0Obj *)explosion);
  }
}

struct ExplOwner5f7710 {
  char pad0[0x1fc];
  u32 flags_1fc;
};

// FUNCTION: LEGOBATMAN 0x005f7710
void UpdateExplosions(void) {
  i32 i;
  EXPLOSION *explosion = Explosions;
  f32 time;
  for (i = 0; i < 8; ++i, ++explosion) {
    if (explosion->field_0x1c < explosion->field_0x20) {
      time = FRAMETIME + explosion->field_0x1c;
      explosion->field_0x1c = time;
      if (explosion->field_0x1c >= explosion->field_0x20) {
        explosion->field_0x1c = explosion->field_0x20;
      } else {
        if (explosion->object != 0 &&
            (((ExplOwner5f7710 *)explosion->object)->flags_1fc & 1) == 0) {
          explosion->object = 0;
        }
        UpdateExplosion_Generic(explosion);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005f7a60
void LoadPartFile(WORLDINFO_s *world) {
  char path[256];
  world->page_part = -1;
  edpartSetParticlePage(world->page_pp);

  if ((world->current_level->flags & 0xe0) == 0) {
    sprintf(path, "%s.par", world->config_file);
    if (NuFileExists(path) > 0) {
      world->page_part = edpartLoadPage(path, 1, world->current_gscn);
    }
    world->part_debris_sys =
        InitPartDebris(&world->giz_buffer, &world->giz_end, 0x40, PDEBCOUNT,
                       PDebNameList, world->page_part);
  }
}

// TCS layout, from saga-pc legoapi/items/objects/objectsall.h

// TCS layout, from saga-pc legoapi/items/objects/objectsall.h

i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count);

extern i32 part_debris_count;

void edpartStartPage(char page);

struct Unk005f7b30View {
  char pad0[0x2ae0];
  i32 page;
};

// FUNCTION: LEGOBATMAN 0x005f7b30
void FUN_005f7b30(Unk005f7b30View *a) {
  if (a->page != -1) {
    edpartStartPage((char)a->page);
  }
}

void edpartStopPage(char page);

// FUNCTION: LEGOBATMAN 0x005f7b50
void FUN_005f7b50(Unk005f7b30View *a) {
  if (a->page != -1) {
    edpartStopPage((char)a->page);
  }
}

// from saga-pc legoapi/parts.c
// FUNCTION: LEGOBATMAN 0x005f7b70
void AddPartDebris(PARTDEBRISSYS *sys, i32 index, NUVEC *position) {
  i32 effect;

  if (sys == NULL || index < 0 || index >= part_debris_count) {
    return;
  }
  effect = sys->entries[index].id;
  if (effect == -1) {
    return;
  }
  AddFiniteShotPART(effect, position, 1);
}

extern nuvec_s g_unk009c59e4;
extern f32 g_unk009622fc;
extern f32 brickimpactwait;
extern f32 g_unk008514cc;
extern "C" f32 NuVecMagSqr(nuvec_s *v);
extern "C" void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void KillPart(PART_s *part, i32 reason);
void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume);
i32 FUN_0073c990(f32 v);

// FUNCTION: LEGOBATMAN 0x005f7bb0
void FUN_005f7bb0(PART_s *part) {
  f32 t = NuVecMagSqr(&g_unk009c59e4);
  nuvec_s *v80;
  if (t > 0.0f) {
    part->f22c = part->f22c + 1.0;
    if (g_unk009622fc < part->f22c)
      KillPart(part, 0);
  }
  v80 = (nuvec_s *)((char *)part + 0x80);
  if (NuVecMagSqr(v80) < t)
    NuVecAdd(v80, &g_unk009c59e4, v80);
  if (brickimpactwait <= 0.0f) {
    f32 m = NuVecMag(v80);
    if (m > 0.0f) {
      if (m > 1.0f)
        m = 1.0f;
      GameAudio_PlaySfxAndSetVolume(
          0x50, (nuvec_s *)((char *)part + 0x30),
          NuSinApprox(0x4000 - (i32)((1.0f - m) * -16384.0)));
      brickimpactwait = g_unk008514cc;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005f7cc0
void PartStop_Flickerer(PART_s *part) {
  part->f100 = 5.0f;
  if ((part->b21a & 1) != 0)
    part->f100 = 2.5f;
  else if ((part->b21a & 2) != 0)
    part->f100 = 10.0f;
}

struct nuhspecial_s;
i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);
extern i32 MAXPARTS;

struct Part8380 {
  char pad0[0x30];
  nuvec_s position; // 0x30
  char pad3c[0x80 - 0x3c];
  nuvec_s velocity; // 0x80
  char pad8c[0xd4 - 0x8c];
  void *owner; // 0xd4
  char padd8[0x10c - 0xd8];
  u32 flags10c; // 0x10c
  char pad110[0x148 - 0x110];
  u8 flags148;
  char pad149[7];
  char special150[0x250 - 0x150];
};
extern Part8380 *Part;

extern u32 PickupFlickerFrame;

// FUNCTION: LEGOBATMAN 0x005f7d00
i32 FUN_005f7d00(PART_s *part) {
  i32 result = 1;
  if (part->f100 > 0.0f && PickupFlickerFrame % 6 >= 3) {
    u8 b = part->b21a;
    if (b & 0x40) {
      if (((Part8380 *)part)->flags148 & 2) {
        result = 0;
      }
    } else {
      f32 limit = 2.0f;
      if (b & 1) {
        limit = 1.0f;
      } else if (b & 2) {
        limit = 4.0f;
      }
      if (part->f100 < limit) {
        result = 0;
      }
    }
  }
  return result;
}

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
i32 LineIntersectSphere(nuvec_s *origin, nuvec_s *direction, nuvec_s *center,
                        f32 radius_squared, f32 *distance_squared);

// FUNCTION: LEGOBATMAN 0x005f7d90
Part8380 *FUN_005f7d90(void *owner, nuvec_s *position, f32 radius, u32 flags,
                       f32 range) {
  f32 radius_squared = radius * radius;
  Part8380 *nearest = 0;
  Part8380 *part = Part;
  f32 nearest_distance = range > 0.0f ? range : 100.0f;
  f32 distance;
  i32 i;
  for (i = 0; i < MAXPARTS; ++i, ++part) {
    if ((part->flags148 & 1) == 0 || part->owner == owner ||
        (part->flags10c & flags) != flags) {
      continue;
    }
    if (range > 0.0f) {
      distance = NuVecDistSqr(&part->position, position, 0);
      if (distance < nearest_distance) {
        nearest_distance = distance;
        nearest = part;
      }
    } else {
      f32 speed = NuVecMag(&part->velocity);
      if (speed != 0.0f) {
        nuvec_s direction;
        f32 reciprocal = 1.0f / speed;
        f32 half_speed;
        f32 limit;
        NuVecScale(&direction, &part->velocity, reciprocal);
        half_speed = speed * 0.5;
        distance = NuVecDistSqr(&part->position, position, 0);
        limit = half_speed * half_speed;
        if (distance < limit &&
            LineIntersectSphere(&part->position, &direction, position,
                                radius_squared, 0)) {
          nearest_distance = distance;
          nearest = part;
        }
      }
    }
  }
  return nearest;
}

extern nuvec_s g_unk0095fd20;
// GLOBAL: LEGOBATMAN 0x009623a0
static i32 g_unk009623a0 = 30;
extern u16 temp_zrot;
extern u16 temp_xrot;
extern f32 AreaPickupScale;
extern f32 AreaPickupGravity;
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
void NuVecRotateY(nuvec_s *out, nuvec_s *v, i32 angle);
void NuVecRotateZ(nuvec_s *out, nuvec_s *v, i32 angle);
void NuVecRotateX(nuvec_s *out, nuvec_s *v, i32 angle);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);

// FUNCTION: LEGOBATMAN 0x005f7f40
void FUN_005f7f40(nuvec_s *out, nuvec_s *normal, f32 scale) {
  if (normal != 0) {
    i32 spread;
    u16 z_random;
    u16 x_random;
    FindAnglesZX(normal, 0, 0);
    *out = g_unk0095fd20;
    spread = g_unk009623a0 * 2 + 1;
    z_random = (u16)(qrand() / (65535 / ((spread << 16) / 360) + 1) -
                     ((g_unk009623a0 << 16) / 360));
    x_random = (u16)(qrand() / (65535 / ((spread << 16) / 360) + 1) -
                     ((g_unk009623a0 << 16) / 360));
    NuVecRotateZ(out, out, (u16)(z_random + temp_zrot));
    NuVecRotateX(out, out, (u16)(x_random + temp_xrot));
    NuVecScale(out, out, scale);
  } else {
    f64 random = (f64)qrand() * (f64)(1.0f / 65535.0f);
    out->x = (f32)(random + random - 1.0);
    if (AreaPickupGravity == 0.0f) {
      out->y = 0.0f;
    } else {
      out->y = (f64)qrand() * (1.0f / 65535.0f) + 1.0;
    }
    random = (f64)qrand() * (f64)(1.0f / 65535.0f);
    out->z = (f32)(random + random - 1.0);
    NuVecScale(out, out, AreaPickupScale);
  }
}

float NuVecDot(nuvec_s *a, nuvec_s *b);
float NuVecNorm(nuvec_s *out, nuvec_s *v);
i32 NuAtan2D(f32 dx, f32 dy);
extern nuvec_s v001;

struct BoltTypeTargetView {
  u8 pad0[0x58];
  u64 flags58; // 0x58
  u8 pad60[4];
  f32 near_dist;  // 0x64
  f32 mid_dist;   // 0x68
  u16 near_angle; // 0x6c
  u16 mid_angle;  // 0x6e
  u16 far_angle;  // 0x70
};

struct TargeterView {
  u8 pad0[0x1150];
  Part8380 *collision_target; // 0x1150
};

// FUNCTION: LEGOBATMAN 0x005f80c0
Part8380 *FUN_005f80c0(TargeterView *object, nuvec_s *position,
                       nuvec_s *direction, f32 radius, f32 range_squared,
                       i32 directional, i32 bolt_id) {
  Part8380 *previous = 0;
  nuvec_s aim = *direction;
  nuvec_s delta;
  nuvec_s minimum;
  nuvec_s maximum;
  BoltTypeTargetView *bolt = (BoltTypeTargetView *)BoltType_FindByID(
      bolt_id, (BTWorld_s *)g_unk00960894);
  Part8380 *part = Part;
  Part8380 *best = 0;
  f32 nearest_distance = range_squared;
  f32 distance;
  f32 dot;
  u16 angle;
  i32 i;
  minimum.x = position->x - radius;
  minimum.z = position->z - radius;
  maximum.x = position->x + radius;
  maximum.z = position->z + radius;
  if (directional != 0) {
    aim = *direction;
    if ((bolt->flags58 & 0x20000) != 0) {
      aim.y = 0.0f;
      NuVecNorm(&aim, &aim);
    }
  }
  for (i = 0; i < MAXPARTS; ++i, ++part) {
    if ((part->flags148 & 1) == 0 ||
        ((part->flags10c & 0x8000000) == 0 && (part->flags10c & 0xa) != 0xa)) {
      continue;
    }
    if (part->position.x < minimum.x || part->position.x > maximum.x ||
        part->position.z < minimum.z || part->position.z > maximum.z) {
      continue;
    }
    distance = NuVecDistSqr(&part->position, position, &delta);
    if (!(distance < range_squared)) {
      continue;
    }
    if (directional == 0) {
      NuVecRotateY(&aim, &v001,
                   NuAtan2D(part->position.x - position->x,
                            part->position.z - position->z));
    }
    if ((bolt->flags58 & 0x20000) != 0) {
      delta.y = 0.0f;
    }
    NuVecNorm(&delta, &delta);
    dot = NuVecDot(&delta, &aim);
    if (distance < bolt->near_dist && directional != 0) {
      angle = bolt->near_angle;
    } else if (bolt->mid_dist > distance) {
      angle = bolt->mid_angle;
    } else {
      angle = bolt->far_angle;
    }
    if (!(dot > NuCosApprox(angle)) || !(distance < nearest_distance)) {
      continue;
    }
    if (part == object->collision_target) {
      previous = part;
    } else {
      nearest_distance = distance;
      best = part;
    }
  }
  if (best == 0 && previous != 0) {
    best = previous;
  }
  return best;
}

// FUNCTION: LEGOBATMAN 0x005f8380
Part8380 *FindPartBySpecial(nuhspecial_s *special) {
  if (special == 0) {
    return 0;
  }
  Part8380 *p = Part;
  for (i32 i = 0; i < MAXPARTS; i++, p++) {
    if ((p->flags148 & 1) &&
        NuSpecialCompare((nuhspecial_s *)p->special150, special) != 0) {
      return p;
    }
  }
  return 0;
}

struct KpMtx {
  f32 m[16];
};
struct KpPartParams {
  KpMtx *matrix;            // 0x00
  u32 pad04;                // 0x04
  nuvec_s *velocity;        // 0x08
  u32 pad0c[2];             // 0x0c
  f32 f14;                  // 0x14
  f32 f18;                  // 0x18
  f32 gravity;              // 0x1c
  u32 pad20;                // 0x20
  void *special;            // 0x24
  u32 pad28;                // 0x28
  u32 flags;                // 0x2c
  u32 pad30[3];             // 0x30
  void (*impact)(PART_s *); // 0x3c
  u32 pad40[4];             // 0x40
  void (*stop)(PART_s *);   // 0x50
  u32 pad54;                // 0x54
  i32 (*draw)(PART_s *);    // 0x58
  u32 pad5c[(0x9c - 0x5c) / 4];
  f32 time_step;  // 0x9c
  u32 pada0;      // 0xa0
  void *lighting; // 0xa4
  u32 pada8[(0xd4 - 0xa8) / 4];
  u8 bd4; // 0xd4
  u8 padd5;
  u16 padd6;
};
struct KpGameChar {
  void *make_layer_list; // 0x00
  u32 pad04[(0xbc - 4) / 4];
  f32 fbc; // 0xbc
  u32 pad0c0[(0x144 - 0xc0) / 4];
  u32 flags144; // 0x144
  u32 pad148;
  u32 flags14c; // 0x14c
  u32 pad150[(0x164 - 0x150) / 4];
  i32 layer_mask_dead; // 0x164
};
struct KpCharData {
  u32 pad0;
  u32 model_flags; // 0x04
  u32 pad08[(0x24 - 8) / 4];
  KpGameChar *gc; // 0x24
};
struct KpRenderPart {
  u32 pad0;
  void **specials; // 0x04
  u32 pad8[3];
};
struct KpHierarchy {
  u32 pad0[0x168 / 4];
  i32 joint_count; // 0x168
  u32 pad16c[(0x194 - 0x16c) / 4];
  KpRenderPart *render_parts; // 0x194
};
struct KpModel {
  u32 pad0;
  KpHierarchy *hier; // 0x04
};
struct KpObj {
  u32 pad0[2];
  u32 packet[(0x50 - 8) / 4]; // 0x08
  KpModel *model;             // 0x50
  KpCharData *cd;             // 0x54
  u32 pad58[(0x68 - 0x58) / 4];
  f32 vx, vy, vz; // 0x68
  u32 pad74[(0xb8 - 0x74) / 4];
  KpMtx world; // 0xb8
  u32 pad0f8[(0x530 - 0xf8) / 4];
  u32 light_data[1]; // 0x530
  u32 pad534[(0x9d8 - 0x534) / 4];
  u16 pad9d8;
  u8 pad9da;
  i8 b9db; // 0x9db
  u32 pad9dc[(0x128c - 0x9dc) / 4];
  f32 rvx, rvy, rvz; // 0x128c
  u32 pad1298[(0x1584 - 0x1298) / 4];
  u32 layers1584; // 0x1584
};

extern i32 VehicleArea;
// GLOBAL: LEGOBATMAN 0x00960574
extern i32 g_unk00960574;
// GLOBAL: LEGOBATMAN 0x0095ea64
extern void *g_unk0095ea64;
// GLOBAL: LEGOBATMAN 0x0095e070
extern KpPartParams Default_ADDPART;
// GLOBAL: LEGOBATMAN 0x00ad05d8
extern u32 ZeroRTL;
extern "C" {
void SetKillPartMom(nuvec_s *momentum);
u32 FUN_004269a0(u32 bits, void *obj);
void EvalModelAnim(void *model, void *packet, void *world, KpMtx *joints,
                   void *a, void *b, void *c, u32 layer_mask);
void NuMtxMul(KpMtx *out, KpMtx *a, KpMtx *b);
PART_s *AddPart(KpPartParams *params);
f32 FUN_005f7790(i32 angle);
}
u64 Cheats_CheckFlags(u64 flags);

// STUB: LEGOBATMAN 0x005f83e0
void FUN_005f83e0(KpObj *obj, i32 animation, i32 excluded, i32 mode,
                  f32 vertical_scale, i32 use_reset_velocity, u16 *angle,
                  f32 amp, u8 arg28) {
  u32 layers;
  nuvec_s momentum;
  KpPartParams params;
  KpMtx matrix;
  KpMtx joints[64];
  i16 render_indices[32];
  i32 count;
  i32 k;
  KpCharData *cd = obj->cd;
  if (!(cd->gc->flags144 & 0x40010000)) {
    layers = FUN_004269a0(cd->gc->layer_mask_dead, obj);
  } else {
    layers = obj->layers1584;
  }
  if (animation != -1) {
    layers = 1u << animation;
  } else if (excluded != -1) {
    layers &= ~(1u << excluded);
  }
  g_unk0095ea64 = obj->cd->gc->make_layer_list;
  EvalModelAnim(obj->model, obj->packet, &obj->world, joints, 0, 0, 0, layers);
  count = ((i32 (*)(KpModel *, i16 *, u32))obj->cd->gc->make_layer_list)(
      obj->model, render_indices, layers);
  for (k = 0; k < count; k++) {
    i16 layer = render_indices[k];
    if (layer == -1) {
      continue;
    }
    if (animation != -1 && layer != animation) {
      continue;
    }
    if (excluded != -1 && layer == excluded) {
      continue;
    }
    KpHierarchy *hier = obj->model->hier;
    KpRenderPart *rp = &hier->render_parts[layer];
    if (rp->specials == 0) {
      continue;
    }
    i32 joint;
    KpMtx *jm = joints;
    for (joint = 0; joint < hier->joint_count; joint++, jm++) {
      if (rp->specials[joint] == 0) {
        continue;
      }
      {
        PART_s *part;
        if (VehicleArea != 0 && (obj->cd->model_flags & 0x2000) &&
            obj->cd->gc->fbc > 0.0f) {
          NuMtxMul(&matrix, jm, &obj->world);
          SetKillPartMom(&momentum);
          NuVecScale(&momentum, &momentum, 4.0f);
          momentum.y += 6.0;
          params = Default_ADDPART;
          momentum.x += obj->vx * 0.75;
          momentum.y += obj->vy * 0.75;
          momentum.z += obj->vz * 0.75;
          params.matrix = &matrix;
          params.velocity = &momentum;
          params.f14 = 0.4f;
          params.f18 = 0.4f;
          params.gravity = -10.0f;
        } else if (VehicleArea != 0 && (obj->cd->model_flags & 0x2000) &&
                   (obj->cd->gc->flags14c & 0x2000) &&
                   obj->b9db == g_unk00960574) {
          NuMtxMul(&matrix, jm, &obj->world);
          SetKillPartMom(&momentum);
          NuVecScale(&momentum, &momentum, 4.0f);
          momentum.y += 2.0;
          params = Default_ADDPART;
          momentum.x += obj->vx * 0.75;
          momentum.y += obj->vy * 0.75;
          momentum.z += obj->vz * 0.75;
          params.matrix = &matrix;
          params.velocity = &momentum;
          params.flags = 0x100;
          params.f14 = 0.4f;
          params.f18 = 0.4f;
          params.gravity = -5.0f;
        } else if (VehicleArea != 0 && (obj->cd->model_flags & 0x2000)) {
          NuMtxMul(&matrix, jm, &obj->world);
          SetKillPartMom(&momentum);
          NuVecScale(&momentum, &momentum, 4.0f);
          momentum.y += 2.0;
          params = Default_ADDPART;
          momentum.x += obj->vx * 0.75;
          momentum.y += obj->vy * 0.75;
          momentum.z += obj->vz * 0.75;
          params.matrix = &matrix;
          params.velocity = &momentum;
          params.f14 = 0.4f;
          params.f18 = 0.4f;
          params.gravity = -5.0f;
        } else {
          SetKillPartMom(&momentum);
          momentum.y += vertical_scale;
          if (animation != -1) {
            momentum.y += 1.0;
          }
          if (obj->cd->model_flags & 0x2000) {
            momentum.x += obj->vx * 0.75;
            momentum.y += obj->vy * 0.75;
            momentum.z += obj->vz * 0.75;
          } else if (use_reset_velocity != 0) {
            momentum.x += obj->rvx * 0.75;
            momentum.y += obj->rvy * 0.75;
            momentum.z += obj->rvz * 0.75;
          } else if (angle != 0) {
            momentum.x += FUN_005f7790(*angle) * amp;
            momentum.z += FUN_005f7790(*angle + 0x4000) * amp;
          }
          NuMtxMul(&matrix, jm, &obj->world);
          params = Default_ADDPART;
          params.matrix = &matrix;
          params.velocity = &momentum;
          params.f14 = 0.1f;
          params.f18 = 0.1f;
          params.gravity = -5.0f;
        }
        params.special = rp->specials[joint];
        if (Cheats_CheckFlags(1)) {
          params.lighting = &ZeroRTL;
        } else {
          params.lighting = obj->light_data;
        }
        if (mode != 0) {
          params.flags |= 0x90;
        } else {
          params.flags |= 0x480;
        }
        params.time_step = FRAMETIME;
        params.bd4 = arg28;
        params.stop = PartStop_Flickerer;
        params.draw = (i32 (*)(PART_s *))FUN_005f7d00;
        params.impact = FUN_005f7bb0;
        part = AddPart(&params);
        if (part != 0) {
          part->f100 = qrand() * (1.0f / 65535.0f) * 2.0f + 7.0f;
        }
      }
    }
  }
}
// FUNCTION: LEGOBATMAN 0x005fb060
AREADATA *Area_FindByName(char *name, i32 *indexDest) {
  if (name != 0) {
    for (i32 i = 0; i < AREACOUNT; i++) {
      if (NuStrICmp(ADataList[i].file, name) == 0) {
        if (indexDest != 0) {
          *indexDest = i;
        }
        return &ADataList[i];
      }
    }
  }

  if (indexDest != 0) {
    *indexDest = -1;
  }

  return 0;
}

typedef struct AREAFIXUP {
  char *name;
  AREADATA **area;
} AREAFIXUP;

// FUNCTION: LEGOBATMAN 0x005fb0e0
void Areas_FixUp(AREAFIXUP *fixup) {
  if (fixup != 0) {
    char *name = fixup->name;
    while (name != 0) {
      if (fixup->area != 0) {
        *fixup->area = Area_FindByName(name, 0);
      }
      fixup++;
      name = fixup->name;
    }
  }
  for (i32 i = 0; i < AREACOUNT; i++) {
    if (ADataList[i].flags & 0x40) {
      for (i32 j = 0; j < ADataList[i].level_count; j++) {
        LDataList[ADataList[i].levels[j]].flags |= 0x1000000;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005fb1e0
LEVELDATA *Area_FindStatusLevel(AREADATA *area, i32 *indexDest) {
  if (indexDest != 0) {
    *indexDest = -1;
  }

  if (area != 0) {
    for (i32 i = 0; i < area->level_count; i++) {
      if (LDataList[area->levels[i]].flags & 0x400) {
        if (indexDest != 0) {
          *indexDest = area->levels[i];
        }
        return &LDataList[area->levels[i]];
      }
    }
  }

  return 0;
}

// FUNCTION: LEGOBATMAN 0x005fb260
// close: orig keeps `level` in ebx (spilled) and the 0xe0 mask in bl;
// this recomputes level from levelIdx*0x150 and tests with an immediate.
LEVELDATA *Area_FindNextPlayLevel(i32 levelIdx) {
  LEVELDATA *list = LDataList;
  LEVELDATA *level = &list[levelIdx];
  i32 areaIdx = list[levelIdx].area_index;
  i32 i = list[levelIdx].area_level_index;
  const u8 mask = 0xe0;

  if (areaIdx != -1) {
    for (; i < ADataList[areaIdx].level_count - 1; i++) {
      i32 idx = ADataList[areaIdx].levels[i];
      if ((list[idx].flags & mask) == 0) {
        return &list[idx];
      }
    }
  }
  return level;
}

struct AreaExtraModel {
  i16 *model_list; // 0x0
  i32 type;        // 0x4
  i16 *extra_id;   // 0x8
};

struct AreaGCDataView {
  char pad0[0x22b];
  i8 movement_type; // 0x22b
  char pad22c[0x240 - 0x22c];
};

extern "C" i32 InModelList(APICHARACTERMODELLIST_s *list, i32 id,
                           i32 *out_index);
// GLOBAL: LEGOBATMAN 0x00aca45c
extern APICHARACTERMODELLIST_s Area_PlayerModelList[];
// GLOBAL: LEGOBATMAN 0x00acb82c
extern AreaGCDataView *GCDataList;

// FUNCTION: LEGOBATMAN 0x005fb300
static void AddToModelList(APICHARACTERMODELLIST_s *list, i32 *count, i32 max,
                           i32 id, i32 type, AreaExtraModel *extra, u8 flag) {
  i32 index;
  i32 sel;
  i16 *m;
  i16 *e;
  i16 v;

  if (InModelList(list, id, &index) != 0) {
    if (type == 2) {
      list[index].load = 2;
    }
  } else if (*count < max) {
    list[*count].model_id = (i16)id;
    list[*count].load = (u8)type;
    list[*count].pad03 = flag;
    *count = *count + 1;
    list[*count].model_id = -1;
  }
  if (extra != 0 && list != Area_PlayerModelList && type != 0) {
    sel = -1;
    for (; (m = extra->model_list) != 0 || extra->type != -1; extra++) {
      if ((e = extra->extra_id) != 0 && (v = *e) != -1) {
        if (m != 0) {
          if (*m != -1 && id == *m) {
            sel = v;
          }
        } else if (GCDataList[id].movement_type == extra->type) {
          sel = v;
        }
        if (sel != -1 && *count < max) {
          if (InModelList(list, sel, 0) == 0) {
            list[*count].model_id = (i16)sel;
            list[*count].load = (u8)type;
            list[*count].pad03 = 2;
            *count = *count + 1;
            list[*count].model_id = -1;
          }
        }
      }
    }
  }
}

typedef struct AreaModelEntry {
  i16 id;
  u8 flag;
  u8 attr;
} AreaModelEntry;

// Stand-in for 0x005facd0 (lives in unk_005fa140.cpp): gives Area_Configure
// its register convention.
static void Area_ShuffleModelList(AreaModelEntry *list, i32 count) {
  AreaModelEntry tmp[48];
  i32 i;
  i32 n;
  AreaModelEntry *out;

  NuMemCpy(tmp, list, count * 4);
  n = 0;
  for (i = 0; i < count; i++) {
    if (tmp[i].attr & 0x10) {
      list[n] = tmp[i];
      n++;
    }
  }
  i = 0;
  if (0 < count) {
    out = list + n;
    do {
      if ((tmp[i].attr & 0x10) == 0) {
        *out = tmp[i];
        out++;
      }
      i++;
    } while (i < count);
  }
}

typedef struct SUPERCOUNTER {
  u8 data[0x51c];
} SUPERCOUNTER;

void SuperCounterConfig_Reset(SUPERCOUNTER *counter);
i32 SuperCounterConfig_ParseLine(SUPERCOUNTER *counter, NUFPAR *parser);

struct AreaConfigView {
  char dir[0x40];           // 0x00
  char file[0x20];          // 0x40
  i16 levels[0xe];          // 0x60
  u32 flags;                // 0x7c
  f32 object_scale;         // 0x80
  u8 index;                 // 0x84
  u8 level_count;           // 0x85
  u8 pad86;                 // 0x86
  u8 super_counter_count;   // 0x87
  void *super_counters;     // 0x88
  u16 challenge_trial_time; // 0x8c
  u8 pad8e[2];
  i16 area_music; // 0x90
  u8 pad92[0x98 - 0x92];
  i32 story_coins;    // 0x98
  i32 freeplay_coins; // 0x9c
  u8 pada0[3];
  u8 alternative_count; // 0xa3
  void *alternatives;   // 0xa4
  u8 pada8[0xb8 - 0xa8];
  f32 icon_scale; // 0xb8
};

#define AreaList ((AreaConfigView *)ADataList)

struct AreaLevelLoad {
  i16 level;  // 0x0
  i16 first;  // 0x2
  i16 second; // 0x4
  u8 story : 1;
  u8 freeplay : 1;
};

struct AreaAlternative {
  i16 character;
  i16 alternative;
};

struct AreaMissionData {
  i16 find_character;
};

struct AreaMissionSys {
  u32 pad0;
  AreaMissionData *mission; // 0x4
  u8 pad8[0x1f - 8];
  u8 party_count; // 0x1f
  i16 party[1];   // 0x20
};

struct GIZAIMESSAGESYS_s;
struct GIZAIMESSAGE_s {
  u8 pad0[0x2c];
  i8 output_values[8]; // 0x2c
  i8 output_count;     // 0x34
  u8 pad35;
  u16 flags; // 0x36
};

GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys, char const *name,
                                  GIZAIMESSAGE_s *message);
// GLOBAL: LEGOBATMAN 0x00ad210c
extern GIZAIMESSAGESYS_s *gizaimessagesys;

struct NuPadUnk006dd5b0;
void NuPadUnk006dd5b0(struct NuPadUnk006dd5b0 *p);
NUFPAR *NuFParCreate(char *filename);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);
LEVELDATA *Level_FindByName(char *name, i32 *idx_out);
i32 CharIDFromName(char *name);
void *Mission_Active(void *ms);

// GLOBAL: LEGOBATMAN 0x00acd7f8
extern void *MissionSys;
// GLOBAL: LEGOBATMAN 0x00acb7e4
extern i32 g_unk00acb7e4;
// GLOBAL: LEGOBATMAN 0x00a95900
extern i32 AreaMusic;
// GLOBAL: LEGOBATMAN 0x00a958bc
extern VARIPTR g_unk00a958bc;
// GLOBAL: LEGOBATMAN 0x00aca270
extern i32 Area_PlayerModelCount;
// GLOBAL: LEGOBATMAN 0x00aca274
extern i16 Area_PlayerIDList[];
// GLOBAL: LEGOBATMAN 0x00aca288
extern APICHARACTERMODELLIST_s Area_StoryModelList[];
// GLOBAL: LEGOBATMAN 0x00aca488
extern i32 Area_StoryModelCount;
// GLOBAL: LEGOBATMAN 0x00aca350
extern APICHARACTERMODELLIST_s Area_FreePlayModelList[];
// GLOBAL: LEGOBATMAN 0x00aca414
extern i32 Area_FreePlayModelCount;
// GLOBAL: LEGOBATMAN 0x00aca490
extern APICHARACTERMODELLIST_s Area_MissionModelList[];
// GLOBAL: LEGOBATMAN 0x00aca484
extern i32 Area_MissionModelCount;
// GLOBAL: LEGOBATMAN 0x00aca210
extern AreaLevelLoad LevelLoad[];
// GLOBAL: LEGOBATMAN 0x00aca480
extern i32 LevelLoadCount;

// FUNCTION: LEGOBATMAN 0x005fb430
void Area_Configure(i32 area, i32 param, AreaExtraModel *models, i16 *s) {
  i32 index;
  i32 level_index;
  Area_PlayerModelCount = 0;
  Area_PlayerModelList[0].model_id = -1;
  Area_StoryModelCount = 0;
  Area_StoryModelList[0].model_id = -1;
  Area_FreePlayModelCount = 0;
  Area_FreePlayModelList[0].model_id = -1;
  Area_MissionModelCount = 0;
  Area_MissionModelList[0].model_id = -1;
  LevelLoad[0].level = -1;
  LevelLoadCount = 0;

  if (area != -1) {
    AreaMusic = AreaList[area].area_music;
    AreaList[area].super_counters = 0;
    AreaList[area].super_counter_count = 0;
    AreaList[area].alternatives = 0;
    AreaList[area].alternative_count = 0;
  } else {
    AreaMusic = -1;
  }

  if (Mission_Active(MissionSys) != 0 &&
      ((AreaMissionSys *)MissionSys)->party_count > 0) {
    i16 mission_characters[48];
    NuMemCpy(mission_characters, ((AreaMissionSys *)MissionSys)->party,
             ((AreaMissionSys *)MissionSys)->party_count * sizeof(i16));
    const u8 shuffle_count = ((AreaMissionSys *)MissionSys)->party_count;
    if (shuffle_count > 2) {
      for (index = 0; index < shuffle_count * 3; ++index) {
        const i32 first =
            qrand() /
            (0xffff / ((AreaMissionSys *)MissionSys)->party_count + 1);
        const i32 second =
            (qrand() /
                 (0xffff / (((AreaMissionSys *)MissionSys)->party_count - 1) +
                  1) +
             first) %
            ((AreaMissionSys *)MissionSys)->party_count;
        const i16 held = mission_characters[first];
        mission_characters[first] = mission_characters[second];
        mission_characters[second] = held;
      }
    }
    for (index = 0; index < ((AreaMissionSys *)MissionSys)->party_count;
         ++index) {
      if (Area_MissionModelCount < 0x30) {
        Area_MissionModelList[Area_MissionModelCount].model_id =
            mission_characters[index];
        Area_MissionModelList[Area_MissionModelCount].load = 1;
        ++Area_MissionModelCount;
      }
      if (Area_PlayerModelCount < 8) {
        Area_PlayerModelList[Area_PlayerModelCount].model_id =
            mission_characters[index];
        Area_PlayerModelList[Area_PlayerModelCount].load = 1;
        ++Area_PlayerModelCount;
      }
    }
    if (Area_MissionModelCount < 0x30) {
      Area_MissionModelList[Area_MissionModelCount].model_id =
          ((AreaMissionSys *)MissionSys)->mission->find_character;
      Area_MissionModelList[Area_MissionModelCount].load = 1;
      ++Area_MissionModelCount;
    }
    Area_MissionModelList[Area_MissionModelCount].model_id = -1;
  }

  char path[128];
  if (area != -1) {
    NuStrCpy(path, "levels\\");
    NuStrCat(path, AreaList[area].dir);
    NuStrCat(path, "\\");
    NuStrCat(path, AreaList[area].file);
    NuStrCat(path, ".txt");
  } else {
    NuStrCpy(path, "levels\\");
    NuStrCat(path, LDataList[param].dir);
    NuStrCat(path, "\\");
    NuStrCat(path, LDataList[param].name);
    NuStrCat(path, ".txt");
  }

  NUFPAR *fp = NuFParCreate(path);
  if (fp == 0) {
    Area_PlayerModelList[0].model_id = s[0];
    Area_PlayerModelList[0].load = 1;
    Area_PlayerModelList[1].model_id = s[1];
    Area_PlayerModelList[1].load = 1;
    Area_PlayerModelList[2].model_id = -1;
    Area_PlayerModelCount = 2;
    Area_StoryModelList[0].model_id = Area_PlayerModelList[0].model_id;
    Area_StoryModelList[0].load = 1;
    Area_StoryModelList[1].model_id = Area_PlayerModelList[1].model_id;
    Area_StoryModelList[1].load = 1;
    Area_StoryModelList[2].model_id = -1;
    Area_StoryModelCount = 2;
    Area_PlayerIDList[0] = Area_PlayerModelList[0].model_id;
    Area_PlayerIDList[1] = Area_PlayerModelList[1].model_id;
    Area_PlayerIDList[2] = -1;
    return;
  }

  SUPERCOUNTER counters[10];
  AreaAlternative alternatives[16];
  i32 in_counter = 0;
  i32 counter_count = 0;
  i32 alternative_count = 0;
  while (NuFParGetLine(fp) != 0) {
    if (NuFParGetWord(fp) == 0) {
      continue;
    }
    if (in_counter != 0) {
      i32 result = SuperCounterConfig_ParseLine(&counters[counter_count], fp);
      if (result != 0) {
        if (result == 2) {
          ++counter_count;
        }
        in_counter = 0;
      }
    } else if (NuStrICmp(fp->word_buf, "supercounter_start") == 0) {
      if (counter_count < 10) {
        SuperCounterConfig_Reset(&counters[counter_count]);
        in_counter = 1;
      }
    } else if (NuStrICmp(fp->word_buf, "character") == 0) {
      if (NuFParGetWord(fp) == 0) {
        continue;
      }
      const i32 character_id = CharIDFromName(fp->word_buf);
      if (character_id == -1 || NuFParGetWord(fp) == 0) {
        continue;
      }
      if (NuStrICmp(fp->word_buf, "player") == 0) {
        if (Area_MissionModelCount == 0) {
          AddToModelList(Area_PlayerModelList, &Area_PlayerModelCount, 8,
                         character_id, 1, models, 0);
        }
        AddToModelList(Area_StoryModelList, &Area_StoryModelCount, 0x30,
                       character_id, 1, models, 0);
      } else if (NuStrICmp(fp->word_buf, "resident") == 0) {
        u8 flags = 0;
        while (NuFParGetWord(fp) != 0) {
          if (NuStrICmp(fp->word_buf, "expendable") == 0) {
            flags |= 1;
          } else if (NuStrICmp(fp->word_buf, "boss") == 0) {
            flags |= 0x10;
          }
        }
        AddToModelList(Area_StoryModelList, &Area_StoryModelCount, 0x30,
                       character_id, 1, models, 0);
        AddToModelList(Area_FreePlayModelList, &Area_FreePlayModelCount, 0x30,
                       character_id, 1, models, flags);
        AddToModelList(Area_MissionModelList, &Area_MissionModelCount, 0x30,
                       character_id, 1, models, 0);
      } else if (NuStrICmp(fp->word_buf, "cutscene") == 0) {
        i32 add = 1;
        i32 load_type = 0;
        while (NuFParGetWord(fp) != 0) {
          if (NuStrICmp(fp->word_buf, "load_anims_anyway") == 0) {
            load_type = 2;
          } else if (g_unk00acb7e4 != 0 &&
                     NuStrICmp(fp->word_buf, "alternative") == 0) {
            if (NuFParGetWord(fp) != 0) {
              const i32 other = CharIDFromName(fp->word_buf);
              if (other != -1 &&
                  InModelList(Area_StoryModelList, other, 0) != 0 &&
                  alternative_count < 16) {
                alternatives[alternative_count].character = (i16)character_id;
                alternatives[alternative_count].alternative = (i16)other;
                ++alternative_count;
                add = 0;
              }
            }
          }
        }
        if (add != 0) {
          AddToModelList(Area_StoryModelList, &Area_StoryModelCount, 0x30,
                         character_id, load_type, models, 0);
        }
      }
    } else if (NuStrICmp(fp->word_buf, "streaming") == 0) {
      if (LevelLoadCount >= 12 || NuFParGetWord(fp) == 0) {
        continue;
      }
      if (NuStrICmp(fp->word_buf, "story_only") == 0) {
        LevelLoad[LevelLoadCount].story = 1;
        LevelLoad[LevelLoadCount].freeplay = 0;
        if (NuFParGetWord(fp) == 0) {
          continue;
        }
        goto found_word;
      }
      if (NuStrICmp(fp->word_buf, "freeplay_only") == 0) {
        LevelLoad[LevelLoadCount].story = 0;
        LevelLoad[LevelLoadCount].freeplay = 1;
        if (NuFParGetWord(fp) == 0) {
          continue;
        }
      } else {
        LevelLoad[LevelLoadCount].story = 1;
        LevelLoad[LevelLoadCount].freeplay = 1;
      }
    found_word:
      Level_FindByName(fp->word_buf, &level_index);
      if (level_index == -1 || LDataList[level_index].area_index != area) {
        continue;
      }
      for (index = 0; index < LevelLoadCount; ++index) {
        if (LevelLoad[index].level == level_index &&
            LevelLoad[index].story == LevelLoad[LevelLoadCount].story &&
            LevelLoad[index].freeplay == LevelLoad[LevelLoadCount].freeplay) {
          break;
        }
      }
      if (index != LevelLoadCount) {
        continue;
      }
      LevelLoad[LevelLoadCount].level = (i16)level_index;
      if (NuFParGetWord(fp) == 0) {
        continue;
      }
      Level_FindByName(fp->word_buf, &level_index);
      if (level_index == -1 || LDataList[level_index].area_index != area) {
        continue;
      }
      LevelLoad[LevelLoadCount].first = (i16)level_index;
      LevelLoad[LevelLoadCount].second = -1;
      if (NuFParGetWord(fp) != 0) {
        Level_FindByName(fp->word_buf, &level_index);
        if (level_index != -1 && LDataList[level_index].area_index == area) {
          LevelLoad[LevelLoadCount].second = (i16)level_index;
        }
      }
      if (LevelLoad[LevelLoadCount].second == -1) {
        LevelLoad[LevelLoadCount].second = LevelLoad[LevelLoadCount].first;
      }
      ++LevelLoadCount;
    } else if (area != -1 && NuStrICmp(fp->word_buf, "music") == 0) {
      if (NuFParGetWord(fp) != 0) {
        AreaConfigView *area_data = &AreaList[area];
        const i32 quiet = music_man.GetTrackHandle(1, fp->word_buf);
        const i32 action = music_man.GetTrackHandle(2, fp->word_buf);
        const i32 silence = music_man.GetTrackHandle(32, fp->word_buf);
        for (index = 0; index < area_data->level_count; ++index) {
          if ((LDataList[area_data->levels[index]].flags & 0xe2) == 2) {
            LDataList[area_data->levels[index]].music_tracks[0][0] = quiet;
            LDataList[area_data->levels[index]].music_tracks[1][0] = action;
            LDataList[area_data->levels[index]].music_tracks[2][0] = silence;
            LDataList[area_data->levels[index]].music_tracks[0][1] = quiet;
            LDataList[area_data->levels[index]].music_tracks[1][1] = action;
            LDataList[area_data->levels[index]].music_tracks[2][1] = silence;
          }
        }
      }
    } else if (NuStrICmp(fp->word_buf, "AIMessage") == 0) {
      if (NuFParGetWord(fp) != 0) {
        GIZAIMESSAGE_s *message =
            CheckGizAIMessage(gizaimessagesys, fp->word_buf, 0);
        if (message != 0) {
          message->flags |= 1;
          while (NuFParGetWord(fp) != 0) {
            char *output = NuStrIStr(fp->word_buf, "output");
            if (output != 0) {
              i32 slot = NuAToI(output + 6);
              if (NuFParGetWord(fp) != 0 && (u32)slot <= 7) {
                message->output_values[slot] = (i8)NuAToI(fp->word_buf);
                if (slot + 1 > message->output_count) {
                  message->output_count = (i8)(slot + 1);
                }
              }
            }
          }
        }
      }
    } else if (area != -1 && NuStrICmp(fp->word_buf, "story_coins") == 0) {
      AreaList[area].story_coins = NuFParGetInt(fp);
    } else if (area != -1 && NuStrICmp(fp->word_buf, "freeplay_coins") == 0) {
      AreaList[area].freeplay_coins = NuFParGetInt(fp);
    } else if (area != -1 && NuStrICmp(fp->word_buf, "timetrial_time") == 0) {
      AreaList[area].challenge_trial_time = (u16)NuFParGetInt(fp);
    } else if (NuStrICmp(fp->word_buf, "change_mass") != 0 &&
               NuStrICmp(fp->word_buf, "mass") != 0) {
      if (NuStrICmp(fp->word_buf, "icon_scale") == 0) {
        AreaList[area].icon_scale = NuFParGetFloat(fp);
      }
    } else {
      AreaList[area].object_scale = NuFParGetFloat(fp);
    }
  }
  NuPadUnk006dd5b0((struct NuPadUnk006dd5b0 *)fp);

  if (Area_PlayerModelCount == 0) {
    i32 player_id;
    if (Area_StoryModelList[0].model_id != -1) {
      player_id = Area_StoryModelList[0].model_id;
    } else if (Area_FreePlayModelList[0].model_id != -1) {
      player_id = Area_FreePlayModelList[0].model_id;
    } else {
      player_id = s[0];
    }
    if (player_id != -1) {
      Area_PlayerModelList[0].model_id = (i16)player_id;
      Area_PlayerModelList[0].load = 0;
      Area_PlayerModelList[1].model_id = (i16)player_id;
      Area_PlayerModelList[1].load = 0;
      Area_PlayerModelList[2].model_id = -1;
      Area_PlayerModelCount = 2;
    }
  } else if (Area_PlayerModelCount == 1) {
    Area_PlayerModelList[1].model_id = Area_PlayerModelList[0].model_id;
    Area_PlayerModelList[1].load = 1;
    Area_PlayerModelCount = 2;
  }

  Area_PlayerModelList[Area_PlayerModelCount].model_id = -1;
  Area_StoryModelList[Area_StoryModelCount].model_id = -1;
  Area_FreePlayModelList[Area_FreePlayModelCount].model_id = -1;
  Area_MissionModelList[Area_MissionModelCount].model_id = -1;
  Area_ShuffleModelList((AreaModelEntry *)Area_StoryModelList,
                        Area_StoryModelCount);
  Area_ShuffleModelList((AreaModelEntry *)Area_FreePlayModelList,
                        Area_FreePlayModelCount);
  Area_ShuffleModelList((AreaModelEntry *)Area_MissionModelList,
                        Area_MissionModelCount);
  for (index = 0; index < Area_PlayerModelCount; ++index) {
    Area_PlayerIDList[index] = Area_PlayerModelList[index].model_id;
  }
  Area_PlayerIDList[index] = -1;

  if (area != -1) {
    if (counter_count > 0) {
      g_unk00a958bc.addr = (g_unk00a958bc.addr + 3) & ~3u;
      AreaList[area].super_counters = (void *)g_unk00a958bc.addr;
      NuMemCpy(AreaList[area].super_counters, counters,
               counter_count * sizeof(SUPERCOUNTER));
      AreaList[area].super_counter_count = (u8)counter_count;
      g_unk00a958bc.addr += counter_count * sizeof(SUPERCOUNTER);
    }
    if (alternative_count > 0) {
      g_unk00a958bc.addr = (g_unk00a958bc.addr + 3) & ~3u;
      AreaList[area].alternatives = (void *)g_unk00a958bc.addr;
      NuMemCpy(AreaList[area].alternatives, alternatives,
               alternative_count * sizeof(AreaAlternative));
      AreaList[area].alternative_count = (u8)alternative_count;
      g_unk00a958bc.addr += alternative_count * sizeof(AreaAlternative);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005fc2b0
void DumpAreaData(i32 mode, i32) {
  if (big_icon_scene != 0) {
    NuGScnRemove(big_icon_scene);
  }
  big_icon_scene = 0;
  if (area_scene != 0) {
    NuGScnRemove(area_scene);
  }
  area_scene = 0;
  if (vehicle_scene != 0) {
    NuGScnRemove(vehicle_scene);
  }
  vehicle_scene = 0;
  if (Unk0060fef0() & 1) {
    Unk00611070(0);
  }
  if (Unk0060fef0() & 2) {
    Unk00612c20(0);
  }
  Unk0061f890();
  Unk0061f5e0();
  Unk0059a080(mode);
  Unk00642490();
}

// FUNCTION: LEGOBATMAN 0x005fc350
i32 AreaFromMiniKitID(i32 minikitId) {
  i32 i;

  for (i = 0; i < AREACOUNT; i++) {
    if (ADataList[i].minikit_id == minikitId) {
      return i;
    }
  }

  return -1;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_area_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// TCS layout, from saga-pc legoapi/characters/core/characters.h
typedef struct apicharactermodellist_s { // size 0x4
  i16 model_id;                          // 0x0
  i16 count;                             // 0x2
} APICHARACTERMODELLIST;

extern struct apicharactermodellist_s *CurrentStoryCList;

extern struct apicharactermodellist_s *CurrentCList;

// from saga-pc legoapi/areas.cpp
// FUNCTION: LEGOBATMAN 0x005fc3c0
extern "C" i8 Area_CharIDInCurrentList(i32 character_id) {
  i32 index;
  if (CurrentCList != NULL) {
    for (index = 0; CurrentStoryCList[index].model_id != -1; ++index) {
      if (index >= 64) {
        break;
      }
      if (CurrentStoryCList[index].model_id == character_id) {
        return (i8)index;
      }
    }
  }
  return -1;
}

extern i16 *g_AreaIdList_aca5a8;
extern i32 g_AreaIdCount_aca5ac;

// FUNCTION: LEGOBATMAN 0x005fc400
void FUN_005fc400(u32 *cursor) {
  i32 i;
  *cursor = (*cursor + 3) & ~3;
  g_AreaIdList_aca5a8 = (i16 *)*cursor;
  g_AreaIdCount_aca5ac = 0;
  for (i = 0; i < AREACOUNT; i++) {
    if (*((char *)ADataList + i * 0xbc + 0x8e) == -1) {
      g_AreaIdList_aca5a8[g_AreaIdCount_aca5ac] = (i16)i;
      g_AreaIdCount_aca5ac++;
    }
  }
  if (g_AreaIdCount_aca5ac > 0) {
    *cursor = ((u32)(g_AreaIdList_aca5a8 + g_AreaIdCount_aca5ac) + 3) & ~3;
  } else {
    g_AreaIdList_aca5a8 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005fc490
i32 Area_FindIdInList(i32 id) {
  if (g_AreaIdList_aca5a8 == NULL) {
    return -1;
  }
  for (i32 i = 0; i < g_AreaIdCount_aca5ac; i++) {
    if (g_AreaIdList_aca5a8[i] == id) {
      return i;
    }
  }
  return -1;
}

struct AreaView5fcbd0 {
  char pad0[0x7a];
  u8 req7a;
  char pad7b[0xbc - 0x7b];
};

struct AreaSaveView5fcbd0 {
  char pad0[2];
  u8 f2;
  char pad3[9];
};

extern AreaSaveView5fcbd0 *Game_AreaSave;

struct AreaPosView5fc4d0 {
  char pad0[8];
  i16 s8;
  i16 sa;
  i16 sc;
  i16 se;
  i16 s10;
  i16 s12;
  char pad14[0xdc - 0x14];
  i32 fdc;
};
struct AreaEntView5fc4d0 {
  char pad0[0x60];
  i16 s60[1];
  char pad62[0x85 - 0x62];
  u8 b85;
  char pad86[0xbc - 0x86];
};
struct AreaWorldInner5fc4d0 {
  char pad0[0xab];
  i8 bab;
};
struct AreaWorld5fc4d0 {
  char pad0[0x120];
  i32 f120;
  char pad124[8];
  AreaWorldInner5fc4d0 *p12c;
};
extern AreaWorld5fc4d0 *WORLD;

// FUNCTION: LEGOBATMAN 0x005fc4d0
static void FUN_005fc4d0(AreaPosView5fc4d0 *v, i32 flag) {
  i32 id;
  v->fdc = 1;
  v->s12 = 0xb;
  id = WORLD->p12c->bab;
  if (flag != 0 && g_AreaIdList_aca5a8 != 0) {
    v->s10 = (i16)(g_AreaIdCount_aca5ac - 1);
    if (id != -1) {
      i32 r = Area_FindIdInList(id);
      if (r != -1) {
        v->s8 = v->sc + r;
        goto found;
      }
    }
  } else {
    v->s10 = (i16)(AREACOUNT - 1);
    if (id != -1) {
      v->s8 = v->sc + id;
      goto found;
    }
  }
  goto done;
found: {
  AREADATA *a = &ADataList[id];
  i32 n = a->level_count;
  i32 i;
  for (i = 0; i < n; i++) {
    if (ADataList[id].levels[i] == WORLD->f120) {
      v->sa = v->se + i;
      return;
    }
  }
}
done:
  v->s8 = v->sc;
  v->sa = v->se;
}

// FUNCTION: LEGOBATMAN 0x005fc5c0
void Unk005fc5c0(AreaPosView5fc4d0 *v) { FUN_005fc4d0(v, 0); }

// FUNCTION: LEGOBATMAN 0x005fc5e0
void Unk005fc5e0(AreaPosView5fc4d0 *v) { FUN_005fc4d0(v, 1); }

struct AreaMenuView5fc600 {
  char pad0[8];
  i16 s8;
  i16 sa;
  u16 sc;
  u16 se;
  char pad10[0x34 - 0x10];
  i32 f34;
  i32 f38;
  char pad3c[0x64 - 0x3c];
  i32 f64;
  i32 f68;
};
extern i32 g_unk009629c4;
extern i32 ChallengeMode;
extern void *MissionSys;
extern LEVELDATA *LDataList;
struct MISSIONDATA *Mission_Active(struct MISSIONSYS *ms);
void Mission_Clear(void *ms);
void BackupMenu(void);
void FUN_0060f100(LEVELDATA *cur, i32 b, i32 c, i32 d);

// FUNCTION: LEGOBATMAN 0x005fc600
static void FUN_005fc600(AreaMenuView5fc600 *v, i32 flag) {
  i32 x = v->s8 - (i16)v->sc;
  i32 y = v->sa - (i16)v->se;
  i32 id;
  v->f34 = x;
  v->f38 = y;
  if (flag != 0 && g_AreaIdList_aca5a8 != 0) {
    id = g_AreaIdList_aca5a8[x];
  } else {
    id = x;
  }
  i32 n = ((AreaEntView5fc4d0 *)ADataList)[id].b85;
  if (y >= n) {
    v->f38 = n - 1;
  }
  v->s8 = (i16)(v->f34 + v->sc);
  v->sa = (i16)(v->f38 + v->se);
  if (v->f64 != 0) {
    if (Mission_Active(MissionSys) != 0) {
      g_unk009629c4 = -1;
      Mission_Clear(MissionSys);
    }
    ChallengeMode = 0;
    FUN_0060f100(&LDataList[((AreaEntView5fc4d0 *)ADataList)[id].s60[v->f38]],
                 -1, -1, 1);
  } else if (v->f68 != 0) {
    BackupMenu();
  }
}

// FUNCTION: LEGOBATMAN 0x005fc6f0
void Unk005fc6f0(AreaMenuView5fc600 *v) { FUN_005fc600(v, 0); }

// FUNCTION: LEGOBATMAN 0x005fc710
void Unk005fc710(AreaMenuView5fc600 *v) { FUN_005fc600(v, 1); }

struct MENU_s {
  char pad0[8];
  i16 selected_column; // 0x08
  i16 selected_row;    // 0x0a
  i16 first_column;    // 0x0c
  i16 first_row;       // 0x0e
  i16 last_column;     // 0x10
  char pad12[0x90 - 0x12];
  f32 f90;
  f32 x; // 0x94
  f32 y; // 0x98
  f32 f9c;
  f32 col_step; // 0xa0
  f32 row_step; // 0xa4
};
struct AreaDraw5fc730 {
  char pad0[0x40];
  char file[0x20]; // 0x40
  i16 levels[0xe]; // 0x60
  u32 flags;       // 0x7c
  char pad80[4];
  u8 index;       // 0x84
  u8 level_count; // 0x85
  char pad86[9];
  i8 area_no; // 0x8f
};
struct AreaMark5fc730 {
  u8 b0, b1, b2, b3;
  u32 pad4[2];
};

// GLOBAL: LEGOBATMAN 0x009630d0
extern f32 g_unk009630d0;
// GLOBAL: LEGOBATMAN 0x00aca594
extern AreaMark5fc730 *g_unk00aca594;
// GLOBAL: LEGOBATMAN 0x00ad6974
extern i32 g_unk00ad6974;
// GLOBAL: LEGOBATMAN 0x00ad7314
extern f32 g_unk00ad7314;
// GLOBAL: LEGOBATMAN 0x00ad7351
extern u8 g_unk00ad7351;
// GLOBAL: LEGOBATMAN 0x00ad7355
extern u8 g_unk00ad7355;
// GLOBAL: LEGOBATMAN 0x00ad7356
extern u8 g_unk00ad7356;
// GLOBAL: LEGOBATMAN 0x0099e3c4
extern f32 g_unk0099e3c4;
// GLOBAL: LEGOBATMAN 0x0099e3cc
extern f32 g_unk0099e3cc;
// GLOBAL: LEGOBATMAN 0x0099e3d2
extern u8 g_unk0099e3d2;
// GLOBAL: LEGOBATMAN 0x0099e3d3
extern u8 g_unk0099e3d3;
// GLOBAL: LEGOBATMAN 0x0099e3d7
extern u8 g_unk0099e3d7;
// GLOBAL: LEGOBATMAN 0x0099e3d8
extern u8 g_unk0099e3d8;
// GLOBAL: LEGOBATMAN 0x0099e3d9
extern u8 g_unk0099e3d9;
// GLOBAL: LEGOBATMAN 0x0099e3da
extern u8 g_unk0099e3da;
void FUN_006c2fd0(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
                  u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
// FUNCTION: LEGOBATMAN 0x005fc730
static void DrawGoToArea(MENU_s *menu, i32 filtered) {
  char name[0x20];
  char file[0x40];
  char text[0x100];
  i32 col;
  f32 scale;
  f32 temp13;
  menu->f90 = g_unk009630d0;
  scale = g_unk0099e3c4 * menu->f90;
  menu->col_step = 0.85f;
  menu->x = (f32)((f64)(-(i32)menu->selected_column) * (f64)0.85f);
  temp13 = menu->f90;
  menu->row_step = g_unk0099e3cc * temp13;
  for (col = menu->first_column; col <= menu->last_column; col++) {
    i32 id;
    i32 n;
    i32 row;
    AreaDraw5fc730 *area;
    if (filtered != 0 && g_AreaIdList_aca5a8 != 0) {
      id = ((i16 *)g_AreaIdList_aca5a8)[col - menu->first_column];
    } else {
      id = col - menu->first_column;
    }
    area = (AreaDraw5fc730 *)((u8 *)ADataList + id * 0xbc);
    menu->y = (f32)(menu->row_step * 13.0 * -0.5);
    n = area->area_no;
    NuStrCpy(name, "?");
    if (n >= 0) {
      n += 1;
    }
    NuStrCpy(file, area->file);
    if (filtered != 0 && g_AreaIdList_aca5a8 != 0) {
      NuSPrintf(text, "%s", file);
    } else {
      NuSPrintf(text, "%s: %i: %s", name, n, file);
    }
    if (area->flags & 0x4000) {
      NuStrCat(text, " ~2(Hero)");
    } else if (area->flags & 0x8000) {
      NuStrCat(text, " ~1(Vill)");
    }
    {
      AreaMark5fc730 *mark = g_unk00aca594 + area->index;
      NuSPrintf(text, "%s[%c%c]", text, mark->b2 != 0 ? 'o' : '-',
                mark->b3 != 0 ? 's' : '-');
    }
    FUN_006c2fd0(text, menu->x, menu->y, 1.0f, scale, scale, scale, 0, 255, 255,
                 0, 128);
    menu->y = (f32)(menu->row_step + menu->y);
    menu->y = menu->y + menu->row_step;
    for (row = 0; row < area->level_count; row++) {
      i32 red;
      i32 green;
      i32 blue;
      if (menu->selected_column - (i32)menu->first_column == col &&
          menu->selected_row - (i32)menu->first_row == row) {
        if (g_unk00ad6974 != 0) {
          red = g_unk00ad7355;
          green = g_unk0099e3d7;
          blue = g_unk0099e3d8;
        } else {
          red = g_unk0099e3d9;
          green = g_unk00ad7356;
          blue = g_unk0099e3da;
        }
        if (g_unk00ad7314 > 0.0f) {
          red = (i32)(g_unk00ad7355 * (f64)g_unk00ad7314 +
                      g_unk0099e3d9 * (1.0 - g_unk00ad7314));
          green = (i32)(g_unk0099e3d7 * (f64)g_unk00ad7314 +
                        g_unk00ad7356 * (1.0 - g_unk00ad7314));
          blue = (i32)(g_unk0099e3d8 * (f64)g_unk00ad7314 +
                       g_unk0099e3da * (1.0 - g_unk00ad7314));
        }
      } else {
        red = g_unk00ad7351;
        green = g_unk0099e3d2;
        blue = g_unk0099e3d3;
      }
      NuStrCpy(text, (char *)LDataList + area->levels[row] * 0x150 + 0x40);
      FUN_006c2fd0(text, menu->x, menu->y, 1.0f, scale, scale, scale, 0, red,
                   green, blue, 128);
      menu->y = menu->row_step + menu->y;
    }
    menu->x = menu->col_step + menu->x;
  }
}

// FUNCTION: LEGOBATMAN 0x005fcb90
void Unk005fcb90(MENU_s *menu) { DrawGoToArea(menu, 0); }

// FUNCTION: LEGOBATMAN 0x005fcbb0
void Unk005fcbb0(MENU_s *menu) { DrawGoToArea(menu, 1); }

// FUNCTION: LEGOBATMAN 0x005fcbd0
void FUN_005fcbd0(i32 v) {
  AreaSaveView5fcbd0 *save = Game_AreaSave;
  if (save != NULL) {
    for (i32 i = 0; i < AREACOUNT; i++) {
      u8 r = ((AreaView5fcbd0 *)ADataList)[i].req7a;
      if (r != 0 && v >= r && save[i].f2 == 0) {
        save[i].f2 = 1;
        save = Game_AreaSave;
      }
    }
  }
}
