// gameapi/lighting_unk.cpp: placed by tools/new.py; file name unproven.

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gameapi_types.h"
#include <stdio.h>
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0063d930
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0063d9d0
static f32 NuCosApprox(i32 angle);

// FUNCTION: LEGOBATMAN 0x0063db60
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x0063db80
static void NuVec4NormInline(f32 *out, f32 *v);

#include "../nu2api/numath/nuvec4.h"

// TCS layout, from saga-pc legoapi/render/fx/game_deb.h
typedef struct PC_GLOBAL_LIGHTING_STATE { // size 0x78
  NUVEC ambient;                          // 0x00
  NUVEC direction[3];                     // 0x0c
  NUVEC intensity[3];                     // 0x30
  NUVEC specular_direction;               // 0x54
  i32 specular_direction_missing;         // 0x60
  NUVEC4 specular_intensity;              // 0x64
  i32 specular_intensity_present;         // 0x74
} PC_GLOBAL_LIGHTING_STATE;

i32 NuRndrSetDirectionalLightsPS(const NUVEC *, const NUVEC *, const NUVEC *,
                                 const NUVEC *, const NUVEC *, const NUVEC *);

i32 NuRndrSetAmbientLightPS(const NUVEC *colour);

extern PC_GLOBAL_LIGHTING_STATE PCGlobalLightingState;

static i32 LightingSetAmbientLight(NUVEC *ambient) {
  PCGlobalLightingState.ambient = *ambient;
  return NuRndrSetAmbientLightPS(ambient);
}

// FUNCTION: LEGOBATMAN 0x0063d9e0
static void ZeroLightSetupPrivate(NUVEC *direction0, NUVEC *colour0,
                                  NUVEC *direction1, NUVEC *colour1,
                                  NUVEC *direction2, NUVEC *colour2) {
  PCGlobalLightingState.direction[0] = *direction0;
  PCGlobalLightingState.direction[1] = *direction1;
  PCGlobalLightingState.direction[2] = *direction2;
  PCGlobalLightingState.intensity[0] = *colour0;
  PCGlobalLightingState.intensity[1] = *colour1;
  PCGlobalLightingState.intensity[2] = *colour2;
  NuRndrSetDirectionalLightsPS(direction0, colour0, direction1, colour1,
                               direction2, colour2);
}

extern NuShadowLightManagerUnk nuspecial_shadow_manager;
struct Unk_0063dda0Obj {
  char pad0[6];
  char on;
  char pad1[0x12e8 - 7];
  i32 v;
  void Activate(i32 value);
};

struct LightVec4 {
  f32 x, y, z, w;
  void SetXYZW(f32 new_x, f32 new_y, f32 new_z, f32 new_w) {
    x = new_x;
    y = new_y;
    z = new_z;
    w = new_w;
  }
};
struct Light63dba0 {
  char pad0[0x10];
  LightVec4 light_position;   // 0x10
  LightVec4 light_direction4; // 0x20
  char pad30[0xe0 - 0x30];
  NUMTX view; // 0xe0
  void SetLookAt(NUVEC *eye, NUVEC *target, NUVEC *up);
};
void NuMtxLookAtD3D(NUMTX *mtx, NUVEC *eye, NUVEC *center, NUVEC *up);

static void LightingLookAtD3D(NUMTX *view, NUVEC *eye, NUVEC *target,
                              NUVEC *up) {
  NuMtxLookAtD3D(view, eye, target, up);
}

static void NormaliseLightVec4(LightVec4 &destination, LightVec4 &source) {
  NuVecNorm((nuvec_s *)&destination, (nuvec_s *)&source);
  destination.w = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x0063dba0
void Light63dba0::SetLookAt(NUVEC *eye, NUVEC *target, NUVEC *up) {
  light_direction4.SetXYZW(target->x - eye->x, target->y - eye->y,
                           target->z - eye->z, 0.0f);
  NormaliseLightVec4(light_direction4, light_direction4);
  light_position.SetXYZW(eye->x, eye->y, eye->z, 1.0f);
  light_position.w = 1.0f;
  LightingLookAtD3D(&view, eye, target, up);
}

extern "C" void NuMtxSetOrthoBlend(f32 *mtx, f32 l, f32 r, f32 b, f32 t, f32 n,
                                   f32 f);

struct Unk0063dc40Light {
  i32 parameter_4; // 0x00
  u8 pad4[0x120 - 4];
  f32 projection[16]; // 0x120
  void SetOrthoProjection(f32 left, f32 right, f32 bottom, f32 top,
                          f32 near_plane, f32 far_plane);
};

// FUNCTION: LEGOBATMAN 0x0063dc40
void Unk0063dc40Light::SetOrthoProjection(f32 left, f32 right, f32 bottom,
                                          f32 top, f32 near_plane,
                                          f32 far_plane) {
  parameter_4 = 0;
  NuMtxSetOrthoBlend(projection, left, right, bottom, top, near_plane,
                     far_plane);
}

struct Unk63dc90Obj {
  void SetParam(i32 id, f32 v);
};

// FUNCTION: LEGOBATMAN 0x0063dc90
void Unk63dc90Obj::SetParam(i32 id, f32 v) {
  char *p = (char *)this;
  switch (id) {
  case 0:
    *(f32 *)(p + 0x160) = v;
    break;
  case 1:
    *(f32 *)(p + 0x164) = v;
    break;
  case 2:
    *(f32 *)(p + 0x168) = v;
    break;
  case 3:
    *(f32 *)(p + 0x16c) = v;
    break;
  case 6:
  case 7:
    *(f32 *)(p + 0x250) = v;
    break;
  case 8:
    *(f32 *)(p + 0x520) = v;
    break;
  case 9:
  case 10:
  case 11:
    *(f32 *)(p + 0x244) = v;
    break;
  case 15:
  case 16:
    *(f32 *)(p + 0x514) = v;
    break;
  case 12:
  case 13:
  case 14:
    *(f32 *)(p + 0x240) = v;
    break;
  case 17:
  case 18:
    *(f32 *)(p + 0x510) = v;
    break;
  case 19:
    *(f32 *)(p + 0x170) = v;
    break;
  case 20:
    *(f32 *)(p + 0x174) = v;
    break;
  }
}
// FUNCTION: LEGOBATMAN 0x0063dda0
void Unk_0063dda0Obj::Activate(i32 value) {
  if (on) {
    nuspecial_shadow_manager.AddUnk0070a420(this);
    v = value;
    g_unk029f2b68 = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x0063ddd0
void Unk_0063ddd0(void) {}

// from saga-pc legoapi/lighting.cpp
// FUNCTION: LEGOBATMAN 0x0063dde0
void SetLights(NUVEC *colour0, NUVEC *direction0, NUVEC *colour1,
               NUVEC *direction1, NUVEC *colour2, NUVEC *direction2,
               NUVEC *ambient) {
  ZeroLightSetupPrivate(direction0, colour0, direction1, colour1, direction2,
                        colour2);
  LightingSetAmbientLight(ambient);
}

extern NUVEC APIObjectZeroMomentumPC;

extern NUVEC LightingUnitDirection;

extern void rtlResetEx(void *a, i32 b);
extern void rtlApplySetScale(void *a, void *b, void *c, i32 d, i32 e, f32 f,
                             i32 g);

extern char LevelLightingData[];
extern f32 LevelLightingAmbient[3];
extern nuvec_s g_unk029f3d50;
f32 rtlSpecularValue(char *p);
void Unk_0058cbc0(char *p, f32 v);
void FUN_0058c4f0(char *obj);
void FUN_0063de30(void *a, f32 b);
void SetLights_Specular_RTLDATA(void *a, f32 b);
struct LvlAmbient4 {
  f32 x, y, z, w;
};
i32 NuRndrSetAmbientLightSpecular(const LvlAmbient4 *colour);

struct Unk63de30Buf {
  int d[0xbb];
};
extern void FUN_0058c440(void *a);

// FUNCTION: LEGOBATMAN 0x0063de30
void FUN_0063de30(void *a, f32 b) {
  Unk63de30Buf local = *(Unk63de30Buf *)a;
  f32 *p = (f32 *)&local;
  p[0x2c] *= b;
  p[0x2d] *= b;
  p[0x2e] *= b;
  p[0x2f] *= b;
  p[0x30] *= b;
  p[0x31] *= b;
  p[0x32] *= b;
  p[0x33] *= b;
  p[0x34] *= b;
  p[0x3e] *= b;
  p[0x3f] *= b;
  p[0x40] *= b;
  FUN_0058c440(&local);
}

extern void FUN_0058c4b0(void *a);

// FUNCTION: LEGOBATMAN 0x0063df30
void SetLights_Specular_RTLDATA(void *a, f32 b) {
  Unk63de30Buf local = *(Unk63de30Buf *)a;
  f32 *p = (f32 *)&local;
  p[0x2c] *= b;
  p[0x2d] *= b;
  p[0x2e] *= b;
  p[0x2f] *= b;
  p[0x30] *= b;
  p[0x31] *= b;
  p[0x32] *= b;
  p[0x33] *= b;
  p[0x34] *= b;
  p[0x3e] *= b;
  p[0x3f] *= b;
  p[0x40] *= b;
  FUN_0058c4b0(&local);
}

// FUNCTION: LEGOBATMAN 0x0063e030
void SetLevelLights(void *set, f32 scale) {
  f32 old_specular = rtlSpecularValue(LevelLightingData);
  LvlAmbient4 ambient;
  rtlResetEx(LevelLightingData, 1);
  rtlApplySetScale(set, LevelLightingData, &g_unk029f3d50, 0, 0x10, 1.0f, 2);
  SetLights_Specular_RTLDATA(LevelLightingData, scale);
  rtlApplySetScale(set, LevelLightingData, &g_unk029f3d50, 0, 0x10, 1.0f, 0);
  if (rtlSpecularValue(LevelLightingData) == 0.0f) {
    Unk_0058cbc0(LevelLightingData, old_specular);
  }
  FUN_0063de30(LevelLightingData, scale);
  FUN_0058c4f0(LevelLightingData);
  ambient.x = LevelLightingAmbient[0] * scale;
  ambient.y = LevelLightingAmbient[1] * scale;
  ambient.z = LevelLightingAmbient[2] * scale;
  ambient.w = 128.0f;
  NuRndrSetAmbientLightSpecular(&ambient);
}

// GLOBAL: LEGOBATMAN 0x009657e8
extern NUVEC PanelLightingColours[3];
// GLOBAL: LEGOBATMAN 0x0096580c
extern NUVEC g_unk0096580c;
// GLOBAL: LEGOBATMAN 0x00965818
extern NUVEC g_unk00965818;
// GLOBAL: LEGOBATMAN 0x00965824
extern NUVEC g_unk00965824;
// GLOBAL: LEGOBATMAN 0x00965830
extern NUVEC PanelLightingAmbient;
// GLOBAL: LEGOBATMAN 0x00965854
extern NUVEC g_unk00965854;
// GLOBAL: LEGOBATMAN 0x029f1bdc
extern NUVEC g_unk029f1bdc;
// GLOBAL: LEGOBATMAN 0x029f1be8
extern i32 g_unk029f1be8;
// GLOBAL: LEGOBATMAN 0x029f1bec
extern NUVEC4 g_unk029f1bec;
// GLOBAL: LEGOBATMAN 0x029f1bfc
extern i32 g_unk029f1bfc;
i32 NuRndrSetSpecularLightPS(const NUVEC *direction, const NUVEC4 *intensity);

static __forceinline i32 LightingSetSpecularLight(NUVEC *direction,
                                                  NUVEC4 *intensity) {
  if (direction != NULL) {
    g_unk029f1bdc = *direction;
    g_unk029f1be8 = 0;
  } else {
    g_unk029f1be8 = 1;
  }
  if (intensity != NULL) {
    g_unk029f1bec = *intensity;
    g_unk029f1bfc = 1;
  } else {
    g_unk029f1bfc = 0;
  }
  return NuRndrSetSpecularLightPS(direction, intensity);
}

// FUNCTION: LEGOBATMAN 0x0063dad0
static void FUN_0063dad0(NUVEC *direction, NUVEC4 *intensity) {
  LightingSetSpecularLight(direction, intensity);
}

// Keeps FUN_0063dad0 alive and static until its caller is in this file.
void Unk_InlineUser_0063dad0(NUVEC *a, NUVEC4 *b, NUVEC *c, NUVEC4 *d) {
  FUN_0063dad0(a, b);
  FUN_0063dad0(c, d);
}

static __forceinline void PanelLightScale(NUVEC *out, const NUVEC *in, f32 s) {
  out->x = in->x * s;
  out->y = in->y * s;
  out->z = in->z * s;
}

// from saga-pc legoapi/lighting.cpp SetPanelLights
// FUNCTION: LEGOBATMAN 0x0063e140
void FUN_0063e140(f32 intensity) {
  NUVEC colours[3];
  NUVEC ambient;
  NUVEC *selected_colours;
  NUVEC *selected_ambient;
  intensity *= 0.5;
  if (intensity != 1.0f) {
    i32 i = 0;
    do {
      PanelLightScale(&colours[i], &PanelLightingColours[i], intensity);
      i++;
    } while (i < 3);
    PanelLightScale(&ambient, &PanelLightingAmbient, intensity);
    selected_colours = colours;
    selected_ambient = &ambient;
  } else {
    selected_colours = PanelLightingColours;
    selected_ambient = &PanelLightingAmbient;
  }
  ZeroLightSetupPrivate(&g_unk0096580c, &selected_colours[0], &g_unk00965818,
                        &selected_colours[1], &g_unk00965824,
                        &selected_colours[2]);
  LightingSetAmbientLight(selected_ambient);
  LightingSetSpecularLight(&g_unk00965854, NULL);
}

// FUNCTION: LEGOBATMAN 0x0063e260
void FUN_0063e260(void *c, void *b, void *a) {
  rtlResetEx(b, 1);
  if (c != NULL) {
    rtlApplySetScale(a, b, c, 0, -1, 1.0f, 0);
  }
}

// GLOBAL: LEGOBATMAN 0x00851479
extern const char g_str00851479[];

// FUNCTION: LEGOBATMAN 0x0063e2a0
const char *FUN_0063e2a0(void) { return g_str00851479; }

// FUNCTION: LEGOBATMAN 0x0063e2b0
char *rtlGetEnvSceneName(void) { return g_unk00960894->config_file; }

// FUNCTION: LEGOBATMAN 0x0063e2c0
void *FUN_0063e2c0(void) { return g_unk00960894->rtl_set; }

// from saga-pc legoapi/lighting.cpp
// FUNCTION: LEGOBATMAN 0x0063e2d0
void SetZeroLights(void) {
  NUVEC black = {0, 0, 0};
  ZeroLightSetupPrivate(&LightingUnitDirection, &black, &LightingUnitDirection,
                        &black, &LightingUnitDirection, &black);
  LightingSetAmbientLight(&APIObjectZeroMomentumPC);
}

void NuLightSpotFadeSet(u32 fade);

// GLOBAL: LEGOBATMAN 0x0094c09c
extern i32 g_shadowMethod;

// GLOBAL: LEGOBATMAN 0x0094c0a4
extern u8 g_shadowsEnabled;

struct nulight_s;

// GLOBAL: LEGOBATMAN 0x00ad0bcc
static nulight_s *PCShadowCurrentLight = 0;

void NuSpecialAddShadowLight(nulight_s *light);

struct ShadowLightView {
  char pad0[4];
  char flag;
};
struct ShadowModeView {
  char pad0[0xd4];
  int mode;
};
struct ShadowObjView {
  char pad0[0x12c];
  ShadowModeView *info;
};

extern void *Player[];
struct Unk63f480Player {
  char pad0[0x1fc];
  u32 flags;
  char pad200[0x7fc - 0x200];
  nuvec_s pos;
  f32 f808;
};
extern nuvec_s nuvec_zero;
extern "C" void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);

extern i32 SetUnk0095e230(i32 value);
void FUN_0058c440(char *obj);
struct Unk2ec {
  int d[0xbb];
};
// FUNCTION: LEGOBATMAN 0x0063e330
void FUN_0063e330(void *c, f32 f, void *a, void *buf) {
  Unk2ec local;
  if (buf == NULL) {
    buf = &local;
  }
  memset(buf, 0, 0x2ec);
  rtlResetEx(buf, 1);
  SetUnk0095e230(0);
  rtlApplySetScale(a, buf, c, 0, -1, f, 0);
  SetUnk0095e230(1);
  FUN_0058c440(buf);
}

struct PcShadowLightView {
  i32 f0;
  u8 pad4;
  u8 b5;
  u8 b6;
  char pad7[0x119];
  f32 mtx[16];
};
extern "C" PcShadowLightView *FUN_00735140(void);
extern "C" void NuDynamicLightSetParameterf(void *light, i32 idx, f32 v);
extern "C" void NuMtxSetOrthoBlend(f32 *mtx, f32 l, f32 r, f32 b, f32 t, f32 n,
                                   f32 f);

struct LgoWorld140 {
  char pad0[0x20c];
  void *f20c;
};
struct WorldView140 {
  char pad0[0x140];
  LgoWorld140 *p140;
  char pad144[0x5380 - 0x144];
  f32 amb[3];
  f32 scale;
};
struct LgoObj {
  char pad0[0x80];
  nuvec_s pos;
  char pad8c[0x530 - 0x8c];
  char packet[0xb0];
  nuvec_s pk_intensity[3];
  nuvec_s pk_direction[3];
  nuvec_s pk_ambient;
  char pad634[0x81c - 0x634];
  nuvec_s st_ambient;
  nuvec_s st_intensity[3];
  nuvec_s st_direction[3];
  char pad870[0x1410 - 0x870];
  u32 flags;
};
extern WorldView140 *WORLD;
extern "C" i32 FUN_00703d20(void *a, void *b, void *c, void *d);
f32 SeekValF(f32 current, f32 target, f32 rate);
extern f32 g_unk00850fac;

// FUNCTION: LEGOBATMAN 0x0063e5d0
void LightGameObject(LgoObj *object, void *set) {
  i32 index;
  rtlResetEx(object->packet, 1);
  if (WORLD->p140 != NULL && WORLD->p140->f20c != NULL) {
    if (FUN_00703d20(WORLD->p140->f20c, &object->pos, object->pk_intensity,
                     object->pk_direction) != 0) {
      object->pk_intensity[0].x *= WORLD->scale;
      object->pk_intensity[0].y *= WORLD->scale;
      object->pk_intensity[0].z *= WORLD->scale;
      object->pk_intensity[1].x *= WORLD->scale;
      object->pk_intensity[1].y *= WORLD->scale;
      object->pk_intensity[1].z *= WORLD->scale;
      object->pk_intensity[2].x *= WORLD->scale;
      object->pk_intensity[2].y *= WORLD->scale;
      object->pk_intensity[2].z *= WORLD->scale;
      object->pk_ambient.x = WORLD->amb[0];
      object->pk_ambient.y = WORLD->amb[1];
      object->pk_ambient.z = WORLD->amb[2];
    } else {
      rtlApplySetScale(set, object->packet, &object->pos, 0, -1, 1.0f, 0);
    }
  } else {
    rtlApplySetScale(set, object->packet, &object->pos, 0, -1, 1.0f, 0);
  }
  if (object->flags & 0x800) {
    object->st_ambient = object->pk_ambient;
  } else {
    object->st_ambient.x =
        SeekValF(object->st_ambient.x, object->pk_ambient.x, g_unk00850fac);
    object->st_ambient.y =
        SeekValF(object->st_ambient.y, object->pk_ambient.y, g_unk00850fac);
    object->st_ambient.z =
        SeekValF(object->st_ambient.z, object->pk_ambient.z, g_unk00850fac);
  }
  for (index = 0; index < 3; ++index) {
    if (object->flags & 0x800) {
      object->st_intensity[index] = object->pk_intensity[index];
      object->st_direction[index] = object->pk_direction[index];
    } else {
      object->st_intensity[index].x =
          SeekValF(object->st_intensity[index].x, object->pk_intensity[index].x,
                   g_unk00850fac);
      object->st_intensity[index].y =
          SeekValF(object->st_intensity[index].y, object->pk_intensity[index].y,
                   g_unk00850fac);
      object->st_intensity[index].z =
          SeekValF(object->st_intensity[index].z, object->pk_intensity[index].z,
                   g_unk00850fac);
      object->st_direction[index].x =
          SeekValF(object->st_direction[index].x, object->pk_direction[index].x,
                   g_unk00850fac);
      object->st_direction[index].y =
          SeekValF(object->st_direction[index].y, object->pk_direction[index].y,
                   g_unk00850fac);
      object->st_direction[index].z =
          SeekValF(object->st_direction[index].z, object->pk_direction[index].z,
                   g_unk00850fac);
    }
    if (object->st_direction[index].x != 0.0f ||
        object->st_direction[index].y != 0.0f ||
        object->st_direction[index].z != 0.0f) {
      NuVecNorm(&object->st_direction[index], &object->st_direction[index]);
    } else {
      object->st_direction[index] = object->pk_direction[index];
    }
  }
  object->flags &= ~0x800u;
}

struct Unk63e9b0GameChar {
  char pad0[0x13c];
  u32 f13c;
  char pad140[4];
  u32 f144;
};
struct Unk63e9b0CharData {
  char pad0[0x24];
  Unk63e9b0GameChar *game_character;
};
struct Unk63e9b0Obj {
  char pad0[0x54];
  Unk63e9b0CharData *character_data;
  char pad58[0x1fc - 0x58];
  u8 f1fc;
  char pad1fd[0x24c - 0x1fd];
  signed char f24c;
  char pad24d[0x257 - 0x24d];
  u8 dead;
  char pad258[0x5e0 - 0x258];
  nuvec_s pk_intensity[3];
  nuvec_s pk_direction[3];
  nuvec_s pk_ambient;
  char pad634[0x81c - 0x634];
  nuvec_s st_ambient;
  nuvec_s st_intensity[3];
  nuvec_s st_direction[3];
  char pad870[0x120c - 0x870];
  f32 f120c;
  char pad1210[0x1260 - 0x1210];
  f32 f1260;
  char pad1264[0x1534 - 0x1264];
  f32 f1534;
  char pad1538[0x154c - 0x1538];
  f32 f154c;
  char pad1550[0x15c6 - 0x1550];
  u8 f15c6;
  signed char f15c7;
};
struct Unk63e9b0Owner {
  Unk63e9b0Obj *owner;
};

i32 qrand(void);
unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);

// GLOBAL: LEGOBATMAN 0x00965868
extern f32 g_unk00965868;
// GLOBAL: LEGOBATMAN 0x0096586c
extern f32 g_unk0096586c;
// GLOBAL: LEGOBATMAN 0x00965870
extern f32 g_unk00965870;
// GLOBAL: LEGOBATMAN 0x00965844
extern f32 g_unk00965844;
// GLOBAL: LEGOBATMAN 0x00ad0bb4
extern f32 g_unk00ad0bb4;
// GLOBAL: LEGOBATMAN 0x00ad0bb8
extern f32 g_unk00ad0bb8;
// GLOBAL: LEGOBATMAN 0x00965840
extern i32 g_unk00965840;
// GLOBAL: LEGOBATMAN 0x00ad0bc0
extern i32 (*g_unk00ad0bc0)(Unk63e9b0Obj *);
// GLOBAL: LEGOBATMAN 0x00ad0bbc
extern f32 g_unk00ad0bbc;
// GLOBAL: LEGOBATMAN 0x00965848
extern f32 g_unk00965848;
// GLOBAL: LEGOBATMAN 0x0096584c
extern f32 g_unk0096584c;
// GLOBAL: LEGOBATMAN 0x00a96028
extern f32 g_unk00a96028;
// GLOBAL: LEGOBATMAN 0x0096583c
extern i32 g_unk0096583c;
// GLOBAL: LEGOBATMAN 0x009657e0
extern f32 g_unk009657e0;

// FUNCTION: LEGOBATMAN 0x0063e9b0
extern "C" void FUN_0063e9b0(Unk63e9b0Owner *object) {
  Unk63e9b0Obj *owner = object->owner;
  nuvec_s ambient;
  nuvec_s intensity[3];
  nuvec_s direction[3];
  f32 red;
  f32 green;
  f32 blue;
  i32 index;
  if (Cheats_CheckFlags(1) != 0) {
    SetZeroLights();
    return;
  }
  if (owner->dead != 0) {
    SetLights(&owner->pk_intensity[0], &owner->pk_direction[0],
              &owner->pk_intensity[1], &owner->pk_direction[1],
              &owner->pk_intensity[2], &owner->pk_direction[2],
              &owner->pk_ambient);
    return;
  }
  red = green = blue = 1.0f;
  ambient = owner->st_ambient;
  intensity[0] = owner->st_intensity[0];
  direction[0] = owner->st_direction[0];
  intensity[1] = owner->st_intensity[1];
  direction[1] = owner->st_direction[1];
  intensity[2] = owner->st_intensity[2];
  direction[2] = owner->st_direction[2];
  if (g_unk00965868 == 1.0f && g_unk0096586c == 1.0f && g_unk00965870 == 1.0f) {
    if (owner->f154c > 0.0f) {
      f32 flash = (f32)(owner->f154c / (f64)0.4f);
      if (owner->character_data->game_character->f144 & 0x10000000) {
        flash = (f32)(flash + 1.0);
        red = flash;
        green = flash;
        blue = flash;
      } else {
        red = (f32)(((f64)g_unk00965844 - 1.0) * flash + 1.0);
        green = (f32)(((f64)g_unk00ad0bb4 - 1.0) * flash + 1.0);
        blue = (f32)(((f64)g_unk00ad0bb8 - 1.0) * flash + 1.0);
      }
    } else if (g_unk00965840 != 0 && (owner->f1fc & 0x80) &&
               owner->f120c > 0.0f &&
               (owner->f120c >= 2.0f ||
                (f64)NuFmod(owner->f120c, 0.4f) >= (f64)0.2f)) {
      if (owner->f24c == 1) {
        red = 1.7f;
        green = 2.0f;
        blue = 1.4f;
      } else {
        red = 1.4f;
        green = 1.85f;
        blue = 2.0f;
      }
    } else if ((owner->character_data->game_character->f13c & 0x8000) &&
               !(owner->f1fc & 0x80)) {
      red = 1.4f;
      green = 1.85f;
      blue = 2.0f;
    } else if (g_unk00ad0bc0 != NULL && g_unk00ad0bc0(owner) != 0) {
      f32 flicker = qrand() < 0x8000 ? 1.0f : 0.25f;
      if (owner->character_data->game_character->f144 & 0x10000000) {
        blue = flicker + flicker;
        red = green = blue;
      } else {
        red = g_unk00ad0bbc * flicker;
        green = g_unk00965848 * flicker;
        blue = g_unk0096584c * flicker;
      }
    } else if (owner->f1260 > 0.0f) {
      i32 angle = (i32)(NuFmod(g_unk00a96028, 0.5f) * 2.0f * 65536.0);
      red = green = blue =
          (f32)(NuSinApprox(angle) * (owner->f1260 * 0.5) + 1.0);
    } else if (g_unk0096583c != 0 && (owner->f1fc & 0x80) &&
               owner->f15c7 == 1 && owner->f15c6 > 1 && owner->f154c < -0.5f) {
      f32 flash =
          (f32)((1.0 - NuSinApprox(0x4000 - (i32)(((1.0f - -owner->f154c) +
                                                   (1.0f - -owner->f154c)) *
                                                  -65536.0))) *
                0.5 * (f64)0.333f);
      red = (f32)(((f64)g_unk00965844 - 1.0) * flash + 1.0);
      green = (f32)(((f64)g_unk00ad0bb4 - 1.0) * flash + 1.0);
      blue = (f32)(((f64)g_unk00ad0bb8 - 1.0) * flash + 1.0);
    } else if (owner->f1534 > 0.0f && owner->f24c != -1) {
      u16 angle =
          (u16)(NuFmod((f32)(2.5 - owner->f1534), 0.5f) * 2.0f * 65536.0);
      red = green = blue = (f32)(NuSinApprox(angle) + 1.0);
    }
  } else {
    red = g_unk00965868;
    green = g_unk0096586c;
    blue = g_unk00965870;
    g_unk00965868 = g_unk0096586c = g_unk00965870 = 1.0f;
  }
  if (owner->character_data->game_character->f13c & 0x8000) {
    red *= g_unk009657e0;
    if (red > 2.0f) {
      red = 2.0f;
    }
    green *= g_unk009657e0;
    if (green > 2.0f) {
      green = 2.0f;
    }
    blue *= g_unk009657e0;
    if (blue > 2.0f) {
      blue = 2.0f;
    }
  }
  if (red != 1.0f) {
    ambient.x *= red;
    for (index = 0; index < 3; ++index) {
      intensity[index].x *= red;
    }
  }
  if (green != 1.0f) {
    ambient.y *= green;
    for (index = 0; index < 3; ++index) {
      intensity[index].y *= green;
    }
  }
  if (blue != 1.0f) {
    ambient.z *= blue;
    for (index = 0; index < 3; ++index) {
      intensity[index].z *= blue;
    }
  }
  ZeroLightSetupPrivate(&direction[0], &intensity[0], &direction[1],
                        &intensity[1], &direction[2], &intensity[2]);
  LightingSetAmbientLight(&ambient);
}

struct Unk63f0f0Block {
  i32 active;
  f32 f1;
  f32 f2;
  f32 f3;
  u32 f4;
  u32 f5;
};

i32 Players_AveragePos(struct nuvec_s *position,
                       struct SOCKPOSITION_s *socket_position);
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
extern "C" f32 FUN_00716f20(f32 x);
extern "C" f32 NuCameraCalcAperture(f32 focal, f32 root);
nuvec_s *NuCameraGetAxes(void);
nuvec_s *NuCameraGetAxes2(void);
void NuVecInvMtxRotateTranslate_00692400(nuvec_s *out, nuvec_s *v, nuvec_s *m);
void Unk_007149e0(Unk63f0f0Block *src);

// GLOBAL: LEGOBATMAN 0x00acb71c
extern i32 g_unk00acb71c;
// GLOBAL: LEGOBATMAN 0x00965928
extern u32 g_unk00965928;
// GLOBAL: LEGOBATMAN 0x00ad7555
extern u8 g_unk00ad7555;
// GLOBAL: LEGOBATMAN 0x00ad7556
extern u8 g_unk00ad7556;
// GLOBAL: LEGOBATMAN 0x00ad7558
extern i32 g_unk00ad7558;
// GLOBAL: LEGOBATMAN 0x009cabf4
extern i32 g_unk009cabf4;
// GLOBAL: LEGOBATMAN 0x00ad0bc8
extern i32 g_unk00ad0bc8;
// GLOBAL: LEGOBATMAN 0x00ad0bd4
extern f32 g_unk00ad0bd4;
// GLOBAL: LEGOBATMAN 0x00a97c40
extern f32 g_unk00a97c40;
// GLOBAL: LEGOBATMAN 0x009c5828
extern i32 g_unk009c5828;
// GLOBAL: LEGOBATMAN 0x029f3d60
extern f32 g_unk029f3d60;
// GLOBAL: LEGOBATMAN 0x00965924
extern f32 g_unk00965924;
// GLOBAL: LEGOBATMAN 0x00965920
extern f32 g_unk00965920;
// GLOBAL: LEGOBATMAN 0x00ad7568
extern f32 g_unk00ad7568;
// GLOBAL: LEGOBATMAN 0x00ad755c
extern f32 g_unk00ad755c;
// GLOBAL: LEGOBATMAN 0x00ad7560
extern f32 g_unk00ad7560;
// GLOBAL: LEGOBATMAN 0x00ad7510
extern nuvec_s g_unk00ad7510;

// GLOBAL: LEGOBATMAN 0x00869e68
extern f32 g_unk00869e68;
// GLOBAL: LEGOBATMAN 0x0086e14c
static const f32 g_unk0086e14c = 22.0f;
// GLOBAL: LEGOBATMAN 0x008515b0
extern f32 g_unk008515b0;
// FUNCTION: LEGOBATMAN 0x0063f0f0
void FUN_0063f0f0(void) {
  Unk63f0f0Block blk;
  nuvec_s pos;
  f32 target;
  blk.active = 0;
  if (g_unk00acb71c != 0) {
    blk.f4 = g_unk00965928;
  } else {
    blk.f4 = 1;
  }
  blk.f5 = (g_unk00acb71c == 0);
  if (g_unk00ad7555 == 0 && g_unk00ad7558 <= 0) {
    if (Players_AveragePos(&pos, 0) != 0 || g_unk009cabf4 != 0) {
      if (g_unk00ad0bc8 != 0) {
        g_unk00ad0bd4 = g_unk00a97c40;
        g_unk00ad0bc8 = 0;
      }
      target = g_unk009c5828 != 0 ? g_unk00869e68 : g_unk00a97c40;
      g_unk00ad0bd4 = (target - g_unk00ad0bd4) * 0.00390625 + g_unk00ad0bd4;
      if (g_unk00ad0bd4 > 0.0f && g_unk00ad0bd4 < g_unk0086e14c) {
        blk.f3 = NuVecDist((nuvec_s *)((char *)g_unk0095f624 + 0x11c), &pos, 0);
        blk.f2 = FUN_00716f20(g_unk029f3d60);
        blk.f1 = NuCameraCalcAperture(blk.f2, g_unk00ad0bd4);
        blk.f2 = g_unk00965924 * blk.f2;
        blk.active = 1;
        blk.f1 = g_unk00965920 * blk.f1;
      }
    }
  } else {
    g_unk00ad7558 -= 1;
    if (!(g_unk00ad7568 > 1.0f))
      return;
    if (!(g_unk008515b0 > g_unk00ad7568))
      return;
    blk.f2 = g_unk00ad755c;
    if (g_unk00ad7556 != 0) {
      NuVecInvMtxRotateTranslate_00692400(&pos, &g_unk00ad7510,
                                          NuCameraGetAxes2());
      blk.f3 = pos.z;
    } else {
      blk.f3 = g_unk00ad7560 * 10.0;
    }
    if (blk.f3 > 0.0f) {
      blk.f1 = NuCameraCalcAperture(blk.f2, g_unk00ad7568);
      blk.active = 1;
    }
  }
  if (blk.active != 0) {
    Unk_007149e0(&blk);
  }
}

// FUNCTION: LEGOBATMAN 0x0063f340
void FUN_0063f340(void) {
  PcShadowLightView *l = FUN_00735140();
  *(PcShadowLightView **)&PCShadowCurrentLight = l;
  l->b5 = 0;
  ((PcShadowLightView *)PCShadowCurrentLight)->b6 = 1;
  NuDynamicLightSetParameterf(PCShadowCurrentLight, 0, 0.85f);
  NuDynamicLightSetParameterf(PCShadowCurrentLight, 1, 3.5f);
  NuDynamicLightSetParameterf(PCShadowCurrentLight, 2, 0.4f);
  NuDynamicLightSetParameterf(PCShadowCurrentLight, 3, 0.2f);
  NuDynamicLightSetParameterf(PCShadowCurrentLight, 0xe, 0.0001f);
  NuDynamicLightSetParameterf(PCShadowCurrentLight, 0xb, 0.0001f);
  NuDynamicLightSetParameterf(PCShadowCurrentLight, 0x12, 0.0001f);
  NuDynamicLightSetParameterf(PCShadowCurrentLight, 0x10, 0.0001f);
  PcShadowLightView *p = (PcShadowLightView *)PCShadowCurrentLight;
  p->f0 = 0;
  NuMtxSetOrthoBlend(p->mtx, -60.0f, 60.0f, -60.0f, 60.0f, 0.0f, 300.0f);
}

// FUNCTION: LEGOBATMAN 0x0063f480
static i32 FUN_0063f480(nuvec_s *out, f32 *min_val) {
  *out = nuvec_zero;
  *min_val = -1.0f;
  i32 n = 0;
  for (void **pp = Player; (i32)pp < (i32)(Player + 2); pp++) {
    if (*pp != 0 && (((Unk63f480Player *)*pp)->flags & 0x80) != 0) {
      NuVecAdd(out, out, &((Unk63f480Player *)*pp)->pos);
      f32 v = (*min_val > ((Unk63f480Player *)*pp)->f808)
                  ? *min_val
                  : ((Unk63f480Player *)*pp)->f808;
      n++;
      *min_val = v;
    }
  }
  if (n > 0) {
    NuVecScale(out, out, 1.0f / (f32)n);
  }
  return n;
}

struct ShadowEditor_s {
  nuvec_s direction;      // 0x00
  f32 secondary_strength; // 0x0c
  f32 spread;             // 0x10
  f32 falloff;            // 0x14
  f32 bias;               // 0x18
  f32 softness;           // 0x1c
  f32 distance20;         // 0x20
  f32 distance24;         // 0x24
  char pad28[0x34 - 0x28];
  f32 height_offset; // 0x34
};

struct ShadowLevel_s {
  char pad0[0x64];
  u32 flags; // 0x64
  char pad68[0xd4 - 0x68];
  i32 mode; // 0xd4
};

struct ShadowArea_s {
  char pad0[0x7c];
  u32 flags; // 0x7c
};

struct ShadowWorld_s {
  char pad0[0x12c];
  ShadowLevel_s *current_level; // 0x12c
  ShadowArea_s *area;           // 0x130
  char pad134[0x5284 - 0x134];
  ShadowEditor_s *shadow_editor; // 0x5284
};

#define SHADOW_WORLD ((ShadowWorld_s *)WORLD)
#define SHADOW_LIGHT ((Unk63dc90Obj *)PCShadowCurrentLight)

struct Unk736ba0 {
  void FUN_00736ba0(void *camera, f32 *splits, i32 count);
};

f32 FUN_0068fd60(f32 value, f32 power);
extern "C" void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// GLOBAL: LEGOBATMAN 0x0096592c
extern nuvec_s g_unk0096592c;
// GLOBAL: LEGOBATMAN 0x00965938
static f32 g_unk00965938 = 5.0f;
// GLOBAL: LEGOBATMAN 0x0096593c
extern f32 g_unk0096593c;
// GLOBAL: LEGOBATMAN 0x00965940
extern f32 g_unk00965940;
// GLOBAL: LEGOBATMAN 0x00965944
extern f32 g_unk00965944;
// GLOBAL: LEGOBATMAN 0x00965948
extern f32 g_unk00965948;
// GLOBAL: LEGOBATMAN 0x0096594c
extern f32 g_unk0096594c;
// GLOBAL: LEGOBATMAN 0x00a96128
extern void *g_unk00a96128;
// GLOBAL: LEGOBATMAN 0x00ad0bd0
extern i32 g_unk00ad0bd0;

// from saga-pc legoapi/lighting.cpp SetShadowLight
// FUNCTION: LEGOBATMAN 0x0063f580
void SetShadowLight(void) {
  nuvec_s center;
  nuvec_s target;
  nuvec_s eye;
  nuvec_s direction;
  nuvec_s camera_position;
  __declspec(align(16)) NUVEC4 view_direction;
  f32 secondary_strength;
  void *camera;
  if (g_unk00acb71c != 0) {
    NUMTX *current = (NUMTX *)NuCameraGetAxes();
    center.x = (f64)current->m20 * 2.0 + current->m30;
    center.y = (f64)current->m21 * 2.0 + current->m31;
    center.z = (f64)current->m22 * 2.0 + current->m32;
    g_unk0096594c = -2.0f;
  } else {
    if (Players_AveragePos(&center, 0) == 0) {
      if (PCShadowCurrentLight != NULL) {
        ((ShadowLightView *)PCShadowCurrentLight)->flag = 0;
      }
      return;
    }
    g_unk0096594c = SHADOW_WORLD->shadow_editor->height_offset;
  }
  ((ShadowLightView *)PCShadowCurrentLight)->flag = 1;
  if (SHADOW_WORLD->shadow_editor == NULL) {
    ((ShadowLightView *)PCShadowCurrentLight)->flag = 0;
    return;
  }
  switch (SHADOW_WORLD->current_level->mode) {
  case 0:
    ((ShadowLightView *)PCShadowCurrentLight)->flag = 1;
    break;
  case 2:
    ((ShadowLightView *)PCShadowCurrentLight)->flag = 0;
    break;
  }
  target.x = center.x;
  target.y = g_unk0096594c + center.y;
  target.z = center.z;
  i32 alternate = SHADOW_WORLD != NULL && SHADOW_WORLD->area != NULL &&
                  (SHADOW_WORLD->area->flags & 0x100) != 0 &&
                  (SHADOW_WORLD->current_level->flags & 0x400) == 0;
  if (g_unk00acb71c != 0) {
    direction = SHADOW_WORLD->shadow_editor->direction;
    secondary_strength = SHADOW_WORLD->shadow_editor->secondary_strength;
    eye = center;
    eye.x -= g_unk00965948 * direction.x;
    eye.y -= g_unk00965948 * direction.y;
    eye.z -= g_unk00965948 * direction.z;
  } else if (FUN_0063f480(&direction, &secondary_strength) != 0 &&
             secondary_strength >= 0.0f) {
    NuVecAdd(&direction, &direction, &SHADOW_WORLD->shadow_editor->direction);
    NuVecNorm(&direction, &direction);
    eye = center;
    eye.x -= g_unk00965948 * direction.x;
    eye.y -= g_unk00965948 * direction.y;
    eye.z -= g_unk00965948 * direction.z;
  } else {
    eye = *(nuvec_s *)((char *)g_unk0095f624 + 0x11c);
    eye.x = (f64)eye.x - 1.2000000476837158;
    eye.y = g_unk00965944;
    eye.z = (f64)eye.z - 1.5;
  }
  if (alternate) {
    secondary_strength = 0.5f;
  }
  if (g_unk00acb71c != 0) {
    char *game_cam = (char *)g_unk0095f624;
    f32 forward_y = *(f32 *)(game_cam + 0xdc);
    f32 forward_z = *(f32 *)(game_cam + 0xe0);
    view_direction.x = *(f32 *)(game_cam + 0xd8);
    view_direction.y = forward_y;
    view_direction.z = forward_z;
    view_direction.w = 1.0f;
    camera_position = *(nuvec_s *)(game_cam + 0xe8);
    camera = g_unk00a96128;
  } else {
    NuVecSub((nuvec_s *)&view_direction,
             (nuvec_s *)((char *)g_unk0095f624 + 0x128),
             (nuvec_s *)((char *)g_unk0095f624 + 0x11c));
    camera_position = *(nuvec_s *)((char *)g_unk0095f624 + 0x11c);
    camera = g_unk00a96128;
  }
  NuVecNorm((nuvec_s *)&view_direction, (nuvec_s *)&view_direction);
  view_direction.w = 1.0f;
  f64 weight =
      1.0 < 1.0 + (f64)view_direction.y ? 1.0 : 1.0 + (f64)view_direction.y;
  NuVecDist(&camera_position, &target, 0);
  f32 weight32 = weight;
  FUN_0068fd60(weight32, g_unk00965940);
  f32 splits[3];
  if (g_unk00acb71c != 0) {
    splits[0] = *(f32 *)((char *)g_unk00a96128 + 0x4c);
    splits[1] = SHADOW_WORLD->shadow_editor->distance20;
  } else {
    splits[0] = g_unk0096593c;
    splits[1] = SHADOW_WORLD->shadow_editor->distance20;
  }
  g_unk00ad0bd0 = 1;
  f32 parameter = SHADOW_WORLD->shadow_editor->secondary_strength;
  if (alternate) {
    parameter = secondary_strength;
  }
  SHADOW_LIGHT->SetParam(0, parameter);
  SHADOW_LIGHT->SetParam(1, SHADOW_WORLD->shadow_editor->spread);
  SHADOW_LIGHT->SetParam(2, SHADOW_WORLD->shadow_editor->falloff);
  SHADOW_LIGHT->SetParam(12, SHADOW_WORLD->shadow_editor->softness);
  SHADOW_LIGHT->SetParam(9, SHADOW_WORLD->shadow_editor->bias);
  SHADOW_LIGHT->SetParam(6, g_unk00965938);
  SHADOW_LIGHT->SetParam(17, SHADOW_WORLD->shadow_editor->softness);
  SHADOW_LIGHT->SetParam(15, SHADOW_WORLD->shadow_editor->bias);
  SHADOW_LIGHT->SetParam(8, g_unk00965938);
  SHADOW_LIGHT->SetParam(19, SHADOW_WORLD->shadow_editor->distance24 <
                                     SHADOW_WORLD->shadow_editor->distance20
                                 ? SHADOW_WORLD->shadow_editor->distance24
                                 : SHADOW_WORLD->shadow_editor->distance20);
  SHADOW_LIGHT->SetParam(20, SHADOW_WORLD->shadow_editor->distance20);
  ((Light63dba0 *)PCShadowCurrentLight)
      ->SetLookAt((NUVEC *)&eye, (NUVEC *)&center, (NUVEC *)&g_unk0096592c);
  ((Unk736ba0 *)PCShadowCurrentLight)->FUN_00736ba0(camera, splits, 2);
}

#undef SHADOW_WORLD
#undef SHADOW_LIGHT

// FUNCTION: LEGOBATMAN 0x0063f540
void ShadowLightSetFlag(ShadowObjView *obj) {
  switch (obj->info->mode) {
  case 0: {
    ShadowLightView *l = (ShadowLightView *)PCShadowCurrentLight;
    if (l != NULL) {
      l->flag = 1;
    }
    break;
  }
  case 2: {
    ShadowLightView *l = (ShadowLightView *)PCShadowCurrentLight;
    if (l != NULL) {
      l->flag = 0;
    }
    break;
  }
  }
}

struct Shadow73b470View {
  void FUN_0073b470(void *p);
};
int NuSpecialSetClipping(int enabled, int state);
void NuSpecialClearShadowLights(void);
void NuSpecialClearShadowClipTestResults(void);
void NuRndrBeginScene(i32 flags);
void NuRndrEndScene(void);

// FUNCTION: LEGOBATMAN 0x0063faa0
void FUN_0063faa0(void) {
  if (g_shadowsEnabled != 0 && g_shadowMethod == 2 &&
      PCShadowCurrentLight != NULL &&
      ((ShadowLightView *)PCShadowCurrentLight)->flag != 0) {
    int old = NuSpecialSetClipping(1, 1);
    NuSpecialClearShadowLights();
    NuSpecialAddShadowLight(PCShadowCurrentLight);
    NuSpecialClearShadowClipTestResults();
    NuRndrBeginScene(1);
    ((Unk_0063dda0Obj *)PCShadowCurrentLight)->Activate(0);
    if (WORLD->p140 != NULL) {
      ((Shadow73b470View *)PCShadowCurrentLight)->FUN_0073b470(WORLD->p140);
    }
    NuSpecialSetClipping(0, old);
    NuRndrEndScene();
    NuSpecialClearShadowLights();
  }
}

// from saga legoapi/render/light/lighting.cpp
// FUNCTION: LEGOBATMAN 0x0063fb40
void EnableShadowMapRendering(i32) {
  if (g_shadowsEnabled != 0 && g_shadowMethod == 2)
    NuSpecialAddShadowLight(PCShadowCurrentLight);
}

// from saga-pc legoapi/lighting.cpp
// FUNCTION: LEGOBATMAN 0x0063fb80
extern "C" void SetSpotLightMode(void) { NuLightSpotFadeSet(0x80808080); }

// TCS layout, from saga-pc legoapi/menus/screens/store.h

i32 AddToCollection(i32);

static COLLECTID *CollectList = 0;

static i32 CollectCount = 0;

struct LightView_0063fc00 {
  char pad0[0x59];
  u8 flags;
};

struct RtlWorldView {
  char pad0[0x2af4];
  char *entries;
};
extern "C" i32 rtlFindByUserId(char *entries, u32 user_id);

// FUNCTION: LEGOBATMAN 0x0063fbc0
char *RtlFindEntryByUserId(u32 user_id) {
  char *entries = ((RtlWorldView *)WorldInfo_CurrentlyActive())->entries;
  i32 idx = rtlFindByUserId(
      ((RtlWorldView *)WorldInfo_CurrentlyActive())->entries, user_id);
  if (idx == -1) {
    return 0;
  }
  return entries + idx * 0x8c + 4;
}

// FUNCTION: LEGOBATMAN 0x0063fc00
void Light_SetBit0(LightView_0063fc00 *l, i32 on) {
  if (on) {
    l->flags |= 1;
  } else {
    l->flags &= ~1;
  }
}

struct Unk_0063fc20Vec {
  i32 x, y, z;
};
struct Unk_0063fc20Obj {
  char pad0[0x18];
  Unk_0063fc20Vec a;
  Unk_0063fc20Vec b;
};

// FUNCTION: LEGOBATMAN 0x0063fc20
void Unk_0063fc20(Unk_0063fc20Obj *o, Unk_0063fc20Vec *v) {
  o->a = *v;
  o->b = *v;
}

struct Unk_0063fc80Set {
  Unk_0063fc20Vec v[8];
  char flags[4];
  char ids[4];
  i32 count;
};
struct Unk_0063fc80Owner {
  char pad0[0x2b00];
  Unk_0063fc80Set *set;
};
struct Unk_0063fc80Src {
  char pad0[0x18];
  Unk_0063fc20Vec a;
  Unk_0063fc20Vec b;
  char pad1[0x59 - 0x30];
  u8 f59;
};

// FUNCTION: LEGOBATMAN 0x0063fc80
void FUN_0063fc80(Unk_0063fc80Owner *o, Unk_0063fc80Src *s, i32 id) {
  if (o->set) {
    for (i32 i = 0; i < o->set->count; i++) {
      if (o->set->ids[i] == id) {
        return;
      }
    }
    o->set->ids[o->set->count] = (char)id;
    o->set->v[o->set->count] = s->a;
    o->set->v[o->set->count + 4] = s->b;
    o->set->flags[o->set->count] = s->f59 & 1;
    o->set->count++;
  }
}

struct Unk63fd30Data {
  char pad0[0x68];
  i32 count;
};
struct Unk63fd30Owner {
  char pad0[0x2b00];
  char *data;
};

// FUNCTION: LEGOBATMAN 0x0063fd30
void FUN_0063fd30(Unk63fd30Owner *owner) {
  if (owner->data != 0) {
    i32 i;
    for (i = 0; i < ((Unk63fd30Data *)owner->data)->count; i++) {
      char *light = 0;
      if (owner->data[i + 0x64] != 0) {
        i32 id = owner->data[i + 0x64];
        char *entries = ((RtlWorldView *)WorldInfo_CurrentlyActive())->entries;
        i32 idx = rtlFindByUserId(
            ((RtlWorldView *)WorldInfo_CurrentlyActive())->entries, id);
        if (idx != -1) {
          light = entries + idx * 0x8c + 4;
          if (light != 0) {
            *(nuvec_s *)(light + 0x24) =
                *(nuvec_s *)(owner->data + i * 12 + 0x30);
            *(nuvec_s *)(light + 0x18) = *(nuvec_s *)(owner->data + i * 12);
            if (owner->data[i + 0x60] != 0) {
              light[0x59] |= 1;
            } else {
              light[0x59] &= ~1;
            }
          }
        }
      }
    }
    memset(owner->data, 0, 0x6c);
  }
}

// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
void FUN_0058e6f0(struct RtlUpdView *view, f32 v);

// from saga-pc legoapi/lighting.cpp LightProcessCharacters
// FUNCTION: LEGOBATMAN 0x0063fe20
void FUN_0063fe20(void *set) {
  FUN_0058e6f0((struct RtlUpdView *)set, FRAMETIME);
  GameObject_s *object = Obj;
  for (i32 i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
    if ((object->flags1fc & 1) && (object->flags1fc & 0x1000)) {
      ((LgoObj *)object)->flags |= 0x800;
      LightGameObject((LgoObj *)object, set);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0063fe90
void Unk_0063fe90(void) {}

// FUNCTION: LEGOBATMAN 0x0063fea0
void Unk_0063fea0(void) {}

i32 Collection_Got(i32 id);
struct Unk006409e0Char {
  u8 pad0[0x1c8];
  i16 s1c8;
  u8 pad1ca[0x240 - 0x1ca];
};
extern Unk006409e0Char *GCDataList;
extern i32 g_unk00ad0bf4;

static inline i32 Unk006409e0InList(i32 id) {
  if (id == -1 || g_unk00ad0bf4 == 0)
    return -1;
  return GCDataList[id].s1c8;
}

struct CHARACTERDATA_s;
extern CHARACTERDATA_s *CDataList;

// FUNCTION: LEGOBATMAN 0x00640950
i32 FUN_00640950(i32 a, u32 mask) {
  if (g_unk00ad0bf4 == 0) {
    return 0;
  }
  for (i32 i = 0; i < g_unk00ad0bf0; i++) {
    i32 id = *(i16 *)((char *)g_unk00ad0bf4 + i * 0x1c);
    if (a == -1 || *((i8 *)GCDataList + id * 0x240 + 0x22b) == a) {
      if (mask == 0 ||
          (*(u32 *)((char *)CDataList + id * 0x48 + 4) & mask) == mask) {
        if (Collection_Got(id) != 0) {
          return 1;
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006409e0
i32 FUN_006409e0(i32 id) {
  if (id > 0 && id < CHARCOUNT && Unk006409e0InList(id) != -1 &&
      Collection_Got(id) == 0) {
    if (Game_CharacterSave != 0) {
      Game_CharacterSave[id] |= 2;
      Game_CharacterSave[id] |= 1;
    }
    return 1;
  }
  return 0;
}

// from saga-pc legoapi/collection.cpp
// FUNCTION: LEGOBATMAN 0x00640a50
extern "C" void CollectAllCharacters(i32 only_story) {
  i32 i;

  for (i = 0; i < CollectCount; i++) {
    if (only_story == 0 || CollectList[i].type == 1) {
      AddToCollection(CollectList[i].id);
    }
  }
}

struct Unk640aa0List {
  char *entries;
  char pad4[2];
  u16 count;
};

// FUNCTION: LEGOBATMAN 0x00640aa0
i32 FUN_00640aa0(Unk640aa0List *list, u32 mask, u32 value, i16 *out, i32 *first,
                 i32 *second) {
  i32 n = 0;
  if (first != NULL) {
    *first = -1;
  }
  if (second != NULL) {
    *second = -1;
  }
  for (i32 i = 0; i < list->count; i++) {
    i32 id = *(i16 *)(list->entries + i * 0x1c);
    if ((*(u32 *)((char *)CDataList + id * 0x48 + 4) & mask) == value &&
        Collection_Got(id) != 0) {
      if (out != NULL) {
        out[n] = (i16)id;
      }
      n++;
      if (first != NULL) {
        if (*first == -1) {
          *first = id;
        } else if (second != NULL && *second == -1) {
          *second = id;
        }
      }
    }
  }
  if (out != NULL) {
    out[n] = -1;
  }
  return n;
}

// FUNCTION: LEGOBATMAN 0x00640b60
int DivCeil(int a, int b) {
  int q = a / b;
  if (a % b != 0)
    q++;
  return q;
}

// GLOBAL: LEGOBATMAN 0x00965954
extern f32 g_unk00965954; // icon dx
// GLOBAL: LEGOBATMAN 0x00965958
extern f32 g_unk00965958; // icon dy
// GLOBAL: LEGOBATMAN 0x00965960
extern f32 g_unk00965960; // icon size
// GLOBAL: LEGOBATMAN 0x009631a8
extern i32 g_unk009631a8; // neutral frame
// GLOBAL: LEGOBATMAN 0x009631ac
extern i32 g_unk009631ac; // green frame
// GLOBAL: LEGOBATMAN 0x009631b0
extern i32 g_unk009631b0; // blue frame
// GLOBAL: LEGOBATMAN 0x00a95ff8
extern f32 g_unk00a95ff8;
// GLOBAL: LEGOBATMAN 0x00a97d70
extern f32 g_unk00a97d70; // fade
// GLOBAL: LEGOBATMAN 0x00ab0578
extern char *g_unk00ab0578;
// GLOBAL: LEGOBATMAN 0x00ad0bfc
extern i32 g_unk00ad0bfc;
// GLOBAL: LEGOBATMAN 0x00ad0c00
extern void (*g_unk00ad0c00)(i16 *ids);

struct PC_DEVICE_BACKEND {
  f32 GetActiveAspect();
};
// GLOBAL: LEGOBATMAN 0x009d08d0
extern PC_DEVICE_BACKEND g_unk009d08d0;

struct Unk00640b80Collection {
  COLLECTID *list;
  u16 columns; // 0x04
  u16 count;   // 0x06
  u8 pad8[0x14 - 0x8];
  u16 layout_count; // 0x14
};

struct APICHARACTERMODELLIST_s;
struct IconDrawName;
i32 InModelList(APICHARACTERMODELLIST_s *list, i32 id, i32 *out_index);
float NuFmod(float a, float b);
void FUN_0061f8f0(i32 id, IconDrawName *name, f32 x, f32 y, f32 z, f32 scale,
                  i32 special_index, f32 alpha_a, f32 alpha_b, i32 draw_icon,
                  nuhspecial_s *special);

// from saga-pc legoapi/collection.cpp Collection_Draw
// FUNCTION: LEGOBATMAN 0x00640b80
void Collection_Draw(Unk00640b80Collection *collection, f32 x, f32 y, f32 scale,
                     APICHARACTERMODELLIST_s *models, f32 alpha,
                     i32 hide_selected) {
  f32 dx = g_unk00965954 * scale;
  const f32 dy = g_unk00965958 * scale;
  f32 size = g_unk00965960 * scale;
  i32 saved = g_unk00ad0bfc;
  g_unk00ad0bfc = 0;
  if (collection->list == 0 || g_unk00a97d70 > 0.0f) {
    return;
  }
  const i32 count = collection->count;
  const i32 columns = collection->columns;
  if (columns <= 0 || count <= 0) {
    return;
  }
  const i32 rows = DivCeil(count, columns);
  const i32 layout_rows = DivCeil(collection->layout_count, columns);
  if (g_unk00ab0578 != 0 && g_unk00ab0578[0xc] != 0) {
    dx = (f32)(1.3333333730697632 / g_unk009d08d0.GetActiveAspect() * dx);
    size = (f32)(size * .875);
  }
  i32 found = 0;
  i32 selected_x[2];
  i32 selected_y[2];
  selected_x[0] = selected_x[1] = -1;
  selected_y[0] = selected_y[1] = -1;
  if (models != 0 && g_unk00ad0c00 != 0) {
    i16 ids[2] = {-1, -1};
    g_unk00ad0c00(ids);
    if (ids[0] != -1 || ids[1] != -1) {
      for (i32 row = 0; row < rows; ++row) {
        for (i32 col = 0; col < columns; ++col) {
          if (found != 2 && row * columns + col < count) {
            const i16 id = collection->list[row * columns + col].id;
            if (id == ids[0] || id == ids[1]) {
              selected_x[found] = col;
              selected_y[found] = row;
              ++found;
            }
          }
        }
      }
    }
  }
  if (alpha > 1.0f) {
    alpha = 1.0f;
  }
  f32 py = (f32)(y - (layout_rows - 1) * dy * .5);
  const f32 first_x = (f32)(x - (columns - 1) * dx * .5);
  for (i32 row = 0; row < rows; ++row, py += dy) {
    f32 px = first_x;
    for (i32 col = 0; col < columns; ++col, px += dx) {
      const i32 index = row * columns + col;
      if (index < count) {
        COLLECTID *item = &collection->list[index];
        i32 id = item->id;
        item->grid_x = px;
        item->grid_y = py;
        if (!(alpha <= 0.0f)) {
          i32 frame = g_unk009631a8;
          f32 opacity = 1.0f;
          i32 model_index;
          if (models != 0 && InModelList(models, id, &model_index) != 0) {
            if (hide_selected != 0) {
              continue;
            }
            i32 other_model = 0;
            if (model_index == 0) {
              frame = g_unk009631b0;
            } else if (model_index == 1) {
              frame = g_unk009631ac;
            } else {
              other_model = 1;
            }
            if (other_model != 0) {
              opacity = .25f;
            } else {
              opacity =
                  (f32)(NuSinApprox((i32)(g_unk00a95ff8 * 65536.0)) * .125 +
                        .375);
            }
          }
          if (Collection_Got(id) == 0 || saved != 0) {
            opacity = (f32)(opacity * .25);
            id = -1;
          }
          opacity *= alpha;
          if (opacity > 0.0f) {
            u32 neighbours = 0;
            for (i32 i = 0; i < 2; ++i) {
              if (selected_x[i] != -1 && selected_y[i] != -1) {
                if (col == selected_x[i] &&
                    (row == selected_y[i] - 1 || row == selected_y[i] + 1)) {
                  neighbours |= 1;
                } else if (row == selected_y[i] && (col == selected_x[i] - 1 ||
                                                    col == selected_x[i] + 1)) {
                  neighbours |= 1;
                } else if ((col == selected_x[i] - 1 &&
                            row == selected_y[i] - 1) ||
                           (col == selected_x[i] - 1 &&
                            row == selected_y[i] + 1) ||
                           (col == selected_x[i] + 1 &&
                            row == selected_y[i] - 1) ||
                           (col == selected_x[i] + 1 &&
                            row == selected_y[i] + 1)) {
                  neighbours |= 2;
                } else if (col == selected_x[i] && (row == selected_y[i] - 2 ||
                                                    row == selected_y[i] + 2)) {
                  neighbours |= 4;
                } else if (row == selected_y[i] && (col == selected_x[i] - 2 ||
                                                    col == selected_x[i] + 2)) {
                  neighbours |= 4;
                }
              }
            }
            if ((neighbours & 1) != 0) {
              opacity = (f32)(opacity * .3330000042915344);
            } else if ((neighbours & 2) != 0) {
              opacity = (f32)(opacity * .5);
            } else if ((neighbours & 4) != 0) {
              opacity = (f32)(opacity * .6660000085830688);
            }
            if ((item->can_buy & 1) == 0 ||
                !(NuFmod(g_unk00a95ff8, .25f) < 0.125f)) {
              FUN_0061f8f0(id, 0, px, py, .002f, size, frame, opacity, opacity,
                           1, 0);
            }
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00641800
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00641820
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x00641850
static i32 NuASin(f32 sin);

extern "C" void rtlDynamicFree(i32 id);

i32 NuFileExists(char *name);
void *rtlLoadSet(char *file, variptr_u *buffer, variptr_u buffer_end);
void *edrtlBurnoutLoad(char *file, variptr_u *buffer, variptr_u buffer_end);

// FUNCTION: LEGOBATMAN 0x0063e3b0
void LoadLights(WORLDINFO_s *world, char *path) {
  char filename[256];
  sprintf(filename, "%s.rtl", path);
  if (NuFileExists(filename)) {
    world->rtl_set = rtlLoadSet(filename, &world->buf104, world->bufEnd108);
  } else {
    world->rtl_set =
        rtlLoadSet("levels\\default.rtl", &world->buf104, world->bufEnd108);
  }
  sprintf(filename, "%s.bur", path);
  world->burnset = edrtlBurnoutLoad(filename, &world->buf104, world->bufEnd108);
}

i32 rtlDynamicAlloc(void);
i32 rtlDynamicSetType(i32 id, i32 type);
i32 rtlDynamicEnable(i32 id, i32 enabled);

// FUNCTION: LEGOBATMAN 0x0063e470
void InitGameObjectLights(void) {
  for (i32 i = 0; i < 64; ++i) {
    Obj[i].dynamic_light_id = -1;
    for (i32 j = 0; j < 2; j++) {
      if (Obj[i].lights[j].light != 0) {
        NuDynamicLight::destroy(Obj[i].lights[j].light);
        Obj[i].lights[j].light = 0;
      }
    }
  }
  GameObject_s *object = Obj;
  for (i32 i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
    if ((object->flags1fc & 1) && (object->flags1fc & 0x1000)) {
      object->dynamic_light_id = rtlDynamicAlloc();
      if (object->dynamic_light_id != -1) {
        rtlDynamicSetType(object->dynamic_light_id, 2);
        rtlDynamicEnable(object->dynamic_light_id, 0);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0063e540
void FreeGameObjectLights() {
  i32 i = 0;
  GameObject_s *object = Obj;
  for (; i < HIGHGAMEOBJECT; ++i, ++object) {
    if ((object->flags1fc & 1) && (object->flags1fc & 0x1000)) {
      if (object->dynamic_light_id != -1) {
        rtlDynamicFree(object->dynamic_light_id);
        object->dynamic_light_id = -1;
      }
      for (i32 j = 0; j < 2; j++) {
        if (object->lights[j].light != 0) {
          NuDynamicLight::destroy(object->lights[j].light);
          object->lights[j].light = 0;
        }
      }
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00ad0c18
extern nuhspecial_s snake_hspecials[3];
struct SnakeSegment_s {
  NUVEC position;
  f32 ground_height; // 0x0c
  i32 yaw;           // 0x10
  i32 pitch;         // 0x14
};

struct SnakeBody_s {
  SnakeSegment_s segments[11];
  f32 scale;         // 0x108
  u16 segment_count; // 0x10c
  u16 flags;         // 0x10e
};

struct SnakeObject_s {
  u8 pad0[0x19c];
  NUVEC lower_position; // 0x19c
  u8 pad1a8[0x246 - 0x1a8];
  u16 movement_angle; // 0x246
  u8 pad248[0x530 - 0x248];
  u8 lighting_packet[0x152c - 0x530]; // 0x530
  f32 collision_scale;                // 0x152c
  u8 pad1530[0x15f0 - 0x1530];
  SnakeBody_s *snake_body; // 0x15f0
};

// GLOBAL: LEGOBATMAN 0x00ad0c40
extern SnakeBody_s snakebodies[4];
// GLOBAL: LEGOBATMAN 0x00966538
static f32 SnakeBodyDefaultScale = 1.0f;

struct CHARACTERDATA_s {
  u32 pad0;
  u32 flags; // 0x04
  u32 pad8[(0x48 - 8) / 4];
};

struct Unk00acb82c {
  u8 pad0[0x1c8];
  i16 s1c8; // 0x1c8
  u8 pad1ca[0x240 - 0x1ca];
};

i32 AreaFromMiniKitID(i32 minikitId);

// GLOBAL: LEGOBATMAN 0x00acb81c
extern CHARACTERDATA_s *CDataList;
// GLOBAL: LEGOBATMAN 0x00aca594
extern AREASAVE_s *Game_AreaSave;
// GLOBAL: LEGOBATMAN 0x00acb830
extern u8 *Game_CharacterSave;
// GLOBAL: LEGOBATMAN 0x00ad0bf4
extern i32 g_unk00ad0bf4;
// GLOBAL: LEGOBATMAN 0x00acb82c
extern Unk00acb82c *g_unk00acb82c;

static inline i32 Unk_InList(i32 id) {
  if (id == -1 || g_unk00ad0bf4 == 0)
    return -1;
  return g_unk00acb82c[id].s1c8;
}

// FUNCTION: LEGOBATMAN 0x006408d0
i32 Collection_Got(i32 id) {
  i32 result;
  i32 area;
  if ((CDataList[id].flags & 0x4000000) &&
      (area = AreaFromMiniKitID(id)) != -1) {
    if (Game_AreaSave == 0 || Game_AreaSave[area].minikit_complete == 0)
      return 0;
    result = 2;
  } else {
    if (Game_CharacterSave != 0 && (Game_CharacterSave[id] & 1) == 0)
      return 0;
    result = 1;
  }
  if (Unk_InList(id) == -1)
    return 0;
  return result;
}

// FUNCTION: LEGOBATMAN 0x006419d0
void InitSnakes(WORLDINFO_s *world) {
  memset(snakebodies, 0, sizeof(snakebodies));
  NuSpecialFind(world->scn140, &snake_hspecials[0], "Snake_bit_1", 1);
  NuSpecialFind(world->scn140, &snake_hspecials[1], "Snake_bit_2", 1);
  NuSpecialFind(world->scn140, &snake_hspecials[2], "Snake_bit_3", 1);
}

// from saga-pc legoapi/snake.cpp CreateSnakeBody
// FUNCTION: LEGOBATMAN 0x00641a40
SnakeBody_s *FUN_00641a40(SnakeObject_s *object, i32 segment_count) {
  for (i32 slot = 0; slot < 4; slot++) {
    SnakeBody_s *body = &snakebodies[slot];
    if ((body->flags & 1) == 0) {
      object->snake_body = body;
      body->scale = SnakeBodyDefaultScale;
      body->flags |= 1;
      body->segment_count = (u16)segment_count;
      for (i32 index = 0; index < body->segment_count; index++) {
        body->segments[index].yaw = object->movement_angle;
        body->segments[index].pitch = 0;
        body->segments[index].ground_height = 1000000000.0f;
      }
      return body;
    }
  }
  return NULL;
}

i32 edppLoadPage(char *path, i32 a, nugscn_s *scene);
void *InitGameDebris(variptr_u *buffer, variptr_u *buffer_end, i32 count,
                     i32 flags, char **debris_name, i32 page);

struct LightingWorld_s {
  char pad0[0x152c];
  f32 f152c;
  char pad1[0x15f0 - 0x1530];
  void *p15f0;
};

// FUNCTION: LEGOBATMAN 0x00641ad0
void LightingWorldFreeBuf(LightingWorld_s *w) {
  if (w != 0 && w->p15f0 != 0) {
    memset(w->p15f0, 0, 0x110);
    w->p15f0 = 0;
  }
}

// GLOBAL: LEGOBATMAN 0x00966530
extern f32 g_unk00966530;
i32 NuAngAdd(i32 a, i32 b);
void FUN_006921e0(NUMTX *m, i32 *a);
void NuMtxPreScale(NUMTX *m, NUVEC *s);
i32 NuSpecialExistsFn(nuhspecial_s *sp);
i32 NuSpecialDrawAt(nuhspecial_s *sp, NUMTX *mtx);

struct GameObject_s;
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 angle);
u16 SeekRot(u16 current, u16 target, f32 rate);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);

// GLOBAL: LEGOBATMAN 0x00966524
extern f32 g_unk00966524;
// GLOBAL: LEGOBATMAN 0x00966528
extern f32 g_unk00966528;
// GLOBAL: LEGOBATMAN 0x0096652c
extern f32 g_unk0096652c;
// GLOBAL: LEGOBATMAN 0x009ca98c
extern f32 g_unk009ca98c;

// from saga-pc legoapi/snake.cpp UpdateSnakeBody
// FUNCTION: LEGOBATMAN 0x00641b00
void UpdateSnakeBody(SnakeObject_s *object) {
  NUVEC position;
  NUVEC offset;
  i32 index;
  f32 ground;
  f32 shadow;
  f32 length;
  if (object == NULL || object->snake_body == NULL) {
    return;
  }
  object->collision_scale = object->snake_body->scale;
  position = object->lower_position;
  position.y += object->snake_body->scale * g_unk00966528;
  for (index = 0; index < object->snake_body->segment_count; ++index) {
    object->snake_body->segments[index].position = position;
    object->snake_body->segments[index].yaw =
        SeekRot((u16)object->snake_body->segments[index].yaw,
                index != 0 ? object->snake_body->segments[index - 1].yaw
                           : object->movement_angle,
                g_unk0096652c);
    object->snake_body->segments[index].pitch = 0;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = -(object->snake_body->scale * g_unk00966524);
    NuVecRotateY(&offset, &offset, object->snake_body->segments[index].yaw);
    NuVecAdd(&position, &object->snake_body->segments[index].position, &offset);
    shadow = GameShadow(NULL, &position, g_unk009ca98c, 0x1f);
    ground = shadow == 2000000.0f
                 ? object->snake_body->segments[index].position.y
                 : shadow;
    if (object->snake_body->segments[index].ground_height == 1000000000.0f) {
      object->snake_body->segments[index].ground_height = ground;
    } else {
      object->snake_body->segments[index].ground_height = SeekValF(
          object->snake_body->segments[index].ground_height, ground, 10.0f);
    }
    if (object->snake_body->segments[index].ground_height != 2000000.0f) {
      position.y = object->snake_body->segments[index].ground_height;
      length = NuVecDist(
          &position, &object->snake_body->segments[index].position, &offset);
      NuVecScale(&offset, &offset,
                 object->snake_body->scale * g_unk00966524 / length);
      NuVecAdd(&position, &object->snake_body->segments[index].position,
               &offset);
      object->snake_body->segments[index].pitch =
          (i16)NuASin(-offset.y / (object->snake_body->scale * g_unk00966524));
    }
  }
}

static __forceinline void SnakeMtxSetRotationXY(NUMTX *m, i32 pitch, i32 yaw) {
  i32 ang[3];
  ang[0] = pitch;
  ang[1] = yaw;
  FUN_006921e0(m, ang);
}

// FUNCTION: LEGOBATMAN 0x00641da0
void FUN_00641da0(SnakeObject_s *object) {
  i32 segment_index;
  i32 special_index;
  NUVEC scale;
  NUMTX matrix;
  if (object == NULL || object->snake_body == NULL) {
    return;
  }
  for (segment_index = 0; segment_index < object->snake_body->segment_count;
       ++segment_index) {
    object->collision_scale = object->snake_body->scale;
    SnakeMtxSetRotationXY(
        &matrix, object->snake_body->segments[segment_index].pitch,
        NuAngAdd(object->snake_body->segments[segment_index].yaw, 0x8000));
    if (object->snake_body->scale != 1.0f) {
      scale.z = object->snake_body->scale;
      scale.y = scale.z;
      scale.x = scale.y;
      NuMtxPreScale(&matrix, &scale);
    }
    matrix.m30 =
        object->snake_body->segments[segment_index].position.x + matrix.m30;
    matrix.m31 = object->snake_body->scale * g_unk00966530 +
                 object->snake_body->segments[segment_index].position.y +
                 matrix.m31;
    matrix.m32 =
        object->snake_body->segments[segment_index].position.z + matrix.m32;
    special_index = segment_index == object->snake_body->segment_count - 1
                        ? 2
                        : segment_index % 2;
    if (NuSpecialExistsFn(&snake_hspecials[special_index])) {
      NuSpecialDrawAt(&snake_hspecials[special_index], &matrix);
    }
  }
}

struct PART_s;

struct SnakeAddPart_s {
  NUMTX *matrix; // 0x00
  i32 pad04;
  NUVEC *velocity; // 0x08
  i32 pad0c[2];
  f32 start_radius; // 0x14
  f32 end_radius;   // 0x18
  f32 gravity;      // 0x1c
  i32 pad20;
  nuhspecial_s *special; // 0x24
  i32 pad28;
  u32 flags; // 0x2c
  i32 pad30[3];
  void (*impact_fn)(PART_s *); // 0x3c
  i32 pad40[4];
  void (*stop_fn)(PART_s *); // 0x50
  i32 pad54;
  void (*draw_fn)(PART_s *); // 0x58
  i32 pad5c[16];
  f32 time_step; // 0x9c
  i32 padA0;
  void *lighting_data; // 0xa4
  i32 padA8[12];
};

extern "C" void g_unk005f7cc0(PART_s *part);
extern "C" void FUN_005f7d00(PART_s *part);
void FUN_005f7bb0(PART_s *part);
void SetKillPartMom(NUVEC *momentum);
PART_s *AddPart(SnakeAddPart_s *params);
// GLOBAL: LEGOBATMAN 0x0095e070
extern SnakeAddPart_s Default_ADDPART;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 g_unk00a95fe0;
// GLOBAL: LEGOBATMAN 0x00966534
extern f32 g_unk00966534;

// from saga-pc legoapi/snake.cpp BlowUpSnakeBody
// FUNCTION: LEGOBATMAN 0x00641f00
void BlowUpSnakeBody(SnakeObject_s *object) {
  i32 index;
  NUMTX matrix;
  NUVEC scale;
  NUVEC momentum;
  SnakeAddPart_s params;
  if (object == NULL || object->snake_body == NULL) {
    return;
  }
  for (index = 0; index < object->snake_body->segment_count; ++index) {
    SnakeMtxSetRotationXY(
        &matrix, object->snake_body->segments[index].pitch,
        NuAngAdd(object->snake_body->segments[index].yaw, 0x8000));
    if (object->snake_body->scale != 1.0f) {
      scale.x = scale.y = scale.z = object->snake_body->scale;
      NuMtxPreScale(&matrix, &scale);
    }
    matrix.m30 = matrix.m30 + object->snake_body->segments[index].position.x;
    matrix.m31 = (object->snake_body->scale * g_unk00966530) +
                 object->snake_body->segments[index].position.y + matrix.m31;
    matrix.m32 = object->snake_body->segments[index].position.z + matrix.m32;
    i32 special_index =
        index == object->snake_body->segment_count - 1 ? 2 : index % 2;
    nuhspecial_s *special = &snake_hspecials[special_index];
    if (NuSpecialExistsFn(special)) {
      SetKillPartMom(&momentum);
      momentum.y += g_unk00966534;
      params = Default_ADDPART;
      params.matrix = &matrix;
      params.velocity = &momentum;
      params.start_radius = 0.1f;
      params.end_radius = 0.1f;
      params.gravity = -5.0f;
      params.special = special;
      params.time_step = g_unk00a95fe0;
      params.lighting_data = &object->lighting_packet;
      params.flags = 0x90;
      params.stop_fn = g_unk005f7cc0;
      params.draw_fn = FUN_005f7d00;
      params.impact_fn = FUN_005f7bb0;
      AddPart(&params);
    }
  }
  if (object->snake_body != NULL) {
    memset(object->snake_body, 0, sizeof(*object->snake_body));
    object->snake_body = NULL;
  }
}

// from saga-pc legoapi/snake.cpp SnakeBeenHit
// FUNCTION: LEGOBATMAN 0x00642150
void SnakeBeenHit(SnakeObject_s *object) {
  i32 i;
  NUMTX matrix;
  NUVEC scale;
  NUVEC momentum;
  SnakeAddPart_s params;
  if (object == NULL || object->snake_body == NULL ||
      object->snake_body->segment_count <= 2) {
    return;
  }
  for (i = 0; i < 2; ++i) {
    i32 index = object->snake_body->segment_count - i - 1;
    SnakeMtxSetRotationXY(
        &matrix, object->snake_body->segments[index].pitch,
        NuAngAdd(object->snake_body->segments[index].yaw, 0x8000));
    if (object->snake_body->scale != 1.0f) {
      scale.x = scale.y = scale.z = object->snake_body->scale;
      NuMtxPreScale(&matrix, &scale);
    }
    matrix.m30 += object->snake_body->segments[index].position.x;
    matrix.m31 += object->snake_body->segments[index].position.y +
                  object->snake_body->scale * g_unk00966530;
    matrix.m32 += object->snake_body->segments[index].position.z;
    i32 special_index =
        index == object->snake_body->segment_count - 1 ? 2 : index % 2;
    nuhspecial_s *special = &snake_hspecials[special_index];
    if (NuSpecialExistsFn(special)) {
      SetKillPartMom(&momentum);
      momentum.y += g_unk00966534;
      params = Default_ADDPART;
      params.matrix = &matrix;
      params.velocity = &momentum;
      params.start_radius = 0.1f;
      params.end_radius = 0.1f;
      params.gravity = -5.0f;
      params.special = special;
      params.time_step = g_unk00a95fe0;
      params.lighting_data = &object->lighting_packet;
      params.flags = 0x90;
      params.stop_fn = g_unk005f7cc0;
      params.draw_fn = FUN_005f7d00;
      params.impact_fn = FUN_005f7bb0;
      AddPart(&params);
    }
  }
  object->snake_body->segment_count -= 2;
}

// FUNCTION: LEGOBATMAN 0x006423a0
void Particles_Load(WORLDINFO_s *world, char **debris_name, i32 count,
                    i32 flags) {
  char path[0x100];

  world->page_pp = -1;
  sprintf(path, "%s.ptl", world->config_file);
  if (NuFileExists(path) != 0) {
    world->page_pp = edppLoadPage(path, 1, world->scn140);
  }

  world->p138 = InitGameDebris(&world->buf104, &world->bufEnd108, count, flags,
                               debris_name, world->page_pp);
}

extern "C" void PlatOnOff(i32 index, i32 enabled);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 flags);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void PlayGruntSfx(GameObject_s *object);

// The carried object's view of the +0x9bc pointer.
struct SUPERCARRYOBJ_s {
  u32 pad0[0x58 / 4];
  nuvec_s pos; // 0x58
  u32 pad64[(0xa0 - 0x64) / 4];
  u32 flags; // 0xa0
  u32 pada4[(0x10c - 0xa4) / 4];
  u16 pad10c;
  i16 platform; // 0x10e
  u32 pad110[(0x120 - 0x110) / 4];
  u16 pad120;
  u16 flags122; // 0x122
};

#define SUPERCARRY_OBJ(o) ((SUPERCARRYOBJ_s *)(o)->techno)

void edppClearPage(i8);

void edppStopPage(i8);

extern i32 DEBPAGE_AREA;

// from saga-pc legoapi/particles.cpp
// FUNCTION: LEGOBATMAN 0x00642460
void Particles_LoadAreaPage(char *path) {
  DEBPAGE_AREA = -1;
  if (NuFileExists(path) != 0) {
    DEBPAGE_AREA = edppLoadPage(path, 1, 0);
  }
}

// from saga-pc legoapi/particles.cpp
// FUNCTION: LEGOBATMAN 0x00642490
void Particles_DumpAreaPage() {
  if (DEBPAGE_AREA != -1) {
    edppStopPage((i8)(DEBPAGE_AREA));
    edppClearPage((i8)(DEBPAGE_AREA));
    DEBPAGE_AREA = -1;
  }
}

extern "C" i32 LookupDebrisEffectPageOnly(char *name, char page);
extern "C" void DebrisStatusAlwaysOn(i32 *handle);
extern "C" void DebrisStatusAlwaysOff(i32 *handle);
struct WORLDINFO_s *WorldInfo_CurrentlyActive(void);
struct UnkWorldPage {
  char pad0[0x2adc];
  u8 page; // 0x2adc
};

struct UnkWorldPage2 {
  char pad0[0x2adc];
  u8 page;
  char pad1[7];
  i32 startPage;
};
extern i32 g_unk009665ec;
void FUN_005818d0(i32 v);
void SetUnk00a28cd0(i32 v);
extern "C" void edanimStartPage(i32 page);

// FUNCTION: LEGOBATMAN 0x006424c0
void FUN_006424c0(UnkWorldPage2 *w) {
  if (g_unk009665ec != -1) {
    FUN_005818d0(g_unk009665ec);
  }
  if (*(i32 *)&w->page != -1) {
    FUN_005818d0(w->page);
  }
  SetUnk00a28cd0(1);
  if (w->startPage >= 0) {
    edanimStartPage(w->startPage);
  }
}

extern "C" void edanimStopPage(i32 page);
void FUN_005819e0(i8 page);
void DebFreeAllCreatedEffects(void);
extern i32 g_unk009665e8;
extern i32 g_unk009665e4;

// FUNCTION: LEGOBATMAN 0x00642510
void FUN_00642510(UnkWorldPage2 *w) {
  if (w->startPage != -1) {
    edanimStopPage(w->startPage);
  }
  if (*(i32 *)&w->page != -1) {
    FUN_005819e0(w->page);
  }
  if (g_unk009665e8 != -1) {
    FUN_005819e0(g_unk009665e8);
  }
  if (g_unk009665e4 != -1) {
    FUN_005819e0(g_unk009665e4);
  }
  if (g_unk009665ec != -1) {
    FUN_005819e0(g_unk009665ec);
  }
  DebFreeAllCreatedEffects();
}

// FUNCTION: LEGOBATMAN 0x00642590
void Particles_SetDebrisAlwaysOn(char *name, i32 on) {
  i32 handle = LookupDebrisEffectPageOnly(
      name, ((UnkWorldPage *)WorldInfo_CurrentlyActive())->page);
  if (handle != -1) {
    if (on != 0)
      DebrisStatusAlwaysOn(&handle);
    else
      DebrisStatusAlwaysOff(&handle);
  }
}

struct Unk6425e0Cam {
  char pad0[0x110];
  f32 f110, f114, f118;
  u32 v[3];
};
struct Unk6425e0Fx {
  char pad0[8];
  i32 (*effects)[5];
};
struct Unk6425e0P138 {
  char pad0[8];
  i32 *effects;
};
struct Unk6425e0Obj {
  char pad0[0x12c];
  struct {
    char pad0[0x64];
    u32 flags;
  } *p12c;
  char pad1[8];
  Unk6425e0P138 *p138;
};
extern Unk6425e0Cam *GameCam;
extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, f32 *pos,
                                                  i32 count, f32 time, i32 a,
                                                  i32 b, i32 c);

// FUNCTION: LEGOBATMAN 0x006425e0
void FUN_006425e0(Unk6425e0Obj *o, i32 i) {
  if (o->p12c->flags & 0x4000) {
    f32 t[3];
    ((u32 *)t)[0] = GameCam->v[0];
    ((u32 *)t)[1] = GameCam->v[1];
    ((u32 *)t)[2] = GameCam->v[2];
    t[0] = GameCam->f110 * 2.0 + t[0];
    t[1] = GameCam->f114 * 2.0 + t[1];
    t[2] = GameCam->f118 * 2.0 + t[2];
    AddVariableShotDebrisEffectTimed1(o->p138->effects[i * 5], t, 0x3c,
                                      FRAMETIME, 0, 0, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x006445b0
void SuperCarry_PickUpBlowUp(GameObject_s *obj) {
  SUPERCARRY_OBJ(obj)->flags122 |= 1;
  SUPERCARRY_OBJ(obj)->flags |= 0x20000000;
  *(u32 *)((u8 *)obj + 0x9e4) &= ~0x20000000;
  SUPERCARRY_OBJ(obj)->flags &= ~0x800000;
  SUPERCARRY_OBJ(obj)->flags &= ~0x4000;
  PlatOnOff(SUPERCARRY_OBJ(obj)->platform, 0);
  NewBuzzFrames(obj->p112c->pad0, 1, 0);
  GameAudio_PlaySfx(0x92, &SUPERCARRY_OBJ(obj)->pos, 0, 0);
  PlayGruntSfx(obj);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_lighting_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
  v[2] = NuFabs(a);
  v[5] = NuFsign(a);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_00641850(f32 a) { return NuASin(a); }

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_0063db80(f32 *v) { NuVec4NormInline(v, v + 4); }

struct Unk644650Gizmo {
  char pad0[0xa0];
  u32 f_a0;
};
struct Unk644650Player {
  char pad0[0x1fc];
  u32 flags;
  char pad200[0x9bc - 0x200];
  Unk644650Gizmo *gizmo;
  char pad9c0[0x9db - 0x9c0];
  i8 b9db;
};
extern i32 LEGOCONTEXT_SUPERCARRY;
extern void GizmoBlowup_SetVisibility(Unk644650Gizmo *blowup, i32 visible);

// FUNCTION: LEGOBATMAN 0x00644650
void FUN_00644650(void) {
  if (LEGOCONTEXT_SUPERCARRY != -1) {
    for (i32 i = 0; i < g_unk00ab3988; i++) {
      Unk644650Player *p = (Unk644650Player *)Player[i];
      if (p != 0 && (p->flags & 1) != 0 && (p->flags & 0x1000) != 0 &&
          p->b9db == LEGOCONTEXT_SUPERCARRY) {
        if (p->gizmo != 0) {
          p->gizmo->f_a0 &= ~0x20000000;
          p->gizmo->f_a0 &= ~0x40000000;
          p->gizmo->f_a0 |= 0x800000;
          GizmoBlowup_SetVisibility(p->gizmo, 1);
        }
        p->b9db = -1;
      }
    }
  }
}

struct SCSlot {
  u8 used;
  u8 b1;
  u8 pad2[2];
  f32 f4;
  void *p[2];
  void *blowup;
  char pad14[0xc];
};
extern SCSlot g_unk00ad1080[1];
extern i16 g_unk0096197c;
extern u16 g_unk00961980;
extern "C" f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                            f32 end_frame, i32 subtract_blend_out);
void NuMtxRotateY(numtx_s *m, i32 a);
i32 FUN_005f5350(GameObject_s *obj, void *blowup, i32 a);
struct Slot00ad1080;
Slot00ad1080 *Unk_00642ac0(void *p);
extern GameObject_s *player;
extern GameObject_s *player2;

static __inline SCSlot *SCSlot_Alloc() {
  for (i32 i = 0; i < 1; i++) {
    if (!g_unk00ad1080[i].used)
      return &g_unk00ad1080[i];
  }
  return 0;
}
u16 FUN_00642c00(GameObject_s *obj, void *a, i32 angle, void *b, void *c,
                 void *d, f32 *e);

#define OF(o, T, off) (*(T *)((char *)(o) + (off)))

// FUNCTION: LEGOBATMAN 0x00644700
void SuperCarry_Start(GameObject_s *obj, void *blowup, i32 immediate) {
  f32 f = 0.0f;
  SCSlot *s = 0;
  i32 idx = -1;
  i32 angle;
  if ((OF(OF(OF(obj, void *, 0x54), void *, 0x24), u32, 0x148) & 0x80000000) &&
      (OF(blowup, u8, 0xa8) & 4))
    return;
  OF(obj, u32, 0x9e4) &= 0xdfffffff;
  GameObject_s *other = player;
  if (other == obj)
    other = player2;
  if (!(OF(blowup, u8, 0xa8) & 2) && other &&
      OF(other, i8, 0x9db) == LEGOCONTEXT_SUPERCARRY &&
      OF(other, void *, 0x9bc) == blowup)
    return;
  if (FUN_005f5350(obj, blowup, 0))
    return;
  if (OF(blowup, u8, 0xa8) & 2) {
    s = (SCSlot *)Unk_00642ac0(blowup);
    if (s) {
      if (s->p[0]) {
        if (s->p[1])
          return;
      }
      idx = (s->p[0] == 0);
      if (idx != -1) {
        angle = OF(s->p[idx], u16, 0x9ca);
        goto have_angle;
      }
    } else {
      s = SCSlot_Alloc();
      if (s == 0)
        return;
      s->used = 1;
      s->p[0] = obj;
      s->blowup = blowup;
    }
  }
  angle = (u16)NuAtan2D(OF(blowup, f32, 0x20), OF(blowup, f32, 0x28));
have_angle:
  if (g_unk00966720) {
    u16 r = FUN_00642c00(obj, (char *)OF(blowup, void *, 0xb0) + 0x30, angle,
                         (char *)obj + 0x94c, (char *)obj + 0x958,
                         (char *)obj + 0x9ca, &f);
    if (idx == -1) {
      OF(obj, u16, 0x5a) = r - OF(obj, u16, 0x9ca);
    } else {
      OF(obj, u16, 0x5a) = -OF(s->p[idx], u16, 0x5a);
      OF(obj, u16, 0x9ca) = -OF(s->p[idx], u16, 0x9ca);
    }
  } else {
    NuMtxRotateY((numtx_s *)blowup, 0x8000 - OF(obj, u16, 0x5a));
    OF(obj, nuvec_s, 0x94c) = OF(blowup, nuvec_s, 0);
    OF(obj, nuvec_s, 0x958) = OF(blowup, nuvec_s, 0x10);
    OF(obj, nuvec_s, 0x964) = OF(blowup, nuvec_s, 0x20);
  }
  if (s) {
    if (idx != -1) {
      s->p[idx == 0] = obj;
      s->b1 = 1;
    } else {
      s->f4 = f;
    }
  }
  OF(obj, u8, 0x9db) = (u8)LEGOCONTEXT_SUPERCARRY;
  OF(obj, u32, 0x9e4) &= 0xffbfffbf;
  OF(obj, void *, 0x9bc) = blowup;
  OF(obj, u32, 0x9a8) = 0;
  OF(obj, u8, 0x9df) = 0;
  OF(blowup, u32, 0xa0) &= 0xefffffff;
  f32 *pos = (f32 *)((char *)OF(obj, void *, 0x9bc) + 0x58);
  if (immediate == 0 && g_unk0096197c != -1 &&
      OF(OF(obj, void *, 0x50), void **, 0xc)[g_unk0096197c] != 0) {
    OF(obj, u8, 0x9d9) = 0;
    OF(obj, i16, 0x9d0) = g_unk0096197c;
    f32 d =
        AnimDuration(OF(obj, i16, 0x15b0), OF(obj, i16, 0x9d0), 0.0f, 0.0f, 1);
    OF(obj, f32, 0x98c) = d;
    if (d <= 0.0f)
      OF(obj, f32, 0x98c) = 0.5f;
    OF(obj, u16, 0x5a) =
        NuAtan2D(pos[0] - OF(obj, f32, 0x80), pos[2] - OF(obj, f32, 0x88));
  } else {
    OF(obj, u8, 0x9d9) = 2;
    OF(obj, u16, 0x9d0) = g_unk00961980;
    OF(obj, f32, 0x98c) = 0.0f;
    if (immediate == 0) {
      if (!(OF(blowup, u8, 0xa8) & 2) || idx != -1)
        SuperCarry_PickUpBlowUp(obj);
    }
  }
  void *p24 = OF(OF(obj, void *, 0x54), void *, 0x24);
  if (OF(p24, u32, 0x13c) & 0x100)
    OF(obj, f32, 0x988) = OF(p24, f32, 0x108);
  else
    OF(obj, f32, 0x988) = 0.5f;
}

u16 SeekRot(u16 current, u16 target, f32 rate);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *difference);
SCSlot *SuperCarry_FindCoopCarryByObj(void *obj);

// GLOBAL: LEGOBATMAN 0x00961984
extern u16 g_unk00961984;
f32 AnimSpeedZ(void *model, i32 animation);

// STUB: LEGOBATMAN 0x00644dc0
i32 FUN_00644dc0(GameObject_s *obj, f32 speed, u16 target) {
  SCSlot *s = SuperCarry_FindCoopCarryByObj(obj);
  OF(obj, f32, 0x1440) = 0.0f;
  OF(obj, f32, 0x1448) = 0.0f;
  if (s != 0) {
    if (s->b1 != 0) {
      u32 k = (obj != s->p[0]);
      f32 half;
      f32 dist;
      nuvec_s d;
      void *other;
      if (OF(obj, u8, 0x1fc) & 0x80) {
        NuVecDist((nuvec_s *)((char *)s->p[k] + 0x80),
                  (nuvec_s *)((char *)s->p[k == 0] + 0x80), &d);
        dist = d.x;
        NuAtan2D(-d.x, -d.z);
        half = OF(OF(OF(obj, void *, 0x54), void *, 0x24), f32, 0xb0) * 0.5;
        if (!(0.0f < speed)) {
          OF(obj, f32, 0x1440) = 0.0f;
          OF(obj, f32, 0x1444) = 0.0f;
          OF(obj, f32, 0x1448) = 0.0f;
          return 0;
        }
        if (!(s->f4 + 0.12 < dist)) {
          if (s->f4 + 0.1 > dist) {
            u16 a = NuAtan2D(d.x, d.z);
            OF(obj, f32, 0x1440) = NuSinApprox(a) * half;
            OF(obj, f32, 0x1448) = NuSinApprox(a + 0x4000) * half;
            return 0;
          }
          void *c = OF(obj, void *, 0x112c);
          u16 a = OF(c, u16, 0x26);
          OF(obj, f32, 0x1440) = NuSinApprox(a) * half;
          OF(obj, f32, 0x1448) = NuSinApprox(a + 0x4000) * half;
          return 0;
        }
      } else {
        other = s->p[k == 0];
        f32 r = NuVecDist((nuvec_s *)((char *)obj + 0x80),
                          (nuvec_s *)((char *)other + 0x80), &d);
        u32 bits = *(u32 *)&r & 0x7fffffff;
        dist = *(f32 *)&bits;
        half = OF(OF(OF(obj, void *, 0x54), void *, 0x24), f32, 0xb0) * 0.5;
        if (!(s->f4 + 0.12 < dist)) {
          if (!(s->f4 + 0.1 > dist)) {
            if (OF(OF(other, void *, 0x112c), f32, 0x28) == 0.0f) {
              OF(obj, f32, 0x1440) = 0.0f;
              OF(obj, f32, 0x1444) = 0.0f;
              OF(obj, f32, 0x1448) = 0.0f;
            }
            return 0;
          }
          u16 a = NuAtan2D(d.x, d.z);
          OF(obj, f32, 0x1440) = NuSinApprox(a) * half;
          OF(obj, f32, 0x1448) = NuSinApprox(a + 0x4000) * half;
          return 0;
        }
      }
      u16 a = NuAtan2D(-d.x, -d.z);
      OF(obj, f32, 0x1440) = NuSinApprox(a) * half;
      OF(obj, f32, 0x1448) = NuSinApprox(a + 0x4000) * half;
      return 0;
    }
    OF(obj, f32, 0x1440) = 0.0f;
    OF(obj, f32, 0x1444) = 0.0f;
    OF(obj, f32, 0x1448) = 0.0f;
  }
  if (0.0f < speed) {
    u8 mode = OF(obj, u8, 0x9d9);
    f32 spd;
    f32 half = OF(OF(OF(obj, void *, 0x54), void *, 0x24), f32, 0xb0) * 0.5;
    if (mode == 3) {
      u16 idx = OF(obj, u16, 0x9d0);
      if (idx != 0xffff &&
          ((void **)OF(OF(obj, void *, 0x50), void *, 0xc))[(i16)idx] != 0) {
        spd = AnimSpeedZ(OF(obj, void *, 0x50), (i16)idx);
        if (!(0.0f < spd))
          spd = half;
      } else {
        spd = half;
      }
    } else if (mode == 6) {
      u16 idx = g_unk00961984;
      if (idx != 0 &&
          ((void **)OF(OF(obj, void *, 0x50), void *, 0xc))[(i16)idx] != 0)
        spd = AnimSpeedZ(OF(obj, void *, 0x50), (i16)idx);
      else
        spd = half;
    } else {
      spd = 0.0f;
    }
    u16 a;
    if ((OF(obj, u32, 0x9e4) & 0x400000) && OF(obj, void *, 0x9a8) != 0)
      a = target;
    else
      a = OF(obj, u16, 0x58);
    if (0.0f < spd) {
      OF(obj, f32, 0x1440) = NuSinApprox(a) * spd;
      OF(obj, f32, 0x1448) = NuSinApprox(a + 0x4000) * spd;
    }
    return 0;
  }
  if (s != 0 && s->b1 != 0 && !(OF(obj, u8, 0x1fc) & 0x80)) {
    void *o = s->p[obj == s->p[0]];
    if (OF(OF(o, void *, 0x112c), f32, 0x28) != 0.0f) {
      OF(obj, f32, 0x1440) = OF(o, f32, 0x1440);
      OF(obj, f32, 0x1444) = OF(o, f32, 0x1444);
      OF(obj, f32, 0x1448) = OF(o, f32, 0x1448);
    }
  }
  return 0;
}

// STUB: LEGOBATMAN 0x006451c0
i32 FUN_006451c0(GameObject_s *obj, i32 target) {
  u8 mode = OF(obj, u8, 0x9d9);
  i16 r;
  if (mode == 0) {
    r = OF(obj, u16, 0x58) =
        SeekRot(OF(obj, u16, 0x58), OF(obj, u16, 0x5a), 12.0f);
  } else if (mode == 5) {
    void *o = OF(obj, void *, 0x9a8);
    if (o != 0)
      OF(obj, u16, 0x5a) = NuAtan2D(OF(o, f32, 0x80) - OF(obj, f32, 0x80),
                                    OF(o, f32, 0x88) - OF(obj, f32, 0x88));
    r = OF(obj, u16, 0x58) =
        SeekRot(OF(obj, u16, 0x58), OF(obj, u16, 0x5a), 8.0f);
  } else {
    if (mode != 2 && mode != 3 && mode != 6)
      return 1;
    SCSlot *s = SuperCarry_FindCoopCarryByObj(obj);
    if (s != 0) {
      if (s->b1 == 0)
        return 1;
      u32 k = (obj != s->p[0]);
      nuvec_s d;
      NuVecDist((nuvec_s *)((char *)s->p[k] + 0x80),
                (nuvec_s *)((char *)s->p[k == 0] + 0x80), &d);
      i32 a = NuAtan2D(-d.x, -d.z);
      OF(obj, u16, 0x58) = (u16)a;
      if (OF(OF(obj, void *, 0x112c), f32, 0x28) > 0.0f)
        OF(obj, u16, 0x58) =
            TurnRot(a, target, (i32)(OF(obj, f32, 0x988) * 16384.0 * 8.0), 0);
      r = SeekRot(OF(obj, u16, 0x246), OF(obj, u16, 0x58), 10.0f);
      OF(obj, u16, 0x246) = r;
      OF(obj, u16, 0x5a) = OF(obj, u16, 0x58);
      return 0;
    }
    void *o;
    if ((OF(obj, u32, 0x9e4) & 0x400000) != 0 &&
        (o = OF(obj, void *, 0x9a8)) != 0) {
      u16 a = NuAtan2D(OF(o, f32, 0x5c) - OF(obj, f32, 0x5c),
                       OF(o, f32, 0x64) - OF(obj, f32, 0x64));
      OF(obj, u16, 0x58) = TurnRot(
          OF(obj, u16, 0x58), a, (i32)(OF(obj, f32, 0x988) * 16384.0 * 8.0), 0);
    } else {
      if (OF(OF(obj, void *, 0x112c), f32, 0x28) > 0.0f) {
        u16 cur = OF(obj, u16, 0x58);
        OF(obj, u16, 0x58) =
            TurnRot(cur, target, (i32)(OF(obj, f32, 0x988) * 16384.0 * 8.0), 0);
      }
    }
    r = SeekRot(OF(obj, u16, 0x246), OF(obj, u16, 0x58), 10.0f);
    OF(obj, u16, 0x5a) = OF(obj, u16, 0x58);
  }
  OF(obj, u16, 0x246) = r;
  return 1;
}

// GLOBAL: LEGOBATMAN 0x00864eb0
extern f32 g_unk00864eb0;
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern f32 g_unk0095fd2c[3];
// GLOBAL: LEGOBATMAN 0x008513a0
extern f64 g_unk008513a0;
// GLOBAL: LEGOBATMAN 0x00851130
extern f64 g_unk00851130;
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 angle);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);
i32 PlayerItems_DontPickUpItemType(GameObject_s *obj, void *type);

// FUNCTION: LEGOBATMAN 0x00644ab0
static char *FUN_00644ab0(GameObject_s *obj, char *w, char *p2) {
  struct {
    f32 best;
    char *found;
  } res;
  nuvec_s dv;
  nuvec_s rot;
  char *e;
  i32 i;
  res.best = g_unk00864eb0;
  NuVecRotateY(&rot, (nuvec_s *)g_unk0095fd2c, OF(obj, u16, 0x5a));
  e = OF(w, char *, 0x5230);
  i = 0;
  res.found = 0;
  if (e == 0)
    goto done;
  i32 n = OF(w, i32, 0x5228);
  if (i < n) {
    do {
      if (p2 != 0) {
        e = p2;
        i = n;
      }
      u32 fl = OF(e, u32, 0xa0);
      if ((fl & 1) == 0 && (fl & 0x800000) != 0 && (fl & 0x4000) != 0 &&
          (fl & 0x8000) != 0 && (OF(e, u16, 0xa8) & 5) != 0 &&
          (OF(e, i16, 0x10e) == -1 ||
           OF(obj, i16, 0x15b8) != OF(e, i16, 0x10e))) {
        u32 pf = OF(OF(OF(obj, void *, 0x54), void *, 0x24), u32, 0x148);
        void *it;
        if (((pf & 0x80000000) == 0 || (OF(e, u16, 0xa8) & 4) == 0) &&
            ((pf & 0x200) == 0 || (OF(obj, u32, 0x1418) & 0x400000) != 0 ||
             (it = PlayerItemType_FindFromIx(
                  OF(OF(e, char *, 0xb0), i8, 0x106))) == 0 ||
             (OF(it, u64, 0x30) & 0x200000) == 0) &&
            ((OF(e, u8, 0xa8) & 4) == 0 ||
             (it = PlayerItemType_FindFromIx(
                  OF(OF(e, char *, 0xb0), i8, 0x106))) == 0 ||
             PlayerItems_DontPickUpItemType(obj, it) == 0) &&
            !(OF(e, f32, 0x68) > OF(obj, f32, 0x194))) {
          f32 d = NuVecDistSqr((nuvec_s *)(e + 0x58),
                               (nuvec_s *)((char *)obj + 0x80), &dv);
          if (d < res.best) {
            f32 r = OF(obj, f32, 0x1dc) + OF(e, f32, 0xb4) + g_unk008513a0;
            if (d < r * r) {
              if (dv.x * rot.x + dv.z * rot.z > g_unk00851130) {
                res.best = d;
                res.found = e;
              } else if ((OF(e, u8, 0xa8) & 4) != 0) {
                f32 t = d * 2.0f;
                if (t < res.best) {
                  res.best = t;
                  res.found = e;
                }
              }
            }
          }
        }
      }
      n = OF(w, i32, 0x5228);
      i++;
      e += 0x12c;
    } while (i < n);
  }
  if (Player[0] != 0 && Player[1] != 0 &&
      ((void *)obj == Player[0] || (void *)obj == Player[1])) {
    void *o = Player[OF(obj, i8, 0x24c) == 0];
    if (OF(o, i8, 0x9db) == LEGOCONTEXT_SUPERCARRY) {
      e = OF(o, char *, 0x9bc);
      if ((OF(e, u8, 0xa8) & 2) != 0) {
        f32 d = NuVecDistSqr((nuvec_s *)(e + 0x58),
                             (nuvec_s *)((char *)obj + 0x80), &dv);
        if (d < res.best) {
          f32 r = OF(obj, f32, 0x1dc) + OF(e, f32, 0xb4) + g_unk008513a0;
          if (d < r * r && rot.z * dv.z + rot.x * dv.x > g_unk00851130) {
            res.found = e;
          }
        }
      }
    }
  }
done:
  return res.found;
}

// Keeps FUN_00644ab0 alive and static until its callers (0x00645f20 ..
// 0x00646d80) are in this file.
char *Unk_InlineUser_00644ab0(GameObject_s *obj, char *w, char *p) {
  char *a = FUN_00644ab0(obj, w, 0);
  char *b = FUN_00644ab0(obj, w, p);
  return a ? a : b;
}
