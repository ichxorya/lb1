// batman/unk_00511810.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include <stddef.h>

#include "../gameapi/gameobject_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_unk.h"

// FUNCTION: LEGOBATMAN 0x00511810
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// AI locator: only the fields used here.
struct Unk00511870Locator {
  u8 pad0[0x10];
  nuvec_s position; // 0x10
  u8 pad1c[0x20 - 0x1c];
  u8 path_info[1]; // 0x20
};

extern GameObject_s *Player[8];
extern GameObject_s *player;
// GLOBAL: LEGOBATMAN 0x009cf568
static Unk00511870Locator *g_unk009cf568;

struct AILOCATOR_s *AIPathFindLocator(AISYS_s *sys, char *name);

// Stand-in for 0x00511840 (not matched yet): the only writer of the locator,
// so that it can be static.
void Unk_InlineUser_00511840(WORLDINFO_s *world) {
  g_unk009cf568 =
      (Unk00511870Locator *)AIPathFindLocator(world->aiSys2bf8, "Split_Party");
}

f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
// Called here with a sixth argument the definition does not take.
void FUN_00449a10(struct AISYS *system, nuvec_s *position, void *path_info,
                  nuvec_s *path_position, struct AIPATH *path, i32 mask);

// FUNCTION: LEGOBATMAN 0x00511870
void FUN_00511870(WORLDINFO_s *world) {
  i32 count = 0;
  GameObject_s *found = NULL;
  nuvec_s *position = NULL;
  if (g_unk009cf568 == NULL) {
    return;
  }
  for (i32 i = 0; i < 8; i++) {
    GameObject_s *object = Player[i];
    if (object != NULL && (object->flags1fc & 0x1000) != 0 &&
        object->b257 == 0 && (object->flags1fc & 0x80) != 0) {
      position = &object->v80;
      if (!(position->x < -57.0 || position->x > -47.0f ||
            position->z < -5.2f || position->z > -4.22f)) {
        if (++count >= 2) {
          return;
        }
        found = object;
      }
    }
  }
  if (found == NULL) {
    return;
  }
  g_unk009cf568->position = *position;
  if (player->v80.y < 1.1f) {
    g_unk009cf568->position.y = 1.5f;
  } else {
    g_unk009cf568->position.y = 0.0f;
  }
  g_unk009cf568->position.y =
      GameShadow(NULL, &g_unk009cf568->position, 0.2f, -1);
  FUN_00449a10((struct AISYS *)world->aiSys2bf8, &g_unk009cf568->position,
               g_unk009cf568->path_info, &g_unk009cf568->position, NULL, 0xff);
}

// FUNCTION: LEGOBATMAN 0x00511a10
void Unk_00511a10(void) {}

// FUNCTION: LEGOBATMAN 0x00511a20
static f32 NuFabs(f32 f);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00511810(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
  v[2] = NuFabs(a);
}
