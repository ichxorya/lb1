// batman/unk_004395a0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/area_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nurand.h"

// TCS layout, from saga-pc legoapi/props/system/socksys.h
typedef struct sockrot_s { // size 0x4
  u16 x;                   // 0x0
  u16 y;                   // 0x2
} SOCKROT;

// TCS layout, from saga-pc legoapi/props/system/socksys.h
typedef struct sockposition_s { // size 0x38
  u8 unknown_00;                // 0x00
  i8 sock_index;                // 0x01
  i16 segment;                  // 0x02
  f32 ratio;                    // 0x04
  NUVEC midpoint;               // 0x08
  NUVEC camera_position;        // 0x14
  SOCKROT camera_rotation;      // 0x20

  union { // size 0x4
    SOCKROT midpoint_rotation;

    struct {              // size 0x4
      u16 midpoint_pitch; // 0x24
      u16 heading;        // 0x26
    };
  }; // 0x24

  i16 next_segment;        // 0x28
  i8 candidate_count;      // 0x2a
  u8 flags;                // 0x2b
  f32 distance;            // 0x2c
  f32 normalized_distance; // 0x30
  u32 candidate_mask;      // 0x34
} SOCKPOSITION;

// TCS layout, from saga-pc legoapi/legoapi_types.h
typedef struct gamecamera_s { // size 0x230

  union { // size 0x38
    SOCKPOSITION sock_position;

    struct {         // size 0x2
      u8 unknown_00; // 0x000
      u8 sock;       // 0x001
    };
  }; // 0x000

  NUMTX mtx;                        // 0x038
  NUMTX target_mtx;                 // 0x078
  NUMTX render_mtx;                 // 0x0b8
  NUVEC shaken_right;               // 0x0f8
  NUVEC shaken_up;                  // 0x104
  NUVEC dir;                        // 0x110
  NUVEC position;                   // 0x11c
  NUVEC target;                     // 0x128
  NUVEC blend_start_position;       // 0x134
  NUVEC desired_position;           // 0x140
  NUVEC blend_end_position;         // 0x14c
  NUVEC blend_destination_position; // 0x158
  NUVEC blend_start_target;         // 0x164
  u8 unknown_170[0xc];              // 0x170
  NUVEC blend_end_target;           // 0x17c
  NUVEC blend_destination_target;   // 0x188
  NUVEC shake_offset;               // 0x194
  NUVEC shake_direction;            // 0x1a0
  NUVEC shake_target;               // 0x1ac
  i32 seek_override;                // 0x1b8
  f32 blend_time;                   // 0x1bc
  f32 blend_duration;               // 0x1c0
  f32 blend_curve;                  // 0x1c4
  f32 judder_time;                  // 0x1c8
  f32 judder_duration;              // 0x1cc
  f32 shake_amplitude;              // 0x1d0
  f32 shake_intensity;              // 0x1d4
  f32 shake_decay;                  // 0x1d8
  f32 shake_freq;                   // 0x1dc
  f32 position_seek;                // 0x1e0
  f32 angle_seek;                   // 0x1e4
  f32 pullback_target;              // 0x1e8
  f32 pullback;                     // 0x1ec
  f32 lateral_target;               // 0x1f0
  f32 lateral;                      // 0x1f4
  i32 pitch;                        // 0x1f8

  union { // size 0x4
    i32 yaw;
    i32 input_yaw;
  }; // 0x1fc

  i32 roll;                  // 0x200
  f32 look_pitch_target;     // 0x204
  f32 look_yaw_target;       // 0x208
  f32 look_pitch;            // 0x20c
  f32 look_yaw;              // 0x210
  f32 adjusted_pitch_offset; // 0x214
  f32 adjusted_yaw_offset;   // 0x218
  u16 blend_start_pitch;     // 0x21c
  u16 desired_pitch;         // 0x21e
  u16 blend_start_yaw;       // 0x220
  u16 desired_yaw;           // 0x222
  u16 blend_start_roll;      // 0x224
  u16 desired_roll;          // 0x226
  u8 judder_reverse;         // 0x228
  u8 judder_axis;            // 0x229
  u8 reset_blend;            // 0x22a
  u8 blend_mode;             // 0x22b
  i8 mode;                   // 0x22c
  i8 previous_mode;          // 0x22d
  u8 previous_camera_mode;   // 0x22e
} GAMECAMERA;

void NuLightSpeedBlurOldCameraPos(struct numtx_s *camera);

extern GAMECAMERA *GameCam;

#include <stddef.h>

// TCS layout, from saga-pc legogame/game.h
struct EPISODESAVE_s {         // size 0xc
  f32 superstory_time_limit;   // 0x0
  i32 superstory_score_target; // 0x4

  union { // size 0x4
    u32 flags;

    struct {                  // size 0x4
      u8 superstory_complete; // 0x8
      u8 reserved_0x9[3];     // 0x9
    };
  }; // 0x8
};

void ReCalculateCompletionPoints(void);

extern struct EPISODESAVE_s *EpisodeSave;

// from saga-pc legogame/game.cpp
// FUNCTION: LEGOBATMAN 0x00436db0
void Episodes_CompleteAllSuperStories(void) {
  i32 i;

  if (EpisodeSave != NULL) {
    for (i = 0; i < EPISODECOUNT; i++) {
      EpisodeSave[i].superstory_complete = 1;
      if (EpisodeSave[i].superstory_score_target == 0) {
        EpisodeSave[i].superstory_score_target = 1234560;
      }
      if (EpisodeSave[i].superstory_time_limit <= 0.0f) {
        EpisodeSave[i].superstory_time_limit = 3598.76f;
      }
    }
    ReCalculateCompletionPoints();
  }
}

extern i32 g_unk009c5a64;

struct GIZMOBLOWUP_s {
  char pad0[0x58];
  nuvec_s mid_position;
  char pad64[0xfa - 0x64];
  u16 pickup_x_rotation;
  u16 pickup_y_rotation;
};
struct SplashWorldView;
struct BLOWUPOBJ_s {
  char pad0[0x54];
  struct {
    char pad0[0x3c];
    f32 model_scale;
  } *character_data;
  char pad58[0xa8 - 0x58];
  f32 origin_scale;
  char padac[0x152c - 0xac];
  f32 collision_scale;
  char pad1530[0x1560 - 0x1530];
  f32 collision_scale_override;
};
extern SplashWorldView *WORLD;
struct AIPATHINFO;
struct GameObject_s;
extern i32 g_unk009ca8e4;
extern i16 g_unk00936408;
struct NURAND_s;
extern NURAND_s GAMERAND;
extern nuvec_s g_unk0095fd20;
i16 GetGenericGoon(i32 a, i32 b);
i32 ReleaseHearts(void);
extern "C" f32 NuFloatRand(NURAND_s *rand);
extern "C" void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);
extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
GameObject_s *AddDynamicCreature(i32 type, nuvec_s *pos, i32 angle,
                                 char *script, AIPATHINFO *path_info,
                                 void *group, i32 set_on_surface, void *spline,
                                 nuvec_s *spline_offset, i32 spline_mode,
                                 i32 creature_set, void *item);
void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups,
                nuvec_s *position, nuvec_s *direction, f32 unused,
                i32 player_id, f32 speed, f32 lifetime, GameObject_s *owner,
                i32 random_types, i32 panel);

// FUNCTION: LEGOBATMAN 0x00436e50
// from saga-pc legogame/game.cpp
void GizmoBlowupCreateStuff(GIZMOBLOWUP_s *blowup) {
  i32 coins;
  nuvec_s direction;
  char script[32] = "GoonBox";
  i32 model = GetGenericGoon(0, 0);
  f32 choice;
  i32 i;
  i32 count;
  if (*(i32 *)((char *)WORLD + 0x130) == g_unk009ca8e4) {
    NuStrCpy(script, "PenguinBox");
    model = g_unk00936408;
  }
  choice = qrand() * (1.0f / 65535.0f) * 100.0f;
  if (choice < 50.0f) {
    coins = ((i32)(NuFloatRand(&GAMERAND) * 1000.0f) / 100) * 100;
    if (coins < 100) {
      coins = 100;
    }
    direction = g_unk0095fd20;
    NuVecRotateX(&direction, &direction, blowup->pickup_x_rotation);
    NuVecRotateY(&direction, &direction, blowup->pickup_y_rotation);
    AddPickups(coins, ReleaseHearts(), 0, 0, &blowup->mid_position, &direction,
               0.0f, -1, 1.5f, 2000000.0f, NULL, 1, 1);
    return;
  }
  choice -= 50.0f;
  if (choice < 50.0f) {
    count = 1 - (i32)(NuFloatRand(&GAMERAND) * -3.0f);
    for (i = 0; i < count; ++i) {
      u16 angle = (u16)(NuFloatRand(&GAMERAND) * 65536.0f);
      BLOWUPOBJ_s *object = (BLOWUPOBJ_s *)AddDynamicCreature(
          model, &blowup->mid_position, angle, script, NULL, NULL, 1, NULL,
          NULL, 0, -1, NULL);
      if (object != NULL) {
        object->collision_scale_override = 0.0f;
        object->collision_scale = 0.0f;
        object->origin_scale = 0.0f * object->character_data->model_scale;
      } else {
        coins = ((i32)(NuFloatRand(&GAMERAND) * 1000.0f) / 100) * 100;
        if (coins < 100) {
          coins = 100;
        }
        direction = g_unk0095fd20;
        NuVecRotateX(&direction, &direction, blowup->pickup_x_rotation);
        NuVecRotateY(&direction, &direction, blowup->pickup_y_rotation);
        AddPickups(coins, ReleaseHearts(), 0, 0, &blowup->mid_position,
                   &direction, 0.0f, -1, 1.5f, 2000000.0f, NULL, 1, 1);
      }
    }
    return;
  }
  choice -= 50.0f;
  if (choice < 0.0f) {
    return;
  }
  coins = ((i32)(NuFloatRand(&GAMERAND) * 1000.0f) / 100) * 100;
  if (coins < 100) {
    coins = 100;
  }
  direction = g_unk0095fd20;
  NuVecRotateX(&direction, &direction, blowup->pickup_x_rotation);
  NuVecRotateY(&direction, &direction, blowup->pickup_y_rotation);
  AddPickups(coins, ReleaseHearts(), 0, 0, &blowup->mid_position, &direction,
             0.0f, -1, 1.5f, 2000000.0f, NULL, 1, 1);
}

// FUNCTION: LEGOBATMAN 0x00437280
void FUN_00437280() { g_unk009c5a64 = 0; }

// FUNCTION: LEGOBATMAN 0x00437290
i32 Unk_00437290(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x004372a0
i32 Unk_004372a0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x004372b0
i32 Unk_004372b0(void) { return 0; }

struct GIZOBSTACLE_s {
  u8 pad0[0x58];
  f32 trigger_radius; // 0x58
  u8 pad5c[0xc0 - 0x5c];
  i16 start_sfx_id; // 0xc0
  u8 padc2[0xc5 - 0xc2];
  u8 mode; // 0xc5
};

i32 GetSfxId(const char *name);

// from saga-pc legogame/game.cpp
// FUNCTION: LEGOBATMAN 0x004373d0
void GizObstacle_SetDefaultSFXFn_BATMAN(void *world, GIZOBSTACLE_s *obstacle) {
  if (obstacle->mode == 2 && obstacle->trigger_radius < 0.25f) {
    obstacle->start_sfx_id = (i16)GetSfxId("SwPPad");
  }
}

// from saga-pc legogame/game.cpp
// FUNCTION: LEGOBATMAN 0x00437420
void SpeedBlur_Update(void) {
  static NUMTX cameraMtxs[2];
  static i32 lastCameraMtx = -1;
  if (lastCameraMtx < 0) {
    cameraMtxs[0] = cameraMtxs[1] = GameCam->render_mtx;
    lastCameraMtx = 0;
  }
  NuLightSpeedBlurOldCameraPos(&cameraMtxs[lastCameraMtx]);
  lastCameraMtx = 1 - lastCameraMtx;
  cameraMtxs[lastCameraMtx] = GameCam->render_mtx;
}
// FUNCTION: LEGOBATMAN 0x004374c0
void Unk004374c0(void) {}

// GLOBAL: LEGOBATMAN 0x00acad34
extern i32 g_unk00acad34;

// FUNCTION: LEGOBATMAN 0x004374d0
i32 Unk_004374d0(void) { return g_unk00acad34; }

struct GAMESAVE_s;

struct AreaView004374e0 {
  u8 pad0[0x7c];
  u32 flags; // 0x7c
};

struct WorldView004374e0 {
  u8 pad0[0x130];
  AreaView004374e0 *area; // 0x130
  u8 pad134[0x13c - 0x134];
  PARTDEBRISSYS *part_debris_sys; // 0x13c
};

struct BuildItView004374e0 {
  u8 pad0[0x34];
  NUVEC position; // 0x34
};

// GLOBAL: LEGOBATMAN 0x009c9fc0
extern void *g_9c9fc0;
// GLOBAL: LEGOBATMAN 0x009c59cc
extern GAMESAVE_s *g_unk009c59cc;
// GLOBAL: LEGOBATMAN 0x009cdaa0
extern i16 g_unk009cdaa0;
// GLOBAL: LEGOBATMAN 0x00a957f8
extern char **TTab;

void FUN_00434630();
void FUN_00434da0();
void FUN_005d40a0(char *text, f32 x, f32 y, f32 scale, f32 duration,
                  i32 message_id, u8 red, u8 green, u8 blue);
void AddPartDebris(PARTDEBRISSYS *sys, i32 index, NUVEC *position);

// Hub build-it finish callback (saga-pc GizBuildIt_FinishFn_Game).
// FUNCTION: LEGOBATMAN 0x004374e0
void FUN_004374e0(void *buildit) {
  if (((WorldView004374e0 *)WORLD)->area != NULL &&
      (((WorldView004374e0 *)WORLD)->area->flags & 0x40) != 0 &&
      buildit == g_9c9fc0 && (*((u8 *)g_unk009c59cc + 0x7bd8) & 0x80) == 0) {
    FUN_005d40a0(TTab[g_unk009cdaa0], 0.0f, 0.0f, 0.6f, 1.25f, 1, 255, 0, 0);
    FUN_00434da0();
    FUN_00434630();
    AddPartDebris(((WorldView004374e0 *)WORLD)->part_debris_sys, 2,
                  &((BuildItView004374e0 *)g_9c9fc0)->position);
  }
}

void FUN_00611730();

// FUNCTION: LEGOBATMAN 0x004375c0
static void FUN_004375c0() {
  if (g_unk00acad34 != 0) {
    FUN_00611730();
  }
}

// only the fields this file uses
struct LEVELDATA {
  u8 pad00[0x60];
  i16 title_text_id; // 0x60
  u8 pad62[2];
  u32 flags; // 0x64
  u8 pad68[0xaa - 0x68];
  i8 episode;    // 0xaa
  i8 area_index; // 0xab
  u8 padac[0xd8 - 0xac];
  u8 area_level_index; // 0xd8
  u8 padd9[0xdd - 0xd9];
  u8 reflection_range; // 0xdd
  u8 raycast_step;     // 0xde
  u8 paddf[0x150 - 0xdf];
};
struct DETONATOR_s;
// as in gameapi/gamemessages_unk.cpp, with the -1 fields signed
typedef struct DETONATORTYPE_s {
  f32 f00;
  f32 f04;
  i16 u08;
  i16 u0a;
  i16 light; // 0x0c
  i16 u0e;
  nuvec_s v10;
  i16 pad1c;
  i16 u1e;
  i16 u20;
  i16 u22;
  i16 u24;
  i16 u26;
  i16 u28;
  i16 u2a;
  char name[0x10]; // 0x2c
  void *callback;  // 0x3c
} DETONATORTYPE;
struct CHEATENTRY {
  CHEAT_s *cheat;
  u8 pad04[0x1c - 4];
};
struct CHEATSYSTEM_s {
  CHEATENTRY *entries;
  i32 count;
};
struct HUBAREAINFO;
struct HUBEPISODEINFO;
struct SHARDSYS_s;
struct TRANSFORM_TYPE_s;
struct TORPEDO_TYPE_s;

void Unk_004e59a0(char *e);
i32 FindEpisodeOfLevel(i32 level, i32 *level_index_out);
void Unk_SetPair_0060d0f0(i32 a, i32 b);
void FUN_005fc400(VARIPTR *cursor, VARIPTR end);
void Unk_InitItemTable(char *items, i32 count);
void Collection_Configure(char *file, VARIPTR *buffer, VARIPTR *end);
void SurfaceMaskOn(u32 *surface_mask);
void FUN_005f8b20(u32 *p);
void LoadGameAudioSfx(char *filename, i32 a, i32 b);
void FUN_005a64b0(char *b);
void HubAreaInfo_Set(HUBAREAINFO *info);
void HubEpisodeInfo_Set(HUBEPISODEINFO *info);
void ShardSys_Init(SHARDSYS_s *sys);
void DetonatorSys_Init(int count, int a, int b, int c, int d, VARIPTR *buf,
                       VARIPTR end);
void DetonatorSys_RegisterCallbacks(void (*callback)(DETONATOR_s *, float &));
u16 DetonatorSys_RegisterType(DETONATORTYPE *type);
void RegisterTransformTypes(TRANSFORM_TYPE_s *types, i32 count);
void RegisterTorpedoTypes(TORPEDO_TYPE_s *types, i32 count);
void FUN_0050a950(DETONATOR_s *detonator, float &value);
f32 SeekValF(f32 current, f32 target, f32 rate);
i32 NearbyPlayerCheck_00432eb0(void);
extern "C" i32 Hub_PanelBusy(void);
i32 GetRandomCoinType(void);
void FUN_00434040(void);
void FUN_00432e50(void);
void Unk_005d7750(void);
void FUN_004b8610(void);
void FUN_00432860(void);
void CreditsGetUnk004ab9e0(void);
void FUN_004aba20(void);
void FUN_004340d0(void);
void FUN_00434000(void);
void FUN_004321c0(void);
void FUN_00500480(void);
void FUN_004372c0(void);
void FUN_004332f0(void);
void FUN_004321d0(void);
void FUN_00432200(void);
void FUN_00432230(void);
void FUN_00432280(void);
void FUN_00432290(void);
void FUN_004322d0(void);
void FUN_00432310(void);
void FUN_00432330(void);
void GameObject_Release_00432420(void);
void FUN_00432780(void);
void FUN_004e2810(void);
void FUN_004e29d0(void);
void FUN_005f8a10(void);
void FUN_004e2b10(void);
void FUN_004e3060(void);
void Unk_ReturnZero_004e3370(void);
void FUN_004e3380(void);
void FUN_00433880(void);
void FUN_004327a0(void);
void Attracto_SetBuildItStepTime(void);
void FUN_00432810(void);
void FUN_00432840(void);
void FUN_00432850(void);
void Unk_GetDefaultSfx(void);
void FUN_004323f0(void);
void FUN_00432ea0(void);
void FUN_00432f70(void);
void FUN_00433110(void);
void FUN_00432ff0(void);
void FUN_00433120(void);
void FUN_00433130(void);
void FUN_00433150(void);
void FUN_004332c0(void);
void FUN_004332d0(void);
void FUN_00433570(void);
void FUN_004332e0(void);
void FUN_00433300(void);
void FUN_00433310(void);
void FUN_00433420(void);
void FUN_00433460(void);
void FUN_004334d0(void);
void FUN_004335a0(void);
void FUN_004335d0(void);
void FUN_004335e0(void);
void FUN_00433850(void);
void FUN_00433c40(void);
void FUN_004329d0(void);
void FUN_00432c60(void);
void AnimSfxPlay_00432df0(void);
void FUN_004334c0(void);
void FUN_00433e00(void);
void FUN_0040f1e0(void);
void FUN_0040e790(void);
void Unk_0040f840(void);
void FUN_00433f50(void);
void FUN_00433870(void);
void FUN_00433860(void);
void FUN_004159b0(void);
void FUN_0048de90(void);
void FUN_0048ee10(void);
void FUN_00433de0(void);
void FUN_00433df0(void);
void FUN_0050bc50(void);

// GLOBAL: LEGOBATMAN 0x00aca554
extern AREADATA *ADataList;
// GLOBAL: LEGOBATMAN 0x00aca894
extern LEVELDATA *LDataList;
// GLOBAL: LEGOBATMAN 0x00ab08b4
extern i32
    CompletionPointInfo[7]; // the points behind COMPLETIONPOINTS, by kind
// GLOBAL: LEGOBATMAN 0x00a958a4
extern VARIPTR things_buffer;
// GLOBAL: LEGOBATMAN 0x00a958a8
extern VARIPTR things_buffer_end;
// GLOBAL: LEGOBATMAN 0x00960af4
extern CHEATSYSTEM_s *CheatSystem;

// GLOBAL: LEGOBATMAN 0x009363ac
extern void *g_unk009363ac;
// GLOBAL: LEGOBATMAN 0x009363d4
extern i16 g_unk009363d4;
// GLOBAL: LEGOBATMAN 0x00936e34
extern i32 g_unk00936e34;
// GLOBAL: LEGOBATMAN 0x00936e6c
extern char *g_unk00936e6c[5];
// GLOBAL: LEGOBATMAN 0x00936eb0
extern i16 g_unk00936eb0;
// GLOBAL: LEGOBATMAN 0x009375cc
extern i16 g_unk009375cc;
// GLOBAL: LEGOBATMAN 0x00937604
extern u16 g_unk00937604;
// GLOBAL: LEGOBATMAN 0x009376c2
extern i16 g_unk009376c2;
// GLOBAL: LEGOBATMAN 0x00937bbc
extern i16 *g_unk00937bbc[];
// GLOBAL: LEGOBATMAN 0x00937d84
extern i16 g_unk00937d84;
// GLOBAL: LEGOBATMAN 0x0093f57c
extern i32 Arcade_TextCrawlID;
// GLOBAL: LEGOBATMAN 0x0093f580
extern i32 Arcade_TextCrawlParagraphs;
// GLOBAL: LEGOBATMAN 0x00943804
extern f32 HudScoreScale;
// GLOBAL: LEGOBATMAN 0x0095f628
extern i32 g_unk0095f628;
// GLOBAL: LEGOBATMAN 0x0095f62c
extern i32 g_unk0095f62c;
// GLOBAL: LEGOBATMAN 0x0095f728
extern u32 g_unk0095f728;
// GLOBAL: LEGOBATMAN 0x0095fc20
extern i32 g_unk0095fc20;
// GLOBAL: LEGOBATMAN 0x0095fe54
extern i32 LEGOTHINGSSCENE_TER_SPINBASE;
// GLOBAL: LEGOBATMAN 0x0095fe58
extern i32 LEGOTHINGSSCENE_TER_SPINARM;
// GLOBAL: LEGOBATMAN 0x0095fe5c
extern i16 GizSpinnerGDeb_Fail[3];
// GLOBAL: LEGOBATMAN 0x0096004c
extern i32 g_unk0096004c;
// GLOBAL: LEGOBATMAN 0x00960474
extern i32 g_unk00960474;
// GLOBAL: LEGOBATMAN 0x00960478
extern i32 g_unk00960478;
// GLOBAL: LEGOBATMAN 0x0096047c
extern i32 g_unk0096047c;
// GLOBAL: LEGOBATMAN 0x00960480
extern i32 g_unk00960480;
// GLOBAL: LEGOBATMAN 0x00960484
extern i32 g_unk00960484;
// GLOBAL: LEGOBATMAN 0x00960488
extern i32 g_unk00960488;
// GLOBAL: LEGOBATMAN 0x0096048c
extern i32 g_unk0096048c;
// GLOBAL: LEGOBATMAN 0x00960490
extern i32 g_unk00960490;
// GLOBAL: LEGOBATMAN 0x00960494
extern i32 g_unk00960494;
// GLOBAL: LEGOBATMAN 0x00960498
extern i32 g_unk00960498;
// GLOBAL: LEGOBATMAN 0x0096049c
extern i32 g_unk0096049c;
// GLOBAL: LEGOBATMAN 0x009604a0
extern i32 g_unk009604a0;
// GLOBAL: LEGOBATMAN 0x009604a4
extern i32 g_unk009604a4;
// GLOBAL: LEGOBATMAN 0x009604a8
extern i32 g_unk009604a8;
// GLOBAL: LEGOBATMAN 0x009604ac
extern i32 g_unk009604ac;
// GLOBAL: LEGOBATMAN 0x009604b0
extern i32 g_unk009604b0;
// GLOBAL: LEGOBATMAN 0x009604b4
extern i32 g_unk009604b4;
// GLOBAL: LEGOBATMAN 0x009604b8
extern i32 g_unk009604b8;
// GLOBAL: LEGOBATMAN 0x009604bc
extern i32 g_unk009604bc;
// GLOBAL: LEGOBATMAN 0x009604c0
extern i32 g_unk009604c0;
// GLOBAL: LEGOBATMAN 0x009604c4
extern i32 g_unk009604c4;
// GLOBAL: LEGOBATMAN 0x009604c8
extern i32 g_unk009604c8;
// GLOBAL: LEGOBATMAN 0x009604cc
extern i32 g_unk009604cc;
// GLOBAL: LEGOBATMAN 0x009604d0
extern i32 LEGOCONTEXT_WEAPONIN;
// GLOBAL: LEGOBATMAN 0x009604d4
extern i32 LEGOCONTEXT_WEAPONOUT;
// GLOBAL: LEGOBATMAN 0x009604d8
extern i32 g_unk009604d8;
// GLOBAL: LEGOBATMAN 0x009604dc
extern i32 g_unk009604dc;
// GLOBAL: LEGOBATMAN 0x009604e0
extern i32 g_unk009604e0;
// GLOBAL: LEGOBATMAN 0x009604e4
extern i32 g_unk009604e4;
// GLOBAL: LEGOBATMAN 0x009604e8
extern i32 g_unk009604e8;
// GLOBAL: LEGOBATMAN 0x009604ec
extern i32 g_unk009604ec;
// GLOBAL: LEGOBATMAN 0x009604f0
extern i32 g_unk009604f0;
// GLOBAL: LEGOBATMAN 0x009604f4
extern i32 g_unk009604f4;
// GLOBAL: LEGOBATMAN 0x009604f8
extern i32 g_unk009604f8;
// GLOBAL: LEGOBATMAN 0x009604fc
extern i32 LEGOCONTEXT_SUPERCARRY;
// GLOBAL: LEGOBATMAN 0x00960500
extern i32 g_unk00960500;
// GLOBAL: LEGOBATMAN 0x00960504
extern i32 g_unk00960504;
// GLOBAL: LEGOBATMAN 0x00960508
extern i32 g_unk00960508;
// GLOBAL: LEGOBATMAN 0x0096050c
extern i32 g_unk0096050c;
// GLOBAL: LEGOBATMAN 0x00960510
extern i32 g_unk00960510;
// GLOBAL: LEGOBATMAN 0x00960514
extern i32 g_unk00960514;
// GLOBAL: LEGOBATMAN 0x00960518
extern i32 g_unk00960518;
// GLOBAL: LEGOBATMAN 0x0096051c
extern i32 g_unk0096051c;
// GLOBAL: LEGOBATMAN 0x00960520
extern i32 g_unk00960520;
// GLOBAL: LEGOBATMAN 0x00960524
extern i32 g_unk00960524;
// GLOBAL: LEGOBATMAN 0x00960528
extern i32 LEGOCONTEXT_SPECIALMOVE;
// GLOBAL: LEGOBATMAN 0x0096052c
extern i32 LEGOCONTEXT_SPECIALMOVE2;
// GLOBAL: LEGOBATMAN 0x00960530
extern i32 g_unk00960530;
// GLOBAL: LEGOBATMAN 0x00960534
extern i32 g_unk00960534;
// GLOBAL: LEGOBATMAN 0x00960538
extern i32 g_unk00960538;
// GLOBAL: LEGOBATMAN 0x0096053c
extern i32 g_unk0096053c;
// GLOBAL: LEGOBATMAN 0x00960540
extern i32 g_unk00960540;
// GLOBAL: LEGOBATMAN 0x00960544
extern i32 g_unk00960544;
// GLOBAL: LEGOBATMAN 0x0096054c
extern i32 g_unk0096054c;
// GLOBAL: LEGOBATMAN 0x00960550
extern i32 g_unk00960550;
// GLOBAL: LEGOBATMAN 0x00960554
extern i32 g_unk00960554;
// GLOBAL: LEGOBATMAN 0x00960558
extern i32 LEGOCONTEXT_TECHNO;
// GLOBAL: LEGOBATMAN 0x0096055c
extern i32 g_unk0096055c;
// GLOBAL: LEGOBATMAN 0x00960560
extern i32 g_unk00960560;
// GLOBAL: LEGOBATMAN 0x00960564
extern i32 g_unk00960564;
// GLOBAL: LEGOBATMAN 0x00960568
extern i32 g_unk00960568;
// GLOBAL: LEGOBATMAN 0x0096056c
extern i32 g_unk0096056c;
// GLOBAL: LEGOBATMAN 0x00960570
extern i32 g_unk00960570;
// GLOBAL: LEGOBATMAN 0x00960574
extern i32 g_unk00960574;
// GLOBAL: LEGOBATMAN 0x00960578
extern i32 g_unk00960578;
// GLOBAL: LEGOBATMAN 0x0096057c
extern i32 g_unk0096057c;
// GLOBAL: LEGOBATMAN 0x00960580
extern i32 g_unk00960580;
// GLOBAL: LEGOBATMAN 0x00960584
extern i32 g_unk00960584b;
// GLOBAL: LEGOBATMAN 0x00960588
extern i32 g_unk00960588;
// GLOBAL: LEGOBATMAN 0x0096058c
extern i32 g_unk0096058c;
// GLOBAL: LEGOBATMAN 0x00960590
extern i32 g_unk00960590;
// GLOBAL: LEGOBATMAN 0x00960594
extern i32 g_unk00960594;
// GLOBAL: LEGOBATMAN 0x00960598
extern i32 g_unk00960598;
// GLOBAL: LEGOBATMAN 0x0096059c
extern i32 g_unk0096059c;
// GLOBAL: LEGOBATMAN 0x009605a0
extern i32 g_unk009605a0;
// GLOBAL: LEGOBATMAN 0x009605a4
extern i32 g_unk009605a4;
// GLOBAL: LEGOBATMAN 0x009605a8
extern i32 g_unk009605a8;
// GLOBAL: LEGOBATMAN 0x009605ac
extern i32 g_unk009605ac;
// GLOBAL: LEGOBATMAN 0x009605b0
extern i32 g_unk009605b0;
// GLOBAL: LEGOBATMAN 0x009605b4
extern i32 g_unk009605b4;
// GLOBAL: LEGOBATMAN 0x009605b8
extern i32 g_unk009605b8;
// GLOBAL: LEGOBATMAN 0x009605bc
extern i32 g_unk009605bc;
// GLOBAL: LEGOBATMAN 0x009605c0
extern i32 g_unk009605c0;
// GLOBAL: LEGOBATMAN 0x00960674
extern i32 g_unk00960674;
// GLOBAL: LEGOBATMAN 0x00960678
extern i32 g_unk00960678;
// GLOBAL: LEGOBATMAN 0x00960a28
extern i32 g_unk00960a28;
// GLOBAL: LEGOBATMAN 0x00960a2c
extern i16 g_unk00960a2c[];
// GLOBAL: LEGOBATMAN 0x00960b00
extern i32 g_unk00960b00;
// GLOBAL: LEGOBATMAN 0x00960b04
extern i32 g_unk00960b04;
// GLOBAL: LEGOBATMAN 0x00960b08
extern i32 g_unk00960b08;
// GLOBAL: LEGOBATMAN 0x00960b0c
extern i32 g_unk00960b0c;
// GLOBAL: LEGOBATMAN 0x00960b10
extern i32 g_unk00960b10;
// GLOBAL: LEGOBATMAN 0x00960be4
extern f32 g_unk00960be4;
// GLOBAL: LEGOBATMAN 0x00960cd0
extern void *g_unk00960cd0;
// GLOBAL: LEGOBATMAN 0x00960da4
extern i32 g_unk00960da4;
// GLOBAL: LEGOBATMAN 0x00960e04
extern i32 g_unk00960e04;
// GLOBAL: LEGOBATMAN 0x00961228
extern i32 g_unk00961228;
// GLOBAL: LEGOBATMAN 0x00961664
extern i32 g_unk00961664;
// GLOBAL: LEGOBATMAN 0x009618a4
extern i16 ClimbDefault;
// GLOBAL: LEGOBATMAN 0x009618a8
extern i16 ClimbAlt;
// GLOBAL: LEGOBATMAN 0x009618ac
extern i16 g_unk009618ac;
// GLOBAL: LEGOBATMAN 0x009618b0
extern i16 g_unk009618b0;
// GLOBAL: LEGOBATMAN 0x009618b4
extern i16 g_unk009618b4;
// GLOBAL: LEGOBATMAN 0x009618b8
extern i16 g_unk009618b8;
// GLOBAL: LEGOBATMAN 0x009618bc
extern i16 g_unk009618bc;
// GLOBAL: LEGOBATMAN 0x009618c0
extern i16 g_unk009618c0;
// GLOBAL: LEGOBATMAN 0x009618c4
extern i16 g_unk009618c4;
// GLOBAL: LEGOBATMAN 0x009618c8
extern i16 g_unk009618c8;
// GLOBAL: LEGOBATMAN 0x009618cc
extern i16 g_unk009618cc;
// GLOBAL: LEGOBATMAN 0x009618d0
extern i16 LEGOACT_FALL;
// GLOBAL: LEGOBATMAN 0x009618d4
extern i16 g_unk009618d4;
// GLOBAL: LEGOBATMAN 0x009618d8
extern i16 g_unk009618d8;
// GLOBAL: LEGOBATMAN 0x009618dc
extern i16 g_unk009618dc;
// GLOBAL: LEGOBATMAN 0x009618e0
extern i16 g_unk009618e0;
// GLOBAL: LEGOBATMAN 0x009618e4
extern i16 g_unk009618e4;
// GLOBAL: LEGOBATMAN 0x009618e8
extern i16 g_unk009618e8;
// GLOBAL: LEGOBATMAN 0x009618ec
extern i16 g_unk009618ec;
// GLOBAL: LEGOBATMAN 0x009618f0
extern i16 g_unk009618f0;
// GLOBAL: LEGOBATMAN 0x009618f4
extern i16 g_unk009618f4;
// GLOBAL: LEGOBATMAN 0x009618f8
extern i16 g_unk009618f8;
// GLOBAL: LEGOBATMAN 0x009618fc
extern i16 g_unk009618fc;
// GLOBAL: LEGOBATMAN 0x00961900
extern i16 g_unk00961900;
// GLOBAL: LEGOBATMAN 0x00961904
extern i16 g_unk00961904;
// GLOBAL: LEGOBATMAN 0x00961908
extern i16 g_unk00961908;
// GLOBAL: LEGOBATMAN 0x0096190c
extern i16 g_unk0096190c;
// GLOBAL: LEGOBATMAN 0x00961910
extern i16 g_unk00961910;
// GLOBAL: LEGOBATMAN 0x00961914
extern i16 g_unk00961914;
// GLOBAL: LEGOBATMAN 0x00961918
extern i16 g_unk00961918;
// GLOBAL: LEGOBATMAN 0x0096191c
extern i16 g_unk0096191c;
// GLOBAL: LEGOBATMAN 0x00961920
extern i16 g_unk00961920;
// GLOBAL: LEGOBATMAN 0x00961924
extern i16 g_unk00961924;
// GLOBAL: LEGOBATMAN 0x00961928
extern i16 g_unk00961928;
// GLOBAL: LEGOBATMAN 0x0096192c
extern i16 g_unk0096192c;
// GLOBAL: LEGOBATMAN 0x00961930
extern i16 g_unk00961930;
// GLOBAL: LEGOBATMAN 0x00961934
extern i16 g_unk00961934;
// GLOBAL: LEGOBATMAN 0x00961938
extern i16 g_unk00961938;
// GLOBAL: LEGOBATMAN 0x0096193c
extern i16 g_unk0096193c;
// GLOBAL: LEGOBATMAN 0x00961940
extern i16 g_unk00961940;
// GLOBAL: LEGOBATMAN 0x00961944
extern i16 g_unk00961944;
// GLOBAL: LEGOBATMAN 0x00961948
extern i16 g_unk00961948;
// GLOBAL: LEGOBATMAN 0x0096194c
extern i16 g_unk0096194c;
// GLOBAL: LEGOBATMAN 0x00961950
extern i16 g_unk00961950;
// GLOBAL: LEGOBATMAN 0x00961954
extern i16 g_unk00961954;
// GLOBAL: LEGOBATMAN 0x00961958
extern i16 g_unk00961958;
// GLOBAL: LEGOBATMAN 0x0096195c
extern u16 g_unk0096195c;
// GLOBAL: LEGOBATMAN 0x00961960
extern i16 g_unk00961960;
// GLOBAL: LEGOBATMAN 0x00961964
extern i16 g_unk00961964;
// GLOBAL: LEGOBATMAN 0x00961968
extern i16 g_unk00961968;
// GLOBAL: LEGOBATMAN 0x0096196c
extern i16 g_unk0096196c;
// GLOBAL: LEGOBATMAN 0x00961970
extern i16 g_unk00961970;
// GLOBAL: LEGOBATMAN 0x00961974
extern u16 g_unk00961974;
// GLOBAL: LEGOBATMAN 0x00961978
extern i16 g_unk00961978;
// GLOBAL: LEGOBATMAN 0x0096197c
extern i16 g_unk0096197c;
// GLOBAL: LEGOBATMAN 0x00961980
extern i16 LEGOACT_SUPERCARRY_IDLE;
// GLOBAL: LEGOBATMAN 0x00961984
extern i16 LEGOACT_SUPERCARRY_WALK;
// GLOBAL: LEGOBATMAN 0x00961988
extern i16 LEGOACT_SUPERCARRY_THROW;
// GLOBAL: LEGOBATMAN 0x0096198c
extern i16 LEGOACT_SUPERCARRY_PUTDOWN;
// GLOBAL: LEGOBATMAN 0x00961990
extern i16 LEGOACT_SUPERCARRY_BASH;
// GLOBAL: LEGOBATMAN 0x00961994
extern i16 LEGOACT_SUPERCARRY_JUMP;
// GLOBAL: LEGOBATMAN 0x00961998
extern i16 LEGOACT_SUPERCARRY_LAND;
// GLOBAL: LEGOBATMAN 0x0096199c
extern i16 g_unk0096199c;
// GLOBAL: LEGOBATMAN 0x009619a0
extern i16 LEGOACT_SUPERCARRY_FALLLAND;
// GLOBAL: LEGOBATMAN 0x009619a4
extern i16 ClimbOverride;
// GLOBAL: LEGOBATMAN 0x009619a8
extern i16 g_unk009619a8;
// GLOBAL: LEGOBATMAN 0x009619ac
extern i16 g_unk009619ac;
// GLOBAL: LEGOBATMAN 0x009619b0
extern i16 g_unk009619b0;
// GLOBAL: LEGOBATMAN 0x009619b4
extern i16 g_unk009619b4;
// GLOBAL: LEGOBATMAN 0x009619b8
extern i16 g_unk009619b8;
// GLOBAL: LEGOBATMAN 0x009619bc
extern i16 g_unk009619bc;
// GLOBAL: LEGOBATMAN 0x009619c0
extern i16 g_unk009619c0;
// GLOBAL: LEGOBATMAN 0x009619c4
extern i16 g_unk009619c4;
// GLOBAL: LEGOBATMAN 0x009619c8
extern i16 g_unk009619c8;
// GLOBAL: LEGOBATMAN 0x009619cc
extern i16 g_unk009619cc;
// GLOBAL: LEGOBATMAN 0x009619d0
extern i16 g_unk009619d0;
// GLOBAL: LEGOBATMAN 0x009619d4
extern i16 g_unk009619d4;
// GLOBAL: LEGOBATMAN 0x009619d8
extern i16 g_unk009619d8;
// GLOBAL: LEGOBATMAN 0x009619dc
extern i16 g_unk009619dc;
// GLOBAL: LEGOBATMAN 0x009619e0
extern i16 g_unk009619e0;
// GLOBAL: LEGOBATMAN 0x009619e4
extern i16 g_unk009619e4;
// GLOBAL: LEGOBATMAN 0x009619e8
extern i16 g_unk009619e8;
// GLOBAL: LEGOBATMAN 0x009619ec
extern i16 g_unk009619ec;
// GLOBAL: LEGOBATMAN 0x009619f4
extern i16 g_unk009619f4;
// GLOBAL: LEGOBATMAN 0x009619fc
extern i16 g_unk009619fc;
// GLOBAL: LEGOBATMAN 0x00961a04
extern i16 g_unk00961a04;
// GLOBAL: LEGOBATMAN 0x00961a40
extern i16 g_unk00961a40;
// GLOBAL: LEGOBATMAN 0x00961a44
extern i16 g_unk00961a44;
// GLOBAL: LEGOBATMAN 0x00961a48
extern i16 g_unk00961a48;
// GLOBAL: LEGOBATMAN 0x00961a4c
extern i16 g_unk00961a4c;
// GLOBAL: LEGOBATMAN 0x00961a50
extern i16 g_unk00961a50;
// GLOBAL: LEGOBATMAN 0x00961a54
extern i16 g_unk00961a54;
// GLOBAL: LEGOBATMAN 0x00961a58
extern i16 g_unk00961a58;
// GLOBAL: LEGOBATMAN 0x00961a5c
extern i16 g_unk00961a5c;
// GLOBAL: LEGOBATMAN 0x00961a60
extern i16 g_unk00961a60;
// GLOBAL: LEGOBATMAN 0x00961a7c
extern i16 g_unk00961a7c;
// GLOBAL: LEGOBATMAN 0x00961a80
extern i16 g_unk00961a80;
// GLOBAL: LEGOBATMAN 0x00961a84
extern i16 g_unk00961a84;
// GLOBAL: LEGOBATMAN 0x00961a88
extern i16 g_unk00961a88;
// GLOBAL: LEGOBATMAN 0x00961a8c
extern u16 g_unk00961a8c;
// GLOBAL: LEGOBATMAN 0x00961a90
extern u16 g_unk00961a90;
// GLOBAL: LEGOBATMAN 0x00961a94
extern i16 g_unk00961a94;
// GLOBAL: LEGOBATMAN 0x00961a98
extern i16 g_unk00961a98;
// GLOBAL: LEGOBATMAN 0x00961a9c
extern i16 g_unk00961a9c;
// GLOBAL: LEGOBATMAN 0x00961aa0
extern i16 g_unk00961aa0;
// GLOBAL: LEGOBATMAN 0x00961aa4
extern i16 g_unk00961aa4;
// GLOBAL: LEGOBATMAN 0x00961aa8
extern i16 g_unk00961aa8;
// GLOBAL: LEGOBATMAN 0x00961ac0
extern i16 g_unk00961ac0;
// GLOBAL: LEGOBATMAN 0x00961ac4
extern i16 g_unk00961ac4;
// GLOBAL: LEGOBATMAN 0x00961ac8
extern i16 g_unk00961ac8;
// GLOBAL: LEGOBATMAN 0x00961acc
extern i16 g_unk00961acc;
// GLOBAL: LEGOBATMAN 0x00961ad0
extern i16 g_unk00961ad0;
// GLOBAL: LEGOBATMAN 0x00961ad4
extern i16 g_unk00961ad4;
// GLOBAL: LEGOBATMAN 0x00961ad8
extern i16 g_unk00961ad8;
// GLOBAL: LEGOBATMAN 0x00961adc
extern i16 g_unk00961adc;
// GLOBAL: LEGOBATMAN 0x00961ae0
extern i16 g_unk00961ae0;
// GLOBAL: LEGOBATMAN 0x00961ae4
extern i16 g_unk00961ae4;
// GLOBAL: LEGOBATMAN 0x00961ae8
extern i16 g_unk00961ae8;
// GLOBAL: LEGOBATMAN 0x00961aec
extern i16 g_unk00961aec;
// GLOBAL: LEGOBATMAN 0x00961af0
extern i16 g_unk00961af0;
// GLOBAL: LEGOBATMAN 0x00961af4
extern i16 g_unk00961af4;
// GLOBAL: LEGOBATMAN 0x00961af8
extern i16 g_unk00961af8;
// GLOBAL: LEGOBATMAN 0x00961afc
extern i16 g_unk00961afc;
// GLOBAL: LEGOBATMAN 0x00961b00
extern i16 g_unk00961b00;
// GLOBAL: LEGOBATMAN 0x00961b04
extern i16 g_unk00961b04;
// GLOBAL: LEGOBATMAN 0x00961b08
extern i16 g_unk00961b08;
// GLOBAL: LEGOBATMAN 0x00961b0c
extern i16 g_unk00961b0c;
// GLOBAL: LEGOBATMAN 0x00961b10
extern u16 g_unk00961b10;
// GLOBAL: LEGOBATMAN 0x00961b14
extern i16 g_unk00961b14;
// GLOBAL: LEGOBATMAN 0x00961b18
extern i16 g_unk00961b18;
// GLOBAL: LEGOBATMAN 0x00961b1c
extern i16 g_unk00961b1c;
// GLOBAL: LEGOBATMAN 0x00962178
extern i32 g_unk00962178;
// GLOBAL: LEGOBATMAN 0x009623b4
extern u32 g_unk009623b4;
// GLOBAL: LEGOBATMAN 0x00962520
extern i16 g_unk00962520;
// GLOBAL: LEGOBATMAN 0x00962aac
extern void *ZipUp_State;
// GLOBAL: LEGOBATMAN 0x00962c44
extern f32 g_unk00962c44;
// GLOBAL: LEGOBATMAN 0x00962ec8
extern i32 g_unk00962ec8;
// GLOBAL: LEGOBATMAN 0x00962ecc
extern i32 g_unk00962ecc;
// GLOBAL: LEGOBATMAN 0x00963084
extern i32 g_unk00963084;
// GLOBAL: LEGOBATMAN 0x00963088
extern i32 g_unk00963088;
// GLOBAL: LEGOBATMAN 0x0096308c
extern i32 g_unk0096308c;
// GLOBAL: LEGOBATMAN 0x00963094
extern i32 g_unk00963094;
// GLOBAL: LEGOBATMAN 0x009630a4
extern i32 g_unk009630a4;
// GLOBAL: LEGOBATMAN 0x009630b4
extern i32 g_unk009630b4;
// GLOBAL: LEGOBATMAN 0x009630b8
extern i32 g_unk009630b8;
// GLOBAL: LEGOBATMAN 0x009630bc
extern i32 g_unk009630bc;
// GLOBAL: LEGOBATMAN 0x009630c0
extern i32 g_unk009630c0;
// GLOBAL: LEGOBATMAN 0x009630cc
extern i32 g_unk009630cc;
// GLOBAL: LEGOBATMAN 0x00963190
extern i32 g_unk00963190;
// GLOBAL: LEGOBATMAN 0x00963194
extern i32 PlayerStartSplineIndex;
// GLOBAL: LEGOBATMAN 0x009631a8
extern i32 g_unk009631a8;
// GLOBAL: LEGOBATMAN 0x009631ac
extern i32 g_unk009631ac;
// GLOBAL: LEGOBATMAN 0x009631b0
extern i32 g_unk009631b0;
// GLOBAL: LEGOBATMAN 0x009631b4
extern i32 g_unk009631b4;
// GLOBAL: LEGOBATMAN 0x009631b8
extern i32 g_unk009631b8;
// GLOBAL: LEGOBATMAN 0x009631bc
extern i32 g_unk009631bc;
// GLOBAL: LEGOBATMAN 0x009631c0
extern i32 g_unk009631c0;
// GLOBAL: LEGOBATMAN 0x009631c4
extern i32 g_unk009631c4;
// GLOBAL: LEGOBATMAN 0x009631c8
extern i32 g_unk009631c8;
// GLOBAL: LEGOBATMAN 0x009631cc
extern i32 g_unk009631cc;
// GLOBAL: LEGOBATMAN 0x009631d0
extern i32 g_unk009631d0;
// GLOBAL: LEGOBATMAN 0x009631d4
extern i32 g_unk009631d4;
// GLOBAL: LEGOBATMAN 0x009631d8
extern i32 g_unk009631d8;
// GLOBAL: LEGOBATMAN 0x009631dc
extern i32 g_unk009631dc;
// GLOBAL: LEGOBATMAN 0x009631e0
extern i32 g_unk009631e0;
// GLOBAL: LEGOBATMAN 0x009631e4
extern i32 g_unk009631e4;
// GLOBAL: LEGOBATMAN 0x009631e8
extern i32 g_unk009631e8;
// GLOBAL: LEGOBATMAN 0x009631ec
extern i32 g_unk009631ec;
// GLOBAL: LEGOBATMAN 0x009631f0
extern i32 g_unk009631f0;
// GLOBAL: LEGOBATMAN 0x009631f4
extern i32 g_unk009631f4;
// GLOBAL: LEGOBATMAN 0x009631f8
extern i32 g_unk009631f8;
// GLOBAL: LEGOBATMAN 0x009631fc
extern i32 g_unk009631fc;
// GLOBAL: LEGOBATMAN 0x00963200
extern i32 g_unk00963200[9];
// GLOBAL: LEGOBATMAN 0x00963224
extern i32 g_unk00963224;
// GLOBAL: LEGOBATMAN 0x00963228
extern i32 g_unk00963228;
// GLOBAL: LEGOBATMAN 0x0096322c
extern i32 g_unk0096322c;
// GLOBAL: LEGOBATMAN 0x00963234
extern i32 g_unk00963234;
// GLOBAL: LEGOBATMAN 0x009638ac
extern void *g_unk009638ac;
// GLOBAL: LEGOBATMAN 0x00963c98
extern char g_unk00963c98[];
// GLOBAL: LEGOBATMAN 0x00965064
extern f32 g_unk00965064;
// GLOBAL: LEGOBATMAN 0x00965068
extern f32 g_unk00965068;
// GLOBAL: LEGOBATMAN 0x0096506c
extern f32 g_unk0096506c;
// GLOBAL: LEGOBATMAN 0x009652d4
extern i32 g_unk009652d4;
// GLOBAL: LEGOBATMAN 0x009652d8
extern i32 g_unk009652d8;
// GLOBAL: LEGOBATMAN 0x009652dc
extern i32 g_unk009652dc;
// GLOBAL: LEGOBATMAN 0x00965308
extern f32 g_unk00965308;
// GLOBAL: LEGOBATMAN 0x00965314
extern f32 g_unk00965314;
// GLOBAL: LEGOBATMAN 0x00965318
extern i32 g_unk00965318;
// GLOBAL: LEGOBATMAN 0x0096531c
extern i32 g_unk0096531c;
// GLOBAL: LEGOBATMAN 0x00965488
extern f32 g_unk00965488;
// GLOBAL: LEGOBATMAN 0x0096548c
extern f32 g_unk0096548c;
// GLOBAL: LEGOBATMAN 0x00965604
extern f32 PUNCHGAP;
// GLOBAL: LEGOBATMAN 0x00965608
extern f32 g_unk00965608;
// GLOBAL: LEGOBATMAN 0x00965614
extern f32 g_unk00965614;
// GLOBAL: LEGOBATMAN 0x0096583c
extern i32 g_unk0096583c;
// GLOBAL: LEGOBATMAN 0x00965840
extern i32 g_unk00965840;
// GLOBAL: LEGOBATMAN 0x00965964
extern f32 g_unk00965964;
// GLOBAL: LEGOBATMAN 0x00965968
extern f32 g_unk00965968;
// GLOBAL: LEGOBATMAN 0x00966470
extern i32 g_unk00966470;
// GLOBAL: LEGOBATMAN 0x009665f0
extern i32 g_unk009665f0;
// GLOBAL: LEGOBATMAN 0x009665f4
extern i32 g_unk009665f4;
// GLOBAL: LEGOBATMAN 0x009665f8
extern i32 g_unk009665f8;
// GLOBAL: LEGOBATMAN 0x009665fc
extern i32 g_unk009665fc;
// GLOBAL: LEGOBATMAN 0x00966600
extern i32 g_unk00966600;
// GLOBAL: LEGOBATMAN 0x00966604
extern i32 g_unk00966604;
// GLOBAL: LEGOBATMAN 0x00966608
extern i32 g_unk00966608;
// GLOBAL: LEGOBATMAN 0x0096660c
extern i32 g_unk0096660c;
// GLOBAL: LEGOBATMAN 0x00966610
extern i32 g_unk00966610;
// GLOBAL: LEGOBATMAN 0x00966614
extern i32 g_unk00966614;
// GLOBAL: LEGOBATMAN 0x00966618
extern i32 g_unk00966618;
// GLOBAL: LEGOBATMAN 0x0096661c
extern i32 g_unk0096661c;
// GLOBAL: LEGOBATMAN 0x00966620
extern i32 g_unk00966620;
// GLOBAL: LEGOBATMAN 0x00966624
extern i32 g_unk00966624;
// GLOBAL: LEGOBATMAN 0x00966628
extern i32 g_unk00966628;
// GLOBAL: LEGOBATMAN 0x0096662c
extern i32 g_unk0096662c;
// GLOBAL: LEGOBATMAN 0x00966630
extern i32 g_unk00966630;
// GLOBAL: LEGOBATMAN 0x00966634
extern i32 g_unk00966634;
// GLOBAL: LEGOBATMAN 0x00966638
extern i32 g_unk00966638;
// GLOBAL: LEGOBATMAN 0x0096663c
extern i32 g_unk0096663c;
// GLOBAL: LEGOBATMAN 0x00966640
extern i32 g_unk00966640;
// GLOBAL: LEGOBATMAN 0x00966644
extern i32 g_unk00966644;
// GLOBAL: LEGOBATMAN 0x00966648
extern i32 g_unk00966648;
// GLOBAL: LEGOBATMAN 0x0096664c
extern i32 g_unk0096664c;
// GLOBAL: LEGOBATMAN 0x00966650
extern i32 g_unk00966650;
// GLOBAL: LEGOBATMAN 0x00966654
extern i32 g_unk00966654;
// GLOBAL: LEGOBATMAN 0x00966658
extern i32 g_unk00966658;
// GLOBAL: LEGOBATMAN 0x0096665c
extern i32 g_unk0096665c;
// GLOBAL: LEGOBATMAN 0x00966a78
extern u16 *g_unk00966a78;
// GLOBAL: LEGOBATMAN 0x00967724
extern i32 g_unk00967724;
// GLOBAL: LEGOBATMAN 0x00967728
extern i32 g_unk00967728;
// GLOBAL: LEGOBATMAN 0x0096772c
extern i32 g_unk0096772c;
// GLOBAL: LEGOBATMAN 0x00967730
extern i32 g_unk00967730;
// GLOBAL: LEGOBATMAN 0x00967808
extern void *g_unk00967808;
// GLOBAL: LEGOBATMAN 0x009c34f8
extern i32 g_unk009c34f8;
// GLOBAL: LEGOBATMAN 0x009c582c
extern i32 g_unk009c582c;
// GLOBAL: LEGOBATMAN 0x009c5a18
extern i16 *g_unk009c5a18[];
// GLOBAL: LEGOBATMAN 0x009c5ff0
extern void *g_unk009c5ff0;
// GLOBAL: LEGOBATMAN 0x009cb0ac
extern i32 g_unk009cb0ac;
// GLOBAL: LEGOBATMAN 0x009cb0b0
extern i32 g_unk009cb0b0;
// GLOBAL: LEGOBATMAN 0x009cb0ec
extern i32 Unk009cb0ec;
// GLOBAL: LEGOBATMAN 0x009cceb0
extern i32 g_unk009cceb0;
// GLOBAL: LEGOBATMAN 0x009cceb4
extern i32 g_unk009cceb4;
// GLOBAL: LEGOBATMAN 0x009cd6c4
extern i16 tNULL;
// GLOBAL: LEGOBATMAN 0x009cd6c8
extern i16 tUNKNOWN;
// GLOBAL: LEGOBATMAN 0x009cd6ec
extern i16 g_unk009cd6ec;
// GLOBAL: LEGOBATMAN 0x009cd6f0
extern i16 g_unk009cd6f0;
// GLOBAL: LEGOBATMAN 0x009cd6f4
extern i16 g_unk009cd6f4;
// GLOBAL: LEGOBATMAN 0x009cd6f8
extern i16 g_unk009cd6f8;
// GLOBAL: LEGOBATMAN 0x009cd708
extern i16 g_unk009cd708;
// GLOBAL: LEGOBATMAN 0x009cd710
extern i16 g_unk009cd710;
// GLOBAL: LEGOBATMAN 0x009cd71c
extern i16 g_unk009cd71c;
// GLOBAL: LEGOBATMAN 0x009cd720
extern i16 g_unk009cd720;
// GLOBAL: LEGOBATMAN 0x009cd738
extern i16 g_unk009cd738;
// GLOBAL: LEGOBATMAN 0x009cd74c
extern i16 g_unk009cd74c;
// GLOBAL: LEGOBATMAN 0x009cd758
extern i16 g_unk009cd758;
// GLOBAL: LEGOBATMAN 0x009cd760
extern i16 g_unk009cd760;
// GLOBAL: LEGOBATMAN 0x009cd768
extern i16 g_unk009cd768;
// GLOBAL: LEGOBATMAN 0x009cd770
extern i16 g_unk009cd770;
// GLOBAL: LEGOBATMAN 0x009cd790
extern i16 g_unk009cd790;
// GLOBAL: LEGOBATMAN 0x009cd7b8
extern i16 g_unk009cd7b8;
// GLOBAL: LEGOBATMAN 0x009cd7bc
extern i16 g_unk009cd7bc;
// GLOBAL: LEGOBATMAN 0x009cd7ec
extern i16 g_unk009cd7ec;
// GLOBAL: LEGOBATMAN 0x009cd870
extern i16 g_unk009cd870;
// GLOBAL: LEGOBATMAN 0x009cd878
extern i16 g_unk009cd878;
// GLOBAL: LEGOBATMAN 0x009cd8ac
extern i16 g_unk009cd8ac;
// GLOBAL: LEGOBATMAN 0x009cd8b0
extern i16 g_unk009cd8b0;
// GLOBAL: LEGOBATMAN 0x009cd8dc
extern i16 g_unk009cd8dc;
// GLOBAL: LEGOBATMAN 0x009cd904
extern i16 g_unk009cd904;
// GLOBAL: LEGOBATMAN 0x009cdaa8
extern i16 g_unk009cdaa8;
// GLOBAL: LEGOBATMAN 0x00a9473c
extern void *g_unk00a9473c;
// GLOBAL: LEGOBATMAN 0x00a9475c
extern i32 g_unk00a9475c;
// GLOBAL: LEGOBATMAN 0x00a957f8
extern char **TTab;
// GLOBAL: LEGOBATMAN 0x00a957fc
extern char *g_unk00a957fc;
// GLOBAL: LEGOBATMAN 0x00a95800
extern char *g_unk00a95800;
// GLOBAL: LEGOBATMAN 0x00a95804
extern char *g_unk00a95804;
// GLOBAL: LEGOBATMAN 0x00a95808
extern char *g_unk00a95808;
// GLOBAL: LEGOBATMAN 0x00a9580c
extern char *g_unk00a9580c;
// GLOBAL: LEGOBATMAN 0x00a95818
extern void *g_unk00a95818;
// GLOBAL: LEGOBATMAN 0x00a9581c
extern i16 *g_unk00a9581c;
// GLOBAL: LEGOBATMAN 0x00a95824
extern i16 *g_unk00a95824;
// GLOBAL: LEGOBATMAN 0x00a95828
extern void *g_unk00a95828;
// GLOBAL: LEGOBATMAN 0x00a9582c
extern i16 *g_unk00a9582c;
// GLOBAL: LEGOBATMAN 0x00a95830
extern i16 *g_unk00a95830;
// GLOBAL: LEGOBATMAN 0x00a95834
extern void *g_unk00a95834;
// GLOBAL: LEGOBATMAN 0x00a95838
extern i16 *g_unk00a95838;
// GLOBAL: LEGOBATMAN 0x00a9583c
extern void *g_unk00a9583c;
// GLOBAL: LEGOBATMAN 0x00a95840
extern i16 *g_unk00a95840;
// GLOBAL: LEGOBATMAN 0x00a95844
extern i16 *g_unk00a95844;
// GLOBAL: LEGOBATMAN 0x00a95848
extern i16 *g_unk00a95848;
// GLOBAL: LEGOBATMAN 0x00a9584c
extern i16 *g_unk00a9584c;
// GLOBAL: LEGOBATMAN 0x00a95850
extern i16 *g_unk00a95850;
// GLOBAL: LEGOBATMAN 0x00a95854
extern i16 *g_unk00a95854;
// GLOBAL: LEGOBATMAN 0x00a95858
extern i16 *g_unk00a95858;
// GLOBAL: LEGOBATMAN 0x00a9585c
extern i16 *g_unk00a9585c;
// GLOBAL: LEGOBATMAN 0x00a95860
extern i16 *g_unk00a95860;
// GLOBAL: LEGOBATMAN 0x00a95868
extern i16 *g_unk00a95868;
// GLOBAL: LEGOBATMAN 0x00a9586c
extern void *g_unk00a9586c;
// GLOBAL: LEGOBATMAN 0x00a95870
extern void *g_unk00a95870;
// GLOBAL: LEGOBATMAN 0x00a95874
extern void *g_unk00a95874;
// GLOBAL: LEGOBATMAN 0x00a95878
extern void *g_unk00a95878;
// GLOBAL: LEGOBATMAN 0x00a9587c
extern void *g_unk00a9587c;
// GLOBAL: LEGOBATMAN 0x00a95d88
extern void *g_unk00a95d88;
// GLOBAL: LEGOBATMAN 0x00a95d8c
extern void *g_unk00a95d8c;
// GLOBAL: LEGOBATMAN 0x00a95d90
extern void *g_unk00a95d90;
// GLOBAL: LEGOBATMAN 0x00a95d9c
extern void *g_unk00a95d9c;
// GLOBAL: LEGOBATMAN 0x00a95da0
extern void *g_unk00a95da0;
// GLOBAL: LEGOBATMAN 0x00a95da8
extern void *g_unk00a95da8;
// GLOBAL: LEGOBATMAN 0x00a96094
extern void *g_unk00a96094;
// GLOBAL: LEGOBATMAN 0x00a97bb4
extern void *g_unk00a97bb4;
// GLOBAL: LEGOBATMAN 0x00a97d28
extern i32 g_unk00a97d28;
// GLOBAL: LEGOBATMAN 0x00a97d48
extern void *g_unk00a97d48;
// GLOBAL: LEGOBATMAN 0x00a97d68
extern void *g_unk00a97d68;
// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;
// GLOBAL: LEGOBATMAN 0x00ab0580
extern void *MatrixReflection_CanOverrideFn;
// GLOBAL: LEGOBATMAN 0x00ab06d4
extern u32 g_unk00ab06d4;
// GLOBAL: LEGOBATMAN 0x00ab06e8
extern void *g_unk00ab06e8;
// GLOBAL: LEGOBATMAN 0x00ab08a0
extern void *g_unk00ab08a0;
// GLOBAL: LEGOBATMAN 0x00ab08a4
extern void *g_unk00ab08a4;
// GLOBAL: LEGOBATMAN 0x00ab08a8
extern void *g_unk00ab08a8;
// GLOBAL: LEGOBATMAN 0x00ab08d0
extern i32 g_unk00ab08d0;
// GLOBAL: LEGOBATMAN 0x00ab08d4
extern i32 g_unk00ab08d4;
// GLOBAL: LEGOBATMAN 0x00ab08d8
extern i32 g_unk00ab08d8;
// GLOBAL: LEGOBATMAN 0x00ab08dc
extern i32 g_unk00ab08dc;
// GLOBAL: LEGOBATMAN 0x00ab08e0
extern i32 g_unk00ab08e0;
// GLOBAL: LEGOBATMAN 0x00ab08e4
extern i32 g_unk00ab08e4;
// GLOBAL: LEGOBATMAN 0x00ab08e8
extern i32 g_unk00ab08e8;
// GLOBAL: LEGOBATMAN 0x00ab08ec
extern i32 g_unk00ab08ec;
// GLOBAL: LEGOBATMAN 0x00ab08f0
extern i32 g_unk00ab08f0;
// GLOBAL: LEGOBATMAN 0x00ab08f4
extern i32 g_unk00ab08f4;
// GLOBAL: LEGOBATMAN 0x00ab08f8
extern i32 g_unk00ab08f8;
// GLOBAL: LEGOBATMAN 0x00ab08fc
extern i32 g_unk00ab08fc;
// GLOBAL: LEGOBATMAN 0x00ab0900
extern i32 g_unk00ab0900;
// GLOBAL: LEGOBATMAN 0x00ab0904
extern i32 COMPLETIONPOINTS;
// GLOBAL: LEGOBATMAN 0x00ab0908
extern i32 g_unk00ab0908;
// GLOBAL: LEGOBATMAN 0x00ab090c
extern i32 g_unk00ab090c;
// GLOBAL: LEGOBATMAN 0x00ab0910
extern i32 g_unk00ab0910;
// GLOBAL: LEGOBATMAN 0x00ab0914
extern i32 g_unk00ab0914;
// GLOBAL: LEGOBATMAN 0x00ab0918
extern i32 g_unk00ab0918;
// GLOBAL: LEGOBATMAN 0x00ab091c
extern i32 EpisodeGoldBrickForSuperBonus;
// GLOBAL: LEGOBATMAN 0x00ab0920
extern i32 EpisodeGoldBrickForSuperStory;
// GLOBAL: LEGOBATMAN 0x00ab0924
extern i32 g_unk00ab0924;
// GLOBAL: LEGOBATMAN 0x00ab0928
extern i32 g_unk00ab0928;
// GLOBAL: LEGOBATMAN 0x00ab0930
extern i32 GOLDBRICKPOINTS;
// GLOBAL: LEGOBATMAN 0x00ab0948
extern void *PauseGame_ExtraCodeFn;
// GLOBAL: LEGOBATMAN 0x00ab0960
extern void *Game_100PercentFn;
// GLOBAL: LEGOBATMAN 0x00ab0964
extern void *Game_AllGoldBricksFn;
// GLOBAL: LEGOBATMAN 0x00ab3654
extern void *LastSafePosExtraFn;
// GLOBAL: LEGOBATMAN 0x00ab3990
extern i32 g_unk00ab3990;
// GLOBAL: LEGOBATMAN 0x00ab39a4
extern void *g_unk00ab39a4;
// GLOBAL: LEGOBATMAN 0x00ab39a8
extern void *Player_ClearContextFn;
// GLOBAL: LEGOBATMAN 0x00ab39ac
extern void *SetPlayerControlFn;
// GLOBAL: LEGOBATMAN 0x00ab39b8
extern void *Player_ToggleSubCharacterFn;
// GLOBAL: LEGOBATMAN 0x00ab39bc
extern void *Player_ToggledCharacterFn;
// GLOBAL: LEGOBATMAN 0x00abe178
extern void *g_unk00abe178;
// GLOBAL: LEGOBATMAN 0x00abe17c
extern void *g_unk00abe17c;
// GLOBAL: LEGOBATMAN 0x00abe184
extern i32 Grass_Available;
// GLOBAL: LEGOBATMAN 0x00abe208
extern void *GizBuildit_AutoBuildPosFn;
// GLOBAL: LEGOBATMAN 0x00abe20c
extern void *g_unk00abe20c;
// GLOBAL: LEGOBATMAN 0x00abe210
extern void *GizBuildIt_CanStartBuildingFn;
// GLOBAL: LEGOBATMAN 0x00abe214
extern void *g_unk00abe214;
// GLOBAL: LEGOBATMAN 0x00abe218
extern void *GizBuildIt_FinishFn;
// GLOBAL: LEGOBATMAN 0x00abe2bc
extern i16 POWERUP_TEXTID;
// GLOBAL: LEGOBATMAN 0x00abe2cc
extern i32 g_unk00abe2cc;
// GLOBAL: LEGOBATMAN 0x00abe2d8
extern void *g_unk00abe2d8;
// GLOBAL: LEGOBATMAN 0x00abe2dc
extern void *g_unk00abe2dc;
// GLOBAL: LEGOBATMAN 0x00abe2e0
extern void *g_unk00abe2e0;
// GLOBAL: LEGOBATMAN 0x00abe2e4
extern void *g_unk00abe2e4;
// GLOBAL: LEGOBATMAN 0x00abe2e8
extern void *g_unk00abe2e8;
// GLOBAL: LEGOBATMAN 0x00abe2ec
extern void *g_unk00abe2ec;
// GLOBAL: LEGOBATMAN 0x00abe2f0
extern f32 g_unk00abe2f0;
// GLOBAL: LEGOBATMAN 0x00ac6efc
extern void *g_unk00ac6efc;
// GLOBAL: LEGOBATMAN 0x00ac6f44
extern void *g_unk00ac6f44;
// GLOBAL: LEGOBATMAN 0x00ac738c
extern void *g_unk00ac738c;
// GLOBAL: LEGOBATMAN 0x00ac73a8
extern i32 g_unk00ac73a8;
// GLOBAL: LEGOBATMAN 0x00ac73ac
extern void *g_unk00ac73ac;
// GLOBAL: LEGOBATMAN 0x00ac73b0
extern void *g_unk00ac73b0;
// GLOBAL: LEGOBATMAN 0x00ac73b4
extern i32 g_unk00ac73b4;
// GLOBAL: LEGOBATMAN 0x00ac7444
extern f32 g_unk00ac7444;
// GLOBAL: LEGOBATMAN 0x00ac7448
extern f32 g_unk00ac7448;
// GLOBAL: LEGOBATMAN 0x00ac74f4
extern void *ClimbCheckFn;
// GLOBAL: LEGOBATMAN 0x00ac74f8
extern f32 g_unk00ac74f8;
// GLOBAL: LEGOBATMAN 0x00ac757c
extern void *g_unk00ac757c;
// GLOBAL: LEGOBATMAN 0x00ac9ff4
extern void *g_unk00ac9ff4;
// GLOBAL: LEGOBATMAN 0x00ac9ff8
extern void *g_unk00ac9ff8;
// GLOBAL: LEGOBATMAN 0x00ac9ffc
extern void *g_unk00ac9ffc;
// GLOBAL: LEGOBATMAN 0x00aca000
extern void *g_unk00aca000;
// GLOBAL: LEGOBATMAN 0x00aca004
extern void *g_unk00aca004;
// GLOBAL: LEGOBATMAN 0x00aca00c
extern void *g_unk00aca00c;
// GLOBAL: LEGOBATMAN 0x00aca010
extern void *g_unk00aca010;
// GLOBAL: LEGOBATMAN 0x00aca1f0
extern u32 g_unk00aca1f0;
// GLOBAL: LEGOBATMAN 0x00aca1f4
extern u32 g_unk00aca1f4;
// GLOBAL: LEGOBATMAN 0x00aca1f8
extern u32 g_unk00aca1f8;
// GLOBAL: LEGOBATMAN 0x00aca1fc
extern void *g_unk00aca1fc;
// GLOBAL: LEGOBATMAN 0x00aca560
extern i32 AREACOUNT;
// GLOBAL: LEGOBATMAN 0x00aca78c
extern void *g_unk00aca78c;
// GLOBAL: LEGOBATMAN 0x00aca8a4
extern i32 LEVELCOUNT;
// GLOBAL: LEGOBATMAN 0x00aca904
extern i32 g_unk00aca904;
// GLOBAL: LEGOBATMAN 0x00aca908
extern i32 g_unk00aca908;
// GLOBAL: LEGOBATMAN 0x00aca90c
extern void *g_unk00aca90c;
// GLOBAL: LEGOBATMAN 0x00acb084
extern void *g_unk00acb084;
// GLOBAL: LEGOBATMAN 0x00acb6c4
extern void *g_unk00acb6c4;
// GLOBAL: LEGOBATMAN 0x00acb6d0
extern i16 **g_unk00acb6d0;
// GLOBAL: LEGOBATMAN 0x00acb6d4
extern i16 **g_unk00acb6d4;
// GLOBAL: LEGOBATMAN 0x00acb7e0
extern i32 g_unk00acb7e0;
// GLOBAL: LEGOBATMAN 0x00acb7f0
extern char *g_unk00acb7f0;
// GLOBAL: LEGOBATMAN 0x00acb808
extern void *g_unk00acb808;
// GLOBAL: LEGOBATMAN 0x00acd770
extern void *g_unk00acd770;
// GLOBAL: LEGOBATMAN 0x00acd810
extern i32 g_unk00acd810;
// GLOBAL: LEGOBATMAN 0x00acd814
extern u32 g_unk00acd814;
// GLOBAL: LEGOBATMAN 0x00acd9ac
extern void *g_unk00acd9ac;
// GLOBAL: LEGOBATMAN 0x00acd9b0
extern void *g_unk00acd9b0;
// GLOBAL: LEGOBATMAN 0x00acd9b4
extern void *g_unk00acd9b4;
// GLOBAL: LEGOBATMAN 0x00acd9c0
extern void *g_unk00acd9c0;
// GLOBAL: LEGOBATMAN 0x00acd9cc
extern i32 g_unk00acd9cc;
// GLOBAL: LEGOBATMAN 0x00ace074
extern void *g_unk00ace074;
// GLOBAL: LEGOBATMAN 0x00ace078
extern void *g_unk00ace078;
// GLOBAL: LEGOBATMAN 0x00ace084
extern void *g_unk00ace084;
// GLOBAL: LEGOBATMAN 0x00ace088
extern void *g_unk00ace088;
// GLOBAL: LEGOBATMAN 0x00ace090
extern void *g_unk00ace090;
// GLOBAL: LEGOBATMAN 0x00ace094
extern i32 g_unk00ace094;
// GLOBAL: LEGOBATMAN 0x00ace098
extern i32 g_unk00ace098;
// GLOBAL: LEGOBATMAN 0x00ace0a4
extern void *g_unk00ace0a4;
// GLOBAL: LEGOBATMAN 0x00ace0ac
extern i32 g_unk00ace0ac;
// GLOBAL: LEGOBATMAN 0x00ace0b0
extern i32 g_unk00ace0b0;
// GLOBAL: LEGOBATMAN 0x00ad0bc0
extern void *g_unk00ad0bc0;
// GLOBAL: LEGOBATMAN 0x00ad0bf8
extern i32 g_unk00ad0bf8;
// GLOBAL: LEGOBATMAN 0x00ad0c00
extern void *g_unk00ad0c00;
// GLOBAL: LEGOBATMAN 0x00ad0c04
extern f32 g_unk00ad0c04;
// GLOBAL: LEGOBATMAN 0x00ad0c08
extern f32 g_unk00ad0c08;
// GLOBAL: LEGOBATMAN 0x00ad10a0
extern void *CanSuperCarryFn;
// GLOBAL: LEGOBATMAN 0x00ad10ac
extern i32 g_unk00ad10ac;
// GLOBAL: LEGOBATMAN 0x00ad10b0
extern i32 g_unk00ad10b0;
// GLOBAL: LEGOBATMAN 0x00ad10b4
extern i32 g_unk00ad10b4;
// GLOBAL: LEGOBATMAN 0x00ad117c
extern i16 *g_unk00ad117c;
// GLOBAL: LEGOBATMAN 0x00ad11c4
extern i32 g_unk00ad11c4;
// GLOBAL: LEGOBATMAN 0x00ad1d58
extern void *g_unk00ad1d58;
// GLOBAL: LEGOBATMAN 0x00ad1dc0
extern void *g_unk00ad1dc0;
// GLOBAL: LEGOBATMAN 0x00ad1dc4
extern void *g_unk00ad1dc4;
// GLOBAL: LEGOBATMAN 0x00ad39dc
extern void *g_unk00ad39dc;
// GLOBAL: LEGOBATMAN 0x00937928
extern char g_unk00937928[];
// GLOBAL: LEGOBATMAN 0x0093faa8
extern char g_unk0093faa8[];
// GLOBAL: LEGOBATMAN 0x009ca9a0
extern char g_unk009ca9a0[];
// GLOBAL: LEGOBATMAN 0x00937608
extern char g_unk00937608[];
// GLOBAL: LEGOBATMAN 0x009373cc
extern char g_unk009373cc[];
// GLOBAL: LEGOBATMAN 0x0093ea80
extern HUBAREAINFO g_unk0093ea80;
// GLOBAL: LEGOBATMAN 0x0093f2c0
extern HUBEPISODEINFO g_unk0093f2c0;
// GLOBAL: LEGOBATMAN 0x009375c0
extern SHARDSYS_s g_unk009375c0;
// GLOBAL: LEGOBATMAN 0x009450e4
extern TRANSFORM_TYPE_s g_unk009450e4[];
// GLOBAL: LEGOBATMAN 0x00944fd4
extern TORPEDO_TYPE_s g_unk00944fd4[];

// from saga-pc legogame/game.cpp
// FUNCTION: LEGOBATMAN 0x004375e0
void InitGameAfterConfig(void) {
  i32 area_index;
  i32 i;
  // points per kind of award, see batman/unk_00431950.cpp
  g_unk00ab08d0 = 1;
  g_unk00ab08d8 = 3;
  g_unk00ab08dc = 1;
  g_unk00ab08e0 = 6;
  g_unk00ab08e8 = 2;
  g_unk00ab08ec = 2;
  g_unk00ab08f0 = 1;
  g_unk00ab08f4 = 2;
  g_unk00ab08f8 = 1;
  g_unk00ab08fc = 1;
  g_unk00ab0900 = 1;
  Unk_004e59a0(g_unk00937928);
  for (i = 0; i < g_unk00ad11c4; i++) {
    COMPLETIONPOINTS += g_unk00ab08d4;
    CompletionPointInfo[0] += g_unk00ab08d4;
    if (EpisodeGoldBrickForSuperStory != 0) {
      GOLDBRICKPOINTS++;
    }
  }

  AREADATA *area = ADataList;
  for (i = 0; i < AREACOUNT; i++, area++) {
    area->episode_index = (u8)FindEpisodeOfLevel(i, &area_index);
    area->area_index = (u8)area_index;
    if ((area->flags & 0x62) != 0 || (area->flags & 0x2000) != 0) {
      continue;
    }
    if ((area->flags & 0x100) != 0) {
      COMPLETIONPOINTS += g_unk00ab08d8;
      CompletionPointInfo[1] += g_unk00ab08d8;
      if (EpisodeGoldBrickForSuperBonus != 0) {
        GOLDBRICKPOINTS++;
      }
    } else if ((area->flags & 4) != 0) {
      COMPLETIONPOINTS += g_unk00ab08dc;
      CompletionPointInfo[1] += g_unk00ab08dc;
      if (g_unk00ab0928 != 0) {
        GOLDBRICKPOINTS++;
      }
    } else {
      COMPLETIONPOINTS += g_unk00ab08e0;
      CompletionPointInfo[1] += g_unk00ab08e0;
      if (g_unk00ab0910 != 0 && (area->flags & 0x800) == 0) {
        GOLDBRICKPOINTS++;
      }
      if ((ADataList[i].flags & 0x10) != 0) {
        COMPLETIONPOINTS += g_unk00ab08e8;
        CompletionPointInfo[1] += g_unk00ab08e8;
        if (g_unk00ab0914 != 0) {
          GOLDBRICKPOINTS++;
        }
        COMPLETIONPOINTS += g_unk00ab08ec;
        CompletionPointInfo[1] += g_unk00ab08ec;
        if (g_unk00ab0918 != 0) {
          GOLDBRICKPOINTS++;
        }
        if (g_unk00ab090c != 0) {
          COMPLETIONPOINTS += g_unk00ab08ec;
          CompletionPointInfo[1] += g_unk00ab08ec;
          if (g_unk00ab0918 != 0) {
            GOLDBRICKPOINTS++;
          }
        }
        COMPLETIONPOINTS += g_unk00ab08f0 + g_unk00ab08e4;
        CompletionPointInfo[1] += g_unk00ab08f0 + g_unk00ab08e4;
        if (g_unk00ab0924 != 0) {
          GOLDBRICKPOINTS++;
        }
      }
    }
  }

  LEVELDATA *level = LDataList;
  for (i = 0; i < LEVELCOUNT; i++, level++) {
    if (level->title_text_id == -1) {
      level->title_text_id = tUNKNOWN;
    }
    level->area_index = -1;
    level->area_level_index = 0xff;
    for (area_index = 0; level->area_index == -1 && area_index < AREACOUNT;
         area_index++) {
      for (i32 child = 0;
           level->area_index == -1 && child < ADataList[area_index].level_count;
           child++) {
        if (ADataList[area_index].levels[child] == i) {
          level->area_index = (i8)area_index;
          level->area_level_index = (u8)child;
        }
      }
    }
    if (level->area_index != -1) {
      level->episode = ADataList[level->area_index].episode_index;
      if ((ADataList[level->area_index].flags & 1) != 0) {
        level->reflection_range = 50;
        level->raycast_step = 20;
      }
    }
    if (level->area_index != -1 && level->episode != -1 &&
        (ADataList[level->area_index].flags & 0x106) == 0 &&
        (level->flags & 0x4e0) == 0) {
      level->flags |= 0x2000;
    }
  }

  // Batman's settings for the shared game code: callbacks, and the ids of its
  // actions, contexts, objects and texts. VC8 moves the stores of a constant it
  // keeps in a register, so the order here is only nearly the original's.
  Unk_SetPair_0060d0f0((i32)g_unk0093faa8, (i32)g_unk009ca9a0);
  FUN_005fc400(&things_buffer, things_buffer_end);
  Unk_InitItemTable(g_unk00937608, 10);
  g_unk009376c2 = g_unk009363d4;
  g_unk00966470 = 2;
  Collection_Configure("chars\\collection.txt", &things_buffer,
                       &things_buffer_end);
  COMPLETIONPOINTS += g_unk00ad0bf8 * g_unk00ab08d0;
  CompletionPointInfo[2] += g_unk00ad0bf8 * g_unk00ab08d0;
  g_unk00acb6d0 = g_unk00937bbc;
  g_unk00acb6d4 = g_unk009c5a18;
  g_unk00a97d28 = 1;
  g_unk00965840 = 1;
  g_unk0096583c = 1;
  g_unk00a96094 = (void *)FUN_00434040;
  g_unk00a9475c = 1;
  SurfaceMaskOn(&g_unk009623b4);
  FUN_005f8b20(&g_unk00aca1f0);
  FUN_005f8b20(&g_unk00aca1f4);
  FUN_005f8b20(&g_unk00aca1f8);
  g_unk00ad0c04 = 0.0076f;
  g_unk00ad0c08 = 0.0305f;
  g_unk00a95d90 = (void *)FUN_00432e50;
  g_unk00ac74f8 = 0.3895f;
  g_unk009c5ff0 = (void *)Unk_005d7750;
  g_unk00961228 = 2;
  PUNCHGAP = 0.3f;
  g_unk00960da4 = 0x1a4;
  g_unk00962178 = 0;
  g_unk00965608 = 0.5f;
  g_unk00ad0bc0 = (void *)FUN_004b8610;
  g_unk00960cd0 = (void *)FUN_00432860;
  g_unk00abe178 = (void *)CreditsGetUnk004ab9e0;
  g_unk00abe17c = (void *)FUN_004aba20;
  g_unk00962520 = 0xe;
  g_unk00abe2cc = 1;
  g_unk00a9473c = (void *)SeekValF;
  g_unk00ad1dc0 = (void *)FUN_004340d0;
  ClimbDefault = 1;
  ClimbAlt = 0;
  g_unk009618b0 = 6;
  g_unk009618b4 = 7;
  g_unk009618b8 = 9;
  g_unk009618bc = 0xe;
  g_unk009618c0 = 0xa;
  g_unk009618c4 = 0x15;
  g_unk009618c8 = 0x12;
  g_unk009618cc = 0x13;
  LEGOACT_FALL = 5;
  g_unk009618d4 = 0x59;
  g_unk009618d8 = 0xb4;
  g_unk009618dc = 0x41;
  g_unk009618e0 = 0x94;
  g_unk009618e4 = 0x51;
  g_unk009618e8 = 0x5b;
  g_unk009618ec = 0x5a;
  g_unk009618f0 = 0x5c;
  g_unk009618f4 = 0xdb;
  g_unk009618f8 = 0x120;
  g_unk009618fc = 0x9d;
  g_unk00961900 = 0x9e;
  g_unk00961904 = 0x9f;
  g_unk00961908 = 0x91;
  g_unk0096190c = 0x92;
  g_unk00961910 = 0x87;
  g_unk00961914 = 0xce;
  g_unk00961918 = 0xcf;
  g_unk0096191c = 0xd0;
  g_unk00961920 = 0xd1;
  g_unk00961924 = 0x8a;
  g_unk00961928 = 0x8b;
  g_unk0096192c = 0x8c;
  g_unk00961930 = 0x52;
  g_unk00961934 = 0xae;
  g_unk00961938 = 0xaf;
  g_unk0096193c = 0xb0;
  g_unk00961940 = 0xb1;
  g_unk00961944 = 0x5f;
  g_unk00961948 = 0xe1;
  g_unk00961ac4 = 0x112;
  g_unk0096194c = 0xc;
  g_unk00961950 = 0xd;
  g_unk00961954 = 0x77;
  g_unk00961958 = 0xa1;
  g_unk0096195c = 0xbb;
  g_unk00961960 = 0xbc;
  g_unk00961964 = 0xbd;
  g_unk00961968 = 0xbe;
  g_unk0096196c = 0x128;
  g_unk00961970 = 0x152;
  g_unk00961974 = 0x160;
  g_unk00961978 = 0x93;
  g_unk0096197c = 0xa3;
  LEGOACT_SUPERCARRY_IDLE = 0xa4;
  LEGOACT_SUPERCARRY_WALK = 0xa5;
  LEGOACT_SUPERCARRY_THROW = 0xa6;
  LEGOACT_SUPERCARRY_PUTDOWN = 0xd6;
  LEGOACT_SUPERCARRY_BASH = 0xd7;
  LEGOACT_SUPERCARRY_JUMP = 0xd8;
  LEGOACT_SUPERCARRY_LAND = 0xd9;
  g_unk0096199c = 0x11f;
  LEGOACT_SUPERCARRY_FALLLAND = 0xda;
  g_unk00961b0c = 0x151;
  ClimbOverride = 0xc6;
  g_unk009619a8 = 0x179;
  g_unk009619ac = 0x181;
  g_unk009619b0 = 0x189;
  g_unk009619b4 = 0x1f;
  g_unk009619b8 = 0x20;
  g_unk009619bc = 0x21;
  g_unk009619c0 = 0x22;
  g_unk009619c4 = 0xb5;
  g_unk009619c8 = 0xb6;
  g_unk009619cc = 0xb7;
  g_unk009619d0 = 0x57;
  g_unk009619d4 = 0x78;
  g_unk009619d8 = 0x79;
  g_unk009619dc = 0x7a;
  g_unk009619e0 = 0x7b;
  g_unk009619e4 = 0x2a;
  g_unk009619e8 = 0x11c;
  g_unk009619ec = 0xdc;
  g_unk00961a40 = 0x10a;
  g_unk00961a44 = 0x5d;
  g_unk00961a48 = 0x1e;
  g_unk00961a4c = 0x68;
  g_unk00961a50 = 0x67;
  g_unk00961a54 = 1;
  g_unk00961a58 = 0xf;
  g_unk00961a5c = 0x66;
  g_unk00961a60 = 0x121;
  g_unk00961a7c = 0x8f;
  g_unk00961a80 = 0x88;
  g_unk00961a84 = 0x89;
  g_unk00961a88 = 6;
  g_unk00961a8c = 0x8d;
  g_unk00961a90 = 0x66;
  g_unk00961a94 = 0x8e;
  g_unk00961a98 = 0xdf;
  g_unk00961a9c = 0x119;
  g_unk00961aa0 = 0x122;
  g_unk00961aa4 = 0x10;
  g_unk00961aa8 = 0x11;
  g_unk00961ac0 = 0x11b;
  g_unk00961ac8 = 0x11d;
  g_unk00961acc = 0x11e;
  g_unk00961ad0 = 0x85;
  g_unk00961ad4 = 0x6a;
  g_unk00961ad8 = 0x10d;
  g_unk009618ac = 3;
  g_unk00961adc = 3;
  g_unk00961ae0 = 0xad;
  g_unk00961ae4 = 0x113;
  g_unk00961ae8 = 0x114;
  g_unk00961aec = 0x166;
  g_unk00961af0 = 0x167;
  g_unk00961af4 = 0x168;
  g_unk00961af8 = 0x169;
  g_unk00961afc = 0x16a;
  g_unk00961b00 = 0x16b;
  g_unk00961b04 = 1;
  g_unk00961b08 = 0xf;
  g_unk00961b10 = 0x9c;
  g_unk00961b14 = 0x153;
  g_unk00961b18 = 0x15c;
  g_unk00961b1c = 0x162;
  g_unk009619f4 = 0x19e;
  g_unk009619fc = 0x19f;
  g_unk00961a04 = 0x1a0;
  g_unk00960474 = 0x11;
  g_unk00960478 = 0x4f;
  g_unk0096047c = 0xc;
  g_unk00960480 = 0x18;
  g_unk00960484 = 0x23;
  g_unk00960488 = 0x2b;
  g_unk0096048c = 0x5b;
  g_unk00960490 = 0x55;
  g_unk00960494 = 0x43;
  g_unk00960538 = 0x65;
  g_unk00960498 = 0x4e;
  g_unk0096049c = 0;
  g_unk009604a0 = 0x1f;
  g_unk009604a4 = 0x45;
  g_unk009604a8 = 5;
  g_unk009604ac = 0x26;
  g_unk009604b0 = 0x27;
  g_unk009604b4 = 0x28;
  g_unk009604b8 = 0x78;
  g_unk009604bc = 0x59;
  g_unk009604c0 = 0x3b;
  g_unk009604c4 = 0x3c;
  g_unk009604c8 = 0x2d;
  g_unk009604cc = 0x64;
  LEGOCONTEXT_WEAPONIN = 6;
  LEGOCONTEXT_WEAPONOUT = 7;
  g_unk009604d8 = 0x20;
  g_unk009604dc = 0x57;
  g_unk009604e0 = 0x46;
  g_unk009604e4 = 0x6b;
  g_unk009604e8 = 0x6c;
  g_unk009604ec = 0x44;
  g_unk009604f0 = 0x6e;
  g_unk009604f4 = 0x6f;
  g_unk009604f8 = 0x33;
  LEGOCONTEXT_SUPERCARRY = 0x58;
  g_unk00960500 = 0;
  g_unk00960504 = 1;
  g_unk00960508 = 2;
  g_unk0096050c = 3;
  g_unk00960510 = 4;
  g_unk00960514 = 0xd;
  g_unk00960518 = 0xe;
  g_unk0096051c = 0x19;
  g_unk00960520 = 0x29;
  g_unk00960524 = 0x39;
  LEGOCONTEXT_SPECIALMOVE = 0x74;
  LEGOCONTEXT_SPECIALMOVE2 = 0x30;
  g_unk00960530 = 0x3e;
  g_unk00960534 = 0x62;
  g_unk0096053c = 0x63;
  g_unk00960540 = 0x4a;
  g_unk00960544 = 0xf;
  g_unk0096054c = 0x2f;
  g_unk00960550 = 0x66;
  g_unk00960554 = 0x67;
  LEGOCONTEXT_TECHNO = 0x51;
  g_unk0096055c = 0x47;
  g_unk00960560 = 0x35;
  g_unk00960568 = 0x48;
  g_unk0096056c = 0x49;
  g_unk00960570 = 0x7a;
  g_unk00960564 = 0x69;
  g_unk00960574 = 0x4b;
  g_unk00960578 = 0x1e;
  g_unk0096057c = 0x31;
  g_unk00960580 = 0x32;
  g_unk00960584b = 0x6d;
  g_unk00960588 = 0x70;
  g_unk0096058c = 0x17;
  g_unk00960590 = 0x3d;
  g_unk00960594 = 0x72;
  g_unk00960598 = 0x5a;
  g_unk0096059c = 0x5c;
  g_unk009605a0 = 0x61;
  g_unk009605a4 = 0x75;
  g_unk009605a8 = 0x36;
  g_unk009605ac = 0x2a;
  g_unk009605b0 = 0x76;
  g_unk009605b4 = 0x52;
  g_unk009605b8 = 0x77;
  g_unk009605bc = 0x6a;
  g_unk009605c0 = 0x73;
  g_unk009652d4 = 2;
  g_unk009652d8 = 3;
  g_unk009652dc = 5;
  g_unk00963084 = 0;
  g_unk00963088 = 1;
  g_unk0096308c = 2;
  g_unk009630cc = 0xd;
  g_unk00963094 = 0x14;
  g_unk009630a4 = 0xb;
  g_unk009630b4 = 0x12;
  g_unk009630b8 = 0x11;
  g_unk009630bc = 0x10;
  g_unk009630c0 = 0xa;
  g_unk0095f628 = 4;
  g_unk0095f62c = 2;
  g_unk009631a8 = 0x86;
  g_unk009631ac = 0x84;
  g_unk009631b0 = 0x85;
  g_unk009631b4 = 0x81;
  g_unk009631b8 = 0x82;
  g_unk009631bc = 0xb1;
  g_unk009631c0 = 0xad;
  g_unk009631c4 = 0xae;
  g_unk009631c8 = 0xaf;
  g_unk009631cc = 0xb0;
  g_unk009631d0 = 0x92;
  g_unk009631d4 = 0x9a;
  g_unk009631d8 = 0xa2;
  g_unk009631dc = 0xbc;
  g_unk00ab06d4 = 4;
  g_unk00963190 = 5;
  PlayerStartSplineIndex = 0;
  g_unk00a957fc = g_unk00936e6c[0];
  g_unk00a95800 = g_unk00936e6c[1];
  g_unk00a95804 = g_unk00936e6c[2];
  g_unk00a95808 = g_unk00936e6c[3];
  g_unk00a9580c = g_unk00936e6c[4];
  g_unk009665f0 = 6;
  g_unk009665f4 = 7;
  g_unk009665f8 = 8;
  g_unk0096661c = 0x33;
  g_unk009665fc = 0x29;
  g_unk00966600 = 0x2a;
  g_unk00966604 = 0x2b;
  g_unk00966608 = 0x2c;
  g_unk0096660c = 0x2d;
  g_unk00966610 = 0x2e;
  g_unk00966614 = 0x2f;
  g_unk00966618 = 0x16;
  g_unk00966620 = 0x36;
  g_unk00966624 = 0x63;
  g_unk00966630 = 0x55;
  g_unk00966634 = 0x56;
  g_unk00966638 = 0x64;
  g_unk0096663c = 0x57;
  g_unk00966640 = 0x58;
  g_unk00966644 = 0x24;
  g_unk00966650 = 0x62;
  g_unk00966648 = 0x67;
  g_unk0096664c = 0x68;
  g_unk00966654 = 0x69;
  g_unk00966658 = 0x6a;
  g_unk0096665c = 0x6b;
  g_unk00966628 = 0x65;
  g_unk0096662c = 0x66;
  g_unk00960a2c[0] = 0x29;
  g_unk00960a2c[1] = 0x2a;
  g_unk00960a2c[2] = 0x2b;
  g_unk00960a2c[3] = 0x2c;
  g_unk00960a2c[4] = 0x2d;
  g_unk00960a2c[5] = 0x2e;
  g_unk00960a2c[6] = 0x2f;
  GizSpinnerGDeb_Fail[0] = 0x33;
  GizSpinnerGDeb_Fail[1] = 0;
  GizSpinnerGDeb_Fail[2] = 0x34;
  g_unk00a97bb4 = (void *)FUN_00434000;
  g_unk00acb084 = (void *)FUN_004321c0;
  g_unk00ac73ac = (void *)FUN_00500480;
  g_unk00ac738c = (void *)FUN_004372c0;
  g_unk009c582c = 1;
  g_unk00acb808 = (void *)FUN_004332f0;
  if (g_unk00936e34 != 0) {
    g_unk00ab06e8 = (void *)FUN_004321d0;
  }
  g_unk00962c44 = 3.0f;
  g_unk00acd810 = 1;
  ClimbCheckFn = (void *)FUN_00432200;
  g_unk00965964 = -0.45f;
  g_unk00ad1d58 = (void *)FUN_00432230;
  g_unk00965968 = -0.45f;
  CanSuperCarryFn = (void *)FUN_00432280;
  g_unk00aca78c = (void *)FUN_00432290;
  g_unk00abe2ec = (void *)FUN_004322d0;
  g_unk00ac757c = (void *)FUN_00432310;
  g_unk00ace090 = (void *)FUN_00432330;
  Player_ClearContextFn = (void *)GameObject_Release_00432420;
  SetPlayerControlFn = (void *)FUN_00432780;
  g_unk00962ec8 = 0;
  g_unk00962ecc = 1;
  g_unk00aca004 = (void *)FUN_004e2810;
  g_unk00ac9ff4 = (void *)FUN_004e29d0;
  g_unk00ac9ff8 = (void *)FUN_005f8a10;
  g_unk00ac9ffc = (void *)FUN_004e2b10;
  g_unk00aca000 = (void *)FUN_004e3060;
  g_unk00aca00c = (void *)Unk_ReturnZero_004e3370;
  g_unk00aca010 = (void *)FUN_004e3380;
  g_unk00967808 = (void *)FUN_00433880;
  LEGOTHINGSSCENE_TER_SPINBASE = 0;
  LEGOTHINGSSCENE_TER_SPINARM = 1;
  g_unk0096004c = 9;
  GizBuildit_AutoBuildPosFn = (void *)FUN_004327a0;
  g_unk00abe20c = (void *)Attracto_SetBuildItStepTime;
  g_unk00abe214 = (void *)FUN_00432810;
  g_unk00ace084 = (void *)FUN_00432840;
  g_unk00ace088 = (void *)FUN_00432850;
  g_unk009631e0 = 0xb6;
  g_unk009631e4 = 0xb6;
  g_unk009631e8 = 0xb7;
  g_unk009631ec = 0x2c;
  g_unk009631f4 = 0xd;
  g_unk009631f8 = 0xe;
  g_unk009631fc = 0xf;
  g_unk00963200[0] = 0x10;
  g_unk00963200[1] = 0x11;
  g_unk00963200[2] = 0x12;
  g_unk00963200[3] = 0x13;
  g_unk00963200[4] = 0x14;
  g_unk00963200[5] = 0x15;
  g_unk00963200[6] = 0x16;
  g_unk00963200[7] = 0x17;
  g_unk00963200[8] = 0x18;
  g_unk00963224 = 0x19;
  g_unk00963228 = 0x1a;
  g_unk0096322c = 0x1b;
  g_unk00963234 = 0x55;
  g_unk00abe2e8 = (void *)Unk_GetDefaultSfx;
  g_unk00ab39a4 = (void *)FUN_004323f0;
  Grass_Available = 1;
  PauseGame_ExtraCodeFn = (void *)FUN_00432ea0;
  g_unk00acb6c4 = (void *)Hub_PanelBusy;
  GizBuildIt_CanStartBuildingFn = (void *)FUN_00432f70;
  GizBuildIt_FinishFn = (void *)FUN_004374e0;
  g_unk00acd770 = (void *)FUN_00433110;
  g_unk00a97d48 = (void *)FUN_00432ff0;
  Game_100PercentFn = (void *)FUN_004375c0;
  Game_AllGoldBricksFn = (void *)FUN_00433120;
  LastSafePosExtraFn = (void *)FUN_00433130;
  g_unk00a95da0 = (void *)FUN_00433150;
  g_unk00a97d68 = (void *)FUN_004332c0;
  g_unk00abe2e4 = (void *)FUN_004332d0;
  g_unk00ac73b0 = (void *)FUN_00433570;
  g_unk00acd9cc = 0xf4240;
  MatrixReflection_CanOverrideFn = (void *)FUN_004332e0;
  g_unk00abe2d8 = (void *)FUN_00433300;
  g_unk00aca1fc = (void *)FUN_00433310;
  g_unk00ac6f44 = (void *)FUN_00433420;
  Arcade_TextCrawlID = 0x1f1;
  Arcade_TextCrawlParagraphs = 2;
  g_unk00acd9c0 = (void *)FUN_00433460;
  g_unk009631f0 = 0x96;
  g_unk00ad0c00 = (void *)FUN_004334d0;
  g_unk00ac6efc = (void *)FUN_004335a0;
  g_unk00abe2dc = (void *)FUN_004335d0;
  g_unk00abe2e0 = (void *)FUN_004335e0;
  g_unk00ad117c = &g_unk009cd7ec;
  ZipUp_State = &g_unk009375cc;
  g_unk00ad1dc4 = (void *)FUN_00433850;
  g_unk00a95da8 = (void *)FUN_00433c40;
  LoadGameAudioSfx("audio\\sfx.txt", (i32)FUN_00433de0, (i32)FUN_00433df0);
  Player_ToggleSubCharacterFn = (void *)FUN_004329d0;
  Player_ToggledCharacterFn = (void *)FUN_00432c60;
  g_unk00960674 = 8;
  g_unk00960678 = 0xc;
  g_unk00ab3990 = 1;
  g_unk00ace0a4 = (void *)AnimSfxPlay_00432df0;
  g_unk00ace098 = 1;
  g_unk00ace0ac = 1;
  g_unk00ace0b0 = 1;
  g_unk00aca90c = &g_unk00937d84;
  g_unk00aca908 = 1;
  FUN_005a64b0(g_unk009373cc);
  HubAreaInfo_Set(&g_unk0093ea80);
  HubEpisodeInfo_Set(&g_unk0093f2c0);
  g_unk009cb0b0 = 1;
  g_unk009cb0ac = 1;
  g_unk00ad10ac = 1;
  g_unk00ad10b0 = 0;
  g_unk00ad10b4 = 0;
  ShardSys_Init(&g_unk009375c0);
  g_unk00ac7444 = 2.0f;
  g_unk00ac7448 = 2.0f;
  g_unk00965064 = 0.75f;
  g_unk00965068 = 1.5f;
  g_unk0096506c = 1.75f;
  g_unk00abe2f0 = 0.1f;
  g_unk00966a78 = &g_unk00937604;
  g_unk00960be4 = 0.5f;
  g_unk00acd814 = g_unk0095f728;
  POWERUP_TEXTID = g_unk009cdaa8;
  g_unk00ac73b4 = 1;
  HudScoreScale = (f32)(HudScoreScale * 1.1999999284744263);
  g_unk00965308 = (f32)(g_unk00965308 * 1.1999999284744263);
  g_unk00965314 = 0.0f;
  DetonatorSys_Init(12, 0x26, 0x27, 0x28, 0, &things_buffer, things_buffer_end);
  DetonatorSys_RegisterCallbacks(FUN_0050a950);

  nuvec_s offset;
  DETONATORTYPE type;
  offset.z = 0.0f;
  offset.x = 0.0f;
  offset.y = 0.15f;
  type.u08 = 0;
  type.f00 = 10.0f;
  type.f04 = 0.0f;
  type.u0a = 0xd3;
  type.light = 0xd6;
  type.u0e = 0xd5;
  type.v10 = offset;
  type.u2a = -1;
  type.u28 = -1;
  type.name[0] = 0;
  type.u1e = 0x84;
  type.u24 = -1;
  type.u20 = -1;
  type.u22 = 0x85;
  type.u26 = 0x86;
  type.callback = NULL;
  DetonatorSys_RegisterType(&type);

  type.f00 = 15.0f;
  type.f04 = 1.0f;
  type.u08 = 0xf;
  type.u0e = -1;
  type.light = -1;
  type.u0a = -1;
  type.v10 = v000;
  type.u28 = g_unk00936408;
  type.u2a = 3;
  NuStrCpy(type.name, "PengDetonator");
  type.u1e = 0x87;
  type.u20 = 0x87;
  type.u22 = -1;
  type.u24 = 0x88;
  type.u26 = 0x86;
  type.callback = (void *)FUN_0050bc50;
  DetonatorSys_RegisterType(&type);

  type.f00 = 5.0f;
  type.f04 = 0.0f;
  type.u08 = 1;
  type.u0e = -1;
  type.light = -1;
  type.u0a = -1;
  type.v10 = v000;
  type.u28 = -1;
  type.u2a = 1;
  NuStrCpy(type.name, "TechDecoy");
  type.u26 = -1;
  type.u24 = -1;
  type.u22 = -1;
  type.u20 = -1;
  type.u1e = -1;
  type.callback = NULL;
  DetonatorSys_RegisterType(&type);

  g_unk00965488 = 1.75f;
  g_unk0096548c = 0.25f;
  g_unk00ace078 = (void *)FUN_004334c0;
  g_unk00ace074 = (void *)FUN_00433e00;
  g_unk00ab08a0 = (void *)FUN_0040f1e0;
  g_unk00ab08a4 = (void *)FUN_0040e790;
  g_unk00ab08a8 = (void *)Unk_0040f840;
  g_unk00aca904 = 1;
  RegisterTransformTypes(g_unk009450e4, 2);
  RegisterTorpedoTypes(g_unk00944fd4, 4);
  g_unk00a9585c = &g_unk009cd6ec;
  g_unk00a95860 = &g_unk009cd6f0;
  if (g_unk009cd6f8 != 0 && g_unk009cd6f8 != tUNKNOWN) {
    g_unk00acb7f0 = TTab[g_unk009cd6f8];
  }
  g_unk00965614 = 2.0f;
  g_unk00acb7e0 = 1;
  g_unk00ace094 = 1;
  g_unk00960e04 = 0x1a9;
  g_unk009cceb0 = 1;
  g_unk009cceb4 = 1;
  g_unk00960a28 = 7;
  NuStrCpy(g_unk00963c98, "stuff\\icons\\batman_icons_all.gsc");
  g_unk0095fc20 = 2;
  g_unk00a95d9c = (void *)NearbyPlayerCheck_00432eb0;
  Unk009cb0ec = 1;
  g_unk009638ac = (void *)FUN_00433f50;
  g_unk00a95d88 = (void *)FUN_00433870;
  g_unk00a95d8c = (void *)FUN_00433860;
  g_unk009363ac = &g_unk00936eb0;
  g_unk009c34f8 = 1;
  g_unk00ac73a8 = 1;
  g_unk00ad39dc = (void *)FUN_004159b0;
  for (i = 0; i < CheatSystem->count; i++) {
    if ((CheatSystem->entries[i].cheat->flags & 0x1000000) == 0) {
      COMPLETIONPOINTS += g_unk00ab08f8;
      CompletionPointInfo[4] += g_unk00ab08f8;
    }
  }
  for (i = 0; i < g_unk00ab0908; i++) {
    COMPLETIONPOINTS += g_unk00ab0900;
    CompletionPointInfo[6] += g_unk00ab0900;
    GOLDBRICKPOINTS++;
  }
  g_unk00a95818 = &tNULL;
  g_unk00a9581c = &tUNKNOWN;
  g_unk00a95824 = &g_unk009cd71c;
  g_unk00a95828 = &g_unk009cd878;
  g_unk00a9582c = &g_unk009cd7b8;
  g_unk00a95830 = &g_unk009cd768;
  g_unk00a95834 = &g_unk009cd8dc;
  g_unk00a95838 = &g_unk009cd74c;
  g_unk00a9583c = &g_unk009cd710;
  g_unk00a95840 = &g_unk009cd904;
  g_unk00a95844 = &g_unk009cd6f4;
  g_unk00a95848 = &g_unk009cd738;
  g_unk00a9584c = &g_unk009cd7bc;
  g_unk00a95850 = &g_unk009cd758;
  g_unk00a95854 = &g_unk009cd870;
  g_unk00a95858 = &g_unk009cd760;
  g_unk00a9586c = &g_unk009cd770;
  g_unk00a95870 = &g_unk009cd720;
  g_unk00a95874 = &g_unk009cd8ac;
  g_unk00a95878 = &g_unk009cd8b0;
  g_unk00a9587c = &g_unk009cd790;
  g_unk00a95868 = &g_unk009cd708;
  g_unk00967724 = 0x85;
  g_unk00967728 = 0x84;
  g_unk0096772c = 0xb5;
  g_unk00967730 = 0xad;
  g_unk00960b00 = 0x39;
  g_unk00960b04 = 0x3b;
  g_unk00960b08 = 0x33;
  g_unk00960b0c = 0x34;
  g_unk00960b10 = 0x46;
  g_unk00961664 = 2;
  g_unk00965318 = 0x9a;
  g_unk0096531c = 0x9a;
  g_unk00acd9ac = (void *)GetRandomCoinType;
  g_unk00acd9b0 = (void *)FUN_0048de90;
  g_unk00acd9b4 = (void *)FUN_0048ee10;
}

// FUNCTION: LEGOBATMAN 0x004395a0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00439660
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00439680
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004395a0(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// from saga-pc legogame/game_deb.cpp (exact there, same size)
extern i16 temp_xrot;
extern i16 temp_yrot;
void FindAnglesXY(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);
void NuMtxSetRotationX(numtx_s *m, i32 a);
void NuMtxRotateY(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);

struct SplashPadView {
  void *pad;
};
struct SplashObjView {
  char pad0[0x80];
  nuvec_s pos80;
  char pad1[0x1e0 - 0x8c];
  f32 f1e0;
  char pad2[0x21c - 0x1e4];
  f32 f21c;
  f32 f220;
  char pad3[0x112c - 0x224];
  SplashPadView *p112c;
};
struct ShadowEd00439fd0;
struct SplashWorldView {
  char pad0[0x138];
  void *debris;
  char pad13c[0x2aec - 0x13c];
  void *burnset;
  char pad2af0[0x5284 - 0x2af0];
  ShadowEd00439fd0 *shadow_editor;
};
extern SplashWorldView *WORLD;
extern i32 g_unk009665f0;
i32 AddGameDebrisXYZ(void *system, i32 type, f32 x, f32 y, f32 z);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void NewRumble(void *pad, f32 strength, i32);
void NewBuzzFrames(void *pad, i32 frames, i32);

struct Fun4396c0Inner {
  char pad0[0x24];
  struct {
    char pad[0x13c];
    u32 f13c;
  } *c;
};
struct Fun4396c0Obj {
  char pad0[0x54];
  Fun4396c0Inner *a;
  char pad1[0x80 - 0x58];
  nuvec_s pos;
  char pad2[0xac - 0x8c];
  f32 f0ac;
  char pad3[0x1fc - 0xb0];
  u32 f1fc;
  char pad4[0x257 - 0x200];
  u8 f257;
  char pad5[0x1410 - 0x258];
  u32 f1410;
  char pad6[0x1534 - 0x1414];
  f32 f1534;
  f32 f1538;
  char pad7[0x154c - 0x153c];
  f32 f154c;
};
extern Fun4396c0Obj *Player[8];
extern f32 g_f50;
i32 DebrisPreCheckCollisions(void *position, f32 radius);
i32 DebrisCollisionCheck3(nuvec_s *position, f32 radius, f32 y_scale);
i32 DebrisTorusCollisionCheck3(nuvec_s *position, f32 radius, f32 y_scale);
i32 CannotKill(void *obj);
i32 Player_HasInvincibility(void *object);
void ObjHitObj(void *a, void *target, i32 damage, i32 b, i32 c, i32 context);

struct Unk_004396b0_s {
  u8 unk_00[0x4];
  u8 value; // 0x4
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x004396b0
u8 Unk_004396b0_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x004396c0
void FUN_004396c0(void) {
  DebrisPreCheckCollisions((char *)GameCam + 0x11c, 50.0f);
  f32 z = 0.0f;
  for (Fun4396c0Obj **pp = Player; (i32)pp < (i32)(Player + 8); pp++) {
    Fun4396c0Obj *p = *pp;
    if (p && (p->f1fc & 0x1000) && p->f257 == 0 && p->f154c <= z &&
        !(p->f1534 > z) && !(p->f1410 & 0x4000000) && CannotKill(p) == 0 &&
        Player_HasInvincibility(p) == 0 && !(p->a->c->f13c & 0x4008000)) {
      if (DebrisCollisionCheck3(&p->pos, p->f0ac, p->f1538) != -1) {
        ObjHitObj(0, p, 1, 0, 0, 1);
      }
      if (DebrisTorusCollisionCheck3(&p->pos, p->f0ac, p->f1538) != -1) {
        ObjHitObj(0, p, 1, 0, 0, 1);
      }
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00851338
extern const f64 g_unk00851338;
// GLOBAL: LEGOBATMAN 0x00851018
extern const f64 g_unk00851018;
// GLOBAL: LEGOBATMAN 0x008539f8
extern const f64 g_unk008539f8;
// GLOBAL: LEGOBATMAN 0x008514b0
extern const f64 g_unk008514b0;
// GLOBAL: LEGOBATMAN 0x0096274c
extern i32 g_unk0096274c[];
extern f32 FRAMETIME;
char *WorldInfo_CurrentlyActive(void);
struct CHARACTERMODEL_s;
f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 anim);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, f32 *pos,
                                                  i32 count, f32 time, i32 a,
                                                  i32 b, i32 c);
void AddVariableShotDebrisEffect(i32 effect, f32 *pos, i32 a, i32 b, i32 c);

// STUB: LEGOBATMAN 0x00439850
void FUN_00439850(char *obj) {
  char *world = WorldInfo_CurrentlyActive();
  if (*(i8 *)(obj + 0x257) != 0 || *(i8 *)(obj + 0x9db) == 0x2b) {
    return;
  }
  i8 c = *(i8 *)(obj + 0x24f);
  if (c != -1 && (g_unk0096274c[c * 7] & 1) != 0) {
    return;
  }
  if (*(f32 *)(obj + 0x21c) == g_unk00851338 || c != 4 ||
      !(*(f32 *)(obj + 0x17c) < *(f32 *)(obj + 0x220))) {
    return;
  }
  f32 amount = *(f32 *)(obj + 0x22c);
  f32 speed = AnimSpeedZ(*(CHARACTERMODEL_s **)(obj + 0x50), 0xe0);
  f32 zero = 0.0f;
  if (speed <= zero) {
    speed = *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xb0) *
            g_unk00851018;
  }
  f32 top = *(f32 *)(obj + 0x220);
  if (*(i32 *)(*(char **)(*(char **)(world + 0x138) + 8) + 0x71c) == -1) {
    return;
  }
  if (!(speed <= zero)) {
    f32 scale = 1.0f;
    f32 rate = (amount / speed) * g_unk008539f8;
    if (rate < zero) {
      rate = zero;
    }
    rate *= scale;
    nuvec_s pos;
    if (g_unk00851338 != top) {
      pos.x = *(f32 *)(obj + 0x5c);
      pos.y = *(f32 *)(obj + 0x220);
      pos.z = *(f32 *)(obj + 0x64);
      AddVariableShotDebrisEffectTimed1(
          *(i32 *)(*(char **)(*(char **)((char *)WORLD + 0x138) + 8) + 0x71c),
          (f32 *)&pos, (i32)rate, FRAMETIME, 0, 0, 0);
      return;
    }
    nuvec_s a;
    nuvec_s b;
    a.x = *(f32 *)(obj + 0x5c);
    a.y = *(f32 *)(obj + 0x21c);
    a.z = *(f32 *)(obj + 0x64);
    if (*(f32 *)(obj + 0x218) != g_unk00851338) {
      b.x = *(f32 *)(obj + 0x8c);
      b.y = *(f32 *)(obj + 0x218);
      b.z = *(f32 *)(obj + 0x94);
    } else {
      b = a;
    }
    i32 n = ParticlesPerSecond(rate, FRAMETIME);
    if (n > 0) {
      f64 dx = a.x - b.x;
      f64 dz = a.z - b.z;
      do {
        f32 r = qrand() * g_unk008514b0;
        pos.x = dx * r + b.x;
        if (top == g_unk00851338) {
          pos.y = b.y + r * (a.y - b.y);
        } else {
          pos.y = top;
        }
        pos.z = dz * r + b.z;
        AddVariableShotDebrisEffect(
            *(i32 *)(*(char **)(*(char **)(world + 0x138) + 8) + 0x71c),
            (f32 *)&pos, 1, 0, 0);
        n--;
      } while (n > 0);
    }
  }
}

// STUB: LEGOBATMAN 0x00439bf0
void FUN_00439bf0(SplashObjView *obj, nuvec_s *pos, i32 flag) {
  f32 diff = obj->f220 - obj->f21c;
  i32 c = diff >= 0.0f && diff < obj->f1e0 * 0.6666666865348816;
  i32 type = g_unk009665f0;
  i32 sfx;
  if (flag == 0) {
    sfx = (c != 0) * 2 + 0x61;
  } else {
    sfx = (c != 0) * 2 + 0x62;
  }
  i32 s2 = sfx;
  AddGameDebrisXYZ(WORLD->debris, type, pos->x, obj->f220, pos->z);
  GameAudio_PlaySfx(s2, &obj->pos80, 0, 0);
  NewRumble(obj->p112c->pad, 0.3f, 0);
  NewBuzzFrames(obj->p112c->pad, 1, 0);
}

struct GameObject_s;
struct EXPLOSION;
struct CHEAT_s;
extern CHEAT_s g_unk00937090;
i32 Cheat_IsOn(CHEAT_s *cheat);
void FUN_005cfc30(void *obj, f32 *p, f32 *out);
EXPLOSION *AddExplosion(nuvec_s *position, float radius, float strength,
                        GameObject_s *object, i32 effect, i32 flags, i32 b);

// FUNCTION: LEGOBATMAN 0x00439d10
void FUN_00439d10(char *obj) {
  f32 pos[3];
  f32 radius;
  f32 strength;
  i32 flags;
  i32 b;
  FUN_005cfc30(obj, pos, NULL);
  flags = 0x17;
  if ((obj[0x1fc] & 0x80) && Cheat_IsOn(&g_unk00937090)) {
    radius = 1.0f;
    flags = 0x37;
    b = flags - 0x35;
    strength = 0.5f;
  } else {
    radius = 0.6f;
    b = 1;
    strength = 0.3f;
  }
  char *e =
      (char *)AddExplosion((nuvec_s *)pos, radius, strength,
                           (GameObject_s *)obj, (i8)obj[0x132a], flags, -1);
  if (e != NULL) {
    e[0x32] = b;
  }
}

void PlayFootStepSfx(GameObject_s *object_);

// FUNCTION: LEGOBATMAN 0x00439de0
void FUN_00439de0(i32 unused, GameObject_s **object) {
  PlayFootStepSfx(*object);
}

struct MtlView439e00 {
  u8 pad0[0x40];
  u32 f40;
  u8 pad44[0x70 - 0x44];
  f32 f70;
  u16 s74;
};

MtlView439e00 *NuMtlCreateEx3D(i32 count, u32 plane);
void NuMtlUpdate(MtlView439e00 *mtl);
void NuMtlDestroy(MtlView439e00 *mtl);
i32 NuTexRead(char *path, i32 *cursor, void *tex);

// FUNCTION: LEGOBATMAN 0x00439e00
void MaterialCreateFromName(char *name, MtlView439e00 **out, i32 *cursor,
                            void **tex) {
  char path[0x40] = "stuff\\";
  if (name != NULL) {
    *out = NuMtlCreateEx3D(1, 1);
    (*out)->f40 &= 0xfffffcff;
    (*out)->f40 &= 0xfffff3ff;
    (*out)->f70 = 1.0f;
    (*out)->f40 = ((*out)->f40 & 0xffff7fff) | 0x4000;
    (*out)->f40 = ((*out)->f40 & 0xfffffff2) | 2;
    (*out)->f40 = ((*out)->f40 & 0xffffffdf) | 0x10;
    (*out)->f40 = ((*out)->f40 & 0xfffeffff) | 0x20000;
    NuStrCat(path, name);
    *cursor = (*cursor + 0xf) & 0xfffffff0;
    (*out)->s74 = (u16)NuTexRead(path, cursor, *tex);
    if ((*out)->s74 == 0) {
      NuMtlDestroy(*out);
      *out = NULL;
    } else {
      NuMtlUpdate(*out);
    }
    return;
  }
  *out = NULL;
}

// FUNCTION: LEGOBATMAN 0x00439f80
void BuildRippleMtx(numtx_s *matrix, nuvec_s *normal, nuvec_s *position, u16,
                    u16) {
  FindAnglesXY(normal, NULL, NULL);
  NuMtxSetRotationX(matrix, (u16)temp_xrot);
  NuMtxRotateY(matrix, (u16)temp_yrot);
  NuMtxTranslate(matrix, position);
}

struct BurnParams00439fd0 {
  i32 enabled;
  i32 w1, w2, w3, w4;
  f32 intensity;
  i32 w6, w7, w8, w9, w10, w11, w12, w13, w14, w15, w16, w17, w18, w19, w20;
};
struct CutStop00439fd0 {
  char pad0[0x50];
  u32 flags;
};
struct Light00439fd0 {
  char pad0[4];
  u8 enabled;
};
struct ShadowEd00439fd0 {
  char pad0[0x28];
  f32 c0, c1, c2;
};
extern CutStop00439fd0 *g_unk00acb71c;
extern f32 FRAMETIME;
extern Light00439fd0 *PCShadowCurrentLight;
extern char g_unk029f3d50[];
void edrtlCalculateBurnoutEx(void *set, BurnParams00439fd0 *parameters,
                             void *camera_position, f32 frame_time);
void Unk_SetPostBlock(void *unused, void *src);
i32 Players_AveragePos(struct nuvec_s *position,
                       struct SOCKPOSITION_s *socket_position);
extern "C" void NuRndrSetShadowCoefficient(i32 index, f32 value);
void UpdateShadowFlag(void);

// FUNCTION: LEGOBATMAN 0x00439fd0
void FUN_00439fd0(void *view) {
  BurnParams00439fd0 parameters;
  nuvec_s average;
  parameters.enabled = 0;
  memset(&parameters.w1, 0, 0x50);
  if ((g_unk00acb71c == NULL || (g_unk00acb71c->flags & 0x80) == 0) &&
      WORLD->burnset != NULL) {
    edrtlCalculateBurnoutEx(WORLD->burnset, &parameters, g_unk029f3d50,
                            FRAMETIME);
  }
  if (parameters.intensity > 0.0f) {
    Unk_SetPostBlock(view, &parameters);
  }
  if ((Players_AveragePos(&average, NULL) != 0 || netclient != 0) &&
      PCShadowCurrentLight->enabled != 0) {
    NuRndrSetShadowCoefficient(0, WORLD->shadow_editor->c0);
    NuRndrSetShadowCoefficient(1, WORLD->shadow_editor->c1);
    NuRndrSetShadowCoefficient(2, WORLD->shadow_editor->c2);
    UpdateShadowFlag();
  }
}

// STUB: LEGOBATMAN 0x0043a110
// does not compile yet: C2065: 'GAMEOBJECT' : undeclared identifier
#if 0
// from saga-pc legogame/game_deb.cpp
void AddSurfaceRipples(GAMEOBJECT *object) {
    NUVEC position;
    NUVEC normal;
    NUVEC seed;
    NUVEC velocity;
    NUMTX matrix;
    f32 rate;
    f32 size;
    f32 swap_y;
    f32 swap_x;
    i32 count;
    i32 i;
    if (WORLD->ripple_effects == NULL || object->dead != 0) {
        return;
    }
    if (object->contact_count == 1) {
        if (object->contact_material[0] == 13 || object->contact_material[0] == 12) {
            rate = object->player.pad->input_magnitude / object->character_data->game_character->run_speed * ForceFieldRippleRate;
            if (rate < .5f) {
                rate = .5f;
            }
            count = ParticlesPerSecond(rate, FRAMETIME);
            if (count > 0) {
                position = object->contact_position;
                normal = object->contact_normal;
                BuildRippleMtx(&matrix, &normal, &position, 0, 0);
                seed = normal;
                seed.x = FRAMETIME * seed.x;
                seed.y = FRAMETIME * seed.y;
                seed.z = FRAMETIME * seed.z;
                swap_y = seed.y;
                seed.y = -seed.z;
                swap_x = seed.x;
                seed.x = swap_y;
                seed.z = -swap_x;
                for (i = 0; i < count; ++i) {
                    u16 angle = (u16)qrand();
                    velocity = seed;
                    VecRotateAxis(&velocity, angle, &normal);
                    AddRipple(RippleSet, &matrix, WORLD->ripple_effects[WORLD->sabre_ripple_effect].initial_size,
                              WORLD->ripple_effects[WORLD->sabre_ripple_effect].end_size,
                              WORLD->ripple_effects[WORLD->sabre_ripple_effect].lifetime, 0.0f,
                              WORLD->ripple_effects[WORLD->sabre_ripple_effect].start_color,
                              WORLD->ripple_effects[WORLD->sabre_ripple_effect].end_color, 15,
                              WORLD->ripple_effects[WORLD->sabre_ripple_effect].material, &velocity);
                }
            }
            /* The sound position stays unwritten when no particles are emitted. */
            if (object->player.sabre_contact_sfx_timer <= 0) {
                PlaySfx("SabFField", &position);
                object->player.sabre_contact_sfx_timer = RippleSfxCooldown;
            }
        }
        if (object->player.sabre_contact_sfx_timer > 0) {
            object->player.sabre_contact_sfx_timer -= FRAMETIME;
        }
    } else {
        if (object->water_intersects == 0 || object->model_draw_result == 0) {
            return;
        }
        rate = (f32)(object->player.pad->input_magnitude / object->character_data->game_character->run_speed * 20.0);
        if (rate < 1.0f) {
            rate = 1.0f;
        }
        count = ParticlesPerSecond(rate, FRAMETIME);
        if (count <= 0) {
            return;
        }
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = 0.0f;
        BuildRippleMtx(&matrix, &v010, &position, 0, 0);
        size = (f32)(object->bounds_radius * .5);
        for (i = 0; i < count; ++i) {
            matrix.m30 = (f32)(((f64)qrand() * (f64)(1.0f / 65535.0f) - .5) * RipplePerturbation + object->collision_position.x);
            matrix.m31 = (f32)(object->water_height + (f64).001f);
            matrix.m32 = (f32)(((f64)qrand() * (f64)(1.0f / 65535.0f) - .5) * RipplePerturbation + object->collision_position.z);
            RippleRandomRadius = object->bounds_radius + object->bounds_radius + object->bounds_radius;
            AddRipple(RippleSet, &matrix, size, RippleRandomRadius, WORLD->ripple_effects[WORLD->water_ripple_effect].lifetime, 0.0f,
                      WORLD->ripple_effects[WORLD->water_ripple_effect].start_color,
                      WORLD->ripple_effects[WORLD->water_ripple_effect].end_color, 7,
                      WORLD->ripple_effects[WORLD->water_ripple_effect].material, NULL);
        }
    }
}
#endif

// FUNCTION: LEGOBATMAN 0x0043a810
void Unk_0043a810(void) {}
