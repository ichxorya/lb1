// gameapi/, file unknown: BaseThing (RTTI .?AVBaseThing@@, vtable 0x86855c)
// and ThingManager (vtable 0x868590), 0x5912b0..0x591990. BaseThing slot
// names follow the Mac emission order (RemoveDependancies .. Effects), which
// the ThingManager loops confirm (ResetThings calls slot 5, ProcessThings
// slots 6..8, RenderThings 9, DisplayThings 10, EffectsThings 11).

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nucore/nuthread.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "gameapi_types.h"
#include <new>

#pragma optimize("", off)
#pragma optimize("", on)
extern char *g_unk00a37420;
void FUN_0058b970(char *light);

extern ChainOwnerB *g_unk02a125cc;
extern char g_unk02a125bf;
extern i32 nuvec_zero[3];

struct RtlFog0058f540 {
  f32 start;
  f32 end;
  u32 colour;
  i32 low_quality_density;
  i32 low_quality_colour;
  i32 type;
  u8 depth_of_field_fstop;
  char pad19[0x1c - 0x19];
  f32 radius;
  i32 position[3];
  f32 density;
  f32 start_psp;
  f32 end_psp;
  u8 led_file;
  char pad39[0x3c - 0x39];
  f32 density_wii;
  f32 f40;
  f32 f44;
  char pad48[0x4c - 0x48];
};

struct RtlSet0058f540 {
  char pad0[0x4604];
  RtlFog0058f540 fog[32];
};

static __forceinline RtlFog0058f540 *fogAlloc0058f540() {
  i32 slot = g_unk02a125bf;
  if (g_unk0095e39c[slot] == 0) {
    g_unk0095e39c[slot] =
        g_unk02a125cc->Alloc(0x6fac, 1,
                             (i32) "c:\\tt\\legobatman1_clean\\batman_"
                                   "resub2\\gameapi\\rtl\\rtleditor.cpp",
                             0x16d);
    *(i32 *)(g_unk0095e39c[slot] + 0x4f84) = 0;
  }
  g_unk00a37420 = g_unk0095e39c[slot];
  if (g_unk00a37420 != 0) {
    for (i32 i = 0; i < 32; ++i) {
      if (((RtlSet0058f540 *)g_unk00a37420)->fog[i].type == 0) {
        return &((RtlSet0058f540 *)g_unk00a37420)->fog[i];
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0058f540
char *__stdcall RtlLightCreate(i32 a, i32 b, i32 c) {
  RtlFog0058f540 *fog = fogAlloc0058f540();
  if (fog != 0) {
    fog->type = 1;
    fog->position[0] = nuvec_zero[0];
    fog->position[1] = nuvec_zero[1];
    fog->position[2] = nuvec_zero[2];
    fog->radius = g_unk0095e22c;
    fog->start = 10.0f;
    fog->end = 100.0f;
    fog->start_psp = 10.0f;
    fog->end_psp = 100.0f;
    fog->colour = 0x80808080;
    fog->low_quality_density = 0;
    fog->low_quality_colour = 0;
    fog->density = 0.0f;
    fog->density_wii = 0.0f;
    fog->f40 = 0.0f;
    fog->f44 = 1.0f;
    fog->depth_of_field_fstop = 1;
    fog->led_file = g_unk02a125bf;
  }
  return (char *)fog;
}

// FUNCTION: LEGOBATMAN 0x0058f640
void __stdcall FUN_0058f640(char *light, int unused) {
  char *p = g_unk0095e39c[light[0x38]];
  g_unk00a37420 = p;
  if (p) {
    FUN_0058b970(light);
  }
}
#pragma optimize("", off)

// FUNCTION: LEGOBATMAN 0x0058f670
u32 HashStringFNV(const char *s) {
  u32 h = 0x811c9dc5;
  const u32 prime = 0x199933;
  while (*s) {
    h ^= *s;
    h *= prime;
    s++;
  }
  return h;
}
#pragma optimize("", on)

struct Unk0058f760Entry {
  i32 a;
  i32 b;
};
extern Unk0058f760Entry g_unk00a37550[];

#pragma optimize("", off)

i32 Unk_0058ff60(void);

i32 NuStreamProcessManager_Initialize(u32 a);

// FUNCTION: LEGOBATMAN 0x0058f6c0
void StreamProcessInit(u32 a) { NuStreamProcessManager_Initialize(a); }

// FUNCTION: LEGOBATMAN 0x0058f6e0
i32 CallUnk_0058ff60(void) { return Unk_0058ff60(); }

extern u32 g_unk00a374a0;

extern u32 g_unk00a375d4;

// FUNCTION: LEGOBATMAN 0x0058f6f0
Unk0058f760Entry *Unk_0058f6f0(i32 key) {
  for (u32 i = 0; i < g_unk00a375d4; i++) {
    u32 idx = (g_unk00a374a0 + i) % g_unk00a375d4;
    if (key == g_unk00a37550[idx].a) {
      g_unk00a374a0 = idx;
      return &g_unk00a37550[idx];
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0058f760
Unk0058f760Entry *Unk_0058f760(i32 index) {
  do {
  } while (0);
  return &g_unk00a37550[index];
}
#pragma optimize("", on)

struct Unk0058f800Obj {
  char pad[0xb4];
  char fb4;
  char *GetB4Addr();
  i32 DerefB4();
  i32 IsB4NotThree();
  void SetB4(i32 v);
};

#pragma optimize("", off)

struct Unk0058f780Obj {
  char pad[0x5b4];
  Unk0058f780Obj *next;
};
struct Unk00590650Obj;
// GLOBAL: LEGOBATMAN 0x00a93de8
extern Unk00590650Obj *g_unk00a93de8;
// GLOBAL: LEGOBATMAN 0x00a93dec
extern Unk0058f780Obj *g_unk00a93dec;

// FUNCTION: LEGOBATMAN 0x0058f780
void Unk_0058f780(Unk0058f780Obj *obj) {
  if (g_unk00a93de8 == 0) {
    g_unk00a93dec = obj;
    g_unk00a93de8 = (Unk00590650Obj *)g_unk00a93dec;
  } else {
    g_unk00a93dec->next = obj;
    g_unk00a93dec = obj;
  }
  ((Unk0058f800Obj *)obj)->SetB4(4);
  obj->next = 0;
}

// FUNCTION: LEGOBATMAN 0x0058f7e0
void Unk0058f800Obj::SetB4(i32 v) { *(i32 *)GetB4Addr() = v; }

// FUNCTION: LEGOBATMAN 0x0058f800
char *Unk0058f800Obj::GetB4Addr() { return &fb4; }
#pragma optimize("", on)

extern i32 g_unk00a93de0;

#pragma optimize("", off)

struct Unk0058fab0Obj {
  i32 f0;
  Unk0058f800Obj *obj;
  i32 Compare(i32 value, u8 invert);
};
i32 Unk_0058f9a0(void);
i32 *Unk_0058f9b0(void);
extern unsigned __int64 g_unk00a93df0;
extern "C" int printf(const char *fmt, ...);

// FUNCTION: LEGOBATMAN 0x0058f8a0
void DebugPrintJobStatuses(void) {
  // /Od assigns stack slots by name: keep these names.
  i32 a, n, active, b, idle;
  a = 0;
  b = 0;
  active = 0;
  idle = 0;
  n = 0;
  for (u32 index = 0; index < 0x100; index++) {
    a += ((Unk0058fab0Obj *)(Unk_0058f9b0() + 1))[index].Compare(0, 0);
    b += ((Unk0058fab0Obj *)(Unk_0058f9b0() + 1))[index].Compare(1, 0);
    active += ((Unk0058fab0Obj *)(Unk_0058f9b0() + 1))[index].Compare(2, 0);
    idle += ((Unk0058fab0Obj *)(Unk_0058f9b0() + 1))[index].Compare(3, 0);
  }
  n = a + b + active + idle + n;
  Unk_0058f9b0();
  printf("[%u] Jobs: not submitted [%u] waiting [%u] running [%u] finished "
         "[%u] total [%u] (%u wait-cycles)\n",
         Unk_0058f9a0(), a, b, active, idle, n, (i32)g_unk00a93df0);
}

// FUNCTION: LEGOBATMAN 0x0058f9a0
i32 Unk_0058f9a0(void) { return g_unk00a93de0; }
#pragma optimize("", on)

extern i32 g_unk00a375d8;

#pragma optimize("", off)
// FUNCTION: LEGOBATMAN 0x0058f9b0
i32 *Unk_0058f9b0(void) { return &g_unk00a375d8; }
#pragma optimize("", on)

struct Unk0058fba0Obj {
  i32 f0;
  i32 f4;
  i32 GetF4();
};

#pragma optimize("", off)

struct Unk00590990Obj {
  void Call();
};

struct Unk0058fa70Obj {
  i32 f0;
  Unk00590990Obj *p;
  void Set(i32 a, Unk00590990Obj *b);
};

// FUNCTION: LEGOBATMAN 0x0058f9c0
i32 Unk_0058f9c0(i32 value, u8 invert) {
  i32 sum = 0;
  for (u32 i = 0; i < 0x100; i++) {
    sum += ((Unk0058fab0Obj *)(Unk_0058f9b0() + 1))[i].Compare(value, invert);
  }
  return sum;
}

struct Unk005906b0Obj;
Unk00590650Obj *Unk0058fa10(void);
struct Unk005906b0Obj {
  char pad0[0x9c];
  u8 f9c;
  char pad9d[7];
  i32 fa4;
  i32 fa8;
  char pad_ac[4];
  i32 fb0;
  char pad_b4[0x5b8 - 0xb4];
  Unk0058f760Entry *f5b8;
  u8 f5bc;
  void Select(i32 key);
  void SelectFirst();
};

// FUNCTION: LEGOBATMAN 0x0058fa50
Unk00590650Obj *Unk0058fa50(i32 key) {
  Unk00590650Obj *o = Unk0058fa10();
  ((Unk005906b0Obj *)o)->Select(key);
  return o;
}

// FUNCTION: LEGOBATMAN 0x0058fa70
void Unk0058fa70Obj::Set(i32 a, Unk00590990Obj *b) {
  if (p) {
    p->Call();
  }
  f0 = a;
  p = b;
}

// FUNCTION: LEGOBATMAN 0x0058fab0
i32 Unk0058fab0Obj::Compare(i32 value, u8 invert) {
  i32 result = 0;
  if (obj == 0) {
    return 0;
  }
  bool equal = obj->DerefB4() == value;
  if (invert) {
    equal = !equal;
  }
  result = equal;
  return result;
}

// FUNCTION: LEGOBATMAN 0x0058fb10
i32 Unk0058f800Obj::DerefB4() { return *(i32 *)GetB4Addr(); }

void Unk0058fbc0(Unk0058f800Obj *obj);

// FUNCTION: LEGOBATMAN 0x0058fb30
void Unk_0058fb30(i32 id) {
  Unk0058f800Obj *obj = 0;
  for (u32 i = 0; i < 0x100; i++) {
    Unk0058fba0Obj *entry =
        (Unk0058fba0Obj *)&((Unk0058f760Entry *)Unk_0058f9b0())[i].b;
    obj = (Unk0058f800Obj *)entry->GetF4();
    if (obj && *(i32 *)obj == id) {
      break;
    }
    obj = 0;
  }
  Unk0058fbc0(obj);
}

// FUNCTION: LEGOBATMAN 0x0058fba0
i32 Unk0058fba0Obj::GetF4() { return f4; }
#pragma optimize("", on)

struct Unk0058fce0Obj {
  char pad[0x5b8];
  i32 f5b8;
  i32 GetF5b8();
};

#pragma optimize("", off)

void Unk_00590300(i32 a);
extern unsigned __int64 g_unk00a93df0;

// FUNCTION: LEGOBATMAN 0x0058fbc0
void Unk0058fbc0(Unk0058f800Obj *obj) {
  while (obj && obj->IsB4NotThree()) {
    Unk_00590300(1);
    g_unk00a93df0++;
  }
}

// FUNCTION: LEGOBATMAN 0x0058fc00
i32 Unk0058f800Obj::IsB4NotThree() { return DerefB4() != 3; }

// FUNCTION: LEGOBATMAN 0x0058fc20
void Unk_0058fc20(void) {
  Unk0058f800Obj *obj;
  Unk0058fba0Obj *entry;
  u32 i;
  for (i = 0; i < 0x100; i++) {
    entry = (Unk0058fba0Obj *)&((Unk0058f760Entry *)Unk_0058f9b0())[i].b;
    obj = (Unk0058f800Obj *)entry->GetF4();
    Unk0058fbc0(obj);
  }
}

// FUNCTION: LEGOBATMAN 0x0058fc70
void Unk_0058fc70(i32 id) {
  Unk0058f800Obj *obj;
  Unk0058fba0Obj *entry;
  u32 i;
  for (i = 0; i < 0x100; i++) {
    entry = (Unk0058fba0Obj *)&((Unk0058f760Entry *)Unk_0058f9b0())[i].b;
    obj = (Unk0058f800Obj *)entry->GetF4();
    if (obj && *(i32 *)((Unk0058fce0Obj *)obj)->GetF5b8() == id &&
        obj->IsB4NotThree()) {
      Unk0058fbc0(obj);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0058fce0
i32 Unk0058fce0Obj::GetF5b8() { return f5b8; }
#pragma optimize("", on)

extern u8 g_unk00a375d0;

#pragma optimize("", off)

// FUNCTION: LEGOBATMAN 0x0058fd00
void Unk_0058fd00(f32 *v, f32 x, f32 y, f32 z, f32 w) {
  v[0] = x;
  v[1] = y;
  v[2] = z;
  v[3] = w;
}

// FUNCTION: LEGOBATMAN 0x0058fda0
u32 Unk_0058fda0(void) { return g_unk00a375d0; }
#pragma optimize("", on)

#pragma optimize("", off)

// FUNCTION: LEGOBATMAN 0x0058fdb0
i32 Unk_0058fdb0(const char *name, i32 value) {
  do {
  } while (0);
  g_unk00a37550[g_unk00a375d4].a = HashStringFNV(name);
  g_unk00a37550[g_unk00a375d4].b = value;
  g_unk00a375d4++;
  return 0;
}

struct Unk0058feb0Obj {
  i32 cs;
  char pad0[0x804 - 4];
  u32 f804;
  char pad1[0x5c808 - 0x808];
  u32 f5c808;
  u32 f5c80c;
  char pad2[8];
  u32 f5c818;
  u32 f5c81c;
  u32 f5c820;
  i32 Init();
};

struct Unk00590650Obj {
  char pad0[4];
  u8 f4;
  u8 f5;
  char pad6[2];
  void *f8;
  char padc[0x9c - 0xc];
  u8 f9c;
  char pad9d[0xac - 0x9d];
  i32 fac;
  char padb0[0x5b4 - 0xb0];
  i32 f5b4;
  i32 f5b8;
  u8 f5bc;
  void Init();
  void Reset();
  Unk00590650Obj *Reset2();
};

struct Unk0058f820Obj {
  char pad0[0x808];
  Unk00590650Obj entries[1];
  char pad_[0x5c810 - 0x808 - 0x5c0];
  i32 f5c810;
  i32 f5c814;
  void Init();
};

extern i32 g_unk00a375d8;
extern u32 g_unk00a93e08;
extern u32 g_unk00a93dfc[];
extern u32 g_unk00a93e0c;
// GLOBAL: LEGOBATMAN 0x02a17974
extern u32(__stdcall *g_unk02a17974)(void *, i32, i32, void *);
void Unk_0058fd30(i32 *arg);
i32 NuThreadCreate(void *func, void *param, i32 priority);

// FUNCTION: LEGOBATMAN 0x0058fe00
i32 NuStreamProcessManager_Initialize(u32 count) {
  do {
  } while (0);
  do {
  } while (0);
  if (g_unk00a375d0) {
    return 0;
  }
  ((Unk0058feb0Obj *)&g_unk00a375d8)->Init();
  ((Unk0058f820Obj *)&g_unk00a375d8)->Init();
  g_unk00a375d0 = 1;
  g_unk00a93e08 = count;
  for (u32 i = 0; i < count; i++) {
    g_unk00a93dfc[i] =
        NuThreadCreate((void *)Unk_0058fd30, &g_unk00a93dfc[i], 1);
  }
  g_unk00a93e0c = g_unk02a17974(0, 0, 8, 0);
  printf("Initialized NuStreamProcessManager [%ukB]", 0x172);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0058feb0
i32 Unk0058feb0Obj::Init() {
  cs = NuThreadCreateCriticalSection();
  f804 = 0;
  f5c820 = 0;
  for (u32 i = 0; i < 0xff; i++) {
    ((Unk0058fa70Obj *)((char *)this + i * 8 + 4))->Set(1, 0);
  }
  ((Unk0058fa70Obj *)((char *)this + 0x7fc))->Set(2, 0);
  f5c808 = 0;
  f5c80c = 0;
  *(u64 *)&f5c818 = 0;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0058ff60
i32 Unk_0058ff60(void) {
  g_unk00a375d0 = 0;
  return 0;
}
#pragma optimize("", on)

struct Unk00590090Obj {
  i32 first;
  i32 GetFirst();
};

#pragma optimize("", off)

struct Unk0058ff70Obj {
  char pad0[0x804];
  u32 f804;
  char pad1[0x5c820 - 0x808];
  u32 f5c820;
  void Drain();
  i32 Step();
};

// FUNCTION: LEGOBATMAN 0x0058ff70
void Unk0058ff70Obj::Drain() {
  for (u32 i = f804; i != f5c820; i = (i + 1) % 0x100) {
    Unk0058fba0Obj *e = &((Unk0058fba0Obj *)((char *)Unk_0058f9b0() + 4))[i];
    Unk0058f800Obj *o = (Unk0058f800Obj *)e->GetF4();
    Unk0058fbc0(o);
  }
}

// FUNCTION: LEGOBATMAN 0x0058ffe0
i32 Unk0058ff70Obj::Step() {
  Unk00590090Obj *e = (Unk00590090Obj *)((char *)this + f5c820 * 8 + 4);
  switch (e->GetFirst()) {
  case 1:
    return 0;
  case 2:
    f5c820 = 0;
    return 1;
  case 3:
    Drain();
    f5c820 = f5c820 + 1;
    return 1;
  case 4:
    f5c820 = f5c820 + 1;
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00590090
i32 Unk00590090Obj::GetFirst() { return first; }
#pragma optimize("", on)

extern u32 g_unk00a93e0c;
extern void(__stdcall *g_unk02a17978)(u32, i32, i32);

#pragma optimize("", off)

extern i32 g_unk00a93df8;

// FUNCTION: LEGOBATMAN 0x005900a0
i32 Unk_005900a0(i32 *out) {
  i32 claimed = 0;
  *out = 0;
  Unk00590090Obj *cur;
  NuThreadCriticalSectionBegin(*Unk_0058f9b0());
  while (((Unk0058ff70Obj *)Unk_0058f9b0())->Step()) {
  }
  cur = (Unk00590090Obj *)((char *)Unk_0058f9b0() +
                           ((Unk0058ff70Obj *)Unk_0058f9b0())->f5c820 * 8 + 4);
  if (cur->GetFirst() == 0) {
    *out = ((Unk0058fba0Obj *)cur)->GetF4();
    g_unk00a93df8 = g_unk00a93df8 + 1;
    claimed = 1;
  }
  NuThreadCriticalSectionEnd(*Unk_0058f9b0());
  return claimed;
}

struct Unk00590140Obj {
  i32 cs;
  char pad0[0x804 - 4];
  u32 f804;
  char pad1[0x5c824 - 0x808];
  i32 threads[3];
  u32 f5c830;
  i32 Fn(i32 a, Unk00590990Obj *b);
};

// FUNCTION: LEGOBATMAN 0x00590140
i32 Unk00590140Obj::Fn(i32 a, Unk00590990Obj *b) {
  u32 idx;
  idx = f804;
  f804 = f804 + 1;
  if (f804 == 0xff) {
    f804 = 0;
  }
  if (((Unk0058fab0Obj *)((char *)this + f804 * 8 + 4))->Compare(3, 1)) {
    NuThreadCriticalSectionEnd(cs);
    Unk0058fbc0(
        (Unk0058f800Obj *)((Unk0058fba0Obj *)((char *)this + f804 * 8 + 4))
            ->GetF4());
    NuThreadCriticalSectionBegin(cs);
  }
  ((Unk0058fa70Obj *)((char *)this + idx * 8 + 4))->Set(a, b);
  ((Unk0058fa70Obj *)((char *)this + f804 * 8 + 4))->Set(1, 0);
  for (u32 i = 0; i < f5c830; i++) {
    NuThreadSignalSend(threads[i]);
  }
  NuThreadCriticalSectionEnd(cs);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00590260
i32 Unk_00590260(Unk0058f800Obj *p) {
  *(i32 *)p = *(i32 *)((char *)Unk_0058f9b0() + 0x5c808);
  p->SetB4(1);
  (*(i32 *)((char *)Unk_0058f9b0() + 0x5c808))++;
  ((Unk00590140Obj *)Unk_0058f9b0())->Fn(0, (Unk00590990Obj *)p);
  return *(i32 *)p;
}

// FUNCTION: LEGOBATMAN 0x005902c0
i32 Unk_005902c0(void) { return ((Unk00590140Obj *)Unk_0058f9b0())->Fn(3, 0); }

// FUNCTION: LEGOBATMAN 0x005902e0
void Unk_005902e0(void) { g_unk02a17978(g_unk00a93e0c, 1, 0); }
#pragma optimize("", on)

extern void(__stdcall *g_unk02a1793c)(u32, i32);

#pragma optimize("", off)
// FUNCTION: LEGOBATMAN 0x00590300
void Unk_00590300(i32 a) { g_unk02a1793c(g_unk00a93e0c, a); }
#pragma optimize("", on)

extern "C" int sprintf(char *dst, const char *fmt, ...);
extern "C" u32 strlen(const char *s);
#pragma intrinsic(strlen)

void Unk_00590550(char *);

struct Unk00590320Block {
  u32 w[128];
};

#pragma optimize("", off)
// FUNCTION: LEGOBATMAN 0x00590320
void NuStreamProcessManager_DebugPrintCommandList(void) {
  // /Od assigns stack slots by name: keep these names.
  u32 headId;
  i32 sentCount;
  i32 size_;
  char page_[0x200];
  char logLen[0x2800];

  logLen[0] = 0;
  headId = ((Unk0058ff70Obj *)Unk_0058f9b0())->f5c820;
  for (u32 y = 0; y < 0x100; y++) {
    Unk0058fba0Obj *commandLen =
        (Unk0058fba0Obj *)((char *)Unk_0058f9b0() + y * 8 + 4);
    i32 refs_;
    i32 secondEnd;
    if (y == headId) {
      if (commandLen->GetF4() != 0) {
        refs_ = ((Unk0058f800Obj *)commandLen->GetF4())->DerefB4();
      } else {
        refs_ = 0;
      }
      sprintf(logLen, "%s%u*%u|", logLen,
              ((Unk00590090Obj *)commandLen)->GetFirst(), refs_);
    } else {
      if (commandLen->GetF4() != 0) {
        secondEnd = ((Unk0058f800Obj *)commandLen->GetF4())->DerefB4();
      } else {
        secondEnd = 0;
      }
      sprintf(logLen, "%s%u:%u|", logLen,
              ((Unk00590090Obj *)commandLen)->GetFirst(), secondEnd);
    }
  }
  Unk_0058f9b0();
  sprintf(logLen, "%s[%u - pc: %u na: %u]\n", logLen, Unk_0058f9c0(2, 0),
          headId, ((Unk00590140Obj *)Unk_0058f9b0())->f804);
  size_ = strlen(logLen);
  sentCount = 0;
  while (size_ > 0) {
    *(Unk00590320Block *)page_ = *(Unk00590320Block *)(logLen + sentCount);
    page_[0x1ff] = 0;
    Unk_00590550(page_);
    sentCount += 0x200;
  }
}

// FUNCTION: LEGOBATMAN 0x00590550
void Unk_00590550(char *) {}
#pragma optimize("", on)

struct Unk590590 {
  int pad0;
  char a[0x800];
  int pad804;
  char b[0x5c0 * 0x100];
  Unk590590();
};

void __stdcall vector_constructor_iterator(void *p, u32 size, i32 count,
                                           void *ctor);
void Unk590590_Elem8Ctor(void);
void Unk590590_Elem5c0Ctor(void);

#pragma optimize("", off)

// FUNCTION: LEGOBATMAN 0x00590560
void Unk_00590560(f32 *v, f32 x, f32 y, f32 z, f32 w) {
  v[0] = x;
  v[1] = y;
  v[2] = z;
  v[3] = w;
}

// FUNCTION: LEGOBATMAN 0x00590590
Unk590590::Unk590590() {
  vector_constructor_iterator(a, 8, 0x100, (void *)Unk590590_Elem8Ctor);
  vector_constructor_iterator(b - 0, 0x5c0, 0x100,
                              (void *)Unk590590_Elem5c0Ctor);
}
#pragma optimize("", on)

struct Unk005907f0Obj {
  i32 f0;
  i32 f4;
  i32 f8;
  i32 *GetF8Addr();
};

#pragma optimize("", off)

struct Unk005905e0Obj {
  i32 f0;
  i32 f4;
  Unk005905e0Obj();
};

// FUNCTION: LEGOBATMAN 0x005905e0
Unk005905e0Obj::Unk005905e0Obj() {
  f0 = 1;
  f4 = 0;
}

// FUNCTION: LEGOBATMAN 0x00590610
void Unk00590650Obj::Init() {
  Reset();
  f5b8 = 0;
  f5bc = 0;
  f8 = (char *)this + 0x134;
}

// FUNCTION: LEGOBATMAN 0x0058f820
void Unk0058f820Obj::Init() {
  f5c810 = 0;
  f5c814 = 0;
  for (u32 i = 0; i < 0x100; i++) {
    ((Unk00590650Obj *)((char *)this + 0x808 + i * 0x5c0))->Init();
    Unk_0058f780((Unk0058f780Obj *)((char *)this + 0x808 + i * 0x5c0));
  }
}

extern i32 g_unk00a375d8;
extern Unk00590650Obj *g_unk00a93de8;

// FUNCTION: LEGOBATMAN 0x0058fa10
Unk00590650Obj *Unk0058fa10(void) {
  Unk00590650Obj *o = 0;
  NuThreadCriticalSectionBegin(g_unk00a375d8);
  o = g_unk00a93de8;
  g_unk00a93de8 = (Unk00590650Obj *)o->f5b4;
  o->Reset();
  return o;
}

// FUNCTION: LEGOBATMAN 0x00590650
void Unk00590650Obj::Reset() {
  f9c = 0;
  f4 = 0;
  f5 = 0;
  fac = 0;
}

struct Unk00590810Obj {
  u8 pad[5];
  u8 f5;
  u32 GetF5();
};

struct Unk00590750W {
  i32 v;
};
struct Unk00590750Ent {
  Unk00590750W f0;
  i32 pad4;
  i32 f8;
  char padc[0xc];
  Unk00590750W f18;
};

// FUNCTION: LEGOBATMAN 0x00590680
void Unk005906b0Obj::SelectFirst() {
  f9c = 1;
  Select(*(i32 *)Unk_0058f760(0));
}

// FUNCTION: LEGOBATMAN 0x005906b0
void Unk005906b0Obj::Select(i32 key) {
  f5bc = (f5b8 && f5b8->a == key) ? 1 : 0;
  if (!f5bc) {
    f5b8 = Unk_0058f6f0(key);
    do {
    } while (0);
  }
  fa8 = 0;
  fb0 = 0;
  fa4 = 0x40000;
}

// FUNCTION: LEGOBATMAN 0x00590750
u32 Unk00590750(Unk00590750Ent ***dst, Unk00590810Obj *obj) {
  *dst = (Unk00590750Ent **)((Unk005907f0Obj *)obj)->GetF8Addr();
  u32 n = obj->GetF5();
  for (u32 i = 0; i < n; i++) {
    (*dst)[i]->f0 = (*dst)[i]->f18;
    if ((*dst)[i]->f8) {
      (*dst)[i]->f8 = (*dst)[i]->f8 + (i32)(*dst)[i];
    }
  }
  return n;
}

// FUNCTION: LEGOBATMAN 0x005907f0
i32 *Unk005907f0Obj::GetF8Addr() { return &f8; }
#pragma optimize("", on)

#pragma optimize("", off)
// FUNCTION: LEGOBATMAN 0x00590810
u32 Unk00590810Obj::GetF5() { return f5; }
#pragma optimize("", on)

#pragma optimize("", off)

struct Unk590830Item {
  char pad0[4];
  i32 f4;
  char pad8[0x20 - 8];
  i32 f20;
  i32 f24;
  char pad28[4];
  i32 f2c;
  char pad30[0x3c - 0x30];
  u32 f3c;
};

struct Unk590830Obj : Unk00590810Obj {
  char pad6[2];
  Unk590830Item *items[1];
  void InitItems();
  void RunInit(i32 flag);
};

// FUNCTION: LEGOBATMAN 0x00590830
void Unk590830Obj::InitItems() {
  i32 unused = 0;
  for (u32 i = 0; i < GetF5(); i++) {
    Unk590830Item *item = items[i];
    item->f20 = item->f4;
    item->f24 = item->f20;
    item->f2c = 1;
    item->f3c = i;
  }
}

// FUNCTION: LEGOBATMAN 0x005908a0
void Unk590830Obj::RunInit(i32 flag) {
  Unk00590750Ent **p[1];
  if (!*((u8 *)this + 0x9c)) {
    InitItems();
  }
  u32 n = Unk00590750(&p[0], this);
  ((Unk0058f800Obj *)this)->SetB4(2);
  typedef void (*Fn)(Unk00590750Ent **, u32);
  ((Fn)((i32 *)((Unk0058fce0Obj *)this)->GetF5b8())[1])(p[0], n);
  ((Unk0058f800Obj *)this)->SetB4(3);
  Unk_005902e0();
  if (flag) {
    ((Unk00590990Obj *)this)->Call();
  }
}

void NuThreadSignalRecieveTimeout(i32 thread, i32 timeout);

// FUNCTION: LEGOBATMAN 0x0058fd30
void Unk_0058fd30(i32 *arg) {
  i32 thread = *arg;
  Unk590830Obj *job = 0;
  while (Unk_0058fda0()) {
    job = 0;
    while (Unk_0058fda0() && !Unk_005900a0((i32 *)&job)) {
      NuThreadSignalRecieveTimeout(thread, 1);
    }
    if (job == 0) {
      continue;
    }
    job->RunInit(0);
  }
}

// FUNCTION: LEGOBATMAN 0x00590920
void Unk_00590920(f32 *v, f32 x, f32 y, f32 z, f32 w) {
  v[0] = x;
  v[1] = y;
  v[2] = z;
  v[3] = w;
}
#pragma optimize("", on)

#pragma optimize("", off)

// FUNCTION: LEGOBATMAN 0x00590950
Unk00590650Obj *Unk00590650Obj::Reset2() {
  Reset();
  return this;
}

// FUNCTION: LEGOBATMAN 0x00590970
Unk00590650Obj *Unk_00590970(i32 key) { return Unk0058fa50(key); }

// FUNCTION: LEGOBATMAN 0x00590990
void Unk00590990Obj::Call() { Unk_0058f780((Unk0058f780Obj *)this); }

struct Unk005909b0Obj {
  char pad0[4];
  u8 flag;
  void Fn();
};
void FUN_00590260(Unk005909b0Obj *p);

// FUNCTION: LEGOBATMAN 0x005909b0
void Unk005909b0Obj::Fn() {
  if (flag) {
    Unk_005902c0();
  }
  FUN_00590260(this);
}

template <typename N> inline N AtlAlignUp(N n, u32 nAlign) {
  return (N)((n + (nAlign - 1)) & ~(N)(nAlign - 1));
}

struct Unk005909e0Chunk {
  i32 size;     // 0x0
  char *data;   // 0x4
  i32 dataSize; // 0x8
};

struct Unk005909e0Block {
  u32 f0;
  u32 f4;
  u32 f8;
  u32 fc;
  u32 f10;
  u32 f14;
  i32 f18;
  i32 f1c;
  u32 f20;
  u32 f24;
  u32 f28;
  u32 f2c;
  u32 f30;
  u32 f34;
  u32 f38;
};

struct Unk005909e0Obj {
  u8 unknown_00[5];
  u8 index; // 0x5
  u16 unknown_06;
  Unk005909e0Block *blocks[9]; // 0x8
  Unk005909e0Chunk chunks[9];  // 0x2c
  char *end;                   // 0x98
  u8 unknown_9c[0x5bc - 0x9c];
  u8 locked; // 0x5bc
  void Add(i32 a, u32 b, u32 c, void *src, i32 size, u8 f, u8 g);
};

// FUNCTION: LEGOBATMAN 0x005909e0
void Unk005909e0Obj::Add(i32 a, u32 b, u32 c, void *src, i32 size, u8 f, u8 g) {
  Unk005909e0Block *block;
  i32 ident;
  Unk005909e0Chunk *chunk;
  chunk = &chunks[index];
  ident = b;
  block = blocks[index];
  if (locked == 0) {
    chunk->size = AtlAlignUp<i32>(0x40, 0x10);
    block->f0 = 0;
    block->f10 = 0;
    block->f34 = f;
    block->f38 = g;
    chunk->data = (char *)block + chunk->size;
    chunk->dataSize = AtlAlignUp<i32>(size, 0x10);
    if (index != 0) {
      blocks[index - 1]->f10 = (char *)block - (char *)blocks[index - 1];
    }
    blocks[index] = block;
    end = (char *)blocks[index] + chunk->size + chunk->dataSize;
    if (index + 1 < 9) {
      blocks[index + 1] = (Unk005909e0Block *)end;
    }
  }
  block->f28 = 0;
  block->f30 = c;
  block->f4 = ident;
  *(i64 *)&block->f18 = a;
  block->f8 = chunk->size;
  if (src != 0) {
    memcpy(chunk->data, src, size);
  }
  index++;
}

// FUNCTION: LEGOBATMAN 0x00590b90
void Unk_00590b90(f32 *v, f32 x, f32 y, f32 z, f32 w) {
  v[0] = x;
  v[1] = y;
  v[2] = z;
  v[3] = w;
}
#pragma optimize("", on)

// FUNCTION: LEGOBATMAN 0x00590bc0
void Unk_00590bc0(void) {}

// FUNCTION: LEGOBATMAN 0x00590bd0
void Unk_00590bd0(void) {}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00590be0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct ThingRemoveData;
struct ThingLevelData;
struct ThingResetData;
struct ThingProcessData {
  u32 u00;
  i32 paused; // 0x04
};
struct ThingRenderData;

class BaseThing {
public:
  virtual ~BaseThing();                                       // 0
  virtual void Vfn1() = 0;                                    // 1
  virtual i32 RemoveDependancies(ThingRemoveData *data);      // 2
  virtual void EnterLevel(ThingLevelData *data);              // 3
  virtual void ExitLevel(ThingLevelData *data);               // 4
  virtual void Reset(ThingResetData *data);                   // 5
  virtual void Process(ThingProcessData *data);               // 6
  virtual void ProcessEvenWhenPaused(ThingProcessData *data); // 7
  virtual void ProcessOnlyWhenPaused(ThingProcessData *data); // 8
  virtual void Render(ThingRenderData *data);                 // 9
  virtual void Display(ThingRenderData *data);                // 10
  virtual void Effects(ThingRenderData *data);                // 11

  u32 u04; // 0x04
  // 0x08: bit 0 no RemoveDependancies, 1 no EnterLevel, 2 no ExitLevel,
  // 3 no Reset
  u32 flags; // 0x08
  i32 timed; // 0x0c, wrap the calls in timing bars
};

class ThingManager {
public:
  ThingManager();
  virtual ~ThingManager();
  virtual BaseThing *AddThing(BaseThing *thing);
  virtual BaseThing *AddThingAfterThis(BaseThing *thing);
  virtual void RemoveTemporaryThings();
  virtual i32 RemoveDependanciesThings(ThingRemoveData *data);
  virtual void ResetThings(ThingResetData *data);
  virtual void EnterLevelThings(ThingLevelData *data);
  virtual void ExitLevelThings(ThingLevelData *data);
  virtual void ProcessThings(ThingProcessData *data);
  virtual void RenderThings(ThingRenderData *data);
  virtual void DisplayThings(ThingRenderData *data);
  virtual void EffectsThings(ThingRenderData *data);
  void RenderTimingBars() const;
  void EnableActions(u32 id, u32 flags, i32 clear);

  BaseThing *things[0x40]; // 0x004
  i32 count;               // 0x104
  i32 permanent;           // 0x108, things below this survive
  i32 pending;             // 0x10c
  i32 timer;               // 0x110
  i32 show_timing;         // 0x114
};

void Unk00717840(i32 timer, i32 colour, const char *label);
void Unk00717880(i32 timer, i32 colour);
i32 NuTimeBarCreateSet(i32 *colours);
void NuTimeBarSetRender(i32 set);

// GLOBAL: LEGOBATMAN 0x00a93ffc
ThingManager *theThingManager;

struct Flag254View {
  char pad0[0x254];
  char flag;
  int GetBit();
  int GetBit2();
};

struct Unk_00590c20_s {
  u8 unk_00[0xc];
  i32 value; // 0xc
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00590c20
i32 Unk_00590c20_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00590c70
void __stdcall Unk_00590c70(i32 a) {}

// FUNCTION: LEGOBATMAN 0x00590c80
int Flag254View::GetBit() { return flag ? 0x10 : 0; }

// FUNCTION: LEGOBATMAN 0x00590c90
int Flag254View::GetBit2() { return flag ? 0x10 : 0; }

class VtblZero4 {
public:
  VtblZero4();
  virtual void Vf0();
  int a, b, c;
};

struct VUFNT;
void NuQFntPushPrintMode(u32 mode);
void NuQFntPopPrintMode(void);
void NuQFntPushCoordinateSystem(i32 mode);
void NuQFntPopCoordinateSystem(void);
void NuQFntSet(VUFNT *font);
void NuQFntSetScale(VUFNT *font, f32 x_scale, f32 y_scale);
void NuQFntSetPointSize(VUFNT *fontp, f32 width, f32 height);
void NuQFntMove2d(VUFNT *font, f32 x, f32 y, f32 z);
void NuQFntSetColour2d(VUFNT *font, u32 colour);
void NuQFntPrint2dU(VUFNT *font, char *text);
float NuSpecialGetF_00710270(void);
float NuSpecialGetF_00710280(void);

struct FreeNode00590df0 {
  FreeNode00590df0 *next;
  u32 size;
};
extern char g_unk00868040[];

struct Alloc00590df0 {
  char pad0[4];
  FreeNode00590df0 *tail;
  FreeNode00590df0 *head;
  char pad0c[0x248];
  char flag;
  int Bit() {
    if (flag)
      return 0x10;
    return 0;
  }
  int Bit2() {
    if (flag)
      return 0x10;
    return 0;
  }
  char *Alloc(i32 n);
  i32 Free(char *ptr, i32 n);
};

// STUB: LEGOBATMAN 0x00590ca0
i32 Alloc00590df0::Free(char *ptr, i32 n) {
  FreeNode00590df0 *cur = head;
  i32 m = n - 1 > 0 ? n - 1 : 0;
  i32 b1 = Bit();
  u32 size = (b1 + ((m / 32) + 1) * 16) * 2 + Bit2();
  FreeNode00590df0 *node = (FreeNode00590df0 *)(ptr - (Bit() + Bit2()));
  FreeNode00590df0 *end;
  FreeNode00590df0 *nx;
  u32 sz;
  if (cur == 0 || (end = (FreeNode00590df0 *)((char *)node + size)) < cur) {
    node->next = cur;
    head = node;
    node->size = size;
    return size - Bit() * 2 - Bit2();
  }
  end = (FreeNode00590df0 *)((char *)node + size);
  if (end == cur) {
    sz = cur->size;
    node->next = cur->next;
    head = node;
    node->size = sz + size;
    return node->size - Bit() * 2 - Bit2();
  }
  nx = cur->next;
  do {
    if (node == (FreeNode00590df0 *)((char *)cur + cur->size) && end == nx) {
      sz = nx->size + cur->size + size;
      cur->next = nx->next;
      cur->size = sz;
      return sz - Bit() * 2 - Bit2();
    }
    if (node == (FreeNode00590df0 *)((char *)cur + cur->size)) {
      sz = cur->size + size;
      cur->size = sz;
      return sz - Bit() * 2 - Bit2();
    }
    if (nx == 0) {
      cur->next = node;
      node->next = 0;
      node->size = size;
      break;
    }
    if (end == nx) {
      sz = nx->size;
      node->next = nx->next;
      cur->next = node;
      node->size = sz + size;
      return node->size - Bit() * 2 - Bit2();
    }
    if (end < nx) {
      cur->next = node;
      node->next = nx;
      node->size = size;
      break;
    }
    cur = nx;
    nx = nx->next;
  } while (cur != 0);
  return size - Bit() * 2 - Bit2();
}

// STUB: LEGOBATMAN 0x00590df0
char *Alloc00590df0::Alloc(i32 n) {
  i32 m = n - 1 > 0 ? n - 1 : 0;
  i32 b1 = Bit();
  u32 size = (b1 + ((m / 32) + 1) * 16) * 2 + Bit2();
  FreeNode00590df0 *cur = head;
  FreeNode00590df0 *prev = 0;
  while (cur != 0) {
    if (cur->size > size) {
      u32 rem = cur->size - size;
      if (prev != 0) {
        FreeNode00590df0 *nn = (FreeNode00590df0 *)((char *)cur + size);
        prev->next = nn;
        nn->next = cur->next;
        prev->next->size = rem;
      } else {
        head = (FreeNode00590df0 *)((char *)cur + size);
        head->next = cur->next;
        head->size = rem;
      }
      break;
    }
    if (cur->size == size) {
      if (prev != 0) {
        prev->next = cur->next;
      } else {
        head = cur->next;
      }
      break;
    }
    prev = cur;
    cur = cur->next;
  }
  if (head == 0) {
    tail = 0;
  }
  if (cur != 0) {
    NuMemCpy((char *)cur + Bit(), g_unk00868040, Bit());
    NuMemCpy((char *)cur - Bit2() + size, g_unk00868040, Bit());
    return (char *)cur + Bit() + Bit2();
  }
  return 0;
}

struct MemTypeEntry {
  i32 size;
  char *name;
  MemTypeEntry *next;
};

struct MemFreeNode {
  MemFreeNode *next;
  i32 size;
};

struct MemoryManager {
  char pad0[8];
  MemFreeNode *freeList;
  i32 pools[0x90];
  i32 initialSize;
  i32 remaining;
  char showTypes;
  char pad1[0x484 - 0x255];
  MemTypeEntry *head;
  void RenderTypes();
  void RenderMemory();
  void DrawText(f32 x, f32 y, char *text, f32 scale, u32 colour);
};

// FUNCTION: LEGOBATMAN 0x00590f20
void MemoryManager::DrawText(f32 x, f32 y, char *text, f32 scale, u32 colour) {
  if (text) {
    x = x * 640.0 * 16.0 / 640.0;
    y = y * 224.0 * 16.0 * 0.001953125;
    NuQFntPushPrintMode(2);
    NuQFntPushCoordinateSystem(1);
    NuQFntSet(0);
    NuQFntSetScale(0, scale, scale);
    NuQFntSetPointSize(0, scale, scale);
    NuQFntMove2d(0, x, y, 0.0f);
    NuQFntSetColour2d(0, 0x80000000);
    NuQFntPrint2dU(0, text);
    x += NuSpecialGetF_00710270() * 2;
    y = y - NuSpecialGetF_00710280();
    NuQFntMove2d(0, x, y, 0.0f);
    NuQFntSetColour2d(0, colour);
    NuQFntPrint2dU(0, text);
    NuQFntPopCoordinateSystem();
    NuQFntPopPrintMode();
  }
  return;
}

// FUNCTION: LEGOBATMAN 0x00591040
void MemoryManager::RenderTypes() {
  if (showTypes) {
    i32 unknownCount = 0;
    i32 unknownTotal = 0;
    i32 counts[128];
    MemTypeEntry *types[128];
    char text[100];
    memset(counts, 0, 0x200);
    i32 numTypes = 0;
    i32 total = 0;
    for (MemTypeEntry *e = head; e != 0; e = e->next) {
      i32 raw = e->size;
      if (!(raw & 0x80000000)) {
        for (i32 j = 0; j < numTypes; j++) {
          if (e->name == types[j]->name) {
            counts[j]++;
            goto counted;
          }
        }
        counts[numTypes] = 1;
        types[numTypes] = e;
        numTypes++;
      } else {
        unknownCount++;
        unknownTotal += raw * 2 >> 1;
      }
    counted:
      total += 0x30 + (raw * 2 >> 1);
    }
    sprintf(text, "Unknown -- %i = %ib = %iK", unknownCount, unknownTotal,
            unknownTotal / 1024);
    DrawText(315.0f, 30.0f, text, 1.0f, 0xff00ff00);
    f32 y = 45.0f;
    for (i32 k = 0; k < numTypes; k++) {
      i32 size = types[k]->size * 2 >> 1;
      i32 sum = counts[k] * size;
      sprintf(text, "%s -- %i x %ib = %i = %iK", types[k]->name, counts[k],
              size, sum, sum / 1024);
      DrawText(315.0f, y, text, 1.0f, 0xff00ff00);
      y = y + 15.0;
    }
    sprintf(text, "Total Memory Alloted - %ib = %iK", total, total / 1024);
    y = y + 15.0;
    DrawText(315.0f, y, text, 1.0f, 0xff00ff00);
  }
}

// FUNCTION: LEGOBATMAN 0x00591290
VtblZero4::VtblZero4() : a(0), b(0), c(0) {}

// FUNCTION: LEGOBATMAN 0x005912b0
i32 BaseThing::RemoveDependancies(ThingRemoveData *data) { return 1; }

// FUNCTION: LEGOBATMAN 0x005912c0
void BaseThing::EnterLevel(ThingLevelData *data) {}

// FUNCTION: LEGOBATMAN 0x005912d0
void BaseThing::ExitLevel(ThingLevelData *data) {}

// FUNCTION: LEGOBATMAN 0x005912e0
void BaseThing::Reset(ThingResetData *data) {}

// FUNCTION: LEGOBATMAN 0x005912f0
void BaseThing::Process(ThingProcessData *data) {}

// FUNCTION: LEGOBATMAN 0x00591300
void BaseThing::ProcessEvenWhenPaused(ThingProcessData *data) {}

// FUNCTION: LEGOBATMAN 0x00591310
void BaseThing::ProcessOnlyWhenPaused(ThingProcessData *data) {}

// FUNCTION: LEGOBATMAN 0x00591320
void BaseThing::Render(ThingRenderData *data) {}

// FUNCTION: LEGOBATMAN 0x00591330
void BaseThing::Display(ThingRenderData *data) {}

// FUNCTION: LEGOBATMAN 0x00591340
void BaseThing::Effects(ThingRenderData *data) {}

// FUNCTION: LEGOBATMAN 0x00591350
BaseThing::~BaseThing() {}

struct UnkListObj;
struct UnkLink {
  UnkListObj *next;
  UnkListObj *prev;
};
struct UnkListObj : UnkLink {
  virtual ~UnkListObj();
};
struct UnkList00591d20 {
  UnkListObj *head;
  UnkListObj *tail;
  int count;
  void Clear();
  void InsertAfter(UnkListObj *entry, UnkListObj *position);
};
struct UnkList00591df0 {
  UnkListObj *head;
  UnkListObj *tail;
  int count;
  void Clear();
  void InsertAfter(UnkListObj *entry, UnkListObj *position);
};

struct Unk00591b20Buf {
  int len;
  int cap;
  char *buf;
  void Append(const char *s);
};

struct Unk00591a50Obj {
  i32 len;
  i32 cap;
  char *data;
  void Fn(const char *s);
};

struct Unk_00591a30_s {
  u8 unk_00[0x8];
  i32 value; // 0x8
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00591a30
i32 Unk_00591a30_s::Get() { return value; }

struct Unk_00591a40_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00591a40
i32 Unk_00591a40_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00591a50
void Unk00591a50Obj::Fn(const char *s) {
  memset(data, 0, cap);
  len = NuStrLen(s);
  NuStrNCpy(data, s, len + 1);
}

// FUNCTION: LEGOBATMAN 0x00591b20
void Unk00591b20Buf::Append(const char *s) {
  while (len + 1 < cap) {
    char c = *s;
    if (!c) {
      break;
    }
    buf[len] = c;
    len++;
    s++;
  }
  buf[len] = 0;
}

struct Unk00591bc0Obj {
  i32 len;
  i32 cap;
  char *data;
  char tail[0x20];
  Unk00591bc0Obj *Copy(Unk00591bc0Obj *src);
};

struct Unk_00591ba0_s {
  u8 unk_00[0x38];
  i32 value; // 0x38
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x00591ba0
i32 *Unk_00591ba0_s::Get() { return &value; }

struct Unk_00591bb0_s {
  u8 unk_00[0x64];
  i32 value; // 0x64
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x00591bb0
void Unk_00591bb0_s::Set(i32 v) { value = v; }

// FUNCTION: LEGOBATMAN 0x00591bc0
Unk00591bc0Obj *Unk00591bc0Obj::Copy(Unk00591bc0Obj *src) {
  char *s = src->data;
  memset(data, 0, cap);
  len = NuStrLen(s);
  NuStrNCpy(data, s, len + 1);
  for (i32 i = 0; i < 0x20; i++) {
    tail[i] = src->tail[i];
  }
  return this;
}

struct Unk00591c70Obj {
  i32 len;
  i32 cap;
  char *data;
  char tail[0x100];
  Unk00591c70Obj *Copy(Unk00591c70Obj *src);
};

struct Unk_00591c20_s {
  u8 unk_00[0x38];
  i32 value; // 0x38
  i32 Get();
  u8 *Unk_00591c60();
};

// FUNCTION: LEGOBATMAN 0x00591c20
i32 Unk_00591c20_s::Get() { return value == 0; }

// GLOBAL: LEGOBATMAN 0x00a93ff0
extern char g_Unk00a93ff0;

// FUNCTION: LEGOBATMAN 0x00591c30
char Unk_00591c30() { return g_Unk00a93ff0; }

// FUNCTION: LEGOBATMAN 0x00591c60
u8 *Unk_00591c20_s::Unk_00591c60() {
  if (value == 0) {
    return &unk_00[0xc];
  }
  return (u8 *)value + 0x38;
}

// FUNCTION: LEGOBATMAN 0x00591c70
Unk00591c70Obj *Unk00591c70Obj::Copy(Unk00591c70Obj *src) {
  char *s = src->data;
  memset(data, 0, cap);
  len = NuStrLen(s);
  NuStrNCpy(data, s, len + 1);
  for (i32 i = 0; i < 0x100; i++) {
    tail[i] = src->tail[i];
  }
  return this;
}

struct Unk_00591cf0_s {
  u8 unk_00[0x224];
  i32 field_224; // 0x224
  u8 unk_228[0x4];
  i32 field_22c; // 0x22c
  i32 Unk_00591cf0();
};

// FUNCTION: LEGOBATMAN 0x00591cf0
i32 Unk_00591cf0_s::Unk_00591cf0() { return field_224 - field_22c; }

struct Unk_00591d00_s {
  i32 field_00; // 0x0
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  Unk_00591d00_s();
};

// FUNCTION: LEGOBATMAN 0x00591d00
Unk_00591d00_s::Unk_00591d00_s() {
  field_00 = 0;
  field_04 = 0;
  field_08 = 0;
}

struct Unk_00591d10_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00591d10
i32 Unk_00591d10_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00591d20
void UnkList00591d20::Clear() {
  if (head) {
    for (UnkLink *l = head; l;) {
      UnkLink *cur = l;
      l = cur->next;
      delete (UnkListObj *)cur;
    }
  }
  count = 0;
  head = 0;
  tail = 0;
}

struct Unk_00591d70_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00591d70
i32 Unk_00591d70_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00591d80
void UnkList00591d20::InsertAfter(UnkListObj *entry, UnkListObj *position) {
  if (position) {
    entry->prev = position;
    entry->next = position->next;
    if (position->next) {
      position->next->prev = entry;
    } else {
      tail = entry;
    }
    position->next = entry;
    count++;
  } else {
    entry->next = 0;
    entry->prev = tail;
    if (tail) {
      tail->next = entry;
    }
    tail = entry;
    if (!head) {
      head = entry;
    }
    count++;
  }
}

// FUNCTION: LEGOBATMAN 0x00591df0
void UnkList00591df0::Clear() {
  if (head) {
    for (UnkLink *l = head; l;) {
      UnkLink *cur = l;
      l = cur->next;
      delete (UnkListObj *)cur;
    }
  }
  count = 0;
  head = 0;
  tail = 0;
}

struct UnkPool00591f90 {
  int used;
  int peak;
  int pad8;
  int counts[147]; // 0x0c, one per bucket
  void *buckets[0x238 / 4 + 1];
  int FUN_00590ca0(void *p, int sz);
  void Free(int n);
};

struct Unk_00591e40_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00591e40
i32 Unk_00591e40_s::Get() { return value; }

struct Unk_00591e70_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00591e70
i32 Unk_00591e70_s::Get() { return value; }

struct Unk_00591ea0_s {
  i32 items[0x100]; // 0x000
  i32 unk400;
  i32 next; // 0x404
  void Add(i32 item);
};

// FUNCTION: LEGOBATMAN 0x00591ea0
void Unk_00591ea0_s::Add(i32 item) {
  items[next] = item;
  next++;
  if (next >= 0x100) {
    next = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00591f20
void UnkList00591df0::InsertAfter(UnkListObj *entry, UnkListObj *position) {
  if (position) {
    entry->prev = position;
    entry->next = position->next;
    if (position->next) {
      position->next->prev = entry;
    } else {
      tail = entry;
    }
    position->next = entry;
    count++;
  } else {
    entry->next = 0;
    entry->prev = tail;
    if (tail) {
      tail->next = entry;
    }
    tail = entry;
    if (!head) {
      head = entry;
    }
    count++;
  }
}

// FUNCTION: LEGOBATMAN 0x00591f90
void UnkPool00591f90::Free(int n) {
  int i = 0;
  for (int k = 0; k < 139; k++) {
    while (buckets[k]) {
      void *p = buckets[k];
      buckets[k] = *(void **)p;
      int r = FUN_00590ca0(p, (k + 1) * 0x20);
      if (r > peak)
        peak = r;
      used--;
      counts[k]--;
      if (++i == n)
        break;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00592080
void MemoryManager::RenderMemory() {
  char text[100];
  i32 initSize = initialSize + remaining;
  sprintf(text, "InitSize = %i = %iK", initSize, initSize / 1024);
  DrawText(25.0f, 120.0f, text, 1.0f, 0xff00ff00);
  sprintf(text, "Remaining = %i = %iK", remaining, remaining / 1024);
  DrawText(25.0f, 135.0f, text, 1.0f, 0xff00ff00);
  f32 y = 165.0f;
  i32 total = 0;
  for (i32 index = 0; index < 0x8b; index++) {
    if (pools[index] != 0) {
      i32 size = (index + 1) * 0x20;
      i32 bytes = pools[index] * size;
      sprintf(text, "Pool(%i) = %ib * %i = %i = %iK", index, size, pools[index],
              bytes, bytes / 1024);
      DrawText(25.0f, y, text, 1.0f, 0xff00ff00);
      y = y + 15.0;
      total += bytes;
    }
  }
  f32 fInit = (f32)initSize;
  sprintf(text, "Total In Pools = %i = %iK = %i%%", total, total / 1024,
          (i32)(total / fInit * 100.0));
  DrawText(25.0f, y, text, 1.0f, 0xff00ff00);
  y = y + 15.0;
  MemFreeNode *node = freeList;
  total = 0;
  i32 freeCount = 0;
  i32 largest = 0;
  i32 smallest = 0;
  if (node != 0) {
    largest = node->size;
    smallest = largest;
    do {
      i32 s = node->size;
      if (s > largest) {
        largest = s;
      }
      if (s < smallest) {
        smallest = s;
      }
      node = node->next;
      total += s;
      freeCount++;
    } while (node != 0);
  }
  y = y + 15.0;
  sprintf(text, "Total In Free Memory = %i = %iK = %i%% ( %i )", total,
          total / 1024, (i32)(total / fInit * 100.0), freeCount);
  DrawText(25.0f, y, text, 1.0f, 0xff00ff00);
  sprintf(text, "Largest = %ib = %iK -- Smallest = %ib = %iK", largest,
          largest / 1024, smallest, smallest / 1024);
  y = y + 15.0;
  DrawText(25.0f, y, text, 1.0f, 0xff00ff00);
  RenderTypes();
}

// SYNTHETIC: LEGOBATMAN 0x005923a0 BaseThing::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x00591360
ThingManager::ThingManager() {
  timer = NuTimeBarCreateSet(0);
  show_timing = 0;
  theThingManager = this;
  count = 0;
  permanent = 0;
  pending = 0;
}

// FUNCTION: LEGOBATMAN 0x005913a0
ThingManager::~ThingManager() {}

// SYNTHETIC: LEGOBATMAN 0x005913b0 ThingManager::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x005913d0
BaseThing *ThingManager::AddThing(BaseThing *thing) {
  if (thing != 0 && count < 0x40) {
    things[count] = thing;
    count++;
  }
  count += pending;
  pending = 0;
  return thing;
}

// FUNCTION: LEGOBATMAN 0x00591410
BaseThing *ThingManager::AddThingAfterThis(BaseThing *thing) {
  if (thing != 0) {
    pending++;
    i32 index = count + pending;
    if (index < 0x40)
      things[index] = thing;
    return thing;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00591440
void ThingManager::EnableActions(u32 id, u32 flags, i32 clear) {
  for (i32 i = 0; i < count; i++) {
    if (things[i] != NULL && things[i]->u04 == id) {
      if (clear != 0) {
        things[i]->flags &= ~flags;
      } else {
        things[i]->flags |= flags;
      }
      return;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005914a0
void ThingManager::RenderTimingBars() const {
  if (show_timing)
    NuTimeBarSetRender(timer);
}

// FUNCTION: LEGOBATMAN 0x005914c0
void ThingManager::RemoveTemporaryThings() {
  for (i32 i = count - 1; i >= permanent; i--) {
    delete things[i];
    things[i] = 0;
  }
  count = permanent;
}

// FUNCTION: LEGOBATMAN 0x00591530
i32 ThingManager::RemoveDependanciesThings(ThingRemoveData *data) {
  i32 ok = 1;
  for (i32 i = 0; i < count; i++) {
    if (things[i] != 0 && (~things[i]->flags & 1))
      ok &= things[i]->RemoveDependancies(data);
  }
  return ok;
}

// FUNCTION: LEGOBATMAN 0x00591580
void ThingManager::ResetThings(ThingResetData *data) {
  for (i32 i = 0; i < count; i++) {
    if (things[i] != 0 && (~(things[i]->flags >> 3) & 1)) {
      if (things[i]->timed)
        Unk00717840(timer, 4, "Res");
      things[i]->Reset(data);
      if (things[i]->timed)
        Unk00717880(timer, 4);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00591600
void ThingManager::EnterLevelThings(ThingLevelData *data) {
  for (i32 i = 0; i < count; i++) {
    if (things[i] != 0 && (~(things[i]->flags >> 1) & 1))
      things[i]->EnterLevel(data);
  }
}

// FUNCTION: LEGOBATMAN 0x00591650
void ThingManager::ExitLevelThings(ThingLevelData *data) {
  for (i32 i = 0; i < count; i++) {
    if (things[i] != 0 && (~(things[i]->flags >> 2) & 1))
      things[i]->ExitLevel(data);
  }
}

// FUNCTION: LEGOBATMAN 0x005916a0
void ThingManager::ProcessThings(ThingProcessData *data) {
  i32 i;
  for (i = 0; i < count; i++) {
    if (things[i] != 0 && (~(things[i]->flags >> 5) & 1)) {
      if (things[i]->timed)
        Unk00717840(timer, 0, "PROC");
      things[i]->ProcessEvenWhenPaused(data);
      if (things[i]->timed)
        Unk00717880(timer, 0);
    }
  }
  if (data->paused) {
    for (i = 0; i < count; i++) {
      if (things[i] != 0 && (~(things[i]->flags >> 6) & 1)) {
        if (things[i]->timed)
          Unk00717840(timer, 0, "PROC");
        things[i]->ProcessOnlyWhenPaused(data);
        if (things[i]->timed)
          Unk00717880(timer, 0);
      }
    }
  } else {
    for (i = 0; i < count; i++) {
      if (things[i] != 0 && (~(things[i]->flags >> 4) & 1)) {
        if (things[i]->timed)
          Unk00717840(timer, 0, "PROC");
        things[i]->Process(data);
        if (things[i]->timed)
          Unk00717880(timer, 0);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00591810
void ThingManager::RenderThings(ThingRenderData *data) {
  for (i32 i = 0; i < count; i++) {
    if (things[i] != 0 && (~(things[i]->flags >> 7) & 1)) {
      if (things[i]->timed)
        Unk00717840(timer, 1, "Rnd");
      things[i]->Render(data);
      if (things[i]->timed)
        Unk00717880(timer, 1);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00591890
void ThingManager::DisplayThings(ThingRenderData *data) {
  for (i32 i = 0; i < count; i++) {
    if (things[i] != 0 && (~(things[i]->flags >> 8) & 1)) {
      if (things[i]->timed)
        Unk00717840(timer, 3, "Dis");
      things[i]->Display(data);
      if (things[i]->timed)
        Unk00717880(timer, 3);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00591910
void ThingManager::EffectsThings(ThingRenderData *data) {
  for (i32 i = 0; i < count; i++) {
    if (things[i] != 0 && (~(things[i]->flags >> 9) & 1)) {
      if (things[i]->timed)
        Unk00717840(timer, 5, "Fx");
      things[i]->Effects(data);
      if (things[i]->timed)
        Unk00717880(timer, 5);
    }
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_005912b0(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}

struct ChainNode {
  char pad0[8];
  ChainNode *next;
  ChainNode *prev;
};
struct ChainOwner {
  char pad0[0x254];
  u8 enabled;
  char pad255[0x484 - 0x255];
  ChainNode *head;
  ChainNode *cur;
  ChainNode *sub;
  void WalkChain();
  void Unlink(char *arg, i32 unused);
};
extern i32 g_unk00a93ff8;

struct Unk005925a0Str {
  i32 len;
  i32 cap;
  char *data;
  i32 buf[8];
  Unk005925a0Str();
  Unk005925a0Str(const char *s);
  Unk005925a0Str(const Unk005925a0Str &o);
};

struct Unk5924b0Name {
  char pad0[8];
  const char *name;
};
struct Unk5924b0Node {
  char pad0[4];
  Unk5924b0Node *next;
  char pad8[4];
  Unk5924b0Name inl;
  char pad14[0x38 - 0x18];
  char *f38;
  Unk5924b0Node *child;
  Unk5924b0Node *Find(i32 a1, i32 a2, const char *key, i32 a3, i32 a4, i32 a5,
                      i32 a6, i32 a7, i32 a8, i32 a9, i32 a10);
};
struct Unk5924b0Queue {
  Unk5924b0Node *a[256];
  i32 head;
  i32 tail;
};

struct Unk_005924a0_s {
  i32 field_00; // 0x0
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  Unk_005924a0_s();
};

// FUNCTION: LEGOBATMAN 0x005924a0
Unk_005924a0_s::Unk_005924a0_s() {
  field_00 = 0;
  field_04 = 0;
  field_08 = 0;
}

// FUNCTION: LEGOBATMAN 0x005924b0
Unk5924b0Node *Unk5924b0Node::Find(i32 a1, i32 a2, const char *key, i32 a3,
                                   i32 a4, i32 a5, i32 a6, i32 a7, i32 a8,
                                   i32 a9, i32 a10) {
  Unk5924b0Queue q;
  q.head = 0;
  q.a[0] = this;
  q.tail = 1;
  do {
    Unk5924b0Node *n = q.a[q.head];
    q.head++;
    if (q.head >= 256)
      q.head = 0;
    Unk5924b0Name *nm = !n->f38 ? &n->inl : (Unk5924b0Name *)(n->f38 + 0x38);
    if (NuStrCmp(nm->name, key) == 0)
      return n;
    for (Unk5924b0Node *c = n->child; c; c = c->next) {
      q.a[q.tail] = c;
      q.tail++;
      if (q.tail >= 256)
        q.tail = 0;
    }
  } while (q.head != q.tail);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005925a0
Unk005925a0Str::Unk005925a0Str() {
  cap = 0x20;
  data = (char *)buf;
  memset(buf, 0, sizeof(buf));
  len = NuStrLen("");
  NuStrNCpy(data, "", len + 1);
}

// FUNCTION: LEGOBATMAN 0x005925f0
Unk005925a0Str::Unk005925a0Str(const char *s) {
  cap = 0x20;
  data = (char *)buf;
  memset(buf, 0, sizeof(buf));
  len = NuStrLen(s);
  NuStrNCpy(data, s, len + 1);
}

// FUNCTION: LEGOBATMAN 0x00592640
Unk005925a0Str::Unk005925a0Str(const Unk005925a0Str &o) {
  cap = 0x20;
  data = (char *)buf;
  const char *s = o.data;
  memset(buf, 0, sizeof(buf));
  len = NuStrLen(s);
  NuStrNCpy(data, s, len + 1);
}

struct Unk005926a0Str {
  i32 len;
  i32 cap;
  char *data;
  char buf[0x100];
  Unk005926a0Str(const char *s);
  Unk005926a0Str(const Unk005926a0Str &o);
};

// FUNCTION: LEGOBATMAN 0x005926a0
Unk005926a0Str::Unk005926a0Str(const char *s) {
  cap = 0x100;
  data = buf;
  memset(buf, 0, 0x100);
  len = NuStrLen(s);
  NuStrNCpy(data, s, len + 1);
}

// FUNCTION: LEGOBATMAN 0x005926f0
Unk005926a0Str::Unk005926a0Str(const Unk005926a0Str &o) {
  cap = 0x100;
  data = buf;
  const char *s = o.data;
  memset(buf, 0, 0x100);
  len = NuStrLen(s);
  NuStrNCpy(data, s, len + 1);
}

// FUNCTION: LEGOBATMAN 0x00592740
void ChainOwner::WalkChain() {
  if (enabled && g_unk00a93ff8) {
    ChainNode *node = head;
    while (node) {
      cur = node;
      ChainNode *n = node->next;
      while (n) {
        sub = n;
        n = n->next;
      }
      node = node->next;
    }
  }
}

struct Unk00592840 {
  virtual ~Unk00592840();
  char pad4[0x38];
  UnkList00591d20 list;
};

struct Unk00592790Node {
  int a;
  int b;
  Unk00592790Node() : a(0), b(0) {}
};

// The list links are placement-constructed: the original null-checks them.
struct Unk00592790Link {
  char node[sizeof(Unk00592790Node)];
  Unk00592790Link() { new (node) Unk00592790Node; }
};

struct Unk00592790 : Unk00592790Link {
  virtual ~Unk00592790();
  Unk005925a0Str str;
  int f38;
  int f3c;
  int f40;
  int f44;
  Unk00592790(const char *s);
};

// FUNCTION: LEGOBATMAN 0x00592790
Unk00592790::Unk00592790(const char *s) {
  f3c = 0;
  f40 = 0;
  f44 = 0;
  Unk005925a0Str tmp(s);
  ((Unk00591bc0Obj *)&str)->Copy((Unk00591bc0Obj *)&tmp);
  f38 = 0;
}

// FUNCTION: LEGOBATMAN 0x00592830
Unk00592840::~Unk00592840() { list.Clear(); }

// SYNTHETIC: LEGOBATMAN 0x00592840 Unk00592840::`scalar deleting destructor'

struct ChainNodeW {
  u32 low : 31;
  u32 hi : 1;
  i32 val;
  ChainNode *next;
  ChainNode *prev;
};

struct ChainOwner2 : ChainOwner {
  void Link(char *arg, u32 mask, i32 val, i32 set);
};

struct Unk005929c0Node {
  char pad0[4];
  Unk005929c0Node *prev;
  Unk005929c0Node *next;
  char padc[0x3c];
  void *owner;
  Unk005929c0Node *Init(void *a);
  Unk005929c0Node(void *a);
};

struct Unk005929c0List {
  char pad0[0x3c];
  Unk005929c0Node *head;
  Unk005929c0Node *tail;
  int count;
  Unk005929c0Node *Add(void *a);
  Unk005929c0Node *AddNode(void *a);
};

// FUNCTION: LEGOBATMAN 0x00592930
Unk005929c0Node *Unk005929c0List::AddNode(void *a) {
  Unk005929c0Node *n = new Unk005929c0Node(a);
  n->owner = this;
  n->prev = 0;
  n->next = tail;
  if (tail) {
    tail->prev = n;
  }
  if (head) {
    tail = n;
  } else {
    tail = n;
    head = n;
  }
  count++;
  return n;
}

struct Unk00592870Obj : Unk00592790Link {
  virtual ~Unk00592870Obj();
  virtual void v1();
  virtual void v2(Unk00592870Obj *o);
  Unk005925a0Str str;
  Unk00592870Obj *f38;
  int f3c;
  int f40;
  int f44;
  Unk00592870Obj(Unk00592870Obj *p);
};

extern const char g_Unk00851479[];

// FUNCTION: LEGOBATMAN 0x00592870
Unk00592870Obj::Unk00592870Obj(Unk00592870Obj *p) {
  f3c = 0;
  f40 = 0;
  f44 = 0;
  Unk005925a0Str tmp(g_Unk00851479);
  ((Unk00591bc0Obj *)&str)->Copy((Unk00591bc0Obj *)&tmp);
  f38 = p;
  if (p && !g_Unk00a93ff0) {
    p->v2(this);
  }
}

// FUNCTION: LEGOBATMAN 0x005929c0
Unk005929c0Node *Unk005929c0List::Add(void *a) {
  Unk005929c0Node *n = (Unk005929c0Node *)operator new(0x4c);
  if (n) {
    n = n->Init(a);
  } else {
    n = 0;
  }
  n->owner = this;
  n->prev = 0;
  n->next = tail;
  if (tail) {
    tail->prev = n;
  }
  if (!head) {
    tail = n;
    head = n;
  } else {
    tail = n;
  }
  count++;
  return n;
}

struct Unk00592b00Tmp {
  i32 len;
  i32 cap;
  char *data;
  u32 tail[64];
};

struct Unk00592df0Obj {
  char pad0[0x110];
  i32 file; // 0x110
  char pad1[0x220 - 0x114];
  i32 line; // 0x220
  i32 col;  // 0x224
  char pad2[4];
  Unk00591c70Obj buf; // 0x22c
  void FUN_00592b00(Unk00591c70Obj *out);
  void Find(i32 *out, char **list);
};

char NuFilePeekCharUnk006deb50(int file);
unsigned char NuFileReadUnsignedChar(int file);

static inline void Unk00592b00Assign(Unk00591c70Obj *dst, const char *s) {
  memset(dst->data, 0, dst->cap);
  dst->len = NuStrLen(s);
  NuStrNCpy(dst->data, s, dst->len + 1);
}

// STUB: LEGOBATMAN 0x00592b00
void Unk00592df0Obj::FUN_00592b00(Unk00591c70Obj *out) {
  bool done = false;
  i32 c;
  Unk00592b00Tmp tmp;
  tmp.cap = 0x100;
  tmp.data = (char *)tmp.tail;
  memset(tmp.data, 0, 0x100);
  tmp.len = NuStrLen("");
  NuStrNCpy(tmp.data, "", tmp.len + 1);
  Unk00591c70Obj *b = &buf;
  b->Copy((Unk00591c70Obj *)&tmp);
  if (file != 0 && NuFilePeekCharUnk006deb50(file) >= 0) {
    done = false;
    do {
      c = 0;
      col++;
      c = (char)NuFileReadUnsignedChar(file);
      if (c == '"') {
        col++;
        c = (char)NuFileReadUnsignedChar(file);
        while (c != '"') {
          if (b->len + 1 < b->cap) {
            b->data[b->len] = c;
            b->len++;
            b->data[b->len] = 0;
          }
          col++;
          c = (char)NuFileReadUnsignedChar(file);
        }
        col++;
        c = (char)NuFileReadUnsignedChar(file);
      }
      if (c == ' ' || c == ',' || c <= 13 || c == ';') {
        if (b->len > 0) {
          done = true;
        } else if (c == ',') {
          done = true;
          continue;
        }
      } else if (b->len + 1 < b->cap) {
        b->data[b->len] = c;
        b->len++;
        b->data[b->len] = 0;
      }
      if (c == '\n') {
        line++;
        col = 0;
      }
    } while (NuFilePeekCharUnk006deb50(file) >= 0 && !done);
  }
  if (out != 0) {
    Unk00592b00Assign(out, buf.data);
  }
}

struct Unk00592d30Child {
  virtual void v0();
  virtual void v1(void *owner);
};
struct Unk00592d30Node {
  char pad0[0x38];
  Unk00592d30Child *child;
};
struct Unk00592d30Key {
  char pad0[8];
  const char *name;
};
struct Unk00592d30Obj;
struct Unk00592d30Lookup {
  Unk00592d30Node *Find(void *a);
  Unk005929c0Node *Add(void *a);
};
struct Unk00592d30Obj {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void *Lookup(Unk00592d30Key *k, i32 z);
  char pad4[0x334];
  char defnode[0x14];
  const char *defname;
  Unk00592d30Node *Get(Unk00592d30Key *k, Unk005929c0List *list);
};

// FUNCTION: LEGOBATMAN 0x00592d30
Unk00592d30Node *Unk00592d30Obj::Get(Unk00592d30Key *k, Unk005929c0List *list) {
  Unk00592d30Node *n;
  void *r = Lookup(k, 0);
  if (r) {
    n = ((Unk00592d30Lookup *)list)->Find(r);
    if (n) {
      goto done;
    }
  }
  if (NuStrCmp(k->name, defname) == 0) {
    n = (Unk00592d30Node *)defnode;
  } else {
    k = (Unk00592d30Key *)k->name;
    n = (Unk00592d30Node *)list->Add(k);
  }
done:
  if (n->child) {
    n->child->v1(this);
  }
  return n;
}

// FUNCTION: LEGOBATMAN 0x00592df0
void Unk00592df0Obj::Find(i32 *out, char **list) {
  FUN_00592b00(0);
  for (i32 i = 0; *list[i]; i++) {
    char *s = list[i];
    if (NuStrCmp(buf.data, s) == 0) {
      *out = i;
      return;
    }
  }
}

struct Unk00592f50Obj {
  char pad0[0x11c];
  i32 f11c;
  char pad1[0x220 - 0x120];
  i32 f220;
  i32 f224;
  char pad2[0x22c - 0x228];
  i32 f22c;
  char pad3[0x234 - 0x230];
  const char *name;
  void FUN_00592b00(i32 b);
  void Set(const char *s);
  void Pack(u32 *out);
};

void Unk_00590bc0(i32 a, i32 b, i32 c, const char *d, const char *e);

int NuAToI(const char *s);

// FUNCTION: LEGOBATMAN 0x00592eb0
void Unk00592f50Obj::Pack(u32 *out) {
  FUN_00592b00(0);
  const char *t = name;
  int a = NuAToI(t);
  FUN_00592b00(0);
  t = name;
  int b = NuAToI(t);
  FUN_00592b00(0);
  t = name;
  int c = NuAToI(t);
  FUN_00592b00(0);
  t = name;
  int d = NuAToI(t);
  *out = (((((a << 8) | (d & 0xff)) << 8) | (c & 0xff)) << 8) | (b & 0xff);
}

// FUNCTION: LEGOBATMAN 0x00592f50
void Unk00592f50Obj::Set(const char *s) {
  FUN_00592b00(0);
  if (NuStrCmp(name, s) != 0) {
    Unk_00590bc0(f11c, f220, f224 - f22c, s, name);
  }
}

// FUNCTION: LEGOBATMAN 0x00592fb0
void ChainOwner2::Link(char *arg, u32 mask, i32 val, i32 set) {
  if (enabled) {
    ChainNodeW *node = (ChainNodeW *)(arg - 0x20);
    node->low = mask;
    node->val = val;
    if (set) {
      node->hi = 1;
    } else {
      node->hi = 0;
    }
    node->next = head;
    node->prev = 0;
    if (head) {
      head->prev = (ChainNode *)node;
    }
    head = (ChainNode *)node;
    WalkChain();
  }
}

// FUNCTION: LEGOBATMAN 0x00593020
void ChainOwner::Unlink(char *arg, i32 unused) {
  if (enabled) {
    ChainNode *next = *(ChainNode **)(arg - 0x18);
    ChainNode *node = (ChainNode *)(arg - 0x20);
    if (next) {
      next->prev = node->prev;
    }
    if (node->prev) {
      node->prev->next = node->next;
      cur = node;
      WalkChain();
    } else {
      head = node->next;
      cur = node;
      WalkChain();
    }
  }
}

struct Unk00593180Obj {
  virtual void Slot0();
  virtual bool Slot1();
  void FUN_00592f50(i32 a);
  void FUN_00592b00(i32 b);
  void Fn(i32 a, i32 b);
};

f32 NuAToF(char *string);

struct Unk00593120Obj {
  virtual void Slot0();
  virtual bool Slot1();
  char pad0[0x234 - 4];
  char *name;
  void FUN_00592f50(i32 a);
  void FUN_00592b00(i32 b);
  void Fn(i32 a, f32 *out);
};

struct Unk00593080Child {
  virtual void v0();
  virtual void v1();
  virtual void v2(void *owner);
};
struct Unk00593080Node {
  char pad0[0x38];
  Unk00593080Child *child;
};
struct Unk00593080Obj {
  virtual void Slot0();
  char pad0[0x22c - 4];
  char listarea[8];
  const char *name;
  void FUN_00592b00(i32 b);
  void Fn(void *list);
};

// FUNCTION: LEGOBATMAN 0x00593080
void Unk00593080Obj::Fn(void *list) {
  FUN_00592b00(0);
  Unk00593080Node *node =
      (Unk00593080Node *)((Unk00592d30Obj *)this)
          ->Get((Unk00592d30Key *)listarea, (Unk005929c0List *)list);
  FUN_00592b00(0);
  while (NuStrCmp(name, "begin") == 0) {
    Fn(node);
    FUN_00592b00(0);
    if (NuStrCmp(name, "end") == 0 && node->child != 0) {
      node->child->v2(node);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00593120
void Unk00593120Obj::Fn(i32 a, f32 *out) {
  if (Slot1()) {
    FUN_00592f50(a);
    FUN_00592b00(0);
    char *n0 = name;
    out[0] = NuAToF(n0);
    FUN_00592b00(0);
    char *n1 = name;
    out[1] = NuAToF(n1);
  }
}

// FUNCTION: LEGOBATMAN 0x00593180
void Unk00593180Obj::Fn(i32 a, i32 b) {
  if (Slot1()) {
    FUN_00592f50(a);
    FUN_00592b00(b);
  }
}

struct Unk00593260Obj {
  virtual void Slot0();
  virtual bool Slot1();
  void FUN_00592f50(i32 a);
  void FUN_00592eb0(i32 b);
  void Fn(i32 a, i32 b);
};

struct Unk005931e0Obj {
  virtual void Slot0();
  virtual bool Slot1();
  void FUN_00592f50(i32 a);
  void FUN_00592b00(i32 b);
  char pad[0x230];
  const char *text;
  void Fn(i32 a, i32 *out);
};
int NuAToI(const char *s);

// FUNCTION: LEGOBATMAN 0x005931e0
void Unk005931e0Obj::Fn(i32 a, i32 *out) {
  if (Slot1()) {
    FUN_00592f50(a);
    FUN_00592b00(0);
    const char *t = text;
    *out = NuAToI(t);
  }
}

struct Unk00593220Obj {
  virtual void Slot0();
  virtual bool Slot1();
  void FUN_00592f50(i32 a);
  void FUN_00592b00(i32 b);
  char pad[0x230];
  char *text;
  void Fn(i32 a, f32 *out);
};
f32 NuAToF(char *string);

// FUNCTION: LEGOBATMAN 0x00593220
void Unk00593220Obj::Fn(i32 a, f32 *out) {
  if (Slot1()) {
    FUN_00592f50(a);
    FUN_00592b00(0);
    char *t = text;
    *out = NuAToF(t);
  }
}

// FUNCTION: LEGOBATMAN 0x00593260
void Unk00593260Obj::Fn(i32 a, i32 b) {
  if (Slot1()) {
    FUN_00592f50(a);
    FUN_00592eb0(b);
  }
}

struct Unk005931b0Obj {
  virtual void Slot0();
  virtual bool Slot1();
  void FUN_00592f50(i32 a);
  void FUN_00592df0(i32 b, i32 c);
  void Fn(i32 a, i32 b, i32 c);
};

// FUNCTION: LEGOBATMAN 0x005931b0
void Unk005931b0Obj::Fn(i32 a, i32 b, i32 c) {
  if (Slot1()) {
    FUN_00592f50(a);
    FUN_00592df0(b, c);
  }
}

// FUNCTION: LEGOBATMAN 0x00593450
void Unk_00593450(void) {}

// FUNCTION: LEGOBATMAN 0x00593460
void Unk_00593460(void) {}

// FUNCTION: LEGOBATMAN 0x00593470
void Unk_00593470(void) {}
