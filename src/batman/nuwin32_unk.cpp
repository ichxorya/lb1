// batman/nuwin32_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>

// needs windows.h first
#include "../nu2api/numath/nuinline_unk.h"
#include "batman_types.h"
#include <shellapi.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00525e30
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Swaps the current dat (0x00b03884), returning the old one.
extern "C" void *NuDatSet(void *value);

// GLOBAL: LEGOBATMAN 0x009d10cc
extern i32 g_nuWin32Unk009d10cc;
// GLOBAL: LEGOBATMAN 0x009d109c
extern void *g_nuWin32Unk009d109c[];

struct Unk_00525e50_s {
  u8 unk_00[0x480];
  i32 value; // 0x480
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00525e50
i32 Unk_00525e50_s::Get() { return value; }

struct Unk_00525e60_s {
  u8 unk_00[0x10];
  i32 value; // 0x10
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x00525e60
i32 *Unk_00525e60_s::Get() { return &value; }

struct Unk_00525e70_s {
  u8 unk_00[0x1ac];
  i32 value; // 0x1ac
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x00525e70
i32 *Unk_00525e70_s::Get() { return &value; }

struct Unk_00525e80_s {
  u8 unk_00[0x600];
  u8 value; // 0x600
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x00525e80
void Unk_00525e80_s::Set(u8 v) { value = v; }

// FUNCTION: LEGOBATMAN 0x00525e90
extern char PcFrameStats[0x48];
extern "C" void PcFrameStatsReset(void) {
  memset(&PcFrameStats, 0, sizeof(PcFrameStats));
}

extern "C" i32 NuLanguageGet(void);

// The fields of the D3D device object (class in pc/d3dCore.cpp) read here.
struct Unk525eb0Device {
  u8 pad0[0xd4];
  u32 vertex_shader_version; // caps.VertexShaderVersion
  u8 padd8[0xdc - 0xd8];
  u32 pixel_shader_version; // caps.PixelShaderVersion
  u8 pade0[0x5d4 - 0xe0];
  u32 vendor_id;
  u32 device_id;
  u8 pad5dc[0x600 - 0x5dc];
  u8 force_software;

  u32 GetVendorId() { return vendor_id; }
  u32 GetDeviceId() { return device_id; }
  void SetForceSoftware(u8 value) { force_software = value; }
};
// GLOBAL: LEGOBATMAN 0x009d08d0
extern Unk525eb0Device g_unk009d08d0;
// GLOBAL: LEGOBATMAN 0x009d10d0
extern u8 g_unk009d10d0;
// GLOBAL: LEGOBATMAN 0x009d10c4
extern i32 g_unk009d10c4;
// GLOBAL: LEGOBATMAN 0x009d10c8
extern u8 g_unk009d10c8;

// PcWindowOptions.forceshadermodel (the struct is declared further down).
// GLOBAL: LEGOBATMAN 0x0094c0c0
extern i32 g_unk0094c0c0;

class CNuConsole {
public:
  void ExitNow(char *fmt, ...);
};
extern CNuConsole g_nuConsole;

// from saga-pc nu2api/input_runtime.cpp (PcConfigureInputGraphicsCaps)
// STUB: LEGOBATMAN 0x00525eb0
extern "C" i32 FUN_00525eb0(void) {
  if (g_unk009d10d0) {
    return 1;
  }
  u32 vertex = g_unk009d08d0.vertex_shader_version;
  u32 pixel = g_unk009d08d0.pixel_shader_version;
  g_unk009d10d0 = 1;
  i32 original_class = g_unk009d10c4;
  if (vertex >= 0xfffe0101 && pixel >= 0xffff0101) {
    g_unk009d10c4 = original_class = 1;
  }
  if (vertex >= 0xfffe0200) {
    if (pixel >= 0xffff0200) {
      g_unk009d10c4 = original_class = 2;
    }
    if (vertex > 0xfffe0200 && pixel > 0xffff0200) {
      g_unk009d10c4 = original_class = 3;
    }
  }
  if (vertex >= 0xfffe0300 && pixel >= 0xffff0300) {
    g_unk009d10c4 = original_class = 4;
  }
  if (!original_class) {
    if (pixel >= 0xffff0100) {
      g_unk009d08d0.SetForceSoftware(1);
      g_unk009d10c4 = 1;
    } else if (g_unk009d08d0.GetVendorId() == 0x8086) {
      g_unk009d08d0.SetForceSoftware(1);
      g_unk009d10c4 = 1;
      if (g_unk009d08d0.GetDeviceId() == 0x2572 ||
          g_unk009d08d0.GetDeviceId() == 0x3582 ||
          g_unk009d08d0.GetDeviceId() == 0x2562 ||
          g_unk009d08d0.GetDeviceId() == 0x3577) {
        g_unk009d10c8 = 1;
      }
    }
  }
  if (g_unk009d08d0.GetVendorId() == 0x10de) {
    switch (g_unk009d08d0.GetDeviceId()) {
    case 0x311:
    case 0x312:
    case 0x314:
    case 0x321:
    case 0x322:
    case 0x323:
    case 0x326:
    case 0x341:
    case 0x342:
    case 0x343:
    case 0x344:
      if (original_class > 1) {
        g_unk009d10c4 = 1;
      }
      break;
    }
  } else if (g_unk009d08d0.GetVendorId() == 0x8086) {
    switch (g_unk009d08d0.GetDeviceId()) {
    case 0x2582:
    case 0x2772:
    case 0x29b2:
    case 0x2e22:
      g_unk009d10c4 = 1;
      break;
    }
  }
  switch (g_unk0094c0c0) {
  case 1:
    g_unk009d10c4 = 1;
    return 1;
  case 2:
    g_unk009d10c4 = 2;
    return 1;
  case 3:
    g_unk009d10c4 = 4;
    return 1;
  }
  if (!original_class) {
    switch (NuLanguageGet()) {
    case 5: // French
      g_nuConsole.ExitNow(
          "Impossible de lancer ce jeu sur votre ordinateur.\nUne carte "
          "graphique compatible avec Pixel Shaders v.1.1 est n\351cessaire."
          "\nLe jeu va maintenant \352tre ferm\351.");
      break;
    case 4: // German
      g_nuConsole.ExitNow(
          "Das Spiel kann auf diesem System leider nicht ausgef\374hrt "
          "werden.\nDu brauchst eine Pixel Shader v1.1-kompatible "
          "Grafikkarte.\nDas Spiel wird nun beendet.");
      break;
    case 7: // Italian
      g_nuConsole.ExitNow(
          "Purtroppo, il tuo sistema non \350 in grado di eseguire il gioco."
          "\n\310 necessaria una scheda video che supporti Pixel Shaders "
          "v1.1.\nIl gioco verr\340 chiuso.");
      break;
    case 6: // Spanish
      g_nuConsole.ExitNow(
          "Lo sentimos, pero tu ordenador no puede ejecutar este juego.\nSe "
          "necesita una tarjeta gr\341fica compatible con Pixel Shaders v1.1."
          "\nEl juego finalizar\341 ahora.");
      break;
    case 10: // Danish
      g_nuConsole.ExitNow(
          "Beklager, men din maskine kan ikke k\370re dette spil.\nDen skal "
          "have et grafikkort der underst\370tter Pixel Shaders v1.1."
          "\nSpillet vil nu blive lukket.");
      break;
    case 8: // Dutch
      g_nuConsole.ExitNow(
          "Helaas is je pc niet geschikt voor dit spel.\nJe hebt een "
          "grafische kaart met Pixel Shaders v1.1-ondersteuning nodig.\nHet "
          "spel wordt nu afgesloten.");
      break;
    default:
      g_nuConsole.ExitNow(
          "Sorry, but your machine is unable to run this game.\nIt requires "
          "a graphics card which supports Pixel Shaders v1.1.\nThe game will "
          "now exit!\n");
      break;
    }
  }
  return 1;
}
extern "C" void FUN_00528e60(void *a, void *b);
extern "C" i32 PCDeviceShowCursor(i32 show);
extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
extern void *g_in_0ad31c0;
extern void *g_in_0ad31c4;
// FUNCTION: LEGOBATMAN 0x00526160
i32 NuKeyboardPlatformStartup(void) {
  FUN_00525eb0();
  FUN_00528e60(g_in_0ad31c4, g_in_0ad31c0);
  SetCursor(NULL);
  PCDeviceShowCursor(0);
  PCDeviceSetRenderState(0x16, 1);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005261a0
extern "C" void NuIsRenderingPossible() {}

extern void *NuDatOpen(const char *filepath, void *buf, i32 *unused);
extern void NuSoundSetUnk009e6e18(int value);

// FUNCTION: LEGOBATMAN 0x005261b0
void NuWin32InitDATFiles(const char **names, i32 count, void *arena) {
  i32 index;

  g_nuWin32Unk009d10cc = count;
  if (names != NULL && count > 0) {
    for (index = 0; index < g_nuWin32Unk009d10cc; index++) {
      g_nuWin32Unk009d109c[index] = NuDatOpen(names[index], arena, NULL);
    }
    NuDatSet(g_nuWin32Unk009d109c[0]);
    NuSoundSetUnk009e6e18((int)g_nuWin32Unk009d109c[0]);
  }
}

// FUNCTION: LEGOBATMAN 0x00526230
extern "C" void NuWin32SetDFS(i32 index) {
  if (g_nuWin32Unk009d10cc > 0 && g_nuWin32Unk009d109c[0] != NULL)
    NuDatSet(g_nuWin32Unk009d109c[index]);
}

// GLOBAL: LEGOBATMAN 0x009d1354
extern i32 g_nuWin32Unk009d1354; // launched from Media Center

// GLOBAL: LEGOBATMAN 0x02a1a000
extern HWND g_nuPCWindow;
// GLOBAL: LEGOBATMAN 0x00ad31c4
extern HWND g_hwnd_0ad31c4;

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

// TCS layout, from saga-pc nu2api/nufile/nufile.h
typedef struct nudathdr_s NUDATHDR;

extern NUDATHDR *StartupDatList[7];

extern i32 StartupDatCount;

extern PC_WINDOW_OPTIONS PcWindowOptions;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/startup_dats.c
// FUNCTION: LEGOBATMAN 0x00526260
void StartupDats_SelectFirst(void) {
  if (PcWindowOptions.usehires != 0 && StartupDatCount > 0 &&
      StartupDatList[0] != NULL) {
    NuDatSet(StartupDatList[0]);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/startup_dats.c
// FUNCTION: LEGOBATMAN 0x00526290
void StartupDats_SelectSecond(void) {
  if (PcWindowOptions.usehires != 0 && StartupDatCount > 0 &&
      StartupDatList[0] != NULL) {
    NuDatSet(StartupDatList[1]);
  }
}

// FUNCTION: LEGOBATMAN 0x00527010
int NuPCCreateWindowFromHWnd(HWND hwnd, int show) {
  HANDLE mutex = CreateMutexA(NULL, TRUE,
                              "TTales-{BB049982-BDFA-42a0-8584-3917255CBA0E} ");
  bool already_running = GetLastError() == ERROR_ALREADY_EXISTS;
  if (mutex)
    ReleaseMutex(mutex);
  if (already_running) {
    HWND other = g_nuPCWindow;
    if (other) {
      SetForegroundWindow(other);
      if (IsIconic(other))
        ShowWindow(other, SW_RESTORE);
    }
    CoUninitialize();
    return 0;
  }
  g_nuPCWindow = hwnd;
  ShowWindow(hwnd, show);
  UpdateWindow(hwnd);
  g_hwnd_0ad31c4 = hwnd;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005270a0
void RelaunchMediaCenterIfNecessary() {
  char path[MAX_PATH];
  if (GetSystemMetrics(SM_MEDIACENTER) && g_nuWin32Unk009d1354 &&
      ExpandEnvironmentStringsA("%SystemRoot%\\ehome\\ehshell.exe", path,
                                MAX_PATH) &&
      GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES)
    ShellExecuteA(NULL, "open", path, NULL, NULL, SW_SHOWNORMAL);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_nuwin32_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}

static i32 NuWindowsConfigValues[19] = {0};

// GLOBAL: LEGOBATMAN 0x009d1108
extern u8 g_unk009d1108[];

// FUNCTION: LEGOBATMAN 0x00527120
u8 *Unk_00527120(void) { return g_unk009d1108; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin.c
// FUNCTION: LEGOBATMAN 0x00527130
void NuWindowsSetConfigValue(i32 index, i32 value) {
  NuWindowsConfigValues[index] = value;
}

extern "C" void *NuHwParameter33;

extern i32 g_unk0094d3b0;
extern char g_unk009d1490[];
extern "C"
    __declspec(dllimport) HRESULT __stdcall SHGetFolderPathA(HWND, int, HANDLE,
                                                             DWORD, LPSTR);

extern void NudxFw_D3DBeginCriticalSection(void);
extern void NudxFw_D3DEndCriticalSection(void);
extern MSG g_unk009d1184;

// FUNCTION: LEGOBATMAN 0x00527140
i32 NuWindowsGetConfigValue(i32 index) { return NuWindowsConfigValues[index]; }

// FUNCTION: LEGOBATMAN 0x00527150
i32 _NuProcessSystemEvents(void) {
  NudxFw_D3DBeginCriticalSection();
  while (PeekMessageA(&g_unk009d1184, NULL, 0, 0, PM_REMOVE)) {
    TranslateMessage(&g_unk009d1184);
    DispatchMessageA(&g_unk009d1184);
    if (g_unk009d1184.message == WM_QUIT) {
      NudxFw_D3DEndCriticalSection();
      return 0;
    }
  }
  NudxFw_D3DEndCriticalSection();
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005271d0
// from saga-pc nu2api/platform_files.cpp
extern "C" char *PcGetUserFolder(const char *unused_company,
                                 const char *unused_product) {
  i32 folder = 0x1c;
  if (g_unk0094d3b0) {
    folder = 5;
  }
  HRESULT result = SHGetFolderPathA(NULL, folder, NULL, 0, g_unk009d1490);
  if (FAILED(result)) {
    return NULL;
  }
  return g_unk009d1490;
}

// FUNCTION: LEGOBATMAN 0x00527210
// from saga-pc nu2api/platform_files.cpp (read counterpart of 0x527440)
extern "C" i32 PcReadUserFile(const char *name, const char *prefix,
                              i32 use_user_folder, void *buffer, i32 size) {
  char path[256];
  if (use_user_folder == 1) {
    strcpy(path, PcGetUserFolder((char *)g_unk0094d3a8, (char *)g_unk0094d3ac));
    strcat(path, "\\");
    strcat(path, (char *)g_unk0094d3a8);
    strcat(path, "\\");
    strcat(path, (char *)g_unk0094d3ac);
    strcat(path, "\\");
    strcat(path, prefix);
  } else {
    strcpy(path, prefix);
  }
  strcat(path, name);
  FILE *file = fopen(path, "rb");
  if (!file) {
    return 0;
  }
  fread(buffer, size, 1, file);
  fclose(file);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00527440
// from saga-pc nu2api/platform_files.cpp
extern "C" i32 PcWriteUserFile(const char *name, const char *prefix,
                               i32 use_user_folder, const void *buffer,
                               i32 size) {
  char path[256];
  if (use_user_folder == 1) {
    strcpy(path, PcGetUserFolder((char *)g_unk0094d3a8, (char *)g_unk0094d3ac));
    strcat(path, "\\");
    strcat(path, (char *)g_unk0094d3a8);
    strcat(path, "\\");
    strcat(path, (char *)g_unk0094d3ac);
    strcat(path, "\\");
    strcat(path, prefix);
  } else {
    strcpy(path, prefix);
  }
  strcat(path, name);
  FILE *file = fopen(path, "wb");
  if (!file) {
    return 0;
  }
  fwrite(buffer, size, 1, file);
  fclose(file);
  return 1;
}

// GLOBAL: LEGOBATMAN 0x009d1698
extern char PcFileDirectory[256];
// GLOBAL: LEGOBATMAN 0x009d1598
extern char PcFilePath[256];

extern "C"
    __declspec(dllimport) int __stdcall SHCreateDirectoryExA(HWND, LPCSTR,
                                                             void *);
extern char g_unk0094c048;

// FUNCTION: LEGOBATMAN 0x00527670
void PcCreateUserFolder(char *path) {
  strcpy(path, PcGetUserFolder((char *)g_unk0094d3a8, (char *)g_unk0094d3ac));
  strcat(path, "\\");
  strcat(path, (char *)g_unk0094d3a8);
  strcat(path, "\\");
  strcat(path, (char *)g_unk0094d3ac);
  DWORD attr = GetFileAttributesA(path);
  strcat(path, "\\");
  if (attr == INVALID_FILE_ATTRIBUTES && !g_unk0094c048) {
    SHCreateDirectoryExA(NULL, path, NULL);
  }
}

// FUNCTION: LEGOBATMAN 0x005277a0
// from saga-pc nu2api/platform_files.cpp
extern "C" FILE *PcOpenPlatformFile(const char *name, const char *prefix,
                                    i32 use_user_folder, const char *mode) {
  if (use_user_folder == 1) {
    strcpy(PcFileDirectory,
           PcGetUserFolder((char *)g_unk0094d3a8, (char *)g_unk0094d3ac));
    strcat(PcFileDirectory, "\\");
    strcat(PcFileDirectory, (char *)g_unk0094d3a8);
    strcat(PcFileDirectory, "\\");
    strcat(PcFileDirectory, (char *)g_unk0094d3ac);
    strcat(PcFileDirectory, "\\");
    strcat(PcFileDirectory, prefix);
  } else {
    strcpy(PcFileDirectory, prefix);
  }
  strcpy(PcFilePath, PcFileDirectory);
  strcat(PcFilePath, name);
  FILE *file = fopen(PcFilePath, mode);
  if (!file) {
    strcpy(PcFileDirectory,
           PcGetUserFolder((char *)g_unk0094d3a8, (char *)g_unk0094d3ac));
    strcat(PcFileDirectory, "\\");
    strcat(PcFileDirectory, (char *)g_unk0094d3a8);
    CreateDirectoryA(PcFileDirectory, NULL);
    strcat(PcFileDirectory, "\\");
    strcat(PcFileDirectory, (char *)g_unk0094d3ac);
    CreateDirectoryA(PcFileDirectory, NULL);
    strcat(PcFileDirectory, "\\");
    strcat(PcFileDirectory, prefix);
    CreateDirectoryA(PcFileDirectory, NULL);
    file = fopen(PcFilePath, mode);
  }
  return file;
}

// FUNCTION: LEGOBATMAN 0x00527af0
i32 Unk_00527af0(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00527b00
void SetSaveFolderParam(i32 v) { g_unk0094d3a4 = v; }

extern i32 g_unk009d136c;

// FUNCTION: LEGOBATMAN 0x00527b50
void FUN_00527b50(void *src) {
  if (src)
    NuMemCpy(g_unk009d1340, src, 0x10);
}

// FUNCTION: LEGOBATMAN 0x00527b70
void SetUnk009d136c(i32 v) { g_unk009d136c = v; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/save_folder.cpp
// FUNCTION: LEGOBATMAN 0x00527b80
extern "C" void NuHwCallParameter33(void) {
  if (NuHwParameter33 != NULL) {
    ((void (*)(void))NuHwParameter33)();
  }
}

// GLOBAL: LEGOBATMAN 0x0094d3a8
extern i32 g_unk0094d3a8;
// GLOBAL: LEGOBATMAN 0x0094d3ac
extern i32 g_unk0094d3ac;
// GLOBAL: LEGOBATMAN 0x0094d3a4
extern i32 g_unk0094d3a4;
// GLOBAL: LEGOBATMAN 0x0094d3b0
extern i32 g_unk0094d3b0;
// GLOBAL: LEGOBATMAN 0x009d1350
extern i32 g_unk009d1350;

// FUNCTION: LEGOBATMAN 0x00527b10
extern "C" void PcRegisterSaveFolder(i32 a, i32 b, i32 c, i32 d) {
  g_unk0094d3a8 = a;
  g_unk0094d3ac = b;
  g_unk0094d3a4 = c;
  g_unk0094d3b0 = d;
  g_unk009d1350 = 1;
}

extern "C" i32 PCDeviceShowCursor(i32 show);
extern i32 g_unk0094d3a0;
extern void *g_unk009d1170;
extern i32 g_unk009d1370;
extern i32(__stdcall *g_unk02a17ba4)(i32);
extern i32(__stdcall *g_unk02a17bb4)(void *);

// GLOBAL: LEGOBATMAN 0x009d1154
extern u8 g_unk009d1154[];

// FUNCTION: LEGOBATMAN 0x00527b90
u8 *Unk_00527b90(void) { return g_unk009d1154; }

// FUNCTION: LEGOBATMAN 0x00527ba0
void Unk_00527ba0(i32 value) { g_unk009d1370 = value; }

// GLOBAL: LEGOBATMAN 0x009d1330
extern i32 g_unk009d1330;

// FUNCTION: LEGOBATMAN 0x00527bb0
void Unk_00527bb0(i32 value) { g_unk009d1330 = value; }

// FUNCTION: LEGOBATMAN 0x00527bc0
void NuPCShowWinCursor(i32 show) {
  g_unk009d1370 = show;
  if (show == 1) {
    g_unk02a17bb4(g_unk009d1170);
    if (g_unk0094d3a0 != 0) {
      PCDeviceShowCursor(1);
      return;
    }
    i32(__stdcall * sc)(i32) = g_unk02a17ba4;
    if (sc(1) <= 0) {
      while (sc(1) <= 0) {
      }
    }
  } else {
    g_unk02a17bb4(NULL);
    if (g_unk0094d3a0 != 0) {
      PCDeviceShowCursor(0);
      return;
    }
    i32(__stdcall * sc)(i32) = g_unk02a17ba4;
    if (sc(0) > 0) {
      while (sc(0) > 0) {
      }
    }
  }
}

// GLOBAL: LEGOBATMAN 0x009d1358
extern f32 g_unk009d1358;

// FUNCTION: LEGOBATMAN 0x00527d40
f32 Unk_00527d40(void) { return g_unk009d1358; }

// GLOBAL: LEGOBATMAN 0x009d135c
extern f32 g_unk009d135c;

// FUNCTION: LEGOBATMAN 0x00527d50
f32 Unk_00527d50(void) { return g_unk009d135c; }
