// nu2api/nu3d/unk_00593480.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nucore/nuthread.h"
#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00593480
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00593480(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct Unk_005934a0_s {
  u8 flag; // 0x0
  void Clear();
};

// FUNCTION: LEGOBATMAN 0x005934a0
void Unk_005934a0_s::Clear() { flag = 0; }

// GLOBAL: LEGOBATMAN 0x02a1790c
extern void(__stdcall *g_unk02a1790c)(u32); // imported Sleep

// FUNCTION: LEGOBATMAN 0x005934b0
static __declspec(noinline) void Unk_005934b0(u32 ms) { g_unk02a1790c(ms); }

// Keeps Unk_005934b0 alive and static; no caller of it is known.
void Unk_InlineUser_005934b0(u32 ms) { Unk_005934b0(ms); }

// GLOBAL: LEGOBATMAN 0x0095e610
static i32 g_unk0095e610[3] = {-1, -1, -1};

struct Unk5934Mtl {
  char pad0[0x40];
  u32 word;
  char pad44[0x70 - 0x44];
  f32 opacity;
};
struct Unk5934Slot {
  Unk5934Mtl *mtl;
  u8 flag;
  char pad[11];
};
extern Unk5934Mtl *g_unk00a94000;
extern Unk5934Slot g_unk00a94004[2];
Unk5934Mtl *NuMtlCreateEx(i32 count, u32 plane);
Unk5934Mtl *NuMtlCreateEx3D(i32 count, u32 plane);
void NuMtlUpdate(Unk5934Mtl *mtl);

// FUNCTION: LEGOBATMAN 0x005934c0
void FUN_005934c0(void) {
  g_unk00a94004[0].flag = 0;
  g_unk00a94004[1].flag = 0;
  g_unk00a94000 = NuMtlCreateEx(1, 10);
  g_unk00a94004[0].mtl = NuMtlCreateEx3D(1, 10);
  g_unk00a94004[1].mtl = NuMtlCreateEx3D(1, 10);
  for (i32 i = 0; i < 3; i++) {
    Unk5934Mtl *g = g_unk00a94000;
    Unk5934Mtl *m;
    if (i == 2) {
      m = g;
    } else {
      m = g_unk00a94004[i].mtl;
    }
    u32 w = m->word;
    m->opacity = 1.0f;
    w = (w & 0xff9ff5f0) | (u32)(i != 2 ? 1 : 0) & 0xf | 0x14c500;
    m->word = w;
    if (m != g) {
      m->word = w & 0xffff3fff;
    }
    NuMtlUpdate(m);
  }
}

i32 NuFileExists(char *name);

// FUNCTION: LEGOBATMAN 0x00593560
static __declspec(noinline) bool Unk_00593560(char *name) {
  return NuFileExists(name) ? true : false;
}

// Keeps Unk_00593560 alive and static; no caller of it is known.
bool Unk_InlineUser_00593560(char *name) { return Unk_00593560(name); }

// FUNCTION: LEGOBATMAN 0x00593570
void NuFmvLock(i32 index, i32 lock) {
  if (g_unk0095e610[0] == -1) {
    for (i32 i = 0; i < 3; i++)
      g_unk0095e610[i] = NuThreadCreateCriticalSection();
  }
  if (index == -1) {
    for (i32 i = 0; i < 3; i++) {
      if (lock)
        NuThreadCriticalSectionBegin(g_unk0095e610[i]);
      else
        NuThreadCriticalSectionEnd(g_unk0095e610[i]);
    }
  } else if (lock)
    NuThreadCriticalSectionBegin(g_unk0095e610[index]);
  else
    NuThreadCriticalSectionEnd(g_unk0095e610[index]);
}

// ---- NuFmvPlayV (0x593600) ----
#include "../nucore/nuapi_unk.h"
#include <stdarg.h>

typedef i32 (*Unk5936Input)(void);
typedef void (*Unk5936Draw)(void);
class NuFmvStreamPCBink;
struct FmvSlot18;
bool NuFmvAllocSlots(i32 unused, NuFmvStreamPCBink **stream, FmvSlot18 **slot);

struct Unk5936Slot {
  virtual bool Init(void *start, void *end, i32 flag);
  virtual void Close();
  virtual void *Alloc(i32 size, i32 align);
  virtual void Free(void *p);
  u8 used;
};
struct Unk5936Stream {
  virtual bool Open(const char *name, i32 language, Unk5936Slot *buf, void *mtl,
                    i32 flags);
  virtual void ReOpen();
  virtual void Close();
  virtual void Start();
  virtual void Stop();
  virtual void SetVolume(f32 volume);
  virtual void Unk6();
  virtual i32 Update(void *mtl, f32 sx, f32 sy, f32 alpha);
  u8 open;
};

void NuSoundMgrStopAllWait(i32 wait);
char *NuStrIStr(char *text, char *substring);
i32 NuStrCpy(char *dst, const char *src);
char *NuStrRChr(char *s, char c);
i32 NuStrICmp(const char *a, const char *b);
extern "C" i32 NuFileExtConvert(char *dest, char *path, i32 size);
i32 NuFileExists(char *name);
i32 NuVideoGetAspect(void);
i32 NuVideoSetSwapMode(i32 mode);
void NuRndrBeginScene(i32 flags);
void NuRndrEndScene(void);
void NuRndrClear(i32 clear_flags, i32 background_colour, f32 alpha);
i32 NuRndrSwapScreen(i32 mode);
void NuTimeGet(NUTIME *t);
void NuTimeSub(NUTIME *t, NUTIME *a, NUTIME *b);
f32 NuTimeSeconds(NUTIME *t);
i32 NuLanguageGet(void);
void NuPadUpdatePads(void);
void FUN_00594f50(f32 dt);
void _NuFmvInitSubtitles(char *filename, u8 **mem, u8 *mem_end, u32 arg);

// GLOBAL: LEGOBATMAN 0x00a94000
extern void *g_unk00a94000_mtl;
// GLOBAL: LEGOBATMAN 0x00adf6fc
extern i32 g_unk00adf6fc;

static __forceinline void Unk_FmvLockAll(void) {
  if (g_unk0095e610[0] == -1) {
    for (i32 i = 0; i < 3; i++)
      g_unk0095e610[i] = NuThreadCreateCriticalSection();
  }
  for (i32 i = 0; i < 3; i++)
    NuThreadCriticalSectionBegin(g_unk0095e610[i]);
}

static __forceinline void Unk_FmvUnlockAll(void) {
  if (g_unk0095e610[0] == -1) {
    for (i32 i = 0; i < 3; i++)
      g_unk0095e610[i] = NuThreadCreateCriticalSection();
  }
  for (i32 i = 0; i < 3; i++)
    NuThreadCriticalSectionEnd(g_unk0095e610[i]);
}

static __forceinline void Unk_FmvClearScreen(void) {
  i32 old = NuVideoSetSwapMode(1);
  i32 i = 2;
  do {
    NuRndrBeginScene(1);
    NuRndrClear(0xb00, 0, 1.0f);
    NuRndrEndScene();
    NuRndrSwapScreen(0);
    i--;
  } while (i != 0);
  NuVideoSetSwapMode(old);
}

// STUB: LEGOBATMAN 0x00593600
i32 NuFmvPlayV(i32 option, ...) {
  va_list ap;
  char path[0x200];
  char subname[0x200];
  char *name = 0;
  i32 mode = 1;
  union {
    i32 stop;
    f32 fade;
  } u;
  union {
    u32 sub_arg;
    f32 elapsed;
  } t;
  f32 *volume = 0;
  i32 (*callback)(void) = 0;
  char *subs = 0;
  void (*draw)(void) = 0;
  void *buf_start = 0;
  void *buf_end = 0;
  NuFmvStreamPCBink *stream_raw;
  FmvSlot18 *slot_raw;
  NUTIME now, last, dt;
  u8 *mem;
  f32 sx, sy;
  i32 st, skip, stopped;

  t.sub_arg = 0;
  u.stop = 1;
  va_start(ap, option);
  while (option != 1) {
    switch (option) {
    case 2:
      name = va_arg(ap, char *);
      break;
    case 4:
      mode = va_arg(ap, i32);
      break;
    case 5:
      subs = va_arg(ap, char *);
      break;
    case 6:
      t.sub_arg = va_arg(ap, u32);
      break;
    case 14:
      volume = va_arg(ap, f32 *);
      break;
    case 7:
      callback = va_arg(ap, Unk5936Input);
      break;
    case 15:
      draw = va_arg(ap, Unk5936Draw);
      break;
    case 8:
      buf_start = va_arg(ap, void *);
      buf_end = va_arg(ap, void *);
      break;
    case 13:
      u.stop = 0;
      break;
    case 10:
    case 11:
    case 12:
    case 17:
      (void)va_arg(ap, i32);
      break;
    }
    option = va_arg(ap, i32);
  }

  if (name == 0)
    return 0;
  Unk_FmvLockAll();
  NuSoundMgrStopAllWait(u.stop);
  if (NuStrIStr(name, ".bik") != 0)
    NuStrCpy(path, name);
  else
    NuFileExtConvert(path, name, 0x200);
  i32 aspect = NuVideoGetAspect();
  sx = 1.0f;
  sy = 1.0f;
  switch (mode) {
  case 0:
    if (aspect == 1)
      sx = 0.75f;
    break;
  case 2:
    if (aspect == 0)
      sy = 0.75f;
    break;
  case 3:
    if (aspect == 0) {
      sx = 1.3333334f;
      sy = 1.3333334f;
    }
    break;
  case 4:
  case 5:
  case 6:
    Unk_FmvUnlockAll();
    return 0;
  }
  if (NuStrICmp(path, "FMVLEGAL.BIK") != 0 && !NuFileExists(path)) {
    Unk_FmvUnlockAll();
    return 0;
  }
  Unk_FmvClearScreen();
  if (!NuFmvAllocSlots((i32)&dt, &stream_raw, &slot_raw)) {
    Unk_FmvUnlockAll();
    return 0;
  }
  Unk5936Stream *stream = (Unk5936Stream *)stream_raw;
  Unk5936Slot *slot = (Unk5936Slot *)slot_raw;
  if (!slot->Init(buf_start, buf_end, 1)) {
    Unk_FmvUnlockAll();
    stream->open = 0;
    slot->used = 0;
    return 0;
  }
  mem = 0;
  if (subs != 0) {
    NuStrCpy(subname, subs);
    NuStrCpy(NuStrRChr(subname, '.'), ".sub");
    mem = (u8 *)slot->Alloc(0x19000, 0x10);
    _NuFmvInitSubtitles(subname, &mem, mem + 0x19000, t.sub_arg);
  }
  i32 lang = NuLanguageGet();
  if (lang == 3)
    lang = 2;
  if (!stream->Open(path, lang, slot, g_unk00a94000, 6)) {
    Unk_FmvUnlockAll();
    if (mem != 0)
      slot->Free(mem);
    slot->Close();
    stream->open = 0;
    slot->used = 0;
    return 0;
  }
  g_unk00adf6fc = 1;
  u.fade = 1.0f;
  stream->Start();
  stopped = 0;
  skip = 0;
  NuPadUpdatePads();
  NuTimeGet(&last);
  do {
    st = 0;
    if (callback != 0)
      st = callback();
    if (skip != 0 || st == 2) {
      skip = st - 1;
      if (u.fade > 0.0f) {
        u.fade -= 0.03333333507180214;
        if (u.fade < 0.0f) {
          stream->Stop();
          u.fade = 0.0f;
        }
      }
    }
    if (stopped == 0) {
      if (st == 1 || u.fade == 0.0f) {
        stream->Stop();
        stopped = 1;
      }
    }
    if (volume != 0)
      stream->SetVolume(u.fade * *volume);
    else
      stream->SetVolume(u.fade);
    st = stream->Update(g_unk00a94000, sx, sy, u.fade);
    NuTimeGet(&now);
    NuTimeSub(&dt, &now, &last);
    last = now;
    t.elapsed = NuTimeSeconds(&dt);
    if (st == 1) {
      NuRndrBeginScene(1);
      if (draw != 0)
        draw();
      if (subs != 0)
        FUN_00594f50(t.elapsed);
      NuRndrEndScene();
    }
    NuPadUpdatePads();
    NuRndrSwapScreen(0);
  } while (st != 3);
  if (mem != 0)
    slot->Free(mem);
  g_unk00adf6fc = 0;
  stream->Close();
  stream->open = 0;
  slot->Close();
  slot->used = 0;
  Unk_FmvClearScreen();
  Unk_FmvUnlockAll();
  NuPadUpdatePads();
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00594060
void Unk_00594060(void) {}

// FUNCTION: LEGOBATMAN 0x005940a0
void Unk_005940a0(void) {}
