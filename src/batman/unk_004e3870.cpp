// batman/unk_004e3870.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

#include "../nu2api/nucore/common.h"

#include <stddef.h>

// FUNCTION: LEGOBATMAN 0x004e3870
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004e3870(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// The structs below name only the fields this file uses.
struct GIZMOSYS_s;
struct MISSIONDATA;
struct MISSIONSYS;
struct LEVEL_SFX_PULSE;

struct LEVELDATA_s {
  u8 pad00[0x64];
  u32 flags; // 0x64
  u8 pad68[0xa0 - 0x68];
  i16 sfx_ambient; // 0xa0
};

struct AREADATA_s {
  u8 pad00[0x7c];
  u32 flags; // 0x7c
  u8 pad80[0x87 - 0x80];
  u8 super_counter_count; // 0x87
};

struct LevelSfx {
  i16 id;
  u8 pad02[0x10 - 2];
};

struct LevelGrabber {
  u8 pad000[0x698];
  i16 sfx[7]; // 0x698
};

struct LevelCutSfx {
  i16 id; // 0x00
  u8 pad02[0x14 - 2];
};

struct LevelCutInfo {
  u8 pad00[0x74];
  LevelCutSfx sfx[6]; // 0x74
};

struct LevelCutSys {
  LevelCutInfo **records;
  i32 count;
};

struct LevelCountedSys {
  void *items;
  i32 count;
};

struct LevelTerrainObj {
  u8 pad00[0x74];
  char name[0x3d8 - 0x74]; // 0x74
};

struct LevelSplines {
  u8 pad00[0x4c];
  void *double_score[5]; // 0x4c
};

struct WORLDINFO_s {
  u8 pad0000[0x12c];
  LEVELDATA_s *current_level; // 0x012c
  AREADATA_s *area;           // 0x0130
  u8 pad0134[0x2af0 - 0x134];
  LevelCutSys *cutscene_sys; // 0x2af0
  u8 pad2af4[0x2b08 - 0x2af4];
  void **camera_splines; // 0x2b08
  GIZMOSYS_s *gizmo_sys; // 0x2b0c
  u8 pad2b10[0x2b20 - 0x2b10];
  u16 sfx_bits[100]; // 0x2b20
  u8 pad2be8[0x4794 - 0x2be8];
  i32 teleport_count; // 0x4794
  u8 pad4798[0x47d4 - 0x4798];
  i32 push_block_count; // 0x47d4
  u8 pad47d8[0x47f8 - 0x47d8];
  i32 spinner_count; // 0x47f8
  u8 pad47fc[4];
  LevelGrabber *grabber; // 0x4800
  u8 pad4804[0x4830 - 0x4804];
  LevelSfx level_sfx[63]; // 0x4830
  u8 pad4c20[4];
  i32 level_sfx_count; // 0x4c24
  u8 pad4c28[0x51c4 - 0x4c28];
  LEVEL_SFX_PULSE *pulses_sys; // 0x51c4
  u8 pad51c8[0x51d0 - 0x51c8];
  i32 unk51d0;              // 0x51d0
  LevelTerrainObj *unk51d4; // 0x51d4
  i32 unk51d8;              // 0x51d8
  u8 pad51dc[0x5210 - 0x51dc];
  i32 unk5210; // 0x5210
  u8 pad5214[0x521c - 0x5214];
  LevelCountedSys *unk521c; // 0x521c
  u8 pad5220[0x52fc - 0x5220];
  LevelCountedSys *unk52fc; // 0x52fc
};

struct CHARACTEREFFECT {
  i16 character_id; // 0x00
  u8 pad02[0x22 - 2];
  i16 sound_id; // 0x22
  u8 pad24[0x2c - 0x24];
};

struct PLAYERCHARACTERCONFIG {
  u8 pad000[0x13c];
  u32 flags_13c; // 0x13c
  u8 pad140[4];
  u32 flags_144; // 0x144
  u32 flags_148; // 0x148
  u32 flags_14c; // 0x14c
  u8 pad150[0x194 - 0x150];
  i16 sfx_misc[6]; // 0x194
  i16 sfx_1a0;     // 0x1a0
  i16 sfx_1a2;     // 0x1a2
  i16 sfx_1a4;     // 0x1a4
  i16 sfx_1a6;     // 0x1a6
  i16 sfx_1a8;     // 0x1a8
  i16 sfx_1aa;     // 0x1aa
  i16 sfx_1ac;     // 0x1ac
  i16 sfx_1ae;     // 0x1ae
  i16 sfx_1b0;     // 0x1b0
  i16 sfx_1b2;     // 0x1b2
  i16 sfx_1b4;     // 0x1b4
  i16 sfx_1b6;     // 0x1b6
  i16 sfx_1b8;     // 0x1b8
  i16 sfx_1ba;     // 0x1ba
  i16 sfx_1bc;     // 0x1bc
  i16 sfx_1be;     // 0x1be
  i16 sfx_1c0;     // 0x1c0
  i16 sfx_1c2;     // 0x1c2
};

struct GameObject_s;

struct CHARACTERDATA_s {
  u8 pad00[4];
  u32 model_flags; // 0x04
  u8 pad08[0x18 - 8];
  void (*move_fn)(GameObject_s *object); // 0x18
  u8 pad1c[0x24 - 0x1c];
  PLAYERCHARACTERCONFIG *config; // 0x24
  CHARACTEREFFECT *effects;      // 0x28
  u8 pad2c[0x48 - 0x2c];
};

struct CHARACTERMODEL_s {
  u8 pad00[2];
  u8 flags; // 0x02
  u8 pad03[0x6c - 3];
};

struct APICHARSYS_s {
  i32 character_count; // 0x00
  u8 pad04[0x10 - 4];
  i32 loaded_model_count; // 0x10
  u8 pad14[0x18 - 0x14];
  CHARACTERMODEL_s *models; // 0x18
  i16 *playermodelids;      // 0x1c
};

struct DETONATORTYPE_s {
  u8 pad00[0x1e];
  i16 unk1e;
  i16 unk20;
  i16 unk22;
  i16 unk24;
  i16 unk26;
  i16 unk28;
  i16 unk2a;
  u8 pad2c[0x40 - 0x2c];
};

struct DETONATORSYS_s {
  u8 pad00[4];
  DETONATORTYPE_s types[3]; // 0x04
  u8 padc4;
  u8 type_count; // 0xc5
};

i32 GameAudio_GetSfxId(i32 sfx);
void AddSfxIdUnique0059f2d0(i32 sfx, i32 *list, i32 *count, i32 max);
void AddLevelSfxFromName(char *sfx_name, i32 *sfx_ids, i32 *sfx_count,
                         i32 max_sfx);
void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);
void AddLevelSfxGizmoSys(GIZMOSYS_s *gizmo_sys, void *world, i32 *sfx_ids,
                         i32 *sfx_count, i32 max_sfx);
void FUN_005f0290(i32 unused, i32 *ids, i32 *count, i32 maximum);
MISSIONDATA *Mission_Active(MISSIONSYS *ms);
i32 GCData_GetSfxId(i32 index);
void Pulses_AddSfx(LEVEL_SFX_PULSE *system, i32 *ids, i32 *count, i32 maximum);
void Unk_CollectEntryIds(int *out, int *out_count, WORLDINFO_s *owner);
i32 GetSfxId(const char *name);
void Move_BEAST(GameObject_s *object);
extern "C" void SetSfxBitOnByIndex(i32 index);
extern "C" void SfxBitsCopyFromGlobal(u16 *bits);
extern "C" void TerrainForEachSoundId(i32 *list, void (*cb)(i32));

// GLOBAL: LEGOBATMAN 0x00ac6f48
extern DETONATORSYS_s *Detonator;
// GLOBAL: LEGOBATMAN 0x00aca8bc
extern LEVELDATA_s *g_unk00aca8bc; // the status level
// GLOBAL: LEGOBATMAN 0x00aca8c0
extern LEVELDATA_s *g_unk00aca8c0;
// GLOBAL: LEGOBATMAN 0x009ca8d8
extern AREADATA_s *g_unk009ca8d8;
// GLOBAL: LEGOBATMAN 0x009ca7c4
extern LEVELDATA_s *g_unk009ca7c4;
// GLOBAL: LEGOBATMAN 0x009ca7cc
extern LEVELDATA_s *g_unk009ca7cc;
// GLOBAL: LEGOBATMAN 0x009ca838
extern LEVELDATA_s *g_unk009ca838;
// GLOBAL: LEGOBATMAN 0x00ad1178
extern i32 Arcade;
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;
// GLOBAL: LEGOBATMAN 0x00a94740
extern APICHARSYS_s *apicharsys;
// GLOBAL: LEGOBATMAN 0x00acb81c
extern CHARACTERDATA_s *CDataList;
// GLOBAL: LEGOBATMAN 0x009363f4
extern i16 g_unk009363f4;
// GLOBAL: LEGOBATMAN 0x00936408
extern i16 g_unk00936408;
// GLOBAL: LEGOBATMAN 0x00936438
extern i16 g_unk00936438;
// GLOBAL: LEGOBATMAN 0x00936454
extern i16 g_unk00936454;
// GLOBAL: LEGOBATMAN 0x00a95cb8
extern u16 CurrentSFXTAB[];

// from saga-pc legogame/sfx.cpp
// FUNCTION: LEGOBATMAN 0x004e38a0
void SetLevelSfxBits(WORLDINFO_s *world) {
  i32 i;
  i32 j;
  i32 character_id;
  i32 double_score;
  i32 sfx_ids[1024];
  i32 sfx_count = 0;

  for (i = 0; i < world->level_sfx_count; i++) {
    AddLevelSfxFromId(world->level_sfx[i].id, sfx_ids, &sfx_count, 0x400);
  }
  if (world->spinner_count > 0) {
    AddLevelSfxFromName("fly_paddle_rotate_lp", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("fly_paddle_stuck", sfx_ids, &sfx_count, 0x400);
  }
  if (world->teleport_count > 0) {
    AddLevelSfxFromName("env_door_flap", sfx_ids, &sfx_count, 0x400);
  }
  AddSfxIdUnique0059f2d0(0x73, sfx_ids, &sfx_count, 0x400);
  AddSfxIdUnique0059f2d0(0x74, sfx_ids, &sfx_count, 0x400);
  AddSfxIdUnique0059f2d0(0x75, sfx_ids, &sfx_count, 0x400);
  AddLevelSfxFromName("Grv_GuardWeaponLp", sfx_ids, &sfx_count, 0x400);
  if (world->grabber != NULL) {
    AddLevelSfxFromId(world->grabber->sfx[0], sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromId(world->grabber->sfx[1], sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromId(world->grabber->sfx[2], sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromId(world->grabber->sfx[3], sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromId(world->grabber->sfx[4], sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromId(world->grabber->sfx[5], sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromId(world->grabber->sfx[6], sfx_ids, &sfx_count, 0x400);
  }
  if (world->unk5210 > 0) {
    AddSfxIdUnique0059f2d0(0xb0, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0xb1, sfx_ids, &sfx_count, 0x400);
  }
  if (world->cutscene_sys != NULL) {
    for (i = 0; i < world->cutscene_sys->count; i++) {
      for (j = 0; j < 6; j++) {
        AddLevelSfxFromId(world->cutscene_sys->records[i]->sfx[j].id, sfx_ids,
                          &sfx_count, 0x400);
      }
    }
  }
  Pulses_AddSfx(world->pulses_sys, sfx_ids, &sfx_count, 0x400);
  if (world->area != NULL && (world->area->flags & 1) != 0) {
    AddSfxIdUnique0059f2d0(0xbb, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0xbc, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0xc8, sfx_ids, &sfx_count, 0x400);
    if ((world->area->flags & 0x100000) != 0) {
      AddSfxIdUnique0059f2d0(0x61, sfx_ids, &sfx_count, 0x400);
    }
  } else {
    if (world->push_block_count > 0) {
      AddLevelSfxFromName("Block_Shove", sfx_ids, &sfx_count, 0x400);
      AddLevelSfxFromName("Block_Push_Lp", sfx_ids, &sfx_count, 0x400);
    }
    AddLevelSfxFromName("exp_thermalDet", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("imp_thermalDet_attach", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromId(GameAudio_GetSfxId(0x8f), sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x5c, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x5d, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x5e, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x5f, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x60, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0xac, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0xad, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0xae, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0xaf, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0xb3, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x93, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x94, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x98, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x97, sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("swim_splash_water", sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x1c, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x18, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x19, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0xab, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0xb4, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0xb5, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0xb2, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x9d, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0xc6, sfx_ids, &sfx_count, 0x400);
    if (Detonator != NULL) {
      for (i = 0; i < Detonator->type_count; i++) {
        AddSfxIdUnique0059f2d0(Detonator->types[i].unk1e, sfx_ids, &sfx_count,
                               0x400);
        AddSfxIdUnique0059f2d0(Detonator->types[i].unk20, sfx_ids, &sfx_count,
                               0x400);
        AddSfxIdUnique0059f2d0(Detonator->types[i].unk22, sfx_ids, &sfx_count,
                               0x400);
        AddSfxIdUnique0059f2d0(Detonator->types[i].unk24, sfx_ids, &sfx_count,
                               0x400);
        AddSfxIdUnique0059f2d0(Detonator->types[i].unk26, sfx_ids, &sfx_count,
                               0x400);
      }
    }
  }
  if (world->teleport_count > 0) {
    AddSfxIdUnique0059f2d0(0x99, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x9a, sfx_ids, &sfx_count, 0x400);
  }
  if (world->unk51d0 > 0) {
    AddSfxIdUnique0059f2d0(0x1d, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x1e, sfx_ids, &sfx_count, 0x400);
  }
  if (world->unk521c != NULL && world->unk521c->count > 0) {
    AddSfxIdUnique0059f2d0(0xa7, sfx_ids, &sfx_count, 0x400);
  }
  AddSfxIdUnique0059f2d0(0x83, sfx_ids, &sfx_count, 0x400);
  AddSfxIdUnique0059f2d0(0x51, sfx_ids, &sfx_count, 0x400);
  if (world->unk51d8 > 0) {
    AddLevelSfxFromName("SuitChange", sfx_ids, &sfx_count, 0x400);
    for (i = 0; i < world->unk51d8; i++) {
      switch (world->unk51d4[i].name[0]) {
      case 'r':
        if (world->unk51d4[i].name[1] == 'm' &&
            GetSfxId("FS_Magnetic_Normal") < 0) {
          AddLevelSfxFromName("FS_Magnetic_Normal", sfx_ids, &sfx_count, 0x400);
          AddLevelSfxFromName("FS_Magnetic_Surface", sfx_ids, &sfx_count,
                              0x400);
        }
        break;
      case 'b':
        if (world->unk51d4[i].name[1] == 'c' && GetSfxId("Demo_BombBeep") < 0) {
          AddLevelSfxFromName("Demo_BombBeep", sfx_ids, &sfx_count, 0x400);
        }
        break;
      }
    }
  }
  if (world->current_level->sfx_ambient != -1) {
    AddLevelSfxFromId(world->current_level->sfx_ambient, sfx_ids, &sfx_count,
                      0x400);
  }
  if (world->current_level == g_unk00aca8bc ||
      (world->current_level->flags & 0x400) != 0) {
    AddLevelSfxFromName("Status_GoldBarDec", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("TrueJedi_NOT", sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x39, sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("Char_Icon_App", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("Char_Icon_Slide", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("LegoClicks", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("Shop_BuyCheat", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("Jp_Ana_Jump", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("PickupCoin", sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x3e, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x3f, sfx_ids, &sfx_count, 0x400);
  } else if (world->area != NULL && (world->area->flags & 4) != 0) {
    AddLevelSfxFromName("Victory", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("exp_debris", sfx_ids, &sfx_count, 0x400);
  } else if (world->current_level == g_unk00aca8c0) {
    AddSfxIdUnique0059f2d0(0x3e, sfx_ids, &sfx_count, 0x400);
  }
  if (world->area != NULL) {
    if (world->area->super_counter_count != 0) {
      AddSfxIdUnique0059f2d0(0x76, sfx_ids, &sfx_count, 0x400);
    }
    if ((world->area->flags & 0x40) != 0) {
      AddLevelSfxFromName("Shop_BuyCheat", sfx_ids, &sfx_count, 0x400);
      AddLevelSfxFromName("Shop_NotEnufMuny", sfx_ids, &sfx_count, 0x400);
      AddLevelSfxFromName("ui_ZoomIn", sfx_ids, &sfx_count, 0x400);
      AddLevelSfxFromName("ui_ZoomOut", sfx_ids, &sfx_count, 0x400);
      AddLevelSfxFromName("ui_hover_lp", sfx_ids, &sfx_count, 0x400);
      AddSfxIdUnique0059f2d0(0xc1, sfx_ids, &sfx_count, 0x400);
      AddSfxIdUnique0059f2d0(0xbf, sfx_ids, &sfx_count, 0x400);
      AddSfxIdUnique0059f2d0(0xc0, sfx_ids, &sfx_count, 0x400);
      AddSfxIdUnique0059f2d0(0xc2, sfx_ids, &sfx_count, 0x400);
      AddSfxIdUnique0059f2d0(0xc3, sfx_ids, &sfx_count, 0x400);
    } else if (world->area == g_unk009ca8d8) {
      AddSfxIdUnique0059f2d0(0xc5, sfx_ids, &sfx_count, 0x400);
    }
  }
  if (Mission_Active(NULL) != NULL) {
    AddLevelSfxFromName("Victory", sfx_ids, &sfx_count, 0x400);
  }
  if (Arcade != 0) {
    AddLevelSfxFromName("env_padLight_on", sfx_ids, &sfx_count, 0x400);
  }
  if (apicharsys->loaded_model_count > 0 &&
      (world->current_level->flags & 2) != 0 && VehicleArea == 0) {
    AddSfxIdUnique0059f2d0(0x20, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x21, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x23, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x24, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x2b, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x2c, sfx_ids, &sfx_count, 0x400);
  }
  for (character_id = 0; character_id < apicharsys->character_count;
       character_id++) {
    if (apicharsys->playermodelids[character_id] != -1 &&
        (apicharsys->models[apicharsys->playermodelids[character_id]].flags &
         1) != 0) {
      CHARACTERDATA_s *character = &CDataList[character_id];
      PLAYERCHARACTERCONFIG *config = character->config;
      if ((character->model_flags & 0x2000) != 0) {
        AddSfxIdUnique0059f2d0(0xbc, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_1a0 != -1) {
        AddLevelSfxFromId(config->sfx_1a0, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_1a2 != -1) {
        AddLevelSfxFromId(config->sfx_1a2, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_1a6 != -1) {
        AddLevelSfxFromId(config->sfx_1a6, sfx_ids, &sfx_count, 0x400);
      }
      if ((config->flags_13c & 0x800000) != 0) {
        AddSfxIdUnique0059f2d0(0xc4, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_1a4 != -1) {
        AddLevelSfxFromId(config->sfx_1a4, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_1a8 != -1) {
        AddLevelSfxFromId(config->sfx_1a8, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_1c2 != -1) {
        AddLevelSfxFromId(config->sfx_1c2, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_1aa != -1) {
        AddLevelSfxFromId(config->sfx_1aa, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_1ac != -1) {
        AddLevelSfxFromId(config->sfx_1ac, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_1ae != -1) {
        AddLevelSfxFromId(config->sfx_1ae, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_1b0 != -1) {
        AddLevelSfxFromId(config->sfx_1b0, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_1b2 != -1) {
        AddLevelSfxFromId(config->sfx_1b2, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_1b4 != -1) {
        AddLevelSfxFromId(config->sfx_1b4, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_1b6 != -1) {
        AddLevelSfxFromId(config->sfx_1b6, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_1b8 != -1) {
        AddLevelSfxFromId(config->sfx_1b8, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_1ba != -1) {
        AddLevelSfxFromId(config->sfx_1ba, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_1bc != -1) {
        AddLevelSfxFromId(config->sfx_1bc, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_1be != -1) {
        AddLevelSfxFromId(config->sfx_1be, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_1c0 != -1) {
        AddLevelSfxFromId(config->sfx_1c0, sfx_ids, &sfx_count, 0x400);
      }
      if ((config->flags_13c & 0x20000000) != 0) {
        AddSfxIdUnique0059f2d0(0x7a, sfx_ids, &sfx_count, 0x400);
        AddSfxIdUnique0059f2d0(0x7b, sfx_ids, &sfx_count, 0x400);
        AddSfxIdUnique0059f2d0(0x7c, sfx_ids, &sfx_count, 0x400);
        AddSfxIdUnique0059f2d0(0x7d, sfx_ids, &sfx_count, 0x400);
        AddSfxIdUnique0059f2d0(0x7e, sfx_ids, &sfx_count, 0x400);
      }
      if ((config->flags_148 & 0x4000000) != 0) {
        AddSfxIdUnique0059f2d0(0xba, sfx_ids, &sfx_count, 0x400);
      }
      if ((config->flags_144 & 0x10) != 0) {
        AddSfxIdUnique0059f2d0(0xbd, sfx_ids, &sfx_count, 0x400);
      }
      for (i = 0; i < 6 && config->sfx_misc[i] != -1; i++) {
        AddLevelSfxFromId(config->sfx_misc[i], sfx_ids, &sfx_count, 0x400);
      }
      if ((config->flags_13c & 0x400) != 0) {
        AddLevelSfxFromName("TowCable_Fire", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("TowCable_Latch", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("TowCable_Detach", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("TowCable_Snap", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("Elec_Bars_Loop", sfx_ids, &sfx_count, 0x400);
      }
      if (GCData_GetSfxId(character_id) != 0) {
        AddSfxIdUnique0059f2d0(0x6e, sfx_ids, &sfx_count, 0x400);
      }
      if (character->move_fn == Move_BEAST) {
        AddLevelSfxFromName("Lego_Poo", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("Lego_PLOP", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("FliesLp", sfx_ids, &sfx_count, 0x400);
      }
      if ((config->flags_148 & 0x200) != 0) {
        AddSfxIdUnique0059f2d0(0x6f, sfx_ids, &sfx_count, 0x400);
        AddSfxIdUnique0059f2d0(0x70, sfx_ids, &sfx_count, 0x400);
        AddSfxIdUnique0059f2d0(0x71, sfx_ids, &sfx_count, 0x400);
      }
      if ((config->flags_148 & 0x800000) != 0) {
        AddSfxIdUnique0059f2d0(0x9d, sfx_ids, &sfx_count, 0x400);
      }
      if ((config->flags_14c & 8) != 0) {
        AddSfxIdUnique0059f2d0(0xa1, sfx_ids, &sfx_count, 0x400);
      }
      CHARACTEREFFECT *effect = character->effects;
      if (effect != NULL) {
        while (effect->character_id != -1) {
          if (effect->sound_id != -1) {
            AddLevelSfxFromId(effect->sound_id, sfx_ids, &sfx_count, 0x400);
          }
          effect++;
        }
      }
      if (character_id == g_unk00936438 || character_id == g_unk00936408) {
        AddSfxIdUnique0059f2d0(0x87, sfx_ids, &sfx_count, 0x400);
        AddSfxIdUnique0059f2d0(0x88, sfx_ids, &sfx_count, 0x400);
      }
      if (character_id == g_unk00936454) {
        AddSfxIdUnique0059f2d0(0xb8, sfx_ids, &sfx_count, 0x400);
        AddSfxIdUnique0059f2d0(0xb9, sfx_ids, &sfx_count, 0x400);
      }
      if (character_id == g_unk009363f4) {
        AddLevelSfxFromName("Riddler_MindControl_Zap", sfx_ids, &sfx_count,
                            0x400);
      }
    }
  }
  if (world->unk52fc != NULL && world->unk52fc->count > 0) {
    AddLevelSfxFromName("Puzzle_Simon_Light", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("Puzzle_Select_Good", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("Puzzle_Select_Bad", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("Puzzle_Complete", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("Puzzle_Cursor", sfx_ids, &sfx_count, 0x400);
  }
  if (Arcade != 0 || (world->current_level->flags & 0x800) != 0) {
    double_score = 1;
  } else {
    double_score = 0;
    for (i = 0x13; !double_score && i <= 0x17;) {
      if (world->camera_splines[i] != NULL) {
        double_score = 1;
      } else {
        i++;
      }
    }
  }
  if (double_score) {
    AddLevelSfxFromName("ui_DoubleScoreEntry", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("ui_DoubleScoreText", sfx_ids, &sfx_count, 0x400);
  }
  if (world->current_level == g_unk009ca7c4) {
    AddLevelSfxFromName("Sprinkler_Lp", sfx_ids, &sfx_count, 0x400);
  }
  if (world->current_level == g_unk009ca7cc) {
    AddLevelSfxFromName("GreenManGrow", sfx_ids, &sfx_count, 0x400);
  }
  if (world->current_level == g_unk009ca838) {
    AddLevelSfxFromName("Canon_fire_comedy", sfx_ids, &sfx_count, 0x400);
  }
  AddLevelSfxGizmoSys(world->gizmo_sys, world, sfx_ids, &sfx_count, 0x400);
  FUN_005f0290((i32)world, sfx_ids, &sfx_count, 0x400);
  Unk_CollectEntryIds(sfx_ids, &sfx_count, world);
  for (i = 0; i < 0x640; i++) {
    u32 bits = 16;
    if ((world->sfx_bits[(u32)i / bits] & (1 << ((u32)i % bits))) != 0) {
      AddLevelSfxFromId(i, sfx_ids, &sfx_count, 0x400);
    }
  }
  sfx_ids[sfx_count] = -1;
  if (sfx_count > 0) {
    TerrainForEachSoundId(sfx_ids, SetSfxBitOnByIndex);
  }
  SfxBitsCopyFromGlobal(CurrentSFXTAB);
}
