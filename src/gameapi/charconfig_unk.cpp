// gameapi/charconfig_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numusic/sfx_id.h"
#include "gameapi_types.h"

typedef struct HEADLIGHT_s {
  unsigned char pad0[8];
  f32 colour[3];      // 0x08
  f32 angle;          // 0x14
  f32 flash_on_time;  // 0x18
  f32 flash_off_time; // 0x1c
  unsigned char pad20[4];
  i32 yrot_speed; // 0x24
  u16 xang;       // 0x28
  i8 locator;     // 0x2a
  unsigned char pad2b[1];
} HEADLIGHT_s;

typedef struct CCLAYER_s {
  char name[0x18];           // 0x00
  i16 mask_bit;              // 0x18
  i16 hierarchy_layer_index; // 0x1a
} CCLAYER;

typedef struct CHARCONFIG_RUNTIME_s {
  void *layer_fn;  // 0x00
  CCLAYER *layers; // 0x04
  unsigned char pad8[0x20 - 8];
  f32 wheel_front_x;         // 0x20
  f32 wheel_front_z;         // 0x24
  f32 wheel_back_x;          // 0x28
  f32 wheel_back_z;          // 0x2c
  i8 awkward_locator[4];     // 0x30
  u8 awkward_type[4];        // 0x34
  f32 awkward_radius[3];     // 0x38, slot 3 overlaps headlights[0]
  HEADLIGHT_s headlights[2]; // 0x44
  unsigned char pad9c[0xa0 - 0x9c];
  f32 stop_speed;       // 0xa0
  f32 idle_speed;       // 0xa4
  f32 tiptoe_speed;     // 0xa8
  f32 walk_speed;       // 0xac
  f32 run_speed;        // 0xb0
  f32 backwards_factor; // 0xb4
  f32 air_gravity;      // 0xb8
  f32 hover_height;     // 0xbc
  f32 jump_speed;       // 0xc0
  unsigned char padc4[0xcc - 0xc4];
  f32 jump_2_speed; // 0xcc
  unsigned char padd0[0xd8 - 0xd0];
  f32 acceleration; // 0xd8
  f32 hover_time;   // 0xdc
  unsigned char pade0[0xe4 - 0xe0];
  f32 maxheadturn;           // 0xe4
  f32 maxheadtilt;           // 0xe8
  f32 headrotrate;           // 0xec
  f32 cloak_up_angle;        // 0xf0
  f32 cloak_down_angle;      // 0xf4
  f32 viewrange;             // 0xf8
  f32 heardistance;          // 0xfc
  f32 max_viewheight;        // 0x100
  f32 min_viewheight;        // 0x104
  f32 turn_rate_1;           // 0x108
  f32 turn_rate_2;           // 0x10c
  f32 speed_up_time;         // 0x110
  f32 slow_down_time;        // 0x114
  f32 jump_move_speed_scale; // 0x118
  f32 loop_height;           // 0x11c
  f32 blobshadow_size;       // 0x120
  f32 weight;                // 0x124
  f32 stun_die_chance;       // 0x128
  f32 die_air_punch_chance;  // 0x12c
  f32 banking;               // 0x130
  f32 banking2;              // 0x134
  f32 thrust_draw_scale;     // 0x138
  u32 gcdata_flags;          // 0x13c
  unsigned char pad140[0x144 - 0x140];
  u32 flags144;              // 0x144
  u32 flags148;              // 0x148
  u32 flags;                 // 0x14c
  u32 flags150;              // 0x150
  u32 layer_mask_special;    // 0x154
  u32 layer_mask;            // 0x158
  u32 layer_mask_medium;     // 0x15c
  u32 layer_mask_low;        // 0x160
  u32 layer_mask_dead;       // 0x164
  u32 ride_layers_off;       // 0x168
  f32 mediumres_swapdist;    // 0x16c
  f32 lowres_swapdist;       // 0x170
  u32 shadow_locators;       // 0x174, bit per locator
  u32 thrust_locators;       // 0x178
  u32 splat_locators;        // 0x17c
  f32 ai_update_distance[4]; // 0x180
  u8 ai_update_interval[4];  // 0x190
  i16 sfx_misc[6];           // 0x194
  i16 sfx_die;               // 0x1a0
  i16 sfx_hurt;              // 0x1a2
  i16 sfx_doomed;            // 0x1a4
  i16 sfx_grunt;             // 0x1a6
  i16 sfx_engine;            // 0x1a8
  i16 sfx_shoot;             // 0x1aa
  i16 sfx_footstep;          // 0x1ac
  i16 sfx_chatter;           // 0x1ae
  i16 sfx_sabre;             // 0x1b0
  i16 sfx_punch;             // 0x1b2
  i16 sfx_punch_hit;         // 0x1b4
  i16 sfx_beepbeep;          // 0x1b6
  i16 sfx_phobia;            // 0x1b8
  i16 sfx_land_normal;       // 0x1ba
  i16 sfx_land_lunge;        // 0x1bc
  i16 sfx_land_slam;         // 0x1be
  i16 sfx_land_combatroll;   // 0x1c0
  i16 sfx_siren;             // 0x1c2
  i16 bolt_type;             // 0x1c4
  i16 bolt_type_2;           // 0x1c6
  unsigned char pad1c8[0x1ca - 0x1c8];
  i16 weapon_model;           // 0x1ca
  i16 default_items[5];       // 0x1cc
  i16 rider_action;           // 0x1d6
  i16 coin_value;             // 0x1d8
  u8 blobshadow_alpha;        // 0x1da
  i8 grapple_gun_locator;     // 0x1db
  i8 defined_locators[0x10];  // 0x1dc
  i8 weapon_locator[4];       // 0x1ec
  i8 weapon_shoot_locator[4]; // 0x1f0
  i8 streak_col[4];           // 0x1f4
  i8 streak_joints[4][2];     // 0x1f8
  u8 streak_time[4];          // 0x200
  i8 hose_locators[4];        // 0x204
  i8 hand_locators[2];        // 0x208
  i8 grapple_locator[2];      // 0x20a
  i8 pivot_locator_1;         // 0x20c
  i8 pivot_locator_2;         // 0x20d
  i8 backpack_locators[2];    // 0x20e
  i8 debris_locators[2];      // 0x210
  i8 rocket_locator;          // 0x212
  i8 shield_locator;          // 0x213
  i8 head_locator;            // 0x214
  i8 collision_locator;       // 0x215
  i8 thingy_locator;          // 0x216
  i8 helmet_locator;          // 0x217
  i8 hat_locator;             // 0x218
  i8 throw_locator;           // 0x219
  i8 ride_locator;            // 0x21a
  i8 poo_locator;             // 0x21b
  i8 boost_locator;           // 0x21c
  i8 head_joint;              // 0x21d
  i8 cloak_joint;             // 0x21e
  i8 cloak_joint_2;           // 0x21f
  i8 place_locator;           // 0x220
  i8 extra_character_locator; // 0x221
  i8 charplatform_locator;    // 0x222
  i8 cable_locator;           // 0x223
  i8 attracto_count_locator;  // 0x224
  i8 attracto_suck_locator;   // 0x225
  u8 hit_points;              // 0x226
  u8 shield_hit_points;       // 0x227
  i8 hair_layer;              // 0x228
  i8 hat_layer;               // 0x229
  i8 cape_layer;              // 0x22a
  unsigned char pad22b[0x22c - 0x22b];
  i8 backpack_layers[4]; // 0x22c
  u8 wheel_pivot;        // 0x230
  u8 pad231;
  u8 phobias;       // 0x232
  u8 chatter_delay; // 0x233
  unsigned char pad234[0x236 - 0x234];
  u8 detonator_type;      // 0x236
  u8 transformatron_type; // 0x237, 1-based index into 0x00ac73b8
  i16 dance_action;       // 0x238
  unsigned char pad23a[0x23c - 0x23a];
  u8 layer_count; // 0x23c
  unsigned char pad23d[0x240 - 0x23d];
} CHARCONFIG_RUNTIME_s;

typedef struct CHARCONFIG_s {
  CHARCONFIG_RUNTIME_s *runtime;
  unsigned char pad4[4];
  u8 named_layers; // 0x08
  unsigned char pad9[0x10 - 9];
  u32 flags10; // 0x10, 8/0x10: turn rate 1/2 set
} CHARCONFIG_s;

i32 NuFParGetWord(NUFPAR *parser);

// GLOBAL: LEGOBATMAN 0x00acb864
extern CHARCONFIG_s charconfig;

i32 NuFParGetInt(NUFPAR *parser);
int NuAToI(const char *s);

struct FlagTarget {
  int pad0;
  u32 flags;
};

// FUNCTION: LEGOBATMAN 0x00621380
static void ParseFlagOnOff(FlagTarget *t, u32 mask, NUFPAR *parser) {
  t->flags |= mask;
  if (NuFParGetWord(parser)) {
    if (NuStrICmp(parser->word_buf, "off") == 0) {
      t->flags &= ~mask;
    }
  }
}

f32 NuFParGetFloat(NUFPAR *parser);
i32 NuFParGetLine(NUFPAR *parser);

#include <stdlib.h>

struct APIDEBRISSYS_s;
i32 FindGameDebris(APIDEBRISSYS_s *debris_sys, char *name);
// GLOBAL: LEGOBATMAN 0x00ab057c
extern i32 g_unk00ab057c;
// GLOBAL: LEGOBATMAN 0x00aca1e8
extern u32 g_unkaca1e8;

static inline f32 NuFabs(f32 f) {
  u32 bits = *(u32 *)&f & 0x7fffffff;
  return *(f32 *)&bits;
}

struct CCEffect006213c0 {
  i16 character_id;
  i16 debris_id;
  i16 action_id;
  u8 bits_on;
  u8 bits_off;
  f32 frame[2];
  u8 particle_rate;
  u8 rumble : 1;
  u8 buzz : 1;
  u8 judder : 1;
  u8 aim_up : 1;
  u8 if_not_blending : 1;
  u32 flags;
  u32 locators;
  u32 surfaces;
  u8 random;
  u8 particle_count;
  i16 sound_id;
  f32 minimum;
  f32 maximum;
};

struct CCEntry00621e10;

// FUNCTION: LEGOBATMAN 0x006213c0
static void CC_anim_start(NUFPAR *parser, CCEntry00621e10 *animation,
                          i32 character_id, CCEffect006213c0 *effects,
                          i32 *effect_count) {
  CCEffect006213c0 *effect;
  i16 action_id = *(i16 *)((char *)animation + 8);
  if (action_id == -1) {
    return;
  }
  effect = &effects[*effect_count];
  effect->character_id = character_id;
  effect->debris_id = -1;
  effect->action_id = *(i16 *)((char *)animation + 8);
  effect->rumble = 0;
  effect->buzz = 0;
  effect->judder = 0;
  effect->aim_up = 0;
  effect->if_not_blending = 0;
  effect->flags = 0x8000;
  effect->locators = 0;
  effect->random = 0;
  effect->particle_count = 0;
  effect->sound_id = -1;
  effect->surfaces = 0xffffffff;
  effect->bits_on = 0;
  effect->bits_off = 0;
  effect->frame[0] = 1.0f;
  effect->frame[1] = 1.0f;
  effect->minimum = 0.0f;
  effect->maximum = 0.0f;
  while (NuFParGetLine(parser) != 0) {
    if (NuFParGetWord(parser) == 0) {
      continue;
    }
    if (NuStrICmp(parser->word_buf, "deb_name") == 0) {
      if (NuFParGetWord(parser) != 0) {
        if (g_unk00ab057c != 0) {
          effect->debris_id = (i16)FindGameDebris(
              (APIDEBRISSYS_s *)g_unk00ab057c, parser->word_buf);
        } else {
          effect->debris_id = -1;
        }
      }
    } else if (NuStrICmp(parser->word_buf, "condition") == 0) {
      if (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "on_ground") == 0) {
          effect->flags |= 0x10;
        } else if (NuStrICmp(parser->word_buf, "under_water") == 0) {
          effect->flags |= 0x20;
        } else if (NuStrICmp(parser->word_buf, "above_water") == 0) {
          effect->flags |= 0x40;
        } else if (NuStrICmp(parser->word_buf, "intersect_water") == 0) {
          effect->flags |= 0x80;
        }
      }
    } else if (NuStrICmp(parser->word_buf, "in_only") == 0) {
      effect->flags |= 0x100;
    } else if (NuStrICmp(parser->word_buf, "not_in") == 0) {
      effect->flags |= 0x200;
    } else if (NuStrICmp(parser->word_buf, "player_only") == 0) {
      effect->flags |= 0x400;
    } else if (NuStrICmp(parser->word_buf, "num_particles") == 0) {
      const i32 count = NuFParGetInt(parser);
      if (count > 0) {
        effect->flags |= 1;
        effect->particle_count = (u8)count;
      }
    } else if (NuStrICmp(parser->word_buf, "aim_particles") == 0 ||
               NuStrICmp(parser->word_buf, "aim_particle") == 0) {
      effect->flags |= 0x8000000;
      if (NuFParGetWord(parser) != 0 &&
          NuStrICmp(parser->word_buf, "up") == 0) {
        effect->aim_up = 1;
      }
    } else if (NuStrICmp(parser->word_buf, "frame") == 0 ||
               NuStrICmp(parser->word_buf, "frame1") == 0) {
      effect->frame[0] = NuFParGetFloat(parser);
    } else if (NuStrICmp(parser->word_buf, "frame2") == 0) {
      effect->frame[1] = NuFParGetFloat(parser);
    } else if (NuStrICmp(parser->word_buf, "random") == 0) {
      effect->random = (u8)(NuFParGetFloat(parser) * 255.0f);
    } else if (NuStrICmp(parser->word_buf, "rumble") == 0) {
      effect->rumble = 1;
    } else if (NuStrICmp(parser->word_buf, "buzz") == 0) {
      effect->buzz = 1;
    } else if (NuStrICmp(parser->word_buf, "judder") == 0) {
      effect->judder = 1;
    } else if (NuStrICmp(parser->word_buf, "timing") == 0) {
      while (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "constant") == 0) {
          effect->flags |= 4;
        } else if (NuStrICmp(parser->word_buf, "between") == 0) {
          effect->flags |= 8;
        } else if (NuStrICmp(parser->word_buf, "if_not_blending") == 0) {
          effect->if_not_blending = 1;
        }
      }
    } else if (NuStrICmp(parser->word_buf, "particles_per_frame") == 0) {
      i32 rate = abs(NuFParGetInt(parser));
      if (rate > 255) {
        rate = 255;
      }
      effect->flags |= 1;
      effect->particle_rate = (u8)rate;
    } else if (NuStrICmp(parser->word_buf, "particles_per_second") == 0) {
      i32 rate = abs(NuFParGetInt(parser));
      if (rate > 255) {
        rate = 255;
      }
      effect->flags |= 0x800001;
      effect->particle_rate = (u8)rate;
    } else if (NuStrICmp(parser->word_buf, "locators") == 0) {
      while (NuFParGetWord(parser) != 0) {
        const u32 locator = NuAToI(parser->word_buf);
        if (locator <= 19) {
          effect->locators |= 1u << locator;
        }
      }
    } else if (NuStrICmp(parser->word_buf, "sfx") == 0) {
      if (NuFParGetWord(parser) != 0) {
        effect->sound_id = (i16)GetSfxId(parser->word_buf);
      }
    } else if (NuStrICmp(parser->word_buf, "sfx_2d") == 0) {
      effect->flags &= ~0x8000;
    } else if (NuStrICmp(parser->word_buf, "volume") == 0) {
      effect->minimum = NuFabs(NuFParGetFloat(parser));
      effect->flags |= 0x10000;
    } else if (NuStrICmp(parser->word_buf, "surfaces") == 0) {
      if (NuFParGetWord(parser) != 0 &&
          NuStrICmp(parser->word_buf, "non_solid") == 0) {
        effect->surfaces = ~g_unkaca1e8;
      }
    } else if (NuStrICmp(parser->word_buf, "at_ter_surface") == 0) {
      effect->flags |= 0x2000;
    } else if (NuStrICmp(parser->word_buf, "at_obj_bottom") == 0) {
      effect->flags |= 0x1000;
    } else if (NuStrICmp(parser->word_buf, "at_locator_average") == 0) {
      effect->flags |= 0x800;
    } else if (NuStrICmp(parser->word_buf, "at_ter_layer") == 0) {
      effect->flags |= 0x4000;
    } else if (NuStrICmp(parser->word_buf, "min_mode") == 0) {
      if (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "xz_speed") == 0) {
          effect->flags |= 0x40000;
        } else if (NuStrICmp(parser->word_buf, "xyz_speed") == 0) {
          effect->flags |= 0x100000;
        }
      }
    } else if (NuStrICmp(parser->word_buf, "max_mode") == 0) {
      if (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "xz_speed") == 0) {
          effect->flags |= 0x80000;
        } else if (NuStrICmp(parser->word_buf, "xyz_speed") == 0) {
          effect->flags |= 0x200000;
        }
      }
    } else if (NuStrICmp(parser->word_buf, "min_val") == 0) {
      effect->minimum = NuFParGetFloat(parser);
    } else if (NuStrICmp(parser->word_buf, "max_val") == 0) {
      effect->maximum = NuFParGetFloat(parser);
    } else if (NuStrICmp(parser->word_buf, "at_obj_speed") == 0) {
      effect->flags |= 0x400000;
    } else if (NuStrICmp(parser->word_buf, "left_footprint") == 0 ||
               NuStrICmp(parser->word_buf, "left_footstep") == 0 ||
               NuStrICmp(parser->word_buf, "footstep") == 0) {
      effect->flags |= 0x1000000;
    } else if (NuStrICmp(parser->word_buf, "right_footprint") == 0 ||
               NuStrICmp(parser->word_buf, "right_footstep") == 0) {
      effect->flags |= 0x2000000;
    } else if (NuStrICmp(parser->word_buf, "use_locator_matrix") == 0) {
      effect->flags |= 0x4000000;
    } else if (NuStrICmp(parser->word_buf, "bits_on") == 0) {
      while (NuFParGetWord(parser) != 0) {
        const u32 bit = NuAToI(parser->word_buf);
        if (bit <= 7) {
          effect->bits_on |= 1 << bit;
        }
      }
    } else if (NuStrICmp(parser->word_buf, "bits_off") == 0) {
      while (NuFParGetWord(parser) != 0) {
        const u32 bit = NuAToI(parser->word_buf);
        if (bit <= 7) {
          effect->bits_off |= 1 << bit;
        }
      }
    } else if (NuStrICmp(parser->word_buf, "hair_layer_on") == 0) {
      effect->flags |= 0x10000000;
    } else if (NuStrICmp(parser->word_buf, "hair_layer_off") == 0) {
      effect->flags |= 0x20000000;
    } else if (NuStrICmp(parser->word_buf, "hat_layer_off") == 0) {
      effect->flags |= 0x40000000;
    } else if (NuStrICmp(parser->word_buf, "effect_end") == 0) {
      ++*effect_count;
      break;
    }
  }
}

struct CCEntry00621e10 {
  char *name;
  i32 f4;
  i16 f8;
  u8 fa;
  u8 fb;
  u8 fc;
  u8 fd;
  u8 fe;
  u8 ff;
  f32 f10;
  f32 f14;
  f32 f18;
  f32 f1c;
  f32 f20;
  u8 f24;
  u8 f25;
  u8 f26;
  u8 f27;
};
struct CCList00621e10 {
  char pad0[0x10];
  CCEntry00621e10 *entries;
  u16 count;
};
struct CCTab00621e10 {
  i32 f0;
  u32 flags;
};
extern CCTab00621e10 *g_unk00942cb0;
struct CCCharacter_s;
extern CCCharacter_s *g_unk00acb860;
extern CCEntry00621e10 *g_unk00acb870;
extern u32 g_unk00acb874;
extern i32 g_unk00acb87c;
extern u16 g_unk00acb888;
extern i32 *g_unk00acb88c;
extern char g_unk00acb894[][32];

#define CCL ((CCList00621e10 *)g_unk00acb860)
static __inline CCEntry00621e10 *CCEntries00621e10() {
  if (CCL != 0)
    return CCL->entries;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00621e10
static void FUN_00621e10(CCEntry00621e10 *src, char *name) {
  g_unk00942cb0[*(i16 *)((char *)src + 8)].flags |= 0x40000;
  if (g_unk00acb874 & 0x40) {
    g_unk00acb87c += NuStrLen(name) + 1;
    NuStrCpy(g_unk00acb894[g_unk00acb888], name);
    CCEntry00621e10 *dst;
    if (CCL != 0)
      dst = CCL->entries + g_unk00acb888;
    else
      dst = g_unk00acb870 + g_unk00acb888;
    *dst = *src;
    g_unk00acb888++;
    *g_unk00acb88c += 0x28;
  } else if (CCL != 0 && CCEntries00621e10() != 0) {
    i32 i;
    for (i = 0; CCL->entries[i].name != 0; i++)
      if (NuStrICmp(CCL->entries[i].name, name) == 0)
        break;
    if (i < CCL->count && CCL->entries[i].name != 0) {
      CCEntry00621e10 *d = &CCL->entries[i];
      d->f4 = src->f4;
      d->fc = src->fc;
      d->fd = src->fd;
      d->f10 = src->f10;
      d->f14 = src->f14;
      d->fe = src->fe;
      d->f18 = src->f18;
      d->ff = src->ff;
      d->f1c = src->f1c;
      d->f20 = src->f20;
      d->f24 = src->f24;
      d->f25 = src->f25;
      d->f26 = src->f26;
      d->f27 = src->f27;
      d->fb = src->fb;
      d->fa = src->fa;
    }
  }
}

#undef CCL

// FUNCTION: LEGOBATMAN 0x00621f90
static f32 CC_get_abs_byte_float(NUFPAR *parser) {
  f32 f = NuFParGetFloat(parser);
  f32 v;
  *(u32 *)&v = *(u32 *)&f & 0x7fffffff;
  if ((i32)v > 255) {
    v = 0.0f;
  }
  return v;
}

#include "../nu2api/nucore/numem.h"
// GLOBAL: LEGOBATMAN 0x00acb878
extern i32 g_unk00acb878;
// GLOBAL: LEGOBATMAN 0x00acb880
extern void *g_unk00acb880;
// GLOBAL: LEGOBATMAN 0x00acb884
extern i16 g_unk00acb884;
#define W (parser->word_buf)

// GLOBAL: LEGOBATMAN 0x00acd758
extern i32 g_unk00acd758;
// GLOBAL: LEGOBATMAN 0x00acd75c
extern i32 g_unk00acd75c;
// GLOBAL: LEGOBATMAN 0x00acd764
extern i32 g_unk00acd764;
// GLOBAL: LEGOBATMAN 0x00963fe8
extern i32 g_unk00963fe8;

// Stand-ins for the empty 0x00620780 and 0x00620790 as seen with arguments:
// calls that survive with both arguments pushed fit an empty (...) function.
static void CharConfigLimitDiagnostic(...) {}
static void CharConfigWordDiagnostic(...) {}
i32 ActionFromName(char *name);
u32 ParseAnimStance(char *name, i32 alternate);

// FUNCTION: LEGOBATMAN 0x00621fd0
void FUN_00621fd0(NUFPAR *parser) {
  char name[0x20];
  u32 st;
  i32 n;

  if (g_unk00acb888 >= 0xf6) {
    CharConfigLimitDiagnostic(
        0xf6,
        g_unk00acb860 != 0 ? *(char **)((char *)g_unk00acb860 + 0xc) : "NULL");
    return;
  }
  if (NuFParGetWord(parser) == 0)
    return;
  n = NuStrLen(parser->word_buf);
  if (n > g_unk00acd758)
    g_unk00acd758 = n;
  g_unk00acd75c++;
  if (n >= 0x20) {
    CharConfigWordDiagnostic(parser->word_buf, 0x20);
    g_unk00acd764++;
    NuMemCpy(name, parser->word_buf, n + 1);
  } else {
    NuStrLwr(name, parser->word_buf);
  }
  CCEntry00621e10 e = {0};
  e.f8 = -1;
  e.f4 = 6;
  if (g_unk00acb874 & 1) {
    e.f4 |= 8;
  }
  e.fe = 0x1e;
  e.fa = 0xff;
  e.f10 = 0.2f;
  e.f14 = 0.2f;
  while (NuFParGetLine(parser) != 0) {
    if (NuFParGetWord(parser) == 0)
      continue;
    if (NuStrICmp(W, "action") == 0) {
      if (NuFParGetWord(parser) != 0) {
        e.f8 = ActionFromName(W);
      }
      if (e.f8 == -1)
        return;
      continue;
    } else if (NuStrICmp(W, "bsa") == 0) {
      if (NuFParGetWord(parser) == 0)
        continue;
      if (NuStrICmp(W, "on") == 0)
        e.f4 |= 8;
      else if (NuStrICmp(W, "off") == 0)
        e.f4 &= ~8;
      else
        continue;
    } else if (NuStrICmp(W, "cycle") == 0) {
      if (NuFParGetWord(parser) == 0)
        continue;
      if (NuStrICmp(W, "on") == 0)
        e.f4 |= 2;
      else if (NuStrICmp(W, "off") == 0)
        e.f4 &= ~2;
      else
        continue;
    } else if (NuStrICmp(W, "type") == 0) {
      if (NuFParGetWord(parser) == 0)
        continue;
      if (NuStrICmp(W, "idle") == 0)
        e.f4 |= 0x10;
      else
        e.f4 &= ~0x10;
    } else if (NuStrICmp(W, "fpsec") == 0) {
      n = NuFParGetInt(parser);
      if (n < -127)
        n = -127;
      else if (n > 127)
        n = 127;
      e.fe = n;
      continue;
    } else if (NuStrICmp(W, "blend_in") == 0) {
      e.f10 = NuFParGetFloat(parser);
      continue;
    } else if (NuStrICmp(W, "blend_out") == 0) {
      e.f14 = NuFParGetFloat(parser);
      continue;
    } else if (NuStrICmp(W, "speedmul_speed") == 0) {
      e.f18 = NuFParGetFloat(parser);
      continue;
    } else if (NuStrICmp(W, "speedmul_maxfps") == 0) {
      n = NuFParGetInt(parser);
      if (n < -127)
        n = -127;
      else if (n > 127)
        n = 127;
      e.ff = n;
      continue;
    } else if (NuStrICmp(W, "translate") == 0) {
      ParseFlagOnOff((FlagTarget *)&e, 0x20, parser);
      continue;
    } else if (NuStrICmp(W, "can_play_backwards") == 0) {
      ParseFlagOnOff((FlagTarget *)&e, 0x80, parser);
      continue;
    } else if (NuStrICmp(W, "footsteps") == 0) {
      e.f4 |= 0x100;
      while (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(W, "off") == 0) {
          e.f4 &= 0xffffc6ff;
          break;
        } else if (NuStrICmp(W, "4frames") == 0)
          e.f4 |= 0x800;
        else if (NuStrICmp(W, "judder") == 0)
          e.f4 |= 0x1000;
        else if (NuStrICmp(W, "shake") == 0)
          e.f4 |= 0x2000;
      }
    } else if (NuStrICmp(W, "no_headturn") == 0 ||
               NuStrICmp(W, "headturn_off") == 0) {
      e.f4 |= 0x40;
    } else if (NuStrICmp(W, "headturn") == 0) {
      if (NuFParGetWord(parser) != 0 && NuStrICmp(W, "off") == 0)
        e.f4 |= 0x40;
      else
        e.f4 &= ~0x40;
    } else if (NuStrICmp(W, "minreps") == 0) {
      n = NuFParGetInt(parser);
      e.fc = abs(n);
      continue;
    } else if (NuStrICmp(W, "maxreps") == 0) {
      n = NuFParGetInt(parser);
      e.fd = abs(n);
      continue;
    } else if (NuStrICmp(W, "speed") == 0 || NuStrICmp(W, "speed_z") == 0 ||
               NuStrICmp(W, "z_speed") == 0) {
      e.f20 = NuFParGetFloat(parser);
      continue;
    } else if (NuStrICmp(W, "speed_x") == 0 || NuStrICmp(W, "x_speed") == 0) {
      e.f1c = NuFParGetFloat(parser);
      continue;
    } else if (NuStrICmp(W, "frame") == 0 || NuStrICmp(W, "frame1") == 0 ||
               NuStrICmp(W, "frame_hit") == 0) {
      e.f24 = (u8)CC_get_abs_byte_float(parser);
      continue;
    } else if (NuStrICmp(W, "frame2") == 0 || NuStrICmp(W, "frame_end") == 0) {
      e.f25 = (u8)CC_get_abs_byte_float(parser);
      continue;
    } else if (NuStrICmp(W, "frame3") == 0 ||
               NuStrICmp(W, "frame_breakout") == 0 ||
               NuStrICmp(W, "breakout_frame") == 0) {
      e.f26 = (u8)CC_get_abs_byte_float(parser);
      continue;
    } else if (NuStrICmp(W, "frame4") == 0 ||
               NuStrICmp(W, "frame_settle") == 0) {
      e.f27 = (u8)CC_get_abs_byte_float(parser);
      continue;
    } else if (NuStrICmp(W, "frame_stop") == 0 ||
               NuStrICmp(W, "stopframe") == 0 ||
               NuStrICmp(W, "stop_frame") == 0) {
      e.fb = (u8)CC_get_abs_byte_float(parser);
      continue;
    } else if (NuStrICmp(W, "put_items_away") == 0) {
      e.f4 |= 0x100000;
    } else if (NuStrICmp(W, "gun_off") == 0) {
      e.f4 |= 0x100000;
    } else if (NuStrICmp(W, "gun_on") == 0) {
      e.f4 |= 0x200000;
    } else if (NuStrICmp(W, "gun") == 0) {
      if (NuFParGetWord(parser) == 0)
        continue;
      if (NuStrICmp(W, "on") == 0)
        e.f4 |= 0x200000;
      else if (NuStrICmp(W, "off") == 0)
        e.f4 |= 0x100000;
      else
        continue;
    } else if (NuStrICmp(W, "locator") == 0) {
      if (NuFParGetWord(parser) != 0) {
        n = NuAToI(W);
        if ((u32)n <= 0x13)
          e.fa = n;
      }
      continue;
    } else if (NuStrICmp(W, "is_punch") == 0) {
      ParseFlagOnOff((FlagTarget *)&e, 0x400000, parser);
      continue;
    } else if (NuStrICmp(W, "is_kick") == 0) {
      ParseFlagOnOff((FlagTarget *)&e, 0x800000, parser);
      continue;
    } else if (NuStrICmp(W, "is_whip") == 0) {
      ParseFlagOnOff((FlagTarget *)&e, 0x1000000, parser);
      continue;
    } else if (NuStrICmp(W, "extra_character_off") == 0) {
      ParseFlagOnOff((FlagTarget *)&e, 0x2000000, parser);
      continue;
    } else if (NuStrICmp(W, "high") == 0 || NuStrICmp(W, "high_hit") == 0 ||
               NuStrICmp(W, "hit_high") == 0) {
      ParseFlagOnOff((FlagTarget *)&e, 0x4000000, parser);
      continue;
    } else if (NuStrICmp(W, "medium") == 0 || NuStrICmp(W, "medium_hit") == 0 ||
               NuStrICmp(W, "hit_medium") == 0 ||
               NuStrICmp(W, "med_hit") == 0) {
      ParseFlagOnOff((FlagTarget *)&e, 0x8000000, parser);
      continue;
    } else if (NuStrICmp(W, "low") == 0 || NuStrICmp(W, "low_hit") == 0 ||
               NuStrICmp(W, "hit_low") == 0) {
      ParseFlagOnOff((FlagTarget *)&e, 0x10000000, parser);
      continue;
    } else if (NuStrICmp(W, "start_stance") == 0 ||
               NuStrICmp(W, "stance_start") == 0) {
      if (NuFParGetWord(parser) == 0)
        continue;
      st = ParseAnimStance(W, 1);
      if (NuFParGetWord(parser) != 0 && NuStrICmp(W, "off") == 0)
        e.f4 &= ~st;
      else
        e.f4 |= st;
    } else if (NuStrICmp(W, "end_stance") == 0 ||
               NuStrICmp(W, "stance_end") == 0) {
      if (NuFParGetWord(parser) == 0)
        continue;
      st = ParseAnimStance(W, 0);
      if (NuFParGetWord(parser) != 0 && NuStrICmp(W, "off") == 0)
        e.f4 &= ~st;
      else
        e.f4 |= st;
    } else if (NuStrICmp(W, "effect_start") == 0) {
      if ((g_unk00acb874 & 0x80) && (g_unk00acb874 & 0x40)) {
        if (g_unk00acb878 < 0x20) {
          CC_anim_start(parser, &e, g_unk00acb884,
                        (CCEffect006213c0 *)g_unk00acb880, &g_unk00acb878);
        }
      } else {
        while (NuFParGetLine(parser) != 0) {
          if (NuFParGetWord(parser) != 0 && NuStrICmp(W, "effect_end") == 0)
            break;
        }
      }
      continue;
    } else if (NuStrICmp(W, "anim_end") == 0) {
      if (e.f8 == -1)
        return;
      if (g_unk00963fe8 == 0 &&
          ((!(g_unk00acb874 & 2) && e.f8 != ActionFromName("idle")) ||
           g_unk00acb860 == 0))
        e.f4 &= ~8;
      FUN_00621e10(&e, name);
      return;
    }
  }
}

struct AnimIncEntry {
  char name[0x20];
  void *data;
  i32 count;
};
// GLOBAL: LEGOBATMAN 0x00acb858
static i32 g_unk00acb858;
// GLOBAL: LEGOBATMAN 0x00acb886
extern i16 g_unk00acb886;
// GLOBAL: LEGOBATMAN 0x00acd760
static void *g_unk00acd760;

// FUNCTION: LEGOBATMAN 0x00622e80
void FUN_00622e80(NUFPAR *parser) {
  if (g_unk00acb886 == -1 && g_unk00acd760 != 0 && NuFParGetWord(parser) != 0) {
    AnimIncEntry *set = 0;
    i32 i = 0;
    while (i < g_unk00acb858 && set == 0) {
      if (NuStrICmp(parser->word_buf,
                    ((AnimIncEntry **)g_unk00acd760)[i]->name) == 0)
        set = ((AnimIncEntry **)g_unk00acd760)[i];
      else
        i++;
    }
    if (set != 0) {
      for (i32 j = 0; j < set->count; j++) {
        FUN_00621e10(&((CCEntry00621e10 *)set->data)[j],
                     ((CCEntry00621e10 *)set->data)[j].name);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00622f30
static void CC_set_locator(NUFPAR *parser, i8 *locator) {
  if (NuFParGetWord(parser) != 0) {
    i32 value = NuAToI(parser->word_buf);
    if (value >= -1 && value < 20)
      *locator = (i8)value;
  }
}

// FUNCTION: LEGOBATMAN 0x00622f60
void CC_collision_locator(NUFPAR *parser) {
  CC_set_locator(parser, &charconfig.runtime->collision_locator);
}

// FUNCTION: LEGOBATMAN 0x00622fa0
void CC_weapon_locator_1(NUFPAR *parser) {
  CC_set_locator(parser, &charconfig.runtime->weapon_locator[0]);
}

// FUNCTION: LEGOBATMAN 0x00622fe0
void CC_weapon_locator_2(NUFPAR *parser) {
  CC_set_locator(parser, &charconfig.runtime->weapon_locator[1]);
}

// FUNCTION: LEGOBATMAN 0x00623020
void CC_weapon_locator_3(NUFPAR *parser) {
  CC_set_locator(parser, &charconfig.runtime->weapon_locator[2]);
}

// FUNCTION: LEGOBATMAN 0x00623060
void CC_weapon_locator_4(NUFPAR *parser) {
  CC_set_locator(parser, &charconfig.runtime->weapon_locator[3]);
}

// FUNCTION: LEGOBATMAN 0x006230a0
void CC_weapon_shoot_locator_1(NUFPAR *parser) {
  CC_set_locator(parser, &charconfig.runtime->weapon_shoot_locator[0]);
}

// FUNCTION: LEGOBATMAN 0x006230e0
void CC_weapon_shoot_locator_2(NUFPAR *parser) {
  CC_set_locator(parser, &charconfig.runtime->weapon_shoot_locator[1]);
}

// FUNCTION: LEGOBATMAN 0x00623120
void CC_weapon_shoot_locator_3(NUFPAR *parser) {
  CC_set_locator(parser, &charconfig.runtime->weapon_shoot_locator[2]);
}

// FUNCTION: LEGOBATMAN 0x00623160
void CC_weapon_shoot_locator_4(NUFPAR *parser) {
  CC_set_locator(parser, &charconfig.runtime->weapon_shoot_locator[3]);
}

// FUNCTION: LEGOBATMAN 0x006231a0
void CC_shield_locator(NUFPAR *parser) {
  CC_set_locator(parser, &charconfig.runtime->shield_locator);
}

// FUNCTION: LEGOBATMAN 0x006231e0
void CC_throw_locator(NUFPAR *parser) {
  CC_set_locator(parser, &charconfig.runtime->throw_locator);
}

// FUNCTION: LEGOBATMAN 0x00623220
void CC_place_locator(NUFPAR *parser) {
  CC_set_locator(parser, &charconfig.runtime->place_locator);
}

// FUNCTION: LEGOBATMAN 0x00623260
void CC_grapple_gun_locator(NUFPAR *parser) {
  CC_set_locator(parser, &charconfig.runtime->grapple_gun_locator);
}

// FUNCTION: LEGOBATMAN 0x006232a0
void CC_grapple_locator(NUFPAR *parser) {
  CC_set_locator(parser, &charconfig.runtime->grapple_locator[0]);
  CC_set_locator(parser, &charconfig.runtime->grapple_locator[1]);
}

// FUNCTION: LEGOBATMAN 0x00623310
void CC_extra_character_locator(NUFPAR *parser) {
  CC_set_locator(parser, &charconfig.runtime->extra_character_locator);
}

// FUNCTION: LEGOBATMAN 0x00623350
void CC_charplatform_locator(NUFPAR *parser) {
  CC_set_locator(parser, &charconfig.runtime->charplatform_locator);
}

// FUNCTION: LEGOBATMAN 0x00623390
void CC_cable_locator(NUFPAR *parser) {
  CC_set_locator(parser, &charconfig.runtime->cable_locator);
}

// FUNCTION: LEGOBATMAN 0x006233d0
void CC_attracto_count_locator(NUFPAR *parser) {
  CC_set_locator(parser, &charconfig.runtime->attracto_count_locator);
}

// FUNCTION: LEGOBATMAN 0x00623410
void CC_attracto_suck_locator(NUFPAR *parser) {
  CC_set_locator(parser, &charconfig.runtime->attracto_suck_locator);
}

// FUNCTION: LEGOBATMAN 0x00623450
void CC_pivot_locator_1(NUFPAR *parser) {
  CC_set_locator(parser, &charconfig.runtime->pivot_locator_1);
}

// FUNCTION: LEGOBATMAN 0x00623490
void CC_pivot_locator_2(NUFPAR *parser) {
  CC_set_locator(parser, &charconfig.runtime->pivot_locator_2);
}

// FUNCTION: LEGOBATMAN 0x006234d0
void CC_ride_locator(NUFPAR *parser) {
  CC_set_locator(parser, &charconfig.runtime->ride_locator);
}

// FUNCTION: LEGOBATMAN 0x00623510
void CC_poo_locator(NUFPAR *parser) {
  CC_set_locator(parser, &charconfig.runtime->poo_locator);
}

// FUNCTION: LEGOBATMAN 0x00623550
void CC_head_locator(NUFPAR *parser) {
  CC_set_locator(parser, &charconfig.runtime->head_locator);
}

// FUNCTION: LEGOBATMAN 0x00623590
void CC_rocket_locator(NUFPAR *parser) {
  CC_set_locator(parser, &charconfig.runtime->rocket_locator);
}

// FUNCTION: LEGOBATMAN 0x006235d0
void CC_thingy_locator(NUFPAR *parser) {
  CC_set_locator(parser, &charconfig.runtime->thingy_locator);
}

// FUNCTION: LEGOBATMAN 0x00623610
void CC_helmet_locator(NUFPAR *parser) {
  CC_set_locator(parser, &charconfig.runtime->helmet_locator);
}

// FUNCTION: LEGOBATMAN 0x00623650
void CC_hat_locator(NUFPAR *parser) {
  CC_set_locator(parser, &charconfig.runtime->hat_locator);
}

// MATCH-EXCEPTION: the original inlines this reader into both callers with no
// out-of-line copy and without rotating the loop; a static inline function
// leaves a COMDAT in the object, so it is written as a macro.
#define CC_READ_LOCATOR_INDEX(parser, locator)                                 \
  (NuFParGetWord(parser) == 0 ? 0                                              \
                              : (*(locator) = NuAToI((parser)->word_buf), 1))

// FUNCTION: LEGOBATMAN 0x00623690
void CC_shadow_locators(NUFPAR *parser) {
  u32 locator;
  charconfig.runtime->shadow_locators = 0;
  while (CC_READ_LOCATOR_INDEX(parser, &locator)) {
    if (locator <= 19) {
      charconfig.runtime->shadow_locators |= 1u << locator;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006236e0
void CC_thrust_locators(NUFPAR *parser) {
  u32 locator;
  charconfig.runtime->thrust_locators = 0;
  while (CC_READ_LOCATOR_INDEX(parser, &locator)) {
    if (locator <= 19) {
      charconfig.runtime->thrust_locators |= 1u << locator;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00623730
void CC_hand_locators(NUFPAR *parser) {
  for (i32 i = 0; i < 2; i++) {
    charconfig.runtime->hand_locators[i] = -1;
    if (NuFParGetWord(parser) != 0) {
      u32 locator = NuAToI(parser->word_buf);
      if (locator <= 19)
        charconfig.runtime->hand_locators[i] = (i8)locator;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00623790
void CC_debris_locators(NUFPAR *parser) {
  for (i32 i = 0; i < 2; i++) {
    charconfig.runtime->debris_locators[i] = -1;
    if (NuFParGetWord(parser) != 0) {
      u32 locator = NuAToI(parser->word_buf);
      if (locator <= 19)
        charconfig.runtime->debris_locators[i] = (i8)locator;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006237f0
void CC_backpack_locators(NUFPAR *parser) {
  for (i32 i = 0; i < 2; i++) {
    charconfig.runtime->backpack_locators[i] = -1;
    if (NuFParGetWord(parser) != 0) {
      u32 locator = NuAToI(parser->word_buf);
      if (locator <= 19)
        charconfig.runtime->backpack_locators[i] = (i8)locator;
    }
  }
}

i16 DefinedLocators_FindIX(char *name);

f32 NuFParGetFloat(NUFPAR *parser);
f32 Unk00620800(i32 angle);
typedef struct nufpcomjmp_s NUFPCOMJMP;
i32 NuFParPushCom(NUFPAR *parser, NUFPCOMJMP *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParPopCom(NUFPAR *parser);

// GLOBAL: LEGOBATMAN 0x00963fec
extern i32 g_unk00963fec;
// GLOBAL: LEGOBATMAN 0x00963ff0
extern NUFPCOMJMP g_unk00963ff0[];

// parser arrives in esi (static custom convention)
// FUNCTION: LEGOBATMAN 0x00623850
static i32 ParseStreakCol(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "red") == 0)
      return 0;
    if (NuStrICmp(parser->word_buf, "green") == 0)
      return 1;
    if (NuStrICmp(parser->word_buf, "blue") == 0)
      return 2;
    if (NuStrICmp(parser->word_buf, "purple") == 0)
      return 3;
    if (NuStrICmp(parser->word_buf, "orange") == 0)
      return 4;
  }
  return -1;
}

u8 Unk005b2b30(f32 time);

// FUNCTION: LEGOBATMAN 0x00623900
static void CC_set_streak_locators(NUFPAR *parser, i8 *joints, i8 *col,
                                   u8 *time) {
  for (i32 i = 0; i < 2; i++) {
    joints[i] = -1;
    if (NuFParGetWord(parser) != 0) {
      u32 locator = NuAToI(parser->word_buf);
      if (locator <= 19)
        joints[i] = locator;
    }
  }
  while (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "col") == 0 ||
        NuStrICmp(parser->word_buf, "colour") == 0) {
      i32 c = ParseStreakCol(parser);
      if (col != 0)
        *col = c;
    } else if (NuStrICmp(parser->word_buf, "time") == 0) {
      f32 t = NuFParGetFloat(parser);
      if (time != 0)
        *time = Unk005b2b30(t);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006239f0
void CC_streak_1_locators(NUFPAR *parser) {
  CC_set_streak_locators(parser, charconfig.runtime->streak_joints[0],
                         &charconfig.runtime->streak_col[0],
                         &charconfig.runtime->streak_time[0]);
}

// FUNCTION: LEGOBATMAN 0x00623a20
void CC_streak_2_locators(NUFPAR *parser) {
  CC_set_streak_locators(parser, charconfig.runtime->streak_joints[1],
                         &charconfig.runtime->streak_col[1],
                         &charconfig.runtime->streak_time[1]);
}

// FUNCTION: LEGOBATMAN 0x00623a50
void CC_streak_3_locators(NUFPAR *parser) {
  CC_set_streak_locators(parser, charconfig.runtime->streak_joints[2],
                         &charconfig.runtime->streak_col[2],
                         &charconfig.runtime->streak_time[2]);
}

// FUNCTION: LEGOBATMAN 0x00623a80
void CC_streak_4_locators(NUFPAR *parser) {
  CC_set_streak_locators(parser, charconfig.runtime->streak_joints[3],
                         &charconfig.runtime->streak_col[3],
                         &charconfig.runtime->streak_time[3]);
}

// FUNCTION: LEGOBATMAN 0x00623ab0
void CC_headlight_locator(NUFPAR *parser) {
  CC_set_locator(parser,
                 &charconfig.runtime->headlights[g_unk00963fec].locator);
}

// FUNCTION: LEGOBATMAN 0x00623b00
void CC_headlight_colour(NUFPAR *parser) {
  charconfig.runtime->headlights[g_unk00963fec].colour[0] =
      NuFParGetFloat(parser);
  charconfig.runtime->headlights[g_unk00963fec].colour[1] =
      NuFParGetFloat(parser);
  charconfig.runtime->headlights[g_unk00963fec].colour[2] =
      NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00623b60
void CC_headlight_angle(NUFPAR *parser) {
  f32 angle = Unk00620800(0x4000 -
                          (i32)((NuFParGetFloat(parser) * 65536.0f) / -360.0f));
  charconfig.runtime->headlights[g_unk00963fec].angle = angle;
}

// FUNCTION: LEGOBATMAN 0x00623bb0
void CC_headlight_xang(NUFPAR *parser) {
  f32 f = NuFParGetFloat(parser);
  charconfig.runtime->headlights[g_unk00963fec].xang = (u16)(f * 182.04445f);
}

// FUNCTION: LEGOBATMAN 0x00623c10
void CC_headlight_yrot_speed(NUFPAR *parser) {
  f32 f = NuFParGetFloat(parser);
  charconfig.runtime->headlights[g_unk00963fec].yrot_speed =
      (i32)(f * 65536.0f / 360.0f);
}

// FUNCTION: LEGOBATMAN 0x00623c50
void CC_headlight_flash_off_time(NUFPAR *parser) {
  f32 f = NuFParGetFloat(parser);
  if (f > 0.0f)
    charconfig.runtime->headlights[g_unk00963fec].flash_off_time = f;
}

// FUNCTION: LEGOBATMAN 0x00623c90
void CC_headlight_flash_on_time(NUFPAR *parser) {
  f32 f = NuFParGetFloat(parser);
  if (f > 0.0f)
    charconfig.runtime->headlights[g_unk00963fec].flash_on_time = f;
}

// FUNCTION: LEGOBATMAN 0x00623cd0
void CC_headlight_start(NUFPAR *parser) {
  if (parser != 0 && NuFParGetWord(parser) != 0) {
    g_unk00963fec = NuAToI(parser->word_buf) - 1;
    if (g_unk00963fec >= 0 && g_unk00963fec < 2) {
      NuFParPushCom(parser, g_unk00963ff0);
      while (NuFParGetLine(parser)) {
        if (NuFParGetWord(parser)) {
          if (NuStrICmp(parser->word_buf, "}") == 0)
            break;
          NuFParInterpretWord(parser);
        }
      }
      NuFParPopCom(parser);
    }
    g_unk00963fec = -1;
  }
}

// FUNCTION: LEGOBATMAN 0x00623d80
void CC_splat_locators(NUFPAR *parser) {
  charconfig.runtime->splat_locators = 0;
  while (NuFParGetWord(parser) != 0) {
    u32 locator = NuAToI(parser->word_buf);
    if (locator <= 19)
      charconfig.runtime->splat_locators |= 1 << locator;
  }
}

// FUNCTION: LEGOBATMAN 0x00623de0
void CC_define_locator(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    i32 index = DefinedLocators_FindIX(parser->word_buf);
    if (index >= 0 && index < 0x10)
      charconfig.runtime->defined_locators[index] = (i8)NuFParGetInt(parser);
  }
}

// FUNCTION: LEGOBATMAN 0x00623e30
void CC_boost_locator(NUFPAR *parser) {
  CC_set_locator(parser, &charconfig.runtime->boost_locator);
}

// FUNCTION: LEGOBATMAN 0x00623e70
static void CC_set_joint(NUFPAR *parser, i8 *joint) {
  if (NuFParGetWord(parser) != 0) {
    i32 value = NuAToI(parser->word_buf);
    if (value >= 0)
      *joint = (i8)value;
  }
}

// FUNCTION: LEGOBATMAN 0x00623ea0
void CC_head_joint(NUFPAR *parser) {
  CC_set_joint(parser, &charconfig.runtime->head_joint);
}

// FUNCTION: LEGOBATMAN 0x00623ee0
void CC_cloak_joint(NUFPAR *parser) {
  CC_set_joint(parser, &charconfig.runtime->cloak_joint);
}

// FUNCTION: LEGOBATMAN 0x00623f20
void CC_cloak_joint2(NUFPAR *parser) {
  CC_set_joint(parser, &charconfig.runtime->cloak_joint_2);
}

// FUNCTION: LEGOBATMAN 0x00623f60
static void CC_set_sfx(NUFPAR *parser, i16 *sfx) {
  if (NuFParGetWord(parser) != 0)
    *sfx = (i16)GetSfxId(parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00623f90
void CC_sfx_die(NUFPAR *parser) {
  CC_set_sfx(parser, &charconfig.runtime->sfx_die);
}

// FUNCTION: LEGOBATMAN 0x00623fd0
void CC_sfx_hurt(NUFPAR *parser) {
  CC_set_sfx(parser, &charconfig.runtime->sfx_hurt);
}

// FUNCTION: LEGOBATMAN 0x00624010
void CC_sfx_doomed(NUFPAR *parser) {
  CC_set_sfx(parser, &charconfig.runtime->sfx_doomed);
}

// FUNCTION: LEGOBATMAN 0x00624050
void CC_sfx_grunt(NUFPAR *parser) {
  CC_set_sfx(parser, &charconfig.runtime->sfx_grunt);
}

// FUNCTION: LEGOBATMAN 0x00624090
void CC_sfx_engine(NUFPAR *parser) {
  i16 *engine = &charconfig.runtime->sfx_engine;
  if (NuFParGetWord(parser) != 0) {
    *engine = (i16)GetSfxId(parser->word_buf);
  }
  charconfig.runtime->flags &= ~0x20;
  if (NuFParGetWord(parser) != 0 &&
      NuStrICmp(parser->word_buf, "move_only") == 0) {
    charconfig.runtime->flags |= 0x20;
  }
}

// FUNCTION: LEGOBATMAN 0x00624110
void CC_sfx_shoot(NUFPAR *parser) {
  CC_set_sfx(parser, &charconfig.runtime->sfx_shoot);
}

// FUNCTION: LEGOBATMAN 0x00624150
void CC_sfx_footstep(NUFPAR *parser) {
  CC_set_sfx(parser, &charconfig.runtime->sfx_footstep);
}

// FUNCTION: LEGOBATMAN 0x00624190
void CC_sfx_chatter(NUFPAR *parser) {
  CC_set_sfx(parser, &charconfig.runtime->sfx_chatter);
}

// FUNCTION: LEGOBATMAN 0x006241d0
void CC_chatter_delay(NUFPAR *parser) {
  charconfig.runtime->chatter_delay = (u8)NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x006241f0
void CC_sfx_sabre(NUFPAR *parser) {
  CC_set_sfx(parser, &charconfig.runtime->sfx_sabre);
}

// FUNCTION: LEGOBATMAN 0x00624230
void CC_sfx_punch(NUFPAR *parser) {
  CC_set_sfx(parser, &charconfig.runtime->sfx_punch);
}

// FUNCTION: LEGOBATMAN 0x00624270
void CC_sfx_punch_hit(NUFPAR *parser) {
  CC_set_sfx(parser, &charconfig.runtime->sfx_punch_hit);
}

// FUNCTION: LEGOBATMAN 0x006242b0
void CC_sfx_beepbeep(NUFPAR *parser) {
  CC_set_sfx(parser, &charconfig.runtime->sfx_beepbeep);
}

// FUNCTION: LEGOBATMAN 0x006242f0
void CC_sfx_phobia(NUFPAR *parser) {
  CC_set_sfx(parser, &charconfig.runtime->sfx_phobia);
}

// FUNCTION: LEGOBATMAN 0x00624330
void CC_sfx_misc(NUFPAR *parser) {
  i32 index;
  for (index = 0; index < 6; index++) {
    if (charconfig.runtime->sfx_misc[index] == -1)
      break;
  }
  if (index < 6 && NuFParGetWord(parser) != 0)
    charconfig.runtime->sfx_misc[index] = (i16)GetSfxId(parser->word_buf);
  index++;
  if (index < 6)
    charconfig.runtime->sfx_misc[index] = -1;
}

// FUNCTION: LEGOBATMAN 0x006243c0
void CC_sfx_land_normal(NUFPAR *parser) {
  CC_set_sfx(parser, &charconfig.runtime->sfx_land_normal);
}

// FUNCTION: LEGOBATMAN 0x00624400
void CC_sfx_land_lunge(NUFPAR *parser) {
  CC_set_sfx(parser, &charconfig.runtime->sfx_land_lunge);
}

// FUNCTION: LEGOBATMAN 0x00624440
void CC_sfx_land_slam(NUFPAR *parser) {
  CC_set_sfx(parser, &charconfig.runtime->sfx_land_slam);
}

// FUNCTION: LEGOBATMAN 0x00624480
void CC_sfx_land_combatroll(NUFPAR *parser) {
  CC_set_sfx(parser, &charconfig.runtime->sfx_land_combatroll);
}

// FUNCTION: LEGOBATMAN 0x006244c0
void CC_sfx_siren(NUFPAR *parser) {
  CC_set_sfx(parser, &charconfig.runtime->sfx_siren);
}

// One flag word of CHARCONFIG_RUNTIME_s seen as bits (CC_hero and friends
// assign single bits from an on/off keyword).
struct CCBits {
  u32 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
  u32 b8 : 1, b9 : 1, b10 : 1, b11 : 1, b12 : 1, b13 : 1, b14 : 1, b15 : 1;
  u32 b16 : 1, b17 : 1, b18 : 1, b19 : 1, b20 : 1, b21 : 1, b22 : 1, b23 : 1;
  u32 b24 : 1, b25 : 1, b26 : 1, b27 : 1, b28 : 1, b29 : 1, b30 : 1, b31 : 1;
};

// FUNCTION: LEGOBATMAN 0x00624500
void CC_hero(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags148)->b20 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00624550
void CC_villain(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags148)->b21 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x006245a0
void CC_no_collision(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags)->b27 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x006245f0
void CC_no_weapon_check(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags)->b28 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00624640
void CC_smash_vehicle_proximities(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags)->b29 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00624690
void CC_use_awkward_shapes(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags)->b30 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x006246e0
void CC_throw_kill_parts_up(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags)->b31 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

f32 NuFParGetFloat(NUFPAR *parser);

// FUNCTION: LEGOBATMAN 0x00624730
void CC_cloak_up_angle(NUFPAR *parser) {
  charconfig.runtime->cloak_up_angle =
      NuFParGetFloat(parser) * 3.1415927f / 180.0f;
}

// FUNCTION: LEGOBATMAN 0x00624760
void CC_cloak_down_angle(NUFPAR *parser) {
  charconfig.runtime->cloak_down_angle =
      NuFParGetFloat(parser) * 3.1415927f / 180.0f;
}

// FUNCTION: LEGOBATMAN 0x00624790
void CC_viewrange(NUFPAR *parser) {
  charconfig.runtime->viewrange = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x006247b0
void CC_heardistance(NUFPAR *parser) {
  charconfig.runtime->heardistance = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x006247d0
void CC_max_viewheight(NUFPAR *parser) {
  charconfig.runtime->max_viewheight = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x006247f0
void CC_min_viewheight(NUFPAR *parser) {
  charconfig.runtime->min_viewheight = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00624810
void CC_mediumres_swapdist(NUFPAR *parser) {
  charconfig.runtime->mediumres_swapdist = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00624830
void CC_lowres_swapdist(NUFPAR *parser) {
  charconfig.runtime->lowres_swapdist = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00624850
void CC_turn_rate_1(NUFPAR *parser) {
  f32 rate = NuFParGetFloat(parser);
  if (rate > 0.0f) {
    charconfig.runtime->turn_rate_1 = rate;
    charconfig.flags10 |= 0x8;
  }
}

// FUNCTION: LEGOBATMAN 0x00624890
void CC_turn_rate_2(NUFPAR *parser) {
  f32 rate = NuFParGetFloat(parser);
  if (rate > 0.0f) {
    charconfig.runtime->turn_rate_2 = rate;
    charconfig.flags10 |= 0x10;
  }
}

// FUNCTION: LEGOBATMAN 0x006248d0
void CC_banking(NUFPAR *parser) {
  charconfig.runtime->banking = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x006248f0
void CC_banking2(NUFPAR *parser) {
  charconfig.runtime->banking2 = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00624910
void CC_thrust_draw_scale(NUFPAR *parser) {
  charconfig.runtime->thrust_draw_scale = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00624930
void CC_can_be_towed(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags144)->b0 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00624980
void CC_use_special(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags144)->b1 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x006249d0
void CC_get_torpedos(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags144)->b2 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00624a20
void CC_torpedo_target(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags144)->b5 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00624a70
void CC_zap_first(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags144)->b6 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00624ac0
void CC_vehicle_explosion(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags144)->b9 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00624b10
void CC_dragbomb(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags144)->b3 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00624b60
void CC_explode_on_impact(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags144)->b7 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00624bb0
void CC_immune_to_dragbombs(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags144)->b8 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00624c00
void CC_always_check_anims(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags)->b21 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00624c50
static void CC_SetGCDataFlagsj(NUFPAR *parser, u32 flags) {
  charconfig.runtime->gcdata_flags |= flags;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    charconfig.runtime->gcdata_flags &= ~flags;
}

// FUNCTION: LEGOBATMAN 0x00624ca0
void CC_choke(NUFPAR *parser) { CC_SetGCDataFlagsj(parser, 0x2); }

// FUNCTION: LEGOBATMAN 0x00624cf0
void CC_lightning(NUFPAR *parser) { CC_SetGCDataFlagsj(parser, 0x4); }

// FUNCTION: LEGOBATMAN 0x00624d40
void CC_resist_zap(NUFPAR *parser) { CC_SetGCDataFlagsj(parser, 0x4000); }

// FUNCTION: LEGOBATMAN 0x00624d90
void CC_has_no_turn(NUFPAR *parser) { CC_SetGCDataFlagsj(parser, 0x10000); }

// FUNCTION: LEGOBATMAN 0x00624de0
void CC_ghost(NUFPAR *parser) { CC_SetGCDataFlagsj(parser, 0x8000); }

// FUNCTION: LEGOBATMAN 0x00624e30
void CC_speed_up_time(NUFPAR *parser) {
  charconfig.runtime->speed_up_time = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00624e50
void CC_slow_down_time(NUFPAR *parser) {
  charconfig.runtime->slow_down_time = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00624e70
void CC_jump_move_speed_scale(NUFPAR *parser) {
  charconfig.runtime->jump_move_speed_scale = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00624e90
void CC_loop_height(NUFPAR *parser) {
  charconfig.runtime->loop_height = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00624eb0
void CC_no_tiptoe(NUFPAR *parser) { CC_SetGCDataFlagsj(parser, 0x8); }

// FUNCTION: LEGOBATMAN 0x00624f00
void CC_already_got_hat(NUFPAR *parser) { CC_SetGCDataFlagsj(parser, 0x10); }

// FUNCTION: LEGOBATMAN 0x00624f50
void CC_not_got_hat(NUFPAR *parser) {
  charconfig.runtime->gcdata_flags &= ~0x10;
}

// FUNCTION: LEGOBATMAN 0x00624f60
void CC_punch_weapon_out(NUFPAR *parser) { CC_SetGCDataFlagsj(parser, 0x20); }

// FUNCTION: LEGOBATMAN 0x00624fb0
void CC_can_take_over(NUFPAR *parser) { CC_SetGCDataFlagsj(parser, 0x40); }

// FUNCTION: LEGOBATMAN 0x00625000
void CC_turning_circle(NUFPAR *parser) { CC_SetGCDataFlagsj(parser, 0x100); }

// FUNCTION: LEGOBATMAN 0x00625050
void CC_slide_orientation(NUFPAR *parser) { CC_SetGCDataFlagsj(parser, 0x200); }

// FUNCTION: LEGOBATMAN 0x006250a0
void CC_can_use_cable(NUFPAR *parser) { CC_SetGCDataFlagsj(parser, 0x400); }

// FUNCTION: LEGOBATMAN 0x006250f0
void CC_extra_toggle(NUFPAR *parser) { CC_SetGCDataFlagsj(parser, 0x80000000); }

// FUNCTION: LEGOBATMAN 0x00625140
void CC_can_flatten(NUFPAR *parser) { CC_SetGCDataFlagsj(parser, 0x1000); }

// FUNCTION: LEGOBATMAN 0x00625190
void CC_tightrope_walk(NUFPAR *parser) { CC_SetGCDataFlagsj(parser, 0x80000); }

// FUNCTION: LEGOBATMAN 0x006251e0
void CC_car_wheels(NUFPAR *parser) { CC_SetGCDataFlagsj(parser, 0x100000); }

i16 PlayerItemType_FindIXFromName(char *name);

// FUNCTION: LEGOBATMAN 0x00625430
void CC_default_item(NUFPAR *parser) {
  if ((charconfig.flags10 & 0x100) == 0) {
    charconfig.flags10 |= 0x100;
    for (i32 i = 0; i < 5; i++)
      charconfig.runtime->default_items[i] = -1;
  }
  if (NuFParGetWord(parser) != 0) {
    i32 i;
    for (i = 0; i < 5; i++) {
      if (charconfig.runtime->default_items[i] == -1)
        break;
    }
    if (i < 5)
      charconfig.runtime->default_items[i] =
          PlayerItemType_FindIXFromName(parser->word_buf);
  }
}

// FUNCTION: LEGOBATMAN 0x006254c0
void CC_clear_default_items(NUFPAR *parser) {
  charconfig.flags10 |= 0x100;
  for (i32 i = 0; i < 5; i++)
    charconfig.runtime->default_items[i] = -1;
}

// FUNCTION: LEGOBATMAN 0x006254f0
void CC_shield_hit_points(NUFPAR *parser) {
  charconfig.runtime->shield_hit_points = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x00625510
void CC_stop_speed(NUFPAR *parser) {
  charconfig.runtime->stop_speed = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00625530
void CC_idle_speed(NUFPAR *parser) {
  charconfig.runtime->idle_speed = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00625550
void CC_tiptoe_speed(NUFPAR *parser) {
  charconfig.runtime->tiptoe_speed = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00625570
void CC_walk_speed(NUFPAR *parser) {
  charconfig.runtime->walk_speed = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00625590
void CC_run_speed(NUFPAR *parser) {
  charconfig.runtime->run_speed = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x006255b0
void CC_backwards_factor(NUFPAR *parser) {
  charconfig.runtime->backwards_factor = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x006255d0
void CC_air_gravity(NUFPAR *parser) {
  charconfig.runtime->air_gravity = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x006255f0
void CC_jump_speed(NUFPAR *parser) {
  charconfig.runtime->jump_speed = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00625610
void CC_jump_2_speed(NUFPAR *parser) {
  charconfig.runtime->jump_2_speed = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00625630
void CC_acceleration(NUFPAR *parser) {
  charconfig.runtime->acceleration = NuFParGetFloat(parser);
}

// keywords "streak" and "streak_col"
// FUNCTION: LEGOBATMAN 0x00625650
void CC_streak_col(NUFPAR *parser) {
  charconfig.runtime->streak_col[0] = ParseStreakCol(parser);
  charconfig.runtime->streak_col[1] = charconfig.runtime->streak_col[0];
  charconfig.runtime->streak_col[2] = charconfig.runtime->streak_col[0];
  charconfig.runtime->streak_col[3] = charconfig.runtime->streak_col[0];
}

// FUNCTION: LEGOBATMAN 0x006256a0
void CC_hit_points(NUFPAR *parser) {
  charconfig.runtime->hit_points = NuFParGetInt(parser);
}

struct CCCharacter_s {
  i32 name_id;     // 0x00
  u32 model_flags; // 0x04
  u8 pad8[0x16 - 8];
  i16 icon; // 0x16
  u8 pad18[0x2c - 0x18];
  f32 mass;   // 0x2c
  f32 radius; // 0x30
  f32 miny;   // 0x34
  f32 maxy;   // 0x38
  f32 scale;  // 0x3c
};

// saga's charconfig.character; charconfig.runtime follows it.
// GLOBAL: LEGOBATMAN 0x00acb860
extern CCCharacter_s *g_unk00acb860;

// GLOBAL: LEGOBATMAN 0x00acb85c
extern i32 g_unk00acb85c;

i32 LevelObject_FindIndexFromName(char *name);
i32 LevelObject_AddExtra(char *name, i32 kind);

// FUNCTION: LEGOBATMAN 0x00625250
void CC_icon(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    g_unk00acb860->icon = LevelObject_FindIndexFromName(parser->word_buf);
    if (g_unk00acb860->icon == -1 && g_unk00acb85c != 0 &&
        LevelObject_AddExtra(parser->word_buf, 3) != 0) {
      g_unk00acb860->icon = LevelObject_FindIndexFromName(parser->word_buf);
      NuStrCat(parser->word_buf, "1");
      LevelObject_AddExtra(parser->word_buf, 3);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006252e0
void CC_weapon(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    charconfig.runtime->weapon_model =
        LevelObject_FindIndexFromName(parser->word_buf);
    if (charconfig.runtime->weapon_model == -1 && g_unk00acb85c != 0) {
      char name[96];
      i32 kind = 0;
      NuStrCpy(name, parser->word_buf);
      while (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "level_scene") == 0)
          kind = 1;
        else if (NuStrICmp(parser->word_buf, "area_scene") == 0)
          kind = 2;
        else if (NuStrICmp(parser->word_buf, "icon_scene") == 0)
          kind = 3;
        else if (NuStrICmp(parser->word_buf, "vehicle_scene") == 0)
          kind = 5;
      }
      if (LevelObject_AddExtra(name, kind) != 0)
        charconfig.runtime->weapon_model = LevelObject_FindIndexFromName(name);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006256c0
static void CC_SetCDataFlagsj(NUFPAR *parser, u32 flags) {
  g_unk00acb860->model_flags |= flags;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    g_unk00acb860->model_flags &= ~flags;
}

// FUNCTION: LEGOBATMAN 0x00625700
void CC_baddie(NUFPAR *parser) { CC_SetCDataFlagsj(parser, 0x4); }

// FUNCTION: LEGOBATMAN 0x00625740
void CC_jedi(NUFPAR *parser) { CC_SetCDataFlagsj(parser, 0x8); }

// FUNCTION: LEGOBATMAN 0x00625780
void CC_droid(NUFPAR *parser) { CC_SetCDataFlagsj(parser, 0x10); }

// FUNCTION: LEGOBATMAN 0x006257c0
void CC_protocol(NUFPAR *parser) { CC_SetCDataFlagsj(parser, 0x30); }

// FUNCTION: LEGOBATMAN 0x00625800
void CC_astromech(NUFPAR *parser) { CC_SetCDataFlagsj(parser, 0x50); }

// FUNCTION: LEGOBATMAN 0x00625840
void CC_cannon(NUFPAR *parser) { CC_SetGCDataFlagsj(parser, 0x800); }

// FUNCTION: LEGOBATMAN 0x00625890
void CC_bounty_hunter(NUFPAR *parser) { CC_SetCDataFlagsj(parser, 0x1000000); }

// FUNCTION: LEGOBATMAN 0x006258e0
void CC_blaster(NUFPAR *parser) { CC_SetCDataFlagsj(parser, 0x10000080); }

// FUNCTION: LEGOBATMAN 0x00625930
void CC_teleport(NUFPAR *parser) { CC_SetCDataFlagsj(parser, 0x40000); }

// FUNCTION: LEGOBATMAN 0x00625980
void CC_zipup(NUFPAR *parser) { CC_SetCDataFlagsj(parser, 0x100000); }

// FUNCTION: LEGOBATMAN 0x006259d0
void CC_untargetable(NUFPAR *parser) { CC_SetCDataFlagsj(parser, 0x80000); }

// FUNCTION: LEGOBATMAN 0x00625a20
void CC_orientate(NUFPAR *parser) { CC_SetCDataFlagsj(parser, 0x100); }

// FUNCTION: LEGOBATMAN 0x00625a70
void CC_neutral(NUFPAR *parser) { CC_SetCDataFlagsj(parser, 0x200); }

// FUNCTION: LEGOBATMAN 0x00625ac0
void CC_complex_shadow(NUFPAR *parser) { CC_SetCDataFlagsj(parser, 0x10000); }

// FUNCTION: LEGOBATMAN 0x00625b10
void CC_shadow_orientation(NUFPAR *parser) {
  CC_SetGCDataFlagsj(parser, 0x200000);
}

// FUNCTION: LEGOBATMAN 0x00625b60
void CC_can_open_doors(NUFPAR *parser) { CC_SetCDataFlagsj(parser, 0x400); }

// FUNCTION: LEGOBATMAN 0x00625bb0
void CC_non_stick(NUFPAR *parser) { CC_SetCDataFlagsj(parser, 0x800); }

// FUNCTION: LEGOBATMAN 0x00625c00
void CC_can_shoot_offscreen(NUFPAR *parser) {
  CC_SetCDataFlagsj(parser, 0x1000);
}

// FUNCTION: LEGOBATMAN 0x00625c50
void CC_can_fire(NUFPAR *parser) { CC_SetCDataFlagsj(parser, 0x10000000); }

struct WORLDINFO_s;
i32 BoltType_FindIDByName(char *name, struct BTWorld_s *world);

// FUNCTION: LEGOBATMAN 0x00625ca0
void CC_bolt_type(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0)
    charconfig.runtime->bolt_type = BoltType_FindIDByName(parser->word_buf, 0);
  else
    charconfig.runtime->bolt_type = -1;
  charconfig.runtime->bolt_type_2 = charconfig.runtime->bolt_type;
}

// FUNCTION: LEGOBATMAN 0x00625d10
void CC_not_using_item_sys(NUFPAR *parser) {
  charconfig.runtime->flags148 |= 0x80000000;
}

// FUNCTION: LEGOBATMAN 0x00625d20
void CC_minikit(NUFPAR *parser) { CC_SetCDataFlagsj(parser, 0x4000000); }

// FUNCTION: LEGOBATMAN 0x00625d70
void CC_minikit_with_scene(NUFPAR *parser) {
  CC_SetCDataFlagsj(parser, 0x4000000);
  ((CCBits *)&charconfig.runtime->flags144)->b11 =
      g_unk00acb860->model_flags >> 26;
}

// FUNCTION: LEGOBATMAN 0x00625de0
void CC_minikit_noscenewhenplayable(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags144)->b22 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00625e30
void CC_lift_hover(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags144)->b17 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00625e80
void CC_freeze_flash(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags)->b22 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00625ed0
void CC_shoot_turning_circle(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags)->b23 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00625f20
void CC_always_regenerate_hearts(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags)->b25 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00625f70
void CC_always_fast_build(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags150)->b1 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00625fc0
void CC_flatten_die(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags)->b4 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00626010
void CC_can_blend_to_shoot(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags)->b6 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00626060
void CC_can_blend_to_punch(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags)->b7 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x006260b0
void CC_supercounter_character(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags)->b9 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00626100
void CC_critter(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags)->b10 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00626150
void CC_can_poo(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags148)->b11 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x006261a0
void CC_can_super_carry(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags148)->b12 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x006261f0
void CC_can_zap(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags148)->b13 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00626240
void CC_can_electrocute(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags150)->b0 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00626290
void CC_put_weapon_away_on_shoot(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags148)->b14 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x006262e0
void CC_always_stop_to_shoot(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags148)->b15 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00626330
void CC_second_shot_only(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags148)->b16 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00626380
void CC_no_start_punch_sfx(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags148)->b17 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x006263d0
void CC_single_jump_slam(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags148)->b18 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00626420
void CC_dont_draw_rider(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags148)->b19 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00626470
void CC_shoot_backwards(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags148)->b22 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x006264c0
void CC_glide_anytime(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags144)->b18 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00626510
void CC_can_communicate(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags144)->b19 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00626560
void CC_immune_to_magnets(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags144)->b20 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x006265b0
void CC_immune_to_forcepush(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags144)->b21 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00626600
void CC_cannot_kill(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags144)->b23 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00626650
void CC_wait_for_weapon_in_out(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags144)->b24 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x006266a0
void CC_double_jump_hover(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags144)->b25 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x006266f0
void CC_no_category(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags144)->b26 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00626740
void CC_no_force(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags144)->b27 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00626790
void CC_white_flash(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags144)->b28 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x006267e0
void CC_buck_rider(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags144)->b29 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00626830
void CC_die_usecurrentlayers(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags144)->b30 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00626880
void CC_no_weapon_draw(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags148)->b1 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x006268d0
void CC_no_jump_fire(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags148)->b2 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00626920
void CC_hover_over_mud(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags148)->b3 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00626970
void CC_toggle_if_not_in_collection(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags148)->b4 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x006269c0
void CC_toggle_if_in_minikit_bonus(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags148)->b5 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00626a10
void CC_deflect_bolts_in_minikit_bonus(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags148)->b6 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00626a60
void CC_has_grapple(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags148)->b7 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00626ab0
void CC_hover_wings(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags148)->b8 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00626b00
void CC_has_whip(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags148)->b9 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00626b50
void CC_can_scream(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags148)->b23 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00626ba0
void CC_fight_sequential(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags)->b16 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00626bf0
void CC_helicopter(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags)->b15 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00626c40
void CC_super_turn(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags)->b26 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00626c90
void CC_respawn(NUFPAR *parser) { CC_SetCDataFlagsj(parser, 0x8000000); }

// FUNCTION: LEGOBATMAN 0x00626ce0
void CC_vehicle(NUFPAR *parser) {
  CC_SetCDataFlagsj(parser, 0x2000);
  charconfig.runtime->flags148 |= 0x80000000;
}

// FUNCTION: LEGOBATMAN 0x00626d40
void CC_floating_vehicle(NUFPAR *parser) {
  CC_SetCDataFlagsj(parser, 0x2000);
  ((CCBits *)&charconfig.runtime->flags)->b13 =
      g_unk00acb860->model_flags >> 13;
}

// FUNCTION: LEGOBATMAN 0x00626db0
void CC_flying_vehicle(NUFPAR *parser) {
  CC_SetCDataFlagsj(parser, 0x2000);
  ((CCBits *)&charconfig.runtime->flags)->b14 =
      g_unk00acb860->model_flags >> 13;
}

// FUNCTION: LEGOBATMAN 0x00626e20
void CC_only_active_when_taken_over(NUFPAR *parser) {
  CC_SetCDataFlagsj(parser, 0x20000000);
}

// FUNCTION: LEGOBATMAN 0x00626e70
void CC_beast(NUFPAR *parser) { CC_SetCDataFlagsj(parser, 0x40000000); }

// FUNCTION: LEGOBATMAN 0x00626ec0
void CC_prefers_brawling(NUFPAR *parser) {
  CC_SetCDataFlagsj(parser, 0x80000000);
}

// FUNCTION: LEGOBATMAN 0x00626f10
void CC_dontpush(NUFPAR *parser) { CC_SetCDataFlagsj(parser, 0x4000); }

// FUNCTION: LEGOBATMAN 0x00626f60
void CC_dont_move_out_of_way(NUFPAR *parser) {
  CC_SetGCDataFlagsj(parser, 0x2000);
}

// FUNCTION: LEGOBATMAN 0x00626fb0
void CC_dontmove(NUFPAR *parser) { CC_SetGCDataFlagsj(parser, 0x80); }

// FUNCTION: LEGOBATMAN 0x00627000
void CC_jetpack(NUFPAR *parser) { CC_SetCDataFlagsj(parser, 0x8000); }

// FUNCTION: LEGOBATMAN 0x00627050
void CC_oldheadmovement(NUFPAR *parser) { CC_SetCDataFlagsj(parser, 0x20000); }

// FUNCTION: LEGOBATMAN 0x006270a0
void CC_atatheadmovement(NUFPAR *parser) {
  charconfig.runtime->flags148 |= 0x400;
}

// FUNCTION: LEGOBATMAN 0x006270b0
void CC_cannotbigjump(NUFPAR *parser) { CC_SetCDataFlagsj(parser, 0x200000); }

// FUNCTION: LEGOBATMAN 0x00627100
void CC_no_offpath_teleport(NUFPAR *parser) {
  CC_SetCDataFlagsj(parser, 0x400000);
}

// FUNCTION: LEGOBATMAN 0x00627150
void CC_no_kill_parts(NUFPAR *parser) { CC_SetCDataFlagsj(parser, 0x2000000); }

// FUNCTION: LEGOBATMAN 0x006271a0
void CC_high_jump(NUFPAR *parser) { CC_SetGCDataFlagsj(parser, 0x400000); }

// FUNCTION: LEGOBATMAN 0x006271f0
void CC_super_strength(NUFPAR *parser) { CC_SetGCDataFlagsj(parser, 0x800000); }

struct TRANSFORMATRONTYPE_s {
  char *name;
  u32 pad4;
};

// GLOBAL: LEGOBATMAN 0x00ac73b8
extern TRANSFORMATRONTYPE_s *g_unk00ac73b8;

// FUNCTION: LEGOBATMAN 0x00627240
void CC_transformatron(NUFPAR *parser) {
  charconfig.runtime->gcdata_flags |= 0x1000000;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    charconfig.runtime->gcdata_flags &= ~0x1000000;
  charconfig.runtime->transformatron_type = 0;
  if (g_unk00ac73b8 != 0 && parser->word_buf[0] != '\0') {
    for (i32 i = 0; g_unk00ac73b8[i].name != 0; i++) {
      if (NuStrICmp(parser->word_buf, g_unk00ac73b8[i].name) == 0) {
        charconfig.runtime->transformatron_type = i + 1;
        return;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00627300
void CC_bypass_security(NUFPAR *parser) {
  CC_SetGCDataFlagsj(parser, 0x2000000);
}

// FUNCTION: LEGOBATMAN 0x00627350
void CC_techno(NUFPAR *parser) { CC_SetGCDataFlagsj(parser, 0x1); }

// FUNCTION: LEGOBATMAN 0x006273a0
void CC_hazard_protection(NUFPAR *parser) {
  CC_SetGCDataFlagsj(parser, 0x4000000);
}

// FUNCTION: LEGOBATMAN 0x006273f0
void CC_wall_jump(NUFPAR *parser) { CC_SetGCDataFlagsj(parser, 0x8000000); }

// FUNCTION: LEGOBATMAN 0x00627440
void CC_got_batarang(NUFPAR *parser) { CC_SetGCDataFlagsj(parser, 0x20000000); }

// FUNCTION: LEGOBATMAN 0x00627490
void CC_tightrope_tilt(NUFPAR *parser) {
  CC_SetGCDataFlagsj(parser, 0x10000000);
}

// FUNCTION: LEGOBATMAN 0x006277d0
void CC_blobshadow_alpha(NUFPAR *parser) {
  charconfig.runtime->blobshadow_alpha = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x00627870
void CC_hover_height(NUFPAR *parser) {
  charconfig.runtime->hover_height = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x006278d0
void CC_maxheadturn(NUFPAR *parser) {
  charconfig.runtime->maxheadturn =
      NuFParGetFloat(parser) * 3.1415927f / 180.0f;
}

// FUNCTION: LEGOBATMAN 0x00627900
void CC_maxheadtilt(NUFPAR *parser) {
  charconfig.runtime->maxheadtilt =
      NuFParGetFloat(parser) * 3.1415927f / 180.0f;
}

// FUNCTION: LEGOBATMAN 0x00627930
void CC_headrotrate(NUFPAR *parser) {
  charconfig.runtime->headrotrate =
      NuFParGetFloat(parser) * 3.1415927f / 180.0f;
}

// FUNCTION: LEGOBATMAN 0x006274e0
void CC_combat_roll(NUFPAR *parser) {
  charconfig.runtime->gcdata_flags |= 0x40000000;
  charconfig.runtime->flags144 &= ~0x80000000;
  charconfig.runtime->flags148 &= ~1;
  while (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "off") == 0)
      charconfig.runtime->gcdata_flags &= ~0x40000000;
    else if (NuStrICmp(parser->word_buf, "can_get_up") == 0)
      charconfig.runtime->flags144 |= 0x80000000;
    else if (NuStrICmp(parser->word_buf, "can_direct_land") == 0)
      charconfig.runtime->flags148 |= 1;
  }
}

// FUNCTION: LEGOBATMAN 0x006275b0
void CC_only_animate_when_taken_over(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags)->b19 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00627600
void CC_has_scene_element(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags144)->b10 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00627650
void CC_dont_turn(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags144)->b12 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x006276a0
void CC_wheelie(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags)->b3 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x006276f0
void CC_no_jump(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags144)->b13 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00627740
void CC_no_shoot(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags144)->b14 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00627960
void CC_coin_value(NUFPAR *parser) {
  i32 value = NuFParGetInt(parser);
  if (value > 10000)
    value = 10000;
  else if (value < 0)
    value = 0;
  charconfig.runtime->coin_value = (value / 10) * 10;
}

float NuAToF(const char *s);

// FUNCTION: LEGOBATMAN 0x006279b0
static void CC_set_timebaseupdatei(NUFPAR *parser, i32 index) {
  if (NuFParGetWord(parser) != 0) {
    f32 distance = NuAToF(parser->word_buf);
    if (NuFParGetWord(parser) != 0) {
      i32 frames = NuAToI(parser->word_buf);
      charconfig.runtime->ai_update_distance[index] = distance;
      charconfig.runtime->ai_update_interval[index] = frames;
      charconfig.flags10 |= 0x20;
    }
  }
}

// All four pass slot 0 in the shipped code.
// FUNCTION: LEGOBATMAN 0x00627a20
void CC_set_timebaseupdate1(NUFPAR *parser) {
  CC_set_timebaseupdatei(parser, 0);
}

// FUNCTION: LEGOBATMAN 0x00627a30
void CC_set_timebaseupdate2(NUFPAR *parser) {
  CC_set_timebaseupdatei(parser, 0);
}

// FUNCTION: LEGOBATMAN 0x00627a40
void CC_set_timebaseupdate3(NUFPAR *parser) {
  CC_set_timebaseupdatei(parser, 0);
}

// FUNCTION: LEGOBATMAN 0x00627a50
void CC_set_timebaseupdate4(NUFPAR *parser) {
  CC_set_timebaseupdatei(parser, 0);
}

i32 ActionFromName(char *name);

// FUNCTION: LEGOBATMAN 0x00627a60
void CC_rider_action(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0)
    charconfig.runtime->rider_action = ActionFromName(parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00627a90
void CC_dance_action(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0)
    charconfig.runtime->dance_action = ActionFromName(parser->word_buf);
}

// GLOBAL: LEGOBATMAN 0x00acd770
extern u8 (*g_unk00acd770)(char *name);

// FUNCTION: LEGOBATMAN 0x00627ac0
void CC_phobia(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0 && g_unk00acd770 != 0) {
    u8 phobia = g_unk00acd770(parser->word_buf);
    if (phobia != 0) {
      if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
        charconfig.runtime->phobias &= ~phobia;
      else
        charconfig.runtime->phobias |= phobia;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00627b40
void CC_DeflectBolts(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags148)->b24 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00627b90
void CC_HoseLocators(NUFPAR *parser) {
  i32 i;
  for (i = 0; i < 4; i++) {
    if (NuFParGetWord(parser) == 0)
      break;
    i32 locator = NuAToI(parser->word_buf);
    if ((u32)locator > 19)
      break;
    charconfig.runtime->hose_locators[i] = locator;
  }
  for (; i < 4; i++)
    charconfig.runtime->hose_locators[i] = -1;
}

// FUNCTION: LEGOBATMAN 0x00627c00
void CC_DieAir_PunchChance(NUFPAR *parser) {
  charconfig.runtime->die_air_punch_chance = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00627c20
void CC_NeedsPaddling(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags148)->b25 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00627c70
void CC_CanMindControl(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags148)->b26 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00627cc0
void CC_grabber_control(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags148)->b27 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00627d10
void CC_float_high(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags148)->b28 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00627d60
void CC_use_turnmul(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags)->b0 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00627db0
void CC_dont_trigger_vehicle_proximity(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags)->b1 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00627e00
void CC_wall_shuffle_face_wall(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags)->b2 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00628270
void CC_detonator_type(NUFPAR *parser) {
  charconfig.runtime->detonator_type = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x00628290
void CC_swimmer(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags148)->b30 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x006282e0
void CC_diver(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags144)->b4 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00628330
void CC_move_on_rails(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags148)->b29 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00628380
void CC_deactivate_backtonormal(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags)->b11 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x006283d0
void CC_ai_terrain_awkwardshape(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags)->b12 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00628420
void CC_batarang_target(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags)->b17 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00628470
void CC_can_scare(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags)->b18 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x006284c0
void CC_cannot_freeze(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags)->b20 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00628510
void CC_sfx_glide_is_brolly(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags)->b24 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00628560
void CC_backpack_layer(NUFPAR *parser) {
  i32 i;
  for (i = 0; i < 4; i++) {
    if (NuFParGetWord(parser) == 0)
      break;
    i32 layer = NuAToI(parser->word_buf);
    if ((u32)layer > 31)
      break;
    charconfig.runtime->backpack_layers[i] = layer;
  }
  // The shipped code clears the hose locators here, not the layers.
  for (; i < 4; i++)
    charconfig.runtime->hose_locators[i] = -1;
}

struct AnimIncSlot {
  char *name;
  char pad4[0x24];
};
// GLOBAL: LEGOBATMAN 0x00acb890
extern VARIPTR *g_unk00acb890;
// GLOBAL: LEGOBATMAN 0x00aa0568
extern char ConfigBuffer[];
NUFPAR *NuFParCreate(char *filename);
void NuFParDestroy(NUFPAR *parser);
NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 buffer_size);
extern "C" i32 NuFileLoadBuffer(char *filepath, void *buf, i32 buf_size);
i32 Text_StripComments(char *text, char *dest, i32 separators);
void FUN_00621fd0(NUFPAR *parser);
extern "C" void *memset(void *dst, int c, size_t n);
extern "C" void *memcpy(void *dst, const void *src, size_t n);
#pragma intrinsic(memcpy)

// STUB: LEGOBATMAN 0x006285d0
void AnimInclude_Init(char *filename, VARIPTR *mem, VARIPTR *mem2) {
  char names[0x31][0x20];
  char path[0x60];
  AnimIncEntry list[0x30];
  void *ptrs[0x30];
  mem->addr = (mem->addr + 3) & ~3;
  g_unk00acd760 = 0;
  g_unk00acb858 = 0;
  if (filename == 0) {
    return;
  }
  i32 n = 0;
  NUFPAR *fp = NuFParCreate(filename);
  if (fp == 0) {
    return;
  }
  while (NuFParGetLine(fp)) {
    if (n >= 0x30) {
      break;
    }
    if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 0x20) {
      NuStrCpy(names[n], fp->word_buf);
      n++;
    }
  }
  NuFParDestroy(fp);
  if (n < 1) {
    return;
  }
  names[n][0] = 0;
  i32 k = 0;
  while (names[k][0] != 0) {
    NuStrCpy(path, "chars\\");
    NuStrCat(path, names[k]);
    i32 len = NuFileLoadBuffer(path, ConfigBuffer, 0x10000);
    if (len > 0) {
      ConfigBuffer[len] = 0;
      if (Text_StripComments(ConfigBuffer, ConfigBuffer, 1) > 0) {
        AnimIncEntry *e = &list[g_unk00acb858];
        NuStrCpy(e->name, names[k]);
        mem->addr = (mem->addr + 3) & ~3;
        list[g_unk00acb858].data = mem->void_ptr;
        list[g_unk00acb858].count = 0;
        memset(&g_unk00acb860, 0, 0x1ef4);
        g_unk00acb874 = (g_unk00acb874 & ~2) | 0x41;
        g_unk00acb888 = 0;
        g_unk00acb870 = (CCEntry00621e10 *)list[g_unk00acb858].data;
        g_unk00acb88c = (i32 *)mem;
        g_unk00acb890 = mem2;
        g_unk00acb886 = 0xffff;
        NUFPAR *sub = NuFParCreateMem("animinclude", ConfigBuffer, 0xffff);
        if (sub != 0) {
          while (NuFParGetLine(sub)) {
            if (NuFParGetWord(sub) &&
                NuStrICmp(sub->word_buf, "anim_start") == 0) {
              FUN_00621fd0(sub);
            }
          }
          NuFParDestroy(sub);
          if (g_unk00acb888 > 0) {
            for (i32 j = 0; j < g_unk00acb888; j++) {
              NuStrCpy(mem->char_ptr, g_unk00acb894[j]);
              ((AnimIncSlot *)list[g_unk00acb858].data)[j].name = mem->char_ptr;
              mem->addr +=
                  NuStrLen(((AnimIncSlot *)list[g_unk00acb858].data)[j].name) +
                  1;
            }
            list[g_unk00acb858].count = g_unk00acb888;
            g_unk00acb858++;
          }
        }
      }
    }
    k++;
  }
  if (g_unk00acb858 > 0) {
    mem->addr = (mem->addr + 3) & ~3;
    for (i32 i = 0; i < g_unk00acb858; i++) {
      ptrs[i] = mem->void_ptr;
      NuMemCpy(mem->void_ptr, &list[i], 0x28);
      mem->addr += 0x28;
    }
    g_unk00acd760 = mem->void_ptr;
    memcpy(mem->void_ptr, ptrs, g_unk00acb858 * 4);
    mem->addr += g_unk00acb858 * 4;
  }
}

extern CHARCONFIG_RUNTIME_s *g_unk00acb82c;

#include <stddef.h>

static f32 CharConfigFdiv(f32 a, f32 b) {
  if (a == 0.0f || b == 0.0f) {
    return 0.0f;
  }
  return a / b;
}

// from saga-pc legoapi/charconfig.cpp
// FUNCTION: LEGOBATMAN 0x00628970
void CharConfig_CalculateJumpStats(float jump_speed, float gravity,
                                   float *duration, float *height) {
  f32 ascent_time = CharConfigFdiv(0.0f - jump_speed, gravity);
  if (duration != NULL) {
    *duration = ascent_time * 2.0f;
  }
  if (height != NULL) {
    *height =
        jump_speed * ascent_time + gravity * 0.5 * ascent_time * ascent_time;
  }
}

// FUNCTION: LEGOBATMAN 0x006289f0
void CharConfig_SetGCDataFlagsOnAll(u32 flags) {
  for (i32 i = 0; i < CHARCOUNT; i++)
    g_unk00acb82c[i].gcdata_flags |= flags;
}

// FUNCTION: LEGOBATMAN 0x00628a30
void CharConfig_ClearGCDataFlagsOnAll(u32 flags) {
  for (i32 i = 0; i < CHARCOUNT; i++)
    g_unk00acb82c[i].gcdata_flags &= ~flags;
}

struct CCAnim00628a70 {
  char *name; // 0x00
  u8 pad4[4];
  i16 action_id; // 0x08
  u8 pada[0x28 - 0xa];
};

// No byte arrays here: /GS would move the array of these up beside the cookie.
struct CCEffect00628a70 {
  i16 character_id; // 0x00
  i16 f2;
  i32 f4[10];
};

struct CCData00628a70 {
  u8 pad0[4];
  u32 model_flags; // 0x04
  u8 pad8[0x10 - 8];
  CCAnim00628a70 *animations; // 0x10
  u16 animation_count;        // 0x14
  u8 pad16[0x24 - 0x16];
  CHARCONFIG_RUNTIME_s *runtime; // 0x24
  CCEffect00628a70 *effects;     // 0x28
  u8 pad2c[0x48 - 0x2c];
};

struct CCRuntime00628a70 {
  u8 pad0[8];
  i8 *layer_lookup; // 0x08
  char *names;      // 0x0c
  i32 name_count;   // 0x10
};

// The parser state at 0x00acb860.
struct CCState00628a70 {
  CCData00628a70 *character;     // 0x00
  CHARCONFIG_RUNTIME_s *runtime; // 0x04
  CCLAYER *layer_scratch;        // 0x08
  u8 named_layers;               // 0x0c
  u8 padd[3];
  CCAnim00628a70 *animations; // 0x10
  union {
    u32 flags;
    struct {
      u32 flags_low : 7;
      u32 permanent : 1;
    };
  }; // 0x14
  i32 effect_count; // 0x18
  i32 f1c;
  CCEffect00628a70 *effect_scratch; // 0x20
  i16 character_id;                 // 0x24
  i16 source_id;                    // 0x26
  u16 animation_count;              // 0x28
  u8 pad2a[2];
  VARIPTR *arena;                // 0x2c
  VARIPTR *arena_end;            // 0x30
  char animation_names[246][32]; // 0x34
};

#define CCS (*(CCState00628a70 *)&g_unk00acb860)

struct CharData00629270;
extern CharData00629270 *CDataList;
#define CCDATA ((CCData00628a70 *)CDataList)

// GLOBAL: LEGOBATMAN 0x00a98558
extern char MiniBuffer[];
// GLOBAL: LEGOBATMAN 0x00964030
extern char ConfigChar_Keywords[];
// GLOBAL: LEGOBATMAN 0x00963fc8
extern f32 vehicle_timebase_dist[4];
// GLOBAL: LEGOBATMAN 0x00963fd8
extern i32 vehicle_timebase_nframes[4];
// GLOBAL: LEGOBATMAN 0x00acd754
extern i32 g_unk00acd754;

i32 CharIDFromName(char *name);
char *GCData_FindName(char *name);
i32 NuFParPushCom2(NUFPAR *parser, void *commands, void *commands2);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
void Unk_00620780(void);

// Stand-in for 0x00620b30 (lives in definedlocators_unk.cpp): gives its callers
// its register convention.
static i32 RedirectTextFile(char *text, char *filename, i32 name_size,
                            i32 *char_id) {
  i32 result = 0;
  NUFPAR *parser = NuFParCreateMem("redirect", text, 0xffff);
  if (parser != 0) {
    while (NuFParGetLine(parser) != 0) {
      if (Text_StripComments(parser->line_buf, parser->line_buf, 1) == 0)
        continue;
      if (NuFParGetWord(parser) == 0)
        continue;
      if (NuStrICmp(parser->word_buf, "txt_file") == 0) {
        if (result == 0 && NuFParGetWord(parser) != 0 &&
            NuStrLen(parser->word_buf) < name_size) {
          NuStrCpy(filename, parser->word_buf);
          result = 1;
          *char_id = CharIDFromName(filename);
        }
      } else if (result != 0) {
        NuFParDestroy(parser);
        return 2;
      }
    }
    NuFParDestroy(parser);
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x00628a70
static i32 FUN_00628a70(i32 character_id, i32 source_id, char *directory,
                        char *filename, VARIPTR *arena, VARIPTR *arena_end,
                        i32 permanent, char *text, i32 text_length,
                        i32 redirect, NUFPCOMJMP *game_keywords) {
  i32 copy_id = source_id;
  i32 redirected = 0;
  CCData00628a70 *character = &CCDATA[character_id];
  char redirected_name[64];
  char path[128];
  CCEffect00628a70 effects[33];
  CCLAYER layers[32];
  NUFPAR *parser;
  char *buffer;
  i32 length;
  i32 i;
  i32 bit;
  i32 layer;
  if (text != NULL) {
    buffer = text;
    length = text_length;
  } else {
    if (directory == NULL) {
      goto done;
    }
    NuStrCpy(path, directory);
    NuStrCat(path, filename);
    buffer = MiniBuffer;
    memset(buffer, 0, 0x8000);
    length = NuFileLoadBuffer(path, buffer, 0x8000);
    if (length <= 0) {
      goto done;
    }
    MiniBuffer[length] = 0;
    length = Text_StripComments(MiniBuffer, MiniBuffer, 1);
    if (length <= 0) {
      goto done;
    }
    if (redirect != 0) {
      redirected = RedirectTextFile(MiniBuffer, redirected_name,
                                    sizeof(redirected_name), &copy_id);
      if (redirected != 0) {
        NuStrCpy(path, directory);
        NuStrCat(path, redirected_name);
        NuStrCat(path, ".txt");
        length = NuFileLoadBuffer(path, MiniBuffer, 0x8000);
        if (length > 0) {
          MiniBuffer[length] = 0;
          length = Text_StripComments(MiniBuffer, MiniBuffer, 1);
        } else {
          redirected = 0;
        }
      }
    }
  }
  if (length <= 0) {
    goto done;
  }

  memset(&CCS, 0, sizeof(CCState00628a70));
  CCS.character_id = (i16)character_id;
  CCS.source_id = -1;
  CCS.character = character;
  CCS.runtime = character->runtime;
  CCS.permanent = permanent;
  CCS.effect_scratch = effects;
  CCS.arena = arena;
  CCS.arena_end = arena_end;
  memset(effects, 0, sizeof(effects));
  CCS.named_layers = 0;
  CCS.layer_scratch = layers;
  if (CCS.runtime->layers == NULL && (character->model_flags & 1) == 0 &&
      arena != NULL && arena_end != NULL) {
    CCS.runtime->layers = layers;
    CCS.runtime->layer_count = 0;
    CCS.flags |= 4;
  } else {
    CCS.named_layers = CCS.runtime->layer_count > 0;
  }
  if (CCS.character->animations == NULL && CCS.arena != NULL &&
      CCS.arena_end != NULL) {
    if (copy_id != -1 && CCDATA[copy_id].animations != NULL) {
      CCS.source_id = (i16)copy_id;
      CCS.character->animations = CCDATA[copy_id].animations;
      CCS.character->animation_count = CCDATA[copy_id].animation_count;
      CCS.character->effects = CCDATA[copy_id].effects;
      CCS.flags &= ~0x40;
    } else {
      CCS.arena->addr = (CCS.arena->addr + 3) & ~3u;
      CCS.character->animations = (CCAnim00628a70 *)CCS.arena->addr;
      CCS.flags |= 0x40;
    }
  }
  CCS.animations = CCS.character->animations;
  for (i = 0; i < 4; ++i) {
    CCS.runtime->awkward_locator[i] = -1;
  }
  parser = NuFParCreateMem("character", buffer, 0xffff);
  if (parser != NULL) {
    NuFParPushCom2(parser, ConfigChar_Keywords, game_keywords);
    while (NuFParGetLine(parser) != 0) {
      if (NuFParGetWord(parser) != 0) {
        NuFParInterpretWord(parser);
      }
    }
    NuFParDestroy(parser);
  }
  CCS.character->model_flags |= 1;
  if ((CCS.flags & 8) != 0 && (CCS.flags & 0x10) == 0) {
    CCS.runtime->turn_rate_2 = CCS.runtime->turn_rate_1;
  }
  if ((CCS.flags & 0x20) == 0 && (CCS.character->model_flags & 0x2000) != 0) {
    for (i = 0; i < 4; ++i) {
      CCS.runtime->ai_update_distance[i] = vehicle_timebase_dist[i];
      CCS.runtime->ai_update_interval[i] = (u8)vehicle_timebase_nframes[i];
    }
  }
  CharConfig_CalculateJumpStats(CCS.runtime->jump_speed,
                                CCS.runtime->air_gravity,
                                (float *)((char *)CCS.runtime + 0xc4),
                                (float *)((char *)CCS.runtime + 0xc8));
  CharConfig_CalculateJumpStats(CCS.runtime->jump_2_speed,
                                CCS.runtime->air_gravity,
                                (float *)((char *)CCS.runtime + 0xd0),
                                (float *)((char *)CCS.runtime + 0xd4));
  if ((CCS.flags & 0x40) != 0) {
    CCS.character->animation_count = CCS.animation_count;
    CCS.character->animations[CCS.animation_count].name = NULL;
    CCS.character->animations[CCS.animation_count].action_id = -1;
    CCS.animation_count++;
    CCS.arena->addr = (u32)(character->animations + CCS.animation_count);
    for (i = 0; i < CCS.animation_count - 1; ++i) {
      if (((CCRuntime00628a70 *)CCS.runtime)->names == NULL) {
        ((CCRuntime00628a70 *)CCS.runtime)->names = (char *)CCS.arena->addr;
        ((CCRuntime00628a70 *)CCS.runtime)->name_count = 0;
      }
      char *name = GCData_FindName(CCS.animation_names[i]);
      if (name != NULL) {
        CCS.character->animations[i].name = name;
      } else {
        NuStrCpy((char *)CCS.arena->addr, CCS.animation_names[i]);
        CCS.character->animations[i].name = (char *)CCS.arena->addr;
        i32 size = NuStrLen(CCS.character->animations[i].name) + 1;
        CCS.arena->addr += size;
        ((CCRuntime00628a70 *)CCS.runtime)->name_count++;
      }
    }
    if (CCS.effect_count > 0) {
      effects[CCS.effect_count++].character_id = -1;
      CCS.arena->addr = (CCS.arena->addr + 3) & ~3u;
      CCS.character->effects = (CCEffect00628a70 *)CCS.arena->addr;
      NuMemCpy(CCS.character->effects, effects,
               CCS.effect_count * sizeof(CCEffect00628a70));
      CCS.arena->addr += CCS.effect_count * sizeof(CCEffect00628a70);
    }
  }
  if ((CCS.flags & 4) != 0) {
    if (CCS.runtime->layer_count <= 0) {
      CCS.runtime->layers = NULL;
      CCS.runtime->layer_count = 0;
    } else {
      CCS.arena->addr = (CCS.arena->addr + 3) & ~3u;
      CCS.runtime->layers = (CCLAYER *)CCS.arena->addr;
      CCS.arena->addr += CCS.runtime->layer_count * sizeof(CCLAYER);
      NuMemCpy(CCS.runtime->layers, CCS.layer_scratch,
               CCS.runtime->layer_count * sizeof(CCLAYER));
      ((CCRuntime00628a70 *)CCS.runtime)->layer_lookup = (i8 *)CCS.arena->addr;
      CCS.arena->addr += 32;
      for (bit = 0; bit < 32; ++bit) {
        for (layer = 0; layer < CCS.runtime->layer_count; ++layer) {
          if (CCS.runtime->layers[layer].mask_bit == bit) {
            ((CCRuntime00628a70 *)CCS.runtime)->layer_lookup[bit] = (i8)layer;
          }
        }
      }
    }
  }
  if (CCS.arena != NULL && CCS.arena_end != NULL &&
      CCS.arena->addr >= CCS.arena_end->addr) {
    Unk_00620780();
  }
done:
  g_unk00acd754 = 0;
  return redirected;
}

#undef CCDATA
#undef CCS

// FUNCTION: LEGOBATMAN 0x00620c40
void CC_name_id(NUFPAR *parser) {
  g_unk00acb860->name_id = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x00620c60
void CC_mass(NUFPAR *parser) { g_unk00acb860->mass = NuFParGetFloat(parser); }

// FUNCTION: LEGOBATMAN 0x00620c80
void CC_radius(NUFPAR *parser) {
  g_unk00acb860->radius = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00620ca0
void CC_miny(NUFPAR *parser) { g_unk00acb860->miny = NuFParGetFloat(parser); }

// FUNCTION: LEGOBATMAN 0x00620cc0
void CC_maxy(NUFPAR *parser) { g_unk00acb860->maxy = NuFParGetFloat(parser); }

// FUNCTION: LEGOBATMAN 0x00620ce0
void CC_scale(NUFPAR *parser) { g_unk00acb860->scale = NuFParGetFloat(parser); }

i32 LayerFromName(CHARCONFIG_RUNTIME_s *character, char *name);

void Unk0061fc90();

// FUNCTION: LEGOBATMAN 0x00620d00
void CC_layer(NUFPAR *parser) {
  if ((charconfig.flags10 & 4) == 0 || charconfig.runtime->layer_count >= 32)
    return;
  if (NuFParGetWord(parser) == 0 || NuStrLen(parser->word_buf) >= 24)
    return;
  NuStrCpy(charconfig.runtime->layers[charconfig.runtime->layer_count].name,
           parser->word_buf);
  u32 bit = NuFParGetInt(parser);
  if (bit > 31)
    return;
  CHARCONFIG_RUNTIME_s *data = charconfig.runtime;
  for (i32 i = 0; i < data->layer_count; ++i) {
    if (data->layers[i].mask_bit == (i32)bit)
      return;
  }
  data->layers[data->layer_count].mask_bit = bit;
  charconfig.runtime->layers[charconfig.runtime->layer_count]
      .hierarchy_layer_index = -1;
  charconfig.runtime->layer_count++;
  charconfig.named_layers = 1;
  charconfig.runtime->layer_fn = (void *)Unk0061fc90;
}

// FUNCTION: LEGOBATMAN 0x00620e10
static i32 CC_ReadOnOff(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
    return 0;
  }
  return 1;
}

// Keeps CC_ReadOnOff alive and static until its callers are matched.
void Unk_InlineUser_00620e10(NUFPAR *parser, i32 *out) {
  out[0] = CC_ReadOnOff(parser);
  out[1] = CC_ReadOnOff(parser);
  out[2] = CC_ReadOnOff(parser);
}

// FUNCTION: LEGOBATMAN 0x00620e40
void CC_fixed_layers(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags144)->b15 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00620e90
void CC_crowd_character(NUFPAR *parser) {
  ((CCBits *)&charconfig.runtime->flags144)->b16 =
      NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "off") != 0;
}

// FUNCTION: LEGOBATMAN 0x00620ee0
void CC_hair_layer_index(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0)
    charconfig.runtime->hair_layer = NuAToI(parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00620f10
void CC_hat_layer_index(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0)
    charconfig.runtime->hat_layer = NuAToI(parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00620f40
void CC_cape_layer_index(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0)
    charconfig.runtime->cape_layer = NuAToI(parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00620f70
void CC_hair_layer(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0)
    charconfig.runtime->hair_layer =
        (i8)LayerFromName(charconfig.runtime, parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00620fb0
void CC_cape_layer(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0)
    charconfig.runtime->cape_layer =
        (i8)LayerFromName(charconfig.runtime, parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00620ff0
void CC_hat_layer(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0)
    charconfig.runtime->hat_layer =
        (i8)LayerFromName(charconfig.runtime, parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00621030
static i32 CC_ParseLayerNumbers(u32 *mask, NUFPAR *parser) {
  i32 count = 0;
  *mask = 0;
  while (NuFParGetWord(parser) != 0) {
    u32 layer = NuAToI(parser->word_buf);
    if (layer <= 31) {
      *mask |= 1u << layer;
      count++;
    }
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x00621090
static i32 CC_ParseLayerNames(u32 *mask, NUFPAR *parser) {
  i32 count = 0;
  *mask = 0;
  while (NuFParGetWord(parser) != 0) {
    i32 layer = LayerFromName(charconfig.runtime, parser->word_buf);
    if (layer != -1) {
      *mask |= 1u << layer;
      count++;
    }
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x006210f0
// out-of-line copy of the dispatcher every CC_layers_* inlines
static i32 CC_ParseLayers(u32 *mask, NUFPAR *parser) {
  return charconfig.named_layers == 0 ? CC_ParseLayerNumbers(mask, parser)
                                      : CC_ParseLayerNames(mask, parser);
}

// FUNCTION: LEGOBATMAN 0x00621120
void CC_layers_special(NUFPAR *parser) {
  u32 *mask = &charconfig.runtime->layer_mask_special;
  i32 count = CC_ParseLayers(mask, parser);
  if (count != 0)
    charconfig.runtime->layer_mask = charconfig.runtime->layer_mask_medium =
        charconfig.runtime->layer_mask_low =
            charconfig.runtime->layer_mask_dead =
                charconfig.runtime->layer_mask_special;
}

// FUNCTION: LEGOBATMAN 0x006211a0
void CC_layers_high(NUFPAR *parser) {
  u32 *mask = &charconfig.runtime->layer_mask;
  i32 count = CC_ParseLayers(mask, parser);
  if (count != 0)
    charconfig.runtime->layer_mask_medium = charconfig.runtime->layer_mask_low =
        charconfig.runtime->layer_mask;
}

// FUNCTION: LEGOBATMAN 0x00621200
void CC_layers_medium(NUFPAR *parser) {
  u32 *mask = &charconfig.runtime->layer_mask_medium;
  i32 count = CC_ParseLayers(mask, parser);
  if (count != 0)
    charconfig.runtime->layer_mask_low = charconfig.runtime->layer_mask_medium;
}

// FUNCTION: LEGOBATMAN 0x00621250
void CC_layers_low(NUFPAR *parser) {
  u32 *mask = &charconfig.runtime->layer_mask_low;
  CC_ParseLayers(mask, parser);
}

// FUNCTION: LEGOBATMAN 0x00621290
void CC_layers_dead(NUFPAR *parser) {
  u32 *mask = &charconfig.runtime->layer_mask_dead;
  CC_ParseLayers(mask, parser);
}

// FUNCTION: LEGOBATMAN 0x006212d0
void CC_ride_layersoff(NUFPAR *parser) {
  u32 *mask = &charconfig.runtime->ride_layers_off;
  CC_ParseLayers(mask, parser);
}

// FUNCTION: LEGOBATMAN 0x00621310
void CC_bsa_default(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "on") == 0)
      charconfig.flags10 |= 1;
    else if (NuStrICmp(parser->word_buf, "off") == 0)
      charconfig.flags10 &= ~1;
  }
}

// FUNCTION: LEGOBATMAN 0x00621370
void CC_bsa_always(NUFPAR *parser) { charconfig.flags10 |= 2; }

// FUNCTION: LEGOBATMAN 0x006243b0
void CC_clear_sfx_misc(NUFPAR *parser) { charconfig.runtime->sfx_misc[0] = -1; }

// FUNCTION: LEGOBATMAN 0x00625230
void CC_is_a_girl(NUFPAR *parser) {
  charconfig.runtime->gcdata_flags |= 0x20000;
}

// FUNCTION: LEGOBATMAN 0x00625240
void CC_is_a_boy(NUFPAR *parser) {
  charconfig.runtime->gcdata_flags &= ~0x20000;
}

static inline f32 NuFabsU(f32 f) {
  f32 r;
  *(u32 *)&r = *(u32 *)&f & 0x7fffffff;
  return r;
}

// FUNCTION: LEGOBATMAN 0x00627e50
void CC_awkward_shape(NUFPAR *parser) {
  i32 i;
  for (i = 0; i < 4; i++) {
    if (charconfig.runtime->awkward_locator[i] == -1)
      break;
  }
  if (i >= 4)
    return;
  charconfig.runtime->awkward_locator[i] = -1;
  charconfig.runtime->awkward_type[i] = 0;
  charconfig.runtime->awkward_radius[i] = 0.0f;
  while (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "locator") == 0) {
      u32 locator = NuFParGetInt(parser);
      if (locator <= 19)
        charconfig.runtime->awkward_locator[i] = locator;
    } else if (NuStrICmp(parser->word_buf, "terrain") == 0) {
      charconfig.runtime->awkward_type[i] = 1;
    } else if (NuStrICmp(parser->word_buf, "terrain_xz") == 0) {
      charconfig.runtime->awkward_type[i] = 2;
    } else if (NuStrICmp(parser->word_buf, "terrain_xz_with_radius") == 0) {
      charconfig.runtime->awkward_type[i] = 3;
    } else if (NuStrICmp(parser->word_buf, "terrain_xz_loc") == 0) {
      charconfig.runtime->awkward_type[i] = 4;
    } else if (NuStrICmp(parser->word_buf, "radius") == 0) {
      charconfig.runtime->awkward_radius[i] = NuFabsU(NuFParGetFloat(parser));
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00627790
void CC_blobshadow_size(NUFPAR *parser) {
  charconfig.runtime->blobshadow_size = NuFabs(NuFParGetFloat(parser));
}

// FUNCTION: LEGOBATMAN 0x006277f0
void CC_weight(NUFPAR *parser) {
  charconfig.runtime->weight = NuFabs(NuFParGetFloat(parser));
}

// FUNCTION: LEGOBATMAN 0x00627830
void CC_stun_die_chance(NUFPAR *parser) {
  charconfig.runtime->stun_die_chance = NuFabs(NuFParGetFloat(parser));
}

// FUNCTION: LEGOBATMAN 0x00627fe0
void CC_wheel_base(NUFPAR *parser) {
  charconfig.runtime->gcdata_flags |= 0x200000;
  charconfig.runtime->wheel_pivot = 0;
  charconfig.runtime->flags &= ~0x100;
  while (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "off") == 0) {
      charconfig.runtime->gcdata_flags &= ~0x200000;
      return;
    }
    if (NuStrICmp(parser->word_buf, "front_x") == 0) {
      charconfig.runtime->wheel_front_x = NuFabsU(NuFParGetFloat(parser));
    } else if (NuStrICmp(parser->word_buf, "front_z") == 0) {
      charconfig.runtime->wheel_front_z = NuFParGetFloat(parser);
    } else if (NuStrICmp(parser->word_buf, "back_x") == 0) {
      charconfig.runtime->wheel_back_x = NuFabsU(NuFParGetFloat(parser));
    } else if (NuStrICmp(parser->word_buf, "back_z") == 0) {
      charconfig.runtime->wheel_back_z = NuFParGetFloat(parser);
    } else if (NuStrICmp(parser->word_buf, "pivot") == 0) {
      if (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "centre") == 0) {
          charconfig.runtime->wheel_pivot = 1;
        } else if (NuStrICmp(parser->word_buf, "back_only") == 0) {
          charconfig.runtime->wheel_pivot = 2;
        } else if (NuStrICmp(parser->word_buf, "front_only") == 0) {
          charconfig.runtime->wheel_pivot = 3;
        } else if (NuStrICmp(parser->word_buf, "back_to_front") == 0) {
          charconfig.runtime->wheel_pivot = 4;
        } else if (NuStrICmp(parser->word_buf, "front_to_back") == 0) {
          charconfig.runtime->wheel_pivot = 5;
        }
      }
    } else if (NuStrICmp(parser->word_buf, "one_back_wheel") == 0) {
      charconfig.runtime->flags |= 0x100;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00627890
void CC_hover_time(NUFPAR *parser) {
  charconfig.runtime->hover_time = NuFabs(NuFParGetFloat(parser));
}

struct CharData00629270 {
  char pad0[8];
  char *dir;
  char *name;
  char pad10[0x48 - 0x10];
};
struct CharSys00629270 {
  char pad0[0x1c];
  i16 *playermodelids;
};
extern CharData00629270 *CDataList;
extern CharSys00629270 *apicharsys;
extern variptr_u superbuffer_end;
extern variptr_u things_buffer;
extern variptr_u things_buffer_end;
extern i32 g_unk00963fc4;
extern i32 g_unk00acd754;

void *NuFilePakLoad(char *filepath, VARIPTR *buf, VARIPTR buf_end,
                    i32 alignment);
i32 NuFilePakGetItem(void *hdr_ptr, char *item_name);
i32 NuFilePakGetItemInfo(void *hdr_ptr, i32 item_handle, void **addr,
                         i32 *size);
void Unk_00620790(void);

// Stand-in for the empty 0x00620790 as seen with an argument.
__declspec(noinline) static void CharConfigPakDiagnostic(char *path) {}

// STUB: LEGOBATMAN 0x00629270
void CharConfig_ConfigureAll(i32 permanent, NUFPCOMJMP *game_keywords) {
  i32 size;
  void *address;
  void *pak;
  char path[256];
  char filename[256];
  char directory[256];
  char original_path[256];
  g_unk00acb85c = permanent;
  if (g_unk00963fc4 != 0 && permanent != 0) {
    VARIPTR cursor;
    cursor.addr = superbuffer_end.addr - 0x100000;
    pak = NuFilePakLoad("chars\\charstxt.fpk", &cursor, superbuffer_end, 4);
  } else {
    pak = NULL;
  }
  CharData00629270 *character = CDataList;
  for (i32 id = 0; id < CHARCOUNT; ++id, ++character) {
    i32 item;
    i32 result;
    i32 end;
    char saved;
    if (permanent == 0 && apicharsys->playermodelids[id] == -1) {
      continue;
    }
    NuStrCpy(path, "chars\\");
    NuStrCat(path, character->dir);
    NuStrCat(path, "\\");
    NuStrCpy(directory, path);
    NuStrCat(path, character->name);
    NuStrCat(path, ".txt");
    NuStrCpy(filename, character->name);
    NuStrCat(filename, ".txt");
    NuStrCpy(original_path, path);
    i32 redirect_id = -1;
    if (pak != NULL) {
      CharConfigPakDiagnostic(path);
      item = NuFilePakGetItem(pak, path);
      if (item != 0) {
        Unk_00620790();
        if (NuFilePakGetItemInfo(pak, item, &address, &size) != 0 && size > 0) {
          end = size;
          saved = ((char *)address)[end];
          ((char *)address)[end] = 0;
          size = Text_StripComments((char *)address, ConfigBuffer, 1);
          ((char *)address)[end] = saved;
          if (size <= 0) {
            continue;
          }
          result =
              RedirectTextFile((char *)address, filename, 64, &redirect_id);
          if (result != 0) {
            NuStrCat(filename, ".txt");
            NuStrCpy(path, directory);
            NuStrCat(path, filename);
            item = NuFilePakGetItem(pak, path);
            if (item == 0 ||
                NuFilePakGetItemInfo(pak, item, &address, &size) == 0 ||
                size <= 0) {
              result = 0;
            } else {
              end = size;
              saved = ((char *)address)[end];
              ((char *)address)[end] = 0;
              size = Text_StripComments((char *)address, ConfigBuffer, 1);
              ((char *)address)[end] = saved;
              if (size <= 0) {
                result = 0;
              }
            }
          }
          if (size > 0) {
            result = FUN_00628a70(id, redirect_id, NULL, NULL, &things_buffer,
                                  &things_buffer_end, 1, ConfigBuffer, size, 0,
                                  game_keywords);
          }
        } else {
          Unk_00620790();
          continue;
        }
      } else {
        CharConfigPakDiagnostic(path);
        continue;
      }
    } else {
      if (permanent != 0) {
        result = FUN_00628a70(id, -1, directory, filename, &things_buffer,
                              &things_buffer_end, 1, NULL, 0, 1, game_keywords);
      } else {
        result = FUN_00628a70(id, -1, directory, filename, NULL, NULL, 0, NULL,
                              0, 1, game_keywords);
      }
    }
    if (result != 2) {
      continue;
    }
    if (pak != NULL) {
      item = NuFilePakGetItem(pak, original_path);
      if (item == 0 || NuFilePakGetItemInfo(pak, item, &address, &size) == 0 ||
          size <= 0) {
        continue;
      }
      end = size;
      saved = ((char *)address)[end];
      ((char *)address)[end] = 0;
      size = Text_StripComments((char *)address, ConfigBuffer, 1);
      ((char *)address)[end] = saved;
      if (size <= 0) {
        continue;
      }
      g_unk00acd754 = 1;
      FUN_00628a70(id, redirect_id, NULL, NULL, &things_buffer,
                   &things_buffer_end, 0, ConfigBuffer, size, 0, game_keywords);
    } else {
      g_unk00acd754 = 1;
      if (permanent != 0) {
        FUN_00628a70(id, redirect_id, directory, filename, &things_buffer,
                     &things_buffer_end, 1, NULL, 0, 0, game_keywords);
      } else {
        FUN_00628a70(id, redirect_id, directory, filename, NULL, NULL, 0, NULL,
                     0, 0, game_keywords);
      }
    }
  }
  if (g_unk00acd764 > 0) {
    Unk_00620780();
  }
}

// FUNCTION: LEGOBATMAN 0x00629740
void Unk_00629740(void) {}
