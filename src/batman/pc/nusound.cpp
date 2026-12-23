// batman/pc/nusound.cpp (anchors 0x00535110 and 0x00535970).
#include "../../nu2api/nucore/numem.h"
#include "../../nu2api/nucore/nustring.h"
#include "../../nu2api/numath/nufloat.h"
#include "../../nu2api/numath/numtx.h"
#include "../../nu2api/numath/nuvec.h"
#include "../../nu2api/numusic/numusic_types.h"
#include "../../nu2api/nusound/nusound_api.h"

// Sound object whose methods live past this file; only the ones called from
// here are declared.
struct UnkNuSoundObj {
  int Unk005398d0();
  int Unk005398f0();
  int Unk00539910();
  int Unk005399c0();
};

// GLOBAL: LEGOBATMAN 0x009e6de0
int g_nuSoundUnk009e6de0;
// GLOBAL: LEGOBATMAN 0x009e6de8
UnkNuSoundObj *g_nuSoundObjs[2];
// GLOBAL: LEGOBATMAN 0x009e6e18
int g_nuSoundUnk009e6e18;
// GLOBAL: LEGOBATMAN 0x0094eabc
extern int g_unk0094eabc;

extern int g_nuSoundUnk009e7b48;

extern void *g_unk009e6e20;
extern char g_unk029f3d20[];

struct UnkNuSoundObjResume {
  void FUN_00539a60();
};

#include <stdio.h>

// FUNCTION: LEGOBATMAN 0x00533c90
int Unk_00533c90(FILE *file, __int64 offset, int origin) {
  if (!file)
    return -1;
  return fseek(file, (long)offset, origin);
}

// FUNCTION: LEGOBATMAN 0x00533cb0
void NuSoundSystemResume(void) {
  if (g_nuSoundInitialised) {
    ((UnkNuSoundObjResume *)g_nuSoundObjs[0])->FUN_00539a60();
    ((UnkNuSoundObjResume *)g_nuSoundObjs[1])->FUN_00539a60();
  }
}

extern int g_unk0094ead0;
struct NuSoundVolVtbl {
  char pad[0x3c];
  void(__stdcall *set_volume)(void *self, int value);
};
struct NuSoundVolIf {
  NuSoundVolVtbl *vt;
};

// GLOBAL: LEGOBATMAN 0x009d6d98
extern float g_nuSoundVolumeTable[0x4000];

// Inlined wherever the table is indexed.
// FUNCTION: LEGOBATMAN 0x00533cd0
float NuSoundVolume(int vol) {
  if (vol > 0x3fff)
    vol = 0;
  return g_nuSoundVolumeTable[vol];
}

// FUNCTION: LEGOBATMAN 0x00533cf0
void NuSoundSetVolumeI(NuSoundVolIf *self, int volume) {
  volume += g_unk0094ead0;
  volume &= (volume > 0) - 1;
  int v = volume;
  if (0) {
  }
  if (v < -10000) {
    v = -10000;
  }
  self->vt->set_volume(self, v);
}

// FUNCTION: LEGOBATMAN 0x00533d20
void NuSoundSetVolumeF(NuSoundVolIf *self, float volume) {
  int w = (int)volume;
  w += g_unk0094ead0;
  w &= (w > 0) - 1;
  int v = w;
  if (v < -10000) {
    v = -10000;
  }
  self->vt->set_volume(self, v);
}

struct Unk_00533d60_s {
  u8 unk_00[0xd14];
  u8 value; // 0xd14
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x00533d60
void Unk_00533d60_s::Set(u8 v) { value = v; }

struct Unk_00533d70_s {
  u8 unk_00[0xd18];
  i32 value; // 0xd18
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00533d70
i32 Unk_00533d70_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00533d80
void Unk_00533d80(void *mtx) { g_unk009e6e20 = mtx; }

// FUNCTION: LEGOBATMAN 0x00533d90
void *FUN_00533d90(void) {
  return g_unk009e6e20 ? g_unk009e6e20 : g_unk029f3d20;
}

struct Unk533e40If {
  virtual long __stdcall QueryInterface(const void *iid, void **out);
  virtual unsigned long __stdcall AddRef();
  virtual unsigned long __stdcall Release();
};
struct Unk533e40Slot {
  Unk533e40If *obj;
  char pad4[0x404 - 4];
  unsigned char flag;
  char pad405[0x40c - 0x405];
};
struct Unk533e40Obj {
  char pad0[0xd0c];
  Unk533e40Slot *slots;
  void FreeSlot(int i);
};
extern char g_unk009e6db4[];
extern void(__stdcall *g_unk02a17938)(void *);
extern void(__stdcall *g_unk02a17934)(void *);

struct Unk539b10Shut {
  void Shutdown();
  void *dtor(unsigned flags);
};
void operator delete(void *);

// FUNCTION: LEGOBATMAN 0x00533da0
void *Unk539b10Shut::dtor(unsigned flags) {
  Shutdown();
  if (flags & 1)
    operator delete(this);
  return this;
}

#include <windows.h>

// GLOBAL: LEGOBATMAN 0x009d6d78
extern CRITICAL_SECTION g_unk009d6d78;
// GLOBAL: LEGOBATMAN 0x009e6df0
extern int g_unk009e6df0;

struct Unk533e00Obj {
  char pad[0xda8];
  Unk533e00Obj();
};

// FUNCTION: LEGOBATMAN 0x00533dc0
static __declspec(noinline) int Unk_00533dc0(int value, int rate) {
  return ((abs(value) * rate) / 4096) * 48 / (rate / 1000);
}
// Keeps Unk_00533dc0 alive and static until its caller is in this file.
int Unk_InlineUser_00533dc0(int value, int rate) {
  return Unk_00533dc0(value, rate);
}

// FUNCTION: LEGOBATMAN 0x00533e00
Unk533e00Obj::Unk533e00Obj() {
  memset(this, 0, 0xda8);
  if (!g_unk009e6df0) {
    InitializeCriticalSection(&g_unk009d6d78);
    g_unk009e6df0 = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x00533e40
void Unk533e40Obj::FreeSlot(int i) {
  g_unk02a17938(g_unk009e6db4);
  if (slots[i].obj) {
    slots[i].obj->Release();
    slots[i].obj = 0;
  }
  slots[i].obj = 0;
  slots[i].flag = 0;
  g_unk02a17934(g_unk009e6db4);
}

#include <string.h>

// DirectSound interfaces, declared by vtable slot (stdcall, self last).
struct NuDSound {
  virtual int __stdcall V0();
  virtual int __stdcall V1();
  virtual int __stdcall V2();
  virtual int __stdcall CreateSoundBuffer(void *desc, void **out, void *outer);
  virtual int __stdcall GetCaps(void *caps);
  virtual int __stdcall V5();
  virtual int __stdcall SetCooperativeLevel(void *hwnd, unsigned level);
  virtual int __stdcall V7();
  virtual int __stdcall GetSpeakerConfig(unsigned *cfg);
};
struct NuDSoundBuffer {
  virtual int __stdcall QueryInterface(const void *iid, void **out);
  virtual int __stdcall V1();
  virtual int __stdcall Release();
  virtual int __stdcall V3();
  virtual int __stdcall V4();
  virtual int __stdcall V5();
  virtual int __stdcall GetVolume(long *volume);
  virtual int __stdcall V7();
  virtual int __stdcall V8();
  virtual int __stdcall GetStatus(unsigned *status);
  virtual int __stdcall V10();
  virtual int __stdcall Lock(unsigned off, unsigned bytes, void **p1,
                             unsigned *b1, void **p2, unsigned *b2,
                             unsigned flags);
  virtual int __stdcall V12();
  virtual int __stdcall V13();
  virtual int __stdcall SetFormat(void *fmt);
  virtual int __stdcall V15();
  virtual int __stdcall V16();
  virtual int __stdcall V17();
  virtual int __stdcall Stop();
  virtual int __stdcall Unlock(void *p1, unsigned b1, void *p2, unsigned b2);
};
struct NuDSound3DListener {
  virtual int __stdcall V0();
  virtual int __stdcall V1();
  virtual int __stdcall V2();
  virtual int __stdcall V3();
  virtual int __stdcall V4();
  virtual int __stdcall V5();
  virtual int __stdcall V6();
  virtual int __stdcall V7();
  virtual int __stdcall V8();
  virtual int __stdcall V9();
  virtual int __stdcall V10();
  virtual int __stdcall V11();
  virtual int __stdcall V12();
  virtual int __stdcall SetOrientation(float fx, float fy, float fz, float tx,
                                       float ty, float tz, unsigned apply);
  virtual int __stdcall SetPosition(float x, float y, float z, unsigned apply);
  virtual int __stdcall SetRolloffFactor(float f, unsigned apply);
  virtual int __stdcall V16();
  virtual int __stdcall CommitDeferredSettings();
};
struct NuSoundBufDesc {
  unsigned size, flags, bytes, reserved;
  void *wfx;
  unsigned guid3d[4];
};
struct NuSoundFormat {
  unsigned short tag, channels;
  unsigned rate, avg;
  unsigned short align, bits, cb;
};
struct Unk53a170Obj {
  Unk53a170Obj(int a, int b);
  char data[0x400];
};
struct Unk535df0If;
extern "C" int __stdcall DirectSoundCreate(void *guid, NuDSound **ds,
                                           void *outer);
// GLOBAL: LEGOBATMAN 0x00ad31c4
extern void *g_hwnd_0ad31c4;
// GLOBAL: LEGOBATMAN 0x009e6e1c
extern Unk535df0If *g_nuSoundUnk009e6e1c;
// GLOBAL: LEGOBATMAN 0x008a6ab4
extern char g_unk008a6ab4[16];

struct Unk533eb0Mgr {
  char pad0[5];
  unsigned char b5;
  unsigned char b6;
  char pad7[0xd18 - 7];
  NuDSound *ds;
  unsigned capsSize;
  char capsRest[0x5c];
  unsigned speaker;
  NuDSoundBuffer *buf;
  NuSoundBufDesc desc;
  void FUN_00533eb0(int a, unsigned char b, unsigned char c);
};

// FUNCTION: LEGOBATMAN 0x00533eb0
void Unk533eb0Mgr::FUN_00533eb0(int a, unsigned char b, unsigned char c) {
  b5 = b;
  b6 = c;
  int hr = 0;
  hr = DirectSoundCreate(0, &ds, 0);
  if (hr >= 0) {
    ds->SetCooperativeLevel(g_hwnd_0ad31c4, 2);
    capsSize = 0x60;
    ds->GetCaps(&capsSize);
    ds->GetSpeakerConfig(&speaker);
    NuSoundBufDesc *p = &desc;
    memset(&p->flags, 0, 0x20);
    desc.size = 0x24;
    desc.bytes = 0;
    desc.wfx = 0;
    desc.flags = 0x11;
    ds->CreateSoundBuffer(&desc, (void **)&buf, 0);
    if (buf) {
      NuSoundFormat fmt;
      fmt.tag = 1;
      fmt.channels = 2;
      fmt.bits = 0x10;
      fmt.rate = 0xac44;
      fmt.align = 4;
      fmt.avg = 0x2b110;
      fmt.cb = 0;
      buf->SetFormat(&fmt);
    }
    buf->QueryInterface(g_unk008a6ab4, (void **)&g_nuSoundUnk009e6e1c);
    NuDSound3DListener *&l = (NuDSound3DListener *&)g_nuSoundUnk009e6e1c;
    if (l) {
      l->SetPosition(0.0f, 0.0f, 0.0f, 1);
      l->SetOrientation(0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1);
      l->SetRolloffFactor(0.0f, 1);
      l->CommitDeferredSettings();
    }
    memset((char *)this + 0xc, 0, 0xd00);
    g_nuSoundObjs[0] =
        (UnkNuSoundObj *)new Unk53a170Obj(g_nuSoundUnk009e7b48, 6);
    g_nuSoundObjs[1] =
        (UnkNuSoundObj *)new Unk53a170Obj(g_nuSoundUnk009e7b48, 6);
  }
}

#include <stdlib.h>

struct Unk534bd0Vtbl {
  char pad0[0x44];
  void(__stdcall *setVol)(void *, int);
};
struct Unk534bd0Obj {
  Unk534bd0Vtbl *vt;
};
struct Unk534bd0Ent {
  char pad0[0xc];
  Unk534bd0Obj *obj;
  char pad10[0xc];
  int slot;
  char pad20[0x14];
};
struct Unk534bd0Slot {
  char pad0[0x408];
  int rate;
};
struct Unk534bd0Mgr {
  Unk534bd0Ent ents[1];
  char padx[0xd0c - 0x34];
  Unk534bd0Slot *slots;
  void FUN_00534bd0(int i, int v);
};

struct Unk5340f0Slot {
  char pad0[4];
  char name[0x400];
  unsigned char flag;
  char pad405[0x40c - 0x405];
};
struct Unk5340f0Obj {
  char pad0[0xd0c];
  Unk5340f0Slot *slots;
  void FUN_005340f0(const char *name, int i);
};
extern char *g_unk0094eaa0;

// FUNCTION: LEGOBATMAN 0x005340f0
void Unk5340f0Obj::FUN_005340f0(const char *name, int i) {
  slots[i].flag = 1;
  NuStrCpy(slots[i].name, name);
  NuStrLwr(slots[i].name, slots[i].name);
  int len = NuStrLen(name);
  if (len > 2) {
    if (slots[i].name[len - 1] == 'l' && slots[i].name[len - 2] == '_') {
      slots[i].name[len - 2] = 0;
    }
  }
  NuStrCat(slots[i].name, g_unk0094eaa0);
}

#include <stdio.h>
#include <windows.h>

struct nudathdr_s;
// WavReader (src/batman/unk_0053a4b0.cpp): only the members used here.
#pragma pack(push, 4)
class WavReader {
public:
  WavReader();
  virtual ~WavReader();
  virtual HRESULT Open(nudathdr_s *hdr, char *name, WAVEFORMATEX *wfx);
  virtual HRESULT Close();
  virtual void *GetFormat();
  virtual unsigned GetSize();
  virtual HRESULT ResetFile();
  virtual HRESULT Read(unsigned char *buf, unsigned size, unsigned *read);
  unsigned data[15];
};
#pragma pack(pop)

struct Unk534180Slot {
  NuDSoundBuffer *buffer;
  char name[0x400];
  unsigned char valid;
  unsigned char failed;
  unsigned frequency;
};
struct Unk534180Obj {
  char pad0[0xd0c];
  Unk534180Slot *slots;
  char pad0d10[0xd18 - 0xd10];
  NuDSound *factory;
  int FUN_00534180(char *name, int index);
};
struct Unk534180Guid {
  unsigned long a;
  unsigned short b, c;
  unsigned char d[8];
};
struct Unk534180Desc {
  unsigned size, flags, bytes, reserved;
  void *wfx;
  Unk534180Guid guid;
};
// GLOBAL: LEGOBATMAN 0x0094eae0
extern int g_unk0094eae0;
// GLOBAL: LEGOBATMAN 0x009e6de4
extern int g_nuSoundUnk009e6de4;
// GLOBAL: LEGOBATMAN 0x0090ac54
extern Unk534180Guid g_unk0090ac54;
extern "C" void NuFileGetAppDirectory(char *dest);
void Unk_00533c40(void);
void Unk_00533c60(void);

// STUB: LEGOBATMAN 0x00534180
int Unk534180Obj::FUN_00534180(char *name, int index) {
  WavReader reader;
  WAVEFORMATEX format;
  Unk534180Desc desc;
  void *first;
  void *second;
  unsigned first_bytes;
  unsigned second_bytes;
  unsigned read_bytes;
  char path[0x104];
  char directory[0x104];
  if (g_unk0094eae0 == 0) {
    return -1;
  }
  if (index > g_nuSoundUnk009e6de4) {
    Unk_00533c40();
  }
  if (factory != 0) {
    if (g_nuSoundUnk009e6e18 != 0) {
      sprintf(path, "%s", name);
    } else {
      NuFileGetAppDirectory(directory);
      sprintf(path, "%s%s", directory, name);
    }
    if (reader.Open((nudathdr_s *)g_nuSoundUnk009e6e18, path, &format) >= 0) {
      memset(&desc, 0, sizeof(desc));
      desc.size = sizeof(desc);
      desc.flags = 0xb8;
      desc.guid = g_unk0090ac54;
      desc.bytes = reader.GetSize();
      desc.wfx = &format;
      if (desc.bytes > 0x0fffffff) {
        ((void (*)(char *, int))Unk_00533c40)(path, 0x0fffffff);
      }
      if (desc.bytes < 4) {
        ((void (*)(char *, int))Unk_00533c40)(path, 4);
      }
      slots[index].frequency = format.nSamplesPerSec;
      int result =
          factory->CreateSoundBuffer(&desc, (void **)&slots[index].buffer, 0);
      if (result < 0) {
        ((void (*)(char *))Unk_00533c60)(path);
        reader.Close();
        slots[index].failed = 1;
        return 0;
      }
      result = slots[index].buffer->Lock(0, desc.bytes, &first, &first_bytes,
                                         &second, &second_bytes, 0);
      if (result < 0) {
        ((void (*)(char *))Unk_00533c60)(path);
        reader.Close();
        slots[index].failed = 1;
        return 0;
      }
      result = reader.Read((unsigned char *)first, first_bytes, &read_bytes);
      if (result < 0 || read_bytes != desc.bytes) {
        ((void (*)(char *))Unk_00533c60)(path);
        slots[index].failed = 1;
      }
      slots[index].buffer->Unlock(first, first_bytes, second, second_bytes);
      reader.Close();
      slots[index].valid = 1;
      return 1;
    }
  }
  slots[index].failed = 1;
  return 0;
}

// GLOBAL: LEGOBATMAN 0x0094eaa4
extern char *g_unk0094eaa4;

struct Unk534510Obj : Unk534180Obj {
  int FUN_00534510(char *name, int index);
};

// FUNCTION: LEGOBATMAN 0x00534510
int Unk534510Obj::FUN_00534510(char *name, int index) {
  if (NuStrICmp(".wav", g_unk0094eaa4) == 0)
    return FUN_00534180(name, index);
  ((void (*)(char *))Unk_00533c40)(g_unk0094eaa4);
}

struct Unk534560Slot {
  NuDSoundBuffer *buf;
  char pad4[0x404 - 4];
  unsigned char unk_404;
  unsigned char unk_405;
  char pad406[0x40c - 0x406];
};
struct Unk534560Play {
  virtual int __stdcall V0();
  virtual int __stdcall V1();
  virtual int __stdcall V2();
  virtual int __stdcall V3();
  virtual int __stdcall V4();
  virtual int __stdcall V5();
  virtual int __stdcall V6();
  virtual int __stdcall V7();
  virtual int __stdcall V8();
  virtual int __stdcall V9();
  virtual int __stdcall V10();
  virtual int __stdcall V11();
  virtual int __stdcall Play(unsigned reserved, unsigned priority,
                             unsigned flags);
};
struct Unk534560Obj {
  char pad0[0xd0c];
  Unk534560Slot *slots;
  void FUN_00534560(int i, bool loop);
  unsigned char FUN_005345a0(int i);
  unsigned char FUN_005345d0(int i);
};

// FUNCTION: LEGOBATMAN 0x00534560
void Unk534560Obj::FUN_00534560(int i, bool loop) {
  unsigned flags = 0;
  if (loop)
    flags = 1;
  ((Unk534560Play *)slots[i].buf)->Play(0, 0, flags);
}

// FUNCTION: LEGOBATMAN 0x005345a0
unsigned char Unk534560Obj::FUN_005345a0(int i) {
  if (slots) {
    return slots[i].unk_404;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005345d0
unsigned char Unk534560Obj::FUN_005345d0(int i) {
  if (slots) {
    return slots[i].unk_405;
  }
  return 0;
}

struct Unk534ac0If;
struct Unk534ac0Vt {
  int(__stdcall *query)(void *, const void *, Unk534ac0If **);
  char pad4[0x40 - 4];
  void(__stdcall *f40)(Unk534ac0If *, float, int);
  void(__stdcall *f44)(Unk534ac0If *, float, int);
  void(__stdcall *f48)(Unk534ac0If *, int, int);
  void(__stdcall *f4c)(Unk534ac0If *, float, float, float, int);
};
struct Unk534ac0If {
  Unk534ac0Vt *vt;
};
struct Unk534ac0Ent {
  Unk534ac0If *obj;
  Unk534ac0If *obj3d;
};
struct Unk534ac0Mgr {
  char pad0[0xc];
  Unk534ac0Ent ents[1];
  void FUN_00534ac0(int i, float *pos, int flag);
};
extern const char g_unk008a6aa4[];
extern const float g_unk00851344;

struct Unk5346b0If;
struct Unk5346b0Vt {
  char pad0[0x14];
  int(__stdcall *f14)(Unk5346b0If *, Unk533e40If *, void *);
};
struct Unk5346b0If {
  Unk5346b0Vt *vt;
};
struct Unk5346b0Ent {
  Unk533e40If *obj;
  char pad4[4];
  void *slot;
  char padc[4];
  int arg;
  char pad14[0x34 - 0x14];
};
struct Unk5346b0Obj {
  char pad0[0xc];
  Unk5346b0Ent ents[64];
  Unk533e40Slot *slots;
  int count;
  char pad_d14[4];
  Unk5346b0If *dev;
  int FUN_005346b0(int i, int flag);
};
extern int g_unk0094d3a0;
void Unk_00533c60(void);

inline unsigned char Unk5346b0Flag(Unk533e40Slot *s, int i) {
  if (s != 0) {
    return s[i].flag;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005346b0
int Unk5346b0Obj::FUN_005346b0(int i, int flag) {
  int lo;
  int hi;
  int j;
  int hr;
  Unk533e40If *o;
  if (dev == 0) {
    return -1;
  }
  if (g_unk0094d3a0 == 0) {
    return -1;
  }
  if (Unk5346b0Flag(slots, i) == 0) {
    return -1;
  }
  if (flag != 0) {
    lo = 0x20;
    hi = lo + 0x20;
  } else {
    lo = 0;
    hi = 0x20;
  }
  for (j = lo; j < hi; j++) {
    if (ents[j].obj == 0) {
      hr = 0x80004005;
      g_unk02a17938(g_unk009e6db4);
      o = slots[i].obj;
      if (o != 0) {
        hr = dev->vt->f14(dev, o, &ents[j]);
      }
      g_unk02a17934(g_unk009e6db4);
      if (hr >= 0) {
        ents[j].arg = i;
        ents[j].slot = &slots[i];
        count++;
        return j;
      }
      Unk_00533c60();
      return -1;
    }
  }
  return -1;
}

struct Unk534980Ent {
  char pad0[0x10];
  int k;
  int arg;
  char pad18;
  char flag;
  char pad1a[0x34 - 0x1a];
};
struct Unk534980Obj : Unk5346b0Obj {
  bool FUN_00534980(int a, int b, int *out);
};

struct Unk5348d0Vt {
  char pad0[8];
  void(__stdcall *rel)(void *);
  char pad0c[0x48 - 0xc];
  void(__stdcall *stop)(void *);
};
struct Unk5348d0Iface {
  Unk5348d0Vt *vt;
};
struct Unk5348d0Ent {
  Unk5348d0Iface *a;
  Unk5348d0Iface *b;
  char pad8[0x34 - 8];
};
struct Unk5348d0Obj {
  char pad0[0xc];
  Unk5348d0Ent ents[1];
  char pad40[0xd10 - 0x40];
  int count;
  void FUN_005348d0(int i);
};

struct Unk5347c0Vt {
  char pad0[0x24];
  int(__stdcall *getstatus)(void *, unsigned *);
  char pad28[8];
  int(__stdcall *play)(void *, int, int, int);
  char pad34[8];
  int(__stdcall *setvol)(void *, int);
  char pad40[4];
  int(__stdcall *setfreq)(void *, int);
};
struct Unk5347c0If {
  Unk5347c0Vt *vt;
};
struct Unk5347c0Ent {
  char pad0[0xc];
  Unk5347c0If *obj;
  char pad10[8];
  int f18;
  int slot;
  char pad20[0x14];
};
struct Unk5347c0Obj {
  Unk5347c0Ent ents[1];
  char pad34[0xd0c - 0x34];
  char *tab;
  void FUN_005347c0(int i, char b, float f, int v);
};
int FUN_0073c990(float v);
void Unk_00533c40(void);

// FUNCTION: LEGOBATMAN 0x005347c0
void Unk5347c0Obj::FUN_005347c0(int i, char b, float f, int v) {
  Unk5347c0If *o = ents[i].obj;
  if (o == 0) {
    return;
  }
  Unk5347c0Ent *e = &ents[i];
  e->f18 = 0;
  if (b) {
    e->f18 = 1;
  }
  int a = (int)f + g_unk0094ead0;
  a &= (a > 0) - 1;
  if (a < -10000) {
    a = -10000;
  }
  int hr = o->vt->setvol(o, a);
  if (hr < 0) {
    ((void (*)(int))Unk_00533c60)(hr);
  }
  *(int *)((char *)e + 0x3c) = v;
  int sv = *(int *)(tab + e->slot * 0x40c + 0x408);
  int av = abs(abs(v));
  int r = (av * sv / 4096 * 48) / (sv / 1000);
  o = e->obj;
  o->vt->setfreq(o, r);
  unsigned st;
  o = e->obj;
  o->vt->getstatus(o, &st);
  if (!(st & 1)) {
    o = e->obj;
    o->vt->play(o, 0, 0, e->f18);
    return;
  }
  Unk_00533c40();
}

// FUNCTION: LEGOBATMAN 0x005348d0
void Unk5348d0Obj::FUN_005348d0(int i) {
  Unk5348d0Iface **pa = &ents[i].a;
  if (*pa) {
    if (ents[i].b) {
      ents[i].b->vt->rel(ents[i].b);
    }
    (*pa)->vt->stop(*pa);
    (*pa)->vt->rel(*pa);
    *pa = 0;
    ents[i].b = 0;
    count--;
  }
  memset(pa, 0, 0x34);
}

// The voices, entries of 0x34 bytes, start 0x20 bytes into the manager.
struct Unk534940Voice {
  int f0;
  char f4;
  char pad5[3];
  float f8;
  float fc;
  int f10;
  int f14;
  int f18;
  char pad1c[0x34 - 0x1c];
};
struct Unk534940Obj {
  char pad0[0x20];
  Unk534940Voice voices[64];
  void FUN_00534940(int i, int a, int unused, float b, float c, int d);
};
// Static: no store through an entry pointer can change them, so VC8 loads them
// early.
// GLOBAL: LEGOBATMAN 0x009e6e00
static int g_unk009e6e00;
// GLOBAL: LEGOBATMAN 0x0094ead8
static int g_unk0094ead8 = 133;

// FUNCTION: LEGOBATMAN 0x00534940
void Unk534940Obj::FUN_00534940(int i, int a, int unused, float b, float c,
                                int d) {
  voices[i].f8 = b;
  voices[i].fc = c;
  voices[i].f0 = a;
  voices[i].f4 = 1;
  voices[i].f10 = d;
  voices[i].f14 = g_unk009e6e00;
  voices[i].f18 = g_unk0094ead8;
}

// FUNCTION: LEGOBATMAN 0x00534980
bool Unk534980Obj::FUN_00534980(int a, int b, int *out) {
  if (g_unk0094d3a0 == 0) {
    *out = -1;
    return false;
  }
  for (int j = 0; j < 64; j++) {
    Unk534980Ent *e = (Unk534980Ent *)((char *)this + 0xc) + j;
    if (e->k == b && e->arg == a && e->flag == 0) {
      *out = j;
      return true;
    }
  }
  *out = FUN_005346b0(b, 1);
  return false;
}

extern float g_unk0094eaa8;
extern float g_unk0094eaac;
void NuVecInvMtxTransform(NUVEC *out, NUVEC *v, NUMTX *m);
extern "C" f32 NuVecMagSqr(nuvec_s *v);
// FUNCTION: LEGOBATMAN 0x005349f0
static int FUN_005349f0(NUVEC *out, NUVEC *v, int n) {
  NUMTX *m = (NUMTX *)g_unk009e6e20;
  if (!m) {
    m = (NUMTX *)g_unk029f3d20;
    g_unk009e6e20 = (void *)m;
  }
  g_unk0094eaa8 =
      g_unk0094eaa8 <= g_unk0094eaac ? g_unk0094eaac : g_unk0094eaa8;
  NuVecInvMtxTransform(out, v, m);
  float d = NuVecMagSqr(out);
  if (d > g_unk0094eaa8 * g_unk0094eaa8) {
    return 0;
  }
  d = NuFsqrt(d);
  if (d > g_unk0094eaac) {
    d = (g_unk0094eaa8 - d) / (g_unk0094eaa8 - g_unk0094eaac);
  } else {
    d = 1.0f;
  }
  return (int)((float)n * d);
}

// FUNCTION: LEGOBATMAN 0x00534ac0
void Unk534ac0Mgr::FUN_00534ac0(int i, float *pos, int flag) {
  Unk534ac0Ent *e = (Unk534ac0Ent *)((char *)&ents[0] + i * 0x34);
  int imm = (flag == 0);
  if (e->obj3d == 0) {
    if (e->obj->vt->query(e->obj, g_unk008a6aa4, &e->obj3d) < 0) {
      return;
    }
    e->obj3d->vt->f40(e->obj3d, g_unk00851344, imm);
    e->obj3d->vt->f44(e->obj3d, g_unk00851344, imm);
    e->obj3d->vt->f48(e->obj3d, 1, imm);
  }
  e->obj3d->vt->f4c(e->obj3d, pos[0], pos[1], pos[2], imm);
}

struct Unk534600Ent {
  Unk533e40If *obj;
  char pad4[0x34 - 4];
};
struct Unk534600Obj {
  int field0;
  char pad4[8];
  Unk534600Ent ents[64];
  Unk533e40Slot *slots;
  int field_d10;
  void FUN_00534600();
};
extern char g_unk009e6d98[];
extern int g_unk009e6de4;

// FUNCTION: LEGOBATMAN 0x00534600
void Unk534600Obj::FUN_00534600() {
  int i;
  g_unk02a17938(g_unk009e6d98);
  for (i = 0; i < 64; i++) {
    if (ents[i].obj != 0) {
      ents[i].obj->Release();
      ents[i].obj = 0;
    }
  }
  for (i = 0; i < g_unk009e6de4; i++) {
    if (slots[i].obj) {
      slots[i].obj->Release();
      slots[i].obj = 0;
    }
    slots[i].flag = 0;
    *(&slots[i].flag + 1) = 0;
  }
  field_d10 = 0;
  field0 = 0;
  g_unk02a17934(g_unk009e6d98);
}

extern float g_nuSoundVolumeTable[0x4000];
struct Unk534b60Vt {
  char pad[0x3c];
  int(__stdcall *set_volume)(void *self, int value);
};
struct Unk534b60If {
  Unk534b60Vt *vt;
};
struct Unk534b60Ent {
  char pad0[0xc];
  Unk534b60If *obj;
  char pad1[0x30 - 0x10];
  int vol;
};
struct Unk534b60Mgr {
  void FUN_00534b60(int i, int v);
};

// FUNCTION: LEGOBATMAN 0x00534b60
void Unk534b60Mgr::FUN_00534b60(int i, int v) {
  Unk534b60Ent *e = (Unk534b60Ent *)((char *)this + i * 0x34);
  Unk534b60If *o = e->obj;
  e->vol = v;
  if (o) {
    int idx = v;
    if (idx > 0x3fff)
      idx = 0;
    int w = (int)g_nuSoundVolumeTable[idx];
    w += g_unk0094ead0;
    w &= (w > 0) - 1;
    if (w < -10000)
      w = -10000;
    int r = o->vt->set_volume(o, w);
    if (r < 0)
      ((void (*)(int))Unk_00533c60)(r);
  }
}

// FUNCTION: LEGOBATMAN 0x00534bd0
void Unk534bd0Mgr::FUN_00534bd0(int i, int v) {
  Unk534bd0Ent *e;
  if (ents[i].obj) {
    e = &ents[i];
    int &val = *(int *)((char *)e + 0x3c);
    if (v < 0 && val < 0)
      return;
    if (val != v) {
      val = v;
      int r = slots[e->slot].rate;
      int a = abs(abs(v));
      e->obj->vt->setVol(e->obj, ((a * r) / 4096) * 48 / (r / 1000));
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00534c60
int NuSoundGetUnk009e7b48(void) { return g_nuSoundUnk009e7b48; }

extern unsigned char g_unk009e7b44;
// FUNCTION: LEGOBATMAN 0x00534c70
int FUN_00534c70(int v) {
  int old = g_unk009e7b44;
  g_unk009e7b44 = v != 0;
  return old;
}

#include <windows.h>
struct UnkNuSoundInitParam {
  unsigned int *mem;
  unsigned int limit;
  int pad8;
  int f0c;
  int count;
};
struct UnkNuSoundChannel;
extern UnkNuSoundChannel *g_nuSoundChannels;
extern int g_nuSoundUnk009e6de4;
extern HANDLE g_nuSoundThreadEvent;
extern int g_nuSoundThreadRunning;

// The sound error report (0x00533c60), as in saga-pc: its print is compiled out
// and what is left emits nothing but keeps every call.
static void PCSoundFailure(...) {
  int length;
  int *out = &length;
  *out = 0;
}
void FUN_00534c90(int a, int b, int c);
DWORD WINAPI FUN_00534e00(LPVOID p);

// STUB: LEGOBATMAN 0x00534ff0
int NuSoundInitPS(UnkNuSoundInitParam *p) {
  g_nuSoundChannels = (UnkNuSoundChannel *)((*p->mem + 3) & ~3);
  *p->mem = (*p->mem + 3) & ~3;
  *p->mem += p->count * 0x40c;
  if (*p->mem > p->limit)
    Unk_00533c40();
  memset(g_nuSoundChannels, 0, p->count * 0x40c);
  g_nuSoundUnk009e6de4 = p->count;
  if (p->f0c)
    FUN_00534c90(p->f0c, 0, 0);
  InitializeCriticalSection((CRITICAL_SECTION *)g_unk009e6db4);
  InitializeCriticalSection((CRITICAL_SECTION *)g_unk009e6d98);
  g_nuSoundThreadEvent = CreateEventA(0, 0, 0, "SpotManager Event");
  if (g_nuSoundThreadEvent) {
    g_nuSoundThreadRunning = (int)CreateThread(0, 0, FUN_00534e00, 0, 4, 0);
    if (!g_nuSoundThreadRunning) {
      Unk_00533c60();
      CloseHandle(g_nuSoundThreadEvent);
      g_nuSoundThreadEvent = 0;
    }
    SetThreadPriority((HANDLE)g_nuSoundThreadRunning, -2);
    ResumeThread((HANDLE)g_nuSoundThreadRunning);
  } else {
    Unk_00533c60();
  }
  g_nuSoundInitialised = 1;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00535660
int NuSoundUnk00535660(int which) {
  if (which)
    which = 1;
  return g_nuSoundObjs[which]->Unk005398d0();
}

// FUNCTION: LEGOBATMAN 0x00535680
int NuSoundUnk00535680(int which) {
  if (which)
    which = 1;
  return g_nuSoundObjs[which]->Unk00539910();
}

// FUNCTION: LEGOBATMAN 0x005356a0
int NuSoundUnk005356a0(int which) {
  if (which)
    which = 1;
  return g_nuSoundObjs[which]->Unk005398f0();
}

// FUNCTION: LEGOBATMAN 0x00535710
void Unk_00535710(void) {}

// FUNCTION: LEGOBATMAN 0x00535720
int NuSoundGetStateUnk(int which) {
  if (which)
    which = 1;
  return g_nuSoundObjs[which]->Unk005399c0();
}

// Both calls are NuSoundGetStateUnk inlined.
// FUNCTION: LEGOBATMAN 0x00535740
int NuSoundUnk00535740(int flag) {
  if (flag == 0)
    return NuSoundGetStateUnk(g_nuSoundUnk009e6de0);
  return NuSoundGetStateUnk(g_unk0094eabc);
}

// FUNCTION: LEGOBATMAN 0x00535860
i32 Unk_00535860(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00535870
i32 Unk_00535870(void) {
  Unk_00533c40();
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00535880
void Unk_00535880(void) {}

// FUNCTION: LEGOBATMAN 0x00535890
i32 Unk_00535890(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x005358a0
i32 Unk_005358a0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x005358b0
i32 Unk_005358b0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x005358c0
i32 Unk_005358c0(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x005358d0
i32 Unk_005358d0(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x005358e0
void Unk_005358e0(void) {}

// FUNCTION: LEGOBATMAN 0x005358f0
void Unk_005358f0(void) {}

// FUNCTION: LEGOBATMAN 0x00535900
i32 Unk_00535900(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00535910
i32 Unk_00535910(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00535920
i32 Unk_00535920(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00535930
void NuSoundSetUnk009e6e18(int value) { g_nuSoundUnk009e6e18 = value; }

// 0x40c-byte per-channel records; only the bytes at +0x404/+0x405 are known.
struct UnkNuSoundChannel {
  unsigned char pad[0x404];
  unsigned char active;
  unsigned char busy;
  unsigned char pad2[0x40c - 0x406];
};

// Methods live past this file; thiscall on the global object below.
struct UnkNuSoundMgr {
  int Unk005346b0(int chan, int zero);
  void Unk005347c0(int handle, int zero, float value, int zero2);
};
struct UnkNuSoundObjVol {
  void Unk00539930(int value);
};

// GLOBAL: LEGOBATMAN 0x009e7b3c
UnkNuSoundChannel *g_nuSoundChannels;
// GLOBAL: LEGOBATMAN 0x0094eae4
extern int g_nuSoundVolumeScale;
// GLOBAL: LEGOBATMAN 0x009e6e30
UnkNuSoundMgr g_nuSoundMgr;
// GLOBAL: LEGOBATMAN 0x0094eacc
extern int g_unk0094eacc;

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

// FUNCTION: LEGOBATMAN 0x005351e0
void NuSoundUnk005351e0(float volume) {
  volume = MAX(0.0f, MIN(1.0f, volume));
  g_nuSoundVolumeScale = (int)(volume * 16384.0);
}

// STUB: LEGOBATMAN 0x00535270
static __declspec(noinline) void NuSoundUnk00535270(int *a, int *b) {
  int scale = g_nuSoundVolumeScale;
  if (scale != 0x4000) {
    if (a)
      *a = *a * scale >> 15;
    if (b)
      *b = *b * scale >> 15;
  }
}

// Keeps NuSoundUnk00535270 alive and static until its caller is in this file.
void Unk_InlineUser_00535270(int x, int y, int *out) {
  int a = x;
  int b = y;
  NuSoundUnk00535270(&a, &b);
  out[0] = a;
  out[1] = b;
}

// Only the first two parameters are used; the rest match the callers.
// FUNCTION: LEGOBATMAN 0x005352a0
void NuSoundUnk005352a0(int chan, int vol, int p3, int p4, float p5, int p6,
                        float p7, float p8, int p9) {
  if (g_nuSoundChannels && g_nuSoundChannels[chan].active) {
    if (g_nuSoundVolumeScale != 0x4000)
      vol = g_nuSoundVolumeScale * vol >> 15;
    int handle = g_nuSoundMgr.Unk005346b0(chan, 0);
    if (handle > -1)
      g_nuSoundMgr.Unk005347c0(handle, 0, NuSoundVolume(vol), 0);
  }
}

void NuSoundUnk00535360(int, int, int, int, int, float, int, float, float, int);

// FUNCTION: LEGOBATMAN 0x00535320
void NuSoundUnk00535320(int p1, int p2, int p3, int p4, float p5, int p6,
                        float p7, float p8) {
  NuSoundUnk005352a0(p1, p2, p3, p4, p5, p6, p7, p8, 0);
}

// FUNCTION: LEGOBATMAN 0x00535470
void NuSoundUnk00535470(int p1, int p2, int p3, int p4, int p5, float p6,
                        int p7, float p8, float p9) {
  NuSoundUnk00535360(p1, p2, p3, p4, p5, p6, p7, p8, p9, 0);
}

// FUNCTION: LEGOBATMAN 0x005356c0
void NuSoundUnk005356c0(int which, int vol) {
  if (which)
    which = 1;
  int value = (int)NuSoundVolume(vol) + g_unk0094eacc;
  if (value < -10000)
    value = -10000;
  ((UnkNuSoundObjVol *)g_nuSoundObjs[which])->Unk00539930(value);
}

void *Unk006e1d50(int size, const char *file, int line);
void Unk00533c40();

// GLOBAL: LEGOBATMAN 0x009e6dd0
int g_nuSoundUnk009e6dd0;
// GLOBAL: LEGOBATMAN 0x009e6dd8
int g_nuSoundUnk009e6dd8;
// GLOBAL: LEGOBATMAN 0x009e6ddc
void *g_nuSoundUnk009e6ddc;

// FUNCTION: LEGOBATMAN 0x00535940
void Unk_00535940(void) {}

// FUNCTION: LEGOBATMAN 0x00535950
void Unk_00535950(void) {}

// FUNCTION: LEGOBATMAN 0x00535960
void Unk_00535960(void) {}

// FUNCTION: LEGOBATMAN 0x00535970
void NuSoundUnk00535970(int value, int count) {
  if (g_nuSoundUnk009e6dd8 != count) {
    if (g_nuSoundUnk009e6ddc)
      Unk00533c40();
    g_nuSoundUnk009e6ddc = Unk006e1d50(count * 2, ".\\pc\\nusound.cpp", 0x8c4);
    memset(g_nuSoundUnk009e6ddc, 0, count * 2);
  }
  g_nuSoundUnk009e6dd8 = count;
  g_nuSoundUnk009e6dd0 = value;
}

struct UnkNuSoundObjPlay {
  int Unk005398d0();
  void Unk00539860(void *channelData, float value);
  void Unk005398b0(unsigned int flags);
};

struct UnkNuSoundRequest {
  unsigned char pad[8];
  int which;
  int chan;
  int unk10;
  unsigned char pad2[0x1c - 0x14];
  int unk1c;
  float unk20;
};

struct Unk009e6db0Record {
  unsigned char pad[8];
  int unk8;
  unsigned char pad2[0x1c - 0xc];
};

// GLOBAL: LEGOBATMAN 0x0094eab8
extern int g_unk0094eab8;
// GLOBAL: LEGOBATMAN 0x0094eac0
extern int g_unk0094eac0;
// GLOBAL: LEGOBATMAN 0x009e6db0
static Unk009e6db0Record *g_nuSoundUnk009e6db0;

// FUNCTION: LEGOBATMAN 0x00535780
void NuSoundUnk00535780(UnkNuSoundRequest *req) {
  int a, b;
  if (req->which) {
    a = g_unk0094eabc;
    b = g_unk0094eac0;
  } else {
    a = g_nuSoundUnk009e6de0;
    b = g_unk0094eab8;
  }
  if (req->unk10 == -1)
    req->unk10 = req->chan + 1;
  if (a != -1 && b != -1) {
    unsigned int flags = 0;
    if (req->unk1c == 0)
      flags = 2;
    if (g_nuSoundUnk009e6db0 && g_nuSoundUnk009e6db0[req->chan].unk8 == 0)
      flags |= 1;
    ((UnkNuSoundObjPlay *)g_nuSoundObjs[req->which])->Unk005398d0();
    ((UnkNuSoundObjPlay *)g_nuSoundObjs[req->which])
        ->Unk00539860(&g_nuSoundChannels[req->chan].pad[4], req->unk20);
    ((UnkNuSoundObjPlay *)g_nuSoundObjs[req->which])->Unk005398b0(flags);
  }
}

#include <windows.h>

void Unk006e2090(void *ptr, const char *file, int line);
struct UnkNuSoundObjDtor {
  ~UnkNuSoundObjDtor();
};

// GLOBAL: LEGOBATMAN 0x009d6d94
extern int g_nuSoundInitialised;
// GLOBAL: LEGOBATMAN 0x009e6e0c
HANDLE g_nuSoundThreadEvent;
// GLOBAL: LEGOBATMAN 0x009e6e10
int g_nuSoundThreadRunning;
// GLOBAL: LEGOBATMAN 0x009e6e14
volatile unsigned char g_nuSoundThreadQuit;

// FUNCTION: LEGOBATMAN 0x00535110
void NuSoundShutdown() {
  if (g_nuSoundInitialised) {
    if (g_nuSoundObjs[1])
      delete (UnkNuSoundObjDtor *)g_nuSoundObjs[1];
    if (g_nuSoundObjs[0])
      delete (UnkNuSoundObjDtor *)g_nuSoundObjs[0];
    g_nuSoundObjs[1] = 0;
    g_nuSoundObjs[0] = 0;
    if (g_nuSoundThreadEvent && g_nuSoundThreadRunning) {
      g_nuSoundThreadQuit = 1;
      SetEvent(g_nuSoundThreadEvent);
      while (g_nuSoundThreadRunning)
        Sleep(10);
      DeleteObject(g_nuSoundThreadEvent);
      g_nuSoundThreadEvent = 0;
      g_nuSoundThreadRunning = 0;
    }
    if (g_nuSoundUnk009e6ddc)
      Unk006e2090(g_nuSoundUnk009e6ddc, ".\\pc\\nusound.cpp", 0x72f);
    g_nuSoundUnk009e6ddc = 0;
    g_nuSoundInitialised = 0;
  }
}

struct UnkNuSoundMgr2 {
  int Unk005346b0(int chan, int zero);
  void Unk005347c0(int handle, int zero, float value, int p);
  void Unk00534ac0(int handle, void *local, int flag);
};

// GLOBAL: LEGOBATMAN 0x009e7bd8
extern float g_nuSoundListenerPos[3];
// GLOBAL: LEGOBATMAN 0x009e7be4
extern float g_nuSoundUnk009e7be4[9];
// GLOBAL: LEGOBATMAN 0x009e6df4
extern int g_nuSoundUnk009e6df4;

// FUNCTION: LEGOBATMAN 0x00535360
void NuSoundUnk00535360(const float *pos, int chan, int vol, int p4, int p5,
                        float p6, int p7, float p8, float p9, int p10) {
  NUVEC local;
  if (g_nuSoundChannels && g_nuSoundChannels[chan].active &&
      (pos < g_nuSoundUnk009e7be4 || pos > g_nuSoundUnk009e7be4 + 9 ||
       pos[0] != g_nuSoundListenerPos[0] || pos[1] != g_nuSoundListenerPos[1] ||
       pos[2] != g_nuSoundListenerPos[2])) {
    if (g_nuSoundVolumeScale != 0x4000)
      vol = g_nuSoundVolumeScale * vol >> 15;
    int v = FUN_005349f0(&local, (NUVEC *)pos, vol);
    if (v) {
      int handle = ((UnkNuSoundMgr2 *)&g_nuSoundMgr)->Unk005346b0(chan, 0);
      if (handle > -1) {
        ((UnkNuSoundMgr2 *)&g_nuSoundMgr)->Unk00534ac0(handle, &local, 1);
        ((UnkNuSoundMgr2 *)&g_nuSoundMgr)
            ->Unk005347c0(handle, 0, NuSoundVolume(v), p5);
        g_nuSoundUnk009e6df4++;
      }
    }
  }
}

struct Unk5ctlEnt {
  const float *pos;
  bool active;
  char pad5[3];
  float f8;
  float fc;
  int vol;
  int f14;
  int f18;
  char pad1c[0x34 - 0x1c];
};
// GLOBAL: LEGOBATMAN 0x009e6e50
extern Unk5ctlEnt g_unk009e6e50[];
extern int g_unk009e6e00;
extern int g_unk009e6df8;
extern int g_unk009e6dfc;
extern int g_unk0094ead8;

static inline unsigned char Unk_00534e00Active(int i) {
  if (g_nuSoundChannels != 0)
    return g_nuSoundChannels[i].active;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005354c0
void NuSoundPlay3dLoopSfx(const float *pos, int chan, int vol, int p4, int p5,
                          float p6, int p7, float p8, float p9) {
  NUVEC local;
  int scaled_volume;
  int v;
  int table_index;
  int h;
  bool r;
  if (!Unk_00534e00Active(chan))
    return;
  if (pos >= g_nuSoundUnk009e7be4 && pos <= g_nuSoundUnk009e7be4 + 9 &&
      pos[0] == g_nuSoundListenerPos[0] && pos[1] == g_nuSoundListenerPos[1] &&
      pos[2] == g_nuSoundListenerPos[2])
    return;
  if (g_nuSoundVolumeScale != 0x4000)
    scaled_volume = g_nuSoundVolumeScale * vol >> 15;
  else
    scaled_volume = vol;
  v = FUN_005349f0(&local, (NUVEC *)pos, scaled_volume);
  if (v == 0)
    return;
  r = ((Unk534980Obj *)&g_nuSoundMgr)->FUN_00534980((int)pos, chan, &h);
  if (h <= -1)
    return;
  ((Unk534940Obj *)&g_nuSoundMgr)
      ->FUN_00534940(h, (int)pos, chan, g_unk0094eaac, g_unk0094eaa8,
                     scaled_volume);
  if (!r) {
    ((Unk534ac0Mgr *)&g_nuSoundMgr)->FUN_00534ac0(h, (float *)&local, 1);
    table_index = v;
    if (table_index > 0x3fff)
      table_index = 0;
    ((Unk5347c0Obj *)&g_nuSoundMgr)
        ->FUN_005347c0(h, 1, g_nuSoundVolumeTable[table_index], p5);
    g_unk009e6df8++;
  } else {
    ((Unk534ac0Mgr *)&g_nuSoundMgr)->FUN_00534ac0(h, (float *)&local, 0);
    ((Unk534b60Mgr *)&g_nuSoundMgr)->FUN_00534b60(h, v);
    ((Unk534bd0Mgr *)&g_nuSoundMgr)->FUN_00534bd0(h, p5);
    g_unk009e6dfc++;
  }
}

// FUNCTION: LEGOBATMAN 0x005359e0
void Unk_005359e0(void) {}

// FUNCTION: LEGOBATMAN 0x005359f0
void Unk_005359f0(void) {}

// FUNCTION: LEGOBATMAN 0x00535a00
void Unk_00535a00(void) {}

// FUNCTION: LEGOBATMAN 0x00535a30
void Unk_00535a30(void) {}

// FUNCTION: LEGOBATMAN 0x00535a40
void Unk_00535a40(void) {}

// FUNCTION: LEGOBATMAN 0x00535a60
void Unk_00535a60(void) {}

// FUNCTION: LEGOBATMAN 0x00535a70
void Unk_00535a70(void) {}

// FUNCTION: LEGOBATMAN 0x00535a80
void Unk_00535a80(void) {}

// FUNCTION: LEGOBATMAN 0x00535ab0
void Unk_00535ab0(void) {}

// FUNCTION: LEGOBATMAN 0x00535ac0
void Unk_00535ac0(void) {}

// FUNCTION: LEGOBATMAN 0x00535ad0
void Unk_00535ad0(void) {}

// FUNCTION: LEGOBATMAN 0x00535ae0
void Unk_00535ae0(void) {}

// FUNCTION: LEGOBATMAN 0x00535af0
void Unk_00535af0(void) {}

// FUNCTION: LEGOBATMAN 0x00535b00
void Unk_00535b00(void) {}

// FUNCTION: LEGOBATMAN 0x00535b10
void Unk_00535b10(void) {}

// FUNCTION: LEGOBATMAN 0x00535b30
i32 Unk_00535b30(void) {
  Unk_00533c40();
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00535b40
i32 Unk_00535b40(void) {
  Unk_00533c40();
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00535b50
void Unk_00535b50(void) {}

// FUNCTION: LEGOBATMAN 0x00535b60
void NuSoundAddRumble(nupad_s *pad, f32 duration, i32 amount, f32 unk,
                      f32 strength) {}

#include "../../nu2api/numath/nuinline_unk.h"
#include <stdio.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00533c70
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

void Unk00533c60();

// FUNCTION: LEGOBATMAN 0x00535b70
void Unk_00535b70(void) {}

// FUNCTION: LEGOBATMAN 0x00535b80
void Unk_00535b80(void) {}

// FUNCTION: LEGOBATMAN 0x00535b90
void Unk_00535b90(void) {}

extern int g_unk009e6e28;

// FUNCTION: LEGOBATMAN 0x00535ba0
i32 Unk_00535ba0(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00535bb0
i32 Unk_00535bb0(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00535bc0
i32 Unk_00535bc0(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00535bd0
i32 Unk_00535bd0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00535be0
i32 Unk_00535be0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00535bf0
bool FUN_00535bf0(void) { return g_unk009e6e28 != 0; }

// FUNCTION: LEGOBATMAN 0x00535c00
void Unk_00535c00(void) {}

// FUNCTION: LEGOBATMAN 0x00535c10
extern "C" void NuSoundStopStereo(int id) {
  char text[0x40];
  sprintf(text, ">>> NuSoundStopStereo %d", id);
  Unk00533c60();
  (id == g_nuSoundUnk009e6de0 ? g_nuSoundObjs[0] : g_nuSoundObjs[1])
      ->Unk005398d0();
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_nusound(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

extern i32 g_unk0094ead8;

// FUNCTION: LEGOBATMAN 0x00535c70
void NuSoundSetScaledValue(f32 v) { g_unk0094ead8 = (i32)(v * 1000.0); }

// FUNCTION: LEGOBATMAN 0x00535c90
void Unk_00535c90(void) {}

// FUNCTION: LEGOBATMAN 0x00535ca0
void Unk_00535ca0(void) {}

// FUNCTION: LEGOBATMAN 0x00535cb0
void Unk_00535cb0(void) {}

// FUNCTION: LEGOBATMAN 0x00535cc0
extern "C" int NuSoundDiagGetVoiceInfo(int voice, int stereo, char *text,
                                       int size) {
  if (stereo)
    voice += 0x18;
  if (voice)
    voice = 1;
  int status = g_nuSoundObjs[voice]->Unk005399c0();
  if (status == 0) {
    NuStrNCpy(text, "Free", size);
    return 1;
  }
  if (status == 1) {
    NuStrNCpy(text, "Playing", size);
    return 2;
  }
  if (status == 2) {
    NuStrNCpy(text, "Busy", size);
    return 2;
  }
  NuStrNCpy(text, "unknown status", size);
  return 2;
}

// FUNCTION: LEGOBATMAN 0x00535d70
i32 Unk_00535d70(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00535d80
int ReturnZero_00535d80(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00535d90
i32 Unk_00535d90(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00535da0
i32 Unk_00535da0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00535db0
int ReturnZero_00535db0(void) { return 0; }

struct Unk535df0If {
  virtual long __stdcall QueryInterface(const void *iid, void **out);
  virtual unsigned long __stdcall AddRef();
  virtual unsigned long __stdcall Release();
};
struct Unk535df0Ent {
  Unk535df0If *obj;
  char pad4[0x40c - 4];
};

#include <math.h>
struct Unk534c90Rec {
  char *name;
  char pad4[8];
  int f0c;
  char pad10[0x1c - 0x10];
};
static int g_nuSoundUnk009e6dcc;
extern "C" void NuFileGetAppDirectory(char *dest);

// FUNCTION: LEGOBATMAN 0x00534c90
void FUN_00534c90(int a, int b, int c) {
  char appdir[0x800];
  char path[0x800];
  int i;
  float f;
  if (g_nuSoundUnk009e6db0 == 0)
    ((Unk533eb0Mgr *)&g_nuSoundMgr)->FUN_00533eb0(0, 0, 1);
  else
    ((Unk534600Obj *)&g_nuSoundMgr)->FUN_00534600();
  g_nuSoundUnk009e6db0 = (Unk009e6db0Record *)a;
  for (g_nuSoundUnk009e6dcc = 0;
       ((Unk534c90Rec *)a)[g_nuSoundUnk009e6dcc].f0c != -1;
       g_nuSoundUnk009e6dcc++) {
    if (g_nuSoundUnk009e6dcc >= g_nuSoundUnk009e6de4) {
      PCSoundFailure();
      break;
    }
  }
  for (i = 0; i <= 0x3fff; i++) {
    if (i == 0) {
      g_nuSoundVolumeTable[i] = -10000.0f;
    } else {
      f = (float)(i / 16383.0);
      f = (float)log10(f);
      g_nuSoundVolumeTable[i] = f * 2000.0;
    }
  }
  for (i = 0; i < g_nuSoundUnk009e6dcc; i++) {
    NuStrLen(((Unk534c90Rec *)g_nuSoundUnk009e6db0)[i].name);
    NuFileGetAppDirectory(appdir);
    sprintf(path, "%s%s", appdir,
            ((Unk534c90Rec *)g_nuSoundUnk009e6db0)[i].name);
    if (((Unk534c90Rec *)g_nuSoundUnk009e6db0)[i].f0c < 0x1000)
      ((Unk5340f0Obj *)&g_nuSoundMgr)->FUN_005340f0(path, i);
  }
}

// Sound loader thread: brings the channels in line with the wanted bit mask.
// STUB: LEGOBATMAN 0x00534e00
DWORD WINAPI FUN_00534e00(LPVOID p) {
  do {
    WaitForSingleObject(g_nuSoundThreadEvent, INFINITE);
    if (g_nuSoundThreadQuit)
      break;
    if (g_nuSoundUnk009e6ddc) {
      EnterCriticalSection((CRITICAL_SECTION *)g_unk009e6d98);
      for (int i = 0; i < g_nuSoundUnk009e6dcc && !g_nuSoundThreadQuit; i++) {
        unsigned char want = (((unsigned short *)g_nuSoundUnk009e6ddc)[i / 16] &
                              (unsigned short)(1 << (i & 15))) != 0;
        unsigned char have = Unk_00534e00Active(i);
        if (want != have) {
          if (want) {
            if (!(g_nuSoundChannels && g_nuSoundChannels[i].busy)) {
              char directory[0x104];
              char path[0x104];
              NuFileGetAppDirectory(directory);
              sprintf(path, "%s%s", directory,
                      ((Unk534c90Rec *)g_nuSoundUnk009e6db0)[i].name);
              if (((Unk534c90Rec *)g_nuSoundUnk009e6db0)[i].f0c >= 0x1000) {
                ((void (*)(char *))Unk_00533c60)(
                    ((Unk534c90Rec *)g_nuSoundUnk009e6db0)[i].name);
                ((Unk534510Obj *)&g_nuSoundMgr)
                    ->FUN_00534510(
                        ((Unk534c90Rec *)g_nuSoundUnk009e6db0)[i].name, i);
                if (g_nuSoundChannels && g_nuSoundChannels[i].busy)
                  ((void (*)(int))Unk_00533c60)(i);
              }
            }
          } else if (((Unk534c90Rec *)g_nuSoundUnk009e6db0)[i].f0c >= 0x1000) {
            ((void (*)(char *))Unk_00533c60)(
                ((Unk534c90Rec *)g_nuSoundUnk009e6db0)[i].name);
            ((Unk533e40Obj *)&g_nuSoundMgr)->FreeSlot(i);
          }
        }
      }
      LeaveCriticalSection((CRITICAL_SECTION *)g_unk009e6d98);
    }
  } while (!g_nuSoundThreadQuit);
  g_nuSoundThreadRunning = 0;
  return 0;
}
// GLOBAL: LEGOBATMAN 0x009e6de4
extern int g_nuSoundUnk009e6de4;
// GLOBAL: LEGOBATMAN 0x009e6e1c
extern Unk535df0If *g_nuSoundUnk009e6e1c;

struct Unk535df0Mgr {
  char pad0[0xc];
  struct {
    Unk535df0If *obj;
    char pad4[0x34 - 4];
  } a[0x40];
  Unk535df0Ent *ents;
  char pad_d10[0xd18 - 0xd10];
  Unk535df0If *d18;
  char pad_d1c[0xd80 - 0xd1c];
  Unk535df0If *d80;
  void Shutdown();
};

// FUNCTION: LEGOBATMAN 0x00535dc0
i32 Unk_00535dc0(void) { return 0; }

struct Unk539b10 {
  void Shutdown();
};

// FUNCTION: LEGOBATMAN 0x00535dd0
void Unk_00535dd0(void) {
  ((Unk539b10 *)g_nuSoundObjs[0])->Shutdown();
  ((Unk539b10 *)g_nuSoundObjs[1])->Shutdown();
}

// FUNCTION: LEGOBATMAN 0x00535df0
void Unk535df0Mgr::Shutdown() {
  NuSoundShutdown();
  for (int i = 0; i < 0x40; i++) {
    if (a[i].obj) {
      a[i].obj->Release();
      a[i].obj = 0;
    }
  }
  for (int i = 0; i < g_nuSoundUnk009e6de4; i++) {
    if (ents[i].obj) {
      ents[i].obj->Release();
      ents[i].obj = 0;
    }
  }
  if (g_nuSoundUnk009e6e1c) {
    g_nuSoundUnk009e6e1c->Release();
    g_nuSoundUnk009e6e1c = 0;
  }
  if (d80) {
    d80->Release();
    d80 = 0;
  }
  if (d18) {
    d18->Release();
    d18 = 0;
  }
}

struct UnkNuSoundMgr3 {
  void Unk00535ec0();
};

struct UnkNuSoundMgr4 {
  void Unk00535f30();
};
struct Unk5360e0Vt {
  char pad[0x44];
  void(__stdcall *fn44)(void *self);
};
struct Unk5360e0If {
  Unk5360e0Vt *vt;
};

struct Unk535ec0Vt {
  void *pad0[2];
  void(__stdcall *fn8)(void *self);
  char pad1[0x3c];
  void(__stdcall *fn48)(void *self);
};
struct Unk535ec0Obj {
  Unk535ec0Vt *vt;
};
struct Unk535ec0Entry {
  Unk535ec0Obj *a;
  Unk535ec0Obj *b;
  char pad[0x2c];
};
struct Unk535ec0Mgr {
  char pad0[0xc];
  Unk535ec0Entry e[0x40];
  char pad1[0xd10 - 0xc - 0x40 * 0x34];
  int count;
};

// FUNCTION: LEGOBATMAN 0x00535ec0
void UnkNuSoundMgr3::Unk00535ec0() {
  Unk535ec0Mgr *m = (Unk535ec0Mgr *)this;
  Unk535ec0Entry *p = m->e;
  int i = 0x40;
  do {
    if (p->a) {
      if (p->b)
        p->b->vt->fn8(p->b);
      p->a->vt->fn48(p->a);
      p->a->vt->fn8(p->a);
      p->a = 0;
      p->b = 0;
      m->count--;
    }
    memset(p, 0, 0x34);
    p++;
  } while (--i != 0);
}

struct Unk535f30Ent {
  NuDSoundBuffer *a;
  NuDSoundBuffer *b;
  char pad8[0x14 - 8];
  int f14;
  char f18;
  char f19;
  char pad1a[0x28 - 0x1a];
  int f28;
  int f2c;
  char pad30[4];
};
struct Unk535f30Mgr {
  char pad0[0xc];
  Unk535f30Ent e[0x40];
  char pad1[0xd10 - 0xc - 0x40 * 0x34];
  int count;
  void Unk00535f30();
};
extern int g_unk009e6e00;
static int g_unk009e6e04;
extern int g_unk009e6e08;
extern float g_unk00adf688;
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);

// STUB: LEGOBATMAN 0x00535f30
void Unk535f30Mgr::Unk00535f30() {
  g_unk009e6e04 = 0;
  g_unk009e6e08 = 0;
  g_unk009e6e00 = GetTickCount() & 0x7fffffff;
  int i = 0x20;
  for (Unk535f30Ent *p = &e[i]; i < 0x40; i++, p++) {
    NuDSoundBuffer *o = p->a;
    if (o) {
      unsigned status;
      g_unk009e6e04++;
      o->GetStatus(&status);
      if (p->f14 && (status & 4)) {
        int d = g_unk009e6e00 - p->f28;
        if (d < 0)
          d -= 0x80000000;
        char c = d > p->f2c;
        p->f19 = c;
        if (c) {
          long vol = 0;
          p->a->GetVolume(&vol);
          vol += (i32)(g_unk00adf688 * -3500.0);
          if (vol < -7000)
            ((Unk5348d0Obj *)this)->FUN_005348d0(i);
          else
            NuSoundSetVolumeI((NuSoundVolIf *)p->a, vol);
        }
        p->f18 = 0;
      }
    }
  }
  for (int i = 0; i < 0x20; i++) {
    Unk535f30Ent *q = &e[i];
    NuDSoundBuffer *o = q->a;
    if (o) {
      unsigned status;
      g_unk009e6e08++;
      o->GetStatus(&status);
      if (!(status & 1)) {
        if (q->a) {
          if (q->b)
            q->b->Release();
          q->a->Stop();
          q->a->Release();
          q->a = 0;
          q->b = 0;
          count--;
        }
        memset(q, 0, 0x34);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00536080
void FUN_00536080(int signal) {
  if (g_nuSoundUnk009e6ddc) {
    if (g_nuSoundUnk009e6dd0 && g_nuSoundUnk009e6dd8)
      memcpy(g_nuSoundUnk009e6ddc, (void *)g_nuSoundUnk009e6dd0,
             g_nuSoundUnk009e6dd8 * 2);
    if (g_nuSoundThreadEvent && signal)
      SetEvent(g_nuSoundThreadEvent);
    Unk5360e0If *g = (Unk5360e0If *)g_nuSoundUnk009e6e1c;
    if (g)
      g->vt->fn44(g);
    ((UnkNuSoundMgr4 *)&g_nuSoundMgr)->Unk00535f30();
  }
}

// FUNCTION: LEGOBATMAN 0x005360e0
void FUN_005360e0() {
  if (g_nuSoundUnk009e6ddc) {
    if (g_nuSoundUnk009e6dd0 && g_nuSoundUnk009e6dd8)
      memcpy(g_nuSoundUnk009e6ddc, (void *)g_nuSoundUnk009e6dd0,
             g_nuSoundUnk009e6dd8 * 2);
    if (g_nuSoundThreadEvent)
      SetEvent(g_nuSoundThreadEvent);
    Unk5360e0If *g = (Unk5360e0If *)g_nuSoundUnk009e6e1c;
    if (g)
      g->vt->fn44(g);
    ((UnkNuSoundMgr4 *)&g_nuSoundMgr)->Unk00535f30();
  }
}

// FUNCTION: LEGOBATMAN 0x00536140
void NuSoundMgrUnk00536140() {
  g_nuSoundObjs[0]->Unk005398d0();
  g_nuSoundObjs[1]->Unk005398d0();
  ((UnkNuSoundMgr3 *)&g_nuSoundMgr)->Unk00535ec0();
}

// FUNCTION: LEGOBATMAN 0x00536160
void NuSoundMgrUnk00536160() {
  g_nuSoundObjs[0]->Unk005398d0();
  g_nuSoundObjs[1]->Unk005398d0();
  ((UnkNuSoundMgr3 *)&g_nuSoundMgr)->Unk00535ec0();
}

// FUNCTION: LEGOBATMAN 0x00536180
void NuSoundMgrUnk00536180() {
  ((UnkNuSoundMgr3 *)&g_nuSoundMgr)->Unk00535ec0();
}

struct UnkNuSoundObjSuspend {
  void FUN_00539a10();
};

extern void(__stdcall *g_nuSoundSleepFn)(int);

// FUNCTION: LEGOBATMAN 0x00536190
void NuSoundMgrStopAllWait(int wait) {
  ((UnkNuSoundMgr3 *)&g_nuSoundMgr)->Unk00535ec0();
  if (wait) {
    NuSoundStopStereo(g_nuSoundUnk009e6de0);
    NuSoundStopStereo(g_unk0094eabc);
    void(__stdcall * sleepFn)(int) = g_nuSoundSleepFn;
    while (NuSoundGetStateUnk(g_nuSoundUnk009e6de0) ||
           NuSoundGetStateUnk(g_unk0094eabc)) {
      sleepFn(10);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00536210
void NuSoundSystemSuspend() {
  if (g_nuSoundInitialised) {
    ((UnkNuSoundMgr3 *)&g_nuSoundMgr)->Unk00535ec0();
    ((UnkNuSoundObjSuspend *)g_nuSoundObjs[0])->FUN_00539a10();
    ((UnkNuSoundObjSuspend *)g_nuSoundObjs[1])->FUN_00539a10();
  }
}
