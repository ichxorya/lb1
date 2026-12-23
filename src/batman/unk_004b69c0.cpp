// batman/unk_004b69c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/gameapi_types.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x004b69c0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x004b69e0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004b69c0(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  NuVec4Set(v, a, a, a, a);
}

struct MISSIONSYS {
  u8 pad00[0x1c];
  u8 count; // 0x1c
};

f32 SeekValF(f32 current, f32 target, f32 rate);

extern f32 MissionIconGap;  // 0x0094162c
extern f32 MissionIconStep; // 0x00941630

static i32 MissionMenuSelection;   // 0x009cb024
static f32 MissionIconTargetX[20]; // 0x009cafd0
static f32 MissionIconX[20];       // 0x009caf80

struct TIMER;
struct MENU;
extern u8 LevLock[];
extern f32 LevTime[];
struct GAMEMENU_e0 {
  char pad[0xe0];
};
extern GAMEMENU_e0 GameMenu[];
extern TIMER JoinInTimer;
void MenuRememberCursor(void *menu);
void MenuReset(void);
void ResetTimer(TIMER *timer, f32 reset_time);

// FUNCTION: LEGOBATMAN 0x004b6a10
__declspec(noinline) void EndMissionsMenu() {
  LevLock[3] = 1;
  LevTime[3] = 0.6f;
  MenuRememberCursor(&GameMenu[g_unk0099e384]);
  MenuReset();
  ResetTimer(&JoinInTimer, 0.0f);
}

// from saga-pc legogame/missions.cpp
// FUNCTION: LEGOBATMAN 0x004b6a70
static void UpdateMissionIconX(MISSIONSYS *system, i32 initialize) {
  i32 index;
  f32 x;
  for (index = 0; index < system->count; ++index) {
    if (index < MissionMenuSelection) {
      x = 0.0f - MissionIconGap -
          (MissionMenuSelection - index) * MissionIconStep;
    } else if (index == MissionMenuSelection) {
      x = 0.0f;
    } else {
      x = 0.0f + MissionIconGap +
          (index - MissionMenuSelection) * MissionIconStep;
    }
    MissionIconTargetX[index] = x;
    if (initialize != 0) {
      MissionIconX[index] = x;
    } else {
      MissionIconX[index] = SeekValF(MissionIconX[index], x, 5.0f);
    }
  }
}

struct MS_MISSION {
  i16 find_character; // 0x00
  u8 pad02[2];
  i16 name_id; // 0x04
  u8 pad06[0xa];
  u16 time;
  u8 pad12[6];
};
struct MS_ACTIVE {
  u8 pad00[2];
  i16 level; // 0x02
  u8 pad04[0xe];
  i8 index; // 0x12
};
struct MS_SYS {
  MS_MISSION *missions;
  MS_ACTIVE *active_mission;
  u8 pad08[0x14];
  u8 count; // 0x1c
  u8 state;
};
extern MS_SYS *MissionSys;
extern i32 menu_flash;
extern f32 g_unk00a96020;
extern f32 g_unk00a95fd0;
extern char **TTab;
extern i16 g_unk009cd70c;
void Text_MakeTime(float time, i32 show_hours, i32 show_minutes,
                   i32 show_centiseconds, char *text);
extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                       f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                       u8 green, u8 blue);
extern "C" void SmartText(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy,
                          f32 sz, i32 align, i32 red, i32 green, i32 blue,
                          f32 max_width, i32 center);

struct MS_PAD {
  u32 buttons_pressed; // 0x00
  u32 pad04;
  u32 stick_pressed; // 0x08
  u8 pad0c[0x60 - 0xc];
};
struct MS_LDATA {
  u8 pad[0x150];
};
// GLOBAL: LEGOBATMAN 0x00a96390
extern MS_PAD MissionPads[2];
// GLOBAL: LEGOBATMAN 0x00aca818
extern u8 MissionPacket[]; // [0..1] active_player, [2..3] selected
#define MissionActivePlayer MissionPacket
#define MissionSelected(i) MissionPacket[(i) + 2]
// GLOBAL: LEGOBATMAN 0x0095f778
extern u32 g_unk0095f778;
// GLOBAL: LEGOBATMAN 0x0095f77c
extern u32 g_unk0095f77c;
// GLOBAL: LEGOBATMAN 0x0095f748
extern u32 g_unk0095f748;
// GLOBAL: LEGOBATMAN 0x0095f74c
extern u32 g_unk0095f74c;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00ab0884
extern i32 NextArea_FreePlay;
// GLOBAL: LEGOBATMAN 0x00ab0894
extern i32 FreePlay;
// GLOBAL: LEGOBATMAN 0x00aca894
extern MS_LDATA *LDataList;
// GLOBAL: LEGOBATMAN 0x00aca89c
extern MS_LDATA *NewLData;
static f32 MissionsAlpha;        // 0x009cb020
static f32 MissionIconScale[20]; // 0x009caf30

// from saga-pc legogame/missions.cpp
// FUNCTION: LEGOBATMAN 0x004b6b80
void MenuInitMissions(MENU *menu) {
  MISSIONSYS *system = (MISSIONSYS *)MissionSys;
  i32 index;
  MissionsAlpha = 0.0f;
  if (system == 0) {
    return;
  }
  for (index = 0; index < system->count; ++index) {
    MissionIconScale[index] = index == MissionMenuSelection ? 1.0f : 0.0f;
  }
  UpdateMissionIconX(system, 1);
}

void InitMission(MISSIONSYS *system, i32 index);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

// FUNCTION: LEGOBATMAN 0x004b6c00
void MenuUpdateMissions(MENU *menu) {
  i32 previous = MissionMenuSelection;
  i32 right = 0;
  i32 left = 0;
  i32 start = 0;
  i32 cancel = 0;
  i32 player = 0;
  i32 index;
  if (MissionSys == 0) {
    cancel = 1;
  }
  for (; player < 2; ++player) {
    MS_PAD *pad;
    if (start != 0 || cancel != 0) {
      break;
    }
    if (MissionActivePlayer[player] == 0) {
      continue;
    }
    pad = &MissionPads[player];
    if (pad->buttons_pressed & g_unk0095f778) {
      if (MissionActivePlayer[0] == 0 || MissionActivePlayer[1] == 0) {
        start = 1;
      } else if (MissionSelected(player) == 0) {
        MissionSelected(player) = 1;
        if (MissionSelected(0) != 0 && MissionSelected(1) != 0) {
          start = 1;
        } else {
          GameAudio_PlaySfx(0x43, 0, 0, 0);
        }
      }
    } else if (pad->buttons_pressed & g_unk0095f77c) {
      if (MissionActivePlayer[0] == 0 || MissionActivePlayer[1] == 0 ||
          MissionSelected(player) == 0) {
        cancel = 1;
      } else {
        MissionSelected(player) = 0;
        GameAudio_PlaySfx(0x44, 0, 0, 0);
      }
    } else if (MissionSelected(0) == 0 && MissionSelected(1) == 0) {
      if ((pad->stick_pressed & g_unk0095f748) != 0 ||
          (pad->buttons_pressed & g_unk0095f748) != 0) {
        left = 1;
      } else if ((pad->stick_pressed & g_unk0095f74c) != 0 ||
                 (pad->buttons_pressed & g_unk0095f74c) != 0) {
        right = 1;
      }
    }
  }
  if (start != 0) {
    InitMission((MISSIONSYS *)MissionSys, MissionMenuSelection);
    GameAudio_PlaySfx(0x43, 0, 0, 0);
    NextArea_FreePlay = 0;
    FreePlay = 0;
    NewLData = &LDataList[MissionSys->active_mission->level];
  } else if (cancel != 0) {
    GameAudio_PlaySfx(0x44, 0, 0, 0);
    EndMissionsMenu();
  } else if (left != 0) {
    if (MissionMenuSelection > 0) {
      --MissionMenuSelection;
    }
  } else if (right != 0 &&
             MissionMenuSelection < ((MISSIONSYS *)MissionSys)->count - 1) {
    ++MissionMenuSelection;
  }
  if (MissionMenuSelection != previous) {
    GameAudio_PlaySfx(0x42, 0, 0, 0);
    MissionsAlpha = 0.0f;
  } else {
    MissionsAlpha += FRAMETIME * 2.0f;
    if (MissionsAlpha > 1.0f) {
      MissionsAlpha = 1.0f;
    }
  }
  if (MissionSys != 0) {
    for (index = 0; index < ((MISSIONSYS *)MissionSys)->count; ++index) {
      MissionIconScale[index] =
          SeekValF(MissionIconScale[index],
                   index == MissionMenuSelection ? 1.0f : 0.0f, 5.0f);
    }
    UpdateMissionIconX((MISSIONSYS *)MissionSys, 0);
  }
}

struct IconDrawName;
struct nuhspecial_s;
struct Unk4b7890Player {
  char pad0[0x1e8];
  u64 collision_identity_mask; // 0x1e8
  u64 collision_contact_mask;  // 0x1f0
  char pad1f8[4];
  u32 b1fc; // 0x1fc
  char pad200[0x24c - 0x200];
  i8 player_index; // 0x24c
  char pad24d[0x257 - 0x24d];
  u8 dead; // 0x257
  char pad258[0x1144 - 0x258];
  IconDrawName *icon_name; // 0x1144
  char pad1148[0x1648 - 0x1148];
};
extern Unk4b7890Player *Player[];

struct MS_SAVE {
  u8 pad00[0x7c60];
  f32 best_times[20]; // 0x7c60
  u8 completed[20];   // 0x7cb0
};
// GLOBAL: LEGOBATMAN 0x009c59cc
extern MS_SAVE *g_unk009c59cc;
// GLOBAL: LEGOBATMAN 0x00ab092c
extern i32 g_unk00ab092c; // gold brick for mission
// GLOBAL: LEGOBATMAN 0x00941624
extern f32 MissionIconBaseSize;
// GLOBAL: LEGOBATMAN 0x00941628
extern f32 MissionIconSelectedSize;
// GLOBAL: LEGOBATMAN 0x00941634
extern f32 MissionIconY;
// GLOBAL: LEGOBATMAN 0x00941638
extern f32 MissionNameY;
// GLOBAL: LEGOBATMAN 0x0094163c
extern f32 MissionNameScale;
// GLOBAL: LEGOBATMAN 0x00941640
extern f32 MissionBestBrickX;
// GLOBAL: LEGOBATMAN 0x00941644
extern f32 MissionBestTimeX;
// GLOBAL: LEGOBATMAN 0x00941648
extern f32 MissionBestTimeY;
// GLOBAL: LEGOBATMAN 0x0094164c
extern f32 MissionBestTimeScale;
// GLOBAL: LEGOBATMAN 0x0093e9e4
extern f32 HubEpisodeTitleY;
// GLOBAL: LEGOBATMAN 0x009437e8
extern f32 g_unk009437e8; // drop-in alpha
// GLOBAL: LEGOBATMAN 0x00943810
extern f32 g_unk00943810; // player icon size
// GLOBAL: LEGOBATMAN 0x00943814
extern f32 g_unk00943814; // player icon x
// GLOBAL: LEGOBATMAN 0x009cda80
extern i16 MissionMenuInstructionText;
// GLOBAL: LEGOBATMAN 0x009cd8bc
extern i16 g_unk009cd8bc;
// GLOBAL: LEGOBATMAN 0x009cd878
extern "C" i16 g_unk009cd878;
// GLOBAL: LEGOBATMAN 0x009cda70
extern i16 g_unk009cda70;
// GLOBAL: LEGOBATMAN 0x009cda6c
extern i16 g_unk009cda6c;
// GLOBAL: LEGOBATMAN 0x009cd8c4
extern i16 g_unk009cd8c4;
// GLOBAL: LEGOBATMAN 0x00aca814
extern i16 HubFreePlayModel[2];

void Hub_DrawImportantBrick(i32 object, f32 x, f32 y, f32 alpha, i32 count,
                            i32 total);
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
              u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha);
extern "C" int NuSPrintf(char *buf, char *fmt, ...);
void FUN_0061f8f0(i32 id, IconDrawName *name, f32 x, f32 y, f32 z, f32 scale,
                  i32 special_index, f32 alpha_a, f32 alpha_b, i32 draw_icon,
                  nuhspecial_s *special);
void DrawPlayerIconPrompts(i32 active0, i32 select0, f32 alpha0, i32 other0,
                           i32 back0, i32 alternate0, i32 selecting0,
                           i32 active1, i32 select1, f32 alpha1, i32 other1,
                           i32 back1, i32 alternate1, i32 selecting1);

// from saga-pc legogame/missions.cpp
// FUNCTION: LEGOBATMAN 0x004b6f50
void MenuDrawMissions(MENU *menu) {
  f32 alpha;
  f32 opacity;
  f32 size;
  f32 absolute_x;
  i32 i;
  char time[64];
  char text[64];
  i32 select0;
  i32 back0;
  i32 status0;
  i32 select1;
  i32 back1;
  i32 status1;
  char *temp3;
  if (MenuStopDraw) {
    return;
  }
  alpha = MenuAlpha;
  temp3 = TTab[MissionSys->missions[MissionMenuSelection].name_id];
  SmartTextEx(temp3, 0.0f, MissionNameY, 1.0f, MissionNameScale,
              MissionNameScale, MissionNameScale, 0, 255, 191, 0, 1.7f, 1, 0, 0,
              (i32)(128.0f * MissionsAlpha * alpha));
  SmartTextEx(TTab[MissionMenuInstructionText], 0.0f, 0.525f, 1.0f,
              MissionNameScale, MissionNameScale, MissionNameScale, 0, 255, 255,
              255, 1.25f, 1, 0, 0, (i32)(96.0f * alpha));
  if (g_unk009c59cc->completed[MissionMenuSelection] != 0) {
    opacity = alpha * MissionsAlpha;
    if (opacity > 0.0f) {
      if (g_unk00ab092c != 0) {
        Hub_DrawImportantBrick(0xb5, MissionBestBrickX, HubEpisodeTitleY + 0.1f,
                               opacity, -1, -1);
      }
      Text_MakeTime(g_unk009c59cc->best_times[MissionMenuSelection], 0, 1, 1,
                    time);
      NuSPrintf(text, "~0(~2%s~0)", time);
      Text3DEx(text, MissionBestTimeX, MissionBestTimeY, 1.0f,
               MissionBestTimeScale, MissionBestTimeScale, MissionBestTimeScale,
               0, 0, 255, 0, (u8)(opacity * 128.0f));
    }
  }
  for (i = 0; i < MissionSys->count; ++i) {
    opacity = (MissionIconScale[i] * 0.3f + 0.7f) * alpha;
    absolute_x = NuFabs(MissionIconX[i] - 0.0f);
    if (!(absolute_x > 1.0f)) {
      if (absolute_x > 0.5f) {
        opacity *= 1.0f - (absolute_x - 0.5f) * 2.0f;
      }
      if (opacity > 0.0f) {
        FUN_0061f8f0(MissionSys->missions[i].find_character, 0, MissionIconX[i],
                     MissionIconY, 0.0f,
                     MissionIconBaseSize +
                         MissionIconScale[i] *
                             (MissionIconSelectedSize - MissionIconBaseSize),
                     g_unk009c59cc->completed[i] != 0 ? 0x87 : 0x86, opacity,
                     (i == MissionMenuSelection && menu_flash ? 0.7f : 1.0f) *
                         opacity,
                     1, 0);
      }
    }
  }
  size = MissionActivePlayer[0] ? 1.0f : g_unk009437e8;
  FUN_0061f8f0(HubFreePlayModel[0], Player[0] ? Player[0]->icon_name : 0,
               -g_unk00943814, STATSPOSY, 0.0f, g_unk00943810, 0x85, size, size,
               1, 0);
  size = MissionActivePlayer[1] ? 1.0f : g_unk009437e8;
  FUN_0061f8f0(HubFreePlayModel[1], Player[1] ? Player[1]->icon_name : 0,
               g_unk00943814, STATSPOSY, 0.0f, g_unk00943810, 0x84, size, size,
               1, 0);
  if (MissionActivePlayer[0] != 0 && MissionActivePlayer[1] != 0) {
    const i16 select = g_unk009cd8bc;
    const i16 back = g_unk009cd878;
    const i16 status = g_unk009cda70;
    const i16 unselect = g_unk009cd8c4;
    if (MissionSelected(0) != 0) {
      select0 = -1;
      back0 = unselect;
      status0 = g_unk009cda6c;
    } else {
      select0 = select;
      back0 = back;
      status0 = status;
    }
    if (MissionSelected(1) != 0) {
      select1 = -1;
      back1 = unselect;
      status1 = g_unk009cda6c;
    } else {
      select1 = select;
      back1 = back;
      status1 = status;
    }
  } else {
    select0 = select1 = g_unk009cd8bc;
    back0 = back1 = g_unk009cd878;
    status0 = status1 = g_unk009cda70;
  }
  DrawPlayerIconPrompts(MissionActivePlayer[0], select0, 1.0f, -1, back0, -1,
                        status0, MissionActivePlayer[1], select1, 1.0f, -1,
                        back1, -1, status1);
}

struct MENU {
  f32 menu_time;
};

struct WORLDINFO_s;
void FUN_0060eff0(WORLDINFO_s *world);
void PlaySfx(char *name, nuvec_s *position);
// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *g_unk00960894;
// GLOBAL: LEGOBATMAN 0x00ab088c
extern i32 BonusWinFlag;

// FUNCTION: LEGOBATMAN 0x004b7640
void MenuUpdateEndMission(MENU *menu) {
  if (menu->menu_time >= 5.0f) {
    FUN_0060eff0(g_unk00960894);
  } else if (menu->menu_time >= 1.5f && BonusWinFlag == 0) {
    PlaySfx("Victory", 0);
    BonusWinFlag = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x004b76b0
void MenuDrawEndMission(MENU *menu) {
  char text[32];
  i32 index;
  f32 remaining;
  if (MenuStopDraw != 0) {
    return;
  }
  if (MissionSys->state == 2) {
    if ((f64)NuFmod(g_unk00a96020, 0.3f) < (f64)0.2f) {
      index = MissionSys->active_mission->index;
      remaining = (f32)(i32)MissionSys->missions[index].time - g_unk00a95fd0;
      if (remaining < 0.0f) {
        remaining = 0.0f;
      }
      Text_MakeTime(remaining, 0, 1, 1, text);
      Text3D(text, 0.0f, STATSPOSY, 1.0f, 0.6f, 0.6f, 0.6f, 0, 255, 191, 0);
    }
  } else {
    i32 colour_a = 255;
    i32 colour_b = 63;
    if (menu_flash != 0) {
      colour_a = 191;
      colour_b = 31;
    }
    SmartText(TTab[g_unk009cd70c], 0.0f, STATSPOSY, 1.0f, 1.0f, 1.0f, 1.0f, 0,
              colour_a, colour_b, 0, 1.7f, 1);
  }
}

struct Unk4b7890Obj {
  char pad0[0x1d];
  u8 mode;
};
void SetBonusWinner(i32 player);
extern "C" void NewMenuBatte(i32 a, i32 b, i32 c);
void ClearUnk5d31f0Slots(void);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

// FUNCTION: LEGOBATMAN 0x004b7890
void FUN_004b7890(Unk4b7890Obj *obj, i32 mode, i32 b) {
  if (netclient == 0 || b == 0) {
    obj->mode = mode;
    SetBonusWinner(qrand() / 0x8000);
    if (Player[BonusWinner] == 0 || !(Player[BonusWinner]->b1fc & 0x80))
      BonusWinner = BonusWinner == 0;
    BonusWinFlag = 0;
    NewMenuBatte(9, -1, -1);
    ClearUnk5d31f0Slots();
    if (mode == 3)
      GameAudio_PlaySfx(0x39, 0, 0, 0);
  }
}

struct Unk4b7950Arg {
  char pad0[4];
  i16 *p4; // 0x04
  f32 f8;  // 0x08
  char padc[0x11];
  u8 mode; // 0x1d
};
i32 GetMenuID();
extern i32 HIGHGAMEOBJECT;
extern Unk4b7890Player *Obj;
extern "C" Unk4b7890Player *FindGameObject(i32 id, u32 a, u32 b, u32 c, u32 d);

// FUNCTION: LEGOBATMAN 0x004b7950
void FUN_004b7950(Unk4b7950Arg *system) {
  Unk4b7890Player *target;
  Unk4b7890Player *candidate;
  u64 mask;
  i32 index;
  target = FindGameObject(*system->p4, 0, 0, 1, 0);
  if (system->f8 < 3.0f) {
    return;
  }
  if (GetMenuID() == 9) {
    return;
  }
  if (target != 0) {
    mask = target->collision_identity_mask;
  } else {
    mask = 0;
    for (index = 0; index < HIGHGAMEOBJECT; ++index) {
      candidate = &Obj[index];
      if ((candidate->b1fc & 1) != 0 && (candidate->b1fc & 0x1000) != 0 &&
          candidate->dead == 0 && candidate->player_index == -1) {
        mask |= candidate->collision_identity_mask;
      }
    }
  }
  for (index = 0; index < 8; ++index) {
    candidate = Player[index];
    if (candidate != 0 && (candidate->b1fc & 0x80) != 0 &&
        (candidate->collision_contact_mask & mask) != 0) {
      if (netclient != 0) {
        return;
      }
      system->mode = 2;
      SetBonusWinner(qrand() / 0x8000);
      if (Player[BonusWinner] == 0 ||
          ((Player[BonusWinner]->b1fc & 0x80) == 0)) {
        BonusWinner = BonusWinner == 0;
      }
      BonusWinFlag = 0;
      NewMenuBatte(9, -1, -1);
      ClearUnk5d31f0Slots();
      return;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004b7af0
void Unk_004b7af0(void) {}
