// nu2api/nu3d/unk_00528cb0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00528cb0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00528cb0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct PCStringEntry {
  i32 id;
  const char *str;
};

extern "C" i32 NuLanguageGet(void);
extern "C" void *memset(void *, int, unsigned);

// GLOBAL: LEGOBATMAN 0x0094d6f8
extern PCStringEntry g_pcStrings_default[];
// GLOBAL: LEGOBATMAN 0x0094d5b0
extern PCStringEntry g_pcStrings_lang3[];
// GLOBAL: LEGOBATMAN 0x0094d988
extern PCStringEntry g_pcStrings_lang4[];
// GLOBAL: LEGOBATMAN 0x0094d840
extern PCStringEntry g_pcStrings_lang5[];
// GLOBAL: LEGOBATMAN 0x0094dc18
extern PCStringEntry g_pcStrings_lang6[];
// GLOBAL: LEGOBATMAN 0x0094dad0
extern PCStringEntry g_pcStrings_lang7[];
// GLOBAL: LEGOBATMAN 0x0094dd60
extern PCStringEntry g_pcStrings_lang10[];
// GLOBAL: LEGOBATMAN 0x009d5850
extern const char *g_pcStringTable[40];
// GLOBAL: LEGOBATMAN 0x009d58f0
extern i32 g_pcStringsInit;

// FUNCTION: LEGOBATMAN 0x00528cd0
void PCInitStrings(void) {
  PCStringEntry *e = g_pcStrings_default;

  switch (NuLanguageGet()) {
  case 3:
    e = g_pcStrings_lang3;
    break;
  case 5:
    e = g_pcStrings_lang5;
    break;
  case 4:
    e = g_pcStrings_lang4;
    break;
  case 7:
    e = g_pcStrings_lang7;
    break;
  case 6:
    e = g_pcStrings_lang6;
    break;
  case 10:
    e = g_pcStrings_lang10;
    break;
  }
  memset(g_pcStringTable, 0, sizeof(g_pcStringTable));
  while (e->str != 0) {
    g_pcStringTable[e->id] = e->str;
    e++;
  }
  g_pcStringsInit = 1;
}

struct D3DXMATRIX {
  f32 m[16];
  D3DXMATRIX(f32 f11, f32 f12, f32 f13, f32 f14, f32 f21, f32 f22, f32 f23,
             f32 f24, f32 f31, f32 f32_, f32 f33, f32 f34, f32 f41, f32 f42,
             f32 f43, f32 f44);
};

// The d3dx9 header's 16-float constructor, emitted into this TU.
// FUNCTION: LEGOBATMAN 0x00528d70
D3DXMATRIX::D3DXMATRIX(f32 f11, f32 f12, f32 f13, f32 f14, f32 f21, f32 f22,
                       f32 f23, f32 f24, f32 f31, f32 f32_, f32 f33, f32 f34,
                       f32 f41, f32 f42, f32 f43, f32 f44) {
  m[0] = f11;
  m[1] = f12;
  m[2] = f13;
  m[3] = f14;
  m[4] = f21;
  m[5] = f22;
  m[6] = f23;
  m[7] = f24;
  m[8] = f31;
  m[9] = f32_;
  m[10] = f33;
  m[11] = f34;
  m[12] = f41;
  m[13] = f42;
  m[14] = f43;
  m[15] = f44;
}

// FUNCTION: LEGOBATMAN 0x00528df0
void Unk_00528df0(void) {}

// FUNCTION: LEGOBATMAN 0x00528e00
void Unk_00528e00(void) {}
