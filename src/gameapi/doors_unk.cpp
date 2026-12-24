// gameapi/doors_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "gameapi_types.h"
#include "gizmo_unk.h"
#include <stddef.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00614760
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00614780
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00614820
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuplane.h"

typedef struct DOORSPLINE_s {
  i16 length; // 0x00
  u16 pad2;
  u32 pad4;
  nuvec_s *pts; // 0x08
} DOORSPLINE_s;

typedef struct DOOR_s {
  char name[0x80];               // 0x00
  char camera_spline_name[0x20]; // 0x80
  DOORSPLINE_s *spline;          // 0xa0
  nuvec_s point0;                // 0xa4
  nuvec_s point1;                // 0xb0
  nuvec_s opposite_midpoint;     // 0xbc
  nuvec_s point3;                // 0xc8
  nuvec_s pos;                   // 0xd4
  f32 radius;                    // 0xe0
  nuvec_s normal;                // 0xe4
  i16 level;                     // 0xf0
  i16 level_f2;                  // 0xf2
  i16 freeplay_level;            // 0xf4
  u8 teleport_in;                // 0xf6, 0 = "air"
  u8 teleport_out;               // 0xf7, 0 = "air"
  i8 next_sock;                  // 0xf8
  u8 flags;                      // 0xf9
  i8 vehicle;                    // 0xfa
  u8 active;                     // 0xfb
  DOORSPLINE_s *camera_spline;   // 0xfc
  f32 camera_wait;               // 0x100
  f32 camera_blend_time;         // 0x104
  u64 takeover_character_mask;   // 0x108
  NUPLANE plane;                 // 0x110
  void *cutscene;                // 0x120
  u32 pad124;
} DOOR_s;

typedef struct WORLDINFO_s {
  u8 pad0[0x104];
  VARIPTR buf104; // 0x104
  u8 pad108[0x120 - 0x108];
  i32 level_idx; // 0x120
  i32 area_idx;  // 0x124
  u8 pad128[0x12c - 0x128];
  struct LEVELDATA_s *current_level; // 0x12c
  struct AREADATA_s *area;           // 0x130
  u8 pad134[0x140 - 0x134];
  struct nugscn_s *scn140; // 0x140
  u8 pad144[0x2af0 - 0x144];
  void *cutscene_sys; // 0x2af0
  u8 pad2af4[0x2b0c - 0x2af4];
  struct GIZMOSYS_s *gizmo_sys; // 0x2b0c
  u8 pad2b10[0x2bf8 - 0x2b10];
  struct AISYS_s *aisys; // 0x2bf8
  u8 pad2bfc[0x47a8 - 0x2bfc];
  DOOR_s *doors;      // 0x47a8
  i32 door_count;     // 0x47ac
  DOOR_s *start_door; // 0x47b0
} WORLDINFO_s;

#define DOOR_FLAG_USE_AS_START 0x8

// GLOBAL: LEGOBATMAN 0x00acb080
DOOR_s *setlastdoor_last;

void NuVecAdd(NUVEC *v, NUVEC *v0, NUVEC *v1);
void NuVecScale(NUVEC *v, NUVEC *v0, f32 k);
f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);
void NuVecSurfaceNormal(NUVEC *v, NUVEC *v0, NUVEC *v1, NUVEC *v2);
void NuVecSub(NUVEC *v, NUVEC *v0, NUVEC *v1);
void NuPlnEqn(NUPLANE *out, NUVEC *pnt0, NUVEC *pnt1, NUVEC *pnt2);

// from saga-pc legoapi/doors.cpp
// FUNCTION: LEGOBATMAN 0x00614f40
void Doors_Init(WORLDINFO_s *world) {
  DOOR_s *door;
  i32 index;
  setlastdoor_last = NULL;
  world->start_door = NULL;
  door = world->doors;
  if (door == NULL) {
    return;
  }
  for (index = 0; index < world->door_count; ++index, ++door) {
    f32 distance;
    NuVecAdd(&door->pos, &door->spline->pts[0], &door->spline->pts[1]);
    NuVecAdd(&door->pos, &door->pos, &door->spline->pts[2]);
    NuVecAdd(&door->pos, &door->pos, &door->spline->pts[3]);
    NuVecScale(&door->pos, &door->pos, 0.25f);
    door->radius = NuVecDist(&door->pos, &door->spline->pts[0], NULL);
    distance = NuVecDist(&door->pos, &door->spline->pts[1], NULL);
    if (distance > door->radius) {
      door->radius = distance;
    }
    distance = NuVecDist(&door->pos, &door->spline->pts[2], NULL);
    if (distance > door->radius) {
      door->radius = distance;
    }
    distance = NuVecDist(&door->pos, &door->spline->pts[3], NULL);
    if (distance > door->radius) {
      door->radius = distance;
    }
    door->radius *= 1.01f;
    NuVecSurfaceNormal(&door->normal, &door->spline->pts[0],
                       &door->spline->pts[1], &door->spline->pts[3]);
    door->point0 = door->spline->pts[0];
    door->point1 = door->spline->pts[1];
    door->point3 = door->spline->pts[3];
    NuVecAdd(&door->opposite_midpoint, &door->point1, &door->point3);
    NuVecScale(&door->opposite_midpoint, &door->opposite_midpoint, 0.5f);
    NuVecSub(&door->opposite_midpoint, &door->opposite_midpoint, &door->point0);
    NuVecScale(&door->opposite_midpoint, &door->opposite_midpoint, 2.0f);
    NuVecAdd(&door->opposite_midpoint, &door->opposite_midpoint, &door->point0);
    NuVecSurfaceNormal(&door->normal, &door->point0, &door->point1,
                       &door->point3);
    NuPlnEqn(&door->plane, &door->point0, &door->point1, &door->point3);
    if (world->start_door == NULL &&
        (door->flags & DOOR_FLAG_USE_AS_START) != 0 &&
        door->spline->length >= 6) {
      world->start_door = door;
    }
  }
}

// Partial view of a menu; only the fields this file touches.
struct MENU_s {
  u8 pad0[0xa];
  i16 selected_row; // 0x0a
  u8 pad0c[2];
  i16 first_row; // 0x0e
  u8 pad10[2];
  i16 last_row; // 0x12
  u8 pad14[0x64 - 0x14];
  i32 confirm; // 0x64
  i32 cancel;  // 0x68
  u8 pad6c[0x90 - 0x6c];
  f32 scale; // 0x90
  u8 pad94[4];
  f32 y; // 0x98
  u8 pad9c[0xa4 - 0x9c];
  f32 row_step; // 0xa4
};

struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern struct GameObject_s *Players[8];
// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 g_unk00ab093c;
// GLOBAL: LEGOBATMAN 0x00960308
extern i32 pause_i_pad;
void FUN_006158f0(WORLDINFO_s *world, DOOR_s *door, struct GameObject_s *object,
                  i32 mode);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void MenuReset(void);
void BackupMenu(void);
void ResumeGame(i32 play_sound);

// FUNCTION: LEGOBATMAN 0x006161c0
void FUN_006161c0(MENU_s *menu) {
  if (menu->confirm != 0) {
    DOOR_s *door = &WORLD->doors[menu->selected_row - menu->first_row];
    if (door->flags & 0x20) {
      if (g_unk00ab093c != 0 && pause_i_pad != -1 &&
          Players[pause_i_pad] != NULL) {
        FUN_006158f0(WORLD, door, Players[pause_i_pad], 1);
        MenuReset();
        ResumeGame(0);
      } else {
        GameAudio_PlaySfx(0x45, NULL, 0, 0);
      }
    } else {
      FUN_006158f0(WORLD, door, NULL, 1);
    }
  } else if (menu->cancel != 0) {
    BackupMenu();
  }
}

// FUNCTION: LEGOBATMAN 0x00616260
void Unk_00616260(void) {}

// FUNCTION: LEGOBATMAN 0x00616270
void Unk_00616270(void) {}

// FUNCTION: LEGOBATMAN 0x00616280
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x00616360
static f32 NuCosApprox(i32 angle);

// GLOBAL: LEGOBATMAN 0x00acb000
char Door_ExitName[64];

// GLOBAL: LEGOBATMAN 0x00acb060
i32 Door_Start;

// GLOBAL: LEGOBATMAN 0x00963654
i32 Door_NextSock = -1;

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);

// GLOBAL: LEGOBATMAN 0x00963658
extern u8 Door_ConfigKeywords[];
// GLOBAL: LEGOBATMAN 0x00acaffc
static WORLDINFO_s *D_worldinfo;
// GLOBAL: LEGOBATMAN 0x00acafe0
static DOOR_s *D_door;
// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;

// FUNCTION: LEGOBATMAN 0x00614d10
void Doors_Configure(WORLDINFO_s *world, char *config) {
  NUFPAR *parser;
  DOOR_s *door;
  i32 in_door;
  world->doors = NULL;
  if (world->scn140 == NULL) {
    return;
  }
  parser = NuFParCreateMem("doors", config, 0xffff);
  if (parser == NULL) {
    return;
  }
  world->buf104.addr = (world->buf104.addr + 15) & ~15u;
  world->doors = door = (DOOR_s *)world->buf104.addr;
  NuFParPushCom(parser, Door_ConfigKeywords);
  in_door = 0;
  while (NuFParGetLine(parser) != 0) {
    if (NuFParGetWord(parser) == 0) {
      continue;
    }
    if (in_door) {
      if (NuStrICmp(parser->word_buf, "door_end") == 0) {
        in_door = 0;
        if (door->spline != NULL && door->level != -1) {
          if (door->freeplay_level == -1) {
            door->freeplay_level = door->level;
          }
          ++door;
          ++world->door_count;
        }
      } else {
        NuFParInterpretWord(parser);
      }
    } else if (NuStrICmp(parser->word_buf, "door_start") == 0) {
      in_door = 1;
      D_worldinfo = world;
      D_door = door;
      door->name[0] = '\0';
      door->camera_spline_name[0] = '\0';
      door->spline = NULL;
      door->pos = v000;
      door->radius = 1.0f;
      door->normal = v001;
      door->level = -1;
      door->level_f2 = -1;
      door->freeplay_level = -1;
      door->next_sock = -1;
      door->flags = 0;
      door->vehicle = -1;
      door->active = 0;
      door->camera_spline = NULL;
      door->camera_wait = 0.0f;
      door->camera_blend_time = 1.0f;
      door->takeover_character_mask = 0;
    }
  }
  NuFParDestroy(parser);
  if (world->door_count > 0) {
    world->buf104.addr = ((u32)door + 15) & ~15u;
  } else {
    world->doors = NULL;
  }
}

// name is a Mac pairing hint (order): verify
// from saga legoapi/props/doors/doors.cpp
// FUNCTION: LEGOBATMAN 0x00614f20
void Door_Reset() {
  Door_ExitName[0] = '\0';
  Door_Start = 0;
  Door_NextSock = -1;
}

// FUNCTION: LEGOBATMAN 0x00615190
DOOR_s *Door_FindByName(WORLDINFO_s *world, char *name) {
  DOOR_s *door = world->doors;
  if (door != 0) {
    for (i32 i = 0; i < world->door_count; i++, door++) {
      if (NuStrICmp(name, door->name) == 0) {
        return door;
      }
    }
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00acb068
extern i32 Door_UseCutCam;
// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOBATMAN 0x00acb040
extern char Door_ExitCameraSplineName[];
// GLOBAL: LEGOBATMAN 0x00acafd4
extern nuvec_s Door_CutCamPos0;
// GLOBAL: LEGOBATMAN 0x00acafe8
extern nuvec_s Door_CutCamPos1;
// GLOBAL: LEGOBATMAN 0x00acafc8
extern f32 Door_CutCamWaitTime;
// GLOBAL: LEGOBATMAN 0x00acafe4
extern f32 Door_CutCamWait;
// GLOBAL: LEGOBATMAN 0x00acaff4
extern f32 Door_CutCamBlendTime;
// GLOBAL: LEGOBATMAN 0x00acb06c
extern i32 Door_CutLookAtPlayers;

// FUNCTION: LEGOBATMAN 0x006151e0
void Door_SetCutCam(DOOR_s *door) {
  Door_UseCutCam = 0;
  if (door->camera_spline != 0) {
    Door_UseCutCam = 1;
    Door_CutCamPos0 = door->camera_spline->pts[0];
    Door_CutCamPos1 = door->camera_spline->pts[1];
  } else {
    if (door->camera_spline_name[0] == '\0' ||
        door->level == WORLD->level_idx) {
      return;
    }
    Door_UseCutCam = 1;
    NuStrCpy(Door_ExitCameraSplineName, door->camera_spline_name);
  }
  Door_CutCamWait = Door_CutCamWaitTime = door->camera_wait;
  Door_CutCamBlendTime = door->camera_blend_time;
  Door_CutLookAtPlayers = door->flags & 2;
}

// GLOBAL: LEGOBATMAN 0x00ab3710
extern PLAYERSTARTENTRY PlayerStart[8];

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

#include "../batman/leveldata_unk.h"

// GLOBAL: LEGOBATMAN 0x00aca894
extern LEVELDATA *LDataList;

extern f32 g_unk0085cae0;
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// FUNCTION: LEGOBATMAN 0x00615490
u8 *FindDoorEntry_00615490(u8 *ctx, i32 level, i32 id, nuvec_s *pos) {
  u8 *e = *(u8 **)(ctx + 0x47a8);
  u8 *best;
  if (e == 0) {
    return 0;
  }
  f32 bestDist = g_unk0085cae0;
  best = 0;
  for (i32 i = 0; i < *(i32 *)(ctx + 0x47ac); i++, e += 0x128) {
    if (e[0xf9] & 4) {
      continue;
    }
    i16 a = *(i16 *)(e + 0xf0);
    if ((u16)a == 0xffff) {
      continue;
    }
    // The `!pos` return is written in both arms: c2 merges the copies, but
    // counts both uses of pos when it hands out ebp and ebx.
    if (id != -1 && a == id) {
      if (!pos) {
        return e;
      }
    } else {
      if (level == -1 ||
          (i32) * (i8 *)((u8 *)LDataList + a * 0x150 + 0xab) != level) {
        continue;
      }
      if (!pos) {
        return e;
      }
    }
    f32 d = NuVecDistSqr(pos, (nuvec_s *)(e + 0xd4), 0);
    if (d < bestDist) {
      bestDist = d;
      best = e;
    }
  }
  return best;
}

i32 FUN_0061b460(i32 *key);
// GLOBAL: LEGOBATMAN 0x00acafcc
extern i32 g_unk00acafcc;

// FUNCTION: LEGOBATMAN 0x006152c0
static void *Door_UnplayedCutScene(DOOR_s *door) {
  if (door->cutscene != NULL && FUN_0061b460((i32 *)door->cutscene) == 0) {
    return door->cutscene;
  }
  g_unk00acafcc = 0;
  return NULL;
}

// Keeps Door_UnplayedCutScene alive and static until its caller is found.
void *Unk_InlineUser_006152c0(DOOR_s *a, DOOR_s *b) {
  void *first = Door_UnplayedCutScene(a);
  if (first != NULL) {
    return first;
  }
  return Door_UnplayedCutScene(b);
}

// 0x2e90 bytes per entry; only the completion flag byte is evidenced.
struct Unk009ca958 {
  u8 pad0000[0x2800];
  u8 flags2800; // 0x2800, bit 0 = completed
  u8 pad2801[0x2e90 - 0x2801];
};

// GLOBAL: LEGOBATMAN 0x009ca958
extern Unk009ca958 *g_unk009ca958;

i32 InStory(void);

// FUNCTION: LEGOBATMAN 0x006152f0
i32 Door_DestinationLevel(DOOR_s *door) {
  if (InStory() == 0 && door->freeplay_level != -1)
    return door->freeplay_level;
  if (door->level_f2 != -1) {
    if (LDataList[door->level].area_index != -1 &&
        LDataList[door->level_f2].area_index ==
            LDataList[door->level].area_index &&
        LDataList[door->level].area_level_index != -1 &&
        (g_unk009ca958[LDataList[door->level].area_level_index].flags2800 & 1))
      return door->level_f2;
  }
  return door->level;
}

// FUNCTION: LEGOBATMAN 0x00615390
i32 StartDoorPositions(void) {
  Door_Start = 0;
  if (Door_ExitName[0] != '\0') {
    DOOR_s *door = WORLD->doors;
    if (door != 0) {
      for (i32 i = 0; i < WORLD->door_count; i++, door++) {
        if (door->spline != 0 && NuStrICmp(door->name, Door_ExitName) == 0) {
          for (i32 i = 0; i < 8; i++) {
            i32 k = i * 2 + 4;
            if (door->spline->length > k + 1) {
              nuvec_s tmp;
              PlayerStart[i].pos = &door->spline->pts[k];
              NuVecSub(&tmp, &door->spline->pts[k + 1], PlayerStart[i].pos);
              PlayerStart[i].angle = NuAtan2D(tmp.x, tmp.z);
            } else {
              PlayerStart[i].pos = PlayerStart[i - 1].pos;
              PlayerStart[i].angle = PlayerStart[i - 1].angle;
            }
          }
          Door_Start = 1;
          return 1;
        }
      }
    }
    Door_ExitName[0] = '\0';
  }
  return 0;
}

// Partial view of a player/NPC object; only the fields this file touches.
struct GameObject_s {
  u8 pad0[0x58];
  i16 angle58; // 0x58
  i16 angle5a; // 0x5a
  nuvec_s pos; // 0x5c
  f32 vel_x;   // 0x68
  f32 vel_y;   // 0x6c
  f32 vel_z;   // 0x70
  u8 pad74[0x8c - 0x74];
  nuvec_s start_pos; // 0x8c
  u8 pad98[0xa8 - 0x98];
  f32 origin_scale; // 0xa8
  u8 padac[0x1f8 - 0xac];
  u32 flags1f8; // 0x1f8
  u32 flags1fc; // 0x1fc
  f32 move_x;   // 0x200
  f32 move_y;   // 0x204
  f32 move_z;   // 0x208
  u8 pad20c[0x246 - 0x20c];
  i16 angle246; // 0x246
  u8 pad248[5];
  u8 b24d; // 0x24d
  u8 pad24e[9];
  u8 b257; // 0x257
  u8 pad258[0x290 - 0x258];
  u8 packet[1]; // 0x290
  u8 pad291[0x3dc - 0x291];
  nuvec_s pos3dc; // 0x3dc
  u8 pad3e8[0x9db - 0x3e8];
  i8 context; // 0x9db
  u8 pad9dc[0x131c - 0x9dc];
  u8 b131c; // 0x131c
  u8 pad131d[5];
  u8 b1322; // 0x1322
  u8 pad1323[0x1418 - 0x1323];
  u32 flags1418; // 0x1418
  u8 pad141c[0x1524 - 0x141c];
  f32 bottom; // 0x1524
  f32 top;    // 0x1528
};

// Same layout as LEVELDATA_s, but the name Hub_ActivateDoorMenu mangles.
struct HIDOORLEVEL_s {
  u8 pad00[0x64];
  u32 flags; // 0x64
  u8 pad68[0xab - 0x68];
  i8 area_index; // 0xab
};

struct AREADATA_s {
  u8 pad0[0x7c];
  u8 flags7c; // 0x7c
};

// Per-player state at 0x00ab3661, stride 0x14.
struct Unk3661Entry {
  u8 value;
  u8 flag;
  u8 pad2[0x12];
};

struct AISYS_s;
struct GAMECAMERA_s;
struct Unk5f8e80View;

typedef void (*DoorCallback)(WORLDINFO_s *world, DOOR_s *door);

// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Players[8];
// GLOBAL: LEGOBATMAN 0x00ab3661
extern Unk3661Entry g_unk00ab3661[8];
// GLOBAL: LEGOBATMAN 0x00aca89c
extern HIDOORLEVEL_s *g_unk00aca89c;
// GLOBAL: LEGOBATMAN 0x00ab0894
extern i32 FreePlay;
// GLOBAL: LEGOBATMAN 0x00ab084c
extern i32 ChallengeMode;
// GLOBAL: LEGOBATMAN 0x00ab089c
extern u32 ResetBits;
// GLOBAL: LEGOBATMAN 0x00acafd0
extern i32 g_unk00acafd0;
// GLOBAL: LEGOBATMAN 0x00acaff8
extern DOOR_s *g_unk00acaff8;
// GLOBAL: LEGOBATMAN 0x00acb070
extern i32 g_unk00acb070;
// GLOBAL: LEGOBATMAN 0x00acb084
extern DoorCallback g_unk00acb084;
// GLOBAL: LEGOBATMAN 0x00acb7a8
extern void *g_unk00acb7a8;

#include "../nu2api/numath/nurand.h"
void Player_ClearContext(GameObject_s *object, i32 mode);
void Player_ResetContexts(GameObject_s *object);
i32 SetObjOnSurface(Unk5f8e80View *o, i32 mode);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
void AISysGetCharacterPathPos(AISYS_s *system, void *object, void *packet,
                              i32 checks, i32 ground);
void *NewCutScene(void *info, void *system, char *name, i32 extra);
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
HIDOORLEVEL_s *Area_FindStatusLevel(AREADATA_s *area, i32 *index);
void Hub_ActivateDoorMenu(WORLDINFO_s *world, DOOR_s *door,
                          HIDOORLEVEL_s **level);
void NewGameMode(void);

// GLOBAL: LEGOBATMAN 0x009630d0
extern f32 g_unk009630d0;
// GLOBAL: LEGOBATMAN 0x0099e3cc
extern f32 g_unk0099e3cc;
// GLOBAL: LEGOBATMAN 0x0099e3e0
extern f32 dme_sy;
void GameDrawMenuEntry(MENU_s *menu, char *text);

// FUNCTION: LEGOBATMAN 0x00615790
void MenuDrawGotoDoor(MENU_s *menu) {
  char text[0x80];
  i32 i;
  menu->scale = g_unk009630d0;
  menu->row_step =
      (menu->last_row - menu->first_row) * g_unk0099e3cc * menu->scale * 0.5;
  menu->y = -menu->selected_row * g_unk0099e3cc * menu->scale;
  for (i = 0; i < WORLD->door_count; i++) {
    dme_sy = menu->scale;
    NuStrCpy(text, WORLD->doors[i].name);
    if ((u16)WORLD->doors[i].level != 0xffff &&
        WORLD->doors[i].level != WORLD->level_idx) {
      NuStrCat(text, "~2 >>> ~0");
      NuStrCat(text, LDataList[WORLD->doors[i].level].name);
    }
    GameDrawMenuEntry(menu, text);
  }
}

// FUNCTION: LEGOBATMAN 0x006158f0
void FUN_006158f0(WORLDINFO_s *world, DOOR_s *door, GameObject_s *object,
                  i32 mode) {
  HIDOORLEVEL_s *level;
  void *cutscene;
  i32 dest;
  i32 i;

  if (door->flags & 0x10) {
    if (Players[0] == NULL || !(Players[0]->flags1fc & 0x80) ||
        Players[1] == NULL || !(Players[1]->flags1fc & 0x80)) {
      return;
    }
  }
  if (g_unk00aca89c != NULL) {
    return;
  }
  if ((u16)door->level != 0xffff) {
    if (object != NULL && door->level == world->level_idx &&
        (door->flags & 0x20) && door->spline->length >= 6) {
      nuvec_s *pts = door->spline->pts;
      object->pos = door->spline->pts[4];
      object->vel_z = object->vel_x = 0.0f;
      object->pos3dc = object->pos;
      AISysGetCharacterPathPos(WORLD->aisys, object, object->packet, 0xff, 1);
      if (door->teleport_out == 1) {
        object->angle5a = object->angle58 = object->angle246 =
            NuAtan2D(pts[5].x - pts[4].x, pts[5].z - pts[4].z);
        Player_ClearContext(object, 1);
        Player_ResetContexts(object);
        SetObjOnSurface((Unk5f8e80View *)object, 0);
      } else {
        object->angle5a = object->angle58 = object->angle246 = qrand();
        object->vel_y = 0.0f;
        object->b24d = 0;
      }
      GameCam_Blend(NULL, 1.0f, 0.0f, 1);
      return;
    }
    NuStrCpy(Door_ExitName, door->name);
    cutscene = NULL;
    if (door->cutscene != NULL && FUN_0061b460((i32 *)door->cutscene) == 0) {
      cutscene = door->cutscene;
    } else {
      g_unk00acafcc = 0;
    }
    if (cutscene != NULL) {
      if (g_unk00acafcc != 0) {
        NewCutScene(cutscene, WorldInfo_CurrentlyActive()->cutscene_sys, NULL,
                    0);
      } else {
        g_unk00acb7a8 = cutscene;
        StartDoorPositions();
        NewGameMode();
      }
      goto done;
    }
    dest = Door_DestinationLevel(door);
    if (dest != world->level_idx) {
      g_unk00aca89c = (HIDOORLEVEL_s *)&LDataList[dest];
      if (FreePlay != 0 && (g_unk00aca89c->flags & 0x80)) {
        g_unk00aca89c = Area_FindStatusLevel(WORLD->area, NULL);
        if (g_unk00aca89c != NULL) {
          if (ChallengeMode != 0) {
            ChallengeMode = 4;
          }
        } else {
          g_unk00aca89c = (HIDOORLEVEL_s *)&LDataList[dest];
        }
      }
    } else {
      StartDoorPositions();
      NewGameMode();
      for (i = 0; i < 8; i++) {
        if (Players[i] != NULL) {
          g_unk00ab3661[i].flag = Players[i]->b131c == 1;
          g_unk00ab3661[i].value = Players[i]->b257 ? 4 : Players[i]->b1322;
        }
      }
      g_unk00acb070 = 1;
    }
  done:
    Door_NextSock = door->next_sock;
    Door_SetCutCam(door);
  }
  ResetBits |= 8;
  level = g_unk00aca89c;
  if (level != NULL && (void *)level != (void *)world->current_level) {
    if (world->area != NULL && (world->area->flags7c & 0x40) &&
        !(level->flags & 0x1000000)) {
      Hub_ActivateDoorMenu(world, door, &g_unk00aca89c);
    } else if (level->area_index == world->area_idx) {
      g_unk00acafd0 = 1;
    }
  }
  g_unk00acaff8 = door;
  if (g_unk00acb084 != NULL) {
    g_unk00acb084(world, door);
  }
}

typedef struct MISSIONSYS_s MISSIONSYS;
typedef struct MISSIONDATA_s MISSIONDATA;
MISSIONDATA *Mission_Active(MISSIONSYS *ms);
float NuVecDot(nuvec_s *a, nuvec_s *b);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
i32 NuPtInPoly(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2, NUPLANE *plane);

typedef i32 (*DoorCheckCallback)(WORLDINFO_s *world, DOOR_s *door,
                                 GameObject_s *object);
// GLOBAL: LEGOBATMAN 0x00acb074
extern DoorCheckCallback g_unk00acb074;
// GLOBAL: LEGOBATMAN 0x00960488
extern i32 g_unk00960488;
// GLOBAL: LEGOBATMAN 0x00960544
extern i32 g_unk00960544;
// GLOBAL: LEGOBATMAN 0x00960548
extern i32 g_unk00960548;

// FUNCTION: LEGOBATMAN 0x00615d00
void Doors_SetLastDoor(DOOR_s *door) {
  if (door != NULL && door != setlastdoor_last) {
    NuStrCpy(Door_ExitName, door->name);
    StartDoorPositions();
    setlastdoor_last = door;
    g_unk00acaff8 = door;
  }
}

// from saga-pc legoapi/doors.cpp
// FUNCTION: LEGOBATMAN 0x00615d40
void Doors_Check(WORLDINFO_s *world, GameObject_s *object) {
  DOOR_s *door;
  NUVEC previous;
  NUVEC current;
  NUVEC previous_offset;
  NUVEC current_offset;
  NUVEC intersection;
  NUVEC block_normal;
  f32 centre_height;
  f32 previous_distance;
  f32 current_distance;
  f32 ratio;
  i32 index;
  i32 direction;
  i32 two_players;
  i32 allow = 1;
  if (object->b257 != 0 ||
      (g_unk00960488 != -1 && object->context == g_unk00960488) ||
      g_unk00aca89c != NULL ||
      (g_unk00960544 != -1 && object->context == g_unk00960544) ||
      (g_unk00960548 != -1 && object->context == g_unk00960548)) {
    return;
  }
  door = WORLD->doors;
  if (door == NULL || (object->flags1f8 & 0x40000) != 0) {
    return;
  }
  if ((object->flags1418 & 0x800) != 0) {
    allow = 0;
  }
  two_players = Players[0] != NULL && (Players[0]->flags1fc & 0x80) != 0 &&
                Players[1] != NULL && (Players[1]->flags1fc & 0x80) != 0;
  centre_height = (object->bottom + object->top) * object->origin_scale * 0.5;
  previous.x = object->start_pos.x;
  previous.y = object->start_pos.y + centre_height;
  previous.z = object->start_pos.z;
  current.x = object->pos.x;
  current.y = object->pos.y + centre_height;
  current.z = object->pos.z;
  for (index = 0; index < WORLD->door_count; ++index, ++door) {
    if ((door->flags & 4) != 0 || door->active != 0) {
      continue;
    }
    if (Mission_Active(NULL) != NULL && door->level != world->level_idx) {
      continue;
    }
    NuVecSub(&previous_offset, &previous, &door->pos);
    NuVecSub(&current_offset, &current, &door->pos);
    previous_distance = NuVecDot(&door->normal, &previous_offset);
    current_distance = NuVecDot(&door->normal, &current_offset);
    if (previous_distance < 0.0f && current_distance >= 0.0f) {
      direction = 1;
    } else if ((door->flags & 1) == 0 && previous_distance >= 0.0f &&
               current_distance < 0.0f) {
      direction = 2;
    } else {
      continue;
    }
    previous_distance = NuFabs(previous_distance);
    current_distance = NuFabs(current_distance);
    ratio = previous_distance / (current_distance + previous_distance);
    intersection.x = previous.x + (current.x - previous.x) * ratio;
    intersection.y = previous.y + (current.y - previous.y) * ratio;
    intersection.z = previous.z + (current.z - previous.z) * ratio;
    if (NuPtInPoly(&intersection, &door->point0, &door->point1, &door->point3,
                   &door->plane) == 0 &&
        NuPtInPoly(&intersection, &door->point1, &door->opposite_midpoint,
                   &door->point3, &door->plane) == 0) {
      continue;
    }
    if ((((object->flags1fc >> 7) & 1) && allow) ||
        (!((object->flags1fc >> 7) & 1) && (door->flags & 0x20) != 0 &&
         ((door->flags & 0x10) == 0 || two_players))) {
      if (g_unk00acb074 == NULL || !g_unk00acb074(world, door, object)) {
        FUN_006158f0(world, door, object, 1);
        return;
      }
    }
    if (!(NuFabs(door->normal.y) < NuSinApprox(0x1555))) {
      return;
    }
    object->pos = object->start_pos;
    block_normal = door->normal;
    if (direction == 2) {
      NuVecRotateY(&block_normal, &block_normal, 0x8000);
    }
    object->move_x = object->move_x - block_normal.x * 10.0;
    object->move_z = object->move_z - block_normal.z * 10.0;
    return;
  }
}

i32 NuFParGetInt(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);

LEVELDATA *Level_FindByName(char *name, i32 *idx_out);

DOORSPLINE_s *NuSplineFind(struct nugscn_s *scene, char *name);

// FUNCTION: LEGOBATMAN 0x00614840
void D_spline(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 64) {
    NuStrCpy(D_door->name, parser->word_buf);
    D_door->spline = NuSplineFind(D_worldinfo->scn140, D_door->name);
    if (D_door->spline == 0 || D_door->spline->length < 4) {
      D_door->spline = 0;
    } else {
      i32 i;
      for (i = 0; i < D_worldinfo->door_count; i++) {
        if (D_worldinfo->doors[i].spline == D_door->spline)
          break;
      }
      if (i < D_worldinfo->door_count)
        D_door->spline = 0;
    }
    if (D_door->spline == 0)
      D_door->name[0] = '\0';
  }
}

// FUNCTION: LEGOBATMAN 0x00614900
void D_level(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    i32 index;
    Level_FindByName(parser->word_buf, &index);
    if (index != -1)
      D_door->level = (i16)index;
  }
}

// FUNCTION: LEGOBATMAN 0x00614940
void D_level_again(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    i32 index;
    Level_FindByName(parser->word_buf, &index);
    if (index != -1)
      D_door->level_f2 = (i16)index;
  }
}

// FUNCTION: LEGOBATMAN 0x00614980
void D_level_freeplay(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    i32 index;
    Level_FindByName(parser->word_buf, &index);
    if (index != -1 && (LDataList[index].flags & 0xe0) == 0)
      D_door->freeplay_level = (i16)index;
  }
}

WORLDINFO_s *WorldInfo_CurrentlyLoading(void);
void *CutScene_Find(void *cutscene_sys, char *name);

// annotated in batman/aiactions_unk.cpp (0x00ad68ec)
// GLOBAL: LEGOBATMAN 0x0095fd48
extern u64 g_unk0095fd48;

// FUNCTION: LEGOBATMAN 0x00614b10
void D_vehicle(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "all") == 0) {
      D_door->takeover_character_mask = g_unk0095fd48;
    } else {
      i32 type = g_unk00ad68ec(parser->word_buf);
      if (type < 64)
        D_door->takeover_character_mask |= (u64)1 << type;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00614bf0
static i32 D_ParseGround(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "air") == 0)
    return 0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00614c20
void D_teleport_player(NUFPAR *parser) {
  D_door->flags |= 0x20;
  D_door->teleport_in = 1;
  D_door->teleport_out = 1;
  while (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "in") == 0) {
      D_door->teleport_in = D_ParseGround(parser);
    } else if (NuStrICmp(parser->word_buf, "out") == 0) {
      D_door->teleport_out = D_ParseGround(parser);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00614bb0
void D_cut_scene(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    D_door->cutscene = CutScene_Find(WorldInfo_CurrentlyLoading()->cutscene_sys,
                                     parser->word_buf);
  }
}

// FUNCTION: LEGOBATMAN 0x006149e0
void D_cam_spline(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 32) {
    NuStrCpy(D_door->camera_spline_name, parser->word_buf);
    D_door->camera_spline =
        NuSplineFind(D_worldinfo->scn140, D_door->camera_spline_name);
    if (D_door->camera_spline != 0 && D_door->camera_spline->length != 2) {
      D_door->camera_spline = 0;
      D_door->camera_spline_name[0] = '\0';
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00614a70
void D_cam_wait(NUFPAR *parser) {
  D_door->camera_wait = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00614a90
void D_cam_blend_time(NUFPAR *parser) {
  D_door->camera_blend_time = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00614ab0
void D_cam_lookatplayers(NUFPAR *parser) { D_door->flags |= 2; }

// FUNCTION: LEGOBATMAN 0x00614ac0
void D_one_way(NUFPAR *parser) { D_door->flags |= 1; }

// FUNCTION: LEGOBATMAN 0x00614ad0
void D_two_player_only(NUFPAR *parser) { D_door->flags |= 0x10; }

// FUNCTION: LEGOBATMAN 0x00614ae0
void D_do_not_use(NUFPAR *parser) { D_door->flags |= 4; }

// FUNCTION: LEGOBATMAN 0x00614af0
void D_next_sock(NUFPAR *parser) {
  i32 next_sock = NuFParGetInt(parser);
  if ((u32)next_sock <= 31)
    D_door->next_sock = next_sock;
}

// FUNCTION: LEGOBATMAN 0x00614ba0
void D_use_as_start(NUFPAR *parser) { D_door->flags |= 8; }

struct MINICAM_ADDSUBTITLE_s {
  i16 id;     // 0x00
  u8 b2;      // 0x02
  u8 b3;      // 0x03
  u8 b4;      // 0x04
  u8 b5;      // 0x05
  u8 b6;      // 0x06
  u8 flags;   // 0x07, 1/2: start/end times are relative
  f32 start;  // 0x08
  f32 end;    // 0x0c
  f32 f10[6]; // 0x10
};

struct MINICAM_SUBTITLE_s {
  i16 id; // 0x00
  u8 b2;  // 0x02
  u8 b3;  // 0x03
  u8 b4;  // 0x04
  u8 b5;  // 0x05
  u8 b6;  // 0x06
  u8 pad7;
  f32 start;  // 0x08
  f32 end;    // 0x0c
  f32 f10[6]; // 0x10
};

// One block: writing a subtitle may alias the count and the clock.
struct MINICAM_s {
  MINICAM_SUBTITLE_s subtitles[8]; // 0x000
  i8 subtitle_count;               // 0x140
  u8 pad141[0x1b4 - 0x141];
  f32 time; // 0x1b4
};

// GLOBAL: LEGOBATMAN 0x00acb4b8
extern MINICAM_s Minicam;

// FUNCTION: LEGOBATMAN 0x006163b0
void Minicam_AddSubtitle(const MINICAM_ADDSUBTITLE_s *add) {
  if (add != 0 && add->id != -1 && Minicam.subtitle_count < 8) {
    MINICAM_SUBTITLE_s *sub = &Minicam.subtitles[Minicam.subtitle_count];
    sub->id = add->id;
    sub->b2 = add->b2;
    sub->b3 = add->b3;
    sub->b4 = add->b4;
    sub->b5 = add->b5;
    sub->b6 = add->b6;
    sub->id = add->id;
    if (add->flags & 1)
      sub->start = add->start + Minicam.time;
    else
      sub->start = add->start;
    if (add->flags & 2)
      sub->end = add->end + Minicam.time;
    else
      sub->end = add->end;
    sub->f10[0] = add->f10[0];
    sub->f10[1] = add->f10[1];
    sub->f10[2] = add->f10[2];
    sub->f10[3] = add->f10[3];
    sub->f10[4] = add->f10[4];
    sub->f10[5] = add->f10[5];
    Minicam.subtitle_count++;
  }
}

// GLOBAL: LEGOBATMAN 0x00963708
i32 door_gizmotype_id = -1;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
i32 GizmoGetUniqueName(GIZMOSYS_s *gizmo_sys, char *prefix, char *name,
                       char *result, i32 result_size);

// FUNCTION: LEGOBATMAN 0x00615580
i32 Door_GetMaxGizmos(void *door) {
  WORLDINFO_s *world = (WORLDINFO_s *)door;
  return world != NULL ? world->current_level->max_doors : 0;
}

// FUNCTION: LEGOBATMAN 0x006155a0
void Door_AddGizmos(struct GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                    void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL && world->doors != NULL) {
    for (i32 i = 0; i < world->door_count; i++) {
      GizmoGetUniqueName(world->gizmo_sys, "Door_", world->doors[i].name,
                         &world->doors[i].name[0x40], 0x40);
      AddGizmo(gizmo_sys, type_id, NULL, &world->doors[i]);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00615620
char *Door_GetGizmoName(GIZMO *gizmo) {
  if (gizmo == NULL || gizmo->object == NULL)
    return NULL;
  DOOR_s *door = (DOOR_s *)gizmo->object;
  return &door->name[0x40];
}

// FUNCTION: LEGOBATMAN 0x00615640
i32 Door_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
  if (gizmo == NULL || gizmo->object == NULL)
    return 0;
  DOOR_s *door = (DOOR_s *)gizmo->object;
  return door->active == 0;
}

// FUNCTION: LEGOBATMAN 0x00615660
i32 Door_GetNumOutputs(GIZMO *gizmo) { return 1; }

// FUNCTION: LEGOBATMAN 0x00615670
char *Door_GetOutputName(GIZMO *gizmo, i32 output) { return "Active"; }

// FUNCTION: LEGOBATMAN 0x00615680
void Door_Activate(GIZMO *gizmo, i32 value) {
  if (gizmo == NULL || gizmo->object == NULL)
    return;
  DOOR_s *door = (DOOR_s *)gizmo->object;
  door->active = value == 0;
}

// FUNCTION: LEGOBATMAN 0x006156a0
ADDGIZMOTYPE *Door_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00acb088
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = "Door";
  addtype.prefix = "";
  addtype.progress_size = 0;
  addtype.fns.get_max_gizmos_fn = Door_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = Door_AddGizmos;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = NULL;
  addtype.fns.draw_fn = NULL;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = Door_GetGizmoName;
  addtype.fns.get_output_fn = Door_GetOutput;
  addtype.fns.get_output_name_fn = Door_GetOutputName;
  addtype.fns.get_num_outputs_fn = Door_GetNumOutputs;
  addtype.fns.activate_fn = Door_Activate;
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
  door_gizmotype_id = type_id;
  return &addtype;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_doors_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  NuVec4Set(v, a, a, a, a);
  v[3] = NuFdiv(a, v[4]);
  v[1] = NuCosApprox(i);
}

#define MINICAM_COMMAND_SPLINE 17

#define MINICAM_COMMAND_ROLL_RATE 15

#define MINICAM_COMMAND_YAW_RATE 14

#define MINICAM_COMMAND_PITCH_RATE 13

#define MINICAM_COMMAND_POSITION 16

#define MINICAM_COMMAND_ROLL 12

#define MINICAM_COMMAND_YAW 11

#define MINICAM_COMMAND_PITCH 10

#define MINICAM_COMMAND_DISTANCE 9

#define MINICAM_COMMAND_FOCUS 8

#define MINICAM_COMMAND_HOLD 5

#define MINICAM_COMMAND_BLEND 4

#define MINICAM_COMMAND_END_TIME 3

#define MINICAM_COMMAND_START 1 /* blend in */

#define MINICAM_COMMAND_EASING 7

#define MINICAM_COMMAND_MODE 6

// TCS layout, from saga-pc nu2api/nu3d/nuspline.h
typedef struct nugspline_s { // size 0xc
  i16 length;                // 0x0
  i16 pt_size;               // 0x2
  char *name;                // 0x4
  NUVEC *pts;                // 0x8
} NUGSPLINE;

// TCS layout, from saga-pc legoapi/cutscenes/minicamcut.h
typedef struct MINICAM_COMMAND { // size 0x1c
  i32 type;                      // 0x00
  f32 duration;                  // 0x04
  i32 argument;                  // 0x08
  NUVEC position;                // 0x0c
  NUVEC *target;                 // 0x18
} MINICAM_COMMAND;

// TCS layout, from saga-pc legoapi/cutscenes/minicamcut.h
typedef union MINICAM { // size 0x540

  struct {                           // size 0x540
    MINICAM_COMMAND commands[32];    // 0x000
    u8 command_count;                // 0x380
    u8 current_command;              // 0x381
    u8 mode;                         // 0x382
    u8 easing;                       // 0x383
    u8 borders;                      // 0x384
    u8 unknown_385_b[0x4cc - 0x385]; // 0x385, LB1 subtitles at 0x388
    f32 distance;                    // 0x4cc
    u16 pitch;                       // 0x4d0
    u16 yaw;                         // 0x4d2
    u16 roll;                        // 0x4d4
    u8 unknown_4d6[0x2];             // 0x4d6
    f32 target_distance;             // 0x4d8
    u16 target_pitch;                // 0x4dc
    u16 target_yaw;                  // 0x4de
    u16 target_roll;                 // 0x4e0
    u8 unknown_4e2[0x2];             // 0x4e2
    NUVEC focus_velocity;            // 0x4e4
    NUVEC position_velocity;         // 0x4f0
    f32 start_distance;              // 0x4fc
    u16 start_pitch;                 // 0x500
    u16 start_yaw;                   // 0x502
    u16 start_roll;                  // 0x504
    u8 unknown_506[0x508 - 0x506];   // 0x506
    NUVEC *focus;                    // 0x508
    NUVEC focus_offset;              // 0x50c
    NUVEC target;                    // 0x518
    NUVEC position;                  // 0x524
    NUGSPLINE *position_spline;      // 0x530
    f32 delta_time;                  // 0x534
    f32 duration;                    // 0x538
    f32 elapsed_time;                // 0x53c
  };

  MINICAM_COMMAND duplicate_search[33];
} MINICAM;

// GLOBAL: LEGOBATMAN 0x00acb130
extern MINICAM MiniCam;

// from saga-pc legoapi/minicamcut.cpp
// FUNCTION: LEGOBATMAN 0x00616470
void Minicam_AddCommand(i32 type, f32 duration, i32 argument, void *target,
                        NUVEC position) {
  if (type == MINICAM_COMMAND_MODE || type == MINICAM_COMMAND_EASING) {
    i32 i;
    for (i = MiniCam.command_count; i >= 0; --i) {
      if (MiniCam.duplicate_search[i].type == type) {
        if (MiniCam.duplicate_search[i].argument == argument) {
          return;
        }
        i = -1;
      }
    }
  }
  if (MiniCam.command_count == 32) {
    return;
  }
  switch (type) {
  case MINICAM_COMMAND_START:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_START;
    MiniCam.commands[MiniCam.command_count].duration = duration;
    MiniCam.commands[MiniCam.command_count].argument = 0;
    MiniCam.commands[MiniCam.command_count].position = v000;
    MiniCam.commands[MiniCam.command_count].target = NULL;
    break;
  case MINICAM_COMMAND_END_TIME:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_END_TIME;
    MiniCam.commands[MiniCam.command_count].duration = duration;
    MiniCam.commands[MiniCam.command_count].argument = 0;
    MiniCam.commands[MiniCam.command_count].position = v000;
    MiniCam.commands[MiniCam.command_count].target = NULL;
    break;
  case MINICAM_COMMAND_BLEND:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_BLEND;
    MiniCam.commands[MiniCam.command_count].duration = duration;
    MiniCam.commands[MiniCam.command_count].argument = 0;
    MiniCam.commands[MiniCam.command_count].position = v000;
    MiniCam.commands[MiniCam.command_count].target = NULL;
    break;
  case MINICAM_COMMAND_HOLD:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_HOLD;
    MiniCam.commands[MiniCam.command_count].duration = duration;
    MiniCam.commands[MiniCam.command_count].argument = 0;
    MiniCam.commands[MiniCam.command_count].position = v000;
    MiniCam.commands[MiniCam.command_count].target = NULL;
    break;
  case MINICAM_COMMAND_MODE:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_MODE;
    MiniCam.commands[MiniCam.command_count].duration = 0.0f;
    MiniCam.commands[MiniCam.command_count].argument = argument;
    MiniCam.commands[MiniCam.command_count].position = v000;
    MiniCam.commands[MiniCam.command_count].target = NULL;
    break;
  case MINICAM_COMMAND_EASING:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_EASING;
    MiniCam.commands[MiniCam.command_count].duration = 0.0f;
    MiniCam.commands[MiniCam.command_count].argument = argument;
    MiniCam.commands[MiniCam.command_count].position = v000;
    MiniCam.commands[MiniCam.command_count].target = NULL;
    break;
  case MINICAM_COMMAND_FOCUS:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_FOCUS;
    MiniCam.commands[MiniCam.command_count].duration = 0.0f;
    MiniCam.commands[MiniCam.command_count].argument = 0;
    MiniCam.commands[MiniCam.command_count].position = v000;
    MiniCam.commands[MiniCam.command_count].target = (NUVEC *)target;
    break;
  case MINICAM_COMMAND_DISTANCE:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_DISTANCE;
    MiniCam.commands[MiniCam.command_count].duration = duration;
    MiniCam.commands[MiniCam.command_count].argument = 0;
    MiniCam.commands[MiniCam.command_count].position = v000;
    MiniCam.commands[MiniCam.command_count].target = NULL;
    break;
  case MINICAM_COMMAND_PITCH:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_PITCH;
    MiniCam.commands[MiniCam.command_count].duration = 0.0f;
    MiniCam.commands[MiniCam.command_count].argument = argument;
    MiniCam.commands[MiniCam.command_count].position = v000;
    MiniCam.commands[MiniCam.command_count].target = NULL;
    break;
  case MINICAM_COMMAND_YAW:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_YAW;
    MiniCam.commands[MiniCam.command_count].duration = 0.0f;
    MiniCam.commands[MiniCam.command_count].argument = argument;
    MiniCam.commands[MiniCam.command_count].position = v000;
    MiniCam.commands[MiniCam.command_count].target = NULL;
    break;
  case MINICAM_COMMAND_ROLL:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_ROLL;
    MiniCam.commands[MiniCam.command_count].duration = 0.0f;
    MiniCam.commands[MiniCam.command_count].argument = argument;
    MiniCam.commands[MiniCam.command_count].position = v000;
    MiniCam.commands[MiniCam.command_count].target = NULL;
    break;
  case MINICAM_COMMAND_POSITION:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_POSITION;
    MiniCam.commands[MiniCam.command_count].duration = 0.0f;
    MiniCam.commands[MiniCam.command_count].argument = 0;
    MiniCam.commands[MiniCam.command_count].position = position;
    MiniCam.commands[MiniCam.command_count].target = NULL;
    break;
  case MINICAM_COMMAND_PITCH_RATE:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_PITCH_RATE;
    MiniCam.commands[MiniCam.command_count].duration = 0.0f;
    MiniCam.commands[MiniCam.command_count].argument = argument;
    MiniCam.commands[MiniCam.command_count].position = v000;
    MiniCam.commands[MiniCam.command_count].target = NULL;
    break;
  case MINICAM_COMMAND_YAW_RATE:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_YAW_RATE;
    MiniCam.commands[MiniCam.command_count].duration = 0.0f;
    MiniCam.commands[MiniCam.command_count].argument = argument;
    MiniCam.commands[MiniCam.command_count].position = v000;
    MiniCam.commands[MiniCam.command_count].target = NULL;
    break;
  case MINICAM_COMMAND_ROLL_RATE:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_ROLL_RATE;
    MiniCam.commands[MiniCam.command_count].duration = 0.0f;
    MiniCam.commands[MiniCam.command_count].argument = argument;
    MiniCam.commands[MiniCam.command_count].position = v000;
    MiniCam.commands[MiniCam.command_count].target = NULL;
    break;
  case MINICAM_COMMAND_SPLINE:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_SPLINE;
    MiniCam.commands[MiniCam.command_count].duration = 0.0f;
    MiniCam.commands[MiniCam.command_count].argument = 0;
    MiniCam.commands[MiniCam.command_count].position = v000;
    MiniCam.commands[MiniCam.command_count].target = (NUVEC *)target;
    break;
  }
  ++MiniCam.command_count;
}

#define MINICAM_MODE_SPLINE 2

#define MINICAM_MODE_STATIC 1

#define MINICAM_MODE_FOLLOW 0

void FindAnglesXY(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);

f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha);
// GLOBAL: LEGOBATMAN 0x00a957f8
extern char **TTab;

// Draws the active minicam subtitles (saga-pc CutScene_DrawSubtitles shape).
// FUNCTION: LEGOBATMAN 0x00616870
void FUN_00616870(void) {
  for (i32 i = 0; i < Minicam.subtitle_count; ++i) {
    MINICAM_SUBTITLE_s *sub = &Minicam.subtitles[i];
    if (sub->id != -1 && Minicam.time >= sub->start &&
        Minicam.time <= sub->end) {
      f32 alpha = 1.0f;
      if (sub->f10[5] > 0.0f) {
        f32 fade = sub->start + sub->f10[5];
        if (Minicam.time < fade) {
          alpha = (Minicam.time - sub->start) / (fade - sub->start);
        } else {
          fade = sub->end - sub->f10[5];
          if (Minicam.time > fade) {
            alpha = 1.0f - (Minicam.time - fade) / (sub->end - fade);
          }
        }
      }
      SmartTextEx(TTab[sub->id], sub->f10[0], sub->f10[1], 1.0f, sub->f10[2],
                  sub->f10[3], 1.0f, sub->b6, sub->b2, sub->b3, sub->b4,
                  sub->f10[4], 1, 0, 0, (i32)((f32)sub->b5 * alpha));
    }
  }
}

// from saga-pc legoapi/minicamcut.cpp
// FUNCTION: LEGOBATMAN 0x006169d0
void MiniCam_ChangeMode(i32 mode) {
  if (mode == MINICAM_MODE_FOLLOW) {
    NUVEC delta;
    MiniCam.distance = NuVecDist(&MiniCam.target, &MiniCam.position, &delta);
    FindAnglesXY(&delta, &MiniCam.pitch, &MiniCam.yaw);
    MiniCam.yaw += 0x8000;
    MiniCam.pitch = -MiniCam.pitch;
    MiniCam.mode = MINICAM_MODE_FOLLOW;
  } else if (mode == MINICAM_MODE_STATIC) {
    MiniCam.mode = MINICAM_MODE_STATIC;
  } else if (mode == MINICAM_MODE_SPLINE) {
    MiniCam.mode = MINICAM_MODE_SPLINE;
  }
}

float SeekLinearF(float current, float target, float step);
i32 RotDiff(u16 current, u16 target);
u16 SeekRot(u16 current, u16 target, f32 rate);
void PointAlongSpline(nugspline_s *spline, f32 along, NUVEC *position,
                      u16 *angle, u16 *pitch, i32 looping);
extern f32 g_unk00a95fe0;

// from saga-pc legoapi/minicamcut.cpp
// FUNCTION: LEGOBATMAN 0x00616a50
void Minicam_AddDeltas(float duration) {
  f32 fraction = NuFdiv(MiniCam.delta_time, duration);
  if (fraction < 0.0f) {
    fraction = 0.0f;
  } else if (fraction > 1.0f) {
    fraction = 1.0f;
  }
  switch (MiniCam.easing) {
  case 1:
    fraction = NuCosApprox((i32)(fraction * 16384.0f + 32768.0f)) + 1.0f;
    break;
  case 2:
    fraction =
        1.0f -
        (NuSinApprox(0x4000 - (i32)(fraction * -32768.0f)) + 1.0f) * 0.5f;
    break;
  case 3:
    fraction = NuCosApprox((i32)(fraction * 16384.0f + 49152.0f));
    break;
  case 4:
    if (fraction < 0.5f) {
      fraction = fraction + fraction;
      fraction = NuSinApprox((i32)(fraction * 16384.0f)) * 0.5f;
    } else if (fraction > 0.5f) {
      fraction = (fraction - 0.5f) * 2.0f;
      fraction =
          (1.0f - NuSinApprox((i32)(fraction * 16384.0f + 16384.0f))) * 0.5f +
          0.5f;
    } else {
      fraction = 0.5f;
    }
    break;
  }
  if (MiniCam.mode == MINICAM_MODE_FOLLOW) {
    i32 pitch_delta = RotDiff(MiniCam.start_pitch, MiniCam.target_pitch);
    i32 yaw_delta = RotDiff(MiniCam.start_yaw, MiniCam.target_yaw);
    i32 roll_delta = RotDiff(MiniCam.start_roll, MiniCam.target_roll);
    MiniCam.pitch = SeekRot(
        MiniCam.pitch, (u16)(i32)(MiniCam.start_pitch + pitch_delta * fraction),
        10.0f);
    MiniCam.yaw =
        SeekRot(MiniCam.yaw,
                (u16)(i32)(MiniCam.start_yaw + yaw_delta * fraction), 10.0f);
    MiniCam.roll =
        SeekRot(MiniCam.roll,
                (u16)(i32)(MiniCam.start_roll + roll_delta * fraction), 10.0f);
    MiniCam.distance =
        (MiniCam.target_distance - MiniCam.start_distance) * fraction +
        MiniCam.start_distance;
  } else if (MiniCam.mode == MINICAM_MODE_STATIC) {
    MiniCam.position.x += MiniCam.position_velocity.x * g_unk00a95fe0;
    MiniCam.position.y += MiniCam.position_velocity.y * g_unk00a95fe0;
    MiniCam.position.z += MiniCam.position_velocity.z * g_unk00a95fe0;
  } else if (MiniCam.mode == MINICAM_MODE_SPLINE) {
    PointAlongSpline(MiniCam.position_spline, fraction, &MiniCam.position, NULL,
                     NULL, 0);
  }
  MiniCam.focus_offset.x -= MiniCam.focus_velocity.x * g_unk00a95fe0;
  MiniCam.focus_offset.y -= MiniCam.focus_velocity.y * g_unk00a95fe0;
  MiniCam.focus_offset.z -= MiniCam.focus_velocity.z * g_unk00a95fe0;
  if (MiniCam.focus != NULL) {
    NUVEC target;
    NuVecAdd(&target, MiniCam.focus, &MiniCam.focus_offset);
    MiniCam.target.x = SeekLinearF(MiniCam.target.x, target.x, 10.0f);
    MiniCam.target.y = SeekLinearF(MiniCam.target.y, target.y, 10.0f);
    MiniCam.target.z = SeekLinearF(MiniCam.target.z, target.z, 10.0f);
  }
}

// from saga-pc legoapi/minicamcut.cpp
// FUNCTION: LEGOBATMAN 0x00616ed0
void Minicam_ClearDeltas(void) {
  MiniCam.start_distance = MiniCam.target_distance = MiniCam.distance;
  MiniCam.start_pitch = MiniCam.target_pitch = MiniCam.pitch;
  MiniCam.start_yaw = MiniCam.target_yaw = MiniCam.yaw;
  MiniCam.start_roll = MiniCam.target_roll = MiniCam.roll;
  MiniCam.focus_offset = MiniCam.focus_velocity = v000;
}

#include <string.h>

// from saga-pc legoapi/minicamcut.cpp
// FUNCTION: LEGOBATMAN 0x00616f50
void Minicam_ResetForNextCommand(void) {
  i32 i;
  Minicam_ClearDeltas();
  for (i = 0; MiniCam.current_command + i + 1 < MiniCam.command_count; i++) {
    MiniCam.commands[i] = MiniCam.commands[MiniCam.current_command + i + 1];
  }
  MiniCam.command_count = (u8)i;
  memset(&MiniCam.commands[MiniCam.command_count], 0,
         (32 - MiniCam.command_count) * sizeof(MINICAM_COMMAND));
  MiniCam.current_command = 0;
  MiniCam.delta_time = 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00617010
void FUN_00617010(void) { memset(&MiniCam, 0, sizeof(MiniCam)); }

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

extern i16 ObstacleCamRotZ;

void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);

// from saga-pc legoapi/minicamcut.cpp
// FUNCTION: LEGOBATMAN 0x00617030
void Minicam_CalcCamPos(void) {
  if (MiniCam.mode == MINICAM_MODE_FOLLOW) {
    MiniCam.position.y = MiniCam.position.x = 0.0f;
    MiniCam.position.z = MiniCam.distance;
    NuVecRotateX(&MiniCam.position, &MiniCam.position, MiniCam.pitch);
    NuVecRotateY(&MiniCam.position, &MiniCam.position, MiniCam.yaw);
    ObstacleCamRotZ = MiniCam.roll;
    NuVecAdd(&MiniCam.position, &MiniCam.position, &MiniCam.target);
  }
}

struct ObsCamGameCamView {
  char pad0[0xe8];
  NUVEC fe8;
  char padf4[0x11c - 0xf4];
  NUVEC f11c;
  char pad128[0x1bc - 0x128];
  f32 f1bc;
  f32 f1c0;
  char pad1c4[0x1f8 - 0x1c4];
  u16 f1f8;
  char pad1fa[0x1fc - 0x1fa];
  u16 f1fc;
  char pad1fe[0x214 - 0x1fe];
  u8 b214;
};
extern ObsCamGameCamView *GameCam;
extern i32 VehicleArea;
extern f32 g_unk00acb688;
extern f32 ObstacleCamEnd;
extern f32 g_unk00acb108;
extern f32 ObstacleCamBlendOutTime;
// GLOBAL: LEGOBATMAN 0x00acb690
extern f32 ObstacleCamTime;
extern i32 g_unk00acb114;
extern u16 g_unk00acb10c;
extern u8 g_unk00acb10e;
extern i32 g_unk00acb694;
extern i32 g_unk00acb698;
extern i32 g_unk00acb68c;
void Hint_CancelCurrent(void);

// FUNCTION: LEGOBATMAN 0x006170b0
void FUN_006170b0(i32 a0, f32 a1, f32 a2, f32 a3, f32 a4, i32 a5, i32 a6) {
  if (a0 != 0) {
    g_unk00acb688 = a1;
    ObstacleCamEnd = a2;
    i32 v = VehicleArea != 0 ? 0 : a6;
    ObstacleCamTime = 0.0f;
    g_unk00acb114 = a0;
    g_unk00acb108 = a3;
    g_unk00acb10c = 0;
    ObstacleCamBlendOutTime = a4;
    g_unk00acb694 = 0;
    g_unk00acb698 = 0;
    g_unk00acb110 = a5;
    g_unk00acb68c = v;
    if (a5 != 0 && a1 == 0.0f && a3 <= 0.0f) {
      g_unk00a97d4c = 1.0f;
    }
    if (a1 <= 0.0f && a3 <= 0.0f) {
      GameCam->b214 = 0xff;
      GameCam->f1bc = GameCam->f1c0;
    }
    Hint_CancelCurrent();
    g_unk00acb10e = 0;
  }
}

struct DoorCamState {
  i16 w0;
  i16 w2;
  i32 pad4;
  nuvec_s *pts;
  i32 v;
};
extern DoorCamState g_unk00acb120;
extern nuvec_s g_unk00acb670[2];
extern nuvec_s *g_unk00acb694p;
extern nuvec_s *g_unk00acb698p;

// FUNCTION: LEGOBATMAN 0x006171a0
void Door_SetCamState(nuvec_s *camera, nuvec_s *target, i32 target_guid,
                      f32 start, f32 end, f32 blend_in, f32 blend_out,
                      i32 follow_target, i32 follow_camera, i32 borders) {
  g_unk00acb120.w0 = 2;
  g_unk00acb120.w2 = 0xc;
  g_unk00acb120.pts = g_unk00acb670;
  g_unk00acb120.v = target_guid;
  memset(&MiniCam, 0, sizeof(MiniCam));
  if (camera != NULL) {
    g_unk00acb670[0] = *camera;
  }
  if (target != NULL) {
    g_unk00acb670[1] = *target;
  }
  FUN_006170b0((i32)&g_unk00acb120, start, end, blend_in, blend_out, borders,
               0);
  if (target != NULL && follow_target != 0) {
    g_unk00acb694p = target;
  }
  if (camera != NULL && follow_camera != 0) {
    g_unk00acb698p = camera;
  }
}

extern i32 MiniCutCam;

// TCS Minicam_Update.
// STUB: LEGOBATMAN 0x00617280
void Minicam_Update(void) {
  f32 distance = MiniCam.distance;
  i32 pitch = MiniCam.pitch;
  i32 yaw = MiniCam.yaw;
  i32 roll = MiniCam.roll;
  NUVEC position = MiniCam.position;
  i32 pitch_rate = 0;
  i32 yaw_rate = 0;
  i32 roll_rate = 0;
  f32 command_duration = 0.0f;
  NUVEC *focus = MiniCam.focus;
  i32 type;
  i32 done = 0;

  for (; MiniCam.current_command < MiniCam.command_count;
       ++MiniCam.current_command) {
    switch (MiniCam.commands[MiniCam.current_command].type) {
    case 0:
      return;
    case 1:
    case 3:
    case 4:
      command_duration = MiniCam.commands[MiniCam.current_command].duration;
      done = 1;
      break;
    case 2:
      done = 1;
      break;
    case 5:
      command_duration = MiniCam.commands[MiniCam.current_command].duration;
      Minicam_ClearDeltas();
      done = 1;
      break;
    case 6: {
      i32 target_pitch;
      i32 old_yaw;
      i32 old_roll;
      f32 old_distance;
      MiniCam_ChangeMode(MiniCam.commands[MiniCam.current_command].argument);
      MiniCam.target_pitch = pitch_rate == 0 ? pitch : (i32)(pitch_rate * 0.0);
      MiniCam.start_pitch = MiniCam.pitch;
      old_yaw = MiniCam.target_yaw;
      old_roll = MiniCam.target_roll;
      old_distance = MiniCam.target_distance;
      target_pitch = MiniCam.target_pitch;
      Minicam_ClearDeltas();
      if (target_pitch == pitch) {
        pitch = MiniCam.target_pitch;
      }
      if (old_yaw == yaw) {
        yaw = MiniCam.target_yaw;
      }
      if (old_roll == roll) {
        roll = MiniCam.target_roll;
      }
      if (old_distance == distance) {
        distance = MiniCam.target_distance;
      }
      break;
    }
    case 7:
      MiniCam.easing = MiniCam.commands[MiniCam.current_command].argument;
      break;
    case 8:
      focus = MiniCam.commands[MiniCam.current_command].target;
      break;
    case 9:
      distance = MiniCam.commands[MiniCam.current_command].duration;
      break;
    case 10:
      pitch = MiniCam.commands[MiniCam.current_command].argument;
      break;
    case 11:
      yaw = MiniCam.commands[MiniCam.current_command].argument;
      break;
    case 12:
      roll = MiniCam.commands[MiniCam.current_command].argument;
      break;
    case 13:
      pitch_rate = MiniCam.commands[MiniCam.current_command].argument;
      break;
    case 14:
      yaw_rate = MiniCam.commands[MiniCam.current_command].argument;
      break;
    case 15:
      roll_rate = MiniCam.commands[MiniCam.current_command].argument;
      break;
    case 16:
      position = MiniCam.commands[MiniCam.current_command].position;
      break;
    case 17:
      MiniCam.position_spline =
          (NUGSPLINE *)MiniCam.commands[MiniCam.current_command].target;
      break;
    default:
      ++MiniCam.current_command;
      return;
    }
    if (done) {
      break;
    }
  }

  MiniCam.elapsed_time += g_unk00a95fe0;
  if (MiniCam.duration != 0.0f && MiniCam.elapsed_time > MiniCam.duration) {
    Minicam_AddDeltas(command_duration);
    Minicam_CalcCamPos();
    ObstacleCamEnd = 0.0f;
    if (ObstacleCamBlendOutTime == 0.0f) {
      GameCam->b214 = 0xff;
      Minicam_ResetForNextCommand();
    }
    if (MiniCutCam == 0) {
      Minicam_ResetForNextCommand();
    }
    return;
  }
  if (MiniCam.current_command >= MiniCam.command_count) {
    Minicam_AddDeltas(1000000000.0f);
    Minicam_CalcCamPos();
    return;
  }
  type = MiniCam.commands[MiniCam.current_command].type;
  if (type == 1) {
    if (MiniCam.delta_time < command_duration) {
      MiniCam.delta_time += g_unk00a95fe0;
    } else {
      NUVEC delta;
      MiniCam.distance = NuVecDist(&GameCam->fe8, MiniCam.focus, &delta);
      MiniCam.start_distance = MiniCam.distance;
      MiniCam.pitch = GameCam->f1f8 + 0x8000;
      MiniCam.start_pitch = MiniCam.pitch;
      MiniCam.yaw = GameCam->f1fc;
      MiniCam.start_yaw = MiniCam.yaw;
      MiniCam.position = GameCam->f11c;
      Minicam_ResetForNextCommand();
    }
    return;
  }
  if (type == 3) {
    if (MiniCam.delta_time < command_duration) {
      MiniCam.delta_time += g_unk00a95fe0;
      Minicam_AddDeltas(command_duration);
      Minicam_CalcCamPos();
      return;
    }
    g_unk00acb10e = 0;
    Minicam_CalcCamPos();
    ObstacleCamEnd = ObstacleCamTime;
    if (ObstacleCamBlendOutTime == 0.0f) {
      GameCam->b214 = 0xff;
      Minicam_ResetForNextCommand();
    }
    Minicam_ResetForNextCommand();
    return;
  }
  if (type == 4 && MiniCam.delta_time == 0.0f) {
    if (command_duration == 0.0f) {
      MiniCam.focus = focus;
      MiniCam.distance = distance;
      MiniCam.focus_offset = v000;
      MiniCam.position = position;
      MiniCam.pitch = pitch;
      MiniCam.yaw = yaw;
      MiniCam.roll = roll;
      Minicam_ClearDeltas();
      GameCam->b214 = 0xff;
    } else {
      if (pitch_rate == 0) {
        MiniCam.target_pitch = pitch;
      } else {
        MiniCam.target_pitch = (i32)(pitch_rate * command_duration);
      }
      MiniCam.start_pitch = MiniCam.pitch;
      if (yaw_rate == 0) {
        MiniCam.target_yaw = yaw;
      } else {
        MiniCam.target_yaw = (i32)(yaw_rate * command_duration);
      }
      MiniCam.start_yaw = MiniCam.yaw;
      if (roll_rate == 0) {
        MiniCam.target_roll = roll;
      } else {
        MiniCam.target_roll = (i32)(roll_rate * command_duration);
      }
      MiniCam.target_distance = distance;
      MiniCam.start_roll = MiniCam.roll;
      MiniCam.start_distance = MiniCam.distance;
      if (focus != MiniCam.focus) {
        NuVecSub(&MiniCam.focus_offset, MiniCam.focus, focus);
        NuVecScale(&MiniCam.focus_velocity, &MiniCam.focus_offset,
                   1.0f / command_duration);
        MiniCam.focus = focus;
      }
      NuVecSub(&MiniCam.position_velocity, &position, &MiniCam.position);
      NuVecScale(&MiniCam.position_velocity, &MiniCam.position_velocity,
                 1.0f / command_duration);
    }
  }
  MiniCam.delta_time += g_unk00a95fe0;
  if (MiniCam.delta_time >= command_duration) {
    Minicam_AddDeltas(command_duration);
    Minicam_ResetForNextCommand();
  } else {
    Minicam_AddDeltas(command_duration);
  }
  Minicam_CalcCamPos();
}

// TCS GameCameraMakeMiniCut3.
// FUNCTION: LEGOBATMAN 0x00617a60
void GameCameraMakeMiniCut3(i32 flags, f32 distance, i32 pitch, i32 yaw,
                            i32 roll, nuvec_s *focus, i32 target_guid,
                            nuvec_s *position, f32 start_time,
                            f32 blend_in_time, f32 end_time, f32 blend_out_time,
                            f32 blend_time, f32 hold_time, f32 max_time,
                            i32 borders, i32 spline, i8 mode, i8 easing) {
  f32 remaining;
  GameCam->f1bc = GameCam->f1c0;
  MiniCam.borders = borders;
  if (flags & 0x200) {
    if ((flags & 0x80) && focus != NULL) {
      Door_SetCamState(&MiniCam.position, &MiniCam.target, target_guid,
                       start_time, 1000000000.0f, blend_in_time, 0.0f, 1, 1,
                       MiniCam.borders);
      MiniCam.focus = focus;
      MiniCam.focus_offset = v000;
      MiniCam.target = *focus;
      MiniCam.position = *position;
    } else {
      Door_SetCamState(&MiniCam.position, NULL, target_guid, start_time,
                       1000000000.0f, blend_in_time, 0.0f, 1, 1,
                       MiniCam.borders);
      MiniCam.focus = &MiniCam.target;
      MiniCam.focus_offset = v000;
      MiniCam.target = v000;
      MiniCam.position = *position;
    }
    MiniCam.duration = max_time;
    Minicam_AddCommand(MINICAM_COMMAND_START, blend_in_time, 0, NULL, v000);
  }
  if ((flags & 0x1c00) == 0) {
    blend_time = 0.0f;
    flags |= 0x800;
  }
  if (flags & 0x80) {
    Minicam_AddCommand(MINICAM_COMMAND_FOCUS, 0.0f, 0, focus, v000);
  }
  if (flags & 0x100) {
    Minicam_AddCommand(MINICAM_COMMAND_POSITION, 0.0f, 0, NULL, *position);
  } else if (flags & 0x2000) {
    Minicam_AddCommand(17, 0.0f, 0, (void *)spline, v000);
  } else if (flags & 1) {
    Minicam_AddCommand(MINICAM_COMMAND_DISTANCE, distance, 0, NULL, v000);
  }
  if (flags & 0x10) {
    Minicam_AddCommand(MINICAM_COMMAND_PITCH_RATE, 0.0f, pitch, NULL, v000);
  } else if (flags & 2) {
    Minicam_AddCommand(MINICAM_COMMAND_PITCH, 0.0f, pitch, NULL, v000);
  }
  if (flags & 0x20) {
    Minicam_AddCommand(14, 0.0f, yaw, NULL, v000);
  } else if (flags & 4) {
    Minicam_AddCommand(MINICAM_COMMAND_YAW, 0.0f, yaw, NULL, v000);
  }
  if (flags & 0x40) {
    Minicam_AddCommand(15, 0.0f, roll, NULL, v000);
  }
  if (flags & 8) {
    Minicam_AddCommand(MINICAM_COMMAND_ROLL, 0.0f, roll, NULL, v000);
  }
  if (mode != -1) {
    Minicam_AddCommand(MINICAM_COMMAND_MODE, 0.0f, mode, NULL, v000);
  }
  if (easing != -1) {
    Minicam_AddCommand(MINICAM_COMMAND_EASING, 0.0f, easing, NULL, v000);
  }
  if ((flags & 1) && (flags & 4) && blend_in_time > 0.0f &&
      blend_time == 0.0f) {
    blend_time = 0.01f;
  }
  if ((flags & 0x800) && (flags & 0x1000)) {
    if (hold_time > blend_time) {
      Minicam_AddCommand(MINICAM_COMMAND_BLEND, blend_time, 0, NULL, v000);
      Minicam_AddCommand(MINICAM_COMMAND_HOLD, hold_time - blend_time, 0, NULL,
                         v000);
    } else {
      Minicam_AddCommand(MINICAM_COMMAND_BLEND, blend_time, 0, NULL, v000);
    }
  } else if (flags & 0x800) {
    Minicam_AddCommand(MINICAM_COMMAND_BLEND, blend_time, 0, NULL, v000);
  } else if (flags & 0x1000) {
    Minicam_AddCommand(MINICAM_COMMAND_HOLD, hold_time, 0, NULL, v000);
  }
  if (flags & 0x400) {
    remaining = end_time;
    if ((flags & 0x800) && (flags & 0x1000)) {
      if (hold_time > blend_time) {
        remaining = end_time - hold_time;
      } else {
        remaining = end_time - blend_time;
      }
    } else if (flags & 0x800) {
      remaining = end_time - blend_time;
    } else if (flags & 0x1000) {
      remaining = end_time - hold_time;
    }
    if (remaining < 0.0f) {
      remaining = 0.0f;
    }
    Minicam_AddCommand(MINICAM_COMMAND_END_TIME, remaining, 0, NULL, v000);
    ObstacleCamBlendOutTime = blend_out_time;
  }
}

// FUNCTION: LEGOBATMAN 0x00618060
void Unk_00618060(void) {}
