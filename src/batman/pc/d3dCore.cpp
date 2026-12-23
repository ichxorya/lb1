// batman/pc/d3dCore.cpp (leaked __FILE__ anchor 0x0052bbf0). CNuConsole
// lives in another TU: PreInitialize does not know ExitNow never returns.

#include "../../nu2api/nucore/common.h"
#include "../../nu2api/nucore/numem.h"
#include <math.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#include "../../nu2api/nu2api_types.h"
#include "../../nu2api/nu3d/nu3d_types.h"
#include "../../nu2api/numath/nuinline_unk.h"
#include "../../nu2api/numath/numtx_inline_unk.h"
#include "../../nu2api/numath/nutrig_unk.h"
#include "../batman_types.h"
#include <d3d9.h>

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);
extern CD3DCoreGrabView g_d3dCoreGrab;
// GLOBAL: LEGOBATMAN 0x0094c070
extern i32 g_unk0094c070;

// FUNCTION: LEGOBATMAN 0x00529d40
void NudxFw_GrabThumbnailScreenshotAsBMP(int width, int height) {
  if (g_unk009d58fc != 0) {
    NuMemFreeFn(g_unk009d58fc, ".\\d3dApiCalls.cpp", 0x339);
  }
  g_unk009d58fc = 0;
  g_unk009d5900 = 0;
  g_unk009d5900 =
      g_d3dCoreGrab.SaveBackBufferAsBMPInMemory(width, height, &g_unk009d58fc);
}

// FUNCTION: LEGOBATMAN 0x00529d90
f32 FUN_00529d90(f32 x) { return cosf(x); }

// FUNCTION: LEGOBATMAN 0x00529db0
f32 FUN_00529db0(f32 x) { return sinf(x); }

// FUNCTION: LEGOBATMAN 0x00529dd0
static void Unk_00529dd0(...) {}
// The pointer argument makes VC8 keep the argument-less calls further down.
void Unk_HookUser_00529dd0(void *p) { Unk_00529dd0(p); }

// FUNCTION: LEGOBATMAN 0x00529de0
static void Unk_00529de0(...) {}
void Unk_HookUser_00529de0(void *p) { Unk_00529de0(p); }

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00529f00
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00529f60
static void NuVecMtxTransformInline(f32 *out, f32 *v, f32 *m);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00529df0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00529e90
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00529ea0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00529ec0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00529ee0
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);

class CD3DCore {
public:
  i32 FindNearestMode(unsigned int width, unsigned int height,
                      unsigned int depth) const;
  void SetNextDisplayMode(unsigned int width, unsigned int height,
                          unsigned int depth);
  i32 DetermineNominalAspectRatio(unsigned int width,
                                  unsigned int height) const;
  void PreInitialize();
  void FUN_0052c160();
  void FUN_0052c230();
  void FUN_0052ac00();
  void FUN_0052ada0();
  void FUN_0052af60();
  i32 FUN_0052afb0();
  void SetDepthSurfaceFrom(struct D3DSurfaceHolder *holder);
  i32 FUN_0052b020();
  i32 FUN_0052b050();
  void FUN_0052b070(char flag);
  void FUN_0052b0e0(char flag);
  void FUN_0052b1c0();
  void FUN_0052b200();
  void DrawGrid();
  void FUN_0052b2f0(char flag);
  void FUN_0052b370(char flag);
  void FUN_0052b3f0(char flag);
  void FUN_0052b470(f32 *mtx, f32 fov, f32 width, f32 depth, f32 farDepth,
                    char flag);
  void FUN_0052bb00(char a, char b, i32 mode);
  void SetViewport(const D3DVIEWPORT9 *vp);
  void ApplyAspectMode(i32 mode);
  void CopySurfaceTarget(char *target, D3DTEXTUREFILTERTYPE filter);
  i32 FUN_0052bac0();
  void FUN_0052b150(char *target, D3DTEXTUREFILTERTYPE filter);
  void FUN_0052ab90();
  void FUN_0052a870(i32 mode);
  void FUN_0052a890();
  void FUN_0052a9a0();
  void FUN_0052aab0();
  void FUN_0052ab20();
  i32 FUN_0052bae0();
  void FUN_0052d040();
  void FUN_0052b7b0();
  void FUN_0052b8b0();
  void FUN_0052d130(struct RtView *rt, i32 index);
  void FUN_0052bb90(i32 index, IDirect3DSurface9 *surface);
  i32 HaveVideoChangesPending();
  u32 FUN_0052bec0();
  bool FUN_0052d3f0();
  void FUN_0052ddc0(char skip);
  void FUN_0052df40(u32 color);
  void FUN_0052e2d0();
  void FUN_0052e160();
  void BuildDeviceFromResolution(i32 reposition);

  i32 f0;                   // 0x000
  IDirect3D9 *d3d;          // 0x004
  IDirect3DDevice9 *device; // 0x008
  u8 padc[0x10 - 0xc];
  u8 caps[0x130]; // 0x010, D3DCAPS9
  u32 back_width; // 0x140
  u8 pad144[0x178 - 0x144];
  D3DVIEWPORT9 viewport; // 0x178
  u8 pad190[0x1ac - 0x190];
  u8 identifier[0x450]; // 0x1ac, D3DADAPTER_IDENTIFIER9
  u8 pad5fc[0x608 - 0x5fc];
  D3DDISPLAYMODE desktop_mode; // 0x608
  i32 mode_count;              // 0x618
  D3DDISPLAYMODE *modes;       // 0x61c
  i32 current_mode;            // 0x620
  i32 nominal_aspect;          // 0x624
  f32 aspect;                  // 0x628
  i32 nominal_aspect2;         // 0x62c
  f32 aspect2;                 // 0x630
  u8 pad634[0x65c - 0x634];
  u8 flags65c; // 0x65c
  u8 pad65d[0x664 - 0x65d];
  u8 requested_windowed; // 0x664
  u8 pad665[3];
  i32 next_mode; // 0x668
  u8 next_vsync; // 0x66c
  u8 pad66d[3];
  i32 next_multisample; // 0x670
  u8 pad674[0x68c - 0x674];
  IDirect3DVertexDeclaration9 *position_uv_declaration; // 0x68c
  void *vb690;
  void *vb694;
  void *grid_vertex_buffer; // 0x698
  void *grid_index_buffer;  // 0x69c
  void *vb6a0;
  void *ib6a4;
  void *vb6a8;
  void *ib6ac;
  void *vb6b0;
  void *ib6b4;
  u8 pad6b8[0x6c4 - 0x6b8];
  u32 grid_vertex_count;   // 0x6c4
  u32 grid_triangle_count; // 0x6c8
  u32 f6cc;
  u32 f6d0;
  u32 f6d4;
  u32 f6d8;
  u32 f6dc;
  u32 f6e0;
  IDirect3DVertexDeclaration9 *screen_uv_declaration; // 0x6e4
  IDirect3DSurface9 *back_buffer;                     // 0x6e8
  u32 f6ec;
  u8 pad6f0[4];
  u32 f6f4;
  u8 pad6f8[4];
  u32 f6fc;
  u8 pad700[4];
  u32 f704;
  u8 pad708[0x720 - 0x708];
  IDirect3DSurface9 *current_surface;   // 0x720
  IDirect3DSurface9 *depth_surface_724; // 0x724
  u8 pad728[4];
  IDirect3DSurface9 *depth_surface_72c; // 0x72c
  u8 pad730[0x10];
  IDirect3DSurface9 *depth_surface_740; // 0x740
};

// GLOBAL: LEGOBATMAN 0x009d0380
extern CNuConsole g_nuConsole;

// TCS layout, from saga-pc nu2api/nuwin32/pcapi.h
typedef struct PC_WINDOW_OPTIONS { // size 0x460
  i32 context;                     // 0x000
  char file_name[1024];            // 0x004
  i32 device_width;                // 0x404
  i32 device_height;               // 0x408
  i32 client_width;                // 0x40c
  i32 client_height;               // 0x410
  i32 window_x;                    // 0x414
  i32 window_y;                    // 0x418
  i32 refresh_rate;                // 0x41c
  i32 multisample;                 // 0x420
  i32 aspect_mode;                 // 0x424
  i32 sfxvolume;                   // 0x428
  i32 musicvolume;                 // 0x42c
  i32 mastervolume;                // 0x430
  u8 musicenabled;                 // 0x434
  u8 unknown_435[3];               // 0x435
  i32 mousesensitivity;            // 0x438
  u8 inverty;                      // 0x43c
  u8 vibration;                    // 0x43d
  u8 unknown_43e[2];               // 0x43e
  i32 bloommethod;                 // 0x440
  i32 desiredbloommethod;          // 0x444
  u8 bloomenabled;                 // 0x448
  u8 unknown_449[3];               // 0x449
  i32 shadowmethod;                // 0x44c
  i32 desiredshadowmethod;         // 0x450
  u8 shadowsenabled;               // 0x454
  u8 speedblursupported;           // 0x455
  u8 speedblurenabled;             // 0x456
  u8 usehires;                     // 0x457
  u8 usehirespending;              // 0x458
  u8 option459;                    // 0x459
  u8 unknown_45a[2];               // 0x45a
  i32 forceshadermodel;            // 0x45c
#ifdef __cplusplus
  PC_WINDOW_OPTIONS();
  void SetWidth(i32 value);
  void SetHeight(i32 value);
  void SetDeviceWidth(i32 value);
  void SetDeviceHeight(i32 value);
  void SetRefresh(i32 value);
  void SetMultisample(i32 value);
  void SetSfxVolume(i32 value);
  void SetMusicVolume(i32 value);
  void SetMasterVolume(i32 value);

  i32 GetSfxVolume() { return sfxvolume; }

  i32 GetMusicVolume() { return musicvolume; }

  i32 GetMasterVolume() { return mastervolume; }

  i32 GetAspectMode() { return aspect_mode; }

  void SetMusicEnabled(u8 value);
  void SetBloomMethod(i32 value);
  void SetShadowMethod(i32 value);

  i32 GetShadowMethod() { return shadowmethod; }

  i32 GetForceShaderModel() { return forceshadermodel; }

  void SetSpeedBlurSupported(u8 value);
  void Save();
  void Defaults();
  void Validate();
  void InitializePath();
  void Load();
  void SetDesiredBloomMethod(i32 value);
  void SetDesiredShadowMethod(i32 value);
  i32 FUN_0052a050();
  void SetSpeedBlurEnabled(u8 value);
  void SetUseHires(u8 value);
  void SetOption459(u8 value);
  void SetWindowX(i32 value);
  void SetWindowY(i32 value);
  i32 GetDeviceWidth();
  i32 GetDeviceHeight();
  i32 GetRefresh();
  i32 GetMultisample();
  i32 GetBloomMethod();
  i32 GetDesiredBloomMethod();
  i32 GetDesiredShadowMethod();
  u8 GetSpeedBlurSupported();
  i32 GetClientWidth();
  i32 GetClientHeight();
  i32 GetWindowX();
  i32 GetWindowY();
  void SetMouseSensitivity(i32 value);
  void SetInvertY(u8 value);
  void SetVibration(u8 value);
  void SetForceShaderModel(i32 value);

  void SetAspectMode(i32);
  void SetShadowsEnabled(u8);
  void SetBloomEnabled(u8);
  void SetUseHiresPending(u8);
  u8 IsBloomEnabled();
  u8 AreShadowsEnabled();
  u8 IsSpeedBlurEnabled();
  u8 IsHiresEnabled();
  u8 IsHiresPending();
  u8 fun_00509080();
#endif
} PC_WINDOW_OPTIONS;

struct NUVEC4 {
  f32 x, y, z, w;
  void SetXYZW(f32 nx, f32 ny, f32 nz, f32 nw);
};

// FUNCTION: LEGOBATMAN 0x00529f70
void NUVEC4::SetXYZW(f32 nx, f32 ny, f32 nz, f32 nw) {
  x = nx;
  y = ny;
  z = nz;
  w = nw;
}

struct Unk_00529f90_s {
  Unk_00529f90_s *Get();
};

// FUNCTION: LEGOBATMAN 0x00529f90
Unk_00529f90_s *Unk_00529f90_s::Get() { return this; }

struct Unk_00529fa0_s {
  f32 m[16];
  Unk_00529fa0_s *Set(f32 *src);
};

// FUNCTION: LEGOBATMAN 0x00529fa0
Unk_00529fa0_s *Unk_00529fa0_s::Set(f32 *src) {
  NuMtxCopyInline(m, src);
  return this;
}

struct Unk_00529fb0_s {
  void Transform(nuvec_s *out, numtx_s *m);
};

// FUNCTION: LEGOBATMAN 0x00529fb0
void Unk_00529fb0_s::Transform(nuvec_s *out, numtx_s *m) {
  NuVecMtxTransform(out, (nuvec_s *)this, m);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/hardware_dispatch.cpp
// FUNCTION: LEGOBATMAN 0x00529fd0
i32 PC_WINDOW_OPTIONS::GetClientWidth() { return client_width; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/hardware_dispatch.cpp
// FUNCTION: LEGOBATMAN 0x00529fe0
i32 PC_WINDOW_OPTIONS::GetClientHeight() { return client_height; }

struct Unk_00529ff0_s {
  u8 unk_00[0x424];
  i32 value; // 0x424
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00529ff0
i32 Unk_00529ff0_s::Get() { return value; }

struct Unk_0052a000_s {
  u8 unk_00[0x428];
  u8 value; // 0x428
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x0052a000
u8 Unk_0052a000_s::Get() { return value; }

struct Unk_0052a010_s {
  u8 unk_00[0x42c];
  i32 value; // 0x42c
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0052a010
i32 Unk_0052a010_s::Get() { return value; }

struct Unk_0052a020_s {
  u8 unk_00[0x43c];
  i32 value; // 0x43c
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0052a020
i32 Unk_0052a020_s::Get() { return value; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x0052a030
u8 PC_WINDOW_OPTIONS::IsSpeedBlurEnabled() { return speedblurenabled; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x0052a040
u8 PC_WINDOW_OPTIONS::fun_00509080() { return option459; }

// FUNCTION: LEGOBATMAN 0x0052a050
i32 PC_WINDOW_OPTIONS::FUN_0052a050() {
  if (unknown_45a[0] && option459)
    return 1;
  return 0;
}

struct Unk_0052a070_s {
  u8 unk_00[0x45c];
  i32 value; // 0x45c
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0052a070
i32 Unk_0052a070_s::Get() { return value; }

struct Unk_0052a080_s {
  u8 unk_00[0x460];
  i32 value; // 0x460
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0052a080
i32 Unk_0052a080_s::Get() { return value; }

struct Unk_0052a090_s {
  u8 unk_00[0x468];
  i32 value; // 0x468
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0052a090
i32 Unk_0052a090_s::Get() { return value; }

struct Unk_0052a0a0_s {
  u8 unk_00[0x46c];
  i32 value; // 0x46c
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0052a0a0
i32 Unk_0052a0a0_s::Get() { return value; }

struct Unk_0052a0b0_s {
  u8 unk_00[0x471];
  u8 value; // 0x471
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x0052a0b0
u8 Unk_0052a0b0_s::Get() { return value; }

struct Unk_0052a0c0_s {
  u8 unk_00[0x473];
  u8 value; // 0x473
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x0052a0c0
u8 Unk_0052a0c0_s::Get() { return value; }

struct Unk_0052a0d0_s {
  u8 unk_00[0x475];
  u8 value; // 0x475
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x0052a0d0
u8 Unk_0052a0d0_s::Get() { return value; }

struct Unk_0052a0e0_s {
  u8 unk_00[0x477];
  u8 value; // 0x477
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x0052a0e0
u8 Unk_0052a0e0_s::Get() { return value; }

struct Unk_0052a0f0_s {
  u8 unk_00[0x479];
  u8 value; // 0x479
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x0052a0f0
u8 Unk_0052a0f0_s::Get() { return value; }

struct Unk_0052a100_s {
  u8 unk_00[0x47a];
  u8 value; // 0x47a
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x0052a100
u8 Unk_0052a100_s::Get() { return value; }

struct Unk_0052a110_s {
  u8 unk_00[0x488];
  u8 value; // 0x488
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x0052a110
u8 Unk_0052a110_s::Get() { return value; }

struct Unk_0052a120_s {
  u8 unk_00[0x48c];
  i32 value; // 0x48c
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0052a120
i32 Unk_0052a120_s::Get() { return value; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/pc_options.cpp
// FUNCTION: LEGOBATMAN 0x0052a130
void PC_WINDOW_OPTIONS::SetWidth(i32 value) { client_width = value; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/pc_options.cpp
// FUNCTION: LEGOBATMAN 0x0052a140
void PC_WINDOW_OPTIONS::SetHeight(i32 value) { client_height = value; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/pc_options.cpp
// FUNCTION: LEGOBATMAN 0x0052a150
void PC_WINDOW_OPTIONS::SetAspectMode(i32 value) { aspect_mode = value; }

struct Unk_0052a160_s {
  u8 unk_00[0x428];
  u8 value; // 0x428
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x0052a160
void Unk_0052a160_s::Set(u8 v) { value = v; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/pc_options.cpp
// FUNCTION: LEGOBATMAN 0x0052a170
void PC_WINDOW_OPTIONS::SetMusicVolume(i32 value) { musicvolume = value; }

struct Unk_0052a180_s {
  u8 unk_00[0x43c];
  i32 value; // 0x43c
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x0052a180
void Unk_0052a180_s::Set(i32 v) { value = v; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/pc_options.cpp
// FUNCTION: LEGOBATMAN 0x0052a190
void PC_WINDOW_OPTIONS::SetUseHiresPending(u8 value) {
  usehirespending = value;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/pc_options.cpp
// FUNCTION: LEGOBATMAN 0x0052a1a0
void PC_WINDOW_OPTIONS::SetOption459(u8 value) { option459 = value; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/pc_options.cpp
// FUNCTION: LEGOBATMAN 0x0052a1b0
void PC_WINDOW_OPTIONS::SetForceShaderModel(i32 value) {
  forceshadermodel = value;
}

// TCS layout, from saga-pc nu2api/nuwin32/d3dCore.h
struct PC_EFFECT_SURFACE {                 // size 0x1c
  struct GRAPHICS_RENDER_TEXTURE *texture; // 0x00
  u8 owns_texture; /* 0x05..0x07 alignment padding; no char arrays, so locals carry no /GS cookie */ // 0x04
  struct PC_TEXTURE_RESOURCE *surface;                   // 0x08
  u16 level;                                             // 0x0c
  u16 unknown_0e;                                        // 0x0e
  u32 face;                                              // 0x10
  u16 width;                                             // 0x14
  u16 height;                                            // 0x16
  i16 registry_index; /* 0x1a..0x1b alignment padding */ // 0x18
#ifdef __cplusplus
  PC_EFFECT_SURFACE();
  ~PC_EFFECT_SURFACE();
  void Reset();
  void Attach(struct GRAPHICS_RENDER_TEXTURE *, i32, bool);
  static void ReleaseResources();
  static void RestoreResources();
  struct GRAPHICS_RENDER_TEXTURE *GetTexture();
  u16 GetLevel();
  u32 GetFace();
  u16 GetWidth();
  u16 GetHeight();
  void CopyFrom(PC_EFFECT_SURFACE *source);
#endif
};

struct Unk_0052a1c0_s {
  u8 unk_00[0x468];
  i32 value; // 0x468
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x0052a1c0
void Unk_0052a1c0_s::Set(i32 v) { value = v; }

struct Unk_0052a1d0_s {
  u8 unk_00[0x470];
  u8 value; // 0x470
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x0052a1d0
void Unk_0052a1d0_s::Set(u8 v) { value = v; }

struct Unk_0052a1e0_s {
  u8 unk_00[0x471];
  u8 value; // 0x471
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x0052a1e0
void Unk_0052a1e0_s::Set(u8 v) { value = v; }

struct Unk_0052a1f0_s {
  u8 unk_00[0x473];
  u8 value; // 0x473
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x0052a1f0
void Unk_0052a1f0_s::Set(u8 v) { value = v; }

struct Unk_0052a200_s {
  u8 unk_00[0x475];
  u8 value; // 0x475
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x0052a200
void Unk_0052a200_s::Set(u8 v) { value = v; }

struct Unk_0052a210_s {
  u8 unk_00[0x477];
  u8 value; // 0x477
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x0052a210
void Unk_0052a210_s::Set(u8 v) { value = v; }

struct Unk_0052a220_s {
  u8 unk_00[0x479];
  u8 value; // 0x479
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x0052a220
void Unk_0052a220_s::Set(u8 v) { value = v; }

struct Unk_0052a230_s {
  u8 unk_00[0x8];
  i32 value; // 0x8
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0052a230
i32 Unk_0052a230_s::Get() { return value == 0; }

struct Unk_0052a270_s {
  u8 unk_00[0x66c];
  u8 value; // 0x66c
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x0052a270
void Unk_0052a270_s::Set(u8 v) { value = v; }

struct PCSettingsView3 {
  void SetV(i32 v);
  void FUN_00524330();
};
extern PCSettingsView3 g_PCSettings;
extern i32 g_unk0094c070;
extern i32 g_unkadf658;

// FUNCTION: LEGOBATMAN 0x0052a280
void CD3DCore::ApplyAspectMode(i32 mode) {
  g_PCSettings.SetV(mode);
  g_PCSettings.FUN_00524330();
  i32 v = g_unk0094c070;
  if (v == 3) {
    v = nominal_aspect2;
  }
  g_unkadf658 = v;
}

struct Unk_0052a2c0_s {
  u8 unk_00[0x674];
  u16 value; // 0x674
  void Set(u16 v);
};

// FUNCTION: LEGOBATMAN 0x0052a2c0
void Unk_0052a2c0_s::Set(u16 v) { value = v; }

struct Unk_0052a2d0_s {
  u8 unk_00[0x8];
  i32 value; // 0x8
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0052a2d0
i32 Unk_0052a2d0_s::Get() { return value; }

struct Unk_0052a2e0_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0052a2e0
i32 Unk_0052a2e0_s::Get() { return value; }

struct Unk_0052a2f0_s {
  u8 unk_00[0x8];
  i32 value; // 0x8
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0052a2f0
i32 Unk_0052a2f0_s::Get() { return value; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x0052a300
u16 PC_EFFECT_SURFACE::GetWidth() { return width; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x0052a310
u16 PC_EFFECT_SURFACE::GetHeight() { return height; }

// GLOBAL: LEGOBATMAN 0x009d10c4
extern i32 g_unk009d10c4;

// FUNCTION: LEGOBATMAN 0x0052a320
i32 FUN_0052a320() { return g_unk009d10c4; }

u32 FUN_00532460(void);

// FUNCTION: LEGOBATMAN 0x0052a330
i32 FUN_0052a330() {
  i32 r = FUN_00532460();
  if (r < 1) {
    r = 1;
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x0052a340
void FUN_0052a340() {}

// The whole CD3DCore layout as its constructor writes it.
struct CD3DCoreInit {
  u32 f0;
  u32 d3d;               // 0x004
  u32 device;            // 0x008
  i32 adapter;           // 0x00c
  u8 caps[0x130];        // 0x010
  u8 parameters[0x38];   // 0x140
  D3DVIEWPORT9 viewport; // 0x178
  u8 pad190[0x1a8 - 0x190];
  u32 f1a8;
  u8 identifier[0x44c]; // 0x1ac
  u32 device_type;      // 0x5f8
  u32 creation_flags;   // 0x5fc
  u8 f600;
  u32 present_result;          // 0x604
  D3DDISPLAYMODE desktop_mode; // 0x608
  u32 mode_count;              // 0x618
  void *modes;                 // 0x61c
  u32 current_mode;            // 0x620
  u32 aspect_mode;             // 0x624
  f32 aspect;                  // 0x628
  u32 aspect_mode2;            // 0x62c
  f32 aspect2;                 // 0x630
  u8 f634;
  u32 multisample_index; // 0x638
  u8 multisample_tested; // 0x63c
  i32 quality[5];        // 0x640
  u8 pad654[4];
  u32 f658;
  u32 f65c;
  u32 f660;
  u8 requested_windowed;      // 0x664
  u32 next_mode;              // 0x668
  u8 next_vsync;              // 0x66c
  u32 next_multisample;       // 0x670
  u16 requested_target_count; // 0x674
  u8 pad676[0x68c - 0x676];
  u32 buffers[12];        // 0x68c
  u32 grid_rows;          // 0x6bc
  u32 grid_columns;       // 0x6c0
  u32 counts[10];         // 0x6c4
  u32 textures[4];        // 0x6ec
  u32 target_surfaces[4]; // 0x6fc
  i32 target_kinds[4];    // 0x70c
  u16 target_count;       // 0x71c
  u32 surfaces[4];        // 0x720
  u32 target_cache[4];    // 0x730
  i32 f740;               // 0x740
  u32 f744;
  u32 f748;
  u32 f74c;
  u8 f750;
  u8 f751;

  CD3DCoreInit();
};

// FUNCTION: LEGOBATMAN 0x0052a350
CD3DCoreInit::CD3DCoreInit() {
  aspect = 1.3333334f;
  aspect2 = 1.3333334f;
  d3d = 0;
  device = 0;
  adapter = -1;
  f1a8 = 0;
  device_type = 1;
  creation_flags = 0;
  f600 = 0;
  present_result = 0;
  mode_count = 0;
  modes = 0;
  current_mode = 0;
  aspect_mode = 0;
  aspect_mode2 = 0;
  f634 = 0;
  multisample_index = 0;
  multisample_tested = 0;
  f65c = 0;
  f660 = 0;
  requested_windowed = 1;
  next_mode = 0;
  next_vsync = 0;
  next_multisample = 0;
  requested_target_count = 1;
  buffers[0] = 0;
  buffers[1] = 0;
  buffers[2] = 0;
  buffers[3] = 0;
  buffers[4] = 0;
  buffers[5] = 0;
  buffers[6] = 0;
  buffers[7] = 0;
  buffers[8] = 0;
  buffers[9] = 0;
  buffers[10] = 0;
  buffers[11] = 0;
  grid_rows = 1;
  grid_columns = 1;
  counts[0] = 0;
  counts[1] = 0;
  counts[2] = 0;
  counts[3] = 0;
  counts[4] = 0;
  counts[5] = 0;
  counts[6] = 0;
  counts[7] = 0;
  counts[8] = 0;
  counts[9] = 0;
  target_count = 1;
  surfaces[0] = 0;
  surfaces[1] = 0;
  surfaces[2] = 0;
  surfaces[3] = 0;
  f744 = 0;
  f748 = 0;
  f74c = 0;
  f750 = 1;
  f751 = 0;
  memset(identifier, 0, sizeof(identifier));
  memset(caps, 0, sizeof(caps));
  memset(parameters, 0, sizeof(parameters));
  memset(&viewport, 0, sizeof(viewport));
  memset(&desktop_mode, 0, sizeof(desktop_mode));
  *(i32 *)(parameters + 0x20) = requested_windowed;
  for (i32 i = 1; i != 5; ++i) {
    quality[i] = -1;
  }
  quality[0] = 0;
  f658 = 0;
  for (i32 j = 0; j != 4; ++j) {
    textures[j] = 0;
    target_surfaces[j] = 0;
    target_kinds[j] = -1;
    target_cache[j] = 0;
  }
  f740 = -1;
}

// TCS layout, from saga-pc nu2api/nuwin32/d3dCore.h; only the field the
// getter below reads is kept (full struct starts the CD3DCore globals).
typedef struct PC_DEVICE_BACKEND { // size 0x700
  u8 pad00[0x638];                 // 0x000
  i32 multisample_index;           // 0x638
  u8 multisample_enabled;          // 0x63c
  u8 pad3d[3];
  i32 multisample_quality[5]; // 0x640

  u32 GetMultisampleType();
  bool SupportsMultisample(i32 type);
} PC_DEVICE_BACKEND;

// GLOBAL: LEGOBATMAN 0x0094e040
extern u32 PCGraphicsMultisampleTypes[5];

typedef struct GRAPHICS_DISPLAY_MODE { // size 0x10
  u32 width;                           // 0x0
  u32 height;                          // 0x4
  u32 refresh_rate;                    // 0x8
  i32 format;                          // 0xc
} GRAPHICS_DISPLAY_MODE;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCore.cpp
// FUNCTION: LEGOBATMAN 0x0052a590
i32 FUN_0052a590(i32 a, i32 b) {
  Unk_00529de0(a, b);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0052a5b0
i32 PCGraphicsModeCompare(const void *left_ptr, const void *right_ptr) {
  const GRAPHICS_DISPLAY_MODE *left =
      static_cast<const GRAPHICS_DISPLAY_MODE *>(left_ptr);
  const GRAPHICS_DISPLAY_MODE *right =
      static_cast<const GRAPHICS_DISPLAY_MODE *>(right_ptr);
  if (left->width == 0 && left->height == 0 && left->refresh_rate == 0) {
    return 1;
  }
  if (right->width == 0 && right->height == 0 && right->refresh_rate == 0) {
    return -1;
  }
  if (left->width < right->width) {
    return -1;
  }
  if (left->width > right->width) {
    return 1;
  }
  if (left->height < right->height) {
    return -1;
  }
  if (left->height > right->height) {
    return 1;
  }
  if (left->refresh_rate < right->refresh_rate) {
    return -1;
  }
  return left->refresh_rate > right->refresh_rate;
}

// FUNCTION: LEGOBATMAN 0x0052a610
i32 CD3DCore::FindNearestMode(unsigned int width, unsigned int height,
                              unsigned int depth) const {
  u32 closest_width = 10000;
  u32 closest_height = 10000;
  u32 closest_refresh = 10000;
  u32 selected = 0;
  for (u32 i = 0; i != mode_count; ++i) {
    if (abs((i32)(modes[i].Width - width)) <=
        abs((i32)(closest_width - width))) {
      selected = i;
      closest_width = modes[i].Width;
    }
  }
  for (u32 i = 0; i != mode_count; ++i) {
    if (modes[i].Width == closest_width &&
        abs((i32)(modes[i].Height - height)) <=
            abs((i32)(closest_height - height))) {
      selected = i;
      closest_height = modes[i].Height;
    }
  }
  if (depth != 0) {
    for (u32 i = 0; i != mode_count; ++i) {
      if (modes[i].Width == closest_width &&
          modes[i].Height == closest_height &&
          abs((i32)(modes[i].RefreshRate - depth)) <=
              abs((i32)(closest_refresh - depth))) {
        selected = i;
        closest_refresh = modes[i].RefreshRate;
      }
    }
  }
  if (requested_windowed != 0) {
    if (modes[selected].Width != width) {
      modes[selected].Width = width;
    }
    if (modes[selected].Height != height) {
      modes[selected].Height = height;
    }
  }
  return selected;
}

// FUNCTION: LEGOBATMAN 0x0052a870
void CD3DCore::FUN_0052a870(i32 mode) {
  if (mode >= mode_count)
    mode = current_mode;
  next_mode = mode;
}

// FUNCTION: LEGOBATMAN 0x0052a890
void CD3DCore::FUN_0052a890() {
  u32 original = next_mode;
  i32 index = (i32)original;
  i32 visited = 0;
  while (visited != mode_count && modes[index].Width == modes[original].Width &&
         modes[index].Height == modes[original].Height) {
    ++index;
    if (index == mode_count) {
      index = 0;
    }
    ++visited;
  }
  i32 first = index;
  i32 selected = index;
  i32 reference = index;
  i32 closest = 1000;
  while (index < mode_count && modes[index].Width == modes[first].Width &&
         modes[index].Height == modes[first].Height) {
    if (modes[index].RefreshRate == modes[original].RefreshRate) {
      next_mode = index;
      return;
    }
    i32 difference =
        abs((i32)(modes[index].RefreshRate - modes[reference].RefreshRate));
    if (difference < closest) {
      closest = difference;
      selected = index;
      reference = index;
    }
    ++index;
  }
  next_mode = selected;
}

// FUNCTION: LEGOBATMAN 0x0052a9a0
void CD3DCore::FUN_0052a9a0() {
  u32 original = next_mode;
  i32 index = (i32)original;
  i32 visited = 0;
  while (visited < mode_count && modes[index].Width == modes[original].Width &&
         modes[index].Height == modes[original].Height) {
    --index;
    if (index < 0) {
      index = (i32)mode_count - 1;
    }
    ++visited;
  }
  i32 first = index;
  i32 selected = index;
  i32 reference = index;
  i32 closest = 1000;
  while (index >= 0 && modes[index].Width == modes[first].Width &&
         modes[index].Height == modes[first].Height) {
    if (modes[index].RefreshRate == modes[original].RefreshRate) {
      next_mode = (u32)index;
      return;
    }
    i32 difference =
        abs((i32)(modes[index].RefreshRate - modes[reference].RefreshRate));
    if (difference < closest) {
      closest = difference;
      selected = index;
      reference = index;
    }
    --index;
  }
  next_mode = (u32)selected;
}

// FUNCTION: LEGOBATMAN 0x0052aab0
void CD3DCore::FUN_0052aab0() {
  u32 original = next_mode;
  i32 index = (i32)original;
  for (i32 visited = 0; visited < mode_count; ++visited) {
    if (modes[index].Width == modes[original].Width &&
        modes[index].Height == modes[original].Height &&
        modes[index].RefreshRate != modes[original].RefreshRate) {
      next_mode = index;
      return;
    }
    ++index;
    if (index >= mode_count) {
      index = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0052ab20
void CD3DCore::FUN_0052ab20() {
  u32 original = next_mode;
  i32 index = (i32)original;
  for (i32 visited = 0; visited < mode_count; ++visited) {
    if (modes[index].Width == modes[original].Width &&
        modes[index].Height == modes[original].Height &&
        modes[index].RefreshRate != modes[original].RefreshRate) {
      next_mode = index;
      return;
    }
    --index;
    if (index < 0) {
      index = mode_count - 1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0052ab90
void CD3DCore::FUN_0052ab90() {
  char *p = (char *)this;
  *(u8 *)(p + 0x664) = *(i32 *)(p + 0x160) == 1;
  *(i32 *)(p + 0x668) = *(i32 *)(p + 0x620);
  *(u8 *)(p + 0x66c) = *(u8 *)(p + 0x634);
  *(i32 *)(p + 0x670) = *(i32 *)(p + 0x638);
}

// from saga-pc nu2api/nuwin32/d3dCore.cpp
// FUNCTION: LEGOBATMAN 0x0052abd0
u32 PC_DEVICE_BACKEND::GetMultisampleType() {
  return PCGraphicsMultisampleTypes[multisample_index];
}

struct Unk_0052abe0_s {
  u8 pad000[0x100];
  u16 f100; // 0x100
  u8 pad102[0x638 - 0x102];
  i32 f638; // 0x638
  u16 Unk_0052abe0();
};

// FUNCTION: LEGOBATMAN 0x0052abe0
u16 Unk_0052abe0_s::Unk_0052abe0() {
  if (f638 == 0 && g_unk009d10c4 >= 2) {
    return f100;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0052a240
bool PC_DEVICE_BACKEND::SupportsMultisample(i32 type) {
  return multisample_enabled && multisample_quality[type] != -1;
}

extern i32 g_unk02996110;
extern i32 g_unk00b10a10;
extern i32 g_unk009a1960;
extern i32 g_unk0094c07c;
void FUN_006f6e20();

extern u8 g_unk0094c0ba;
extern u8 g_unk0094c0bb;

// FUNCTION: LEGOBATMAN 0x0052ac00
void CD3DCore::FUN_0052ac00() {
  struct V {
    u8 p0[4];
    IDirect3D9 *d3d;
    u8 p8[0x1a8 - 8];
    u32 adapter;
    u8 p1ac[0x5d4 - 0x1ac];
    u32 vendor;
    u8 p5d8[0x5f8 - 0x5d8];
    u32 devtype;
    u8 p5fc[0x638 - 0x5fc];
    i32 f638;
    u8 p63c[0x744 - 0x63c];
    u32 f744;
    u32 f748;
    u32 f74c;
    u8 f750;
    u8 f751;
  };
  V *v = (V *)this;
  v->f744 = 0;
  v->f748 = 0x15;
  v->f74c = 0x4b;
  v->f750 = 1;
  v->f751 = 0;
  if (v->f638 == 0 && g_unk0094c0ba && g_unk0094c0bb) {
    if (v->vendor == 0x10de) {
      u32 fmts[2] = {0x5a544e49, 0x5a574152};
      for (u32 i = 0; i < 2; i++) {
        if (v->d3d->CheckDeviceFormat(v->adapter, (D3DDEVTYPE)v->devtype,
                                      (D3DFORMAT)0x16, 2, (D3DRESOURCETYPE)3,
                                      (D3DFORMAT)fmts[i]) >= 0) {
          v->f744 = fmts[i];
          v->f74c = fmts[i];
          v->f750 = 0;
          v->f751 = (i == 0);
          break;
        }
      }
      if (v->f750 == 0) {
        if (v->d3d->CheckDeviceFormat(v->adapter, (D3DDEVTYPE)v->devtype,
                                      (D3DFORMAT)0x16, 1, (D3DRESOURCETYPE)3,
                                      (D3DFORMAT)0x4c4c554e) >= 0) {
          v->f748 = 0x4c4c554e;
          return;
        }
      } else {
        return;
      }
    } else if (v->vendor == 0x1002) {
      IDirect3D9 *d = v->d3d;
      u32 dt = v->devtype;
      v->f744 = 0;
      if (d->CheckDeviceFormat(v->adapter, (D3DDEVTYPE)dt, (D3DFORMAT)0x16, 2,
                               (D3DRESOURCETYPE)3, (D3DFORMAT)0x34324644) < 0) {
        return;
      }
      v->f74c = 0x34324644;
      v->f750 = 0;
    } else {
      return;
    }
    i32 ok = v->d3d->CheckDeviceFormat(v->adapter, (D3DDEVTYPE)v->devtype,
                                       (D3DFORMAT)0x16, 1, (D3DRESOURCETYPE)3,
                                       (D3DFORMAT)0x17) >= 0;
    v->f748 = ok ? 0x17 : 0x15;
  }
}

extern void NuEffectTexDestroy(void *p);

#define D3DC_REL(o)                                                            \
  if (*(IUnknown **)((char *)this + o) != 0) {                                 \
    (*(IUnknown **)((char *)this + o))->Release();                             \
    *(IUnknown **)((char *)this + o) = 0;                                      \
  }

// FUNCTION: LEGOBATMAN 0x0052ada0
void CD3DCore::FUN_0052ada0() {
  D3DC_REL(0x6e8);
  D3DC_REL(0x724);
  D3DC_REL(0x690);
  D3DC_REL(0x694);
  D3DC_REL(0x698);
  D3DC_REL(0x69c);
  D3DC_REL(0x6a0);
  D3DC_REL(0x6a4);
  D3DC_REL(0x6b0);
  D3DC_REL(0x6b4);
  D3DC_REL(0x6a8);
  D3DC_REL(0x6ac);
  D3DC_REL(0x6b8);
  for (int i = 0; i < 4; i++) {
    D3DC_REL(0x6fc + i * 4);
    NuEffectTexDestroy(*(void **)((char *)this + 0x6ec + i * 4));
    *(void **)((char *)this + 0x6ec + i * 4) = 0;
    *(int *)((char *)this + 0x730 + i * 4) = 0;
  }
  *(int *)((char *)this + 0x740) = -1;
  D3DC_REL(0x72c);
  NuEffectTexDestroy(*(void **)((char *)this + 0x728));
  *(void **)((char *)this + 0x728) = 0;
}

// FUNCTION: LEGOBATMAN 0x0052af60
void CD3DCore::FUN_0052af60() {
  g_unk02996110 = 0;
  g_unk00b10a10 = -1;
  g_unk009a1960 = -1;
  device->BeginScene();
  if (((D3DADAPTER_IDENTIFIER9 *)identifier)->VendorId == 0x10de &&
      g_unk0094c07c > 1) {
    FUN_006f6e20();
  }
}

// FUNCTION: LEGOBATMAN 0x0052afb0
i32 CD3DCore::FUN_0052afb0() { return device->EndScene(); }

extern "C" void PCDeviceSetVertexDeclaration(IDirect3DVertexDeclaration9 *decl);
extern "C" void PCDeviceSetStreamSource(u32 stream, void *buffer, u32 offset,
                                        u32 stride);
extern "C" void PCDeviceSetIndices(void *indices);
extern "C" void PCDeviceDrawIndexedPrimitive(i32 type, i32 base_vertex,
                                             u32 minimum_vertex,
                                             u32 vertex_count, u32 start_index,
                                             u32 primitive_count);

struct D3DSurfaceHolder {
  u8 pad0[8];
  IDirect3DSurface9 *surface;
};

// FUNCTION: LEGOBATMAN 0x0052afc0
void CD3DCore::SetDepthSurfaceFrom(D3DSurfaceHolder *holder) {
  if (holder != 0 && holder->surface != 0) {
    if (depth_surface_740 != holder->surface) {
      device->SetDepthStencilSurface(holder->surface);
      depth_surface_740 = holder->surface;
    }
  } else if (depth_surface_740 != 0) {
    device->SetDepthStencilSurface(0);
    depth_surface_740 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0052b020
i32 CD3DCore::FUN_0052b020() {
  if (depth_surface_72c != 0) {
    return device->SetDepthStencilSurface(depth_surface_72c);
  }
  return device->SetDepthStencilSurface(depth_surface_724);
}

// FUNCTION: LEGOBATMAN 0x0052b050
i32 CD3DCore::FUN_0052b050() {
  return device->SetDepthStencilSurface(depth_surface_724);
}

struct Unk6e5270View;
void SetUnk6e5270Value(Unk6e5270View *p);

// FUNCTION: LEGOBATMAN 0x0052b070
void CD3DCore::FUN_0052b070(char flag) {
  char *p = (char *)this;
  if (*(i32 *)(p + 0x6fc) != 0)
    SetUnk6e5270Value(*(Unk6e5270View **)(p + 0x6ec));
  if (flag == 0) {
    if (*(i32 *)(p + 0x700) != 0)
      SetUnk6e5270Value(*(Unk6e5270View **)(p + 0x6f0));
    if (*(i32 *)(p + 0x704) != 0)
      SetUnk6e5270Value(*(Unk6e5270View **)(p + 0x6f4));
    if (*(i32 *)(p + 0x708) != 0)
      SetUnk6e5270Value(*(Unk6e5270View **)(p + 0x6f8));
  }
}

void SetUnk6e5290Value(Unk6e5270View *p);

// FUNCTION: LEGOBATMAN 0x0052b0e0
void CD3DCore::FUN_0052b0e0(char flag) {
  char *p = (char *)this;
  if (*(i32 *)(p + 0x6fc) != 0)
    SetUnk6e5290Value(*(Unk6e5270View **)(p + 0x6ec));
  if (flag == 0) {
    if (*(i32 *)(p + 0x700) != 0)
      SetUnk6e5290Value(*(Unk6e5270View **)(p + 0x6f0));
    if (*(i32 *)(p + 0x704) != 0)
      SetUnk6e5290Value(*(Unk6e5270View **)(p + 0x6f4));
    if (*(i32 *)(p + 0x708) != 0)
      SetUnk6e5290Value(*(Unk6e5270View **)(p + 0x6f8));
  }
}

// FUNCTION: LEGOBATMAN 0x0052b150
void CD3DCore::FUN_0052b150(char *target, D3DTEXTUREFILTERTYPE filter) {
  char *p = (char *)this;
  IDirect3DSurface9 *src = *(IDirect3DSurface9 **)(p + 0x6fc);
  if (*(i32 *)(p + 0x638) != 0 || src == 0)
    src = *(IDirect3DSurface9 **)(p + 0x6e8);
  device->StretchRect(src, 0, *(IDirect3DSurface9 **)(target + 8), 0, filter);
}

// FUNCTION: LEGOBATMAN 0x0052b190
void CD3DCore::CopySurfaceTarget(char *target, D3DTEXTUREFILTERTYPE filter) {
  device->StretchRect(*(IDirect3DSurface9 **)((char *)this + 0x6e8), 0,
                      *(IDirect3DSurface9 **)(target + 8), 0, filter);
}

// FUNCTION: LEGOBATMAN 0x0052b1c0
void CD3DCore::FUN_0052b1c0() {
  u32 t = f6ec;
  f6ec = f6f4;
  f6f4 = t;
  t = f6fc;
  f6fc = f704;
  f704 = t;
}

extern "C" void PCDeviceDrawPrimitive(D3DPRIMITIVETYPE type, u32 start,
                                      u32 count);
void Unk_006ea580(i32 *width, i32 *height);

// FUNCTION: LEGOBATMAN 0x0052b200
void CD3DCore::FUN_0052b200() {
  i32 width;
  i32 height;
  PCDeviceSetVertexDeclaration(position_uv_declaration);
  Unk_006ea580(&width, &height);
  if (width == height) {
    u32 size = 0x800;
    i32 level = 0;
    do {
      if (size <= (u32)width)
        break;
      level++;
      size >>= 1;
    } while (level != 12);
    PCDeviceSetStreamSource(0, vb694, 0, 0x18);
    PCDeviceDrawPrimitive((D3DPRIMITIVETYPE)4, level * 3, 1);
  } else {
    PCDeviceSetStreamSource(0, vb690, 0, 0x18);
    PCDeviceDrawPrimitive((D3DPRIMITIVETYPE)4, 0, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x0052b2a0
void CD3DCore::DrawGrid() {
  PCDeviceSetVertexDeclaration(position_uv_declaration);
  PCDeviceSetStreamSource(0, grid_vertex_buffer, 0, 0x18);
  PCDeviceSetIndices(grid_index_buffer);
  PCDeviceDrawIndexedPrimitive(4, 0, 0, grid_vertex_count, 0,
                               grid_triangle_count);
}

extern "C" void PCDeviceSetFVFPc(DWORD fvf);
extern "C" void PCDeviceSetRenderState(i32 state, u32 value);

// FUNCTION: LEGOBATMAN 0x0052b2f0
void CD3DCore::FUN_0052b2f0(char flag) {
  PCDeviceSetFVFPc(2);
  if (flag) {
    PCDeviceSetRenderState(8, 2);
  }
  PCDeviceSetStreamSource(0, vb6a8, 0, 0xc);
  PCDeviceSetIndices(ib6ac);
  PCDeviceDrawIndexedPrimitive(4, 0, 0, f6d4, 0, f6d8);
  if (flag) {
    PCDeviceSetRenderState(8, 3);
  }
}

// FUNCTION: LEGOBATMAN 0x0052b370
void CD3DCore::FUN_0052b370(char flag) {
  PCDeviceSetFVFPc(2);
  if (flag) {
    PCDeviceSetRenderState(8, 2);
  }
  PCDeviceSetStreamSource(0, vb6b0, 0, 0xc);
  PCDeviceSetIndices(ib6b4);
  PCDeviceDrawIndexedPrimitive(4, 0, 0, f6dc, 0, f6e0);
  if (flag) {
    PCDeviceSetRenderState(8, 3);
  }
}

// FUNCTION: LEGOBATMAN 0x0052b3f0
void CD3DCore::FUN_0052b3f0(char flag) {
  PCDeviceSetFVFPc(2);
  if (flag) {
    PCDeviceSetRenderState(8, 2);
  }
  PCDeviceSetStreamSource(0, vb6a0, 0, 0xc);
  PCDeviceSetIndices(ib6a4);
  PCDeviceDrawIndexedPrimitive(4, 0, 0, f6cc, 0, f6d0);
  if (flag) {
    PCDeviceSetRenderState(8, 3);
  }
}

struct Unk_VtObj2;
void FUN_005314f0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o);
struct Unk_VtObj;
i32 FUN_00531520(Unk_VtObj *o);
// GLOBAL: LEGOBATMAN 0x00851018
extern f64 g_unk00851018;
// GLOBAL: LEGOBATMAN 0x00856f30
extern f64 g_unk00856f30;

// STUB: LEGOBATMAN 0x0052b470
void CD3DCore::FUN_0052b470(f32 *mtx, f32 fov, f32 width, f32 depth,
                            f32 farDepth, char flag) {
  f32 *lock;
  f32 *v;
  f32 half;
  f32 w;
  f32 r;
  __declspec(align(16)) f32 m[16];
  f64 t;
  f32 *p;
  i32 n;
  i32 ang;
  if (flag == 0) {
    half = (f32)(fov * g_unk00851018);
    ang = (i32)(half * g_unk00856f30);
    t = NuSinApprox(ang) * depth;
    half = (f32)(t / NuSinApprox(ang + 0x4000));
    w = half * width;
    r = farDepth / depth;
    lock = 0;
    FUN_005314f0(0, 0, (i32)&lock, 0x2000,
                 *(Unk_VtObj2 **)((u8 *)this + 0x6b8));
    v = lock;
    ((NUVEC4 *)v)[0].SetXYZW(-w, -half, depth, 1.0f);
    ((NUVEC4 *)v)[1].SetXYZW(-w, half, depth, 1.0f);
    ((NUVEC4 *)v)[2].SetXYZW(w, half, depth, 1.0f);
    ((NUVEC4 *)v)[3].SetXYZW(w, -half, depth, 1.0f);
    {
      f32 t0[4];
      NuVecScaleInline(t0, v, r);
      NuVec4Copy(v + 0x10, t0);
    }
    {
      f32 t1[4];
      t1[0] = r * v[4];
      t1[1] = v[5] * r;
      t1[2] = v[6] * r;
      NuVec4Copy(v + 0x14, t1);
    }
    {
      f32 t2[4];
      NuVecScaleInline(t2, v + 8, r);
      NuVec4Copy(v + 0x18, t2);
    }
    {
      f32 t3[4];
      NuVecScaleInline(t3, v + 0xc, r);
      NuVec4Copy(v + 0x1c, t3);
    }
    p = v;
    n = 8;
    do {
      p[3] = 1.0f;
      m[0] = mtx[0];
      m[1] = mtx[1];
      m[2] = mtx[2];
      m[3] = mtx[3];
      m[4] = mtx[4];
      m[5] = mtx[5];
      m[6] = mtx[6];
      m[7] = mtx[7];
      m[8] = mtx[8];
      m[9] = mtx[9];
      m[10] = mtx[10];
      m[11] = mtx[11];
      m[12] = mtx[12];
      m[13] = mtx[13];
      m[14] = mtx[14];
      m[15] = mtx[15];
      NuVecMtxTransformInline(p, p, m);
      p += 4;
      n--;
    } while (n != 0);
    FUN_00531520(*(Unk_VtObj **)((u8 *)this + 0x6b8));
  }
  PCDeviceSetFVFPc(0x4002);
  PCDeviceSetStreamSource(0, *(void **)((u8 *)this + 0x6b8), 0, 0x10);
  PCDeviceSetIndices(ib6ac);
  PCDeviceDrawIndexedPrimitive(4, 0, 0, 8, 0, 0xc);
}

// FUNCTION: LEGOBATMAN 0x0052b750
void CD3DCore::SetViewport(const D3DVIEWPORT9 *vp) {
  device->SetViewport(vp);
  viewport = *vp;
}

extern i32 g_unk029f3f74, g_unk029f3f78;
void Unk_0071a200(f32 a, f32 b);
void NuVpSetPosition(f32 x, f32 y);
void NuVpSetSize2(f32 width, f32 height);
void FUN_006ed9a0(void);
extern "C" void NuVpSubmit(const void *viewport);

// FUNCTION: LEGOBATMAN 0x0052b7b0
void CD3DCore::FUN_0052b7b0() {
  viewport.X = 0;
  viewport.Y = 0;
  viewport.Width = g_unk029f3f74;
  viewport.Height = g_unk029f3f78;
  viewport.MinZ = 0.0f;
  viewport.MaxZ = 1.0f;
  Unk_0071a200(0.0f, 1.0f);
  f32 y = (f32)viewport.Y * 16.0;
  NuVpSetPosition((f32)viewport.X * 16.0, y);
  NuVpSetSize2(640.0f, 224.0f);
  FUN_006ed9a0();
  viewport.X = 0;
  viewport.Y = 0;
  viewport.Width = g_unk029f3f74;
  viewport.Height = g_unk029f3f78;
  viewport.MinZ = 0.0f;
  viewport.MaxZ = 1.0f;
  NuVpSubmit(&viewport);
}

struct Unk52b8b0Settings {
  void SetFlag(bool v);
};
struct Unk52b8b0View {
  u8 p0[0x638];
  i32 f638;
  u8 p63c[0x65c - 0x63c];
  u32 f65c;
  u32 f660;
  u8 p664[0x674 - 0x664];
  u16 f674;
  u8 p676[0x70c - 0x676];
  u32 list[14];
  u32 f744;
};
// GLOBAL: LEGOBATMAN 0x0094c096
extern u8 g_unk0094c096;
// GLOBAL: LEGOBATMAN 0x0094c098
extern u8 g_unk0094c098;
// GLOBAL: LEGOBATMAN 0x0094c099
extern u8 g_unk0094c099;
// GLOBAL: LEGOBATMAN 0x0094c09c
extern i32 g_shadowMethod;
// GLOBAL: LEGOBATMAN 0x0094c0a8
extern i32 g_unk0094c0a8;
// GLOBAL: LEGOBATMAN 0x0094c0ac
extern i32 g_unk0094c0ac;
// GLOBAL: LEGOBATMAN 0x0094c0b0
extern u8 g_unk0094c0b0;
// GLOBAL: LEGOBATMAN 0x0094c0b1
extern u8 g_unk0094c0b1;
// GLOBAL: LEGOBATMAN 0x0094c0b3
extern u8 g_unk0094c0b3;
// GLOBAL: LEGOBATMAN 0x0094c0b5
extern u8 g_unk0094c0b5;
// GLOBAL: LEGOBATMAN 0x0094c0b7
extern u8 g_unk0094c0b7;
// GLOBAL: LEGOBATMAN 0x0094c0b9
extern u8 g_unk0094c0b9;
// GLOBAL: LEGOBATMAN 0x0094c0bb
extern u8 g_unk0094c0bb;

// FUNCTION: LEGOBATMAN 0x0052b8b0
void CD3DCore::FUN_0052b8b0() {
  Unk52b8b0View *v = (Unk52b8b0View *)this;
  u32 n;
  ((Unk52b8b0Settings *)&g_PCSettings)->SetFlag(true);
  g_unk0094c098 = 1;
  g_unk0094c099 = 1;
  g_unk0094c0a8 = g_unk0094c0ac;
  g_unk0094c0b1 = 1;
  g_unk0094c0b3 = 1;
  g_unk0094c0b5 = 1;
  g_unk0094c0b7 = 1;
  g_unk0094c0b9 = 0;
  if (g_unk0094c0bb != 0) {
    g_shadowMethod = 2;
    g_unk0094c0a8 = 2;
  } else {
    g_shadowMethod = 1;
    if (g_unk0094c0a8 == 2) {
      g_unk0094c0a8 = 1;
    }
    g_unk0094c0b0 = 0;
    g_unk0094c099 = 0;
    g_unk0094c0b5 = 0;
    g_unk0094c0b7 = 0;
    g_unk0094c098 = 0;
    g_unk0094c0b3 = 0;
  }
  if (g_unk009d10c4 <= 2) {
    if (g_shadowMethod > 1) {
      g_shadowMethod = 1;
    }
    g_unk0094c099 = 0;
    if (g_unk0094c0a8 >= 2) {
      g_unk0094c0a8 = 1;
      g_unk0094c0b0 = 0;
    }
  }
  if (v->f638 != 0) {
    if (g_shadowMethod > 1) {
      g_shadowMethod = 0;
    }
    g_unk0094c099 = 0;
    if (g_unk0094c0a8 >= 2) {
      g_unk0094c0a8 = 0;
      g_unk0094c0b0 = 0;
    }
  }
  v->f65c = 1;
  v->f660 = 1;
  if (g_shadowMethod == 2 || g_unk0094c0a8 >= 2) {
    v->f65c = 0x21;
    v->f660 = 0x33;
  }
  if (g_unk0094c096 != 0) {
    v->f65c |= 4;
  }
  if (g_unk0094c0b1 != 0) {
    v->f65c |= 0x80;
  }
  if (g_unk0094c0b3 != 0) {
    v->f65c |= 0x200;
  }
  if (g_unk0094c0b9 != 0) {
    v->f65c |= 0x40;
  }
  if (g_unk0094c0b5 != 0) {
    v->f65c |= 0x100;
  }
  if (g_unk0094c0b7 != 0) {
    v->f65c |= 0x400;
  }
  if (g_unk0094c099 != 0) {
    v->f65c |= 8;
    v->f660 |= 0x10;
  }
  n = 0;
  if (v->f638 == 0) {
    v->list[0] = 0;
    n = 1;
  }
  if (v->f660 & 2) {
    v->list[n] = 1;
    n++;
  }
  if (v->f660 & 0x20) {
    v->list[n] = 3;
    n++;
  }
  if ((v->f660 & 0x10) && v->f744 == 0) {
    v->list[n] = 4;
    n++;
  }
  v->f674 = (u16)n;
  g_PCSettings.FUN_00524330();
}

// FUNCTION: LEGOBATMAN 0x0052bac0
i32 CD3DCore::FUN_0052bac0() {
  i32 r = 0;
  if (flags65c & 0x20)
    r = 0x10;
  return r;
}

// FUNCTION: LEGOBATMAN 0x0052bae0
i32 CD3DCore::FUN_0052bae0() {
  i32 r = 0;
  if (flags65c & 0x20)
    r = 1;
  return r;
}

extern i32 g_unk009d10c4;

// FUNCTION: LEGOBATMAN 0x0052bb00
void CD3DCore::FUN_0052bb00(char a, char b, i32 mode) {
  if (mode == 0 || *(u16 *)((u8 *)this + 0x71c) != 1) {
    u32 v = 0;
    if (a == 0) {
      v = 7;
    }
    if (b == 0) {
      v |= 8;
    }
    switch (mode) {
    case 0:
      PCDeviceSetRenderState(0xa8, v);
      break;
    case 1:
      PCDeviceSetRenderState(0xbe, v);
      break;
    case 3:
      PCDeviceSetRenderState(0xbf, v);
      break;
    case 4:
      PCDeviceSetRenderState(0xc0, v);
      break;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0052bb90
void CD3DCore::FUN_0052bb90(i32 index, IDirect3DSurface9 *surface) {
  u16 count;
  if (*(i32 *)((u8 *)this + 0x638) == 0 && g_unk009d10c4 >= 2) {
    count = *(u16 *)((u8 *)this + 0x100);
  } else {
    count = 1;
  }
  if (index <= (i32)count - 1) {
    IDirect3DSurface9 **slots = (IDirect3DSurface9 **)((u8 *)this + 0x730);
    if (slots[index] != surface) {
      slots[index] = surface;
      device->SetRenderTarget(index, surface);
    }
  }
}

struct ID3DXBuffer : public IUnknown {
  virtual void *STDMETHODCALLTYPE GetBufferPointer() = 0;
  virtual DWORD STDMETHODCALLTYPE GetBufferSize() = 0;
};
extern "C" HRESULT WINAPI D3DXSaveSurfaceToFileInMemory(
    ID3DXBuffer **buffer, i32 format, IDirect3DSurface9 *surface,
    const PALETTEENTRY *palette, const RECT *rect);
extern "C" void *NuMemAllocFn(int size, const char *file, int line);

struct CD3DCoreRes {
  char pad0[0x160];
  i32 f160;
  char pad9[0x618 - 0x164];
  i32 f618;
  char pad1[4];
  i32 f620;
  char pad2[0x62c - 0x624];
  i32 f62c;
  char pad3[0x634 - 0x630];
  u8 f634;
  char pad10[3];
  i32 f638;
  char pad11[0x664 - 0x63c];
  u8 f664;
  char pad4[3];
  i32 f668;
  u8 f66c;
  char pad5[3];
  i32 f670;
  u16 f674;
  u8 f676;
  char pad6;
  i32 f678;
  u8 f67c;
  char pad7[3];
  i32 f680;
  u16 f684;
  char pad8[2];
  i32 f688;
  char pad12[0x71c - 0x68c];
  u16 f71c;
  void BuildDeviceFromResolution(int);
  void FUN_0052e230();
  void SaveSettings();
};

// FUNCTION: LEGOBATMAN 0x0052be00
void CD3DCoreRes::SaveSettings() {
  f676 = f160 == 1;
  f678 = f620;
  f67c = f634;
  f680 = f638;
  f684 = f71c;
  f688 = g_unk0094c070;
}

// Screenshot as an in-memory BMP, returning its size.
// FUNCTION: LEGOBATMAN 0x0052bbf0
int CD3DCoreGrabView::SaveBackBufferAsBMPInMemory(int width, int height,
                                                  void **bitmap) {
  CD3DCore *core = (CD3DCore *)this;
  if (width == 0) {
    width = core->back_width;
  }
  if (height == 0) {
    f32 aspect;
    switch (g_unk0094c070) {
    case 0:
      aspect = 1.3333334f;
      break;
    case 1:
      aspect = 1.7777778f;
      break;
    case 2:
      aspect = 1.6f;
      break;
    case 3:
      aspect = core->aspect2;
      break;
    default:
      aspect = 1.3333334f;
      break;
    }
    height = (u32)((f32)(u32)width / aspect);
  }
  u32 size = 0;
  IDirect3DSurface9 *target = NULL;
  IDirect3DSurface9 *copy = NULL;
  ID3DXBuffer *buffer;
  if (SUCCEEDED(core->device->CreateRenderTarget(width, height, D3DFMT_A8R8G8B8,
                                                 D3DMULTISAMPLE_NONE, 0, FALSE,
                                                 &target, NULL)) &&
      target != NULL) {
    if (SUCCEEDED(core->device->CreateOffscreenPlainSurface(
            width, height, D3DFMT_A8R8G8B8, D3DPOOL_SYSTEMMEM, &copy, NULL)) &&
        copy != NULL &&
        SUCCEEDED(core->device->StretchRect(core->current_surface, NULL, target,
                                            NULL, D3DTEXF_LINEAR)) &&
        SUCCEEDED(core->device->GetRenderTargetData(target, copy))) {
      buffer = NULL;
      if (SUCCEEDED(
              D3DXSaveSurfaceToFileInMemory(&buffer, 0, copy, NULL, NULL))) {
        *bitmap =
            NuMemAllocFn(buffer->GetBufferSize(), ".\\d3dCore.cpp", 0xc70);
        NuMemCpy(*bitmap, buffer->GetBufferPointer(), buffer->GetBufferSize());
        size = buffer->GetBufferSize();
      }
    }
  }
  if (target != NULL) {
    target->Release();
    target = NULL;
  }
  if (copy != NULL) {
    copy->Release();
    copy = NULL;
  }
  if (buffer != NULL) {
    buffer->Release();
  }
  return size;
}

// FUNCTION: LEGOBATMAN 0x0052be50
i32 CD3DCore::HaveVideoChangesPending() {
  u8 *p = (u8 *)this;
  if (p[0x664] == (*(i32 *)(p + 0x160) == 1) &&
      *(i32 *)(p + 0x668) == *(i32 *)(p + 0x620) && p[0x66c] == p[0x634] &&
      *(i32 *)(p + 0x670) == *(i32 *)(p + 0x638) &&
      *(u16 *)(p + 0x674) == *(u16 *)(p + 0x71c)) {
    return 0;
  }
  return 1;
}

i32 FUN_0053249a();
void FUN_0053251a(i32 code, char *msg);
i32 FUN_00532526(i32 handle, u32 *info);
i32 FUN_0053253e(u32 *buf, u32 *out);
i32 FUN_00532538(u32 *buf, u32 *out);
i32 FUN_00532688(void *dev, u32 *a);
i32 FUN_0053267c(void *dev, u32 *b);
i32 FUN_00532682(void *dev, i32 v);

struct Unk52bec0Info {
  u32 ver;
  u32 drvVersion;
  u32 bldChangeListNum;
  char szBuildBranchString[64];
  char szAdapterString[64];
};

// FUNCTION: LEGOBATMAN 0x0052beb0
u8 Unk_0052beb0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x0052bec0
u32 CD3DCore::FUN_0052bec0() {
  u32 buf2[64];
  u32 buf1[64];
  char msg[64];
  Unk52bec0Info info;
  u32 x;
  u32 y;
  u32 r;
  r = FUN_0053249a();
  if (r != 0) {
    FUN_0053251a(r, msg);
    return 1;
  }
  memset(&info.drvVersion, 0, 0x88);
  info.ver = 0x1008c;
  r = FUN_00532526(0, (u32 *)&info);
  if (r != 0) {
    FUN_0053251a(r, msg);
    return 1;
  }
  r = FUN_0053253e(buf1, &y);
  if (r != 0) {
    FUN_0053251a(r, msg);
    return 1;
  }
  r = FUN_00532538(buf2, &x);
  if (r != 0) {
    FUN_0053251a(r, msg);
    return 1;
  }
  if (y < x) {
    u32 a[4] = {0};
    u32 b[3] = {0};
    a[0] = 0x10010;
    r = FUN_00532688(device, a);
    if (r != 0) {
      FUN_0053251a(r, msg);
    }
    b[0] = 0x1000c;
    r = FUN_0053267c(device, b);
    if (r != 0) {
      FUN_0053251a(r, msg);
    }
    r = FUN_00532682(device, 1);
    if (r != 0) {
      FUN_0053251a(r, msg);
    }
    a[0] = 0x10010;
    r = FUN_00532688(device, a);
    if (r != 0) {
      FUN_0053251a(r, msg);
    }
    b[0] = 0x1000c;
    r = FUN_0053267c(device, b);
    if (r != 0) {
      FUN_0053251a(r, msg);
    }
    if (b[1] == 1) {
      return x;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0052c090
i32 FUN_0052c090() {
  i32 r = FUN_00532460();
  if (r < 1) {
    r = 1;
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x0052c0a0
void CD3DCore::PreInitialize() {
  d3d = Direct3DCreate9(D3D_SDK_VERSION);
  if (d3d == NULL)
    g_nuConsole.ExitNow("Failed to initialize DirectX");
  d3d->GetDeviceCaps(0, D3DDEVTYPE_HAL, (D3DCAPS9 *)caps);
  d3d->GetAdapterIdentifier(0, 0, (D3DADAPTER_IDENTIFIER9 *)identifier);
  d3d->GetAdapterDisplayMode(0, &desktop_mode);
  u32 width = desktop_mode.Width;
  u32 height = desktop_mode.Height;
  nominal_aspect = DetermineNominalAspectRatio(width, height);
  f32 ratio = (f32)width / (f32)height;
  nominal_aspect2 = nominal_aspect;
  aspect = ratio;
  aspect2 = ratio;
}

extern void FUN_005328b6();
extern "C" void FUN_0073d2ca(void *p);

// FUNCTION: LEGOBATMAN 0x0052c160
void CD3DCore::FUN_0052c160() {
  char *p = (char *)this;
  if (*(i32 *)(p + 0x5d4) == 0x10de)
    FUN_005328b6();
  if (*(void **)(p + 0x61c) != 0) {
    FUN_0073d2ca(*(void **)(p + 0x61c));
    *(void **)(p + 0x61c) = 0;
  }
  FUN_0052ada0();
  if (*(IUnknown **)(p + 0x68c) != 0) {
    (*(IUnknown **)(p + 0x68c))->Release();
    *(IUnknown **)(p + 0x68c) = 0;
  }
  if (*(IUnknown **)(p + 0x6e4) != 0) {
    (*(IUnknown **)(p + 0x6e4))->Release();
    *(IUnknown **)(p + 0x6e4) = 0;
  }
  if (*(IUnknown **)(p + 8) != 0) {
    (*(IUnknown **)(p + 8))->Release();
    *(IUnknown **)(p + 8) = 0;
  }
  if (*(IUnknown **)(p + 4) != 0) {
    (*(IUnknown **)(p + 4))->Release();
    *(IUnknown **)(p + 4) = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0052c1f0
void CD3DCore::SetNextDisplayMode(unsigned int width, unsigned int height,
                                  unsigned int depth) {
  i32 mode = FindNearestMode(width, height, depth);
  if (mode >= mode_count)
    mode = current_mode;
  next_mode = mode;
}

// 0: 4:3, 1: 16:9, 2: 16:10, whichever the desktop is closest to.
// from saga-pc nu2api/nuwin32/d3dCore.cpp
// FUNCTION: LEGOBATMAN 0x0052a7a0
i32 CD3DCore::DetermineNominalAspectRatio(unsigned int width,
                                          unsigned int height) const {
  i32 result = 0;
  f32 ratio = (f32)width / (f32)height;
  f32 best = 1000.0f;
  f32 diff;
  diff = ratio - 1.3333334f;
  diff = (f32)fabs((f64)diff);
  if (diff < best) {
    best = diff;
    result = 0;
  }
  diff = ratio - 1.7777778f;
  diff = (f32)fabs((f64)diff);
  if (diff < best) {
    best = diff;
    result = 1;
  }
  diff = ratio - 1.6f;
  diff = (f32)fabs((f64)diff);
  if (diff < best) {
    best = diff;
    result = 2;
  }
  return result;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_d3dCore(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_d3dCore(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
}

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_00529f60(f32 *v) {
  NuVecMtxTransformInline(v, v + 4, v + 8);
}

struct CD3DCoreStretch2 {
  char pad0[8];
  IDirect3DDevice9 *dev;
  char pad1[0x638 - 0xc];
  i32 f638;
  char pad2[0x6e8 - 0x63c];
  IDirect3DSurface9 *src;
  char pad3[0x6fc - 0x6ec];
  IDirect3DSurface9 *src2;
  void FUN_0052d240(struct GRAPHICS_RENDER_TEXTURE *texture);
};
i32 PCGraphicsEffectTextureWidth(struct GRAPHICS_RENDER_TEXTURE *texture);
i32 PCGraphicsEffectTextureHeight(struct GRAPHICS_RENDER_TEXTURE *texture);
extern i32 g_unk029f3f74, g_unk029f3f78;
extern i32 g_unk0968f60, g_unk0968f64;

struct Unk_VtObj;
struct Unk_VtObj2;
struct nueffecttex_s;
void FUN_005314f0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o);
i32 FUN_00531520(Unk_VtObj *o);
void FUN_00531530(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o);
i32 FUN_00531560(Unk_VtObj *o);
extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage,
                                           u32 vertex_format, i32 pool,
                                           void **resource);
extern "C" void PCDeviceCreateIndexBuffer(u32 size, u32 usage, i32 format,
                                          i32 pool, void **resource,
                                          HANDLE *shared_handle);
nueffecttex_s *Unk006f38d0(u32 div, i32 levels);
nueffecttex_s *Unk006f3990(u32 div, i32 levels, i32 usage);

struct Unk52c230Vec4 {
  f32 x, y, z, w;
};
// GLOBAL: LEGOBATMAN 0x0094e200
extern Unk52c230Vec4 g_unk0094e200[8];
// GLOBAL: LEGOBATMAN 0x00866a80
extern u16 g_unk00866a80[36];

#define D3DC_RELP(r)                                                           \
  if (*(r) != 0) {                                                             \
    (*(r))->Release();                                                         \
    *(r) = 0;                                                                  \
  }

// Rebuilds the device-dependent resources: back buffer, depth surface, the
// effect textures, and the fullscreen-triangle, grid, ring, box and sphere
// vertex/index buffers.
// STUB: LEGOBATMAN 0x0052c230
void CD3DCore::FUN_0052c230() {
  u8 *p = (u8 *)this;
  IUnknown **r;
  IUnknown **r6b4;
  IUnknown **r6b8;
  f32 v[18];
  f32 *ptr;
  u32 i;

  if (back_buffer != 0) {
    back_buffer->Release();
    back_buffer = 0;
  }
  if (depth_surface_724 != 0) {
    depth_surface_724->Release();
    depth_surface_724 = 0;
  }
  D3DC_REL(0x690);
  D3DC_REL(0x694);
  D3DC_REL(0x698);
  D3DC_REL(0x69c);
  D3DC_REL(0x6a0);
  D3DC_REL(0x6a4);
  D3DC_REL(0x6a8);
  D3DC_REL(0x6ac);
  D3DC_REL(0x6b0);
  r6b4 = (IUnknown **)(p + 0x6b4);
  D3DC_RELP(r6b4);
  r6b8 = (IUnknown **)(p + 0x6b8);
  D3DC_RELP(r6b8);

  device->GetBackBuffer(0, 0, (D3DBACKBUFFER_TYPE)0, &back_buffer);
  device->GetDepthStencilSurface(&depth_surface_724);
  FUN_0052b8b0();

  for (i = 0; i != 4; i++) {
    D3DC_REL(0x6fc + i * 4);
    NuEffectTexDestroy(*(void **)(p + 0x6ec + i * 4));
    *(void **)(p + 0x6ec + i * 4) = 0;
    *(i32 *)(p + 0x730 + i * 4) = 0;
  }

  {
    u16 count = *(u16 *)(p + 0x674);
    *(i32 *)(p + 0x740) = -1;
    *(u16 *)(p + 0x71c) = count;
    if (count > 4) {
      *(u16 *)(p + 0x71c) = 4;
    }
  }
  for (i = 0; i != *(u16 *)(p + 0x71c); i++) {
    void **slot = (void **)(p + 0x6ec + i * 4);
    switch (*(i32 *)(p + 0x70c + i * 4)) {
    case -1:
      Unk_00529dd0();
      break;
    case 0:
    case 1:
    case 3:
    case 4:
      *slot = Unk006f38d0(1, 1);
      break;
    }
    if (*slot != 0) {
      (*(IDirect3DTexture9 **)*slot)
          ->GetSurfaceLevel(0, (IDirect3DSurface9 **)(p + 0x6fc + i * 4));
    }
  }

  D3DC_REL(0x72c);
  NuEffectTexDestroy(*(void **)(p + 0x728));
  *(void **)(p + 0x728) = 0;
  if (*(i32 *)(p + 0x744) != 0) {
    void **tex = (void **)Unk006f3990(1, 1, 0xd);
    *(void ***)(p + 0x728) = tex;
    (*(IDirect3DTexture9 **)tex)
        ->GetSurfaceLevel(0, (IDirect3DSurface9 **)(p + 0x72c));
  }

  // Fullscreen triangle (position, rhw, uv).
  f32 sx = (f32)(-1.0 / (f64) * (u32 *)(p + 0x140));
  f32 sy = (f32)(1.0f / (f64) * (u32 *)(p + 0x144));
  v[0] = sx - 3.0f;
  v[1] = sy + 3.0f;
  v[2] = 0.0f;
  v[3] = 1.0f;
  v[4] = -1.0f;
  v[5] = -1.0f;
  v[6] = sx + 5.0f;
  v[7] = sy + 3.0f;
  v[8] = 0.0f;
  v[9] = 1.0f;
  v[10] = 3.0f;
  v[11] = -1.0f;
  v[12] = sx - 3.0f;
  v[13] = sy - 5.0f;
  v[14] = 0.0f;
  v[15] = 1.0f;
  v[16] = -1.0f;
  v[17] = 3.0f;
  PCDeviceCreateVertexBuffer(0x48, 8, 0, 0, (void **)(p + 0x690));
  ptr = 0;
  FUN_005314f0(0, 0x48, (i32)&ptr, 0, *(Unk_VtObj2 **)(p + 0x690));
  NuMemCpy(ptr, v, 0x48);
  FUN_00531520(*(Unk_VtObj **)(p + 0x690));

  // Twelve of them, each half the size of the last.
  f32 half_x = 2048.0f;
  f32 half_y = half_x;
  PCDeviceCreateVertexBuffer(0x360, 8, 0, 0, (void **)(p + 0x694));
  ptr = 0;
  FUN_005314f0(0, 0, (i32)&ptr, 0, *(Unk_VtObj2 **)(p + 0x694));
  for (i = 0; i != 0x360; i += 0x48) {
    sx = (f32)(-0.5 / half_x);
    sy = 1.0f / half_y;
    v[0] = sx - 3.0f;
    v[1] = sy + 3.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;
    v[4] = -1.0f;
    v[5] = -1.0f;
    v[6] = sx + 5.0f;
    v[7] = sy + 3.0f;
    v[8] = 0.0f;
    v[9] = 1.0f;
    v[10] = 3.0f;
    v[11] = -1.0f;
    v[12] = sx - 3.0f;
    v[13] = sy - 5.0f;
    v[14] = 0.0f;
    v[15] = 1.0f;
    v[16] = -1.0f;
    v[17] = 3.0f;
    NuMemCpy((u8 *)ptr + i, v, 0x48);
    half_x = (f32)(sy * 0.5);
    half_y = (f32)(0.5 * half_y);
  }
  FUN_00531520(*(Unk_VtObj **)(p + 0x694));

  // Grid.
  *(u32 *)(p + 0x6c0) = 16;
  *(u32 *)(p + 0x6bc) = (u32)((f64)g_unk029f3f78 / g_unk029f3f74 * 16.0);
  *(u32 *)(p + 0x6c4) = (*(u32 *)(p + 0x6bc) + 1) * 17;
  *(u32 *)(p + 0x6c8) = *(u32 *)(p + 0x6bc) * 32;
  sx = (f32)(-0.5 / (f64) * (u32 *)(p + 0x140));
  sy = (f32)(0.5 / (f64) * (u32 *)(p + 0x144));
  PCDeviceCreateVertexBuffer(*(u32 *)(p + 0x6c4) * 24, 8, 0, 0,
                             (void **)(p + 0x698));
  PCDeviceCreateIndexBuffer(*(u32 *)(p + 0x6c8) * 6, 8, 0x65, 0,
                            (void **)(p + 0x69c), 0);
  ptr = 0;
  FUN_005314f0(0, *(u32 *)(p + 0x6c4) * 24, (i32)&ptr, 0,
               *(Unk_VtObj2 **)(p + 0x698));
  {
    f32 *vtx = ptr;
    for (u32 y = 0; y != *(u32 *)(p + 0x6bc) + 1; y++) {
      for (u32 x = 0; x != *(u32 *)(p + 0x6c0) + 1; x++) {
        f32 fy = (f32)y;
        f32 fx = (f32)x;
        f32 t;
        t = (f32)(fx / *(u32 *)(p + 0x6c0) * 2.0 - 1.0);
        vtx[0] = t + sx;
        t = (f32)(1.0 - fy / *(u32 *)(p + 0x6bc) * 2.0);
        vtx[1] = t + sy;
        vtx[2] = 0.0f;
        vtx[3] = 1.0f;
        vtx[4] = fx / *(u32 *)(p + 0x6c0);
        vtx[5] = fy / *(u32 *)(p + 0x6bc);
        vtx += 6;
      }
    }
  }
  FUN_00531520(*(Unk_VtObj **)(p + 0x698));
  ptr = 0;
  FUN_00531530(0, *(u32 *)(p + 0x6c8) * 6, (i32)&ptr, 0,
               *(Unk_VtObj2 **)(p + 0x69c));
  {
    u16 *idx = (u16 *)ptr;
    for (u32 y = 0; y != *(u32 *)(p + 0x6bc); y++) {
      for (u32 x = 0; x != *(u32 *)(p + 0x6c0); x++) {
        u16 y0 = (u16)y;
        u16 y1 = y0 + 1;
        u16 x0 = (u16)x;
        *idx++ = (u16)(*(u16 *)(p + 0x6c0) + 1) * y0 + x0;
        *idx++ = (u16)(*(u16 *)(p + 0x6c0) + 1) * y0 + x0 + 1;
        *idx++ = (u16)(*(u16 *)(p + 0x6c0) + 1) * y1 + x0;
        *idx++ = (u16)(*(u16 *)(p + 0x6c0) + 1) * y1 + x0;
        *idx++ = (u16)(*(u16 *)(p + 0x6c0) + 1) * y0 + x0 + 1;
        *idx++ = (u16)(*(u16 *)(p + 0x6c0) + 1) * y1 + x0 + 1;
      }
    }
  }
  FUN_00531560(*(Unk_VtObj **)(p + 0x69c));

  // Unit circle fan: 20 rim vertices, the centre, and a point above it.
  *(u32 *)(p + 0x6cc) = 22;
  *(u32 *)(p + 0x6d0) = 40;
  PCDeviceCreateVertexBuffer(0x108, 8, 0, 0, (void **)(p + 0x6a0));
  PCDeviceCreateIndexBuffer(*(u32 *)(p + 0x6d0) * 6, 8, 0x65, 0,
                            (void **)(p + 0x6a4), 0);
  ptr = 0;
  FUN_005314f0(0, *(u32 *)(p + 0x6cc) * 12, (i32)&ptr, 0,
               *(Unk_VtObj2 **)(p + 0x6a0));
  {
    f32 *vtx = ptr;
    for (i = 0; i < 20; i++) {
      f32 angle = (f32)(i * 360.0 / 20.0);
      i32 a = (i32)(angle * (f64)182.04445f);
      vtx[0] = NuSinApprox(a + 0x4000);
      vtx[1] = NuSinApprox(a);
      vtx[2] = 1.0f;
      vtx += 3;
    }
    vtx[0] = 0.0f;
    vtx[1] = 0.0f;
    vtx[2] = 0.0f;
    vtx[3] = 0.0f;
    vtx[4] = 0.0f;
    vtx[5] = 1.0f;
  }
  FUN_00531520(*(Unk_VtObj **)(p + 0x6a0));
  ptr = 0;
  FUN_00531530(0, *(u32 *)(p + 0x6d0) * 6, (i32)&ptr, 0,
               *(Unk_VtObj2 **)(p + 0x6a4));
  {
    u16 *idx = (u16 *)ptr;
    u32 n = 20;
    u32 k = 0;
    do {
      u32 next = k + 1;
      idx[0] = (u16)n;
      idx[1] = (u16)(next % n);
      idx[2] = (u16)k;
      idx[3] = 21;
      idx[4] = (u16)k;
      idx[5] = (u16)(next % n);
      idx += 6;
      k = next;
    } while (k < n);
  }
  FUN_00531560(*(Unk_VtObj **)(p + 0x6a4));

  // Box.
  *(u32 *)(p + 0x6d4) = 8;
  *(u32 *)(p + 0x6d8) = 12;
  PCDeviceCreateVertexBuffer(0x60, 8, 0, 0, (void **)(p + 0x6a8));
  PCDeviceCreateIndexBuffer(*(u32 *)(p + 0x6d8) * 6, 8, 0x65, 0,
                            (void **)(p + 0x6ac), 0);
  ptr = 0;
  FUN_005314f0(0, *(u32 *)(p + 0x6d4) * 12, (i32)&ptr, 0,
               *(Unk_VtObj2 **)(p + 0x6a8));
  {
    Unk52c230Vec4 *src = g_unk0094e200;
    f32 *vtx = ptr;
    for (i = 0; i < 8; i++) {
      vtx[0] = src[i].x;
      vtx[1] = src[i].y;
      vtx[2] = src[i].z;
      vtx += 3;
    }
  }
  FUN_00531520(*(Unk_VtObj **)(p + 0x6a8));
  ptr = 0;
  FUN_00531530(0, *(u32 *)(p + 0x6d8) * 6, (i32)&ptr, 0,
               *(Unk_VtObj2 **)(p + 0x6ac));
  NuMemCpy(ptr, g_unk00866a80, *(u32 *)(p + 0x6d8) * 6);
  FUN_00531560(*(Unk_VtObj **)(p + 0x6ac));

  // Sphere: 32 rings of 33 vertex pairs, as a strip.
  *(u32 *)(p + 0x6dc) = 0x840;
  *(u32 *)(p + 0x6e0) = 0x83e;
  PCDeviceCreateVertexBuffer(0x6300, 8, 0, 0, (void **)(p + 0x6b0));
  PCDeviceCreateIndexBuffer(0x3174, 8, 0x65, 0, (void **)r6b4, 0);
  ptr = 0;
  FUN_005314f0(0, 0, (i32)&ptr, 0, *(Unk_VtObj2 **)(p + 0x6b0));
  {
    f32 *vtx = ptr;
    for (i32 ring = 0; ring < 32;) {
      f32 a1 = (f32)(ring * 0.09817477315664291);
      f32 s1 = (f32)sin((f64)a1);
      ring++;
      f32 a2 = (f32)(ring * 0.09817477315664291);
      f32 s2 = (f32)sin((f64)a2);
      f32 c1 = (f32)cos((f64)a1);
      f32 c2 = (f32)cos((f64)a2);
      for (i32 j = 0; j < 0x21; j++) {
        f32 a = (f32)(j * 0.19634954631328583);
        f32 sa = (f32)sin((f64)a);
        vtx[0] = sa * s1;
        vtx[1] = c1;
        f32 ca = (f32)cos((f64)a);
        vtx[2] = ca * s1;
        vtx[3] = sa * s2;
        vtx[4] = c2;
        vtx[5] = ca * s2;
        vtx += 6;
      }
    }
  }
  FUN_00531520(*(Unk_VtObj **)(p + 0x6b0));
  ptr = 0;
  FUN_00531530(0, 0, (i32)&ptr, 0, *(Unk_VtObj2 **)r6b4);
  {
    u16 *idx = (u16 *)ptr;
    for (u32 k = 0; k < *(u32 *)(p + 0x6dc) - 2; k++) {
      u32 odd = k & 1;
      idx[0] = (u16)k;
      idx[1] = (u16)(k + odd + 1);
      idx[2] = (u16)(k - odd + 2);
      idx += 3;
    }
  }
  FUN_00531560(*(Unk_VtObj **)r6b4);
  PCDeviceCreateVertexBuffer(0x80, 0x208, 0, 0, (void **)r6b8);
}

// FUNCTION: LEGOBATMAN 0x0052d040
void CD3DCore::FUN_0052d040() {
  u8 *p = (u8 *)this;
  FUN_0052bb90(0, *(IDirect3DSurface9 **)(p + 0x6e8));
  *(IDirect3DSurface9 **)(p + 0x720) = *(IDirect3DSurface9 **)(p + 0x6e8);
  for (i32 i = 1; i != 4; i++) {
    u16 count;
    if (*(i32 *)(p + 0x638) == 0 && g_unk009d10c4 >= 2) {
      count = *(u16 *)(p + 0x100);
    } else {
      count = 1;
    }
    IDirect3DSurface9 **slot = (IDirect3DSurface9 **)(p + 0x730) + i;
    if (i <= (i32)count - 1 && *slot) {
      *slot = 0;
      device->SetRenderTarget(i, 0);
    }
  }
  if (depth_surface_72c && *(i32 *)(p + 0x638) == 0) {
    device->SetDepthStencilSurface(depth_surface_72c);
  } else {
    device->SetDepthStencilSurface(depth_surface_724);
  }
  i32 w = *(i32 *)(p + 0x140);
  g_unk029f3f74 = w;
  i32 h = *(i32 *)(p + 0x144);
  g_unk0968f60 = w / 2;
  g_unk029f3f78 = h;
  g_unk0968f64 = h / 2;
  FUN_0052b7b0();
}

struct RtView {
  Unk6e5270View *p0;
  u8 pad4[4];
  IDirect3DSurface9 *surface;
  u8 padc[8];
  u16 w;
  u16 h;
};

// FUNCTION: LEGOBATMAN 0x0052d130
void CD3DCore::FUN_0052d130(RtView *rt, i32 index) {
  char *p = (char *)this;
  if (rt != NULL && rt->surface != NULL) {
    if (rt->p0) {
      SetUnk6e5270Value(rt->p0);
    }
    FUN_0052bb90(index, rt->surface);
    if (index == 0) {
      PCDeviceSetRenderState(0xa8, 0xf);
      g_unk029f3f74 = rt->w;
      g_unk029f3f78 = rt->h;
    }
  } else if (index == 0) {
    if (*(i32 *)(p + 0x638) != 0) {
      FUN_0052bb90(0, back_buffer);
      PCDeviceSetRenderState(0xa8, 0);
      current_surface = back_buffer;
    } else {
      SetUnk6e5270Value(*(Unk6e5270View **)(p + 0x6ec));
      FUN_0052bb90(0, *(IDirect3DSurface9 **)(p + 0x6fc));
      PCDeviceSetRenderState(0xa8, 0);
      current_surface = *(IDirect3DSurface9 **)(p + 0x6fc);
    }
    g_unk029f3f74 = back_width;
    g_unk029f3f78 = *(i32 *)(p + 0x144);
  } else {
    FUN_0052bb90(index, NULL);
  }
  if (index == 0) {
    g_unk0968f60 = g_unk029f3f74 / 2;
    g_unk0968f64 = g_unk029f3f78 / 2;
    FUN_0052b7b0();
  }
}

// FUNCTION: LEGOBATMAN 0x0052d240
void CD3DCoreStretch2::FUN_0052d240(struct GRAPHICS_RENDER_TEXTURE *texture) {
  PC_EFFECT_SURFACE surf;
  surf.Attach(texture, 0, 0);
  bool diff;
  if (PCGraphicsEffectTextureWidth(texture) == g_unk029f3f74 &&
      PCGraphicsEffectTextureHeight(texture) == g_unk029f3f78) {
    diff = false;
  } else {
    diff = true;
  }
  IDirect3DSurface9 *s = src2;
  if (f638 != 0 || s == 0) {
    s = src;
  }
  dev->StretchRect(s, NULL, (IDirect3DSurface9 *)surf.surface, NULL,
                   (D3DTEXTUREFILTERTYPE)((diff != 0) + 1));
}

extern u8 g_unk0094c0c8;
extern i32 g_unk0094c0cc;
extern HWND g_hwnd_0ad31c4;
extern i32(__stdcall *g_unk02a17b80)(HWND, i32, i32, i32);
void FUN_00533400();
extern "C" i32 PCDeviceTestCooperativeLevel();
struct CD3DCorePresent {
  i32 f0;
  char pad4[4];
  IDirect3DDevice9 *dev;
  char pad1[0x604 - 0xc];
  i32 f604;
  char pad2[0x730 - 0x608];
  i32 f730, f734, f738, f73c, f740;
  void BuildDeviceFromResolution(int);
  void FUN_0052e170(const RECT *a, const RECT *b, HWND c, const RGNDATA *d);
};

extern i32 g_shadowMethod;
extern i32 g_unk0094c0a8;
extern u8 g_unk0094c099, g_unk0094c09a;

// GLOBAL: LEGOBATMAN 0x0094c04c
extern i32 g_unk0094c04c;
// GLOBAL: LEGOBATMAN 0x0094c050
extern i32 g_unk0094c050;
// GLOBAL: LEGOBATMAN 0x0094c054
extern i32 g_unk0094c054;
// GLOBAL: LEGOBATMAN 0x0094c058
extern i32 g_unk0094c058;
// GLOBAL: LEGOBATMAN 0x0094c05c
extern i32 g_unk0094c05c;
// GLOBAL: LEGOBATMAN 0x0094c060
extern i32 g_unk0094c060;
// GLOBAL: LEGOBATMAN 0x0094c064
extern u32 g_unk0094c064;
// GLOBAL: LEGOBATMAN 0x0094c068
extern u8 g_unk0094c068;
// GLOBAL: LEGOBATMAN 0x0094c06c
extern i32 g_unk0094c06c;
// GLOBAL: LEGOBATMAN 0x0094c078
extern u8 g_unk0094c078;
// GLOBAL: LEGOBATMAN 0x0094d3a0
extern i32 g_unk0094d3a0;
// GLOBAL: LEGOBATMAN 0x009d596c
extern void (*g_unk009d596c)(D3DPRESENT_PARAMETERS *parameters);
// GLOBAL: LEGOBATMAN 0x009d6970
extern i32 g_unk009d6970;

void FUN_00528eb0(void);
void NudxFw_D3DBeginCriticalSection(void);
void NudxFw_D3DEndCriticalSection(void);
void FUN_00529c90(int mode);
u32 FUN_00532460(void);
void NuVideoSetBrightnessPS(void);
extern "C" void PCDeviceEvictManagedResources();
extern "C" void PCDeviceClear(u32 count, const RECT *rectangles, u32 flags,
                              u32 colour, f32 depth, u32 stencil);
extern "C" void PCDeviceSetSamplerState(u32 stage, i32 state, u32 value);
extern "C" void PCDeviceSetSoftwareVertexProcessing(BOOL software);

// CD3DCore as BuildDeviceFromResolution uses it.
struct CD3DCoreBuildView {
  i32 f0;
  IDirect3D9 *d3d;            // 0x004
  IDirect3DDevice9 *device;   // 0x008
  u32 thread_id;              // 0x00c
  D3DCAPS9 caps;              // 0x010
  D3DPRESENT_PARAMETERS pp;   // 0x140
  D3DVIEWPORT9 viewport;      // 0x178
  D3DVIEWPORT9 full_viewport; // 0x190
  u32 adapter;                // 0x1a8
  u8 identifier[0x428];       // 0x1ac
  u32 vendor_id;              // 0x5d4
  u32 device_id;              // 0x5d8
  u8 pad5dc[0x5f8 - 0x5dc];
  D3DDEVTYPE device_type; // 0x5f8
  u32 creation_flags;     // 0x5fc
  u8 force_software;      // 0x600
  u8 pad601[3];
  HRESULT present_result;      // 0x604
  D3DDISPLAYMODE desktop_mode; // 0x608
  u32 mode_count;              // 0x618
  D3DDISPLAYMODE *modes;       // 0x61c
  i32 current_mode;            // 0x620
  i32 nominal_aspect;          // 0x624
  f32 aspect;                  // 0x628
  i32 nominal_aspect2;         // 0x62c
  f32 aspect2;                 // 0x630
  u8 vsync;                    // 0x634
  u8 pad635[3];
  i32 multisample_index; // 0x638
  u8 multisample_tested; // 0x63c
  u8 pad63d[3];
  i32 quality[5]; // 0x640
  u8 pad654[4];
  i32 render_target_flags; // 0x658
  u8 pad65c[0x664 - 0x65c];
  u8 requested_windowed; // 0x664
  u8 pad665[3];
  i32 next_mode; // 0x668
  u8 next_vsync; // 0x66c
  u8 pad66d[3];
  i32 next_multisample;       // 0x670
  u16 requested_target_count; // 0x674
  u8 saved_windowed;          // 0x676
  u8 pad677;
  i32 saved_mode;         // 0x678
  u8 saved_vsync;         // 0x67c
  u8 pad67d[3];           //
  i32 saved_multisample;  // 0x680
  u16 saved_target_count; // 0x684
  u8 pad686[2];
  i32 saved_aspect; // 0x688
  u8 pad68c[0x71c - 0x68c];
  u16 target_count; // 0x71c
  u8 pad71e[0x730 - 0x71e];
  u32 target_cache[4]; // 0x730
  i32 f740;            // 0x740
  i32 f744;            // 0x744
};

// FUNCTION: LEGOBATMAN 0x0052d3f0
bool CD3DCore::FUN_0052d3f0() {
  u32 vendor = *(u32 *)((u8 *)this + 0x5d4);
  i32 count;
  if (vendor == 0x10de) {
    count = FUN_0052bec0();
  } else if (vendor != 0x1002 || (count = FUN_00532460()) < 1) {
    count = 1;
  }
  g_unk0094c07c = count;
  return count > 1;
}

// STUB: LEGOBATMAN 0x0052d450
void CD3DCore::BuildDeviceFromResolution(i32 reposition) {
  CD3DCoreBuildView *s = (CD3DCoreBuildView *)this;
  NudxFw_D3DBeginCriticalSection();
  s->thread_id = GetCurrentThreadId();
  bool rebuild = true;
  s->saved_windowed = s->pp.Windowed == 1;
  s->saved_mode = s->current_mode;
  s->saved_vsync = s->vsync;
  s->saved_multisample = s->multisample_index;
  s->saved_target_count = s->target_count;
  s->saved_aspect = g_unk0094c070;
  s->d3d->GetDeviceCaps(0, D3DDEVTYPE_HAL, &s->caps);
  s->pp.hDeviceWindow = g_hwnd_0ad31c4;
  s->pp.Windowed = s->requested_windowed;
  s->pp.EnableAutoDepthStencil = 1;
  s->pp.Flags = 2;
  s->pp.SwapEffect = D3DSWAPEFFECT_DISCARD;
  s->pp.BackBufferCount = 1;
  s->pp.AutoDepthStencilFormat = D3DFMT_D24S8;
  if (s->next_vsync != 0 && (s->caps.PresentationIntervals & 1) == 0) {
    s->next_vsync = 0;
  }
  s->vsync = s->next_vsync;
  if (s->vsync != 0) {
    s->pp.PresentationInterval = 1;
    s->pp.BackBufferCount = 2;
  } else {
    s->pp.PresentationInterval = 0x80000000;
  }
  if (s->pp.Windowed != 0 && reposition != 0) {
    RECT r;
    r.left = g_unk0094c05c;
    r.top = g_unk0094c060;
    r.bottom = r.top + g_unk0094c058;
    r.right = r.left + g_unk0094c054;
    AdjustWindowRect(&r, GetWindowLongA(g_hwnd_0ad31c4, GWL_STYLE), FALSE);
    r.right -= r.left;
    r.bottom -= r.top;
    if (r.left < 0) {
      r.left = ((i32)s->desktop_mode.Width - r.right) / 2;
    }
    if (r.top < 0) {
      r.top = ((i32)s->desktop_mode.Height - r.bottom) / 2;
    }
    MoveWindow(g_hwnd_0ad31c4, r.left, r.top, r.right, r.bottom, TRUE);
  }
  if (s->d3d->CheckDeviceType(0, D3DDEVTYPE_HAL, s->modes[s->next_mode].Format,
                              D3DFMT_A8R8G8B8, s->pp.Windowed) < 0) {
    s->pp.BackBufferFormat = s->modes[s->next_mode].Format;
  } else {
    s->pp.BackBufferFormat = D3DFMT_A8R8G8B8;
  }
  s->pp.BackBufferWidth = s->modes[s->next_mode].Width;
  s->pp.BackBufferHeight = s->modes[s->next_mode].Height;
  s->pp.FullScreen_RefreshRateInHz = s->modes[s->next_mode].RefreshRate;
  if (s->pp.Windowed != 0) {
    s->pp.FullScreen_RefreshRateInHz = 0;
  }
  s->creation_flags = 0;
  if (s->force_software == 0) {
    s->creation_flags = D3DCREATE_PUREDEVICE;
  }
  if (g_unk0094c078 != 0) {
    s->creation_flags |= D3DCREATE_MULTITHREADED;
  }
  if (s->force_software == 0) {
    if (s->caps.VertexShaderVersion >= 0xfffe0101) {
      s->creation_flags |= D3DCREATE_HARDWARE_VERTEXPROCESSING;
    } else if ((s->caps.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT) != 0) {
      s->creation_flags |= D3DCREATE_MIXED_VERTEXPROCESSING;
    } else {
      s->creation_flags |= D3DCREATE_SOFTWARE_VERTEXPROCESSING;
    }
  } else {
    s->creation_flags |= D3DCREATE_SOFTWARE_VERTEXPROCESSING;
  }
  s->device_type = D3DDEVTYPE_HAL;
  s->adapter = 0;
  s->d3d->GetAdapterIdentifier(0, 0, (D3DADAPTER_IDENTIFIER9 *)s->identifier);
  if (!s->multisample_tested) {
    for (i32 i = 0; i != 5; ++i) {
      DWORD colour = 0;
      DWORD depth = 0;
      bool supported = true;
      if (s->d3d->CheckDeviceMultiSampleType(
              s->adapter, s->device_type, s->pp.BackBufferFormat,
              s->pp.Windowed,
              (D3DMULTISAMPLE_TYPE)PCGraphicsMultisampleTypes[i],
              &colour) < 0) {
        supported = false;
      } else if (s->d3d->CheckDeviceMultiSampleType(
                     s->adapter, s->device_type, s->pp.AutoDepthStencilFormat,
                     s->pp.Windowed,
                     (D3DMULTISAMPLE_TYPE)PCGraphicsMultisampleTypes[i],
                     &depth) < 0) {
        supported = false;
      }
      u32 maximum = colour > depth ? colour : depth;
      if (maximum == 0) {
        supported = false;
      }
      s->quality[i] = !(i == 1 && s->vendor_id == 0x10de &&
                        (s->device_id == 0x312 || s->device_id == 0x311 ||
                         s->device_id == 0x314 || s->device_id == 0x31a)) &&
                              supported
                          ? maximum - 1
                          : -1;
    }
    s->quality[0] = 0;
    s->render_target_flags = 0;
    s->multisample_tested = 1;
  }
  if (s->multisample_tested && s->quality[s->next_multisample] != -1) {
    s->multisample_index = s->next_multisample;
  } else if (!s->multisample_tested || s->quality[s->multisample_index] == -1) {
    s->multisample_index = 0;
  }
  s->pp.MultiSampleType =
      (D3DMULTISAMPLE_TYPE)PCGraphicsMultisampleTypes[s->multisample_index];
  s->pp.MultiSampleQuality = s->quality[s->multisample_index] < 0
                                 ? 0
                                 : s->quality[s->multisample_index];
  FUN_0052ac00();
  if (s->f744 != 0) {
    s->pp.Flags &= ~2;
    s->pp.EnableAutoDepthStencil = 0;
  }
  if (s->device == 0) {
    g_unk009d6970 =
        s->d3d->CreateDevice(s->adapter, s->device_type, s->pp.hDeviceWindow,
                             s->creation_flags, &s->pp, &s->device);
    i32 retries = 5;
    while (g_unk009d6970 < 0 && retries != 0) {
      Sleep(500);
      --retries;
      g_unk009d6970 =
          s->d3d->CreateDevice(s->adapter, s->device_type, s->pp.hDeviceWindow,
                               s->creation_flags, &s->pp, &s->device);
    }
    if (s->device == 0) {
      s->pp.BackBufferWidth = 640;
      s->pp.BackBufferHeight = 480;
      s->pp.FullScreen_RefreshRateInHz = 60;
      g_unk009d6970 =
          s->d3d->CreateDevice(s->adapter, s->device_type, s->pp.hDeviceWindow,
                               s->creation_flags, &s->pp, &s->device);
      if (s->device == 0) {
        switch (g_unk009d6970) {
        case (i32)0x8876017c:
          g_nuConsole.ExitNow("Out of Video Memory. Application will now exit");
          break;
        case (i32)0x88760868:
          g_nuConsole.ExitNow("Lost d3d device. Application will now exit");
          break;
        case (i32)0x8876086a:
          g_nuConsole.ExitNow(
              "d3d device unavailable. Application will now exit");
          break;
        default:
          g_nuConsole.SendD3DWarning(g_unk009d6970,
                                     "Failed to create d3d device!");
          g_nuConsole.ExitNow("Failed to create d3d device. Application will "
                              "now exit.\nError = 0x%x",
                              g_unk009d6970);
          break;
        }
      }
    }
    i32 w = s->pp.BackBufferWidth;
    g_unk029f3f74 = w;
    i32 h = s->pp.BackBufferHeight;
    g_unk0968f60 = w / 2;
    g_unk029f3f78 = h;
    g_unk0968f64 = h / 2;
  } else if (g_unk0094d3a0 != 0) {
    HRESULT cooperative = PCDeviceTestCooperativeLevel();
    if (cooperative < 0) {
      switch (cooperative) {
      default:
        Unk_00529dd0();
        SendMessageA(g_hwnd_0ad31c4, WM_CLOSE, 0, 0);
        break;
      case (i32)0x88760869:
        PCDeviceEvictManagedResources();
        ((void (*)(i32))FUN_00528eb0)(0);
        s->device->Reset(&s->pp);
        FUN_00529c90(0);
        rebuild = false;
        break;
      case (i32)0x88760868:
        if (g_unk009d596c != 0) {
          g_unk009d596c(&s->pp);
        }
        break;
      case (i32)0x88760827:
        Unk_00529dd0();
        SendMessageA(g_hwnd_0ad31c4, WM_CLOSE, 0, 0);
        break;
      }
    } else {
      PCDeviceEvictManagedResources();
      ((void (*)(i32))FUN_00528eb0)(1);
      s->device->Reset(&s->pp);
      i32 w = s->pp.BackBufferWidth;
      g_unk029f3f74 = w;
      i32 h = s->pp.BackBufferHeight;
      g_unk0968f60 = w / 2;
      g_unk029f3f78 = h;
      g_unk0968f64 = h / 2;
      FUN_00529c90(1);
      rebuild = false;
    }
  }
  i32 vendor_quality;
  if (s->vendor_id == 0x10de) {
    vendor_quality = FUN_0052bec0();
  } else if (s->vendor_id != 0x1002 || (vendor_quality = FUN_00532460()) < 1) {
    vendor_quality = 1;
  }
  g_unk0094c07c = vendor_quality;
  s->multisample_index = 0;
  for (i32 i = 0; i != 5; ++i) {
    if (PCGraphicsMultisampleTypes[i] == (u32)s->pp.MultiSampleType) {
      s->multisample_index = i;
      break;
    }
  }
  u32 height = s->pp.BackBufferHeight;
  u32 width = s->pp.BackBufferWidth;
  i32 aspect_mode = DetermineNominalAspectRatio(width, height);
  s->nominal_aspect2 = aspect_mode;
  s->aspect2 = (f32)width / (f32)height;
  if (g_unk0094c070 != 3) {
    aspect_mode = g_unk0094c070;
  }
  g_unkadf658 = aspect_mode;
  if (s->pp.Windowed != 0) {
    s->current_mode =
        FindNearestMode(s->pp.BackBufferWidth, s->pp.BackBufferHeight,
                        s->modes[s->next_mode].RefreshRate);
  } else {
    s->current_mode =
        FindNearestMode(s->pp.BackBufferWidth, s->pp.BackBufferHeight,
                        s->pp.FullScreen_RefreshRateInHz);
  }
  s->device->GetDeviceCaps(&s->caps);
  if (rebuild) {
    FUN_0052c230();
  }
  FUN_0052d040();
  PCDeviceClear(0, 0, 1, 0, 1.0f, 0);
  s->present_result = s->device->Present(0, 0, 0, 0);
  FUN_0052ac00();
  for (i32 i = 0; i != 8; ++i) {
    PCDeviceSetSamplerState(i, D3DSAMP_MAGFILTER, 2);
    PCDeviceSetSamplerState(i, D3DSAMP_MINFILTER, 2);
    PCDeviceSetSamplerState(i, D3DSAMP_MIPFILTER, 2);
  }
  if (g_unk009d10c4 == 0) {
    PCDeviceSetSoftwareVertexProcessing(0);
  }
  PCDeviceSetRenderState(D3DRS_MULTISAMPLEANTIALIAS, s->multisample_index != 0);
  for (i32 i = 0; i != 4; ++i) {
    s->target_cache[i] = 0;
  }
  s->f740 = -1;
  g_unk0094c04c = g_unk029f3f74;
  g_unk0094c050 = g_unk029f3f78;
  if (s->pp.Windowed == 0) {
    g_unk0094c064 = s->pp.FullScreen_RefreshRateInHz;
  }
  g_unk0094c068 = s->vsync;
  g_unk0094c06c = s->multisample_index;
  g_PCSettings.FUN_00524330();
  s->full_viewport.X = 0;
  s->full_viewport.Y = 0;
  s->full_viewport.Width = g_unk029f3f74;
  s->full_viewport.Height = g_unk029f3f78;
  s->full_viewport.MinZ = 0.0f;
  s->full_viewport.MaxZ = 1.0f;
  s->requested_windowed = s->pp.Windowed == 1;
  s->next_mode = s->current_mode;
  s->next_vsync = s->vsync;
  s->next_multisample = s->multisample_index;
  s->requested_target_count = s->target_count;
  NuVideoSetBrightnessPS();
  NudxFw_D3DEndCriticalSection();
}

// FUNCTION: LEGOBATMAN 0x0052ddc0
void CD3DCore::FUN_0052ddc0(char skip) {
  char *p = (char *)this;
  if (*(i32 *)(p + 0x638) != 0) {
    FUN_0052d040();
    return;
  }
  bool shadow = g_shadowMethod == 2 || g_unk0094c0a8 == 2;
  if (*(i32 *)(p + 0x6fc) != 0) {
    SetUnk6e5270Value(*(Unk6e5270View **)(p + 0x6ec));
    FUN_0052bb90(0, *(IDirect3DSurface9 **)(p + 0x6fc));
    *(i32 *)(p + 0x720) = *(i32 *)(p + 0x6fc);
  } else {
    FUN_0052bb90(0, *(IDirect3DSurface9 **)(p + 0x6e8));
    *(i32 *)(p + 0x720) = *(i32 *)(p + 0x6e8);
  }
  if (shadow && skip == 0) {
    SetUnk6e5270Value(*(Unk6e5270View **)(p + 0x6f0));
    FUN_0052bb90(1, *(IDirect3DSurface9 **)(p + 0x700));
  } else {
    FUN_0052bb90(1, 0);
  }
  if (shadow && skip == 0) {
    SetUnk6e5270Value(*(Unk6e5270View **)(p + 0x6f4));
    FUN_0052bb90(2, *(IDirect3DSurface9 **)(p + 0x704));
  } else {
    FUN_0052bb90(2, 0);
  }
  if (shadow || (g_unk0094c09a != 0 && g_unk0094c099 != 0)) {
    if (skip == 0) {
      SetUnk6e5270Value(*(Unk6e5270View **)(p + 0x6f8));
      FUN_0052bb90(3, *(IDirect3DSurface9 **)(p + 0x708));
    } else {
      FUN_0052bb90(3, 0);
    }
  } else {
    FUN_0052bb90(3, 0);
  }
  if (*(IDirect3DSurface9 **)(p + 0x72c) != 0) {
    device->SetDepthStencilSurface(*(IDirect3DSurface9 **)(p + 0x72c));
  } else {
    device->SetDepthStencilSurface(*(IDirect3DSurface9 **)(p + 0x724));
  }
  i32 w = *(i32 *)(p + 0x140);
  g_unk029f3f74 = w;
  i32 h = *(i32 *)(p + 0x144);
  g_unk0968f60 = w / 2;
  g_unk029f3f78 = h;
  g_unk0968f64 = h / 2;
  FUN_0052b7b0();
}
// GLOBAL: LEGOBATMAN 0x008080ff
extern u8 g_unk008080ff;

// FUNCTION: LEGOBATMAN 0x0052df40
void CD3DCore::FUN_0052df40(u32 color) {
  u8 *p = (u8 *)this;
  IDirect3DSurface9 *surf;
  if (*(i32 *)(p + 0x638) != 0) {
    FUN_0052d040();
    device->Clear(0, 0, 7, color, 1.0f, 0xc0);
    return;
  }
  FUN_0052bb90(0, *(IDirect3DSurface9 **)(p + 0x6e8));
  device->SetDepthStencilSurface(depth_surface_724);
  if (depth_surface_724 != 0) {
    device->Clear(0, 0, 7, color, 1.0f, 0xc0);
  } else {
    device->Clear(0, 0, 1, color, 1.0f, 0);
  }
  if (*(i32 *)(p + 0x6fc) != 0) {
    SetUnk6e5290Value(*(Unk6e5270View **)(p + 0x6ec));
    FUN_0052bb90(0, *(IDirect3DSurface9 **)(p + 0x6fc));
  } else {
    FUN_0052bb90(0, *(IDirect3DSurface9 **)(p + 0x6e8));
  }
  surf = depth_surface_72c;
  IDirect3DDevice9 *d = device;
  if (surf != 0) {
    d->SetDepthStencilSurface(surf);
  } else {
    surf = depth_surface_724;
    d->SetDepthStencilSurface(surf);
  }
  device->Clear(0, 0, 7, color, 1.0f, 0xc0);
  if (*(i32 *)(p + 0x700) != 0) {
    SetUnk6e5290Value(*(Unk6e5270View **)(p + 0x6f0));
    FUN_0052bb90(1, 0);
    FUN_0052bb90(0, *(IDirect3DSurface9 **)(p + 0x700));
    device->Clear(0, 0, 1, (u32)&g_unk008080ff, 1.0f, 0);
  }
  if (*(i32 *)(p + 0x704) != 0) {
    SetUnk6e5290Value(*(Unk6e5270View **)(p + 0x6f4));
    FUN_0052bb90(2, 0);
    FUN_0052bb90(0, *(IDirect3DSurface9 **)(p + 0x704));
    device->Clear(0, 0, 1, 0xff000000, 1.0f, 0);
  }
  if (*(i32 *)(p + 0x708) != 0) {
    SetUnk6e5290Value(*(Unk6e5270View **)(p + 0x6f8));
    FUN_0052bb90(3, 0);
    FUN_0052bb90(0, *(IDirect3DSurface9 **)(p + 0x708));
    device->Clear(0, 0, 1, 0xffffffff, 1.0f, 0);
  }
  FUN_0052ddc0(0);
}

// FUNCTION: LEGOBATMAN 0x0052e160
void CD3DCore::FUN_0052e160() { FUN_0052ddc0(1); }

// FUNCTION: LEGOBATMAN 0x0052e170
void CD3DCorePresent::FUN_0052e170(const RECT *a, const RECT *b, HWND c,
                                   const RGNDATA *d) {
  if (g_unk0094c0c8 != 0 && g_unk0094c0cc != 0) {
    FUN_00533400();
  }
  i32 hr = dev->Present(a, b, c, d);
  f604 = hr;
  if (hr < 0) {
    if (hr == (i32)0x88760868) {
      if (PCDeviceTestCooperativeLevel() == (i32)0x88760869) {
        BuildDeviceFromResolution(1);
      }
    } else {
      Unk_00529dd0();
      if (hr != (i32)0x88760827) {
        g_unk02a17b80(g_hwnd_0ad31c4, 0x10, 0, 0);
      } else {
        g_unk02a17b80(g_hwnd_0ad31c4, 0x10, 0, 0);
      }
    }
  }
  for (i32 i = 0; i != 4; ++i) {
    (&f730)[i] = -1;
  }
  f0++;
  f740 = -1;
}

// FUNCTION: LEGOBATMAN 0x0052e230
void CD3DCoreRes::FUN_0052e230() {
  f664 = f676;
  if (f678 < f618) {
    f668 = f678;
  } else {
    f668 = f620;
  }
  f66c = f67c;
  f670 = f680;
  f674 = f684;
  g_PCSettings.SetV(f688);
  g_PCSettings.FUN_00524330();
  i32 v = g_unk0094c070;
  if (v == 3) {
    v = f62c;
  }
  g_unkadf658 = v;
  BuildDeviceFromResolution(1);
}

extern "C" void
PCDeviceCreateVertexDeclaration(const D3DVERTEXELEMENT9 *elements,
                                IDirect3DVertexDeclaration9 **decl);
// GLOBAL: LEGOBATMAN 0x0094dff0
extern D3DVERTEXELEMENT9 g_unk0094dff0[];
// GLOBAL: LEGOBATMAN 0x0094e020
extern D3DVERTEXELEMENT9 g_unk0094e020[];

// STUB: LEGOBATMAN 0x0052e2d0
void CD3DCore::FUN_0052e2d0() {
  u32 total = d3d->GetAdapterModeCount(0, D3DFMT_X8R8G8B8);
  D3DDISPLAYMODE *all_modes = new D3DDISPLAYMODE[total];
  f0 = 0;
  u32 minimum_width = 640;
  u32 minimum_height = 480;
  if (g_shadowMethod == 2 || g_unk0094c0a8 == 2) {
    minimum_width = 800;
    minimum_height = 600;
  }

  mode_count = 0;
  for (u32 i = 0; i != total; ++i) {
    d3d->EnumAdapterModes(0, D3DFMT_X8R8G8B8, i, &all_modes[i]);
    if (all_modes[i].Width >= minimum_width &&
        all_modes[i].Height >= minimum_height &&
        all_modes[i].RefreshRate >= 60 && all_modes[i].RefreshRate <= 120 &&
        (all_modes[i].Width < 1600 || all_modes[i].RefreshRate <= 85)) {
      ++mode_count;
    } else {
      memset(&all_modes[i], 0, sizeof(D3DDISPLAYMODE));
    }
  }

  qsort(all_modes, total, sizeof(D3DDISPLAYMODE), PCGraphicsModeCompare);
  modes = new D3DDISPLAYMODE[mode_count];
  NuMemCpy(modes, all_modes, mode_count * sizeof(D3DDISPLAYMODE));
  delete all_modes;
  if (g_unk0094c0bb != 0 && g_unk0094c06c != 6) {
    g_unk0094c06c = 0;
  }
  i32 selected = FindNearestMode(g_unk0094c04c, g_unk0094c050, g_unk0094c064);
  if (selected < mode_count) {
    next_mode = selected;
  } else {
    next_mode = current_mode;
  }
  next_vsync = g_unk0094c068;
  next_multisample = g_unk0094c06c;
  BuildDeviceFromResolution(1);
  PCDeviceSetRenderState(D3DRS_ZENABLE, 1);
  PCDeviceSetRenderState(D3DRS_LIGHTING, 0);
  PCDeviceCreateVertexDeclaration(g_unk0094dff0, &position_uv_declaration);
  PCDeviceCreateVertexDeclaration(g_unk0094e020, &screen_uv_declaration);
}

i32 PCGraphicsEffectTextureWidth(struct GRAPHICS_RENDER_TEXTURE *texture);
i32 PCGraphicsEffectTextureHeight(struct GRAPHICS_RENDER_TEXTURE *texture);
extern i32 g_unk029f3f74, g_unk029f3f78;

struct CD3DCoreStretch {
  char pad0[8];
  IDirect3DDevice9 *dev;
  char pad1[0x6e8 - 0xc];
  IDirect3DSurface9 *src;
  void FUN_0052d320(struct GRAPHICS_RENDER_TEXTURE *texture);
};

// FUNCTION: LEGOBATMAN 0x0052d320
void CD3DCoreStretch::FUN_0052d320(struct GRAPHICS_RENDER_TEXTURE *texture) {
  PC_EFFECT_SURFACE surf;
  surf.Attach(texture, 0, 0);
  bool diff;
  if (PCGraphicsEffectTextureWidth(texture) == g_unk029f3f74 &&
      PCGraphicsEffectTextureHeight(texture) == g_unk029f3f78) {
    diff = false;
  } else {
    diff = true;
  }
  dev->StretchRect(src, NULL, (IDirect3DSurface9 *)surf.surface, NULL,
                   (D3DTEXTUREFILTERTYPE)((diff != 0) + 1));
}

struct Unk_0052e4c0_s {
  Unk_0052e4c0_s *Get();
};

// FUNCTION: LEGOBATMAN 0x0052e4c0
Unk_0052e4c0_s *Unk_0052e4c0_s::Get() { return this; }

struct Unk_0052e4d0_s {
  f32 x, y, z, w;
  Unk_0052e4d0_s(f32 x_, f32 y_, f32 z_, f32 w_);
};

// FUNCTION: LEGOBATMAN 0x0052e4d0
Unk_0052e4d0_s::Unk_0052e4d0_s(f32 x_, f32 y_, f32 z_, f32 w_)
    : x(x_), y(y_), z(z_), w(w_) {}

// FUNCTION: LEGOBATMAN 0x0052e4f0
void Unk_0052e4f0(void) {}

// FUNCTION: LEGOBATMAN 0x0052e500
void Unk_0052e500(void) {}
