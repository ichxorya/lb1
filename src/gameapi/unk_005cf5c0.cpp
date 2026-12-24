// gameapi/unk_005cf5c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gameapi_types.h"

// FUNCTION: LEGOBATMAN 0x005cf5c0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005cf660
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005cf670
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005cf5c0(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

extern i16 g_unk009618c8;
extern i16 g_unk009618b8;

// GLOBAL: LEGOBATMAN 0x0096049c
extern i32 g_unk0096049c;
// GLOBAL: LEGOBATMAN 0x009618d0
extern i16 g_unk009618d0;

extern i32 g_unk00ac7454;
extern f32 g_unk00965608;
i32 FUN_0063a750(char *obj, i32 a, f32 b, f32 c);
void NewBuzzFrames(void *pad, i32 frames, i32 c);
i32 GameAudio_GetPlrSfxBits(void *object_ptr);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

// FUNCTION: LEGOBATMAN 0x005cf690
static void Unk005cf690(char *obj) {
  if ((*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x148) & 0x200) &&
      !(*(u32 *)(obj + 0x1418) & 0x400000)) {
    i32 sfx;
    g_unk00ac7454 = 1;
    if (FUN_0063a750(obj, *(i32 *)(obj + 0x9a8), 1.0f, 1.0f)) {
      NewBuzzFrames(**(void ***)(obj + 0x112c), 2, 0);
      sfx = 0x70;
    } else {
      NewBuzzFrames(**(void ***)(obj + 0x112c), 1, 0);
      sfx = 0x71;
    }
    GameAudio_PlaySfx(sfx, (nuvec_s *)(obj + 0x80),
                      GameAudio_GetPlrSfxBits(obj), 0);
    g_unk00ac7454 = 0;
  } else {
    FUN_0063a750(obj, *(i32 *)(obj + 0x9a8), g_unk00965608, g_unk00965608);
  }
}

struct Unk5cf760Obj;
void FUN_00645490(Unk5cf760Obj *o);
void PlayJumpSfx(void *object_, i32 type);
void ResetAnimPacket(void *packet, i32 animation);

// FUNCTION: LEGOBATMAN 0x005cf760
void FUN_005cf760(char *obj, i32 type, i32 sfx) {
  FUN_00645490((Unk5cf760Obj *)obj);
  i32 g = g_unk0096049c;
  if (g != -1) {
    *(f32 *)(obj + 0x98c) = 0.0f;
    *(u8 *)(obj + 0x9db) = (u8)g;
    *(u8 *)(obj + 0x9df) = (u8)type;
    *(i16 *)(obj + 0x9d0) = *(i16 *)(obj + 0x1640);
    i32 c = (type == 4 || type == 3);
    *(f32 *)(obj + 0x9a4) = *(f32 *)(obj + 0x17c);
    *(f32 *)(obj + 0x9a0) = 0.0f;
    *(u32 *)(obj + 0x9e4) =
        ((c & 1) << 16) | (*(u32 *)(obj + 0x9e4) & 0xfff26fff);
    *(u8 *)(obj + 0x9e0) = 1;
    if (sfx != -1) {
      GameAudio_PlaySfx(sfx, (nuvec_s *)(obj + 0x80), 0, 0);
    } else if ((u8)type != 6 && (u8)type != 7) {
      PlayJumpSfx(obj, 0);
    }
    *(f32 *)(obj + 0x978) = 0.0f;
  }
  *(u8 *)(obj + 0x24d) = 0;
  *(i16 *)(obj + 0x159c) = 0;
  *(f32 *)(obj + 0x6c) =
      *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xc0);
  *(u32 *)(obj + 0x130c) |= 0x400000;
  *(f32 *)(obj + 0x11e4) = 0.0f;
  *(f32 *)(obj + 0x11c8) = 0.0f;
  *(i32 *)(obj + 0x11b8) = 0;
  ResetAnimPacket(obj + 8, -1);
  *(i16 *)(obj + 0x244) = 0;
  *(i16 *)(obj + 0x248) = 0;
  *(u8 *)(obj + 0x15c2) = 2;
}

// FUNCTION: LEGOBATMAN 0x005cf890
void FUN_005cf890(char *obj, f32 height, i32 force) {
  f32 remaining_height =
      height - ((f64) * (f32 *)(obj + 0x17c) - *(f32 *)(obj + 0x9a4));
  if (remaining_height > 0.0f) {
    f32 radicand = (f64) *
                   (f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xb8) *
                   -2.0 * remaining_height;
    f32 speed = NuFsqrt(radicand);
    if (force != 0 || speed > *(f32 *)(obj + 0x6c)) {
      *(f32 *)(obj + 0x6c) = speed;
    }
  } else if (force != 0) {
    *(f32 *)(obj + 0x6c) = 0.0f;
  }
}
// FUNCTION: LEGOBATMAN 0x005cf920
void Unk005cf920(char *obj) {
  i32 v = g_unk0096049c;
  if (v != -1) {
    *(u8 *)(obj + 0x9db) = (u8)v;
    *(u8 *)(obj + 0x9df) = 0;
    *(i16 *)(obj + 0x9d0) = g_unk009618d0;
    *(f32 *)(obj + 0x978) = 0.0f;
    u32 f = *(u32 *)(obj + 0x9e4);
    f = (f & 0xfff6afff) | 0x48000;
    *(u8 *)(obj + 0x9e0) = 2;
    *(u32 *)(obj + 0x9e4) = f;
    *(i32 *)(obj + 0x11b8) = 0;
  } else {
    *(i32 *)(obj + 0x11b8) = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005cf990
i32 Unk005cf990(char *obj) {
  i16 a = g_unk009618c8;
  if (a != -1 && (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[a] != 0) {
    return a;
  }
  a = g_unk009618b8;
  if (a != -1 && (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[a] != 0) {
    return a;
  }
  return *(i16 *)(obj + 0x1640);
}

extern i16 g_unk009618cc;
extern i16 g_unk009618c0;

// FUNCTION: LEGOBATMAN 0x005cf9e0
i32 Unk005cf9e0(char *obj) {
  i16 a = g_unk009618cc;
  if (a != -1 && (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[a] != 0) {
    return a;
  }
  a = g_unk009618c0;
  if (a != -1 && (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[a] != 0) {
    return a;
  }
  return *(i16 *)(obj + 0x1642);
}

struct Unk005cfd70Info {
  char pad0[8];
  u64 flags;
};
extern Unk005cfd70Info *CInfo;
struct Unk005cfd70Res {
  char pad0[0xc];
  i32 *list;
};

extern i32 g_unk00960520;

struct Unk5cfc30Inner {
  char pad0[0x24];
  char *p24;
};

struct Unk5cfc30Arr {
  char pad0[0x14];
  i32 slots[1];
};

#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"

struct Mtx5cfc30 {
  f32 m[12];
  nuvec_s translation;
  f32 w;
};

struct Unk5cfc30Obj {
  char pad0[0x50];
  Unk5cfc30Arr *p50;
  Unk5cfc30Inner *p54;
  char pad58[4];
  f32 f5c;
  char pad60[4];
  f32 f64;
  char pad68[0x80 - 0x68];
  f32 f80;
  char pad84[4];
  f32 f88;
  char pad8c[0x21c - 0x8c];
  f32 f21c;
  char pad220[0x258 - 0x220];
  u8 b258;
  char pad259[0xb98 - 0x259];
  Mtx5cfc30 locators[1];
};

extern i32 (*g_unk00abe2e4)(Unk5cfc30Obj *);

struct CharacterConfig {
  char pad0[0xc0];
  f32 jump_speed; // 0xc0
  char padc4[4];
  f32 jump_height;       // 0xc8
  f32 second_jump_speed; // 0xcc
  char padd0[4];
  f32 second_jump_height; // 0xd4
  char padd8[4];
  f32 jump_hold_duration; // 0xdc
  char pade0[0x13c - 0xe0];
  u32 flags_13c;
  char pad140[4];
  u32 flags_144;
  u32 flags_148;
  char pad14c[0x22b - 0x14c];
  u8 hover_fall_mode; // 0x22b
};

struct CharacterData {
  char pad0[4];
  u32 model_flags; // 0x4
  char pad8[0x24 - 8];
  CharacterConfig *config; // 0x24
};

struct JumpPad {
  void *bound_pad; // 0x0
  char pad4[4];
  u32 pressed; // 0x8
  char padc[0x28 - 0xc];
  f32 input_magnitude; // 0x28
};

struct JumpVehicle {
  char pad0[0x14];
  u8 flags_14;
};

struct GameObject_s {
  char pad0[8];
  char anim_packet[0x50 - 8];
  Unk005cfd70Res *character_model; // 0x50
  CharacterData *character_data;   // 0x54
  u16 facing_angle;
  u16 movement_facing_angle;
  nuvec_s position;
  nuvec_s velocity; // 0x68
  char pad74[0x80 - 0x74];
  nuvec_s collision_position; // 0x80
  nuvec_s start_position;     // 0x8c
  char pad98[0xa8 - 0x98];
  f32 origin_scale;
  char padac[0x17c - 0xac];
  f32 collision_min_y; // 0x17c
  char pad180[0x1e0 - 0x180];
  f32 bounds_half_height; // 0x1e0
  char pad1e4[0x1fc - 0x1e4];
  u32 flags_1fc;
  char pad200[0x220 - 0x200];
  f32 water_height; // 0x220
  char pad224[0x246 - 0x224];
  u16 movement_angle;
  char pad248[0x24d - 0x248];
  u8 ground_flags; // 0x24d
  char pad24e;
  i8 ground_layer; // 0x24f
  char pad250;
  i8 context_251;
  u8 is_underwater; // 0x252
  u8 b253;
  char pad254[0x418 - 0x254];
  i32 path_target;
  char pad41c[0x480 - 0x41c];
  u32 ai_flags;
  char pad484[0x94c - 0x484];
  nuvec_s external_force;
  nuvec_s launch_origin;
  char pad964[0x978 - 0x964];
  f32 jump_press_timer; // 0x978
  char pad97c[0x98c - 0x97c];
  f32 context_timer;
  char pad990[0x998 - 0x990];
  f32 context_duration;
  char pad99c[0x9a4 - 0x99c];
  f32 jump_start_height; // 0x9a4
  i32 targets_9a8[3];    // 0x9a8
  char pad9b4[0x9bc - 0x9b4];
  nuvec_s *big_jump_destination;
  char pad9c0[0x9d0 - 0x9c0];
  i16 context_animation;
  char pad9d2[0x9d7 - 0x9d2];
  u8 landing_followup; // 0x9d7
  char pad9d8;
  u8 context_phase;
  u8 big_jump_animation;
  i8 character_context;
  char pad9dc[0x9de - 0x9dc];
  i8 b9de;
  u8 action_movement_state; // 0x9df
  u8 jump_sequence;         // 0x9e0
  char pad9e1[0x9e4 - 0x9e1];
  u32 context_variant_flags;
  char pad9e8[0x9f8 - 0x9e8];
  char mini_anim_packet[0x112c - 0x9f8]; // 0x9f8
  JumpPad *pad;                          // 0x112c
  char pad1130[0x1144 - 0x1130];
  JumpVehicle *vehicle; // 0x1144
  char pad1148[0x11b8 - 0x1148];
  void *airborne_collision_target; // 0x11b8
  char pad11bc[0x11c0 - 0x11bc];
  f32 ground_contact_grace_timer; // 0x11c0
  f32 jump_reentry_timer;         // 0x11c4
  f32 airborne_input_timer;       // 0x11c8
  char pad11cc[0x11d4 - 0x11cc];
  f32 communicate_blend; // 0x11d4
  char pad11d8[0x11e4 - 0x11d8];
  f32 delayed_turn_timer; // 0x11e4
  char pad11e8[0x1204 - 0x11e8];
  f32 quick_shoot_timer; // 0x1204
  char pad1208[0x1210 - 0x1208];
  f32 jump_variant_timer; // 0x1210
  f32 jump_chain_timer;   // 0x1214
  char pad1218[0x123c - 0x1218];
  f32 fall_animation_timer; // 0x123c
  char pad1240[0x127c - 0x1240];
  f32 f127c;
  char pad1280[0x12f8 - 0x1280];
  u16 current_input_angle; // 0x12f8
  char pad12fa[0x130c - 0x12fa];
  u32 flags_130c;
  u32 flags_1310;
  char pad1314[0x131c - 0x1314];
  u8 jump_variant_state; // 0x131c
  char pad131d[0x1324 - 0x131d];
  u8 action_suppressed; // 0x1324
  char pad1325[0x132a - 0x1325];
  u8 slam_effect; // 0x132a
  char pad132b[0x140c - 0x132b];
  u32 flags_140c;
  u32 flags_1410;
  u32 flags_1414;
  u32 flags_1418;
  char pad141c[0x1434 - 0x141c];
  f32 big_jump_height;
  char pad1438[0x1524 - 0x1438];
  f32 character_bottom;
  char pad1528[0x1570 - 0x1528];
  f32 fall_acceleration_timer; // 0x1570
  char pad1574[0x159c - 0x1574];
  i16 terrain_contact_mask; // 0x159c
  char pad159e[0x15b0 - 0x159e];
  i16 id;
  char pad15b2[0x15c0 - 0x15b2];
  u8 contact_count; // 0x15c0
  char pad15c1[0x1640 - 0x15c1];
  i16 jump_animation; // 0x1640
  i16 land_animation; // 0x1642
};
void Player_ClearContext(GameObject_s *obj, i32 mode);
void Player_ResetContexts(GameObject_s *obj);
void PlayJumpSfx(GameObject_s *object_, i32 type);
extern "C" f32 _AnimDuration(i32 a, i32 b, f32 c, f32 d, i32 e);
void _ResetAnimPacket(void *packet, i32 animation);
extern i32 g_unk009604a0;
extern i16 (*g_unk00960bd4)(GameObject_s *);

// FUNCTION: LEGOBATMAN 0x005cfa30
i32 StartBigJump(GameObject_s *object, nuvec_s *destination, i32 mode,
                 f32 height, f32 duration_scale, i32 animation, i32 use_dest) {
  if (g_unk009604a0 == -1) {
    return 0;
  }
  if ((object->character_data->model_flags & 0x200000) != 0) {
    return 0;
  }
  Player_ClearContext(object, 0);
  Player_ResetContexts(object);
  object->big_jump_animation = (u8)animation;
  object->character_context = (i8)g_unk009604a0;
  object->context_phase = 1;
  object->context_animation = (i16)g_unk00960bd4(object);
  object->context_duration =
      _AnimDuration((i16)object->id, object->context_animation, 0.0f, 0.0f, 0);
  if (object->context_duration == 0.0f) {
    object->context_duration = 1.0f;
    object->context_animation = g_unk009618d0;
  } else {
    _ResetAnimPacket(object->anim_packet, -1);
  }
  object->context_duration *= duration_scale;
  object->external_force = object->position;
  object->context_timer = 0.0f;
  object->launch_origin = *destination;
  object->big_jump_destination = use_dest ? destination : 0;
  object->launch_origin.y -= object->character_bottom * object->origin_scale;
  object->movement_angle = object->facing_angle =
      object->movement_facing_angle =
          NuAtan2D(destination->x - object->external_force.x,
                   destination->z - object->external_force.z);
  object->flags_1410 = (object->flags_1410 & ~0x20000) | ((mode & 1) << 17);
  PlayJumpSfx(object, 2);
  object->ai_flags |= 0x2000000;
  object->path_target = 0;
  object->big_jump_height = height;
  if (height < 0.0f) {
    object->big_jump_height = 0.0f;
  }
  object->context_variant_flags &= ~0x200;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005cfc30
void FUN_005cfc30(Unk5cfc30Obj *obj, nuvec_s *start, nuvec_s *end) {
  i32 joint;
  if (g_unk00abe2e4 != 0 && g_unk00abe2e4(obj)) {
    start->x = obj->f80;
    start->z = obj->f88;
  } else {
    joint = (i8)obj->p54->p24[0x1f8];
    if (joint == -1 || obj->b258 == 0 || obj->p50 == 0 ||
        obj->p50->slots[joint] == 0) {
      start->x = obj->f5c;
      start->z = obj->f64;
    } else {
      start->x = obj->locators[joint].translation.x;
      start->z = obj->locators[joint].translation.z;
    }
  }
  start->y = obj->f21c;
  if (end != 0) {
    joint = (i8)obj->p54->p24[0x1f9];
    if (joint == -1 || obj->b258 == 0 || obj->p50 == 0 ||
        obj->p50->slots[joint] == 0) {
      *end = *start;
    } else {
      *end = obj->locators[joint].translation;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005cfd10
i32 ObjLandReady(char *obj) {
  i32 id = *(i8 *)(obj + 0x9db);
  if ((CInfo[id].flags & 0x1004) != 0) {
    if (g_unk00960520 == -1 || id != g_unk00960520 ||
        *(u8 *)(obj + 0x9d9) >= 1) {
      if (g_unk009604a4 == -1 || id != g_unk009604a4) {
        return 1;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005cfd70
i32 Unk005cfd70(char *obj) {
  if ((CInfo[*(i8 *)(obj + 0x9db)].flags & 8) != 0 && g_unk009618d0 != -1) {
    char *p = *(char **)(obj + 0x50);
    i32 *list = *(i32 **)(p + 0xc);
    if (list[g_unk009618d0] != 0) {
      return 1;
    }
  }
  return 0;
}

extern i16 g_unk009619bc;
struct GameObject_s;
void PlayJumpSfx(GameObject_s *object_, i32 type);
void NewRumble(struct nupad_s *pad, f32 strength, i32 a);

extern i32 g_unk00960504;
extern f32 g_unk00851af4;
extern "C" f32 _AnimDuration(i32 a, i32 b, f32 c, f32 d, i32 e);
void _ResetAnimPacket(void *packet, i32 animation);

// FUNCTION: LEGOBATMAN 0x005cfdc0
i32 FUN_005cfdc0(char *obj) {
  f32 zero = 0.0f;
  i16 a = *(i16 *)(obj + 0x1642);
  if (a != -1 && (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[a] != 0) {
    i32 b = g_unk00960504;
    if (b != -1) {
      if (!(*(f32 *)(*(char **)(obj + 0x112c) + 0x28) != zero)) {
        *(i16 *)(obj + 0x9d0) = a;
        *(u8 *)(obj + 0x9db) = (u8)b;
        *(f32 *)(obj + 0x98c) =
            _AnimDuration(*(i16 *)(obj + 0x15b0), a, zero, zero, 1);
        *(f32 *)(obj + 0x11c4) = 0.2f;
        _ResetAnimPacket(obj + 8, -1);
        return 1;
      }
    }
  }
  *(u8 *)(obj + 0x9db) = 0xff;
  return 0;
}

// GLOBAL: LEGOBATMAN 0x009619a8
extern i16 g_unk009619a8;
// GLOBAL: LEGOBATMAN 0x009619ac
extern i16 g_unk009619ac;
// GLOBAL: LEGOBATMAN 0x009619b0
extern i16 g_unk009619b0;
// GLOBAL: LEGOBATMAN 0x009618d8
extern i16 g_unk009618d8;
// GLOBAL: LEGOBATMAN 0x009619e0
extern i16 g_unk009619e0;
// GLOBAL: LEGOBATMAN 0x009618d4
extern i16 g_unk009618d4;
// GLOBAL: LEGOBATMAN 0x00ab39a4
extern i32 (*g_unk00ab39a4)(char *);
// GLOBAL: LEGOBATMAN 0x00ac757c
extern i32 (*g_unk00ac757c)(char *, i32);
void PlayLandSfx(GameObject_s *object, i32 type, i32 unk);
void ResetMiniAnimPacket(void *packet, i32 animation);
extern "C" f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                            f32 end_frame, i32 subtract_blend_out);
struct GAMECAMERA_s;
extern GAMECAMERA_s *GameCam;
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, void *source);
extern f32 g_unk008510bc;
void NewRumble(void *pad, f32 strength, i32 a);

struct Vehicle005cfe60 {
  u8 pad0[0x14];
  u8 b14_0 : 1;
  u8 b14_1 : 1;
  u8 b14_2 : 1; // 0x14 bit 2
  u8 b14_3 : 1; // 0x14 bit 3
  u8 b14_4 : 3;
  u8 b14_7 : 1; // 0x14 bit 7
};

#define VEH005CFE60(obj) (*(Vehicle005cfe60 **)((obj) + 0x1144))

static inline i32 HasAnim005cfe60(char *obj, i32 a) {
  return (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[a] != 0;
}

// from saga-pc legoapi/jumping.cpp StartFallLand
// FUNCTION: LEGOBATMAN 0x005cfe60
i32 FUN_005cfe60(char *obj, i32 action) {
  PlayLandSfx((GameObject_s *)obj, 0, 0);
  if (g_unk00960504 != -1) {
    if (action != -1 && HasAnim005cfe60(obj, action)) {
      *(i16 *)(obj + 0x9d0) = (i16)action;
    } else if (VEH005CFE60(obj) != 0 && VEH005CFE60(obj)->b14_3) {
      *(i16 *)(obj + 0x9d0) = g_unk009619a8;
    } else if (VEH005CFE60(obj) != 0 && VEH005CFE60(obj)->b14_2) {
      *(i16 *)(obj + 0x9d0) = g_unk009619ac;
    } else if (VEH005CFE60(obj) != 0 && VEH005CFE60(obj)->b14_7) {
      *(i16 *)(obj + 0x9d0) = g_unk009619b0;
    } else if (g_unk00ab39a4 != 0 && g_unk00ab39a4(obj) &&
               g_unk009618d8 != -1 && HasAnim005cfe60(obj, g_unk009618d8)) {
      *(i16 *)(obj + 0x9d0) = g_unk009618d8;
    } else if (g_unk00ac757c != 0 && g_unk00ac757c(obj, 0) &&
               g_unk009619e0 != -1 && HasAnim005cfe60(obj, g_unk009619e0)) {
      *(i16 *)(obj + 0x9d0) = g_unk009619e0;
    } else if (g_unk009618d4 != -1 && HasAnim005cfe60(obj, g_unk009618d4)) {
      *(i16 *)(obj + 0x9d0) = g_unk009618d4;
    } else if (g_unk009618c0 != -1 && HasAnim005cfe60(obj, g_unk009618c0)) {
      *(i16 *)(obj + 0x9d0) = g_unk009618c0;
    } else {
      *(i16 *)(obj + 0x9d0) = *(i16 *)(obj + 0x1642);
    }
    if (HasAnim005cfe60(obj, *(i16 *)(obj + 0x9d0))) {
      *(u8 *)(obj + 0x9db) = (u8)g_unk00960504;
      ResetAnimPacket(obj + 8, -1);
      ResetMiniAnimPacket(obj + 0x9f8, -1);
      *(f32 *)(obj + 0x123c) = 0.0f;
      *(f32 *)(obj + 0x98c) = AnimDuration(
          *(i16 *)(obj + 0x15b0), *(i16 *)(obj + 0x9d0), 0.0f, 0.0f, 1);
      u32 flags = *(u32 *)(obj + 0x1310);
      *(u32 *)(obj + 0x1310) = (flags & ~0x4000) | ((flags & 0x2000) << 1);
      if (*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x13c) &
          0x800000) {
        GameCam_Judder(GameCam, 0.5f, 0, obj + 0x80);
        NewRumble(**(void ***)(obj + 0x112c), g_unk008510bc, 0);
      }
      return 1;
    }
  }
  *(u32 *)(obj + 0x1310) &= ~0x2000;
  return 0;
}

extern i32 g_unk009604d8;
extern i16 g_unk00961954;
extern "C" f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                            f32 end_frame, i32 subtract_blend_out);
void ResetAnimPacket(struct ANIMPACKET_s *packet, i32 animation);
void PlayJumpSfx(GameObject_s *object_, i32 type);

// FUNCTION: LEGOBATMAN 0x005d0080
i32 FUN_005d0080(char *obj) {
  if (g_unk009604d8 == -1 || g_unk00961954 == -1 ||
      (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[g_unk00961954] == 0) {
    return 0;
  }
  *(i8 *)(obj + 0x9db) = (i8)g_unk009604d8;
  ResetAnimPacket(obj + 8, -1);
  *(i16 *)(obj + 0x9d0) = g_unk00961954;
  *(f32 *)(obj + 0x98c) = AnimDuration(*(i16 *)(obj + 0x15b0),
                                       *(i16 *)(obj + 0x9d0), 0.0f, 0.0f, 1);
  if (*(f32 *)(obj + 0x98c) <= 0.0f) {
    *(f32 *)(obj + 0x98c) = 1.0f;
  }
  *(u32 *)(obj + 0x130c) |= 0x400000;
  *(f32 *)(obj + 0x11e4) = 0.0f;
  *(u32 *)(obj + 0x9e4) &= ~0x8000;
  *(f32 *)(obj + 0x11c8) = 0.0f;
  PlayJumpSfx(obj, 2);
  return 1;
}

struct GAMECAMERA_s;
extern GAMECAMERA_s *GameCam;
extern f32 FRAMETIME;
extern i32 g_unk0095f728;
i32 CurrentAnim(void *packet);
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, void *source);

// FUNCTION: LEGOBATMAN 0x005d0160
void FUN_005d0160(char *obj) {
  if (g_unk009604d8 != -1) {
    if (*(i8 *)(obj + 0x9db) == g_unk009604d8) {
      if ((*(u32 *)(obj + 0x130c) & 0x400000) &&
          !(*(u32 *)(*(char **)(obj + 0x112c) + 4) & g_unk0095f728)) {
        *(u32 *)(obj + 0x130c) &= ~0x400000;
      }
      *(f32 *)(obj + 0x98c) = *(f32 *)(0x98c + obj);
      if ((*(i32 **)(*(char **)(obj + 0x50) + 0xc))[*(i16 *)(obj + 0x9d0)] !=
              0 &&
          CurrentAnim(obj + 8) != *(i16 *)(obj + 0x9d0)) {
        return;
      }
      *(f32 *)(obj + 0x98c) -= FRAMETIME;
      if (!(*(f32 *)(obj + 0x98c) <= 0.0f)) {
        return;
      }
      *(u8 *)(obj + 0x9db) = 0xff;
      if (*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x13c) &
          0x800000) {
        GameCam_Judder(GameCam, 0.25f, 0, obj + 0x80);
        NewRumble(*(void **)(*(char **)(obj + 0x112c)), 0.3f, 0);
      }
      if ((*(u32 *)(*(char **)(obj + 0x112c) + 4) & g_unk0095f728) &&
          !(*(u32 *)(obj + 0x130c) & 0x400000)) {
        FUN_005d0080(obj);
      } else {
        *(f32 *)(obj + 0x68) = 0.0f;
        *(f32 *)(obj + 0x70) = 0.0f;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005d02a0
i32 FUN_005d02a0(char *obj, f32 a) {
  if (g_unk0096049c != -1) {
    u32 v;
    *(u8 *)(obj + 0x9db) = (u8)g_unk0096049c;
    *(u8 *)(obj + 0x9df) = 4;
    *(i16 *)(obj + 0x9d0) = g_unk009619bc;
    *(f32 *)(obj + 0x98c) = 0.0f;
    if (*(u8 *)(obj + 0x1fc) & 0x80) {
      *(u32 *)(obj + 0x140c) |= 0x8000;
    }
    *(f32 *)(obj + 0x6c) = a;
    *(u8 *)(obj + 0x9e0) = 0;
    PlayJumpSfx((GameObject_s *)obj, 4);
    NewRumble(**(void ***)(obj + 0x112c), 0.5f, 0);
    v = *(u32 *)(obj + 0x9e4);
    *(f32 *)(obj + 0x978) = 0.0f;
    v &= 0xfff7ffff;
    v |= 0x50000;
    *(u32 *)(obj + 0x9e4) = v;
    return 1;
  }
  return 0;
}

extern i16 g_unk00961978;
struct nuvec_s;
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

// FUNCTION: LEGOBATMAN 0x005d0350
i32 FUN_005d0350(char *obj) {
  if (g_unk00960478 != -1 && *(u8 *)(obj + 0x251) != 0x1a) {
    *(u8 *)(obj + 0x9db) = (u8)g_unk00960478;
    i16 id = g_unk00961978;
    *(f32 *)(obj + 0x98c) = 0.0f;
    *(f32 *)(obj + 0x998) = 0.4f;
    *(i16 *)(obj + 0x9d0) = id;
    *(u8 *)(obj + 0x9d9) = 0;
    *(i32 *)(obj + 0x9bc) = 0;
    if (*(u8 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x14f) & 1) {
      GameAudio_PlaySfx(0xb6, (nuvec_s *)(obj + 0x80),
                        1 << *(u8 *)(obj + 0x24c), 0);
    } else {
      GameAudio_PlaySfx(0xb4, (nuvec_s *)(obj + 0x80),
                        1 << *(u8 *)(obj + 0x24c), 0);
    }
    return 1;
  }
  return 0;
}

struct V3_5d0400 {
  f32 x;
  f32 y;
  f32 z;
};
// GLOBAL: LEGOBATMAN 0x0095f72c
extern u32 g_unk0095f72c;
// GLOBAL: LEGOBATMAN 0x00960474
extern i32 g_unk00960474;
// GLOBAL: LEGOBATMAN 0x00960bdc
extern f32 g_unk00960bdc;
// GLOBAL: LEGOBATMAN 0x009619bc
extern i16 g_unk009619bc;
extern "C" f32 *AnimPlaying(void *packet, i32 animation, i32 target,
                            i32 source);
extern "C" void NuVecRotateY(V3_5d0400 *v, V3_5d0400 *v0, i32 a);
extern "C" void NuVecAdd(V3_5d0400 *out, V3_5d0400 *a, V3_5d0400 *b);
extern "C" void NuVecSub(V3_5d0400 *out, V3_5d0400 *a, V3_5d0400 *b);
void ResetMiniAnimPacket(struct MINIANIMPACKET_s *packet, i32 animation);
u64 Cheats_CheckFlags(u64 flags);
void FUN_005d7a10(V3_5d0400 *p, f32 f, i32 i, void *x, i32 z, char *obj);

// FUNCTION: LEGOBATMAN 0x005d0400
void FUN_005d0400(char *obj) {
  i32 a = g_unk00960478;
  i32 id;
  if (a == -1) {
    return;
  }
  id = *(i8 *)(obj + 0x9db);
  if (id == a) {
    if (*(u8 *)(obj + 0x24d) == 0 && *(f32 *)(obj + 0x21c) != 2000000.0 &&
        (*(f32 *)(obj + 0x17c) - *(f32 *)(obj + 0x21c)) >
            *(f32 *)(obj + 0x1e0) &&
        (*(u32 *)(*(char **)(obj + 0x112c) + 8) & g_unk0095f72c) &&
        g_unk009619bc != -1 &&
        *(i32 *)(*(char **)(*(char **)(obj + 0x50) + 0xc) +
                 (i32)g_unk009619bc * 4) != 0 &&
        Cheats_CheckFlags(0x40000000) != 0 &&
        FUN_005d02a0(obj, g_unk00960bdc) != 0) {
      ResetAnimPacket(obj + 8, -1);
      ResetMiniAnimPacket(obj + 0x9f8, -1);
      return;
    }
    *(u32 *)(obj + 0x1310) |= 0x8000;
    {
      i32 anim = *(i16 *)(obj + 0x9d0);
      if (*(i32 *)(*(char **)(*(char **)(obj + 0x50) + 0xc) + anim * 4) != 0 &&
          !AnimPlaying(obj + 8, anim, 1, 0)) {
        return;
      }
    }
    *(f32 *)(obj + 0x98c) += FRAMETIME;
    GameAudio_PlaySfx(0xab, (nuvec_s *)(obj + 0x80), 0, 0);
    if (*(u8 *)(obj + 0x24d) != 0) {
      *(u8 *)(obj + 0x9db) = 0xff;
      if (*(i32 *)(obj + 0x1144) != 0) {
        GameAudio_PlaySfx(0xb5, (nuvec_s *)(obj + 0x80),
                          1 << *(u8 *)(obj + 0x24c), 0);
      } else {
        GameAudio_PlaySfx(0xb7, (nuvec_s *)(obj + 0x80),
                          1 << *(u8 *)(obj + 0x24c), 0);
      }
      return;
    }
    if (*(u8 *)(obj + 0x251) != 0x1a) {
      if (*(u32 *)(*(char **)(obj + 0x112c) + 4) & g_unk0095f728) {
        if (*(f32 *)(obj + 0x998) < (f64)0.1f) {
          *(f32 *)(obj + 0x998) = 0.1f;
        }
        if (AnimPlaying(obj + 8, *(i16 *)(obj + 0x9d0), 0, 0) &&
            *(i32 *)(obj + 0x1144) != 0 && *(i32 *)(obj + 0x134c) != 0 &&
            (*(u8 *)(*(char **)(obj + 0x1144) + 0x14) & 2)) {
          V3_5d0400 v0;
          V3_5d0400 pts[2];
          v0.x = 0.015f;
          v0.y = 0.0f;
          v0.z = 0.0f;
          NuVecRotateY(&v0, &v0, *(u16 *)(obj + 0x246));
          pts[0] = pts[1] = *(V3_5d0400 *)(*(char **)(obj + 0x134c) + 0x30);
          NuVecAdd(&pts[0], &pts[0], &v0);
          NuVecSub(&pts[1], &pts[1], &v0);
          FUN_005d7a10(pts, 0.25f, 0xffff8080, obj + 0x1344, 0, obj);
          pts[0] = pts[1] = *(V3_5d0400 *)(*(char **)(obj + 0x134c) + 0x70);
          NuVecAdd(&pts[0], &pts[0], &v0);
          NuVecSub(&pts[1], &pts[1], &v0);
          FUN_005d7a10(pts, 0.25f, 0xffff8080, obj + 0x1348, 0, obj);
        }
        return;
      }
      *(f32 *)(obj + 0x998) -= FRAMETIME;
      if (!(*(f32 *)(obj + 0x998) <= 0.0f)) {
        return;
      }
    }
    Unk005cf920(obj);
    return;
  }
  {
    i32 grab =
        (*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x144) >> 0x12) &
        1;
    i32 act = (*(u32 *)(*(char **)(obj + 0x112c) + 4) & g_unk0095f728) &&
              g_unk0096049c != -1 && id == g_unk0096049c &&
              *(f32 *)(obj + 0x98c) > (f64)0.1f && *(f32 *)(obj + 0x6c) <= 0.0f;
    if (act && grab == 0 && *(char **)(obj + 0x1144) != 0 &&
        (*(u8 *)(*(char **)(obj + 0x1144) + 0x14) & 2)) {
      grab = 1;
    }
    if (*(u8 *)(*(char **)(obj + 0x54) + 4) & 0x40) {
      return;
    }
    if (grab == 0 && !(*(char **)(obj + 0x1144) != 0 &&
                       (*(u8 *)(*(char **)(obj + 0x1144) + 0x14) & 2))) {
      return;
    }
    if (!((*(u32 *)(*(char **)(obj + 0x112c) + 8) & g_unk0095f728) ||
          act != 0)) {
      return;
    }
    if (*(u8 *)(obj + 0x24d) != 0) {
      return;
    }
    if (grab == 0 || !(*(f32 *)(obj + 0x11c0) <= 0.0f)) {
      if (g_unk009618d0 == -1 || !AnimPlaying(obj + 8, g_unk009618d0, 1, 0)) {
        return;
      }
    }
    if (*(i8 *)(obj + 0x9db) == -1 ||
        (g_unk00960474 != -1 && *(i8 *)(obj + 0x9db) == g_unk00960474 &&
         !(*(u8 *)(*(char **)(obj + 0x9bc) + 0x44) & 0x20)) ||
        (g_unk0096049c != -1 && *(i8 *)(obj + 0x9db) == g_unk0096049c &&
         *(u8 *)(obj + 0x9df) == 0 &&
         ((grab != 0 && *(f32 *)(obj + 0x98c) > 0.0f) ||
          (*(u32 *)(obj + 0x9e4) & 0x8000)))) {
      FUN_005d0350(obj);
    }
  }
}

struct Unk005c2250TerLayer {
  u32 flags;
  u32 pad4[6];
};
// GLOBAL: LEGOBATMAN 0x0096274c
extern Unk005c2250TerLayer g_unk0096274c[];
struct ClimbTypeEnt {
  u32 flags;
  char pad4[0x18];
};
// GLOBAL: LEGOBATMAN 0x009623cc
extern ClimbTypeEnt ClimbTypes[];
extern f32 g_unk00960bc8;
extern f32 g_unk00960bcc;
// GLOBAL: LEGOBATMAN 0x00961a40
extern i16 g_unk00961a40;
void FUN_005cf890(char *obj, f32 a, i32 b);

extern f32 AnimSpeedZ(void *model, i32 animation);
extern f32 g_unk00abe2f0;

// FUNCTION: LEGOBATMAN 0x005d0910
i32 FUN_005d0910(char *obj) {
  i32 anim = *(i16 *)(obj + 0x9d0);
  f32 speed;
  if (*(i32 *)(*(char **)(*(char **)(obj + 0x50) + 0xc) + anim * 4) != 0) {
    speed = AnimSpeedZ(*(void **)(obj + 0x50), anim);
  } else if (*(u32 *)(*(char **)(obj + 0x54) + 4) & 0x2000) {
    speed = *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xac);
  } else {
    speed = *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xb0);
  }
  u32 bit = (*(u32 *)(obj + 0x1fc) >> 7) & 1;
  if (bit == 0) {
    f32 r = *(f32 *)(*(char **)(obj + 0x112c) + 0x28) /
            *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xb0);
    speed = r * speed;
  }
  i32 held = *(i32 *)(obj + 0x9bc);
  if (held != 0) {
    speed = (f32)(speed * 0.25);
  }
  u16 angle;
  if (g_unk00abe2f0 != 0.0f) {
    angle = *(u16 *)(obj + 0x58);
  } else {
    angle = *(u16 *)(obj + 0x5a);
  }
  *(f32 *)(obj + 0x1440) = NuSinApprox(angle) * speed;
  *(f32 *)(obj + 0x1448) = NuSinApprox(angle + 0x4000) * speed;
  if (held == 0) {
    if (bit != 0) {
      *(f32 *)(obj + 0x1444) = -0.5f;
    } else if (*(u32 *)(*(char **)(obj + 0x54) + 4) & 0x2000) {
      *(f32 *)(obj + 0x1444) = -2.0f;
    } else {
      *(f32 *)(obj + 0x1444) = -0.375f;
    }
    if (*(f32 *)(obj + 0x98c) < 0.5f) {
      *(f32 *)(obj + 0x1444) =
          *(f32 *)(obj + 0x98c) * 2.0f * *(f32 *)(obj + 0x1444);
    }
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];

static inline i32 Unk_HasFlags_005d0a60(GameObject_s *obj, u32 flags) {
  return obj &&
         (*(u32 *)(*(char **)((char *)obj->character_data + 0x24) + 0x13c) &
          flags);
}

static inline GameObject_s *Unk_FindPlayer_005d0a60(u32 flags) {
  if (Unk_HasFlags_005d0a60(Player[0], flags))
    return Player[0];
  if (Unk_HasFlags_005d0a60(Player[1], flags))
    return Player[1];
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005d0a60
i32 FUN_005d0a60(void) {
  GameObject_s *obj = Unk_FindPlayer_005d0a60(0x400000);
  if (obj && (*(u8 *)((char *)obj + 0x1fc) & 0x80))
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005d0ab0
i32 FUN_005d0ab0(char *obj) {
  i32 g = g_unk0096049c;
  if (g == -1) {
    return 0;
  }
  if ((*(u8 *)(obj + 0x24d) & 2) && *(i8 *)(obj + 0x251) >= 0 &&
      *(i8 *)(obj + 0x251) < 0x20 &&
      (ClimbTypes[*(i8 *)(obj + 0x251)].flags & 0x40000)) {
    i32 r;
    if (*(i8 *)(obj + 0x9db) == g && *(f32 *)(obj + 0x978) > 0.0f) {
      r = 1;
    } else {
      r = 0;
    }
    Player_ClearContext((GameObject_s *)obj, 0);
    FUN_005cf760(obj, 0, -1);
    *(u32 *)(obj + 0x9e4) |= 0x40000;
    if (g_unk00961a40 != -1 &&
        (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[g_unk00961a40] != 0) {
      *(i16 *)(obj + 0x9d0) = g_unk00961a40;
    }
    if ((*(u8 *)(obj + 0x1fc) & 0x80) &&
        !(*(u32 *)(*(char **)(obj + 0x112c) + 4) & g_unk0095f728) && !r) {
      FUN_005cf890(obj, g_unk00960bcc, 1);
      GameAudio_PlaySfx(0x95, (nuvec_s *)(obj + 0x19c), r, r);
      return r + 1;
    }
    FUN_005cf890(obj, g_unk00960bc8, 1);
    GameAudio_PlaySfx(0x96, (nuvec_s *)(obj + 0x19c), 0, 0);
    return 1;
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x009604dc
extern i32 g_unk009604dc;
// GLOBAL: LEGOBATMAN 0x009619b4
extern i16 g_unk009619b4;
// GLOBAL: LEGOBATMAN 0x008510f4
extern f32 g_unk008510f4;
// GLOBAL: LEGOBATMAN 0x00851120
extern f32 g_unk00851120;
void SelectOpponent(void *obj, f32 range, f32 extra_radius, i32 mode,
                    i32 gizmo_first, void *ctx, u32 flags);
void SetWeaponOut(void *object);

// FUNCTION: LEGOBATMAN 0x005d0bf0
void FUN_005d0bf0(char *obj, f32 x, f32 y) {
  i32 g = g_unk0096049c;
  if (g == -1) {
    return;
  }
  i32 h = g_unk009604dc;
  i32 mode;
  if (h != -1 && *(i8 *)(obj + 0x9db) == h) {
    mode = 1;
  } else {
    mode = 3;
  }
  f32 zero = 0.0f;
  *(u8 *)(obj + 0x9db) = (u8)g;
  *(u8 *)(obj + 0x9df) = 3;
  *(i16 *)(obj + 0x9d0) = g_unk009619b4;
  *(f32 *)(obj + 0x98c) = zero;
  *(u32 *)(obj + 0x9e4) &= 0xffffff7f;
  if (*(u8 *)(obj + 0x1fc) & 0x80) {
    *(u32 *)(obj + 0x140c) |= 0x8000;
  }
  *(f32 *)(obj + 0x6c) = x;
  *(u32 *)(obj + 0x9e4) = (*(u32 *)(obj + 0x9e4) & 0xfff7ffff) | 0x10000;
  *(f32 *)(obj + 0x978) = zero;
  *(u8 *)(obj + 0x9e0) = 0;
  if (y > zero) {
    f32 t = y - (*(f32 *)(obj + 0x17c) - *(f32 *)(obj + 0x9a4));
    if (t > zero) {
      f64 k = *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xb8) * -2.0;
      t = NuFsqrt(k * t);
      if (t > *(f32 *)(obj + 0x6c)) {
        *(f32 *)(obj + 0x6c) = t;
      }
    }
  }
  if ((*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x148) & 0x200) &&
      !(*(u32 *)(obj + 0x1418) & 0x400000)) {
    GameAudio_PlaySfx(0x6f, (nuvec_s *)(obj + 0x80),
                      GameAudio_GetPlrSfxBits(obj), 0);
  } else {
    PlayJumpSfx(obj, 3);
  }
  NewBuzzFrames(**(void ***)(obj + 0x112c), 1, 0);
  i32 anim = *(i16 *)(obj + 0x9d0);
  if (*(i32 *)(*(char **)(*(char **)(obj + 0x50) + 0xc) + anim * 4) != 0) {
    *(f32 *)(obj + 0x988) = AnimSpeedZ(*(void **)(obj + 0x50), anim);
  } else {
    *(f32 *)(obj + 0x988) = g_unk008510f4;
  }
  SelectOpponent(obj, g_unk00851120, 1.0f, 2, 0, obj + 0x9a8, mode);
  if (*(u8 *)(*(char **)(obj + 0x54) + 4) & 8) {
    SetWeaponOut(obj);
  }
}

struct WORLDINFO_s;
struct EXPLOSION;
struct AISYS;
struct APIOBJECT;
struct AIPACKET;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void NewRumbleAllPlayers(float strength, float duration, i32 frames, i32);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
EXPLOSION *AddExplosion(nuvec_s *position, float radius, float strength,
                        GameObject_s *object, i32 effect, i32 flags, i32 b);
void AISysGetCharacterPathPos(AISYS *system, APIOBJECT *object,
                              AIPACKET *packet, i32 checks, i32 ground);
// GLOBAL: LEGOBATMAN 0x009618c8
extern i16 g_unk009618c8;
// GLOBAL: LEGOBATMAN 0x009618d0
extern i16 g_unk009618d0;
// GLOBAL: LEGOBATMAN 0x00960bd8
extern i16 (*g_unk00960bd8)(char *);
// GLOBAL: LEGOBATMAN 0x00abe2e0
extern void (*g_unk00abe2e0)(char *);
// GLOBAL: LEGOBATMAN 0x009ca98c
extern f32 g_unk009ca98c;
struct SplashObjView;
struct Unk0063a5a0View;
struct Unk5a6520Obj;
struct Unk5e7900Obj;
struct Unk5f9090View;
struct Unk00607140Obj;
struct Unk659fb0Obj;
struct APIDEBRISSYS_s;
struct GAMEPAD_s;
extern "C" int abs(int);
i32 qrand(void);
i32 RotDiff(u16 current, u16 target);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
i32 AddGameDebrisRot(APIDEBRISSYS_s *system, i32 type, nuvec_s *position,
                     i32 count, u16 z_rotation, u16 y_rotation);
f32 AnimListFrame(void *model, i32 animation, i32 frame);
i32 Unk_AnimState(Unk5e7900Obj *c, f32 *out);
u16 GamePad_InputAngle(GameObject_s *object, GAMEPAD_s *pad);
void StartQuickShoot(GameObject_s *o, i32 action);
void UpdateLastSafePosition(GameObject_s *object);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
void FUN_005a0300(i32 sfx_id, char *obj, nuvec_s *position, i32 unused);
u8 Unk5a6520_TestBits(Unk5a6520Obj *obj, u8 mask);
void FUN_005a6750(char *t, char *o);
void Hint_SetComplete(i32 id);
void FUN_005f9090(Unk5f9090View *o, i32 flag);
i32 Unk_00607140(Unk00607140Obj *obj, i32 flag);
void FastWeaponOut(GameObject_s *object, i32 force_sound);
void FastWeaponIn(GameObject_s *object, i32 force_sound);
void FUN_0063a5a0(Unk0063a5a0View *o, u8 v);
void FUN_0063a620(char *obj);
void FUN_00659fb0(Unk659fb0Obj *obj);
void FUN_00439bf0(SplashObjView *obj, nuvec_s *pos, i32 flag);
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;
// GLOBAL: LEGOBATMAN 0x00960488
extern i32 g_unk00960488;
// GLOBAL: LEGOBATMAN 0x00960498
extern i32 g_unk00960498;
// GLOBAL: LEGOBATMAN 0x009604a8
extern i32 g_unk009604a8;
// GLOBAL: LEGOBATMAN 0x009604ac
extern i32 g_unk009604ac;
// GLOBAL: LEGOBATMAN 0x009604d0
extern i32 LEGOCONTEXT_WEAPONIN;
// GLOBAL: LEGOBATMAN 0x009604d4
extern i32 LEGOCONTEXT_WEAPONOUT;
// GLOBAL: LEGOBATMAN 0x00960508
extern i32 g_unk00960508;
// GLOBAL: LEGOBATMAN 0x0096050c
extern i32 g_unk0096050c;
// GLOBAL: LEGOBATMAN 0x00960510
extern i32 g_unk00960510;
// GLOBAL: LEGOBATMAN 0x00960514
extern i32 g_unk00960514;
// GLOBAL: LEGOBATMAN 0x00960518
extern i32 g_unk00960518;
// GLOBAL: LEGOBATMAN 0x00960534
extern i32 g_unk00960534;
// GLOBAL: LEGOBATMAN 0x00960558
extern i32 LEGOCONTEXT_TECHNO;
// GLOBAL: LEGOBATMAN 0x00960bc4
extern f32 g_unk00960bc4;
// GLOBAL: LEGOBATMAN 0x00960e18
extern i32 g_unk00960e18;
// GLOBAL: LEGOBATMAN 0x00960e98
extern i32 g_unk00960e98;
// GLOBAL: LEGOBATMAN 0x009618bc
extern i16 g_unk009618bc;
// GLOBAL: LEGOBATMAN 0x009618c4
extern i16 g_unk009618c4;
// GLOBAL: LEGOBATMAN 0x0096194c
extern i16 g_unk0096194c;
// GLOBAL: LEGOBATMAN 0x00961950
extern i16 g_unk00961950;
// GLOBAL: LEGOBATMAN 0x009619b8
extern i16 g_unk009619b8;
// GLOBAL: LEGOBATMAN 0x009619c0
extern i16 g_unk009619c0;
// GLOBAL: LEGOBATMAN 0x009619c4
extern i16 g_unk009619c4;
// GLOBAL: LEGOBATMAN 0x009619c8
extern i16 g_unk009619c8;
// GLOBAL: LEGOBATMAN 0x009619cc
extern i16 g_unk009619cc;
// GLOBAL: LEGOBATMAN 0x009619d0
extern i16 g_unk009619d0;
// GLOBAL: LEGOBATMAN 0x009619d4
extern i16 g_unk009619d4;
// GLOBAL: LEGOBATMAN 0x009619d8
extern i16 g_unk009619d8;
// GLOBAL: LEGOBATMAN 0x009619dc
extern i16 g_unk009619dc;
// GLOBAL: LEGOBATMAN 0x00abe2c4
extern f32 g_unk00abe2c4;
// GLOBAL: LEGOBATMAN 0x00abe2c8
extern i32 g_unk00abe2c8;
// GLOBAL: LEGOBATMAN 0x00abe2d0
extern i32 g_unk00abe2d0;
// GLOBAL: LEGOBATMAN 0x00abe2d4
extern i32 g_unk00abe2d4;
// GLOBAL: LEGOBATMAN 0x00abe2d8
extern i32 (*g_unk00abe2d8)(GameObject_s *);
// GLOBAL: LEGOBATMAN 0x00abe2dc
extern void (*g_unk00abe2dc)(GameObject_s *);
// GLOBAL: LEGOBATMAN 0x00abe2e8
extern i32 (*g_unk00abe2e8)(GameObject_s *, i32);
// GLOBAL: LEGOBATMAN 0x00abe2ec
extern i32 (*g_unk00abe2ec)(GameObject_s *);

// from saga-pc legoapi/jumping.cpp JumpCode
static inline bool ReachesSecondJumpHeight(GameObject_s *object) {
  return g_unk00abe2d0 != 0 || object->velocity.y > 0.0f;
}

// FUNCTION: LEGOBATMAN 0x005d0dd0
void JumpCode(GameObject_s *object, i32 jump_pressed, i32 jump_held,
              u32 animation_set, i32 action_pressed, i32 action_held,
              i32 hit_effect) {
  WORLDINFO_s *world;
  i32 player_flag;
  i32 flip_kind;
  i32 force_flip;
  f32 frame;
  if (FUN_005d0ab0((char *)object)) {
    return;
  }
  if ((object->flags_1310 & 0x8000) != 0) {
    return;
  }
  force_flip = -1;
  world = WorldInfo_CurrentlyActive();
  flip_kind = 0;
  player_flag = (object->flags_1fc >> 7) & 1;
  if (player_flag != 0 || (object->flags_140c & 0x1000) != 0) {
    if (g_unk00961954 != -1 &&
        object->character_model->list[g_unk00961954] != 0) {
      flip_kind = 1;
    } else if ((animation_set & 2) != 0 && g_unk0096194c != -1 &&
               object->character_model->list[g_unk0096194c] != 0) {
      flip_kind = 2;
    }
  }
  if (object->jump_reentry_timer > 0.0f) {
    object->jump_reentry_timer -= FRAMETIME;
  }
  if (object->jump_chain_timer > 0.0f) {
    object->jump_chain_timer -= FRAMETIME;
  }

  if (object->character_context != -1 &&
      (object->character_context == g_unk00960504 ||
       object->character_context == g_unk00960508 ||
       object->character_context == g_unk0096050c ||
       object->character_context == g_unk00960510 ||
       object->character_context == g_unk00960514 ||
       object->character_context == g_unk00960518 ||
       object->character_context == g_unk00960520)) {
    if (object->f127c != 0.0f) {
      object->character_context = -1;
    }
    if (object->character_context == g_unk00960514) {
      if ((object->context_variant_flags & 0x40) == 0) {
        frame = AnimListFrame(object->character_model,
                              object->context_animation, 0);
        if (frame > 0.0f) {
          f32 *time =
              AnimPlaying(object->anim_packet, object->context_animation, 1, 0);
          if (time != 0 && *time >= frame) {
            if ((object->character_data->model_flags & 8) != 0) {
              FUN_0063a5a0((Unk0063a5a0View *)object, 1);
            } else {
              Unk005cf690((char *)object);
            }
          }
        }
      }
    } else if (object->character_context == g_unk00960520 &&
               object->context_phase == 0) {
      if ((f32)Unk_AnimState((Unk5e7900Obj *)object, &frame) == 2.0f) {
        object->context_phase = 1;
      }
    }
    if (object->character_context == g_unk00960520 &&
        object->context_phase == 1 && object->landing_followup == 1 &&
        object->ground_flags != 0) {
      goto jump_takeoff;
    }
    if (jump_pressed != 0 &&
        (g_unk00960514 == -1 || object->character_context != g_unk00960514) &&
        (g_unk00960518 == -1 || object->character_context != g_unk00960518) &&
        (g_unk00960520 == -1 || object->character_context != g_unk00960520)) {
      goto jump_takeoff;
    }
    if (((object->flags_1fc >> 7) & 1) != 0 &&
        object->pad->input_magnitude > 0.0f &&
        (object->flags_1310 & 0x4000) == 0 && object->landing_followup == 0 &&
        g_unk00960520 != -1 && object->character_context == g_unk00960520 &&
        object->context_phase == 1) {
      object->character_context = -1;
      return;
    }
    if (object->pad->input_magnitude > 0.0f &&
        (object->flags_1310 & 0x4000) == 0 &&
        (((object->flags_1fc >> 7) & 1) != 0 ||
         object->character_context != g_unk00960504 ||
         object->context_animation == -1 ||
         (object->context_animation != g_unk009618d4 &&
          object->context_animation != g_unk009618d8 &&
          object->context_animation != g_unk009619a8 &&
          object->context_animation != g_unk009619ac &&
          object->context_animation != g_unk009619b0)) &&
        (g_unk00960514 == -1 || object->character_context != g_unk00960514) &&
        (g_unk00960518 == -1 || object->character_context != g_unk00960518) &&
        (g_unk00960520 == -1 || object->character_context != g_unk00960520 ||
         ((object->character_data->config->flags_144 & 0x80000000) != 0 &&
          !(object->context_phase == 1 && object->landing_followup == 0)))) {
      object->character_context = -1;
      return;
    }
    if (object->character_context == g_unk00960520) {
      if (jump_pressed != 0) {
        object->landing_followup = 1;
      } else if (action_pressed != 0 && g_unk009619d0 != -1 &&
                 object->character_model->list[g_unk009619d0] != 0) {
        object->landing_followup = 2;
      }
    }
    object->context_timer -= FRAMETIME;
    if (object->context_timer <= 0.0f) {
      if (g_unk00abe2dc != 0) {
        g_unk00abe2dc(object);
      }
      if (object->character_context == g_unk00960520) {
        if (object->landing_followup == 2) {
          object->action_suppressed = 0;
          object->facing_angle = object->movement_facing_angle =
              object->movement_angle =
                  GamePad_InputAngle(object, (GAMEPAD_s *)object->pad);
          StartQuickShoot(object, g_unk009619d0);
          object->quick_shoot_timer = 0.1f;
          return;
        }
        if (object->landing_followup == 1 && object->ground_flags != 0) {
          goto jump_takeoff;
        }
        object->character_context = -1;
        return;
      }
      if (g_unk00960514 != -1 && object->character_context == g_unk00960514 &&
          (object->context_variant_flags & 0x40) == 0 &&
          (object->character_data->model_flags & 8) != 0) {
        FUN_0063a5a0((Unk0063a5a0View *)object, 1);
      }
      if ((object->character_context == g_unk00960514 ||
           object->character_context == g_unk00960518) &&
          action_held != 0) {
        FUN_0063a620((char *)object);
        return;
      }
      object->character_context = -1;
    } else if (object->character_context == g_unk00960518) {
      i32 count = ParticlesPerSecond(25.0f, FRAMETIME);
      nuvec_s start;
      nuvec_s end;
      FUN_005cfc30((Unk5cfc30Obj *)object, &start, &end);
      AddGameDebrisRot(*(APIDEBRISSYS_s **)((char *)world + 0x138), hit_effect,
                       (nuvec_s *)&start, ParticlesPerSecond(20.0f, FRAMETIME),
                       0, 0);
      while (count > 0) {
        const f32 t = (f32)((f64)qrand() * (f64)(1.0f / 65535.0f));
        nuvec_s position;
        position.x = (end.x - start.x) * t + start.x;
        position.y = (end.y - start.y) * t + start.y;
        position.z = (end.z - start.z) * t + start.z;
        AddGameDebrisRot(*(APIDEBRISSYS_s **)((char *)world + 0x138),
                         hit_effect, (nuvec_s *)&position, 1, 0, 0);
        --count;
      }
    }
  } else if (g_unk0096049c != -1 &&
             object->character_context == g_unk0096049c) {
    if ((object->context_variant_flags & 0x1000) != 0) {
      object->flags_1310 |= 0x40000;
    }
    if (jump_pressed != 0) {
      object->jump_press_timer = 0.25f;
    } else if (object->jump_press_timer > 0.0f) {
      object->jump_press_timer -= FRAMETIME;
    }
    if ((object->flags_130c & 0x400000) != 0 && jump_held == 0) {
      object->flags_130c &= ~0x400000;
    }
    if (object->velocity.y < 0.0f) {
      object->airborne_collision_target = 0;
    }
    if (object->action_movement_state == 5 && object->jump_variant_state == 2 &&
        object->jump_variant_timer > 0.0f) {
      object->jump_variant_timer -= FRAMETIME;
      if (object->jump_variant_timer <= 0.0f) {
        object->jump_variant_state = 3;
      }
    }
    object->context_timer += FRAMETIME;
    if (object->action_movement_state == 8 &&
        (object->context_variant_flags & 0x8000) == 0 &&
        object->character_model->list[object->context_animation] != 0 &&
        object->context_timer >= object->context_duration &&
        g_unk009619c8 != -1 &&
        object->character_model->list[g_unk009619c8] != 0) {
      object->context_variant_flags |= 0x8000;
    }
    if ((object->action_movement_state == 8 ||
         object->action_movement_state == 2 ||
         object->action_movement_state == 0) &&
        object->context_timer >= 2.0f &&
        object->position.y >= object->start_position.y &&
        object->ground_flags == 0) {
      object->character_context = -1;
      object->jump_reentry_timer = 0.0f;
      object->fall_animation_timer = 0.2f;
      return;
    }

    if ((object->action_movement_state == 5 &&
         ((object->ground_flags & 1) != 0 ||
          (player_flag == 0 && object->contact_count != 0 &&
           object->jump_variant_state == 3))) ||
        (object->action_movement_state != 5 && object->ground_flags != 0 &&
         object->context_timer >= (f64)0.1f) ||
        ((object->action_movement_state == 4 ||
          object->action_movement_state == 3) &&
         object->context_timer >= 2.5f)) {
      i32 restart_jump = 0;
      i32 no_judder = 0;
      i32 land_sfx;
      if (player_flag != 0) {
        object->flags_140c |= 0x8000;
      }
      if (jump_held != 0 && (object->flags_130c & 0x400000) == 0 &&
          object->action_movement_state != 3 &&
          object->action_movement_state != 4 &&
          object->action_movement_state != 5 &&
          object->action_movement_state != 8) {
        if ((object->action_movement_state == 1 &&
             object->pad->input_magnitude > 0.0f &&
             (object->flags_130c & 0x800000) != 0 &&
             abs(RotDiff(object->movement_facing_angle,
                         object->current_input_angle)) > 0x6aaa) ||
            (object->action_movement_state == 2 &&
             object->pad->input_magnitude > 0.0f &&
             (object->flags_130c & 0x800000) != 0 &&
             abs(RotDiff(object->movement_facing_angle,
                         object->current_input_angle)) < 0x1555)) {
          force_flip = 1;
        }
        restart_jump = 1;
      }
      land_sfx = 0;
      if (object->action_movement_state == 3) {
        if (g_unk00960514 != -1 && g_unk009619b8 != -1 &&
            object->character_model->list[g_unk009619b8] != 0) {
          if ((object->character_data->config->flags_13c & 0x800000) != 0) {
            GameCam_Judder(GameCam, 0.5f, 0, &object->collision_position);
          }
          NewRumble(object->pad->bound_pad, 0.3f, 0);
          object->character_context = (i8)g_unk00960514;
          object->context_animation = g_unk009619b8;
          object->context_timer = AnimDuration(
              object->id, object->context_animation, 0.0f, 0.0f, 1);
          object->context_variant_flags &= ~0x40;
          object->jump_reentry_timer = 0.0f;
          if (!restart_jump) {
            ResetAnimPacket(object->anim_packet, -1);
          }
          if ((object->character_data->config->flags_148 & 0x200) != 0 &&
              (object->flags_1418 & 0x400000) == 0) {
            if (object->ground_flags != 0) {
              PlayLandSfx(object, 0, 0);
            }
            land_sfx = -1;
          } else {
            land_sfx = 1;
          }
          if ((object->character_data->model_flags & 8) == 0 &&
              AnimListFrame(object->character_model, object->context_animation,
                            0) == 0.0f) {
            Unk005cf690((char *)object);
          }
          no_judder = 1;
        } else {
          if ((object->character_data->model_flags & 8) == 0) {
            FUN_0063a750((char *)object, object->targets_9a8[0], g_unk00965608,
                         g_unk00965608);
          }
          object->character_context = -1;
          object->jump_reentry_timer = 0.2f;
          if (object->action_movement_state == 5) {
            object->jump_chain_timer = g_unk00abe2c4;
          }
        }
      } else if (object->action_movement_state == 4 && g_unk00960518 != -1 &&
                 g_unk009619c0 != -1 &&
                 object->character_model->list[g_unk009619c0] != 0) {
        GameCam_Judder(GameCam, 0.5f, 0, &object->collision_position);
        NewRumble(object->pad->bound_pad, 0.75f, 0);
        object->slam_effect = (u8)hit_effect;
        if (g_unk00abe2e8 != 0) {
          object->slam_effect = (u8)g_unk00abe2e8(object, hit_effect);
        }
        object->character_context = (i8)g_unk00960518;
        object->context_animation = g_unk009619c0;
        object->context_timer =
            AnimDuration(object->id, object->context_animation, 0.0f, 0.0f, 1);
        if (object->context_timer <= 0.0f) {
          object->context_timer = 0.75f;
        }
        object->jump_reentry_timer = 0.0f;
        if (!restart_jump) {
          ResetAnimPacket(object->anim_packet, -1);
          ResetMiniAnimPacket(object->mini_anim_packet, -1);
        }
        land_sfx = 2;
        no_judder = 1;
      } else if (object->action_movement_state == 2 && g_unk00960510 != -1 &&
                 g_unk009618cc != -1 &&
                 object->character_model->list[g_unk009618cc] != 0) {
        if ((object->context_variant_flags & 0x2000) == 0) {
          object->movement_angle += 0x8000;
          object->facing_angle += 0x8000;
          object->movement_facing_angle += 0x8000;
          if (!restart_jump) {
            ResetAnimPacket(object->anim_packet, -1);
          }
        }
        object->jump_reentry_timer = 0.0f;
        if (object->pad->input_magnitude == 0.0f) {
          object->character_context = (i8)g_unk00960510;
          if ((object->context_variant_flags & 0x2000) != 0 &&
              g_unk00961950 != -1 &&
              object->character_model->list[g_unk00961950] != 0) {
            object->context_animation = g_unk00961950;
          } else {
            object->context_animation = g_unk009618cc;
          }
          object->context_timer = AnimDuration(
              object->id, object->context_animation, 0.0f, 0.0f, 1);
        } else {
          object->character_context = -1;
        }
      } else if (object->action_movement_state == 1 && g_unk0096050c != -1 &&
                 g_unk00961950 != -1 &&
                 object->character_model->list[g_unk00961950] != 0) {
        object->jump_reentry_timer = 0.0f;
        if (object->pad->input_magnitude == 0.0f) {
          object->character_context = (i8)g_unk0096050c;
          object->context_animation = g_unk00961950;
          object->context_timer = AnimDuration(
              object->id, object->context_animation, 0.0f, 0.0f, 1);
          if (!restart_jump) {
            ResetAnimPacket(object->anim_packet, -1);
          }
        } else {
          object->character_context = -1;
        }
      } else if (object->action_movement_state == 8 && g_unk00960520 != -1 &&
                 object->character_model->list[g_unk009619cc] != 0) {
        NewRumble(object->pad->bound_pad, 0.4f, 0);
        object->character_context = (i8)g_unk00960520;
        object->context_phase = 0;
        object->context_animation = g_unk009619cc;
        object->context_timer =
            AnimDuration(object->id, object->context_animation, 0.0f, 0.0f, 1);
        object->context_variant_flags &= ~0x40;
        object->jump_reentry_timer = 0.0f;
        if (!restart_jump) {
          ResetAnimPacket(object->anim_packet, -1);
        }
        land_sfx = 4;
        object->landing_followup = 0;
        if (jump_held != 0 && (object->flags_130c & 0x400000) == 0) {
          object->landing_followup = 1;
        } else if (action_held != 0 && g_unk009619d0 != -1 &&
                   object->character_model->list[g_unk009619d0] != 0) {
          object->landing_followup = 2;
        }
      } else if (object->action_movement_state == 0 &&
                 object->jump_sequence > 1 && g_unk00960508 != -1 &&
                 ((((object->context_variant_flags >> 14) & 1) == 0 &&
                   g_unk009618c0 != -1 &&
                   object->character_model->list[g_unk009618c0] != 0) ||
                  (((object->context_variant_flags >> 14) & 1) != 0 &&
                   ((g_unk009618c0 != -1 &&
                     object->character_model->list[g_unk009618c0] != 0) ||
                    (g_unk009618c4 != -1 &&
                     object->character_model->list[g_unk009618c4] != 0))))) {
        object->jump_reentry_timer = 0.0f;
        if (object->pad->input_magnitude == 0.0f) {
          if (object->fall_animation_timer >= (f64)0.2f &&
              (object->context_variant_flags & 0x80000) == 0) {
            FUN_005cfe60((char *)object, -1);
            no_judder = 1;
          } else {
            object->character_context = (i8)g_unk00960508;
            if (((object->context_variant_flags >> 14) & 1) != 0 &&
                g_unk009618c4 != -1 &&
                object->character_model->list[g_unk009618c4] != 0) {
              object->context_animation = g_unk009618c4;
            } else if (g_unk00ac757c != 0 && g_unk00ac757c((char *)object, 0) &&
                       g_unk009619e0 != -1 &&
                       object->character_model->list[g_unk009619e0] != 0) {
              object->context_animation = g_unk009619e0;
            } else {
              object->context_animation = g_unk009618c0;
            }
            object->context_timer = AnimDuration(
                object->id, object->context_animation, 0.0f, 0.0f, 1);
            if (!restart_jump) {
              ResetAnimPacket(object->anim_packet, -1);
            }
          }
        } else {
          object->character_context = -1;
        }
      } else if ((object->action_movement_state == 0 ||
                  object->action_movement_state == 6 ||
                  object->action_movement_state == 7 ||
                  object->action_movement_state == 9) &&
                 g_unk00960504 != -1 && object->land_animation != -1 &&
                 object->character_model->list[object->land_animation] != 0 &&
                 object->pad->input_magnitude == 0.0f) {
        if (object->fall_animation_timer >= (f64)0.2f &&
            (object->context_variant_flags & 0x80000) == 0) {
          FUN_005cfe60((char *)object, -1);
          no_judder = 1;
        } else {
          object->character_context = (i8)g_unk00960504;
          if (g_unk00ac757c != 0 && g_unk00ac757c((char *)object, 0) &&
              g_unk009619dc != -1 &&
              object->character_model->list[g_unk009619dc] != 0) {
            object->context_animation = g_unk009619dc;
          } else {
            object->context_animation = object->land_animation;
          }
          object->context_timer = AnimDuration(
              object->id, object->context_animation, 0.0f, 0.0f, 1);
          if (object->jump_sequence > 1) {
            object->jump_reentry_timer = 0.0f;
          } else {
            object->jump_reentry_timer = 0.2f;
          }
          if (!restart_jump) {
            ResetAnimPacket(object->anim_packet, -1);
          }
        }
      } else {
        object->character_context = -1;
        object->jump_reentry_timer = 0.2f;
        if (object->action_movement_state == 5) {
          object->jump_chain_timer = g_unk00abe2c4;
        }
      }
      PlayLandSfx(object, land_sfx, 0);
      if (!no_judder &&
          (object->character_data->config->flags_13c & 0x800000) != 0) {
        GameCam_Judder(0, 0.25f, 0, 0);
        NewRumble(object->pad->bound_pad, 0.3f, 0);
      }
      if (restart_jump) {
        UpdateLastSafePosition(object);
        goto jump_takeoff;
      }
      return;
    }
    if (((action_pressed != 0 &&
          ((object->character_data->config->flags_148 >> 9) & 1) == 0) ||
         ((object->pad->pressed & g_unk0095f730) != 0 &&
          ((object->character_data->config->flags_148 >> 9) & 1) != 0 &&
          (object->flags_1418 & 0x400000) == 0)) &&
        object->velocity.y > -1.25f && (object->flags_1418 & 0x20000) == 0 &&
        (object->context_variant_flags & 0x40000) == 0 &&
        ((((object->character_data->config->flags_148 >> 9) & 1) != 0 &&
          (object->flags_1418 & 0x400000) == 0) ||
         object->character_data->config->hover_fall_mode != 0 ||
         (object->character_data->model_flags & 8) != 0) &&
        object->action_movement_state == 0 &&
        (object->context_variant_flags & 0x8000) == 0 &&
        object->jump_sequence < 2 && g_unk009619b4 != -1 &&
        object->character_model->list[g_unk009619b4] != 0) {
      object->targets_9a8[0] = 0;
      object->targets_9a8[1] = 0;
      object->targets_9a8[2] = 0;
      if ((object->character_data->model_flags & 8) != 0) {
        FUN_005d0bf0((char *)object, 0.0f, object->bounds_half_height);
      } else {
        FUN_005d0bf0((char *)object, 0.0f,
                     object->velocity.y > 0.0f
                         ? object->character_data->config->second_jump_height
                         : 0.0f);
      }
      return;
    }
    if (g_unk00abe2d4 != 0 && (animation_set & 0x10) != 0 &&
        action_pressed != 0 && object->velocity.y > -1.25f &&
        (object->context_variant_flags & 0x48000) == 0 &&
        (object->flags_1418 & 0x20000) == 0 &&
        ((object->action_movement_state == 0 &&
          (object->jump_sequence == 2 ||
           (object->character_data->config->flags_148 & 0x40000) != 0)) ||
         object->action_movement_state == 1 ||
         object->action_movement_state == 2) &&
        g_unk009619bc != -1 &&
        object->character_model->list[g_unk009619bc] != 0) {
      if (FUN_005d02a0((char *)object, g_unk00960bdc) != 0) {
        FUN_005a0300(0, (char *)object, 0, 0);
        if (object->action_movement_state == 1 ||
            object->action_movement_state == 2) {
          ResetAnimPacket(object->anim_packet, -1);
          if (object->action_movement_state == 2 &&
              (object->context_variant_flags & 0x2000) == 0) {
            object->movement_angle += 0x8000;
            object->facing_angle += 0x8000;
            object->movement_facing_angle += 0x8000;
          }
        }
        return;
      }
    }
    if (jump_pressed != 0 && (animation_set & 8) != 0 &&
        (object->context_variant_flags & 0x40000) == 0 &&
        (object->flags_1418 & 0x20000) == 0 &&
        object->action_movement_state == 0 && object->jump_sequence < 2 &&
        object->velocity.y > -1.25f) {
      if (g_unk00960488 != -1 && object->character_context == g_unk00960488) {
        return;
      }
      if ((object->character_data->config->flags_144 & 0x2000000) != 0) {
        object->jump_variant_timer = 0.0f;
        object->character_context = -1;
        object->jump_variant_state = 1;
        FastWeaponOut(object, 1);
        return;
      }
      if ((animation_set & 0x110) == 0 &&
          (object->character_data->config->flags_13c & 0x40400000) == 0) {
        return;
      }
      if ((animation_set & 0x100) != 0) {
        FUN_005cf890((char *)object, g_unk00960bc4, 1);
        if ((object->flags_1fc & 0x80) != 0) {
          Hint_SetComplete(g_unk00960e18);
        }
      } else if ((animation_set & 0x200) != 0) {
        FUN_005cf890((char *)object,
                     object->character_data->config->jump_height, 0);
      } else if (ReachesSecondJumpHeight(object)) {
        FUN_005cf890((char *)object,
                     object->character_data->config->second_jump_height, 0);
      } else {
        object->velocity.y = 0.0f;
      }
      if (g_unk00abe2ec != 0 && g_unk00abe2ec(object) &&
          FUN_005d0350((char *)object)) {
        return;
      }
      object->jump_sequence++;
      object->context_variant_flags |= 0x4000;
      if ((animation_set & 0x110) != 0 ||
          (object->character_data->config->flags_13c & 0x400000) != 0) {
        object->action_movement_state = 0;
        if (g_unk009618bc != -1 &&
            object->character_model->list[g_unk009618bc] != 0) {
          object->context_animation = g_unk009618bc;
        } else if (g_unk00ac757c != 0 && g_unk00ac757c((char *)object, 0) &&
                   g_unk009619d8 != -1 &&
                   object->character_model->list[g_unk009619d8] != 0) {
          object->context_animation = g_unk009619d8;
        } else if (g_unk009618b8 != -1 &&
                   object->character_model->list[g_unk009618b8] != 0) {
          object->context_animation = g_unk009618b8;
        } else {
          object->context_animation = object->jump_animation;
        }
        Hint_SetComplete(g_unk00960e98);
      } else if ((object->character_data->config->flags_13c & 0x40000000) !=
                     0 &&
                 (object->flags_1418 & 0x20000) == 0) {
        object->action_movement_state = 8;
        if (g_unk009619c4 != -1 &&
            object->character_model->list[g_unk009619c4] != 0) {
          object->context_animation = g_unk009619c4;
          object->context_duration = AnimDuration(
              object->id, object->context_animation, 0.0f, 0.0f, 1);
        } else {
          object->context_duration = 0.5f;
        }
        object->context_variant_flags &= ~0x8000;
      }
      object->context_timer = 0.0f;
      object->flags_130c |= 0x400000;
      PlayJumpSfx(object, 1);
      if ((animation_set & 0x10) == 0) {
        object->context_variant_flags |= 0x1000;
      }
    }
  } else if ((animation_set & 0x80) == 0 && g_unk0096049c != -1 &&
             object->f127c == 0.0f && object->fall_acceleration_timer <= 0.0f &&
             (jump_pressed != 0 ||
              ((object->flags_140c & 0x1000) != 0 && flip_kind != 0)) &&
             (object->ground_flags != 0 ||
              object->ground_contact_grace_timer > 0.0f) &&
             ((CInfo[object->character_context].flags & 0x1000) != 0 ||
              (LEGOCONTEXT_TECHNO != -1 &&
               object->character_context == LEGOCONTEXT_TECHNO &&
               Unk5a6520_TestBits((Unk5a6520Obj *)object->big_jump_destination,
                                  8)) ||
              (((object->flags_1fc >> 7) & 1) != 0 && g_unk009604ac != -1 &&
               object->character_context == g_unk009604ac &&
               object->b9de == -1) ||
              (((object->flags_1fc >> 7) & 1) != 0 && g_unk00960534 != -1 &&
               object->character_context == g_unk00960534 &&
               Unk_00607140((Unk00607140Obj *)object, 0)) ||
              ((object->flags_1fc & 0x80) != 0 && g_unk009604a8 != -1 &&
               object->character_context == g_unk009604a8 &&
               (g_unk009618c8 == -1 ||
                object->character_model->list[g_unk009618c8] == 0))) &&
             ((animation_set & 4) == 0 ||
              (!(object->jump_chain_timer > 0.0f) &&
               (object->is_underwater == 0 ||
                object->communicate_blend == 0.0f)))) {
  jump_takeoff:
    if ((object->character_data->config->flags_144 & 0x2000) != 0) {
      return;
    }
    if (g_unk00abe2d8 != 0 && g_unk00abe2d8(object)) {
      return;
    }
    if (LEGOCONTEXT_TECHNO != -1 &&
        object->character_context == LEGOCONTEXT_TECHNO) {
      GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
      if (object->big_jump_destination != 0) {
        FUN_005a6750((char *)object->big_jump_destination, 0);
      }
    }
    FUN_00659fb0((Unk659fb0Obj *)object);
    if ((object->context_251 == 5 || object->context_251 == 4) &&
        object->vehicle != 0 && (object->vehicle->flags_14 & 0x40) != 0 &&
        object->character_context == g_unk00960498) {
      return;
    }
    if (g_unk00abe2c8 != 0 && (object->flags_1fc & 0x80) != 0) {
      Hint_SetComplete(g_unk00960e18);
    }
    if (LEGOCONTEXT_WEAPONOUT != -1 &&
        object->character_context == LEGOCONTEXT_WEAPONOUT) {
      FastWeaponOut(object, 0);
    } else if (LEGOCONTEXT_WEAPONIN != -1 &&
               object->character_context == LEGOCONTEXT_WEAPONIN) {
      FastWeaponIn(object, 0);
    }
    if (object->ground_flags != 0) {
      object->flags_1414 |= 0x80000000;
    }
    if (object->jump_reentry_timer <= 0.0f) {
      object->jump_sequence = 0;
    }
    if (flip_kind == 0 ||
        (!(object->delayed_turn_timer > 0.0f) && force_flip != 1 &&
         (object->flags_140c & 0x1000) == 0)) {
      if ((animation_set & 4) != 0) {
        object->action_movement_state = 5;
      } else {
        object->action_movement_state = 0;
      }
      if (g_unk00ac757c != 0 && g_unk00ac757c((char *)object, 0) &&
          g_unk009619d4 != -1 &&
          object->character_model->list[g_unk009619d4] != 0) {
        object->context_animation = g_unk009619d4;
      } else {
        object->context_animation = object->jump_animation;
      }
      object->jump_start_height = object->collision_min_y;
      if ((animation_set & 1) == 0) {
        object->jump_sequence = 0;
      }
      object->jump_sequence++;
      if (object->jump_sequence > 1) {
        if (g_unk00ac757c != 0 && g_unk00ac757c((char *)object, 0) &&
            g_unk009619d8 != -1 &&
            object->character_model->list[g_unk009619d8] != 0) {
          object->context_animation = g_unk009619d8;
        } else if (g_unk009618b8 != -1 &&
                   object->character_model->list[g_unk009618b8] != 0) {
          object->context_animation = g_unk009618b8;
        } else {
          object->context_animation = object->jump_animation;
        }
        object->velocity.y = object->character_data->config->second_jump_speed;
        ResetAnimPacket(object->anim_packet, object->context_animation);
        object->context_variant_flags &= ~0x4000;
        if ((animation_set & 0x100) != 0) {
          FUN_005cf890((char *)object, g_unk00960bc4, 1);
          if ((object->flags_1fc & 0x80) != 0) {
            Hint_SetComplete(g_unk00960e18);
          }
        }
      } else {
        if ((animation_set & 0x40) != 0 &&
            (object->context_animation == -1 ||
             object->character_model->list[object->context_animation] == 0)) {
          object->context_animation = g_unk009618d0;
        }
        if (object->action_movement_state != 5) {
          ResetAnimPacket(object->anim_packet, object->context_animation);
        }
        if ((object->flags_1418 & 0x20000) != 0) {
          object->velocity.y = 0.85f;
        } else {
          object->velocity.y = object->character_data->config->jump_speed;
          if ((animation_set & 0x101) == 0x100) {
            FUN_005cf890((char *)object, g_unk00960bc4, 1);
            if ((object->flags_1fc & 0x80) != 0) {
              Hint_SetComplete(g_unk00960e18);
            }
          }
        }
      }
    } else {
      if (flip_kind == 1 && FUN_005d0080((char *)object)) {
        return;
      }
      object->action_movement_state = 1;
      object->context_animation = g_unk0096194c;
      ResetAnimPacket(object->anim_packet, object->context_animation);
      object->velocity.y = object->character_data->config->second_jump_speed;
    }
    object->character_context = (i8)g_unk0096049c;
    object->context_timer = 0.0f;
    object->context_variant_flags &= ~0x11000;
    if (object->action_movement_state == 1 && g_unk0096194c != -1 &&
        object->character_model->list[g_unk0096194c] != 0) {
      object->context_animation = g_unk0096194c;
    }
    object->flags_130c |= 0x400000;
    object->ground_flags = 0;
    object->terrain_contact_mask = 0;
    object->delayed_turn_timer = 0.0f;
    object->context_variant_flags &= ~0xc0000;
    if ((animation_set & 4) != 0) {
      object->jump_variant_timer =
          object->character_data->config->jump_hold_duration;
      if ((object->flags_1fc & 0x80) == 0) {
        object->jump_variant_timer = object->jump_variant_timer * 1.5f;
      }
      object->jump_variant_state = 1;
    }
    object->airborne_input_timer = 0.0f;
    object->airborne_collision_target = 0;
    object->context_variant_flags &= ~0x8000;
    PlayJumpSfx(object, object->jump_sequence > 1);
    object->jump_press_timer = 0.0f;
    object->flags_1310 &= ~0x800000;
    if (object->ground_layer >= 0 && object->ground_layer < 0x11 &&
        (g_unk0096274c[object->ground_layer].flags & 8) != 0 &&
        object->collision_min_y < object->water_height && object->b253 != 0) {
      FUN_00439bf0((SplashObjView *)object,
                   (nuvec_s *)&object->collision_position, 1);
    } else if (object->ground_layer == 6 &&
               (object->flags_1418 & 0x10000000) != 0 &&
               (object->character_data->config->flags_13c & 0x4000000) != 0) {
      FUN_005f9090((Unk5f9090View *)object, 1);
    }
  }
}

// from saga-pc legoapi/jumping.cpp BigJumpCode
// FUNCTION: LEGOBATMAN 0x005d2c50
void FUN_005d2c50(char *obj) {
  WORLDINFO_s *world;
  f32 fraction;
  f32 height;
  f32 origin[3];
  if (g_unk009604a0 == -1 || *(i8 *)(obj + 0x9db) != g_unk009604a0)
    return;
  if (*(V3_5d0400 **)(obj + 0x9bc) != 0) {
    char *height;
    *(V3_5d0400 *)(obj + 0x958) = **(V3_5d0400 **)(obj + 0x9bc);
    height = obj + 0x95c;
    *(f32 *)height =
        *(f32 *)(obj + 0x95c) - *(f32 *)(obj + 0x1524) * *(f32 *)(obj + 0xa8);
  }
  *(f32 *)(obj + 0x1d8) = 0.0f;
  if (*(u8 *)(obj + 0x9da) != 0 && *(u8 *)(obj + 0x15c0) != 0) {
    *(i8 *)(obj + 0x9db) = -1;
    return;
  }
  if (*(u8 *)(obj + 0x9d9) == 2) {
    *(f32 *)(obj + 0x98c) += FRAMETIME;
    if (*(f32 *)(obj + 0x98c) >= *(f32 *)(obj + 0x998)) {
      *(i8 *)(obj + 0x9db) = -1;
      if (g_unk00abe2e0 != 0)
        g_unk00abe2e0(obj);
    }
  } else if (*(u8 *)(obj + 0x9d9) == 1) {
    *(f32 *)(obj + 0x98c) += FRAMETIME;
    if (*(f32 *)(obj + 0x98c) >= *(f32 *)(obj + 0x998)) {
      if (g_unk009618d0 != -1 && *(i16 *)(obj + 0x9d0) == g_unk009618d0) {
        *(i8 *)(obj + 0x9db) = -1;
      } else {
        world = WorldInfo_CurrentlyActive();
        if (g_unk009618c8 != -1 && *(i16 *)(obj + 0x9d0) == g_unk009618c8) {
          *(u16 *)(obj + 0x58) += 0x8000;
          *(u16 *)(obj + 0x5a) += 0x8000;
          *(u16 *)(obj + 0x246) += 0x8000;
          ResetAnimPacket(obj + 8, -1);
        }
        if ((*(u32 *)(obj + 0x9e4) & 0x200) && *(u8 *)(obj + 0x24d) == 0) {
          height = GameShadow(0, (nuvec_s *)(obj + 0x958), g_unk009ca98c, -1);
          if (height != 2000000.0f && *(f32 *)(obj + 0x95c) - height >= 0.1f) {
            Unk005cf920(obj);
            return;
          }
        }
        ResetAnimPacket(obj + 8, -1);
        *(u8 *)(obj + 0x9d9) = 2;
        *(i16 *)(obj + 0x9d0) = g_unk00960bd8(obj);
        *(f32 *)(obj + 0x998) = AnimDuration(
            *(i16 *)(obj + 0x15b0), *(i16 *)(obj + 0x9d0), 0.0f, 0.0f, 1);
        if (*(f32 *)(obj + 0x998) == 0.0f)
          *(f32 *)(obj + 0x998) = 1.0f;
        *(f32 *)(obj + 0x98c) = 0.0f;
        if ((*(u32 *)(obj + 0x140c) & 0x80000000) ||
            (*(u32 *)(obj + 0x1410) & 0x20000)) {
          GameCam_Judder(GameCam, -0.3f, 0, obj + 0x80);
          PlayLandSfx((GameObject_s *)obj, 3, 0);
          NewRumbleAllPlayers(0.6f, 0.0f, 0, 0);
        } else if (*(u8 *)(obj + 0x1fc) & 0x80) {
          GameCam_Judder(GameCam, -0.2f, 0, obj + 0x80);
          PlayLandSfx((GameObject_s *)obj, 3, 0);
        } else {
          PlayLandSfx((GameObject_s *)obj, 0, 0);
        }
        *(V3_5d0400 *)(obj + 0x94c) = *(V3_5d0400 *)(obj + 0x5c);
        *(f32 *)(obj + 0x68) = *(f32 *)(obj + 0x6c) = *(f32 *)(obj + 0x70) =
            0.0f;
        if (*(u32 *)(obj + 0x1410) & 0x20000) {
          FUN_005cfc30((Unk5cfc30Obj *)obj, (nuvec_s *)origin, 0);
          AddExplosion((nuvec_s *)origin, 2.0f, 0.4f, (GameObject_s *)obj,
                       *(i8 *)(obj + 0x132a), 0x19, -1);
        }
        AISysGetCharacterPathPos(*(AISYS **)((char *)world + 0x2bf8),
                                 (APIOBJECT *)obj, (AIPACKET *)(obj + 0x290),
                                 0xff, 1);
      }
    } else {
      fraction = *(f32 *)(obj + 0x98c) / *(f32 *)(obj + 0x998);
      *(f32 *)(obj + 0x5c) =
          *(f32 *)(obj + 0x94c) +
          (*(f32 *)(obj + 0x958) - *(f32 *)(obj + 0x94c)) * fraction;
      *(f32 *)(obj + 0x60) =
          *(f32 *)(obj + 0x950) +
          (*(f32 *)(obj + 0x95c) - *(f32 *)(obj + 0x950)) * fraction;
      *(f32 *)(obj + 0x64) =
          *(f32 *)(obj + 0x954) +
          (*(f32 *)(obj + 0x960) - *(f32 *)(obj + 0x954)) * fraction;
      *(f32 *)(obj + 0x60) +=
          NuSinApprox((i32)(fraction * 32768.0)) *
          *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xd4) * 2.0f *
          *(f32 *)(obj + 0x1434);
      NuVecSub((V3_5d0400 *)(obj + 0x68), (V3_5d0400 *)(obj + 0x5c),
               (V3_5d0400 *)(obj + 0x8c));
      NuVecScale((nuvec_s *)(obj + 0x68), (nuvec_s *)(obj + 0x68),
                 1.0f / FRAMETIME);
    }
  }
  if (*(i8 *)(obj + 0x9db) != -1)
    *(u32 *)(obj + 0x480) |= 0x2000000;
}
