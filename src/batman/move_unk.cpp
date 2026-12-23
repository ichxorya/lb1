// batman/move_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include <stddef.h>

#include "../gameapi/anim_unk.h"
#include "../gameapi/gameobject_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "batman_types.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"

// GLOBAL: LEGOBATMAN 0x009cb09c
static GameObject_s *ForceBackObj = NULL;

// GLOBAL: LEGOBATMAN 0x009cb0a0
static NUVEC *ForceBackPos = NULL;

// GLOBAL: LEGOBATMAN 0x009cb064
static f32 ForceBackRadius = 0.0f;

// GLOBAL: LEGOBATMAN 0x009cb068
static f32 ForceBackRadius2 = 0.0f;

// GLOBAL: LEGOBATMAN 0x009cb0a4
static i32 ForceBackType = 0;

struct Obj005dfb50;
i32 CannotKill(Obj005dfb50 *obj);

struct MvInner {
  char pad0[0x13c];
  u8 b13c;
  char pad13d[0x144 - 0x13d];
  u32 f144;
};
struct MvLink {
  char pad0[4];
  u32 f4;
  char pad8[0x24 - 8];
  MvInner *p24;
};
struct MvObj {
  char pad0[0x54];
  MvLink *p54;
  char pad58[0x1fc - 0x58];
  u32 f1fc;
  char pad200[0x24c - 0x200];
  u8 b24c;
  char pad24d[0x257 - 0x24d];
  u8 b257;
  char pad258[0x140c - 0x258];
  u32 f140c;
};

// FUNCTION: LEGOBATMAN 0x004c8d40
static u32 Move_CanGrab(MvObj *o, MvObj *a, MvObj *b) {
  if ((o->f1fc & 1) && (o->f1fc & 0x1000) && o->b257 == 0 && o != a && o != b &&
      o->b24c == 0xff && !(o->f140c & 0x80000000) &&
      CannotKill((Obj005dfb50 *)o) == 0) {
    MvLink *l = o->p54;
    if ((l->f4 & 0x4002010) == 0x10 && !(l->p24->b13c & 0x40)) {
      return ~(l->p24->f144 >> 21) & 1;
    }
  }
  return 0;
}

struct MvFaceTarget {
  char pad0[0x9db];
  u8 b9db;
  char pad9dc[0x130c - 0x9dc];
  u32 f130c;
};
struct MvFaceObj {
  char pad0[0x5a];
  u16 f5a;
  char pad5c[0x68 - 0x5c];
  f32 f68;
  char pad6c[4];
  f32 f70;
  char pad74[0x9a8 - 0x74];
  MvFaceTarget *p9a8;
  char pad9ac[0x9df - 0x9ac];
  u8 b9df;
};

// GLOBAL: LEGOBATMAN 0x00937060
extern char g_unk00937060;
struct CHEAT_s;
i32 Cheat_IsOn(CHEAT_s *cheat);
i32 FaceOpponent(GameObject_s *object, nuvec_s *position);

// FUNCTION: LEGOBATMAN 0x004c95d0
i32 Move_FaceTarget(MvFaceObj *o) {
  MvFaceTarget *t = o->p9a8;
  if (t != 0 && t->b9db == 0x1b && !(t->f130c & 0x80) && !(t->f130c & 0x300) &&
      (o->f68 != 0.0f || o->f70 != 0.0f)) {
    o->f5a = (u16)(NuAtan2D(o->f68, o->f70) + 0x8000);
    if (o->b9df == 4 && Cheat_IsOn((CHEAT_s *)&g_unk00937060)) {
      o->f5a += 0x8000;
    }
    return 0;
  }
  FaceOpponent((GameObject_s *)o, 0);
  return 0;
}

struct MvPair {
  char pad0[0x9a8];
  MvFaceTarget *p9a8;
  char pad9ac[0x9db - 0x9ac];
  u8 b9db;
  char pad9dc[0x9df - 0x9dc];
  u8 b9df;
};

// FUNCTION: LEGOBATMAN 0x004c9690
i32 Move_CanGrabPair(MvPair *a, MvPair *b) {
  if (a->b9db == 0x1c) {
    if (a->b9df == 0) {
      MvFaceTarget *t = a->p9a8;
      if (t != 0 && t->b9db == 0x1b && !(t->f130c & 0x300) &&
          !(t->f130c & 0x80)) {
        if (Move_CanGrab((MvObj *)b, (MvObj *)a, (MvObj *)t))
          return 1;
      }
    }
  } else if (b->b9db == 0x1c && b->b9df == 0) {
    MvFaceTarget *t = b->p9a8;
    if (t != 0 && t->b9db == 0x1b && !(t->f130c & 0x300) &&
        !(t->f130c & 0x80)) {
      if (Move_CanGrab((MvObj *)a, (MvObj *)b, (MvObj *)t))
        return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004c9cf0
void ClearForceBack() {
  ForceBackObj = NULL;
  ForceBackPos = NULL;
}

// FUNCTION: LEGOBATMAN 0x004c9d00
// from saga-pc legogame/move.cpp (exact there, same size)
void SetForceBack(GameObject_s *object, NUVEC *position, f32 radius, i32 type) {
  ForceBackObj = object;
  ForceBackPos = object != NULL ? &object->v80 : position;
  ForceBackRadius = radius;
  ForceBackRadius2 = radius * radius;
  ForceBackType = type;
}

struct Unk004cb750Src {
  char pad0[0x58];
  u32 pos[3];
};
struct Unk004cb750Obj {
  char pad0[0x1108];
  u32 pos[3];
  u32 dir[3];
  char pad1114[0x1150 - 0x1120];
  Unk004cb750Src *area;
  char pad1154[0x130c - 0x1154];
  u32 flags;
};
extern u32 v000[3];
extern void *VehicleArea;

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

struct nuhspecial_s;
typedef numtx_s DrawMtx;
int NuSpecialExistsFn(nuhspecial_s *sp);
void NuSpecialSetVisibility(nuhspecial_s *sp, i32 visible);
DrawMtx *NuSpecialGetDrawMtx(nuhspecial_s *sp);
void NuMtxSetTranslation(DrawMtx *m, NUVEC *v);
void NuMtxPreScale(DrawMtx *m, NUVEC *s);
struct SetMtxSpecial;
struct SetMtxM;
void NuSpecialSetDrawMtx(SetMtxSpecial *sp, SetMtxM *m);
void NuSpecialUpdate(nuhspecial_s *sp);
// FUNCTION: LEGOBATMAN 0x004c9d50
void DrawForceBackEffect(nuhspecial_s *special) {
  if (special == NULL || !NuSpecialExistsFn(special)) {
    return;
  }
  if (ForceBackObj != NULL && ForceBackType != 3) {
    DrawMtx matrix;
    NUVEC position;
    NUVEC scale;
    NuSpecialSetVisibility(special, 1);
    matrix = *NuSpecialGetDrawMtx(special);
    position.x = *(f32 *)((char *)ForceBackObj + 0x19c);
    position.y = 0.005f + *(f32 *)((char *)ForceBackObj + 0x21c);
    position.z = *(f32 *)((char *)ForceBackObj + 0x1a4);
    scale.x = scale.y = scale.z = ForceBackRadius;
    NuMtxSetTranslation(&matrix, &position);
    NuMtxPreScale(&matrix, &scale);
    NuSpecialSetDrawMtx((SetMtxSpecial *)special, (SetMtxM *)&matrix);
    NuSpecialUpdate(special);
  } else {
    NuSpecialSetVisibility(special, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x004caa70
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
// Keeps the register-convention Pick alive until its callers are ported.
void MoveUnk4caa70Keep(Unk004caa70 *self, f32 x, i32 flag) {
  Unk004caa70Pick(self, x, flag);
}

struct MoveObjectSys {
  char pad0[8];
  u64 line_of_sight[1]; // 0x08
};
extern WORLDINFO_s *WORLD;
extern f32 FRAMETIME;
extern u16 g_unk00936490;
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

typedef numtx_s MoveMtx;
struct MoveGameCam {
  char pad0[0xb8];
  MoveMtx render_mtx; // 0xb8
};
struct MoveNuCam {
  char pad0[0x30];
  nuvec_s translation; // 0x30
};

// GLOBAL: LEGOBATMAN 0x009cb0ec
static i32 Unk009cb0ec = 0;
// GLOBAL: LEGOBATMAN 0x00a96020
extern f32 GameTimeElapsed;
// GLOBAL: LEGOBATMAN 0x0095f624
extern MoveGameCam *GameCam;
// GLOBAL: LEGOBATMAN 0x00a96128
extern MoveNuCam *pNuCam;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void ResetShadowMapRendering(void);
void EnableShadowMapRendering(i32 enable);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
void NuMtxSetScale(MoveMtx *m, nuvec_s *s);
void NuMtxMulR(MoveMtx *m, MoveMtx *m0, MoveMtx *m1);
f32 NuFmod(f32 a, f32 b);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, MoveMtx *matrix, f32 alpha);

// PART view for BobaRocket_Move (LB1 PART is 0x250 bytes, saga-pc's 0x220:
// fields from rotation_x on sit 4 bytes later).
struct MovePart {
  nuvec_s mtx_rows[3]; // 0x00
  nuvec_s pad_rows;    // 0x24..0x30
  nuvec_s position;    // 0x30
  char pad3c[0x80 - 0x3c];
  nuvec_s velocity; // 0x80
  char pad8c[0xbc - 0x8c];
  nuvec_s guided_target; // 0xbc
  char padc8[0xd4 - 0xc8];
  GameObject_s *owner;     // 0xd4
  GameObject_s *recipient; // 0xd8
  char padd8[0xe8 - 0xdc];
  f32 gravity; // 0xe8
  char padec[0xfc - 0xec];
  f32 scale_time;     // 0xfc
  f32 time_remaining; // 0x100
  char pad104[0x134 - 0x104];
  i32 spin_rate; // 0x134 (saga spin_rates[3])
  char pad138[0x13c - 0x138];
  u16 rotation_x; // 0x13c
  u16 rotation_y; // 0x13e
  u16 rotation_z; // 0x140
  char pad142[0x148 - 0x142];
  u32 active; // 0x148
};

// GLOBAL: LEGOBATMAN 0x00942e78
static f32 rocket_speed = 1.2f;
// GLOBAL: LEGOBATMAN 0x00943448
static f32 rocket_lock_distance = 1.0f;

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
extern "C" void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
extern "C" f32 NuFsqrt(f32 f);
i32 NuAtan2D(f32 dx, f32 dy);
i32 NuAngAdd(i32 a, i32 b);
u16 SeekRot(u16 current, u16 target, f32 rate);
f32 SeekValF(f32 current, f32 target, f32 rate);
void NuMtxSetRotationX(numtx_s *m, i32 a);
void NuMtxRotateY(numtx_s *m, i32 a);
void NuMtxPreRotateY(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
i32 ParticlesPerFrame(f32 particles_per_frame, f32 frame_time);
struct APIDEBRISSYS_s;
i32 AddGameDebrisMom(APIDEBRISSYS_s *system, i32 type, nuvec_s *position,
                     i32 count, nuvec_s *momentum);

// GLOBAL: LEGOBATMAN 0x00942e90
static f32 JumpAnimHoldTime = 0.1f;

struct MoveCharData {
  union {
    i32 anims[1]; // 0x00, indexed by animation
    char pad0[0x14];
  };
  i32 i14; // 0x14
  char pad18[0xac - 0x18];
  i32 i0ac; // 0xac
  char pad0b0[0x104 - 0xb0];
  i32 i104; // 0x104
  char pad108[0x14c - 0x108];
  i32 i14c; // 0x14c
  i32 i150; // 0x150
  char pad154[0x164 - 0x154];
  i32 i164; // 0x164
  char pad168[0x1ac - 0x168];
  i32 i1ac; // 0x1ac
  char pad1b0[0x2d8 - 0x1b0];
  i32 i2d8; // 0x2d8
  char pad2dc[0x2e4 - 0x2dc];
  i32 i2e4; // 0x2e4
};
struct MoveCharConfig {
  char pad0[0xbc];
  f32 hover_height; // 0xbc
  char padc0[0x13c - 0xc0];
  u32 flags_13c; // 0x13c
  char pad140[4];
  u32 flags_144; // 0x144
  u32 flags_148; // 0x148
  char pad14c[0x1f0 - 0x14c];
  i8 aim_locator; // 0x1f0
  char pad1f1[0x212 - 0x1f1];
  i8 rocket_locator; // 0x212
};
struct MoveCharacter {
  char pad0[4];
  u32 model_flags; // 4
  char pad8[0x24 - 8];
  MoveCharConfig *config; // 0x24
};
struct MoveModel {
  char pad0[0xc];
  MoveCharData *data; // 0xc
  char pad10[4];
  void *points_of_interest[1]; // 0x14
};

struct nupad_s;
struct MovePad {
  nupad_s *bound_pad; // 0x00
  char pad4[8 - 4];
  u32 buttons_pressed; // 0x08
  char padc[0x28 - 0xc];
  f32 input_magnitude; // 0x28
  char pad2c[0x5a - 0x2c];
  union {
    u8 runtime_flags; // 0x5a
    struct {
      u8 low_flags : 4;
      u8 forced_flag : 1;
    } bits;
    struct {
      u16 low_flags : 4;
      u16 forced_flag : 1;
    } wbits;
  };
};
struct MoveObj;
struct MoveThrowAnimSet {
  char pad0[8];
  u8 object_count; // 8
  char pad9[0x24 - 9];
  void *objects; // 0x24 (entries hold the special handle at +4)
};
struct MoveThrowForce {
  char pad0[0x28];
  MoveThrowAnimSet *anim_set; // 0x28
  char pad2c[0x38 - 0x2c];
  MoveObj *using_object; // 0x38
  char pad3c[0x74 - 0x3c];
  u8 config_flags; // 0x74
};
struct MoveGlowPart;

// Local view of the player object: only the fields these functions use.
struct MoveGlow {
  nuvec_s glow_position; // +0xb58
  void *glow_object;     // +0xb64
  void *glow_pending;    // +0xb68
  f32 glow_alpha;        // +0xb6c
  f32 glow_target;       // +0xb70
  f32 glow_recovery;     // +0xb74
  f32 glow_radius;       // +0xb78
  f32 glow_hold;         // +0xb7c
  i16 glow_model;        // +0xb80
  u8 glow_kind;          // +0xb82
  u8 glow_pending_kind;  // +0xb83
};

struct MoveAnimPacket {
  i32 pad[12];
};

struct MoveObj {
  char pad0[0x8];
  MoveAnimPacket anim_packet; // 0x08
  u8 anim_flags;              // 0x38
  u8 blending;                // 0x39
  char pad3a[0x3e - 0x3a];
  u16 animation_index; // 0x3e
  char pad40[0x42 - 0x40];
  i16 requested_animation; // 0x42
  char pad44[0x50 - 0x44];
  MoveModel *model;              // 0x50
  MoveCharacter *character_data; // 0x54
  u16 facing_angle;              // 0x58
  u16 move_angle;                // 0x5a
  nuvec_s position;              // 0x5c
  f32 velocity_x;                // 0x68
  f32 velocity_y;                // 0x6c
  f32 velocity_z;                // 0x70
  char pad74[0x80 - 0x74];
  nuvec_s collision_position; // 0x80
  char pad8c[0x17c - 0x8c];
  f32 f17c; // 0x17c
  char pad180[0x188 - 0x180];
  f32 f188; // 0x188
  char pad18c[0x194 - 0x18c];
  f32 upper_y; // 0x194
  char pad198[0x1a0 - 0x198];
  f32 lower_y; // 0x1a0
  char pad1a4[0x1e8 - 0x1a4];
  u64 collision_identity_mask; // 0x1e8
  u64 collision_contact_mask;  // 0x1f0
  union {
    u8 flags_1f8; // 0x1f8
    u32 flags_1f8_word;
  };
  union {
    u32 flags_1fc; // 0x1fc
    struct {
      u32 in_use : 1;
      u32 low : 6;
      u32 player : 1; // 0x80
      u32 mid : 4;
      u32 character : 1; // 0x1000
    } b1fc;
  };
  char pad200[0x24c - 0x200];
  i8 player_index;          // 0x24c
  u8 ground_flags;          // 0x24d
  u8 previous_ground_flags; // 0x24e
  char pad24f[0x254 - 0x24f];
  u8 model_draw_result; // 0x254
  char pad255[2];
  u8 dead; // 0x257
  char pad258[1];
  u8 object_id; // 0x259
  char pad25a[0x8b8 - 0x25a];
  f32 contact_normal_y; // 0x8b8
  char pad8bc[0x94c - 0x8bc];
  f32 external_force_x; // 0x94c
  f32 external_force_y; // 0x950
  f32 external_force_z; // 0x954
  char pad958[0x988 - 0x958];
  f32 context_hover_target_y; // 0x988
  f32 context_timer;          // 0x98c
  char pad990[0x998 - 0x990];
  f32 context_duration; // 0x998
  char pad99c[0x9a8 - 0x99c];
  MoveObj *force_target; // 0x9a8
  char pad9ac[0x9bc - 0x9ac];
  MoveGlowPart *force_throw_part; // 0x9bc
  char pad9c0[0x9d0 - 0x9c0];
  i16 context_animation; // 0x9d0
  char pad9d2[0x9d9 - 0x9d2];
  u8 context_phase; // 0x9d9
  char pad9da[0x9db - 0x9da];
  union {
    u8 character_context; // 0x9db
    i8 context_id;
  };
  char pad9dc[0x9df - 0x9dc];
  u8 action_movement_state; // 0x9df
  char pad9e0[0x9e2 - 0x9e0];
  i8 hit_variant; // 0x9e2
  char pad9e3;
  union {
    u32 context_variant_flags; // 0x9e4
    struct {
      u32 low : 9;
      u32 b9 : 1; // 0x200
    } v9e4;
  };
  char pad9e8[0xb58 - 0x9e8];
  MoveGlow glow; // 0xb58
  char padb84[0x1108 - 0xb84];
  nuvec_s attack_target_position; // 0x1108
  u32 attack_target_velocity[3];  // 0x1114
  char pad1120[0x112c - 0x1120];
  MovePad *pad; // 0x112c
  char pad1130[0x1160 - 0x1130];
  MoveObj *parent_object; // 0x1160
  i32 parent_mode;        // 0x1164
  char pad1168[0x11b4 - 0x1168];
  MoveObj *force_throw_target; // 0x11b4
  char pad11b8[4];
  MoveObj *force_action_target; // 0x11bc

  f32 ground_contact_grace_timer; // 0x11c0
  char pad11c4[0x11c8 - 0x11c4];
  f32 airborne_input_timer; // 0x11c8
  char pad11cc[0x11d4 - 0x11cc];
  f32 communicate_blend; // 0x11d4
  char pad11d8[0x1204 - 0x11d8];
  f32 quick_shoot_timer; // 0x1204
  char pad1208[0x120c - 0x1208];
  f32 hud_icon_timer; // 0x120c
  char pad1210[0x1230 - 0x1210];
  f32 nearby_floor_distance; // 0x1230
  char pad1234[0x123c - 0x1234];
  f32 fall_animation_timer; // 0x123c
  char pad1240[0x127c - 0x1240];
  f32 f127c; // 0x127c
  char pad1280[0x12f6 - 0x1280];
  u16 force_heading; // 0x12f6
  char pad12f8[0x130c - 0x12f8];
  union {
    u32 flags_e20; // 0x130c
    struct {
      u32 low : 7;
      u32 choke : 1;          // 0x80
      u32 lightning : 1;      // 0x100
      u32 take_over : 1;      // 0x200
      u32 highlight_only : 1; // 0x400
      u32 mid : 9;
      u32 glowing : 1; // 0x100000
    } e20;
  };
  u32 flags_e24; // 0x1310
  char pad1314[0x131b - 0x1314];
  char rocket_shot_fired; // 0x131b
  u8 jump_variant_state;  // 0x131c
  char pad131d[0x1323 - 0x131d];
  u8 bolt_fire_phase; // 0x1323
  char pad1324[0x140c - 0x1324];
  u32 portal_flags; // 0x140c
  u32 flags_1410;   // 0x1410
  u32 flags_ef0;    // 0x1414
  char pad1418[0x1440 - 0x1418];
  f32 target_velocity_x; // 0x1440
  char pad1444[4];
  f32 target_velocity_z; // 0x1448
  char pad144c[0x1464 - 0x144c];
  f32 facing_x; // 0x1464
  char pad1468[4];
  f32 facing_z; // 0x146c
  char pad1470[0x1548 - 0x1470];
  f32 reflection_height; // 0x1548
  char pad154c[0x15b0 - 0x154c];
  i16 character_id; // 0x15b0
  char pad15b2[0x15c0 - 0x15b2];
  u8 contact_count; // 0x15c0
  char pad15c1;
  u8 movement_mode;      // 0x15c2
  u8 reflection_enabled; // 0x15c3
  u8 reflection_active;  // 0x15c4
  char pad15c5;
  u8 max_hitpoints; // 0x15c6
  i8 current_hp;    // 0x15c7
  char pad15c8[0x1618 - 0x15c8];
  MoveThrowForce *gizforce_target; // 0x1618
  char pad161c[0x1624 - 0x161c];
  void *gizforce_target_object; // 0x1624
  char pad1628[0x162c - 0x1628];
  u16 default_idle; // 0x162c
};

// FUNCTION: LEGOBATMAN 0x004ca100
// from saga-pc legogame/move.cpp DrawForceGlowSprite
void DrawForceGlowSprite(nuvec_s *position, f32 radius, i32 model, f32 alpha) {
  WORLDINFO_s *world;
  nuvec_s direction;
  nuvec_s draw_position;
  nuvec_s scale;
  MoveMtx matrix;
  f32 distance;
  f32 offset;
  i32 angle;
  world = (WORLDINFO_s *)WorldInfo_CurrentlyActive();
  if (Unk009cb0ec != 0 || model == -1 || world->lev_objs[model].active == 0) {
    return;
  }
  ResetShadowMapRendering();
  NuVecSub(&direction, position, &pNuCam->translation);
  offset = direction.x * direction.x + direction.y * direction.y +
           direction.z * direction.z;
  offset = NuFsqrt(offset);
  distance = offset;
  NuVecNorm(&direction, &direction);
  if (radius < (f64)offset - 0.20000000298023224) {
    offset = radius;
  } else if (distance < 0.20000000298023224) {
    offset = 0.0f;
  } else {
    offset = (f32)((f64)distance - 0.20000000298023224);
  }
  NuVecScale(&direction, &direction, offset);
  NuVecSub(&draw_position, position, &direction);
  if (offset == 0.0f) {
    scale.x = scale.y = scale.z = radius;
  } else {
    scale.x = scale.y = scale.z =
        (f32)(radius * ((f64)distance - offset) / distance);
  }
  NuMtxSetScale(&matrix, &scale);
  angle = (u16)(i32)((f64)NuFmod(GameTimeElapsed, 20.0f) / 20.0 * 65536.0);
  NuMtxRotateZInline(&matrix.m00, -angle);
  NuMtxMulR(&matrix, &matrix, &GameCam->render_mtx);
  NuMtxTranslate(&matrix, &draw_position);
  NuSpecialDrawAtAlpha(&WORLD->lev_objs[model].special, &matrix, alpha);
  model++;
  if (WORLD->lev_objs[model].active != 0) {
    NuMtxSetScale(&matrix, &scale);
    angle = (u16)(i32)((f64)NuFmod(GameTimeElapsed, 16.777f) /
                       16.777000427246094 * 65536.0);
    NuMtxRotateZInline(&matrix.m00, angle);
    NuMtxMulR(&matrix, &matrix, &GameCam->render_mtx);
    NuMtxTranslate(&matrix, &draw_position);
    NuSpecialDrawAtAlpha(&WORLD->lev_objs[model].special, &matrix, alpha);
  }
  EnableShadowMapRendering(0);
}

struct MoveGlowForce {
  char pad0[0x1c];
  nuvec_s position; // 0x1c
  char pad28[0x68 - 0x28];
  f32 radius; // 0x68
  char pad6c[0x70 - 0x6c];
  f32 horizontal_range; // 0x70
  char pad74[0xa0 - 0x74];
  u32 runtime_flags; // 0xa0
};
struct MoveGlowForceData {
  char pad0[4];
  u32 glow_flags; // 4
};
struct MoveGlowAnim {
  char pad0[4];
  i32 special; // 4
  char pad8[0x24 - 0x8];
  MoveGlowForceData *force_data; // 0x24
};
struct MoveGlowTarget {
  char pad0[0x30];
  nuvec_s position; // 0x30 (y at 0x34)
  char pad3c[0x60 - 0x3c];
  f32 position_y; // 0x60
  char pad64[0x80 - 0x64];
  f32 collision_x; // 0x80
  char pad84[0x88 - 0x84];
  f32 collision_z; // 0x88
  char pad8c[0xa8 - 0x8c];
  f32 origin_scale; // 0xa8
  char padac[0x1dc - 0xac];
  f32 bounds_radius;      // 0x1dc
  f32 bounds_half_height; // 0x1e0
  char pad1e4[0x1524 - 0x1e4];
  f32 character_bottom; // 0x1524
  f32 character_top;    // 0x1528
};
struct MoveGlowPart {
  char pad0[0x30];
  nuvec_s position; // 0x30
  char pad3c[0xe0 - 0x3c];
  f32 glow_radius; // 0xe0
  char pade4[0x148 - 0xe4];
  u32 active; // 0x148
  char pad14c[0x150 - 0x14c];
  i32 special; // 0x150
};

// GLOBAL: LEGOBATMAN 0x00a97d70
extern f32 FadeSysFade;
// GLOBAL: LEGOBATMAN 0x00964bc4
extern f32 ForceGlowTime;
// GLOBAL: LEGOBATMAN 0x00964bc8
extern f32 ForceGlowHoldDuration;
// GLOBAL: LEGOBATMAN 0x00942e74
static f32 ForceGlowRadiusMultiplier = 1.125f;
void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);
void FUN_006928c0(nuvec_s *out, nuvec_s *v, DrawMtx *m);
struct Unk0062bf20;
void Unk0062bf20_Init(Unk0062bf20 *p);
MoveGlowTarget *FUN_0062bf60(MoveObj *object);

// flags_1fc bit 7 as ForceGlowCode tests it
struct ForceGlowBits {
  char pad0[0x1fc];
  u32 b0 : 7;
  u32 b7 : 1;
};
static inline i32 ForceGlow_Dead(MoveObj *object) {
  if (object->dead != 0) {
    return 1;
  }
  return 0;
}
// FUNCTION: LEGOBATMAN 0x004ca4a0
// from saga-pc legogame/move.cpp ForceGlowCode; register-convention static
// (object in eax), its caller is in this TU.
static void ForceGlowCode(MoveObj *object, i32 model) {
  f32 target;
  f32 previous;
  if (Unk009cb0ec != 0) {
    return;
  }
  if (ForceGlow_Dead(object) || FadeSysFade != 0.0f) {
    Unk0062bf20_Init((Unk0062bf20 *)&object->glow.glow_position);
    return;
  }
  if (object->glow.glow_recovery > 0.0f) {
    object->glow.glow_recovery -= FRAMETIME;
    return;
  }
  if (object->glow.glow_alpha == 0.0f) {
    object->glow.glow_object = object->glow.glow_pending;
    object->glow.glow_kind = object->glow.glow_pending_kind;
  }
  if (object->glow.glow_object == NULL ||
      object->glow.glow_object != object->glow.glow_pending) {
    if (object->glow.glow_alpha == ForceGlowTime &&
        object->glow.glow_hold > 0.0f) {
      object->glow.glow_hold -= FRAMETIME;
      target = ForceGlowTime;
    } else {
      target = 0.0f;
    }
  } else if (((ForceGlowBits *)object)->b7 == 0 &&
             object->glow.glow_kind == 0 && object->character_context != 8 &&
             AnimPlaying((ANIMPACKET_s *)&object->anim_packet, 0xb, 1, 1) ==
                 NULL &&
             AnimPlaying((ANIMPACKET_s *)&object->anim_packet, 0x27, 1, 1) ==
                 NULL) {
    target = 0.0f;
  } else {
    target = ForceGlowTime;
  }
  if (object->glow.glow_alpha == object->glow.glow_target) {
    object->glow.glow_target = target;
  } else {
    previous = object->glow.glow_alpha;
    if (object->glow.glow_target < object->glow.glow_alpha) {
      object->glow.glow_alpha =
          (f32)((f64)object->glow.glow_alpha - (f64)FRAMETIME * 0.5);
      if (object->glow.glow_alpha < 0.0f) {
        object->glow.glow_alpha = 0.0f;
      }
    } else {
      object->glow.glow_alpha = object->glow.glow_alpha + FRAMETIME;
      if (object->glow.glow_alpha > object->glow.glow_target) {
        object->glow.glow_alpha = object->glow.glow_target;
      }
    }
    if (object->glow.glow_alpha == ForceGlowTime && previous != ForceGlowTime) {
      object->glow.glow_hold = ForceGlowHoldDuration;
    }
  }
  if (object->glow.glow_alpha > 0.0f && object->glow.glow_object == NULL) {
    Unk0062bf20_Init((Unk0062bf20 *)&object->glow.glow_position);
  }
  if (!(object->glow.glow_alpha > 0.0f) || object->glow.glow_object == NULL) {
    return;
  }
  switch (object->glow.glow_kind) {
  case 0: {
    MoveGlowForce *force = (MoveGlowForce *)object->glow.glow_object;
    if (((u8)force->runtime_flags & 1) == 0) {
      Unk0062bf20_Init((Unk0062bf20 *)&object->glow.glow_position);
      return;
    }
    object->glow.glow_radius = force->radius;
    object->glow.glow_radius *= force->horizontal_range;
    object->glow.glow_model = (i16)model;
    object->glow.glow_position = force->position;
    force->runtime_flags |= 0x20000;
    break;
  }
  case 1: {
    MoveGlowAnim *animation = (MoveGlowAnim *)object->glow.glow_object;
    f32 scale = object->glow.glow_radius;
    if (!NuSpecialExistsFn((nuhspecial_s *)&animation->special)) {
      Unk0062bf20_Init((Unk0062bf20 *)&object->glow.glow_position);
      return;
    }
    NuSpecialGetRadius((nuhspecial_s *)&animation->special,
                       &object->glow.glow_position, &object->glow.glow_radius);
    DrawMtx *mtx = NuSpecialGetDrawMtx((nuhspecial_s *)&animation->special);
    FUN_006928c0(&object->glow.glow_position, &object->glow.glow_position, mtx);
    object->glow.glow_model = (i16)model;
    object->glow.glow_radius = scale * object->glow.glow_radius;
    if (animation->force_data != NULL) {
      animation->force_data->glow_flags |= 1;
    }
    break;
  }
  case 2: {
    MoveGlowTarget *target_object = FUN_0062bf60(object);
    f32 radius;
    radius = target_object->bounds_radius > target_object->bounds_half_height
                 ? target_object->bounds_radius
                 : target_object->bounds_half_height;
    object->glow.glow_model = (i16)model;
    object->glow.glow_radius = radius * 1.75f;
    object->glow.glow_position.x = target_object->collision_x;
    object->glow.glow_position.y =
        (f32)(target_object->character_bottom * target_object->origin_scale +
              target_object->position_y +
              ((f64)target_object->character_top -
               target_object->character_bottom) *
                  0.5 * target_object->origin_scale);
    object->glow.glow_position.z = target_object->collision_z;
    break;
  }
  case 3: {
    MoveGlowPart *part = (MoveGlowPart *)object->glow.glow_object;
    if ((part->active & 1) == 0) {
      Unk0062bf20_Init((Unk0062bf20 *)&object->glow.glow_position);
      return;
    }
    if (NuSpecialExistsFn((nuhspecial_s *)&part->special)) {
      nuvec_s center;
      NuSpecialGetRadius((nuhspecial_s *)&part->special, &center,
                         &object->glow.glow_radius);
      object->glow.glow_radius += object->glow.glow_radius;
    } else {
      object->glow.glow_radius = part->glow_radius + part->glow_radius;
    }
    object->glow.glow_model = (i16)model;
    object->glow.glow_position = part->position;
    break;
  }
  }
  object->glow.glow_radius =
      (f32)((f64)ForceGlowRadiusMultiplier * object->glow.glow_radius);
}

// Keeps the register-convention static alive until its in-TU caller is ported.
void MoveForceGlowKeep(MoveObj *object, i32 model) {
  ForceGlowCode(object, model);
}

// GLOBAL: LEGOBATMAN 0x00941728
extern f32 ForceThrowGravity;
// GLOBAL: LEGOBATMAN 0x0094172c
extern f32 ForceThrowSpeed;
// GLOBAL: LEGOBATMAN 0x00960e5c
extern i32 Unk00960e5c;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
struct nupad_s;
struct Unk5e6150Obj;
struct APIANIMPACKET;
extern "C" i32 CurrentAnim(void *packet);
void NewRumble(nupad_s *pad, f32 strength, i32 a);
i32 qrand(void);
struct GAMECAMERA_s;
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
void SetHeadTarget(Unk5e6150Obj *o, nuvec_s *target, i8 prio, f32 a4, f32 a5,
                   f32 a6);
MoveGlowPart *FindPartBySpecial(nuhspecial_s *special);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 current, i32 a);
void AlertSurroundingCreatures(GameObject_s *obj, nuvec_s *pos, i32 a);
void Hint_SetComplete(i32 id);
// Out-of-line helpers behind ILT thunks (0x4013ca etc. target 0x443e60, ...).
MoveGlowPart *FUN_00487670(MoveObj *object, MoveThrowForce *force, f32 speed,
                           f32 gravity, i32 a);
void FUN_00489c60(void *force_sys, MoveObj *object);
u16 FUN_00487520(nuvec_s *position, MoveThrowForce *force);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);

// Stand-in for 0x4c69f0 (lives in jumping_unk.cpp): gives ForceThrowCode its
// register convention (object esi, target object eax, force ecx).
static void FUN_004c69f0(MoveObj *object, void *target_object,
                         MoveThrowForce *force) {
  object->flags_e20 |= 0x100000;
  if (target_object != NULL) {
    object->glow.glow_pending = target_object;
    object->glow.glow_pending_kind = 1;
    if (force != NULL) {
      object->glow.glow_radius = *(f32 *)((u8 *)force + 0x70);
    } else {
      object->glow.glow_radius = 1.0f;
    }
    SetHeadTarget(
        (Unk5e6150Obj *)object,
        NuSpecialGetDrawPos((nuhspecial_s *)((u8 *)target_object + 4)), 2, 2.0f,
        5.0f, 10.0f);
  } else {
    object->glow.glow_pending = force;
    object->glow.glow_pending_kind = 0;
    if (force != NULL) {
      SetHeadTarget((Unk5e6150Obj *)object, (nuvec_s *)((u8 *)force + 0x10), 2,
                    2.0f, 5.0f, 10.0f);
    }
  }
  if (force != NULL) {
    SetHeadTarget((Unk5e6150Obj *)object, (nuvec_s *)((u8 *)force + 0x10), 2,
                  2.0f, 5.0f, 10.0f);
  }
}

// from saga-pc legogame/move.cpp ForceThrowCode (object in eax, pressed on
// the stack)
// FUNCTION: LEGOBATMAN 0x004c9750
static void ForceThrowCode(MoveObj *object, i32 pressed) {
  f32 distance = 1.0e9f;
  MoveGlowPart *part;
  if (object->character_context == 0x12) {
    f32 previous;
    f32 remaining;
    f32 speed;
    f32 gravity;
    MoveThrowForce *force;
    AlertSurroundingCreatures((GameObject_s *)object,
                              &object->collision_position, 0);
    if (((i32 *)object->model->data)[(i16)object->context_animation] != 0 &&
        CurrentAnim(&object->anim_packet) != (i16)object->context_animation) {
      return;
    }
    previous = object->context_timer;
    remaining = object->context_timer - FRAMETIME;
    object->context_timer = remaining;
    if (remaining <= 0.0f) {
      object->character_context = 0xff;
      object->gizforce_target = NULL;
      return;
    }
    NewRumble(object->pad->bound_pad,
              (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.5), 0);
    part = object->force_throw_part;
    if (part != NULL) {
      if ((part->active & 1) != 0) {
        object->force_heading =
            (u16)NuAtan2D(part->position.x - object->position.x,
                          part->position.z - object->position.z);
        SetHeadTarget((Unk5e6150Obj *)object,
                      &object->force_throw_part->position, 3, 1.0f, 0.0f, 0.0f);
      } else {
        object->character_context = 0xff;
      }
    } else {
      force = object->gizforce_target;
      if (force != NULL) {
        if ((object->context_variant_flags & 0x40) != 0) {
          object->flags_e20 |= 0x100000;
          if (force->anim_set != NULL && force->anim_set->object_count == 1) {
            part = FindPartBySpecial(
                (nuhspecial_s *)((u8 *)force->anim_set->objects + 4));
            if (part != NULL) {
              object->glow.glow_pending = part;
              object->glow.glow_pending_kind = 3;
              SetHeadTarget((Unk5e6150Obj *)object, &part->position, 3, 1.0f,
                            0.0f, 0.0f);
              object->force_heading =
                  (u16)NuAtan2D(part->position.x - object->position.x,
                                part->position.z - object->position.z);
              object->glow.glow_object = object->glow.glow_pending;
              object->glow.glow_kind = object->glow.glow_pending_kind;
            }
          }
        } else {
          FUN_004c69f0(object, object->gizforce_target_object, force);
          object->force_heading =
              FUN_00487520(&object->position, object->gizforce_target);
        }
      }
    }
    if (!(previous > 1.0f) || !(object->context_timer <= 1.0f)) {
      return;
    }
    speed = ForceThrowSpeed;
    gravity = ForceThrowGravity;
    object->force_throw_part =
        FUN_00487670(object, object->gizforce_target, speed, gravity, 1);
    object->context_variant_flags |= 0x40;
    return;
  }
  if (pressed == 0 && (object->pad->runtime_flags & 4) == 0) {
    return;
  }
  if ((object->flags_1fc & 0x80) != 0) {
    FUN_00489c60(WORLD->giz_force_sys, object);
  }
  if (object->gizforce_target == NULL ||
      (object->gizforce_target->config_flags & 0x80) == 0) {
    return;
  }
  object->character_context = 0x12;
  object->context_animation = 0x27;
  if (((i32 *)object->model->data)[0x27] == 0) {
    object->context_animation = 0xb;
  }
  object->context_variant_flags &= ~0x40;
  object->context_timer = 2.0f;
  object->force_throw_part = NULL;
  object->force_throw_target = NULL;
  {
    i32 i;
    for (i = 0; i < 8; ++i) {
      MoveObj *player = (MoveObj *)Player[i];
      f32 next;
      if (player == NULL || (player->flags_1fc & 1) == 0 ||
          (player->flags_1fc & 0x1000) == 0 || player->dead != 0 ||
          (*(u32 *)((u8 *)player->character_data + 4) & 0x80000) != 0) {
        continue;
      }
      next = NuVecDistSqr(&object->position, &player->position, NULL);
      if (object->force_throw_target != NULL) {
        if (((object->flags_1fc & 0x80) != 0 ||
             (object->force_throw_target->flags_1fc & 0x80) == 0) &&
            next < distance) {
          object->force_throw_target = (MoveObj *)Player[i];
          distance = next;
        }
      } else {
        object->force_throw_target = (MoveObj *)Player[i];
        distance = next;
      }
    }
  }
  NewRumble(object->pad->bound_pad, 0.6f, 0);
  object->gizforce_target->using_object = object;
  GameCam_Blend((GAMECAMERA_s *)GameCam, 0.5f, 0.0f, 1);
  object->force_heading =
      FUN_00487520(&object->position, object->gizforce_target);
  if (object->flags_1fc & 0x80) {
    Hint_SetComplete(Unk00960e5c);
  }
}

void MoveForceThrowKeep(MoveObj *object, i32 pressed) {
  ForceThrowCode(object, pressed);
}

// GLOBAL: LEGOBATMAN 0x0095f734
extern u32 Unk0095f734;
// GLOBAL: LEGOBATMAN 0x009371a0
extern char Unk009371a0;
void PlaySfx(char *name, nuvec_s *position);
i32 FindGameMsgs(i32 type, i32 unused, i32 clear, i32 player, void *a, void *b);
f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                 f32 end_frame, i32 a);

// FUNCTION: LEGOBATMAN 0x004cb910
// from saga-pc legogame/move.cpp FireBountyHunterRocket (object in esi)
static void FireBountyHunterRocket(MoveObj *object) {
  if (object->character_context == 0x14) {
    f32 *playing = AnimPlaying((ANIMPACKET_s *)&object->anim_packet,
                               (i16)object->context_animation, 1, 0);
    f32 release_frame;
    f32 remaining;
    if (playing == NULL) {
      return;
    }
    if ((object->rocket_shot_fired & 1) == 0) {
      release_frame = AnimListFrame((CHARACTERMODEL_s *)object->model,
                                    (i16)object->context_animation, 0);
      if (release_frame >= 1.0f && *playing >= release_frame) {
        object->rocket_shot_fired |= 1;
        object->flags_e20 |= 0x10;
        PlaySfx("JgRocket", &object->collision_position);
      }
    }
    remaining = object->context_timer - FRAMETIME;
    object->context_timer = remaining;
    if (remaining <= 0.0f) {
      object->character_context = 0xff;
    }
    return;
  }
  if (object->character_context != 0xff ||
      (object->pad->buttons_pressed & Unk0095f734) == 0) {
    return;
  }
  if ((object->character_data->model_flags & 0x1000000) == 0) {
    return;
  }
  {
    i32 locator = object->character_data->config->rocket_locator;
    i16 animation;
    if (locator == -1 || object->model->points_of_interest[locator] == NULL) {
      return;
    }
    if (object->player_index != -1 &&
        ((object->flags_1fc & 0x80) == 0 ||
         Cheat_IsOn((CHEAT_s *)&Unk009371a0) == 0)) {
      return;
    }
    if (object->hud_icon_timer == 2.0f) {
      object->hud_icon_timer = 0.0f;
      FindGameMsgs(2, 0, 1, -1, NULL, NULL);
    }
    animation = object->ground_flags != 0 ? 2 : 77;
    object->context_animation = animation;
    f32 *timer = &object->context_timer;
    *timer = AnimDuration(object->character_id, animation, 0.0f, 0.0f, 1);
    object->rocket_shot_fired = 0;
    if (*timer > 0.0f) {
      object->character_context = 0x14;
    }
  }
}

void MoveRocketKeep(MoveObj *object) { FireBountyHunterRocket(object); }

// GLOBAL: LEGOBATMAN 0x00ac7464
extern i16 *Unk00ac7464;
// GLOBAL: LEGOBATMAN 0x009cb0e0
extern i32 Unk009cb0e0;
// GLOBAL: LEGOBATMAN 0x00ad1178
extern i32 g_unk00ad1178;
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage,
              u16 flags, i32 probe, i32 context);
void NewBuzz(nupad_s *pad, f32 duration, i32 frames);
void GameCam_HitJudder(void);
void Arcade_PadLight(i32 p);

// FUNCTION: LEGOBATMAN 0x004c8de0
// from saga-pc legogame/move.cpp ForcePushed_MoveCode (object in edi)
static void ForcePushed_MoveCode(MoveObj *object) {
  MoveObj *source;
  i16 angle;
  if (object->character_context != 0x1c) {
    return;
  }
  source = object->force_target;
  if (source == NULL || source->character_context != 0x1b ||
      (source->flags_e20 & 0x100) != 0 || (object->flags_e20 & 0x80) != 0 ||
      (object->flags_e20 & 0x200) != 0) {
    return;
  }
  if (object->action_movement_state == 4 &&
      Cheat_IsOn((CHEAT_s *)&g_unk00937060)) {
    if ((source->collision_identity_mask & object->collision_contact_mask) !=
        0) {
      angle = (i16)NuAtan2D(
          source->collision_position.x - object->collision_position.x,
          source->collision_position.z - object->collision_position.z);
      Unk00ac7464 = &angle;
      if (ObjHitObj(NULL, (GameObject_s *)object, -1, 0, 0, 1) == 2) {
        NewRumble(source->pad->bound_pad, 0.5f, 0);
        NewBuzz(source->pad->bound_pad, 0.1f, 0);
        GameCam_HitJudder();
      }
    }
  } else if (Unk009cb0e0 != 0) {
    MoveObj *target = (MoveObj *)Obj;
    i32 index;
    for (index = 0; index < HIGHGAMEOBJECT;
         ++index, target = (MoveObj *)((u8 *)target + 0x1648)) {
      if (!Move_CanGrab((MvObj *)target, (MvObj *)object, (MvObj *)source)) {
        continue;
      }
      if ((target->collision_identity_mask & object->collision_contact_mask) ==
          0) {
        continue;
      }
      angle = (i16)NuAtan2D(
          target->collision_position.x - object->collision_position.x,
          target->collision_position.z - object->collision_position.z);
      Unk00ac7464 = &angle;
      if (ObjHitObj(NULL, (GameObject_s *)target, -1, 0, 0, 1) != 2) {
        continue;
      }
      if ((source->player_index == 0 || source->player_index == 1) &&
          target->player_index == -1 && g_unk00ad1178 != 0) {
        Arcade_PadLight(source->player_index);
      }
      NewRumble(source->pad->bound_pad, 0.5f, 0);
      NewBuzz(source->pad->bound_pad, 0.1f, 0);
      GameCam_HitJudder();
    }
  }
}

void MoveForcePushedKeep(MoveObj *object) { ForcePushed_MoveCode(object); }

void Player_ClearContext(GameObject_s *object, i32 mode);
void Player_ResetContexts(GameObject_s *object);

static inline i32 ForceBack_Ignores(MoveObj *object) {
  if (object->flags_ef0 & 1) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004c9e70
// from saga-pc legogame/move.cpp ForcedBackCode
void ForcedBackCode(MoveObj *object) {
  f32 radius;
  f32 distance;
  if (ForceBackPos != NULL && !ForceBack_Ignores(object)) {
    distance = NuVecDistSqr(&object->collision_position, ForceBackPos, NULL);
  } else {
    distance = 1000000.0f;
  }
  if (object->character_context == 0x22) {
    object->context_hover_target_y += FRAMETIME;
    if (object->context_timer > 0.0f) {
      object->context_timer -= FRAMETIME;
      if (object->context_timer < 0.0f) {
        object->context_timer = 0.0f;
      }
    }
    if (ForceBackPos == NULL ||
        distance > (radius = ForceBackRadius + 0.2f) * radius) {
      if (object->context_timer <= 0.0f) {
        object->character_context = -1;
        object->flags_1410 &= ~0x20000000;
        object->ground_contact_grace_timer = 0.0f;
        object->flags_e24 |= 0x2000;
      }
    } else if (ForceBackType == 4 && (f64)object->context_timer < (f64)0.2f) {
      object->context_timer = 0.2f;
    }
    NewRumble(object->pad->bound_pad,
              (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.6f), 0);
  } else if (ForceBackPos != NULL && (GameObject_s *)object != ForceBackObj &&
             (ForceBackType != 2 ||
              (object->character_data->model_flags & 0x10) != 0) &&
             (ForceBackType != 3 || ForceBackObj == NULL ||
              ((MoveObj *)ForceBackObj)->force_target == object)) {
    radius = (f32)((f64)ForceBackRadius - (f64)0.2f);
    if (distance < radius * radius) {
      Player_ClearContext((GameObject_s *)object, 1);
      Player_ResetContexts((GameObject_s *)object);
      object->context_timer = 0.5f;
      object->context_hover_target_y = 0.0f;
      object->character_context = 0x22;
      object->context_animation = 5;
      PlaySfx("JForcePush", &object->collision_position);
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00941740
extern f32 ForcePush_Speed;
// GLOBAL: LEGOBATMAN 0x0085cb20
extern const f32 ForcePushApproachInnerSquare;
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
extern "C" f32 NuFsqrt(f32 f);

// FUNCTION: LEGOBATMAN 0x004c9100
// from saga-pc legogame/move.cpp ForcePushed_SetTargetMom (LB1 is an older
// build)
i32 ForcePushed_SetTargetMom(MoveObj *object, f32 *seek_rate) {
  MoveObj *source = object->force_target;
  MoveObj *nearest;
  f32 candidate_distance;
  nuvec_s vectors[2];
  MoveObj *candidate;
  f32 distance_squared;
  i32 index;
  u16 angle;
  if (source != NULL) {
    if (!((source->flags_e20 & 0x80) != 0 ||
          (source->flags_e20 & 0x100) != 0)) {
      if (object->action_movement_state == 4 &&
          Cheat_IsOn((CHEAT_s *)&g_unk00937060)) {
        angle = NuAtan2D(
            object->collision_position.x - source->collision_position.x,
            object->collision_position.z - source->collision_position.z);
        object->target_velocity_x = -NuSinApprox(angle) * ForcePush_Speed;
        object->target_velocity_z =
            -NuSinApprox(angle + 0x4000) * ForcePush_Speed;
        return 0;
      }
      if (Unk009cb0e0 != 0 && (object->flags_1fc & 0x80) == 0 &&
          (source->flags_e20 & 0x300) == 0 && (source->flags_e20 & 0x80) == 0) {
        nearest = NULL;
        distance_squared = 2.25f;
        vectors[1].x = object->position.x - source->position.x;
        vectors[1].z = object->position.z - source->position.z;
        candidate = (MoveObj *)Obj;
        for (index = 0; index < HIGHGAMEOBJECT;
             ++index, candidate = (MoveObj *)((u8 *)candidate + 0x1648)) {
          if (!Move_CanGrab((MvObj *)candidate, (MvObj *)object,
                            (MvObj *)source) ||
              candidate->f17c > object->f188 ||
              candidate->f188 < object->f17c) {
            continue;
          }
          vectors[0].x = candidate->position.x - object->position.x;
          vectors[0].z = candidate->position.z - object->position.z;
          if (!(vectors[1].x * vectors[0].x + vectors[1].z * vectors[0].z <
                0.0)) {
            candidate_distance =
                vectors[0].z * vectors[0].z + vectors[0].x * vectors[0].x;
            if (candidate_distance < distance_squared) {
              distance_squared = candidate_distance;
              nearest = candidate;
            }
          }
        }
        if (nearest != NULL) {
          angle = NuAtan2D(
              nearest->collision_position.x - object->collision_position.x,
              nearest->collision_position.z - object->collision_position.z);
          object->target_velocity_x = NuSinApprox(angle) * ForcePush_Speed;
          object->target_velocity_z =
              NuSinApprox(angle + 0x4000) * ForcePush_Speed;
          return 0;
        }
      }
      angle =
          NuAtan2D(object->collision_position.x - source->collision_position.x,
                   object->collision_position.z - source->collision_position.z);
      object->target_velocity_x = NuSinApprox(angle) * ForcePush_Speed;
      object->target_velocity_z = NuSinApprox(angle + 0x4000) * ForcePush_Speed;

    } else {
      object->target_velocity_x = object->target_velocity_z = 0.0f;
      if (source->character_context == 0x1b && source->context_phase == 1) {
        vectors[0].x = source->external_force_x;
        vectors[0].z = source->external_force_z;
        distance_squared =
            NuVecDistSqr(&*vectors, &object->position, &vectors[1]);
        if (!(ForcePushApproachInnerSquare > distance_squared)) {
          distance_squared =
              distance_squared < 0.2f * 0.2f
                  ? (f32)((NuFsqrt(distance_squared) - 0.1f) / 0.1f)
                  : 1.0f;
          if (distance_squared > 0.0f) {
            NuVecNorm(&vectors[1], &vectors[1]);
            NuVecScale((nuvec_s *)&object->target_velocity_x, &vectors[1],
                       1.0f);
          }
        }
        *seek_rate = 20.0f;
        return 1;
      }
    }
  } else {
    object->target_velocity_x = object->target_velocity_z = 0.0f;
  }
  return 0;
}

struct CABLE_s;
struct Unk418870Slot;
GameObject_s *FUN_00418550(GameObject_s *obj, nuvec_s *pos, f32 radius);
Unk418870Slot *Unk_00418870(char *obj, i32 pos, f32 radius);
CABLE_s *CreateCable(GameObject_s *source, GameObject_s *target, i32 sfx,
                     u8 flags);
CABLE_s *CreateCable2(GameObject_s *source, GameObject_s *target, i32 sfx,
                      u8 flags);
// GLOBAL: LEGOBATMAN 0x00936040
extern f32 g_unk00936040;
// GLOBAL: LEGOBATMAN 0x00936e34
extern i32 g_unk00936e34;
// GLOBAL: LEGOBATMAN 0x009ca8c0
extern void *g_unk009ca8c0;
// GLOBAL: LEGOBATMAN 0x00936458
extern i16 g_unk00936458;
// GLOBAL: LEGOBATMAN 0x00936448
extern i16 g_unk00936448;
// GLOBAL: LEGOBATMAN 0x00936444
extern i16 g_unk00936444;
// GLOBAL: LEGOBATMAN 0x00936470
extern i16 g_unk00936470;
// GLOBAL: LEGOBATMAN 0x009364cc
extern i16 g_unk009364cc;
// GLOBAL: LEGOBATMAN 0x00936504
extern i16 g_unk00936504;
// GLOBAL: LEGOBATMAN 0x00960ebc
extern i32 g_unk00960ebc;
// GLOBAL: LEGOBATMAN 0x00960ec0
extern i32 g_unk00960ec0;
// GLOBAL: LEGOBATMAN 0x00960ec4
extern i32 g_unk00960ec4;
// GLOBAL: LEGOBATMAN 0x00960ec8
extern i32 g_unk00960ec8;
// GLOBAL: LEGOBATMAN 0x009c61d4
extern u32 g_unk009c61d4;

// FUNCTION: LEGOBATMAN 0x004cc1e0
void FUN_004cc1e0(GameObject_s *object, i32 flag) {
  GameObject_s *a;
  GameObject_s *b;
  i16 type;
  if ((object->b9db == -1 || object->b9db == 'K') && object->cable157c == 0 &&
      (object->b24c == -1 || (object->b1fc & 0x80) != 0)) {
    nuvec_s *pos = &object->v80;
    a = FUN_00418550(object, pos, g_unk00936040 * 0.9f);
    b = (GameObject_s *)Unk_00418870((char *)object, (i32)pos,
                                     g_unk00936040 * 0.9f);
    if (a != 0 || b != 0) {
      object->flags1310 |= 0x40;
      if (flag == 0 || (WORLD->current_level == g_unk009ca8c0 &&
                        object->type15b0 == g_unk00936458)) {
        if (a != 0) {
          if ((a->p54->p24->flags144 & 8) != 0) {
            g_unk009c61d4 = g_unk009c61d4 & ~4u | 8;
          } else {
            g_unk009c61d4 = g_unk009c61d4 & ~8u | 4;
          }
          *(u8 *)((char *)object + 0xb83) = 6;
          *(GameObject_s **)((char *)object + 0xb68) = a;
        }
        if (b != 0) {
          *(GameObject_s **)((char *)object + 0xb68) = b;
          *(u8 *)((char *)object + 0xb83) = 7;
        }
      } else {
        if (g_unk00936e34 != 0) {
          if (b != 0) {
            object->cable157c = CreateCable2(object, b, 1, 4);
          } else if (a != 0) {
            object->cable157c = CreateCable(object, a, 1, 4);
          }
        } else {
          object->cable157c = CreateCable(object, a, 1, 0);
        }
        type = object->type15b0;
        if (type == g_unk00936448 || type == g_unk00936444) {
          if ((a->p54->p24->flags144 & 8) != 0) {
            Hint_SetComplete(g_unk00960ebc);
          } else {
            Hint_SetComplete(g_unk00960ec0);
          }
        } else if (type == g_unk00936470) {
          Hint_SetComplete(g_unk00960ec8);
        } else if (type == g_unk009364cc || type == g_unk00936504) {
          Hint_SetComplete(g_unk00960ec4);
        }
      }
    }
  }
  ForceGlowCode((MoveObj *)object, 0xc6);
}

// GLOBAL: LEGOBATMAN 0x00941774
extern i16 Unk00941774;
// GLOBAL: LEGOBATMAN 0x009612e4
extern f32 Unk009612e4;
// GLOBAL: LEGOBATMAN 0x00936fd0
extern char Unk00936fd0;
i32 DeactivatePlayer(GameObject_s *obj, f32 time, GameObject_s *by);
void FastWeaponOut(GameObject_s *obj, i32 force_sound);
i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
i32 FUN_0042f410(GameObject_s *o);
i32 CannotKill(GameObject_s *obj);

// Stand-in for 0x4bf280 (lives in jumping_unk.cpp): gives CommunicateCode its
// register convention (target esi, owner edi).
static i32 Unk_004bf280(GameObject_s *go, GameObject_s *owner) {
  u8 *target = (u8 *)go;
  i8 context;
  u32 flags;
  if (!FUN_0042f410(go) || (owner != NULL && go == owner) ||
      target[0x24c] != 0xff || (*(u32 *)(target + 0x140c) & 0x80000000) != 0 ||
      CannotKill(go) != 0) {
    return 0;
  }
  flags = *(u32 *)(*(u8 **)(*(u8 **)(target + 0x54) + 0x24) + 0x13c);
  if ((flags & 0x40) != 0) {
    return 0;
  }
  context = target[0x9db];
  if (context == 0x3c || context == 0xf || context == 0x68 || context == 0x47 ||
      context == 0x46 || context == 0x6b || context == 0x6c) {
    return 0;
  }
  return (flags & 0x8000) == 0;
}

// FUNCTION: LEGOBATMAN 0x004cc4b0
// from saga-pc legogame/move.cpp CommunicateCode (object in eax)
static void CommunicateCode(MoveObj *object, i32 pressed, i32 mode) {
  MoveObj *target;
  f32 *frame;
  f32 events[4];
  f32 elapsed;
  i32 i;
  i32 random;
  if (object->character_context == 0x1a) {
    frame = AnimPlaying((ANIMPACKET_s *)&object->anim_packet,
                        object->context_animation, 1, 0);
    if (frame == NULL) {
      return;
    }
    if (mode == 0) {
      AnimListFrameArray((CHARACTERMODEL_s *)object->model,
                         object->context_animation, events);
      if (events[0] >= 1.0f && events[1] >= 1.0f && events[2] >= 1.0f &&
          events[3] >= 1.0f) {
        if (*frame <= events[0]) {
          object->communicate_blend = 0.0f;
        } else if (*frame < events[1]) {
          object->communicate_blend =
              (*frame - events[0]) / (events[1] - events[0]);
        } else if (*frame < events[2]) {
          object->communicate_blend = 1.0f;
        } else if (*frame < events[3]) {
          object->communicate_blend =
              1.0f - ((*frame - events[2]) / (events[3] - events[2]));
        } else {
          object->communicate_blend = 0.0f;
        }
      }
    }
    elapsed = object->context_timer + FRAMETIME;
    object->context_timer = elapsed;
    if (elapsed >= object->context_duration) {
      object->communicate_blend = 0.0f;
      object->character_context = -1;
      if ((object->flags_1fc & 0x80) != 0 &&
          Cheat_IsOn((CHEAT_s *)&Unk00936fd0)) {
        target = (MoveObj *)Obj;
        for (i = 0; i < HIGHGAMEOBJECT;
             ++i, target = (MoveObj *)((u8 *)target + 0x1648)) {
          if (Unk_004bf280((GameObject_s *)target, (GameObject_s *)object) &&
              NuVecDistSqr(&object->collision_position,
                           &target->collision_position, NULL) < 9.0f &&
              DeactivatePlayer((GameObject_s *)target, Unk009612e4,
                               (GameObject_s *)object)) {
            PlaySfx("R2Zap", &target->collision_position);
            AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, Unk00941774,
                          &target->collision_position);
            GameCam_HitJudder();
            target->action_movement_state = 2;
            random = qrand();
            target->context_variant_flags |= 0x200;
            target->context_hover_target_y =
                (f32)((f64)random * (f64)(1.0f / 65535.0f) * (f64)0.3f +
                      (f64)0.2f);
            return;
          }
        }
      }
    }
    return;
  }
  if (pressed == 0 || object->character_context != 0xff ||
      (object->character_data->config->flags_144 & 0x80000) == 0 ||
      object->model->data->i1ac == 0) {
    return;
  }
  object->context_timer = 0.0f;
  object->character_context = 0x1a;
  object->context_animation = 0x6b;
  object->context_duration =
      AnimDuration(object->character_id, 0x6b, 0.0f, 0.0f, 1);
  if (mode != 0) {
    FastWeaponOut((GameObject_s *)object, 0);
  }
}

void MoveCommunicateKeep(MoveObj *object, i32 pressed, i32 mode) {
  CommunicateCode(object, pressed, mode);
}

// GLOBAL: LEGOBATMAN 0x009cb0b4
extern i32 lightning_type;
// GLOBAL: LEGOBATMAN 0x00942de8
extern f32 lightning_sizew[2];
// GLOBAL: LEGOBATMAN 0x00942df0
extern f32 lightning_sizel[2];
// GLOBAL: LEGOBATMAN 0x00942df8
extern f32 lightning_sizewab[2];
// GLOBAL: LEGOBATMAN 0x00942e00
extern f32 lightning_endw[2];
// GLOBAL: LEGOBATMAN 0x00942e08
extern i32 lightning_col[2];
void ForceLightning_Origin(GameObject_s *obj, nuvec_s *primary,
                           nuvec_s *secondary);
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
void NuLgtLaser(i32 type, f32 sizew, f32 sizel, f32 sizewab, nuvec_s *pos,
                nuvec_s *dir, u32 col, f32 endw, f32 len);

// FUNCTION: LEGOBATMAN 0x004c70e0
// register-convention static (lightning_index in esi)
static void DrawLightningBolts(MoveObj *object, MoveObj *target,
                               i32 lightning_index) {
  nuvec_s origins[2];
  nuvec_s target_position;
  nuvec_s reflected_origin;
  nuvec_s reflected_target;
  nuvec_s delta;
  f32 height;
  f32 distance;
  f32 plane;
  i32 random;
  i32 index;
  ForceLightning_Origin((GameObject_s *)object, &origins[0], &origins[1]);
  target_position.x = target->collision_position.x;
  target_position.z = target->collision_position.z;
  height = target->upper_y - target->lower_y;
  for (index = 0; index < 2; index++) {
    if ((f64)origins[index].y != 1000000000.0) {
      random = qrand();
      target_position.y = target->lower_y + height * 0.25 +
                          (height * 0.5) * (random * (f64)(1.0f / 65535.0f));
      distance = NuVecDist(&target_position, &origins[index], &delta);
      NuLgtLaser(lightning_type, lightning_sizew[lightning_index],
                 lightning_sizel[lightning_index],
                 lightning_sizewab[lightning_index], &origins[index], &delta,
                 lightning_col[lightning_index],
                 lightning_endw[lightning_index], distance);
      PlaySfx("ForceLightningLp", &target->collision_position);
      if (object->reflection_active != 0 && object->reflection_enabled == 2) {
        reflected_origin = origins[index];
        reflected_target = target_position;
        if ((f64)WORLD->current_level->reflect_y != 2000000.0) {
          plane = WORLD->current_level->reflect_y;
        } else {
          plane = object->reflection_height;
        }
        reflected_origin.y = plane - (reflected_origin.y - plane);
        reflected_target.y = plane - (reflected_target.y - plane);
        distance = NuVecDist(&reflected_target, &reflected_origin, &delta);
        NuLgtLaser(lightning_type, lightning_sizew[1], lightning_sizel[1],
                   lightning_sizewab[1], &reflected_origin, &delta,
                   lightning_col[1], lightning_endw[1], distance);
      }
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00942e4c
static f32 CombatReactionHorizontalScale = 2.0f;
// GLOBAL: LEGOBATMAN 0x00942e50
static f32 CombatReactionVerticalScale = 6.0f;
// GLOBAL: LEGOBATMAN 0x00942e68
static f32 ForcePushDuration = 0.8f;
// GLOBAL: LEGOBATMAN 0x00942e6c
static f32 ForcePushStrongDuration = 2.5f;
// GLOBAL: LEGOBATMAN 0x00942e70
static f32 ForcePushMindTrickDuration = 0.4f;
// GLOBAL: LEGOBATMAN 0x009cb0dc
static i32 ForcePush_Waft = 0;
// GLOBAL: LEGOBATMAN 0x00ab0894
extern i32 FreePlay;
// GLOBAL: LEGOBATMAN 0x0085cb04
extern const f32 ForcePushSearchRadiusSquare;
struct MoveCInfo {
  char pad0[8];
  u64 flags; // 0x08
};
// GLOBAL: LEGOBATMAN 0x0094176c
extern MoveCInfo *CInfo;
struct GAMEPAD_s;
struct Unk4c6fa0Obj;
// 0x40147e is the thunk of 0x4c6980 (saga EndForce), 0x4c6fa0 is ReleaseForce.
void FUN_0040147e(Unk4c6fa0Obj *obj, i32 arg);
void FUN_004c6fa0(Unk4c6fa0Obj *obj, i32 arg);
void SetObjAsHeadTarget(MoveObj *object, MoveObj *target, i32 priority, f32 a,
                        f32 b, f32 c);
void FastWeaponIn(GameObject_s *obj, i32 force_sound);
void PlayHurtSfx(GameObject_s *object);
void KillRumble(GameObject_s *object);
void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration,
                      f32 speed);
u16 GamePad_InputAngle(GameObject_s *object, GAMEPAD_s *pad);
i32 RotDiff(u16 current, u16 target);
void SetFlicker(GameObject_s *object, f32 duration);
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
extern "C" int abs(int);

union MoveFloatBits {
  f32 f;
  u32 u;
};
static inline f32 MoveFabs(f32 value) {
  MoveFloatBits in;
  MoveFloatBits out;
  in.f = value;
  out.u = in.u & 0x7fffffff;
  return out.f;
}

// FUNCTION: LEGOBATMAN 0x004c7390
// from saga-pc legogame/move.cpp ForcePushCode (object in eax); LB1 starts the
// push here too (saga does that in FindForcePushTarget)
static void ForcePushCode(MoveObj *object, i32 pressed, i32 held) {
  MoveObj *initial_target;
  MoveObj *target;
  f32 remaining;
  if (object->character_context == 0x1b) {
    AlertSurroundingCreatures((GameObject_s *)object,
                              &object->collision_position, 0);
    if (object->pad->wbits.forced_flag) {
      held = 1;
    }
    object->e20.glowing = 1;
    initial_target = object->force_target;
    if (initial_target != NULL) {
      if (initial_target->character_context == 0xf ||
          initial_target->character_context == 0x68) {
        object->force_target = NULL;
        FUN_0040147e((Unk4c6fa0Obj *)object, 0);
      } else if (!initial_target->b1fc.in_use ||
                 !initial_target->b1fc.character || initial_target->dead != 0) {
        object->force_target = NULL;
      } else if (!object->e20.take_over && !object->e20.highlight_only &&
                 initial_target->character_context != 0x1c) {
        object->force_target = NULL;
        FUN_0040147e((Unk4c6fa0Obj *)object, 0);
      }
    }
    if (object->force_target != NULL) {
      target = object->force_target;
      SetObjAsHeadTarget(object, target, 3, 1.0f, 0.0f, 0.0f);
      SetObjAsHeadTarget(target, object, 3, 1.0f, 0.0f, 0.0f);
      if (object->e20.highlight_only) {
        object->glow.glow_pending = target;
        object->glow.glow_pending_kind = 2;
        if (object->glow.glow_pending != NULL && object->e20.lightning) {
          DrawLightningBolts(object, target, 0);
        }
      } else {
        f32 duration;
        i32 throw_target;
        if (target != NULL) {
          NewRumble(target->pad->bound_pad,
                    (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.4f), 0);
          if (object->e20.lightning) {
            DrawLightningBolts(object, target, 1);
          }
        }
        object->glow.glow_pending = target;
        object->glow.glow_pending_kind = 2;
        if (target->character_context != 0x1c ||
            (target->character_data->model_flags & 0x20) != 0 ||
            target->model->data->anims[target->context_animation] == 0 ||
            CurrentAnim(&target->anim_packet) == target->context_animation) {
          object->context_timer = object->context_timer + FRAMETIME;
        }
        NewRumble(object->pad->bound_pad,
                  (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.4f), 0);
        if (object->e20.take_over) {
          duration = ForcePushMindTrickDuration;
        } else if (object->e20.choke || object->e20.lightning) {
          duration = ForcePushStrongDuration;
        } else {
          duration = ForcePushDuration;
        }
        throw_target = 0;
        object->context_phase = 0;
        if (object->b1fc.player && (object->flags_1f8_word & 0x40000) == 0 &&
            ForcePush_Waft != 0 && !target->b1fc.player &&
            object->context_timer >= (f64)0.2f &&
            object->pad->input_magnitude > 0.0f &&
            (!object->e20.lightning ||
             (target->character_data->config->flags_13c & 0x4000) == 0) &&
            (object->e20.choke || object->e20.lightning)) {
          i32 difference;
          object->context_phase = 1;
          object->external_force_x =
              NuSinApprox(object->facing_angle) * 0.5 + object->position.x;
          object->external_force_y =
              (object->f188 - object->f17c) * 0.0 + object->f17c;
          object->external_force_z =
              NuSinApprox(object->facing_angle + 0x4000) * 0.5 +
              object->position.z;
          difference =
              RotDiff(GamePad_InputAngle((GameObject_s *)object,
                                         (GAMEPAD_s *)object->pad),
                      NuAtan2D(target->position.x - object->position.x,
                               target->position.z - object->position.z));
          if (abs(difference) < 0xaaa) {
            throw_target = 1;
          } else if (object->context_timer >= duration - (f64)0.3f) {
            object->context_timer = duration - (f64)0.3f;
          }
        }
        if (object->context_timer >= duration ||
            (!object->e20.choke && !object->e20.lightning &&
             !object->e20.take_over && object->context_timer >= (f64)0.2f &&
             initial_target->contact_count != 0 &&
             MoveFabs(initial_target->contact_normal_y) <
                 NuSinApprox(0x6aaa))) {
          if (throw_target != 0) {
            i32 angle;
            f32 speed;
            object->context_id = -1;
            object->force_target = NULL;
            object->pad->wbits.forced_flag = 0;
            object->force_action_target = NULL;
            target->force_target = NULL;
            FUN_0040147e((Unk4c6fa0Obj *)target, 0);
            if (throw_target == 1) {
              PlaySfx("JForcePush", &object->collision_position);
              KillRumble((GameObject_s *)object);
              PlayHurtSfx((GameObject_s *)target);
              GameCam_NewShake(NULL, 0.75f, 0.75f, 1.0f);
              target->character_context = 0x5f;
              if (target->model->data->i2e4 != 0) {
                target->context_animation = 0xb9;
                ResetAnimPacket((ANIMPACKET_s *)&target->anim_packet, -1);
              } else if (target->model->data->i14 != 0) {
                target->context_animation = 5;
              }
              target->current_hp = 1;
              target->context_timer = 0.0f;
              target->context_duration = 2.0f;
              angle = NuAtan2D(
                  target->collision_position.x - object->collision_position.x,
                  target->collision_position.z - object->collision_position.z);
              speed = (qrand() * (f64)(1.0f / 65535.0f) * 0.4f + 0.8f) *
                      CombatReactionHorizontalScale;
              target->external_force_x = NuSinApprox(angle) * speed;
              target->external_force_z = NuSinApprox(angle + 0x4000) * speed;
              target->v9e4.b9 = 0;
              target->velocity_y =
                  (qrand() * (f64)(1.0f / 65535.0f) * 0.4f + 0.8f) *
                  CombatReactionVerticalScale;
              if (object->player_index != 0 && object->player_index != 1) {
                target->hit_variant = -1;
              } else {
                target->hit_variant = object->player_index;
              }
              SetFlicker((GameObject_s *)target, 0.4f);
            }
          } else {
            if (!object->e20.take_over &&
                ((target->character_data->model_flags & 0x10) == 0 ||
                 target->max_hitpoints <= 1)) {
              i32 immune;
              i32 damage;
              if (FreePlay != 0 && object->e20.lightning &&
                  (target->character_data->config->flags_13c & 0x4000) != 0) {
                immune = 1;
                damage = 0;
              } else {
                immune = 0;
                damage = 1;
                if (target->player_index == -1) {
                  damage = target->current_hp;
                }
              }
              if (ObjHitObj((GameObject_s *)object, (GameObject_s *)target,
                            damage, 0, 0, 1) != 2) {
                i32 angle;
                if (object->e20.choke && immune == 0) {
                  target->fall_animation_timer = 0.2f;
                }
                angle = NuAtan2D(target->collision_position.x -
                                     object->collision_position.x,
                                 target->collision_position.z -
                                     object->collision_position.z);
                target->velocity_x = NuSinApprox(angle) * 3.0;
                target->velocity_z = NuSinApprox(angle + 0x4000) * 3.0;
              }
              {
                MoveObj *cleanup_target = object->force_target;
                if (cleanup_target != NULL) {
                  cleanup_target->force_target = NULL;
                  FUN_0040147e((Unk4c6fa0Obj *)cleanup_target, 0);
                }
              }
              object->force_target = NULL;
              object->pad->wbits.forced_flag = 0;
              object->force_action_target = NULL;
            } else {
              if (object->e20.take_over) {
                if (DeactivatePlayer((GameObject_s *)target, 5.0f, NULL) != 0) {
                  target->action_movement_state = 1;
                  target->context_hover_target_y =
                      qrand() * (f64)(1.0f / 65535.0f) * 0.3f + 0.2f;
                }
              } else {
                DeactivatePlayer((GameObject_s *)target, Unk009612e4, NULL);
              }
              NewBuzz(object->pad->bound_pad, 0.1f, 0);
              GameCam_Blend((GAMECAMERA_s *)GameCam, 0.5f, 0.0f, 1);
            }
          }
          object->context_duration = 0.0f;
          GameCam_HitJudder();
        }
      }
    }
    if (object->context_duration >= (f64)0.2f && held != 0 &&
        object->force_target != NULL) {
      remaining = object->context_duration - FRAMETIME;
      object->context_duration = remaining;
      if (remaining <= (f64)0.2f) {
        object->context_duration = 0.2f;
      }
    } else if ((object->flags_1f8_word & 0x40000) == 0) {
      remaining = object->context_duration - FRAMETIME;
      object->context_duration = remaining;
      if (remaining <= 0.0f) {
        target = object->force_target;
        if (object->context_timer >= (f64)0.4f && target != NULL &&
            target->b1fc.in_use && target->dead == 0 &&
            (object->character_data->model_flags & 0x10) != 0) {
          DeactivatePlayer((GameObject_s *)target, Unk009612e4 * 0.5, NULL);
          NewRumble(object->pad->bound_pad, 0.5f, 0);
        }
        FUN_004c6fa0((Unk4c6fa0Obj *)object, 0);
        if (object->e20.choke && target != NULL) {
          target->fall_animation_timer = 0.2f;
        }
      }
    }
  } else if (object->pad->wbits.forced_flag && object->ground_flags != 0 &&
             (object->character_context == 0xff ||
              (CInfo[(i8)object->character_context].flags & 4) != 0 ||
              object->character_context == 6 ||
              object->character_context == 7)) {
    i32 choke_style;
    i32 second_style;
    i32 selected_direct;
    i32 candidate_direct;
    i32 index;
    MoveObj *best;
    MoveObj *candidate;
    f32 best_distance;
    f32 distance;
    nuvec_s delta;
    choke_style = object->character_data->config->flags_13c & 2;
    second_style = object->character_data->config->flags_13c & 4;
    selected_direct = 0;
    if (object->pad->wbits.forced_flag && object->force_action_target != NULL) {
      best = object->force_action_target;
    } else {
      best_distance = ForcePushSearchRadiusSquare;
      candidate = (MoveObj *)Obj;
      best = NULL;
      selected_direct = 0;
      for (index = 0; index < HIGHGAMEOBJECT;
           index++, candidate = (MoveObj *)((u8 *)candidate + 0x1648)) {
        if (!candidate->b1fc.in_use || !candidate->b1fc.character ||
            candidate->dead != 0 || candidate->character_context == 0x39 ||
            candidate->character_context == 0x3c ||
            candidate->character_context == 0x3b ||
            candidate->model_draw_result == 0 ||
            candidate->character_context == 0x17 ||
            candidate->character_context == 0xf ||
            candidate->character_context == 0x68 ||
            candidate->character_context == 0x47 ||
            candidate->character_context == 0x46) {
          continue;
        }
        if ((CInfo[(i8)candidate->character_context].flags & 0x8000) != 0) {
          candidate_direct = 0;
        }
        if (choke_style != 0) {
          if (second_style != 0) {
            if (candidate->model->data->i150 == 0) {
              continue;
            }
          } else if (candidate->model->data->i14c == 0) {
            continue;
          }
        } else if ((candidate->character_data->model_flags & 0x10) == 0 &&
                   candidate->model->data->i104 != 0) {
          candidate_direct = 1;
        } else if (candidate->model->data->i0ac == 0) {
          if ((candidate->character_data->model_flags & 0x10) == 0 ||
              candidate->model->data->i14 == 0) {
            continue;
          }
        }
        distance = NuVecDistSqr(&object->collision_position,
                                &candidate->collision_position, &delta);
        if (distance < best_distance) {
          best_distance = distance;
          best = candidate;
          selected_direct = candidate_direct;
        }
      }
    }
    if (best != NULL) {
      object->e20.glowing = 1;
      object->glow.glow_pending = best;
      object->glow.glow_pending_kind = 2;
      SetObjAsHeadTarget(object, best, 3, 1.0f, 0.0f, 0.0f);
      if (pressed != 0) {
        object->context_timer = 0.0f;
        object->force_target = best;
        object->context_duration = 0.3f;
        object->character_context = 0x1b;
        GameCam_Blend((GAMECAMERA_s *)GameCam, 0.5f, 0.0f, 1);
        if (selected_direct != 0) {
          object->e20.take_over = 1;
          object->e20.choke = 0;
          object->e20.lightning = 0;
          PlaySfx("ForceMindTrick", &object->collision_position);
        } else {
          object->e20.take_over = 0;
          object->e20.lightning = 0;
          if ((object->character_data->config->flags_13c & 2) != 0) {
            object->e20.choke = 1;
            if ((object->character_data->config->flags_13c & 4) != 0) {
              object->e20.lightning = 1;
              best->context_animation = 0x54;
            } else {
              object->e20.lightning = 0;
              best->context_animation =
                  best->model->data->i14c != 0 ? 0x53 : 0x41;
            }
          } else if ((best->character_data->model_flags & 0x10) != 0 &&
                     best->model->data->i0ac == 0 &&
                     best->model->data->i14 != 0) {
            object->e20.choke = 0;
            best->context_animation = 5;
          } else {
            object->e20.choke = 0;
            best->context_animation = 0x2b;
          }
          best->force_target = object;
          best->character_context = 0x1c;
          FastWeaponIn((GameObject_s *)best, 1);
          PlaySfx("JForcePush", &object->collision_position);
        }
      }
    }
  }
}

// Keeps ForcePushCode alive and static until its caller (0x4d8b60) is in this
// file.
void Unk_InlineUser_004c7390(MoveObj *object, i32 pressed, i32 held) {
  ForcePushCode(object, pressed, held);
}

struct NetCharView;
i32 NetCharMatches(NetCharView *p, i32 v);
// GLOBAL: LEGOBATMAN 0x009c5828
extern i32 MiniCutCam;
i32 SuperWeirdo(GameObject_s *object);
struct Unk5e6220Target;
void PlayGruntSfx(GameObject_s *object);

// STUB: LEGOBATMAN 0x004c83e0
// from saga-pc legogame/move.cpp FindForcePushTarget
void FindForcePushTarget(MoveObj *object, i32 activate, i32 target_filter) {
  i32 second_style;
  MoveObj *best;
  i32 selected_second;
  i32 choke_style;
  i32 selected_direct;
  i32 selected_choke;
  f32 best_distance;
  i32 index;
  u32 candidate_flags;
  i32 super_weirdo;
  nuvec_s delta;
  i32 candidate_choke;
  i32 candidate_direct;
  i32 target_special;
  i32 candidate_second;
  MoveObj *candidate;
  f32 distance;
  u16 forced;

  if (object->character_context == 0x1b ||
      (object->flags_e20 & 0x100000) != 0 ||
      (object->player_index != -1 && MiniCutCam != 0) ||
      (object->flags_e20 & 0x4000000) != 0) {
    return;
  }

  forced = (object->pad->runtime_flags >> 4) & 1;
  if (forced) {
    activate = 1;
  }
  if (!(object->flags_1fc & 0x80) && forced == 0) {
    return;
  }
  if (object->ground_flags == 0) {
    return;
  }
  if (object->character_context != 0xff &&
      !NetCharMatches((NetCharView *)object, 0x1b) &&
      (CInfo[(i8)object->character_context].flags & 4) == 0 &&
      object->character_context != 6 && object->character_context != 7) {
    return;
  }

  choke_style = object->character_data->config->flags_13c & 2;
  second_style = object->character_data->config->flags_13c & 4;

  if ((object->pad->runtime_flags & 0x10) != 0 &&
      object->force_action_target != NULL) {
    best = object->force_action_target;
    candidate_direct = 0;
    candidate_choke = choke_style;
    selected_second = second_style;
    target_special = best->character_data->model_flags & 0x10;
    if (target_special == 0 &&
        (best->character_data->config->flags_13c & 0x40) != 0 &&
        best->model->data->i104 != 0) {
      candidate_direct = 1;
    } else if (choke_style == 0 && second_style == 0) {
      if (target_special == 0 && best->model->data->i104 != 0) {
        candidate_direct = 1;
      } else if (best->model->data->i0ac == 0 &&
                 (target_special == 0 || best->model->data->i14 == 0)) {
        return;
      }
    } else if (second_style != 0) {
      if (best->model->data->i150 == 0) {
        if (target_special == 0) {
          return;
        }
        candidate_direct = 0;
        candidate_choke = 0;
        selected_second = 0;
      }
    } else if (best->model->data->i14c == 0) {
      if (target_special == 0) {
        return;
      }
      candidate_direct = 0;
      candidate_choke = 0;
      selected_second = 0;
    }
    selected_direct = candidate_direct;
    selected_choke = candidate_choke;
  } else {
    super_weirdo = SuperWeirdo((GameObject_s *)object);
    if (super_weirdo != 0) {
      if (qrand() < 0x8000) {
        choke_style = 1;
        second_style = 0;
      } else {
        choke_style = 0;
        second_style = 1;
      }
    }

    best_distance = ForcePushSearchRadiusSquare;
    candidate = (MoveObj *)Obj;
    best = NULL;
    selected_choke = 0;
    selected_second = 0;
    selected_direct = 0;
    for (index = 0; index < HIGHGAMEOBJECT;
         index++, candidate = (MoveObj *)((u8 *)candidate + 0x1648)) {
      if ((candidate->flags_1fc & 1) == 0 || candidate == object ||
          (candidate->flags_1fc & 0x1000) == 0 || candidate->dead != 0 ||
          candidate->model_draw_result == 0 ||
          candidate->character_context == 0x39 ||
          candidate->character_context == 0x3c ||
          candidate->character_context == 0x3b ||
          candidate->character_context == 0x17 ||
          candidate->character_context == 0x41 ||
          candidate->character_context == 0xf ||
          candidate->character_context == 0x68 ||
          candidate->character_context == 0x47 ||
          candidate->character_context == 0x46 ||
          candidate->character_context == 0x6b ||
          candidate->character_context == 0x6c) {
        continue;
      }
      candidate_flags = candidate->character_data->config->flags_13c;
      if ((candidate_flags & 0x8000) != 0 ||
          (CInfo[(i8)candidate->character_context].flags & 0x8000) != 0 ||
          (candidate->character_data->config->flags_144 & 0x200000) != 0 ||
          (candidate->flags_1410 & 0x4000100) != 0) {
        continue;
      }
      if (target_filter == 1) {
        if (candidate->player_index != -1) {
          continue;
        }
        if ((candidate->flags_1f8 & 5) != 0 &&
            (((u64)1 << candidate->object_id) &
             ((MoveObjectSys *)WORLD->api_object_sys)
                 ->line_of_sight[object->object_id]) == 0) {
          continue;
        }
      } else if (target_filter == 2 && candidate->player_index == -1) {
        continue;
      }
      if ((candidate->portal_flags & 0x80000000) != 0) {
        continue;
      }

      candidate_choke = choke_style;
      candidate_second = second_style;
      candidate_direct = 0;
      if ((candidate->character_data->model_flags & 0x10) == 0 &&
          (candidate_flags & 0x40) != 0 && candidate->model->data->i104 != 0) {
        candidate_direct = 1;
      } else if (choke_style == 0 && second_style == 0) {
        if ((candidate->character_data->model_flags & 0x10) == 0 &&
            candidate->model->data->i104 != 0) {
          candidate_direct = 1;
        } else if (candidate->model->data->i0ac == 0) {
          if ((candidate->character_data->model_flags & 0x10) == 0 ||
              candidate->model->data->i14 == 0) {
            continue;
          }
        }
      } else if (super_weirdo != 0 && qrand() < 0x8000 &&
                 (candidate->character_data->model_flags & 0x10) == 0 &&
                 candidate->model->data->i104 != 0) {
        candidate_direct = 1;
      } else if (second_style != 0) {
        if (candidate->model->data->i150 == 0) {
          if ((candidate->character_data->model_flags & 0x10) == 0) {
            continue;
          }
          candidate_choke = 0;
          candidate_second = 0;
          candidate_direct = 0;
        }
      } else if (candidate->model->data->i14c == 0) {
        if ((candidate->character_data->model_flags & 0x10) == 0) {
          continue;
        }
        candidate_choke = 0;
        candidate_second = 0;
        candidate_direct = 0;
      }

      distance = NuVecDistSqr(&object->collision_position,
                              &candidate->collision_position, &delta);
      if (distance < best_distance) {
        if (delta.x * object->facing_x + delta.z * object->facing_z < 0.0) {
          best_distance = distance;
          best = candidate;
          selected_direct = candidate_direct;
          selected_second = candidate_second;
          selected_choke = candidate_choke;
        }
      }
    }
  }
  if (best != NULL && best->character_context != 0xf &&
      best->character_context != 0x68) {
    object->flags_e20 |= 0x100000;
    object->glow.glow_pending = best;
    object->glow.glow_pending_kind = 2;
    SetObjAsHeadTarget(object, best, 3, 1.0f, 0.0f, 0.0f);
    if (activate == 0 && !NetCharMatches((NetCharView *)object, 0x1b)) {
      return;
    }

    object->context_timer = 0.0f;
    object->force_target = best;
    object->context_duration = 0.3f;
    object->character_context = 0x1b;
    object->context_phase = 0;
    GameCam_Blend((GAMECAMERA_s *)GameCam, 0.5f, 0.0f, 1);
    object->flags_e20 &= ~0x380;
    if (selected_direct != 0) {
      object->flags_e20 |= 0x200;
    } else if (selected_choke != 0 || selected_second != 0) {
      object->flags_e20 |= 0x80;
      if (selected_second != 0) {
        object->flags_e20 |= 0x100;
      }
    }

    if ((object->flags_e20 & 0x400) == 0) {
      FaceOpponent((GameObject_s *)object, NULL);
      if ((object->flags_e20 & 0x200) != 0) {
        PlaySfx("ForceMindTrick", &object->collision_position);
      } else {
        u32 activation_flags;
        Player_ClearContext((GameObject_s *)best, 1);
        Player_ResetContexts((GameObject_s *)best);
        activation_flags = object->flags_e20;
        if ((activation_flags & 0x100) != 0) {
          best->context_animation = best->model->data->i150 != 0 ? 0x54 : 0x41;
          best->action_movement_state = 2;
        } else if ((activation_flags & 0x80) != 0) {
          PlaySfx("ForceChokeCrunch", &best->collision_position);
          best->context_animation = 0x53;
          best->action_movement_state = 3;
        } else {
          if (best->model->data->i0ac == 0 && best->model->data->i14 != 0) {
            best->context_animation = 5;
          } else {
            best->context_animation = 0x2b;
          }
          best->action_movement_state = 0;
          if ((object->flags_1fc & 0x80) &&
              Cheat_IsOn((CHEAT_s *)&g_unk00937060)) {
            best->action_movement_state = 4;
          }
        }
        best->force_target = object;
        best->character_context = 0x1c;
        FastWeaponIn((GameObject_s *)best, 0);
        FaceOpponent((GameObject_s *)best, NULL);
      }
    }
    PlaySfx("JForcePush", &object->collision_position);
    PlayGruntSfx((GameObject_s *)best);
  }
}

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

// STUB: LEGOBATMAN 0x004cab90
static void Unk_004cab90(MvAnim004cab90 *o) {
  if (GetAnimBlendMode() == 1) {
    return;
  }
  i16 b = o->s1302;
  if (b == -1 && o->req42 != o->cur40) {
    u32 rf = APIActionInfo[o->req42].flags;
    if (((rf & 7) != 0 || o->req42 == 1 || o->req42 == 0x19) &&
        (APIActionInfo[o->cur40].flags & 7) != 0 && (rf & 4) == 0) {
      i16 pend = o->s1300;
      if (pend != -1) {
        f32 t = o->f1218 - FRAMETIME;
        o->f1218 = t;
        if (t <= 0.0f) {
          o->s1300 = -1;
        } else {
          o->req42 = pend;
        }
      } else {
        o->f1218 = 0.1f;
        if (o->b39 == 0) {
          if ((o->cur40 == 3 &&
               (o->req42 == 0 || o->req42 == 4 || o->req42 == 1)) ||
              (o->cur40 == 0x17 &&
               (o->req42 == 0x40 || o->req42 == 0x3f || o->req42 == 0x19))) {
            o->req42 = o->cur40;
            o->s1300 = o->cur40;
          }
        }
      }
    } else {
      o->f1218 = 0.1f;
      o->s1300 = -1;
    }
  } else {
    o->f1218 = 0.1f;
    o->s1300 = -1;
  }
  if (o->s1300 == -1 && o->req42 != o->cur40) {
    i16 cur = o->cur40;
    u32 rf = APIActionInfo[o->req42].flags;
    if ((rf & 7) != 0 && (cur == 1 || cur == 0x19) && (rf & 4) == 0) {
      if (b != -1) {
        f32 t = o->f121c - FRAMETIME;
        o->f121c = t;
        if (t <= 0.0f) {
          o->f121c = -1.0f;
        } else {
          o->req42 = b;
        }
      } else {
        o->f1218 = 0.1f;
        if (o->b39 == 0 && (cur == 1 || cur == 0x19) &&
            (APIActionInfo[o->req42].flags & 3) != 0) {
          o->req42 = cur;
          o->s1302 = cur;
        }
      }
      return;
    }
  }
  o->s1302 = -1;
  o->f121c = 0.1f;
}

// Keeps the register-convention helper above alive until its callers are
// matched.
void Unk_UserOf_004cab90(MvAnim004cab90 *o) { Unk_004cab90(o); }

// FUNCTION: LEGOBATMAN 0x004cadf0
// from saga-pc legogame/move.cpp BobaRocket_Move
void BobaRocket_Move(MovePart *part, f32 elapsed) {
  nuvec_s delta;
  nuvec_s next;
  nuvec_s scale;
  GameObject_s *recipient = part->recipient;
  if ((part->active & 0x80) != 0) {
    i32 yaw;
    i32 pitch;
    f32 delta_x;
    NuVecSub(&delta, &part->guided_target, &part->position);
    delta_x = delta.x;
    yaw = NuAtan2D(delta_x, delta.z);
    NuVecRotateY(&delta, &delta, -yaw);
    pitch = -NuAtan2D(delta.y, delta.z);
    part->rotation_x = SeekRot(part->rotation_x, (u16)pitch, 8.0f);
    part->rotation_y = SeekRot(part->rotation_y, (u16)yaw, 8.0f);
    part->spin_rate = (i32)SeekValF((f32)part->spin_rate, 0.0f, 1.0f);
  } else {
    if (recipient != NULL) {
      f32 horizontal_squared;
      i32 yaw;
      i32 pitch;
      NuVecSub(&delta, &recipient->v80, &part->position);
      horizontal_squared = delta.x * delta.x + delta.z * delta.z;
      yaw = NuAtan2D(delta.x, delta.z);
      NuVecRotateY(&delta, &delta, -yaw);
      delta.y = (f32)((f64)recipient->v80.y + 0.5 - (f64)part->position.y);
      pitch = -NuAtan2D(delta.y, delta.z);
      part->rotation_x = SeekRot(part->rotation_x, (u16)pitch, 1.0f);
      part->rotation_y = SeekRot(part->rotation_y, (u16)yaw, 4.0f);
      if (horizontal_squared < rocket_lock_distance * rocket_lock_distance) {
        part->active |= 0x80;
        NuVecSub(&delta, &recipient->v80, &part->position);
        NuVecScale(&delta, &delta, 5.0f);
        NuVecAdd(&part->guided_target, &part->position, &delta);
        part->recipient = NULL;
        horizontal_squared += delta.y * delta.y;
        horizontal_squared = NuFsqrt(horizontal_squared);
        part->time_remaining = horizontal_squared / rocket_speed;
      }
    }
    part->spin_rate = 60000;
  }
  part->rotation_z += (i32)((f32)part->spin_rate * FRAMETIME);
  part->velocity.x = 0.0f;
  part->velocity.y = 0.0f;
  part->velocity.z = rocket_speed;
  NuVecRotateX(&part->velocity, &part->velocity, part->rotation_x);
  NuVecRotateY(&part->velocity, &part->velocity, part->rotation_y);
  next.x = part->velocity.x * elapsed + part->position.x;
  next.y =
      part->velocity.y * elapsed + part->position.y + part->gravity * elapsed;
  next.z = part->velocity.z * elapsed + part->position.z;
  NuMtxSetRotationX((numtx_s *)part, NuAngAdd(part->rotation_x, 0x4000));
  NuMtxRotateY((numtx_s *)part, part->rotation_y);
  NuMtxPreRotateY((numtx_s *)part, part->rotation_z);
  NuMtxTranslate((numtx_s *)part, &next);
  if (part->scale_time < (f64)0.2f) {
    scale.x = scale.y = scale.z = (f32)((f64)part->scale_time / (f64)0.2f);
    NuMtxPreScale((DrawMtx *)part, &scale);
  }
  if ((part->active & 0x80) != 0) {
    i32 count = ParticlesPerFrame(1.0f, FRAMETIME);
    delta.x = -part->velocity.x;
    delta.y = -part->velocity.y;
    delta.z = -part->velocity.z;
    AddGameDebrisMom((APIDEBRISSYS_s *)WORLD->p138, 5, &next, count, &delta);
  }
}

struct EXPLOSION {
  u8 pad0[8];
  GameObject_s *owner; // 0x08
  u8 pad0c[0x24 - 0xc];
  u32 flags; // 0x24
};
EXPLOSION *FUN_00415d00(nuvec_s *position, i32 flags, f32 radius);
// GLOBAL: LEGOBATMAN 0x0085158c
extern f32 g_unk0085158c;

// FUNCTION: LEGOBATMAN 0x004cb2e0
// from saga-pc legogame/move.cpp BobaRocket_Kill
void BobaRocket_Kill(MovePart *part) {
  EXPLOSION *explosion = FUN_00415d00(&part->position, 0x27, g_unk0085158c);
  GameObject_s *owner;
  if (explosion == 0 || g_unk00ad1178 == 0) {
    return;
  }
  owner = part->owner;
  if (owner != 0 && (owner == Player[0] || owner == Player[1]) &&
      (owner->flags1fc & 1) != 0 && (owner->flags1fc & 0x1000) != 0 &&
      (owner->b24c == 0 || owner->b24c == 1)) {
    explosion->flags |= 0x10000;
    explosion->owner = owner;
  }
}

struct BTObject_s;
f32 Bolt_ObjTargetPosYAdjust(BTObject_s *object);

// FUNCTION: LEGOBATMAN 0x004cb620
i32 FUN_004cb620(char *a, char *b) {
  if ((i32)WORLD->current_level == g_unk009ca868 &&
      *(u16 *)(a + 0x15b0) == g_unk00936490 &&
      (*(u32 *)(b + 0x140c) & 0x80000000) != 0) {
    *(u32 *)(a + 0x1108) = *(u32 *)(b + 0x190);
    *(u32 *)(a + 0x110c) = *(u32 *)(b + 0x194);
    *(u32 *)(a + 0x1110) = *(u32 *)(b + 0x198);
  } else {
    *(u32 *)(a + 0x1108) = *(u32 *)(b + 0x80);
    *(u32 *)(a + 0x110c) = *(u32 *)(b + 0x84);
    *(u32 *)(a + 0x1110) = *(u32 *)(b + 0x88);
  }
  if ((*(u32 *)(*(char **)(a + 0x54) + 4) & 0x2000) == 0 &&
      (*(u8 *)(a + 0x1f8) & 1) != 0) {
    *(f32 *)(a + 0x110c) =
        Bolt_ObjTargetPosYAdjust((BTObject_s *)b) + *(f32 *)(a + 0x110c);
  }
  *(u32 *)(a + 0x1114) = v000[0];
  *(u32 *)(a + 0x1118) = v000[1];
  *(u32 *)(a + 0x111c) = v000[2];
  *(u32 *)(a + 0x130c) |= 0x800;
  *(char **)(a + 0x1150) = VehicleArea ? 0 : b;
  return 1;
}
// FUNCTION: LEGOBATMAN 0x004cb750
i32 FUN_004cb750(Unk004cb750Obj *obj, Unk004cb750Src *src) {
  obj->pos[0] = src->pos[0];
  obj->pos[1] = src->pos[1];
  obj->pos[2] = src->pos[2];
  obj->dir[0] = v000[0];
  obj->dir[1] = v000[1];
  obj->dir[2] = v000[2];
  obj->flags |= 0x800;
  obj->area = VehicleArea ? 0 : src;
  return 1;
}

struct Unk004cb7e0Src {
  char pad0[0x30];
  nuvec_s mid_position;
  char pad3c[0x80 - 0x3c];
  nuvec_s dir;
};
struct Unk004cb7e0Obj {
  char pad0[0x1108];
  nuvec_s attack_target_position;
  nuvec_s attack_target_velocity;
  char pad1114[0x1150 - 0x1120];
  void *collision_target;
  char pad1154[0x130c - 0x1154];
  u32 flags;
};

// FUNCTION: LEGOBATMAN 0x004cb7e0
i32 FUN_004cb7e0(Unk004cb7e0Obj *object, Unk004cb7e0Src *target) {
  object->attack_target_position = target->mid_position;
  object->attack_target_velocity = target->dir;
  object->flags |= 0x800;
  object->collision_target = VehicleArea != 0 ? NULL : target;
  return 1;
}

struct MoveBolt {
  char pad0[0x10];
  f32 speed;    // 0x10
  f32 duration; // 0x14
  char pad18[0x58 - 0x18];
  u64 flags; // 0x58
};
struct MoveBoltSys {
  char pad0[0x14];
  void (*shoot_origin)(MoveObj *object, nuvec_s *origin); // 0x14
  i32 (*shoot_direction)(MoveObj *object, nuvec_s *direction,
                         MoveBolt *bolt); // 0x18
};
struct Unk415bc0Obj;
i32 PlayerItems_GetSlotValue(Unk415bc0Obj *obj, i32 fallback);
struct BTWorld_s;
struct BoltTypeKw_s;
BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);
u32 Techno_GetFlag25(void *t);
i32 FUN_00631c30(void *o);
GameObject_s *TargetGameObject(GameObject_s *object, nuvec_s *position,
                               nuvec_s *direction, f32 radius,
                               f32 range_squared, u32 model_mask,
                               i32 directional, i32 require_drawn, i32 bolt_id,
                               f32 min_range_squared, GameObject_s *only,
                               i32 any_side);
i32 FUN_0048a980(void *gizmo_sys, WORLDINFO_s *world, MoveObj *object,
                 nuvec_s *origin, nuvec_s *direction, f32 range,
                 f32 range_squared, i32 target_mode, i32 zero, i32 bolt_id);
void *FUN_005ddcd0(MoveObj *object, nuvec_s *origin, nuvec_s *direction,
                   f32 range, f32 range_squared, i32 target_mode, i32 zero,
                   i32 bolt_id, i32 zero2);
void *FUN_005f80c0(MoveObj *object, nuvec_s *origin, nuvec_s *direction,
                   f32 range, f32 range_squared, i32 target_mode, i32 bolt_id);
void NewBuzzFrames(u32 *pad, i32 frames, i32 unused);
void SetWeaponIn(GameObject_s *object);
void FUN_005f44e0(MoveObj *object, i32 mode);

#define MFO(T, off) (*(T *)((u8 *)object + (off)))
// Stand-in for 0x4c0be0 (lives in jumping_unk.cpp): gives FireCode its
// register convention (object esi, bolt edi).
static void FUN_004c0be0(MoveObj *object, u8 *bolt, i32 bolt_id, i32 flags) {
  if ((MFO(u32, 0x1f8) & 0x40000) != 0 && MFO(u8, 0x24c) != 0xff) {
    return;
  }
  if ((*(u32 *)(MFO(u8 *, 0x54) + 4) & 0x2000) != 0) {
    NewBuzzFrames(*(u32 **)MFO(u8 *, 0x112c), 1, 0);
  } else {
    NewBuzzFrames(*(u32 **)MFO(u8 *, 0x112c), 2, 0);
  }
  MFO(u8, 0x1328) = (u8)bolt_id;
  MFO(u8, 0x131a) = (u8)flags;
  MFO(u32, 0x140c) |= 0x8000;
  if (bolt != NULL) {
    MFO(u8, 0x1329) = bolt[0xfe];
  }
  if (*(u32 *)(*(u8 **)(MFO(u8 *, 0x54) + 0x24) + 0x148) & 0x4000) {
    SetWeaponIn((GameObject_s *)object);
  }
  FUN_005f44e0(object, 1);
}
#undef MFO
// GLOBAL: LEGOBATMAN 0x00962094
extern MoveBoltSys *BoltSys;
// GLOBAL: LEGOBATMAN 0x00960314
extern i32 BonusWinner;
// GLOBAL: LEGOBATMAN 0x00ac9cd8
extern f32 BoltOverridePlayerSpeed;
// GLOBAL: LEGOBATMAN 0x00ac9cdc
extern f32 BoltOverridePlayerDuration;
// GLOBAL: LEGOBATMAN 0x00961c18
extern i32 FireBoltCreatureMinikit;
// GLOBAL: LEGOBATMAN 0x00961c20
extern i32 FireBoltCreatureDefault;
// GLOBAL: LEGOBATMAN 0x00961c24
extern i32 FireBoltCreatureLarge;
// GLOBAL: LEGOBATMAN 0x00961c2c
extern i32 FireBoltCreatureSmall;
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;

// STUB: LEGOBATMAN 0x004cbb70
// from saga-pc legogame/move.cpp FireCode
static void FireCode(MoveObj *object, i32 pressed, i32 held, f32 fire_delay,
                     f32 delay_threshold) {
  MoveBolt *bolt;
  MoveObj *target;
  void *blowup;
  void *part;
  nuvec_s origin;
  nuvec_s direction;
  nuvec_s lateral;
  nuvec_s position;
  f32 range;
  f32 range_squared;
  f32 lead;
  f32 progress;
  i32 bolt_id;
  i32 target_mode;
  i32 angle;
  i32 animation;

  if (object->quick_shoot_timer > 0.0f) {
    object->quick_shoot_timer -= FRAMETIME;
  }
  if (BonusWinner != -1 || object->dead != 0) {
    return;
  }
  if ((i8)object->character_context != -1 && FUN_00631c30(object) == 0 &&
      object->character_context != 0x36 && object->character_context != 0x3a &&
      object->character_context != 0x4b) {
    return;
  }
  if (object->character_context == 0x36) {
    progress = 1.0f - object->context_timer / object->context_duration;
    if (progress > (f64)0.2f && progress < 0.666f) {
      return;
    }
  }
  if ((delay_threshold > 0.0f &&
       object->quick_shoot_timer >= delay_threshold) ||
      (pressed == 0 && (held == 0 || !(object->quick_shoot_timer <= 0.0f)))) {
    return;
  }
  if ((object->character_data->model_flags & 0x4000000) != 0) {
    bolt_id = PlayerItems_GetSlotValue((Unk415bc0Obj *)object,
                                       FireBoltCreatureMinikit);
  } else if ((object->character_data->model_flags & 0x2000) != 0) {
    bolt_id = PlayerItems_GetSlotValue(
        (Unk415bc0Obj *)object,
        (object->character_data->config->flags_148 & 0x200000) != 0
            ? FireBoltCreatureLarge
            : FireBoltCreatureSmall);
  } else {
    bolt_id = PlayerItems_GetSlotValue((Unk415bc0Obj *)object,
                                       FireBoltCreatureDefault);
  }
  bolt = (MoveBolt *)BoltType_FindByID(bolt_id, (BTWorld_s *)WORLD);
  target_mode = 1;
  if ((bolt->flags & 0x4000) != 0) {
    target_mode = 0;
  }
  if ((object->flags_1fc & 0x80) != 0 || Techno_GetFlag25(object) != 0) {
    BoltSys->shoot_direction(object, &direction, bolt);
    range =
        BoltOverridePlayerSpeed != 0.0f && BoltOverridePlayerDuration != 0.0f
            ? BoltOverridePlayerSpeed * BoltOverridePlayerDuration
            : bolt->speed * bolt->duration;
    animation = object->context_animation;
    object->context_animation = 2;
    range_squared = range * range;
    BoltSys->shoot_origin(object, &origin);
    if ((bolt->flags & 0x800) == 0) {
      target = (MoveObj *)TargetGameObject(
          (GameObject_s *)object, &origin, &direction, range, range_squared, 0,
          target_mode, 0, bolt_id, 0.0f, NULL, 0);
      if (target != NULL) {
        FUN_004cb620((char *)object, (char *)target);
        if (VehicleArea != 0 &&
            (target->character_data->model_flags & 0x2000) != 0) {
          angle = NuAtan2D(target->velocity_x, target->velocity_z) + 0x4000;
          NuVecRotateY(&lateral, &v001, angle);
          lead = MoveFabs(lateral.z * direction.z + lateral.x * direction.x) *
                 0.5 * bolt->duration;
          position.x = target->collision_position.x + target->velocity_x * lead;
          position.y = target->collision_position.y + target->velocity_y * lead;
          position.z = target->collision_position.z + target->velocity_z * lead;
          NuVecSub(&position, &position, &origin);
          NuVecNorm(&position, &position);
          NuVecScale(&position, &position, range);
          NuVecAdd(&object->attack_target_position, &origin, &position);
        }
      } else if ((bolt->flags & 0x1000000000ull) == 0) {
        if (FUN_0048a980(WORLD->gizmoSys2b0c, WORLD, object, &origin,
                         &direction, range, range_squared, target_mode, 0,
                         bolt_id) == 0) {
          blowup = FUN_005ddcd0(object, &origin, &direction, range,
                                range_squared, target_mode, 0, bolt_id, 0);
          if (blowup != NULL) {
            FUN_004cb750((Unk004cb750Obj *)object, (Unk004cb750Src *)blowup);
          } else {
            part = FUN_005f80c0(object, &origin, &direction, range,
                                range_squared, target_mode, bolt_id);
            if (part != NULL) {
              FUN_004cb7e0((Unk004cb7e0Obj *)object, (Unk004cb7e0Src *)part);
            } else if ((bolt->flags & 0x400) != 0) {
              object->attack_target_position.x =
                  direction.x * range + origin.x +
                  object->velocity_x * bolt->duration;
              object->attack_target_position.z =
                  direction.z * range + origin.z +
                  object->velocity_z * bolt->duration;
              object->attack_target_position.y =
                  object->movement_mode == 4
                      ? direction.y * range + origin.y +
                            object->velocity_y * bolt->duration
                      : origin.y;
              object->attack_target_velocity[0] = v000[0];
              object->attack_target_velocity[1] = v000[1];
              object->attack_target_velocity[2] = v000[2];
              object->flags_e20 |= 0x800;
            }
          }
        }
      }
    }
    object->context_animation = animation;
  } else if ((object->flags_e20 & 0x1000) != 0) {
    object->flags_e20 |= 0x800;
  }
  FUN_004c0be0(object, NULL, bolt_id, 3);
  object->quick_shoot_timer = fire_delay;
  object->bolt_fire_phase = object->bolt_fire_phase == 0;
}

// Keeps the register-convention FireCode alive until Move_VEHICLE/Move_CANNON
// are ported.
void MoveFireKeep(MoveObj *object, i32 pressed, i32 held, f32 fire_delay,
                  f32 delay_threshold) {
  FireCode(object, pressed, held, fire_delay, delay_threshold);
}

extern "C++" void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
// GLOBAL: LEGOBATMAN 0x00936518
extern i16 MoveAimCharacterId;

// FUNCTION: LEGOBATMAN 0x004cb3a0
u16 FUN_004cb3a0(MoveObj *object, nuvec_s *direction, MoveBolt *bolt) {
  nuvec_s aim;
  nuvec_s local_direction;
  numtx_s matrix;
  i32 angle;
  f32 progress;

  if (direction == NULL) {
    direction = &local_direction;
  }
  if (bolt != NULL && (bolt->flags & 0x800000000ull) != 0) {
    i32 locator = object->character_data->config->aim_locator;
    if (locator != -1 && object->model->points_of_interest[locator] != 0) {
      NuVecMtxRotate(&aim, &v001,
                     (numtx_s *)((char *)object + 0xb98 + locator * 0x40));
      if (direction != NULL) {
        direction->x = -aim.x;
        direction->y = -aim.y;
        direction->z = -aim.z;
      }
      return NuAtan2D(direction->x, direction->z);
    }
  }
  if (object->movement_mode == 4) {
    matrix = *(numtx_s *)((char *)object + 0xb8);
    NuMtxPreRotateY(&matrix, 0x8000);
    NuVecMtxRotate(direction, &v001, &matrix);
    return object->facing_angle;
  }
  if ((object->character_data->model_flags & 0x2000) == 0 &&
      (object->character_data->config->flags_13c & 0x80) == 0 &&
      (CInfo[(i8)object->character_context].flags & 0x10000000000ull) == 0) {
    if (object->parent_mode == 2 &&
        object->character_id == MoveAimCharacterId) {
      angle = (u16)(*(u16 *)((char *)object->parent_object + 0x246) +
                    object->facing_angle);
    } else {
      angle = object->move_angle;
    }
  } else {
    angle = object->facing_angle;
    if ((object->character_data->config->flags_148 & 0x400000) != 0) {
      angle += 0x8000;
    }
    switch (object->character_context) {
    case 0x2a:
      progress = 1.0f - object->context_timer / object->context_duration;
      if (progress >= 0.25f) {
        angle += 0x8000;
      }
      break;
    case 0x4b:
      if (object->context_phase == 2) {
        progress = 1.0f - object->context_hover_target_y;
        if (progress >= 0.25f) {
          angle += 0x8000;
        }
      }
      break;
    }
  }
  if (direction != NULL) {
    direction->x = NuSinApprox((u16)angle);
    direction->y = 0.0f;
    direction->z = NuSinApprox((u16)angle + 0x4000);
  }
  return angle;
}

// FUNCTION: LEGOBATMAN 0x004cb870
static i32 FUN_004cb870(char *obj, char *other, i32 a, i32 b) {
  u32 v =
      (*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x148) >> 2) & 1;
  if (other != 0 && *(u16 *)(other + 0xc8) == 0x56) {
    v = 1;
  }
  if (b == 0 && obj[0x24d] == 0 && *(i32 *)(obj + 0x1164) != 2) {
    if (obj[0x9db] != 0 || a == 0 || v != 0) {
      return 0;
    }
  }
  char c = obj[0x9db];
  if (c != 0x25 &&
      (c != 0 || (*(u8 *)(obj + 0x9e0) <= 1 && *(u8 *)(obj + 0x9df) == c))) {
    return 1;
  }
  return 0;
}

// Keeps the register-convention FUN_004cb870 alive until
// FUN_004d9330/FUN_004d9430 are ported.
i32 MoveUnk4cb870Keep(char *obj, char *other, i32 a, i32 b) {
  return FUN_004cb870(obj, other, a, b);
}

extern const f64 g_unk00851048;
extern const f32 g_unk008510d4;
extern const f64 g_unk00851338;
extern const f32 g_unk0085425c;

struct MoveUnk4cc880Obj {
  void Update();
};

// FUNCTION: LEGOBATMAN 0x004cc880
// saga-pc JumpAnimCode
void MoveUnk4cc880Obj::Update() {
  MoveObj *object = (MoveObj *)this;
  i32 landing = (object->context_variant_flags >> 15) & 1;
  if (landing) {
    i32 animation = -1;
    if (object->action_movement_state == 8 && object->model->data->i2d8 != 0) {
      animation = 0xb6;
    } else if (object->model->data->i14 != 0) {
      animation = 5;
    }
    if (animation != -1) {
      object->requested_animation = animation;
      return;
    }
  }
  object->requested_animation = object->context_animation;
  if (landing || object->context_animation == 0x49) {
    return;
  }
  if (object->action_movement_state != 0 &&
      object->action_movement_state != 1 &&
      object->action_movement_state != 6 &&
      object->action_movement_state != 7 &&
      object->action_movement_state != 9) {
    return;
  }
  if (object->blending == 0 &&
      object->animation_index == (u16)object->context_animation &&
      (object->anim_flags & 1) != 0) {
    if (JumpAnimHoldTime > 0.0f) {
      f32 old = object->airborne_input_timer;
      object->airborne_input_timer = FRAMETIME + old;
    } else {
      object->context_variant_flags |= 0x8000;
    }
  } else {
    object->airborne_input_timer = 0.0f;
  }
  if (JumpAnimHoldTime > 0.0f &&
      object->airborne_input_timer >= JumpAnimHoldTime &&
      (object->nearby_floor_distance == 2000000.0 ||
       object->nearby_floor_distance > 0.35f)) {
    object->context_variant_flags |= 0x8000;
  }
}

// FUNCTION: LEGOBATMAN 0x004cc9f0
// saga-pc SetDefaultCharacterAnim
void MoveUnk4cc9f0Obj::Update() {
  MoveObj *object = (MoveObj *)this;
  object->requested_animation = 5;
  if (object->character_context == 0x2b) {
    return;
  }
  if (object->ground_flags != 0 || object->ground_contact_grace_timer > 0.0f ||
      object->model->data->i14 == 0 ||
      (object->fall_animation_timer < (f64)0.2f &&
       object->nearby_floor_distance != 2000000.0 &&
       object->nearby_floor_distance < 0.25f && object->velocity_y < 0.0f)) {
    if (!(object->character_data->config->hover_height > 0.0f) ||
        object->ground_flags != 0 || object->model->data->i14 == 0) {
      object->requested_animation = object->default_idle;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004ccad0
// saga-pc UpdateFallAnimationTimer
static void UpdateFallAnimationTimer(MoveObj *object) {
  i16 animation = object->requested_animation;
  if (animation == 5 ||
      ((object->character_data->model_flags & 0x20) != 0 &&
       (animation == 0x28 || animation == 0x4b || animation == 0x4c))) {
    object->fall_animation_timer += FRAMETIME;
  } else {
    object->fall_animation_timer = 0.0f;
  }
}

// Keeps UpdateFallAnimationTimer alive and static until its caller is in this
// file.
void Unk_InlineUser_004ccad0(MoveObj *a, MoveObj *b) {
  UpdateFallAnimationTimer(a);
  UpdateFallAnimationTimer(b);
}

void FUN_005cfe60(MoveObj *obj, i32 v);

// FUNCTION: LEGOBATMAN 0x004ccb30
// BeastStartFallCode (saga-pc move.cpp); register-convention static (object in
// esi).
static void BeastStartFallCode(MoveObj *object) {
  if (object->character_context == 0xff && object->jump_variant_state == 0 &&
      object->ground_flags != 0 && object->previous_ground_flags == 0 &&
      object->f127c <= 0.0f) {
    if ((object->fall_animation_timer >= 0.2f ||
         (object->flags_e24 & 0x2000) != 0) &&
        ((object->flags_e24 & 0x2000) != 0 ||
         object->pad->input_magnitude == 0.0f ||
         ((object->flags_1fc & 0x80) == 0 && object->model->data->i164 != 0))) {
      FUN_005cfe60(object, -1);
    }
  }
  if (object->ground_flags != 0) {
    object->flags_e24 &= ~0x2000;
  }
}

float NuRandFloat(void);
i32 ObjLandReady(char *obj);
// GLOBAL: LEGOBATMAN 0x00851018
extern f64 g_unk00851018;
// GLOBAL: LEGOBATMAN 0x00851088
extern f64 g_unk00851088;
// GLOBAL: LEGOBATMAN 0x00942e94
extern f32 g_unk00942e94;
// GLOBAL: LEGOBATMAN 0x00936400
extern i16 g_unk00936400;
// GLOBAL: LEGOBATMAN 0x009c5fd4
extern f32 g_unk009c5fd4;
// GLOBAL: LEGOBATMAN 0x009c5fd8
extern f32 g_unk009c5fd8;
// GLOBAL: LEGOBATMAN 0x009c5fdc
extern f32 g_unk009c5fdc;
// GLOBAL: LEGOBATMAN 0x009c6000
extern i32 g_unk009c6000;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 g_unk00a95fe0;

// FUNCTION: LEGOBATMAN 0x004ccc30
static void FUN_004ccc30(char *o) {
  i32 a = 0;
  i32 b = 0;
  if (*(i32 *)(*(char **)(*(char **)(o + 0x50) + 0xc) + 0x684) != 0 &&
      *(char *)(o + 0x24c) == -1 && (*(u32 *)(o + 0x1f8) & 0x10000) == 0) {
    if (*(i16 *)(o + 0x15b0) == g_unk00936400)
      a = 1;
    else if (*(char *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x22b) == '\n')
      a = 1;
    if (WORLD->area != 0 &&
        (*(u32 *)((char *)WORLD->area + 0x7c) & 0x8000) != 0) {
      if ((*(u32 *)(o + 0x1f8) & 5) == 0)
        a = 0;
    } else if (*(u32 *)(o + 0x1f8) & 1) {
      a = 0;
    }
    if (a && g_unk009c6000 != 0 && WORLD->p2ad8[*(i16 *)(o + 0x15b6)] != 0) {
      nuvec_s d;
      d.x = g_unk009c5fd4 - *(f32 *)(o + 0x80);
      if (d.x < *(f32 *)(o + 0x234)) {
        d.z = g_unk009c5fdc - *(f32 *)(o + 0x88);
        if (d.z < *(f32 *)(o + 0x234)) {
          d.y = g_unk009c5fd8 - *(f32 *)(o + 0x84);
          if (d.y < *(f32 *)(o + 0x238) && d.y > *(f32 *)(o + 0x23c)) {
            f32 dist = d.x * d.x + d.z * d.z;
            if (dist < *(f32 *)(o + 0x234) * *(f32 *)(o + 0x234))
              b = 1;
          }
        }
      }
    }
  }
  if (*(char *)(o + 0x9db) == 'y') {
    if (a) {
      if (b) {
        *(f32 *)(o + 0x98c) = *(f32 *)(o + 0x998);
        return;
      }
      *(f32 *)(o + 0x98c) -= g_unk00a95fe0;
      if (!(*(f32 *)(o + 0x98c) < 0.0f))
        return;
    }
    *(char *)(o + 0x9db) = -1;
  } else if (a && ObjLandReady(o) != 0) {
    if ((CInfo[*(char *)(o + 0x9db)].flags & 0x8000) == 0 &&
        (CInfo[*(char *)(o + 0x9db)].flags & 0x40000000000ULL) == 0 && b) {
      *(i16 *)(o + 0x9d0) = 0x1a1;
      *(char *)(o + 0x9db) = 0x79;
      f32 r = (f32)(((f64)NuRandFloat() * g_unk00851018 + g_unk00851088) *
                    g_unk00942e94);
      *(f32 *)(o + 0x998) = r;
      *(f32 *)(o + 0x98c) = r;
    }
  }
}

void KeepWeaponOut(GameObject_s *object);
// Keeps FUN_004ccc30 alive and static until its caller (0x4dabe0) is in this
// file.
void Unk_InlineUser_004ccc30(char *o) {
  KeepWeaponOut((GameObject_s *)o);
  FUN_004ccc30(o);
}

void MoveBeastStartFallKeep(MoveObj *object) { BeastStartFallCode(object); }
