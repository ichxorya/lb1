// gameapi/apiobject_unk.cpp: saga keeps these in
// legoapi/items/base/apiobject.cpp; Batman file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "ai/aisys_alloc.h"
#include "apiobject_load.h"
#include "gameapi_types.h"
#include <stddef.h>
#include <string.h>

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
  u32 pad_0x18[(0x20 - 0x18) / 4];
  union {
    f32 field_0x20;
    f32 time_secondary;
  }; // 0x20
  u32 pad_0x24[(0x30 - 0x24) / 4];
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
  u8 pad_0x3f;
  u8 event_mask; // 0x40
  u8 pad_0x41;
  union {
    i16 overlay_animation; // -1 when no overlay is active
    u16 frame;
  }; // 0x42
  f32 field_0x44; // 0x44
};

struct CHARACTERANIM_s {
  char *name;       // 0x00
  u32 flags;        // 0x04
  i16 animation_id; // 0x08
  u8 pad0a;
  u8 stop_frame; // 0x0b
  u32 pad0c[(0x1c - 0x0c) / 4];
  f32 speed_x;        // 0x1c
  f32 action_speed;   // 0x20
  u8 event_frames[4]; // 0x24
};

struct CHARACTERDATA {
  i32 name_id;                 // 0x00
  u32 model_flags;             // 0x04
  char *dir;                   // 0x08
  char *name;                  // 0x0c
  CHARACTERANIM_s *animations; // 0x10
  i16 animation_count;         // 0x14
  i16 icon_model;              // 0x16
  void *move_fn;               // 0x18
  void *animate_fn;            // 0x1c
  void *post_animate_fn;       // 0x20
  void *game_character;        // 0x24
  void *effects;               // 0x28
  f32 scaled_radius;           // 0x2c
  f32 collision_radius;        // 0x30
  f32 bottom;                  // 0x34
  f32 top;                     // 0x38
  f32 model_scale;             // 0x3c
  u32 ai_path_capabilities;    // 0x40
  u32 extra_flags;             // 0x44
};

struct CHARACTERMODEL_s {
  u32 pad00;
  struct NUHGOBJ *hierarchy; // 0x04
  void **model_data_a;       // 0x08
  void **model_data_b;       // 0x0c
};

struct APICHARACTERMODEL {
  u16 model_id; // 0x00
  union {
    u8 flags;
    u8 area : 1;
  }; // 0x02
  u8 field_0x3;                // 0x03
  void *hierarchy;             // 0x04
  void **model_data_a;         // 0x08
  void **model_data_b;         // 0x0c
  void **model_data_c;         // 0x10
  u8 points_of_interest[0x50]; // 0x14
  i32 geometry_size;           // 0x64
  i32 animation_size;          // 0x68
};

struct APICHARDATA {
  u32 pad00;
  u32 model_flags; // 0x04
  u8 pad08[0x48 - 0x08];
};

struct APICHARACTERSYS_s {
  i32 character_count;       // 0x00
  i32 model_capacity;        // 0x04
  i32 model_id_capacity;     // 0x08
  i32 permanent_model_count; // 0x0c
  i32 loaded_model_count;    // 0x10
  i32 animation_capacity;    // 0x14
  APICHARACTERMODEL *models; // 0x18
  i16 *playermodelids;       // 0x1c
  APICHARDATA *char_data;    // 0x20
  void *animations;          // 0x24
  u32 pad28[(0x34 - 0x28) / 4];
  void *set_creature_lights; // 0x34
};

// GLOBAL: LEGOBATMAN 0x00a94740
extern APICHARACTERSYS_s *apicharsys;

extern "C" f32 NuAnimEndFrame(void *animation_data);

// FUNCTION: LEGOBATMAN 0x00595fb0
f32 AnimEndFrame(CHARACTERMODEL_s *model, i32 animation) {
  if (model != 0 && animation >= 0 &&
      animation < apicharsys->model_id_capacity &&
      model->model_data_b[animation] != 0)
    return NuAnimEndFrame(model->model_data_b[animation]);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00595ff0
u32 AnimFlags(CHARACTERMODEL_s *model, i32 animation) {
  if (animation != -1 && model->model_data_b[animation] != 0)
    return ((CHARACTERANIM_s *)model->model_data_a[animation])->flags;
  return 0;
}

// GLOBAL: LEGOBATMAN 0x0095ea5c
static i32 AnimBlendMode = 1;

// FUNCTION: LEGOBATMAN 0x00596020
void SetAnimBlendMode(i32 mode) { AnimBlendMode = mode; }

// FUNCTION: LEGOBATMAN 0x00596030
i32 GetAnimBlendMode(void) { return AnimBlendMode; }

struct APIOBJECT {
  u32 pad000[0x80 / 4];
  NUVEC collision_position; // 0x80
  u32 pad8c[(0x1dc - 0x8c) / 4];
  f32 bounds_radius;      // 0x1dc
  f32 bounds_half_height; // 0x1e0
  u32 pad1e4;
  unsigned __int64 collision_identity_mask; // 0x1e8
  unsigned __int64 collision_contact_mask;  // 0x1f0
  u32 pad1f8;
  u32 flags; // 0x1fc, bit 0 = in use
  u32 pad200[(0x230 - 0x200) / 4];
  f32 view_distance; // 0x230
  u32 pad234;
  f32 max_view_height;         // 0x238
  f32 min_view_height;         // 0x23c
  f32 ai_visibility_extension; // 0x240
  u32 pad244[(0x258 - 0x244) / 4];
  u8 pad258;
  u8 index; // 0x259
  u8 pad25a[0x264 - 0x25a];
  APIOBJECT *collision_link;                 // 0x264
  unsigned __int64 collision_exclusion_mask; // 0x268
};

struct APIOBJECTSYS_s {
  u32 object_size;                    // 0x00
  APIOBJECT *objects;                 // 0x04
  unsigned __int64 line_of_sight[64]; // 0x08
  i32 los_cursor_source;              // 0x208
  i32 los_cursor_target;              // 0x20c
  u32 los_flags;                      // 0x210
  u32 pad214;
};

// FUNCTION: LEGOBATMAN 0x00596040
APIOBJECTSYS_s *APIObjectSysInit(i32 size, variptr_u *buf, variptr_u *buf_end) {
  APIOBJECTSYS_s *system =
      (APIOBJECTSYS_s *)AISysBufferAlloc(buf, buf_end, sizeof(APIOBJECTSYS_s));
  if (system != 0) {
    memset(system, 0, sizeof(*system));
    if (size != 0) {
      system->objects = (APIOBJECT *)AISysBufferAlloc(buf, buf_end, size * 64);
      if (system->objects != 0) {
        system->object_size = size;
        memset(system->objects, 0, size * 64);
      }
    }
  }
  return system;
}

// FUNCTION: LEGOBATMAN 0x005960b0
void FUN_005960b0(APIOBJECT *object, u8 index, i32 enable) {
  if (enable != 0) {
    object->flags |= 1;
    object->index = index;
  } else {
    object->flags &= ~1;
  }
}

// FUNCTION: LEGOBATMAN 0x005960e0
APIOBJECT *APIObjectCreate(APIOBJECTSYS_s *system) {
  i32 index;
  APIOBJECT *object;
  if (system != 0 && system->object_size != 0) {
    object = system->objects;
    for (index = 0; index < 64;
         ++index, object = (APIOBJECT *)((u8 *)object + system->object_size)) {
      if ((object->flags & 1) == 0) {
        memset(object, 0, system->object_size);
        object->flags |= 1;
        object->index = index;
        return object;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00596130
void APIObjectRemoveFromLOSTable(APIOBJECTSYS_s *system, APIOBJECT *source,
                                 APIOBJECT *target) {
  if (source != 0) {
    system->line_of_sight[source->index] &=
        ~((unsigned __int64)1 << target->index);
  } else {
    system->line_of_sight[target->index] = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00596180
void APIObjectDestroy(APIOBJECTSYS_s *system, APIOBJECT *object) {
  if (system == 0 || object == 0 || system->object_size == 0)
    return;
  if (system->line_of_sight != 0) {
    APIOBJECT *other = system->objects;
    for (i32 i = 0; i < 64; i++) {
      if ((other->flags & 1) != 0)
        APIObjectRemoveFromLOSTable(system, other, object);
      other = (APIOBJECT *)((u8 *)other + system->object_size);
    }
    APIObjectRemoveFromLOSTable(system, 0, object);
  }
  memset(object, 0, system->object_size);
}

// FUNCTION: LEGOBATMAN 0x005961f0
void APIObjectDestroyAll(APIOBJECTSYS_s *system) {
  if (system != 0)
    memset(system->objects, 0, system->object_size * 64);
}

u32 NuRandInt(void);

#include "gameobject_unk.h"

i32 NewRayCast(NUVEC *position, NUVEC *movement, f32 radius, i32 scan_flags);

void NuVecScale(NUVEC *dst, NUVEC *src, f32 scale);

f32 APIObjectSafeDivide(f32 a, f32 b);

void NuVecAdd(NUVEC *dst, const NUVEC *a, const NUVEC *b);
void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/apiobject.c
// FUNCTION: LEGOBATMAN 0x00596210
i32 QuickNewRayCast(NUVEC *position, NUVEC *movement, f32 radius,
                    i32 scan_flags, f32 max_distance, f32 step) {
  f32 distance;
  i32 hit;
  NUVEC direction;
  NUVEC travelled;
  NUVEC current;
  NUVEC segment;
  if (step > 0.0f) {
    distance = movement->x * movement->x + movement->y * movement->y +
               movement->z * movement->z;
    if (distance > max_distance * max_distance) {
      return 0;
    }
    if (distance < step * step) {
      return NewRayCast(position, movement, radius, scan_flags);
    }
    distance = NuFsqrt(distance);
    NuVecScale(&direction, movement, APIObjectSafeDivide(1.0f, distance));
    travelled.z = travelled.y = travelled.x = 0.0f;
    current = *position;
    while (distance > 0.0f) {
      if (distance >= step) {
        NuVecScale(&segment, &direction, step);
        distance -= step;
      } else {
        NuVecScale(&segment, &direction, distance);
        distance = 0.0f;
      }
      hit = NewRayCast(&current, &segment, radius, scan_flags);
      if (hit != 0) {
        NuVecAdd(movement, &travelled, &segment);
        return hit;
      }
      NuVecAdd(&current, &current, &segment);
      NuVecAdd(&travelled, &travelled, &segment);
    }
    return 0;
  } else {
    return NewRayCast(position, movement, radius, scan_flags);
  }
}

// from saga-pc gameapi/apiobject.c
// FUNCTION: LEGOBATMAN 0x00596400
void APIObjectLOSChecks(APIOBJECTSYS_s *system, i32 checks, i32 source_count,
                        APIOBJECT **sources, i32 target_count,
                        APIOBJECT **targets, f32 ray_step) {
  i32 source_visible;
  i32 target_visible;
  i32 initial_target;
  i32 initial_source;
  APIOBJECT *target;
  APIOBJECT *source;
  i32 target_index;
  i32 source_index;
  NUVEC difference;
  f32 distance_squared;
  f32 source_range;
  f32 target_range;
  if (system == NULL || checks == 0 || source_count == 0 || target_count == 0) {
    goto done;
  }
  if (system->los_cursor_source >= source_count) {
    system->los_cursor_source = 0;
    ++system->los_cursor_target;
  }
  if (system->los_cursor_target >= target_count) {
    system->los_cursor_target = 0;
  }
  initial_target = system->los_cursor_target;
  initial_source = system->los_cursor_source;
  do {
    target = targets[system->los_cursor_target];
    target_index = target->index;
    do {
      source = sources[system->los_cursor_source];
      source_index = source->index;
      NuVecSub(&difference, &target->collision_position,
               &source->collision_position);
      distance_squared =
          difference.z * difference.z +
          (difference.x * difference.x + difference.y * difference.y);
      source_range = source->view_distance + target->ai_visibility_extension;
      target_range = target->view_distance + source->ai_visibility_extension;
      if ((source->flags & 0x200)) {
        source_visible = 1;
      } else if (((source->flags & 0x4000) || (target->flags & 0x4000)) &&
                 (system->line_of_sight[source_index] &
                  ((unsigned __int64)1 << target->index)) != 0 &&
                 distance_squared < source_range * source_range) {
        source_visible = 1;
      } else if (distance_squared < source_range * source_range &&
                 difference.y - target->bounds_half_height <
                     source->max_view_height &&
                 difference.y + target->bounds_half_height >
                     source->min_view_height) {
        source_visible = 1;
      } else {
        source_visible = 0;
      }
      if ((target->flags & 0x200)) {
        target_visible = 1;
      } else if (((target->flags & 0x4000) || (source->flags & 0x4000)) &&
                 (system->line_of_sight[target_index] &
                  ((unsigned __int64)1 << source->index)) != 0 &&
                 distance_squared < target_range * target_range) {
        target_visible = 1;
      } else if (distance_squared < target_range * target_range &&
                 -difference.y - source->bounds_half_height <
                     target->max_view_height &&
                 source->bounds_half_height - difference.y >
                     target->min_view_height) {
        target_visible = 1;
      } else {
        target_visible = 0;
      }
      if ((source_visible | target_visible) != 0) {
        if ((system->los_flags & 1) || (target->flags & 0x400) ||
            (source->flags & 0x400)) {
          if (source_visible != 0) {
            system->line_of_sight[source_index] |= (unsigned __int64)1
                                                   << target_index;
          } else {
            system->line_of_sight[source_index] &=
                ~((unsigned __int64)1 << target_index);
          }
          if (target_visible != 0) {
            system->line_of_sight[target_index] |= (unsigned __int64)1
                                                   << source_index;
          } else {
            system->line_of_sight[target_index] &=
                ~((unsigned __int64)1 << source_index);
          }
        } else if (QuickNewRayCast(&source->collision_position, &difference,
                                   0.0f, 0, 100.0f, ray_step) == 0) {
          if (source_visible != 0) {
            system->line_of_sight[source_index] |= (unsigned __int64)1
                                                   << target_index;
          } else {
            system->line_of_sight[source_index] &=
                ~((unsigned __int64)1 << target_index);
          }
          if (target_visible != 0) {
            system->line_of_sight[target_index] |= (unsigned __int64)1
                                                   << source_index;
          } else {
            system->line_of_sight[target_index] &=
                ~((unsigned __int64)1 << source_index);
          }
        } else {
          if (source_visible != 0 && (source->flags & 0x400)) {
            system->line_of_sight[source_index] |= (unsigned __int64)1
                                                   << target_index;
          } else {
            system->line_of_sight[source_index] &=
                ~((unsigned __int64)1 << target_index);
          }
          if (target_visible != 0 && (target->flags & 0x400)) {
            system->line_of_sight[target_index] |= (unsigned __int64)1
                                                   << source_index;
          } else {
            system->line_of_sight[target_index] &=
                ~((unsigned __int64)1 << source_index);
          }
        }
      } else {
        system->line_of_sight[target_index] &=
            ~((unsigned __int64)1 << source_index);
        system->line_of_sight[source_index] &=
            ~((unsigned __int64)1 << target_index);
      }
      ++system->los_cursor_source;
      --checks;
      if (checks == 0) {
        goto done;
      }
      if (initial_source == system->los_cursor_source &&
          initial_target == system->los_cursor_target) {
        goto done;
      }
    } while (system->los_cursor_source < source_count);
    system->los_cursor_source = 0;
    ++system->los_cursor_target;
    if (system->los_cursor_target >= target_count) {
      system->los_cursor_target = 0;
    }
    if (system->los_cursor_source == initial_source &&
        initial_target == system->los_cursor_target) {
      goto done;
    }
  } while (checks != 0);
done:;
}

// from saga-pc gameapi/apiobject.c
// FUNCTION: LEGOBATMAN 0x005968b0
void APIObjectVelocities(GameObject_s *object) {
  f32 horizontal_squared;
  f32 absolute_velocity;
  u32 bits;

  if (object->velocity.x == 0.0f && object->velocity.z == 0.0f) {
    object->horizontal_velocity_magnitude = 0.0f;
    absolute_velocity = object->velocity.y;
    bits = *(u32 *)&absolute_velocity & 0x7fffffff;
    object->velocity_magnitude = *(f32 *)&bits;
    return;
  }

  horizontal_squared = object->velocity.x * object->velocity.x +
                       object->velocity.z * object->velocity.z;
  object->horizontal_velocity_magnitude = NuFsqrt(horizontal_squared);
  if (object->velocity.y == 0.0f) {
    object->velocity_magnitude = object->horizontal_velocity_magnitude;
  } else {
    object->velocity_magnitude =
        NuFsqrt(object->velocity.y * object->velocity.y + horizontal_squared);
  }
}

extern f32 MINFORCEAPART;
extern f32 MAXFORCEAPART;
f32 NuVecDot(NUVEC *a, NUVEC *b);
f32 NuVecNorm(NUVEC *out, NUVEC *v);
#define U64_PAIR(x) (x)

// FUNCTION: LEGOBATMAN 0x00596960
i32 APIObjectCollision(GameObject_s *first, GameObject_s *second) {
  f32 force;
  NUVEC normal;
  f32 first_speed;
  i32 unused;
  f32 value;
  f32 first_dot;
  i32 already_touching;
  f32 first_weight;
  f32 second_weight;
  i32 second_radius;
  NUVEC *first_position = &first->v98;
  NUVEC *second_position = &second->v98;
  NUVEC first_component;
  f32 second_dot;
  f32 second_speed;
  f32 radius_sum;
  NUVEC second_component;
  NUVEC average;
  if ((U64_PAIR(first->collide_with) & U64_PAIR(second->collide_mask)) != 0 ||
      (U64_PAIR(second->collide_with) & U64_PAIR(first->collide_mask)) != 0) {
    already_touching = 1;
  } else {
    already_touching = 0;
  }
  U64_PAIR(first->collide_with) |= U64_PAIR(second->collide_mask);
  U64_PAIR(second->collide_with) |= U64_PAIR(first->collide_mask);
  second_radius = second->scaled_radius;
  radius_sum = first->scaled_radius + second->scaled_radius;
  value = radius_sum;
  if (value > 0.0f) {
    f32 temp13;
    temp13 = first->scaled_radius;
    first_weight = temp13 / value * 2.0f;
    second_weight = 2.0f - first_weight;
  } else {
    first_weight = second_weight = 1.0f;
  }
  if (already_touching == 0) {
    if ((first->flags1f8 & 0x80) != 0) {
      return 2;
    }
    if ((second->flags1f8 & 0x80) != 0) {
      return 2;
    }
    NuVecSub(&normal, second_position, first_position);
    NuVecNorm(&normal, &normal);
    first_speed = NuFsqrt(first->velocity.x * first->velocity.x +
                          first->velocity.y * first->velocity.y +
                          first->velocity.z * first->velocity.z);
    if (first_speed == 0.0f) {
      value = 0.0f;
    } else {
      value = 1.0f / first_speed;
    }
    first_component.x = value * first->velocity.x;
    first_component.y = value * first->velocity.y;
    first_component.z = value * first->velocity.z;
    second_speed = NuFsqrt((second->velocity.z * second->velocity.z) +
                           ((second->velocity.y * second->velocity.y) +
                            (second->velocity.x * second->velocity.x)));
    if (second_speed == 0.0f) {
      value = 0.0f;
    } else {
      value = 1.0f / second_speed;
    }
    second_component.x = second->velocity.x * value;
    second_component.y = second->velocity.y * value;
    second_component.z = second->velocity.z * value;
    first_dot = NuVecDot(&first_component, &normal);
    second_dot = NuVecDot(&second_component, &normal);
    value = first_dot * first_speed;
    first_component.x = normal.x * value;
    first_component.y = normal.y * value;
    first_component.z = normal.z * value;
    value = second_dot * second_speed;
    second_component.x = normal.x * value;
    second_component.y = normal.y * value;
    second_component.z = normal.z * value;
    if (first->dont_push != 0 && second->dont_push == 0) {
      second->velocity.x +=
          (first_component.x - second_component.x) * first_weight * 2.0f;
      second->velocity.y +=
          (first_component.y - second_component.y) * first_weight * 2.0f;
      second->velocity.z +=
          (first_component.z - second_component.z) * first_weight * 2.0f;
    } else if (first->dont_push == 0 && second->dont_push != 0) {
      first->velocity.x +=
          (second_component.x - first_component.x) * second_weight * 2.0f;
      first->velocity.y +=
          (second_component.y - first_component.y) * second_weight * 2.0f;
      first->velocity.z +=
          (second_component.z - first_component.z) * second_weight * 2.0f;
    } else {
      first->velocity.x +=
          (second_component.x - first_component.x) * second_weight;
      first->velocity.y +=
          (second_component.y - first_component.y) * second_weight;
      first->velocity.z +=
          (second_component.z - first_component.z) * second_weight;
      second->velocity.x +=
          (first_component.x - second_component.x) * first_weight;
      second->velocity.y +=
          (first_component.y - second_component.y) * first_weight;
      second->velocity.z +=
          (first_component.z - second_component.z) * first_weight;
    }
    return 2;
  }
  if ((first->flags1f8 & 0x80) != 0) {
    return 1;
  }
  if ((second->flags1f8 & 0x80) != 0) {
    return 1;
  }
  average.x = 0.5f * (second->velocity.x + first->velocity.x);
  average.y = 0.5f * (second->velocity.y + first->velocity.y);
  average.z = 0.5f * (second->velocity.z + first->velocity.z);
  if (first_position->x != second_position->x ||
      first_position->y != second_position->y ||
      first_position->z != second_position->z) {
    NuVecSub(&normal, second_position, first_position);
    NuVecNorm(&normal, &normal);
    value = NuFsqrt(average.x * average.x + average.y * average.y +
                    average.z * average.z);
    if (value < MINFORCEAPART) {
      value = MINFORCEAPART;
    } else if (value > MAXFORCEAPART) {
      value = MAXFORCEAPART;
    }
    force = 3.0f;
    value = value * (3.0 / 2.1f);
    NuVecScale(&normal, &normal, value);
    if (first->dont_push != 0 && second->dont_push == 0) {
      NuVecAdd(&second->velocity, &average, &normal);
      NuVecAdd(&second->velocity, &average, &normal);
    } else if (first->dont_push == 0 && second->dont_push != 0) {
      NuVecSub(&first->velocity, &average, &normal);
      NuVecSub(&first->velocity, &average, &normal);
    } else {
      NuVecSub(&first->velocity, &average, &normal);
      NuVecAdd(&second->velocity, &average, &normal);
    }
  }
  return 1;
}

static f32 NuSinApprox(i32 angle);

struct Unk596f10Obj {
  char pad0[0x68];
  f32 f68;
  char pad6c[4];
  f32 f70;
  char pad74[0x1fc - 0x74];
  u32 bit0 : 1;
  u32 bit1 : 1;
  f32 f200;
  char pad204[4];
  f32 f208;
};

// FUNCTION: LEGOBATMAN 0x00596f10
static void FUN_00596f10(Unk596f10Obj *a, Unk596f10Obj *b) {
  // The equal-speed case uses the pair the other way round (stack slots).
  f32 u, v;
  u16 angle = (u16)(i32)(NuRandFloat() * 65536.0);
  if (a->bit1 && !b->bit1) {
    u = NuSinApprox(angle) * 4.0;
    b->f68 = u;
    v = NuSinApprox(angle + 0x4000) * 4.0;
    b->f70 = v;
    b->f200 = u;
    b->f208 = v;
    a->f200 = a->f68;
    a->f208 = a->f70;
  } else if (!a->bit1 && b->bit1) {
    u = NuSinApprox(angle) * 4.0;
    a->f68 = u;
    v = NuSinApprox(angle + 0x4000) * 4.0;
    a->f70 = v;
    a->f200 = u;
    a->f208 = v;
    b->f200 = b->f68;
    b->f208 = b->f70;
  } else {
    v = NuSinApprox(angle) * 2.0f;
    a->f68 = v;
    u = NuSinApprox(angle + 0x4000) * 2.0f;
    a->f70 = u;
    a->f200 = v;
    a->f208 = u;
    b->f68 = -v;
    b->f70 = -a->f70;
    b->f200 = b->f68;
    b->f208 = b->f70;
  }
}

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

struct APIOBJECT_s;

// GLOBAL: LEGOBATMAN 0x0095ea60
extern i32 g_unk0095ea60;
// GLOBAL: LEGOBATMAN 0x00a9473c
extern f32 (*g_unk00a9473c)(f32, f32, f32);
// GLOBAL: LEGOBATMAN 0x00851084
extern const f32 g_unk00851084;

// FUNCTION: LEGOBATMAN 0x00597080
i32 FUN_00597080(APIOBJECT_s *first_api, APIOBJECT_s *second_api) {
  GameObject_s *second = (GameObject_s *)second_api;
  f32 value;
  f32 distance = 0.0f;
  i32 already_touching;
  GameObject_s *first = (GameObject_s *)first_api;
  f32 first_weight = 0.0f;
  NUVEC *first_position = &first->v98;
  NUVEC *second_position = &second->v98;
  f32 first_dot;
  f32 second_dot;
  NUVEC normal;
  NUVEC first_component;
  NUVEC second_component;
  NUVEC average;
  f32 second_speed;
  f32 first_speed;
  f32 second_weight;
  if ((U64_PAIR(first->collide_with) & U64_PAIR(second->collide_mask)) != 0 ||
      (U64_PAIR(second->collide_with) & U64_PAIR(first->collide_mask)) != 0) {
    already_touching = 1;
  } else {
    already_touching = 0;
  }
  U64_PAIR(first->collide_with) |= U64_PAIR(second->collide_mask);
  U64_PAIR(second->collide_with) |= U64_PAIR(first->collide_mask);
  value = first->scaled_radius + second->scaled_radius;
  if (value > 0.0f) {
    first_weight = first->scaled_radius / value * 2.0f;
    second_weight = 2.0f - first_weight;
  } else {
    first_weight = second_weight = 1.0f;
  }
  if (g_unk0095ea60 > distance &&
      ((first->flags1f8 & 0x100000) != 0 ||
       (second->flags1f8 & 0x100000) != 0) &&
      g_unk00a9473c != 0) {
    f32 dx = second->position.x - first->position.x;
    f32 dz = second->position.z - first->position.z;
    u16 angle = (u16)(i32)((dx == 0.0f && dz == 0.0f) ? NuRandFloat() * 65536.0
                                                      : NuAtan2D(dx, dz));
    NUVEC push;
    push.x = NuSinApprox(angle) * 1.5;
    push.z = NuSinApprox(angle + 0x4000) * 1.5;
    if (!second->dont_push) {
      second->velocity.x =
          g_unk00a9473c(second->velocity.x, push.x, g_unk00851084);
      second->velocity.z =
          g_unk00a9473c(second->velocity.z, push.z, g_unk00851084);
      ((Unk596f10Obj *)second)->f200 = second->velocity.x;
      ((Unk596f10Obj *)second)->f208 = second->velocity.z;
    }
    if (!first->dont_push) {
      first->velocity.x =
          g_unk00a9473c(first->velocity.x, -push.x, g_unk00851084);
      first->velocity.z =
          g_unk00a9473c(first->velocity.z, -push.z, g_unk00851084);
      ((Unk596f10Obj *)first)->f200 = first->velocity.x;
      ((Unk596f10Obj *)first)->f208 = first->velocity.z;
    }
    return already_touching ? 1 : 2;
  }
  if (already_touching == 0) {
    if ((first->flags1f8 & 0x80) != 0) {
      return 2;
    }
    if ((second->flags1f8 & 0x80) != 0) {
      return 2;
    }
    if (NuFabs(second_position->x - first_position->x) < (f64)0.0001f &&
        NuFabs(second_position->z - first_position->z) < (f64)0.0001f &&
        NuFabs(first->previous_velocity.x) < (f64)0.0001f &&
        NuFabs(first->previous_velocity.z) < (f64)0.0001f &&
        NuFabs(second->previous_velocity.x) < (f64)0.0001f &&
        NuFabs(second->previous_velocity.z) < (f64)0.0001f) {
      FUN_00596f10((Unk596f10Obj *)first, (Unk596f10Obj *)second);
      return 2;
    }
    normal.x = second_position->x - first_position->x;
    normal.z = second_position->z - first_position->z;
    distance = NuFsqrt(normal.x * normal.x + normal.z * normal.z);
    if (distance == 0.0f) {
      value = 0.0f;
    } else {
      value = 1.0f / distance;
    }
    normal.x *= value;
    normal.z *= value;
    first_speed =
        NuFsqrt(first->previous_velocity.x * first->previous_velocity.x +
                first->previous_velocity.z * first->previous_velocity.z);
    if (first_speed == 0.0f) {
      value = 0.0f;
    } else {
      value = 1.0f / first_speed;
    }
    first_component.x = first->previous_velocity.x * value;
    first_component.z = first->previous_velocity.z * value;
    second_speed =
        NuFsqrt(second->previous_velocity.x * second->previous_velocity.x +
                second->previous_velocity.z * second->previous_velocity.z);
    if (second_speed == 0.0f) {
      value = 0.0f;
    } else {
      value = 1.0f / second_speed;
    }
    second_component.x = second->previous_velocity.x * value;
    second_component.z = second->previous_velocity.z * value;
    first_dot = first_component.x * normal.x + first_component.z * normal.z;
    second_dot = second_component.x * normal.x + second_component.z * normal.z;
    value = first_dot * first_speed;
    first_component.x = normal.x * value;
    first_component.z = normal.z * value;
    value = second_dot * second_speed;
    second_component.x = normal.x * value;
    second_component.z = normal.z * value;
    if (first->dont_push && !second->dont_push) {
      second->velocity.x +=
          (first_component.x - second_component.x) * first_weight * 2.0;
      second->velocity.z +=
          (first_component.z - second_component.z) * first_weight * 2.0;
    } else if (!first->dont_push && second->dont_push) {
      first->velocity.x +=
          (second_component.x - first_component.x) * second_weight * 2.0;
      first->velocity.z +=
          (second_component.z - first_component.z) * second_weight * 2.0;
    } else {
      first->velocity.x +=
          (second_component.x - first_component.x) * second_weight;
      first->velocity.z +=
          (second_component.z - first_component.z) * second_weight;
      second->velocity.x +=
          (first_component.x - second_component.x) * first_weight;
      second->velocity.z +=
          (first_component.z - second_component.z) * first_weight;
    }
    ((Unk596f10Obj *)first)->f200 = first->velocity.x;
    ((Unk596f10Obj *)first)->f208 = first->velocity.z;
    ((Unk596f10Obj *)second)->f200 = second->velocity.x;
    ((Unk596f10Obj *)second)->f208 = second->velocity.z;
    return 2;
  }
  if ((first->flags1f8 & 0x80) != 0) {
    return 1;
  }
  if ((second->flags1f8 & 0x80) != 0) {
    return 1;
  }
  if (NuFabs(second_position->x - first_position->x) < (f64)0.0001f &&
      NuFabs(second_position->z - first_position->z) < (f64)0.0001f &&
      NuFabs(first->previous_velocity.x) < (f64)0.0001f &&
      NuFabs(first->previous_velocity.z) < (f64)0.0001f &&
      NuFabs(second->previous_velocity.x) < (f64)0.0001f &&
      NuFabs(second->previous_velocity.z) < (f64)0.0001f) {
    FUN_00596f10((Unk596f10Obj *)first, (Unk596f10Obj *)second);
    return 1;
  }
  average.x = 0.5 * (first->previous_velocity.x + second->previous_velocity.x);
  average.z = 0.5 * (first->previous_velocity.z + second->previous_velocity.z);
  if (first_position->x != second_position->x ||
      first_position->z != second_position->z) {
    normal.x = second_position->x - first_position->x;
    normal.z = second_position->z - first_position->z;
    value = NuFdiv(1.0f, NuFsqrt(normal.x * normal.x + normal.z * normal.z));
    normal.x *= value;
    normal.z *= value;
    if (normal.x == 0.0f && normal.z == 0.0f) {
      FUN_00596f10((Unk596f10Obj *)first, (Unk596f10Obj *)second);
      return 1;
    }
    value = NuFsqrt(average.x * average.x + average.z * average.z);
    if (value < MINFORCEAPART) {
      value = MINFORCEAPART;
    } else if (value > MAXFORCEAPART) {
      value = MAXFORCEAPART;
    }
    value = value * (3.0 / 2.1f);
    normal.x *= value;
    normal.z *= value;
    if (first->dont_push && !second->dont_push) {
      second->velocity.x = average.x + normal.x * 2.0;
      second->velocity.z = average.z + normal.z * 2.0;
    } else if (!first->dont_push && second->dont_push) {
      first->velocity.x = average.x - normal.x * 2.0;
      first->velocity.z = average.z - normal.z * 2.0;
    } else {
      first->velocity.x = average.x - normal.x;
      first->velocity.z = average.z - normal.z;
      second->velocity.x = average.x + normal.x;
      second->velocity.z = average.z + normal.z;
    }
    ((Unk596f10Obj *)first)->f200 = first->velocity.x;
    ((Unk596f10Obj *)first)->f208 = first->velocity.z;
    ((Unk596f10Obj *)second)->f200 = second->velocity.x;
    ((Unk596f10Obj *)second)->f208 = second->velocity.z;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00597a90
void APIObjectCollisions(i32 count, APIOBJECT **objects, NUVEC *minimums,
                         NUVEC *maximums,
                         i32 (*collide)(APIOBJECT *, APIOBJECT *)) {
  i32 outer;
  i32 inner;
  APIOBJECT **first;
  APIOBJECT **second;
  NUVEC *first_min;
  NUVEC *first_max;
  NUVEC *second_min;
  NUVEC *second_max;
  NUVEC *second_position;
  NUVEC *first_position;
  f32 dx;
  f32 dy;
  f32 dz;
  f32 distance_squared;
  f32 radius;
  if (collide == NULL) {
    return;
  }
  for (outer = 1, second = objects + outer, second_min = minimums + outer,
      second_max = maximums + outer;
       outer < count; ++outer, ++second, ++second_min, ++second_max) {
    second_position = &(*second)->collision_position;
    for (inner = 0, first = objects + inner, first_min = minimums + inner,
        first_max = maximums + inner;
         inner < outer; ++inner, ++first, ++first_min, ++first_max) {
      if ((*first)->collision_link == *second ||
          (*second)->collision_link == *first) {
        goto no_collision;
      }
      if (((unsigned __int64)1 << (*second)->index) &
          (*first)->collision_exclusion_mask) {
        goto no_collision;
      }
      if (((unsigned __int64)1 << (*first)->index) &
          (*second)->collision_exclusion_mask) {
        goto no_collision;
      }
      if (first_min->x > second_max->x || first_max->x < second_min->x ||
          first_min->z > second_max->z || first_max->z < second_min->z ||
          first_min->y > second_max->y || first_max->y < second_min->y) {
        goto no_collision;
      }
      first_position = &(*first)->collision_position;
      dx = second_position->x - first_position->x;
      dy = second_position->y - first_position->y;
      dz = second_position->z - first_position->z;
      if ((*first)->bounds_radius != (*first)->bounds_half_height ||
          (*second)->bounds_radius != (*second)->bounds_half_height) {
        dy = ((*second)->bounds_radius + (*first)->bounds_radius) /
             ((*second)->bounds_half_height + (*first)->bounds_half_height) *
             dy;
      }
      radius = (*second)->bounds_radius + (*first)->bounds_radius;
      distance_squared = dx * dx + dy * dy + dz * dz;
      if (distance_squared < radius * radius) {
        collide(*first, *second);
        continue;
      }
    no_collision:
      (*first)->collision_contact_mask &= ~(*second)->collision_identity_mask;
      (*second)->collision_contact_mask &= ~(*first)->collision_identity_mask;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00597d60
i32 ParticlesPerFrame(f32 particles_per_frame, f32 frame_time) {
  i32 scaled_count =
      (i32)(frame_time * 60.0f * (particles_per_frame * 65536.0f));
  i32 count = 0;
  while (scaled_count >= 0x10000) {
    scaled_count -= 0x10000;
    ++count;
  }
  if ((i32)(NuRandInt() >> 16) < scaled_count)
    ++count;
  return count;
}

// FUNCTION: LEGOBATMAN 0x00597db0
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time) {
  return ParticlesPerFrame(particles_per_second / 60.0f, frame_time);
}

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00595ea0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00595ec0
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x00595f00
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00595fa0
static f32 NuCosApprox(i32 angle);

// FUNCTION: LEGOBATMAN 0x00597e10
i32 FindGameDebris(APIDEBRISSYS_s *debris_sys, char *name) {
  for (i32 index = debris_sys->named_count; index < debris_sys->capacity;
       ++index) {
    if (NuStrICmp(name, debris_sys->entries[index].name) == 0)
      return index;
  }
  return -1;
}

struct DEBRISTYPE_s {
  char name[16]; // 0x00
};

// GLOBAL: LEGOBATMAN 0x00a28cb4
extern i32 EDPP_MAX_TYPES;

// GLOBAL: LEGOBATMAN 0x00a28cb8
extern DEBRISTYPE_s **debtab;

i32 LookupDebrisEffectPage(char *name, i32 page);
extern "C" i32 LookupDebrisEffectPageOnly(char *name, char page);

// FUNCTION: LEGOBATMAN 0x00597e60
APIDEBRISSYS_s *InitGameDebris(variptr_u *cursor, variptr_u end, i32 count,
                               i32 flags, char **names, i32 page) {
  APIDEBRISSYS_s *sys = (APIDEBRISSYS_s *)((cursor->addr + 0xf) & ~0xf);
  cursor->addr = (cursor->addr + 0xf) & ~0xf;
  cursor->addr += sizeof(*sys);
  if (sys != 0) {
    memset(sys, 0, sizeof(*sys));
    sys->capacity = count;
    sys->named_count = flags;
    sys->entries = (APIDEBRISENTRY_s *)((cursor->addr + 0xf) & ~0xf);
    cursor->addr = (cursor->addr + 0xf) & ~0xf;
    cursor->addr += count * sizeof(*sys->entries);
    if (sys->entries != 0) {
      memset(sys->entries, -1, count * sizeof(*sys->entries));

      i32 i;
      for (i = 0; i < sys->named_count; i++) {
        NuStrCpy(sys->entries[i].name, names[i]);
        sys->entries[i].effect = -1;
        sys->entries[i].effect =
            LookupDebrisEffectPage(sys->entries[i].name, page);
      }
      for (i32 j = 1; i < sys->capacity && j < EDPP_MAX_TYPES; j++) {
        sys->entries[i].effect = -1;
        if (debtab[j] != 0) {
          NuStrCpy(sys->entries[i].name, debtab[j]->name);
          sys->entries[i].effect =
              LookupDebrisEffectPageOnly(sys->entries[i].name, page);
          i++;
        }
      }
      for (; i < sys->capacity; i++)
        sys->entries[i].effect = -1;
      return sys;
    }
  }
  return 0;
}

void AddFiniteShotDebrisEffect(i32 *handle, i32 effect, nuvec_s *position,
                               i32 count);

// FUNCTION: LEGOBATMAN 0x00597fc0
i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position) {
  if (type >= 0 && type < system->capacity &&
      system->entries[type].effect != -1) {
    i32 handle = -1;
    AddFiniteShotDebrisEffect(&handle, system->entries[type].effect, position,
                              1);
    return 1;
  }
  return 0;
}

void AddFiniteShotDebrisEffect2(i32 *handle, i32 effect, nuvec_s *position,
                                nuvec_s *emitter_momentum,
                                nuvec_s *particle_momentum, i32 count);

// FUNCTION: LEGOBATMAN 0x00598010
i32 AddGameDebrisMomentum(APIDEBRISSYS_s *system, i32 type, nuvec_s *position,
                          nuvec_s *emitter_momentum,
                          nuvec_s *particle_momentum) {
  if (type >= 0 && type < system->capacity &&
      system->entries[type].effect != -1) {
    i32 handle = -1;
    AddFiniteShotDebrisEffect2(&handle, system->entries[type].effect, position,
                               emitter_momentum, particle_momentum, 1);
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00598070
i32 AddGameDebrisXYZ(APIDEBRISSYS_s *system, i32 type, f32 x, f32 y, f32 z) {
  if (type >= 0 && type < system->capacity &&
      system->entries[type].effect != -1) {
    i32 handle = -1;
    nuvec_s position = {x, y, z};
    AddFiniteShotDebrisEffect(&handle, system->entries[type].effect, &position,
                              1);
    return 1;
  }
  return 0;
}

void AddVariableShotDebrisEffect(i32 effect, nuvec_s *position, i32 count,
                                 i16 z_rotation, i16 y_rotation);

// FUNCTION: LEGOBATMAN 0x005980e0
i32 AddGameDebrisRot(APIDEBRISSYS_s *system, i32 type, nuvec_s *position,
                     i32 count, u16 z_rotation, u16 y_rotation) {
  if (type >= 0 && type < system->capacity &&
      system->entries[type].effect != -1 && count > 0) {
    AddVariableShotDebrisEffect(system->entries[type].effect, position, count,
                                z_rotation, y_rotation);
    return 1;
  }
  return 0;
}

void AddVariableShotDebrisEffectMtx3(i32 effect, nuvec_s *position,
                                     nuvec_s *momentum, i32 count,
                                     numtx_s *orientation, numtx_s *matrix);

// GLOBAL: LEGOBATMAN 0x00ad3b60
extern nuvec_s nuvec_zero;

void NuMtxSetRotationX(numtx_s *m, i32 angle);
void NuMtxMulR(numtx_s *out, numtx_s *a, numtx_s *b);

// FUNCTION: LEGOBATMAN 0x00598130
i32 AddGameDebrisMtx(APIDEBRISSYS_s *system, i32 type, nuvec_s *position,
                     i32 count, numtx_s *matrix) {
  if (type >= 0 && type < system->capacity &&
      system->entries[type].effect != -1 && count > 0) {
    numtx_s orientation;
    NuMtxSetRotationX(&orientation, 0x4000);
    NuMtxMulR(&orientation, &orientation, matrix);
    AddVariableShotDebrisEffectMtx3(system->entries[type].effect, position,
                                    &nuvec_zero, count, &orientation,
                                    &numtx_identity);
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005981c0
i32 AddGameDebrisMom(APIDEBRISSYS_s *system, i32 type, nuvec_s *position,
                     i32 count, nuvec_s *momentum) {
  if (type >= 0 && type < system->capacity &&
      system->entries[type].effect != -1 && count > 0) {
    nuvec_s zero = {0.0f, 0.0f, 0.0f};
    if (momentum == 0)
      momentum = &zero;
    AddVariableShotDebrisEffectMtx3(system->entries[type].effect, position,
                                    momentum, count, 0, 0);
    return 1;
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x02a14dc8
void (*APIObjPlaySfxByIdFn)(i32, nuvec_s *);

// FUNCTION: LEGOBATMAN 0x00598230
void SetAPIObjPlaySfxByIdFn(void (*play_sfx)(i32, nuvec_s *)) {
  APIObjPlaySfxByIdFn = play_sfx;
}

struct Unk598240Effect {
  i16 character_id;      // 0x00
  i16 debris_id;         // 0x02
  i16 action_id;         // 0x04
  u8 bits_on;            // 0x06
  u8 bits_off;           // 0x07
  f32 frame[2];          // 0x08
  u8 particle_rate;      // 0x10
  u8 flags_0x11;         // 0x11
  u8 pad12[2];           // 0x12
  u32 flags;             // 0x14
  u32 locators;          // 0x18
  u8 pad1c[0x20 - 0x1c]; // 0x1c
  u8 random;             // 0x20
  u8 particle_count;     // 0x21
  i16 sound_id;          // 0x22
  f32 minimum;           // 0x24
  f32 maximum;           // 0x28
};

struct Unk598240Object {
  u8 pad000[0x50];
  APICHARACTERMODEL *character_model; // 0x50
  u8 pad054[0x5c - 0x54];
  NUVEC position; // 0x5c
  NUVEC velocity; // 0x68
  u8 pad074[0x80 - 0x74];
  NUVEC collision_position; // 0x80
  NUVEC start_position;     // 0x8c
  u8 pad098[0x17c - 0x98];
  f32 bottom; // 0x17c
  u8 pad180[0x21c - 0x180];
  f32 floor_height; // 0x21c
  f32 water_height; // 0x220
  u8 pad224[0x228 - 0x224];
  f32 velocity_magnitude;            // 0x228
  f32 horizontal_velocity_magnitude; // 0x22c
  u8 pad230[0x246 - 0x230];
  u16 y_rotation; // 0x246
  u8 pad248[0x24c - 0x248];
  u8 player_slot;       // 0x24c
  u8 ground_flags;      // 0x24d
  u8 pad24e[4];         // 0x24e
  u8 is_underwater;     // 0x252
  u8 water_intersects;  // 0x253
  u8 model_draw_result; // 0x254
  u8 effect_flags;      // 0x255
};

void Unk_00528a10(void);

// from saga-pc gameapi/apiobject.c (AddAnimEffects)
// FUNCTION: LEGOBATMAN 0x00598240
void FUN_00598240(APICHARACTERMODEL *layers, void *character_data,
                  ANIMPACKET_s *packet, NUMTX *locator_matrices,
                  Unk598240Object *obj, Unk598240Effect *effect, i32 paused,
                  f32 frametime, void (*footprint)(void *, void *, i32, i32),
                  APIDEBRISSYS_s *debris_sys) {
  i32 animation_id;
  f32 animation_time;

  if (paused != 0 || effect == 0) {
    return;
  }

  if (packet->blending != 0 && packet->blend_animation_b >= 0 &&
      packet->blend_animation_b < apicharsys->model_id_capacity &&
      layers->model_data_b[packet->blend_animation_b] != 0) {
    animation_id = packet->blend_animation_b;
    animation_time = packet->blend_target_time;
  } else if (packet->blending != 0 && packet->blend_animation_a >= 0 &&
             packet->blend_animation_a < apicharsys->model_id_capacity &&
             layers->model_data_b[packet->blend_animation_a] != 0) {
    animation_id = packet->blend_animation_a;
    animation_time = packet->blend_source_time;
  } else if (packet->blending == 0 && packet->animation_index >= 0 &&
             packet->animation_index < apicharsys->model_id_capacity &&
             layers->model_data_b[packet->animation_index] != 0) {
    animation_id = packet->animation_index;
    animation_time = packet->current_time;
  } else {
    return;
  }

  for (; effect->character_id != -1; ++effect) {
    i32 active;
    i32 i;
    i32 locator_count;
    i32 position_count;
    NUVEC position;
    NUVEC locator_positions[20];
    i32 locator_indices[20];

    if (animation_id != effect->action_id) {
      continue;
    }

    if (obj != 0) {
      if ((effect->flags & 0x400) != 0 && obj->player_slot == 255) {
        continue;
      }
      if ((effect->flags & 0x10) != 0 && (obj->ground_flags & 2) == 0) {
        continue;
      }
      if ((effect->flags & 0x40) != 0 && obj->is_underwater != 0) {
        continue;
      }
      if ((effect->flags & 0x20) != 0 && obj->is_underwater == 0) {
        continue;
      }
      if ((effect->flags & 0x80) != 0 && obj->water_intersects == 0) {
        continue;
      }
      if ((effect->flags & 0x3000000) != 0 &&
          (obj->model_draw_result == 0 || (obj->ground_flags & 2) == 0)) {
        continue;
      }
    } else if ((effect->flags & 0x3000000) != 0) {
      continue;
    }

    active = 0;
    if ((effect->flags & 4) != 0) {
      if ((effect->flags_0x11 & 0x10) == 0 || packet->blending == 0) {
        active = 1;
      }
    } else if ((effect->flags & 8) != 0) {
      if (effect->frame[1] > 1.0f && effect->frame[1] < effect->frame[0]) {
        active = animation_time >= effect->frame[0] ||
                 animation_time <= effect->frame[1];
      } else {
        active =
            animation_time >= effect->frame[0] &&
            (effect->frame[1] <= 1.0f || (effect->frame[1] > effect->frame[0] &&
                                          animation_time <= effect->frame[1]));
      }
    } else {
      i32 event;
      for (event = 0; event < 2; ++event) {
        if (effect->frame[event] <= 1.0f) {
          continue;
        }
        if ((packet->flags & 8) == 0) {
          if (animation_time > effect->frame[event]) {
            if (packet->previous_time <= effect->frame[event] ||
                ((packet->flags & 2) != 0 &&
                 packet->previous_time > animation_time)) {
              active = 1;
            }
          } else if ((packet->flags & 2) != 0 &&
                     packet->previous_time > animation_time &&
                     packet->previous_time <= effect->frame[event]) {
            active = 1;
          }
        } else if (animation_time < effect->frame[event]) {
          if (packet->previous_time >= effect->frame[event]) {
            active = 1;
          }
        } else if ((packet->flags & 2) != 0 &&
                   packet->previous_time < animation_time &&
                   packet->previous_time >= effect->frame[event]) {
          active = 1;
        }
      }
    }
    if (active == 0) {
      continue;
    }

    position.z = position.y = position.x = 0.0f;
    locator_count = 0;
    for (i = 0; i < 20; ++i) {
      if ((effect->locators & (1 << i)) == 0 ||
          ((void **)layers->points_of_interest)[i] == 0) {
        continue;
      }
      locator_indices[locator_count] = i;
      locator_positions[locator_count] = *(NUVEC *)&locator_matrices[i].m30;
      if (locator_count == 0 || (effect->flags & 0x800) != 0) {
        NuVecAdd(&position, &position, (NUVEC *)&locator_matrices[i].m30);
      }
      ++locator_count;
    }
    if (locator_count > 0 && (effect->flags & 0x800) != 0) {
      NuVecScale(&position, &position, 1.0f / (f32)locator_count);
    }
    position_count = locator_count;
    if ((effect->flags & 0x1000) != 0 && obj != 0) {
      position.x = obj->position.x;
      position.y = obj->bottom;
      position.z = obj->position.z;
      position_count = 1;
      locator_count = 0;
    }
    if (obj != 0) {
      if (position_count == 0) {
        locator_positions[0] = obj->position;
        position = obj->position;
        position_count = 1;
        if ((effect->flags & 0x2000) != 0 && obj->floor_height != 2000000.0) {
          position.y = obj->floor_height + 0.005f;
        } else if ((effect->flags & 0x4000) != 0 &&
                   obj->water_height != 2000000.0) {
          position.y = obj->water_height + 0.005f;
        }
      } else if ((effect->flags & 0x2000) != 0 &&
                 obj->floor_height != 2000000.0) {
        for (i = 0; i < locator_count; ++i) {
          locator_positions[i].y = obj->floor_height + 0.005f;
        }
      } else if ((effect->flags & 0x4000) != 0 &&
                 obj->water_height != 2000000.0) {
        for (i = 0; i < locator_count; ++i) {
          locator_positions[i].y = obj->water_height + 0.005f;
        }
      }
    }

    if (footprint != 0 && locator_count == 0 &&
        (effect->flags & 0x3000000) != 0) {
      footprint(&obj->position, obj, effect->flags & 0x1000000, 1);
    } else if (footprint != 0 && position_count > 0 &&
               (effect->flags & 0x3000000) != 0) {
      for (i = 0; i < locator_count; ++i) {
        i32 locator_index = locator_indices[i];
        if (((void **)obj->character_model
                 ->points_of_interest)[locator_index] != 0) {
          footprint(&locator_matrices[locator_index], obj,
                    effect->flags & 0x1000000, 0);
        }
      }
    }

    if (obj != 0) {
      if (effect->bits_on != 0) {
        obj->effect_flags |= effect->bits_on;
      }
      if (effect->bits_off != 0) {
        obj->effect_flags &= ~effect->bits_off;
      }
    }
    if (position_count > 0 && obj != 0 &&
        (((effect->flags & 0x40) != 0 && obj->is_underwater != 0) ||
         ((effect->flags & 0x20) != 0 && obj->is_underwater == 0))) {
      continue;
    }

    if (obj != 0) {
      if ((effect->flags & 0x100000) != 0) {
        if (obj->velocity_magnitude < effect->minimum) {
          goto checkpoint;
        }
      } else if ((effect->flags & 0x40000) != 0) {
        if (obj->horizontal_velocity_magnitude < effect->minimum) {
          goto checkpoint;
        }
      }
      if ((effect->flags & 0x200000) != 0) {
        if (obj->velocity_magnitude > effect->maximum) {
          goto checkpoint;
        }
      } else if ((effect->flags & 0x80000) != 0) {
        if (obj->horizontal_velocity_magnitude > effect->maximum) {
          goto checkpoint;
        }
      }
    }

    if (position_count != 0 && debris_sys != 0 && effect->debris_id != -1 &&
        effect->debris_id < debris_sys->capacity) {
      if ((effect->flags & 1) != 0) {
        i32 count =
            effect->particle_rate > 0
                ? ((effect->flags & 0x800000) != 0
                       ? ParticlesPerSecond(effect->particle_rate, frametime)
                       : ParticlesPerFrame(effect->particle_rate, frametime))
                : effect->particle_count;
        if (count < 0) {
          count = 1;
        }
        if (count > 0 && (effect->random == 0 ||
                          (i32)(NuRandInt() >> 16) <= (effect->random << 8))) {
          if ((effect->flags & 0x1000) != 0) {
            if ((effect->flags & 0x400000) != 0 && obj != 0) {
              AddGameDebrisMom(debris_sys, effect->debris_id, &position, count,
                               &obj->velocity);
            } else {
              AddGameDebrisRot(debris_sys, effect->debris_id, &position, count,
                               0, 0);
            }
          } else {
            u16 y_rotation = 0;
            u16 z_rotation = 0;
            if (obj != 0 && (effect->flags & 0x8000000) != 0) {
              if ((effect->flags_0x11 & 8) != 0) {
                y_rotation = 0;
                z_rotation = 0;
              } else {
                z_rotation = 0x4000;
                y_rotation = obj->y_rotation + 0x4000;
              }
            }
            if ((effect->flags & 0x800) != 0) {
              if ((effect->flags & 0x400000) != 0 && obj != 0) {
                AddGameDebrisMom(debris_sys, effect->debris_id, &position,
                                 count, &obj->velocity);
              } else {
                AddGameDebrisRot(debris_sys, effect->debris_id, &position,
                                 count, z_rotation, y_rotation);
              }
            } else if (locator_count != 0) {
              for (i = 0; i < locator_count; ++i) {
                if ((effect->flags & 0x400000) != 0 && obj != 0) {
                  NUVEC velocity;
                  NuVecSub(&velocity, &obj->position, &obj->start_position);
                  NuVecScale(&velocity, &velocity, 1.0f / frametime);
                  AddGameDebrisMom(debris_sys, effect->debris_id,
                                   &locator_positions[i], count, &velocity);
                } else if ((effect->flags & 0x4000000) != 0) {
                  AddGameDebrisMtx(debris_sys, effect->debris_id,
                                   &locator_positions[i], count,
                                   &locator_matrices[i]);
                } else {
                  AddGameDebrisRot(debris_sys, effect->debris_id,
                                   &locator_positions[i], count, z_rotation,
                                   y_rotation);
                }
              }
            } else {
              if ((effect->flags & 0x400000) != 0 && obj != 0) {
                AddGameDebrisMom(debris_sys, effect->debris_id, &position,
                                 count, &obj->velocity);
              } else {
                AddGameDebrisRot(debris_sys, effect->debris_id, &position,
                                 count, z_rotation, y_rotation);
              }
            }
          }
        }
      } else if ((effect->flags & 0x1000) != 0) {
        AddGameDebris(debris_sys, effect->debris_id, &position);
      } else if ((effect->flags & 0x800) != 0) {
        AddGameDebris(debris_sys, effect->debris_id, &position);
      } else if (locator_count != 0) {
        for (i = 0; i < position_count; ++i) {
          AddGameDebris(debris_sys, effect->debris_id, &locator_positions[i]);
        }
      } else {
        AddGameDebris(debris_sys, effect->debris_id, &position);
      }
    }
  checkpoint:
    Unk_00528a10();
    if (APIObjPlaySfxByIdFn != 0 && obj != 0 && effect->sound_id != -1) {
      APIObjPlaySfxByIdFn(effect->sound_id, (effect->flags & 0x8000) != 0
                                                ? &obj->collision_position
                                                : 0);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00598d80
void APICharacterModelReset(APICHARACTERMODEL *model) {
  model->flags &= 0xfe;
  model->model_id = 0;
  model->field_0x3 = 0;
  model->hierarchy = 0;
  if (apicharsys->model_id_capacity != 0) {
    memset(model->model_data_a, 0,
           apicharsys->model_id_capacity * sizeof(void *));
    memset(model->model_data_b, 0,
           apicharsys->model_id_capacity * sizeof(void *));
    memset(model->model_data_c, 0,
           apicharsys->model_id_capacity * sizeof(void *));
  }
  memset(model->points_of_interest, 0, sizeof(model->points_of_interest));
}

struct Unk598e00Entry {
  char pad0[0x30];
  i32 value;
};
struct Unk598e00Sys {
  char pad0[0x24];
  char *names;
  char pad1[4];
  i32 count;
};
extern Unk598e00Sys *g_unk00a94740;
extern i32 g_unk00a94744;
extern i32 g_unk00a94748;

static inline i32 CopyLen598e00(char *dst, const char *src) {
  i32 n = 0;
  while (src[n] != 0) {
    dst[n] = src[n];
    n++;
  }
  dst[n] = 0;
  return n;
}

// FUNCTION: LEGOBATMAN 0x00598e00
static i32 FUN_00598e00(char *name, char *buf, i32 flag) {
  if (name[0] == 'c' && name[1] == 'h' && name[2] == 'a' && name[3] == 'r' &&
      name[4] == 's' && name[5] == '\\') {
    name += 6;
  }
  i32 len = CopyLen598e00(buf, name);
  if (flag == 0) {
    len -= g_unk00a94744;
    buf[len] = 'a';
    buf[len + 1] = 0;
  } else {
    len -= g_unk00a94748;
    buf[len] = 'b';
    buf[len + 1] = 0;
  }
  Unk598e00Entry *e = (Unk598e00Entry *)g_unk00a94740->names;
  for (i32 i = 0; i < g_unk00a94740->count; i++, e++) {
    if (NuStrCmp(buf, (char *)e) == 0) {
      return e->value;
    }
  }
  return 0;
}

struct Unk598eb0Sys {
  char pad0[0x14];
  i32 capacity;
  char pad18[0x24 - 0x18];
  char *entries;
  i32 f28;
  i32 f2c;
  i32 f30;
};
void *FUN_007398c0(void *block, int tag);
#define SYS598EB0 ((Unk598eb0Sys *)g_unk00a94740)

// FUNCTION: LEGOBATMAN 0x00598eb0
static void *FUN_00598eb0(char *name, void *block, i32 flag, i32 tag,
                          i32 which) {
  char buf[0x40];
  i32 found = FUN_00598e00(name, buf, which);
  if (found != 0)
    return (void *)found;
  Unk598eb0Sys *s = SYS598EB0;
  if (s->f2c < s->capacity) {
    char *e = s->entries + s->f2c * 0x34;
    NuStrCpy(e, buf);
    void *r = FUN_007398c0(block, tag);
    *(void **)(e + 0x30) = r;
    if (r != 0) {
      if (flag != 0)
        SYS598EB0->f28 += 1;
      SYS598EB0->f2c += 1;
      SYS598EB0->f30 += 1;
    }
    return *(void **)(e + 0x30);
  }
  s->f30 += 1;
  return 0;
}

void *FUN_00737880(char *name, i32 *block, i32 tag);
i32 NuFileExists(char *name);

// FUNCTION: LEGOBATMAN 0x00598f60
static void *FUN_00598f60(char *name, i32 *block, i32 flag, i32 tag,
                          i32 which) {
  char buf[0x40];
  i32 found = FUN_00598e00(name, buf, which);
  if (found != 0)
    return (void *)found;
  if (!NuFileExists(name))
    return 0;
  Unk598eb0Sys *s = SYS598EB0;
  if (s->f2c < s->capacity) {
    char *e = s->entries + s->f2c * 0x34;
    NuStrCpy(e, buf);
    *block = (*block + 3) & ~3;
    void *r = FUN_00737880(name, block, tag);
    *(void **)(e + 0x30) = r;
    if (r != 0) {
      if (flag != 0)
        SYS598EB0->f28 += 1;
      SYS598EB0->f2c += 1;
      SYS598EB0->f30 += 1;
    }
    return *(void **)(e + 0x30);
  }
  s->f30 += 1;
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00a94754
extern i32 (*RedirectAnimFn)(char *dir, void *list, CHARACTERANIM_s *animation,
                             char *path);
// GLOBAL: LEGOBATMAN 0x00a94758
extern void *RedirectAnimList;
// GLOBAL: LEGOBATMAN 0x0095ea68
extern char RedirectAnimDir[];

// FUNCTION: LEGOBATMAN 0x00599030
void APIObjectRegisterAnimRedirect(i32 (*callback)(char *dir, void *list,
                                                   CHARACTERANIM_s *animation,
                                                   char *path),
                                   void *list, char *directory) {
  i32 length = NuStrLen(directory);
  RedirectAnimFn = callback;
  RedirectAnimList = list;
  if (length < 64) {
    NuStrCpy(RedirectAnimDir, directory);
    if (directory[length - 1] != '\\') {
      NuStrCat(RedirectAnimDir, "\\");
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00599090
void APIResetCharacterRemap(void) {
  for (i32 i = 0; i < apicharsys->character_count; ++i) {
    if ((apicharsys->char_data[i].model_flags & 2) == 0)
      apicharsys->playermodelids[i] = -1;
  }
}

struct Unk599260Idx {
  char pad0[8];
  i16 index;
};
void *FUN_00737650(u16 tag, char **pp);

struct Unk5990d0Entry {
  char *name;
  u32 flags;
  i16 idx;
};
struct Unk5990d0Tab {
  char pad0[8];
  void **a;
  void **b;
  void **c;
};
extern i32 DAT_00a9475c;
extern char DAT_00869030[];

// FUNCTION: LEGOBATMAN 0x005990d0
static void FUN_005990d0(i32 *block, char *str, Unk5990d0Tab *tab,
                         Unk5990d0Entry *e, i32 flag, i32 tag, char *str2) {
  char buf[0x60];
  if (DAT_00a9475c == 0)
    return;
  u32 f = e->flags;
  if (flag != 0) {
    if ((f & 1) != 0)
      goto go;
    return;
  } else if ((f & 1) != 0)
    return;
go:
  if ((f & 0x400) != 0)
    return;
  if ((f & 0xc) == 0)
    return;
  if (tab->a[e->idx] != 0 || tab->b[e->idx] != 0 || tab->c[e->idx] != 0)
    return;
  if (f & 4) {
    NuStrCpy(buf, DAT_00869030);
    NuStrCat(buf, e->name);
    NuStrCat(buf, str);
    tab->b[e->idx] = FUN_00598f60(buf, block, flag, tag, 0);
  }
  if (e->flags & 8) {
    NuStrCpy(buf, DAT_00869030);
    NuStrCat(buf, e->name);
    NuStrCat(buf, str2);
    tab->c[e->idx] = FUN_00598f60(buf, block, flag, tag, 1);
  }
  if (tab->b[e->idx] != 0 || tab->c[e->idx] != 0)
    tab->a[e->idx] = e;
}

// FUNCTION: LEGOBATMAN 0x00599260
static void FUN_00599260(char *sys, char *name, char *h, u16 tag,
                         Unk599260Idx *idx, i32 flag) {
  char buf[0x40];
  char *hp = h;
  u32 *magic = (u32 *)(hp + 4);
  char *esi = (*magic & 0xffffff00) == 0x414e4900 ? (char *)magic : hp;
  if (*(u8 *)(esi + 0x12) == 0) {
    FUN_00737650(tag, &hp);
    *(u8 *)(esi + 0x12) = 1;
  }
  (*(char ***)(sys + 0xc))[idx->index] = esi;
  Unk598eb0Sys *s = SYS598EB0;
  if (s->f2c < s->capacity) {
    char *e = s->entries + s->f2c * 0x34;
    FUN_00598e00(name, buf, 0);
    *(void **)(e + 0x30) = (*(char ***)(sys + 0xc))[idx->index];
    NuStrCpy(e, buf);
    if (flag != 0)
      SYS598EB0->f28 += 1;
    SYS598EB0->f2c += 1;
    SYS598EB0->f30 += 1;
  } else {
    s->f30 += 1;
  }
}

extern "C" int NuFileExtConvert(char *dest, char *path, i32 size);
void *NuFilePakLoad(char *filepath, VARIPTR *buf, VARIPTR buf_end,
                    i32 alignment);
i32 NuFilePakGetItem(void *hdr_ptr, char *item_name);
i32 NuFilePakGetItemInfo(void *hdr_ptr, i32 item_handle, void **addr,
                         i32 *size);
i32 NuFilePakSetItemRequired(void *hdr_ptr, i32 item_handle, i32 required);
i32 NuFilePakCondenseTo(void *hdr_ptr, VARIPTR *buf);
i32 NuFilePakCondense(void *hdr_ptr);
void *FUN_00732530(char *path, VARIPTR *buf, VARIPTR buf_end);
void *NuHGobjGetPOI(void *object, u8 index);
void FUN_00595e80(...);
void FUN_00595e90(...);

// GLOBAL: LEGOBATMAN 0x00a9474c
extern i32 g_unk00a9474c;
// GLOBAL: LEGOBATMAN 0x00a94750
extern i32 g_unk00a94750;
// FUNCTION: LEGOBATMAN 0x00599350
void APILoadCharacterModels(APICHARACTERMODELLIST_s *list, i32 append,
                            VARIPTR *buffer, VARIPTR buffer_end,
                            i32 area_models, void *pak_buffer,
                            void *pak_buffer_end, i32 state) {
  char animation_extension[0x20];
  char deformation_extension[0x20];
  char path[0x100];
  char directory[0x40];
  char remap[0x40];
  char pak_path[0x100];
  char directory_pack[0x100];
  char model_pack[0x100];
  VARIPTR scratch;
  VARIPTR scratch_end;
  APICHARACTERMODEL *model;
  CHARACTERDATA *character;
  CHARACTERANIM_s *animation;
  i32 model_index;
  i32 animation_id;
  i32 model_id;
  i32 i;
  i32 item;
  i32 found;
  i32 size;
  u32 start;
  void *pak;
  void *data;

  scratch_end.void_ptr = pak_buffer_end;
  NuFileExtConvert(animation_extension, ".an3", 10);
  NuStrCpy(deformation_extension, ".bsa");
  if (g_unk00a94744 == 0)
    g_unk00a94744 = NuStrLen(animation_extension);
  if (g_unk00a94748 == 0)
    g_unk00a94748 = NuStrLen(deformation_extension);
  if (g_unk00a9474c == 0) {
    APIResetCharacterRemap();
    model = apicharsys->models;
    for (model_index = 0; model_index < apicharsys->permanent_model_count;
         ++model_index, ++model) {
      for (animation_id = 0; animation_id < apicharsys->model_id_capacity;
           ++animation_id) {
        if ((model->model_data_b[animation_id] != 0 ||
             model->model_data_c[animation_id] != 0) &&
            (((CHARACTERANIM_s *)model->model_data_a[animation_id])->flags &
             1) == 0) {
          model->model_data_a[animation_id] = 0;
          model->model_data_b[animation_id] = 0;
          model->model_data_c[animation_id] = 0;
        }
      }
    }
    for (model_index = apicharsys->permanent_model_count;
         model_index < apicharsys->model_capacity; ++model_index, ++model)
      model->hierarchy = 0;
    apicharsys->loaded_model_count = apicharsys->permanent_model_count;
  }
  g_unk00a9474c = 0;
  if (list == 0)
    return;
  while ((model_id = list->model_id) != -1 &&
         apicharsys->loaded_model_count < apicharsys->model_capacity) {
    character = (CHARACTERDATA *)&apicharsys->char_data[model_id];
    NuStrCpy(directory, "chars\\");
    NuStrCat(directory, character->dir);
    NuStrCat(directory, "\\");
    if (apicharsys->playermodelids[model_id] != -1) {
      FUN_00595e90(character->name);
      ++list;
      continue;
    }
    if (area_models != 0 && list->load != 0)
      FUN_00595e90(character->name);
    else
      FUN_00595e90(character->name);
    model = &apicharsys->models[apicharsys->loaded_model_count];
    APICharacterModelReset(model);
    start = buffer->addr;
    NuStrCpy(path, directory);
    NuStrCpy(directory_pack, directory);
    NuStrCat(path, character->name);
    NuStrCat(directory_pack, character->dir);
    NuStrCpy(model_pack, path);
    NuStrCat(model_pack, ".fpk");
    NuStrCat(directory_pack, ".fpk");
    buffer->addr = (buffer->addr + 3) & ~3;
    NuStrCat(path, ".ghg");
    model->hierarchy = FUN_00732530(path, buffer, buffer_end);
    if (model->hierarchy == 0) {
      ++list;
      continue;
    }
    model->geometry_size = buffer->addr - start;
    for (i = 0; i < 20; ++i)
      ((void **)model->points_of_interest)[i] =
          NuHGobjGetPOI(model->hierarchy, (u8)i);
    start = buffer->addr;
    if (g_unk00a94750 == 0 && list->load != 0) {
      NuStrCpy(pak_path, directory_pack);
      scratch.void_ptr = pak_buffer;
      if (pak_buffer != 0)
        pak = NuFilePakLoad(pak_path, &scratch, scratch_end, 4);
      else
        pak = NuFilePakLoad(pak_path, buffer, buffer_end, 4);
      if (pak == 0) {
        NuStrCpy(pak_path, model_pack);
        if (pak_buffer != 0) {
          scratch.void_ptr = pak_buffer;
          pak = NuFilePakLoad(pak_path, &scratch, scratch_end, 4);
        } else {
          pak = NuFilePakLoad(pak_path, buffer, buffer_end, 4);
        }
      }
      if (pak != 0) {
        animation = area_models != 0 && list->load != 0
                        ? ((CHARACTERDATA *)&apicharsys->char_data[model_id])
                              ->animations
                        : 0;
        for (; animation != 0 && animation->name != 0; ++animation) {
          if ((animation->flags & 0x400) == 0 &&
              ((append != 0 && (animation->flags & 1) != 0) ||
               (append == 0 && (animation->flags & 1) == 0))) {
            if ((animation->flags & 4) != 0 &&
                model->model_data_b[animation->animation_id] == 0) {
              if (RedirectAnimFn == 0 ||
                  RedirectAnimFn(RedirectAnimDir, RedirectAnimList, animation,
                                 path) == 0) {
                NuStrCpy(path, directory);
                NuStrCat(path, animation->name);
              }
              NuStrCat(path, animation_extension);
              found = FUN_00598e00(path, remap, 0);
              if (found != 0) {
                model->model_data_b[animation->animation_id] = (void *)found;
              } else {
                item = NuFilePakGetItem(pak, path);
                if (item != 0) {
                  NuFilePakSetItemRequired(pak, item, 1);
                } else {
                  NuStrCpy(path, "chars\\commonanims\\");
                  NuStrCat(path, animation->name);
                  NuStrCat(path, animation_extension);
                  found = FUN_00598e00(path, remap, 0);
                  if (found != 0) {
                    model->model_data_b[animation->animation_id] =
                        (void *)found;
                  } else {
                    item = NuFilePakGetItem(pak, path);
                    if (item != 0)
                      NuFilePakSetItemRequired(pak, item, 1);
                  }
                }
              }
            }
            if ((animation->flags & 8) != 0 &&
                model->model_data_c[animation->animation_id] == 0) {
              if (RedirectAnimFn == 0 ||
                  RedirectAnimFn(RedirectAnimDir, RedirectAnimList, animation,
                                 path) == 0) {
                NuStrCpy(path, directory);
                NuStrCat(path, animation->name);
              }
              NuStrCat(path, deformation_extension);
              found = FUN_00598e00(path, remap, 1);
              if (found != 0) {
                model->model_data_c[animation->animation_id] = (void *)found;
              } else {
                item = NuFilePakGetItem(pak, path);
                if (item != 0) {
                  NuFilePakSetItemRequired(pak, item, 1);
                } else {
                  NuStrCpy(path, "chars\\commonanims\\");
                  NuStrCat(path, animation->name);
                  NuStrCat(path, deformation_extension);
                  found = FUN_00598e00(path, remap, 1);
                  if (found != 0) {
                    model->model_data_c[animation->animation_id] =
                        (void *)found;
                  } else {
                    item = NuFilePakGetItem(pak, path);
                    if (item != 0)
                      NuFilePakSetItemRequired(pak, item, 1);
                  }
                }
              }
            }
            if (model->model_data_a[animation->animation_id] == 0 &&
                (model->model_data_b[animation->animation_id] != 0 ||
                 model->model_data_c[animation->animation_id] != 0))
              model->model_data_a[animation->animation_id] = animation;
          }
        }
        if (pak_buffer != 0)
          NuFilePakCondenseTo(pak, buffer);
        else
          buffer->addr -= NuFilePakCondense(pak);
        animation = area_models != 0 && list->load != 0
                        ? ((CHARACTERDATA *)&apicharsys->char_data[model_id])
                              ->animations
                        : 0;
        for (; animation != 0 && animation->name != 0; ++animation) {
          if ((animation->flags & 0x400) == 0 &&
              ((append != 0 && (animation->flags & 1) != 0) ||
               (append == 0 && (animation->flags & 1) == 0))) {
            if ((animation->flags & 4) != 0 &&
                model->model_data_b[animation->animation_id] == 0) {
              if (RedirectAnimFn == 0 ||
                  RedirectAnimFn(RedirectAnimDir, RedirectAnimList, animation,
                                 path) == 0) {
                NuStrCpy(path, directory);
                NuStrCat(path, animation->name);
              }
              NuStrCat(path, animation_extension);
              item = NuFilePakGetItem(pak, path);
              if (item != 0 &&
                  NuFilePakGetItemInfo(pak, item, &data, &size) != 0) {
                FUN_00599260((char *)model, path, (char *)data, (u16)size,
                             (Unk599260Idx *)animation, append);
              } else {
                NuStrCpy(path, "chars\\commonanims\\");
                NuStrCat(path, animation->name);
                NuStrCat(path, animation_extension);
                item = NuFilePakGetItem(pak, path);
                if (item != 0 &&
                    NuFilePakGetItemInfo(pak, item, &data, &size) != 0)
                  FUN_00599260((char *)model, path, (char *)data, (u16)size,
                               (Unk599260Idx *)animation, append);
              }
            }
            if ((animation->flags & 8) != 0 &&
                model->model_data_c[animation->animation_id] == 0) {
              if (RedirectAnimFn == 0 ||
                  RedirectAnimFn(RedirectAnimDir, RedirectAnimList, animation,
                                 path) == 0) {
                NuStrCpy(path, directory);
                NuStrCat(path, animation->name);
              }
              NuStrCat(path, deformation_extension);
              item = NuFilePakGetItem(pak, path);
              if (item != 0 &&
                  NuFilePakGetItemInfo(pak, item, &data, &size) != 0) {
                model->model_data_c[animation->animation_id] =
                    FUN_00598eb0(path, data, append, size, 1);
              } else {
                NuStrCpy(path, "chars\\commonanims\\");
                NuStrCat(path, animation->name);
                NuStrCat(path, deformation_extension);
                item = NuFilePakGetItem(pak, path);
                if (item != 0 &&
                    NuFilePakGetItemInfo(pak, item, &data, &size) != 0)
                  model->model_data_c[animation->animation_id] =
                      FUN_00598eb0(path, data, append, size, 1);
              }
            }
            if (model->model_data_a[animation->animation_id] == 0 &&
                (model->model_data_b[animation->animation_id] != 0 ||
                 model->model_data_c[animation->animation_id] != 0))
              model->model_data_a[animation->animation_id] = animation;
          }
        }
      }
    }
    animation =
        area_models != 0 && list->load != 0
            ? ((CHARACTERDATA *)&apicharsys->char_data[model_id])->animations
            : 0;
    for (; animation != 0 && animation->name != 0; ++animation) {
      if ((animation->flags & 0x400) == 0 &&
          ((append != 0 && (animation->flags & 1) != 0) ||
           (append == 0 && (animation->flags & 1) == 0))) {
        if ((animation->flags & 4) != 0 &&
            model->model_data_b[animation->animation_id] == 0) {
          if (RedirectAnimFn == 0 ||
              RedirectAnimFn(RedirectAnimDir, RedirectAnimList, animation,
                             path) == 0) {
            NuStrCpy(path, directory);
            NuStrCat(path, animation->name);
          }
          NuStrCat(path, animation_extension);
          model->model_data_b[animation->animation_id] =
              FUN_00598f60(path, (i32 *)buffer, append, buffer_end.addr, 0);
        }
        if ((animation->flags & 8) != 0 &&
            model->model_data_c[animation->animation_id] == 0) {
          if (RedirectAnimFn == 0 ||
              RedirectAnimFn(RedirectAnimDir, RedirectAnimList, animation,
                             path) == 0) {
            NuStrCpy(path, directory);
            NuStrCat(path, animation->name);
          }
          NuStrCat(path, deformation_extension);
          model->model_data_c[animation->animation_id] =
              FUN_00598f60(path, (i32 *)buffer, append, buffer_end.addr, 1);
        }
        if (model->model_data_a[animation->animation_id] == 0 &&
            (model->model_data_b[animation->animation_id] != 0 ||
             model->model_data_c[animation->animation_id] != 0))
          model->model_data_a[animation->animation_id] = animation;
        FUN_005990d0((i32 *)buffer, animation_extension, (Unk5990d0Tab *)model,
                     (Unk5990d0Entry *)animation, append, buffer_end.addr,
                     deformation_extension);
      }
    }
    if (buffer->addr >= buffer_end.addr)
      FUN_00595e80((buffer->addr - buffer_end.addr) / 1024, character->name);
    model->model_id = (u16)model_id;
    model->area = area_models != 0 && list->load != 0 ? 1 : 0;
    model->animation_size = buffer->addr - start;
    apicharsys->playermodelids[model_id] = (i16)apicharsys->loaded_model_count;
    if (append != 0) {
      ++apicharsys->permanent_model_count;
      character->model_flags |= 2;
    }
    ++apicharsys->loaded_model_count;
    model->field_0x3 = (u8)state;
    ++list;
  }
}

// FUNCTION: LEGOBATMAN 0x0059a050
APICHARACTERMODEL *APICharacterLoaded(i32 character_id) {
  if (character_id != -1) {
    i16 model_index = apicharsys->playermodelids[character_id];
    if (model_index != -1)
      return &apicharsys->models[model_index];
  }
  return 0;
}

void NuHGobjDestroy(void *hierarchy);

// FUNCTION: LEGOBATMAN 0x0059a080
void APIDumpCharacterModels(i32 mode) {
  for (i32 i = mode != 0 ? 0 : apicharsys->permanent_model_count;
       i < apicharsys->loaded_model_count; i++) {
    if (apicharsys->models[i].hierarchy != 0)
      NuHGobjDestroy(apicharsys->models[i].hierarchy);
  }
}

// FUNCTION: LEGOBATMAN 0x0059a0d0
i16 FindAnimIX(CHARACTERDATA *character, char *name) {
  if (character != 0) {
    CHARACTERANIM_s *animation = character->animations;
    while (animation != 0 && animation->name != 0) {
      if (NuStrICmp(name, animation->name) == 0)
        return animation->animation_id;
      ++animation;
    }
  }
  return -1;
}

struct ANIMLOCATOR_s {
  u32 pad00[3];
  u16 pad0c;
  i8 playback_rate; // 0x0e
  u8 pad0f;
  u32 pad10;
  f32 blend_out_time; // 0x14
};

// GLOBAL: LEGOBATMAN 0x02a14db0
f32 animduration_blendouttime;

// FUNCTION: LEGOBATMAN 0x0059a110
f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                 f32 end_frame, i32 subtract_blend_out) {
  i16 model_id;
  APICHARACTERMODEL *model;
  ANIMLOCATOR_s *animation_info;
  f32 duration;
  if (character_id < 0 || character_id >= apicharsys->character_count) {
    return 0.0f;
  }
  if (animation < 0 || animation >= apicharsys->model_id_capacity) {
    return 0.0f;
  }
  model_id = apicharsys->playermodelids[character_id];
  if (model_id == -1) {
    return 0.0f;
  }
  model = &apicharsys->models[model_id];
  if (model->model_data_b[animation] == NULL) {
    return 0.0f;
  }
  duration = NuAnimEndFrame(model->model_data_b[animation]);
  if (start_frame >= 1.0f && duration > start_frame) {
    if (end_frame >= 1.0f && duration > end_frame && end_frame > start_frame) {
      duration = end_frame - start_frame;
    } else {
      duration -= start_frame;
    }
  } else if (end_frame >= 1.0f && duration > end_frame &&
             end_frame > start_frame) {
    duration = end_frame - 1.0f;
  } else {
    duration -= 1.0f;
  }
  animation_info = (ANIMLOCATOR_s *)model->model_data_a[animation];
  duration = (f32)((1.0 / ((f64)animation_info->playback_rate / 30.0)) *
                   (f64)(1.0f / 30.0f) * duration);
  animduration_blendouttime = animation_info->blend_out_time;
  if (subtract_blend_out) {
    duration -= animduration_blendouttime;
  }
  return duration;
}

struct NUHGOBJ {
  u8 pad000[0x190];
  i32 render_count; // 0x190
};

// FUNCTION: LEGOBATMAN 0x0059a270
i32 MakeLayerList_Index(CHARACTERMODEL_s *model, i16 *layers, u32 mask) {
  if (model == 0)
    return 0;
  i32 count = 0;
  u32 layer_bit = 1;
  for (i32 layer = 0; layer < 32 && model->hierarchy->render_count > layer;
       ++layer) {
    if ((mask & layer_bit) != 0) {
      *layers++ = (i16)layer;
      ++count;
    }
    layer_bit <<= 1;
  }
  return count;
}

// TCS layout, from saga-pc legoapi/items/base/apiobject.h
typedef struct CHARACTERANIM_CONFIG {
  char *name;             // 0x00
  u32 flags;              // 0x04
  i16 action_id;          // 0x08
  u8 load_group;          // 0x0a
  u8 priority;            // 0x0b
  u8 minimum_repetitions; // 0x0c
  u8 maximum_repetitions; // 0x0d
  i8 playback_rate;       // 0x0e
  i8 movement_rate_cap;   // 0x0f
  f32 blend_in_time;      // 0x10
  f32 blend_out_time;     // 0x14
  f32 movement_speed;     // 0x18
  u32 pad1c[2];           // 0x1c
  u8 event_frames[4];     // 0x24
} CHARACTERANIM_CONFIG;

// TCS layout, from saga-pc legoapi/items/base/apiobject.h
typedef struct CHARACTER_MODEL_LAYERS { // size 0x54
  i16 model_id;                         // 0x00
  u8 area : 1;                          // 0x02:0
  u8 state;                             // 0x03
  struct NUHGOBJ_EVAL *hierarchy;       // 0x04

  union { // size 0x4
    struct CHARACTER_ANIMATION_LOCATOR **animations;
    CHARACTERANIM_CONFIG **animation_configs;
  }; // 0x08

  union { // size 0x4
    void **action_animations;
    void **model_data_b;
  }; // 0x0c
  struct NUANIMDATA2 **model_data_c; // 0x10
  void *points_of_interest[16];      // 0x14
} CHARACTER_MODEL_LAYERS;

struct NUHGOBJ_EVAL;
void NuHGobjPOIMtx(NUHGOBJ_EVAL *object, u8 index, NUMTX *world_matrix,
                   NUMTX *joint_matrices, NUMTX *result);

struct PoiLayersAt59a2c0 {
  char pad0[4];
  NUHGOBJ_EVAL *eval;
  char pad8[0x14 - 8];
  void *poi[20];
};

// FUNCTION: LEGOBATMAN 0x0059a2c0
void StoreLocatorCoordinates(PoiLayersAt59a2c0 *layers, NUMTX *world,
                             NUMTX *joints, nuvec_s *vecs, NUMTX *mtxs) {
  NUMTX tmp;
  nuvec_s *vec;
  if (vecs != 0 || mtxs != 0) {
    i32 i;
    NUMTX *mtx = mtxs;
    vec = vecs;
    for (i = 0; i < 20; i++, vec++, mtx++) {
      if (layers->poi[i] != 0) {
        NuHGobjPOIMtx(layers->eval, (u8)i, world, joints, &tmp);
        if (vecs != 0) {
          *vec = *(nuvec_s *)&tmp.m30;
        }
        if (mtxs != 0) {
          *mtx = tmp;
        }
      }
    }
  }
}

struct DwaAnim;
// GLOBAL: LEGOBATMAN 0x0095ea64
extern i32 (*MakeLayerList)(CHARACTER_MODEL_LAYERS *, i16 *, u32);
void **NuHGobjEvalDwaBlend2(i32 count, i16 *indices, DwaAnim *animation_a,
                            f32 frame_a, DwaAnim *animation_b, f32 frame_b,
                            f32 blend);
void **FUN_007133c0(i32 count, i16 *indices, DwaAnim *animation, f32 frame);
void FUN_00713060(NUHGOBJ_EVAL *, i32, void *, NUMTX *);
void FUN_00737d60(i32 a, u32 *b, f32 c, i32 d, f32 e, f32 f, i32 g, i32 h,
                  i32 i);
struct ANI3_HEADER;
struct NUHGOBJ_JOINT_OVERRIDE;
void NuHGobjEvalAnim2(NUHGOBJ_EVAL *object, ANI3_HEADER *animation, f32 time,
                      i32 override_count, NUHGOBJ_JOINT_OVERRIDE *overrides,
                      NUMTX *matrices);

#define DWAC(i) ((DwaAnim *)model->model_data_c[i])
#define ANIB(i) ((ANI3_HEADER *)model->model_data_b[i])
#define MODOK(i, arr)                                                          \
  ((i) >= 0 && (i) < apicharsys->model_id_capacity && model->arr[i] != NULL)
// FUNCTION: LEGOBATMAN 0x0059a370
void EvalModelAnim(CHARACTER_MODEL_LAYERS *model, ANIMPACKET_s *packet,
                   NUMTX *world_matrix, NUMTX *joint_matrices,
                   void ***dwa_output, nuvec_s *locator_positions,
                   NUMTX *locator_matrices, u32 layer_mask) {
  i16 render_indices[32];
  i32 render_count = MakeLayerList(model, render_indices, layer_mask);
  if (render_count < 1) {
    return;
  }
  if (dwa_output != NULL) {
    if (packet->blending != 0 &&
        MODOK(packet->blend_animation_a, model_data_c) &&
        MODOK(packet->blend_animation_b, model_data_c)) {
      f32 fraction = packet->blend_elapsed / packet->blend_duration;
      *dwa_output = NuHGobjEvalDwaBlend2(
          render_count, render_indices, DWAC(packet->blend_animation_a),
          packet->blend_source_time, DWAC(packet->blend_animation_b),
          packet->blend_target_time, fraction);
    } else if (packet->blending != 0 &&
               MODOK(packet->blend_animation_b, model_data_c)) {
      *dwa_output = FUN_007133c0(render_count, render_indices,
                                 DWAC(packet->blend_animation_b),
                                 packet->blend_target_time);
    } else if (packet->blending != 0 &&
               MODOK(packet->blend_animation_a, model_data_c)) {
      *dwa_output = FUN_007133c0(render_count, render_indices,
                                 DWAC(packet->blend_animation_a),
                                 packet->blend_source_time);
    } else if (packet->blending == 0 &&
               MODOK(packet->animation_index, model_data_c)) {
      *dwa_output =
          FUN_007133c0(render_count, render_indices,
                       DWAC(packet->animation_index), packet->current_time);
    } else {
      *dwa_output = NULL;
    }
  }
  if (packet->blending != 0 && MODOK(packet->blend_animation_a, model_data_b) &&
      MODOK(packet->blend_animation_b, model_data_b)) {
    f32 fraction = packet->blend_elapsed / packet->blend_duration;
    FUN_00737d60(
        (i32)model->hierarchy, (u32 *)ANIB(packet->blend_animation_a),
        packet->blend_source_time, (i32)ANIB(packet->blend_animation_b),
        packet->blend_target_time, fraction, 0, 0, (i32)joint_matrices);
  } else if (packet->blending != 0 &&
             MODOK(packet->blend_animation_b, model_data_b)) {
    NuHGobjEvalAnim2(model->hierarchy, ANIB(packet->blend_animation_b),
                     packet->blend_target_time, 0, NULL, joint_matrices);
  } else if (packet->blending != 0 &&
             MODOK(packet->blend_animation_a, model_data_b)) {
    NuHGobjEvalAnim2(model->hierarchy, ANIB(packet->blend_animation_a),
                     packet->blend_source_time, 0, NULL, joint_matrices);
  } else if (packet->blending == 0 &&
             MODOK(packet->animation_index, model_data_b)) {
    NuHGobjEvalAnim2(model->hierarchy, ANIB(packet->animation_index),
                     packet->current_time, 0, NULL, joint_matrices);
  } else {
    FUN_00713060(model->hierarchy, 0, NULL, joint_matrices);
  }
  StoreLocatorCoordinates((PoiLayersAt59a2c0 *)model, world_matrix,
                          joint_matrices, locator_positions, locator_matrices);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/apiobject.c
// FUNCTION: LEGOBATMAN 0x0059a6d0
f32 BlendTimeBetweenAnims(CHARACTER_MODEL_LAYERS *model, i32 source_animation,
                          i32 target_animation) {
  f32 time;
  if (model->animation_configs[source_animation] == NULL) {
    return 0.0f;
  }
  if (model->animation_configs[target_animation] == NULL) {
    return 0.0f;
  }
  time = model->animation_configs[target_animation]->blend_in_time;
  if (model->animation_configs[source_animation]->blend_out_time < time) {
    time = model->animation_configs[source_animation]->blend_out_time;
  }
  return time;
}

// FUNCTION: LEGOBATMAN 0x0059a730
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation) {
  if (packet == 0)
    return;
  packet->requested_animation = animation;
  packet->previous_animation = packet->requested_animation;
  packet->animation_index = packet->previous_animation;
  packet->previous_time = 1.0f;
  packet->blend_target_time = packet->previous_time;
  packet->current_time = packet->blend_target_time;
  packet->blending = 0;
  packet->flags = 4;
  packet->overlay_animation = -1;
  packet->current_reversed = 0;
  packet->blend_source_reversed = 0;
  packet->blend_target_reversed = 0;
}

struct MINIANIMPACKET_s {
  f32 current_time;           // 0x00
  f32 previous_time;          // 0x04
  f32 blend_elapsed;          // 0x08
  f32 blend_duration;         // 0x0c
  f32 blend_source_time;      // 0x10
  f32 blend_target_time;      // 0x14
  u8 flags;                   // 0x18
  u8 blending;                // 0x19
  i16 blend_animation_a;      // 0x1a
  i16 blend_animation_b;      // 0x1c
  i16 current_animation_id;   // 0x1e
  i16 previous_animation_id;  // 0x20
  i16 requested_animation_id; // 0x22
};

// FUNCTION: LEGOBATMAN 0x0059a770
void ResetMiniAnimPacket(MINIANIMPACKET_s *packet, i32 animation) {
  if (packet != 0) {
    packet->requested_animation_id = animation;
    packet->previous_animation_id = packet->requested_animation_id;
    packet->current_animation_id = packet->previous_animation_id;
    packet->previous_time = 1.0f;
    packet->blend_target_time = packet->previous_time;
    packet->current_time = packet->blend_target_time;
    packet->blending = 0;
    packet->flags = 4;
  }
}

// FUNCTION: LEGOBATMAN 0x0059a7a0
void SetMiniAnimTimeRandom(CHARACTERMODEL_s *model, MINIANIMPACKET_s *packet) {
  if (model == 0 || packet == 0)
    return;
  if (model->model_data_b[packet->requested_animation_id] != 0)
    packet->current_time =
        NuRandFloat() *
            (NuAnimEndFrame(
                 model->model_data_b[packet->requested_animation_id]) -
             1.0f) +
        1.0f;
}

// FUNCTION: LEGOBATMAN 0x0059a7f0
void SetAnimTimeRandom(CHARACTERMODEL_s *model, ANIMPACKET_s *packet) {
  if (model == 0 || packet == 0)
    return;
  if (model->model_data_b[packet->requested_animation] != 0)
    packet->current_time =
        NuRandFloat() *
            (NuAnimEndFrame(model->model_data_b[packet->requested_animation]) -
             1.0f) +
        1.0f;
}

// FUNCTION: LEGOBATMAN 0x0059a840
f32 GetAnimTimeRandom(CHARACTERMODEL_s *model, i32 animation) {
  if (model == 0 || model->model_data_b[animation] == 0)
    return 0.0f;
  return NuRandFloat() *
             (NuAnimEndFrame(model->model_data_b[animation]) - 1.0f) +
         1.0f;
}

// FUNCTION: LEGOBATMAN 0x0059a890
static f32 UpdateAnimTimer(CHARACTER_MODEL_LAYERS *model, ANIMPACKET_s *packet,
                           i16 animation, f32 time, f32 frame_step,
                           f32 movement_speed, i32 report_events, u8 *reversed,
                           i32 backwards, f32 backwards_multiplier) {
  i32 looped = 0;
  f32 rate = model->animation_configs[animation]->playback_rate;
  f32 reference_speed = model->animation_configs[animation]->movement_speed;
  if (reference_speed > 0.0f) {
    f32 rate_cap;
    rate *= movement_speed / reference_speed;
    rate_cap = model->animation_configs[animation]->movement_rate_cap;
    if (rate < 0.0f) {
      if (rate_cap < 0.0f && rate < rate_cap) {
        rate = rate_cap;
      }
    } else if (rate_cap > 0.0f && rate > rate_cap) {
      rate = rate_cap;
    }
  }
  if (*reversed != 0) {
    rate *= -(frame_step * backwards_multiplier) / 30.0f;
  } else {
    rate *= frame_step / 30.0f;
  }
  time += rate;
  {
    const f32 end_frame = NuAnimEndFrame(model->model_data_b[animation]);

    if (rate < 0.0f) {
      if (report_events) {
        packet->flags |= 0x08;
      }
      if (time < 1.0f) {
        if ((model->animation_configs[animation]->flags & 2) != 0) {
          if (end_frame > 1.0f) {
            while (time < 1.0f) {
              time += end_frame - 1.0f;
            }
          } else {
            time = 1.0f;
          }
          if (report_events) {
            packet->flags |= 0x02;
          }
          looped = 1;
        } else {
          time = 1.0f;
          if (report_events) {
            packet->flags |= 0x01;
          }
        }
      }
    } else {
      if (time > end_frame) {
        if ((model->animation_configs[animation]->flags & 2) != 0) {
          if (end_frame > 1.0f) {
            while (time > end_frame) {
              time -= end_frame - 1.0f;
            }
          } else {
            time = 1.0f;
          }
          if (report_events) {
            packet->flags |= 0x02;
          }
          looped = 1;
        } else {
          time = end_frame;
          if (report_events) {
            packet->flags |= 0x01;
          }
        }
      }
    }
  }

  if (looped) {
    if (*reversed != 0 && backwards == 0) {
      *reversed = 0;
    } else if (*reversed == 0 && backwards != 0 &&
               (model->animation_configs[animation]->flags & 0x80) != 0) {
      *reversed = 1;
    }
  }
  return time;
}

// STUB: LEGOBATMAN 0x0059ab00
void UpdateAnimPacket(CHARACTER_MODEL_LAYERS *model, ANIMPACKET_s *packet,
                      f32 frame_step, f32 movement_speed, f32 blend_step,
                      f32 backwards_multiplier) {
  i32 backwards = 0;
  i32 interrupted_reversed = 0;
  i32 interrupted = 0;
  i32 paused;
  i32 force_restart;
  i32 index;
  i32 event;
  f32 time;
  f32 event_frame;
  if (movement_speed < 0.0f) {
    backwards = 1;
    movement_speed = -movement_speed;
  }

  if (model == NULL || packet == NULL) {
    return;
  }

  paused = packet->flags & 0x10;
  force_restart = packet->flags & 0x80;
  packet->flags = 0;
  packet->event_mask = 0;
  if (packet->blending != 0) {
    packet->previous_time = packet->blend_target_time;
  } else {
    packet->previous_time = packet->current_time;
  }
  if (frame_step == 0.0f) {
    packet->flags |= 0x20;
    return;
  }

  if (packet->overlay_animation == -1) {
    i32 transition = 0;
    if (packet->blending != 0) {
      if (packet->requested_animation != -1 &&
          packet->requested_animation != packet->blend_animation_b &&
          model->model_data_b[packet->requested_animation] != NULL &&
          model->animation_configs[packet->requested_animation]
                  ->blend_in_time == 0.0f) {
        packet->animation_index = packet->requested_animation;
        if (backwards != 0 &&
            model->model_data_b[packet->animation_index] != NULL &&
            (model->animation_configs[packet->animation_index]->flags & 0x80) !=
                0) {
          packet->current_reversed = 1;
          packet->current_time =
              NuAnimEndFrame(model->model_data_b[packet->animation_index]);
        } else {
          packet->current_reversed = 0;
          packet->current_time = 1.0f;
        }
        packet->blending = 0;
        packet->previous_time = packet->current_time;
        packet->flags |= 0x04;
      } else {
        packet->blend_elapsed += blend_step;
        if (packet->blend_elapsed >= packet->blend_duration) {
          packet->blending = 0;
          packet->animation_index = packet->blend_animation_b;
          packet->current_time = packet->blend_target_time;
          packet->current_reversed = packet->blend_target_reversed;
          packet->flags |= 0x40;
        } else if (AnimBlendMode == 1 &&
                   packet->requested_animation != packet->blend_animation_b &&
                   model->model_data_b[packet->requested_animation] != NULL) {
          if (packet->blend_elapsed < packet->blend_duration * 0.5f) {
            packet->previous_animation = packet->blend_animation_a;
            interrupted_reversed = (i8)packet->blend_source_reversed;
            interrupted = 1;
          } else {
            packet->previous_animation = packet->blend_animation_b;
            interrupted_reversed = (i8)packet->blend_target_reversed;
            packet->blend_source_time = packet->blend_target_time;
            interrupted = 1;
          }
          transition = 1;
        }
      }
    } else if (packet->requested_animation == packet->previous_animation &&
               !(force_restart != 0 &&
                 packet->requested_animation == packet->animation_index &&
                 model->model_data_b[packet->animation_index] != NULL)) {
      packet->animation_index = packet->requested_animation;
      packet->blending = 0;
    } else {
      transition = 1;
    }
    if (transition) {
      if (packet->previous_animation != -1 &&
          packet->requested_animation != -1 &&
          model->model_data_b[packet->previous_animation] != NULL &&
          model->model_data_b[packet->requested_animation] != NULL &&
          model->animation_configs[packet->previous_animation]->blend_out_time >
              blend_step &&
          model->animation_configs[packet->requested_animation]->blend_in_time >
              blend_step) {
        packet->blending = 1;
        packet->blend_animation_a = packet->previous_animation;
        packet->blend_source_reversed = (u8)interrupted_reversed;
        packet->blend_animation_b = packet->requested_animation;
        if (interrupted == 0) {
          packet->blend_source_time = packet->current_time;
        }
        packet->blend_source_reversed = packet->current_reversed;
        if ((model->animation_configs[packet->blend_animation_a]->flags & 2) !=
                0 &&
            (model->animation_configs[packet->blend_animation_b]->flags & 2) !=
                0 &&
            model->animation_configs[packet->blend_animation_a]
                    ->playback_rate ==
                model->animation_configs[packet->blend_animation_b]
                    ->playback_rate &&
            NuAnimEndFrame(model->model_data_b[packet->blend_animation_a]) ==
                NuAnimEndFrame(
                    model->model_data_b[packet->blend_animation_b])) {
          packet->blend_target_time = packet->blend_source_time;
          if (backwards != 0 &&
              model->model_data_b[packet->blend_animation_b] != NULL &&
              (model->animation_configs[packet->blend_animation_b]->flags &
               0x80) != 0) {
            packet->blend_target_reversed = 1;
          } else {
            packet->blend_target_reversed = 0;
          }
        } else if (backwards != 0 &&
                   model->model_data_b[packet->blend_animation_b] != NULL &&
                   (model->animation_configs[packet->blend_animation_b]->flags &
                    0x80) != 0) {
          packet->blend_target_reversed = 1;
          packet->blend_target_time =
              NuAnimEndFrame(model->model_data_b[packet->blend_animation_b]);
        } else {
          packet->blend_target_reversed = 0;
          packet->blend_target_time = 1.0f;
        }
        packet->blend_elapsed = 0.0f;
        packet->blend_duration =
            model->animation_configs[packet->blend_animation_b]->blend_in_time;
        if (model->animation_configs[packet->blend_animation_a]
                ->blend_out_time < packet->blend_duration) {
          packet->blend_duration =
              model->animation_configs[packet->blend_animation_a]
                  ->blend_out_time;
        }
        packet->flags |= 0x04;
      } else {
        packet->animation_index = packet->requested_animation;
        if (backwards != 0 &&
            model->model_data_b[packet->animation_index] != NULL &&
            (model->animation_configs[packet->animation_index]->flags & 0x80) !=
                0) {
          packet->current_reversed = 1;
          packet->current_time =
              NuAnimEndFrame(model->model_data_b[packet->animation_index]);
        } else {
          packet->current_reversed = 0;
          packet->current_time = 1.0f;
        }
        packet->blending = 0;
        packet->previous_time = packet->current_time;
        packet->flags |= 0x04;
      }
    }
  }

  if (packet->overlay_animation != -1) {
    if (model->model_data_b[packet->requested_animation] != NULL &&
        model->model_data_b[packet->overlay_animation] != NULL) {
      packet->blend_source_time = UpdateAnimTimer(
          model, packet, packet->requested_animation, packet->blend_source_time,
          frame_step, movement_speed, 0, &packet->blend_source_reversed,
          backwards, backwards_multiplier);
      packet->blend_target_time = UpdateAnimTimer(
          model, packet, packet->overlay_animation, packet->blend_target_time,
          frame_step, movement_speed, 1, &packet->blend_target_reversed,
          backwards, backwards_multiplier);
    }
  } else if (packet->blending != 0) {
    if (model->model_data_b[packet->blend_animation_a] != NULL &&
        model->model_data_b[packet->blend_animation_b] != NULL) {
      packet->blend_source_time = UpdateAnimTimer(
          model, packet, packet->blend_animation_a, packet->blend_source_time,
          frame_step, movement_speed, 0, &packet->blend_source_reversed,
          backwards, backwards_multiplier);
      packet->blend_target_time = UpdateAnimTimer(
          model, packet, packet->blend_animation_b, packet->blend_target_time,
          frame_step, movement_speed, 1, &packet->blend_target_reversed,
          backwards, backwards_multiplier);
    }
  } else if (packet->animation_index != -1 &&
             model->model_data_b[packet->animation_index] != NULL) {
    if (paused != 0) {
      frame_step = 0.0f;
    }
    packet->current_time = UpdateAnimTimer(
        model, packet, packet->animation_index, packet->current_time,
        frame_step, movement_speed, 1, &packet->current_reversed, backwards,
        backwards_multiplier);
  } else {
    i32 requested_animation;

    requested_animation = packet->requested_animation;
    ResetAnimPacket(packet, -1);
    packet->requested_animation = requested_animation;
  }

  if (packet->blending != 0 && MODOK(packet->blend_animation_b, model_data_b)) {
    index = packet->blend_animation_b;
    time = packet->blend_target_time;
  } else if (packet->blending != 0 &&
             MODOK(packet->blend_animation_a, model_data_b)) {
    index = packet->blend_animation_a;
    time = packet->blend_source_time;
  } else if (packet->blending == 0 &&
             MODOK(packet->animation_index, model_data_b)) {
    index = packet->animation_index;
    time = packet->current_time;
  } else {
    return;
  }
  for (event = 0; event < 4; event++) {
    event_frame = (f32)model->animation_configs[index]->event_frames[event];
    if (event_frame > 0.0f) {
      u8 flags = packet->flags;
      if ((flags & 8) == 0) {
        if (event_frame < time
                ? (packet->previous_time <= event_frame ||
                   ((flags & 2) != 0 && packet->previous_time > time))
                : ((flags & 2) != 0 && packet->previous_time > time &&
                   packet->previous_time <= event_frame)) {
          packet->event_mask |= 1 << event;
        }
      } else {
        if (event_frame > time ||
            ((flags & 2) != 0 && packet->previous_time < time)) {
          if (packet->previous_time >= event_frame) {
            packet->event_mask |= 1 << event;
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0059b220
void AnimPacket_MiniToFull(MINIANIMPACKET_s *mini_packet,
                           ANIMPACKET_s *packet) {
  packet->current_time = mini_packet->current_time;
  packet->previous_time = mini_packet->previous_time;
  packet->blend_elapsed = mini_packet->blend_elapsed;
  packet->blend_duration = mini_packet->blend_duration;
  packet->blend_source_time = mini_packet->blend_source_time;
  packet->blend_target_time = mini_packet->blend_target_time;
  packet->flags = mini_packet->flags;
  packet->blending = mini_packet->blending;
  packet->blend_animation_a = mini_packet->blend_animation_a;
  packet->blend_animation_b = mini_packet->blend_animation_b;
  packet->animation_index = mini_packet->current_animation_id;
  packet->previous_animation = mini_packet->previous_animation_id;
  packet->requested_animation = mini_packet->requested_animation_id;
  packet->blend_source_reversed = 0;
  packet->blend_target_reversed = 0;
  packet->current_reversed = 0;
  packet->overlay_animation = -1;
}

// FUNCTION: LEGOBATMAN 0x0059b2a0
void AnimPacket_FullToMini(ANIMPACKET_s *packet,
                           MINIANIMPACKET_s *mini_packet) {
  mini_packet->current_time = packet->current_time;
  mini_packet->previous_time = packet->previous_time;
  mini_packet->blend_elapsed = packet->blend_elapsed;
  mini_packet->blend_duration = packet->blend_duration;
  mini_packet->blend_source_time = packet->blend_source_time;
  mini_packet->blend_target_time = packet->blend_target_time;
  mini_packet->flags = packet->flags;
  mini_packet->blending = packet->blending;
  mini_packet->blend_animation_a = packet->blend_animation_a;
  mini_packet->blend_animation_b = packet->blend_animation_b;
  mini_packet->current_animation_id = packet->animation_index;
  mini_packet->previous_animation_id = packet->previous_animation;
  mini_packet->requested_animation_id = packet->requested_animation;
}

// FUNCTION: LEGOBATMAN 0x0059b310
void UpdateMiniAnimPacket(CHARACTER_MODEL_LAYERS *model,
                          MINIANIMPACKET_s *mini_packet, f32 frame_step,
                          f32 movement_speed, f32 blend_step) {
  ANIMPACKET_s packet;
  AnimPacket_MiniToFull(mini_packet, &packet);
  UpdateAnimPacket(model, &packet, frame_step, movement_speed, blend_step,
                   0.0f);
  AnimPacket_FullToMini(&packet, mini_packet);
}

// FUNCTION: LEGOBATMAN 0x0059b370
i32 AnimBlendingFromTo(CHARACTERMODEL_s *model, ANIMPACKET_s *packet,
                       i32 source_animation, i32 target_animation) {
  if (packet->blending != 0 && source_animation != -1 &&
      packet->blend_animation_a == source_animation && target_animation != -1 &&
      packet->blend_animation_b == target_animation) {
    if (model != 0) {
      if (source_animation == -1 || model->model_data_b[source_animation] == 0)
        return 0;
      if (target_animation == -1 || model->model_data_b[target_animation] == 0)
        return 0;
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0059b3c0
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source) {
  if (animation == -1)
    return 0;
  if (packet->blending != 0) {
    if (target != 0 && packet->blend_animation_b == animation)
      return &packet->blend_target_time;
    if (source != 0 && packet->blend_animation_a == animation)
      return &packet->blend_source_time;
  } else {
    if (packet->animation_index == animation)
      return &packet->current_time;
  }
  return 0;
}

struct ACTIONINFO_s {
  char *name; // 0x00
  u32 flags;  // 0x04
};

// GLOBAL: LEGOBATMAN 0x00a94780
ACTIONINFO_s *APIActionInfo;

// FUNCTION: LEGOBATMAN 0x0059b410
f32 *AnimPlayingHasFlags(ANIMPACKET_s *packet, u32 flags, i32 target,
                         i32 source) {
  if (APIActionInfo == 0)
    return 0;
  if (packet->blending != 0) {
    if (target != 0 &&
        (APIActionInfo[packet->blend_animation_b].flags & flags) == flags)
      return &packet->blend_target_time;
    if (source != 0 &&
        (APIActionInfo[packet->blend_animation_a].flags & flags) == flags)
      return &packet->blend_source_time;
  } else {
    if ((APIActionInfo[packet->animation_index].flags & flags) == flags)
      return &packet->current_time;
  }
  return 0;
}

// from saga legoapi/items/base/apiobject.cpp
// FUNCTION: LEGOBATMAN 0x0059b480
i32 CurrentAnim(ANIMPACKET_s *packet) {
  if (packet->blending != 0)
    return packet->blend_animation_b;
  return packet->animation_index;
}

// FUNCTION: LEGOBATMAN 0x0059b4a0
i32 AnimSpeedXZ(CHARACTERMODEL_s *model, i32 animation, f32 *x, f32 *z) {
  if (animation != -1 && model->model_data_b[animation] != 0) {
    CHARACTERANIM_s *info = (CHARACTERANIM_s *)model->model_data_a[animation];
    if (info->speed_x != 0.0f || info->action_speed != 0.0f) {
      if (x != 0)
        *x = info->speed_x;
      if (z != 0)
        *z = info->action_speed;
      return 1;
    }
  }
  if (x != 0)
    *x = 0.0f;
  if (z != 0)
    *z = 0.0f;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0059b510
f32 AnimSpeedX(CHARACTERMODEL_s *model, i32 animation) {
  if (animation != -1 && model->model_data_b[animation] != 0)
    return ((CHARACTERANIM_s *)model->model_data_a[animation])->speed_x;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0059b540
f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation) {
  if (animation != -1 && model->model_data_b[animation] != 0)
    return ((CHARACTERANIM_s *)model->model_data_a[animation])->action_speed;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0059b570
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame) {
  if (animation == -1 || model->model_data_b[animation] == 0 || frame < 0 ||
      frame > 3)
    return 0.0f;
  CHARACTERANIM_s *info = (CHARACTERANIM_s *)model->model_data_a[animation];
  return info->event_frames[frame];
}

// FUNCTION: LEGOBATMAN 0x0059b5b0
f32 AnimStopFrame(CHARACTERMODEL_s *model, i32 animation) {
  if (animation != -1 && model->model_data_b[animation] != 0)
    return ((CHARACTERANIM_s *)model->model_data_a[animation])->stop_frame;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0059b5e0
void AnimListFrameArray(CHARACTERMODEL_s *model, i32 animation, f32 *frames) {
  if (animation != -1 && model->model_data_b[animation] != 0) {
    CHARACTERANIM_s *info = (CHARACTERANIM_s *)model->model_data_a[animation];
    frames[0] = info->event_frames[0];
    frames[1] = info->event_frames[1];
    frames[2] = info->event_frames[2];
    frames[3] = info->event_frames[3];
  }
}

struct Unk59b640Info {
  u8 pad0[0x31];
  u8 f31;
  u16 f32;
  u16 f34;
  u16 f36;
};

// FUNCTION: LEGOBATMAN 0x0059b640
i32 Unk59b640(Unk59b640Info *info, i32 a, i32 b) {
  if (a != -1) {
    i16 *ids = apicharsys->playermodelids;
    i32 ia = ids[a];
    if (ia != -1) {
      APICHARACTERMODEL *models = apicharsys->models;
      APICHARACTERMODEL *ma = &models[ia];
      if (b != -1) {
        i32 ib = ids[b];
        if (ib != -1) {
          APICHARACTERMODEL *mb = &models[ib];
          if (info->f31 != 0) {
            u16 x = info->f32;
            if ((i16)x != -1) {
              u16 y = info->f34;
              if ((i16)y != -1) {
                if (ma->model_data_b[(i16)x] != 0 &&
                    ma->model_data_b[(i16)y] != 0 &&
                    mb->model_data_b[(i16)x] != 0 &&
                    mb->model_data_b[(i16)y] != 0)
                  return 1;
              }
            }
          } else {
            u16 z = info->f36;
            if ((i16)z != -1) {
              if (ma->model_data_b[(i16)z] != 0 &&
                  mb->model_data_b[(i16)z] != 0)
                return 1;
            }
          }
        }
      }
    }
  }
  return 0;
}

struct TransMtlView {
  char pad0[0x40];
  u32 f0 : 4;
  u32 f4 : 4;
  u32 u_addr : 2;
  u32 v_addr : 2;
  u32 f12 : 2;
  u32 z_mode : 2;
  u32 f16 : 7;
  u32 alpha_ref : 8;
  u32 f31 : 1;
  char pad44[0x54 - 0x44];
  f32 r, g, b;
  char pad60[0x70 - 0x60];
  f32 opacity;
  char pad74[2];
  u16 sort_priority;
};
extern TransMtlView *g_unk02a14dc0;
extern TransMtlView *g_unk02a14dc4;
TransMtlView *NuMtlCreate3D(i32 count);
void NuMtlUpdate(TransMtlView *mtl);

// FUNCTION: LEGOBATMAN 0x0059b710
void APITransparentInit(void) {
  g_unk02a14dc0 = NuMtlCreate3D(1);
  g_unk02a14dc0->u_addr = 1;
  g_unk02a14dc0->v_addr = 1;
  g_unk02a14dc0->r = 0.0f;
  g_unk02a14dc0->g = 0.0f;
  g_unk02a14dc0->b = 0.0f;
  g_unk02a14dc0->opacity = 1.0f;
  g_unk02a14dc0->f0 = 2;
  g_unk02a14dc0->z_mode = 0;
  g_unk02a14dc0->alpha_ref = 0;
  g_unk02a14dc0->sort_priority = 0;
  NuMtlUpdate(g_unk02a14dc0);

  g_unk02a14dc4 = NuMtlCreate3D(1);
  g_unk02a14dc4->u_addr = 1;
  g_unk02a14dc4->v_addr = 1;
  g_unk02a14dc4->r = 0.0f;
  g_unk02a14dc4->g = 0.0f;
  g_unk02a14dc4->b = 0.0f;
  g_unk02a14dc4->opacity = 1.0f;
  g_unk02a14dc4->f0 = 2;
  g_unk02a14dc4->z_mode = 1;
  g_unk02a14dc4->alpha_ref = 0;
  g_unk02a14dc4->sort_priority = 0;
  NuMtlUpdate(g_unk02a14dc4);
}

extern int g_unk00a94774;
extern void *nurndr_forced_mtl;
void NuSpecialMtlMap(int count, void **materials);
void NuSpecialConstAlpha(int enabled, float alpha);
i32 FUN_0073ab20(void *obj, int a2, int count, short *idx, int a5, int a6,
                 int a7);

// FUNCTION: LEGOBATMAN 0x0059b860
void FUN_0059b860(char *hierarchy, int world, int render_count, short *indices,
                  int joints, int weights, int render_flags) {
  i32 i;
  i32 six;
  i32 zero;
  char *object;
  i32 old;

  six = 0;
  zero = 0;
  if (g_unk00a94774 == 1 || g_unk02a14dc0 == NULL) {
    return;
  }
  if (render_count > 1) {
    for (i = 0; i < render_count; ++i) {
      if (indices[i] == 6) {
        indices[i] = indices[render_count - 1];
        six = render_count - 1;
        --render_count;
      }
      if (indices[i] == 0) {
        indices[i] = indices[render_count - 1];
        zero = render_count - 1;
        --render_count;
      }
    }
  }
  nurndr_forced_mtl = g_unk02a14dc0;
  NuSpecialMtlMap(2, (void **)&g_unk02a14dc0);
  object = hierarchy;
  old = (u8)object[0x1a0];
  object[0x1a0] = 1;
  NuSpecialConstAlpha(1, 0.0f);
  FUN_0073ab20(hierarchy, world, render_count, indices, joints, weights,
               render_flags);
  NuSpecialConstAlpha(0, 0.0f);
  NuSpecialMtlMap(0, NULL);
  nurndr_forced_mtl = NULL;
  object[0x1a0] = old;
  if (six != 0) {
    indices[six] = 6;
  }
  if (zero != 0) {
    indices[zero] = 0;
  }
}

// GLOBAL: LEGOBATMAN 0x00a94760
extern i32 drawcharactermodel_nobsa;
// GLOBAL: LEGOBATMAN 0x00a94764
extern i32 drawcharactermodel_noani;
// GLOBAL: LEGOBATMAN 0x00a94768
extern i32 drawcharactermodel_restpose;
// GLOBAL: LEGOBATMAN 0x00a9476c
extern i32 drawcharactermodel_keepmergeaction;
// GLOBAL: LEGOBATMAN 0x00a94770
extern i32 drawcharactermodel_locatorsupdated;
// GLOBAL: LEGOBATMAN 0x00a94778
extern void (*APIObjResetShadowMapRenderingFn)(void);
// GLOBAL: LEGOBATMAN 0x00a9477c
extern void (*APIObjEnableShadowMapRenderingFn)(void);
// GLOBAL: LEGOBATMAN 0x00a94738
extern f32 g_unk00a94738;
// GLOBAL: LEGOBATMAN 0x0095ea48
extern f32 g_unk0095ea48;
// GLOBAL: LEGOBATMAN 0x0095ea4c
extern f32 g_unk0095ea4c;
// GLOBAL: LEGOBATMAN 0x0095ea50
extern f32 g_unk0095ea50;
// GLOBAL: LEGOBATMAN 0x0095ea54
extern f32 g_unk0095ea54;
// GLOBAL: LEGOBATMAN 0x0095ea58
extern f32 g_unk0095ea58;
// GLOBAL: LEGOBATMAN 0x029f3f60
extern i32 g_unk029f3f60;

i32 NuCameraClipTestExtents(NUVEC *min, NUVEC *max, NUMTX *world, f32 far_clip,
                            i32 clip_screen);
i32 FUN_007143f0(NUHGOBJ_EVAL *object, NUMTX *world, NUMTX *joints, i32 count,
                 NUVEC *positions, i32 exclusion_mask);
extern "C" void NuRndrStartReflectionRender(i32 value);
extern "C" void NuRndrEndReflectionRender(void);

struct Unk59b990Hier {
  u8 pad000[0x1a0];
  u8 suppress_shadow_points; // 0x1a0
  u8 pad1a1[0x1ac - 0x1a1];
  NUVEC bounds_min; // 0x1ac
  NUVEC bounds_max; // 0x1b8
};

struct Unk59b990Obj {
  u8 pad000[0x1f8];
  u32 flags_1f8; // 0x1f8
  u32 flags_1fc; // 0x1fc
  u8 pad200[0x25a - 0x200];
  u16 surface_effect_count; // 0x25a
  u16 surface_effect_id;    // 0x25c
};

#define DWA(i) ((DwaAnim *)model->model_data_c[i])
#define ANI(i) ((ANI3_HEADER *)model->model_data_b[i])
#define CFGF(i) (model->animation_configs[i]->flags & 0x220)
#define SIZEMAX(a, b) ((a) > (b) ? (a) : (b))

// STUB: LEGOBATMAN 0x0059b990
// from saga-pc gameapi/apiobject.c (APIDrawCharacterModel)
i32 FUN_0059b990(void *model_ptr, void *character_data, void *animation_ptr,
                 void *matrix_ptr, void *secondary, void *reflection_ptr,
                 void *positions_ptr, void *locators_ptr, void *object_ptr,
                 u32 flags, void *joints_ptr, i32 joint_count, i32 paused,
                 f32 frametime, void *output_ptr, void *callback_ptr,
                 void *debris_ptr) {
  NUMTX *matrix = (NUMTX *)matrix_ptr;
  NUMTX *reflection = (NUMTX *)reflection_ptr;
  nuvec_s *locator_positions = (nuvec_s *)positions_ptr;
  NUMTX *locator_matrices = (NUMTX *)locators_ptr;
  Unk59b990Obj *object = (Unk59b990Obj *)object_ptr;
  NUHGOBJ_JOINT_OVERRIDE *joint_overrides =
      (NUHGOBJ_JOINT_OVERRIDE *)joints_ptr;
  CHARACTER_MODEL_LAYERS *model = (CHARACTER_MODEL_LAYERS *)model_ptr;
  NUMTX *output_matrices = (NUMTX *)output_ptr;
  void *callback = callback_ptr;
  void *debris = debris_ptr;
  ANIMPACKET_s *animation = (ANIMPACKET_s *)animation_ptr;
  void **dwa = NULL;
  i32 evaluate_only = 0;
  i32 result;

  drawcharactermodel_locatorsupdated = 0;
  if (model == NULL) {
    return 0;
  }
  if (animation != NULL) {
    if (animation->overlay_animation != -1) {
      if (MODOK(animation->requested_animation, model_data_b) &&
          MODOK(animation->overlay_animation, model_data_b)) {
        if (CFGF(animation->requested_animation) != 0 ||
            CFGF(animation->overlay_animation) != 0) {
          evaluate_only = 1;
        }
      }
    } else if (animation->blending != 0 &&
               MODOK(animation->blend_animation_a, model_data_b) &&
               MODOK(animation->blend_animation_b, model_data_b)) {
      if (CFGF(animation->blend_animation_a) != 0 ||
          CFGF(animation->blend_animation_b) != 0) {
        evaluate_only = 1;
      }
    } else if (animation->blending != 0 &&
               MODOK(animation->blend_animation_b, model_data_b)) {
      if (CFGF(animation->blend_animation_b) != 0) {
        evaluate_only = 1;
      }
    } else if (animation->blending != 0 &&
               MODOK(animation->blend_animation_a, model_data_b)) {
      if (CFGF(animation->blend_animation_a) != 0) {
        evaluate_only = 1;
      }
    } else if (animation->blending == 0 &&
               MODOK(animation->animation_index, model_data_b)) {
      if (CFGF(animation->animation_index) != 0) {
        evaluate_only = 1;
      }
    }
  }
  result = 0;
  if (matrix != NULL) {
    Unk59b990Hier *hier = (Unk59b990Hier *)model->hierarchy;
    NUVEC bounds_min = hier->bounds_min;
    NUVEC bounds_max = hier->bounds_max;
    f32 size = SIZEMAX(
        SIZEMAX(bounds_max.x - bounds_min.x, bounds_max.y - bounds_min.y),
        bounds_max.z - bounds_min.z);
    if (size < g_unk0095ea48) {
      size = g_unk0095ea48;
    } else if (size > g_unk0095ea4c) {
      size = g_unk0095ea4c;
    }
    f32 far_clip = g_unk00a94738;
    if (size < g_unk0095ea50) {
      far_clip *= 1.0f - (g_unk0095ea50 - size) * g_unk0095ea58;
    } else if (size > g_unk0095ea54) {
      far_clip *= (size - g_unk0095ea54) * g_unk0095ea58 + 1.0;
    }
    if ((object == NULL || (object->flags_1f8 & 0x200) == 0) &&
        NuCameraClipTestExtents(&bounds_min, &bounds_max, matrix, far_clip,
                                0) == 0 &&
        (object == NULL || (object->flags_1fc & 0x200000) == 0)) {
      if (evaluate_only == 0) {
        goto cleanup;
      }
      evaluate_only = 1;
    } else {
      evaluate_only = 0;
    }

    i16 render_indices[32];
    i32 render_count = MakeLayerList(model, render_indices, flags);
    if (render_count < 1) {
      goto cleanup;
    }

    if (evaluate_only == 0) {
      if (animation != NULL && drawcharactermodel_nobsa == 0 &&
          drawcharactermodel_restpose == 0 && animation->blending != 0 &&
          MODOK(animation->blend_animation_a, model_data_c) &&
          MODOK(animation->blend_animation_b, model_data_c)) {
        dwa = NuHGobjEvalDwaBlend2(
            render_count, render_indices, DWA(animation->blend_animation_a),
            animation->blend_source_time, DWA(animation->blend_animation_b),
            animation->blend_target_time,
            animation->blend_elapsed / animation->blend_duration);
      } else if (animation != NULL && drawcharactermodel_nobsa == 0 &&
                 drawcharactermodel_restpose == 0 && animation->blending != 0 &&
                 MODOK(animation->blend_animation_b, model_data_c)) {
        dwa = FUN_007133c0(render_count, render_indices,
                           DWA(animation->blend_animation_b),
                           animation->blend_target_time);
      } else if (animation != NULL && drawcharactermodel_nobsa == 0 &&
                 drawcharactermodel_restpose == 0 && animation->blending != 0 &&
                 MODOK(animation->blend_animation_a, model_data_c)) {
        dwa = FUN_007133c0(render_count, render_indices,
                           DWA(animation->blend_animation_a),
                           animation->blend_source_time);
      } else if (animation != NULL && drawcharactermodel_nobsa == 0 &&
                 drawcharactermodel_restpose == 0 && animation->blending == 0 &&
                 MODOK(animation->animation_index, model_data_c)) {
        dwa = FUN_007133c0(render_count, render_indices,
                           DWA(animation->animation_index),
                           animation->current_time);
      } else {
        dwa = NULL;
      }
    }

    if (animation != NULL && drawcharactermodel_noani == 0 &&
        drawcharactermodel_restpose == 0) {
      if (animation->overlay_animation != -1) {
        if (MODOK(animation->requested_animation, model_data_b) &&
            MODOK(animation->overlay_animation, model_data_b)) {
          FUN_00737d60((i32)model->hierarchy,
                       (u32 *)ANI(animation->requested_animation),
                       animation->blend_source_time,
                       (i32)ANI(animation->overlay_animation),
                       animation->blend_source_time, animation->field_0x44,
                       joint_count, (i32)joint_overrides, (i32)output_matrices);
          goto evaluated;
        }
      } else if (animation->blending != 0 &&
                 MODOK(animation->blend_animation_a, model_data_b) &&
                 MODOK(animation->blend_animation_b, model_data_b)) {
        f32 fraction = animation->blend_elapsed / animation->blend_duration;
        FUN_00737d60((i32)model->hierarchy,
                     (u32 *)ANI(animation->blend_animation_a),
                     animation->blend_source_time,
                     (i32)ANI(animation->blend_animation_b),
                     animation->blend_target_time, fraction, joint_count,
                     (i32)joint_overrides, (i32)output_matrices);
        goto evaluated;
      } else if (animation->blending != 0 &&
                 MODOK(animation->blend_animation_b, model_data_b)) {
        NuHGobjEvalAnim2(model->hierarchy, ANI(animation->blend_animation_b),
                         animation->blend_target_time, joint_count,
                         joint_overrides, output_matrices);
        goto evaluated;
      } else if (animation->blending != 0 &&
                 MODOK(animation->blend_animation_a, model_data_b)) {
        NuHGobjEvalAnim2(model->hierarchy, ANI(animation->blend_animation_a),
                         animation->blend_source_time, joint_count,
                         joint_overrides, output_matrices);
        goto evaluated;
      } else if (animation->blending == 0 &&
                 MODOK(animation->animation_index, model_data_b)) {
        NuHGobjEvalAnim2(model->hierarchy, ANI(animation->animation_index),
                         animation->current_time, joint_count, joint_overrides,
                         output_matrices);
        goto evaluated;
      }
    }
    FUN_00713060(model->hierarchy, joint_count, joint_overrides,
                 output_matrices);
  evaluated:
    StoreLocatorCoordinates((PoiLayersAt59a2c0 *)model, matrix, output_matrices,
                            locator_positions, locator_matrices);
    drawcharactermodel_locatorsupdated = 1;

    if (locator_matrices != NULL && paused == 0 && character_data != NULL &&
        ((CHARACTERDATA *)character_data)->effects != NULL) {
      FUN_00598240((APICHARACTERMODEL *)model, character_data, animation,
                   locator_matrices, (Unk598240Object *)object,
                   (Unk598240Effect *)((CHARACTERDATA *)apicharsys
                                           ->char_data)[model->model_id]
                       .effects,
                   0, frametime, (void (*)(void *, void *, i32, i32))callback,
                   (APIDEBRISSYS_s *)debris);
    }

    i32 render_flags = object == NULL || (object->flags_1f8 & 0x200) == 0;
    if (object != NULL && apicharsys->set_creature_lights != NULL) {
      ((void (*)(void *))apicharsys->set_creature_lights)(object);
    }

    if (evaluate_only == 0) {
      if (object != NULL && (object->flags_1f8 & 0x20000) != 0) {
        if (APIObjResetShadowMapRenderingFn != NULL) {
          APIObjResetShadowMapRenderingFn();
        }
        FUN_0059b860((char *)model->hierarchy, (i32)matrix, render_count,
                     render_indices, (i32)output_matrices, (i32)dwa,
                     render_flags);
        if (APIObjEnableShadowMapRenderingFn != NULL) {
          APIObjEnableShadowMapRenderingFn();
        }
      }
      result = FUN_0073ab20(model->hierarchy, (i32)matrix, render_count,
                            render_indices, (i32)output_matrices, (i32)dwa,
                            render_flags);
      if (object != NULL && object->surface_effect_count != 0) {
        NUVEC points[16];

        if (object->surface_effect_count > 16) {
          object->surface_effect_count = 16;
        }
        FUN_007143f0(model->hierarchy, matrix, output_matrices,
                     object->surface_effect_count, points, 0);
        for (i32 i = 0; i < object->surface_effect_count; i++) {
          AddVariableShotDebrisEffect(object->surface_effect_id,
                                      (nuvec_s *)&points[i], 1, 0, 0);
        }
        object->surface_effect_count = 0;
      }
      if (reflection != NULL) {
        ((Unk59b990Hier *)model->hierarchy)->suppress_shadow_points = 1;
        if (object == NULL || (object->flags_1f8 & 0x1000) == 0) {
          g_unk029f3f60 = 1;
        }
        NuRndrStartReflectionRender(result);
        FUN_0073ab20(model->hierarchy, (i32)reflection, render_count,
                     render_indices, (i32)output_matrices, (i32)dwa,
                     render_flags);
        NuRndrEndReflectionRender();
        if (object == NULL || (object->flags_1f8 & 0x1000) == 0) {
          g_unk029f3f60 = 0;
        }
      }
    }
  }
cleanup:
  drawcharactermodel_nobsa = 0;
  drawcharactermodel_noani = 0;
  drawcharactermodel_restpose = 0;
  if (animation != NULL && drawcharactermodel_keepmergeaction == 0) {
    animation->overlay_animation = -1;
  }
  drawcharactermodel_keepmergeaction = 0;
  return result;
}
#undef DWA
#undef ANI
#undef CFGF
#undef SIZEMAX

// FUNCTION: LEGOBATMAN 0x0059c3d0
i32 InModelList(APICHARACTERMODELLIST_s *list, i32 id, i32 *out_index) {
  if (list != 0) {
    i32 i = 0;
    for (; list->model_id != -1; list++, i++) {
      if (list->model_id == id) {
        if (out_index != 0)
          *out_index = i;
        return 1;
      }
    }
  }
  if (out_index != 0)
    *out_index = -1;
  return 0;
}

struct EXTRAACTIONDATA_s {
  char *name; // 0x00
  i32 action; // 0x04
};

// GLOBAL: LEGOBATMAN 0x00a94784
static EXTRAACTIONDATA_s *APIExtraActionData = 0;

// FUNCTION: LEGOBATMAN 0x0059c430
void SetActionInfo(ACTIONINFO_s *action_info,
                   EXTRAACTIONDATA_s *extra_action_data) {
  APIActionInfo = action_info;
  APIExtraActionData = extra_action_data;
}

// FUNCTION: LEGOBATMAN 0x0059c450
u32 ActionInfoFlags(i32 action) {
  if (APIActionInfo != 0 && action >= 0 &&
      action < apicharsys->model_id_capacity)
    return APIActionInfo[action].flags;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0059c480
const char *ActionInfoName(i32 action) {
  if (APIActionInfo != 0 && action >= 0 &&
      action < apicharsys->model_id_capacity)
    return APIActionInfo[action].name;
  return "?";
}

// FUNCTION: LEGOBATMAN 0x0059c4b0
i32 ActionFromName(const char *name) {
  i32 action;
  EXTRAACTIONDATA_s *extra;

  if (apicharsys == NULL) {
    return -1;
  }
  if (APIActionInfo != NULL) {
    for (action = 0; action < apicharsys->model_id_capacity; ++action) {
      if (NuStrICmp(APIActionInfo[action].name, name) == 0) {
        return action;
      }
    }
  }
  if (APIExtraActionData != NULL) {
    for (extra = APIExtraActionData; extra->name != NULL; ++extra) {
      if (NuStrICmp(extra->name, name) == 0) {
        return extra->action;
      }
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0059c530
u32 ParseAnimStance(char *name, i32 alternate) {
  if (NuStrICmp(name, "left") == 0)
    return alternate != 0 ? 0x8000 : 0x40000;
  if (NuStrICmp(name, "right") == 0)
    return alternate != 0 ? 0x10000 : 0x80000;
  return alternate != 0 ? 0x4000 : 0x20000;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_apiobject_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
}

struct NUFPAR {
  char pad0[0x910];
  char *word_buffer_ptr;
};
NUFPAR *NuFParCreate(char *filename);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
void FUN_00595e80(...);

// FUNCTION: LEGOBATMAN 0x0059c5a0
CHARACTERDATA *ConfigureCharacterList(char *file, VARIPTR *buffer_start,
                                      VARIPTR *buffer_end, i32 maximum,
                                      i32 *count_out, i32 game_stride,
                                      void **game_data_out) {
  NUFPAR *parser;
  CHARACTERDATA *first;
  CHARACTERDATA *current;
  i16 directory_offsets[500];
  i16 filename_offsets[500];
  char strings[10000];
  i32 count;
  i32 offset;
  i32 inside;
  i32 index;
  i32 length;
  parser = NuFParCreate(file);
  if (parser == NULL) {
    FUN_00595e80(file);
  }
  if (maximum > 500) {
    maximum = 500;
  }
  buffer_start->addr = (buffer_start->addr + 3u) & ~3u;
  first = (CHARACTERDATA *)buffer_start->void_ptr;
  current = first;
  count = 0;
  memset(strings, 0, sizeof(strings));
  strings[0] = 0;
  offset = 0;
  inside = 0;
  while (NuFParGetLine(parser) != 0) {
    NuFParGetWord(parser);
    if (*parser->word_buffer_ptr == 0) {
      continue;
    }
    if (inside != 0) {
      if (NuStrICmp(parser->word_buffer_ptr, "char_end") == 0) {
        inside = 0;
        if (directory_offsets[count] != -1 && filename_offsets[count] != -1) {
          ++count;
          ++current;
        }
      } else if (NuStrICmp(parser->word_buffer_ptr, "dir") == 0) {
        if (NuFParGetWord(parser) != 0) {
          length = NuStrLen(parser->word_buffer_ptr);
          if (offset + length + 1 < 10000) {
            NuStrLwr(strings + offset, parser->word_buffer_ptr);
            directory_offsets[count] = (i16)offset;
            offset += length + 1;
          }
        }
      } else if (NuStrICmp(parser->word_buffer_ptr, "file") == 0) {
        if (NuFParGetWord(parser) != 0) {
          length = NuStrLen(parser->word_buffer_ptr);
          if (offset + length + 1 < 10000) {
            NuStrLwr(strings + offset, parser->word_buffer_ptr);
            filename_offsets[count] = (i16)offset;
            offset += length + 1;
          }
        }
      }
    } else if (NuStrICmp(parser->word_buffer_ptr, "char_start") == 0 &&
               count < maximum) {
      inside = 1;
      directory_offsets[count] = filename_offsets[count] = -1;
      current->name_id = -1;
      current->model_flags = 0;
      current->dir = NULL;
      current->name = NULL;
      current->animations = NULL;
      current->animation_count = 0;
      current->move_fn = NULL;
      current->animate_fn = NULL;
      current->post_animate_fn = NULL;
      current->game_character = NULL;
      current->effects = NULL;
      current->scaled_radius = 1.0f;
      current->collision_radius = 0.5f;
      current->bottom = -0.5f;
      current->top = 0.5f;
      current->model_scale = 1.0f;
      current->icon_model = -1;
      current->ai_path_capabilities = 0;
      current->extra_flags = 0;
    }
  }
  NuFParDestroy(parser);
  if (count > 0) {
    buffer_start->void_ptr = current;
    NuMemCpy(buffer_start->void_ptr, strings, (u32)offset);
    for (index = 0; index < count; ++index) {
      first[index].dir =
          (char *)buffer_start->void_ptr + directory_offsets[index];
      first[index].name =
          (char *)buffer_start->void_ptr + filename_offsets[index];
    }
    buffer_start->addr = (buffer_start->addr + offset + 3u) & ~3u;
    if (game_stride > 0) {
      if (game_data_out != NULL) {
        *game_data_out = buffer_start->void_ptr;
      }
      for (index = 0; index < count; ++index) {
        first[index].game_character = buffer_start->void_ptr;
        buffer_start->addr += game_stride;
      }
    }
    buffer_start->addr = (buffer_start->addr + 3u) & ~3u;
    if (count_out != NULL) {
      *count_out = count;
    }
    return first;
  }
  FUN_00595e80(file);
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0059c910
void APICharacterSysInit(VARIPTR *cursor, VARIPTR end, i32 character_count,
                         i32 model_capacity, i32 model_id_capacity,
                         i32 animation_capacity, APICHARDATA *characters,
                         void *lights) {
  i32 i;
  APICHARACTERMODEL *model;
  if (apicharsys != NULL) {
    FUN_00595e80();
  }
  apicharsys = (APICHARACTERSYS_s *)((cursor->addr + 15) & ~15u);
  cursor->addr = ((cursor->addr + 15) & ~15u) + sizeof(*apicharsys);
  memset(apicharsys, 0, sizeof(*apicharsys));
  apicharsys->character_count = character_count;
  apicharsys->model_capacity = model_capacity;
  apicharsys->model_id_capacity = model_id_capacity;
  apicharsys->animation_capacity = animation_capacity;
  if (apicharsys->model_capacity != 0) {
    apicharsys->models = (APICHARACTERMODEL *)((cursor->addr + 3) & ~3u);
    cursor->addr = (cursor->addr + 3) & ~3u;
    cursor->addr += apicharsys->model_capacity * sizeof(*apicharsys->models);
    memset(apicharsys->models, 0,
           apicharsys->model_capacity * sizeof(*apicharsys->models));
    for (i = 0; i < apicharsys->model_capacity; ++i) {
      model = &apicharsys->models[i];
      if (apicharsys->model_id_capacity != 0) {
        model->model_data_a = (void **)((cursor->addr + 3) & ~3u);
        cursor->addr = (cursor->addr + 3) & ~3u;
        cursor->addr += apicharsys->model_id_capacity * sizeof(void *);
        model->model_data_b = (void **)((cursor->addr + 3) & ~3u);
        cursor->addr = (cursor->addr + 3) & ~3u;
        cursor->addr += apicharsys->model_id_capacity * sizeof(void *);
        model->model_data_c = (void **)((cursor->addr + 3) & ~3u);
        cursor->addr = (cursor->addr + 3) & ~3u;
        cursor->addr += apicharsys->model_id_capacity * sizeof(void *);
      }
      APICharacterModelReset(model);
    }
  }
  if (apicharsys->character_count != 0) {
    apicharsys->playermodelids = (i16 *)((cursor->addr + 3) & ~3u);
    cursor->addr = (cursor->addr + 3) & ~3u;
    cursor->addr += apicharsys->character_count * sizeof(i16);
    memset(apicharsys->playermodelids, 0,
           apicharsys->character_count * sizeof(i16));
  }
  if (apicharsys->animation_capacity != 0) {
    apicharsys->animations = (void *)((cursor->addr + 3) & ~3u);
    cursor->addr = (cursor->addr + 3) & ~3u;
    cursor->addr += apicharsys->animation_capacity * 0x34;
    memset(apicharsys->animations, 0, apicharsys->animation_capacity * 0x34);
  }
  apicharsys->char_data = characters;
  apicharsys->set_creature_lights = lights;
}
