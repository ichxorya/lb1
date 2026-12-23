// batman/pcsettingsmanager_unk.cpp: PCSettingsManager (Mac symbols);
// between pcbatman.cpp and pcapi.cpp by link order, file name unproven.

#include <stdio.h>
#include <string.h>

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "batman_types.h"

struct PadAutoCfgDevice {
  char pad0[0x4e34];
};
struct PadAutoCfg {
  char pad0[0x5e];
  i16 key;
};
struct PadAutoCfgRuntime {
  char pad0[0x4e34];
  struct Dev {
    i32 kind;
    char pad4[0x28 - 4];
    u8 action_keys_active;
    char pad29[0x17c - 0x29];
  } devices[14];
  char pad_after[0x6604 - 0x4e34 - 14 * 0x17c];
  i32 preferred_key;
  PadAutoCfg *FindConfig(u8 mask, i32 port, i32 key);
  void InstallConfig(PadAutoCfg *c, i32 pad, i32 key, i32 a, i32 b);
  void AutoConfigurePads(i32 count);
};
extern PadAutoCfgRuntime *g_inputRemap_pad;
int NuPadGetPort(int i);
void NuPadMapPlayerToPort(int player, int port);
void NuPadSetConnected(int pad, char connected);

// FUNCTION: LEGOBATMAN 0x00523b60
void PadAutoCfgRuntime::AutoConfigurePads(i32 count) {
  i32 device = 0;
  for (i32 pad = 0; pad < count; ++pad) {
    i32 linked = NuPadGetPort(pad);
    for (; device < 14; ++device) {
      if (devices[device].kind != 0 &&
          (device < 10 || device > 13 || devices[device].action_keys_active)) {
        if (device != linked) {
          NuPadMapPlayerToPort(pad, device);
          NuPadSetConnected(device, 1);
          PadAutoCfg *config = FindConfig(7, device, preferred_key);
          if (!config) {
            config = FindConfig(7, device, -1);
          }
          if (config) {
            InstallConfig(config, device, config->key, 0, 0);
          }
        }
        ++device;
        break;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005240c0
extern "C" void NuPadAutoConfigure(i32 count) {
  g_inputRemap_pad->AutoConfigurePads(count);
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005240e0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef struct nufpar_s NUFPAR;

// 0x006dd150; the legacy keys point straight at it. Name by Mac order
// (NuFParGetInt, NuFParGetOptionalInt, NuFParGetIntRDP).
i32 NuFParGetIntRDP(NUFPAR *parser);

// Settings the xRead* keyword parsers fill. The base is inferred: FileVersion
// is read first and the rest follow from +0x40c.
struct PCSettingsManager {
  i32 file_version; // 0x0
  u8 pad4[0x40c - 0x4];
  i32 screen_width;        // 0x40c
  i32 screen_height;       // 0x410
  i32 window_width;        // 0x414
  i32 window_height;       // 0x418
  i32 window_left;         // 0x41c
  i32 window_top;          // 0x420
  i32 screen_refresh_rate; // 0x424
  bool vertical_sync;      // 0x428
  u8 pad429[0x42c - 0x429];
  i32 fsaa;                      // 0x42c
  i32 widescreen;                // 0x430
  i32 texture_quality;           // 0x434
  bool force_multithreaded_d3_d; // 0x438
  bool ignore_vendor_presets;    // 0x439
  u8 pad43a[0x440 - 0x43a];
  i32 sfxvolume;      // 0x440
  i32 music_volume;   // 0x444
  i32 master_volume;  // 0x448
  bool music_enabled; // 0x44c
  u8 pad44d[0x450 - 0x44d];
  i32 mouse_sensitivity; // 0x450
  bool invert_y;         // 0x454
  bool vibration;        // 0x455
  u8 pad456[0x457 - 0x456];
  bool bloom_enabled; // 0x457
  u8 pad458[0x45a - 0x458];
  bool dof_enabled; // 0x45a
  u8 pad45b[0x460 - 0x45b];
  i32 desired_shadow_method; // 0x460
  bool shadows_enabled;      // 0x464
  u8 pad465[0x46c - 0x465];
  i32 desired_dynamic_light_quality; // 0x46c
  u8 pad470[0x472 - 0x470];
  bool speed_blur_enabled; // 0x472
  u8 pad473[0x474 - 0x473];
  bool process_colour_enabled; // 0x474
  u8 pad475[0x476 - 0x475];
  bool edge_aaenabled; // 0x476
  u8 pad477[0x478 - 0x477];
  bool ssaoenabled; // 0x478
  u8 pad479[0x47a - 0x479];
  bool allow_vendor_extensions; // 0x47a
  bool use_hires;               // 0x47b
  bool use_hires_pending;       // 0x47c
  u8 pad47d[0x480 - 0x47d];
  i32 force_shader_model; // 0x480

  static void xReadFileVersion(NUFPAR *parser);
  static void xReadScreenWidth(NUFPAR *parser);
  static void xReadScreenHeight(NUFPAR *parser);
  static void xReadWindowWidth(NUFPAR *parser);
  static void xReadWindowHeight(NUFPAR *parser);
  static void xReadWindowLeft(NUFPAR *parser);
  static void xReadWindowTop(NUFPAR *parser);
  static void xReadScreenRefreshRate(NUFPAR *parser);
  static void xReadVerticalSync(NUFPAR *parser);
  static void xReadFSAA(NUFPAR *parser);
  static void xReadWidescreen(NUFPAR *parser);
  static void xReadTextureQuality(NUFPAR *parser);
  static void xReadForceMultithreadedD3D(NUFPAR *parser);
  static void xReadIgnoreVendorPresets(NUFPAR *parser);
  static void xReadSFXVolume(NUFPAR *parser);
  static void xReadMusicVolume(NUFPAR *parser);
  static void xReadMasterVolume(NUFPAR *parser);
  static void xReadMusicEnabled(NUFPAR *parser);
  static void xReadMouseSensitivity(NUFPAR *parser);
  static void xReadInvertY(NUFPAR *parser);
  static void xReadVibration(NUFPAR *parser);
  static void xReadBloomEnabled(NUFPAR *parser);
  static void xReadDofEnabled(NUFPAR *parser);
  static void xReadDesiredShadowMethod(NUFPAR *parser);
  static void xReadShadowsEnabled(NUFPAR *parser);
  static void xReadDesiredDynamicLightQuality(NUFPAR *parser);
  static void xReadSpeedBlurEnabled(NUFPAR *parser);
  static void xReadProcessColourEnabled(NUFPAR *parser);
  static void xReadEdgeAAEnabled(NUFPAR *parser);
  static void xReadSSAOEnabled(NUFPAR *parser);
  static void xReadAllowVendorExtensions(NUFPAR *parser);
  static void xReadUseHires(NUFPAR *parser);
  static void xReadUseHiresPending(NUFPAR *parser);
  static void xReadForceShaderModel(NUFPAR *parser);
};

// GLOBAL: LEGOBATMAN 0x0094bc40
extern PCSettingsManager g_PCSettings;

// GLOBAL: LEGOBATMAN 0x009cfaf4
extern InputRemapClass *g_inputRemap;
// GLOBAL: LEGOBATMAN 0x009d0300
extern char g_pcInputName[];
// FUNCTION: LEGOBATMAN 0x00523740
void FUN_00523740(void) { g_inputRemap->FUN_00522d00(); }
namespace pcfull {

struct PC_INPUT_SAMPLE {
  u8 analog[8];
  u32 buttons;
};

struct PC_INPUT_RAW_SAMPLE {
  i16 axes[32];
  u8 buttons[132];
};

struct PC_INPUT_MOUSE_RUNTIME {
  u8 motion[0x48];
  u8 clear_end;
  u8 port_activity[14];
  u8 unknown_57;
  i32 custom_bindings_active;
};

struct PC_INPUT_CAPTURE {
  i8 kind[3];
  u8 unknown_03;
  i16 value[3];
};

struct PC_INPUT_COMMAND {
  i8 active;
  i8 axis;
  i8 button;
  u8 unknown_03;
  u16 value;
};

struct PC_INPUT_DEVICE {
  u8 unknown_00[0x28];
  u8 action_keys_active;
  u8 unknown_29[0xee - 0x29];
  struct {
    u16 first;
    u16 second;
  } reset_pairs[32];
  u8 unknown_16e[2];
  PC_INPUT_SAMPLE sample;
};

struct PC_INPUT_RUNTIME {
  u8 primary[0x2700];
  u8 secondary[0x2700];
  i32 pending_binding;
  u32 read_mask;
  u32 action_mask;
  u32 completed_mask;
  u8 keyboard_polled;
  u8 mouse_polled;
  u8 suppress_key_1;
  char blocked_keys[33];
  PC_INPUT_DEVICE devices[14];
  PC_INPUT_MOUSE_RUNTIME mouse;
  u8 auxiliary_bindings[0x200];
  u8 unknown_6558[0x10];
  i32 axis_threshold;
  i32 motion_threshold;
  f32 ramp_seconds;
  u8 capture_available;
  u8 unknown_6575;
  PC_INPUT_CAPTURE staged_capture[14];
  u8 unknown_6602[2];
  i32 preferred_key;
  i32 captured_port;
  PC_INPUT_CAPTURE captures[14];
  u8 unknown_6698[0x82];
  u8 first_mouse;
  u8 unknown_671b;
  PC_INPUT_RAW_SAMPLE raw_sample;
  i8 keyboard_ui_override;
  u8 mouse_ui_override;
  u8 unknown_67e2[2];
  i32 shutdown_state;
  i32 replay_frame;
  i32 replay_length;
  PC_INPUT_COMMAND commands[32];
  u8 *keyboard_state;

  PC_INPUT_RUNTIME();
  i32 UpdateMouse();
  void CaptureBinding(i32 port);
  void ApplyMouseAxis(PC_INPUT_SAMPLE *sample);
  i32 TranslateBindings(i32 port, PC_INPUT_SAMPLE *out, i32 valid,
                        PC_INPUT_RAW_SAMPLE *raw,
                        PC_INPUT_MOUSE_RUNTIME *motion, u8 **keys);
  i32 SampleDevice(i32 port, PC_INPUT_RAW_SAMPLE *sample);
  void InitKeyboardProfiles();
};

} // namespace pcfull

struct PC_INPUT_RUNTIME {
  void InitializeDefaultRecords();
};
struct Unk0051ccb0 {
  void FUN_0051ccb0();
};

// GLOBAL: LEGOBATMAN 0x008514cc
extern const f32 g_unk008514cc;
// GLOBAL: LEGOBATMAN 0x009cff54
extern void (*g_unk009cff54)(void *);
// GLOBAL: LEGOBATMAN 0x009cfae8
extern char *g_unk009cfae8;
// GLOBAL: LEGOBATMAN 0x009cfb1c
extern char *g_unk009cfb1c;
// GLOBAL: LEGOBATMAN 0x0094aa98
extern char *g_unk0094aa98;
extern char g_unk00945f80[];
extern char g_unk00946060[];
extern char g_unk00946140[];
extern char g_unk00946220[];
extern char g_unk00946300[];
extern char g_unk009463e0[];
extern char g_unk009464c0[];
extern char g_unk009465a0[];
extern char g_unk00946680[];
extern char g_unk00946760[];
extern char g_unk00946840[];
extern char g_unk00946920[];
extern char g_unk00946a00[];
extern char g_unk00946ae0[];
extern char g_unk00946bc0[];
extern char g_unk00946ca0[];
extern char g_unk00947058[];
extern char g_unk00947410[];
extern char g_unk009477c8[];
extern char g_unk00947b80[];
extern char g_unk00947ef8[];
extern char g_unk00948270[];
extern char g_unk009485e8[];
extern char g_unk00948960[];
extern char g_unk00948cd8[];
extern char g_unk00949090[];
extern char g_unk00949448[];
extern char g_unk00949800[];
extern char g_unk00949bb8[];
extern char g_unk00949f70[];
extern char g_unk0094a328[];
extern char g_unk0094a6e0[];
i32 NuLanguageGet(void);

#define SET_TEXT_INPUT_TABLES(names, labels)                                   \
  g_unk009cfae8 = names;                                                       \
  g_unk009cfb1c = names;                                                       \
  g_unk0094aa98 = labels;                                                      \
  break

// STUB: LEGOBATMAN 0x00523750
pcfull::PC_INPUT_RUNTIME::PC_INPUT_RUNTIME() {
  memset(devices, 0, sizeof(devices));
  memset(primary, 0, sizeof(primary));
  memset(secondary, 0, sizeof(secondary));
  memset(&mouse, 0, 0x48);
  keyboard_state = NULL;
  memset(&raw_sample, 0, sizeof(raw_sample));
  memset(auxiliary_bindings, 0, sizeof(auxiliary_bindings));
  for (i32 i = 0; i < 32; ++i) {
    commands[i].active = 0;
    commands[i].button = -1;
    commands[i].axis = -1;
    commands[i].value = 0;
  }
  shutdown_state = 0;
  ((Unk0051ccb0 *)this)->FUN_0051ccb0();
  pending_binding = -1;
  first_mouse = 1;
  action_mask = 0;
  completed_mask = 0;
  for (i32 j = 0; j < 14; ++j) {
    mouse.port_activity[j] = 0;
    captures[j].kind[2] = 0;
    captures[j].kind[0] = 0;
    captures[j].kind[1] = 0;
    staged_capture[j].kind[2] = 0;
    staged_capture[j].kind[0] = 0;
    staged_capture[j].kind[1] = 0;
  }
  captured_port = -1;
  keyboard_ui_override = 0;
  preferred_key = 0;
  mouse.custom_bindings_active = 0;
  suppress_key_1 = 0;
  blocked_keys[0] = '\xff';
  for (i32 k = 0; k < 14; ++k) {
    for (i32 m = 0; m < 32; ++m) {
      devices[k].reset_pairs[m].first = 0;
      devices[k].reset_pairs[m].second = 0;
    }
  }
  ramp_seconds = g_unk008514cc;
  axis_threshold = 0x1fff;
  motion_threshold = 32;
  read_mask = 0;
  keyboard_polled = 0;
  mouse_polled = 0;
  mouse_ui_override = 0;
  ((::PC_INPUT_RUNTIME *)this)->InitializeDefaultRecords();
  if (g_unk009cff54) {
    g_unk009cff54(this);
  }
  InitKeyboardProfiles();
  switch (NuLanguageGet()) {
  case 2:
    SET_TEXT_INPUT_TABLES(g_unk00945f80, g_unk00946ca0);
  case 0:
    SET_TEXT_INPUT_TABLES(g_unk00946060, g_unk00947410);
  case 5:
    SET_TEXT_INPUT_TABLES(g_unk009465a0, g_unk00947b80);
  case 7:
    SET_TEXT_INPUT_TABLES(g_unk00946680, g_unk00947ef8);
  case 4:
    SET_TEXT_INPUT_TABLES(g_unk00946760, g_unk00948270);
  case 6:
    SET_TEXT_INPUT_TABLES(g_unk00946840, g_unk009485e8);
  case 10:
    SET_TEXT_INPUT_TABLES(g_unk00946920, g_unk00948960);
  case 17:
    SET_TEXT_INPUT_TABLES(g_unk00946ae0, g_unk00949448);
  case 16:
    SET_TEXT_INPUT_TABLES(g_unk00946a00, g_unk00949090);
  case 15:
    SET_TEXT_INPUT_TABLES(g_unk00946bc0, g_unk009477c8);
  case 8:
    SET_TEXT_INPUT_TABLES(g_unk00946140, g_unk00948cd8);
  case 9:
    SET_TEXT_INPUT_TABLES(g_unk009464c0, g_unk00949bb8);
  case 18:
    SET_TEXT_INPUT_TABLES(g_unk009464c0, g_unk00949800);
  case 11:
    SET_TEXT_INPUT_TABLES(g_unk00946220, g_unk00949f70);
  case 12:
    SET_TEXT_INPUT_TABLES(g_unk00946300, g_unk0094a328);
  case 13:
    SET_TEXT_INPUT_TABLES(g_unk009463e0, g_unk0094a6e0);
  default:
    SET_TEXT_INPUT_TABLES(g_unk00945f80, g_unk00947058);
  }
}

#undef SET_TEXT_INPUT_TABLES

struct PcDiDeviceCaps {
  u32 size;
  u32 flags;
  u32 device_type;
  u32 axes;
  u32 buttons;
  u32 povs;
  u32 rest[5];
};
struct PcDiProperty {
  u32 size;
  u32 header_size;
  u32 object;
  u32 how;
  u32 data;
};
struct PcDiDevice;
struct PcDiDeviceVtbl {
  u8 pad00[0xc];
  i32(__stdcall *get_capabilities)(PcDiDevice *, PcDiDeviceCaps *);
  u8 pad10[0x18 - 0x10];
  i32(__stdcall *set_property)(PcDiDevice *, const void *,
                               const PcDiProperty *);
  i32(__stdcall *acquire)(PcDiDevice *);
  u8 pad20[0x2c - 0x20];
  i32(__stdcall *set_format)(PcDiDevice *, const void *);
  u8 pad30[0x34 - 0x30];
  i32(__stdcall *set_cooperative_level)(PcDiDevice *, void *, u32);
};
struct PcDiDevice {
  PcDiDeviceVtbl *methods;
};
struct DiInstance;
struct PcDiFactory;
typedef i32(__stdcall *PcDiEnumCallback)(const DiInstance *, void *);
struct PcDiFactory {
  virtual i32 __stdcall QueryInterface(const void *iid, void **out);
  virtual u32 __stdcall AddRef();
  virtual u32 __stdcall Release();
  virtual i32 __stdcall CreateDevice(const void *guid, PcDiDevice **device,
                                     void *outer);
  virtual i32 __stdcall EnumDevices(u32 device_class, PcDiEnumCallback callback,
                                    void *context, u32 flags);
};
struct PcKeyboardOwner {
  f32 rescan_interval;
  i32 rescan_count;
  f32 rescan_timer;
  i32 device_count;
  u8 pad10[0x20 - 0x10];
  PcDiDevice *mouse;
  void *keyboard;
  u8 pad28[0x30 - 0x28];
  PcDiFactory *factory;
  i32 mouse_axes;
  i32 mouse_buttons;
};

// GLOBAL: LEGOBATMAN 0x009d0888
extern PcKeyboardOwner nu_keyboard_owner;
// GLOBAL: LEGOBATMAN 0x009cff58
extern u8 nu_keyboard_device_flags;
// GLOBAL: LEGOBATMAN 0x0094d3a0
extern i32 g_unk0094d3a0;
// GLOBAL: LEGOBATMAN 0x009d02a9
extern signed char g_pcInputUnk009d02a9;
// GLOBAL: LEGOBATMAN 0x009cff8c
static i32 PcXInputDeviceCount = 0;
// GLOBAL: LEGOBATMAN 0x0094aa9c
extern i32 PcInputSelectedPort;
// GLOBAL: LEGOBATMAN 0x00851af4
extern const f32 g_unk00851af4;
// GLOBAL: LEGOBATMAN 0x008a70d4
extern const u8 g_unk008a70d4[16];
// GLOBAL: LEGOBATMAN 0x008a6f74
extern const u8 g_unk008a6f74[16];
// GLOBAL: LEGOBATMAN 0x0090a0bc
extern u8 g_unk0090a0bc[];

extern "C" i32 __stdcall DirectInput8Create(void *instance, u32 version,
                                            const void *iid, void **out,
                                            void *outer);
extern i32 __stdcall DIEnumDevicesCallback(const DiInstance *instance,
                                           void *unused);
void PcInput_EnableKeyboards(const i16 *keys, i32 count);
f32 NuTimeGetFrameTime(void);
i32 NuPadGetPort(i32 player);

struct Unk009d0888Obj {
  u8 *Fn51eb90();
};
struct RsOwner {
  void RescanDevices();
};
struct Unk00521550Obj {
  u32 Fn(i32 a, u32 b);
};

static inline i32 PcInput_OutputEnabled() {
  return !(nu_keyboard_device_flags & 4) && g_unk0094d3a0;
}

static inline i32 PcInput_PortIsKeyboard(i32 port) {
  return port >= 10 && port < 14;
}

// __restrict: the original tests nu_keyboard_device_flags before the *buttons
// store, so it knew the store cannot reach that global.
// FUNCTION: LEGOBATMAN 0x00523c30
i32 InputRemapClass::FUN_00523c30(i32 port, u8 *lx, u8 *ly, u8 *rx, u8 *ry,
                                  u8 *l1, u8 *l2, u8 *r1, u8 *r2,
                                  u32 *__restrict buttons, u8 *unknown,
                                  i32 *flags) {
  pcfull::PC_INPUT_RUNTIME *runtime = (pcfull::PC_INPUT_RUNTIME *)this;
  i32 valid = 0;
  if (PcInput_PortIsKeyboard(port) &&
      !runtime->devices[port].action_keys_active) {
    return 0;
  }
  if (!runtime->keyboard_polled) {
    if (nu_keyboard_owner.rescan_count > 0) {
      nu_keyboard_owner.rescan_timer =
          (f32)((f64)nu_keyboard_owner.rescan_timer - NuTimeGetFrameTime());
      if (nu_keyboard_owner.rescan_timer <= 0.0f) {
        nu_keyboard_owner.rescan_timer += nu_keyboard_owner.rescan_interval;
        --nu_keyboard_owner.rescan_count;
        ((RsOwner *)&nu_keyboard_owner)->RescanDevices();
      }
    }
    if (!runtime->keyboard_polled) {
      runtime->keyboard_polled = 1;
      runtime->keyboard_state =
          ((Unk009d0888Obj *)&nu_keyboard_owner)->Fn51eb90();
    }
  }
  runtime->UpdateMouse();
  pcfull::PC_INPUT_SAMPLE *sample = &runtime->devices[port].sample;
  if (!(runtime->read_mask & (1u << port))) {
    runtime->read_mask |= 1u << port;
    valid = runtime->SampleDevice(port, &runtime->raw_sample);
    if ((runtime->action_mask & (1u << port)) && valid) {
      runtime->CaptureBinding(port);
    }
    runtime->TranslateBindings(port, sample, valid, &runtime->raw_sample,
                               &runtime->mouse, &runtime->keyboard_state);
    if ((port == 10 || port == 12) && !runtime->keyboard_ui_override) {
      runtime->ApplyMouseAxis(sample);
    }
    if (runtime->keyboard_ui_override && valid) {
      if (PcInput_PortIsKeyboard(port)) {
        sample->buttons = 0;
      }
      int player = g_pcInputUnk009d02a9;
      i32 linked = NuPadGetPort(player);
      if (port == linked || (linked == -1 && PcInput_PortIsKeyboard(port))) {
        sample->buttons =
            ((Unk00521550Obj *)runtime)->Fn(port, sample->buttons);
      }
    }
  }
  *buttons = sample->buttons;
  if (PcInput_OutputEnabled()) {
    *lx = sample->analog[0];
    *ly = sample->analog[1];
    *rx = sample->analog[2];
    *ry = sample->analog[3];
    *l1 = sample->analog[4];
    *l2 = sample->analog[5];
    *r1 = sample->analog[6];
    *r2 = sample->analog[7];
  } else {
    *lx = 0x80;
    *ly = 0x80;
    *rx = 0x80;
    *ry = 0x80;
    *l1 = 0x80;
    *l2 = 0x80;
    *r1 = 0x80;
    *r2 = 0x80;
    *buttons = 0;
  }
  *unknown = 0;
  *flags = 0;
  return valid;
}

struct Unk00528e60Obj {
  void FUN_00523ea0(i32 a, i32 b);
};

// FUNCTION: LEGOBATMAN 0x00523ea0
void Unk00528e60Obj::FUN_00523ea0(i32 a, i32 b) {
  PcKeyboardOwner *owner = (PcKeyboardOwner *)this;
  void *window = (void *)a;
  void *instance = (void *)b;
  DirectInput8Create(instance, 0x800, g_unk008a70d4, (void **)&owner->factory,
                     NULL);
  owner->factory->CreateDevice(g_unk008a6f74, &owner->mouse, NULL);
  {
    PcDiDeviceCaps capabilities;
    capabilities.size = sizeof(capabilities);
    owner->mouse->methods->get_capabilities(owner->mouse, &capabilities);
    if (capabilities.flags & 1) {
      owner->mouse_axes = capabilities.axes;
      owner->mouse_buttons = capabilities.buttons;
      owner->mouse->methods->set_cooperative_level(owner->mouse, window, 5);
      owner->mouse->methods->set_format(owner->mouse, g_unk0090a0bc);
      PcDiProperty property;
      property.header_size = 16;
      property.size = sizeof(property);
      property.how = 0;
      property.object = 0;
      property.data = 0;
      owner->mouse->methods->set_property(owner->mouse, (const void *)2,
                                          &property);
      property.size = sizeof(property);
      property.header_size = 16;
      property.object = 0;
      property.how = 0;
      property.data = 16;
      owner->mouse->methods->set_property(owner->mouse, (const void *)1,
                                          &property);
      owner->mouse->methods->acquire(owner->mouse);
    } else {
      owner->mouse_axes = 0;
      owner->mouse_buttons = 0;
    }
  }
  g_inputRemap = (InputRemapClass *)new pcfull::PC_INPUT_RUNTIME;
  PcInput_EnableKeyboards(NULL, 0);
  PcDiFactory *f = owner->factory;
  PcXInputDeviceCount = 0;
  owner->device_count = 0;
  f->EnumDevices(3, DIEnumDevicesCallback, NULL, 1);
  owner->factory->EnumDevices(2, DIEnumDevicesCallback, NULL, 1);
  owner->factory->EnumDevices(4, DIEnumDevicesCallback, NULL, 1);
  nu_keyboard_owner.rescan_interval = g_unk00851af4;
  nu_keyboard_owner.rescan_timer = g_unk00851af4;
  PcInputSelectedPort = -1;
  nu_keyboard_owner.rescan_count = 3;
}

// FUNCTION: LEGOBATMAN 0x00524070
extern "C" i32 NuPadReadOutputs(i32 port, u8 *lx, u8 *ly, u8 *rx, u8 *ry,
                                u8 *l1, u8 *l2, u8 *r1, u8 *r2, u32 *buttons,
                                u8 *unknown, i32 *flags) {
  if (g_inputRemap != 0) {
    return g_inputRemap->FUN_00523c30(port, lx, ly, rx, ry, l1, l2, r1, r2,
                                      buttons, unknown, flags);
  }
  return 0;
}

int NuPadGetPort(int i);

// FUNCTION: LEGOBATMAN 0x005235c0
extern "C" char *PcInput_GetInputName(int pad, int ctrl, int a3, int a4) {
  g_inputRemap->MakeCtrlStringEx(pad, ctrl, g_pcInputName, a3, a4, 1, 1, "()");
  return g_pcInputName;
}

// FUNCTION: LEGOBATMAN 0x00523600
extern "C" i32 PcInput_GetCtrlInputString(int pad, int ctrl, char *out) {
  InputRemapClass *remap = g_inputRemap;
  if (pad < 0)
    pad = 0;
  pad = NuPadGetPort(pad);
  if (ctrl >= 0)
    return remap->MakeCtrlStringEx(pad, ctrl, out, 0, 0, 1, 1, "()");
  *out = 0;
  return 0;
}

struct PC_INPUT_CONFIG {
  char name[64];
  u8 unknown_40[0x9c - 0x40];
};

struct PcLoadDevice {
  i32 kind;
  u8 unknown_004[0x178];
};

struct PcLoadRuntime {
  u8 primary[0x4e34];
  PcLoadDevice devices[14];
  PC_INPUT_CONFIG *FindConfig(u8 mask, i32 port, i32 key);
  void InstallConfig(PC_INPUT_CONFIG *config, i32 port, i32 key, i32 auxiliary,
                     i32 auxiliary_port);
  void ExportConfig(i32 port, PC_INPUT_CONFIG *config, i32 auxiliary, i32 bank,
                    i32 key);
  void FUN_0051caf0(void *arr, i32 count, PC_INPUT_CONFIG *entry);
};

void NuPadMapPlayerToPort(int player, int port);
int NuPadGetPlayer(int pad);

// FUNCTION: LEGOBATMAN 0x00523650
extern "C" void PcInputLoadPlayerConfigs(i32 player) {
  PcLoadRuntime *runtime = (PcLoadRuntime *)g_inputRemap;
  PC_INPUT_CONFIG config;
  for (i32 port = 0; port < 14; ++port) {
    i32 owner = NuPadGetPlayer(port);
    if (runtime->devices[port].kind != 0 && (owner == -1 || owner == player)) {
      PC_INPUT_CONFIG *found = runtime->FindConfig(3, port, player);
      if (found == NULL) {
        found = runtime->FindConfig(3, port, -1);
        if (found == NULL) {
          continue;
        }
        runtime->InstallConfig(found, port, player, 1, player);
        runtime->ExportConfig(port, &config, 1, player, player);
        runtime->FUN_0051caf0(runtime->primary, 64, &config);
        ((InputRemapClass *)runtime)->FUN_00522d00();
        runtime->InstallConfig(&config, port, player, 0, -1);
      }
      NuPadMapPlayerToPort(player, port);
      NuPadSetConnected(port, 1);
      return;
    }
  }
}

struct PCSettingsView {
  char pad0[0x456];
  bool flag456;
  char pad457;
  bool flag458;
  void SetFlag(bool v);
};

struct PCSettingsView2 {
  char pad0[0x430];
  i32 v430;
  void SetV(i32 v);
};
extern i32 g_unk0094c070;
extern i32 g_unk009d0efc;
extern i32 g_unk00adf658;

struct Unk_00524100_s {
  u8 unk_00[0x47b];
  u8 value; // 0x47b
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x00524100
u8 Unk_00524100_s::Get() { return value; }

struct Unk_00524110_s {
  u8 unk_00[0x608];
  i32 value; // 0x608
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x00524110
i32 *Unk_00524110_s::Get() { return &value; }

// FUNCTION: LEGOBATMAN 0x005246d0
void PCSettingsView2::SetV(i32 v) {
  v430 = v;
  i32 t = g_unk0094c070;
  if (t == 3)
    t = g_unk009d0efc;
  g_unk00adf658 = t;
}

// FUNCTION: LEGOBATMAN 0x00524700
void PCSettingsView::SetFlag(bool v) {
  flag456 = v;
  if (!v)
    flag458 = v;
}

// FUNCTION: LEGOBATMAN 0x00524720
void PCSettingsManager::xReadFileVersion(NUFPAR *parser) {
  g_PCSettings.file_version = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524740
void PCSettingsManager::xReadScreenWidth(NUFPAR *parser) {
  g_PCSettings.screen_width = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524760
void PCSettingsManager::xReadScreenHeight(NUFPAR *parser) {
  g_PCSettings.screen_height = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524780
void PCSettingsManager::xReadWindowWidth(NUFPAR *parser) {
  g_PCSettings.window_width = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x005247a0
void PCSettingsManager::xReadWindowHeight(NUFPAR *parser) {
  g_PCSettings.window_height = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x005247c0
void PCSettingsManager::xReadWindowLeft(NUFPAR *parser) {
  g_PCSettings.window_left = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x005247e0
void PCSettingsManager::xReadWindowTop(NUFPAR *parser) {
  g_PCSettings.window_top = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524800
void PCSettingsManager::xReadScreenRefreshRate(NUFPAR *parser) {
  g_PCSettings.screen_refresh_rate = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524820
void PCSettingsManager::xReadVerticalSync(NUFPAR *parser) {
  g_PCSettings.vertical_sync = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524840
void PCSettingsManager::xReadFSAA(NUFPAR *parser) {
  g_PCSettings.fsaa = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524860
void PCSettingsManager::xReadWidescreen(NUFPAR *parser) {
  g_PCSettings.widescreen = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524880
void PCSettingsManager::xReadTextureQuality(NUFPAR *parser) {
  g_PCSettings.texture_quality = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x005248a0
void PCSettingsManager::xReadForceMultithreadedD3D(NUFPAR *parser) {
  g_PCSettings.force_multithreaded_d3_d = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x005248c0
void PCSettingsManager::xReadIgnoreVendorPresets(NUFPAR *parser) {
  g_PCSettings.ignore_vendor_presets = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x005248e0
void PCSettingsManager::xReadSFXVolume(NUFPAR *parser) {
  g_PCSettings.sfxvolume = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524900
void PCSettingsManager::xReadMusicVolume(NUFPAR *parser) {
  g_PCSettings.music_volume = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524920
void PCSettingsManager::xReadMasterVolume(NUFPAR *parser) {
  g_PCSettings.master_volume = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524940
void PCSettingsManager::xReadMusicEnabled(NUFPAR *parser) {
  g_PCSettings.music_enabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524960
void PCSettingsManager::xReadMouseSensitivity(NUFPAR *parser) {
  g_PCSettings.mouse_sensitivity = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524980
void PCSettingsManager::xReadInvertY(NUFPAR *parser) {
  g_PCSettings.invert_y = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x005249a0
void PCSettingsManager::xReadVibration(NUFPAR *parser) {
  g_PCSettings.vibration = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x005249c0
void PCSettingsManager::xReadBloomEnabled(NUFPAR *parser) {
  g_PCSettings.bloom_enabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x005249e0
void PCSettingsManager::xReadDofEnabled(NUFPAR *parser) {
  g_PCSettings.dof_enabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524a00
void PCSettingsManager::xReadDesiredShadowMethod(NUFPAR *parser) {
  g_PCSettings.desired_shadow_method = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524a20
void PCSettingsManager::xReadShadowsEnabled(NUFPAR *parser) {
  g_PCSettings.shadows_enabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524a40
void PCSettingsManager::xReadDesiredDynamicLightQuality(NUFPAR *parser) {
  g_PCSettings.desired_dynamic_light_quality = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524a60
void PCSettingsManager::xReadSpeedBlurEnabled(NUFPAR *parser) {
  g_PCSettings.speed_blur_enabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524a80
void PCSettingsManager::xReadProcessColourEnabled(NUFPAR *parser) {
  g_PCSettings.process_colour_enabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524aa0
void PCSettingsManager::xReadEdgeAAEnabled(NUFPAR *parser) {
  g_PCSettings.edge_aaenabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524ac0
void PCSettingsManager::xReadSSAOEnabled(NUFPAR *parser) {
  g_PCSettings.ssaoenabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524ae0
void PCSettingsManager::xReadAllowVendorExtensions(NUFPAR *parser) {
  g_PCSettings.allow_vendor_extensions = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524b00
void PCSettingsManager::xReadUseHires(NUFPAR *parser) {
  g_PCSettings.use_hires = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524b20
void PCSettingsManager::xReadUseHiresPending(NUFPAR *parser) {
  g_PCSettings.use_hires_pending = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524b40
void PCSettingsManager::xReadForceShaderModel(NUFPAR *parser) {
  g_PCSettings.force_shader_model = NuFParGetIntRDP(parser);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_pcsettingsmanager_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}

extern u8 g_unk0094c0bb;

extern i32 g_unk009d0ed8;
extern i32 g_unk009d0edc;
extern i32 g_unk009d0ee0;

struct UnkSettingsClamp {
  char pad0[0x40c];
  i32 f40c;
  i32 f410;
  i32 f414;
  i32 f418;
  char pad41c[8];
  i32 f424;
  char pad428[4];
  i32 f42c;
  i32 f430;
  i32 f434;
  char pad438[8];
  i32 f440;
  i32 f444;
  i32 f448;
  char pad44c[0x10];
  i32 f45c;
  i32 f460;
  char pad464[4];
  i32 f468;
  i32 f46c;
  char pad470[0x10];
  i32 f480;
  void Validate();
};

// FUNCTION: LEGOBATMAN 0x00524b70
void UnkSettingsClamp::Validate() {
  if (f40c <= 0)
    f40c = g_unk009d0ed8;
  if (f410 <= 0)
    f410 = g_unk009d0edc;
  if (f414 <= 0)
    f414 = f40c;
  if (f418 <= 0)
    f418 = f410;
  if (f424 < 0)
    f424 = g_unk009d0ee0;
  if (f42c < 0 || f42c >= 5)
    f42c = 0;
  if (f430 < 0 || f430 > 3)
    f430 = 3;
  if (f434 < 0 || f434 >= 2)
    f434 = 1;
  if (f440 < 0 || f440 > 10)
    f440 = 10;
  if (f444 < 0 || f444 > 10)
    f444 = 10;
  if (f448 < 0 || f448 > 10)
    f448 = 10;
  if (f45c < 0 || f45c >= 3)
    f45c = 2;
  if (f460 < 0 || f460 >= 3)
    f460 = 2;
  if (f468 < 0 || f468 >= 3)
    f468 = 2;
  if (f46c < 0 || f46c >= 3)
    f46c = 2;
  if (f480 < 0 || f480 > 3)
    f480 = 0;
}

struct PcCfgLoadView {
  char pad0[4];
  char path[0x400];
  const char *p404;
  u8 f408;
  char pad409[3];
  i32 f40c;
  i32 f410;
  i32 f414;
  i32 f418;
  i32 f41c;
  i32 f420;
  i32 f424;
  u8 f428;
  char pad429[3];
  i32 f42c;
  i32 f430;
  i32 f434;
  u8 f438;
  u8 f439;
  char pad43a[2];
  i32 f43c;
  i32 f440;
  i32 f444;
  i32 f448;
  u8 f44c;
  char pad44d[3];
  i32 f450;
  u8 f454;
  u8 f455;
  char pad456;
  u8 f457;
  char pad458[2];
  u8 f45a;
  char pad45b;
  i32 f45c;
  i32 f460;
  u8 f464;
  char pad465[3];
  i32 f468;
  i32 f46c;
  char pad470[2];
  u8 f472;
  char pad473;
  u8 f474;
  char pad475;
  u8 f476;
  char pad477;
  u8 f478;
  char pad479;
  u8 f47a;
  u8 f47b;
  u8 f47c;
  char pad47d;
  u8 f47e;
  char pad47f;
  i32 f480;
  void FUN_00524140();
  void FUN_00524330();
  void FUN_00524b70();
  void FUN_00524df0();
};

// FUNCTION: LEGOBATMAN 0x00524ce0
void FUN_00524ce0(void) { ((PcCfgLoadView *)&g_PCSettings)->FUN_00524330(); }

// FUNCTION: LEGOBATMAN 0x00524cf0
bool IsUnk0094c0bbSet(void) { return g_unk0094c0bb != 0; }

#include <string.h>

void PcCreateUserFolder(char *path);
struct PcCfgView {
  i32 f0;
  char path[0x400];
  void *p404;
  u8 f408;
  char pad409[0x43c - 0x409];
  i32 f43c;
  char pad440[0x456 - 0x440];
  u8 f456;
  char pad457;
  u8 f458;
  u8 f459;
  char pad45a[0x470 - 0x45a];
  u8 f470;
  u8 f471;
  char pad472;
  u8 f473;
  char pad474;
  u8 f475;
  char pad476;
  u8 f477;
  char pad478;
  u8 f479;
  char pad47a[0x47d - 0x47a];
  u8 f47d;
  u8 f47e;
  char pad47f[0x484 - 0x47f];
  i32 f484;
  u8 f488;
  char pad489[0x48c - 0x489];
  i32 f48c;
  u8 f490;
  PcCfgView();
  void FUN_00524140();
  void FUN_00524d80(void *a, int b, u8 c);
};

// STUB: LEGOBATMAN 0x00524d00
PcCfgView::PcCfgView() {
  f408 = 0;
  f475 = 0;
  f477 = 0;
  f479 = 0;
  f488 = 0;
  f48c = 0;
  f490 = 0;
  f0 = -1;
  f43c = 1;
  f456 = 1;
  f458 = 1;
  f459 = 1;
  f470 = 1;
  f471 = 1;
  f473 = 1;
  f47d = 1;
  f484 = 0x5a;
  FUN_00524140();
}

// FUNCTION: LEGOBATMAN 0x00524d80
void PcCfgView::FUN_00524d80(void *a, int b, u8 c) {
  f408 = c;
  if (!c) {
    PcCreateUserFolder(path);
    strcat(path, "pcconfig.txt");
  }
  p404 = a;
  f47e = b;
  FUN_00524140();
}

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"

NUFPAR *NuFParCreate(char *filename);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
void NuFileGetAppDirectory(char *dest);
extern "C" __declspec(dllimport) long __stdcall RegOpenKeyExA(void *key,
                                                              const char *sub,
                                                              unsigned long opt,
                                                              unsigned long sam,
                                                              void **out);
extern "C" __declspec(dllimport) long __stdcall RegQueryValueExA(
    void *key, const char *name, unsigned long *reserved, unsigned long *type,
    unsigned char *data, unsigned long *size);
extern "C" __declspec(dllimport) long __stdcall RegCloseKey(void *key);
extern "C" __declspec(dllimport) long __stdcall RegSetValueExA(
    void *key, const char *name, unsigned long reserved, unsigned long type,
    const unsigned char *data, unsigned long size);

// GLOBAL: LEGOBATMAN 0x0094ba60
extern char g_pcConfigKeywords[];

// GLOBAL: LEGOBATMAN 0x0094bb90
extern i32 g_unk0094bb90; // config file version

// Writes the settings back to the config file (and the Hires registry value).
// FUNCTION: LEGOBATMAN 0x00524330
void PcCfgLoadView::FUN_00524330() {
  char buf[0x100];
  void *key;
  i32 value;
  FILE *fp;
  if (f408 != 0)
    return;
  fp = fopen(path, "w");
  if (fp == 0)
    return;
  fprintf(fp, "FileVersion                 %d\n", g_unk0094bb90);
  fprintf(fp, "ScreenWidth                 %d\n", f40c);
  fprintf(fp, "ScreenHeight                %d\n", f410);
  fprintf(fp, "WindowWidth                 %d\n", f414);
  fprintf(fp, "WindowHeight                %d\n", f418);
  fprintf(fp, "WindowLeft                  %d\n", f41c);
  fprintf(fp, "WindowTop                   %d\n", f420);
  fprintf(fp, "ScreenRefreshRate           %d\n", f424);
  fprintf(fp, "VerticalSync                %d\n", f428);
  fprintf(fp, "FSAA                        %d\n", f42c);
  fprintf(fp, "Widescreen                  %d\n", f430);
  fprintf(fp, "TextureQuality              %d\n", f434);
  fprintf(fp, "ForceMultithreadedD3D       %d\n", f438);
  fprintf(fp, "IgnoreVendorPresets         %d\n", f439);
  fprintf(fp, "SFXVolume                   %d\n", f440);
  fprintf(fp, "MusicVolume                 %d\n", f444);
  fprintf(fp, "MasterVolume                %d\n", f448);
  fprintf(fp, "MusicEnabled                %d\n", f44c != 0);
  fprintf(fp, "MouseSensitivity            %d\n", f450);
  fprintf(fp, "InvertY                     %d\n", f454);
  fprintf(fp, "Vibration                   %d\n", f455);
  fprintf(fp, "BloomEnabled                %d\n", f457 != 0);
  fprintf(fp, "DofEnabled                  %d\n", f45a != 0);
  fprintf(fp, "DesiredShadowMethod         %d\n", f460);
  fprintf(fp, "ShadowsEnabled              %d\n", f464 != 0);
  fprintf(fp, "DesiredDynamicLightQuality  %d\n", f46c);
  fprintf(fp, "SpeedBlurEnabled            %d\n", f472 != 0);
  fprintf(fp, "ProcessColourEnabled        %d\n", f474 != 0);
  fprintf(fp, "EdgeAAEnabled               %d\n", f476 != 0);
  fprintf(fp, "SSAOEnabled                 %d\n", f478 != 0);
  fprintf(fp, "AllowVendorExtensions       %d\n", f47a != 0);
  fprintf(fp, "UseHires                    %d\n", f47b != 0);
  fprintf(fp, "UseHiresPending             %d\n", f47c != 0);
  fprintf(fp, "ForceShaderModel            %d\n", f480);
  if (p404 != 0 && f47e != 0) {
    NuStrCpy(buf, "SOFTWARE\\");
    NuStrCat(buf, p404);
    if (RegOpenKeyExA((void *)0x80000001, buf, 0, 2, &key) == 0) {
      value = f47c != 0;
      RegSetValueExA(key, "Hires", 0, 4, (const unsigned char *)&value, 4);
      RegCloseKey(key);
    }
  }
  fclose(fp);
}

// FUNCTION: LEGOBATMAN 0x00524df0
void PcCfgLoadView::FUN_00524df0() {
  char buf[0x104];
  void *key;
  unsigned long size;
  u32 value;
  NUFPAR *fp;
  if (f408 != 0)
    return;
  fp = NuFParCreate(path);
  if (fp == 0) {
    NuFileGetAppDirectory(buf);
    strcat(buf, "pcconfig.txt");
    fp = NuFParCreate(buf);
    if (fp == 0) {
      FUN_00524140();
      FUN_00524330();
      return;
    }
  }
  NuFParPushCom(fp, g_pcConfigKeywords);
  NuFParGetLine(fp);
  while (*fp->line_buf != 0) {
    NuFParGetWord(fp);
    NuFParInterpretWord(fp);
    NuFParGetLine(fp);
  }
  NuFParDestroy(fp);
  if (f47c != f47b)
    f47b = f47c;
  if (p404 != 0 && f47e != 0) {
    NuStrCpy(buf, "SOFTWARE\\");
    NuStrCat(buf, p404);
    if (RegOpenKeyExA((void *)0x80000001, buf, 0, 1, &key) == 0) {
      size = 4;
      if (RegQueryValueExA(key, "Hires", 0, 0, (unsigned char *)&value,
                           &size) == 0) {
        f47b = value == 1;
        f47c = value == 1;
      }
      RegCloseKey(key);
    }
  }
  FUN_00524b70();
}

struct CD3DCore {
  i32 DetermineNominalAspectRatio(unsigned int width,
                                  unsigned int height) const;
};
// GLOBAL: LEGOBATMAN 0x009d08d0
extern CD3DCore g_d3dCoreGrab;

struct PcCfgDefaultsView {
  char pad0[0x404];
  const char *p404;
  char pad408[0x40c - 0x408];
  i32 f40c;
  i32 f410;
  i32 f414;
  i32 f418;
  i32 f41c;
  i32 f420;
  i32 f424;
  u8 f428;
  char pad429[3];
  i32 f42c;
  i32 f430;
  i32 f434;
  u8 f438;
  u8 f439;
  char pad43a[2];
  i32 f43c;
  i32 f440;
  i32 f444;
  i32 f448;
  u8 f44c;
  char pad44d[3];
  i32 f450;
  u8 f454;
  u8 f455;
  char pad456;
  u8 f457;
  char pad458[2];
  u8 f45a;
  char pad45b;
  i32 f45c;
  i32 f460;
  u8 f464;
  char pad465[3];
  i32 f468;
  i32 f46c;
  char pad470[2];
  u8 f472;
  char pad473;
  u8 f474;
  char pad475;
  u8 f476;
  char pad477;
  u8 f478;
  char pad479;
  u8 f47a;
  u8 f47b;
  u8 f47c;
  char pad47d;
  u8 f47e;
  char pad47f;
  i32 f480;
  void FUN_00524140();
};

// FUNCTION: LEGOBATMAN 0x00524140
void PcCfgDefaultsView::FUN_00524140() {
  char buf[0x100];
  void *key;
  unsigned long size;
  i32 value;
  struct Res {
    i32 w, h;
  };
  f40c = g_unk009d0ed8;
  f410 = g_unk009d0edc;
  *(Res *)&f414 = *(Res *)&f40c;
  f41c = 0;
  f420 = 0;
  f424 = g_unk009d0ee0;
  f428 = 0;
  f42c = 0;
  f430 =
      g_d3dCoreGrab.DetermineNominalAspectRatio(g_unk009d0ed8, g_unk009d0edc);
  f440 = 10;
  f448 = 10;
  f450 = 10;
  f434 = 1;
  f438 = 0;
  f439 = 0;
  f43c = 1;
  f444 = 8;
  f44c = 1;
  f454 = 0;
  f455 = 0;
  f457 = 1;
  f45a = 1;
  f45c = 2;
  f460 = 2;
  f464 = 1;
  f468 = 2;
  f46c = 2;
  f472 = 1;
  f474 = 1;
  f476 = 0;
  f478 = 0;
  f47a = 1;
  f47b = 1;
  f47c = 1;
  if (p404 != 0 && f47e != 0) {
    NuStrCpy(buf, "SOFTWARE\\");
    NuStrCat(buf, p404);
    if (RegOpenKeyExA((void *)0x80000001, buf, 0, 1, &key) == 0) {
      size = 4;
      if (RegQueryValueExA(key, "Hires", 0, 0, (unsigned char *)&value,
                           &size) == 0) {
        f47b = value == 1;
        f47c = value == 1;
      }
      RegCloseKey(key);
    }
  }
  f480 = 0;
}

// FUNCTION: LEGOBATMAN 0x00524fe0
void Unk_00524fe0(void) {}
