// batman/, file unknown: AI script Condition_* parsers
// (0x0044da30..0x00452120).

#include "../gameapi/ai/ai_types.h"
#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gizmo_unk.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "batman_types.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

static i32 AtOnce_maxAttackers = 1;

// TCS layout, from saga-pc legoapi/characters/core/characters.h
typedef struct apicharactermodellist_s { // size 0x4
  i16 model_id;                          // 0x0
  i16 count;                             // 0x2
} APICHARACTERMODELLIST;

extern struct apicharactermodellist_s *CurrentStoryCList;

struct UnkAIArea {
  u8 pad[0x10];
  NUVEC position;
  f32 half_width;
  f32 height;
  f32 half_depth;
  i16 rotation;
};
void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);

extern "C++" i32 Unk_0065c4c0(char *obj);

// FUNCTION: LEGOBATMAN 0x00443cb0
static i32 FUN_00443cb0(char *obj) {
  if (obj != NULL && *(f32 *)(obj + 0x127c) > 0.0f && Unk_0065c4c0(obj) != 0) {
    return 1;
  }
  return 0;
}

// Keeps FUN_00443cb0 alive and static until its callers (0x00449ff0,
// 0x0044a700) are in this file.
i32 Unk_InlineUser_00443cb0(char *a, char *b) {
  return FUN_00443cb0(a) + FUN_00443cb0(b);
}

struct AiMaskEntry {
  u32 cur0;
  u32 cur1;
  u32 src0;
  u32 src1;
  char pad10[0x28 - 0x10];
};
struct AiMaskGroup {
  char pad0[0x12];
  u16 count;
  char pad14[0x80 - 0x14];
  AiMaskEntry *entries;
};
struct AiMaskList {
  u8 count;
  AiMaskGroup **groups;
};
struct AiMaskOwner {
  char pad0[0x21c];
  AiMaskList *list;
};
extern u32 g_aiMask;

struct AiAlertObj;

// TCS layout, from saga-pc AIPACKET
struct AiAlertPacket {
  char pad0[0xd4];
  AiAlertObj *nearest_opponent;         // 0xd4
  f32 nearest_opponent_metric;          // 0xd8
  AiAlertObj *pending_nearest_opponent; // 0xdc
  f32 pending_nearest_metric;           // 0xe0
  AiAlertObj *opponent;                 // 0xe4
  f32 opponent_metric;                  // 0xe8
  AiAlertObj *pending_opponent;         // 0xec
  f32 pending_opponent_metric;          // 0xf0
  char padf4[0x1f0 - 0xf4];
  u32 : 11;
  u32 opponent_is_a_threat : 1;         // 0x1f0 bit 11
  u32 pending_opponent_is_a_threat : 1; // 0x1f0 bit 12
  u32 : 1;
  u32 draws_attention : 1; // 0x1f0 bit 14
  u32 : 2;
  u32 needs_line_of_sight : 1; // 0x1f0 bit 17
  u32 : 14;
};

struct AiAlertObj {
  AiAlertObj *owner; // 0x0, the object itself
  AiAlertPacket *ai; // 0x4
  char pad8[0x54 - 8];
  struct {
    char pad0[4];
    u32 : 19;
    u32 untargetable : 1; // 0x4 bit 19
    u32 : 12;
    char pad8[0x24 - 8];
    struct {
      char pad0[0x13c];
      u32 flags;
    } *p;
  } *p54;
  char pad58[0x5c - 0x58];
  nuvec_s position; // 0x5c
  char pad68[0x80 - 0x68];
  nuvec_s collision_position; // 0x80
  char pad8c[0x1f8 - 0x8c];
  u32 flags1f8;
  union {
    u32 flags1fc;
    struct {
      u32 : 7;
      u32 is_player : 1; // 0x1fc bit 7
      u32 : 4;
      u32 is_character : 1; // 0x1fc bit 12
      u32 : 19;
    };
  };
  char pad200[0x230 - 0x200];
  f32 view_distance;           // 0x230
  f32 hear_distance;           // 0x234
  f32 max_view_height;         // 0x238
  f32 min_view_height;         // 0x23c
  f32 ai_visibility_extension; // 0x240
  char pad244[0x259 - 0x244];
  u8 object_id; // 0x259
  char pad25a[0x270 - 0x25a];
  u64 awareness; // 0x270
  char pad278[0x9db - 0x278];
  u8 character_context; // 0x9db
  char pad9dc[0x13c8 - 0x9dc];
  u64 seen_opponents;       // 0x13c8
  u64 excluded_opponents;   // 0x13d0
  AiAlertObj *alert_target; // 0x13d8
  f32 alert_timer;          // 0x13dc
  char pad13e0[0x140c - 0x13e0];
  u32 : 15;
  u32 made_noise : 1; // 0x140c bit 15
  u32 : 12;
  u32 players_only : 1; // 0x140c bit 28
  u32 : 2;
  u32 sees_hidden : 1; // 0x140c bit 31
  u32 : 2;
  u32 prefers_players : 1; // 0x1410 bit 2
  u32 : 2;
  u32 cannot_be_seen : 1; // 0x1410 bit 5
  u32 : 26;
  char pad1414[4];
  u32 : 7;
  u32 shares_opponents : 1; // 0x1418 bit 7
  u32 : 24;
  char pad141c[0x15b0 - 0x141c];
  i16 id; // 0x15b0
  char pad15b2[0x15b6 - 0x15b2];
  i16 portal_room; // 0x15b6
  char pad15b8[0x15e8 - 0x15b8];
  AiAlertObj *forced_opponent; // 0x15e8
};
extern f32 g_alertConstA;
extern f32 g_alertConstB;
extern nuvec_s g_unk009c5fc8;
extern AiAlertObj *g_alertObjA;
extern f32 g_unk009c5ffc;
extern nuvec_s g_alertPosB;
extern AiAlertObj *g_alertObjB;
extern f32 g_alertTimerB;

struct Unk443cf0Obj {
  struct Inner {
    char pad0[0x140c];
    u32 f140c;
    char pad1410[0x1464 - 0x1410];
    f32 f1464;
    char pad1468[4];
    f32 f146c;
  };
  struct Mid {
    char pad0[0x24];
    struct {
      char pad0[0x14c];
      u32 f14c;
    } *p24;
  };
  Inner *p0;
  char pad4[0x54 - 4];
  Mid *p54;
  char pad58[0x1f8 - 0x58];
  u32 f1f8;
  u32 f1fc;
  char pad200[0x234 - 0x200];
  f32 f234;
  char pad238[0x259 - 0x238];
  u8 f259;
};
struct Unk443cf0World {
  char pad0[0x29d0];
  struct {
    u32 a;
    u32 b;
    u64 mask;
  } *f29d0;
};
extern i32 party_under_cover;
extern f32 g_unk00850fb4;

// FUNCTION: LEGOBATMAN 0x00443cf0
i32 FUN_00443cf0(Unk443cf0Obj *a, Unk443cf0Obj *b, f32 dist, u64 mask, f32 dx,
                 f32 dz) {
  if (party_under_cover != 0 && !(a->p54->p24->f14c & 0x400) &&
      !(b->p54->p24->f14c & 0x400) && !(a->p0->f140c & 0x80000000) &&
      !(b->p0->f140c & 0x80000000) &&
      (!(a->f1f8 & 0x400) || !(b->f1f8 & 0x400))) {
    return 0;
  }
  if (((1ULL << b->f259) & mask) != 0)
    return 1;
  if ((((u64 *)((Unk443cf0World *)g_unk00960894)->f29d0)[a->f259 + 1] &
       (1ULL << b->f259)) == 0)
    return 0;
  if (a->f1fc & 0x800)
    return 1;
  f32 dot = a->p0->f1464 * dx + a->p0->f146c * dz;
  if (dot >= 0.0f)
    return 1;
  if (dist < a->f234 && (b->p0->f140c & 0x8000))
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00443e60
void AiSetAlert(AiAlertObj *obj, nuvec_s *pos, int flag) {
  if (obj != 0) {
    if (!(obj->flags1fc & 1) || !(obj->flags1fc & 0x1000) ||
        (obj->p54->p->flags & 0x8000)) {
      return;
    }
    if (flag != 0) {
      g_alertObjB = obj;
      g_alertPosB = *pos;
      g_alertTimerB = g_alertConstB;
    }
    if (obj->flags1f8 & 5) {
      return;
    }
  }
  g_alertObjA = obj;
  g_unk009c5fc8 = *pos;
  g_unk009c5ffc = g_alertConstA;
}

struct AiSelectSys {
  char pad0[0x1691];
  u8 goody_idx;    // 0x1691
  i16 reset_flags; // 0x1692
};
struct AiSelectWorld {
  char pad0[0x29d0];
  struct {
    u32 f0;
    u32 f4;
    u64 line_of_sight[64]; // 0x8
  } *object_sys;           // 0x29d0
  char pad29d4[0x2ad8 - 0x29d4];
  u8 *rooms_visible_ptr; // 0x2ad8
};
#define AI_SELECT_WORLD ((AiSelectWorld *)g_unk00960894)
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
extern f32 FRAMETIME;
extern GameObject_s *player;
extern GameObject_s *player2;
extern GameObject_s *Player[8];
extern i16 id_DRAGBOMBGROUND;
extern i16 id_DRAGBOMBAIR;
extern i16 id_DRAGBOMBWATER;
extern i16 id_DRAGBOMBLAND;
extern i16 id_DRAGBOMBSPACE;
// GLOBAL: LEGOBATMAN 0x00936494
extern i16 g_unk00936494;
// GLOBAL: LEGOBATMAN 0x0093b0a4
extern f32 g_unk0093b0a4; // OpponentSelectionHysteresis
// GLOBAL: LEGOBATMAN 0x009c5ff0
extern i32 (*g_unk009c5ff0)(AiAlertObj *object);
extern i32 nbaddies_can_see_players;
// GLOBAL: LEGOBATMAN 0x009c5b54
extern i32 g_unk009c5b54;
// GLOBAL: LEGOBATMAN 0x009c5b4c
extern i32 g_unk009c5b4c;

// Ages who is aware of whom and picks an opponent for every creature
// (saga-pc GameCreatureOpponentSelection).
// FUNCTION: LEGOBATMAN 0x00443f20
void FUN_00443f20(AiSelectSys *system, i32 count, AiAlertObj **objects,
                  i32 goody_count, AiAlertObj **goodies, i32 baddy_count,
                  AiAlertObj **baddies, u64 awareness, f32 unused) {
  i32 i;
  i32 j;
  f32 distance;
  i32 complete;
  AiAlertObj *object;
  i32 budget;
  AiAlertObj *goody;
  f32 best_distance;
  AiAlertObj *best_baddy;
  AiAlertObj *baddy;
  i32 have_distance;
  i32 (*ignored)(AiAlertObj *object);
  AiAlertObj *baddy_object;
  AiAlertObj *other;
  f32 metric;
  u64 bit;
  u64 known;
  u64 known2;
  nuvec_s difference = {0.0f, 0.0f, 0.0f};
  distance = 0.0f;
  budget = 32;
  complete = 0;
  if (system == NULL) {
    return;
  }
  if (g_alertObjB != NULL) {
    g_alertTimerB -= FRAMETIME;
    if (g_alertTimerB <= 0.0f) {
      g_alertObjB = NULL;
    }
  }
  if (goody_count == 0) {
    return;
  }
  if (baddy_count == 0) {
    complete = 1;
  }
  if (g_alertObjA != NULL && g_alertObjA->is_character &&
      (g_alertObjA->flags1f8 & 5) == 0 &&
      (g_alertObjA->p54->p->flags & 0x8000) == 0) {
    i = 0;
    if (baddy_count > 0) {
      do {
        baddy = baddies[i];
        if ((((u64)1 << g_alertObjA->object_id) & baddy->awareness) != 0) {
          baddy->owner->alert_target = g_alertObjA;
          baddy->owner->alert_timer = 5.0f;
        } else if (AI_SELECT_WORLD
                       ->rooms_visible_ptr[baddy->owner->portal_room] != 0) {
          difference.x = g_unk009c5fc8.x - baddy->collision_position.x;
          if (difference.x < baddy->hear_distance) {
            difference.z = g_unk009c5fc8.z - baddy->collision_position.z;
            if (difference.z < baddy->hear_distance) {
              difference.y = g_unk009c5fc8.y - baddy->collision_position.y;
              if (difference.y < baddy->max_view_height &&
                  difference.y > baddy->min_view_height) {
                distance =
                    difference.x * difference.x + difference.z * difference.z;
                if (distance < baddy->hear_distance * baddy->hear_distance) {
                  baddy->owner->alert_target = g_alertObjA;
                  baddy->awareness |= (u64)1 << g_alertObjA->object_id;
                  awareness |= baddy->awareness;
                  baddy->owner->alert_timer = 5.0f;
                }
              }
            }
          }
        }
      } while (++i < baddy_count);
    }
    g_unk009c5ffc -= FRAMETIME;
    if (g_unk009c5ffc <= 0.0f) {
      g_alertObjA = NULL;
    }
  }
  if (system->goody_idx >= goody_count) {
    system->goody_idx = 0;
  }
  // Pending choices survive budget exhaustion. Publish only after a pass
  // finishes without changing the baddies' assignments.
  do {
    if (complete) {
      break;
    }
    while (system->goody_idx < goody_count && budget > 0) {
      best_distance = 1.0e9f;
      goody = goodies[system->goody_idx];
      best_baddy = NULL;
      i = 0;
      if (baddy_count > 0)
        do {
          baddy = baddies[i];
          --budget;
          have_distance = 0;
          if (baddy == goody || baddy->ai->pending_opponent == goody) {
            continue;
          }
          baddy_object = baddy->owner;
          if (baddy_object->character_context == 0x6d) {
            goody->awareness &= ~((u64)1 << baddy->object_id);
          } else if (baddy_object->cannot_be_seen) {
            goody->awareness &= ~((u64)1 << baddy->object_id);
          } else if (goody->awareness & ((u64)1 << baddy->object_id)) {
            distance =
                NuVecDist(&baddy->position, &goody->position, &difference);
            have_distance = 1;
            if (distance >=
                goody->view_distance + baddy->ai_visibility_extension) {
              goody->awareness &= ~((u64)1 << baddy->object_id);
            }
          } else if (AI_SELECT_WORLD->object_sys
                         ->line_of_sight[goody->object_id] &
                     ((u64)1 << baddy->object_id)) {
            distance =
                NuVecDist(&baddy->position, &goody->position, &difference);
            have_distance = 1;
            if (FUN_00443cf0((Unk443cf0Obj *)goody, (Unk443cf0Obj *)baddy,
                             distance, awareness, difference.x, difference.z)) {
              goody->awareness |= (u64)1 << baddy->object_id;
              awareness |= goody->awareness;
            }
          }
          ignored = g_unk009c5ff0;
          if (ignored != NULL && ignored(goody->owner) &&
              !baddy->owner->sees_hidden) {
            baddy->awareness &= ~((u64)1 << goody->object_id);
          } else if (goody->owner->character_context == 0x6d ||
                     goody->owner->cannot_be_seen) {
            baddy->awareness &= ~((u64)1 << goody->object_id);
          } else if (baddy->owner->alert_target == goody) {
            baddy->awareness |= (u64)1 << goody->object_id;
            awareness |= baddy->awareness;
          } else if (baddy->awareness & ((u64)1 << goody->object_id)) {
            if (!have_distance) {
              distance =
                  NuVecDist(&baddy->position, &goody->position, &difference);
            }
            have_distance = 1;
            if (distance >=
                goody->ai_visibility_extension + baddy->view_distance) {
              baddy->awareness &= ~((u64)1 << goody->object_id);
            }
          } else if (AI_SELECT_WORLD->object_sys
                         ->line_of_sight[baddy->object_id] &
                     ((u64)1 << goody->object_id)) {
            if (!have_distance) {
              distance =
                  NuVecDist(&baddy->position, &goody->position, &difference);
            }
            have_distance = 1;
            if (FUN_00443cf0((Unk443cf0Obj *)baddy, (Unk443cf0Obj *)goody,
                             distance, awareness, -difference.x,
                             -difference.z)) {
              baddy->awareness |= (u64)1 << goody->object_id;
              awareness |= baddy->awareness;
            }
          }
          if (!(goody->awareness & ((u64)1 << baddy->object_id)) &&
              !(baddy->awareness & ((u64)1 << goody->object_id))) {
            continue;
          }
          if (!have_distance) {
            distance =
                NuVecDist(&baddy->position, &goody->position, &difference);
          }
          baddy_object = baddy->owner;
          if (goody->p54->untargetable) {
            baddy_object->excluded_opponents |= (u64)1 << goody->object_id;
          } else if ((baddy_object->players_only &&
                      goody->owner != (AiAlertObj *)player &&
                      goody->owner != (AiAlertObj *)player2) ||
                     goody->owner->id == id_DRAGBOMBGROUND ||
                     goody->owner->id == id_DRAGBOMBAIR ||
                     goody->owner->id == id_DRAGBOMBWATER ||
                     goody->owner->id == id_DRAGBOMBLAND ||
                     goody->owner->id == id_DRAGBOMBSPACE) {
            baddy_object->excluded_opponents |= (u64)1 << goody->object_id;
          } else if (baddy_object->id == g_unk00936494) {
            goody->owner->excluded_opponents |= (u64)1 << goody->object_id;
          }
          if (!(baddy->owner->excluded_opponents &
                ((u64)1 << goody->object_id))) {
            if (baddy->ai->pending_nearest_metric > distance) {
              baddy->ai->pending_nearest_opponent = goody;
              baddy->ai->pending_nearest_metric = distance;
            }
            if (baddy->ai->opponent == goody) {
              metric = distance - g_unk0093b0a4;
            } else {
              metric = distance;
            }
            if (baddy->awareness & ((u64)1 << goody->object_id)) {
              if (baddy->ai->pending_opponent != NULL) {
                if (goody->is_player && baddy->owner->prefers_players) {
                  if (!baddy->ai->pending_opponent->is_player ||
                      metric < baddy->ai->pending_opponent_metric) {
                    best_distance = distance;
                    best_baddy = baddy;
                  }
                }
              } else if (!baddy->ai->needs_line_of_sight ||
                         (AI_SELECT_WORLD->object_sys
                              ->line_of_sight[baddy->object_id] &
                          ((u64)1 << goody->object_id)) ||
                         baddy->owner->alert_target == goody) {
                if (metric < best_distance) {
                  best_distance = distance;
                  best_baddy = baddy;
                }
              }
            }
          }
          if (baddy->p54->untargetable) {
            goody->owner->excluded_opponents |= (u64)1 << baddy->object_id;
          }
          if (!(goody->owner->excluded_opponents &
                ((u64)1 << baddy->object_id))) {
            other = NULL;
            if (Player[0] != NULL && Player[1] != NULL) {
              if (goody->owner == (AiAlertObj *)Player[0]) {
                other = (AiAlertObj *)Player[1];
              } else if (goody->owner == (AiAlertObj *)Player[1]) {
                other = (AiAlertObj *)Player[0];
              }
            }
            if (goody->ai->pending_nearest_metric > distance) {
              goody->ai->pending_nearest_opponent = baddy;
              goody->ai->pending_nearest_metric = distance;
            }
            if (goody->ai->opponent == baddy) {
              metric = distance - g_unk0093b0a4;
            } else if (goody->owner->shares_opponents &&
                       baddy->ai->opponent == other) {
              metric = 1.0e9f;
            } else {
              metric = distance;
            }
            if ((goody->awareness & ((u64)1 << baddy->object_id)) &&
                (!goody->ai->needs_line_of_sight ||
                 (AI_SELECT_WORLD->object_sys->line_of_sight[goody->object_id] &
                  ((u64)1 << baddy->object_id)))) {
              if (goody->ai->pending_opponent != NULL &&
                  goody->ai->pending_opponent->owner != NULL) {
                if (baddy->owner->character_context == 0x5a) {
                  if (goody->ai->pending_opponent->owner->character_context !=
                      0x5a) {
                    continue;
                  }
                } else if (goody->ai->pending_opponent->owner
                               ->character_context == 0x5a) {
                  goto choose;
                }
                if (!(metric < goody->ai->pending_opponent_metric)) {
                  continue;
                }
              }
            choose:
              goody->ai->pending_opponent = baddy;
              goody->ai->pending_opponent_metric = distance;
            }
          }
        } while (++i < baddy_count);
      if (best_baddy != NULL && best_baddy->ai->pending_opponent != goody) {
        best_baddy->ai->pending_opponent = goody;
        best_baddy->ai->pending_opponent_metric = best_distance;
        system->reset_flags |= 2;
        if (!(goody->owner->excluded_opponents &
              ((u64)1 << best_baddy->object_id)) &&
            (goody->awareness & ((u64)1 << best_baddy->object_id))) {
          if (!goody->ai->pending_opponent_is_a_threat ||
              goody->ai->pending_opponent_metric > best_distance) {
            goody->ai->pending_opponent = best_baddy;
            goody->ai->pending_opponent_metric = best_distance;
            goody->ai->pending_opponent_is_a_threat = 1;
          }
        }
      }
      ++system->goody_idx;
      if (system->goody_idx >= goody_count) {
        system->goody_idx = 0;
        if (system->reset_flags & 2) {
          system->reset_flags &= ~2;
          complete = 0;
        } else {
          complete = 1;
        }
      }
    }
  } while (budget > 0);
  if (!complete) {
    return;
  }
  system->goody_idx = 0;
  nbaddies_can_see_players = 0;
  g_unk009c5b54 = 0;
  g_unk009c5b4c = 0;
  // Losing LOS alone does not erase the seen history; losing awareness does.
  for (j = 0; j < goody_count; ++j) {
    goody = goodies[j];
    for (i = 0; i < baddy_count; ++i) {
      baddy = baddies[i];
      bit = (u64)1 << baddy->object_id;
      known = goody->awareness & bit;
      if (known != 0 &&
          (AI_SELECT_WORLD->object_sys->line_of_sight[goody->object_id] &
           bit) != 0) {
        goody->owner->seen_opponents |= bit;
      } else {
        other = goody->owner;
        if ((other->seen_opponents & bit) != 0 && known == 0) {
          other->seen_opponents &= ~bit;
        }
      }
      bit = (u64)1 << goody->object_id;
      known2 = baddy->awareness & bit;
      if (known2 != 0 &&
          (AI_SELECT_WORLD->object_sys->line_of_sight[baddy->object_id] &
           bit) != 0) {
        baddy->owner->seen_opponents |= bit;
      } else {
        other = baddy->owner;
        if ((other->seen_opponents & bit) != 0 && known2 == 0) {
          other->seen_opponents &= ~bit;
        }
      }
    }
  }
  for (i = 0; i < count; ++i) {
    object = objects[i];
    object->ai->opponent = object->ai->pending_opponent;
    object->ai->opponent_metric = object->ai->pending_opponent_metric;
    object->ai->opponent_is_a_threat = object->ai->pending_opponent_is_a_threat;
    object->ai->nearest_opponent = object->ai->pending_nearest_opponent;
    object->ai->nearest_opponent_metric = object->ai->pending_nearest_metric;
    object->ai->pending_nearest_opponent = NULL;
    object->ai->pending_nearest_metric = 1.0e9f;
    object->ai->pending_opponent = NULL;
    object->ai->pending_opponent_metric = 1.0e9f;
    object->ai->pending_opponent_is_a_threat = 0;
    if (awareness & ((u64)1 << object->object_id)) {
      object->ai->draws_attention = 1;
    } else {
      object->ai->draws_attention = 0;
    }
    object->owner->made_noise = 0;
    object->owner->excluded_opponents = 0;
    if (player != NULL && (object->owner->seen_opponents &
                           ((u64)1 << ((AiAlertObj *)player)->object_id))) {
      ++nbaddies_can_see_players;
      ++g_unk009c5b54;
    } else if (player2 != NULL &&
               (object->owner->seen_opponents &
                ((u64)1 << ((AiAlertObj *)player2)->object_id))) {
      ++nbaddies_can_see_players;
      ++g_unk009c5b4c;
    }
    if (object->owner->forced_opponent != NULL) {
      object->ai->opponent = object->owner->forced_opponent;
      object->ai->opponent_metric = NuVecDist(&object->ai->opponent->position,
                                              &object->position, &difference);
      if (object->ai->opponent->ai->opponent == object) {
        object->ai->opponent_is_a_threat = 1;
      } else {
        object->ai->opponent_is_a_threat = 0;
      }
    }
  }
}

struct Ai445230Data {
  u32 f0;
  u32 f4;
};
struct Ai445230Obj {
  u8 pad0[0x54];
  Ai445230Data *data; // 0x54
  u8 pad58[0x1f8 - 0x58];
  u32 flags1f8; // 0x1f8
  u32 flags1fc; // 0x1fc
  u8 pad200[0x257 - 0x200];
  u8 dead; // 0x257
  u8 pad258;
  u8 object_id; // 0x259
  u8 pad25a[0x270 - 0x25a];
  u64 awareness; // 0x270
  u8 pad278[0x364 - 0x278];
  void *opponent;              // 0x364
  f32 opponent_metric;         // 0x368
  void *nearest_opponent;      // 0x36c
  f32 nearest_opponent_metric; // 0x370
  void *pending_nearest;       // 0x374
  f32 pending_nearest_metric;  // 0x378
  void *pending_opponent;      // 0x37c
  f32 pending_opponent_metric; // 0x380
  u8 pad384[0x480 - 0x384];
  u32 ai_flags; // 0x480
  u8 pad484[0x1158 - 0x484];
  void *takeover_source; // 0x1158
  u8 pad115c[0x13c8 - 0x115c];
  u64 seen_opponents; // 0x13c8
  u8 pad13d0[0x13d8 - 0x13d0];
  void *alert_target; // 0x13d8
  u8 pad13dc[0x1410 - 0x13dc];
  u32 flags1410; // 0x1410
  u8 pad1414[0x1574 - 0x1414];
  Ai445230Data *disguise; // 0x1574
  u8 pad1578[0x1648 - 0x1578];
};
extern struct Unk449f70Obj *g_unk00ab364c;
extern i32 g_unk00ab3648;
extern GameObject_s *Player[8];
extern i32 FreePlay;
extern i32 g_unk00936e34;
extern i32 party_cant_be_under_cover;

static __forceinline u32 AiBaddieFlags(Ai445230Data *data) {
  if (data != NULL) {
    return data->f4 & 0x204;
  }
  return 0;
}

static __forceinline u32 AiPartyFlags(Ai445230Data *const &data) {
  if (g_unk00960894->area != NULL &&
      !(*(u32 *)((u8 *)g_unk00960894->area + 0x7c) & 0x4000)) {
    return ~(data->f4 >> 2) & 1;
  }
  return data->f4 & 0x204;
}

// Makes the two sides forget each other and works out whether the party is
// under cover (saga-pc MakeBaddiesForgetAboutParty).
// STUB: LEGOBATMAN 0x00445230
void FUN_00445230(i32 check_hostility) {
  i32 counts[2];
#define baddie_count counts[0]
#define player_count counts[1]
  baddie_count = 0;
  player_count = 0;
  Ai445230Obj *baddies[64];
  Ai445230Obj *party[64];
  Ai445230Obj **baddie_cursor = baddies;
  Ai445230Obj **party_cursor = party;
  Ai445230Obj *object = (Ai445230Obj *)g_unk00ab364c;
  i32 count = g_unk00ab3648;
  i32 i;
  i32 j;
  for (i = 0; i < count; ++i, ++object) {
    if ((object->flags1fc & 1) == 0 || (object->flags1fc & 0x1000) == 0 ||
        object->dead != 0) {
      continue;
    }
    if ((object->flags1f8 & 1) != 0) {
      ++player_count;
      *party_cursor++ = object;
    } else if ((object->flags1f8 & 4) == 0) {
      ++baddie_count;
      *baddie_cursor++ = object;
    }
  }
  if (check_hostility != 0) {
    for (i = 0; i < baddie_count; ++i) {
      for (j = 0; j < player_count; ++j) {
        if ((party[j]->awareness & ((u64)1 << baddies[i]->object_id)) != 0 &&
            (((u64 *)((Unk443cf0World *)g_unk00960894)
                  ->f29d0)[party[j]->object_id + 1] &
             ((u64)1 << baddies[i]->object_id)) != 0) {
          return;
        }
      }
    }
  }
  for (i = 0; i < baddie_count; ++i) {
    for (j = 0; j < player_count; ++j) {
      party[j]->awareness &= ~((u64)1 << baddies[i]->object_id);
      baddies[i]->awareness &= ~((u64)1 << party[j]->object_id);
    }
  }
  object = (Ai445230Obj *)g_unk00ab364c;
  for (i = 0; i < g_unk00ab3648; ++i, ++object) {
    if ((object->flags1fc & 1) == 0 || (object->flags1fc & 0x1000) == 0 ||
        object->dead != 0) {
      continue;
    }
    object->pending_nearest = NULL;
    object->pending_nearest_metric = 1000000000.0f;
    object->ai_flags &= ~0x5800;
    object->opponent = NULL;
    object->opponent_metric = 1000000000.0f;
    object->nearest_opponent = NULL;
    object->nearest_opponent_metric = 1000000000.0f;
    object->pending_opponent = NULL;
    object->pending_opponent_metric = 1000000000.0f;
    object->awareness = 0;
    object->seen_opponents = 0;
    object->alert_target = NULL;
  }
  party_under_cover = 0;
  g_alertObjA = NULL;
  g_unk009c5ffc = 0.0f;
  if (party_cant_be_under_cover != 0) {
    return;
  }
  if (g_unk00936e34 != 0) {
    party_under_cover = 1;
    for (GameObject_s **pp = Player; (i32)pp < (i32)(Player + 8); pp++) {
      Ai445230Obj *player = (Ai445230Obj *)*pp;
      if (player == NULL || (player->flags1fc & 1) == 0 ||
          (player->flags1fc & 0x1000) == 0 || player->dead != 0 ||
          (player->flags1410 & 0x10000000) != 0) {
        continue;
      }
      Ai445230Data *disguise = player->disguise;
      if (disguise != NULL && AiPartyFlags(disguise) != 0) {
        continue;
      }
      if ((FreePlay != 0 ||
           (*(u32 *)((u8 *)g_unk00960894->current_level + 0x64) & 0x1000000)) &&
          AiPartyFlags(player->data) != 0 && player->takeover_source == NULL) {
        continue;
      }
      if ((player->data->f4 & 0x80000) == 0) {
        party_under_cover = 0;
      }
    }
    return;
  }
  i32 all_under_cover = 1;
  for (GameObject_s **pp = Player; (i32)pp < (i32)(Player + 8); pp++) {
    Ai445230Obj *player = (Ai445230Obj *)*pp;
    if (player == NULL || (player->flags1fc & 1) == 0 ||
        (player->flags1fc & 0x1000) == 0 || player->dead != 0 ||
        (player->flags1410 & 0x10000000) != 0) {
      continue;
    }
    if ((player->disguise != NULL && AiBaddieFlags(player->disguise) != 0) ||
        ((FreePlay != 0 ||
          (*(u32 *)((u8 *)g_unk00960894->current_level + 0x64) & 0x1000000)) &&
         AiBaddieFlags(player->data) != 0 && player->takeover_source == NULL)) {
      party_under_cover = 1;
    }
    if ((player->data->f4 & 0x80000) == 0) {
      all_under_cover = 0;
    }
  }
  if (all_under_cover != 0) {
    party_under_cover = 1;
  }
}

struct Ai445Entry {
  char pad0[0xe];
  u8 b0e;
};
struct Ai445Obj {
  char pad0[0x190];
  f32 x190;
  f32 y194;
  f32 z198;
  char pad19c[0x246 - 0x19c];
  u16 u246;
  char pad248[0x3a4 - 0x248];
  f32 x3a4;
  f32 y3a8;
  f32 z3ac;
  char pad3b0[0x3ec - 0x3b0];
  i32 f3ec;
  u8 f3f0;
  char pad3f1[0x15d0 - 0x3f1];
  Ai445Entry *p15d0;
};
struct Ai445World {
  char pad0[0x4784];
  void *tbl;
};
extern "C++" void GameObjectSetCanUse(Ai445Obj *obj, void *target, u8 action,
                                      u8 b, f32 time);
extern "C++" Ai445Entry *FUN_005e2220(void *t, Ai445Obj *p, i32 id, u8 a, u8 b,
                                      void *cb);
extern "C++" i32 FUN_005e22c0(Ai445Obj *p, u8 v);

// Local views of APIOBJECT and its AI packet for the 2D creature separation
// (offsets from the disassembly).
struct Ai2DPacket {
  u8 pad0[0x104];
  f32 destination_x; // 0x104
  f32 destination_y; // 0x108
  f32 destination_z; // 0x10c
  u8 pad110[4];
  f32 position_x;   // 0x114
  f32 position_y;   // 0x118
  f32 position_z;   // 0x11c
  f32 mover_height; // 0x120
  u8 pad124[0x190 - 0x124];
  f32 antinode_timer; // 0x190
  u8 pad194[0x1f0 - 0x194];
  union {
    u32 flags; // 0x1f0
    struct {
      u32 : 14;
      u32 draws_attention : 1; // bit 14
      u32 clockwise : 1;       // bit 15
    };
  };
};
struct Ai2DObj {
  u8 pad0[4];
  Ai2DPacket *ai; // 0x4
  u8 pad8[0x5c - 8];
  nuvec_s position; // 0x5c
  u8 pad68[0x17c - 0x68];
  f32 min_y; // 0x17c
  u8 pad180[0x188 - 0x180];
  f32 max_y; // 0x188
  u8 pad18c[0x1f8 - 0x18c];
  u32 motion_flags; // 0x1f8
  u32 flags_low;    // 0x1fc
  u8 pad200[0x25e - 0x200];
  u16 priority;          // 0x25e
  u16 resolved_priority; // 0x260
  u8 pad262[2];
  Ai2DObj *collision_link; // 0x264
};
i32 NuAtan2D(f32 dx, f32 dy);
i32 NuAngSub(i32 a, i32 b);
i32 NuAngAdd(i32 a, i32 b);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
i32 FUN_0073c990(f32 v);
// GLOBAL: LEGOBATMAN 0x0099e294
extern f32 ai_moveradius;
extern f64 g_unk008543d8;

// FUNCTION: LEGOBATMAN 0x00445760
void Unk_00445760(void) {}

// FUNCTION: LEGOBATMAN 0x00445770
static void CreatureInteractionOrbit(Ai2DObj *object, nuvec_s *difference,
                                     Ai2DObj *centre, f32 radius) {
  f32 fraction;
  i32 turn;
  nuvec_s *difference_local = difference;
  Ai2DObj *object_local = object;
  i32 limit;
  i32 angle;
  f32 radius_local = radius;
  f32 squared_distance;
  squared_distance = (difference_local->z * difference_local->z) +
                     (difference_local->x * difference_local->x);
  if (squared_distance < (f64)radius_local * radius_local) {
    f32 centre_x;
    difference_local->x = object_local->position.x - centre->position.x;
    difference_local->z = object_local->position.z - centre->position.z;
    angle = NuAtan2D(difference_local->x, difference_local->z);
    centre_x = centre->position.x;
    difference_local->x = object_local->ai->destination_x - centre_x;
    difference_local->z = object_local->ai->destination_z - centre->position.z;
    i32 a2 = NuAtan2D(difference_local->x, difference_local->z);
    turn = NuAngSub(a2, angle);
    fraction = ai_moveradius / radius_local;
    limit = (i32)(fraction * g_unk008543d8);
    if (turn > limit) {
      turn = limit;
    } else if (turn < -limit) {
      turn = -limit;
    }
    angle = NuAngAdd(angle, turn);
    difference_local->x = 0.0f;
    difference_local->y = 0.0f;
    difference_local->z = radius_local;
    NuVecRotateY(difference_local, difference_local, angle);
    object_local->ai->position_x = difference_local->x + centre->position.x;
    object_local->ai->position_y = object_local->ai->destination_y;
    object_local->ai->position_z = centre->position.z + difference_local->z;
  }
}

extern f32 g_unk0099e29c; // antinode_time
void FUN_006a85a0(void *system, i32 count, Ai2DObj **objects, i32 *immovable);

// FUNCTION: LEGOBATMAN 0x00445900
void GameCreatureInteraction2D(void *system, i32 object_count,
                               Ai2DObj **objects, i32 *immovable,
                               f32 delta_time) {
  i32 index;
  i32 first_index;
  i32 second_index;
  i32 first_fixed;
  i32 second_fixed;
  Ai2DObj *first;
  Ai2DObj *second;
  nuvec_s difference;
  f32 radius;
  f32 minimum;
  for (index = 0; index < object_count; ++index) {
    first = objects[index];
    first->ai->antinode_timer -= delta_time;
    if (first->ai->antinode_timer < 0.0f) {
      first->ai->antinode_timer = 0.0f;
    }
  }
  for (first_index = 0; first_index < object_count - 1; ++first_index) {
    first = objects[first_index];
    for (second_index = first_index + 1; second_index < object_count;
         ++second_index) {
      second = objects[second_index];
      radius = first->ai->mover_height + second->ai->mover_height;
      difference.x = first->ai->position_x - second->ai->position_x;
      if (difference.x > radius || (minimum = -radius) > difference.x) {
        continue;
      }
      difference.z = first->ai->position_z - second->ai->position_z;
      if (difference.z > radius || difference.z < minimum) {
        continue;
      }
      if (first->min_y > second->max_y || second->min_y > first->max_y) {
        continue;
      }
      if (first->collision_link == second || second->collision_link == first) {
        continue;
      }
      if (immovable != NULL) {
        first_fixed = immovable[first_index];
        second_fixed = immovable[second_index];
      } else {
        first_fixed = 0;
        second_fixed = 0;
      }
      if (first->flags_low & 0x80) {
        first_fixed = 1;
      }
      if (second->flags_low & 0x80) {
        second_fixed = 1;
      }
      if (second->priority < first->priority) {
        first_fixed = 1;
      } else if (second->priority > first->priority) {
        second_fixed = 1;
      } else {
        continue;
      }
      if (first_fixed && second_fixed) {
        continue;
      }
      if (!(NuFsqrt(difference.x * difference.x + difference.z * difference.z) <
            radius)) {
        continue;
      }
      difference.y = 0.0f;
      if (first_fixed) {
        if (first->priority > second->resolved_priority) {
          second->resolved_priority = first->priority;
          difference.x = -difference.x;
          difference.z = -difference.z;
          CreatureInteractionOrbit(second, &difference, first, radius);
        }
      } else if (second_fixed) {
        if (second->priority > first->resolved_priority) {
          first->resolved_priority = second->priority;
          CreatureInteractionOrbit(first, &difference, second, radius);
        }
      } else {
        first->resolved_priority = second->priority;
        difference.x = -difference.x;
        difference.z = -difference.z;
        CreatureInteractionOrbit(second, &difference, first, radius);
      }
      if (first->ai->antinode_timer > g_unk0099e29c &&
          second->ai->antinode_timer > g_unk0099e29c) {
        if (first->ai->antinode_timer > second->ai->antinode_timer) {
          second->ai->antinode_timer = first->ai->antinode_timer;
          second->ai->clockwise = first->ai->clockwise;
        } else {
          first->ai->antinode_timer = second->ai->antinode_timer;
          first->ai->clockwise = second->ai->clockwise;
        }
      } else if (second->ai->antinode_timer > g_unk0099e29c) {
        first->ai->antinode_timer = second->ai->antinode_timer;
        first->ai->clockwise = second->ai->clockwise;
      } else if (first->ai->antinode_timer > 0.0f) {
        second->ai->antinode_timer = first->ai->antinode_timer;
        second->ai->clockwise = first->ai->clockwise;
      }
      if ((first->motion_flags ^ second->motion_flags) & 1) {
        first->ai->draws_attention = 1;
        second->ai->draws_attention = 1;
      }
    }
  }
  FUN_006a85a0(system, object_count, objects, immovable);
}

static inline i32 EntryReverse(Ai445Entry *e) {
  if (e != NULL)
    return e->b0e;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00445f00
static i32 FUN_00445f00(Ai445Obj *o) {
  GameObjectSetCanUse(o, 0, 6, 0, 1.0f);
  NUVEC d;
  d.x = o->x3a4 - o->x190;
  d.y = 0.0f;
  d.z = o->z3ac - o->z198;
  f32 mag = NuVecMag(&d);
  if (o->p15d0 != 0) {
    i32 r = FUN_005e22c0(o, 2);
    if (r == 0) {
      o->p15d0 = 0;
    }
  }
  if (o->p15d0 == 0) {
    o->p15d0 = FUN_005e2220(((Ai445World *)g_unk00960894)->tbl, o, o->f3ec,
                            o->f3f0, 2, 0);
  }
  i32 c;
  if (EntryReverse(o->p15d0)) {
    c = o->f3f0;
  } else {
    c = o->f3f0 == 0;
  }
  NUVEC v;
  v.x = c ? mag : -mag;
  v.y = 0.0f;
  v.z = 0.0f;
  NuVecRotateY(&d, &v, o->u246);
  o->x3a4 = d.x + o->x190;
  o->y3a8 = o->y194;
  o->z3ac = d.z + o->z198;
  return 1;
}

struct WallShuffleConn {
  u8 pad0[0x10];
  u8 node_indices[2]; // 0x10
};
struct WallShufflePath {
  u8 pad0[0x7c];
  u8 *nodes; // 0x7c, stride 0x5c, position at +4
};
struct WallShuffleObj {
  u8 pad0[0x5c];
  nuvec_s position; // 0x5c
  u8 pad68[0x3a4 - 0x68];
  nuvec_s movement_position; // 0x3a4
  u8 pad3b0[0x3e8 - 0x3b0];
  WallShufflePath *path; // 0x3e8
  WallShuffleConn *conn; // 0x3ec
  u8 direction;          // 0x3f0
  u8 pad3f1[0x9ca - 0x3f1];
  u16 takeover_angle; // 0x9ca
  u8 pad9cc[0x9db - 0x9cc];
  u8 character_context; // 0x9db, 0x45 = wall shuffle
  u8 pad9dc[0x1414 - 0x9dc];
  u32 flags_1414; // 0x1414
};
i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement, f32 radius,
                         f32 scale_y, i32 scan_flags, u32 terrain_mask);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecScale(nuvec_s *v, nuvec_s *v0, f32 k);
// GLOBAL: LEGOBATMAN 0x00aca1f0
extern u32 g_unk00aca1f0;
// GLOBAL: LEGOBATMAN 0x009623b4
extern u32 g_unk009623b4;
// GLOBAL: LEGOBATMAN 0x00851ae8
extern const f64 g_unk00851ae8;
extern const f32 g_unk00851344;

// FUNCTION: LEGOBATMAN 0x00446080
static i32 GameAIWallShuffle(WallShuffleObj *object) {
  nuvec_s wall_direction = {0.0f, 0.0f, 0.0f};
  nuvec_s lateral, ray, opposite, movement;
  f32 first_distance, second_distance, distance, scale;
  u16 angle;
  u8 *other_node, *node;

  object->flags_1414 |= 0x40000;
  other_node = object->path->nodes +
               object->conn->node_indices[object->direction == 0] * 0x5c;
  node = object->path->nodes +
         object->conn->node_indices[object->direction] * 0x5c;
  if (object->character_context == 0x45) {
    angle = object->takeover_angle;
    wall_direction.x = 0.0f;
    wall_direction.y = 0.0f;
    wall_direction.z = 1.0f;
    NuVecRotateY(&wall_direction, &wall_direction, angle);
  } else {
    NuVecSub(&lateral, (nuvec_s *)(other_node + 4), (nuvec_s *)(node + 4));
    lateral.y = 0.0f;
    NuVecNorm(&lateral, &lateral);
    NuVecRotateY(&lateral, &lateral, 0x4000);
    opposite.x = -lateral.x;
    opposite.y = 0.0f;
    opposite.z = -lateral.z;
    ray = lateral;
    if (NewRayCastScaleYMask((nuvec_s *)(node + 4), &ray, 0.0f, 1.0f, 0,
                             g_unk009623b4 | g_unk00aca1f0 | 0x5f) != 0) {
      first_distance = NuVecMag(&ray);
    } else {
      first_distance = g_unk00851344;
    }
    ray = opposite;
    if (NewRayCastScaleYMask((nuvec_s *)(node + 4), &ray, 0.0f, 1.0f, 0,
                             g_unk009623b4 | g_unk00aca1f0 | 0x5f) != 0) {
      second_distance = NuVecMag(&ray);
    } else {
      second_distance = g_unk00851344;
    }
    if (first_distance < g_unk00851ae8 || second_distance < g_unk00851ae8) {
      if (second_distance > first_distance) {
        wall_direction = lateral;
      } else {
        wall_direction = opposite;
      }
    }
    angle = (u16)NuAtan2D(wall_direction.x, wall_direction.z);
  }
  movement.x = object->movement_position.x - object->position.x;
  movement.y = 0.0f;
  movement.z = object->movement_position.z - object->position.z;
  distance = NuVecMag(&movement);
  if (distance > ai_moveradius) {
    scale = ai_moveradius / distance;
    scale = scale * 2.0;
    NuVecScale(&movement, &movement, scale);
  }
  NuVecRotateY(&movement, &movement, -angle);
  movement.z = 0.0f;
  NuVecRotateY(&movement, &movement, angle);
  NuVecScale(&wall_direction, &wall_direction, ai_moveradius);
  NuVecAdd(&movement, &movement, &wall_direction);
  object->movement_position.x = object->position.x + movement.x;
  object->movement_position.y = object->position.y;
  object->movement_position.z = object->position.z + movement.z;
  return 1;
}

typedef struct climb_slot_s {   // size 0x20
  nuvec_s normal;               // 0x00
  f32 impact_x;                 // 0x0c
  f32 impact_z;                 // 0x10
  struct AIPATHCNX *connection; // 0x14
  struct AIPATH *path;          // 0x18
  u32 flags;                    // 0x1c
} CLIMB_SLOT;
typedef struct climb_system_s { // size 0x8
  struct climb_slot_s *objects; // 0x0
  u16 count;                    // 0x4
  u16 capacity;                 // 0x6
} CLIMB_SYSTEM;
CLIMB_SLOT *FindClimbObject(CLIMB_SYSTEM *system, struct AIPATHCNX *connection);
f32 FUN_0065f200(void *surf, nuvec_s *pos, nuvec_s *out, i32 *a, i32 *b, f32 *c,
                 f32 *d, f32 *e);
// GLOBAL: LEGOBATMAN 0x00960494
extern i32 g_unk00960494;

struct Ai446470Node {
  char pad0[4];
  nuvec_s pos; // 0x4
  char pad10[0x5c - 0x10];
};
struct Ai446470Conn {
  char pad0[0x7c];
  Ai446470Node *nodes; // 0x7c
};
struct Ai446470Surf {
  i16 count; // 0x0
  char pad2[6];
  nuvec_s *verts; // 0x8
};
struct Ai446470Obj {
  char pad0[0x60];
  f32 f60; // 0x60
  char pad64[0x80 - 0x64];
  nuvec_s pos; // 0x80
  char pad8c[0x394 - 0x8c];
  f32 f394, f398, f39c, f3a0;
  nuvec_s pos3a4; // 0x3a4
  char pad3b0[0x3e8 - 0x3b0];
  Ai446470Conn *conn; // 0x3e8
  struct AIPATHCNX *f3ec;
  u8 f3f0;
  char pad3f1[0x958 - 0x3f1];
  nuvec_s pos958; // 0x958
  char pad964[0x9db - 0x964];
  i8 b9db;
  char pad9dc[0x1578 - 0x9dc];
  Ai446470Surf **surf; // 0x1578
  char pad157c[0x15f8 - 0x157c];
  CLIMB_SLOT *climb; // 0x15f8
};
struct Ai446470World {
  char pad0[0x478c];
  CLIMB_SYSTEM *climb; // 0x478c
};

// Object arrives in esi (register convention). Steers a climber along the
// surface: refreshes the cached climb slot, else sets the movement position
// (+0x3a4) to the neighbouring vertex in the direction of the connection.
// STUB: LEGOBATMAN 0x00446470
static void FUN_00446470(Ai446470Obj *o) {
  nuvec_s *from;
  i32 near_a, near_b, near_from;
  Ai446470Surf *surf, **surfs;
  nuvec_s *a, *p;
  if (o->climb == NULL || o->climb->connection != o->f3ec) {
    o->climb =
        FindClimbObject(((Ai446470World *)g_unk00960894)->climb, o->f3ec);
    return;
  }
  if (g_unk00960494 != -1 && o->b9db == g_unk00960494) {
    from = &o->pos958;
    GameObjectSetCanUse((Ai445Obj *)o, NULL, 0xb, 0, 5.0f);
  } else {
    from = &o->pos;
  }
  surfs = o->surf;
  if (surfs != NULL) {
    u8 *nodes = (u8 *)o->conn->nodes;
    u8 *an = nodes + ((u8 *)o->f3ec)[(o->f3f0 == 0) + 0x10] * 0x5c;
    u8 *bn0 = nodes + ((u8 *)o->f3ec)[o->f3f0 + 0x10] * 0x5c;
    Ai446470Node *bn = (Ai446470Node *)bn0;
    a = (nuvec_s *)(an + 4);
    FUN_0065f200(*surfs, a, NULL, &near_a, NULL, NULL, NULL, NULL);
    FUN_0065f200(*surfs, &bn->pos, NULL, &near_b, NULL, NULL, NULL, NULL);
    FUN_0065f200(*o->surf, from, NULL, &near_from, NULL, NULL, NULL, NULL);
    p = NULL;
    surf = *o->surf;
    if (near_a > near_b) {
      if (near_from < (*o->surf)->count - 1)
        p = &(*o->surf)->verts[near_from + 1];
    } else if (near_a < near_b) {
      if (near_from > 0)
        p = &(*o->surf)->verts[near_from - 1];
    }
    if (p != NULL) {
      o->pos3a4.x = p->x;
      o->pos3a4.y = p->y;
      o->pos3a4.z = p->z;
      o->f3a0 = 0.0f;
    } else {
      o->pos3a4 = *a;
      o->f3a0 = 0.0f;
    }
  } else {
    o->f394 = o->climb->impact_x + o->climb->normal.x;
    o->f398 = o->f60;
    o->f39c = o->climb->impact_z + o->climb->normal.z;
    o->f3a0 = 0.0f;
  }
}

// Keeps FUN_00446470 alive until its caller (0x449ff0) is ported.
void Unk_InlineUser_00446470(Ai446470Obj *o) { FUN_00446470(o); }

// FUNCTION: LEGOBATMAN 0x00446710
void AiApplyMask(AiMaskOwner *owner) {
  AiMaskList *list = owner->list;
  if (list == 0) {
    return;
  }
  for (i32 i = 0; i < list->count; i++) {
    AiMaskGroup *g = list->groups[i];
    for (i32 j = 0; j < g->count; j++) {
      AiMaskEntry *e = &g->entries[j];
      e->cur0 = e->src0;
      if (g_aiMask != 0) {
        e->cur0 = ~g_aiMask & e->src0;
      }
      u32 v = e->src1;
      e->cur1 = v;
      if (g_aiMask != 0) {
        e->cur1 = ~g_aiMask & v;
      }
    }
    list = owner->list;
  }
}

struct Unk4467c0Obj {
  char pad0[0x5c];
  NUVEC pos;
  char pad68[0x1f8 - 0x68];
  u32 f1f8;
  u32 f1fc;
  char pad200[0x257 - 0x200];
  u8 b257;
  char pad258[0x278 - 0x258];
  u64 mask;
  char pad280[0x1544 - 0x280];
  f32 f1544;
  char pad1548[0x1648 - 0x1548];
};
struct Unk4467c0Area {
  char pad0[0x10];
  NUVEC pos;
  f32 w;
  f32 h;
  f32 d;
  i16 rot;
  u8 flags;
  char pad2b[0x40 - 0x2b];
};
struct Unk4467c0Sub {
  char pad0[0x244];
  Unk4467c0Area *areas;
};
struct Unk4467c0World {
  char pad0[0x2bf8];
  Unk4467c0Sub *sub;
};
struct Unk449f70Obj;
extern struct Unk449f70Obj *g_unk00ab364c;
extern i32 HIGHGAMEOBJECT;
extern Unk4467c0World *WORLD;

// FUNCTION: LEGOBATMAN 0x004467c0
static void GameAIUpdateArea(Unk4467c0Area *area) {
  i32 idx = area - WORLD->sub->areas;
  area->flags &= 0xf8;
  Unk4467c0Obj *o = (Unk4467c0Obj *)g_unk00ab364c;
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
    if ((o->f1fc & 1) && (o->f1fc & 0x1000)) {
      if (o->b257 != 0 && !(o->f1544 > 0.0f) && !(o->f1fc & 0x80)) {
        continue;
      }
      NUVEC d;
      NuVecSub(&d, &o->pos, &area->pos);
      NuVecRotateY(&d, &d, -area->rot);
      if (d.x >= -area->w && (f64)d.y >= (f64)-0.1f && d.z >= -area->d &&
          d.x <= area->w && d.y <= area->h && d.z <= area->d) {
        o->mask |= (u64)1 << idx;
        if (o->f1fc & 0x80) {
          area->flags |= 1;
        }
        if (o->f1f8 & 1) {
          area->flags |= 4;
        } else if (!(o->f1f8 & 4)) {
          area->flags |= 2;
        }
      } else {
        o->mask &= ~((u64)1 << idx);
      }
    }
  }
}

struct Ai446990Path {
  u8 pad0[0x12];
  u16 connection_count; // 0x12
  u8 pad14[0x18 - 0x14];
  u32 updated_node_bits[8];    // 0x18
  u32 previous_inside_bits[8]; // 0x38
  u32 inside_bits[8];          // 0x58
  u8 pad78[0x7c - 0x78];
  u8 *nodes;       // 0x7c, stride 0x5c
  u8 *connections; // 0x80, stride 0x28, node indices at +0x10/+0x11
};
struct Ai446990PathSys {
  u8 count;
  u8 pad1[3];
  Ai446990Path **paths; // 0x4
};
struct Ai446990Sys {
  u8 pad0[0x21c];
  Ai446990PathSys *path_sys; // 0x21c
  u8 pad220[0x240 - 0x220];
  i32 area_count;       // 0x240
  Unk4467c0Area *areas; // 0x244
  u8 pad248[0x1690 - 0x248];
  u8 next_area_check; // 0x1690
};
void NuMemCpy(void *destination, const void *source, u32 count);
void FUN_006a9f40(Ai446990Sys *system, Ai446990Path *path, u8 *node);
void FUN_006b9ae0(Ai446990Sys *system, void *a, void *b, void *processor,
                  f32 frametime);
// GLOBAL: LEGOBATMAN 0x009cb33c
extern i32 netclient;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

// FUNCTION: LEGOBATMAN 0x00446990
void GameAISysStartFrame(Ai446990Sys *system) {
  i32 path_index;
  i32 connection_index;
  i32 script_index;
  Ai446990Path *path;
  u8 *connection;
  u8 *node;

  if (system == NULL || netclient != 0) {
    return;
  }
  if (system->path_sys != NULL) {
    for (path_index = 0; path_index < system->path_sys->count; ++path_index) {
      memset(system->path_sys->paths[path_index]->updated_node_bits, 0, 0x20);
      NuMemCpy(system->path_sys->paths[path_index]->previous_inside_bits,
               system->path_sys->paths[path_index]->inside_bits, 0x20);
      memset(system->path_sys->paths[path_index]->inside_bits, 0, 0x20);
    }
    for (path_index = 0; path_index < system->path_sys->count; ++path_index) {
      for (connection_index = 0;
           connection_index <
           system->path_sys->paths[path_index]->connection_count;
           ++connection_index) {
        path = system->path_sys->paths[path_index];
        connection = path->connections + connection_index * 0x28;
        node = system->path_sys->paths[path_index]->nodes +
               connection[0x10] * 0x5c;
        if (node[0x2a] != 0) {
          FUN_006a9f40(system, system->path_sys->paths[path_index], node);
        }
        path = system->path_sys->paths[path_index];
        node = path->nodes + connection[0x11] * 0x5c;
        if (node[0x2a] != 0) {
          FUN_006a9f40(system, path, node);
        }
      }
    }
  }
  if (system->next_area_check < system->area_count) {
    GameAIUpdateArea(&system->areas[system->next_area_check]);
    ++system->next_area_check;
    if (system->next_area_check >= system->area_count) {
      system->next_area_check = 0;
    }
  }
  for (script_index = 0; script_index < g_unk00960894->processor_count;
       ++script_index) {
    u8 *processor = g_unk00960894->processors + script_index * 0xdc;
    if ((processor[0x60] & 2) == 0) {
      FUN_006b9ae0(system, NULL, NULL, processor + 0x10, FRAMETIME);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00446c30
i32 CheckPosAIArea(UnkAIArea *area, NUVEC *position, float tolerance) {
  NUVEC local_position;
  if (area == NULL || position == NULL) {
    return 0;
  }

  NuVecSub(&local_position, position, &area->position);
  NuVecRotateY(&local_position, &local_position, -area->rotation);

  return local_position.x + tolerance >= -area->half_width &&
         local_position.y + tolerance >= -0.1f &&
         local_position.z + tolerance >= -area->half_depth &&
         local_position.x - tolerance <= area->half_width &&
         local_position.y - tolerance <= area->height &&
         local_position.z - tolerance <= area->half_depth;
}

struct CharNameView {
  char pad0[0xc];
  char *name;
  char pad10[0x48 - 0x10];
};
struct CharModelView {
  char pad0[4];
  void *hierarchy;
  char pad8[0x6c - 8];
};
struct CharSysNameView {
  i32 count;
  char pad4[0x18 - 4];
  CharModelView *models; // 0x18
  i16 *model_index;      // 0x1c
  CharNameView *chars;   // 0x20
};
extern CharSysNameView *apicharsys;

// GLOBAL: LEGOBATMAN 0x0093afb8
extern char *g_unk0093afb8[];

// FUNCTION: LEGOBATMAN 0x00446d50
char FindStoryCharByName(char *name) {
  if (NuStrICmp(name, "Everyone") == 0) {
    return 0x40;
  }
  if (CurrentStoryCList != NULL) {
    i32 i = 0;
    while (CurrentStoryCList[i].model_id != -1 && i < 0x40) {
      if (NuStrICmp(name,
                    apicharsys->chars[CurrentStoryCList[i].model_id].name) ==
          0) {
        return (char)i;
      }
      i++;
    }
  }
  return -1;
}
// from saga-pc legogame/gameai.cpp
// FUNCTION: LEGOBATMAN 0x00446de0
static i32 IsSpecialRouteCharacterSkipped(char *name) {
  for (i32 i = 0; g_unk0093afb8[i] != NULL; ++i) {
    if (NuStrICmp(name, g_unk0093afb8[i]) == 0) {
      return 1;
    }
  }
  return 0;
}

// Keeps IsSpecialRouteCharacterSkipped alive and static until its callers are
// in this file.
i32 Unk_InlineUser_00446de0(char *a, char *b, char *c) {
  return IsSpecialRouteCharacterSkipped(a) + IsSpecialRouteCharacterSkipped(b) +
         IsSpecialRouteCharacterSkipped(c);
}

struct SuitRouteRecord {
  u8 pad0[8];
  char *name; // 0x8
  u8 padc[0x50 - 0xc];
};
struct SuitRouteList {
  SuitRouteRecord *items;
  i32 count;
};
// GLOBAL: LEGOBATMAN 0x00965a14
extern SuitRouteList *g_965a14;

// FUNCTION: LEGOBATMAN 0x00446e30
static char SpecialRouteCharacterTypeID(char *name) {
  i32 skipped = 0;
  if (NuStrICmp(name, "Everyone") == 0) {
    return 0x40;
  }
  if (g_965a14->items != NULL) {
    for (i32 suit = 0; suit < g_965a14->count; ++suit) {
      if (NuStrICmp(name, g_965a14->items[suit].name) == 0) {
        return (char)suit;
      }
    }
  }
  if (CurrentStoryCList != NULL) {
    i32 route = 0;
    while (CurrentStoryCList[route + skipped].model_id != -1 &&
           route + skipped < 0x40) {
      if (IsSpecialRouteCharacterSkipped(
              apicharsys->chars[CurrentStoryCList[route + skipped].model_id]
                  .name)) {
        ++skipped;
      } else {
        if (NuStrICmp(
                name,
                apicharsys->chars[CurrentStoryCList[route + skipped].model_id]
                    .name) == 0) {
          return (char)(g_965a14->count + route);
        }
        ++route;
      }
    }
  }
  return -1;
}

// from saga-pc legogame/gameai.cpp (LevelCharacterName)
// FUNCTION: LEGOBATMAN 0x00446fd0
char *FUN_00446fd0(u8 index) {
  if (index != 0xff && CurrentStoryCList != NULL &&
      CurrentStoryCList[index].model_id != -1) {
    return apicharsys->chars[CurrentStoryCList[index].model_id].name;
  }
  return NULL;
}

// from saga-pc legogame/gameai.cpp
// FUNCTION: LEGOBATMAN 0x00447150
extern "C" i32 LevelCharacterGlobalID(u8 index) {
  if (index != 0xff && CurrentStoryCList != NULL) {
    return CurrentStoryCList[index].model_id;
  }
  return -1;
}

struct GameObject_s;
extern GameObject_s *Player[8];

struct UnkPlayerSlotView {
  u8 pad0[0x1416];
  u8 flags1416; // 0x1416
  u8 pad1417[0x15c8 - 0x1417];
  u8 player_index; // 0x15c8
};
struct UnkTargetView {
  u8 pad0[0x24c];
  u8 b24c; // 0x24c
};

extern i32 g_unkac74ec;
void Batman_GameAISysInit(void);

struct CharItemsView {
  char pad0[0x1cc];
  i16 items[5];
};
struct CharItemsEntry {
  char pad0[0x24];
  CharItemsView *data;
  char pad28[0x48 - 0x28];
};
struct CharItemsSys {
  char pad0[0x20];
  CharItemsEntry *chars;
};
extern "C" const char *PlayerItemType_FindFromIx(i32 ix);

// FUNCTION: LEGOBATMAN 0x004471f0
i16 FindCharItemByName(i32 charidx, const char *name) {
  if (NuStrICmp("NONE", name) == 0) {
    return -1;
  }
  if (charidx < CHARCOUNT && name != NULL) {
    i16 i = 0;
    do {
      const char *temp4 = PlayerItemType_FindFromIx(
          ((CharItemsSys *)apicharsys)->chars[charidx].data->items[i]);
      if (NuStrICmp(name, temp4) == 0) {
        return i;
      }
      i++;
    } while (i < 5);
  }
  return 0;
}

// from saga-pc legogame/gameai.cpp (GlobalCharacterTypeID)
// FUNCTION: LEGOBATMAN 0x004472a0
i32 FUN_004472a0(char *name) {
  for (i32 i = 0; i < apicharsys->count; ++i) {
    if (NuStrICmp(name, apicharsys->chars[i].name) == 0) {
      return i;
    }
  }
  return -1;
}

// from saga-pc legogame/gameai.cpp (GlobalCharacterHGobj)
// FUNCTION: LEGOBATMAN 0x00447330
void *FUN_00447330(i32 id) {
  if (id != -1) {
    i16 model = apicharsys->model_index[id];
    if (model != -1) {
      return apicharsys->models[model].hierarchy;
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00447740
NUVEC *FUN_00447740(char *ctx, char *obj) {
  if (ctx == NULL || obj == NULL)
    return NULL;
  u8 idx = *(u8 *)(obj + 0x138);
  if (idx == 0xff)
    return NULL;
  if ((*(u32 *)(obj + 0x1f4) & 8) == 0) {
    char *e = *(char **)(ctx + 0x224) + idx * 0xa8;
    u8 b = *(u8 *)(obj + 0x149);
    NUVEC v;
    v.x = (f32)((b + 1) / 2) * *(f32 *)(e + 0x5c);
    if (b & 1)
      v.x = -v.x;
    v.y = 0.0f;
    v.z = (f32) * (u8 *)(obj + 0x14a) * -*(f32 *)(e + 0x60);
    NuVecRotateY(&v, &v, *(i32 *)(e + 0x2c));
    NuVecAdd((NUVEC *)(obj + 0xf8), &v, (NUVEC *)(e + 0x20));
    *(u32 *)(obj + 0x1f4) |= 8;
  }
  return (NUVEC *)(obj + 0xf8);
}

extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
extern "C" void EdFileRead(void *buf, i32 len);
void *AISysBufferAlloc(VARIPTR *cursor, VARIPTR *end, u32 size);

// FUNCTION: LEGOBATMAN 0x00447850
void FUN_00447850(char *obj, i32 version) {
  char tag[8];
  VARIPTR cursor;
  i32 i, j, k;
  if (version <= 11 && *(u8 **)(obj + 0x21c) != NULL) {
    for (i = 0; i < **(u8 **)(obj + 0x21c); i++) {
      char *ent = (*(char ***)(*(char **)(obj + 0x21c) + 4))[i];
      for (j = 0; j < *(u16 *)(ent + 0x12); j++) {
        i32 *slot = (i32 *)(*(char **)(ent + 0x80) + j * 0x28);
        for (k = 0; k < 2; k++) {
          slot[k] = 0;
          slot[k + 2] = 0;
        }
      }
    }
  }
  i32 len = EdFileReadChar();
  if (len != 0 && len <= 8) {
    EdFileRead(tag, len);
    if (NuStrICmp(tag, "LEGO") == 0) {
      EdFileReadInt();
      *(void **)(obj + 0x1694) =
          AISysBufferAlloc(&cursor, (VARIPTR *)(obj + 4), 4);
    }
  }
}

struct GameObject_s;
struct nuvec_s;
extern "C++" i32 StartBigJump(GameObject_s *, nuvec_s *, i32, f32, f32, i32,
                              i32);
extern "C++" u32 Techno_GetFlag25(void *t);
extern "C++" void FUN_00426fd0(void *o);
// GLOBAL: LEGOBATMAN 0x00851120
static const f32 g_851120 = 2.0f;
extern f32 g_8510a4;
extern u32 g_ab056c, g_ab0570, g_ab0574;

// FUNCTION: LEGOBATMAN 0x00447990
i32 FUN_00447990(char *ai) {
  if (*(u8 *)(ai + 0x257) == 0 && !(*(u8 *)(*(char **)(ai + 4) + 0x166) & 1) &&
      (*(u32 *)(ai + 0x1fc) & 0x2000) &&
      !(*(u32 *)(*(char **)(ai + 0x54) + 4) & 0x400000) &&
      !Techno_GetFlag25(*(void **)ai)) {
    if (*(u8 *)(*(char **)ai + 0x9db) != 0x2b &&
        *(u32 *)(*(char **)ai + 0x1158) == 0 &&
        *(f32 *)(ai + 0x1d8) > g_851120 && (*(u32 *)(ai + 0x1fc) & 0x2000)) {
      if (!(*(u32 *)(*(char **)(ai + 0x54) + 4) & 0x200000)) {
        StartBigJump(*(GameObject_s **)ai, (nuvec_s *)(ai + 0x1cc), 0, g_8510a4,
                     1.0f, 0, 0);
        return 0;
      }
      *(nuvec_s *)(ai + 0x8c) = *(nuvec_s *)(ai + 0x1cc);
      *(nuvec_s *)(ai + 0x5c) = *(nuvec_s *)(ai + 0x1cc);
      *(nuvec_s *)(ai + 0x68) = *(nuvec_s *)&g_ab056c;
      FUN_00426fd0(*(void **)ai);
      *(f32 *)(ai + 0x1d8) = 0.0f;
    }
  }
  return 0;
}

extern nuvec_s v000;
extern "C++" void SnapCreaturePos(GameObject_s *object, nuvec_s *position,
                                  i32 angle, AIPATHINFO *path_info,
                                  i32 set_on_surface);

// FUNCTION: LEGOBATMAN 0x00447b20
static i32 AIBigJumpToDestination(char *ai, nuvec_s *destination) {
  if (destination != NULL && ai != NULL && *(char **)ai != NULL &&
      *(u8 *)(ai + 0x257) == 0 && *(u8 *)(*(char **)ai + 0x9db) != 0x2b) {
    if (*(u32 *)(*(char **)ai + 0x1158) != 0) {
      SnapCreaturePos(*(GameObject_s **)ai, destination, 0, NULL, 0);
    } else if (!(*(u32 *)(*(char **)(ai + 0x54) + 4) & 0x200000)) {
      StartBigJump(*(GameObject_s **)ai, destination, 0, 0.5f, 1.0f, 0, 0);
    } else {
      *(nuvec_s *)(ai + 0x8c) = *destination;
      *(nuvec_s *)(ai + 0x5c) = *destination;
      *(nuvec_s *)(ai + 0x68) = v000;
      FUN_00426fd0(*(void **)ai);
      *(f32 *)(ai + 0x1d8) = 0.0f;
    }
  }
  return 1;
}

struct Unk447c70Obj {
  char pad0[0x1fc];
  u32 flags; // 0x1fc
  char pad200[0x257 - 0x200];
  u8 dead; // 0x257
  char pad258[0x3ce - 0x258];
  u8 reset_mode; // 0x3ce
  char pad3cf[0x1544 - 0x3cf];
  f32 invulnerable_timer; // 0x1544
  char pad1548[0x1648 - 0x1548];
};

// from saga-pc legogame/gameai.cpp (GameAPIOBJECTFromObjID)
// FUNCTION: LEGOBATMAN 0x00447c70
void *FUN_00447c70(u8 id) {
  if (id < HIGHGAMEOBJECT) {
    Unk447c70Obj *object = &((Unk447c70Obj *)g_unk00ab364c)[id];
    u32 flags = object->flags;
    if ((flags & 1) == 0) {
      return NULL;
    }
    if ((flags & 0x1000) == 0 && object->reset_mode != 3) {
      return NULL;
    }
    if (object->dead != 0 && !(object->invulnerable_timer > 0.0f)) {
      return NULL;
    }
    return object;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00447ce0
void ResetAndInitGameAISys(void) {
  g_unkac74ec = 0;
  Batman_GameAISysInit();
}

struct UnkAIResetView {
  char pad0[0x418];
  u32 f418;
  char pad41c[0x15ca - 0x41c];
  u8 b15ca;
  u8 b15cb;
  char pad15cc[8];
  f32 f15d4;
  u32 f15d8;
};

void FUN_00447020();
void FUN_00447300();
struct GoalSpeedObj;
static f32 GetCharacterGoalSpeed(GoalSpeedObj *object);
void FUN_004474a0();
void FUN_004474d0();
void FUN_00447500();
void FUN_00447530();
void FUN_00447c50();
void FUN_00401884();
void FUN_0040180c();
void FUN_00401ffa();
void FUN_004012b7();
void FUN_00447180();
struct GameObject_s;
struct AISYS_s;
GameObject_s *GetNamedAPIObject(AISYS_s *, char *);
i32 GameAIActionParseSpeed(char *, u8 *);
struct AIACTIONENTRY_s;
struct AICONDITIONENTRY_s;
struct SECURITYDOORTYPE_s;
extern AIACTIONENTRY_s g_unk0093bb98[];
extern AICONDITIONENTRY_s g_unk0093b148[];
extern SECURITYDOORTYPE_s g_unk00937be0[];
extern void *g_unk00ad6948;
extern void *g_unk00ad694c;
extern const f32 g_unk00851af4;
extern f32 g_unk0099e280;
extern u8 g_unk0099e284;
extern u8 g_unk00ad52cc;
extern u8 g_unk00ad52cd;
extern f32 g_unk00ad68d0;
extern f32 g_unk00ad68d4;
extern i32 g_unkac74ec;
void RegisterAIScriptActions(AIACTIONENTRY_s *);
void FUN_006a1940(AICONDITIONENTRY_s *);
void FUN_006a6130(u8 (*v)(char *name));
void FUN_006a6140(void *);
void FUN_006a6150(void *);
void FUN_006a6160(void *);
void FUN_006a6170(void *);
void FUN_006a6180(void *);
void FUN_006a6190(void *);
void FUN_006a61b0(void *);
void FUN_006a61c0(void *);
void FUN_006a61d0(void *);
void FUN_006a61e0(void *);
void FUN_006a61f0(void *);
void FUN_006a6200(void *);
void FUN_006a6230(void *);
void FUN_006a6240(void *);
void FUN_006a6250(void *);
void FUN_006a6260(void *);
void FUN_006a6270(void *);
void FUN_006a6280(void *);
void FUN_006a6290(void *);
void SetUnk00ad695c(i32);
void SetUnk00ad6960(i32);
extern "C" void SetScriptErrorLevel(u32);
void SecurityDoorType_SetTable(SECURITYDOORTYPE_s *);

// FUNCTION: LEGOBATMAN 0x00447d00
void FUN_00447d00() {
  RegisterAIScriptActions(g_unk0093bb98);
  FUN_006a1940(g_unk0093b148);
  FUN_006a6130((u8 (*)(char *))FindStoryCharByName);
  FUN_006a6140((void *)SpecialRouteCharacterTypeID);
  FUN_006a6150((void *)FUN_00446fd0);
  FUN_006a6160((void *)FUN_00447020);
  FUN_006a6170((void *)LevelCharacterGlobalID);
  FUN_006a6180((void *)FUN_004472a0);
  FUN_006a6190((void *)FUN_00447300);
  FUN_006a61b0((void *)FUN_00447330);
  FUN_006a61c0((void *)FUN_0040180c);
  FUN_006a61d0((void *)GetCharacterGoalSpeed);
  FUN_006a6260((void *)FUN_004474a0);
  FUN_006a6270((void *)FUN_004474d0);
  FUN_006a6280((void *)FUN_00447500);
  FUN_006a6290((void *)FUN_00447530);
  FUN_006a6200((void *)FUN_00447850);
  FUN_006a6230((void *)GameAIActionParseSpeed);
  FUN_006a6240((void *)FUN_00447990);
  FUN_006a6250((void *)AIBigJumpToDestination);
  FUN_006a61e0((void *)FUN_00447c50);
  FUN_006a61f0((void *)FUN_00401ffa);
  SetUnk00ad695c((i32)GetNamedAPIObject);
  SetUnk00ad6960((i32)FUN_004012b7);
  if (g_unk00962144 != 0) {
    g_unk00ad6948 = (void *)FUN_00447180;
    g_unk00ad694c = (void *)FindCharItemByName;
  }
  g_unk0099e280 = g_unk00851af4;
  g_unk0099e284 = 1;
  g_unk00ad52cc = 0;
  g_unk00ad68d0 = 0.0f;
  g_unk00ad52cd = 0;
  g_unk00ad68d4 = 0.0f;
  SetScriptErrorLevel(1);
  g_unkac74ec = 0;
  FUN_00401884();
  SecurityDoorType_SetTable(g_unk00937be0);
}

// FUNCTION: LEGOBATMAN 0x00447ec0
void UnkAISet(UnkAIResetView *o, u32 a, u32 b, u8 c) {
  o->f15d4 = 0.0f;
  o->f418 = a;
  o->b15ca = c;
  o->b15cb = 0;
  o->f15d8 = b;
}

// FUNCTION: LEGOBATMAN 0x00447f00
void UnkAIReset(UnkAIResetView *o) {
  o->f15d4 = 1.0f;
  o->f418 = 0;
  o->b15ca = 0;
  o->b15cb = 0;
  o->f15d8 = 0;
}

struct NuListHdrView;
struct NuListLnkView;
void NuListAppend(NuListHdrView *list, NuListLnkView *node);
void NuListRemove(NuListHdrView *list, NuListLnkView *node);

struct Unk447f30Slot {
  NULISTLNK links; // 0x0
  u8 pad8[0xa8 - 0x8];
};
struct Unk447f30View {
  i32 capacity;               // 0x0
  Unk447f30Slot *controllers; // 0x4
  NULISTHDR available;        // 0x8
  NULISTHDR active;           // 0x10
};

// FUNCTION: LEGOBATMAN 0x00447f30
void FUN_00447f30(Unk447f30View *system) {
  i32 index;
  if (system == NULL) {
    return;
  }
  memset(&system->available, 0, sizeof(system->available));
  memset(&system->active, 0, sizeof(system->active));
  memset(system->controllers, 0, (u32)system->capacity * sizeof(Unk447f30Slot));
  for (index = 0; index < system->capacity; ++index) {
    NuListAppend((NuListHdrView *)&system->available,
                 (NuListLnkView *)&system->controllers[index].links);
  }
}

struct Ai447fb0PathSys {
  u8 count;
  u8 pad1[3];
  void **paths; // 0x4
};
struct Ai447fb0Ai {
  u8 pad0[0x21c];
  Ai447fb0PathSys *path_sys; // 0x21c
  u8 pad220[0x16a0 - 0x220];
  nugscn_s *scene; // 0x16a0 (only read through the 0x16a0 offset)
};
struct Ai447fb0System {
  u8 pad0[8];
  NULISTHDR available; // 0x8
  NULISTHDR active;    // 0x10
};
struct Ai447fb0Controller {
  NULISTLNK links;  // 0x0
  void *connection; // 0x8
  union {
    void *target; // 0xc
    nuhspecial_s special;
    i32 fake_animation_id;
  };
  i32 gizmo_output; // 0x18
  u8 pad1c[0xa4 - 0x1c];
  u8 target_type;    // 0xa4
  u8 path_index;     // 0xa5
  u16 direction : 1; // 0xa6
  u16 flags_rest : 15;
};
struct cutsys_s;
struct Unk005cab70Obj;
struct GIZDIG_s;
void *AIPAthFindPathCnx(AISYS_s *sys, struct AIPATH_s *path, char *from,
                        char *to, i32 *dir);
void *CutScene_FindInst(cutsys_s *system, char *name);
char *FUN_005cab70(Unk005cab70Obj *obj, const char *name);
GIZDIG_s *GizDigs_FindDig(WORLDINFO_s *world, char *name);
void *FlowBoxFindByName(void *flow, char *name);
extern "C" i32 NuSpecialExistsFn(nuhspecial_s *sp);
// GLOBAL: LEGOBATMAN 0x0093e144
extern i32 force_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x0095ff24
extern i32 obstacle_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x00961104
extern i32 blowup_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x00962ab0
extern i32 zipup_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x0095fc30
extern i32 g_unk0095fc30;

// FUNCTION: LEGOBATMAN 0x00447fb0
Ai447fb0Controller *FUN_00447fb0(Ai447fb0System *system, Ai447fb0Ai *ai,
                                 void *path, char *from, char *to,
                                 i32 target_type, char *target_name,
                                 i32 fake_animation_id, i32 gizmo_output) {
  nuhspecial_s special;
  Ai447fb0Controller *controller = NULL;
  void *target = NULL;
  void *connection;
  void *gizmo;
  i32 direction;
  u8 index;

  memset(&special, 0, sizeof(special));
  if (system != NULL && from != NULL && to != NULL) {
    connection = AIPAthFindPathCnx((AISYS_s *)ai, (struct AIPATH_s *)path, from,
                                   to, &direction);
    if (connection != NULL) {
      switch (target_type) {
      case 0:
        if (target_name != NULL) {
          NuSpecialFind(*(nugscn_s **)((char *)ai + 0x16a0), &special,
                        target_name, 1);
        }
        break;
      case 1:
        target = CutScene_FindInst((cutsys_s *)g_unk00960894->cutscene_sys,
                                   target_name);
        break;
      case 2:
        target = FUN_005cab70((Unk005cab70Obj *)g_unk00960894, target_name);
        break;
      case 11:
        target = GizDigs_FindDig(g_unk00960894, target_name);
        break;
      case 3:
        target = GizmoFindByName(g_unk00960894->gizmoSys2b0c, -1, target_name);
        break;
      case 4:
        gizmo = GizmoFindByName(g_unk00960894->gizmoSys2b0c,
                                blowup_gizmotype_id, target_name);
        if (gizmo != NULL) {
          target = *(void **)gizmo;
        }
        break;
      case 5:
        if (fake_animation_id < 0 || fake_animation_id >= 1) {
          return NULL;
        }
        break;
      case 6:
        target = FlowBoxFindByName(g_unk00960894->p2b10, target_name);
        break;
      case 7:
        gizmo = GizmoFindByName(g_unk00960894->gizmoSys2b0c, force_gizmotype_id,
                                target_name);
        if (gizmo != NULL) {
          target = *(void **)gizmo;
        }
        break;
      case 8:
        gizmo = GizmoFindByName(g_unk00960894->gizmoSys2b0c,
                                obstacle_gizmotype_id, target_name);
        if (gizmo != NULL) {
          target = *(void **)gizmo;
        }
        break;
      case 9:
        gizmo = GizmoFindByName(g_unk00960894->gizmoSys2b0c, zipup_gizmotype_id,
                                target_name);
        if (gizmo != NULL) {
          target = *(void **)gizmo;
        }
        break;
      case 10:
        gizmo = GizmoFindByName(g_unk00960894->gizmoSys2b0c, g_unk0095fc30,
                                target_name);
        if (gizmo != NULL) {
          target = *(void **)gizmo;
        }
        break;
      }
    }
    if (target != NULL || NuSpecialExistsFn(&special) != 0 ||
        target_type == 5 || target_type == 12) {
      controller = (Ai447fb0Controller *)NuListGetHead(&system->available);
      if (controller != NULL) {
        NuListRemove((NuListHdrView *)&system->available,
                     (NuListLnkView *)controller);
        NuListAppend((NuListHdrView *)&system->active,
                     (NuListLnkView *)controller);
        for (index = 0; index < ai->path_sys->count; ++index) {
          if (ai->path_sys->paths[index] == path) {
            controller->path_index = index;
            break;
          }
        }
        controller->connection = connection;
        controller->direction = direction;
        controller->gizmo_output = gizmo_output;
        if (target != NULL) {
          controller->target = target;
        } else if (NuSpecialExistsFn(&special) != 0) {
          controller->special = special;
        } else {
          controller->fake_animation_id = fake_animation_id;
        }
        controller->target_type = (u8)target_type;
      }
    }
  }
  return controller;
}

// FUNCTION: LEGOBATMAN 0x00448390
void FUN_00448390(char *owner, char *node) {
  if (owner != NULL && node != NULL) {
    NuListRemove((NuListHdrView *)(owner + 0x10), (NuListLnkView *)node);
    memset(node, 0, 0xa8);
    NuListAppend((NuListHdrView *)(owner + 8), (NuListLnkView *)node);
  }
}

struct Unk4483e0Special {
  u8 pad0[0x54];
  void **anims;
  void *p58;
};
struct Unk4483e0Anim {
  u8 pad0[0x5c];
  u16 index;
};
extern "C++" void *NuSpecialGetInstAnim(void *sp);
extern "C" float NuAnimEndFrame_0070b990(void *animation_data);
extern float g_unk009c5b50[];

// FUNCTION: LEGOBATMAN 0x004483e0
void FUN_004483e0(char *o, i32 first, i32 last) {
  if (o == NULL) {
    return;
  }
  i32 n = 1;
  switch (*(u8 *)(o + 0xa4)) {
  case 2:
  case 3:
  case 4:
  case 6:
  case 11:
    return;
  case 7:
  case 8:
  case 9:
  case 10:
    break;
  case 0: {
    Unk4483e0Special **sp = (Unk4483e0Special **)(o + 0xc);
    Unk4483e0Anim *anim = (Unk4483e0Anim *)NuSpecialGetInstAnim(sp);
    if (anim != NULL) {
      void *data = (*sp)->anims[anim->index];
      if (data != NULL) {
        n = (i32)NuAnimEndFrame_0070b990(data);
        if (n > 0x400) {
          n = 0x400;
        }
      }
    }
    break;
  }
  case 1:
    n = (i32) * (float *)((char *)(*(Unk4483e0Special **)(o + 0xc))->p58 + 8);
    if (n > 0x400) {
      n = 0x400;
    }
    break;
  case 5:
    n = (i32)g_unk009c5b50[*(i32 *)(o + 0xc)];
    if (n > 0x400) {
      n = 0x400;
    }
    break;
  }
  if (first == -1) {
    first = n;
  } else if (first == -2) {
    first = n - 1;
  }
  if (last == -1) {
    last = n;
  } else if (last == -2) {
    last = n - 1;
  }
  if (first < 1) {
    first = 1;
  }
  if (last > n) {
    last = n;
  }
  last--;
  for (i32 i = first - 1; i <= last; i++) {
    ((u32 *)(o + 0x24))[i / 32] |= 1 << (i % 32);
  }
}

struct Ai448540Connection {
  u32 traversal_flags[2]; // 0x0
  u8 pad8[0x16 - 8];
  u8 open; // 0x16
  u8 pad17[0x1c - 0x17];
  f32 level; // 0x1c
};
struct Ai448540Controller {
  NULISTLNK links;                // 0x0
  Ai448540Connection *connection; // 0x8
  union {
    void *target; // 0xc
    u8 *target_bytes;
    Unk4483e0Special *special;
    i32 fake_animation_id;
    f32 level;
  };
  u8 pad10[0x18 - 0x10];
  i32 gizmo_output;  // 0x18
  u32 on_flags;      // 0x1c
  u32 off_flags;     // 0x20
  i32 on_frames[32]; // 0x24
  u8 target_type;    // 0xa4
  u8 path_index;     // 0xa5
  u16 flags_word;    // 0xa6
};
struct Ai448540Scene {
  u8 pad0[8];
  f32 duration; // 0x8
};
struct Ai448540Cutscene {
  u8 pad0[0x58];
  Ai448540Scene *scene; // 0x58
  u8 pad5c[0x90 - 0x5c];
  f32 current_frame; // 0x90
};
struct Ai448540Instance {
  u8 pad0[0x4c];
  f32 ltime; // 0x4c
  u8 pad50[0x5c - 0x50];
  u16 index; // 0x5c
};
struct Ai448540Obstacle {
  u8 pad0[0x34];
  i32 *anim_set; // 0x34, state at 0x18
};
struct GIZMOSYS_s;
struct GIZMO_s;
struct Giz004875b0;
i32 GizmoGetOutput(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 output, i32 a);
i32 Giz_Check_004875b0(Giz004875b0 *g);
extern "C++" i32 NuSpecialGetVisibilityFn(nuhspecial_s *special);
extern float g_unk009c5fe0[];

// Updates which path connections the controllers have opened (saga-pc
// AIPathCnxControlSysUpdate).
// STUB: LEGOBATMAN 0x00448540
void FUN_00448540(Ai447fb0System *system) {
  Ai448540Controller *controller;
  i32 end;
  i32 frame;
  Ai448540Instance *animation;
  Ai448540Cutscene *cut;
  i32 active;
  u16 flags;
  if (system == NULL) {
    return;
  }
  controller = (Ai448540Controller *)NuListGetHead(&system->active);
  while (controller != NULL) {
    controller->flags_word &= (u16)~0x20u;
    active = 1;
    switch (controller->target_type) {
    case 0:
      if ((controller->flags_word & 4) != 0 &&
          NuSpecialGetVisibilityFn((nuhspecial_s *)&controller->target) == 0) {
        active = 0;
        break;
      }
      animation = (Ai448540Instance *)NuSpecialGetInstAnim(&controller->target);
      if (animation == NULL) {
        goto frame_one;
      }
      if (controller->special->anims[animation->index] == NULL) {
        goto frame_one;
      }
      end = (i32)NuAnimEndFrame_0070b990(
          controller->special->anims[animation->index]);
      if (end > 1024) {
        end = 1024;
      }
      frame = (i32)animation->ltime;
      if (frame < 1) {
      frame_one:
        frame = 1;
      } else if (frame > end) {
        frame = end;
      }
      --frame;
      active = controller->on_frames[frame / 32] & (1 << (frame % 32));
      break;
    case 1:
      cut = (Ai448540Cutscene *)controller->target;
      end = (i32)cut->scene->duration;
      if (end > 1024) {
        end = 1024;
      }
      frame = (i32)cut->current_frame;
      if (frame < 1) {
        frame = 1;
      } else if (frame > end) {
        frame = end;
      }
      --frame;
      active = controller->on_frames[frame / 32] & (1 << (frame % 32));
      break;
    case 2:
      if (controller->target_bytes[0x71] != 2) {
        active = 0;
      }
      break;
    case 3:
      if (GizmoGetOutput((GIZMOSYS_s *)g_unk00960894->gizmoSys2b0c,
                         (GIZMO_s *)controller->target,
                         controller->gizmo_output, 1) == 0) {
        active = 0;
      }
      break;
    case 4:
      if ((controller->target_bytes[0xa8] & 8) != 0) {
        if ((*(u32 *)(controller->target_bytes + 0xa0) & 0x20000000) != 0) {
          active = 0;
        }
      } else if ((controller->target_bytes[0xa0] & 1) != 0) {
        active = 0;
      }
      break;
    case 5:
      end = (i32)g_unk009c5b50[controller->fake_animation_id];
      if (end > 1024) {
        end = 1024;
      }
      frame = (i32)g_unk009c5fe0[controller->fake_animation_id];
      if (frame < 1) {
        frame = 1;
      } else if (frame > end) {
        frame = end;
      }
      --frame;
      active = controller->on_frames[frame / 32] & (1 << (frame % 32));
      break;
    case 6:
      if ((controller->target_bytes[0xa] & 2) == 0) {
        active = 0;
      }
      break;
    case 7:
      if (Giz_Check_004875b0((Giz004875b0 *)controller->target) == 0) {
        active = 0;
      }
      break;
    case 8:
      if (((Ai448540Obstacle *)controller->target)->anim_set[6] != 2) {
        active = 0;
      }
      break;
    case 9: {
      u16 zipup_flags = *(u16 *)(controller->target_bytes + 0xe8);
      if ((zipup_flags & 0x40) == 0 || (zipup_flags & 0x80) == 0) {
        active = 0;
      }
      break;
    }
    case 10: {
      u16 state = *(u16 *)(controller->target_bytes + 0x1e);
      if ((state & 1) == 0 || (state & 2) == 0) {
        active = 0;
      }
      break;
    }
    case 11:
      if (*(u16 *)(controller->target_bytes + 0x70) != 1) {
        active = 0;
      }
      break;
    case 12:
      if (controller->level <= controller->connection->level) {
        active = 0;
      }
      break;
    }
    if (active != 0) {
      controller->flags_word |= 0x20;
      controller->connection->open = (u8)((controller->flags_word >> 3) & 1);
      controller->connection->traversal_flags[controller->flags_word & 1] &=
          ~controller->off_flags;
      controller->connection->traversal_flags[controller->flags_word & 1] |=
          controller->on_flags;
      flags = controller->flags_word;
      if ((flags & 2) != 0) {
        controller->connection->traversal_flags[(u8)~flags & 1] &=
            ~controller->off_flags;
        controller->connection
            ->traversal_flags[(u8)~controller->flags_word & 1] |=
            controller->on_flags;
      }
    } else {
      controller->connection->open = (u8)((controller->flags_word >> 4) & 1);
      controller->connection->traversal_flags[controller->flags_word & 1] &=
          ~controller->on_flags;
      controller->connection->traversal_flags[controller->flags_word & 1] |=
          controller->off_flags;
      flags = controller->flags_word;
      if ((flags & 2) != 0) {
        controller->connection->traversal_flags[(u8)~flags & 1] &=
            ~controller->on_flags;
        controller->connection
            ->traversal_flags[(u8)~controller->flags_word & 1] |=
            controller->off_flags;
      }
    }
    controller = (Ai448540Controller *)NuListGetNext(&system->active,
                                                     &controller->links);
  }
}

// FUNCTION: LEGOBATMAN 0x004489b0
i32 Unk_IsPlayerSlotTarget(UnkPlayerSlotView *obj, UnkTargetView *target) {
  if (obj == NULL) {
    return 0;
  }
  if ((obj->flags1416 & 1) == 0) {
    return 1;
  }
  if (target != NULL && target->b24c == 0xff) {
    return 1;
  }
  if (obj->player_index == 0xff) {
    return 0;
  }
  return (void *)Player[obj->player_index] == (void *)target;
}

struct Unk448a10Obj;
struct Unk448a10Api {
  Unk448a10Obj *owner; // 0x0
};
struct Unk448a10Obj {
  char pad0[0x80];
  nuvec_s collision_position; // 0x80
  char pad8c[0x1fc - 0x8c];
  u32 flags_1fc; // 0x1fc
  char pad200[0x374 - 0x200];
  Unk448a10Api *opponent; // 0x374
  char pad378[0x1414 - 0x378];
  u8 pad1414[2];
  u8 flags_1416; // 0x1416 bit 0 = use one-at-once
  char pad1417[0x15c8 - 0x1417];
  u8 slot;
  char pad15c9[0x1648 - 0x15c9];
};
struct Unk448a10Inner {
  char pad0[0x24c];
  i8 group;
};
struct Unk448a10Owner {
  char pad0[0x374];
  Unk448a10Inner *inner;
};
struct Unk448a10Ent {
  Unk448a10Obj *obj;
  f32 distance;
};
struct Unk448a10Row {
  Unk448a10Ent ents[17];
};
extern Unk448a10Row g_unk009c5b68[9];
extern i32 g_unk0093af7c;
extern f32 g_unk0093af80;
extern f32 g_unk0093af84;

// FUNCTION: LEGOBATMAN 0x00448a10
f32 FUN_00448a10(Unk448a10Owner *owner) {
  i32 n = 0;
  i32 row = 0;
  i32 group = owner->inner->group;
  if ((u32)group <= 8) {
    i32 j = 0;
    Unk448a10Obj *o = g_unk009c5b68[group].ents[0].obj;
    while (o != 0 && j < 17) {
      if ((void *)o == (void *)owner) {
        return (f32)row * g_unk0093af80 + g_unk0093af84;
      }
      if (o->slot == 0xff) {
        n++;
      }
      if (n >= g_unk0093af7c) {
        row++;
        n = 0;
      }
      j++;
      o = g_unk009c5b68[group].ents[j].obj;
    }
    return g_unk0093af84;
  }
  return 0.75f;
}

// from saga-pc legogame/gameai.cpp
// FUNCTION: LEGOBATMAN 0x00448af0
void oneAtOnce_SetNumAttackers(i32 attackers) {
  if (attackers < 0) {
    attackers = 0;
  }
  if (attackers > 4) {
    attackers = 4;
  }
  AtOnce_maxAttackers = attackers;
}

static i32 AtOnce_attackersPerRow = 32;

// from saga-pc legogame/gameai.cpp
// FUNCTION: LEGOBATMAN 0x00448b20
void oneAtOnce_SetAttackersPerRow(i32 attackers) {
  if (attackers < 0) {
    attackers = 0;
  }
  AtOnce_attackersPerRow = attackers;
}

// TCS layout, from saga-pc nu2api/nucore/nulist.h
typedef struct ai_control_slot_s { // size 0xa8
  NULISTLNK links;                 // 0x00
  u8 unknown_08[0xa0];             // 0x08
} AI_CONTROL_SLOT;

// TCS layout, from saga-pc legoapi/ai/core/gameai.h
typedef struct ai_control_system_s { // size 0x18
  i32 capacity;                      // 0x00
  AI_CONTROL_SLOT *controllers;      // 0x04
  NULISTHDR available;               // 0x08
  NULISTHDR active;                  // 0x10
} AI_CONTROL_SYSTEM;

void *AISysBufferAlloc(VARIPTR *cursor, VARIPTR *end, u32 size);

void AIPathCnxControlSysReset(AI_CONTROL_SYSTEM *);

extern f32 g_unk0093af80;

// FUNCTION: LEGOBATMAN 0x00448b40
void UnkSetClampedF32(f32 x) {
  if (x < 0.0f) {
    x = 0.0f;
  }
  g_unk0093af80 = x;
}

extern f32 g_unk0093af84;

// FUNCTION: LEGOBATMAN 0x00448b80
void UnkSetClampedF32B(f32 x) {
  if (x < 0.0f) {
    x = 0.0f;
  }
  g_unk0093af84 = x;
}

struct Unk449f70Inner {
  char pad0[0x13c];
  u8 f13c;
  char pad13d[0x1d8 - 0x13d];
  u16 f1d8;
};

struct Unk449f70Mid {
  char pad0[0x24];
  Unk449f70Inner *inner;
};

struct Unk449f70Obj {
  char pad0[0x54];
  Unk449f70Mid *mid;
  char pad58[0x1f8 - 0x58];
  u32 f1f8;
  u8 f1fc;
  char pad1fd[0x3c8 - 0x1fd];
  u8 f3c8;
  char pad3c9[0x1648 - 0x3c9];
};

extern i32 HIGHGAMEOBJECT;
extern Unk449f70Obj *g_unk00ab364c;

// FUNCTION: LEGOBATMAN 0x00449f70
i32 FUN_00449f70() {
  i32 sum = 0;
  Unk449f70Obj *o = g_unk00ab364c;
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
    if ((o->f1fc & 1) && (o->f1f8 & 0x400) && o->f3c8 != 0xff &&
        (o->mid->inner->f13c & 0x40) == 0) {
      sum += o->mid->inner->f1d8;
    }
  }
  return sum;
}

// from saga-pc legogame/gameai.cpp
// FUNCTION: LEGOBATMAN 0x0044c4d0
void *AIPathCnxControlSysCreate(VARIPTR *buffer, VARIPTR *end, i32 count) {
  AI_CONTROL_SYSTEM *system =
      (AI_CONTROL_SYSTEM *)AISysBufferAlloc(buffer, end, sizeof(*system));
  if (system != NULL) {
    memset(system, 0, sizeof(*system));
    system->controllers = (AI_CONTROL_SLOT *)AISysBufferAlloc(
        buffer, end, (u32)count * sizeof(AI_CONTROL_SLOT));
    if (system->controllers != NULL) {
      system->capacity = count;
      AIPathCnxControlSysReset(system);
    }
  }
  return system;
}

// FUNCTION: LEGOBATMAN 0x0044c550
void Unk_0044c550(void) {}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0044c560
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00443ba0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00443c60
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00443c80
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x0044c580
static f32 NuFdiv(f32 a, f32 b);

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
f32 NuVecDot(nuvec_s *a, nuvec_s *b);
f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
f32 NuVecXZDist(nuvec_s *a, nuvec_s *b, nuvec_s *d);
i32 NuAngSub(i32 a, i32 b);

// 0x44-byte AI locators (AISYS_s +0x234).
struct AILocator44_s {
  u8 pad0[0x10];
  nuvec_s pos; // 0x10
  u8 pad1c[0x44 - 0x1c];
};

// FUNCTION: LEGOBATMAN 0x00447370
i32 GameAIActionParseSpeed(char *str, u8 *out) {
  if (!NuStrICmp(str, "RUN")) {
    *out = 0;
    return 1;
  }
  if (!NuStrICmp(str, "WALK")) {
    *out = 1;
    return 1;
  }
  if (!NuStrICmp(str, "TIPTOE")) {
    *out = 2;
    return 1;
  }
  return 0;
}

struct GoalSpeedGameChar {
  u8 pad0[0xa8];
  f32 tiptoe_speed; // 0xa8
  f32 walk_speed;   // 0xac
  f32 run_speed;    // 0xb0
};
struct GoalSpeedCharData {
  u8 pad0[0x24];
  GoalSpeedGameChar *game_character; // 0x24
};
struct GoalSpeedAI {
  u8 pad0[0x13f];
  u8 goal_speed_mode; // 0x13f
};
struct GoalSpeedObj {
  u8 pad0[4];
  GoalSpeedAI *ai; // 0x4
  u8 pad8[0x54 - 8];
  GoalSpeedCharData *character_data; // 0x54
};

// FUNCTION: LEGOBATMAN 0x00447400
static f32 GetCharacterGoalSpeed(GoalSpeedObj *object) {
  if (object == NULL || object->ai == NULL) {
    return 0.0f;
  }
  switch (object->ai->goal_speed_mode) {
  case 0:
    return object->character_data->game_character->run_speed * FRAMETIME;
  case 1:
    return object->character_data->game_character->walk_speed * FRAMETIME;
  case 2:
    return object->character_data->game_character->tiptoe_speed * FRAMETIME;
  default:
    return 0.0f;
  }
}

struct GetNamedAICreature_s {
  char name[0xa8];
};

struct GetNamedAISys_s {
  u8 pad0[0x224];
  GetNamedAICreature_s *creatures; // 0x224
};

// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];

int sprintf(char *buf, const char *fmt, ...);

static __forceinline GameObject_s *
FindNamedCreatureObject(GetNamedAISys_s *system, char *name) {
  if (system != NULL) {
    for (i32 index = 0; index < HIGHGAMEOBJECT; ++index) {
      if ((Obj[index].flags1fc & 1) == 0)
        continue;

      if ((Obj[index].flags1f8 & 0x400) != 0 && Obj[index].b3c8 != 0xff) {
        GetNamedAICreature_s *creature = &system->creatures[Obj[index].b3c8];
        if (creature != NULL && NuStrICmp(creature->name, name) == 0)
          return &Obj[index];
      }
      if (NuStrICmp(Obj[index].p54->file, name) == 0)
        return &Obj[index];
    }
  }
  return NULL;
}

static __forceinline GameObject_s *FindNamedPlayerObject(char *name) {
  if (NuStrICmp(name, "player") == 0)
    return player;
  if (NuStrICmp(name, "player_2") == 0)
    return player == Player[0] ? Player[1] : Player[0];
  for (i32 index = 0; index < 8; ++index) {
    if (Player[index] == NULL)
      continue;
    char player_name[64];
    sprintf(player_name, "Player%d", index);
    if (NuStrICmp(player_name, name) == 0)
      return Player[index];
  }
  return NULL;
}

// from saga gameapi/ai/aisys/aisys.cpp
// FUNCTION: LEGOBATMAN 0x00447560
GameObject_s *GetNamedAPIObject(AISYS_s *sys, char *name) {
  GameObject_s *obj = FindNamedCreatureObject((GetNamedAISys_s *)sys, name);
  if (obj != NULL)
    return obj;
  obj = FindNamedPlayerObject(name);
  if (obj != NULL)
    return obj;
  return NULL;
}

struct LevelScriptView {
  u8 pad0[8];
  char *name; // 0x8
};
struct LEVELSCRIPTPROCESS_s {
  char name[0x10];         // 0x00
  u8 processor[4];         // 0x10, AISCRIPTPROCESS
  LevelScriptView *script; // 0x14
  u8 pad18[0xb4 - 0x18];
  char *trigger_area; // 0xb4
  char *locator;      // 0xb8
  char *locator_set;  // 0xbc
  u8 padc0[0xdc - 0xc0];
};

void AISysSetLevelPath(AISYS_s *sys, void *path);
AISCRIPT *AIScriptFind(AISYS_s *sys, char *name, i32 can_use_default, i32 a,
                       i32 b);
void AIScriptProcessorInit(AISYS_s *sys, void *ai, void *process, void *a,
                           char *name, void *c, i32 d, void *script,
                           void *state);
void LevelScriptReStoreProgress(WORLDINFO_s *world,
                                LEVELSCRIPTPROCESS_s *process);
void AISysResetPathCnxs(AISYS_s *sys);
void AIPathCnxControlSysReset(void *sys);
void AIPathCnxHelperSysReset(WORLDINFO_s *world, void *sys);
void InitAICreatures(AISYS_s *sys);
void ResetAICreatures(AISYS_s *sys);
void GizmoSysUnk005bd480(GIZMOSYS_s *gizmo_sys, void *p, WORLDINFO_s *world);

// GLOBAL: LEGOBATMAN 0x0093b104
extern i32 g_unk0093b104;
// GLOBAL: LEGOBATMAN 0x0093b108
extern i32 g_unk0093b108;

// AIProcessor gizmo callbacks (RegisterGizmo 0x449e50, prefix "ai_"): one
// gizmo per level script processor.

typedef struct AIPROCESSORGIZMO_s {
  u8 pad0[0x60];
  u32 b0 : 1;
  u32 disabled : 1; // 0x60 bit 1
} AIPROCESSORGIZMO;

// GLOBAL: LEGOBATMAN 0x0093b0a8
extern char AIProcessor_OutputName[];

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

f32 NuVecDistSqr(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x00448bc0
void oneAtOnce_MaintainArray(void) {
  Unk448a10Obj *previous_attackers[8][4];
  i32 attacker_count[8] = {0, 0, 0, 0};
  i32 previous_count[8] = {0, 0, 0, 0};
  Unk448a10Obj *object;
  i32 index;
  i32 player_index;
  i32 slot;
  i32 previous;
  i32 sort_slot;
  u8 old_player;
  f32 distance;

  for (index = 0; index < HIGHGAMEOBJECT; ++index) {
    object = &((Unk448a10Obj *)g_unk00ab364c)[index];
    if (object == NULL || (object->flags_1fc & 1) == 0 ||
        (object->flags_1fc & 0x1000) == 0 || object->opponent == NULL ||
        (object->flags_1416 & 1) == 0) {
      continue;
    }
    old_player = object->slot;
    if (old_player != 0xff) {
      previous_attackers[old_player][previous_count[old_player]++] = object;
    }
    object->slot = 0xff;
    for (player_index = 0; player_index < 8; ++player_index) {
      if (Player[player_index] != NULL &&
          object->opponent->owner == (Unk448a10Obj *)Player[player_index]) {
        slot = attacker_count[player_index];
        g_unk009c5b68[player_index].ents[slot].obj = object;
        g_unk009c5b68[player_index].ents[slot].distance = NuVecDistSqr(
            &((Unk448a10Obj *)Player[player_index])->collision_position,
            &object->collision_position, NULL);
        ++attacker_count[player_index];
        break;
      }
    }
  }
  for (player_index = 0; player_index < 8; ++player_index) {
    g_unk009c5b68[player_index].ents[attacker_count[player_index]].obj = NULL;
    g_unk009c5b68[player_index].ents[attacker_count[player_index]].distance =
        g_unk00851344;
  }
  for (player_index = 0; player_index < 8; ++player_index) {
    if (Player[player_index] == NULL) {
      continue;
    }
    for (slot = 0; g_unk009c5b68[player_index].ents[slot].obj != NULL; ++slot) {
      for (previous = 0; previous < 4; ++previous) {
        if (previous_attackers[player_index][previous] ==
            g_unk009c5b68[player_index].ents[slot].obj) {
          g_unk009c5b68[player_index].ents[slot].distance =
              (f32)((f64)g_unk009c5b68[player_index].ents[slot].distance *
                    0.75);
        }
      }
      for (sort_slot = 0; sort_slot < attacker_count[player_index] - slot;
           ++sort_slot) {
        if (g_unk009c5b68[player_index].ents[sort_slot].distance >
            g_unk009c5b68[player_index].ents[sort_slot + 1].distance) {
          distance = g_unk009c5b68[player_index].ents[sort_slot].distance;
          object = g_unk009c5b68[player_index].ents[sort_slot].obj;
          g_unk009c5b68[player_index].ents[sort_slot].obj =
              g_unk009c5b68[player_index].ents[sort_slot + 1].obj;
          g_unk009c5b68[player_index].ents[sort_slot].distance =
              g_unk009c5b68[player_index].ents[sort_slot + 1].distance;
          g_unk009c5b68[player_index].ents[sort_slot + 1].obj = object;
          g_unk009c5b68[player_index].ents[sort_slot + 1].distance = distance;
        }
      }
    }
    for (slot = 0; slot < AtOnce_maxAttackers &&
                   g_unk009c5b68[player_index].ents[slot].obj != NULL;
         ++slot) {
      g_unk009c5b68[player_index].ents[slot].obj->slot = (u8)player_index;
    }
  }
}

// ---- AddDynamicCreature (0x448f80): local views, offsets from the disassembly
// ----
struct DynPathInfo {
  void *path;       // 0x00
  void *connection; // 0x04
  u8 direction;     // 0x08
  u8 pad9[0x1c - 9];
};
struct DynRow {
  DynPathInfo path_info; // 0x00
  NUVEC position;        // 0x1c
  i32 rotation;          // 0x28
  void *next_connection; // 0x2c
  u8 pad30;              // 0x30
  u8 is_alive;           // 0x31
  u8 pad32[2];
  u32 flags; // 0x34
};
struct DynGroup {
  u8 pad0[8];
  u8 count_across; // 0x08
  u8 pad9[0x4c - 9];
  u32 member_is_alive; // 0x4c
  u8 pad50[4];
  DynRow rows[1]; // 0x54, stride 0x38
};
struct DynSplinePos {
  void *spline; // 0x00
  u8 pad4[2];
  i8 looping; // 0x06
  u8 pad7[0x1c - 7];
  f32 along;    // 0x1c
  NUVEC offset; // 0x20
  u8 pad2c[0x4c - 0x2c];
};
struct DynCharGame {
  u8 pad0[0xf8];
  f32 view_distance;   // 0xf8
  f32 hear_distance;   // 0xfc
  f32 max_view_height; // 0x100
  f32 min_view_height; // 0x104
};
struct DynCharData {
  u8 pad0[4];
  u32 model_flags; // 0x04
  u8 pad8[0x24 - 8];
  DynCharGame *game_character; // 0x24
  u8 pad28[0x48 - 0x28];
};
struct DynCharSys {
  u8 pad0[0x1c];
  i16 *playermodelids;    // 0x1c
  DynCharData *char_data; // 0x20
};
struct DynSock {
  u8 pad0[0x32];
  u8 valid; // 0x32
  u8 pad33[0x184 - 0x33];
};
struct DynSockSys {
  DynSock *socks;
};
struct DynW130 {
  u8 pad0[0x7c];
  u32 flags7c; // 0x7c
};
struct DynWorld {
  u8 pad0[0x130];
  DynW130 *p130; // 0x130
  u8 pad134[0x140 - 0x134];
  struct nugscn_s *current_gscn; // 0x140
  u8 pad144[0x29cc - 0x144];
  DynSockSys *sock_sys; // 0x29cc
  u8 pad29d0[0x2af4 - 0x29d0];
  void *rtl_set; // 0x2af4
  u8 pad2af8[0x2bf8 - 0x2af8];
  void *ai_sys; // 0x2bf8
};
struct DynP54Game {
  u8 pad0[0x226];
  u8 hitpoints;        // 0x226
  u8 shield_hitpoints; // 0x227
};
struct DynP54 {
  u8 pad0[0x24];
  DynP54Game *game_character; // 0x24
};
struct DynCreature {
  u8 pad0[0x54];
  DynP54 *p54;               // 0x54
  u16 facing_angle;          // 0x58
  u16 movement_facing_angle; // 0x5a
  NUVEC position;            // 0x5c
  NUVEC velocity;            // 0x68
  u8 pad74[0xc];
  NUVEC collision_position; // 0x80
  NUVEC start_position;     // 0x8c
  NUVEC initial_position;   // 0x98
  u8 pada4[0x110];
  NUVEC ai_update_position; // 0x1b4
  u8 pad1c0[0x38];
  u32 flags_1f8; // 0x1f8
  u32 flags_1fc; // 0x1fc
  u8 pad200[0x18];
  f32 previous_floor_height; // 0x218
  u8 pad21c[0x14];
  f32 view_distance;   // 0x230
  f32 hear_distance;   // 0x234
  f32 max_view_height; // 0x238
  f32 min_view_height; // 0x23c
  u8 pad240[0x4];
  u16 pitch_angle;    // 0x244
  u16 movement_angle; // 0x246
  u8 pad248[0x5];
  i8 ground_flags; // 0x24d
  u8 pad24e[0x6];
  u8 model_draw_result; // 0x254
  u8 effect_flags;      // 0x255
  u8 pad256[0x1];
  u8 dead;               // 0x257
  u8 origin_joint_ready; // 0x258
  u8 pad259[0x17];
  u64 awareness; // 0x270
  u8 pad278[0x18];
  u8 ai_packet; // 0x290
  u8 pad291[0xb3];
  u8 creature_set; // 0x344
  u8 pad345[0x1f];
  void *nearest_opponent; // 0x364
  u8 pad368[0x4];
  void *pending_nearest_opponent; // 0x36c
  f32 pending_nearest_metric;     // 0x370
  void *opponent;                 // 0x374
  u8 pad378[0x4];
  void *pending_opponent;      // 0x37c
  f32 pending_opponent_metric; // 0x380
  u8 pad384[0x30];
  i16 inside_path_node; // 0x3b4
  u8 pad3b6[0x16];
  u8 current_route; // 0x3cc
  u8 next_route;    // 0x3cd
  u8 pad3ce[0x6];
  DynGroup *group;       // 0x3d4
  u8 group_member_index; // 0x3d8
  u8 group_column;       // 0x3d9
  u8 group_row;          // 0x3da
  u8 pad3db[0xd];
  DynPathInfo path_info; // 0x3e8
  u8 pad404[0x1c];
  f32 antinode_timer; // 0x420
  u8 pad424[0x5c];
  u32 ai_flags; // 0x480
  u8 pad484[0xac];
  u8 lighting_packet; // 0x530
  u8 pad531[0x33f];
  u8 sock_position; // 0x870
  i8 sock_index;    // 0x871
  i16 sock_segment; // 0x872
  u8 pad874[0x167];
  u8 character_context; // 0x9db
  u8 pad9dc[0x18];
  u8 sock_angles; // 0x9f4
  u8 pad9f5[0x737];
  u8 *pad112c; // 0x112c
  u8 pad1130[0x168];
  i32 dynamic_light_id; // 0x1298
  u8 pad129c[0x85];
  u8 shield_hitpoints;     // 0x1321
  u8 vehicle_secondary_hp; // 0x1322
  u8 pad1323[0x59];
  DynSplinePos spline_pos; // 0x137c
  u64 seen_opponents;      // 0x13c8
  u8 pad13d0[0x8];
  void *alert_target; // 0x13d8
  f32 alert_timer;    // 0x13dc
  u8 pad13e0[0x4];
  f32 timer_ecc; // 0x13e4
  u8 pad13e8[0x24];
  u32 portal_flags; // 0x140c
  u32 flags_ef0;    // 0x1410
  u8 pad1414[0x50];
  NUVEC facing_direction; // 0x1464
  u8 pad1470[0xbc];
  f32 collision_scale; // 0x152c
  u8 pad1530[0x50];
  u32 flags_1044; // 0x1580
  u8 pad1584[0x3d];
  u8 use_model_origin; // 0x15c1
  u8 pad15c2[0x4];
  u8 max_hitpoints; // 0x15c6
  u8 current_hp;    // 0x15c7
  u8 pad15c8[0x40];
  NUVEC last_safe_position; // 0x1608
};

// GLOBAL: LEGOBATMAN 0x009364a4
extern i16 id_DRAGBOMBGROUND;
// GLOBAL: LEGOBATMAN 0x009364a8
extern i16 id_DRAGBOMBAIR;
// GLOBAL: LEGOBATMAN 0x009364ac
extern i16 id_DRAGBOMBWATER;
// GLOBAL: LEGOBATMAN 0x00ab3790
extern nuvec_s plr_lastpos;
// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;
// GLOBAL: LEGOBATMAN 0x00963654
extern i32 Door_NextSock;
extern "C++" i32 Arcade_GetMode(u32 *flags);
// GLOBAL: LEGOBATMAN 0x009cac1c
extern i32 g_unk009cac1c;
// GLOBAL: LEGOBATMAN 0x009364b0
extern i16 id_DRAGBOMBLAND;
// GLOBAL: LEGOBATMAN 0x009364b4
extern i16 id_DRAGBOMBSPACE;
// GLOBAL: LEGOBATMAN 0x009693f0
extern i32 g_unk009693f0;
// GLOBAL: LEGOBATMAN 0x009c5a58
extern i32 g_unk009c5a58;
// GLOBAL: LEGOBATMAN 0x009c5b57
extern u8 g_unk009c5b57[17];

extern "C++" GameObject_s *FUN_0042d1c0(u32 idx, void *arg);
extern "C++" void FUN_00427150(struct Unk432c60Obj *obj);
extern "C++" void FUN_005f52c0(GameObject_s *obj, i32 current);
extern "C++" void InitSurfaceInfo(GameObject_s *obj);
extern "C++" i32 SetObjOnSurface(struct Unk5f8e80View *o, i32 mode);
extern "C++" void FUN_004b8eb0(GameObject_s *obj);
extern "C++" void FUN_004d9290(struct Unk4d9290 *o);
extern "C++" int RtlDynamicAllocUnk(void);
extern "C++" i32 rtlDynamicSetType(i32 id, i32 type);
extern "C++" i32 rtlDynamicEnable(i32 id, i32 enabled);
extern "C++" void AISysCharacterSetPath(struct AIPACKET *packet,
                                        struct AIPATH *path);
extern "C++" void AISysGetCharacterPathPos(struct AISYS *system,
                                           struct APIOBJECT *object,
                                           struct AIPACKET *packet, i32 checks,
                                           i32 ground);
extern "C++" void FUN_0063e260(void *c, void *b, void *a);
extern "C++" void NuVecSinCosScale(f32 *out, f32 scale, i32 angle);
extern "C++" void ResetRumble(struct RUMBLE_PACKET_RESOURCE *packet);
extern "C++" void ComplexSockPosition(struct SOCKSYS *sock_sys, NUVEC *position,
                                      i32 prior_sock, i32 prior_segment,
                                      struct SOCKPOSITION *result);
extern "C++" void ComplexSockAngles(struct SOCKROT *angles);
extern "C++" void AISysCharacterSetPathCnx(struct AIPACKET *packet,
                                           NUVEC *position,
                                           struct AIPATHCNX *connection,
                                           i32 direction);
extern "C++" void InitSplinePosition(struct SPLINEPOS_s *position,
                                     struct nugspline_s *spline, f32 distance,
                                     i32 looping);
extern "C++" void PointAlongSpline(struct nugspline_s *spline, f32 along,
                                   NUVEC *position, u16 *angle, u16 *pitch,
                                   i32 looping);
extern "C" void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);
extern "C" void _AIScriptProcessorInit(void *, void *, void *, int, int, int,
                                       int, void *, void *);
extern "C++" void GetTopBot(GameObject_s *object);
extern "C++" void GameObjectDimensions(GameObject_s *object);
extern "C++" void GameObjectOrigin(GameObject_s *object);
extern "C++" void PortalGameObject(GameObject_s *object, i32 enabled,
                                   i32 update_room, i16 room,
                                   struct nugscn_s *scene);
extern "C++" void AddToAIGroup(struct AIGROUP *group, struct APIOBJECT *object);
extern "C++" struct PLAYERITEM_s *
PlayerItems_AddItem(GameObject_s *obj, struct PLAYERITEMTYPE_s *type,
                    struct GIZMOBLOWUP_s *blowup, i32 held, i32 current,
                    i32 def, f32 f);

// FUNCTION: LEGOBATMAN 0x00448f80
GameObject_s *FUN_00448f80(i32 model, NUVEC *position, i32 angle,
                           char *script_name, DynPathInfo *path_info,
                           DynGroup *group, i32 set_on_surface,
                           struct nugspline_s *spline, NUVEC *spline_offset,
                           i32 spline_mode, i32 creature_set,
                           struct PLAYERITEMTYPE_s *item) {
  GameObject_s *obj;
  DynCreature *object;
  NUVEC point;
  NUVEC offset;
  u16 yaw;
  i32 pitch;
  DynRow *row;
  u32 column;
  if (position == NULL && spline == NULL) {
    return NULL;
  }
  if (g_unk009cac1c != 0 &&
      (model != id_DRAGBOMBGROUND || model != id_DRAGBOMBAIR ||
       model != id_DRAGBOMBWATER || model != id_DRAGBOMBLAND ||
       model != id_DRAGBOMBSPACE)) {
    return NULL;
  }
  if (Arcade_GetMode(NULL) == 0 || (u32)model > 0x147 ||
      ((DynCharSys *)apicharsys)->playermodelids[model] == -1) {
    return NULL;
  }
  obj = FUN_0042d1c0(model, NULL);
  object = (DynCreature *)obj;
  if (object != NULL) {
    object->flags_1f8 |= 0x400;
    if (((DynWorld *)g_unk00960894)->p130 != NULL &&
        (((DynWorld *)g_unk00960894)->p130->flags7c & 0x8000) != 0) {
      if ((((DynCharSys *)apicharsys)->char_data[model].model_flags & 0x200) !=
          0) {
        object->flags_1f8 |= 4;
      } else if ((((DynCharSys *)apicharsys)->char_data[model].model_flags &
                  4) == 0) {
        object->flags_1f8 |= 1;
      }
    } else {
      if ((((DynCharSys *)apicharsys)->char_data[model].model_flags & 0x200) !=
          0) {
        object->flags_1f8 |= 4;
      } else if ((((DynCharSys *)apicharsys)->char_data[model].model_flags &
                  4) != 0) {
        object->flags_1f8 |= 1;
      }
    }
    object->flags_1044 |= 1;
    if ((((DynCharSys *)apicharsys)->char_data[model].model_flags & 0x1000) !=
        0) {
      object->flags_1044 |= 4;
    }
    object->view_distance = ((DynCharSys *)apicharsys)
                                ->char_data[model]
                                .game_character->view_distance;
    object->hear_distance = ((DynCharSys *)apicharsys)
                                ->char_data[model]
                                .game_character->hear_distance;
    object->max_view_height = ((DynCharSys *)apicharsys)
                                  ->char_data[model]
                                  .game_character->max_view_height;
    object->min_view_height = ((DynCharSys *)apicharsys)
                                  ->char_data[model]
                                  .game_character->min_view_height;
    object->ai_flags &= ~0x5000;
    object->portal_flags &= ~0x801f;
    object->nearest_opponent = NULL;
    object->antinode_timer = 0.0f;
    object->pending_nearest_opponent = NULL;
    object->pending_nearest_metric = 1000000000.0f;
    object->opponent = NULL;
    object->pending_opponent = NULL;
    object->pending_opponent_metric = 1000000000.0f;
    object->awareness = 0;
    object->seen_opponents = 0;
    object->alert_timer = 0.0f;
    object->timer_ecc = 0.0f;
    object->alert_target = NULL;
    FUN_00427150((struct Unk432c60Obj *)obj);
    if (item != NULL) {
      if (item != (struct PLAYERITEMTYPE_s *)-1) {
        PlayerItems_AddItem(obj, item, NULL, 1, 1, 1,
                            *(f32 *)((char *)item + 0x40));
      }
    } else {
      FUN_005f52c0(obj, 1);
    }
    if (spline != NULL) {
      InitSplinePosition((struct SPLINEPOS_s *)&object->spline_pos, spline,
                         0.0f, spline_mode);
      PointAlongSpline((struct nugspline_s *)object->spline_pos.spline,
                       object->spline_pos.along, &point, &yaw, (u16 *)&pitch,
                       object->spline_pos.looping);
      object->movement_angle = object->facing_angle =
          object->movement_facing_angle = yaw;
      object->pitch_angle = (u16)-pitch;
      if (spline_offset != NULL) {
        object->spline_pos.offset = *spline_offset;
        if (object->spline_pos.offset.x != 0.0f ||
            object->spline_pos.offset.y != 0.0f ||
            object->spline_pos.offset.z != 0.0f) {
          NuVecRotateX(&offset, &object->spline_pos.offset,
                       object->pitch_angle);
          NuVecRotateY(&offset, &offset, object->movement_angle);
          NuVecAdd(&point, &point, &offset);
        }
      }
      object->position = point;
    } else {
      object->position = *position;
      object->movement_facing_angle = object->facing_angle =
          object->movement_angle = (u16)angle;
      if (group != NULL) {
        AddToAIGroup((struct AIGROUP *)group, (struct APIOBJECT *)object);
        offset.x =
            ((object->group_column + 1) / 2) * *(f32 *)((char *)group + 0x138);
        if ((object->group_column & 1) != 0) {
          offset.x = -offset.x;
        }
        offset.y = 0.0f;
        offset.z = -*(f32 *)((char *)group + 0x13c) * object->group_row;
        NuVecRotateY(&offset, &offset, angle);
        NuVecAdd(&object->position, &object->position, &offset);
      }
    }
    FUN_00426fd0(object);
    object->collision_position = object->position;
    object->initial_position = object->collision_position;
    plr_lastpos = object->collision_position;
    object->start_position = object->collision_position;
    object->velocity = v000;
    GetTopBot(obj);
    GameObjectDimensions(obj);
    ResetRumble((struct RUMBLE_PACKET_RESOURCE *)(object->pad112c + 0x40));
    FUN_0063e260(&object->position, &object->lighting_packet,
                 ((DynWorld *)g_unk00960894)->rtl_set);
    object->sock_index = -1;
    object->sock_segment = -1;
    if (((DynWorld *)g_unk00960894)->sock_sys != NULL) {
      if (Door_NextSock != -1 &&
          ((DynWorld *)g_unk00960894)->sock_sys->socks[Door_NextSock].valid !=
              0) {
        g_unk009693f0 = Door_NextSock;
      }
      ComplexSockPosition(
          (struct SOCKSYS *)((DynWorld *)g_unk00960894)->sock_sys,
          &object->position, object->sock_index, object->sock_segment,
          (struct SOCKPOSITION *)&object->sock_position);
      ComplexSockAngles((struct SOCKROT *)&object->sock_angles);
    }
    NuVecSinCosScale(&object->facing_direction.x, 1.0f, object->movement_angle);
    object->flags_ef0 &= ~0x400000;
    object->model_draw_result = 1;
    object->use_model_origin = 0;
    object->origin_joint_ready = 0;
    if (spline == NULL) {
      InitSurfaceInfo(obj);
      if (set_on_surface != 0) {
        SetObjOnSurface((struct Unk5f8e80View *)obj, 0);
      }
    }
    PortalGameObject(obj, 1, 1, -1, ((DynWorld *)g_unk00960894)->current_gscn);
    if (g_unk009c5a58 != 0) {
      object->current_hp = object->max_hitpoints =
          object->p54->game_character->hitpoints;
      object->shield_hitpoints = object->p54->game_character->shield_hitpoints;
      object->vehicle_secondary_hp = 4;
    }
    object->flags_1fc &= ~4;
    object->collision_scale = 1.0f;
    object->dead = 0;
    object->character_context = 0xff;
    object->effect_flags = 0;
    object->flags_1f8 |= 0x100;
    object->flags_1f8 ^= 0x100;
    memset(&object->path_info, 0, sizeof(object->path_info));
    object->inside_path_node = -1;
    object->current_route = 0xff;
    object->next_route = 0;
    if (spline == NULL) {
      if (path_info != NULL) {
        AISysCharacterSetPath((struct AIPACKET *)&object->ai_packet,
                              (struct AIPATH *)path_info->path);
        AISysCharacterSetPathCnx(
            (struct AIPACKET *)&object->ai_packet, &object->position,
            (struct AIPATHCNX *)path_info->connection, path_info->direction);
      }
      if (object->path_info.connection == NULL) {
        AISysGetCharacterPathPos(
            (struct AISYS *)((DynWorld *)g_unk00960894)->ai_sys,
            (struct APIOBJECT *)object, (struct AIPACKET *)&object->ai_packet,
            0xff, object->ground_flags);
      }
    }
    _AIScriptProcessorInit(((DynWorld *)g_unk00960894)->ai_sys,
                           &object->ai_packet, &object->ai_packet, 0,
                           (int)script_name, 0, 1, NULL, NULL);
    object->previous_floor_height = 2000000.0f;
    if (object->group != NULL) {
      object->group->member_is_alive |=
          (u32)((u64)1 << object->group_member_index);
      row = &object->group->rows[object->group_row];
      column = object->group_member_index -
               object->group_row * object->group->count_across;
      row->is_alive |= (u8)((u64)1 << column);
      if (object->group_column == 0) {
        row->position = object->position;
        row->path_info = object->path_info;
        row->rotation = object->movement_angle;
        row->next_connection = NULL;
        row->flags &= ~2;
      }
    }
    FUN_004b8eb0(obj);
    FUN_004d9290((struct Unk4d9290 *)obj);
    GameObjectOrigin(obj);
    object->last_safe_position = object->ai_update_position = object->position;
    if ((u32)(creature_set - 1) <= 15) {
      object->creature_set = (u8)creature_set;
      ++g_unk009c5b57[creature_set];
    }
    object->dynamic_light_id = RtlDynamicAllocUnk();
    if (object->dynamic_light_id != -1) {
      rtlDynamicSetType(object->dynamic_light_id, 2);
      rtlDynamicEnable(object->dynamic_light_id, 0);
    }
  }
  return obj;
}

struct PathPosBlk4 {
  u32 a;
};
struct PathPosBlk8 {
  PathPosBlk4 a, b;
};
struct PathPosBlk16 {
  PathPosBlk8 a, b;
};
struct PathPosBlk32 {
  PathPosBlk16 a, b;
};
struct PathPosBlk64 {
  PathPosBlk32 a, b;
};
struct PathPosBlk128 {
  PathPosBlk64 a, b;
};
struct PathPosBlk256 {
  PathPosBlk128 a, b;
};
struct PathPosObject {
  u32 pad0;
  void *ai; // 0x04
  PathPosBlk64 pad8;
  PathPosBlk16 pad48;
  PathPosBlk4 pad58;
  nuvec_s position; // 0x5c
  PathPosBlk256 pad68;
  PathPosBlk256 pad168;
  PathPosBlk16 pad268;
  PathPosBlk8 pad278;
};

struct PathPosPacket {
  u8 pad0[0x14c];
  nuvec_s terrain_origin;     // 0x14c
  u8 path_info[0x1c];         // 0x158
  nuvec_s last_path_position; // 0x174
  u8 pad180[0x2a0 - 0x180];
};

// FUNCTION: LEGOBATMAN 0x00449a10
void FUN_00449a10(struct AISYS *system, nuvec_s *position, void *path_info,
                  nuvec_s *path_position, struct AIPATH *path) {
  if (system != NULL && position != NULL && path_info != NULL) {
    PathPosPacket packet;
    PathPosObject object;
    memset(&object, 0, sizeof(object));
    memset(&packet, 0, sizeof(packet));
    object.ai = &packet;
    object.position = *position;
    packet.terrain_origin = *position;
    if (path != NULL) {
      AISysCharacterSetPath((struct AIPACKET *)&packet, path);
    }
    AISysGetCharacterPathPos(system, (struct APIOBJECT *)&object,
                             (struct AIPACKET *)&packet, 0xff, 1);
    memcpy(path_info, packet.path_info, 0x1c);
    if (path_position != NULL) {
      *path_position = packet.last_path_position;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00449ba0
static i32 AIProcessor_GetMaxGizmos(void *world) { return 0x20; }

// FUNCTION: LEGOBATMAN 0x00449bb0
void AIProcessor_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                           void *unused) {
  i32 i;
  LEVELSCRIPTPROCESS_s *item =
      (LEVELSCRIPTPROCESS_s *)((WORLDINFO_s *)world_ptr)->processors;
  if (item == NULL) {
    return;
  }
  for (i = 0; i < ((WORLDINFO_s *)world_ptr)->processor_count; ++i) {
    AddGizmo(gizmo_sys, type_id, NULL, &item[i]);
  }
}

// GLOBAL: LEGOBATMAN 0x009c6118
static char g_unk009c6118[0x10];

// FUNCTION: LEGOBATMAN 0x00449c10
static char *AIProcessor_GetGizmoName(GIZMO_s *gizmo) {
  if (gizmo == NULL || gizmo->object == NULL) {
    return NULL;
  }
  LEVELSCRIPTPROCESS_s *process = (LEVELSCRIPTPROCESS_s *)gizmo->object;
  if (NuStrLen(process->name) != 0) {
    return process->name;
  }
  if (process->script != NULL && process->script->name != NULL) {
    NuStrNCpy(g_unk009c6118, process->script->name, sizeof(g_unk009c6118));
  } else {
    NuStrCpy(g_unk009c6118, "");
  }
  i8 length = (i8)NuStrLen(g_unk009c6118);
  if (process->locator_set != NULL) {
    length += (i8)NuStrLen("()");
    length += (i8)NuStrLen(process->locator_set);
    if (length < 16) {
      NuStrCat(g_unk009c6118, "(");
      NuStrCat(g_unk009c6118, process->locator_set);
      NuStrCat(g_unk009c6118, ")");
    }
  } else if (process->locator != NULL) {
    length += (i8)NuStrLen("()");
    length += (i8)NuStrLen(process->locator);
    if (length < 16) {
      NuStrCat(g_unk009c6118, "(");
      NuStrCat(g_unk009c6118, process->locator);
      NuStrCat(g_unk009c6118, ")");
    }
  } else if (process->trigger_area != NULL) {
    length += (i8)NuStrLen("()");
    length += (i8)NuStrLen(process->trigger_area);
    if (length < 16) {
      NuStrCat(g_unk009c6118, "(");
      NuStrCat(g_unk009c6118, process->trigger_area);
      NuStrCat(g_unk009c6118, ")");
    }
  }
  return g_unk009c6118;
}

// FUNCTION: LEGOBATMAN 0x00449dd0
static i32 AIProcessor_GetOutput(GIZMO_s *gizmo, i32 a, i32 b) {
  if (gizmo != NULL && gizmo->object != NULL)
    return !((AIPROCESSORGIZMO *)gizmo->object)->disabled;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00449e00
static i32 AIProcessor_GetNumOutputs(GIZMO_s *gizmo) { return 1; }

// FUNCTION: LEGOBATMAN 0x00449e10
char *AIProcessor_GetOutputName(GIZMO_s *gizmo, i32 output) {
  return AIProcessor_OutputName;
}

// FUNCTION: LEGOBATMAN 0x00449e20
void AIProcessor_Activate(GIZMO_s *gizmo, i32 active) {
  if (gizmo != NULL && gizmo->object != NULL)
    ((AIPROCESSORGIZMO *)gizmo->object)->disabled = active == 0;
}

// FUNCTION: LEGOBATMAN 0x00449e50
ADDGIZMOTYPE *AIProcessor_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x009c6130
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.progress_size = 0;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = NULL;
  addtype.fns.draw_fn = NULL;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = NULL;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = NULL;
  addtype.fns.clear_progress_fn = NULL;
  addtype.fns.store_progress_fn = NULL;
  addtype.fns.reset_fn = NULL;
  addtype.fns.reserve_buffer_space_fn = NULL;
  addtype.fns.load_fn = NULL;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  addtype.name = "AIProcessor";
  addtype.prefix = "ai_";
  addtype.fns.get_max_gizmos_fn = AIProcessor_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = AIProcessor_AddGizmos;
  addtype.fns.get_gizmo_name_fn = AIProcessor_GetGizmoName;
  addtype.fns.get_output_fn = AIProcessor_GetOutput;
  addtype.fns.get_output_name_fn = AIProcessor_GetOutputName;
  addtype.fns.get_num_outputs_fn = AIProcessor_GetNumOutputs;
  addtype.fns.activate_fn = AIProcessor_Activate;
  return &addtype;
}

struct GameAIDispatchObj {
  u8 pad0[0x3ec];
  u32 *conn;    // 0x3ec, per-direction flag words
  u8 direction; // 0x3f0
  u8 pad3f1[0x48c - 0x3f1];
  u32 mask_48c; // 0x48c
  u8 pad490[0x9db - 0x490];
  u8 context; // 0x9db
};
// GLOBAL: LEGOBATMAN 0x00ab080c
extern u32 g_unk00ab080c;
// GLOBAL: LEGOBATMAN 0x00ab0804
extern u32 g_unk00ab0804;
extern i32 g_unk0096048c;

// Partial port of GameAIProcess (6423 B): only the per-object dispatch around
// the register-argument statics 0x445f00/0x446080 (call site 0x44ab84).
// STUB: LEGOBATMAN 0x00449ff0
void FUN_00449ff0(GameAIDispatchObj *object) {
  u32 mask = 0;
  if (object->conn != NULL) {
    mask = object->conn[object->direction] & object->mask_48c;
  }
  if ((g_unk00ab080c & mask) != 0) {
    GameAIWallShuffle((WallShuffleObj *)object);
    return;
  }
  if ((g_unk00ab0804 & mask) != 0 && (i8)object->context == g_unk0096048c) {
    FUN_00445f00((Ai445Obj *)object);
  }
}

// from saga legoapi/items/objects/gameobjects.cpp
// FUNCTION: LEGOBATMAN 0x0044bf50
void GameAISysReset(AISYS_s *system) {
  if (system == NULL)
    return;

  AISysSetLevelPath(system, NULL);

  g_unk00960894->processor_count = 0;
  for (i32 script_index = 0; script_index < 32; ++script_index) {
    char script_name[32];
    if (script_index != 0)
      sprintf(script_name, "Level%d", script_index);
    else
      sprintf(script_name, "Level");

    if (AIScriptFind(g_unk00960894->aiSys2bf8, script_name, 0, 1, 0) == NULL)
      continue;

    AIScriptProcessorInit(system, NULL,
                          ((LEVELSCRIPTPROCESS_s *)g_unk00960894
                               ->processors)[g_unk00960894->processor_count]
                              .processor,
                          NULL, script_name, NULL, 0, NULL, NULL);
    NuStrCpy(((LEVELSCRIPTPROCESS_s *)
                  g_unk00960894->processors)[g_unk00960894->processor_count]
                 .name,
             script_name);
    LevelScriptReStoreProgress(
        g_unk00960894, &((LEVELSCRIPTPROCESS_s *)g_unk00960894
                             ->processors)[g_unk00960894->processor_count]);
    ++g_unk00960894->processor_count;
  }

  AISysResetPathCnxs(system);
  AIPathCnxControlSysReset(g_unk00960894->ai_path_cnx_control_sys);
  AIPathCnxHelperSysReset(g_unk00960894, g_unk00960894->ai_path_cnx_helper_sys);
  InitAICreatures(system);
  ResetAICreatures(system);
  if (g_unk00960894->processor_count != 0)
    GizmoSysUnk005bd480(g_unk00960894->gizmoSys2b0c, g_unk00960894->p2b10,
                        g_unk00960894);
  g_unk0093b108 = g_unk0093b104 = -1;
}

f32 NuVecDistSqr(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
void NuVecScale(nuvec_s *v, nuvec_s *v0, f32 k);
i32 LineIntersectSphere(nuvec_s *origin, nuvec_s *direction, nuvec_s *center,
                        f32 radius_squared, f32 *distance_squared);

struct TeleportNodeView {
  u8 pad0[4];
  nuvec_s position; // 0x04
  u8 pad10[0x28 - 0x10];
  u8 count28; // 0x28
  u8 pad29[0x34 - 0x29];
  u32 **flags_list; // 0x34, entries whose words 0 and 1 may carry bit 0x4000
};

#define TELEPORT_AT(type, base, off) (*(type *)((char *)(base) + (off)))

// GLOBAL: LEGOBATMAN 0x009ca7dc
extern i32 g_unk009ca7dc;
// GLOBAL: LEGOBATMAN 0x0093af9c
extern f32 g_unk0093af9c;
// GLOBAL: LEGOBATMAN 0x00936550
extern i16 g_unk00936550;
// GLOBAL: LEGOBATMAN 0x00936554
extern i16 g_unk00936554;
// GLOBAL: LEGOBATMAN 0x00936558
extern i16 g_unk00936558;
extern f32 drop_back_in_timer;
i32 NuCameraClipTestSphere(nuvec_s *pos, f32 radius, numtx_s *mtx);
extern "C++" i32 FUN_0064b500(GameObject_s *obj, nuvec_s *pos);
void Player_ClearContext(GameObject_s *object, i32 mode);
void Player_ResetContexts(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x0044c150
i32 FUN_0044c150(GameObject_s *object, TeleportNodeView *node, i32 tightrope,
                 i32 (*callback)(GameObject_s *)) {
  i32 i;
  if (TELEPORT_AT(char, object, 0x9db) == 0x58) {
    return 0;
  }
  if (*(i32 *)((char *)WorldInfo_CurrentlyActive() + 0x12c) == g_unk009ca7dc &&
      TELEPORT_AT(char, object, 0x9db) == 0x46) {
    return 0;
  }
  i = 0;
  if (i < node->count28) {
    do {
      u32 *value4;
      value4 = node->flags_list[i];
      if ((*value4 & 0x4000) != 0 || (value4[1] & 0x4000) != 0) {
        return 0;
      }
      ++i;
    } while (i < node->count28);
  }
  if ((object->flags1f8 & 0x400) != 0) {
    return 0;
  }
  if ((TELEPORT_AT(u8, object, 0x3f6) & 1) == 0) {
    return 0;
  }
  if (!(TELEPORT_AT(f32, object, 0x1438) >= g_unk0093af9c)) {
    if (object->b254 != 0 || (TELEPORT_AT(u8, object, 0x9ed) & 2) != 0 ||
        !(drop_back_in_timer > 0.0f)) {
      return 0;
    }
  }
  nuvec_s position = node->position;
  position.y = TELEPORT_AT(f32, object, 0x1e0) + position.y;
  if (NuCameraClipTestSphere(&position, TELEPORT_AT(f32, object, 0x1e0),
                             &numtx_identity) == 0) {
    return 0;
  }
  if (callback != NULL && callback(object) != 0) {
    UnkAIReset((UnkAIResetView *)object);
    return 1;
  }
  if (TELEPORT_AT(i16, object, 0x15b0) == g_unk00936550 ||
      TELEPORT_AT(i16, object, 0x15b0) == g_unk00936554 ||
      TELEPORT_AT(i16, object, 0x15b0) == g_unk00936558) {
    return 0;
  }
  if (tightrope != 0) {
    if (FUN_0064b500(object, &node->position) == 0) {
      return 0;
    }
    object->f15d4 = 0.0f;
    object->b15ca = 0;
    object->b15cb = 0;
    TELEPORT_AT(u8, object, 0x3c9) = 0;
    return 1;
  }
  object->ai_owner->position = node->position;
  object->v98 = object->ai_owner->position;
  object->v80 = object->ai_owner->position;
  plr_lastpos = object->v80;
  object->v8c = object->v80;
  object->velocity = v000;
  InitSurfaceInfo(object);
  SetObjOnSurface((struct Unk5f8e80View *)object, 0);
  object->f15d4 = 0.0f;
  object->b15ca = 0;
  object->b15cb = 0;
  TELEPORT_AT(u8, object, 0x3c9) = 0;
  if (object->p1158 == NULL) {
    Player_ClearContext(object, 0);
    Player_ResetContexts(object);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0044c930
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name) {
  Unk_AIPacketObj *api;
  if (GetNamedAPIObjectFn && (api = GetNamedAPIObjectFn(sys, name)))
    return api->obj;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0044c960
static i32 PartyMemberInWay(GameObject_s *object, GameObject_s *opponent) {
  nuvec_s difference;
  nuvec_s direction;
  f32 target_distance;
  f32 length;
  f32 inverse;
  f32 radius;
  f32 radius_squared;
  i32 index;
  GameObject_s *member;
  if ((object->flags1f8 & 5) != 0) {
    return 0;
  }
  target_distance = NuVecDistSqr(&opponent->v80, &object->v80, &difference);
  length = NuFsqrt(target_distance);
  inverse = NuFdiv(1.0f, length);
  NuVecScale(&direction, &difference, inverse);
  for (index = 0; index < 8; index++) {
    member = Player[index];
    if (member == NULL || (member->flags1fc & 1) == 0 ||
        (member->flags1fc & 0x1000) == 0 || member == object ||
        member == opponent) {
      continue;
    }
    if (NuVecDistSqr(&object->v80, &member->v80, &difference) <
        target_distance) {
      member = Player[index];
      radius = (f32)(member->radius + 0.125);
      radius_squared = radius * radius;
      if (LineIntersectSphere(&object->v80, &direction, &member->v80,
                              radius_squared, NULL) != 0) {
        return 1;
      }
    }
  }
  return 0;
}
// Keeps PartyMemberInWay alive and static until its callers (0x00459330,
// 0x00459fb0) are in this file.
i32 Unk_InlineUser_0044c960(GameObject_s *a, GameObject_s *b, GameObject_s *c) {
  return PartyMemberInWay(a, b) + PartyMemberInWay(a, c);
}

struct Unk44cf80A {
  char pad0[0x10];
  char f10;
  char pad11[3];
  u8 *f14;
};
struct Unk44cf80B {
  char pad0[0x234];
  char *f234;
};

i32 NuCameraClipTestSphere(nuvec_s *pos, f32 radius, numtx_s *mtx);
extern const f32 g_unk00851344;
struct AILOCATOR {
  char pad0[0x10];
  nuvec_s position;
};

i16 NuPortalWhichRoom(nugscn_s *, nuvec_s *);
i32 qrand(void);

// FUNCTION: LEGOBATMAN 0x0044caf0
AILOCATOR *LocalGetRandomLocator(AILOCATOR **locators, i32 count,
                                 f32 clip_radius, NUVEC *position,
                                 f32 max_distance, i32 outside_camera,
                                 f32 max_delta_y, f32 min_delta_y) {
  i32 candidate_count;
  i32 i;
  i32 selected;
  struct AILOCATOR *result;
  i32 candidates[64];
  candidate_count = 0;
  result = NULL;
  if (count > 64) {
    count = 64;
  }
  for (i = 0; i < count; ++i) {
    u8 valid;
    if (locators[i] == NULL) {
      continue;
    }
    valid = 0;
    if (outside_camera != 0) {
      if (NuCameraClipTestSphere(&locators[i]->position, 0.0f,
                                 &numtx_identity) == 0) {
        valid = 1;
      }
    } else {
      valid = 1;
      if (clip_radius > 0.0f) {
        if (NuCameraClipTestSphere(&locators[i]->position, clip_radius,
                                   &numtx_identity) == 0) {
          const i16 room =
              NuPortalWhichRoom(g_unk00960894->scn140, &locators[i]->position);
          valid = 0;
          if (room >= 0 && g_unk00960894->p2ad8[room] == 0) {
            valid = 1;
          }
        }
      }
    }
    if (valid != 0) {
      if (max_distance == 1000000000.0f) {
        candidates[candidate_count++] = i;
      } else {
        NUVEC delta;
        f32 distance = NuVecDistSqr(position, &locators[i]->position, &delta);
        if (min_delta_y != 1000000000.0f && delta.y < min_delta_y) {
          continue;
        }
        if (max_delta_y != 1000000000.0f && max_delta_y < delta.y) {
          continue;
        }
        if (distance < max_distance * max_distance) {
          candidates[candidate_count++] = i;
        }
      }
    }
  }
  if (candidate_count != 0) {
    selected = candidates[qrand() / (65535 / candidate_count + 1)];
    result = locators[selected];
    locators[selected] = NULL;
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x0044cd40
static AILOCATOR *LocalGetNearestLocator(AILOCATOR **locators, i32 count,
                                         f32 clip_radius, nuvec_s *position,
                                         f32 max_distance, i32 outside_camera,
                                         f32 max_delta_y, f32 min_delta_y) {
  f32 nearest_distance;
  i32 candidates[64];
  i32 candidate_count;
  i32 i;
  i32 nearest;
  AILOCATOR *result;
  nuvec_s delta;
  f32 distance;
  nearest = -1;
  candidate_count = 0;
  result = NULL;
  if (max_distance == 1000000000.0f) {
    nearest_distance = 1000000000.0f;
  } else {
    nearest_distance = max_distance * max_distance;
  }
  if (count > 64) {
    count = 64;
  }
  for (i = 0; i < count; ++i) {
    if (locators[i] != NULL) {
      if (outside_camera != 0) {
        if (NuCameraClipTestSphere(&locators[i]->position, 0.0f,
                                   &numtx_identity) == 0) {
          candidates[candidate_count++] = i;
        }
      } else if (clip_radius > 0.0f) {
        if (NuCameraClipTestSphere(&locators[i]->position, clip_radius,
                                   &numtx_identity) != 0) {
          candidates[candidate_count++] = i;
        }
      } else {
        candidates[candidate_count++] = i;
      }
    }
  }
  if (candidate_count != 0) {
    for (i = 0; i < candidate_count; ++i) {
      distance =
          NuVecDistSqr(position, &locators[candidates[i]]->position, &delta);
      if ((min_delta_y == 1000000000.0f || !(delta.y < min_delta_y)) &&
          (max_delta_y == 1000000000.0f || !(delta.y > max_delta_y)) &&
          distance < nearest_distance) {
        nearest_distance = distance;
        nearest = i;
      }
    }
    if (nearest != -1) {
      result = locators[candidates[nearest]];
      locators[candidates[nearest]] = NULL;
    }
  }
  return result;
}
// Keeps LocalGetNearestLocator alive and static until its caller (0x00475e40)
// is in this file.
AILOCATOR *Unk_InlineUser_0044cd40(AILOCATOR **l, i32 n, f32 r, nuvec_s *p,
                                   f32 d, i32 o, f32 hi, f32 lo) {
  AILOCATOR *a = LocalGetNearestLocator(l, n, r, p, d, o, hi, lo);
  if (a == NULL) {
    a = LocalGetNearestLocator(l, n, r, p, d, o, hi, lo);
  }
  return a;
}

// FUNCTION: LEGOBATMAN 0x0044cf80
static __declspec(noinline) char *__fastcall Unk44cf80(Unk44cf80A *a,
                                                       Unk44cf80B *b) {
  char *result = 0;
  if (a && a->f10) {
    u32 i = *a->f14;
    result = b->f234 + i * 0x44;
  }
  return result;
}

// Keeps Unk44cf80 alive and static until its caller (0x476cfe) is in this file.
char *Unk_InlineUser_0044cf80(Unk44cf80A *a, Unk44cf80B *b) {
  return Unk44cf80(a, b);
}

// FUNCTION: LEGOBATMAN 0x0044da30
i32 Condition_BeenHitByInit(AISYS_s *sys, char *str, AISCRIPT_s *script) {
  if (!str || !sys)
    return 0;
  i32 result = 0;
  if (!NuStrICmp(str, "PLAYER"))
    result = 4;
  else if (!NuStrICmp(str, "AI"))
    result = 2;
  else if (!NuStrICmp(str, "BADDY"))
    result = 0x10;
  else if (!NuStrICmp(str, "GOODY"))
    result = 8;
  else if (!NuStrICmp(str, "NEUTRAL"))
    result = 0x20;
  return result;
}

// AISYS_s is opaque here; only player_1 is evidenced.
struct AISysPlayer1_s {
  u8 pad0[0x1698];
  GameObject_s *player_1; // 0x1698
  GameObject_s *player_2; // 0x169c
};

i32 ObjHitObj_Flags(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x0044db10
f32 Condition_BeenHitBy(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char *str, void *data) {
  GameObject_s *obj = packet->pd0->obj;
  if (obj != NULL && (obj->flags140c & 1) && obj->last_attacker != NULL &&
      ((i32)data & ObjHitObj_Flags(obj->last_attacker)) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044db60
void *Condition_BeenHitByNamedObjInit(AISYS_s *sys, char *name,
                                      AISCRIPT_s *script) {
  return name != NULL && GetNamedAPIObjectFn != NULL
             ? GetNamedAPIObjectFn(sys, name)
             : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044db90
f32 Condition_BeenHitByNamedObj(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *data) {
  GameObject_s *obj = packet->pd0->obj;
  if (obj != NULL && data != NULL && (obj->flags140c & 1) &&
      obj->last_attacker != NULL && obj->last_attacker == data)
    return 1.0f;
  return 0.0f;
}

// The packet's owner is the object itself (GameObject_s view of pd0).
#define OWNER(packet) ((GameObject_s *)(packet)->pd0)

// FUNCTION: LEGOBATMAN 0x0044dbe0
f32 Condition_IAmAGoody(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char *str, void *data) {
  if (packet == NULL || packet->pd0 == NULL)
    return 0.0f;
  if (OWNER(packet)->flags1f8 & 5)
    return 0.0f;
  return 1.0f;
}

// FUNCTION: LEGOBATMAN 0x0044dc10
f32 Condition_IAmABaddy(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL &&
      (OWNER(packet)->flags1f8 & 0x10001) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044dc40
f32 Condition_IAmANeutral(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL &&
      (OWNER(packet)->flags1f8 & 4) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044dc70
f32 Condition_IAmAGoodieBaddie(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL &&
      (OWNER(packet)->flags1f8 & 0x10000) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044dca0
void *Condition_EitherPlayerIsInit(AISYS_s *sys, char *arg,
                                   AISCRIPT_s *script) {
  return arg != NULL && GetNamedAPIObjectFn != NULL
             ? GetNamedAPIObjectFn(sys, arg)
             : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044dcd0
f32 Condition_EitherPlayerIs(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument) {
  if (sys != NULL && argument != NULL &&
      (((AISysPlayer1_s *)sys)->player_1 == argument ||
       ((AISysPlayer1_s *)sys)->player_2 == argument))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044dd00
f32 Condition_Player1Is(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char *str, void *argument) {
  if (sys != NULL && argument != NULL &&
      ((AISysPlayer1_s *)sys)->player_1 == argument)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044dd30
f32 Condition_Player2Is(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char *str, void *argument) {
  if (sys != NULL && argument != NULL &&
      ((AISysPlayer1_s *)sys)->player_2 == argument)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044dd60
f32 Condition_IAmPlayer2(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL) {
    if (player == Player[0]) {
      if (packet->pd0->obj == Player[1])
        return 1.0f;
    } else if (player == Player[1]) {
      if (packet->pd0->obj == Player[0])
        return 1.0f;
    }
  }
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x0093e144
extern i32 force_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x00ab3984
extern GameObject_s *player2;

struct GIZFORCE_s {
  u8 pad0[0xa0];
  u32 runtime_flags; // 0xa0
};

i32 GizForce_GameObjUsingForce(GameObject_s *object, GIZFORCE_s *force);

// FUNCTION: LEGOBATMAN 0x0044ddc0
void *Condition_UsingForceInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  GIZMO_s *gizmo =
      GizmoFindByName(g_unk00960894->gizmoSys2b0c, force_gizmotype_id, name);
  return gizmo != NULL ? *(void **)gizmo : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044de00
f32 Condition_UsingForce(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *argument) {
  if (GizForce_GameObjUsingForce(packet->pd0->obj, (GIZFORCE_s *)argument) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044de30
f32 Condition_PlayerUsingForce(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *argument) {
  if (GizForce_GameObjUsingForce(player, (GIZFORCE_s *)argument) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044de60
f32 Condition_EitherPlayerUsingForce(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument) {
  GIZFORCE_s *force = (GIZFORCE_s *)argument;
  if (GizForce_GameObjUsingForce(player, force) != 0)
    return 1.0f;
  if (GizForce_GameObjUsingForce(player2, force) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044deb0
void *Condition_OnForcePlatformInit(AISYS_s *sys, char *name,
                                    AISCRIPT_s *script) {
  GIZMO_s *gizmo =
      GizmoFindByName(g_unk00960894->gizmoSys2b0c, force_gizmotype_id, name);
  if (gizmo != NULL) {
    GIZFORCE_s *force = *(GIZFORCE_s **)gizmo;
    if (force != NULL && (force->runtime_flags & 0x100) != 0)
      return force;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0044e190
f32 Condition_ForceBeingUsed(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument) {
  GIZFORCE_s *force = (GIZFORCE_s *)argument;
  // 0x3c: current user.
  if (force != NULL && ((force->runtime_flags & 0x200000) != 0 ||
                        ((void **)force)[0x3c / 4] != 0))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e1c0
f32 Condition_PlayerDeflectingPart(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str, void *data) {
  // 0x1140: the part being deflected.
  if (player != NULL && ((void **)player)[0x1140 / 4] != NULL)
    return 1.0f;
  return 0.0f;
}

struct UnkInterfaceTarget4a {
  char pad0[0x58];
  char name[1];
};
struct UnkInterfaceTarget {
  char pad0[0x40];
  char name[1];
};
struct UnkInterfaceUser {
  char pad0[0x9bc];
  void *target; // 0x9bc
  char pad9c0[0x9db - 0x9c0];
  u8 context; // 0x9db
};

// from saga-pc legogame/gameaiscript.cpp (PlayerUsingPanel)
// FUNCTION: LEGOBATMAN 0x0044e1e0
static i32 FUN_0044e1e0(UnkInterfaceUser *object, char *name) {
  UnkInterfaceTarget4a *target;
  if (object != NULL && object->context == 0x4a &&
      (target = (UnkInterfaceTarget4a *)object->target) != NULL &&
      (name == NULL || NuStrICmp(target->name, name) == 0)) {
    return 1;
  }
  return 0;
}

// Keeps FUN_0044e1e0 alive and static until its callers are in this file.
i32 Unk_InlineUser_0044e1e0(UnkInterfaceUser **o, char **n) {
  return FUN_0044e1e0(o[0], n[0]) + FUN_0044e1e0(o[1], n[1]) +
         FUN_0044e1e0(o[2], n[2]);
}

// from saga-pc legogame/gameaiscript.cpp (PlayerUsingPanel)
// FUNCTION: LEGOBATMAN 0x0044e230
static i32 FUN_0044e230(UnkInterfaceUser *object, char *name) {
  UnkInterfaceTarget *target;
  if (object != NULL && object->context == 0xb &&
      (target = (UnkInterfaceTarget *)object->target) != NULL &&
      (name == NULL || NuStrICmp(target->name, name) == 0)) {
    return 1;
  }
  return 0;
}

// Keeps FUN_0044e230 alive and static until its callers are in this file.
i32 Unk_InlineUser_0044e230(UnkInterfaceUser **o, char **n) {
  return FUN_0044e230(o[0], n[0]) + FUN_0044e230(o[1], n[1]) +
         FUN_0044e230(o[2], n[2]);
}

// from saga-pc legogame/gameaiscript.cpp (PlayerUsingPanel)
// FUNCTION: LEGOBATMAN 0x0044e280
static i32 FUN_0044e280(UnkInterfaceUser *object, char *name) {
  UnkInterfaceTarget *target;
  if (object != NULL && object->context == 0x51 &&
      (target = (UnkInterfaceTarget *)object->target) != NULL &&
      (name == NULL || NuStrICmp(target->name, name) == 0)) {
    return 1;
  }
  return 0;
}

// Keeps FUN_0044e280 alive and static until its callers are in this file.
i32 Unk_InlineUser_0044e280(UnkInterfaceUser **o, char **n) {
  return FUN_0044e280(o[0], n[0]) + FUN_0044e280(o[1], n[1]) +
         FUN_0044e280(o[2], n[2]);
}

// FUNCTION: LEGOBATMAN 0x0044f390
f32 Condition_Colliding(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char *str, void *data) {
  // 0x1f0: 64-bit mask of objects being collided with.
  if (packet != NULL && packet->pd0 != NULL &&
      *(unsigned __int64 *)((char *)packet->pd0 + 0x1f0) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f400
f32 Condition_XPos(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                   char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL)
    object = packet != NULL && packet->pd0 != NULL ? packet->pd0->obj : NULL;
  if (object != NULL)
    return object->v80.x;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f440
f32 Condition_YPos(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                   char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL)
    object = packet != NULL && packet->pd0 != NULL ? packet->pd0->obj : NULL;
  if (object != NULL)
    return object->v80.y;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f480
f32 Condition_ZPos(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                   char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL)
    object = packet != NULL && packet->pd0 != NULL ? packet->pd0->obj : NULL;
  if (object != NULL)
    return object->v80.z;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f4c0
f32 Condition_PlayerXPos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *data) {
  if (player != NULL)
    return player->v80.x;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f4e0
f32 Condition_PlayerYPos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *data) {
  if (player != NULL)
    return player->v80.y;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f500
f32 Condition_PlayerZPos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *data) {
  if (player != NULL)
    return player->v80.z;
  return 0.0f;
}

int NuAToI(const char *s);

// FUNCTION: LEGOBATMAN 0x0044f520
void *Condition_IsSetAliveInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
  if (arg != NULL) {
    if (NuStrICmp(arg, "myset") == 0)
      return (void *)-1;
    i32 set = NuAToI(arg);
    if (set >= 1 && set <= 16)
      return (void *)set;
  }
  return NULL;
}

// GLOBAL: LEGOBATMAN 0x009c5b58
extern u8 aicreature_sets_alive[16];

// FUNCTION: LEGOBATMAN 0x0044f570
f32 Condition_IsSetAlive(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *argument) {
  i32 set = (i32)argument;
  if (set == -1)
    set = ((u8 *)process)[0xb4];
  if (set != 0 && aicreature_sets_alive[set - 1] != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f5a0
f32 Condition_NumInSetAlive(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *argument) {
  i32 set = (i32)argument;
  if (set == -1)
    set = ((u8 *)process)[0xb4];
  if (set != 0)
    return aicreature_sets_alive[set - 1];
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f5e0
f32 Condition_Context(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)
    return packet->pd0->obj->b9db;
  return -1.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f8c0
f32 Condition_InContext(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL &&
      packet->pd0->obj->b9db == (i32)argument)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f900
f32 Condition_OpponentContext(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pe4 != NULL && packet->pe4->obj != NULL &&
      packet->pe4->obj->b9db == (i32)argument)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f940
f32 Condition_EitherPlayerInContext(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str,
                                    void *argument) {
  if (player != NULL && player->b9db == (i32)argument)
    return 1.0f;
  if (player2 != NULL && player2->b9db == (i32)argument)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f9e0
f32 Condition_InLayer(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pd0 != NULL &&
      (i8)OWNER(packet)->b24f == (i32)argument)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044fa10
f32 Condition_OpponentInLayer(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pe4 != NULL &&
      (i8)((GameObject_s *)packet->pe4)->b24f == (i32)argument)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044fa80
f32 Condition_OnDynamicGrapple(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL) {
    if (packet == NULL || packet->pd0 == NULL ||
        (object = packet->pd0->obj) == NULL)
      return 0.0f;
  }
  if (object->b9db == 0x46 || object->b9db == 0x6b || object->b9db == 0x6c) {
    u8 *grapple = (u8 *)object->techno;
    if (grapple != NULL && grapple[0x1c] != 0)
      return 1.0f;
  }
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x0095fc30
extern i32 g_unk0095fc30;
// GLOBAL: LEGOBATMAN 0x00961394
extern i32 g_unk00961394;
// GLOBAL: LEGOBATMAN 0x0096048c
extern i32 g_unk0096048c;

// FUNCTION: LEGOBATMAN 0x0044fae0
void *Condition_OnGrappleInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  if (name != NULL && sys != NULL) {
    GIZMO_s *gizmo =
        GizmoFindByName(g_unk00960894->gizmoSys2b0c, g_unk0095fc30, name);
    if (gizmo != NULL)
      return *(void **)gizmo;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0044fb30
f32 Condition_OnGrapple(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pd0 != NULL) {
    GameObject_s *object = packet->pd0->obj;
    if (object->b9db == 0x46 || object->b9db == 0x6b || object->b9db == 0x6c) {
      void *grapple = object->techno;
      if (grapple != NULL && (argument == NULL || argument == grapple))
        return 1.0f;
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044fb90
void *Condition_EitherPlayerOnLedgeInit(AISYS_s *sys, char *name,
                                        AISCRIPT_s *script) {
  if (name != NULL && sys != NULL) {
    GIZMO_s *gizmo =
        GizmoFindByName(g_unk00960894->gizmoSys2b0c, g_unk00961394, name);
    if (gizmo != NULL)
      return *(void **)gizmo;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0044fbe0
f32 Condition_EitherPlayerOnLedge(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str,
                                  void *argument) {
  if (packet != NULL && packet->pd0 != NULL) {
    for (i32 i = 0; i < 8; i++) {
      GameObject_s *object = Player[i];
      if (object != NULL && (object->flags1fc & 0x1000) && object->b257 == 0 &&
          object->b9db == g_unk0096048c) {
        void *ledge = object->techno;
        if (ledge != NULL && (argument == NULL || argument == ledge))
          return 1.0f;
      }
    }
  }
  return 0.0f;
}
i32 GizmoGetOutput(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 output, i32 a);
void *AIPathFindLocatorSet(AISYS_s *sys, char *name);

// parked (no annotation, does not compile): LEGOBATMAN 0x0044cfb0
// does not compile yet: C2143: syntax error : missing ';' before '*'
#if 0
struct AISYS {              // size 0x1398
    void *storage;          // 0x0000
    VARIPTR storage_end;    // 0x0004
    VARIPTR storage_cursor; // 0x0008
    i32 storage_size;       // 0x000c
    AIPATHSYS *path_sys;    // 0x0010

    i32 creature_count; // 0x0014

    AICREATURE *creatures;      // 0x0018
    NULISTHDR scripts;          // 0x001c
    i32 locator_count;          // 0x0024
    AILOCATOR *locators;        // 0x0028
    i32 locator_set_count;      // 0x002c
    AILOCATORSET *locator_sets; // 0x0030
    i32 area_count;             // 0x0034
    AIAREA *areas;              // 0x0038
    AIGROUP groups[16];         // 0x003c
    i32 antinode_count;         // 0x137c
    AIANTINODE *antinodes;      // 0x1380
    u8 next_area_check;         // 0x1384
    u8 goody_idx;               // 0x1385

    i16 reset_flags; // 0x1386

    void *game_sys;             // 0x1388
    struct APIOBJECT *player_1; // 0x138c
    struct APIOBJECT *player_2; // 0x1390
    struct NUGSCN_s *scene;     // 0x1394
};

typedef struct AILOCATORSET { // size 0x1c
    char name[0x10];          // 0x00
    i8 locator_count;         // 0x10
    u8 unknown_11[3];         // 0x11
    u8 *locator_entries;      // 0x14
    u8 *assigned;             // 0x18
} AILOCATORSET;

typedef struct AIGROUP {           // size 0x134
    struct APIOBJECT *leader;      // 0x000
    i16 rotation_speed;            // 0x004
    u8 row_count;                  // 0x006
    u8 member_count;               // 0x007
    u8 count_across;               // 0x008
    u8 unknown_09[3];              // 0x009
    struct APIOBJECT *members[16]; // 0x00c
    i32 member_is_alive;           // 0x04c

    union { // size 0x4
        u32 flags;

        struct {                      // size 0x4
            u32 flags_bits_0_1 : 2;   // 0x050:0
            u32 is_reversed : 1;      // 0x050:2
            u32 flags_bit_3 : 1;      // 0x050:3
            u32 is_row_turning : 1;   // 0x050:4
            u32 flags_bits_5_31 : 27; // 0x050:5
        };
    }; // 0x050

    AIROW rows[4]; // 0x054
    f32 radius;    // 0x124
    f32 x_spacing; // 0x128
    f32 z_spacing; // 0x12c
    f32 max_speed; // 0x130
} AIGROUP;

typedef struct APIOBJECT {                          // size 0x2b8
    struct gameobject_s *owner;                     // 0x000
    AIPACKET *ai;                                   // 0x004
    u8 unknown_008[0x48];                           // 0x008
    struct CHARACTER_MODEL_LAYERS *character_model; // 0x050
    struct characterdata_s *character_data;         // 0x054
    u16 facing_angle;                               // 0x058
    u16 movement_facing_angle;                      // 0x05a
    NUVEC position;                                 // 0x05c
    NUVEC velocity;                                 // 0x068
    NUVEC previous_velocity;                        // 0x074
    NUVEC collision_position;                       // 0x080
    NUVEC start_position;                           // 0x08c
    NUVEC initial_position;                         // 0x098
    f32 scaled_radius;                              // 0x0a4
    u8 unknown_a8[0x4];                             // 0x0a8
    f32 collision_radius;                           // 0x0ac

    u8 unknown_0b0[0xc8];           // 0x0b0
    NUVEC collision_min;            // 0x178
    NUVEC collision_max;            // 0x184
    u8 unknown_190[0x24];           // 0x190
    NUVEC last_safe_position;       // 0x1b4
    NUVEC previous_position;        // 0x1c0
    NUVEC respawn_position;         // 0x1cc
    f32 respawn_timer;              // 0x1d8
    f32 bounds_radius;              // 0x1dc
    f32 bounds_half_height;         // 0x1e0
    u8 unknown_1e4[0x4];            // 0x1e4
    u32 collision_identity_mask[2]; // 0x1e8
    u32 collision_contact_mask[2];  // 0x1f0

    u32 motion_flags; // 0x1f8

    union { // size 0x4
        u32 flags_low;

        struct {                      // size 0x4
            u32 : 17;                 // 0x1fc:0
            u32 ignore_antinodes : 1; // 0x1fc:17
            u32 : 14;                 // 0x1fc:18
        };
    }; // 0x1fc

    u8 unknown_200[0xc];                                          // 0x200
    nuhspecial_s collision_special;                               // 0x20c
    u8 unknown_218_b[0x8];                                        // 0x218
    f32 water_height;                                             // 0x220
    u8 unknown_224[0x4];                                          // 0x224
    f32 velocity_magnitude;                                       // 0x228
    f32 horizontal_velocity_magnitude;                            // 0x22c
    f32 view_distance;                                            // 0x230
    f32 hear_distance;                                            // 0x234
    f32 max_view_height;                                          // 0x238
    f32 min_view_height;                                          // 0x23c
    f32 ai_visibility_extension;                                  // 0x240
    u8 unknown_244[0x18];                                         // 0x244
    f32 previous_animation_root_time;                             // 0x25c
    f32 previous_blend_target_root_time;                          // 0x260
    struct CHARACTERANIM_CONFIG *previous_animation_root_info;    // 0x264
    struct CHARACTERANIM_CONFIG *previous_blend_target_root_info; // 0x268
    u8 unknown_26c[0xc];                                          // 0x26c
    u16 pitch_angle;                                              // 0x278
    u8 unknown_27a[0x2];                                          // 0x27a
    u16 roll_angle;                                               // 0x27c
    i16 supporting_platform_id;                                   // 0x27e
    i8 locator_name_index;                                        // 0x280
    u8 grounded;                                                  // 0x281
    u8 unknown_282[9];                                            // 0x282
    u8 dead;                                                      // 0x28b
    u8 unknown_28c;                                               // 0x28c
    u8 object_id;                                                 // 0x28d
    u8 unknown_28e[0x4];                                          // 0x28e
    u16 ai_collision_priority;                                    // 0x292
    u16 ai_resolved_collision_priority;                           // 0x294
    u8 unknown_296[0x2];                                          // 0x296
    struct APIOBJECT *collision_link;                             // 0x298
    u8 unknown_29c[0x4];                                          // 0x29c
    u32 collision_exclusion_mask[2];                              // 0x2a0
    u64 awareness;                                                // 0x2a8
    u32 ai_area_mask[2];                                          // 0x2b0
} APIOBJECT;

typedef struct AIROW {          // size 0x34
    AIPATHINFO path_info;       // 0x00
    NUVEC position;             // 0x18
    i32 rotation;               // 0x24
    AIPATHCNX *next_connection; // 0x28
    u8 next_direction;          // 0x2c
    u8 is_alive;                // 0x2d
    u8 unknown_2e[2];           // 0x2e

    union { // size 0x4
        u32 flags;

        struct {                      // size 0x4
            u32 is_clockwise : 1;     // 0x30:0
            u32 is_turning : 1;       // 0x30:1
            u32 flags_bits_2_31 : 30; // 0x30:2
        };
    }; // 0x30
} AIROW;

void AILocatorSet_CheckLocatorsStillAssigned(AISYS *, AILOCATORSET *);

// from saga legogame/gameaiscript.cpp
static void GizActionNextLocator(AISYS *sys, AILOCATORSET *set, i32 looping, i32 finish_at_end, i32 ignore_assigned, APIOBJECT *object) {
    i32 passed_start = 0;
    i32 current;
    i32 direction;
    i32 candidate;
    AILOCATOR *locator;
    if (set == NULL || set->locator_count <= 1 || object == NULL) {
        return;
    }
    if (ignore_assigned != 0) {
        AILocatorSet_CheckLocatorsStillAssigned(sys, set);
    }
    locator = object->ai->locator;
    direction = (object->flags_low & 0x100000) == 0 ? 1 : -1;
    current = set->locator_count;
    if (locator != NULL) {
        i32 index;
        for (index = 0; index < set->locator_count; ++index) {
            if (&sys->locators[set->locator_entries[index]] == locator) {
                set->assigned[index] = 0xff;
                current = index;
                break;
            }
        }
    }
    if (current == set->locator_count) {
        current = qrand() / (0xffff / set->locator_count + 1);
    }
    candidate = current;
    for (;;) {
        i32 count = set->locator_count;
        candidate += direction;
        if (candidate >= count) {
            if (finish_at_end != 0) {
                object->ai->locator = NULL;
                return;
            }
            if (looping != 0) {
                candidate = 0;
            } else {
                direction = -1;
                object->flags_low |= 0x100000;
                candidate = count - 2;
            }
        } else if (candidate < 0) {
            if (looping != 0) {
                candidate = count - 1;
            } else {
                object->flags_low &= ~0x100000;
                candidate = 1;
                direction = 1;
            }
        }
        if (candidate == current) {
            if (looping != 0 || ++passed_start > 1) {
                break;
            }
        } else if (ignore_assigned == 0 || set->assigned[candidate] == 0xff) {
            break;
        }
    }
    object->ai->locator = &sys->locators[set->locator_entries[candidate]];
    set->assigned[candidate] = object->object_id;
}
#endif

// FUNCTION: LEGOBATMAN 0x0044d1d0
f32 Condition_GlynTest(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                       AIPACKET_s *packet, char *str, void *data) {
  return 1.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d1e0
f32 Condition_Debug(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                    AIPACKET_s *packet, char *str, void *data) {
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d1f0
f32 Condition_Active(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                     AIPACKET_s *packet, char *str, void *data) {
  // 0x13e: the packet's reset mode.
  if (packet != NULL && ((u8 *)packet)[0x13e] == 2)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d2d0
f32 Condition_PrefersBrawling(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL) {
    u32 flags = OWNER(packet)->p54->model_flags;
    if (flags & 0x80000000)
      return 1.0f;
    if (!(flags & 0x80))
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d300
f32 Condition_LocatorExist(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *data) {
  if (g_unk00960894->aiSys2bf8 != NULL && str != NULL &&
      AIPathFindLocator(g_unk00960894->aiSys2bf8, str) != NULL)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d340
f32 Condition_LocatorSetExist(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *data) {
  if (g_unk00960894->aiSys2bf8 != NULL && str != NULL &&
      AIPathFindLocatorSet(g_unk00960894->aiSys2bf8, str) != NULL)
    return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x0095ff24
extern i32 obstacle_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x00967aec
extern i32 gizspecial_gizmotype_id;

// FUNCTION: LEGOBATMAN 0x0044d380
void *Condition_ObstacleInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  return GizmoFindByName(g_unk00960894->gizmoSys2b0c, obstacle_gizmotype_id,
                         name);
}

// FUNCTION: LEGOBATMAN 0x0044d3b0
void *Condition_GizSpecialInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  return GizmoFindByName(g_unk00960894->gizmoSys2b0c, gizspecial_gizmotype_id,
                         name);
}

// FUNCTION: LEGOBATMAN 0x0044d3e0
f32 Condition_ObstacleAtStart(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL && GizmoGetOutput(g_unk00960894->gizmoSys2b0c,
                                         (GIZMO_s *)argument, 1, 1) == 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d420
f32 Condition_ObstacleAtEnd(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL && GizmoGetOutput(g_unk00960894->gizmoSys2b0c,
                                         (GIZMO_s *)argument, 0, 1) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d460
void *Condition_ObstaclePlayingInit(AISYS_s *sys, char *name,
                                    AISCRIPT_s *script) {
  GIZMO_s *gizmo =
      GizmoFindByName(g_unk00960894->gizmoSys2b0c, obstacle_gizmotype_id, name);
  return gizmo != NULL ? *(void **)gizmo : NULL;
}

struct GIZOBSTACLE_s {
  u8 pad0[0x34];
  u8 *anim;                        // 0x34, byte 0x0a bit 0: playing
  GameObject_s *triggering_object; // 0x38
  u8 pad3c[0xc8 - 0x3c];
  u32 runtime_flags; // 0xc8
};

// FUNCTION: LEGOBATMAN 0x0044d4a0
f32 Condition_ObstaclePlaying(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  GIZOBSTACLE_s *obstacle = (GIZOBSTACLE_s *)argument;
  if (obstacle != NULL && (obstacle->runtime_flags & 1) &&
      (obstacle->runtime_flags & 2) && (obstacle->anim[0xa] & 1))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d4d0
f32 Condition_ObstacleLockedShut(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str,
                                 void *argument) {
  if ((((GIZOBSTACLE_s *)argument)->runtime_flags & 0x4000) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d4f0
f32 Condition_ObstacleLockedOpen(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str,
                                 void *argument) {
  if ((((GIZOBSTACLE_s *)argument)->runtime_flags & 0x2000) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d510
void *Condition_ObstacleOpenedByPlayerInit(AISYS_s *sys, char *name,
                                           AISCRIPT_s *script) {
  GIZMO_s *gizmo =
      GizmoFindByName(g_unk00960894->gizmoSys2b0c, obstacle_gizmotype_id, name);
  return gizmo != NULL ? *(void **)gizmo : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044d550
f32 Condition_ObstacleOpenedByPlayer(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument) {
  GIZOBSTACLE_s *obstacle = (GIZOBSTACLE_s *)argument;
  if (obstacle != NULL && player != NULL &&
      obstacle->triggering_object == player)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d580
f32 Condition_ObstacleOpenedByEitherPlayer(AISYS_s *sys,
                                           AISCRIPTPROCESS_s *process,
                                           AIPACKET_s *packet, char *str,
                                           void *argument) {
  GIZOBSTACLE_s *obstacle = (GIZOBSTACLE_s *)argument;
  if (obstacle != NULL) {
    if (player != NULL && obstacle->triggering_object == player)
      return 1.0f;
    if (player2 != NULL && obstacle->triggering_object == player2)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d5c0
void *Condition_ForceInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  return GizmoFindByName(g_unk00960894->gizmoSys2b0c, force_gizmotype_id, name);
}

// FUNCTION: LEGOBATMAN 0x0044d5f0
f32 Condition_ForceAtStart(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL && GizmoGetOutput(g_unk00960894->gizmoSys2b0c,
                                         (GIZMO_s *)argument, 1, 1) == 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d630
f32 Condition_ForceAtEnd(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL && GizmoGetOutput(g_unk00960894->gizmoSys2b0c,
                                         (GIZMO_s *)argument, 0, 1) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d670
void *Condition_IsVisibleInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  return name;
}

i32 NuSpecialGetVisibilityFn(nuhspecial_s *special);
i32 NuSpecialExistsFn(nuhspecial_s *special);

// FUNCTION: LEGOBATMAN 0x0044d680
f32 Condition_IsVisible(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char *str, void *argument) {
  nuhspecial_s special = {0};
  NuSpecialFind(g_unk00960894->scn140, &special, (char *)argument, 1);
  if (NuSpecialExistsFn(&special) != 0)
    return (f32)NuSpecialGetVisibilityFn(&special);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d700
f32 Condition_MySet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                    AIPACKET_s *packet, char *str, void *data) {
  return (f32)((u8 *)process)[0xb4];
}

// FUNCTION: LEGOBATMAN 0x0044d720
void *Condition_ForcePushingInit(AISYS_s *system, char *name,
                                 AISCRIPT_s *script) {
  return name != NULL && GetNamedAPIObjectFn != NULL
             ? GetNamedAPIObjectFn(system, name)
             : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044d750
f32 Condition_ForcePushing(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL) {
    if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL ||
        (object = packet->pd0->obj) == NULL)
      return 0.0f;
  }
  if (object->b9db == 0x1b)
    return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x00967a14
extern i32 turret_gizmotype_id;

// FUNCTION: LEGOBATMAN 0x0044d7a0
void *Condition_TurretAliveInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  GIZMO_s *gizmo =
      GizmoFindByName(g_unk00960894->gizmoSys2b0c, turret_gizmotype_id, name);
  if (gizmo != NULL) {
    void *turret = *(void **)gizmo;
    if (turret != NULL)
      return turret;
  }
  return NULL;
}

struct GIZTURRET_s {
  u8 pad0[0x13a];
  u16 flags; // 0x13a, bits 4-5: dead
};

// from saga-pc legogame/gameaiscript.cpp
// FUNCTION: LEGOBATMAN 0x0044d7e0
f32 Condition_TurretAlive(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *argument) {
  GIZTURRET_s *turret = (GIZTURRET_s *)argument;
  u16 flags;
  if (turret != NULL) {
    memcpy(&flags, &turret->flags, sizeof(flags));
    if ((flags & 0x30) == 0) {
      return 1.0f;
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d800
f32 Condition_IAmAPartyCharacter(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && OWNER(packet)->b24c != -1)
    return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x0096052c
extern i32 g_unk0096052c;
// GLOBAL: LEGOBATMAN 0x00960528
extern i32 g_unk00960528;

// FUNCTION: LEGOBATMAN 0x0044f620
i32 Condition_InContextInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  if (NuStrICmp(name, "DEACTIVATED") == 0)
    return 0x17;
  if (NuStrICmp(name, "FORCEDBACK") == 0)
    return 0x22;
  if (NuStrICmp(name, "GRAB") == 0)
    return 0x38;
  if (NuStrICmp(name, "EAT") == 0)
    return 0x3f;
  if (NuStrICmp(name, "FORCEPUSHED") == 0)
    return 0x1c;
  if (NuStrICmp(name, "FORCEPUSH") == 0)
    return 0x1b;
  if (NuStrICmp(name, "GETIN") == 0)
    return 0x3c;
  if (NuStrICmp(name, "BALLOONING") == 0)
    return 0x5d;
  if (NuStrICmp(name, "STUNNED") == 0)
    return 0x5a;
  if (NuStrICmp(name, "FLOAT") == 0)
    return 0x4b;
  if (NuStrICmp(name, "GRAPPLE") == 0)
    return 0x46;
  if (NuStrICmp(name, "GRAPPLEBATARANG") == 0)
    return 0x6b;
  if (NuStrICmp(name, "GRAPPLECATCH") == 0)
    return 0x6c;
  if (NuStrICmp(name, "BIGJUMP") == 0)
    return 0x1f;
  if (NuStrICmp(name, "FLOAT") == 0)
    return 0x4b;
  if (NuStrICmp(name, "SHOOT") == 0)
    return 0xa;
  if (NuStrICmp(name, "LEDGE") == 0)
    return 0x5b;
  if (NuStrICmp(name, "ZAP") == 0)
    return 0x16;
  if (NuStrICmp(name, "ElectricZap") == 0)
    return 0x7b;
  if (NuStrICmp(name, "SpecialMove_Victim") == 0)
    return g_unk0096052c;
  if (NuStrICmp(name, "SpecialMove_Attacker") == 0)
    return g_unk00960528;
  return 0x7c;
}
// FUNCTION: LEGOBATMAN 0x0044f980
i32 Condition_InLayerInit(AISYS_s *sys, char *str, AISCRIPT_s *script) {
  if (!NuStrICmp(str, "WATER"))
    return 1;
  if (!NuStrICmp(str, "MUDKILL") || !NuStrICmp(str, "HAZARD"))
    return 6;
  return 0;
}

// from saga-pc legogame/gameaiscript.cpp
// FUNCTION: LEGOBATMAN 0x00451980
i32 Condition_SideInit(AISYS_s *sys, char *str, AISCRIPT_s *script) {
  if (str != NULL) {
    if (NuStrICmp(str, "baddy") == 0 || NuStrICmp(str, "baddie") == 0)
      return -1;
    if (NuStrICmp(str, "goody") == 0 || NuStrICmp(str, "goodie") == 0)
      return 1;
    if (NuStrICmp(str, "goodybaddy") == 0 ||
        NuStrICmp(str, "goodiebaddie") == 0)
      return 2;
  }
  return 0;
}

f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x00451da0
f32 Condition_OpponentToPlayerRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pe4 != NULL &&
      sys != NULL && ((AISysPlayer1_s *)sys)->player_1 != NULL) {
    nuvec_s difference;
    return NuVecDist(&((AISysPlayer1_s *)sys)->player_1->position,
                     &packet->pe4->pos5c, &difference);
  }
  return 1.0e9f;
}

// FUNCTION: LEGOBATMAN 0x00451e10
f32 Condition_OpponentPathPosRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str, void *data) {
  AISCRIPTPROCESS_s *ai;
  if (packet != NULL && packet->pd0 != NULL && packet->pe4 != NULL &&
      (ai = packet->pe4->ai) != NULL) {
    nuvec_s difference;
    return NuVecDist(&packet->pd0->pos5c, (nuvec_s *)((char *)ai + 0x174),
                     &difference);
  }
  return 1.0e9f;
}

// FUNCTION: LEGOBATMAN 0x00451e70
f32 Condition_OpponentRangeY(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pe4 != NULL)
    return NuFabs(packet->pe4->pos5c.y - packet->pd0->pos5c.y);
  return 1.0e9f;
}

i32 GizmoGetOutput(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 output, i32 a);
i32 GizmoGetVisibility(GIZMOSYS_s *sys, GIZMO_s *gizmo);
struct FLOWBOX *FlowBoxFindByName(struct GIZFLOW *system, char *name);

// FUNCTION: LEGOBATMAN 0x00451ec0
void *Condition_GizmoOutputInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  return name != NULL ? GizmoFindByName(g_unk00960894->gizmoSys2b0c, -1, name)
                      : NULL;
}

// FUNCTION: LEGOBATMAN 0x00451f00
f32 Condition_GizmoOutput0(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL)
    return (f32)(u32)GizmoGetOutput(g_unk00960894->gizmoSys2b0c,
                                    (GIZMO_s *)argument, 0, 1);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451f50
f32 Condition_GizmoOutput1(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL)
    return (f32)(u32)GizmoGetOutput(g_unk00960894->gizmoSys2b0c,
                                    (GIZMO_s *)argument, 1, 1);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451fa0
f32 Condition_GizmoOutput2(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL)
    return (f32)(u32)GizmoGetOutput(g_unk00960894->gizmoSys2b0c,
                                    (GIZMO_s *)argument, 2, 1);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451ff0
f32 Condition_GizmoOutput3(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL)
    return (f32)(u32)GizmoGetOutput(g_unk00960894->gizmoSys2b0c,
                                    (GIZMO_s *)argument, 3, 1);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452040
void *Condition_GizmoVisibilityInit(AISYS_s *sys, char *name,
                                    AISCRIPT_s *script) {
  return name != NULL ? GizmoFindByName(g_unk00960894->gizmoSys2b0c, -1, name)
                      : NULL;
}

// FUNCTION: LEGOBATMAN 0x00452080
f32 Condition_GizmoVisibility(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL)
    return (f32)GizmoGetVisibility(g_unk00960894->gizmoSys2b0c,
                                   (GIZMO_s *)argument);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004520c0
void *Condition_FlowBoxCompleteInit(AISYS_s *sys, char *name,
                                    AISCRIPT_s *script) {
  return name != NULL ? FlowBoxFindByName(g_unk00960894->p2b10, name) : NULL;
}

struct FLOWBOX_s {
  u8 pad0[0xa];
  u8 state_flags_low; // 0x0a
};

// FUNCTION: LEGOBATMAN 0x004520f0
f32 Condition_FlowBoxComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  FLOWBOX_s *box = (FLOWBOX_s *)argument;
  if (box != NULL)
    return (box->state_flags_low & 2) != 0 ? 1.0 : 0.0;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452120
i32 Condition_AngleAboutMyLocatorToPlayerInit(AISYS_s *sys, char *str,
                                              AISCRIPT_s *script) {
  if (str) {
    if (!NuStrICmp(str, "player1"))
      return 0;
    if (!NuStrICmp(str, "player2"))
      return 1;
    if (!NuStrICmp(str, "nearest"))
      return 2;
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00452190
f32 Condition_AngleAboutMyLocatorToPlayer(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char *str,
                                          void *data) {
#define MY_LOCATOR ((AILocator44_s *)process->locator)
  if (MY_LOCATOR != NULL && packet != NULL && packet->pd0 != NULL) {
    GameObject_s *target;
    if ((i32)data == -1)
      target = player;
    else if ((i32)data == 0)
      target = Player[0];
    else if ((i32)data == 1)
      target = Player[1];
    else if ((i32)data == 2) {
      target = player;
      if (player2 != NULL &&
          NuVecDistSqr(&player2->position, &OWNER(packet)->position, NULL) <
              NuVecDistSqr(&player->position, &OWNER(packet)->position, NULL))
        target = player2;
    } else
      return 0.0f;
    if (target != NULL) {
      i32 object_angle =
          NuAtan2D(OWNER(packet)->position.x - MY_LOCATOR->pos.x,
                   OWNER(packet)->position.z - MY_LOCATOR->pos.z);
      i32 player_angle = NuAtan2D(target->position.x - MY_LOCATOR->pos.x,
                                  target->position.z - MY_LOCATOR->pos.z);
      return NuAngSub(player_angle, object_angle) * 0.005493164f;
    }
  }
  return 0.0f;
#undef MY_LOCATOR
}

// FUNCTION: LEGOBATMAN 0x00452340
f32 Condition_AnimSpeedMul(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)
    return packet->pd0->obj->anim_speed_mul;
  return 1.0f;
}

Unk_WorldInfo5220Entry *GizmoPickup_FindByName(WORLDINFO_s *world, char *name);
i32 GizmoPickup_BeenTurnedOn(void *pickup);

// FUNCTION: LEGOBATMAN 0x00452370
void *Condition_PickupBeenTurnedOnInit(AISYS_s *sys, char *name,
                                       AISCRIPT_s *script) {
  return name != NULL ? GizmoPickup_FindByName(g_unk00960894, name) : NULL;
}

// FUNCTION: LEGOBATMAN 0x004523a0
f32 Condition_PickupBeenTurnedOn(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str,
                                 void *argument) {
  if (argument != NULL)
    return (f32)GizmoPickup_BeenTurnedOn(argument);
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x009ccb00
extern i32 radios_playing;

// FUNCTION: LEGOBATMAN 0x004523d0
f32 Condition_CanHearRadio(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *data) {
  if (radios_playing != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004523f0
f32 Condition_BeingTowed(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && (packet->pd0->obj->flags1414 & 0x1000) != 0)
    return 1.0f;
  return 0.0f;
}

// Only the fields the conditions read are evidenced.
struct GAMESAVE_s {
  u8 pad0[0xb];
  u8 music_enabled; // 0x0b
  u8 pad0c[0x77d0 - 0xc];
  struct {
    u8 pad0[0xb];
    u8 area_complete; // 0x0b
  } area_save[1];     // 0x77d0, 12 bytes each
};

// GLOBAL: LEGOBATMAN 0x009c59cc
extern GAMESAVE_s *g_unk009c59cc;

// FUNCTION: LEGOBATMAN 0x00452420
f32 Condition_MusicOn(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char *str, void *data) {
  if (g_unk009c59cc->music_enabled != 0)
    return 1.0f;
  return 0.0f;
}

void *CharIDFromName(char *name);
struct APICHARACTERMODEL *APICharacterLoaded(i32 character_id);

// FUNCTION: LEGOBATMAN 0x00452440
void *Condition_CharacterLoadedInit(AISYS_s *sys, char *argument,
                                    AISCRIPT_s *script) {
  return argument != NULL ? CharIDFromName(argument) : NULL;
}

// FUNCTION: LEGOBATMAN 0x00452460
f32 Condition_CharacterLoaded(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  if ((i32)argument > -1 && APICharacterLoaded((i32)argument) != NULL)
    return 1.0f;
  return 0.0f;
}

AREADATA *Area_FindByName(char *name, i32 *indexDest);

// FUNCTION: LEGOBATMAN 0x00452530
void *Condition_AreaCompleteInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  return name != NULL ? Area_FindByName(name, NULL) : NULL;
}

// FUNCTION: LEGOBATMAN 0x00452550
f32 Condition_AreaComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *argument) {
  AREADATA_s *area = (AREADATA_s *)argument;
  if (area != NULL && g_unk009c59cc->area_save[area->index].area_complete == 1)
    return 1.0f;
  return 0.0f;
}

// Fields of the AI process embedded at GameObject_s 0x290 (+0xe4 opponent,
// +0xe8 opponent metric) and the 0x480 flag word.
struct GameObjectAIView_s {
  u8 pad0[0x374];
  Unk_AIPacketObj *opponent; // 0x374
  f32 opponent_metric;       // 0x378
  u8 pad37c[0x480 - 0x37c];
  u32 flags480; // 0x480
};

// GLOBAL: LEGOBATMAN 0x00936468
extern i16 id_BAT;

// FUNCTION: LEGOBATMAN 0x00452590
f32 Condition_ShouldAttackOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
    GameObjectAIView_s *object = (GameObjectAIView_s *)packet->pd0->obj;
    if (object->opponent != NULL && object->opponent->obj != NULL &&
        (object->flags480 & 0x800) != 0 && object->opponent_metric < 1.0f &&
        object->opponent->obj->type15b0 == id_BAT)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452600
f32 Condition_InSwamp(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL &&
      packet->pd0->obj->b24f == 9)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452640
f32 Condition_InSameTriggerAreaAsNearestPlayer(AISYS_s *sys,
                                               AISCRIPTPROCESS_s *process,
                                               AIPACKET_s *packet, char *str,
                                               void *data) {
  f32 distance = 1.0e9f;
  GameObject_s *nearest = NULL;
  if (packet != NULL && packet->pd0 != NULL) {
    if (player != NULL) {
      distance =
          NuVecXZDistSqr(&player->position, &OWNER(packet)->position, NULL);
      nearest = player;
    }
    if (player2 != NULL &&
        NuVecXZDistSqr(&player2->position, &OWNER(packet)->position, NULL) <
            distance)
      nearest = player2;
    if (nearest != NULL && (OWNER(packet)->area_mask & nearest->area_mask) != 0)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452730
f32 Condition_NetworkGameOnGoing(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str, void *data) {
  return 0;
}

WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void *GizmoBlowUpTypeFind005dbcb0(char *name, WORLDINFO_s *world);

// FUNCTION: LEGOBATMAN 0x00452740
void *Condition_EitherPlayerSuperCarryingInit(AISYS_s *sys, char *name,
                                              AISCRIPT_s *script) {
  char *type;
  if (name != NULL && (type = NuStrIStr(name, "type=")) != NULL)
    return GizmoBlowUpTypeFind005dbcb0(type + 5, WorldInfo_CurrentlyActive());
  return NULL;
}

void *SuperCarry_CarryingType(GameObject_s *object, void *type);
i32 SuperCarry_Carrying(GameObject_s *object);

// GLOBAL: LEGOBATMAN 0x00960500
extern i32 g_unk00960500;

// FUNCTION: LEGOBATMAN 0x00452790
f32 Condition_EitherPlayerSuperCarrying(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char *str,
                                        void *data) {
  for (i32 i = 0; i < 2; i++) {
    if (Player[i] != NULL && (Player[i]->flags1fc & 0x80) &&
        (data != NULL ? (i32)SuperCarry_CarryingType(Player[i], data)
                      : SuperCarry_Carrying(Player[i])) != 0 &&
        g_unk00960500 != -1 && Player[i]->b9d9 != g_unk00960500)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452820
f32 Condition_IsContextAnimationFinished(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char *str,
                                         void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL &&
      packet->pd0->obj->f98c <= 0.0f) {
    return 1.0f;
  }
  return 0.0f;
}

f32 *ContextAnimFrame0059b3c0(void *anim, i32 context, i32 a, i32 b);

// FUNCTION: LEGOBATMAN 0x00452860
f32 Condition_ContextAnimationFrame(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
    GameObject_s *object = packet->pd0->obj;
    f32 *frame =
        ContextAnimFrame0059b3c0((char *)object + 8, object->s9d0, 1, 0);
    if (frame != NULL)
      return *frame;
  }
  return 0.0f;
}

i32 RideObject_On00663df0(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x004528b0
f32 Condition_OnRideObject(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL &&
      RideObject_On00663df0(packet->pd0->obj) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004528f0
f32 Condition_AnyPartyOnRideObject(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str, void *data) {
  for (i32 i = 0; i < 8; i++) {
    if (Player[i] != NULL && RideObject_On00663df0(Player[i]) != 0)
      return 1.0f;
  }
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x009ccafd
extern u8 g_unk009ccafd;

// FUNCTION: LEGOBATMAN 0x00452930
f32 Condition_NumberOfActiveSwords(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str, void *data) {
  return g_unk009ccafd;
}

i16 PlayerItemType_FindIndex005ee0f0(char *name);
void *PlayerItemType_Get005ee1a0(i32 index);

// FUNCTION: LEGOBATMAN 0x00452950
void *Condition_IsCarryingPlayerItemInit(AISYS_s *sys, char *name,
                                         AISCRIPT_s *script) {
  if (name != NULL) {
    i32 index = PlayerItemType_FindIndex005ee0f0(name);
    if (index != -1)
      return PlayerItemType_Get005ee1a0(index);
  }
  return NULL;
}

static inline GameObject_s *ApiObj(Unk_AIPacketObj *api) {
  if (api != NULL)
    return api->obj;
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00452980
f32 Condition_IsCarryingPlayerItem(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && ApiObj(packet->pd0) != NULL) {
    // 0xb18: list of carried player items, item type at node + 8.
    NULISTHDR *items = (NULISTHDR *)((char *)ApiObj(packet->pd0) + 0xb18);
    NULISTLNK *node = NuListGetHead(items);
    while (node != NULL) {
      if (data == NULL || data == ((void **)node)[2])
        return 1.0f;
      node = NuListGetNext(items, node);
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004529f0
f32 Condition_IAmWoozy(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                       AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL &&
      (packet->pd0->obj->flags1418 & 0x20000) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452a30
f32 Condition_ImAGirl(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)
    return (f32)((packet->pd0->obj->flags1414 >> 14) & 1);
  return 0.0f;
}

struct AIPATHNODE_s {
  u8 pad0[0x10];
  u8 index; // 0x10
  u8 pad11[0x5c - 0x11];
};

struct AIPATHSET_s {
  u8 pad0[0x7c];
  AIPATHNODE_s *nodes; // 0x7c
  u8 pad80[4];
  i8 **reachable; // 0x84, [from][to] != -1 when a route exists
};

struct AIPATHFIND_s {
  u8 pad0[8];
  AIPATHSET_s *set; // 0x08
};

// AISYS_s is opaque here; only the path finder is evidenced.
struct AISysPathFind_s {
  u8 pad0[0x21c];
  AIPATHFIND_s *pathfind; // 0x21c
};

AIPATHNODE_s *AIPathFindNode(AISYS_s *sys, AIPATHSET_s *set, char *name);

// FUNCTION: LEGOBATMAN 0x00452a80
void *Condition_CanGetToNodeInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  AIPATHNODE_s *node;
  if (sys != NULL && ((AISysPathFind_s *)sys)->pathfind != NULL &&
      ((AISysPathFind_s *)sys)->pathfind->set != NULL &&
      (node = AIPathFindNode(sys, ((AISysPathFind_s *)sys)->pathfind->set,
                             name)) != NULL)
    return (void *)(node - ((AISysPathFind_s *)sys)->pathfind->set->nodes);
  return (void *)-1;
}

// FUNCTION: LEGOBATMAN 0x00452af0
f32 Condition_CanGetToNode(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *data) {
  i32 target = (i32)data;
  if (target >= 0 && packet != NULL && packet->path_node != NULL &&
      packet->path_set == ((AISysPathFind_s *)sys)->pathfind->set) {
    i32 from = packet->path_node->index;
    if (target == from)
      return 1.0f;
    if (packet->path_set->reachable[from][target] != -1)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452b60
f32 Condition_PlayerCanGetToNode(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str, void *data) {
  // The object's AI packet sits at 0x290.
#define PLAYER_PACKET ((AIPACKET_s *)((char *)player + 0x290))
  i32 target = (i32)data;
  if (target >= 0 && player != NULL && PLAYER_PACKET->path_node != NULL &&
      PLAYER_PACKET->path_set == ((AISysPathFind_s *)sys)->pathfind->set) {
    if (target == PLAYER_PACKET->path_node->index)
      return 1.0f;
    if (PLAYER_PACKET->path_set
            ->reachable[PLAYER_PACKET->path_node->index][target] != -1)
      return 1.0f;
  }
  return 0.0f;
#undef PLAYER_PACKET
}

// FUNCTION: LEGOBATMAN 0x00452bd0
f32 Condition_GotCnxCapability(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && data != NULL &&
      (packet->cnx_capabilities & (u32)data) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452c70
f32 Condition_HasAbility(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
    GameObject_s *obj = packet->pd0->obj;
    if (obj != NULL) {
      if (!NuStrICmp(str, "Hazard") &&
          (obj->p54->p24->flags13c & 0x4000000) != 0)
        return 1.0f;
      if (!NuStrICmp(str, "Security") &&
          (obj->p54->p24->flags13c & 0x2000000) != 0)
        return 1.0f;
      if (!NuStrICmp(str, "HighJump") &&
          (obj->p54->p24->flags13c & 0x400000) != 0)
        return 1.0f;
      if (!NuStrICmp(str, "Glide") && (obj->p54->p24->flags144 & 0x40000) != 0)
        return 1.0f;
    }
  }
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x009c5fc8
extern nuvec_s g_unk009c5fc8; // alert position
// GLOBAL: LEGOBATMAN 0x009c5ffc
extern f32 g_unk009c5ffc; // alert timer

// FUNCTION: LEGOBATMAN 0x00452d70
f32 Condition_AlertRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *data) {
  f32 range = 1.0e9f;
  if (packet != NULL && packet->pd0 != NULL && sys != NULL &&
      g_unk009c5ffc > 0.0f)
    range = NuVecDist(&g_unk009c5fc8, &packet->pd0->pos5c, NULL);
  return range;
}

void *AIPathFindLocatorSet(AISYS_s *sys, char *name);

// FUNCTION: LEGOBATMAN 0x00452de0
void *Condition_LocatorSetIsInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  return name != NULL ? AIPathFindLocatorSet(g_unk00960894->aiSys2bf8, name)
                      : NULL;
}

// FUNCTION: LEGOBATMAN 0x00452e10
f32 Condition_LocatorSetIs(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *data) {
  // 0xac: the process's current locator set.
  if (data != NULL && ((void **)process)[0xac / 4] == data)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452e80
f32 Condition_OpponentInSpecialMove(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pe4 != NULL && packet->pe4->obj->b9db == 0x30)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452eb0
f32 Condition_IAmInSpecialMove(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL) {
    GameObject_s *obj = packet->pd0->obj;
    if (obj->b9db == 0x30 || obj->b9db == 0x74)
      return 1.0f;
  }
  return 0.0f;
}

extern nuvec_s v001;

// FUNCTION: LEGOBATMAN 0x00452ee0
f32 Condition_OpponentAngle(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pe4 != NULL) {
    GameObject_s *obj = packet->pd0->obj;
    GameObject_s *opponent = packet->pe4->obj;
    nuvec_s v[2]; // facing, to opponent: two named locals swap frame slots
    NuVecRotateY(&v[0], &v001, obj->u246);
    NuVecSub(&v[1], &opponent->v80, &obj->v80);
    v[1].y = 0.0f;
    NuVecNorm(&v[1], &v[1]);
    return NuVecDot(&v[0], &v[1]);
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452f90
f32 Condition_OpponentIsAVehicle(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pe4 != NULL && packet->pe4->obj != NULL &&
      (packet->pe4->character->model_flags & 0x2000) != 0)
    return 1.0f;
  return 0.0f;
}

AIAREA_s *AISysFindArea(AISYS_s *sys, char *name);

// FUNCTION: LEGOBATMAN 0x00452fd0
void *Condition_NeutralInTriggerAreaInit(AISYS_s *sys, char *name,
                                         AISCRIPT_s *script) {
  return name != NULL ? AISysFindArea(sys, name) : NULL;
}

// FUNCTION: LEGOBATMAN 0x00452ff0
f32 Condition_NeutralInTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str, void *data) {
  // 0xa4: the process's current trigger area.
  AIAREA_s *area =
      data != NULL ? (AIAREA_s *)data : ((AIAREA_s **)process)[0xa4 / 4];
  if (area != NULL) {
    GameObject_s *obj = Obj;
    for (i32 index = 0; index < HIGHGAMEOBJECT; index++, obj++) {
      if ((obj->flags1fc & 1) && (obj->flags1fc & 0x1000) && obj->b257 == 0 &&
          !(obj->flags1fc & 0x80) && (obj->flags1f8 & 4) &&
          (obj->area_mask & (1 << (area - area->owner->areas))) != 0)
        return 1.0f;
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044fc70
f32 Condition_Player2Active(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *data) {
  if (player2 != NULL)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044fc90
void *Condition_NumBaddiesInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0044fca0
f32 Condition_NumBaddies(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *data) {
  i32 count = 0;
  GameObject_s *object = Obj;
  for (i32 i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
    if ((object->flags1fc & 1) && (object->flags1fc & 0x1000) &&
        (object->flags1f8 & 1))
      ++count;
  }
  return (f32)count;
}

// FUNCTION: LEGOBATMAN 0x0044fd00
void *Condition_NumForceObjectsInit(AISYS_s *system, char *name,
                                    AISCRIPT_s *script) {
  i32 flags = 0;
  if (name != NULL && system != NULL) {
    if (NuStrIStr(name, "throwable") != NULL)
      flags = 1;
    if (NuStrIStr(name, "inrange") != NULL)
      flags |= 2;
  }
  return (void *)flags;
}

struct LEVELDATA_s {
  u8 pad0[0x40];
  char name[0x22]; // 0x40
  i16 idx;         // 0x62
  u8 pad64[0x150 - 0x64];
};

// GLOBAL: LEGOBATMAN 0x00aca894
extern LEVELDATA_s *LDataList;
// GLOBAL: LEGOBATMAN 0x00aca8a4
extern i32 LEVELCOUNT;
// GLOBAL: LEGOBATMAN 0x00aca898
extern LEVELDATA_s *LastLData;

// FUNCTION: LEGOBATMAN 0x0044fd70
void *Condition_BeenToLevelInit(AISYS_s *system, char *arg,
                                AISCRIPT_s *script) {
  if (arg != NULL && system != NULL && g_unk00960894->area != NULL) {
    for (i32 area_level = 0; area_level < g_unk00960894->area->level_count;
         ++area_level) {
      if (NuStrICmp(arg,
                    LDataList[g_unk00960894->area->levels[area_level]].name) ==
          0)
        return (void *)area_level;
    }
  }
  return (void *)-1;
}

// GLOBAL: LEGOBATMAN 0x009ca958
extern u8 *LevelProgressData;

// FUNCTION: LEGOBATMAN 0x0044fe20
f32 Condition_BeenToLevel(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *void_arg) {
  i32 area_level = (i32)void_arg;
  if (area_level != -1)
    return (f32)(*(u32 *)(LevelProgressData + area_level * 0x2e90 + 0x2800) &
                 1);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044fe70
void *Condition_LastLevelInit(AISYS_s *system, char *name, AISCRIPT_s *script) {
  if (name != NULL && system != NULL && g_unk00960894->area != NULL) {
    for (i32 index = 0; index < LEVELCOUNT; ++index) {
      if (NuStrICmp(name, LDataList[index].name) == 0)
        return (void *)index;
    }
  }
  return (void *)-1;
}

// FUNCTION: LEGOBATMAN 0x0044fef0
f32 Condition_LastLevel(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char *str, void *argument) {
  if (LastLData != NULL && LastLData->idx == (i32)argument)
    return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x00ad210c
extern GIZAIMESSAGESYS_s *gizaimessagesys;

// from saga-pc legogame/gameaiscript.cpp
// FUNCTION: LEGOBATMAN 0x0044ff10
void *Condition_MessageInit(AISYS_s *system, char *name, AISCRIPT_s *script) {
  void *message = NULL;
  if (name != NULL && system != NULL && gizaimessagesys != NULL) {
    message = CheckGizAIMessage(gizaimessagesys, name, NULL);
  }
  return message;
}

// FUNCTION: LEGOBATMAN 0x0044ff50
f32 Condition_Message(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL)
    return ((f32 *)argument)[0x28 / 4];
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044ff70
void *Condition_ScriptParamInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  if (name != NULL) {
    for (i32 index = 0; index < 4; ++index) {
      if (script->params[index].name != NULL &&
          NuStrICmp(script->params[index].name, name) == 0)
        return (void *)index;
    }
    return (void *)NuAToI(name);
  }
  return (void *)-1;
}

// FUNCTION: LEGOBATMAN 0x0044ffd0
f32 Condition_ScriptParam(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *argument) {
  i32 index = (i32)argument;
  if (index >= 0)
    return process->params[index];
  return 0.0f;
}

i32 NuSpecialExistsFn(nuhspecial_s *special);
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *special);

// FUNCTION: LEGOBATMAN 0x0044fff0
void *Condition_AnimationFinishedInit(AISYS_s *sys, char *name,
                                      AISCRIPT_s *script) {
  nuhspecial_s special;
  NuSpecialFind(g_unk00960894->scn140, &special, name, 1);
  return NuSpecialExistsFn(&special) != 0 ? NuSpecialGetInstAnim(&special)
                                          : NULL;
}

float NuAnimEndFrameOld(void *data);

// FUNCTION: LEGOBATMAN 0x00450050
f32 Condition_AnimationFinished(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *argument) {
  nuinstanim_s *animation = (nuinstanim_s *)argument;
  if (animation != NULL && !(animation->flags50 & 1)) {
    void *data =
        g_unk00960894->scn140->instance_animation_data[animation->anim_ix];
    if (data != NULL && animation->ltime >= NuAnimEndFrameOld(data))
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004500c0
void *Condition_RigidAnimFrameInit(AISYS_s *sys, char *name,
                                   AISCRIPT_s *script) {
  nuhspecial_s special;
  NuSpecialFind(g_unk00960894->scn140, &special, name, 1);
  return NuSpecialExistsFn(&special) != 0 ? NuSpecialGetInstAnim(&special)
                                          : NULL;
}

// FUNCTION: LEGOBATMAN 0x00450120
f32 Condition_RigidAnimFrame(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument) {
  nuinstanim_s *animation = (nuinstanim_s *)argument;
  if (animation != NULL)
    return animation->ltime;
  return 1.0f;
}

void *CutScene_Find(void *cutscene_sys, char *name);
i32 instNuGCutSceneIsFinished(void *instance);

struct CUTINFO_s {
  u8 pad0[4];
  u8 *instance; // 0x04, byte 0x88 bit 1: started
};

// FUNCTION: LEGOBATMAN 0x00450140
void *Condition_CutSceneStartedInit(AISYS_s *sys, char *name,
                                    AISCRIPT_s *script) {
  return CutScene_Find(g_unk00960894->cutscene_sys, name);
}

// FUNCTION: LEGOBATMAN 0x00450170
f32 Condition_CutSceneStarted(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  CUTINFO_s *cut = (CUTINFO_s *)argument;
  if (cut != NULL && cut->instance != NULL && (cut->instance[0x88] & 2) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004501a0
void *Condition_CutSceneFinishedInit(AISYS_s *sys, char *name,
                                     AISCRIPT_s *script) {
  return CutScene_Find(g_unk00960894->cutscene_sys, name);
}

// FUNCTION: LEGOBATMAN 0x004501d0
f32 Condition_CutSceneFinished(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *argument) {
  CUTINFO_s *cut = (CUTINFO_s *)argument;
  if (cut != NULL && cut->instance != NULL &&
      instNuGCutSceneIsFinished(cut->instance) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450200
void *Condition_CutSceneExistsInit(AISYS_s *sys, char *name,
                                   AISCRIPT_s *script) {
  return CutScene_Find(g_unk00960894->cutscene_sys, name);
}

// FUNCTION: LEGOBATMAN 0x00450230
f32 Condition_CutSceneExists(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450240
void *Condition_CutScenePlayingInit(AISYS_s *sys, char *name,
                                    AISCRIPT_s *script) {
  return CutScene_Find(g_unk00960894->cutscene_sys, name);
}

// FUNCTION: LEGOBATMAN 0x00450270
f32 Condition_CutScenePlaying(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  return 0.0f;
}

struct SOCK184_s {
  u8 pad0[0x184];
};

struct SOCKSYS_s {
  SOCK184_s *sock; // 0x00
};

void *FindSock(SOCKSYS_s *sys, char *name);

// FUNCTION: LEGOBATMAN 0x00450280
void *Condition_PlayerInSockInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  return FindSock(g_unk00960894->sock_sys, name);
}

// FUNCTION: LEGOBATMAN 0x004502b0
f32 Condition_PlayerInSock(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL && g_unk00960894->sock_sys != NULL &&
      &g_unk00960894->sock_sys->sock[player->sock_id] == argument)
    return 1.0f;
  return 0.0f;
}

f32 MidDistanceFromSockStart(struct SOCKSYS_s *sys, u8 *pos);

// FUNCTION: LEGOBATMAN 0x00450300
f32 Condition_SockDistanceToPlayer(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && player != NULL) {
    GameObject_s *obj = packet->pd0->obj;
    if (player->sock_id != -1 && player->sock_id == obj->sock_id)
      return MidDistanceFromSockStart(g_unk00960894->sock_sys,
                                      &player->sock_pos870) -
             MidDistanceFromSockStart(g_unk00960894->sock_sys,
                                      &obj->sock_pos870);
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004503b0
f32 Condition_SockDistanceToOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pe4 != NULL) {
    GameObject_s *obj = packet->pd0->obj;
    GameObject_s *opponent = packet->pe4->obj;
    if (obj != NULL && opponent != NULL && opponent->sock_id != -1 &&
        opponent->sock_id == obj->sock_id)
      return MidDistanceFromSockStart(g_unk00960894->sock_sys,
                                      &opponent->sock_pos870) -
             MidDistanceFromSockStart(g_unk00960894->sock_sys,
                                      &obj->sock_pos870);
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450470
f32 Condition_SockXDistanceToPlayer(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str, void *data) {
  nuvec_s player_offset;
  nuvec_s object_offset;
  if (packet != NULL && packet->pd0 != NULL && player != NULL) {
    GameObject_s *obj = packet->pd0->obj;
    if (player->sock_id != -1 && player->sock_id == obj->sock_id) {
      NuVecSub(&player_offset, &player->position, &player->sock_mid);
      NuVecRotateY(&player_offset, &player_offset, -player->sock_mid_rot_y);
      NuVecSub(&object_offset, &obj->position, &obj->sock_mid);
      NuVecRotateY(&object_offset, &object_offset, -obj->sock_mid_rot_y);
      return player_offset.x - object_offset.x;
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450560
f32 Condition_PlayerDistanceAlongSock(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char *str,
                                      void *data) {
  if (player != NULL)
    return player->sock_distance;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450580
f32 Condition_FurthestPlayerDistanceAlongSock(AISYS_s *sys,
                                              AISCRIPTPROCESS_s *process,
                                              AIPACKET_s *packet, char *str,
                                              void *data) {
  if (player != NULL) {
    if (player2 != NULL && player2->sock_distance > player->sock_distance)
      return player2->sock_distance;
    return player->sock_distance;
  }
  return 0.0f;
}

static inline i32 MovementSplineDone(GameObject_s *object) {
  if (object->movement_spline == NULL)
    return 1;
  if (object->movement_spline_finished == 0)
    return 0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004505d0
f32 Condition_FinishedSpline(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
    if (MovementSplineDone(packet->pd0->obj))
      return 1.0f;
    return 0.0f;
  }
  return -1.0f;
}

i32 Hint_CurrentId(void);
i32 Hint_Available(i32 id);
i32 Hint_Complete(i32 id);

// FUNCTION: LEGOBATMAN 0x00450620
f32 Condition_CurrentHintId(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *data) {
  return Hint_CurrentId();
}

// FUNCTION: LEGOBATMAN 0x00450640
void *Condition_HintAvailableInit(AISYS_s *sys, char *argument,
                                  AISCRIPT_s *script) {
  return argument != NULL ? (void *)NuAToI(argument) : NULL;
}

// FUNCTION: LEGOBATMAN 0x00450660
f32 Condition_HintAvailable(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL && Hint_Available((i32)argument) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450690
f32 Condition_HintComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL && Hint_Complete((i32)argument) != 0)
    return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x00ab0894
extern i32 FreePlay;

// FUNCTION: LEGOBATMAN 0x004506c0
f32 Condition_Freeplay(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                       AIPACKET_s *packet, char *str, void *data) {
  return (f32)FreePlay;
}

struct MISSIONDATA *Mission_Active(struct MISSIONSYS *ms);

// FUNCTION: LEGOBATMAN 0x004506d0
f32 Condition_MissionMode(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *data) {
  if (Mission_Active(NULL) != NULL)
    return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x00acd7f8
extern u8 *MissionSys;

// FUNCTION: LEGOBATMAN 0x004506f0
f32 Condition_MissionWon(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *data) {
  if (MissionSys != NULL && MissionSys[0x1d] == 2)
    return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x00ab084c
extern i32 ChallengeMode;

// FUNCTION: LEGOBATMAN 0x00450710
f32 Condition_ChallengeMode(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *data) {
  if (ChallengeMode != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450730
f32 Condition_PSP(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                  char *str, void *data) {
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450740
f32 Condition_PS2(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                  char *str, void *data) {
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450750
f32 Condition_BoltsDontGetDeflectedBack(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char *str,
                                        void *data) {
  if (packet != NULL && packet->pd0 != NULL &&
      (((u8 *)packet->pd0->obj)[0x1410] & 0x80) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450780
f32 Condition_CheatProgress(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *data) {
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450790
f32 Condition_BigJumpComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj->b9db == 0x1f)
    return 0.0f;
  return 1.0f;
}

// FUNCTION: LEGOBATMAN 0x004507c0
void *Condition_RespawnLocatorIsInit(AISYS_s *sys, char *name,
                                     AISCRIPT_s *script) {
  return name != NULL ? AIPathFindLocator(sys, name) : NULL;
}

// FUNCTION: LEGOBATMAN 0x004507e0
f32 Condition_RespawnLocatorIs(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *argument) {
  // 0x1b4: the packet's respawn locator.
  if (argument != NULL && packet != NULL &&
      ((void **)packet)[0x1b4 / 4] == argument)
    return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x009c5828
extern i32 MiniCutCam;
// GLOBAL: LEGOBATMAN 0x00acb114
extern void *ObstacleCamSpl;

// FUNCTION: LEGOBATMAN 0x00450810
f32 Condition_InMiniCut(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char *arg, void *data) {
  if (data != NULL) {
    if (((u8 *)data)[0x18] >= 3)
      return 1.0f;
  } else if (MiniCutCam != 0 || (arg != NULL && ObstacleCamSpl != NULL)) {
    return 1.0f;
  }
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x009c600c
extern f32 drop_back_in_timer;
// GLOBAL: LEGOBATMAN 0x009c5fe4
extern i32 party_under_cover;
// GLOBAL: LEGOBATMAN 0x009c5b48
extern i32 nbaddies_can_see_players;

// FUNCTION: LEGOBATMAN 0x004509a0
f32 Condition_DropBackInTimer(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *data) {
  return drop_back_in_timer;
}

// FUNCTION: LEGOBATMAN 0x004509b0
f32 Condition_PartyUnderCover(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *data) {
  if (party_under_cover != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004509d0
f32 Condition_NumBaddiesThatCanSeePlayers(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char *str,
                                          void *data) {
  return (f32)nbaddies_can_see_players;
}

// FUNCTION: LEGOBATMAN 0x00450ab0
f32 Condition_PartyContainsDroids(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str, void *data) {
  for (i32 index = 0; index < 8; ++index) {
    GameObject_s *object = Player[index];
    if (object != NULL && (object->flags1fc & 1) &&
        (object->flags1fc & 0x1000) &&
        (*(u32 *)((u8 *)object + 0x1410) & 0x10000000) == 0 &&
        (object->p54->model_flags & 0x10) != 0)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450b10
f32 Condition_CannotReachDestination(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *data) {
  // 0x1f0: packet runtime flags.
  if (packet != NULL && (((u32 *)packet)[0x1f0 / 4] & 0x400000) != 0)
    return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x0095fe74
extern i32 spinner_gizmotype_id;

// FUNCTION: LEGOBATMAN 0x00450b30
void *Condition_EitherPlayerPushingSpinnerInit(AISYS_s *sys, char *name,
                                               AISCRIPT_s *script) {
  return GizmoFindByName(g_unk00960894->gizmoSys2b0c, spinner_gizmotype_id,
                         name);
}

// FUNCTION: LEGOBATMAN 0x00450b60
f32 Condition_EitherPlayerPushingSpinner(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char *str,
                                         void *argument) {
  void *spinner = *(void **)argument;
  if (spinner != NULL) {
    if (player != NULL && player->b9db == 0x28 &&
        (void *)player->techno == spinner)
      return 1.0f;
    if (player2 != NULL && player2->b9db == 0x28 &&
        (void *)player2->techno == spinner)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450c00
f32 Condition_CharacterRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (packet != NULL && packet->pd0 != NULL && object != NULL) {
    nuvec_s difference;
    return NuVecDist(&object->position, &packet->pd0->pos5c, &difference);
  }
  return 1.0e9f;
}

// FUNCTION: LEGOBATMAN 0x00450c50
f32 Condition_BeenSpawned(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *data) {
  // 0x138: the packet's spawn slot, -1 when not spawned.
  if (packet != NULL && packet->pd0 != NULL && OWNER(packet)->b24c == -1 &&
      ((u8 *)packet)[0x138] == 0xff)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450c90
void *Condition_TakeOverTargetInTriggerAreaInit(AISYS_s *sys, char *name,
                                                AISCRIPT_s *script) {
  return name != NULL ? AISysFindArea(sys, name) : NULL;
}

// FUNCTION: LEGOBATMAN 0x00450e20
void *Condition_AnyPartyInTriggerAreaInit(AISYS_s *sys, char *name,
                                          AISCRIPT_s *script) {
  return name != NULL ? AISysFindArea(sys, name) : NULL;
}

// FUNCTION: LEGOBATMAN 0x00450ed0
void *Condition_AllPartyInTriggerAreaInit(AISYS_s *sys, char *name,
                                          AISCRIPT_s *script) {
  return name != NULL ? AISysFindArea(sys, name) : NULL;
}

// FUNCTION: LEGOBATMAN 0x004512b0
f32 Condition_BeenTakenOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL && packet->pd0 != NULL)
    object = packet->pd0->obj;
  if (object != NULL && object->p1158 != NULL && object->b9db == 0x3b)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451340
f32 Condition_OnSpeederBike(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *data) {
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451390
f32 Condition_UnderPlayerControl(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str,
                                 void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object != NULL && (object->flags1fc & 0x80) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004513f0
f32 Condition_CharacterExists(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL)
    return 1.0f;
  return 0.0f;
}

struct CDATA48_s {
  u8 pad0[0xc];
  char *file; // 0x0c
  u8 pad10[0x48 - 0x10];
};

// GLOBAL: LEGOBATMAN 0x00acb81c
extern CDATA48_s *CDataList;
// GLOBAL: LEGOBATMAN 0x00acb820
extern i32 CHARCOUNT;

// FUNCTION: LEGOBATMAN 0x00451400
void *Condition_CharacterTypeExistsInit(AISYS_s *system, char *name,
                                        AISCRIPT_s *script) {
  if (name != NULL && system != NULL) {
    for (i32 index = 0; index < CHARCOUNT; ++index) {
      if (NuStrICmp(CDataList[index].file, name) == 0)
        return (void *)index;
    }
  }
  return (void *)-1;
}

i32 Hub_GetRandomCharType(void);

// FUNCTION: LEGOBATMAN 0x00451470
f32 Condition_CharacterTypeExists(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str, void *data) {
  i32 i;
  if (!NuStrICmp(str, "RandomMap"))
    return Hub_GetRandomCharType() > -1 ? 0.0f : 1.0f;
  if ((i32)data < 0)
    return 0.0f;
  for (i = 0; i < HIGHGAMEOBJECT; i++)
    if (Obj[i].type15b0 == (i32)data)
      return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x00960048
extern i32 g_unk00960048;
// GLOBAL: LEGOBATMAN 0x00960a3c
extern i32 g_unk00960a3c;
// GLOBAL: LEGOBATMAN 0x009656d8
extern i32 g_unk009656d8;
extern i32 blowup_gizmotype_id;

i32 GizForce_Complete(GIZFORCE_s *force);
i32 GizForce_AnimComplete(GIZFORCE_s *force);

// FUNCTION: LEGOBATMAN 0x0044e480
void *Condition_LeverActiveInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  void *lever = NULL;
  if (name != NULL) {
    GIZMO_s *gizmo =
        GizmoFindByName(g_unk00960894->gizmoSys2b0c, g_unk00960048, name);
    if (gizmo != NULL && *(void **)gizmo != NULL)
      lever = *(void **)gizmo;
  }
  return lever;
}

// FUNCTION: LEGOBATMAN 0x0044e4d0
f32 Condition_LeverActive(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL && (((u8 *)argument)[0x94] & 0x80))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e4f0
f32 Condition_EitherPlayerWearingHelmet(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char *str,
                                        void *argument) {
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e500
void *Condition_ForceCompleteInit(AISYS_s *sys, char *name,
                                  AISCRIPT_s *script) {
  GIZMO_s *gizmo =
      GizmoFindByName(g_unk00960894->gizmoSys2b0c, force_gizmotype_id, name);
  return gizmo != NULL ? *(void **)gizmo : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044e540
f32 Condition_ForceComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL && GizForce_Complete((GIZFORCE_s *)argument) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e570
f32 Condition_ForceFinished(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL && GizForce_AnimComplete((GIZFORCE_s *)argument) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e5a0
void *Condition_BuildItCompleteInit(AISYS_s *sys, char *name,
                                    AISCRIPT_s *script) {
  return GizmoFindByName(g_unk00960894->gizmoSys2b0c, g_unk00960a3c, name);
}

// FUNCTION: LEGOBATMAN 0x0044e5d0
f32 Condition_BuildItComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL) {
    u8 *build = *(u8 **)argument;
    if (build != NULL && build[0x71] == 2)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e5f0
void *Condition_DigCompleteInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  return GizmoFindByName(g_unk00960894->gizmoSys2b0c, g_unk009656d8, name);
}

// FUNCTION: LEGOBATMAN 0x0044e620
f32 Condition_DigComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL) {
    u8 *dig = *(u8 **)argument;
    if (dig != NULL && *(i16 *)(dig + 0x70) == 1)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e650
void *Condition_BlowupInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  return GizmoFindByName(g_unk00960894->gizmoSys2b0c, blowup_gizmotype_id,
                         name);
}

// FUNCTION: LEGOBATMAN 0x0044e680
f32 Condition_BlowupBlownup(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL && GizmoGetOutput(g_unk00960894->gizmoSys2b0c,
                                         (GIZMO_s *)argument, 0, 1) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e6c0
void *Condition_BlowupBeenPickedUpInit(AISYS_s *sys, char *name,
                                       AISCRIPT_s *script) {
  GIZMO_s *gizmo =
      GizmoFindByName(g_unk00960894->gizmoSys2b0c, blowup_gizmotype_id, name);
  return gizmo != NULL ? *(void **)gizmo : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044e700
f32 Condition_BlowupBeenPickedUp(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str,
                                 void *argument) {
  if (argument != NULL && (((u8 *)argument)[0x122] & 1))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e720
void *Condition_IsAliveInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
  return arg != NULL && GetNamedAPIObjectFn != NULL
             ? GetNamedAPIObjectFn(sys, arg)
             : NULL;
}

struct AIGroupUnk_s {
  u8 pad0[7];
  u8 count; // 0x07
  u8 pad8[0xc - 8];
  GameObject_s *members[1]; // 0x0c
};

struct IsAliveAIUnk_s {
  u8 pad0[0x144];
  AIGroupUnk_s *group; // 0x144
};

struct IsAliveObjUnk_s {
  u8 pad0[4];
  IsAliveAIUnk_s *ai; // 0x04
};

// FUNCTION: LEGOBATMAN 0x0044e750
f32 Condition_IsAlive(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char *str, void *argument) {
  IsAliveObjUnk_s *object = (IsAliveObjUnk_s *)argument;
  GameObject_s *member;
  i32 index;
  i32 count;
  if (object != NULL) {
    if (object->ai->group != NULL) {
      count = object->ai->group->count;
      for (index = 0; index < count; ++index) {
        if (object->ai->group->members[index] != NULL &&
            (object->ai->group->members[index]->flags1fc & 1) != 0 &&
            (object->ai->group->members[index]->flags1fc & 0x1000) != 0 &&
            object->ai->group->members[index]->b257 == 0) {
          return 1.0f;
        }
      }
    } else {
      member = (GameObject_s *)object;
      if ((member->flags1fc & 0x1000) != 0 && member->b257 == 0) {
        return 1.0f;
      }
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e7e0
void *Condition_AIOverrideControlInit(AISYS_s *sys, char *arg,
                                      AISCRIPT_s *script) {
  return arg != NULL && GetNamedAPIObjectFn != NULL
             ? GetNamedAPIObjectFn(sys, arg)
             : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044e810
f32 Condition_AIOverrideControl(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL) {
    if (packet == NULL || (object = (GameObject_s *)packet->pd0) == NULL)
      return 0.0f;
  }
  if (object->flags1fc & 0x100)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e850
void *Condition_IsOnScreenInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
  return arg != NULL && GetNamedAPIObjectFn != NULL
             ? GetNamedAPIObjectFn(sys, arg)
             : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044e880
f32 Condition_IsOnScreen(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *argument) {
  u8 *object = (u8 *)argument;
  if (object == NULL) {
    if (packet == NULL || (object = (u8 *)packet->pd0) == NULL)
      return 0.0f;
  }
  // 0x254: the model's draw result.
  if (object[0x254] != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e8f0
f32 Condition_OffScreenTimer(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL) {
    object = packet != NULL && packet->pd0 != NULL ? packet->pd0->obj : NULL;
  }
  if (object != NULL)
    return *(f32 *)((u8 *)object + 0x1438);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e930
f32 Condition_PlayerOnGround(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument) {
  if (player != NULL &&
      (((u8 *)player)[0x24d] != 0 || ((u8 *)player)[0x24e] != 0))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e960
f32 Condition_OnGround(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                       AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pd0 != NULL) {
    u8 *object = (u8 *)packet->pd0->obj;
    if (object != NULL && (object[0x24d] != 0 || object[0x24e] != 0))
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e9a0
f32 Condition_InMud(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                    AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pd0 != NULL) {
    GameObject_s *object = packet->pd0->obj;
    if (object != NULL && object->b24f == 6)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044ea70
f32 Condition_BeenAlerted(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pd0 != NULL) {
    GameObject_s *object = packet->pd0->obj;
    // 0x13d8: alert target.
    if (object != NULL && *(void **)((u8 *)object + 0x13d8) != NULL)
      return 1.0f;
  }
  return 0.0f;
}

static inline f32 NuFmin(f32 a, f32 b) { return a < b ? a : b; }

// FUNCTION: LEGOBATMAN 0x0044ec20
f32 Condition_EitherPlayerLocatorRangeXZ(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char *str,
                                         void *data) {
  nuvec_s difference;
  AILocator44_s *locator = (AILocator44_s *)data;
  if (locator == NULL && process != NULL)
    locator = (AILocator44_s *)process->locator;
  if (locator != NULL) {
    f32 first = 1.0e9f;
    f32 second = 1.0e9f;
    if (player != NULL)
      first = NuVecXZDist(&player->position, &locator->pos, &difference);
    if (player2 != NULL)
      second = NuVecXZDist(&player2->position, &locator->pos, &difference);
    return NuFmin(first, second);
  }
  return 1.0e9f;
}

// FUNCTION: LEGOBATMAN 0x0044ec00
void *Condition_LocatorRangeInit(AISYS_s *sys, char *arg, AISCRIPT_s *script) {
  return arg != NULL ? AIPathFindLocator(sys, arg) : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044ea10
f32 Condition_PlayerOnElephantInWater(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char *str,
                                      void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL) {
    if (packet->pd0 == NULL || (object = packet->pd0->obj) == NULL)
      return 0.0f;
  }
  GameObject_s *rider = object->p1158;
  if (rider != NULL && object->b9db == 0x3b &&
      *(i16 *)((u8 *)rider + 0x15b0) == 0x2c && rider->b24f == 1)
    return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x009f78f4
extern void *CurTerr;

i32 NuSpecialGetInstanceix(nuhspecial_s *special);
extern "C" i32 FindPlatInst(i32 instance);

// FUNCTION: LEGOBATMAN 0x0044eaa0
void *Condition_OnObjectInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  nuhspecial_s special;
  if (CurTerr != NULL &&
      NuSpecialFind(g_unk00960894->scn140, &special, name, 1) != 0)
    return (void *)FindPlatInst(NuSpecialGetInstanceix(&special));
  return (void *)-1;
}

// FUNCTION: LEGOBATMAN 0x0044eb10
f32 Condition_PlayerOnObject(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument) {
  i32 platform = (i32)argument;
  if (player != NULL && platform != -1 &&
      (((u8 *)player)[0x24d] != 0 || ((u8 *)player)[0x24e] != 0) &&
      *(i16 *)((u8 *)player + 0x24a) == platform &&
      *(i16 *)((u8 *)player + 0x15b8) == platform)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044eb60
f32 Condition_EitherPlayerOnObject(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str,
                                   void *argument) {
  i32 platform = (i32)argument;
  if (player != NULL && platform != -1 &&
      (((u8 *)player)[0x24d] != 0 || ((u8 *)player)[0x24e] != 0) &&
      *(i16 *)((u8 *)player + 0x24a) == platform &&
      *(i16 *)((u8 *)player + 0x15b8) == platform)
    return 1.0f;
  if (player2 != NULL && platform != -1 &&
      (((u8 *)player2)[0x24d] != 0 || ((u8 *)player2)[0x24e] != 0) &&
      *(i16 *)((u8 *)player2 + 0x24a) == platform &&
      *(i16 *)((u8 *)player2 + 0x15b8) == platform)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044ed00
f32 Condition_OnObject(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                       AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pd0 != NULL) {
    u8 *object = (u8 *)packet->pd0->obj;
    i32 platform = (i32)argument;
    if (object != NULL && platform != -1 &&
        (object[0x24d] != 0 || object[0x24e] != 0) &&
        *(i16 *)(object + 0x24a) == platform &&
        *(i16 *)(object + 0x15b8) == platform)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044ed70
f32 Condition_OnSameObjectAsPlayer(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str,
                                   void *argument) {
  if (packet != NULL && packet->pd0 != NULL && player != NULL) {
    u8 *object = (u8 *)packet->pd0->obj;
    u8 *other = (u8 *)player;
    if ((object[0x24d] != 0 || object[0x24e] != 0) &&
        (other[0x24d] != 0 || other[0x24e] != 0) &&
        *(i16 *)(object + 0x24a) != -1 &&
        *(i16 *)(object + 0x24a) == *(i16 *)(other + 0x24a) &&
        *(i16 *)(object + 0x15b8) == *(i16 *)(other + 0x15b8))
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044ee00
f32 Condition_SpawnCount(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *argument) {
  // 0x204: respawn count.
  if (packet != NULL)
    return (f32) * (u32 *)((u8 *)packet + 0x204);
  return 0.0f;
}

struct GAMECAMERA_s {
  u8 pad0[0x110];
  nuvec_s dir; // 0x110
  nuvec_s pos; // 0x11c
};

// FUNCTION: LEGOBATMAN 0x0044ee30
f32 Condition_BehindCamera(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL) {
    GameObject_s *obj = packet->pd0->obj;
    if (obj != NULL) {
      nuvec_s delta;
      NuVecSub(&delta, &obj->v80, &g_unk0095f624->pos);
      if (delta.x * g_unk0095f624->dir.x + delta.y * g_unk0095f624->dir.y +
              delta.z * g_unk0095f624->dir.z <
          0.0f)
        return 1.0f;
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044eed0
void *Condition_LocatorOnScreenInit(AISYS_s *sys, char *name,
                                    AISCRIPT_s *script) {
  return AIPathFindLocator(sys, name);
}

i32 NuCameraClipTestSphere(nuvec_s *pos, f32 radius, numtx_s *mtx);

// FUNCTION: LEGOBATMAN 0x0044eef0
f32 Condition_LocatorOnScreen(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  u8 *locator = (u8 *)argument;
  if (locator == NULL)
    locator = (u8 *)process->locator;
  if (locator != NULL && NuCameraClipTestSphere((nuvec_s *)(locator + 0x10),
                                                0.0f, &numtx_identity) == 0)
    return 1.0f;
  return 0.0f;
}

i32 ObjBlocking(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x0044ef40
f32 Condition_Blocking(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                       AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pd0 != NULL) {
    GameObject_s *object = packet->pd0->obj;
    if (object != NULL && ObjBlocking(object) != 0)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044efb0
f32 Condition_BeenHit(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL)
    object = packet != NULL && packet->pd0 != NULL ? packet->pd0->obj : NULL;
  if (object != NULL &&
      (object->flicker_time > 0.0f || (object->flags140c & 1)))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f030
f32 Condition_BeenHitByBatarang(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL) {
    if (packet == NULL || packet->pd0 == NULL ||
        (object = packet->pd0->obj) == NULL)
      return 0.0f;
  }
  if (object->flags140c & 2)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f0a0
f32 Condition_BeenHitByWhip(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL) {
    if (packet == NULL || packet->pd0 == NULL ||
        (object = packet->pd0->obj) == NULL)
      return 0.0f;
  }
  if (object->flags140c & 4)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f0e0
f32 Condition_HoverPhase(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pd0 != NULL)
    return (f32)((u8 *)packet->pd0->obj)[0x131c];
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f150
f32 Condition_HitPoints(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL) {
    object = packet != NULL && packet->pd0 != NULL ? packet->pd0->obj : NULL;
  }
  if (object != NULL)
    return (f32)((i8 *)object)[0x15c7];
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f190
f32 Condition_CollidingWithOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str,
                                    void *argument) {
  // 0x1f0: colliding-objects mask; 0x1e8: collision identity mask.
  if (packet != NULL && packet->pe4 != NULL && packet->pd0 != NULL &&
      (*(unsigned __int64 *)((u8 *)packet->pd0 + 0x1f0) &
       *(unsigned __int64 *)((u8 *)packet->pe4 + 0x1e8)) != 0)
    return 1.0f;
  return 0.0f;
}

struct ForcePlatAnimData_s {
  u8 pad0[2];
  i16 platform_id; // 0x02
};

struct ForcePlatAnimObj_s {
  ForcePlatAnimObj_s *next; // 0x00
  u8 pad4[0x24 - 4];
  ForcePlatAnimData_s *data; // 0x24
};

struct ForcePlatAnimSet_s {
  u8 pad0[0x24];
  ForcePlatAnimObj_s *objects; // 0x24
};

struct ForcePlatGizmo_s {
  u8 pad0[0x28];
  ForcePlatAnimSet_s *anim_set; // 0x28
};

struct TerrPlatform_s {
  u8 pad0[0x40];
  numtx_s *mtx; // 0x40
  u8 pad44[0x6c - 0x44];
};

struct TerrPlatforms_s {
  u8 pad0[0x68];
  TerrPlatform_s *platforms; // 0x68
};

// FUNCTION: LEGOBATMAN 0x0044df00
f32 Condition_OnForcePlatform(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  ForcePlatGizmo_s *force = (ForcePlatGizmo_s *)argument;
  if (force != NULL && packet != NULL && packet->pd0 != NULL) {
    GameObject_s *object = packet->pd0->obj;
    if (object != NULL &&
        (((u8 *)object)[0x24d] != 0 || ((u8 *)object)[0x24e] != 0)) {
      i16 platform = *(i16 *)((u8 *)object + 0x24a);
      if (platform == -1)
        return 0.0f;
      numtx_s *mtx = ((TerrPlatforms_s *)CurTerr)->platforms[platform].mtx;
      if (object->position.y >= mtx->m31) {
        for (ForcePlatAnimObj_s *anim = force->anim_set->objects; anim != NULL;
             anim = anim->next) {
          if (platform == anim->data->platform_id)
            return 1.0f;
        }
      }
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044dfb0
f32 Condition_PlayerOnForcePlatform(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str,
                                    void *argument) {
  ForcePlatGizmo_s *force = (ForcePlatGizmo_s *)argument;
  if (force != NULL && player != NULL) {
    GameObject_s *object = player;
    if ((((u8 *)object)[0x24d] != 0 || ((u8 *)object)[0x24e] != 0)) {
      i16 platform = *(i16 *)((u8 *)object + 0x24a);
      if (platform == -1)
        return 0.0f;
      numtx_s *mtx = ((TerrPlatforms_s *)CurTerr)->platforms[platform].mtx;
      if (object->position.y >= mtx->m31) {
        for (ForcePlatAnimObj_s *anim = force->anim_set->objects; anim != NULL;
             anim = anim->next) {
          if (platform == anim->data->platform_id)
            return 1.0f;
        }
      }
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e050
f32 Condition_EitherPlayerOnForcePlatform(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char *str,
                                          void *argument) {
  ForcePlatGizmo_s *force = (ForcePlatGizmo_s *)argument;
  if (force != NULL && player != NULL) {
    i32 players = 0;
    if ((((u8 *)player)[0x24d] != 0 || ((u8 *)player)[0x24e] != 0) &&
        *(i16 *)((u8 *)player + 0x24a) != -1) {
      numtx_s *mtx = ((TerrPlatforms_s *)CurTerr)
                         ->platforms[*(i16 *)((u8 *)player + 0x24a)]
                         .mtx;
      if (player->position.y >= mtx->m31)
        players |= 1;
    }
    if (player2 != NULL &&
        (((u8 *)player2)[0x24d] != 0 || ((u8 *)player2)[0x24e] != 0) &&
        *(i16 *)((u8 *)player2 + 0x24a) != -1) {
      numtx_s *mtx = ((TerrPlatforms_s *)CurTerr)
                         ->platforms[*(i16 *)((u8 *)player2 + 0x24a)]
                         .mtx;
      if (player2->position.y >= mtx->m31)
        players |= 2;
    }
    if (players != 0) {
      for (ForcePlatAnimObj_s *anim = force->anim_set->objects; anim != NULL;
           anim = anim->next) {
        if ((players & 1) &&
            *(i16 *)((u8 *)player + 0x24a) == anim->data->platform_id)
          return 1.0f;
        if ((players & 2) &&
            *(i16 *)((u8 *)player2 + 0x24a) == anim->data->platform_id)
          return 1.0f;
      }
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d830
void *Condition_IAmAInit(AISYS_s *system, char *name, AISCRIPT_s *script) {
  if (name != NULL && system != NULL) {
    for (i32 index = 0; index < CHARCOUNT; ++index) {
      if (NuStrICmp(CDataList[index].file, name) == 0)
        return (void *)index;
    }
  }
  return (void *)-1;
}

// FUNCTION: LEGOBATMAN 0x0044d8a0
f32 Condition_IAmA(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                   char *str, void *argument) {
  // 0x15b0: character type.
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL &&
      *(i16 *)((u8 *)packet->pd0->obj + 0x15b0) == (i32)argument)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d8e0
void *Condition_OpponentIsAInit(AISYS_s *system, char *name,
                                AISCRIPT_s *script) {
  if (name != NULL && system != NULL) {
    for (i32 index = 0; index < CHARCOUNT; ++index) {
      if (NuStrICmp(CDataList[index].file, name) == 0)
        return (void *)index;
    }
  }
  return (void *)-1;
}

// FUNCTION: LEGOBATMAN 0x0044d950
f32 Condition_OpponentIsA(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pe4 != NULL && packet->pe4->obj != NULL &&
      *(i16 *)((u8 *)packet->pe4->obj + 0x15b0) == (i32)argument)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d990
f32 Condition_OpponentIsAThreat(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL) {
    if (packet->pd0 != NULL && packet->pd0->obj != NULL &&
        *(f32 *)((u8 *)packet->pd0->obj + 0x135c) > 0.0f)
      return 1.0f;
    // 0x1f0 bit 11: opponent is a threat.
    return (f32)((*(u32 *)((u8 *)packet + 0x1f0) >> 11) & 1);
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d9f0
f32 Condition_OpponentJustPickedUpWeapon(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char *str,
                                         void *argument) {
  if (packet != NULL && packet->pe4 != NULL && packet->pe4->obj != NULL &&
      *(f32 *)((u8 *)packet->pe4->obj + 0xb84) > 0.0f)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e2d0
f32 Condition_EitherPlayerPullingLever(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char *str,
                                       void *argument) {
  if (player != NULL && player->b9db == 0x4a) {
    char *techno = (char *)player->techno;
    if (techno != NULL && (str == NULL || NuStrICmp(techno + 0x58, str) == 0))
      return 1.0f;
  }
  if (player2 != NULL && player2->b9db == 0x4a) {
    char *techno = (char *)player2->techno;
    if (techno != NULL && (str == NULL || NuStrICmp(techno + 0x58, str) == 0))
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e360
f32 Condition_EitherPlayerUsingPanel(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument) {
  if (player != NULL && player->b9db == 0xb) {
    char *techno = (char *)player->techno;
    if (techno != NULL && (str == NULL || NuStrICmp(techno + 0x40, str) == 0))
      return 1.0f;
  }
  if (player2 != NULL && player2->b9db == 0xb) {
    char *techno = (char *)player2->techno;
    if (techno != NULL && (str == NULL || NuStrICmp(techno + 0x40, str) == 0))
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e3f0
f32 Condition_EitherPlayerUsingTechno(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char *str,
                                      void *argument) {
  if (player != NULL && player->b9db == 0x51) {
    char *techno = (char *)player->techno;
    if (techno != NULL && (str == NULL || NuStrICmp(techno + 0x40, str) == 0))
      return 1.0f;
  }
  if (player2 != NULL && player2->b9db == 0x51) {
    char *techno = (char *)player2->techno;
    if (techno != NULL && (str == NULL || NuStrICmp(techno + 0x40, str) == 0))
      return 1.0f;
  }
  return 0.0f;
}

i32 GetMenuID();

// FUNCTION: LEGOBATMAN 0x00451960
f32 Condition_ShopActive(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *argument) {
  if (GetMenuID() == 0xd)
    return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x00a97d70
extern f32 g_unk00a97d70;

// FUNCTION: LEGOBATMAN 0x004518f0
f32 Condition_ScreenWipe(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *argument) {
  if (g_unk00a97d70 > 0.0f)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452510
f32 Condition_NotTaggableSet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL && (((u8 *)argument)[0x9ed] & 2))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004510a0
f32 Condition_PlayerTakenOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  if (player != NULL && player->p1158 != NULL && player->b9db != 0x3b)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451120
f32 Condition_Player2TakenOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *argument) {
  if (player2 != NULL && player2->p1158 != NULL && player2->b9db != 0x3b)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451720
f32 Condition_EmptyTakeOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *name, void *data) {
  i32 character = -1;
  if (name != NULL && sys != NULL) {
    for (i32 index = 0; index < CHARCOUNT && character == -1; ++index) {
      if (NuStrICmp(CDataList[index].file, name) == 0)
        character = index;
    }
    for (i32 i = 0; i < HIGHGAMEOBJECT; ++i) {
      GameObject_s *object = &Obj[i];
      if ((object->flags1fc & 1) && (object->flags1fc & 0x1000) &&
          (object->flags1f8 & 0x400) && object->type15b0 == character) {
        if (object->takeover_target == NULL || object->p1158 == NULL ||
            object->p1158->b9db != 0x3b)
          return 1.0f;
      }
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004518c0
f32 Condition_GotVictim(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pd0 != NULL &&
      (((u8 *)packet->pd0)[0x1310] & 4))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451570
f32 Condition_LastAttackerIsActivePlayer(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char *str,
                                         void *argument) {
  if (packet != NULL && packet->pd0 != NULL) {
    // 0x15ec: last attacker.
    u8 *attacker = *(u8 **)((u8 *)packet->pd0->obj + 0x15ec);
    if (attacker != NULL && (attacker[0x1fc] & 0x80))
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452e30
f32 Condition_MindControlled(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument) {
  if (str != NULL && GetNamedAPIObjectFn != NULL) {
    Unk_AIPacketObj *api = GetNamedAPIObjectFn(sys, str);
    if (api != NULL && api->obj != NULL &&
        (*(u32 *)((u8 *)api->obj + 0x1418) & 0x800))
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452490
f32 Condition_GoopVehicle(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *argument) {
  if (player != NULL && (player->p54->p24->flags13c & 0x4000000))
    return 1.0f;
  if (player2 != NULL && (player2->p54->p24->flags13c & 0x4000000))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451910
f32 Condition_HeadTurnRestricted(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str,
                                 void *argument) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)
    return (f32)((*(u32 *)((u8 *)packet->pd0->obj + 0x1410) >> 20) & 1);
  return 0.0f;
}

f32 NuVecDist(nuvec_s *a, nuvec_s *b, nuvec_s *diff);

// FUNCTION: LEGOBATMAN 0x00451870
f32 Condition_TakeOverRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
    // 0x13bc: the take-over target.
    GameObject_s *target = *(GameObject_s **)((u8 *)packet->pd0->obj + 0x13bc);
    if (target != NULL)
      return NuVecDist(&target->position, &packet->pd0->pos5c, NULL);
  }
  return 1e9f;
}

struct AILocatorSetIds_s {
  u8 pad0[0x10];
  i8 count; // 0x10
  u8 pad11[0x14 - 0x11];
  u8 *ids; // 0x14
};

// FUNCTION: LEGOBATMAN 0x00451640
f32 Condition_LocatorIsFirstInSet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str,
                                  void *argument) {
  // process +0xa8/+0xac: current locator and set; sys +0x234: locators.
#define PROC_LOCATOR(p) (*(AILocator44_s **)((u8 *)(p) + 0xa8))
#define PROC_SET(p) (*(AILocatorSetIds_s **)((u8 *)(p) + 0xac))
  if (PROC_LOCATOR(process) != NULL && PROC_SET(process) != NULL &&
      PROC_LOCATOR(process) ==
          &(*(AILocator44_s **)((u8 *)sys + 0x234))[PROC_SET(process)->ids[0]])
    return 1.0f;
  return 0.0f;
}

struct Unk_WorldApiObjSys {
  u8 pad0[8];
  unsigned __int64 line_of_sight[64]; // 0x8, bit per object index
};

// FUNCTION: LEGOBATMAN 0x00451690
f32 Condition_GotOpponentLOS(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *data) {
  GameObject_s *object;
  GameObject_s *opponent;
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
    object = packet->pd0->obj;
    if (object->b9db == 0x1b) {
      opponent = object->force_target;
      if (opponent != NULL &&
          (g_unk00960894->api_object_sys->line_of_sight[OWNER(packet)->b259] &
           ((unsigned __int64)1 << opponent->b259)) != 0) {
        return 1.0f;
      }
    } else {
      opponent = (GameObject_s *)packet->pe4;
      if (opponent != NULL &&
          (g_unk00960894->api_object_sys->line_of_sight[OWNER(packet)->b259] &
           ((unsigned __int64)1 << opponent->b259)) != 0) {
        return 1.0f;
      }
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004515d0
f32 Condition_GotLocatorInSet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  AILocatorSetIds_s *set = (AILocatorSetIds_s *)argument;
  if (set != NULL) {
    AILocator44_s *locator = (AILocator44_s *)process->locator;
    if (locator != NULL) {
      u8 index = locator - *(AILocator44_s **)((u8 *)sys + 0x234);
      for (i32 i = 0; i < set->count; i++) {
        if (index == set->ids[i])
          return 1.0f;
      }
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452c00
f32 Condition_CheckCoupled(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *argument) {
  GameObject_s *object = NULL;
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)
    object = packet->pd0->obj;
  if (str != NULL) {
    Unk_AIPacketObj *api;
    if (GetNamedAPIObjectFn == NULL ||
        (api = GetNamedAPIObjectFn(sys, str)) == NULL)
      return 0.0f;
    object = api->obj;
  }
  // 0x1160: coupled partner.
  if (object != NULL && *(void **)((u8 *)object + 0x1160) != NULL)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f1e0
f32 Condition_CollidingWithObject(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str, void *data) {
  char *name;
  if (NuStrICmp(str, "Player") == 0) {
    if (((AISysPlayer1_s *)sys)->player_1 != NULL &&
        (OWNER(packet)->collide_with & player->collide_mask) != 0)
      return 1.0f;
    if (((AISysPlayer1_s *)sys)->player_2 != NULL &&
        (OWNER(packet)->collide_with & player2->collide_mask) != 0)
      return 1.0f;
  } else if ((name = NuStrIStr(str, "PlayerTakenOver=")) != NULL) {
    name += 16;
    for (i32 i = 0; i < 8; i++) {
      if (Player[i] != NULL && (Player[i]->flags1fc & 0x80) &&
          NuStrICmp(Player[i]->p54->file, name) == 0 &&
          (OWNER(packet)->collide_with & Player[i]->collide_mask) != 0)
        return 1.0f;
    }
  } else {
    GameObject_s *obj = GetNamedGameObject(sys, str);
    if (obj != NULL && (OWNER(packet)->collide_with & obj->collide_mask) != 0)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e8c0
void *Condition_OffScreenTimerInit(AISYS_s *sys, char *name,
                                   AISCRIPT_s *script) {
  return name != NULL ? GetNamedGameObject(sys, name) : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044e9d0
void *Condition_RidingElephantInWaterInit(AISYS_s *sys, char *name,
                                          AISCRIPT_s *script) {
  GameObject_s *obj = NULL;
  if (name != NULL && sys != NULL)
    obj = GetNamedGameObject(sys, name);
  return obj;
}

// FUNCTION: LEGOBATMAN 0x0044f000
void *Condition_BeenHitByBatarangInit(AISYS_s *sys, char *name,
                                      AISCRIPT_s *script) {
  return name != NULL ? GetNamedGameObject(sys, name) : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044f070
void *Condition_BeenHitByWhipInit(AISYS_s *sys, char *name,
                                  AISCRIPT_s *script) {
  return name != NULL ? GetNamedGameObject(sys, name) : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044f110
void *Condition_HitPointsInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  GameObject_s *obj = NULL;
  if (name != NULL && sys != NULL)
    obj = GetNamedGameObject(sys, name);
  return obj;
}

// FUNCTION: LEGOBATMAN 0x0044f3c0
void *Condition_XYZPosInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  GameObject_s *obj = NULL;
  if (name != NULL && sys != NULL)
    obj = GetNamedGameObject(sys, name);
  return obj;
}

// FUNCTION: LEGOBATMAN 0x0044fa40
void *Condition_OnDynamicGrappleInit(AISYS_s *sys, char *name,
                                     AISCRIPT_s *script) {
  GameObject_s *obj = NULL;
  if (name != NULL && sys != NULL)
    obj = GetNamedGameObject(sys, name);
  return obj;
}

// FUNCTION: LEGOBATMAN 0x0044ef80
void *Condition_BeenHitInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  return name != NULL ? GetNamedGameObject(sys, name) : NULL;
}

// STUB: LEGOBATMAN 0x0044fd60
// original loads `packet` into eax before the fldz (a dead load VC8 only
// keeps for some construct not found yet)
f32 Condition_NumForceObjects(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *data) {
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450bc0
void *Condition_CharacterRangeInit(AISYS_s *sys, char *name,
                                   AISCRIPT_s *script) {
  GameObject_s *obj = NULL;
  if (name != NULL && sys != NULL)
    obj = GetNamedGameObject(sys, name);
  return obj;
}

// FUNCTION: LEGOBATMAN 0x00451270
void *Condition_BeenTakenOverInit(AISYS_s *sys, char *name,
                                  AISCRIPT_s *script) {
  GameObject_s *obj = NULL;
  if (name != NULL && sys != NULL)
    obj = GetNamedGameObject(sys, name);
  return obj;
}

// FUNCTION: LEGOBATMAN 0x00451300
void *Condition_OnSpeederBikeInit(AISYS_s *sys, char *name,
                                  AISCRIPT_s *script) {
  GameObject_s *obj = NULL;
  if (name != NULL && sys != NULL)
    obj = GetNamedGameObject(sys, name);
  return obj;
}

// FUNCTION: LEGOBATMAN 0x00451350
void *Condition_UnderPlayerControlInit(AISYS_s *sys, char *name,
                                       AISCRIPT_s *script) {
  GameObject_s *obj = NULL;
  if (name != NULL && sys != NULL)
    obj = GetNamedGameObject(sys, name);
  return obj;
}

// FUNCTION: LEGOBATMAN 0x004513b0
void *Condition_CharacterExistsInit(AISYS_s *sys, char *name,
                                    AISCRIPT_s *script) {
  GameObject_s *obj = NULL;
  if (name != NULL && sys != NULL)
    obj = GetNamedGameObject(sys, name);
  return obj;
}

// FUNCTION: LEGOBATMAN 0x004515b0
void *Condition_GotLocatorInSetInit(AISYS_s *sys, char *name,
                                    AISCRIPT_s *script) {
  return AIPathFindLocatorSet(sys, name);
}

// FUNCTION: LEGOBATMAN 0x00451830
f32 Condition_HasTakeOverTarget(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL &&
      packet->pd0->obj->takeover_target != NULL)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004524e0
void *Condition_NotTaggableSetInit(AISYS_s *sys, char *name,
                                   AISCRIPT_s *script) {
  return GetNamedGameObject(sys, name);
}

// FUNCTION: LEGOBATMAN 0x004510d0
f32 Condition_HelpWithCoupledTakeOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char *str,
                                      void *data) {
  if (player->coupled_trailer != NULL &&
      (player->coupled_trailer->p1158 == NULL ||
       (packet != NULL && packet->pd0 != NULL &&
        player->coupled_trailer == packet->pd0->obj))) {
    return 1.0f;
  }
  return 0.0f;
}

f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x00451510
f32 Condition_LastAttackerRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL) {
    GameObject_s *obj = packet->pd0->obj;
    if (obj->last_attacker != NULL) {
      nuvec_s d;
      return NuVecDist(&obj->position, &obj->last_attacker->position, &d);
    }
  }
  return 1000000000.0f;
}

// 0x254-byte trigger sets, then per-object set indices.
struct AITRIGGERSETSYS_s {
  struct {
    u8 pad[0x24e];
    i16 active; // 0x24e
    u8 pad250[0x254 - 0x250];
  } sets[32];          // 0x0
  i8 set_index[0x40];  // 0x4a80
  i8 area_index[0x40]; // 0x4ac0
};

// FUNCTION: LEGOBATMAN 0x00450850
f32 Condition_MaulShouldRunAway(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *data) {
  nuvec_s d;
  if (packet->pd0 != NULL) {
    i32 angle;
    d.x = OWNER(packet)->v80.x - 5.5f;
    d.z = OWNER(packet)->v80.z - 3.65f;
    angle = NuAtan2D(d.x, d.z);
    for (i32 i = 0; i < 2; i++) {
      GameObject_s *obj = Player[i];
      if (obj != NULL && (obj->flags1fc & 1) && (obj->flags1fc & 0x1000)) {
        d.x = obj->v80.x - 5.5f;
        d.z = obj->v80.z - 3.65f;
        if (d.x * d.x + d.z * d.z < 25.0f) {
          i32 a = NuAtan2D(d.x, d.z);
          if (NuAngSub(a, angle) < 0xe38)
            return 1.0f;
        }
      }
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004509e0
f32 Condition_HelpWithTriggers(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *data) {
  if (g_unk00960894->ai_trigger_set_sys == NULL)
    return 0.0f;
  if (packet != NULL && packet->pd0 != NULL) {
    u8 index = OWNER(packet)->b259;
    if (g_unk00960894->ai_trigger_set_sys->area_index[index] != -1 &&
        g_unk00960894->ai_trigger_set_sys
                ->sets[g_unk00960894->ai_trigger_set_sys->set_index[index]]
                .active != 0)
      return 1.0f;
  }
  return 0.0f;
}

extern GameObject_s *Player[8];
i32 SuperCarry_FindCoopCarryByObj(GameObject_s *obj);

// FUNCTION: LEGOBATMAN 0x00450a50
f32 Condition_HelpWithCarry(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *data) {
  GameObject_s *obj;
  if (packet != NULL && packet->pd0 != NULL &&
      ((obj = packet->pd0->obj) == Player[0] || obj == Player[1])) {
    GameObject_s *other = Obj;
    if (packet->pd0->obj == other)
      other++;
    if (SuperCarry_FindCoopCarryByObj(other) != 0)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451a30
f32 Condition_Side(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                   char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL) {
    i32 side = (i32)data;
    if (side == 2) {
      if (packet->pd0->flags1f8 & 0x10000)
        return 1.0f;
    } else if (side == 1) {
      if ((packet->pd0->flags1f8 & 5) == 0)
        return 1.0f;
    } else if (side == -1) {
      if (packet->pd0->flags1f8 & 1)
        return 1.0f;
    } else if (side == 0) {
      if (packet->pd0->flags1f8 & 4)
        return 1.0f;
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451ab0
f32 Condition_NearestPartyRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *data) {
  f32 nearest = 1.0e9f;
  if (packet != NULL && packet->pd0 != NULL && sys != NULL) {
    nuvec_s difference;
    for (i32 i = 0; i < 8; i++) {
      GameObject_s *obj = Player[i];
      if (obj != NULL && (obj->flags1fc & 1) && (obj->flags1fc & 0x1000)) {
        f32 distance =
            NuVecDistSqr(&obj->position, &OWNER(packet)->position, &difference);
        if (distance < nearest)
          nearest = distance;
      }
    }
    if (nearest != 1.0e9f)
      nearest = NuFsqrt(nearest);
  }
  return nearest;
}

// 0xa8-byte entries at AISYS_s +0x224, picked by AIPACKET_s::origin_index.
struct AIORIGIN_s {
  u8 pad0[0x20];
  nuvec_s pos; // 0x20
  u8 pad2c[0xa8 - 0x2c];
};

// FUNCTION: LEGOBATMAN 0x00451ba0
f32 Condition_NearestPartyRangeToOrigin(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char *str,
                                        void *data) {
  f32 nearest = 1.0e9f;
  if (packet != NULL && packet->pd0 != NULL && sys != NULL) {
    AIORIGIN_s *origin =
        &(*(AIORIGIN_s **)((u8 *)sys + 0x224))[packet->origin_index];
    nuvec_s difference;
    for (i32 i = 0; i < 8; i++) {
      GameObject_s *obj = Player[i];
      if (obj != NULL && (obj->flags1fc & 1) && (obj->flags1fc & 0x1000)) {
        f32 distance = NuVecDistSqr(&obj->position, &origin->pos, &difference);
        if (distance < nearest)
          nearest = distance;
      }
    }
    if (nearest != 1.0e9f)
      nearest = NuFsqrt(nearest);
  }
  return nearest;
}

// FUNCTION: LEGOBATMAN 0x00451cb0
f32 Condition_NearestPartyXZRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str, void *data) {
  f32 nearest = 1.0e9f;
  if (packet != NULL && packet->pd0 != NULL && sys != NULL) {
    nuvec_s difference;
    for (i32 i = 0; i < 8; i++) {
      GameObject_s *obj = Player[i];
      if (obj != NULL && (obj->flags1fc & 1) && (obj->flags1fc & 0x1000)) {
        f32 distance = NuVecXZDistSqr(&obj->position, &OWNER(packet)->position,
                                      &difference);
        if (distance < nearest)
          nearest = distance;
      }
    }
    if (nearest != 1.0e9f)
      nearest = NuFsqrt(nearest);
  }
  return nearest;
}

// FUNCTION: LEGOBATMAN 0x00450cb0
f32 Condition_TakeOverTargetInTriggerArea(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char *str,
                                          void *data) {
  if (packet != NULL && packet->pd0 != NULL) {
    AIAREA_s *area = (AIAREA_s *)data;
    GameObject_s *target = NULL;
    i32 index;
    if (area == NULL)
      area = ((AIAREA_s **)process)[0xa4 / 4];
    index = area - ((AIAreaOwner_s *)g_unk00960894->aiSys2bf8)->areas;
    if (packet->pd0->obj != NULL)
      target = packet->pd0->obj->takeover_target;
    if (((AISysPlayer1_s *)sys)->player_1 != NULL && target != NULL &&
        (target->area_mask & ((unsigned __int64)1 << index)) != 0)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450d50
f32 Condition_EitherPlayerInMyTriggerArea(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char *str,
                                          void *data) {
#define AREA (((AIAREA_s **)process)[0xa4 / 4])
  AISysPlayer1_s *system = (AISysPlayer1_s *)sys;
  if (system != NULL && AREA != NULL) {
    if (system->player_1 != NULL && AREA->owner != NULL &&
        (system->player_1->area_mask &
         ((unsigned __int64)1 << (AREA - AREA->owner->areas))) != 0)
      return 1.0f;
    if (system->player_2 != NULL && AREA->owner != NULL &&
        (system->player_2->area_mask &
         ((unsigned __int64)1 << (AREA - AREA->owner->areas))) != 0)
      return 1.0f;
  }
  return 0.0f;
#undef AREA
}

// FUNCTION: LEGOBATMAN 0x00450e40
f32 Condition_AnyPartyInTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str, void *data) {
  if (sys != NULL) {
    AIAREA_s *area = (AIAREA_s *)data;
    if (area == NULL)
      area = ((AIAREA_s **)process)[0xa4 / 4];
    if (area != NULL) {
      for (i32 i = 0; i < 8; i++) {
        GameObject_s *obj = Player[i];
        if (obj != NULL && area->owner != NULL &&
            (obj->area_mask &
             ((unsigned __int64)1 << (area - area->owner->areas))) != 0)
          return 1.0f;
      }
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450ef0
f32 Condition_AllPartyInTriggerArea(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str, void *data) {
  if (sys != NULL) {
    AIAREA_s *area = (AIAREA_s *)data;
    if (area == NULL)
      area = ((AIAREA_s **)process)[0xa4 / 4];
    if (area != NULL && area->owner != NULL) {
      for (i32 i = 0; i < 8; i++) {
        GameObject_s *obj = Player[i];
        if (obj != NULL &&
            (obj->area_mask &
             ((unsigned __int64)1 << (area - area->owner->areas))) == 0)
          return 0.0f;
      }
      return 1.0f;
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450f90
void *Condition_TakenOverInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  GameObject_s *obj = NULL;
  if (name != NULL && sys != NULL)
    obj = GetNamedGameObject(sys, name);
  return obj;
}

// STUB: LEGOBATMAN 0x00451150
// original loads the named object into eax before testing it (ours folds it
// into cmp [eax], 0) and gives the second string-branch return its own tail
// (4 tries: if-chains, ||, goto)
f32 Condition_EitherPlayerTakenOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str, void *data) {
  if (str != NULL) {
    if (GetNamedGameObject(sys, str) == NULL)
      return 0.0f;
    if (player != NULL && player->p1158 != NULL &&
        NuStrICmp(player->p54->file, str) == 0 && player->b9db != 0x3b)
      return 1.0f;
    if (player2 != NULL && player2->p1158 != NULL &&
        NuStrICmp(player2->p54->file, str) == 0 && player2->b9db != 0x3b)
      return 1.0f;
  } else {
    if (player != NULL && player->p1158 != NULL && player->b9db != 0x3b)
      return 1.0f;
    if (player2 != NULL && player2->p1158 != NULL && player2->b9db != 0x3b)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450fd0
f32 Condition_TakenOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char *str, void *data) {
  GameObject_s *obj = (GameObject_s *)data;
  if (obj == NULL) {
    if (str != NULL) {
      if (NuStrICmp(str, "Opponent") == 0) {
        obj = packet->pd0->obj;
        if (((AIPACKET_s *)obj->process290)->pe4 == NULL) {
          return 0.0f;
        }
        obj = ((AIPACKET_s *)obj->process290)->pe4->obj;
      } else if (NuStrICmp(str, "TakeoverTarget") == 0) {
        obj = packet->pd0->obj;
        if (obj != NULL && obj->takeover_target != NULL) {
          obj = obj->takeover_target;
        } else {
          obj = NULL;
        }
      }
    } else if (packet != NULL && packet->pd0 != NULL &&
               packet->pd0->obj != NULL) {
      obj = packet->pd0->obj;
    }
  }
  if (obj != NULL && obj->p1158 != NULL && obj->b9db != 0x3b) {
    return 1.0f;
  }
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x00962144
extern i32 g_unk00962144;

unsigned __int64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *obj);

// FUNCTION: LEGOBATMAN 0x0044d210
// second PlayerItems_GetAllCarriedItemFlags argument goes through ecx/edx in
// the original, eax/ecx here (2 tries)
f32 Condition_GotGun(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                     AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
    GameObject_s *obj = packet->pd0->obj;
    if (g_unk00962144 != 0) {
      if ((PlayerItems_GetAllCarriedItemFlags(packet->pd0->obj) & 1) != 0 ||
          ((PlayerItems_GetAllCarriedItemFlags(packet->pd0->obj) &
            0x10000000) != 0 &&
           packet->pd0->obj->ub48 == 0))
        return 1.0f;
    } else if ((packet->pd0->obj->flags140c & 0x40) != 0 &&
               (packet->pd0->obj->p54->p24->flags14c & 0x10000000) == 0) {
      return 1.0f;
    }
  }
  return 0.0f;
}

i32 Unk00461220(char *name);

f32 NuVecMagSqr(nuvec_s *v);

// FUNCTION: LEGOBATMAN 0x004530b0
i32 Action_SetTakeOverTarget(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **params, i32 param_count,
                             i32 first_time, f32 dt) {
  f32 nearest = 1000000000.0f;
  GameObject_s *target = NULL;
  GameObject_s *object = NULL;
  i32 type = -1;
  i32 check_takeover = 0;
  char *type_name = NULL;
  if (first_time) {
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)
      object = packet->pd0->obj;
    for (i32 index = 0; index < param_count; index++) {
      char *value = NuStrIStr(params[index], "type=");
      if (value != NULL)
        type_name = value + 5;
      else if ((value = NuStrIStr(params[index], "opponent=")) != NULL) {
        Unk_AIPacketObj *api;
        if (GetNamedAPIObjectFn != NULL &&
            (api = GetNamedAPIObjectFn(sys, value + 9)) != NULL)
          target = api->obj;
        else
          target = NULL;
      } else if ((value = NuStrIStr(params[index], "maxrange=")) != NULL) {
        f32 range = AIParamToFloat(process, value + 9);
        nearest = range * range;
      } else if (NuStrICmp(params[index], "ifCanTakeover") == 0)
        check_takeover = 1;
    }
    if (type_name == NULL && target == NULL)
      return 1;
    for (i32 index = 0; index < CHARCOUNT && type == -1; index++) {
      if (NuStrICmp(CDataList[index].file, type_name) == 0)
        type = index;
    }
    for (i32 index = 0; index < HIGHGAMEOBJECT; index++) {
      GameObject_s *candidate = &Obj[index];
      if (!(candidate->flags1fc & 1) || !(candidate->flags1fc & 0x1000) ||
          candidate->type15b0 != type)
        continue;
      if (candidate->takeover_target != NULL &&
          candidate->takeover_target != object)
        continue;
      if (candidate->p1158 != NULL &&
          (candidate->p1158->b9db == 0x3b || candidate->b9db != 0x3b))
        continue;
      nuvec_s difference;
      NuVecSub(&difference, &candidate->v80,
               &((GameObject_s *)packet->pd0)->v80);
      f32 distance = NuVecMagSqr(&difference);
      if (distance < nearest) {
        nearest = distance;
        target = candidate;
      }
    }
    if (target == NULL) {
      if (object != NULL)
        object->takeover_target = NULL;
      return 1;
    }
    if (object == NULL)
      return 1;
    if (check_takeover &&
        (target->p1158 != NULL || !(target->p54->p24->flags13c & 0x40) ||
         (object->p54->model_flags & 0x10)))
      return 1;
    GameObject_s *previous = object->takeover_target;
    if (previous != NULL && previous->takeover_target != NULL &&
        previous->takeover_target == object)
      previous->takeover_target = NULL;
    object->takeover_target = target;
    target->takeover_target = object;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00475e20
void *Condition_GotCnxCapabilityInit(AISYS_s *sys, char *name,
                                     AISCRIPT_s *script) {
  if (name != NULL)
    return (void *)Unk00461220(name);
  return NULL;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_aiconditions_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
  v[3] = NuFdiv(a, v[4]);
}
