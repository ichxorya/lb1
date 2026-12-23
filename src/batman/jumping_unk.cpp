// batman/jumping_unk.cpp: placed by tools/new.py; file name unproven.

#include "../gameapi/anim_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "batman_types.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <stdlib.h>

static i16 NuASin(f32 sin);

struct nupad_s;
struct GameObject_s;
extern i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);
// JOBJ-BEGIN
struct JPad;
struct JModelData;
struct JModel;
struct JGameChar;
struct JCharData;
struct JSock;
struct JSockSys;
struct JWorld;
struct JNearest;
struct JBolt;
struct JForce;
struct JObj;
struct JPad {
  u32 pad0[10];
  f32 input_magnitude; // 0x28
  u32 pad2c[4];
  f32 waggle_magnitude; // 0x3c
};
struct JModelData {
  u32 pad0[26];
  void *anim68; // 0x68
  void *anim6c; // 0x6c
  void *anim70; // 0x70
  u32 pad74[36];
  void *anim104; // 0x104
  u32 pad108[7];
  void *anim124; // 0x124
};
struct JModel {
  u32 pad0[3];
  JModelData *model_data_b; // 0xc
  u32 pad10[1];
  void *poi[0x40]; // 0x14
};
struct JGameChar {
  u32 pad0[41];
  f32 idle_speed;   // 0xa4
  f32 tiptoe_speed; // 0xa8
  f32 walk_speed;   // 0xac
  f32 run_speed;    // 0xb0
  u32 padb4[2];
  f32 unknown_bc;    // 0xbc
  f32 jump_speed;    // 0xc0
  f32 jump_duration; // 0xc4
  u32 padc8[1];
  f32 second_jump_speed; // 0xcc
  u32 padd0[27];
  u32 flags_13c; // 0x13c
  u32 pad140[1];
  u32 flags_144; // 0x144
  u32 flags_148; // 0x148
  u32 flags_14c; // 0x14c
  u32 pad150[42];
  i8 streak_joints[0x20][2]; // 0x1f8
};
struct JCharData {
  u32 pad0[1];
  u32 model_flags; // 0x4
  u32 pad8[7];
  JGameChar *game_character; // 0x24
  u32 pad28[2];
  f32 collision_radius; // 0x30
  u32 pad34[2];
  f32 model_scale; // 0x3c
};
struct JSock {
  u32 pad0[26];
  u16 flags; // 0x68
  u8 pad6a;
  u8 pad6b;
  u32 pad6c[2];
  f32 mid_force_inner_radius; // 0x74
  f32 mid_force_outer_radius; // 0x78
  f32 vertical_scale;         // 0x7c
  u32 pad80[65];
};
struct JSockSys {
  JSock *socks; // 0x0
};
struct JWorld {
  u32 pad0[2675];
  JSockSys *sock_sys; // 0x29cc
};
struct JNearest {
  JObj *owner; // 0x0
};
struct JBolt {
  u32 pad0[1];
  void *owner; // 0x4
  u32 pad8[32];
  nuvec_s position; // 0x88
  u32 pad94[6];
  nuvec_s direction; // 0xac
};
struct JForce {
  u32 pad0[4];
  nuvec_s file_position; // 0x10
  u32 pad1c[21];
  f32 horizontal_range; // 0x70
};
struct JObj {
  u32 pad0[20];
  JModel *character_model;   // 0x50
  JCharData *character_data; // 0x54
  u16 movement_facing_angle; // 0x58
  u16 facing_angle;          // 0x5a
  nuvec_s position;          // 0x5c
  f32 velocity_x;            // 0x68
  f32 velocity_y;            // 0x6c
  f32 velocity_z;            // 0x70
  u32 pad74[3];
  nuvec_s collision_position; // 0x80
  u32 pad8c[60];
  f32 unknown_17c; // 0x17c
  u32 pad180[2];
  f32 collision_max_y; // 0x188
  u32 pad18c[20];
  f32 unknown_1dc; // 0x1dc
  f32 unknown_1e0; // 0x1e0
  u32 pad1e4[5];
  u32 flags_1f8; // 0x1f8
  u32 flags_1fc; // 0x1fc
  u32 pad200[7];
  f32 unknown_21c; // 0x21c
  u32 pad220[9];
  u8 pad244;
  u8 pad245;
  u16 movement_angle; // 0x246
  u32 pad248[1];
  u8 player_index; // 0x24c
  u8 b24d;         // 0x24d
  u8 pad24e;
  u8 pad24f;
  u32 pad250[1];
  u8 pad254;
  u8 pad255;
  u8 pad256;
  u8 dead;               // 0x257
  u8 origin_joint_ready; // 0x258
  u8 pad259;
  u8 pad25a;
  u8 pad25b;
  u32 pad25c[66];
  JNearest *nearest_opponent;  // 0x364
  f32 nearest_opponent_metric; // 0x368
  u32 pad36c[2];
  JNearest *ai_opponent; // 0x374
  u32 pad378[318];
  u8 pad870;
  i8 sock_index; // 0x871
  u8 pad872;
  u8 pad873;
  u32 pad874[1];
  nuvec_s sock_midpoint; // 0x878
  u32 pad884[4];
  u16 sock_pitch;   // 0x894
  u16 sock_heading; // 0x896
  u8 pad898;
  u8 pad899;
  u8 candidate_count; // 0x89a
  u8 pad89b;
  u32 pad89c[3];
  f32 unknown_8a8; // 0x8a8
  u32 pad8ac[1];
  f32 unknown_8b0; // 0x8b0
  u32 pad8b4[1];
  f32 unknown_8b8; // 0x8b8
  u32 pad8bc[39];
  nuvec_s ai_update_position; // 0x958
  u32 pad964[5];
  f32 f978; // 0x978
  u32 pad97c[3];
  f32 f988;          // 0x988
  f32 context_timer; // 0x98c
  u32 pad990[2];
  f32 context_duration; // 0x998
  u32 pad99c[3];
  JObj *force_target; // 0x9a8
  u32 blowup_target;  // 0x9ac
  u32 b9b0;           // 0x9b0
  u32 pad9b4[5];
  u8 pad9c8;
  u8 pad9c9;
  u16 start_angle; // 0x9ca
  u16 w9cc;        // 0x9cc
  u16 pad9ce;
  i16 context_animation; // 0x9d0
  u8 pad9d2;
  u8 pad9d3;
  u8 pad9d4;
  u8 turn_direction; // 0x9d5
  u8 pad9d6;
  u8 landing_followup; // 0x9d7
  u8 combo_stage;      // 0x9d8
  u8 context_phase;    // 0x9d9
  u8 pad9da;
  u8 character_context; // 0x9db
  u8 pad9dc;
  u8 b9dd; // 0x9dd
  u8 pad9de;
  u8 b9df; // 0x9df
  u8 b9e0; // 0x9e0
  u8 pad9e1;
  u8 pad9e2;
  u8 pad9e3;
  u32 context_flags; // 0x9e4
  u32 pad9e8[96];
  u32 glow_pending; // 0xb68
  u32 padb6c[3];
  f32 glow_radius; // 0xb78
  u32 padb7c[1];
  u8 padb80;
  u8 padb81;
  u8 padb82;
  u8 glow_pending_kind; // 0xb83
  u32 padb84[325];
  u8 vehicle_orientation[0x40]; // 0x1098
  f32 current_speed_mul;        // 0x10d8
  f32 current_speed_bias;       // 0x10dc
  u32 pad10e0[19];
  JPad *pad; // 0x112c
  u32 pad1130[2];
  void *incoming_part; // 0x1138
  void *blocked_part;  // 0x113c
  u32 pad1140[1];
  struct JHeld *held; // 0x1144
  u32 pad1148[4];
  JObj *takeover_source; // 0x1158
  u32 pad115c[16];
  JObj *block_attacker;   // 0x119c
  JObj *incoming_melee;   // 0x11a0
  JObj *incoming_special; // 0x11a4
  JBolt *incoming_bolt;   // 0x11a8
  void *blocked_bolt;     // 0x11ac
  u32 pad11b0[2];
  u32 p11b8; // 0x11b8
  u32 pad11bc[3];
  f32 f11c8; // 0x11c8
  u32 pad11cc[6];
  f32 f11e4; // 0x11e4
  u32 pad11e8[28];
  f32 thrust_effect_scale; // 0x1258
  u32 pad125c[39];
  u16 current_input_angle; // 0x12f8
  u8 pad12fa;
  u8 pad12fb;
  u8 pad12fc;
  u8 pad12fd;
  u16 alternate_animation; // 0x12fe
  u32 pad1300[1];
  u16 pad1304;
  i16 lean_angle_1306; // 0x1306
  u32 pad1308[1];
  u32 flags_130c;          // 0x130c
  u32 flags_1310;          // 0x1310
  u8 effect_noise[4];      // 0x1314
  u8 blocked_attack_stage; // 0x1318
  u8 block_latch;          // 0x1319
  u8 b131a;                // 0x131a
  u8 pad131b;
  u8 b131c; // 0x131c
  u8 pad131d;
  u8 pad131e;
  u8 pad131f;
  u32 pad1320[1];
  u8 pad1324;
  u8 in_narrow_socket; // 0x1325
  u8 pad1326;
  u8 pad1327;
  u8 b1328; // 0x1328
  u8 b1329; // 0x1329
  u8 pad132a;
  u8 pad132b;
  u32 pad132c[56];
  u32 flags_140c; // 0x140c
  u32 pad1410[1];
  u32 flags_1414; // 0x1414
  u32 pad1418[2];
  u8 use_action; // 0x1420
  u8 pad1421;
  u8 pad1422;
  u8 pad1423;
  u32 pad1424[7];
  nuvec_s target_velocity; // 0x1440
  u32 pad144c[68];
  f32 hover_height_override; // 0x155c
  u32 pad1560[15];
  u16 w159c; // 0x159c
  u8 pad159e;
  u8 pad159f;
  u32 pad15a0[4];
  i16 id; // 0x15b0
  u8 pad15b2;
  u8 pad15b3;
  u32 pad15b4[3];
  u8 unknown_15c0; // 0x15c0
  u8 pad15c1;
  u8 movement_mode; // 0x15c2
  u8 pad15c3;
  u32 pad15c4[17];
  nuvec_s launch_origin; // 0x1608
  u32 pad1614[11];
  u16 jump_anim; // 0x1640
  u32 pad1642[1];
};
// JOBJ-END

// FUNCTION: LEGOBATMAN 0x004b7cf0
i16 Jumping_AcosFromSin(f32 s) { return 0x4000 - NuASin(s); }

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004b7f00
static f32 NuVecMagInline(f32 *v);
// FUNCTION: LEGOBATMAN 0x004b7f40
static void NuMtxSetRotationXInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x004b8000
static void NuMtxRotateXInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004b8100
static void NuMtxRotateYInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x004b8200
static void NuMtxRotateZInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004b7b00
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x004b7b20
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x004b7b60
static i16 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x004b7d20
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004b7de0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004b7e00
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x004b7e20
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x004b7e50
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x004b7e80
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x004b7eb0
static void NuVec4NormInline(f32 *out, f32 *v);
// FUNCTION: LEGOBATMAN 0x004b7ed0
static f32 NuVecDotInline(f32 *a, f32 *b);

i16 DefinedLocators_FindIX(char *name);

struct Unk4b8340Vec {
  f32 x, y, z;
  f32 Dot(Unk4b8340Vec *o);
  void Scale(Unk4b8340Vec *out, f32 s);
};

// FUNCTION: LEGOBATMAN 0x004b8300
void Unk4b8340Vec::Scale(Unk4b8340Vec *out, f32 s) {
  __declspec(align(16)) Unk4b8340Vec unused;
  unused.x = 0.0f;
  out->x = x * s;
  out->y = y * s;
  out->z = z * s;
}

// FUNCTION: LEGOBATMAN 0x004b8340
f32 Unk4b8340Vec::Dot(Unk4b8340Vec *o) {
  return o->y * y + o->x * x + o->z * z;
}
struct ThisRet {
  void *Self();
};
// FUNCTION: LEGOBATMAN 0x004b8370
void *ThisRet::Self() { return this; }

// FUNCTION: LEGOBATMAN 0x004b8380
Unk4b8340Vec *FUN_004b8380(Unk4b8340Vec *out, f32 s, Unk4b8340Vec *v) {
  __declspec(align(16)) Unk4b8340Vec unused;
  unused.x = 0.0f;
  out->x = v->x * s;
  out->y = v->y * s;
  out->z = v->z * s;
  return out;
}

// FUNCTION: LEGOBATMAN 0x004b83c0
f32 InverseLerpFactor(f32 a, f32 b, f32 c) {
  if (b != c) {
    return (a - b) / (c - b);
  }
  if (c > 0.0f) {
    return a / c;
  }
  return 1.0f;
}

struct JumpLinkView {
  char pad0[0x1160];
  i32 f1160;
  i32 f1164;
  i32 f1168;
  i32 f116c;
};

struct TurnView;
extern TurnView *Player[];
extern f32 g_9cb05c;
struct AvgView {
  char pad0[0x1fc];
  u8 b1fc;
  char pad1fd[0x10d8 - 0x1fd];
  f32 f10d8;
};

struct JumpScaleInner {
  char pad0[0xa8];
  f32 fa8;
  f32 fac;
  f32 fb0;
};
struct JumpScaleMid {
  char pad0[0x24];
  JumpScaleInner *f24;
};
struct JumpScaleAux {
  char pad0[0x28];
  f32 f28;
};
struct JumpScalePlayer {
  char pad0[0x54];
  JumpScaleMid *f54;
  char pad58[0x112c - 0x58];
  JumpScaleAux *f112c;
};

struct Unk4b8690Inner {
  char pad0[0x11c];
  f32 f11c;
};
struct Unk4b8690Mid {
  char pad0[0x24];
  Unk4b8690Inner *f24;
};
struct Unk4b8690Obj {
  char pad0[0x54];
  Unk4b8690Mid *f54;
  char pad58[0x98c - 0x58];
  f32 f98c;
  char pad990[0x998 - 0x990];
  f32 f998;
  char pad99c[0x9db - 0x99c];
  u8 b9db;
};

struct Unk4b8420Inner {
  char pad0[0x28];
  f32 f28;
};
struct Unk4b8420Mid {
  char pad0[0xc4];
  f32 fc4;
};
struct Unk4b8420Mid2 {
  char pad0[0x24];
  Unk4b8420Mid *f24;
};
struct Unk4b8420Obj {
  char pad0[0x54];
  Unk4b8420Mid2 *f54;
  u16 s58;
  u16 s5a;
  f32 f5c;
  char pad60[4];
  f32 f64;
  f32 f68;
  char pad6c[4];
  f32 f70;
  char pad74[0x17c - 0x74];
  f32 f17c;
  char pad180[0x1e0 - 0x180];
  f32 f1e0;
  char pad1e4[0x1fc - 0x1e4];
  u32 f1fc;
  char pad200[0x21c - 0x200];
  f32 f21c;
  char pad220[0x24d - 0x220];
  u8 b24d;
  char pad24e[0x8a8 - 0x24e];
  f32 f8a8;
  char pad8ac[4];
  f32 f8b0;
  char pad8b4[4];
  f32 f8b8;
  char pad8bc[0x98c - 0x8bc];
  f32 f98c;
  char pad990[0x9db - 0x990];
  u8 b9db;
  char pad9dc[0x112c - 0x9dc];
  Unk4b8420Inner *f112c;
  char pad1130[0x15c0 - 0x1130];
  u8 b15c0;
};
extern int VehicleArea;
extern nuvec_s v001;
extern i32 HIGHGAMEOBJECT;
extern "C" void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);
extern "C" void NuVecSub(f32 *out, f32 *a, f32 *b);
extern "C" void NuVecInvMtxRotate(nuvec_s *out, nuvec_s *v, void *m);
extern "C" void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, void *m);
extern "C" nuvec_s *NuSpecialGetDrawPos(void *special);
void SetHeadTarget(GameObject_s *object, nuvec_s *target, i8 flag, f32 a, f32 b,
                   f32 c);
void SetWeaponIn(GameObject_s *object);
void FUN_005f44e0(JObj *object, i32 mode);
JObj *FUN_004bfee0(JObj *object, f32 range, f32 extra_radius,
                   i32 allow_untargeted, i32 mode, i32 player_filter);
JObj *FUN_00401ed8(JObj *object, f32 range, i32 arc);
u32 FUN_005dd240(JObj *object, f32 range, f32 a, f32 b, i32 mode, i32 c, i32 d,
                 i32 e, i32 f, i32 g, i32 h);
u16 GamePad_InputAngle(GameObject_s *object, void *pad);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
i32 RotDiff(u16 current, u16 target);
// GLOBAL: LEGOBATMAN 0x00965618
extern i32 g_unk00965618;
// GLOBAL: LEGOBATMAN 0x00aca8f8
extern i32 g_unk00aca8f8;
// GLOBAL: LEGOBATMAN 0x009cb070
extern f32 g_unk009cb070;
// GLOBAL: LEGOBATMAN 0x00ac7384
extern f32 g_unk00ac7384;
// GLOBAL: LEGOBATMAN 0x009cb060
extern f32 g_unk009cb060;
extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

// FUNCTION: LEGOBATMAN 0x004b8420
static i32 FUN_004b8420(JObj *object) {
  nuvec_s direction;
  f32 delta;
  f32 threshold;
  f32 delta_x;
  f32 delta_z;
  if (VehicleArea != 0 || (object->flags_1fc & 0x80) == 0 ||
      object->character_context == 0x33) {
    return 0;
  }
  if (object->character_context == 0 &&
      object->context_timer <
          object->character_data->game_character->jump_duration * 0.5) {
    return 0;
  }
  if (!(object->pad->input_magnitude > 0.0f) && object->velocity_x == 0.0f &&
      object->velocity_z == 0.0f) {
    return 0;
  }
  if ((object->b24d & 2) != 0 || object->unknown_15c0 == 0) {
    return 0;
  }
  if (!(object->unknown_8b8 > NuSinApprox(0x8000)) ||
      !(object->unknown_8b8 < NuSinApprox(0x6000))) {
    return 0;
  }
  delta = object->unknown_17c - object->unknown_21c;
  threshold = object->unknown_1e0 / (f64)0.21f;
  if (!(delta > threshold * (f64)0.035f)) {
    return 0;
  }
  if (object->pad->input_magnitude > 0.0f) {
    NuVecRotateY(&direction, &v001, object->facing_angle);
  } else {
    direction.x = object->velocity_x;
    direction.y = 0.0f;
    direction.z = object->velocity_z;
    NuVecNorm(&direction, &direction);
  }
  delta_x = object->unknown_8b0 - object->position.z;
  delta_z = object->unknown_8a8 - object->position.x;
  return delta_x * direction.z + delta_z * direction.x > 0.0;
}

// Fall-animation action ids; values from saga-pc
// legoapi/characters/core/character.h. No shared character header yet.
#define ACTION_FALL 5
#define ACTION_FALL2 40
#define ACTION_FALL3 75
#define ACTION_FALL4 76
#define ACTION_EXTRA_FALL 116

// FUNCTION: LEGOBATMAN 0x004b8610
i32 FUN_004b8610(JObj *object) {
  if (object->character_context == 0x42) {
    return 1;
  }
  if (object->character_context == 0x1c) {
    JObj *holder = object->force_target;
    if (holder != NULL && (holder->flags_130c & 0x100) != 0) {
      return 1;
    }
  }
  return object->character_context == 0x71;
}

// FUNCTION: LEGOBATMAN 0x004b8660
static i32 IsAFallAnim(i32 animation) {
  if (animation == ACTION_FALL) {
    return 1;
  }
  if (animation == ACTION_FALL2) {
    return 1;
  }
  if (animation == ACTION_FALL3) {
    return 1;
  }
  if (animation == ACTION_FALL4) {
    return 1;
  }
  return animation == ACTION_EXTRA_FALL;
}

// Keeps IsAFallAnim alive, emitted out-of-line with the original's convention
// (animation->eax), until its real callers are matched.
void Unk_InlineUser_004b8660(i32 animation) { IsAFallAnim(animation); }

// FUNCTION: LEGOBATMAN 0x004b8690
f32 FUN_004b8690(Unk4b8690Obj *o) {
  if (o->b9db == 0x2a) {
    f32 v;
    Unk4b8690Inner *in = o->f54->f24;
    if (*(u32 *)((char *)in + 0x14c) & 0x8000) {
      v = NuSinApprox(0x4000 - (i32)((1.0f - o->f98c / o->f998) * -16384.0));
    } else {
      f32 t = 1.0f - o->f98c / o->f998;
      f32 s = NuSinApprox(0x4000 - (i32)(t * -65536.0));
      f32 w = 1.0f - s;
      v = w * 0.5;
    }
    return in->f11c * v * 0.5;
  }
  if (o->b9db == 0x36) {
    f32 t = 1.0f - o->f98c / o->f998;
    f32 s = NuSinApprox(0x4000 - (i32)(t * -65536.0));
    f32 w = 1.0f - s;
    f32 w2 = w * 0.5;
    return w2 * o->f54->f24->f11c;
  }
  return 0.0f;
}

struct Unk4c3920World {
  char pad0[0x12c];
  char *p12c;
  u8 *p130;
  char pad134[0x138 - 0x134];
  void *p138;
};
// GLOBAL: LEGOBATMAN 0x00960894
extern Unk4c3920World *WORLD;
// GLOBAL: LEGOBATMAN 0x00aca584
extern i32 g_aca584;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern JObj *g_ab3960;
// GLOBAL: LEGOBATMAN 0x00ab3964
extern JObj *g_ab3964;
// GLOBAL: LEGOBATMAN 0x00ab3980
extern JObj *g_ab3980;
// GLOBAL: LEGOBATMAN 0x00ab3984
extern JObj *g_ab3984;
// GLOBAL: LEGOBATMAN 0x009cb0c0
extern i32 g_9cb0c0;
extern "C" f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

static __inline f32 Unk4b8940Short(f32 a, f32 b) {
  f32 low = a - b;
  if (low < b) {
    return b - low;
  }
  return 0.0f;
}

// STUB: LEGOBATMAN 0x004b8940
f32 FUN_004b8940(JObj *o, f32 *out) {
  f32 v;
  if (o->hover_height_override != 1000000000.0) {
    v = o->hover_height_override;
  } else {
    if (((LEVELDATA_s *)WORLD->p12c)->hover_height != 0.0f) {
      v = ((LEVELDATA_s *)WORLD->p12c)->hover_height;
    } else {
      v = o->character_data->game_character->unknown_bc;
    }
  }
  if (g_aca584 != 0 && !(g_ab3980 != 0 && (g_ab3980->flags_130c & 0x20)) &&
      !(g_ab3984 != 0 && (g_ab3984->flags_130c & 0x20))) {
    f32 t = (g_ab3960->unknown_1e0 + g_ab3964->unknown_1e0) * (f32)0.6f;
    f32 r = g_ab3960->unknown_1dc + g_ab3964->unknown_1dc;
    f32 hi = r * 3.0;
    r = r * r;
    hi = hi * hi;
    f32 d = NuVecXZDistSqr(&g_ab3960->position, &g_ab3964->position, 0);
    f32 f;
    if (d < r) {
      f = 1.0f;
    } else if (d < hi) {
      f = 1.0f - (d - r) / (hi - r);
    } else {
      f = 0.0f;
    }
    t *= f;
    f32 h = Unk4b8940Short(v, t);
    if (o == g_ab3960) {
      v = v + t;
      if (out != 0) {
        *out = t;
      }
    } else {
      v = v - t;
      if (out != 0) {
        *out = -t;
      }
    }
    v = h + v;
  } else if (out != 0) {
    *out = 0.0f;
  }
  g_9cb0c0 = 0;
  return v;
}

struct Unk4b9810Obj {
  char pad0[0x58];
  u16 s58;
  u16 s5a;
  nuvec_s pos;
  nuvec_s vel;
  char pad74[0x246 - 0x74];
  u16 s246;
  char pad248[0x11e4 - 0x248];
  f32 f11e4;
  char pad11e8[0x1268 - 0x11e8];
  f32 f1268;
  char pad126c[0x1440 - 0x126c];
  nuvec_s dir;
};
extern "C" void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
extern Unk4b9810Obj *Player2[];
extern nuvec_s g_unkab056c;
extern "C" void SeekVec(NUVEC *result, NUVEC *current, NUVEC *target, f32 rate);

extern nuvec_s v000;
extern i16 g_unk00961a88;
extern i16 LEGOACT_FALL;
extern i32 g_unk00960498;
extern f32 g_unk00ac74f8;
extern f32 g_unk00ad0c04;
extern f32 g_unk00ad0c08;
extern f32 FRAMETIME;
extern "C" f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
void FUN_006302c0(char *obj, f32 *out);

struct Unk4b8c10Suit {
  u32 pad0[5];
  u32 flags; // 0x14
};

// FUNCTION: LEGOBATMAN 0x004b8c10
void FUN_004b8c10(GameObject_s *go, i32 reset) {
  char *o = (char *)go;
  nuvec_s delta;
  f32 speed = 0.4f;
  nuvec_s target = v000;
  Unk4b8c10Suit *suit = *(Unk4b8c10Suit **)(o + 0x1144);
  if (suit != NULL && *(u8 *)(o + 0x9db) != 0x4e &&
      *(u8 *)(o + 0x9db) != 0x5b && *(u8 *)(o + 0x9db) != 0x55) {
    if (suit->flags & 0x10) {
      target.y = g_unk00ad0c04;
      speed = 1.5f;
    } else if (suit->flags & 0x40) {
      target.y = g_unk00ad0c08;
      speed = 1.5f;
    }
  }
  if (*(u8 *)(o + 0x9db) == 0x44 &&
      (g_unk00961a88 == -1 || *(i16 *)(o + 0x9d0) != g_unk00961a88) &&
      (LEGOACT_FALL == -1 || *(i16 *)(o + 0x9d0) != LEGOACT_FALL)) {
    target = *(nuvec_s *)(o + 0x964);
  } else if (*(u8 *)(o + 0x9db) == 0x43 && *(u8 *)(o + 0x9dd) == 5) {
    target = *(nuvec_s *)(o + 0x964);
  } else if (*(u8 *)(o + 0x9db) == 0x30) {
    FUN_006302c0(o, &target.x);
    reset = 1;
  } else if (*(i8 *)(o + 0x9db) == g_unk00960498 && suit != NULL &&
             (suit->flags & 0x40) && *(u8 *)(o + 0x9dd) == 5) {
    target.y = g_unk00ac74f8;
    speed = 1.5f;
  }
#define RENDER (*(nuvec_s *)(o + 0x13ac))
  if (reset != 0) {
    RENDER = target;
    return;
  }
  if (RENDER.x == target.x && RENDER.y == target.y && RENDER.z == target.z) {
    return;
  }
  f32 distance = NuVecDist(&target, &RENDER, &delta);
  f32 step = FRAMETIME * speed;
  if (step >= distance) {
    RENDER = target;
    return;
  }
  NuVecNorm(&delta, &delta);
  NuVecScale(&delta, &delta, step);
  NuVecAdd(&RENDER, &RENDER, &delta);
#undef RENDER
}

struct CHEAT_s;
struct Unk426f80Obj;
i32 qrand(void);
i32 rtlDynamicEnable(i32 id, i32 enabled);
i32 GameObjectNearFloor(GameObject_s *object, f32 height, f32 *distance);
i32 Cheat_IsOn(CHEAT_s *cheat);
i32 FUN_00426f80(Unk426f80Obj *obj);
f32 FUN_004b87f0(char *p);
static i32 FUN_004b8420(JObj *object);
// GLOBAL: LEGOBATMAN 0x009370c0
extern CHEAT_s g_unk009370c0;
// GLOBAL: LEGOBATMAN 0x0095f72c
extern u32 g_unk0095f72c;

struct Unk4b8eb0Bits {
  u32 low : 25;
  u32 airborne : 1;
  u32 high : 6;
};

// FUNCTION: LEGOBATMAN 0x004b8eb0
void FUN_004b8eb0(GameObject_s *go) {
  char *o = (char *)go;
  *(u32 *)(o + 0x130c) &= 0xe0ffffef;
  *(u32 *)(o + 0x1310) &= 0xfbfd7e3f;
  *(u32 *)(o + 0x1414) &= 0x7fffffff;
  *(u8 *)(o + 0x1328) = 0xff;
  *(u8 *)(o + 0x1329) = 0xff;
  *(u8 *)(o + 0x132a) = 0xff;
  *(u8 *)(o + 0x1326) = 0;
  *(u8 *)(o + 0x1327) = 0xff;
  FUN_004b8c10(go, 0);
  if ((*(u8 *)(o + 0x1414) & 0x40) == 0) {
    return;
  }
  *(u32 *)(o + 0x130c) &= 0xffdfffff;
  *(f32 *)(o + 0x10e4) = (f32)qrand() * (f64)(1.0f / 65535.0f) * 0.03f - 0.015f;
  *(f32 *)(o + 0x10e8) = (f32)qrand() * (f64)(1.0f / 65535.0f) * 0.03f - 0.015f;
  *(f32 *)(o + 0x10ec) = (f32)qrand() * (f64)(1.0f / 65535.0f) * 0.03f - 0.015f;
  *(u32 *)(o + 0x130c) &= 0xfffffffb;
  *(void **)(o + 0x11a8) = NULL;
  *(void **)(o + 0x11a0) = NULL;
  *(void **)(o + 0x11a4) = NULL;
  *(void **)(o + 0x1138) = NULL;
  if (*(u8 *)(o + 0x9db) != 0xa) {
    *(u32 *)(o + 0x130c) &= 0xfffff7ff;
  }
  *(u32 *)(o + 0x130c) &= 0xffefbfff;
  *(f32 *)(o + 0x1224) = 0.0f;
  *(u8 *)(o + 0x131e) = 1;
  *(void **)(o + 0xb68) = NULL;
  *(u16 *)(o + 0x4a) = 0xffff;
  if ((*(u32 *)(*(char **)(o + 0x54) + 4) & 0x8040) == 0) {
    *(u8 *)(o + 0x131c) = 0;
  }
  *(u32 *)(o + 0x1310) &= 0xfffffffd;
  if (*(i32 *)(o + 0x1298) != -1) {
    rtlDynamicEnable(*(i32 *)(o + 0x1298), 0);
  }
  *(u32 *)(o + 0x1310) &= 0xffffedff;
  *(u8 *)(o + 0x15c5) = 0;
  ((Unk4b8eb0Bits *)(o + 0x1310))->airborne = *(f32 *)(o + 0x127c) > 0.0f;
  if (*(u8 *)(o + 0x9db) == 0x33) {
    *(f32 *)(o + 0x11c0) = 0.0f;
  } else if (*(u8 *)(o + 0x24d) != 0) {
    *(f32 *)(o + 0x11c0) = 0.2f;
  } else if (*(f32 *)(o + 0x11c0) > 0.0f) {
    *(f32 *)(o + 0x11c0) -= FRAMETIME;
  }
  if ((*(u8 *)(o + 0x1fc) & 0x80) != 0 && FUN_004b8420((JObj *)o) != 0) {
    *(f32 *)(o + 0x1570) = 0.1f;
  } else if (*(f32 *)(o + 0x1570) > 0.0f) {
    *(f32 *)(o + 0x1570) -= FRAMETIME;
  }
  GameObjectNearFloor(go, 1.0f, (f32 *)(o + 0x1230));
  *(f32 *)(o + 0x1248) = FUN_004b87f0(o);
  for (i32 i = 0; i < 4; i++) {
    *(u8 *)(o + 0x1330 + i) = 0xff;
    if (*(u8 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + i + 0x1f4) != 0xff) {
      if (*(u8 *)(o + 0x24c) != 0xff && Cheat_IsOn(&g_unk009370c0)) {
        *(u8 *)(o + 0x1334 + i) = 0;
      } else if (*(u8 *)(o + 0x24c) != 0xff &&
                 FUN_00426f80((Unk426f80Obj *)go)) {
        *(u8 *)(o + 0x1334 + i) = 3;
      } else {
        *(u8 *)(o + 0x1334 + i) =
            *(u8 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + i + 0x1f4);
      }
    } else {
      *(u8 *)(o + 0x1334 + i) = 0xff;
    }
  }
  if ((*(u32 *)(*(char **)(o + 0x112c) + 4) & g_unk0095f72c) != 0) {
    *(f32 *)(o + 0x1270) += FRAMETIME;
    *(u32 *)(o + 0x1310) &= 0xfffaffff;
  } else {
    if (*(f32 *)(o + 0x1270) > 0.0f && *(f32 *)(o + 0x1270) < 0.25f) {
      *(u32 *)(o + 0x1310) |= 0x200;
    }
    *(u32 *)(o + 0x1310) &= 0xfffaffff;
    *(f32 *)(o + 0x1270) = 0.0f;
  }
}

static inline f32 JumpFabs(f32 value) {
  u32 bits = *(u32 *)&value & 0x7fffffff;
  return *(f32 *)&bits;
}

// FUNCTION: LEGOBATMAN 0x004b92c0
void Unk_004b92c0(void) {}

// FUNCTION: LEGOBATMAN 0x004b92d0
f32 FUN_004b92d0(JObj *object) {
  JWorld *world = (JWorld *)WorldInfo_CurrentlyActive();
  JSock *sock;
  f32 inner;
  f32 outer;
  f32 amount;
  i32 planar;
  i32 index;
  f32 ratio;
  if (world->sock_sys == NULL) {
    return 0.0f;
  }
  index = object->sock_index;
  if (index == -1) {
    return 0.0f;
  }
  sock = &world->sock_sys->socks[index];
  if ((u8)object->candidate_count > 1) {
    return 0.0f;
  }
  inner = sock->mid_force_inner_radius;
  outer = sock->mid_force_outer_radius;
  amount = 0.0f;
  if (sock->flags & 2) {
    f32 dy;
    if (object->movement_mode == 4) {
      return 0.0f;
    }
    if (inner > 0.0f && outer > 0.0f) {
      dy = object->sock_midpoint.y - object->position.y;
      if (dy * dy >= inner * inner) {
        ratio = (JumpFabs(dy) - inner) / (outer - inner);
        object->target_velocity.y +=
            (dy * object->character_data->game_character->run_speed) * ratio;
        amount = ratio;
      }
    }
  } else {
    planar = sock->flags & 4;
    if (inner > 0.0f && outer > 0.0f) {
      nuvec_s delta;
      f32 distance_squared;
      f32 inner_squared = inner * inner;
      if (planar != 0) {
        delta.x = object->sock_midpoint.x - object->position.x;
        delta.y = 0.0f;
        delta.z = object->sock_midpoint.z - object->position.z;
        distance_squared = delta.x * delta.x + delta.z * delta.z;
      } else {
        NuVecSub((f32 *)&delta, (f32 *)&object->sock_midpoint,
                 (f32 *)&object->position);
        distance_squared =
            delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
      }
      if (distance_squared >= inner_squared) {
        f32 inverse;
        f32 speed;
        ratio = (NuFsqrt(distance_squared) - inner) / (outer - inner);
        if (ratio > 3.0f) {
          ratio = 3.0f;
        }
        if (ratio >= 0.0f) {
          if (planar == 0 && sock->vertical_scale != 1.0f) {
            if (object->movement_mode == 4) {
              NuVecInvMtxRotate(&delta, &delta, object->vehicle_orientation);
              delta.y *= 1.0f / sock->vertical_scale;
              NuVecMtxRotate(&delta, &delta, object->vehicle_orientation);
            } else {
              i32 pitch = RotDiff(0, object->sock_pitch);
              i32 yaw = RotDiff(0, object->sock_heading);
              NuVecRotateY(&delta, &delta, -yaw);
              NuVecRotateX(&delta, &delta, -pitch);
              delta.y *= 1.0f / sock->vertical_scale;
              NuVecRotateX(&delta, &delta, pitch);
              NuVecRotateY(&delta, &delta, yaw);
            }
          }
          inverse = 1.0f / NuFsqrt(distance_squared);
          delta.x *= inverse;
          if (planar == 0) {
            delta.y *= inverse;
          }
          delta.z *= inverse;
          speed = object->character_data->game_character->run_speed * ratio;
          object->target_velocity.x += delta.x * speed;
          if (planar == 0) {
            object->target_velocity.y += delta.y * speed;
          }
          object->target_velocity.z += delta.z * speed;
          amount = ratio;
        }
      }
      if (planar == 0) {
        goto done; // leaves through the single return, not its own epilogue
      }
    }
    if ((sock->flags & 8) != 0 &&
        object->position.y >= object->sock_midpoint.y) {
      JCharData *data = object->character_data;
      f32 ceiling = data->model_scale * data->collision_radius * 3.0 +
                    object->sock_midpoint.y;
      if (object->position.y < ceiling) {
        ratio = (object->position.y - object->sock_midpoint.y) /
                (ceiling - object->sock_midpoint.y);
      } else {
        ratio = 1.0f;
      }
      object->target_velocity.y -= ratio * data->game_character->run_speed;
    }
  }
done:
  return amount;
}

// FUNCTION: LEGOBATMAN 0x004b9810
void FUN_004b9810(Unk4b9810Obj *o, i32 unused, Unk4b9810Obj **out) {
  nuvec_s v;
  f32 n;
  Unk4b9810Obj *p;
  o->dir.z = 0.0f;
  o->dir.y = 0.0f;
  o->dir.x = 0.0f;
  p = Player2[0];
  if (o == p) {
    p = Player2[1];
    v = p->pos;
  } else if (o == Player2[1]) {
    v = p->pos;
  } else {
    n = 0.0f;
    v = g_unkab056c;
    if (p != 0) {
      NuVecAdd(&v, &v, &p->pos);
      n = n + 1.0;
    }
    p = Player2[1];
    if (p != 0) {
      NuVecAdd(&v, &v, &p->pos);
      n = n + 1.0;
    }
    if (n > 0.0f) {
      NuVecScale(&v, &v, 1.0f / n);
    }
    p = 0;
  }
  SeekVec(&o->pos, &o->pos, &v, 10.0f);
  o->vel = o->dir;
  if (p != 0) {
    o->s58 = o->s5a = o->s246 = p->s246;
  }
  if (out != 0) {
    *out = p;
  }
  o->f11e4 = 0.0f;
  o->f1268 = 0.0f;
}

struct Unk4b9a00Data {
  u8 pad0[0xb0];
  f32 fb0;
};
struct Unk4b9a00CharData {
  u8 pad0[0x24];
  Unk4b9a00Data *game_character; // 0x24
};
struct Unk4b9a00Obj {
  u8 pad0[0x54];
  Unk4b9a00CharData *data; // 0x54
  u8 pad58[0x80 - 0x58];
  nuvec_s pos; // 0x80
  u8 pad8c[0x1414 - 0x8c];
  u32 flags; // 0x1414
  u8 pad1418[0x1440 - 0x1418];
  f32 f1440;
  f32 f1444;
};
extern f32 g_unk00a95fa4;
i32 OnOrInsidePlane(nuvec_s *point, nuvec_s *plane_point, nuvec_s *plane_normal,
                    nuvec_s *corrected_point, float normal_offset,
                    float *distance_out);
// GLOBAL: LEGOBATMAN 0x00a960b0
extern nuvec_s g_unk00a960b0;
// GLOBAL: LEGOBATMAN 0x00a960bc
extern nuvec_s g_unk00a960bc;
// GLOBAL: LEGOBATMAN 0x00a960c8
extern nuvec_s g_unk00a960c8;
// GLOBAL: LEGOBATMAN 0x00a960d4
extern nuvec_s g_unk00a960d4;
// GLOBAL: LEGOBATMAN 0x00a960e0
extern nuvec_s g_unk00a960e0;
// GLOBAL: LEGOBATMAN 0x00a960ec
extern nuvec_s g_unk00a960ec;
// GLOBAL: LEGOBATMAN 0x00a960f8
extern nuvec_s g_unk00a960f8;
// GLOBAL: LEGOBATMAN 0x00a96104
extern nuvec_s g_unk00a96104;

// STUB: LEGOBATMAN 0x004b9a00
void FUN_004b9a00(Unk4b9a00Obj *obj, i32 check_x, i32 check_near,
                  i32 check_far) {
  f32 dist;
  obj->flags |= 0x40000000;
  if (g_unk00a95fa4 >= 1.0f) {
    if (check_x != 0) {
      OnOrInsidePlane(&obj->pos, &g_unk00a960b0, &g_unk00a960bc, 0, 0.0f,
                      &dist);
      if (dist < 1.0f) {
        obj->f1440 +=
            ((dist - 1.0) * -2.0) * obj->data->game_character->fb0 * 2.0f;
      } else {
        OnOrInsidePlane(&obj->pos, &g_unk00a960c8, &g_unk00a960d4, 0, 0.0f,
                        &dist);
        if (dist < 1.0f) {
          obj->f1440 +=
              (-obj->data->game_character->fb0 * 2.0f) * ((dist - 1.0) * -2.0);
        }
      }
    }
    if (check_near != 0) {
      OnOrInsidePlane(&obj->pos, &g_unk00a960e0, &g_unk00a960ec, 0, 0.0f,
                      &dist);
    } else {
      dist = 1000000000.0f;
    }
    if (dist != 1000000000.0 && dist < 1.0f) {
      obj->f1444 +=
          (-obj->data->game_character->fb0 * 2.0f) * ((dist - 1.0) * -2.0);
    } else if (check_far != 0) {
      OnOrInsidePlane(&obj->pos, &g_unk00a960f8, &g_unk00a96104, 0, 0.0f,
                      &dist);
      if (dist < 1.0f) {
        obj->f1444 +=
            ((dist - 1.0) * -2.0) * obj->data->game_character->fb0 * 2.0f;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004b9c60
static f32 MovementWalkingSpeedPC(JObj *object, f32 scale) {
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

struct Unk4b9f70Player {
  char pad0[0x1fc];
  u32 flags;
  char pad200[0x1254 - 0x200];
  f32 f1254;
};
extern i32 VehicleArea;
extern f32 g_unk008510d4;

struct Inner4b9d10 {
  char pad0[0xb0];
  f32 fb0;
};
struct Mid4b9d10 {
  char pad0[0x24];
  Inner4b9d10 *f24;
};
struct Pad4b9d10 {
  u32 *pad;
};
struct Obj4b9d10 {
  char pad0[0x54];
  Mid4b9d10 *f54;
  char pad1[0x1e0 - 0x58];
  f32 f1e0;
  char pad2[0x1fc - 0x1e4];
  u8 f1fc;
  char pad3[0x24c - 0x1fd];
  u8 f24c;
  char pad4[0x8a8 - 0x24d];
  nuvec_s f8a8;
  nuvec_s f8b4;
  char pad5[0x9db - 0x8c0];
  u8 f9db;
  char pad6[0x112c - 0x9dc];
  u32 **f112c;
  char pad7[0x128c - 0x1130];
  f32 f128c;
  char pad8[0x1294 - 0x1290];
  f32 f1294;
  char pad9[0x15c0 - 0x1298];
  u8 f15c0;
};
extern f32 g_unk00a95fa4;
void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume);
void NewBuzzFrames(u32 *pad, i32 frames, i32 unused);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);

// FUNCTION: LEGOBATMAN 0x004b9d10
static void FUN_004b9d10(Obj4b9d10 *p) {
  if (p->f9db != 0xff && p->f9db != 0x3a)
    return;
  if (g_unk00a95fa4 < 1.0f)
    return;
  if (p->f24c == 0xff)
    return;
  if ((p->f1fc & 0x80) == 0)
    return;
  if (p->f15c0 == 0)
    return;
  nuvec_s *v = &p->f8b4;
  nuvec_s pos = p->f8a8;
  f32 r = (f32)qrand() * (p->f1e0 / 65535.0);
  pos.y = (p->f8a8.y - p->f1e0 * 0.5) + r;
  if (v->y <= 0.574f && v->y >= -0.574f) {
    nuvec_s n;
    NuVecNorm(&n, v);
    f32 a = NuFabs(p->f128c * n.x + p->f1294 * n.z);
    f32 lim = p->f54->f24->fb0 * 0.125;
    if (a > lim) {
      f32 t = (a - lim) / (p->f54->f24->fb0 - lim);
      if (t > 1.0f)
        t = 1.0f;
      GameAudio_PlaySfxAndSetVolume(0xbc, &pos, t);
    }
    if (p->f54->f24->fb0 * 0.666f < a) {
      NewBuzzFrames(*p->f112c, 2, 0);
    } else if (p->f54->f24->fb0 * 0.333f < a) {
      NewBuzzFrames(*p->f112c, 1, 0);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004b9f70
f32 FUN_004b9f70(void) {
  f32 sum = 0.0f;
  if (VehicleArea != 0) {
    f32 w = 0.0f;
    if (((Unk4b9f70Player *)Player[0]) != 0 &&
        (((Unk4b9f70Player *)Player[0])->flags & 0x80) != 0) {
      sum += ((Unk4b9f70Player *)Player[0])->f1254;
      w += 1.0f;
    }
    if (((Unk4b9f70Player *)Player[1]) != 0 &&
        (((Unk4b9f70Player *)Player[1])->flags & 0x80) != 0) {
      sum += ((Unk4b9f70Player *)Player[1])->f1254;
      w += 1.0f;
    }
    if (w > 1.0f) {
      sum = sum / w;
    }
    if (g_unk008510d4 > sum) {
      sum = g_unk008510d4;
    }
  }
  return sum;
}

struct Unk4ba060Lim {
  char pad0[0xa4];
  f32 fa4;
  char pada8[0xb0 - 0xa8];
  f32 fb0;
};
struct Unk4ba060Mid {
  char pad0[0x24];
  Unk4ba060Lim *p24;
};
struct Unk4ba060Obj {
  char pad0[0x54];
  Unk4ba060Mid *p54;
  char pad58[0x1fc - 0x58];
  u32 f1fc;
  char pad200[0x9db - 0x200];
  i8 b9db;
  char pad9dc[0x1325 - 0x9dc];
  char b1325;
  char pad1326[0x1414 - 0x1326];
  u32 f1414;
};
struct Unk631c30Obj;
i32 FUN_00631c30(Unk631c30Obj *o);
extern i32 g_unk00acb850;

static __inline bool Unk4ba060Lerps(JObj *obj) {
  if ((obj->flags_1fc & 0x80) == 0) {
    return true;
  }
  if (g_unk00acb850 != 0 && obj->in_narrow_socket == 0) {
    return true;
  }
  if ((obj->flags_1414 & 0x8000000) != 0) {
    return true;
  }
  return false;
}
// FUNCTION: LEGOBATMAN 0x004ba060
f32 FUN_004ba060(GameObject_s *go, f32 x) {
  JObj *obj = (JObj *)go;
  if (FUN_00631c30((Unk631c30Obj *)obj) == 0 &&
      obj->character_context != 0x36 && obj->character_context != 0x3a) {
    if (Unk4ba060Lerps(obj)) {
      x = InverseLerpFactor(x, obj->character_data->game_character->idle_speed,
                            obj->character_data->game_character->run_speed) *
          obj->character_data->game_character->run_speed;
    } else {
      if (x < obj->character_data->game_character->idle_speed) {
        x = obj->character_data->game_character->idle_speed;
      }
    }
  } else {
    x = obj->character_data->game_character->run_speed;
  }
  if (x < 0.0f) {
    x = 0.0f;
  }
  return x / obj->character_data->game_character->run_speed;
}

// FUNCTION: LEGOBATMAN 0x004bc3a0
i32 Unk_004bc3a0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x004bc3b0
void Jump_AvgPlayerValue() {
  i32 count = 0;
  g_9cb05c = 0.0f;
  if (Player[0] != NULL && (((JObj *)Player[0])->flags_1fc & 0x80) != 0) {
    g_9cb05c = (f32)((f64)((JObj *)Player[0])->current_speed_mul + 0.0);
    count = 1;
  }
  if (Player[1] != NULL && (((JObj *)Player[1])->flags_1fc & 0x80) != 0) {
    g_9cb05c =
        (f32)((f64)((JObj *)Player[1])->current_speed_mul + (f64)g_9cb05c);
    ++count;
  }
  if (count > 1) {
    g_9cb05c = (f32)((1.0 / (f64)count) * (f64)g_9cb05c);
  }
}

struct Unk4bc450Obj {
  char pad0[0x871];
  u8 b871;
  char pad872[0x894 - 0x872];
  u16 s894;
  u16 s896;
  char pad898[0x10dc - 0x898];
  f32 f10dc;
  char pad10e0[0x1440 - 0x10e0];
  nuvec_s pos;
};
extern f32 g_unk00942e38;
extern f32 g_unk009cb05c;
extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
extern "C" void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

static inline void Unk4bc450Set(nuvec_s *v, f32 x, f32 y, f32 z) {
  v->x = x;
  v->y = y;
  v->z = z;
}

// FUNCTION: LEGOBATMAN 0x004bc450
f32 ForceAlongSock(GameObject_s *go) {
  JObj *object = (JObj *)go;
  nuvec_s force;
  f32 speed = 0.0f;
  if (object->sock_index != -1 && g_unk00942e38 != 0.0f) {
    speed = g_unk00942e38 * g_unk009cb05c;
    speed = (f32)((1.0 + object->current_speed_bias) * speed);
    force.x = force.y = 0.0f;
    force.z = speed;
    NuVecRotateX(&force, &force, object->sock_pitch);
    NuVecRotateY(&force, &force, object->sock_heading);
    NuVecAdd(&object->target_velocity, &object->target_velocity, &force);
  }
  return speed;
}

struct Unk4bc530Obj {
  char pad0[0x68];
  nuvec_s v68;
  char pad74[0x246 - 0x74];
  u16 s246;
  char pad248[0x480 - 0x248];
  u32 f480;
  char pad484[0x871 - 0x484];
  i8 b871;
  char pad872[0x894 - 0x872];
  u16 s894;
  u16 s896;
  char pad898[0x10d8 - 0x898];
  f32 f10d8;
  char pad10dc[0x10e0 - 0x10dc];
  f32 f10e0;
  char pad10e4[0x13e0 - 0x10e4];
  f32 f13e0;
  char pad13e4[0x1414 - 0x13e4];
  u32 f1414;
  char pad1418[0x1440 - 0x1418];
  nuvec_s pos;
};
struct Unk4bc530Ent {
  char pad0[0x70];
  f32 f70;
  char pad74[0x184 - 0x74];
};
struct Unk4bc530Tab {
  Unk4bc530Ent *ents;
};
struct Unk4bc530World {
  char pad0[0x29cc];
  Unk4bc530Tab *p29cc;
};

// FUNCTION: LEGOBATMAN 0x004bc530
void FUN_004bc530(Unk4bc530Obj *o, i32 a, i32 b) {
  void *w = (void *)WorldInfo_CurrentlyActive();
  f32 zero = 0.0f;
  o->f10e0 = zero;
  i32 idx = o->b871;
  if (idx != -1) {
    Unk4bc530Tab *tab = ((Unk4bc530World *)(void *)w)->p29cc;
    if (tab != 0) {
      if (tab->ents[idx].f70 != zero && a != 0) {
        nuvec_s v;
        o->f10e0 = tab->ents[o->b871].f70;
        v.y = zero;
        v.x = zero;
        v.z = (f32)((o->f1414 & 0x800000 ? (f64)o->f13e0 : (f64)o->f10d8) *
                    o->f10e0);
        if (b != 0) {
          NuVecRotateX(&o->v68, &v, o->s894);
          NuVecRotateY(&o->v68, &o->v68, o->s896);
        } else {
          NuVecRotateY(&o->v68, &o->v68, o->s246);
        }
        o->f480 &= 0xfffbffff;
        o->pos = o->v68;
      }
    }
  }
}

struct Unk5e5a20Obj;
int FUN_005e5a20(Unk5e5a20Obj *o);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
void AddVariableShotDebrisEffect(i32 effect, nuvec_s *position, i32 count,
                                 i16 z_rotation, i16 y_rotation);
void NuMtxGetEulerXYZ(numtx_s *matrix, i32 *x, i32 *y, i32 *z);
void FUN_005de070(void *w, GameObject_s *o);
void NewRumble(struct nupad_s *pad, f32 strength, i32 frames);
f32 SeekValF(f32 current, f32 target, f32 rate);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *out);
u16 SeekRot(u16 current, u16 target, f32 rate);
extern f32 FRAMETIME;
extern i16 id_DRAGBOMBGROUND;
extern i16 id_DRAGBOMBAIR;
extern i16 id_DRAGBOMBWATER;
extern i16 id_DRAGBOMBLAND;
extern i16 id_DRAGBOMBSPACE;

// FUNCTION: LEGOBATMAN 0x004bc680
void FUN_004bc680(GameObject_s *go) {
  char *o = (char *)go;
  nuvec_s position;
  nuvec_s local_velocity;
  numtx_s matrix;
  i32 pitch;
  i32 yaw;
  i32 roll;
  nuvec_s seek_rates;
  *(u32 *)(o + 0x130c) &= 0xbfffffff;
  if (FUN_005e5a20((Unk5e5a20Obj *)o)) {
    *(f32 *)(o + 0x1444) = 1.25f;
  } else {
    *(f32 *)(o + 0x1444) = 0.0f;
  }
  seek_rates.x = *(f32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0xd8);
  *(f32 *)(o + 0x1448) = *(f32 *)(o + 0x1440) = 0.0f;
  if (*(u8 *)(o + 0x9db) == 0x2b) {
    if (*(f32 *)(o + 0x98c) < 1.0f) {
      f32 displacement = 1.0f - *(f32 *)(o + 0x98c);
      *(f32 *)(o + 0x1448) = *(f32 *)(o + 0x1440) = (f32)(displacement * 0.0);
      if (*(u8 *)(o + 0x9df) == 2) {
        *(f32 *)(o + 0x1448) = *(f32 *)(o + 0x1440) =
            (f32)(*(f32 *)(o + 0x1440) * 0.5);
      }
    } else {
      *(f32 *)(o + 0x1440) = *(f32 *)(o + 0x1448) = 0.0f;
    }
    if (*(u8 *)(o + 0x9df) == 2) {
      NewRumble(*(struct nupad_s **)*(char **)(o + 0x112c),
                (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.5), 0);
      i32 effect =
          *(i32 *)(*(char **)(*(char **)((char *)g_unk00960894 + 0x138) + 8) +
                   0x1e0);
      if (effect != -1) {
        i32 count = ParticlesPerSecond(60.0f, FRAMETIME);
        if (count > 0) {
          position.x = *(f32 *)(o + 0x80);
          position.y = *(f32 *)(o + 0x220);
          position.z = *(f32 *)(o + 0x88);
          AddVariableShotDebrisEffect(effect, &position, count, 0, 0);
        }
      }
    }
  }
  *(f32 *)(o + 0x68) =
      SeekValF(*(f32 *)(o + 0x68), *(f32 *)(o + 0x1440), seek_rates.x);
  *(f32 *)(o + 0x70) =
      SeekValF(*(f32 *)(o + 0x70), *(f32 *)(o + 0x1448), seek_rates.x);
  if (*(i16 *)(o + 0x15b0) != id_DRAGBOMBWATER) {
    *(u8 *)(o + 0x15c2) = 0;
  }
  matrix = *(numtx_s *)(o + 0xb8);
  matrix.m30 = matrix.m31 = matrix.m32 = 0.0f;
  yaw = NuAtan2D(*(f32 *)(o + 0x68), *(f32 *)(o + 0x70));
  NuVecRotateY(&local_velocity, (nuvec_s *)(o + 0x68), -yaw);
  if (*(i16 *)(o + 0x15b0) == id_DRAGBOMBGROUND ||
      *(i16 *)(o + 0x15b0) == id_DRAGBOMBLAND ||
      *(i16 *)(o + 0x15b0) == id_DRAGBOMBSPACE) {
    NuMtxRotateYInline((f32 *)&matrix, -yaw);
    f32 displacement = FRAMETIME * local_velocity.z / *(f32 *)(o + 0xac);
    NuMtxRotateXInline((f32 *)&matrix, (i32)(displacement * 10430.3779296875));
    NuMtxRotateYInline((f32 *)&matrix, yaw);
  }
  if (*(i16 *)(o + 0x15b0) == id_DRAGBOMBAIR) {
    NuMtxRotateYInline((f32 *)&matrix, 0x190);
  }
  if (*(i16 *)(o + 0x15b0) == id_DRAGBOMBWATER) {
    *(u16 *)(o + 0x5a) =
        (u16)(NuAtan2D(*(f32 *)(o + 0x68), *(f32 *)(o + 0x70)) + 0x8000);
    *(u16 *)(o + 0x58) =
        TurnRot(*(u16 *)(o + 0x58), *(u16 *)(o + 0x5a), 0x8000, 0);
    *(u16 *)(o + 0x246) =
        SeekRot(*(u16 *)(o + 0x246), *(u16 *)(o + 0x58), 1000.0f);
  }
  NuMtxGetEulerXYZ(&matrix, &pitch, &yaw, &roll);
  if (*(i16 *)(o + 0x15b0) != id_DRAGBOMBWATER) {
    *(u16 *)(o + 0x244) = (u16)pitch;
    *(u16 *)(o + 0x246) = (u16)yaw;
    *(u16 *)(o + 0x248) = (u16)roll;
  }
  FUN_005de070(g_unk00960894, go);
}

struct __declspec(align(16)) NUVEC4 {
  f32 x, y, z, w;
  NUVEC4() {}
  NUVEC4(const nuvec_s &v);
  f32 Length() const;
  nuvec_s operator-(const NUVEC4 &o) const;
  void NormaliseXYZ();
};
extern "C" void NuMtxPreRotateY(numtx_s *m, i32 a);
void FUN_0062fd70(char *obj);
void FUN_004fc590(void *obj);
void Tag_Check(GameObject_s *obj);
i16 Jumping_AcosFromSin(f32 s);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *out);
u16 SeekRot(u16 current, u16 target, f32 rate);
f32 SeekLinearF(f32 current, f32 target, f32 step);
void APIObjectVelocities(GameObject_s *object);
void GameObjectOrigin(GameObject_s *object);
extern f32 g_942e18;
extern f32 FRAMETIME;
extern nuvec_s v000;

#define OF(T, off) (*(T *)(o + (off)))

// STUB: LEGOBATMAN 0x004bcae0
// Rides a link: object o follows slot OF(0x1168) of the linked object.
i32 FUN_004bcae0(char *o) {
  char *link = OF(char *, 0x1160);
  if (o == 0 || OF(i32, 0x1164) != 2 || link == 0 || OF(i32, 0x1168) == -1) {
    return 0;
  }
  void *pad = OF(void *, 0x112c);
  i32 idx = OF(i32, 0x1168);
  if ((*(u32 *)(link + 0x1fc) & 0x1000) == 0) {
    KillGameObject((GameObject_s *)o, 4, 0);
    return 1;
  }
  if (*(u8 *)(link + 0x257) != 0) {
    OF(u8, 0x15bf) = 3;
  }
  OF(f32, 0x8c) = OF(f32, 0x5c);
  OF(f32, 0x90) = OF(f32, 0x60);
  OF(f32, 0x94) = OF(f32, 0x64);
  OF(f32, 0x98) = OF(f32, 0x80);
  OF(f32, 0x9c) = OF(f32, 0x84);
  OF(f32, 0xa0) = OF(f32, 0x88);
  u16 yaw = OF(u16, 0x246);
  OF(u8, 0x24d) = *(u8 *)(link + 0x24d);
  OF(u8, 0x24e) = OF(u8, 0x24d);
  f32 f21c = *(f32 *)(link + 0x21c);
  OF(u16, 0x15aa) = yaw;
  OF(f32, 0x21c) = f21c;
  OF(f32, 0x218) = f21c;
  if (OF(i32, 0x114c) != 0 && (OF(u32, 0x1fc) & 0x1000) != 0 &&
      OF(u8, 0x257) == 0 && (OF(u8, 0x130c) & 0x20) == 0) {
    FUN_004fc590(o);
  }
  FUN_0062fd70(o);
  Tag_Check((GameObject_s *)o);
  if (*(i32 *)(*(char **)(link + 0x50) + 0x14 + idx * 4) != 0) {
    i32 a = OF(i32, 0x116c);
    if (a > -1) {
      NUVEC4 p0(*(nuvec_s *)(link + 0xbc8 + idx * 64));
      NUVEC4 pos(*(nuvec_s *)(o + 0x5c));
      NUVEC4 p1(*(nuvec_s *)(o + 0xbc8 + a * 64));
      nuvec_s d1 = p1 - p0;
      nuvec_s d2 = pos - p0;
      NUVEC4 n1(d1);
      n1.NormaliseXYZ();
      NUVEC4 n2(d2);
      f32 len = n2.Length();
      nuvec_s dir = pos - p1;
      NUVEC4 nd(dir);
      nd.NormaliseXYZ();
      Unk4b8340Vec scaled;
      FUN_004b8380(&scaled, 1.0f / len, (Unk4b8340Vec *)&nd);
      f32 dot = scaled.Dot((Unk4b8340Vec *)&n1);
      i32 sign = -1;
      if (0.0f < dot) {
        sign = 1;
      }
      i16 ang = Jumping_AcosFromSin(dot);
      OF(f32, 0x5c) = n1.x;
      OF(f32, 0x60) = n1.y;
      OF(f32, 0x64) = n1.z;
      u16 v = (u16)(ang * sign);
      OF(u16, 0x246) = v;
      OF(u16, 0x58) = v;
      OF(u16, 0x5a) = v;
    } else {
      char *src = link + idx * 64;
      OF(f32, 0x5c) = *(f32 *)(src + 0xbc8);
      OF(f32, 0x60) = *(f32 *)(src + 0xbcc);
      OF(f32, 0x64) = *(f32 *)(src + 0xbd0);
      OF(u8, 0x15c2) = 5;
      for (i32 i = 0; i < 16; i++) {
        OF(u32, 0x1098 + i * 4) = *(u32 *)(src + 0xb98 + i * 4);
      }
      NuMtxPreRotateY((numtx_s *)(o + 0x1098), OF(u16, 0x246) + 0x8000);
    }
  }
  OF(u32, 0x1410) &= 0xfffbffff;
  if (OF(u32, 0x1310) & 0x10000000) {
    return 1;
  }
  u16 input = GamePad_InputAngle((GameObject_s *)o, pad);
  OF(u32, 0x130c) |= 0x800000;
  OF(u16, 0x12f8) = input;
  u16 diff = (u16)(input - *(u16 *)(link + 0x5a));
  if (OF(u8, 0x1fc) & 0x80) {
    if (!(0.0f < *(f32 *)((char *)pad + 0x28))) {
      diff = OF(u16, 0x58);
    }
    i32 rd = RotDiff(OF(u16, 0x58), diff);
    f32 q = (f32)rd * g_942e18 / 2730.0;
    if (q < (-1.0f)) {
      q = (-1.0f);
    } else if (q > 1.0f) {
      q = 1.0f;
    }
    i32 ad = abs(rd);
    f32 k = 0.25f;
    if (ad < 0xaaa) {
      k = (f32)(ad / 2730.0 * 0.25);
    }
    f32 s = SeekLinearF(OF(f32, 0x1340), q, (f32)(FRAMETIME * 3.0));
    OF(f32, 0x1340) = s;
    OF(u16, 0x5a) += (u16)(s * (k * 65536.0) * FRAMETIME);
  } else if (*(i32 *)(*(char **)(link + 0x50) + 0x14 + idx * 4) != 0) {
    OF(u16, 0x5a) = 0;
  } else {
    OF(u16, 0x5a) = diff;
  }
  OF(u16, 0x58) = TurnRot(OF(u16, 0x58), OF(u16, 0x5a), 0x6000, 0);
  OF(u16, 0x246) = SeekRot(OF(u16, 0x246), OF(u16, 0x58), 10.0f);
  OF(u32, 0x1fc) |= 0x10000;
  OF(u32, 0x1410) &= 0xffffbfff;
  OF(u16, 0x5a) = OF(u16, 0x58);
  OF(u16, 0x15ba) = 0xffff;
  OF(f32, 0x68) = v000.x;
  OF(f32, 0x6c) = v000.y;
  OF(f32, 0x70) = v000.z;
  OF(f32, 0x74) = OF(f32, 0x68);
  OF(f32, 0x78) = OF(f32, 0x6c);
  OF(f32, 0x7c) = OF(f32, 0x70);
  OF(f32, 0x1440) = OF(f32, 0x68);
  OF(f32, 0x1444) = OF(f32, 0x6c);
  OF(f32, 0x1448) = OF(f32, 0x70);
  OF(u32, 0x1fc) &= 0xfffffffb;
  APIObjectVelocities((GameObject_s *)o);
  GameObjectOrigin((GameObject_s *)o);
  return 1;
}
#undef OF

struct JumpSlotTab {
  char pad0[0x14];
  i32 slots[20];
};
struct JumpLinkA {
  char pad0[0x50];
  JumpSlotTab *tab;
  char pad54[0x1160 - 0x54];
  void *link;
  i32 state;
  i32 f1168;
};
struct JumpLinkB {
  char pad0[0x58];
  i16 s58;
  char pad5a[0x80 - 0x5a];
  nuvec_s pos80;
  char pad8c[0x246 - 0x8c];
  i16 s246;
  char pad248[0xb98 - 0x248];
  char mtx[0x1160 - 0xb98];
  void *link;
  i32 state;
  i32 f1168;
  i32 f116c;
  nuvec_s v1170;
  char pad117c[0x15b0 - 0x117c];
  i16 s15b0;
};
extern i16 g_936500;
extern nuvec_s v000;
extern "C" void NuMtxGetTranslation(void *m, nuvec_s *t);
extern "C" f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x004bd190
void FUN_004bd190(JumpLinkA *a, JumpLinkB *b, u16 i, i16 j) {
  if (a == 0)
    return;
  if (b == 0 || a->state != 0 || b->state != 0 || i > 0x13)
    return;
  if (a->tab->slots[(i16)i] == 0)
    return;
  if (j >= 0x14 || a->tab->slots[j] == 0)
    return;
  i16 c = b->s15b0;
  if (c == g_936500) {
    b->s246 = 0;
    b->s58 = 0;
  }
  a->state = 1;
  a->link = b;
  i32 m = -1;
  a->f1168 = m;
  b->state = 2;
  b->link = a;
  b->f1168 = (i16)i;
  b->v1170 = v000;
  b->f116c = m;
  if (j > (i16)m) {
    nuvec_s d;
    nuvec_s p;
    b->f116c = j;
    NuMtxGetTranslation(b->mtx + j * 64, &p);
    NuVecXZDistSqr(&b->pos80, &p, &d);
    b->v1170 = d;
  }
}

// FUNCTION: LEGOBATMAN 0x004bd330
void JumpLinkClear(JumpLinkView *a, JumpLinkView *b) {
  if (a != 0 && b != 0 && a->f1164 == 1 && b->f1164 == 2) {
    a->f1164 = 0;
    a->f1160 = 0;
    a->f1168 = -1;
    b->f1164 = 0;
    b->f1160 = 0;
    b->f1168 = -1;
    b->f116c = -1;
  }
}

struct V3I {
  i32 x, y, z;
};
struct SetupView {
  char pad0[0x5c];
  V3I pos;
  char pad68[0x958 - 0x68];
  V3I v958;
  char pad964[0x9d9 - 0x964];
  u8 b9d9;
  char pad9da;
  u8 b9db;
  char pad9dc[0x1608 - 0x9dc];
  V3I v1608;
};

void Player_ClearContext(GameObject_s *object, i32 mode);
void Player_ResetContexts(GameObject_s *object);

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
void GameAudio_PlaySfx(i32 sfx, void *position, i32 flags, i32 volume);
void HitRumble(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x004bd3b0
static void Jump_StartSfx(SfxView *o) {
  i16 anim = o->s162c;
  o->b9db = 0x2a;
  o->s9d0 = anim;
  o->f998 = g_942e40;
  o->f98c = g_942e40;
  o->f990 = o->f98c;
  GameAudio_PlaySfx(0xbb, o->pos, 0, 0);
  HitRumble((GameObject_s *)o);
}

struct gameobject_s;
struct gameobject_s *GetOtherActivePlayer(struct gameobject_s *object);
i32 FUN_00419f90(GameObject_s *object);
struct Unk631c30Obj;
i32 FUN_00631c30(Unk631c30Obj *o);
void Hint_SetComplete(i32 id);
u16 GamePad_InputAngle(struct GameObject_s *object, struct GAMEPAD_s *pad);
i32 RotDiff(u16 current, u16 target);
f32 SeekValF(f32 current, f32 target, f32 rate);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
// GLOBAL: LEGOBATMAN 0x00942e44
extern f32 g_942e44;
// GLOBAL: LEGOBATMAN 0x00960e60
extern i32 g_unk00960e60;

struct Unk4bd420Bits {
  u32 bits0 : 9;
  u32 bit9 : 1;
  u32 bits10 : 22;
};

// FUNCTION: LEGOBATMAN 0x004bd420
void FUN_004bd420(GameObject_s *go, i32 jump_pressed, i32 unused, void *pad,
                  i32 allow_loop) {
  char *o = (char *)go;
  f32 timer;
  if (*(u8 *)(o + 0x9db) == 0x3a) {
    timer = *(f32 *)(o + 0x98c) - FRAMETIME;
    *(f32 *)(o + 0x98c) = timer;
    if (timer <= 0.0f) {
      *(u8 *)(o + 0x9db) = 0xff;
    }
    return;
  }
  if (*(u8 *)(o + 0x9db) == 0x36) {
    timer = *(f32 *)(o + 0x98c) - FRAMETIME;
    *(f32 *)(o + 0x98c) = timer;
    if (timer <= 0.0f) {
      *(u8 *)(o + 0x9db) = 0xff;
      *(i16 *)(o + 0x1306) = 0;
      *(f32 *)(o + 0x11e4) = 0.3f;
    } else {
      u16 angle =
          (u16)((1.0 -
                 (NuSinApprox(0x4000 - (i32)((1.0f - *(f32 *)(o + 0x98c) /
                                                         *(f32 *)(o + 0x998)) *
                                             -32768.0)) +
                  1.0f) *
                     0.5) *
                65536.0);
      if ((*(u32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x14c) &
           0x8000) != 0 &&
          *(f32 *)(o + 0x998) - timer < 0.1f) {
        *(i16 *)(o + 0x1306) =
            (i32)SeekValF((f32) * (i16 *)(o + 0x1306), (f32)angle, 15.0f);
      } else {
        *(u16 *)(o + 0x1306) = angle;
      }
    }
    return;
  }
  if (*(f32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x11c) > 0.0f &&
      *(u8 *)(o + 0x9db) == 0xff) {
    char *other = (char *)GetOtherActivePlayer((struct gameobject_s *)o);
    i32 loop_request = 0;
    i32 roll_request = 0;
    i32 turn_request = 0;
    if (allow_loop != 0 && *(u8 *)(o + 0x1325) != 0 && other != 0 &&
        *(u8 *)(other + 0x1325) != 0 && *(u8 *)(other + 0x9db) == 0x36 &&
        *(f32 *)(other + 0x98c) < *(f32 *)(other + 0x998) - (f64)0.2f &&
        *(f32 *)(other + 0x98c) > 0.3f &&
        FUN_00419f90((GameObject_s *)other) == FUN_00419f90(go)) {
      loop_request = 2;
      jump_pressed = 1;
      goto check;
    } else if (*(f32 *)(o + 0x11e4) <= 0.0f) {
      i32 difference =
          RotDiff(*(u16 *)(o + 0x246), GamePad_InputAngle(go, pad));
      if (*(i32 *)(o + 0x137c) == 0 && *(f32 *)((char *)pad + 0x28) > 0.0f) {
        roll_request = 0;
        if ((u32)(difference + 0x5fff) <= 0x58e2) {
          roll_request = 2;
        } else if ((u32)(difference - 0x71d) <= 0x58e2) {
          roll_request = 1;
        }
        if (roll_request == 0) {
          if (abs(difference) >= 0x4000) {
            turn_request = 1;
          } else {
            loop_request = 1;
          }
          goto check;
        }
      } else {
        loop_request = 1;
      check:
        if (allow_loop == 0) {
          loop_request = 0;
          turn_request = 0;
        }
      }
    }
    if (jump_pressed == 0) {
      return;
    }
    if (loop_request != 0) {
      if (loop_request != 2 && *(u8 *)(o + 0x1325) != 0 && other != 0 &&
          (*(u8 *)(other + 0x9db) == 0x2a || *(u8 *)(other + 0x9db) == 0x36 ||
           *(u8 *)(other + 0x9db) == 0x3a)) {
        return;
      }
      *(u8 *)(o + 0x9db) = 0x36;
      *(i16 *)(o + 0x9d0) = *(i16 *)(o + 0x162c);
      *(f32 *)(o + 0x998) = g_942e44;
      *(f32 *)(o + 0x98c) = g_942e44;
      ((Unk4bd420Bits *)(o + 0x9e4))->bit9 = qrand() >= 0x8000;
      GameAudio_PlaySfx(0xbb, (nuvec_s *)(o + 0x80), 0, 0);
      Hint_SetComplete(g_unk00960e60);
    } else if (roll_request != 0) {
      if (*(u8 *)(o + 0x1325) != 0 && other != 0 &&
          (*(u8 *)(other + 0x9db) == 0x2a || *(u8 *)(other + 0x9db) == 0x36)) {
        return;
      }
      *(u8 *)(o + 0x9db) = 0x3a;
      *(i16 *)(o + 0x9d0) = *(i16 *)(o + 0x162c);
      *(f32 *)(o + 0x98c) = *(f32 *)(o + 0x998) = 0.75f;
      *(u8 *)(o + 0x9d9) = (u8)(roll_request - 1);
      GameAudio_PlaySfx(0xbb, (nuvec_s *)(o + 0x80), 0, 0);
    } else if (turn_request != 0) {
      if (*(u8 *)(o + 0x1325) != 0 && other != 0 &&
          (FUN_00631c30((Unk631c30Obj *)other) != 0 ||
           *(u8 *)(other + 0x9db) == 0x36 || *(u8 *)(other + 0x9db) == 0x3a)) {
        return;
      }
      Jump_StartSfx((SfxView *)o);
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00942e48
extern f32 g_942e48;
// GLOBAL: LEGOBATMAN 0x00943438
extern i16 g_943438;
// GLOBAL: LEGOBATMAN 0x0094343c
extern i32 g_94343c;
// GLOBAL: LEGOBATMAN 0x009cb118
extern u16 g_9cb118;
void NuMtxPreRotateX(numtx_s *m, i32 a);
void NuMtxPreRotateY(numtx_s *m, i32 a);
void FUN_00686340(numtx_s *m, i32 a);

// STUB: LEGOBATMAN 0x004bd970
void Jump_ContextSway(JObj *o, numtx_s *m) {
  f32 timer;
  f32 quarter;
  f32 limit;
  if (o->character_data->game_character->unknown_bc > 0.0f) {
    timer = o->context_timer;
    g_94343c = 200;
    g_9cb118 = 0x14;
    quarter = (f32)(o->context_duration * 0.5) * 0.5f;
    limit = g_942e48 * o->context_duration;
    if (!(timer < limit))
      return;
    if (quarter > timer) {
      f32 s = NuSinApprox(
          (i32)((1.0f - timer * (1.0f / quarter)) * 16384.0 + 32768.0) +
          0x4000);
      NuMtxPreRotateX(m, (i16)(i32)((s + 1.0) * -3640.0));
    }
    f32 s = NuSinApprox(0x4000 -
                        (i32)((1.0f - timer * (1.0f / quarter)) * -32768.0));
    FUN_00686340(m, (i16)(i32)((1.0f - (s + 1.0f) * 0.5f) *
                               (((i32)g_943438 << 16) / 360)));
  } else {
    f32 s = NuSinApprox(
        0x4000 -
        (i32)((1.0f - o->context_timer / o->context_duration) * -32768.0));
    NuMtxPreRotateY(m, (i32)((1.0 - (s + 1.0) * 0.5) * 32768.0));
  }
}

struct TurnView {
  char pad0[0x246];
  u16 u246;
  char pad248[0x9db - 0x248];
  u8 b9db;
  char pad9dc[0x112c - 0x9dc];
  f32 *p112c;
  char pad1130[0x1310 - 0x1130];
  u32 f1310;
};
extern TurnView *Player[];
i32 RotDiff(u16 current, u16 target);

// FUNCTION: LEGOBATMAN 0x004bdb80
static void IsTurnRequested(JObj *object, u16 input_angle, i32 *turn,
                            i32 finish_turn) {
  if (object == (JObj *)Player[0] || object == (JObj *)Player[1]) {
    f32 waggle = object->pad->waggle_magnitude;
    f32 magnitude;
    *(u32 *)&magnitude = *(u32 *)&waggle & 0x7fffffff;
    if (magnitude > 0.25f) {
      return;
    }
  }
  if (abs(RotDiff(object->movement_angle, input_angle)) < 0x71c7) {
    return;
  }
  *turn = 1;
  if (object->character_context == 0x36) {
    if (finish_turn == 0) {
      *turn = 0;
    }
    object->flags_1310 |= 0x10;
  }
}

struct nugspline_s;
i32 UnderPlayerControl(GameObject_s *object);
struct TurnAreaSplines {
  char pad0[0x40];
  nugspline_s *outside; // 0x40
  nugspline_s *inside;  // 0x44
};
struct TurnWorldView {
  char pad0[0x2b08];
  TurnAreaSplines *splines; // 0x2b08
};
i32 OutSideSplineArea(nuvec_s *position, nugspline_s *spline, nuvec_s *edge_end,
                      nuvec_s *edge_start, i32 inside);
struct Obj631c70;
void FUN_00631c70(Obj631c70 *obj);
struct Obj0065c530;
i32 Unk_0065c500(char *obj);
void FUN_0065c530(Obj0065c530 *obj);
// GLOBAL: LEGOBATMAN 0x00acd80c
extern i32 g_unk00acd80c;

// FUNCTION: LEGOBATMAN 0x004bdc20
void FUN_004bdc20(JObj *object, i32 mode, JPad *pad) {
  if (object->character_context == 0x2a) {
    f32 half = object->context_duration * 0.5f;
    f32 quarter = half * 0.5f;
    f32 three_quarter = half + quarter;
    if (object->flags_1310 & 0x10) {
      f32 lean = object->lean_angle_1306 * (1.0 / 16384.0);
      object->context_timer = object->context_duration - lean * quarter;
      object->flags_1310 &= ~0x10;
    }
    object->context_timer -= FRAMETIME;
    if (object->context_timer <= 0.0f) {
      i32 outside = OutSideSplineArea(
          &object->collision_position,
          ((TurnWorldView *)WORLD)->splines->outside, 0, 0, 0);
      i32 inside =
          OutSideSplineArea(&object->collision_position,
                            ((TurnWorldView *)WORLD)->splines->inside, 0, 0, 1);
      if (outside != 0 || inside != 0) {
        object->context_timer = FRAMETIME;
        return;
      }
      object->character_context = 0xff;
      FUN_00631c70((Obj631c70 *)object);
      return;
    }
    if (!(object->character_data->game_character->unknown_bc > 0.0f)) {
      return;
    }
    if (object->context_timer >= three_quarter) {
      f32 phase = object->context_timer - three_quarter;
      object->lean_angle_1306 =
          (i32)((1.0f - (1.0f / quarter) * phase) * 16384.0);
      return;
    }
    if (object->context_timer >= half) {
      f32 phase = object->context_timer - half;
      object->lean_angle_1306 =
          (i32)(NuSinApprox((i32)((1.0f - (1.0f / quarter) * phase) * 16384.0 +
                                  49152.0) +
                            0x4000) *
                    20024.0 +
                16384.0);
    }
  } else {
    if (object->character_context != 0xff &&
        Unk_0065c500((char *)object) == 0 &&
        object->character_context != 0x36) {
      return;
    }
    JObj *other;
    if (object->flags_1fc & 0x80) {
      other = (JObj *)GetOtherActivePlayer((struct gameobject_s *)object);
    } else {
      other = 0;
    }
    i32 finish_turn = object->character_context == 0x36 &&
                      object->lean_angle_1306 >= 0 &&
                      object->lean_angle_1306 <= 0x4000;
    if ((object->flags_1fc & 0x80) && object->f11e4 <= 0.0f &&
        object->in_narrow_socket) {
      if ((object->character_context != 0x36 || finish_turn) && other != 0 &&
          other->in_narrow_socket) {
        if (FUN_00419f90((GameObject_s *)object) !=
            FUN_00419f90((GameObject_s *)other)) {
          if (other->character_context == 0x2a &&
              other->context_timer >= other->context_duration * 0.75f) {
            return;
          }
          Jump_StartSfx((SfxView *)object);
          return;
        }
      }
    }
    if (object->in_narrow_socket && other != 0 &&
        (FUN_00631c30((Unk631c30Obj *)other) != 0 ||
         other->character_context == 0x36 ||
         other->character_context == 0x3a)) {
      return;
    }
    i32 turn = 0;
    if ((object->flags_1310 & 8) == 0 &&
        (mode == 0 || object->character_context != 0xff)) {
      if ((object->flags_1414 & 2) == 0 &&
          UnderPlayerControl((GameObject_s *)object) == 0) {
        return;
      }
      if (!(pad->input_magnitude > 0.0f)) {
        return;
      }
      u16 input_angle = GamePad_InputAngle((GameObject_s *)object, pad);
      if (object->in_narrow_socket) {
        if (object->f11e4 <= 0.0f) {
          u16 heading = object->sock_heading;
          if (abs(RotDiff(heading, object->facing_angle)) <= 0x4000) {
            if (abs(RotDiff(heading, input_angle)) > 0x6000) {
              turn = 1;
            }
          } else if (abs(RotDiff(heading, input_angle)) < 0x2000) {
            turn = 1;
          }
        }
        IsTurnRequested(object, input_angle, &turn, finish_turn);
      } else {
        IsTurnRequested(object, input_angle, &turn, finish_turn);
      }
      if (turn == 0) {
        return;
      }
      if (object->character_context != 0x36 && g_unk00acd80c == 0) {
        return;
      }
    }
    if (object->character_context == 0x4b) {
      if (Unk_0065c500((char *)object) != 0) {
        FUN_0065c530((Obj0065c530 *)object);
      }
    } else {
      Jump_StartSfx((SfxView *)object);
    }
  }
}

struct JHeld {
  u32 pad0[5];
  u32 flags_14; // 0x14
};

// FUNCTION: LEGOBATMAN 0x004be180
void FUN_004be180(JObj *object, numtx_s *m) {
  switch ((i8)object->character_context) {
  case 0x36: {
    if (!(object->character_data->game_character->flags_14c & 0x8000)) {
      return;
    }
    f32 sign;
    if (object->context_flags & 0x200) {
      sign = 1.0f;
    } else {
      sign = (-1.0f);
    }
    f32 s = NuSinApprox(0x4000 - (i32)((1.0f - object->context_timer /
                                                   object->context_duration) *
                                       -32768.0));
    i32 a = (i32)((1.0 - (s + 1.0) * 0.5) * -65536.0);
    s = NuSinApprox(0x4000 - a);
    FUN_00686340(m, (i32)((1.0 - s) * 0.5 * (sign * 16384.0)));
    return;
  }
  case 0x2a:
    Jump_ContextSway(object, m);
    return;
  case 0x4b: {
    if (object->context_phase != 2) {
      return;
    }
    f32 t = 1.0f - object->f988;
    f32 s1 = NuSinApprox(0x4000 - (i32)(t * -32768.0));
    i32 a = (i32)((1.0 - (s1 + 1.0) * 0.5) * 32768.0);
    NuMtxPreRotateY(m, a);
    f32 u = t;
    f32 mag = NuFabs(NuSinApprox(0x4000 - (i32)(u * -32768.0)));
    FUN_00686340(m, (i32)((1.0 - mag) * 5461.0));
    return;
  }
  case 0x3a: {
    f64 t = 1.0f - object->context_timer / object->context_duration;
    i32 a;
    if (object->character_data->game_character->flags_14c & 0x8000) {
      f32 s = NuSinApprox(0x4000 - (i32)(t * -65536.0));
      a = (i32)((1.0 - s) * 0.5 * 16384.0);
    } else {
      f32 s = NuSinApprox(0x4000 - (i32)(t * -32768.0));
      a = (i32)((1.0 - (s + 1.0) * 0.5) * 65536.0);
    }
    if (object->context_phase == 0) {
      FUN_00686340(m, a);
    } else {
      FUN_00686340(m, -a);
    }
    return;
  }
  case 0x4e:
    if (object->held != 0 && (object->held->flags_14 & 0x40) &&
        object->character_context == 0x4e && object->b9dd == 5) {
      NuMtxPreRotateY(m, 0x8000);
    }
    return;
  case 0x45:
    NuMtxPreRotateY(m, object->w9cc);
    return;
  }
}

f32 SeekValF(f32 current, f32 target, f32 rate);

struct Unk4be500Obj {
  char pad0[0x9db];
  i8 b9db;
  char pad9dc[0x112c - 0x9dc];
  f32 **p112c;
  char pad1130[0x1258 - 0x1130];
  f32 f1258;
  char pad125c[0x1314 - 0x125c];
  u8 b1314[4];
};

// FUNCTION: LEGOBATMAN 0x004be500
static void FUN_004be500(GameObject_s *go) {
  JObj *object = (JObj *)go;
  JPad *pad = object->pad;
  f32 speed;
  i32 i;
  if (object->character_context == 0x70) {
    speed = 1.0f;
  } else {
    speed = FUN_004ba060(go, pad->input_magnitude);
    if (speed > 1.0f) {
      speed = 1.0f;
    }
  }
  speed = speed * 0.75 + 0.75;
  if (object->character_context == 0x70) {
    speed = speed * 1.75;
  }
  object->thrust_effect_scale =
      SeekValF(object->thrust_effect_scale, speed,
               object->thrust_effect_scale < speed ? 8.0f : 3.0f);
  for (i = 0; i < 4; ++i) {
    object->effect_noise[i] = (u8)(qrand() >> 8);
  }
}

// FUNCTION: LEGOBATMAN 0x004be600
void StartLaunch(GameObject_s *go) {
  JObj *object = (JObj *)go;
  if (object->character_context == 0x2c) {
    return;
  }
  Player_ClearContext(go, 1);
  Player_ResetContexts(go);
  object->character_context = 0x2c;
  object->context_phase = 0;
  object->launch_origin = object->ai_update_position = object->position;
}

extern f32 FRAMETIME;
f32 FUN_004b87f0(char *p);

// FUNCTION: LEGOBATMAN 0x004be680
static void FUN_004be680(GameObject_s *go) {
  JObj *object = (JObj *)go;
  f32 hover;
  if (object->character_context != 0x2c) {
    return;
  }
  hover = FUN_004b87f0((char *)go);
  if (hover == 2000000.0) {
    hover = 0.0f;
  }
  object->movement_mode = 0;
  switch (object->context_phase) {
  case 0:
    if (object->position.y >= hover) {
      object->context_phase = 1;
    } else {
      *(u16 *)&object->pad244 = 0xc000;
      *(u16 *)&object->pad248[0] = 0;
      object->velocity_x = object->velocity_y = 0.0f;
      object->velocity_z =
          (f32)(object->character_data->game_character->run_speed * 0.5);
      break;
    }
  case 1:
    *(u16 *)&object->pad244 = TurnRot(*(u16 *)&object->pad244, 0, 0x10000, 0);
    *(u16 *)&object->pad248[0] = 0;
    object->velocity_x = object->velocity_y = 0.0f;
    object->velocity_z =
        (f32)(object->character_data->game_character->run_speed * 0.5);
    if (*(u16 *)&object->pad244 == 0) {
      object->context_phase = 2;
      object->ai_update_position.y = object->position.y;
      object->context_timer = 0.0f;
    }
    break;
  case 2: {
    f32 time;
    object->context_timer += FRAMETIME;
    time = object->context_timer;
    if (time >= 1.0f) {
      object->character_context = 0xff;
      time = 1.0f;
    }
    object->velocity_y = object->velocity_x = 0.0f;
    *(u16 *)&object->pad248[0] = *(u16 *)&object->pad244 = 0;
    object->velocity_z =
        (f32)((1.0 - time) *
                  ((f64)object->character_data->game_character->run_speed *
                   0.5) +
              (f64)time * object->character_data->game_character->run_speed);
    time =
        (f32)(1.0 -
              (1.0 + (f64)NuSinApprox(0x4000 - (i32)(time * -32768.0))) * 0.5);
    object->position.y =
        (1.0f - time) * object->ai_update_position.y + time * hover;
    break;
  }
  default:
    object->character_context = 0xff;
    break;
  }
  NuVecRotateX((nuvec_s *)&object->velocity_x, (nuvec_s *)&object->velocity_x,
               *(u16 *)&object->pad244);
  NuVecRotateY((nuvec_s *)&object->velocity_x, (nuvec_s *)&object->velocity_x,
               object->movement_angle);
}

struct Unk4be910Vec {
  f32 x, y, z;
};
struct CHEAT_s;
extern f32 FRAMETIME;
extern f32 *_AnimPlaying(void *packet, i32 anim, i32 target, i32 source);
extern f32 _AnimDuration(i32 a, i32 b, f32 c, f32 d, i32 e);
extern GameObject_s *PlayerIdToGameObj(i32 id);
extern i32 Cheat_IsOn(CHEAT_s *cheat);
extern void Arcade_Kill(i32 player_index, i32 killed_player);
extern i32 FUN_0048dc20(void);
extern void FUN_0043de90(char *o, i32 a, i32 b, i32 c, f32 d, i32 e, i32 f,
                         f32 g);
extern void FUN_005dd5a0(GameObject_s *p, Unk4be910Vec *pos, i32 a, f32 r,
                         Unk4be910Vec *lo, Unk4be910Vec *hi, i32 b, i32 c,
                         i32 d);
extern void AddPickups(i32 type, i32 a, i32 b, i32 c, Unk4be910Vec *pos,
                       Unk4be910Vec *vel, f32 f1, i32 d, f32 f2, f32 f3,
                       GameObject_s *obj, i32 e, i32 f);
extern i32 BonusArea;
extern i32 g_unk00ad1178;
extern f32 g_unk00851120;
extern u32 *g_unk00942cb0;
extern CHEAT_s g_937030;

struct Unk4be910Config {
  i32 pad0;
  u8 flags; // 0x4
};
struct Unk4be910Model {
  i32 pad0[2];
  Unk4be910Config **animation_configs; // 0x8
  void **model_data_b;                 // 0xc
};
struct Unk4be910GameChar {
  char pad0[0x1d8];
  u16 coin_value; // 0x1d8
};
struct Unk4be910CharData {
  char pad0[0x24];
  Unk4be910GameChar *game_character; // 0x24
};
struct Unk4be910Obj {
  char pad0[0x8];
  char anim_packet[0x48];            // 0x8
  Unk4be910Model *character_model;   // 0x50
  Unk4be910CharData *character_data; // 0x54
  char pad58[0x80 - 0x58];
  Unk4be910Vec collision_position; // 0x80
  char pad8c[0x1dc - 0x8c];
  f32 radius; // 0x1dc
  char pad1e0[0x24c - 0x1e0];
  i8 player_index; // 0x24c
  i8 ground_flags; // 0x24d
  char pad24e[0x988 - 0x24e];
  f32 context_hover_target_y; // 0x988
  f32 context_timer;          // 0x98c
  char pad990[0x998 - 0x990];
  f32 context_duration; // 0x998
  char pad99c[0x9d0 - 0x99c];
  i16 context_animation; // 0x9d0
  char pad9d2[0x9d9 - 0x9d2];
  u8 context_phase; // 0x9d9
  u8 pad9da;
  i8 character_context; // 0x9db
  char pad9dc[0x9e2 - 0x9dc];
  i8 hit_variant; // 0x9e2
  char pad9e3[0x1290 - 0x9e3];
  f32 reset_velocity_y; // 0x1290
  char pad1294[0x1310 - 0x1294];
  u32 flags_1310; // 0x1310
  char pad1314[0x1564 - 0x1314];
  f32 terrain_impact_speed; // 0x1564
  char pad1568[0x15b0 - 0x1568];
  i16 id; // 0x15b0
  char pad15b2[0x15c0 - 0x15b2];
  u8 contact_count; // 0x15c0
  char pad15c1[0x162c - 0x15c1];
  i16 w162c; // 0x162c
};

// FUNCTION: LEGOBATMAN 0x004be910
void FUN_004be910(GameObject_s *obj) {
  Unk4be910Obj *object = (Unk4be910Obj *)obj;
  i32 active = 0;
  i32 mode = 0;
  i32 coins;
  i32 hearts;
  i16 animation = object->context_animation;
  f32 timer;
  if (animation != -1) {
    if (object->character_model->model_data_b[animation] == 0 ||
        _AnimPlaying(object->anim_packet, animation, 1, 0) != 0) {
      active = 1;
    }
  }
  switch (object->character_context) {
  case 0x5f:
    if (!active) {
      break;
    }
    timer = object->context_timer + FRAMETIME;
    object->context_timer = timer;
    if (timer >= object->context_duration) {
      mode = 2;
    } else if (timer > 0.5f) {
      if (object->reset_velocity_y < 0.0f && object->ground_flags != 0) {
        mode = 2;
      } else if (object->contact_count != 0 &&
                 object->terrain_impact_speed >
                     (timer / object->context_duration * -0.8f) + 0.8f) {
        mode = 2;
        GameObject_s *p = PlayerIdToGameObj(object->hit_variant);
        if (p != 0) {
          Unk4be910Vec *pos = &object->collision_position;
          f32 r = object->radius * 1.5;
          Unk4be910Vec lo, hi;
          lo.x = pos->x - r;
          lo.z = object->collision_position.z - r;
          hi.x = pos->x + r;
          hi.z = object->collision_position.z + r;
          lo.y = object->collision_position.y - r;
          hi.y = object->collision_position.y + r;
          FUN_005dd5a0(p, pos, 1, r, &lo, &hi, 0, 6, 0);
        }
      }
    }
    if (mode != 0 && g_unk00ad1178 != 0 &&
        (object->hit_variant == 0 || object->hit_variant == 1)) {
      Arcade_Kill(object->hit_variant, object->player_index);
    }
    break;
  case 0x5a:
    if (!active) {
      break;
    }
    timer = object->context_timer - FRAMETIME;
    object->context_timer = timer;
    if (!(timer <= 0.0f)) {
      break;
    }
    switch (object->context_phase) {
    case 0:
      animation = object->context_animation;
      object->flags_1310 |= 0x40000;
      if (g_unk00942cb0[animation * 2 + 1] & 0x20) {
        mode = 1;
        break;
      }
      if (animation == 0x3d) {
        object->character_context = -1;
        break;
      }
      if (animation == 0xa7) {
        object->context_animation = 0xaa;
      } else if (animation == 0xa8) {
        object->context_animation = 0xab;
      } else if (animation == 0xa9) {
        object->context_animation = 0xac;
      } else {
        object->context_animation = object->w162c;
      }
      if (object->character_model->model_data_b[object->context_animation] ==
          0) {
        object->character_context = -1;
        break;
      }
      object->context_phase = 1;
      if (object->character_model->model_data_b[object->context_animation] !=
              0 &&
          (object->character_model->animation_configs[object->context_animation]
               ->flags &
           2) == 0) {
        object->context_timer =
            _AnimDuration(object->id, object->context_animation, 0.0f, 0.0f, 1);
      } else {
        object->context_timer = object->context_hover_target_y;
      }
      break;
    case 1:
      object->character_context = -1;
      break;
    }
    break;
  case 0x15:
    if (!active) {
      break;
    }
    timer = object->context_timer - FRAMETIME;
    object->context_timer = timer;
    if (object->context_timer <= 0.0f) {
      object->character_context = -1;
    }
    break;
  }
  if (mode == 0) {
    return;
  }
  FUN_0043de90((char *)obj, -1, -1, 1, 0.0f, mode == 2, 0, 0.0f);
  KillGameObject(obj, 2, 0);
  coins = 0;
  if (object->player_index != -1) {
    return;
  }
  if (BonusArea != 0) {
    coins = object->character_data->game_character->coin_value;
  } else if (Cheat_IsOn(&g_937030) != 0) {
    coins = 350;
  }
  hearts = FUN_0048dc20();
  if (coins > 0 || hearts != 0) {
    AddPickups(coins, hearts, 0, 0, &object->collision_position, 0, 2.0f, -1,
               1.0f, 2000000.0f, 0, BonusArea == 0 && coins < 2500,
               BonusArea != 0);
  }
}

struct Unk004bf280Ref {
  char pad0[0x24];
  struct Unk004bf280Ext *ext;
};
struct Unk004bf280Ext {
  char pad0[0x13c];
  u32 f13c;
};
struct Obj005dfb50;
struct Unk004bf280View {
  char pad0[0x54];
  Unk004bf280Ref *p54;
  char pad58[0x24c - 0x58];
  u8 b24c;
  char pad24d[0x9db - 0x24d];
  signed char b9db;
  char pad9dc[0x140c - 0x9dc];
  u32 f140c;
};
struct Unk0042f410Obj;
i32 FUN_0042f410(Unk0042f410Obj *o);
i32 CannotKill(struct Obj005dfb50 *obj);

struct CInfoEntry {
  char pad0[8];
  u64 flags;
};
extern CInfoEntry *CInfo;
struct Unk4bf140Lim {
  char pad0[0x13c];
  u32 f13c;
  char pad140[4];
  u32 f144;
};
struct Unk4bf140Mid {
  char pad0[4];
  u8 f4;
  char pad5[0x24 - 5];
  Unk4bf140Lim *p24;
};
struct Unk4bf140Obj {
  char pad0[0x50];
  char *p50;
  Unk4bf140Mid *p54;
  char pad58[0x1fc - 0x58];
  u32 f1fc;
  char pad200[0x24c - 0x200];
  u8 b24c;
  u8 b24d;
  char pad24e[0x257 - 0x24e];
  u8 b257;
  char pad258[0x9db - 0x258];
  u8 b9db;
  char pad9dc[0x140c - 0x9dc];
  u32 f140c;
};

struct HINT_s;
struct GIZAIMESSAGESYS_s;
struct GIZAIMESSAGE_s;
struct Unk4bee60Msg {
  u8 pad0[0x28];
  f32 value; // 0x28
};
extern GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys,
                                         char const *name,
                                         GIZAIMESSAGE_s *message);
extern GIZAIMESSAGESYS_s *gizaimessagesys;
struct Unk4bee60Held {
  u8 pad0[0x257];
  u8 dead; // 0x257
};
struct Unk4bee60Sub {
  u8 pad0[0xe4];
  Unk4bee60Held *held; // 0xe4
};
struct Unk4bee60Data {
  u8 pad0[0x148];
  u32 f148;
  u8 pad14c[0x22b - 0x14c];
  u8 b22b;
};
struct Unk4bee60CharData {
  u8 pad0[0x24];
  Unk4bee60Data *game_character; // 0x24
};
struct Unk4bee60Obj {
  u8 pad0[4];
  Unk4bee60Sub *p4; // 0x04
  u8 pad8[0x54 - 8];
  Unk4bee60CharData *data; // 0x54
  u8 pad58[0x1fc - 0x58];
  u32 flags_1fc; // 0x1fc
  u8 pad200[0x374 - 0x200];
  void *ai_opponent; // 0x374
  u8 pad378[0x15b0 - 0x378];
  i16 id; // 0x15b0
};
// GLOBAL: LEGOBATMAN 0x00936454
extern i16 g_unk00936454;
// GLOBAL: LEGOBATMAN 0x009c61d4
extern u32 g_unk009c61d4;
extern i32 g_unk00aca574;
// GLOBAL: LEGOBATMAN 0x00aca58c
extern i32 g_unk00aca58c;

static __forceinline Unk4bee60Obj *Unk4bee60FindById(i16 id) {
  Unk4bee60Obj *found = 0;
  Unk4bee60Obj *p = (Unk4bee60Obj *)g_ab3960;
  if (p != 0 && p->id == id) {
    found = p;
  } else {
    p = (Unk4bee60Obj *)g_ab3964;
    if (p != 0 && p->id == id) {
      found = p;
    }
  }
  return found;
}

static __forceinline Unk4bee60Obj *Unk4bee60FindByFlag(u32 mask) {
  Unk4bee60Obj *p = (Unk4bee60Obj *)g_ab3960;
  if (p != 0 && (p->data->game_character->f148 & mask)) {
    return p;
  }
  p = (Unk4bee60Obj *)g_ab3964;
  if (p != 0 && (p->data->game_character->f148 & mask)) {
    return p;
  }
  return 0;
}

// STUB: LEGOBATMAN 0x004bee60
i32 Fire_UpdateHint(HINT_s *hint) {
  Unk4bee60Obj *p;
  switch (*(i16 *)hint) {
  case 0x1b6:
    p = Unk4bee60FindById(g_unk00936454);
    if (p != 0 && p->p4->held != 0 && (p->flags_1fc & 0x80) &&
        p->p4->held->dead == 0) {
      return 1;
    }
    break;
  case 0x1b8: {
    Unk4bee60Msg *msg = (Unk4bee60Msg *)CheckGizAIMessage(
        gizaimessagesys, "PlaySpecialThrowHint", 0);
    if (msg != 0 && msg->value != 0.0f) {
      return 1;
    }
    break;
  }
  case 0x19c:
    if (g_unk00aca574 == 0 && g_unk00aca58c != 0) {
      p = (Unk4bee60Obj *)g_ab3960;
      if (p != 0 && (p->flags_1fc & 0x80) && p->ai_opponent != 0 &&
          !(p->data->game_character->f148 & 0x200000)) {
        return 1;
      }
      p = (Unk4bee60Obj *)g_ab3964;
      if (p != 0 && (p->flags_1fc & 0x80) && p->ai_opponent != 0 &&
          !(p->data->game_character->f148 & 0x200000)) {
        return 1;
      }
    }
    break;
  case 0x1b2:
    p = Unk4bee60FindByFlag(0x4000000);
    if (p != 0 && (p->flags_1fc & 0x80) && (g_unk009c61d4 & 1)) {
      g_unk009c61d4 &= ~1;
      return 1;
    }
    break;
  case 0x1c0: {
    Unk4bee60Msg *msg = (Unk4bee60Msg *)CheckGizAIMessage(
        gizaimessagesys, "PlayJokerZapHint", 0);
    if (msg != 0 && msg->value != 0.0f) {
      p = (Unk4bee60Obj *)g_ab3960;
      if (p != 0 && p->data->game_character->b22b == 0xb) {
        return 1;
      }
      p = (Unk4bee60Obj *)g_ab3964;
      if (p != 0 && p->data->game_character->b22b == 0xb) {
        return 1;
      }
    }
    break;
  }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004bf140
static u32 FUN_004bf140(GameObject_s *go, GameObject_s *owner) {
  JObj *target = (JObj *)go;
  i8 context;
  JGameChar *data;
  if ((target->flags_1fc & 1) == 0 || (target->flags_1fc & 0x1000) == 0 ||
      target->dead != 0 || target->b24d == 0 ||
      (owner != NULL && go == owner) || target->player_index != 0xff ||
      (target->flags_140c & 0x80000000) != 0 ||
      CannotKill((Obj005dfb50 *)target) != 0 ||
      target->character_model->model_data_b->anim104 == NULL) {
    return 0;
  }
  context = target->character_context;
  if (context == 0x39 || context == 0x3c || context == 0x3b ||
      context == 0x17 || context == 0x41 || context == 0xf || context == 0x68 ||
      context == 0x47 || context == 0x46 || context == 0x6b ||
      context == 0x6c || (target->character_data->model_flags & 0x10) != 0) {
    return 0;
  }
  data = target->character_data->game_character;
  if ((data->flags_13c & 0x8000) != 0 || (CInfo[context].flags & 0x8000) != 0) {
    return 0;
  }
  return (data->flags_144 & 0x200000) == 0;
}

// FUNCTION: LEGOBATMAN 0x004bf280
static i32 Unk_004bf280(GameObject_s *go, GameObject_s *owner) {
  JObj *target = (JObj *)go;
  i8 context;
  u32 flags;
  if (!FUN_0042f410((Unk0042f410Obj *)target) ||
      (owner != NULL && go == owner) || target->player_index != 0xff ||
      (target->flags_140c & 0x80000000) != 0 ||
      CannotKill((Obj005dfb50 *)target) != 0) {
    return 0;
  }
  flags = target->character_data->game_character->flags_13c;
  if ((flags & 0x40) != 0) {
    return 0;
  }
  context = target->character_context;
  if (context == 0x3c || context == 0xf || context == 0x68 || context == 0x47 ||
      context == 0x46 || context == 0x6b || context == 0x6c) {
    return 0;
  }
  return (flags & 0x8000) == 0;
}

struct Unk43d5b0;
struct Unk_GameObject112c;
i32 DeactivatePlayer(GameObject_s *obj, f32 time, GameObject_s *by);
void FUN_0043d5b0(Unk43d5b0 *p);
i32 Techno_FindOperator(void *target, Unk_GameObject112c **pad,
                        GameObject_s **operator_object);
extern "C" f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                            f32 end_frame, i32 subtract_blend_out);
extern "C" i32 AddGameDebris(void *system, i32 type, nuvec_s *position);
void PlaySfx(char *name, struct nuvec_s *position);
void GameCam_HitJudder(void);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
i32 qrand(void);
// GLOBAL: LEGOBATMAN 0x00aca580
extern i32 g_unk00aca580;
// GLOBAL: LEGOBATMAN 0x009612e4
extern f32 Unk009612e4;
// GLOBAL: LEGOBATMAN 0x009cb0e4
extern i32 g_unk009cb0e4;
// GLOBAL: LEGOBATMAN 0x00ab3648
extern i32 g_unk00ab3648;
// GLOBAL: LEGOBATMAN 0x00ab364c
extern JObj *g_unk00ab364c;
// GLOBAL: LEGOBATMAN 0x00941774
extern i16 g_unk00941774[][8];

// FUNCTION: LEGOBATMAN 0x004bf320
static void FUN_004bf320(JObj *object) {
  if (object->character_context == 0x41) {
    if (AnimPlaying((ANIMPACKET_s *)((u8 *)object + 8),
                    object->context_animation, 1, 0) == 0) {
      return;
    }
    object->context_duration += FRAMETIME;
    object->context_timer -= FRAMETIME;
    if (object->context_timer <= 0.0f) {
      object->character_context = 0xff;
    }
    return;
  }
  if (*(u32 *)((u8 *)object + 0x1580) & 0x10) {
    if (object->takeover_source == 0 && !(object->flags_1fc & 0x80) &&
        Techno_FindOperator(object, 0, 0) == 0) {
      if (object->character_context != 0x3e &&
          object->character_context != 0x2b &&
          object->character_context != 0x4b) {
        if (object->character_context == 0x17) {
          object->context_timer = 1000000000.0f;
        } else {
          DeactivatePlayer((GameObject_s *)object, 1000000000.0f, 0);
        }
      }
    } else if (object->character_context == 0x17) {
      FUN_0043d5b0((Unk43d5b0 *)object);
    }
  }
  if (object->character_context != 0x17) {
    return;
  }
  f32 *playing = 0;
  if (((void **)object->character_model
           ->model_data_b)[object->context_animation] != 0) {
    playing = AnimPlaying((ANIMPACKET_s *)((u8 *)object + 8),
                          object->context_animation, 1, 0);
    if (playing == 0) {
      return;
    }
  }
  object->context_duration += FRAMETIME;
  if (playing != 0) {
    if (object->context_animation == 0x81) {
      f64 elapsed = object->context_duration;
      if (AnimDuration(object->id, 0x81, 0.0f, 0.0f, 1) <= elapsed) {
        if (object->character_model->model_data_b->anim104 == 0) {
          FUN_0043d5b0((Unk43d5b0 *)object);
          return;
        }
        object->context_animation = 0x41;
        if (object->context_timer != 1000000000.0) {
          object->context_timer -= object->context_duration;
        }
        object->context_duration = 0.0f;
      }
    } else if (!((*(u8 ***)((u8 *)object->character_model +
                            8))[object->context_animation][4] &
                 2)) {
      f64 elapsed = object->context_duration;
      if (AnimDuration(object->id, object->context_animation, 0.0f, 0.0f, 1) <=
              elapsed &&
          g_unk00aca580 == 0) {
        FUN_0043d5b0((Unk43d5b0 *)object);
        return;
      }
    }
  }
  if (object->context_timer != 1000000000.0 &&
      object->context_duration > object->context_timer) {
    FUN_0043d5b0((Unk43d5b0 *)object);
  }
  if (!(object->f988 > 0.0f)) {
    return;
  }
  object->f988 -= FRAMETIME;
  if (!(object->f988 <= 0.0f)) {
    return;
  }
  f32 range;
  f32 duration;
  i32 kind;
  if (object->b9df == 2) {
    kind = 2;
    range = 3.0f;
    duration = Unk009612e4;
  } else {
    if (g_unk009cb0e4 == 0 || object->b9df != 1) {
      return;
    }
    kind = 1;
    range = 1.0f;
    duration = 5.0f;
  }
  range *= range;
  i32 count = 0;
  JObj *targets[10];
  JObj *candidate = g_unk00ab364c;
  for (i32 i = 0; i < g_unk00ab3648 && count < 10; ++i, ++candidate) {
    if (kind == 1) {
      if (!FUN_004bf140((GameObject_s *)candidate, (GameObject_s *)object)) {
        continue;
      }
    } else if (kind == 2) {
      if (!Unk_004bf280((GameObject_s *)candidate, (GameObject_s *)object)) {
        continue;
      }
    } else {
      continue;
    }
    if (NuVecDistSqr(&candidate->collision_position,
                     &object->collision_position, 0) < range) {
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
  JObj *target = targets[selected];
  if (DeactivatePlayer((GameObject_s *)target, duration, 0)) {
    target->b9df = (u8)kind;
    ((Unk4bd420Bits *)&target->context_flags)->bit9 =
        ((Unk4bd420Bits *)&object->context_flags)->bit9;
    if (target->b9df == 2) {
      PlaySfx("R2Zap", &object->collision_position);
      AddGameDebris(
          WORLD->p138,
          g_unk00941774[((Unk4bd420Bits *)&target->context_flags)->bit9 ? 0 : 2]
                       [0],
          &target->collision_position);
      GameCam_HitJudder();
    }
    target->f988 =
        (f32)(qrand() * (f64)(1.0f / 65535.0f) * (f64)0.3f + (f64)0.2f);
  }
}

// Keeps FUN_004bf320 alive and static until its callers (0x004d7ae0 and
// others) are in this file.
void Unk_InlineUser_004bf320(JObj *a, JObj *b) {
  FUN_004bf320(a);
  FUN_004bf320(b);
}

struct Unk4bf8c0Obj {
  char pad0[0x9a8];
  void *f9a8;
  char pad1[0x9db - 0x9ac];
  u8 b9db;
  char pad2[0x1310 - 0x9dc];
  u32 f1310;
};
i32 KillGameObject(void *obj, i32 a, i32 b);

// FUNCTION: LEGOBATMAN 0x004bf8c0
void FUN_004bf8c0(Unk4bf8c0Obj *o) {
  if (o->f9a8 && (o->f1310 & 4)) {
    KillGameObject(o->f9a8, 2, 0);
    o->f9a8 = 0;
  }
  u8 c = o->b9db;
  if (c == 0x39 || c == 0x38) {
    o->f9a8 = 0;
    o->b9db = 0xff;
  }
  o->f1310 &= ~4;
}

struct Unk4bfe50Cls {
  char pad0[0x138];
  i32 f138;
};
struct Unk4bfe50Mid {
  char pad0[0xc];
  Unk4bfe50Cls *p0c;
};
struct Unk4bfe50Obj {
  char pad0[0x50];
  Unk4bfe50Mid *p50;
  char pad1[0x98c - 0x54];
  f32 f98c;
  char pad2[0x9a8 - 0x990];
  void *f9a8;
  char pad3[0x9d0 - 0x9ac];
  i16 s9d0;
  char pad4[0x9db - 0x9d2];
  u8 b9db;
  char pad5[0x9e4 - 0x9dc];
  u32 f9e4;
  char pad6[0x1310 - 0x9e8];
  u32 f1310;
  char pad7[0x15b0 - 0x1314];
  i16 s15b0;
};
extern f32 _AnimDuration(i32 a, i32 b, f32 c, f32 d, i32 e);

extern "C" f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                            f32 end_frame, i32 subtract_blend_out);

// FUNCTION: LEGOBATMAN 0x004bf930
void FUN_004bf930(char *o, i32 v) {
  if (*(u8 *)(o + 0x9db) != 0xff)
    return;
  *(u8 *)(o + 0x9db) = 0x38;
  *(u16 *)(o + 0x9d0) = 0x64;
  if (*(i32 *)(*(char **)(*(char **)(o + 0x50) + 0xc) + 0x190) != 0) {
    *(f32 *)(o + 0x998) =
        AnimDuration(*(i16 *)(o + 0x15b0), 0x64, 0.0f, 0.0f, 1);
  } else {
    *(f32 *)(o + 0x998) = g_unk00851120;
  }
  *(f32 *)(o + 0x98c) = 0.0f;
  *(u32 *)(o + 0x1310) &= ~4u;
  *(u32 *)(o + 0x9e4) &= ~0x40u;
  *(i32 *)(o + 0x9a8) = v;
  *(i32 *)(o + 0x9ac) = 0;
  *(i32 *)(o + 0x9b0) = 0;
  *(i32 *)(o + 0x11b4) = 0;
}

extern f32 *_AnimPlaying(void *packet, i32 anim, i32 target, i32 source);
extern f32 _AnimListFrame(void *model, i32 anim, i32 frame);
extern f32 FRAMETIME;

extern i32 g_unk00ac7454;
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 b,
              i32 c, i32 d);

// FUNCTION: LEGOBATMAN 0x004bfa00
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
    start = _AnimListFrame(*(void **)(o + 0x50), *(i16 *)(o + 0x9d0), 1);
    if (!(start >= 1.0f)) {
      return;
    }
    if (!(*frame >= start)) {
      return;
    }
    end = _AnimListFrame(*(void **)(o + 0x50), *(i16 *)(o + 0x9d0), 2);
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
    ObjHitObj(go, (GameObject_s *)target, 2, 0, 0, 1);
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

// FUNCTION: LEGOBATMAN 0x004bfd50
static void BeastCrushCode(JObj *object) {
  f32 *frame;
  f32 event;
  if (object->character_context != 0x3f) {
    return;
  }
  object->context_timer -= FRAMETIME;
  if (object->context_timer <= 0.0f) {
    object->character_context = 0xff;
    if ((object->context_flags & 0x40) != 0) {
      return;
    }
  } else {
    frame = AnimPlaying((ANIMPACKET_s *)((u8 *)object + 8),
                        object->context_animation, 1, 0);
    if (frame == NULL) {
      return;
    }
    event = AnimListFrame((CHARACTERMODEL_s *)object->character_model,
                          object->context_animation, 0);
    if (!(event >= 1.0f && *frame >= event)) {
      return;
    }
  }
  if (object->force_target != NULL) {
    KillGameObject((GameObject_s *)object->force_target, 2, 0);
  }
  object->flags_1310 &= ~4;
  object->context_flags |= 0x40;
}

// FUNCTION: LEGOBATMAN 0x004bfe50
void FUN_004bfe50(Unk4bfe50Obj *o) {
  o->b9db = 0xff;
  if (o->f9a8 && (o->f1310 & 4)) {
    o->s9d0 = 0x4e;
    if (o->p50->p0c->f138) {
      o->b9db = 0x3f;
      o->f98c = _AnimDuration(o->s15b0, 0x4e, 0.0f, 0.0f, 1);
      o->f9e4 &= ~0x40;
    }
  }
}

// GLOBAL: LEGOBATMAN 0x009cb0d4
extern i32 g_unk009cb0d4;
// GLOBAL: LEGOBATMAN 0x009cb06c
extern i32 g_unk009cb06c;
// GLOBAL: LEGOBATMAN 0x00942e54
extern i32 g_unk00942e54;
// GLOBAL: LEGOBATMAN 0x00965610
extern i32 g_unk00965610;
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 g_unk00aca574;
f32 PushingTowardsAngle(u16 input_angle, u16 direction);
i32 FUN_0062f510(char *player, char *target, u32 flags, i32 type);
u32 FUN_0062f2e0(i32 idx, u32 mask);
i32 SpecialMove_VictimIgnoreAttacks(char *obj);

// FUNCTION: LEGOBATMAN 0x004bfee0
JObj *FUN_004bfee0(JObj *object, f32 range, f32 extra_radius,
                   i32 allow_untargeted, i32 mode, i32 player_filter) {
  f32 range_squared = range * range;
  if (g_unk00aca8f8 != 0) {
    return 0;
  }
  i32 ignore_ai = g_unk009cb0d4;
  g_unk009cb0d4 = 0;
  u16 heading;
  if (object->pad->input_magnitude > 0.0f) {
    heading = GamePad_InputAngle((GameObject_s *)object, object->pad);
  } else {
    heading = object->facing_angle;
  }
  nuvec_s forward;
  NuVecRotateY(&forward, &v001, heading);
  f32 nearest_distance = 1.0e8f;
  g_unk009cb06c = 0;
  JObj *nearest = 0;
  i32 nearest_flag = 0;
  JObj *target = g_unk00ab364c;
  for (i32 i = 0; i < g_unk00ab3648; ++i, ++target) {
    if (g_unk00942e54 != 0 && !(object->flags_1fc & 0x80) &&
        object->ai_opponent != 0 && object->ai_opponent->owner != 0) {
      i = g_unk00ab3648;
      target = object->ai_opponent->owner;
    }
    if (target == object || !(target->flags_1fc & 1) ||
        !(target->flags_1fc & 0x1000) || target->dead != 0 ||
        object->collision_max_y < target->unknown_17c) {
      continue;
    }
    switch (player_filter) {
    case 2:
      if (target->player_index == 0xff) {
        continue;
      }
      break;
    case 1:
      if (target->player_index != 0xff) {
        continue;
      }
      break;
    }
    i8 context = target->character_context;
    if (context == 0x17) {
      if (*((u8 *)target + 0x15c7) == 0 ||
          (target->character_data->game_character->flags_13c & 0x40) != 0) {
        continue;
      }
    }
    if ((CInfo[context].flags & 0x8000) != 0 || context == 0x3b ||
        context == 0x39 || context == 0x3c) {
      continue;
    }
    if (target->character_context == 0 &&
        (target->b9df == 4 || target->b9df == 3)) {
      continue;
    }
    if (context == 0xe || context == 0xd || context == 0x47 ||
        context == 0x35 || context == 0x46 || context == 0x6b ||
        context == 0x6c) {
      continue;
    }
    if (context == 0x3d &&
        (object->character_data->game_character->flags_13c & 0x1000) != 0) {
      continue;
    }
    if ((target->character_data->game_character->flags_13c & 0x8000) != 0 ||
        (object->takeover_source != 0 && target == object->takeover_source) ||
        SpecialMove_VictimIgnoreAttacks((char *)target) != 0) {
      continue;
    }
    if (!(object->flags_1f8 & 0x10000) && !(target->flags_1f8 & 0x10000) &&
        !(object->flags_1fc & 0x80) &&
        !((object->flags_1f8 ^ target->flags_1f8) & 5)) {
      continue;
    }
    if (mode != 0) {
      if (target->character_context == 0x5f ||
          target->character_context == 0x60) {
        continue;
      }
      if (target->character_context == 0x5a && !(object->flags_1fc & 0x80)) {
        continue;
      }
      if (target->character_context == 0x17 && *((u8 *)target + 0x15c6) == 0) {
        continue;
      }
      if (object->player_index != 0xff) {
        if (!(object->flags_1fc & 0x80) && target->player_index != 0xff) {
          continue;
        }
        if (target->player_index != 0xff) {
          if (!((object->flags_1f8 ^ target->flags_1f8) & 1) &&
              (object->ai_opponent != 0 || target->ai_opponent != 0)) {
            continue;
          }
          if (g_unk00965618 == 0 && !(object->flags_1414 & 0x4000) &&
              (target->flags_1414 & 0x4000)) {
            i32 move = FUN_0062f510((char *)object, (char *)target, 0, 0);
            if (move == -1 || FUN_0062f2e0(move, 1) == 0) {
              continue;
            }
          }
        } else if (*(f32 *)((u8 *)target + 0x135c) == 0.0f &&
                   !(*(u32 *)(WORLD->p12c + 0x64) & 0x1000200) &&
                   !(target->flags_1f8 & 0x10005)) {
          continue;
        }
      }
      if ((target->character_data->model_flags & 0x2000) &&
          g_unk00aca574 == 0) {
        continue;
      }
      if ((target->character_data->game_character->flags_13c & 0x40) &&
          !(target->flags_1fc & 0x80)) {
        continue;
      }
    }
    if (!(allow_untargeted != 0 &&
          (ignore_ai != 0 || object->ai_opponent == 0 || mode != 0)) &&
        !(target->flags_1f8 & 1)) {
      continue;
    }
    nuvec_s delta;
    f32 distance = NuVecDistSqr(&target->position, &object->position, &delta);
    if (!(distance < range_squared)) {
      continue;
    }
    i32 forced = g_unk00965610 != 0 && player_filter == 2 &&
                 object->player_index != 0xff && mode == 1;
    i32 behind;
    if (mode == 1 && object->combo_stage > 0 && !forced) {
      behind = 0;
    } else if (forward.x * delta.x + forward.z * delta.z < 0.0) {
      behind = 1;
      if (mode != 1 ||
          (((void **)object->character_model->model_data_b)[0x94] == 0 &&
           !(object->character_data->game_character->flags_148 & 0x20000000)) ||
          forced) {
        continue;
      }
    } else {
      behind = 0;
      if (forced && object->pad->input_magnitude > 0.0f) {
        i32 angle = NuAtan2D(delta.x, delta.z);
        if (PushingTowardsAngle(
                GamePad_InputAngle((GameObject_s *)object, object->pad),
                angle) < 0.0f) {
          continue;
        }
      }
    }
    if (extra_radius > 0.0f) {
      f32 radius = target->unknown_1dc + object->unknown_1dc + extra_radius;
      f32 radius_squared = radius * radius;
      if (distance >= radius_squared) {
        continue;
      }
    }
    i32 flag = 0;
    if (target->character_context == 0x5a && target->context_phase == 0) {
      flag = 1;
    }
    if (nearest != 0) {
      if (nearest_flag == 0 && flag) {
        continue;
      }
      if ((nearest_flag == 0 || flag) && !(distance < nearest_distance)) {
        continue;
      }
    }
    nearest_distance = distance;
    nearest = target;
    nearest_flag = flag;
    g_unk009cb06c = behind;
  }
  g_unk009cb070 = nearest_distance;
  return nearest;
}

// FUNCTION: LEGOBATMAN 0x004c0630
JObj *FUN_004c0630(JObj *object, f32 range, i32 arc) {
  f32 range2 = range * range;
  nuvec_s forward;
  nuvec_s delta;
  f32 nearest_distance;
  JObj *nearest;
  JObj *target;
  i32 i;
  if (object->pad->input_magnitude > 0.0f) {
    NuVecRotateY(&forward, &v001,
                 GamePad_InputAngle((GameObject_s *)object, object->pad));
  }
  nearest_distance = 1.0e8f;
  nearest = NULL;
  target = (JObj *)Obj;
  for (i = 0; i < HIGHGAMEOBJECT; ++i, ++target) {
    f32 distance;
    if (target == object || (target->flags_1fc & 1) == 0 ||
        (target->flags_1fc & 0x1000) == 0 || target->dead != 0 ||
        (((u8 *)target)[0x1f8] & 1) != 0 || target->character_context == 0x3b ||
        target->character_context == 0x39 ||
        target->character_context == 0x3c ||
        (target->character_data->game_character->flags_13c & 0x8000) != 0 ||
        (CInfo[(i8)target->character_context].flags & 0x8000) != 0 ||
        (object->takeover_source != NULL &&
         target == object->takeover_source)) {
      continue;
    }
    if (g_unk00965618 == 0 && (object->flags_1414 & 0x4000) == 0 &&
        (target->flags_1414 & 0x4000) != 0) {
      continue;
    }
    distance = NuVecDistSqr(&target->position, &object->position, &delta);
    if (distance < range2 &&
        !(object->pad->input_magnitude > 0.0f &&
          forward.x * delta.x + forward.z * delta.z < 0.0f)) {
      if (arc != 0) {
        u16 angle = NuAtan2D(target->position.x - object->position.x,
                             target->position.z - object->position.z);
        i32 difference = RotDiff(object->facing_angle, angle);
        if (difference < -arc || difference > arc) {
          continue;
        }
      }
      if (distance < nearest_distance) {
        nearest = target;
        nearest_distance = distance;
      }
    }
  }
  g_unk009cb060 = nearest_distance;
  return nearest;
}

// FUNCTION: LEGOBATMAN 0x004c0900
static i32 FUN_004c0900(JObj *object, f32 range, i32 update_heading, i32 mode) {
  i32 searched = 0;
  i32 result = 0;
  object->force_target = NULL;
  object->blowup_target = 0;
  object->b9b0 = 0;
  if ((object->flags_1fc & 0x80) != 0 && mode == 0 &&
      object->pad->input_magnitude > 0.0f) {
    object->force_target = FUN_004bfee0(object, range, 0.0f, 0, 0, 1);
    if (object->force_target != NULL) {
      result = 1;
    }
    searched = 1;
  }
  if (g_unk00aca8f8 == 0 && object->force_target == NULL &&
      object->nearest_opponent != NULL &&
      object->nearest_opponent_metric < range) {
    object->force_target = object->nearest_opponent->owner;
    g_unk009cb070 = object->nearest_opponent_metric;
    result = 1;
    goto finished;
  }
  if ((object->flags_1fc & 0x80) != 0) {
    if (!searched) {
      object->force_target = FUN_004bfee0(object, range, 0.0f, 0, 0, 1);
      if (object->force_target != NULL) {
        result = 1;
      }
    }
    if (object->force_target == NULL) {
      object->blowup_target =
          FUN_005dd240(object, range, 0.0f, 0.0f, mode, 0, 0, 0, 0x42, 1, 0);
      if (object->blowup_target != 0) {
        g_unk009cb070 = g_unk00ac7384;
        result = 4;
        goto finished;
      }
      object->force_target = FUN_00401ed8(object, range, 0x2000);
      if (object->force_target != NULL) {
        g_unk009cb070 = g_unk009cb060;
        result = 2;
        goto finished;
      }
    }
    if (!result && !searched) {
      object->force_target = FUN_004bfee0(object, range, 0.0f, 0, 0, 1);
      if (object->force_target != NULL) {
        result = 1;
      }
    }
  } else if ((object->flags_140c & 0x400) != 0 || object->use_action == 5) {
    object->blowup_target =
        FUN_005dd240(object, range, 0.0f, 0.0f, mode, 0, 0, 0, 0x42, 1, 0);
    if (object->blowup_target != 0) {
      g_unk009cb070 = g_unk00ac7384;
      result = 4;
    }
  }
finished:
  if (update_heading != 0 && object->force_target == NULL &&
      object->pad->input_magnitude > 0.0f &&
      (object->flags_130c & 0x800000) != 0) {
    object->facing_angle = object->current_input_angle;
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x004c0be0
static void FUN_004c0be0(JObj *object, JBolt *bolt, i32 bolt_id, i32 flags) {
  if ((object->flags_1f8 & 0x40000) != 0 && object->player_index != 0xff) {
    return;
  }
  if ((object->character_data->model_flags & 0x2000) != 0) {
    NewBuzzFrames((u32 *)object->pad->pad0[0], 1, 0);
  } else {
    NewBuzzFrames((u32 *)object->pad->pad0[0], 2, 0);
  }
  object->b1328 = (u8)bolt_id;
  object->b131a = (u8)flags;
  object->flags_140c |= 0x8000;
  if (bolt != NULL) {
    object->b1329 = ((u8 *)bolt)[0xfe];
  }
  if (object->character_data->game_character->flags_148 & 0x4000) {
    SetWeaponIn((GameObject_s *)object);
  }
  FUN_005f44e0(object, 1);
}

// FUNCTION: LEGOBATMAN 0x004c0cb0
void StartBallooning(GameObject_s *object, i32 movement_state) {
  object->b9db = 0x5d;
  object->b9d9 = movement_state;
  if (object->p50->p0c->i2c8 != 0) {
    object->s9d0 = 0xb2;
  } else {
    object->s9d0 = object->s162c;
  }
  object->f988 = 1000000000.0f;
  object->b9da = DefinedLocators_FindIX("right_backpack");
  object->b9da = object->p54->p24->b1dc[object->b9da];
  object->f998 = 1.0f;
  object->b9d9 = 1;
  if (g_unk00960894->lev_objs[0xd7].active) {
    object->s9d2 = 0xd7;
  } else if (g_unk00960894->lev_objs[0xd8].active) {
    object->s9d2 = 0xd8;
  } else {
    object->s9d2 = g_unk00960894->lev_objs[0xd9].active ? 0xd9 : -1;
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_jumping_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[5] = NuFsign(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_jumping_unk(f32 *v, f32 a, i32 i) {
  NuMtxRotateYInline(v + 16, i);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_3_jumping_unk(f32 *v, f32 a, i32 i) {
  v[48] = NuVecMagInline(v);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_004b7b60(f32 a) { return NuASin(a); }

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_004b7e50(f32 *v) { NuVecSubInline(v, v + 4, v + 8); }

// Keeps the vector dot/magnitude copies above alive.
void Unk_InlineUser_Dot_004b7ed0(f32 *v) { v[12] = NuVecDotInline(v, v + 4); }

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_004b7eb0(f32 *v) { NuVec4NormInline(v, v + 4); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_004b8000(f32 *v, i32 i) {
  NuMtxRotateXInline(v + 16, i);
  NuMtxRotateZInline(v + 16, i);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_004b7f40(f32 *v, i32 i) {
  NuMtxSetRotationXInline(v + 64, i);
}

struct JumpAnimData {
  char pad0[0xc0];
  f32 jump_speed;
  char pad1[0x22b - 0xc4];
  u8 mode;
};

struct JumpAnim {
  char pad0[0x24];
  JumpAnimData *data;
};

struct JumpObj {
  char pad0[0x54];
  JumpAnim *anim;
  char pad1[0x6c - 0x58];
  f32 speed;
  char pad2[0x9db - 0x70];
  u8 state;
  char pad3[0x1210 - 0x9dc];
  f32 timer;
  char pad4[0x131c - 0x1214];
  u8 jumping;
};

void PlayJumpSfx(void *object_, i32 type);
void FastWeaponOut(void *object, i32 force_sound);

struct Unk4c0dc0View {
  char pad0[0x988];
  f32 f988;
  char pad98c[0x9db - 0x98c];
  u8 b9db;
};

// FUNCTION: LEGOBATMAN 0x004c0dc0
void SetUnk4c0dc0F988(Unk4c0dc0View *p, f32 v) {
  if (p->b9db == 0x5d)
    p->f988 = v;
}

struct Unk4c0de0Slots {
  u32 pad0[5];
  u32 slots[1]; // 0x14
};
struct Unk4c0de0Slot {
  nuvec_s pos;
  u32 pad[13];
};
struct Unk4c0de0Obj {
  char pad0[0x50];
  Unk4c0de0Slots *p50;
  JCharData *character_data; // 0x54
  char pad58[0x259 - 0x58];
  u8 b259;
  char pad25a[0x9d2 - 0x25a];
  i16 s9d2;
  char pad9d4[0x9db - 0x9d4];
  u8 b9db;
  char pad9dc[0xbc8 - 0x9dc];
  Unk4c0de0Slot slot_bc8[1];
};
struct Unk4c0de0Add {
  numtx_s *matrix; // 0x00
  u32 pad4;
  nuvec_s *velocity; // 0x08
  void *object;      // 0x0c
  u32 pad10;
  f32 f14;
  f32 f18;
  f32 gravity; // 0x1c
  u32 pad20;
  void *special; // 0x24
  i32 slot;      // 0x28
  u32 flags;     // 0x2c
  u32 pad30[4];
  void *collide; // 0x40
  u32 pad44[(0x9c - 0x44) / 4];
  f32 time_step; // 0x9c
  u32 fa0;       // 0xa0
  u32 pada4[(0xbc - 0xa4) / 4];
  u32 fbc; // 0xbc
  u32 padc0[(0xd8 - 0xc0) / 4];
};
struct Unk4c0de0Part {
  char pad0[0x12c];
  u32 f12c;
  char pad130[0x228 - 0x130];
  u32 f228;
};
struct Unk4c0de0World {
  char pad0[0x2b04];
  LEVEL_OBJECT_RUNTIME_s *lev_objs;
};
// GLOBAL: LEGOBATMAN 0x0095e070
extern Unk4c0de0Add Default_ADDPART;
// GLOBAL: LEGOBATMAN 0x00a96020
extern f32 g_a96020;
extern "C" void NuMtxSetTranslation(numtx_s *m, nuvec_s *v);
extern "C" void NuSpecialGetRadius(void *sp, nuvec_s *center, f32 *radius);
Unk4c0de0Part *AddPart(Unk4c0de0Add *part);
u32 ObjHitObj_Flags(void *obj);
void FUN_005f8a10(void *part);

// FUNCTION: LEGOBATMAN 0x004c0de0
void FUN_004c0de0(Unk4c0de0Obj *o) {
  if (o->b9db != 0x5d) {
    return;
  }
  i16 idx = o->s9d2;
  o->b9db = 0xff;
  if (((Unk4c0de0World *)WORLD)->lev_objs[idx].active == 0) {
    return;
  }
  i32 k = o->character_data->game_character->streak_joints[8][0];
  if (k == -1) {
    return;
  }
  if (o->p50->slots[k] == 0) {
    return;
  }
  nuvec_s vc[2];
  Unk4c0de0Add p;
  numtx_s m;
  NuMtxSetTranslation(&m, &o->slot_bc8[k].pos);
  vc[0].x = 0.0f;
  vc[0].y = 0.0f;
  vc[0].z = 0.2f;
  NuVecMtxRotate(&vc[0], &vc[0], &m);
  p = Default_ADDPART;
  p.matrix = &m;
  p.velocity = &vc[0];
  NuSpecialGetRadius(&((Unk4c0de0World *)WORLD)->lev_objs[o->s9d2], &vc[1],
                     &p.f14);
  p.f18 = p.f14;
  p.slot = o->s9d2;
  p.special = &((Unk4c0de0World *)WORLD)->lev_objs[o->s9d2];
  p.time_step = FRAMETIME;
  p.flags = 0x8100200;
  p.gravity = 0.5f;
  p.object = o;
  p.fa0 = o->b259;
  p.collide = (void *)FUN_005f8a10;
  if (((Unk4c0de0World *)WORLD)->lev_objs[215].active != 0) {
    p.fbc = (u16)(NuFmod(g_a96020, 0.4f) / (f64)0.4f * 65536.0);
  } else if (((Unk4c0de0World *)WORLD)->lev_objs[216].active == 0 &&
             ((Unk4c0de0World *)WORLD)->lev_objs[217].active != 0) {
    p.fbc = (u16)(NuFmod(g_a96020, 3.0f) / 3.0 * 65536.0);
  }
  Unk4c0de0Part *part = AddPart(&p);
  if (part == 0) {
    return;
  }
  part->f228 = ObjHitObj_Flags(o);
  if (((Unk4c0de0World *)WORLD)->lev_objs[215].active != 0) {
    part->f12c = 0x28000;
    return;
  }
  if (((Unk4c0de0World *)WORLD)->lev_objs[216].active == 0 &&
      ((Unk4c0de0World *)WORLD)->lev_objs[217].active != 0) {
    part->f12c = 0x5555;
  }
}

// FUNCTION: LEGOBATMAN 0x004c1130
void FUN_004c1130(JObj *o, f32 elapsed) {
  if (o->character_context != 0x5d || o->context_phase != 2) {
    return;
  }
  f32 remaining = o->context_duration - elapsed * 2.0f;
  o->context_duration = remaining;
  if (remaining <= 0.0f) {
    o->character_context = 0xff;
  }
}

// FUNCTION: LEGOBATMAN 0x004c1190
static void JumpStart(JumpObj *obj) {
  JumpAnim *anim;
  obj->jumping = 1;
  PlayJumpSfx(obj, 0);
  anim = obj->anim;
  obj->speed = anim->data->jump_speed;
  if (anim->data->mode == 2 && obj->state != 7) {
    FastWeaponOut(obj, 1);
  }
  obj->timer = 0.0f;
}

void Unk_JumpStartUser(JumpObj *obj) { JumpStart(obj); }

struct FlagView {
  char pad0[0x9db];
  i8 b9db;
  char pad9dc[0x9e4 - 0x9dc];
  u32 f9e4;
  char pad9e8[0x1418 - 0x9e8];
  u32 f1418;
};
i32 SpecialMove_VictimIgnoreAttacks(char *obj);

struct Unk4c11f0B {
  char pad0[0x124];
  i32 f124;
};
struct Unk4c11f0A {
  char pad0[0xc];
  Unk4c11f0B *b;
};
struct Unk4c11f0C {
  char pad0[0xc0];
  f32 f0c0;
  char pad1[0x22b - 0xc4];
  u8 f22b;
};
struct Unk4c11f0D {
  char pad0[0x24];
  Unk4c11f0C *c;
};
struct Unk4c11f0 {
  char pad0[0x50];
  Unk4c11f0A *a;
  Unk4c11f0D *d;
  char pad58[0x6c - 0x58];
  f32 f6c;
  char pad70[0x978 - 0x70];
  f32 f978;
  char pad97c[0x98c - 0x97c];
  f32 f98c;
  char pad990[0x9d0 - 0x990];
  u16 f9d0;
  char pad9d2[0x9db - 0x9d2];
  u8 f9db;
  char pad9dc[0x9df - 0x9dc];
  u8 f9df;
  u8 f9e0;
  char pad9e1[0x9e4 - 0x9e1];
  u32 f9e4;
  char pad9e8[0x11b8 - 0x9e8];
  i32 f11b8;
  char pad11bc[0x131c - 0x11bc];
  u8 f131c;
  char pad131d[0x1640 - 0x131d];
  u16 f1640;
};

void ResetAnimPacket(void *packet, i32 animation);

struct Unk4c1990C {
  char pad0[0xcc];
  f32 fcc;
};
struct Unk4c1990B {
  char pad0[0x24];
  Unk4c1990C *c;
};
struct Unk4c1990 {
  char pad0[0x54];
  Unk4c1990B *a;
  char pad58[0x6c - 0x58];
  f32 f6c;
  char pad70[0x978 - 0x70];
  f32 f978;
  char pad97c[0x98c - 0x97c];
  f32 f98c;
  char pad990[0x9d0 - 0x990];
  i16 f9d0;
  char pad9d2[0x9db - 0x9d2];
  u8 f9db;
  char pad9dc[0x9df - 0x9dc];
  u8 f9df;
  char pad9e0[0x9e4 - 0x9e0];
  u32 f9e4;
  char pad9e8[0x11b8 - 0x9e8];
  i32 f11b8;
  char pad11bc[0x11c8 - 0x11bc];
  f32 f11c8;
  char pad11cc[0x11e4 - 0x11cc];
  f32 f11e4;
  char pad11e8[0x130c - 0x11e8];
  u32 f130c;
  char pad1310[0x140c - 0x1310];
  u32 f140c;
  char pad1410[0x159c - 0x1410];
  u16 f159c;
};

struct Unk4c1650Obj {
  char pad0[0x58];
  u16 f58;
  u16 f5a;
  char pad5c[0x246 - 0x5c];
  u16 f246;
  char pad248[0x98c - 0x248];
  f32 f98c;
  char pad990[0x998 - 0x990];
  f32 f998;
  char pad99c[0x9ca - 0x99c];
  u16 f9ca;
  char pad9cc[0x9d5 - 0x9cc];
  u8 b9d5;
  char pad9d6[0x9db - 0x9d6];
  u8 b9db;
};
extern f32 FRAMETIME;
void FUN_0063a620(char *obj);

// FUNCTION: LEGOBATMAN 0x004c11f0
void FUN_004c11f0(GameObject_s *go, i32 fall) {
  JObj *object = (JObj *)go;
  object->context_animation = object->jump_anim;
  object->context_timer = 0.0f;
  object->context_flags &= 0xfff6afff;
  object->f978 = 0.0f;
  object->b131c = 0;
  object->character_context = 0;
  object->b9df = 0;
  object->b9e0 = 2;
  object->p11b8 = 0;
  if (fall == 0 && object->character_model->model_data_b->anim124 != 0) {
    object->context_flags &= 0xffff7fff;
    object->velocity_y = object->character_data->game_character->jump_speed;
    object->context_animation = 0x49;
    PlayJumpSfx(object, 0);
  } else {
    object->character_context = 0xff;
  }
  if (((u8 *)object->character_data->game_character)[0x22b] == 2) {
    PlayJumpSfx(object, 1);
  }
}

void PlayLandSfx(GameObject_s *object, i32 type, i32 unk);
void FastWeaponIn(GameObject_s *object, i32 force_sound);
i32 ObjLandReady(char *obj);

// The jet pack's per-frame jump code (saga-pc JetPackCode).
// FUNCTION: LEGOBATMAN 0x004c12e0
void FUN_004c12e0(GameObject_s *go, i32 jump_pressed, i32 fall) {
  JObj *object = (JObj *)go;
  i8 context = object->character_context;
  if (context == 2 || context == 0x19 ||
      (((u8 *)object->character_data->game_character)[0x22b] == 2 &&
       context == 1)) {
    object->context_timer -= FRAMETIME;
    if (object->context_timer <= 0.0f) {
      object->character_context = 0xff;
    }
    return;
  }
  if (context == 0) {
    if (object->b24d == 0) {
      return;
    }
    object->context_timer = 0.0f;
    if (object->context_animation == 0x49 &&
        ((void **)object->character_model->model_data_b)[0x4a] != 0) {
      object->context_animation = 0x4a;
      object->context_timer =
          AnimDuration((i16)object->id, 0x4a, 0.0f, 0.0f, 1);
      if (object->context_timer > 0.0f) {
        object->character_context = 0x19;
      }
    } else {
      object->context_animation = 0xa;
      object->context_timer = AnimDuration((i16)object->id, 0xa, 0.0f, 0.0f, 1);
      if (object->context_timer > 0.0f) {
        object->character_context = 2;
      }
    }
    if (object->context_timer > 0.0f) {
      ResetAnimPacket((u8 *)object + 8, -1);
    } else {
      object->character_context = 0xff;
    }
    PlayLandSfx(go, 0, 0);
    return;
  }
  if (object->b131c == 1) {
    if ((jump_pressed != 0 || fall != 0) && context == -1) {
      FUN_004c11f0(go, fall);
    }
    return;
  }
  if (context == 0x13) {
    if (AnimPlaying((ANIMPACKET_s *)((u8 *)object + 8),
                    object->context_animation, 1, 0) == 0) {
      return;
    }
    object->context_timer -= FRAMETIME;
    if (!(object->context_timer <= 0.0f)) {
      return;
    }
    JumpStart((JumpObj *)object);
    object->character_context = 0xff;
    return;
  }
  if (jump_pressed == 0 ||
      (object->b24d == 0 && !(*(f32 *)((char *)object + 0x11c0) > 0.0f)) ||
      ObjLandReady((char *)object) == 0) {
    return;
  }
  if (object->character_context == 6) {
    FastWeaponIn(go, 0);
  } else if (object->character_context == 7) {
    FastWeaponOut(object, 0);
  }
  object->context_animation = 0x48;
  object->context_timer = AnimDuration((i16)object->id, 0x48, 0.0f, 0.0f, 1);
  if (object->context_timer <= 0.0f) {
    JumpStart((JumpObj *)object);
  } else {
    object->character_context = 0x13;
  }
  *(f32 *)((char *)object + 0x1244) = 2000000.0f;
}

// FUNCTION: LEGOBATMAN 0x004c1650
void ComboRotateCode(GameObject_s *go, i32 action_held) {
  JObj *object = (JObj *)go;
  if (object->character_context == 9) {
    f32 fraction;
    object->context_timer = FRAMETIME + object->context_timer;
    if (object->context_timer >= object->context_timer) {
      if (action_held != 0) {
        FUN_0063a620((char *)object);
      } else {
        object->character_context = 0xff;
      }
      fraction = 1.0f;
    } else {
      f32 duration = object->context_duration;
      f32 timer = object->context_timer;
      fraction = timer / duration;
    }
    if (object->turn_direction == 1) {
      object->movement_angle = object->start_angle - (i16)(fraction * -32768.0);
    } else {
      object->movement_angle = object->start_angle - (i16)(fraction * 32768.0);
    }
    object->movement_facing_angle = object->facing_angle =
        object->movement_angle;
  }
}
// write it here

struct Unk4c1900Cfg {
  char pad0[0x68];
  i32 f68;
  i32 f6c;
  i32 f70;
};
struct Unk4c1900A {
  char pad0[0xc];
  Unk4c1900Cfg *c;
};
struct Unk4c1900 {
  char pad0[0x50];
  Unk4c1900A *a;
  char pad1[0x80 - 0x54];
  char f80[0x1dc - 0x80];
  f32 f1dc;
  f32 f1e0;
  char pad2[0x24c - 0x1e4];
  u8 f24c;
  i32 run();
};
extern "C" void FUN_005f7d90(void *, void *, f32, i32, f32);

// FUNCTION: LEGOBATMAN 0x004c1900
i32 Unk4c1900::run() {
  Unk4c1900 *p = this;
  if (p->f24c == 0xff)
    return 0;
  Unk4c1900Cfg *c = p->a->c;
  if (c->f68 == 0 && c->f6c == 0 && c->f70 == 0)
    return 0;
  f32 m = p->f1e0 > p->f1dc ? p->f1e0 : p->f1dc;
  FUN_005f7d90(p, p->f80, m, 10, 0.0f);
}

// FUNCTION: LEGOBATMAN 0x004c1990
static void FUN_004c1990(GameObject_s *go, i32 variant) {
  JObj *object = (JObj *)go;
  object->velocity_y =
      object->character_data->game_character->second_jump_speed;
  object->context_flags &= 0xfffeffff;
  object->character_context = 0;
  object->b9df = 2;
  if (variant) {
    object->context_animation = 0xc;
    object->context_flags |= 0x2000;
  } else {
    object->context_animation = 0x12;
    object->context_flags &= 0xffffdfff;
  }
  object->flags_130c |= 0x400000;
  object->context_timer = 0.0f;
  object->f11e4 = 0.0f;
  object->context_flags &= 0xfff76fff;
  object->f11c8 = 0.0f;
  object->b24d = 0;
  object->w159c = 0;
  object->p11b8 = 0;
  PlayJumpSfx(object, 2);
  ResetAnimPacket((u8 *)object + 8, object->context_animation);
  object->f978 = 0.0f;
  if ((object->flags_1fc & 0x80) != 0) {
    object->flags_140c |= 0x8000;
  }
}

struct Unk4c1a90Obj {
  char pad0[0x98c];
  f32 f98c;
  char pad990[0x9d0 - 0x990];
  u8 b9d0;
  char pad9d1[0x9d8 - 0x9d1];
  u8 b9d8;
  char pad9d9[0x9db - 0x9d9];
  u8 b9db;
  char pad9dc[0x1138 - 0x9dc];
  Unk4c1a90Obj *p1138;
  Unk4c1a90Obj *p113c;
  char pad1140[0x119c - 0x1140];
  Unk4c1a90Obj *p119c;
  Unk4c1a90Obj *p11a0;
  Unk4c1a90Obj *p11a4;
  Unk4c1a90Obj *p11a8;
  Unk4c1a90Obj *p11ac;
  char pad11b0[0x130c - 0x11b0];
  u32 f130c;
  char pad1310[0x1318 - 0x1310];
  u8 b1318;
  u8 b1319;
};
struct Unk63a200Obj;
i32 NewBlockAction(Unk63a200Obj *obj);

// FUNCTION: LEGOBATMAN 0x004c1a90
i32 FUN_004c1a90(JObj *o) {
  if (NewBlockAction((Unk63a200Obj *)o) != 0) {
    o->character_context = 0xc;
    o->block_latch = 0;
    if (o->incoming_bolt != NULL) {
      o->blocked_bolt = o->incoming_bolt;
      o->blocked_part = NULL;
      o->context_timer = g_unk00851124;
      o->block_attacker = NULL;
      o->blocked_attack_stage = 0;
    } else {
      o->blocked_bolt = NULL;
      if (o->incoming_part != NULL) {
        o->blocked_part = o->incoming_part;
        o->context_timer = g_unk00851124;
        o->block_attacker = NULL;
        o->blocked_attack_stage = 0;
      } else if (o->incoming_special != NULL) {
        o->blocked_part = NULL;
        o->context_timer = 0.1f;
        o->block_attacker = o->incoming_special;
        o->blocked_attack_stage = (u8)o->incoming_special->context_animation;
        o->flags_130c |= 0x80000000;
      } else if (o->incoming_melee != NULL) {
        o->block_attacker = o->incoming_melee;
        o->blocked_part = NULL;
        o->context_timer = 0.1f;
        o->blocked_attack_stage = o->incoming_melee->combo_stage + 1;
      } else {
        o->blocked_part = NULL;
        o->context_timer = g_unk00851124;
        o->block_attacker = NULL;
        o->blocked_attack_stage = 0;
      }
    }
    return 1;
  }
  o->character_context = 0xff;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004c1bd0
u32 Jump_CheckFlags(FlagView *o) {
  u64 f = CInfo[o->b9db].flags;
  if ((f & 0x4000000) != 0 || ((f & 0x8000000) != 0 && (o->f9e4 & 0x20000)) ||
      SpecialMove_VictimIgnoreAttacks((char *)o) != 0) {
    return 1;
  }
  return (o->f1418 >> 10) & 1;
}

struct bolt_s;
struct BoltObj_s;
bolt_s *FindIncomingBolt(BoltObj_s *object, i32 check_owner, i32 mark_hit);
static JObj *BlockFindAttack(JObj *object);
static JObj *BlockFindSpecialAttack(JObj *object);
static JBolt *BlockFindBolt(JObj *object);

// FUNCTION: LEGOBATMAN 0x004c1c60
static void FUN_004c1c60(JObj *object, i32 pressed, i32 held, i32 jump_pressed,
                         i32 allow_start) {
  JObj *attacker;
  f32 remaining;
  if ((object->flags_130c & 0x80000) != 0 && object->pad131d == 0) {
    JBolt *bolt;
    JObj *melee;
    bolt = BlockFindBolt(object);
    object->incoming_bolt = bolt;
    melee = BlockFindAttack(object);
    object->incoming_melee = melee;
    object->incoming_special = BlockFindSpecialAttack(object);
    if (bolt == NULL && melee == NULL) {
      object->incoming_part = (void *)((Unk4c1900 *)object)->run();
    }
    if ((object->flags_130c & 0x200000) == 0 &&
        (object->incoming_bolt != NULL || object->incoming_melee != NULL ||
         object->incoming_part != NULL) &&
        object->character_context == 0xff) {
      object->flags_130c |= 0x200000;
    }
  }
  if (object->character_context == 0xc) {
    attacker = object->block_attacker;
    if (attacker != NULL && jump_pressed != 0 &&
        ((void **)object->character_model->model_data_b)[0x12] != NULL) {
      FUN_004c0900(object, 1.0f, 0, 1);
      FUN_004c1990((GameObject_s *)object, 0);
      return;
    }
    if (object->block_latch == 0) {
      if (attacker != NULL && object->blocked_attack_stage != 0) {
        if ((*(u32 *)((char *)attacker + 0x1fc) & 0x1000) != 0 &&
            *((u8 *)attacker + 0x257) == 0) {
          if ((object->flags_130c & 0x80000000) != 0) {
            if (attacker->character_context == 0x26 &&
                attacker->context_animation ==
                    (i16)object->blocked_attack_stage) {
              return;
            }
            object->blocked_attack_stage = 0;
            return;
          } else {
            if (attacker->character_context == 5 &&
                *((u8 *)attacker + 0x9d8) + 1 <= object->blocked_attack_stage) {
              return;
            }
            object->blocked_attack_stage = 0;
            return;
          }
        }
        object->blocked_attack_stage = 0;
        return;
      }
      remaining = object->context_timer - FRAMETIME;
      object->context_timer = remaining;
      if (remaining <= 0.0f) {
        object->block_latch = 1;
        object->context_timer = 0.2f;
      }
      return;
    }
    if (pressed != 0 &&
        (object->incoming_bolt != NULL || object->incoming_melee != NULL ||
         object->incoming_special != NULL || object->incoming_part != NULL)) {
      if (FUN_004c1a90(object)) {
        return;
      }
    }
    if (held != 0 && object->incoming_bolt != NULL) {
      object->context_timer = 0.2f;
      return;
    }
    remaining = object->context_timer - FRAMETIME;
    object->context_timer = remaining;
    if (remaining <= 0.0f) {
      if (held != 0) {
        FUN_0063a620((char *)object);
        return;
      }
      object->character_context = 0xff;
    }
    return;
  }
  if (*(f32 *)((char *)object + 0x1264) > 0.0f) {
    *(f32 *)((char *)object + 0x1264) -= FRAMETIME;
    return;
  }
  if (allow_start == 0 || pressed == 0 || object->b24d == 0 ||
      (CInfo[(i8)object->character_context].flags & 0x20) != 0 ||
      (object->flags_140c & 0x20) == 0 ||
      (object->incoming_bolt == NULL && object->incoming_melee == NULL &&
       object->incoming_special == NULL && object->incoming_part == NULL)) {
    return;
  }
  FUN_004c1a90(object);
}

struct HighObjView {
  char pad0[0x1fc];
  u32 f1fc;
  char pad200[0x257 - 0x200];
  u8 b257;
  char pad258[0x9a8 - 0x258];
  void *f9a8;
  char pad9ac[0x9db - 0x9ac];
  u8 b9db;
  char pad9dc[0x9e4 - 0x9dc];
  u8 b9e4;
  char pad9e5[0x1648 - 0x9e5];
};
struct JumpTgtInner {
  char pad0[0x68];
  i32 f68, f6c, f70;
};
struct JumpTgtView {
  char pad0[0x50];
  struct {
    char pad0[0xc];
    JumpTgtInner *p;
  } *f50;
};
extern i32 HIGHGAMEOBJECT;
extern HighObjView *g_ab364c;

// FUNCTION: LEGOBATMAN 0x004c17a0
static JBolt *BlockFindBolt(JObj *object) {
  void **animations = (void **)object->character_model->model_data_b;
  if (animations[0x1a] != NULL || animations[0x1b] != NULL ||
      animations[0x1c] != NULL) {
    return (JBolt *)FindIncomingBolt((BoltObj_s *)object, 0, 0);
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x004c17e0
static JObj *BlockFindAttack(JObj *object) {
  i32 i;
  JObj *candidate;
  JModelData *animations = object->character_model->model_data_b;
  if (animations->anim68 == NULL && animations->anim6c == NULL &&
      animations->anim70 == NULL) {
    return NULL;
  }
  candidate = (JObj *)Obj;
  for (i = 0; i < HIGHGAMEOBJECT; ++i, ++candidate) {
    if (candidate != object && (candidate->flags_1fc & 0x1000) != 0 &&
        candidate->dead == 0 && candidate->character_context == 5 &&
        (candidate->context_flags & 0xc) == 0 &&
        candidate->force_target == object) {
      return candidate;
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x004c1870
static JObj *BlockFindSpecialAttack(JObj *object) {
  i32 i;
  JObj *candidate;
  JModelData *animations;
  if ((object->character_data->model_flags & 8) == 0) {
    return NULL;
  }
  animations = object->character_model->model_data_b;
  if (animations->anim68 == NULL && animations->anim6c == NULL &&
      animations->anim70 == NULL) {
    return NULL;
  }
  candidate = (JObj *)Obj;
  for (i = 0; i < HIGHGAMEOBJECT; ++i, ++candidate) {
    if (candidate != object && (candidate->flags_1fc & 0x1000) != 0 &&
        candidate->dead == 0 && candidate->character_context == 0x26 &&
        candidate->force_target == object) {
      return candidate;
    }
  }
  return NULL;
}

struct JumpAnimView {
  char pad0[0x50];
  struct {
    char pad0[0x14];
    i32 f14[1];
  } *f50;
  struct {
    char pad0[0x24];
    struct {
      char pad0[0x1f8];
      i8 a[1];
    } *p24;
  } *f54;
  char pad58[0x258 - 0x58];
  u8 b258;
  char pad259[0x130c - 0x259];
  u32 f130c;
};

struct SpdView {
  char pad0[0x54];
  struct {
    char pad0[0x24];
    struct {
      char pad0[0x13c];
      u32 f13c;
    } *p24;
  } *p54;
  char pad58[0x15b0 - 0x58];
  u16 s15b0;
};
extern u16 g_9364dc;
extern u16 g_93654c;
extern u16 g_9364e0;
extern u16 g_9363fc;
extern f32 g_965604;
extern f32 g_965608;

i32 FaceOpponent(GameObject_s *object, nuvec_s *position);

// FUNCTION: LEGOBATMAN 0x004c2000
static void FUN_004c2000(JObj *object) {
  i32 previous_animation = object->context_animation;
  JBolt *bolt = object->incoming_bolt;
  nuvec_s perpendicular = bolt->direction;
  f32 side;
  f32 duration;
  NuVecRotateY(&perpendicular, &perpendicular, 0x4000);
  if ((object->flags_130c & 0x4000) != 0) {
    object->context_animation =
        object->alternate_animation == 0x26 ? 0x4f : 0x26;
  } else {
    side = (object->collision_position.x - bolt->position.x) * perpendicular.x +
           (object->collision_position.z - bolt->position.z) * perpendicular.z;
    if (side < 0.0f) {
      object->context_animation = 0x4f;
    } else {
      object->context_animation = 0x26;
    }
  }
  object->alternate_animation = object->context_animation;
  if (((void **)object->character_model
           ->model_data_b)[object->context_animation] != 0) {
    duration =
        AnimDuration((i16)object->id, object->context_animation, 0.0f, 0.0f, 0);
    object->context_timer = duration;
    if (duration > 0.0f) {
      object->character_context = 0x25;
      object->blowup_target = 0;
      object->b9b0 = 0;
      object->landing_followup = 0;
      ResetAnimPacket((u8 *)object + 8, -1);
      if (object->context_animation == 0x58 &&
          object->pad->input_magnitude > 0.0f) {
        object->force_target = 0;
      } else {
        object->force_target = (JObj *)bolt->owner;
        if (FaceOpponent((GameObject_s *)object, 0)) {
          object->movement_angle = object->facing_angle;
          object->movement_facing_angle = object->facing_angle;
        }
      }
    }
  }
  if (object->character_context != 0x25) {
    object->context_animation = previous_animation;
  }
}

// FUNCTION: LEGOBATMAN 0x004c2210
i32 FUN_004c2210() {
  if (WORLD->p130 != 0 && (WORLD->p130[0x7c] & 0x40) != 0) {
    return 0;
  }
  for (i32 index = 0; index < 8; ++index) {
    JObj *object = (JObj *)Player[index];
    if (object != 0) {
      if ((object->character_data->model_flags & 0x2000) != 0) {
        return 0;
      }
      if ((object->flags_1fc & 0x80) != 0 && (object->flags_140c & 1) != 0 &&
          (((void **)object->character_model->model_data_b)[0x4f] != 0 ||
           ((void **)object->character_model->model_data_b)[0x26] != 0)) {
        return 1;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004c22a0
static void Jump_GetSpeeds(SpdView *o, f32 *pc, f32 *pa) {
  if (o->p54->p24->f13c & 0x1000) {
    u16 s = o->s15b0;
    if (s == g_9364dc) {
      *pa = *pc = 1.5f;
    } else if (s == g_93654c) {
      *pa = *pc = 1.2f;
    } else if (s == g_9364e0 || s == g_9363fc) {
      *pa = *pc = 1.0f;
    } else {
      *pa = *pc = 0.6f;
    }
  } else {
    *pc = g_965604;
    *pa = g_965608;
  }
}

extern f32 FRAMETIME;
extern f32 g_965614;
extern f32 g_96560c;
extern u16 g_961b28;
extern u16 g_961b2c;
extern i32 g_9605b0;
extern i32 g_9604bc;
extern i32 g_960534;
extern i32 g_936e34;
extern i32 g_942cb0;
extern i32 g_9c34f8;
extern i32 g_9c5a04;
extern i32 g_9cb06c;
extern i32 g_ace094;
extern i32 g_ac7380;
struct J2340Opp {
  i32 a, b, c, d;
};
i32 Unk_AnimState(void *obj, f32 *out);
i32 CollectMatching(void *model, i32 a, i32 b, i32 c, i16 *list, i32 n);
i32 PickRandomExcluding_005e7660(i16 *list, i32 n, i32 exclude);
i32 Unk_00607140(void *obj, i32 flag);
i32 Rail_GetRailId(void *list, void *obj);
i32 FUN_0063acd0(void *obj, i32 idx, i32 a, i32 b, i16 *list, i32 n);
void FUN_0063a750(void *obj, i32 target, f32 a, f32 b);
void FUN_0063a620(void *obj);
i32 FUN_004019ba(void *obj, i32 a);
i32 FUN_00401064(void *obj);
void FUN_005a0200(void *obj);
void GameCam_Blend(struct GAMECAMERA_s *camera, f32 a, f32 b, i32 c);
void SelectOpponent(void *obj, f32 range, f32 angle, i32 a, i32 b,
                    J2340Opp *out, u32 flags);
void SetWeaponIn(GameObject_s *object);
void SetWeaponOut(void *obj);
void FastWeaponOut(GameObject_s *object, i32 force_sound);
u16 GamePad_InputAngle(GameObject_s *object, GAMEPAD_s *pad);

#define CLS (*(char **)(*(char **)(o + 0x54) + 0x24))

// What the punch code (0x004c2340) reads, names after saga PunchCode.
struct PunchRail {
  char pad0[0xa70 - 0x0];
  f32 side; // 0xa70
  char pada74[0xa84 - 0xa74];
};
struct PunchRails {
  PunchRail *rails; // 0x0
  char pad4[0x6 - 0x4];
  i16 count; // 0x6
};
struct PunchWorld {
  char pad0[0x528c - 0x0];
  PunchRails *rails; // 0x528c
};
struct PunchType {
  char pad0[0x13c - 0x0];
  u32 flags13c; // 0x13c
  char pad140[0x148 - 0x140];
  union {
    u32 flags148;
    struct {
      u32 : 29;
      u32 rail_fighter : 1;
    };
  };
  u32 flags14c; // 0x14c
};
struct PunchData {
  char pad0[0x24 - 0x0];
  PunchType *type; // 0x24
};
struct PunchModel {
  char pad0[0xc - 0x0];
  void **anims; // 0xc
};
struct PunchPad {
  char pad0[0x26 - 0x0];
  u16 input_angle; // 0x26
  f32 magnitude;   // 0x28
};
struct PunchMove {
  char pad0[0x40 - 0x0];
  f32 timer; // 0x40
  char pad44[0x4c - 0x44];
  f32 duration; // 0x4c
  char pad50[0x5c - 0x50];
  i32 target;   // 0x5c
  i32 blowup;   // 0x60
  i32 target_c; // 0x64
  i32 target_d; // 0x68
  char pad6c[0x70 - 0x6c];
  i32 target_b; // 0x70
  char pad74[0x84 - 0x74];
  i16 animation; // 0x84
  i16 queued;    // 0x86
  u8 branch;     // 0x88
  char pad89[0x8a - 0x89];
  u8 input_latched; // 0x8a
  char pad8b[0x8c - 0x8b];
  u8 stage; // 0x8c
  u8 b8d;   // 0x8d
  u8 b8e;   // 0x8e
  char pad8f[0x92 - 0x8f];
  u8 b92;  // 0x92
  u8 kind; // 0x93
  char pad94[0x98 - 0x94];
  union {
    u32 flags;
    struct {
      u32 combo : 1;
      u32 : 5;
      u32 event_done : 1;
      u32 behind : 1;
      u32 : 22;
      u32 hit_done : 1;
    };
  };
};
struct PunchObj {
  char pad0[0x8 - 0x0];
  u8 anim_packet[0x39 - 8]; // 0x08
  u8 anim_blending;         // 0x39
  char pad3a[0x50 - 0x3a];
  PunchModel *model; // 0x50
  PunchData *data;   // 0x54
  char pad58[0x5a - 0x58];
  u16 movement_angle; // 0x5a
  char pad5c[0x1fc - 0x5c];
  union {
    u32 flags1fc;
    struct {
      u32 : 7;
      u32 player : 1;
    };
  };
  char pad200[0x24d - 0x200];
  u8 ground_flags; // 0x24d
  char pad24e[0x254 - 0x24e];
  u8 draw_result; // 0x254
  char pad255[0x94c - 0x255];
  union {
    PunchMove move; // 0x94c
    struct {
      char pad94c[0x9db - 0x94c];
      i8 context; // 0x9db
    };
  };
  char pad9e8[0x10f8 - 0x9e8];
  f32 f10f8; // 0x10f8
  char pad10fc[0x112c - 0x10fc];
  PunchPad *pad; // 0x112c
  char pad1130[0x1148 - 0x1130];
  char *p1148; // 0x1148
  char pad114c[0x11f0 - 0x114c];
  f32 quick_shoot_timer; // 0x11f0
  char pad11f4[0x130c - 0x11f4];
  u32 flags130c; // 0x130c
  union {
    u32 flags1310;
    struct {
      u32 weapon_out : 1;
    };
  };
  char pad1314[0x131d - 0x1314];
  u8 b131d; // 0x131d
  char pad131e[0x132b - 0x131e];
  i8 combo_style; // 0x132b
  char pad132c[0x1418 - 0x132c];
  u32 flags1418; // 0x1418
  char pad141c[0x1420 - 0x141c];
  u8 use_action; // 0x1420
  char pad1421[0x15b0 - 0x1421];
  i16 character; // 0x15b0
  char pad15b2[0x15c1 - 0x15b2];
  u8 b15c1; // 0x15c1
  char pad15c2[0x15c9 - 0x15c2];
  u8 attack_override; // 0x15c9
};

// STUB: LEGOBATMAN 0x004c2340
// Saga PunchCode.
void FUN_004c2340(GameObject_s *obj, i32 pressed, i32 held, i32 require_target,
                  i32 suppress_combo, f32 cooldown) {
  PunchObj *object = (PunchObj *)obj;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  if (object->quick_shoot_timer > 0.0f) {
    object->quick_shoot_timer -= FRAMETIME;
  }
  f32 punch_gap;
  f32 punch_charge_gap;
  f32 opponent_range = g_965614;
  Jump_GetSpeeds((SpdView *)object, &punch_gap, &punch_charge_gap);
  if (require_target != 0) {
    require_target = g_9c5a04 != 0 && object->use_action != 5 ? 2 : 1;
  }
  if (object->attack_override == 7) {
    return;
  }
  if (object->use_action == 5) {
    pressed = 1;
  }
  i32 switched = 0;
  J2340Opp opponent;
  i16 list[64];
  f32 duration;
  if (object->player && (object->context == 0x26 || object->context == 0x76) &&
      (object->move.kind == 0 ||
       (object->move.kind == 1 && object->move.input_latched == 0)) &&
      object->move.event_done &&
      (((object->move.animation == 0x56 || object->move.animation == 0x111) &&
        (object->pad->magnitude > 0.0f || pressed != 0)) ||
       (object->move.kind == 1 && object->pad->magnitude > 0.0f &&
        (g_9c34f8 == 0 || held == 0))) &&
      Unk_AnimState(object, 0)) {
    object->context = -1;
    switched = 1;
  }

  if (object->context == 0x26 || object->context == 0x76) {
    f32 *frame = AnimPlaying((ANIMPACKET_s *)object->anim_packet,
                             object->move.animation, 1, 0);
    if (frame == NULL) {
      return;
    }
    if ((object->move.input_latched == 0 && pressed != 0) ||
        object->context == 0x76) {
      if (object->player) {
        if (!object->move.event_done &&
            !(object->move.timer <= object->move.duration)) {
          object->move.input_latched = 1;
        } else {
          object->move.input_latched = 2;
        }
      } else {
        object->move.input_latched = qrand() / 0x8000 + 1;
      }
    }
    if (!object->move.hit_done) {
      f32 hit_frame = AnimListFrame((CHARACTERMODEL_s *)object->model,
                                    object->move.animation, 3);
      if (hit_frame >= 1.0f && *frame >= hit_frame) {
        object->move.hit_done = 1;
      }
    }
    f32 end_frame;
    if ((object->move.kind == 1 && object->move.input_latched != 0 &&
         (end_frame = AnimListFrame((CHARACTERMODEL_s *)object->model,
                                    object->move.animation, 3)) >= 1.0f &&
         *frame >= end_frame) ||
        (object->move.input_latched != 0 &&
         object->move.timer <= object->move.duration)) {
      object->move.timer = 0.0f;
    } else {
      object->move.timer -= FRAMETIME;
    }
    if (object->move.timer <= 0.0f) {
      if (object->context != g_9605b0) {
        object->context = -1;
      }
      if (!object->move.event_done) {
        FUN_0063a750(object, object->move.target, punch_gap, punch_charge_gap);
      }
      if (g_9c34f8 != 0 && object->context == -1 &&
          object->move.input_latched == 0 && held != 0 && object->player &&
          object->ground_flags != 0 &&
          (object->data->type->flags13c & 0x20000000) != 0 &&
          object->p1148 != NULL && object->p1148[0x189] == 0 &&
          object->b15c1 > 0 && (object->flags1310 & 0x20) != 0 &&
          object->draw_result != 0 && object->f10f8 > 0.0f) {
        if (FUN_00401064(object)) {
          object->flags130c |= 0x1000000;
        }
      } else if (suppress_combo == 0 && !object->move.behind &&
                 object->move.stage < 2 && object->move.input_latched != 0 &&
                 object->attack_override != 6) {
        SelectOpponent(object, opponent_range, punch_charge_gap, 1, 0,
                       &opponent, 3);
        if (require_target == 0 || opponent.a != 0 || opponent.b != 0) {
          i32 reset = 1;
          object->move.stage++;
          if (object->move.kind == 1) {
            i32 count = FUN_0063acd0(object, object->move.animation, g_942cb0,
                                     0x1a3, list, 0x40);
            if (count > 0) {
              object->move.animation = PickRandomExcluding_005e7660(
                  list, count, object->move.animation);
              object->move.stage = 1;
              if (object->move.b8d < 0xff) {
                object->move.b8d++;
              }
              if (object->anim_blending == 0) {
                reset = 0;
              }
            } else {
              object->context = -1;
            }
          } else if (object->move.combo) {
            i32 alternates[4];
            alternates[1] = -1;
            alternates[2] = -1;
            alternates[3] = -1;
            if (object->move.stage == 1) {
              if (object->move.input_latched == 2) {
                object->move.branch = 2;
                alternates[0] = 1;
              } else {
                object->move.branch = 1;
                alternates[0] = 2;
              }
            } else {
              if (object->move.branch == 2) {
                object->move.branch = (object->move.input_latched == 2) + 5;
              } else {
                object->move.branch = (object->move.input_latched == 2) + 3;
              }
              alternates[0] = 6;
              alternates[1] = 5;
              alternates[2] = 4;
              alternates[3] = 3;
            }
            object->move.animation = object->move.queued + object->move.branch;
            if (object->model->anims[object->move.animation] == NULL) {
              for (i32 i = 0; i < 4 && alternates[0] != -1; ++i) {
                i32 animation = object->move.queued + alternates[i];
                if (object->model->anims[animation] != NULL) {
                  object->move.animation = animation;
                  break;
                }
              }
            }
          } else if (object->move.stage == 1) {
            object->move.animation =
                object->move.animation == 0x10f ? 0x110 : 0x55;
          } else {
            object->move.animation =
                object->move.animation == 0x110 ? 0x111 : 0x56;
          }
          if (object->model->anims[object->move.animation] != NULL) {
            duration = AnimDuration(object->character, object->move.animation,
                                    0.0f, 0.0f, 0);
            if ((object->flags1418 & 0x20000) != 0) {
              duration = 1.0f / g_96560c * duration;
            }
            if (duration > 0.0f) {
              object->move.timer = duration;
              object->move.target = opponent.a;
              object->move.blowup = opponent.b;
              object->move.target_c = opponent.c;
              object->context = 0x26;
              if (object->move.combo && object->move.stage < 2) {
                object->move.duration = 0.2f;
              } else {
                object->move.duration = 0.0f;
              }
              object->move.event_done = 0;
              object->move.timer += object->move.duration;
              object->move.input_latched = 0;
              if (reset != 0) {
                ResetAnimPacket(object->anim_packet, -1);
              }
              if ((object->data->type->flags148 & 0x20000) == 0) {
                FUN_005a0200(object);
              }
              if (object->move.target == 0 && object->move.blowup == 0) {
                object->movement_angle = GamePad_InputAngle(
                    (GameObject_s *)object, (GAMEPAD_s *)object->pad);
              }
            }
          }
        }
      }
      if (g_936e34 == 0 && object->context == -1) {
        if ((object->flags1310 & 1) != 0) {
          FastWeaponOut((GameObject_s *)object, 1);
        }
        if (cooldown != 0.0f) {
          object->quick_shoot_timer = cooldown;
        }
      }
    } else if (!object->move.event_done) {
      f32 hit_frame = AnimListFrame((CHARACTERMODEL_s *)object->model,
                                    object->move.animation, 0);
      if (hit_frame > 0.0f && *frame >= hit_frame) {
        FUN_0063a750(object, object->move.target, punch_gap, punch_charge_gap);
      }
    }
    return;
  }

  if (cooldown != 0.0f && object->quick_shoot_timer > 0.0f) {
    object->quick_shoot_timer -= FRAMETIME;
    return;
  }
  if (object->ground_flags == 0 && !object->data->type->rail_fighter) {
    return;
  }
  if (object->context != -1 && object->context != g_9605b0 &&
      object->context != g_9604bc &&
      !(object->player && g_960534 != -1 && object->context == g_960534 &&
        Unk_00607140(object, 0)) &&
      !FUN_004019ba(object, 0x26)) {
    return;
  }
  if (g_ace094 != 0 && require_target == 0 &&
      (object->data->type->flags13c & 0x20000000) != 0 &&
      (g_9c34f8 == 0 || !(object->pad->magnitude > 0.0f))) {
    if (!((object->player && (object->flags1310 & 0x200) != 0) ||
          (!object->player && pressed != 0))) {
      return;
    }
  } else if (pressed == 0) {
    return;
  }

  i32 previous_style = -1;
  i32 toggle_style = 0;
  SelectOpponent(object, opponent_range, punch_charge_gap, 1,
                 object->use_action == 5, &opponent, 3);
  if (g_960534 != -1 && object->context == g_960534) {
    if (opponent.a == 0 && opponent.b == 0 && opponent.c == 0 &&
        opponent.d == 0) {
      return;
    }
    if (opponent.a == object->move.target ||
        opponent.b == object->move.target_b) {
      return;
    }
  }
  if (opponent.a == 0 && !object->player && object->attack_override == 0 &&
      object->use_action != 5) {
    return;
  }
  PunchMove move = object->move;
  move.b92 = 0xff;
  move.b8e = 0;
  if (opponent.b != 0 && (*(u8 *)(opponent.b + 0x122) & 0x10) != 0) {
    move.animation = 3;
  } else {
    i32 count =
        CollectMatching(object->model, g_942cb0, 0x1a3, 0x10, list, 0x40);
    if (count > 0) {
      move.animation = PickRandomExcluding_005e7660(list, count, -1);
      move.kind = 1;
      move.b8d = 1;
      move.behind = 0;
      move.stage = 0;
    } else if (object->data->type->rail_fighter) {
      i32 rail = Rail_GetRailId(((PunchWorld *)world)->rails, object);
      if (rail < 0 || rail >= ((PunchWorld *)world)->rails->count) {
        return;
      }
      if (object->pad->input_angle > 0x9555 &&
          object->pad->input_angle < 0xeaaa) {
        if (!(((PunchWorld *)world)->rails->rails[rail].side < -0.01f)) {
          return;
        }
        move.animation = g_961b28;
      } else if (object->pad->input_angle > 0x1555 &&
                 object->pad->input_angle < 0x6aaa) {
        if (!(((PunchWorld *)world)->rails->rails[rail].side > 0.01f)) {
          return;
        }
        move.animation = g_961b2c;
      } else {
        return;
      }
      move.behind = g_9cb06c;
      move.stage = 2;
      move.kind = 0;
    } else if (opponent.a != 0 && g_9cb06c != 0) {
      move.behind = 1;
      move.animation = 0x94;
      move.kind = 0;
      move.stage = 0;
    } else if (opponent.b != 0 && g_ac7380 != 0) {
      move.behind = 1;
      move.animation = 0x94;
      move.kind = 0;
      move.stage = 0;
    } else if (object->attack_override != 0) {
      switch (object->attack_override) {
      case 1:
        move.animation = 0x51;
        move.behind = 0;
        move.stage = 2;
        move.kind = 0;
        break;
      case 2:
        move.animation = 0x55;
        move.behind = 0;
        move.stage = 2;
        move.kind = 0;
        break;
      case 3:
        move.animation = 0x56;
        move.behind = 0;
        move.stage = 2;
        move.kind = 0;
        break;
      case 4:
        move.behind = 1;
        move.animation = 0x94;
        move.kind = 0;
        move.stage = 0;
        break;
      case 5:
        move.animation = 0x64;
        move.kind = 0;
        break;
      case 6:
        FUN_0063a620(object);
        return;
      case 7:
        return;
      default:
        move.kind = 0;
        move.animation = 0x51;
        move.behind = 0;
        move.stage = 0;
        break;
      }
    } else {
      previous_style = object->combo_style;
      toggle_style = 1;
      move.kind = 0;
      move.animation = 0x51;
      move.behind = 0;
      move.stage = 0;
    }
  }

  move.combo = 0;
  if (g_936e34 != 0 && (move.animation == 0x51 || move.animation == 0x10f) &&
      move.stage == 0) {
    PunchModel *model = object->model;
    i32 has_first = model->anims[0x2e] != NULL;
    i32 has_second = model->anims[0x35] != NULL;
    if (has_first && has_second) {
      object->combo_style = object->combo_style == 0;
    } else if (has_first) {
      object->combo_style = 0;
    } else if (has_second) {
      object->combo_style = 1;
    } else {
      object->combo_style = -1;
    }
    if (object->combo_style != -1) {
      i32 selected = object->combo_style != 0 ? 0x35 : 0x2e;
      if (model->anims[selected] != NULL) {
        move.combo = 1;
        move.queued = selected;
        move.branch = 0;
        move.animation = selected;
        goto selected_animation;
      }
    }
  }
  if (toggle_style != 0) {
    object->combo_style = previous_style == 0;
    if (object->combo_style == 1 && object->model->anims[0x10f] != NULL) {
      move.animation = 0x10f;
    }
  }
selected_animation:
  if (require_target == 2 && opponent.a == 0 && opponent.b != 0) {
    return;
  }
  if (object->model->anims[move.animation] == NULL) {
    return;
  }
  if (require_target != 0 && opponent.a == 0 && opponent.b == 0) {
    return;
  }

  duration = AnimDuration(object->character, move.animation, 0.0f, 0.0f, 0);
  if ((object->flags1418 & 0x20000) != 0) {
    duration = 1.0f / g_96560c * duration;
  }
  if (duration > 0.0f) {
    if (object->context == 0x59) {
      GameCam_Blend(0, 0.5f, duration, 1);
    }
    object->move = move;
    object->move.timer = duration;
    object->move.event_done = 0;
    object->move.hit_done = 0;
    object->move.target = opponent.a;
    object->move.blowup = opponent.b;
    object->move.target_c = opponent.c;
    object->move.target_d = opponent.d;
    object->context = 0x26;
    object->move.input_latched = 0;
    f32 extra = object->move.combo ? 0.2f : 0.0f;
    object->move.duration = extra;
    if (!object->move.behind) {
      object->move.timer = duration + extra;
    }
    if (switched == 0 && (object->data->type->flags14c & 0x80) == 0) {
      ResetAnimPacket(object->anim_packet, -1);
    }
    if ((object->data->type->flags148 & 0x20000) == 0) {
      FUN_005a0200(object);
    }
    if ((object->data->type->flags13c & 0x20) != 0) {
      object->flags1310 |= 1;
      SetWeaponOut(object);
    } else {
      object->weapon_out =
          (object->flags130c & 0x80000) != 0 || object->b131d == 1;
      SetWeaponIn((GameObject_s *)object);
    }
  }
}

#undef O
#undef R
#undef CLS

extern "C" {
void NuVecSub(f32 *out, f32 *a, f32 *b);
void NuVecAddScale(f32 *v, f32 *v0, f32 *v1, f32 k);
f32 NuVecXZDist(f32 *v0, f32 *v1, f32 *d);
}
extern f32 FRAMETIME;
extern double g_unk00851018;

// FUNCTION: LEGOBATMAN 0x004c36a0
void Jump_CalcLaunchVel(f32 *out, f32 *p, f32 *q, f32 *r, f32 spd, f32 grav) {
  nuvec_s cur;
  f32 horizontal[3];
  f32 d[3];
  f32 time;
  f32 vertical_delta;
  f32 vertical_speed;
  u16 angle;
  volatile f32 xz;
  i32 i;
  cur = *(nuvec_s *)q;
  for (i = 3; i != 0; i--) {
    horizontal[0] = p[0];
    horizontal[1] = 0.0f;
    horizontal[2] = p[2];
    NuVecSub(d, (f32 *)&cur, horizontal);
    time = NuVecMag((nuvec_s *)d) / spd;
    NuVecAddScale((f32 *)&cur, q, r, time);
  }
  xz = NuVecXZDist((f32 *)&cur, p, 0);
  time = xz / spd;
  vertical_delta = cur.y - p[1];
  vertical_speed = vertical_delta / (FRAMETIME + time) - grav * 0.5 * time;
  angle = NuAtan2D(cur.x - p[0], cur.z - p[2]);
  out[0] = spd * NuSinApprox(angle);
  out[1] = vertical_speed;
  out[2] = spd * NuSinApprox(angle + 0x4000);
}

// FUNCTION: LEGOBATMAN 0x004c3830
static i32 GetBladeJoints(JObj *object, i32 joints[2], i32 blade,
                          i32 *streak_blade) {
  i32 local_blade;
  if (object->origin_joint_ready == 0 ||
      (object->flags_130c & 0x20000000) == 0) {
    return 0;
  }
  i32 *out = streak_blade ? streak_blade : &local_blade;
  streak_blade = out;
  *streak_blade = blade;
  joints[0] = object->character_data->game_character->streak_joints[*out][0];
  if (joints[0] == -1 || object->character_model->poi[joints[0]] == NULL) {
    return 0;
  }
  joints[1] =
      object->character_data->game_character->streak_joints[*streak_blade][1];
  if (joints[1] == -1 || object->character_model->poi[joints[1]] == NULL) {
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004c38c0
i32 Unk_JumpSlotFromId(i32 id, i32 *next_out) {
  i32 slot = -1;
  i32 next = -1;
  if (id == 0x5a) {
    slot = 0;
    next = id + 1;
  } else if (id == 0x5c) {
    slot = 1;
    next = id + 1;
  } else if (id == 0x5e) {
    slot = 2;
    next = id + 1;
  } else if (id == 0x60) {
    slot = 3;
    next = id + 1;
  }
  if (next_out != 0) {
    *next_out = next;
  }
  return slot;
}

struct Unk4c51b0 {
  char pad0[0x129c];
  i32 a;
  char pad12a0[0x12c4 - 0x12a0];
  i32 b;
  i32 c;
  char pad12cc[0x12f0 - 0x12cc];
  i32 d;
};

struct Unk4c4d10 {
  char pad0[0x9db];
  u8 f9db;
  char pad9dc[3];
  u8 f9df;
  char pad9e0[0x131e - 0x9e0];
  u8 f131e;
};

extern "C" i16 g_unk00941774[][8];
extern "C" void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
extern "C" i32 AddGameDebris(void *system, i32 type, nuvec_s *position);
extern const f64 g_unk00851338;
extern const f32 g_unk00852224;
extern "C" f32 FUN_004b8690(void *p);
WORLDINFO_s *WorldInfo_CurrentlyActive(void);

// FUNCTION: LEGOBATMAN 0x004b87f0
f32 FUN_004b87f0(char *p) {
  if ((*(u32 *)(*(char **)(p + 0x54) + 4) & 0x2000) &&
      !(*(u32 *)(*(char **)((char *)WorldInfo_CurrentlyActive() + 0x12c) +
                 0x64) &
        0x40000)) {
    f32 v = FUN_004b8690(p);
    u8 t = *(u8 *)(p + 0x24f);
    if (t != 7 && t != 0x10) {
      f32 lo = *(f32 *)(p + 0x21c);
      if (lo != g_unk00851338) {
        if (*(f32 *)(p + 0x220) != g_unk00851338 && *(f32 *)(p + 0x220) > lo)
          lo = *(f32 *)(p + 0x220);
        char *w = WORLD->p12c;
        if (*(f32 *)(w + 0xb0) != 0.0f)
          return lo + *(f32 *)(w + 0xb0) + v;
        return lo + *(f32 *)(*(char **)(*(char **)(p + 0x54) + 0x24) + 0xbc) +
               v;
      }
      return g_unk00852224;
    }
    return *(f32 *)(p + 0x220) + v;
  }
  return g_unk00852224;
}

static inline i32 DebrisType004c3920(char *p) {
  i8 s = p[0x1334];
  if (s != -1)
    return g_unk00941774[s][0];
  return -1;
}

// STUB: LEGOBATMAN 0x004c3920
void FUN_004c3920(char *p) {
  nuvec_s v[3];
  i32 idx = DebrisType004c3920(p);
  if (p[0x258] != 0 && (*(u32 *)(p + 0x130c) & 0x20000000) != 0 && idx != -1) {
    char *q = *(char **)(*(char **)(p + 0x54) + 0x24);
    i32 a = (i8)q[0x1f8];
    if (a != -1) {
      char *t = *(char **)(p + 0x50);
      if (*(i32 *)(t + a * 4 + 0x14) != 0) {
        i32 b = (i8)q[0x1f9];
        if (b != -1 && *(i32 *)(t + b * 4 + 0x14) != 0) {
          v[0] = *(nuvec_s *)(p + 0xbc8 + a * 0x40);
          v[2] = *(nuvec_s *)(p + 0xbc8 + b * 0x40);
          NuVecAdd(&v[1], &v[0], &v[2]);
          NuVecScale(&v[1], &v[1], 0.5f);
          for (i32 i = 0; i < 3; i++) {
            AddGameDebris(WORLD->p138, idx, &v[i]);
          }
        }
      }
    }
  }
}

// Player/creature fields the sabre (weapon) streak code reads.
struct StreakModel {
  u32 pad0[5];
  void *poi[0x40]; // 0x14
};

struct StreakData {
  u8 pad0[0xac];
  f32 walk_speed; // 0xac
  f32 run_speed;  // 0xb0
  u8 padb4[0x13c - 0xb4];
  u32 flags_13c; // 0x13c
  u8 pad140[0x200 - 0x140];
  u8 streak_time[0x2b]; // 0x200
  u8 variant;           // 0x22b
};

struct StreakCharData {
  u32 pad0[9];
  StreakData *game_character; // 0x24
};

struct StreakMatrix {
  f32 rotation[12];
  nuvec_s translation; // 0x30
  f32 w;
};

struct StreakPad {
  struct nupad_s *bound_pad;
};

struct StreakObj {
  u8 pad0[0x39];
  u8 anim_blending; // 0x39
  u8 pad3a[0x50 - 0x3a];
  StreakModel *character_model;   // 0x50
  StreakCharData *character_data; // 0x54
  u8 pad58[0x68 - 0x58];
  nuvec_s velocity; // 0x68
  u8 pad74[0x80 - 0x74];
  nuvec_s collision_position; // 0x80
  u8 pad8c[0x178 - 0x8c];
  nuvec_s collision_min;  // 0x178
  nuvec_s collision_max;  // 0x184
  f32 pad190;             // 0x190
  nuvec_s upper_position; // 0x194
  nuvec_s lower_position; // 0x1a0
  u8 pad1ac[0x1dc - 0x1ac];
  f32 bounds_radius;      // 0x1dc
  f32 bounds_half_height; // 0x1e0
  u8 pad1e4[0x1fc - 0x1e4];
  u32 in_use : 1; // 0x1fc
  u32 push_immune : 1;
  u32 flag_bits_2 : 5;
  u32 player_active : 1;
  u32 flag_bits_8 : 4;
  u32 on_screen : 1;
  u32 flag_bits_13 : 19;
  f32 movement_direction_x; // 0x200
  f32 pad204;
  f32 movement_direction_z; // 0x208
  u8 pad20c[0x246 - 0x20c];
  u16 movement_angle; // 0x246
  u8 pad248[0x24c - 0x248];
  i8 player_index; // 0x24c
  u8 pad24d[0x254 - 0x24d];
  u8 model_draw_result; // 0x254
  u8 pad255[0x257 - 0x255];
  u8 dead; // 0x257
  u8 pad258[0x9ac - 0x258];
  void *blowup_target; // 0x9ac
  u8 pad9b0[0x9d0 - 0x9b0];
  i16 context_animation; // 0x9d0
  u8 pad9d2[0x9d8 - 0x9d2];
  u8 combo_stage;   // 0x9d8
  u8 context_phase; // 0x9d9
  u8 pad9da;
  i8 character_context; // 0x9db
  u8 pad9dc[0x9df - 0x9dc];
  u8 action_movement_state; // 0x9df
  u8 pad9e0[0xb98 - 0x9e0];
  StreakMatrix locator_matrices[0x15]; // 0xb98
  u8 pad10d8[0x112c - 0x10d8];
  StreakPad *pad; // 0x112c
  u8 pad1130[0x117c - 0x1130];
  struct Unk5d7ee0Node *streaks[4][2]; // 0x117c
  u8 pad119c[0x11d8 - 0x119c];
  f32 weapon_scale; // 0x11d8
  f32 pad11dc;
  f32 sabre_collision_radius; // 0x11e0
  u8 pad11e4[0x131e - 0x11e4];
  u8 sabre_flags;  // 0x131e
  u8 sabre_damage; // 0x131f
  u8 pad1320[0x1330 - 0x1320];
  i8 blade_states[4]; // 0x1330
  u8 pad1334[0x140c - 0x1334];
  u32 flags_140c; // 0x140c
  u8 pad1410[0x1414 - 0x1410];
  u32 flags_1414; // 0x1414
  u8 pad1418[0x1420 - 0x1418];
  u8 use_action; // 0x1420
  u8 pad1421[0x1548 - 0x1421];
  f32 reflection_height; // 0x1548
  u8 pad154c[0x15b0 - 0x154c];
  i16 id; // 0x15b0
  u8 pad15b2[0x15c1 - 0x15b2];
  u8 use_model_origin; // 0x15c1
  u8 pad15c2;
  u8 reflection_enabled; // 0x15c3
  u8 pad15c4[0x1648 - 0x15c4];
};

struct StreakClass {
  u8 pad0[0x1f4];
  i8 blade_colour[4]; // 0x1f4
  u8 pad1f8[0x240 - 0x1f8];
};

struct BladeInfo {
  u8 pad0[4];
  i16 hit_effect; // 0x4
  u8 pad6[4];
  u8 colour[3]; // 0xa
  u8 pad0d[3];
};

struct SoundOwnerInfo {
  u8 pad0[0xf4];
  i16 sfx; // 0xf4
};

struct Unk5d7ee0Node;
struct PART_s;
struct GIZMOBLOWUP_s;
struct bolt_s;
struct BoltObj_s;
struct APIDEBRISSYS_s;
struct Deflector00435ea0;
// GLOBAL: LEGOBATMAN 0x00acb82c
extern StreakClass *g_unk00acb82c;
// GLOBAL: LEGOBATMAN 0x00941770
extern BladeInfo g_unk00941770[];
// GLOBAL: LEGOBATMAN 0x00962144
extern i32 g_unk00962144;
// GLOBAL: LEGOBATMAN 0x009cb0d8
extern i32 g_unk009cb0d8;
// GLOBAL: LEGOBATMAN 0x009cb094
extern f32 g_unk009cb094;
// GLOBAL: LEGOBATMAN 0x00941728
extern f32 ForceThrowGravity;
// GLOBAL: LEGOBATMAN 0x0094172c
extern f32 ForceThrowSpeed;
i32 Cheat_PowerUpActive(i32 index);
f32 StreakTimeFloatFromChar(u8 time);
void FUN_005d7a10(nuvec_s *points, f32 duration, u32 colour,
                  Unk5d7ee0Node **handle, i32 mode, void *owner);
i32 SphereSphereOverlapScaleY(nuvec_s *position_a, float radius_a,
                              float y_radius_a, nuvec_s *position_b,
                              float radius_b, float y_radius_b);
i32 AddGameDebrisRot(APIDEBRISSYS_s *system, i32 type, nuvec_s *position,
                     i32 count, u16 z_rotation, u16 y_rotation);
void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32 d);
i32 Player_HasDoubleWeaponDamage(GameObject_s *object);
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type,
                      i32 damage, GameObject_s *object, i32 hit_context);
i32 GizmoBlowUp_Hit(BoltObj_s *owner, nuvec_s *points, i32 count, f32 radius,
                    nuvec_s *minimum, nuvec_s *maximum, bolt_s *bolt_ptr,
                    i32 as_bolt, u8 *hit_flags);
PART_s *HitParts(GameObject_s *excluded_owner, nuvec_s *points, i32 point_count,
                 f32 radius, nuvec_s *minimum, nuvec_s *maximum, u32 flags);
void KillPart(PART_s *part, i32 reason);
void DeflectPart(PART_s *part, Deflector00435ea0 *object, f32 speed,
                 f32 gravity, i32 deflect, i32 debris);
void AiSetAlert(void *obj, nuvec_s *pos, int flag);
u8 *Unk_005f40d0(u8 *obj, u64 need, u64 excl, i32 c, i32 b);

// Weapon streaks, pushes and hits; saga LightSabreStreakCode.
// FUNCTION: LEGOBATMAN 0x004c3ab0
static void FUN_004c3ab0(StreakObj *object, i32 blade, i32 effect) {
  i32 joints[2];
  i32 streak_blade;
  StreakData *data;
  i32 joint_a;
  i32 joint_b;
  nuvec_s points[3];
  nuvec_s difference;
  nuvec_s minimum;
  nuvec_s maximum;
  nuvec_s direction;
  f32 length;
  f32 extent;
  StreakObj *nearest;
  i32 nearest_point;
  f32 nearest_distance;
  i32 i;
  if (object->weapon_scale < 1.0f) {
    return;
  }
  if ((object->character_context == 0 &&
       (object->action_movement_state == 2 ||
        object->action_movement_state == 4)) ||
      object->character_context == 4 || object->character_context == 0x10 ||
      object->character_context == 0xd || object->character_context == 0xe ||
      (object->character_context == 0x1f && object->context_phase == 1) ||
      (object->player_active && Cheat_PowerUpActive(object->player_index))) {
    object->sabre_flags |= 2;
  }
  if (object->sabre_flags == 0) {
    return;
  }
  if (!GetBladeJoints((JObj *)object, joints, blade, &streak_blade)) {
    if (g_unk00962144 == 0) {
      return;
    }
    joint_a = 0;
    joint_b = 1;
  } else {
    joint_b = joints[1];
    joint_a = joints[0];
  }
  object->blade_states[blade] = -1;
  nuvec_s *source = &object->locator_matrices[joint_a].translation;
  points[0] = *source;
  source = &object->locator_matrices[joint_b].translation;
  points[1] = *source;
  if (g_unk009cb0d8 != 0 && (object->sabre_flags & 2) != 0) {
    BladeInfo *info;
    u32 packed;
    if (object->player_index != -1 && Cheat_IsOn(&g_unk009370c0)) {
      object->blade_states[blade] = 0;
    } else if (object->player_index != -1 &&
               FUN_00426f80((Unk426f80Obj *)object)) {
      object->blade_states[blade] = 3;
    } else {
      object->blade_states[blade] =
          g_unk00acb82c[object->id].blade_colour[blade];
    }
    info = &g_unk00941770[object->blade_states[blade]];
    packed = 0xff000000u | info->colour[0] | (info->colour[1] << 8) |
             (info->colour[2] << 16);
    if (object->model_draw_result != 0) {
      length = StreakTimeFloatFromChar(
          object->character_data->game_character->streak_time[streak_blade]);
      FUN_005d7a10(points, length, packed, &object->streaks[streak_blade][0], 0,
                   object);
      if (object->reflection_enabled != 0 &&
          object->reflection_height != 2000000.0f) {
        f32 plane = *(f32 *)(WORLD->p12c + 0xd0) != 2000000.0f
                        ? *(f32 *)(WORLD->p12c + 0xd0)
                        : object->reflection_height;
        nuvec_s reflected[2] = {
            {points[0].x, plane - (points[0].y - plane), points[0].z},
            {points[1].x, plane - (points[1].y - plane), points[1].z}};
        FUN_005d7a10(reflected, length, packed,
                     &object->streaks[streak_blade][1], 1, object);
      }
    }
  }
  if (g_unk009cb0d8 == 0) {
    object->sabre_flags &= ~1;
  }
  if ((object->sabre_flags & 7) == 0) {
    return;
  }
  if (object->player_index != -1 && Cheat_IsOn(&g_unk009370c0)) {
    effect = g_unk00941770[0].hit_effect;
  } else if (object->player_index != -1 &&
             FUN_00426f80((Unk426f80Obj *)object)) {
    effect = g_unk00941770[3].hit_effect;
  }
  data = object->character_data->game_character;
  if (data->variant == 6 && object->character_context == 5 &&
      object->combo_stage == 2 && object->context_animation == 0x34 &&
      object->character_model->poi[4] != NULL) {
    points[0] = object->locator_matrices[4].translation;
    NuVecAdd(&points[1], &points[0], &object->collision_position);
    NuVecScale(&points[1], &points[1], 0.5f);
  }
  length = NuVecDist(&points[0], &points[1], &difference);
  points[2].x = difference.x * 0.5f + points[1].x;
  points[2].y = difference.y * 0.5f + points[1].y;
  points[2].z = difference.z * 0.5f + points[1].z;
  object->sabre_collision_radius = length * 0.25f;
  extent = length * 1.5f;
  minimum.x = points[2].x - extent;
  minimum.y = points[2].y - extent;
  minimum.z = points[2].z - extent;
  maximum.x = points[2].x + extent;
  maximum.y = points[2].y + extent;
  maximum.z = points[2].z + extent;
  if ((object->sabre_flags & 4) != 0) {
    NuVecRotateY(&direction, &v001,
                 (u16)(object->character_context == 0x10
                           ? (u16)(object->movement_angle + 0x8000)
                           : object->movement_angle));
    NuVecScale(&difference, &direction, 0.2f);
    NuVecAdd(&points[0], &object->collision_position, &difference);
    NuVecScale(&difference, &direction, 0.5f);
    NuVecAdd(&points[1], &object->collision_position, &difference);
    NuVecScale(&difference, &direction, 0.35f);
    NuVecAdd(&points[2], &object->collision_position, &difference);
    if (object->character_context == 0xd) {
      points[0].y = points[1].y = points[2].y =
          (object->upper_position.x - object->lower_position.x) * 0.333f +
          object->lower_position.x;
    }
    length = NuVecDist(&points[0], &points[1], &difference);
    points[2].x = difference.x * 0.5f + points[1].x;
    points[2].y = difference.y * 0.5f + points[1].y;
    points[2].z = difference.z * 0.5f + points[1].z;
    object->sabre_collision_radius = length * 0.25f;
    extent = length * 1.5f;
    minimum.x = points[2].x - extent;
    minimum.y = points[2].y - extent;
    minimum.z = points[2].z - extent;
    maximum.x = points[2].x + extent;
    maximum.y = points[2].y + extent;
    maximum.z = points[2].z + extent;
  }
  if ((object->sabre_flags & 5) != 0) {
    StreakObj *target;
    nearest = NULL;
    nearest_point = 0;
    nearest_distance = 1000000.0f;
    if (object->player_index != -1 && Cheat_IsOn(&g_unk009370c0)) {
      effect = g_unk00941770[0].hit_effect;
    } else if (object->player_index != -1 &&
               FUN_00426f80((Unk426f80Obj *)object)) {
      effect = g_unk00941770[3].hit_effect;
    }
    target = (StreakObj *)g_unk00ab364c;
    for (i = 0; i < g_unk00ab3648; ++i, ++target) {
      i32 point;
      if (target == object || !target->in_use || !target->on_screen ||
          target->use_model_origin < 2 || target->dead != 0 ||
          target->character_context == 0x3b ||
          target->character_context == 0x39 ||
          target->character_context == 0x3c ||
          (CInfo[target->character_context].flags & 0x8000) != 0) {
        continue;
      }
      if ((target->character_data->game_character->flags_13c & 0x8000) != 0) {
        continue;
      }
      if (g_unk00965618 == 0 && (object->flags_1414 & 0x4000) == 0 &&
          (target->flags_1414 & 0x4000) != 0 && object->player_index >= 0 &&
          target->player_index >= 0) {
        continue;
      }
      if (maximum.x < target->collision_min.x ||
          minimum.x > target->collision_max.x ||
          maximum.z < target->collision_min.z ||
          minimum.z > target->collision_max.z ||
          maximum.y < target->collision_min.y ||
          minimum.y > target->collision_max.y) {
        continue;
      }
      for (point = 2; point >= 0; --point) {
        f32 distance;
        if (!SphereSphereOverlapScaleY(
                &target->collision_position, target->bounds_radius,
                target->bounds_half_height, &points[point],
                object->sabre_collision_radius,
                object->sabre_collision_radius)) {
          continue;
        }
        if ((object->sabre_flags & 1) != 0) {
          if (!target->push_immune &&
              (target->character_data->game_character->flags_13c & 0x1040) ==
                  0) {
            f32 maximum_speed;
            f32 magnitude_squared;
            NuVecSub((f32 *)&difference, (f32 *)&target->collision_position,
                     (f32 *)&object->collision_position);
            if (difference.x == 0.0f && difference.z == 0.0f) {
              difference.x = (f32)(qrand() * (f64)(1.0f / 65535.0f) - 0.5);
              difference.z = (f32)(qrand() * (f64)(1.0f / 65535.0f) - 0.5);
            }
            NuVecNorm(&difference, &difference);
            target->movement_direction_x =
                target->character_data->game_character->walk_speed *
                    difference.x +
                target->velocity.x;
            target->movement_direction_z =
                target->velocity.z +
                (target->character_data->game_character->walk_speed *
                 difference.z);
            maximum_speed = target->character_data->game_character->run_speed;
            magnitude_squared =
                target->movement_direction_x * target->movement_direction_x +
                target->movement_direction_z * target->movement_direction_z;
            if (magnitude_squared > maximum_speed * maximum_speed) {
              length = maximum_speed / NuFsqrt(magnitude_squared);
              target->movement_direction_x =
                  length * target->movement_direction_x;
              target->movement_direction_z =
                  length * target->movement_direction_z;
            }
          }
          AddGameDebrisRot((APIDEBRISSYS_s *)WORLD->p138, effect,
                           &points[point], ParticlesPerSecond(10.0f, FRAMETIME),
                           0, 0);
          if (g_unk009cb094 <= 0.0f && object->anim_blending == 0 &&
              object->character_context != 5 &&
              object->character_context != 0x10 &&
              object->character_context != 0xd &&
              object->character_context != 0xe &&
              !Jump_CheckFlags((FlagView *)object) &&
              target->character_context != 5 &&
              target->character_context != 0x10 &&
              target->character_context != 0xd &&
              target->character_context != 0xe &&
              !Jump_CheckFlags((FlagView *)target)) {
            GameAudio_PlaySfx(0x57, &points[point], 0, 0);
            g_unk009cb094 =
                (f32)((qrand() * (f64)(1.0f / 65535.0f)) * 0.3f + 0.3f);
            NewRumble(object->pad->bound_pad,
                      (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.2f + 0.2f), 0);
            NewRumble(target->pad->bound_pad,
                      (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.2f + 0.2f), 0);
          }
        }
        distance = NuVecDistSqr(&object->collision_position,
                                &target->collision_position, NULL);
        if (distance < nearest_distance) {
          nearest_distance = distance;
          nearest = target;
          nearest_point = point;
        }
      }
    }
    if (nearest != NULL && (object->sabre_flags & 4) != 0) {
      AddGameDebris(WORLD->p138, effect, &points[nearest_point]);
      if (!CannotKill((Obj005dfb50 *)nearest) &&
          !Jump_CheckFlags((FlagView *)nearest)) {
        i32 damage = object->sabre_damage;
        if (damage > 0 && nearest->player_active) {
          damage = 1;
          if (object->player_active &&
              Player_HasDoubleWeaponDamage((GameObject_s *)object)) {
            damage = 2;
          }
        }
        ObjHitObj((GameObject_s *)object, (GameObject_s *)nearest, damage,
                  ObjHitObj_Flags(object) | 0x100, 0, 1);
      } else {
        NewRumble(object->pad->bound_pad, 0.5f, 0);
        NewRumble(nearest->pad->bound_pad, 0.5f, 0);
      }
      return;
    }
    if ((object->player_active || (object->flags_140c & 0x400) != 0 ||
         object->use_action == 5) &&
        (object->sabre_flags & 4) != 0) {
      if (!object->player_active && object->model_draw_result == 0) {
        if (object->blowup_target != NULL) {
          if (GizmoBlowupBlowup((GIZMOBLOWUP_s *)object->blowup_target, 1, -1,
                                1, NULL, 1) &&
              g_unk00962144 != 0) {
            u8 *found = Unk_005f40d0((u8 *)object, 0x100000000ULL, 0, 1, 0);
            if (found != NULL) {
              i16 sfx = (*(SoundOwnerInfo **)(found + 8))->sfx;
              if (sfx != -1) {
                GameAudio_PlaySfxById(sfx, &object->collision_position, 0, 0);
              }
            }
          }
          AiSetAlert(object, &points[0], 1);
        }
        return;
      }
      if (GizmoBlowUp_Hit((BoltObj_s *)object, points, 3,
                          object->sabre_collision_radius, &minimum, &maximum,
                          NULL, 0, NULL)) {
        for (i = 0; i < 3; ++i) {
          AddGameDebris(WORLD->p138, effect, &points[i]);
        }
        NewRumble(object->pad->bound_pad, 0.75f, 0);
        if (g_unk00962144 != 0) {
          u8 *found = Unk_005f40d0((u8 *)object, 0x100000000ULL, 0, 1, 0);
          if (found != NULL) {
            i16 sfx = (*(SoundOwnerInfo **)(found + 8))->sfx;
            if (sfx != -1) {
              GameAudio_PlaySfxById(sfx, &object->collision_position, 0, 0);
            }
          }
        }
        return;
      }
    }
  }
  if ((object->sabre_flags & 6) != 0) {
    PART_s *part =
        HitParts((GameObject_s *)object, points, 3,
                 object->sabre_collision_radius, &minimum, &maximum, 0x8000008);
    if (part != NULL) {
      if ((*(u32 *)((u8 *)part + 0x10c) & 8) == 0) {
        KillPart(part, 0);
      } else {
        DeflectPart(part, (Deflector00435ea0 *)object, ForceThrowSpeed,
                    ForceThrowGravity, 0, effect);
      }
      AiSetAlert(object, &points[0], 0);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004c4d10
static void FUN_004c4d10(Unk4c4d10 *p, i32 x) {
  if (p->f9db == 0 && p->f9df == 3) {
    p->f131e |= 2;
  }
  FUN_004c3ab0((StreakObj *)p, 0, x);
}

i32 rtlDynamicSetPos(i32 id, nuvec_s *position);
i32 rtlDynamicSetRadii(i32 id, f32 inner, f32 outer);
i32 rtlDynamicSetColours(i32 id, nuvec_s *colour, nuvec_s *secondary);

struct BladeColour {
  u8 pad0[6];
  u8 colour[3];
  u8 pad9[7];
};

struct StreakConfig {
  u8 pad0[0x1f8];
  i8 streak_joints[4][2];
};

// STUB: LEGOBATMAN 0x004c4d40
static void FUN_004c4d40(GameObject_s *go) {
  char *o = (char *)go;
  if (*(i32 *)(o + 0x1298) != -1) {
    nuvec_s colour;
    nuvec_s position;
    nuvec_s delta;
    char *target;
    if (*(u8 *)(o + 0x9db) == 0x1b && (*(u32 *)(o + 0x130c) & 0x100) != 0 &&
        (*(u32 *)(o + 0x130c) & 0x400) == 0 &&
        (target = *(char **)(o + 0x9a8)) != 0) {
      f32 radius;
      rtlDynamicEnable(*(i32 *)(o + 0x1298), 1);
      radius = (f32)(NuVecDist((nuvec_s *)(target + 0x80),
                               (nuvec_s *)(o + 0x80), &delta) *
                     0.5);
      rtlDynamicSetRadii(*(i32 *)(o + 0x1298), radius, (f32)(radius + 0.5));
      colour.x = 0.0f;
      colour.y = qrand() < 0x8000 ? 2.0f : 0.25f;
      colour.z = colour.y;
      rtlDynamicSetColours(*(i32 *)(o + 0x1298), &colour, 0);
      position.x = (f32)(delta.x * 0.5 + *(f32 *)(o + 0x80));
      position.y = (f32)(delta.y * 0.5 + *(f32 *)(o + 0x84));
      position.z = (f32)(delta.z * 0.5 + *(f32 *)(o + 0x88));
      rtlDynamicSetPos(*(i32 *)(o + 0x1298), &position);
    } else if (*(f32 *)(o + 0x11d8) > 0.0f && *(u8 *)(o + 0x131e) != 0) {
      i32 i;
      i32 point_count;
      f32 radius;
      f32 brightness;
      i32 blade;
      position = v000;
      point_count = 0;
      for (i = 0; i < 4; ++i) {
        StreakConfig *data;
        i32 first;
        i32 second;
        if (*(u8 *)(o + 0x258) == 0 ||
            (*(u32 *)(o + 0x130c) & 0x20000000) == 0) {
          continue;
        }
        data = *(StreakConfig **)(*(char **)(o + 0x54) + 0x24);
        first = data->streak_joints[i][0];
        if (first == -1 ||
            *(i32 *)(*(char **)(o + 0x50) + 0x14 + first * 4) == 0) {
          continue;
        }
        second = data->streak_joints[i][1];
        if (second == -1 ||
            *(i32 *)(*(char **)(o + 0x50) + 0x14 + second * 4) == 0) {
          continue;
        }
        NuVecAdd(&position, &position, (nuvec_s *)(o + 0xbc8 + first * 64));
        NuVecAdd(&position, &position, (nuvec_s *)(o + 0xbc8 + second * 64));
        point_count += 2;
      }
      if (point_count <= 0) {
        return;
      }
      NuVecScale(&position, &position, 1.0f / point_count);
      rtlDynamicEnable(*(i32 *)(o + 0x1298), 1);
      radius = (f32)(*(f32 *)(o + 0x11e0) * 3.0 * *(f32 *)(o + 0x11d8) *
                     *(f32 *)(o + 0xa8));
      rtlDynamicSetRadii(*(i32 *)(o + 0x1298), (f32)(radius + 0.25),
                         (f32)(radius + 0.5));
      brightness = qrand() < 0x8000 ? 0.003921569f : 0.007843138f;
      blade = -1;
      if (*(u8 *)(o + 0x24c) != 0xff && Cheat_IsOn(&g_unk009370c0)) {
        blade = 0;
      } else if (*(u8 *)(o + 0x24c) != 0xff &&
                 FUN_00426f80((Unk426f80Obj *)go)) {
        blade = 3;
      } else {
        blade = *(i8 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x1f4);
      }
      if (blade != -1) {
        BladeColour *table = (BladeColour *)g_unk00941774;
        colour.x = table[blade].colour[0] * brightness;
        colour.y = table[blade].colour[1] * brightness;
        colour.z = table[blade].colour[2] * brightness;
      }
      rtlDynamicSetColours(*(i32 *)(o + 0x1298), &colour, 0);
      rtlDynamicSetColours(*(i32 *)(o + 0x1298), &colour, 0);
      rtlDynamicSetPos(*(i32 *)(o + 0x1298), &position);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004c51b0
void Unk4c51b0_Clear(Unk4c51b0 *p) {
  if (p != 0) {
    p->a = 0;
    p->b = 0;
    p->c = 0;
    p->d = 0;
  }
}

struct Unk4c52d0Sub {
  char pad0[4];
  u8 flag;
};
struct Unk4c52d0 {
  char pad0[0x129c];
  Unk4c52d0Sub *a;
  char pad1[0x12c8 - 0x12a0];
  Unk4c52d0Sub *b;
};

struct Unk4c51e0V3 {
  i32 a, b, c;
};
struct Unk4c51e0Src {
  Unk4c51e0V3 v;
  f32 d, e, f;
  char pad1[4];
  i32 g;
  u16 h;
  u8 i;
  char pad2[0x2c - 0x23];
};
struct Unk4c51e0Dst {
  Unk4c51e0V3 v;
  f32 d, e, f;
  u16 g;
  char pad0[2];
  i32 h;
  u16 i;
  u8 j;
  char pad1;
  i32 k;
  char pad2[4];
};
struct Unk4c51e0Table {
  char pad0[0x4c];
  Unk4c51e0Src src[2];
};
struct Unk4c51e0Inner {
  char pad0[0x24];
  Unk4c51e0Table *table;
};
struct Unk4c51e0 {
  char pad0[0x54];
  Unk4c51e0Inner *inner;
  char pad1[0x12a0 - 0x58];
  Unk4c51e0Dst dst[2];
};

// FUNCTION: LEGOBATMAN 0x004c51e0
void FUN_004c51e0(Unk4c51e0 *p) {
  i32 i;
  for (i = 0; i < 2; i++) {
    p->dst[i].v = p->inner->table->src[i].v;
    p->dst[i].d = p->inner->table->src[i].d;
    p->dst[i].e = p->inner->table->src[i].e;
    p->dst[i].f = p->inner->table->src[i].f;
    p->dst[i].g = 0;
    p->dst[i].h = p->inner->table->src[i].g;
    p->dst[i].i = p->inner->table->src[i].h;
    p->dst[i].j = p->inner->table->src[i].i;
    p->dst[i].k = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x004c52d0
void FUN_004c52d0(Unk4c52d0 *p) {
  if (p != 0) {
    if (p->a != 0) {
      p->a->flag = 0;
    }
    if (p->b != 0) {
      p->b->flag = 0;
    }
  }
}

struct Unk4c6980Obj {
  u8 pad0[0x1f8];
  u32 flags1f8;
  u8 pad1fc[0x9db - 0x1fc];
  u8 b9db;
  u8 pad9dc[0xb64 - 0x9dc];
  i32 ib64;
  i32 ib68;
  u8 padb6c[0x130c - 0xb6c];
  u32 flags130c;
};

void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
// GLOBAL: LEGOBATMAN 0x0095f624
extern GAMECAMERA_s *GameCam;

struct nuvec_s;
i32 GameAudio_GetSfxId(i32 sfx);
void FUN_005a0300(i32 sfx_id, char *obj, nuvec_s *position, i32 unused);

void FUN_004c0900(f32 a, i32 b, i32 c);

// Mac: class VuVec.
struct __declspec(align(16)) VuVec {
  VuVec() {}
  VuVec(const nuvec_s &v, f32 w) : x(v.x), y(v.y), z(v.z), w(w) {}
  VuVec &operator=(const VuVec &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
    return *this;
  }
  f32 x, y, z, w;
};
struct Unk4c5300Fx {
  i32 kind;
  u8 b4;
  u8 b5;
  u8 pad6[0xa];
  VuVec pos10;
  VuVec dir20;
  f32 f30;
  f32 f34;
  f32 f38;
  u32 pad3c;
  f32 f40;
  u32 pad44;
  nuvec_s v48;
};
struct Unk4c5300Slot {
  Unk4c5300Fx *fx; // 0x00
  nuvec_s v;       // 0x04
  f32 f10;         // 0x10, asin argument
  f32 a;           // 0x14
  f32 b;           // 0x18
  u16 ang;         // 0x1c
  u16 pad1e;
  i32 spin; // 0x20
  u16 rotx; // 0x24
  i8 idx;   // 0x26
  u8 pad27;
  nuvec_s *target; // 0x28
};
struct Unk4c5300Joint {
  u32 m[12];
  nuvec_s pos;
  u32 pad3c;
};
struct Unk4c5300Obj {
  char pad0[0x50];
  u32 *p50;
  char pad54[0x80 - 0x54];
  nuvec_s pos80;
  char pad8c[0x246 - 0x8c];
  u16 s246;
  char pad248[0x9db - 0x248];
  u8 b9db;
  char pad9dc[0xb98 - 0x9dc];
  Unk4c5300Joint joints[1];
  char padbd8[0x129c - 0xbd8];
  Unk4c5300Slot slots[2];
};
extern f32 g_943440;
extern f32 g_943444;
Unk4c5300Fx *FUN_0072afd0(void);
extern "C" void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);

static __inline void Unk4c5300_SetCone(Unk4c5300Fx *fx, f32 sin) {
  fx->f38 = Jumping_AcosFromSin(sin) * 0.0054931640625;
  fx->f40 = 1.0f;
}
static __inline void Unk4c5300_SetRange(Unk4c5300Fx *fx) {
  fx->f30 = g_943444;
  fx->f34 = g_943440;
}
static __inline void Unk4c5300_SetPos(Unk4c5300Fx *fx, nuvec_s *pos) {
  fx->pos10 = VuVec(*pos, 1.0f);
}
static __inline void Unk4c5300_SetColour(Unk4c5300Fx *fx, nuvec_s *colour) {
  fx->v48 = *colour;
}
static __inline void Unk4c5300_SetDir(Unk4c5300Fx *fx, nuvec_s *dir) {
  fx->dir20 = VuVec(*dir, 1.0f);
}

// FUNCTION: LEGOBATMAN 0x004c5300
void FUN_004c5300(Unk4c5300Obj *obj) {
  WorldInfo_CurrentlyActive();
  for (i32 i = 0; i < 2; i++) {
    Unk4c5300Slot *s = &obj->slots[i];
    nuvec_s dir = v001;
    if (s->idx == -1) {
      s->target = 0;
      continue;
    }
    i32 idx = s->idx;
    if (s->fx == 0) {
      s->fx = FUN_0072afd0();
      if (s->fx != 0) {
        s->fx->b5 = 1;
        s->fx->kind = 2;
      }
    }
    if (s->fx == 0) {
      continue;
    }
    if (obj->b9db == 0x17) {
      s->fx->b4 = 0;
    } else if (s->a == 0.0f || s->b == 0.0f) {
      s->fx->b4 = 1;
    } else {
      f32 t = s->a + s->b;
      i32 k = ((char *)obj - (char *)Obj) / 0x1648 * (i + 1);
      f32 o = k * 0.666f;
      f32 r = NuFmod(g_a96020 + o, t);
      if (r < s->a) {
        s->fx->b4 = 1;
      } else {
        s->fx->b4 = 0;
      }
    }
    NuVecRotateX(&dir, &dir, s->rotx);
    nuvec_s *src;
    if (obj->p50[idx + 5] != 0) {
      NuVecMtxRotate(&dir, &dir, obj->joints[idx].m);
      src = &obj->joints[idx].pos;
    } else {
      NuVecRotateY(&dir, &dir, obj->s246);
      src = &obj->pos80;
    }
    if (s->target != 0) {
      NuVecSub((f32 *)&dir, (f32 *)s->target, (f32 *)src);
      NuVecNorm(&dir, &dir);
    }
    if (s->spin != 0) {
      s->ang = (u16)(s->spin * FRAMETIME + s->ang);
      NuVecRotateY(&dir, &dir, s->ang);
    }
    Unk4c5300_SetCone(s->fx, s->f10);
    Unk4c5300_SetRange(s->fx);
    Unk4c5300_SetPos(s->fx, src);
    Unk4c5300_SetColour(s->fx, &s->v);
    Unk4c5300_SetDir(s->fx, &dir);
    s->target = 0;
  }
}

#define JF(T, o) (*(T *)(obj + (o)))

// FUNCTION: LEGOBATMAN 0x004c56d0
i32 Unk_004c56d0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x004c56e0
i32 FUN_004c56e0(char *obj) {
  char *q = *(char **)(*(char **)(obj + 0x50) + 0xc);
  if (*(i32 *)(q + 0xb8) == 0 && *(i32 *)(q + 0xd4) == 0) {
    return 0;
  }
  FUN_004c0900(1.0f, 1, 0);
  JF(f32, 0x11e8) = 0.0f;
  JF(u8, 0x9db) = 5;
  JF(u8, 0x9d8) = 0;
  q = *(char **)(*(char **)(obj + 0x50) + 0xc);
  if (*(i32 *)(q + 0xd4) == 0) {
    JF(u8, 0x132b) = 1;
  } else if (*(i32 *)(q + 0xb8) == 0) {
    JF(u8, 0x132b) = 0;
  }
  if (JF(u8, 0x132b) == 0) {
    JF(u8, 0x132b) = 1;
    JF(i16, 0x9d2) = 0x35;
  } else {
    JF(u8, 0x132b) = 0;
    JF(i16, 0x9d2) = 0x2e;
  }
  JF(u32, 0x130c) |= 0x80040;
  JF(f32, 0x11d8) = 1.0f;
  JF(u32, 0x9e4) &= 0xffffffa3;
  JF(f32, 0x6c) = 0.0f;
  JF(u8, 0x9d4) = 0;
  JF(i16, 0x9d0) = JF(i16, 0x9d2);
  JF(u8, 0x131d) = 0;
  JF(u8, 0x9d6) = 0;
  FUN_005a0300(-1, obj, 0, 1);
  if (*(i32 *)(*(char **)(*(char **)(obj + 0x50) + 0xc) + JF(i16, 0x9d0) * 4) ==
      0) {
    JF(u8, 0x9db) = 0xff;
    return 0;
  }
  return 1;
}
#undef JF

// FUNCTION: LEGOBATMAN 0x004c5830
static void Unk_PlaySfx59(char *obj) {
  FUN_005a0300(GameAudio_GetSfxId(0x59), obj, (nuvec_s *)(obj + 0x80), 0);
}

struct Unk0063a5a0View;
void FUN_0063a5a0(Unk0063a5a0View *o, u8 v);
void NewRumble(struct nupad_s *pad, f32 strength, i32 frames);

extern f32 _AnimStopFrame(void *model, i32 anim);
extern void _AnimListFrameArray(void *model, i32 anim, f32 *frames);
u8 *Unk_005f40d0(u8 *obj, u64 need, u64 excl, i32 c, i32 b);
struct Unk0063a2a0Obj;
void FUN_0063a2a0(Unk0063a2a0Obj *obj);
void SlowWeaponOut(GameObject_s *object);
void SlowWeaponIn(GameObject_s *object);
void FastWeaponIn(GameObject_s *object, i32 force_sound);
// GLOBAL: LEGOBATMAN 0x00962144
extern i32 g_unk00962144;
// GLOBAL: LEGOBATMAN 0x00942e58
extern f32 g_unk00942e58;
// GLOBAL: LEGOBATMAN 0x00942e5c
extern f32 g_unk00942e5c;

#define OF(T, off) (*(T *)((char *)object + (off)))
#define ANIMS ((void **)object->character_model->model_data_b)
// The hit strength is passed as a whole int here.
#define COMBO_HIT(o, v)                                                        \
  ((void (*)(Unk0063a5a0View *, i32))FUN_0063a5a0)((Unk0063a5a0View *)(o), (v))

// FUNCTION: LEGOBATMAN 0x004c5860
static void FUN_004c5860(JObj *object, i32 action_pressed, i32 action_held,
                         i32 jump_pressed, i32 special_pressed) {
  if ((object->flags_1fc & 0x80) != 0 && object->character_context == 5 &&
      object->combo_stage == 2 && (object->context_flags & 0x40) != 0 &&
      (object->pad->input_magnitude > 0.0f || action_pressed) &&
      Unk_AnimState(object, 0)) {
    object->character_context = 0xff;
  }
  object->context_flags &= ~2;
  if (object->character_context == 5) {
    if (g_unk00962144 != 0) {
      u8 *found = Unk_005f40d0((u8 *)object, 0x100000000ULL, 0, 1, 0);
      if (found != NULL) {
        found[0x27] |= 2;
      }
    }
    object->flags_140c |= 0x8000;
    if ((object->context_flags & 4) != 0) {
      if ((action_pressed || OF(u8, 0x9d6)) && object->combo_stage < 2) {
        switch (object->combo_stage) {
        case 1:
          FUN_004c0900(object, 1.0f, 1, 0);
          object->context_flags &= ~4;
          object->combo_stage = 2;
          FUN_005a0300(-1, (char *)object, 0, 1);
          NewRumble(*(struct nupad_s **)object->pad, 0.35f, 0);
          if (OF(u8, 0x9d4) == 1) {
            if ((object->flags_130c & 0x40) != 0 &&
                ANIMS[OF(i16, 0x9d2) + 4] == NULL) {
              object->flags_130c &= ~0x40;
            }
            OF(u8, 0x9d4) = (object->flags_130c & 0x40) != 0 ? 4 : 3;
          } else {
            if ((object->flags_130c & 0x40) != 0 &&
                ANIMS[OF(i16, 0x9d2) + 6] == NULL) {
              object->flags_130c &= ~0x40;
            }
            if ((object->flags_130c & 0x40) != 0) {
              OF(u8, 0x9d4) = 6;
              NewRumble(*(struct nupad_s **)object->pad, 0.6f, 0);
              Unk_PlaySfx59((char *)object);
            } else {
              OF(u8, 0x9d4) = 5;
            }
          }
          object->context_animation = OF(i16, 0x9d2) + OF(u8, 0x9d4);
          OF(u8, 0x9d6) = 0;
          object->flags_130c |= 0x40;
          object->context_flags &= ~0x50;
          break;
        case 0:
          FUN_004c0900(object, 1.0f, 1, 0);
          object->context_flags &= ~4;
          object->combo_stage = 1;
          FUN_005a0300(-1, (char *)object, 0, 1);
          if ((object->flags_130c & 0x40) != 0 &&
              ANIMS[OF(i16, 0x9d2) + 2] == NULL) {
            object->flags_130c &= ~0x40;
          }
          if ((object->flags_130c & 0x40) != 0) {
            OF(u8, 0x9d4) = 2;
            NewRumble(*(struct nupad_s **)object->pad, 0.5f, 0);
            Unk_PlaySfx59((char *)object);
          } else {
            OF(u8, 0x9d4) = 1;
            NewRumble(*(struct nupad_s **)object->pad, 0.35f, 0);
          }
          object->context_animation = OF(i16, 0x9d2) + OF(u8, 0x9d4);
          OF(u8, 0x9d6) = 0;
          object->flags_130c |= 0x40;
          object->context_flags &= ~0x50;
          break;
        }
      } else {
        OF(f32, 0x11e8) -= FRAMETIME;
        if (OF(f32, 0x11e8) <= 0.0f) {
          object->character_context = 0xff;
          object->context_flags |= 2;
          if (action_held) {
            FUN_0063a620((char *)object);
          }
        } else if (object->combo_stage < 2 && jump_pressed &&
                   ANIMS[0x12] != NULL) {
          FUN_004c0900(object, 1.0f, 0, 1);
          FUN_004c1990((GameObject_s *)object, 0);
        }
      }
      goto combo_finished;
    }
    if (OF(i16, 0x3e) == object->context_animation && OF(u8, 0x39) == 0 &&
        OF(i16, 0x42) == object->context_animation &&
        (object->combo_stage == 2 || (OF(u8, 0x38) & 1) != 0)) {
      if (object->combo_stage == 2) {
        i32 previous_hit = (object->context_flags & 0x40) != 0;
        f32 frames[4];
        f32 *time =
            _AnimPlaying((char *)object + 8, object->context_animation, 1, 0);
        _AnimListFrameArray(object->character_model, object->context_animation,
                            frames);
        if ((object->context_flags & 0x40) == 0) {
          f32 frame = frames[0];
          if (frame > 0.0f && OF(f32, 8) >= frame) {
            COMBO_HIT(object, OF(u8, 0x9d4) == 6 ? 3 : 1);
          }
        }
        if ((object->context_flags & 0x10) == 0) {
          f32 stop = _AnimStopFrame(object->character_model,
                                    object->context_animation);
          if (stop > 0.0f && *time >= stop) {
            object->context_flags |= 0x18;
          }
        }
        if ((OF(u8, 0x38) & 1) != 0) {
          object->context_flags |= 2;
          object->character_context = 0xff;
        } else {
          f32 blend = *(f32 *)((*(char ***)((char *)object->character_model +
                                            8))[object->context_animation] +
                               0x14);
          if (blend > 0.0f &&
              _AnimDuration(object->id, object->context_animation, OF(f32, 8),
                            0.0f, 0) < blend) {
            object->context_flags |= 2;
            object->character_context = 0xff;
          }
        }
        OF(u8, 0x131e) |= 2;
        if ((object->context_flags & 0x40) == 0 &&
            (((object->context_flags & 8) != 0 &&
              _AnimListFrame(object->character_model, object->context_animation,
                             0) == 0.0f) ||
             (object->context_flags & 2) != 0)) {
          COMBO_HIT(object, OF(u8, 0x9d4) == 6 ? 3 : 1);
        }
        if (object->character_context == 0xff && action_held) {
          FUN_0063a620((char *)object);
        }
        if ((object->context_flags & 0x40) != 0 && !previous_hit) {
          f32 strength = OF(u8, 0x9d4) == 6 ? 0.7f : 0.35f;
          NewRumble(*(struct nupad_s **)object->pad, strength, 0);
        }
      } else if ((OF(u8, 0x38) & 1) != 0) {
        object->context_flags |= 4;
        OF(f32, 0x11e8) = g_unk00942e58;
        FUN_0063a2a0((Unk0063a2a0Obj *)object);
        OF(u8, 0x131e) |= 2;
        if ((object->context_flags & 0x40) == 0) {
          FUN_0063a5a0((Unk0063a5a0View *)object, 1);
        }
      }
      goto combo_finished;
    }
    {
      i32 can_queue = 0;
      f32 *time =
          _AnimPlaying((char *)object + 8, object->context_animation, 1, 0);
      if (time != NULL) {
        if ((object->context_flags & 0x40) == 0) {
          f32 frame = _AnimListFrame(object->character_model,
                                     object->context_animation, 0);
          if (frame > 0.0f && *time >= frame) {
            COMBO_HIT(object, OF(u8, 0x9d4) == 2 ? 2 : 1);
          }
        }
        if ((object->context_flags & 0x10) == 0) {
          f32 frame = _AnimStopFrame(object->character_model,
                                     object->context_animation);
          if (frame > 0.0f && *time >= frame) {
            object->context_flags |= 0x10;
          }
        }
        f32 remaining = _AnimDuration(object->id, object->context_animation,
                                      *time, 0.0f, 0);
        if (remaining < g_unk00942e5c) {
          object->flags_130c |= 0x200000;
          can_queue = 1;
        }
      }
      if (action_pressed && !OF(u8, 0x9d6)) {
        if (can_queue) {
          OF(u8, 0x131e) |= 3;
          OF(u8, 0x9d6) = 1;
          goto combo_finished;
        }
        object->flags_130c &= ~0x40;
      }
      OF(u8, 0x131e) |= 3;
    }
  } else {
    if (g_unk00962144 != 0) {
      return;
    }
    if (action_pressed && object->character_context != 0x15 &&
        object->character_context != 0x5a &&
        object->character_context != 0x13 &&
        object->character_context != 0x2e) {
      i32 player_active = (object->flags_1fc & 0x80) != 0;
      if (!(!player_active && (object->character_context == 6 ||
                               object->character_context == 7)) &&
          object->character_context != 8 && object->character_context != 0x1b &&
          object->character_context != 0x2d &&
          object->character_context != 0x64 &&
          object->character_context != 0xf &&
          object->character_context != 0x68 &&
          object->character_context != 0x27 &&
          object->character_context != 0x28 &&
          object->character_context != 0x59 &&
          object->character_context != 0x30 &&
          object->character_context != 0x3d &&
          object->character_context != 0x43 &&
          object->character_context != 0x4a &&
          object->character_context != 0x4b) {
        if ((object->flags_130c & 0x80000) == 0) {
          if (object->pad131d == 0 && object->b24d != 0 &&
              object->pad->input_magnitude == 0.0f &&
              ANIMS[OF(i16, 0x1636)] != NULL &&
              (object->character_context == 0xff ||
               object->character_context == 1 ||
               object->character_context == 2 ||
               object->character_context == 4 ||
               object->character_context == 3)) {
            SlowWeaponOut((GameObject_s *)object);
            return;
          }
          FastWeaponOut(object, 1);
          return;
        }
        if ((object->flags_130c & 4) == 0 &&
            (player_active || object->pad131d == 0) && object->b24d != 0 &&
            (object->character_context == 0xff ||
             object->character_context == 1 || object->character_context == 2 ||
             object->character_context == 4 || object->character_context == 3 ||
             object->character_context == 6 ||
             object->character_context == 7)) {
          SetWeaponOut(object);
          if (object->incoming_bolt != NULL || object->incoming_melee != NULL ||
              object->incoming_special != NULL ||
              object->incoming_part != NULL) {
            if (FUN_004c1a90(object)) {
              goto combo_finished;
            }
          }
          if ((object->flags_1fc & 0x80) != 0 ||
              ((OF(u8, 0x1418) & 0x10) == 0 &&
               (object->character_data->model_flags & 4) != 0) ||
              (object->flags_140c & 0x4000) != 0) {
            FUN_004c56e0((char *)object);
          }
        }
        goto combo_finished;
      }
    }
    if (((OF(u8 *, 0x112c)[0x5a] & 4) != 0 || special_pressed) &&
        (object->flags_130c & 0x80000) != 0 && object->pad131d == 0 &&
        object->character_context != 6 && object->character_context != 7 &&
        object->character_context != 0x12 &&
        object->character_context != 0x1b &&
        object->character_context != 0x1d &&
        !(object->character_context == 0 &&
          (object->b9df == 3 || object->b9df == 4)) &&
        object->character_context != 0xd && object->character_context != 0xe &&
        object->character_context != 0x2e &&
        (object->flags_130c & 0x4000000) == 0 &&
        !Jump_CheckFlags((FlagView *)object) &&
        object->character_context != 8 && object->character_context != 0x1b &&
        object->character_context != 0x1d) {
      if (object->b24d != 0 && object->pad->input_magnitude == 0.0f &&
          ANIMS[OF(i16, 0x1634)] != NULL &&
          (object->character_context == 0xff ||
           (CInfo[(i8)object->character_context].flags & 4) != 0)) {
        SlowWeaponIn((GameObject_s *)object);
      } else {
        FastWeaponIn((GameObject_s *)object, 1);
      }
    }
  }
combo_finished:
  if (OF(f32, 0x11d8) == 1.0f && (object->flags_130c & 0x200000) == 0 &&
      object->character_context == 5 && (object->context_flags & 4) != 0) {
    object->flags_130c |= 0x200000;
  }
}
#undef COMBO_HIT
#undef ANIMS
#undef OF

// Keeps FUN_004c5860 alive and static until its caller (0x4d8b60) is in this
// file.
void Unk_InlineUser_004c5860(JObj *object, i32 a, i32 b, i32 c, i32 d) {
  FUN_004c5860(object, a, b, c, d);
}

// FUNCTION: LEGOBATMAN 0x004c65f0
static void FUN_004c65f0(JObj *object, i32 pressed, i32 held) {
  char *o = (char *)object;
  if (object->character_context == 0x10) {
    f32 *frame = _AnimPlaying(o + 8, object->context_animation, 1, 0);
    if (frame == NULL) {
      return;
    }
    if ((object->context_flags & 0x40) == 0) {
      f32 hit =
          _AnimListFrame(object->character_model, object->context_animation, 0);
      if (hit >= 1.0f && hit <= *frame) {
        FUN_0063a5a0((Unk0063a5a0View *)object, 1);
      }
    }
    object->context_timer -= FRAMETIME;
    if (object->context_timer <= 0.0f) {
      object->flags_130c |= 4;
      object->character_context = 0xff;
      if (object->context_animation == 0x29) {
        if ((object->context_flags & 0x40) == 0) {
          FUN_0063a5a0((Unk0063a5a0View *)object, 1);
          object->context_timer = 0.001f;
          object->character_context = 0x10;
        } else if (held) {
          FUN_0063a620(o);
        }
      }
    }
  } else if ((object->flags_130c & 0x80000) != 0 && object->pad131d == 0 &&
             pressed && object->b24d != 0 && object->character_model != NULL &&
             (object->character_context == 0xff ||
              object->character_context == 1 ||
              object->character_context == 2 ||
              object->character_context == 4 ||
              object->character_context == 3) &&
             FUN_004c0900(object, 0.6f, 0, 2) == 1) {
    nuvec_s *position = NULL;
    nuvec_s delta;
    if (object->force_target != NULL) {
      position = &object->force_target->position;
    } else if (object->blowup_target != 0) {
      position = (nuvec_s *)(object->blowup_target + 0x58);
    }
    if (position == NULL) {
      return;
    }
    NuVecSub((f32 *)&delta, (f32 *)position, (f32 *)&object->position);
    NuVecRotateY(&delta, &delta, -object->facing_angle);
    if (!(object->pad->input_magnitude > 0.0f &&
          NuFabs(delta.x) > NuFabs(delta.z)) &&
        delta.z < 0.0f && g_unk009cb070 < (f64)0.48999998f) {
      object->context_animation = 0x29;
      if (((void **)object->character_model->model_data_b)[0x29] != NULL) {
        object->context_timer = _AnimDuration(object->id, 0x29, 0.0f, 0.0f, 1);
        if (object->context_timer > 0.0f) {
          object->context_flags &= ~0x40;
          object->character_context = 0x10;
          FUN_005a0300(-1, o, 0, 1);
          NewRumble(*(struct nupad_s **)object->pad, 0.4f, 0);
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004c6980
void Unk_ResetJumpCamera(Unk4c6980Obj *obj, i32) {
  if (obj != NULL && (obj->flags1f8 & 0x40000) == 0) {
    obj->flags130c &= 0xffefffff;
    obj->ib64 = 0;
    obj->ib68 = 0;
    obj->b9db = 0xff;
  }
  GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
}

struct Unk4c6e90Pos {
  f32 x, y, z, w;
};
struct Unk4c6e90Slot {
  char pad0[0x14];
  i32 v14[1];
};
struct Unk4c6e90Info {
  char pad0[0x208];
  char i208;
  char i209;
};
struct Unk4c6e90Mid {
  char pad0[0x24];
  Unk4c6e90Info *p24;
};
struct Unk4c6e90Obj {
  char pad0[0x50];
  i32 *p50;
  Unk4c6e90Mid *p54;
  char pad58[0x28];
  Unk4c6e90Pos v80;
  char pad8c[0xbc8 - 0x8c];
  Unk4c6e90Pos tab[1];
};
extern f32 g_unk00851344;

struct Unk4c6e90V3 {
  i32 a, b, c;
};
// FUNCTION: LEGOBATMAN 0x004c69f0
static void FUN_004c69f0(JObj *object, u8 *animation, JForce *force) {
  object->flags_130c |= 0x100000;
  if (animation != NULL) {
    object->glow_pending = (u32)animation;
    object->glow_pending_kind = 1;
    if (force != NULL) {
      object->glow_radius = force->horizontal_range;
    } else {
      object->glow_radius = 1.0f;
    }
    nuvec_s *pos = NuSpecialGetDrawPos(animation + 4);
    SetHeadTarget((GameObject_s *)object, pos, 2, 2.0f, 5.0f, 10.0f);
  } else {
    object->glow_pending = (u32)force;
    object->glow_pending_kind = 0;
    if (force != NULL) {
      SetHeadTarget((GameObject_s *)object, &force->file_position, 2, 2.0f,
                    5.0f, 10.0f);
    }
  }
  if (force != NULL) {
    SetHeadTarget((GameObject_s *)object, &force->file_position, 2, 2.0f, 5.0f,
                  10.0f);
  }
}

i32 Giz_Check_004875b0(void *g);
i32 Unk_HasMatchingListId(void *obj, void *src);
void AiSetAlert(struct AiAlertObj *obj, struct nuvec_s *pos, i32 flag);
u16 GizForces_AngleToForce(nuvec_s *position, void *force);
void FUN_00489c60(void *a, void *b);
void NewRumble(struct nupad_s *pad, f32 strength, i32 frames);
extern f64 g_851558;
extern f64 g_852380;
#define JF(T, o) (*(T *)(obj + (o)))

// STUB: LEGOBATMAN 0x004c6ae0
// Original takes obj in ecx, a in eax, c on the stack (/GL register
// convention); only caller is in another file, so this is written with stack
// args.
static void FUN_004c6ae0(char *obj, i32 a, i32 c) {
  u32 flags = JF(u32, 0x1414);
  i32 wasset = (flags >> 22) & 1;
  JF(u32, 0x1414) = flags & 0xffbfffff;
  u8 state = JF(u8, 0x9db);
  if (state == 8) {
    i8 none = -1;
    i32 ok = 1;
    if (a == 0 && (*(u8 *)(JF(char *, 0x112c) + 0x5a) & 4) == 0) {
      ok = 0;
    } else if (JF(char *, 0x1618) == 0) {
      ok = 0;
    }
    if (ok) {
      if (Giz_Check_004875b0(JF(char *, 0x1618)) != 0) {
        a = 0;
      } else {
        a = Unk_HasMatchingListId(JF(char *, 0x1618), obj) == 0;
      }
      AiSetAlert(obj, (nuvec_s *)(obj + 0x80), 0);
      if (a != 0) {
        if (!((JF(u8, 0x1fc) & 0x80) && JF(u8, 0x254) != 0 &&
              JF(f32, 0x10f8) > 0.0f &&
              (JF(f32, 0x10f0) < g_852380 || JF(f32, 0x10f0) > g_851558))) {
          *(char **)(JF(char *, 0x1618) + 0x38) = obj;
          JF(u16, 0x12f6) = GizForces_AngleToForce((nuvec_s *)(obj + 0x5c),
                                                   JF(char *, 0x1618));
          AiSetAlert(obj, (nuvec_s *)(obj + 0x80), 0);
          FUN_004c69f0((JObj *)obj, (u8 *)JF(u32, 0x1624),
                       (JForce *)JF(char *, 0x1618));
          goto check;
        }
      }
      JF(char *, 0x1618) = 0;
    }
    JF(u8, 0x9db) = none;
  check:
    if (JF(i8, 0x9db) == none) {
      GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
    }
    return;
  }
  {
    char *gc = *(char **)(*(char **)(obj + 0x54) + 0x24);
    if ((*(u32 *)(gc + 0x144) & 0x8000000) || (JF(u32, 0x130c) & 0x4000000) ||
        state == 0x12) {
      return;
    }
    if (JF(u8, 0x24d) != 0) {
      if (state == 0xff || (CInfo[(i8)state].flags & 4) != 0) {
        if ((JF(u8, 0x1fc) & 0x80) && c != 0) {
          goto engage;
        }
        if ((*(u8 *)(JF(char *, 0x112c) + 0x5a) & 4) != 0) {
          goto engage;
        }
        if (wasset != 0 && a != 0) {
        engage:
          if (!((*(u8 *)(JF(char *, 0x112c) + 0x5a) & 4) &&
                JF(char *, 0x1618) != 0)) {
            FUN_00489c60(*(void **)(*(char **)&WORLD + 0x47bc), obj);
          }
          if (JF(char *, 0x1618) != 0) {
            JF(f32, 0x98c) = 0.5f;
            JF(u8, 0x9db) = 8;
            NewRumble(*(struct nupad_s **)JF(char *, 0x112c), 0.6f, 0);
            *(char **)(JF(char *, 0x1618) + 0x38) = obj;
            GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
            JF(u16, 0x12f6) = GizForces_AngleToForce((nuvec_s *)(obj + 0x5c),
                                                     JF(char *, 0x1618));
          }
          goto tail;
        }
      }
    }
    if (JF(u8, 0x1fc) & 0x80) {
      FUN_00489c60(*(void **)(*(char **)&WORLD + 0x47bc), obj);
    }
  tail:
    if (JF(char *, 0x1618) != 0 && (JF(u8, 0x1fc) & 0x80) &&
        (JF(u32, 0x130c) & 0x100000) == 0 && JF(u8, 0x24d) != 0) {
      FUN_004c69f0((JObj *)obj, (u8 *)JF(u32, 0x1624),
                   (JForce *)JF(char *, 0x1618));
    }
  }
}
#undef JF

// Keeps FUN_004c6ae0 alive and static until its caller (0x4d8b60) is in this
// file.
void Unk_InlineUser_004c6ae0(char *obj, i32 a, i32 c) {
  FUN_004c6ae0(obj, a, c);
}

// FUNCTION: LEGOBATMAN 0x004c6e90
void FUN_004c6e90(Unk4c6e90Obj *obj, f32 *out, f32 *p) {
  char *o = (char *)obj;
  *(Unk4c6e90V3 *)out = *(Unk4c6e90V3 *)(o + 0x80);
  if (p != NULL) {
    p[1] = g_unk00851344;
  }
  if (*(char *)(o + 0x258) != 0) {
    i32 i = obj->p54->p24->i208;
    if (i != -1) {
      if (obj->p50[i + 5] != 0) {
        f32 *s = (f32 *)(o + 0xbc8 + i * 0x40);
        *(Unk4c6e90V3 *)out = *(Unk4c6e90V3 *)s;
        if (p != NULL) {
          if (*(f32 *)(o + 0x11d8) == 0.0f || *(char *)(o + 0x131d) == 2) {
            i = obj->p54->p24->i209;
            if (i != -1) {
              if (obj->p50[i + 5] != 0) {
                f32 *s2 = (f32 *)(o + 0xbc8 + i * 0x40);
                *(Unk4c6e90V3 *)p = *(Unk4c6e90V3 *)s2;
              }
            }
          }
        }
      }
    }
  }
}

extern f32 ForceThrowGravity;
struct Unk4c6fa0Tgt {
  char pad0[0xe8];
  f32 fe8;
  char padec[0x216 - 0xec];
  u8 b216;
};
struct Unk4c6fa0Obj {
  char pad0[0x1fc];
  u32 f1fc;
  char pad200[0x24c - 0x200];
  u8 b24c;
  char pad24d[0x9a8 - 0x24d];
  Unk4c6fa0Obj *p9a8;
  char pad9ac[0x9db - 0x9ac];
  i8 b9db;
  char pad9dc[0x1140 - 0x9dc];
  Unk4c6fa0Tgt *p1140;
};
void FUN_0040147e(Unk4c6fa0Obj *obj, i32 arg);

// FUNCTION: LEGOBATMAN 0x004c6fa0
void FUN_004c6fa0(Unk4c6fa0Obj *obj, i32 arg) {
  Unk4c6fa0Obj *t;
  switch (obj->b9db) {
  case 8:
    if (obj->f1fc & 0x80) {
      GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
    }
    FUN_0040147e(obj, arg);
    break;
  case 0x1b:
    t = obj->p9a8;
    if (t != NULL) {
      if (t->b9db == 0x1c) {
        t->b9db = (i8)0xff;
        t->p9a8 = NULL;
      }
      obj->p9a8 = NULL;
    }
    FUN_0040147e(obj, arg);
    break;
  case 0x1d:
    if (obj->p1140 != NULL) {
      obj->p1140->b216 &= ~(u8)(1 << obj->b24c);
      if (obj->p1140->b216 == 0) {
        obj->p1140->b216 = 0xff;
      }
      obj->p1140->fe8 = ForceThrowGravity;
      obj->p1140 = NULL;
    }
    obj->b9db = (i8)0xff;
    FUN_0040147e(obj, arg);
    break;
  }
}

i32 Unk_InlineUser_jumping_unk(JObj *o, i32 a, i32 *b, i32 *c) {
  BeastCrushCode(o);
  FUN_004be500((GameObject_s *)o);
  FUN_004be680((GameObject_s *)o);
  FUN_004bfa00((GameObject_s *)o);
  FUN_004b9d10((Obj4b9d10 *)o);
  if (FUN_004bf140((GameObject_s *)o, (GameObject_s *)b))
    return 6;
  if (Unk_004bf280((GameObject_s *)o, (GameObject_s *)b))
    return 5;
  FUN_004c1990((GameObject_s *)o, a);
  FUN_004c1c60(o, c[2], *b, c[0], c[1]);
  FUN_004c2000(o);
  FUN_004c0630(o, 1.0f, a);
  FUN_004c0900(o, 1.0f, a, a);
  FUN_004c4d10((Unk4c4d10 *)o, a);
  FUN_004c4d40((GameObject_s *)o);
  FUN_004c65f0(o, a, *b);
  Unk_PlaySfx59((char *)o);
  FUN_004b8420(o);
  FUN_004c69f0(o, (u8 *)b, (JForce *)c);
  FUN_004c0be0(o, (JBolt *)b, a, a);
  FUN_004b92d0(o);
  if (MovementWalkingSpeedPC(o, 1.0f) > 0.0f)
    return 4;
  IsTurnRequested(o, (u16)a, b, a);
  if (BlockFindAttack(o) != NULL)
    return 2;
  if (BlockFindSpecialAttack(o) != NULL)
    return 3;
  return 0;
}
