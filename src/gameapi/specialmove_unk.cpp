// gameapi/specialmove_unk.cpp: SpecialMove_* (Mac); file name unproven.

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/sfx_id.h"
#include "anim_unk.h"
#include "gameapi_types.h"
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0062ddd0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0062de70
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0062de80
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// 0x9c bytes per special move (fields as SpecialMoves_Configure parses them).
struct SPECIALMOVE_s {
  i16 attacker_action;       // 0x00
  i16 victim_action;         // 0x02
  i16 attacker_move_action;  // 0x04
  i16 victim_move_action;    // 0x06
  u32 attacker_bits[11];     // 0x08
  u32 victim_bits[11];       // 0x34
  f32 attacker_speed_x;      // 0x60
  f32 attacker_speed_z;      // 0x64
  f32 victim_speed_x;        // 0x68
  f32 victim_speed_z;        // 0x6c
  f32 distance_apart;        // 0x70
  u16 flags;                 // 0x74
  u8 percent_chance;         // 0x76
  u8 layer_bits;             // 0x77
  u8 start_attacker_trans_x; // 0x78
  u8 end_attacker_trans_x;   // 0x79
  u8 start_attacker_trans_z; // 0x7a
  u8 end_attacker_trans_z;   // 0x7b
  u8 start_victim_trans_x;   // 0x7c
  u8 end_victim_trans_x;     // 0x7d
  u8 start_victim_trans_z;   // 0x7e
  u8 end_victim_trans_z;     // 0x7f
  u8 b80;
  u8 b81;
  u8 start_attacker_rot_y; // 0x82
  u8 end_attacker_rot_y;   // 0x83
  i32 d84;
  i32 attacker_rot_dist_y; // 0x88
  i16 sfx;                 // 0x8c
  i16 sfx_delay;           // 0x8e
  f32 min_duration;        // 0x90
  f32 max_duration;        // 0x94
  i8 next_phase;           // 0x98, -1 = single phase
  u8 fps;                  // 0x99
  u8 kill_victim_frame;    // 0x9a
  u8 doomed_sfx;           // 0x9b
};

// GLOBAL: LEGOBATMAN 0x00acd800
static SPECIALMOVE_s *SpecialMoves;

// GLOBAL: LEGOBATMAN 0x00960528
extern i32 LEGOCONTEXT_SPECIALMOVE;

// GLOBAL: LEGOBATMAN 0x0096052c
extern i32 LEGOCONTEXT_SPECIALMOVE2;

// FUNCTION: LEGOBATMAN 0x0062dea0
i32 SpecialMove_HasNextPhase(GameObject_s *object) {
  if (LEGOCONTEXT_SPECIALMOVE != -1 &&
      object->b9db == LEGOCONTEXT_SPECIALMOVE &&
      SpecialMoves[object->special_move].next_phase > 0)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062dee0
i32 SpecialMove_IsInMultiPhase(GameObject_s *object) {
  if (object != 0 &&
      (object->b9db == LEGOCONTEXT_SPECIALMOVE ||
       object->b9db == LEGOCONTEXT_SPECIALMOVE2) &&
      object->special_move != -1 &&
      SpecialMoves[object->special_move].next_phase != -1)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062df30
void SpecialMove_AdjustLayerBits(GameObject_s *object, u32 &bits) {
  if (object == 0)
    return;
  if ((LEGOCONTEXT_SPECIALMOVE != -1 &&
       object->b9db == LEGOCONTEXT_SPECIALMOVE) ||
      (LEGOCONTEXT_SPECIALMOVE2 != -1 &&
       object->b9db == LEGOCONTEXT_SPECIALMOVE2))
    bits |= SpecialMoves[object->special_move].layer_bits;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_specialmove_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

typedef struct GCDATA_s {
  u8 pad0[0x13c];
  u32 flags13c;
  u8 pad140[0x22b - 0x140];
  i8 weapon22b;
  u8 pad22c[0x240 - 0x22c];
} GCDATA;

extern GCDATA *GCDataList;
i32 NuFParGetWord(NUFPAR *parser);
i32 CharIDFromName(char *name);
i32 CharVariant_Find(char *name);
i32 ActionFromName(char *name);

// FUNCTION: LEGOBATMAN 0x0062df90
static void SpecialMove_ConfigParticipant(NUFPAR *parser, u32 *bits,
                                          i16 *action, i16 *move_action) {
  i32 character = -1;
  i32 variant = -1;
  u8 except = 0;
  u8 all = 0;
  u8 girls = 0;
  u8 boys = girls;
  i32 i;
  while (NuFParGetWord(parser)) {
    if (NuStrICmp(parser->word_buf, "except") == 0) {
      except = 1;
    } else if (NuStrICmp(parser->word_buf, "character") == 0) {
      if (NuFParGetWord(parser))
        character = CharIDFromName(parser->word_buf);
    } else if (NuStrICmp(parser->word_buf, "variant") == 0) {
      if (NuFParGetWord(parser))
        variant = CharVariant_Find(parser->word_buf);
    } else if (NuStrICmp(parser->word_buf, "moveaction") == 0) {
      if (NuFParGetWord(parser))
        *move_action = ActionFromName(parser->word_buf);
    } else if (NuStrICmp(parser->word_buf, "action") == 0) {
      if (NuFParGetWord(parser))
        *action = ActionFromName(parser->word_buf);
    } else if (NuStrICmp(parser->word_buf, "all") == 0) {
      all = 1;
    } else if (NuStrICmp(parser->word_buf, "All_Girls") == 0) {
      girls = 1;
    } else if (NuStrICmp(parser->word_buf, "All_Boys") == 0) {
      boys = 1;
    }
  }
  if (all) {
    for (i = 0; i < 10; i++)
      bits[i] = (u32)-1;
  }
  if (girls) {
    GCDATA *g = GCDataList;
    for (i = 0; i < CHARCOUNT; i++, g++) {
      if (g->flags13c & 0x20000) {
        if (except)
          bits[i / 32] &= ~(1 << (i % 32));
        else
          bits[i / 32] |= (1 << (i % 32));
      }
    }
  }
  if (boys) {
    GCDATA *g = GCDataList;
    for (i = 0; i < CHARCOUNT; i++, g++) {
      if (!(g->flags13c & 0x20000)) {
        if (except)
          bits[i / 32] &= ~(1 << (i % 32));
        else
          bits[i / 32] |= (1 << (i % 32));
      }
    }
  }
  if (character != -1) {
    if (except)
      bits[character / 32] &= ~(1 << (character % 32));
    else
      bits[character / 32] |= (1 << (character % 32));
  }
  if (variant != -1) {
    GCDATA *g = GCDataList;
    for (i = 0; i < CHARCOUNT; i++, g++) {
      if (g->weapon22b == variant) {
        if (except)
          bits[i / 32] &= ~(1 << (i % 32));
        else
          bits[i / 32] |= (1 << (i % 32));
      }
    }
  }
}

NUFPAR *NuFParCreate(char *filename);
void NuFParDestroy(NUFPAR *parser);
i32 NuFParGetLine(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
void Unk_0062ddc0(void);

struct SPECIALMOVEFIXUP_s {
  char *name; // 0x00
  u16 *id;    // 0x04
};

// GLOBAL: LEGOBATMAN 0x00acd804
extern i32 SpecialMoveCount;

// FUNCTION: LEGOBATMAN 0x0062e360
void SpecialMoves_Configure(char *filename, variptr_u *buffer,
                            variptr_u *buffer_end, SPECIALMOVEFIXUP_s *fixup) {
  SPECIALMOVE_s *move;
  u16 *id;
  NUFPAR *parser;
  i32 i;
  i32 done;
  SpecialMoves = 0;
  SpecialMoveCount = 0;
  parser = NuFParCreate(filename);
  if (parser == 0) {
    ((void (*)(char *))Unk_0062ddc0)(filename);
    return;
  }
  buffer->addr = (buffer->addr + 3) & ~3;
  SpecialMoves = (SPECIALMOVE_s *)buffer->void_ptr;
  while (NuFParGetLine(parser)) {
    if (!NuFParGetWord(parser) ||
        NuStrICmp(parser->word_buf, "specialmove_start") != 0)
      continue;
    move = &SpecialMoves[SpecialMoveCount];
    memset(move->attacker_bits, 0, 7 * sizeof(u32));
    move->attacker_action = -1;
    move->victim_action = -1;
    move->attacker_move_action = -1;
    move->victim_move_action = -1;
    memset(move->victim_bits, 0, 7 * sizeof(u32));
    move->flags = 0;
    move->distance_apart = 0.0f;
    move->end_attacker_trans_x = 0xff;
    move->attacker_speed_x = 0.0f;
    move->end_attacker_trans_z = 0xff;
    move->attacker_speed_z = 0.0f;
    move->start_attacker_trans_x = 0;
    move->victim_speed_x = 0.0f;
    move->start_attacker_trans_z = 0;
    move->victim_speed_z = 0.0f;
    move->end_victim_trans_x = 0xff;
    move->min_duration = 0.0f;
    move->end_victim_trans_z = 0xff;
    move->max_duration = 8.0f;
    move->sfx_delay = 0;
    move->sfx = -1;
    move->next_phase = -1;
    move->fps = 0;
    move->kill_victim_frame = 0xff;
    move->doomed_sfx = 0xff;
    move->layer_bits = 0;
    move->b80 = 0;
    move->b81 = 0xff;
    move->start_attacker_rot_y = 0;
    move->end_attacker_rot_y = 0xff;
    move->d84 = 0;
    move->attacker_rot_dist_y = 0;
    id = 0;
    done = 0;
    move->percent_chance = 100;
    while (!done && NuFParGetLine(parser) && NuFParGetWord(parser)) {
      if (NuStrICmp(parser->word_buf, "specialmove_end") == 0) {
        u8 attacker = 0;
        u8 victim = 0;
        for (i = 0; i < 7; i++) {
          if (move->attacker_bits[i])
            attacker = 1;
          if (move->victim_bits[i])
            victim = 1;
          if (attacker && victim)
            break;
        }
        if (attacker && move->attacker_action != -1 && victim &&
            move->victim_action != -1) {
          if (id)
            *id = SpecialMoveCount;
          SpecialMoveCount++;
        }
        done = 1;
      } else if (NuStrICmp(parser->word_buf, "attacker") == 0) {
        SpecialMove_ConfigParticipant(parser, move->attacker_bits,
                                      &move->attacker_action,
                                      &move->attacker_move_action);
      } else if (NuStrICmp(parser->word_buf, "victim") == 0) {
        SpecialMove_ConfigParticipant(parser, move->victim_bits,
                                      &move->victim_action,
                                      &move->victim_move_action);
      } else if (NuStrICmp(parser->word_buf, "distance_apart") == 0) {
        move->distance_apart = NuFParGetFloat(parser);
      } else if (NuStrICmp(parser->word_buf, "kill_victim_at_end") == 0) {
        move->flags |= 2;
      } else if (NuStrICmp(parser->word_buf, "kill_victim_at_release") == 0) {
        move->flags |= 4;
      } else if (NuStrICmp(parser->word_buf, "flash_victim_at_attack_end") ==
                 0) {
        move->flags |= 8;
      } else if (NuStrICmp(parser->word_buf, "throw_kill_parts_up") == 0) {
        move->flags |= 0x10;
      } else if (NuStrICmp(parser->word_buf, "can_always_do") == 0) {
        move->flags |= 1;
      } else if (NuStrICmp(parser->word_buf, "can_use_on_boss") == 0) {
        move->flags |= 0x1000;
      } else if (NuStrICmp(parser->word_buf, "victim_ignores_attacks") == 0) {
        move->flags |= 0x20;
      } else if (NuStrICmp(parser->word_buf, "last_opponent_only") == 0) {
        move->flags |= 0x40;
      } else if (NuStrICmp(parser->word_buf, "stun_victim_at_end") == 0) {
        move->flags |= 0x80;
      } else if (NuStrICmp(parser->word_buf, "ai_only") == 0) {
        move->flags |= 0x800;
      } else if (NuStrICmp(parser->word_buf, "attacker_speed_x") == 0) {
        move->attacker_speed_x = NuFParGetFloat(parser);
      } else if (NuStrICmp(parser->word_buf, "attacker_speed_z") == 0) {
        move->attacker_speed_z = NuFParGetFloat(parser);
      } else if (NuStrICmp(parser->word_buf, "victim_speed_x") == 0) {
        move->victim_speed_x = NuFParGetFloat(parser);
      } else if (NuStrICmp(parser->word_buf, "victim_speed_z") == 0) {
        move->victim_speed_z = NuFParGetFloat(parser);
      } else if (NuStrICmp(parser->word_buf, "start_victim_trans_x") == 0) {
        move->start_victim_trans_x = NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "end_victim_trans_x") == 0) {
        move->end_victim_trans_x = NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "start_victim_trans_z") == 0) {
        move->start_victim_trans_z = NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "end_victim_trans_z") == 0) {
        move->end_victim_trans_z = NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "start_victim_trans") == 0) {
        move->start_victim_trans_z = move->start_victim_trans_x =
            NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "end_victim_trans") == 0) {
        move->end_victim_trans_z = move->end_victim_trans_x =
            NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "start_attacker_trans_x") == 0) {
        move->start_attacker_trans_x = NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "end_attacker_trans_x") == 0) {
        move->end_attacker_trans_x = NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "start_attacker_trans_z") == 0) {
        move->start_attacker_trans_z = NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "end_attacker_trans_z") == 0) {
        move->end_attacker_trans_z = NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "start_attacker_trans") == 0) {
        move->start_attacker_trans_z = move->start_attacker_trans_x =
            NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "end_attacker_trans") == 0) {
        move->end_attacker_trans_z = move->end_attacker_trans_x =
            NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "percent_chance") == 0) {
        move->percent_chance = NuFParGetInt(parser);
        if (move->percent_chance > 100)
          move->percent_chance = 100;
      } else if (NuStrICmp(parser->word_buf, "sfx") == 0) {
        if (NuFParGetWord(parser))
          move->sfx = GetSfxId(parser->word_buf);
        else
          move->sfx = 1;
      } else if (NuStrICmp(parser->word_buf, "sfx_delay") == 0 &&
                 NuFParGetWord(parser)) {
        move->sfx_delay = (i32)(NuAToF(parser->word_buf) * 100.0);
      } else if (NuStrICmp(parser->word_buf, "doomed_sfx") == 0 &&
                 NuFParGetWord(parser)) {
        move->doomed_sfx = NuAToI(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "name") == 0 &&
                 NuFParGetWord(parser)) {
        for (i = 0; fixup && fixup[i].name; i++) {
          if (NuStrICmp(fixup[i].name, parser->word_buf) == 0) {
            id = fixup[i].id;
            break;
          }
        }
      } else if (NuStrICmp(parser->word_buf, "button") == 0) {
        if (NuFParGetWord(parser)) {
          if (NuStrICmp(parser->word_buf, "special") == 0)
            move->flags |= 0x200;
          else if (NuStrICmp(parser->word_buf, "auto") == 0)
            move->flags |= 0x400;
        }
      } else if (NuStrICmp(parser->word_buf, "phase") == 0 &&
                 NuFParGetWord(parser)) {
        move->next_phase = NuAToI(parser->word_buf) - 1;
      } else if (NuStrICmp(parser->word_buf, "min_duration") == 0 &&
                 NuFParGetWord(parser)) {
        move->min_duration = NuAToF(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "max_duration") == 0 &&
                 NuFParGetWord(parser)) {
        move->max_duration = NuAToF(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "fps") == 0 &&
                 NuFParGetWord(parser)) {
        move->fps = NuAToI(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "kill_victim_frame") == 0 &&
                 NuFParGetWord(parser)) {
        move->kill_victim_frame = NuAToI(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "extra_layer") == 0 &&
                 NuFParGetWord(parser)) {
        move->layer_bits |= 1 << NuAToI(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "start_attacker_rot_y") == 0 &&
                 NuFParGetWord(parser)) {
        move->start_attacker_rot_y = NuAToI(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "end_attacker_rot_y") == 0 &&
                 NuFParGetWord(parser)) {
        move->end_attacker_rot_y = NuAToI(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "attacker_rot_dist_y") == 0 &&
                 NuFParGetWord(parser)) {
        move->attacker_rot_dist_y = (NuAToI(parser->word_buf) << 16) / 360;
      }
    }
    if (move->end_attacker_trans_x != -1 &&
        move->end_attacker_trans_x < move->start_attacker_trans_x) {
      u8 t = move->end_attacker_trans_x;
      move->end_attacker_trans_x = move->start_attacker_trans_x;
      move->start_attacker_trans_x = t;
    }
    if (move->end_attacker_trans_z != -1 &&
        move->end_attacker_trans_z < move->start_attacker_trans_z) {
      u8 t = move->end_attacker_trans_z;
      move->end_attacker_trans_z = move->start_attacker_trans_z;
      move->start_attacker_trans_z = t;
    }
    if (move->end_victim_trans_x != -1 &&
        move->end_victim_trans_x < move->start_victim_trans_x) {
      u8 t = move->end_victim_trans_x;
      move->end_victim_trans_x = move->start_victim_trans_x;
      move->start_victim_trans_x = t;
    }
    if (move->end_victim_trans_z != -1 &&
        move->end_victim_trans_z < move->start_victim_trans_z) {
      u8 t = move->end_victim_trans_z;
      move->end_victim_trans_z = move->start_victim_trans_z;
      move->start_victim_trans_z = t;
    }
  }
  NuFParDestroy(parser);
  if (SpecialMoveCount > 0)
    buffer->void_ptr = SpecialMoves + SpecialMoveCount;
  else
    SpecialMoves = 0;
}

struct SMAnimView_s {
  u8 pad0[4];
  u32 flags4; // 0x04
};
struct SMAnimList_s {
  u8 pad0[8];
  SMAnimView_s **anims; // 0x08
};
struct SMObjView_s {
  u8 pad0[0x50];
  SMAnimList_s *list50; // 0x50
  u8 pad54[0x9db - 0x54];
  i8 b9db;
  u8 pad9dc[2];
  i8 move9de; // 0x9de
};
struct SMMoveView_s {
  i16 anim; // 0x00
  u8 pad2[0x9c - 2];
};

struct SMObjView2_s {
  u8 pad0[0x39];
  u8 b39;
  u8 pad3a[6];
  u16 w40;
  u8 pad42[0x50 - 0x42];
  struct SMList2_s *list50;
  u8 pad54[0x9db - 0x54];
  i8 b9db;
  u8 pad9dc[2];
  i8 move9de;
};
struct SMList2_s {
  u8 pad0[8];
  SMAnimView_s **anims;
  i32 *c;
};
struct SMMove2_s {
  u16 w0;
  u8 pad2[2];
  i16 anim;
  u8 pad6[0x9c - 6];
};
extern i32 g_unk00960528;

// FUNCTION: LEGOBATMAN 0x0062eed0
u32 FUN_0062eed0(SMObjView2_s *obj) {
  if (obj != 0 && obj->b9db == g_unk00960528) {
    i32 a = ((SMMove2_s *)SpecialMoves)[obj->move9de].anim;
    SMMove2_s *m = (SMMove2_s *)SpecialMoves + obj->move9de;
    if (a != -1 && obj->list50->c[a] != 0 &&
        (obj->b39 == 0 || (i16)obj->w40 == a || obj->w40 == m->w0)) {
      return obj->list50->anims[a]->flags4 & 2;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062ef40
static i32 SpecialMove_AnimFlag2(SMObjView_s *obj) {
  if (LEGOCONTEXT_SPECIALMOVE != -1 && obj != 0 &&
      obj->b9db == LEGOCONTEXT_SPECIALMOVE) {
    i32 a = ((SMMoveView_s *)SpecialMoves)[obj->move9de].anim;
    return obj->list50->anims[a]->flags4 & 2;
  }
  return 0;
}

struct SMShortView_s {
  i16 value;
  char pad2[0x9c - 2];
};

struct SMObj0062f070 {
  char pad0[0x42];
  u16 w42;
  char pad44[0x9a8 - 0x44];
  SMObj0062f070 *p9a8;
  char pad9ac[0x9d0 - 0x9ac];
  u16 w9d0;
  char pad9d2[0x9db - 0x9d2];
  i8 b9db;
  char pad9dc[2];
  i8 b9de;
  char pad9df[0x9e4 - 0x9df];
  u32 f9e4;
};
struct SMMove0062f070 {
  u16 w0;
  u16 w2;
  u16 w4;
  u16 w6;
  char pad8[0x9c - 8];
};

struct SMObj0062ef90 {
  char pad0[8];
  char packet[0x9a8 - 8];
  SMObj0062f070 *p9a8;
  char pad9ac[0x9db - 0x9ac];
  i8 b9db;
  char pad9dc[2];
  i8 b9de;
  char pad9df[0x9e4 - 0x9df];
  u32 f9e4;
};

// FUNCTION: LEGOBATMAN 0x0062ef90
f32 *__fastcall FUN_0062ef90(SMObj0062ef90 *obj) {
  if (obj != 0 && g_unk00960528 != -1) {
    if (g_unk0096052c != -1) {
      if (obj->b9db == g_unk00960528) {
        SMMove0062f070 *m =
            (SMMove0062f070 *)((char *)SpecialMoves + obj->b9de * 0x9c);
        if (obj->f9e4 & 0x400) {
          return AnimPlaying((ANIMPACKET_s *)obj->packet, (i16)m->w4, 1, 1);
        }
        return AnimPlaying((ANIMPACKET_s *)obj->packet, (i16)m->w0, 1, 1);
      } else if (obj->b9db == g_unk0096052c) {
        SMMove0062f070 *m =
            (SMMove0062f070 *)((char *)SpecialMoves + obj->b9de * 0x9c);
        u16 v = m->w6;
        if ((i16)v != -1 && (obj->p9a8->f9e4 & 0x400)) {
          return AnimPlaying((ANIMPACKET_s *)obj->packet, (i16)v, 1, 1);
        }
        return AnimPlaying((ANIMPACKET_s *)obj->packet, (i16)m->w2, 1, 1);
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062f070
void SpecialMove_PickAnim_0062f070(SMObj0062f070 *obj) {
  if (obj != 0 && g_unk00960528 != -1) {
    if (g_unk0096052c != -1) {
      if (obj->b9db == g_unk00960528) {
        SMMove0062f070 *m =
            (SMMove0062f070 *)((char *)SpecialMoves + obj->b9de * 0x9c);
        if (obj->f9e4 & 0x400) {
          obj->w42 = m->w4;
        } else {
          obj->w42 = m->w0;
        }
      } else if (obj->b9db == g_unk0096052c) {
        SMMove0062f070 *m =
            (SMMove0062f070 *)((char *)SpecialMoves + obj->b9de * 0x9c);
        if ((obj->p9a8->f9e4 & 0x400) && (i16)m->w6 != -1) {
          obj->w42 = m->w6;
        } else {
          obj->w42 = m->w2;
        }
        obj->w9d0 = obj->w42;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0062f130
i32 FUN_0062f130(i32 idx) {
  if (idx != -1) {
    return ((SMShortView_s *)SpecialMoves)[idx].value;
  }
  return -1;
}

struct SMFloatView_s {
  char pad0[0x70];
  f32 value;
  char pad74[0x9c - 0x74];
};

// FUNCTION: LEGOBATMAN 0x0062f150
i32 FUN_0062f150(i32 idx) {
  if (idx != -1) {
    return SpecialMoves[idx].victim_action;
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0062f170
f32 FUN_0062f170(i32 idx) {
  if (idx != -1) {
    return ((SMFloatView_s *)SpecialMoves)[idx].value;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0062f190
void FUN_0062f190(i32 idx, f32 *x, f32 *z) {
  if (idx >= 0 && idx < SpecialMoveCount) {
    if (x != 0) {
      *x = SpecialMoves[idx].attacker_speed_x;
    }
    if (z != 0) {
      *z = SpecialMoves[idx].attacker_speed_z;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0062f1e0
void FUN_0062f1e0(i32 idx, f32 *x, f32 *z) {
  if (idx >= 0 && idx < SpecialMoveCount) {
    if (x != 0) {
      *x = SpecialMoves[idx].victim_speed_x;
    }
    if (z != 0) {
      *z = SpecialMoves[idx].victim_speed_z;
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00960528
extern i32 g_unk00960528;

// FUNCTION: LEGOBATMAN 0x0062f230
f32 FUN_0062f230(char *obj) {
  if (obj != 0 && (u8)obj[0x9de] != 0xff) {
    char *move = (char *)SpecialMoves + (i8)obj[0x9de] * 0x9c;
    i32 type = (i8)obj[0x9db];
    i32 idx;
    if (type == g_unk00960528) {
      idx = *(i16 *)move;
    } else if (type == g_unk0096052c) {
      idx = *(i16 *)(move + 2);
    } else {
      return 1.0f;
    }
    u8 d = (u8)move[0x99];
    if (d != 0) {
      char *anim = (*(char ***)(*(char **)(obj + 0x50) + 8))[idx];
      return (f32)d / (f32)(i8)anim[0xe];
    }
  }
  return 1.0f;
}

// FUNCTION: LEGOBATMAN 0x0062f2b0
u32 FUN_0062f2b0(char *obj) {
  if (obj != 0 && *(char *)(obj + 0x9db) == g_unk00960528 &&
      *(u8 *)(obj + 0x9de) != 0xff) {
    return (*(u32 *)(obj + 0x9e4) >> 10) & 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062f2e0
u32 FUN_0062f2e0(i32 idx, u32 mask) {
  if (idx != -1) {
    if (mask != 0) {
      return *(u16 *)((char *)SpecialMoves + idx * 0x9c + 0x74) & mask;
    }
    return *(u16 *)((char *)SpecialMoves + idx * 0x9c + 0x74);
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x0096052c
extern i32 g_unk0096052c;

extern i32 nbaddies_can_see_players;
extern u16 g_unk00936530;
extern i32 g_unk009ca8a8;
struct WorldInfo0062f320 {
  char pad0[0x12c];
  i32 f12c;
};

// FUNCTION: LEGOBATMAN 0x0062f320
i32 SpecialMove_CanUse_0062f320(i32 idx, char *obj, char *player, u32 flags) {
  if (idx != -1) {
    u32 mf = *(u16 *)((char *)SpecialMoves + idx * 0x9c + 0x74);
    if ((mf & 0x40) && nbaddies_can_see_players > 1) {
      return 0;
    }
    if ((mf ^ flags) & 0x600) {
      return 0;
    }
    WorldInfo0062f320 *w = (WorldInfo0062f320 *)WorldInfo_CurrentlyActive();
    if (!(*(u16 *)(player + 0x15b0) == g_unk00936530 && w != 0 &&
          w->f12c == g_unk009ca8a8 && !(*(f32 *)(player + 0x1534) > 0.0f) &&
          !(*(u32 *)(player + 0x1410) & 0x4000000))) {
      if (*(u32 *)(player + 0x140c) & 0x80000000) {
        if (!(*(u16 *)((char *)SpecialMoves + idx * 0x9c + 0x74) & 0x1000)) {
          return 0;
        }
      }
    }
    if (*(u16 *)((char *)SpecialMoves + idx * 0x9c + 0x74) & 0x800) {
      if (*(u8 *)(obj + 0x1fc) & 0x80) {
        return 0;
      }
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062f3e0
i32 SpecialMove_VictimIgnoreAttacks(char *obj) {
  if (obj != 0 && *(char *)(obj + 0x9db) == g_unk0096052c &&
      *(u8 *)(obj + 0x9de) != 0xff) {
    if (*(u16 *)((char *)SpecialMoves + *(char *)(obj + 0x9de) * 0x9c + 0x74) &
        0x20)
      return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062f420
extern i32 g_unk00acd804;

void FUN_0062f420(i32 idx, char *obj, f32 *out) {
  if (obj != 0 && out != 0 && idx >= 0 && idx < g_unk00acd804) {
    f32 s = FUN_0062f170(idx);
    u16 a = *(u16 *)(obj + 0x5a);
    out[0] = NuSinApprox(a) * s;
    out[1] = 0.0f;
    out[2] = NuSinApprox(*(u16 *)(obj + 0x5a) + 0x4000) * s;
  }
}

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

extern u32 g_unk009623b4;
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
i32 NewRayCastScaleYMask(nuvec_s *, nuvec_s *, f32, f32, i32, u32);

// FUNCTION: LEGOBATMAN 0x0062f480
static i32 FUN_0062f480(char *obj, char *other) {
  f32 a[3];
  f32 d[3];
  a[0] = *(f32 *)(obj + 0x5c);
  a[1] = *(f32 *)(obj + 0x1528) * *(f32 *)(obj + 0xa8) + *(f32 *)(obj + 0x60);
  a[2] = *(f32 *)(obj + 0x64);
  if (NuVecDist((nuvec_s *)(other + 0x5c), (nuvec_s *)(obj + 0x5c),
                (nuvec_s *)d) != 0.0f) {
    if (NewRayCastScaleYMask((nuvec_s *)a, (nuvec_s *)d, 0.0f, 1.0f, 0,
                             g_unk009623b4 | g_unk00aca1f0 | 0x5f)) {
      return 1;
    }
  }
  return 0;
}

extern i32 g_unk00960594;
extern i32 g_unk00acd804;
int qrand(void);

static inline i32 RandMod_0062f510(i32 n) { return qrand() % n; }

// FUNCTION: LEGOBATMAN 0x0062f510
i32 FUN_0062f510(char *player, char *target, u32 flags, i32 type) {
  i32 i = 0;
  u64 mask = 0;
  i32 count = 0;
  if (SpecialMoves == 0)
    return -1;
  if ((*(u8 *)(player + 0x1fc) & 0x80) && *(f32 *)(player + 0x1238) > 0.0f)
    return -1;
  if (g_unk00960528 == -1 || g_unk0096052c == -1)
    return -1;
  if (g_unk00960594 != -1 && *(char *)(target + 0x9db) == g_unk00960594)
    return -1;
  if (*(f32 *)(target + 0x1534) > 0.0f ||
      (*(u32 *)(target + 0x1410) & 0x4000000) ||
      *(char *)(target + 0x9db) == g_unk00960528 ||
      FUN_0062f480(player, target) != 0)
    return -1;
  {
    {
      i32 r = RandMod_0062f510(100);
      if (g_unk00acd804 > 0) {
        char *p = (char *)SpecialMoves + 0x98;
        do {
          if ((((i8)*p == -1 && type == 0) || (i8)*p == type) &&
              SpecialMove_CanUse_0062f320(i, player, target, flags)) {
            i32 b = *(i16 *)(player + 0x15b0);
            if ((*(u32 *)(p + (b / 32) * 4 - 0x90) & (1 << (b % 32))) &&
                *(i32 *)(*(char **)(*(char **)(player + 0x50) + 0xc) +
                         *(i16 *)(p - 0x98) * 4) != 0) {
              b = *(i16 *)(target + 0x15b0);
              if ((*(u32 *)(p + (b / 32) * 4 - 0x64) & (1 << (b % 32))) &&
                  *(i32 *)(*(char **)(*(char **)(target + 0x50) + 0xc) +
                           *(i16 *)(p - 0x96) * 4) != 0 &&
                  (r < *(u8 *)(p - 0x22) || (flags & 0x100))) {
                mask |= (u64)1 << i;
                count++;
              }
            }
          }
          i++;
          p += 0x9c;
        } while (i < g_unk00acd804);
        if (count > 0) {
          i = qrand() % count;
          r = 0;
          do {
            if (mask & ((u64)1 << r)) {
              if (i == 0)
                return r;
              i--;
            }
            r++;
          } while (r < 0x40);
        }
      }
    }
  }
  return -1;
}

extern i32 g_unk0096561c;
extern f32 g_unk00965620;
extern i32 g_unk00ac745c;
void ScoreMultiplier_IncrementMultiplier(void *object, i32 amount, i32 max,
                                         f32 time);
void ScoreMultiplier_DrawGameMessage(void *a, void *b);
i32 Player_HasInvincibility(void *object);
void ObjHitObj(void *a, void *target, i32 damage, i32 b, i32 c, i32 context);
void AddMiscPickups(void *pos, i32 d, i32 type, i32 b, i32 e);

// GLOBAL: LEGOBATMAN 0x00ab3648
extern i32 g_unk00ab3648;
// GLOBAL: LEGOBATMAN 0x00ab364c
extern char *g_unk00ab364c;
// GLOBAL: LEGOBATMAN 0x009363bc
extern i16 g_unk009363bc;
// GLOBAL: LEGOBATMAN 0x009363c0
extern i16 g_unk009363c0;
// GLOBAL: LEGOBATMAN 0x00960ea4
extern i32 g_unk00960ea4;
// GLOBAL: LEGOBATMAN 0x00960ea8
extern i32 g_unk00960ea8;
// GLOBAL: LEGOBATMAN 0x00964fb4
extern f32 g_unk00964fb4;
extern "C" f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                            f32 end_frame, i32 subtract_blend_out);
void Player_ClearContext(GameObject_s *object, i32 mode);
void SetWeaponIn(GameObject_s *object);
void ResetAnimPacket(void *packet, i32 animation);
void Hint_SetComplete(i32 id);

struct SMBit0View {
  u32 bit0 : 1;
};

// FUNCTION: LEGOBATMAN 0x0062f750
void FUN_0062f750(char *a, char *b, i32 idx, i32 flag) {
  i32 i;
  char *o;
  char *move;
  i32 phase;
  i32 has2;
  f32 dur;
  i32 ph;

  if (a == 0 || b == 0 || idx < 0 || idx >= g_unk00acd804)
    return;
  for (i = 0; i < g_unk00ab3648; i++) {
    o = g_unk00ab364c + i * 0x1648;
    if ((*(u32 *)(o + 0x1fc) & 0x1000) && *(u8 *)(o + 0x257) == 0 &&
        *(i8 *)(o + 0x9db) == g_unk0096052c && o != b &&
        *(char **)(o + 0x9a8) == a)
      return;
  }
  move = (char *)SpecialMoves + idx * 0x9c;
  phase = idx != -1 ? *(i16 *)move : -1;
  has2 = *(u32 *)((*(char ***)(*(char **)(a + 0x50) + 8))[phase] + 4) & 2;
  if (has2) {
    if (*(u8 *)(a + 0x1fc) & 0x80)
      dur = g_unk00964fb4;
    else
      dur = *(f32 *)(move + 0x94);
  } else {
    if (flag)
      dur = AnimDuration(*(i16 *)(a + 0x15b0), phase, 0.0f, 0.0f, 0);
    else
      dur = AnimDuration(*(i16 *)(a + 0x15b0), phase, 0.0f, 0.0f, 1);
  }
  if (dur == 0.0f)
    return;
  {
    u8 c = *(u8 *)(a + 0x9da);
    if (c < 0xff && *(u8 *)(a + 0x9df) == 1 && (*(u8 *)(a + 0x1fc) & 0x80))
      ph = c + 1;
    else
      ph = 1;
  }
  *(u8 *)(a + 0x9db) = (u8)g_unk00960528;
  *(u8 *)(a + 0x9de) = (u8)idx;
  *(char **)(a + 0x9a8) = b;
  *(i16 *)(a + 0x9d0) = phase;
  *(nuvec_s *)(a + 0x97c) = *(nuvec_s *)(a + 0x80);
  *(u8 *)(a + 0x9d8) = *(u8 *)(move + 0x98);
  *(u8 *)(a + 0x9d6) = 0;
  *(u8 *)(a + 0x9da) = (u8)ph;
  *(f32 *)(a + 0x994) = 0.0f;
  *(u32 *)(a + 0x9e4) &= 0xbfbff93f;
  *(f32 *)(a + 0x998) = 0.0f;
  *(f32 *)(a + 0x98c) = (f64)dur / FUN_0062f230(a);
  ((SMBit0View *)(a + 0x1310))->bit0 =
      (*(u32 *)(a + 0x130c) & 0x80000) || *(u8 *)(a + 0x131d) == 1 ? 1 : 0;
  SetWeaponIn((GameObject_s *)a);
  if (flag)
    ResetAnimPacket(a + 8, -1);
  if (*(u32 *)(*(char **)(*(char **)(a + 0x54) + 0x24) + 0x13c) & 0x800000) {
    Hint_SetComplete(g_unk00960ea4);
  } else {
    i16 id = *(i16 *)(a + 0x15b0);
    if (id == g_unk009363bc || id == g_unk009363c0)
      Hint_SetComplete(g_unk00960ea8);
  }
  phase = -1;
  if (idx != -1)
    phase = *(i16 *)((char *)SpecialMoves + idx * 0x9c + 2);
  if (has2) {
    if (*(u8 *)(a + 0x1fc) & 0x80)
      dur = g_unk00964fb4;
    else
      dur = *(f32 *)(move + 0x94);
  } else {
    u8 c = *(u8 *)(move + 0x9a);
    if (c != 0xff)
      dur = AnimDuration(*(i16 *)(b + 0x15b0), phase, 0.0f, (f32)c, 0);
    else if (flag)
      dur = AnimDuration(*(i16 *)(b + 0x15b0), phase, 0.0f, 0.0f, 0);
    else
      dur = AnimDuration(*(i16 *)(b + 0x15b0), phase, 0.0f, 0.0f, 1);
  }
  Player_ClearContext((GameObject_s *)b, 0);
  *(u8 *)(b + 0x9db) = (u8)g_unk0096052c;
  *(u8 *)(b + 0x9de) = (u8)idx;
  *(char **)(b + 0x9a8) = a;
  *(i16 *)(b + 0x9d0) = phase;
  *(u8 *)(b + 0x9da) = (u8)ph;
  *(u32 *)(b + 0x9e4) &= 0xffbffdff;
  *(f32 *)(b + 0x98c) = (f64)dur / FUN_0062f230(b);
  if (flag) {
    i32 ang;
    ResetAnimPacket(b + 8, -1);
    ang = NuAtan2D(*(f32 *)(b + 0x5c) - *(f32 *)(a + 0x5c),
                   *(f32 *)(b + 0x64) - *(f32 *)(a + 0x64));
    *(i16 *)(a + 0x5a) = ang;
    *(u16 *)(b + 0x5a) = (u16)ang + 0x8000;
  }
  FUN_0062f420(*(i8 *)(b + 0x9de), a, (f32 *)(b + 0x97c));
}

static __forceinline u32 SpecialMoveFlag(char *obj, u32 bit) {
  i32 m = *(char *)(obj + 0x9de);
  if (m != -1)
    return *(u8 *)((char *)SpecialMoves + m * 0x9c + 0x74) & bit;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062fb60
static void FUN_0062fb60(char *obj) {
  if (SpecialMoveFlag(obj, 0x10)) {
    g_unk00ac745c = 1;
  }
  char *p = *(char **)(obj + 0x9a8);
  u8 t = *(u8 *)((char *)SpecialMoves + *(char *)(obj + 0x9de) * 0x9c + 0x98);
  i32 score = (t != 0xff ? 0x5a : 0) + 10;
  if (p != 0 && *(u8 *)(*(char **)(p + 0xb88) + 0xa) > 1) {
    ScoreMultiplier_IncrementMultiplier(p, 1, g_unk0096561c, g_unk00965620);
    ScoreMultiplier_DrawGameMessage(p, obj);
  }
  i32 dmg;
  if ((*(u8 *)(*(char **)(obj + 0x9a8) + 0x1fc) & 0x80) &&
      Player_HasInvincibility(*(char **)(obj + 0x9a8))) {
    dmg = 1;
  } else {
    dmg = -1;
  }
  ObjHitObj(*(char **)(obj + 0x9a8), obj, dmg, 0x1000, 0, 1);
  if (score > 0) {
    AddMiscPickups(obj + 0x80, -1, score, 0, 1);
  }
}

static inline i32 InContext0062fc50(char *obj, i32 context) {
  return context != -1 && *(char *)(obj + 0x9db) == context;
}

// FUNCTION: LEGOBATMAN 0x0062fc50
i32 FUN_0062fc50(char *obj) {
  if (g_unk00960528 != -1 && *(char *)(obj + 0x9db) == g_unk00960528 &&
      *(char *)(obj + 0x9de) != -1 && *(char **)(obj + 0x9a8) != 0 &&
      InContext0062fc50(*(char **)(obj + 0x9a8), g_unk0096052c)) {
    if (SpecialMoveFlag(obj, 4)) {
      FUN_0062fb60(*(char **)(obj + 0x9a8));
    }
    char *other = *(char **)(obj + 0x9a8);
    if (other != 0) {
      *(char *)(other + 0x9db) = -1;
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062fce0
void FUN_0062fce0(char *obj) {
  char *other;
  if ((g_unk00960528 != -1 && *(char *)(obj + 0x9db) == g_unk00960528 &&
       *(char *)(obj + 0x9de) != -1) ||
      (g_unk0096052c != -1 && *(char *)(obj + 0x9db) == g_unk0096052c)) {
    *(char *)(obj + 0x9db) = -1;
    other = *(char **)(obj + 0x9a8);
    if (other != 0) {
      if ((g_unk00960528 != -1 && *(char *)(other + 0x9db) == g_unk00960528 &&
           *(char *)(other + 0x9de) != -1) ||
          (g_unk0096052c != -1 && *(char *)(other + 0x9db) == g_unk0096052c)) {
        *(char *)(other + 0x9db) = -1;
      }
    }
  }
}

static __forceinline u32 SpecialMoveObjFlag(char *obj, u32 mask) {
  i32 idx = *(char *)(obj + 0x9de);
  if (idx != -1)
    return *(u8 *)((char *)SpecialMoves + idx * 0x9c + 0x74) & mask;
  return 0;
}

extern f32 FRAMETIME;
i32 PlayDoomedSfx(GameObject_s *object);
void FUN_005a0200(char *obj);
void FUN_005f4550(char *a, char *b, i32 c);
void FUN_005dd5a0(char *obj, f32 *vec, i32 a, f32 f, char *p0, char *p1, i32 b,
                  i32 c, i32 d);
void StunGameObject(GameObject_s *target, GameObject_s *by, f32 time,
                    i32 flags);

static __forceinline void SpecialMoveHitAround(char *obj, char *victim) {
  if (victim != 0) {
    f32 *pos = (f32 *)(obj + 0x80);
    f32 s = *(f32 *)(obj + 0x1dc) * 1.5;
    f32 mn[3];
    f32 mx[3];
    mn[0] = pos[0] - s;
    mn[2] = *(f32 *)(obj + 0x88) - s;
    mx[0] = pos[0] + s;
    mx[2] = *(f32 *)(obj + 0x88) + s;
    mn[1] = *(f32 *)(obj + 0x84) - s;
    mx[1] = *(f32 *)(obj + 0x84) + s;
    FUN_005dd5a0(victim, pos, 1, s, (char *)mn, (char *)mx, 0, 6, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x0062fd70
void FUN_0062fd70(char *obj) {
  if (g_unk0096052c != -1 && *(char *)(obj + 0x9db) == g_unk0096052c) {
    if (*(char **)(obj + 0x9a8) == 0) {
      *(char *)(obj + 0x9db) = -1;
      return;
    }
    char *other = *(char **)(obj + 0x9a8);
    char *move = (char *)SpecialMoves + *(char *)(obj + 0x9de) * 0x9c;
    f32 *anim = FUN_0062ef90((SMObj0062ef90 *)obj);
    if (anim != 0) {
      *(f32 *)(obj + 0x98c) = *(f32 *)(obj + 0x98c) - FRAMETIME;
      i32 t = *(u8 *)(move + 0x9b);
      if (t != -1 && !(*(u32 *)(obj + 0x9e4) & 0x400000) && *anim > (f32)t) {
        if (PlayDoomedSfx((GameObject_s *)obj) == 0)
          FUN_005a0200(obj);
        *(u32 *)(obj + 0x9e4) |= 0x400000;
      }
      AnimListFrame(*(CHARACTERMODEL_s **)(obj + 0x50), *(i16 *)(obj + 0x9d0),
                    0);
      if (*(f32 *)(obj + 0x98c) <= 0.0f) {
        if (*(char *)(obj + 0x9e1) == 0) {
          FUN_005f4550(*(char **)(obj + 0x9a8), obj, -1);
          *(char *)(obj + 0x9e1) = 1;
        }
        if (*(f32 *)(obj + 0x98c) <= 0.0f) {
          if (*(char *)(move + 0x9a) != -1)
            *(u32 *)(*(char **)(obj + 0x9a8) + 0x9e4) |= 0x200;
          if (SpecialMoveObjFlag(obj, 2)) {
            SpecialMoveHitAround(obj, other);
            FUN_0062fb60(obj);
          } else if (SpecialMoveObjFlag(obj, 0x80)) {
            *(char *)(obj + 0x9db) = -1;
            StunGameObject((GameObject_s *)obj, *(GameObject_s **)(obj + 0x9a8),
                           3.0f, 0x80200);
            return;
          }
          *(char *)(obj + 0x9db) = -1;
        }
      }
    }
  }
}

f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

// FUNCTION: LEGOBATMAN 0x0062ffc0
void FUN_0062ffc0(char *obj) {
  nuvec_s v = *(nuvec_s *)(obj + 0x80);
  SPECIALMOVE_s *move = &SpecialMoves[*(i8 *)(obj + 0x9de)];
  f32 *anim = FUN_0062ef90((SMObj0062ef90 *)obj);
  f32 a;
  f32 b;
  i32 c1 = 0;
  i32 c2 = 0;
  if (anim != 0) {
    f32 t = *anim;
    if ((i16)move->sfx != -1) {
      if ((i16)move->sfx_delay < FRAMETIME + t && (i16)move->sfx_delay > t &&
          move->next_phase == -1)
        FUN_005a0200(obj);
    }
    i32 m = *(char *)(obj + 0x9de);
    if (m >= 0 && m < SpecialMoveCount) {
      a = SpecialMoves[m].attacker_speed_x;
      b = SpecialMoves[m].attacker_speed_z;
    }
    c1 = a != 0.0f && t > (f32)move->start_attacker_trans_x &&
         t < (f32)move->end_attacker_trans_x;
    c2 = b != 0.0f && t > (f32)move->start_attacker_trans_z &&
         t < (f32)move->end_attacker_trans_z;
  }
  if (c1 || c2) {
    if (c1)
      v.x = a * *(f32 *)(obj + 0x1568);
    else
      v.x = 0.0f;
    v.y = *(f32 *)(obj + 0x1444);
    if (c2)
      v.z = b * *(f32 *)(obj + 0x1568);
    else
      v.z = 0.0f;
    NuVecRotateY((nuvec_s *)(obj + 0x1440), &v, *(u16 *)(obj + 0x5a));
    if (*(f32 *)(*(char **)(obj + 0x112c) + 0x28) > 0.0f &&
        FUN_0062eed0((SMObjView2_s *)obj) != 0) {
      f32 speed =
          AnimSpeedZ(*(CHARACTERMODEL_s **)(obj + 0x50),
                     SpecialMoves[*(i8 *)(obj + 0x9de)].attacker_move_action);
      if (speed <= 0.0f)
        speed = *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xac);
      *(f32 *)(obj + 0x1440) = NuSinApprox(*(u16 *)(obj + 0x246)) * speed;
      *(f32 *)(obj + 0x1448) =
          NuSinApprox(*(u16 *)(obj + 0x246) + 0x4000) * speed;
    }
    return;
  }
  if (*(f32 *)(*(char **)(obj + 0x112c) + 0x28) > 0.0f &&
      FUN_0062eed0((SMObjView2_s *)obj) != 0) {
    f32 speed =
        AnimSpeedZ(*(CHARACTERMODEL_s **)(obj + 0x50),
                   SpecialMoves[*(i8 *)(obj + 0x9de)].attacker_move_action);
    if (speed <= 0.0f)
      speed = *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xac);
    *(f32 *)(obj + 0x1440) = NuSinApprox(*(u16 *)(obj + 0x246)) * speed;
    *(f32 *)(obj + 0x1448) =
        NuSinApprox(*(u16 *)(obj + 0x246) + 0x4000) * speed;
  } else {
    *(f32 *)(obj + 0x1440) = 0.0f;
    *(f32 *)(obj + 0x68) = 0.0f;
    *(f32 *)(obj + 0x1448) = 0.0f;
    *(f32 *)(obj + 0x70) = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x006302c0
void FUN_006302c0(char *obj, f32 *out) {
  char *other = *(char **)(obj + 0x9a8);
  if (other != 0) {
    nuvec_s v;
    NuVecSub(&v, (nuvec_s *)(other + 0x5c), (nuvec_s *)(obj + 0x5c));
    if (*(char *)(other + 0x9db) == g_unk00960528 &&
        *(char **)(other + 0x9a8) == obj) {
      out[1] = v.y;
    } else {
      out[1] = 0.0f;
    }
  }
}

f32 NuFmin(f32 a, f32 b);
void PlayHurtSfx(GameObject_s *object);
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

// STUB: LEGOBATMAN 0x00630320
void FUN_00630320(char *obj) {
  f32 P, Q;
  f32 Za = 0.0f, Zb = 0.0f;
  i32 fA = 0, fB = 0, fC = 0, fD = 0;
  char *other = *(char **)(obj + 0x9a8);
  i32 idx;
  char *move;
  f32 Rx, Ry, Rz, Yv, dur, q;
  nuvec_s W;
  nuvec_s A = *(nuvec_s *)(other + 0x97c);
  f32 *fp;
  idx = *(i8 *)(obj + 0x9de);
  if (idx >= 0 && idx < g_unk00acd804) {
    P = *(f32 *)((char *)SpecialMoves + idx * 0x9c + 0x60);
    Q = *(f32 *)((char *)SpecialMoves + idx * 0x9c + 0x64);
  }
  move = (char *)SpecialMoves + idx * 0x9c;
  if (FUN_0062eed0((SMObjView2_s *)other))
    FUN_0062f420(idx, other, (f32 *)(obj + 0x97c));
  if (P != 0.0f || Q != 0.0f) {
    fp = FUN_0062ef90((SMObj0062ef90 *)obj);
    if (fp) {
      Yv = *fp;
      if (P != 0.0f && (f32) * (u8 *)(move + 0x78) <= Yv) {
        Za = NuFmin(Yv, (f32) * (u8 *)(move + 0x79));
        fA = 1;
      }
      if (Q != 0.0f && (f32) * (u8 *)(move + 0x7a) <= Yv) {
        Zb = NuFmin(Yv, (f32) * (u8 *)(move + 0x7b));
        fB = 1;
      }
      if (fA || fB) {
        if (fA) {
          dur = AnimDuration(*(i16 *)(obj + 0x15b0), *(i16 *)(obj + 0x3e),
                             (f32) * (u8 *)(move + 0x78), Za, 0);
          q = (f64)dur / FUN_0062f230(obj);
          W.x = q * P;
        } else {
          W.x = 0.0f;
        }
        if (fB) {
          dur = AnimDuration(*(i16 *)(obj + 0x15b0), *(i16 *)(obj + 0x3e),
                             (f32) * (u8 *)(move + 0x7a), Zb, 0);
          q = (f64)dur / FUN_0062f230(obj);
          W.z = q * Q;
        } else {
          W.z = 0.0f;
        }
        W.y = 0.0f;
        NuVecRotateY(&W, &W, *(u16 *)(other + 0x9ce));
        A.x = *(f32 *)(other + 0x97c) - W.x;
        A.z = *(f32 *)(other + 0x984) - W.z;
      }
    }
  }
  Rx = *(f32 *)(obj + 0x97c) + A.x;
  Rz = *(f32 *)(obj + 0x984) + A.z;
  if (*(i8 *)(other + 0x9db) == g_unk00960528 &&
      *(char **)(other + 0x9a8) == obj)
    Ry = *(f32 *)(other + 0x60);
  else
    Ry = *(f32 *)(obj + 0x60);
  if (Ry == 2000000.0)
    Ry = *(f32 *)(obj + 0x60);
  idx = *(i8 *)(obj + 0x9de);
  if (idx >= 0 && idx < g_unk00acd804) {
    P = *(f32 *)((char *)SpecialMoves + idx * 0x9c + 0x68);
    Q = *(f32 *)((char *)SpecialMoves + idx * 0x9c + 0x6c);
  }
  if (P != 0.0f || Q != 0.0f) {
    fp = FUN_0062ef90((SMObj0062ef90 *)obj);
    if (fp) {
      Yv = *fp;
      if (*(i16 *)(move + 0x8c) != -1) {
        f32 t = (f32) * (i16 *)(move + 0x8e);
        if (t > Yv && t < FRAMETIME + Yv)
          PlayHurtSfx((GameObject_s *)obj);
      }
      if (P != 0.0f && (f32) * (u8 *)(move + 0x7c) < Yv) {
        Za = NuFmin(Yv, (f32) * (u8 *)(move + 0x7d));
        fC = 1;
      }
      if (Q != 0.0f && (f32) * (u8 *)(move + 0x7e) < Yv) {
        Zb = NuFmin(Yv, (f32) * (u8 *)(move + 0x7f));
        fD = 1;
      }
      if (fC || fD) {
        if (fC) {
          dur = AnimDuration(*(i16 *)(obj + 0x15b0), *(i16 *)(obj + 0x3e),
                             (f32) * (u8 *)(move + 0x7c), Za, 0);
          q = (f64)dur / FUN_0062f230(obj);
          W.x = q * P;
        } else {
          W.x = 0.0f;
        }
        if (fD) {
          dur = AnimDuration(*(i16 *)(obj + 0x15b0), *(i16 *)(obj + 0x3e),
                             (f32) * (u8 *)(move + 0x7e), Zb, 0);
          q = (f64)dur / FUN_0062f230(obj);
          W.z = q * Q;
        } else {
          W.z = 0.0f;
        }
        W.y = 0.0f;
        NuVecRotateY(&W, &W, *(u16 *)(other + 0x9ce));
        Rx += W.x;
        Rz += W.z;
      }
    }
  }
  {
    f32 v = (Rx - *(f32 *)(obj + 0x5c)) * 10.0;
    *(f32 *)(obj + 0x1440) = v;
    *(f32 *)(obj + 0x68) = v;
    v = (Ry - *(f32 *)(obj + 0x60)) * 10.0;
    *(f32 *)(obj + 0x1444) = v;
    *(f32 *)(obj + 0x6c) = v;
    v = (Rz - *(f32 *)(obj + 0x64)) * 10.0;
    *(f32 *)(obj + 0x1448) = v;
    *(f32 *)(obj + 0x70) = v;
  }
  if (*(i8 *)(other + 0x9db) == g_unk00960528)
    *(u16 *)(obj + 0x5a) = *(u16 *)(other + 0x5a) + 0x8000;
}

struct BlowupTarget_s;
typedef struct CONTEXTOPPONENT_s {
  GameObject_s *object;
  BlowupTarget_s *blowup;
  u32 pad08[2];
} CONTEXTOPPONENT;
void SelectOpponent(GameObject_s *obj, f32 range, f32 extra_radius, i32 mode,
                    i32 gizmo_first, CONTEXTOPPONENT *ctx, u32 flags);
void FastWeaponOut(GameObject_s *obj, i32 force_sound);
void HitRumble(GameObject_s *object);
void TakeHitRumble(GameObject_s *object);
// GLOBAL: LEGOBATMAN 0x0095f728
extern u32 g_unk0095f728;
// GLOBAL: LEGOBATMAN 0x0095f72c
extern u32 g_unk0095f72c;
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;
// GLOBAL: LEGOBATMAN 0x00960578
extern i32 g_unk00960578;
// GLOBAL: LEGOBATMAN 0x00965608
extern f32 g_unk00965608;
// GLOBAL: LEGOBATMAN 0x00965614
extern f32 g_unk00965614;
// GLOBAL: LEGOBATMAN 0x00850fb4
extern f32 g_unk00850fb4;
extern i32 g_unk0096052c;
// GLOBAL: LEGOBATMAN 0x00965604
extern f32 PUNCHGAP;

// STUB: LEGOBATMAN 0x006308f0
static __declspec(noinline) void FUN_006308f0(f32 *gap, f32 *a, f32 *b) {
  *gap = PUNCHGAP;
  *a = g_unk00965608;
  *b = g_unk00965614;
}

// Keeps FUN_006308f0 alive and static until its caller is in this file.
void Unk_InlineUser_006308f0(f32 *v) { FUN_006308f0(&v[0], &v[1], &v[2]); }

// STUB: LEGOBATMAN 0x00630910
void FUN_00630910(char *obj, u32 mask, i32 a3, i32 a4, f32 dt) {
  i32 has_flag = 0;
  CONTEXTOPPONENT ctx;
  f32 *fp;
  f32 step;
  f32 frame;
  char *move;
  u32 m1, m2, m3;
  WorldInfo_CurrentlyActive();
  m1 = g_unk0095f72c;
  m3 = g_unk0095f730;
  m2 = g_unk0095f728;
  ctx.object = 0;
  ctx.blowup = 0;
  ctx.pad08[0] = 0;
  ctx.pad08[1] = 0;
  m3 &= mask;
  m1 &= mask;
  m2 &= mask;
  if (obj == 0)
    return;
  if (g_unk00960528 != -1 && *(i8 *)(obj + 0x9db) == g_unk00960528 &&
      *(i8 *)(obj + 0x9de) != -1) {
    move = (char *)SpecialMoves + *(i8 *)(obj + 0x9de) * 0x9c;
    if (!(*(u32 *)(obj + 0x9e4) & 0x200) && *(i32 *)(obj + 0x9a8) == 0) {
      if (*(u8 *)(obj + 0x1310) & 1)
        FastWeaponOut((GameObject_s *)obj, 1);
      *(i8 *)(obj + 0x9db) = -1;
      if (dt != 0.0f)
        *(f32 *)(obj + 0x1204) = 0.0f;
      return;
    }
    fp = FUN_0062ef90((SMObj0062ef90 *)obj);
    if (fp == 0)
      return;
    if (SpecialMove_AnimFlag2((SMObjView_s *)obj))
      has_flag = 1;
    {
      f32 d = FUN_0062f230(obj);
      step = FRAMETIME * 30.0 * *fp * d;
    }
    if (*(u8 *)(obj + 0x9d6) == 0 && *(f32 *)(move + 0x90) <= step) {
      if (m1)
        *(u8 *)(obj + 0x9d6) = 1;
      else if (m3)
        *(u8 *)(obj + 0x9d6) = 2;
      else if (m2)
        *(u8 *)(obj + 0x9d6) = 3;
    }
    if (!(*(u32 *)(obj + 0x9e4) & 0x40000000)) {
      frame = AnimListFrame(*(CHARACTERMODEL_s **)(obj + 0x50),
                            *(i16 *)(obj + 0x9d0), 3);
      if (frame >= 1.0f && frame <= *fp)
        *(u32 *)(obj + 0x9e4) |= 0x40000000;
    }
    if (!(*(u8 *)(obj + 0x9e4) & 0x40)) {
      frame = AnimListFrame(*(CHARACTERMODEL_s **)(obj + 0x50),
                            *(i16 *)(obj + 0x9d0), 0);
      if (frame > 0.0f && frame <= step) {
        void *anim = ((void **)*(char **)(*(char **)(obj + 0x50) +
                                          8))[*(i16 *)(obj + 0x9d0)];
        if (anim != 0) {
          *(u32 *)(obj + 0x9e4) |= 0x40;
          *(u8 *)(obj + 0x1327) =
              *((u8 *)(((void **)*(char **)(*(char **)(obj + 0x50) +
                                            8))[*(i16 *)(obj + 0x9d0)]) +
                0xa);
          *(u32 *)(obj + 0x1310) |= 0x800;
        }
      }
    }
    *(f32 *)(obj + 0x98c) -= FRAMETIME;
    {
      i32 span = *(i32 *)(move + 0x88);
      u32 angle;
      if (span != 0) {
        i32 lo = *(u8 *)(move + 0x82);
        i32 hi = *(u8 *)(move + 0x83);
        if (*fp < (f32)lo) {
          angle = lo;
        } else {
          f32 slope = (f32)(span / (hi - lo));
          f32 x = (f32)hi < *fp ? (f32)hi : *fp;
          f32 t = (f32)lo - x;
          u16 old = *(u16 *)(obj + 0x9ce);
          *(u16 *)(obj + 0x5a) = (u16)((f32)old + t * slope);
          angle = old;
        }
      } else {
        angle = *(u16 *)(obj + 0x5a);
      }
      *(u32 *)(obj + 0x97c) = *(u32 *)(obj + 0x80);
      *(u32 *)(obj + 0x980) = *(u32 *)(obj + 0x84);
      *(u32 *)(obj + 0x984) = *(u32 *)(obj + 0x88);
      *(u16 *)(obj + 0x9ce) = (u16)angle;
    }
    if (FUN_0062eed0((SMObjView2_s *)obj) &&
        0.0f < *(f32 *)(*(char **)(obj + 0x112c) + 0x28))
      *(u32 *)(obj + 0x9e4) |= 0x400;
    else
      *(u32 *)(obj + 0x9e4) &= ~0x400u;
    if (0.0f < *(f32 *)(obj + 0x98c) &&
        (has_flag == 0 || *(u8 *)(obj + 0x9d6) == 0))
      return;
    if (*(i8 *)(move + 0x98) != -1 && *(i32 *)(obj + 0x9a8) != 0) {
      u8 phase = *(u8 *)(obj + 0x9d6);
      i32 type = phase == 1 ? 0 : ((phase != 2 ? 0x200 : 0) + 0x200);
      i32 next = FUN_0062f510(obj, *(char **)(obj + 0x9a8), type,
                              *(i8 *)(move + 0x98) + 1);
      if (next != -1 && ((void **)*(char **)(*(char **)(obj + 0x50) + 0xc))[*(
                            i16 *)((char *)SpecialMoves + next * 0x9c)] != 0) {
        FUN_0062f750(obj, *(char **)(obj + 0x9a8), next, 0);
      } else {
        i32 m;
        if (has_flag)
          FUN_0062fc50(obj);
        m = *(i8 *)(obj + 0x9de);
        *(i8 *)(obj + 0x9db) = -1;
        if (m != -1 && (*(u8 *)((char *)SpecialMoves + m * 0x9c + 0x74) & 8)) {
          char *other = *(char **)(obj + 0x9a8);
          if (other != 0 && (*(u8 *)(other + 0x1fc) & 0x80))
            TakeHitRumble((GameObject_s *)obj);
          HitRumble((GameObject_s *)obj);
        }
      }
    } else {
      i32 m = *(i8 *)(obj + 0x9de);
      *(i8 *)(obj + 0x9db) = -1;
      if (m != -1 && (*(u8 *)((char *)SpecialMoves + m * 0x9c + 0x74) & 8)) {
        char *other = *(char **)(obj + 0x9a8);
        if (other != 0 && (*(u8 *)(other + 0x1fc) & 0x80))
          TakeHitRumble((GameObject_s *)obj);
        HitRumble((GameObject_s *)obj);
      }
    }
    if (*(i8 *)(obj + 0x9db) == -1) {
      if (*(u8 *)(obj + 0x1310) & 1)
        FastWeaponOut((GameObject_s *)obj, 1);
      if (dt != 0.0f)
        *(f32 *)(obj + 0x1204) = 0.0f;
    }
    return;
  }
  if (!(*(u8 *)(obj + 0x1fc) & 0x80))
    return;
  if (dt != 0.0f && 0.0f < *(f32 *)(obj + 0x1204)) {
    *(f32 *)(obj + 0x1204) -= FRAMETIME;
    return;
  }
  if (*(u8 *)(obj + 0x24d) == 0 || *(i8 *)(obj + 0x9db) != -1)
    return;
  {
    i32 idx = -1;
    i32 anim = mask;
    char *target;
    if (m3) {
      nuvec_s rot;
      NuVecRotateY(&rot, &v001, *(u16 *)(obj + 0x246));
    }
    SelectOpponent((GameObject_s *)obj, g_unk00965614, g_unk00965608, 1,
                   *(u8 *)(obj + 0x1420) == 5, &ctx, 3);
    target = (char *)ctx.object;
    if (target == 0)
      return;
    if (*(i8 *)(target + 0x9db) == g_unk0096052c)
      return;
    if (g_unk00960578 != -1) {
      if (*(i8 *)(target + 0x9db) == g_unk00960578)
        return;
      if (*(u32 *)(target + 0x1418) & 0x4000)
        return;
    }
    if (m1) {
      idx = FUN_0062f510(obj, target, 0, 0);
      if (idx != -1)
        anim = FUN_0062f130(idx);
    }
    if (idx == -1 && m3) {
      idx = FUN_0062f510(obj, target, 0x200, 0);
      if (idx == -1)
        return;
      anim = FUN_0062f130(idx);
    }
    if (idx == -1)
      return;
    if (((void **)*(char **)(*(char **)(obj + 0x50) + 0xc))[anim] == 0)
      return;
    {
      f32 dur = AnimDuration(*(i16 *)(obj + 0x15b0), anim, 0.0f, 0.0f, 0);
      f32 r = (f64)dur / FUN_0062f230(obj);
      if (!(r > g_unk00850fb4))
        return;
    }
    if (!(*(u8 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x14c) & 0x80))
      ResetAnimPacket(obj + 8, -1);
    if (!(*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x148) &
          0x20000))
      FUN_005a0200(obj);
    FUN_0062f750(obj, target, idx, 1);
  }
}
