// gameapi/unk_005f8a40.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005f8a20
static f32 NuFabs(f32 f);

// FUNCTION: LEGOBATMAN 0x005f8a40
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005f8ae0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005f8af0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005f8a40(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_005f8a40(f32 *v, f32 a, i32 i) { v[2] = NuFabs(a); }

// from saga-pc legoapi/surfaces.cpp
// FUNCTION: LEGOBATMAN 0x005f8b10
void SurfaceMaskOn(u32 *surface_mask) { *surface_mask = 0x20; }

struct SurfaceInfo005f8fb0 {
  u32 flags;
  char pad[0x18];
};
extern SurfaceInfo005f8fb0 g_surfaceInfo005f8fb0[];

struct Obj005f8fb0 {
  char pad0[0x84];
  f32 a;
  char pad1[0x220 - 0x88];
  f32 b;
  char pad2[0x24f - 0x224];
  char surface;
};

// FUNCTION: LEGOBATMAN 0x005f8b20
void FUN_005f8b20(int *p) { *p = 0; }

struct WorldOffsetInner {
  char pad0[0xe0];
  f32 off_x;
  f32 off_z;
};
struct WorldOffsetView {
  char pad0[0x12c];
  WorldOffsetInner *inner;
  char pad1[0x5304 - 0x130];
  i32 enabled;
};
WorldOffsetView *WorldInfo_CurrentlyActive(void);

extern u32 LAYER_HOVERIGNORE;
extern u32 g_unkaca1e8;
extern u32 g_unkaca1ec;
struct Ent005f8b30 {
  u8 flags;
  char pad[0x1b];
};
extern Ent005f8b30 g_unk009623cc[];

// FUNCTION: LEGOBATMAN 0x005f8b30
void FUN_005f8b30() {
  u32 i;
  LAYER_HOVERIGNORE = 0x10;
  g_unkaca1e8 = 0;
  g_unkaca1ec = 0;
  for (i = 0; i < 32; ++i) {
    i32 surface_bit = 1 << i;
    if (g_unk009623cc[i].flags & 4) {
      g_unkaca1e8 |= surface_bit;
    } else {
      g_unkaca1ec |= surface_bit;
    }
  }
}

struct GameObject_s;

// The fields of GameObject_s the surface functions touch.
struct SurfaceObjView {
  char pad0[0x54];
  char *character_data;
  char pad58[0x5c - 0x58];
  nuvec_s position;
  char pad68[0x21c - 0x68];
  f32 floor_height;
  f32 water_height;
  f32 roof_height;
  char pad228[0x24f - 0x228];
  i8 ground_layer;
  i8 roof_surface_id;
  u8 jump_animation_state;
  u8 in_water;
  u8 water_intersects;
  char pad254[0x132c - 0x254];
  u8 raw_surface_id;
  char pad132d[0x1418 - 0x132d];
  u32 flags1418_0 : 28;
  u32 flag_surface6 : 1;
  u32 flags1418_29 : 3;
  char pad141c[0x144c - 0x141c];
  nuvec_s surface_normal;
  nuvec_s water_normal;
  char pad1464[0x1548 - 0x1464];
  f32 reflection_height;
  char pad154c[0x159e - 0x154c];
  i16 shadow_pitch;
  i16 shadow_roll;
  i16 surface_pitch;
  i16 surface_roll;
  i16 tilt_target_pitch;
  i16 tilt_target_roll;
  char pad15aa[0x15b8 - 0x15aa];
  i16 terrain_platform_id;
  char pad15ba[0x15c3 - 0x15ba];
  u8 reflection_enabled;
};

extern "C" i32 ShadowInfo(void);
extern "C" i32 EShadowInfo(void);
extern "C" i32 ShadowRoofInfo(void);
extern "C" i32 NewShadowOnPlatform(void);
extern "C" nuvec_s ShadNorm; // C data in terrain.c (Mac: _ShadNorm)
extern "C" f32 EShadY;       // C data in terrain.c (Mac: _EShadY)
extern f32 ShadRoofY;
extern nuvec_s EShadNorm;
extern nuvec_s g_unk0095fd20;
extern u32 g_unk009623b4;
extern u32 g_unk00aca1f0;
extern i32 BonusArea;
extern i32 g_unk00aca574;
extern i16 temp_zrot;
extern u16 g_unk00aa0560;
// GLOBAL: LEGOBATMAN 0x00aca1fc
extern void (*g_unk00aca1fc)(GameObject_s *obj);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);

// from saga-pc legoapi/surfaces.cpp (GetSurfaceInfo)
// FUNCTION: LEGOBATMAN 0x005f8be0
void GetSurfaceInfo(GameObject_s *game_object, i32 update_fields,
                    f32 floor_height) {
  SurfaceObjView *object = (SurfaceObjView *)game_object;
  i32 raw_surface;
  i32 surface_index;

  if (floor_height != 2000000.0) {
    surface_index = ShadowInfo();
    raw_surface = surface_index;
    if (surface_index < 0 || surface_index >= 32) {
      surface_index = 0;
    }
    object->reflection_enabled = 2;
    if ((*(u32 *)(*(char **)(object->character_data + 0x24) + 0x13c) &
         0x8000) == 0 &&
        (g_unk009623cc[surface_index].flags & 2) != 0) {
      object->reflection_height = floor_height;
    } else {
      object->reflection_height = 2000000.0f;
    }
    object->terrain_platform_id = (i16)NewShadowOnPlatform();
  } else {
    surface_index = 0;
    raw_surface = 0;
    object->reflection_height = 2000000.0f;
    object->reflection_enabled = 0;
    object->terrain_platform_id = -1;
  }

  if (update_fields != 0) {
    object->raw_surface_id = (u8)raw_surface;
    if (object->floor_height == 2000000.0) {
      object->jump_animation_state = (u8)surface_index;
      object->surface_normal = g_unk0095fd20;
    } else {
      object->jump_animation_state = (u8)surface_index;
      object->surface_normal = ShadNorm;
    }
  }

  object->water_height = EShadY;
  if (object->water_height != 2000000.0) {
    object->ground_layer = (i8)EShadowInfo();
    if (g_unk00aca574 != 0 && BonusArea != 0 &&
        (object->ground_layer == 7 || object->ground_layer == 16)) {
      object->water_height = 2000000.0f;
      object->ground_layer = -1;
      object->water_normal = g_unk0095fd20;
      object->tilt_target_pitch = 0;
      object->tilt_target_roll = 0;
    } else {
      if (object->ground_layer < 0 || object->ground_layer >= 17) {
        object->ground_layer = 0;
      }
      object->ground_layer &= ~((u8)g_unk00aca1f0 | (u8)g_unk009623b4 | 0x40);
      FindAnglesZX(&EShadNorm, 0, 0);
      object->water_normal = EShadNorm;
      FindAnglesZX(&object->water_normal, 0, 0);
      object->tilt_target_pitch = g_unk00aa0560;
      object->tilt_target_roll = temp_zrot;
    }
  } else {
    object->ground_layer = -1;
    object->water_normal = g_unk0095fd20;
    object->tilt_target_pitch = 0;
    object->tilt_target_roll = 0;
  }

  object->roof_height = ShadRoofY;
  if (object->roof_height != 2000000.0) {
    object->roof_surface_id = (i8)ShadowRoofInfo();
    if (object->roof_surface_id < 0 || object->roof_surface_id >= 32) {
      object->roof_surface_id = 0;
    }
  } else {
    object->roof_surface_id = -1;
  }

  if (g_unk00aca1fc != 0) {
    g_unk00aca1fc(game_object);
  }
}

struct Unk5f8e80View {
  char pad0[0x60];
  f32 f60;
  char pad64[0x6c - 0x64];
  f32 f6c;
  char pad70[0x84 - 0x70];
  f32 f84;
  char pad88[0x9c - 0x88];
  f32 f9c;
  char pada0[0xa8 - 0xa0];
  f32 fa8;
  char padac[0x17c - 0xac];
  f32 f17c;
  char pad180[0x21c - 0x180];
  f32 f21c;
  char pad220[0x1524 - 0x220];
  f32 f1524;
};

extern f64 g_unk008510a8;
// FUNCTION: LEGOBATMAN 0x005f8e80
i32 SetObjOnSurface(Unk5f8e80View *o, i32 mode) {
  i32 r = 0;
  if (o->f21c != 2000000.0) {
    char *w = (char *)WorldInfo_CurrentlyActive();
    if (!(*(u32 *)(*(char **)(w + 0x12c) + 0x64) & 0x40000)) {
      f64 d = g_unk008510a8;
      if (mode == 2) {
        f32 v = o->f17c - o->f1524 * o->fa8 + d;
        o->f60 = v;
        o->f9c = v;
        o->f84 = v;
      }
      if (mode == 0 || !(o->f1524 * o->fa8 + o->f60 > o->f21c + d)) {
        r = 1;
        f32 v = o->f21c - o->f1524 * o->fa8 + d;
        o->f60 = v;
        o->f9c = v;
        o->f84 = v;
      }
      o->f6c = -1.0f;
    }
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x005f8f70
i32 WorldApplyOffset(f32 *pos) {
  WorldOffsetView *w = WorldInfo_CurrentlyActive();
  if (w != 0 && w->enabled != 0) {
    pos[0] = w->inner->off_x + pos[0];
    pos[2] = w->inner->off_z + pos[2];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005f8fb0
i32 Obj_CheckSurfaceHeight(Obj005f8fb0 *obj) {
  char s = obj->surface;
  if (s != 9) {
    if (s < 0) {
      return 0;
    }
    if (s >= 0x11) {
      return 0;
    }
    if (!(g_surfaceInfo005f8fb0[s].flags & 8)) {
      return 0;
    }
  }
  if (obj->a <= obj->b) {
    return 1;
  }
  return 0;
}

extern char g_unk009623b8[], g_unk00962738[];
// GLOBAL: LEGOBATMAN 0x00aca200
static u8 *g_unk00aca200 = 0;
// GLOBAL: LEGOBATMAN 0x00aca204
static u8 *g_unk00aca204 = 0;

struct Unk5f9060View {
  char pad0[0x60];
  f32 f60;
  char pad64[0x220 - 0x64];
  f32 f220;
  char pad224[0x24f - 0x224];
  char f24f;
};

struct Unk5f9000Entry {
  u32 flags;
  char pad4[0x1c - 4];
};
extern Unk5f9000Entry g_unk0096274c[];

struct Unk5f9000View {
  char pad0[0x17c];
  f32 f17c;
  char pad180[0x188 - 0x180];
  f32 f188;
  char pad18c[0x220 - 0x18c];
  f32 f220;
  char pad224[0x24f - 0x224];
  char f24f;
};

// Flag 8 marks a water-like ground layer (saga-pc twin: IntersectWater).
static inline bool Unk_GroundLayerIsLiquid(char layer) {
  if (layer < 0) {
    return false;
  }
  if (layer >= 0x11) {
    return false;
  }
  if (g_unk0096274c[layer].flags & 8) {
    return true;
  }
  return false;
}

// FUNCTION: LEGOBATMAN 0x005f9000
i32 Unk_005f9000(Unk5f9000View *o) {
  if (o->f24f == 9 || Unk_GroundLayerIsLiquid(o->f24f)) {
    if (o->f188 < o->f220) {
      return 0;
    }
    if (o->f17c > o->f220) {
      return 0;
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005f9060
i32 FUN_005f9060(Unk5f9060View *o) {
  if (o->f24f == 6 && o->f60 < o->f220)
    return 1;
  return 0;
}

struct Unk5f9090View {
  char pad0[0x80];
  char v80[0xc];
  char pad8c[0x1e0 - 0x8c];
  f32 f1e0;
  char pad1e4[0x21c - 0x1e4];
  f32 f21c;
  f32 f220;
};

void GameAudio_PlaySfx(i32 sfx, void *position, i32 flags, i32 volume);

// FUNCTION: LEGOBATMAN 0x005f9090
void FUN_005f9090(Unk5f9090View *o, i32 flag) {
  f32 d = o->f220 - o->f21c;
  i32 r;
  if (d >= 0.0f && o->f1e0 * 0.6666667f > d) {
    r = 1;
  } else {
    r = 0;
  }
  GameAudio_PlaySfx(flag == 0 ? (r ? 0x67 : 0x65) : (r ? 0x68 : 0x66), o->v80,
                    0, 0);
}

extern f32 FRAMETIME;

// FUNCTION: LEGOBATMAN 0x005f9110
void FUN_005f9110(nuvec_s *normal, nuvec_s *movement, nuvec_s *result,
                  i32 mode) {
  f32 correction;
  correction = (-movement->x * normal->x) + (-movement->y * normal->y) +
               (-movement->z * normal->z);
  if (mode == 2) {
    correction = correction + FRAMETIME * (f64)0.015f;
  } else if (mode == 1) {
    correction = correction - FRAMETIME * (f64)0.006f;
  } else if (mode == 3) {
    correction = correction - FRAMETIME * (f64)0.05f;
  }
  result->x = movement->x + normal->x * correction;
  result->y = movement->y + normal->y * correction;
  result->z = movement->z + normal->z * correction;
}

// FUNCTION: LEGOBATMAN 0x005f91b0
i32 FindNameInTable(const char *name) {
  for (i32 i = 0; i < 32; i++) {
    if (NuStrICmp(g_unk009623b8 + i * 0x1c, name) == 0) {
      return i;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x005f91f0
i32 FindNameInTable2(const char *name) {
  for (i32 i = 0; i < 17; i++) {
    if (NuStrICmp(g_unk00962738 + i * 0x1c, name) == 0) {
      return i;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x005f9230
u32 SurfaceBit_FindByName(char *name) {
  if (NuStrICmp(name, "kill") == 0) {
    return 1;
  }
  if (NuStrICmp(name, "water") == 0) {
    return 8;
  }
  if (NuStrICmp(name, "reflect") == 0) {
    return 2;
  }
  if (NuStrICmp(name, "dust") == 0) {
    return 4;
  }
  if (NuStrICmp(name, "ripple") == 0) {
    return 0x10;
  }
  if (NuStrICmp(name, "hot") == 0) {
    return 0x20;
  }
  if (NuStrICmp(name, "unsafe") == 0) {
    return 0x40;
  }
  if (NuStrICmp(name, "damage") == 0) {
    return 0x80;
  }
  if (NuStrICmp(name, "conveyor") == 0) {
    return 0x100;
  }
  if (NuStrICmp(name, "grabber") == 0) {
    return 0x200;
  }
  if (NuStrICmp(name, "slippy") == 0) {
    return 0x400;
  }
  if (NuStrICmp(name, "deflecto") == 0) {
    return 0x800;
  }
  if (NuStrICmp(name, "detonator") == 0) {
    return 0x1000;
  }
  if (NuStrICmp(name, "instantpush") == 0) {
    return 0x2000;
  }
  if (NuStrICmp(name, "killnondroids") == 0) {
    return 0x4000;
  }
  if (NuStrICmp(name, "killnonparty") == 0) {
    return 0x8000;
  }
  if (NuStrICmp(name, "climb") == 0) {
    return 0x10000;
  }
  if (NuStrICmp(name, "push") == 0 || NuStrICmp(name, "pushslippy") == 0) {
    return 0x20000;
  }
  if (NuStrICmp(name, "trampoline") == 0) {
    return 0x40000;
  }
  if (NuStrICmp(name, "phobiakill") == 0) {
    return 0x80000;
  }
  if (NuStrICmp(name, "phobia1") == 0) {
    return 0x100000;
  }
  if (NuStrICmp(name, "phobia2") == 0) {
    return 0x200000;
  }
  if (NuStrICmp(name, "phobia3") == 0) {
    return 0x400000;
  }
  if (NuStrICmp(name, "nowallshuffle") == 0) {
    return 0x800000;
  }
  if (NuStrICmp(name, "shop") == 0) {
    return 0x1000000;
  }
  if (NuStrICmp(name, "customiser") == 0) {
    return 0x2000000;
  }
  if (NuStrICmp(name, "missions") == 0) {
    return 0x4000000;
  }
  if (NuStrICmp(name, "levels") == 0) {
    return 0x8000000;
  }
  if (NuStrICmp(name, "characters") == 0) {
    return 0x10000000;
  }
  if (NuStrICmp(name, "cutscenes") == 0) {
    return 0x20000000;
  }
  if (NuStrICmp(name, "extras") == 0) {
    return 0x40000000;
  }
  return NuStrICmp(name, "codes") == 0 ? 0x80000000 : 0;
}

// FUNCTION: LEGOBATMAN 0x005f9580
void CopyTables_005f9580(u8 **cursor) {
  u8 *p = (u8 *)(((u32)*cursor + 3) & ~3);
  *cursor = p;
  g_unk00aca200 = p;
  NuMemCpy(p, g_unk009623b8, 0x380);
  p = (u8 *)(((u32)*cursor + 0x383) & ~3);
  *cursor = p;
  g_unk00aca204 = p;
  NuMemCpy(p, g_unk00962738, 0x1dc);
  *cursor += 0x1dc;
}

struct Fpar005f95d0 {
  char pad0[0x910];
  char *word; // 0x910
};
Fpar005f95d0 *NuFParCreateMem(char *name, char *buffer, i32 size);
i32 NuFParGetLine(Fpar005f95d0 *parser);
i32 NuFParGetWord(Fpar005f95d0 *parser);
f32 NuFParGetFloat(Fpar005f95d0 *parser);
void NuFParDestroy(Fpar005f95d0 *parser);
u32 SurfaceBit_FindByName(char *name);
i16 FindGameDebris(void *page, char *name);
extern "C" double fabs(double);
#pragma intrinsic(fabs)
i32 FUN_005f91b0(char *name);
i32 FUN_005f91f0(char *name);

// NuFabs through an f32 result: a frame slot of its own.
static __inline f32 Abs5f95d0(f32 f) {
  f32 rv;
  *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
  return rv;
}
// FUNCTION: LEGOBATMAN 0x005f95d0
void Surfaces_ConfigureOverrides(char *world, char *buffer) {
  bool have_tables = g_unk00aca200 != 0;
  *(char **)(world + 0x5390) = 0;
  *(char **)(world + 0x5394) = 0;
  if (!have_tables || g_unk00aca204 == 0) {
    return;
  }
  Fpar005f95d0 *fp = NuFParCreateMem("terrain", buffer, 0xffff);
  if (fp == 0) {
    return;
  }
  for (i32 line = NuFParGetLine(fp); line != 0; line = NuFParGetLine(fp)) {
    if (NuFParGetWord(fp) == 0) {
      continue;
    }
    char *ent = 0;
    if (NuStrICmp(fp->word, "surface") == 0) {
      if (NuFParGetWord(fp) == 0) {
        continue;
      }
      i32 idx = FUN_005f91b0(fp->word);
      u8 *tbl = g_unk00aca200;
      if (idx == -1) {
        continue;
      }
      if (*(char **)(world + 0x5390) == 0) {
        u32 p = (*(u32 *)(world + 0x104) + 3) & ~3;
        *(u32 *)(world + 0x104) = p;
        *(u32 *)(world + 0x5390) = p;
        NuMemCpy((void *)p, tbl, 0x380);
        *(i32 *)(world + 0x104) += 0x380;
      }
      ent = *(char **)(world + 0x5390) + idx * 0x1c;
    } else {
      if (NuStrICmp(fp->word, "layer") != 0 || NuFParGetWord(fp) == 0) {
        continue;
      }
      i32 idx = FUN_005f91f0(fp->word);
      u8 *tbl = g_unk00aca204;
      if (idx == -1) {
        continue;
      }
      if (*(char **)(world + 0x5394) == 0) {
        u32 p = (*(u32 *)(world + 0x104) + 3) & ~3;
        *(u32 *)(world + 0x104) = p;
        *(u32 *)(world + 0x5394) = p;
        NuMemCpy((void *)p, tbl, 0x1dc);
        *(i32 *)(world + 0x104) += 0x1dc;
      }
      ent = *(char **)(world + 0x5394) + idx * 0x1c;
    }
    if (ent == 0) {
      continue;
    }
    for (i32 more = NuFParGetWord(fp); more != 0; more = NuFParGetWord(fp)) {
      if (NuStrICmp(fp->word, "turn_on") == 0) {
        if (NuFParGetWord(fp) != 0) {
          u32 bit = SurfaceBit_FindByName(fp->word);
          if (bit != 0) {
            *(u32 *)(ent + 0x14) |= bit;
          }
        }
      } else if (NuStrICmp(fp->word, "turn_off") == 0) {
        if (NuFParGetWord(fp) != 0) {
          u32 bit = SurfaceBit_FindByName(fp->word);
          if (bit != 0) {
            *(u32 *)(ent + 0x14) &= ~bit;
          }
        }
      } else if (NuStrICmp(fp->word, "friction") == 0) {
        *(f32 *)(ent + 0x10) = Abs5f95d0(NuFParGetFloat(fp));
      } else if (NuStrICmp(fp->word, "debris") == 0) {
        if (NuFParGetWord(fp) != 0) {
          *(i16 *)(ent + 0x18) =
              FindGameDebris(*(void **)(world + 0x138), fp->word);
        }
      }
    }
  }
  NuFParDestroy(fp);
}

extern u32 g_climbTypes_9623cc[][7];
extern i32 (*g_climbCallback_ac74f4)(void *obj);

// FUNCTION: LEGOBATMAN 0x005f98d0
void FUN_005f98d0(char *obj) {
  if (g_unk00aca200 != 0 && g_unk00aca204 != 0) {
    NuMemCpy(g_unk009623b8, g_unk00aca200, 0x380);
    if (*(char **)(obj + 0x5390) != 0) {
      NuMemCpy(g_unk009623b8, *(char **)(obj + 0x5390), 0x380);
    }
    NuMemCpy(g_unk00962738, g_unk00aca204, 0x1dc);
    if (*(char **)(obj + 0x5394) != 0) {
      NuMemCpy(g_unk00962738, *(char **)(obj + 0x5394), 0x1dc);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005f9950
static i32 ClimbTypeAllowed(u32 type, void *obj) {
  if (type <= 0x1f && (g_climbTypes_9623cc[type][0] & 0x400)) {
    if (type == 5 && g_climbCallback_ac74f4 != 0 &&
        g_climbCallback_ac74f4(obj) != 0) {
      return 0;
    }
    return 1;
  }
  return 0;
}

struct Unk005f9e70Entry {
  f32 v[7];
};
extern Unk005f9e70Entry g_unk009623c8[];
extern f32 g_unk00960afc;
extern i32 g_unk00aca574;
extern u64 Cheats_CheckFlags(u64 flags);

// GLOBAL: LEGOBATMAN 0x009604f8
extern i32 g_unk009604f8;
// GLOBAL: LEGOBATMAN 0x00aca588
extern i32 g_unk00aca588;
// GLOBAL: LEGOBATMAN 0x00960488
extern i32 g_unk00960488;
// GLOBAL: LEGOBATMAN 0x009604a0
extern i32 g_unk009604a0;
// GLOBAL: LEGOBATMAN 0x00961ad4
extern i16 g_unk00961ad4;
// GLOBAL: LEGOBATMAN 0x009618d0
extern i16 g_unk009618d0;
struct Unk4b63e0View;
void FUN_004b63e0(Unk4b63e0View *p);
struct GameObject_s;
void Player_ClearContext(GameObject_s *obj, i32 mode);

// STUB: LEGOBATMAN 0x005f9990
i32 FUN_005f9990(char *obj, i32 flag) {
  i32 ret = 0;
  u32 vx, vy, vz;
  if (g_unk009604f8 == -1) {
    return 0;
  }
  if ((g_unk00aca574 != 0 && g_unk00aca588 == 0) ||
      (*(u32 *)(obj + 0x1414) & 0x2000) != 0 ||
      (g_unk00960488 != -1 && *(i8 *)(obj + 0x9db) == g_unk00960488) ||
      (g_unk009604a0 != -1 && *(i8 *)(obj + 0x9db) == g_unk009604a0)) {
    return 0;
  }
  f32 lim =
      (*(f32 *)(obj + 0x188) - *(f32 *)(obj + 0x17c)) * 0.3330000042915344;
  f32 base =
      *(f32 *)(obj + 0x1524) * *(f32 *)(obj + 0xa8) + *(f32 *)(obj + 0x60);
  f32 sum = base + lim;
  if ((flag == 0 || (*(u8 *)(obj + 0x24d) & 2)) &&
      ClimbTypeAllowed(*(i8 *)(obj + 0x251), obj)) {
    vx = *(u32 *)(obj + 0x144c);
    vy = *(u32 *)(obj + 0x1450);
    vz = *(u32 *)(obj + 0x1454);
  } else if (*(i8 *)(obj + 0x15c0) != 0 && sum > *(f32 *)(obj + 0x8ac) &&
             ClimbTypeAllowed(*(i8 *)(obj + 0x8c0), obj) &&
             (!((*(u8 *)(obj + 0x24d) & 2) ||
                (*(f32 *)(obj + 0x21c) != 2000000.0 &&
                 base - *(f32 *)(obj + 0x21c) < lim)) ||
              ClimbTypeAllowed(*(i8 *)(obj + 0x251), obj))) {
    vx = *(u32 *)(obj + 0x8b4);
    vy = *(u32 *)(obj + 0x8b8);
    vz = *(u32 *)(obj + 0x8bc);
  } else {
    return ret;
  }
  ret = 1;
  FUN_004b63e0((Unk4b63e0View *)obj);
  Player_ClearContext((GameObject_s *)obj, 0);
  *(u8 *)(obj + 0x9db) = (u8)g_unk009604f8;
  i16 s = g_unk00961ad4;
  if (s == -1 ||
      *(i32 *)(*(char **)(*(char **)(obj + 0x50) + 0xc) + s * 4) == 0) {
    s = g_unk009618d0;
  }
  *(u32 *)(obj + 0x94c) = vx;
  *(f32 *)(obj + 0x998) = 0.25f;
  *(u32 *)(obj + 0x950) = vy;
  *(i16 *)(obj + 0x9d0) = s;
  *(u32 *)(obj + 0x954) = vz;
  *(u8 *)(obj + 0x131c) = 0;
  return ret;
}

// Per-frame climb/ledge grab update for a player object.
// FUNCTION: LEGOBATMAN 0x005f9b90
void FUN_005f9b90(char *obj) {
  if (g_unk009604f8 == -1 || *(i8 *)(obj + 0x9db) != g_unk009604f8) {
    FUN_005f9990(obj, 1);
    return;
  }
  if (*(u8 *)(obj + 0x24d) != 0 &&
      ClimbTypeAllowed(*(i8 *)(obj + 0x251), obj)) {
    u32 vx = *(u32 *)(obj + 0x144c);
    u32 vy = *(u32 *)(obj + 0x1450);
    u32 vz = *(u32 *)(obj + 0x1454);
    *(u32 *)(obj + 0x94c) = vx;
    *(f32 *)(obj + 0x998) = 0.25f;
    *(u32 *)(obj + 0x950) = vy;
    *(u32 *)(obj + 0x954) = vz;
  } else if (*(u8 *)(obj + 0x15c0) != 0 &&
             *(f32 *)(obj + 0x84) > *(f32 *)(obj + 0x8ac) &&
             ClimbTypeAllowed(*(i8 *)(obj + 0x8c0), obj)) {
    u32 vx = *(u32 *)(obj + 0x8b4);
    u32 vy = *(u32 *)(obj + 0x8b8);
    u32 vz = *(u32 *)(obj + 0x8bc);
    *(u32 *)(obj + 0x94c) = vx;
    *(f32 *)(obj + 0x998) = 0.25f;
    *(u32 *)(obj + 0x950) = vy;
    *(u32 *)(obj + 0x954) = vz;
  } else if (*(f32 *)(obj + 0x998) > 0.0f) {
    f32 t = *(f32 *)(obj + 0x998) - FRAMETIME;
    *(f32 *)(obj + 0x998) = t;
    if (t <= 0.0f) {
      *(i8 *)(obj + 0x9db) = -1;
    }
  }
  if (*(u8 *)(obj + 0x24d) != 0) {
    GameAudio_PlaySfx(0x98, obj + 0x19c, 0, 0);
  }
}

struct GameObject_s;
i32 GameObjectNearFloor(GameObject_s *object, f32 height, f32 *distance);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

struct Obj005f9ce0 {
  char pad0[0x5a];
  u16 ang;
  char pad1[0x1e0 - 0x5c];
  f32 f1e0;
  char pad2[0x24d - 0x1e4];
  u8 b24d;
  char pad3[0x94c - 0x24e];
  f32 vx;
  char pad4[4];
  f32 vz;
  char pad5[0x1440 - 0x958];
  f32 ox;
  char pad6[4];
  f32 oz;
};

// FUNCTION: LEGOBATMAN 0x005f9ce0
i32 FUN_005f9ce0(Obj005f9ce0 *o, u16 a2, f32 a3, f32 a4, f32 a5) {
  u16 ang = o->ang;
  f32 dist;
  nuvec_s v;
  if (NuFabs(o->vx) > 0.001f || NuFabs(o->vz) > 0.001f) {
    if (o->b24d != 0) {
      dist = 0.0f;
    } else {
      GameObjectNearFloor((GameObject_s *)o, 1.0f, &dist);
    }
    if (dist < o->f1e0) {
      ang = (u16)NuAtan2D(o->vx, o->vz);
    }
  }
  o->ox = NuSinApprox(ang) * a4;
  o->oz = NuSinApprox(ang + 0x4000) * a4;
  if (a3 > 0.0f) {
    dist = a4 * a5;
    v.x = NuSinApprox(a2) * dist;
    v.z = NuSinApprox(a2 + 0x4000) * dist;
    NuVecRotateY(&v, &v, -ang);
    v.z = 0.0f;
    NuVecRotateY(&v, &v, ang);
    o->ox = o->ox + v.x;
    o->oz = v.z + o->oz;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005f9e70
void FUN_005f9e70(char *obj, f32 *vec) {
  if (*(u8 *)(obj + 0x24d) != 0 && *(u8 *)(obj + 0x251) != 0xff &&
      (*(u32 *)(obj + 0x1414) & 0x2000) == 0) {
    f32 s;
    if (g_unk00aca574 == 0 && Cheats_CheckFlags(0x20000000ULL) != 0 &&
        (*(u32 *)(obj + 0x140c) & 0x80000000) == 0) {
      s = g_unk00960afc;
    } else {
      s = g_unk009623c8[*(i8 *)(obj + 0x251)].v[0];
    }
    if (s != 1.0f) {
      vec[0] *= s;
      vec[2] *= s;
    }
  }
}

f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 flags);
f32 FindReflectionNoPlatforms(nuvec_s *position);
void GetSurfaceInfo(GameObject_s *game_object, i32 update_fields,
                    f32 floor_height);
extern f32 g_unk009ca98c;

// GLOBAL: LEGOBATMAN 0x00aca208
extern i32 g_unk00aca208;

// FUNCTION: LEGOBATMAN 0x005f9f10
i32 Unk_005f9f10(void) { return g_unk00aca208 != 0; }

// from saga-pc legoapi/surfaces.cpp (InitSurfaceInfo)
// FUNCTION: LEGOBATMAN 0x005f9f20
void InitSurfaceInfo(GameObject_s *game_object) {
  SurfaceObjView *object = (SurfaceObjView *)game_object;

  object->floor_height =
      GameShadow(game_object, &object->position, g_unk009ca98c, -1);
  if (object->floor_height != 2000000.0) {
    GetSurfaceInfo(game_object, 1, object->floor_height);
    FindAnglesZX(&object->surface_normal, 0, 0);
    object->surface_pitch = g_unk00aa0560;
    object->shadow_pitch = g_unk00aa0560;
    object->surface_roll = temp_zrot;
    object->shadow_roll = temp_zrot;
  } else {
    GetSurfaceInfo(game_object, 0, object->floor_height);
    object->jump_animation_state = 0;
    object->raw_surface_id = 0;
    object->surface_normal = g_unk0095fd20;
  }

  object->flag_surface6 = FUN_005f9060((Unk5f9060View *)object);
  object->in_water = Obj_CheckSurfaceHeight((Obj005f8fb0 *)object);
  object->water_intersects = Unk_005f9000((Unk5f9000View *)object);

  object->water_height = 2000000.0f;
  object->roof_height = 2000000.0f;
  object->ground_layer = -1;
  object->roof_surface_id = -1;
  GetSurfaceInfo(game_object, 1, object->floor_height);

  if ((*(u32 *)(*(char **)(object->character_data + 0x24) + 0x13c) & 0x8000) ==
          0 &&
      object->reflection_height == 2000000.0 &&
      object->terrain_platform_id != -1) {
    f32 reflection = FindReflectionNoPlatforms(&object->position);
    if (reflection != 2000000.0) {
      object->reflection_height = reflection;
      object->reflection_enabled = 2;
    }
  }

  if (g_unk00aca1fc != 0) {
    g_unk00aca1fc(game_object);
  }
}

// FUNCTION: LEGOBATMAN 0x005fa120
void Unk_005fa120(void) {}

// FUNCTION: LEGOBATMAN 0x005fa130
void Unk_005fa130(void) {}
