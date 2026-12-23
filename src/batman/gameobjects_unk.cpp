// batman/gameobjects_unk.cpp: placed by tools/new.py; file name unproven.

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include <stddef.h>
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004a3530
static f32 NuVecMagInline(f32 *v);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004a33f0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004a34b0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004a34d0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x004a3500
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);

struct __declspec(align(16)) NUVEC4 {
  f32 x, y, z, w;

  NUVEC4() {}
  NUVEC4(const nuvec_s &v);
  f32 Length() const;
  nuvec_s operator-(const NUVEC4 &o) const;
};

// FUNCTION: LEGOBATMAN 0x004a3570
NUVEC4::NUVEC4(const nuvec_s &v) {
  f32 vy = v.y;
  f32 vz = v.z;
  x = v.x;
  y = vy;
  z = vz;
  w = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x004a35b0
f32 NUVEC4::Length() const { return NuFsqrt(x * x + y * y + z * z); }

// FUNCTION: LEGOBATMAN 0x004a35f0
nuvec_s NUVEC4::operator-(const NUVEC4 &o) const {
  NUVEC4 a;
  nuvec_s out;
  out.x = x - o.x;
  out.y = y - o.y;
  out.z = z - o.z;
  a.x = out.x;
  return out;
}

#if 0
#include "../gameapi/gameobject_unk.h"

struct GAMECHARACTERDATA_s {
    MAKELAYERLISTFN make_layer_list; // 0x00
    GAMECHARACTERLAYER_s *layers;    // 0x04
    union {
        u32 field_0x08;
        i8 *layer_lookup;
    };
    f32 field_0x0c;
    f32 field_0x10;
    union {
        f32 field_0x14;
        f32 tiptoe_speed;
    };
    union {
        f32 field_0x18;
        f32 walk_speed;
    };
    union {
        f32 movement_speed;
        f32 run_speed; // 0x1c, ordinary directional top speed
    };
    union {
        f32 field_0x20;
        f32 backwards_speed_multiplier;
    };
    union {
        f32 field_0x24;
        f32 gravity;
    };
    f32 field_0x28;
    union {
        f32 field_0x2c;
        f32 jump_speed;
    };
    union {
        f32 field_0x30;
        f32 jump_duration;
    };
    union {
        f32 field_0x34;
        f32 jump_height;
    };
    union {
        f32 field_0x38;
        f32 second_jump_speed;
    };
    union {
        f32 field_0x3c;
        f32 second_jump_duration;
    };
    union {
        f32 field_0x40;
        f32 second_jump_height;
    };
    union {
        f32 field_0x44;
        f32 velocity_seek_rate;
    };
    f32 field_0x48;
    f32 field_0x4c;
    f32 field_0x50;
    f32 field_0x54;
    f32 field_0x58;
    f32 field_0x5c;
    f32 field_0x60;
    f32 viewdistance;  // 0x64
    f32 heardistance;  // 0x68
    f32 maxviewheight; // 0x6c
    f32 minviewheight; // 0x70
    union {
        f32 field_0x74;
        f32 turn_rate;
    };
    f32 field_0x78;
    f32 field_0x7c;
    f32 field_0x80;
    f32 field_0x84;
    f32 field_0x88;
    f32 field_0x8c;
    u32 flags_090;
    union {
        u32 field_0x94;
        u8 flags_094[4];
    };
    union {
        u32 field_0x98;
        u8 flags_098[4];
    };
    u32 layer_mask_special; // 0x9c
    u32 layer_mask;         // 0xa0, high-detail hierarchy render-part visibility mask
    u32 layer_mask_medium;  // 0xa4
    u32 layer_mask_low;     // 0xa8
    u32 layer_mask_dead;    // 0xac
    u32 ride_layers_off;    // 0xb0
    f32 field_0xb4;
    f32 field_0xb8;
    union {
        f32 field_0xbc;
        f32 ai_update_distance_0;
    };
    union {
        f32 field_0xc0;
        f32 ai_update_distance_1;
    };
    union {
        u32 field_0xc4;
        f32 ai_update_distance_2;
    };
    union {
        u32 field_0xc8;
        f32 ai_update_distance_3;
    };
    union {
        u32 field_0xcc;
        struct {
            u8 ai_update_interval_0;
            u8 ai_update_interval_1;
            u8 ai_update_interval_2;
            u8 ai_update_interval_3;
        };
    };
    union {
        struct {
            u32 field_0xd0;
            u32 field_0xd4;
            u32 field_0xd8;
        };
        i16 sfx_misc[6];
    };
    union {
        u32 field_0xdc;
        struct {
            i16 sfx_die;
            i16 sfx_hurt;
        };
    };
    union {
        u32 field_0xe0;
        struct {
            i16 sfx_grunt;
            i16 sfx_engine;
        };
    };
    union {
        u32 field_0xe4;
        struct {
            i16 sfx_shoot;
            i16 sfx_footstep;
        };
    };
    union {
        u32 field_0xe8;
        struct {
            i16 sfx_chatter;
            i16 sfx_sabre;
        };
    };
    union {
        u32 field_0xec;
        struct {
            i16 weapon_model;
            union {
                i16 field_0xee;
                u16 score;
            };
        };
    };
    union {
        u32 field_0xf0;
        struct {
            u16 shadow_locators;
            u16 thrust_locators;
        };
    };
    u8 hitpoints; // 0xf4
    u8 field_0xf5;
    u8 field_0xf6;
    u8 field_0xf7;
    union {
        u32 field_0xf8;
        i8 weapon_joints[4];
    };
    union {
        u32 field_0xfc;
        i8 weapon_shoot_joints[4];
    };
    union {
        struct {
            u32 field_0x100;
            u32 field_0x104;
        };
        i8 streak_joints[4][2];
    };
    union {
        u32 field_0x108;
        struct {
            i8 hand_locators[2];
            i8 grapple_locators[2];
        };
    };
    union {
        u32 field_0x10c;
        struct {
            i8 rocket_locator;
            i8 shield_locator;
            i8 head_locator;
            i8 collision_locator;
        };
    };
    union {
        u32 field_0x110;
        struct {
            i8 thingy_locator;
            i8 helmet_locator;
            i8 throw_locator;
            i8 ride_locator;
        };
    };
    union {
        u16 field_0x114;
        struct {
            i8 poo_locator;
            i8 hair_layer;
        };
    };
    union {
        u8 field275_0x116;
        u8 uses_weapon_action;
    };
    u8 field_0x117;
    union {
        u32 field_0x118;
        struct {
            i8 head_joint;
            i8 cloak_joint;
            i8 cloak_joint_2;
            i8 place_locator;
        };
    };
    union {
        u16 field_0x11c;
        struct {
            i8 cape_layer;
            i8 extra_character_locator;
        };
    };
    u8 field_0x11e;
    u8 layer_count; // 0x11f
};
typedef struct GAMECHARACTERDATA_s GAMECHARACTERDATA;

struct ANIMPACKET_s {
    union {
        f32 current_time;
        f32 field_0x00;
    };
    union {
        f32 previous_time;
        f32 field_0x04;
    };
    f32 blend_elapsed;  // 0x08
    f32 blend_duration; // 0x0c
    union {
        f32 blend_source_time;
        f32 time;
    };
    union {
        f32 blend_target_time;
        f32 time2;
    };
    u8 pad_0x18[0x20 - 0x18];
    union {
        f32 field_0x20;
        f32 time_secondary;
    }; // 0x20
    u8 pad_0x24[0x30 - 0x24];
    union {
        u8 flags;
        u8 field_0x30;
    };
    u8 blending;           // 0x31
    i16 blend_animation_a; // 0x32
    i16 blend_animation_b; // 0x34
    i16 animation_index;   // 0x36
    union {
        i16 previous_animation;
        i16 field_0x38;
    };
    union {
        i16 requested_animation;
        i16 field_0x3a;
    };
    u8 blend_source_reversed; // 0x3c
    u8 blend_target_reversed; // 0x3d
    u8 current_reversed;      // 0x3e
    u8 pad_0x3f[0x42 - 0x3f];
    union {
        i16 overlay_animation; // -1 when no overlay is active
        u16 frame;
    }; // 0x42
    f32 field_0x44; // 0x44
};

i32 CurrentAnim(ANIMPACKET_s *packet);

i16 id_BUGGY, id_GYROCOPTER, id_BANTHA, id_BOMARRMONK, id_DEWBACK;

i16 id_ATAT, id_SPEEDERBIKE;

i16 id_HEAVYREPEATINGCANNON, id_BIGGUN, id_TROOPERCANNON, id_STAP2, id_CLONEWALKER;

#endif

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_gameobjects_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_gameobjects_unk(f32 *v, f32 a, i32 i) {
  v[48] = NuVecMagInline(v);
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_004a3500(f32 *v) { NuVecSubInline(v, v + 4, v + 8); }

struct Vec3_004a3fc0 {
  f32 x, y, z;
};

struct Inner_004a3fc0 {
  char pad0[0x21a];
  char slot;
};

struct Mid_004a3fc0 {
  char pad0[0x24];
  Inner_004a3fc0 *inner;
};

struct Tab_004a3fc0 {
  char pad0[0x14];
  i32 present[1];
};

struct Obj_004a3fc0 {
  char pad0[0x50];
  Tab_004a3fc0 *tab;
  Mid_004a3fc0 *mid;
  char pad1[4];
  f32 f5c;
  char pad2[4];
  f32 f64;
  char pad3[0x194 - 0x68];
  f32 f194;
  char pad4[0xbc8 - 0x198];
  struct {
    Vec3_004a3fc0 v;
    char pad[0x40 - 12];
  } slots[1];
};

extern struct GameObject_s *g_unk00ab3960[8];
extern "C" i32 FUN_00401c12(char *a, char *b, i32 c, i32 d, i32 e);
void SetPlayerControl(struct GameObject_s *object, i32 on);

unsigned __int64 PlayerItems_GetAllCarriedItemFlags(struct GameObject_s *obj);

// FUNCTION: LEGOBATMAN 0x004a3630
static void TakeOver_SetAction(char *rider, char *vehicle) {
  char *data = *(char **)(*(char **)(vehicle + 0x54) + 0x24);
  i32 action = *(i16 *)(data + 0x1d6);
  if (action == -1) {
    if (!(*(u32 *)(data + 0x148) & 0x2000000)) {
      goto none;
    }
    if (PlayerItems_GetAllCarriedItemFlags((struct GameObject_s *)rider) &
        0x40) {
      action =
          *(f32 *)(*(char **)(vehicle + 0x112c) + 0x28) > 0.0f ? 0x112 : 0x116;
    } else {
      action = 0x115;
    }
  }
  if ((*(void ***)(*(char **)(rider + 0x50) + 0xc))[action] != 0) {
    *(i16 *)(rider + 0x9d0) = (i16)action;
    return;
  }
none:
  *(i16 *)(rider + 0x9d0) = 0x6c;
}

struct CharGame4a36c0 {
  u8 pad0[0xbc];
  f32 hover_height; // 0xbc
  f32 jump_speed;   // 0xc0
  u8 padc4[0x226 - 0xc4];
  u8 hitpoints; // 0x226
};
struct CharData4a36c0 {
  u8 pad0[4];
  u8 model_flags; // 0x04
  u8 pad5[0x24 - 5];
  CharGame4a36c0 *game; // 0x24
};
struct __declspec(align(8)) TagScript4a36c0 {
  i32 pad0[0xb4 / 4];
  u8 creature_set; // 0xb4
  i32 padb8[(0xcc - 0xb8) / 4];
};
struct Obj4a36c0 {
  u8 pad0[0x54];
  CharData4a36c0 *data; // 0x54
  u8 pad58[0x5c - 0x58];
  nuvec_s position; // 0x5c
  nuvec_s velocity; // 0x68
  u8 pad74[0x1f8 - 0x74];
  u32 flags1f8; // 0x1f8
  u32 flags1fc_low : 7;
  u32 player_controlled : 1; // 0x1fc bit 7
  u32 ai_controlled : 1;     // 0x1fc bit 8
  u32 flags1fc_high : 23;
  u8 pad200[0x24c - 0x200];
  i8 player_index; // 0x24c
  u8 pad24d[0x290 - 0x24d];
  u8 script[0xcc]; // 0x290
  u8 pad35c[0x94c - 0x35c];
  nuvec_s external_force; // 0x94c
  u8 pad958[0x9db - 0x958];
  i8 context; // 0x9db
  u8 pad9dc[0x9e8 - 0x9dc];
  f32 tag_cooldown; // 0x9e8
  u8 pad9ec[0xb58 - 0x9ec];
  u8 force_glow[0xb88 - 0xb58]; // 0xb58
  void *coin_packet;            // 0xb88
  void *los_info;               // 0xb8c
  u8 padb90[0xb94 - 0xb90];
  void *pb94; // 0xb94
  u8 padb98[0x112c - 0xb98];
  void **pad; // 0x112c
  u8 pad1130[0x1158 - 0x1130];
  Obj4a36c0 *rider;          // 0x1158
  Obj4a36c0 *takeover_owner; // 0x115c
  u8 pad1160[0x120c - 0x1160];
  f32 hud_icon_timer; // 0x120c
  u8 pad1210[0x1234 - 0x1210];
  f32 toggle_hold_time; // 0x1234
  f32 keep_time;        // 0x1238
  u8 pad123c[0x125c - 0x123c];
  f32 takeover_timer; // 0x125c
  u8 pad1260[0x1278 - 0x1260];
  f32 powerup_time; // 0x1278
  u8 pad127c[0x1322 - 0x127c];
  i8 saved_hitpoints; // 0x1322
  u8 pad1323[0x13bc - 0x1323];
  i32 takeover_target; // 0x13bc
  void *tag_callback;  // 0x13c0
  u8 pad13c4[0x13fc - 0x13c4];
  f32 tag_reset_timer;     // 0x13fc
  f32 pause_context_state; // 0x1400
  u8 pad1404[0x140c - 0x1404];
  u32 flags140c; // 0x140c
  u32 flags1410; // 0x1410
  u8 pad1414[0x1534 - 0x1414];
  f32 spawn_protection; // 0x1534
  u8 pad1538[0x15c6 - 0x1538];
  u8 max_hitpoints; // 0x15c6
  i8 hitpoints;     // 0x15c7
};

struct AILOCATOR_s;
struct AISYS_s;
struct WORLDINFO_s;
struct Unk006be0e0Proc;
struct Ai446990Sys;
struct Unk486120View;
struct Obj0040f450;
struct Unk0062bf20;
void Unk0062bf20_Init(Unk0062bf20 *p);
void FUN_00486120(Unk486120View *p);
void FUN_0040f450(Obj0040f450 *o);
void FUN_0041e4f0(char *obj);
void FUN_0040222f(char *obj, i32 a);
void ReleaseBuildIt(struct GameObject_s *player, i32 blend);
void FUN_00659fb0(char *obj);
void Player_ResetContexts(struct GameObject_s *object);
void SetWeaponIn(struct GameObject_s *object);
void GameCam_Blend(void *camera, f32 duration, f32 curve, i32 mode);
void NewBuzzFrames(void *pad, i32 frames, i32);
i32 GetMaxHitPoints(struct GameObject_s *obj);
i32 AIScriptSetBaseScriptStateByName(Unk006be0e0Proc *processor, char *name);
void FUN_006b9ae0(Ai446990Sys *system, void *a, void *b, void *processor,
                  f32 frametime);
struct World4a36c0 {
  u8 pad0[0x2bf8];
  Ai446990Sys *ai_sys; // 0x2bf8
};
extern WORLDINFO_s *g_unk00960894;
extern void *g_unk0095f624;
extern i32 g_unk00acb78c;
extern f32 TOGGLEHOLDTIME;
extern struct GameObject_s *g_unk009c9f58;
extern struct GameObject_s *g_unk009c9f5c;
extern f32 g_unk009c9f60;
extern i32 g_unk009c9f64;
extern f32 g_unk0096548c;
extern f32 g_unk00965494;
extern f32 g_unk008510a4;
extern f32 g_unk00a95fe0;
extern void (*g_unk00ab08a0)(struct GameObject_s *obj);

static inline void Tag_SwapFlags(u32 *a, u32 *b, u32 mask) {
  u32 saved = *a & mask;
  *a &= ~mask;
  *a |= *b & mask;
  *b = (*b & ~mask) | (saved & mask);
}

// FUNCTION: LEGOBATMAN 0x004a36c0
i32 TagCode(GameObject_s *source_in, GameObject_s *destination_in, i32 takeover,
            i32 blend_camera, i32 unused) {
  Obj4a36c0 *source = (Obj4a36c0 *)source_in;
  Obj4a36c0 *destination = (Obj4a36c0 *)destination_in;
  void **source_pad;
  void **destination_pad;
  f32 source_keep_time;
  i32 source_hp;
  i32 destination_hp;
  u32 source_player;
  u32 destination_player;
  TagScript4a36c0 source_script;
  TagScript4a36c0 destination_script;
  u32 source_ai;
  u32 destination_ai;
  i32 player_index;
  f32 timer;
  u32 mask;
  void *callback;
  if (g_unk00acb78c == 0) {
    source_pad = source->pad;
    destination_pad = destination->pad;
    source_keep_time = source->keep_time;
    source_hp = source->hitpoints;
    destination_hp = destination->hitpoints;
    source_player = source->player_controlled;
    destination_player = destination->player_controlled;
    source_ai = 0;
    destination_ai = 0;
    if (takeover != 0) {
      memcpy(&source_script, source->script, 0xcc);
      memcpy(&destination_script, destination->script, 0xcc);
      source_ai = source->ai_controlled;
      destination_ai = destination->ai_controlled;
    } else {
      Obj4a36c0 *source_rider = source->rider;
      if (source_rider != 0 && source->context != 0x3b) {
        source_hp = source_rider->hitpoints;
      }
      Obj4a36c0 *destination_rider = destination->rider;
      if (destination_rider != 0 && destination->context != 0x3b) {
        destination_hp = destination_rider->hitpoints;
      }
    }
    Unk0062bf20_Init((Unk0062bf20 *)source->force_glow);
    Unk0062bf20_Init((Unk0062bf20 *)destination->force_glow);
    destination->pad = source_pad;
    source->pad = destination_pad;
    source->keep_time = destination->keep_time;
    destination->keep_time = source_keep_time;
    void *coins = source->coin_packet;
    source->coin_packet = destination->coin_packet;
    destination->coin_packet = coins;
    player_index = source->player_index;
    source->player_index = destination->player_index;
    destination->player_index = player_index;
    timer = source->powerup_time;
    source->powerup_time = destination->powerup_time;
    destination->powerup_time = timer;
    void *los = source->los_info;
    source->los_info = destination->los_info;
    destination->los_info = los;
    FUN_00486120((Unk486120View *)source);
    FUN_00486120((Unk486120View *)destination);
    void *link = source->pb94;
    source->pb94 = destination->pb94;
    destination->pb94 = link;
    FUN_0040f450((Obj0040f450 *)source);
    FUN_0040f450((Obj0040f450 *)destination);
    mask = takeover != 0 ? 0x146fd : 0x46f8;
    Tag_SwapFlags((u32 *)&source->flags1f8, (u32 *)&destination->flags1f8,
                  mask);
    callback = source->tag_callback;
    source->tag_callback = destination->tag_callback;
    destination->tag_callback = callback;
    timer = source->spawn_protection;
    source->spawn_protection = destination->spawn_protection;
    destination->spawn_protection = timer;
    SetPlayerControl((GameObject_s *)source, destination_player);
    SetPlayerControl((GameObject_s *)destination, source_player);
    FUN_0041e4f0((char *)source);
    if (takeover != 0) {
      if (source->player_index != -1) {
        g_unk00ab3960[source->player_index] = (GameObject_s *)source;
      }
      if (destination->player_index != -1) {
        g_unk00ab3960[destination->player_index] = (GameObject_s *)destination;
      }
    } else {
      source->hud_icon_timer = 0.0f;
      source->toggle_hold_time = TOGGLEHOLDTIME;
      source->flags1410 = (source->flags1410 & ~0x1800000u) | 0x800;
      source->tag_reset_timer = 0.0f;
      source->pause_context_state = 0.0f;
      destination->hud_icon_timer = 2.0f;
      destination->toggle_hold_time = TOGGLEHOLDTIME;
      destination->flags1410 |= 0x800;
      NewBuzzFrames(*destination->pad, 2, 0);
      if (source->player_index != -1) {
        g_unk00ab3960[source->player_index] = (GameObject_s *)source;
        if (source->rider == 0) {
          source->max_hitpoints = GetMaxHitPoints((GameObject_s *)source);
        } else {
          source->max_hitpoints = source->data->game->hitpoints;
        }
      } else {
        source->max_hitpoints = source->data->game->hitpoints;
      }
      if (destination->player_index != -1) {
        g_unk00ab3960[destination->player_index] = (GameObject_s *)destination;
        if (destination->rider == 0) {
          destination->max_hitpoints = GetMaxHitPoints((GameObject_s *)source);
        } else {
          destination->max_hitpoints = destination->data->game->hitpoints;
        }
      } else {
        destination->max_hitpoints = destination->data->game->hitpoints;
      }
      destination->hitpoints = source_hp;
      if (destination->hitpoints > destination->max_hitpoints) {
        destination->hitpoints = destination->max_hitpoints;
      }
      if (destination->hitpoints == 0 && destination->max_hitpoints > 0) {
        destination->hitpoints = 1;
      }
      if (source->player_controlled) {
        source->hitpoints = destination_hp;
      } else if (source->data->model_flags & 0x20) {
        source->hitpoints = source->saved_hitpoints;
      } else {
        source->hitpoints = source->max_hitpoints;
      }
    }
    destination->flags1410 &= ~0x1800000u;
    destination->tag_reset_timer = 0.0f;
    destination->pause_context_state = 0.0f;
    destination->tag_cooldown = g_unk0096548c;
    if ((source_in == g_unk009c9f58 && destination_in != g_unk009c9f5c) ||
        (destination_in == g_unk009c9f58 && source_in != g_unk009c9f5c)) {
      g_unk009c9f58 = 0;
      g_unk009c9f60 = 0.0f;
      g_unk009c9f5c = 0;
      g_unk009c9f64 = 0;
    }
    if (takeover != 0) {
      void *script = destination->script;
      if (AIScriptSetBaseScriptStateByName((Unk006be0e0Proc *)script,
                                           "JustBeenTakenOver") != 0) {
        FUN_006b9ae0(((World4a36c0 *)g_unk00960894)->ai_sys, destination,
                     script, script, g_unk00a95fe0);
      }
      memcpy(source->script, &destination_script, 0xcc);
      memcpy(destination->script, &source_script, 0xcc);
      ((TagScript4a36c0 *)source->script)->creature_set =
          source_script.creature_set;
      ((TagScript4a36c0 *)destination->script)->creature_set =
          destination_script.creature_set;
      FUN_0041e4f0((char *)source);
      source->ai_controlled = destination_ai;
      destination->ai_controlled = source_ai;
      FUN_0040222f((char *)source, 0);
      ReleaseBuildIt((GameObject_s *)source, 0);
      FUN_00659fb0((char *)source);
      Player_ResetContexts((GameObject_s *)source);
      if ((source->flags140c & 0x100) == 0) {
        SetWeaponIn((GameObject_s *)source);
      }
      source->rider = destination;
      destination->rider = source;
      source->takeover_target = 0;
      destination->takeover_target = 0;
      source->takeover_owner = destination;
      source->context = 0x3b;
      TakeOver_SetAction((char *)source, (char *)source->rider);
      source->takeover_timer = g_unk00965494;
      source->external_force = source->position;
      if (g_unk00ab08a0 != 0) {
        g_unk00ab08a0((GameObject_s *)source);
      }
      if (blend_camera != 0) {
        GameCam_Blend(g_unk0095f624, g_unk008510a4, 0.0f, 1);
      }
      if (destination->data->game->hover_height > 0.0f) {
        destination->velocity.y -= (f64)source->data->game->jump_speed * 0.5;
      }
    }
    return 1;
  }
  return 0;
}

#define UNK4A3E80_OK(o, a)                                                     \
  ((o) && (*(u32 *)((o) + 0x1fc) & 1) && (*(u32 *)((o) + 0x1fc) & 0x1000) &&   \
   (o) != (a) && *(u8 *)((o) + 0x257) == 0 &&                                  \
   ((*(u32 *)((o) + 0x1fc) & 0x80) == 0) && !(*(u8 *)((o) + 0x9ed) & 2))

// FUNCTION: LEGOBATMAN 0x004a3e80
i32 FUN_004a3e80(char *a, char *b, i32 c) {
  i32 index;
  i32 found;
  char *candidate;
  u32 source_active;
  u32 target_active;
  i32 result;
  found = 0;
  if (UNK4A3E80_OK(b, a)) {
    found = 1;
  } else {
    for (index = 0; index < 8; ++index) {
      candidate = (char *)g_unk00ab3960[index];
      if (UNK4A3E80_OK(candidate, a)) {
        b = candidate;
        found = 1;
        break;
      }
    }
  }
  if (found != 0) {
    source_active = (*(u32 *)(a + 0x1fc) >> 7) & 1;
    target_active = (*(u32 *)(b + 0x1fc) >> 7) & 1;
    result = FUN_00401c12(a, b, 0, 0, c);
    if (result == 2) {
      *(f32 *)(a + 0x9e8) = g_unk00851400;
      *(char **)(a + 0x9f0) = b;
      *(u8 *)(a + 0x9ed) = (*(u8 *)(a + 0x9ed) & ~8) | 4;
      return 0;
    }
    if (result != 0) {
      SetPlayerControl((struct GameObject_s *)b, source_active);
      SetPlayerControl((struct GameObject_s *)a, target_active);
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004a3fc0
void Obj_GetSlotPos_004a3fc0(Obj_004a3fc0 *o, Vec3_004a3fc0 *out) {
  i32 s = o->mid->inner->slot;
  if (s != -1 && o->tab->present[s] != 0) {
    *out = o->slots[s].v;
  } else {
    out->x = o->f5c;
    out->y = o->f194;
    out->z = o->f64;
  }
}

struct Obj_004a4040 {
  char pad0[0x58];
  i16 s58;
  i16 s5a;
  Vec3_004a3fc0 v5c;
  char pad1[0xb8 - 0x68];
  char mtx[0x244 - 0xb8];
  i16 s244;
  i16 s246;
  i16 s248;
  char pad2[0x1158 - 0x24a];
  Obj_004a3fc0 *p1158;
};
struct Obj_004a4040Src {
  char pad0[0x58];
  i16 s58;
};
extern "C" void NuMtxSetTranslation(void *m, void *v);
extern "C" void NuMtxPreRotateY(void *m, i32 a);
void GameObjectOrigin(void *);

// FUNCTION: LEGOBATMAN 0x004a4040
static void FUN_004a4040(Vec3_004a3fc0 *v, Obj_004a4040 *o) {
  if (o->p1158 != 0) {
    if (v != 0) {
      o->v5c = *v;
    } else {
      Obj_GetSlotPos_004a3fc0(o->p1158, &o->v5c);
    }
    o->s244 = 0;
    o->s248 = 0;
    o->s246 = ((Obj_004a4040Src *)o->p1158)->s58;
    o->s58 = ((Obj_004a4040Src *)o->p1158)->s58;
    o->s5a = ((Obj_004a4040Src *)o->p1158)->s58;
    NuMtxSetTranslation(o->mtx, &o->v5c);
    NuMtxPreRotateY(o->mtx, (u16)o->s246);
  }
  GameObjectOrigin(o);
}

// Keeps FUN_004a4040 alive and static until its callers (0x4a40f0, 0x4a4b70)
// are in this file.
void Unk_InlineUser_004a4040(Obj_004a4040 *o, Obj_004a4040 *p) {
  FUN_004a4040(0, o);
  FUN_004a4040(0, p);
}

extern struct GameObject_s *g_unk00ab3960[8];

struct Script004a40f0 {
  u8 pad0[0xb4];
  u8 creature_set; // 0xb4
  u8 padb5[0xcc - 0xb5];
};
struct Obj004a40f0;
struct CharData004a40f0 {
  u8 pad0[0x24];
  struct {
    u8 pad0[0xbc];
    f32 fbc;
  } *game; // 0x24
};
struct Obj004a40f0 {
  u8 pad0[0x54];
  CharData004a40f0 *data; // 0x54
  u8 pad58[0x5c - 0x58];
  nuvec_s pos;      // 0x5c
  nuvec_s velocity; // 0x68
  u8 pad74[0x1f8 - 0x74];
  u32 flags1f8;           // 0x1f8
  u32 flags1fc_low : 8;   // 0x1fc
  u32 script_enabled : 1; // 0x1fd bit 0
  u32 flags1fc_high : 23;
  u8 pad200[0x24c - 0x200];
  i8 f24c; // 0x24c
  u8 pad24d[0x290 - 0x24d];
  Script004a40f0 ai; // 0x290
  u8 pad35c[0x3f6 - 0x35c];
  u16 f3f6; // 0x3f6
  u8 pad3f8[0x9db - 0x3f8];
  i8 context; // 0x9db
  u8 pad9dc[0x1158 - 0x9dc];
  Obj004a40f0 *takeover; // 0x1158
  u8 pad115c[0x1310 - 0x115c];
  u32 flags1310; // 0x1310
  u8 pad1314[0x1414 - 0x1314];
  u8 f1414; // 0x1414
  u8 pad1415[0x1418 - 0x1415];
  u32 flags1418; // 0x1418
  u8 pad141c[0x15ae - 0x141c];
  i8 f15ae; // 0x15ae
  u8 pad15af;
  u16 id; // 0x15b0
  u8 pad15b2[0x15c7 - 0x15b2];
  u8 f15c7; // 0x15c7
  u8 pad15c8[0x1608 - 0x15c8];
  nuvec_s saved_pos; // 0x1608
};
struct Area004a40f0 {
  u8 pad0[0x7c];
  u8 flags; // 0x7c
};
struct AISYS_s;
struct World004a40f0 {
  u8 pad0[0x130];
  Area004a40f0 *area; // 0x130
  u8 pad134[0x2bf8 - 0x134];
  AISYS_s *ai_sys; // 0x2bf8
};
struct Locator004a40f0 {
  u8 pad0[0x10];
  nuvec_s pos; // 0x10
};
struct AILOCATOR_s;
struct WORLDINFO_s;
struct Unk006be0e0Proc;
struct Ai446990Sys;
i32 TagCode(GameObject_s *rider, GameObject_s *object, i32 a, i32 b, i32 c);
void FUN_0041e4f0(char *obj);
void FUN_004b62e0(GameObject_s *obj);
void FUN_00638420(char *obj, char *target);
i32 AIScriptSetBaseScriptStateByName(Unk006be0e0Proc *processor, char *name);
void FUN_006b9ae0(struct AISYS *system_, struct APIOBJECT *object,
                  struct AIPACKET *packet_, struct AISCRIPTPROCESS_s *processor,
                  f32 elapsed);
AILOCATOR_s *AIPathFindLocator(AISYS_s *sys, char *name);
void GameCam_Blend(struct GAMECAMERA_s *camera, f32 duration, f32 curve,
                   i32 mode);
extern WORLDINFO_s *g_unk00960894;
extern void *g_unk0095f624;
extern i32 g_unk009c9f68;
extern u16 g_unk009364dc;
extern f32 g_unk0096549c;
extern f32 g_unk008510a4;
extern f32 g_unk00851124;
extern f32 g_unk00a95fe0;
extern const nuvec_s g_unk0093f990;

// STUB: LEGOBATMAN 0x004a40f0
void ReleaseTakeOver(GameObject_s *obj, i32 a) {
  Obj004a40f0 *self = (Obj004a40f0 *)obj;
  i32 special = 0;
  if (g_unk009c9f68 != 0) {
    return;
  }
  Obj004a40f0 *other = self->takeover;
  if (other == NULL) {
    return;
  }
  Obj004a40f0 *rider;
  Obj004a40f0 *object;
  if (self->context == 0x6a) {
    object = other;
    self->flags1f8 = (self->flags1f8 & ~4) | self->f15ae;
    object->flags1f8 = (object->flags1f8 & 0xfffefffb) | object->f15ae;
    rider = self;
    special = 1;
    object->f15c7 = 1;
  } else if ((self->flags1418 & 0x800) != 0) {
    other->flags1f8 = (other->flags1f8 & ~4) | other->f15ae;
    rider = other;
    self->flags1f8 = (self->flags1f8 & 0xfffefffb) | self->f15ae;
    object = self;
    self->f15c7 = 1;
    special = 1;
  } else if (self->context == 0x3b) {
    rider = self;
    object = other;
  } else {
    object = self;
    rider = other;
  }
  Script004a40f0 rider_script = rider->ai;
  Script004a40f0 object_script = object->ai;
  i32 rider_flag = rider->script_enabled;
  i32 object_flag = object->script_enabled;
  if ((rider->f1414 & 0x10) != 0 ||
      TagCode((GameObject_s *)rider, (GameObject_s *)object, 1, 0, 0) != 0) {
    u8 object_set = object_script.creature_set;
    rider->ai = object_script;
    object->ai = rider_script;
    rider->ai.creature_set = rider_script.creature_set;
    object->ai.creature_set = object_set;
    FUN_0041e4f0((char *)object);
    rider->script_enabled = object_flag;
    object->script_enabled = rider_flag;
    rider->takeover = NULL;
    rider->context = -1;
    if (special == 0) {
      FUN_004a4040(0, (Obj_004a4040 *)rider);
      if (object->id == g_unk009364dc) {
        f32 saved = g_unk0096549c;
        g_unk0096549c = g_unk008510a4;
        FUN_00638420((char *)rider, (char *)object);
        g_unk0096549c = saved;
      } else {
        FUN_00638420((char *)rider, (char *)object);
      }
    } else {
      FUN_004b62e0((GameObject_s *)rider);
      FUN_004b62e0((GameObject_s *)object);
    }
    if (object->data->game->fbc > 0.0f) {
      object->velocity.y -= rider->velocity.y * 0.5;
    }
    object->takeover = NULL;
    rider->flags1310 &= ~2;
    object->flags1310 &= ~2;
    rider->f3f6 &= ~1;
    object->saved_pos = object->pos;
    if (rider->f24c != -1 || object->f24c != -1) {
      GameCam_Blend(g_unk0095f624, g_unk00851124, 0.0f, 1);
    }
    if (AIScriptSetBaseScriptStateByName((Unk006be0e0Proc *)&rider->ai,
                                         "ReleasedTakeOver") != 0) {
      FUN_006b9ae0((Ai446990Sys *)((World004a40f0 *)g_unk00960894)->ai_sys,
                   rider, &rider->ai, &rider->ai, g_unk00a95fe0);
    }
    if (AIScriptSetBaseScriptStateByName((Unk006be0e0Proc *)&object->ai,
                                         "ReleasedTakeOver") != 0) {
      FUN_006b9ae0((Ai446990Sys *)((World004a40f0 *)g_unk00960894)->ai_sys,
                   object, &object->ai, &object->ai, g_unk00a95fe0);
    }
  }
  World004a40f0 *world = (World004a40f0 *)g_unk00960894;
  if (world != NULL && world->area != NULL &&
      (world->area->flags & 0x40) != 0 && world->ai_sys != NULL) {
    Locator004a40f0 *best = NULL;
    f32 best_dist = 0.0f;
    for (i32 i = 0; i < 3; i++) {
      char name[16];
      NuSPrintf(name, "ejectLocator%i", i);
      Locator004a40f0 *loc = (Locator004a40f0 *)AIPathFindLocator(
          ((World004a40f0 *)g_unk00960894)->ai_sys, name);
      if (loc != NULL) {
        nuvec_s delta = NUVEC4(loc->pos) - NUVEC4(rider->pos);
        f32 dist = ((NUVEC4 *)&delta)->Length();
        if (best == NULL || best_dist > dist) {
          best_dist = dist;
          best = loc;
        }
      }
    }
    if (best != NULL) {
      if (g_unk00ab3960[0] != NULL) {
        ((Obj004a40f0 *)g_unk00ab3960[0])->velocity = g_unk0093f990;
        ((Obj004a40f0 *)g_unk00ab3960[0])->pos = best->pos;
      }
      if (g_unk00ab3960[1] != NULL) {
        ((Obj004a40f0 *)g_unk00ab3960[1])->velocity = g_unk0093f990;
        ((Obj004a40f0 *)g_unk00ab3960[1])->pos = best->pos;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004a4720
void ReleaseAllTakeOvers(void) {
  i32 index;
  for (index = 0; index < 8; ++index) {
    if (g_unk00ab3960[index] != NULL) {
      ReleaseTakeOver(g_unk00ab3960[index], 0);
    }
  }
}

void TakeOverGameObject2(struct GameObject_s *rider,
                         struct GameObject_s *vehicle, i32 blend_camera);
void TakeOver2GetIn(struct GameObject_s *rider, struct GameObject_s *vehicle);

extern "C" void RegisterTakeOverObject(char *obj);
i32 FUN_0040132f(char *a, char *b, i32 c, i32 d);
extern f32 g_unk0096548c;

extern f32 g_unk00965494;
extern f32 g_unk008510a4;
extern f32 g_unk008514cc;
extern void *g_unk0095f624;
void FUN_0040222f(char *obj, i32 a);
void ReleaseBuildIt(struct GameObject_s *player, i32 blend);
void FUN_00659fb0(char *obj);
void Player_ResetContexts(struct GameObject_s *object);
void SetWeaponIn(struct GameObject_s *object);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
void NewBuzzFrames(struct nupad_s *pad, i32 frames, i32);
void GameCam_Judder(void *camera, f32 amount, i32 axis, void *source);

// FUNCTION: LEGOBATMAN 0x004a4750
i32 TakeOverStart_004a4750(char *obj, char *other, i32 blend) {
  FUN_0040222f(obj, 0);
  ReleaseBuildIt((GameObject_s *)obj, 0);
  FUN_00659fb0(obj);
  Player_ResetContexts((GameObject_s *)obj);
  if ((*(u32 *)(obj + 0x140c) & 0x100) == 0) {
    SetWeaponIn((GameObject_s *)obj);
  }
  *(char **)(obj + 0x1158) = other;
  *(char **)(other + 0x1158) = obj;
  *(i32 *)(obj + 0x13bc) = 0;
  *(i32 *)(other + 0x13bc) = 0;
  GameObject_s *vehicle = *(GameObject_s **)(obj + 0x1158);
  *(char **)(obj + 0x115c) = other;
  *(char *)(obj + 0x9db) = 0x3b;
  TakeOver_SetAction(obj, (char *)vehicle);
  *(f32 *)(obj + 0x125c) = g_unk00965494;
  *(Vec3_004a3fc0 *)(obj + 0x94c) = *(Vec3_004a3fc0 *)(obj + 0x5c);
  if (blend != 0) {
    GameCam_Blend(g_unk0095f624, g_unk008510a4, 0.0f, 1);
  }
  NewBuzzFrames(**(void ***)(other + 0x112c), 2, 0);
  GameCam_Judder(g_unk0095f624, g_unk008514cc, 0, 0);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004a48a0
void FUN_004a48a0(char *a, char *b, i32 c) {
  if (a && (a[0x1fc] & 1)) {
    if (b && (b[0x1fc] & 1) && *(i32 *)(a + 0x1158) == 0 &&
        *(i32 *)(b + 0x1158) == 0) {
      i32 r;
      if (a[0x1414] & 0x10) {
        r = FUN_0040132f(a, b, c, 1);
      } else {
        RegisterTakeOverObject(b);
        r = FUN_00401c12(a, b, 1, c, 1);
      }
      if (r == 2) {
        a[0x9ed] |= 4;
        *(f32 *)(a + 0x9e8) = g_unk0096548c;
        a[0x9ed] |= 8;
        *(char **)(a + 0x9f0) = b;
      }
    }
  }
}

extern char *g_unk00ab364c;
extern i32 HIGHGAMEOBJECT;
extern f32 g_unk008510a4;
extern "C" f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                            f32 end_frame, i32 subtract_blend_out);
struct ANIMPACKET_s;
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
void PlayJumpSfx(struct GameObject_s *object_, i32 type);

// FUNCTION: LEGOBATMAN 0x004a4970
void FUN_004a4970(char *a, char *b) {
  i32 i;
  char *o = g_unk00ab364c;
  for (i = 0; i < HIGHGAMEOBJECT; i++) {
    if ((*(u32 *)(o + 0x1fc) & 1) && (*(u32 *)(o + 0x1fc) & 0x1000) &&
        o[0x9db] == 0x3c && *(char **)(o + 0x9a8) == b) {
      return;
    }
    o += 0x1648;
  }
  if (a && (a[0x1fc] & 1) && b && (b[0x1fc] & 1) && *(i32 *)(a + 0x1158) == 0 &&
      *(i32 *)(b + 0x1158) == 0) {
    a[0x9db] = 0x3c;
    if (*(i32 *)(*(char **)(*(char **)(a + 0x50) + 0xc) +
                 *(i16 *)(a + 0x1640) * 4) != 0) {
      ResetAnimPacket((ANIMPACKET_s *)(a + 8), -1);
      *(i16 *)(a + 0x9d0) = *(u16 *)(a + 0x1640);
      *(f32 *)(a + 0x998) = AnimDuration(*(i16 *)(a + 0x15b0),
                                         *(i16 *)(a + 0x1640), 0.0f, 0.0f, 1);
    } else {
      *(f32 *)(a + 0x998) = g_unk008510a4;
      *(i16 *)(a + 0x9d0) = 5;
    }
    *(f32 *)(a + 0x98c) = 0.0f;
    *(Vec3_004a3fc0 *)(a + 0x94c) = *(Vec3_004a3fc0 *)(a + 0x5c);
    *(u16 *)(a + 0x9ca) = *(u16 *)(a + 0x246);
    *(char **)(a + 0x9a8) = b;
    *(i32 *)(a + 0x13bc) = 0;
    *(i32 *)(b + 0x13bc) = 0;
    PlayJumpSfx((struct GameObject_s *)a, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x004a4b30
void TakeOverGameObject(struct GameObject_s *rider,
                        struct GameObject_s *vehicle, i32 blend_camera,
                        i32 immediate) {
  if (immediate != 0) {
    TakeOverGameObject2(rider, vehicle, blend_camera);
  } else {
    TakeOver2GetIn(rider, vehicle);
  }
}

typedef struct CHARCONTEXTINFO_s {
  u8 pad0[8];
  unsigned __int64 flags; // 0x08
} CHARCONTEXTINFO;
// GLOBAL: LEGOBATMAN 0x0094176c
extern CHARCONTEXTINFO *CInfo;

struct GameData004a4b70 {
  u8 pad0[0xc8];
  f32 jump_height; // 0xc8
  u8 padcc[0x13c - 0xcc];
  u32 flags13c; // 0x13c
  u8 pad140[0x148 - 0x140];
  u32 flags148; // 0x148
  u32 flags14c; // 0x14c
};
struct CharData004a4b70 {
  u32 f0;
  u32 flags4; // 0x04
  u8 pad8[0x24 - 8];
  GameData004a4b70 *game; // 0x24
};
struct Model004a4b70 {
  u8 pad0[0xc];
  void **anims; // 0x0c
};
struct nupad_s;
struct Pad004a4b70 {
  nupad_s *pad; // 0x00
  u8 pad4[4];
  u32 buttons; // 0x08
};
struct Obj004a4b70 {
  u8 pad0[0x50];
  Model004a4b70 *model;   // 0x50
  CharData004a4b70 *data; // 0x54
  u16 s58;                // 0x58
  u16 s5a;                // 0x5a
  nuvec_s position;       // 0x5c
  u8 pad68[0x80 - 0x68];
  nuvec_s v80; // 0x80
  u8 pad8c[0x17c - 0x8c];
  f32 min_y; // 0x17c
  u8 pad180[0x188 - 0x180];
  f32 max_y; // 0x188
  u8 pad18c[0x1dc - 0x18c];
  f32 radius; // 0x1dc
  f32 height; // 0x1e0
  u8 pad1e4[0x1fc - 0x1e4];
  u32 flags1fc; // 0x1fc
  u8 pad200[0x246 - 0x200];
  u16 s246; // 0x246
  u8 pad248[0x24c - 0x248];
  char b24c; // 0x24c
  u8 b24d;   // 0x24d
  u8 pad24e[0x257 - 0x24e];
  u8 dead257; // 0x257
  u8 pad258[0x94c - 0x258];
  nuvec_s start; // 0x94c
  u8 pad958[0x98c - 0x958];
  f32 timer98c; // 0x98c
  u8 pad990[0x998 - 0x990];
  f32 duration998; // 0x998
  u8 pad99c[0x9a8 - 0x99c];
  Obj004a4b70 *entry_target; // 0x9a8
  u8 pad9ac[0x9ca - 0x9ac];
  u16 start_angle; // 0x9ca
  u8 pad9cc[0x9d0 - 0x9cc];
  i16 anim; // 0x9d0
  u8 pad9d2[0x9db - 0x9d2];
  char context; // 0x9db
  u8 pad9dc[0x9df - 0x9dc];
  char b9df; // 0x9df
  u8 pad9e0[0x9ed - 0x9e0];
  u8 b9ed; // 0x9ed
  u8 pad9ee[0x112c - 0x9ee];
  Pad004a4b70 *pad; // 0x112c
  u8 pad1130[0x1158 - 0x1130];
  Obj004a4b70 *takeover; // 0x1158
  u8 pad115c[0x1160 - 0x115c];
  Obj004a4b70 *part1160; // 0x1160
  i32 i1164;             // 0x1164
  u8 pad1168[0x125c - 0x1168];
  f32 takeover_timer; // 0x125c
  u8 pad1260[0x127c - 0x1260];
  f32 f127c; // 0x127c
  u8 pad1280[0x1310 - 0x1280];
  u32 flags1310; // 0x1310
  u8 pad1314[0x1464 - 0x1314];
  f32 facing_x; // 0x1464
  u8 pad1468[0x146c - 0x1468];
  f32 facing_z; // 0x146c
  u8 pad1470[0x15b0 - 0x1470];
  u16 type15b0; // 0x15b0
  u8 pad15b2[0x1648 - 0x15b2];
};
struct ActInfo004a4b70 {
  u32 f0;
  u32 flags; // 0x04
};
struct World004a4b70 {
  u8 pad0[0x12c];
  void *current_level; // 0x12c
  u8 pad130[0x4800 - 0x130];
  i32 grabber; // 0x4800
};
struct Unk631c30Obj;
struct TagObj;
struct FLIGHTOBJ;
struct nupad_s;
struct GameObject_s;
void Hint_SetComplete(i32 id);
void PlaySfx(char *name, nuvec_s *position);
void PlayLandSfx(GameObject_s *object, i32 type, i32 unk);
void NewBuzz(nupad_s *pad, float duration, i32);
i32 RotDiff(u16 current, u16 target);
i32 FUN_00631c30(Unk631c30Obj *o);
i32 TagHasEntry(TagObj *obj);
i32 Unk_0065c4c0(char *obj);
i32 ObjLandReady(char *obj);
i32 TurnOnCraneDirtyHack();
i32 CraneDirtyHackCheck(FLIGHTOBJ *obj, FLIGHTOBJ *other);
i32 Grabber_IsActiveGrabber(GameObject_s *object);
// GLOBAL: LEGOBATMAN 0x00960dc8
extern i32 g_unk00960dc8;
// GLOBAL: LEGOBATMAN 0x00960dcc
extern i32 g_unk00960dcc;
// GLOBAL: LEGOBATMAN 0x00960dd0
extern i32 g_unk00960dd0;
// GLOBAL: LEGOBATMAN 0x00960dd4
extern i32 g_unk00960dd4;
// GLOBAL: LEGOBATMAN 0x00965498
extern i32 g_unk00965498;
// GLOBAL: LEGOBATMAN 0x0095f728
extern u32 g_unk0095f728;
// GLOBAL: LEGOBATMAN 0x0095f734
extern u32 g_unk0095f734;
// GLOBAL: LEGOBATMAN 0x009c5828
extern i32 MiniCutCam;
// GLOBAL: LEGOBATMAN 0x00a94780
extern ActInfo004a4b70 *APIActionInfo;
// GLOBAL: LEGOBATMAN 0x009ca868
extern void *g_unk009ca868;
// GLOBAL: LEGOBATMAN 0x00936490
extern u16 g_unk00936490;
extern f32 g_unk00a95fe0;
extern f32 g_unk00965494;
extern f32 g_unk008514cc;
extern WORLDINFO_s *g_unk00960894;

// FUNCTION: LEGOBATMAN 0x004a4b70
void TakeOverCode(GameObject_s *object_, i32 tag_pressed) {
  Obj004a4b70 *object = (Obj004a4b70 *)object_;
  Vec3_004a3fc0 dest;

  if (object->context == 0x3c) {
    Obj004a4b70 *target = object->entry_target;
    if (target == NULL) {
      object->context = -1;
      return;
    }
    f32 timer = g_unk00a95fe0 + object->timer98c;
    object->timer98c = timer;
    if (timer >= object->duration998) {
      object->context = -1;
      if (object->flags1fc & 0x80) {
        if (object->data->game->flags148 & 0x8000000) {
          Hint_SetComplete(g_unk00960dd4);
        } else if (target->data->flags4 & 0x40000000) {
          Hint_SetComplete(g_unk00960dd0);
        } else {
          Hint_SetComplete(g_unk00960dc8);
        }
      }
      if (((World004a4b70 *)g_unk00960894)->grabber != 0 &&
          (object->entry_target->data->game->flags148 & 0x8000000)) {
        PlaySfx("env_crane_in", &object->v80);
      } else {
        PlayLandSfx(object_, 0, 0);
      }
      NewBuzz(object->pad->pad, g_unk008514cc, 0);
      FUN_004a48a0((char *)object, (char *)object->entry_target, 1);
      return;
    }
    f32 fraction = timer / object->duration998;
    Obj_GetSlotPos_004a3fc0((Obj_004a3fc0 *)target, &dest);
    object->position.x =
        (dest.x - object->start.x) * fraction + object->start.x;
    object->position.y =
        (dest.y - object->start.y) * fraction + object->start.y;
    object->position.z =
        (dest.z - object->start.z) * fraction + object->start.z;
    f32 height = target->height;
    if ((APIActionInfo[object->anim].flags & 0x400) || object->anim == 0xca) {
      if (object->data->game->jump_height > height) {
        height = object->data->game->jump_height;
      }
    }
    object->position.y += NuSinApprox((i32)(fraction * 32768.0f)) * height;
    object->s58 = object->s5a = object->s246 =
        (u16)((1.0f -
               (NuSinApprox(0x4000 - (i32)(fraction * -32768.0f)) + 1.0f) *
                   0.5f) *
                  RotDiff(object->start_angle, target->s246) +
              object->start_angle);
    return;
  }

  object->b9ed &= 0xfe;
  if (object->takeover != NULL) {
    if (object->context != 0x3b) {
      return;
    }
    TakeOver_SetAction((char *)object, (char *)object->takeover);
    Obj004a4b70 *target = object->takeover;
    if (FUN_00631c30((Unk631c30Obj *)target) != 0 ||
        !((g_unk00965498 != 0 && (target->pad->buttons & g_unk0095f728)) ||
          (g_unk00965498 == 0 && (target->pad->buttons & g_unk0095f734)))) {
      FUN_004a4040(0, (Obj_004a4040 *)object);
      object->takeover_timer = g_unk00965494;
      return;
    }
    if (TagHasEntry((TagObj *)object) == 0 &&
        TagHasEntry((TagObj *)target) == 0) {
      ReleaseTakeOver(object_, 1);
      if (object->flags1fc & 0x80) {
        Hint_SetComplete(g_unk00960dcc);
      }
      return;
    }
    if (g_unk00965498 == 0) {
      object->b9ed |= 4;
      target->b9ed |= 4;
    }
    return;
  }

  if (object->takeover_timer >= 0.0f) {
    object->takeover_timer -= g_unk00a95fe0;
    return;
  }
  if (MiniCutCam != 0 || !(object->flags1fc & 0x80) || object->dead257 != 0 ||
      !(object->takeover_timer <= 0.0f) || object->context == 0x2b) {
    return;
  }
  if (object->model->anims[0x6c] == NULL &&
      ((object->data->game->flags13c & 0x80000000) ||
       (object->data->game->flags14c & 0x200000))) {
    return;
  }
  i32 special;
  if (Unk_0065c4c0((char *)object) != 0 && object->f127c > 0.0f &&
      ObjLandReady((char *)object) != 0) {
    special = 1;
  } else {
    special = object->context == 0x4b;
  }
  i32 crane = TurnOnCraneDirtyHack() != 0;
  if (special == 0 && object->context != -1 &&
      (object->context != 0 || object->b9df == 3 || object->b9df == 4)) {
    return;
  }
  f32 nearest_distance = 9.0f;
  Obj004a4b70 *nearest = NULL;
  if (object->b24d == 0 && special == 0 && crane == 0) {
    return;
  }
  Obj004a4b70 *candidate = (Obj004a4b70 *)g_unk00ab364c;
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, candidate++) {
    if (!(candidate->flags1fc & 1) || !(candidate->flags1fc & 0x1000) ||
        candidate->dead257 != 0 || candidate->b24c != -1 ||
        (CInfo[candidate->context].flags & 0x8000) ||
        candidate->takeover != NULL ||
        !(candidate->data->game->flags13c & 0x40) ||
        ((candidate->data->flags4 & 0x40000000) &&
         candidate->context == 0x3e) ||
        (candidate->b9ed & 2) ||
        !Grabber_IsActiveGrabber((GameObject_s *)candidate)) {
      continue;
    }
    if (crane != 0 &&
        !CraneDirtyHackCheck((FLIGHTOBJ *)object, (FLIGHTOBJ *)candidate)) {
      continue;
    }
    Obj004a4b70 *part = candidate->i1164 == 2 && candidate->part1160 != NULL
                            ? candidate->part1160
                            : candidate;
    if (((World004a4b70 *)g_unk00960894)->current_level == g_unk009ca868 &&
        candidate->type15b0 == g_unk00936490) {
      if (object->min_y > part->max_y + 0.5) {
        continue;
      }
      if (object->max_y < part->min_y - 0.5) {
        continue;
      }
    } else {
      if (object->min_y > part->max_y || object->max_y < part->min_y) {
        continue;
      }
    }
    f32 range;
    if (((World004a4b70 *)g_unk00960894)->current_level == g_unk009ca868 &&
        candidate->type15b0 == g_unk00936490) {
      range = part->radius * 2.0 + object->radius * 2.0;
    } else {
      range = part->radius * 2.0f + object->radius;
    }
    dest.x = part->v80.x - object->v80.x;
    dest.z = part->v80.z - object->v80.z;
    if (object->facing_x * dest.x + object->facing_z * dest.z > 0.0) {
      f32 distance = dest.x * dest.x + dest.z * dest.z;
      range *= range;
      if (distance < range && distance < nearest_distance) {
        nearest_distance = distance;
        nearest = candidate;
      }
    }
  }
  if (nearest != NULL) {
    if (tag_pressed == 0) {
      object->b9ed |= 1;
      if (object->flags1fc & 0x80) {
        nearest->flags1310 |= 2;
      }
    } else {
      FUN_004a4970((char *)object, (char *)nearest);
    }
  }
}

struct Tag4a54c0Data {
  u32 f0;
  u32 f4; // 0x04
  u8 pad8[0x24 - 8];
  struct {
    u8 pad0[0x148];
    u32 f148;
  } *p24; // 0x24
};
struct Tag4a54c0Obj {
  u8 pad0[0x54];
  Tag4a54c0Data *data; // 0x54
  u8 pad58[0x80 - 0x58];
  nuvec_s pos; // 0x80
  u8 pad8c[0x1fc - 0x8c];
  u32 flags1fc; // 0x1fc
  u8 pad200[0x257 - 0x200];
  u8 dead; // 0x257
  u8 pad258[0x278 - 0x258];
  u64 areas; // 0x278
  u8 pad280[0x1158 - 0x280];
  void *f1158; // 0x1158
  u8 pad115c[0x1310 - 0x115c];
  u8 f1310; // 0x1310
  u8 pad1311[0x13bc - 0x1311];
  i32 f13bc; // 0x13bc
  u8 pad13c0[0x1418 - 0x13c0];
  u32 f1418; // 0x1418
  u8 pad141c[0x1648 - 0x141c];
};
struct Tag4a54c0Target {
  u8 pad0[0x34];
  nuvec_s pos; // 0x34
  u8 pad40[0x71 - 0x40];
  u8 f71; // 0x71
};
struct Tag4a54c0World {
  u8 pad0[0x12c];
  u8 *current_level; // 0x12c
  u8 *area;          // 0x130
  u8 pad134[0x244 - 0x134];
};
struct Tag4a54c0Areas {
  u8 pad0[0x244];
  u8 *areas; // 0x244
};

struct HINT_s;
struct GIZMOSYS_s;
struct GIZMO;
struct Unk005d5330View;
struct AISYS_s;
struct AIAREA_s;
struct WORLDINFO_s;
GIZMO *GizmoFindByName(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name);
HINT *Hint_FindHint(i32 id);
unsigned int Unk_GetByte16_005d4830(const unsigned char *p);
void Unk_005d5330(Unk005d5330View *h);
float NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
AIAREA_s *AISysFindArea(AISYS_s *sys, char *name);
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
extern WORLDINFO_s *g_unk00960894;
extern Tag4a54c0Obj *Player[8];
extern Tag4a54c0Obj *g_unk00ab3980;
extern Tag4a54c0Obj *g_unk00ab3984;
extern i32 g_unk00ab3648;
extern i32 g_unk00960e38, g_unk00960e3c, g_unk00960dcc, g_unk00960dc8,
    g_unk00960dd0, g_unk00960dd4, g_unk00960dd8;
extern i32 g_unk009c9f54;
extern i32 g_unk00aca574;
extern i32 g_unk00ab0938;
extern i32 g_unk009ca7c0;
extern i32 buildit_gizmotype_id;

// STUB: LEGOBATMAN 0x004a54c0
i32 Tag_UpdateHint(HINT_s *hint) {
  if (*(i16 *)hint == -1) {
    return 0;
  }
  if ((((Tag4a54c0World *)g_unk00960894)->area != NULL &&
       (((Tag4a54c0World *)g_unk00960894)->area[0x7c] & 0x40) != 0) ||
      (((Tag4a54c0World *)g_unk00960894)->current_level != NULL &&
       (*(u32 *)(((Tag4a54c0World *)g_unk00960894)->current_level + 0x64) &
        0x400) != 0)) {
    return 0;
  }
  WORLDINFO_s *info = WorldInfo_CurrentlyActive();
  i32 id = *(i16 *)hint;
  if (id == g_unk00960e38) {
    if (g_unk009c9f54 != 0) {
      Unk_005d5330((Unk005d5330View *)hint);
      return 0;
    }
    if (g_unk00aca574 != 0 && g_unk00ab0938 != 0) {
      return 0;
    }
    if (((Tag4a54c0World *)g_unk00960894)->area != NULL &&
        (((Tag4a54c0World *)g_unk00960894)->area[0x7c] & 0x40) != 0) {
      return 0;
    }
    if (g_unk00ab3980 != NULL && (g_unk00ab3980->flags1fc & 0x80) != 0 &&
        g_unk00ab3980->f1158 != NULL) {
      return 0;
    }
    if (g_unk00ab3984 != NULL && (g_unk00ab3984->flags1fc & 0x80) != 0 &&
        g_unk00ab3984->f1158 != NULL) {
      return 0;
    }
    i32 active = 0;
    i32 count = 0;
    if ((i32)((Tag4a54c0World *)g_unk00960894)->current_level !=
        g_unk009ca7c0) {
      return 0;
    }
    f32 dist[2];
    Tag4a54c0Target *target = *(Tag4a54c0Target **)GizmoFindByName(
        *(GIZMOSYS_s **)((u8 *)info + 0x2b0c), buildit_gizmotype_id,
        "buildit5");
    for (i32 i = 0; i < 2; i++) {
      if (Player[i] != NULL) {
        ++count;
        dist[i] = NuVecDistSqr(&target->pos, &Player[i]->pos, NULL);
        if ((Player[i]->flags1fc & 0x1000) != 0 &&
            (Player[i]->flags1fc & 0x80) != 0) {
          ++active;
        }
      }
    }
    if (count == 2 && active == count) {
      return 0;
    }
    if (!((g_unk00ab3980 != NULL && g_unk00ab3980->f1158 == NULL) ||
          (g_unk00ab3984 != NULL && g_unk00ab3984->f1158 == NULL))) {
      return 0;
    }
    if (target != NULL && target->f71 != 0 &&
        (dist[0] < 2.25f || dist[1] < 2.25f)) {
      return 1;
    }
  } else if (id == g_unk00960e3c) {
    void *other = Hint_FindHint(g_unk00960e38);
    if (g_unk009c9f54 == 2) {
      Unk_005d5330((Unk005d5330View *)hint);
      return 0;
    }
    if (g_unk009c9f54 != 1) {
      return 0;
    }
    if (other != NULL &&
        Unk_GetByte16_005d4830((const unsigned char *)other) == 0) {
      return 0;
    }
    if (g_unk00aca574 != 0 && g_unk00ab0938 != 0) {
      return 0;
    }
    if (((Tag4a54c0World *)g_unk00960894)->area != NULL &&
        (((Tag4a54c0World *)g_unk00960894)->area[0x7c] & 0x40) != 0) {
      return 0;
    }
    if (!((g_unk00ab3980 != NULL && g_unk00ab3980->f1158 == NULL) ||
          (g_unk00ab3984 != NULL && g_unk00ab3984->f1158 == NULL))) {
      return 0;
    }
    AIAREA_s *area =
        AISysFindArea(*(AISYS_s **)((u8 *)g_unk00960894 + 0x2bf8), "BankOut");
    i32 index = ((u8 *)area -
                 (*(Tag4a54c0Areas **)((u8 *)g_unk00960894 + 0x2bf8))->areas) >>
                6;
    if (area != NULL) {
      if ((g_unk00ab3980 != NULL &&
           (g_unk00ab3980->areas & ((u64)1 << index)) != 0) ||
          (g_unk00ab3984 != NULL &&
           (g_unk00ab3984->areas & ((u64)1 << index)) != 0)) {
        return 1;
      }
    }
    return 0;
  } else if (id == g_unk00960dcc) {
    if ((Player[0] != NULL && (Player[0]->flags1fc & 0x80) != 0 &&
         Player[0]->f1158 != NULL && Player[0]->f13bc == 0 &&
         (Player[0]->f1418 & 0x800) == 0) ||
        (Player[1] != NULL && (Player[1]->flags1fc & 0x80) != 0 &&
         Player[1]->f1158 != NULL && Player[1]->f13bc == 0 &&
         (Player[1]->f1418 & 0x800) == 0)) {
      return 1;
    }
  } else if (id == g_unk00960dc8 || id == g_unk00960dd0 ||
             id == g_unk00960dd4) {
    Tag4a54c0Obj *obj = (Tag4a54c0Obj *)g_unk00ab364c;
    for (i32 i = 0; i < g_unk00ab3648; i++, obj++) {
      if ((obj->flags1fc & 1) == 0 || (obj->flags1fc & 0x1000) == 0 ||
          obj->dead != 0 || (obj->f1310 & 2) == 0) {
        continue;
      }
      if ((obj->data->p24->f148 & 0x8000000) != 0) {
        if (id == g_unk00960dd4) {
          return 1;
        }
      } else if ((obj->data->f4 & 0x40000000) != 0) {
        if (id == g_unk00960dd0) {
          return 1;
        }
      } else if (id == g_unk00960dc8) {
        return 1;
      }
    }
  } else if (id == g_unk00960dd8) {
    if ((Player[0] != NULL && (Player[0]->flags1fc & 0x80) != 0 &&
         (Player[0]->data->p24->f148 & 0x8000000) != 0) ||
        (Player[1] != NULL && (Player[1]->flags1fc & 0x80) != 0 &&
         (Player[1]->data->p24->f148 & 0x8000000) != 0)) {
      return 1;
    }
  }
  return 0;
}

struct Unk663e30Obj;
struct CollectEntry_s;
struct Unk006380a0Src;
struct Unk006380a0Player;
struct CamResetView;
struct TIMER_s;
int FUN_00664920(void *unused, Unk663e30Obj *o);
i32 Customiser_GetSlotState_00610300(i32 i);
i32 InCollectList_Index(i32 id, CollectEntry_s *list, i32 count);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
int NuStrICmp(const char *a, const char *b);
char *Tag_FindGameObject_TRANSFER(char *me);
char *Tag_FindGameObject_HUBTOGGLE(char *src);
i32 Tag_FindGameObject_TOGGLE(char *obj);
i32 GetUnk00ace070();
void Tag_SetDone(char *obj);
void FUN_006380a0(Unk006380a0Src *s, Unk006380a0Player *p);
void GameCam_Reset(CamResetView *cam);
void RememberPlayerIDs(i32 a, i32 b, i32 c);
void ResetTimer(TIMER_s *timer, f32 reset_time);

// GLOBAL: LEGOBATMAN 0x00ad1178
extern i32 g_unk00ad1178;
// GLOBAL: LEGOBATMAN 0x00965484
extern i32 g_unk00965484;
// GLOBAL: LEGOBATMAN 0x009c5a00
extern i32 g_unk009c5a00;
// GLOBAL: LEGOBATMAN 0x00acb78c
extern i32 g_unk00acb78c;
// GLOBAL: LEGOBATMAN 0x0096069c
extern f32 TOGGLEHOLDTIME;
// GLOBAL: LEGOBATMAN 0x0095f734
extern u32 g_unk0095f734;
struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x009c9f58
extern GameObject_s *g_unk009c9f58;
// GLOBAL: LEGOBATMAN 0x009c9f5c
extern GameObject_s *g_unk009c9f5c;
// GLOBAL: LEGOBATMAN 0x009c9f60
extern f32 g_unk009c9f60;
// GLOBAL: LEGOBATMAN 0x009c9f64
extern i32 g_unk009c9f64;
// GLOBAL: LEGOBATMAN 0x00965490
extern f32 g_unk00965490;
// GLOBAL: LEGOBATMAN 0x0085158c
extern f32 g_unk0085158c;
// GLOBAL: LEGOBATMAN 0x00a9600c
extern TIMER_s g_unk00a9600c;
// GLOBAL: LEGOBATMAN 0x00ace074
extern void (*g_unk00ace074)(GameObject_s *obj);

struct Tag4a5ac0Pad {
  void *pad0; // 0x00
  u8 pad4[8 - 4];
  u32 buttons8; // 0x08
};

struct GameObject_s {
  u8 pad0[0x5c];
  nuvec_s position; // 0x5c
  u8 pad68[0x80 - 0x68];
  nuvec_s v80; // 0x80
  u8 pad8c[0x1fc - 0x8c];
  u32 flags1fc; // 0x1fc
  u8 pad200[0x24c - 0x200];
  char b24c; // 0x24c
  u8 pad24d[0x254 - 0x24d];
  u8 b254; // 0x254
  u8 pad255[0x257 - 0x255];
  u8 dead257; // 0x257
  u8 pad258[0x290 - 0x258];
  u8 ai290[4];   // 0x290
  u8 *script294; // 0x294
  u8 pad298[0x9db - 0x298];
  char b9db; // 0x9db
  u8 pad9dc[0x9e8 - 0x9dc];
  f32 f9e8;  // 0x9e8
  char b9ec; // 0x9ec
  u8 b9ed;   // 0x9ed
  u8 pad9ee[0x9f0 - 0x9ee];
  GameObject_s *target9f0; // 0x9f0
  u8 pad9f4[0x112c - 0x9f4];
  Tag4a5ac0Pad *p112c; // 0x112c
  u8 pad1130[0x1148 - 0x1130];
  i32 i1148; // 0x1148
  u8 pad114c[0x1158 - 0x114c];
  void *p1158; // 0x1158
  u8 pad115c[0x120c - 0x115c];
  f32 f120c; // 0x120c
  u8 pad1210[0x1234 - 0x1210];
  f32 f1234; // 0x1234
  u8 pad1238[0x13fc - 0x1238];
  f32 f13fc; // 0x13fc
  f32 f1400; // 0x1400
  u8 pad1404[0x1410 - 0x1404];
  u32 flags1410; // 0x1410
  u32 flags1414; // 0x1414
  u32 flags1418; // 0x1418
  u8 pad141c[0x15b0 - 0x141c];
  i16 type15b0; // 0x15b0
};

// FUNCTION: LEGOBATMAN 0x004a5ac0
void Tag_Check(GameObject_s *object) {
  GameObject_s *from = NULL;
  GameObject_s *to = NULL;
  i32 result;

  if (FUN_00664920(g_unk00960894, (Unk663e30Obj *)object) != 0) {
    return;
  }
  if (object->b9db == 0x72) {
    return;
  }
  if (Customiser_GetSlotState_00610300(0) == 2) {
    return;
  }
  if (Customiser_GetSlotState_00610300(1) == 2) {
    return;
  }
  if (g_unk00ad1178 != 0 || (object->b9ed & 1) != 0 || object->b9db == 0x51) {
    if ((object->b9ed & 1) != 0 || object->b9db == 0x51) {
      object->f120c = 0.0f;
    }
    object->flags1410 &= ~0x1800000;
    object->f13fc = 0.0f;
    object->f1400 = 0.0f;
    if (g_unk00ad1178 == 0) {
      return;
    }
  }
  if (object->b24c == -1) {
    return;
  }

  if ((object->b9ed & 4) == 0) {
    object->b9ec = -1;
    u32 flags = object->flags1fc;
    if ((flags & 0x80) != 0 && object->dead257 == 0 &&
        (CInfo[object->b9db].flags & 0x800) == 0 && (flags & 0x100) == 0 &&
        object->f9e8 <= 0.0f) {
      if (g_unk00aca574 != 0 && g_unk00ab0938 != 0) {
        if ((object->p112c->buttons8 & g_unk0095f734) != 0) {
          object->f120c = 2.0f;
        }
      } else if ((object->p112c->buttons8 & g_unk0095f734) != 0) {
        if (g_unk00acb78c != 0) {
          object->f120c = 2.0f;
          object->f1234 = TOGGLEHOLDTIME;
        } else if (g_unk00ad1178 == 0 && g_unk00965484 == 3 &&
                   g_unk009c5a00 == 0) {
          if (object->b9db == -1 || object->b9db == 0x17 ||
              (CInfo[object->b9db].flags & 4) != 0 ||
              (CInfo[object->b9db].flags & 0x1000000000ULL) != 0) {
            from = object;
            to = (GameObject_s *)Tag_FindGameObject_TRANSFER((char *)object);
            if (to != NULL) {
              if (InCollectList_Index(to->type15b0, NULL, 0) == -1 ||
                  (to->script294 != NULL &&
                   NuStrICmp(*(char **)(to->script294 + 8), "arkham_goon") ==
                       0)) {
                GameAudio_PlaySfx(0x32, &object->v80, 0, 0);
                NewBuzzFrames(object->p112c->pad0, 2, 0);
                if (AIScriptSetBaseScriptStateByName(
                        (Unk006be0e0Proc *)to->ai290, "MapRunAway")) {
                  FUN_006b9ae0(
                      (Ai446990Sys *)*(void **)((u8 *)g_unk00960894 + 0x2bf8),
                      to, to->ai290, to->ai290, g_unk00a95fe0);
                }
                from = NULL;
              }
              if (from != NULL && object->i1148 != 0) {
                to->i1148 = object->i1148;
                object->i1148 = 0;
              }
            }
          }
        } else if ((object->flags1418 & 0x800) != 0) {
          ReleaseTakeOver(object, 1);
        } else if (g_unk00ad1178 == 0) {
          if (g_unk00965484 != 2) {
            if (object->b9db == -1 || object->b9db == 0x17 ||
                (CInfo[object->b9db].flags & 4) != 0 ||
                (CInfo[object->b9db].flags & 0x1000000000ULL) != 0) {
              if (g_unk00965484 == 1) {
                to =
                    (GameObject_s *)Tag_FindGameObject_TRANSFER((char *)object);
                if (to != NULL && to->b24c != -1) {
                  object->b9ec = to->b24c;
                }
              } else {
                from = object;
                to = (GameObject_s *)Tag_FindGameObject_HUBTOGGLE(
                    (char *)object);
              }
            }
          } else {
            object->b9ec = (char)Tag_FindGameObject_TOGGLE((char *)object);
          }
          if (object->b9ec >= 0) {
            to = (GameObject_s *)Player[object->b9ec];
            from = object;
          } else if ((GetUnk00ace070() & 8) != 0 && to == NULL) {
            GameAudio_PlaySfx(0x32, &object->v80, 0, 0);
          }
        }

        if (from != NULL && to != NULL) {
          if ((to->flags1414 & 0x10) != 0) {
            FUN_004a4970((char *)to, (char *)from);
          } else if ((from->flags1fc & 0x80) != 0 &&
                     (to->flags1fc & 0x80) != 0) {
            if (g_unk009c9f60 > 0.0f && g_unk009c9f58 == from &&
                g_unk009c9f5c == to) {
              g_unk009c9f64 = 1;
            } else {
              g_unk009c9f58 = to;
              g_unk009c9f60 = g_unk00965490;
              g_unk009c9f5c = from;
            }
          } else {
            result = TagCode(from, to, 0, 0, 1);
            if (result == 2) {
              object->b9ed |= 4;
              object->f9e8 = g_unk0096548c;
              object->target9f0 = to;
              object->b9ed &= ~8;
            }
            goto check;
          }
        } else if (object->p1158 == NULL) {
          object->f120c = 2.0f;
        }
      }
    }
    goto draw;
  } else {
    f32 time = object->f9e8 - g_unk00a95fe0;
    object->f9e8 = time;
    result = 0;
    if (time > 0.0f) {
      to = object->target9f0;
      from = object;
      if (to != NULL) {
        if ((object->flags1414 & 0x10) != 0) {
          result = FUN_0040132f((char *)object, (char *)to, 0, 1);
        } else {
          result = TagCode(object, to, (object->b9ed >> 3) & 1, 0, 1);
        }
      }
    }
    if (result == 0) {
      object->b9ed &= ~4;
    }
  }

check:
  if (result == 1) {
    object->b9ed &= ~4;
    GameAudio_PlaySfx(0x31, &from->v80, 0, 0);
    if (to->b254 == 0 &&
        !(NuVecDistSqr(&object->position, &to->position, NULL) < 25.0) &&
        (GetUnk00ace070() & 4) == 0) {
      GameCam_Reset((CamResetView *)g_unk0095f624);
    } else {
      GameCam_Blend(g_unk0095f624, g_unk0085158c, 0.0f, 1);
    }
    RememberPlayerIDs(
        0, Player[0] != NULL ? ((GameObject_s *)Player[0])->type15b0 : -1,
        Player[1] != NULL ? ((GameObject_s *)Player[1])->type15b0 : -1);
    FUN_006380a0((Unk006380a0Src *)from, (Unk006380a0Player *)to);
    Tag_SetDone((char *)to);
    if ((from->b24c == 0 || from->b24c == 1) &&
        (to->b24c == 0 || to->b24c == 1)) {
      ResetTimer(&g_unk00a9600c, 0.0f);
    }
  }

draw:
  if (g_unk00ace074 != NULL) {
    g_unk00ace074(object);
  }
}

// FUNCTION: LEGOBATMAN 0x004a6250
void Unk_004a6250(void) {}

// FUNCTION: LEGOBATMAN 0x004a6260
void Unk_004a6260(void) {}
