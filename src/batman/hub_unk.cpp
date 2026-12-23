// batman/, file unknown: hub functions near Hub_Reset.

#include "../gameapi/area_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_unk.h"
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00492660
static void NuMtxSetRotationYInline(f32 *m, i32 a);

// FUNCTION: LEGOBATMAN 0x004927b0
static void NuMtxRotateXInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004928b0
static void NuMtxRotateYInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x004929b0
static void NuMtxRotateZInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00492130
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00492160
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00492180
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x004921c0
static i16 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x00492350
static i16 NuACos(f32 cos) { return 0x4000 - NuASin(cos); }
// Keeps NuACos alive and static until its caller is known.
i32 Unk_InlineUser_00492350(f32 a, f32 b) { return NuACos(a) + NuACos(b); }
// FUNCTION: LEGOBATMAN 0x00492380
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00492440
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00492460
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x004925a0
static void NuMtxSetRotationXInline(f32 *m, i32 a);

struct DOOR_s *Door_FindByName(struct WORLDINFO_s *world, char *name);
GameObject_s *Unk0044c930(AISYS_s *aisys, char *name);

enum HubSwitchMode {};

// GLOBAL: LEGOBATMAN 0x009c9728
void *g_unk009c9728;
// GLOBAL: LEGOBATMAN 0x009c9720
i32 g_unk009c9720;
// GLOBAL: LEGOBATMAN 0x009c9724
f32 g_unk009c9724;

// Three {GameObject_s*, special} pairs at 0x009c9134, 0x10 apart.
// GLOBAL: LEGOBATMAN 0x009c9134
GameObject_s *g_unk009c9134;
// GLOBAL: LEGOBATMAN 0x009c9138
extern nuhspecial_s g_unk009c9138;
// GLOBAL: LEGOBATMAN 0x009c9144
GameObject_s *g_unk009c9144;
// GLOBAL: LEGOBATMAN 0x009c9148
extern nuhspecial_s g_unk009c9148;
// GLOBAL: LEGOBATMAN 0x009c9154
GameObject_s *g_unk009c9154;
// GLOBAL: LEGOBATMAN 0x009c9158
extern nuhspecial_s g_unk009c9158;

struct __declspec(align(16)) NUVEC4 {
  f32 x;
  f32 y;
  f32 z;
  f32 w;

  void NormaliseXYZ();
};

struct Unk00492ab0 {
  Unk00492ab0();
};
// FUNCTION: LEGOBATMAN 0x00492ab0
Unk00492ab0::Unk00492ab0() {}

struct Vec4FromVec3 {
  f32 x, y, z, w;
  Vec4FromVec3 *Set(f32 *v);
};

// FUNCTION: LEGOBATMAN 0x00492ac0
Vec4FromVec3 *Vec4FromVec3::Set(f32 *v) {
  f32 b = v[1];
  f32 c = v[2];
  x = v[0];
  y = b;
  z = c;
  w = 1.0f;
  return this;
}

struct Vec4Rot_492b00 {
  f32 x, y, z, w;
  Vec4Rot_492b00 *Rot(const Vec4Rot_492b00 *o);
};

// FUNCTION: LEGOBATMAN 0x00492b00
Vec4Rot_492b00 *Vec4Rot_492b00::Rot(const Vec4Rot_492b00 *o) {
  f32 a = o->y;
  f32 b = o->z;
  f32 c = o->w;
  x = o->x;
  y = a;
  z = b;
  w = c;
  return this;
}

// FUNCTION: LEGOBATMAN 0x00492b50
void NUVEC4::NormaliseXYZ() { NuVec4NormInline(&x, &x); }

struct Byte5Setter {
  char pad0[5];
  char v;
  void Set(char c);
};

struct Vec4Copy_492b70 {
  float x, y, z, w;
  Vec4Copy_492b70 *Assign(const Vec4Copy_492b70 *o);
};

// FUNCTION: LEGOBATMAN 0x00492b70
Vec4Copy_492b70 *Vec4Copy_492b70::Assign(const Vec4Copy_492b70 *o) {
  x = o->x;
  y = o->y;
  z = o->z;
  w = o->w;
  return this;
}

struct Vec3Add_492ba0 {
  float x, y, z;
  Vec3Add_492ba0 *Add(const Vec3Add_492ba0 *o);
};

// FUNCTION: LEGOBATMAN 0x00492ba0
Vec3Add_492ba0 *Vec3Add_492ba0::Add(const Vec3Add_492ba0 *o) {
  x = o->x + x;
  y = o->y + y;
  z = o->z + z;
  return this;
}

struct nuvec_s;
struct numtx_s;
void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);

struct Unk_00492bd0_s {
  Unk_00492bd0_s *Get();
};

// FUNCTION: LEGOBATMAN 0x00492bd0
Unk_00492bd0_s *Unk_00492bd0_s::Get() { return this; }

static void FUN_00492720(nuvec_s *m, i32 a);

struct Unk_00492be0_s {
  void Set(i32 a);
};

// FUNCTION: LEGOBATMAN 0x00492be0
void Unk_00492be0_s::Set(i32 a) { FUN_00492720((nuvec_s *)this, a); }

// FUNCTION: LEGOBATMAN 0x00492c00
nuvec_s *Unk_00492c00(nuvec_s *out, nuvec_s *v, numtx_s *m) {
  NUVEC4 tmp = {0.0f, 0.0f, 0.0f, 0.0f};
  NuVecMtxTransform(out, v, m);
  return out;
}

struct Unk_00492c80_s {
  i32 value; // 0x0
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x00492c80
void Unk_00492c80_s::Set(i32 v) { value = v; }

struct Unk_00492c90_s {
  u8 unk_00[0x4];
  u8 value; // 0x4
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x00492c90
void Unk_00492c90_s::Set(u8 v) { value = v; }

// FUNCTION: LEGOBATMAN 0x00492ca0
void Byte5Setter::Set(char c) { v = c; }

// GLOBAL: LEGOBATMAN 0x009c9130
static i32 g_unk009c9130;

struct GAMECAMERA_s;
extern GAMECAMERA_s *g_unk0095f624;
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);

struct Unk00492d90 {
  char pad0[0x38];
  f32 angle;
  char pad1[4];
  f32 one;
  void SetFromSin(f32 s);
};

struct Unk_00492d70_s {
  u8 unk_00[0x38];
  f32 value; // 0x38
  void Set(f32 v);
};

// FUNCTION: LEGOBATMAN 0x00492d70
void Unk_00492d70_s::Set(f32 v) { value = v; }

struct Unk_00492d80_s {
  u8 unk_00[0x40];
  f32 value; // 0x40
  void Set(f32 v);
};

// FUNCTION: LEGOBATMAN 0x00492d80
void Unk_00492d80_s::Set(f32 v) { value = v; }

// FUNCTION: LEGOBATMAN 0x00492d90
inline void Unk00492d90::SetFromSin(f32 s) {
  i16 a = 0x4000 - NuASin(s);
  angle = (f32)a * 0.0054931640625;
  one = 1.0f;
}

struct __declspec(align(16)) Vec3Tmp_492cb0 {
  f32 x, y, z, w;
};
struct Unk00492cb0 {
  char pad0[0x10];
  f32 x, y, z, w;
  void SetPos(const f32 *v);
};

// FUNCTION: LEGOBATMAN 0x00492cb0
inline void Unk00492cb0::SetPos(const f32 *v) {
  Vec3Tmp_492cb0 t;
  t.x = v[0];
  t.y = v[1];
  t.z = v[2];
  x = t.x;
  y = t.y;
  z = t.z;
  w = 1.0f;
}

struct Unk00492d00 {
  char pad0[0x20];
  f32 x, y, z, w;
  void SetPos(const f32 *v);
};

// FUNCTION: LEGOBATMAN 0x00492d00
inline void Unk00492d00::SetPos(const f32 *v) {
  Vec3Tmp_492cb0 t;
  t.x = v[0];
  t.y = v[1];
  t.z = v[2];
  x = t.x;
  y = t.y;
  z = t.z;
  w = 1.0f;
}

struct Unk_00492d50_s {
  u8 unk_00[0x30];
  f32 a; // 0x30
  f32 b; // 0x34
  void Set(f32 x, f32 y);
};

// FUNCTION: LEGOBATMAN 0x00492d50
void Unk_00492d50_s::Set(f32 x, f32 y) {
  a = x;
  b = y;
}

struct Vec3_492de0 {
  f32 x, y, z;
};
struct Unk_00492de0_s {
  u8 unk_00[0x48];
  Vec3_492de0 value; // 0x48
  void Set(const Vec3_492de0 *v);
};

// FUNCTION: LEGOBATMAN 0x00492de0
void Unk_00492de0_s::Set(const Vec3_492de0 *v) { value = *v; }

i32 Customiser_GetSlotState_00610300(i32 i);

struct Unk_00492e00_s {
  u8 unk_00[0x8];
  f32 value; // 0x8
  void Set(f32 v);
};

// FUNCTION: LEGOBATMAN 0x00492e00
void Unk_00492e00_s::Set(f32 v) { value = v; }

struct Unk_00492e10_s {
  Unk_00492e10_s *Get();
};

// FUNCTION: LEGOBATMAN 0x00492e10
Unk_00492e10_s *Unk_00492e10_s::Get() { return this; }

// FUNCTION: LEGOBATMAN 0x00492e20
i32 Unk_00492e20(i32 i) { return Customiser_GetSlotState_00610300(i) == 2; }

// FUNCTION: LEGOBATMAN 0x00492e40
i32 Hub_AnyCustomiserSlotState2() {
  return Customiser_GetSlotState_00610300(0) == 2 ||
         Customiser_GetSlotState_00610300(1) == 2;
}

// FUNCTION: LEGOBATMAN 0x00492e70
void Unk_00492e70(f32 duration, i32 mode) {
  GameCam_Blend(g_unk0095f624, duration, 0.0f, mode);
}

extern i32 g_unk009cf570;
extern i32 g_unk009cf574;
extern i32 g_unk009cf578;
extern i32 g_unk009cf57c;
extern f32 m_noFocusCameraTime;

// FUNCTION: LEGOBATMAN 0x00492ea0
i32 Unk_00492ea0(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00492eb0
i32 FUN_00492eb0(void) { return g_unk009cf570; }

// FUNCTION: LEGOBATMAN 0x00492ec0
void FUN_00492ec0(i32 a, i32 b) {
  if (a == 0) {
    g_unk009cf57c = 0;
    g_unk009cf578 = 0;
  }
  if (b != 0 && a != 0 && g_unk009cf578 == 0 && g_unk009cf57c == 0) {
    g_unk009cf57c = 1;
    g_unk009cf578 = 1;
  }
  if (a != 0) {
    if (g_unk009cf570 != 0) {
      g_unk009cf574 = b;
      g_unk009cf570 = a;
      return;
    }
  } else {
    m_noFocusCameraTime = 0.0f;
  }
  GameCam_Blend(g_unk0095f624, 1.2f, 0.0f, 1);
  g_unk009cf574 = b;
  g_unk009cf570 = a;
}

struct Unk_00492f80_s {
  u8 unk_00[0x954];
  i32 value; // 0x954
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00492f80
i32 Unk_00492f80_s::Get() { return value; }

// GLOBAL: LEGOBATMAN 0x009c5870
extern i32 g_unk009c5870;

// FUNCTION: LEGOBATMAN 0x00492f90
i32 FUN_00492f90(void) { return g_unk009c5870 == 0; }

// FUNCTION: LEGOBATMAN 0x00492fa0
i32 FUN_00492fa0(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00492fb0
bool Hub_HasUnk009c9130() { return g_unk009c9130 != 0; }

void *CutScene_Find(void *cutscene_sys, char *name);
extern void *g_unk009c971c;

extern i32 FreePlay;
extern char *LDataList;
extern char *ADataList;
extern char *EDataList;
extern char *CurLevelData;
extern char *PrevLevelData;

// FUNCTION: LEGOBATMAN 0x00492fc0
void HubSelectLevelFromEvent(void) {
  if (FreePlay == 0 && CurLevelData[0xab] != -1 &&
      *(char *)(ADataList + CurLevelData[0xab] * 0xbc + 0x8f) == 0 &&
      CurLevelData[0xaa] != -1 &&
      *(i32 *)(EDataList + CurLevelData[0xaa] * 0x20 + 0x1c) != 0) {
    PrevLevelData = CurLevelData;
    CurLevelData =
        LDataList +
        *(i16 *)(*(char **)(EDataList + CurLevelData[0xaa] * 0x20 + 0x1c) +
                 0x60) *
            0x150;
  }
}
// write it here

// FUNCTION: LEGOBATMAN 0x00493060
void Unk_SetCutscene(char *name) {
  if (name) {
    g_unk009c971c = CutScene_Find(g_unk00960894->cutscene_sys, name);
  } else {
    g_unk009c971c = 0;
  }
}

extern i32 g_unk009c9f68;
extern i32 g_unk009ca990;
extern f32 g_unk00a97d74;
void *NewCutScene(void *info, void *system, char *name, i32 extra);
void BackupMenu(void);
struct HubFadeType {
  i32 type;
};
struct HubFadeSystem {
  i32 SetFade(HubFadeType const &type, u32 frames);
  void SetStage(char stage);
};
extern HubFadeSystem g_unk00a97d6c;

// FUNCTION: LEGOBATMAN 0x004930a0
void Hub_StartLevelEntry(char *level) {
  i32 flag = 0;
  if (level[0xab] >= 0) {
    flag = *(i32 *)(ADataList + level[0xab] * 0xbc + 0x7c) & 0x800000;
  }
  CurLevelData = level;
  HubSelectLevelFromEvent();
  g_unk009c9f68 = 0;
  if (flag == 0 && g_unk009c971c != 0) {
    *(i16 *)((char *)g_unk009c971c + 0xf4) = *(i16 *)(CurLevelData + 0x62);
    CurLevelData = 0;
    NewCutScene(g_unk009c971c, *(void **)((char *)g_unk00960894 + 0x2af0), 0,
                0);
    if (g_unk0099e384 != 0) {
      do {
        BackupMenu();
      } while (g_unk0099e384 != 0);
    }
  } else {
    g_unk009ca990 = 1;
    HubFadeType t;
    t.type = 6;
    g_unk00a97d6c.SetFade(t, 2);
    g_unk00a97d6c.SetStage(2);
    g_unk00a97d74 = 1.0f;
    g_unk0095f834 = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x004931b0
// 8 bytes short: the conditional name select is laid out differently around the
// push of g_unk00960894
void Hub_SignalSwitchHeroVillain(HubSwitchMode mode) {
  if (mode == 1)
    g_unk009c9728 = Door_FindByName(g_unk00960894, "door_from_arkham");
  else
    g_unk009c9728 = Door_FindByName(g_unk00960894, "door_to_arkham");
  if (g_unk009c9728) {
    g_unk009c9720 = mode;
    g_unk009c9724 = 0.0f;
  }
}

void Arcade_AIKilled(i32);

void Arcade_PlayerKilled(i32 player_index, i32 extra);

extern i32 Arcade;

#include <stddef.h>

void ResetForceBack(void);

void SetForceBack(GameObject_s *object, NUVEC *position, f32 radius, i32 type);

extern f32 HubForceBackRadius;

extern NUVEC HubForceBackPosition;

i32 Arcade_BothPlayersActive(void);

i32 GetMenuID();

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legogame/hub.cpp

struct HubAreaEntry {
  i32 active;
  char pad4[0x30];
  i32 *key;
  char pad38[8];
};
struct HubAreaHdr {
  i32 active;
  char pad4[0x30];
  i32 *key;
  char pad38[8];
};
struct HUBAREAINFO *HubAreaInfo_Get();

extern char *CDataList;
extern char *GCDataList;
extern i16 g_unk009363b4;
extern i16 g_unk009363b8;
extern i32 g_unk0096068c[2];
extern i32 HIGHGAMEOBJECT;
extern char *g_unk00ab364c;
extern "C" i32 Collection_Got(i32 id);
struct APICHARACTERMODEL *APICharacterLoaded(i32 character_id);

// FUNCTION: LEGOBATMAN 0x00493210
i32 Hub_FindFreeCharacter() {
  for (i32 i = 0; i < CHARCOUNT; i++) {
    if ((*(u32 *)(GCDataList + i * 0x240 + 0x148) & 0x200000) &&
        !(*(u32 *)(CDataList + i * 0x48 + 4) & 0x4002000) &&
        i != g_unk009363b4 && i != g_unk009363b8 && Collection_Got(i) &&
        APICharacterLoaded(i) && i != g_unk0096068c[0] &&
        i != g_unk0096068c[1]) {
      i32 n = HIGHGAMEOBJECT;
      i32 j = 0;
      if (n > 0) {
        char *o = g_unk00ab364c;
        do {
          if (o && *(i16 *)(o + 0x15b0) == i)
            goto next;
          j++;
          o += 0x1648;
        } while (j < n);
      }
      return i;
    }
  next:;
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00493320
i32 Hub_HasAreaKey(i32 key) {
  HubAreaEntry *e = (HubAreaEntry *)HubAreaInfo_Get();
  if (e && e->active) {
    do {
      if (e->key && *e->key == key)
        return 1;
      e++;
    } while (e->active);
  }
  return 0;
}

struct TIMER;
extern TIMER JoinInTimer;
extern const char *g_unk00acaff8;
extern char Door_ExitName[];
extern f32 g_unk00a97d70;
extern i32 g_unk009c90a4;
extern i32 g_unk009cac58;
void MenuReset(void);
void ResetTimer(TIMER *timer, f32 reset_time);
i32 StartDoorPositions(void);
void NewGameMode();

struct HubSpecialView {
  char pad0[0x14];
  void **specials;        // 0x14
  HubSpecialView *parent; // 0x18
  char pad1c[0x70 - 0x1c];
  u8 count; // 0x70
};
extern "C" void NuSpecialSetVisibility(void *special, i32 visible);

extern char *g_unk009c59cc;
extern void **g_unk009ca180;
void FUN_005cd0b0(void *buildit);

struct HubE64 {
  int a;
  char pad[0x30];
  void **p34;
  char pad2[0x8];
};

// FUNCTION: LEGOBATMAN 0x00493360
void HubBuildits_Update() {
  int i = 0;
  int bit = 0;
  HubE64 *info = (HubE64 *)HubAreaInfo_Get();
  if (info != 0 && info[0].a != 0) {
    do {
      void **q = info[i].p34;
      if (q != 0) {
        if (*(u8 *)(g_unk009c59cc + 0x7bd8) & (1 << bit))
          FUN_005cd0b0(*q);
        bit++;
      }
      i++;
    } while (info[i].a != 0);
  }
  if (*(u8 *)(g_unk009c59cc + 0x7bd8) & 0x80) {
    if (g_unk009ca180 != 0)
      FUN_005cd0b0(*g_unk009ca180);
  }
}

// FUNCTION: LEGOBATMAN 0x00493400
static void Hub_SetSpecialsVisible(HubSpecialView *obj, i32 limit) {
  i32 i;
  if (obj->parent != 0)
    obj = obj->parent;
  for (i = 0; i < obj->count; i++) {
    if (obj->specials[i] != 0) {
      if (i < limit)
        NuSpecialSetVisibility((char *)obj->specials[i] + 4, 1);
      else
        NuSpecialSetVisibility((char *)obj->specials[i] + 4, 0);
    }
  }
}

void Hub_SetSpecialsVisible_User(HubSpecialView *obj, i32 limit) {
  Hub_SetSpecialsVisible(obj, limit);
}

i32 GizmoGetOutput(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 output, i32 a);
void GizmoActivate(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 active, i32 b);
void GizmoSetVisibility(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 visible, i32 b);

struct HubGizmoEntry {
  HubSpecialView *view;
};

struct HubE70 {
  int a;
  char pad[0x30];
  HubGizmoEntry *p34;
  char pad2[0x8];
};

// FUNCTION: LEGOBATMAN 0x00493470
static void FUN_00493470(WORLDINFO_s *world) {
  i32 i = 0;
  i32 bit = 0;
  const i32 gold_bricks = *(u8 *)(g_unk009c59cc + 0x7bd6);
  HubE70 *info = (HubE70 *)HubAreaInfo_Get();
  if (info != 0) {
    for (; info[i].a != 0; ++i) {
      HubGizmoEntry *gizmo = info[i].p34;
      if (gizmo == 0) {
        continue;
      }
      if (GizmoGetOutput(world->gizmoSys2b0c, (GIZMO_s *)gizmo, 0, 0) == 0) {
        gizmo = info[i].p34;
        HubSpecialView *buildit = gizmo->view;
        if (buildit->count <= gold_bricks) {
          if ((*(u8 *)((char *)buildit + 0x7e) & 1) == 0) {
            GizmoActivate(world->gizmoSys2b0c, (GIZMO_s *)gizmo, 1, 0);
          }
        } else {
          GizmoSetVisibility(world->gizmoSys2b0c, (GIZMO_s *)gizmo, 0, 0);
          Hub_SetSpecialsVisible(buildit, gold_bricks);
        }
      }
      if (GizmoGetOutput(world->gizmoSys2b0c, (GIZMO_s *)info[i].p34, 0, 0) !=
          0) {
        *(u8 *)(g_unk009c59cc + 0x7bd8) |= (u8)(1 << bit);
      }
      ++bit;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004935c0
void FUN_004935c0() {
  MenuReset();
  ResetTimer(&JoinInTimer, 0.0f);
  NuStrCpy(Door_ExitName, g_unk00acaff8);
  StartDoorPositions();
  NewGameMode();
  g_unk00a97d70 = 1.0f;
  g_unk009c90a4 = 0;
  g_unk009cac58 = 1;
}

struct AREADATA_s;
struct COLLECTION_s;
COLLECTION_s *VehicleArea_GetCollection(AREADATA_s *area);
struct Unk49b2e0Inner {
  i16 f0;
  char pad2[0x1c - 2];
  i16 f1c;
};
struct Unk49b2e0Area {
  Unk49b2e0Inner *f0;
  char pad4[0x16 - 4];
  u8 f16;
};
// GLOBAL: LEGOBATMAN 0x009c58b8
extern Unk49b2e0Area g_unk009c58b8;
extern char *g_unk00aca554;

// FUNCTION: LEGOBATMAN 0x00493630
static COLLECTION_s *Unk_00493630(i32 area) {
  if (g_unk00aca554[area * 0xbc + 0x7c] & 1) {
    return VehicleArea_GetCollection(
        (AREADATA_s *)(g_unk00aca554 + area * 0xbc));
  }
  return (COLLECTION_s *)&g_unk009c58b8;
}

// Keeps Unk_00493630 alive and static until its caller is in this file.
COLLECTION_s *Unk_InlineUser_00493630(i32 *areas) {
  Unk_00493630(areas[0]);
  return Unk_00493630(areas[1]);
}

extern i32 hub_new_level;
extern char *LDataList;
extern char *ADataList;
extern char *g_unk009c59cc;
extern i32 g_unk009c90b8;
extern i32 g_unk009c90ac;

// FUNCTION: LEGOBATMAN 0x00493660
void FUN_00493660() {
  i32 area = *(char *)(LDataList + hub_new_level * 0x150 + 0xab);
  if ((*(i32 *)(ADataList + area * 0xbc + 0x7c) & 0x1000) == 0 &&
      *(char *)(g_unk009c59cc + area * 12 + 0x77db) != 0) {
    g_unk009c90b8 = 1;
  } else {
    g_unk009c90b8 = 0;
  }
  g_unk009c90ac = 0;
}

// FUNCTION: LEGOBATMAN 0x004942b0
void fun_00476210() {
  if (GetMenuID() == -1 && Arcade_BothPlayersActive() == 0) {
    SetForceBack(NULL, &HubForceBackPosition, HubForceBackRadius, 4);
  } else {
    ResetForceBack();
  }
}

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOBATMAN 0x004942f0
void Arcade_Kill(i32 player_index, i32 killed_player) {
  if (Arcade != 0 && (player_index == 0 || player_index == 1)) {
    if ((killed_player == 0 || killed_player == 1)) {
      Arcade_PlayerKilled(player_index, 0);
    } else if (killed_player == -1) {
      Arcade_AIKilled(player_index);
    }
  }
}

#include <stddef.h>

// TCS layout, from saga-pc gameapi/gui/apimenu.h
typedef struct menu_s {     // size 0xe0
  f32 menu_time;            // 0x00
  f32 time_04;              // 0x04
  i16 selected_column;      // 0x08
  i16 selected_row;         // 0x0a
  i16 first_column;         // 0x0c
  i16 first_row;            // 0x0e
  i16 last_column;          // 0x10
  i16 last_row;             // 0x12
  i16 menu;                 // 0x14
  i8 previous_menu;         // 0x16
  i8 flags_17;              // 0x17
  f32 transition_time;      // 0x18
  f32 transition_duration;  // 0x1c
  f32 repeat_up_time;       // 0x20
  f32 repeat_down_time;     // 0x24
  f32 repeat_left_time;     // 0x28
  f32 repeat_right_time;    // 0x2c
  u8 repeat_up_count;       // 0x30
  u8 repeat_down_count;     // 0x31
  u8 repeat_left_count;     // 0x32
  u8 repeat_right_count;    // 0x33
  i32 selected_item;        // 0x34
  i32 selected_item_column; // 0x38
  i32 previous_item;        // 0x3c
  u32 buttons_held;         // 0x40
  u32 buttons_pressed;      // 0x44
  i32 column_count;         // 0x48
  i32 row_count;            // 0x4c
  i32 enter_state;          // 0x50
  i32 up_pressed;           // 0x54
  i32 down_pressed;         // 0x58
  i32 left_pressed;         // 0x5c
  i32 right_pressed;        // 0x60
  i32 confirm_pressed;      // 0x64
  i32 cancel_pressed;       // 0x68
  i32 up_held;              // 0x6c
  i32 down_held;            // 0x70
  i32 left_held;            // 0x74
  i32 right_held;           // 0x78
  u32 start_pressed;        // 0x7c
  u32 select_pressed;       // 0x80
  u32 action_04_pressed;    // 0x84
  u32 action_08_pressed;    // 0x88
  i32 draw_item;            // 0x8c
  f32 item_scale;           // 0x90
  f32 draw_x;               // 0x94
  f32 draw_y;               // 0x98
  f32 draw_z;               // 0x9c
  f32 draw_offset;          // 0xa0
  f32 centre_offset;        // 0xa4
  u8 reserved_a8[4];        // 0xa8
  i32 paused;               // 0xac
  i32 state_b0;             // 0xb0
  i32 state_b4;             // 0xb4
  i32 state_b8;             // 0xb8
  i32 state_bc;             // 0xbc
  i32 state_c0;             // 0xc0
  f32 *item_offsets;        // 0xc4
  f32 item_offset_scale;    // 0xc8
  u8 unknown_00cc[4];       // 0xcc
  f32 item_scale_x;         // 0xd0
  f32 item_spacing;         // 0xd4
  i32 input_disabled;       // 0xd8
  i32 state;                // 0xdc
} MENU;

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha);

extern i32 menu_flash;

extern i16 g_unk009cd788;

extern char **TTab;

// from saga-pc legogame/hub.cpp
void PlaySfx(char *name, struct nuvec_s *position);
extern char *g_unk00aca89c;

// FUNCTION: LEGOBATMAN 0x00494350
void Unk_00494350(MENU *menu) {
  if (menu->menu_time >= 5.0f) {
    g_unk00aca89c = (char *)g_unk00960894->current_level;
  } else if (menu->menu_time >= 1.5f && BonusWinFlag == 0) {
    PlaySfx("Victory", NULL);
    BonusWinFlag = 1;
  }
}

extern i32 g_unk009c9088;
extern i32 g_unk009c916c;
extern i32 g_unk009c9170;
extern i32 g_unk009c96c4;

// FUNCTION: LEGOBATMAN 0x004943c0
extern "C" void Arcade_DrawEndMenu(MENU *menu) {
  if (MenuStopDraw != 0) {
    return;
  }
  SmartTextEx(TTab[g_unk009cd788], 0.0f, STATSPOSY, 1.0f, 1.0f, 1.0f, 1.0f, 0,
              0, menu_flash ? 191 : 255, 0, 1.7f, 1, NULL, 0, 128);
}

// FUNCTION: LEGOBATMAN 0x00494450
void Unk_00494450(void) {
  g_unk009c9170 = 0;
  g_unk009c916c = *(char *)(LDataList + hub_new_level * 0x150 + 0xab);
  g_unk009c9088 = *(char *)(ADataList + g_unk009c916c * 0xbc + 0x8e);
  g_unk009c96c4 = 0;
  g_unk009c90a4 = 0;
}

struct APICHARACTERMODELLIST { // size 0x4
  i16 model_id;                // 0x0
  i16 unknown_02;              // 0x2
};

extern "C" i32 Collection_Got(i32 id);

extern u8 net_recievedFreePlayList;                  // 0x009cb358
extern i8 net_FreePlayModelCount;                    // 0x009cb359
extern APICHARACTERMODELLIST NetFreePlayModelList[]; // 0x009cb120
extern APICHARACTERMODELLIST FreePlayModelList[];    // 0x009ca018
extern APICHARACTERMODELLIST fplist[];               // 0x009c9188
// GLOBAL: LEGOBATMAN 0x009c9180
static i32 fpcount;
extern i32 NextArea_FreePlay; // 0x00ab0884
extern i32 FreePlay;          // 0x00ab0894

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOBATMAN 0x00494c70
i32 HubCopyNetworkFreePlayList(void) {
  if (net_recievedFreePlayList == 0) {
    return 0;
  }
  fpcount = 0;
  for (i32 i = 0; i < net_FreePlayModelCount; ++i) {
    FreePlayModelList[i] = NetFreePlayModelList[i];
    if (Collection_Got(NetFreePlayModelList[i].model_id) != 0) {
      fplist[fpcount++] = NetFreePlayModelList[i];
    }
  }
  fplist[fpcount].model_id = -1;
  if (fpcount > 3) {
    for (i32 shuffle = 0; shuffle < 64; ++shuffle) {
      i32 first = qrand() / (0xffff / (fpcount - 2) + 1);
      const i32 second = qrand() / (0xffff / (fpcount - 3) + 1);
      const i32 second_index = (second + first) % (fpcount - 2) + 2;
      first += 2;
      const APICHARACTERMODELLIST saved = fplist[first];
      fplist[first] = fplist[second_index];
      fplist[second_index] = saved;
    }
  }
  NextArea_FreePlay = 1;
  FreePlay = 1;
  return 1;
}

// GLOBAL: LEGOBATMAN 0x009ca950
extern i32 FreePlayModelCount;
// GLOBAL: LEGOBATMAN 0x009ca014
extern i32 FreePlayResidentCount;
// GLOBAL: LEGOBATMAN 0x009ca158
extern i32 FreePlayBonusCount;
struct HubCollectionView {
  void *list;
  u16 pad4;
  u16 count;
};
// GLOBAL: LEGOBATMAN 0x009c591c
extern HubCollectionView MiniKitCollection;
// GLOBAL: LEGOBATMAN 0x00ab36f8
extern i16 PlayerList[2];
i32 InCollectList_Index(i32 id, void *list, i32 count);
void MakeFreePlayModelList(i32 first, i32 second, i32 area, i32 a, i32 b);

struct HubFreeLevel { // size 0x150
  u8 pad0[0xab];
  i8 area_index; // 0xab
  u8 padac[0x150 - 0xac];
};
struct HubFreeArea { // size 0xbc
  u8 pad0[0x7c];
  u32 flags; // 0x7c
  u8 pad80[0xbc - 0x80];
};
struct HubFreeChar { // size 0x48
  u32 unknown_00;
  u32 model_flags; // 0x4
  u8 pad8[0x48 - 8];
};

// FUNCTION: LEGOBATMAN 0x004949e0
static void Hub_MakeFreePlayList(i32 first_model, i32 second_model) {
  fpcount = 0;
  const i32 area = ((HubFreeLevel *)LDataList)[hub_new_level].area_index;
  MakeFreePlayModelList(first_model, second_model, area, -1, 1);
  if ((((HubFreeArea *)ADataList)[area].flags & 5) == 5) {
    for (i32 index = 0; index < FreePlayModelCount; ++index) {
      const i32 model = FreePlayModelList[index].model_id;
      if ((((HubFreeChar *)CDataList)[model].model_flags & 0x4000000) == 0 ||
          InCollectList_Index(model, MiniKitCollection.list,
                              MiniKitCollection.count) == -1 ||
          model == PlayerList[0] || model == PlayerList[1] ||
          Collection_Got(model) == 0) {
        continue;
      }
      fplist[fpcount++] = FreePlayModelList[index];
    }
  } else {
    const i32 count = FreePlayResidentCount + FreePlayBonusCount;
    for (i32 offset = 0; offset < count; ++offset) {
      const i32 index = offset + 2;
      const i32 model = FreePlayModelList[index].model_id;
      if (model == -1) {
        break;
      }
      if (area != -1) {
        if ((((HubFreeArea *)ADataList)[area].flags & 1) != 0) {
          if ((((HubFreeChar *)CDataList)[model].model_flags & 0x2000) == 0) {
            continue;
          }
        } else if ((((HubFreeChar *)CDataList)[model].model_flags & 0x2000) !=
                   0) {
          continue;
        }
      }
      if (Collection_Got(model) != 0) {
        fplist[fpcount++] = FreePlayModelList[index];
      }
    }
  }
  fplist[fpcount].model_id = -1;
  if (fpcount > 3) {
    for (i32 shuffle = 0; shuffle < 64; ++shuffle) {
      i32 first = qrand() / (0xffff / (fpcount - 2) + 1);
      const i32 second = qrand() / (0xffff / (fpcount - 3) + 1);
      const i32 second_index = (second + first) % (fpcount - 2) + 2;
      first += 2;
      const APICHARACTERMODELLIST saved = fplist[first];
      fplist[first] = fplist[second_index];
      fplist[second_index] = saved;
    }
  }
}

struct HUBAREAINFO;
HUBAREAINFO *HubAreaInfo_FindFromAreaIndex(i32 index);
extern i32 g_unk009c910c;
extern i32 g_unk009c96f4;

struct Customiser {
  static i32 LoadAll(WORLDINFO_s *);
  static void Draw3D();
};

extern f32 FRAMETIME;
extern u16 HubIconWibbleAngle[4];
extern f32 HubIconWibbleTime[4];
extern i32 HubIconWibbleRate[4];
// FUNCTION: LEGOBATMAN 0x00494e10
// from saga-pc legogame/hub.cpp
void HubUpdateIconWibble(void) {
  for (i32 i = 0; i < 4; ++i) {
    const f32 remaining = HubIconWibbleTime[i] - FRAMETIME;
    HubIconWibbleTime[i] = remaining;
    if (remaining <= 0) {
      HubIconWibbleRate[i] =
          (i32)(qrand() * (1.0f / 65535.0f) * 262144.0 - 131072.0);
      HubIconWibbleTime[i] = (f32)(qrand() * (1.0f / 65535.0f) * 2.0 + 1.0);
    }
    HubIconWibbleAngle[i] = (u16)(i32)((f64)HubIconWibbleAngle[i] +
                                       (f64)HubIconWibbleRate[i] * FRAMETIME);
  }
}

struct HubFreePlayEntry {
  i16 id;
  u8 pad2[0x1c - 2];
};
struct HubFreePlayCollection {
  HubFreePlayEntry *list;
  u16 columns;
  u16 count;
};
// The pad and its menu button state, one per player.
struct HubPadSlot {
  char *pad;
  u32 held;
  u32 pressed;
  u32 left_held;
  u32 left_pressed;
  u8 pad14[0x60 - 0x14];
};
struct AREADATA_s;
struct COLLECTION_s;
struct LEVELDATA;
COLLECTION_s *VehicleArea_GetCollection(AREADATA_s *area);
LEVELDATA *Area_FindNextPlayLevel(i32 levelIdx);
int DivCeil(int a, int b);
void MenuRepeat(i32 *held, i32 *repeat, f32 *repeat_time, u8 *repeat_count,
                f32 interval, f32 elapsed);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void InitChallenge(i32 area);
float SeekLinearF(float current, float target, float step);
void BackupMenu(void);
extern i32 hub_new_level;
extern char *LDataList;
extern char *ADataList;
extern i32 g_unk009c96b0;
// GLOBAL: LEGOBATMAN 0x009c9124
extern i32 g_unk009c9124;
// GLOBAL: LEGOBATMAN 0x009c90bc
extern f32 g_unk009c90bc;
// GLOBAL: LEGOBATMAN 0x009c90a0
extern f32 g_unk009c90a0;
// GLOBAL: LEGOBATMAN 0x009c96b8
extern f32 g_unk009c96b8[2];
// GLOBAL: LEGOBATMAN 0x009c9104
extern f32 g_unk009c9104[2];
// GLOBAL: LEGOBATMAN 0x009c9174
extern i32 g_unk009c9174[2];
// GLOBAL: LEGOBATMAN 0x009c911c
extern i32 g_unk009c911c[2];
extern i16 HubFreePlayModel[2];
extern u8 g_unk00aca818[];
// GLOBAL: LEGOBATMAN 0x00a96388
extern HubPadSlot g_unk00a96388[2];
extern u32 g_unk0095f740;
extern u32 g_unk0095f744;
extern u32 g_unk0095f748;
extern u32 g_unk0095f74c;
extern u32 g_unk0095f778;
extern u32 g_unk0095f77c;
// GLOBAL: LEGOBATMAN 0x009cacb0
extern f32 g_unk009cacb0[2];
// GLOBAL: LEGOBATMAN 0x009caca8
extern f32 g_unk009caca8[2];
// GLOBAL: LEGOBATMAN 0x009cacdc
extern f32 g_unk009cacdc[2];
// GLOBAL: LEGOBATMAN 0x009cac94
extern f32 g_unk009cac94[2];
// GLOBAL: LEGOBATMAN 0x009cacd8
extern u8 g_unk009cacd8[2];
// GLOBAL: LEGOBATMAN 0x009cade8
extern u8 g_unk009cade8[2];
// GLOBAL: LEGOBATMAN 0x009cacc8
extern u8 g_unk009cacc8[2];
// GLOBAL: LEGOBATMAN 0x009cac8c
extern u8 g_unk009cac8c[2];
extern f32 g_unk0093f584;
// GLOBAL: LEGOBATMAN 0x009cb33c
extern i32 netclient;
extern i32 g_unk009c9180;
extern i32 g_unk009c96ac;
extern i32 g_unk009c90b8;
extern i32 g_unk009c90a4;
extern char *g_unk00aca89c;
extern i32 g_unk009c5974;
extern i32 NextArea_FreePlay;
extern i32 FreePlay;
extern i32 Arcade;
// GLOBAL: LEGOBATMAN 0x00ad1168
extern i32 g_unk00ad1168[2];

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOBATMAN 0x00494f30
void Unk_00494f30(void) {
  HubFreePlayCollection *collection;
  const i32 area = g_unk009c96b0;
  if (*(u8 *)(ADataList + area * 0xbc + 0x7c) & 1) {
    collection = (HubFreePlayCollection *)VehicleArea_GetCollection(
        (AREADATA_s *)(ADataList + area * 0xbc));
  } else {
    collection = (HubFreePlayCollection *)&g_unk009c58b8;
  }
  const i32 count = collection->count;
  const i32 columns = collection->columns;
  i32 player;
  if (g_unk009c96b8[0] > 0.0f) {
    g_unk009c96b8[0] -= FRAMETIME;
  }
  if (g_unk009c96b8[1] > 0.0f) {
    g_unk009c96b8[1] -= FRAMETIME;
  }
  HubUpdateIconWibble();
  switch (g_unk009c9124) {
  case 0:
    g_unk009c90bc += FRAMETIME;
    if (g_unk009c90bc >= g_unk009c90a0) {
      g_unk009c90bc = 0.0f;
      g_unk009c9124 = 1;
      g_unk009c90a0 = 0.0f;
      for (player = 0; player < 2; ++player) {
        g_unk009c9174[player] = InCollectList_Index(
            HubFreePlayModel[player], collection->list, collection->count);
        if (g_unk009c9174[player] == -1) {
          g_unk009c9174[player] = player;
          if (player == 1 && g_unk009c9174[0] == 1) {
            g_unk009c9174[1] = 0;
          }
        }
        g_unk009c911c[player] = 0;
      }
    }
    break;
  case 1: {
    i32 exit = 0;
    const i32 rows = DivCeil(count, columns);
    i32 confirmed = 0;
    i32 active = 0;
    for (player = 0; player < 2; ++player) {
      const i32 other = (player - 1) & 1;
      i32 select = 0;
      i32 cancel = 0;
      const i32 previous = g_unk009c9174[player];
      i32 index = previous;
      if (g_unk00aca818[player] != 0) {
        if (*(u32 *)(g_unk00a96388[player].pad + 0x78) & g_unk0095f778) {
          select = 1;
        } else if (*(u32 *)(g_unk00a96388[player].pad + 0x78) & g_unk0095f77c) {
          cancel = 1;
        } else if (g_unk009c911c[player] == 0) {
          const u32 held =
              g_unk00a96388[player].left_held | g_unk00a96388[player].held;
          const u32 pressed = g_unk00a96388[player].left_pressed |
                              g_unk00a96388[player].pressed;
          i32 up = g_unk0095f740 & pressed;
          i32 up_held = g_unk0095f740 & held;
          i32 down = g_unk0095f744 & pressed;
          i32 down_held = g_unk0095f744 & held;
          i32 left = g_unk0095f748 & pressed;
          i32 left_held = g_unk0095f748 & held;
          i32 right = g_unk0095f74c & pressed;
          i32 right_held = g_unk0095f74c & held;
          if (up && down) {
            up = down = 0;
          }
          if (left && right) {
            left = right = 0;
          }
          if (up_held && down_held) {
            up_held = down_held = 0;
          }
          if (left_held && right_held) {
            left_held = right_held = 0;
          }
          MenuRepeat(&up_held, &up, &g_unk009cacb0[player],
                     &g_unk009cacd8[player], 0.1f, FRAMETIME);
          MenuRepeat(&down_held, &down, &g_unk009caca8[player],
                     &g_unk009cade8[player], 0.1f, FRAMETIME);
          MenuRepeat(&left_held, &left, &g_unk009cacdc[player],
                     &g_unk009cacc8[player], 0.1f, FRAMETIME);
          MenuRepeat(&right_held, &right, &g_unk009cac94[player],
                     &g_unk009cac8c[player], 0.1f, FRAMETIME);
          if (up) {
            do {
              index -= columns;
              if (index < 0) {
                index += rows * columns;
                if (index >= count) {
                  index -= columns;
                }
              }
            } while (collection->list[index].id == HubFreePlayModel[other]);
          } else if (down) {
            do {
              index += columns;
              if (index >= count) {
                if (index < rows * columns) {
                  index += columns;
                }
                index -= rows * columns;
              }
            } while (collection->list[index].id == HubFreePlayModel[other]);
          } else if (left) {
            do {
              i32 column = index % columns - 1;
              if (column < 0) {
                column += columns;
              }
              index = index / columns * columns + column;
              if (index >= count) {
                index = count - 1;
              }
            } while (collection->list[index].id == HubFreePlayModel[other]);
          } else if (right) {
            do {
              i32 column = index % columns + 1;
              if (column >= columns) {
                column -= columns;
              }
              const i32 start = index / columns * columns;
              index = start + column;
              if (index >= count) {
                index = start;
              }
            } while (collection->list[index].id == HubFreePlayModel[other]);
          }
        }
        ++active;
        if (g_unk009c911c[player] >= 2) {
          ++confirmed;
        }
        if (select) {
          switch (g_unk009c911c[player]) {
          case 1:
            if (g_unk009c96b8[player] <= 0.0f) {
              g_unk009c911c[player] = 2;
              GameAudio_PlaySfx(0x43, NULL, 0, 0);
            }
            break;
          case 0:
            if (g_unk009c96b8[player] <= 0.0f && g_unk009c911c[player] == 0) {
              const i32 model = collection->list[g_unk009c9174[player]].id;
              if (Collection_Got(model) != 0) {
                g_unk009c911c[player] = 1;
                g_unk009c96b8[player] = g_unk0093f584;
                GameAudio_PlaySfx(0x43, NULL, 0, 0);
              } else {
                GameAudio_PlaySfx(0x45, NULL, 0, 0);
              }
            }
            break;
          }
        }
        if (cancel) {
          switch (g_unk009c911c[player]) {
          case 2:
            if (g_unk00aca818[other] != 0 &&
                g_unk009c911c[other] < g_unk009c911c[player]) {
              g_unk009c911c[player] = 1;
              GameAudio_PlaySfx(0x44, NULL, 0, 0);
            }
            break;
          case 1:
            if (g_unk009c96b8[player] <= 0.0f) {
              g_unk009c9104[player] = 0.0f;
              g_unk009c911c[player] = 0;
              g_unk009c96b8[player] = g_unk0093f584;
              GameAudio_PlaySfx(0x44, NULL, 0, 0);
            }
            break;
          case 0:
            if (g_unk009c96b8[player] <= 0.0f) {
              exit = 1;
            }
            break;
          }
        }
        if (index != previous) {
          g_unk009c9174[player] = index;
          HubFreePlayModel[player] = collection->list[index].id;
          GameAudio_PlaySfx(0x42, NULL, 0, 0);
          g_unk009c9104[player] = 0.0f;
        }
      }
    }
    if (confirmed == active) {
      if (netclient == 0) {
        Hub_MakeFreePlayList(HubFreePlayModel[0], HubFreePlayModel[1]);
      } else if (HubCopyNetworkFreePlayList() == 0) {
        break;
      }
      g_unk009c90bc = 0.0f;
      g_unk009c9124 = 3;
      g_unk009c90a0 = 1.0f;
    } else if (exit) {
      g_unk009c90bc = 0.0f;
      g_unk009c90a0 = 0.6f;
      g_unk009c9124 = 2;
      g_unk009c9180 = 0;
      GameAudio_PlaySfx(0x44, NULL, 0, 0);
      BackupMenu();
    }
    break;
  }
  case 3:
    g_unk009c90bc += FRAMETIME;
    if (g_unk009c90bc >= g_unk009c90a0) {
      g_unk009c9124 = 4;
      g_unk009c90bc = 0.0f;
      g_unk009c90a0 = 1.5f;
    }
    break;
  case 4:
    g_unk009c90bc += FRAMETIME;
    if (g_unk009c90bc >= g_unk009c90a0) {
      g_unk009c5974 = 1;
      NextArea_FreePlay = 1;
      FreePlay = 1;
      if (g_unk009c96ac == 0) {
        if (g_unk009c90b8 == 2) {
          InitChallenge(*(i8 *)(g_unk00aca89c + 0xab));
        }
      } else if (g_unk009c96ac == 1 && g_unk009c90a4 != 0) {
        Arcade = 1;
        g_unk00ad1168[0] = 0;
        g_unk00ad1168[1] = 0;
      }
      Hub_StartLevelEntry((char *)Area_FindNextPlayLevel(
          *(i16 *)(LDataList + hub_new_level * 0x150 + 0x62)));
    }
    break;
  case 2:
    g_unk009c90bc += FRAMETIME;
    if (g_unk009c90bc >= g_unk009c90a0) {
      FUN_004935c0();
    }
    break;
  }
  for (player = 0; player < 2; ++player) {
    if (g_unk009c9124 == 1) {
      g_unk009c9104[player] =
          SeekLinearF(g_unk009c9104[player], 1.0f, FRAMETIME + FRAMETIME);
    } else {
      g_unk009c9104[player] = 0.0f;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00495d20
void FUN_00495d20(WORLDINFO_s *wi, i32 unused) { Customiser::LoadAll(wi); }

extern "C" void *memset(void *, int, unsigned int);
// Raw view of the hub's WORLDINFO_s: only what the mini-kit code touches.
struct HubMkLevel {
  u16 pad0[0x62 / 2];
  i16 id; // 0x62
};
struct MINIKIT;
struct HubMkWorld {
  u32 pad0[0x12c / 4];
  HubMkLevel *current_level; // 0x12c
  u32 pad130[(0x29c8 - 0x130) / 4];
  MINIKIT **minikits; // 0x29c8, one per area
  u32 pad29cc[(0x2b0c - 0x29cc) / 4];
  void *gizmo_sys; // 0x2b0c
  u32 pad2b10[(0x2bf0 - 0x2b10) / 4];
  f32 *area_entries; // 0x2bf0, 0x80 bytes per area
};
extern i32 AREACOUNT;
extern void *g_unk009ca7a8;
extern void *g_unk009ca7ac;
extern i32 g_unk00ab39d0;
extern volatile i32 g_unk00ab39dc;
struct nulstnode_s *bgGetProcActive(void);
void MiniKit_Load(MINIKIT *minikit, i32 id, variptr_u *buf, variptr_u *end,
                  i32 unused);
void MiniKit_InitPieces(MINIKIT *minikit, i32 count, variptr_u *buf,
                        variptr_u *end);

// FUNCTION: LEGOBATMAN 0x00495d30
void Unk_00495d30(HubMkWorld *w, variptr_u *buf, variptr_u *end) {
  i32 i;
  u32 mask;
  u32 size;
  buf->addr = (buf->addr + 3) & ~3u;
  w->area_entries = (f32 *)buf->void_ptr;
  buf->addr = (AREACOUNT * 0x80 + 3 + buf->addr) & ~3u;
  w->minikits = (MINIKIT **)buf->void_ptr;
  size = AREACOUNT * 4;
  memset(w->minikits, 0, size);
  buf->addr += size;
  for (i = 0; i < AREACOUNT; i++) {
    w->minikits[i] = 0;
  }
  mask = 0;
  if (w->current_level != 0) {
    if (w->current_level == g_unk009ca7a8) {
      mask = 0x8000;
    } else if (w->current_level == g_unk009ca7ac) {
      mask = 0x4000;
    }
  }
  for (i = 0; i < AREACOUNT; i++) {
    i32 count;
    i32 id;
    u32 flags;
    if (bgGetProcActive() != 0 && g_unk00ab39dc == w->current_level->id &&
        g_unk00ab39d0 != 0) {
      return;
    }
    flags = ((AREADATA *)ADataList)[i].flags;
    if ((mask & flags) == 0) {
      if ((flags & 0x100) != 0) {
        count = 0xf;
      } else {
        count = (flags & 0x10) != 0 ? 10 : 0;
      }
      id = ((AREADATA *)ADataList)[i].minikit_id;
      if (count > 0 && id != -1) {
        w->minikits[i] = (MINIKIT *)buf->void_ptr;
        buf->addr += 0x18;
        MiniKit_Load(w->minikits[i], id, buf, end, 0);
        if (*(i32 *)w->minikits[i] != 0) {
          MiniKit_InitPieces(w->minikits[i], count, buf, end);
          ((char *)w->minikits[i])[9] = (char)i;
        } else {
          w->minikits[i] = 0;
          buf->addr -= 0x18;
        }
      }
    }
  }
}

// GLOBAL: LEGOBATMAN 0x0096685c
extern f32 g_unk0096685c;
extern char *CDataList;
i32 FUN_0073c990(f64 v);
i32 NuAtan2D(f32 dx, f32 dy);
struct GameObject_s;
struct GIZMOSYS_s;
struct GIZMO_s;
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 flags);
extern "C" i32 ShadowInfo(void);
void *GizmoGetPos(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo);
extern f32 g_unk00852224;
extern f64 g_unk00851338;
// Raw views for the hub area entry setup.
struct HubAreaBox {
  u32 pad0[4];
  f32 a10;
  f32 pad14;
  f32 a18;
  f32 a1c;
  u32 pad20;
  f32 a24;
};
struct HubAreaBoxRef {
  HubAreaBox *box;
};
struct HubPosHolder {
  u32 pad0[2];
  f32 *pos; // 0x8, position at +0xc
};
struct HubAreaEnt {
  f32 x, y, z; // 0x00
  f32 f0c, f10;
  i32 r14, r18, r1c, r20, r24, r28, r2c, r30;
  i16 ang; // 0x34
  i16 s36, s38, s3a;
  u8 b3c, b3d;
  i8 shadow; // 0x3e
  u8 pad3f;
  u32 pad40[(0x6c - 0x40) / 4];
  f32 f6c, f70, f74, f78;
  u32 pad7c;
};
struct HubAreaInfo95f40 {
  u32 pad0[0xe];
  HubAreaBoxRef *gizmo; // 0x38
  HubPosHolder *holder; // 0x3c
};

// FUNCTION: LEGOBATMAN 0x00495f40
void Unk_00495f40(HubMkWorld *w) {
  HubAreaEnt *e = (HubAreaEnt *)w->area_entries;
  i32 i;
  if (e != 0 && (i = 0, 0 < AREACOUNT)) {
    do {
      HubAreaInfo95f40 *info =
          (HubAreaInfo95f40 *)HubAreaInfo_FindFromAreaIndex(i);
      u32 *p;
      i32 ang;
      f32 h;
      e->y = g_unk00852224;
      e->f0c = 0.0f;
      e->f10 = 0.0f;
      e->shadow = -1;
      if (info != 0 && info->gizmo != 0) {
        HubAreaBox *b = info->gizmo->box;
        ang = NuAtan2D(b->a1c - b->a10, b->a24 - b->a18) + 0x8000;
      } else {
        ang = qrand();
      }
      e->ang = (i16)ang;
      if (g_unk009c9130 == 0 && info != 0) {
        if (info->gizmo != 0) {
          p = (u32 *)GizmoGetPos((GIZMOSYS_s *)w->gizmo_sys,
                                 (GIZMO_s *)info->gizmo);
          if (p != 0) {
            ((u32 *)e)[0] = p[0];
            ((u32 *)e)[1] = p[1];
            ((u32 *)e)[2] = p[2];
          }
        } else if (info->holder != 0) {
          p = (u32 *)(info->holder->pos + 3);
          ((u32 *)e)[0] = p[0];
          ((u32 *)e)[1] = p[1];
          ((u32 *)e)[2] = p[2];
        }
      }
      h = GameShadow(0, (nuvec_s *)e, 5.0f, -1);
      if (h != g_unk00851338) {
        e->y = h;
        e->shadow = (i8)ShadowInfo();
        if (e->shadow < 0 || e->shadow >= 0x20) {
          e->shadow = -1;
        }
      }
      e->r14 = qrand();
      e->r1c = qrand();
      e->r24 = qrand();
      e->r2c = qrand();
      e->r18 = (i32)(i64)(qrand() * (1.0f / 65535.0f) * 5461.0 + 5461.0);
      e->r20 = (i32)(i64)(qrand() * (1.0f / 65535.0f) * 5461.0 + 5461.0);
      e->r28 = (i32)(i64)(qrand() * (1.0f / 65535.0f) * 5461.0 + 5461.0);
      e->r30 = (i32)(i64)(qrand() * (1.0f / 65535.0f) * 10922.0 + 10922.0);
      e->f74 = 0.0f;
      e->f6c = 0.0f;
      e->f78 = 0.0f;
      e->s3a = e->ang;
      e->f70 = 0.0f;
      e->s36 = 0;
      e->s38 = 0;
      e->b3d = 0;
      e->b3c = 0;
      i++;
      e++;
    } while (i < AREACOUNT);
  }
}

struct IconDrawName;
struct nuhspecial_s;
void FUN_0061f8f0(i32 id, IconDrawName *name, f32 x, f32 y, f32 z, f32 scale,
                  i32 special_index, f32 alpha_a, f32 alpha_b, i32 draw_icon,
                  nuhspecial_s *special);
i32 InCollectList_Index(i32 id, struct CollectEntry_s *list, i32 count);
struct HubCursorIcon {
  u8 pad0[0x14];
  f32 grid_x; // 0x14
  f32 grid_y; // 0x18
};
struct HubCursorCollection {
  HubCursorIcon *list; // 0x0
  u8 pad4[2];
  u16 count; // 0x6
  u8 pad8[8];
  f32 scale; // 0x10
};

extern i16 HubFreePlayModel[2];
extern u16 HubIconWibbleAngle[4];
extern u8 g_unk00aca818[];
extern u8 *g_unk00ab0578;
// GLOBAL: LEGOBATMAN 0x009c911c
extern i32 g_unk009c911c[2];
extern f32 g_unk00943810;
// GLOBAL: LEGOBATMAN 0x009c96b8
extern f32 g_unk009c96b8[2];
// GLOBAL: LEGOBATMAN 0x0093f584
extern f32 g_unk0093f584;
// GLOBAL: LEGOBATMAN 0x0093ea68
static f32 g_unk0093ea68 = 0.16f;

// STUB: LEGOBATMAN 0x004959d0
void HubDrawIconCursors(HubCursorCollection *collection, i32 active_cursors,
                        f32 alpha, f32 scale) {
  if (alpha <= 0.0f || scale < -0.0f) {
    return;
  }
  f32 z = 0.0f;
  for (i32 player = 1; player >= 0; --player) {
    i32 model = HubFreePlayModel[player];
    const i32 index =
        InCollectList_Index(model, collection->list, collection->count);
    if (index == -1) {
      continue;
    }
    if (Collection_Got(model) == 0) {
      model = -1;
    }
    const i32 frame = player != 0 ? 0x84 : 0x85;
    if (active_cursors != 0 && g_unk00aca818[player] != 0) {
      z = (f32)(z - 0.0024999999441206455);
      f32 size = g_unk0093ea68;
      if (g_unk00ab0578 != NULL && g_unk00ab0578[0xc] != 0) {
        size = (f32)(size * 0.875);
      }
      const f64 ratio = collection->scale / 0.675000011920929;
      size = (f32)(size * ratio);
      if (g_unk009c96b8[player] > 0.0f) {
        f32 progress = g_unk009c96b8[player] / g_unk0093f584;
        if (g_unk009c911c[player] == 0) {
          progress = 1.0f - progress;
        }
        size = (f32)(size *
                     (1.0 -
                      (NuSinApprox(0x4000 - (i32)(progress * -32768.0)) + 1.0) *
                          0.5));
      } else if (g_unk009c911c[player] != 0) {
        size = 0.0f;
      }
      size *= scale;
      if (size > 0.0f) {
        const f32 offset = (f32)(ratio * 0.009999999776482582);
        FUN_0061f8f0(model, NULL,
                     collection->list[index].grid_x +
                         offset * NuSinApprox(HubIconWibbleAngle[player * 2]),
                     collection->list[index].grid_y +
                         offset *
                             NuSinApprox(HubIconWibbleAngle[player * 2 + 1]),
                     z, size, frame, alpha, alpha, 1, NULL);
      }
    } else {
      FUN_0061f8f0(model, NULL, collection->list[index].grid_x,
                   collection->list[index].grid_y, 0.0f,
                   collection->scale * g_unk00943810 * scale, frame, alpha,
                   alpha, 1, NULL);
    }
  }
}

struct HubMiniKit {
  nuvec_s position;      // 0x00
  f32 scale;             // 0x0c
  f32 scale_target;      // 0x10
  i32 phase_x;           // 0x14
  i32 rate_x;            // 0x18
  i32 phase_y;           // 0x1c
  i32 rate_y;            // 0x20
  i32 phase_z;           // 0x24
  i32 rate_z;            // 0x28
  i32 phase_rotation;    // 0x2c
  i32 rate_rotation;     // 0x30
  u16 rotation;          // 0x34
  u16 rotation_velocity; // 0x36
  u16 tilt;              // 0x38
  u16 target_rotation;   // 0x3a
  u8 displayed_count;    // 0x3c
  u8 target_count;       // 0x3d
  i8 shadow_surface;     // 0x3e
  u8 pad3f;
  nuvec_s center; // 0x40
  nuvec_s min;    // 0x4c
  nuvec_s max;    // 0x58
  f32 radius;     // 0x64
  f32 height;     // 0x68
  f32 offset_x;   // 0x6c
  f32 offset_z;   // 0x70
  f32 velocity_x; // 0x74
  f32 velocity_z; // 0x78
  f32 glow;       // 0x7c
};

// FUNCTION: LEGOBATMAN 0x004961e0
// index in eax in the original.
static i32 Unk_004961e0(i32 idx, HubMkWorld *w) {
  const i32 id = *(i16 *)(ADataList + idx * 0xbc + 0x92);
  if (id == -1 || w->area_entries == 0) {
    return 0;
  }
  HubMiniKit *kit = &((HubMiniKit *)w->area_entries)[idx];
  HUBAREAINFO *info = HubAreaInfo_FindFromAreaIndex(idx);
  const f32 bottom = *(f32 *)(CDataList + id * 0x48 + 0x34);
  const f32 top = *(f32 *)(CDataList + id * 0x48 + 0x38);
  const f32 radius = *(f32 *)(CDataList + id * 0x48 + 0x30);
  kit->radius = radius;
  const f32 height = (top - bottom) / (radius * 2.0);
  kit->height = height;
  kit->center.x = kit->offset_x + kit->position.x;
  kit->center.z = kit->offset_z + kit->position.z;
  kit->center.y = (top + bottom) * 0.5 + kit->position.y;
  const f32 scale = kit->scale;
  kit->center.y +=
      (1.0 - (NuSinApprox(0x4000 - (i32)(scale * -32768.0)) + 1.0) * 0.5) *
      g_unk0096685c;
  kit->center.y += NuSinApprox(kit->phase_rotation) * 0.025f * scale;
  kit->center.y += info ? *(f32 *)((char *)info + 0x14) : 0.0f;
  kit->min.x = kit->center.x - radius;
  kit->max.x = kit->center.x + radius;
  kit->min.y = kit->center.y - height * radius;
  kit->max.y = kit->center.y + height * radius;
  kit->min.z = kit->center.z - radius;
  kit->max.z = kit->center.z + radius;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004963e0
i32 Unk_004963e0(void) {
  if (g_unk009c9130 != 0) {
    return g_unk009c96f4;
  }
  HUBAREAINFO *info = HubAreaInfo_FindFromAreaIndex(g_unk009c910c);
  if (info) {
    return *(i32 *)((char *)info + 0x3c);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00496420
void Unk_00496420(void) {}

void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
              u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
i32 FUN_0073c990(f64 v);
void FUN_0040150a(f32 x, f32 y, i32 w, i32 h, f32 a, f32 b, f32 c, i32 d);
extern f32 g_unk00966830;
extern f32 g_unk00966834;
extern f32 g_unk00966838;
extern f32 g_unk0093ea0c;

// GLOBAL: LEGOBATMAN 0x0096682c
extern f32 g_unk0096682c;
// GLOBAL: LEGOBATMAN 0x008513fc
extern f32 g_unk008513fc;
// GLOBAL: LEGOBATMAN 0x00a95ff0
extern f32 g_unk00a95ff0;
// GLOBAL: LEGOBATMAN 0x00a96020
extern f32 g_unk00a96020;
// GLOBAL: LEGOBATMAN 0x009c974c
extern i32 g_unk009c974c;
struct nuhspecial_s;
i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y,
                             f32 scale_z, u16 rotate_x, u16 rotate_y,
                             u16 rotate_z, nuhspecial_s *special,
                             i32 rotate_order);

int sprintf(char *buf, const char *fmt, ...);

// FUNCTION: LEGOBATMAN 0x00496440
static void Hub_DrawMiniKitCount(i32 count, f32 x, f32 y, i32 total,
                                 f32 alpha) {
  char buf[128];
  u16 ang;
  f32 v;
  const i32 idx = g_unk009c974c != 0 ? 0xb1 : 0xad;
  g_unk009c974c = 0;
  if (total == 1) {
    NuStrCpy(buf, count == total ? "$" : "X");
  } else {
    sprintf(buf, "%i/%i", count, total);
  }
  Text3DEx(buf, x, y, 1.0f, g_unk00966834 * g_unk0093ea0c, g_unk00966834,
           g_unk00966834, 0, 0xff, 0, 0x7f, (u8)(i32)(alpha * 128.0));
  ang = (u16)(i32)((f64)NuFmod(g_unk00a95ff0, g_unk008513fc) * 0.25 * 65536.0);
  v = NuSinApprox((i32)(i64)(alpha * 16384.0)) * g_unk0096682c;
  DrawPanel3DObjectNoAlpha(
      x, g_unk00966830 + y - g_unk00966838, 1.0f, v, v, v,
      (u16)(i32)(NuSinApprox(ang * 2) * 1820.0), ang, 0,
      (nuhspecial_s *)((char *)g_unk00960894->lev_objs + idx * 16), 2);
  if (idx == 0xad) {
    char *p = (char *)g_unk00960894->lev_objs;
    if (*(u8 *)(p + 0xaee) != 0) {
      DrawPanel3DObjectNoAlpha(
          x, g_unk00966830 + y - g_unk00966838, 1.0f, v, v, v, 0, 0,
          (u16)(i32)((f64)(NuFmod(g_unk00a96020, 15.0f)) / 15.0 * -65536.0),
          (nuhspecial_s *)(p + 0xae0), 2);
    }
    p = (char *)g_unk00960894->lev_objs;
    if (*(u8 *)(p + 0xafe) != 0) {
      DrawPanel3DObjectNoAlpha(
          x, g_unk00966830 + y - g_unk00966838, 1.0f, v, v, v, 0, 0,
          (u16)(i32)((f64)(NuFmod(g_unk00a96020, 15.0f)) / 15.0 * 65536.0),
          (nuhspecial_s *)(p + 0xaf0), 2);
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00943818
extern f32 g_unk00943818;

int sprintf(char *buf, const char *fmt, ...);

// FUNCTION: LEGOBATMAN 0x004968d0
void Hub_DrawImportantBrick(i32 object, f32 x, f32 y, f32 alpha, i32 count,
                            i32 total) {
  char text[32];
  u16 rotation =
      (u16)(i32)((f64)NuFmod(g_unk00a95ff0, g_unk008513fc) * 0.25 * 65536.0);
  f32 scale = NuSinApprox((i32)(i64)(alpha * 16384.0)) * g_unk00943818;
  if (object != -1) {
    DrawPanel3DObjectNoAlpha(
        x, g_unk00966830 + y - g_unk00966838, 1.0f, scale, scale, scale,
        (u16)(-910 - (i32)(NuSinApprox(rotation * 2) * -1820.0)), rotation, 0,
        (nuhspecial_s *)((char *)g_unk00960894->lev_objs + object * 16), 2);
  }
  if (count > -1 && total > -1) {
    if (total == 1) {
      NuStrCpy(text, count == total ? "$" : "X");
    } else {
      sprintf(text, "%i/%i", count, total);
    }
    Text3DEx(text, x, y, 1.0f, g_unk00966834 * g_unk0093ea0c, g_unk00966834,
             g_unk00966834, 0, 0xff, 0, 0x7f, (u8)(i32)(alpha * 128.0));
  }
}

struct InteractiveDisplay;
struct HubWmDisp;
struct InteractiveDisplayManager {
  static HubWmDisp *IsDisplayOfClassInteractiveMode(char const *name);
  static InteractiveDisplay *IsDisplayOfClassPresent(char const *name);
};

extern char *ADataList;
extern char *g_unk009c59cc;
extern f32 *HubAreaPanelX;
extern f32 HubEpisodeTitleY;
extern f32 HubEpisodeTitleSize;
extern f32 HubEpisodeSubtitleY;
extern f32 HubEpisodeSubtitleSize;
extern u8 HubEpisodeRed;
extern u8 HubEpisodeGreen;
extern u8 HubEpisodeBlue;
extern f32 HubTrueJediLabelOffset;
extern f32 HubTrueJediLabelScale;
extern f32 HubTrueJediLabelWidth;
extern u8 HubTrueJediLabelRed;
extern u8 HubTrueJediLabelGreen;
extern u8 HubTrueJediLabelBlue;
extern i32 HubTrueJediTypeAlpha;
extern i16 g_unk009cd8d8;
extern i16 g_unk009cd8dc;
extern i16 g_unk009cd728;
extern i32 g_unk00ab090c;
// GLOBAL: LEGOBATMAN 0x00ab0930
extern i32 g_unk00ab0930;
extern i32 g_unk00ab0968;
extern i32 EpGoldBrickCount;
extern i32 EpGoldBrickTotal;
extern i32 EpCharKitCount;
extern i32 EpCharKitTotal;
i32 Episode_CountOpenAreas(i32 episode, i32 area);

// from saga-pc legogame/hub.cpp (HubDrawAreaStats)
// FUNCTION: LEGOBATMAN 0x00496b60
void FUN_00496b60(f32 phase, i32 area_index, i32 flag) {
  if (InteractiveDisplayManager::IsDisplayOfClassPresent("WorldMap")) {
    return;
  }
  char *area = ADataList + area_index * 0xbc;
  const i32 alpha = (i32)(phase * 128.0);
  SmartTextEx(TTab[*(i16 *)(area + 0x78)], 0.0f, HubEpisodeSubtitleY, 1.0f,
              HubEpisodeSubtitleSize, HubEpisodeSubtitleSize,
              HubEpisodeSubtitleSize, 0, HubEpisodeRed, HubEpisodeGreen,
              HubEpisodeBlue, 1.7f, 1, NULL, 0, alpha);
  if (*(u8 *)(g_unk009c59cc + area_index * 12 + 0x77db) != 0 &&
      (*(u8 *)(area + 0x7c) & 4) == 0) {
    char text[128];
    f32 x;
    Episode_CountOpenAreas(*(i8 *)(area + 0x8e), area_index);
    if ((*(u8 *)(area + 0x7c) & 0x10) != 0) {
      if (g_unk00ab090c != 0) {
        x = HubAreaPanelX[1];
        if (x > -99.0f) {
          FUN_0040150a(x, HubEpisodeTitleY + g_unk00966830 - g_unk00966838, 100,
                       100, NuSinApprox((i32)(16384.0 * phase)), 1.0f, 1.0f, 0);
          NuStrCpy(text, *(u8 *)(g_unk009c59cc + area_index * 12 + 0x77d8) != 0
                             ? "$"
                             : "X");
          Text3DEx(text, x, HubEpisodeTitleY, 1.0f, g_unk00966834,
                   g_unk00966834, g_unk00966834, 0, 0xff, 0, 0x7f, alpha);
          SmartTextEx(TTab[g_unk009cd8d8], x,
                      HubTrueJediLabelOffset + HubEpisodeTitleY, 1.0f,
                      HubTrueJediLabelScale, HubTrueJediLabelScale,
                      HubTrueJediLabelScale, 0, HubTrueJediLabelRed,
                      HubTrueJediLabelGreen, HubTrueJediLabelBlue,
                      HubTrueJediLabelWidth, 1, NULL, 0,
                      (i32)(i64)((f32)HubTrueJediTypeAlpha * phase));
        }
        x = HubAreaPanelX[4];
        if (x > -99.0f) {
          FUN_0040150a(x, HubEpisodeTitleY + g_unk00966830 - g_unk00966838, 100,
                       100, NuSinApprox((i32)(16384.0 * phase)), 1.0f, 1.0f, 0);
          NuStrCpy(text, *(u8 *)(g_unk009c59cc + area_index * 12 + 0x77d9) != 0
                             ? "$"
                             : "X");
          Text3DEx(text, x, HubEpisodeTitleY, 1.0f, g_unk00966834,
                   g_unk00966834, g_unk00966834, 0, 0xff, 0, 0x7f, alpha);
          SmartTextEx(TTab[g_unk009cd8dc], x,
                      HubTrueJediLabelOffset + HubEpisodeTitleY, 1.0f,
                      HubTrueJediLabelScale, HubTrueJediLabelScale,
                      HubTrueJediLabelScale, 0, HubTrueJediLabelRed,
                      HubTrueJediLabelGreen, HubTrueJediLabelBlue,
                      HubTrueJediLabelWidth, 1, NULL, 0,
                      (i32)(i64)((f32)HubTrueJediTypeAlpha * phase));
        }
      } else {
        x = HubAreaPanelX[1];
        if (x > -99.0f) {
          FUN_0040150a(x, HubEpisodeTitleY + g_unk00966830 - g_unk00966838, 100,
                       100, NuSinApprox((i32)(16384.0 * phase)), 1.0f, 1.0f, 0);
          NuStrCpy(text,
                   *(u8 *)(g_unk009c59cc + area_index * 12 + 0x77d8) != 0 ||
                           *(u8 *)(g_unk009c59cc + area_index * 12 + 0x77d9) !=
                               0
                       ? "$"
                       : "X");
          Text3DEx(text, x, HubEpisodeTitleY, 1.0f, g_unk00966834,
                   g_unk00966834, g_unk00966834, 0, 0xff, 0, 0x7f,
                   (u8)(phase * 128.0));
        }
      }
      x = HubAreaPanelX[0];
      if (x > -99.0f) {
        Hub_DrawMiniKitCount(*(u8 *)(g_unk009c59cc + area_index * 12 + 0x77dd),
                             x, HubEpisodeTitleY, 10, phase);
      }
      x = HubAreaPanelX[2];
      if (x > -99.0f) {
        Hub_DrawImportantBrick(
            0xb4, x, HubEpisodeTitleY, phase,
            *(u8 *)(g_unk009c59cc + area_index * 12 + 0x77df) & 1, 1);
      }
    }
    if (g_unk00ab0930 > 0) {
      x = HubAreaPanelX[3];
      if (x > -99.0f) {
        Hub_DrawImportantBrick(0xb5, x, HubEpisodeTitleY, phase,
                               EpGoldBrickCount, EpGoldBrickTotal);
      }
    }
    if (g_unk00ab0968 != 0) {
      x = HubAreaPanelX[5];
      if (x > -99.0f) {
        g_unk009c974c = 1;
        Hub_DrawMiniKitCount(EpCharKitCount, x, HubEpisodeTitleY,
                             EpCharKitTotal, phase);
      }
    }
  } else if (*(i8 *)(area + 0x8f) != -1 &&
             (*(i32 *)(area + 0x7c) & 0x14) == 0x10) {
    char text[128];
    sprintf(text, "%s %i", TTab[g_unk009cd728], *(i8 *)(area + 0x8f) + 1);
    SmartTextEx(text, 0.0f, HubEpisodeTitleY, 1.0f, HubEpisodeTitleSize,
                HubEpisodeTitleSize, HubEpisodeTitleSize, 0, HubEpisodeRed,
                HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL, 0, alpha);
  }
}

// FUNCTION: LEGOBATMAN 0x00497870
static void Hub_DrawCounter(i32 cur, f32 x, f32 y, i32 max, f32 a) {
  char buf[32];
  NuSPrintf(buf, "%i/%i", cur, max);
  Text3DEx(buf, x, y, 1.0f, g_unk00966834 * g_unk0093ea0c, g_unk00966834,
           g_unk00966834, 0, 0xff, 0, 0x7f, (u8)(i32)(a * 128.0));
  FUN_0040150a(x, g_unk00966830 + y - g_unk00966838, 100, 100,
               NuSinApprox((i32)(i64)(a * 16384.0)), 1.0f, a, 0);
}

extern f32 HubEpisodeTitleY;
extern f32 HubEpisodeTitleSize;
extern f32 HubEpisodeSubtitleY;
extern f32 HubEpisodeSubtitleSize;
extern u8 HubEpisodeRed;
extern u8 HubEpisodeGreen;
extern u8 HubEpisodeBlue;
extern i16 g_unk009cd6c8;

// FUNCTION: LEGOBATMAN 0x004979c0
static void Hub_DrawSuperBonusStats(i32 index, f32 phase) {
  char title[128];
  HubAreaInfo_FindFromAreaIndex(index);
  char *area = ADataList + index * 0xbc;
  const i32 alpha = (i32)(i64)(phase * 128.0);
  f32 scale;
  char *text;
  i32 count;
  const u32 flags = *(u32 *)(area + 0x7c);
  if (flags & 0x4000) {
    count = *(u8 *)(g_unk009c59cc + 0x7bdc);
  } else if (flags & 0x8000) {
    count = *(u8 *)(g_unk009c59cc + 0x7bdd);
  } else {
    return;
  }
  if (count >= 15) {
    scale = HubEpisodeTitleSize;
    const i32 kit = *(i16 *)(area + 0x92);
    if (kit != -1 && *(i32 *)(CDataList + kit * 0x48) != -1 &&
        *(i32 *)(CDataList + kit * 0x48) != g_unk009cd6c8) {
      SmartTextEx(TTab[*(i32 *)(CDataList + kit * 0x48)], 0.0f,
                  HubEpisodeTitleY, 1.0f, HubEpisodeSubtitleSize,
                  HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, 0,
                  HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL,
                  0, alpha);
    }
    sprintf(title, "(%s)", TTab[*(i16 *)(area + 0x78)]);
    text = title;
  } else if (count > 0) {
    scale = HubEpisodeSubtitleSize;
    Hub_DrawCounter(count, 0.0f, HubEpisodeTitleY, 15, phase);
    text = TTab[*(i16 *)(area + 0x78)];
  } else {
    return;
  }
  if (scale > 0.0f && text != NULL) {
    SmartTextEx(text, 0.0f, HubEpisodeSubtitleY, 1.0f, scale, scale, scale, 0,
                HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL,
                0, alpha);
  }
}

// FUNCTION: LEGOBATMAN 0x00497e30
void Unk_00497e30(WORLDINFO_s *wi) {
  if (wi != NULL && wi->current_level != NULL &&
      (*(u32 *)((u8 *)wi->current_level + 0x64) & 0x8000000) != 0) {
    void *data = *(void **)((u8 *)wi + 0x53c4);
    if (data != NULL) {
      memset(data, 0, 0x7e18);
      *(void **)((u8 *)wi + 0x53c4) = 0;
    }
  }
}

// GLOBAL: LEGOBATMAN 0x009ca7a4
extern void *g_unk009ca7a4;
// GLOBAL: LEGOBATMAN 0x009ca7b4
extern void *g_unk009ca7b4;
// GLOBAL: LEGOBATMAN 0x009c9754
extern NuDynamicLight *g_unk009c9754;
// GLOBAL: LEGOBATMAN 0x009c9758
extern NuDynamicLight *g_unk009c9758;

// The second branch clears the first pointer, as in the original.
// FUNCTION: LEGOBATMAN 0x00497e90
void Unk_00497e90(WORLDINFO_s *wi) {
  if ((void *)wi->current_level != g_unk009ca7a4 &&
      (void *)wi->current_level != g_unk009ca7b4) {
    return;
  }
  if (g_unk009c9754) {
    NuDynamicLight::destroy(g_unk009c9754);
    g_unk009c9754 = 0;
  }
  if (g_unk009c9758) {
    NuDynamicLight::destroy(g_unk009c9758);
    g_unk009c9754 = 0;
  }
}

extern u32 g_unk0095f77c;
extern f32 g_unk009c96fc;
extern i32 g_unk009c9700;
extern i32 g_unk009c9708;
extern i32 g_unk009c96cc;
extern i32 g_unk009c910c;
extern f32 g_unk009cca78;
extern u8 *g_unk00aca594;
void Hint_CancelCurrent(void);
void MakeMenuPacket();

// STUB: LEGOBATMAN 0x00497c60
void FUN_00497c60(MENU *menu) {
  if (g_unk009c96fc <= 0.0f) {
    for (i32 i = 0; i < 2; i++) {
      if (g_unk00aca818[i] == 0) {
        continue;
      }
      if ((g_unk00a96388[i].pressed & g_unk0095f77c) != 0) {
        MakeMenuPacket();
        Hint_CancelCurrent();
        BackupMenu();
        g_unk009c9700 = 0;
      }
      if (menu->confirm_pressed != 0) {
        if (menu->selected_item == 0) {
          *(i32 *)(g_unk009c59cc + 0x7bd0) -= g_unk009c96cc;
          g_unk00aca594[g_unk009c910c * 12 + 7] |= 4;
          *(u8 *)(g_unk009c59cc + 0x7be0) += 1;
          g_unk009cca78 = 1.5f;
          g_unk009c9708 += 1;
          PlaySfx("Shop_BuyCheat", 0);
        }
        g_unk009c9700 = 0;
        BackupMenu();
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00497d70
void InitializeDummyChars(WORLDINFO_s *wi) {
  g_unk009c9134 = Unk0044c930(wi->aiSys2bf8, "dummychar_1");
  NuSpecialFind(wi->scn140, &g_unk009c9138, "batCar_door", 0);
  g_unk009c9144 = Unk0044c930(wi->aiSys2bf8, "dummychar_3");
  NuSpecialFind(wi->scn140, &g_unk009c9148, "batBoat_door", 0);
  g_unk009c9154 = Unk0044c930(wi->aiSys2bf8, "dummychar_5");
  NuSpecialFind(wi->scn140, &g_unk009c9158, "batWing_door", 0);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_hub_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
  v[2] = NuFabs(a);
  v[5] = NuFsign(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_hub_unk(f32 *v, f32 a, i32 i) {
  NuMtxRotateYInline(v + 16, i);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_3_hub_unk(f32 *v, f32 a, i32 i) {
  NuMtxSetRotationYInline(v + 64, i);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_004921c0(f32 a) { return NuASin(a); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_004927b0(f32 *v, i32 i) {
  NuMtxRotateXInline(v + 16, i);
  NuMtxRotateZInline(v + 16, i);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_004925a0(f32 *v, i32 i) {
  NuMtxSetRotationXInline(v + 64, i);
}

extern f32 goldbricktime;

extern f32 cointotaltime;

extern f32 statstime;

struct HubResetAreaData {
  u8 pad0[0x84];
  u8 area; // 0x84
  u8 pad85[0x8e - 0x85];
  i8 episode; // 0x8e
};
struct HubResetGizObj {
  u8 pad0[0xc8];
  u32 flags; // 0xc8
};
struct HubResetGizRef {
  HubResetGizObj *obj;
};
// HubAreaInfo_Get's entries, 0x40 bytes each.
struct HubResetArea {
  char *area; // 0x00
  u8 pad4[0x10 - 4];
  char *special; // 0x10
  u8 pad14[0x20 - 0x14];
  HubResetAreaData *areadata; // 0x20
  HubResetGizRef *gizmo;      // 0x24
  nuhspecial_s sp;            // 0x28
  u8 pad34[0x40 - 0x34];
};
// HubEpisodeInfo_Get's entries, 0x3c bytes each.
struct HubResetEpisode {
  i16 episode; // 0x00
  u8 pad2[0x14 - 2];
  u8 b14; // 0x14
  u8 pad15[0x1c - 0x15];
  HubResetGizRef *gizmo; // 0x1c
  nuhspecial_s sp;       // 0x20
  u8 pad2c[0x3c - 0x2c];
};

struct Cam00705500;
Cam00705500 *NuDynamicLightAlloc(void);
i32 Episode_CountOpenAreas(i32 episode, i32 area);
struct HubResetLight {
  i32 type; // 0x00
  u8 pad4;
  u8 b5; // 0x05
};
struct CustomiserOwnerView;
void FUN_00614650(CustomiserOwnerView *o);
struct HUBEPISODEINFO *HubEpisodeInfo_Get();
extern "C" i32 NuSpecialExistsFn(nuhspecial_s *sp);

// GLOBAL: LEGOBATMAN 0x009c9710
extern void (*g_unk009c9710)(WORLDINFO_s *wi);
// GLOBAL: LEGOBATMAN 0x009ca300
extern nuhspecial_s g_unk009ca300;
// GLOBAL: LEGOBATMAN 0x009ca30c
extern nuhspecial_s g_unk009ca30c;
// GLOBAL: LEGOBATMAN 0x009ca318
extern nuhspecial_s g_unk009ca318;
// GLOBAL: LEGOBATMAN 0x009ca324
extern nuhspecial_s g_unk009ca324;
// GLOBAL: LEGOBATMAN 0x009ca330
extern nuhspecial_s g_unk009ca330;
// GLOBAL: LEGOBATMAN 0x009ca33c
extern nuhspecial_s g_unk009ca33c;
// GLOBAL: LEGOBATMAN 0x009ca348
extern nuhspecial_s g_unk009ca348;
// GLOBAL: LEGOBATMAN 0x009ca354
extern nuhspecial_s g_unk009ca354;
// GLOBAL: LEGOBATMAN 0x009ca360
extern nuhspecial_s g_unk009ca360;
// GLOBAL: LEGOBATMAN 0x009ca36c
extern nuhspecial_s g_unk009ca36c;
// GLOBAL: LEGOBATMAN 0x009ca378
extern nuhspecial_s g_unk009ca378;
// GLOBAL: LEGOBATMAN 0x009ca384
extern nuhspecial_s g_unk009ca384;
// GLOBAL: LEGOBATMAN 0x009ca390
extern nuhspecial_s g_unk009ca390;
// GLOBAL: LEGOBATMAN 0x009ca39c
extern nuhspecial_s g_unk009ca39c;
// GLOBAL: LEGOBATMAN 0x009ca3b4
extern nuhspecial_s g_unk009ca3b4;
extern char g_unk009ca3c0[], g_unk009ca3cc[], g_unk009ca3d8[], g_unk009ca3e4[],
    g_unk009ca3f0[], g_unk009ca3fc[], g_unk009ca408[], g_unk009ca414[],
    g_unk009ca420[];
// GLOBAL: LEGOBATMAN 0x009ca438
extern nuhspecial_s g_unk009ca438[2];
// GLOBAL: LEGOBATMAN 0x009c9110
extern f32 g_unk009c9110;
// GLOBAL: LEGOBATMAN 0x009c96dc
extern f32 g_unk009c96dc;
// GLOBAL: LEGOBATMAN 0x009c96e0
extern f32 g_unk009c96e0;
// GLOBAL: LEGOBATMAN 0x009c96e8
extern f32 g_unk009c96e8;
// GLOBAL: LEGOBATMAN 0x009c975c
extern i32 g_unk009c975c;

// FUNCTION: LEGOBATMAN 0x00497f00
void Hub_Reset(WORLDINFO_s *wi) {
  HubResetArea *info = (HubResetArea *)HubAreaInfo_Get();
  HubResetEpisode *episodes = (HubResetEpisode *)HubEpisodeInfo_Get();
  i32 i;
  InitializeDummyChars(wi);
  g_unk009c971c = 0;
  FUN_00614650((CustomiserOwnerView *)wi);
  if (g_unk009c9710)
    g_unk009c9710(wi);
  for (i = 0; info[i].area; i++) {
    HubResetArea *h = &info[i];
    if (!h->special)
      break;
    nuhspecial_s on;
    nuhspecial_s off;
    char name[0x20];
    NuSPrintf(name, "%s_on", h->special);
    NuSpecialFind(wi->scn140, &on, name, 1);
    NuSPrintf(name, "%s_off", h->special);
    NuSpecialFind(wi->scn140, &off, name, 1);
    HubResetAreaData *data = h->areadata;
    char *save = g_unk009c59cc;
    if (data && !*(save + data->area * 12 + 0x77db)) {
      NuSpecialSetVisibility(&on, 0);
      NuSpecialSetVisibility(&off, 1);
    } else if (h->areadata &&
               *(g_unk009c59cc + h->areadata->area * 12 + 0x77db)) {
      NuSpecialSetVisibility(&on, 1);
      NuSpecialSetVisibility(&off, 0);
    }
  }
  NuSpecialFind(wi->scn140, &g_unk009ca300, "lock_4_off", 1);
  NuSpecialFind(wi->scn140, &g_unk009ca30c, "lock_4_on", 1);
  NuSpecialFind(wi->scn140, &g_unk009ca318, "lock_5_off", 1);
  NuSpecialFind(wi->scn140, &g_unk009ca324, "lock_5_on", 1);
  NuSpecialFind(wi->scn140, &g_unk009ca330, "lock_6_off", 1);
  NuSpecialFind(wi->scn140, &g_unk009ca33c, "lock_6_on", 1);
  NuSpecialFind(wi->scn140, &g_unk009ca348, "lock_b_off", 1);
  NuSpecialFind(wi->scn140, &g_unk009ca354, "lock_b_on", 1);
  NuSpecialFind(wi->scn140, &g_unk009ca360, "lock_4_7_off", 1);
  NuSpecialFind(wi->scn140, &g_unk009ca36c, "lock_4_7_on", 1);
  NuSpecialFind(wi->scn140, &g_unk009ca378, "lock_5_7_off", 1);
  NuSpecialFind(wi->scn140, &g_unk009ca384, "lock_5_7_on", 1);
  NuSpecialFind(wi->scn140, &g_unk009ca390, "lock_6_7_off", 1);
  NuSpecialFind(wi->scn140, &g_unk009ca39c, "lock_6_7_on", 1);
  if (NuSpecialFind(wi->scn140, &g_unk009ca3b4, "holo", 1))
    NuSpecialSetVisibility(&g_unk009ca3b4, 0);
  if (NuSpecialFind(wi->scn140, (nuhspecial_s *)g_unk009ca3c0, "ray1", 1))
    NuSpecialSetVisibility(g_unk009ca3c0, 0);
  if (NuSpecialFind(wi->scn140, (nuhspecial_s *)g_unk009ca3cc, "ray2", 1))
    NuSpecialSetVisibility(g_unk009ca3cc, 0);
  if (NuSpecialFind(wi->scn140, (nuhspecial_s *)g_unk009ca3d8, "ray3", 1))
    NuSpecialSetVisibility(g_unk009ca3d8, 0);
  if (NuSpecialFind(wi->scn140, (nuhspecial_s *)g_unk009ca3e4, "relicGlow_A_1",
                    1))
    NuSpecialSetVisibility(g_unk009ca3e4, 0);
  if (NuSpecialFind(wi->scn140, (nuhspecial_s *)g_unk009ca3f0, "relicGlow_A_2",
                    1))
    NuSpecialSetVisibility(g_unk009ca3f0, 0);
  if (NuSpecialFind(wi->scn140, (nuhspecial_s *)g_unk009ca3fc, "relicGlow_B_1",
                    1))
    NuSpecialSetVisibility(g_unk009ca3fc, 0);
  if (NuSpecialFind(wi->scn140, (nuhspecial_s *)g_unk009ca408, "relicGlow_B_2",
                    1))
    NuSpecialSetVisibility(g_unk009ca408, 0);
  if (NuSpecialFind(wi->scn140, (nuhspecial_s *)g_unk009ca414, "relicGlow_C_1",
                    1))
    NuSpecialSetVisibility(g_unk009ca414, 0);
  if (NuSpecialFind(wi->scn140, (nuhspecial_s *)g_unk009ca420, "relicGlow_C_2",
                    1))
    NuSpecialSetVisibility(g_unk009ca420, 0);
  if ((void *)wi->current_level != g_unk009ca7a4 &&
      (void *)wi->current_level != g_unk009ca7b4) {
    memset(g_unk009ca438, 0, sizeof(g_unk009ca438));
    if (g_unk009c9754) {
      NuDynamicLight::destroy(g_unk009c9754);
      g_unk009c9754 = 0;
    }
    if (g_unk009c9758) {
      NuDynamicLight::destroy(g_unk009c9758);
      g_unk009c9758 = 0;
    }
  } else {
    NuSpecialFind(wi->scn140, &g_unk009ca438[0], "lightBeam1", 1);
    NuSpecialFind(wi->scn140, &g_unk009ca438[1], "lightBeam2", 1);
    if (NuSpecialExistsFn(&g_unk009ca438[0])) {
      if (g_unk009c9754) {
        NuDynamicLight::destroy(g_unk009c9754);
        g_unk009c9754 = 0;
      }
      HubResetLight *light = (HubResetLight *)NuDynamicLightAlloc();
      g_unk009c9754 = (NuDynamicLight *)light;
      if (light) {
        light->b5 = 1;
        light->type = 2;
      }
    }
    if (NuSpecialExistsFn(&g_unk009ca438[1])) {
      if (g_unk009c9758) {
        NuDynamicLight::destroy(g_unk009c9758);
        g_unk009c9758 = 0;
      }
      HubResetLight *light = (HubResetLight *)NuDynamicLightAlloc();
      g_unk009c9758 = (NuDynamicLight *)light;
      if (light) {
        light->b5 = 1;
        light->type = 2;
      }
    }
  }
  for (i = 0; info[i].area; i++) {
    HubResetArea *h = &info[i];
    if (h->gizmo) {
      HubResetGizObj *obj = h->gizmo->obj;
      i32 visible;
      if (h->areadata->episode != -1) {
        if (Episode_CountOpenAreas(h->areadata->episode, h->areadata->area)) {
          obj->flags &= ~0x4000;
          visible = 1;
        } else {
          obj->flags |= 0x4000;
          visible = 0;
        }
      } else if (*(g_unk009c59cc + h->areadata->area * 12 + 0x77da)) {
        obj->flags &= ~0x4000;
        visible = 1;
      } else {
        obj->flags |= 0x4000;
        visible = 0;
      }
      if (NuSpecialExistsFn(&h->sp))
        NuSpecialSetVisibility(&h->sp, visible);
    }
  }
  i = 0;
  if (episodes) {
    i32 episode;
    for (; (episode = episodes[i].episode) != -1; i++) {
      HubResetEpisode *e = &episodes[i];
      if (e->gizmo && e->gizmo->obj) {
        if (!Episode_CountOpenAreas(episode, -1) && !e->b14) {
          e->gizmo->obj->flags |= 0x4000;
          NuSpecialSetVisibility(&e->sp, 0);
        } else {
          e->gizmo->obj->flags &= ~0x4000;
          NuSpecialSetVisibility(&e->sp, 1);
        }
      }
    }
  }
  g_unk009c9110 = 0.0f;
  g_unk009c96dc = 0.0f;
  g_unk009c96e0 = 0.0f;
  g_unk009c96e8 = 0.0f;
  g_unk009c975c = 0;
}

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOBATMAN 0x00498790
extern "C" void Hub_ClearStats(void) {
  statstime = 0.0f;
  cointotaltime = 0.0f;
  goldbricktime = 0.0f;
}

extern i32 HubMiniKitArea;

extern f32 HubMiniKitPanelTime;

extern i32 HubEpisode;

extern f32 HubStatsTime;

extern i32 HubLastArea;

extern f32 HubEpisodeTime;

extern i32 HubArea;

extern f32 HubAreaTime;

struct Hub4988f0Inner {
  char pad0[4];
  i16 areas[10]; // 0x04
  u8 pad18;
  u8 count;   // 0x19
  u8 episode; // 0x1a
};
struct Hub4988f0Obj {
  char pad0[0x15];
  u8 cursor; // 0x15
  char pad16[2];
  Hub4988f0Inner *inner; // 0x18
};
i32 Episode_CountOpenAreas(i32 episode, i32 area);
void MakeMenuPacket();
void Hint_CancelCurrent(void);
extern "C" void NewMenuBatte(i32 a, i32 b, i32 c);
extern Hub4988f0Obj *g_unk00acb6c8;

extern LEVELDATA_s *g_unk00aca8b4;

struct STATUSCOLLECT_s {
  u16 completion_points; // 0x00
};
extern STATUSCOLLECT_s *Game_CompletionSave;
extern i32 COMPLETIONPOINTS;
extern GameObject_s *Player[8];
float NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
// GLOBAL: LEGOBATMAN 0x0093f5bc
extern nuvec_s g_unk0093f5bc;

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOBATMAN 0x004987b0
i32 Percent_UpdateHint(HINT *hint) {
  if (hint->unknown_15[1] == 0 &&
      g_unk00960894->current_level == g_unk00aca8b4 && g_unk00a97d70 == 0.0f &&
      Game_CompletionSave != NULL &&
      Game_CompletionSave->completion_points >= COMPLETIONPOINTS) {
    i32 nearby = 0;
    i32 active = 0;
    i32 index;
    for (index = 0; index < 2; ++index) {
      GameObject_s *object = Player[index];
      if (object != NULL && (object->flags1fc & 0x80) != 0) {
        ++active;
        if (NuVecXZDistSqr(&object->position, &g_unk0093f5bc, NULL) < 4.0f) {
          ++nearby;
        }
      }
    }
    if (active > 0 && nearby == active) {
      hint->colour_index = 4;
      return 1;
    }
  }
  return 0;
}

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOBATMAN 0x00498890
i32 Unk_00498890(HINT *hint) {
  if (hint->unknown_15[1] == 0 &&
      g_unk00960894->current_level == g_unk00aca8b4 && g_unk00a97d70 == 0.0f &&
      g_unk009c59cc[0x7bd9] != 0) {
    hint->colour_index = 4;
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004988f0
void Unk_004988f0(Hub4988f0Obj *obj) {
  if (obj && obj->inner && Episode_CountOpenAreas(obj->inner->episode, -1)) {
    MakeMenuPacket();
    g_unk00acb6c8 = obj;
    NewMenuBatte(0x10, -1, -1);
    Hint_CancelCurrent();
  }
}

// Episode data entries (32 bytes).
struct EDATA_s {
  i16 name_id; // 0x00
  i16 text_id; // 0x02
  u8 pad4[0x20 - 0x4];
};

// GLOBAL: LEGOBATMAN 0x00ad11bc
extern i32 EpCompleteCount;
// GLOBAL: LEGOBATMAN 0x00ab090c
extern i32 g_unk00ab090c;
// GLOBAL: LEGOBATMAN 0x0093f5b8
extern f32 *HubAreaPanelX;
// GLOBAL: LEGOBATMAN 0x00ad11a0
extern i32 EpStoryBuildUpCount;
// GLOBAL: LEGOBATMAN 0x00ad1184
extern i32 EpStoryBuildUpTotal;
// GLOBAL: LEGOBATMAN 0x00ad11a8
extern i32 EpFreePlayBuildUpCount;
// GLOBAL: LEGOBATMAN 0x00ad11ac
extern i32 EpFreePlayBuildUpTotal;
// GLOBAL: LEGOBATMAN 0x00ad118c
extern i32 EpBuildUpCount;
// GLOBAL: LEGOBATMAN 0x00ad1180
extern i32 EpBuildUpTotal;
// GLOBAL: LEGOBATMAN 0x00ad119c
extern i32 EpMiniKitCount;
// GLOBAL: LEGOBATMAN 0x00ad1188
extern i32 EpMiniKitTotal;
// GLOBAL: LEGOBATMAN 0x00ad11a4
extern i32 EpRedBrickCount;
// GLOBAL: LEGOBATMAN 0x00ad11b0
extern i32 EpRedBrickTotal;
// GLOBAL: LEGOBATMAN 0x00ad1194
extern i32 EpGoldBrickCount;
// GLOBAL: LEGOBATMAN 0x00ad1198
extern i32 EpGoldBrickTotal;
// GLOBAL: LEGOBATMAN 0x00ad11b4
extern i32 EpCharKitCount;
// GLOBAL: LEGOBATMAN 0x00ad11b8
extern i32 EpCharKitTotal;
// GLOBAL: LEGOBATMAN 0x0093ea14
extern f32 HubTrueJediLabelOffset;
// GLOBAL: LEGOBATMAN 0x0093ea18
extern f32 HubTrueJediLabelScale;
// GLOBAL: LEGOBATMAN 0x0093ea1c
extern f32 HubTrueJediLabelWidth;
// GLOBAL: LEGOBATMAN 0x0093ea20
extern u8 HubTrueJediLabelRed;
// GLOBAL: LEGOBATMAN 0x0093ea24
extern u8 HubTrueJediLabelGreen;
// GLOBAL: LEGOBATMAN 0x0093ea28
extern u8 HubTrueJediLabelBlue;
// GLOBAL: LEGOBATMAN 0x0093ea2c
extern i32 HubTrueJediTypeAlpha;
extern i16 g_unk009cd8d8;
extern i16 g_unk009cd8dc;

// from saga-pc legogame/hub.cpp (HubDrawEpisodeStats)
// FUNCTION: LEGOBATMAN 0x00498950
static void Hub_DrawEpisodeStats(i32 index, f32 phase) {
  char text[256];
  EDATA_s *episode = &((EDATA_s *)EDataList)[index];
  const i32 alpha = (i32)(128.0 * phase);
  Episode_CountOpenAreas(index, -1);
  if (EpCompleteCount == 0) {
    if (episode->name_id != -1) {
      SmartTextEx(TTab[episode->name_id], 0.0f, HubEpisodeTitleY, 1.0f,
                  HubEpisodeTitleSize, HubEpisodeTitleSize, HubEpisodeTitleSize,
                  0, HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1,
                  NULL, 0, alpha);
    }
  } else {
    if (g_unk00ab090c) {
      f32 x = HubAreaPanelX[1];
      if (x > -99.0f) {
        FUN_0040150a(x, HubEpisodeTitleY + g_unk00966830 - g_unk00966838, 100,
                     100, NuSinApprox((i32)(16384.0 * phase)), 1.0f, 1.0f, 0);
        sprintf(text, "%i/%i", EpStoryBuildUpCount, EpStoryBuildUpTotal);
        Text3DEx(text, x, HubEpisodeTitleY, 1.0f, g_unk00966834, g_unk00966834,
                 g_unk00966834, 0, 0xff, 0, 0x7f, alpha);
        SmartTextEx(
            TTab[g_unk009cd8d8], x, HubTrueJediLabelOffset + HubEpisodeTitleY,
            1.0f, HubTrueJediLabelScale, HubTrueJediLabelScale,
            HubTrueJediLabelScale, 0, HubTrueJediLabelRed,
            HubTrueJediLabelGreen, HubTrueJediLabelBlue, HubTrueJediLabelWidth,
            1, NULL, 0, (i32)(i64)((f32)HubTrueJediTypeAlpha * phase));
      }
      f32 x2 = HubAreaPanelX[4];
      if (x2 > -99.0f) {
        FUN_0040150a(x2, HubEpisodeTitleY + g_unk00966830 - g_unk00966838, 100,
                     100, NuSinApprox((i32)(16384.0 * phase)), 1.0f, 1.0f, 0);
        sprintf(text, "%i/%i", EpFreePlayBuildUpCount, EpFreePlayBuildUpTotal);
        Text3DEx(text, x2, HubEpisodeTitleY, 1.0f, g_unk00966834, g_unk00966834,
                 g_unk00966834, 0, 0xff, 0, 0x7f, alpha);
        SmartTextEx(
            TTab[g_unk009cd8dc], x2, HubTrueJediLabelOffset + HubEpisodeTitleY,
            1.0f, HubTrueJediLabelScale, HubTrueJediLabelScale,
            HubTrueJediLabelScale, 0, HubTrueJediLabelRed,
            HubTrueJediLabelGreen, HubTrueJediLabelBlue, HubTrueJediLabelWidth,
            1, NULL, 0, (i32)(i64)((f32)HubTrueJediTypeAlpha * phase));
      }
    } else {
      f32 x = HubAreaPanelX[1];
      if (x > -99.0f) {
        FUN_0040150a(x, HubEpisodeTitleY + g_unk00966830 - g_unk00966838, 100,
                     100, NuSinApprox((i32)(16384.0 * phase)), 1.0f, 1.0f, 0);
        sprintf(text, "%i/%i", EpBuildUpCount, EpBuildUpTotal);
        Text3DEx(text, x, HubEpisodeTitleY, 1.0f, g_unk00966834, g_unk00966834,
                 g_unk00966834, 0, 0xff, 0, 0x7f, alpha);
      }
    }
    f32 px = HubAreaPanelX[0];
    if (px > -99.0f) {
      Hub_DrawMiniKitCount(EpMiniKitCount, px, HubEpisodeTitleY, EpMiniKitTotal,
                           phase);
    }
    px = HubAreaPanelX[2];
    if (px > -99.0f) {
      Hub_DrawImportantBrick(0xb4, px, HubEpisodeTitleY, phase, EpRedBrickCount,
                             EpRedBrickTotal);
    }
    px = HubAreaPanelX[3];
    if (px > -99.0f) {
      Hub_DrawImportantBrick(0xb5, px, HubEpisodeTitleY, phase,
                             EpGoldBrickCount, EpGoldBrickTotal);
    }
    px = HubAreaPanelX[5];
    if (px > -99.0f) {
      g_unk009c974c = 1;
      Hub_DrawMiniKitCount(EpCharKitCount, px, HubEpisodeTitleY, EpCharKitTotal,
                           phase);
    }
  }
  if (episode->text_id != -1) {
    SmartTextEx(TTab[episode->text_id], 0.0f, HubEpisodeSubtitleY, 1.0f,
                HubEpisodeSubtitleSize, HubEpisodeSubtitleSize,
                HubEpisodeSubtitleSize, 0, HubEpisodeRed, HubEpisodeGreen,
                HubEpisodeBlue, 1.7f, 1, NULL, 0, alpha);
  }
}

// FUNCTION: LEGOBATMAN 0x00499190
i32 Unk_00499190() {
  i32 id = GetMenuID();
  if (id == 13 || id == 12 || id == 14 || id == 15 || id == 17 || id == 18 ||
      id == 19 || id == 16 || id == 8) {
    return 1;
  }
  return 0;
}

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOBATMAN 0x004991e0
extern "C" void Hub_ResetPanel(void) {
  HubAreaTime = 0.0f;
  HubArea = -1;
  HubEpisodeTime = 0.0f;
  HubLastArea = -1;
  HubStatsTime = 0.0f;
  HubEpisode = -1;
  HubMiniKitPanelTime = 0.0f;
  HubMiniKitArea = -1;
}

struct HubWmArea;
// GLOBAL: LEGOBATMAN 0x009c9764
extern f32 g_unk009c9764;
// GLOBAL: LEGOBATMAN 0x009c9768
extern HubWmArea *g_unk009c9768;

// FUNCTION: LEGOBATMAN 0x00499220
void Unk_00499220(void) {
  g_unk009c9764 = 0.0f;
  if (g_unk009c5870 != 0) {
    g_unk00acb6c8->cursor = 0;
  } else {
    g_unk009c9768 = 0;
  }
}

struct EXTRAMODEL_s;

// GLOBAL: LEGOBATMAN 0x009363bc
extern i16 g_unk009363bc;
// GLOBAL: LEGOBATMAN 0x009363c0
extern i16 g_unk009363c0;
// GLOBAL: LEGOBATMAN 0x00936434
extern i16 g_unk00936434;
// GLOBAL: LEGOBATMAN 0x009363f4
extern i16 g_unk009363f4;
// GLOBAL: LEGOBATMAN 0x009363ac
extern EXTRAMODEL_s *g_unk009363ac;
// GLOBAL: LEGOBATMAN 0x00aca8c4
extern i32 g_unk00aca8c4;
// GLOBAL: LEGOBATMAN 0x00aca894
extern u8 *HubLDataBytes;
// GLOBAL: LEGOBATMAN 0x00acb6c0
extern i32 g_unk00acb6c0;
// GLOBAL: LEGOBATMAN 0x0096067c
extern i32 PlayerID[2];
// GLOBAL: LEGOBATMAN 0x00960684
extern i32 g_unk00960684[2];
// GLOBAL: LEGOBATMAN 0x0096068c
extern i32 g_unk0096068c[2];
// GLOBAL: LEGOBATMAN 0x009c90c0
extern APICHARACTERMODELLIST_s Hub_ModelList[16];
// GLOBAL: LEGOBATMAN 0x00ab36f8
extern i16 g_unk00ab36f8[3];

void ExtraModels_MakeList(APICHARACTERMODELLIST_s *models, i32 count,
                          EXTRAMODEL_s *extra, i16 *out, i32 max);

struct HubWmArea {
  u32 pad0[0x60 / 4];
  i16 id; // 0x60
  i16 pad62;
  u32 pad64[(0x84 - 0x64) / 4];
  u8 area; // 0x84
};
struct HubWmDisp {
  u32 pad0[0x954 / 4];
  HubWmArea *sel; // 0x954
};
struct IconDrawName;
// GLOBAL: LEGOBATMAN 0x00ad7314
extern f32 menu_pulsate;
extern u8 MENUENTRYR;
extern u8 MENUENTRYG;
extern u8 MENUENTRYB;
extern u8 MENUFLASH0R;
extern u8 MENUFLASH0G;
extern u8 MENUFLASH0B;
extern u8 MENUFLASH1R;
extern u8 MENUFLASH1G;
extern u8 MENUFLASH1B;
// GLOBAL: LEGOBATMAN 0x009c98cc
extern i32 g_unk009c98cc;
// GLOBAL: LEGOBATMAN 0x009c98d0
extern f32 g_unk009c98d0;
// GLOBAL: LEGOBATMAN 0x0093f924
extern f32 g_unk0093f924;
// GLOBAL: LEGOBATMAN 0x009437e8
extern f32 g_unk009437e8;
// GLOBAL: LEGOBATMAN 0x00943810
extern f32 g_unk00943810;
// GLOBAL: LEGOBATMAN 0x00943814
extern f32 g_unk00943814;
// GLOBAL: LEGOBATMAN 0x009cd8bc
extern i16 g_unk009cd8bc;
// GLOBAL: LEGOBATMAN 0x009cd8c0
extern i16 g_unk009cd8c0;
// GLOBAL: LEGOBATMAN 0x009cda70
extern i16 g_unk009cda70;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x00aca818
extern u8 HubMissionActive0;
// GLOBAL: LEGOBATMAN 0x00aca819
extern u8 HubMissionActive1;
// GLOBAL: LEGOBATMAN 0x00943808
extern f32 STATSPOSY;
void FUN_00496b60(f32 alpha, i32 area, i32 flag);
void FUN_0061f8f0(i32 id, IconDrawName *name, f32 x, f32 y, f32 z, f32 scale,
                  i32 special_index, f32 alpha_a, f32 alpha_b, i32 draw_icon,
                  nuhspecial_s *special);
i32 DrawPlayerIconPrompts(i32 a, i32 b, f32 c, i32 d, i32 e, i32 f, i32 g,
                          i32 h, i32 i, f32 j, i32 k, i32 l, i32 m, i32 n);

// STUB: LEGOBATMAN 0x00499250
void Unk_00499250(void) {
  if (MenuStopDraw != 0) {
    return;
  }
  if (g_unk009c5870 == 0) {
    HubWmDisp *disp =
        InteractiveDisplayManager::IsDisplayOfClassInteractiveMode("WorldMap");
    HubWmArea *sel = disp != 0 ? disp->sel : 0;
    if (sel != g_unk009c9768) {
      if (g_unk009c98cc != 1 && g_unk009c98d0 == 0.0f) {
        g_unk009c9764 = 0.0f;
        g_unk009c98cc = sel != 0;
        g_unk009c9768 = sel;
      } else if (g_unk009c98cc == 0 && g_unk009c98d0 > 0.0f) {
        g_unk009c9764 = 0.0f;
        g_unk009c98cc = 2;
      }
    }
    if (g_unk009c98cc != 0) {
      if (g_unk009c98cc == 1) {
        g_unk009c98d0 = !(g_unk009c9764 / g_unk0093f924 < 1.0f)
                            ? 1.0f
                            : g_unk009c9764 / g_unk0093f924;
      } else {
        g_unk009c98d0 = 0.0f < 1.0f - g_unk009c9764 / g_unk0093f924
                            ? 1.0f - g_unk009c9764 / g_unk0093f924
                            : 0.0f;
      }
      if (g_unk009c98d0 == 0.0f && g_unk009c98cc == 2) {
        g_unk009c98cc = 0;
      }
      if (g_unk009c98d0 == 1.0f && g_unk009c98cc == 1) {
        g_unk009c98cc = 0;
      }
    }
    if (g_unk009c9768 != 0) {
      FUN_00496b60(g_unk009c98d0, g_unk009c9768->area, -1);
    }
  } else {
    f32 y = (f32)(0.0 - (g_unk00acb6c8->inner->count - 1) *
                            -0.20000000298023224 * 0.5);
    for (i32 i = 0; i < g_unk00acb6c8->inner->count; i++) {
      i32 red;
      i32 green;
      i32 blue;
      if (g_unk00acb6c8->cursor == i) {
        if (menu_flash != 0) {
          red = MENUFLASH0R;
          green = MENUFLASH0G;
          blue = MENUFLASH0B;
        } else {
          red = MENUFLASH1R;
          green = MENUFLASH1G;
          blue = MENUFLASH1B;
        }
        if (menu_pulsate > 0.0f) {
          red = (i32)(MENUFLASH0R * menu_pulsate +
                      MENUFLASH1R * (1.0f - menu_pulsate));
          green = (i32)(MENUFLASH0G * menu_pulsate +
                        MENUFLASH1G * (1.0f - menu_pulsate));
          blue = (i32)(MENUFLASH0B * menu_pulsate +
                       MENUFLASH1B * (1.0f - menu_pulsate));
        }
      } else {
        red = MENUENTRYR;
        green = MENUENTRYG;
        blue = MENUENTRYB;
      }
      i32 a = g_unk00acb6c8->inner->areas[i];
      HubFreeArea *areas = (HubFreeArea *)ADataList;
      i32 id = *(i16 *)(areas[a].pad0 + 0x78);
      char *text =
          (id != -1 && TTab[id] != 0) ? TTab[id] : (char *)areas[a].pad0 + 0x40;
      i32 opacity = *(u8 *)(g_unk009c59cc + a * 12 + 0x77da) != 0 ? 0x80 : 0x20;
      SmartTextEx(text, 0.0f, y, 1.0f, 0.7f, 0.7f, 0.7f, 0, red, green, blue,
                  1.7f, 1, NULL, 0, (i32)(f32)opacity);
      y = (f32)(y - 0.20000000298023224);
    }
  }
  f32 a0 = HubMissionActive0 != 0 ? 1.0f : g_unk009437e8;
  FUN_0061f8f0(
      PlayerID[0],
      Player[0] != 0 ? *(IconDrawName **)((u8 *)Player[0] + 0x1144) : 0,
      -g_unk00943814, STATSPOSY, 0.0f, g_unk00943810, 0x85, a0, a0, 1, 0);
  f32 a1 = HubMissionActive1 != 0 ? 1.0f : g_unk009437e8;
  FUN_0061f8f0(
      PlayerID[1],
      Player[1] != 0 ? *(IconDrawName **)((u8 *)Player[1] + 0x1144) : 0,
      g_unk00943814, STATSPOSY, 0.0f, g_unk00943810, 0x84, a1, a1, 1, 0);
  DrawPlayerIconPrompts(HubMissionActive0, g_unk009cd8bc, 1.0f, -1,
                        g_unk009cd8c0, -1, g_unk009cda70, HubMissionActive1,
                        g_unk009cd8bc, 1.0f, -1, g_unk009cd8c0, -1,
                        g_unk009cda70);
}

// FUNCTION: LEGOBATMAN 0x00499860
void Unk_00499860(void) {
  g_unk009c9170 = 0;
  g_unk009c916c = *(char *)(LDataList + hub_new_level * 0x150 + 0xab);
  g_unk009c9088 = *(char *)(ADataList + g_unk009c916c * 0xbc + 0x8e);
  g_unk009c96c4 = 0;
  g_unk009c90a4 = 0;
}

// FUNCTION: LEGOBATMAN 0x004998c0
void Unk_004998c0(void) {}

// FUNCTION: LEGOBATMAN 0x004998e0
void Hub_MakeModelList(AREADATA_s *area) {
  i32 count;
  i32 *pair;
  i16 extra[16];

  if (g_unk00aca8c4 > -1) {
    if (g_unk00960684[0] < 0) {
      g_unk00960684[0] = g_unk009363bc;
    }
    if (g_unk00960684[1] < 0) {
      g_unk00960684[1] = g_unk009363c0;
    }
    if (g_unk0096068c[0] < 0) {
      g_unk0096068c[0] = g_unk00936434;
    }
    if (g_unk0096068c[1] < 0) {
      g_unk0096068c[1] = g_unk009363f4;
    }
    if (g_unk00960684[0] == g_unk00960684[1]) {
      if (g_unk00960684[0] == g_unk009363bc) {
        g_unk00960684[1] = g_unk009363c0;
      } else {
        g_unk00960684[0] = g_unk009363bc;
      }
    }
    if (g_unk0096068c[0] == g_unk0096068c[1]) {
      if (g_unk0096068c[0] == g_unk00936434) {
        g_unk0096068c[1] = g_unk009363f4;
      } else {
        g_unk0096068c[0] = g_unk00936434;
      }
    }
    if (NuStrIStr((char *)(HubLDataBytes + g_unk00aca8c4 * 0x150 + 0x40),
                  "batcave_f") != 0) {
      pair = g_unk0096068c;
    } else {
      pair = g_unk00960684;
    }
    pair = g_unk00acb6c0 != 0 ? 0 : pair;
    if (pair != 0) {
      PlayerID[0] = pair[0];
      PlayerID[1] = pair[1];
    }
  }
  if (NuStrIStr((char *)(HubLDataBytes + g_unk00aca8c4 * 0x150 + 0x40),
                "batcave_a") != 0) {
    Hub_ModelList[0].load = 1;
    Hub_ModelList[1].load = 1;
    count = 4;
    Hub_ModelList[2].load = 1;
    Hub_ModelList[3].load = 1;
    if (g_unk00acb6c0 == 2) {
      Hub_ModelList[0].model_id = g_unk0096068c[0];
      Hub_ModelList[1].model_id = g_unk0096068c[1];
      Hub_ModelList[2].model_id = g_unk00960684[0];
      Hub_ModelList[3].model_id = g_unk00960684[1];
    } else {
      Hub_ModelList[0].model_id = g_unk00960684[0];
      Hub_ModelList[1].model_id = g_unk00960684[1];
      Hub_ModelList[2].model_id = g_unk0096068c[0];
      Hub_ModelList[3].model_id = g_unk0096068c[1];
    }
  } else {
    Hub_ModelList[0].load = 1;
    Hub_ModelList[1].load = 1;
    Hub_ModelList[0].model_id = PlayerID[0];
    Hub_ModelList[1].model_id = PlayerID[1];
    count = 2;
  }
  if (area != 0) {
    APICHARACTERMODELLIST_s *entry =
        *(APICHARACTERMODELLIST_s **)((u8 *)area + 0xac);
    if (entry != 0 && count < 16) {
      do {
        if (entry->model_id == -1) {
          break;
        }
        Hub_ModelList[count].model_id = entry->model_id;
        Hub_ModelList[count].load = 1;
        Hub_ModelList[count].pad03 = 0;
        count++;
        entry++;
      } while (count < 16);
    }
  }
  Hub_ModelList[count].model_id = -1;
  ExtraModels_MakeList(Hub_ModelList, count, g_unk009363ac, extra, 16);
  if (extra[0] != -1) {
    i16 *p = extra;
    do {
      if (count >= 16) {
        break;
      }
      Hub_ModelList[count].model_id = *p;
      Hub_ModelList[count].load = 1;
      count++;
      p++;
    } while (*p != -1);
  }
  Hub_ModelList[count].model_id = -1;
  g_unk00ab36f8[0] = Hub_ModelList[0].model_id;
  g_unk00ab36f8[1] = Hub_ModelList[1].model_id;
  g_unk00ab36f8[2] = -1;
}

struct HubCharInfo {
  char pad0[0x64];
  i32 flags;
  i32 bit;
};
struct HubObjView {
  char pad0[0x12c];
  HubCharInfo *info;
};
extern HubCharInfo *g_9ca7a4;
extern HubCharInfo *g_9ca7ac;
extern HubCharInfo *g_9ca7b0;
extern HubCharInfo *g_9ca7b8;
i32 Players_AveragePos(f32 *position, void *socket_position);

// FUNCTION: LEGOBATMAN 0x00499c60
i32 Hub_CheckPlayerArea(HubObjView *o) {
  f32 pos[3];
  if (o->info->flags & 0x1000000) {
    if (Players_AveragePos(pos, 0)) {
      if (o->info == g_9ca7a4 && pos[2] < -20.0f) {
        return 0;
      }
      if (o->info == g_9ca7ac || o->info == g_9ca7b0 || o->info == g_9ca7b8) {
        return 0;
      }
    }
    return 1;
  }
  return 0;
}

extern i32 Hub_Unk4017c6(HubObjView *o);

// FUNCTION: LEGOBATMAN 0x00499cf0
i32 Hub_CheckPlayerFlag(HubObjView *o) {
  if (o->info->flags & 0x1000000) {
    if (!Hub_Unk4017c6(o)) {
      return 1;
    }
  }
  return 0;
}

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOBATMAN 0x00499d30
extern "C" i32 Hub_PanelBusy(void) {
  return HubArea != -1 || HubLastArea != -1 || HubMiniKitArea != -1 ||
         HubEpisode != -1;
}

// GLOBAL: LEGOBATMAN 0x0094c070
extern u32 g_unk0094c070;

// TCS layout, from saga-pc nu2api/nuwin32/d3dCore.h; only the custom aspect is
// kept.
struct PC_DEVICE_BACKEND { // size 0x700
  u8 pad00[0x630];         // 0x000
  f32 custom_aspect;       // 0x630

  f32 GetActiveAspect();
};

// 0: 4:3, 1: 16:9, 2: 16:10, 3: custom.
// FUNCTION: LEGOBATMAN 0x00492c30
inline f32 PC_DEVICE_BACKEND::GetActiveAspect() {
  switch (g_unk0094c070) {
  case 0:
    return 4.0f / 3.0f;
  case 1:
    return 16.0f / 9.0f;
  case 2:
    return 1.6f;
  case 3:
    return custom_aspect;
  default:
    return 4.0f / 3.0f;
  }
}

// GLOBAL: LEGOBATMAN 0x009c9734
extern u16 g_unk009c9734[4];
// GLOBAL: LEGOBATMAN 0x009c973c
extern f32 g_unk009c973c[4];

// FUNCTION: LEGOBATMAN 0x00494dd0
void fun_00476b70() {
  for (i32 i = 0; i < 4; i++) {
    g_unk009c9734[i] = qrand();
    g_unk009c973c[i] = 0.0f;
  }
}

extern i32 g_unk009c96cc;

f32 FUN_0068fd60(f32 base, f32 exponent);
extern i32 g_unk009c910c;
extern char *g_unk009c59cc;
struct HubAreaSaveView {
  char pad0[5];
  u8 b5;
  char pad6;
  u8 flags7;
  char pad8[4];
};
extern HubAreaSaveView *Game_AreaSave;

// STUB: LEGOBATMAN 0x00499d70
i32 FUN_00499d70() {
  i32 mult;
  u8 n = *(u8 *)(g_unk009c59cc + 0x7be0);
  if (n != 0) {
    mult = (i32)FUN_0068fd60(5.0f, n >= 4 ? 4.0f : (f32)n);
  } else {
    mult = 1;
  }
  u32 cost = (10 - Game_AreaSave[g_unk009c910c].b5) * mult * 1000;
  g_unk009c96cc = cost;
  if (*(u8 *)(g_unk009c59cc + g_unk009c910c * 12 + 0x77de) == 0 &&
      (Game_AreaSave[g_unk009c910c].flags7 & 4) == 0 &&
      *(u32 *)(g_unk009c59cc + 0x7bd0) > cost) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00499e50
i32 Hub_GetUnk009c96cc() { return g_unk009c96cc; }

// FUNCTION: LEGOBATMAN 0x00499e60
i32 Unk_00499e60(i32 area) { return (Game_AreaSave[area].flags7 >> 2) & 1; }

struct HubAreaInfoView {
  char pad0[0x20];
  char *obj;
};

// FUNCTION: LEGOBATMAN 0x00499e80
i32 Hub_GetAreaValue(i32 area) {
  HUBAREAINFO *info;
  i32 flags;
  i32 bit;
  if (Game_AreaSave[area].flags7 & 4) {
    return 10;
  }
  info = HubAreaInfo_FindFromAreaIndex(area);
  if (info != NULL) {
    flags = *(i32 *)(*(char **)((char *)info + 0x20) + 0x7c);
    bit = flags & 4;
    if (bit != 0 && (flags & 0x4000) != 0) {
      return *(u8 *)(g_unk009c59cc + 0x7bdc);
    }
    if ((flags & 4) != 0 && (flags & 0x8000) != 0) {
      return *(u8 *)(g_unk009c59cc + 0x7bdd);
    }
  }
  return *(u8 *)(g_unk009c59cc + area * 12 + 0x77dd);
}

struct Area00499f20 {
  char pad0[0x7c];
  u32 flags;
};
struct World00499f20 {
  char pad0[0x130];
  Area00499f20 *area;
};
extern World00499f20 *WORLD;
extern i16 g_unk009cd710;
extern i16 g_unk009cd714;
extern i16 g_unk009cda5c;
extern i16 g_unk009cda60;
extern i16 g_unk009cda64;
extern i16 g_unk009cda68;

// FUNCTION: LEGOBATMAN 0x00499f20
void FUN_00499f20(i32 unused, i32 *a, i32 *b) {
  if (a != NULL) {
    *a = g_unk009cd710;
    if (WORLD->area != NULL) {
      u32 f = WORLD->area->flags;
      if (f & 0x4000) {
        *a = g_unk009cda5c;
      } else if (f & 0x8000) {
        *a = g_unk009cda64;
      }
    }
  }
  if (b != NULL) {
    *b = g_unk009cd714;
    if (WORLD->area != NULL) {
      u32 f = WORLD->area->flags;
      if (f & 0x4000) {
        *b = g_unk009cda60;
        return;
      }
      if (f & 0x8000) {
        *b = g_unk009cda68;
      }
    }
  }
}

// GLOBAL: LEGOBATMAN 0x0093ea30
extern f32 HubSelectMenuY;
// GLOBAL: LEGOBATMAN 0x009cd8d8
extern i16 g_unk009cd8d8;
// GLOBAL: LEGOBATMAN 0x009cd8dc
extern i16 g_unk009cd8dc;
// GLOBAL: LEGOBATMAN 0x009cd8ec
extern i16 g_unk009cd8ec;
// GLOBAL: LEGOBATMAN 0x009cd798
extern i16 g_unk009cd798;
// GLOBAL: LEGOBATMAN 0x00ab0968
extern i32 g_unk00ab0968;

struct HubMenuLevel { // size 0x150
  u8 pad0[0xab];
  char area_index;
  u8 padac[0x150 - 0xac];
};
struct HubMenuArea { // size 0xbc
  u8 pad0[0x7c];
  u32 flags;
  u8 pad80[0xbc - 0x80];
};
struct HubMenuAreaSave { // size 12
  u8 pad0[3];
  u8 area_complete;
  u8 pad4[8];
};
struct HubMenuGame {
  u8 pad0[0x77d8];
  HubMenuAreaSave area_save[1];
};

// FUNCTION: LEGOBATMAN 0x004936e0
static void HubDrawSelectModeMenu(i32 selected, f32 alpha) {
  const i32 area = ((HubMenuLevel *)LDataList)[hub_new_level].area_index;
  const i32 complete =
      ((HubMenuGame *)g_unk009c59cc)->area_save[area].area_complete;
  i32 ids[10];
  i32 opacity[10];
  i32 count;
  ids[0] = complete != 0 ? g_unk009cd8ec : g_unk009cd8d8;
  opacity[0] = 128;
  count = 1;
  if ((((HubMenuArea *)ADataList)[area].flags & 0x1000) == 0) {
    ids[1] = g_unk009cd8dc;
    opacity[1] = complete != 0 ? 128 : 32;
    count = 2;
    if (g_unk00ab0968 != 0 &&
        (((HubMenuArea *)ADataList)[area].flags & 0x10) != 0) {
      ids[2] = g_unk009cd798;
      opacity[2] = opacity[1];
      count = 3;
    }
  }
  f32 y = (f32)(HubSelectMenuY - (count - 1) * -0.20000000298023224 * 0.5);
  for (i32 i = 0; i < count; ++i) {
    i32 red;
    i32 green;
    i32 blue;
    if (selected != 0 && g_unk009c90b8 == i) {
      if (menu_flash != 0) {
        red = MENUFLASH0R;
        green = MENUFLASH0G;
        blue = MENUFLASH0B;
      } else {
        red = MENUFLASH1R;
        green = MENUFLASH1G;
        blue = MENUFLASH1B;
      }
      if (menu_pulsate > 0.0f) {
        red = (i32)(MENUFLASH0R * menu_pulsate +
                    MENUFLASH1R * (1.0f - menu_pulsate));
        green = (i32)(MENUFLASH0G * menu_pulsate +
                      MENUFLASH1G * (1.0f - menu_pulsate));
        blue = (i32)(MENUFLASH0B * menu_pulsate +
                     MENUFLASH1B * (1.0f - menu_pulsate));
      }
    } else {
      red = MENUENTRYR;
      green = MENUENTRYG;
      blue = MENUENTRYB;
    }
    SmartTextEx(TTab[ids[i]], 0.0f, y, 1.0f, 0.7f, 0.7f, 0.7f, 0, red, green,
                blue, 1.7f, 1, NULL, 0, (i32)(opacity[i] * alpha));
    y = (f32)(y - 0.20000000298023224);
  }
}

struct HubArcadeEntry {
  i16 *text;
  i8 index;
  u8 count;
};
struct HubArcadeMode {
  i16 *text;
  u32 target;
  u32 unk8;
};
// GLOBAL: LEGOBATMAN 0x0093f544
extern HubArcadeEntry HubArcadeEntries[5];
// GLOBAL: LEGOBATMAN 0x0093f4f0
extern HubArcadeMode HubArcadeModes[];
// GLOBAL: LEGOBATMAN 0x0093f4dc
extern i32 HubArcadePointGoals[];
// GLOBAL: LEGOBATMAN 0x009c972c
extern char **HubArcadeLevels[];
// GLOBAL: LEGOBATMAN 0x009c9730
extern f32 HubArcadeMenuY;
// GLOBAL: LEGOBATMAN 0x009c9170
extern i32 g_unk009c9170;
// GLOBAL: LEGOBATMAN 0x009cd8b0
extern i16 g_unk009cd8b0;
// GLOBAL: LEGOBATMAN 0x009cd828
extern i16 g_unk009cd828;
// GLOBAL: LEGOBATMAN 0x009cd8a8
extern i16 g_unk009cd8a8;
// GLOBAL: LEGOBATMAN 0x009cd898
extern i16 g_unk009cd898;
// GLOBAL: LEGOBATMAN 0x00ad1170
extern i32 HubArcadeScore[2];
void Text_MakeScore(u32 score, char *text);
void *FUN_00648170(i32 *out, char ***tbl);

// FUNCTION: LEGOBATMAN 0x00493a00
void HubDrawArcadeMenu(i32 selected, f32 alpha) {
  const i32 full_opacity = (i32)(alpha * 128.0);
  f32 y = (f32)(HubArcadeMenuY - -0.3499999940395355);
  for (i32 i = 0; i < 5; ++i, y = (f32)(y - 0.17499999701976776)) {
    i32 opacity = full_opacity;
    char text[100];
    char number[32];
    if (HubArcadeEntries[i].text != NULL) {
      NuStrCpy(text, TTab[*HubArcadeEntries[i].text]);
    } else {
      text[0] = 0;
    }
    switch (i) {
    case 0: {
      if (text[0] != 0) {
        NuStrCat(text, ": ");
      }
      char *area = *HubArcadeLevels[HubArcadeEntries[i].index];
      if (area != NULL && *(u16 *)(area + 0x78) != 0 &&
          TTab[*(i16 *)(area + 0x78)] != NULL) {
        NuStrCat(text, TTab[*(i16 *)(area + 0x78)]);
      } else {
        NuStrCat(text, "?");
      }
      if (area == NULL ||
          *(u8 *)(g_unk009c59cc + *(u8 *)(area + 0x84) * 12 + 0x77da) == 0) {
        opacity /= 3;
      }
      break;
    }
    case 1: {
      if (text[0] != 0) {
        NuStrCat(text, ": ");
      }
      char *mode_name = TTab[*HubArcadeModes[HubArcadeEntries[i].index].text];
      if (mode_name != NULL) {
        NuStrCat(text, mode_name);
      } else {
        NuStrCat(text, "?");
      }
      if (HubArcadeModes[HubArcadeEntries[i].index].target > 0) {
        NuStrCat(text, " (");
        Text_MakeScore(HubArcadeModes[HubArcadeEntries[i].index].target,
                       number);
        NuStrCat(text, number);
        NuStrCat(text, ")");
      }
      break;
    }
    case 2: {
      NuStrCat(text, ": ");
      const i32 target = HubArcadePointGoals[HubArcadeEntries[i].index];
      if (target == 0) {
        NuStrCat(text, TTab[g_unk009cd8b0]);
      } else {
        sprintf(number, "%i", target);
        NuStrCat(text, number);
        if (TTab[g_unk009cd828] != NULL) {
          NuStrCat(text, " ");
          NuStrCat(text, TTab[g_unk009cd828]);
        }
      }
      break;
    }
    case 3:
      NuStrCat(text, ": ");
      NuStrCat(
          text,
          TTab[HubArcadeEntries[i].index == 0 ? g_unk009cd8a8 : g_unk009cd898]);
      if (HubArcadeScore[0] == 0 && HubArcadeScore[1] == 0) {
        opacity /= 3;
      }
      break;
    case 4:
      if (FUN_00648170(NULL, HubArcadeLevels) == NULL) {
        opacity /= 3;
      }
      break;
    }
    i32 red;
    i32 green;
    i32 blue;
    if (selected != 0 && g_unk009c9170 == i) {
      if (menu_flash != 0) {
        red = MENUFLASH0R;
        green = MENUFLASH0G;
        blue = MENUFLASH0B;
      } else {
        red = MENUFLASH1R;
        green = MENUFLASH1G;
        blue = MENUFLASH1B;
      }
      if (menu_pulsate > 0.0f) {
        red = (i32)(MENUFLASH0R * menu_pulsate +
                    MENUFLASH1R * (1.0f - menu_pulsate));
        green = (i32)(MENUFLASH0G * menu_pulsate +
                      MENUFLASH1G * (1.0f - menu_pulsate));
        blue = (i32)(MENUFLASH0B * menu_pulsate +
                     MENUFLASH1B * (1.0f - menu_pulsate));
      }
    } else {
      red = MENUENTRYR;
      green = MENUENTRYG;
      blue = MENUENTRYB;
    }
    SmartTextEx(text, 0.0f, y, 1.0f, .7f, .7f, .7f, 0, red, green, blue, 1.7f,
                1, NULL, 0, opacity);
  }
}

// GLOBAL: LEGOBATMAN 0x0093e9e4
extern f32 HubEpisodeTitleY;
// GLOBAL: LEGOBATMAN 0x0093e9e8
extern f32 HubEpisodeTitleSize;
// GLOBAL: LEGOBATMAN 0x0093e9ec
extern f32 HubEpisodeSubtitleY;
// GLOBAL: LEGOBATMAN 0x0093e9f0
extern f32 HubEpisodeSubtitleSize;
// GLOBAL: LEGOBATMAN 0x0093e9f4
extern u8 HubEpisodeRed;
// GLOBAL: LEGOBATMAN 0x0093e9f8
extern u8 HubEpisodeGreen;
// GLOBAL: LEGOBATMAN 0x009c96d4
extern u8 HubEpisodeBlue;
// GLOBAL: LEGOBATMAN 0x009cd730
extern i16 g_unk009cd730;
// GLOBAL: LEGOBATMAN 0x00ab091c
extern i32 EpisodeGoldBrickForSuperBonus;
void Text_MakeTime(float time, i32 show_hours, i32 show_minutes,
                   i32 show_seconds, char *out);
void Hub_DrawImportantBrick(i32 id, f32 x, f32 y, f32 alpha, i32 count,
                            i32 total);

// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x00aca818
extern u8 HubMissionActive0;
// GLOBAL: LEGOBATMAN 0x00aca819
extern u8 HubMissionActive1;
// GLOBAL: LEGOBATMAN 0x00943808
extern f32 STATSPOSY;
// GLOBAL: LEGOBATMAN 0x009c90a4
extern i32 g_unk009c90a4;
// GLOBAL: LEGOBATMAN 0x009cd7e4
extern i16 g_unk009cd7e4;
// GLOBAL: LEGOBATMAN 0x009cd7f0
extern i16 g_unk009cd7f0;
// GLOBAL: LEGOBATMAN 0x00ad117c
extern i16 *g_unk00ad117c;
// GLOBAL: LEGOBATMAN 0x00a95ff8
extern f32 g_unk00a95ff8;
void FUN_004de370(f32 y, i32 active0, i32 active1, f32 alpha, i32 *scores);

// FUNCTION: LEGOBATMAN 0x00493fe0
void HubDrawArcadeStats(f32 alpha) {
  const i32 menu = GetMenuID();
  const f64 alpha_scaled = alpha * 128.0;
  SmartTextEx(TTab[g_unk009cd7e4], 0.0f, HubEpisodeSubtitleY, 1.0f,
              HubEpisodeSubtitleSize, HubEpisodeSubtitleSize,
              HubEpisodeSubtitleSize, 0, HubEpisodeRed, HubEpisodeGreen,
              HubEpisodeBlue, 1.7f, 1, NULL, 0, (i32)(i64)alpha_scaled);
  i32 first;
  i32 second;
  if (menu == -1) {
    first = Player[0] != NULL && (Player[0]->flags1fc & 0x80) != 0;
    second = Player[1] != NULL && (Player[1]->flags1fc & 0x80) != 0;
  } else {
    first = HubMissionActive0;
    second = HubMissionActive1;
  }
  FUN_004de370(STATSPOSY, first, second, alpha, HubArcadeScore);
  i32 text;
  if (GetMenuID() == 0x12) {
    if (g_unk009c90a4 == 0 || g_unk009c9170 != 4) {
      return;
    }
    i32 unavailable;
    if (FUN_00648170(&unavailable, HubArcadeLevels) != NULL ||
        unavailable != 1) {
      return;
    }
    text = g_unk009cd7f0;
  } else {
    if (menu != -1 || Arcade_BothPlayersActive() != 0) {
      return;
    }
    if (g_unk00ad117c == NULL) {
      return;
    }
    text = *g_unk00ad117c;
  }
  if (text == -1) {
    return;
  }
  const f64 pulse =
      (f64)NuSinApprox(
          (u16)(i32)((f64)(NuFmod(g_unk00a95ff8, .5f) * 2.0f) * 65536.0)) *
          .25 +
      .75;
  SmartTextEx(TTab[text], 0.0f, HubEpisodeTitleY, 1.0f, HubEpisodeTitleSize,
              HubEpisodeTitleSize, HubEpisodeTitleSize, 0, 255, 0, 0, 1.7f, 1,
              NULL, 0, (i32)(i64)(pulse * alpha_scaled));
}

// GLOBAL: LEGOBATMAN 0x009c9088
extern i32 g_unk009c9088;
// GLOBAL: LEGOBATMAN 0x009c916c
extern i32 g_unk009c916c;
// GLOBAL: LEGOBATMAN 0x009cd740
extern i16 g_unk009cd740;
// GLOBAL: LEGOBATMAN 0x009cd744
extern i16 g_unk009cd744;
// GLOBAL: LEGOBATMAN 0x009cd748
extern i16 g_unk009cd748;
// GLOBAL: LEGOBATMAN 0x0093ea34
extern f32 HubBonusMenuY;
i32 FUN_00648d80(char *o, u32 mask, u32 value);
i32 FUN_00640aa0(void *list, u32 mask, u32 value, void *out, void *a, void *b,
                 i32 c);

// FUNCTION: LEGOBATMAN 0x004944b0
void HubDrawBonusModeMenu(i32 selected, f32 alpha) {
  if (g_unk009c90a4 != 0) {
    HubDrawArcadeMenu(selected, alpha);
    return;
  }
  char text[3][128];
  i32 count;
  if (g_unk009c9088 != -1) {
    NuStrCpy(text[0], TTab[g_unk009cd740]);
    NuStrCpy(text[1], TTab[g_unk009cd744]);
    NuStrCpy(text[2], TTab[g_unk009cd748]);
    const i32 character_area =
        FUN_00648d80(*(char **)&EDataList + g_unk009c9088 * 0x20, 5, 4);
    const i32 vehicle_area =
        FUN_00648d80(*(char **)&EDataList + g_unk009c9088 * 0x20, 5, 5);
    if (character_area != -1) {
      const i32 name = *(i16 *)(ADataList + character_area * 0xbc + 0x78);
      if (name != -1 && TTab[name] != NULL) {
        NuStrCat(text[1], " (");
        NuStrCat(text[1], TTab[name]);
        NuStrCat(text[1], ")");
      }
    }
    if (vehicle_area != -1) {
      const i32 name = *(i16 *)(ADataList + vehicle_area * 0xbc + 0x78);
      if (name != -1 && TTab[name] != NULL) {
        NuStrCat(text[2], " (");
        NuStrCat(text[2], TTab[name]);
        NuStrCat(text[2], ")");
      }
    }
    count = 3;
  } else {
    NuStrCpy(text[0],
             TTab[g_unk009c916c != -1
                      ? *(i16 *)(ADataList + g_unk009c916c * 0xbc + 0x78)
                      : -1]);
    count = 1;
  }
  const i32 full_opacity = (i32)(i64)(alpha * 128.0);
  f32 y = (f32)(HubBonusMenuY - (count - 1) * -0.10000000149011612);
  for (i32 i = 0; i < count; ++i) {
    i32 red;
    i32 green;
    i32 blue;
    if (selected != 0 && g_unk009c9170 == i) {
      if (menu_flash != 0) {
        red = MENUFLASH0R;
        green = MENUFLASH0G;
        blue = MENUFLASH0B;
      } else {
        red = MENUFLASH1R;
        green = MENUFLASH1G;
        blue = MENUFLASH1B;
      }
      if (menu_pulsate > 0.0f) {
        red = (i32)(MENUFLASH0R * menu_pulsate +
                    MENUFLASH1R * (1.0f - menu_pulsate));
        green = (i32)(MENUFLASH0G * menu_pulsate +
                      MENUFLASH1G * (1.0f - menu_pulsate));
        blue = (i32)(MENUFLASH0B * menu_pulsate +
                     MENUFLASH1B * (1.0f - menu_pulsate));
      }
    } else {
      red = MENUENTRYR;
      green = MENUENTRYG;
      blue = MENUENTRYB;
    }
    i32 opacity = full_opacity;
    if (i == 2 && FUN_00640aa0(&MiniKitCollection, 0x4000000, 0x4000000, NULL,
                               NULL, NULL, 0) < 1) {
      opacity = full_opacity / 4;
    }
    SmartTextEx(text[i], 0.0f, y, 1.0f, .7f, .7f, .7f, 0, red, green, blue,
                1.7f, 1, NULL, 0, opacity);
    y = (f32)(y - 0.20000000298023224);
  }
}

// GLOBAL: LEGOBATMAN 0x009cd6c8
extern i16 g_unk009cd6c8;
// GLOBAL: LEGOBATMAN 0x009cd728
extern i16 g_unk009cd728;

// FUNCTION: LEGOBATMAN 0x004974c0
static void Hub_DrawMiniKitPanel(i32 index, f32 phase) {
  char title[128];
  HubAreaInfo_FindFromAreaIndex(index);
  char *area = ADataList + index * 0xbc;
  const i32 alpha = (i32)(i64)(phase * 128.0);
  f32 scale;
  char *text;
  const char *save = g_unk009c59cc + index * 12;
  if (*(u8 *)(save + 0x77de) != 0) {
    scale = HubEpisodeTitleSize;
    const i32 kit = *(i16 *)(area + 0x92);
    if (kit != -1 && *(i32 *)(CDataList + kit * 0x48) != -1 &&
        *(i32 *)(CDataList + kit * 0x48) != g_unk009cd6c8) {
      SmartTextEx(TTab[*(i32 *)(CDataList + kit * 0x48)], 0.0f,
                  HubEpisodeTitleY, 1.0f, HubEpisodeSubtitleSize,
                  HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, 0,
                  HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL,
                  0, alpha);
    }
    sprintf(title, "(%s)", TTab[*(i16 *)(area + 0x78)]);
    text = title;
  } else if (*(u8 *)(save + 0x77dd) > 0) {
    scale = HubEpisodeSubtitleSize;
    Hub_DrawMiniKitCount(*(u8 *)(save + 0x77dd), 0.0f, HubEpisodeTitleY, 10,
                         phase);
    text = TTab[*(i16 *)(area + 0x78)];
  } else if (g_unk009c9130 != 0) {
    const i32 episode = *(i8 *)(area + 0x8e);
    if (episode != -1 && *(i8 *)(area + 0x8f) != -1) {
      scale = HubEpisodeSubtitleSize;
      Hub_DrawMiniKitCount(*(u8 *)(save + 0x77dd), 0.0f, HubEpisodeTitleY, 10,
                           phase);
      NuSPrintf(title, "%s, %s %i",
                TTab[*(i16 *)(*(char **)&EDataList + episode * 0x20)],
                TTab[g_unk009cd728],
                *(i8 *)(ADataList + index * 0xbc + 0x8f) + 1);
      text = title;
    } else {
      return;
    }
  } else if (*(u8 *)(save + 0x77da) != 0) {
    scale = HubEpisodeSubtitleSize;
    Hub_DrawMiniKitCount(*(u8 *)(save + 0x77dd), 0.0f, HubEpisodeTitleY, 10,
                         phase);
    sprintf(title, "%s", TTab[*(i16 *)(area + 0x78)]);
    text = title;
  } else {
    return;
  }
  if (scale > 0.0f && text != NULL) {
    SmartTextEx(text, 0.0f, HubEpisodeSubtitleY, 1.0f, scale, scale, scale, 0,
                HubEpisodeRed, HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL,
                0, alpha);
  }
}

struct HubStatsArea {
  char pad0[0x78];
  i16 name_id; // 0x78
  char pad7a[0x84 - 0x7a];
  u8 index; // 0x84
};
struct HubGameAreaSave { // size 0xc
  u8 pad0[3];
  u8 area_complete; // 0x3
  u8 pad4[4];
  f32 challenge_trial_time; // 0x8
};
struct HubGameSave {
  u8 pad0[0x77d8];
  HubGameAreaSave area_save[1]; // 0x77d8
};

// GLOBAL: LEGOBATMAN 0x00acad64
extern i32 g_unk00acad64;

// GLOBAL: LEGOBATMAN 0x00969630
extern f32 g_unk00969630[16];

// FUNCTION: LEGOBATMAN 0x00499fe0
static void FUN_00499fe0(f32 *dst) { NuMtxCopyInline(dst, g_unk00969630); }

// Keeps FUN_00499fe0 alive and static until its caller is in this file.
void Unk_InlineUser_00499fe0(f32 *a, f32 *b) {
  FUN_00499fe0(a);
  FUN_00499fe0(b);
}

struct Unk_00499ff0_s {
  f32 m[16];
  void CopyFromGlobal();
};

// FUNCTION: LEGOBATMAN 0x00499ff0
void Unk_00499ff0_s::CopyFromGlobal() { NuMtxCopyInline(m, g_unk00969630); }

// FUNCTION: LEGOBATMAN 0x0049a000
void Unk_0049a000(i32 value) { g_unk00acad64 = value; }

// GLOBAL: LEGOBATMAN 0x00aca68c
extern i32 g_unk00aca68c;
// GLOBAL: LEGOBATMAN 0x00aca690
extern i32 g_unk00aca690;

// FUNCTION: LEGOBATMAN 0x0049a010
i32 FUN_0049a010(void) { return g_unk00aca68c; }

// FUNCTION: LEGOBATMAN 0x0049a020
i32 FUN_0049a020(void) { return g_unk00aca690; }

// FUNCTION: LEGOBATMAN 0x0049a590
static void HubDrawSuperBonusStats(HubStatsArea *area, f32 alpha) {
  const i32 opacity = (i32)(alpha * 128.0);
  if (area == NULL) {
    SmartTextEx((char *)"?", 0.0f, HubEpisodeSubtitleY, 1.0f,
                HubEpisodeSubtitleSize, HubEpisodeSubtitleSize,
                HubEpisodeSubtitleSize, 0, HubEpisodeRed, HubEpisodeGreen,
                HubEpisodeBlue, 1.7f, 1, NULL, 0, opacity);
    return;
  }
  SmartTextEx(TTab[area->name_id], 0.0f, HubEpisodeSubtitleY, 1.0f,
              HubEpisodeSubtitleSize, HubEpisodeSubtitleSize,
              HubEpisodeSubtitleSize, 0, HubEpisodeRed, HubEpisodeGreen,
              HubEpisodeBlue, 1.7f, 1, NULL, 0, opacity);
  if (((HubGameSave *)g_unk009c59cc)->area_save[area->index].area_complete !=
      0) {
    char text[64];
    SmartTextEx(TTab[g_unk009cd730], 0.0f, (f32)(HubEpisodeTitleY + 0.125),
                1.0f, HubEpisodeTitleSize, HubEpisodeTitleSize,
                HubEpisodeTitleSize, 0, 191, 0, 127, 0.7f, 1, NULL, 0, opacity);
    Text_MakeTime(((HubGameSave *)g_unk009c59cc)
                      ->area_save[area->index]
                      .challenge_trial_time,
                  1, 1, 1, text);
    Text3DEx(text, 0.0f, HubEpisodeTitleY, 1.0f, HubEpisodeSubtitleSize,
             HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, 0, 255, 255, 255,
             opacity);
    if (EpisodeGoldBrickForSuperBonus != 0) {
      Hub_DrawImportantBrick(181, 0.0f, (f32)(HubEpisodeTitleY + 0.125), alpha,
                             -1, -1);
    }
  }
}

// GLOBAL: LEGOBATMAN 0x009cd734
extern i16 g_unk009cd734;
// GLOBAL: LEGOBATMAN 0x00ab0920
extern i32 EpisodeGoldBrickForSuperStory;
i32 FUN_00648d80(char *o, u32 mask, u32 value);
void Text_MakeScore(u32 score, char *text);

// FUNCTION: LEGOBATMAN 0x0049a030
static void HubDrawBonusStats(f32 alpha, i32 area, i32 episode, i32 mode) {
  char text[64];
  char score[64];
  if (episode == -1) {
    if (area == -1) {
      return;
    }
    episode = *(i8 *)(ADataList + area * 0xbc + 0x8e);
    if (episode == -1) {
      return;
    }
  }
  const i32 opacity = (i32)(alpha * 128.0);
  const i32 character_area =
      FUN_00648d80(*(char **)&EDataList + episode * 0x20, 5, 4);
  const i32 vehicle_area =
      FUN_00648d80(*(char **)&EDataList + episode * 0x20, 5, 5);
  SmartTextEx(TTab[-1], 0.0f, HubEpisodeSubtitleY, 1.0f, HubEpisodeSubtitleSize,
              HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, 0, HubEpisodeRed,
              HubEpisodeGreen, HubEpisodeBlue, 1.7f, 1, NULL, 0, opacity);
  f32 x;
  f32 time;
  switch (mode) {
  case 0:
    x = -0.4f;
    time = *(f32 *)(g_unk009c59cc + episode * 12 + 0x7b38);
    SmartTextEx(TTab[g_unk009cd734], 0.4f, (f32)(HubEpisodeTitleY + 0.125),
                1.0f, HubEpisodeTitleSize, HubEpisodeTitleSize,
                HubEpisodeTitleSize, 0, 191, 0, 127, 0.7f, 1, NULL, 0, opacity);
    Text_MakeScore(*(u32 *)(g_unk009c59cc + episode * 12 + 0x7b3c), score);
    Text3DEx(score, 0.4f, HubEpisodeTitleY, 1.0f, HubEpisodeSubtitleSize,
             HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, 0, 255, 255, 255,
             opacity);
    break;
  case 1:
    if (character_area == -1) {
      return;
    }
    time = *(f32 *)(g_unk009c59cc + character_area * 12 + 0x77e0);
    x = 0.0f;
    break;
  case 2:
    if (vehicle_area == -1) {
      return;
    }
    time = *(f32 *)(g_unk009c59cc + vehicle_area * 12 + 0x77e0);
    x = 0.0f;
    break;
  default:
    time = 0.0f;
    x = 0.0f;
    break;
  }
  if (mode != -1) {
    SmartTextEx(TTab[g_unk009cd730], x, (f32)(HubEpisodeTitleY + 0.125), 1.0f,
                HubEpisodeTitleSize, HubEpisodeTitleSize, HubEpisodeTitleSize,
                0, 191, 0, 127, 0.7f, 1, NULL, 0, opacity);
    Text_MakeTime(time, 1, 1, 1, text);
    Text3DEx(text, x, HubEpisodeTitleY, 1.0f, HubEpisodeSubtitleSize,
             HubEpisodeSubtitleSize, HubEpisodeSubtitleSize, 0, 255, 255, 255,
             opacity);
  } else {
    i32 total = 0;
    i32 count = 0;
    if (character_area != -1) {
      total++;
      if (*(f32 *)(g_unk009c59cc + character_area * 12 + 0x77e0) <
          *(u16 *)(ADataList + character_area * 0xbc + 0x8c)) {
        count++;
      }
    }
    if (vehicle_area != -1) {
      total++;
      if (*(f32 *)(g_unk009c59cc + vehicle_area * 12 + 0x77e0) <
          *(u16 *)(ADataList + vehicle_area * 0xbc + 0x8c)) {
        count++;
      }
    }
    if (EpisodeGoldBrickForSuperStory != 0) {
      total++;
      if (*(u8 *)(g_unk009c59cc + episode * 12 + 0x7b40) != 0) {
        count++;
      }
    }
    Hub_DrawImportantBrick(181, 0.0f, HubEpisodeTitleY, alpha, count, total);
  }
}

// GLOBAL: LEGOBATMAN 0x009c9184
extern f32 g_unk009c9184;
// GLOBAL: LEGOBATMAN 0x009c909c
extern f32 g_unk009c909c;
// GLOBAL: LEGOBATMAN 0x009cabec
extern f32 *g_unk009cabec;
// GLOBAL: LEGOBATMAN 0x00ad7300
extern f32 g_unk00ad7300;
extern i32 last_hub_area;
extern f32 MainRenderTime;
void FUN_00496b60(f32 alpha, i32 area, i32 flag);
i32 GetParentMenuID(void);

// FUNCTION: LEGOBATMAN 0x0049a810
void HubDrawSelectMode(void) {
  const i32 state = g_unk009c90ac;
  if ((state == 2 || state == 1 || state == 3) && g_unk00a97d70 > 0.0f) {
    return;
  }
  if (state == 4 && g_unk009cabec[1] > 0.0f) {
    return;
  }
  f32 alpha = 1.0f;
  if (state == 2 || state == 1 || state == 3 || state == 4) {
    if (!(g_unk009c9184 < 0.5f)) {
      return;
    }
    alpha = 1.0f - NuSinApprox((i32)(g_unk009c9184 / g_unk009c909c * 16384.0));
    if (!(alpha > 0.0f)) {
      return;
    }
  }
  if (((HubFreeArea *)ADataList)[last_hub_area].flags & 0x100) {
    HubDrawSuperBonusStats(
        (HubStatsArea *)&((HubFreeArea *)ADataList)[last_hub_area], alpha);
  } else if (((HubFreeArea *)ADataList)[last_hub_area].flags & 4) {
    HubDrawBonusStats(alpha, -1, g_unk009c9088, -1);
  } else {
    FUN_00496b60(alpha, last_hub_area, g_unk009c90b8);
  }

  const f32 first_alpha =
      (HubMissionActive0 != 0 ? 1.0f : g_unk009437e8) * alpha;
  FUN_0061f8f0(HubFreePlayModel[0],
               Player[0] != 0 ? *(IconDrawName **)((u8 *)Player[0] + 0x1144)
                              : 0,
               -g_unk00943814, STATSPOSY, 0.0f, g_unk00943810, 0x85,
               first_alpha, first_alpha, 1, 0);
  const f32 second_alpha =
      (HubMissionActive1 != 0 ? 1.0f : g_unk009437e8) * alpha;
  FUN_0061f8f0(HubFreePlayModel[1],
               Player[1] != 0 ? *(IconDrawName **)((u8 *)Player[1] + 0x1144)
                              : 0,
               g_unk00943814, STATSPOSY, 0.0f, g_unk00943810, 0x84,
               second_alpha, second_alpha, 1, 0);

  if (GetParentMenuID() == 0x10) {
    HubDrawSelectModeMenu(1, g_unk00ad7300 * alpha);
  } else {
    if (MainRenderTime <= 0.0f) {
      HubDrawSelectModeMenu(1, alpha);
    } else if (MainRenderTime < 1.0f) {
      HubDrawSelectModeMenu(
          0, (1.0f -
              NuSinApprox(0x4000 - (i32)((1.0f - MainRenderTime) * -16384.0))) *
                 alpha);
    }
    if (MainRenderTime > 0.0f) {
      return;
    }
  }
  if (g_unk009c90ac == 0 && alpha == 1.0f) {
    DrawPlayerIconPrompts(HubMissionActive0, g_unk009cd8bc, 1.0f, -1,
                          g_unk009cd8c0, -1, g_unk009cda70, HubMissionActive1,
                          g_unk009cd8bc, 1.0f, -1, g_unk009cd8c0, -1,
                          g_unk009cda70);
  }
}

extern i32 g_unk009c96c4;
extern f32 g_unk009c90a8;
extern f32 g_unk009c96d0;
extern f32 HubBlipL[2];
extern f32 HubBlipR[2];
extern f32 HubBlipU[2];
extern f32 HubBlipD[2];
extern char *g_unk00936e6c;
extern char *g_unk00936e70;

// FUNCTION: LEGOBATMAN 0x0049abf0
void HubDrawBonusMode(void) {
  const i32 state = g_unk009c96c4;
  if ((state == 1 || state == 2 || state == 3 || state == 4) &&
      g_unk00a97d70 > 0.0f) {
    return;
  }
  f32 alpha = 1.0f;
  if (state == 1 || state == 2 || state == 3 || state == 4) {
    if (!(g_unk009c90a8 < 0.5f)) {
      return;
    }
    alpha = 1.0f - NuSinApprox((i32)(g_unk009c90a8 / g_unk009c96d0 * 16384.0));
    if (!(alpha > 0.0f)) {
      return;
    }
  }
  if (g_unk009c90a4 != 0) {
    HubDrawArcadeStats(alpha);
  } else if (g_unk009c9088 != -1) {
    HubDrawBonusStats(alpha, -1, g_unk009c9088, g_unk009c9170);
  } else {
    HubDrawSuperBonusStats(
        g_unk009c916c != -1 ? (HubStatsArea *)(ADataList + g_unk009c916c * 0xbc)
                            : NULL,
        alpha);
  }

  f32 icon_alpha = (HubMissionActive0 != 0 ? 1.0f : g_unk009437e8) * alpha;
  FUN_0061f8f0(HubFreePlayModel[0],
               Player[0] != 0 ? *(IconDrawName **)((u8 *)Player[0] + 0x1144)
                              : 0,
               -g_unk00943814, STATSPOSY, 0.0f, g_unk00943810, 0x85, icon_alpha,
               icon_alpha, 1, 0);
  icon_alpha = (HubMissionActive1 != 0 ? 1.0f : g_unk009437e8) * alpha;
  FUN_0061f8f0(HubFreePlayModel[1],
               Player[1] != 0 ? *(IconDrawName **)((u8 *)Player[1] + 0x1144)
                              : 0,
               g_unk00943814, STATSPOSY, 0.0f, g_unk00943810, 0x84, icon_alpha,
               icon_alpha, 1, 0);

  if (MainRenderTime <= 0.0f) {
    HubDrawBonusModeMenu(1, alpha);
  } else if (MainRenderTime < 1.0f) {
    HubDrawBonusModeMenu(
        0, (1.0f -
            NuSinApprox(0x4000 - (i32)((1.0f - MainRenderTime) * -16384.0))) *
               alpha);
  }
  if (MainRenderTime > 0.0f || g_unk009c96c4 != 0 || alpha != 1.0f) {
    return;
  }
  f32 prompt_alpha = 1.0f;
  if (g_unk009c90a4 != 0) {
    prompt_alpha = 0.333f;
    if ((g_unk009c9170 == 4 && FUN_00648170(NULL, HubArcadeLevels) != NULL) ||
        (g_unk009c9170 == 3 && HubArcadeEntries[3].index == 1)) {
      prompt_alpha = 1.0f;
    }
    const i32 colour = menu_flash != 0 ? 191 : 255;
    const f32 y = (f32)(STATSPOSY - 0.22499999403953552);
    for (i32 player = 0; player < 2; ++player) {
      if ((&HubMissionActive0)[player] == 0) {
        continue;
      }
      const f32 x = player == 0 ? -g_unk00943814 : g_unk00943814;
      i32 horizontal_alpha;
      if (g_unk009c9170 == 4) {
        horizontal_alpha = 32;
      } else if (g_unk009c9170 == 3 && HubArcadeScore[0] == 0 &&
                 HubArcadeScore[1] == 0) {
        horizontal_alpha = 32;
      } else {
        horizontal_alpha = 128;
      }
      const f32 left = HubBlipL[player] > 0.0f ? 0.015000001f : 0.0f;
      Text3DEx("<", (f32)(x - 0.05000000074505806 - left), y, 1.0f, 0.5f, 0.5f,
               0.5f, 0, colour, colour, colour, horizontal_alpha);
      const f32 right = HubBlipR[player] > 0.0f ? 0.015000001f : 0.0f;
      Text3DEx(">", (f32)(x + 0.05000000074505806 + right), y, 1.0f, 0.5f, 0.5f,
               0.5f, 0, colour, colour, colour, horizontal_alpha);
      const f32 up = HubBlipU[player] > 0.0f ? -0.021000002f : 0.0f;
      Text3DEx(g_unk00936e6c, x, (f32)(y - (-0.07000000029802322) - up), 1.0f,
               0.5f, 0.5f, 0.5f, 0, colour, colour, colour,
               g_unk009c9170 != 0 ? 128 : 32);
      const f32 down = HubBlipD[player] > 0.0f ? -0.021000002f : 0.0f;
      Text3DEx(g_unk00936e70, x, (f32)(y - 0.07000000029802322 + down), 1.0f,
               0.5f, 0.5f, 0.5f, 0, colour, colour, colour,
               g_unk009c9170 >= 4 ? 32 : 128);
    }
  }
  DrawPlayerIconPrompts(HubMissionActive0, g_unk009cd8bc, prompt_alpha, -1,
                        g_unk009cd8c0, -1, -1, HubMissionActive1, g_unk009cd8bc,
                        prompt_alpha, -1, g_unk009cd8c0, -1, -1);
}

extern u32 g_unk0095f738;
extern u32 g_unk0095f73c;
extern u32 g_unk0095f778;
extern u32 g_unk0095f77c;
extern i32 g_unk009c9700;
extern i32 g_unk009c9704;
extern i32 g_unk009c9708;
extern f32 g_unk009c96fc;
extern f32 g_unk009c96f8;
extern f32 g_unk009c96f0;
extern i32 g_unk009c96ec;

extern f32 g_unk009c90b0;
extern f32 g_unk009c912c;
extern f32 g_unk009cca78;
extern u8 g_unk00aca818[];
extern u8 g_unk00aca82e;
extern f32 g_unk00aca848;
extern u8 *g_unk00aca594;
extern i32 g_unk00acb6dc;
extern i32 g_unk00aca560;
extern char *g_unk00aca554;
extern nuvec_s g_unk0093ea38;
struct HubPadView {
  u32 held;
  u32 pressed;
  char pad8[0x58];
};
extern HubPadView g_unk00a9638c[2];
i32 TriggerAutoSave(void);
void PlaySfx(char *name, struct nuvec_s *position);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

Unk49b2e0Area *FUN_00401023(char *area);
extern i32 g_unk0096067c;
extern i32 g_unk00960680;
extern u16 g_unk00aca814;
extern u16 g_unk00aca816;
extern f32 g_unk009c90bc;
extern i32 g_unk009c9124;
extern f32 g_unk009c90a0;
extern i32 g_unk009c9120;
extern i32 g_unk009c96b0;

// FUNCTION: LEGOBATMAN 0x0049b2e0
void FUN_0049b2e0(i32 area, i32 a, i32 b) {
  Unk49b2e0Area *p;
  if (((HubFreeArea *)ADataList)[area].flags & 1)
    p = (Unk49b2e0Area *)VehicleArea_GetCollection(
        (AREADATA_s *)&((HubFreeArea *)ADataList)[area]);
  else
    p = &g_unk009c58b8;
  i32 first;
  i32 second;
  if (p->f16 & 1) {
    first = a;
    if (first == -1)
      first = p->f0->f0;
    second = b;
    if (second == -1)
      second = p->f0->f1c;
  } else {
    first = second = -1;
  }
  Hub_MakeFreePlayList(first, second);
  if (first != -1 && second != -1) {
    g_unk00aca814 = (u16)first;
    g_unk00aca816 = (u16)second;
  } else {
    g_unk00aca814 = (u16)g_unk0096067c;
    g_unk00aca816 = (u16)g_unk00960680;
  }
  g_unk009c90bc = 0.0f;
  g_unk009c9124 = 0;
  g_unk009c911c[0] = 0;
  g_unk009c90a0 = 1.0f;
  g_unk009c9120 = 0;
  g_unk009cacb0[0] = 0.0f;
  g_unk009caca8[0] = 0.0f;
  g_unk009cacdc[0] = 0.0f;
  g_unk009cac94[0] = 0.0f;
  g_unk009cacb0[1] = 0.0f;
  g_unk009caca8[1] = 0.0f;
  g_unk009cacdc[1] = 0.0f;
  g_unk009cac94[1] = 0.0f;
  for (i32 i = 0; i < 4; i++) {
    g_unk009c9734[i] = qrand();
    g_unk009c973c[i] = 0.0f;
  }
  g_unk009c96b0 = area;
}

enum HubFreePlayMenuMode {
  FREEPLAY_MENU_OPENING,
  FREEPLAY_MENU_CHOOSING,
  FREEPLAY_MENU_CANCELLED,
  FREEPLAY_MENU_CONFIRMED,
  FREEPLAY_MENU_STARTING
};
// GLOBAL: LEGOBATMAN 0x009c98d8
extern APICHARACTERMODELLIST HubFreePlayDrawList[];
// GLOBAL: LEGOBATMAN 0x0093ea50
extern f32 HubFreePlayFinalSize;
// GLOBAL: LEGOBATMAN 0x0093ea54
extern f32 HubFreePlayBigY;
// GLOBAL: LEGOBATMAN 0x0093ea58
extern f32 HubFreePlayBigSize;
// GLOBAL: LEGOBATMAN 0x0093ea5c
extern f32 HubFreePlayNameY;
// GLOBAL: LEGOBATMAN 0x0093ea60
extern f32 HubFreePlayNameSize;
// GLOBAL: LEGOBATMAN 0x0093ea64
extern i32 HubFreePlayNameAlign;
// GLOBAL: LEGOBATMAN 0x00965954
extern f32 g_unk00965954; // icon dx
// GLOBAL: LEGOBATMAN 0x00965958
extern f32 g_unk00965958; // icon dy
// GLOBAL: LEGOBATMAN 0x00965960
extern f32 g_unk00965960; // icon size
// GLOBAL: LEGOBATMAN 0x00965964
extern f32 g_unk00965964; // collection y
// GLOBAL: LEGOBATMAN 0x009cd878
extern "C" i16 g_unk009cd878;
// GLOBAL: LEGOBATMAN 0x009cda6c
extern i16 g_unk009cda6c;
// GLOBAL: LEGOBATMAN 0x009cd8c4
extern i16 g_unk009cd8c4;
// GLOBAL: LEGOBATMAN 0x009cda94
extern i16 g_unk009cda94;
// GLOBAL: LEGOBATMAN 0x009d08d0
extern PC_DEVICE_BACKEND g_unk009d08d0;
extern f32 g_unk00a97d70;
extern i32 last_hub_area;
struct Unk00640b80Collection;
void Collection_Draw(Unk00640b80Collection *collection, f32 x, f32 y, f32 scale,
                     APICHARACTERMODELLIST_s *models, f32 alpha,
                     i32 hide_selected);
i32 InModelList(APICHARACTERMODELLIST_s *list, i32 id, i32 *out_index);
char *GameObj_GetName(i32 model, GameObject_s *object, char *buffer,
                      i32 use_file_name);

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOBATMAN 0x0049b440
void HubDrawFreePlaySelect(void) {
  f32 alpha;
  f32 opacity;
  f32 progress;
  f32 base_size;
  f32 target_size;
  f32 eased;
  f32 x;
  f32 base_y;
  HubCursorCollection *collection;
  if (((HubFreeArea *)ADataList)[g_unk009c96b0].flags & 1) {
    collection = (HubCursorCollection *)VehicleArea_GetCollection(
        (AREADATA_s *)&((HubFreeArea *)ADataList)[g_unk009c96b0]);
  } else {
    collection = (HubCursorCollection *)&g_unk009c58b8;
  }
  if (g_unk00a97d70 > 0.0f) {
    return;
  }
  if (g_unk009c9124 == FREEPLAY_MENU_OPENING) {
    alpha = (f32)(g_unk009c90bc / (g_unk009c90a0 * .5));
    if (alpha > 1.0f) {
      alpha = 1.0f;
    }
    alpha = 1.0f - alpha;
    if (alpha > 0.0f) {
      if ((((HubFreeArea *)ADataList)[last_hub_area].flags & 0x100) != 0) {
        HubDrawSuperBonusStats(
            (HubStatsArea *)&((HubFreeArea *)ADataList)[last_hub_area], alpha);
        HubDrawBonusModeMenu(0, alpha);
      } else if ((((HubFreeArea *)ADataList)[last_hub_area].flags & 4) != 0) {
        if (g_unk009c90a4 != 0) {
          HubDrawArcadeStats(alpha);
        } else {
          HubDrawBonusStats(alpha, -1, g_unk009c9088, g_unk009c9170);
        }
        HubDrawBonusModeMenu(0, alpha);
      } else {
        FUN_00496b60(alpha, last_hub_area, -1);
        HubDrawSelectModeMenu(0, alpha);
      }
    }
  }
  if (g_unk009c9124 != FREEPLAY_MENU_CONFIRMED &&
      g_unk009c9124 != FREEPLAY_MENU_STARTING) {
    if (g_unk009c9124 == FREEPLAY_MENU_CANCELLED) {
      if (g_unk009c90bc >= g_unk009c90a0 - .10000000149011612) {
        alpha = 0.0f;
      } else {
        alpha =
            (f32)(1.0f - g_unk009c90bc / (g_unk009c90a0 - .10000000149011612));
      }
    } else {
      alpha = 1.0f;
    }
    {
      i32 model = PlayerID[0];
      opacity = (g_unk00aca818[0] != 0 ? 1.0f : g_unk009437e8) * alpha;
      if (g_unk009c96b8[0] > 0.0f) {
        progress = g_unk009c96b8[0] / g_unk0093f584;
        if (g_unk009c911c[0] == 0) {
          progress = 1.0f - progress;
        }
        opacity *= progress;
      } else if (g_unk009c911c[0] != 0) {
        model = HubFreePlayModel[0];
      }
      if (opacity > 0.0f) {
        FUN_0061f8f0(
            model,
            Player[0] != 0 ? *(IconDrawName **)((u8 *)Player[0] + 0x1144) : 0,
            -g_unk00943814, STATSPOSY, 0.0f, g_unk00943810, 0x85, opacity,
            opacity, 1, NULL);
      }
    }
    {
      i32 model = PlayerID[1];
      opacity = (g_unk00aca818[1] != 0 ? 1.0f : g_unk009437e8) * alpha;
      if (g_unk009c96b8[1] > 0.0f) {
        progress = g_unk009c96b8[1] / g_unk0093f584;
        if (g_unk009c911c[1] == 0) {
          progress = 1.0f - progress;
        }
        opacity *= progress;
      } else if (g_unk009c911c[1] != 0) {
        model = HubFreePlayModel[1];
      }
      if (opacity > 0.0f) {
        FUN_0061f8f0(
            model,
            Player[1] != 0 ? *(IconDrawName **)((u8 *)Player[1] + 0x1144) : 0,
            g_unk00943814, STATSPOSY, 0.0f, g_unk00943810, 0x84, opacity,
            opacity, 1, NULL);
      }
    }
    if (g_unk009c9124 == FREEPLAY_MENU_CHOOSING) {
      for (i32 player = 0; player < 2; ++player) {
        const i32 other = (player + 1) & 1;
        if (g_unk00aca818[player] == 0) {
          continue;
        }
        i32 model = HubFreePlayModel[player];
        if (Collection_Got(model) == 0) {
          model = -1;
        }
        opacity = g_unk00aca818[player] != 0 ? 1.0f : g_unk009437e8;
        if (g_unk009c96b8[player] <= 0.0f) {
          opacity *= g_unk009c9104[player];
        }
        i32 frame;
        f32 target_x;
        if (player == 0) {
          x = -.4f;
          frame = 0x85;
          target_x = -g_unk00943814;
        } else {
          x = .4f;
          frame = 0x84;
          target_x = g_unk00943814;
        }
        if (g_unk00aca818[other] == 0) {
          x = 0.0f;
        }
        base_y = HubFreePlayBigY;
        base_size = HubFreePlayBigSize;
        if (g_unk00ab0578 != NULL && g_unk00ab0578[0xc] != 0) {
          base_size = (f32)(base_size * .875);
        }
        f32 target_y = STATSPOSY;
        target_size = g_unk00965960;
        f32 text_alpha;
        if (g_unk009c96b8[player] > 0.0f) {
          progress = g_unk009c96b8[player] / g_unk0093f584;
          if (g_unk009c911c[player] == 0) {
            progress = 1.0f - progress;
          }
          eased =
              (f32)(1.0 -
                    (NuSinApprox(0x4000 - (i32)((1.0f - progress) * -32768.0)) +
                     1.0) *
                        .5);
          text_alpha = progress;
        } else {
          eased = 0.0f;
          if (g_unk009c911c[player] != 0) {
            opacity = 0.0f;
            text_alpha = 0.0f;
          } else {
            text_alpha = 1.0f;
          }
        }
        if (opacity > 0.0f) {
          FUN_0061f8f0(model, NULL, (target_x - x) * eased + x,
                       (target_y - base_y) * eased + base_y, 0.0f,
                       (target_size - base_size) * eased + base_size, frame,
                       opacity, opacity, 1, NULL);
        }
        if (model != -1 && text_alpha > 0.0f) {
          char name[128];
          SmartTextEx(GameObj_GetName(model, NULL, name, 0), x,
                      HubFreePlayNameY, 1.0f, HubFreePlayNameSize,
                      HubFreePlayNameSize, HubFreePlayNameSize,
                      HubFreePlayNameAlign, 255, 191, 0, 0.75f, 2, NULL, 0,
                      (i32)(opacity * 128.0 * text_alpha));
        }
      }
    }
  }
  APICHARACTERMODELLIST *list = HubFreePlayDrawList;
  if (g_unk009c9124 == FREEPLAY_MENU_OPENING) {
    list[0].model_id = HubFreePlayModel[0];
    list[1].model_id = HubFreePlayModel[1];
    list[2].model_id = -1;
    base_y = -((1.0f - NuFabs(g_unk00965964)) + 1.0f);
    const f32 y =
        (g_unk00965964 - base_y) *
            NuSinApprox((i32)(g_unk009c90bc / g_unk009c90a0 * 16384.0)) +
        base_y;
    Collection_Draw((Unk00640b80Collection *)collection, 0.0f, y,
                    collection->scale, (APICHARACTERMODELLIST_s *)list, 1.0f,
                    1);
    HubDrawIconCursors(collection, 1, 1.0f, 1.0f);
    return;
  }
  if (g_unk009c9124 == FREEPLAY_MENU_CHOOSING) {
    list[0].model_id = HubFreePlayModel[0];
    list[1].model_id = HubFreePlayModel[1];
    list[2].model_id = -1;
    Collection_Draw((Unk00640b80Collection *)collection, 0.0f, g_unk00965964,
                    collection->scale, (APICHARACTERMODELLIST_s *)list, 1.0f,
                    1);
    HubDrawIconCursors(collection, 1, 1.0f, 1.0f);
    i32 select[2];
    i32 back[2];
    i32 status[2];
    for (i32 player = 0; player < 2; ++player) {
      const i32 other = (player + 1) & 1;
      status[player] = back[player] = select[player] = -1;
      switch (g_unk009c911c[player]) {
      case 0:
        if (g_unk009c96b8[player] <= 0.0f) {
          select[player] = g_unk009cd8bc;
          back[player] = g_unk009cd878;
          status[player] = g_unk009cda70;
        }
        break;
      case 1:
        if (g_unk009c96b8[player] <= 0.0f) {
          select[player] = g_unk009cd898;
          back[player] = g_unk009cd8a8;
          status[player] = g_unk009cda6c;
        }
        break;
      case 2:
      case 3:
        if (g_unk00aca818[other] != 0 &&
            g_unk009c911c[other] < g_unk009c911c[player]) {
          back[player] = g_unk009cd8c4;
          status[player] = g_unk009cda94;
        }
        break;
      }
    }
    DrawPlayerIconPrompts(HubMissionActive0, select[0], 1.0f, -1, back[0], -1,
                          status[0], HubMissionActive1, select[1], 1.0f, -1,
                          back[1], -1, status[1]);
    return;
  }
  if (g_unk009c9124 != FREEPLAY_MENU_CONFIRMED &&
      g_unk009c9124 != FREEPLAY_MENU_STARTING) {
    if (g_unk009c9124 == FREEPLAY_MENU_CANCELLED) {
      list[0].model_id = HubFreePlayModel[0];
      list[1].model_id = HubFreePlayModel[1];
      i32 count = 2;
      for (i32 i = 0; i < fpcount; ++i) {
        list[count++] = fplist[i];
      }
      list[count].model_id = -1;
      f32 cursor_alpha;
      if (g_unk009c90bc >= g_unk009c90a0 - .10000000149011612) {
        alpha = cursor_alpha = 0.0f;
      } else {
        alpha = cursor_alpha =
            (f32)(1.0f - g_unk009c90bc / (g_unk009c90a0 - .10000000149011612));
      }
      Collection_Draw((Unk00640b80Collection *)collection, 0.0f, g_unk00965964,
                      collection->scale, (APICHARACTERMODELLIST_s *)list, alpha,
                      1);
      HubDrawIconCursors(collection, 1, 1.0f, cursor_alpha);
      return;
    }
    return;
  }
  list[0].model_id = HubFreePlayModel[0];
  list[1].model_id = HubFreePlayModel[1];
  i32 count = 2;
  list[count].model_id = -1;
  for (i32 i = 0; i < fpcount; ++i) {
    if (InModelList((APICHARACTERMODELLIST_s *)list, fplist[i].model_id,
                    NULL) == 0) {
      list[count++] = fplist[i];
      list[count].model_id = -1;
    }
  }
  list[count++].model_id = -1;
  progress = g_unk009c90bc / g_unk009c90a0;
  if (g_unk009c9124 == FREEPLAY_MENU_CONFIRMED) {
    opacity = g_unk009c90bc < .800000011920929
                  ? (f32)(1.0 - g_unk009c90bc / .800000011920929)
                  : 0.0f;
    Collection_Draw((Unk00640b80Collection *)collection, 0.0f, g_unk00965964,
                    collection->scale, (APICHARACTERMODELLIST_s *)list, opacity,
                    1);
  }
  --count;
  f32 size = HubFreePlayFinalSize;
  if (count > 8) {
    size = (f32)(HubFreePlayFinalSize - (count - 8) * .019999999552965164);
  }
  if (size < .10000000149011612) {
    size = .1f;
  }
  eased = size / g_unk00965960;
  f32 dx = g_unk00965954 * eased;
  if (g_unk00ab0578 != NULL && g_unk00ab0578[0xc] != 0) {
    dx = (f32)(dx * ((f64)(4.0f / 3.0f) / g_unk009d08d0.GetActiveAspect()));
  }
  const f32 dy = (f32)(g_unk00965958 * eased * .5 * .875);
  x = (f32) - ((count - 1) * dx * .5 * .5);
  for (i32 i = 0; i < count; ++i, x = (f32)(x + dx * .5)) {
    const i32 model = list[i].model_id;
    f32 y = (i & 1) == 0 ? -dy : dy;
    f32 draw_x;
    f32 draw_size;
    f32 draw_alpha;
    i32 frame;
    if (g_unk009c9124 == FREEPLAY_MENU_CONFIRMED) {
      f32 source_x;
      f32 opacity;
      if (i == 0) {
        source_x = -g_unk00943814;
        base_y = STATSPOSY;
        base_size = g_unk00965960;
        opacity = g_unk00aca818[0] != 0 ? 1.0f : g_unk009437e8;
        frame = 0x85;
      } else if (i == 1) {
        source_x = g_unk00943814;
        base_y = STATSPOSY;
        base_size = g_unk00965960;
        opacity = g_unk00aca818[1] != 0 ? 1.0f : g_unk009437e8;
        frame = 0x84;
      } else {
        const i32 index =
            InCollectList_Index(model, collection->list, collection->count);
        if (index == -1) {
          continue;
        }
        source_x = collection->list[index].grid_x;
        base_y = collection->list[index].grid_y;
        base_size = collection->scale * g_unk00965960;
        if (g_unk00ab0578 != NULL && g_unk00ab0578[0xc] != 0) {
          base_size = (f32)(base_size * .875);
        }
        opacity = 1.0f;
        frame = 0x86;
      }
      target_size = size;
      if (g_unk00ab0578 != NULL && g_unk00ab0578[0xc] != 0) {
        target_size = (f32)(target_size * .875);
      }
      eased =
          (f32)(1.0 -
                (NuSinApprox(0x4000 - (i32)(progress * -32768.0)) + 1.0) * .5);
      draw_x = (x - source_x) * eased + source_x;
      y = (y - base_y) * eased + base_y;
      draw_size = (target_size - base_size) * eased + base_size;
      draw_alpha = (1.0f - opacity) * eased + opacity;
    } else {
      if (i == 0) {
        frame = 0x85;
      } else {
        frame = i == 1 ? 0x84 : 0x86;
      }
      draw_x =
          (f32)((1.0 - NuSinApprox(0x4000 - (i32)(progress * -16384.0))) * 2.0 +
                x);
      draw_size = size;
      if (g_unk00ab0578 != NULL && g_unk00ab0578[0xc] != 0) {
        draw_size = (f32)(draw_size * .875);
      }
      draw_alpha = 1.0f;
    }
    FUN_0061f8f0(model, NULL, draw_x, y, 0.0f, draw_size, frame, draw_alpha,
                 draw_alpha, 1, NULL);
  }
}
extern char g_unk009ca3c0[], g_unk009ca3cc[], g_unk009ca3d8[], g_unk009ca3e4[],
    g_unk009ca3f0[], g_unk009ca3fc[], g_unk009ca408[], g_unk009ca414[],
    g_unk009ca420[];
struct HubMkPiece {
  nuhspecial_s special;
  numtx_s matrix; // 0x0c
  u8 pad4c[0x66 - 0x4c];
  u8 enabled; // 0x66
  u8 pad67;
};
struct MINIKIT {
  u32 pad0;
  HubMkPiece *pieces; // 4
  u8 piece_count;     // 8
  u8 pad9[3];
  nuhspecial_s shadow; // 0xc
};
struct Unk009c96b4 {
  u8 pad0[0x28];
  f32 f28;
};
// GLOBAL: LEGOBATMAN 0x009c96b4
extern Unk009c96b4 *g_unk009c96b4;
// GLOBAL: LEGOBATMAN 0x00acb6b4
extern f32 g_unk00acb6b4[2];
// GLOBAL: LEGOBATMAN 0x00acb6a0
extern u16 g_unk00acb6a0[2];
extern u32 g_unk0095f728;
extern u32 g_unk0095f72c;
extern u8 HubMissionActive0;
extern u8 HubMissionActive1;
extern f32 g_unk00a96024;
extern "C" int abs(int);
i32 RotDiff(u16 current, u16 target);
u16 SeekRot(u16 current, u16 target, f32 rate);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *difference);
f32 SeekValF(f32 current, f32 target, f32 rate);
void NewRumbleAllPlayers(float strength, float duration, i32 frames, i32);
void PushAway(nuvec_s *position, f32 radius, i32 minimum, i32 maximum,
              i32 object_, i32 excluded, i32 excluded_count,
              f32 speed_multiplier, i32 flags);
struct AIANTINODE *AIAntinodeCreateSingleFrame(nuvec_s *position, f32 radius);
extern i32 AREACOUNT;

// FUNCTION: LEGOBATMAN 0x0049c700
void Hub_UpdateMiniKits(WORLDINFO_s *wi) {
  i32 count[72];
  if (g_unk009c96b4 != 0) {
    g_unk009c96b4->f28 = 0.0f;
  }
  f32 speed = 0.0f;
  u16 angle = 0;
  const i32 viewer = GetMenuID() == 0xe;
  if (viewer && g_unk009c96fc <= 0.0f) {
    if (g_unk00acb6b4[0] > 0.0f) {
      if (g_unk00acb6b4[1] > 0.0f) {
        speed = (g_unk00acb6b4[0] + g_unk00acb6b4[1]) * 0.5;
        angle = (i32)((f64)RotDiff(g_unk00acb6a0[0], g_unk00acb6a0[1]) * 0.5 +
                      g_unk00acb6a0[0] + *(i32 *)((u8 *)g_unk0095f624 + 0x1fc));
      } else {
        speed = g_unk00acb6b4[0];
        angle = g_unk00acb6a0[0] + *(i32 *)((u8 *)g_unk0095f624 + 0x1fc);
      }
    } else if (g_unk00acb6b4[1] > 0.0f) {
      speed = g_unk00acb6b4[1];
      angle = g_unk00acb6a0[1] + *(i32 *)((u8 *)g_unk0095f624 + 0x1fc);
    }
  }
  HubMkWorld *world = (HubMkWorld *)wi;
  if (world->minikits == 0 || world->area_entries == 0) {
    return;
  }
  if (viewer) {
    if (g_unk009c96f0 < 1.0f) {
      g_unk009c96f0 += FRAMETIME * 2.0f;
      if (g_unk009c96f0 > 1.0f) {
        g_unk009c96f0 = 1.0f;
      }
    }
  } else {
    g_unk009c96f0 = 0.0f;
  }
  if (g_unk009c96fc > 0.0f) {
    g_unk009c96fc -= FRAMETIME;
    if (g_unk009c96fc <= 0.0f) {
      g_unk009c96f8 = 0.0f;
    }
  }
  PlaySfx("ui_hover_lp", &g_unk0093ea38);
  HubMiniKit *kit = (HubMiniKit *)world->area_entries;
  for (i32 i = 0; i < AREACOUNT; i++, kit++) {
    MINIKIT *pieces = world->minikits[i];
    if (pieces == 0) {
      continue;
    }
    count[i] = Hub_GetAreaValue(i);
    if (count[i] > pieces->piece_count) {
      count[i] = pieces->piece_count;
    }
    HUBAREAINFO *info = HubAreaInfo_FindFromAreaIndex(i);
    const i32 visible = count[i];
    if (visible == 0xf && info != 0 && *(i32 *)((char *)info + 0x38) != 0) {
      g_unk00aca594[i * 12 + 2] = 1;
      if (g_unk009c96b4 != 0) {
        g_unk009c96b4->f28 = 1.0f;
      }
    }
    i32 selected;
    f32 target;
    if (g_unk009c9130 != 0) {
      selected = g_unk009c96ec;
      kit->scale = 1.0f;
    } else {
      double temp61;
      selected = g_unk009c910c;
      target = kit->scale_target;
      if (kit->scale == target) {
        if (i == selected && visible == pieces->piece_count && viewer &&
            g_unk009c96fc <= 0.0f) {
          kit->scale_target = 1.0f;
        } else {
          kit->scale_target = 0.0f;
        }
        target = kit->scale_target;
      }
      temp61 = FRAMETIME / 1.5;
      kit->scale = SeekLinearF(kit->scale, target, (f32)(temp61));
    }
    NUVEC target_velocity;
    target_velocity.x = (0.0f - kit->offset_x) * 5.0;
    target_velocity.z = (0.0f - kit->offset_z) * 5.0;
    kit->velocity_x = SeekValF(kit->velocity_x, target_velocity.x, 10.0f);
    kit->velocity_z = SeekValF(kit->velocity_z, target_velocity.z, 10.0f);
    const u16 old_rotation = kit->rotation;
    kit->offset_x += kit->velocity_x * FRAMETIME;
    kit->offset_z += kit->velocity_z * FRAMETIME;
    if (i == selected) {
      if (speed > 0.0f) {
        kit->target_rotation = TurnRot(kit->target_rotation, angle + 0x8000,
                                       (u16)(i32)(kit->scale * 32768.0), 0);
      }
      kit->target_count = count[i];
      if (viewer && visible >= pieces->piece_count) {
        if ((HubMissionActive0 != 0 &&
             (g_unk00a9638c[0].held & (g_unk0095f728 | g_unk0095f72c)) != 0) ||
            (HubMissionActive1 != 0 &&
             (g_unk00a9638c[1].held & (g_unk0095f728 | g_unk0095f72c)) != 0)) {
          kit->target_count = 1;
        }
      }
    } else if (visible == 0) {
      kit->target_count = 0;
      kit->displayed_count = 0;
    } else {
      kit->target_count = count[i];
    }
    kit->rotation = SeekRot(kit->rotation, kit->target_rotation, 3.0f);
    i32 rate = (i32)(RotDiff(old_rotation, kit->rotation) / FRAMETIME);
    if (rate < -0x10000) {
      rate = -0x10000;
    } else if (rate > 0x10000) {
      rate = 0x10000;
    }
    rate /= 8;
    if (rate < -4551) {
      rate = -4551;
    } else if (rate > 4551) {
      rate = 4551;
    }
    kit->rotation_velocity = SeekRot(kit->rotation_velocity, rate, 8.0f);
    i32 tilt = 0;
    if (i == selected && speed > 0.0f) {
      f32 angular_speed = abs(RotDiff(old_rotation, kit->rotation)) / FRAMETIME;
      if (angular_speed < 32768.0f) {
        tilt = (i32)((1.0 - angular_speed * (1.0 / 32768.0)) * 4551.0);
      }
    }
    kit->tilt = SeekRot(kit->tilt, -tilt, 3.0f);
    for (i32 j = 0; j < pieces->piece_count; j++) {
      pieces->pieces[j].enabled = 0;
      if (NuSpecialExistsFn(&pieces->pieces[j].special)) {
        NuSpecialSetVisibility(&pieces->pieces[j].special, 0);
        if (j < visible) {
          pieces->pieces[j].enabled = 1;
        }
      }
    }
    kit->phase_x = (i32)(kit->rate_x * FRAMETIME + kit->phase_x);
    if (kit->phase_x > 0x10000) {
      kit->phase_x -= 0x10000;
    }
    kit->phase_y = (i32)(kit->rate_y * FRAMETIME + kit->phase_y);
    if (kit->phase_y > 0x10000) {
      kit->phase_y -= 0x10000;
    }
    kit->phase_z = (i32)(kit->rate_z * FRAMETIME + kit->phase_z);
    if (kit->phase_z > 0x10000) {
      kit->phase_z -= 0x10000;
    }
    kit->phase_rotation =
        (i32)(kit->rate_rotation * FRAMETIME + kit->phase_rotation);
    if (kit->phase_rotation > 0x10000) {
      kit->phase_rotation -= 0x10000;
    }
    Unk_004961e0(i, world);
    target = ((*(u8 *)(g_unk009c59cc + i * 12 + 0x77de) != 0 && !viewer &&
               kit->displayed_count == kit->target_count) ||
              ((g_unk00aca594[i * 12 + 7] & 4) != 0 && !viewer))
                 ? 1.0f
                 : 0.0f;
    kit->glow = SeekLinearF(kit->glow, target, FRAMETIME);
  }
  kit = (HubMiniKit *)world->area_entries;
  for (i32 i = 0; i < AREACOUNT; i++, kit++) {
    if (((HubMkWorld *)wi)->minikits[i] == 0) {
      continue;
    }
    if (kit->displayed_count != kit->target_count &&
        (i32)(g_unk00a96020 / (f64)0.15f) !=
            (i32)(g_unk00a96024 / (f64)0.15f)) {
      if (kit->displayed_count < kit->target_count) {
        kit->displayed_count++;
      } else if (kit->displayed_count > kit->target_count) {
        kit->displayed_count--;
      }
      if (i == g_unk009c910c) {
        PlaySfx("LegoForm", (nuvec_s *)kit);
      }
      NewRumbleAllPlayers(0.0f, 0.0f, 1, 0);
      if (i == g_unk009c910c) {
        GameCam_Blend(0, 1.0f, 0.0f, 1);
      }
    }
    if (count[i] > 0 && kit->displayed_count > 0) {
      PushAway(&kit->center, kit->radius, (i32)&kit->min, (i32)&kit->max, 0, 0,
               0, 2.5f, 5);
      AIAntinodeCreateSingleFrame(&kit->center, kit->radius);
    }
  }
}

// STUB: LEGOBATMAN 0x0049d190
char *FUN_0049d190(i32 area, i32 mode) {
  char *list[72];
  i32 count;
  i32 i;
  i32 j;
  if (*(u8 *)(g_unk009c59cc + area * 12 + 0x77de) == 0 &&
      (*(u8 *)((char *)Game_AreaSave + area * 12 + 7) & 4) == 0) {
    return 0;
  }
  count = 0;
  for (i = 0; i < AREACOUNT; i++) {
    char *a = ADataList + i * 0xbc;
    if (*(u8 *)(a + 0x7a) > 0) {
      list[count++] = a;
    }
  }
  if (count > 1)
    for (i = 0; i < count - 1; i++) {
      for (j = 0; j < count - 1; j++) {
        if (*(u8 *)(list[j] + 0x7a) > *(u8 *)(list[j + 1] + 0x7a)) {
          i32 t = *(u8 *)(list[j] + 0x7a);
          *(u8 *)(list[j] + 0x7a) = *(u8 *)(list[j + 1] + 0x7a);
          *(u8 *)(list[j + 1] + 0x7a) = t;
        }
      }
    }
  for (i = 0; i < count; i++) {
    u8 *v = (u8 *)(g_unk009c59cc + area * 12 + 0x77dc);
    if (*v < *(u8 *)(list[i] + 0x7a) &&
        (i == 0 || *v >= *(u8 *)(list[i - 1] + 0x7a))) {
      if (mode == 0) {
        if (i == 0)
          return g_unk009ca3c0;
        if (i == 1)
          return g_unk009ca3cc;
        return i == 2 ? g_unk009ca3d8 : 0;
      } else if (mode == 1) {
        if (i == 0)
          return g_unk009ca414;
        if (i == 1)
          return g_unk009ca3e4;
        return i == 2 ? g_unk009ca3fc : 0;
      } else if (mode == 2) {
        if (i == 0)
          return g_unk009ca420;
        if (i == 1)
          return g_unk009ca3f0;
        return i == 2 ? g_unk009ca408 : 0;
      }
    }
  }
  return 0;
}

struct HubLightState {
  i32 d[0xbb];
};
struct HubTerSurface {
  u32 f0;
  u32 flags; // 0x4
  u32 pad8[5];
};
// GLOBAL: LEGOBATMAN 0x009623c8
extern HubTerSurface TerSurface[32];
// GLOBAL: LEGOBATMAN 0x00964e54
extern i32 g_unk00964e54;
// GLOBAL: LEGOBATMAN 0x00966860
extern f32 g_unk00966860;
extern f32 g_unk00a96028;
// GLOBAL: LEGOBATMAN 0x0093ea44
static f32 HubMiniKitViewerBaseY = 0.143f;
// GLOBAL: LEGOBATMAN 0x0093ea48
f32 HubMiniKitViewerStep = 2.0f;
// GLOBAL: LEGOBATMAN 0x0093ea4c
f32 HubMiniKitViewerReflectY = 0.09f;
// GLOBAL: LEGOBATMAN 0x0093ea70
f32 g_unk0093ea70 = -0.05f;
// GLOBAL: LEGOBATMAN 0x0093ea74
nuvec_s g_unk0093ea74 = {-8.755f, -0.875f, 15.27f};
// GLOBAL: LEGOBATMAN 0x009c90b4
f32 g_unk009c90b4;
// GLOBAL: LEGOBATMAN 0x009c9718
f32 *g_unk009c9718;
void EnableShadowMapRendering(i32 enable);
void ResetShadowMapRendering(void);
void SetLevelLights(void *set, f32 scale);
void FUN_0063e330(void *position, f32 scale, void *set, void *buf);
i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane,
                     numtx_s *out);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuMtxSetRotationX(numtx_s *m, i32 a);
void NuMtxSetRotationY(numtx_s *m, i32 a);
void NuMtxRotateY(numtx_s *m, i32 a);
void NuMtxPreRotateZ(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
void NuMtxMulVU0(numtx_s *result, numtx_s *left, numtx_s *right);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);
extern "C" i32 NuSpecialDrawAt(nuhspecial_s *special, numtx_s *matrix);
extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *min,
                                   nuvec_s *max);
extern "C" void NuRndrStartReflectionRender(i32 value);
extern "C" void NuRndrEndReflectionRender(void);
extern "C" f32 NuFsqrt(f32 f);

// FUNCTION: LEGOBATMAN 0x0049d3e0
void Hub_DrawMiniKits(WORLDINFO_s *wi) {
  HubMkWorld *world = (HubMkWorld *)wi;
  i32 areas[72];
  HubLightState lights;
  i32 drawn;
  HubMiniKit *kit;
  f32 bottom = 1000000000.0f;
  f32 top = -1000000000.0f;
  i32 total = 0;
  g_unk009c9718 = 0;
  if (world->minikits == 0 || world->area_entries == 0) {
    return;
  }
  i32 count = 0;
  i32 selected = -1;
  i32 area;
  for (area = 0; area < AREACOUNT; area++) {
    if (((AREADATA *)ADataList)[area].flags & 0x10) {
      if (area == g_unk009c96ec) {
        selected = count;
      }
      areas[count++] = area;
    } else if (((AREADATA *)ADataList)[area].minikit_id != -1) {
      areas[count++] = area;
    }
  }
  EnableShadowMapRendering(0);
  for (i32 index = 0; index < count; index++, kit++) {
    area = areas[index];
    if (world->minikits[area] == 0 ||
        ((AREADATA *)ADataList)[area].minikit_id == -1) {
      continue;
    }
    HUBAREAINFO *info = HubAreaInfo_FindFromAreaIndex(area);
    kit = &((HubMiniKit *)world->area_entries)[area];
    NUVEC position;
    if (g_unk009c9130 != 0) {
      f32 offset;
      if (area == areas[(selected + count - 2) % count]) {
        offset = -HubMiniKitViewerStep * 2.0f;
      } else if (area == areas[(selected + count - 1) % count]) {
        offset = -HubMiniKitViewerStep;
      } else if (area == areas[selected]) {
        offset = 0.0f;
      } else if (area == areas[(selected + 1) % count]) {
        offset = HubMiniKitViewerStep;
      } else if (area == areas[(selected + 2) % count]) {
        offset = HubMiniKitViewerStep * 2.0f;
      } else {
        continue;
      }
      position.x = g_unk0093ea38.x + offset;
      if (g_unk009c96fc > 0.0f) {
        const f32 ease =
            1.0 -
            (NuSinApprox(0x4000 - (i32)(g_unk009c96fc * -32768.0)) + 1.0) * 0.5;
        position.x += ease * HubMiniKitViewerStep * g_unk009c96f8;
        position.y = g_unk0093ea38.y;
      } else {
        position.y = g_unk0093ea38.y;
      }
      position.z = g_unk0093ea38.z;
    } else {
      position = kit->position;
    }
    MINIKIT *pieces = world->minikits[area];
    const f32 scale = kit->scale;
    const f32 lift =
        (1.0 - (NuSinApprox(0x4000 - (i32)(scale * -32768.0)) + 1.0) * 0.5) *
        g_unk0096685c;
    const u16 phase_x = (i32)(NuSinApprox(kit->phase_x) * 910.0);
    const u16 phase_y = (i32)(NuSinApprox(kit->phase_y) * 910.0);
    const u16 phase_z = (i32)(NuSinApprox(kit->phase_z) * 910.0);
    const u16 rotation = (i32)(RotDiff(0, phase_y) * scale) + kit->rotation;
    const f32 bob = NuSinApprox(kit->phase_rotation) * g_unk00966860 * scale;
    const f32 tilt_scale =
        (info ? *(f32 *)((char *)info + 0x18) : 1.0f) * scale;
    numtx_s matrix;
    numtx_s matrix_b;
    numtx_s matrix_c;
    NuMtxSetRotationXInline((f32 *)&matrix,
                            (i32)(RotDiff(0, kit->tilt) * tilt_scale));
    NuMtxRotateXInline((f32 *)&matrix, (i32)(RotDiff(0, phase_x) * scale));
    NuMtxRotateZInline((f32 *)&matrix, (i32)(RotDiff(0, phase_z) * scale));
    matrix_b = matrix;
    matrix_c = matrix;
    NuMtxRotateZInline(
        (f32 *)&matrix_c,
        ((index * 20) << 16) / 360 -
            (u16)(i32)((f64)NuFmod(g_unk00a96020, 15.0f) / 15.0 * 65536.0));
    NuMtxRotateZInline(
        (f32 *)&matrix_b,
        (u16)(i32)((f64)NuFmod(g_unk00a96020, 15.0f) / 15.0 * 65536.0) -
            ((index * 20) << 16) / 360);
    NuMtxRotateYInline((f32 *)&matrix_c,
                       RotDiff(0, *(i32 *)((u8 *)g_unk0095f624 + 0x1fc)));
    NuMtxRotateYInline((f32 *)&matrix_b,
                       RotDiff(0, *(i32 *)((u8 *)g_unk0095f624 + 0x1fc)));
    NuMtxRotateYInline((f32 *)&matrix, rotation);
    *(NUVEC *)&matrix.m30 = position;
    matrix.m30 += kit->offset_x;
    matrix_c.m30 = matrix_b.m30 = matrix.m30;
    matrix.m31 += lift + bob + (info ? *(f32 *)((char *)info + 0x14) : 0.0f);
    matrix_c.m31 = matrix_b.m31 = matrix.m31;
    matrix.m32 += kit->offset_z;
    matrix_c.m32 = matrix_b.m32 = matrix.m32;
    NuMtxPreRotateZ(&matrix, (i32)(RotDiff(0, kit->rotation_velocity) * scale));
    NuMtxPreRotateZ(&matrix_c,
                    (i32)(RotDiff(0, kit->rotation_velocity) * scale));
    NuMtxPreRotateZ(&matrix_b,
                    (i32)(RotDiff(0, kit->rotation_velocity) * scale));
    FUN_0063e330(&matrix.m30, 1.0f, wi->rtl_set, &lights);
    f32 kit_bottom = 1000000000.0f;
    f32 kit_top = -1000000000.0f;
    i32 pieces_drawn = 0;
    NUVEC min;
    NUVEC max;
    for (i32 piece = 0; piece < pieces->piece_count; piece++) {
      if ((pieces->pieces[piece].enabled ||
           (g_unk00aca594[area * 12 + 7] & 4)) &&
          NuSpecialExistsFn(&pieces->pieces[piece].special) &&
          piece < kit->displayed_count) {
        numtx_s piece_matrix = pieces->pieces[piece].matrix;
        NuMtxMulVU0(&piece_matrix, &piece_matrix, &matrix);
        if (pieces->pieces[piece].enabled) {
          drawn =
              NuSpecialDrawAt(&pieces->pieces[piece].special, &piece_matrix);
        } else if (NuFmod(g_unk00a96028, 0.5f) < 0.25f) {
          NuSpecialDrawAt(&pieces->pieces[piece].special, &piece_matrix);
        }
        NuSpecialGetBounds(&pieces->pieces[piece].special, &min, &max);
        min.y += pieces->pieces[piece].matrix.m31 + (lift + position.y);
        max.y += pieces->pieces[piece].matrix.m31 + (lift + position.y);
        if (g_unk009c910c == area) {
          if (bottom > min.y) {
            bottom = min.y;
          }
          if (top < max.y) {
            top = max.y;
          }
          total++;
        }
        if (kit_bottom > min.y) {
          kit_bottom = min.y;
        }
        if (kit_top < max.y) {
          kit_top = max.y;
        }
        pieces_drawn++;
        const f32 plane = g_unk009c9130 != 0 ? HubMiniKitViewerReflectY
                          : kit->shadow_surface != -1 &&
                                  (TerSurface[kit->shadow_surface].flags & 2)
                              ? kit->position.y
                              : 2000000.0f;
        numtx_s reflected;
        if (plane != 2000000.0 &&
            MatrixReflection(&piece_matrix, 2, plane, 2000000.0f, &reflected)) {
          NuRndrStartReflectionRender(drawn);
          NuSpecialDrawAt(&pieces->pieces[piece].special, &reflected);
          NuRndrEndReflectionRender();
        }
      }
    }
    matrix_c.m31 = matrix_b.m31 = (kit_top + kit_bottom) * 0.5;
    if (g_unk00964e54 != 0 && NuSpecialExistsFn(&pieces->shadow)) {
      numtx_s base_matrix;
      NuMtxSetRotationY(&base_matrix, rotation);
      base_matrix.m30 = position.x;
      if (g_unk009c9130 != 0) {
        base_matrix.m31 = HubMiniKitViewerBaseY;
        base_matrix.m32 = g_unk0093ea38.z;
      } else {
        base_matrix.m31 = kit->position.y + 0.004999999888241291;
        base_matrix.m32 = position.z;
      }
      NuSpecialDrawAtAlpha(&pieces->shadow, &base_matrix,
                           1.0 - kit->scale * 0.5);
    }
    if (kit->glow > 0.0f && pieces_drawn > 0) {
      nuhspecial_s *glow = (nuhspecial_s *)FUN_0049d190(area, 0);
      nuhspecial_s *glow_c = (nuhspecial_s *)FUN_0049d190(area, 1);
      nuhspecial_s *glow_b = (nuhspecial_s *)FUN_0049d190(area, 2);
      if (NuSpecialExistsFn(glow) && NuSpecialExistsFn(glow_c) &&
          NuSpecialExistsFn(glow_b)) {
        NUVEC centre;
        NUVEC delta;
        numtx_s glow_matrix;
        centre.x = position.x;
        centre.y = (kit_top + kit_bottom) * 0.5;
        centre.z = position.z;
        NuVecSub(&delta, &g_unk0093ea74, &centre);
        NuMtxSetRotationX(
            &glow_matrix,
            -NuAtan2D(delta.y, NuFsqrt(delta.x * delta.x + delta.z * delta.z)));
        NuMtxRotateY(&glow_matrix, NuAtan2D(delta.x, delta.z));
        NuMtxTranslate(&glow_matrix, &centre);
        NuSpecialDrawAtAlpha(glow, &glow_matrix, kit->glow);
        NuSpecialDrawAtAlpha(glow_c, &matrix_c, kit->glow);
        NuSpecialDrawAtAlpha(glow_b, &matrix_b, kit->glow);
      }
    }
  }
  ResetShadowMapRendering();
  SetLevelLights(wi->rtl_set, 1.0f);
  if (total > 0) {
    const f32 middle = (top + bottom) * 0.5;
    g_unk009c9718 = &g_unk009c90b4;
    g_unk009c90b4 = middle + g_unk0093ea70;
  }
}

// FUNCTION: LEGOBATMAN 0x0049e300
void Hub_UpdateKit(void) {
  i32 left = 0;
  i32 right = 0;
  i32 cancel = 0;
  if (g_unk009c9704 != 0) {
    g_unk009c9700 = 0;
    g_unk009c9704 = 0;
    g_unk009c9708 = 0;
    cancel = 1;
  }
  if (g_unk009c96fc <= 0.0f) {
    for (i32 i = 0; i < 2; i++) {
      if (g_unk00aca818[i] == 0) {
        continue;
      }
      if ((g_unk00a9638c[i].held & g_unk0095f738) != 0 &&
          (g_unk00a9638c[i].held & g_unk0095f73c) == 0) {
        left++;
      } else if ((g_unk00a9638c[i].held & g_unk0095f73c) != 0 &&
                 (g_unk00a9638c[i].held & g_unk0095f738) == 0) {
        right++;
      }
      HubPadView *pad = &g_unk00a9638c[i];
      if ((pad->pressed & g_unk0095f77c) != 0) {
        if ((g_unk00aca594[g_unk009c910c * 12 + 7] & 4) != 0 &&
            g_unk009c9708 != 0) {
          if (TriggerAutoSave() != 0) {
            g_unk009c9708 = 0;
            cancel = 1;
          } else if (g_unk009c9704 == 0) {
            NewMenuBatte(0x3e8, -1, -1);
            g_unk009c9704 = 1;
          }
        } else {
          cancel = 1;
        }
      }
      if (g_unk00acb6dc != 0 && (pad->pressed & g_unk0095f778) != 0) {
        if (FUN_00499d70() != 0) {
          MakeMenuPacket();
          Hint_CancelCurrent();
          NewMenuBatte(0xf, 1, -1);
          g_unk009c9700 = 1;
        } else if ((g_unk00aca594[g_unk009c910c * 12 + 7] & 4) == 0) {
          g_unk009cca78 = 1.5f;
          PlaySfx("Shop_NotEnufMuny", 0);
        }
      }
    }
  }
  i32 idx = g_unk009c96ec;
  i32 prev = idx;
  if (left != 0 && right == 0) {
    g_unk009c96f8 = -1.0f;
    i32 n = 0;
    do {
      idx--;
      if (idx < 0) {
        idx = g_unk00aca560;
      }
      if (++n >= g_unk00aca560) {
        break;
      }
    } while ((*(u8 *)(g_unk00aca554 + idx * 0xbc + 0x7c) & 0x10) == 0);
  } else if (right != 0 && left == 0) {
    g_unk009c96f8 = 1.0f;
    i32 n = 0;
    do {
      idx++;
      if (idx >= g_unk00aca560) {
        idx = 0;
      }
      if (++n >= g_unk00aca560) {
        break;
      }
    } while ((*(u8 *)(g_unk00aca554 + idx * 0xbc + 0x7c) & 0x10) == 0);
  } else {
    goto after;
  }
  g_unk009c96ec = idx;
  if (idx != prev) {
    g_unk009c96f0 = 0.0f;
    g_unk009c96fc = 1.0f;
    PlaySfx("JForcePush", &g_unk0093ea38);
  }
after:
  if (cancel != 0) {
    GameAudio_PlaySfx(0x44, NULL, 0, 0);
    MenuReset();
    g_unk009c90b0 = 0.0f;
    g_unk009c910c = -1;
    g_unk009c912c = 0.0f;
    g_unk00aca82e = 1;
    g_unk00aca848 = 0.6f;
  }
}

struct HubPad { // size 0x60
  u32 pressed;
  u32 unk4;
  u32 left;
  u32 rest[21];
};
// GLOBAL: LEGOBATMAN 0x00a96390
extern HubPad HubPads[2];
// GLOBAL: LEGOBATMAN 0x00aca818
extern u8 g_unk00aca818[2];
// GLOBAL: LEGOBATMAN 0x00a97c54
extern f32 MainRenderTime;
// GLOBAL: LEGOBATMAN 0x00a97d70
extern f32 g_unk00a97d70;
// GLOBAL: LEGOBATMAN 0x00ad29f4
extern f32 HubBlipL[2];
// GLOBAL: LEGOBATMAN 0x00ad29fc
extern f32 HubBlipR[2];
// GLOBAL: LEGOBATMAN 0x00ad2a04
extern f32 HubBlipU[2];
// GLOBAL: LEGOBATMAN 0x00ad2a0c
extern f32 HubBlipD[2];
// GLOBAL: LEGOBATMAN 0x0095f740
extern u32 g_unk0095f740;
// GLOBAL: LEGOBATMAN 0x0095f744
extern u32 g_unk0095f744;
// GLOBAL: LEGOBATMAN 0x0095f748
extern u32 g_unk0095f748;
// GLOBAL: LEGOBATMAN 0x0095f74c
extern u32 g_unk0095f74c;
// GLOBAL: LEGOBATMAN 0x0095f778
extern u32 g_unk0095f778;
// GLOBAL: LEGOBATMAN 0x0095f77c
extern u32 g_unk0095f77c;
// GLOBAL: LEGOBATMAN 0x009c96c4
extern i32 g_unk009c96c4;
// GLOBAL: LEGOBATMAN 0x009c96ac
extern i32 g_unk009c96ac;
// GLOBAL: LEGOBATMAN 0x009c90a8
extern f32 g_unk009c90a8;
// GLOBAL: LEGOBATMAN 0x009c96d0
extern f32 g_unk009c96d0;
// GLOBAL: LEGOBATMAN 0x00960304
extern i32 g_unk00960304;
// GLOBAL: LEGOBATMAN 0x0095f834
extern i32 g_unk0095f834;
// GLOBAL: LEGOBATMAN 0x00aca89c
extern char *g_unk00aca89c;
// GLOBAL: LEGOBATMAN 0x009ca990
extern i32 g_unk009ca990;
// GLOBAL: LEGOBATMAN 0x009c5974
extern i32 g_unk009c5974;
// GLOBAL: LEGOBATMAN 0x00aca814
extern i16 HubFreePlayModel[2];
void InitSuperStory(i32 episode);
void Arcade_AwardPoint(i32 player_index, i32 reset_streak, i32 amount);
void FUN_004a6580(i32 a, i32 b, i32 area, i32 c, i32 d);
extern "C" void NewMenuBatte(i32 a, i32 b, i32 c);

// GLOBAL: LEGOBATMAN 0x00aca844
extern f32 g_unk00aca844;
// GLOBAL: LEGOBATMAN 0x00aca82d
extern u8 g_unk00aca82d;
// GLOBAL: LEGOBATMAN 0x00acb6ac
extern f32 g_unk00acb6ac;
// GLOBAL: LEGOBATMAN 0x00acb6a4
extern f32 g_unk00acb6a4;
// GLOBAL: LEGOBATMAN 0x00963898
extern i32 last_hub_area;
// FUNCTION: LEGOBATMAN 0x00492720
static void FUN_00492720(nuvec_s *m, i32 a) {
  f32 *p = (f32 *)m;
  f32 c = NuCosApprox(a);
  f32 s = NuSinApprox(a);
  p[0] = c;
  p[1] = 0.0f;
  p[2] = -s;
  NuVec4Set(p + 4, 0.0f, 1.0f, 0.0f, p[7]);
  NuVec4Set(p + 8, s, 0.0f, c, p[11]);
}

// GLOBAL: LEGOBATMAN 0x00936940
extern i32 g_unk00936940;
// GLOBAL: LEGOBATMAN 0x0093f5e0
extern NUVEC4 g_unk0093f5e0;
// GLOBAL: LEGOBATMAN 0x0093f600
extern NUVEC4 g_unk0093f600;
// GLOBAL: LEGOBATMAN 0x0093f630
extern NUVEC4 g_unk0093f630;
extern "C" i32 NuSpecialExistsFn(nuhspecial_s *sp);
extern "C" numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
void FUN_00401370(i32 a);

struct Unk49e860Slot {
  GameObject_s *obj;
  nuhspecial_s sp;
};

struct Unk49e860Vec4 {
  f32 x, y, z, w;
  Unk49e860Vec4(f32 a, f32 b, f32 c, f32 d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
};

struct HubUpdateView9114;
struct nugspline_s;
extern HubUpdateView9114 *g_unk009c9114;
extern HubSpecialView *g_unk009c9fc0;
extern GIZAIMESSAGESYS_s *gizaimessagesys;
extern f32 g_unk0093ea10;
extern f32 g_unk0093f5a0[];
extern i32 obstacle_gizmotype_id;
extern f32 g_unk00acb6a4;
extern f32 g_unk00acb6ac;
extern i32 g_unk00acb6a8;
extern i32 g_unk00acb6b0;
extern f32 g_unk009c90b0;
extern f32 g_unk00aca840;
extern f32 g_unk00aca844;
extern i32 g_unk009c5a00;
// GLOBAL: LEGOBATMAN 0x009c970c
extern void (*g_unk009c970c)(WORLDINFO_s *world);
// GLOBAL: LEGOBATMAN 0x009638a4
extern i32 g_unk009638a4;
extern i32 last_hub_area;
extern i32 g_unk00ad1178;
extern i32 g_unk00aca8a0;
void HubAreaInfo_Init(WORLDINFO_s *world);
void HubEpisodeInfo_Init(WORLDINFO_s *world);
void CutScenePlayer_Reset(void);
nugspline_s *NuSplineFind(nugscn_s *scene, char *name);
char *FUN_005cab70(struct Unk005cab70Obj *obj, const char *name);
void FUN_004e70a0(char *world);
void FUN_006118e0(struct World006118e0 *world);

// FUNCTION: LEGOBATMAN 0x0049e630
void Hub_Init(WORLDINFO_s *wi) {
  *(u8 *)(g_unk009c59cc + 0x7be1) = 1;
  g_unk009c96b4 = (Unk009c96b4 *)CheckGizAIMessage(
      gizaimessagesys, "msgIsHubSuperkitComplete", 0);
  if (g_unk009c96b4 != 0) {
    g_unk009c96b4->f28 = 0.0f;
  }
  g_unk009c9114 = (HubUpdateView9114 *)CheckGizAIMessage(
      gizaimessagesys, "msgActiveSelectAreaEpisode", 0);
  if (g_unk009c9114 != 0) {
    ((Unk009c96b4 *)g_unk009c9114)->f28 = -1.0f;
  }
  g_unk0093ea10 = 1.0f;
  HubAreaPanelX = g_unk0093f5a0;
  HubAreaInfo_Init(wi);
  HubEpisodeInfo_Init(wi);
  g_unk009c9130 = (i32)GizmoFindByName(wi->gizmoSys2b0c, obstacle_gizmotype_id,
                                       "conveyor_test");
  g_unk009c96f4 = (i32)NuSplineFind(wi->scn140, "mini_cam_e1_1");
  if (g_unk009c9130 == 0) {
    g_unk009c96f4 = 0;
  }
  g_unk00acb6ac = 0.0f;
  g_unk00acb6a8 = -1;
  g_unk00acb6a4 = 0.0f;
  g_unk00acb6b0 = -1;
  HubStatsTime = 0.0f;
  HubEpisode = -1;
  g_unk009c90b0 = 0.0f;
  g_unk009c910c = -1;
  if (wi->current_level != 0 &&
      (*(u32 *)((u8 *)wi->current_level + 0x64) & 0x8000000) != 0) {
    FUN_004e70a0((char *)wi);
  }
  Unk_00495f40((HubMkWorld *)wi);
  g_unk00aca840 = g_unk00aca844 = 3.0f;
  g_unk009c96e0 = g_unk009c96dc = 0.0f;
  FUN_006118e0((struct World006118e0 *)wi);
  if (g_unk009c5a00 != 0 && g_unk009c970c != 0) {
    g_unk009c970c(wi);
  }
  g_unk009638a4 = -1;
  CutScenePlayer_Reset();
  g_unk009c9fc0 =
      (HubSpecialView *)FUN_005cab70((struct Unk005cab70Obj *)wi, "fountain");
  g_unk009ca180 = (void **)GizmoFindByName(wi->gizmoSys2b0c, -1, "fountain");
  if (g_unk009c9fc0 == 0 || g_unk009ca180 == 0) {
    g_unk009c9fc0 = 0;
    g_unk009ca180 = 0;
  }
  last_hub_area = -1;
  g_unk00ad1178 = 0;
  g_unk00aca8a0 = 0;
}

// FUNCTION: LEGOBATMAN 0x0049e860
void FUN_0049e860(i32 mode) {
  if (g_unk00936940 != -1) {
    FUN_00401370(mode);
    g_unk00936940 = -1;
  }
  for (i32 i = 0; i < 3; i++) {
    Unk49e860Slot *slots = (Unk49e860Slot *)&g_unk009c9134;
    if (slots[i].obj == NULL)
      continue;
    nuhspecial_s *sp = &slots[i].sp;
    if (!NuSpecialExistsFn(sp))
      continue;
    numtx_s *dm = NuSpecialGetDrawMtx(sp);
    f32 m[16];
    memcpy(m, dm, 64);
    NUVEC4 *tail = (NUVEC4 *)&m[12];
    *tail = g_unk0093f630;
    NUVEC4 src = i == 2 ? g_unk0093f600 : g_unk0093f5e0;
    NUVEC4 out;
    NuVecMtxTransform((nuvec_s *)&out, (nuvec_s *)&src, (numtx_s *)m);
    NuVec4Copy(&src.x, &out.x);
    NuVecNorm((nuvec_s *)&src, (nuvec_s *)&src);
    src.w = 1.0f;
    i32 a = (i16)(0x4000 - NuASin(src.x));
    i32 yaw = (src.z < 0.0f ? 1 : -1) * a + (i >= 2 ? 0 : 0x8000);
    slots[i].obj->u246 = yaw;
    slots[i].obj->facing_angle = yaw;
    slots[i].obj->yaw58 = yaw;
    static Unk49e860Vec4 offs[3] = {Unk49e860Vec4(0.0f, -0.15f, -0.45f, 1.0f),
                                    Unk49e860Vec4(0.0f, -0.25f, 0.15f, 1.0f),
                                    Unk49e860Vec4(0.1f, -0.1f, -0.65f, 1.0f)};
    NuMtxCopyInline(m, (f32 *)&vumtx_identity);
    FUN_00492720((nuvec_s *)m, yaw);
    NUVEC4 off = *(NUVEC4 *)&offs[i];
    NUVEC4 res;
    NuVecMtxTransform((nuvec_s *)&res, (nuvec_s *)&off, (numtx_s *)m);
    NuVec4Copy(&off.x, &res.x);
    NUVEC4 pos;
    pos.x = dm->m30;
    pos.y = dm->m31;
    pos.z = dm->m32;
    pos.x += off.x;
    pos.y += off.y;
    pos.z += off.z;
    slots[i].obj->position = *(nuvec_s *)&pos;
  }
}

i32 CustomiserEntryLoaded(CustomiserOwnerView *o);
void FUN_004efba0(char *w);
void NuQFntPushPrintMode(u32 mode);
void NuQFntPopPrintMode(void);
i32 NuQFntSetCoordinateSystem(i32 mode);
struct QFntUtf8Unk;
f32 NuQFntStringWidthUTF8Unk(QFntUtf8Unk *font, char *str);
void NuQFntSet(struct vufnt_s *font);
void NuQFntSetScale(struct vufnt_s *font, f32 x_scale, f32 y_scale);
void NuQFntSetMtx(struct vufnt_s *font, numtx_s *mtx);
void NuQFntSetColour(struct vufnt_s *font, u32 colour);
void NuQFntMove(struct vufnt_s *font, f32 x, f32 y, f32 z);
void NuQFntPrintU(struct vufnt_s *font, char *text);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);

// GLOBAL: LEGOBATMAN 0x0093f5c8
extern i32 g_unk0093f5c8;
// GLOBAL: LEGOBATMAN 0x0093f5cc
extern f32 g_unk0093f5cc;
// GLOBAL: LEGOBATMAN 0x0093f5d0
extern u32 g_unk0093f5d0;
// GLOBAL: LEGOBATMAN 0x0093f5d4
extern u32 g_unk0093f5d4;
// GLOBAL: LEGOBATMAN 0x009c9760
extern u8 g_unk009c9760;
// GLOBAL: LEGOBATMAN 0x0093ea00
extern nuvec_s g_unk0093ea00;

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOBATMAN 0x004a0ab0
void Hub_Draw3D(WORLDINFO_s *world) {
  if (CustomiserEntryLoaded((CustomiserOwnerView *)world)) {
    Customiser::Draw3D();
  }
  FUN_004efba0((char *)world);
  Hub_DrawMiniKits(world);
  if (QFont3DZ != NULL) {
    const i32 spin = (i32)((f64)NuFmod(g_unk00a96020, 5.0f) / 5.0 * 65536.0);
    const u16 angle = (u16)(i32)((f64)NuSinApprox(spin) * 2730.0 +
                                 (f32)((g_unk0093f5c8 << 16) / 360));
    const i32 pulse =
        (i32)((f64)NuFmod(g_unk00a96020, 3.21f) / (f64)3.21f * 65536.0);
    const f32 bob = NuSinApprox(pulse) * g_unk0093f5cc;
    const i32 alpha = (i32)((f64)g_unk009c96dc * 15.0 + 56.0);
    char text[128];
    f32 matrix[16];
    u32 colour;
    sprintf(text, "%.1f%%",
            (f64)(*(u16 *)(g_unk009c59cc + 0x7bd4) * 100) /
                (f64)COMPLETIONPOINTS);
    NuMtxSetRotationYInline(matrix, angle);
    NuMtxTranslate((numtx_s *)matrix, &g_unk0093ea00);
    matrix[13] += bob;
    NuQFntPushPrintMode(4);
    NuQFntSet(QFont3DZ);
    NuQFntSetMtx(QFont3DZ, (numtx_s *)matrix);
    NuQFntSetCoordinateSystem(4);
    colour = ((((u32)alpha << 8) | (u8)g_unk0093f5d4) << 8 | (u8)g_unk0093f5d0)
                 << 8 |
             g_unk009c9760;
    NuQFntSetColour(QFont3DZ, colour);
    NuQFntSetScale(QFont3DZ, 0.00375f, 0.005f);
    NuQFntMove(
        QFont3DZ,
        (f32)(-NuQFntStringWidthUTF8Unk((QFntUtf8Unk *)QFont3DZ, text) * 0.5),
        0.0f, 0.0f);
    NuQFntPrintU(QFont3DZ, text);
    NuQFntPopPrintMode();
    Text_MakeTime(*(f32 *)(g_unk009c59cc + 0x7be4), 1, 1, 1, text);
    NuMtxSetRotationYInline(matrix, angle);
    NuMtxTranslate((numtx_s *)matrix, &g_unk0093ea00);
    matrix[13] += bob;
    matrix[13] = (f32)(matrix[13] + (f64)0.16f);
    NuQFntPushPrintMode(4);
    NuQFntSet(QFont3DZ);
    NuQFntSetMtx(QFont3DZ, (numtx_s *)matrix);
    NuQFntSetCoordinateSystem(4);
    colour = ((((u32)alpha << 8) | (u8)g_unk0093f5d4) << 8 | (u8)g_unk0093f5d0)
                 << 8 |
             g_unk009c9760;
    NuQFntSetColour(QFont3DZ, colour);
    NuQFntSetScale(QFont3DZ, 0.0028124998f, 0.00375f);
    NuQFntMove(
        QFont3DZ,
        (f32)(-NuQFntStringWidthUTF8Unk((QFntUtf8Unk *)QFont3DZ, text) * 0.5),
        0.0f, 0.0f);
    NuQFntPrintU(QFont3DZ, text);
    NuQFntPopPrintMode();
    if (NuSpecialExistsFn(&g_unk009ca3b4)) {
      const nuvec_s position = *NuSpecialGetDrawPos(&g_unk009ca3b4);
      NuMtxSetRotationYInline(matrix, angle);
      NuMtxTranslate((numtx_s *)matrix, (nuvec_s *)&position);
      NuSpecialDrawAtAlpha(&g_unk009ca3b4, (numtx_s *)matrix,
                           (f32)(g_unk009c96dc * (f64)0.2f + (f64)0.8f));
    }
  }
}

extern i32 g_unk009cae58;
// GLOBAL: LEGOBATMAN 0x009cae5c
extern f32 g_unk009cae5c;
// GLOBAL: LEGOBATMAN 0x0093ea10
extern f32 g_unk0093ea10;
extern i16 g_unk009cd710;
// GLOBAL: LEGOBATMAN 0x009cd79c
extern i16 g_unk009cd79c;
extern i32 AREACOUNT;
extern i32 EPISODECOUNT;
extern i32 GOLDBRICKPOINTS;
struct MISSIONSYS;
extern MISSIONSYS *MissionSys;
extern i32 g_unk00ab092c;
extern void *g_9c9fc0;
extern i32 HubArea;
extern f32 HubAreaTime;
extern i32 HubLastArea;
extern f32 HubEpisodeTime;
// GLOBAL: LEGOBATMAN 0x009c9118
extern i32 HubEpisode;
// GLOBAL: LEGOBATMAN 0x009c917c
extern f32 HubStatsTime;
struct UnkMissionSysView;
struct UnkMissionSave;
i32 Missions_NumCompleted(UnkMissionSysView *system, UnkMissionSave *save,
                          i32 complete);
void Unk004ecb50();

struct HubPanelArea {
  u8 pad0[0x7c];
  i32 flags; // 0x7c
  u8 pad80[0x8c - 0x80];
  u16 challenge_trial_time; // 0x8c
  i8 episode_index;         // 0x8e
  u8 pad8f[0xbc - 0x8f];
};
struct HubPanelSave {
  u8 pad0[3];
  u8 area_complete; // 0x03
  u8 pad4[4];
  f32 challenge_trial_time; // 0x08
};

static __forceinline void Unk_HubDrawViewerPanel(i32 index, f32 phase) {
  if (*(i32 *)(ADataList + index * 0xbc + 0x7c) & 0x100) {
    Hub_DrawSuperBonusStats(index, phase);
  } else {
    Hub_DrawMiniKitPanel(index, phase);
  }
}

// from saga-pc legogame/hub.cpp Hub_DrawPanel
// FUNCTION: LEGOBATMAN 0x004a0fb0
void Hub_DrawPanel(WORLDINFO_s *world) {
  char text[256];
  if (g_unk009cae58 != 0) {
    f32 fade = 0.0f;
    if (g_unk009cae5c < 2.0f) {
      fade = 0.0f;
    } else if (g_unk009cae5c < 2.5f) {
      fade = (f32)((g_unk009cae5c - 2.0) * 2.0);
    } else if (g_unk009cae5c < 7.5) {
      fade = 1.0f;
    } else if (g_unk009cae5c < 8.0f) {
      fade = (f32)(1.0f - (g_unk009cae5c - 7.5) * 2.0f);
    }
    if (fade > 0.0f) {
      SmartTextEx(TTab[g_unk009cd710], 0.0f,
                  (f32)((HubEpisodeTitleY + HubEpisodeSubtitleY) * 0.5), 1.0f,
                  0.8f, 0.8f, 0.8f, 0, HubEpisodeRed, HubEpisodeGreen,
                  HubEpisodeBlue, 1.7f, 1, NULL, 0, (i32)(fade * 128.0));
    }
  }
  Unk004ecb50();

  if (HubArea != -1 && HubAreaTime > 0.0f) {
    const i32 alpha = (i32)(128.0 * HubAreaTime);
    if (HubArea == 100) {
      i32 mini_count = 0;
      i32 mini_total = 0;
      i32 char_count = 0;
      i32 char_total = 0;
      i32 buildup_count = 0;
      i32 buildup_total = 0;
      i32 story_count = 0;
      i32 story_total = 0;
      i32 free_count = 0;
      i32 free_total = 0;
      i32 red_count = 0;
      i32 red_total = 0;
      i32 i = 0;
      for (; i < EPISODECOUNT; ++i) {
        Episode_CountOpenAreas(i, -1);
        mini_count += EpMiniKitCount;
        mini_total += EpMiniKitTotal;
        char_count += EpCharKitCount;
        char_total += EpCharKitTotal;
        buildup_count += EpBuildUpCount;
        buildup_total += EpBuildUpTotal;
        if (g_unk00ab090c != 0) {
          story_count += EpStoryBuildUpCount;
          story_total += EpStoryBuildUpTotal;
          free_count += EpFreePlayBuildUpCount;
          free_total += EpFreePlayBuildUpTotal;
        }
        red_count += EpRedBrickCount;
        red_total += EpRedBrickTotal;
      }
      g_unk0093ea0c = g_unk0093ea10;
      f32 x;
      if (g_unk00ab090c != 0) {
        x = HubAreaPanelX[1];
        if (x > -99.0f) {
          FUN_0040150a(x, g_unk00966830 + HubEpisodeSubtitleY - g_unk00966838,
                       100, 100, NuSinApprox((i32)(16384.0 * HubAreaTime)),
                       1.0f, 1.0f, 0);
          sprintf(text, "%i/%i", story_count, story_total);
          Text3DEx(text, x, HubEpisodeSubtitleY, 1.0f,
                   g_unk00966834 * g_unk0093ea0c, g_unk00966834, g_unk00966834,
                   0, 0xff, 0, 0x7f, alpha);
          SmartTextEx(TTab[g_unk009cd8d8], x,
                      HubTrueJediLabelOffset + HubEpisodeSubtitleY, 1.0f,
                      HubTrueJediLabelScale, HubTrueJediLabelScale,
                      HubTrueJediLabelScale, 0, HubTrueJediLabelRed,
                      HubTrueJediLabelGreen, HubTrueJediLabelBlue,
                      HubTrueJediLabelWidth, 1, NULL, 0,
                      (i32)(HubTrueJediTypeAlpha * HubAreaTime));
        }
        x = HubAreaPanelX[4];
        if (x > -99.0f) {
          FUN_0040150a(x, g_unk00966830 + HubEpisodeSubtitleY - g_unk00966838,
                       100, 100, NuSinApprox((i32)(16384.0 * HubAreaTime)),
                       1.0f, 1.0f, 0);
          sprintf(text, "%i/%i", free_count, free_total);
          Text3DEx(text, x, HubEpisodeSubtitleY, 1.0f,
                   g_unk00966834 * g_unk0093ea0c, g_unk00966834, g_unk00966834,
                   0, 0xff, 0, 0x7f, alpha);
          SmartTextEx(TTab[g_unk009cd8dc], x,
                      HubTrueJediLabelOffset + HubEpisodeSubtitleY, 1.0f,
                      HubTrueJediLabelScale, HubTrueJediLabelScale,
                      HubTrueJediLabelScale, 0, HubTrueJediLabelRed,
                      HubTrueJediLabelGreen, HubTrueJediLabelBlue,
                      HubTrueJediLabelWidth, 1, NULL, 0,
                      (i32)(HubTrueJediTypeAlpha * HubAreaTime));
        }
      } else {
        x = HubAreaPanelX[1];
        if (x > -99.0f) {
          FUN_0040150a(x, g_unk00966830 + HubEpisodeSubtitleY - g_unk00966838,
                       100, 100, NuSinApprox((i32)(16384.0 * HubAreaTime)),
                       1.0f, 1.0f, 0);
          sprintf(text, "%i/%i", buildup_count, buildup_total);
          Text3DEx(text, x, HubEpisodeSubtitleY, 1.0f,
                   g_unk00966834 * g_unk0093ea0c, g_unk00966834, g_unk00966834,
                   0, 0xff, 0, 0x7f, alpha);
        }
      }
      x = HubAreaPanelX[0];
      if (x > -99.0f) {
        Hub_DrawMiniKitCount(mini_count, x, HubEpisodeSubtitleY, mini_total,
                             HubAreaTime);
      }
      x = HubAreaPanelX[2];
      if (x > -99.0f) {
        Hub_DrawImportantBrick(180, x, HubEpisodeSubtitleY, HubAreaTime,
                               red_count, red_total);
      }
      if (GOLDBRICKPOINTS > 0) {
        x = HubAreaPanelX[3];
        if (x > -99.0f) {
          Hub_DrawImportantBrick(181, x, HubEpisodeSubtitleY, HubAreaTime,
                                 *(u8 *)(g_unk009c59cc + 0x7bd6),
                                 GOLDBRICKPOINTS);
        }
      }
      if (g_unk00ab0968 != 0) {
        x = HubAreaPanelX[5];
        if (x > -99.0f) {
          g_unk009c974c = 1;
          Hub_DrawMiniKitCount(char_count, x, HubEpisodeSubtitleY, char_total,
                               HubAreaTime);
        }
      }
      g_unk0093ea0c = 1.0f;
    } else if (HubArea == 101) {
      if (MissionSys != NULL) {
        Hub_DrawImportantBrick(
            g_unk00ab092c != 0 ? 181 : -1, 0.0f, HubEpisodeSubtitleY,
            HubAreaTime,
            Missions_NumCompleted((UnkMissionSysView *)MissionSys,
                                  (UnkMissionSave *)(g_unk009c59cc + 0x7c60),
                                  0),
            ((u8 *)MissionSys)[0x1c]);
      }
    } else if (HubArea == 102) {
      i32 gold_total = 0;
      i32 gold_count = 0;
      HubPanelArea *area = (HubPanelArea *)ADataList;
      HubPanelSave *save = (HubPanelSave *)(g_unk009c59cc + 0x77d8);
      for (i32 i = 0; i < AREACOUNT; ++i, ++area) {
        if ((area->flags & 0x62) != 0 || area->episode_index != -1 ||
            (area->flags & 0x10) != 0 || (area->flags & 0x2000) != 0) {
          continue;
        }
        if ((area->flags & 0x100) != 0) {
          if (EpisodeGoldBrickForSuperBonus != 0) {
            ++gold_total;
            if (save[i].area_complete != 0) {
              ++gold_count;
            }
          }
        } else if ((area->flags & 4) != 0) {
          ++gold_total;
          if (save[i].challenge_trial_time < area->challenge_trial_time) {
            ++gold_count;
          }
        } else if ((area->flags & 0x800) == 0) {
          ++gold_total;
          if (save[i].area_complete != 0) {
            ++gold_count;
          }
        }
      }
      Hub_DrawImportantBrick(181, 0.0f, HubEpisodeTitleY, HubAreaTime,
                             gold_count, gold_total);
      SmartTextEx(TTab[g_unk009cd79c], 0.0f, HubEpisodeSubtitleY, 1.0f,
                  HubEpisodeSubtitleSize, HubEpisodeSubtitleSize,
                  HubEpisodeSubtitleSize, 0, HubEpisodeRed, HubEpisodeGreen,
                  HubEpisodeBlue, 1.7f, 1, NULL, 0, alpha);
    } else if (HubArea >= 0 && HubArea < EPISODECOUNT) {
      Hub_DrawEpisodeStats(HubArea, HubAreaTime);
    }
  }

  if (HubLastArea != -1 && HubEpisodeTime > 0.0f) {
    if (((HubPanelArea *)ADataList)[HubLastArea].flags & 0x100) {
      HubDrawSuperBonusStats(
          (HubStatsArea *)&((HubPanelArea *)ADataList)[HubLastArea],
          HubEpisodeTime);
    } else if (((HubPanelArea *)ADataList)[HubLastArea].flags & 4) {
      HubDrawBonusStats(HubEpisodeTime, HubLastArea, -1, -1);
    } else {
      FUN_00496b60(HubEpisodeTime, HubLastArea, -1);
    }
  }

  if (GetMenuID() == 14 || GetMenuID() == 15) {
    if (g_unk009c9130 != 0) {
      Hub_DrawMiniKitPanel(g_unk009c96ec, g_unk009c96f0);
    } else {
      Unk_HubDrawViewerPanel(g_unk009c910c, 1.0f);
    }
  } else if (g_unk009c910c != -1 && g_unk009c90b0 > 0.0f) {
    Unk_HubDrawViewerPanel(g_unk009c910c, g_unk009c90b0);
  }

  if (HubEpisode != -1 && HubStatsTime > 0.0f) {
    if (HubEpisode == 999) {
      const u8 *buildit = (u8 *)g_9c9fc0;
      const u8 *game = (u8 *)g_unk009c59cc;
      const i32 total = buildit[0x70] * 2;
      Hub_DrawImportantBrick(181, 0.0f, HubEpisodeSubtitleY, HubStatsTime,
                             game[0x7bd6] > total ? total : game[0x7bd6],
                             total);
    } else {
      char *info = (char *)HubAreaInfo_Get();
      if (info != NULL) {
        u8 **gizmo = *(u8 ***)(info + HubEpisode * 0x40 + 0x34);
        if (gizmo != NULL) {
          u8 *buildit = *gizmo;
          i32 count = *(u8 *)(g_unk009c59cc + 0x7bd6);
          if (count > buildit[0x70]) {
            count = buildit[0x70];
          }
          Hub_DrawImportantBrick(181, 0.0f, HubEpisodeSubtitleY, HubStatsTime,
                                 count, buildit[0x70]);
        }
      }
    }
  }
}

struct HubAreaAnchor {
  u8 pad0[0x1c];
  nuvec_s position; // 0x1c
};
struct HubAreaAnchorRef {
  HubAreaAnchor *anchor;
};
// HubAreaInfo_Get's entries, 0x40 bytes each.
struct HubUpdateArea {
  char *area; // 0x00
  u8 pad4[0x20 - 4];
  HubResetAreaData *areadata; // 0x20
  HubResetGizRef *gizmo;      // 0x24
  nuhspecial_s special;       // 0x28
  HubGizmoEntry *buildit;     // 0x34
  HubAreaAnchorRef *anchor;   // 0x38
  u8 pad3c[0x40 - 0x3c];
};
// HubEpisodeInfo_Get's entries, 0x3c bytes each.
struct HubUpdateEpisode {
  i16 episode; // 0x00
  u16 output;  // 0x02
  u8 pad4[0x14 - 4];
  u8 b14; // 0x14
  u8 pad15[0x18 - 0x15];
  struct AreaList00648de0 *areas; // 0x18
  HubResetGizRef *gizmo;          // 0x1c
  nuhspecial_s special;           // 0x20
  u8 pad2c[0x3c - 0x2c];
};
struct HubLight {
  u8 pad0[4];
  u8 on; // 0x04
  u8 pad5[0x30 - 5];
  f32 f30;
  f32 f34;
  u8 pad38[0x48 - 0x38];
  nuvec_s colour; // 0x48
};
struct HubUpdateView9114 {
  u8 pad0[0x28];
  f32 f28;
};
struct HubCustomiserSlot {
  i32 words[15];
};
struct HubAreaFlagsEntry {
  u8 pad0[0x7c];
  u32 flags; // 0x7c
  u8 pad80[0xbc - 0x80];
};
struct HubPlayerPad {
  u8 pad0[4];
  i32 held; // 0x04
  u8 pad8[0x28 - 8];
  f32 stick; // 0x28
};

struct MISSIONSYS;
struct DOOR_s;
struct GIZBUILDIT;
struct CustomiserOwnerView;
struct ShopArg;
struct GIZMOSYS_s;

// GLOBAL: LEGOBATMAN 0x00859ed0
extern const nuvec_s g_unk00859ed0;
// GLOBAL: LEGOBATMAN 0x00859ee0
extern const nuvec_s g_unk00859ee0;
// GLOBAL: LEGOBATMAN 0x0093ea2c
extern i32 HubTrueJediTypeAlpha;
// GLOBAL: LEGOBATMAN 0x0093ea6c
extern f32 g_unk0093ea6c;
// GLOBAL: LEGOBATMAN 0x0093f928
static f32 g_unk0093f928 = 1.0f;
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s g_unk0095fd2c;
// GLOBAL: LEGOBATMAN 0x00960684
extern i32 g_unk00960684[2];
// GLOBAL: LEGOBATMAN 0x00963898
extern i32 last_hub_area;
// GLOBAL: LEGOBATMAN 0x009c5a00
extern i32 g_unk009c5a00;
// GLOBAL: LEGOBATMAN 0x009c90b0
extern f32 g_unk009c90b0;
// GLOBAL: LEGOBATMAN 0x009c9114
extern HubUpdateView9114 *g_unk009c9114;
// GLOBAL: LEGOBATMAN 0x009c912c
extern f32 g_unk009c912c;
// GLOBAL: LEGOBATMAN 0x009c96ec
extern i32 g_unk009c96ec;
// GLOBAL: LEGOBATMAN 0x009c9fc0
extern HubSpecialView *g_unk009c9fc0;
// GLOBAL: LEGOBATMAN 0x009cae74
extern i32 g_unk009cae74;
// GLOBAL: LEGOBATMAN 0x009cae78
extern i32 g_unk009cae78;
// GLOBAL: LEGOBATMAN 0x009cca6c
extern f32 g_unk009cca6c;
// GLOBAL: LEGOBATMAN 0x009cca7c
extern f32 g_unk009cca7c;
// GLOBAL: LEGOBATMAN 0x009ccaa8
extern f32 g_unk009ccaa8;
// GLOBAL: LEGOBATMAN 0x009ccac8
extern f32 g_unk009ccac8;
// GLOBAL: LEGOBATMAN 0x009ccbe4
extern f32 g_unk009ccbe4;
// GLOBAL: LEGOBATMAN 0x009ccc28
extern f32 g_unk009ccc28;
// GLOBAL: LEGOBATMAN 0x009ccd14
extern i32 g_unk009ccd14;
// GLOBAL: LEGOBATMAN 0x00ab0904
extern i32 COMPLETIONPOINTS;
// GLOBAL: LEGOBATMAN 0x00ab3984
extern GameObject_s *player2;
// GLOBAL: LEGOBATMAN 0x00aca82c
extern u8 g_unk00aca82c;
// GLOBAL: LEGOBATMAN 0x00aca82e
extern u8 g_unk00aca82e;
// GLOBAL: LEGOBATMAN 0x00aca82f
extern u8 g_unk00aca82f;
// GLOBAL: LEGOBATMAN 0x00aca830
extern u8 g_unk00aca830;
// GLOBAL: LEGOBATMAN 0x00aca840
extern f32 g_unk00aca840;
// GLOBAL: LEGOBATMAN 0x00aca848
extern f32 g_unk00aca848;
// GLOBAL: LEGOBATMAN 0x00aca84c
extern f32 g_unk00aca84c;
// GLOBAL: LEGOBATMAN 0x00aca850
extern f32 g_unk00aca850;
// GLOBAL: LEGOBATMAN 0x00aca890
extern f32 g_unk00aca890;
// GLOBAL: LEGOBATMAN 0x00acad64
extern i32 g_unk00acad64;
// GLOBAL: LEGOBATMAN 0x00acb6a8
extern i32 g_unk00acb6a8;
// GLOBAL: LEGOBATMAN 0x00acb6b0
extern i32 g_unk00acb6b0;
// GLOBAL: LEGOBATMAN 0x00acb6d8
extern i32 g_unk00acb6d8;
// GLOBAL: LEGOBATMAN 0x00acb6dc
extern i32 g_unk00acb6dc;
// GLOBAL: LEGOBATMAN 0x00acd7f8
extern MISSIONSYS *MissionSys;
// GLOBAL: LEGOBATMAN 0x00ad11c4
extern i32 g_unk00ad11c4;

void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
float NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
i32 MenuHasParentWithId(i32 id);
void FUN_006158f0(WORLDINFO_s *world, DOOR_s *door, GameObject_s *object,
                  i32 mode);
i32 NewPlayerCharacter(char *object, i32 id, i32 old_id, i32 unused);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
void AddMiscPickups(nuvec_s *pos, i32 d, i32 type, i32 b, i32 e);
i32 MenuAutosaveBusyCheck(void);
void FUN_00426510(void);
u32 Hub_CanStartMenu(u32 mask, u32 *out);
struct HUBEPISODEINFO *HubEpisodeInfo_FindNearestMapToPlayers(u32 players);
struct HUBEPISODEINFO *HubEpisodeInfo_FindFromEpisodeIndex(i32 index);
i32 FUN_004e5ae0(ShopArg *a);
i32 FUN_004ef7a0(i32 a);
void FUN_004ec9e0(ShopArg *a);
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
i32 CustomiserEntryLoaded(CustomiserOwnerView *o);
i32 CustomiserCharactersLoaded();
i32 FUN_00612dd0(void);
void PcInput_SetCtrlStringPlayer(signed char v);
u8 *Unk_0060ff90(i32 idx, i32 saved);
void FUN_006130b0(CustomiserOwnerView *o);
i32 Missions_PartyAvailable(MISSIONSYS *ms);
int Episode_CountOpenAreas(struct AreaList00648de0 *list, int *num_done);
i32 HubAreaInfo_IsAreaOpen(WORLDINFO_s *world, HUBAREAINFO *info);
extern "C" void PlaySfxAndSetPitch(char *name, NUVEC *position, f32 pitch);
GIZBUILDIT *FUN_005cac90(WORLDINFO_s *world, GameObject_s *player, i32 mode);

#define HUB_SAVE_AREA(area, field)                                             \
  (*(u8 *)(g_unk009c59cc + (area) * 12 + 0x77d8 + (field)))
#define HUB_IS_PLAYER(object) ((object) != 0 && ((object)->flags1fc & 0x80))

// Per-frame update of the hub (Batcave / Arkham) level.
// STUB: LEGOBATMAN 0x0049ed00
void Hub_Update(WORLDINFO_s *world) {
  u32 start_mask = 0;
  i32 menu = GetMenuID();
  HubUpdateArea *areas = (HubUpdateArea *)HubAreaInfo_Get();
  HubUpdateEpisode *episodes = (HubUpdateEpisode *)HubEpisodeInfo_Get();
  i32 i;
  i32 active;
  f32 target;
  u32 can;
  nuvec_s position;
  int num_done;

  if ((void *)world->current_level == g_unk009ca7a4) {
    if (NuSpecialExistsFn(&g_unk009ca438[0]) && g_unk009c9754 != 0) {
      numtx_s *mtx = NuSpecialGetDrawMtx(&g_unk009ca438[0]);
      nuvec_s direction = g_unk0095fd2c;
      NuVecMtxRotate(&direction, &direction, mtx);
      nuvec_s *origin = NuSpecialGetDrawPos(&g_unk009ca438[0]);
      ((Unk00492d90 *)g_unk009c9754)->SetFromSin(0.82f);
      HubLight *light = (HubLight *)g_unk009c9754;
      light->f30 = 5.0f;
      light->f34 = 10.0f;
      ((Unk00492cb0 *)light)->SetPos(&origin->x);
      light->colour = g_unk00859ee0;
      ((Unk00492d00 *)light)->SetPos(&direction.x);
      light->on = 1;
    }
    if (NuSpecialExistsFn(&g_unk009ca438[1]) && g_unk009c9758 != 0) {
      numtx_s *mtx = NuSpecialGetDrawMtx(&g_unk009ca438[1]);
      nuvec_s direction = g_unk0095fd2c;
      NuVecMtxRotate(&direction, &direction, mtx);
      nuvec_s *origin = NuSpecialGetDrawPos(&g_unk009ca438[1]);
      ((Unk00492d90 *)g_unk009c9758)->SetFromSin(0.82f);
      HubLight *light = (HubLight *)g_unk009c9758;
      light->f30 = 5.0f;
      light->f34 = 10.0f;
      ((Unk00492cb0 *)light)->SetPos(&origin->x);
      light->colour = g_unk00859ee0;
      ((Unk00492d00 *)light)->SetPos(&direction.x);
      light->on = 1;
    }
  }
  if ((void *)world->current_level == g_unk009ca7b4) {
    i32 id = GetMenuID();
    i32 in_hub_menu = 0;
    if (id == 0xd || id == 0xc || id == 0xe || id == 0xf || id == 0x11 ||
        id == 0x12 || id == 0x13 || id == 0x10 || id == 8) {
      in_hub_menu = 1;
    }
    if (in_hub_menu) {
      g_unk0093f928 -= FRAMETIME;
    } else {
      g_unk0093f928 += FRAMETIME;
    }
    if (NuSpecialExistsFn(&g_unk009ca438[0]) && g_unk009c9754 != 0) {
      numtx_s *mtx = NuSpecialGetDrawMtx(&g_unk009ca438[0]);
      nuvec_s direction = g_unk0095fd2c;
      nuvec_s colour = g_unk00859ed0;
      NuVecMtxRotate(&direction, &direction, mtx);
      nuvec_s *origin = NuSpecialGetDrawPos(&g_unk009ca438[0]);
      colour.x = g_unk0093f928 * 0.7f;
      colour.y = g_unk0093f928 * 0.0f;
      colour.z = g_unk0093f928 * 0.0f;
      ((Unk00492d90 *)g_unk009c9754)->SetFromSin(0.93f);
      HubLight *light = (HubLight *)g_unk009c9754;
      light->f30 = 20.0f;
      light->f34 = 40.0f;
      ((Unk00492cb0 *)light)->SetPos(&origin->x);
      light->colour = colour;
      ((Unk00492d00 *)light)->SetPos(&direction.x);
      if (g_unk0093f928 > 0.0f) {
        light->on = 1;
        if (g_unk0093f928 > 1.0f) {
          g_unk0093f928 = 1.0f;
        }
      } else {
        light->on = 0;
        if (g_unk0093f928 < 0.0f) {
          g_unk0093f928 = 0.0f;
        }
      }
    }
    if (NuSpecialExistsFn(&g_unk009ca438[1]) && g_unk009c9758 != 0) {
      numtx_s *mtx = NuSpecialGetDrawMtx(&g_unk009ca438[1]);
      nuvec_s direction = g_unk0095fd2c;
      nuvec_s colour = g_unk00859ed0;
      NuVecMtxRotate(&direction, &direction, mtx);
      nuvec_s *origin = NuSpecialGetDrawPos(&g_unk009ca438[1]);
      colour.x = g_unk0093f928 * 0.7f;
      colour.y = g_unk0093f928 * 0.0f;
      colour.z = g_unk0093f928 * 0.0f;
      ((Unk00492d90 *)g_unk009c9758)->SetFromSin(0.93f);
      HubLight *light = (HubLight *)g_unk009c9758;
      light->f30 = 20.0f;
      light->f34 = 40.0f;
      ((Unk00492cb0 *)g_unk009c9758)->SetPos(&origin->x);
      light->colour = colour;
      ((Unk00492d00 *)light)->SetPos(&direction.x);
      if (g_unk0093f928 > 0.0f) {
        light->on = 1;
        if (g_unk0093f928 > 1.0f) {
          g_unk0093f928 = 1.0f;
        }
      } else {
        light->on = 0;
        if (g_unk0093f928 < 0.0f) {
          g_unk0093f928 = 0.0f;
        }
      }
    }
  }
  if (g_unk009c9114 != 0) {
    g_unk009c9114->f28 = -1.0f;
    if (g_unk00acb6c8 != 0 && g_unk00acb6c8->inner != 0) {
      if (GetMenuID() == 0x10 || MenuHasParentWithId(0x10)) {
        g_unk009c9114->f28 = (f32)g_unk00acb6c8->inner->episode;
      }
    }
  }
  if (g_unk009c9720 != 0) {
    g_unk009c9724 += FRAMETIME;
    i32 mode = g_unk009c9720 == 1 ? 2 : 1;
    FUN_00492ec0(mode, g_unk009c9724 > 0.7f);
    if (g_unk009c9724 > 2.0f) {
      FUN_006158f0((WORLDINFO_s *)WORLD, (DOOR_s *)g_unk009c9728, 0, 1);
      FUN_00492ec0(g_unk009c9720 == 1 ? 1 : 2, 1);
      i32 *pair = g_unk009c9720 == 1 ? g_unk00960684 : g_unk0096068c;
      NewPlayerCharacter((char *)Player[0], pair[0], Player[0]->type15b0, 0);
      NewPlayerCharacter((char *)Player[1], pair[1], Player[0]->type15b0, 0);
      PlayerID[0] = Player[0]->type15b0;
      PlayerID[1] = Player[1]->type15b0;
      g_unk009c9720 = 0;
    }
  } else if (g_unk009cf570 != 0) {
    g_unk009c9724 += FRAMETIME;
    if (g_unk009c9724 > 3.0f) {
      FUN_00492ec0(0, 0);
    }
  }
  if (g_unk009c5a00 != 0 &&
      *(u16 *)(g_unk009c59cc + 0x7bd4) >= COMPLETIONPOINTS &&
      ParticlesPerSecond(3.0f, FRAMETIME) > 0) {
    i32 who = 0;
    if (player2 != 0 && qrand() < 0x8000) {
      who = 1;
    }
    f32 chance = qrand() * (1.0f / 65535.0f);
    i32 value;
    if (chance < 0.05f) {
      value = 10000;
    } else if (chance < 0.15f) {
      value = 1000;
    } else if (chance < 0.575f) {
      value = 100;
    } else {
      value = 10;
    }
    position.x = 0.0f;
    position.y = qrand() * (1.0f / 65535.0f) + 0.21f;
    position.z = qrand() * (1.0f / 65535.0f) + 0.5f;
    NuVecRotateY(&position, &position, qrand());
    NuVecAdd(&position, &position, &Player[who]->upper_position);
    AddMiscPickups(&position, 0, value, 0, 0);
  }
  if (g_unk009c975c == 0) {
    HubBuildits_Update();
    g_unk009c975c += 1;
  }
  if (MenuAutosaveBusyCheck()) {
    g_unk009cca6c = 0.0f;
    g_unk009ccaa8 = 0.0f;
    g_unk009ccac8 = 0.0f;
    g_unk009c96e8 = 1.0f;
  } else if (menu == 0xc || menu == 0xd || menu == 0xe || menu == 0xf) {
    g_unk009c96e8 = 1.0f;
  }
  HubTrueJediTypeAlpha =
      (i32)(NuSinApprox((u16)(i32)((f64)(NuFmod(g_unk00a95ff8, 0.5f) * 2.0f) *
                                   65536.0)) *
                16.0 +
            80.0);
  if (menu == 8) {
    g_unk009c9110 = 1.0f;
  } else if (g_unk009c9110 > 0.0f) {
    g_unk009c9110 -= FRAMETIME * 0.333f;
    if (g_unk009c9110 < 0.0f) {
      g_unk009c9110 = 0.0f;
    }
  }
  g_unk009c96dc = SeekLinearF(g_unk009c96dc, g_unk009c96e0, FRAMETIME * 20.0f);
  if (g_unk009c96dc == g_unk009c96e0) {
    g_unk009c96e0 = qrand() * (1.0f / 65535.0f) * 2.0f - 1.0f;
  }
  if (g_unk009c96e8 > 0.0f) {
    g_unk009c96e8 -= FRAMETIME;
  }
  FUN_00426510();

  can = Hub_CanStartMenu(0x8000000, 0);
  g_unk00acb6d8 = 0;
  if (g_unk00aca82d) {
    if (!can) {
      g_unk00aca82d = 0;
    }
  } else if (g_unk00aca844 > 0.0f) {
    g_unk00aca844 -= FRAMETIME;
  } else if (GetMenuID() == -1 && can) {
    Unk_004988f0((Hub4988f0Obj *)HubEpisodeInfo_FindNearestMapToPlayers(can));
  }

  if (g_unk00acb6c0 != 0) {
    start_mask |= 0x1000000;
  }
  if (g_unk009ccd14 != 0) {
    if (FUN_004e5ae0((ShopArg *)world)) {
      g_unk009cca7c = 1.0f;
    }
    can = 0;
  } else if (g_unk00acb6c0 != 0) {
    can = 1;
  } else {
    can = Hub_CanStartMenu(0xf1000000, &start_mask);
  }
  if (g_unk00aca82c) {
    if (!can) {
      g_unk00aca82c = 0;
    }
  } else if (g_unk00aca840 > 0.0f) {
    if (!MenuAutosaveBusyCheck()) {
      g_unk00aca840 -= FRAMETIME;
    }
  } else if (GetMenuID() == -1 && can &&
             (FUN_004ef7a0(-1) || (start_mask & 0x1000000))) {
    char *active_world = (char *)WorldInfo_CurrentlyActive();
    g_unk009ccd14 = 1;
    if (active_world != 0 && *(void **)(active_world + 0x53c4) != 0) {
      memcpy(*(void **)(active_world + 0x53c4), g_unk009c59cc, 0x7e18);
    }
    MakeMenuPacket();
    Hint_CancelCurrent();
    NewMenuBatte(0xd, -1, -1);
    g_unk009ccbe4 = 0.0f;
    g_unk009ccc28 = 1.0f;
    g_unk009cae78 = 0;
    g_unk009cae74 = 0;
  }
  FUN_004ec9e0((ShopArg *)world);

  if (CustomiserEntryLoaded((CustomiserOwnerView *)world) &&
      CustomiserCharactersLoaded()) {
    can = Hub_CanStartMenu(0x10, 0);
  } else {
    can = 0;
  }
  if (g_unk00aca830) {
    if (!can) {
      g_unk00aca830 = 0;
    }
  } else if (g_unk00aca850 > 0.0f) {
    if (!MenuAutosaveBusyCheck()) {
      g_unk00aca850 -= FRAMETIME;
    }
  } else if ((GetMenuID() == -1 && can && !Hub_AnyCustomiserSlotState2()) ||
             FUN_00612dd0()) {
    if (Player[0]->flags1fc & 0x80) {
      PcInput_SetCtrlStringPlayer(0);
    } else {
      PcInput_SetCtrlStringPlayer(1);
    }
    *(HubCustomiserSlot *)Unk_0060ff90(0, 1) =
        *(HubCustomiserSlot *)(g_unk009c59cc + 0x7be8);
    *(HubCustomiserSlot *)Unk_0060ff90(1, 1) =
        *(HubCustomiserSlot *)(g_unk009c59cc + 0x7c24);
    MakeMenuPacket();
    NewMenuBatte(0xc, -1, -1);
    Hint_CancelCurrent();
    g_unk00acad64 = 0;
  }
  FUN_006130b0((CustomiserOwnerView *)world);

  if (Missions_PartyAvailable(0)) {
    can = Hub_CanStartMenu(0x4000000, 0);
  } else {
    can = 0;
  }
  if (g_unk00aca82f) {
    if (!can) {
      g_unk00aca82f = 0;
    }
  } else if (g_unk00aca84c > 0.0f) {
    if (!MenuAutosaveBusyCheck()) {
      g_unk00aca84c -= FRAMETIME;
    }
  } else if (GetMenuID() == -1 && can) {
    MakeMenuPacket();
    NewMenuBatte(8, -1, -1);
    Hint_CancelCurrent();
  }

  active = -1;
  if (g_unk00a97d70 != 0.0f) {
    g_unk00acb6a8 = -1;
    g_unk00acb6ac = 0.0f;
    active = -1;
  } else {
    i = 0;
    if (episodes != 0) {
      i32 episode;
      for (; (episode = episodes[i].episode) != -1; i++) {
        if (episodes[i].gizmo != 0 &&
            GizmoGetOutput(world->gizmoSys2b0c, (GIZMO_s *)episodes[i].gizmo,
                           episodes[i].output, 0)) {
          active = episode;
          if (episode == 0x64) {
            Episode_CountOpenAreas(0, -1);
            if (EpCompleteCount == 0) {
              active = -1;
            }
          }
          break;
        }
      }
      if (g_unk00aca890 > 0.0f) {
        active = -1;
      } else {
        for (i = 0; i < 8; i++) {
          if (Player[i] != 0 &&
              (Player[i]->b9db == 0x3c || Player[i]->b9db == 0x3b ||
               *(i32 *)((char *)Player[i] + 0x1158) != 0)) {
            active = -1;
            break;
          }
        }
      }
      for (i = 0; (episode = episodes[i].episode) != -1; i++) {
        HubUpdateEpisode *entry = &episodes[i];
        if (entry->gizmo != 0 && entry->gizmo->obj != 0) {
          if (episode != active && active != -1) {
            entry->gizmo->obj->flags |= 0x4000;
          } else if (entry->b14 != 0 || Episode_CountOpenAreas(episode, -1)) {
            entry->gizmo->obj->flags &= ~0x4000;
          }
        }
      }
      if (Missions_PartyAvailable(MissionSys)) {
        HubUpdateEpisode *entry =
            (HubUpdateEpisode *)HubEpisodeInfo_FindFromEpisodeIndex(0x65);
        if (entry != 0) {
          entry->b14 = 1;
          NuSpecialSetVisibility(&entry->special, 1);
        }
      }
      FUN_00493470(world);
      if (g_unk00acb6ac == 0.0f) {
        g_unk00acb6a8 = active;
      }
      target = g_unk00acb6a8 != -1 && g_unk00acb6a8 == active ? 1.0f : 0.0f;
      g_unk00acb6ac = SeekLinearF(g_unk00acb6ac, target, FRAMETIME * 2.0f);
    }
    active = -1;
  }
  if (areas != 0) {
    for (i = 0; i < g_unk00ad11c4; i++) {
      HubUpdateEpisode *entry =
          (HubUpdateEpisode *)HubEpisodeInfo_FindFromEpisodeIndex(i);
      if (entry != 0) {
        Episode_CountOpenAreas(entry->areas, &num_done);
      }
    }
    for (i = 0; areas[i].area != 0; i++) {
      if (areas[i].areadata != 0 && areas[i].gizmo != 0 &&
          GizmoGetOutput(world->gizmoSys2b0c, (GIZMO_s *)areas[i].gizmo, 1,
                         0)) {
        active = areas[i].areadata->area;
        break;
      }
    }
    i = 0;
    if (active != -1) {
      for (; areas[i].area != 0; i++) {
        if (areas[i].gizmo != 0 && areas[i].areadata != 0 &&
            areas[i].areadata->area != active) {
          areas[i].gizmo->obj->flags |= 0x4000;
        }
      }
    } else {
      for (; areas[i].area != 0; i++) {
        if (areas[i].gizmo != 0 &&
            HubAreaInfo_IsAreaOpen(world, (HUBAREAINFO *)&areas[i])) {
          areas[i].gizmo->obj->flags &= ~0x4000;
          if (NuSpecialExistsFn(&areas[i].special)) {
            NuSpecialSetVisibility(&areas[i].special, 1);
          }
        }
      }
    }
  }

  menu = GetMenuID();
  if (g_unk00a97d70 == 0.0f && menu == -1) {
    i32 area = -1;
    if (!(g_unk00acb6a8 != -1 && g_unk00acb6ac > 0.0f) && active != -1) {
      area = active;
    }
    if (g_unk00acb6a4 == 0.0f) {
      g_unk00acb6b0 = area;
      last_hub_area = area;
    }
    target = g_unk00acb6b0 != -1 && g_unk00acb6b0 == area ? 1.0f : 0.0f;
    g_unk00acb6a4 = SeekLinearF(g_unk00acb6a4, target, FRAMETIME * 2.0f);
  } else {
    g_unk00acb6ac = 0.0f;
    g_unk00acb6a8 = -1;
    g_unk00acb6a4 = 0.0f;
    g_unk00acb6b0 = -1;
    HubStatsTime = 0.0f;
    HubEpisode = -1;
    g_unk009c90b0 = 0.0f;
    g_unk009c910c = -1;
  }

  active = -1;
  i = 0;
  if (areas != 0 && g_unk00a97d70 == 0.0f) {
    for (; areas[i].area != 0; i++) {
      if (areas[i].areadata != 0 &&
          HUB_SAVE_AREA(areas[i].areadata->area, 2) != 0 &&
          areas[i].anchor != 0 &&
          GizmoGetOutput(world->gizmoSys2b0c, (GIZMO_s *)areas[i].anchor, 1,
                         0)) {
        HubAreaAnchor *anchor = areas[i].anchor->anchor;
        if ((HUB_IS_PLAYER(Player[0]) && Player[0]->b24d != 0 &&
             NuVecXZDistSqr(&Player[0]->position, &anchor->position, 0) <
                 0.09f) ||
            (HUB_IS_PLAYER(Player[1]) && Player[1]->b24d != 0 &&
             NuVecXZDistSqr(&Player[1]->position, &anchor->position, 0) <
                 0.09f)) {
          active = areas[i].areadata->area;
          break;
        }
      }
    }
  }
  if (g_unk009c9130 != 0) {
    if (GizmoGetOutput(world->gizmoSys2b0c, (GIZMO_s *)g_unk009c9130, 1, 0)) {
      active = g_unk009c96ec;
    } else {
      active = -1;
    }
  }
  if (g_unk00aca82e) {
    if (active == -1) {
      g_unk00aca82e = 0;
    }
  } else if (g_unk00aca848 > 0.0f) {
    g_unk00aca848 -= FRAMETIME;
  }
  if (g_unk00a97d70 != 0.0f) {
    g_unk009c90b0 = 0.0f;
    g_unk009c910c = -1;
    g_unk009c912c = 0.0f;
  } else if (!g_unk00aca82e) {
    i32 area = -1;
    if (!(g_unk00acb6a8 != -1 && g_unk00acb6ac > 0.0f) &&
        !(g_unk00acb6b0 != -1 && g_unk00acb6a4 > 0.0f) && active != -1 &&
        (HUB_IS_PLAYER(Player[0]) || HUB_IS_PLAYER(Player[1]))) {
      area = g_unk009c9130 != 0 ? g_unk009c96ec : active;
    }
    if (g_unk009c90b0 == 0.0f) {
      if (g_unk009c910c != area) {
        g_unk009c912c = 0.0f;
      }
      g_unk009c910c = area;
      areas = (HubUpdateArea *)HubAreaInfo_FindFromAreaIndex(area);
    }
    if (g_unk009c910c != -1 && g_unk009c910c == area) {
      u32 flags = ((HubAreaFlagsEntry *)ADataList)[g_unk009c910c].flags;
      i32 open = 0;
      if (flags & 0x10) {
        if (g_unk00acb6dc != 0 || HUB_SAVE_AREA(g_unk009c910c, 5) > 0)
          open = 1;
      } else if (flags & 0x100) {
        if (flags & 0x4000) {
          if (*(u8 *)(g_unk009c59cc + 0x7bdc) > 0)
            open = 1;
        } else if (flags & 0x8000) {
          if (*(u8 *)(g_unk009c59cc + 0x7bdd) > 0)
            open = 1;
        }
      }
      if (open && ((HUB_IS_PLAYER(Player[0]) &&
                    ((HubPlayerPad *)Player[0]->p112c)->held == 0 &&
                    ((HubPlayerPad *)Player[0]->p112c)->stick == 0.0f) ||
                   (HUB_IS_PLAYER(Player[1]) &&
                    ((HubPlayerPad *)Player[1]->p112c)->held == 0 &&
                    ((HubPlayerPad *)Player[1]->p112c)->stick == 0.0f))) {
        g_unk009c912c += FRAMETIME;
      } else {
        g_unk009c912c = 0.0f;
      }
      target = 1.0f;
    } else {
      g_unk009c912c = 0.0f;
      target = 0.0f;
    }
    if (GetMenuID() == 0xe || GetMenuID() == 0xf) {
      target = 1.0f;
    }
    g_unk009c90b0 = SeekLinearF(g_unk009c90b0, target, FRAMETIME * 2.0f);
    if (g_unk009c912c >= g_unk0093ea6c) {
      MakeMenuPacket();
      Hint_CancelCurrent();
      NewMenuBatte(0xe, -1, -1);
      PlaySfxAndSetPitch("JForcePush", 0, 1.5f);
    }
  }
  Hub_UpdateMiniKits(world);

  HubSpecialView *near_buildit =
      (HubSpecialView *)FUN_005cac90((WORLDINFO_s *)WORLD, Player[0], 2);
  if (g_unk00a97d70 != 0.0f) {
    HubEpisode = -1;
    HubStatsTime = 0.0f;
  } else {
    i32 buildit = -1;
    if (areas != 0) {
      for (i = 0; areas[i].area != 0 && buildit == -1; i++) {
        if (areas[i].buildit != 0 &&
            !GizmoGetOutput(world->gizmoSys2b0c, (GIZMO_s *)areas[i].buildit, 0,
                            0) &&
            HUB_IS_PLAYER(Player[0]) && Player[0]->b9db != 0x2d) {
          if ((*((u8 *)areas[i].buildit->view + 0x7e) & 4) ||
              (near_buildit != 0 && near_buildit == areas[i].buildit->view)) {
            buildit = i;
          }
        }
      }
    }
    if (g_unk009ca180 != 0) {
      if (buildit == -1 && !GizmoGetOutput(world->gizmoSys2b0c,
                                           (GIZMO_s *)g_unk009ca180, 0, 0)) {
        if (HUB_IS_PLAYER(Player[0]) && Player[0]->b9db != 0x2d) {
          if ((*((u8 *)g_unk009c9fc0 + 0x7e) & 4) ||
              (near_buildit != 0 && near_buildit == g_unk009c9fc0)) {
            buildit = 999;
          }
        }
        if (*(u8 *)(g_unk009c59cc + 0x7bd6) < 160.0) {
          GizmoSetVisibility(world->gizmoSys2b0c, (GIZMO_s *)g_unk009ca180, 0,
                             0);
          Hub_SetSpecialsVisible((HubSpecialView *)*g_unk009ca180,
                                 (i32)(*(u8 *)(g_unk009c59cc + 0x7bd6) * 0.5));
        } else if (!(*((u8 *)*g_unk009ca180 + 0x7e) & 1)) {
          GizmoActivate(world->gizmoSys2b0c, (GIZMO_s *)g_unk009ca180, 1, 0);
        }
      } else if (GizmoGetOutput(world->gizmoSys2b0c, (GIZMO_s *)g_unk009ca180,
                                0, 0)) {
        *(u8 *)(g_unk009c59cc + 0x7bd8) |= 0x80;
      }
    }
    if (HubStatsTime == 0.0f) {
      HubEpisode = buildit;
    }
    target = HubEpisode != -1 && HubEpisode == buildit ? 1.0f : 0.0f;
    HubStatsTime = SeekLinearF(HubStatsTime, target, FRAMETIME * 2.0f);
  }
  FUN_0049e860((i32)world);
  if (g_unk00acb6a8 != -1 || g_unk00acb6b0 != -1 || g_unk009c910c != -1 ||
      HubEpisode != -1 || ((menu = GetMenuID()) != -1 && menu != 0xd)) {
    Hint_CancelCurrent();
  }
  fun_00476210();
}

// STUB: LEGOBATMAN 0x004a1e10
void Unk_004a1e10(void) {
  i32 i = 0;
  i32 enter = 0;
  i32 right = 0;
  i32 left = 0;
  i32 back = 0;
  if (!(g_unk00a97d70 > 0.0f)) {
    g_unk009c9764 = FRAMETIME + g_unk009c9764;
    if (g_unk009c5870 == 0) {
      i32 confirm = g_unk00aca68c;
      i32 cancel = g_unk00aca690;
      if (confirm != 0) {
        HubWmDisp *disp =
            InteractiveDisplayManager::IsDisplayOfClassInteractiveMode(
                "WorldMap");
        HubWmArea *sel;
        if (disp != 0) {
          sel = disp->sel;
        } else {
          sel = 0;
        }
        if (sel != 0) {
          GameAudio_PlaySfx(0x43, NULL, 0, 0);
          last_hub_area = sel->area;
          hub_new_level = sel->id;
          g_unk00acb6ac = 0.0f;
          g_unk00acb6a4 = 0.0f;
          NewMenuBatte(0x11, -1, -1);
          return;
        }
      } else if (cancel != 0) {
        GameAudio_PlaySfx(0x44, NULL, 0, 0);
        MenuReset();
        g_unk00aca844 = 1.0f;
        g_unk00aca82d = 1;
        return;
      }
    } else {
      Hub4988f0Inner *inner = ((Hub4988f0Obj *)g_unk00acb6c8)->inner;
      i32 last = inner->count - 1;
      for (; i < 2 && enter == 0 && back == 0; i++) {
        if (g_unk00aca818[i] != 0) {
          if ((g_unk0095f778 & HubPads[i].pressed) != 0) {
            enter = 1;
          } else if ((g_unk0095f77c & HubPads[i].pressed) != 0) {
            back = 1;
          } else if ((g_unk0095f740 & HubPads[i].left) != 0 ||
                     (g_unk0095f740 & HubPads[i].pressed) != 0) {
            left = 1;
          } else if ((g_unk0095f744 & HubPads[i].left) != 0 ||
                     (g_unk0095f744 & HubPads[i].pressed) != 0) {
            right = 1;
          }
        }
      }
      if (enter != 0) {
        GameAudio_PlaySfx(0x43, NULL, 0, 0);
        last_hub_area =
            ((Hub4988f0Obj *)g_unk00acb6c8)
                ->inner->areas[((Hub4988f0Obj *)g_unk00acb6c8)->cursor];
        hub_new_level = *(i16 *)(ADataList + last_hub_area * 0xbc + 0x60);
        g_unk00acb6ac = 0.0f;
        g_unk00acb6a4 = 0.0f;
        NewMenuBatte(0x11, -1, -1);
        return;
      }
      if (back != 0) {
        GameAudio_PlaySfx(0x44, NULL, 0, 0);
        MenuReset();
        g_unk00aca844 = 1.0f;
        g_unk00aca82d = 1;
        return;
      }
      u32 cur = ((Hub4988f0Obj *)g_unk00acb6c8)->cursor;
      if (left != 0) {
        if (((Hub4988f0Obj *)g_unk00acb6c8)->cursor > 0) {
          ((Hub4988f0Obj *)g_unk00acb6c8)->cursor--;
        }
      } else if (right != 0 && (i32)cur < last &&
                 *(u8 *)(g_unk009c59cc + 0x77da + inner->areas[cur + 1] * 12) !=
                     0) {
        ((Hub4988f0Obj *)g_unk00acb6c8)->cursor++;
      }
      if (((Hub4988f0Obj *)g_unk00acb6c8)->cursor != cur) {
        GameAudio_PlaySfx(0x42, NULL, 0, 0);
      }
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00ab0884
extern i32 g_unk00ab0884;
// GLOBAL: LEGOBATMAN 0x00ab0894
extern i32 g_unk00ab0894;
// GLOBAL: LEGOBATMAN 0x009686d4
extern i32 g_unk009686d4;
struct LEVELDATA;
LEVELDATA *Area_FindNextPlayLevel(i32 levelIdx);

// FUNCTION: LEGOBATMAN 0x004a2150
void FUN_004a2150(void) {
  if (MenuStopDraw == 0) {
    HubDrawSelectMode();
  }
}

// FUNCTION: LEGOBATMAN 0x004a2170
void FUN_004a2170(void) {
  if (MenuStopDraw == 0) {
    HubDrawBonusMode();
  }
}

// FUNCTION: LEGOBATMAN 0x004a2190
void FUN_004a2190(void) {
  if (MenuStopDraw == 0) {
    HubDrawFreePlaySelect();
  }
}

// STUB: LEGOBATMAN 0x004a21b0
// Exact length; only the `down = 0` store lands one instruction early.
void HubUpdateSelectMode(void) {
  i16 ids[328];
  i32 first;
  i32 second;
  if (g_unk00a97d70 > 0.0f ||
      (MainRenderTime > 0.0f && GetParentMenuID() != 0x10)) {
    return;
  }
  const i32 area = *(i8 *)(LDataList + hub_new_level * 0x150 + 0xab);
  char *area_data = ADataList + area * 0xbc;
  Unk49b2e0Area *collection = (*(u8 *)(area_data + 0x7c) & 1)
                                  ? FUN_00401023(area_data)
                                  : &g_unk009c58b8;
  switch (g_unk009c90ac) {
  case 0: {
    i32 down = 0;
    i32 confirm = 0;
    i32 up = 0;
    i32 cancel = 0;
    i32 last_choice = 0;
    if (!(*(u32 *)(ADataList + area * 0xbc + 0x7c) & 0x1000)) {
      last_choice = 1;
      if (g_unk00ab0968 != 0 &&
          (*(u32 *)(ADataList + area * 0xbc + 0x7c) & 0x10)) {
        last_choice = 2;
      }
    }
    for (i32 player = 0; player < 2 && !confirm && !cancel; ++player) {
      if (g_unk00aca818[player] != 0) {
        if (g_unk0095f778 & HubPads[player].pressed) {
          confirm = 1;
        } else if (g_unk00aca690 != 0) {
          cancel = 1;
        } else if ((g_unk0095f740 & HubPads[player].left) != 0 ||
                   (g_unk0095f740 & HubPads[player].pressed) != 0) {
          up = 1;
        } else if ((g_unk0095f744 & HubPads[player].left) != 0 ||
                   (g_unk0095f744 & HubPads[player].pressed) != 0) {
          down = 1;
        }
      }
    }
    if (confirm) {
      GameAudio_PlaySfx(0x43, NULL, 0, 0);
      switch (g_unk009c90b8) {
      case 0:
        g_unk009c90ac = 2;
        break;
      case 1:
        if (*(u8 *)(ADataList + area * 0xbc + 0x7c) & 1) {
          const i32 count =
              FUN_00640aa0(collection, 0, 0, ids, &first, &second, 0);
          if (count == 1) {
            g_unk009c90ac = count;
            HubFreePlayModel[1] = HubFreePlayModel[0] = ids[0];
            break;
          }
          g_unk009c96ac = 0;
          FUN_0049b2e0(area, first, second);
          NewMenuBatte(0x13, -1, -1);
          return;
        }
        g_unk009c96ac = 0;
        FUN_0049b2e0(area, -1, -1);
        NewMenuBatte(0x13, -1, -1);
        return;
      case 2:
        g_unk009c96ac = 0;
        FUN_0049b2e0(area, -1, -1);
        NewMenuBatte(0x13, -1, -1);
        return;
      default:
        return;
      }
      g_unk009c9184 = 0.0f;
      g_unk009c909c = 0.6f;
    } else if (cancel) {
      GameAudio_PlaySfx(0x44, NULL, 0, 0);
      if (GetParentMenuID() == 0x10) {
        BackupMenu();
        return;
      }
      g_unk009c90ac = 3;
      g_unk009c9184 = 0.0f;
      g_unk009c909c = 0.6f;
    } else {
      const i32 previous = g_unk009c90b8;
      if (up) {
        if (g_unk009c90b8 <= 0) {
          return;
        }
        g_unk009c90b8 = g_unk009c90b8 - 1;
      } else if (down) {
        if (g_unk009c90b8 >= last_choice) {
          return;
        }
        if (g_unk009c59cc[area * 12 + 0x77db] == 0) {
          return;
        }
        g_unk009c90b8 = g_unk009c90b8 + 1;
      } else {
        return;
      }
      if (g_unk009c90b8 != previous) {
        GameAudio_PlaySfx(0x42, NULL, 0, 0);
      }
    }
    return;
  }
  case 1: {
    g_unk009c9184 += FRAMETIME;
    if (!(g_unk009c9184 >= g_unk009c909c)) {
      return;
    }
    FUN_004a6580(HubFreePlayModel[0], HubFreePlayModel[1],
                 *(i8 *)(LDataList + hub_new_level * 0x150 + 0xab), -1, 1);
    g_unk009c5974 = 2;
    g_unk00ab0884 = 1;
    g_unk00ab0894 = 1;
    g_unk00aca89c = (char *)Area_FindNextPlayLevel(hub_new_level);
    g_unk009ca990 = 1;
    HubFadeType t;
    t.type = 3;
    g_unk00a97d6c.SetFade(t, 0);
    g_unk0095f834 = 0;
    return;
  }
  case 2:
    g_unk009c9184 += FRAMETIME;
    if (!(g_unk009c9184 >= g_unk009c909c) || g_unk00aca89c != 0) {
      return;
    }
    g_unk00ab0884 = 0;
    g_unk00ab0894 = 0;
    Hub_StartLevelEntry(LDataList + hub_new_level * 0x150);
    return;
  case 3:
    g_unk009c9184 += FRAMETIME;
    if (g_unk009c9184 >= g_unk009c909c) {
      FUN_004935c0();
    }
    return;
  case 4:
    g_unk009c9184 += FRAMETIME;
    if (g_unk009c9184 >= g_unk009c909c) {
      g_unk00aca89c = *(char **)((char *)g_unk00960894 + 0x12c);
      g_unk009686d4 = g_unk009c90b8;
      if (g_unk009c90b8 == 3) {
        g_unk009c59cc[0x7bd9] = 1;
      }
    }
    return;
  default:
    return;
  }
}

// FUNCTION: LEGOBATMAN 0x004a2860
void HubUpdateBonusMode(void) {
  i32 first;
  i32 second;
  i32 player_up[2];
  i32 player_down[2];
  i32 player_left[2];
  i32 player_right[2];
  if (g_unk00a97d70 > 0.0f || MainRenderTime > 0.0f) {
    return;
  }
  if (HubBlipL[0] > 0.0f) {
    HubBlipL[0] -= FRAMETIME;
  }
  if (HubBlipR[0] > 0.0f) {
    HubBlipR[0] -= FRAMETIME;
  }
  if (HubBlipU[0] > 0.0f) {
    HubBlipU[0] -= FRAMETIME;
  }
  if (HubBlipD[0] > 0.0f) {
    HubBlipD[0] -= FRAMETIME;
  }
  player_up[0] = 0;
  player_down[0] = 0;
  player_left[0] = 0;
  player_right[0] = 0;
  if (HubBlipL[1] > 0.0f) {
    HubBlipL[1] -= FRAMETIME;
  }
  if (HubBlipR[1] > 0.0f) {
    HubBlipR[1] -= FRAMETIME;
  }
  if (HubBlipU[1] > 0.0f) {
    HubBlipU[1] -= FRAMETIME;
  }
  if (HubBlipD[1] > 0.0f) {
    HubBlipD[1] -= FRAMETIME;
  }
  player_up[1] = 0;
  player_down[1] = 0;
  player_left[1] = 0;
  player_right[1] = 0;
  switch (g_unk009c96c4) {
  case 0: {
    i32 confirm;
    i32 cancel;
    i32 up;
    i32 down;
    i32 left;
    i32 right;
    confirm = cancel = up = down = left = right = 0;
    for (i32 player = 0; player < 2 && !confirm && !cancel; ++player) {
      if (g_unk00aca818[player] != 0) {
        if ((HubPads[player].pressed & g_unk0095f778) != 0) {
          confirm = 1;
        } else if ((HubPads[player].pressed & g_unk0095f77c) != 0) {
          cancel = 1;
        } else if ((HubPads[player].left & g_unk0095f740) != 0 ||
                   (HubPads[player].pressed & g_unk0095f740) != 0) {
          player_up[player] = up = 1;
        } else if ((HubPads[player].left & g_unk0095f744) != 0 ||
                   (HubPads[player].pressed & g_unk0095f744) != 0) {
          player_down[player] = down = 1;
        } else if ((HubPads[player].left & g_unk0095f748) != 0 ||
                   (HubPads[player].pressed & g_unk0095f748) != 0) {
          player_left[player] = left = 1;
        } else if ((HubPads[player].left & g_unk0095f74c) != 0 ||
                   (HubPads[player].pressed & g_unk0095f74c) != 0) {
          player_right[player] = right = 1;
        }
      }
    }
    if (g_unk009c90a4 != 0) {
      if (g_unk009c9170 == 0) {
        player_up[0] = player_up[1] = 0;
      } else if (g_unk009c9170 >= 4) {
        player_down[0] = player_down[1] = 0;
      }
      if (player_up[0]) {
        HubBlipU[0] = 0.1f;
      }
      if (player_down[0]) {
        HubBlipD[0] = 0.1f;
      }
      if (player_left[0]) {
        HubBlipL[0] = 0.1f;
      }
      if (player_right[0]) {
        HubBlipR[0] = 0.1f;
      }
      if (player_up[1]) {
        HubBlipU[1] = 0.1f;
      }
      if (player_down[1]) {
        HubBlipD[1] = 0.1f;
      }
      if (player_left[1]) {
        HubBlipL[1] = 0.1f;
      }
      if (player_right[1]) {
        HubBlipR[1] = 0.1f;
      }
      if (confirm) {
        if (g_unk009c9170 == 3) {
          if (HubArcadeEntries[3].index != 1) {
            return;
          }
          if (HubArcadeScore[0] != 0 || HubArcadeScore[1] != 0) {
            Arcade_AwardPoint(0, 1, 0);
            Arcade_AwardPoint(1, 1, 0);
            HubArcadeScore[1] = HubArcadeScore[0] = 0;
            HubArcadeEntries[g_unk009c9170].index = 0;
          } else {
            GameAudio_PlaySfx(0x45, NULL, 0, 0);
          }
        } else if (g_unk009c9170 == 4) {
          char *area = (char *)FUN_00648170(NULL, HubArcadeLevels);
          if (area != NULL) {
            GameAudio_PlaySfx(0x43, NULL, 0, 0);
            hub_new_level = *(i16 *)(area + 0x60);
            g_unk009c96ac = 1;
            FUN_0049b2e0(*(u8 *)(area + 0x84), -1, -1);
            NewMenuBatte(0x13, -1, -1);
          } else {
            GameAudio_PlaySfx(0x45, NULL, 0, 0);
          }
        }
      } else if (cancel) {
        GameAudio_PlaySfx(0x44, NULL, 0, 0);
        g_unk009c90a8 = 0.0f;
        g_unk009c96d0 = 0.6f;
        g_unk009c96c4 = 4;
      } else if (up) {
        if (g_unk009c9170 > 0) {
          GameAudio_PlaySfx(0x42, NULL, 0, 0);
          --g_unk009c9170;
        }
      } else if (down) {
        if (g_unk009c9170 < 4) {
          GameAudio_PlaySfx(0x42, NULL, 0, 0);
          ++g_unk009c9170;
        }
      } else {
        const i32 count = HubArcadeEntries[g_unk009c9170].count;
        if (count > 1) {
          if (g_unk009c9170 == 3 && HubArcadeScore[0] == 0 &&
              HubArcadeScore[1] == 0) {
            return;
          }
          if (left) {
            GameAudio_PlaySfx(0x42, NULL, 0, 0);
            if (--HubArcadeEntries[g_unk009c9170].index < 0) {
              HubArcadeEntries[g_unk009c9170].index = (i8)(count - 1);
            }
          } else if (right) {
            GameAudio_PlaySfx(0x42, NULL, 0, 0);
            if (++HubArcadeEntries[g_unk009c9170].index >= count) {
              HubArcadeEntries[g_unk009c9170].index = 0;
            }
          }
        }
      }
      if (g_unk009c9170 != 3) {
        HubArcadeEntries[3].index = 0;
      }
      return;
    }
    if (confirm) {
      GameAudio_PlaySfx(0x43, NULL, 0, 0);
      g_unk00960304 = g_unk009c9088;
      switch (g_unk009c9170) {
      case 0:
        if (g_unk009c9088 != -1) {
          hub_new_level = *(
              i16 *)(ADataList +
                     *(i16 *)(*(char **)&EDataList + g_unk009c9088 * 0x20 + 4) *
                         0xbc +
                     0x60);
          g_unk009c96c4 = 1;
          g_unk009c90a8 = 0.0f;
          g_unk009c96d0 = 0.6f;
        } else {
          g_unk009c96ac = 1;
          FUN_0049b2e0(*(i8 *)(LDataList + hub_new_level * 0x150 + 0xab), -1,
                       -1);
          NewMenuBatte(0x13, -1, -1);
        }
        return;
      case 1:
        if (g_unk009c9088 != -1) {
          const i32 area =
              FUN_00648d80(*(char **)&EDataList + g_unk009c9088 * 0x20, 5, 4);
          if (area != -1) {
            hub_new_level = *(i16 *)(ADataList + area * 0xbc + 0x60);
            g_unk009c96ac = 1;
            FUN_0049b2e0(*(i8 *)(LDataList + hub_new_level * 0x150 + 0xab), -1,
                         -1);
            NewMenuBatte(0x13, -1, -1);
          }
        }
        return;
      case 2: {
        i32 count;
        if (g_unk009c9088 == -1 ||
            (count = FUN_00640aa0(&MiniKitCollection, 0x4000000, 0x4000000,
                                  NULL, &first, &second, 0)) < 1) {
          GameAudio_PlaySfx(0x45, NULL, 0, 0);
          return;
        }
        const i32 area =
            FUN_00648d80(*(char **)&EDataList + g_unk00960304 * 0x20, 5, 5);
        if (area == -1) {
          GameAudio_PlaySfx(0x45, NULL, 0, 0);
          return;
        }
        if (count > 1) {
          hub_new_level = *(i16 *)(ADataList + area * 0xbc + 0x60);
          g_unk009c96ac = 1;
          FUN_0049b2e0(*(i8 *)(LDataList + hub_new_level * 0x150 + 0xab), first,
                       second);
          NewMenuBatte(0x13, -1, -1);
        } else if (first != -1) {
          hub_new_level = *(i16 *)(ADataList + area * 0xbc + 0x60);
          g_unk009c96c4 = 2;
          HubFreePlayModel[1] = (i16)first;
          HubFreePlayModel[0] = (i16)first;
          g_unk009c90a8 = 0.0f;
          g_unk009c96d0 = 0.6f;
        } else {
          GameAudio_PlaySfx(0x45, NULL, 0, 0);
        }
        return;
      }
      default:
        return;
      }
    }
    if (cancel) {
      GameAudio_PlaySfx(0x44, NULL, 0, 0);
      g_unk009c96c4 = 4;
      g_unk009c90a8 = 0.0f;
      g_unk009c96d0 = 0.6f;
      return;
    }
    if (g_unk009c9088 == -1) {
      return;
    }
    if (up) {
      if (g_unk009c9170 <= 0) {
        return;
      }
      GameAudio_PlaySfx(0x42, NULL, 0, 0);
      --g_unk009c9170;
    } else if (down) {
      if (g_unk009c9170 >= 1) {
        if (g_unk009c9170 != 1) {
          return;
        }
        if (FUN_00640aa0(&MiniKitCollection, 0x4000000, 0x4000000, NULL, NULL,
                         NULL, 0) == 0) {
          return;
        }
      }
      GameAudio_PlaySfx(0x42, NULL, 0, 0);
      ++g_unk009c9170;
    }
    return;
  }
  case 1:
    g_unk009c90a8 += FRAMETIME;
    if (!(g_unk009c90a8 >= g_unk009c96d0)) {
      return;
    }
    InitSuperStory(g_unk00960304);
    g_unk00a97d70 = 1.0f;
    g_unk00aca89c = LDataList + hub_new_level * 0x150;
    g_unk009ca990 = 1;
    g_unk0095f834 = 0;
    HubSelectLevelFromEvent();
    return;
  case 2:
  case 3:
    g_unk009c90a8 += FRAMETIME;
    if (!(g_unk009c90a8 >= g_unk009c96d0)) {
      return;
    }
    FUN_004a6580(HubFreePlayModel[0], HubFreePlayModel[1],
                 *(i8 *)(LDataList + hub_new_level * 0x150 + 0xab), -1, 1);
    g_unk00a97d70 = 1.0f;
    NextArea_FreePlay = 1;
    FreePlay = 1;
    g_unk009ca990 = 1;
    g_unk0095f834 = 0;
    g_unk009c5974 = 2;
    g_unk00aca89c = LDataList + hub_new_level * 0x150;
    return;
  case 4:
    g_unk009c90a8 += FRAMETIME;
    if (g_unk009c90a8 >= g_unk009c96d0) {
      FUN_004935c0();
    }
    return;
  default:
    return;
  }
}
