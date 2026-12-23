// batman/pc/unk_00532960.cpp: TU of unknown name, the game-side OpenAutomate
// glue (OpenAutomate::SetOptions 0x532ee0 is in it), found by its
// header-static copy. The oa* SDK client after it (openautomate_unk.cpp) is a
// separate TU: it passes an argument in ebx, impossible with common.h.

#include "../../nu2api/nucore/numem.h"
#include "../../nu2api/nucore/nustring.h"
#include "../../nu2api/numath/nuinline_unk.h"

extern i32 g_unk0094e494;

// FUNCTION: LEGOBATMAN 0x00532494
i32 GetUnk0094e494() { return g_unk0094e494; }

typedef void *(__stdcall *Unk0053249aLoadLibraryFn)(const char *);
typedef void *(__stdcall *Unk0053249aGetProcFn)(void *, const char *);
typedef i32 (*Unk0053249aInitFn)(void);
typedef void *(*Unk0053249aLookupFn)(const char *);
struct Unk0053249aImport {
  void *fn;
  const char *name;
};
extern Unk0053249aLoadLibraryFn g_unk_02a17928;
extern Unk0053249aGetProcFn g_unk_02a17924;
// GLOBAL: LEGOBATMAN 0x02a1b000
extern char g_unk02a1b000[];
// GLOBAL: LEGOBATMAN 0x02a1b00a
extern char g_unk02a1b00a[];
// GLOBAL: LEGOBATMAN 0x0150e828
extern char g_unk0150e828[];
// GLOBAL: LEGOBATMAN 0x0094e490
extern i32 g_unk0094e490;
// GLOBAL: LEGOBATMAN 0x0094e498
extern Unk0053249aImport g_unk0094e498[];

// STUB: LEGOBATMAN 0x0053249a
i32 FUN_0053249a(void) {
  g_unk0094e490 = -2;
  void *library = g_unk_02a17928(g_unk02a1b000);
  if (library != 0) {
    Unk0053249aLookupFn lookup =
        (Unk0053249aLookupFn)g_unk_02a17924(library, g_unk02a1b00a);
    if (lookup != 0) {
      Unk0053249aInitFn init = (Unk0053249aInitFn)lookup(g_unk0150e828);
      if (init != 0 && init() >= 0) {
        g_unk0094e490 = 0;
        g_unk0094e494 = -3;
        for (Unk0053249aImport *entry = g_unk0094e498; entry->name != 0;
             entry++) {
          void *fn = lookup(entry->name);
          if (fn != 0) {
            entry->fn = fn;
          }
        }
      } else {
        g_unk0094e490 = -1;
      }
    }
  }
  return g_unk0094e490;
}

// FUNCTION: LEGOBATMAN 0x00532840
int Unk00532840(void) { return -3; }

// FUNCTION: LEGOBATMAN 0x00532960
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copy above alive until its real callers are
// matched.
void Unk_InlineUser_00532960(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct Unk_005329c0 {
  i32 FUN_005329c0();
  char pad[0x475];
  u8 a;
  u8 b;
};

struct Unk_00532980_s {
  u8 unk_00[0x434];
  i32 value; // 0x434
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00532980
i32 Unk_00532980_s::Get() { return value; }

struct Unk_005329b0_s {
  u8 unk_00[0x464];
  u8 value; // 0x464
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x005329b0
u8 Unk_005329b0_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x005329c0
i32 Unk_005329c0::FUN_005329c0() {
  if (b && a)
    return 1;
  return 0;
}

struct Unk532a90Option {
  u32 type;
  const char *name;
  const char *value;
  u32 pad0c[7];
  const char *dep_name;
  u32 dep_a;
  u32 dep_b;
  u32 tail;
};
extern "C" void oaInitOption(Unk532a90Option *option);
extern "C" void oaAddOption(const Unk532a90Option *option);

struct Unk_005329e0_s {
  u8 unk_00[0x47c];
  u8 value; // 0x47c
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x005329e0
u8 Unk_005329e0_s::Get() { return value; }

struct Unk_005329f0_s {
  u8 unk_00[0x434];
  i32 value; // 0x434
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x005329f0
void Unk_005329f0_s::Set(i32 v) { value = v; }

struct Unk_00532a00_s {
  u8 unk_00[0x476];
  u8 value; // 0x476
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x00532a00
void Unk_00532a00_s::Set(u8 v) { value = v; }

struct Unk_00532a10_s {
  u8 unk_00[0x47c];
  u8 value; // 0x47c
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x00532a10
void Unk_00532a10_s::Set(u8 v) { value = v; }

struct Unk_00532a20_s {
  u8 unk_00[0x48c];
  i32 value; // 0x48c
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x00532a20
void Unk_00532a20_s::Set(i32 v) { value = v; }

// FUNCTION: LEGOBATMAN 0x00532a90
void FUN_00532a90(void) {
  Unk532a90Option opt;
  oaInitOption(&opt);
  opt.name = "Resolution";
  opt.type = 4;
  opt.value = "800x600";
  oaAddOption(&opt);
  opt.value = "1024x768";
  oaAddOption(&opt);
  opt.value = "1280x1024";
  oaAddOption(&opt);
  opt.value = "1600x1200";
  oaAddOption(&opt);
  oaInitOption(&opt);
  opt.name = "VSync";
  opt.type = 5;
  oaAddOption(&opt);
  oaInitOption(&opt);
  opt.name = "Widescreen";
  opt.type = 5;
  oaAddOption(&opt);
  oaInitOption(&opt);
  opt.name = "HiresTextures";
  opt.type = 5;
  oaAddOption(&opt);
  oaInitOption(&opt);
  opt.name = "EnhancedGraphics";
  opt.type = 5;
  oaAddOption(&opt);
  oaInitOption(&opt);
  opt.name = "FSAA";
  opt.type = 4;
  opt.dep_name = "EnhancedGraphics";
  opt.dep_a = 1;
  opt.dep_b = 0;
  opt.value = "OFF";
  oaAddOption(&opt);
  opt.value = "2x";
  oaAddOption(&opt);
  opt.value = "4x";
  oaAddOption(&opt);
  opt.value = "8x";
  oaAddOption(&opt);
  opt.value = "16x";
  oaAddOption(&opt);
  oaInitOption(&opt);
  opt.name = "EdgeAA";
  opt.type = 5;
  opt.dep_name = "EnhancedGraphics";
  opt.dep_a = 1;
  opt.dep_b = 0;
  oaAddOption(&opt);
  oaInitOption(&opt);
  opt.name = "Shadows";
  opt.type = 5;
  oaAddOption(&opt);
  oaInitOption(&opt);
  opt.name = "Bloom";
  opt.type = 5;
  oaAddOption(&opt);
  oaInitOption(&opt);
  opt.name = "DoF";
  opt.type = 5;
  oaAddOption(&opt);
}

static i32 Unk532cb0Both(u8 x, u8 y) {
  if (x == 0 || y == 0) {
    return 0;
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x0094c04c
extern i32 g_unk0094c04c;
// GLOBAL: LEGOBATMAN 0x0094c050
extern i32 g_unk0094c050;
// GLOBAL: LEGOBATMAN 0x0094c068
extern u8 g_unk0094c068;
// GLOBAL: LEGOBATMAN 0x0094c06c
extern i32 g_unk0094c06c;
// GLOBAL: LEGOBATMAN 0x0094c070
extern i32 g_unk0094c070;
// GLOBAL: LEGOBATMAN 0x0094c074
extern i32 g_unk0094c074;
// GLOBAL: LEGOBATMAN 0x0094c0bb
extern u8 g_unk0094c0bb;
// GLOBAL: LEGOBATMAN 0x0094c0b6
extern u8 g_unk0094c0b6;
// GLOBAL: LEGOBATMAN 0x0094c0b5
extern u8 g_unk0094c0b5;
// GLOBAL: LEGOBATMAN 0x0094c0a4
extern u8 g_unk0094c0a4;
// GLOBAL: LEGOBATMAN 0x0094c097
extern u8 g_unk0094c097;
// GLOBAL: LEGOBATMAN 0x0094c096
extern u8 g_unk0094c096;
// GLOBAL: LEGOBATMAN 0x0094c09a
extern u8 g_unk0094c09a;
// GLOBAL: LEGOBATMAN 0x0094c099
extern u8 g_unk0094c099;
extern "C" void oaAddOptionValue(const char *name, i32 type, const void *value);

// FUNCTION: LEGOBATMAN 0x00532cb0
void FUN_00532cb0(void) {
  union {
    const char *s;
    u32 v;
    u32 pad[2];
  } val;
  if (g_unk0094c04c == 800) {
    if (g_unk0094c050 == 600) {
      val.s = "800x600";
      goto add_resolution;
    }
  } else if (g_unk0094c04c != 0x400) {
    if (g_unk0094c04c == 0x500) {
      if (g_unk0094c050 == 0x400) {
        val.s = "1280x1024";
        goto add_resolution;
      }
    } else if (g_unk0094c04c == 0x640) {
      val.s = "1600x1200";
      if (g_unk0094c050 == 0x4b0) {
        goto add_resolution;
      }
    }
  }
  val.s = "1024x768";
add_resolution:
  oaAddOptionValue("Resolution", 4, &val);
  val.v = g_unk0094c068 != 0;
  oaAddOptionValue("VSync", 5, &val);
  val.v = g_unk0094c070 != 0;
  oaAddOptionValue("Widescreen", 5, &val);
  val.v = g_unk0094c074 == 1;
  oaAddOptionValue("HiresTextures", 5, &val);
  val.v = g_unk0094c0bb != 0;
  oaAddOptionValue("EnhancedGraphics", 5, &val);
  if (g_unk0094c06c == 0) {
    val.s = "OFF";
  } else if (g_unk0094c06c == 1) {
    val.s = "2x";
  } else if (g_unk0094c06c == 2) {
    val.s = "4x";
  } else if (g_unk0094c06c == 3) {
    val.s = "8x";
  } else if (g_unk0094c06c == 4) {
    val.s = "16x";
  }
  oaAddOptionValue("FSAA", 4, &val);
  val.v = (u8)Unk532cb0Both(g_unk0094c0b6, g_unk0094c0b5) != 0;
  oaAddOptionValue("EdgeAA", 5, &val);
  val.v = g_unk0094c0a4 != 0;
  oaAddOptionValue("Shadows", 5, &val);
  val.v = (u8)Unk532cb0Both(g_unk0094c097, g_unk0094c096) != 0;
  oaAddOptionValue("Bloom", 5, &val);
  val.v = (u8)Unk532cb0Both(g_unk0094c09a, g_unk0094c099) != 0;
  oaAddOptionValue("DoF", 5, &val);
}

struct Unk532ee0Option {
  u32 type;
  const char *name;
  union {
    const char *s;
    i32 i;
  } value;
};
struct Unk532ee0Message {
  i32 type;
  const char *text;
};
struct Unk532ee0Core {
  void SetNextDisplayMode(u32 width, u32 height, u32 depth);
  char HaveVideoChangesPending();
  void BuildDeviceFromResolution(i32 flag);
};
struct Unk532ee0Settings {
  void SetV(i32 v);
  void FUN_00524330();
};
extern "C" const Unk532ee0Option *oaGetNextOption();
extern "C" void oaInitMessage(Unk532ee0Message *message);
extern "C" i32 oaSendSignal(i32 signal, Unk532ee0Message *message);
extern "C" void PcQuitToWindows(void);
// GLOBAL: LEGOBATMAN 0x009d08d0
extern Unk532ee0Core g_unk009d08d0;
// GLOBAL: LEGOBATMAN 0x0094bc40
extern Unk532ee0Settings g_unk0094bc40;
// GLOBAL: LEGOBATMAN 0x0094c064
extern u32 g_unk0094c064;
// GLOBAL: LEGOBATMAN 0x009d0f3c
extern u8 g_unk009d0f3c;
// GLOBAL: LEGOBATMAN 0x009d0efc
extern i32 g_unk009d0efc;
// GLOBAL: LEGOBATMAN 0x00adf658
extern i32 g_unk00adf658;
// GLOBAL: LEGOBATMAN 0x0094c0bc
extern u8 g_unk0094c0bc;
// GLOBAL: LEGOBATMAN 0x009d0f40
extern i32 g_unk009d0f40;

// FUNCTION: LEGOBATMAN 0x00532ee0
namespace OpenAutomate {
void SetOptions() {
  const Unk532ee0Option *opt;
  while ((opt = oaGetNextOption()) != 0) {
    if (NuStrICmp(opt->name, "Resolution") == 0) {
      if (NuStrICmp(opt->value.s, "800x600") == 0) {
        g_unk009d08d0.SetNextDisplayMode(800, 600, g_unk0094c064);
      } else if (NuStrICmp(opt->value.s, "1024x768") == 0) {
        g_unk009d08d0.SetNextDisplayMode(1024, 768, g_unk0094c064);
      } else if (NuStrICmp(opt->value.s, "1280x1024") == 0) {
        g_unk009d08d0.SetNextDisplayMode(1280, 1024, g_unk0094c064);
      } else if (NuStrICmp(opt->value.s, "1600x1200") == 0) {
        g_unk009d08d0.SetNextDisplayMode(1600, 1200, g_unk0094c064);
      } else {
        g_unk009d08d0.SetNextDisplayMode(1024, 768, g_unk0094c064);
      }
    } else if (NuStrICmp(opt->name, "VSync") == 0) {
      g_unk009d0f3c = opt->value.i == 1;
    } else if (NuStrICmp(opt->name, "Widescreen") == 0) {
      g_unk0094bc40.SetV(opt->value.i == 1);
      g_unk0094bc40.FUN_00524330();
      i32 t = g_unk0094c070;
      if (t == 3) {
        t = g_unk009d0efc;
      }
      g_unk00adf658 = t;
    } else if (NuStrICmp(opt->name, "HiresTextures") == 0) {
      g_unk0094c074 = opt->value.i == 1;
    } else if (NuStrICmp(opt->name, "EnhancedGraphics") == 0) {
      g_unk0094c0bc = opt->value.i == 1;
    } else if (NuStrICmp(opt->name, "FSAA") == 0) {
      if (NuStrICmp(opt->value.s, "OFF") == 0) {
        g_unk009d0f40 = 0;
      } else if (NuStrICmp(opt->value.s, "2x") == 0) {
        g_unk009d0f40 = 1;
      } else if (NuStrICmp(opt->value.s, "4x") == 0) {
        g_unk009d0f40 = 2;
      } else if (NuStrICmp(opt->value.s, "8x") == 0) {
        g_unk009d0f40 = 3;
      } else {
        g_unk009d0f40 = NuStrICmp(opt->value.s, "16x") == 0 ? 4 : 0;
      }
    } else if (NuStrICmp(opt->name, "EdgeAA") == 0) {
      g_unk0094c0b6 = opt->value.i == 1;
    } else if (NuStrICmp(opt->name, "Shadows") == 0) {
      g_unk0094c0a4 = opt->value.i == 1;
    } else if (NuStrICmp(opt->name, "Bloom") == 0) {
      g_unk0094c097 = opt->value.i == 1;
    } else if (NuStrICmp(opt->name, "DoF") == 0) {
      g_unk0094c09a = opt->value.i == 1;
    }
  }
  if (g_unk009d08d0.HaveVideoChangesPending()) {
    Unk532ee0Message msg;
    oaInitMessage(&msg);
    msg.type = 2;
    msg.text = "Rebuilding D3D device due to options changes!";
    oaSendSignal(1, &msg);
    g_unk009d08d0.BuildDeviceFromResolution(0);
  }
  if (g_unk0094c0bc == g_unk0094c0bb) {
    return;
  }
  {
    Unk532ee0Message msg;
    oaInitMessage(&msg);
    msg.type = 2;
    msg.text = "Need to restart the game for some of the changes (probably "
               "hires/lowres assets switch) to take effect.";
    oaSendSignal(1, &msg);
    oaSendSignal(0xf, 0);
  }
  PcQuitToWindows();
}
} // namespace OpenAutomate

struct NUTIME_ {
  u32 low;
  i32 high;
};
extern NUTIME_ g_unk009d6d0c;
void NuTimeGet(NUTIME_ *t);
void NuTimeSub(NUTIME_ *t, NUTIME_ *a, NUTIME_ *b);
f32 NuTimeSeconds(NUTIME_ *t);
extern "C" void oaDisplayFrame(double t);
extern "C" void oaAddBenchmark(const char *name);

// FUNCTION: LEGOBATMAN 0x005332b0
void FUN_005332b0() { oaAddBenchmark("Test1"); }

// FUNCTION: LEGOBATMAN 0x00533400
void FUN_00533400() {
  NUTIME_ now;
  NUTIME_ diff;
  NuTimeGet(&now);
  NuTimeSub(&diff, &now, &g_unk009d6d0c);
  oaDisplayFrame(NuTimeSeconds(&diff));
}
