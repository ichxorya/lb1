// gameapi/traffic_unk.cpp: traffic animation config parsers (saga
// legoapi/items/objects/traffic.cpp); file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/numath/nurand.h"
#ifndef NULL
#define NULL 0
#endif
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00658e40
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct nugscn_s;
struct nuhspecial_s {
  void *scene;
  void *special;
  void *display_special;
};

i32 NuFParGetWord(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);
char *NuSpecialGetName(nuhspecial_s *sp);
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);

struct TRAFFICANIM_s {
  nuhspecial_s special; // 0x00
  void *animation;      // 0x0c
  f32 lifetime;         // 0x10
  f32 tfactor;          // 0x14
  f32 frame_interval;   // 0x18
  f32 rand_interval;    // 0x1c
  u8 pad20[0x24 - 0x20];
  f32 y_offset;             // 0x24
  i8 vehicle_indices[0x10]; // 0x28
  u8 pad38[0x138 - 0x38];
  i8 vehicle_count; // 0x138
  u8 pad139[0x13c - 0x139];
  f32 spawn_timer; // 0x13c
};

struct NULISTHDR {
  void *head;
  void *tail;
};

struct TrafficLink {
  i32 f0;
  i32 f4;
  TRAFFICANIM_s *anim;
  f32 time;
  u8 index;
};

struct TRAFFICANIMSYS_s {
  TRAFFICANIM_s animations[64]; // 0x0000
  nuhspecial_s vehicles[0x10];  // 0x5000
  TrafficLink instances[500];   // 0x50c0
  NULISTHDR free_instances;     // 0x77d0
  NULISTHDR active_instances;   // 0x77d8
  i8 animation_count;           // 0x77e0
  i8 vehicle_count;             // 0x77e1
};

struct TRAFFICWORLD_s {
  u8 pad0[0x140];
  nugscn_s *current_gscn; // 0x140
};

// GLOBAL: LEGOBATMAN 0x00ad1c08
static TRAFFICANIMSYS_s *parse_trafficanimsys;
// GLOBAL: LEGOBATMAN 0x00ad1c0c
static TRAFFICANIM_s *parse_trafficanim;
// GLOBAL: LEGOBATMAN 0x00ad1c10
static TRAFFICANIM_s reference_trafficanim;
// GLOBAL: LEGOBATMAN 0x00ad1d50
extern TRAFFICWORLD_s *parse_worldinfo;

// FUNCTION: LEGOBATMAN 0x00658e60
void TrafficAnim_yoffset(NUFPAR *parser) {
  if (parse_trafficanim != 0)
    parse_trafficanim->y_offset = NuFParGetFloat(parser);
}

struct TRAFFICINSTANIM_s {
  u8 pad0[0x40];
  f32 tfactor; // 0x40
  u8 pad44[0x5c - 0x44];
  u16 anim_ix; // 0x5c
};

struct TRAFFICSCENE_s {
  u8 pad0[0x54];
  void **instance_animation_data; // 0x54
};

TRAFFICINSTANIM_s *NuSpecialGetInstAnim(nuhspecial_s *sp);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParPopCom(NUFPAR *parser);

// GLOBAL: LEGOBATMAN 0x009674d8
extern u8 TrafficAnim_ConfigKeywords[];
// GLOBAL: LEGOBATMAN 0x009674e8
extern u8 g_unk009674e8[]; // the keywords of the whole system

// FUNCTION: LEGOBATMAN 0x00658e80
// The parse globals are file statics (Mac: local bss); as externs the count
// byte was compared in memory and reloaded.
void Traffic_animobj(NUFPAR *parser) {
  if (NuFParGetWord(parser) == 0)
    return;
  nuhspecial_s special;
  if (NuSpecialFind(parse_worldinfo->current_gscn, &special, parser->word_buf,
                    1) == 0)
    return;
  TRAFFICINSTANIM_s *instance_animation = NuSpecialGetInstAnim(&special);
  if (!(instance_animation == 0 ||
        parse_trafficanimsys->animation_count >= 64)) {
    TRAFFICANIM_s *animation =
        &parse_trafficanimsys
             ->animations[parse_trafficanimsys->animation_count++];
    *animation = reference_trafficanim;
    animation->special = special;
    animation->tfactor = instance_animation->tfactor;
    animation->animation =
        ((TRAFFICSCENE_s *)animation->special.scene)
            ->instance_animation_data[instance_animation->anim_ix];
    parse_trafficanim = animation;
    NuFParPushCom(parser, TrafficAnim_ConfigKeywords);
    while (NuFParGetWord(parser) != 0)
      NuFParInterpretWord(parser);
    NuFParPopCom(parser);
  }
}

// FUNCTION: LEGOBATMAN 0x00658f90
void Traffic_frame_interval(NUFPAR *parser) {
  reference_trafficanim.frame_interval = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00658fb0
void Traffic_rand_interval(NUFPAR *parser) {
  reference_trafficanim.rand_interval = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00658fd0
void Traffic_tfactor(NUFPAR *parser) {
  reference_trafficanim.tfactor = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00658ff0
i32 TrafficFindVehicleUnk00658ff0(char *name) {
  i32 i;
  if (name != 0 && parse_worldinfo != 0 && parse_trafficanimsys != 0) {
    for (i = 0; i < parse_trafficanimsys->vehicle_count; i++) {
      if (NuStrICmp(name,
                    NuSpecialGetName(&parse_trafficanimsys->vehicles[i])) == 0)
        return i;
    }
    if (parse_trafficanimsys->vehicle_count < 0x10) {
      if (NuSpecialFind(parse_worldinfo->current_gscn,
                        &parse_trafficanimsys
                             ->vehicles[parse_trafficanimsys->vehicle_count],
                        name, 1) != 0) {
        TRAFFICANIMSYS_s *sys = parse_trafficanimsys;
        sys->vehicle_count++;
        return sys->vehicle_count - 1;
      }
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x006590c0
void Traffic_vehicle(NUFPAR *parser) {
  if (NuFParGetWord(parser) && parse_trafficanimsys != 0 &&
      reference_trafficanim.vehicle_count < 0x10) {
    i32 index = TrafficFindVehicleUnk00658ff0(parser->word_buf);
    if (index >= 0)
      reference_trafficanim
          .vehicle_indices[reference_trafficanim.vehicle_count++] = index;
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_traffic_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}

struct TWorldView {
  char pad0[0x104];
  VARIPTR giz_buffer; // 0x104
  VARIPTR buffer_end; // 0x108
  char pad10c[0x140 - 0x10c];
  nugscn_s *current_gscn; // 0x140
  char pad144[0x52f0 - 0x144];
  TRAFFICANIMSYS_s *trafficanim_sys; // 0x52f0
};
struct TMtx {
  f32 m[4][4];
};
NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 size);
void NuFParDestroy(NUFPAR *parser);
i32 NuFParGetLine(NUFPAR *parser);
void *GameBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
void EvalAnim(nuhspecial_s *special, f32 frame, TMtx *m, i32 flag);
u16 NuPortalWhichRoom(nugscn_s *scene, f32 *pos);
extern "C" float NuAnimEndFrame_0070b990(void *animation_data);

// FUNCTION: LEGOBATMAN 0x00659110
void TrafficAnimSys_Configure(TWorldView *world, char *config) {
  NUFPAR *parser;
  VARIPTR old_buffer;
  VARIPTR old_end;
  i32 parsing;
  i32 i;
  i32 frame;
  TRAFFICANIM_s *animation;
  TMtx matrix;
  u16 room;
  f32 end_frame;
  world->trafficanim_sys = NULL;
  if (world->current_gscn == NULL) {
    return;
  }
  parser = NuFParCreateMem("Traffic", config, 0xffff);
  if (parser == NULL) {
    return;
  }
  old_buffer = world->giz_buffer;
  old_end = world->buffer_end;
  TRAFFICANIMSYS_s *sys = (TRAFFICANIMSYS_s *)GameBufferAlloc(
      &world->giz_buffer, &world->buffer_end, 0x77e4);
  world->trafficanim_sys = sys;
  if (sys == NULL) {
    return;
  }
  parse_worldinfo = (TRAFFICWORLD_s *)world;
  parse_trafficanimsys = sys;
  memset(&reference_trafficanim, 0, sizeof(reference_trafficanim));
  NuFParPushCom(parser, g_unk009674e8);
  parsing = 0;
  while (NuFParGetLine(parser) != 0) {
    if (NuFParGetWord(parser) == 0) {
      continue;
    }
    if (parsing) {
      if (NuStrICmp(parser->word_buf, "traffic_end") == 0) {
        parsing = 0;
      } else {
        NuFParInterpretWord(parser);
      }
    } else if (NuStrICmp(parser->word_buf, "traffic_start") == 0) {
      parsing = 1;
      memset(&reference_trafficanim, 0, sizeof(reference_trafficanim));
      reference_trafficanim.frame_interval = 15.0f;
      reference_trafficanim.rand_interval = 5.0f;
      reference_trafficanim.tfactor = 1.0f;
    }
  }
  NuFParPopCom(parser);
  NuFParDestroy(parser);
  if (parse_trafficanimsys->animation_count != 0) {
    animation = parse_trafficanimsys->animations;
    for (i = 0; i < parse_trafficanimsys->animation_count; ++i, ++animation) {
      if (animation->animation == NULL) {
        continue;
      }
      end_frame = NuAnimEndFrame_0070b990(animation->animation);
      *(f32 *)((char *)animation + 0x10) = end_frame;
      *(f32 *)((char *)animation + 0x20) =
          (f32)(((f64)end_frame - 1.0) * (1.0 / 256.0));
      for (frame = 0; frame < 256; ++frame) {
        EvalAnim(&animation->special,
                 (f32)((f32)frame * *(f32 *)((char *)animation + 0x20) + 1.0),
                 &matrix, 1);
        {
          f32 yo = animation->y_offset;
          matrix.m[3][1] = yo + matrix.m[3][1];
        }
        *((i8 *)animation + 0x38 + frame) = -1;
        room = NuPortalWhichRoom(world->current_gscn, &matrix.m[3][0]);
        if ((int)(unsigned int)(i16)room < 64) {
          if ((i16)room >= 0) {
            *((i8 *)animation + 0x38 + frame) = (i8)room;
          }
        }
      }
    }
  } else {
    world->giz_buffer = old_buffer;
    world->buffer_end = old_end;
    world->trafficanim_sys = NULL;
  }
  parse_trafficanimsys = NULL;
  parse_worldinfo = NULL;
}

TrafficLink *NuListGetHead(NULISTHDR *list);
TrafficLink *NuListGetNext(NULISTHDR *list, TrafficLink *node);
void NuListRemove(NULISTHDR *list, TrafficLink *node);
void NuListAppend(NULISTHDR *list, TrafficLink *node);
extern f32 FRAMETIME;

// FUNCTION: LEGOBATMAN 0x006593a0
static TrafficLink *TrafficAnimSys_Spawn(TRAFFICANIMSYS_s *system,
                                         TRAFFICANIM_s *animation,
                                         i32 vehicle_index, f32 frame) {
  TrafficLink *instance = NULL;
  if (system != NULL && animation != NULL && animation->vehicle_count != 0) {
    instance = NuListGetHead(&system->free_instances);
    if (instance != NULL) {
      NuListRemove(&system->free_instances, instance);
      NuListAppend(&system->active_instances, instance);
      instance->time = frame;
      if (vehicle_index < 0 || vehicle_index >= 0x10) {
        vehicle_index = qrand() / (0xffff / animation->vehicle_count + 1);
      }
      instance->anim = animation;
      instance->index = vehicle_index;
    }
  }
  return instance;
}

// FUNCTION: LEGOBATMAN 0x00659480
void FUN_00659480(char *sys) {
  i32 i;
  TRAFFICANIM_s *animation;
  i32 animation_index;
  NULISTHDR *free_list;
  NULISTHDR *active_list;
  TRAFFICANIMSYS_s *system = (TRAFFICANIMSYS_s *)sys;
  if (system == NULL) {
    return;
  }
  free_list = &system->free_instances;
  memset(free_list, 0, sizeof(*free_list));
  active_list = &system->active_instances;
  memset(active_list, 0, sizeof(*active_list));
  memset(system->instances, 0, sizeof(system->instances));

  for (i = 0; i < 500; ++i) {
    NuListAppend(free_list, &system->instances[i]);
  }

  animation = system->animations;
  for (animation_index = 0; animation_index < system->animation_count;
       ++animation_index, ++animation) {
    f32 frame = 0.0f;
    while (frame < animation->lifetime) {
      if (TrafficAnimSys_Spawn(system, animation, -1, frame) == NULL) {
        break;
      }
      frame += animation->frame_interval - animation->rand_interval +
               animation->rand_interval * 2.0f * NuRandFloat();
    }

    animation->spawn_timer = animation->frame_interval -
                             animation->rand_interval +
                             animation->rand_interval * 2.0f * NuRandFloat();
  }
}

// FUNCTION: LEGOBATMAN 0x00659440
static TrafficLink *TrafficAnimSys_Free(TRAFFICANIMSYS_s *system,
                                        TrafficLink *instance) {
  if (system != NULL && instance != NULL) {
    NuListRemove(&system->active_instances, instance);
    instance->f0 = 0;
    NuListAppend(&system->free_instances, instance);
  }
  return instance;
}

// FUNCTION: LEGOBATMAN 0x006595f0
void FUN_006595f0(TRAFFICANIMSYS_s *system) {
  TrafficLink *instance;
  TRAFFICANIM_s *animation;
  i32 animation_index;
  if (system == NULL) {
    return;
  }

  instance = NuListGetHead(&system->active_instances);
  while (instance != NULL) {
    TrafficLink *next = NuListGetNext(&system->active_instances, instance);
    TRAFFICANIM_s *animation = instance->anim;
    instance->time += animation->tfactor * FRAMETIME * 60.0f;
    if (instance->time > animation->lifetime) {
      TrafficAnimSys_Free(system, instance);
    }
    instance = next;
  }

  animation = system->animations;
  for (animation_index = 0; animation_index < system->animation_count;
       ++animation_index, ++animation) {
    animation->spawn_timer -= animation->tfactor * FRAMETIME * 60.0f;
    if (animation->spawn_timer <= 0.0f) {
      TrafficAnimSys_Spawn(system, animation, -1, 0.0f);

      animation->spawn_timer = animation->frame_interval -
                               animation->rand_interval +
                               animation->rand_interval * 2.0f * NuRandFloat();
    }
  }
}

struct TrafficGScene {
  u8 pad0[0x74];
  i32 num_rooms; // 0x74
};
struct TrafficRoomWorld {
  u8 pad0[0x140];
  TrafficGScene *current_gscn; // 0x140
  u8 pad144[0x2ad8 - 0x144];
  u8 *rooms_visible; // 0x2ad8
};
struct TrafficDrawAnim {
  nuhspecial_s special; // 0x00
  u8 padc[0x20 - 0xc];
  f32 room_frame_interval; // 0x20
  f32 y_offset;            // 0x24
  u8 pad28[0x38 - 0x28];
  u8 rooms[0x101]; // 0x38
  u8 disabled;     // 0x139
};
struct TrafficDrawLink {
  i32 f0;
  i32 f4;
  TrafficDrawAnim *anim;
  f32 frame;
  i8 vehicle_index;
};
struct numtx_s;
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
struct WORLDINFO_s;
extern WORLDINFO_s *g_unk00960894;
extern f64 g_unk00851088;
// GLOBAL: LEGOBATMAN 0x009674d4
extern i32 g_unk009674d4;

// FUNCTION: LEGOBATMAN 0x00659770
void FUN_00659770(TRAFFICANIMSYS_s *sys) {
  i32 room;
  TMtx matrix;
  if (sys == NULL) {
    return;
  }

  if (g_unk009674d4 != 0) {
    TrafficDrawLink *instance;
    u32 visible_rooms = 0;
    for (room = 0;
         room < ((TrafficRoomWorld *)g_unk00960894)->current_gscn->num_rooms &&
         room < 32;
         ++room) {
      if (((TrafficRoomWorld *)g_unk00960894)->rooms_visible[room] != 0) {
        visible_rooms |= 1U << room;
      }
    }

    NULISTHDR *active = (NULISTHDR *)((char *)sys + 0x77d8);
    instance = (TrafficDrawLink *)NuListGetHead(active);
    while (instance != NULL) {
      i32 frame_index = (i32)((instance->frame - g_unk00851088) /
                              instance->anim->room_frame_interval);
      if (frame_index < 256) {
        u32 animation_rooms;
        u8 r = instance->anim->rooms[frame_index];
        if (r == 0xff) {
          animation_rooms = 0xffffffff;
        } else {
          animation_rooms = 1U << r;
        }
        r = instance->anim->rooms[frame_index + 1];
        if (r == 0xff) {
          animation_rooms = 0xffffffff;
        } else {
          animation_rooms |= 1U << r;
        }

        if (animation_rooms == 0xffffffff ||
            (visible_rooms & animation_rooms) != 0) {
          EvalAnim(&instance->anim->special, instance->frame, &matrix, 1);
          matrix.m[3][1] += instance->anim->y_offset;
          NuSpecialDrawAt((nuhspecial_s *)((char *)sys + 0x5000) +
                              instance->vehicle_index,
                          (numtx_s *)&matrix);
        }
      }

      instance =
          (TrafficDrawLink *)NuListGetNext(active, (TrafficLink *)instance);
    }
  } else {
    NULISTHDR *active = (NULISTHDR *)((char *)sys + 0x77d8);
    TrafficDrawLink *instance = (TrafficDrawLink *)NuListGetHead(active);
    while (instance != NULL) {
      TrafficDrawAnim *animation = instance->anim;
      if (animation->disabled == 0) {
        EvalAnim(&animation->special, instance->frame, &matrix, 1);
        matrix.m[3][1] += instance->anim->y_offset;
        NuSpecialDrawAt((nuhspecial_s *)((char *)sys + 0x5000) +
                            instance->vehicle_index,
                        (numtx_s *)&matrix);
      }
      instance =
          (TrafficDrawLink *)NuListGetNext(active, (TrafficLink *)instance);
    }
  }
}
