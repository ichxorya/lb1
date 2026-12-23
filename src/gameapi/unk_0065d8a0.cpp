// gameapi/unk_0065d8a0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gameapi_types.h"

// FUNCTION: LEGOBATMAN 0x0065d8a0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x0065d8c0
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x0065d900
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0065d8a0(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  NuVec4Set(v, a, a, a, a);
}

#include "gameobject_unk.h"

#include <string.h>

#include <stddef.h>

#include "../nu2api/numath/numtx.h"

#include "../nu2api/numath/nuvec.h"

#include "../nu2api/nu3d/nuspecial.h"

// TCS layout, from saga-pc nu2api/numath/nuvec.h
typedef struct GAME_ANTI_NODE_DATA {
  NUVEC position;
  f32 radius;
  f32 min_y;
  f32 max_y;
  f32 extent_x;
  f32 extent_z;
  u16 angle;
  u8 shape;
  u8 mode;
} GAME_ANTI_NODE_DATA;

static f32 GameantinodeFabs(f32 f) {
  f32 rv;

  *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
  return rv;
}

numtx_s *NuSpecialGetMtx(nuhspecial_s *sp);

extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *min,
                                   nuvec_s *max);

int NuSpecialExistsFn(nuhspecial_s *sp);

struct AntNode_s {
  char pad0[0x38];
  AntNode_s *next;
  char pad3c[4];
};
struct AntSys_s {
  AntNode_s *nodes;
  char pad4[4];
  AntNode_s *free;
  void *world;
  i32 capacity;
  char pad14[4];
};
union AntVari_s {
  u32 addr;
  void *void_ptr;
};

// FUNCTION: LEGOBATMAN 0x0065d920
void *GameAntnode_CreateSys(void *world, AntVari_s *buffer, AntVari_s *end,
                            i32 count) {
  u32 node_bytes = (u32)count * sizeof(AntNode_s);
  u32 total_bytes = node_bytes + sizeof(AntSys_s);
  AntSys_s *system;
  AntNode_s *node;
  i32 i;
  buffer->addr = (buffer->addr + 15) & ~15u;
  if (count == 0 || buffer->addr + total_bytes > end->addr) {
    return NULL;
  }
  memset(buffer->void_ptr, 0, total_bytes);
  system = (AntSys_s *)buffer->void_ptr;
  buffer->addr += sizeof(AntSys_s);
  system->nodes = (AntNode_s *)buffer->void_ptr;
  system->capacity = count;
  system->world = world;
  system->free = system->nodes;
  node = system->nodes;
  for (i = 1; i < system->capacity - 1; ++i) {
    node->next = &system->nodes[i];
    node = node->next;
  }
  buffer->addr += node_bytes;
  return system;
}

struct Unk65dc50Player {
  char pad0[0x84];
  f32 y;
};
struct Unk65dc50Box {
  char pad0[0x14c];
  f32 x0;
  char pad150[4];
  f32 z0;
  f32 x1;
  char pad15c[4];
  f32 z1;
};
extern Unk65dc50Player *Player;
extern void NuRndrLine3dDbg(f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1,
                            i32 colour);

struct Unk65dc50V {
  f32 x, y, z;
};
// FUNCTION: LEGOBATMAN 0x0065dc50
void FUN_0065dc50(Unk65dc50Box *b) {
  f32 cell_x = (b->x1 - b->x0) * (1.0 / 64.0);
  f32 cell_z = (b->z1 - b->z0) * (1.0 / 64.0);
  f32 i;
  f64 x;
  f64 z;
  Unk65dc50V start;
  Unk65dc50V end;
  for (i = 0.0f; i < 64.0f; i++) {
    x = i * cell_x + b->x0;
    start.x = x;
    start.y = Player->y;
    start.z = b->z0;
    end.x = x;
    end.y = Player->y;
    end.z = b->z1;
    NuRndrLine3dDbg(start.x, start.y, start.z, end.x, end.y, end.z, 0xff0000ff);
  }
  for (i = 0.0f; i < 64.0f; i++) {
    start.x = b->x0;
    start.y = Player->y;
    z = i * cell_z + b->z0;
    start.z = z;
    end.x = b->x1;
    end.y = Player->y;
    end.z = z;
    NuRndrLine3dDbg(start.x, start.y, start.z, end.x, end.y, end.z, 0xff00ff00);
  }
}

typedef struct antinodesys_s {
  u8 unknown_00[4];        // 0x00
  struct antinode_s *used; // 0x04
  struct antinode_s *free; // 0x08
  void *world;             // 0x0c
  u8 unknown_10[4];
  i32 count; // 0x14
} ANTINODESYS;

// TCS layout, from saga-pc legoapi/gameantinode.cpp
typedef struct antinode_s { // size 0x40
  NUVEC position;           // 0x00
  f32 radius;               // 0x0c
  f32 min_y;                // 0x10
  f32 max_y;                // 0x14
  f32 extent_x;             // 0x18
  f32 extent_z;             // 0x1c
  f32 remaining_time;       // 0x20
  u32 user_data[3];         // 0x24
  u16 angle;                // 0x30
  u8 shape;                 // 0x32
  u8 grid_min_x;            // 0x33
  u8 grid_min_z;            // 0x34
  u8 grid_max_x;            // 0x35
  u8 grid_max_z;            // 0x36
  u8 reserved_37;           // 0x37
  struct antinode_s *next;  // 0x38
  u8 unknown_3c[4];         // 0x3c
} ANTINODE;

void GameAntinode_UnregisterAntiNode(void *opaque_system, void *opaque_node);

struct AntWorld {
  char pad0[0x14c];
  NUVEC level_min; // 0x14c
  NUVEC level_max; // 0x158
};

// from saga-pc legoapi/gameantinode.cpp
// FUNCTION: LEGOBATMAN 0x0065da20
void GameAntinode_FindGridPosition(void *opaque_world, NUVEC *position,
                                   f32 radius_x, f32 radius_z, u8 *min_x,
                                   u8 *min_z, u8 *max_x, u8 *max_z) {
  AntWorld *world = (AntWorld *)opaque_world;
  f32 cell_x = (world->level_max.x - world->level_min.x) * (1.0 / 64.0);
  f32 cell_z = (world->level_max.z - world->level_min.z) * (1.0 / 64.0);
  f32 offset;
  if (min_x != NULL) {
    offset = position->x - radius_x - world->level_min.x;
    offset = NuFdiv(offset, cell_x);
    *min_x = (u8)offset;
    if (*min_x > 63) {
      *min_x = 63;
    }
  }
  if (max_x != NULL) {
    offset = position->x + radius_x - world->level_min.x;
    offset = NuFdiv(offset, cell_x);
    *max_x = (u8)offset;
    if (*max_x > 63) {
      *max_x = 63;
    }
  }
  if (min_z != NULL) {
    offset = position->z - radius_z - world->level_min.z;
    offset = NuFdiv(offset, cell_z);
    *min_z = (u8)offset;
    if (*min_z > 63) {
      *min_z = 63;
    }
  }
  if (max_z != NULL) {
    offset = position->z + radius_z - world->level_min.z;
    offset = NuFdiv(offset, cell_z);
    *max_z = (u8)offset;
    if (*max_z > 63) {
      *max_z = 63;
    }
  }
}

struct AntObject { // size 0x1648
  char pad0[0x80];
  NUVEC collision_position; // 0x80
  char pad8c[0x1fc - 0x8c];
  u32 flags; // 0x1fc
  char pad200[0x257 - 0x200];
  u8 dead; // 0x257
  char pad258[0x1530 - 0x258];
  f32 collision_radius; // 0x1530
  char pad1534[0x1648 - 0x1534];
};

struct AntActiveNode {
  char pad0[0x10];
  f32 min_y; // 0x10
  char pad14[4];
  f32 max_y; // 0x18
  char pad1c[0x38 - 0x1c];
  i32 rotation; // 0x38
  char pad3c[4];
  f32 base_radius; // 0x40
  f32 base_height; // 0x44
  u8 pad48;
  u8 game_flags; // 0x49
  u8 type;       // 0x4a
  char pad4b[5];
  u32 excluded_character_types[2]; // 0x50
};

struct AIANTINODE;
AIANTINODE *AIAntinodeCreateSingleFrame(NUVEC *position, f32 radius);
struct Unk00419830Vec;
void *GetUnk00936168();
Unk00419830Vec *GetUnk0093616cPtr();

// GLOBAL: LEGOBATMAN 0x00ab3648
extern i32 HIGHGAMEOBJECT;
// GLOBAL: LEGOBATMAN 0x00ab364c
extern char *g_unk00ab364c;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00ad1dc8
extern u64 GameAntinodeGrid[64];

// from saga-pc legoapi/gameantinode.cpp
// FUNCTION: LEGOBATMAN 0x0065de00
void GameAntinode_Update(void *opaque_system) {
  ANTINODESYS *system = (ANTINODESYS *)opaque_system;
  ANTINODE *node;
  ANTINODE *next;
  u8 min_x;
  u8 min_z;
  u8 max_x;
  u8 max_z;
  i32 i;
  i32 x;
  i32 z;
  i32 found;
  i32 object_count;
  AntObject *object;
  AntActiveNode *active;
  f32 remaining;
  if (!system) {
    return;
  }
  memset(GameAntinodeGrid, 0, 64 * sizeof(u64));
  object_count = HIGHGAMEOBJECT;
  object = (AntObject *)g_unk00ab364c;
  for (i = 0; i < object_count; ++i, ++object) {
    if (!(object->flags & 0x1000) || object->dead) {
      continue;
    }
    GameAntinode_FindGridPosition(
        system->world, &object->collision_position, object->collision_radius,
        object->collision_radius, &min_x, &min_z, &max_x, &max_z);
    for (x = 0; x < max_x - min_x + 1; ++x) {
      for (z = 0; z < max_z - min_z + 1; ++z) {
        GameAntinodeGrid[min_x + x] |= (u64)1 << (min_z + z);
      }
    }
  }
  if (GetUnk00936168() != NULL) {
    NUVEC *target = (NUVEC *)GetUnk0093616cPtr();
    GameAntinode_FindGridPosition(system->world, target, .1f, .1f, &min_x,
                                  &min_z, &max_x, &max_z);
    for (x = 0; x < max_x - min_x + 1; ++x) {
      for (z = 0; z < max_z - min_z + 1; ++z) {
        GameAntinodeGrid[min_x + x] |= (u64)1 << (min_z + z);
      }
    }
  }
  for (node = system->used; node; node = next) {
    next = node->next;
    if (node->remaining_time > 0.0f) {
      remaining = node->remaining_time - FRAMETIME;
      node->remaining_time = remaining;
      if (remaining <= 0.0f) {
        GameAntinode_UnregisterAntiNode(system, node);
        continue;
      }
    }
    found = 0;
    for (x = 0; x < node->grid_max_x - node->grid_min_x + 1 && !found; ++x) {
      for (z = 0; z < node->grid_max_z - node->grid_min_z + 1 && !found; ++z) {
        if (GameAntinodeGrid[node->grid_min_x + x] &
            ((u64)1 << (node->grid_min_z + z))) {
          found = 1;
        }
      }
    }
    if (found) {
      active = (AntActiveNode *)AIAntinodeCreateSingleFrame(&node->position,
                                                            node->radius);
      if (active) {
        active->base_radius = node->extent_x;
        active->base_height = node->extent_z;
        active->type = node->shape;
        active->min_y = node->min_y;
        active->max_y = node->max_y;
        active->rotation = node->angle;
        active->excluded_character_types[0] = node->user_data[1];
        active->excluded_character_types[1] = node->user_data[2];
        if (node->reserved_37 & 1) {
          active->game_flags |= 8;
        }
      }
    }
  }
}

// from saga-pc legoapi/gameantinode.cpp
// FUNCTION: LEGOBATMAN 0x0065e120
void GameAntiNodeData_Init(void *opaque_data, nuhspecial_s *special) {
  GAME_ANTI_NODE_DATA *data = (GAME_ANTI_NODE_DATA *)opaque_data;
  NUVEC minimum;
  NUVEC maximum;
  NUMTX *matrix;
  f32 x;
  f32 z;
  f32 difference;
  f32 y;
  f32 temporary;
  if (data != NULL) {
    memset(data, 0, sizeof(*data));
    if (special != NULL && NuSpecialExistsFn(special)) {
      NuSpecialGetBounds(special, &minimum, &maximum);
      matrix = NuSpecialGetMtx(special);
      NuVecMtxTransform(&minimum, &minimum, matrix);
      NuVecMtxTransform(&maximum, &maximum, matrix);
      (temporary = ((maximum.x - minimum.x) * 0.5),
       *(u32 *)&x = *(u32 *)&temporary & 0x7fffffff);
      (temporary = ((maximum.z - minimum.z) * 0.5),
       *(u32 *)&z = *(u32 *)&temporary & 0x7fffffff);
      difference = GameantinodeFabs(x - z);
      if (difference < 0.01f) {
        data->shape = 0;
        data->radius = x;
      } else {
        data->shape = 1;
        if (x > z) {
          data->radius = x;
        } else {
          data->radius = z;
        }
      }
      data->extent_x = x;
      data->extent_z = z;
      (temporary = ((maximum.y - minimum.y) * 0.5),
       *(u32 *)&y = *(u32 *)&temporary & 0x7fffffff);
      data->min_y = -y;
      data->max_y = y;
    }
  }
}

extern "C" i16 EdFileReadShort(void);

extern "C" f32 EdFileReadFloat(void);

extern "C" void EdFileReadNuVec(nuvec_s *out);

extern "C" char EdFileReadChar(void);

// from saga-pc legoapi/gameantinode.cpp
// FUNCTION: LEGOBATMAN 0x0065e270
void GameAntiNodeData_Read(void *opaque_data) {
  GAME_ANTI_NODE_DATA *data = (GAME_ANTI_NODE_DATA *)opaque_data;
  if ((u8)EdFileReadChar() <= 0) {
    return;
  }
  EdFileReadNuVec(&data->position);
  data->radius = EdFileReadFloat();
  data->min_y = EdFileReadFloat();
  data->max_y = EdFileReadFloat();
  data->extent_x = EdFileReadFloat();
  data->extent_z = EdFileReadFloat();
  data->angle = (u16)EdFileReadShort();
  data->shape = (u8)EdFileReadChar();
  data->mode = (u8)EdFileReadChar();
}

// TCS layout, from saga-pc legoapi/gameantinode.cpp
typedef struct antinode_data_s { // size 0x24
  NUVEC position;                // 0x00
  f32 radius;                    // 0x0c
  f32 min_y;                     // 0x10
  f32 max_y;                     // 0x14
  f32 extent_x;                  // 0x18
  f32 extent_z;                  // 0x1c
  u16 angle;                     // 0x20
  u8 shape;                      // 0x22
  u8 mode;                       // 0x23
} ANTINODE_DATA;

// from saga-pc legoapi/gameantinode.cpp
// FUNCTION: LEGOBATMAN 0x0065d9b0
void GameAntinode_UnregisterAntiNode(void *opaque_system, void *opaque_node) {
  ANTINODESYS *system = (ANTINODESYS *)opaque_system;
  ANTINODE *node = (ANTINODE *)opaque_node;
  ANTINODE *previous;
  if (!system || !system->used || !node) {
    return;
  }
  previous = system->used;
  if (previous == node) {
    system->used = previous->next;
    node->next = system->free;
    system->free = node;
  } else {
    while (previous->next) {
      if (previous->next == node) {
        previous->next = node->next;
        node->next = system->free;
        system->free = node;
        break;
      }
      previous = previous->next;
    }
  }
  system->count--;
}

void *GameAntinode_RegisterAntiNode(void *, NUVEC *, f32, f32, f32, u16, i32,
                                    f32);

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

extern NUVEC v000;
void GameAntinode_FindGridPosition(void *world, NUVEC *pos, f32 w, f32 h,
                                   u8 *min_x, u8 *min_z, u8 *max_x, u8 *max_z);

// FUNCTION: LEGOBATMAN 0x0065e2d0
// from saga-pc legoapi/gameantinode.cpp
void *GameAntinode_RegisterAntiNode(void *opaque_system, NUVEC *position,
                                    f32 radius, f32 extent_x, f32 extent_z,
                                    u16 angle, i32 shape, f32 duration) {
  ANTINODESYS *system = (ANTINODESYS *)opaque_system;
  ANTINODE *node;
  f32 size;
  if (system == NULL || system->free == NULL) {
    return NULL;
  }
  node = system->free;
  if (position != NULL) {
    node->position = *position;
  } else {
    node->position = v000;
  }
  node->radius = radius;
  node->extent_x = extent_x;
  node->extent_z = extent_z;
  node->min_y = node->position.y - default_path_heighttol;
  node->max_y = node->position.y + default_path_heighttol;
  node->shape = (u8)shape;
  node->angle = angle;
  node->remaining_time = duration;
  switch ((u8)shape) {
  case 1:
    size = node->extent_x > node->extent_z ? node->extent_x : node->extent_z;
    break;
  case 2:
    size = NuFsqrt(node->extent_x * node->extent_x +
                   node->extent_z * node->extent_z);
    break;
  default:
    size = node->radius;
    break;
  }
  node->radius = size;
  GameAntinode_FindGridPosition(system->world, &node->position, size, size,
                                &node->grid_min_x, &node->grid_min_z,
                                &node->grid_max_x, &node->grid_max_z);
  system->free = node->next;
  node->next = system->used;
  ++system->count;
  system->used = node;
  return node;
}

// from saga-pc legoapi/gameantinode.cpp
// FUNCTION: LEGOBATMAN 0x0065e3f0
void *GameAntinode_RegisterAntiNodeUsingData(void *system, NUVEC *position,
                                             u16 angle, void *opaque_data,
                                             f32 duration, i32 disabled) {
  ANTINODE_DATA *data = (ANTINODE_DATA *)opaque_data;
  ANTINODE *node = NULL;
  NUVEC centre;
  if (disabled != 0 || (data->mode & 1) != 0) {
    return NULL;
  }
  if (system != NULL && position != NULL) {
    centre = data->position;
    NuVecRotateY(&centre, &centre, angle);
    NuVecAdd(&centre, &centre, position);
    node = (ANTINODE *)GameAntinode_RegisterAntiNode(
        system, &centre, data->radius, data->extent_x, data->extent_z,
        (u16)(angle + data->angle), data->shape, duration);
    if (node != NULL) {
      node->min_y = data->min_y + position->y;
      node->max_y = data->max_y + position->y;
    }
  }
  return node;
}

// FUNCTION: LEGOBATMAN 0x0065e4d0
void *FUN_0065e4d0(void *opaque_system, ANTINODE *node, NUVEC *position,
                   u16 angle, void *opaque_data, f32 duration, i32 disabled) {
  ANTINODESYS *system = (ANTINODESYS *)opaque_system;
  ANTINODE_DATA *data = (ANTINODE_DATA *)opaque_data;
  f32 size;
  if (position != NULL && data != NULL) {
    i32 off = (data->mode & 1) ? 1 : disabled;
    if (node != NULL) {
      if (off != 0) {
        GameAntinode_UnregisterAntiNode(system, node);
        return NULL;
      }
      node->position = data->position;
      NuVecRotateY(&node->position, &node->position, angle);
      NuVecAdd(&node->position, &node->position, position);
      node->radius = data->radius;
      node->extent_x = data->extent_x;
      node->extent_z = data->extent_z;
      node->min_y = data->min_y + node->position.y;
      node->max_y = data->max_y + node->position.y;
      node->angle = data->angle + angle;
      node->shape = data->shape;
      node->remaining_time = duration;
      switch (node->shape) {
      case 1:
        size =
            node->extent_x > node->extent_z ? node->extent_x : node->extent_z;
        break;
      case 2:
        size = NuFsqrt(node->extent_x * node->extent_x +
                       node->extent_z * node->extent_z);
        break;
      default:
        size = node->radius;
        break;
      }
      GameAntinode_FindGridPosition(system->world, &node->position, size, size,
                                    &node->grid_min_x, &node->grid_min_z,
                                    &node->grid_max_x, &node->grid_max_z);
    } else if (off == 0) {
      node = (ANTINODE *)GameAntinode_RegisterAntiNodeUsingData(
          system, position, angle, data, duration, 0);
    }
  }
  return node;
}

// FUNCTION: LEGOBATMAN 0x0065e660
void Unk_0065e660(void) {}
