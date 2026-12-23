// nu2api/nu3d/unk_00528e10.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api_types.h"
#include "../nucore/nuapi_unk.h"
#include "../nucore/nuthread.h"
#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00528e10
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00528e10(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

#include <stdarg.h>

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

void NuQFntPrintV(VUFNT *font, const char *format, char *arguments);

void NuQFntSetColour(VUFNT *font, u32 colour);

void NuQFntMove(VUFNT *font, f32 x, f32 y, f32 z);

f32 NuQFntGetHeightScale(void);

f32 NuQFntGetLengthScale(void);

f32 NuQFntPrintLenV(VUFNT *font, const char *format, char *arguments);

extern u32 pc_aspect_mode;
extern f32 pc_aspect_0;
extern f32 pc_aspect_1;
extern f32 pc_aspect_2;
extern f32 pc_aspect_3;

void Unk_006ecc70(void);
void NuRndrReleaseVertexBuffer(void);
void Unk_006ee3d0(void);

struct Unk00528e60Console {
  void Initialize();
};
struct Unk00528e60Core {
  void FUN_0052e2d0();
  void FUN_0052ada0();
  void FUN_0052d040();
  void FUN_0052e160();
};
struct Unk00528e60Obj {
  void FUN_00523ea0(i32 a, i32 b);
};
extern char g_unk_0094c078;
extern i32 g_unk_009d58f4;
extern Unk00528e60Console g_nuConsole;
extern Unk00528e60Core g_d3dCoreGrab;
extern Unk00528e60Obj g_unk_009d0888;
void FUN_006ef490(void);

struct Unk_00528e30_s {
  u8 unk_00[0x438];
  u8 value; // 0x438
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x00528e30
u8 Unk_00528e30_s::Get() { return value; }

struct Unk_00528e40_s {
  u8 unk_00[0x638];
  i32 value; // 0x638
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00528e40
i32 Unk_00528e40_s::Get() { return value != 0; }

struct Unk_00528e50_s {
  u8 unk_00[0x140];
  i32 value; // 0x140
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x00528e50
i32 *Unk_00528e50_s::Get() { return &value; }

// FUNCTION: LEGOBATMAN 0x00528e60
void FUN_00528e60(i32 a, i32 b) {
  if (g_unk_0094c078 == 0) {
    g_unk_009d58f4 = NuThreadCreateCriticalSection();
  }
  g_d3dCoreGrab.FUN_0052e2d0();
  g_unk_009d0888.FUN_00523ea0(a, b);
  FUN_006ef490();
  g_nuConsole.Initialize();
}

// FUNCTION: LEGOBATMAN 0x00528ea0
void NuRndrShutdown_00528ea0(void) {
  Unk_006ecc70();
  NuRndrReleaseVertexBuffer();
  Unk_006ee3d0();
}

struct Unk00528eb0Vt {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
};
extern "C" void PCDeviceSetTexture(u32 stage, void *texture);
extern Unk00528eb0Vt *g_unk029f3e18;
struct PC_EFFECT_SURFACE {
  static void ReleaseResources();
};
i32 FUN_0052fee0();
extern "C" void PCDeviceSetStreamSource(u32 stream, void *buffer, u32 offset,
                                        u32 stride);
void FUN_006ea5f0(void);
void PCFMVReleaseVideoResources();
void FUN_006e5300(void);
void FUN_00401c94(void);
void FUN_006eab50();
void Unk_00560a10(void);
void NuRndrReleaseTextures(void);
void NuTexUnk006e6d80();
void NuGScnReleaseDynamicBuffers(void);
void FUN_006e6320(void);

// FUNCTION: LEGOBATMAN 0x00528eb0
void FUN_00528eb0(void) {
  if (!FUN_0052fee0()) {
    PCDeviceSetTexture(0, 0);
    PCDeviceSetTexture(1, 0);
    PCDeviceSetTexture(2, 0);
    PCDeviceSetTexture(3, 0);
    PCDeviceSetStreamSource(0, 0, 0, 0);
    PCDeviceSetStreamSource(1, 0, 0, 0);
    PCDeviceSetStreamSource(2, 0, 0, 0);
    PCDeviceSetStreamSource(3, 0, 0, 0);
  }
  FUN_006ea5f0();
  if (g_unk029f3e18) {
    g_unk029f3e18->v4();
  }
  g_d3dCoreGrab.FUN_0052ada0();
  PCFMVReleaseVideoResources();
  PC_EFFECT_SURFACE::ReleaseResources();
  FUN_006e5300();
  FUN_00401c94();
  NuRndrReleaseVertexBuffer();
  FUN_006eab50();
  Unk_00560a10();
  NuRndrReleaseTextures();
  NuTexUnk006e6d80();
  NuGScnReleaseDynamicBuffers();
  FUN_006e6320();
}

class CD3DCore {
public:
  void SetNextDisplayMode(unsigned int width, unsigned int height,
                          unsigned int depth);
  void BuildDeviceFromResolution(i32 reposition);
};
extern u8 g_unk009d0f34;

// FUNCTION: LEGOBATMAN 0x00528f70
extern "C" void PCDeviceSetMode(u32 width, u32 height, u32 refresh,
                                i32 windowed, i32 reposition_window) {
  ((CD3DCore *)&g_d3dCoreGrab)->SetNextDisplayMode(width, height, refresh);
  g_unk009d0f34 = windowed == 1;
  ((CD3DCore *)&g_d3dCoreGrab)->BuildDeviceFromResolution(reposition_window);
}

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOBATMAN 0x00528fd0
extern "C" void PCDeviceRequestWindowed(i32 windowed) {
  g_unk009d0f34 = windowed == 1;
}

// GLOBAL: LEGOBATMAN 0x009d0f08
extern i32 g_unk009d0f08;

// FUNCTION: LEGOBATMAN 0x00528fe0
i32 Unk_00528fe0(void) { return g_unk009d0f08 != 0; }

// FUNCTION: LEGOBATMAN 0x00528ff0
i32 Unk_00528ff0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00529000
i32 Unk_00529000(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00529010
i32 Unk_00529010(void) { return 0; }

// GLOBAL: LEGOBATMAN 0x009d0a30
extern i32 g_unk009d0a30;

// FUNCTION: LEGOBATMAN 0x00529020
i32 Unk_00529020(void) { return g_unk009d0a30 == 0; }

// GLOBAL: LEGOBATMAN 0x009d0a10
extern i32 g_unk009d0a10;

// FUNCTION: LEGOBATMAN 0x00529030
i32 Unk_00529030(void) { return g_unk009d0a10; }

// FUNCTION: LEGOBATMAN 0x00529050
f32 PcInputAspectRatio(void) {
  volatile f32 r;
  switch (pc_aspect_mode) {
  case 0:
    r = pc_aspect_0;
    break;
  case 1:
    r = pc_aspect_1;
    break;
  case 2:
    r = pc_aspect_2;
    break;
  case 3:
    r = pc_aspect_3;
    break;
  default:
    r = pc_aspect_0;
    break;
  }
  return r;
}

extern u8 pc_flag_009d58f8;

extern i32 g_unk009d58f4;

// GLOBAL: LEGOBATMAN 0x009d0a14
extern i32 g_unk009d0a14;

// FUNCTION: LEGOBATMAN 0x005290b0
i32 Unk_005290b0(void) { return g_unk009d0a14; }

// FUNCTION: LEGOBATMAN 0x005290c0
void NudxFw_D3DBeginCriticalSection(void) {
  NuThreadCriticalSectionBegin(g_unk009d58f4);
}

// FUNCTION: LEGOBATMAN 0x005290d0
void NudxFw_D3DEndCriticalSection(void) {
  NuThreadCriticalSectionEnd(g_unk009d58f4);
}

u8 NuIsCriticalSectionLocked(i32 cs);

// FUNCTION: LEGOBATMAN 0x005290e0
u8 NudxFw_IsD3DCriticalSectionLocked(void) {
  return NuIsCriticalSectionLocked(g_unk009d58f4);
}

// FUNCTION: LEGOBATMAN 0x005290f0
void PcSetFlag009d58f8(u8 v) { pc_flag_009d58f8 = v; }

// FUNCTION: LEGOBATMAN 0x00529100
u8 PcGetFlag009d58f8(void) { return pc_flag_009d58f8; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dApiCalls.cpp
// FUNCTION: LEGOBATMAN 0x00529110
void PcDrawDebugTextf(u32 colour, f32 x, f32 y, i32 align, const char *format,
                      ...) {
  va_list args;
  f32 width;
  va_start(args, format);
  width = NuQFntPrintLenV(system_qfont, format, args);
  x += NuQFntGetLengthScale();
  y = y - NuQFntGetHeightScale() * 0.5;
  switch (align) {
  case 0x10:
    NuQFntMove(system_qfont, x, y, 0.0f);
    break;
  case 0x20:
    x -= width;
    NuQFntMove(system_qfont, x, y, 0.0f);
    break;
  case 0x40:
    x -= width * 0.5;
    NuQFntMove(system_qfont, x, y, 0.0f);
    break;
  }
  NuQFntSetColour(system_qfont, colour);
  NuQFntPrintV(system_qfont, format, args);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dApiCalls.cpp
// FUNCTION: LEGOBATMAN 0x00529240
void PCDebugPrintAligned(u32 colour, f32 x, f32 y, i32 align,
                         const char *format, ...) {
  va_list args;
  f32 width;
  va_start(args, format);
  width = NuQFntPrintLenV(system_qfont, format, args);
  switch (align) {
  case 0x10:
    NuQFntMove(system_qfont, x, y, 0.0f);
    break;
  case 0x20:
    NuQFntMove(system_qfont, x - width, y, 0.0f);
    break;
  case 0x40:
    NuQFntMove(system_qfont, x - width * 0.5, y, 0.0f);
    break;
  }
  NuQFntSetColour(system_qfont, 0x80000000);
  NuQFntPrintV(system_qfont, format, args);
  x += NuQFntGetLengthScale();
  y = y - NuQFntGetHeightScale() * 0.5;
  switch (align) {
  case 0x10:
    NuQFntMove(system_qfont, x, y, 0.0f);
    break;
  case 0x20:
    NuQFntMove(system_qfont, x - width, y, 0.0f);
    break;
  case 0x40:
    NuQFntMove(system_qfont, x - width * 0.5, y, 0.0f);
    break;
  }
  NuQFntSetColour(system_qfont, colour);
  NuQFntPrintV(system_qfont, format, args);
}

void NuQFntPushPrintMode(u32 mode);
void NuQFntPopPrintMode(void);
void NuQFntPushCoordinateSystem(i32 mode);
void NuQFntPopCoordinateSystem(void);
void NuQFntSet(VUFNT *font);
void NuQFntSetPointSize(VUFNT *fontp, f32 width, f32 height);
f32 NuQFntHeight(VUFNT *font);
extern "C" void PcFrameStatsReset(void);

// The per-frame draw counters PcFrameStatsReset clears.
struct PC_FRAME_STATS {
  i32 scene_gobjs;             // 0x00
  i32 scene_gobjs_drawn;       // 0x04
  i32 blank_gobjs_drawn;       // 0x08
  i32 geoms_drawn;             // 0x0c
  u32 pad10[4];                // 0x10
  i32 opaque_geoms_drawn;      // 0x20
  i32 trans_geoms_drawn;       // 0x24
  i32 primitive_calls;         // 0x28
  i32 indexed_primitive_calls; // 0x2c
  u32 pad30[6];                // 0x30
};
// GLOBAL: LEGOBATMAN 0x009d1054
extern PC_FRAME_STATS g_unk009d1054;

// name from the Mac build
// FUNCTION: LEGOBATMAN 0x00529440
extern "C" void NudxFw_DrawFrameStats(f32 x, f32 y) {
  NuQFntPushPrintMode(2);
  NuQFntPushCoordinateSystem(1);
  NuQFntSet(system_qfont);
  NuQFntSetPointSize(system_qfont, 1.0f, 1.0f);
  f32 line_height = (f32)(NuQFntHeight(system_qfont) * (f64)0.8f);
  f32 fps;
  if (nuapi.frametime > 0.0f)
    fps = 1.0f / nuapi.frametime;
  else
    fps = 0.0f;
  PcDrawDebugTextf(0x80008080, x, y, 0x10, "FPS %3.1f", fps);
  y += line_height;
  PcDrawDebugTextf(0x80008080, x, y, 0x10, "Scene Gobj drawn %d of %d",
                   g_unk009d1054.scene_gobjs_drawn, g_unk009d1054.scene_gobjs);
  y += line_height;
  PcDrawDebugTextf(0x80008080, x, y, 0x10, "Opaque Geoms drawn %d",
                   g_unk009d1054.opaque_geoms_drawn);
  y += line_height;
  PcDrawDebugTextf(0x80008080, x, y, 0x10, "Trans Geoms drawn %d",
                   g_unk009d1054.trans_geoms_drawn);
  y += line_height;
  PcDrawDebugTextf(0x80008080, x, y, 0x10, "Total 3d geoms drawn %d",
                   g_unk009d1054.geoms_drawn);
  y += line_height;
  PcDrawDebugTextf(0x80008080, x, y, 0x10, "Total DIP calls %d",
                   g_unk009d1054.indexed_primitive_calls);
  y += line_height;
  PcDrawDebugTextf(0x80008080, x, y, 0x10, "Total DP calls %d",
                   g_unk009d1054.primitive_calls);
  y += line_height;
  PcDrawDebugTextf(0x80008080, x, y, 0x10, "Blank 3d Gobjs drawn %d",
                   g_unk009d1054.blank_gobjs_drawn);
  NuQFntPopPrintMode();
  NuQFntPopCoordinateSystem();
  PcFrameStatsReset();
}

void PCDeviceSetGammaRamp(const void *ramp);

f32 FUN_0068fd60(f32 base, f32 exponent);

struct UnkD3DMatrix {
  f32 m[16];
  UnkD3DMatrix(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h, f32 i,
               f32 j, f32 k, f32 l, f32 m2, f32 n, f32 o, f32 p) {
    m[0] = a;
    m[1] = b;
    m[2] = c;
    m[3] = d;
    m[4] = e;
    m[5] = f;
    m[6] = g;
    m[7] = h;
    m[8] = i;
    m[9] = j;
    m[10] = k;
    m[11] = l;
    m[12] = m2;
    m[13] = n;
    m[14] = o;
    m[15] = p;
  }
};
extern "C" void PCDeviceSetTransform(i32 state, const void *matrix);

// FUNCTION: LEGOBATMAN 0x00529680
extern "C" void PCDeviceSetWorldIdentity(void) {
  static UnkD3DMatrix identity(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
                               0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
  PCDeviceSetTransform(0x100, &identity);
}

extern "C" void PCDeviceSetSamplerState(u32 stage, i32 state, u32 value);
extern u32 g_unk009d0978;

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
extern "C" void PCDeviceSetTexture(u32 stage, void *texture);
extern "C" void PCDeviceSetTextureStageState(u32 stage, u32 type, u32 value);

// FUNCTION: LEGOBATMAN 0x00529710
void PCDeviceSetDefaultRenderStates(void) {
  PCDeviceSetRenderState(0x89, 0);
  PCDeviceSetRenderState(7, 1);
  PCDeviceSetRenderState(0xe, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x13, 2);
  PCDeviceSetRenderState(0x14, 1);
  PCDeviceSetRenderState(0x18, 0);
  PCDeviceSetRenderState(0x19, 8);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(0x34, 0);
  for (i32 stage = 0; stage < 8; stage++) {
    PCDeviceSetSamplerState(stage, 5, 2);
    PCDeviceSetSamplerState(stage, 6, 2);
    PCDeviceSetSamplerState(stage, 7, 2);
  }
  PCDeviceSetTexture(0, 0);
  PCDeviceSetTexture(1, 0);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetTextureStageState(1, 1, 1);
  PCDeviceSetTextureStageState(1, 4, 1);
}

// FUNCTION: LEGOBATMAN 0x005297e0
extern "C" void PCDeviceResetSamplerDefaults(void) {
  u32 stage = 0;
  if (g_unk009d0978 == 0) {
    return;
  }
  do {
    PCDeviceSetSamplerState(stage, 5, 2);
    PCDeviceSetSamplerState(stage, 6, 2);
    PCDeviceSetSamplerState(stage, 7, 2);
    PCDeviceSetSamplerState(stage, 9, 0);
    ++stage;
  } while (stage != g_unk009d0978);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dApiCalls.cpp
// FUNCTION: LEGOBATMAN 0x00529830
extern "C" void PcSetGammaPower(f32 gamma) {
  u16 ramp[3][256];
  i32 i;
  for (i = 0; i != 256; ++i) {
    f32 level = i / 255.0;
    i32 value = FUN_0068fd60(level, gamma) * 65535.0;
    if (value >= 0xffff) {
      value = 0xffff;
    }
    value = value <= 0 ? 0 : value;
    ramp[0][i] = value;
    ramp[1][i] = value;
    ramp[2][i] = value;
  }
  PCDeviceSetGammaRamp(ramp);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dApiCalls.cpp
// FUNCTION: LEGOBATMAN 0x005298f0
extern "C" void PcSetGammaContrast(f32 gamma) {
  u16 ramp[3][256];
  i32 i;
  for (i = 0; i != 256; ++i) {
    f32 level = i / 255.0;
    i32 value;
    level = (level - 0.5) * gamma + 0.5;
    value = level * 65535.0;
    if (value >= 0xffff) {
      value = 0xffff;
    }
    value = value <= 0 ? 0 : value;
    ramp[0][i] = value;
    ramp[1][i] = value;
    ramp[2][i] = value;
  }
  PCDeviceSetGammaRamp(ramp);
}

extern i32 pc_value_009d5900;

struct KbOwnerView {
  i32 SetMouseCooperative(i32 value);
  void FUN_0051eb40();
};
extern KbOwnerView g_unk009d0888;

struct GammaRampView {
  unsigned short red[256];
  unsigned short green[256];
  unsigned short blue[256];
};
extern "C" void PCDeviceSetGammaRamp(const struct D3DGAMMARAMP *ramp);
extern i32 g_unk009d58f4;

// FUNCTION: LEGOBATMAN 0x005299b0
void SetGamma_005299b0(f32 gamma) {
  GammaRampView ramp;
  for (i32 i = 0; i != 256; i++) {
    f32 x = (f32)i / 255.0;
    f32 x2 = x * x;
    f32 y = x2 + (x - x2) * gamma;
    i32 v = (i32)(y * 65535.0);
    if (v >= 0xffff) {
      v = 0xffff;
    }
    v &= (v <= 0) - 1;
    ramp.blue[i] = ramp.green[i] = ramp.red[i] = (unsigned short)v;
  }
  NuThreadCriticalSectionBegin(g_unk009d58f4);
  PCDeviceSetGammaRamp(&ramp);
  NuThreadCriticalSectionEnd(g_unk009d58f4);
}

extern "C" void PCDeviceCreateTexture(u32 width, u32 height, u32 levels,
                                      u32 usage, i32 format, i32 pool,
                                      void **texture);

// D3DSURFACE_DESC
struct PC_TEXTURE_LEVEL_DESC {
  u8 data[0x20];
};
// The IDirect3DTexture9 slots that are used: GetLevelCount at 0x34,
// GetLevelDesc at 0x44.
struct PC_TEXTURE_RESOURCE {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual u32 __stdcall GetLevelCount();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual long __stdcall GetLevelDesc(u32 level, PC_TEXTURE_LEVEL_DESC *desc);
};

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOBATMAN 0x00529b00
extern "C" u32 PCTextureGetLevelCount(PC_TEXTURE_RESOURCE *texture) {
  return texture->GetLevelCount();
}

// FUNCTION: LEGOBATMAN 0x00529b10
extern "C" void PCTextureCreate(i32 format, u32 width, u32 height, u32 levels,
                                i32 render_target, void **texture) {
  if (render_target == 0) {
    PCDeviceCreateTexture(width, height, levels, 0, format, 1, texture);
  } else {
    PCDeviceCreateTexture(width, height, 1, 1, format, 0, texture);
  }
}

// FUNCTION: LEGOBATMAN 0x00529b60
extern "C" PC_TEXTURE_LEVEL_DESC *
PCTextureGetLevelDesc(PC_TEXTURE_RESOURCE *texture, u32 level) {
  // GLOBAL: LEGOBATMAN 0x009d594c
  static PC_TEXTURE_LEVEL_DESC description;
  if (texture != 0) {
    return texture->GetLevelDesc(level, &description) < 0 ? 0 : &description;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00529b90
void FUN_00529b90(void) { g_unk009d0888.FUN_0051eb40(); }

// FUNCTION: LEGOBATMAN 0x00529ba0
void Unk_00529ba0(void) {}

void FUN_0052fef0();

// FUNCTION: LEGOBATMAN 0x00529bb0
i32 FUN_00529bb0(void) {
  FUN_0052fef0();
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00529bc0
extern "C" i32 NudxInput_SetMouseExclusive(i32 value) {
  return g_unk009d0888.SetMouseCooperative(value);
}

// FUNCTION: LEGOBATMAN 0x00529bf0
void FUN_00529bf0(void) { g_d3dCoreGrab.FUN_0052d040(); }

// FUNCTION: LEGOBATMAN 0x00529c00
void FUN_00529c00(void) { g_d3dCoreGrab.FUN_0052e160(); }

// FUNCTION: LEGOBATMAN 0x00529c10
i32 PcGetValue009d5900(void) { return pc_value_009d5900; }

extern i32 pc_value_009d58fc;

// FUNCTION: LEGOBATMAN 0x00529c20
i32 PcGetValue009d58fc(void) { return pc_value_009d58fc; }
