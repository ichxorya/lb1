// gameapi/gamemessages_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "gameapi_types.h"
#include <stdio.h>
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005d30c0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005d30e0
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x005d3120
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005d31c0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005d31d0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef struct ADDGAMEMSG_s {
  char *text;               // 0x00
  nuvec_s *position;        // 0x04
  nuvec_s *target_position; // 0x08
  f32 scale;                // 0x0c
  f32 target_scale;         // 0x10
  u8 red;                   // 0x14
  u8 green;                 // 0x15
  u8 blue;                  // 0x16
  u8 pad17;
  u32 flags;    // 0x18
  f32 duration; // 0x1c
  f32 f20;
  u16 pad24;
  u16 icon;
  u32 *special;
  u32 score;
  f32 c4;
  f32 c8;
  u32 w38, w3c, w40;
  void *fn44;
  void (*end_fn)(void *);
  u8 player;
  u8 allow_temp;
  u8 b4e;
  u8 b4f;
} ADDGAMEMSG;

// GLOBAL: LEGOBATMAN 0x00960c98
extern ADDGAMEMSG AddGameMsg_Default;

void *AddGameMsg(ADDGAMEMSG *message);

struct Unk5d31f0Slot {
  u8 active;
  char pad1[0x117];
};
extern Unk5d31f0Slot g_unk00abe3f4[128];

// FUNCTION: LEGOBATMAN 0x005d31f0
void ClearUnk5d31f0Slots(void) {
  Unk5d31f0Slot *p;
  for (p = g_unk00abe3f4; (i32)p < (i32)(g_unk00abe3f4 + 128); p++) {
    p->active = 0;
  }
}

struct AGMSpecial {
  void *scene;
  void *special;
  void *display_special;
};

typedef struct AGMSlot {
  char *text;
  char text_buffer[0x78];
  nuvec_s position_a;
  nuvec_s target_position;
  nuvec_s position;
  nuvec_s start_position;
  f32 scale_initial;
  f32 target_scale;
  f32 scale_start;
  f32 scale_current;
  f32 elapsed;
  f32 duration;
  f32 c4;
  f32 c8;
  f32 scale_multiplier;
  f32 f_d0;
  f32 parameter_d4;
  u32 flags;
  u32 score;
  u16 e0, e2, e4;
  u16 icon;
  AGMSpecial special;
  u8 red, green, blue, alpha, f8, pad_f9;
  u16 pfa;
  u8 active, has_start, expired, pff, b100, player_index, b102, b103;
  u32 w104, w108, w10c, w110;
  void (*end_fn)(void *);
} AGMSlot;

struct GAMEMESSAGE_s;
extern GAMEMESSAGE_s GameMsgs[];
extern i32 GameMessageIndex;
int NuSpecialExistsFn(void *sp);

// FUNCTION: LEGOBATMAN 0x005d3210
void *AddGameMsg(ADDGAMEMSG *message) {
  AGMSlot *slot;
  AGMSlot fallback;
  i32 temporary = 0;
  f32 best = 1000000.0f;
  f32 value;
  i32 index = GameMessageIndex;
  i32 slot_index = -1;
  i32 count;
  i32 text_index;
  i32 length;
  for (count = 0; count < 128; ++count) {
    slot = &((AGMSlot *)GameMsgs)[index];
    if (slot->active == 0) {
      GameMessageIndex = index;
      goto found;
    }
    if (!(slot->flags & 0x1000)) {
      if (slot->expired != 0) {
        value = 1.0f;
      } else {
        value = NuFdiv(slot->elapsed, slot->duration);
      }
      if (slot_index == -1 || value > best) {
        best = value;
        slot_index = index;
      }
    }
    ++index;
    if (index == 128) {
      index = 0;
    }
  }
  if (slot_index == -1 && message->allow_temp != 0) {
    slot = &fallback;
    memset(slot, 0, sizeof(AGMSlot));
    temporary = 1;
  } else {
    if (slot_index != -1) {
      GameMessageIndex = slot_index;
    }
    slot = &((AGMSlot *)GameMsgs)[GameMessageIndex];
  }
found:
  if (slot->active != 0 && slot->score > 0 &&
      (slot->player_index == 0 || slot->player_index == 1) &&
      slot->end_fn != NULL) {
    slot->end_fn(slot);
  }
  slot->text = NULL;
  text_index = 0;
  if (message->special != NULL) {
    if (!NuSpecialExistsFn(message->special)) {
      return NULL;
    }
  } else if (message->text != NULL) {
    length = NuStrLen(message->text);
    if (message->flags & 0x2000) {
      if (length < 1) {
        return NULL;
      }
      slot->text = message->text;
    } else {
      for (; text_index < 0x77 && text_index < length; ++text_index) {
        slot->text_buffer[text_index] = message->text[text_index];
      }
      if (text_index == 0) {
        return NULL;
      }
    }
  } else {
    return NULL;
  }
  slot->text_buffer[text_index] = 0;
  slot->parameter_d4 = 0.0f;
  slot->position = *message->position;
  slot->position_a = slot->position;
  slot->scale_initial = slot->scale_start = message->scale;
  slot->elapsed = 0.0f;
  if (message->flags & 0x80) {
    slot->duration = 0.0f;
  } else {
    slot->duration = message->duration;
  }
  slot->red = message->red;
  slot->green = message->green;
  slot->blue = message->blue;
  slot->alpha = slot->f8 = message->pad17;
  slot->flags = message->flags;
  if (message->target_position != NULL) {
    slot->target_position = *message->target_position;
  } else {
    slot->target_position = *message->position;
  }
  slot->target_scale = message->target_scale;
  if (slot->flags & 1) {
    slot->has_start = 0;
  } else {
    slot->scale_current = slot->scale_start;
    slot->start_position = slot->position;
    slot->has_start = 1;
    slot->pff = 0;
  }
  slot->expired = 0;
  slot->active = 1;
  slot->b100 = message->b4f;
  slot->icon = message->icon;
  if (message->special != NULL) {
    slot->special = *(AGMSpecial *)message->special;
  } else {
    memset(&slot->special, 0, sizeof(slot->special));
  }
  slot->player_index = message->player;
  slot->score = message->score;
  slot->c4 = message->c4;
  slot->c8 = message->c8;
  slot->e0 = 0;
  slot->e2 = 0;
  slot->e4 = 0;
  slot->pfa = 0;
  slot->w104 = message->w38;
  slot->w108 = message->w3c;
  slot->w10c = message->w40;
  slot->end_fn = message->end_fn;
  slot->w110 = (u32)message->fn44;
  slot->b103 = message->allow_temp;
  slot->b102 = message->b4e;
  slot->f_d0 = message->f20;
  slot->scale_multiplier = 1.0f;
  if (temporary) {
    if (slot->end_fn != NULL) {
      slot->end_fn(slot);
    }
    return NULL;
  }
  return slot;
}

// FUNCTION: LEGOBATMAN 0x005d3640
void *AddGameMessage(char *text, nuvec_s *position, float scale,
                     nuvec_s *target_position, float target_scale,
                     unsigned char red, unsigned char green, unsigned char blue,
                     u32 flags, float duration) {
  ADDGAMEMSG message = AddGameMsg_Default;
  message.text = text;
  message.position = position;
  message.target_position = target_position;
  message.scale = scale;
  message.target_scale = target_scale;
  message.red = red;
  message.green = green;
  message.blue = blue;
  message.flags = flags;
  message.duration = duration;
  return AddGameMsg(&message);
}

extern f32 g_unk00a95fe0;

// FUNCTION: LEGOBATMAN 0x005d36c0
void UpdateGameMessages(void) {
  AGMSlot *message = (AGMSlot *)GameMsgs;
  void (*callback)(void *);
  f32 progress;
  u32 flags;
  i32 index;
  for (index = 0; index < 128; ++index, ++message) {
    if (message->active == 0) {
      continue;
    }
    if (message->expired != 0) {
      callback = message->end_fn;
      message->active = 0;
      if (callback != NULL && message->b103 == 0) {
        callback(message);
      }
      continue;
    }
    if ((message->flags & 0x80) != 0) {
      message->expired = 1;
      message->elapsed = message->duration = 1.0f;
    }
    if (message->f_d0 > 0.0f) {
      message->f_d0 -= g_unk00a95fe0;
      if (message->f_d0 <= 0.0f) {
        callback = (void (*)(void *))message->w104;
        if (callback != NULL) {
          callback(message);
        }
      }
      continue;
    }
    if (!(message->elapsed < message->duration)) {
      continue;
    }
    message->elapsed = message->elapsed + g_unk00a95fe0;
    if (message->elapsed >= message->duration) {
      callback = message->end_fn;
      message->elapsed = message->duration;
      message->expired = 1;
      if (callback != NULL && message->b103 != 0) {
        callback(message);
      }
    }
    flags = message->flags;
    if ((flags & 0x50) != 0) {
      f32 ratio = message->elapsed / message->duration;
      if ((flags & 0x100) != 0) {
        progress = 1.0f - NuSinApprox(0x4000 - (i32)(ratio * -16384.0));
      } else if ((flags & 0x200) != 0) {
        progress = NuSinApprox((i32)(ratio * 16384.0));
      } else if ((flags & 0x400) != 0) {
        progress = NuSinApprox((i32)(ratio * 32768.0));
      } else if ((flags & 0x800) != 0) {
        progress = 1.0f - NuSinApprox((i32)(ratio * 32768.0));
      } else {
        progress = ratio;
      }
      if ((flags & 0x10) != 0) {
        message->position.x =
            (message->target_position.x - message->position_a.x) * progress +
            message->position_a.x;
        message->position.y =
            (message->target_position.y - message->position_a.y) * progress +
            message->position_a.y;
        message->position.z =
            (message->target_position.z - message->position_a.z) * progress +
            message->position_a.z;
      }
      if ((flags & 0x40) != 0) {
        message->scale_start =
            (message->target_scale - message->scale_initial) * progress +
            message->scale_initial;
      }
    }
    if ((flags & 0x8000) != 0) {
      message->alpha =
          (u8)(NuSinApprox(0x4000 - (i32)(message->elapsed / message->duration *
                                          -16384.0)) *
               message->f8);
    } else if ((flags & 0x4000) != 0) {
      message->alpha =
          (u8)((1.0f - message->elapsed / message->duration) * message->f8);
    }
    callback = (void (*)(void *))message->w108;
    if (callback != NULL) {
      callback(message);
    }
  }
}

struct GameObject_s;

typedef struct DETONATOR_s {
  nuvec_s pos; // 0x00
  u32 padc[(0x24 - 0xc) / 4];
  GameObject_s *owner; // 0x24
  u8 pad28;
  u8 flags; // 0x29
  u8 pad2a[0x30 - 0x2a];
  f32 timer;               // 0x30
  GameObject_s *character; // 0x34
  void *node;              // 0x38
  u32 pad3c[(0x5c - 0x3c) / 4];
  u8 f5c; // 0x5c
  u8 pad5d[3];
} DETONATOR_s;

typedef struct DETONATORTYPE_s {
  f32 f00;         // 0x00
  f32 f04;         // 0x04
  u16 u08;         // 0x08
  u16 u0a;         // 0x0a
  i16 light;       // 0x0c
  u16 u0e;         // 0x0e
  u32 v10[3];      // 0x10
  u16 pad1c;       // 0x1c
  u16 u1e;         // 0x1e
  u16 u20;         // 0x20
  u16 u22;         // 0x22
  u16 u24;         // 0x24
  u16 u26;         // 0x26
  u16 u28;         // 0x28
  u16 u2a;         // 0x2a
  char name[0x10]; // 0x2c
  u32 u3c;         // 0x3c
} DETONATORTYPE;

typedef struct DETONATORSYS_s {
  DETONATOR_s *detonators; // 0x00
  DETONATORTYPE bombs[3];  // 0x04, 0x40 each (GetBombLight shl 6, bound 0xc5)
  u8 count;                // 0xc4
  u8 bomb_count;           // 0xc5
  u8 padc6[2];
  i16 param_c8;                             // 0xc8
  i16 param_ca;                             // 0xca
  i16 param_cc;                             // 0xcc
  i16 param_ce;                             // 0xce
  void (*callback)(DETONATOR_s *, float &); // 0xd0
} DETONATORSYS_s;

// GLOBAL: LEGOBATMAN 0x00ac6f48
extern DETONATORSYS_s *Detonator;

// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;

// 0x118 bytes per message; only the fields FindGameMsgs reads are declared.
typedef struct GAMEMESSAGE_s {
  u8 pad000[0x94];
  u8 f94;
  u8 pad95[0xfc - 0x95];
  u8 active; // 0xfc
  u8 padfd[0x101 - 0xfd];
  i8 player; // 0x101
  i8 type;   // 0x102
  u8 pad103[0x118 - 0x103];
} GAMEMESSAGE_s;

// GLOBAL: LEGOBATMAN 0x00abe2f8
extern GAMEMESSAGE_s GameMsgs[128];

void NuCameraTransformScreenClip(NUVEC *screen, NUVEC *world, i32 count,
                                 NUMTX *matrix);

static f32 GameMessagesFabs(f32 f) {
  f32 rv;

  *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
  return rv;
}

// FUNCTION: LEGOBATMAN 0x005d39a0
void FUN_005d39a0(nuvec_s *camera_position, nuvec_s *camera_right,
                  nuvec_s *camera_direction) {
  AGMSlot *message = (AGMSlot *)GameMsgs;
  AGMSlot *end = message + 128;
  for (; message != end; ++message) {
    nuvec_s target;
    nuvec_s transformed;
    f32 width;
    f32 y;
    if (message->active == 0 || message->has_start != 0) {
      continue;
    }
    NuCameraTransformScreenClip(&message->start_position, &message->position, 1,
                                NULL);
    y = message->position.y;
    if (((message->position.x - camera_position->x) * camera_direction->x) +
            (y - camera_position->y) * camera_direction->y +
            (message->position.z - camera_position->z) * camera_direction->z <=
        0.0) {
      message->pff = 1;
    } else {
      message->pff = 0;
      if ((message->flags & 4) != 0) {
        f32 x;
        target.x = message->position.x + camera_right->x * message->scale_start;
        target.y = message->position.y + camera_right->y * message->scale_start;
        target.z = message->position.z + camera_right->z * message->scale_start;
        NuCameraTransformScreenClip(&transformed, &target, 1, NULL);
        x = transformed.x;
        width = GameMessagesFabs(message->start_position.x - x);
        message->scale_current = (f32)(width * 0.5249999761581421);
      }
    }
    if ((message->flags & 2) == 0) {
      message->has_start = 1;
    }
    message->start_position.z = 1.0f;
  }
}

struct nuhspecial_s;
i32 DrawPanel3DObject(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y,
                      f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                      nuhspecial_s *special, i32 rotate_order, f32 alpha);
i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y,
                             f32 scale_z, u16 rotate_x, u16 rotate_y,
                             u16 rotate_z, nuhspecial_s *special,
                             i32 rotate_order);
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
              u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);

// GLOBAL: LEGOBATMAN 0x00ac6efc
extern nuhspecial_s *(*g_unk00ac6efc)(void *message);

// FUNCTION: LEGOBATMAN 0x005d3ab0
void DrawGameMessages(void) {
  AGMSlot *message = (AGMSlot *)GameMsgs;
  i32 index;
  for (index = 0; index < 128; ++index, ++message) {
    u32 flags;
    f32 progress;
    f32 scale;
    nuvec_s position;
    if (message->active == 0) {
      continue;
    }
    if (message->pff != 0 && (message->flags & 0x40000) == 0) {
      continue;
    }
    if (message->f_d0 > 0.0f) {
      continue;
    }
    if (!(message->elapsed < message->duration) && message->expired == 0) {
      continue;
    }

    flags = message->flags;
    f32 ratio = message->elapsed / message->duration;
    if ((flags & 0x100) != 0) {
      progress = 1.0f - NuSinApprox(0x4000 - (i32)(ratio * -16384.0));
    } else if ((flags & 0x200) != 0) {
      progress = NuSinApprox((i32)(ratio * 16384.0));
    } else if ((flags & 0x400) != 0) {
      progress = NuSinApprox((i32)(ratio * 32768.0));
    } else if ((flags & 0x800) != 0) {
      progress = 1.0f - NuSinApprox((i32)(ratio * 32768.0));
    } else {
      progress = ratio;
    }

    scale = (flags & 5) == 5 ? message->scale_current : message->scale_start;
    position = message->start_position;
    if (message->parameter_d4 != 0.0f && message->pff == 0) {
      if (position.x < -message->parameter_d4) {
        position.x = -message->parameter_d4;
      } else if (position.x > message->parameter_d4) {
        position.x = message->parameter_d4;
      }
      if (position.y < -message->parameter_d4) {
        position.y = -message->parameter_d4;
      } else if (position.y > message->parameter_d4) {
        position.y = message->parameter_d4;
      }
    }

    if ((flags & 8) != 0) {
      if (message->w10c != 0) {
        ((void (*)(void *))message->w10c)(message);
      }
      position.x =
          position.x + (message->target_position.x - position.x) * progress;
      position.y =
          position.y + (message->target_position.y - position.y) * progress;
      position.z =
          position.z + (message->target_position.z - position.z) * progress;
    }
    if ((message->flags & 0x20) != 0) {
      scale += (message->target_scale - scale) * progress;
    }
    position.x += message->c4;
    position.z += message->c8;

    if (message->w110 != 0) {
      ((void (*)(void *, nuvec_s *, f32))message->w110)(message, &position,
                                                        scale);
      continue;
    }

    if (NuSpecialExistsFn(&message->special) != 0) {
      u32 draw_flags = message->flags;
      if ((draw_flags & 0x20000) != 0) {
        DrawPanel3DObjectNoAlpha(position.x, position.y, position.z, scale,
                                 scale, scale, message->e0, message->e2,
                                 message->e4, (nuhspecial_s *)&message->special,
                                 2);
      } else {
        f32 alpha =
            (draw_flags & 0x10000) != 0 ? message->alpha * 0.0078125 : 1.0f;
        DrawPanel3DObject(position.x, position.y, position.z, scale, scale,
                          scale, message->e0, message->e2, message->e4,
                          (nuhspecial_s *)&message->special, 2, alpha);
      }
      if (g_unk00ac6efc != NULL) {
        nuhspecial_s *extra = g_unk00ac6efc(message);
        if (extra != NULL && NuSpecialExistsFn(extra) != 0) {
          u32 extra_flags = message->flags;
          if ((extra_flags & 0x20000) != 0) {
            DrawPanel3DObjectNoAlpha(position.x, position.y, position.z, scale,
                                     scale, scale, message->e0, message->e2,
                                     message->e4, extra, 2);
          } else {
            f32 alpha = (extra_flags & 0x10000) != 0
                            ? message->alpha * 0.0078125
                            : 1.0f;
            DrawPanel3DObject(position.x, position.y, position.z, scale, scale,
                              scale, message->e0, message->e2, message->e4,
                              extra, 2, alpha);
          }
        }
      }
    } else {
      char *text = message->text != NULL ? message->text : message->text_buffer;
      if (text != NULL) {
        Text3DEx(text, position.x, position.y, position.z, scale, scale, scale,
                 message->b100, message->red, message->green, message->blue,
                 message->alpha);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005d3f60
int FindGameMsgs(int type, int unused, int clear, int player,
                 GAMEMESSAGE_s *exclude, GAMEMESSAGE_s **out) {
  i32 count = 0;
  i32 index;
  for (index = 0; index < 128; ++index) {
    GAMEMESSAGE_s *message = &GameMsgs[index];
    if (message->active != 0 && message->type == type &&
        &GameMsgs[index] != exclude &&
        (player == -1 || message->player == player)) {
      if (out != 0) {
        out[count] = message;
      }
      ++count;
      if (clear != 0) {
        GameMsgs[index].active = 0;
      }
    }
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x005d3fd0
void AddGameMsgCount(nuvec_s *position, i32 count, i32 total, unsigned char red,
                     unsigned char green, unsigned char blue,
                     float field_0xd4) {
  char text[32];
  sprintf(text, "%i/%i", count, total);

  void *message = position != 0
                      ? AddGameMessage(text, position, 0.6f, 0, 0.8f, red,
                                       green, blue, 0x4023, 1.0f)
                      : AddGameMessage(text, &v001, 0.6f, 0, 0.8f, red, green,
                                       blue, 0x4020, 1.0f);
  if (message != 0) {
    *(float *)((char *)message + 0xd4) = field_0xd4;
    *(float *)((char *)message + 0xd0) = 0.1f;
  }
}

void AddFancyMessageRGB(char *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4,
                        i32 arg5, u8 arg6, u8 arg7, u8 arg8);

struct GAMECAMERA_s;
extern GAMECAMERA_s *GameCam;
void GameAudio_PlaySfx(i32 sfx, void *position, i32 flags, i32 volume);
void NewRumbleAllPlayers(f32 a, f32 b, i32 c, i32 d);
void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration,
                      f32 speed);

// FUNCTION: LEGOBATMAN 0x005d40a0
void AddFancyMessageRGB(char *text, f32 x, f32 y, f32 scale, f32 duration,
                        i32 message_id, u8 red, u8 green, u8 blue) {
  nuvec_s position;
  f32 doubled_scale;
  f64 half_scale;
  if (message_id != 0) {
    GameAudio_PlaySfx(0x3f, 0, 0, 0);
    GameAudio_PlaySfx(0x39, 0, 0, 0);
    NewRumbleAllPlayers(0.7f, 0.0f, 0, 0);
    GameCam_NewShake(GameCam, 1.0f, 1.0f, 1.0f);
  }
  doubled_scale = (f64)scale + (f64)scale;
  position.x = x;
  position.y = y;
  position.z = 1.0f;
  half_scale = (f64)doubled_scale * 0.5;
  AddGameMessage(text, &position, doubled_scale, &position,
                 doubled_scale + half_scale, red, green, blue, 0x4020,
                 duration);
  AddGameMessage(text, &position, doubled_scale, &position,
                 doubled_scale - half_scale, red, green, blue, 0x4020,
                 duration);
}

// from saga-pc legoapi/gamemessages.cpp
// FUNCTION: LEGOBATMAN 0x005d41c0
void AddFancyMessage(char *text, float x, float y, float scale, float duration,
                     i32 message_id, i32 colour_type) {
  u8 red;
  u8 green;
  u8 blue;
  red = 0xff;
  if (colour_type != 0) {
    blue = 0xff;
    green = 0xff;
  } else {
    green = 0xbf;
    blue = 0;
  }
  AddFancyMessageRGB(text, x, y, scale, duration, message_id, red, green, blue);
}

struct FancyView_005d4480 {
  char pad0[0xf4];
  u8 f4;
  u8 f5;
  u8 f6;
  u8 f7;
  char pad1[0x100 - 0xf8];
  u8 f100;
};
int FUN_0073c990(float v);
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
              u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
extern char *g_unk00a95800;
// The pooled (f64)0.3f; naming it keeps the multiply ahead of the add.
// GLOBAL: LEGOBATMAN 0x00851460
extern const f64 g_unk00851460;

struct Unk005d4220Opts {
  char pad0[0xc];
  u8 fc;
};
// GLOBAL: LEGOBATMAN 0x00ab0578
extern Unk005d4220Opts *g_unk00ab0578;
// GLOBAL: LEGOBATMAN 0x00a957fc
extern char *g_unk00a957fc;

// FUNCTION: LEGOBATMAN 0x005d4220
void FUN_005d4220(FancyView_005d4480 *v, nuvec_s *pos, f32 scale) {
  f32 size = g_unk00ab0578 != 0 && g_unk00ab0578->fc != 0 ? 0.85f : 1.0f;
  f32 width = size * 0.25;
  i32 alpha = (i64)((NuSinApprox((i32)(u16)(i32)(NuFmod(g_unk00a96028, 0.25f) *
                                                 4.0 * 65536.0)) *
                         (f64)0.2f +
                     (f64)0.8f) *
                    (i32)v->f7);
  f64 rise = scale * g_unk00851460;
  Text3DEx(g_unk00a95800, pos->x, pos->y + rise, pos->z, scale, scale, scale,
           v->f100, v->f4, v->f5, v->f6, alpha);
  Text3DEx(g_unk00a957fc, pos->x, pos->y - rise, pos->z, scale, scale, scale,
           v->f100, v->f4, v->f5, v->f6, alpha);
  Text3DEx(">", pos->x - scale * width, pos->y, pos->z, scale, scale, scale,
           v->f100, v->f4, v->f5, v->f6, alpha);
  Text3DEx("<", pos->x + scale * width, pos->y, pos->z, scale, scale, scale,
           v->f100, v->f4, v->f5, v->f6, alpha);
}

// FUNCTION: LEGOBATMAN 0x005d4480
void FUN_005d4480(FancyView_005d4480 *v, nuvec_s *pos, f32 scale) {
  i32 alpha = (i64)((NuSinApprox((i32)(u16)(i32)(NuFmod(g_unk00a96028, 0.25f) *
                                                 4.0 * 65536.0)) *
                         (f64)0.2f +
                     (f64)0.8f) *
                    (i32)v->f7);
  u8 g = v->f5;
  u8 r = v->f4;
  u8 b = v->f6;
  u8 al = v->f100;
  Text3DEx(g_unk00a95800, pos->x, pos->y + scale * g_unk00851460, pos->z, scale,
           scale, scale, al, r, g, b, alpha);
}

// FUNCTION: LEGOBATMAN 0x005d5670
void DetonatorSys_RegisterCallbacks(void (*callback)(DETONATOR_s *, float &)) {
  if (Detonator != 0)
    Detonator->callback = callback;
}

typedef struct DETV3_s {
  u32 a, b, c;
} DETV3;

// FUNCTION: LEGOBATMAN 0x005d5690
u16 DetonatorSys_RegisterType(DETONATORTYPE *type) {
  if (Detonator != 0 && Detonator->bomb_count < 3) {
    Detonator->bombs[Detonator->bomb_count].u08 = type->u08;
    Detonator->bombs[Detonator->bomb_count].f00 = type->f00;
    Detonator->bombs[Detonator->bomb_count].f04 = type->f04;
    Detonator->bombs[Detonator->bomb_count].u0a = type->u0a;
    Detonator->bombs[Detonator->bomb_count].light = type->light;
    Detonator->bombs[Detonator->bomb_count].u0e = type->u0e;
    *(DETV3 *)Detonator->bombs[Detonator->bomb_count].v10 = *(DETV3 *)type->v10;
    Detonator->bombs[Detonator->bomb_count].u28 = type->u28;
    Detonator->bombs[Detonator->bomb_count].u2a = type->u2a;
    if (type->name[0] != 0)
      NuStrNCpy(Detonator->bombs[Detonator->bomb_count].name, type->name, 16);
    else
      NuStrCpy(Detonator->bombs[Detonator->bomb_count].name, "default");
    Detonator->bombs[Detonator->bomb_count].u1e = type->u1e;
    Detonator->bombs[Detonator->bomb_count].u20 = type->u20;
    Detonator->bombs[Detonator->bomb_count].u22 = type->u22;
    Detonator->bombs[Detonator->bomb_count].u24 = type->u24;
    Detonator->bombs[Detonator->bomb_count].u26 = type->u26;
    Detonator->bombs[Detonator->bomb_count].u3c = type->u3c;
    Detonator->bomb_count++;
    return Detonator->bomb_count - 1;
  }
  return 0xffff;
}

// FUNCTION: LEGOBATMAN 0x005d5890
void DetonatorSys_Init(int count, int a, int b, int c, int d, variptr_u *buf,
                       variptr_u end) {
  if (count < 1)
    return;
  buf->addr = (buf->addr + 3) & ~3;
  Detonator = (DETONATORSYS_s *)buf->addr;
  buf->addr = (buf->addr + sizeof(DETONATORSYS_s) + 3) & ~3;
  Detonator->detonators = (DETONATOR_s *)buf->addr;
  Detonator->count = count;
  Detonator->param_c8 = a;
  Detonator->param_ca = b;
  Detonator->param_cc = c;
  Detonator->param_ce = d;
  buf->addr += count * sizeof(DETONATOR_s);
}

// FUNCTION: LEGOBATMAN 0x005d5930
DETONATOR_s *DetonatorSys_GetList(int *count) {
  if (Detonator != 0) {
    if (count != 0)
      *count = Detonator->count;
    return Detonator->detonators;
  }
  if (count != 0)
    *count = 0;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005d5970
i16 Detonators_GetBombLight(i16 bomb) {
  if (Detonator != 0 && bomb >= 0 && bomb < Detonator->bomb_count)
    return Detonator->bombs[bomb].light;
  return -1;
}

// FUNCTION: LEGOBATMAN 0x005d59a0
void Detonators_Reset() {
  if (Detonator != 0) {
    memset(Detonator->detonators, 0, Detonator->count * sizeof(DETONATOR_s));
  }
}

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// GLOBAL: LEGOBATMAN 0x00936f10
extern CHEAT_s g_unk00936f10[];
// GLOBAL: LEGOBATMAN 0x00960b00
extern i32 g_unk00960b00; // the detonator cheat

i32 Cheat_IsOn(CHEAT_s *cheat);

// What FindFreeSlot reads of the thrower: obj->p54->p24->b236.
struct DETTHROWER_s {
  u8 pad0[0x54];
  struct {
    u8 pad0[0x24];
    struct {
      u8 pad0[0x236];
      i8 detonator_type; // 0x236
    } *p24;
  } *p54;
};

// FUNCTION: LEGOBATMAN 0x005d59d0
// close: orig loads obj into ebx before the Detonator test; ours after it.
static DETONATOR_s *Detonator_FindFreeSlot(GameObject_s *obj) {
  if (Detonator != 0) {
    i32 type = ((DETTHROWER_s *)obj)->p54->p24->detonator_type;
    i16 max;
    if (Cheat_IsOn(&g_unk00936f10[g_unk00960b00]) && type == 0)
      max = type + 6;
    else
      max = type == 2.0f ? 1 : 3;
    i32 limit = max;
    i32 owned = 0;
    i32 slot = -1;
    for (i32 i = 0; i < Detonator->count; i++) {
      DETONATOR_s *det = &Detonator->detonators[i];
      if (det->flags & 1) {
        if (det->owner == obj && ++owned == limit)
          return 0;
      } else if (slot == -1) {
        slot = i;
      }
    }
    if (slot != -1)
      return &Detonator->detonators[slot];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005d5aa0
DETONATOR_s *Detonator_FindNearest(nuvec_s *pos, float range,
                                   GameObject_s *owner) {
  DETONATOR_s *best = 0;
  if (Detonator != 0) {
    DETONATOR_s *d = Detonator->detonators;
    f32 best_dist = range != 0.0f ? range * range : 1.0e9f;
    for (i32 i = 0; i < Detonator->count; i++, d++) {
      if ((d->flags & 1) && (owner == 0 || d->owner == owner)) {
        f32 dist = NuVecDistSqr(pos, &d->pos, 0);
        if (dist < best_dist) {
          best_dist = dist;
          best = d;
        }
      }
    }
  }
  return best;
}

// FUNCTION: LEGOBATMAN 0x005d5b60
DETONATOR_s *Detonator_FindOldest(GameObject_s *owner, f32 range) {
  DETONATOR_s *oldest = 0;
  if (Detonator != 0) {
    f32 oldest_time = -1.0f;
    DETONATOR_s *d = Detonator->detonators;
    for (i32 i = 0; i < Detonator->count; i++, d++) {
      if ((d->flags & 1) && d->owner == owner && d->timer > oldest_time) {
        if (!(range > 0.0f) || (d->flags & 2) ||
            !(NuVecDistSqr((nuvec_s *)((char *)d + 0xc),
                           (nuvec_s *)((char *)owner + 0x80), 0) > range)) {
          oldest_time = d->timer;
          oldest = d;
        }
      }
    }
  }
  return oldest;
}

// FUNCTION: LEGOBATMAN 0x005d5c20
DETONATOR_s *Detonator_FindCharacterDetonator(GameObject_s *character) {
  if (Detonator != 0) {
    DETONATOR_s *list = Detonator->detonators;
    DETONATOR_s *det = list;
    for (i32 i = 0; i < Detonator->count; i++, det++) {
      if ((det->flags & 1) && list[i].character == character)
        return &list[i];
    }
  }
  return 0;
}

struct DETWORLD_s {
  u8 pad0[0x138];
  void *debris;      // 0x138
  void *part_debris; // 0x13c
  u8 pad140[0x5280 - 0x140];
  void *antinode_sys; // 0x5280
};

struct EXPLOSION;
EXPLOSION *AddExplosion(nuvec_s *position, float radius, float strength,
                        GameObject_s *object, i32 effect, i32 flags, i32 b);
i32 AddGameDebris(void *system, i32 type, nuvec_s *position);
void AddPartDebris(void *sys, i32 index, nuvec_s *position);
i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);
void GameAntinode_UnregisterAntiNode(void *system, void *node);
extern void (*g_unk00ab08a0)(DETONATOR_s *det);

// FUNCTION: LEGOBATMAN 0x005d5c70
void Detonator_Explode(DETWORLD_s *world, DETONATOR_s *det, i32 clear_char) {
  if (world != 0 && det != 0) {
    nuvec_s *pos;
    i32 i;
    i16 sfx;
    i32 type;
    f32 radius;
    EXPLOSION *explosion;
    GameObject_s *character;

    if (clear_char != 0)
      det->character = 0;
    if (g_unk00ab08a0 != 0)
      g_unk00ab08a0(det);
    pos = (nuvec_s *)((u8 *)det + 0xc);
    for (i = 0; i < 3; i++) {
      AddGameDebris(world->debris, (&Detonator->param_c8)[i], pos);
    }
    AddPartDebris(world->part_debris, *(i16 *)((u8 *)Detonator + 0xce), pos);
    NewRumbleAllPlayers(1.0f, 0.1f, 0, 0);
    sfx = Detonator->bombs[det->pad28].u26;
    if (sfx >= 0)
      GameAudio_PlaySfx(sfx, det, 0, 0);
    GameCam_NewShake(GameCam, 1.0f, 1.0f, 1.0f);
    radius = 0.75f;
    if (Detonator->callback != 0)
      Detonator->callback(det, radius);
    type = det->pad28;
    if ((f64)type != 2.0)
      explosion = AddExplosion(pos, radius, 0.5f, 0, -1, 0x20067, type);
    else
      explosion = AddExplosion(pos, radius, 0.5f, 0, -1, 0x4061, type);
    *((u8 *)explosion + 0x33) = *((u8 *)det + 0x5c);
    det->flags &= 0xfe;
    det->owner = 0;
    if (det->node != 0) {
      GameAntinode_UnregisterAntiNode(world->antinode_sys, det->node);
      det->node = 0;
    }
    character = det->character;
    if (character != 0) {
      if ((*(u32 *)((u8 *)character + 0x1fc) & 0x1000) != 0 &&
          *((u8 *)character + 0x257) == 0) {
        if ((f64)det->pad28 == 2.0) {
          AddExplosion(pos, radius, 0.5f, 0, -1, 0x4061, det->pad28);
          KillGameObject(det->character, 2, 0);
        } else {
          KillGameObject(character, 1, 1);
        }
      }
      det->character = 0;
    }
  }
}

struct Unk5d6000Chr {
  u8 pad0[0x3e];
  u16 f3e; // 0x3e
  u8 pad40[0x58 - 0x40];
  u16 a58;   // 0x58
  u16 a5a;   // 0x5a
  NUVEC p5c; // 0x5c
  NUVEC v68; // 0x68
  u8 pad74[0x80 - 0x74];
  NUVEC p80; // 0x80
  NUVEC p8c; // 0x8c
  u8 pad98[0xb0 - 0x98];
  f32 fb0; // 0xb0
  u8 padb4[0x1dc - 0xb4];
  f32 f1dc; // 0x1dc
  u8 pad1e0[0x246 - 0x1e0];
  u16 a246; // 0x246
  u8 pad248[0x257 - 0x248];
  u8 b257; // 0x257
  u8 pad258[0x9d0 - 0x258];
  u16 a9d0; // 0x9d0
  u8 pad9d2[0x9db - 0x9d2];
  u8 b9db; // 0x9db
  u8 pad9dc[0x126c - 0x9dc];
  f32 f126c; // 0x126c
  u8 pad1270[0x1418 - 0x1270];
  u32 flags1418; // 0x1418
  u8 pad141c[0x1440 - 0x141c];
  NUVEC p1440; // 0x1440
  u8 pad144c[0x15aa - 0x144c];
  u16 a15aa; // 0x15aa
  u8 pad15ac[0x1608 - 0x15ac];
  NUVEC p1608; // 0x1608
  f32 f1614;   // 0x1614
};

struct Unk5d6000Node {
  NUVEC pos; // 0x00
  f32 f0c;   // 0x0c
  f32 f10;   // 0x10
  f32 f14;   // 0x14
  u8 pad18[0x33 - 0x18];
  u8 c33;
  u8 c34;
  u8 c35;
  u8 c36;
};

struct Unk5d6000Spl {
  u32 pad0[2];
  NUVEC *pts; // 0x08
};

struct Unk5d6000Det {
  NUVEC pos;           // 0x00
  NUVEC pos2;          // 0x0c
  NUVEC screen;        // 0x18
  Unk5d6000Chr *owner; // 0x24
  u8 type;             // 0x28
  union {
    u8 flags; // 0x29
    struct {
      u8 b0 : 1;
      u8 b1 : 1;
      u8 b2 : 1;
      u8 b3 : 1;
      u8 b4 : 1;
    };
  };
  u16 ax;                  // 0x2a
  u16 ay;                  // 0x2c
  u16 az;                  // 0x2e
  f32 timer;               // 0x30
  Unk5d6000Chr *character; // 0x34
  Unk5d6000Node *node;     // 0x38
  Unk5d6000Spl *spline;    // 0x3c
  i16 seg;                 // 0x40
  u8 pad42;
  u8 f43;  // 0x43
  f32 f44; // 0x44
  u32 pad48;
  NUVEC target; // 0x4c
  f32 f58;      // 0x58
  u32 pad5c;
};

struct SPLINEPOS_s;
void InitSplinePosition(SPLINEPOS_s *position, void *spline, f32 start,
                        i32 flags);
f32 FUN_0065f200(void *surf, nuvec_s *pos, nuvec_s *out, i32 *a, i32 *b, f32 *c,
                 f32 *d, f32 *e);
// GLOBAL: LEGOBATMAN 0x009ca80c
extern i32 g_unk009ca80c;
void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);

struct DetDrawWorld {
  u8 pad0[0x12c];
  i32 f12c; // 0x12c
  u8 pad130[0x2b04 - 0x130];
  struct DetDrawSpecial *specials; // 0x2b04
};
struct DetDrawSpecial {
  u8 pad0[0xe];
  u8 fe; // 0x0e
  u8 padf;
};
// The flag byte at DETONATOR_s +0x29: bit 1 holds the last draw result.
struct DetDrawFlags {
  u8 b0 : 1;
  u8 drawn : 1;
};
// GLOBAL: LEGOBATMAN 0x00960894
extern DetDrawWorld *WORLD;

// FUNCTION: LEGOBATMAN 0x005d5e80
static void Unk_005d5e80(Unk5d6000Det *d, void *hit) {
  if (d->character != 0) {
    f32 dist = 0.0f;
    d->spline = (Unk5d6000Spl *)hit;
    FUN_0065f200(hit, (nuvec_s *)d, 0, 0, 0, 0, &d->f58, &dist);
    d->b3 = d->f58 >= 0.5f ? 1 : 0;
    if (WORLD->f12c == g_unk009ca80c && (d->flags & 8)) {
      d->spline = 0;
      return;
    }
    {
      NUVEC dir;
      InitSplinePosition((SPLINEPOS_s *)&d->spline, d->spline, d->f58 * dist,
                         0);
      d->character->flags1418 |= 0x10000;
      d->flags |= 0x14;
      NuVecSub(&dir, &d->target, &d->character->p80);
      d->ay = (u16)NuAtan2D(dir.x, dir.z);
    }
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_gamemessages_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

struct Unk5d5f70P {
  char pad0[0x80];
  NUVEC pos;
  char pad8c[0x1dc - 0x8c];
  f32 f1dc;
};
struct Unk5d5f70Obj {
  char pad0[0x2c];
  u16 angle;
  char pad2e[6];
  Unk5d5f70P *p;
  i32 FUN_005d5f70();
};
void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);
i32 NewRayCastScaleYMask(NUVEC *position, NUVEC *movement, f32 radius,
                         f32 scale_y, i32 scan_flags, u32 terrain_mask);

// FUNCTION: LEGOBATMAN 0x005d5f70
i32 Unk5d5f70Obj::FUN_005d5f70() {
  NUVEC b;
  NUVEC a;
  i32 z = 0;
  a = p->pos;
  b.x = b.y = 0.0f;
  b.z = p->f1dc + 0.1f;
  NuVecRotateY(&b, &b, angle);
  if (NewRayCastScaleYMask(&a, &b, 0.0f, 1.0f, z, z))
    z = 1;
  IgnoreWallSplines = 0;
  return z;
}

void NuVecRotateX(NUVEC *v, NUVEC *v0, i32 a);
void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
f32 NuVecMagSqr(NUVEC *v);
void NuCameraTransformScreenClip(f32 *screen, f32 *world, i32 count, f32 *mtx);
void MoveSplinePosition(SPLINEPOS_s *position, f32 distance);
void SeekVec(NUVEC *result, NUVEC *current, NUVEC *target, f32 rate);
extern "C" void FullReflect(NUVEC *normal, NUVEC *movement, NUVEC *result);
extern "C" i32 NewRayCastGetImpactTerrainType(void);
extern "C" void NewRayCastGetImpactNormal(NUVEC *normal);
f32 GameShadow(void *object, nuvec_s *position, f32 probe_height, i32 flags);
void FUN_00684ad0(NUVEC *out, NUVEC *v, i32 a);
void FUN_0065da20(void *world, Unk5d6000Node *node, f32 a, f32 b, u8 *c, u8 *d,
                  u8 *e, u8 *f);
void PushAway(NUVEC *pos, f32 a, i32 b, i32 c, i32 d, i32 e, i32 f, f32 g,
              i32 h);
void *FindNearestGizmoBlowUpRadius(void *world, f32 *pos, f32 radius);
f32 NuVecDot(NUVEC *a, NUVEC *b);
void Hint_SetComplete(i32 id);
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 g_unk00a95fe0;
// GLOBAL: LEGOBATMAN 0x00960f94
extern f32 g_unk00960f94;
// GLOBAL: LEGOBATMAN 0x00961048
extern f32 g_unk00961048;
// GLOBAL: LEGOBATMAN 0x00961040
extern f32 g_unk00961040;
// GLOBAL: LEGOBATMAN 0x00960ecc
extern i32 g_unk00960ecc;
// GLOBAL: LEGOBATMAN 0x0099e280
extern f32 g_unk0099e280;
// GLOBAL: LEGOBATMAN 0x009ca98c
extern f32 g_unk009ca98c;
// GLOBAL: LEGOBATMAN 0x00ad1fd4
extern i32 g_unk00ad1fd4;
void *FUN_0065f4b0(void *ctx, NUVEC *pos, f32 *dist, NUVEC *pt, i32 mode,
                   void **entry);
struct Unk5dec50Hit {
  u8 pad0[0xa4];
  u8 fa4;
};

// STUB: LEGOBATMAN 0x005d6000
void FUN_005d6000(void *world) {
  if (Detonator != 0) {
    Unk5d6000Det *d = (Unk5d6000Det *)Detonator->detonators;
    for (i32 i = 0; i < Detonator->count; i++, d++) {
      if ((d->flags & 1) && d->type <= Detonator->bomb_count) {
        d->timer = g_unk00a95fe0 + d->timer;
        NuCameraTransformScreenClip((f32 *)&d->screen, (f32 *)&d->pos2, 1, 0);
        if (d->timer >= Detonator->bombs[d->type].f00 + (f64)0.7f) {
          Detonator_Explode((DETWORLD_s *)world, (DETONATOR_s *)d, 0);
        } else {
          i16 sfx;
          u16 flags;
          if (d->timer >= Detonator->bombs[d->type].f00 ||
              (d->owner != 0 && d->owner->b257 == 0 &&
               d->owner->f126c >= g_unk00960f94)) {
            sfx = Detonator->bombs[d->type].u24;
            if (sfx >= 0)
              GameAudio_PlaySfx(sfx, d, 0, 0);
          } else {
            sfx = Detonator->bombs[d->type].u20;
            if (sfx >= 0)
              GameAudio_PlaySfx(sfx, d, 0, 0);
          }
          flags = Detonator->bombs[d->type].u08;
          if ((flags & 1) && d->character != 0) {
            if (flags & 2) {
              i16 moved = 0;
              NUVEC v;
              if (flags & 8) {
                void *hit;
                f32 dist;
                if (d->spline == 0) {
                  if (!(d->flags & 0x10)) {
                    hit = FUN_0065f4b0(world, &d->character->p80, &dist, &v,
                                       g_unk00ad1fd4, 0);
                    if (hit != 0 && dist < g_unk00961048) {
                      NuVecSub(&v, &v, &d->character->p80);
                      if (NuVecDot(&d->character->v68, &v) > 0.0f)
                        Unk_005d5e80(d, hit);
                    }
                  }
                }
                if (d->spline != 0) {
                  f32 step = g_unk00a95fe0;
                  if (d->flags & 8)
                    step = -step;
                  MoveSplinePosition((SPLINEPOS_s *)&d->spline, step);
                  if (!(d->flags & 4)) {
                    i32 cur;
                    i32 next;
                    d->character->p80 = d->target;
                    d->character->p5c = d->character->p80;
                    d->character->p5c.y =
                        d->character->p5c.y - d->character->fb0;
                    cur = d->seg;
                    if (d->flags & 8) {
                      if (cur > 1) {
                        next = d->seg - 1;
                      } else {
                        cur = 1;
                        next = 0;
                      }
                    } else {
                      next = cur + 1;
                    }
                    NuVecSub(&v, &d->spline->pts[next], &d->spline->pts[cur]);
                    d->ay = (u16)NuAtan2D(v.x, v.z);
                    if (d->f43 != 0 || ((d->flags & 8) && !(0.0f < d->f44))) {
                      d->spline = 0;
                      d->character->flags1418 &= 0xfffeffff;
                      d->character->b9db = 0xff;
                    }
                  }
                  if (d->flags & 4) {
                    SeekVec(&d->character->p80, &d->character->p80, &d->target,
                            3.0f);
                    d->character->p5c = d->character->p80;
                    d->character->p5c.y =
                        d->character->p5c.y - d->character->fb0;
                    NuVecSub(&v, &d->target, &d->character->p80);
                    d->ay = (u16)NuAtan2D(v.x, v.z);
                    if (NuVecMagSqr(&v) < 0.2f * 0.2f)
                      d->flags &= 0xfb;
                  }
                  d->character->a246 = d->ay;
                  d->character->v68.z = 0.0f;
                  d->character->v68.y = 0.0f;
                  moved = 1;
                  d->character->v68.x = 0.0f;
                }
              }
              if (d->spline == 0) {
                v.x = 0.0f;
                v.y = 0.0f;
                v.z = Detonator->bombs[d->type].f04;
                NuVecRotateY(&v, &v, d->ay);
                if (d->character->b9db == 0xff) {
                  d->character->v68.x = v.x;
                  d->character->v68.z = v.z;
                } else {
                  d->ay = d->character->a246;
                }
                if (((Unk5d5f70Obj *)d)->FUN_005d5f70() != 0) {
                  NUVEC n;
                  if (NewRayCastGetImpactTerrainType() == 1) {
                    Detonator_Explode((DETWORLD_s *)world, (DETONATOR_s *)d, 0);
                    goto next;
                  }
                  moved = 1;
                  NewRayCastGetImpactNormal(&n);
                  FullReflect(&n, &d->character->v68, &d->character->v68);
                  if (d->character->v68.y >= 2.0f)
                    d->character->v68.y = 2.0f;
                }
                d->ay = (u16)NuAtan2D(d->character->v68.x, d->character->v68.z);
                d->character->a58 = d->ay;
                d->character->a15aa = d->character->a58;
              }
              if (moved != 0) {
                Unk5dec50Hit *h = (Unk5dec50Hit *)FindNearestGizmoBlowUpRadius(
                    world, (f32 *)&d->character->p80,
                    d->character->f1dc + (f64)0.1f);
                if (h != 0 && (h->fa4 & 2)) {
                  Detonator_Explode((DETWORLD_s *)world, (DETONATOR_s *)d, 0);
                  Hint_SetComplete(g_unk00960ecc);
                  goto next;
                }
                d->character->p1608 = d->character->p5c;
                d->character->p8c = d->character->p1608;
                d->character->a5a = d->ay;
                d->character->a246 = d->character->a5a;
                d->character->p1440 = d->character->v68;
                d->character->f1614 = 0.0f;
                d->pos = d->character->p5c;
                d->pos2 = d->character->p5c;
                d->pos2.y = d->pos2.y + (f64)0.0775f;
              }
            }
            if (d->character->b9db == 0xff) {
              d->character->a9d0 = Detonator->bombs[d->type].u2a;
              d->character->f3e = d->character->a9d0;
            }
          } else {
            if (d->character != 0) {
              d->pos.y = GameShadow(d->character, &d->character->p5c,
                                    g_unk009ca98c, 0);
              d->character->p5c.y = d->pos.y;
              d->pos.z = 0.0f;
              d->pos2.x = 0.0f;
              d->pos2.y = 0.0775f;
              FUN_00684ad0(&d->pos2, &d->pos2, d->az);
              NuVecRotateX(&d->pos2, &d->pos2, d->ax);
              NuVecAdd(&d->pos2, &d->pos2, &d->pos);
            } else {
              d->pos.y = GameShadow(d, 0, g_unk009ca98c, 0);
              d->pos.z = 0.0f;
              d->pos2.x = 0.0f;
              d->pos2.y = 0.0775f;
              FUN_00684ad0(&d->pos2, &d->pos2, d->az);
              NuVecRotateX(&d->pos2, &d->pos2, d->ax);
              NuVecAdd(&d->pos2, &d->pos2, &d->pos);
            }
          }
          if (d->node != 0) {
            Unk5d6000Node *node = d->node;
            if (d->timer >= Detonator->bombs[d->type].f00 ||
                (d->owner != 0 && d->owner->b257 == 0 &&
                 d->owner->f126c >= g_unk00960f94))
              node->f0c = g_unk00961040;
            else
              node->f0c = 0.08f;
            d->node->pos = d->pos2;
            {
              f32 t1 = d->pos2.y - g_unk0099e280;
              node->f10 = t1;
              f32 t2 = d->pos2.y + g_unk0099e280;
              node->f14 = t2;
            }
            FUN_0065da20(world, node, node->f0c, node->f0c, &node->c33,
                         &node->c34, &node->c35, &node->c36);
            if (Detonator->bombs[d->type].u08 & 2) {
              node->pos = d->pos2;
              FUN_0065da20(world, node, node->f0c, node->f0c, &node->c33,
                           &node->c34, &node->c35, &node->c36);
            }
          }
        }
        if ((d->flags & 1) && Detonator->bombs[d->type].u28 == 0xffff) {
          f32 s = d->timer < 0.5f ? d->timer + d->timer : 1.0f;
          f32 t = s + s;
          PushAway(&d->pos2, 0.0775f, 0, 0, 0, 0, 0, t, 5);
        }
      }
    next:;
    }
  }
}

struct DetDrawOwner {
  u8 pad0[0x126c];
  f32 f126c; // 0x126c
  u8 pad1270[0x130c - 0x1270];
  u32 flags_130c; // 0x130c
};
// GLOBAL: LEGOBATMAN 0x00a9602c
extern u32 PickupFlickerFrame;
// GLOBAL: LEGOBATMAN 0x00960f94
extern f32 g_unk00960f94;
void NuMtxSetRotationY(f32 *m, i32 a);
void NuMtxRotateZ(f32 *m, i32 a);
void NuMtxRotateX(f32 *m, i32 a);
void NuMtxTranslate(f32 *m, void *v);
void NuMtxPreTranslate(f32 *m, void *v);
char NuSpecialDrawAt(void *sp, f32 *m);

// FUNCTION: LEGOBATMAN 0x005d6870
void FUN_005d6870() {
  if (Detonator != 0) {
    DETONATOR_s *d = Detonator->detonators;
    f32 mtx[16];
    for (i32 i = 0; i < Detonator->count; i++, d++) {
      d->flags &= 0xfd;
      if ((d->flags & 1) && d->pad28 <= Detonator->bomb_count) {
        if ((i16)Detonator->bombs[d->pad28].u0a >= 0) {
          NuMtxSetRotationY(mtx, *(u16 *)((u8 *)d + 0x2c));
          NuMtxRotateZ(mtx, *(u16 *)((u8 *)d + 0x2e));
          NuMtxRotateX(mtx, *(u16 *)((u8 *)d + 0x2a));
          NuMtxTranslate(mtx, d);
          NuSpecialDrawAt(&WORLD->specials[(i16)Detonator->bombs[d->pad28].u0a],
                          mtx);
          NuMtxPreTranslate(mtx, &Detonator->bombs[d->pad28].v10);
        }
        if (PickupFlickerFrame % 6 < 3 &&
            (d->timer >= Detonator->bombs[d->pad28].f00 ||
             (d->owner != 0 && *((u8 *)d->owner + 0x257) == 0 &&
              ((DetDrawOwner *)d->owner)->f126c >= g_unk00960f94))) {
          u16 l = Detonator->bombs[d->pad28].light;
          if (l != 0xffff) {
            if (WORLD->specials[(i16)l].fe != 0) {
              u8 c = NuSpecialDrawAt(&WORLD->specials[(i16)l], mtx);
              ((DetDrawFlags *)&d->flags)->drawn = c;
              i16 sfx = Detonator->bombs[d->pad28].u22;
              if (sfx >= 0)
                GameAudio_PlaySfx(sfx, d, 0, 0);
              if (d->owner != 0)
                ((DetDrawOwner *)d->owner)->flags_130c |= 0x40000;
            }
          }
        } else {
          u16 l = Detonator->bombs[d->pad28].u0e;
          if (l != 0xffff) {
            if (WORLD->specials[(i16)l].fe != 0) {
              u8 c = NuSpecialDrawAt(&WORLD->specials[(i16)l], mtx);
              ((DetDrawFlags *)&d->flags)->drawn = c;
            }
          }
        }
      }
    }
  }
}

struct Unk5d6ac0Obj {
  f32 x;
  f32 y;
  f32 z;
  char pad0c[0x2c - 0xc];
  u16 angle;
  char pad2e[6];
  Unk5d5f70P *p;
};
f32 NuVecDot(NUVEC *a, NUVEC *b);
f32 NuVecNorm(NUVEC *out, NUVEC *v);
void *FUN_0065f4b0(void *ctx, NUVEC *pos, f32 *dist, NUVEC *pt, i32 mode,
                   void **entry);
void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
f32 *FUN_005dda90(f32 *pos, f32 *dir, f32 radius, i32 angle, i32 xz,
                  u32 require, u32 exclude);
// GLOBAL: LEGOBATMAN 0x00ad1fd4
extern i32 g_unk00ad1fd4;
// GLOBAL: LEGOBATMAN 0x00961044
extern f32 g_unk00961044;

// FUNCTION: LEGOBATMAN 0x005d6ac0
void Unk_005d6ac0(void *world, Unk5d6ac0Obj *obj) {
  NUVEC dir;
  NUVEC pt;
  NUVEC d;
  f32 dist;
  NuVecRotateY(&dir, &v001, obj->angle);
  if (FUN_0065f4b0(world, &obj->p->pos, &dist, &pt, g_unk00ad1fd4, 0) != 0 &&
      dist < g_unk00961044) {
    f64 dot;
    NuVecSub(&d, &pt, (NUVEC *)obj);
    NuVecNorm(&d, &d);
    dot = NuVecDot(&d, &dir);
    if (dot > NuSinApprox(0x4e38)) {
      obj->angle = (u16)NuAtan2D(pt.x - obj->x, pt.z - obj->z);
      return;
    }
  }
  {
    f32 *b = FUN_005dda90((f32 *)obj, (f32 *)&dir, 8.0f, 0xe38, 0, 2, 0);
    if (b != 0)
      obj->angle = (u16)NuAtan2D(b[0x58 / 4] - obj->x, b[0x60 / 4] - obj->z);
  }
}

struct Unk5d6c40Target {
  f32 x;
  char pad4[4];
  f32 z;
  char pad0c[0x2c - 0xc];
  u16 angle;
};
struct Unk5d6c40Obj {
  char pad0[0x5a];
  u16 f5a;
  char pad5c[0x64 - 0x5c];
};
i32 RotDiff(u16 current, u16 target);
void FastWeaponIn(GameObject_s *object, i32 force_sound);
// GLOBAL: LEGOBATMAN 0x0096056c
extern i32 g_unk0096056c;
// GLOBAL: LEGOBATMAN 0x00961a90
extern u16 g_unk00961a90;

struct Unk005d6c10Data {
  u8 pad0[0xc];
  i32 *values;
};
struct Unk005d6c10Obj {
  u8 pad0[0x50];
  Unk005d6c10Data *data;
};

// FUNCTION: LEGOBATMAN 0x005d6c10
static i32 FUN_005d6c10(Unk005d6c10Obj *obj) {
  if (g_unk00961a90 != 0xffff && obj->data->values[(i16)g_unk00961a90])
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005d6c40
static void Unk_005d6c40(Unk5d6c40Target *t, char *obj) {
  *(u8 *)(obj + 0x9d9) = 0;
  *(u8 *)(obj + 0x9db) = g_unk0096056c;
  FastWeaponIn((GameObject_s *)obj, 0);
  *(u16 *)(obj + 0x9d0) = g_unk00961a90;
  *(Unk5d6c40Target **)(obj + 0x9bc) = t;
  i32 ang = NuAtan2D(t->x - *(f32 *)(obj + 0x5c), t->z - *(f32 *)(obj + 0x64));
  Unk5d6c40Target *p = *(Unk5d6c40Target **)(obj + 0x9bc);
  *(u16 *)(obj + 0x5a) = ang;
  *(f32 *)(obj + 0x958) = p->x - NuSinApprox((u16)ang) * (f64)0.1684f;
  *(f32 *)(obj + 0x960) = p->z - NuSinApprox((u16)ang + 0x4000) * (f64)0.1684f;
  *(u16 *)(obj + 0x9ca) = (u16)RotDiff(ang, p->angle);
}

struct ANIMPACKET_s;
struct CHARACTERMODEL_s;
int qrand(void);
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
struct APICHARACTERMODEL *APICharacterLoaded(i32 character_id);
i32 ObjLandReady(char *obj);
void *GameAntinode_RegisterAntiNode(void *opaque_system, NUVEC *position,
                                    f32 radius, f32 extent_x, f32 extent_z,
                                    u16 angle, i32 shape, f32 duration);
GameObject_s *FUN_00448f80(i32 model, NUVEC *position, i32 angle,
                           char *script_name, void *path_info, void *group,
                           i32 set_on_surface, void *spline,
                           NUVEC *spline_offset, i32 spline_mode,
                           i32 creature_set, void *item);

// GLOBAL: LEGOBATMAN 0x00960568
extern i32 g_unk00960568;
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;
struct CHARCONTEXTINFO {
  u8 pad0[8];
  u64 flags; // 0x08
};
// GLOBAL: LEGOBATMAN 0x0094176c
extern CHARCONTEXTINFO *CInfo;
// GLOBAL: LEGOBATMAN 0x00ac6f4c
extern f32 g_unk00ac6f4c;
// GLOBAL: LEGOBATMAN 0x00960dbc
extern i32 g_unk00960dbc;
// GLOBAL: LEGOBATMAN 0x00960e68
extern i32 g_unk00960e68;
// GLOBAL: LEGOBATMAN 0x00961a8c
extern u16 g_unk00961a8c;

struct Unk5d6d10Pad {
  u32 pad0;
  u32 held;    // 0x04
  u32 pressed; // 0x08
};
struct Unk5d6d10Model {
  u8 pad0[0xc];
  void **anims; // 0x0c
};
struct Unk5d6d10Type {
  u8 pad0[0x24];
  struct {
    u8 pad0[0x236];
    i8 type; // 0x236
  } *p24;
};
struct Unk5d6d10Obj {
  u8 pad0[0x8];
  u8 anim[0x50 - 0x8];   // 0x08
  Unk5d6d10Model *model; // 0x50
  Unk5d6d10Type *p54;    // 0x54
  u8 pad58[0x68 - 0x58];
  f32 vx; // 0x68
  u8 pad6c[4];
  f32 vz; // 0x70
  u8 pad74[0x19c - 0x74];
  NUVEC lower; // 0x19c
  u8 pad1a8[0x1dc - 0x1a8];
  f32 radius; // 0x1dc
  u8 pad1e0[0x1fc - 0x1e0];
  u32 flags1fc; // 0x1fc
  u8 pad200[0x21c - 0x200];
  f32 floor; // 0x21c
  u8 pad220[0x246 - 0x220];
  u16 facing; // 0x246
  u8 pad248[0x24c - 0x248];
  u8 b24c;
  u8 ground; // 0x24d
  u8 pad24e[0x259 - 0x24e];
  u8 b259; // 0x259
  u8 pad25a[0x958 - 0x25a];
  NUVEC launch; // 0x958
  u8 pad964[0x98c - 0x964];
  f32 timer; // 0x98c
  u8 pad990[0x9bc - 0x990];
  Unk5d6000Det *det; // 0x9bc
  u8 pad9c0[0x9c8 - 0x9c0];
  u16 a9c8;
  u16 a9ca;
  u16 a9cc;
  u8 pad9ce[2];
  i16 anim_id; // 0x9d0
  u8 pad9d2[0x9d9 - 0x9d2];
  u8 phase; // 0x9d9
  u8 pad9da;
  i8 ctx; // 0x9db
  u8 pad9dc[0x112c - 0x9dc];
  Unk5d6d10Pad *pad; // 0x112c
  u8 pad1130[0x11c0 - 0x1130];
  f32 f11c0; // 0x11c0
  u8 pad11c4[0x126c - 0x11c4];
  f32 hold; // 0x126c
  u8 pad1270[0x130c - 0x1270];
  u32 flags130c; // 0x130c
  u8 pad1310[0x131c - 0x1310];
  u8 jump; // 0x131c
  u8 pad131d[0x140c - 0x131d];
  u32 flags140c; // 0x140c
  u8 pad1410[0x15a2 - 0x1410];
  u16 pitch; // 0x15a2
  u16 roll;  // 0x15a4
  u8 pad15a6[0x15b0 - 0x15a6];
  i16 id; // 0x15b0
};

typedef struct Unk5d75d0Obj_s {
  i16 id; // 0x00
  u8 pad2[0x16 - 2];
  u8 off; // 0x16
} Unk5d75d0Obj;

typedef struct Unk5d75d0Elem_s {
  u8 pad0[0x58];
  f32 pos[3]; // 0x58
  u8 pad64[0xa0 - 0x64];
  u32 flags; // 0xa0
  u32 mask;  // 0xa4
  u8 pada8[0x12c - 0xa8];
} Unk5d75d0Elem;

typedef struct Unk5d75d0World_s {
  u8 pad0[0x5228];
  i32 count;            // 0x5228
  u8 pad522c[4];        // 0x522c
  Unk5d75d0Elem *items; // 0x5230
} Unk5d75d0World;

typedef struct Unk5d75d0Char_s {
  u8 pad0[0x54];
  u32 *data; // 0x54
  u8 pad58[0x80 - 0x58];
  f32 pos[3]; // 0x80
  u8 pad8c[0x1fc - 0x8c];
  u8 flags1fc; // 0x1fc
  u8 pad1fd[0x1158 - 0x1fd];
  i32 f1158; // 0x1158
} Unk5d75d0Char;

typedef struct WorldInfo_s WORLDINFO;
WORLDINFO *WorldInfo_CurrentlyActive(void);
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x00960e2c
extern i32 g_unk00960e2c;
// GLOBAL: LEGOBATMAN 0x00960e30
extern i32 g_unk00960e30;
static __forceinline i32 Unk_005d75d0_Has(Unk5d75d0Char *p) {
  if (p->f1158 != 0 && (p->data[1] & 0x2000) != 0) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005d75d0
i32 FUN_005d75d0(Unk5d75d0Obj *o) {
  Unk5d75d0World *world = (Unk5d75d0World *)WorldInfo_CurrentlyActive();
  if (o->off != 0 || o->id == -1) {
    return 0;
  }
  Unk5d75d0Elem *items = world->items;
  if (items == 0) {
    return 0;
  }
  u32 mask;
  if (o->id == g_unk00960e2c) {
    mask = 2;
  } else if (o->id == g_unk00960e30) {
    mask = 0x202;
  } else {
    return 0;
  }
  i32 i;
  for (i = 0; i < 2; i++) {
    Unk5d75d0Char *p = (Unk5d75d0Char *)Player[i];
    if (p != 0 && (p->flags1fc & 0x80) != 0) {
      i32 has = Unk_005d75d0_Has(p);
      if (o->id == g_unk00960e2c) {
        if (has == 0) {
          break;
        }
      } else if (o->id == g_unk00960e30) {
        if (has != 0) {
          break;
        }
      }
    }
  }
  if (i != 2) {
    for (i32 j = 0; j < world->count; j++) {
      Unk5d75d0Elem *e = &items[j];
      if ((e->mask & mask) == mask && (e->flags & 1) == 0 &&
          (e->flags & 0x4000) != 0 && (e->flags & 0x800000) != 0 &&
          (e->flags & 0x8000) != 0) {
        for (i32 k = 0; k < 2; k++) {
          Unk5d75d0Char *p = (Unk5d75d0Char *)Player[k];
          if (p != 0 && (p->flags1fc & 0x80) != 0 &&
              NuVecDistSqr((nuvec_s *)p->pos, (nuvec_s *)e->pos, 0) < 4.0f) {
            return 1;
          }
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005d6d10
void FUN_005d6d10(DETWORLD_s *world, Unk5d6d10Obj *o) {
  f32 t;
  DETONATOR_s *oldest;
  Unk5d6000Det *det;
  f32 *frame;

  if (g_unk0096056c == -1 || g_unk00960568 == -1)
    return;
  if (o->ctx != g_unk0096056c && o->ctx != g_unk00960568) {
    if (((o->flags1fc & 0x80) != 0 || (o->flags140c & 0x80000000) != 0) &&
        (o->ground != 0 || o->f11c0 > 0.0f || o->jump == 1) &&
        (ObjLandReady((char *)o) != 0 || (CInfo[o->ctx].flags & 0x2000) != 0)) {
      oldest = Detonator_FindOldest((GameObject_s *)o, 0.0f);
      if (oldest != 0 && (o->pad->held & g_unk0095f730) != 0) {
        if (o->hold > 0.0f || (o->flags130c & 0x20000) == 0) {
          f32 *p = &o->hold;
          f64 h = *p;
          o->flags130c |= 0x20000;
          t = (f32)(h + g_unk00a95fe0);
          *p = t;
          if (t >= g_unk00ac6f4c) {
            Detonator_Explode(world, oldest, 0);
            o->hold = g_unk00ac6f4c - 0.3f;
            Hint_SetComplete(g_unk00960dbc);
          }
        }
      } else if (FUN_005d6c10((Unk005d6c10Obj *)o) && oldest != 0 &&
                 (o->pad->held & g_unk0095f730) == 0 &&
                 (o->flags130c & 0x20000) != 0 && o->hold > 0.0f &&
                 o->hold < g_unk00960f94 &&
                 (det = (Unk5d6000Det *)Detonator_FindNearest(
                      &o->lower, o->radius + (f64)0.1f + (f64)0.0775f,
                      (GameObject_s *)o)) != 0) {
        Unk_005d6c40((Unk5d6c40Target *)det, (char *)o);
        o->vz = 0.0f;
        o->vx = 0.0f;
        if (AnimPlaying((ANIMPACKET_s *)o->anim, o->anim_id, 1, 1) != 0)
          ResetAnimPacket((ANIMPACKET_s *)o->anim, -1);
        if (o->model->anims[o->anim_id] != 0)
          o->timer = AnimDuration(o->id, o->anim_id, 0.0f, 0.0f, 1);
        else
          o->timer = 1.0f;
      } else if ((o->pad->pressed & g_unk0095f730) != 0 ||
                 (oldest != 0 && o->hold > 0.0f && o->hold < g_unk00960f94)) {
        if (Detonator_FindFreeSlot((GameObject_s *)o) != 0 &&
            o->floor != 2000000.0 && o->lower.y - o->floor < (f64)0.155f) {
          o->launch.x = o->lower.x;
          o->launch.y = o->floor;
          o->launch.z = o->lower.z;
          if (Detonator_FindNearest(&o->launch, 0.155f, 0) == 0) {
            o->phase = 0;
            o->ctx = g_unk00960568;
            FastWeaponIn((GameObject_s *)o, 0);
            o->anim_id = g_unk00961a8c;
            o->a9c8 = o->pitch;
            o->a9ca = (u16)qrand();
            o->a9cc = o->roll;
          } else {
            GameAudio_PlaySfx(0x45, 0, 0, 0);
          }
        } else {
          GameAudio_PlaySfx(0x45, 0, 0, 0);
        }
        if (o->ctx == g_unk00960568 || o->ctx == g_unk0096056c) {
          o->vz = 0.0f;
          o->vx = 0.0f;
          if (AnimPlaying((ANIMPACKET_s *)o->anim, o->anim_id, 1, 1) != 0)
            ResetAnimPacket((ANIMPACKET_s *)o->anim, -1);
          if (o->model->anims[o->anim_id] != 0)
            o->timer = AnimDuration(o->id, o->anim_id, 0.0f, 0.0f, 1);
          else
            o->timer = 1.0f;
        }
      }
      if ((o->pad->held & g_unk0095f730) == 0) {
        o->hold = 0.0f;
        o->flags130c &= ~0x20000;
      }
      return;
    }
    o->flags130c |= 0x20000;
    o->hold = 0.0f;
    return;
  }

  o->flags130c |= 0x20000;
  o->hold = 0.0f;
  frame = 0;
  if (o->model->anims[o->anim_id] != 0) {
    frame = AnimPlaying((ANIMPACKET_s *)o->anim, o->anim_id, 1, 0);
    if (frame == 0)
      return;
  }
  t = o->timer - g_unk00a95fe0;
  o->timer = t;
  if (t <= 0.0f) {
    o->ctx = -1;
    if (o->phase != 0)
      return;
  } else {
    if (o->phase != 0)
      return;
    if (o->model->anims[o->anim_id] != 0) {
      f32 marker = AnimListFrame((CHARACTERMODEL_s *)o->model, o->anim_id,
                                 o->ctx != g_unk0096056c ? 2 : 0);
      if (frame == 0 || !(*frame > 0.0f))
        return;
      if (!(*frame >= marker))
        return;
    } else {
      if (!(t < 0.5f))
        return;
    }
  }
  o->phase = 1;
  if (o->ctx == g_unk0096056c) {
    if (o->det != 0) {
      o->det->flags &= 0xfe;
      if (o->det->node != 0) {
        GameAntinode_UnregisterAntiNode(world->antinode_sys, o->det->node);
        o->det->node = 0;
      }
    }
    return;
  }
  det = (Unk5d6000Det *)Detonator_FindFreeSlot((GameObject_s *)o);
  if (det != 0) {
    det->type = o->p54->p24->type;
    if ((f64)det->type == 2.0)
      *(u16 *)((u8 *)Detonator + (det->type << 6) + 0x2c) = o->id;
    if (Detonator == 0 || det->type >= Detonator->bomb_count)
      return;
    if ((*(u8 *)((u8 *)Detonator + (det->type << 6) + 0xc) & 1) != 0 &&
        APICharacterLoaded(
            *(i16 *)((u8 *)Detonator + (det->type << 6) + 0x2c)) == 0)
      return;
    det->pos = o->launch;
    det->owner = (Unk5d6000Chr *)o;
    *((u8 *)det + 0x5c) = o->b24c;
    det->flags |= 1;
    det->ax = o->a9c8;
    det->ay = o->a9ca + o->facing;
    det->az = o->a9cc;
    det->character = 0;
    if ((*(u8 *)((u8 *)Detonator + (det->type << 6) + 0xc) & 1) != 0) {
      det->pos.y = o->floor;
      u16 ang = o->facing;
      det->ay = ang;
      det->character = (Unk5d6000Chr *)FUN_00448f80(
          *(i16 *)((u8 *)Detonator + (det->type << 6) + 0x2c), &det->pos, ang,
          (char *)Detonator + (det->type << 6) + 0x30, 0, 0, 1, 0, 0, 0, 0, 0);
      if (det->character != 0) {
        *(u32 *)((u8 *)det->character + 0x1fc) |= 0x20000;
        *(u8 *)((u8 *)det->character + 0x9db) = 0xff;
        *(f32 *)((u8 *)det->character + 0x98c) = 0.0f;
        ResetAnimPacket((ANIMPACKET_s *)((u8 *)det->character + 8),
                        *(i16 *)((u8 *)Detonator + (det->type << 6) + 0x2e));
        if ((*(u8 *)((u8 *)Detonator + (det->type << 6) + 0xc) & 2) != 0)
          Unk_005d6ac0(world, (Unk5d6ac0Obj *)det);
        det->character->a5a = det->ay;
        *(u16 *)((u8 *)det->character + 0x246) = det->character->a5a;
        det->character->p80 = det->character->p5c;
      }
    } else {
      Hint_SetComplete(g_unk00960e68);
    }
    det->pos2.z = 0.0f;
    det->pos2.x = 0.0f;
    det->pos2.y = 0.0775f;
    FUN_00684ad0(&det->pos2, &det->pos2, det->az);
    NuVecRotateX(&det->pos2, &det->pos2, det->ax);
    NuVecAdd(&det->pos2, &det->pos2, &det->pos);
    det->timer = 0.0f;
    det->node = (Unk5d6000Node *)GameAntinode_RegisterAntiNode(
        world->antinode_sys, &det->pos2, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f);
    if (det->character != 0)
      *(i64 *)((u8 *)det->node + 0x28) =
          ~(i32) * ((u8 *)det->character + 0x259);
    det->flags &= 0xeb;
    det->spline = 0;
    if (*(i32 *)((u8 *)world + 0x12c) == g_unk009ca80c && det->character != 0 &&
        (*(u32 *)((u8 *)det->character + 0x1fc) & 0x80) != 0)
      det->flags |= 0x10;
    {
      i16 sfx = *(u16 *)((u8 *)Detonator + (det->type << 6) + 0x22);
      if (sfx >= 0)
        GameAudio_PlaySfx(sfx, det, 0, 0);
    }
    {
      void (*fn)(void *) =
          *(void (**)(void *))((u8 *)Detonator + ((det->type + 1) << 6));
      if (fn != 0)
        fn(det);
    }
  } else {
    GameAudio_PlaySfx(0x45, 0, 0, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x005d7750
i32 Unk_005d7750(GameObject_s *owner) {
  if (Detonator != 0) {
    DETONATOR_s *d = Detonator->detonators;
    for (i32 i = 0; i < Detonator->count; i++, d++) {
      if ((d->flags & 1) && (f64)d->pad28 == 2.0 && owner != 0 &&
          d->owner == owner) {
        return 1;
      }
    }
  }
  return 0;
}
