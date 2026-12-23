// batman/, file unknown: AI script Action_* handlers
// (0x004556b0..0x004717b0).

#include "../gameapi/ai/ai_types.h"
#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gizmo_unk.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "batman_types.h"
#include "worldinfo_unk.h"
#include <stdlib.h>
#include <string.h>

// GLOBAL: LEGOBATMAN 0x00ad6918
extern i32 (*AIActionParseSpeedFn)(char *str, u8 *out);

extern "C" void AIMoveInstruction(AIPACKET_s *packet, nuvec_s *destination,
                                  f32 stopping_distance, AIPATHINFO *path_info,
                                  i32 mode, f32 movement_parameter);
void Player_ClearContext(GameObject_s *obj, i32 mode);
extern u8 aicreature_sets_alive[16];

void Detonate(nuvec_s *pos, i32 type, f32 scale);
void AddMiscPickups(nuvec_s *pos, i32 player_id, i32 coins, i32 torpedoes,
                    i32 a);
void StunGameObject(GameObject_s *target, GameObject_s *by, f32 time,
                    i32 flags);

// Most actions inline this; some (Action_AddPartDebris) call the out-of-line
// GetNamedGameObject at 0x44c930 instead.
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
static inline GameObject_s *GetNamedGameObjectInl(AISYS_s *sys, char *name) {
  Unk_AIPacketObj *api;
  if (GetNamedAPIObjectFn && (api = GetNamedAPIObjectFn(sys, name)))
    return api->obj;
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00ad68ec
extern u8 (*g_unk00ad68ec)(char *name);
// GLOBAL: LEGOBATMAN 0x00ad68fc
extern i32 (*g_unk00ad68fc)(i32 id);
AISTATE *AIStateFind(char *name, AISCRIPT *script);
f32 NuVecMagSqr(nuvec_s *v);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// 0xa8-byte creature origins at AISYS_s +0x224 (GameObject_s::b3c8 indexes).

struct Unk_GameObject4 {
  u8 pad0[0x120];
  f32 radius; // 0x120, Action_BigJump jump_near_player
  u8 pad124[0x13a - 0x124];
  u16 route_mask; // 0x13a, bit per special route index
  u8 route;       // 0x13c, 0xff = none
};

struct APICHARDATA_s {
  u8 pad0[4];
  u32 model_flags; // 0x04, 0x200 = goody, 4 = baddy
  u8 pad8[0x24 - 8];
  Unk_GameObject54_24 *character; // 0x24
  u8 pad28[0x30 - 0x28];
  f32 collision_radius; // 0x30
  u8 pad34[0x48 - 0x34];
};

struct APICHARSYS_s {
  u8 pad0[0x1c];
  i16 *playermodelids;      // 0x1c
  APICHARDATA_s *char_data; // 0x20
};

// GLOBAL: LEGOBATMAN 0x00a94740
extern APICHARSYS_s *apicharsys;
// GLOBAL: LEGOBATMAN 0x00ab0818
extern u32 LEGO_AIPATHCNX_FORGOODIES;
// GLOBAL: LEGOBATMAN 0x00ab081c
extern u32 LEGO_AIPATHCNX_FORBADDIES;

struct AISYS_s {
  u8 pad0[0x224];
  AICREATURE_s *creatures; // 0x224
};

// FUNCTION: LEGOBATMAN 0x004541f0
i32 Action_SetSide(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                   AIPACKET_s *packet, char **params, i32 param_4, i32 param_5,
                   f32 param_6) {
  char *value;
  GameObject_s *object;
  i32 side;
  f32 range_squared;
  i32 type_ids[10];
  i32 type_count;
  i32 local_type;
  i32 global_type;
  u32 old_side;
  AICREATURE_s *creature;
  f32 distance_squared;
  GameObject_s *candidate;
  i32 type_matches;
  nuvec_s offset;
  i32 index;
  i32 type_index;

  range_squared = 0.0f;
  distance_squared = 0.0f;
  side = 0;
  type_count = 0;
  object = NULL;
  if (param_5 != 0) {
    if (packet != NULL && packet->pd0 != NULL &&
        (packet->pd0->flags1fc & 1) != 0 && packet->pd0->obj != NULL) {
      object = packet->pd0->obj;
    }

    for (index = 0; index < param_4; ++index) {
      if (NuStrICmp(params[index], "neutral") == 0) {
        side = 0;
      } else if (NuStrICmp(params[index], "goodie") == 0 ||
                 NuStrICmp(params[index], "goody") == 0) {
        side = -1;
      } else if (NuStrICmp(params[index], "baddie") == 0 ||
                 NuStrICmp(params[index], "baddy") == 0) {
        side = 1;
      } else if (NuStrICmp(params[index], "goodiebaddie") == 0 ||
                 NuStrICmp(params[index], "goodybaddy") == 0) {
        side = 2;
      } else if (NuStrICmp(params[index], "default") == 0) {
        side = 3;
      } else if ((value = NuStrIStr(params[index], "type")) != NULL) {
        if (g_unk00ad68ec != NULL && g_unk00ad68fc != NULL) {
          local_type = g_unk00ad68ec(value + 5);
          if (local_type != 0xff) {
            global_type = g_unk00ad68fc(local_type);
            if (global_type != -1 && type_count < 10) {
              type_ids[type_count++] = global_type;
            }
          }
        }
      } else if ((value = NuStrIStr(params[index], "character=")) != NULL) {
        object = GetNamedGameObject(sys, value + 10);
      } else if ((value = NuStrIStr(params[index], "range=")) != NULL) {
        range_squared = AIParamToFloat(processor, value + 6);
        range_squared *= range_squared;
      }
    }

    if (type_count <= 0 && !(range_squared > 0.0f)) {
      if (object != NULL) {
        old_side = object->flags1f8 & 0x10005;
        object->flags1f8 &= 0xfffefffa;
        switch (side) {
        case 0:
          object->flags1f8 |= 4;
          break;
        case 1:
          object->flags1f8 |= 1;
          break;
        case 2:
          object->flags1f8 |= 0x10000;
          break;
        case 3:
          if ((object->flags1f8 & 0x400) && object->b3c8 != 0xff) {
            creature = sys->creatures + object->b3c8;
            if ((apicharsys->char_data[creature->type].model_flags & 0x200) !=
                0) {
              object->flags1f8 |= 4;
            } else if ((apicharsys->char_data[creature->type].model_flags &
                        4) != 0) {
              object->flags1f8 |= 1;
            }
          }
          break;
        }

        object->capabilities &=
            ~(LEGO_AIPATHCNX_FORBADDIES | LEGO_AIPATHCNX_FORGOODIES);
        if ((object->flags1f8 & 1) != 0) {
          object->capabilities |= LEGO_AIPATHCNX_FORBADDIES;
        } else if ((object->flags1f8 & 4) == 0) {
          object->capabilities |= LEGO_AIPATHCNX_FORGOODIES;
        }

        if ((old_side & object->flags1f8) == 0) {
          ((AIPACKET_s *)object->process290)->pe4 = NULL;
          object->flags480 &= ~0x800;
          object->alert_target = NULL;
          object->alert_target_timer = 0.0f;
        }
      }
    } else {
      for (index = 0; index < HIGHGAMEOBJECT; ++index) {
        candidate = &Obj[index];
        type_matches = 0;
        if ((candidate->flags1fc & 1) == 0 ||
            (candidate->flags1fc & 0x1000) == 0 ||
            !(candidate->flags1f8 & 0x400)) {
          continue;
        }

        for (type_index = 0; type_index < type_count; ++type_index) {
          if (candidate->type15b0 == type_ids[type_index]) {
            type_matches = 1;
          }
        }
        if (range_squared > 0.0f && object != NULL) {
          NuVecSub(&offset, &object->position, &candidate->position);
          distance_squared =
              offset.x * offset.x + offset.y * offset.y + offset.z * offset.z;
        }
        if ((type_matches == 1 &&
             (distance_squared < range_squared || range_squared == 0.0f)) ||
            (type_count == 0 && distance_squared < range_squared)) {
          old_side = candidate->flags1f8 & 0x10005;
          candidate->flags1f8 &= 0xfffefffa;
          switch (side) {
          case 0:
            candidate->flags1f8 |= 4;
            break;
          case 1:
            candidate->flags1f8 |= 1;
            break;
          case 2:
            candidate->flags1f8 |= 0x10000;
            break;
          case 3:
            if ((candidate->flags1f8 & 0x400) && candidate->b3c8 != 0xff) {
              creature = sys->creatures + candidate->b3c8;
              if ((apicharsys->char_data[creature->type].model_flags & 0x200) !=
                  0) {
                candidate->flags1f8 |= 4;
              } else if ((apicharsys->char_data[creature->type].model_flags &
                          4) != 0) {
                candidate->flags1f8 |= 1;
              }
            }
            break;
          }

          candidate->capabilities &=
              ~(LEGO_AIPATHCNX_FORBADDIES | LEGO_AIPATHCNX_FORGOODIES);
          if ((candidate->flags1f8 & 1) != 0) {
            candidate->capabilities |= LEGO_AIPATHCNX_FORBADDIES;
          } else if ((candidate->flags1f8 & 4) == 0) {
            candidate->capabilities |= LEGO_AIPATHCNX_FORGOODIES;
          }

          if ((old_side & candidate->flags1f8) == 0) {
            ((AIPACKET_s *)candidate->process290)->pe4 = NULL;
            candidate->flags480 &= ~0x800;
            candidate->alert_target = NULL;
            candidate->alert_target_timer = 0.0f;
          }
        }
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00454950
i32 Action_SetStateArea(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **params, i32 param_count,
                        i32 first_time, f32 dt) {
  f32 range_sq = 0.0f;
  char *state_name = NULL;
  i32 types[10];
  i32 type_count = 0;
  nuvec_s origin;
  GameObject_s *src;
  if (!first_time)
    return 1;
  {
    for (i32 index = 0; index < param_count; index++) {
      char *value = NuStrIStr(params[index], "range=");
      if (value != NULL) {
        range_sq = AIParamToFloat(process, value + 6);
        range_sq *= range_sq;
      } else if ((value = NuStrIStr(params[index], "type")) != NULL) {
        if (g_unk00ad68ec != NULL && g_unk00ad68fc != NULL) {
          i32 local_type = g_unk00ad68ec(value + 5);
          if (local_type != 0xff) {
            i32 global_type = g_unk00ad68fc(local_type);
            if (global_type != -1 && type_count < 10)
              types[type_count++] = global_type;
          }
        }
      } else if ((value = NuStrIStr(params[index], "State=")) != NULL) {
        state_name = value + 6;
      }
    }
    if (state_name == NULL || (type_count <= 0 && !(range_sq > 0.0f))) {
      process->next_state = AIStateFind(state_name, process->script);
      return 1;
    }
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
      src = packet->pd0->obj;
      origin = src->v80;
    }
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++) {
      GameObject_s *obj = &Obj[i];
      if (!(obj->flags1fc & 1) || !(obj->flags1fc & 0x1000) ||
          !(obj->flags1f8 & 0x400))
        continue;
      nuvec_s diff;
      NuVecSub(&diff, &origin, &obj->position);
      f32 dist = NuVecMagSqr(&diff);
      if (type_count != 0) {
        i32 match = 0;
        for (i32 j = 0; j < type_count; j++) {
          if (obj->type15b0 == types[j])
            match = 1;
        }
        if (match && (range_sq == 0.0f || dist < range_sq)) {
          ((AISCRIPTPROCESS_s *)obj->p4)->next_state =
              AIStateFind(state_name, ((AISCRIPTPROCESS_s *)obj->p4)->script);
        }
      } else if (range_sq > dist) {
        ((AISCRIPTPROCESS_s *)obj->p4)->next_state =
            AIStateFind(state_name, ((AISCRIPTPROCESS_s *)obj->p4)->script);
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004556b0
i32 Action_Explode(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                   char **args, int argc, int flags, f32 time) {
  i32 nonlethal = 0;
  i32 type;
  i32 i;
  if (argc) {
    for (i = 0; i < argc; i++)
      if (!NuStrICmp(args[i], "nonlethal"))
        nonlethal = 1;
    if (nonlethal)
      type = 7;
    else
      type = 0x27;
  } else {
    type = 0x27;
  }
  if (packet && packet->pd0)
    Detonate(&packet->pd0->pos5c, type, 1.0f);
  return 1;
}

AISTATE *AIStateFind(char *name, AISCRIPT *script);
void AIScriptProcessorInit(AISYS_s *sys, AISCRIPTPROCESS_s *ai,
                           AISCRIPTPROCESS_s *process, void *a, void *b,
                           void *c, i32 d, AISCRIPT *script, AISTATE *state);

// FUNCTION: LEGOBATMAN 0x00455750
i32 Action_SetScriptState(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  i32 set = 0;
  char *state_name = 0;
  Unk_AIPacketObj *target = 0;
  AISTATE *state;
  char *s;
  i32 i;
  if (flags) {
    if (packet && packet->pd0)
      target = packet->pd0;
    for (i = 0; i < argc; i++) {
      if ((s = NuStrIStr(args[i], "character="))) {
        if (GetNamedAPIObjectFn)
          target = GetNamedAPIObjectFn(sys, s + 10);
      } else if ((s = NuStrIStr(args[i], "set="))) {
        set = (i32)AIParamToFloat(process, s + 4);
        if (set < 0 || set > 16)
          set = 0;
      } else if ((s = NuStrIStr(args[i], "state="))) {
        state_name = s + 6;
      }
    }
    if (state_name != 0) {
      if (set != 0) {
        GameObject_s *object = Obj;
        for (i = 0; i < HIGHGAMEOBJECT; i++, object++) {
          Unk_AIPacketObj *obj = (Unk_AIPacketObj *)object;
          if ((object->flags1fc & 1) && (object->flags1fc & 0x1000) &&
              object->process290[0x344 - 0x290] == set) {
            state = AIStateFind(state_name, obj->ai->base_script);
            if (state != 0) {
              obj->ai->active_ref_count = 0;
              AIScriptProcessorInit(sys, obj->ai, obj->ai, 0, 0, 0, 0,
                                    obj->ai->base_script, state);
            }
          }
        }
      } else if (target && target->ai && target->ai->base_script) {
        state = AIStateFind(state_name, target->ai->base_script);
        if (state != 0) {
          target->ai->active_ref_count = 0;
          AIScriptProcessorInit(sys, target->ai, target->ai, 0, 0, 0, 0,
                                target->ai->base_script, state);
        }
      }
    }
  }
  return 1;
}

int sprintf(char *buf, const char *fmt, ...);
i32 NuRand(void *seed);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
struct AILOCATOR_s *AIPathFindLocator(AISYS_s *sys, char *name);

// FUNCTION: LEGOBATMAN 0x00456060
i32 Action_SetLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char **params, i32 param_count,
                      i32 first_time, f32 dt) {
  f32 best_dist = 1000000000.0f;
  char *name = NULL;
  i32 personal = 0;
  i32 indexed = 0;
  i32 nearest = 0;
  i32 random_count = 0;
  Unk_AIPacketObj *target = NULL;
  AILOCATOR_s *locator = NULL;
  AILOCATOR_s *best = NULL;
  char buf[64];
  nuvec_s d;
  if (!first_time)
    return 1;
  if (packet != NULL && packet->pd0 != NULL)
    target = packet->pd0;
  if (param_count == 0)
    return 1;
  for (i32 index = 0; index < param_count; index++) {
    char *value = NuStrIStr(params[index], "name=");
    if (value != NULL)
      name = value + 5;
    else if (NuStrICmp(params[index], "personal") == 0)
      personal = 1;
    else if (NuStrICmp(params[index], "indexed") == 0)
      indexed = 1;
    else if (NuStrICmp(params[index], "nearest") == 0)
      nearest = 1;
    else if ((value = NuStrIStr(params[index], "random=")) != NULL)
      random_count = (i32)AIParamToFloat(process, value + 7);
    else if ((value = NuStrIStr(params[index], "character=")) != NULL &&
             GetNamedAPIObjectFn != NULL)
      target = GetNamedAPIObjectFn(sys, value + 10);
  }
  if (name != NULL) {
    if (nearest) {
      AILOCATOR_s *loc;
      i32 i = 0;
      do {
        sprintf(buf, "%s_%d", name, i++);
        loc = AIPathFindLocator(sys, buf);
        if (loc != NULL) {
          f32 dist =
              NuVecDistSqr(&packet->pos14c, (nuvec_s *)((u8 *)loc + 0x10), &d);
          if (dist < best_dist) {
            best_dist = dist;
            best = loc;
          }
        }
      } while (loc != NULL);
      locator = best;
    } else if (packet != NULL) {
      if (indexed && packet->pd0->b24c != -1)
        sprintf(buf, "%s_%d", name, (i8)packet->pd0->b24c);
      else if (personal && packet->pd0->character != NULL)
        sprintf(buf, "%s_%s", name, packet->pd0->character->file);
      else if (random_count != 0)
        sprintf(buf, "%s_%d", name, NuRand(0) % random_count);
      else
        sprintf(buf, name);
      locator = AIPathFindLocator(sys, buf);
    }
  }
  if (target != NULL)
    ((AIPACKET_s *)target->ai)->locator = locator;
  return 1;
}

i32 StartBigJump(GameObject_s *obj, nuvec_s *dest, i32 mode, f32 height_scale,
                 f32 speed_scale, i32 anim, i32 flags);

// GLOBAL: LEGOBATMAN 0x00ab3790
extern nuvec_s plr_lastpos;
extern nuvec_s v000;

void InitSurfaceInfo(GameObject_s *obj);
void SetObjOnSurface(GameObject_s *obj, i32 a);
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];

// FUNCTION: LEGOBATMAN 0x00456570
i32 Action_SnapToLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **params, i32 param_count,
                         i32 first_time, f32 dt) {
  GameObject_s *obj = NULL;
  i32 personal = 0;
  i32 indexed = 0;
  i32 random_count = 0;
  i32 check_terrain = 1;
  i32 height_only = 0;
  char *name = NULL;
  char buf[64];
  if (first_time) {
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)
      obj = packet->pd0->obj;
    for (i32 i = 0; i < param_count; i++) {
      char *value;
      if ((value = NuStrIStr(params[i], "name")) != NULL) {
        name = value + 5;
      } else if (NuStrIStr(params[i], "personal") != NULL) {
        personal = 1;
      } else if (NuStrIStr(params[i], "indexed") != NULL) {
        indexed = 1;
      } else if ((value = NuStrIStr(params[i], "random")) != NULL) {
        random_count = (i32)AIParamToFloat(process, value + 9);
      } else if ((value = NuStrIStr(params[i], "character")) != NULL) {
        obj = GetNamedGameObject(sys, value + 10);
      } else if ((value = NuStrIStr(params[i], "player=")) != NULL) {
        i32 player = (i32)AIParamToFloat(process, value + 7) - 1;
        if ((u32)player <= 1)
          obj = Player[player];
      } else if (NuStrIStr(params[i], "dont_check_terrain") != NULL) {
        check_terrain = 0;
      } else if (NuStrIStr(params[i], "height_only") != NULL) {
        height_only = 1;
        check_terrain = 0;
      }
    }
    if (obj == NULL) {
      if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL)
        return 1;
      obj = packet->pd0->obj;
    }
    if (obj != NULL) {
      AILOCATOR_s *loc = ((AIPACKET_s *)obj->process290)->locator;
      if (name != NULL) {
        if (indexed && obj->b24c != -1)
          sprintf(buf, "%s_%d", name, obj->b24c);
        else if (personal && obj->p54 != NULL)
          sprintf(buf, "%s_%s", name, obj->p54->file);
        else if (random_count != 0)
          sprintf(buf, "%s_%d", name, NuRand(0) % random_count);
        else
          sprintf(buf, name);
        loc = AIPathFindLocator(sys, buf);
      }
      if (loc != NULL) {
        if (height_only)
          obj->position.y = ((nuvec_s *)((u8 *)loc + 0x10))->y;
        else
          obj->position = *(nuvec_s *)((u8 *)loc + 0x10);
        ((AIPACKET_s *)obj->process290)->pos14c = obj->position;
        obj->u246 = *(u16 *)((u8 *)loc + 0x1c);
        obj->yaw58 = *(u16 *)((u8 *)loc + 0x1c);
        obj->facing_angle = *(u16 *)((u8 *)loc + 0x1c);
        *(AIPATHINFO *)((u8 *)obj + 0x3e8) = *(AIPATHINFO *)((u8 *)loc + 0x20);
        obj->v80 = obj->position;
        obj->v98 = obj->position;
        plr_lastpos = obj->v80;
        obj->v8c = obj->v80;
        ((Unk_AIPacketObj *)obj)->respawn_pos = obj->position;
        ((Unk_AIPacketObj *)obj)->last_safe_pos = obj->position;
        obj->saved_position = obj->position;
        obj->velocity = v000;
        InitSurfaceInfo(obj);
        if (check_terrain)
          SetObjOnSurface(obj, 0);
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00456a90
i32 Action_BigJumpToLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **params, i32 param_count,
                            i32 first_time, f32 dt) {
  f32 jump_factor = 1.0f;
  i32 personal = 0;
  i32 indexed = 0;
  i32 random_count = 0;
  i32 slam = 0;
  char *name = NULL;
  char buf[64];
  GameObject_s *obj;
  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL)
    return 1;
  obj = packet->pd0->obj;
  if (first_time) {
    process->action_data_3 = process->locator;
    for (i32 index = 0; index < param_count; index++) {
      char *value = NuStrIStr(params[index], "name");
      if (value != NULL)
        name = value + 5;
      else if (NuStrICmp(params[index], "personal") == 0)
        personal = 1;
      else if (NuStrICmp(params[index], "indexed") == 0)
        indexed = 1;
      else if (NuStrICmp(params[index], "slam") == 0)
        slam = 1;
      else if ((value = NuStrIStr(params[index], "random")) != NULL)
        random_count = (i32)AIParamToFloat(process, value + 7);
      else if ((value = NuStrIStr(params[index], "jump_factor=")) != NULL) {
        jump_factor = AIParamToFloat(process, value + 12);
        if (jump_factor < 0.0f)
          jump_factor = 0.0f;
      }
    }
    if (name != NULL) {
      if (indexed && obj != NULL && obj->b24c != -1)
        sprintf(buf, "%s_%d", name, (i8)obj->b24c);
      else if (personal && obj != NULL && obj->p54 != NULL)
        sprintf(buf, "%s_%s", name, obj->p54->file);
      else if (random_count != 0)
        sprintf(buf, "%s_%d", name, NuRand(0) % random_count);
      else
        sprintf(buf, name);
      process->action_data_3 = AIPathFindLocator(sys, buf);
    }
    AILOCATOR_s *loc = (AILOCATOR_s *)process->action_data_3;
    if (loc != NULL) {
      nuvec_s *pos = (nuvec_s *)((u8 *)loc + 0x10);
      StartBigJump(obj, pos, slam, jump_factor, 1.0f, 0, 1);
      *(AIPATHINFO *)((u8 *)obj + 0x3e8) = *(AIPATHINFO *)((u8 *)loc + 0x20);
      *(nuvec_s *)((u8 *)obj + 0x404) = *pos;
    }
  }
  return obj->b9db != 0x1f;
}

struct Unk_WorldApiObjSys {
  u8 pad0[8];
  unsigned __int64 line_of_sight[64]; // 0x8, bit per object index
  u8 pad208[0x210 - 0x208];
  u32 flags210; // 0x210
};
// GLOBAL: LEGOBATMAN 0x0095f72c
extern u32 g_unk0095f72c;
// GLOBAL: LEGOBATMAN 0x0093b11c
extern f32 direction_scale;

f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);

f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
i32 SuperCarry_Carrying(GameObject_s *object);
// GLOBAL: LEGOBATMAN 0x00851344
extern const f32 g_unk00851344; // nearest-player start distance

// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;
// GLOBAL: LEGOBATMAN 0x00ab3984
extern GameObject_s *player2;
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *special);
i32 NuSpecialExistsFn(nuhspecial_s *special);

// STUB: LEGOBATMAN 0x00456e00
// Only diff: the jump_near_player radius sum loads target->p4 before obj->p4
// in the original; ours always loads obj's first (operand order, splitting
// into locals and helper shapes tried).
i32 Action_BigJump(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                   char **args, int argc, int flags, f32 time) {
  f32 jump_factor = 1.0f;
  i32 slam = 0;
  i32 check_terrain = 0;
  i32 to_origin = 0;
  GameObject_s *target = NULL;
  i32 near_player = 0;
  nuvec_s dest = {1000000000.0f, 1000000000.0f, 1000000000.0f};
  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *value;
      if (NuStrIStr(args[i], "jump_near_player") != NULL) {
        near_player = 1;
      } else if ((value = NuStrIStr(args[i], "tgt_character=")) != NULL) {
        target = GetNamedGameObject(sys, value + 14);
      } else if (NuStrICmp(args[i], "slam") == 0) {
        slam = 1;
      } else if (NuStrICmp(args[i], "to_origin") == 0) {
        to_origin = 1;
      } else if ((value = NuStrIStr(args[i], "jump_factor=")) != NULL) {
        jump_factor = AIParamToFloat(process, value + 12);
        if (jump_factor < 0.0f)
          jump_factor = 0.0f;
      } else if ((value = NuStrIStr(args[i], "x=")) != NULL) {
        dest.x = AIParamToFloat(process, value + 2);
      } else if ((value = NuStrIStr(args[i], "y=")) != NULL) {
        dest.y = AIParamToFloat(process, value + 2);
      } else if ((value = NuStrIStr(args[i], "z=")) != NULL) {
        dest.z = AIParamToFloat(process, value + 2);
      } else if (NuStrIStr(args[i], "to_camera") != NULL) {
        nuvec_s offset;
        dest = *(nuvec_s *)((u8 *)g_unk0095f624 + 0x11c);
        offset = v001;
        NuVecRotateY(&offset, &offset,
                     *(i32 *)((u8 *)g_unk0095f624 + 0x1fc) + 0x8000);
        NuVecScale(&offset, &offset, 5.0f);
        NuVecAdd(&dest, &offset, &dest);
      } else if (NuStrICmp(args[i], "check_terrain") == 0) {
        check_terrain = 1;
      }
    }
    if (to_origin && (obj->flags1f8 & 0x400) && obj->b3c8 != 0xff) {
      AICREATURE_s *creature =
          &(*(AICREATURE_s **)((u8 *)sys + 0x224))[obj->b3c8];
      StartBigJump(obj, &creature->pos, slam, jump_factor, 1.0f, 0, 0);
      *(AIPATHINFO *)((u8 *)obj + 0x3e8) = creature->path_info;
      *(nuvec_s *)((u8 *)obj + 0x404) = creature->pos;
    } else if (target != NULL) {
      nuvec_s *safe = &((Unk_AIPacketObj *)target)->last_safe_pos;
      dest = *safe;
      if (near_player) {
        f32 radius = obj->p4->radius + target->p4->radius;
        NuVecSub(&dest, &dest, &obj->v80);
        NuVecNorm(&dest, &dest);
        NuVecScale(&dest, &dest, radius);
        dest.y = 0.0f;
        NuVecSub(&dest, safe, &dest);
      }
      StartBigJump(obj, &dest, slam, jump_factor, 1.0f, 0, 0);
      *(AIPATHINFO *)((u8 *)obj + 0x3e8) =
          *(AIPATHINFO *)((u8 *)target + 0x3e8);
      *(nuvec_s *)((u8 *)obj + 0x404) = *(nuvec_s *)((u8 *)target + 0x404);
    } else if (dest.x != 1000000000.0 && dest.y != 1000000000.0 &&
               dest.z != 1000000000.0) {
      StartBigJump(obj, &dest, slam, jump_factor, 1.0f, check_terrain, 0);
    } else {
      StartBigJump(obj, &obj->v80, slam, jump_factor, 1.0f, check_terrain, 0);
    }
  }
  return obj->b9db != 0x1f;
}

// FUNCTION: LEGOBATMAN 0x00457750
i32 Action_SnapToPosition(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  nuvec_s pos = {0.0f, 0.0f, 0.0f};
  i32 check_terrain = 1;
  i32 rotation = 0;
  GameObject_s *obj = NULL;
  nuhspecial_s special = {0};
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  if (flags == 0)
    return 1;
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)
    obj = packet->pd0->obj;
  for (i32 i = 0; i < argc; i++) {
    char *value;
    if (NuStrIStr(args[i], "player1") != NULL ||
        NuStrIStr(args[i], "player") != NULL) {
      obj = player;
    } else if (NuStrIStr(args[i], "player2") != NULL) {
      obj = player2;
    } else if ((value = NuStrIStr(args[i], "roty")) != NULL) {
      value += NuStrLen("roty") + 1;
      rotation =
          (i32)((i32)AIParamToFloat(process, value) * (f64)(65536.0f / 360.0f));

    } else if (NuStrICmp(args[i], "UseCurrentPos") == 0) {
      if (obj != NULL)
        pos = obj->position;
    } else if (NuStrICmp(args[i], "BehindCamera") == 0) {
      if (obj != NULL) {
        nuvec_s offset = v001;
        pos = *(nuvec_s *)((u8 *)g_unk0095f624 + 0x11c);
        NuVecRotateY(&offset, &offset,
                     *(i32 *)((u8 *)g_unk0095f624 + 0x1fc) + 0x8000);
        NuVecScale(&offset, &offset, 2.0f);
        NuVecAdd(&pos, &offset, &pos);
      }
    } else if ((value = NuStrIStr(args[i], "special_xz")) != NULL) {
      char *name = value + NuStrLen("special_xz") + 1;
      NuSpecialFind(world->scn140, &special, name, 0);
      if (NuSpecialExistsFn(&special)) {
        nuvec_s *p = NuSpecialGetDrawPos(&special);
        pos.x = p->x;
        pos.z = p->z;
      }
    } else if ((value = NuStrIStr(args[i], "special")) != NULL) {
      char *name = value + NuStrLen("special") + 1;
      NuSpecialFind(world->scn140, &special, name, 0);
      if (NuSpecialExistsFn(&special)) {
        nuvec_s *p = NuSpecialGetDrawPos(&special);
        pos.x = p->x;
        pos.y = p->y;
        pos.z = p->z;
      }
    } else if ((value = NuStrIStr(args[i], "x")) != NULL) {
      value += NuStrLen("x") + 1;
      pos.x = AIParamToFloat(process, value);
    } else if ((value = NuStrIStr(args[i], "y")) != NULL) {
      value += NuStrLen("y") + 1;
      pos.y = AIParamToFloat(process, value);
    } else if ((value = NuStrIStr(args[i], "z")) != NULL) {
      value += NuStrLen("z") + 1;
      pos.z = AIParamToFloat(process, value);
    } else if (NuStrIStr(args[i], "dont_check_terrain") != NULL) {
      check_terrain = 0;
    }
  }
  if (obj == NULL)
    return 1;
  obj->position = pos;
  obj->u246 = rotation;
  obj->v80 = obj->position;
  obj->v98 = obj->position;
  obj->u246 = rotation;
  obj->yaw58 = rotation;
  obj->facing_angle = rotation;
  plr_lastpos = obj->v80;
  obj->v8c = obj->v80;
  ((Unk_AIPacketObj *)obj)->respawn_pos = obj->position;
  ((Unk_AIPacketObj *)obj)->last_safe_pos = obj->position;
  obj->saved_position = obj->position;
  obj->velocity = v000;
  InitSurfaceInfo(obj);
  if (check_terrain)
    SetObjOnSurface(obj, 0);
  return 1;
}

// Position on a sock (spline) as filled by SetSockPostion; same layout as the
// saga-pc SOCKPOSITION.
struct SnapSockPos_s {
  u8 unknown_00;
  i8 sock_index;           // 0x01
  i16 segment;             // 0x02
  f32 ratio;               // 0x04
  nuvec_s midpoint;        // 0x08
  nuvec_s camera_position; // 0x14
  u32 camera_rotation;     // 0x20
  u16 midpoint_pitch;      // 0x24
  u16 heading;             // 0x26
  u32 unknown_28;
  u32 unknown_2c;
  u32 unknown_30;
  u32 unknown_34;
};

struct SnapSock_s {
  u32 unknown_00[12];
  u16 length; // 0x30
  u16 unknown_32;
  u32 unknown_34[(0x184 - 0x34) / 4];
};

struct SnapSockSys_s {
  SnapSock_s *socks; // 0x00
};

void SetSockPostion(SnapSockSys_s *system, SnapSockPos_s *position, u32 index,
                    i32 segment, f32 ratio);
void MoveSockPosition(SnapSockSys_s *system, SnapSockPos_s *source,
                      f32 distance, SnapSockPos_s *out);
extern "C" void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecRotateZ(nuvec_s *v, nuvec_s *v0, i32 a);
i32 NuAngAdd(i32 a, i32 b);

// FUNCTION: LEGOBATMAN 0x00457ff0
i32 Action_SnapToSockPosition(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **params, i32 count,
                              i32 first_time, f32 elapsed) {
  GameObject_s *object = NULL;
  SnapSockPos_s sock_position;
  nuvec_s offset = {0.0f, 0.0f, 0.0f};
  nuvec_s ring_offset;
  f32 distance = 0.0f;
  i32 party = 0;
  i32 from_end = 0;
  i32 sock_index = 0;
  i32 index;
  i32 spread;
  i32 random_angle;
  i32 heading;
  f64 weighted_term;
  f32 base_dx;
  f32 base_dy;
  f32 dx;
  f32 dy;
  char *value;

  if (first_time != 0) {
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)
      object = packet->pd0->obj;
    for (index = 0; index < count; ++index) {
      if (NuStrIStr(params[index], "player1") != NULL ||
          NuStrIStr(params[index], "player") != NULL) {
        object = player;
      } else if (NuStrIStr(params[index], "player2") != NULL) {
        object = player2;
      } else if (NuStrIStr(params[index], "party") != NULL) {
        party = 1;
      } else if ((value = NuStrIStr(params[index], "roty")) != NULL) {
        AIParamToFloat(process, value + 5);
      } else if ((value = NuStrIStr(params[index], "distance_from_end")) !=
                 NULL) {
        distance = AIParamToFloat(process, value + 18);
        from_end = 1;
      } else if ((value = NuStrIStr(params[index], "distance")) != NULL) {
        distance = AIParamToFloat(process, value + 9);
      } else if ((value = NuStrIStr(params[index], "sock")) != NULL) {
        sock_index = (i32)AIParamToFloat(process, value + 5);
      } else if ((value = NuStrIStr(params[index], "dx")) != NULL) {
        AIParamToFloat(process, value + 3);
      } else if ((value = NuStrIStr(params[index], "dy")) != NULL) {
        AIParamToFloat(process, value + 3);
      }
    }
    if (from_end != 0) {
      sock_position.sock_index = -1;
      if (g_unk00960894->sock_sys != NULL && (u32)sock_index <= 31u) {
        SetSockPostion((SnapSockSys_s *)g_unk00960894->sock_sys, &sock_position,
                       sock_index,
                       ((SnapSockSys_s *)g_unk00960894->sock_sys)
                               ->socks[sock_index]
                               .length -
                           1,
                       1.0f);
      }
      if (sock_position.sock_index == -1)
        return 1;
    } else {
      SetSockPostion((SnapSockSys_s *)g_unk00960894->sock_sys, &sock_position,
                     sock_index, 0, 0.0f);
      if (sock_position.sock_index == -1)
        return 1;
    }
    MoveSockPosition((SnapSockSys_s *)g_unk00960894->sock_sys, &sock_position,
                     distance, &sock_position);
    weighted_term = (1.0 - (f64)NuRandFloat()) * 0.0;
    base_dx = NuRandFloat() * 0.0 + weighted_term;
    weighted_term = (1.0 - (f64)NuRandFloat()) * 0.0;
    base_dy = NuRandFloat() * 0.0 + weighted_term;
    heading = sock_position.heading;
    random_angle = NuRand(NULL) % 65536;
    for (index = 0, spread = 0; index < 8; ++index, spread += 65536) {
      if (party != 0)
        object = Player[index];
      if (object != NULL && (object->flags1fc & 1) != 0 &&
          (object->flags1fc & 0x1000) != 0) {
        dx = base_dx;
        dy = base_dy;
        if (index > 1) {
          ring_offset.x = 1.0f;
          ring_offset.y = 0.0f;
          ring_offset.z = 0.0f;
          NuVecRotateZ(&ring_offset, &ring_offset,
                       NuAngAdd(random_angle, spread / 3));
          dx = ring_offset.x + base_dx;
          dy = ring_offset.y + base_dy;
        }
        if (dx != 0.0f || dy != 0.0f) {
          offset.x = dx;
          offset.y = dy;
          offset.z = 0.0f;
          NuVecRotateX(&offset, &offset, sock_position.midpoint_pitch);
          NuVecRotateY(&offset, &offset, NuAngAdd(heading, 0x8000));
        } else {
          offset.x = offset.y = offset.z = 0.0f;
        }
        NuVecAdd(&offset, &offset, &sock_position.midpoint);
        object->position = offset;
        object->u246 = heading;
        object->v80 = object->position;
        object->v98 = object->position;
        object->u246 = heading;
        object->yaw58 = heading;
        object->facing_angle = heading;
        plr_lastpos = object->v80;
        object->v8c = object->v80;
        ((Unk_AIPacketObj *)object)->respawn_pos = object->position;
        ((Unk_AIPacketObj *)object)->last_safe_pos = object->position;
        object->saved_position = object->position;
        object->velocity = v000;
        InitSurfaceInfo(object);
        SetObjOnSurface(object, 0);
      }
      if (party == 0)
        break;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004586e0
i32 Action_SetOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                       AIPACKET_s *packet, char **args, int argc, int flags,
                       f32 time) {
  GameObject_s *opponent = NULL;
  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  if (flags == 0)
    return 1;
  GameObject_s *droids[8];
  i32 droid_count = 0;
  // GLOBAL: LEGOBATMAN 0x009c61d0
  static i32 prev_droid_ix;
  for (i32 i = 0; i < argc; i++) {
    char *value;
    if (NuStrIStr(args[i], "opponent=droid") != NULL) {
      for (i32 j = 0; j < 8; j++) {
        GameObject_s *player = Player[j];
        if (player != NULL && (player->flags1fc & 1) &&
            (player->flags1fc & 0x1000) &&
            (player->b257 == 0 || player->f1544 > 0.0f) &&
            !player->not_with_party && (player->p54->model_flags & 0x10))
          droids[droid_count++] = player;
      }
      if (droid_count != 0) {
        prev_droid_ix = (prev_droid_ix + 1) % droid_count;
        opponent = droids[prev_droid_ix];
      }
    } else if (NuStrIStr(args[i], "opponent=nearest_enemy") != NULL) {
      obj->opponent = NULL;
    } else if (NuStrIStr(args[i], "opponent=nearest_player") != NULL) {
      f32 best = g_unk00851344;
      GameObject_s *nearest = NULL;
      for (i32 j = 0; j < 8; j++) {
        GameObject_s *player = Player[j];
        if (player != NULL && (player->flags1fc & 1) &&
            (player->flags1fc & 0x1000) && (player->flags1fc & 0x80) != 0 &&
            (player->b257 == 0 || player->f1544 > 0.0f) &&
            !player->not_with_party) {
          nuvec_s d;
          f32 dist = NuVecDist(&obj->v80, &player->v80, &d);
          if (dist < best) {
            nearest = Player[j];
            best = dist;
          }
        }
      }
      if (nearest != NULL)
        opponent = nearest;
    } else if (NuStrICmp(args[i], "opponent=opponent") == 0) {
      if (packet->pe4 != NULL && packet->pe4->ai != NULL)
        opponent = packet->pe4->obj;
    } else if ((value = NuStrIStr(args[i], "opponent=")) != NULL) {
      opponent = GetNamedGameObject(sys, value + 9);
    } else if (NuStrIStr(args[i], "super_carrying") != NULL) {
      for (i32 j = 0; j < 8; j++) {
        GameObject_s *player = Player[j];
        if (player != NULL && (player->flags1fc & 1) &&
            (player->flags1fc & 0x1000) &&
            (player->b257 == 0 || player->f1544 > 0.0f) &&
            SuperCarry_Carrying(player))
          opponent = Player[j];
      }
    } else if (NuStrICmp(args[i], "last_attacker") == 0) {
      opponent = obj->last_attacker;
    } else if ((value = NuStrIStr(args[i], "opponentType")) != NULL) {
      i32 type = 0xff;
      if (g_unk00ad68ec != NULL && g_unk00ad68fc != NULL) {
        type = g_unk00ad68ec(value + 13);
        if (type != 0xff)
          type = g_unk00ad68fc(type);
      }
      // The original increments the argument index instead of j: it only
      // ever compares Obj[0] (and spins if that does not match).
      for (i32 j = 0; j < HIGHGAMEOBJECT; i++) {
        if (Obj[j].type15b0 == type) {
          opponent = &Obj[j];
          break;
        }
      }
    }
  }
  obj->opponent = opponent;
  return 1;
}

// GLOBAL: LEGOBATMAN 0x0094176c
extern CHARCONTEXTINFO *CInfo;
// GLOBAL: LEGOBATMAN 0x009c5fec
extern i32 ai_fighting;
// GLOBAL: LEGOBATMAN 0x0093b118
extern f32 aitol;
extern i32 MiniCutCam;
extern i32 g_unk009c61c4;
extern f32 FRAMETIME;
i32 SpecialMove_IsInMultiPhase(GameObject_s *object);
i32 oneAtOnce_CanAttack(GameObject_s *object, GameObject_s *opponent);
f32 oneAtOnce_GetHoldRange(GameObject_s *object);
unsigned __int64 Unk_005f10f0(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x00458c40
static i32 OpponentShouldntBeAttacked(GameObject_s *opponent) {
  if (opponent != NULL) {
    if (!(opponent->flags1fc & 1) || !(opponent->flags1fc & 0x1000) ||
        opponent->b257 != 0 ||
        (CInfo[opponent->b9db].flags & 0x20000000000) != 0 ||
        SpecialMove_IsInMultiPhase(opponent))
      return 1;
    if ((opponent->flags1fc & 0x80) && opponent->f1534 > 1.5f)
      return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00458cd0
i32 Action_AttackOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  ai_fighting = 1;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *value = NuStrIStr(args[i], "goalrange");
      if (value != NULL) {
        packet->movement_param = AIParamToFloat(process, value + 10);
      } else if ((value = NuStrIStr(args[i], "range")) != NULL) {
        packet->movement_param = AIParamToFloat(process, value + 6);
      } else if (NuStrICmp(args[i], "jediGoodie_attack") == 0) {
        process->action_data_2 = 1;
      } else if (NuStrICmp(args[i], "opponent=nearest_opponent") == 0) {
        process->action_data_1 |= 0x40;
      } else if ((value = NuStrIStr(args[i], "attack_override")) != NULL) {
        value += 16;
        if (NuStrICmp(value, "PUNCH_1") == 0)
          process->action_data_6 = 1;
        else if (NuStrICmp(value, "PUNCH_2") == 0)
          process->action_data_6 = 2;
        else if (NuStrICmp(value, "PUNCH_3") == 0)
          process->action_data_6 = 3;
        else if (NuStrICmp(value, "PUNCH_BEHIND") == 0)
          process->action_data_6 = 4;
        else if (NuStrICmp(value, "PUNCH_SPECIAL") == 0)
          process->action_data_6 = 5;
        else if (NuStrICmp(value, "BLOCK") == 0)
          process->action_data_6 = 6;
        else
          process->action_data_6 = NuStrICmp(value, "SHOOT") == 0 ? 7 : 0;
      }
    }
    process->action_data_4 = 0.2f;
  }
  if (process->action_data_6 != 0)
    obj->attack_override = (u8)process->action_data_6;

  GameObject_s *opponent = NULL;
  if (process->action_data_1 & 0x40) {
    if (packet->pd4 != NULL && packet->pd4->ai != NULL)
      opponent = packet->pd4->obj;
    obj->opponent = opponent;
  } else {
    if (packet->pe4 == NULL || packet->pe4->ai == NULL)
      return 0;
    opponent = packet->pe4->obj;
  }
  if (opponent == NULL)
    return 0;
  obj->flags140c |= 0x200;
  if (OpponentShouldntBeAttacked(opponent)) {
    if ((opponent->flags1fc & 1) && (opponent->flags1fc & 0x1000))
      packet->look_target = &opponent->position;
  } else if (MiniCutCam == 0 || g_unk009c61c4 != 0) {

    nuvec_s difference;
    f32 dist =
        NuVecDistSqr(&opponent->position, &packet->pd0->pos5c, &difference);
    if (obj->use_one_at_once) {
      if (oneAtOnce_CanAttack(obj, ((AIPACKET_s *)obj->process290)->pe4->obj)) {
        if (process->action_timer > 0.0f && (process->action_data_1 & 2)) {
          process->action_timer = process->action_timer - FRAMETIME;
        } else {
          packet->movement_param = 0.0f;
          process->action_data_1 &= ~2;
        }
      } else {
        packet->movement_param = oneAtOnce_GetHoldRange(obj);
        process->action_data_1 |= 2;
        if (Unk_005f10f0(((AIPACKET_s *)obj->process290)->pe4->obj) & 4) {
          packet->movement_param = packet->movement_param + 1.0;
          process->action_timer = 2.0f;
        } else {
          process->action_timer = 0.0f;
        }
      }
    }

    AIPACKET_s *opp_packet = (AIPACKET_s *)opponent->process290;
    f32 range;
    if (process->action_data_1 & 2) {
      if (dist <
          (packet->movement_param - aitol) * (packet->movement_param - aitol)) {

        AIMoveInstruction(
            packet, &opp_packet->last_path_position, packet->mover_height,
            (AIPATHINFO *)&opp_packet->path_set, 2, packet->movement_param);
        packet->goal_speed_mode = 0;
      } else if (dist > (packet->movement_param + aitol) *
                            (packet->movement_param + aitol)) {
        AIMoveInstruction(
            packet, &opp_packet->last_path_position, packet->mover_height,
            (AIPATHINFO *)&opp_packet->path_set, 1, packet->movement_param);
        packet->goal_speed_mode = 0;
      } else {
        packet->look_target = &opponent->position;
      }
    } else {
      range = opp_packet->mover_height + packet->movement_param +
              packet->mover_height;
      AIMoveInstruction(packet, &opp_packet->last_path_position, 0.0f,
                        (AIPATHINFO *)&opp_packet->path_set, 1, range);
      packet->goal_speed_mode = 0;
    }

    if (process->action_data_4 > 0.0f) {
      if (opponent->b9db == 0x5a)
        return 0;
      dist =
          NuVecDistSqr(&opponent->position, &packet->pd0->pos5c, &difference);
      range = process->action_data_4;
      if (!(opponent->path_flags3f6 & 1)) {
        if (0.4f > range)
          range = 0.4f;
      }
      range = opp_packet->mover_height + range +
              ((AIPACKET_s *)obj->process290)->mover_height;
      range = range * range;
      if (dist < range) {
        obj->p112c->buttons8 |= g_unk0095f72c;
        if (process->action_data_2 != 0)
          obj->flags140c |= 0x4000;
      }
    } else {
      obj->p112c->flags5a |= 2;
      obj->p112c->buttons8 |= g_unk0095f72c;
      if (process->action_data_2 != 0)
        obj->flags140c |= 0x4000;
    }
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x0093b114
extern f32 engagefiretime;
// GLOBAL: LEGOBATMAN 0x0093b110
extern f32 idealgoalrange;
// GLOBAL: LEGOBATMAN 0x009c5a08
extern i32 LSW1;
extern u32 g_unk0095f730;
i32 PartyMemberInWay(GameObject_s *object, GameObject_s *opponent);
unsigned __int64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *obj);

// FUNCTION: LEGOBATMAN 0x00459330
i32 Action_EngageOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                          AIPACKET_s *packet, char **params, i32 param_4,
                          i32 param_5, f32 param_6) {
  GameObject_s *object;
  f32 initial_fire_fraction;
  i32 explicit_fire_range = 0;
  i32 index;
  char *value;
  GameObject_s *opponent = NULL;
  Unk_AIPacketObj *api_opponent;
  nuvec_s difference;
  f32 distance_squared;
  f32 goal_range;
  f32 stopping_distance;
  f32 retreat_parameter;
  u32 character_flags_2;

  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL) {
    return 1;
  }

  object = packet->pd0->obj;
  ai_fighting = 1;
  if (param_5 != 0) {
    processor->action_data_5 = engagefiretime;
    packet->movement_param = idealgoalrange;
    initial_fire_fraction = NuRandFloat();

    for (index = 0; index < param_4; ++index) {
      value = NuStrIStr(params[index], "firerange");
      if (value != NULL) {
        processor->action_data_4 = AIParamToFloat(processor, value + 10);
        explicit_fire_range = 1;
      } else if ((value = NuStrIStr(params[index], "goalrange")) != NULL) {
        packet->movement_param = AIParamToFloat(processor, value + 10);
      } else if ((value = NuStrIStr(params[index], "minrange=")) != NULL) {
        packet->movement_param = AIParamToFloat(processor, value + 9);
        processor->action_data_1 |= 2;
      } else if (NuStrIStr(params[index], "static") != NULL) {
        packet->movement_param = 0.0f;
      } else if (NuStrIStr(params[index], "offscreen") != NULL) {
        processor->action_data_1 |= 1;
      } else if (NuStrIStr(params[index], "no_los_check") != NULL) {
        processor->action_data_1 |= 0x80;
      } else if (NuStrIStr(params[index], "no_fire_in_minicut") != NULL) {
        processor->action_data_1 |= 4;
      } else if (NuStrIStr(params[index], "circle") != NULL) {
        packet->circle_clockwise = !packet->circle_clockwise;
        processor->action_data_1 |= 8;
      } else if ((value = NuStrIStr(params[index], "fireinterval")) != NULL) {
        processor->action_data_5 = AIParamToFloat(processor, value + 13);
      } else if (NuStrIStr(params[index], "opponent=nearest_opponent") !=
                 NULL) {
        processor->action_data_1 |= 0x40;
      } else if ((value = NuStrIStr(params[index], "opponent=")) != NULL) {
        processor->action_data_3 = GetNamedGameObject(sys, value + 9);
      } else if (NuStrIStr(params[index], "instant") != NULL) {
        initial_fire_fraction = 0.0f;
      } else if ((value = NuStrIStr(params[index], "attack_override")) !=
                 NULL) {
        value += 16;
        if (NuStrICmp(value, "PUNCH_1") == 0) {
          processor->action_data_6 = 1;
        } else if (NuStrICmp(value, "PUNCH_2") == 0) {
          processor->action_data_6 = 2;
        } else if (NuStrICmp(value, "PUNCH_3") == 0) {
          processor->action_data_6 = 3;
        } else if (NuStrICmp(value, "PUNCH_BEHIND") == 0) {
          processor->action_data_6 = 4;
        } else if (NuStrICmp(value, "PUNCH_SPECIAL") == 0) {
          processor->action_data_6 = 5;
        } else if (NuStrICmp(value, "BLOCK") == 0) {
          processor->action_data_6 = 6;
        } else if (NuStrICmp(value, "SHOOT") == 0) {
          processor->action_data_6 = 7;
        } else {
          processor->action_data_6 = 0;
        }
      }
    }
    if (LSW1 != 0) {
      processor->action_data_1 |= 0x20;
    }
    processor->action_timer =
        (f32)(initial_fire_fraction * processor->action_data_5 * 0.5);
    if (!explicit_fire_range) {
      if (packet->movement_param == 0.0f) {
        processor->action_data_4 = 9999.9f;
      } else {
        processor->action_data_4 = packet->movement_param + aitol;
      }
    }
  }

  if (processor->action_data_6 != 0) {
    object->attack_override = (u8)(processor->action_data_6);
  }
  if (processor->action_data_3 != NULL) {
    opponent = (GameObject_s *)processor->action_data_3;
    if (!(opponent->flags1fc & 1) || !(opponent->flags1fc & 0x1000) ||
        (opponent->b257 != 0 && !(opponent->f1544 > 0.0f))) {
      opponent = NULL;
    }
  }
  if (opponent == NULL) {
    api_opponent =
        (processor->action_data_1 & 0x40) ? packet->pd4 : packet->pe4;
    if (api_opponent == NULL || api_opponent->ai == NULL ||
        (opponent = api_opponent->obj) == NULL) {
      return 0;
    }
  }
  object->flags140c |= 0x200;
  if (OpponentShouldntBeAttacked(opponent)) {
    if ((opponent->flags1fc & 1) && (opponent->flags1fc & 0x1000)) {
      packet->look_target = &opponent->position;
    }
  } else {
    if (opponent == NULL || (MiniCutCam != 0 && g_unk009c61c4 == 0)) {
      return 0;
    }

    distance_squared =
        NuVecDistSqr(&opponent->position, &packet->pd0->pos5c, &difference);

    if (object->use_one_at_once) {
      if (oneAtOnce_CanAttack(object,
                              ((AIPACKET_s *)object->process290)->pe4->obj)) {
        processor->action_data_1 &= (u8)(~2);
        goal_range = 0.1f;
      } else {
        goal_range = oneAtOnce_GetHoldRange(object);
        processor->action_data_1 |= 2;
      }
    } else if (packet->movement_param != 0.0f &&
               (((opponent->flags1fc & 0x80) != 0 && object->b254 == 0) ||
                (((unsigned __int64)1 << opponent->b259) &
                 g_unk00960894->api_object_sys
                     ->line_of_sight[packet->pd0->b259]) == 0)) {
      goal_range = 0.1f;
    } else {
      goal_range = packet->movement_param;
    }

    if (goal_range == 0.0f) {
      if ((object->p54->p24->flags13c & 0x100) == 0) {
        packet->look_target = &opponent->position;
      }
    } else {
      stopping_distance =
          goal_range < ((AIPACKET_s *)opponent->process290)->mover_height
              ? goal_range
              : ((AIPACKET_s *)opponent->process290)->mover_height;
      if ((object->flags1410 & 0x100000) == 0) {
        processor->action_data_1 &= (u8)(~0x10);
      }
      if ((object->flags1410 & 0x100000) != 0 &&
          (object->p54->p24->flags13c & 0x100) != 0) {
        if ((processor->action_data_1 & 0x10) != 0) {
          if (distance_squared > (goal_range + aitol) * (goal_range + aitol)) {
            processor->action_data_1 &= (u8)(~0x10);
          }
        } else if (distance_squared <
                   (goal_range - aitol) * (goal_range - aitol)) {
          processor->action_data_1 |= 0x10;
        }
        if ((processor->action_data_1 & 0x10) != 0) {
          AIMoveInstruction(
              packet, &((AIPACKET_s *)opponent->process290)->last_path_position,
              stopping_distance,
              (AIPATHINFO *)&((AIPACKET_s *)opponent->process290)->path_set, 2,
              goal_range);
          packet->goal_speed_mode = 1;
          object->flags1410 |= 0x80000;
        } else {
          AIMoveInstruction(
              packet, &((AIPACKET_s *)opponent->process290)->last_path_position,
              0.0f,
              (AIPATHINFO *)&((AIPACKET_s *)opponent->process290)->path_set, 1,
              0.01f);
          packet->goal_speed_mode = 0;
        }
      } else if ((object->p54->p24->flags13c & 0x100) != 0 &&
                 distance_squared <
                     (goal_range - aitol) * (goal_range - aitol)) {
        AIMoveInstruction(
            packet, &((AIPACKET_s *)opponent->process290)->last_path_position,
            stopping_distance,
            (AIPATHINFO *)&((AIPACKET_s *)opponent->process290)->path_set, 2,
            goal_range);
        packet->goal_speed_mode = 1;
        if ((object->p54->p24->flags13c & 0x100) != 0) {
          object->flags1410 |= 0x80000;
        }
      } else if ((processor->action_data_1 & 0x20) != 0 &&
                 distance_squared <
                     (goal_range - aitol) * (goal_range - aitol)) {
        AIMoveInstruction(
            packet, &((AIPACKET_s *)opponent->process290)->last_path_position,
            stopping_distance,
            (AIPATHINFO *)&((AIPACKET_s *)opponent->process290)->path_set, 2,
            goal_range);
        packet->goal_speed_mode = 1;
      } else if (g_unk009c5a04 == 0 && g_unk009c5a00 == 0 &&
                 distance_squared + distance_squared / 10.0 <
                     (goal_range + aitol) * (goal_range + aitol) &&
                 (processor->action_data_1 & 2) != 0) {
        retreat_parameter = aitol + packet->movement_param;
        AIMoveInstruction(
            packet, &((AIPACKET_s *)opponent->process290)->last_path_position,
            stopping_distance,
            (AIPATHINFO *)&((AIPACKET_s *)opponent->process290)->path_set, 2,
            retreat_parameter);
        packet->goal_speed_mode = 0;
      } else if (g_unk009c5a04 == 0 &&
                 distance_squared >
                     (goal_range + aitol) * (goal_range + aitol)) {
        AIMoveInstruction(
            packet, &((AIPACKET_s *)opponent->process290)->last_path_position,
            stopping_distance,
            (AIPATHINFO *)&((AIPACKET_s *)opponent->process290)->path_set, 1,
            goal_range);
        packet->goal_speed_mode = 0;
      } else if (g_unk009c5a04 != 0 &&
                 distance_squared >
                     (goal_range + aitol) * (goal_range + aitol) &&
                 (processor->action_data_1 & 2) == 0) {
        AIMoveInstruction(
            packet, &((AIPACKET_s *)opponent->process290)->last_path_position,
            stopping_distance,
            (AIPATHINFO *)&((AIPACKET_s *)opponent->process290)->path_set, 1,
            goal_range);
        packet->goal_speed_mode = 0;
      } else if ((processor->action_data_1 & 8) != 0) {
        AIMoveInstruction(
            packet, &((AIPACKET_s *)opponent->process290)->last_path_position,
            stopping_distance,
            (AIPATHINFO *)&((AIPACKET_s *)opponent->process290)->path_set, 3,
            goal_range);
        packet->goal_speed_mode = 0;
      } else if ((object->p54->p24->flags13c & 0x100) == 0) {
        packet->look_target = &opponent->position;
      }
    }

    if (MiniCutCam != 0 && (processor->action_data_1 & 4) != 0) {
      processor->action_timer =
          (f32)(NuRandFloat() * processor->action_data_5 + 2.0);
    } else {
      processor->action_timer -= param_6;
    }
    if ((((unsigned __int64)1 << opponent->b259) &
         g_unk00960894->api_object_sys->line_of_sight[object->b259]) == 0 &&
        (processor->action_data_1 & 0x80) == 0) {
      return 0;
    }
    character_flags_2 = object->p54->p24->flags13c & 0x100;
    if (character_flags_2 != 0 && (object->flags1410 & 0x100000) != 0) {
      return 0;
    }
    if (object->b254 == 0 && (processor->action_data_1 & 1) == 0) {
      return 0;
    }
    if (!(distance_squared <
          processor->action_data_4 * processor->action_data_4)) {
      return 0;
    }
    if (character_flags_2 == 0) {
      packet->look_target = &opponent->position;
    }
    if (opponent->b257 == 0) {
      object->fire_target13b8 = opponent;
      if (processor->action_timer <= 0.0f) {
        processor->action_timer =
            (f32)(NuRandFloat() * processor->action_data_5 +
                  processor->action_data_5 * 0.5);
        if (PartyMemberInWay(object, opponent) == 0) {
          if (oneAtOnce_CanAttack(object, opponent)) {
            if (g_unk00962144 != 0) {
              if (PlayerItems_GetAllCarriedItemFlags(object) & 0x10000000)
                object->p112c->buttons8 |= g_unk0095f730;
              else
                object->p112c->buttons8 |= g_unk0095f72c;
            } else if (object->p54->p24->flags144 & 2) {
              object->p112c->buttons8 |= g_unk0095f730;
            } else {
              object->p112c->buttons8 |= g_unk0095f72c;
            }
          }
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00459fb0
i32 Action_ShootAtOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                           AIPACKET_s *packet, char **params, i32 param_4,
                           i32 param_5, f32 param_6) {
  GameObject_s *object;
  f32 fraction;
  i32 explicit_range;
  i32 index;
  char *value;
  GameObject_s *opponent;
  nuvec_s difference;
  f32 distance;
  i32 outside_arc;
  nuvec_s relative;

  explicit_range = 0;
  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL) {
    return 1;
  }
  object = packet->pd0->obj;
  if (param_5 != 0) {
    processor->action_data_5 = engagefiretime;
    fraction = NuRandFloat();
    for (index = 0; index < param_4; ++index) {
      if ((value = NuStrIStr(params[index], "firerange")) != NULL) {
        processor->action_data_4 = AIParamToFloat(processor, value + 10);
        explicit_range = 1;
      } else if (NuStrIStr(params[index], "offscreen") != NULL) {
        processor->action_data_1 |= 1;
      } else if (NuStrIStr(params[index], "no_fire_in_minicut") != NULL) {
        processor->action_data_1 |= 4;
      } else if ((value = NuStrIStr(params[index], "fireinterval")) != NULL) {
        processor->action_data_5 = AIParamToFloat(processor, value + 13);
      } else if ((value = NuStrIStr(params[index], "opponent=")) != NULL) {
        processor->action_data_3 = GetNamedGameObject(sys, value + 9);
      } else if (NuStrIStr(params[index], "instant") != NULL) {
        fraction = 0.0f;
      } else if (NuStrICmp(params[index], "frontArcOnly") == 0) {
        processor->action_data_2 = 1;
      } else if (NuStrIStr(params[index], "no_los_check") != NULL) {
        processor->action_data_1 |= 0x80;
      }
    }
    processor->action_timer = fraction * processor->action_data_5;
    if (!explicit_range) {
      if (packet->movement_param == 0.0f) {
        processor->action_data_4 = 9999.9f;
      } else {
        processor->action_data_4 = packet->movement_param + aitol;
      }
    }
  }
  opponent = (GameObject_s *)processor->action_data_3;
  if (opponent == NULL || !(opponent->flags1fc & 1) ||
      !(opponent->flags1fc & 0x1000) ||
      (opponent->b257 != 0 && !(opponent->f1544 > 0.0f))) {
    if (packet->pe4 == NULL || packet->pe4->ai == NULL ||
        (opponent = packet->pe4->obj) == NULL) {
      return 0;
    }
  }

  distance =
      NuVecDistSqr(&packet->pd0->pos5c, &opponent->position, &difference);
  object->flags140c |= 0x200;
  outside_arc = processor->action_data_2;
  if (outside_arc != 0) {
    NuVecSub(&relative, &opponent->position, &packet->pd0->pos5c);
    NuVecRotateY(&relative, &relative,
                 -(i32) * (u16 *)((char *)packet->pd0 + 0x246));
    if (relative.z > 0.0f) {
      outside_arc = 0;
    }
  }
  if ((((unsigned __int64)1 << opponent->b259) &
       g_unk00960894->api_object_sys->line_of_sight[object->b259]) == 0 &&
      !(processor->action_data_1 & 0x80)) {
    return 0;
  }
  if (object->b254 == 0 && (processor->action_data_1 & 1) == 0) {
    return 0;
  }
  if (!(distance < processor->action_data_4 * processor->action_data_4)) {
    return 0;
  }
  if (opponent->b257 != 0 && !(opponent->f1544 > 0.0f)) {
    return 0;
  }
  if (outside_arc != 0) {
    return 0;
  }
  packet->look_target = &opponent->position;
  if (MiniCutCam != 0 && (processor->action_data_1 & 4) != 0) {
    processor->action_timer =
        (f32)(NuRandFloat() * processor->action_data_5 + 2.0);
  } else {
    processor->action_timer -= param_6;
  }
  if (opponent->b257 == 0 && processor->action_timer <= 0.0f) {
    processor->action_timer = (f32)(NuRandFloat() * processor->action_data_5 +
                                    processor->action_data_5 * 0.5);
    if (PartyMemberInWay(object, opponent) == 0) {
      object->p112c->buttons8 |= g_unk0095f72c;
      object->fire_target13b8 = opponent;
    }
  }
  return 0;
}

int NuSpecialFindSubstr(nugscn_s *scene, nuhspecial_s *dest, char *pattern,
                        int capacity, int flags);

// FUNCTION: LEGOBATMAN 0x0045a490
i32 Action_EngageObject(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                        AIPACKET_s *packet, char **params, i32 param_4,
                        i32 param_5, f32 param_6) {
  GameObject_s *object;
  i32 nearest = 0;
  char *name = NULL;
  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL) {
    return 1;
  }

  object = packet->pd0->obj;
  if (param_5 != 0) {
    i32 index;
    nuhspecial_s special;
    packet->movement_param = idealgoalrange;
    processor->action_data_5 = engagefiretime;

    for (index = 0; index < param_4; ++index) {
      char *value = NuStrIStr(params[index], "name");
      if (value != NULL) {
        name = value + 5;
      } else if ((value = NuStrIStr(params[index], "fireinterval")) != NULL) {
        processor->action_data_5 = AIParamToFloat(processor, value + 13);
      } else if (NuStrIStr(params[index], "nearest") != NULL) {
        nearest = 1;
      } else if (NuStrIStr(params[index], "predictive") != NULL) {
        processor->action_data_1 = 1;
      }
    }

    processor->action_timer = NuRandFloat() * processor->action_data_5;
    if (name != NULL) {
      if (nearest != 0) {
        nuhspecial_s specials[50];
        i32 special_count =
            NuSpecialFindSubstr(g_unk00960894->scn140, specials, name, 50, 0);
        if (special_count != 0) {
          f32 nearest_distance = 1.0e9f;
          nuvec_s difference;
          for (index = 0; index < special_count; ++index) {
            nuvec_s *position = NuSpecialGetDrawPos(&specials[index]);
            f32 distance =
                NuVecDistSqr(&packet->pd0->pos5c, position, &difference);
            if (distance < nearest_distance) {
              nearest_distance = distance;
              processor->action_data_3 = position;
            }
          }
        }
      } else {
        if (NuSpecialFind(g_unk00960894->scn140, &special, name, 1) != 0) {
          processor->action_data_3 = NuSpecialGetDrawPos(&special);
        }
      }
    }

    if (processor->action_data_3 != NULL) {
      object->flags140c |= 0x100000;
      object->f1204 = NuRandFloat() * processor->action_data_5;
    }
  }

  if (processor->action_data_3 == NULL) {
    return 0;
  }

  packet->look_target = (nuvec_s *)processor->action_data_3;
  processor->action_timer -= param_6;
  object->aim_target = *(nuvec_s *)processor->action_data_3;
  object->flags140c |= 0x80000;
  object->flags140c |= 0x200;
  if (processor->action_timer <= 0.0f) {
    object->predictive_aim = processor->action_data_1;
    processor->action_timer = NuRandFloat() * processor->action_data_5 +
                              processor->action_data_5 * 0.5;
    object->p112c->buttons8 |= g_unk0095f72c;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0045a990
i32 Action_FollowDirection(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **params, i32 param_count,
                           i32 first_time, f32 dt) {
  AILOCATOR_s *start = NULL;
  AILOCATOR_s *end = NULL;
  GameObject_s *obj;
  f32 random;
  nuvec_s dest;
  nuvec_s diff;
  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL)
    return 1;
  obj = packet->pd0->obj;
  if (first_time) {
    process->action_pos.x = 0.0f;
    process->action_pos.y = 0.0f;
    process->action_pos.z = 1.0f;
    random = NuRandFloat();
    for (i32 i = 0; i < param_count; i++) {
      char *value;
      if ((value = NuStrIStr(params[i], "start=")) != NULL)
        start = AIPathFindLocator(sys, value + 6);
      else if ((value = NuStrIStr(params[i], "end=")) != NULL)
        end = AIPathFindLocator(sys, value + 4);
      else if ((value = NuStrIStr(params[i], "firerange")) != NULL)
        process->follow_direction_fire_range =
            AIParamToFloat(process, value + 10);
      else if ((value = NuStrIStr(params[i], "fireinterval")) != NULL)
        process->follow_direction_fire_interval =
            AIParamToFloat(process, value + 13);
    }
    if (start != NULL && end != NULL) {
      NuVecSub(&process->action_pos, (nuvec_s *)((u8 *)end + 0x10),
               (nuvec_s *)((u8 *)start + 0x10));
      NuVecNorm(&process->action_pos, &process->action_pos);
    }
    process->action_timer = process->follow_direction_fire_interval * random;
    NuVecScale(&process->action_pos, &process->action_pos, direction_scale);
  }
  NuVecAdd(&dest, &obj->position, &process->action_pos);
  AIMoveInstruction(packet, &dest, 0.0f, NULL, 1, 0.0f);
  if (process->follow_direction_fire_range > 0.0f) {
    Unk_AIPacketObj *opp = packet->pe4;
    if (opp != NULL && opp->ai != NULL && opp->obj != NULL) {
      f32 dist = NuVecDistSqr(&packet->pd0->pos5c, &opp->pos5c, &diff);
      if ((g_unk00960894->api_object_sys->line_of_sight[obj->b259] &
           ((unsigned __int64)1 << packet->pe4->b259)) != 0 &&
          obj->b254 != 0 &&
          dist < process->follow_direction_fire_range *
                     process->follow_direction_fire_range) {
        if (packet->pe4->b257 == 0 || packet->pe4->obj->f1544 > 0.0f) {
          process->action_timer -= dt;
          if (packet->pe4->b257 == 0 && process->action_timer <= 0.0f) {
            process->action_timer =
                process->follow_direction_fire_interval * 0.5 +
                NuRandFloat() * process->follow_direction_fire_interval;
            obj->p112c->buttons8 |= g_unk0095f72c;
            obj->fire_target13b8 = packet->pe4->obj;
          }
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0045af10
i32 Action_SetIgnorePlayerItemsTargetting(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char **args,
                                          int argc, int flags, f32 time) {
  GameObject_s *obj = 0;
  u32 ignore = 0;
  i32 reset = 0;
  Unk_AIPacketObj *api;
  char *s;
  i32 i;
  if (flags) {
    if (packet && packet->pd0 && packet->pd0->obj)
      obj = packet->pd0->obj;
    for (i = 0; i < argc; i++) {
      if ((s = NuStrIStr(args[i], "character="))) {
        if (GetNamedAPIObjectFn && (api = GetNamedAPIObjectFn(sys, s + 10)))
          obj = api->obj;
        else
          obj = 0;
      } else if (NuStrIStr(args[i], "RESET")) {
        reset = 1;
      } else if ((s = NuStrIStr(args[i], "ignore="))) {
        if (!NuStrICmp(s + 7, "all"))
          ignore |= 1;
      }
    }
    if (reset == 1)
      obj->flags1430 = ignore;
    else if (obj)
      obj->flags1430 |= ignore;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045b070
i32 Action_SetInvulnerable(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time) {
  u32 except = 0;
  i32 enabled = 1;
  i32 type_count = 0;
  i32 still_take_hit = 0;
  GameObject_s *obj = NULL;
  i32 types[10];
  if (flags == 0)
    return 1;
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)
    obj = packet->pd0->obj;
  for (i32 i = 0; i < argc; i++) {
    char *value = NuStrIStr(args[i], "type");
    if (value != NULL) {
      if (g_unk00ad68ec != NULL && g_unk00ad68fc != NULL) {
        i32 local_type = g_unk00ad68ec(value + 5);
        if (local_type != 0xff) {
          i32 global_type = g_unk00ad68fc(local_type);
          if (global_type != -1 && type_count < 10)
            types[type_count++] = global_type;
        }
      }
    } else if ((value = NuStrIStr(args[i], "character=")) != NULL) {
      obj = GetNamedGameObjectInl(sys, value + 10);
    } else if ((value = NuStrIStr(args[i], "except=")) != NULL) {
      value += 7;
      if (NuStrICmp(value, "ALL") == 0)
        except = 0xffffffff;
      else if (NuStrICmp(value, "HIT_BY_AI") == 0)
        except |= 2;
      else if (NuStrICmp(value, "HIT_BY_PLAYER") == 0)
        except |= 4;
      else if (NuStrICmp(value, "HIT_BY_GOODY") == 0)
        except |= 8;
      else if (NuStrICmp(value, "HIT_BY_BADDY") == 0)
        except |= 0x10;
      else if (NuStrICmp(value, "HIT_BY_NEUTRAL") == 0)
        except |= 0x20;
      else if (NuStrICmp(value, "PUNCH") == 0)
        except |= 0x40;
      else if (NuStrICmp(value, "BOLT") == 0)
        except |= 0x80;
      else if (NuStrICmp(value, "STREAK") == 0)
        except |= 0x100;
      else if (NuStrICmp(value, "SLAM") == 0)
        except |= 0x200;
      else if (NuStrICmp(value, "ZAP") == 0)
        except |= 0x400;
      else if (NuStrICmp(value, "BASH") == 0)
        except |= 0x2000;
      else if (NuStrICmp(value, "HITBYWHIP") == 0)
        except |= 0x8000;
      else if (NuStrICmp(value, "HITBYTHROWNITEM") == 0)
        except |= 0x20000;
      else if (NuStrICmp(value, "TORPEDO") == 0)
        except |= 0x100000;
      else if (NuStrICmp(value, "DRAGBOMB") == 0)
        except |= 0x200000;
    } else if ((value = NuStrIStr(args[i], "include=")) != NULL) {
      value += 8;
      if (NuStrICmp(value, "HIT_BY_AI") == 0)
        except &= ~2;
      else if (NuStrICmp(value, "HIT_BY_PLAYER") == 0)
        except &= ~4;
      else if (NuStrICmp(value, "HIT_BY_GOODY") == 0)
        except &= ~8;
      else if (NuStrICmp(value, "HIT_BY_BADDY") == 0)
        except &= ~0x10;
      else if (NuStrICmp(value, "HIT_BY_NEUTRAL") == 0)
        except &= ~0x20;
      else if (NuStrICmp(value, "PUNCH") == 0)
        except &= ~0x40;
      else if (NuStrICmp(value, "BOLT") == 0)
        except &= ~0x80;
      else if (NuStrICmp(value, "STREAK") == 0)
        except &= ~0x100;
      else if (NuStrICmp(value, "SLAM") == 0)
        except &= ~0x200;
      else if (NuStrICmp(value, "ZAP") == 0)
        except &= ~0x400;
      else if (NuStrICmp(value, "BASH") == 0)
        except &= ~0x2000;
      else if (NuStrICmp(value, "HITBYWHIP") == 0)
        except &= ~0x8000;
      else if (NuStrICmp(value, "HITBYTHROWNITEM") == 0)
        except &= ~0x20000;
      else if (NuStrICmp(value, "TORPEDO") == 0)
        except &= ~0x100000;
      else if (NuStrICmp(value, "DRAGBOMB") == 0)
        except &= ~0x200000;
    } else if (NuStrICmp(args[i], "FALSE") == 0) {
      enabled = 0;
    } else if (NuStrICmp(args[i], "still_do_take_hit_anim") == 0) {
      still_take_hit = 1;
    }
  }
  if (type_count != 0) {
    GameObject_s *candidate = Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, candidate++) {
      if (!(candidate->flags1fc & 1) || !(candidate->flags1fc & 0x1000))
        continue;
      for (i32 j = 0; j < type_count; j++) {
        if (candidate->type15b0 == types[j]) {
          candidate->invulnerable_except = except;
          if (enabled) {
            candidate->invulnerable = 1;
            candidate->still_do_take_hit_anim = still_take_hit;
          } else {
            candidate->invulnerable = 0;
          }
        }
      }
    }
  } else if (obj != NULL) {
    obj->invulnerable_except = except;
    if (enabled) {
      obj->invulnerable = 1;
      obj->still_do_take_hit_anim = still_take_hit;
    } else {
      obj->invulnerable = 0;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045b7e0
i32 Action_DontAvoidCharacter(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  i32 enabled = 1;
  GameObject_s *dont_avoid = 0;
  GameObject_s *obj = 0;
  Unk_AIPacketObj *api;
  char *s;
  i32 i;
  if (flags) {
    if (packet && packet->pd0 && packet->pd0->obj)
      obj = packet->pd0->obj;
    for (i = 0; i < argc; i++) {
      if (NuStrIStr(args[i], "character=myself")) {
      } else if ((s = NuStrIStr(args[i], "character="))) {
        if (GetNamedAPIObjectFn && (api = GetNamedAPIObjectFn(sys, s + 10)))
          obj = api->obj;
        else
          obj = 0;
      } else if (NuStrIStr(args[i], "dont_avoid=myself")) {
        dont_avoid = obj;
      } else if ((s = NuStrIStr(args[i], "dont_avoid="))) {
        if (GetNamedAPIObjectFn && (api = GetNamedAPIObjectFn(sys, s + 11)))
          dont_avoid = api->obj;
        else
          dont_avoid = 0;
      } else if (!NuStrICmp(args[i], "FALSE")) {
        enabled = 0;
      }
    }
    if (obj && dont_avoid)
      *(GameObject_s **)(obj->process290 + 0xf4) = enabled ? dont_avoid : 0;
  }
  return 1;
}

struct GIZAIMESSAGE_s {
  u8 pad0[0x28];
  f32 value; // 0x28
};

extern GIZAIMESSAGESYS_s *gizaimessagesys;
void LoseHitPoints(GameObject_s *obj, i32 amount);

float SeekValF(float current, float target, float step);

static inline f32 RunSpeedFabs(f32 f) {
  u32 bits = *(u32 *)&f & 0x7fffffff;
  return *(f32 *)&bits;
}

struct Unk0045c150Item {
  char pad0[0x80];
  char name[0x10];        // 0x80
  nuvec_s lower_position; // 0x90
  nuvec_s hook_origin;    // 0x9c
  nuvec_s upper_position; // 0xa8
  char padb4[0xe8 - 0xb4];
  u16 unknown_bits : 6;
  u16 active : 1; // 0xe8:6
  u16 visible : 1;
  u16 in_use : 1; // 0xe8:8
  char padea[0x104 - 0xea];
};
struct Unk0045c150World {
  char pad0[0x4798];
  Unk0045c150Item *items;
  i32 count;
};
extern Unk0045c150World *WORLD;

// FUNCTION: LEGOBATMAN 0x0045c0b0
static Unk0045c150Item *LocalGetRandomSpawnZipUp(Unk0045c150Item **zipups,
                                                 i32 count) {
  i32 index;
  i32 selection;
  Unk0045c150Item *result;
  i32 eligible[32];
  i32 eligible_count;
  eligible_count = 0;
  result = 0;
  if (count > 32) {
    count = 32;
  }
  for (index = 0; index < count; ++index) {
    if (zipups[index] != 0 && zipups[index]->active) {
      eligible[eligible_count++] = index;
    }
  }
  if (eligible_count != 0) {
    selection = qrand() / (65535 / eligible_count + 1);
    result = zipups[selection];
    zipups[selection] = 0;
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x0045c150
static Unk0045c150Item *FindSpawnZipUp(char *name) {
  i32 index;
  Unk0045c150Item *zipup = WORLD->items;
  for (index = 0; index < WORLD->count; ++index, ++zipup) {
    if (zipup->active && zipup->visible && NuStrICmp(name, zipup->name) == 0) {
      return zipup;
    }
  }
  return 0;
}

GameObject_s *AddDynamicCreature(i32 type, nuvec_s *pos, i32 angle,
                                 char *script, AIPATHINFO *path_info,
                                 void *group, i32 set_on_surface, void *spline,
                                 nuvec_s *spline_offset, i32 spline_mode,
                                 i32 creature_set, void *item);
i32 RailSys_CreateRailCreature(void *sys, char *obj, i32 arg);
void Rail_SetRailSpecial(void *list, i32 index, void *special);

inline u16 Unk_TypeByName_0045c1d0(char *name) {
  if (g_unk00ad68ec)
    return g_unk00ad68ec(name);
  return 0;
}

// STUB: LEGOBATMAN 0x0045c1d0
i32 Action_CreateRailCreature(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  i32 driver = -1;
  i32 passenger = -1;
  nuhspecial_s special = {0};
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  char name[0x40] = "default";
  i32 set = -1;
  if (flags != 0 && argc > 0) {
    i32 i = 0;
    do {
      char *value;
      if ((value = NuStrIStr(args[i], "driver_type")) != NULL) {
        value += NuStrLen("driver_type") + 1;
        if (g_unk00ad68ec != NULL && g_unk00ad68fc != NULL) {
          driver = Unk_TypeByName_0045c1d0(value);
          if ((u16)driver != 0xff)
            driver = (u16)g_unk00ad68fc(driver);
        }
      } else if ((value = NuStrIStr(args[i], "passenger_type")) != NULL) {
        value += NuStrLen("passenger_type") + 1;
        if (g_unk00ad68ec != NULL && g_unk00ad68fc != NULL) {
          passenger = Unk_TypeByName_0045c1d0(value);
          if ((u16)passenger != 0xff)
            passenger = (u16)g_unk00ad68fc(passenger);
        }
      } else if ((value = NuStrIStr(args[i], "obj")) != NULL) {
        NuSpecialFind(world->scn140, &special, value + 4, 0);
      } else if ((value = NuStrIStr(args[i], "scriptname")) != NULL) {
        value += NuStrLen("scriptname") + 1;
        NuStrNCpy(name, value, 0x40);
      } else if ((value = NuStrIStr(args[i], "addtoset=")) != NULL) {
        set = (i32)AIParamToFloat(process, value + 9);
      }
      i++;
    } while (i < argc);
    if ((i16)driver != -1 && NuSpecialExistsFn(&special)) {
      GameObject_s *obj = AddDynamicCreature((i16)driver, &v000, 0, name, NULL,
                                             NULL, 0, NULL, NULL, 0, set, NULL);
      i32 idx = RailSys_CreateRailCreature(*(void **)((u8 *)world + 0x528c),
                                           (char *)obj, (i16)passenger);
      if (idx != -1)
        Rail_SetRailSpecial(*(void **)((u8 *)world + 0x528c), idx, &special);
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045d520
i32 Action_SetRunSpeed(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                       AIPACKET_s *packet, char **args, int argc, int flags,
                       f32 time) {
  f32 multiplier = 1.0f;
  f32 maximum = 1000000000.0f;
  i32 multiply = 0;
  f32 minimum = 0.0f;
  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  if (flags != 0) {
    f32 speed = 1000000000.0f;
    if (argc != 0)
      for (i32 i = 0; i < argc; i++) {
        char *value = NuStrIStr(args[i], "multiply=");
        if (value != NULL) {
          multiplier = AIParamToFloat(process, value + 9);
          multiply = 1;
        } else if (NuStrICmp(args[i], "max=default") == 0)
          maximum = obj->p54->p24->run_speed;
        else if (NuStrICmp(args[i], "default") == 0)
          speed = obj->p54->p24->run_speed;
        else if (NuStrICmp(args[i], "clear") == 0) {
        } else if ((value = NuStrIStr(args[i], "max=")) != NULL)
          maximum = AIParamToFloat(process, value + 4);
        else if ((value = NuStrIStr(args[i], "min=")) != NULL)
          minimum = AIParamToFloat(process, value + 4);
        else if ((value = NuStrIStr(args[i], "seek=")) != NULL)
          process->action_data_4 = AIParamToFloat(process, value + 5);
        else if (NuStrIStr(args[i], "player_run_speed") != NULL)
          speed = player->p54->p24->run_speed;
        else
          speed = AIParamToFloat(process, args[i]);
      }
    minimum = RunSpeedFabs(minimum);
    maximum = RunSpeedFabs(maximum);
    if (process->action_data_4 == 0.0f) {
      if (multiply) {
        if (obj->run_speed_override == 1000000000.0f)
          obj->run_speed_override = obj->p54->p24->run_speed;
        obj->run_speed_override = multiplier * obj->run_speed_override;
        if (obj->run_speed_override < 0.0f) {
          if (obj->run_speed_override < -maximum)
            obj->run_speed_override = -maximum;
          else if (maximum > minimum && obj->run_speed_override > -minimum)
            obj->run_speed_override = -minimum;
        } else {
          if (obj->run_speed_override > maximum)
            obj->run_speed_override = maximum;
          else if (maximum > minimum && obj->run_speed_override < minimum)
            obj->run_speed_override = minimum;
        }
      } else
        obj->run_speed_override = speed;
      return 1;
    }
    if (multiply) {
      if (obj->run_speed_override == 1000000000.0f)
        process->action_data_5 = obj->p54->p24->run_speed;
      process->action_data_5 *= multiplier;
      if (process->action_data_5 < 0.0f) {
        if (process->action_data_5 < -maximum)
          process->action_data_5 = -maximum;
        else if (maximum > minimum && process->action_data_5 > -minimum)
          process->action_data_5 = -minimum;
      } else {
        if (process->action_data_5 > maximum)
          process->action_data_5 = maximum;
        else if (maximum > minimum && process->action_data_5 < minimum)
          process->action_data_5 = minimum;
      }
    } else
      process->action_data_5 = speed;
  }
  if (process->action_data_4 > 0.0f &&
      obj->run_speed_override < 1000000000.0f) {
    obj->run_speed_override =
        SeekValF(obj->run_speed_override, process->action_data_5,
                 process->action_data_4);
    if (RunSpeedFabs(obj->run_speed_override - process->action_data_5) <
        0.01f) {
      obj->run_speed_override = process->action_data_5;
      return 1;
    }
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045dc80
i32 Action_SetHitPoints(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **params, i32 param_count,
                        i32 first_time, f32 dt) {
  GameObject_s *obj = NULL;
  i32 set_max = 1;
  i32 hp = -1;
  i32 min = -1;
  i32 max = -1;
  i32 decrement = 0;
  i32 max_hp = -1;
  if (!first_time)
    return 1;
  if (packet != NULL && packet->pd0 != NULL)
    obj = packet->pd0->obj;
  for (i32 i = 0; i < param_count; i++) {
    char *value;
    if ((value = NuStrIStr(params[i], "character=")) != NULL) {
      value += NuStrLen("character=");
      Unk_AIPacketObj *api;
      if (GetNamedAPIObjectFn != NULL &&
          (api = GetNamedAPIObjectFn(sys, value)) != NULL)
        obj = api->obj;
      else
        obj = NULL;
    } else if ((value = NuStrIStr(params[i], "messageval=")) != NULL) {
      value += NuStrLen("messageval=");
      GIZAIMESSAGE_s *msg = CheckGizAIMessage(gizaimessagesys, value, NULL);
      if (msg != NULL)
        hp = (i32)msg->value;
    } else if ((value = NuStrIStr(params[i], "decrement=")) != NULL) {
      value += NuStrLen("decrement=");
      decrement = (i32)AIParamToFloat(process, value);
    } else if ((value = NuStrIStr(params[i], "max_hit_points=")) != NULL) {
      value += NuStrLen("max_hit_points=");
      max_hp = (i32)AIParamToFloat(process, value);
    } else if (NuStrICmp(params[i], "dont_set_max") == 0) {
      set_max = 0;
    } else if ((value = NuStrIStr(params[i], "min")) != NULL) {
      value += NuStrLen("min") + 1;
      min = (i32)AIParamToFloat(process, value);
    } else if ((value = NuStrIStr(params[i], "max")) != NULL) {
      value += NuStrLen("max") + 1;
      max = (i32)AIParamToFloat(process, value);
    } else if (NuStrICmp(params[i], "default") != 0) {
      hp = (i32)AIParamToFloat(process, params[i]);
    }
  }
  if (obj != NULL) {
    i32 lose = 0;
    if (decrement != 0) {
      i32 cur = obj->current_hp;
      hp = cur - decrement;
      if (hp < 0)
        hp = 0;
      lose = cur - hp;
    } else if (min != -1 && max != -1 && max >= min) {
      hp = qrand() / (0xffff / (max - min + 1) + 1) + min;
    } else if (hp == -1 && max_hp == -1) {
      hp = obj->p54->p24->b226;
    }
    if (max_hp >= 0)
      obj->hitpoints = max_hp;
    else if (set_max)
      obj->hitpoints = hp;
    if (hp >= 0) {
      if (lose != 0) {
        LoseHitPoints(obj, lose);
        return 1;
      }
      obj->current_hp = hp;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045e190
i32 Action_SetMessage(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char **params, i32 param_count,
                      i32 first_time, f32 dt) {
  f32 amount = 0.0f;
  i32 op = 0;
  char *name = NULL;
  if (first_time && gizaimessagesys != NULL && param_count > 0) {
    for (i32 i = 0; i < param_count; i++) {
      char *value;
      if ((value = NuStrIStr(params[i], "name=")) != NULL) {
        name = value + NuStrLen("name=");
      } else if (NuStrICmp(params[i], "value=hitpoints") == 0) {
        if (packet != NULL && packet->pd0 != NULL)
          amount = packet->pd0->obj->current_hp;
      } else if ((value = NuStrIStr(params[i], "value=")) != NULL) {
        value += NuStrLen("value=");
        amount = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[i], "increment=")) != NULL) {
        value += NuStrLen("increment=");
        amount = AIParamToFloat(process, value);
        op = 1;
      } else if ((value = NuStrIStr(params[i], "decrement=")) != NULL) {
        value += NuStrLen("decrement=");
        amount = AIParamToFloat(process, value);
        op = -1;
      } else if ((value = NuStrIStr(params[i], "bit=")) != NULL) {
        value += NuStrLen("bit=");
        amount = AIParamToFloat(process, value);
        op = 2;
      } else if (NuStrICmp(params[i], "negate") == 0) {
        op = 3;
      }
    }
    if (name != NULL) {
      GIZAIMESSAGE_s *msg = CheckGizAIMessage(gizaimessagesys, name, NULL);
      if (msg != NULL) {
        switch (op) {
        case -1:
          msg->value -= amount;
          break;
        case 0:
          msg->value = amount;
          break;
        case 1:
          msg->value = msg->value + amount;
          break;
        case 2: {
          i32 bit = (i32)amount - 1;
          if ((u32)bit <= 31)
            msg->value = (f32)((1 << bit) | (i32)msg->value);
          break;
        }
        case 3:
          msg->value = -msg->value;
          break;
        }
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045e500
i32 Action_SetScriptParam(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  f32 amount = 0.0f;
  i32 operation = 0;
  i32 index = -1;
  if (flags && argc != 0 && process->script != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *value = NuStrIStr(args[i], "name=");
      if (value != 0) {
        value += 5;
        for (i32 j = 0; j < 4; j++) {
          if (NuStrICmp(process->script->params[j].name, value) == 0) {
            index = j;
            break;
          }
        }
      } else if ((value = NuStrIStr(args[i], "ix=")) != 0) {
        index = (i32)AIParamToFloat(process, value + 3);
        if (index >= 4)
          index = -1;
      } else if ((value = NuStrIStr(args[i], "value=")) != 0) {
        amount = AIParamToFloat(process, value + 6);
      } else if ((value = NuStrIStr(args[i], "increment=")) != 0) {
        amount = AIParamToFloat(process, value + 10);
        operation = 1;
      } else if ((value = NuStrIStr(args[i], "decrement=")) != 0) {
        amount = AIParamToFloat(process, value + 10);
        operation = -1;
      }
    }
    if (index >= 0) {
      switch (operation) {
      case 0:
        process->params[index] = amount;
        break;
      case 1:
        process->params[index] = process->params[index] + amount;
        break;
      case -1:
        process->params[index] -= amount;
        break;
      }
    }
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x009c596c
extern f32 DEFAULT_MOVE_RANGE;

i32 PARTLookupType(char *name);
i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// FUNCTION: LEGOBATMAN 0x0045eac0
i32 Action_AddPartDebris(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **params, i32 param_count,
                         i32 first_time, f32 dt) {
  nuvec_s offset;
  nuvec_s pos;
  i32 type = -1;
  GameObject_s *obj = NULL;
  offset.x = 0.0f;
  offset.y = 0.0f;
  offset.z = 0.0f;
  if (first_time) {
    for (i32 i = 0; i < param_count; i++) {
      char *value;
      if ((value = NuStrIStr(params[i], "name")) != NULL)
        type = PARTLookupType(value + 5);
      else if ((value = NuStrIStr(params[i], "dx=")) != NULL)
        offset.x = AIParamToFloat(process, value + 3);
      else if ((value = NuStrIStr(params[i], "dy=")) != NULL)
        offset.y = AIParamToFloat(process, value + 3);
      else if ((value = NuStrIStr(params[i], "dz=")) != NULL)
        offset.z = AIParamToFloat(process, value + 3);
      else if ((value = NuStrIStr(params[i], "x=")) != NULL)
        pos.x = AIParamToFloat(process, value + 2);
      else if ((value = NuStrIStr(params[i], "y=")) != NULL)
        pos.y = AIParamToFloat(process, value + 2);
      else if ((value = NuStrIStr(params[i], "z=")) != NULL)
        pos.z = AIParamToFloat(process, value + 2);
      else if ((value = NuStrIStr(params[i], "character=")) != NULL) {
        obj = GetNamedGameObject(sys, value + 10);
        if (obj != NULL)
          pos = obj->v80;
      } else if (NuStrIStr(params[i], "me") != NULL) {
        if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)
          obj = packet->pd0->obj;
        pos = obj->v80;
      } else if ((value = NuStrIStr(params[i], "locator=")) != NULL) {
        AILOCATOR_s *loc = AIPathFindLocator(sys, value + 8);
        if (loc != NULL)
          pos = *(nuvec_s *)((u8 *)loc + 0x10);
      }
    }
    if (type != -1) {
      NuVecAdd(&pos, &pos, &offset);
      AddFiniteShotPART(type, &pos, 1);
    }
  }
  return 1;
}

// PART view for GuidedMissile_Move (LB1 PART_s is 0x250 bytes; offsets from
// the disassembly).
struct Unk0045ef10Part {
  nuvec_s mtx_rows[3]; // 0x00, transform rows
  nuvec_s pad_rows;    // 0x24..0x30
  nuvec_s position;    // 0x30
  u8 pad3c[0x80 - 0x3c];
  nuvec_s velocity; // 0x80
  u8 pad8c[0xd8 - 0x8c];
  GameObject_s *recipient; // 0xd8
  u8 padd8[0xe8 - 0xdc];
  f32 gravity; // 0xe8
  u8 padec[0xfc - 0xec];
  f32 scale_time; // 0xfc
  u8 pad100[0x10c - 0x100];
  u32 flags; // 0x10c
  u8 pad110[0x134 - 0x110];
  i32 spin_rate; // 0x134
  u8 pad138[0x13c - 0x138];
  u16 rot_x; // 0x13c
  u16 rot_y; // 0x13e
  u16 rot_z; // 0x140
  u8 pad142[0x148 - 0x142];
  u32 active; // 0x148
};

// GLOBAL: LEGOBATMAN 0x0093b120
extern f32 guided_speed;
// GLOBAL: LEGOBATMAN 0x0093b124
extern f32 guided_life;
// GLOBAL: LEGOBATMAN 0x0093b128
extern f32 guided_start_time;
// GLOBAL: LEGOBATMAN 0x0093b12c
extern i32 guided_rotate_speed;

i32 NuAtan2D(f32 dx, f32 dy);
i32 NuAngAdd(i32 a, i32 b);
u16 SeekRot(u16 current, u16 target, f32 rate);
extern "C" void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);
void NuMtxSetRotationX(void *m, i32 a);
void NuMtxRotateY(void *m, i32 a);
void NuMtxPreRotateY(void *m, i32 a);
void NuMtxTranslate(void *m, nuvec_s *v);
void NuMtxPreScale(void *m, nuvec_s *s);
i32 ParticlesPerFrame(f32 particles_per_frame, f32 frame_time);
i32 AddGameDebrisMom(void *system, i32 type, nuvec_s *position, i32 count,
                     nuvec_s *momentum);

struct APIDEBRISSYS_s;
i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
void Game_KillPart(char *obj, i32 mode);
void NewRumbleAllPlayers(float strength, float duration, i32 frames, i32);

// GLOBAL: LEGOBATMAN 0x0095f624
extern GAMECAMERA_s *GameCam;
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis,
                    nuvec_s *source);

// FUNCTION: LEGOBATMAN 0x0045ef10
void GuidedMissile_Move(Unk0045ef10Part *part, f32 time) {
  nuvec_s position;
  nuvec_s scale;
  GameObject_s *recipient = part->recipient;
  if (part->scale_time > guided_life) {
    part->spin_rate = (i32)SeekValF((f32)part->spin_rate, 0.0f, 2.0f);
  } else if (recipient != NULL && part->scale_time > guided_start_time) {
    nuvec_s direction;
    i32 yaw;
    i32 pitch;
    NuVecSub(&direction, (nuvec_s *)((u8 *)recipient + 0x80), &part->position);
    yaw = NuAtan2D(direction.x, direction.z);
    NuVecRotateY(&direction, &direction, -yaw);
    direction.y = *(f32 *)((u8 *)recipient + 0x84) + 0.5 - part->position.y;
    pitch = -NuAtan2D(direction.y, direction.z);
    part->rot_x = SeekRot(part->rot_x, (u16)pitch, 1.0f);
    part->rot_y = SeekRot(part->rot_y, (u16)yaw, 3.0f);
    part->spin_rate = guided_rotate_speed;
  } else {
    part->spin_rate = guided_rotate_speed;
  }
  f32 rotate_speed = (f32)part->spin_rate;
  part->rot_z += (i32)(rotate_speed * FRAMETIME);
  part->velocity.x = 0.0f;
  part->velocity.y = 0.0f;
  part->velocity.z = guided_speed;
  NuVecRotateX(&part->velocity, &part->velocity, part->rot_x);
  NuVecRotateY(&part->velocity, &part->velocity, part->rot_y);
  {
    position.x = part->position.x + part->velocity.x * time;
    position.y =
        part->position.y + part->velocity.y * time + part->gravity * time;
    position.z = part->position.z + part->velocity.z * time;
    NuMtxSetRotationX(part, NuAngAdd(part->rot_x, 0x4000));
    NuMtxRotateY(part, part->rot_y);
    NuMtxPreRotateY(part, part->rot_z);
    NuMtxTranslate(part, &position);
    if (part->scale_time < 0.2f) {
      scale.x = scale.y = scale.z = part->scale_time / 0.2f;
      NuMtxPreScale(part, &scale);
    }
    if ((part->active & 0x80) != 0) {
      i32 count = ParticlesPerFrame(1.0f, FRAMETIME);
      nuvec_s momentum;
      momentum.x = -part->velocity.x;
      momentum.y = -part->velocity.y;
      momentum.z = -part->velocity.z;
      AddGameDebrisMom(*(void **)((u8 *)WORLD + 0x138), 5, &position, count,
                       &momentum);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0045f290
void GuidedMissile_Kill(Unk0045ef10Part *part, i32 reason) {
  AddGameDebris(*(APIDEBRISSYS_s **)((u8 *)WORLD + 0x138), 0x40,
                &part->position);
  AddGameDebris(*(APIDEBRISSYS_s **)((u8 *)WORLD + 0x138), 0x10,
                &part->position);
  GameCam_Judder(GameCam, 0.2f, 0, NULL);
  Game_KillPart((char *)part, reason);
  NewRumbleAllPlayers(0.7f, 0.1f, 0, 0);
}

struct ADDPART_s {
  numtx_s *matrix; // 0x00
  u32 pad4;
  nuvec_s *velocity; // 0x08
  u32 padc;
  GameObject_s *recipient; // 0x10
  f32 f14;                 // 0x14, start radius
  f32 f18;                 // 0x18, end radius
  f32 gravity;             // 0x1c
  u32 pad20;
  nuhspecial_s *special; // 0x24
  i32 part_id;           // 0x28
  u32 flags;             // 0x2c
  u32 pad30;
  void (*move)(Unk0045ef10Part *part, f32 time); // 0x34
  void (*deflect)(Unk0045ef10Part *part);        // 0x38
  u32 pad3c;
  void (*collide)(PART_s *part);                // 0x40
  void (*kill)(Unk0045ef10Part *part, i32 why); // 0x44
  u32 pad48[(0x9c - 0x48) / 4];
  f32 time_step; // 0x9c
  u32 pada0[(0xd0 - 0xa0) / 4];
  f32 model_scale; // 0xd0
  u32 padd4;
};

void PartRandomizeSeedsUnk(char *p);

// FUNCTION: LEGOBATMAN 0x0045f340
void FUN_0045f340(Unk0045ef10Part *part) {
  part->flags = (part->flags & ~0x4000) | 0x80;
  PartRandomizeSeedsUnk((char *)part);
}

// GLOBAL: LEGOBATMAN 0x0095e070
extern ADDPART_s Default_ADDPART;
// GLOBAL: LEGOBATMAN 0x0093b130
extern f32 test_missile_scale;

PART_s *AddPart(ADDPART_s *part);
void PartCollide_3D(PART_s *part);
void FUN_0045f340(Unk0045ef10Part *part);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *special);
void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, float *radius);
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
nuvec_s NuMtxGetScale(numtx_s *m);
void NuMtxTranslate(void *m, nuvec_s *v);
void NuMtxPreScale(void *m, nuvec_s *s);

// FUNCTION: LEGOBATMAN 0x0045f370
i32 Action_LaunchGuidedMissile(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                               AIPACKET_s *packet, char **params, int count,
                               int first_time, f32 elapsed) {
  nuvec_s offset = {0.0f, 0.0f, 0.0f};
  if (first_time != 0) {
    nuhspecial_s source;
    i32 index;
    char *value;
    memset(&source, 0, sizeof(source));
    for (index = 0; index < count; ++index) {
      value = NuStrIStr(params[index], "from=");
      if (value != NULL) {
        NuSpecialFind(g_unk00960894->scn140, &source, value + 5, 1);
      } else if ((value = NuStrIStr(params[index], "dx=")) != NULL) {
        offset.x = AIParamToFloat(processor, value + 3);
      } else if ((value = NuStrIStr(params[index], "dy=")) != NULL) {
        offset.y = AIParamToFloat(processor, value + 3);
      } else if ((value = NuStrIStr(params[index], "dz=")) != NULL) {
        offset.z = AIParamToFloat(processor, value + 3);
      }
    }
    if (NuSpecialExistsFn(&source)) {
      numtx_s matrix = *NuSpecialGetDrawMtx(&source);
      nuvec_s scale;
      nuvec_s direction;
      nuvec_s centre;
      ADDPART_s part;
      scale = NuMtxGetScale(&matrix);
      scale.x = 1.0f / scale.x;
      scale.y = 1.0f / scale.y;
      scale.z = 1.0f / scale.z;
      NuMtxPreScale(&matrix, &scale);
      if (offset.x != 0.0f || offset.y != 0.0f || offset.z != 0.0f) {
        NuMtxTranslate(&matrix, &offset);
      }
      direction.y = direction.x = 0.0f;
      direction.z = 1.0f;
      NuVecMtxRotate(&direction, &direction, &matrix);
      part = Default_ADDPART;
      part.matrix = &matrix;
      part.velocity = &direction;
      NuSpecialGetRadius(&g_unk00960894->lev_objs[0xcf].special, &centre,
                         &part.f14);
      part.part_id = 0xcf;
      part.f14 *= test_missile_scale;
      part.f18 = part.f14;
      part.special = &g_unk00960894->lev_objs[0xcf].special;
      part.time_step = FRAMETIME;
      part.gravity = 0.0f;
      part.flags = 0x831b;
      part.kill = GuidedMissile_Kill;
      part.model_scale = test_missile_scale;
      part.move = GuidedMissile_Move;
      part.deflect = FUN_0045f340;
      part.collide = PartCollide_3D;
      part.recipient = player;
      AddPart(&part);
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045f9e0
i32 Action_SetMaxMovementRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time) {
  f32 range = 0.0f;
  i32 all_non_party = 0;
  i32 range_type = 1;
  if (flags) {
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp("Default", args[i]) == 0) {
        range = DEFAULT_MOVE_RANGE;
      } else if (NuStrICmp("All_Non_Party", args[i]) == 0) {
        all_non_party = 1;
      } else if (NuStrICmp("Locator", args[i]) == 0) {
        range_type = 2;
      } else {
        range = AIParamToFloat(process, args[i]);
      }
    }
    if (all_non_party) {
      GameObject_s *object = Obj;
      for (i32 i = 0; i < HIGHGAMEOBJECT; i++, object++) {
        if ((object->flags1fc & 1) && (object->flags1fc & 0x1000) &&
            (object->flags1f8 & 0x400)) {
          object->move_range = range;
          if (range > 0.0f)
            object->move_range_type = 1;
          else
            object->move_range_type = 0;
        }
      }
    } else if (packet && packet->pd0 && packet->pd0->obj) {
      GameObject_s *object = packet->pd0->obj;
      object->move_range = range;
      if (range > 0.0f)
        object->move_range_type = range_type;
      else
        object->move_range_type = 0;
    }
  }
  return 1;
}

struct SetPathAIPath_s {
  char name[1];
};

struct SetPathAIPathSys_s {
  u8 path_count;                // 0x00
  SetPathAIPath_s **paths;      // 0x04
  SetPathAIPath_s *active_path; // 0x08
};

struct SetPathAISys_s {
  u8 pad0[0x21c];
  SetPathAIPathSys_s *path_sys; // 0x21c
};

void AISysCharacterSetPath(void *ai, SetPathAIPath_s *path);
void AISysGetCharacterPathPos(AISYS_s *sys, GameObject_s *obj, void *ai, i32 a,
                              i32 b);

GIZMO_s *GizmoFindByName(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name);
// GLOBAL: LEGOBATMAN 0x0095fc30
extern i32 grapple_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x00961394
extern i32 ledge_gizmotype_id;

struct AIPATHCNXHELPER_s {
  u8 pad0[0x10];
  f32 jump_off_dy; // 0x10
};

struct AIPATH_s *AISysFindPath(AISYS_s *sys, char *name);
void *AIPAthFindPathCnx(AISYS_s *sys, struct AIPATH_s *path, char *from,
                        char *to, i32 *dir);
AIPATHCNXHELPER_s *AIPathCnxHelperSys_AddHelper(void *sys, void *cnx, u8 dir,
                                                void *grapple, u8 a);
void AddClimbHelper(WORLDINFO_s *world, void *cnx, AILOCATOR_s *locator);
void AddLedgeHelper(WORLDINFO_s *world, void *cnx, i32 dir, void *ledge1,
                    void *ledge2, i32 ledge_dir);

struct AIPathCnxType_s {
  i32 type;
  char pad[0x44];
  char name[0x24];
};
extern AIPathCnxType_s aipathcnxtypes[];
extern i32 naipathcnxtypes;

// FUNCTION: LEGOBATMAN 0x00461220
static i32 AIPathCnxTypeFromName(char *name) {
  i32 index;

  for (index = 0; index < naipathcnxtypes; ++index) {
    if (NuStrICmp(aipathcnxtypes[index].name, name) == 0) {
      return aipathcnxtypes[index].type;
    }
  }
  return 0;
}

struct Ai447fb0System;
struct Ai447fb0Ai;
struct Ai447fb0Controller {
  u8 pad0[0xc];
  f32 xz_range; // 0x0c
  u8 pad10[0x1c - 0x10];
  u32 on_flags;  // 0x1c
  u32 off_flags; // 0x20
  u8 pad24[0xa6 - 0x24];
  u16 flags_word; // 0xa6
};

Ai447fb0Controller *FUN_00447fb0(Ai447fb0System *system, Ai447fb0Ai *ai,
                                 void *path, char *from, char *to,
                                 i32 target_type, char *target_name,
                                 i32 fake_animation_id, i32 gizmo_output);
void FUN_004483e0(char *o, i32 first, i32 last);

// FUNCTION: LEGOBATMAN 0x00461280
i32 Action_CnxController(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                         AIPACKET_s *packet, char **params, i32 param_count,
                         i32 first_time, f32 dt) {
  struct AIPATH_s *path;
  char *from;
  char *to;
  char *target_name;
  i32 target_type;
  i32 fake_animation_id;
  i32 gizmo_output;
  u32 on_flags;
  u32 off_flags;
  i32 both_ways;
  i32 check_visible;
  i32 on_obstacle_open;
  i32 off_obstacle_open;
  i32 index;
  Ai447fb0Controller *controller;
  f32 xz_range;
  target_name = NULL;
  from = NULL;
  to = NULL;
  check_visible = 0;
  on_flags = 0;
  off_flags = 0;
  both_ways = 0;
  on_obstacle_open = 0;
  off_obstacle_open = 0;
  fake_animation_id = -1;
  gizmo_output = 0;
  target_type = 0;
  path = NULL;
  if (first_time != 0) {
    for (index = 0; index < param_count; ++index) {
      char *match;
      u32 *flag_target;
      i32 is_on;
      char *value;
      if (NuStrIStr(params[index], "on_frames") != NULL) {
        continue;
      }
      match = NuStrIStr(params[index], (char *)("from="));
      if (match != NULL) {
        from = match + 5;
        continue;
      }
      match = NuStrIStr(params[index], (char *)("to="));
      if (match != NULL) {
        to = match + 3;
        continue;
      }
      match = NuStrIStr(params[index], "pathname=");
      if (match != NULL) {
        path = AISysFindPath(sys, match + 9);
        continue;
      }
      if (NuStrIStr(params[index], "CheckVisible") != NULL) {
        check_visible = 1;
        continue;
      }
      if (NuStrIStr(params[index], "bothways") != NULL) {
        both_ways = 1;
        continue;
      }

      match = NuStrIStr(params[index], "on_flag");
      if (match == NULL) {
        match = NuStrIStr(params[index], "off_flag");
      }
      if (match == NULL) {
        if ((match = NuStrIStr(params[index], "obj=")) != NULL) {
          target_name = match + 4;
          target_type = 0;
          continue;
        }
        if ((match = NuStrIStr(params[index], "cutscene=")) != NULL) {
          target_name = match + 9;
          target_type = 1;
          continue;
        }
        if ((match = NuStrIStr(params[index], "buildit=")) != NULL) {
          target_name = match + 8;
          target_type = 2;
          continue;
        }
        if ((match = NuStrIStr(params[index], "digmech=")) != NULL) {
          target_name = match + 8;
          target_type = 0xb;
          continue;
        }
        match = NuStrIStr(params[index], "fakeanimid=");
        if (match != NULL) {
          fake_animation_id = (i32)(AIParamToFloat(processor, match + 11));
          target_type = 5;
          continue;
        }
        match = NuStrIStr(params[index], "gizmo_output=");
        if (match != NULL) {
          gizmo_output = (i32)(AIParamToFloat(processor, match + 13));
          continue;
        }
        if ((match = NuStrIStr(params[index], "gizmo=")) != NULL) {
          target_name = match + 6;
          target_type = 3;
        } else if ((match = NuStrIStr(params[index], "flowbox=")) != NULL) {
          target_name = match + NuStrLen("flowbox=");
          target_type = 6;
        } else if ((match = NuStrIStr(params[index], "blowup=")) != NULL) {
          target_name = match + 7;
          target_type = 4;
        } else if ((match = NuStrIStr(params[index], "force=")) != NULL) {
          target_name = match + 6;
          target_type = 7;
        } else if ((match = NuStrIStr(params[index], "obstacle=")) != NULL) {
          target_name = match + 9;
          target_type = 8;
        } else if ((match = NuStrIStr(params[index], "zipup=")) != NULL) {
          target_name = match + 6;
          target_type = 9;
        } else if ((match = NuStrIStr(params[index], "grapple=")) != NULL) {
          target_name = match + 8;
          target_type = 0xa;
        } else if ((match = NuStrIStr(params[index], "xzrange=")) != NULL) {
          target_name = match + 8;
          target_type = 0xc;
          xz_range = AIParamToFloat(processor, target_name);
        }
      } else {
        if (NuStrIStr(params[index], "on_flag") != NULL) {
          is_on = 1;
          flag_target = &on_flags;
          value = match + 8;
        } else {
          is_on = 0;
          flag_target = &off_flags;
          value = match + 9;
        }
        if (NuStrIStr(params[index], "OBSTACLE_OPEN") != NULL) {
          if (is_on) {
            on_obstacle_open = 1;
          } else {
            off_obstacle_open = 1;
          }
        } else if (NuStrIStr(params[index], "OBSTACLE_CLOSED") != NULL) {
          if (is_on) {
            on_obstacle_open = 0;
          } else {
            off_obstacle_open = 0;
          }
        } else {
          *flag_target |= AIPathCnxTypeFromName(value);
        }
      }
    }

    controller =
        FUN_00447fb0((Ai447fb0System *)g_unk00960894->ai_path_cnx_control_sys,
                     (Ai447fb0Ai *)g_unk00960894->aiSys2bf8, path, from, to,
                     target_type, target_name, fake_animation_id, gizmo_output);
    if (controller != NULL) {
      controller->on_flags = on_flags;
      controller->off_flags = off_flags;
      controller->flags_word =
          (u16)((((((off_obstacle_open & 1) << 1 | (on_obstacle_open & 1))
                       << 1 |
                   (check_visible & 1))
                      << 1 |
                  (both_ways & 1))
                 << 1) |
                (controller->flags_word & 0xffe1));
      if (target_type == 0xc) {
        controller->xz_range = xz_range;
      }

      for (index = 0; index < param_count; ++index) {
        char range[64];
        char *separator;
        i32 start_frame;
        i32 end_frame;
        char *match = NuStrIStr(params[index], "on_frames");
        if (match == NULL) {
          continue;
        }
        NuStrCpy(range, match + 10);
        separator = NuStrIStr(range, "to");
        if (separator == NULL) {
          continue;
        }
        *separator = '\0';
        separator += 2;
        start_frame = NuStrICmp(range, "lastframe-1") == 0 ? -2
                      : NuStrICmp(range, "lastframe") == 0
                          ? -1
                          : (i32)(AIParamToFloat(processor, range));
        end_frame = NuStrICmp(separator, "lastframe-1") == 0 ? -2
                    : NuStrICmp(separator, "lastframe") == 0
                        ? -1
                        : (i32)(AIParamToFloat(processor, separator));
        if (end_frame >= start_frame || end_frame == -1 || end_frame == -2) {
          FUN_004483e0((char *)controller, start_frame, end_frame);
        }
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00461af0
i32 Action_CnxHelper(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                     AIPACKET_s *packet, char **params, i32 param_count,
                     i32 first_time, f32 dt) {
  f32 jump_off_dy = 0.0f;
  char *to = NULL;
  i32 both = 0;
  char *from = NULL;
  struct AIPATH_s *path = NULL;
  void *grapple = NULL;
  void *ledge1 = NULL;
  void *ledge2 = NULL;
  AILOCATOR_s *climb = NULL;
  i32 ledge_dir = -1;
  if (!first_time)
    return 1;
  for (i32 i = 0; i < param_count; i++) {
    char *value;
    if ((value = NuStrIStr(params[i], "pathname=")) != NULL) {
      path = AISysFindPath(sys, value + 9);
    } else if (NuStrIStr(params[i], "bothways") != NULL) {
      both = 1;
    } else if ((value = NuStrIStr(params[i], "from=")) != NULL) {
      from = value + NuStrLen("from=");
    } else if ((value = NuStrIStr(params[i], "to=")) != NULL) {
      to = value + NuStrLen("to=");
    } else if ((value = NuStrIStr(params[i], "jump_off_dy=")) != NULL) {
      value += NuStrLen("jump_off_dy=");
      jump_off_dy = AIParamToFloat(process, value);
    } else if ((value = NuStrIStr(params[i], "grapple=")) != NULL) {
      value += NuStrLen("grapple=");
      GIZMO_s *gizmo = GizmoFindByName(g_unk00960894->gizmoSys2b0c,
                                       grapple_gizmotype_id, value);
      if (gizmo != NULL)
        grapple = gizmo->object;
    } else if ((value = NuStrIStr(params[i], "ledge1")) != NULL) {
      value += NuStrLen("ledge1") + 1;
      GIZMO_s *gizmo = GizmoFindByName(g_unk00960894->gizmoSys2b0c,
                                       ledge_gizmotype_id, value);
      if (gizmo != NULL)
        ledge1 = gizmo->object;
    } else if ((value = NuStrIStr(params[i], "ledge2")) != NULL) {
      value += NuStrLen("ledge2") + 1;
      GIZMO_s *gizmo = GizmoFindByName(g_unk00960894->gizmoSys2b0c,
                                       ledge_gizmotype_id, value);
      if (gizmo != NULL)
        ledge2 = gizmo->object;
    } else if ((value = NuStrIStr(params[i], "ledge_dir")) != NULL) {
      value += NuStrLen("ledge_dir") + 1;
      ledge_dir = (i32)AIParamToFloat(process, value);
    } else if ((value = NuStrIStr(params[i], "climb_locator=")) != NULL) {
      value += NuStrLen("climb_locator=");
      climb = AIPathFindLocator(sys, value);
    }
  }
  if (from != NULL && to != NULL) {
    void *cnx = AIPAthFindPathCnx(sys, path, from, to, &first_time);
    if (cnx != NULL) {
      if (both)
        first_time = 0xff;
      if (grapple != NULL) {
        AIPATHCNXHELPER_s *helper = AIPathCnxHelperSys_AddHelper(
            g_unk00960894->ai_path_cnx_helper_sys, cnx, first_time, grapple, 1);
        if (helper != NULL)
          helper->jump_off_dy = jump_off_dy;
      } else if (climb != NULL) {
        AddClimbHelper(g_unk00960894, cnx, climb);
      } else if (ledge1 != NULL || ledge2 != NULL) {
        first_time = 0xff;
        AddLedgeHelper(g_unk00960894, cnx, first_time, ledge1, ledge2,
                       ledge_dir);
      }
    }
  }
  return 1;
}

struct Unk00461f70Cnx {
  u8 pad00[0x10];
  u8 node_a; // 0x10
  u8 node_b; // 0x11
  u8 pad12[0x18 - 0x12];
  f32 length; // 0x18
};

struct Unk00461f70Node { // size 0x5c
  u8 pad00[0x2b];
  u8 flags; // 0x2b
  u16 goal; // 0x2c
  u8 pad2e[0x34 - 0x2e];
  Unk00461f70Cnx **cnx; // 0x34
  u8 pad38[0x5c - 0x38];
};

struct Unk00461f70Path {
  u8 pad00[0x7c];
  Unk00461f70Node *nodes; // 0x7c
  u8 pad80[4];
  u8 **routes; // 0x84
};

// FUNCTION: LEGOBATMAN 0x00461f70
static Unk00461f70Node *Unk_00461f70(Unk00461f70Path *path, i32 index,
                                     f32 *distance) {
  *distance = 0.0f;
  Unk00461f70Node *node = &path->nodes[index];
  while (node != NULL && !(node->flags & 1)) {
    Unk00461f70Cnx *cnx = node->cnx[path->routes[index][node->goal]];
    if (index == cnx->node_a)
      index = cnx->node_b;
    else
      index = cnx->node_a;
    *distance += cnx->length;
    node = &path->nodes[index];
  }
  if (node != NULL && (node->flags & 1))
    return node;
  *distance = g_unk00851344;
  return NULL;
}

// Keeps Unk_00461f70 alive until its real caller is matched.
i32 Unk_InlineUser_00461f70(Unk00461f70Path *a, Unk00461f70Path *b, i32 i,
                            i32 j) {
  f32 first;
  f32 second;
  Unk00461f70Node *m = Unk_00461f70(a, i, &first);
  Unk00461f70Node *n = Unk_00461f70(b, j, &second);
  return m != n && first < second;
}

// FUNCTION: LEGOBATMAN 0x00461ff0
i32 Action_SetPath(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                   char **args, int argc, int flags, f32 time) {
  SetPathAIPathSys_s *path_sys;
  GameObject_s *obj;
  SetPathAIPath_s *path;
  char *value;
  Unk_AIPacketObj *named;
  i32 index;
  i32 path_index;

  path = NULL;
  obj = NULL;
  if (flags != 0 && sys != NULL && ((SetPathAISys_s *)sys)->path_sys != NULL) {
    path_sys = ((SetPathAISys_s *)sys)->path_sys;
    if (packet != NULL && packet->pd0 != NULL) {
      obj = packet->pd0->obj;
    }
    if (argc != 0) {
      for (index = 0; index < argc; ++index) {
        value = NuStrIStr(args[index], "character=");
        if (value != NULL) {
          named = GetNamedAPIObjectFn != NULL
                      ? GetNamedAPIObjectFn(sys, value + 10)
                      : NULL;
          obj = named != NULL ? named->obj : NULL;
        } else if (NuStrIStr(args[index], "path=LevelPath") != NULL) {
          path = ((SetPathAISys_s *)sys)->path_sys->active_path;
        } else if ((value = NuStrIStr(args[index], "path")) != NULL) {
          value += 5;
          for (path_index = 0; path_index < path_sys->path_count;
               ++path_index) {
            if (NuStrICmp(path_sys->paths[path_index]->name, value) == 0) {
              path = path_sys->paths[path_index];
              break;
            }
          }
        }
      }
    }
    if (obj != NULL && path != NULL) {
      AISysCharacterSetPath(obj->process290, path);
      AISysGetCharacterPathPos(g_unk00960894->aiSys2bf8, obj, obj->process290,
                               0xff, 1);
    }
  }
  return 1;
}

i32 NuRand(void *seed);
int sprintf(char *buf, const char *fmt, ...);

// FUNCTION: LEGOBATMAN 0x00457460
i32 Action_SetDoomedEscapeLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time) {
  char *name = 0;
  GameObject_s *obj = 0;
  i32 personal = 0;
  i32 indexed = 0;
  i32 random_count = 0;
  i32 take_damage = 0;
  char *s;
  if (flags) {
    if (packet && packet->pd0 && packet->pd0->obj)
      obj = packet->pd0->obj;
    if (argc > 0) {
      for (i32 i = 0; i < argc; i++) {
        if ((s = NuStrIStr(args[i], "character=")))
          obj = GetNamedGameObjectInl(sys, s + 10);
        else if ((s = NuStrIStr(args[i], "name")))
          name = s + 5;
        else if (NuStrIStr(args[i], "personal"))
          personal = 1;
        else if (NuStrIStr(args[i], "indexed"))
          indexed = 1;
        else if (NuStrIStr(args[i], "take_damage"))
          take_damage = 1;
        else if ((s = NuStrIStr(args[i], "random")))
          random_count = (i32)AIParamToFloat(process, s + 9);
      }
    }
    if (!obj)
      return 1;
    obj->doomed_take_damage = 0;
    obj->doomed_escape_locator = 0;
    if (name) {
      char locator_name[64];
      if (indexed && obj->b24c != -1)
        sprintf(locator_name, "%s_%d", name, obj->b24c);
      else if (personal && obj->p54 != 0)
        sprintf(locator_name, "%s_%s", name, obj->p54->file);
      else if (random_count != 0)
        sprintf(locator_name, "%s_%d", name, NuRand(0) % random_count);
      else
        sprintf(locator_name, name);
      obj->doomed_escape_locator = AIPathFindLocator(sys, locator_name);
      if (obj->doomed_escape_locator)
        obj->doomed_take_damage = take_damage;
    }
  }
  return 1;
}

struct GIZOBSTACLE_s {
  u8 pad0[0xc8];
  u32 flags_c8_lo : 13;
  u32 stay_open : 1; // 0xc8 bit 13
  u32 stay_shut : 1; // 0xc8 bit 14
  u32 flags_c8_hi : 17;
};

// GLOBAL: LEGOBATMAN 0x0095ff24
extern i32 obstacle_gizmotype_id;

void GizObstacle_JumpToEnd(GIZOBSTACLE_s *obstacle);
void GizObstacle_PlayForwards(GIZOBSTACLE_s *obstacle);
void GizObstacle_JumpToStart(GIZOBSTACLE_s *obstacle);
void GizObstacle_PlayBackwards(GIZOBSTACLE_s *obstacle);

// FUNCTION: LEGOBATMAN 0x00462e90
i32 Action_PlayGizObstacle(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time) {
  i32 stay_shut = 0;
  GIZOBSTACLE_s *obstacle = 0;
  i32 backwards = 0;
  i32 stay_open = 0;
  i32 snap = 0;
  if (flags != 0 && argc != 0) {
    for (i32 index = 0; index < argc; ++index) {
      char *value = NuStrIStr(args[index], "name=");
      if (value != 0) {
        GIZMO_s *gizmo = GizmoFindByName(g_unk00960894->gizmoSys2b0c,
                                         obstacle_gizmotype_id, value + 5);
        if (gizmo != 0)
          obstacle = (GIZOBSTACLE_s *)gizmo->object;
      } else if (NuStrICmp(args[index], "backwards") == 0) {
        backwards = 1;
      } else if (NuStrICmp(args[index], "stayopen") == 0) {
        stay_open = 1;
      } else if (NuStrICmp(args[index], "stayshut") == 0) {
        stay_shut = 1;
      } else if (NuStrICmp(args[index], "SNAP") == 0) {
        snap = 1;
      }
    }

    if (obstacle != 0) {
      if (backwards || stay_shut) {
        if (snap)
          GizObstacle_JumpToStart(obstacle);
        else
          GizObstacle_PlayBackwards(obstacle);
      } else if (snap) {
        GizObstacle_JumpToEnd(obstacle);
      } else {
        GizObstacle_PlayForwards(obstacle);
      }
      obstacle->stay_open = stay_open;
      obstacle->stay_shut = stay_shut;
    }
  }
  return 1;
}

struct GAMEANIMSET_s;

struct GIZSPECIAL_s {
  u8 pad0[0x20];
  GAMEANIMSET_s *anim_set; // 0x20
};

// GLOBAL: LEGOBATMAN 0x00967aec
extern i32 gizspecial_gizmotype_id;

void GameAnimSet_JumpToStart(GAMEANIMSET_s *set);
void GameAnimSet_JumpToEnd(GAMEANIMSET_s *set);
void GameAnimSet_Play(GAMEANIMSET_s *set, f32 speed, i32 a);

// FUNCTION: LEGOBATMAN 0x00463060
i32 Action_PlayGizSpecial(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  GIZSPECIAL_s *special = 0;
  i32 backwards = 0;
  i32 snap = 0;
  i32 restart = 0;
  if (flags != 0 && argc != 0) {
    for (i32 index = 0; index < argc; ++index) {
      char *value = NuStrIStr(args[index], "name=");
      if (value != 0) {
        GIZMO_s *gizmo = GizmoFindByName(g_unk00960894->gizmoSys2b0c,
                                         gizspecial_gizmotype_id, value + 5);
        if (gizmo != 0)
          special = (GIZSPECIAL_s *)gizmo->object;
      } else if (NuStrICmp(args[index], "backwards") == 0) {
        backwards = 1;
      } else if (NuStrICmp(args[index], "SNAP") == 0) {
        snap = 1;
      } else if (NuStrICmp(args[index], "Restart") == 0) {
        restart = 1;
      }
    }

    if (special != 0) {
      if (backwards != 0) {
        if (snap != 0) {
          GameAnimSet_JumpToStart(special->anim_set);
        } else {
          if (restart != 0)
            GameAnimSet_JumpToEnd(special->anim_set);
          GameAnimSet_Play(special->anim_set, -1.0f, 1);
        }
      } else if (snap != 0) {
        GameAnimSet_JumpToEnd(special->anim_set);
      } else {
        if (restart != 0)
          GameAnimSet_JumpToStart(special->anim_set);
        GameAnimSet_Play(special->anim_set, 1.0f, 1);
      }
    }
  }
  return 1;
}

void SetForceBack(GameObject_s *obj, nuvec_s *position, f32 radius, i32 type);
void ResetForceBack(void);

// FUNCTION: LEGOBATMAN 0x00463f00
i32 Action_SetAnimSpeedMul(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **params, i32 count,
                           i32 first, f32 dt) {
  f32 multiply_by = 1.0f;
  f32 minimum = 0.0f;
  f32 maximum = 1.0e9f;
  GameObject_s *object;
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  object = packet->pd0->obj;
  if (count != 0) {
    for (i32 i = 0; i < count; i++) {
      char *value = NuStrIStr(params[i], "value=");
      if (value != 0) {
        object->anim_speed_mul = AIParamToFloat(process, value + 6);
      } else if ((value = NuStrIStr(params[i], "multiply_by=")) != 0) {
        multiply_by = AIParamToFloat(process, value + 12);
      } else if ((value = NuStrIStr(params[i], "max=")) != 0) {
        maximum = AIParamToFloat(process, value + 4);
      } else if ((value = NuStrIStr(params[i], "min=")) != 0) {
        minimum = AIParamToFloat(process, value + 4);
      }
    }
    if (multiply_by != 1.0f) {
      object->anim_speed_mul *= multiply_by;
      if (object->anim_speed_mul > maximum)
        object->anim_speed_mul = maximum;
      else if (object->anim_speed_mul < minimum)
        object->anim_speed_mul = minimum;
    }
  }
  return 1;
}

struct GIZFORCE_s {
  u8 pad0[0x1c];
  nuvec_s position; // 0x1c
  u8 pad28[0xa0 - 0x28];
  u32 flags; // 0xa0, bit 0 = enabled, bit 1 = visible, bit 15 = pending
};

// GLOBAL: LEGOBATMAN 0x0093e144
extern i32 force_gizmotype_id;

i32 GizForce_Complete(GIZFORCE_s *force);

i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage,
              u16 flags, i32 probe, i32 context);
void NewRumble(nupad_s *pad, f32 strength, i32 frames);
void NewBuzz(nupad_s *pad, f32 duration, i32 frames);
AIAREA_s *AISysFindArea(AISYS_s *sys, char *name);

// 0x40-byte trigger areas; the owner (AISYS_s) holds the array at +0x244.
struct AIAreaOwner_s;

i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);
void KillParts(GameObject_s *obj, i32 a, i32 b, i32 terrain, f32 c, i32 d,
               u16 *e, f32 f);
void ReleaseTakeOver(GameObject_s *obj, i32 a);
i32 GizmoBlowupTypeGetIndexFromName(WORLDINFO_s *world, char *name);
void GizmoBlowUpTypeBlowUp(WORLDINFO_s *world, i32 type, nuvec_s *pos);

// FUNCTION: LEGOBATMAN 0x00454d10
i32 Action_Kill(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                char **args, int argc, int flags, f32 time) {
  GameObject_s *obj = NULL;
  GameObject_s *excluded = NULL;
  GameObject_s *takeover = NULL;
  i32 respawn = 0;
  i32 respawn_at_origin = 0;
  i32 all_ai = 0;
  i32 explosion = 0;
  i32 debris = 0;
  i32 parts_on = 0;
  i32 creature_set = 0;
  i32 check_if_dead = 0;
  i32 terrain_parts = 1;
  AIAREA_s *area = NULL;
  if (flags != 0) {
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)
      obj = packet->pd0->obj;
    for (i32 i = 0; i < argc; i++) {
      char *value = NuStrIStr(args[i], "character");
      if (value != NULL) {
        obj = GetNamedGameObjectInl(sys, value + 10);
      } else if (NuStrIStr(args[i], "opponent") != NULL) {
        if (packet->pe4 != NULL)
          obj = packet->pe4->obj;
      } else if (NuStrIStr(args[i], "player1") != NULL ||
                 NuStrIStr(args[i], "player") != NULL) {
        if (sys != NULL) {
          Unk_AIPacketObj *p = *(Unk_AIPacketObj **)((u8 *)sys + 0x1698);
          if (p != NULL)
            obj = p->obj;
        }
      } else if (NuStrIStr(args[i], "player2") != NULL) {
        if (sys != NULL) {
          Unk_AIPacketObj *p = *(Unk_AIPacketObj **)((u8 *)sys + 0x169c);
          if (p != NULL)
            obj = p->obj;
        }
      } else if (NuStrIStr(args[i], "lastTakeOverObject") != NULL) {
        if (obj != NULL)
          takeover = obj->last_takeover;
      } else if (NuStrICmp(args[i], "respawn") == 0) {
        respawn = 1;
      } else if (NuStrICmp(args[i], "respawn_at_origin") == 0) {
        respawn = 1;
        respawn_at_origin = 1;
      } else if ((value = NuStrIStr(args[i], "all_ai_except")) != NULL) {
        excluded = GetNamedGameObject(sys, value + 14);
        all_ai = 1;
      } else if (NuStrICmp(args[i], "all_ai") == 0) {
        all_ai = 1;
      } else if (NuStrICmp(args[i], "check_if_dead") == 0) {
        check_if_dead = 1;
      } else if (NuStrICmp(args[i], "debris") == 0) {
        debris = 1;
      } else if (NuStrICmp(args[i], "parts_on") == 0) {
        parts_on = 1;
      } else if (NuStrICmp(args[i], "dont_terrain_parts") == 0) {
        terrain_parts = 0;
      } else if ((value = NuStrIStr(args[i], "explosion")) != NULL) {
        explosion = GizmoBlowupTypeGetIndexFromName(g_unk00960894, value + 10);
      } else if ((value = NuStrIStr(args[i], "set=")) != NULL) {
        creature_set = (i32)AIParamToFloat(process, value + 4);
        if (creature_set < 0 || creature_set > 16)
          creature_set = 0;
      } else if ((value = NuStrIStr(args[i], "area=")) != NULL) {
        area = AISysFindArea(g_unk00960894->aiSys2bf8, value + 5);
      }
    }
    if (all_ai) {
      GameObject_s *candidate = Obj;
      for (i32 i = 0; i < HIGHGAMEOBJECT; i++, candidate++) {
        if ((candidate->flags1fc & 1) && (candidate->flags1fc & 0x1000) &&
            (candidate->flags1f8 & 0x400) && candidate != excluded &&
            (!check_if_dead ||
             (candidate->b257 == 0 && candidate->f1544 <= 0.0f))) {
          candidate->respawnable = respawn;
          candidate->respawn_at_origin = respawn_at_origin;
          if (parts_on)
            KillParts(candidate, -1, -1, terrain_parts, 0.0f, 0, NULL, 0.0f);
          if (debris)
            KillGameObject(candidate, 2, 0);
          else
            KillGameObject(candidate, 4, 0);
        }
      }
    } else if (takeover != NULL) {
      if (takeover->p1158 != NULL) {
        takeover->p1158->last_takeover = NULL;
        ReleaseTakeOver(takeover, 0);
      }
      if (parts_on)
        KillParts(takeover, -1, -1, terrain_parts, 0.0f, 0, NULL, 0.0f);
      if (explosion)
        GizmoBlowUpTypeBlowUp(g_unk00960894, explosion, &takeover->v80);
      KillGameObject(takeover, 5, 0);
    } else if (creature_set != 0) {
      GameObject_s *candidate = Obj;
      for (i32 i = 0; i < HIGHGAMEOBJECT; i++, candidate++) {
        if ((candidate->flags1fc & 1) && (candidate->flags1fc & 0x1000) &&
            ((AISCRIPTPROCESS_s *)candidate->process290)->creature_set ==
                creature_set &&
            (!check_if_dead ||
             (candidate->b257 == 0 && candidate->f1544 <= 0.0f))) {
          candidate->respawnable = respawn;
          candidate->respawn_at_origin = respawn_at_origin;
          if (parts_on)
            KillParts(candidate, -1, -1, terrain_parts, 0.0f, 0, NULL, 0.0f);
          if (debris)
            KillGameObject(candidate, 2, 0);
          else
            KillGameObject(candidate, 4, 0);
        }
      }
    } else if (area != NULL) {
      GameObject_s *candidate = Obj;
      for (i32 i = 0; i < HIGHGAMEOBJECT; i++, candidate++) {
        if (candidate != NULL && (candidate->flags1fc & 1) &&
            (candidate->flags1fc & 0x1000) && area->owner == NULL &&
            (candidate->area_mask & (1 << (area - area->owner->areas))) &&
            (!check_if_dead ||
             (candidate->b257 == 0 && candidate->f1544 <= 0.0f))) {
          candidate->respawnable = respawn;
          candidate->respawn_at_origin = respawn_at_origin;
          if (parts_on)
            KillParts(candidate, -1, -1, terrain_parts, 0.0f, 0, NULL, 0.0f);
          if (!debris)
            KillGameObject(candidate, 4, 0);
          else
            KillGameObject(candidate, 2, 0);
        }
      }
    } else if (obj != NULL &&
               (!check_if_dead || (obj->b257 == 0 && obj->f1544 <= 0.0f))) {
      obj->respawnable = respawn;
      obj->respawn_at_origin = respawn_at_origin;
      if (parts_on)
        KillParts(obj, -1, -1, terrain_parts, 0.0f, 0, NULL, 0.0f);
      if (!debris)
        KillGameObject(obj, 4, 0);
      else
        KillGameObject(obj, 2, 0);
    }
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x00ab3988
extern i32 g_unk00ab3988; // player count

// FUNCTION: LEGOBATMAN 0x004646a0
i32 Action_TakeDamage(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char **params, i32 param_count,
                      i32 first_time, f32 dt) {
  f32 range = 0.0f;
  GameObject_s *hitter = NULL;
  AIAREA_s *area = NULL;
  i32 damage = 1;
  i32 set = 0;
  GameObject_s *obj = NULL;
  nuvec_s d;
  if (first_time) {
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)
      obj = packet->pd0->obj;
    if (param_count > 0) {
      for (i32 i = 0; i < param_count; i++) {
        char *value;
        if ((value = NuStrIStr(params[i], "character=")) != NULL) {
          obj = GetNamedGameObjectInl(sys, value + 10);
        } else if ((value = NuStrIStr(params[i], "hitter=")) != NULL) {
          hitter = GetNamedGameObjectInl(sys, value + 7);
        } else if ((value = NuStrIStr(params[i], "damage=")) != NULL) {
          damage = (i32)AIParamToFloat(process, value + 7);
        } else if ((value = NuStrIStr(params[i], "PlayersInTriggerArea=")) !=
                   NULL) {
          area = AISysFindArea(g_unk00960894->aiSys2bf8, value + 21);
        } else if ((value = NuStrIStr(params[i], "PlayersInRange=")) != NULL) {
          range = AIParamToFloat(process, value + 15);
        } else if (NuStrIStr(params[i], "opponent") != NULL) {
          if (packet != NULL && packet->pe4 != NULL &&
              packet->pe4->obj != NULL) {
            obj = packet->pe4->obj;
            if (packet->pd0 != NULL && packet->pd0->obj != NULL)
              hitter = packet->pd0->obj;
          }
        } else if ((value = NuStrIStr(params[i], "set=")) != NULL) {
          set = (i32)AIParamToFloat(process, value + 4);
          if (set < 0 || set > 16)
            set = 0;
        }
      }
    }
    if (set != 0) {
      GameObject_s *o = Obj;
      for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
        if ((o->flags1fc & 1) && o->process290[0xb4] == set)
          ObjHitObj(hitter, o, damage, 0, 0, 1);
      }
    } else if (area != NULL) {
      for (i32 i = 0; i < g_unk00ab3988; i++) {
        GameObject_s *p = Player[i];
        if (p != NULL && (p->flags1fc & 1) && (p->flags1fc & 0x1000) &&
            p->b257 == 0 && (p->flags1fc & 0x80) &&
            (p->area_mask &
             ((unsigned __int64)1 << (area - area->owner->areas))) != 0) {
          ObjHitObj(hitter, p, damage, 0, 0, 1);
          NewRumble(p->p112c->pad0, 0.5f, 0);
          NewBuzz(p->p112c->pad0, 0.1f, 0);
        }
      }
    } else if (range != 0.0f) {
      for (i32 i = 0; i < g_unk00ab3988; i++) {
        GameObject_s *p = Player[i];
        if (p != NULL && (p->flags1fc & 1) && (p->flags1fc & 0x1000) &&
            p->b257 == 0 && (p->flags1fc & 0x80) &&
            NuVecDistSqr(&p->position, &packet->pd0->pos5c, &d) < range)
          ObjHitObj(hitter, p, damage, 0, 0, 1);
      }
    } else if (obj != NULL) {
      ObjHitObj(hitter, obj, damage, 0, 0, 1);
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00464d10
i32 Action_UseForce(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                    AIPACKET_s *packet, char **params, i32 count, i32 first,
                    f32 dt) {
  GameObject_s *object;
  i32 triggered_by_hit = 0;
  i32 candidate_count = 0;
  GIZFORCE_s *force;

  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  object = packet->pd0->obj;

  if (first != 0) {
    process->action_data_3 = 0;
    {
      GIZFORCE_s *candidates[16];
      for (i32 i = 0; i < count; i++) {
        if (NuStrICmp(params[i], "throwable") == 0) {
          process->action_data_1 = 1;
        } else if (NuStrICmp(params[i], "inrange") == 0) {
          process->action_data_2 = 1;
        } else if (NuStrICmp(params[i], "triggered_by_hit") == 0) {
          triggered_by_hit = 1;
        } else {
          char *name = NuStrIStr(params[i], "name");
          if (name != 0)
            name += 5;
          else
            name = params[i];
          if (name != 0 && candidate_count < 16) {
            GIZMO_s *gizmo = GizmoFindByName(g_unk00960894->gizmoSys2b0c,
                                             force_gizmotype_id, name);
            if (gizmo != 0 && gizmo->object != 0) {
              force = (GIZFORCE_s *)gizmo->object;
              candidates[candidate_count] = force;
              if ((force->flags & 2) && !(force->flags & 0x10000))
                candidate_count++;
            }
          }
        }
      }
      if (candidate_count != 0)
        process->action_data_3 =
            candidates[qrand() / (0xffff / candidate_count + 1)];
    }
  }

  force = (GIZFORCE_s *)process->action_data_3;
  if (force == 0)
    return 1;
  if (force->flags & 1) {
    if (triggered_by_hit != 0) {
      force->flags |= 0x8000;
    } else {
      packet->look_target = &force->position;
      object->p112c->flags5a |= 4;
      object->gizforce_target = force;
      if (process->action_data_1 != 0) {
        if (packet->pd4 == 0) {
          object->p112c->flags5a &= ~4;
          object->gizforce_target = 0;
        }
        return 1;
      }
      if (GizForce_Complete(force) != 0)
        return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00467f50
i32 Action_SetForceBack(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time) {
  GameObject_s *obj = 0;
  i32 enabled = 1;
  i32 type = 0;
  nuvec_s *position = 0;
  f32 radius = 1.5f;
  char *s;
  i32 i;
  if (flags) {
    if (packet && packet->pd0 && packet->pd0->obj)
      obj = packet->pd0->obj;
    for (i = 0; i < argc; i++) {
      if ((s = NuStrIStr(args[i], "character="))) {
        obj = GetNamedGameObjectInl(sys, s + 10);
      } else if ((s = NuStrIStr(args[i], "locator="))) {
        u8 *locator = (u8 *)AIPathFindLocator(sys, s + 8);
        if (locator)
          position = (nuvec_s *)(locator + 0x10);
      } else if ((s = NuStrIStr(args[i], "radius="))) {
        radius = AIParamToFloat(process, s + 7);
      } else if (!NuStrICmp(args[i], "FALSE")) {
        enabled = 0;
      } else if (!NuStrICmp(args[i], "type=CHOKE")) {
        type = 1;
      } else if (!NuStrICmp(args[i], "type=DROID")) {
        type = 2;
      } else if (!NuStrICmp(args[i], "type=ComboOpponent")) {
        type = 3;
      }
    }
    if (enabled) {
      if (obj || position)
        SetForceBack(obj, position, radius, type);
    } else {
      ResetForceBack();
    }
  }
  return 1;
}

struct AILOCATOR_s {
  char name[0x10];  // 0x00
  nuvec_s position; // 0x10
  u16 angle;        // 0x1c
  u8 pad1e[2];
  AIPATHINFO path_info; // 0x20
  u8 pad3c[0x44 - 0x3c];
};

struct AISysPathSys_s {
  u8 pad0[8];
  AIPATH_s *active_path; // 0x08
};

struct AssignLocatorAISys_s {
  u8 pad0[0x21c];
  AISysPathSys_s *path_sys; // 0x21c
  u8 pad220[0x234 - 0x220];
  AILOCATOR_s *locators;        // 0x234
  i32 locator_set_count;        // 0x238
  AILOCATORSET_s *locator_sets; // 0x23c
};

AILOCATORSET_s *AIPathFindLocatorSet(AISYS_s *sys, char *name);

struct GFPPacket {
  u8 pad0[0xd0];
  u8 *owner;
  u8 pad1[0x13f - 0xd4];
  u8 goal_speed[0x45];
  f32 param;
};
struct GFPProc {
  u8 pad0[0x68];
  u8 data1;
  u8 data2;
  u8 pad6a[2];
  void *data3;
};
struct GFPPad {
  u8 pad0[4];
  u32 b4;
  u32 b8;
};
struct GFPObj {
  u8 pad0[0x112c];
  GFPPad *pad;
};
extern f32 drop_back_in_timer;
extern f32 party_follow_offsets[];
void FollowAPIObject(Unk_AIPacketObj *api, void *target_, u8 flags,
                     f32 movement_parameter);

#define packet ((GFPPacket *)packet_)
#define processor ((GFPProc *)processor_)

// FUNCTION: LEGOBATMAN 0x00468ea0
i32 Action_GameFollowPlayer(AISYS_s *sys, AISCRIPTPROCESS_s *processor_,
                            AIPACKET_s *packet_, char **params, i32 count,
                            i32 first_time, f32 elapsed) {
  u8 *object;
  i32 index;
  if (packet == NULL || packet->owner == NULL ||
      *(u8 **)packet->owner == NULL || sys == NULL ||
      *(void **)((u8 *)sys + 0x1698) == NULL) {
    return 1;
  }
  object = *(u8 **)packet->owner;
  if (first_time != 0) {
    for (index = 0; index < count; index++) {
      if (AIActionParseSpeedFn != NULL &&
          AIActionParseSpeedFn(params[index], packet->goal_speed) != 0) {
        continue;
      }
      if (NuStrICmp(params[index], "ignore_radius") == 0) {
        processor->data1 |= 2;
      } else if (NuStrICmp(params[index], "can_go_off_path") == 0) {
        processor->data1 |= 1;
      } else if (NuStrICmp(params[index], "hold_special_button") == 0) {
        processor->data2 = 1;
      } else if (NuStrICmp(params[index], "nearest") == 0) {
        if (player != NULL && player2 != NULL) {
          f32 distance = NuVecDist((nuvec_s *)(packet->owner + 0x5c),
                                   (nuvec_s *)((u8 *)player + 0x5c), NULL);
          if (distance <= NuVecDist((nuvec_s *)(packet->owner + 0x5c),
                                    (nuvec_s *)((u8 *)player2 + 0x5c), NULL)) {
            processor->data3 = player;
          } else {
            processor->data3 = player2;
          }
        } else {
          processor->data3 = player;
        }
      } else if (packet->param == 0.0f) {
        packet->param = AIParamToFloat(processor_, params[index]);
      }
    }
  }
  if ((processor->data3 != NULL ? processor->data3 : (void *)player) == NULL) {
    return 0;
  }
  if ((i8)packet->owner[0x24c] != -1 && drop_back_in_timer > 0.0f) {
    FollowAPIObject((Unk_AIPacketObj *)packet->owner, player, processor->data1,
                    0.01f);
  } else if ((i8)packet->owner[0x24c] != -1) {
    f32 distance =
        party_follow_offsets[(i8)packet->owner[0x24c]] + packet->param;
    FollowAPIObject((Unk_AIPacketObj *)packet->owner, player, processor->data1,
                    distance);
  } else if (*(f32 *)(object + 0x135c) > 0.0f) {
    f32 distance = packet->param + 0.5;
    FollowAPIObject((Unk_AIPacketObj *)packet->owner, player, processor->data1,
                    distance);
  } else {
    FollowAPIObject((Unk_AIPacketObj *)packet->owner, player, processor->data1,
                    packet->param);
  }
  if (processor->data2 != 0) {
    ((GFPPad *)((GFPObj *)object)->pad)->b8 |= g_unk0095f730;
    ((GFPPad *)((GFPObj *)object)->pad)->b4 |= g_unk0095f730;
  }
  return 0;
}
#undef packet
#undef processor

i32 NuAngAdd(i32 a, i32 b);

// FUNCTION: LEGOBATMAN 0x004691f0
i32 Action_MoveForward(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                       AIPACKET_s *packet, char **params, i32 count,
                       i32 first_time, f32 elapsed) {
  GameObject_s *object;
  i32 random_direction = 0;
  i32 minimum_turn = 0;
  i32 maximum_turn = 0;
  i32 turn;
  i32 index;
  char *value;
  nuvec_s destination;
  if ((player != NULL) &&
      (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)) {
    object = packet->pd0->obj;
    if (first_time != 0) {
      *(f32 *)((u8 *)processor + 0x70) = (f32) * (u16 *)((u8 *)object + 0x246);
      turn = 0;
      for (index = 0; index < count; index++) {
        if (AIActionParseSpeedFn != NULL &&
            AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) !=
                0) {
          continue;
        }
        value = NuStrIStr(params[index], "min_turn");
        if (value != NULL) {
          minimum_turn = (i32)((i32)AIParamToFloat(processor, value + 9) *
                               (f64)(65536.0f / 360.0f));
          continue;
        }
        value = NuStrIStr(params[index], "max_turn");
        if (value != NULL) {
          maximum_turn = (i32)((i32)AIParamToFloat(processor, value + 9) *
                               (f64)(65536.0f / 360.0f));
          continue;
        }
        if (NuStrIStr(params[index], "rand_turn_dir") != NULL) {
          random_direction = 1;
          continue;
        }
        value = NuStrIStr(params[index], "turn");
        if (value != NULL) {
          turn = (i32)((i32)AIParamToFloat(processor, value + 5) *
                       (f64)(65536.0f / 360.0f));
        }
      }
      if (maximum_turn != 0) {
        turn = (i32)((f32)(maximum_turn - minimum_turn) * NuRandFloat()) +
               minimum_turn;
      }
      if (turn != 0) {
        if (random_direction != 0 && (NuRand(NULL) & 1) != 0) {
          turn = -turn;
        }
        *(f32 *)((u8 *)processor + 0x70) =
            (f32)NuAngAdd((i32) * (f32 *)((u8 *)processor + 0x70), turn);
      }
    }
    if ((*((u8 *)packet + 0x166) & 1) != 0) {
      destination.x = 0.0f;
      destination.y = 0.0f;
      destination.z = 10.0f;
      NuVecRotateY(&destination, &destination,
                   (i32) * (f32 *)((u8 *)processor + 0x70));
      NuVecAdd(&destination, &destination, (nuvec_s *)((u8 *)object + 0x5c));
      AIMoveInstruction(packet, &destination, 0.0f,
                        (AIPATHINFO *)((u8 *)packet + 0x158), 1, 0.01f);
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0046bb20
i32 Action_AssignLocatorInSet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  i32 assignment = -1;
  GameObject_s *obj = 0;
  AILOCATOR_s *locator = 0;
  AILOCATORSET_s *locator_set = 0;
  char *s;
  i32 i;
  if (flags) {
    if (packet && packet->pd0) {
      obj = packet->pd0->obj;
      assignment = obj->b259;
    }
    for (i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "locator=mylocator") == 0) {
        if (obj)
          locator = *(AILOCATOR_s **)(obj->process290 + 0xa8);
      } else if ((s = NuStrIStr(args[i], "locator"))) {
        s = s + NuStrLen("locator") + 1;
        locator = AIPathFindLocator(sys, s);
      } else if ((s = NuStrIStr(args[i], "character"))) {
        s = s + NuStrLen("character") + 1;
        obj = GetNamedGameObjectInl(sys, s);
        assignment = obj->b259;
      } else if ((s = NuStrIStr(args[i], "set"))) {
        s = s + NuStrLen("set") + 1;
        locator_set = AIPathFindLocatorSet(sys, s);
      } else if (NuStrICmp(args[i], "reserve") == 0) {
        assignment = 0x80;
      } else if (NuStrICmp(args[i], "unreserve") == 0) {
        assignment = 0xff;
      }
    }
    if (locator_set && locator) {
      i32 count = locator_set->locator_count;
      for (i = 0; i < count; i++) {
        if (&((AssignLocatorAISys_s *)sys)
                 ->locators[locator_set->locator_entries[i]] == locator)
          break;
      }
      locator_set->assigned[i] = assignment;
    }
  }
  return 1;
}

void AlertSurroundingCreatures(GameObject_s *obj, nuvec_s *pos, i32 a);

// GLOBAL: LEGOBATMAN 0x00ad695c
extern Unk_AIPacketObj *(*GetNamedAPIObjectFn)(AISYS_s *sys, char *name);
struct Unk6af250Obj;
struct Unk6af250Arg;
void AILocatorSet_CheckLocatorsStillAssigned(Unk6af250Obj *obj,
                                             Unk6af250Arg *arg);

// FUNCTION: LEGOBATMAN 0x0044cfb0
// object arrives in edi (register convention: static with a same-TU caller)
static void GizActionNextLocator(Unk_AIPacketObj *object, AISYS_s *sys,
                                 AILOCATORSET_s *set, i32 looping,
                                 i32 finish_at_end, i32 ignore_assigned) {
  i32 passed_start = 0;
  i32 current;
  i32 direction;
  i32 candidate;
  AILOCATOR_s *locator;
#define locators (((AssignLocatorAISys_s *)sys)->locators)
  if (set == NULL || set->locator_count <= 1 || object == NULL)
    return;
  if (ignore_assigned != 0)
    AILocatorSet_CheckLocatorsStillAssigned((Unk6af250Obj *)sys,
                                            (Unk6af250Arg *)set);
  locator = ((AIPACKET_s *)object->ai)->locator;
  direction = (object->flags1fc & 0x100000) == 0 ? 1 : -1;
  current = set->locator_count;
  if (locator != NULL) {
    i32 index;
    for (index = 0; index < set->locator_count; ++index) {
      if (&locators[set->locator_entries[index]] == locator) {
        set->assigned[index] = 0xff;
        current = index;
        break;
      }
    }
  }
  if (current == set->locator_count)
    current = qrand() / (0xffff / set->locator_count + 1);
  candidate = current;
  for (;;) {
    i32 count = set->locator_count;
    candidate += direction;
    if (candidate >= count) {
      if (finish_at_end != 0) {
        ((AIPACKET_s *)object->ai)->locator = NULL;
        return;
      }
      if (looping != 0) {
        candidate = 0;
      } else {
        direction = -1;
        object->flags1fc |= 0x100000;
        candidate = count - 2;
      }
    } else if (candidate < 0) {
      if (looping != 0) {
        candidate = count - 1;
      } else {
        object->flags1fc &= ~0x100000;
        candidate = 1;
        direction = 1;
      }
    }
    if (candidate == current) {
      if (looping != 0 || ++passed_start > 1)
        break;
    } else if (ignore_assigned == 0 || set->assigned[candidate] == 0xff) {
      break;
    }
  }
  ((AIPACKET_s *)object->ai)->locator =
      &locators[set->locator_entries[candidate]];
  set->assigned[candidate] = object->b259;
#undef locators
}
void AILocatorSet_AssignNearestLocator(AISYS_s *sys, AILOCATORSET_s *set,
                                       GameObject_s *target, f32 max_range,
                                       nuvec_s *reference_position,
                                       nuvec_s *second_position,
                                       f32 off_screen_radius,
                                       i32 ignore_assigned);
void AILocatorSet_AssignFurthestLocator(AISYS_s *sys, AILOCATORSET_s *set,
                                        GameObject_s *target, f32 max_range,
                                        nuvec_s *reference_position,
                                        nuvec_s *second_position,
                                        f32 off_screen_radius,
                                        i32 ignore_assigned);
void AILocatorSet_AssignRandomLocator(AISYS_s *sys, AILOCATORSET_s *set,
                                      GameObject_s *target, f32 max_range,
                                      nuvec_s *reference_position,
                                      f32 off_screen_radius,
                                      i32 ignore_assigned);

// FUNCTION: LEGOBATMAN 0x0046bdd0
i32 Action_GetLocatorFromSet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **params, i32 param_count,
                             i32 first_time, f32 unused6) {
  Unk_AIPacketObj *named;
  AILOCATORSET_s *locator_set;
  i32 ignore_assigned;
  i32 next;
  char *set_name;
  i32 use_player;
  i32 use_opponent;
  i32 use_second_player;
  i32 first;
  i32 looping;
  i32 finish_at_end;
  i32 random;
  i32 furthest;
  f32 max_range;
  f32 off_screen_radius;
  i32 index;
  GameObject_s *target;
  nuvec_s *reference_position;
  nuvec_s *second_position;
  GameObject_s *object;
  max_range = 0.0f;
  off_screen_radius = 0.0f;
  object = NULL;
  random = 0;
  next = 0;
  use_player = 0;
  use_opponent = 0;
  furthest = 0;
  use_second_player = 0;
  looping = 0;
  finish_at_end = 0;
  ignore_assigned = -1;
  first = 0;
  set_name = NULL;
  second_position = NULL;
  if (first_time == 0)
    return 1;

  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)
    object = packet->pd0->obj;
  locator_set = process->locator_set;

  for (index = 0; index < param_count; ++index) {
    char *value = NuStrIStr(params[index], "character=");
    if (value != NULL) {
      object = GetNamedAPIObjectFn != NULL &&
                       (named = GetNamedAPIObjectFn(sys, value + 10)) != NULL
                   ? named->obj
                   : NULL;
      continue;
    }
    value = NuStrIStr(params[index], "max_range=");
    if (value != NULL) {
      max_range = AIParamToFloat(process, value + 10);
      continue;
    }
    value = NuStrIStr(params[index], "max_player_range=");
    if (value != NULL) {
      max_range = AIParamToFloat(process, value + 17);
      use_player = 1;
      continue;
    }
    value = NuStrIStr(params[index], "max_opponent_range=");
    if (value != NULL) {
      max_range = AIParamToFloat(process, value + 19);
      use_opponent = 1;
      continue;
    }
    value = NuStrIStr(params[index], "off_screen_radius=");
    if (value != NULL) {
      off_screen_radius = AIParamToFloat(process, value + 18);
      continue;
    }
    value = NuStrIStr(params[index], "name=");
    if (value != NULL) {
      set_name = value + 5;
      continue;
    }

    if (NuStrICmp(params[index], "random") == 0) {
      random = 1;
    } else if (NuStrICmp(params[index], "next") == 0) {
      next = 1;
    } else if (NuStrICmp(params[index], "first") == 0) {
      first = 1;
    } else if (NuStrICmp(params[index], "looping") == 0) {
      looping = 1;
    } else if (NuStrICmp(params[index], "finish_at_end") == 0) {
      finish_at_end = 1;
    } else if (NuStrICmp(params[index], "ignore_assigned=TRUE") == 0) {
      ignore_assigned = 1;
    } else if (NuStrICmp(params[index], "ignore_assigned=FALSE") == 0) {
      ignore_assigned = 0;
    } else if (NuStrICmp(params[index], "furthest_from_opponent") == 0) {
      use_opponent = 1;
      furthest = 1;
    } else if (NuStrICmp(params[index], "furthest_from_either_player") == 0) {
      furthest = 1;
      use_player = use_second_player = 1;
    } else if (NuStrICmp(params[index], "nearest_either_player") == 0) {
      use_player = use_second_player = 1;
    }
  }

  if (ignore_assigned == -1) {
    if (next)
      ignore_assigned = 0;
    else
      ignore_assigned = 1;
  }
  if (object == NULL)
    return 1;
  if (set_name != NULL)
    locator_set = AIPathFindLocatorSet(g_unk00960894->aiSys2bf8, set_name);
  if (locator_set == NULL)
    return 1;

  target = object;
  if (use_player) {
    reference_position = &player->position;
  } else if (use_opponent && ((AIPACKET_s *)object->process290)->pe4 != NULL) {
    reference_position = &((AIPACKET_s *)object->process290)->pe4->pos5c;
  } else {
    reference_position = &target->position;
  }
  if (use_second_player && player2 != NULL)
    second_position = &player2->position;

  if (first) {
    if (locator_set->locator_count != 0) {
      ((AIPACKET_s *)((Unk_AIPacketObj *)object)->ai)->locator =
          &((AssignLocatorAISys_s *)sys)
               ->locators[locator_set->locator_entries[0]];
      locator_set->assigned[0] = target->b259;
    }
    return 1;
  }

  if (next) {
    GizActionNextLocator((Unk_AIPacketObj *)object, sys, locator_set, looping,
                         finish_at_end, ignore_assigned);
  } else {
    if (random) {
      AILocatorSet_AssignRandomLocator(sys, locator_set, target, max_range,
                                       reference_position, off_screen_radius,
                                       ignore_assigned);
    } else if (furthest) {
      AILocatorSet_AssignFurthestLocator(sys, locator_set, target, max_range,
                                         reference_position, second_position,
                                         off_screen_radius, ignore_assigned);
    } else {
      AILocatorSet_AssignNearestLocator(sys, locator_set, target, max_range,
                                        reference_position, second_position,
                                        off_screen_radius, ignore_assigned);
    }
  }
  return 1;
}

// AILOCATOR view for Action_ProbeDroid.
struct Unk0046c380Locator {
  u8 pad0[0x10];
  nuvec_s pos; // 0x10
  u8 pad1c[0x20 - 0x1c];
  AIPATHINFO path_info; // 0x20
};

// GLOBAL: LEGOBATMAN 0x00936040
extern f32 g_unk00936040;

struct CABLE_s {
  GameObject_s *source; // 0x00
  GameObject_s *target; // 0x04
};

f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
CABLE_s *CreateCable(GameObject_s *source, GameObject_s *target, i32 sfx,
                     i32 flags);

// FUNCTION: LEGOBATMAN 0x0046c380
i32 Action_ProbeDroid(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                      AIPACKET_s *packet, char **params, i32 param_count,
                      i32 first_time, f32 delta) {
  GameObject_s *object;
  GameObject_s *bomb;
  GameObject_s *towing_player;
  nuvec_s difference;
  f32 distance;
  char *engage_params[3];
  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL) {
    return 1;
  }
  object = packet->pd0->obj;
  if (player->cable157c != NULL && player->cable157c->target != NULL &&
      (player->cable157c->target->p54->p24->flags144 & 8)) {
    bomb = player->cable157c->target;
    towing_player = player;
  } else if (player2 != NULL && player2->cable157c != NULL &&
             player2->cable157c->target != NULL &&
             (player2->cable157c->target->p54->p24->flags144 & 8)) {
    bomb = player2->cable157c->target;
    towing_player = player2;
  } else {
    bomb = NULL;
    towing_player = NULL;
  }
  if (bomb != NULL && towing_player != NULL) {
    if (object->cable157c != NULL && object->cable157c->target != bomb) {
      object->cable157c->source = NULL;
      object->cable157c = NULL;
    }
    if (object->cable157c == NULL) {
      distance = NuVecXZDistSqr(&object->v80, &bomb->v80, &difference);
      if (distance < (f64)g_unk00936040 * g_unk00936040 * 0.5) {
        object->cable157c = CreateCable(object, bomb, 1, 0);
      }
    }
    if (object->cable157c != NULL) {
      Unk0046c380Locator *locator =
          *(Unk0046c380Locator **)((u8 *)object + 0x338);
      if (locator != NULL) {
        AIMoveInstruction(packet, &locator->pos, 0.0f, &locator->path_info, 1,
                          0.0f);
      } else {
        AIPACKET_s *towing_packet = (AIPACKET_s *)towing_player->process290;
        AIMoveInstruction(packet, &towing_packet->last_path_position,
                          towing_packet->mover_height,
                          (AIPATHINFO *)&towing_packet->path_set, 2, 99.0f);
      }
    } else {
      AIPACKET_s *bomb_packet = (AIPACKET_s *)bomb->process290;
      AIMoveInstruction(packet, &bomb_packet->last_path_position,
                        bomb_packet->mover_height,
                        (AIPATHINFO *)&bomb_packet->path_set, 1, 0.0f);
    }
  } else {
    if (object->cable157c != NULL) {
      object->cable157c->source = NULL;
      object->cable157c = NULL;
    }
    AIMoveInstruction(packet, NULL, 0.0f, NULL, 4, packet->movement_param);
  }
  engage_params[0] = "goalrange 10";
  engage_params[1] = "firerange 15";
  engage_params[2] = "fireinterval 1.5";
  Action_EngageOpponent(sys, processor, packet, engage_params, 3, first_time,
                        delta);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0046c630
i32 Action_AlertCreatures(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  GameObject_s *obj = NULL;
  if (flags != 0) {
    i32 i;
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)
      obj = packet->pd0->obj;
    for (i = 0; i < argc; i++) {
      char *value = NuStrIStr(args[i], "character=");
      if (value != NULL)
        obj = GetNamedGameObjectInl(sys, value + 10);
    }
    if (obj != NULL)
      AlertSurroundingCreatures(obj, &obj->v80, 1);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046d090
i32 Action_CanBeCarried(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time) {
  GameObject_s *obj = NULL;
  i32 enabled = 1;
  if (flags != 0) {
    if (packet != NULL && packet->pd0 != NULL)
      obj = packet->pd0->obj;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "FALSE") == 0) {
          enabled = 0;
        } else {
          char *value = NuStrIStr(args[i], "character=");
          if (value != NULL)
            obj = GetNamedGameObjectInl(sys, value + 10);
        }
      }
    }
    if (obj != NULL) {
      if (obj->b9db == 0x3c || obj->p1158 != NULL)
        Player_ClearContext(obj, 1);
      obj->can_be_carried = enabled;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046d1b0
i32 Action_CanBeTargettedByCable(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time) {
  GameObject_s *obj = NULL;
  i32 enabled = 1;
  if (flags != 0) {
    if (packet != NULL && packet->pd0 != NULL)
      obj = packet->pd0->obj;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "FALSE") == 0) {
          enabled = 0;
        } else {
          char *value = NuStrIStr(args[i], "character=");
          if (value != NULL)
            obj = GetNamedGameObjectInl(sys, value + 10);
        }
      }
    }
    if (obj != NULL)
      obj->can_be_targetted_by_cable = enabled;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046d2b0
i32 Action_IgnoreLastSafePathPos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time) {
  GameObject_s *obj = NULL;
  i32 ignore = 1;
  if (flags != 0) {
    if (packet != NULL && packet->pd0 != NULL)
      obj = packet->pd0->obj;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "FALSE") == 0) {
          ignore = 0;
        } else {
          char *value = NuStrIStr(args[i], "character=");
          if (value != NULL)
            obj = GetNamedGameObjectInl(sys, value + 10);
        }
      }
    }
    if (obj != NULL) {
      if (obj->b9db == 0x3c || obj->p1158 != NULL)
        Player_ClearContext(obj, 1);
      obj->ignore_last_safe_path_pos = ignore;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046d6f0
i32 Action_AddMiscPickups(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  GameObject_s *obj = 0;
  i32 value = 0;
  i32 torpedo = 0;
  Unk_AIPacketObj *api;
  char *s;
  i32 i;
  if (!flags)
    return 1;
  if (packet && packet->pd0 && packet->pd0->obj)
    obj = packet->pd0->obj;
  for (i = 0; i < argc; i++) {
    if ((s = NuStrIStr(args[i], "character="))) {
      if (GetNamedAPIObjectFn && (api = GetNamedAPIObjectFn(sys, s + 10)))
        obj = api->obj;
      else
        obj = 0;
    } else if ((s = NuStrIStr(args[i], "value="))) {
      value = (i32)AIParamToFloat(process, s + 6);
    } else if ((s = NuStrIStr(args[i], "torpedo="))) {
      torpedo = (i32)AIParamToFloat(process, s + 8);
    }
  }
  if (obj && &obj->v80 && (value || torpedo))
    AddMiscPickups(&obj->v80, -1, value, torpedo, 1);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046d870
i32 Action_SetLayer(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                    AIPACKET_s *packet, char **args, int argc, int flags,
                    f32 time) {
  u32 set_layers = 0;
  u32 clear_layers = 0;
  u32 remove_layers = 0;
  u32 clear_remove_layers = 0;
  GameObject_s *obj = 0;
  char *s;
  i32 layer;
  i32 i;
  if (flags) {
    if (packet && packet->pd0 && packet->pd0->obj)
      obj = packet->pd0->obj;
    for (i = 0; i < argc; i++) {
      if ((s = NuStrIStr(args[i], "character="))) {
        obj = GetNamedGameObjectInl(sys, s + 10);
      } else if ((s = NuStrIStr(args[i], "set_layer="))) {
        layer = (i32)AIParamToFloat(process, s + 10);
        if ((u32)(layer - 1) <= 31)
          set_layers |= 1 << (layer - 1);
      } else if ((s = NuStrIStr(args[i], "remove_layer="))) {
        layer = (i32)AIParamToFloat(process, s + 13);
        if ((u32)(layer - 1) <= 31)
          remove_layers |= 1 << (layer - 1);
      }
      if ((s = NuStrIStr(args[i], "clear_remove_layer="))) {
        layer = (i32)AIParamToFloat(process, s + 19);
        if ((u32)(layer - 1) <= 31)
          clear_remove_layers |= 1 << (layer - 1);
      } else if ((s = NuStrIStr(args[i], "clear_layer="))) {
        layer = (i32)AIParamToFloat(process, s + 12);
        if ((u32)(layer - 1) <= 31)
          clear_layers |= 1 << (layer - 1);
      }
    }
    if (obj) {
      u32 *layers = (u32 *)((u8 *)obj + 0x1588);
      layers[0] = (layers[0] | set_layers) & ~clear_layers;
      layers[1] = (layers[1] | remove_layers) & ~clear_remove_layers;
    }
  }
  return 1;
}

struct TECHNO_s {
  u8 pad0[0x50];
  nuvec_s position;        // 0x50
  nuvec_s ground_position; // 0x5c
  u8 pad68[0x8b - 0x68];
  u8 active : 1;  // 0x8b bit 0
  u8 visible : 1; // 0x8b bit 1
  u8 flags8b_b2 : 1;
  u8 complete : 1; // 0x8b bit 3
  u8 flags8b_hi : 4;
};

i32 GizmoGetTypeIDByName(GIZMOSYS_s *gizmo_sys, char *name);
TECHNO_s *Technos_FindControllingTechno(GameObject_s *object);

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
void PlaySfx(char *name, nuvec_s *pos);

// GLOBAL: LEGOBATMAN 0x00961104
extern i32 blowup_gizmotype_id;
void FastWeaponIn(GameObject_s *obj, i32 force_sound);
void FastWeaponOut(GameObject_s *obj, i32 force_sound);
extern "C" f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                            f32 end_frame, i32 subtract_blend_out);

GameObject_s *AddDynamicCreature(i32 type, nuvec_s *pos, i32 angle,
                                 char *script, AIPATHINFO *path_info,
                                 void *group, i32 set_on_surface, void *spline,
                                 nuvec_s *spline_offset, i32 spline_mode,
                                 i32 creature_set, void *item);
void TakeOverGameObject(GameObject_s *rider, GameObject_s *vehicle,
                        i32 blend_camera, i32 immediate);

// FUNCTION: LEGOBATMAN 0x0046dac0
i32 Action_CreateRider(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                       AIPACKET_s *packet, char **params, i32 param_count,
                       i32 first_time, f32 dt) {
  nuvec_s pos;
  i32 type = -1;
  i32 takeover_type = -1;
  GameObject_s *obj = NULL;
  char *script = "default";
  char *takeover_script = "default";
  i32 set = 0;
  i32 keep = 0;
  AILOCATOR_s *locator = NULL;
  AILOCATOR_s *locator_after = NULL;
  u16 angle = 0;
  pos.x = 0.0f;
  pos.y = 0.0f;
  pos.z = 0.0f;
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)
    obj = packet->pd0->obj;
  if (first_time) {
    for (i32 i = 0; i < param_count; i++) {
      char *value;
      if ((value = NuStrIStr(params[i], "setlocator_afterspawn")) != NULL) {
        locator_after = AIPathFindLocator(sys, value + 22);
      } else if ((value = NuStrIStr(params[i], "locator")) != NULL) {
        locator = AIPathFindLocator(sys, value + 8);
      } else if (NuStrIStr(params[i], "keepLastTakeOver") != NULL) {
        keep = 1;
      } else if ((value = NuStrIStr(params[i], "TakeOverType")) != NULL) {
        if (g_unk00ad68ec != NULL && g_unk00ad68fc != NULL) {
          takeover_type = g_unk00ad68ec(value + 13);
          if (takeover_type != 0xff)
            takeover_type = g_unk00ad68fc(takeover_type);
        }
      } else if ((value = NuStrIStr(params[i], "TakeOverScript")) != NULL) {
        takeover_script = value + 15;
      } else if ((value = NuStrIStr(params[i], "type")) != NULL) {
        if (g_unk00ad68ec != NULL && g_unk00ad68fc != NULL) {
          type = g_unk00ad68ec(value + 5);
          if (type != 0xff)
            type = g_unk00ad68fc(type);
        }
      } else if ((value = NuStrIStr(params[i], "script")) != NULL) {
        script = value + 7;
      } else if ((value = NuStrIStr(params[i], "addtoset")) != NULL) {
        set = (i32)AIParamToFloat(process, value + 9);
      }
    }
  }
  if (locator != NULL) {
    pos = *(nuvec_s *)((u8 *)locator + 0x10);
    angle = *(u16 *)((u8 *)locator + 0x1c);
  } else {
    if (packet != NULL && packet->pd0 != NULL)
      pos = packet->pd0->pos5c;
  }
  if (takeover_type != -1) {
    obj = AddDynamicCreature(takeover_type, &pos, angle, takeover_script, NULL,
                             NULL, 0, NULL, NULL, 0, 0, NULL);
    if (obj != NULL) {
      if (locator_after != NULL)
        ((AIPACKET_s *)obj->process290)->locator = locator_after;
      else if (locator != NULL)
        ((AIPACKET_s *)obj->process290)->locator = locator;
    }
  }
  if (type != 0xff && obj != NULL && obj->p1158 == NULL) {
    GameObject_s *rider = AddDynamicCreature(type, &obj->v80, 0, script, NULL,
                                             NULL, 0, NULL, NULL, 0, set, NULL);
    if (rider != NULL) {
      if (locator_after != NULL)
        ((AIPACKET_s *)rider->process290)->locator = locator_after;
      else if (locator != NULL)
        ((AIPACKET_s *)rider->process290)->locator = locator;
      if (keep == 1)
        rider->flags1580 |= 8;
      TakeOverGameObject(rider, obj, 0, 1);
    }
  }
  return 1;
}

void FUN_004bd190(void *a, void *b, u16 i, i32 j);
i32 NuAToI(const char *s);

// FUNCTION: LEGOBATMAN 0x0046dee0
i32 Action_CreateCoupled(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  nuvec_s pos;
  f32 scale;
  char *main_script;
  char *trailer_script;
  GameObject_s *obj;
  GameObject_s *trailer;
  u32 main_type;
  u32 trailer_type;
  i32 join_locator;
  i32 couple_point;
  i32 dont_rotate;
  i32 set_on_surface;
  AILOCATORSET_s *locator_set;
  AILOCATOR_s *locator;
  i32 creature_set;
  i32 i;
  char *s;
  pos.x = 0.0f;
  pos.y = 0.0f;
  pos.z = 0.0f;
  scale = (-1.0f);
  obj = 0;
  main_script = "default";
  trailer_script = "default";
  trailer = 0;
  creature_set = 0;
  main_type = 0xffffffff;
  trailer_type = 0xffffffff;
  join_locator = -1;
  couple_point = -1;
  dont_rotate = 0;
  set_on_surface = 1;
  locator_set = 0;
  locator = 0;
  if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
    obj = packet->pd0->obj;
  if (flags != 0 && (i = 0, 0 < argc)) {
    do {
      if ((s = NuStrIStr(args[i], "mainbody")) != 0) {
        if (g_unk00ad68ec != 0 && g_unk00ad68fc != 0) {
          main_type = g_unk00ad68ec(s + 9);
          if (main_type != 0xff)
            main_type = g_unk00ad68fc(main_type);
        }
      } else if ((s = NuStrIStr(args[i], "MBScript")) != 0) {
        main_script = s + 9;
      } else if ((s = NuStrIStr(args[i], "join_locator")) != 0) {
        s += NuStrLen("join_locator") + 1;
        join_locator = NuAToI(s);
      } else if ((s = NuStrIStr(args[i], "trailer")) != 0) {
        if (g_unk00ad68ec != 0 && g_unk00ad68fc != 0) {
          trailer_type = g_unk00ad68ec(s + 8);
          if (trailer_type != 0xff)
            trailer_type = g_unk00ad68fc(trailer_type);
        }
      } else if ((s = NuStrIStr(args[i], "TScript")) != 0) {
        trailer_script = s + 8;
      } else if ((s = NuStrIStr(args[i], "couple_point")) != 0) {
        s += NuStrLen("couple_point") + 1;
        couple_point = NuAToI(s);
      } else if ((s = NuStrIStr(args[i], "addtoset")) != 0) {
        creature_set = (i32)AIParamToFloat(process, s + 9);
      } else if ((s = NuStrIStr(args[i], "locator=")) != 0) {
        locator = AIPathFindLocator(sys, s + 8);
      } else if ((s = NuStrIStr(args[i], "locator_set=")) != 0) {
        locator_set = AIPathFindLocatorSet(sys, s + 12);
      } else if ((s = NuStrIStr(args[i], "scale")) != 0) {
        scale = AIParamToFloat(process, s + 6);
      } else if (NuStrIStr(args[i], "dont_rotate_coupled") != 0) {
        dont_rotate = 1;
      } else if (NuStrICmp("dont_set_on_surface", args[i]) == 0) {
        set_on_surface = 0;
      }
      i++;
    } while (i < argc);
    if (locator_set != 0) {
      AILOCATOR_s *first = 0;
      if (locator_set->locator_count != 0)
        first = (AILOCATOR_s *)((u8 *)((AssignLocatorAISys_s *)sys)->locators +
                                *locator_set->locator_entries * 0x44);
      process->locator_set = locator_set;
      if (first != 0)
        pos = *(nuvec_s *)((u8 *)first + 0x10);
    } else {
      if (locator == 0)
        goto owner_pos;
      pos = *(nuvec_s *)((u8 *)locator + 0x10);
    }
  } else {
  owner_pos:
    if (packet != 0 && packet->pd0 != 0)
      pos = packet->pd0->pos5c;
  }
  if (main_type != 0xffffffff &&
      (obj = AddDynamicCreature(main_type, &pos, 0, main_script, 0, 0,
                                set_on_surface, 0, 0, 0, 0, 0)) != 0 &&
      locator_set != 0)
    *(void **)((u8 *)obj + 0x33c) = locator_set;
  if (trailer_type != 0xff && obj != 0 && *(i32 *)((u8 *)obj + 0x1160) == 0 &&
      (trailer =
           AddDynamicCreature(trailer_type, &obj->v80, 0, trailer_script, 0, 0,
                              set_on_surface, 0, 0, 0, creature_set, 0)) != 0 &&
      locator_set != 0)
    *(void **)((u8 *)trailer + 0x33c) = locator_set;
  if (scale != (-1.0f)) {
    if (obj == 0)
      goto done;
    if (trailer != 0) {
      *(f32 *)((u8 *)obj + 0x152c) = scale;
      *(f32 *)((u8 *)obj + 0x1560) = scale;
      *(f32 *)((u8 *)obj + 0xa8) =
          *(f32 *)(*(u8 **)((u8 *)obj + 0x54) + 0x3c) * scale;
      *(f32 *)((u8 *)trailer + 0x152c) = scale;
      *(f32 *)((u8 *)trailer + 0x1560) = scale;
      *(f32 *)((u8 *)trailer + 0xa8) =
          scale * *(f32 *)(*(u8 **)((u8 *)trailer + 0x54) + 0x3c);
    }
  }
  if (obj != 0 && trailer != 0 && join_locator != -1) {
    if (couple_point > -1)
      FUN_004bd190(obj, trailer, join_locator, couple_point);
    else
      FUN_004bd190(obj, trailer, join_locator, -1);
  }
done:
  if (dont_rotate)
    *(u32 *)((u8 *)trailer + 0x1310) |= 0x10000000;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046e4e0
i32 Action_ThrowDetonator(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **params, i32 param_count,
                          i32 first_time, f32 dt) {
  BlowupTarget_s *blowup = NULL;
  i32 explode = 0;
  i32 targettable = 1;
  GameObject_s *opponent = NULL;
  GameObject_s *obj;
  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL)
    return 1;
  obj = packet->pd0->obj;
  if (first_time) {
    for (i32 i = 0; i < param_count; i++) {
      char *value;
      if (NuStrIStr(params[i], "opponent=last_attacker") != NULL) {
        opponent = obj->last_attacker;
      } else if (NuStrIStr(params[i], "opponent=opponent") != NULL) {
        if (((AIPACKET_s *)obj->process290)->pe4 != NULL)
          opponent = ((AIPACKET_s *)obj->process290)->pe4->obj;
      } else if ((value = NuStrIStr(params[i], "opponent=")) != NULL) {
        opponent = GetNamedGameObject(sys, value + 9);
      } else if ((value = NuStrIStr(params[i], "blowup=")) != NULL) {
        GIZMO_s *gizmo = GizmoFindByName(g_unk00960894->gizmoSys2b0c,
                                         blowup_gizmotype_id, value + 7);
        if (gizmo != NULL)
          blowup = (BlowupTarget_s *)gizmo->object;
      } else if (NuStrICmp(params[i], "explode_on_impact") == 0) {
        explode = 1;
      } else if (NuStrICmp(params[i], "targettable=FALSE") == 0) {
        targettable = 0;
      }
    }
  }
  obj->b9db = 0x2e;
  memset(&obj->force_target, 0, 0x10);
  if (opponent != NULL)
    obj->force_target = opponent;
  else if (blowup != NULL)
    obj->blowup_target = blowup;
  obj->b9e1 = 0;
  if (targettable)
    obj->b9e1 = 1;
  if (explode)
    obj->b9e1 |= 2;
  if (obj->b9db == 6) {
    FastWeaponIn(obj, 0);
    obj->s9d0 = 0x65;
  } else if (obj->b9db == 7) {
    FastWeaponOut(obj, 0);
    obj->s9d0 = 0x6e;
  } else if (obj->b131c == 1) {
    obj->s9d0 = 0x6f;
  } else if (obj->flags130c & 0x80000) {
    obj->s9d0 = 0x6e;
  } else {
    obj->s9d0 = 0x65;
  }
  if (((void **)obj->p50->p0c)[obj->s9d0] == NULL)
    obj->s9d0 = 0x65;
  obj->flags9e4 &= ~0x40;
  if (((void **)obj->p50->p0c)[obj->s9d0] != NULL)
    obj->f98c = AnimDuration(obj->type15b0, obj->s9d0, 0.0f, 0.0f, 1);
  else
    obj->f98c = 1.0f;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046eee0
i32 Action_ForceLightning(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **params, i32 param_count,
                          i32 first_time, f32 dt) {
  GameObject_s *obj = NULL;
  nuvec_s target;
  nuvec_s dir;
  nuvec_s origin[2];
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)
    obj = packet->pd0->obj;
  if (first_time && param_count > 0) {
    for (i32 i = 0; i < param_count; i++) {
      char *value = NuStrIStr(params[i], "locator=");
      if (value != NULL) {
        AILOCATOR_s *loc = AIPathFindLocator(sys, value + 8);
        if (loc != NULL) {
          process->action_pos = *(nuvec_s *)((u8 *)loc + 0x10);
          process->action_data_1 = 1;
        }
      } else if ((value = NuStrIStr(params[i], "randxz=")) != NULL) {
        process->action_data_4 = AIParamToFloat(process, value + 7);
      }
    }
  }
  if (obj == NULL || process->action_data_1 == 0)
    return 0;
  ForceLightning_Origin(obj, &origin[0], &origin[1]);
  target = process->action_pos;
  if (process->action_data_4 > 0.0f) {
    target.x +=
        process->action_data_4 -
        NuRandFloat() * (process->action_data_4 + process->action_data_4);
    target.z +=
        process->action_data_4 -
        NuRandFloat() * (process->action_data_4 + process->action_data_4);
  }
  for (i32 i = 0; i < 2; i++) {
    if (origin[i].y != 1000000000.0) {
      f32 dist = NuVecDist(&target, &origin[i], &dir);
      NuLgtLaser(lightning_type, lightning_sizew[0], lightning_sizel[0],
                 lightning_sizewab[0], &origin[i], &dir, lightning_col[0],
                 lightning_endw[0], dist);
      PlaySfx("ForceLightningLp", &process->action_pos);
    }
  }
  packet->look_target = &process->action_pos;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0046f500
i32 Action_SetTechnoComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **args, int argc,
                             int flags, f32 time) {
  i32 complete = 1;
  TECHNO_s *techno = 0;
  GameObject_s *obj = 0;
  Unk_AIPacketObj *api;
  char *s;
  i32 i;
  if (packet && packet->pd0)
    obj = packet->pd0->obj;
  if (flags) {
    for (i = 0; i < argc; i++) {
      if ((s = NuStrIStr(args[i], "techno"))) {
        s = s + NuStrLen("techno") + 1;
        GIZMO_s *gizmo = GizmoFindByName(
            g_unk00960894->gizmoSys2b0c,
            GizmoGetTypeIDByName(g_unk00960894->gizmoSys2b0c, "Techno"), s);
        if (gizmo != 0 && gizmo->object != 0)
          techno = (TECHNO_s *)gizmo->object;
      } else if (!NuStrICmp(args[i], "FALSE")) {
        complete = 0;
      } else if ((s = NuStrIStr(args[i], "controlling"))) {
        s = s + NuStrLen("controlling") + 1;
        obj = GetNamedGameObjectInl(g_unk00960894->aiSys2bf8, s);
      }
    }
    if (obj)
      techno = Technos_FindControllingTechno(obj);
    if (techno)
      techno->complete = complete;
  }
  return 1;
}

#include "leveldata_unk.h"

// GLOBAL: LEGOBATMAN 0x00ab0894
extern i32 FreePlay;

LEVELDATA_s *Level_FindByName(char *name, i32 *idx_out);
void *NewCutScene(void *a, void *cutscene_sys, char *name, i32 b);
LEVELDATA_s *Area_FindStatusLevel(AREADATA_s *area, i32 *index);
void GoToNewLevel(i32 idx);
void CompleteLevel(WORLDINFO_s *world);

// FUNCTION: LEGOBATMAN 0x0046f880
i32 Action_CompleteLevel(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  char *cutscene = 0;
  LEVELDATA_s *level = 0;
  LEVELDATA_s *freeplay_level = 0;
  if (flags != 0) {
    for (i32 index = 0; index < argc; ++index) {
      char *value = NuStrIStr(args[index], "cutscene=");
      if (value != 0) {
        cutscene = value + NuStrLen("cutscene=");
      } else if ((value = NuStrIStr(args[index], "newlevel=")) != 0) {
        value += NuStrLen("newlevel=");
        level = Level_FindByName(value, 0);
      } else if ((value = NuStrIStr(args[index], "freeplay_level=")) != 0) {
        value += NuStrLen("freeplay_level=");
        freeplay_level = Level_FindByName(value, 0);
      }
    }
    if (FreePlay == 0 && cutscene != 0 &&
        NewCutScene(0, g_unk00960894->cutscene_sys, cutscene, 0) != 0)
      return 1;
    if (FreePlay != 0) {
      if (freeplay_level != 0) {
        GoToNewLevel(freeplay_level->index);
        return 1;
      }
      if (level != 0 && (level->flags & 0xe0) != 0)
        level = Area_FindStatusLevel(g_unk00960894->area, 0);
    }
    if (level != 0)
      GoToNewLevel(level->index);
    else
      CompleteLevel(g_unk00960894);
  }
  return 1;
}

struct TORPEDOPACKET_s {
  u8 count;  // 0x00
  u8 flags1; // 0x01
  u8 pad2;
  u8 field_03; // 0x03
  u8 field_04; // 0x04
  u8 pad5[3];
  f32 field_08; // 0x08
  u8 padc[0x3c - 0xc];
  nuvec_s pickup_positions[6]; // 0x3c
  i32 field_84;                // 0x84
};

i32 getMaxTorpedos(void *a);
void FreeTorpedoPacket(TORPEDOPACKET_s **packet);
TORPEDOPACKET_s *GetTorpedoPacket(void);

// FUNCTION: LEGOBATMAN 0x00470370
i32 Action_AddTorpedoPacket(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  GameObject_s *obj = 0;
  i32 torpedo_count = 0;
  u8 packet_flags = 0;
  char *s;
  if (packet && packet->pd0 && packet->pd0->obj)
    obj = packet->pd0->obj;
  if (flags) {
    for (i32 i = 0; i < argc; i++) {
      if ((s = NuStrIStr(args[i], "torpedo"))) {
        torpedo_count = (i32)AIParamToFloat((AISCRIPTPROCESS_s *)packet, s + 8);
        if (torpedo_count < 0)
          torpedo_count = 0;
        else if (torpedo_count > getMaxTorpedos(0))
          torpedo_count = getMaxTorpedos(0);
      } else if (NuStrICmp(args[i], "CANBESTOLEN") == 0) {
        packet_flags |= 0x20;
      }
    }
  }
  if (obj) {
    if (obj->torpedo)
      FreeTorpedoPacket(&obj->torpedo);
    obj->torpedo = GetTorpedoPacket();
    if (obj->torpedo && torpedo_count) {
      obj->torpedo->count = torpedo_count;
      obj->torpedo->flags1 |= packet_flags;
      for (i32 i = 0; i < torpedo_count; i++) {
        obj->torpedo->pickup_positions[i] = obj->v80;
        obj->torpedo->field_08 = 0.4f;
        obj->torpedo->field_03 = 0;
      }
    }
  }
  return 1;
}

struct Unk00470ae0Info {
  char pad0[4];
  i32 type;
};
struct Unk00470ae0Node {
  char pad0[8];
  char **args;
  i32 argc;
  Unk00470ae0Info *info;
  NULISTHDR inner;
};
void FUN_0059f4e0(i32 a, i32 b, char *s, i32 c);

// FUNCTION: LEGOBATMAN 0x00470ae0
void GameAIScriptAddLevelSfx(i32 a, NULISTHDR *list) {
  if (list == NULL)
    return;
  NULISTLNK *outer = NuListGetHead(list);
  while (outer != NULL) {
    NULISTLNK *mid = NuListGetHead((NULISTHDR *)((char *)outer + 0x14));
    while (mid != NULL) {
      NULISTHDR *h = (NULISTHDR *)((char *)mid + 0x10);
      Unk00470ae0Node *n = (Unk00470ae0Node *)NuListGetHead(h);
      while (n != NULL) {
        if (n->info != NULL && n->info->type == 0x465ab0) {
          for (i32 i = 0; i < n->argc; i++) {
            char *s = NuStrIStr(n->args[i], "name=");
            if (s != NULL)
              FUN_0059f4e0(a, 0, s + 5, -1);
          }
        }
        n = (Unk00470ae0Node *)NuListGetNext(h, (NULISTLNK *)n);
      }
      mid = NuListGetNext((NULISTHDR *)((char *)outer + 0x14), mid);
    }
    outer = NuListGetNext(list, outer);
  }
}

// FUNCTION: LEGOBATMAN 0x004717b0
i32 Action_StunOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time) {
  i32 stun_flags = 0;
  f32 stun_time = 5.0f;
  GameObject_s *self = packet->pd0->obj;
  GameObject_s *target = packet->pe4->obj;
  char *s;
  i32 i;
  if (argc > 0)
    for (i = 0; i < argc; i++) {
      if ((s = NuStrIStr(args[i], "stun_time")) != NULL) {
        s += NuStrLen("stun_time") + 1;
        stun_time = AIParamToFloatEx(packet, process, s);
      } else if (NuStrIStr(args[i], "stun_player"))
        stun_flags |= 0x80000;
      else if (NuStrIStr(args[i], "nearest"))
        target = packet->pd4->obj;
    }
  StunGameObject(target, self, stun_time, stun_flags);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00463850
i32 Action_PrefersPlayers(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *object = packet->pd0->obj;
  *(u32 *)((u8 *)object + 0x1410) |= 4;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1410) &= ~4;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004638d0
i32 Action_SetBoltsDontGetDeflectedBack(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char **args,
                                        int argc, int flags, f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *object = packet->pd0->obj;
  *(u32 *)((u8 *)object + 0x1410) |= 0x80;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1410) &= ~0x80;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00463960
i32 Action_CanShootObstructions(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *object = packet->pd0->obj;
  *(u32 *)((u8 *)object + 0x1410) |= 0x1;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1410) &= ~0x1;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004639e0
i32 Action_UseBigJumpToJump(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *object = packet->pd0->obj;
  *(u32 *)((u8 *)object + 0x1418) |= 0x1;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1418) &= ~0x1;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00463a60
i32 Action_IgnoreTurnAroundSpline(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *object = packet->pd0->obj;
  *(u32 *)((u8 *)object + 0x1418) |= 0x2;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1418) &= ~0x2;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00463ae0
i32 Action_CanMoveWhenDeactivated(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *object = packet->pd0->obj;
  *(u32 *)((u8 *)object + 0x1418) |= 0x4;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1418) &= ~0x4;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00463c50
i32 Action_DontAttack(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char **args, int argc, int flags,
                      f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *object = packet->pd0->obj;
  *(u32 *)((u8 *)object + 0x1418) |= 0x10;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1418) &= ~0x10;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00463cd0
i32 Action_CanPullLevers(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *object = packet->pd0->obj;
  *(u32 *)((u8 *)object + 0x1410) |= 0x8000000;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1410) &= ~0x8000000;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00463d60
i32 Action_CanHitForceObjects(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *object = packet->pd0->obj;
  *(u32 *)((u8 *)object + 0x140c) |= 0x400;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x140c) &= ~0x400;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00463df0
i32 Action_AlwaysBackFlip(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *object = packet->pd0->obj;
  *(u32 *)((u8 *)object + 0x140c) |= 0x1000;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x140c) &= ~0x1000;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00463e80
i32 Action_PlayerSpeederHack(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **args, int argc,
                             int flags, f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *object = packet->pd0->obj;
  *(u32 *)((u8 *)object + 0x1418) |= 0x40;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1418) &= ~0x40;
    }
  }
  return 1;
}

extern void (*SetPlayerControlFn)(GameObject_s *object);
void AIScriptSetBaseScriptStateByName(AIPACKET_s *packet, char *name);
void ResetAICreature(GameObject_s *obj, AISYS_s *sys);

// FUNCTION: LEGOBATMAN 0x00453a10
i32 Action_Activate(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                    AIPACKET_s *packet, char **args, int argc, int flags,
                    f32 time) {
  i32 set = 0;
  GameObject_s *obj = NULL;
  if (flags == 0)
    return 1;
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)
    obj = packet->pd0->obj;
  for (i32 i = 0; i < argc; i++) {
    char *value = NuStrIStr(args[i], "character=");
    if (value != NULL) {
      obj = GetNamedGameObjectInl(sys, value + 10);
    } else if ((value = NuStrIStr(args[i], "set=")) != NULL) {
      set = (i32)AIParamToFloat(process, value + 4);
      if (set < 0 || set > 16)
        set = 0;
    }
  }
  if (set != 0) {
    GameObject_s *o = Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
      if ((o->flags1fc & 1) && o->process290[0xb4] == set) {
        if (o->b3c8 == 0xff) {
          o->flags1fc |= 0x1000;
          if (SetPlayerControlFn != NULL)
            SetPlayerControlFn(o);
          else
            AIScriptSetBaseScriptStateByName((AIPACKET_s *)o->process290,
                                             "Base");
        } else {
          ResetAICreature(o, sys);
        }
        aicreature_sets_alive[set - 1]++;
      }
    }
    return 1;
  }
  if (obj != NULL) {
    if (obj->b3c8 == 0xff) {
      obj->flags1fc |= 0x1000;
      if (SetPlayerControlFn != NULL)
        SetPlayerControlFn(obj);
      else
        AIScriptSetBaseScriptStateByName((AIPACKET_s *)obj->process290, "Base");
    } else {
      ResetAICreature(obj, sys);
    }
    if (obj->process290[0xb4] != 0 && obj->process290[0xb4] <= 16)
      aicreature_sets_alive[obj->process290[0xb4] - 1]++;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00453dc0
i32 Action_CanDefend(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                     AIPACKET_s *packet, char **args, int argc, int flags,
                     f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *object = packet->pd0->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x140c) |= 0x20;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "false") == 0)
        *(u32 *)((u8 *)object + 0x140c) &= ~0x20;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00453e50
i32 Action_DontAimAt(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                     AIPACKET_s *packet, char **args, int argc, int flags,
                     f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *object = packet->pd0->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x1414) |= 0x8;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "false") == 0)
        *(u32 *)((u8 *)object + 0x1414) &= ~0x8;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00453ee0
i32 Action_ImmuneToKillTerrain(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *object = packet->pd0->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x140c) |= 0x400000;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "false") == 0)
        *(u32 *)((u8 *)object + 0x140c) &= ~0x400000;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00453f70
i32 Action_ImmuneToBolts(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *object = packet->pd0->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x140c) |= 0x800000;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "false") == 0)
        *(u32 *)((u8 *)object + 0x140c) &= ~0x800000;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004540d0
i32 Action_CanUseWeapon(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *object = packet->pd0->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x140c) |= 0x80;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "false") == 0)
        *(u32 *)((u8 *)object + 0x140c) &= ~0x80;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00454160
i32 Action_SetBoss(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                   char **args, int argc, int flags, f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *object = packet->pd0->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x140c) |= 0x80000000;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "false") == 0)
        *(u32 *)((u8 *)object + 0x140c) &= ~0x80000000;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00454c80
i32 Action_UpdateSockPos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *object = packet->pd0->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x140c) |= 0x40000;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "false") == 0)
        *(u32 *)((u8 *)object + 0x140c) &= ~0x40000;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00460180
i32 Action_ApplyGravity(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *object = packet->pd0->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x1410) &= ~0x8;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1410) |= 0x8;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00460210
i32 Action_ConveyorOverride(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *object = packet->pd0->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x1418) |= 0x800000;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1418) &= ~0x800000;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004602a0
i32 Action_IgnoreShoveSystem(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **args, int argc,
                             int flags, f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *object = packet->pd0->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x1410) |= 0x10;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1410) &= ~0x10;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00460330
i32 Action_CannotBeForcedBack(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *object = packet->pd0->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x1414) |= 0x1;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1414) &= ~0x1;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004603c0
i32 Action_CanTurn(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                   char **args, int argc, int flags, f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *object = packet->pd0->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x1414) |= 0x2;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1414) &= ~0x2;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00460560
i32 Action_CannotBeSeen(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *object = packet->pd0->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x1410) |= 0x20;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1410) &= ~0x20;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00463450
i32 Action_OnlyActiveWhenTakenOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *object = packet->pd0->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x1580) |= 0x10;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1580) &= ~0x10;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00470140
i32 Action_CanHelpWithTriggers(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *object = packet->pd0->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x1414) |= 0x100000;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1414) &= ~0x100000;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004702e0
i32 Action_CanCollideWithObjects(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *object = packet->pd0->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x1414) &= ~0x200000;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "TRUE") == 0)
        *(u32 *)((u8 *)object + 0x1414) |= 0x200000;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00470730
i32 Action_SetShootOpponents(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **args, int argc,
                             int flags, f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *object = packet->pd0->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x140c) |= 0x800;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "false") == 0)
        *(u32 *)((u8 *)object + 0x140c) &= ~0x800;
    }
  }
  return 1;
}

void Hint_CancelCurrent(void);

// FUNCTION: LEGOBATMAN 0x004611c0
i32 Action_CancelHint(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char **args, int argc, int flags,
                      f32 time) {
  Hint_CancelCurrent();
  return 1;
}

void GameCam_Reset(GAMECAMERA_s *camera);

// FUNCTION: LEGOBATMAN 0x00460ec0
i32 Action_ResetGameCamera(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time) {
  if (flags != 0)
    GameCam_Reset(g_unk0095f624);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045bbf0
i32 Action_AddToSet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                    AIPACKET_s *packet, char **args, int argc, int flags,
                    f32 time) {
  GameObject_s *obj;
  i32 i;
  if (flags == 0 || packet == NULL || packet->pd0 == NULL ||
      packet->pd0->obj == NULL)
    return 1;
  obj = packet->pd0->obj;
  if (obj != NULL) {
    for (i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "Reset") == 0) {
        obj->process290[0xb4] = 0;
        continue;
      }
      i32 set = (i32)AIParamToFloat(process, args[i]);
      if ((u32)(set - 1) <= 15) {
        obj->process290[0xb4] = (u8)set;
        aicreature_sets_alive[set - 1]++;
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045bf80
i32 Action_BreakFormation(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  // 0x144: the packet's formation; +0x50 bit 3: moving.
  if (packet != 0 && *(u8 **)((u8 *)packet + 0x144) != 0)
    *(u32 *)(*(u8 **)((u8 *)packet + 0x144) + 0x50) &= ~8;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045bfb0
i32 Action_FormationMove(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  if (packet != 0 && *(u8 **)((u8 *)packet + 0x144) != 0)
    *(u32 *)(*(u8 **)((u8 *)packet + 0x144) + 0x50) |= 8;
  return 1;
}

void LetGoOfBalloon(GameObject_s *object);
void EatVictim(GameObject_s *object);
void ReleaseEat(GameObject_s *object);
void StartLaunch(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x0046f6e0
i32 Action_LetGoOfBalloon(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  if (packet != 0 && packet->pd0 != 0)
    LetGoOfBalloon(packet->pd0->obj);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045a910
i32 Action_EatVictim(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                     AIPACKET_s *packet, char **args, int argc, int flags,
                     f32 time) {
  if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
    EatVictim(packet->pd0->obj);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045a950
i32 Action_ReleaseVictim(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
    ReleaseEat(packet->pd0->obj);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045c530
i32 Action_Launch(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                  char **args, int argc, int flags, f32 time) {
  if (flags != 0 && packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
    StartLaunch(packet->pd0->obj);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045aed0
i32 Action_UseWeapon(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                     AIPACKET_s *packet, char **args, int argc, int flags,
                     f32 time) {
  if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0) {
    GameObject_s *object = packet->pd0->obj;
    if (object != 0)
      *(u32 *)((u8 *)object + 0x1410) |= 2;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00462b40
i32 Action_AIScriptAnimContextReset(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char **args, int argc,
                                    int flags, f32 time) {
  if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0) {
    GameObject_s *object = packet->pd0->obj;
    if (object != 0)
      object->b9db = 0x73;
  }
  return 1;
}

extern "C" void SetAnimTimeRandom(void *anim, void *time);

// FUNCTION: LEGOBATMAN 0x00462b80
i32 Action_AnimTimeRandom(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0) {
    GameObject_s *object = packet->pd0->obj;
    SetAnimTimeRandom(object->p50, (u8 *)object + 8);
  }
  return 1;
}

// Pad button bits ORed into the AI pad (+0x112c, +8).
// GLOBAL: LEGOBATMAN 0x0095f734
extern u32 g_unk0095f734;
// GLOBAL: LEGOBATMAN 0x0095f728
extern u32 g_unk0095f728;

// FUNCTION: LEGOBATMAN 0x0045ae40
i32 Action_PressTagButton(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0) {
    GameObject_s *object = packet->pd0->obj;
    if (object != 0)
      *(u32 *)((u8 *)object->p112c + 8) |= g_unk0095f734;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045ae80
i32 Action_PressActionButton(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **args, int argc,
                             int flags, f32 time) {
  if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0) {
    GameObject_s *object = packet->pd0->obj;
    if (object != 0) {
      *(u32 *)((u8 *)object->p112c + 8) |= g_unk0095f72c;
      object->flags140c |= 0x4200;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045bbb0
i32 Action_PressJumpButton(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time) {
  if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0) {
    GameObject_s *object = packet->pd0->obj;
    if (object != 0)
      *(u32 *)((u8 *)object->p112c + 8) |= g_unk0095f728;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004539c0
i32 Action_ClearTakeOverTarget(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time) {
  // 0x13bc: take-over target, linked both ways.
  if (flags != 0) {
    GameObject_s *object = packet->pd0->obj;
    if (object != 0) {
      GameObject_s *target = *(GameObject_s **)((u8 *)object + 0x13bc);
      if (target != 0) {
        *(GameObject_s **)((u8 *)object + 0x13bc) = 0;
        *(GameObject_s **)((u8 *)target + 0x13bc) = 0;
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00471c50
i32 Action_ResetContextAIAnimation(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time) {
  if (flags != 0 && packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0) {
    GameObject_s *object = packet->pd0->obj;
    if (object != 0 && object->b9db == 0x73)
      object->b9db = -1;
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x00a9637c
extern i32 g_unk00a9637c;

// FUNCTION: LEGOBATMAN 0x004611d0
i32 Action_DisableNarrowSocks(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  if (args != 0 && argc != 0 && args[0] != 0 &&
      NuStrICmp("FALSE", args[0]) == 0) {
    g_unk00a9637c = 0;
    return 1;
  }
  g_unk00a9637c = 1;
  return 1;
}

extern GameObject_s *Player[8];
i32 SuperCarry_Carrying(GameObject_s *object);
void SuperCarry_Release(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x00471c00
i32 Action_ForceDropSuperCarryItems(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char **args, int argc,
                                    int flags, f32 time) {
  for (i32 i = 0; i < 2; i++) {
    if (Player[i] != 0 && (((u8 *)Player[i])[0x1fc] & 0x80) &&
        SuperCarry_Carrying(Player[i]) != 0)
      SuperCarry_Release(Player[i]);
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x00960594
extern char g_unk00960594;

// FUNCTION: LEGOBATMAN 0x00472ff0
i32 Action_GetOutRideObject(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  GameObject_s *object = 0;
  if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
    object = packet->pd0->obj;
  if (object == 0)
    return 0;
  char context = g_unk00960594;
  *(f32 *)((u8 *)object + 0x98c) = 0.0f;
  object->b9db = context;
  object->b9d9 = 3;
  object->s9d0 = -1;
  return 1;
}

// GLOBAL: LEGOBATMAN 0x009ccae0
extern i32 g_unk009ccae0;

// FUNCTION: LEGOBATMAN 0x0046f820
i32 Action_AlwaysDrawBossHitPoints(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time) {
  g_unk009ccae0 = 1;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        g_unk009ccae0 = 0;
    }
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x00aca8f8
extern i32 g_unk00aca8f8;

// FUNCTION: LEGOBATMAN 0x004728d0
i32 Action_NoFightingZone(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  if (flags != 0) {
    g_unk00aca8f8 = 1;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrIStr(args[i], "FALSE") != 0)
        g_unk00aca8f8 = 0;
    }
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x009c61c4
extern i32 g_unk009c61c4;

// FUNCTION: LEGOBATMAN 0x00472940
i32 Action_AllowFightingInMiniCut(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time) {
  if (flags != 0) {
    g_unk009c61c4 = 1;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrIStr(args[i], "FALSE") != 0)
        g_unk009c61c4 = 0;
    }
  }
  return 1;
}

extern PART_s *Part;
extern i32 MAXPARTS;
void KillPart(PART_s *part, i32 reason);
void PartKill_ForceThrow(PART_s *part, i32 reason);

// FUNCTION: LEGOBATMAN 0x0045c050
i32 Action_RemoveThrownForceObjects(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char **args, int argc,
                                    int flags, f32 time) {
  PART_s *part = Part;
  for (i32 i = 0; i < MAXPARTS; i++, part++) {
    if ((part->flags148 & 1) != 0 && part->kill_callback == PartKill_ForceThrow)
      KillPart(part, 0);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045fbe0
i32 Action_SetDefaultMovementRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time) {
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++)
      DEFAULT_MOVE_RANGE = AIParamToFloat(process, args[i]);
  }
  return 1;
}

void Hint_SetComplete(i32 id);

// FUNCTION: LEGOBATMAN 0x0045fdf0
i32 Action_SetScaleOverride(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **params, i32 num_params,
                            i32 first_time, f32 elapsed) {
  GameObject_s *object;
  f32 minimum = 1000000000.0f;
  f32 maximum = 1000000000.0f;
  f32 time = 0.0f;
  f32 target = 1000000000.0f;
  f32 random;
  char *value;
  i32 index;

  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL)
    return 1;
  object = packet->pd0->obj;
  if (first_time) {
    for (index = 0; index < num_params; index++) {
      if (NuStrICmp(params[index], "reset") == 0) {
        target = 1000000000.0f;
      } else if ((value = NuStrIStr(params[index], "min=")) != NULL) {
        minimum = AIParamToFloat(process, value + 4);
      } else if ((value = NuStrIStr(params[index], "max=")) != NULL) {
        maximum = AIParamToFloat(process, value + 4);
      } else if ((value = NuStrIStr(params[index], "time")) != NULL) {
        value += NuStrLen("time") + 1;
        time = AIParamToFloat(process, value);
      } else {
        target = AIParamToFloat(process, params[index]);
      }
    }
    if (time != 0.0f) {
      if (minimum != 1000000000.0 && maximum != 1000000000.0) {
        random = NuRandFloat();
        target = (1.0f - random) * minimum + random * maximum;
      }
      if (*(f32 *)((u8 *)object + 0x1560) == 1000000000.0)
        *(f32 *)((u8 *)object + 0x1560) = object->f152c;
      process->action_data_4 = time;
      process->action_data_5 =
          (target - *(f32 *)((u8 *)object + 0x1560)) / time;
    } else {
      if (minimum != 1000000000.0 && maximum != 1000000000.0) {
        random = NuRandFloat();
        *(f32 *)((u8 *)object + 0x1560) =
            (1.0f - random) * minimum + random * maximum;
      } else {
        *(f32 *)((u8 *)object + 0x1560) = target;
      }
      return 1;
    }
  }
  if (process->action_data_4 > 0.0f) {
    if (process->action_data_4 > FRAMETIME) {
      *(f32 *)((u8 *)object + 0x1560) += FRAMETIME * process->action_data_5;
      process->action_data_4 -= FRAMETIME;
      return 0;
    }
    *(f32 *)((u8 *)object + 0x1560) +=
        process->action_data_5 * process->action_data_4;
    process->action_data_4 = 0.0f;
    return 1; // both returns are needed: c2 counts them before merging
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00461140
i32 Action_SetHintComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time) {
  i32 id = -1;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "id");
      if (s != 0)
        id = (i32)AIParamToFloat(process, s + 3);
    }
    Hint_SetComplete(id);
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x009c5fe8
extern i32 party_cant_be_under_cover;

// FUNCTION: LEGOBATMAN 0x004707c0
i32 Action_PartyCanBeUnderCover(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  if (flags != 0) {
    party_cant_be_under_cover = 0;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        party_cant_be_under_cover = 1;
    }
  }
  return 1;
}

struct GIZMOBLOWUPTYPE_s {
  u8 pad0[0x106];
  i8 b106; // 0x106
};

struct GIZMOBLOWUP_s {
  u8 pad0[0x58];
  nuvec_s pos58; // 0x58
  u8 pad64[0xa0 - 0x64];
  union {
    u8 output_flags; // 0xa0, bit 0: already blown up
    u32 flags;       // 0xa0
  };
  u8 pada4[0xa8 - 0xa4];
  u16 sa8; // 0xa8
  u8 padaa[0xb0 - 0xaa];
  GIZMOBLOWUPTYPE_s *type; // 0xb0
  f32 fb4;                 // 0xb4
};

i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type,
                      i32 damage, GameObject_s *object, i32 hit_context);

// FUNCTION: LEGOBATMAN 0x00464f80
i32 Action_TriggerBlowUp(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  GIZMOBLOWUP_s *blowup = NULL;
  if (flags != 0) {
    i32 i;
    for (i = 0; i < argc; i++) {
      char *value = NuStrIStr(args[i], "name=");
      if (value != NULL) {
        GIZMO_s *gizmo = GizmoFindByName(g_unk00960894->gizmoSys2b0c,
                                         blowup_gizmotype_id, value + 5);
        if (gizmo != NULL)
          blowup = (GIZMOBLOWUP_s *)gizmo->object;
      }
    }
    if (blowup != NULL && (blowup->output_flags & 1) == 0)
      GizmoBlowupBlowup(blowup, 1, -1, 1, NULL, 1);
  }
  return 1;
}

static inline GameObject_s *NamedGameObject(AISYS_s *sys, char *name) {
  if (GetNamedAPIObjectFn != NULL) {
    Unk_AIPacketObj *named = GetNamedAPIObjectFn(sys, name);
    if (named != NULL)
      return named->obj;
  }
  return NULL;
}

void SlowWeaponIn(GameObject_s *object);
extern u32 g_unk0095f73c;

struct MoveObj;
void FindForcePushTarget(MoveObj *object, i32 activate, i32 target_filter);
extern u32 g_unk0095f730;

struct ForcePushFlags {
  u32 pad0 : 10;
  u32 highlight_only : 1; // 0x400
};

// FUNCTION: LEGOBATMAN 0x00465030
i32 Action_ForcePush(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                     AIPACKET_s *packet, char **args, int argc, int flags,
                     f32 time) {
  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  if (flags) {
    process->action_data_3 = NULL;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "target=opponent") == 0) {
        process->action_data_3 = packet->pe4;
        if (process->action_data_3 == NULL)
          return 1;
      } else if (NuStrICmp(args[i], "target=nearestplayer") == 0) {
        GameObject_s *nearest = NULL;
        f32 best = g_unk00851344;
        i32 j;
        for (j = 0; j < 2; j++) {
          if (Player[j] != NULL && (Player[j]->b1fc & 0x80)) {
            f32 dist = NuVecDistSqr(&obj->v80, &Player[j]->v80, NULL);
            if (dist < best) {
              nearest = Player[j];
              best = dist;
            }
          }
        }
        if (nearest != NULL)
          process->action_data_3 = nearest;
      } else if (NuStrICmp(args[i], "target=nearestparty") == 0) {
        GameObject_s *nearest = NULL;
        f32 best = g_unk00851344;
        i32 j;
        for (j = 0; j < 8; j++) {
          if (Player[j] != NULL) {
            f32 dist = NuVecDistSqr(&obj->v80, &Player[j]->v80, NULL);
            if (dist < best) {
              nearest = Player[j];
              best = dist;
            }
          }
        }
        if (nearest != NULL)
          process->action_data_3 = nearest;
      } else {
        char *value = NuStrIStr(args[i], "target=");
        if (value != NULL) {
          process->action_data_3 = GetNamedGameObject(sys, value + 7);
          if (process->action_data_3 == NULL)
            return 1;
        } else if (NuStrICmp(args[i], "forcepush_highlight_only") == 0) {
          process->action_data_1 = 1;
        }
      }
    }
    if (obj->b9db == 0x1b && process->action_data_1 == 0 &&
        obj->force_target != NULL && process->action_data_3 == NULL) {
      obj->p112c->flags5a |= 0x10;
      obj->i11bc = (i32)obj->force_target;
      ((ForcePushFlags *)&obj->flags130c)->highlight_only =
          process->action_data_1;
      obj->b9db = -1;
      obj->flags130c &= ~0x100000;
      FindForcePushTarget((MoveObj *)obj, 0, 0);
    }
  }
  obj->p112c->flags5a |= 0x10;
  obj->p112c->buttons8 |= g_unk0095f730;
  obj->i11bc = (i32)process->action_data_3;
  ((ForcePushFlags *)&obj->flags130c)->highlight_only = process->action_data_1;
  if (process->action_object != NULL) {
    if (process->action_object != obj->force_target)
      return 1;
  } else if (obj->b9db == 0x1b && obj->force_target != NULL) {
    process->action_object = obj->force_target;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004653d0
i32 Action_ZapOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                       AIPACKET_s *packet, char **args, int argc, int flags,
                       f32 time) {
  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  if (flags != 0) {
    process->action_data_3 = packet->pe4;
    process->action_data_4 = 1.5f;
    for (i32 i = 0; i < argc; i++) {
      char *s;
      if ((s = NuStrIStr(args[i], "target=")) != NULL) {
        process->action_data_3 = NamedGameObject(sys, s + 7);
        if (process->action_data_3 == NULL)
          return 1;
      } else if ((s = NuStrIStr(args[i], "duration=")) != NULL) {
        process->action_data_4 = (f32)(i32)AIParamToFloat(process, s + 9);
      }
    }
  }
  if (*(i32 *)((u8 *)obj->p50->p0c + 0x45c) == 0) {
    if (FreePlay != 0) {
      process->action_timer -= time;
      if (process->action_timer < 0.0f) {
        process->action_timer = 0.5f;
        obj->p112c->buttons8 |= g_unk0095f73c;
      }
      return 0;
    }
  } else {
    GameObject_s *target = (GameObject_s *)process->action_data_3;
    if (target != NULL && (target->flags1fc & 0x1000) != 0 &&
        target->b257 == 0 && target->f1544 <= 0.0f) {
      obj->b9db = 0x7b;
      obj->s9d0 = 0x117;
      obj->force_target = target;
      f32 duration = process->action_data_4;
      obj->f98c = duration;
      if (duration == 0.0f)
        obj->f98c = 2.0f;
      obj->flags9e4 &= ~0x41;
      obj->f988 = 0.0f;
      target->b9db = 0x71;
      target->force_target = obj;
      target->s9d0 = *(i32 *)((u8 *)target->p50->p0c + 0x45c) != 0 ? 0x117 : 5;
      target->flags9e4 &= ~1;
      if ((obj->flags130c & 0x80000) != 0 && obj->weapon_scale_state == 0 &&
          obj->b9db != 6 && obj->b9db != 7) {
        if (obj->b24d != 0 && obj->p112c->f28 == 0.0f &&
            ((void **)obj->p50->p0c)[*(i16 *)((u8 *)obj + 0x1634)] != NULL &&
            (obj->b9db == -1 || (CInfo[obj->b9db].flags & 4) != 0))
          SlowWeaponIn(obj);
        else
          FastWeaponIn(obj, 1);
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00465730
i32 Action_DeflectPlayersPart(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  if (flags != 0) {
    GameObject_s *obj = packet->pd0->obj;
    obj->flags1410_lo |= 0x1000;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "FALSE") == 0)
          obj->flags1410_lo &= ~0x1000;
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00467eb0
i32 Action_DontRaycastLOS(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  if (flags != 0 && g_unk00960894->api_object_sys != 0) {
    g_unk00960894->api_object_sys->flags210 |= 1;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "false") == 0)
        g_unk00960894->api_object_sys->flags210 &= ~1;
    }
  }
  return 1;
}

void Unk00448b80(f32 dist);

// FUNCTION: LEGOBATMAN 0x0046e840
i32 Action_UseTimeBasedUpdate(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  i32 enabled = 0;
  if (packet != NULL && packet->pd0 != NULL) {
    GameObject_s *obj = packet->pd0->obj;
    if (flags) {
      i32 i;
      for (i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "TRUE") == 0)
          enabled = 1;
        else if (NuStrICmp(args[i], "FALSE") == 0)
          enabled = 0;
      }
    }
    obj->no_time_based_update = enabled == 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046e900
i32 Action_WalkBackwards(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  if (packet == NULL)
    return 1;
  if (flags != 0) {
    packet->movement_param = 1.0f;
    for (i32 i = 0; i < argc; i++) {
      if (AIActionParseSpeedFn == 0 ||
          AIActionParseSpeedFn(args[i], &packet->goal_speed_mode) == 0)
        packet->movement_param = AIParamToFloatEx(packet, process, args[i]);
    }
  }
  if (packet->pe4 != NULL && packet->pe4->ai != NULL) {
    GameObject_s *owner = packet->pd0->obj;
#define OPPONENT ((u8 *)packet->pe4->ai) // the opponent's AIPACKET_s
    AIMoveInstruction(
        packet, (nuvec_s *)(OPPONENT + 0x174), *(f32 *)(OPPONENT + 0x120),
        (AIPATHINFO *)(OPPONENT + 0x158), 2, packet->movement_param);
#undef OPPONENT
    *(u32 *)((u8 *)owner + 0x1410) |= 0x80000;
    owner->goal_speed_mode = 1; // WALK
  }
  return 0;
}

// WORLDINFO_s+0x2c00 entry.
struct LEVELSCRIPTPROCESS_s {
  char name[0x10]; // 0x00
  union {
    AISCRIPTPROCESS_s processor; // 0x10
    u8 pad10[0xcc];
  };
};

struct GIZFLOW_s;
void GizmoSysAddGizmos(GIZMOSYS_s *gizmo_sys, GIZFLOW_s *giz_flow, void *world);
void LevelScriptReStoreProgress(WORLDINFO_s *world,
                                LEVELSCRIPTPROCESS_s *process);
AISCRIPT *AIScriptFind(AISYS_s *sys, char *name, i32 can_use_default,
                       i32 search_level, i32 search_global);
struct nugspline_s *NuSplineFind(nugscn_s *scene, char *name);

// FUNCTION: LEGOBATMAN 0x0046ea00
i32 Action_AddScriptProcessor(AISYS_s *system, AISCRIPTPROCESS_s *processor,
                              AIPACKET_s *packet, char **params, i32 count,
                              i32 first_time, f32 elapsed) {
  i32 set = 0;
  char *script_name = NULL;
  char *name = NULL;
  AILOCATORSET_s *locator_set = NULL;
  AILOCATOR_s *locator = NULL;
  AIAREA_s *area = NULL;
  struct nugspline_s *spline = NULL;
  i32 override_count = 0;
  char override_names[4][32];
  f32 override_values[4];
  i32 index;
  i32 slot;
  char *value;
  char *separator;
  AISCRIPTPROCESS_s *created;
  if (first_time != 0) {
    for (index = 0; index < count; ++index) {
      if ((value = NuStrIStr(params[index], "script=")) != NULL) {
        value += 7;
        if (AIScriptFind(g_unk00960894->aiSys2bf8, value, 0, 1, 1) != NULL) {
          script_name = value;
        }
      } else if ((value = NuStrIStr(params[index], "name=")) != NULL) {
        name = value + 5;
      } else if ((value = NuStrIStr(params[index], "area=")) != NULL) {
        area = AISysFindArea(system, value + 5);
      } else if ((value = NuStrIStr(params[index], "locator_set=")) != NULL) {
        locator_set = AIPathFindLocatorSet(system, value + 12);
      } else if ((value = NuStrIStr(params[index], "locator=")) != NULL) {
        locator = AIPathFindLocator(system, value + 8);
      } else if ((value = NuStrIStr(params[index], "set=")) != NULL) {
        set = (i32)AIParamToFloat(processor, value + 4);
        if (set < 0 || set > 16) {
          set = 0;
        }
      } else if ((value = NuStrIStr(params[index], "spline=")) != NULL) {
        spline = NuSplineFind(g_unk00960894->scn140, value + 7);
      } else if ((value = NuStrIStr(params[index], "param")) != NULL) {
        if (override_count < 4) {
          NuStrNCpy(override_names[override_count], value + 6,
                    sizeof(override_names[override_count]));
          separator = NuStrIStr(override_names[override_count], "=");
          if (separator != NULL) {
            override_values[override_count] =
                AIParamToFloat(processor, separator + 1);
            *separator = '\0';
            ++override_count;
          }
        }
      }
    }
    if (script_name != NULL && g_unk00960894->processor_count < 32) {
      created = &((LEVELSCRIPTPROCESS_s *)
                      g_unk00960894->processors)[g_unk00960894->processor_count]
                     .processor;
      AIScriptProcessorInit(system, NULL, created, NULL, script_name, NULL, 0,
                            NULL, NULL);
      created->locator_set = locator_set;
      created->locator = locator;
      created->unknown_a0 = area;
      created->creature_set = (u8)set;
      created->unknown_ac = (NUGSPLINE *)spline;
      if (name != NULL) {
        NuStrCpy(((LEVELSCRIPTPROCESS_s *)
                      g_unk00960894->processors)[g_unk00960894->processor_count]
                     .name,
                 name);
      }
      LevelScriptReStoreProgress(
          g_unk00960894, &((LEVELSCRIPTPROCESS_s *)g_unk00960894
                               ->processors)[g_unk00960894->processor_count]);
      if (override_count != 0 && created->script != NULL) {
        for (index = 0; index < override_count; ++index) {
          for (slot = 0; slot < 4; ++slot) {
            if (NuStrICmp(override_names[index],
                          created->script->params[slot].name) == 0) {
              created->params[slot] = override_values[index];
              break;
            }
          }
        }
      }
      ++g_unk00960894->processor_count;
      GizmoSysAddGizmos(g_unk00960894->gizmoSys2b0c,
                        (GIZFLOW_s *)g_unk00960894->p2b10, g_unk00960894);
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046f160
i32 Action_SetUseOneAtOnce(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time) {
  GameObject_s *obj = NULL;
  i32 enabled = 1;
  if (flags != 0) {
    if (packet != NULL)
      obj = packet->pd0->obj;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        char *value = NuStrIStr(args[i], "character");
        if (value != NULL) {
          value += 10;
          if (NuStrICmp(value, "myself") == 0 && packet != NULL)
            obj = packet->pd0->obj;
          else
            obj = GetNamedGameObjectInl(g_unk00960894->aiSys2bf8, value);
        } else if (NuStrICmp(args[i], "FALSE") == 0) {
          enabled = 0;
        }
      }
    }
    if (obj != NULL)
      obj->use_one_at_once = enabled;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046fc00
i32 Action_CircleLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  u8 *locator;
  i32 index;
  char *value;
  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL ||
      packet->path_set == NULL || packet->path_node == NULL) {
    return 1;
  }
  if (flags != 0) {
    process->action_data_1 = 0;
    process->action_data_3 = process->locator;
    if (argc != 0) {
      for (index = 0; index < argc; ++index) {
        if (AIActionParseSpeedFn != NULL &&
            AIActionParseSpeedFn(args[index], &packet->goal_speed_mode) != 0) {
          continue;
        }
        value = NuStrIStr(args[index], "name=");
        if (value != NULL ||
            (value = NuStrIStr(args[index], "teleport")) != NULL) {
          value += NuStrLen("name=");
          process->action_data_3 = AIPathFindLocator(sys, value);
        } else if ((value = NuStrIStr(args[index], "goalrange")) != NULL) {
          value += NuStrLen("goalrange") + 1;
          packet->movement_param = AIParamToFloatEx(packet, process, value);
        } else if (NuStrICmp(args[index], "reverse") == 0) {
          packet->circle_clockwise = !packet->circle_clockwise;
        } else if (NuStrICmp(args[index], "anticlockwise") == 0) {
          packet->circle_clockwise = 0;
        } else if (NuStrICmp(args[index], "clockwise") == 0) {
          packet->circle_clockwise = 1;
        } else {
          packet->movement_param =
              AIParamToFloatEx(packet, process, args[index]);
        }
      }
    }
  }
  locator = (u8 *)process->action_data_3;
  if (locator == NULL) {
    return 1;
  }
  AIMoveInstruction(packet, (nuvec_s *)(locator + 0x10), packet->movement_param,
                    (AIPATHINFO *)(locator + 0x20), 3, packet->movement_param);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0046f470
i32 Action_SetAO_InitRowDist(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **args, int argc,
                             int flags, f32 time) {
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "Dist");
      if (s != 0)
        Unk00448b80(AIParamToFloat(process, s + 5));
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00472830
i32 Action_PlayerItemIgnoreLOS(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time) {
  i32 on = 1;
  if (packet == 0 || packet->pd0 == 0)
    return on;
  GameObject_s *obj = packet->pd0->obj;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (NuStrIStr(args[i], "FALSE") != 0)
        on = 0;
    }
  }
  obj->item_ignore_los = on;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004633a0
i32 Action_CanShootOffScreen(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **args, int argc,
                             int flags, f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  if (flags != 0) {
    obj->flags1580 |= 4;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "TRUE") == 0)
        obj->flags1580 |= 4;
      else if (NuStrICmp(args[i], "FALSE") == 0)
        obj->flags1580 &= ~4;
    }
  }
  return 1;
}

u16 GetSfxId(char *name);

// FUNCTION: LEGOBATMAN 0x00465a10
i32 Action_SetLoopingSfx(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  i32 sfx = -1;
  char *name = 0;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name=");
      if (s != 0)
        name = s + 5;
    }
  }
  GameObject_s *obj = packet->pd0->obj;
  if (obj != 0) {
    if (name != 0)
      sfx = GetSfxId(name);
    obj->looping_sfx = sfx;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004687f0
i32 Action_PlayOverlay(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                       AIPACKET_s *packet, char **args, int argc, int flags,
                       f32 time) {
  char *name = 0;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name");
      if (s != 0)
        name = s + NuStrLen("name") + 1;
    }
    if (name != 0) {
      i32 handle = music_man.GetTrackHandle(8, name);
      if (handle != -1) {
        music_man.SelectTrackByHandle(8, handle);
        music_man.PlayTrack(8);
      }
    }
  }
  return 1;
}

void RegisterTakeOverObject(GameObject_s *obj);

// FUNCTION: LEGOBATMAN 0x0046cce0
i32 Action_RegisterTakeOverObject(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time) {
  GameObject_s *obj = 0;
  if (flags == 0)
    return 1;
  if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
    obj = packet->pd0->obj;
  for (i32 i = 0; i < argc; i++) {
    char *s = NuStrIStr(args[i], "character=");
    if (s != 0)
      obj = GetNamedGameObjectInl(sys, s + 10);
  }
  if (obj != 0)
    RegisterTakeOverObject(obj);
  return 1;
}

void PlayerItems_DropCurrentItem(GameObject_s *obj, i32 can_pickup_again,
                                 nuvec_s *vel);

// FUNCTION: LEGOBATMAN 0x00453900
i32 Action_DropCurrentItem(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  nuvec_s vel;
  vel.x = vel.y = vel.z = 0.0f;
  i32 can_pickup_again = 0;
  if (flags != 0) {
    GameObject_s *obj = packet->pd0->obj;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "can_pickup_again") == 0)
        can_pickup_again = 1;
    }
    PlayerItems_DropCurrentItem(obj, can_pickup_again, &vel);
  }
  return 1;
}

extern "C" void SuperCarry_Start(GameObject_s *obj, GIZMOBLOWUP_s *blowup,
                                 i32 immediate);

// GLOBAL: LEGOBATMAN 0x00960550
extern i32 g_unk00960550;
f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
extern f32 ai_moveradius;
extern f32 g_unk009ca98c;
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
void AISysGetPathPos2(AISYS_s *sys, nuvec_s *pos, AIPATHINFO *info,
                      nuvec_s *out, struct AIPATHSET_s *path, i32 a);

// FUNCTION: LEGOBATMAN 0x0046b400
i32 Action_PickUpItem(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char **args, int argc, int flags,
                      f32 time) {
  f32 maxrange = 0.0f;
  f32 best = g_unk00851344;
  i32 release_blowup = 0;
  i32 instant = 0;
  i32 nearest = 0;
  GIZMOBLOWUP_s *cands[4];
  nuvec_s d;
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  if (flags != 0) {
    i32 ncand = 0;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "item=");
      if (s != 0) {
        if (ncand < 4) {
          GIZMO_s *gizmo = GizmoFindByName(g_unk00960894->gizmoSys2b0c,
                                           blowup_gizmotype_id, s + 5);
          if (gizmo != 0) {
            GIZMOBLOWUP_s *b = (GIZMOBLOWUP_s *)gizmo->object;
            if ((b->sa8 & 4) && !(b->flags & 1) && (b->flags & 0x4000) &&
                (b->flags & 0x800000) && !(b->flags & 0x20000000))
              cands[ncand++] = b;
          }
        }
      } else if ((s = NuStrIStr(args[i], "itemforce=")) != 0) {
        if (ncand < 4) {
          GIZMO_s *gizmo = GizmoFindByName(g_unk00960894->gizmoSys2b0c,
                                           blowup_gizmotype_id, s + 10);
          if (gizmo != 0) {
            GIZMOBLOWUP_s *b = (GIZMOBLOWUP_s *)gizmo->object;
            b->sa8 |= 4;
            if ((b->sa8 & 4) && !(b->flags & 1) && (b->flags & 0x4000) &&
                (b->flags & 0x800000) && !(b->flags & 0x20000000))
              cands[ncand++] = b;
          }
        }
      } else if (NuStrIStr(args[i], "nearest") != 0) {
        nearest = 1;
      } else if (NuStrICmp(args[i], "instant") == 0) {
        instant = 1;
      } else if (NuStrICmp(args[i], "release_blowup") == 0) {
        release_blowup = 1;
      } else if ((s = NuStrIStr(args[i], "maxrange=")) != 0) {
        maxrange = AIParamToFloatEx(packet, process, s + 9);
      } else {
        packet->movement_param = AIParamToFloatEx(packet, process, args[i]);
      }
    }
    GIZMOBLOWUP_s *blowup = 0;
    if (nearest != 0) {
      if (maxrange > 0.0f)
        best = maxrange * maxrange;
      for (i32 i = 0; i < WorldInfo_CurrentlyActive()->gizmo_blowup_count;
           i++) {
        GIZMOBLOWUP_s *b =
            (GIZMOBLOWUP_s *)((u8 *)g_unk00960894->gizmo_blowups + i * 0x12c);
        if ((b->flags & 0x800000) && b->type->b106 != -1) {
          f32 dist =
              NuVecXZDistSqr(&b->pos58, (nuvec_s *)((u8 *)obj + 0x80), &d);
          if (dist < best) {
            best = dist;
            blowup = (GIZMOBLOWUP_s *)((u8 *)g_unk00960894->gizmo_blowups +
                                       i * 0x12c);
          }
        }
      }
    } else {
      if (ncand != 0)
        blowup = cands[qrand() / (0xffff / ncand + 1)];
    }
    if (blowup != 0) {
      if (instant != 0) {
        SuperCarry_Start(obj, blowup, 1);
        return 1;
      }
      process->action_data_3 = blowup;
      process->action_pos = blowup->pos58;
      f32 h = GameShadow(0, &process->action_pos, g_unk009ca98c, -1);
      if (h != 2000000.0 && process->action_pos.y < h)
        process->action_pos.y = h;
      AISysGetPathPos2(sys, &process->action_pos, &process->path_info,
                       &process->action_pos, packet->path_set, 0xff);
      packet->movement_param += blowup->fb4;
    }
  }
  GIZMOBLOWUP_s *use = (GIZMOBLOWUP_s *)process->action_data_3;
  if (use != 0 && !(use->flags & 1) && (use->flags & 0x4000) &&
      (use->flags & 0x800000) && !(use->flags & 0x20000000)) {
    AIMoveInstruction(packet, &process->action_pos, 0.0f, &process->path_info,
                      1, 0.0f);
    f32 dist = NuVecXZDistSqr(&packet->pos14c, &process->action_pos, 0);
    f32 r = packet->movement_param + ai_moveradius;
    if (dist < r * r) {
      SuperCarry_Start(obj, use, 0);
      if (release_blowup != 0) {
        if (*(i8 *)((u8 *)obj + 0x9db) == g_unk00960550 &&
            *((u8 *)obj + 0x9d9) == 0 && *(void **)((u8 *)obj + 0x9bc) == use)
          *(u32 *)((u8 *)obj + 0x9e4) |= 0x8000000;
      }
    } else {
      return 0;
    }
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x00961394
extern i32 ledge_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x00ab0804
extern u32 g_unk00ab0804;
// GLOBAL: LEGOBATMAN 0x0095f73c
extern u32 g_unk0095f73c;
i32 Ledge_AttachPoint(void *a, void *b, f32 *pos, f32 *dir, f32 *c, i32 *out,
                      i32 *d, i32 *e, i32 f);
void Ledge_AttachTo(void *o, i32 hit, f32 *pos, i32 v);
i32 StartBigJump(struct GameObject_s *object, struct V3_5cfa30 *destination,
                 i32 mode, f32 height, f32 duration_scale, i32 animation,
                 i32 use_dest);
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
void GameObjectSetCanUse(GameObject_s *obj, void *user, u8 a, u8 b, f32 time);
f32 NuFdiv(f32 a, f32 b);

// FUNCTION: LEGOBATMAN 0x0046ad50
i32 Action_UseLedge(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                    AIPACKET_s *packet, char **args, int argc, int flags,
                    f32 time) {
  nuvec_s pos;
  i32 snapto = 0;
  AILOCATOR_s *locator = 0;
  u8 *ledge;
  i32 out;
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  if (flags != 0) {
    process->action_data_4 = 1.25f;
    ledge = 0;
    process->action_data_5 = 0.25f;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0) {
        if (*((u8 *)obj + 0x1420) == 6)
          GameObjectSetCanUse(obj, 0, 0, 0, 0.0f);
        return 1;
      }
      char *s = NuStrIStr(args[i], "name=");
      if (s != 0) {
        GIZMO_s *gizmo = GizmoFindByName(g_unk00960894->gizmoSys2b0c,
                                         ledge_gizmotype_id, s + 5);
        if (gizmo != 0 && gizmo->object != 0) {
          ledge = (u8 *)(process->action_data_3 = gizmo->object);
        }
      } else if ((s = NuStrIStr(args[i], "locator=")) != 0) {
        locator = AIPathFindLocator(sys, s + 8);
      } else if ((s = NuStrIStr(args[i], "jump_time=")) != 0) {
        process->action_data_4 = AIParamToFloat(process, s + 10);
      } else if ((s = NuStrIStr(args[i], "height_factor=")) != 0) {
        process->action_data_5 = AIParamToFloat(process, s + 14);
      } else if (NuStrICmp(args[i], "snapto") == 0) {
        snapto = 1;
      }
    }
    if (ledge != 0) {
      if (snapto != 0) {
        pos = *(nuvec_s *)(ledge + 8);
        i32 hit = Ledge_AttachPoint(obj, g_unk00960894, (f32 *)&pos, 0, 0, &out,
                                    0, 0, (i32)ledge);
        if (hit != 0)
          Ledge_AttachTo(obj, hit, (f32 *)&pos, out);
        GameObjectSetCanUse(obj, (void *)hit, 6, 0, 1.0f);
        return 1;
      }
      if (locator != 0) {
        process->path_info = *(AIPATHINFO *)((u8 *)locator + 0x20);
        process->action_pos = *(nuvec_s *)((u8 *)locator + 0x10);
      } else {
        process->action_pos = *(nuvec_s *)(ledge + 8);
        f32 h = GameShadow(0, &process->action_pos, g_unk009ca98c, -1);
        if (h != 2000000.0 && process->action_pos.y > h)
          process->action_pos.y = h;
        AISysGetPathPos2(sys, &process->action_pos, &process->path_info,
                         &process->action_pos, packet->path_set, 0xff);
      }
    }
  }
  u8 *use = (u8 *)process->action_data_3;
  if (use == 0)
    return 0;
  if ((*(u32 *)((u8 *)obj + 0x48c) & g_unk00ab0804) == 0) {
    if (FreePlay != 0) {
      process->action_timer -= time;
      if (process->action_timer < 0.0f) {
        process->action_timer = 0.5f;
        *(u32 *)((u8 *)obj->p112c + 8) |= g_unk0095f73c;
      }
    }
  } else if (process->action_data_1 != 0) {
    if (*((u8 *)obj + 0x9db) != 0x1f || *((u8 *)obj + 0x9d9) != 1) {
      pos = *(nuvec_s *)((u8 *)obj + 0x80);
      i32 hit = Ledge_AttachPoint(obj, g_unk00960894, (f32 *)&pos, 0, 0, &out,
                                  0, 0, (i32)use);
      if (hit != 0)
        Ledge_AttachTo(obj, hit, (f32 *)&pos, out);
      GameObjectSetCanUse(obj, (void *)hit, 6, 0, 1.0f);
      process->action_data_1 = 0;
    }
  } else if (*((u8 *)obj + 0x9db) == 0x5b &&
             *(u8 **)((u8 *)obj + 0x9bc) == use) {
    GameObjectSetCanUse(obj, use, 6, 0, 1.0f);
  } else {
    AIMoveInstruction(packet, &process->action_pos, 0.0f, &process->path_info,
                      1, 0.0f);
    f32 dist = NuVecXZDistSqr(&packet->pos14c, &process->action_pos, 0);
    if (dist < ai_moveradius) {
      pos = *(nuvec_s *)(use + 8);
      pos.y =
          pos.y - (*(f32 *)((u8 *)obj + 0x194) - *(f32 *)((u8 *)obj + 0x60));
      StartBigJump(obj, &pos, 0, process->action_data_5, 1.0f, 0, 0);
      if (*((u8 *)obj + 0x9db) == 0x1f) {
        process->action_data_1 = 1;
        *(u16 *)((u8 *)obj + 0x246) = obj->yaw58 = obj->facing_angle =
            *(u16 *)(use + 0x44) + 0x8000;
        f32 dd = NuVecDist(&process->action_pos, &pos, 0);
        if (process->action_data_4 > 0.0f) {
          f32 t = *(f32 *)(*(u8 **)(*(u8 **)((u8 *)obj + 0x54) + 0x24) + 0xb0) *
                  process->action_data_4;
          f32 sp = NuFdiv(dd, t);
          *(f32 *)((u8 *)obj + 0x998) = sp;
          if (sp < 0.5f)
            *(f32 *)((u8 *)obj + 0x998) = 0.5f;
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0046ba60
i32 Action_ReleaseLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  GameObject_s *obj = 0;
  if (flags != 0) {
    if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
      obj = packet->pd0->obj;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character=");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
    }
    if (obj != 0)
      *(void **)(obj->process290 + 0xa8) = 0;
  }
  return 1;
}

struct sGizFlockAntinode;
sGizFlockAntinode *GizFlock_FindAntinodeByName(const char *name);
void GizFlock_ActivateAntinode(sGizFlockAntinode *antinode, u32 active);

// FUNCTION: LEGOBATMAN 0x00472580
i32 Action_SetFlockAntinodeActive(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time) {
  if (argc != 0) {
    sGizFlockAntinode *antinode = 0;
    u32 active = 1;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name=");
      if (s != 0) {
        s += NuStrLen("name=");
        antinode = GizFlock_FindAntinodeByName(s);
      } else if (NuStrICmp(args[i], "FALSE") == 0)
        active = 0;
    }
    if (antinode != 0)
      GizFlock_ActivateAntinode(antinode, active);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004729b0
i32 Action_SetDontDrawNumFrames(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  i32 frames = 1;
  if (packet == 0 || packet->pd0 == 0)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  for (i32 i = 0; i < argc; i++) {
    char *s = NuStrIStr(args[i], "num_frames");
    if (s != 0) {
      s = s + NuStrLen("num_frames") + 1;
      frames = (i32)AIParamToFloatEx(packet, process, s);
    }
  }
  obj->dont_draw_frames = frames;
  return 1;
}

void Player_ResetContexts(GameObject_s *obj);

// FUNCTION: LEGOBATMAN 0x00463780
i32 Action_ResetContext(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time) {
  GameObject_s *obj = 0;
  if (flags != 0) {
    if (packet != 0 && packet->pd0 != 0)
      obj = packet->pd0->obj;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        char *s = NuStrIStr(args[i], "character=");
        if (s != 0)
          obj = GetNamedGameObjectInl(sys, s + 10);
      }
    }
    if (obj != 0) {
      Player_ClearContext(obj, 1);
      Player_ResetContexts(obj);
    }
  }
  return 1;
}

struct Unk_WorldInfo5220Entry;
Unk_WorldInfo5220Entry *GizmoPickup_FindByName(WORLDINFO_s *world, char *name);
void GizmoPickup_TurnOnPickup(Unk_WorldInfo5220Entry *pickup, i32 on);

// FUNCTION: LEGOBATMAN 0x00470070
i32 Action_TurnOnPickup(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time) {
  Unk_WorldInfo5220Entry *pickup = 0;
  i32 on = 1;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name=");
      if (s != 0) {
        s += NuStrLen("name=");
        pickup = GizmoPickup_FindByName(g_unk00960894, s);
      } else if (NuStrICmp(args[i], "OFF") == 0) {
        on = 0;
      }
    }
    if (pickup != 0)
      GizmoPickup_TurnOnPickup(pickup, on);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00470a10
i32 Action_SetCanBeMindControlled(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time) {
  i32 on = 1;
  if (flags != 0) {
    GameObject_s *obj = packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0
                            ? packet->pd0->obj
                            : 0;
    if (obj == 0)
      return 1;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp("True", args[i]) == 0)
        on = 1;
      else if (NuStrIStr(args[i], "false") != 0)
        on = 0;
    }
    obj->can_be_mind_controlled = on;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00454000
i32 Action_Respawnable(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                       AIPACKET_s *packet, char **args, int argc, int flags,
                       f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  if (flags != 0) {
    obj->respawnable = 1;
    obj->respawn_at_origin = 0;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "origin") == 0)
        obj->respawn_at_origin = 1;
      else if (NuStrICmp(args[i], "false") == 0)
        obj->respawnable = 0;
    }
  }
  return 1;
}

void GrabVictim(GameObject_s *obj, GameObject_s *victim);

// FUNCTION: LEGOBATMAN 0x00457d70
i32 Action_SnapToOrigin(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time) {
  GameObject_s *obj = NULL;
  i32 check_terrain = 1;
  AICREATURE_s *creature;
  if (flags == 0)
    return 1;
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)
    obj = packet->pd0->obj;
  for (i32 i = 0; i < argc; i++) {
    char *value = NuStrIStr(args[i], "character");
    if (value != NULL)
      obj = GetNamedGameObjectInl(sys, value + 10);
    else if (NuStrIStr(args[i], "dont_check_terrain") != NULL)
      check_terrain = 0;
  }
  if (obj == NULL || (obj->flags1f8 & 0x400) == 0 || obj->b3c8 == 0xff)
    return 1;
  creature = &(*(AICREATURE_s **)((u8 *)sys + 0x224))[obj->b3c8];
  obj->position = creature->pos;
  obj->u246 = creature->y_rot;
  obj->yaw58 = creature->y_rot;
  obj->facing_angle = creature->y_rot;
  obj->path_flags3f6 &= ~1;
  obj->v80 = obj->position;
  obj->v98 = obj->position;
  plr_lastpos = obj->v80;
  obj->v8c = obj->v80;
  ((Unk_AIPacketObj *)obj)->respawn_pos = obj->position;
  ((Unk_AIPacketObj *)obj)->last_safe_pos = obj->position;
  obj->saved_position = obj->position;
  obj->velocity = v000;
  InitSurfaceInfo(obj);
  if (check_terrain)
    SetObjOnSurface(obj, 0);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045a830
i32 Action_GrabVictim(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char **args, int argc, int flags,
                      f32 time) {
  GameObject_s *victim = 0;
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  if (flags != 0) {
    Unk_AIPacketObj *opponent = *(Unk_AIPacketObj **)(obj->process290 + 0xe4);
    if (opponent != 0)
      victim = opponent->obj;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "victim=");
      if (s != 0)
        victim = GetNamedGameObjectInl(sys, s + 7);
    }
    if (victim != 0)
      GrabVictim(obj, victim);
  }
  return 1;
}

void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration,
                      f32 speed);

// FUNCTION: LEGOBATMAN 0x00460de0
i32 Action_CameraShake(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                       AIPACKET_s *packet, char **args, int argc, int flags,
                       f32 time) {
  if (flags != 0) {
    f32 amount = 1.0f;
    f32 duration = 1.0f;
    f32 speed = 1.0f;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "mul=");
      if (s != 0)
        amount = AIParamToFloat(process, s + 4);
      else if ((s = NuStrIStr(args[i], "time=")) != 0)
        duration = AIParamToFloat(process, s + 5);
      else if ((s = NuStrIStr(args[i], "speed=")) != 0)
        speed = AIParamToFloat(process, s + 6);
    }
    // the parsed values are dead: the shake always uses 1, 1, 1
    GameCam_NewShake(g_unk0095f624, 1.0f, 1.0f, 1.0f);
  }
  return 1;
}

void GizObstacle_StopLooping(GIZOBSTACLE_s *obstacle, i32 on);

// FUNCTION: LEGOBATMAN 0x00462db0
i32 Action_StopObstacleLooping(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time) {
  GIZOBSTACLE_s *obstacle = 0;
  i32 on = 1;
  if (flags != 0 && argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name=");
      if (s != 0) {
        GIZMO_s *gizmo = GizmoFindByName(g_unk00960894->gizmoSys2b0c,
                                         obstacle_gizmotype_id, s + 5);
        if (gizmo != 0)
          obstacle = (GIZOBSTACLE_s *)gizmo->object;
      } else if (NuStrICmp(args[i], "FALSE") == 0) {
        on = 0;
      }
    }
    if (obstacle != 0)
      GizObstacle_StopLooping(obstacle, on);
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x00acb118
extern f32 ObstacleCamEnd;
// GLOBAL: LEGOBATMAN 0x00acb11c
extern f32 ObstacleCamBlendOutTime;
// GLOBAL: LEGOBATMAN 0x00acb690
extern f32 ObstacleCamTime;
extern i32 MiniCutCam;

struct CameraCutPickup_s {
  u8 pad0[8];
  nuvec_s position; // 0x8
};
struct CameraCutMtx_s {
  u8 pad0[0x30];
  nuvec_s translation; // 0x30
};
nuvec_s *NuCameraGetAxes2(void);
void FUN_006171a0(nuvec_s *camera, nuvec_s *target, i32 zero, f32 start,
                  f32 end, f32 blend_in, f32 blend_out, i32 follow, i32 zero2,
                  i32 borders);

// FUNCTION: LEGOBATMAN 0x00465d60
i32 Action_CameraCut(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                     AIPACKET_s *packet, char **params, i32 param_count,
                     i32 first_time, f32 elapsed) {
  nuvec_s target_position;
  nuvec_s camera_position;
  nuvec_s camera_delta;
  f32 range;
  i32 rotation_x;
  i32 rotation_y;
  i32 relative_rotation;
  i32 relative_yrot;
  char *target_locator;
  char *target_character;
  char *target_object;
  char *target_blowup;
  char *camera_locator;
  i32 follow_target;
  i32 borders;
  i32 use_current_camera;
  f32 start;
  f32 end;
  f32 blend_in;
  f32 blend_out;
  char *value;
  nuvec_s *target;
  AILOCATOR_s *locator;
  GameObject_s *object;
  nuhspecial_s special;
  CameraCutMtx_s *matrix;
  i32 index;

  start = 0.0f;
  end = 30.0f;
  blend_in = 0.0f;
  blend_out = 0.0f;
  target_position.x = 1000000000.0f;
  target_position.y = 1000000000.0f;
  target_position.z = 1000000000.0f;
  camera_position.x = 1000000000.0f;
  camera_position.y = 1000000000.0f;
  camera_position.z = 1000000000.0f;
  camera_delta.x = 0.0f;
  camera_delta.y = 0.0f;
  camera_delta.z = 0.0f;
  range = 1.0f;
  follow_target = 0;
  use_current_camera = 0;
  borders = 1;
  target_locator = NULL;
  target_character = NULL;
  target_object = NULL;
  target_blowup = NULL;
  camera_locator = NULL;
  rotation_y = 0;
  rotation_x = 0;
  object = NULL;
  relative_rotation = 0;
  relative_yrot = 0;
  if (first_time != 0) {
    for (index = 0; index < param_count; ++index) {
      if (NuStrICmp("Reset", params[index]) == 0) {
        FUN_006171a0(NULL, NULL, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
        return 1;
      } else if (NuStrICmp("use_current_campos", params[index]) == 0) {
        use_current_camera = 1;
      } else if ((value = NuStrIStr(params[index], "start_time=")) != NULL) {
        start = AIParamToFloat(process, value + 11);
      } else if (NuStrICmp("end_time=infinite", params[index]) == 0) {
        end = 1000000000.0f;
      } else if ((value = NuStrIStr(params[index], "end_time=")) != NULL) {
        end = AIParamToFloat(process, value + 9);
      } else if ((value = NuStrIStr(params[index], "blend_in_time=")) != NULL) {
        blend_in = AIParamToFloat(process, value + 14);
      } else if ((value = NuStrIStr(params[index], "blend_out_time=")) !=
                 NULL) {
        blend_out = AIParamToFloat(process, value + 15);
      } else if ((value = NuStrIStr(params[index], "tgt_locator=")) != NULL) {
        target_locator = value + 12;
      } else if ((value = NuStrIStr(params[index], "tgt_character=")) != NULL) {
        target_character = value + 14;
      } else if ((value = NuStrIStr(params[index], "tgt_obj=")) != NULL) {
        target_object = value + 8;
      } else if ((value = NuStrIStr(params[index], "tgt_blowup=")) != NULL) {
        target_blowup = value + 11;
      } else if ((value = NuStrIStr(params[index], "tgt_pickup=")) != NULL) {
        CameraCutPickup_s *pickup = (CameraCutPickup_s *)GizmoPickup_FindByName(
            (WORLDINFO_s *)g_unk00960894, value + 11);
        if (pickup != NULL) {
          target_position = pickup->position;
        }
      } else if ((value = NuStrIStr(params[index], "cam_locator=")) != NULL) {
        camera_locator = value + 12;
      } else if ((value = NuStrIStr(params[index], "range=")) != NULL) {
        range = AIParamToFloat(process, value + 6);
      } else if ((value = NuStrIStr(params[index], "roty=")) != NULL) {
        rotation_y = (i32)AIParamToFloat(process, value + 5) * (65536 / 360.0f);
      } else if ((value = NuStrIStr(params[index], "rotx=")) != NULL) {
        rotation_x =
            -(i32)AIParamToFloat(process, value + 5) * (65536 / 360.0f);
      } else if ((value = NuStrIStr(params[index], "relative_yrot=")) != NULL) {
        relative_rotation = 1;
        relative_yrot =
            (u16)(i64)((i16)(-(i32)AIParamToFloat(process, value + 14)) *
                       (65536 / 360.0f));
      } else if (NuStrICmp(params[index], "FollowTgt") == 0) {
        follow_target = 1;
      } else if ((value = NuStrIStr(params[index], "dcampos_x=")) != NULL) {
        camera_delta.x = AIParamToFloat(process, value + 10);
      } else if ((value = NuStrIStr(params[index], "dcampos_y=")) != NULL) {
        camera_delta.y = AIParamToFloat(process, value + 10);
      } else if ((value = NuStrIStr(params[index], "dcampos_z=")) != NULL) {
        camera_delta.z = AIParamToFloat(process, value + 10);
      } else if ((value = NuStrIStr(params[index], "campos_x=")) != NULL) {
        camera_position.x = AIParamToFloat(process, value + 9);
      } else if ((value = NuStrIStr(params[index], "campos_y=")) != NULL) {
        camera_position.y = AIParamToFloat(process, value + 9);
      } else if ((value = NuStrIStr(params[index], "campos_z=")) != NULL) {
        camera_position.z = AIParamToFloat(process, value + 9);
      } else if ((value = NuStrIStr(params[index], "tgtpos_x=")) != NULL) {
        target_position.x = AIParamToFloat(process, value + 9);
      } else if ((value = NuStrIStr(params[index], "tgtpos_y=")) != NULL) {
        target_position.y = AIParamToFloat(process, value + 9);
      } else if ((value = NuStrIStr(params[index], "tgtpos_z=")) != NULL) {
        target_position.z = AIParamToFloat(process, value + 9);
      } else if (NuStrICmp("no_borders", params[index]) == 0) {
        borders = 0;
      }
    }

    target = NULL;
    if (target_locator != NULL) {
      locator = AIPathFindLocator(sys, target_locator);
      if (locator == NULL) {
        return 1;
      }
      target = (nuvec_s *)((u8 *)locator + 0x10);
    } else if (target_character != NULL) {
      if (packet != NULL && packet->pd0 != NULL &&
          NuStrICmp(target_character, "myself") == 0) {
        object = packet->pd0->obj;
      } else if (GetNamedAPIObjectFn != NULL) {
        Unk_AIPacketObj *named = GetNamedAPIObjectFn(sys, target_character);
        if (named != NULL) {
          object = named->obj;
        }
      }
      if (object == NULL) {
        return 1;
      }
      target = &object->v80;
    } else if (target_object != NULL) {
      if (NuSpecialFind(*(nugscn_s **)((u8 *)g_unk00960894 + 0x140), &special,
                        target_object, 1) == 0) {
        return 1;
      }
      target = NuSpecialGetDrawPos(&special);
    } else if (target_blowup != NULL) {
      GIZMO_s *gizmo =
          GizmoFindByName(*(GIZMOSYS_s **)((u8 *)g_unk00960894 + 0x2b0c),
                          blowup_gizmotype_id, target_blowup);
      if (gizmo == NULL) {
        return 1;
      }
      target = (nuvec_s *)((u8 *)gizmo->object + 0x58);
    } else {
      if (target_position.x == 1000000000.0f ||
          target_position.y == 1000000000.0f ||
          target_position.z == 1000000000.0f) {
        return 1;
      }
      target = &target_position;
    }
    if (target != NULL) {

      if (use_current_camera != 0) {
        matrix = (CameraCutMtx_s *)NuCameraGetAxes2();
        if (matrix != NULL) {
          camera_position = matrix->translation;
          NuVecAdd(&camera_position, &camera_position, &camera_delta);
          goto camera_ready;
        }
      } else {
        if (camera_position.x != 1000000000.0f &&
            camera_position.y != 1000000000.0f &&
            camera_position.z != 1000000000.0f) {
          goto camera_ready;
        }
        if (camera_locator != NULL) {
          locator = AIPathFindLocator(sys, camera_locator);
          if (locator != NULL) {
            camera_position = *(nuvec_s *)((u8 *)locator + 0x10);
            goto camera_ready;
          }
        }
      }
      if (object != NULL && relative_rotation != 0) {
        rotation_y = (u16)object->facing_angle + (i16)relative_yrot;
      }
      camera_position.x = 0.0f;
      camera_position.y = 0.0f;
      camera_position.z = range;
      NuVecRotateX(&camera_position, &camera_position, rotation_x);
      NuVecRotateY(&camera_position, &camera_position, rotation_y);
      NuVecAdd(&camera_position, &camera_position, target);
    camera_ready:
      FUN_006171a0(&camera_position, target, 0, start, end, blend_in, blend_out,
                   follow_target, 0, borders);
    }
  }
  return 1;
}

void PointAlongSpline(struct nugspline_s *spline, f32 along, nuvec_s *position,
                      u16 *angle, u16 *pitch, i32 looping);
struct nugspline_s *NuSplineFind(nugscn_s *scene, char *name);
void GameCameraMakeMiniCut3(i32 flags, f32 distance, i32 pitch, i32 yaw,
                            i32 roll, nuvec_s *focus, i32 target_guid,
                            nuvec_s *position, f32 start_time,
                            f32 blend_in_time, f32 end_time, f32 blend_out_time,
                            f32 blend_time, f32 hold_time, f32 max_time,
                            i32 borders, i32 spline, i8 mode, i8 easing);

// The game measures "spline_dist_offset=" with the length of
// "attach_to_spline=", so its value starts two characters early.
// FUNCTION: LEGOBATMAN 0x00466830
i32 Action_DynamicCameraCut(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **params, i32 param_count,
                            i32 first_time, f32 elapsed) {
  nuvec_s target_position;
  nuvec_s camera_position;
  nuvec_s camera_offset;
  i32 flags;
  f32 range;
  i32 rotation_x;
  i32 rotation_y;
  i32 rotation_z;
  f32 start_time;
  f32 blend_in_time;
  f32 end_time;
  f32 blend_out_time;
  f32 blend_time;
  f32 hold_time;
  f32 max_time;
  i32 borders;
  i32 use_current_position;
  i8 mode;
  i8 interpolation;
  struct nugspline_s *spline;
  char *target_locator;
  char *target_character;
  char *target_object;
  char *target_blowup;
  char *camera_locator;
  char *value;
  nuvec_s *target;
  AILOCATOR_s *locator;
  GameObject_s *object;
  nuhspecial_s special;
  i32 have_camera_position;
  CameraCutMtx_s *matrix;
  i32 index;

  start_time = 0.0f;
  end_time = 1000000000.0f;
  have_camera_position = 0;
  use_current_position = 0;
  borders = 1;
  blend_time = 0.0f;
  hold_time = 0.0f;
  max_time = 30.0f;
  blend_in_time = 0.0f;
  blend_out_time = 0.0f;
  target = NULL;
  target_locator = NULL;
  target_position.x = 1000000000.0f;
  target_character = NULL;
  target_position.y = 1000000000.0f;
  target_object = NULL;
  target_blowup = NULL;
  target_position.z = 1000000000.0f;
  camera_locator = NULL;
  camera_position.x = 1000000000.0f;
  mode = -1;
  camera_position.y = 1000000000.0f;
  interpolation = -1;
  camera_position.z = 1000000000.0f;
  rotation_y = 0;
  rotation_x = 0;
  rotation_z = 0;
  camera_offset.x = 0.0f;
  spline = NULL;
  flags = 0;
  camera_offset.y = 0.0f;
  camera_offset.z = 0.0f;
  range = 1.0f;
  if (first_time != 0) {
    for (index = 0; index < param_count; ++index) {
      if (NuStrICmp("use_current_campos", params[index]) == 0) {
        use_current_position = 1;
        flags |= 0x100;
      } else if ((value = NuStrIStr(params[index], "attach_to_spline=")) !=
                 NULL) {
        flags |= 0x2000;
        value += NuStrLen("attach_to_spline=");
        spline = NuSplineFind(g_unk00960894->scn140, value);
      } else if ((value = NuStrIStr(params[index], "spline_dist_offset=")) !=
                 NULL) {
        flags |= 0x4000;
        value += NuStrLen("attach_to_spline=");
        range = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "start_time=")) != NULL) {
        flags |= 0x200;
        value += NuStrLen("start_time=");
        start_time = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "blend_time=")) != NULL) {
        flags |= 0x800;
        value += NuStrLen("blend_time=");
        blend_time = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "blend_in_time=")) != NULL) {
        value += NuStrLen("blend_in_time=");
        blend_in_time = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "blend_out_time=")) !=
                 NULL) {
        value += NuStrLen("blend_out_time=");
        blend_out_time = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "end_time=")) != NULL) {
        flags |= 0x400;
        value += NuStrLen("end_time=");
        end_time = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "max_time=")) != NULL) {
        value += NuStrLen("max_time=");
        max_time = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "hold_time=")) != NULL) {
        flags |= 0x1000;
        value += NuStrLen("hold_time=");
        hold_time = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "tgt_locator=")) != NULL) {
        target_locator = value + 12;
      } else if ((value = NuStrIStr(params[index], "tgt_character=")) != NULL) {
        target_character = value + 14;
      } else if ((value = NuStrIStr(params[index], "tgt_obj=")) != NULL) {
        target_object = value + 8;
      } else if ((value = NuStrIStr(params[index], "tgt_blowup=")) != NULL) {
        target_blowup = value + 11;
      } else if ((value = NuStrIStr(params[index], "cam_locator=")) != NULL) {
        camera_locator = value + 12;
      } else if ((value = NuStrIStr(params[index], "range=")) != NULL) {
        flags |= 0x1;
        value += NuStrLen("range=");
        range = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "cont_roty=")) != NULL) {
        flags |= 0x20;
        value += NuStrLen("cont_roty=");
        rotation_y =
            (i32)((i32)AIParamToFloat(process, value) * (65536 / 360.0f));
      } else if ((value = NuStrIStr(params[index], "roty=")) != NULL) {
        flags |= 0x4;
        value += NuStrLen("roty=");
        rotation_y =
            (i32)((i32)AIParamToFloat(process, value) * (65536 / 360.0f));
      } else if ((value = NuStrIStr(params[index], "cont_rotx=")) != NULL) {
        flags |= 0x10;
        value += NuStrLen("cont_rotx=");
        rotation_x =
            (i32)((i32)AIParamToFloat(process, value) * (65536 / 360.0f));
      } else if ((value = NuStrIStr(params[index], "rotx=")) != NULL) {
        flags |= 0x2;
        value += NuStrLen("rotx=");
        rotation_x =
            (i32)(-(i32)AIParamToFloat(process, value) * (65536 / 360.0f));
      } else if ((value = NuStrIStr(params[index], "cont_rotz=")) != NULL) {
        flags |= 0x40;
        value += NuStrLen("cont_rotz=");
        rotation_z =
            (i32)((i32)AIParamToFloat(process, value) * (65536 / 360.0f));
      } else if ((value = NuStrIStr(params[index], "rotz=")) != NULL) {
        flags |= 0x8;
        value += NuStrLen("rotz=");
        rotation_z =
            (i32)(-(i32)AIParamToFloat(process, value) * (65536 / 360.0f));
      } else if ((value = NuStrIStr(params[index], "campos_x=")) != NULL) {
        value += NuStrLen("campos_x=");
        camera_position.x = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "campos_y=")) != NULL) {
        value += NuStrLen("campos_y=");
        camera_position.y = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "campos_z=")) != NULL) {
        value += NuStrLen("campos_z=");
        camera_position.z = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "tgtpos_x=")) != NULL) {
        value += NuStrLen("tgtpos_x=");
        target_position.x = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "tgtpos_y=")) != NULL) {
        value += NuStrLen("tgtpos_y=");
        target_position.y = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "tgtpos_z=")) != NULL) {
        value += NuStrLen("tgtpos_z=");
        target_position.z = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "dcampos_x=")) != NULL) {
        value += NuStrLen("dcampos_x=");
        camera_offset.x = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "dcampos_y=")) != NULL) {
        value += NuStrLen("dcampos_y=");
        camera_offset.y = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "dcampos_z=")) != NULL) {
        value += NuStrLen("dcampos_z=");
        camera_offset.z = AIParamToFloat(process, value);
      } else if (NuStrICmp("no_borders", params[index]) == 0) {
        borders = 0;
      } else if (NuStrICmp("mode=follow", params[index]) == 0) {
        mode = 0;
      } else if (NuStrICmp("mode=static", params[index]) == 0) {
        mode = 1;
      } else if (NuStrICmp("linear", params[index]) == 0) {
        interpolation = 0;
      } else if (NuStrICmp("slowfastslow", params[index]) == 0) {
        interpolation = 2;
      } else if (NuStrICmp("slowfast", params[index]) == 0) {
        interpolation = 1;
      } else if (NuStrICmp("fastslowfast", params[index]) == 0) {
        interpolation = 4;
      } else if (NuStrICmp("fastslow", params[index]) == 0) {
        interpolation = 3;
      }
    }
    if (target_locator != NULL) {
      locator = AIPathFindLocator(sys, target_locator);
      if (locator != NULL) {
        target = (nuvec_s *)((u8 *)locator + 0x10);
      }
    } else if (target_character != NULL) {
      if (packet != NULL && packet->pd0 != NULL &&
          NuStrICmp(target_character, "myself") == 0) {
        object = packet->pd0->obj;
      } else {
        object = GetNamedGameObjectInl(sys, target_character);
      }
      if (object != NULL) {
        target = &object->v80;
      }
    } else if (target_object != NULL) {
      if (NuSpecialFind(g_unk00960894->scn140, &special, target_object, 1) !=
          0) {
        target = NuSpecialGetDrawPos(&special);
      }
    } else if (target_blowup != NULL) {
      GIZMO_s *gizmo = GizmoFindByName(g_unk00960894->gizmoSys2b0c,
                                       blowup_gizmotype_id, target_blowup);
      if (gizmo != NULL) {
        target = (nuvec_s *)((u8 *)gizmo->object + 0x58);
      }
    } else if (target_position.x != 1000000000.0f &&
               target_position.y != 1000000000.0f &&
               target_position.z != 1000000000.0f) {
      target = &target_position;
    }
    if (target != NULL) {
      flags |= 0x80;
    }

    if (use_current_position != 0) {
      matrix = (CameraCutMtx_s *)NuCameraGetAxes2();
      if (matrix != NULL) {
        camera_position = matrix->translation;
        have_camera_position = 1;
      }
    } else if (camera_position.x != 1000000000.0f &&
               camera_position.y != 1000000000.0f &&
               camera_position.z != 1000000000.0f) {
      have_camera_position = 1;
    } else if (camera_locator != NULL) {
      locator = AIPathFindLocator(sys, camera_locator);
      if (locator != NULL) {
        camera_position = *(nuvec_s *)((u8 *)locator + 0x10);
        have_camera_position = 1;
      }
    }
    if (spline != NULL) {
      PointAlongSpline(spline, 0.0f, &camera_position, NULL, NULL, 0);
      if (mode == -1) {
        mode = 2;
      }
    } else if (have_camera_position != 0) {
      flags |= 0x100;
      NuVecAdd(&camera_position, &camera_position, &camera_offset);
      if (mode == -1) {
        mode = 1;
      }
    } else {
      if (target != NULL) {
        camera_position.x = 0.0f;
        camera_position.y = 0.0f;
        camera_position.z = range;
        NuVecRotateX(&camera_position, &camera_position, rotation_x);
        NuVecRotateY(&camera_position, &camera_position, rotation_y);
        NuVecAdd(&camera_position, &camera_position, target);
      }
      if (mode == -1) {
        mode = 0;
      }
    }
    GameCameraMakeMiniCut3(flags, range, rotation_x, rotation_y, rotation_z,
                           target, 0, &camera_position, start_time,
                           blend_in_time, end_time, blend_out_time, blend_time,
                           hold_time, max_time, borders, (i32)spline, mode,
                           interpolation);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004677c0
i32 Action_EndCameraCut(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time) {
  if (flags != 0 && MiniCutCam != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "end_time=");
      if (s != 0) {
        ObstacleCamEnd = AIParamToFloat(process, s + 9);
        ObstacleCamEnd += ObstacleCamTime;
      } else {
        s = NuStrIStr(args[i], "blend_out_time=");
        if (s != 0)
          ObstacleCamBlendOutTime = AIParamToFloat(process, s + 15);
      }
    }
  }
  return 1;
}

struct MINICAM_ADDSUBTITLE_s {
  i16 id;        // 0x00
  u8 r;          // 0x02
  u8 g;          // 0x03
  u8 b;          // 0x04
  u8 a;          // 0x05
  u8 align;      // 0x06, 0 centre, 1 top, 2 left, 4 bottom, 8 right
  u8 flags;      // 0x07, 1/2: start/end times are relative
  f32 start;     // 0x08
  f32 end;       // 0x0c
  f32 x;         // 0x10
  f32 y;         // 0x14
  f32 scale_x;   // 0x18
  f32 scale_y;   // 0x1c
  f32 fit_width; // 0x20
  f32 fade_time; // 0x24
};
void Minicam_AddSubtitle(const MINICAM_ADDSUBTITLE_s *add);
// GLOBAL: LEGOBATMAN 0x00963860
extern const MINICAM_ADDSUBTITLE_s g_unk00963860;

// FUNCTION: LEGOBATMAN 0x004678a0
i32 Action_DynamicCameraCut_AddSubtitle(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char **args,
                                        int argc, int flags, f32 time) {
  if (flags != 0) {
    MINICAM_ADDSUBTITLE_s sub = g_unk00963860;
    for (i32 i = 0; i < argc; i++) {
      char *s;
      if ((s = NuStrIStr(args[i], "text_id=")) != 0) {
        s += NuStrLen("text_id=");
        sub.id = (i16)AIParamToFloat(process, s);
      } else if ((s = NuStrIStr(args[i], "r=")) != 0) {
        s += NuStrLen("r=");
        sub.r = (u8)AIParamToFloat(process, s);
      } else if ((s = NuStrIStr(args[i], "g=")) != 0) {
        s += NuStrLen("g=");
        sub.g = (u8)AIParamToFloat(process, s);
      } else if ((s = NuStrIStr(args[i], "b=")) != 0) {
        s += NuStrLen("b=");
        sub.b = (u8)AIParamToFloat(process, s);
      } else if ((s = NuStrIStr(args[i], "a=")) != 0) {
        s += NuStrLen("a=");
        sub.a = (u8)AIParamToFloat(process, s);
      } else if (NuStrICmp(args[i], "align=CENTRE") == 0) {
        sub.align = 0;
      } else if (NuStrICmp(args[i], "align=TOP") == 0) {
        sub.align = 1;
      } else if (NuStrICmp(args[i], "align=LEFT") == 0) {
        sub.align = 2;
      } else if (NuStrICmp(args[i], "align=BOTTOM") == 0) {
        sub.align = 4;
      } else if (NuStrICmp(args[i], "align=RIGHT") == 0) {
        sub.align = 8;
      } else if ((s = NuStrIStr(args[i], "relative_start_time=")) != 0) {
        s += NuStrLen("relative_start_time=");
        sub.start = AIParamToFloat(process, s);
        sub.flags |= 1;
      } else if ((s = NuStrIStr(args[i], "start_time=")) != 0) {
        s += NuStrLen("start_time=");
        sub.start = AIParamToFloat(process, s);
      } else if ((s = NuStrIStr(args[i], "relative_end_time=")) != 0) {
        s += NuStrLen("relative_end_time=");
        sub.end = AIParamToFloat(process, s);
        sub.flags |= 2;
      } else if ((s = NuStrIStr(args[i], "end_time=")) != 0) {
        s += NuStrLen("end_time=");
        sub.end = AIParamToFloat(process, s);
      } else if ((s = NuStrIStr(args[i], "scale_x=")) != 0) {
        s += NuStrLen("scale_x=");
        sub.scale_x = AIParamToFloat(process, s);
      } else if ((s = NuStrIStr(args[i], "scale_y=")) != 0) {
        s += NuStrLen("scale_y=");
        sub.scale_y = AIParamToFloat(process, s);
      } else if ((s = NuStrIStr(args[i], "scale=")) != 0) {
        s += NuStrLen("scale=");
        sub.scale_y = sub.scale_x = AIParamToFloat(process, s);
      } else if ((s = NuStrIStr(args[i], "x=")) != 0) {
        s += NuStrLen("x=");
        sub.x = AIParamToFloat(process, s);
      } else if ((s = NuStrIStr(args[i], "y=")) != 0) {
        s += NuStrLen("y=");
        sub.y = AIParamToFloat(process, s);
      } else if ((s = NuStrIStr(args[i], "fit_width=")) != 0) {
        s += NuStrLen("fit_width=");
        sub.fit_width = AIParamToFloat(process, s);
      } else if ((s = NuStrIStr(args[i], "fade_time=")) != 0) {
        s += NuStrLen("fade_time=");
        sub.fade_time = AIParamToFloat(process, s);
      }
    }
    Minicam_AddSubtitle(&sub);
  }
  return 1;
}

struct GIZMOBLOWUP_s;
GIZMOBLOWUP_s *GizmoBlowUp_FindByName(WORLDINFO_s *world, char *name);
void SuperCarry_BlowUp(GIZMOBLOWUP_s *blowup, i32 flags);

// FUNCTION: LEGOBATMAN 0x00471ca0
i32 Action_BlowupSuperCarryItem(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  GIZMOBLOWUP_s *blowup = 0;
  i32 blowup_flags = 0;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "blowup_name=");
      if (s != 0) {
        s += NuStrLen("blowup_name=");
        blowup = GizmoBlowUp_FindByName(g_unk00960894, s);
      } else if (NuStrIStr(args[i], "debris") != 0) {
        blowup_flags |= 1;
      } else if (NuStrIStr(args[i], "parts") != 0) {
        blowup_flags |= 2;
      }
    }
    if (blowup != 0)
      SuperCarry_BlowUp(blowup, blowup_flags);
  }
  return 1;
}

void Unk_00664c20(char *o, i32 a, i32 *p);
extern i16 g_unk00961b0c;

// FUNCTION: LEGOBATMAN 0x00471d90
i32 Unk00471d90(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                char **args, int argc, int flags, f32 time) {
  nuvec_s pos = v000;
  i32 have_pos = 0;
  GIZMOBLOWUP_s *blowup = 0;
  f32 best;
  nuvec_s d;
  i32 i = 0;
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  if (flags != 0) {
    GameObject_s *obj = packet->pd0->obj;
    if (argc != 0 && argc > 0) {
      do {
        char *s = NuStrIStr(args[i], "blowup_name=");
        if (s != 0) {
          s += NuStrLen("blowup_name=");
          blowup = GizmoBlowUp_FindByName(g_unk00960894, s);
        } else {
          if (NuStrIStr(args[i], "debris") == 0 &&
              NuStrIStr(args[i], "parts") == 0) {
            if ((s = NuStrIStr(args[i], "locator=")) != 0) {
              AILOCATOR_s *loc = AIPathFindLocator(sys, s);
              if (loc != 0) {
                pos = *(nuvec_s *)((u8 *)loc + 0x10);
                have_pos = 1;
              }
            } else if (NuStrIStr(args[i], "nearest_player") != 0) {
              GameObject_s *nearest = 0;
              best = g_unk00851344;
              GameObject_s **pp = &Player[0];
              do {
                GameObject_s *player = *pp;
                if (player != 0 && (player->flags1fc & 1) &&
                    (player->flags1fc & 0x1000) &&
                    (player->flags1fc & 0x80) != 0 &&
                    (player->b257 == 0 || player->f1544 > 0.0f) &&
                    !player->not_with_party) {
                  f32 dist;
                  dist = NuVecDist(&obj->v80, &player->v80, &d);
                  if (dist < best) {
                    nearest = *pp;
                    best = dist;
                  }
                }
                pp++;
              } while ((i32)pp < (i32)&Player[8]);
              if (nearest != 0) {
                pos = nearest->v80;
                have_pos = 1;
              }
            } else if ((s = NuStrIStr(args[i], "opponent=")) != 0) {
              GameObject_s *opp = GetNamedGameObject(sys, s + 9);
              if (opp != 0) {
                pos = opp->v80;
                have_pos = 1;
              }
            }
          }
        }
        i++;
      } while (i < argc);
    }
    if (obj == 0 || blowup == 0)
      return 1;
    f32 dist = NuVecDistSqr((nuvec_s *)((u8 *)blowup + 0x40), &obj->v80, &d);
    f64 reach = obj->radius + 0.35f;
    f32 r2 = reach * reach;
    if (!(dist < r2))
      return 1;
    process->action_timer =
        AnimDuration(obj->type15b0, g_unk00961b0c, 0.0f, 0.0f, 1);
    if (have_pos)
      Unk_00664c20((char *)obj, (i32)blowup, (i32 *)&pos);
    else
      Unk_00664c20((char *)obj, (i32)blowup, 0);
  }
  if (process->action_timer > 0.0f) {
    f32 t = process->action_timer - time;
    process->action_timer = t;
    if (t <= 0.0f) {
      process->action_timer = 0.0f;
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00470640
i32 Action_RestockTorpedos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time) {
  GameObject_s *obj = 0;
  i32 count = 0;
  if (packet && packet->pd0 && packet->pd0->obj)
    obj = packet->pd0->obj;
  if (flags) {
    count = (i32)AIParamToFloat(process, args[0]);
    if (count < 0)
      count = 0;
    else if (count > getMaxTorpedos(0))
      count = getMaxTorpedos(0);
  }
  if (obj && obj->torpedo && count) {
    if (obj->torpedo->count == 0) {
      obj->torpedo->field_84 = 0;
      obj->torpedo->field_04 = 0;
      obj->torpedo->field_03 = 0;
    }
    if (count > obj->torpedo->count)
      obj->torpedo->count = count;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00455990
i32 Action_SetAIOverrideControl(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  Unk_AIPacketObj *object = NULL;
  i32 enabled = 1;
  if (flags != 0) {
    if (packet != NULL && packet->pd0 != NULL)
      object = packet->pd0;
    for (i32 i = 0; i < argc; i++) {
      char *value = NuStrIStr(args[i], "character");
      if (value != NULL) {
        if (GetNamedAPIObjectFn != NULL)
          object = GetNamedAPIObjectFn(sys, value + 10);
      } else if (NuStrICmp("FALSE", args[i]) == 0) {
        enabled = 0;
      }
    }
    process->action_data_3 = object;
  }
  object = (Unk_AIPacketObj *)process->action_data_3;
  if (object != NULL) {
    if (enabled) {
      GameObject_s *obj = object->obj;
      if (obj != NULL) {
        obj->f1544 = 0.0f;
        obj->f153c = 0.0f;
        if (obj->b257) {
          obj->b257 = 0;
          obj->current_hp = obj->hitpoints;
          obj->shield_hitpoints = obj->p54->p24->shield_hitpoints;
          obj->shield_state = 4;
        }
        if (obj->p1158 != NULL) {
          obj->p1158->f1544 = 0.0f;
          obj->p1158->f153c = 0.0f;
          if (obj->p1158->b257) {
            obj->p1158->b257 = 0;
            obj->p1158->current_hp = obj->p1158->hitpoints;
            obj->p1158->shield_hitpoints =
                obj->p1158->p54->p24->shield_hitpoints;
            obj->p1158->shield_state = 4;
          }
        }
      }
    }
    ((GameObject_s *)object)->ai_override_control = enabled;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00455b90
i32 Action_SetLastSafePathPos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  u8 *locator = NULL;
  Unk_AIPacketObj *object = NULL;
  if (flags != 0) {
    if (packet != NULL && packet->pd0 != NULL)
      object = packet->pd0;
    for (i32 i = 0; i < argc; i++) {
      char *value = NuStrIStr(args[i], "character");
      if (value != NULL) {
        if (GetNamedAPIObjectFn != NULL)
          object = GetNamedAPIObjectFn(sys, value + 10);
      } else if (NuStrICmp("FALSE", args[i]) != 0) {
        if ((value = NuStrIStr(args[i], "locator=")) != NULL) {
          locator = (u8 *)AIPathFindLocator(sys, value + 8);
          if (locator == NULL)
            return 0;
        } else if ((value = NuStrIStr(args[i], "player=")) != NULL) {
          i32 n = (i32)AIParamToFloat(process, value + 7) - 1;
          if ((u32)n > 1 || Player[n] == NULL)
            return 0;
          object = (Unk_AIPacketObj *)Player[n];
        }
      }
    }
    if (locator != NULL) {
      object->respawn_pos = *(nuvec_s *)(locator + 0x10);
      object->last_safe_pos = *(nuvec_s *)(locator + 0x10);
    } else if (object != NULL) {
      object->respawn_pos = object->pos5c;
      object->last_safe_pos = object->pos5c;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00455f70
i32 Action_DontSetStoppedFlag(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  GameObject_s *obj = 0;
  i32 on = 1;
  if (flags != 0) {
    if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
      obj = packet->pd0->obj;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
      else if (NuStrICmp("FALSE", args[0]) == 0)
        on = 0;
    }
    if (obj != 0)
      obj->dont_set_stopped = on;
  }
  return 1;
}

struct GRAPPLE_s {
  u8 pad0[0x10];
  nuvec_s pos; // 0x10
  u8 pad1c[0x1d - 0x1c];
  u8 b1d; // 0x1d
  u8 pad1e[0x54 - 0x1e];
  void *p54; // 0x54
};

struct GRAPPLE_s *DynamicGrapple_FindNearest(i32 unused, nuvec_s *pos);
struct GRAPPLE_s *DynamicGrapple_FindByName(char *name);

// FUNCTION: LEGOBATMAN 0x00470c20
i32 Action_AttachToDynamicGrapple(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time) {
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL ||
      sys == NULL || *(i32 *)((u8 *)sys + 0x1698) == 0)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (AIActionParseSpeedFn != NULL &&
          AIActionParseSpeedFn(args[i], &packet->goal_speed_mode) != 0)
        continue;
      if (NuStrICmp(args[i], "ignore_radius") == 0) {
        process->action_data_1 |= 2;
      } else if (NuStrICmp(args[i], "nearest") != 0) {
        char *s = NuStrIStr(args[i], "grapple");
        if (s != NULL)
          process->action_data_3 = DynamicGrapple_FindByName(s + 8);
        else if (NuStrICmp(args[i], "up") == 0)
          process->action_data_6 = 1;
        else if (NuStrICmp(args[i], "down") == 0)
          process->action_data_6 = 2;
      }
    }
  }
  GRAPPLE_s *grapple = DynamicGrapple_FindNearest((i32)world, &obj->v80);
  process->action_data_3 = grapple;
  if (grapple != NULL && grapple->p54 != NULL && grapple->b1d == 0 &&
      ((obj->b9db != 0x46 && obj->b9db != 0x6b && obj->b9db != 0x6c) ||
       process->action_data_6 != 0)) {
    FollowAPIObject(packet->pd0, grapple->p54, process->action_data_1, 0.1f);
    if (NuVecXZDistSqr((nuvec_s *)((u8 *)packet->pd0 + 0x80), &grapple->pos,
                       NULL) < 1.0f) {
      GameObjectSetCanUse(obj, grapple, 1, 0, 1.0f);
      obj->p112c->buttons8 |= g_unk0095f730;
      *(u32 *)((u8 *)obj->p112c + 4) |= g_unk0095f730;
    }
    if (process->action_data_6 != 0)
      *((u8 *)obj + 0x15be) = (u8)process->action_data_6;
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00470ee0
i32 Action_SetDeflectBolts(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time) {
  GameObject_s *obj = 0;
  i32 on = 1;
  if (flags != 0) {
    if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
      obj = packet->pd0->obj;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
      else if (NuStrICmp("FALSE", args[0]) == 0)
        on = 0;
    }
    if (obj != 0)
      obj->deflect_bolts = on;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004645b0
i32 Action_CanAttack(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                     AIPACKET_s *packet, char **args, int argc, int flags,
                     f32 time) {
  GameObject_s *obj = 0;
  i32 on = 1;
  if (flags != 0) {
    if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
      obj = packet->pd0->obj;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character=");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
      else if (NuStrICmp(args[i], "FALSE") == 0)
        on = 0;
    }
    if (obj != 0)
      obj->can_attack = on;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045db90
i32 Action_SetMaxYRotSeek(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  f32 seek = 0.0f;
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  if (flags != 0) {
    seek = 1000000000.0f;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "clear") != 0)
          seek = AIParamToFloat(process, args[i]);
      }
      if (seek < 0.0f)
        seek = 0.0f;
    }
  }
  obj->max_y_rot_seek = seek;
  return 1;
}

// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730; // special button bit

void GameObjectSetCanUse(GameObject_s *obj, void *user, u8 a, u8 b, f32 time);

// FUNCTION: LEGOBATMAN 0x0045ad50
i32 Action_PressSpecialButton(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  if (obj == 0)
    return 1;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "hold_button") == 0)
        process->hold_special_button = 1;
    }
  }
  GameObjectSetCanUse(obj, 0, 9, 2, 0.0f);
  *(u32 *)((u8 *)obj->p112c + 8) |= g_unk0095f730;
  if (process->hold_special_button != 0) {
    *(u32 *)((u8 *)obj->p112c + 4) |= g_unk0095f730;
    return 0;
  }
  return 1;
}

struct AIGROUP_s {
  u8 pad0[7];
  u8 member_count; // 0x07
  u8 count_across; // 0x08
};

// FUNCTION: LEGOBATMAN 0x0045bfe0
i32 Action_SetFormationCommander(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0 ||
      packet->group == 0)
    return 1;
  AIGROUP_s *group = packet->group;
  if (packet->group_member_index != group->member_count - 1)
    return 1;
  if (group->count_across != 1 &&
      group->member_count % group->count_across != 1)
    return 1;
  packet->movement_event_flags |= 0x1000000;
  return 1;
}

i32 NuSpecialExistsFn(nuhspecial_s *special);
void NuSpecialSetVisibility(nuhspecial_s *special, i32 visible);

// FUNCTION: LEGOBATMAN 0x004605f0
i32 Action_SetVisibility(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  i32 visible = 1;
  if (flags != 0) {
    nuhspecial_s special;
    memset(&special, 0, sizeof(special));
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name");
      if (s != 0)
        NuSpecialFind(g_unk00960894->scn140, &special, s + 5, 1);
      else if (NuStrIStr(args[i], "FALSE") != 0)
        visible = 0;
    }
    if (NuSpecialExistsFn(&special) != 0)
      NuSpecialSetVisibility(&special, visible);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00463b60
i32 Action_ProcessScriptWhenDeactivated(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char **args,
                                        int argc, int flags, f32 time) {
  GameObject_s *obj = 0;
  i32 on = 1;
  if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
    obj = packet->pd0->obj;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character=");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
      else if (NuStrICmp(args[i], "FALSE") == 0)
        on = 0;
    }
  }
  if (obj != 0)
    obj->process_when_deactivated = on;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004718f0
i32 Action_SetWoozy(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                    AIPACKET_s *packet, char **args, int argc, int flags,
                    f32 time) {
  GameObject_s *obj = 0;
  i32 woozy;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
      if (NuStrIStr(args[i], "true") != 0)
        woozy = 1;
      else if (NuStrIStr(args[i], "false") != 0)
        woozy = 0;
    }
  }
  if (obj == 0)
    return 0;
  obj->woozy = woozy;
  return 1;
}

struct RIDEOBJECT_s {
  struct TECHNO_s *techno; // 0x00
  u8 pad4[8 - 4];
  GameObject_s *rider; // 0x08
  u8 padc[0x10 - 0xc];
  f32 radius_sqr;        // 0x10
  nuhspecial_s *special; // 0x14
  u8 pad18[0x2c - 0x18];
  nuvec_s offset; // 0x2c
};

RIDEOBJECT_s *RideObject_FindAvailable(GameObject_s *obj, i32 a);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *special);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x00473050
i32 Action_GetInRideObject(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time) {
  nuvec_s pos;
  nuvec_s d;
  GameObject_s *obj = packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0
                          ? packet->pd0->obj
                          : 0;
  if (obj == 0)
    return 0;
  RIDEOBJECT_s *ride = RideObject_FindAvailable(obj, 0);
  if (ride != 0) {
    numtx_s *mtx = NuSpecialGetDrawMtx(ride->special);
    pos.x = mtx->m30 + ride->offset.x;
    pos.y = mtx->m31 + ride->offset.y;
    pos.z = mtx->m32 + ride->offset.z;
    f32 dist = NuVecDistSqr(&pos, &obj->v80, &d);
    if (dist < ride->radius_sqr) {
      obj->b9db = g_unk00960594;
      obj->techno = ride->techno;
      obj->f98c = 0.0f;
      obj->b9d9 = 0;
      ride->rider = obj;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004640d0
i32 Action_CatchUpForbidden(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  GameObject_s *obj = 0;
  i32 on = 1;
  if (flags != 0) {
    if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
      obj = packet->pd0->obj;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        char *s = NuStrIStr(args[i], "character=");
        if (s != 0)
          obj = GetNamedGameObjectInl(sys, s + 10);
        else if (NuStrICmp(args[i], "FALSE") == 0)
          on = 0;
      }
    }
    if (obj != 0)
      obj->catch_up_forbidden = on;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046d5f0
i32 Action_SplineFollowTerrain(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time) {
  GameObject_s *obj = 0;
  i32 on = 1;
  if (flags != 0) {
    if (packet != 0 && packet->pd0 != 0)
      obj = packet->pd0->obj;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "FALSE") == 0) {
          on = 0;
        } else {
          char *s = NuStrIStr(args[i], "character=");
          if (s != 0)
            obj = GetNamedGameObjectInl(sys, s + 10);
        }
      }
    }
    if (obj != 0)
      obj->spline_follow_terrain = on;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045e090
i32 Action_SetShieldHitPoints(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  GameObject_s *obj = 0;
  i32 hitpoints = -1;
  if (flags != 0) {
    if (packet != 0 && packet->pd0 != 0)
      obj = packet->pd0->obj;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character=");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
      else
        hitpoints = (i32)AIParamToFloat(process, args[i]);
    }
    if (obj != 0) {
      if (hitpoints == -1)
        hitpoints = obj->p54->p24->shield_hitpoints;
      obj->shield_hitpoints = hitpoints;
    }
  }
  return 1;
}

extern i32 g_unk0093b104;
extern i32 g_unk0093b108;

// FUNCTION: LEGOBATMAN 0x00471b00
i32 Action_SetGenericGoon(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  i32 type = -1;
  i32 no_gun = 0;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "type=");
      if (s != 0) {
        s += NuStrLen("type=");
        if (g_unk00ad68ec != 0 && g_unk00ad68fc != 0) {
          type = g_unk00ad68ec(s);
          if (type != 0xff)
            type = g_unk00ad68fc(type);
        }
      } else if (NuStrICmp(args[i], "no_gun") == 0) {
        no_gun = 1;
      }
    }
    if (no_gun != 0)
      g_unk0093b108 = type;
    else
      g_unk0093b104 = type;
  }
  return 1;
}

void DrawBossHitPoints(GameObject_s *obj, GameObject_s *obj2);

// FUNCTION: LEGOBATMAN 0x0046f710
i32 Action_DrawBossHitPoints(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **args, int argc,
                             int flags, f32 time) {
  GameObject_s *obj2 = 0;
  GameObject_s *obj = 0;
  if (flags != 0) {
    if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
      obj = packet->pd0->obj;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character=");
      if (s != 0) {
        s += 10;
        if (obj != 0)
          obj2 = GetNamedGameObjectInl(sys, s);
        else
          obj = GetNamedGameObjectInl(sys, s);
      } else if (NuStrICmp(args[i], "reset") == 0) {
        obj = 0;
      }
    }
    DrawBossHitPoints(obj, obj2);
  }
  return 1;
}

struct GAMESAVE_s;
struct SUPERCOUNTER;
struct SUPERCOUNTERSAVE;

struct GIZMOPICKUPSYS_s {
  GIZMOPICKUPTYPE_s *types; // 0x00
};

extern GAMESAVE_s *g_unk009c59cc;
// GLOBAL: LEGOBATMAN 0x00ab096c
extern SUPERCOUNTER *g_unk00ab096c;
// GLOBAL: LEGOBATMAN 0x009652d4
extern i32 g_unk009652d4; // GizmoPickupSys type index
// GLOBAL: LEGOBATMAN 0x0095fd20
extern nuvec_s g_unk0095fd20;

i32 SuperCounter_AreaCheck(nuvec_s *pos, i32 area, SUPERCOUNTER *counter,
                           SUPERCOUNTERSAVE *save, i32 a);
void AddPickups(i32 type, i32 a, i32 b, i32 c, nuvec_s *pos, nuvec_s *vel,
                f32 f, i32 d, f32 g, f32 h, GameObject_s *obj, i32 e, i32 k);

struct Unk473da0Inner {
  char pad0[0x14];
  u8 count;
  char pad15[0x88 - 0x15];
  char *entries;
};
struct Unk473da0Mid {
  char pad0[8];
  Unk473da0Inner *inner;
};
struct Unk473da0Obj {
  char pad0[0x21c];
  Unk473da0Mid *mid;
};

// FUNCTION: LEGOBATMAN 0x00473da0
char *Unk_FindEntryByName(Unk473da0Obj *obj, const char *name, i32 *out_index) {
  i32 i;
  for (i = 0; i < obj->mid->inner->count; i++) {
    if (NuStrICmp(*(char **)(obj->mid->inner->entries + i * 0x28), name) == 0) {
      *out_index = i;
      return obj->mid->inner->entries + i * 0x28;
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x004740b0
i32 Action_SetSuperCounter(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time) {
  if (flags != 0 && packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0) {
    GameObject_s *obj = packet->pd0->obj;
    if (obj != 0) {
      nuvec_s *pos = &obj->v80;
      if (SuperCounter_AreaCheck(
              pos, g_unk00960894->i124, g_unk00ab096c,
              (SUPERCOUNTERSAVE *)((u8 *)g_unk009c59cc + 0x7e10), 1) == 1 &&
          g_unk009652d4 != -1)
        AddPickups(GizmoPickupSys->types[g_unk009652d4].score, 0, 0, 0, pos,
                   &g_unk0095fd20, 0.0f, -1, 2.0f, 2000000.0f, 0, 0, 0);
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00460450
i32 Action_NoIdleSpeed(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                       AIPACKET_s *packet, char **args, int argc, int flags,
                       f32 time) {
  i32 on = 1;
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character=");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
      else if (NuStrICmp(args[i], "FALSE") == 0)
        on = 0;
    }
    if (obj != 0)
      obj->no_idle_speed = on;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004683d0
i32 Action_FaceCharacter(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character=");
      if (s != 0)
        process->action_data_3 = GetNamedGameObjectInl(sys, s + 10);
      else
        process->action_timer = AIParamToFloat(process, args[i]);
    }
  }
  if (packet != 0 && process->action_data_3 != 0)
    packet->look_target = &((GameObject_s *)process->action_data_3)->position;
  if (process->action_timer > 0.0f) {
    process->action_timer -= time;
    if (process->action_timer <= 0.0f) {
      process->action_timer = 0.0f;
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0045be70
i32 Action_SetZeroAcceleration(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time) {
  i32 on = 1;
  GameObject_s *obj = 0;
  if (flags != 0) {
    if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
      obj = packet->pd0->obj;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrIStr(args[i], "player1") != 0 ||
          NuStrIStr(args[i], "player") != 0)
        obj = player;
      else if (NuStrIStr(args[i], "player2") != 0)
        obj = player2;
      else if (NuStrIStr(args[i], "FALSE") != 0)
        on = 0;
    }
    if (obj != 0)
      obj->zero_acceleration = on;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004701d0
i32 Action_IgnoreTriggerSet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  GameObject_s *obj = 0;
  u32 mask = 0;
  if (flags == 0)
    return 1;
  if (packet != 0 && packet->pd0 != 0)
    obj = packet->pd0->obj;
  for (i32 i = 0; i < argc; i++) {
    char *s = NuStrIStr(args[i], "character=");
    if (s != 0) {
      obj = GetNamedGameObjectInl(sys, s + 10);
    } else if ((s = NuStrIStr(args[i], "set=")) != 0) {
      i32 set = (i32)AIParamToFloat(process, s + 4);
      if ((u32)(set - 1) <= 30)
        mask |= 1 << (set - 1);
    }
  }
  if (obj != 0)
    obj->ignore_trigger_sets |= mask;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045edf0
i32 Action_AddExplosion(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time) {
  i32 type = -1;
  GameObject_s *obj = 0;
  if (flags != 0) {
    if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
      obj = packet->pd0->obj;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name");
      if (s != 0) {
        type = GizmoBlowupTypeGetIndexFromName(g_unk00960894, s + 5);
      } else if ((s = NuStrIStr(args[i], "character=")) != 0) {
        obj = GetNamedGameObjectInl(sys, s + 10);
      }
    }
    if (type != -1 && obj != 0)
      GizmoBlowUpTypeBlowUp(g_unk00960894, type, &obj->v80);
  }
  return 1;
}

i32 TagCharacter(GameObject_s *obj, GameObject_s *target, i32 a);
void SetPlayer(void);

// FUNCTION: LEGOBATMAN 0x00464be0
i32 Action_TagCharacter(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time) {
  GameObject_s *target = 0;
  GameObject_s *obj = 0;
  if (flags == 0)
    return 1;
  if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
    obj = packet->pd0->obj;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character=");
      if (s != 0) {
        obj = GetNamedGameObjectInl(sys, s + 10);
      } else {
        s = NuStrIStr(args[i], "tag_to=");
        if (s != 0)
          target = GetNamedGameObjectInl(sys, s + 7);
      }
    }
    if (obj != 0) {
      TagCharacter(obj, target, 0);
      SetPlayer();
    }
  }
  return 1;
}

void SetFlicker(GameObject_s *obj, f32 duration);

// FUNCTION: LEGOBATMAN 0x00473c60
i32 Action_SetFlickerTime(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  f32 duration = 0.0f;
  GameObject_s *obj = 0;
  if (flags != 0) {
    if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
      obj = packet->pd0->obj;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        char *s = NuStrIStr(args[i], "character=");
        if (s != 0) {
          s += NuStrLen("character=");
          obj = GetNamedGameObjectInl(sys, s);
        } else {
          s = NuStrIStr(args[i], "time=");
          if (s != 0) {
            s = s + NuStrLen("time") + 1;
            duration = AIParamToFloat(process, s);
          }
        }
      }
    }
    if (obj != 0)
      SetFlicker(obj, duration);
  }
  return 1;
}

void Unk00448b40(f32 dist);

// FUNCTION: LEGOBATMAN 0x0046f3e0
i32 Action_SetAO_RowDist(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "Dist");
      if (s != 0)
        Unk00448b40(AIParamToFloat(process, s + 5));
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004623d0
i32 Action_MoveAwayFromLastAttacker(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char **args, int argc,
                                    int flags, f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (AIActionParseSpeedFn != 0 &&
          AIActionParseSpeedFn(args[i], &packet->goal_speed_mode) != 0)
        continue;
      if (NuStrICmp(args[i], "face") == 0)
        process->action_data_1 = 1;
      else
        packet->movement_param = AIParamToFloat(process, args[i]);
    }
  }
  if (obj != 0 && obj->last_attacker != 0) {
    AIMoveInstruction(packet,
                      (nuvec_s *)(obj->last_attacker->process290 + 0x174),
                      *(f32 *)(obj->last_attacker->process290 + 0x120),
                      (AIPATHINFO *)(obj->last_attacker->process290 + 0x158), 2,
                      packet->movement_param);
    if (process->action_data_1 != 0)
      packet->look_target = &obj->last_attacker->position;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00472210
i32 Action_CanUseSupercarry(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  f32 duration = 1000000000.0f;
  GameObject_s *obj = 0;
  if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0 && flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "time=");
      if (s != 0) {
        s += NuStrLen("time=");
        duration = AIParamToFloatEx(packet, process, s);
      } else if (NuStrICmp(args[i], "false") == 0) {
        duration = 0.0f;
      }
    }
    if (packet->pd0 != 0 && packet->pd0->obj != 0)
      obj = packet->pd0->obj;
    if (duration == 0.0f)
      GameObjectSetCanUse(obj, 0, 0, 0, 0.0f);
    else
      GameObjectSetCanUse(obj, 0, 8, 0, duration);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00456410
i32 Action_SetLocatorSet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name=");
      if (s != 0) {
        process->locator_set =
            AIPathFindLocatorSet(g_unk00960894->aiSys2bf8, s + 5);
      } else if (NuStrICmp(args[i], "from_current_loc") == 0) {
        AILOCATOR_s *locator = process->locator;
        if (locator != 0) {
          AssignLocatorAISys_s *ai = (AssignLocatorAISys_s *)sys;
          i32 index = locator - ai->locators;
          for (i32 j = 0; j < ai->locator_set_count; j++) {
            AILOCATORSET_s *set = &ai->locator_sets[j];
            for (i32 k = 0; k < set->locator_count; k++) {
              if (index == set->locator_entries[k])
                process->locator_set = set;
            }
          }
        }
      }
    }
  }
  return 1;
}

void StartBallooning(GameObject_s *obj, i32 a);
void SetBallooningHeight(GameObject_s *obj, f32 height);

// FUNCTION: LEGOBATMAN 0x004736a0
i32 Action_SetBallooning(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  AILOCATORSET_s *set = 0;
  GameObject_s *obj = 0;
  if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
    obj = packet->pd0->obj;
  if (obj == 0)
    return 0;
  if (argc <= 0)
    return 1;
  for (i32 i = 0; i < argc; i++) {
    char *s = NuStrIStr(args[i], "locator_set");
    if (s != 0) {
      s = s + NuStrLen("locator_set") + 1;
      set = AIPathFindLocatorSet(g_unk00960894->aiSys2bf8, s);
    } else if (NuStrIStr(args[i], "FALSE") != 0)
      obj->b9db = -1;
  }
  if (set != 0) {
    AILOCATOR_s *locator = 0;
    if (set->locator_count != 0)
      locator =
          &((AssignLocatorAISys_s *)sys)->locators[set->locator_entries[0]];
    process->locator_set = set;
    if (locator != 0) {
      process->locator = locator;
      obj->position = *(nuvec_s *)((u8 *)locator + 0x10);
      StartBallooning(obj, 0);
      SetBallooningHeight(obj, ((nuvec_s *)((u8 *)locator + 0x10))->y);
    }
  }
  return 1;
}

// View of a TECHNO_s record as used by ChangeTechnoTarget.
struct TechnoTgtView_s {
  u8 pad0[0x82];
  u8 movement;    // 0x82
  u8 target_mode; // 0x83
  u8 pad84[0x8b - 0x84];
  u8 active : 1;  // 0x8b bit 0
  u8 visible : 1; // 0x8b bit 1
  u8 flags8b_b2 : 1;
  u8 complete : 1; // 0x8b bit 3
  u8 flags8b_hi : 4;
  char target_name[16]; // 0x8c
  u8 pad9c[0xb8 - 0x9c];
  void *controlled_object; // 0xb8
};

void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
i32 Technos_FindTgt(TechnoTgtView_s *techno);
i32 Techno_FindOperator(void *target, Unk_GameObject112c **pad,
                        GameObject_s **operator_object);
i32 NuStrNCpy(char *dst, const char *src, i32 n);
i32 NuStrCpy(char *dst, const char *src);

// FUNCTION: LEGOBATMAN 0x00473810
i32 GizAction_ChangeTechnoTgt(void *unused0, void *unused1, void *unused2,
                              char **params, i32 count) {
  void *old_controlled;
  i32 old_complete;
  i32 index;
  GIZMO_s *gizmo;
  TechnoTgtView_s *techno;
  char *techno_name = NULL;
  char *target_name = NULL;
  char old_name[16] = "";
  i32 target_kind = 0;
  GameObject_s *operator_object = NULL;
  u8 movement = 0xff;
  for (index = 0; index < count; ++index) {
    char *value = NuStrIStr(params[index], "techno=");
    if (value != NULL) {
      techno_name = value + NuStrLen("techno=");
    } else if ((value = NuStrIStr(params[index], "target=")) != NULL) {
      target_name = value + NuStrLen("target=");
    } else if (NuStrICmp(value, "Move_Waggle") == 0) {
      movement = 1;
    } else if (NuStrICmp(value, "Move_Spin") == 0) {
      movement = 2;
    } else if (NuStrICmp(value, "Move_Horizontal") == 0) {
      movement = 4;
    } else if (NuStrICmp(value, "Move_Vertical") == 0) {
      movement = 3;
    } else if (NuStrICmp(value, "Move_Hold") == 0) {
      movement = 0;
    } else if (NuStrICmp(params[index], "GIZMO") == 0) {
      target_kind = 3;
    } else if (NuStrICmp(params[index], "HSPECIAL") == 0) {
      target_kind = 2;
    } else if (NuStrICmp(params[index], "CREATURE") == 0) {
      target_kind = 1;
    } else if (NuStrICmp(params[index], "NO_TARGET") == 0) {
      target_kind = -1;
    }
  }
  if (techno_name == NULL || (target_name == NULL && target_kind != -1))
    return 0;
  gizmo = GizmoFindByName(
      g_unk00960894->gizmoSys2b0c,
      GizmoGetTypeIDByName(g_unk00960894->gizmoSys2b0c, "Techno"), techno_name);
  techno = (TechnoTgtView_s *)(gizmo != NULL ? gizmo->object : NULL);
  if (techno == NULL)
    return 0;
  if (movement != 0xff)
    techno->movement = movement;
  if (target_kind == -1) {
    Techno_FindOperator(techno->controlled_object, NULL, &operator_object);
    techno->controlled_object = NULL;
    NuStrCpy(techno->target_name, "");
    techno->complete = 0;
    techno->target_mode = 0;
    if (operator_object != NULL)
      operator_object->b9db = -1;
  }
  old_controlled = techno->controlled_object;
  NuStrCpy(old_name, techno->target_name);
  old_complete = techno->complete;
  techno->controlled_object = NULL;
  NuStrNCpy(techno->target_name, target_name, sizeof(techno->target_name));
  techno->target_mode = (u8)target_kind;
  techno->complete = 0;
  GameCam_Blend(g_unk0095f624, 0.5f, 0.0f, 1);
  if (Technos_FindTgt(techno) == 0) {
    techno->target_mode = 0;
    if (Technos_FindTgt(techno) == 0) {
      NuStrCpy(techno->target_name, old_name);
      techno->complete = old_complete;
      techno->target_mode = (u8)target_kind;
      techno->controlled_object = old_controlled;
    }
  }
  return 1;
}

struct SOCK_s {
  u8 pad0[0x184];
};

struct SOCKSYS_s {
  SOCK_s *sock; // 0x00
};

SOCK_s *FindSock(SOCKSYS_s *sys, char *name);
void SockOn(SOCKSYS_s *sys, i32 index);
void SockOff(SOCKSYS_s *sys, i32 index);

// FUNCTION: LEGOBATMAN 0x004608c0
i32 Action_EnableSock(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char **args, int argc, int flags,
                      f32 time) {
  i32 on = 1;
  i32 index = -1;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "ix=");
      if (s != 0) {
        index = (i32)AIParamToFloat(process, s + 3);
      } else if ((s = NuStrIStr(args[i], "name=")) != 0) {
        SOCK_s *sock = FindSock(g_unk00960894->sock_sys, s + 5);
        if (sock != 0)
          index = sock - g_unk00960894->sock_sys->sock;
      } else if (NuStrIStr(args[i], "FALSE") != 0) {
        on = 0;
      }
    }
    if (on != 0)
      SockOn(g_unk00960894->sock_sys, index);
    else
      SockOff(g_unk00960894->sock_sys, index);
  }
  return 1;
}

void DeactivateGameObject(GameObject_s *obj);

// FUNCTION: LEGOBATMAN 0x00453c50
i32 Action_DeActivate(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char **args, int argc, int flags,
                      f32 time) {
  GameObject_s *obj = 0;
  i32 set = 0;
  if (flags == 0)
    return 1;
  if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
    obj = packet->pd0->obj;
  for (i32 i = 0; i < argc; i++) {
    char *s = NuStrIStr(args[i], "character=");
    if (s != 0) {
      obj = GetNamedGameObjectInl(sys, s + 10);
    } else if ((s = NuStrIStr(args[i], "set=")) != 0) {
      set = (i32)AIParamToFloat(process, s + 4);
      if (set < 0 || set > 16)
        set = 0;
    }
  }
  if (set != 0) {
    GameObject_s *o = Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
      if ((o->flags1fc & 1) != 0 && (o->flags1fc & 0x1000) != 0 &&
          o->process290[0x344 - 0x290] == set)
        DeactivateGameObject(o);
    }
  } else if (obj != 0) {
    DeactivateGameObject(obj);
  }
  return 1;
}

void Hint_SetHintFromId(i32 id, i32 a, i32 ignore_done_flag);

// FUNCTION: LEGOBATMAN 0x00461080
i32 Action_SetHint(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                   char **args, int argc, int flags, f32 time) {
  i32 ignore_done_flag = 0;
  i32 id = -1;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "id");
      if (s != 0)
        id = (i32)AIParamToFloat(process, s + 3);
      else if (NuStrIStr(args[i], "ignore_done_flag") != 0)
        ignore_done_flag = 1;
    }
    Hint_SetHintFromId(id, 0, ignore_done_flag);
  }
  return 1;
}

struct HeadlightCfg {
  u8 pad0[4];
  f32 red;      // 0x04
  f32 green;    // 0x08
  f32 blue;     // 0x0c
  f32 arc;      // 0x10
  f32 flash_on; // 0x14
  u8 pad18[0x24 - 0x18];
  i16 x_ang; // 0x24
  u8 pad26[0x2c - 0x26];
};
// NuSinApprox's header-static copy, folded by the linker onto 0x0044c5d0.
f32 FUN_0044c5d0(i32 angle);

// FUNCTION: LEGOBATMAN 0x00472a70
i32 Action_SetHeadlights(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  if (flags != 0 && packet != NULL && packet->pd0 != NULL &&
      packet->pd0->obj != NULL) {
    GameObject_s *obj = packet->pd0->obj;
    HeadlightCfg *light = NULL;
    if (obj == NULL)
      return 1;
    for (i32 i = 0; i < argc; i++) {
      char *s;
      if ((s = NuStrIStr(args[i], "headlight_ix")) != NULL) {
        s += NuStrLen("headlight_ix") + 1;
        u32 ix = (u32)(i64)AIParamToFloatEx(packet, process, s);
        if (ix <= 1)
          light = &((HeadlightCfg *)((u8 *)obj + 0x129c))[ix];
      }
      if (light != NULL) {
        if ((s = NuStrIStr(args[i], "red")) != NULL) {
          s += NuStrLen("red") + 1;
          light->red = AIParamToFloatEx(packet, process, s);
        } else if ((s = NuStrIStr(args[i], "green")) != NULL) {
          s += NuStrLen("green") + 1;
          light->green = AIParamToFloatEx(packet, process, s);
        } else if ((s = NuStrIStr(args[i], "blue")) != NULL) {
          s += NuStrLen("blue") + 1;
          light->blue = AIParamToFloatEx(packet, process, s);
        } else if ((s = NuStrIStr(args[i], "arc")) != NULL) {
          s += NuStrLen("arc") + 1;
          light->arc = FUN_0044c5d0(
              ((i32)(u16)AIParamToFloatEx(packet, process, s) * 0x10000) /
                  0x168 +
              0x4000);
        } else if ((s = NuStrIStr(args[i], "x_ang")) != NULL) {
          s += NuStrLen("x_ang") + 1;
          *(u16 *)&light->x_ang = (u16)AIParamToFloatEx(packet, process, s);
        } else if ((s = NuStrIStr(args[i], "flash_on_time")) != NULL) {
          s += NuStrLen("flash_on_time") + 1;
          light->flash_on = AIParamToFloatEx(packet, process, s);
        } else if ((s = NuStrIStr(args[i], "flash_off_time")) != NULL) {
          s += NuStrLen("flash_off_time") + 1;
          *(u16 *)&light->x_ang = (u16)AIParamToFloatEx(packet, process, s);
        }
      }
    }
  }
  return 1;
}

i16 DefinedLocators_FindIX(char *name);
void NuStrCat(char *dst, const char *src);

// FUNCTION: LEGOBATMAN 0x00473140
i32 Action_CoupleVehicles(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  GameObject_s *trailer = NULL;
  i32 locator = -1;
  i32 couple_point = -1;
  i32 dont_rotate = 0;
  char buf[16];
  GameObject_s *body = NULL;
  Unk_AIPacketObj *api;
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)
    body = packet->pd0->obj;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *value;
      if ((value = NuStrIStr(args[i], "body")) != NULL) {
        value += NuStrLen("body") + 1;
        if (GetNamedAPIObjectFn == NULL ||
            (api = GetNamedAPIObjectFn(sys, value)) == NULL ||
            ((body = api->obj) != NULL &&
             (*(u8 *)(*(u8 **)(*(u8 **)((u8 *)body + 0x54) + 0x24) + 0x13c) &
              0x40) == 0))
          body = NULL;
      } else if ((value = NuStrIStr(args[i], "trailer")) != NULL) {
        value += NuStrLen("trailer") + 1;
        if (GetNamedAPIObjectFn == NULL ||
            (api = GetNamedAPIObjectFn(sys, value)) == NULL ||
            ((trailer = api->obj) != NULL &&
             (*(u8 *)(*(u8 **)(*(u8 **)((u8 *)trailer + 0x54) + 0x24) + 0x13c) &
              0x40) == 0))
          trailer = NULL;
      } else if ((value = NuStrIStr(args[i], "trailer_frombodyname")) != NULL) {
        value += NuStrLen("trailer") + 1;
        if (body != NULL) {
          NuStrCpy(buf, (char *)(*(u8 **)((u8 *)sys + 0x224) +
                                 *(u8 *)((u8 *)body + 0x3c8) * 0xa8));
          NuStrCat(buf, value);
          if (GetNamedAPIObjectFn == NULL ||
              (api = GetNamedAPIObjectFn(sys, buf)) == NULL)
            trailer = NULL;
          else
            trailer = api->obj;
        }
      } else if ((value = NuStrIStr(args[i], "named_locator")) != NULL) {
        value += NuStrLen("named_locator") + 1;
        locator = DefinedLocators_FindIX(value);
      } else if ((value = NuStrIStr(args[i], "locator")) != NULL) {
        value += NuStrLen("locator") + 1;
        locator = NuAToI(value);
      } else if ((value = NuStrIStr(args[i], "couple_point")) != NULL) {
        value += NuStrLen("couple_point") + 1;
        couple_point = NuAToI(value);
      } else if (NuStrIStr(args[i], "dont_rotate_coupled") != NULL) {
        dont_rotate = 1;
      }
    }
  }
  if (body != NULL && trailer != NULL && locator != -1) {
    if (couple_point > -1)
      FUN_004bd190(body, trailer, locator, couple_point);
    else
      FUN_004bd190(body, trailer, locator, -1);
    if (dont_rotate != 0)
      *(u32 *)((u8 *)trailer + 0x1310) |= 0x10000000;
  }
  return 1;
}

void Uncouple_Objects(GameObject_s *body, GameObject_s *trailer);

// FUNCTION: LEGOBATMAN 0x00473510
i32 Action_UncoupleVehicles(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  GameObject_s *body = 0;
  GameObject_s *trailer = 0;
  GameObject_s *obj = 0;
  if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
    obj = packet->pd0->obj;
  if (argc > 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "body");
      if (s != 0) {
        s = s + NuStrLen("body") + 1;
        body = GetNamedGameObjectInl(sys, s);
      } else {
        s = NuStrIStr(args[i], "trailer");
        if (s != 0) {
          s = s + NuStrLen("trailer") + 1;
          trailer = GetNamedGameObjectInl(sys, s);
        }
      }
    }
  }
  if (obj != 0) {
    body = obj;
    trailer = obj->coupled_trailer;
  }
  if (body != 0 && trailer != 0)
    Uncouple_Objects(body, trailer);
  return 1;
}

unsigned __int64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *obj);
void PlayerItems_RemoveItems(GameObject_s *obj, i32 a, i32 b, i32 c,
                             unsigned __int64 items);

// FUNCTION: LEGOBATMAN 0x00472e60
i32 Action_DisableWhip(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                       AIPACKET_s *packet, char **args, int argc, int flags,
                       f32 time) {
  GameObject_s *obj = 0;
  i32 disabled;
  if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
    obj = packet->pd0->obj;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
      if (NuStrIStr(args[i], "true") != 0) {
        disabled = 1;
      } else if (NuStrIStr(args[i], "false") != 0) {
        disabled = 0;
        if ((PlayerItems_GetAllCarriedItemFlags(obj) & 0x200000) != 0)
          PlayerItems_RemoveItems(obj, 1, 1, 0, 0x200000);
        if ((PlayerItems_GetAllCarriedItemFlags(obj) & 0x80) != 0)
          PlayerItems_RemoveItems(obj, 1, 1, 0, 0x80);
      }
    }
  }
  if (obj == 0)
    return 0;
  obj->whip_disabled = disabled;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004632f0
i32 Action_CanOpenDoors(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  if (flags != 0) {
    obj->flags1580 |= 1;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "TRUE") == 0)
        obj->flags1580 |= 1;
      else if (NuStrICmp(args[i], "FALSE") == 0)
        obj->flags1580 &= ~1;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046fa60
i32 Action_GoToNewLevel(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time) {
  LEVELDATA_s *level = 0;
  LEVELDATA_s *freeplay_level = 0;
  char *cutscene = 0;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "freeplay_level=");
      if (s != 0) {
        if (FreePlay != 0) {
          s += NuStrLen("freeplay_level=");
          freeplay_level = Level_FindByName(s, 0);
        }
      } else if ((s = NuStrIStr(args[i], "level=")) != 0) {
        s += NuStrLen("level=");
        level = Level_FindByName(s, 0);
      } else if ((s = NuStrIStr(args[i], "cutscene=")) != 0) {
        cutscene = s + NuStrLen("cutscene=");
      }
    }
  }
  if (FreePlay == 0 && cutscene != 0 &&
      NewCutScene(0, g_unk00960894->cutscene_sys, cutscene, 0) != 0)
    return 1;
  if (freeplay_level != 0) {
    GoToNewLevel(freeplay_level->index);
    return 1;
  }
  if (level != 0)
    GoToNewLevel(level->index);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045db00
i32 Action_SetWalkSpeed(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  if (flags != 0) {
    obj->walk_speed_override = 1000000000.0f;
    if (argc != 0 && NuStrICmp(args[0], "default") != 0)
      obj->walk_speed_override = AIParamToFloat(process, args[0]);
  }
  return 1;
}

f32 NuRandFloat(void);

// FUNCTION: LEGOBATMAN 0x0045fc50
i32 Action_SetGravityHeight(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  f32 minimum = 1000000000.0f;
  f32 maximum = 1000000000.0f;
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  if (flags != 0) {
    obj->flags1410_lo &= ~8;
    obj->hover_height_override = 1000000000.0f;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "reset") == 0)
        continue;
      char *s = NuStrIStr(args[i], "min=");
      if (s != 0) {
        minimum = AIParamToFloat(process, s + 4);
      } else if ((s = NuStrIStr(args[i], "max=")) != 0) {
        maximum = AIParamToFloat(process, s + 4);
      } else {
        obj->hover_height_override = AIParamToFloat(process, args[i]);
      }
    }
    if (minimum != 1000000000.0 && maximum != 1000000000.0) {
      f32 r = NuRandFloat();
      obj->hover_height_override = (1.0f - r) * minimum + maximum * r;
    }
  }
  return 1;
}

void ReleaseTakeOver(GameObject_s *obj, i32 a);

// FUNCTION: LEGOBATMAN 0x004641d0
i32 Action_SetTaggable(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                       AIPACKET_s *packet, char **args, int argc, int flags,
                       f32 time) {
  GameObject_s *tag_to = 0;
  i32 disabled = 0;
  GameObject_s *obj = 0;
  if (flags == 0)
    return 1;
  if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
    obj = packet->pd0->obj;
  if (argc > 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character=");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
      else if ((s = NuStrIStr(args[i], "tag_to=")) != 0)
        tag_to = GetNamedGameObjectInl(sys, s + 7);
      else if (NuStrICmp(args[i], "FALSE") == 0)
        disabled = 1;
    }
  }
  if (obj != 0) {
    if (disabled != 0 && (obj->flags1fc & 0x80) != 0) {
      if (obj->p1158 != 0)
        ReleaseTakeOver(obj, 0);
      else if (TagCharacter(obj, tag_to, 0) == 0)
        disabled = 0;
      SetPlayer();
    }
    obj->tag_disabled = disabled;
  }
  return 1;
}

void ComplexSockPosition(SOCKSYS_s *sys, nuvec_s *pos, i32 sock, i32 segment,
                         void *out);
void ComplexSockAngles(void *angles);
void CurrentStart(GameObject_s *obj, i32 a, i32 b);

// FUNCTION: LEGOBATMAN 0x0045f830
i32 Action_UseCurrentSpeed(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time) {
  i32 snap = 0;
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  if (flags != 0) {
    obj->flags1414 |= 0x800000;
    obj->current_speed_mul = 1.0f;
    for (i32 i = 0; i < argc; i++) {
      char *s;
      if (NuStrICmp(args[i], "FALSE") == 0)
        obj->flags1414 &= ~0x800000;
      else if ((s = NuStrIStr(args[i], "multiplier")) != 0)
        obj->current_speed_mul = AIParamToFloat(process, s + 11);
      else if (NuStrICmp(args[i], "snaptospeed") == 0)
        snap = 1;
    }
    if ((obj->flags1414 & 0x800000) != 0 && (obj->flags140c & 0x40000) == 0) {
      obj->flags140c |= 0x40000;
      if (snap != 0) {
        ComplexSockPosition(g_unk00960894->sock_sys, &obj->position,
                            obj->sock_id, obj->sock_segment, &obj->sock_pos870);
        ComplexSockAngles(obj->sock_angles);
      }
    }
    if (snap != 0)
      CurrentStart(obj, 1, 1);
  }
  return 1;
}

GameObject_s *Unk0044c930(AISYS_s *aisys, char *name);
i32 SpecialMove_Check(GameObject_s *obj, GameObject_s *opponent, i32 flags,
                      i32 a);
void SpecialMove_Start(GameObject_s *obj, GameObject_s *opponent, i32 move,
                       i32 a);
// GLOBAL: LEGOBATMAN 0x0093b110
extern f32 g_unk0093b110;
// GLOBAL: LEGOBATMAN 0x0093b114
extern f32 g_unk0093b114;

f32 NuRandFloat(void);

// Locator record (AIPathFindLocator): position at +0x10, rotation at +0x1c,
// route info at +0x20.
struct GoToLocatorLoc_s {
  u8 pad0[0x10];
  nuvec_s position; // 0x10
  i32 rotation;     // 0x1c
  u8 path_info[4];  // 0x20
};

// GLOBAL: LEGOBATMAN 0x00ad6920
extern i32 (*AIBigJumpToDestinationFn)(Unk_AIPacketObj *obj, nuvec_s *pos);
f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
// GLOBAL: LEGOBATMAN 0x0099e294
extern f32 ai_moveradius;

// FUNCTION: LEGOBATMAN 0x00474550
i32 Action_GoToLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                       AIPACKET_s *packet, char **params, i32 param_count,
                       i32 first_time, f32 elapsed) {
  GoToLocatorLoc_s *locator;
  nuvec_s distance_vector;
  f32 distance_squared;
  f32 reach_distance;
  i32 use_personal_name = 0;
  i32 use_indexed_name = 0;
  i32 random_locator_count = 0;
  f32 minimum_time = 0.0f;
  f32 maximum_time = 0.0f;
  char locator_name[64];
  i32 index;
  GoToLocatorLoc_s *locator_2;
  char *value;
  GoToLocatorLoc_s *locator_3;
  GameObject_s *obj;

  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL ||
      packet->path_set == NULL || packet->path_node == NULL)
    return 1;

  obj = packet->pd0->obj;
  if (first_time != 0) {
    process->action_data_1 = 0;
    process->action_data_3 = process->locator;

    if (param_count != 0) {
      for (index = 0; index < param_count; ++index) {
        if (AIActionParseSpeedFn != NULL &&
            AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) != 0)
          continue;

        if (NuStrIStr(params[index], "name") != NULL ||
            NuStrIStr(params[index], "teleport") != NULL) {
          ++index;
          if (index < param_count) {
            if (use_indexed_name != 0 && packet->pd0->b24c != -1) {
              sprintf(locator_name, "%s_%d", params[index],
                      (i32)packet->pd0->b24c);
            } else if (use_personal_name != 0 &&
                       packet->pd0->character != NULL) {
              sprintf(locator_name, "%s_%s", params[index],
                      packet->pd0->character->file);
            } else if (random_locator_count != 0) {
              sprintf(locator_name, "%s_%d", params[index],
                      NuRand(NULL) % random_locator_count);
            } else {
              sprintf(locator_name, params[index]);
            }
            process->action_data_3 = AIPathFindLocator(sys, locator_name);
          }
          if (NuStrIStr(params[index - 1], "teleport") != NULL) {
            locator_2 = (GoToLocatorLoc_s *)process->action_data_3;
            if (locator_2 == NULL)
              return 1;
            packet->pd0->pos5c = locator_2->position;
            return 1;
          }
          continue;
        }

        if (NuStrIStr(params[index], "personal") != NULL) {
          use_personal_name = 1;
          continue;
        }
        if (NuStrIStr(params[index], "indexed") != NULL) {
          use_indexed_name = 1;
          continue;
        }

        value = NuStrIStr(params[index], "random");
        if (value != NULL) {
          value += NuStrLen("random") + 1;
          random_locator_count = AIParamToFloatEx(packet, process, value);
          continue;
        }
        value = NuStrIStr(params[index], "waittime");
        if (value != NULL) {
          value += NuStrLen("waittime") + 1;
          process->action_timer = AIParamToFloatEx(packet, process, value);
          continue;
        }
        value = NuStrIStr(params[index], "mintime");
        if (value != NULL) {
          value += NuStrLen("mintime") + 1;
          minimum_time = AIParamToFloatEx(packet, process, value);
          continue;
        }
        value = NuStrIStr(params[index], "maxtime");
        if (value != NULL) {
          value += NuStrLen("maxtime") + 1;
          maximum_time = AIParamToFloatEx(packet, process, value);
          continue;
        }
        value = NuStrIStr(params[index], "goalrange");
        if (value != NULL) {
          value += NuStrLen("goalrange") + 1;
          packet->movement_param = AIParamToFloatEx(packet, process, value);
          continue;
        }

        if (NuStrICmp(params[index], "on_ground") == 0) {
          process->action_data_1 |= 1;
        } else if (NuStrICmp(params[index], "xz_rangecheck") == 0) {
          process->action_data_1 |= 2;
        } else if (NuStrICmp(params[index], "face_opponent") == 0) {
          process->action_data_1 |= 4;
        } else if (NuStrICmp(params[index], "ignore_path") == 0) {
          process->action_data_1 |= 8;
        } else if (NuStrICmp(params[index], "must_reach_destination") == 0) {
          process->action_data_1 |= 0x10;
        } else if (NuStrICmp(params[index], "jump") == 0) {
          process->action_data_1 |= 0x20;
        } else {
          packet->movement_param =
              AIParamToFloatEx(packet, process, params[index]);
        }
      }
    }

    if (process->action_timer == 0.0f) {
      if (maximum_time > minimum_time) {
        process->action_timer =
            NuRandFloat() * (maximum_time - minimum_time) + minimum_time;
      } else {
        process->action_timer = 0.01f;
      }
    }

    locator_3 = (GoToLocatorLoc_s *)process->action_data_3;
    if (locator_3 == NULL)
      return 1;

    if ((process->action_data_1 & 8) != 0) {
      AIMoveInstruction(packet, &locator_3->position, 0.0f,
                        (AIPATHINFO *)locator_3->path_info, 7,
                        packet->movement_param);
    } else {
      AIMoveInstruction(packet, &locator_3->position, 0.0f,
                        (AIPATHINFO *)locator_3->path_info, 1,
                        packet->movement_param);
    }

    process->action_pos.x = 0.0f;
    process->action_pos.y = 0.0f;
    process->action_pos.z = 1.0f;
    NuVecRotateY(&process->action_pos, &process->action_pos,
                 locator_3->rotation);
    NuVecAdd(&process->action_pos, &process->action_pos, &locator_3->position);
    return 0;
  }
  locator = (GoToLocatorLoc_s *)process->action_data_3;
  if (locator == NULL)
    return 1;

  if ((process->action_data_1 & 0x20) != 0)
    obj->p112c->buttons8 |= g_unk0095f728;

  if ((process->action_data_1 & 8) != 0) {
    AIMoveInstruction(packet, &locator->position, 0.0f,
                      (AIPATHINFO *)locator->path_info, 7,
                      packet->movement_param);
  } else {
    AIMoveInstruction(packet, &locator->position, 0.0f,
                      (AIPATHINFO *)locator->path_info, 1,
                      packet->movement_param);
  }

  if ((process->action_data_1 & 4) != 0 && packet->pe4 != NULL)
    packet->look_target = &packet->pe4->pos5c;
  if ((process->action_data_1 & 1) == 0 ||
      ((GameObject_s *)packet->pd0)->b24d != 0) {
    distance_squared = (process->action_data_1 & 2) != 0
                           ? NuVecXZDistSqr(&packet->pos14c, &locator->position,
                                            &distance_vector)
                           : NuVecDistSqr(&packet->pos14c, &locator->position,
                                          &distance_vector);
    reach_distance = packet->movement_param + ai_moveradius;
    reach_distance =
        elapsed * ((GameObject_s *)packet->pd0)->horizontal_velocity_magnitude +
        reach_distance;
    if (distance_squared < reach_distance * reach_distance) {
      if ((process->action_data_1 & 4) == 0 || packet->pe4 == NULL)
        packet->look_target = &process->action_pos;
      if (process->action_timer > 0.0f) {
        process->action_timer -= elapsed;
        if (process->action_timer < 0.0f)
          process->action_timer = 0.0f;
      } else {
        return 1;
      }
    } else if ((packet->movement_event_flags & 0x400000) != 0 &&
               (process->action_data_1 & 0x10) != 0 &&
               AIBigJumpToDestinationFn != NULL &&
               AIBigJumpToDestinationFn(packet->pd0, &locator->position) != 0) {
      return 1;
    }
  }
  return 0;
}

extern "C++" void InitSurfaceInfo(GameObject_s *obj);
extern "C++" i32 SetObjOnSurface(struct Unk5f8e80View *o, i32 mode);
void SetWeaponOut(GameObject_s *object);
extern f64 g_unk00851018;

// FUNCTION: LEGOBATMAN 0x004741c0
i32 Action_ZipDown(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                   char **args, int argc, int flags, f32 time) {
  f32 height = 3.0f;
  f32 min_height = 3.0f;
  f32 max_height = 3.0f;
  f32 fall_chance = 0.0f;
  GameObject_s *obj = NULL;
  if (flags != 0) {
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)
      obj = packet->pd0->obj;
    for (i32 i = 0; i < argc; i++) {
      char *value;
      if ((value = NuStrIStr(args[i], "maxheight=")) != NULL) {
        value += NuStrLen("maxheight=");
        max_height = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(args[i], "minheight=")) != NULL) {
        value += NuStrLen("minheight=");
        min_height = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(args[i], "height=")) != NULL) {
        value += NuStrLen("height=");
        height = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(args[i], "fall_chance=")) != NULL) {
        value += NuStrLen("fall_chance=");
        fall_chance = AIParamToFloat(process, value);
      }
    }
    if (obj != NULL) {
      if (max_height > min_height)
        height = NuRandFloat() * (max_height - min_height) + min_height;
      InitSurfaceInfo(obj);
      SetObjOnSurface((struct Unk5f8e80View *)obj, 0);
      obj->position.y += height;
      obj->v80 = obj->position;
      obj->v98 = obj->v80;
      plr_lastpos = obj->v80;
      obj->v8c = obj->v80;
      obj->respawn_position = obj->position;
      obj->last_safe_position = obj->position;
      *(nuvec_s *)((u8 *)obj + 0x1608) = obj->position;
      obj->velocity = v000;
      if (!(fall_chance > 0.0f) || !(NuRandFloat() < fall_chance)) {
        *(nuvec_s *)((u8 *)obj + 0x94c) = obj->position;
        *(f32 *)((u8 *)obj + 0x950) += g_unk00851018;
        obj->b9db = 0x35;
        obj->s9d0 = 0x2a;
        SetWeaponOut(obj);
        obj->flags9e4 &= 0xfffffdff;
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00474e00
i32 Action_EngageBlowup(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time) {
  char *name = NULL;
  GameObject_s *obj;
  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL)
    return 1;
  obj = packet->pd0->obj;
  if (flags != 0) {
    packet->movement_param = g_unk0093b110;
    process->action_data_5 = g_unk0093b114;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name");
      if (s != NULL)
        name = s + 5;
      else if ((s = NuStrIStr(args[i], "fireinterval")) != NULL)
        process->action_data_5 = AIParamToFloat(process, s + 13);
      else if (NuStrIStr(args[i], "predictive") != NULL)
        process->action_data_1 = 1;
    }
    process->action_timer = NuRandFloat() * process->action_data_5;
    if (name != NULL) {
      GIZMO_s *gizmo = GizmoFindByName(g_unk00960894->gizmoSys2b0c,
                                       blowup_gizmotype_id, name);
      if (gizmo != NULL && gizmo->object != NULL)
        process->action_data_3 = (u8 *)gizmo->object + 0x58;
    }
    if (process->action_data_3 != NULL) {
      obj->flags140c |= 0x100000;
      obj->f1204 = NuRandFloat() * process->action_data_5;
    }
  }
  if (process->action_data_3 != NULL) {
    packet->look_target = (nuvec_s *)process->action_data_3;
    process->action_timer -= time;
    obj->aim_target = *(nuvec_s *)process->action_data_3;
    obj->flags140c |= 0x80200;
    if (process->action_timer <= 0.0f) {
      obj->predictive_aim = process->action_data_1;
      process->action_timer = NuRandFloat() * process->action_data_5 +
                              process->action_data_5 * 0.5f;
      obj->p112c->buttons8 |= g_unk0095f72c;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00475050
i32 Action_EngageLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  char *name = NULL;
  GameObject_s *obj;
  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL)
    return 1;
  obj = packet->pd0->obj;
  if (flags != 0) {
    packet->movement_param = g_unk0093b110;
    process->action_data_5 = g_unk0093b114;
    if (packet->locator_name != NULL)
      name = packet->locator_name;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        char *s = NuStrIStr(args[i], "name");
        if (s != NULL)
          name = s + 5;
        else if ((s = NuStrIStr(args[i], "fireinterval")) != NULL)
          process->action_data_5 = AIParamToFloat(process, s + 13);
        else if (NuStrIStr(args[i], "predictive") != NULL)
          process->action_data_1 = 1;
      }
      process->action_timer = NuRandFloat() * process->action_data_5;
    }
    if (name != NULL) {
      u8 *locator = (u8 *)AIPathFindLocator(sys, name);
      if (locator != NULL)
        process->action_data_3 = locator + 0x10;
    }
    if (process->action_data_3 != NULL) {
      obj->flags140c |= 0x100000;
      obj->f1204 = NuRandFloat() * process->action_data_5;
    }
  }
  if (process->action_data_3 != NULL) {
    packet->look_target = (nuvec_s *)process->action_data_3;
    process->action_timer -= time;
    obj->aim_target = *(nuvec_s *)process->action_data_3;
    obj->flags140c |= 0x80200;
    if (process->action_timer <= 0.0f) {
      obj->predictive_aim = process->action_data_1;
      process->action_timer = NuRandFloat() * process->action_data_5 +
                              process->action_data_5 * 0.5f;
      obj->p112c->buttons8 |= g_unk0095f72c;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00475350
i32 Action_StartSpecialMove(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  i32 move_flags = 0;
  GameObject_s *opponent = 0;
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  if (flags != 0) {
    packet->movement_param = g_unk0093b110;
    *(f32 *)((u8 *)process + 0x74) = g_unk0093b114;
    for (i32 i = 0; i < argc; i++) {
      char *s;
      if (NuStrICmp(args[i], "opponent=myopponent") == 0) {
        Unk_AIPacketObj *opp = *(Unk_AIPacketObj **)(obj->process290 + 0xe4);
        if (opp != 0)
          opponent = opp->obj;
      } else if ((s = NuStrIStr(args[i], "opponent")) != 0) {
        opponent = Unk0044c930(sys, s + 9);
      } else if (NuStrICmp(args[i], "button=ACTION") == 0) {
      } else if (NuStrICmp(args[i], "button=SPECIAL") == 0) {
        move_flags |= 0x200;
      } else if (NuStrICmp(args[i], "AIFORCEOVERRIDE") == 0) {
        move_flags |= 0x100;
      }
    }
    if (opponent != 0 && obj->b9db != g_unk0096052c) {
      i32 move = SpecialMove_Check(obj, opponent, move_flags, -1);
      if (move != -1)
        SpecialMove_Start(obj, opponent, move, 1);
    }
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x00967a14
extern i32 turret_gizmotype_id;

struct GIZTURRET_s {
  u8 pad0[0xe8];
  GameObject_s *controller; // 0xe8
};

// FUNCTION: LEGOBATMAN 0x0046c700
i32 Action_SetLastAttacker(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time) {
  GameObject_s *attacker = NULL;
  GameObject_s *victim = NULL;
  i32 i = 0;
  if (flags != 0) {
    if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL)
      victim = packet->pd0->obj;
    for (; i < argc; i++) {
      char *value = NuStrIStr(args[i], "victim=");
      if (value != NULL) {
        victim = GetNamedGameObjectInl(sys, value + 7);
      } else if (NuStrICmp(args[i], "attacker=opponent") == 0) {
        if (packet != NULL && packet->pe4 != NULL)
          attacker = packet->pe4->obj;
      } else if ((value = NuStrIStr(args[i], "attacker=")) != NULL) {
        attacker = GetNamedGameObjectInl(sys, value + 9);
      } else if (NuStrICmp(args[i], "attacker=player") == 0) {
        attacker = (*(Unk_AIPacketObj **)((u8 *)sys + 0x1698))->obj;
      }
    }
    if (victim != NULL && attacker != NULL)
      victim->last_attacker = attacker;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046c880
i32 Action_LinkTurretToController(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time) {
  GIZTURRET_s *turret = NULL;
  GameObject_s *controller = NULL;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *value = NuStrIStr(args[i], "turret=");
      if (value != NULL) {
        GIZMO_s *gizmo = GizmoFindByName(g_unk00960894->gizmoSys2b0c,
                                         turret_gizmotype_id, value + 7);
        if (gizmo != NULL && gizmo->object != NULL)
          turret = (GIZTURRET_s *)gizmo->object;
      } else if ((value = NuStrIStr(args[i], "controller=")) != NULL) {
        controller = GetNamedGameObjectInl(sys, value + 11);
      }
    }
    if (turret != NULL)
      turret->controller = controller;
  }
  return 1;
}

void TakeOverGameObject(GameObject_s *obj, GameObject_s *target, i32 a, i32 b);

// FUNCTION: LEGOBATMAN 0x0046c990
i32 Action_TakeOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                    AIPACKET_s *packet, char **args, int argc, int flags,
                    f32 time) {
  i32 release = 0;
  GameObject_s *obj = NULL;
  GameObject_s *target = NULL;
  if (flags == 0)
    return 1;
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
    obj = packet->pd0->obj;
    target = obj->takeover_target;
  }
  for (i32 i = 0; i < argc; i++) {
    char *value = NuStrIStr(args[i], "character=");
    if (value != NULL) {
      obj = GetNamedGameObjectInl(sys, value + 10);
    } else if ((value = NuStrIStr(args[i], "player=")) != NULL) {
      i32 n = (i32)AIParamToFloat(process, value + 7) - 1;
      if ((u32)n <= 1)
        obj = Player[n];
    } else if ((value = NuStrIStr(args[i], "target=")) != NULL) {
      target = GetNamedGameObjectInl(sys, value + 7);
    } else if (NuStrIStr(args[i], "last") != NULL) {
      target = obj->last_takeover;
    } else if (NuStrIStr(args[i], "Opponent") != NULL) {
      if (packet->pe4 != NULL)
        target = packet->pe4->obj;
    } else if (NuStrIStr(args[i], "release") != NULL) {
      release = 1;
    }
  }
  if (obj != NULL) {
    if (target != NULL && !release) {
      if ((target->p54->model_flags & 0x40000000) &&
          (target->b9db == 0x17 || target->b9db == 0x3e))
        return 0;
      if (target->p1158 == NULL && (target->p54->p24->flags13c & 0x40) &&
          !(obj->p54->model_flags & 0x10)) {
        if (!(target->flags1fc & 0x1000))
          return 0;
        TakeOverGameObject(obj, target, 1, 0);
        return 1;
      }
    } else if (release) {
      ReleaseTakeOver(obj, 0);
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046cc10
i32 Action_ReleaseTakeOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time) {
  GameObject_s *obj = 0;
  if (flags != 0) {
    if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
      obj = packet->pd0->obj;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character=");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
    }
    if (obj != 0 && obj->p1158 != 0)
      ReleaseTakeOver(obj, 0);
  }
  return 1;
}

void FollowAPIObject(Unk_AIPacketObj *api, void *target_, u8 flags,
                     f32 movement_parameter);

// FUNCTION: LEGOBATMAN 0x00468ce0
i32 Action_FollowCharacter(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time) {
  if (packet == 0)
    return 1;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (AIActionParseSpeedFn != 0 &&
          AIActionParseSpeedFn(args[i], &packet->goal_speed_mode) != 0)
        continue;
      char *s = NuStrIStr(args[i], "character=");
      if (s != 0)
        process->action_data_3 = GetNamedGameObjectInl(sys, s + 10);
      else if (NuStrICmp(args[i], "ignore_radius") == 0)
        process->action_data_1 |= 2;
      else if (NuStrICmp(args[i], "can_go_off_path") == 0)
        process->action_data_1 |= 1;
      else if (NuStrICmp(args[i], "Opponent") == 0)
        process->action_data_3 = packet->pe4;
      else if (NuStrICmp(args[i], "TakeOverTarget") == 0)
        process->action_data_3 = packet->pd0->obj->takeover_target;
      else
        packet->movement_param = AIParamToFloat(process, args[i]);
    }
  }
  void *target = process->action_data_3;
  if (target != 0)
    FollowAPIObject(packet->pd0, target, process->action_data_1,
                    packet->movement_param);
  return 0;
}

struct AIPATHNODE_s {
  char *name;  // 0x00
  nuvec_s pos; // 0x04
  u8 pad10[0x2a - 0x10];
  u8 on_platform; // 0x2a
  u8 pad2b[0x40 - 0x2b];
  nuhspecial_s platform; // 0x40
  nuvec_s platform_pos;  // 0x4c, pos in the platform's space
  u8 pad58[0x5c - 0x58];
};

AIPATHNODE_s *AIPathFindNode(AISYS_s *sys, AIPATH_s *path, char *name);
void AIPathNodeBeenMoved(AISYS_s *sys, AIPATH_s *path, AIPATHNODE_s *node);

// FUNCTION: LEGOBATMAN 0x00470840
i32 Action_MoveNode(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                    AIPACKET_s *packet, char **args, int argc, int flags,
                    f32 time) {
  f32 x = 1000000000.0f;
  f32 y = 1000000000.0f;
  f32 z = 1000000000.0f;
  AIPATHNODE_s *node = 0;
  if (flags != 0) {
    AssignLocatorAISys_s *ai = (AssignLocatorAISys_s *)sys;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "node=");
      if (s != 0)
        node = AIPathFindNode(sys, ai->path_sys->active_path, s + 5);
      else if ((s = NuStrIStr(args[i], "x=")) != 0)
        x = AIParamToFloat(process, s + 2);
      else if ((s = NuStrIStr(args[i], "y=")) != 0)
        y = AIParamToFloat(process, s + 2);
      else if ((s = NuStrIStr(args[i], "z=")) != 0)
        z = AIParamToFloat(process, s + 2);
    }
    if (node != 0) {
      if (x != 1000000000.0)
        node->pos.x = x;
      if (y != 1000000000.0)
        node->pos.y = y;
      if (z != 1000000000.0)
        node->pos.z = z;
      AIPathNodeBeenMoved(sys, ai->path_sys->active_path, node);
    }
  }
  return 1;
}

void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

struct nugspline_s *NuSplineFind(nugscn_s *scene, char *name);
int NuSplineFindAllBeg(nugscn_s *scene, char *name,
                       struct nugspline_s **results, int max);

// GLOBAL: LEGOBATMAN 0x009c61c8
extern struct nugspline_s *script_spline_selected;

// FUNCTION: LEGOBATMAN 0x0045c570
i32 Action_SelectRandomSpline(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  i32 index;
  struct nugspline_s *splines[32];
  struct nugspline_s *unused_splines[32];
  i32 count = 0;
  i32 unused = 0;
  char *value;
  struct nugspline_s *spline;
  GameObject_s *object;
  i32 unused_count = 0;
  if (flags) {
    script_spline_selected = NULL;
    for (index = 0; index < argc; ++index) {
      value = NuStrIStr(args[index], "splines=");
      if (value != NULL) {
        count += NuSplineFindAllBeg(g_unk00960894->scn140, value + 8,
                                    &splines[count], 32 - count);
      } else if ((value = NuStrIStr(args[index], "spline=")) != NULL) {
        spline = NuSplineFind(g_unk00960894->scn140, value + 7);
        if (spline != NULL && count < 32) {
          splines[count++] = spline;
        }
      } else if (NuStrIStr(args[index], "unused") != NULL) {
        unused = 1;
      }
    }
    if (count != 0) {
      if (unused) {
        object = Obj;
        for (index = 0; index < HIGHGAMEOBJECT; ++index, ++object) {
          if ((object->flags1fc & 1) && (object->flags1fc & 0x1000) &&
              object->b257 == 0 && object->movement_spline != NULL) {
            ((struct nugspline_s *)object->movement_spline)->length |= 0x8000;
          }
        }
        for (index = 0; index < count; ++index) {
          if (!(splines[index]->length & 0x8000)) {
            unused_splines[unused_count++] = splines[index];
          }
        }
        object = Obj;
        for (index = 0; index < HIGHGAMEOBJECT; ++index, ++object) {
          if ((object->flags1fc & 1) && (object->flags1fc & 0x1000) &&
              object->b257 == 0 && object->movement_spline != NULL) {
            ((struct nugspline_s *)object->movement_spline)->length &= 0x7fff;
          }
        }
        if (unused_count != 0) {
          script_spline_selected =
              unused_splines[qrand() / (0xffff / unused_count + 1)];
        }
      } else {
        script_spline_selected = splines[qrand() / (0xffff / count + 1)];
      }
    }
  }
  return 1;
}

struct SPLINEPOS_s {
  struct nugspline_s *spline; // 0x00
  i16 segment;                // 0x04
  i8 looping;                 // 0x06
  u8 finished;                // 0x07
  f32 distance;               // 0x08
  f32 segment_length;         // 0x0c
  nuvec_s position;           // 0x10
  f32 along;                  // 0x1c
};

// GameObject_s fields that Action_CreateSplineCreatures sets.
struct SplineCreature_s {
  u8 pad0[0x58];
  u16 movement_facing_angle; // 0x58
  u16 facing_angle;          // 0x5a
  nuvec_s position;          // 0x5c
  u8 pad68[0x80 - 0x68];
  nuvec_s collision_position; // 0x80
  nuvec_s start_position;     // 0x8c
  nuvec_s initial_position;   // 0x98
  u8 pada4[0x1b4 - 0xa4];
  nuvec_s last_safe_position; // 0x1b4
  u8 pad1c0[0x244 - 0x1c0];
  u16 pitch_angle;    // 0x244
  u16 movement_angle; // 0x246
  u8 pad248[0x137c - 0x248];
  SPLINEPOS_s movement_spline_position; // 0x137c
  nuvec_s movement_spline_offset;       // 0x139c
  u8 pad13a8[0x1608 - 0x13a8];
  nuvec_s ai_update_position; // 0x1608
};

void Unk005b0510(nuvec_s *origin, SPLINEPOS_s *result,
                 struct nugspline_s *spline, i32 looping, i16 first_point,
                 i16 last_point);
void MoveSplinePosition(SPLINEPOS_s *position, f32 distance);
void PointAlongSpline(struct nugspline_s *spline, f32 along, nuvec_s *position,
                      u16 *angle, u16 *pitch, i32 looping);
void GameObjectOrigin(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x0045c810
i32 Action_CreateSplineCreatures(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time) {
  u16 angle;
  u16 pitch;
  i32 min_group_size = -1;
  i32 max_group_size = -1;
  i32 group_size = 1;
  i32 model_count = 0;
  i32 use_selected = 0;
  i32 looping = 0;
  i32 relative_to_player = 0;
  char script_name[64] = "default";
  f32 distance = 0.0f;
  f32 min_distance = 1000000000.0f;
  GameObject_s *rider = NULL;
  f32 max_distance = 1000000000.0f;
  i32 spline_count = 0;
  i32 creature_set = 0;
  AILOCATOR_s *relative_locator = NULL;
  nuvec_s spline_offset = {0.0f, 0.0f, 0.0f};
  i32 i;
  struct nugspline_s *spline;
  i16 model;
  i16 models[10];
  struct nugspline_s *splines[32];
  SPLINEPOS_s spline_position;
  nuvec_s position;
  nuvec_s offset;
  i16 start;
  i16 end;
  if (flags) {
    for (i = 0; i < argc; i++) {
      char *value = NuStrIStr(args[i], "mingroupsize");
      if (value != NULL) {
        min_group_size = (i32)AIParamToFloat(process, value + 13);
      } else if ((value = NuStrIStr(args[i], "maxgroupsize")) != NULL) {
        max_group_size = (i32)AIParamToFloat(process, value + 13);
      } else if ((value = NuStrIStr(args[i], "groupsize")) != NULL) {
        group_size = (i32)AIParamToFloat(process, value + 10);
      } else if ((value = NuStrIStr(args[i], "type")) != NULL) {
        if (g_unk00ad68ec != NULL && g_unk00ad68fc != NULL) {
          u16 type = g_unk00ad68ec(value + 5);
          if (type != 0xff) {
            i16 id = ((i32 (*)(u8))g_unk00ad68fc)(type);
            if (id != -1 && model_count < 10)
              models[model_count++] = id;
          }
        }
      } else if ((value = NuStrIStr(args[i], "script")) != NULL) {
        NuStrCpy(script_name, value + 7);
      } else if ((value = NuStrIStr(args[i], "mindistance")) != NULL) {
        min_distance = AIParamToFloat(process, value + 12);
      } else if ((value = NuStrIStr(args[i], "maxdistance")) != NULL) {
        max_distance = AIParamToFloat(process, value + 12);
      } else if ((value = NuStrIStr(args[i], "distance")) != NULL) {
        distance = AIParamToFloat(process, value + 9);
      } else if (script_spline_selected != NULL &&
                 NuStrICmp("use_selected_spline", args[i]) == 0) {
        use_selected = 1;
      } else if ((value = NuStrIStr(args[i], "splines=")) != NULL) {
        spline_count +=
            NuSplineFindAllBeg(g_unk00960894->scn140, value + 8,
                               &splines[spline_count], 32 - spline_count);
      } else if (NuStrIStr(args[i], "spline=myspline") != NULL) {
        if (process->unknown_ac != NULL)
          splines[spline_count++] = (struct nugspline_s *)process->unknown_ac;
      } else if ((value = NuStrIStr(args[i], "spline=")) != NULL) {
        struct nugspline_s *found =
            NuSplineFind(g_unk00960894->scn140, value + 7);
        if (found != NULL && spline_count < 32)
          splines[spline_count++] = found;
      } else if ((value = NuStrIStr(args[i], "x_offset=")) != NULL) {
        spline_offset.x = AIParamToFloat(process, value + 9);
      } else if ((value = NuStrIStr(args[i], "y_offset=")) != NULL) {
        spline_offset.y = AIParamToFloat(process, value + 9);
      } else if ((value = NuStrIStr(args[i], "z_offset=")) != NULL) {
        spline_offset.z = AIParamToFloat(process, value + 9);
      } else if (NuStrICmp(args[i], "looping") == 0) {
        looping = 1;
      } else if (NuStrIStr(args[i], "addtoset=myset") != NULL) {
        creature_set = process->creature_set;
      } else if ((value = NuStrIStr(args[i], "addtoset=")) != NULL) {
        creature_set = (i32)AIParamToFloat(process, value + 9);
      } else if (NuStrICmp(args[i], "relative_to_player") == 0) {
        relative_to_player = 1;
      } else if ((value = NuStrIStr(args[i], "relative_to_locator=")) != NULL) {
        relative_locator = AIPathFindLocator(sys, value + 20);
      } else if (NuStrIStr(args[i], "ridden_by=myself") != NULL) {
        if (packet != NULL && packet->pd0 != NULL)
          rider = packet->pd0->obj;
      } else if ((value = NuStrIStr(args[i], "ridden_by=")) != NULL) {
        rider = GetNamedGameObject(sys, value + 10);
      }
    }
    if (min_group_size >= 0 && max_group_size > min_group_size)
      group_size =
          NuRand(NULL) % (max_group_size + 1 - min_group_size) + min_group_size;
    if (min_distance != 1000000000.0 && max_distance != 1000000000.0) {
      f32 fraction = NuRandFloat();
      distance = (1.0f - fraction) * min_distance + fraction * max_distance;
    }
    if ((use_selected != 0 || spline_count != 0) && model_count != 0 &&
        group_size > 0) {
      spline = use_selected ? script_spline_selected
                            : splines[qrand() / (0xffff / spline_count + 1)];
      model = models[NuRand(NULL) % model_count];
      for (i = 0; i < group_size; i++) {
        SplineCreature_s *object = (SplineCreature_s *)AddDynamicCreature(
            model, NULL, 0, script_name, NULL, NULL, 0, spline, &spline_offset,
            looping, creature_set, NULL);
        if (object == NULL)
          continue;
        if (relative_to_player || relative_locator != NULL) {
          start = -1;
          end = -1;
          if (relative_to_player) {
            Unk005b0510(&player->v80, &spline_position, spline, looping, start,
                        end);
            object->movement_spline_position = spline_position;
          } else if (relative_locator != NULL) {
            Unk005b0510((nuvec_s *)((u8 *)relative_locator + 0x10),
                        &spline_position, spline, looping, start, end);
            object->movement_spline_position = spline_position;
          }
        }
        if (distance != 0.0f) {
          MoveSplinePosition(&object->movement_spline_position, distance);
          PointAlongSpline(object->movement_spline_position.spline,
                           object->movement_spline_position.along, &position,
                           &angle, &pitch,
                           object->movement_spline_position.looping);
          object->facing_angle = angle;
          object->movement_facing_angle = angle;
          object->movement_angle = angle;
          object->pitch_angle = -pitch;
          if (object->movement_spline_offset.x != 0.0f ||
              object->movement_spline_offset.y != 0.0f ||
              object->movement_spline_offset.z != 0.0f) {
            NuVecRotateX(&offset, &object->movement_spline_offset,
                         object->pitch_angle);
            NuVecRotateY(&offset, &offset, object->movement_angle);
            NuVecAdd(&position, &position, &offset);
          }
          object->position = position;
          object->initial_position = position;
          object->collision_position = position;
          plr_lastpos = position;
          object->start_position = plr_lastpos;
          GameObjectOrigin((GameObject_s *)object);
          object->last_safe_position = object->position;
          object->ai_update_position = object->position;
        }
        if (rider != NULL)
          TakeOverGameObject(rider, (GameObject_s *)object, 0, 1);
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045d330
i32 Action_SetCurrentSpeed(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time) {
  f32 speed = 0.0f;
  i32 mode = -1;
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  if (flags == 0)
    return 1;
  for (i32 i = 0; i < argc; i++) {
    char *s = NuStrIStr(args[i], "character=");
    if (s != 0)
      obj = GetNamedGameObjectInl(sys, s + 10);
    else if (NuStrICmp("speed=TIPTOE", args[i]) == 0)
      mode = 2;
    else if (NuStrICmp("speed=WALK", args[i]) == 0)
      mode = 1;
    else if (NuStrICmp("speed=RUN", args[i]) == 0)
      mode = 0;
    else
      speed = AIParamToFloat(process, args[i]);
  }
  if (obj != 0) {
    if (mode == 2) {
      speed = obj->p54->p24->tiptoe_speed;
    } else if (mode == 1) {
      speed = obj->p54->p24->walk_speed;
    } else if (mode == 0) {
      speed = obj->p54->p24->run_speed;
      obj->f1254 = 1.0f;
    }
    obj->velocity.x = 0.0f;
    obj->velocity.y = 0.0f;
    obj->velocity.z = speed;
    NuVecRotateY(&obj->velocity, &obj->velocity, obj->yaw58);
  }
  return 1;
}

nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *special);
void NuSpecialSetDrawPos(nuhspecial_s *special, nuvec_s *pos);

// FUNCTION: LEGOBATMAN 0x004606e0
i32 Action_SpecialObjSetPos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  nuvec_s pos;
  pos.x = 1000000000.0f;
  pos.y = 1000000000.0f;
  pos.z = 1000000000.0f;
  if (flags != 0) {
    nuhspecial_s special;
    memset(&special, 0, sizeof(special));
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name");
      if (s != 0)
        NuSpecialFind(g_unk00960894->scn140, &special, s + 5, 1);
      else if ((s = NuStrIStr(args[i], "x=")) != 0)
        pos.x = AIParamToFloat(process, s + 2);
      else if ((s = NuStrIStr(args[i], "y=")) != 0)
        pos.y = AIParamToFloat(process, s + 2);
      else if ((s = NuStrIStr(args[i], "z=")) != 0)
        pos.z = AIParamToFloat(process, s + 2);
    }
    if (NuSpecialExistsFn(&special) != 0) {
      nuvec_s *cur = NuSpecialGetDrawPos(&special);
      if (cur != 0) {
        if (pos.x == 1000000000.0)
          pos.x = cur->x;
        if (pos.y == 1000000000.0)
          pos.y = cur->y;
        if (pos.z == 1000000000.0)
          pos.z = cur->z;
        NuSpecialSetDrawPos(&special, &pos);
      }
    }
  }
  return 1;
}

AIPATH_s *AISysFindPath(AISYS_s *sys, char *name);
numtx_s *NuSpecialGetMtx(nuhspecial_s *special);
void NuVecInvMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);

// FUNCTION: LEGOBATMAN 0x00472640
i32 Action_AttachNodeToPlatform(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  char *node_name = 0;
  char *path_name = 0;
  char *platform_name = 0;
  AIPATH_s *path = 0;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  nuhspecial_s special;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "node");
      if (s != 0) {
        node_name = s + NuStrLen("node") + 1;
      } else if ((s = NuStrIStr(args[i], "path")) != 0) {
        path_name = s + NuStrLen("path") + 1;
      } else if ((s = NuStrIStr(args[i], "platform")) != 0) {
        platform_name = s + NuStrLen("platform") + 1;
      }
    }
    if (path_name != 0)
      path = AISysFindPath(sys, path_name);
    if (node_name != 0) {
      AIPATHNODE_s *node = AIPathFindNode(sys, path, node_name);
      if (node != 0) {
        NuSpecialFind(world->scn140, &special, platform_name, 0);
        if (NuSpecialExistsFn(&special) != 0) {
          node->platform = special;
          node->on_platform = 1;
          NuVecInvMtxTransform(&node->platform_pos, &node->pos,
                               NuSpecialGetMtx(&special));
        } else {
          memset(&node->platform, 0, sizeof(node->platform));
          node->on_platform = 0;
        }
      }
    }
  }
  return 1;
}

void GizmoSetVisibility(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 visible, i32 a);

// FUNCTION: LEGOBATMAN 0x0046ff80
i32 Action_GizmoSetVisibility(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  GIZMO_s *gizmo = 0;
  i32 visible = 1;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name=");
      if (s != 0) {
        s += NuStrLen("name=");
        gizmo = GizmoFindByName(g_unk00960894->gizmoSys2b0c, -1, s);
      } else if (NuStrICmp(args[i], "FALSE") == 0) {
        visible = 0;
      }
    }
    if (gizmo != 0)
      GizmoSetVisibility(g_unk00960894->gizmoSys2b0c, gizmo, visible, 1);
  }
  return 1;
}

struct PLAYERITEMTYPE_s {
  u8 pad0[0x40];
  f32 f40; // 0x40
};

i16 PlayerItemType_FindIXFromName(char *name);
PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);
PLAYERITEM_s *PlayerItems_AddItem(GameObject_s *obj, PLAYERITEMTYPE_s *type,
                                  GIZMOBLOWUP_s *blowup, i32 held, i32 current,
                                  i32 def, f32 f);

// FUNCTION: LEGOBATMAN 0x00470fd0
i32 Action_AddItem(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                   char **args, int argc, int flags, f32 time) {
  i32 set_current = 1;
  i32 set_default = 1;
  i32 set_held = 1;
  GameObject_s *obj = 0;
  PLAYERITEMTYPE_s *type = 0;
  if (flags != 0) {
    if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
      obj = packet->pd0->obj;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        char *s = NuStrIStr(args[i], "character=");
        if (s != 0)
          obj = GetNamedGameObjectInl(sys, s + 10);
        else if (NuStrICmp(args[i], "set_as_current_item=FALSE") == 0)
          set_current = 0;
        else if (NuStrICmp(args[i], "set_as_default_item=FALSE") == 0)
          set_default = 0;
        else if (NuStrICmp(args[i], "set_item_as_held=FALSE") == 0)
          set_held = 0;
        else if ((s = NuStrIStr(args[i], "item=")) != 0)
          type =
              PlayerItemType_FindFromIx(PlayerItemType_FindIXFromName(s + 5));
      }
    }
    if (obj != 0 && type != 0) {
      NULISTHDR *items = (NULISTHDR *)((u8 *)obj + 0xb18);
      PLAYERITEM_s *item;
      for (item = (PLAYERITEM_s *)NuListGetHead(items); item != 0;
           item = (PLAYERITEM_s *)NuListGetNext(items, &item->link)) {
        if (item->type == type) {
          if (set_default != 0)
            item->flags25 |= 1;
          return 1;
        }
      }
      item = PlayerItems_AddItem(obj, type, 0, set_held, set_current,
                                 set_default, type->f40);
      if (item != 0)
        item->flags25 |= 2;
    }
  }
  return 1;
}

struct GAMEMESSAGE_s;
typedef struct ADDGAMEMSG_s {
  char *text;       // 0x00
  void *position;   // 0x04
  void *target;     // 0x08
  f32 scale;        // 0x0c
  f32 target_scale; // 0x10
  u8 red;           // 0x14
  u8 green;         // 0x15
  u8 blue;          // 0x16
  u8 alpha;         // 0x17
  u32 flags;        // 0x18
  f32 duration;     // 0x1c
  f32 delay;        // 0x20
  u32 pad24;
  void *p28; // 0x28
  u32 pad2c[3];
  void (*end_fn)(GAMEMESSAGE_s *); // 0x38
  u32 pad3c[4];
  i8 player; // 0x4c
  u8 b4d;
  u8 b4e;
  u8 b4f;
} ADDGAMEMSG;

void *AddGameMsg(ADDGAMEMSG *message);
float NuFmod(float a, float b);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);

// GLOBAL: LEGOBATMAN 0x00960c98
extern ADDGAMEMSG AddGameMsg_Default;
// GLOBAL: LEGOBATMAN 0x00936e70
extern char *g_unk00936e70;
// GLOBAL: LEGOBATMAN 0x00a96020
extern f32 g_unk00a96020;
// GLOBAL: LEGOBATMAN 0x00a96028
extern f32 g_unk00a96028;
// GLOBAL: LEGOBATMAN 0x009c5830
extern i32 g_unk009c5830;

// STUB: LEGOBATMAN 0x004711e0
i32 Action_TagHint(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                   char **args, int argc, int first_time, f32 time) {
  i32 use_two_player = 0;
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 0;
  {
    GameObject_s *obj = packet->pd0->obj;
    if (first_time != 0) {
      process->action_data_4 = 1.0f;
      process->action_data_5 = 0.7f;
    }
    if (obj != 0) {
      if (FreePlay == 0) {
        g_unk009c5830 = 2;
        GameCam_Blend(0, 0.7f, 0.0f, 1);
      }
      if (argc != 0) {
        for (i32 i = 0; i < argc; i++) {
          char *s = NuStrIStr(args[i], "tagto=");
          if (s != 0 && FreePlay == 0) {
            GameObject_s *target = GetNamedGameObject(sys, s + 6);
            if (target != 0)
              ((u8 *)obj)[0x9ef] = target->b24c;
          }
          s = NuStrIStr(args[i], "area=");
          if (s != 0 && FreePlay == 0) {
            AIAREA_s *area = AISysFindArea(sys, s + 5);
            if (area != 0) {
              for (i32 j = 0; j < 8; j++) {
                GameObject_s *p = Player[j];
                if (p != 0 && (p->flags1fc & 0x80) == 0 &&
                    (area->owner != 0 ? (p->area_mask &
                                         ((unsigned __int64)1
                                          << (area - area->owner->areas))) != 0
                                      : 0)) {
                  ((u8 *)obj)[0x9ef] = p->b24c;
                  break;
                }
              }
            }
          }
          if (NuStrIStr(args[i], "use_in_two_player") != 0)
            use_two_player = 1;
          if (NuStrIStr(args[i], "dont_use_two_player_cam") != 0)
            g_unk009c5830 = 0;
        }
      }
      if (player != 0 && player2 != 0 && use_two_player == 0)
        return 0;
      {
        nuvec_s position = obj->upper_position;
        f32 amplitude = (f32)(obj->radius * (f64)0.05f);
        u8 id = obj->b259 & 7;
        u16 phase_base = (u16)(id << 13);
        position.x = NuSinApprox((u16)(i32)(NuFmod(g_unk00a96020, 1.5f) / 1.5 *
                                            65536.0) +
                                 phase_base) *
                         amplitude +
                     position.x;
        position.y = NuSinApprox((u16)(i32)(NuFmod(g_unk00a96020, 1.174f) /
                                            (f64)1.174f * 65536.0) +
                                 phase_base) *
                         (amplitude * 0.75) +
                     position.y;
        position.z = NuSinApprox((u16)(i32)(NuFmod(g_unk00a96020, 1.259f) /
                                            (f64)1.259f * 65536.0) +
                                 phase_base) *
                         amplitude +
                     position.z;
        char text[0x80];
        NuStrCpy(text, g_unk00936e70);
        ADDGAMEMSG message = AddGameMsg_Default;
        message.scale = process->action_data_5;
        message.text = text;
        message.position = &position;
        message.alpha =
            (u8)(i32)((NuSinApprox((u16)(i32)(NuFmod(g_unk00a96028, 0.5f) *
                                              2.0 * 65536.0)) *
                           24.0 +
                       104.0) *
                      process->action_data_4);
        message.flags = 0x1083;
        message.b4f = 4;
        AddGameMsg(&message);
      }
    }
  }
  return 0;
}

struct GoToLevelPathCnx_s {
  u8 pad0[0x28];
};

struct GoToLevelPathPath_s {
  u8 pad0[0x80];
  GoToLevelPathCnx_s *connections; // 0x80
};

struct GoToLevelPathNode_s {
  char *name;  // 0x00
  nuvec_s pos; // 0x04
  u8 pad10[0x14 - 0x10];
  f32 radius_sqr; // 0x14
  u8 pad18[0x2b - 0x18];
  u8 runtime_flags; // 0x2b
  u16 connection;   // 0x2c
};

f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
void AISysCharacterSetPathCnx(AIPACKET_s *packet, nuvec_s *pos,
                              GoToLevelPathCnx_s *cnx, i32 a);

// FUNCTION: LEGOBATMAN 0x004621e0
i32 Action_GoToLevelPath(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  if (packet == 0 || packet->pd0 == 0)
    return 1;
  if (flags != 0) {
    if (sys != 0 && packet->path_set != 0 && packet->path_node != 0) {
      SetPathAIPath_s *active = ((SetPathAISys_s *)sys)->path_sys->active_path;
      if ((SetPathAIPath_s *)packet->path_set != active) {
        AISysCharacterSetPath(packet, active);
        AISysGetCharacterPathPos(g_unk00960894->aiSys2bf8,
                                 (GameObject_s *)packet->pd0, packet, 0xff, 1);
      }
      return 1;
    }
  } else {
    GoToLevelPathNode_s *node = (GoToLevelPathNode_s *)process->action_data_3;
    if (node != 0) {
      nuvec_s d;
      f32 dist = NuVecXZDistSqr(&packet->pd0->pos5c, &node->pos, &d);
      if (dist < node->radius_sqr) {
        memset(&packet->path_set, 0, 0x1c);
        AISysCharacterSetPath(packet,
                              ((SetPathAISys_s *)sys)->path_sys->active_path);
        if ((node->runtime_flags & 1) != 0)
          AISysCharacterSetPathCnx(packet, &packet->pd0->pos5c,
                                   &((GoToLevelPathPath_s *)packet->path_set)
                                        ->connections[node->connection],
                                   0);
        return 1;
      }
      AIMoveInstruction(packet, &node->pos, 0.0f, &process->path_info, 1,
                        packet->movement_param);
    }
  }
  return 0;
}

struct GoOrigNode_s {
  u8 pad0[4];
  nuvec_s pos; // 0x04
  u8 pad10[0x14 - 0x10];
  f32 radius_sqr; // 0x14
  u8 pad18[0x2b - 0x18];
  u8 runtime_flags; // 0x2b
  u16 connection;   // 0x2c
  u8 pad2e[0x5c - 0x2e];
};

struct GoOrigCnx_s {
  u8 pad0[0x10];
  u8 node_index0; // 0x10
  u8 pad11;
  i16 rotation; // 0x12
  u8 pad14[0x1c - 0x14];
  f32 horizontal_distance; // 0x1c
  u8 pad20[0x28 - 0x20];
};

struct GoOrigPath_s {
  u8 pad0[0x10];
  u8 node_count; // 0x10
  u8 flags;      // 0x11
  u8 pad12[0x7c - 0x12];
  GoOrigNode_s *nodes;      // 0x7c
  GoOrigCnx_s *connections; // 0x80
};

struct GoOrigSysPathSys_s {
  u8 pad0[8];
  GoOrigPath_s *active_path; // 0x08
};

struct GoOrigSys_s {
  u8 pad0[0x21c];
  GoOrigSysPathSys_s *path_sys; // 0x21c
  u8 pad220[0x224 - 0x220];
  u8 *creatures; // 0x224
};

// FUNCTION: LEGOBATMAN 0x00462520
i32 Action_GoToOriginalPath(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  nuvec_s difference;
  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  GoOrigSys_s *gsys = (GoOrigSys_s *)sys;
  if (gsys == NULL || gsys->path_sys == NULL || !(obj->flags1f8 & 0x400) ||
      obj->b3c8 == 0xff)
    return 0;
  GoOrigPath_s *original_path =
      *(GoOrigPath_s **)(gsys->creatures + packet->origin_index * 0xa8 + 0x30);
  GoOrigPath_s *current_path = (GoOrigPath_s *)packet->path_set;
  if (flags != 0) {
    if (current_path == original_path)
      return 1;
    for (i32 i = 0; i < argc; i++) {
      if (AIActionParseSpeedFn != NULL)
        AIActionParseSpeedFn(args[i], &packet->goal_speed_mode);
    }
    current_path = (GoOrigPath_s *)packet->path_set;
    *(void **)((u8 *)packet + 0x180) = NULL;
    if (current_path == NULL)
      return 0;
    if (current_path != gsys->path_sys->active_path ||
        packet->path_node == NULL || (original_path->flags & 2) == 0)
      return 0;
    for (i32 n = 0; n < original_path->node_count; n++) {
      GoOrigNode_s *node = &original_path->nodes[n];
      if (node->runtime_flags & 1) {
        process->action_data_3 = node;
        AISysCharacterSetPath(packet, (SetPathAIPath_s *)packet->path_set);
        process->path_info.connection =
            (AIPATHCNX_s *)&gsys->path_sys->active_path
                ->connections[node->connection];
        *(u16 *)((u8 *)process + 0x92) |= 1;
        process->path_info.direction = 0;
        GoOrigCnx_s *cnx = (GoOrigCnx_s *)process->path_info.connection;
        GoOrigNode_s *target =
            &((GoOrigPath_s *)process->path_info.path)->nodes[cnx->node_index0];
        difference.x = node->pos.x - target->pos.x;
        difference.z = node->pos.z - target->pos.z;
        NuVecRotateY(&difference, &difference, -cnx->rotation);
        process->path_info.dist =
            difference.z /
            ((GoOrigCnx_s *)process->path_info.connection)->horizontal_distance;
        process->path_info.width = difference.x;
        AIMoveInstruction(packet, &node->pos, 0.0f, &process->path_info, 1,
                          packet->movement_param);
        return 0;
      }
    }
    return 1;
  }
  GoOrigNode_s *node = (GoOrigNode_s *)process->action_data_3;
  if (node == NULL)
    return 0;
  f32 distance = NuVecXZDistSqr(&packet->pd0->pos5c, &node->pos, &difference);
  if (distance < node->radius_sqr) {
    memset(&packet->path_set, 0, 0x1c);
    AISysCharacterSetPath(packet, (SetPathAIPath_s *)original_path);
    AISysCharacterSetPathCnx(packet, &packet->pd0->pos5c,
                             *(GoToLevelPathCnx_s **)((u8 *)packet + 0x1d4), 0);
    return 1;
  }
  AIMoveInstruction(packet, &node->pos, 0.0f, &process->path_info, 1,
                    packet->movement_param);
  return 0;
}

void Unk00448b20(i32 count);

// FUNCTION: LEGOBATMAN 0x0046f340
i32 Action_SetAO_AttackersPerRow(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time) {
  if (flags != 0) {
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        char *s = NuStrIStr(args[i], "num");
        if (s != 0)
          Unk00448b20((i32)AIParamToFloat(process, s + 4));
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00472370
i32 Action_IgnorePhobia(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time) {
  GameObject_s *obj = 0;
  i32 on = 1;
  i32 type = 0xff;
  if (flags != 0) {
    if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
      obj = packet->pd0->obj;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character=");
      if (s != 0) {
        obj = GetNamedGameObjectInl(sys, s + 10);
      } else if (NuStrICmp(args[i], "FALSE") == 0) {
        on = 0;
      } else if ((s = NuStrIStr(args[i], "type=")) != 0) {
        if (g_unk00ad68ec != 0 && g_unk00ad68fc != 0) {
          type = g_unk00ad68ec(s + 5);
          if (type != 0xff)
            type = g_unk00ad68fc(type);
        }
      }
    }
    if (type != 0xff) {
      GameObject_s *o = Obj;
      for (i32 j = 0; j < HIGHGAMEOBJECT; j++, o++) {
        if ((o->flags1fc & 1) != 0 && (o->flags1fc & 0x1000) != 0 &&
            o->type15b0 == type)
          o->ignore_phobia = on;
      }
    } else if (obj != 0) {
      obj->ignore_phobia = on;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004644c0
i32 Action_NotWithParty(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time) {
  GameObject_s *obj = 0;
  i32 on = 1;
  if (flags != 0) {
    if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
      obj = packet->pd0->obj;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character=");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
      else if (NuStrICmp(args[i], "FALSE") == 0)
        on = 0;
    }
    if (obj != 0)
      obj->not_with_party = on;
  }
  return 1;
}

void Unk00448af0(i32 count);

// FUNCTION: LEGOBATMAN 0x0046f2a0
i32 Action_SetAO_MaxAttackers(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  if (flags != 0) {
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        char *s = NuStrIStr(args[i], "max");
        if (s != 0)
          Unk00448af0((i32)AIParamToFloat(process, s + 4));
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045b990
i32 Action_DontPush(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                    AIPACKET_s *packet, char **args, int argc, int flags,
                    f32 time) {
  i32 on = 1;
  i32 count = 0;
  GameObject_s *obj = 0;
  i32 types[10];
  if (flags == 0)
    return 1;
  if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
    obj = packet->pd0->obj;
  for (i32 i = 0; i < argc; i++) {
    char *s = NuStrIStr(args[i], "type");
    if (s != 0) {
      if (g_unk00ad68ec != 0 && g_unk00ad68fc != 0) {
        i32 type = g_unk00ad68ec(s + 5);
        if (type != 0xff) {
          type = g_unk00ad68fc(type);
          if (type != -1 && count < 10)
            types[count++] = type;
        }
      }
    } else if ((s = NuStrIStr(args[i], "character=")) != 0) {
      obj = GetNamedGameObjectInl(sys, s + 10);
    } else if (NuStrICmp(args[i], "FALSE") == 0) {
      on = 0;
    }
  }
  if (count != 0) {
    GameObject_s *o = Obj;
    for (i32 j = 0; j < HIGHGAMEOBJECT; j++, o++) {
      if ((o->flags1fc & 1) != 0 && (o->flags1fc & 0x1000) != 0 &&
          (o->flags1f8 & 0x400) != 0) {
        for (i32 k = 0; k < count; k++) {
          if (o->type15b0 == types[k])
            o->dont_push = on;
        }
      }
    }
  } else if (obj != 0) {
    obj->dont_push = on;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00462cb0
i32 Action_CanTriggerObstacle(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  i32 blocked = 0;
  GIZOBSTACLE_s *obstacle = 0;
  if (flags != 0) {
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        char *s = NuStrIStr(args[i], "name=");
        if (s != 0) {
          GIZMO_s *gizmo = GizmoFindByName(g_unk00960894->gizmoSys2b0c,
                                           obstacle_gizmotype_id, s + 5);
          if (gizmo != 0)
            obstacle = (GIZOBSTACLE_s *)gizmo->object;
        } else if (NuStrICmp(args[i], "FALSE") == 0) {
          blocked = 1;
        }
      }
      if (obstacle != 0)
        obstacle->stay_shut = blocked;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046d4f0
i32 Action_IgnoreSlideTerrain(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  GameObject_s *obj = 0;
  i32 on = 1;
  if (flags != 0) {
    if (packet != 0 && packet->pd0 != 0)
      obj = packet->pd0->obj;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "FALSE") == 0) {
          on = 0;
        } else {
          char *s = NuStrIStr(args[i], "character=");
          if (s != 0)
            obj = GetNamedGameObjectInl(sys, s + 10);
        }
      }
    }
    if (obj != 0)
      obj->ignore_slide_terrain = on;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00455e60
i32 Action_DontTargetOthersOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char **args, int argc,
                                    int flags, f32 time) {
  i32 on = 1;
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
      else if (NuStrICmp("FALSE", args[i]) == 0)
        on = 0;
    }
    if (obj != 0)
      obj->dont_target_others_opponent = on;
  }
  return 1;
}

numtx_s *NuCameraGetMtx(void);
void SetHeadTarget(GameObject_s *obj, nuvec_s *target, i32 a, f32 b, f32 c,
                   f32 d);

// FUNCTION: LEGOBATMAN 0x00468190
i32 Action_FaceCamera(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char **args, int argc, int flags,
                      f32 time) {
  f32 min_time = 0.0f;
  f32 max_time = 0.0f;
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s;
      if (NuStrICmp("look_at_camera", args[i]) == 0)
        process->hold_special_button = 1;
      else if ((s = NuStrIStr(args[i], "mintime")) != 0)
        min_time = AIParamToFloatEx(packet, process, s + 8);
      else if ((s = NuStrIStr(args[i], "maxtime")) != 0)
        max_time = AIParamToFloatEx(packet, process, s + 8);
      else
        process->action_timer = AIParamToFloat(process, args[i]);
    }
    if (process->action_timer == 0.0f && max_time > min_time)
      process->action_timer = NuRandFloat() * (max_time - min_time) + min_time;
  }
  numtx_s *cam = NuCameraGetMtx();
  if (cam != 0) {
    packet->look_target = (nuvec_s *)&cam->m30;
    if (process->hold_special_button != 0)
      SetHeadTarget(obj, obj->look_target, 7, 1.0f, 0.0f, 0.0f);
  }
  if (process->action_timer > 0.0f) {
    process->action_timer -= time;
    if (process->action_timer <= 0.0f) {
      process->action_timer = 0.0f;
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004684e0
i32 Action_TurnToFaceOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  nuvec_s dir;
  nuvec_s fwd;
  nuvec_s tgt;
  if (packet == 0)
    return 1;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s;
      if ((s = NuStrIStr(args[i], "speed")) != 0) {
        process->action_data_4 = AIParamToFloatEx(packet, process, s + 6);
      } else if (NuStrICmp(args[i], "nearest_opponent") == 0) {
        process->action_data_1 = 1;
      } else if ((s = NuStrIStr(args[i], "turret")) != 0) {
        GIZMO_s *gizmo = GizmoFindByName(g_unk00960894->gizmoSys2b0c,
                                         turret_gizmotype_id, s + 7);
        if (gizmo != 0 && gizmo->object != 0)
          process->action_data_3 = gizmo->object;
      } else {
        process->action_timer = AIParamToFloatEx(packet, process, args[i]);
      }
    }
    if (process->action_timer == 0.0f)
      process->action_timer = 1.0f;
  }
  if (process->action_data_1 != 0) {
    tgt = packet->pd4->pos5c;
  } else if (process->action_data_3 != 0) {
    tgt = *(nuvec_s *)((u8 *)process->action_data_3 + 0x24);
  } else {
    if (packet->pe4 == 0)
      return 0;
    tgt = packet->pe4->pos5c;
  }
  dir.x = tgt.x - packet->pd0->pos5c.x;
  dir.z = tgt.z - packet->pd0->pos5c.z;
  dir.y = 0.0f;
  NuVecNorm(&dir, &dir);
  fwd.y = 0.0f;
  fwd.x = 0.0f;
  fwd.z = 1.0f;
  NuVecRotateY(&fwd, &fwd, *(u16 *)((u8 *)packet->pd0 + 0x246));
  NuVecNorm(&fwd, &fwd);
  if (fwd.x * dir.x + fwd.z * dir.z >= 0.95f)
    return 1;
  NuVecScale(&dir, &dir, process->action_data_4);
  process->action_pos.x = packet->pd0->pos5c.x + dir.x + fwd.x;
  process->action_pos.y = tgt.y;
  process->action_pos.z = packet->pd0->pos5c.z + dir.z + fwd.z;
  packet->look_target = &process->action_pos;
  if (process->action_timer > 0.0f) {
    process->action_timer -= time;
    if (process->action_timer <= 0.0f) {
      process->action_timer = 0.0f;
      return 1;
    }
  }
  return 0;
}

GIZOBSTACLE_s *GizObstacle_FindByName(struct GIZOBSTACLESYS_s *sys, char *name);

// FUNCTION: LEGOBATMAN 0x00463260
i32 Action_SetObstacleToEnd(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  GIZOBSTACLE_s *obstacle = 0;
  if (flags != 0) {
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        char *s = NuStrIStr(args[i], "name=");
        if (s != 0)
          obstacle =
              GizObstacle_FindByName(g_unk00960894->giz_obstacle_sys, s + 5);
      }
      if (obstacle != 0)
        GizObstacle_JumpToEnd(obstacle);
    }
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x00ab082c
extern u32 LEGO_AIPATHCNX_JUMP_NOW;
// GLOBAL: LEGOBATMAN 0x00ab0830
extern u32 LEGO_AIPATHCNX_DONT_JUMP_NOW;

u32 *AIPAthFindPathCnx(AISYS_s *sys, SetPathAIPath_s *path, char *from,
                       char *to, i32 *direction);

// FUNCTION: LEGOBATMAN 0x004657c0
i32 Action_SetPathCnxFlag(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  i32 direction;
  i32 both_ways = 0;
  i32 set = 1;
  char *from = 0;
  char *to = 0;
  u32 add = 0;
  u32 remove = 0;
  SetPathAISys_s *ai = (SetPathAISys_s *)sys;
  if (sys == 0 || ai->path_sys == 0 || ai->path_sys->path_count == 0 ||
      flags == 0)
    return 1;
  for (i32 i = 0; i < argc; i++) {
    char *s = NuStrIStr(args[i], "from");
    if (s != 0) {
      from = s + 5;
      continue;
    }
    s = NuStrIStr(args[i], "to");
    if (s != 0) {
      to = s + 3;
      continue;
    }
    u32 flag = AIPathCnxTypeFromName(args[i]);
    if (flag != 0) {
      add |= flag;
      if (flag == LEGO_AIPATHCNX_JUMP_NOW)
        remove |= LEGO_AIPATHCNX_DONT_JUMP_NOW;
      else if (flag == LEGO_AIPATHCNX_DONT_JUMP_NOW)
        remove |= LEGO_AIPATHCNX_JUMP_NOW;
      else if (flag == 0x20000000)
        both_ways = 1;
      continue;
    }
    if (NuStrICmp(args[i], "bothways") == 0)
      both_ways = 1;
    else if (NuStrICmp(args[i], "FALSE") == 0)
      set = 0;
  }
  if (from != 0 && to != 0) {
    u32 *cnx =
        AIPAthFindPathCnx(sys, ai->path_sys->active_path, from, to, &direction);
    if (cnx != 0) {
      if (set != 0) {
        cnx[direction] |= add;
        cnx[direction] &= ~remove;
      } else {
        cnx[direction] &= ~add;
      }
      if (both_ways != 0) {
        if (set != 0) {
          cnx[!direction] |= add;
          cnx[!direction] &= ~remove;
        } else {
          cnx[!direction] &= ~add;
        }
      }
    }
  }
  return 1;
}

void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis,
                    nuvec_s *source);

// FUNCTION: LEGOBATMAN 0x00460ca0
i32 Action_JudderGameCamera(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  f32 amount = 0.1f;
  i32 axis = 0;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s;
      if (NuStrIStr(args[i], "axis=x") != 0)
        axis = 0;
      else if (NuStrIStr(args[i], "axis=y") != 0)
        axis = 1;
      else if (NuStrIStr(args[i], "axis=z") != 0)
        axis = 2;
      else if ((s = NuStrIStr(args[i], "time")) != 0)
        amount = AIParamToFloat(process, s + 5);
    }
    if (axis == 2 && qrand() < 0x8000)
      amount = -amount;
    GameCam_Judder(g_unk0095f624, amount, axis, 0);
  }
  return 1;
}

struct SPECIALROUTE_s {
  u8 pad0[0x18];
  unsigned __int64 users;       // 0x18
  unsigned __int64 saved_users; // 0x20
};

// FUNCTION: LEGOBATMAN 0x00473e40
i32 Action_ChangeSpecialRoute(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  i32 index = 0;
  i32 clear = 0;
  i32 restore = 0;
  SPECIALROUTE_s *route = 0;
  if (argc > 0)
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "route_name=");
      if (s != 0) {
        s += NuStrLen("route_name=");
        route = (SPECIALROUTE_s *)Unk_FindEntryByName((Unk473da0Obj *)sys, s,
                                                      &index);
      } else if (NuStrIStr(args[i], "clear_users") != 0) {
        clear = 1;
      } else if (NuStrIStr(args[i], "restore_users") != 0) {
        restore = 1;
      }
    }
  if (route == 0)
    return 1;
  if (clear != 0) {
    route->users = 0;
    for (i32 j = 0; j < HIGHGAMEOBJECT; j++) {
      GameObject_s *o = &Obj[j];
      if ((o->flags1fc & 1) != 0 && (o->flags1fc & 0x1000) != 0) {
        o->p4->route_mask &= ~(1 << index);
        if (o->p4->route != 0xff && o->p4->route == index)
          o->p4->route = 0xff;
      }
    }
  } else if (restore != 0) {
    if ((route->saved_users & 0x8000000000000000) != 0)
      route->users = (unsigned __int64)-1;
    else
      route->users = route->saved_users;
    for (i32 j = 0; j < HIGHGAMEOBJECT; j++) {
      if ((Obj[j].flags1fc & 1) != 0 && (Obj[j].flags1fc & 0x1000) != 0)
        Obj[j].p4->route_mask |= 1 << index;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004719e0
i32 Action_SetCapability(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  GameObject_s *obj = 0;
  i32 on = 1;
  if (argc != 0) {
    if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
      obj = packet->pd0->obj;
    u32 caps = 0;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character");
      if (s != 0) {
        obj = GetNamedGameObjectInl(sys, s + 10);
      } else {
        u32 cap = AIPathCnxTypeFromName(args[i]);
        if (cap != 0)
          caps |= cap;
        else if (NuStrICmp(args[i], "FALSE") == 0)
          on = 0;
      }
    }
    if (obj != 0 && caps != 0) {
      if (on != 0)
        obj->capabilities |= caps;
      else
        obj->capabilities &= ~caps;
    }
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x00ab057c
extern APIDEBRISSYS_s *perm_debrissys;

i32 FindGameDebris(APIDEBRISSYS_s *debris_sys, char *name);
void AddFiniteShotDebrisEffect(i32 *handle, i32 effect, nuvec_s *position,
                               i32 count);

// FUNCTION: LEGOBATMAN 0x00460a30
i32 Action_AddDebris(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                     AIPACKET_s *packet, char **args, int argc, int flags,
                     f32 time) {
  i32 handle = -1;
  i32 type = 0x10;
  nuvec_s pos;
  pos.x = 1000000000.0f;
  pos.y = 1000000000.0f;
  pos.z = 1000000000.0f;
  GameObject_s *obj = 0;
  if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
    obj = packet->pd0->obj;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character=");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
      else if ((s = NuStrIStr(args[i], "x=")) != 0)
        pos.x = AIParamToFloat(process, s + 2);
      else if ((s = NuStrIStr(args[i], "y=")) != 0)
        pos.y = AIParamToFloat(process, s + 2);
      else if ((s = NuStrIStr(args[i], "z=")) != 0)
        pos.z = AIParamToFloat(process, s + 2);
      else if ((s = NuStrIStr(args[i], "type")) != 0)
        type = FindGameDebris(perm_debrissys, s + 5);
    }
    if (pos.x != 1000000000.0 && pos.y != 1000000000.0 &&
        pos.z != 1000000000.0) {
      AddFiniteShotDebrisEffect(
          &handle,
          ((APIDEBRISSYS_s *)g_unk00960894->p138)->entries[type].effect, &pos,
          1);
      return 1;
    }
    if (obj != 0)
      AddFiniteShotDebrisEffect(
          &handle,
          ((APIDEBRISSYS_s *)g_unk00960894->p138)->entries[type].effect,
          &obj->v80, 1);
  }
  return 1;
}

void Unk00504cf0(GameObject_s *obj, i32 type);

// FUNCTION: LEGOBATMAN 0x004752b0
i32 Action_FireSeed(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                    AIPACKET_s *packet, char **args, int argc, int flags,
                    f32 time) {
  i32 type = 0;
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  for (i32 i = 0; i < argc; i++) {
    if (NuStrICmp(args[i], "type=character") == 0)
      type = 0;
    else if (NuStrICmp(args[i], "type=buildit") == 0)
      type = 1;
  }
  Unk00504cf0(obj, type);
  return 1;
}

i32 ActionFromName(const char *name);
i16 FindAnimIX(struct Unk_GameObject54 *character, char *name);
void ResetAnimPacket(void *packet, i32 animation);
f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);

// FUNCTION: LEGOBATMAN 0x004628c0
i32 Action_ContextSetAnimation(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time) {
  i32 ncycles = 0;
  i32 infinite = 0;
  i16 anim = -1;
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "action=");
      if (s != 0)
        anim = ActionFromName(s + 7);
      else if ((s = NuStrIStr(args[i], "anim=")) != 0)
        anim = FindAnimIX(packet->pd0->character, s + 5);
      else if ((s = NuStrIStr(args[i], "ncycles=")) != 0)
        ncycles = (i32)AIParamToFloat(process, s + 8);
      else if (NuStrIStr(args[i], "infinite") != 0)
        infinite = 1;
      else if (NuStrIStr(args[i], "wait_until_finished") != 0)
        process->action_data_1 = 1;
    }
    if (anim != -1) {
      ResetAnimPacket((u8 *)obj + 8, anim);
      obj->b9db = 0x73;
      obj->s9d0 = anim;
      process->action_data_6 = anim;
      if (infinite != 0)
        obj->f98c = 1000000000.0f;
      else if (ncycles != 0)
        obj->f98c = AnimDuration(obj->type15b0, anim, 0.0f, 0.0f, 1) * ncycles;
      else
        obj->f98c = AnimDuration(obj->type15b0, anim, 0.0f, 0.0f, 1);
    }
  }
  if (process->action_data_1 != 0 && obj->b9db == 0x73 &&
      obj->s9d0 == process->action_data_6)
    return 0;
  return 1;
}

// GLOBAL: LEGOBATMAN 0x00941728
extern f32 ForceThrowGravity;
// GLOBAL: LEGOBATMAN 0x0094172c
extern f32 ForceThrowSpeed;
extern f32 FRAMETIME;

void MakeThrowVector(nuvec_s *out, nuvec_s *from, nuvec_s *to, nuvec_s *vel,
                     f32 speed, f32 gravity);
void NuMtxSetTranslation(numtx_s *m, nuvec_s *v);
void NewRumble(nupad_s *pad, f32 strength, i32 frames);

// FUNCTION: LEGOBATMAN 0x0045e830
i32 Action_AddPart(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                   char **args, int argc, int flags, f32 time) {
  if (flags != 0) {
    nuhspecial_s special;
    nuvec_s pos;
    memset(&special, 0, sizeof(special));
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name");
      if (s != 0)
        NuSpecialFind(g_unk00960894->scn140, &special, s + 5, 1);
      else if ((s = NuStrIStr(args[i], "x")) != 0)
        pos.x = AIParamToFloat(process, s + 2);
      else if ((s = NuStrIStr(args[i], "y")) != 0)
        pos.y = AIParamToFloat(process, s + 2);
      else if ((s = NuStrIStr(args[i], "z")) != 0)
        pos.z = AIParamToFloat(process, s + 2);
    }
    if (NuSpecialExistsFn(&special) != 0) {
      nuvec_s vel;
      numtx_s mtx;
      MakeThrowVector(&vel, &pos, &player->v80, &player->velocity,
                      ForceThrowSpeed, ForceThrowGravity);
      NuMtxSetTranslation(&mtx, &pos);
      ADDPART_s part = Default_ADDPART;
      part.f14 = 0.1f;
      part.f18 = 0.1f;
      part.gravity = ForceThrowGravity;
      part.time_step = FRAMETIME;
      part.matrix = &mtx;
      part.velocity = &vel;
      part.special = &special;
      part.flags = 0x29b;
      part.collide = PartCollide_3D;
      AddPart(&part);
      NewRumble(player->p112c->pad0, 0.5f, 0);
    }
  }
  return 1;
}

struct nugspline_s *NuSplineFind(nugscn_s *scene, char *name);
void InitSplinePosition(void *pos, struct nugspline_s *spline, f32 t,
                        i32 looping);

struct Unk0045bd40SplinePos {
  char pad0[0x20];
};

// FUNCTION: LEGOBATMAN 0x0045bd40
i32 Action_SetSpline(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                     AIPACKET_s *packet, char **args, int argc, int flags,
                     f32 time) {
  i32 index;
  GameObject_s *object;
  struct nugspline_s *spline;
  i32 looping;
  char *value;
  Unk0045bd40SplinePos *position;

  spline = 0;
  looping = 0;
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0) {
    return 1;
  }
  object = packet->pd0->obj;
  if (flags != 0) {
    for (index = 0; index < argc; ++index) {
      value = NuStrIStr(args[index], "spline=");
      if (value != 0) {
        spline = NuSplineFind(g_unk00960894->scn140, value + 7);
      } else if (NuStrICmp(args[index], "looping") == 0) {
        looping = 1;
      }
    }

    position = (Unk0045bd40SplinePos *)&object->movement_spline;
    memset(position, 0, sizeof(*position));
    if (spline != 0) {
      InitSplinePosition(position, spline, 0.0f, looping);
    }
  }
  return 1;
}

void PlayRepeatSfx(char *name, i32 sfx_id, f32 initial_delay, char play_count,
                   f32 repeat_delay, nuvec_s *pos);

// FUNCTION: LEGOBATMAN 0x00465ab0
i32 Action_PlaySfx(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                   char **args, int argc, int flags, f32 time) {
  f32 start_delay = 0.0f;
  f32 repeat_delay = 0.0f;
  nuvec_s pos;
  pos.x = 1000000000.0f;
  pos.y = 1000000000.0f;
  pos.z = 1000000000.0f;
  char play_count = 1;
  char *name = 0;
  nuvec_s *pos_ptr = 0;
  if (flags == 0)
    return 1;
  for (i32 i = 0; i < argc; i++) {
    char *s = NuStrIStr(args[i], "name=");
    if (s != 0)
      name = s + 5;
    else if ((s = NuStrIStr(args[i], "playcount=")) != 0)
      play_count = (char)AIParamToFloat(process, s + 10);
    else if ((s = NuStrIStr(args[i], "repdelay=")) != 0)
      repeat_delay = AIParamToFloat(process, s + 9);
    else if ((s = NuStrIStr(args[i], "startdelay=")) != 0)
      start_delay = AIParamToFloat(process, s + 11);
    else if ((s = NuStrIStr(args[i], "x=")) != 0)
      pos.x = AIParamToFloat(process, s + 2);
    else if ((s = NuStrIStr(args[i], "y=")) != 0)
      pos.y = AIParamToFloat(process, s + 2);
    else if ((s = NuStrIStr(args[i], "z=")) != 0)
      pos.z = AIParamToFloat(process, s + 2);
    else if ((s = NuStrIStr(args[i], "character_pos=")) != 0)
      pos_ptr = &Unk0044c930(sys, s + 14)->v80;
  }
  if (pos_ptr == 0 && pos.x != 1000000000.0 && pos.y != 1000000000.0 &&
      pos.z != 1000000000.0)
    pos_ptr = &pos;
  if (name != 0)
    PlayRepeatSfx(name, -1, start_delay, play_count, repeat_delay, pos_ptr);
  return 1;
}

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// FUNCTION: LEGOBATMAN 0x004688a0
i32 Action_SpinOnSpot(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char **args, int argc, int flags,
                      f32 time) {
  f32 min_time = 0.0f;
  f32 max_time = 0.0f;
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "mintime=");
      if (s != 0)
        min_time = AIParamToFloatEx(packet, process, s + 8);
      else if ((s = NuStrIStr(args[i], "maxtime=")) != 0)
        max_time = AIParamToFloatEx(packet, process, s + 8);
      else if ((s = NuStrIStr(args[i], "time=")) != 0)
        process->action_timer = AIParamToFloatEx(packet, process, s + 5);
      else if ((s = NuStrIStr(args[i], "rot_rate=")) != 0)
        process->action_data_4 =
            (f32)(i32)(AIParamToFloatEx(packet, process, s + 9) *
                       182.04444885253906);
    }
    if (min_time != max_time)
      process->action_timer = NuRandFloat() * (max_time - min_time) + min_time;
    process->action_data_6 = obj->u246;
  }
  process->action_data_6 += (i16)(process->action_data_4 * time);
  process->action_pos.x = 0.0f;
  process->action_pos.y = 0.0f;
  process->action_pos.z = 1.0f;
  NuVecRotateY(&process->action_pos, &process->action_pos,
               process->action_data_6);
  NuVecAdd(&process->action_pos, &process->action_pos, &obj->v80);
  packet->look_target = &process->action_pos;
  if (process->action_timer > 0.0f) {
    process->action_timer -= time;
    if (process->action_timer <= 0.0f) {
      process->action_timer = 0.0f;
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0045f740
i32 Action_SetHoverPhase(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  if (flags != 0) {
    process->action_data_1 = 1;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        process->action_data_1 = 0;
    }
  }
  if (process->action_data_1 != 0) {
    if (obj->b131c != 1) {
      *(u32 *)((u8 *)obj->p112c + 8) |= g_unk0095f728;
      return 0;
    }
  } else if (obj->b131c == 1) {
    *(u32 *)((u8 *)obj->p112c + 8) |= g_unk0095f728;
    return 0;
  }
  return 1;
}

i32 AISysSetLevelPath(AISYS_s *sys, char *name);

// FUNCTION: LEGOBATMAN 0x00460f70
i32 Action_SetLevelPath(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time) {
  char *name = 0;
  if (flags != 0 && ((SetPathAISys_s *)sys)->path_sys != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name");
      if (s != 0)
        name = s + 5;
    }
    if (AISysSetLevelPath(sys, name) != 0) {
      for (i32 i = 0; i < 8; i++) {
        GameObject_s *obj = Player[i];
        if (obj != 0 && (obj->flags1fc & 1) != 0 &&
            (obj->flags1fc & 0x1000) != 0) {
          AISysCharacterSetPath(obj->process290,
                                ((SetPathAISys_s *)sys)->path_sys->active_path);
          AISysGetCharacterPathPos(g_unk00960894->aiSys2bf8, obj,
                                   obj->process290, 0xff, obj->b24d);
        }
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004635e0
i32 Action_SnapWeaponOut(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  GameObject_s *obj = 0;
  i32 keep_out = -1;
  i32 on = 1;
  if (flags != 0) {
    if (packet != 0 && packet->pd0 != 0)
      obj = packet->pd0->obj;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        char *s = NuStrIStr(args[i], "character=");
        if (s != 0)
          obj = GetNamedGameObjectInl(sys, s + 10);
        else if ((s = NuStrIStr(args[i], "keep_out=")) != 0)
          keep_out = NuStrICmp(s + 9, "TRUE") == 0;
        else if (NuStrICmp(args[i], "FALSE") == 0)
          on = 0;
      }
    }
    if (obj != 0) {
      if (on != 0) {
        obj->flags130c |= 0x80000;
        obj->weapon_scale = 1.0f;
        if (keep_out != -1)
          obj->keep_weapon_out = keep_out;
      } else {
        obj->weapon_scale = 0.0f;
        obj->flags130c &= ~0x80000;
        obj->keep_weapon_out = 0;
      }
    }
  }
  return 1;
}

extern i32 g_unk0095fb5c; // techno gizmo type id
extern f32 g_unk009ca98c; // GameShadow probe height
// GLOBAL: LEGOBATMAN 0x0099e294
extern f32 ai_moveradius;
// GLOBAL: LEGOBATMAN 0x0095f73c
extern u32 g_unk0095f73c; // toggle-right pad bit

f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
void AISysGetPathPos2(AISYS_s *sys, nuvec_s *pos, AIPATHINFO *info,
                      nuvec_s *out, struct AIPATHSET_s *path, i32 a);
i32 GizTechno_CanUseTechno(GameObject_s *obj, TECHNO_s *techno);

// 0x254-byte trigger sets at WORLDINFO_s::ai_trigger_set_sys.
struct AITRIGGERSET_s {
  u8 pad0[4];
  GIZMO_s *triggers[11]; // 0x04
  u8 pad30[0x24c - 0x30];
  u8 trigger_count; // 0x24c
  u8 pad24d[0x250 - 0x24d];
  u16 flags; // 0x250
  u8 pad252[0x254 - 0x252];
};

// Per-trigger 0x44-byte records, based at (u8 *)set + index * 0x44.
struct AITRIGGERTARGET_s {
  u8 pad0[0x34];
  nuvec_s position; // 0x34
  u8 pad40[4];
  AIPATHINFO path; // 0x44
};

struct AITRIGGERSETSYS_s {
  AITRIGGERSET_s sets[32];
  i8 assigned_set[64];     // 0x4a80, by object index
  i8 assigned_trigger[64]; // 0x4ac0
};

struct SPINNER;
f32 GizSpinner_GetNearestTargetPoint(SPINNER *spinner, nuvec_s *origin,
                                     nuvec_s *position, nuvec_s *direction,
                                     i32 check_direction);
i32 Techno_CheckFlag(struct TechnoViewWorld *world,
                     struct TechnoViewTech *techno);
void UnkAIReset(struct UnkAIResetView *o);
void NuVecAddScale(nuvec_s *v, nuvec_s *v0, nuvec_s *v1, f32 k);
// GLOBAL: LEGOBATMAN 0x0095fe74
extern i32 spinner_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x00960048
extern i32 g_unk00960048; // lever gizmo type id
// GLOBAL: LEGOBATMAN 0x009604e0
extern i32 g_unk009604e0;
// GLOBAL: LEGOBATMAN 0x009604e4
extern i32 g_unk009604e4;
// GLOBAL: LEGOBATMAN 0x009604e8
extern i32 g_unk009604e8;

// STUB: LEGOBATMAN 0x00469510
i32 Action_HelpWithTriggers(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  AITRIGGERSETSYS_s *system;
  AITRIGGERSET_s *set;
  GameObject_s *object;
  i32 trigger_index;
  GIZMO_s *gizmo;
  nuvec_s *spinner_origin;
  nuvec_s offset;
  f32 dist;
  nuvec_s spinner_position;
  nuvec_s spinner_direction;
  if (g_unk00960894->ai_trigger_set_sys != NULL && packet != NULL &&
      packet->pd0 != NULL && packet->pd0->obj != NULL) {
    system = g_unk00960894->ai_trigger_set_sys;
    if (system->assigned_trigger[((GameObject_s *)packet->pd0)->b259] == -1)
      return 0;
    set = &g_unk00960894->ai_trigger_set_sys
               ->sets[g_unk00960894->ai_trigger_set_sys
                          ->assigned_set[((GameObject_s *)packet->pd0)->b259]];
    trigger_index = g_unk00960894->ai_trigger_set_sys
                        ->assigned_trigger[((GameObject_s *)packet->pd0)->b259];
    object = packet->pd0->obj;
    AITRIGGERTARGET_s *target =
        (AITRIGGERTARGET_s *)((u8 *)set + trigger_index * 0x44);
    gizmo = set->triggers[trigger_index];
    spinner_origin = NULL;
    if (gizmo->type_id == spinner_gizmotype_id) {
      SPINNER *spinner = (SPINNER *)gizmo->object;
      spinner_origin = &((GameObject_s *)packet->pd0)->v80;
      if (GizSpinner_GetNearestTargetPoint(spinner, spinner_origin,
                                           &spinner_position,
                                           &spinner_direction, 1) != -1.0f) {
        NuVecAddScale(&spinner_position, &spinner_position, &spinner_direction,
                      0.5f);
        AIMoveInstruction(packet, &spinner_position, 0.0f, &target->path, 1,
                          0.0f);
      } else if (GizSpinner_GetNearestTargetPoint(
                     spinner, spinner_origin, &spinner_position,
                     &spinner_direction, 0) != -1.0f) {
        NuVecAddScale(&spinner_position, &spinner_position, &spinner_direction,
                      0.5f);
        AIMoveInstruction(packet, &spinner_position, 0.0f, &target->path, 1,
                          0.0f);
      }
    } else if (gizmo->type_id == grapple_gizmotype_id) {
      void *grapple = gizmo->object;
      if (object->b9db != -1 &&
          (object->b9db == g_unk009604e0 || object->b9db == g_unk009604e4 ||
           object->b9db == g_unk009604e8) &&
          (void *)object->techno == grapple) {
        GameObject_s *found;
        i32 i;
        object->b15cc = 5;
        GameObjectSetCanUse(object, grapple, 1, 50, 0.0f);
        UnkAIReset((UnkAIResetView *)object);
        found = NULL;
        for (i = 0; i < 2; ++i) {
          if (found == NULL) {
            GameObject_s *other = Player[i];
            if (other != NULL && (other->b9db == 0x46 || other->b9db == 0x6b)) {
              i32 j;
              for (j = 0; j < set->trigger_count; ++j) {
                if (set->triggers[j] != NULL &&
                    set->triggers[j]->object == (void *)other->techno) {
                  found = other;
                  break;
                }
              }
            }
          }
        }
        if (found != NULL) {
          if (player->position.y > object->position.y + (f64)0.05f) {
            *((u8 *)object + 0x15be) = 1;
          } else if (player->position.y < object->position.y - (f64)0.05f) {
            *((u8 *)object + 0x15be) = 2;
          }
        }
        return 0;
      }
      GameObjectSetCanUse(object, grapple, 1, 50, 0.0f);
      AIMoveInstruction(packet, &target->position, 0.0f, &target->path, 1,
                        0.0f);
    } else {
      AIMoveInstruction(packet, &target->position, 0.0f, &target->path, 1,
                        0.0f);
    }
    gizmo = set->triggers[trigger_index];
    if (gizmo == NULL)
      return 0;
    if (gizmo->type_id == g_unk00960048) {
      if (*(void **)((u8 *)object->p50->p0c + 0x174) != NULL) {
        u8 *lever = (u8 *)gizmo->object;
        dist = NuVecXZDistSqr(&packet->pos14c, &target->position, &offset);
        if (dist < ai_moveradius * ai_moveradius) {
          packet->look_target = (nuvec_s *)(lever + 0x68);
          object->p112c->buttons8 |= g_unk0095f730;
          GameObjectSetCanUse(object, 0, 10, 2, 0.0f);
        }
      } else if (FreePlay != 0) {
        process->action_timer -= time;
        if (process->action_timer < 0.0f) {
          process->action_timer = 0.5f;
          object->p112c->buttons8 |= g_unk0095f73c;
        }
      }
    } else if (gizmo->type_id == spinner_gizmotype_id) {
      if (object->b24d != 0 && NuVecXZDistSqr(spinner_origin, &spinner_position,
                                              NULL) < packet->mover_height) {
        NuVecAddScale(&spinner_position, &spinner_position, &spinner_direction,
                      -0.5f);
        AIMoveInstruction(packet, &spinner_position, 0.0f, &target->path, 1,
                          0.0f);
        object->flags1414 |= 0x80000;
        *(f32 *)((u8 *)object + 0x1d8) = 0.0f;
      }
    } else if (gizmo->type_id == force_gizmotype_id) {
      GIZFORCE_s *force = (GIZFORCE_s *)gizmo->object;
      dist = NuVecXZDistSqr(&packet->pos14c, &target->position, &offset);
      if (dist < ai_moveradius * ai_moveradius) {
        packet->look_target = (nuvec_s *)((u8 *)force + 0x1c);
        object->p112c->flags5a |= 4;
        object->gizforce_target = force;
      }
    } else if (gizmo->type_id == grapple_gizmotype_id) {
      void *grapple = gizmo->object;
      if (process->action_data_1 != 0) {
        if (object->b9db == 0) {
          GameObjectSetCanUse(object, grapple, 1, 50, 0.0f);
          AIMoveInstruction(packet, (nuvec_s *)((u8 *)grapple + 0x24), 0.0f,
                            &target->path, 7, packet->movement_param);
        } else {
          process->action_data_1 = 1;
          if (object->b9db == 0x46 || object->b9db == 0x6b ||
              object->b9db == 0x6c || (void *)object->techno != grapple)
            process->action_data_1 = 0;
        }
        if (process->action_data_1 != 0)
          return 0;
      }
      dist = NuVecXZDistSqr(&packet->pos14c, &target->position, &offset);
      if (dist < ai_moveradius * ai_moveradius) {
        process->action_data_1 = 1;
        GameObjectSetCanUse(object, grapple, 1, 50, 0.0f);
        object->p112c->buttons8 |= g_unk0095f728;
      }
    } else if (gizmo->type_id == g_unk0095fb5c) {
      Techno_CheckFlag((TechnoViewWorld *)object,
                       (TechnoViewTech *)gizmo->object);
      if (*(void **)((u8 *)object->p50->p0c + 0x174) != NULL) {
        TECHNO_s *techno = (TECHNO_s *)set->triggers[trigger_index]->object;
        dist = NuVecXZDistSqr(&packet->pos14c, &target->position, &offset);
        if (dist < ai_moveradius * ai_moveradius) {
          packet->look_target = (nuvec_s *)((u8 *)techno + 0x50);
          GameObjectSetCanUse(object, techno, 2, 1, 0.0f);
        }
      } else if (FreePlay != 0) {
        process->action_timer -= time;
        if (process->action_timer < 0.0f) {
          process->action_timer = 0.5f;
          object->p112c->buttons8 |= g_unk0095f73c;
        }
      }
    }
  }
  return 0;
}

struct Unk00ad1080 {
  u8 unk0;
  u8 busy; // 0x01
  u8 pad2[0x10 - 2];
  GIZMOBLOWUP_s *blowup; // 0x10
  nuvec_s position;      // 0x14
};
Unk00ad1080 *SuperCarry_FindCoopCarryByObj(void *key);
i32 RotDiff(u16 current, u16 target);
struct CableTargetView;
// GLOBAL: LEGOBATMAN 0x00ab364c
extern CableTargetView *g_unk00ab364c;
// GLOBAL: LEGOBATMAN 0x0093b140
extern f32 g_unk0093b140;

// FUNCTION: LEGOBATMAN 0x00469d80
i32 FUN_00469d80(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet) {
  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL)
    return 0;
  u8 *obj = (u8 *)packet->pd0->obj;
  u8 *other = (u8 *)g_unk00ab364c;
  if (obj == other)
    other += 0x1648;
  Unk00ad1080 *carry = SuperCarry_FindCoopCarryByObj(other);
  if (carry == NULL)
    return 0;
  if (carry->busy != 0) {
    if (*(f32 *)(*(u8 **)(other + 0x112c) + 0x28) != 0.0f) {
      u16 angle = *(u16 *)(other + 0x246) + 0x8000;
      *(f32 *)(obj + 0x1440) =
          NuSinApprox(angle) *
          *(f32 *)(*(u8 **)(*(u8 **)(obj + 0x54) + 0x24) + 0xb0) * 0.5;
      *(f32 *)(obj + 0x1448) =
          NuSinApprox(angle + 0x4000) *
          *(f32 *)(*(u8 **)(*(u8 **)(obj + 0x54) + 0x24) + 0xb0) * 0.5;
    }
  } else {
    nuvec_s delta;
    NuVecSub(&delta, (nuvec_s *)(obj + 0x80), &carry->position);
    f32 distance = NuVecMagSqr(&delta);
    if (distance < g_unk0093b140) {
      if ((u16)RotDiff(*(u16 *)(obj + 0x58), *(u16 *)(other + 0x58) + 0x8000) >
          0x2d8) {
        *(u16 *)(obj + 0x5a) = *(u16 *)(other + 0x58) + 0x8000;
      } else {
        SuperCarry_Start((GameObject_s *)obj, carry->blowup, 0);
      }
    } else {
      AIMoveInstruction(packet, &carry->position, 0.0f, NULL, 7,
                        packet->movement_param);
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00469f60
i32 Action_UseTriggerSet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  GameObject_s *obj;
  AITRIGGERSET_s *set;
  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL ||
      sys == NULL || *(GameObject_s **)((u8 *)sys + 0x1698) == NULL)
    return 1;
  obj = packet->pd0->obj;
  if (flags != 0 && g_unk00960894->ai_trigger_set_sys != NULL) {
    for (i32 i = 0; i < argc; i++) {
      char *value = NuStrIStr(args[i], "set=");
      if (value != NULL) {
        i32 index = (i32)AIParamToFloat(process, value + 4);
        if ((u32)(index - 1) <= 31)
          process->action_data_3 =
              &((AITRIGGERSET_s *)g_unk00960894->ai_trigger_set_sys)[index - 1];
      }
    }
  }
  set = (AITRIGGERSET_s *)process->action_data_3;
  if (set != NULL) {
    obj->active_trigger_set = set;
    set->flags |= 2;
    Action_HelpWithTriggers(sys, process, packet, args, argc, flags, time);
  }
  return 0;
}

// GIZLEVER view for Action_PullLever.
struct Unk0046a0b0Lever {
  u8 pad0[0x40];
  nuvec_s floor_position; // 0x40
  u8 pad4c[0x68 - 0x4c];
  nuvec_s position; // 0x68
  u8 pad74[0x78 - 0x74];
  f32 pull_progress; // 0x78
  u8 pad7c[0x8e - 0x7c];
  u16 animation_frame; // 0x8e
  u8 pad90[0x94 - 0x90];
  u16 flags94; // 0x94
};

// FUNCTION: LEGOBATMAN 0x0046a0b0
i32 Action_PullLever(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                     AIPACKET_s *packet, char **args, int argc, int flags,
                     f32 time) {
  Unk0046a0b0Lever *lever;
  GameObject_s *object;
  i32 instant = 0;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *name = NuStrIStr(args[i], "lever=");
      if (name != NULL) {
        GIZMO_s *gizmo = GizmoFindByName(g_unk00960894->gizmoSys2b0c,
                                         g_unk00960048, name + 6);
        if (gizmo == NULL || gizmo->object == NULL) {
          continue;
        }
        Unk0046a0b0Lever *found = (Unk0046a0b0Lever *)gizmo->object;
        process->action_data_3 = found;
        if (found->flags94 & 2) {
          continue;
        }
        process->action_pos = found->floor_position;
        f32 h = GameShadow(0, &process->action_pos, g_unk009ca98c, -1);
        if (h != 2000000.0) {
          process->action_pos.y = h;
        }
        AISysGetPathPos2(sys, &process->action_pos, &process->path_info,
                         &process->action_pos, packet->path_set, 0xff);
      } else if (NuStrICmp(args[i], "instant") == 0) {
        instant = 1;
      }
    }
  }
  lever = (Unk0046a0b0Lever *)process->action_data_3;
  if (lever == NULL) {
    return 1;
  }
  if (instant != 0) {
    lever->flags94 |= 2;
    lever->animation_frame = 0x8000;
    lever->pull_progress = 0.6f;
    return 1;
  }
  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL) {
    return 1;
  }
  object = packet->pd0->obj;
  AIMoveInstruction(packet, &process->action_pos, 0.0f, &process->path_info, 1,
                    0.0f);
  if ((object->flags1410 & 0x8000000) == 0) {
    if (FreePlay != 0) {
      process->action_timer -= time;
      if (process->action_timer < 0.0f) {
        process->action_timer = 0.5f;
        object->p112c->buttons8 |= g_unk0095f73c;
      }
    }
  } else {
    f32 distance = NuVecDistSqr(&packet->pos14c, &process->action_pos, NULL);
    if (distance < ai_moveradius * ai_moveradius && !(lever->flags94 & 1)) {
      packet->look_target = &lever->position;
      object->p112c->buttons8 |= g_unk0095f730;
      GameObjectSetCanUse(object, NULL, 10, 2, 0.0f);
    }
  }
  return object->b9db == 0x4a && (void *)object->techno == lever;
}

// GIZPANEL view for Action_UsePanel.
struct Unk0046a3c0Panel {
  u8 pad0[0x50];
  nuvec_s position; // 0x50
  u8 pad5c[0x62 - 0x5c];
  u8 flags62; // 0x62, bit 1: output (used)
  u8 pad63;
  nuvec_s floor_position; // 0x64
};

struct SwObj;
struct SwOther;
i32 Unk_ObjectWeirdTest(SwObj *obj, SwOther *other);
// GLOBAL: LEGOBATMAN 0x0093e710
extern i32 panel_gizmotype_id;

// FUNCTION: LEGOBATMAN 0x0046a3c0
i32 Action_UsePanel(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                    AIPACKET_s *packet, char **args, int argc, int flags,
                    f32 time) {
  GameObject_s *object;
  Unk0046a3c0Panel *panel;
  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL) {
    return 1;
  }
  object = packet->pd0->obj;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *name = NuStrIStr(args[i], "name=");
      if (name == NULL) {
        continue;
      }
      GIZMO_s *gizmo = GizmoFindByName(g_unk00960894->gizmoSys2b0c,
                                       panel_gizmotype_id, name + 5);
      if (gizmo == NULL || gizmo->object == NULL) {
        continue;
      }
      Unk0046a3c0Panel *found = (Unk0046a3c0Panel *)gizmo->object;
      process->action_data_3 = found;
      if (found->flags62 & 2) {
        continue;
      }
      process->action_pos = found->floor_position;
      f32 h = GameShadow(0, &process->action_pos, g_unk009ca98c, -1);
      if (h != 2000000.0) {
        process->action_pos.y = h;
      }
      AISysGetPathPos2(sys, &process->action_pos, &process->path_info,
                       &process->action_pos, packet->path_set, 0xff);
    }
  }
  panel = (Unk0046a3c0Panel *)process->action_data_3;
  if (panel == NULL || (panel->flags62 & 2)) {
    return 1;
  }
  AIMoveInstruction(packet, &process->action_pos, 0.0f, &process->path_info, 1,
                    0.0f);
  if (Unk_ObjectWeirdTest((SwObj *)object, (SwOther *)panel) == 0) {
    if (FreePlay != 0) {
      process->action_timer -= time;
      if (process->action_timer < 0.0f) {
        process->action_timer = 0.5f;
        object->p112c->buttons8 |= g_unk0095f73c;
      }
    }
  } else {
    f32 distance = NuVecDistSqr(&packet->pos14c, &process->action_pos, NULL);
    if (distance < ai_moveradius * ai_moveradius) {
      packet->look_target = &panel->position;
      object->p112c->buttons8 |= g_unk0095f730;
    }
  }
  return object->b9db == 0xb && object->techno == (struct TECHNO_s *)panel;
}

// FUNCTION: LEGOBATMAN 0x0046a670
i32 Action_UseTechno(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                     AIPACKET_s *packet, char **args, int argc, int flags,
                     f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name=");
      if (s == 0)
        continue;
      GIZMO_s *gizmo =
          GizmoFindByName(g_unk00960894->gizmoSys2b0c, g_unk0095fb5c, s + 5);
      if (gizmo == 0 || gizmo->object == 0)
        continue;
      TECHNO_s *techno = (TECHNO_s *)gizmo->object;
      process->action_data_3 = techno;
      process->action_pos = techno->ground_position;
      f32 height = GameShadow(0, &process->action_pos, g_unk009ca98c, -1);
      if (height != 2000000.0)
        process->action_pos.y = height;
      AISysGetPathPos2(sys, &process->action_pos, &process->path_info,
                       &process->action_pos, packet->path_set, 0xff);
    }
  }
  TECHNO_s *techno = (TECHNO_s *)process->action_data_3;
  if (techno == 0 || !techno->active || !techno->visible || techno->complete)
    return 1;
  AIMoveInstruction(packet, &process->action_pos, 0.0f, &process->path_info, 1,
                    0.0f);
  if (GizTechno_CanUseTechno(obj, techno) == 0) {
    if (FreePlay != 0) {
      process->action_timer -= time;
      if (process->action_timer < 0.0f) {
        process->action_timer = 0.5f;
        *(u32 *)((u8 *)obj->p112c + 8) |= g_unk0095f73c;
      }
    }
  } else {
    f32 dist = NuVecDistSqr((nuvec_s *)((u8 *)packet + 0x14c),
                            &process->action_pos, 0);
    if (dist < ai_moveradius * ai_moveradius) {
      packet->look_target = &techno->position;
      GameObjectSetCanUse(obj, techno, 2, 1, 0.0f);
    }
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00ab083c
extern u32 g_unk00ab083c;
f32 NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x0046a920
// Walks to a grapple gizmo (name=) or a locator (locator=) and uses it.
i32 Action_UseGrapple(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char **args, int argc, int flags,
                      f32 time) {
  AILOCATOR_s *locator = NULL;
  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  void *target;
  if (flags != 0 && (target = NULL, 0 < argc)) {
    i32 i = 0;
    do {
      char *s;
      if ((s = NuStrIStr(args[i], "name=")) != NULL) {
        GIZMO_s *gizmo = GizmoFindByName(g_unk00960894->gizmoSys2b0c,
                                         grapple_gizmotype_id, s + 5);
        void *object;
        if (gizmo != NULL && (object = gizmo->object) != NULL) {
          process->action_data_3 = object;
          target = object;
        }
      } else if ((s = NuStrIStr(args[i], "locator=")) != NULL) {
        locator = AIPathFindLocator(sys, s + 8);
      }
      i++;
    } while (i < argc);
    if (target != NULL) {
      if (locator != NULL) {
        process->path_info = *(AIPATHINFO *)((u8 *)locator + 0x20);
        process->action_pos = *(nuvec_s *)((u8 *)locator + 0x10);
      } else {
        process->action_pos = *(nuvec_s *)((u8 *)target + 0x24);
        f32 height = GameShadow(0, &process->action_pos, g_unk009ca98c, -1);
        if (height != 2000000.0 && process->action_pos.y < height)
          process->action_pos.y = height;
        AISysGetPathPos2(sys, &process->action_pos, &process->path_info,
                         &process->action_pos, packet->path_set, 0xff);
      }
    }
  }
  void *use = process->action_data_3;
  if (use != NULL) {
    u8 state = obj->b9db;
    if ((state == 0x46 || state == 0x6b || state == 0x6c) &&
        *(void **)((u8 *)obj + 0x9bc) == use) {
      GameObjectSetCanUse(obj, use, 1, 0, 1.0f);
    } else {
      AIMoveInstruction(packet, &process->action_pos, 0.0f, &process->path_info,
                        1, 0.0f);
      if ((*(u32 *)((u8 *)obj + 0x48c) & g_unk00ab083c) == 0) {
        if (FreePlay != 0) {
          f32 left = process->action_timer - time;
          process->action_timer = left;
          if (left < 0.0f) {
            process->action_timer = 0.5f;
            *(u32 *)((u8 *)obj->p112c + 8) |= g_unk0095f73c;
          }
        }
      } else {
        if (process->action_data_1 != 0) {
          if (obj->b9db != 0) {
            process->action_data_1 = 0;
          } else {
            AIMoveInstruction(packet, (nuvec_s *)((u8 *)use + 0x24), 0.0f,
                              &process->path_info, 7,
                              *(f32 *)((u8 *)packet + 0x184));
            GameObjectSetCanUse(obj, use, 1, 0, 1.0f);
          }
          if (process->action_data_1 != 0)
            return 0;
        }
        f32 dist = NuVecXZDistSqr((nuvec_s *)((u8 *)packet + 0x14c),
                                  &process->action_pos, 0);
        if (dist < ai_moveradius) {
          process->action_data_1 = 1;
          *(u32 *)((u8 *)obj->p112c + 8) |= g_unk0095f728;
          AIMoveInstruction(packet, (nuvec_s *)((u8 *)use + 0x24), 0.0f,
                            &process->path_info, 7,
                            *(f32 *)((u8 *)packet + 0x184));
          GameObjectSetCanUse(obj, use, 1, 0, 1.0f);
        }
      }
    }
  } else {
    GameObjectSetCanUse(obj, 0, 1, 0, 1.0f);
  }
  return 0;
}

void GizmoActivate(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 active, i32 a);

// FUNCTION: LEGOBATMAN 0x0046fe90
i32 Action_GizmoActivate(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  GIZMO_s *gizmo = 0;
  i32 active = 1;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name=");
      if (s != 0) {
        s += NuStrLen("name=");
        gizmo = GizmoFindByName(g_unk00960894->gizmoSys2b0c, -1, s);
      } else if (NuStrICmp(args[i], "FALSE") == 0) {
        active = 0;
      }
    }
    if (gizmo != 0)
      GizmoActivate(g_unk00960894->gizmoSys2b0c, gizmo, active, 1);
  }
  return 1;
}

void AddGameMsgCount(nuvec_s *pos, i32 count, i32 total, u8 red, u8 green,
                     u8 blue, f32 scale);

// FUNCTION: LEGOBATMAN 0x0046cd90
i32 Action_AddGameMsgCount(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time) {
  i32 count = 0;
  i32 total = 0;
  u8 red = 0;
  u8 green = 0;
  u8 blue = 0;
  nuvec_s *pos = 0;
  GameObject_s *obj = 0;
  if (flags != 0) {
    if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
      obj = packet->pd0->obj;
    for (i32 i = 0; i < argc; i++) {
      char *s;
      if (NuStrICmp("mypos", args[i]) == 0 && obj != 0) {
        pos = &obj->v80;
      } else if ((s = NuStrIStr(args[i], "total=")) != 0) {
        total = (i32)AIParamToFloat(process, s + 6);
      } else if ((s = NuStrIStr(args[i], "count=")) != 0) {
        count = (i32)AIParamToFloat(process, s + 6);
      } else if ((s = NuStrIStr(args[i], "messageval=")) != 0) {
        GIZAIMESSAGE_s *msg = CheckGizAIMessage(gizaimessagesys, s + 11, 0);
        if (msg != 0)
          count = (i32)msg->value;
      } else if ((s = NuStrIStr(args[i], "Red=")) != 0) {
        red = (u8)AIParamToFloat(process, s + 4);
      } else if ((s = NuStrIStr(args[i], "Green=")) != 0) {
        green = (u8)AIParamToFloat(process, s + 6);
      } else if ((s = NuStrIStr(args[i], "Blue=")) != 0) {
        blue = (u8)AIParamToFloat(process, s + 5);
      }
    }
    if (count != 0 && count <= total)
      AddGameMsgCount(pos, count, total, red, green, blue, 0.75f);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045bcb0
i32 Action_SetControlSystem(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  if (flags != 0) {
    obj->control_rotational = 0;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "rotational") == 0)
        obj->control_rotational = 1;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00462bc0
i32 Action_AlwaysTriggerObstacle(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time) {
  i32 on = 1;
  GIZOBSTACLE_s *obstacle = 0;
  if (flags != 0) {
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        char *s = NuStrIStr(args[i], "name=");
        if (s != 0) {
          GIZMO_s *gizmo = GizmoFindByName(g_unk00960894->gizmoSys2b0c,
                                           obstacle_gizmotype_id, s + 5);
          if (gizmo != 0)
            obstacle = (GIZOBSTACLE_s *)gizmo->object;
        } else if (NuStrICmp(args[i], "FALSE") == 0) {
          on = 0;
        }
      }
      if (obstacle != 0)
        obstacle->stay_open = on;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00455d70
i32 Action_SetDontMove(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                       AIPACKET_s *packet, char **args, int argc, int flags,
                       f32 time) {
  GameObject_s *obj = 0;
  i32 on = 1;
  if (flags != 0) {
    if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
      obj = packet->pd0->obj;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
      else if (NuStrICmp("FALSE", args[i]) == 0)
        on = 0;
    }
    if (obj != 0)
      obj->dont_move = on;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00460ef0
i32 Action_PlayCutScene(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time) {
  char *name = 0;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name");
      if (s != 0)
        name = s + 5;
    }
    if (name != 0)
      NewCutScene(0, g_unk00960894->cutscene_sys, name, 0);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004634e0
i32 Action_KeepWeaponOut(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  GameObject_s *obj = 0;
  i32 on = 1;
  if (flags != 0) {
    if (packet != 0 && packet->pd0 != 0)
      obj = packet->pd0->obj;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "FALSE") == 0) {
          on = 0;
        } else {
          char *s = NuStrIStr(args[i], "character=");
          if (s != 0)
            obj = GetNamedGameObjectInl(sys, s + 10);
        }
      }
    }
    if (obj != 0)
      obj->keep_weapon_out = on;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00464380
i32 Action_CannotDropIn(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time) {
  GameObject_s *obj = 0;
  i32 on = 1;
  if (flags != 0) {
    if (packet != 0 && packet->pd0 != 0 && packet->pd0->obj != 0)
      obj = packet->pd0->obj;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character=");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
      else if ((s = NuStrIStr(args[i], "tag_to=")) != 0)
        GetNamedGameObjectInl(sys, s + 7);
      else if (NuStrICmp(args[i], "FALSE") == 0)
        on = 0;
    }
    if (obj != 0)
      obj->cannot_drop_in = on;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046d3d0
i32 Action_AwkwardShapeOverride(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  GameObject_s *obj = 0;
  i32 on = 1;
  if (flags != 0) {
    if (packet != 0 && packet->pd0 != 0)
      obj = packet->pd0->obj;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "FALSE") == 0) {
          on = 0;
        } else {
          char *s = NuStrIStr(args[i], "character=");
          if (s != 0)
            obj = GetNamedGameObjectInl(sys, s + 10);
        }
      }
    }
    if (obj != 0) {
      if (obj->b9db == 0x3c || obj->p1158 != 0)
        Player_ClearContext(obj, 1);
      obj->awkward_shape_override = on;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045e740
i32 Action_CopyMessage(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                       AIPACKET_s *packet, char **args, int argc, int flags,
                       f32 time) {
  char *from = 0;
  char *to = 0;
  if (flags != 0 && gizaimessagesys != 0 && argc > 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "from=");
      if (s != 0)
        from = s + 5;
      else if ((s = NuStrIStr(args[i], "to=")) != 0)
        to = s + 3;
    }
    if (from != 0 && to != 0) {
      GIZAIMESSAGE_s *src = CheckGizAIMessage(gizaimessagesys, from, 0);
      GIZAIMESSAGE_s *dst = CheckGizAIMessage(gizaimessagesys, to, 0);
      if (src != 0 && dst != 0)
        dst->value = src->value;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00468b60
i32 Action_FaceLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                       AIPACKET_s *packet, char **args, int argc, int flags,
                       f32 time) {
  if (packet == 0 || packet->pd0 == 0 || packet->pd0->obj == 0)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  if (flags != 0) {
    process->action_data_3 = process->locator;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "locator");
      if (s != 0)
        process->action_data_3 = AIPathFindLocator(sys, s + 8);
      else if ((s = NuStrIStr(args[i], "time")) != 0)
        process->action_timer = AIParamToFloat(process, s + 5);
    }
  }
  AILOCATOR_s *locator = (AILOCATOR_s *)process->action_data_3;
  if (locator != 0) {
    packet->look_target = (nuvec_s *)((u8 *)locator + 0x10);
    SetHeadTarget(obj, obj->look_target, 7, 1.0f, 0.0f, 0.0f);
  }
  if (process->action_timer > 0.0f) {
    process->action_timer -= time;
    if (process->action_timer <= 0.0f) {
      process->action_timer = 0.0f;
      return 1;
    }
  }
  return 0;
}

struct DOOR_s {
  u8 pad0[0xfb];
  u8 locked; // 0xfb, Action_ActivateDoor: set from "FALSE"
};

DOOR_s *Door_FindByName(WORLDINFO_s *wi, char *name);
void Unk006158f0(WORLDINFO_s *wi, DOOR_s *door, i32 a, i32 b);

// GLOBAL: LEGOBATMAN 0x008510a8
extern const f64 g_unk008510a8;
void ReleaseTakeOver(GameObject_s *obj, i32 a);
void TakeOverGameObject(GameObject_s *obj, GameObject_s *target, i32 a, i32 b);

// FUNCTION: LEGOBATMAN 0x00475500
i32 Unk00475500(i32 a, i32 b, AIPACKET_s *packet) {
  GameObject_s *obj;
  f32 radius;
  f32 limit;
  f32 hi;
  f32 lo;
  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL)
    return 1;
  obj = packet->pd0->obj;
  if (obj->b9db != 0x3c) {
    if (player->coupled_trailer != NULL) {
      GameObject_s *other = player->coupled_trailer;
      if (other->p1158 == NULL) {
        if (obj->p1158 == NULL || obj->p1158 == other) {
          radius = *(f32 *)((u8 *)other + 0x3b0);
          if (*(f32 *)((u8 *)player + 0x3b0) > radius)
            radius = *(f32 *)((u8 *)player + 0x3b0);
          limit = radius + radius + *(f32 *)((u8 *)obj + 0x3b0) + g_unk008510a8;
          FollowAPIObject((Unk_AIPacketObj *)obj, other, 0, 0.0f);
          if (NuVecXZDistSqr(&packet->pos14c, &other->v80, NULL) <
              limit * limit) {
            if (other->upper_position.y > player->upper_position.y)
              hi = other->upper_position.y;
            else
              hi = player->upper_position.y;
            if (other->lower_position.y < player->lower_position.y)
              lo = other->lower_position.y;
            else
              lo = player->lower_position.y;
            if (obj->v80.y < hi && obj->v80.y > lo) {
              TakeOverGameObject(obj, other, 1, 0);
              return 0;
            }
          }
        } else {
          ReleaseTakeOver(obj, 1);
          return 0;
        }
      }
    }
    return 0;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00475700
i32 Action_MakeTargetableByTorps(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time) {
  if (packet != NULL && packet->pd0 != NULL && packet->pd0->obj != NULL) {
    if (flags) {
      GameObject_s *target = NULL;
      i32 on = 1;
      i32 i;
      for (i = 0; i < argc; i++) {
        char *s = NuStrIStr(args[i], "name=");
        if (s != NULL) {
          s += NuStrLen("name=");
          target = GetNamedGameObjectInl(sys, s);
        } else if (NuStrIStr(args[i], "FALSE") != NULL)
          on = 0;
      }
    }
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004757c0
i32 Action_ActivateDoor(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time) {
  i32 i;
  DOOR_s *door = NULL;
  i32 activate = 1;
  for (i = 0; i < argc; i++) {
    char *s = NuStrIStr(args[i], "name=");
    if (s != NULL) {
      s += NuStrLen("name=");
      door = Door_FindByName(g_unk00960894, s);
    }
    if (NuStrIStr(args[i], "FALSE") != NULL)
      activate = 0;
  }
  if (door != NULL)
    door->locked = (activate == 0);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00475880
i32 FUN_00475880(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                 char **args, int argc, int flags, f32 time) {
  i32 i;
  for (i = 0; i < argc; i++) {
    char *s = NuStrIStr(args[i], "name=");
    if (s != NULL)
      s += NuStrLen("name=");
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004758e0
i32 FUN_004758e0(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                 char **args, int argc, int flags, f32 time) {
  GameObject_s *obj;
  i32 i;

  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL)
    return 1;
  obj = packet->pd0->obj;
  if (flags) {
    process->action_data_4 = 4.0f;
    process->action_data_2 = 2;
    process->action_data_6 = obj->u246;
    process->action_data_7 = 0x2aaa;
    for (i = 0; i < argc; i++) {
      char *s;
      if (NuStrICmp(args[i], "spray") == 0) {
        process->action_data_1 = 1;
      } else if ((s = NuStrIStr(args[i], "time=")) != NULL) {
        process->action_data_4 = AIParamToFloat(process, s + 5);
      } else if ((s = NuStrIStr(args[i], "roty")) != NULL) {
        s += NuStrLen("roty") + 1;
        process->action_data_6 = (u16)AIParamToFloat(process, s);
        process->action_data_6 =
            (u16)(process->action_data_6 * 182.04444885253906);
      }
    }
  }
  if (process->action_data_1 == 0) {
    process->action_timer = FRAMETIME + process->action_timer;
    if (process->action_timer >= process->action_data_4)
      return 1;
    if (packet->pe4 == NULL)
      return 0;
    obj->facing_angle =
        NuAtan2D(((GameObject_s *)packet->pe4)->v80.x - obj->v80.x,
                 ((GameObject_s *)packet->pe4)->v80.z - obj->v80.z);
    GameObjectSetCanUse(obj, 0, 9, 2, 0.0f);
    obj->p112c->buttons8 |= g_unk0095f730;
    *(u32 *)((u8 *)obj->p112c + 4) |= g_unk0095f730;
    return 0;
  } else if (process->action_data_1 == 1) {
    process->action_timer = FRAMETIME + process->action_timer;
    if (process->action_timer >= process->action_data_4)
      return 1;
    *(u16 *)&obj->facing_angle =
        (u16)(FUN_0044c5d0((i32)(process->action_timer * 65536.0 *
                                 process->action_data_2 /
                                 process->action_data_4)) *
              process->action_data_7) +
        process->action_data_6;
    GameObjectSetCanUse(obj, 0, 9, 2, 0.0f);
    obj->p112c->buttons8 |= g_unk0095f730;
    *(u32 *)((u8 *)obj->p112c + 4) |= g_unk0095f730;
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00475c50
i32 Action_GoThroughDoor(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  char *name = NULL;
  i32 i;
  for (i = 0; i < argc; i++) {
    char *s = NuStrIStr(args[i], "Name=");
    if (s != NULL)
      name = s + NuStrLen("Name=");
  }
  if (name != NULL) {
    DOOR_s *door = Door_FindByName(g_unk00960894, name);
    if (door != NULL)
      Unk006158f0(g_unk00960894, door, 0, 1);
  }
  return 1;
}

void Unk005bf1c0(GameObject_s *obj);
void AISysGetCharacterPathPos(AISYS_s *sys, GameObject_s *obj,
                              AIPACKET_s *packet, i32 a, i32 b);

// FUNCTION: LEGOBATMAN 0x00475cf0
i32 Action_UpdatePathInfo(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  i32 reset = 0;
  GameObject_s *obj;
  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL)
    return 1;
  obj = packet->pd0->obj;
  for (i32 i = 0; i < argc; i++) {
    char *value = NuStrIStr(args[i], "character=");
    if (value != NULL)
      obj = GetNamedGameObjectInl(sys, value + 10);
    else if (NuStrICmp("reset_route", args[i]) == 0)
      reset = 1;
  }
  if (obj != NULL) {
    if (reset) {
      obj->b3cc = 0xff;
      obj->b3cd = 0;
    }
    Unk005bf1c0(obj);
    AISysGetCharacterPathPos(g_unk00960894->aiSys2bf8, obj,
                             (AIPACKET_s *)obj->process290, 0xff, 1);
  }
  return 1;
}

struct Unk6af250Obj;
struct Unk6af250Arg;
struct CC_Obj_s;
struct Slot006a7200;
struct Obj00663ec0;
struct Ent00663ec0;
struct Unk5e0870Obj;
struct ANIMPACKET_s;
AILOCATORSET_s *AIPathFindLocatorSet(AISYS_s *system, char *name);
void AILocatorSet_CheckLocatorsStillAssigned(Unk6af250Obj *obj,
                                             Unk6af250Arg *arg);
extern "C" f32 NuFsqrt(f32 f);
i32 Hub_FindFreeCharacter();
u16 FUN_0044c6f0(i32 second, i32 random);
i32 CharIDFromName(char *name);
AILOCATOR_s *LocalGetRandomLocator(AILOCATOR_s **locators, i32 count,
                                   f32 clip_radius, nuvec_s *position,
                                   f32 max_distance, i32 outside_camera,
                                   f32 max_delta_y, f32 min_delta_y);
Slot006a7200 *FUN_006a7200(char *obj, i32 type, f32 a, f32 b, f32 c);
void CreateCrateDebrisPart(CC_Obj_s *obj, f32 y_offset, f32 arg3);
void PlayJumpSfx(GameObject_s *object, i32 type);
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
void Ledge_SetPlayerAttach(Unk5e0870Obj *o, nuvec_s *pos, u16 angle);
Ent00663ec0 *FUN_00663ec0(Obj00663ec0 *obj, void *key);
i32 NuCameraClipTestSphere(nuvec_s *pos, f32 radius, numtx_s *mtx);
extern numtx_s numtx_identity;
// GLOBAL: LEGOBATMAN 0x00960684
extern i32 g_unk00960684[2];
// GLOBAL: LEGOBATMAN 0x0096068c
extern i32 g_unk0096068c[2];
// GLOBAL: LEGOBATMAN 0x0096048c
extern i32 g_unk0096048c;
// GLOBAL: LEGOBATMAN 0x009618f4
extern i16 g_unk009618f4;
// GLOBAL: LEGOBATMAN 0x009618fc
extern i16 g_unk009618fc;

struct CreateCreaturesLedge_s {
  u8 pad0[8];
  nuvec_s position; // 0x08
  u8 pad14[0x44 - 0x14];
  u16 angle; // 0x44
};

// Copies of 0x0044cd40 and 0x0044cf80 (aiconditions_unk.cpp), which are static
// in the original file.
static AILOCATOR_s *LocalGetNearestLocator(AILOCATOR_s **locators, i32 count,
                                           f32 clip_radius, nuvec_s *position,
                                           f32 max_distance, i32 outside_camera,
                                           f32 max_delta_y, f32 min_delta_y) {
  f32 nearest_distance;
  i32 candidates[64];
  i32 candidate_count;
  i32 i;
  i32 nearest;
  AILOCATOR_s *result;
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

static __declspec(noinline) AILOCATOR_s *__fastcall
FirstSpawnSetLocator(AILOCATORSET_s *set, AISYS_s *sys) {
  AILOCATOR_s *result = NULL;
  if (set != NULL && set->locator_count != 0) {
    u32 entry = *set->locator_entries;
    result = ((AssignLocatorAISys_s *)sys)->locators + entry;
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x00475e40
i32 Action_CreateCreatures(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **params, i32 param_count,
                           i32 first_time, f32 elapsed) {
  nuvec_s position;
  i32 index;
  i32 minimum = -1;
  i32 maximum = -1;
  i32 model_count = 0;
  i32 grouped = 1;
  i32 count = 1;
  i32 offset_applied = 0;
  i32 surface = 1;
  i32 onscreen = 0;
  i32 cheap = 0;
  i32 no_gun = 0;
  i32 ballooning = 0;
  i32 start_locator = 0;
  AILOCATOR_s *after_spawn_locator = NULL;
  AILOCATOR_s *locators[64] = {NULL};
  i32 locator_count = 0;
  i32 creature_set = 0;
  Unk0045c150Item *zipups[32];
  i16 models[10];
  char script[64] = "default";
  f32 xspacing = 0.8f;
  f32 zspacing = 0.8f;
  nuvec_s offset = {0.0f, 0.0f, 0.0f};
  char *state = NULL;
  GameObject_s *rider = NULL;
  i32 across = 2;
  AIPATHINFO *path = NULL;
  i32 yaw = 0;
  f32 crate_height = 0.0f;
  f32 crate_delay = 0.0f;
  i32 zipup_count = 0;
  f32 delay = 0.0f;
  i32 zipdown = 0;
  f32 fall_chance = 0.0f;
  i32 nearest = 0;
  i32 offscreen = 0;
  f32 max_range = 1000000000.0f;
  i32 inherit = 1;
  f32 min_dy = 1000000000.0f;
  AILOCATORSET_s *locator_set = NULL;
  f32 max_dy = 1000000000.0f;
  i64 add_capabilities = 0;
  i64 remove_capabilities = 0;
  CreateCreaturesLedge_s *ledge = NULL;
  GIZOBSTACLE_s *ride_object = NULL;
  PLAYERITEMTYPE_s *items[4] = {NULL};
  f32 scale = -1.0f;
  i32 item_count = 0;
  if (first_time != 0) {
    if (packet != NULL && packet->pd0 != NULL) {
      path = (AIPATHINFO *)&packet->path_set;
      position = packet->pd0->pos5c;
      yaw = ((GameObject_s *)packet->pd0)->u246;
    }
    for (index = 0; index < param_count; ++index) {
      char *value;
      if ((value = NuStrIStr(params[index], "scale")) != NULL) {
        scale = AIParamToFloat(process, value + 6);
      }
      if ((value = NuStrIStr(params[index], "mingroupsize")) != NULL) {
        minimum = (i32)AIParamToFloat(process, value + 13);
      } else if ((value = NuStrIStr(params[index], "maxgroupsize")) != NULL) {
        maximum = (i32)AIParamToFloat(process, value + 13);
      } else if ((value = NuStrIStr(params[index], "groupsize")) != NULL) {
        count = (i32)AIParamToFloat(process, value + 10);
      } else if ((value = NuStrIStr(params[index], "start_locator_set=")) !=
                 NULL) {
        value += 18;
        if (NuStrICmp("myset", value) == 0) {
          locator_set = process->locator_set;
        } else {
          locator_set = AIPathFindLocatorSet(g_unk00960894->aiSys2bf8, value);
        }
        if (locator_set != NULL) {
          start_locator = 1;
        }
      } else if ((value = NuStrIStr(params[index], "set_locatorset=")) !=
                 NULL) {
        locator_set =
            AIPathFindLocatorSet(g_unk00960894->aiSys2bf8, value + 15);
      } else if (NuStrICmp("dont_inherit_locator_set", params[index]) == 0) {
        inherit = 0;
      } else if ((value = NuStrIStr(params[index], "locator_set=")) != NULL) {
        value += 12;
        if (NuStrICmp("myset", value) == 0) {
          locator_set = process->locator_set;
        } else {
          locator_set = AIPathFindLocatorSet(g_unk00960894->aiSys2bf8, value);
        }
        if (locator_set != NULL) {
          i32 i;
          AILocatorSet_CheckLocatorsStillAssigned((Unk6af250Obj *)sys,
                                                  (Unk6af250Arg *)locator_set);
          i32 set_count = locator_set->locator_count;
          for (i = 0; i < set_count && locator_count < 64; ++i) {
            if (locator_set->assigned[i] == 0xff) {
              locators[locator_count++] =
                  &((AssignLocatorAISys_s *)sys)
                       ->locators[locator_set->locator_entries[i]];
            }
          }
        }
      } else if ((value = NuStrIStr(params[index], "locator=")) != NULL) {
        if (locator_count < 64) {
          AILOCATOR_s *locator;
          value += 8;
          if (NuStrICmp("mylocator", value) == 0) {
            locator = process->locator;
          } else {
            locator = AIPathFindLocator(sys, value);
          }
          if (locator != NULL) {
            locators[locator_count++] = locator;
          }
        }
      } else if ((value = NuStrIStr(params[index], "setlocator_afterspawn=")) !=
                 NULL) {
        after_spawn_locator = AIPathFindLocator(sys, value + 22);
      } else if ((value = NuStrIStr(params[index], "max_range_to_player=")) !=
                 NULL) {
        max_range = AIParamToFloat(process, value + 20);
      } else if ((value = NuStrIStr(params[index], "mindy=")) != NULL) {
        min_dy = AIParamToFloat(process, value + 6);
      } else if ((value = NuStrIStr(params[index], "maxdy=")) != NULL) {
        max_dy = AIParamToFloat(process, value + 6);
      } else if ((value = NuStrIStr(params[index], "zipup")) != NULL) {
        if (locator_count < 32) {
          Unk0045c150Item *zipup;
          value += 6;
          zipup = FindSpawnZipUp(value);
          if (zipup != NULL) {
            zipups[zipup_count++] = zipup;
          }
        }
      } else if ((value = NuStrIStr(params[index], "ledge=")) != NULL) {
        GIZMO_s *gizmo = GizmoFindByName(g_unk00960894->gizmoSys2b0c,
                                         ledge_gizmotype_id, value + 6);
        if (gizmo != NULL) {
          ledge = (CreateCreaturesLedge_s *)gizmo->object;
        }
      } else if ((value = NuStrIStr(params[index], "itemtype=")) != NULL) {
        if (item_count < 4) {
          value += 9;
          if (NuStrICmp(value, "NONE") == 0) {
            items[item_count] = (PLAYERITEMTYPE_s *)-1;
          } else {
            items[item_count] =
                PlayerItemType_FindFromIx(PlayerItemType_FindIXFromName(value));
          }
          if (items[item_count] != NULL) {
            item_count++;
          }
        }
      } else if (NuStrIStr(params[index], "type=randommap") != NULL) {
        if (g_unk00960894->current_level->flags & 0x1000000) {
          i16 model = Hub_FindFreeCharacter();
          if (model != -1 && model_count < 10) {
            models[model_count++] = model;
          }
        }
      } else if (NuStrIStr(params[index], "type=generic_goon") != NULL) {
        if (model_count < 10) {
          i32 in_hub = (g_unk00960894->current_level->flags >> 24) & 1;
          i16 model = FUN_0044c6f0(1, in_hub);
          if (model != -1) {
            models[model_count++] = model;
          }
        }
      } else if ((value = NuStrIStr(params[index], "type")) != NULL) {
        value += 5;
        if (g_unk00ad68ec != NULL && g_unk00ad68fc != NULL) {
          if (g_unk00960894->current_level->flags & 0x1000000) {
            i32 model = CharIDFromName(value);
            if (model > -1 && apicharsys->playermodelids[model] != -1 &&
                model_count < 10) {
              models[model_count++] = model;
            }
          } else {
            u16 type = g_unk00ad68ec(value);
            if (type != 0xff) {
              i16 model = ((i32 (*)(u8))g_unk00ad68fc)(type);
              if (model != -1 && model_count < 10) {
                models[model_count++] = model;
              }
            }
          }
        }
      } else if ((value = NuStrIStr(params[index], "state=")) != NULL) {
        state = value + 6;
      } else if ((value = NuStrIStr(params[index], "script")) != NULL) {
        NuStrCpy(script, value + 7);
      } else if ((value = NuStrIStr(params[index], "xspacing")) != NULL) {
        xspacing = AIParamToFloat(process, value + 9);
      } else if ((value = NuStrIStr(params[index], "zspacing")) != NULL) {
        zspacing = AIParamToFloat(process, value + 9);
      } else if ((value = NuStrIStr(params[index], "xoffset")) != NULL) {
        offset.x = AIParamToFloat(process, value + 8);
      } else if ((value = NuStrIStr(params[index], "yoffset")) != NULL) {
        offset.y = AIParamToFloat(process, value + 8);
      } else if ((value = NuStrIStr(params[index], "zoffset")) != NULL) {
        offset.z = AIParamToFloat(process, value + 8);
      } else if ((value = NuStrIStr(params[index], "nacross")) != NULL) {
        across = (i32)AIParamToFloat(process, value + 8);
      } else if (NuStrIStr(params[index], "addtoset=myset") != NULL) {
        creature_set = process->creature_set;
      } else if ((value = NuStrIStr(params[index], "addtoset=")) != NULL) {
        creature_set = (i32)AIParamToFloat(process, value + 9);
      } else if ((value = NuStrIStr(params[index], "crate_height=")) != NULL) {
        crate_height = AIParamToFloat(process, value + 13);
      } else if ((value = NuStrIStr(params[index], "crate_delay=")) != NULL) {
        crate_delay = AIParamToFloat(process, value + 12);
      } else if (NuStrICmp("not_grouped", params[index]) == 0) {
        grouped = 0;
      } else if (NuStrICmp("dont_set_on_surface", params[index]) == 0) {
        surface = 0;
      } else if (NuStrICmp("zipdown", params[index]) == 0) {
        zipdown = 1;
        surface = 0;
      } else if (NuStrICmp("nearest_player", params[index]) == 0) {
        nearest = 1;
      } else if (NuStrICmp("off_screen", params[index]) == 0 ||
                 NuStrICmp("offscreen", params[index]) == 0) {
        offscreen = 1;
      } else if (NuStrICmp("on_screen", params[index]) == 0) {
        onscreen = 1;
      } else if ((value = NuStrIStr(params[index], "fall_chance=")) != NULL) {
        fall_chance = AIParamToFloat(process, value + 12);
      } else if (NuStrICmp("CheapAsChips", params[index]) == 0) {
        cheap = 1;
      } else if (NuStrIStr(params[index], "ridden_by=myself") != NULL) {
        if (packet != NULL && packet->pd0 != NULL) {
          rider = packet->pd0->obj;
        }
      } else if ((value = NuStrIStr(params[index], "ridden_by=")) != NULL) {
        rider = GetNamedGameObject(sys, value + 10);
      } else if (NuStrICmp("no_gun", params[index]) == 0) {
        no_gun = 1;
      } else if (NuStrICmp("ballooning", params[index]) == 0) {
        ballooning = 1;
        surface = 0;
      } else if ((value = NuStrIStr(params[index], "lose_capability=")) !=
                 NULL) {
        value += NuStrLen("lose_capability=");
        remove_capabilities |= AIPathCnxTypeFromName(value);
      } else if ((value = NuStrIStr(params[index], "capability=")) != NULL) {
        value += NuStrLen("capability=");
        add_capabilities |= AIPathCnxTypeFromName(value);
      }
      if ((value = NuStrIStr(params[index], "rideobject=")) != NULL) {
        ride_object =
            GizObstacle_FindByName(g_unk00960894->giz_obstacle_sys, value + 11);
      }
    }
    if (minimum >= 0) {
      if (maximum >= 0 && maximum > minimum) {
        count = NuRand(NULL) % (maximum + 1 - minimum) + minimum;
      } else if (maximum < 0 || maximum == minimum) {
        count = minimum;
      }
    }
    while (count != 0) {
      i16 model;
      AILOCATOR_s *locator;
      Unk0045c150Item *zipup;
      if (locator_count == 0 && zipup_count == 0 && rider == NULL &&
          start_locator == 0 && ledge == NULL && ride_object == NULL) {
        break;
      }
      if (model_count == 0) {
        break;
      }
      model = models[NuRand(NULL) % model_count];
      if (g_unk00960894->current_level->flags & 0x1000000) {
        if (model == Player[0]->type15b0 || model == Player[1]->type15b0 ||
            model == g_unk00960684[0] || model == g_unk00960684[1] ||
            model == g_unk0096068c[0] || model == g_unk0096068c[1]) {
          break;
        }
      }
      locator = NULL;
      zipup = NULL;
      if (locator_count != 0 || start_locator != 0) {
        if (start_locator != 0 && locator_set != NULL) {
          locator = FirstSpawnSetLocator(locator_set, sys);
        } else {
          f32 clip_radius;
          if (offscreen != 0) {
            clip_radius = 0.5f + apicharsys->char_data[model].collision_radius;
          } else {
            clip_radius = 0.0f;
          }
          if (nearest != 0) {
            locator = LocalGetNearestLocator(
                locators, locator_count, clip_radius, &player->position,
                max_range, onscreen, max_dy, min_dy);
          } else if (max_range == 1000000000.0f) {
            locator = LocalGetRandomLocator(locators, locator_count,
                                            clip_radius, NULL, 1000000000.0f,
                                            onscreen, max_dy, min_dy);
          } else {
            locator = LocalGetRandomLocator(
                locators, locator_count, clip_radius, &player->v80, max_range,
                onscreen, max_dy, min_dy);
          }
        }
        if (locator == NULL) {
          break;
        }
        path = &locator->path_info;
        position = locator->position;
        yaw = locator->angle;
        offset_applied = 0;
      } else if (zipup_count != 0) {
        zipup = LocalGetRandomSpawnZipUp(zipups, zipup_count);
        if (zipup == NULL) {
          break;
        }
        path = NULL;
        position = zipup->lower_position;
        surface = 0;
      } else if (rider != NULL) {
        path = (AIPATHINFO *)&((AIPACKET_s *)rider->process290)->path_set;
        position = ((AIPACKET_s *)rider->process290)->last_path_position;
        yaw = rider->u246;
      }
      if (ledge != NULL) {
        position = ledge->position;
        path = NULL;
        surface = 0;
        yaw = ledge->angle;
      }
      if (offset_applied == 0 &&
          (offset.x != 0.0f || offset.y != 0.0f || offset.z != 0.0f)) {
        NuVecRotateY(&offset, &offset, (u16)yaw);
        NuVecAdd(&position, &position, &offset);
        offset_applied = 1;
      }
      if (count > 0) {
        Slot006a7200 *group = NULL;
        i32 member;
        i32 members = grouped != 0 ? count : 1;
        count -= members;
        for (member = 0; member < members; ++member) {
          GameObject_s *object;
          PLAYERITEMTYPE_s *item;
          if (member == 0 && members > 1) {
            group =
                FUN_006a7200((char *)sys, across, xspacing, zspacing,
                             apicharsys->char_data[model].character->run_speed);
          }
          item = NULL;
          if (item_count != 0) {
            item = items[qrand() / (0xffff / item_count + 1)];
          }
          object = AddDynamicCreature(model, &position, (u16)yaw, script, path,
                                      group, surface, NULL, NULL, 0,
                                      creature_set, item);
          if (object != NULL) {
            if (state != NULL) {
              AIScriptSetBaseScriptStateByName(
                  (AISCRIPTPROCESS_s *)object->process290, state);
            }
            AISCRIPTPROCESS_s *object_process =
                (AISCRIPTPROCESS_s *)object->process290;
            object_process->locator = locator;
            if (inherit != 0) {
              object_process->locator_set = locator_set;
            }
            if (no_gun != 0) {
              object->flags140c &= ~0x40;
            }
            if (crate_height != 0.0f) {
              CreateCrateDebrisPart((CC_Obj_s *)object, crate_height, delay);
            }
            delay += crate_delay;
            if (locator_set != NULL && object_process->locator != NULL) {
              i32 i;
              for (i = 0; i < locator_set->locator_count; ++i) {
                if (locator_set->locator_entries[i] ==
                    object_process->locator -
                        ((AssignLocatorAISys_s *)sys)->locators) {
                  locator_set->assigned[i] = object->b259;
                  break;
                }
              }
            }
            if (after_spawn_locator != NULL) {
              object_process->locator = after_spawn_locator;
            }
            if (scale != -1.0f) {
              object->f152c = scale;
              *(f32 *)((u8 *)object + 0x1560) = scale;
              object->scale = *(f32 *)((u8 *)object->p54 + 0x3c) * scale;
            }
            if (zipup != NULL) {
              Unk0045c150Item *attached_zipup;
              nuvec_s *hook;
              f32 dx;
              f32 dz;
              i32 rotation;
              i32 angle;
              object->techno = (TECHNO_s *)zipup;
              zipup->in_use = 1;
              attached_zipup = (Unk0045c150Item *)object->techno;
              object->flags9e4 |= 0x20;
              object->b9db = 0x47;
              object->s9d0 = 0x2a;
              object->facing_angle =
                  NuAtan2D(attached_zipup->upper_position.x -
                               attached_zipup->lower_position.x,
                           attached_zipup->upper_position.z -
                               attached_zipup->lower_position.z);
              object->flags130c |= 0x80000;
              object->velocity.y = 0.0f;
              if (object->weapon_scale < 1.0f) {
                object->weapon_scale_state = 1;
              } else {
                object->weapon_scale_state = 0;
              }
              object->f98c = 0.0f;
              PlaySfx("ZipUp", &object->v80);
              PlayJumpSfx(object, 0);
              object->b131c = 0;
              hook = &((Unk0045c150Item *)object->techno)->hook_origin;
              dx = hook->x - attached_zipup->lower_position.x;
              dz = hook->z - attached_zipup->lower_position.z;
              angle = NuAtan2D(hook->y - attached_zipup->lower_position.y,
                               NuFsqrt(dx * dx + dz * dz));
              rotation = 0x4000 - abs(angle);
              if (angle < 0) {
                rotation = -rotation;
              }
              *(i16 *)((u8 *)object + 0x9c8) = rotation;
            } else if (zipdown != 0) {
              if (!(fall_chance > 0.0f && NuRandFloat() < fall_chance)) {
                object->b9db = 0x35;
                void **animations = (void **)object->p50->p0c;
                if (animations[0xbd] != NULL) {
                  object->s9d0 = 0xbd;
                } else if (animations[0x2a] != NULL) {
                  object->s9d0 = 0x2a;
                } else {
                  object->s9d0 = animations[0xb2] != NULL ? 0xb2 : 5;
                }
                *(nuvec_s *)((u8 *)object + 0x94c) = object->upper_position;
                SetWeaponOut(object);
              }
            } else if (ledge != NULL) {
              GameObjectSetCanUse(object, ledge, 6, 0, 1.0f);
              ledge = (CreateCreaturesLedge_s *)Ledge_AttachPoint(
                  object, g_unk00960894, (f32 *)&position, NULL, NULL, &yaw, 0,
                  0, 0);
              if (ledge != NULL) {
                object->b9db = (char)g_unk0096048c;
                object->techno = (TECHNO_s *)ledge;
                if (g_unk009618f4 != -1 &&
                    ((void **)object->p50->p0c)[g_unk009618f4] != NULL) {
                  object->s9d0 = g_unk009618f4;
                  object->f988 = AnimDuration(object->type15b0, object->s9d0,
                                              0.0f, 0.0f, 1);
                } else {
                  object->s9d0 = g_unk009618fc;
                }
                Ledge_SetPlayerAttach((Unk5e0870Obj *)object, &position,
                                      yaw + 0x8000);
                if (object->s9d0 == g_unk009618f4) {
                  ResetAnimPacket((ANIMPACKET_s *)((u8 *)object + 8), -1);
                  object->yaw58 = object->u246 = object->facing_angle;
                }
              }
            }
            if (ride_object != NULL) {
              FUN_00663ec0((Obj00663ec0 *)object, ride_object);
            }
            if (cheap != 0) {
              object->flags1fc |= 0x420;
            }
            if (rider != NULL) {
              TakeOverGameObject(rider, object, 0, 1);
            } else if (ballooning != 0) {
              StartBallooning(object, 0);
              if (locator != NULL) {
                SetBallooningHeight(object, locator->position.y);
              }
            }
            if (add_capabilities != 0) {
              object->capabilities |= (u32)add_capabilities;
            }
            if (remove_capabilities != 0) {
              object->capabilities &= ~(u32)remove_capabilities;
            }
          }
        }
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00477ab0
i32 Action_CycleCharacter(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  i32 single_switch = 0;
  if (packet == NULL || packet->pd0 == NULL || packet->pd0->obj == NULL)
    return 1;
  GameObject_s *obj = packet->pd0->obj;
  if (FreePlay == 0 || obj->b24c == -1)
    return 1;
  if (flags != 0) {
    process->action_data_1 = 0xff;
    for (i32 i = 0; i < argc; i++) {
      char *value = NuStrIStr(args[i], "time");
      if (value != NULL) {
        value += NuStrLen("time") + 1;
        process->action_data_4 = AIParamToFloat(process, value);
        continue;
      }
      value = NuStrIStr(args[i], "ability");
      if (value != NULL) {
        value += NuStrLen("Ability") + 1;
        u32 ability = AIPathCnxTypeFromName(value);
        if (ability != 0)
          process->action_data_1 = (u8)ability;
        continue;
      }
      value = NuStrIStr(args[i], "min_speed=");
      if (value != NULL) {
        process->action_data_5 = AIParamToFloat(process, value + 10);
        continue;
      }
      if (NuStrICmp(args[i], "SingleSwitch") == 0)
        single_switch = 1;
    }
  }
  if (obj->b9db == 0xb)
    return 0;
  i32 ability = process->action_data_1;
  if (ability != -1) {
    if (process->action_data_5 == 0.0f ||
        packet->pd0->character->p24->run_speed >= process->action_data_5) {
      if (obj->capabilities & ability)
        return 1;
    }
    process->action_timer += time;
    if (process->action_timer > process->action_data_4) {
      process->action_timer = 0.0f;
      obj->p112c->buttons8 |= g_unk0095f73c;
    }
    return 0;
  }
  if (process->action_data_5 != 0.0f) {
    if (packet->pd0->character->p24->run_speed >= process->action_data_5)
      return 1;
    process->action_timer += time;
    if (process->action_timer > process->action_data_4) {
      process->action_timer = 0.0f;
      obj->p112c->buttons8 |= g_unk0095f73c;
    }
  } else if (single_switch != 0) {
    obj->p112c->buttons8 |= g_unk0095f73c;
    return 1;
  }
  return 1;
}
