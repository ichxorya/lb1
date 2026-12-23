// gameapi/unk_0058f4b0.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "gameapi_types.h"
#include <stddef.h>

struct RTL_LIGHT;
struct RTL_SET;
struct Unk58f350Light;
void FUN_0058ba30(RTL_SET *set, VARIPTR *buffer, void *buffer_end);
void rtlFree(RTL_LIGHT *light);

struct Unk0058f4b0Set {
  char pad4[0xc - 4];
  RTL_LIGHT *slots[32]; // 0x0c
  virtual void Unk0();
  virtual void Unk4();
  virtual i32 GetNumObjects();
  Unk58f350Light *Create(i32 a, i32 b, i32 c);
  void Release(char *light, int unused);
  RTL_SET *GetIndexedSet(u32 index);
};

extern RTL_LIGHT *g_Unk00a37420;

struct Unk58f350ChainOwner {
  char *Alloc(i32 size, i32 clear, i32 a3, i32 a4);
};
extern Unk58f350ChainOwner *g_unk02a125cc;
extern signed char g_unk02a125bf;
extern f32 g_unk0095e228;
struct Unk58f350IV3 {
  i32 a, b, c;
};
extern Unk58f350IV3 nuvec_zero;
extern Unk58f350IV3 g_unk00969610;
extern i32 g_unk00a37464;
extern "C" void NuVecRotateX(void *v, void *v0, i32 a);
extern "C" void NuVecRotateY(void *v, void *v0, i32 a);

struct Unk58f350V3 {
  f32 x, y, z;
};

struct Unk58f350Light {
  Unk58f350IV3 pos;
  Unk58f350IV3 dir;
  char pad18[0xc];
  Unk58f350V3 colour;
  Unk58f350V3 colour2;
  f32 f3c, f40;
  f32 params[4];
  f32 f54;
  u8 type;
  u8 flags;
  i16 w5a;
  i16 w5c;
  i16 w5e;
  i16 w60;
  char pad62[2];
  f32 f64;
  char pad68[0x79 - 0x68];
  signed char b79, b7a;
  u8 b7b;
  void *chain;
  u8 slot;
  char pad81[0x8c - 0x81 - 0xb + 0xb];
};

struct Unk58f350Set {
  char pad0[4];
  Unk58f350Light lights[128];
};

static inline Unk58f350Light *rtlAlloc(void) {
  i32 i;
  if (g_Unk00a37420 != NULL) {
    for (i = 0; i < 128; ++i) {
      if (((Unk58f350Set *)g_Unk00a37420)->lights[i].type == 0) {
        return &((Unk58f350Set *)g_Unk00a37420)->lights[i];
      }
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0058f350
Unk58f350Light *Unk0058f4b0Set::Create(i32 a, i32 b, i32 c) {
  i32 slot = g_unk02a125bf;
  if (slots[slot] == 0) {
    slots[slot] = (RTL_LIGHT *)g_unk02a125cc->Alloc(
        0x6fac, 1,
        (i32) "c:\\tt\\legobatman1_clean\\batman_"
              "resub2\\gameapi\\rtl\\rtleditor.cpp",
        0x16d);
    *(i32 *)((char *)slots[slot] + 0x4f84) = 0;
  }
  g_Unk00a37420 = slots[slot];
  Unk58f350Light *light = rtlAlloc();
  if (light != NULL) {
    g_unk00a37464 = 0;
    light->pos = nuvec_zero;
    light->f3c = g_unk0095e22c;
    light->f40 = g_unk0095e228;
    light->colour.x = 1.0f;
    light->colour.y = 1.0f;
    light->colour.z = 1.0f;
    light->colour2.x = 0.5f;
    light->colour2.y = 0.5f;
    light->colour2.z = 0.5f;
    light->type = 2;
    light->flags &= static_cast<u8>(~1);
    light->w5e = 0;
    light->w60 = 0;
    light->params[0] = 0.1f;
    light->params[1] = 0.1f;
    light->params[2] = 0.1f;
    light->params[3] = 0.1f;
    light->f54 = 0.0f;
    light->w5a = 0;
    light->w5c = 0;
    light->dir = g_unk00969610;
    light->f64 = 0.0f;
    NuVecRotateX(&light->dir, &light->dir, light->w5a);
    NuVecRotateY(&light->dir, &light->dir, light->w5c);
    light->b79 = -1;
    light->b7a = -1;
    light->b7b = 0;
    light->chain = ((Unk58f350Set *)g_Unk00a37420)->lights;
    light->slot = g_unk02a125bf;
  }
  return light;
}

// FUNCTION: LEGOBATMAN 0x0058f4b0
void Unk0058f4b0Set::Release(char *light, int unused) {
  char c = light[0x80];
  g_Unk00a37420 = slots[c];
  if (g_Unk00a37420) {
    rtlFree((RTL_LIGHT *)light);
  }
}

// FUNCTION: LEGOBATMAN 0x0058f4e0
RTL_SET *Unk0058f4b0Set::GetIndexedSet(u32 i) {
  if (i <= 31 && slots[i] != 0) {
    g_Unk00a37420 = slots[i];
    if (GetNumObjects() > 0) {
      // The lookup grid is taken from the slot array itself, not slots[i].
      u8 *set = (u8 *)slots;
      u8 *index = set + 0x4f84;
      if (*(i32 *)index == 0) {
        VARIPTR buffer;
        buffer.void_ptr = index;
        FUN_0058ba30((RTL_SET *)set, &buffer, index + 0x2028);
      }
      return (RTL_SET *)slots[i];
    }
  }
  return 0;
}
