// batman/unk_00524ff0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include <stdarg.h>
#include <stdlib.h>
#include <windows.h>

// FUNCTION: LEGOBATMAN 0x00524ff0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00524ff0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct PcCfgView {
  void FUN_00524d80(void *a, bool b, u8 c);
};
struct PcCfgLoadView {
  void FUN_00524df0();
  void FUN_00524330();
};
class CD3DCore {
public:
  void PreInitialize();
};
struct NUPAD;

// GLOBAL: LEGOBATMAN 0x0094bc40
extern PcCfgLoadView g_PCSettings;
// GLOBAL: LEGOBATMAN 0x009d08d0
extern CD3DCore g_unk009d08d0;
// GLOBAL: LEGOBATMAN 0x0094d3a4
extern i32 g_unk0094d3a4;
// GLOBAL: LEGOBATMAN 0x009d1024
extern i32 g_unk009d1024[10];
// GLOBAL: LEGOBATMAN 0x0094c274
extern char *g_unk0094c274;
// GLOBAL: LEGOBATMAN 0x0094c270
extern char *g_unk0094c270;
// GLOBAL: LEGOBATMAN 0x009d104c
extern i32 g_unk009d104c;
// GLOBAL: LEGOBATMAN 0x00adf714
extern i32 g_unk00adf714;
// GLOBAL: LEGOBATMAN 0x00adf718
extern i32 g_unk00adf718;
// GLOBAL: LEGOBATMAN 0x009d1374
extern u32 g_unk009d1374;
// GLOBAL: LEGOBATMAN 0x009d1378
extern u32 g_unk009d1378;
// GLOBAL: LEGOBATMAN 0x009a1a78
extern u32 g_unk009a1a78;
// GLOBAL: LEGOBATMAN 0x0099f270
extern int g_unk0099f270;
// GLOBAL: LEGOBATMAN 0x0094c0a4
extern u8 g_unk0094c0a4;
// GLOBAL: LEGOBATMAN 0x0094c097
extern u8 g_unk0094c097b;
// GLOBAL: LEGOBATMAN 0x0094c09a
extern u8 g_unk0094c09a;
// GLOBAL: LEGOBATMAN 0x0094c0b2
extern u8 g_unk0094c0b2;
// GLOBAL: LEGOBATMAN 0x009d1338
extern i32 g_unk009d1338;
// GLOBAL: LEGOBATMAN 0x009d133c
extern i32 g_unk009d133c;
// GLOBAL: LEGOBATMAN 0x009d0f34
extern u8 g_unk009d0f34;
// GLOBAL: LEGOBATMAN 0x009d10c4
extern i32 g_unk009d10c4;
// GLOBAL: LEGOBATMAN 0x0094c0bb
extern u8 g_unk0094c0bb;
// GLOBAL: LEGOBATMAN 0x0094c0bc
extern u8 g_unk0094c0bc;
// GLOBAL: LEGOBATMAN 0x0094c0bd
extern u8 g_unk0094c0bd;
// GLOBAL: LEGOBATMAN 0x0094c079
extern u8 g_unk0094c079;
// GLOBAL: LEGOBATMAN 0x009d0ea4
extern i32 g_unk009d0ea4;
// GLOBAL: LEGOBATMAN 0x009d0ea8
extern i32 g_unk009d0ea8;
// GLOBAL: LEGOBATMAN 0x009d0f40
extern i32 g_unk009d0f40;
// GLOBAL: LEGOBATMAN 0x00ad31c8
extern i32 g_unk00ad31c8;
// GLOBAL: LEGOBATMAN 0x00ad31c0
extern HINSTANCE g_unk00ad31c0;
// GLOBAL: LEGOBATMAN 0x0094c070
extern u32 g_unk0094c070;
// GLOBAL: LEGOBATMAN 0x009d0efc
extern i32 g_unk009d0efc;
// GLOBAL: LEGOBATMAN 0x00adf658
extern i32 g_unk00adf658;
// GLOBAL: LEGOBATMAN 0x02a17bb4
extern i32(__stdcall *g_unk02a17bb4)(void *);
// GLOBAL: LEGOBATMAN 0x009d0f2c
extern u32 g_unk009d0f2c;

void NuAPIInit(void);
void NuFileInitEarly(void);
void Unk_006f11e0(void);
extern "C" void PcRegisterSaveFolder(i32 a, i32 b, i32 c, i32 d);
i32 NuPCDetermineLanguage(i32 configuration_name);
extern "C" i32 FUN_00525eb0(void);
void FUN_00527b50(void *src);
void SetSaveFolderParam(i32 v);
void SetUnk009d136c(i32 v);
int NuFileInitEx(int device_id, int reboot_iop, int eject);
i32 NuPCCreateWindow(HINSTANCE__ *instance, i32 show, i32 icon_resource);
int NuPCCreateWindowFromHWnd(HWND hwnd, int show);
void FUN_0071a970(u32 *p, i32 b);
void FUN_006f3720(void);
void Unk_0068f4b0(void);
i32 NuKeyboardPlatformStartup(void);
void NuVideoSetBrightness(float value);
i32 FUN_0052fee0();
extern "C" i32 PCDeviceShowCursor(i32 show);
void NuRndrDwaInit(void);
void FUN_006f6660(void);
void NuDebrisViewportInit_006f5500(void);
void FUN_006f1440(int a, int b);
void FUN_00692c70(char **mem, char *end);
extern "C" void *NuMemAllocFn(int size, const char *file, int line);
void NuTexInitEx(VARIPTR *buffer, i32 count);
void FUN_007349e0(u32 *buffer, i32 material_count);
void NuTimeBarInit(void);
void NuTimeInitPS(void);
void NuWin32InitDATFiles(const char **names, i32 count, void *arena);
void FUN_006ed260(i32 a, i32 b);
void NuRndrInitStartupMaterials(void);
void Unk_00710ff0(void);
void NuInitDebrisRenderer(unsigned int *buffer, unsigned int buffer_end);
void Unk_006ea3d0(void);
void FUN_007386e0(u32 flags, u32 *time, i32 arg2);
void FUN_006f4c90(int a, int b);
void NuTexResetState(void);
void FUN_0072dc80(i32 a, i32 b);
void NuAnimInit(i32 max_joints, VARIPTR *buffer, VARIPTR end);
int NuSoundInitV(int a, int b, int c, int key, ...);
void NuSoundUnk00535970(int value, int count);
void FUN_005360e0();
void FUN_006ef3d0(i32 mode);
i32 NuQFntSetCoordinateSystem(i32 mode);
void NuPadInit(void);
NUPAD *NuPadOpen(int port, int slot);
void NuMtlInitOverride(int count, VARIPTR *buffer, VARIPTR *end);
extern "C" void NuPadAutoConfigure(i32 count);
extern "C" void NuOcclusionManagerInit(u32 capacity, VARIPTR *buffer,
                                       VARIPTR buffer_end);
void FUN_005934c0(void);
void PCCreateMouseCursorMaterial();
extern "C" void NuRndrBeginScene(i32 hint);
void NuRndrClear(i32 clear_flags, i32 background_colour, f32 alpha);
void NuRndrEndScene(void);
extern "C" i32 NuRndrSwapScreen(i32 mode);
void StreamProcessInit(u32 a);
void bgProcInit(void);
void NuPadUnk006d5ca0(int value);

static __forceinline void PcDisableHires(void) {
  g_unk0094c0bb = 0;
  g_unk0094c0bc = 0;
  g_unk0094c0bd = 0;
  g_PCSettings.FUN_00524330();
}

struct Unk_00525010_s {
  u8 unk_00[0x439];
  u8 value; // 0x439
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x00525010
u8 Unk_00525010_s::Get() { return value; }

struct Unk_00525020_s {
  u8 unk_00[0x457];
  u8 value; // 0x457
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x00525020
void Unk_00525020_s::Set(u8 v) { value = v; }

struct Unk_00525030_s {
  u8 unk_00[0x45a];
  u8 value; // 0x45a
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x00525030
void Unk_00525030_s::Set(u8 v) { value = v; }

struct Unk_00525040_s {
  u8 unk_00[0x464];
  u8 value; // 0x464
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x00525040
void Unk_00525040_s::Set(u8 v) { value = v; }

struct Unk_00525050_s {
  u8 unk_00[0x472];
  u8 value; // 0x472
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x00525050
void Unk_00525050_s::Set(u8 v) { value = v; }

struct Unk_00525060_s {
  u8 unk_00[0x47b];
  u8 value47b; // 0x47b
  u8 value47c; // 0x47c
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x00525060
void Unk_00525060_s::Set(u8 v) {
  value47b = v;
  value47c = v;
}

struct Unk_00525080_s {
  u8 unk_00[0x47d];
  u8 value; // 0x47d
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x00525080
void Unk_00525080_s::Set(u8 v) { value = v; }

struct Unk_00525090_s {
  u8 unk_00[0x5d4];
  i32 value; // 0x5d4
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00525090
i32 Unk_00525090_s::Get() { return value; }

struct Unk_005250a0_s {
  u8 unk_00[0x5d8];
  i32 value; // 0x5d8
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x005250a0
i32 Unk_005250a0_s::Get() { return value; }

struct Unk_005250b0_s {
  u8 unk_00[0x65c];
  i32 value; // 0x65c
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x005250b0
i32 Unk_005250b0_s::Get() { return value; }

struct Unk_005250c0_s {
  u8 unk_00[0x664];
  u8 value; // 0x664
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x005250c0
void Unk_005250c0_s::Set(u8 v) { value = v; }

struct Unk_005250d0_s {
  u8 unk_00[0x670];
  i32 value; // 0x670
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x005250d0
void Unk_005250d0_s::Set(i32 v) { value = v; }

// FUNCTION: LEGOBATMAN 0x005250e0
i32 Unk_005250e0(void) { return g_unk009d10c4; }

// FUNCTION: LEGOBATMAN 0x005250f0
i32 Unk_005250f0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00525100
extern "C" i32 NuInitHardware(VARIPTR *buffer, VARIPTR *end, ...) {
  i32 flags = 0;
  i32 animation_count = 160;
  const char **dat_names = NULL;
  i32 dat_count = 0;
  i32 hostfs = 0;
  i32 reboot = 1;
  i32 stream_size = 0x200000;
  i32 sound_a = 0;
  i32 sound_b = 0;
  i32 sound_c = 0;
  i32 sound_d = 0;
  i32 sound_enabled = 0;
  i32 reverb_a = 0;
  i32 reverb_b = 0;
  NUPAD **pad0 = NULL;
  NUPAD **pad1 = NULL;
  NUPAD **pad2 = NULL;
  NUPAD **pad3 = NULL;
  i32 texture_count = 0x800;
  i32 eject = 0;
  i32 video_height = 0xe0;
  i32 stream_types[8];
  i32 *stream_pointers[8];
  i32 stream_count = 0;
  i32 material_count = 0x400;
  i32 stream_channels = 3;
  i32 title = g_unk0094d3a4;
  const char *registry_key = "TTalesKey";
  i32 save_title = 0;
  i32 publisher = 0;
  i32 game_title = 0;
  void *metadata = NULL;
  i32 parameter33 = 1;
  i32 parameter34 = 0;
  i32 show = 1;
  HWND window = NULL;
  i32 occlusion_capacity = 0;
  i32 windowed = 0;
  i32 icon = 0;
  bool flag = false;
  i32 selector;
  i32 i;
  va_list args;

  NuAPIInit();
  for (i = 0; i < 10; i++) {
    g_unk009d1024[i] = 1;
  }
  NuFileInitEarly();
  ((void (*)(f32, f32, i32))Unk_006f11e0)(1.0f, 0.5f, 0);

  va_start(args, end);
  do {
    selector = va_arg(args, i32);
    switch (selector) {
    case 0:
      continue;
    case 0x46:
      animation_count = va_arg(args, i32);
      break;
    case 6:
      reboot = va_arg(args, i32);
      break;
    case 7:
      eject = va_arg(args, i32);
      break;
    case 4:
      hostfs = va_arg(args, i32);
      break;
    case 5:
      va_arg(args, i32);
      break;
    case 0x15:
      va_arg(args, i32);
      break;
    case 0x1b:
      va_arg(args, i32);
      break;
    case 0x1f:
      va_arg(args, i32);
      break;
    case 0x20:
      va_arg(args, i32);
      break;
    case 0x22:
      va_arg(args, i32);
      break;
    case 0x26:
      va_arg(args, i32);
      break;
    case 0x27:
      va_arg(args, i32);
      break;
    case 0x28:
      va_arg(args, i32);
      break;
    case 0x29:
      va_arg(args, i32);
      break;
    case 0x2a:
      va_arg(args, i32);
      break;
    case 0x38:
      va_arg(args, i32);
      break;
    case 0x3c:
      va_arg(args, i32);
      break;
    case 0x47:
      va_arg(args, i32);
      break;
    case 0x53:
      va_arg(args, i32);
      break;
    case 0x16:
      g_unk0094c274 = va_arg(args, char *);
      break;
    case 0x17:
      g_unk0094c270 = va_arg(args, char *);
      break;
    case 0x18:
      dat_names = va_arg(args, const char **);
      dat_count = va_arg(args, i32);
      break;
    case 0x19:
      g_unk009d104c = va_arg(args, i32);
      break;
    case 8:
      stream_size = va_arg(args, i32);
      break;
    case 9:
      va_arg(args, i32);
      va_arg(args, i32);
      break;
    case 0x14:
      va_arg(args, i32);
      va_arg(args, i32);
      break;
    case 0x1e:
      va_arg(args, i32);
      va_arg(args, i32);
      break;
    case 0x36:
      va_arg(args, i32);
      va_arg(args, i32);
      break;
    case 0xa:
      sound_enabled = 1;
      sound_a = va_arg(args, i32);
      sound_b = va_arg(args, i32);
      sound_c = va_arg(args, i32);
      sound_d = va_arg(args, i32);
      break;
    case 0x1c:
      sound_enabled = 0;
      va_arg(args, i32);
      va_arg(args, i32);
      va_arg(args, i32);
      va_arg(args, i32);
      break;
    case 0x23:
      stream_types[stream_count] = va_arg(args, i32);
      stream_pointers[stream_count] = va_arg(args, i32 *);
      stream_count++;
      break;
    case 0x24:
      stream_channels = va_arg(args, i32);
      break;
    case 0xb:
      reverb_a = va_arg(args, i32);
      reverb_b = va_arg(args, i32);
      break;
    case 0xe:
      pad0 = va_arg(args, NUPAD **);
      break;
    case 0xf:
      pad1 = va_arg(args, NUPAD **);
      break;
    case 0x10:
      pad2 = va_arg(args, NUPAD **);
      break;
    case 0x11:
      pad3 = va_arg(args, NUPAD **);
      break;
    case 0x12: {
      i32 mode = va_arg(args, i32);
      if (video_height == 0xe0) {
        switch (mode) {
        case 2:
        case 8:
          video_height = 0x100;
          break;
        }
      }
      break;
    }
    case 0x21:
      va_arg(args, i32);
      video_height = va_arg(args, i32);
      break;
    case 0x13:
      va_arg(args, i32);
      va_arg(args, i32);
      va_arg(args, i32);
      break;
    case 0x1a:
      texture_count = va_arg(args, i32);
      break;
    case 0x25:
      material_count = va_arg(args, i32);
      break;
    case 0x2e:
      title = va_arg(args, i32);
      break;
    case 0x2f:
      registry_key = va_arg(args, const char *);
      break;
    case 0x2d:
      save_title = va_arg(args, i32);
      break;
    case 0x30:
      publisher = va_arg(args, i32);
      break;
    case 0x31:
      game_title = va_arg(args, i32);
      break;
    case 0x32:
      metadata = va_arg(args, void *);
      break;
    case 0x33:
      parameter33 = va_arg(args, i32);
      break;
    case 0x34:
      parameter34 = va_arg(args, i32);
      break;
    case 0x35:
      show = va_arg(args, i32);
      break;
    case 0x37: {
      i32 index = va_arg(args, i32);
      if (index < 10) {
        g_unk009d1024[index] = 0;
      }
      break;
    }
    case 0x3d:
      window = va_arg(args, HWND);
      break;
    case 0x39:
    case 0x3a:
    case 0x3b:
      va_arg(args, i32);
      break;
    case 0x48:
      flags |= va_arg(args, i32) ? 4 : 0;
      break;
    case 0x49:
      flags |= va_arg(args, i32) ? 8 : 0;
      break;
    case 0x4a:
      flags |= va_arg(args, i32) ? 0x10 : 0;
      break;
    case 0x4b:
      flags |= va_arg(args, i32) ? 0x20 : 0;
      break;
    case 0x4c:
      flags |= va_arg(args, i32) ? 0x40 : 0;
      break;
    case 0x4d:
      flags |= va_arg(args, i32) ? 0x80 : 0;
      break;
    case 0x4e:
      flags |= va_arg(args, i32) ? 0x200 : 0;
      break;
    case 0x4f:
      g_unk00adf714 = va_arg(args, i32) != 0;
      break;
    case 0x50:
      g_unk00adf718 = va_arg(args, i32) != 0;
      break;
    case 0x59:
      NuPadUnk006d5ca0(va_arg(args, i32));
      break;
    case 0x51:
      occlusion_capacity = va_arg(args, i32);
      break;
    case 0x54:
      g_unk009d1374 = va_arg(args, u32);
      break;
    case 0x55:
      g_unk009d1378 = va_arg(args, u32);
      break;
    case 0x58:
      g_unk009a1a78 = va_arg(args, u32);
      break;
    case 0x5a:
      windowed = va_arg(args, i32);
      break;
    case 0x5b:
      g_unk0099f270 = va_arg(args, i32);
      break;
    case 0x5c:
      icon = va_arg(args, i32);
      break;
    case 0x5d:
      flag = va_arg(args, i32) == 1;
      break;
    }
  } while (selector != 0);

  if (publisher != 0 && game_title != 0) {
    PcRegisterSaveFolder(publisher, game_title, title, parameter33);
  }
  g_unk009d08d0.PreInitialize();
  ((PcCfgView *)&g_PCSettings)
      ->FUN_00524d80((void *)registry_key, windowed == 1, flag);
  g_PCSettings.FUN_00524df0();
  if (flags == 0) {
    g_unk0094c0a4 = 0;
    g_unk0094c097b = 0;
    g_unk0094c09a = 0;
    g_unk0094c0b2 = 0;
  }
  NuPCDetermineLanguage((i32)registry_key);
  FUN_00525eb0();
  if (metadata != NULL) {
    FUN_00527b50(metadata);
  }
  if (save_title != 0) {
    SetSaveFolderParam(save_title);
  }
  if (parameter34 != 0) {
    SetUnk009d136c(parameter34);
  }
  if (g_unk009d1338 != 0) {
    show = 1;
  } else if (g_unk009d133c != 0) {
    show = 0;
  }
  g_unk009d0f34 = show == 1;
  if (g_unk009d10c4 < 4) {
    PcDisableHires();
  }
  if (g_unk0094c079 == 0) {
    if (g_unk009d0ea4 == 0x10de) {
      switch (g_unk009d0ea8) {
      case 0xf3:
      case 0x14f:
      case 0x161:
      case 0x162:
      case 0x163:
      case 0x1df:
      case 0x221:
      case 0x7e1:
        PcDisableHires();
        break;
      }
    } else if (g_unk009d0ea4 == 0x1002) {
      switch (g_unk009d0ea8) {
      case 0x7142:
      case 0x7146:
      case 0x714d:
      case 0x714e:
      case 0x715e:
      case 0x7162:
      case 0x7166:
      case 0x716d:
      case 0x716e:
      case 0x717e:
      case 0x7180:
      case 0x7183:
      case 0x7187:
      case 0x718f:
      case 0x71a0:
      case 0x71a3:
      case 0x71a7:
      case 0x71af:
      case 0x71c3:
      case 0x71e3:
        PcDisableHires();
        break;
      }
    }
  }
  if (g_unk0094c0bb != 0) {
    g_unk009d0f40 = 0;
  }
  NuFileInitEx(hostfs, reboot, eject);
  if (window == NULL) {
    if (show == 0) {
      g_unk00ad31c8 = 0;
    }
    if (!NuPCCreateWindow(g_unk00ad31c0, g_unk00ad31c8, icon)) {
      exit(1);
    }
  } else {
    if (!NuPCCreateWindowFromHWnd(window, g_unk00ad31c8)) {
      exit(1);
    }
  }
  FUN_0071a970((u32 *)buffer, end->addr);
  ((void (*)(VARIPTR *, u32))FUN_006f3720)(buffer, end->addr);
  Unk_0068f4b0();
  NuKeyboardPlatformStartup();
  u32 mode = g_unk0094c070;
  if (mode == 3) {
    mode = g_unk009d0efc;
  }
  g_unk00adf658 = mode;
  NuVideoSetBrightness(1.0f);
  g_unk02a17bb4(NULL);
  if (!FUN_0052fee0()) {
    PCDeviceShowCursor(0);
  }
  NuRndrDwaInit();
  FUN_006f6660();
  NuDebrisViewportInit_006f5500();
  FUN_006f1440((int)buffer, end->addr);
  FUN_00692c70((char **)buffer, end->char_ptr);

  if ((g_unk0094c274 != NULL && *g_unk0094c274 != 0) ||
      (g_unk0094c270 != NULL && *g_unk0094c270 != 0)) {
    if (g_unk0094c274 != NULL && *g_unk0094c274 != 0) {
      dat_count++;
    }
    if (g_unk0094c270 != NULL && *g_unk0094c270 != 0) {
      dat_count++;
    }
    dat_names =
        (const char **)NuMemAllocFn(dat_count * 4, ".\\pcapi.cpp", 0x34d);
    if (g_unk0094c274 != NULL && *g_unk0094c274 != 0) {
      NuMemCpy(dat_names, &g_unk0094c274, 4);
    }
    if (g_unk0094c270 != NULL && *g_unk0094c270 != 0) {
      NuMemCpy(dat_names + 1, &g_unk0094c270, 4);
    }
  }

  NuTexInitEx(buffer, texture_count);
  FUN_007349e0((u32 *)buffer, material_count);
  NuTimeBarInit();
  NuTimeInitPS();
  NuTimeBarInit();
  NuWin32InitDATFiles(dat_names, dat_count, buffer);
  ((void (*)(i32, VARIPTR *, u32))FUN_006ed260)(stream_size, buffer, end->addr);
  NuRndrInitStartupMaterials();
  ((void (*)(VARIPTR *, u32))Unk_00710ff0)(buffer, end->addr);
  NuInitDebrisRenderer((unsigned int *)buffer, end->addr);
  Unk_006ea3d0();
  FUN_007386e0(g_unk009d0f2c, (u32 *)buffer, end->addr);
  FUN_006f4c90((int)buffer, end->addr);
  NuTexResetState();
  FUN_0072dc80((i32)buffer, end->addr);
  NuAnimInit(animation_count, buffer, *end);
  if (sound_enabled != 0) {
    NuSoundInitV((int)buffer, end->addr, stream_channels, 1, sound_a, 2,
                 sound_b, 3, reverb_a, 4, reverb_b, 0);
  }
  if (sound_a != 0 && sound_c != 0 && sound_d != 0) {
    NuSoundUnk00535970(sound_c, sound_d);
  }
  FUN_005360e0();
  FUN_006ef3d0(0);
  NuQFntSetCoordinateSystem(1);
  NuPadInit();
  if (pad0 != NULL) {
    *pad0 = NuPadOpen(0, 0);
  }
  if (pad1 != NULL) {
    *pad1 = NuPadOpen(1, 0);
  }
  if (pad2 != NULL) {
    *pad2 = NuPadOpen(2, 0);
  }
  if (pad3 != NULL) {
    *pad3 = NuPadOpen(3, 0);
  }
  NuMtlInitOverride(0x200, buffer, end);
  NuPadAutoConfigure(1);
  NuOcclusionManagerInit(occlusion_capacity, buffer, *end);
  ((void (*)(VARIPTR *, u32))FUN_005934c0)(buffer, end->addr);
  PCCreateMouseCursorMaterial();
  NuRndrBeginScene(1);
  NuRndrClear(0xb00, 0, 1.0f);
  NuRndrEndScene();
  NuRndrSwapScreen(0);
  StreamProcessInit(3);
  bgProcInit();
  return 1;
}

// GLOBAL: LEGOBATMAN 0x009d0898
extern u8 g_unk009d0898[];

// FUNCTION: LEGOBATMAN 0x00525df0
extern "C" i32 NuKeyboardDevicePresent(i32 index) {
  return g_unk009d0898[index];
}

// FUNCTION: LEGOBATMAN 0x00525e00
void Unk_00525e00(void) {}

// FUNCTION: LEGOBATMAN 0x00525e10
void Unk_00525e10(void) {}

// FUNCTION: LEGOBATMAN 0x00525e20
void Unk_00525e20(void) {}
