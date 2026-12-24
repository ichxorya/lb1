// batman/, movement of the characters (0x004b7b00 to 0x004dabe0): jumping,
// the moves, the beast and the vehicle. One unit in the original: the functions
// call each other's statics by their register conventions. File name unproven.

#include "../gameapi/anim_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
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
struct JCreature {
  u8 pad0[0xe4];
  u32 e4; // 0xe4
};
struct JTube {
  u8 pad0[0x28];
  f32 angle; // 0x28, degrees
  u8 pad2c[0x34 - 0x2c];
  f32 momentum_y; // 0x34
  u8 pad38[0x44 - 0x38];
  u8 flags; // 0x44
};
// A round zone that turns or pulls a vehicle.
struct JPull {
  nuvec_s position; // 0x00
  f32 radius;       // 0x0c
  f32 pull_scale;   // 0x10
  f32 turn_rate;    // 0x14
  u16 angle;        // 0x18
  u8 flags;         // 0x1a, bit 0: pull, bit 1: turn
};
struct JPad {
  u32 pad0[1];
  u32 buttons_held; // 0x4
  u32 pad8[8];
  f32 input_magnitude; // 0x28
  u32 pad2c[4];
  f32 waggle_magnitude; // 0x3c
  u32 pad40[5];
  nuvec_s *operator_data; // 0x54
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
  u32 padd0[2];
  f32 velocity_seek_rate; // 0xd8
  u32 paddc[11];
  f32 turn_rate;            // 0x108
  f32 high_speed_turn_rate; // 0x10c
  f32 acceleration_time;    // 0x110
  f32 deceleration_time;    // 0x114
  u32 pad118[6];
  f32 lean_factor;        // 0x130
  f32 second_lean_factor; // 0x134
  u32 pad138[1];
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
  u32 pad0[1];
  JCreature *creature; // 0x4
  u32 anim_packet[1];  // 0x8
  u32 padc[17];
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
  nuvec_s start_position;     // 0x8c
  nuvec_s initial_position;   // 0x98
  u32 pada4[54];
  f32 unknown_17c; // 0x17c
  u32 pad180[2];
  f32 collision_max_y; // 0x188
  u32 pad18c[20];
  f32 unknown_1dc; // 0x1dc
  f32 unknown_1e0; // 0x1e0
  u32 pad1e4[5];
  u32 flags_1f8;            // 0x1f8
  u32 flags_1fc;            // 0x1fc
  f32 movement_direction_x; // 0x200
  u32 pad204[1];
  f32 movement_direction_z; // 0x208
  u32 pad20c[4];
  f32 unknown_21c;  // 0x21c
  f32 water_height; // 0x220
  u32 pad224[8];
  u8 pad244;
  u8 pad245;
  u16 movement_angle; // 0x246
  u32 pad248[1];
  u8 player_index; // 0x24c
  u8 b24d;         // 0x24d
  u8 pad24e;
  u8 floor_surface; // 0x24f
  u8 pad250;
  u8 pad251;
  u8 pad252;
  u8 water_intersects; // 0x253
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
  f32 unknown_8b0;      // 0x8b0
  f32 contact_normal_x; // 0x8b4
  f32 unknown_8b8;      // 0x8b8
  f32 contact_normal_z; // 0x8bc
  u32 pad8c0[38];
  nuvec_s ai_update_position; // 0x958
  u32 pad964[1];
  f32 f968; // 0x968
  u32 pad96c[3];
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
  u32 pad9b4[2];
  JTube *attached_tube; // 0x9bc
  u32 pad9c0[2];
  u8 pad9c8;
  u8 pad9c9;
  u16 start_angle; // 0x9ca
  u16 w9cc;        // 0x9cc
  u8 pad9ce;
  u8 pad9cf;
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
  u32 pad11e8[27];
  f32 speed_boost;         // 0x1254
  f32 thrust_effect_scale; // 0x1258
  u32 pad125c[3];
  f32 boundary_turn_timer; // 0x1268
  u32 pad126c[35];
  u16 current_input_angle;     // 0x12f8
  u16 previous_boundary_angle; // 0x12fa
  u16 w12fc;                   // 0x12fc
  u16 alternate_animation;     // 0x12fe
  u32 pad1300[1];
  u16 lean_angle_1304; // 0x1304
  i16 lean_angle_1306; // 0x1306
  u16 lean_angle_1308; // 0x1308
  u8 pad130a;
  u8 pad130b;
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
  u8 pad132c;
  u8 pad132d;
  u16 lean_angle_132e; // 0x132e
  u32 pad1330[4];
  f32 turn_seek; // 0x1340
  u32 pad1344[42];
  f32 run_speed_override; // 0x13ec
  u32 pad13f0[7];
  u32 flags_140c; // 0x140c
  u32 flags_1410; // 0x1410
  u32 flags_1414; // 0x1414
  u32 flags_1418; // 0x1418
  u32 pad141c[1];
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
  u32 pad15a0[2];
  u8 pad15a8;
  u8 pad15a9;
  u16 previous_movement_angle; // 0x15aa
  u32 pad15ac[1];
  i16 id; // 0x15b0
  u8 pad15b2;
  u8 pad15b3;
  u32 pad15b4[3];
  u8 unknown_15c0; // 0x15c0
  u8 pad15c1;
  u8 movement_mode; // 0x15c2
  u8 pad15c3;
  u32 pad15c4[14];
  JPull *pull; // 0x15fc
  u32 pad1600[2];
  nuvec_s launch_origin; // 0x1608
  u32 pad1614[11];
  u16 jump_anim; // 0x1640
  u8 pad1642;
  u8 pad1643;
  u8 pad1644;
  u8 pad1645;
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
extern GameObject_s *Player[8];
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
extern WORLDINFO_s *WORLD;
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
static i32 g_unk009cb0c0;

static __inline f32 Unk4b8940Short(f32 a, f32 b) {
  f32 low = a - b;
  if (low < b) {
    return b - low;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004b8940
f32 FUN_004b8940(JObj *o, f32 *out) {
  f32 v;
  if (o->hover_height_override != 1000000000.0) {
    v = o->hover_height_override;
  } else {
    if (((LEVELDATA_s *)((Unk4c3920World *)WORLD)->p12c)->hover_height !=
        0.0f) {
      v = ((LEVELDATA_s *)((Unk4c3920World *)WORLD)->p12c)->hover_height;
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
  g_unk009cb0c0 = 0;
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
        NuVecSub((nuvec_s *)&delta, (nuvec_s *)&object->sock_midpoint,
                 (nuvec_s *)&object->position);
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
              NuVecInvMtxRotate(&delta, &delta,
                                (numtx_s *)object->vehicle_orientation);
              delta.y *= 1.0f / sock->vertical_scale;
              NuVecMtxRotate(&delta, &delta,
                             (numtx_s *)object->vehicle_orientation);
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

// The doubled parentheses are the original's (likely a macro): without them the
// product loads its operands in the other order.
// FUNCTION: LEGOBATMAN 0x004b9a00
void FUN_004b9a00(Unk4b9a00Obj *obj, i32 check_x, i32 check_near,
                  i32 check_far) {
  f32 dist;
  obj->flags |= 0x40000000;
  if (g_unk00a95fa4 < 1.0f) {
    return;
  }
  if (check_x != 0) {
    OnOrInsidePlane(&obj->pos, &g_unk00a960b0, &g_unk00a960bc, 0, 0.0f, &dist);
    if (dist < 1.0f) {
      obj->f1440 +=
          obj->data->game_character->fb0 * 2.0f * (((dist - 1.0f) * -2.0f));
    } else {
      OnOrInsidePlane(&obj->pos, &g_unk00a960c8, &g_unk00a960d4, 0, 0.0f,
                      &dist);
      if (dist < 1.0f) {
        obj->f1440 +=
            (-obj->data->game_character->fb0 * 2.0f) * ((dist - 1.0f) * -2.0f);
      }
    }
  }
  if (check_near != 0) {
    OnOrInsidePlane(&obj->pos, &g_unk00a960e0, &g_unk00a960ec, 0, 0.0f, &dist);
  } else {
    dist = 1000000000.0f;
  }
  if (dist != 1000000000.0 && dist < 1.0f) {
    obj->f1444 +=
        (-obj->data->game_character->fb0 * 2.0f) * ((dist - 1.0f) * -2.0f);
  } else if (check_far != 0) {
    OnOrInsidePlane(&obj->pos, &g_unk00a960f8, &g_unk00a96104, 0, 0.0f, &dist);
    if (dist < 1.0f) {
      obj->f1444 +=
          obj->data->game_character->fb0 * 2.0f * (((dist - 1.0f) * -2.0f));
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
extern const f32 g_unk008510d4;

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
    if (((Unk4b9f70Player *)((TurnView **)Player)[0]) != 0 &&
        (((Unk4b9f70Player *)((TurnView **)Player)[0])->flags & 0x80) != 0) {
      sum += ((Unk4b9f70Player *)((TurnView **)Player)[0])->f1254;
      w += 1.0f;
    }
    if (((Unk4b9f70Player *)((TurnView **)Player)[1]) != 0 &&
        (((Unk4b9f70Player *)((TurnView **)Player)[1])->flags & 0x80) != 0) {
      sum += ((Unk4b9f70Player *)((TurnView **)Player)[1])->f1254;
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

// GLOBAL: LEGOBATMAN 0x0094176c
extern CHARCONTEXTINFO *CInfo;
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 g_unk00aca574;
// GLOBAL: LEGOBATMAN 0x009cf40c
extern JObj *g_unk009cf40c;
// GLOBAL: LEGOBATMAN 0x00936544
extern u16 g_unk00936544;
// GLOBAL: LEGOBATMAN 0x00943428
extern nuvec_s g_unk00943428;
// GLOBAL: LEGOBATMAN 0x009677f4
extern f32 g_unk009677f4;
// GLOBAL: LEGOBATMAN 0x009c5828
extern i32 MiniCutCam;
// GLOBAL: LEGOBATMAN 0x009ca128
extern struct VehiclePadObstacle *g_unk009ca128;
// GLOBAL: LEGOBATMAN 0x009ca180
extern struct VehiclePadObstacle *g_unk009ca180;
// GLOBAL: LEGOBATMAN 0x009ca184
extern struct VehiclePadObstacle *g_unk009ca184;
// GLOBAL: LEGOBATMAN 0x009ca854
extern void *g_unk009ca854;
// GLOBAL: LEGOBATMAN 0x009ca8d8
extern struct Unk4cd9a0Area *g_unk009ca8d8;
// GLOBAL: LEGOBATMAN 0x009cb090
extern f32 g_unk009cb090;
// GLOBAL: LEGOBATMAN 0x0095f728
extern u32 g_unk0095f728;
// GLOBAL: LEGOBATMAN 0x00960478
extern i32 g_unk00960478;
// GLOBAL: LEGOBATMAN 0x00960578
extern i32 g_unk00960578;
// GLOBAL: LEGOBATMAN 0x00960588
extern i32 g_unk00960588;
// GLOBAL: LEGOBATMAN 0x00a97d70
extern f32 g_unk00a97d70;
// GLOBAL: LEGOBATMAN 0x00aca588
extern i32 g_unk00aca588;
extern f32 g_942e18;
struct VehiclePadAnim {
  u8 pad0[0x18];
  u8 flags; // 0x18
};
struct VehiclePadObstacle {
  VehiclePadAnim *anim_set; // 0x00
  u8 pad4[0x1c - 0x04];
  nuvec_s position; // 0x1c
};
struct VehicleContextInfo {
  u8 pad0[8];
  unsigned __int64 flags; // 0x08
};
struct VehicleSplines {
  u8 pad0[0x40];
  struct nugspline_s *outside; // 0x40
  struct nugspline_s *inside;  // 0x44
};
struct VehicleWorld {
  u8 pad0[0x120];
  i32 level_idx; // 0x120
  u8 pad124[0x12c - 0x124];
  LEVELDATA_s *current_level; // 0x12c
  void *area;                 // 0x130
  u8 pad134[0x29cc - 0x134];
  void *sock_sys; // 0x29cc
  u8 pad29d0[0x2b08 - 0x29d0];
  VehicleSplines *splines; // 0x2b08
};
struct Unk5e5a20Obj;
struct Unk_GameObject112c;
struct gameobject_s;
i32 FUN_005a2640(JObj *object, void *sock_sys, i32 level_index);
i32 Techno_FindOperator(void *target, Unk_GameObject112c **pad,
                        GameObject_s **operator_object);
extern "C" i32 AnimSpeedXZ(void *model, i32 animation, f32 *x, f32 *z);
extern "C" f32 NuFsqrt(f32 f);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *out);
u16 SeekRot(u16 current, u16 target, f32 rate);
f32 SeekLinearF(f32 current, f32 target, f32 step);
f32 SeekValF(f32 current, f32 target, f32 rate);
i32 Unk_0065c500(char *obj);
f32 Unk_0065c5b0(JObj *object);
i32 FUN_0065cad0(JObj *object);
i32 FUN_005d0910(JObj *object);
void FUN_005f9e70(JObj *object, f32 *vec);
void FUN_006757a0(JObj *object, nuvec_s *out);
int FUN_005e5a20(Unk5e5a20Obj *o);
i32 FUN_005de070(void *w, GameObject_s *o);
i32 FUN_00419f90(GameObject_s *object);
struct gameobject_s *GetOtherActivePlayer(struct gameobject_s *object);
i32 OutSideSplineArea(nuvec_s *position, nugspline_s *spline, nuvec_s *edge_end,
                      nuvec_s *edge_start, i32 inside);

// Mac: class VuVec (16 bytes, 16-aligned), as far as it is used here.
struct __declspec(align(16)) VuVec {
  f32 x, y, z, w;
  VuVec() {}
  VuVec(const nuvec_s &v, f32 w) : x(v.x), y(v.y), z(v.z), w(w) {}
  VuVec &operator=(const VuVec &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
    return *this;
  }
};

static __forceinline VuVec VuVecNormalised(const VuVec &a) {
  VuVec v;
  NuVec4NormInline(&v.x, (f32 *)&a.x);
  return v;
}
#define VEHICLE_WORLD ((VehicleWorld *)WORLD)

// STUB: LEGOBATMAN 0x004ba1a0
void FUN_004ba1a0(GameObject_s *obj) {
  JObj *object = (JObj *)obj;
  nuvec_s carwash_delta;
  nuvec_s pull_delta;
  nuvec_s a;
  nuvec_s b;
  nuvec_s seek_rates;
  JPad *pad;
  JObj *other;
  JObj *operator_object;
  i32 narrow_yaw;
  f32 requested_speed;
  u16 input_yaw;
  f32 ratio = 0.0f;
  f32 heading_seek_rate = 10.0f;
  f32 rate;
  i32 delta;
  i32 degrees;
  u16 normal_yaw;
  u16 tangent;
  i32 outside;
  i32 inside;
  f32 half;
  f32 decel;
  f32 step;
  f32 speed;
  i32 separate_seek_rates;
  i32 in_pull;
  f32 anim_x;
  f32 anim_z;

  pad = object->pad;
  operator_object = object;
  separate_seek_rates = 0;
  inside = 0;
  in_pull = 0;

  if (g_unk009cf40c == NULL && object->id == g_unk00936544 &&
      VEHICLE_WORLD->current_level == g_unk009ca854 && g_unk009ca128 != NULL) {
    nuvec_s position = g_unk009ca128->position;
    NuVecAdd(&position, &position, &g_unk00943428);
    if (NuVecXZDistSqr(&position, &object->collision_position, &carwash_delta) <
        0.36f) {
      g_unk009cf40c = object;
      if (pad->input_magnitude >
              (object->character_data->game_character->run_speed +
               object->character_data->game_character->walk_speed) *
                  0.5f &&
          (g_unk009ca180 == NULL || g_unk009ca184 == NULL ||
           (g_unk009ca180->anim_set->flags & 4) != 0 ||
           g_unk009ca184->anim_set->flags == 0)) {
        g_unk009cf40c = NULL;
      }
    }
  }
  if (object->pull != NULL) {
    if (NuVecXZDistSqr(&object->pull->position, &object->collision_position,
                       &pull_delta) <
        (f64)object->pull->radius * object->pull->radius) {
      in_pull = 1;
    }
  }
  object->flags_130c &= ~0x40000000;
  object->in_narrow_socket =
      FUN_005a2640(object, VEHICLE_WORLD->sock_sys, VEHICLE_WORLD->level_idx);
  narrow_yaw = object->in_narrow_socket ? object->sock_heading : 0;
  if (!FUN_00631c30((Unk631c30Obj *)object)) {
    object->flags_1310 &= ~8;
  }
  object->w12fc = 0xffff;
  if (object->f11e4 > 0.0f && !FUN_00631c30((Unk631c30Obj *)object) &&
      object->character_context != 0x36 && object->character_context != 0x3a) {
    object->f11e4 -= FRAMETIME;
  }
  requested_speed =
      Techno_FindOperator(object, (Unk_GameObject112c **)&pad,
                          (GameObject_s **)&operator_object)
          ? (pad->input_magnitude >=
                     operator_object->character_data->game_character->run_speed
                 ? object->character_data->game_character->run_speed
             : pad->input_magnitude >=
                     operator_object->character_data->game_character->walk_speed
                 ? object->character_data->game_character->walk_speed
             : pad->input_magnitude >= operator_object->character_data
                                           ->game_character->tiptoe_speed
                 ? object->character_data->game_character->tiptoe_speed
                 : 0.0f)
          : pad->input_magnitude;
  if ((object->flags_130c & 0x20) != 0 && object->character_context != 0x23 &&
      object->character_context != 0x24) {
    FUN_004b9810((Unk4b9810Obj *)object, 0, (Unk4b9810Obj **)&other);
    if (other != NULL) {
      object->movement_facing_angle = object->facing_angle =
          object->movement_angle = other->movement_angle;
      *(nuvec_s *)&object->velocity_x = *(nuvec_s *)&other->velocity_x;
      object->speed_boost = other->speed_boost;
      object->lean_angle_1306 = object->lean_angle_1308 =
          object->lean_angle_1304 = 0;
    }
  } else {
    input_yaw = GamePad_InputAngle((GameObject_s *)object, pad);
    object->flags_130c |= 0x800000;
    object->current_input_angle = input_yaw;
    object->target_velocity.y = 0.0f;
    if (object->boundary_turn_timer > 0.0f) {
      object->boundary_turn_timer -= FRAMETIME;
    }
    if ((object->flags_1410 & 0x4000) != 0) {
      object->movement_angle = object->movement_facing_angle =
          object->facing_angle = input_yaw;
    } else {
      if (object == g_unk009cf40c) {
        object->facing_angle = 0x4000;
        heading_seek_rate = 3.0f;
      } else if (in_pull && (object->pull->flags & 2) != 0) {
        object->facing_angle = object->pull->angle;
        heading_seek_rate = object->pull->turn_rate;
      } else if ((object->character_data->game_character->flags_144 & 0x1000) ==
                 0) {
        if (requested_speed > 0.0f && !FUN_00631c30((Unk631c30Obj *)object) &&
            object->character_context != 0x36 &&
            object->character_context != 0x23 &&
            object->character_context != 0x24 &&
            (object->character_context != 0x17 ||
             (object->flags_1418 & 4) != 0) &&
            !AnimPlaying((ANIMPACKET_s *)object->anim_packet, 12, 1, 1) &&
            !AnimPlaying((ANIMPACKET_s *)object->anim_packet, 6, 1, 1)) {
          ratio = InverseLerpFactor(
              NuFsqrt(object->velocity_x * object->velocity_x +
                      object->velocity_z * object->velocity_z),
              object->character_data->game_character->tiptoe_speed,
              object->character_data->game_character->run_speed);
          if (ratio < 0.0f) {
            ratio = 0.0f;
          } else if (ratio > 1.0f) {
            ratio = 1.0f;
          }
          rate = (object->character_data->game_character->high_speed_turn_rate -
                  object->character_data->game_character->turn_rate) *
                     ratio +
                 object->character_data->game_character->turn_rate;
          if ((object->character_data->game_character->flags_14c & 0x4000000) !=
              0) {
            ratio = NuFabs((f32)RotDiff(object->movement_angle, input_yaw)) *
                    (1.0f / 32768.0f);
            rate =
                (object->character_data->game_character->high_speed_turn_rate -
                 object->character_data->game_character->turn_rate) *
                    ratio +
                object->character_data->game_character->turn_rate;
          }
          if (object->character_context == 0x3a) {
            rate *= 0.666f;
          } else if ((object->character_data->game_character->flags_14c &
                      0x2000) != 0 &&
                     object->character_context != 0x4b) {
            rate *= 0.5f;
          }
          if (object->in_narrow_socket) {
            rate *= (object->speed_boost * -0.25) + 1.0;
          }
          if (object->character_context == 0x70) {
            rate *= 0.7f;
          }
          if ((object->character_data->game_character->flags_14c & 1) != 0) {
            f32 steer;
            i32 size;
            delta = RotDiff(object->movement_facing_angle, input_yaw);
            steer = delta * g_942e18;
            steer = steer / 2730.0;
            if (steer < -1.0f) {
              steer = -1.0f;
            } else if (steer > 1.0f) {
              steer = 1.0f;
            }
            size = abs(delta);
            if (size < 2730) {
              rate *= size / 2730.0;
            }
            object->turn_seek =
                SeekLinearF(object->turn_seek, steer, FRAMETIME * 3.0f);
            object->facing_angle +=
                (u16)(rate * 65536.0f * object->turn_seek * FRAMETIME);
          } else {
            object->facing_angle = TurnRot(object->facing_angle, input_yaw,
                                           (i32)(rate * 65536.0f), NULL);
          }
          if (object->in_narrow_socket) {
            delta = RotDiff(narrow_yaw, object->facing_angle);
            degrees = (i32)((object->speed_boost * -30.0f) + 60.0f);
            if (degrees < 0) {
              degrees = 0;
            }
            if (abs(delta) <= 0x4000) {
              if (delta < degrees * -0x10000 / 360) {
                object->facing_angle = narrow_yaw - (degrees << 16) / 360;
              } else if (delta > (degrees << 16) / 360) {
                object->facing_angle = narrow_yaw + (degrees << 16) / 360;
              }
            } else if (delta > 0 && delta < ((180 - degrees) << 16) / 360) {
              object->facing_angle = narrow_yaw + ((180 - degrees) << 16) / 360;
            } else if (delta < 0 && delta > ((degrees - 180) << 16) / 360) {
              object->facing_angle = narrow_yaw + ((degrees - 180) << 16) / 360;
            }
          }
        } else if (pad->operator_data != NULL &&
                   (((VehicleContextInfo *)CInfo)[(i8)object->character_context]
                        .flags &
                    1) == 0 &&
                   (g_unk00960578 == -1 ||
                    ((i8)object->character_context != g_unk00960578 &&
                     (object->flags_1418 & 0x4000) == 0))) {
          object->facing_angle =
              NuAtan2D(pad->operator_data->x - object->position.x,
                       pad->operator_data->z - object->position.z);
        } else if (object->in_narrow_socket &&
                   (requested_speed == 0.0f ||
                    FUN_00631c30((Unk631c30Obj *)object) ||
                    object->character_context == 0x36 ||
                    object->character_context == 0x3a)) {
          u16 desired_angle;
          if (abs(RotDiff(narrow_yaw, object->facing_angle)) > 0x4000) {
            narrow_yaw = (u16)(narrow_yaw + 0x8000);
          }
          desired_angle = narrow_yaw;
          rate = object->character_data->game_character->turn_rate;
          if (!FUN_00631c30((Unk631c30Obj *)object) &&
              object->character_context != 0x36 &&
              object->character_context != 0x3a) {
            rate *= 0.25f;
          }
          object->facing_angle = TurnRot(object->facing_angle, desired_angle,
                                         (i32)(rate * 65536.0f), NULL);
        } else if ((object->character_data->game_character->flags_14c & 1) !=
                   0) {
          ratio = InverseLerpFactor(
              NuFsqrt(object->velocity_x * object->velocity_x +
                      object->velocity_z * object->velocity_z),
              object->character_data->game_character->tiptoe_speed,
              object->character_data->game_character->run_speed);
          if (ratio < 0.0f) {
            ratio = 0.0f;
          } else if (ratio > 1.0f) {
            ratio = 1.0f;
          }
          rate = (object->character_data->game_character->high_speed_turn_rate -
                  object->character_data->game_character->turn_rate) *
                     ratio +
                 object->character_data->game_character->turn_rate;
          object->turn_seek =
              SeekLinearF(object->turn_seek, 0.0f, FRAMETIME * 2.0f);
          object->facing_angle +=
              (u16)(rate * 65536.0f * object->turn_seek * FRAMETIME);
        }
      }
      if ((object->character_context == 0xff ||
           object->character_context == 0x73 || Unk_0065c500((char *)object) ||
           (g_unk00960588 != -1 &&
            (i8)object->character_context == g_unk00960588)) &&
          object->unknown_15c0 &&
          NuFabs(object->unknown_8b8) < NuSinApprox(0x7555)) {
        if (g_unk00aca574 != 0 &&
            (object->character_data->game_character->flags_13c & 0x10000) ==
                0) {
          normal_yaw =
              NuAtan2D(object->contact_normal_x, object->contact_normal_z);
          if (requested_speed == 0.0f ||
              abs(RotDiff(normal_yaw, object->current_input_angle)) > 0x4000) {
            delta = RotDiff(normal_yaw, object->movement_angle);
            if (abs(delta) > 0x4000) {
              if (delta < 0) {
                tangent = normal_yaw - 0x4000;
              } else {
                tangent = normal_yaw + 0x4000;
              }
              if (object->boundary_turn_timer > 0.0f &&
                  RotDiff(object->previous_boundary_angle, normal_yaw) >
                      0x2aaa &&
                  abs(RotDiff(object->movement_angle, normal_yaw)) >= 0x4000) {
                object->facing_angle =
                    (u16)(object->previous_boundary_angle +
                          0.5f * RotDiff(object->previous_boundary_angle,
                                         normal_yaw) +
                          32768.0f);
                object->flags_1310 |= 8;
                object->boundary_turn_timer = 0.1f;
              } else {
                object->facing_angle = tangent;
                object->previous_boundary_angle = normal_yaw;
                object->boundary_turn_timer = 0.1f;
              }
            }
          }
        }
      } else if (g_unk00aca574 != 0 && (object->flags_1fc & 0x80) != 0 &&
                 object->character_data->game_character->unknown_bc > 0.0f &&
                 (object->flags_1418 & 2) == 0) {
        outside = OutSideSplineArea(&object->collision_position,
                                    VEHICLE_WORLD->splines->outside, &a, &b, 0);
        if (!outside) {
          inside = OutSideSplineArea(&object->collision_position,
                                     VEHICLE_WORLD->splines->inside, &a, &b, 1);
        }
        if ((object->flags_1f8 & 0x400) == 0 && (object->flags_1310 & 8) == 0 &&
            (outside || inside)) {
          nuvec_s edge;
          edge.x = -(b.z - a.z);
          edge.z = b.x - a.x;
          object->facing_angle = NuAtan2D(edge.x, edge.z) + 0x8000;
          object->flags_1310 |= 8;
          object->boundary_turn_timer = 0.1f;
        }
      }
      object->movement_angle = object->movement_facing_angle =
          SeekRot(object->movement_facing_angle, object->facing_angle,
                  heading_seek_rate);
    }
    i32 towed = (object->flags_1414 >> 12) & 1;
    if (towed && object->creature->e4 == 0) {
      seek_rates.x = 0.8f;
    } else {
      seek_rates.x = object->character_data->game_character->velocity_seek_rate;
      if (towed == 1 && object->creature->e4 != 0) {
        seek_rates.x *= 0.8;
      }
      if (object->character_context == 0x2a) {
        if (seek_rates.x < 8.0f) {
          seek_rates.x = 8.0f;
        }
      } else if (object->character_context == 0x36) {
        if (seek_rates.x < 5.0f) {
          seek_rates.x = 5.0f;
        }
      }
    }
    if (g_unk00aca574 == 0 && object->player_index == 0xff &&
        (object->character_data->game_character->flags_13c & 0x40) != 0 &&
        object->takeover_source == NULL) {
      seek_rates.x = 5.0f;
    }
    if (object->movement_direction_x != 0.0f ||
        object->movement_direction_z != 0.0f) {
      object->flags_130c |= 0x40000000;
      object->target_velocity.x = object->movement_direction_x;
      object->target_velocity.z = object->movement_direction_z;
      object->movement_direction_x = object->movement_direction_z = 0.0f;
    } else if (object == g_unk009cf40c) {
      object->target_velocity.x = carwash_delta.x * 3.0f;
      object->target_velocity.z = carwash_delta.z * 3.0f;
      seek_rates.x = 5.0f;
    } else if (in_pull && (object->pull->flags & 1) != 0) {
      object->target_velocity.x = pull_delta.x * object->pull->pull_scale;
      object->target_velocity.z = pull_delta.z * object->pull->pull_scale;
    } else {
      i32 rotate;
      if (object->character_context == 0x70) {
        object->speed_boost = object->f988;
        ratio = 1.0f;
        if (VEHICLE_WORLD->area != NULL &&
            VEHICLE_WORLD->area == g_unk009ca8d8 &&
            object->player_index == 0xff &&
            object->character_data->game_character->run_speed < 4.0f) {
          ratio = 4.0f / object->character_data->game_character->run_speed;
        }
      } else if (object->character_context == 0x3a) {
        object->speed_boost = ratio = 1.0f;
      } else if (object->character_context == 0x36) {
        object->speed_boost = NuSinApprox(
            0x4000 -
            (i32)((1.0f - object->context_timer / object->context_duration) *
                  -65536.0));
        ratio = 1.0f;
      } else if (object->character_context == 0x2a) {
        half = object->context_duration * 0.5f;
        if (object->context_timer >= half) {
          ratio =
              1.0f - (object->context_duration - object->context_timer) / half;
        } else {
          ratio = -(1.0f - object->context_timer / half);
        }
        object->speed_boost = ratio;
        ratio = 1.0f;
      } else if (object->character_context == 0x4b &&
                 object->context_phase == 2) {
        if (object->f988 >= 0.5f) {
          ratio = 1.0f - (1.0f - object->f988) * 2.0f;
        } else {
          ratio = -(1.0f - object->f988 * 2.0f);
        }
        object->speed_boost = ratio;
        ratio = 1.0f;
      } else if (object->character_context == 0x4b &&
                 object->context_phase == 1 &&
                 AnimSpeedXZ(object->character_model, object->context_animation,
                             &anim_x, &anim_z)) {
        object->speed_boost =
            anim_z / object->character_data->game_character->run_speed;
      } else if (g_unk00960578 != -1 &&
                 ((i8)object->character_context == g_unk00960578 ||
                  (object->flags_1418 & 0x4000) != 0)) {
        object->position = object->start_position;
        object->collision_position = object->initial_position;
        object->target_velocity.x =
            SeekValF(object->target_velocity.x, 0.0f, 5.0f);
        object->target_velocity.z =
            SeekValF(object->target_velocity.z, 0.0f, 5.0f);
      } else {
        ratio = 1.0f;
        if (object->player_index != 0xff && g_unk00a97d70 > 0.0f &&
            (MiniCutCam == 0 || (object->flags_1fc & 0x100) == 0)) {
          object->speed_boost = g_unk009cb090;
        } else {
          if (((object->flags_1fc >> 7) & 1) != 0) {
            decel = object->character_data->game_character->deceleration_time;
          } else {
            decel = object->character_data->game_character->deceleration_time *
                    0.25f;
          }
          if (requested_speed > 0.0f && object->character_context != 0x23 &&
              object->character_context != 0x24) {
            if (g_unk00aca588 == 0 && object->water_intersects) {
              ratio = (object->water_height - object->unknown_17c) /
                      object->unknown_1e0;
              if (ratio < 0.0f) {
                ratio = 0.0f;
              } else if (ratio > 0.5f) {
                ratio = g_unk009677f4;
              } else {
                ratio = 1.0f - ratio * 2.0f * (1.0f - g_unk009677f4);
              }
            }
            if (object->run_speed_override != 1000000000.0) {
              speed = FUN_004ba060((GameObject_s *)object,
                                   object->run_speed_override);
            } else {
              speed = FUN_004ba060((GameObject_s *)object, requested_speed);
              if (speed > object->speed_boost) {
                decel =
                    object->character_data->game_character->acceleration_time;
              }
            }
          } else {
            speed = 0.0f;
            if ((g_unk00acb850 == 0 || object->in_narrow_socket) &&
                ((object->flags_1fc >> 7) & 1) != 0 &&
                (object->flags_1414 & 0x8000000) == 0) {
              speed = object->character_data->game_character->idle_speed /
                      object->character_data->game_character->run_speed;
            }
          }
          step = (1.0f / decel) * FRAMETIME;
          object->speed_boost = SeekLinearF(object->speed_boost, speed, step);
        }
      }
      speed = object->character_data->game_character->run_speed *
              object->speed_boost;
      if (object->in_narrow_socket) {
        i32 forwards;
        other = (JObj *)GetOtherActivePlayer((gameobject_s *)object);
        if (other != NULL && other->in_narrow_socket &&
            (forwards = FUN_00419f90((GameObject_s *)object)) ==
                FUN_00419f90((GameObject_s *)other)) {
          nuvec_s direction;
          nuvec_s separation;
          f32 longitudinal;
          f32 distance;
          f32 inner;
          f32 outer;
          f32 amount;
          f32 factor;
          i32 ahead;
          NuVecRotateY(&direction, &v001, object->sock_heading);
          NuVecSub((nuvec_s *)&separation.x, (nuvec_s *)&other->position.x,
                   (nuvec_s *)&object->position.x);
          longitudinal =
              separation.x * direction.x + separation.z * direction.z;
          distance = NuFabs(longitudinal);
          inner = (object->unknown_1dc + other->unknown_1dc) * 2.0f;
          if (distance > inner) {
            outer = (object->unknown_1dc + other->unknown_1dc) * 5.0f + 0.1f;
            amount =
                distance > outer ? 1.0f : (distance - inner) / (outer - inner);
            ahead = forwards ? longitudinal > 0.0f : longitudinal < 0.0f;
            factor = other->dead ? 1.0f : 0.75f;
            if (!ahead) {
              speed *= 1.0f - factor * amount;
            }
          }
        }
      }
      speed *= ratio;
      object->target_velocity.z = speed;
      if (object->character_context == 0x3a) {
        if (object->context_phase == 0) {
          object->target_velocity.x = 0.4f;
        } else {
          object->target_velocity.x = -0.4f;
        }
        object->target_velocity.x *=
            object->character_data->game_character->run_speed;
        rotate = 1;
      } else if (object->character_context == 0x4f) {
        FUN_005d0910(object);
        seek_rates.x = seek_rates.z = seek_rates.y = 2.0f;
        separate_seek_rates = 1;
        rotate = 0;
      } else {
        object->target_velocity.x = 0.0f;
        rotate = 1;
      }
      if (rotate != 0) {
        NuVecRotateY(&object->target_velocity, &object->target_velocity,
                     object->movement_facing_angle);
      }
    }
    FUN_006757a0(object, &object->target_velocity);
    FUN_0065cad0(object);
    if (object->floor_surface == 6) {
      object->target_velocity.x *= 0.6f;
      object->target_velocity.z *= 0.6f;
    }
    if (!separate_seek_rates) {
      seek_rates.y = seek_rates.z = seek_rates.x;
    }
    FUN_005f9e70(object, &seek_rates.x);
    object->velocity_x =
        SeekValF(object->velocity_x, object->target_velocity.x, seek_rates.x);
    object->velocity_z =
        SeekValF(object->velocity_z, object->target_velocity.z, seek_rates.z);
    if (FUN_005e5a20((Unk5e5a20Obj *)object)) {
      if ((object->attached_tube->flags & 0x20) != 0) {
        i32 angle = (i32)(object->attached_tube->angle * 182.04444885253906);
        nuvec_s axis;
        axis.z = NuCosApprox(angle);
        axis.y = 0.0f;
        axis.x = NuSinApprox(angle);
        VuVec direction = VuVecNormalised(VuVec(axis, 1.0f));
        nuvec_s scaled;
        NuVecScaleInline(&scaled.x, &direction.x,
                         object->attached_tube->momentum_y);
        object->target_velocity = scaled;
        object->velocity_x =
            SeekValF(object->velocity_x, object->target_velocity.x, 10.0f);
        object->velocity_y =
            SeekValF(object->velocity_y, object->target_velocity.y, 10.0f);
        object->velocity_z =
            SeekValF(object->velocity_z, object->target_velocity.z, 10.0f);
      } else {
        object->target_velocity.y = object->attached_tube->momentum_y;
        object->velocity_y =
            SeekValF(object->velocity_y, object->target_velocity.y, 10.0f);
      }
    } else if (((object->character_data->game_character->flags_144 >> 17) &
                1) != 0 &&
               (pad->buttons_held & g_unk0095f728) != 0) {
      object->target_velocity.y =
          object->character_data->game_character->run_speed * 0.7f;
      object->velocity_y =
          SeekValF(object->velocity_y, object->target_velocity.y, 3.0f);
    } else if (object->character_context == 0x4b) {
      f32 height = Unk_0065c5b0(object) *
                       (object->collision_max_y - object->unknown_17c) +
                   object->unknown_17c;
      height = object->f968 + height;
      object->target_velocity.y = (object->water_height - height) * 3.0f;
      object->velocity_y =
          SeekValF(object->velocity_y, object->target_velocity.y, 10.0f);
    } else if (((object->character_data->game_character->flags_144 >> 17) &
                1) != 0 &&
               (pad->buttons_held & g_unk0095f728) == 0) {
      object->target_velocity.y =
          -object->character_data->game_character->run_speed * 0.7f;
      object->velocity_y =
          SeekValF(object->velocity_y, object->target_velocity.y, 3.0f);
    } else if ((i8)object->character_context == g_unk00960478) {
      object->velocity_y =
          SeekValF(object->velocity_y, object->target_velocity.y, seek_rates.y);
    } else if (((object->character_data->game_character->flags_144 >> 17) &
                1) != 0) {
      if ((pad->buttons_held & g_unk0095f728) != 0) {
        VEHICLE_WORLD->current_level->hover_height = SeekLinearF(
            VEHICLE_WORLD->current_level->hover_height,
            object->character_data->game_character->unknown_bc, FRAMETIME);
      } else {
        VEHICLE_WORLD->current_level->hover_height =
            SeekLinearF(VEHICLE_WORLD->current_level->hover_height, 0.0f,
                        FRAMETIME * 0.666f);
      }
    }

    if (!(object->character_data->game_character->lean_factor > 0.0f)) {
      object->lean_angle_1304 = SeekRot(object->lean_angle_1304, 0, 10.0f);
    } else {
      i32 lean;
      if (object->boundary_turn_timer > 0.0f ||
          object->character_context == 0x2a ||
          object->character_context == 0x36 ||
          object->character_context == 0x3a) {
        lean = 0;
      } else {
        lean = (i32)(RotDiff(object->previous_movement_angle,
                             object->movement_angle) *
                     object->character_data->game_character->lean_factor /
                     FRAMETIME);
      }
      object->lean_angle_1304 = SeekRot(object->lean_angle_1304, lean, 5.0f);
    }
    if (g_unk00aca574 != 0 && (object->flags_1fc & 0x80) != 0 &&
        object->character_data->game_character->second_lean_factor > 0.0f) {
      i32 lean =
          (i32)(RotDiff(object->previous_movement_angle,
                        object->movement_angle) *
                object->character_data->game_character->second_lean_factor /
                FRAMETIME);
      object->lean_angle_132e = SeekRot(object->lean_angle_132e, lean, 5.0f);
    } else {
      object->lean_angle_132e = 0;
    }
    if ((object->character_data->game_character->flags_14c & 0x8000) != 0 &&
        object->character_context != 0x36 &&
        object->character_context != 0x2a) {
      object->lean_angle_1306 = SeekRot(
          object->lean_angle_1306,
          (u16)(object->pad->input_magnitude /
                object->character_data->game_character->run_speed * -3640.0f),
          3.0f);
    }
  }
  FUN_005de070(WORLD, (GameObject_s *)object);
  if (g_unk00aca574 != 0 ||
      (object->character_data->model_flags & 0x2000) != 0) {
    FUN_004b9d10((Obj4b9d10 *)object);
  }
  object->flags_1310 &= ~0x8000000;
}
#undef VEHICLE_WORLD

// FUNCTION: LEGOBATMAN 0x004bc3a0
i32 Unk_004bc3a0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x004bc3b0
void Jump_AvgPlayerValue() {
  i32 count = 0;
  g_9cb05c = 0.0f;
  if (((TurnView **)Player)[0] != NULL &&
      (((JObj *)((TurnView **)Player)[0])->flags_1fc & 0x80) != 0) {
    g_9cb05c =
        (f32)((f64)((JObj *)((TurnView **)Player)[0])->current_speed_mul + 0.0);
    count = 1;
  }
  if (((TurnView **)Player)[1] != NULL &&
      (((JObj *)((TurnView **)Player)[1])->flags_1fc & 0x80) != 0) {
    g_9cb05c =
        (f32)((f64)((JObj *)((TurnView **)Player)[1])->current_speed_mul +
              (f64)g_9cb05c);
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
i32 FUN_005de070(void *w, GameObject_s *o);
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
    NuMtxGetTranslation((numtx_s *)(b->mtx + j * 64), &p);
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
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void HitRumble(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x004bd3b0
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
void FUN_00686340(numtx_s *m, i32 a);

// FUNCTION: LEGOBATMAN 0x004bd970
void Jump_ContextSway(JObj *o, numtx_s *m) {
  f32 timer;
  f32 pitch_duration;
  f32 turn_duration;
  if (o->character_data->game_character->unknown_bc > 0.0f) {
    timer = o->context_timer;
    g_94343c = 200;
    g_9cb118 = 0x14;
    pitch_duration = (f32)(o->context_duration * 0.5) * 0.5f;
    turn_duration = g_942e48 * o->context_duration;
    if (!(timer < turn_duration))
      return;
    if (pitch_duration > timer) {
      f32 s = NuSinApprox(
          (i32)((1.0f - timer * (1.0f / pitch_duration)) * 16384.0 + 32768.0) +
          0x4000);
      NuMtxPreRotateX(m, (i16)(i32)((s + 1.0) * -3640.0));
    }
    f32 s = NuSinApprox(
        0x4000 - (i32)((1.0f - timer * (1.0f / turn_duration)) * -32768.0));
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
extern GameObject_s *Player[8];
i32 RotDiff(u16 current, u16 target);

// FUNCTION: LEGOBATMAN 0x004bdb80
static void IsTurnRequested(JObj *object, u16 input_angle, i32 *turn,
                            i32 finish_turn) {
  if (object == (JObj *)((TurnView **)Player)[0] ||
      object == (JObj *)((TurnView **)Player)[1]) {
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
          ((TurnWorldView *)((Unk4c3920World *)WORLD))->splines->outside, 0, 0,
          0);
      i32 inside = OutSideSplineArea(
          &object->collision_position,
          ((TurnWorldView *)((Unk4c3920World *)WORLD))->splines->inside, 0, 0,
          1);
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

#include "../nu2api/numath/nuvec.h"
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
extern void FUN_005dd5a0(GameObject_s *p, nuvec_s *pos, i32 a, f32 r,
                         nuvec_s *lo, nuvec_s *hi, i32 b, i32 c, i32 d);
extern void AddPickups(i32 type, i32 a, i32 b, i32 c, nuvec_s *pos,
                       nuvec_s *vel, f32 f1, i32 d, f32 f2, f32 f3,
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
  nuvec_s collision_position; // 0x80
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
          nuvec_s *pos = &object->collision_position;
          f32 r = object->radius * 1.5;
          nuvec_s lo, hi;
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
extern CHARCONTEXTINFO *CInfo;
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
  if (g_ab3960 != 0 && ((Unk4bee60Obj *)g_ab3960)->id == id) {
    return (Unk4bee60Obj *)g_ab3960;
  }
  if (g_ab3964 != 0 && ((Unk4bee60Obj *)g_ab3964)->id == id) {
    return (Unk4bee60Obj *)g_ab3964;
  }
  return 0;
}

static __forceinline Unk4bee60Obj *Unk4bee60FindByFlag(u32 mask) {
  if (g_ab3960 != 0 &&
      (((Unk4bee60Obj *)g_ab3960)->data->game_character->f148 & mask)) {
    return (Unk4bee60Obj *)g_ab3960;
  }
  if (g_ab3964 != 0 &&
      (((Unk4bee60Obj *)g_ab3964)->data->game_character->f148 & mask)) {
    return (Unk4bee60Obj *)g_ab3964;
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
  if ((data->flags_13c & 0x8000) != 0 ||
      (((CInfoEntry *)CInfo)[context].flags & 0x8000) != 0) {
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
          ((Unk4c3920World *)WORLD)->p138,
          g_unk00941774[((Unk4bd420Bits *)&target->context_flags)->bit9 ? 0 : 2]
                       [0],
          &target->collision_position);
      GameCam_HitJudder();
    }
    target->f988 =
        (f32)(qrand() * (f64)(1.0f / 65535.0f) * (f64)0.3f + (f64)0.2f);
  }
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
    if ((((CInfoEntry *)CInfo)[context].flags & 0x8000) != 0 ||
        context == 0x3b || context == 0x39 || context == 0x3c) {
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
                   !(*(u32 *)(((Unk4c3920World *)WORLD)->p12c + 0x64) &
                     0x1000200) &&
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
        (((CInfoEntry *)CInfo)[(i8)target->character_context].flags & 0x8000) !=
            0 ||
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
struct AddPartParams;
extern AddPartParams Default_ADDPART;
// GLOBAL: LEGOBATMAN 0x00a96020
extern f32 g_a96020;
extern "C" void NuSpecialGetRadius(void *sp, nuvec_s *center, f32 *radius);
Unk4c0de0Part *AddPart(Unk4c0de0Add *part);
u32 ObjHitObj_Flags(void *obj);
struct PART_s;
void PartCollide_3D(PART_s *part);

// FUNCTION: LEGOBATMAN 0x004c0de0
void FUN_004c0de0(Unk4c0de0Obj *o) {
  if (o->b9db != 0x5d) {
    return;
  }
  i16 idx = o->s9d2;
  o->b9db = 0xff;
  if (((Unk4c0de0World *)((Unk4c3920World *)WORLD))->lev_objs[idx].active ==
      0) {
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
  p = (*(Unk4c0de0Add *)&Default_ADDPART);
  p.matrix = &m;
  p.velocity = &vc[0];
  NuSpecialGetRadius(
      &((Unk4c0de0World *)((Unk4c3920World *)WORLD))->lev_objs[o->s9d2], &vc[1],
      &p.f14);
  p.f18 = p.f14;
  p.slot = o->s9d2;
  p.special = &((Unk4c0de0World *)((Unk4c3920World *)WORLD))->lev_objs[o->s9d2];
  p.time_step = FRAMETIME;
  p.flags = 0x8100200;
  p.gravity = 0.5f;
  p.object = o;
  p.fa0 = o->b259;
  p.collide = (void *)PartCollide_3D;
  if (((Unk4c0de0World *)((Unk4c3920World *)WORLD))->lev_objs[215].active !=
      0) {
    p.fbc = (u16)(NuFmod(g_a96020, 0.4f) / (f64)0.4f * 65536.0);
  } else if (((Unk4c0de0World *)((Unk4c3920World *)WORLD))
                     ->lev_objs[216]
                     .active == 0 &&
             ((Unk4c0de0World *)((Unk4c3920World *)WORLD))
                     ->lev_objs[217]
                     .active != 0) {
    p.fbc = (u16)(NuFmod(g_a96020, 3.0f) / 3.0 * 65536.0);
  }
  Unk4c0de0Part *part = AddPart(&p);
  if (part == 0) {
    return;
  }
  part->f228 = ObjHitObj_Flags(o);
  if (((Unk4c0de0World *)((Unk4c3920World *)WORLD))->lev_objs[215].active !=
      0) {
    part->f12c = 0x28000;
    return;
  }
  if (((Unk4c0de0World *)((Unk4c3920World *)WORLD))->lev_objs[216].active ==
          0 &&
      ((Unk4c0de0World *)((Unk4c3920World *)WORLD))->lev_objs[217].active !=
          0) {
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
  u64 f = ((CInfoEntry *)CInfo)[o->b9db].flags;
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
      (((CInfoEntry *)CInfo)[(i8)object->character_context].flags & 0x20) !=
          0 ||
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
  if (((Unk4c3920World *)WORLD)->p130 != 0 &&
      (((Unk4c3920World *)WORLD)->p130[0x7c] & 0x40) != 0) {
    return 0;
  }
  for (i32 index = 0; index < 8; ++index) {
    JObj *object = (JObj *)((TurnView **)Player)[index];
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

extern "C" {}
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
    NuVecSub((nuvec_s *)d, (nuvec_s *)&cur, (nuvec_s *)horizontal);
    time = NuVecMag((nuvec_s *)d) / spd;
    NuVecAddScale((nuvec_s *)&cur, (nuvec_s *)q, (nuvec_s *)r, time);
  }
  xz = NuVecXZDist((nuvec_s *)&cur, (nuvec_s *)p, 0);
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
        char *w = ((Unk4c3920World *)WORLD)->p12c;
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

// FUNCTION: LEGOBATMAN 0x004c3920
void FUN_004c3920(char *p) {
  nuvec_s v[3];
  i32 idx = DebrisType004c3920(p);
  // One pass, over the joint pairs FUN_004c4d40 walks four of.
  for (i32 blade = 0; blade < 1; blade++) {
    if (idx != -1 && p[0x258] != 0 &&
        (*(u32 *)(p + 0x130c) & 0x20000000) != 0) {
      char *q = *(char **)(*(char **)(p + 0x54) + 0x24);
      i32 a = ((i8(*)[2])(q + 0x1f8))[blade][0];
      if (a != -1) {
        char *t = *(char **)(p + 0x50);
        if (*(i32 *)(t + a * 4 + 0x14) != 0) {
          i32 b = ((i8(*)[2])(q + 0x1f8))[blade][1];
          if (b != -1 && *(i32 *)(t + b * 4 + 0x14) != 0) {
            v[0] = *(nuvec_s *)(p + 0xbc8 + a * 0x40);
            v[2] = *(nuvec_s *)(p + 0xbc8 + b * 0x40);
            NuVecAdd(&v[1], &v[0], &v[2]);
            NuVecScale(&v[1], &v[1], 0.5f);
            for (i32 i = 0; i < 3; i++) {
              AddGameDebris(((Unk4c3920World *)WORLD)->p138, idx, &v[i]);
            }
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
        f32 plane =
            *(f32 *)(((Unk4c3920World *)WORLD)->p12c + 0xd0) != 2000000.0f
                ? *(f32 *)(((Unk4c3920World *)WORLD)->p12c + 0xd0)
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
          (((CInfoEntry *)CInfo)[target->character_context].flags & 0x8000) !=
              0) {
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
            NuVecSub((nuvec_s *)&difference,
                     (nuvec_s *)&target->collision_position,
                     (nuvec_s *)&object->collision_position);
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
          AddGameDebrisRot((APIDEBRISSYS_s *)((Unk4c3920World *)WORLD)->p138,
                           effect, &points[point],
                           ParticlesPerSecond(10.0f, FRAMETIME), 0, 0);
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
      AddGameDebris(((Unk4c3920World *)WORLD)->p138, effect,
                    &points[nearest_point]);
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
          AddGameDebris(((Unk4c3920World *)WORLD)->p138, effect, &points[i]);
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

// FUNCTION: LEGOBATMAN 0x004c4d40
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
      if (*(i8 *)(o + 0x24c) != -1 && Cheat_IsOn(&g_unk009370c0)) {
        blade = 0;
      } else if (*(i8 *)(o + 0x24c) != -1 && FUN_00426f80((Unk426f80Obj *)go)) {
        blade = 3;
      } else {
        blade = *(i8 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x1f4);
      }
      if (blade != -1) {
        colour.x = ((BladeColour *)g_unk00941774)[blade].colour[0] * brightness;
        colour.y = ((BladeColour *)g_unk00941774)[blade].colour[1] * brightness;
        colour.z = ((BladeColour *)g_unk00941774)[blade].colour[2] * brightness;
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
      NuVecMtxRotate(&dir, &dir, (numtx_s *)obj->joints[idx].m);
      src = &obj->joints[idx].pos;
    } else {
      NuVecRotateY(&dir, &dir, obj->s246);
      src = &obj->pos80;
    }
    if (s->target != 0) {
      NuVecSub((nuvec_s *)&dir, (nuvec_s *)s->target, (nuvec_s *)src);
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
           (((CInfoEntry *)CInfo)[(i8)object->character_context].flags & 4) !=
               0)) {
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
    NuVecSub((nuvec_s *)&delta, (nuvec_s *)position,
             (nuvec_s *)&object->position);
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
      if (state == 0xff || (((CInfoEntry *)CInfo)[(i8)state].flags & 4) != 0) {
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

// batman/move_unk.cpp: placed by tools/new.py; file name unproven.

#include "../gameapi/headtarget.h"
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
extern char g_unk00937060[];
struct CHEAT_s;
i32 Cheat_IsOn(CHEAT_s *cheat);
i32 FaceOpponent(GameObject_s *object, nuvec_s *position);

// FUNCTION: LEGOBATMAN 0x004c95d0
i32 Move_FaceTarget(MvFaceObj *o) {
  MvFaceTarget *t = o->p9a8;
  if (t != 0 && t->b9db == 0x1b && !(t->f130c & 0x80) && !(t->f130c & 0x300) &&
      (o->f68 != 0.0f || o->f70 != 0.0f)) {
    o->f5a = (u16)(NuAtan2D(o->f68, o->f70) + 0x8000);
    if (o->b9df == 4 && Cheat_IsOn((CHEAT_s *)&g_unk00937060[0])) {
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
extern nuvec_s v000;
extern i32 VehicleArea;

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
extern GAMECAMERA_s *GameCam;
// GLOBAL: LEGOBATMAN 0x00a96128
extern MoveNuCam *pNuCam;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void ResetShadowMapRendering(void);
void EnableShadowMapRendering(i32 enable);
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

extern "C" f32 NuFsqrt(f32 f);
i32 NuAngAdd(i32 a, i32 b);
u16 SeekRot(u16 current, u16 target, f32 rate);
f32 SeekValF(f32 current, f32 target, f32 rate);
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
  NuMtxMulR(&matrix, &matrix, &((MoveGameCam *)GameCam)->render_mtx);
  NuMtxTranslate(&matrix, &draw_position);
  NuSpecialDrawAtAlpha(&WORLD->lev_objs[model].special, &matrix, alpha);
  model++;
  if (WORLD->lev_objs[model].active != 0) {
    NuMtxSetScale(&matrix, &scale);
    angle = (u16)(i32)((f64)NuFmod(GameTimeElapsed, 16.777f) /
                       16.777000427246094 * 65536.0);
    NuMtxRotateZInline(&matrix.m00, angle);
    NuMtxMulR(&matrix, &matrix, &((MoveGameCam *)GameCam)->render_mtx);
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
          FUN_004c69f0((JObj *)object, (u8 *)object->gizforce_target_object,
                       (JForce *)force);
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
  GameCam_Blend((GAMECAMERA_s *)((MoveGameCam *)GameCam), 0.5f, 0.0f, 1);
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
void PartRandomizeSeedsUnk(char *p);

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
      Cheat_IsOn((CHEAT_s *)&g_unk00937060[0])) {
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
          Cheat_IsOn((CHEAT_s *)&g_unk00937060[0])) {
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
extern CHARCONTEXTINFO *CInfo;
struct GAMEPAD_s;
struct Unk4c6fa0Obj;
// 0x40147e is the thunk of 0x4c6980 (saga EndForce), 0x4c6fa0 is ReleaseForce.
void FUN_0040147e(Unk4c6fa0Obj *obj, i32 arg);
void FUN_004c6fa0(Unk4c6fa0Obj *obj, i32 arg);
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
      SetObjAsHeadTarget((GameObject_s *)object, (GameObject_s *)target, 3,
                         1.0f, 0.0f, 0.0f);
      SetObjAsHeadTarget((GameObject_s *)target, (GameObject_s *)object, 3,
                         1.0f, 0.0f, 0.0f);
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
              GameCam_Blend((GAMECAMERA_s *)((MoveGameCam *)GameCam), 0.5f,
                            0.0f, 1);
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
              (((MoveCInfo *)CInfo)[(i8)object->character_context].flags & 4) !=
                  0 ||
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
        if ((((MoveCInfo *)CInfo)[(i8)candidate->character_context].flags &
             0x8000) != 0) {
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
      SetObjAsHeadTarget((GameObject_s *)object, (GameObject_s *)best, 3, 1.0f,
                         0.0f, 0.0f);
      if (pressed != 0) {
        object->context_timer = 0.0f;
        object->force_target = best;
        object->context_duration = 0.3f;
        object->character_context = 0x1b;
        GameCam_Blend((GAMECAMERA_s *)((MoveGameCam *)GameCam), 0.5f, 0.0f, 1);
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

struct NetCharView;
i32 NetCharMatches(NetCharView *p, i32 v);
// GLOBAL: LEGOBATMAN 0x009c5828
extern i32 MiniCutCam;
i32 SuperWeirdo(GameObject_s *object);
struct Unk5e6220Target;
void PlayGruntSfx(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x004c83e0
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
  i32 candidate_second;
  MoveObj *candidate;
  f32 distance;

  if (object->character_context == 0x1b ||
      (object->flags_e20 & 0x100000) != 0 ||
      (object->player_index != -1 && MiniCutCam != 0) ||
      (object->flags_e20 & 0x4000000) != 0) {
    return;
  }

  if (object->pad->wbits.forced_flag) {
    activate = 1;
  }
  if (!(object->flags_1fc & 0x80) && object->pad->wbits.forced_flag == 0) {
    return;
  }
  if (object->ground_flags == 0) {
    return;
  }
  if (object->character_context != 0xff &&
      !NetCharMatches((NetCharView *)object, 0x1b) &&
      (((MoveCInfo *)CInfo)[(i8)object->character_context].flags & 4) == 0 &&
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
    candidate_second = second_style;
    if ((best->character_data->model_flags & 0x10) == 0 &&
        (best->character_data->config->flags_13c & 0x40) != 0 &&
        best->model->data->i104 != 0) {
      candidate_direct = 1;
    } else if (choke_style == 0 && second_style == 0) {
      if ((best->character_data->model_flags & 0x10) == 0 &&
          best->model->data->i104 != 0) {
        candidate_direct = 1;
      } else if (best->model->data->i0ac == 0 &&
                 ((best->character_data->model_flags & 0x10) == 0 ||
                  best->model->data->i14 == 0)) {
        return;
      }
    } else if (second_style != 0) {
      if (best->model->data->i150 == 0) {
        if ((best->character_data->model_flags & 0x10) == 0) {
          return;
        }
        candidate_direct = 0;
        candidate_second = 0;
        candidate_choke = 0;
      }
    } else if (best->model->data->i14c == 0) {
      if ((best->character_data->model_flags & 0x10) == 0) {
        return;
      }
      candidate_direct = 0;
      candidate_second = 0;
      candidate_choke = 0;
    }
    selected_direct = candidate_direct;
    selected_second = candidate_second;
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
          (((MoveCInfo *)CInfo)[(i8)candidate->character_context].flags &
           0x8000) != 0 ||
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
          candidate_direct = 0;
          candidate_second = 0;
          candidate_choke = 0;
        }
      } else if (candidate->model->data->i14c == 0) {
        if ((candidate->character_data->model_flags & 0x10) == 0) {
          continue;
        }
        candidate_direct = 0;
        candidate_second = 0;
        candidate_choke = 0;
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
    SetObjAsHeadTarget((GameObject_s *)object, (GameObject_s *)best, 3, 1.0f,
                       0.0f, 0.0f);
    if (activate == 0 && !NetCharMatches((NetCharView *)object, 0x1b)) {
      return;
    }

    object->context_timer = 0.0f;
    object->force_target = best;
    object->context_duration = 0.3f;
    object->character_context = 0x1b;
    object->context_phase = 0;
    GameCam_Blend((GAMECAMERA_s *)((MoveGameCam *)GameCam), 0.5f, 0.0f, 1);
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
              Cheat_IsOn((CHEAT_s *)&g_unk00937060[0])) {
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

// FUNCTION: LEGOBATMAN 0x004cab90
static void Unk_004cab90(MvAnim004cab90 *o) {
  if (GetAnimBlendMode() == 1) {
    return;
  }
  i16 b = o->s1302;
  if (b == -1 && o->req42 != o->cur40) {
    u32 rf = APIActionInfo[o->req42].flags;
    if (((rf & 7) != 0 || o->req42 == 1 || o->req42 == 0x19) &&
        (APIActionInfo[o->cur40].flags & 7) != 0) {
      if ((rf & 4) == 0) {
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
  } else {
    o->f1218 = 0.1f;
    o->s1300 = -1;
  }
  if (o->s1300 == -1 && o->req42 != o->cur40) {
    u32 rf = APIActionInfo[o->req42].flags;
    if ((APIActionInfo[o->req42].flags & 7) != 0 &&
        (o->cur40 == 1 || o->cur40 == 0x19) && (rf & 4) == 0) {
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
        if (o->b39 == 0 && (o->cur40 == 1 || o->cur40 == 0x19) &&
            ((APIActionInfo[o->req42].flags & 1) ||
             (APIActionInfo[o->req42].flags & 2))) {
          o->req42 = o->cur40;
          o->s1302 = o->cur40;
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
  *(u32 *)(a + 0x1114) = ((u32 *)&v000)[0];
  *(u32 *)(a + 0x1118) = ((u32 *)&v000)[1];
  *(u32 *)(a + 0x111c) = ((u32 *)&v000)[2];
  *(u32 *)(a + 0x130c) |= 0x800;
  *(char **)(a + 0x1150) = ((void *)VehicleArea) ? 0 : b;
  return 1;
}
// FUNCTION: LEGOBATMAN 0x004cb750
i32 FUN_004cb750(Unk004cb750Obj *obj, Unk004cb750Src *src) {
  obj->pos[0] = src->pos[0];
  obj->pos[1] = src->pos[1];
  obj->pos[2] = src->pos[2];
  obj->dir[0] = ((u32 *)&v000)[0];
  obj->dir[1] = ((u32 *)&v000)[1];
  obj->dir[2] = ((u32 *)&v000)[2];
  obj->flags |= 0x800;
  obj->area = ((void *)VehicleArea) ? 0 : src;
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
  object->collision_target = ((void *)VehicleArea) != 0 ? NULL : target;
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

// FUNCTION: LEGOBATMAN 0x004cbb40
void Unk_004cbb40(MoveObj *object, nuvec_s *out) {
  *out = object->collision_position;
}

// FUNCTION: LEGOBATMAN 0x004cbb70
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
    lead = 1.0f - object->context_timer / object->context_duration;
    if (lead > (f64)0.2f && lead < 0.666f) {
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
    if ((object->character_data->config->flags_148 & 0x200000) != 0) {
      bolt_id = PlayerItems_GetSlotValue((Unk415bc0Obj *)object,
                                         FireBoltCreatureLarge);
    } else {
      bolt_id = PlayerItems_GetSlotValue((Unk415bc0Obj *)object,
                                         FireBoltCreatureSmall);
    }
  } else {
    bolt_id = PlayerItems_GetSlotValue((Unk415bc0Obj *)object,
                                       FireBoltCreatureDefault);
  }
  bolt = (MoveBolt *)BoltType_FindByID(bolt_id, (BTWorld_s *)WORLD);
  target_mode = (bolt->flags & 0x4000) != 0 ? 0 : 1;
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
        if (((void *)VehicleArea) != 0 &&
            (target->character_data->model_flags & 0x2000) != 0) {
          angle = NuAtan2D(target->velocity_x, target->velocity_z) + 0x4000;
          NuVecRotateY(&lateral, &v001, angle);
          lead = MoveFabs(lateral.x * direction.x + lateral.z * direction.z);
          f64 half = lead * 0.5;
          lead = half * bolt->duration;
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
              object->attack_target_velocity[0] = ((u32 *)&v000)[0];
              object->attack_target_velocity[1] = ((u32 *)&v000)[1];
              object->attack_target_velocity[2] = ((u32 *)&v000)[2];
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
  FUN_004c0be0((JObj *)object, (JBolt *)NULL, bolt_id, 3);
  object->quick_shoot_timer = fire_delay;
  object->bolt_fire_phase = object->bolt_fire_phase == 0;
}

// Keeps the register-convention FireCode alive until Move_VEHICLE/Move_CANNON
// are ported.
void MoveFireKeep(MoveObj *object, i32 pressed, i32 held, f32 fire_delay,
                  f32 delay_threshold) {
  FireCode(object, pressed, held, fire_delay, delay_threshold);
}

// GLOBAL: LEGOBATMAN 0x00936518
extern i16 MoveAimCharacterId;

// FUNCTION: LEGOBATMAN 0x004cb370
void Unk_004cb370(char *part) {
  *(u32 *)(part + 0x10c) = (*(u32 *)(part + 0x10c) & ~0x4000) | 0x80;
  PartRandomizeSeedsUnk(part);
}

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
      (((MoveCInfo *)CInfo)[(i8)object->character_context].flags &
       0x10000000000ull) == 0) {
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
    if ((((MoveCInfo *)CInfo)[*(char *)(o + 0x9db)].flags & 0x8000) == 0 &&
        (((MoveCInfo *)CInfo)[*(char *)(o + 0x9db)].flags & 0x40000000000ULL) ==
            0 &&
        b) {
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
void MoveBeastStartFallKeep(MoveObj *object) { BeastStartFallCode(object); }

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
extern WORLDINFO_s *WORLD;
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
struct AddPartParams;
extern AddPartParams Default_ADDPART;
// GLOBAL: LEGOBATMAN 0x00963240
extern i32 g_unk00963240;
// GLOBAL: LEGOBATMAN 0x009cb078
extern nuvec_s poopos[2];
void PlaySfxAndSetVolume(char *name, nuvec_s *pos, f32 volume);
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
  if (g_unk00963240 != -1 &&
      ((Unk4cd9a0World *)WORLD)->lev_objs[g_unk00963240].active != 0) {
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
            PooAddPart params = (*(PooAddPart *)&Default_ADDPART);
            nuvec_s center;
            numtx_s matrix;
            NuMtxSetRotationXInline((f32 *)&matrix, qrand());
            NuMtxRotateYInline((f32 *)&matrix, qrand());
            NuMtxRotateZInline((f32 *)&matrix, qrand());
            NuMtxTranslate(&matrix, &position);
            params.matrix = &matrix;
            params.velocity = &velocity;
            NuSpecialGetRadius(
                &((Unk4cd9a0World *)WORLD)->lev_objs[g_unk00963240].special,
                &center, &params.radius);
            params.radius2 = params.radius;
            params.gravity = -6.0f;
            params.id = g_unk00963240;
            params.special =
                &((Unk4cd9a0World *)WORLD)->lev_objs[g_unk00963240].special;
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
extern i16 g_unk00936454;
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
void FUN_004cdb70(Unk4cdef0Obj *o, void *p);
extern f32 g_942e40;
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void HitRumble(GameObject_s *object);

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
extern GameObject_s *Player[8];
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
void AddVariableShotDebrisEffect(i32 effect, f32 *pos, i32 a, i32 b, i32 c);
void ObjHitObj(void *a, void *b, i32 c, i32 d, i32 e, i32 f);

// FUNCTION: LEGOBATMAN 0x004cd9a0
static void FUN_004cd9a0(Unk4cd9a0Obj *obj) {
  if (obj->b15c7 > 1) {
    if (obj->f1158 != 0 && obj->b24c == 0xff) {
      u8 mask = 0x80;
      for (i32 i = 0; i < 2; i++) {
        Unk4cd9a0Obj *p = ((Unk4cd9a0Obj **)Player)[i];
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
  i32 effect = ((Unk4cd9a0World *)WORLD)->sys->ent->f12c;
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
  f32 distance_squared = NuVecDistSqr((nuvec_s *)obj->v80, (nuvec_s *)obj->v94c,
                                      (nuvec_s *)&delta);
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
    f32 d = NuVecDistSqr((nuvec_s *)obj->v80, (nuvec_s *)obj->v94c, 0);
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
  } else if (obj->f15b0 == (*(u16 *)&g_unk00936454)) {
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
    ((MoveUnk4cc9f0Obj *)obj)->Update();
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
    Unk_004cab90((MvAnim004cab90 *)obj);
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
        AddVariableShotDebrisEffectTimed1(
            ((Unk4cd9a0World *)WORLD)->sys->ent->f12c, &obj->v80, 10, FRAMETIME,
            0, 0, 0);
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
void SeekVec(nuvec_s *result, nuvec_s *current, nuvec_s *target, f32 rate);
void NewRumble(nupad_s *pad, float strength, i32 a);
void NewBuzz(nupad_s *pad, float duration, i32 a);

// FUNCTION: LEGOBATMAN 0x004ce720
void TractorBeamCode(GameObject_s *object) {
  f32 range;
  f32 range_squared;
  i32 index;
  if (object == 0 || ((Unk4cd9a0World *)WORLD)->area == 0 ||
      (((Unk4cd9a0World *)WORLD)->area->flags & 1) == 0) {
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
          ((Unk4cd9a0World *)WORLD)->sys->ent->f528, &object->position, 90,
          FRAMETIME, z, y, 0);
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

// The extra parentheses number the expressions as the original's: that order
// decides which operand of `pad & button` is read first.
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
    rate = ((f32)RotDiff(*(u16 *)((char *)object + 0x15aa), object->u246) /
            FRAMETIME);
    if (pad->f28 > 0.0f || (object->p54->p24->flags14c & 1) != 0) {
      t = InverseLerpFactor(NuFsqrt(object->velocity.x * object->velocity.x +
                                    object->velocity.z * object->velocity.z),
                            object->p54->p24->tiptoe_speed,
                            object->p54->p24->run_speed);
      f32 max_turn = ((*(f32 *)((char *)object->p54->p24 + 0x10c) -
                       *(f32 *)((char *)object->p54->p24 + 0x108)) *
                          t +
                      *(f32 *)((char *)object->p54->p24 + 0x108));
      rate = ((f32)RotDiff(*(u16 *)((char *)object + 0x15aa), object->u246) /
              FRAMETIME);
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
        if (((Unk4cd9a0World *)WORLD)->lev_objs[id].active != 0 &&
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
          PooAddPart params = (*(PooAddPart *)&Default_ADDPART);
          params.radius = 0.1f;
          params.radius2 = 0.1f;
          params.gravity = -10.0f;
          params.matrix = &matrix;
          params.velocity = &velocity;
          params.special = &((Unk4cd9a0World *)WORLD)->lev_objs[id].special;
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

  if (((Unk4cd9a0World *)WORLD)->area != 0 &&
      ((Unk4cd9a0World *)WORLD)->area == g_unk009ca8d8 &&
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
                ((Unk4ceac0Effect *)((Unk4cd9a0World *)WORLD)
                     ->sys->ent)[effects[j]]
                    .effect,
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
// GLOBAL: LEGOBATMAN 0x00a94780
extern MvActInfo004cab90 *APIActionInfo;
i32 GetAnimBlendMode(void);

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
      Unk_004cab90((MvAnim004cab90 *)obj);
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
      ((MoveUnk4cc9f0Obj *)object)->Update();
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
      Unk_004cab90((MvAnim004cab90 *)object);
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
    Unk_004cab90((MvAnim004cab90 *)obj);
  } else {
    if (obj->requested_anim != 5) {
      Unk4cfe00Info *info = *(Unk4cfe00Info **)((char *)obj + 0x112c);
      if ((info->b5a & 2) == 0 && info->f28 > 0.0f) {
        Beast_ChooseAnim((BeastView *)obj);
      }
    }
    Unk_004cab90((MvAnim004cab90 *)obj);
  }
}

i32 RotDiff(u16 current, u16 target);
extern "C" f32 NuFsqrt(f32 f);

// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 g_unk00aca574;

// FUNCTION: LEGOBATMAN 0x004cfc70
void FUN_004cfc70(GameObject_s *obj) {
  Unk_GameObject112c *info = obj->p112c;
  if ((CInfo[obj->b9db].flags & 0x10) != 0 &&
      ((void **)obj->p50->p0c)[obj->s9d0] != 0) {
    obj->requested_anim = obj->s9d0;
  } else if ((obj->flags1310 & 0x10000000) == 0 || g_unk00aca574 != 0) {
    if (*(i16 *)((char *)obj + 0x1632) != -1 &&
        ((void **)obj->p50->p0c)[*(i16 *)((char *)obj + 0x1632)] != 0) {
      obj->requested_anim = *(i16 *)((char *)obj + 0x1632);
    } else {
      obj->requested_anim = obj->s162c;
    }
    NuFsqrt(obj->velocity.x * obj->velocity.x +
            obj->velocity.z * obj->velocity.z);
    RotDiff(*(u16 *)((char *)obj + 0x15aa), obj->u246);
    if (info->f28 > (f64)0.8f && ((void **)obj->p50->p0c)[0x26] != 0) {
      obj->requested_anim = 0x26;
    } else if (info->f28 > (f64)0.8f && ((void **)obj->p50->p0c)[0x4f] != 0) {
      obj->requested_anim = 0x4f;
    }
  } else {
    if (obj->s162c != -1 && ((void **)obj->p50->p0c)[obj->s162c] != 0) {
      obj->requested_anim = obj->s162c;
    } else {
      obj->requested_anim = *(i16 *)((char *)obj + 0x1632);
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
extern i16 g_unk009364cc;
// GLOBAL: LEGOBATMAN 0x00936518
extern u16 g_unk00936518;
// GLOBAL: LEGOBATMAN 0x00936514
extern u16 g_unk00936514;
// GLOBAL: LEGOBATMAN 0x00961a88
extern i16 g_unk00961a88;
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
f32 SeekValF(f32 current, f32 target, f32 rate);
i32 FUN_0050d6a0(void);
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
  if (object->character == g_unk00936438 &&
      ((Unk4cd9a0World *)WORLD)->level == g_unk009ca80c &&
      object->b24c == 0xff && object->context == 0x4f) {
    special = 1;
    hover_height = 1.0f;
  } else if (object->character == g_unk009364d4 &&
             ((Unk4cd9a0World *)WORLD)->level == g_unk009ca810 &&
             object->b24c == 0xff && object->context == 0x4f) {
    special = 1;
    hover_height = 1.4f;
  } else if (object->character == g_unk009364d8 &&
             ((Unk4cd9a0World *)WORLD)->level == g_unk009ca878 &&
             object->b24c == 0xff && object->context == 0x4f) {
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
       (((*(u16 *)&g_unk00961a88) == 0xffff ||
         object->action != (*(u16 *)&g_unk00961a88)) &&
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
  if ((((Unk4cd9a0World *)WORLD)->level->flags & 0x40000) != 0 &&
      gravity == NULL && !object->data->type->gravity) {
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
        if (object->character == (*(u16 *)&g_unk009364cc) &&
            ((Unk4cd9a0World *)WORLD)->level == g_unk009ca85c &&
            object->b24c == 0xff) {
          object->water_height = 14.0f;
        }
        if (object->character == (*(u16 *)&g_unk009364cc) &&
            ((Unk4cd9a0World *)WORLD)->level == g_unk009ca860 &&
            object->b24c == 0xff) {
          object->water_height = 20.0f;
        }
        if (object->character == (*(u16 *)&g_unk009364cc) &&
            ((Unk4cd9a0World *)WORLD)->level == g_unk009ca864 &&
            object->b24c == 0xff) {
          object->water_height = 40.0f;
        }
        FUN_004b8940((JObj *)object, &target_velocity);
        floor_height = object->water_height + target_velocity;
        if (object->hover_override != 1.0e9) {
          floor_height = object->hover_override + floor_height;
        }
        floor_height += FUN_004b8690((Unk4b8690Obj *)object);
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
      offset = FUN_004b8690((Unk4b8690Obj *)object);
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
        f32 height = FUN_004b8940((JObj *)obj, 0);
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
extern u32 *g_unk00942cb0;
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
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
i32 NuAtan2D(f32 dx, f32 dy);
void *FUN_00601460(void *grabber, void *out);
i32 FaceOpponent(Unk4d1100Obj *object, nuvec_s *position);
i32 FUN_004f4280(Unk4d1100Obj *object);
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

#define WORLD_4D1100 ((Unk4d1100World *)((Unk4cd9a0World *)WORLD))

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
    FUN_004b9810((Unk4b9810Obj *)object, 0, (Unk4b9810Obj **)&vehicle);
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
      heading_handled = Move_FaceTarget((MvFaceObj *)object);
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
               (((Unk4d1100Action *)g_unk00942cb0)[object->context_animation]
                    .flags &
                0xe000) != 0) {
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
                    object->id15b0 == (*(u16 *)&g_unk00936454)) &&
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
        // Parentheses as in Animate_VEHICLE, for the products below.
        factor = (((object->character_data->game_character->f10c -
                    object->character_data->game_character->turn_rate) *
                   factor) +
                  object->character_data->game_character->turn_rate);
        turn_rate = (factor * 8.0f);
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
      move_vertical =
          ForcePushed_SetTargetMom((MoveObj *)object, &seek_rates.x);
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
            turn_rate = MovementWalkingSpeedPC((JObj *)object, 1.0f);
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
extern WORLDINFO_s *WORLD;
extern f32 FRAMETIME;
extern char *AREA_9ca8e8, *AREA_9ca928, *AREA_9ca900, *AREA_9ca938;
void DropInOutCode(GameObject_s *o);
void ApplyGravity(GameObject_s *o, void *a, f32 b, f32 c, void *d);
i32 KillGameObject(void *obj, i32 a, i32 b);
void Unk_00401438(GameObject_s *o);
f32 Unk_0065c5b0(char *obj);
f32 SeekValF(f32 current, f32 target, f32 rate);
char *FUN_005de890(WORLDINFO_s *w, nuvec_s *pos, f32 r, i32 flags);

struct ANIMPACKET_s;
struct CHARACTERMODEL_s;
struct BoltTypeKw_s;
struct BTWorld_s;
struct GizmoBlowUp_s;
struct MoveVehBoltSys {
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

struct MoveVehCInfoEntry {
  u64 pad0;
  u64 flags; // 0x08
};
// GLOBAL: LEGOBATMAN 0x0094176c
extern CHARCONTEXTINFO *CInfo;
struct MoveVehBladeInfo {
  i16 glow; // 0x02 from table start
  i16 hit_effect;
  i16 effect_6;
  i16 effect_8;
  u8 colour[3];
  u8 padb[5];
};
// GLOBAL: LEGOBATMAN 0x00941772
extern MoveVehBladeInfo BladeTab[];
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
// FUNCTION: LEGOBATMAN 0x004d5290
void MovePlayer_NETWORK(GameObject_s *o) {
  char *object = (char *)o;
  f32 turn_override = 0.0f;
  f32 turn_rate = 8.0f;
  i32 direct_turn;
  i32 glow_model;
  if (*(u32 *)(OF(char *, 0x54) + 4) & 0x2000) {
    OF(u8, 0x1325) = (u8)FUN_005a2640(
        (u8 *)object,
        (SndBank *)*(void **)((char *)((DragWorld *)WORLD) + 0x29cc),
        *(i32 *)((char *)((DragWorld *)WORLD) + 0x120));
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
  if ((OF(u32, 0x1410) & 0x80000) &&
      !(((CInfoEntry *)CInfo)[OF(i8, 0x9db)].flags & 1) &&
      (g_unk00960578 == -1 ||
       (OF(i8, 0x9db) != g_unk00960578 && !(OF(u32, 0x1418) & 0x4000)))) {
    OF(u16, 0x5a) += 0x8000;
  }
  if (OF(u32, 0x1410) & 0x4000) {
    OF(u16, 0x58) = OF(u16, 0x5a);
    OF(u16, 0x246) = OF(u16, 0x5a);
  } else if (!direct_turn &&
             (turn_override != 0.0f ||
              (((CInfoEntry *)CInfo)[OF(i8, 0x9db)].flags & 0x200000000ULL) ||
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
  ForcePushCode((MoveObj *)o, 0, 0);
  OF(f32, 0xb78) = 1.0f;
  ForceGlowCode((MoveObj *)o, glow_model);
  TorpedoCode(o, 0, 0.0f);
  WorldInfo_CurrentlyActive();
  OF(f32, 0x218) = OF(f32, 0x21c);
  OF(u32, 0x1410) &= ~0x40000;
  OF(nuvec_s, 0x8c) = OF(nuvec_s, 0x5c);
  OF(nuvec_s, 0x98) = OF(nuvec_s, 0x80);
  OF(u8, 0x24e) = OF(u8, 0x24d);
  OF(u16, 0x15aa) = OF(u16, 0x246);
  Unk_0066d180(o);
  if (OF(i8, 0x24c) != -1) {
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
  BoltTypeKw_s *bolt =
      BoltType_FindByID(bolt_id, (BTWorld_s *)((DragWorld *)WORLD));
  ((MoveVehBoltSys *)BoltSys)->shoot_direction(o, &direction, bolt);
  range = *(f32 *)((char *)BoltType_FindByID(
                       bolt_id, (BTWorld_s *)((DragWorld *)WORLD)) +
                   0x10) *
          (f64) *
          (f32 *)((char *)BoltType_FindByID(bolt_id,
                                            (BTWorld_s *)((DragWorld *)WORLD)) +
                  0x14);
  range_squared = range * range;
  target = TargetGameObject(o, (nuvec_s *)(object + 0x80), &direction, range,
                            range_squared, 0, 1, 0, bolt_id, 0.0f, NULL, 0);
  if (target != NULL) {
    FUN_004cb620(object, (char *)target);
  } else if ((OF(u8, 0x1fc) & 0x80) != 0 &&
             FUN_0048a980(*(void **)((char *)((DragWorld *)WORLD) + 0x2b0c),
                          ((DragWorld *)WORLD), o, (nuvec_s *)(object + 0x80),
                          &direction, range, range_squared, 1, 0,
                          bolt_id) == 0) {
    void *blowup = FUN_005ddcd0(o, (nuvec_s *)(object + 0x80), &direction,
                                range, range_squared, 1, 0, bolt_id, 0);
    if (blowup != NULL) {
      FUN_004cb750((Unk004cb750Obj *)o, (Unk004cb750Src *)blowup);
    } else {
      void *part = FUN_005f80c0(o, (nuvec_s *)(object + 0x80), &direction,
                                range, range_squared, 1, bolt_id);
      if (part != NULL) {
        FUN_004cb7e0((Unk004cb7e0Obj *)o, (Unk004cb7e0Src *)part);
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
  FUN_004c0be0(
      (JObj *)object, (JBolt *)NULL, PlayerItems_GetSlotValue(o, g_unk00961c20),
      AnimListFrame(OF(CHARACTERMODEL_s *, 0x50), OF(i16, 0x9d0), 1) > 1.0f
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
            (JObj *)object, (JBolt *)NULL,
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
    FUN_004c2000((JObj *)object);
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
  if (OF(i8, 0x9db) != -1 &&
      (((CInfoEntry *)CInfo)[OF(i8, 0x9db)].flags & 4) == 0 &&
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
void BobaRocket_Kill(MovePart *part);
void Unk_004cb370(char *part);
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
#define DEBRIS_SYS (*(GameDebrisSys **)((char *)((DragWorld *)WORLD) + 0x138))
#define DEBRIS_EFFECT(index) (DEBRIS_SYS->entries[index].effect)
#define LEVEL_OBJECTS                                                          \
  (*(Unk004d6360Special **)((char *)((DragWorld *)WORLD) + 0x2b04))

struct StreakObj;
void FUN_004c3ab0(StreakObj *object, i32 blade, i32 effect);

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
          FUN_004c4d10(
              (Unk4c4d10 *)object,
              OF(i8, 0x1334) != -1 ? BladeTab[OF(i8, 0x1334)].hit_effect : -1);
        }
      } else if ((OF(Unk004d6360CharData *, 0x54)->model_flags & 8) != 0) {
        FUN_004c4d10((Unk4c4d10 *)object,
                     OF(i8, 0x1334) != -1 ? BladeTab[OF(i8, 0x1334)].hit_effect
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
        part.collision_fn = PartCollide_3D;
        part.time_step = FRAMETIME;
        part.gravity = 0.0f;
        part.fade_time =
            (f32)((OF(u8, 0x1fc) & 0x80) != 0
                      ? 4.0 + 2.0 * (qrand() * (f64)(1.0f / 65535.0f))
                      : 10.0);
        ((MoveVehBoltSys *)BoltSys)
            ->shoot_direction((GameObject_s *)object, &direction, NULL);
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
      FUN_0048b7b0((char *)((DragWorld *)WORLD), &position);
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
      } else if (OF(u8, 0x251) == 0x10 && ((DragWorld *)WORLD)->area != NULL &&
                 (*(u32 *)(((DragWorld *)WORLD)->area + 0x7c) & 0x180001) ==
                     1) {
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
extern i16 g_unk00936458;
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
// GLOBAL: LEGOBATMAN 0x00aca580
extern i32 g_unk00aca580;
struct VehCharData {
  char pad0[0x13c];
  u32 flags; // 0x13c
  char pad140[0x240 - 0x140];
};
// GLOBAL: LEGOBATMAN 0x00acb82c
extern StreakClass *g_unk00acb82c;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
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
void FUN_005051d0(char *self);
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

i32 DeactivatePlayer(GameObject_s *obj, f32 time, GameObject_s *by);
void FUN_0043d5b0(Unk43d5b0 *p);
extern i32 g_unk00ab3648;
extern JObj *g_unk00ab364c;
extern i32 g_unk009cb0e4;
extern f32 Unk009612e4;

f32 FUN_004ba060(GameObject_s *go, f32 x);

f32 FUN_004b87f0(char *p);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *difference);

i32 FUN_00631c30(GameObject_s *o);
i32 Techno_GetFlag25(GameObject_s *o);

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
extern CHEAT_s g_unk00936f10[];
extern f32 AreaPickupScale;
extern const f32 g_unk008514cc;

void ObjHitObj(void *a, void *b, i32 c, i32 d, i32 e, i32 f);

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
      hover = FUN_004b8940((JObj *)go, 0);
      if (hover != 0.0f || g_unk009cb0c0 != 0) {
        FUN_004cffa0((void *)go, 0, hover, 10.0f, 0);
        goto gravity_done;
      }
    }
    hover = OF(u8, 0x9db) != 0x17 ? *(f32 *)(VEH_DATA + 0xbc) : 0.0f;
    FUN_004cffa0((void *)go, 0, hover, 8.0f, 0);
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
  FUN_004bf320((JObj *)go);
  if (OF(u16, 0x15b0) == (*(u16 *)&g_unk00936458) &&
      *(char **)((char *)((DragWorld *)WORLD) + 0x12c) == g_unk009ca88c) {
    FUN_005051d0(object);
  }
  if ((*(f32 *)(VEH_DATA + 0xbc) > 0.0f || g_unk00aca574 != 0) &&
      !(*(u32 *)(VEH_DATA + 0x13c) & 0x10000)) {
    FUN_004bd420(go, pad->hi & g_unk0095f728, pad->lo & g_unk0095f728,
                 (void *)pad, 1);
    FUN_004bdc20((JObj *)go, 0, (JPad *)pad);
    FUN_004cdef0((Unk4cdef0Obj *)go, 0, 225.0f);
  }
  if ((*(u32 *)(OF(char *, 0x54) + 4) & 0x10000000) &&
      !(*(u32 *)(VEH_DATA + 0x144) & 0x4000)) {
    if (*(u32 *)(VEH_DATA + 0x144) & 2) {
      FUN_004fb660(go, 0);
    } else {
      FireCode((MoveObj *)go, pad->hi & g_unk0095f72c, pad->lo & g_unk0095f72c,
               0.2f, 0.1f);
    }
  }
  if (*(u32 *)(VEH_DATA + 0x13c) & 0x400) {
    FUN_004cc1e0(go, pad->hi & g_unk0095f730, 0.5f);
  }
  if (((DragWorld *)WORLD)->area != NULL &&
      (*(u8 *)(((DragWorld *)WORLD)->area + 0x7c) & 1) &&
      (OF(u8, 0x1fc) & 0x80) &&
      (Cheat_IsOn(g_unk00937100) || OF(f32, 0x1278) > 0.0f)) {
    TractorBeamCode(go);
  }
  FUN_004be500(go);
  FUN_004be680(go);
  FUN_0065cc60(go);
  FUN_005e5850(go, ((DragWorld *)WORLD));
  FUN_004fe0c0(go, pad->lo & g_unk0095f730, 0.5f);
  SmartBombCode((SmartBombObj *)go);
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
        *(i32 *)(*(char **)(*(char **)((char *)((DragWorld *)WORLD) + 0x138) +
                            8) +
                 0x44c);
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
  if (((VehCharData *)g_unk00acb82c)[OF(i16, 0x15b0)].flags & 0x100000) {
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
    FUN_004cd9a0((Unk4cd9a0Obj *)go);
  }
  if (FUN_005de070(WORLD, go) != 0 && g_unk009cb0a8 != NULL) {
    g_unk009cb0a8(go);
  }
  FUN_004c5300((Unk4c5300Obj *)go);
}
#undef VEH_JOINT
#undef VEH_DATA
void FUN_004be910(GameObject_s *o);
void FUN_005f9b90(GameObject_s *o);
void FUN_00631960(GameObject_s *o);
void FUN_005d0dd0(GameObject_s *o, u32 a, u32 b, i32 c, u32 d, u32 e, i32 f);
void FUN_00645f20(void *w, GameObject_s *o);
void FUN_006386f0(char *object, i32 flag);
i32 NuAtan2D(f32 x, f32 z);
extern i32 g_unk00ac7454;
// GLOBAL: LEGOBATMAN 0x00965498
extern i32 g_unk00965498;
// GLOBAL: LEGOBATMAN 0x0095f734
extern u32 g_unk0095f734;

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
    FUN_004cffa0((void *)go, 0, 0.0f, 8.0f, 0);
    KeepWeaponOut(go);
    FUN_004be910(go);
    FUN_0065cc60(go);
    FUN_005f9b90(go);
    FUN_00631960(go);
    ForcePushed_MoveCode((MoveObj *)go);
    ForcedBackCode((MoveObj *)go);
    if (g_unk00965498 != 0) {
      FUN_006386f0(object, OF(PlayerPad *, 0x112c)->hi & g_unk0095f728);
    } else {
      FUN_006386f0(object, OF(PlayerPad *, 0x112c)->hi & g_unk0095f734);
    }
    FUN_004bf320((JObj *)go);
    FUN_004317e0(go, FRAMETIME);
    BeastStartFallCode((MoveObj *)go);
    BeastCrushCode((JObj *)go);
    FUN_004bfa00(go);
    f32 time = (OF(u8, 0x1fc) & 0x80) ? 1.0f : 2.0f;
    FUN_004c2340(go, OF(PlayerPad *, 0x112c)->hi & g_unk0095f72c, 0, 0, 1,
                 time);
    FUN_004ccf50((PooObj *)go);
    FUN_00675b60(go, 0, 0, 0);
    EngineNoiseCode(go, OF(u8, 0x9db) == 0x17,
                    (i32) * (f32 *)(OF(char *, 0x112c) + 0x28));
    FUN_00645f20(((DragWorld *)WORLD), go);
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
  FUN_004bf320((JObj *)go);
  FUN_004317e0(go, FRAMETIME);
  FUN_00500590(((DragWorld *)WORLD), go,
               (g_unk0095f730 | g_unk0095f72c) & OF(PlayerPad *, 0x112c)->lo,
               10.0f);
  if ((OF(u8, 0x140c) & 0x80) != 0) {
    char *bolt =
        (char *)BoltType_FindByID(PlayerItems_GetSlotValue(go, g_unk00961c20),
                                  (BTWorld_s *)((DragWorld *)WORLD));
    if (bolt != 0 && ((*(u64 *)(bolt + 0x58) & 0x80000000) != 0 ||
                      (*(u64 *)(bolt + 0x58) & 0x40000000000) != 0)) {
      FireCode((MoveObj *)go,
               OF(PlayerPad *, 0x112c)->hi & (g_unk0095f730 | g_unk0095f72c),
               OF(PlayerPad *, 0x112c)->lo & (g_unk0095f730 | g_unk0095f72c),
               g_unk00943454, g_unk00943454);
    } else {
      FireCode((MoveObj *)go, OF(PlayerPad *, 0x112c)->hi & g_unk0095f72c, 0,
               0.4f, 0.4f);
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
  if (((DragWorld *)WORLD)->area == AREA_9ca8e8 ||
      ((DragWorld *)WORLD)->area == AREA_9ca928 ||
      ((DragWorld *)WORLD)->area == AREA_9ca900 ||
      (((DragWorld *)WORLD)->area == AREA_9ca938 &&
       *(u8 *)(o + 0x9db) == 0xff)) {
    f32 a;
    f32 b;
    a = (*(f32 *)(o + 0x188) - *(f32 *)(o + 0x17c)) * Unk_0065c5b0(o) +
        *(f32 *)(o + 0x17c);
    a = *(f32 *)(o + 0x968) + a;
    if (((DragWorld *)WORLD)->area != AREA_9ca938) {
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
  if (((DragWorld *)WORLD) && ((DragWorld *)WORLD)->area &&
      (*(u8 *)(((DragWorld *)WORLD)->area + 0x7c) & 4)) {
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
extern i16 g_unk00936454;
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
void FUN_0040ca00(void *w, GameObject_s *o);
static i32 FUN_004d9330(GameObject_s *o, u32 a, i32 b, i32 c, i32 d, i32 e);
void FUN_0040fc20(GameObject_s *o);
void ElectricShock_MoveCode(GameObject_s *go, int unused, int pressed);
void FUN_004b6540(GameObject_s *o, u32 a);
void FUN_0042f4e0(GameObject_s *o, u32 a, u32 b);
void FUN_00675b60(GameObject_s *o, i32 a, i32 b, i32 c);
void HeadMovement(GameObject_s *o);
void CloakMovement(GameObject_s *o);
void HairMovement(GameObject_s *o);

f32 SeekLinearF(f32 current, f32 target, f32 step);
void ConstantRumble(GameObject_s *object, f32 strength, f32 duration);
i32 Cheat_PowerUpActive(i32 index);
void PlaySfxAndSetVolume(char *name, nuvec_s *position, f32 volume);
void ComboRotateCode(GameObject_s *o, i32 action_held);
void FUN_005cfe60(GameObject_s *o, i32 a);
extern char g_unk00937060[];
extern i16 *Unk00ac7464;
extern i32 Unk009cb0e0;
extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
extern i32 g_unk00ad1178;
void NewBuzz(void *pad, f32 time, i32 frames);
void GameCam_HitJudder(void);
void Arcade_PadLight(i32 player);

// FUNCTION: LEGOBATMAN 0x004d8b20
void FUN_004d8b20(GameObject_s *object) {
  FUN_0042de40(object);
  if ((*(u32 *)((char *)object + 0x130c) & 0x20) == 0) {
    ApplyGravity(object, NULL, 0.0f, 0.0f, NULL);
  }
}

// Callees at 0x4bf320, 0x4c6ae0, 0x4c9750, 0x4ca4a0, 0x4c5860, 0x4c65f0,
// 0x4ccb30 and 0x4c8de0 are register-convention statics of other files.
// FUNCTION: LEGOBATMAN 0x004d8b60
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
  FUN_005a8400((TechnoHoldWorld *)((DragWorld *)WORLD),
               (TechnoHoldPlayer *)object);
  FUN_004f2340(((DragWorld *)WORLD), object);
  FUN_004be910(object);
  FUN_0065cc60(object);
  FUN_005f9b90(object);
  FUN_00631960(object);
  FUN_005e4500(object);
  FUN_005e1490(((DragWorld *)WORLD), object);
  if (g_unk00ac74f0 != 0) {
    FUN_005e25e0(object);
  }
  FUN_005e3850(object);
  FUN_0064b630(object, jump_pressed);
  ForcePushed_MoveCode((MoveObj *)object);
  ForcedBackCode((MoveObj *)object);
  FUN_005e5850(object, ((DragWorld *)WORLD));
  FUN_004bf320((JObj *)object);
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
  GizPanel_MoveCode(((DragWorld *)WORLD), object, special_pressed);
  FUN_005fd990(object, special_pressed, jump_pressed);
  BuildIt_MoveCode(object);
  Lever_MoveCode(((DragWorld *)WORLD), object);
  if ((*(u32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x144) & 0x8000000) ==
      0) {
    ForceDeflectCode(o, special_pressed, special_held);
    ForcePushCode((MoveObj *)object, special_pressed, special_held);
    FindForcePushTarget((MoveObj *)object, special_pressed, 1);
    ForceThrowCode((MoveObj *)object, special_pressed);
    FUN_004c6ae0((char *)object, special_held, special_pressed);
    FindForcePushTarget((MoveObj *)object, special_pressed, 2);
    ForceGlowCode((MoveObj *)object, glow_model);
  }
  if ((*(u32 *)(*(char **)(o + 0x54) + 4) & 0x40000) != 0) {
    FUN_0066d190(object, special_pressed);
  }
  FUN_004fb2d0(object);
  if (*(char **)(o + 0x1144) != NULL &&
      (*(u8 *)(*(char **)(o + 0x1144) + 0x14) & 4) != 0) {
    FUN_005d6d10(((DragWorld *)WORLD), object);
  }
  ComboRotateCode(object, action_held);
  WeaponOutCode(object);
  FUN_00639dd0(object);
  FUN_0063a110(object);
  FUN_0063a690(object);
  FUN_004c1c60((JObj *)object, action_pressed, action_held, jump_pressed, 0);
  FUN_004c65f0((JObj *)object, action_pressed, action_held);
  FUN_004c5860((JObj *)object, action_pressed, action_held, jump_pressed,
               special_pressed);
  FUN_004c4d40((GameObject_s *)o);
  if ((*(u32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x13c) & 0x8000) !=
      0) {
    effect =
        *(i32 *)(*(char **)(*(char **)((char *)((DragWorld *)WORLD) + 0x138) +
                            8) +
                 0x4ec);
    if (effect != -1) {
      AddVariableShotDebrisEffectTimed1(effect, (nuvec_s *)(o + 0x80), 6,
                                        FRAMETIME, 0, 0, NULL);
    }
  }
  BeastStartFallCode((MoveObj *)object);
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
  ForcePushed_MoveCode((MoveObj *)go);
  ForcedBackCode((MoveObj *)go);
  FUN_005e5850(go, ((DragWorld *)WORLD));
  FUN_004bf320((JObj *)go);
  FUN_004317e0(go, FRAMETIME);
  BeastStartFallCode((MoveObj *)go);
  FUN_005de070(WORLD, go);
}

// FUNCTION: LEGOBATMAN 0x004d9250
void Move_BARMAN(GameObject_s *object) {
  FUN_0042de40(object);
  ApplyGravity(object, NULL, 0.0f, 0.0f, NULL);
}

struct Unk5f10c0View;
struct Unk5f10f0View;
struct PLAYERITEM_s;
i32 GetUnk5f10c0(Unk5f10c0View *p);
__int64 GetUnk5f10f0(Unk5f10f0View *p);
PLAYERITEM_s *FUN_005f1260(GameObject_s *obj, u64 mask);
void FUN_00423780(char *obj, i32 flag);
void FUN_005f25e0(void *msg);
// GLOBAL: LEGOBATMAN 0x00937020
extern CHEAT_s g_unk00937020;
// GLOBAL: LEGOBATMAN 0x00943458
extern f32 g_unk00943458;
// GLOBAL: LEGOBATMAN 0x02a14db0
extern f32 g_unk02a14db0;
// GLOBAL: LEGOBATMAN 0x009604bc
extern i32 g_unk009604bc;
// GLOBAL: LEGOBATMAN 0x00859b84
extern char g_unk00859b84[];
// GLOBAL: LEGOBATMAN 0x00a96028
extern f32 g_unk00a96028;
// GLOBAL: LEGOBATMAN 0x00960694
extern u8 g_unk00960694[][3];

// STUB: LEGOBATMAN 0x004d9330
static i32 FUN_004d9330(GameObject_s *o, u32 a, i32 b, i32 c, i32 d, i32 e) {
  char *obj = (char *)o;
  void *carried_obj = NULL;
  void *world = WorldInfo_CurrentlyActive();
  if (*(u8 *)(obj + 0x9db) == 0x1e) {
    return 0;
  }
  i32 bolt_id = PlayerItems_GetSlotValue(o, g_unk00961c20);
  BoltTypeKw_s *bolt = BoltType_FindByID(bolt_id, (BTWorld_s *)world);
  if (*(f32 *)(obj + 0x1204) > 0.0f) {
    *(f32 *)(obj + 0x1204) -= g_unk00a95fe0;
  }

  if (*(u8 *)(obj + 0x9db) == 0xa) {
    char *cfg = *(char **)(*(char **)(obj + 0x54) + 0x24);
    if (g_unk00962144 != 0 && (*(u32 *)(cfg + 0x148) & 0x80000000) == 0) {
      if (c != 0) {
        if ((PlayerItems_GetAllCarriedItemFlags(o) & 1) != 0) {
          u8 *item = Unk_005f40d0((u8 *)obj, 1ULL, 0ULL, 1, 1);
          if (item != NULL) {
            carried_obj = *(void **)(item + 8);
            bolt_id = GetUnk5f10c0((Unk5f10c0View *)obj);
            bolt = BoltType_FindByID(bolt_id, (BTWorld_s *)world);
          } else {
            *(u8 *)(obj + 0x9db) = 0xff;
            return 0;
          }
        } else {
          *(u8 *)(obj + 0x9db) = 0xff;
          return 0;
        }
      }
    } else if ((*(u8 *)(*(char **)(obj + 0x54) + 4) & 0x80) == 0 &&
               (*(u32 *)(cfg + 0x148) & 0x80000000) == 0) {
      *(u8 *)(obj + 0x9db) = 0xff;
      return 0;
    }

    if (AnimPlaying((ANIMPACKET_s *)(obj + 8), *(i16 *)(obj + 0x9d0), 1, 0) ==
        NULL) {
      return 0;
    }

    i32 can_fire = 1;
    if (g_unk00962144 != 0 && (*(u32 *)(cfg + 0x148) & 0x80000000) == 0) {
      can_fire = FUN_005f1480(o);
    }

    if (a != 0 && can_fire != 0) {
      if (*(f32 *)(obj + 0x1204) <= 0.0f && *(i16 *)(obj + 0x9d0) == 0x57 &&
          *(u8 *)(obj + 0x1324) < 3) {
        PlayerPad *pad = *(PlayerPad **)(obj + 0x112c);
        if (*(f32 *)((char *)pad + 0x28) > 0.0f) {
          u16 ang = GamePad_InputAngle(o, pad);
          *(u16 *)(obj + 0x246) = ang;
          *(u16 *)(obj + 0x5a) = ang;
          *(u16 *)(obj + 0x58) = ang;
        }
        StartQuickShoot(o, 0x57);
        if (*(u8 *)(obj + 0x1324) == 3) {
          *(f32 *)(obj + 0x1204) = 0.5f;
          return 0;
        }
      } else {
        u64 bflags = *(u64 *)((char *)bolt + 0x58);
        if ((bflags & 0x80000000ULL) != 0 ||
            ((bflags & 0x40000000000ULL) != 0 &&
             (*(u8 *)(obj + 0x1fc) & 0x80) != 0) ||
            *(u16 *)(obj + 0x15b0) == g_unk009364f8) {
          if (*(f32 *)(obj + 0x1204) <= 0.0f) {
            *(f32 *)(obj + 0x1204) = 0.5f;
            FUN_004c0be0((JObj *)obj, (JBolt *)carried_obj, bolt_id, 3);
          }
          return 0;
        }
      }
    }

    if ((g_unk00942cb0[*(i16 *)(obj + 0x9d0) * 2 + 1] & 0xe000) != 0) {
      for (i32 i = 0; i < 4; i++) {
        if ((*(u8 *)(obj + 0x131b) & (1 << i)) == 0) {
          f32 ev = AnimListFrame(*(CHARACTERMODEL_s **)(obj + 0x50),
                                 *(i16 *)(obj + 0x9d0), i);
          if (ev >= 1.0f) {
            f32 cur =
                *(u8 *)(obj + 0x39) ? *(f32 *)(obj + 0x1c) : *(f32 *)(obj + 8);
            if (cur >= ev) {
              if (can_fire != 0) {
                FUN_004c0be0((JObj *)obj, (JBolt *)carried_obj, bolt_id,
                             i != 0 ? 2 : 1);
                *(u32 *)(obj + 0x130c) |= 0x800;
              }
              *(u8 *)(obj + 0x131b) |= (u8)(1 << i);
              break;
            }
          }
        }
      }
    } else {
      for (i32 i = 1; i < 4; i++) {
        if ((*(u8 *)(obj + 0x131b) & (1 << i)) == 0) {
          f32 ev = AnimListFrame(*(CHARACTERMODEL_s **)(obj + 0x50),
                                 *(i16 *)(obj + 0x9d0), i);
          if (ev >= 1.0f) {
            f32 cur =
                *(u8 *)(obj + 0x39) ? *(f32 *)(obj + 0x1c) : *(f32 *)(obj + 8);
            if (cur >= ev) {
              if (can_fire != 0) {
                FUN_004c0be0((JObj *)obj, (JBolt *)carried_obj, bolt_id, 2);
              }
              *(u8 *)(obj + 0x131b) |= (u8)(1 << i);
              break;
            }
          }
        }
      }
    }

    *(f32 *)(obj + 0x98c) -= g_unk00a95fe0;
    if (*(f32 *)(obj + 0x98c) <= 0.0f) {
      *(u32 *)(obj + 0x130c) &= ~0x800;
      *(u8 *)(obj + 0x9db) = 0xff;
      if ((g_unk00942cb0[*(i16 *)(obj + 0x9d0) * 2 + 1] & 0xe000) != 0 &&
          (*(u8 *)(obj + 0x131b) & 1) == 0 && can_fire != 0) {
        FUN_004c0be0((JObj *)obj, (JBolt *)carried_obj, bolt_id, 1);
      }
    }
    return 0;
  }

  if ((*(u8 *)(obj + 0x140c) & 0x80) != 0 && a != 0) {
    u8 ctx = *(u8 *)(obj + 0x9db);
    char *cfg = *(char **)(*(char **)(obj + 0x54) + 0x24);
    u32 is_player = (*(u32 *)(obj + 0x1fc) >> 7) & 1;
    if ((((MoveVehCInfoEntry *)CInfo)[(i8)ctx].flags & 0x20) == 0 &&
        ((*(u32 *)(cfg + 0x14c) & 0x10000000) == 0 || is_player != 0) &&
        (is_player != 0 || (ctx != 6 && ctx != 7)) &&
        (is_player != 0 || ctx != 1 ||
         (*(u16 *)(obj + 0x9d0) != 0x59 && *(u16 *)(obj + 0x9d0) != 0xb4))) {
      if (ctx == 0xff && *(u8 *)(obj + 0x131c) == 1) {
        e = 2;
      }

      if (g_unk00962144 != 0) {
        if (c != 0) {
          if (FUN_004cb870(obj, NULL, d, e) != 0 &&
              (PlayerItems_GetAllCarriedItemFlags(o) & 1) != 0 &&
              (PlayerItems_GetField64(obj) & 0x100000000ULL) == 0) {
            u8 *item;
            if (*(u8 *)(obj + 0x24d) != 0 && ObjLandReady(obj) != 0 &&
                *(f32 *)((char *)*(PlayerPad **)(obj + 0x112c) + 0x28) > 0.0f) {
              item = Unk_005f40d0((u8 *)obj, 1ULL, 0ULL, 1, 1);
            } else {
              u8 *prev = *(u8 **)(obj + 0xb20);
              item = Unk_005f40d0((u8 *)obj, 1ULL, 0ULL, 1, 0);
              if (item == NULL) {
                return 0;
              }
              if (g_unk00967804(o) != 0) {
                if (*(char **)(item + 0x14) != NULL) {
                  *(f32 *)(item + 0x1c) =
                      *(f32 *)(*(char **)(item + 0x14) + 0x1c);
                }
                FUN_00423780(obj, 0);
              } else if (item == prev) {
                if (*(char **)(item + 0x14) != NULL) {
                  *(f32 *)(item + 0x1c) =
                      *(f32 *)(*(char **)(item + 0x14) + 0x1c);
                }
              }
            }
            if (item == NULL) {
              return 0;
            }
            carried_obj = *(void **)(item + 8);
            bolt_id = GetUnk5f10c0((Unk5f10c0View *)obj);
            bolt = BoltType_FindByID(bolt_id, (BTWorld_s *)world);
          } else if ((*(u32 *)(cfg + 0x148) & 0x80000000) != 0) {
            bolt_id = PlayerItems_GetSlotValue(o, g_unk00961c20);
            bolt = BoltType_FindByID(bolt_id, (BTWorld_s *)world);
          } else {
            return 0;
          }
        }
      } else if ((*(u8 *)(*(char **)(obj + 0x54) + 4) & 0x80) == 0) {
        return 0;
      }

      ctx = *(u8 *)(obj + 0x9db);
      if ((ctx == 6 || ctx == 7) && (*(u8 *)(cfg + 0x147) & 1) != 0) {
        return 0;
      }
      if (BonusWinner != -1) {
        return 0;
      }
      if ((*(u32 *)(cfg + 0x148) & 0x4000) != 0 && ctx == 0xa) {
        SetWeaponIn(o);
        return 0;
      }

      if (g_unk00962144 == 0 && c != 0 &&
          (*(u32 *)(obj + 0x130c) & 0x80000) == 0) {
        if (c == 2) {
          SetWeaponOut(o);
        } else if (*(u8 *)(obj + 0x131d) == 0 && *(u8 *)(obj + 0x24d) != 0 &&
                   *(f32 *)((char *)*(PlayerPad **)(obj + 0x112c) + 0x28) >
                       0.0f &&
                   ((i32 *)*(void **)((char *)*(void **)(obj + 0x50) +
                                      0xc))[*(i16 *)(obj + 0x1636)] != 0 &&
                   (ctx == 0xff ||
                    (((MoveVehCInfoEntry *)CInfo)[(i8)ctx].flags & 4) != 0)) {
          SlowWeaponOut(o);
          return 0;
        } else {
          FastWeaponOut(o, 1);
          return 0;
        }
      }

      if (g_unk009c5a00 != 0 && FUN_005f1480(o) == 0 &&
          (*(u32 *)(cfg + 0x148) & 0x80000000) == 0) {
        return 0;
      }
      if (*(f32 *)(obj + 0x1204) > 0.0f || *(u8 *)(obj + 0x257) != 0) {
        return 0;
      }
      if (FUN_004cb870(obj, (char *)carried_obj, d, e) == 0) {
        return 0;
      }
      if ((*(u32 *)(cfg + 0x144) & 0x4000) != 0) {
        return 0;
      }
      if (Cheat_IsOn(&g_unk00937020) &&
          (*(u8 *)(cfg + 0x22b) == 1 || *(u8 *)(cfg + 0x22b) == 4)) {
        if ((*(u8 *)(obj + 0x1fc) & 0x80) != 0) {
          GameAudio_PlaySfx(0x45, (nuvec_s *)(obj + 0x80), 0, 0);
        }
        return 0;
      }

      i16 saved_anim = *(i16 *)(obj + 0x9d0);
      *(i16 *)(obj + 0x9d0) = *(i16 *)(obj + 0x1638);
      if (b == 2) {
        *(i16 *)(obj + 0x9d0) = 0x3c;
      }

      if (UnderPlayerControl(o)) {
        nuvec_s origin = *(nuvec_s *)(obj + 0x80);
        nuvec_s dir;
        ((MoveVehBoltSys *)BoltSys)->shoot_direction(o, &dir, bolt);
        f32 range =
            *(f32 *)((char *)bolt + 0x10) * *(f32 *)((char *)bolt + 0x14);
        f32 range_sq = range * range;
        i32 targeted = 0;

        if (carried_obj != NULL &&
            (*(u32 *)((char *)carried_obj + 0x34) & 0x100) != 0) {
          void *blowup = FUN_005ddcd0(o, &origin, &dir, range, range_sq, 1, 0,
                                      bolt_id, 0x42);
          if (blowup != NULL) {
            FUN_004cb750((Unk004cb750Obj *)o, (Unk004cb750Src *)blowup);
            targeted = 1;
          }
        }

        if (!targeted) {
          GameObject_s *target =
              TargetGameObject(o, &origin, &dir, range, range_sq, 0, 1, 0,
                               bolt_id, 0.0f, NULL, 0);
          if (target == NULL && (*(u8 *)(obj + 0x1fc) & 0x80) != 0 &&
              *(f32 *)((char *)*(PlayerPad **)(obj + 0x112c) + 0x28) > 0.0f &&
              *(u8 *)(obj + 0x24d) != 0 && *(u8 *)(obj + 0x9db) != 0) {
            i32 *anims =
                (i32 *)*(void **)((char *)*(void **)(obj + 0x50) + 0xc);
            i16 rear_anim = *(i16 *)(obj + 0x163e);
            if (anims[rear_anim] != 0 && AnimPlaying((ANIMPACKET_s *)(obj + 8),
                                                     rear_anim, 1, 1) == NULL) {
              nuvec_s alt = {-dir.x, 0.0f, -dir.z};
              target = TargetGameObject(o, &origin, &alt, range, range_sq, 0, 1,
                                        1, bolt_id, 0.0f, NULL, 0);
              if (target != NULL) {
                *(i16 *)(obj + 0x9d0) = rear_anim;
              }
            }
            if (target == NULL) {
              i16 right_anim = *(i16 *)(obj + 0x163c);
              if (anims[right_anim] != 0 &&
                  AnimPlaying((ANIMPACKET_s *)(obj + 8), right_anim, 1, 1) ==
                      NULL) {
                nuvec_s alt = {-dir.z, 0.0f, dir.x};
                target = TargetGameObject(o, &origin, &alt, range, range_sq, 0,
                                          1, 1, bolt_id, 0.0f, NULL, 0);
                if (target != NULL) {
                  *(i16 *)(obj + 0x9d0) = right_anim;
                }
              }
            }
            if (target == NULL) {
              i16 left_anim = *(i16 *)(obj + 0x163a);
              if (anims[left_anim] != 0 &&
                  AnimPlaying((ANIMPACKET_s *)(obj + 8), left_anim, 1, 1) ==
                      NULL) {
                nuvec_s alt = {dir.z, 0.0f, -dir.x};
                target = TargetGameObject(o, &origin, &alt, range, range_sq, 0,
                                          1, 1, bolt_id, 0.0f, NULL, 0);
                if (target != NULL) {
                  *(i16 *)(obj + 0x9d0) = left_anim;
                }
              }
            }
          }

          if (target != NULL) {
            FUN_004cb620(obj, (char *)target);
          } else if (FUN_0048a980(
                         *(void **)((char *)((DragWorld *)WORLD) + 0x2b0c),
                         ((DragWorld *)WORLD), o, &origin, &dir, range,
                         range_sq, 1, 0, bolt_id) == 0) {
            void *blowup = FUN_005ddcd0(o, &origin, &dir, range, range_sq, 1, 0,
                                        bolt_id, 0);
            if (blowup != NULL) {
              FUN_004cb750((Unk004cb750Obj *)o, (Unk004cb750Src *)blowup);
            } else {
              void *part =
                  FUN_005f80c0(o, &origin, &dir, range, range_sq, 1, bolt_id);
              if (part != NULL) {
                FUN_004cb7e0((Unk004cb7e0Obj *)o, (Unk004cb7e0Src *)part);
              } else {
                target = TargetGameObject(o, &origin, &dir, range, range_sq,
                                          0x200, 1, 0, bolt_id, 0.0f, NULL, 0);
                if (target != NULL) {
                  FUN_004cb620(obj, (char *)target);
                }
              }
            }
          }
        }
      }

      *(f32 *)(obj + 0x1204) = AnimDuration(
          *(i16 *)(obj + 0x15b0), *(i16 *)(obj + 0x9d0), 0.0f, 0.0f, 0);
      if ((*(u32 *)((char *)bolt + 0x58) & 0x80000000) != 0) {
        *(f32 *)(obj + 0x1204) = g_unk00943458;
      }
      *(u8 *)(obj + 0x131b) = 0;

      i32 instant = 0;
      if (*(f32 *)(obj + 0x1204) > 0.0f) {
        i16 cur_anim = *(i16 *)(obj + 0x9d0);
        i16 base_anim = *(i16 *)(obj + 0x3e);
        if ((g_unk00942cb0[cur_anim * 2 + 1] & 0xe000) == 0 &&
            (*(u32 *)(cfg + 0x148) & 0x8000) == 0) {
          if ((*(u8 *)(cfg + 0x22b) == 3 && base_anim == 3) ||
              (base_anim == 0x17 &&
               ((i32 *)*(void **)((char *)*(void **)(obj + 0x50) +
                                  0xc))[0x17] != 0) ||
              ((GetUnk5f10f0((Unk5f10f0View *)obj) & 0x400000000ULL) != 0 &&
               (g_unk00942cb0[base_anim * 2 + 1] & 4) != 0) ||
              (*(u8 *)(cfg + 0x22b) == 0 && base_anim == 0x73 &&
               ((i32 *)*(void **)((char *)*(void **)(obj + 0x50) +
                                  0xc))[0x73] != 0) ||
              ((APIActionInfo[base_anim].flags & 0x400) != 0 &&
               ((i32 *)*(void **)((char *)*(void **)(obj + 0x50) +
                                  0xc))[base_anim] != 0)) {
            instant = 1;
          }
        }
      } else {
        instant = 1;
      }

      if (instant && g_unk00967804(o) == 0) {
        if ((*(u8 *)(cfg + 0x14a) & 1) == 0 || *(f32 *)(obj + 0x1204) <= 0.0f) {
          FUN_004c0be0((JObj *)obj, (JBolt *)carried_obj, bolt_id, 3);
          *(f32 *)(obj + 0x68) *= 0.5f;
          *(f32 *)(obj + 0x70) *= 0.5f;
        }
      } else if ((g_unk00942cb0[*(i16 *)(obj + 0x9d0) * 2 + 1] & 0xe000) != 0 &&
                 AnimListFrame(*(CHARACTERMODEL_s **)(obj + 0x50),
                               *(i16 *)(obj + 0x9d0), 0) >= 1.0f) {
        f32 dur = *(f32 *)(obj + 0x1204) - g_unk02a14db0;
        *(f32 *)(obj + 0x98c) = dur;
        if (dur > 0.0f) {
          *(f32 *)(obj + 0x1204) = dur;
        } else {
          if (g_unk009604bc != -1 &&
              (i8) * (u8 *)(obj + 0x9db) == g_unk009604bc) {
            GameCam_Blend(0, 0.5f, dur, 1);
          }
          *(u8 *)(obj + 0x9db) = 0xa;
          *(f32 *)(obj + 0x998) = *(f32 *)(obj + 0x98c);
        }
      } else {
        f32 dur = *(f32 *)(obj + 0x1204) - g_unk02a14db0;
        if (dur >= 0.0f) {
          if (g_unk009604bc != -1 &&
              (i8) * (u8 *)(obj + 0x9db) == g_unk009604bc) {
            GameCam_Blend(0, 0.5f, dur, 1);
          }
          *(f32 *)(obj + 0x98c) = dur;
          *(f32 *)(obj + 0x998) = dur;
          *(u8 *)(obj + 0x9db) = 0xa;
          if ((*(u8 *)(cfg + 0x14c) & 0x40) == 0) {
            ResetAnimPacket((ANIMPACKET_s *)(obj + 8), -1);
          }
          *(u8 *)(obj + 0x38) |= 0x10;
          SetWeaponOut(o);
        }
        if ((*(u8 *)(cfg + 0x14a) & 1) == 0) {
          i32 flags = 3;
          if (dur >= 0.0f && AnimListFrame(*(CHARACTERMODEL_s **)(obj + 0x50),
                                           *(i16 *)(obj + 0x9d0), 1) > 1.0f) {
            flags = 1;
          }
          FUN_004c0be0((JObj *)obj, (JBolt *)carried_obj, bolt_id, flags);
        }
      }

      if (*(f32 *)(obj + 0x1204) <= 0.0f) {
        *(f32 *)(obj + 0x1204) =
            (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.2f + 0.2f);
      }

      if (*(u8 *)(obj + 0x9db) != 0xa) {
        *(i16 *)(obj + 0x9d0) = saved_anim;
        return 1;
      }
      *(u32 *)(obj + 0x9e4) &= ~0x40;
      if (*(void **)(*(char **)(obj + 0x54) + 0x18) == (void *)Move_CANNON) {
        u16 ang = *(u16 *)(obj + 0x246);
        *(u16 *)(obj + 0x58) = ang;
        *(u16 *)(obj + 0x5a) = ang;
      }
      return 1;
    }
  }

  if (g_unk00962144 != 0) {
    if (UnderPlayerControl(o) &&
        (PlayerItems_GetField64(obj) & 0x10000000000ULL) != 0) {
      PLAYERITEM_s *pi = FUN_005f1260(o, 0x10000000000ULL);
      if (pi != NULL && *(char **)((char *)pi + 8) != NULL) {
        i32 bid = *(i8 *)(*(char **)((char *)pi + 8) + 0xfb);
        BoltTypeKw_s *bt = BoltType_FindByID(bid, (BTWorld_s *)WORLD);
        nuvec_s origin = *(nuvec_s *)(obj + 0x80);
        nuvec_s dir;
        ((MoveVehBoltSys *)BoltSys)->shoot_direction(o, &dir, bt);
        f32 range = *(f32 *)((char *)bt + 0x10) * *(f32 *)((char *)bt + 0x14);
        f32 range_sq = range * range;
        void *found =
            FUN_005ddcd0(o, &origin, &dir, range, range_sq, 1, 0, bid, 0x42);
        if (found != NULL && (*(u8 *)((char *)found + 0xa4) & 0x42) != 0) {
          struct Msg4d9330 {
            char pad0[0xf4];
            u8 r, g, b, alpha;
            char padf8[0x18];
            void (*fn110)(void *);
          };
          Msg4d9330 *msg = (Msg4d9330 *)AddGameMessage(
              g_unk00859b84, (nuvec_s *)((char *)found + 0x58), 2.0f, NULL,
              0.0f, 0xff, 0xff, 0xff, 0x10c7, 0.0f);
          if (msg != NULL) {
            msg->fn110 = FUN_005f25e0;
            i8 pidx = *(i8 *)(obj + 0x24c);
            if (pidx == 0 || pidx == 1) {
              msg->r = g_unk00960694[pidx][0];
              msg->g = g_unk00960694[pidx][1];
              msg->b = g_unk00960694[pidx][2];
            }
            msg->alpha = (u8)(NuSinApprox((u16)(NuFmod(g_unk00a96028, 0.5f) *
                                                2.0f * 65536.0)) *
                                  48.0 +
                              80.0);
          }
        }
      }
      return 0;
    }
    return 0;
  }

  if (c != 0) {
    PlayerPad *pad = *(PlayerPad **)(obj + 0x112c);
    if (((*(u8 *)((char *)pad + 0x5a) & 4) != 0 || b != 0) &&
        (*(u32 *)(obj + 0x130c) & 0x80000) != 0 && *(u8 *)(obj + 0x131d) == 0) {
      u8 ctx = *(u8 *)(obj + 0x9db);
      char *cfg = *(char **)(*(char **)(obj + 0x54) + 0x24);
      if (ctx != 6 && ctx != 7 && ctx != 0x47 && ctx != 0xb && ctx != 0x2e &&
          ctx != 0x46 && ctx != 0x6b && ctx != 0x6c &&
          !(*(u8 *)(cfg + 0x22b) == 2 && *(u8 *)(obj + 0x131c) == 1) &&
          ctx != 8 && ctx != 0x1b && ctx != 0x1d) {
        if (c == 2) {
          SetWeaponIn(o);
          return 0;
        }
        if (*(u8 *)(obj + 0x24d) != 0 && *(f32 *)((char *)pad + 0x28) > 0.0f &&
            ((i32 *)*(void **)((char *)*(void **)(obj + 0x50) +
                               0xc))[*(i16 *)(obj + 0x1634)] != 0 &&
            (ctx == 0xff ||
             (((MoveVehCInfoEntry *)CInfo)[(i8)ctx].flags & 4) != 0)) {
          SlowWeaponIn(o);
          return 0;
        }
        FastWeaponIn(o, 1);
      }
    }
  }
  return 0;
}

// STUB: LEGOBATMAN 0x004dabe0
void FUN_004dabe0(GameObject_s *object) {
  char *c = (char *)object;
  PlayerPad *pad = *(PlayerPad **)(c + 0x112c);
  u32 pa_2c;
  u32 pb_28;
  u32 pa_28;
  u32 pa_30;
  u32 pb_2c;
  u32 pb_30;
  u32 pb_34;
  char *k;
  u32 bit;
  u32 carried;
  Techno_FindOperator(object, &pad, 0);
  pa_2c = pad->lo & g_unk0095f72c;
  pb_2c = pad->hi & g_unk0095f72c;
  pb_28 = pad->hi & g_unk0095f728;
  pa_28 = pad->lo & g_unk0095f728;
  pb_30 = pad->hi & g_unk0095f730;
  pa_30 = pad->lo & g_unk0095f730;
  pb_34 = pad->hi & g_unk0095f734;
  if (*(u16 *)(c + 0x15b0) == (*(u16 *)&g_unk00936454)) {
    KeepWeaponOut(object);
  }
  FUN_0042de40(object);
  FUN_00637200(object);
  FUN_004ccc30((char *)object);
  FUN_004cdfd0((Unk4cdfd0Obj *)object);
  if (*(i8 *)(c + 0x9db) == 0x73) {
    f32 t = *(f32 *)(c + 0x98c) - FRAMETIME;
    *(f32 *)(c + 0x98c) = t;
    if (t <= 0.0f) {
      *(i8 *)(c + 0x9db) = -1;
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
    if (k[0x22b] == 2 && *(i8 *)(c + 0x9db) != 0x2b &&
        *(u8 *)(c + 0x131c) == 1) {
      f32 v = *(f32 *)(c + 0x22c) / *(f32 *)(k + 0xb0) * FRAMETIME +
              *(f32 *)(c + 0x1210);
      *(f32 *)(c + 0x1210) = v;
      if (*(u8 *)(c + 0x24d)) {
        *(u8 *)(c + 0x131c) = 0;
        *(i8 *)(c + 0x9db) = -1;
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
    FUN_004cffa0((void *)object, 0, *(f32 *)(k + 0xbc), 8.0f, 0);
  } else {
    FUN_004cffa0((void *)object, 0, 0.0f, 8.0f, 0);
  }
  bit = (*(u32 *)(c + 0x1fc) >> 7) & 1;
  if (!bit && *(i8 *)(c + 0x9db) == 0x35) {
    if (*(f32 *)(c + 0x6c) < g_unk0094345c) {
      *(f32 *)(c + 0x6c) = g_unk0094345c;
    }
  }
after_move:
  if (*(char **)((char *)((DragWorld *)WORLD) + 0x12c) == g_unk009ca828 &&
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
  FUN_00663fb0(((DragWorld *)WORLD), object);
  FUN_004f2340(((DragWorld *)WORLD), object);
  FUN_004be910(object);
  FUN_0065cc60(object);
  if (g_unk009c5a00 && (*(u8 *)(c + 0x1fc) & 0x80) &&
      *(i8 *)(c + 0x9db) == 0x58 && SuperCarry_Carrying(object)) {
    FUN_00645660(object, 1);
  }
  FUN_005f9b90(object);
  FUN_00631960(object);
  FUN_005e4500(object);
  FUN_005e1490(((DragWorld *)WORLD), object);
  if (g_unk00ac74f0) {
    FUN_005e25e0(object);
  }
  FUN_005e3850(object);
  FUN_0064b630(object, pa_30);
  ForcePushCode((MoveObj *)object, pb_30, pb_34);
  ForcePushed_MoveCode((MoveObj *)object);
  ForcedBackCode((MoveObj *)object);
  FUN_005e5850(object, ((DragWorld *)WORLD));
  FUN_004bf320((JObj *)object);
  FUN_004317e0(object, FRAMETIME);
  if (FUN_0065a100(object, pad)) {
    pb_30 = 0;
  }
  FUN_0065a600(object, 0);
  FUN_005d0160(object);
  if (((DragWorld *)WORLD) &&
      (*(char **)((char *)((DragWorld *)WORLD) + 0x12c) == g_unk009ca7b4 ||
       *(char **)((char *)((DragWorld *)WORLD) + 0x12c) == g_unk009ca7b8)) {
    if ((((char **)Player)[0] &&
         *(u8 *)(((char **)Player)[0] + 0x9db) == 0x3c) ||
        (((char **)Player)[1] &&
         *(u8 *)(((char **)Player)[1] + 0x9db) == 0x3c)) {
      pb_34 = 0;
    }
    TakeOverCode(object, pb_34);
  } else if (*(i8 *)(c + 0x9db) != 0x72) {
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
    i32 f = 8;
    if (*(u32 *)(k + 0x13c) & 0x400000) {
      f = 0x109;
    }
    FUN_005d0dd0(object, pa_30, pa_28, f, pb_2c, pa_2c, -1);
  }
  GizPanel_MoveCode(((DragWorld *)WORLD), object, pb_30);
  if (*(u32 *)(*(char **)(c + 0x54) + 4) & 0x100000) {
    FUN_005ac180(object);
  }
  FUN_004fb2d0(object);
  FUN_00645f20(((DragWorld *)WORLD), object);
  FUN_00665380(object);
  FUN_005de070(WORLD, object);
  WeaponOutCode(object);
  FUN_00639dd0(object);
  FUN_0063a110(object);
  FUN_0063a690(object);
  FUN_0062b9a0(((DragWorld *)WORLD), object);
  k = *(char **)(*(char **)(c + 0x54) + 0x24);
  if ((*(u32 *)(k + 0x148) & 0x200) && !(*(u32 *)(c + 0x1418) & 0x400000)) {
    FUN_006073a0(object, 0);
  }
  FUN_005f56d0(object, pb_2c, pb_30, 0);
  HatTimerUpdate(object);
  FUN_005a8400((TechnoHoldWorld *)((DragWorld *)WORLD),
               (TechnoHoldPlayer *)object);
  BuildIt_MoveCode(object);
  FUN_0063ca10(object);
  FUN_00676fc0(object, pb_30);
  Lever_MoveCode(((DragWorld *)WORLD), object);
  {
    char *e = *(char **)(c + 0x1144);
    if ((e && (e[0x14] & 4)) || *(u16 *)(c + 0x15b0) == g_unk00936438 ||
        (e && (e[0x14] & 0x20) && Cheat_IsOn(g_unk009372e0))) {
      FUN_005d6d10(((DragWorld *)WORLD), object);
    }
    e = *(char **)(c + 0x1144);
    if (e && (e[0x14] & 8)) {
      FUN_004f37e0(((DragWorld *)WORLD), object);
    }
  }
  if (!(*(u8 *)(*(char **)(c + 0x54) + 4) & 8)) {
    FUN_00500590(((DragWorld *)WORLD), object, pa_30 | pb_30, 2.0f);
  }
  FUN_0066d190(object, pb_30);
  FUN_005f56d0(object, pb_2c, pb_30, 1);
  k = *(char **)(*(char **)(c + 0x54) + 0x24);
  if (*(u32 *)(k + 0x148) & 0x800000) {
    FUN_004f37e0(((DragWorld *)WORLD), object);
  }
  carried = 0;
  if (g_unk00962144) {
    if (PlayerItems_GetAllCarriedItemFlags(object) & 1) {
      carried = 1;
    }
  } else {
    carried = (*(u32 *)(c + 0x140c) >> 6) & 1;
  }
  FUN_004c1c60((JObj *)object, pb_2c, pa_2c, 0, carried);
  {
    i32 flag = carried && *(u16 *)(c + 0x15b0) != (*(u16 *)&g_unk00936454) &&
               *(u16 *)(c + 0x15b0) != g_unk00936440 &&
               *(u16 *)(c + 0x15b0) != g_unk00936434;
    FUN_004c2340(object, pb_2c, pa_2c, flag, 0, 0.0f);
  }
  DodgeCode(c, pb_2c, pb_28);
  FUN_0040ca00(((DragWorld *)WORLD), object);
  {
    BoltTypeKw_s *bolt =
        BoltType_FindByID(PlayerItems_GetSlotValue(object, g_unk00961c20),
                          (BTWorld_s *)((DragWorld *)WORLD));
    u64 bf;
    if (bolt &&
        (bf = *(u64 *)((char *)bolt + 0x58),
         ((bf & 0x80000000ULL) || (bf & 0x40000000000ULL))) &&
        ((*(u8 *)(c + 0x1fc) & 0x80) || *(u8 *)(c + 0x1420) == 9)) {
      i8 st = *(i8 *)(c + 0x9db);
      if (st == -1) {
        FUN_004d9330(object, pb_30, 0, 0, 1, 0);
      } else if (st == 0xa) {
        if (bf & 0x40000000000ULL) {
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
        i8 st = *(i8 *)(c + 0x9db);
        if (st == -1 || st == 0xa) {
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
    CommunicateCode((MoveObj *)object, pad->hi & g_unk0095f730, 0);
  }
  FireBountyHunterRocket((MoveObj *)object);
  BeastStartFallCode((MoveObj *)object);
  BeastCrushCode((JObj *)object);
  FUN_004bfa00(object);
  ElectricShock_MoveCode(object, pb_2c, pb_30);
  FUN_004b6540(object, pb_30);
  FUN_0042f4e0(object, pb_2c, pb_30);
  ForceGlowCode((MoveObj *)object, 0xca);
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
  if (*(i8 *)(c + 0x9db) == 0x5d && *(u8 *)(c + 0x9d9) == 2) {
    f32 v = *(f32 *)(c + 0x998) - FRAMETIME * 2.0f;
    *(f32 *)(c + 0x998) = v;
    if (v <= 0.0f) {
      *(i8 *)(c + 0x9db) = -1;
    }
  }
}
