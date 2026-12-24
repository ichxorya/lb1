// batman/, file unknown: WavReader (RTTI .?AVWavReader@@, vtable 0x8675cc),
// 0x53a4b0..0x53aaf4. Slots: deleting dtor, Open(nudathdr_s*, ...),
// Open(char*, ...), Close, GetFormat, GetSize, ResetFile, Read, SetOffset.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nucore/nustub.h"
#include <stdio.h>
#include <string.h>
// windows.h
#include "../nu2api/numath/nuinline_unk.h"
#include <windows.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00539220
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

// The Ogg Vorbis seek callback (vorbisfile.h _ov_header_fseek_wrap).
// FUNCTION: LEGOBATMAN 0x00539240
i32 Unk_00539240(FILE *f, __int64 offset, i32 whence) {
  if (f == NULL) {
    return -1;
  }
  return fseek(f, (long)offset, whence);
}

struct Unk539260Format {
  u16 pad00;
  u16 v02; // 0x2
  u32 v04; // 0x4
};

struct Unk539260 {
  u8 pad00[0x1e];
  u16 v1e; // 0x1e
  u32 v20; // 0x20
  i32 Differs(const Unk539260Format *format);
};

// FUNCTION: LEGOBATMAN 0x00539260
i32 Unk539260::Differs(const Unk539260Format *format) {
  if (v20 != format->v04) {
    return 1;
  }
  return v1e != format->v02;
}

// Raw view of the dat header: only the archive file name is evidenced.
struct nudathdr_s {
  u8 pad00[0xbc];
  char *file_name; // 0xbc
};

// Looks a file up in the dat; returns its offset and size.
i32 Unk006ddac0(nudathdr_s *hdr, char *name, LARGE_INTEGER *offset, u32 *size);

// Raw view of the WAVEFORMATEX at 0x18.
struct WRFORMAT_s {
  u16 format_tag;        // 0x18
  u16 channels;          // 0x1a
  u32 samples_per_sec;   // 0x1c
  u32 avg_bytes_per_sec; // 0x20
  u16 block_align;       // 0x24
  u16 bits_per_sample;   // 0x26
  u16 cb_size;           // 0x28
};

// The 8-byte base at 0x10 does not pad the vfptr: 4-byte packing.
#pragma pack(push, 4)
class WavReader {
public:
  WavReader();
  virtual ~WavReader();
  virtual HRESULT Open(char *name, WAVEFORMATEX *wfx);
  virtual HRESULT Open(nudathdr_s *hdr, char *name, WAVEFORMATEX *wfx);
  virtual HRESULT Close();
  virtual WRFORMAT_s *GetFormat();
  virtual u32 GetSize();
  virtual HRESULT ResetFile();
  virtual HRESULT Read(u8 *buf, u32 size, u32 *read);
  virtual i32 SetOffset(f32 offset);

  struct CHUNKINFO {
    u32 id;     // 0x00
    u32 size;   // 0x04
    u32 offset; // 0x08, data start relative to base
  };

  u32 MakeFourCC(char *s);
  BOOL FindChunk(HANDLE file, char *id, CHUNKINFO *ck);
  BOOL LeaveChunk(HANDLE file, CHUNKINFO *ck);
  BOOL SetFilePointer64(HANDLE file, LONGLONG distance, LONGLONG *new_pos,
                        DWORD method);

  u32 u04;     // 0x04
  HANDLE file; // 0x08
  u8 pad0c[0x10 - 0xc];
  LARGE_INTEGER base; // 0x10, start of the wave data in the file
  WRFORMAT_s format;  // 0x18
  i32 data_start;     // 0x2c
  i32 data_end;       // 0x30
  i32 position;       // 0x34
  i32 data_offset;    // 0x38
  u32 data_size;      // 0x3c
};
#pragma pack(pop)

extern void(__stdcall *g_unk02a17bfc)(void *);

struct Ptr64Holder {
  char pad0[0x64];
  void *p;
  void Release();
};

extern void(__stdcall *g_unk02a17934)(void *);
extern void(__stdcall *g_unk02a17938)(void *);

struct SqSoundBuffer;

struct Unk539a10 {
  char pad0[8];
  volatile i32 mode;
  char pad0c[0x54 - 0xc];
  SqSoundBuffer *sub;
  char pad58[0x88 - 0x58];
  char lock88[0x18];
  char locka0[0x3f4 - 0xa0];
  i32 flag3f4;
  void Unlock();
  void Release();
};

struct Unk539990 {
  char pad0[8];
  i32 mode;
  char pad0c[0x1b8 - 0xc];
  i32 f1b8;
  __declspec(noinline) int Check();
};

struct Unk539930Sub;
struct Unk539930SubVtbl {
  char pad[0x3c];
  void(__stdcall *slot3c)(Unk539930Sub *, i32);
};
struct Unk539930Sub {
  Unk539930SubVtbl *vtbl;
};
struct Unk539930 {
  char pad0[0x10];
  volatile i32 f10;
  volatile i32 f14;
  char pad18[0x54 - 0x18];
  Unk539930Sub *sub;
  char pad58[0xa0 - 0x58];
  char cs[1];
  int SetValue(i32 v);
};

struct Unk539480 {
  char pad0[0x70];
  char cs[0x48];
  i32 items[0x40];
  i32 count;
  bool Contains(i32 v);
};

struct Unk539420 {
  char pad0[0x70];
  char cs[0x48];
  i32 items[0x20];
  i32 extra[0x20];
  i32 count;
  i32 head;
  i32 Pop(i32 *out);
};

extern void(__stdcall *g_unk02a17950)(void *);

struct Unk5393a0 {
  char pad0[0x60];
  void *event;
  char pad64[0x70 - 0x64];
  char cs[0x48];
  i32 items[0x20];
  i32 extra[0x20];
  i32 count;
  i32 head;
  i32 tail;
  i32 Push(i32 a, i32 b);
};

extern char g_unk008a6ad4[];

// FUNCTION: LEGOBATMAN 0x005393a0
i32 Unk5393a0::Push(i32 a, i32 b) {
  i32 r = 0;
  g_unk02a17938(cs);
  if (count < 0x20) {
    items[tail] = a;
    extra[tail] = b;
    r = 1;
    tail = (tail + 1) & 0x1f;
    count++;
  }
  g_unk02a17934(cs);
  if (r) {
    g_unk02a17950(event);
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x00539420
i32 Unk539420::Pop(i32 *out) {
  i32 r = 0;
  g_unk02a17938(cs);
  if (count > 0) {
    r = items[head];
    if (out != NULL) {
      *out = extra[head];
    }
    head = (head + 1) & 0x1f;
    count += -1;
  }
  g_unk02a17934(cs);
  return r;
}

// FUNCTION: LEGOBATMAN 0x00539480
bool Unk539480::Contains(i32 v) {
  bool found = false;
  g_unk02a17938(cs);
  for (i32 i = 0; i != count; i++) {
    if (items[i] == v) {
      found = true;
      break;
    }
  }
  g_unk02a17934(cs);
  return found;
}

// IDirectSoundBuffer, reduced to the slots the stream queue calls.
struct SqSoundBuffer {
  virtual HRESULT __stdcall QueryInterface(const void *iid, void **out);
  virtual u32 __stdcall AddRef();
  virtual u32 __stdcall Release();
  virtual HRESULT __stdcall GetCaps(void *caps);
  virtual HRESULT __stdcall GetCurrentPosition(u32 *play, u32 *write);
  virtual HRESULT __stdcall GetFormat(void *fmt, u32 size, u32 *written);
  virtual HRESULT __stdcall GetVolume(i32 *volume);
  virtual HRESULT __stdcall GetPan(i32 *pan);
  virtual HRESULT __stdcall GetFrequency(u32 *freq);
  virtual HRESULT __stdcall GetStatus(u32 *status);
  virtual HRESULT __stdcall Initialize(void *ds, void *desc);
  virtual HRESULT __stdcall Lock(u32 offset, u32 bytes, void **ptr1,
                                 u32 *bytes1, void **ptr2, u32 *bytes2,
                                 u32 flags);
  virtual HRESULT __stdcall Play(u32 reserved, u32 priority, u32 flags);
  virtual HRESULT __stdcall SetCurrentPosition(u32 position);
  virtual HRESULT __stdcall SetFormat(void *fmt);
  virtual HRESULT __stdcall SetVolume(i32 volume);
  virtual HRESULT __stdcall SetPan(i32 pan);
  virtual HRESULT __stdcall SetFrequency(u32 freq);
  virtual HRESULT __stdcall Stop();
  virtual HRESULT __stdcall Unlock(void *ptr1, u32 bytes1, void *ptr2,
                                   u32 bytes2);
  virtual HRESULT __stdcall Restore();
};

// DSBUFFERDESC.
struct SqBufferDesc {
  u32 size;     // 0x00
  u32 flags;    // 0x04
  u32 bytes;    // 0x08
  u32 reserved; // 0x0c
  void *format; // 0x10
  u32 guid[4];  // 0x14
};

// IDirectSound, reduced to CreateSoundBuffer.
struct SqSound {
  virtual HRESULT __stdcall QueryInterface(const void *iid, void **out);
  virtual u32 __stdcall AddRef();
  virtual u32 __stdcall Release();
  virtual HRESULT __stdcall CreateSoundBuffer(SqBufferDesc *desc,
                                              SqSoundBuffer **out, void *outer);
};

#pragma pack(push, 1)
struct SqFormat {
  u16 tag;
  u16 channels;
  u32 samples_per_sec;
  u32 avg_bytes_per_sec;
  u16 block_align;
  u16 bits_per_sample;
  u16 cb_size;
};
#pragma pack(pop)

// The streamed-music queue: one thread (Run) per object, size 0x400.
struct SoundQueue {
  i32 active;                    // 0x000
  u32 decoder_state;             // 0x004
  volatile i32 stream_state;     // 0x008
  i32 stream_flags;              // 0x00c
  volatile i32 requested_volume; // 0x010
  volatile i32 applied_volume;   // 0x014
  i32 format_mode;               // 0x018
  SqFormat wave_format;          // 0x01c
  u16 pad02e;                    // 0x02e
  SqBufferDesc descriptor;       // 0x030
  SqSoundBuffer *volume_sink;    // 0x054
  i32 buffer_seconds;            // 0x058
  i32 wait_events[2];            // 0x05c, [0] timer callback, [1] wake event
  void *timer_id;                // 0x064
  i32 thread;                    // 0x068
  u32 thread_id;                 // 0x06c
  u32 lock[6];                   // 0x070
  u32 operation_lock[6];         // 0x088
  u32 volume_lock[6];            // 0x0a0
  i32 command[0x20];             // 0x0b8
  i32 argument[0x20];            // 0x138
  i32 count;                     // 0x1b8
  i32 read_index;                // 0x1bc
  i32 write_index;               // 0x1c0
  i32 unk1c4;                    // 0x1c4
  volatile i32 decoded_bytes;    // 0x1c8
  i32 buffer_write_position;     // 0x1cc
  i32 loop_flags;                // 0x1d0
  i32 unk1d4;                    // 0x1d4
  i32 pending_bytes;             // 0x1d8
  WavReader *decoder;            // 0x1dc
  char stream_path[0x105];       // 0x1e0
  char current_path[0x105];      // 0x2e5
  u16 pad3ea;                    // 0x3ea
  f32 start_offset;              // 0x3ec
  f32 current_offset;            // 0x3f0
  i32 stream_running;            // 0x3f4
  i32 serial;                    // 0x3f8
  SqSound *factory;              // 0x3fc

  SoundQueue(SqSound *factory_value, i32 mode);
  u32 Run();
  i32 FillBuffer(i32 bytes, u32 flags);
  i32 CreateBuffer(const SqFormat *format);
};

extern i32 g_unk009e7c1c;
extern i32 g_unk009e7c20;

// FUNCTION: LEGOBATMAN 0x00539290
i32 SoundQueue::CreateBuffer(const SqFormat *format) {
  if (volume_sink != NULL) {
    EnterCriticalSection((CRITICAL_SECTION *)volume_lock);
    volume_sink->Release();
    volume_sink = NULL;
    wave_format.samples_per_sec = format->samples_per_sec;
    wave_format.channels = format->channels;
    wave_format.block_align = format->block_align;
    wave_format.bits_per_sample = format->bits_per_sample;
    wave_format.avg_bytes_per_sec = format->avg_bytes_per_sec;
    buffer_seconds = 4;
    memset(&descriptor, 0, sizeof(descriptor));
    descriptor.size = sizeof(descriptor);
    descriptor.flags = 0x10080;
    descriptor.bytes = buffer_seconds * wave_format.avg_bytes_per_sec;
    descriptor.format = &wave_format;
    SqSoundBuffer *buffer = NULL;
    volume_sink = NULL;
    if (factory->CreateSoundBuffer(&descriptor, &buffer, NULL) >= 0) {
      if (buffer->QueryInterface(g_unk008a6ad4, (void **)&volume_sink) >= 0) {
        volume_sink->SetVolume(requested_volume);
        applied_volume;
        requested_volume;
        applied_volume = requested_volume;
      }
      buffer->Release();
    }
    LeaveCriticalSection((CRITICAL_SECTION *)volume_lock);
  }
  return 0;
}

// STUB: LEGOBATMAN 0x005394e0
i32 SoundQueue::FillBuffer(i32 bytes, u32 flags) {
  u32 read_count;
  if (stream_state != 1 && stream_state != 2) {
    return 0;
  }
  if (volume_sink == NULL) {
    return 0;
  }
  u32 play_cursor;
  HRESULT result = volume_sink->GetCurrentPosition(&play_cursor, NULL);
  if (result >= 0) {
    i32 total = wave_format.avg_bytes_per_sec * buffer_seconds;
    i32 available = (i32)play_cursor - buffer_write_position;
    if (available < 0) {
      available += total;
    }
    if ((flags & 2) == 0) {
      bytes = MIN(available, 2 * (i32)wave_format.avg_bytes_per_sec);
      if (bytes + buffer_write_position > total) {
        bytes = total - buffer_write_position;
      }
    }
  }
  if ((flags & 2) == 0 && (i32)play_cursor >= buffer_write_position &&
      (i32)play_cursor < bytes + buffer_write_position) {
    return 0;
  }
  i32 amount = decoder->GetSize() - decoded_bytes;
  i32 decoded;
  if (bytes < amount) {
    decoded = bytes;
  } else {
    decoded = decoder->GetSize() - decoded_bytes;
  }
  void *ptr[2];
  union {
    char raw[12];
    u32 v[3];
  } size;
  result = volume_sink->Lock(buffer_write_position, bytes, &ptr[0], &size.v[0],
                             &ptr[1], &size.v[1], 0);
  if (result == (HRESULT)0x88780096) {
    if (volume_sink->Restore() < 0) {
      return 0;
    }
    result = volume_sink->Lock(buffer_write_position, bytes, &ptr[0],
                               &size.v[0], &ptr[1], &size.v[1], 0);
  }
  if (result >= 0) {
    if (size.v[0] < (u32)bytes) {
      volume_sink->Unlock(ptr[0], 0, ptr[1], 0);
    } else {
      if ((flags & 1) != 0) {
        decoded = 0;
      } else if (decoded != 0) {
        if (decoder->Read((u8 *)ptr[0], decoded, &read_count) < 0) {
          decoded_bytes = decoder->GetSize();
          decoded = 0;
          if (volume_sink->Stop() >= 0) {
            stream_state = 0;
          }
        } else if (read_count != (u32)decoded) {
          decoded_bytes = decoder->GetSize();
          decoded = 0;
          if (volume_sink->Stop() >= 0) {
            stream_state = 0;
          }
        }
      }
      if ((loop_flags & 1) != 0) {
        if (decoded < bytes) {
          i32 block;
          do {
            decoder->ResetFile();
            decoded_bytes = 0;
            block =
                MIN((i32)(decoder->GetSize() - decoded_bytes), bytes - decoded);
            if (decoder->Read((u8 *)ptr[0] + decoded, block, &read_count) < 0 ||
                read_count != (u32)block) {
              decoded_bytes = decoder->GetSize();
              memset(ptr[0], 0, bytes);
              if (volume_sink->Stop() >= 0) {
                stream_state = 0;
              }
              break;
            }
            decoded += block;
          } while (decoded < bytes);
          decoded = block;
        }
      } else if (decoded < bytes) {
        memset((u8 *)ptr[0] + decoded, 0, bytes - decoded);
        i32 total = buffer_seconds * wave_format.avg_bytes_per_sec;
        if (decoded != 0) {
          g_unk009e7c20 = total;
          g_unk009e7c1c = play_cursor;
        } else {
          i32 elapsed;
          if ((i32)play_cursor >= g_unk009e7c1c) {
            elapsed = (i32)play_cursor - g_unk009e7c1c;
          } else {
            elapsed = total - g_unk009e7c1c + play_cursor;
          }
          g_unk009e7c20 -= elapsed;
          g_unk009e7c1c = play_cursor;
          if (g_unk009e7c20 <= 0) {
            ++pending_bytes;
          }
        }
      }
      volume_sink->Unlock(ptr[0], bytes, ptr[1], 0);
    }
    decoded_bytes += decoded;
    buffer_write_position =
        (u32)(buffer_write_position + bytes) %
        (u32)(buffer_seconds * wave_format.avg_bytes_per_sec);
    return 1;
  }
  return 0;
}

struct Unk5398d0 : Unk5393a0 {
  i32 Fn();
};

struct Unk539860 : Unk5393a0 {
  char pad1c4[0x1e0 - 0x1c4];
  char name[0x104];
  char pad2e4[0x3ec - 0x2e4];
  f32 value;
  i32 Fn(const char *s, f32 v);
};

// FUNCTION: LEGOBATMAN 0x00539860
i32 Unk539860::Fn(const char *s, f32 v) {
  if (this == 0)
    return 0;
  if (*(i32 *)this == 0)
    return 0;
  NuStrNCpy(name, s, 0x104);
  value = v;
  return Push(1, 0);
}

// FUNCTION: LEGOBATMAN 0x005398d0
i32 Unk5398d0::Fn() {
  if (this == 0)
    return 0;
  if (*(i32 *)this == 0)
    return 0;
  return Push(3, 0);
}

struct Unk5398f0 : Unk5393a0 {
  i32 Fn();
};

// FUNCTION: LEGOBATMAN 0x005398f0
i32 Unk5398f0::Fn() {
  if (this == 0)
    return 0;
  if (*(i32 *)this == 0)
    return 0;
  return Push(4, 0);
}

struct Unk539910 : Unk5393a0 {
  i32 Fn();
};

// FUNCTION: LEGOBATMAN 0x00539910
i32 Unk539910::Fn() {
  if (this == 0)
    return 0;
  if (*(i32 *)this == 0)
    return 0;
  return Push(5, 0);
}

struct Unk5398b0 : Unk5393a0 {
  i32 Fn(i32 b);
};

// FUNCTION: LEGOBATMAN 0x005398b0
i32 Unk5398b0::Fn(i32 b) {
  if (this == 0)
    return 0;
  if (*(i32 *)this == 0)
    return 0;
  return Push(2, b);
}

// FUNCTION: LEGOBATMAN 0x00539930
int Unk539930::SetValue(i32 v) {
  if (this == NULL) {
    return 0;
  }
  f14;
  g_unk02a17938(cs);
  Unk539930Sub *s = sub;
  f10 = v;
  if (s != NULL) {
    s->vtbl->slot3c(sub, f10);
    f14 = f10;
  }
  g_unk02a17934(cs);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00539990
int Unk539990::Check() {
  if (this == NULL)
    return 1;
  if (f1b8 == 0) {
    volatile i32 *pm = &mode;
    if (*pm == 0)
      return 1;
    if (*pm == 3)
      return 1;
  }
  return 0;
}

struct Unk5399c0 {
  char pad0[8];
  i32 mode;
  i32 f0c;
  int Calc();
};

// FUNCTION: LEGOBATMAN 0x005399c0
int Unk5399c0::Calc() {
  if (this == NULL)
    return 0;
  if (((Unk539480 *)this)->Contains(3))
    return 2;
  volatile i32 *pm = &mode;
  if (*pm == 2 || (*pm == 3 && f0c != 0))
    return 1;
  return ((Unk539990 *)this)->Check() ? 0 : 2;
}

// FUNCTION: LEGOBATMAN 0x00539a10
void Unk539a10::Unlock() {
  if (this != NULL) {
    EnterCriticalSection((CRITICAL_SECTION *)lock88);
    EnterCriticalSection((CRITICAL_SECTION *)locka0);
    if (mode == 2 && sub != NULL) {
      sub->Stop();
    }
    LeaveCriticalSection((CRITICAL_SECTION *)locka0);
    flag3f4 = 1;
  }
}

extern void *(__stdcall *g_unk02a17c00)(i32, i32, void *, i32, i32);

struct Unk539ac0 {
  char pad0[0x5c];
  void *f5c;
  char pad60[4];
  void *p;
  void Create();
};

// FUNCTION: LEGOBATMAN 0x00539a60
void Unk539a10::Release() {
  if (this != NULL && flag3f4 != 0) {
    EnterCriticalSection((CRITICAL_SECTION *)locka0);
    if (mode == 2 && sub != NULL) {
      sub->Play(0, 0, 1);
    }
    LeaveCriticalSection((CRITICAL_SECTION *)locka0);
    flag3f4 = 0;
    LeaveCriticalSection((CRITICAL_SECTION *)lock88);
  }
}

// FUNCTION: LEGOBATMAN 0x00539ac0
void Unk539ac0::Create() {
  if (p) {
    g_unk02a17bfc(p);
  }
  p = g_unk02a17c00(0x1f4, 0x64, f5c, 0, 0x21);
}

// FUNCTION: LEGOBATMAN 0x00539af0
void Ptr64Holder::Release() {
  if (p)
    g_unk02a17bfc(p);
  p = 0;
}

extern void(__stdcall *g_unk02a1790c)(i32);
extern void(__stdcall *g_unk02a17958)(void *);
extern void(__stdcall *g_unk02a17954)(i32);
struct Unk539b10Obj;
struct Unk539b10Vtbl {
  void *pad0;
  void *pad4;
  void(__stdcall *slot8)(Unk539b10Obj *);
};
struct Unk539b10Obj {
  Unk539b10Vtbl *vtbl;
};
struct Unk539b10Del {
  virtual ~Unk539b10Del();
};
struct Unk539b10 {
  i32 state;
  char pad4[0x54 - 4];
  Unk539b10Obj *obj54;
  i32 f58;
  i32 h5c;
  i32 h60;
  void *p64;
  i32 f68;
  char pad6c[4];
  char lock70[0x18];
  char lock88[0x18];
  char locka0[0x1dc - 0xa0];
  Unk539b10Del *p1dc;
  char pad1e0[0x3f4 - 0x1e0];
  i32 flag3f4;
  void Shutdown();
};

// FUNCTION: LEGOBATMAN 0x00539b10
void Unk539b10::Shutdown() {
  if (this != NULL) {
    if (state != 0) {
      if (flag3f4 != 0) {
        ((Unk539a10 *)this)->Release();
      }
      if (state != 0) {
        ((Unk5393a0 *)this)->Push(3, 0);
      }
      ((Unk5393a0 *)this)->Push(6, 0);
      if (f68 != 0) {
        void(__stdcall * sleep)(i32) = g_unk02a1790c;
        do {
          sleep(10);
        } while (f68 != 0);
      }
    }
    if (p1dc != NULL) {
      delete p1dc;
    }
    void(__stdcall * del)(void *) = g_unk02a17958;
    p1dc = NULL;
    del(locka0);
    del(lock88);
    del(lock70);
    void(__stdcall * close)(i32) = g_unk02a17954;
    if (h60 != -1) {
      close(h60);
    }
    if (h5c != -1) {
      close(h5c);
    }
    void *t = p64;
    h60 = -1;
    h5c = -1;
    if (t != NULL) {
      g_unk02a17bfc(t);
    }
    Unk539b10Obj *o = obj54;
    p64 = NULL;
    if (o != NULL) {
      o->vtbl->slot8(o);
    }
    obj54 = NULL;
    state = 0;
  }
}

// Debug log, compiled out except for its arguments.

extern u32(__stdcall *g_unk02a17960)(i32, void *, i32, i32);
extern void(__stdcall *g_unk02a1795c)(i32);

// FUNCTION: LEGOBATMAN 0x00539c00
u32 SoundQueue::Run() {
  i32 quitting = 0;
  i32 command_arg;
  do {
    u32 wait = g_unk02a17960(2, wait_events, 0, -1);
    switch (wait) {
    case 1: {
      g_unk02a1795c(wait_events[1]);
      i32 cmd = ((Unk539420 *)this)->Pop(&command_arg);
      while (cmd != 0) {
        g_unk02a17938(operation_lock);
        switch (cmd) {
        case 1: {
          NuStrNCpy(current_path, stream_path, 0x104);
          current_offset = start_offset;
          if (stream_state == 2) {
            if (timer_id != 0) {
              g_unk02a17bfc(timer_id);
            }
            timer_id = 0;
            SqSoundBuffer *buffer = volume_sink;
            if (buffer != NULL) {
              buffer->Stop();
            }
            Unk_00539210();
          }
          stream_flags = 0;
          stream_state = 0;
          pending_bytes = 0;
          decoded_bytes = 0;
          buffer_write_position = 0;
          decoder_state = -1;
          decoder->Close();
          WAVEFORMATEX format;
          if (decoder->Open(NULL, current_path, &format) >= 0) {
            if (wave_format.samples_per_sec != format.nSamplesPerSec ||
                wave_format.channels != format.nChannels) {
              CreateBuffer((SqFormat *)&format);
            }
            decoder_state = 1;
            Unk_00539210();
          }
          break;
        }
        case 2:
          if ((i32)decoder_state >= 0) {
            if (stream_state == 2) {
              break;
            }
            Unk_00539210(current_path);
            pending_bytes = 0;
            stream_flags = 0;
            decoded_bytes = 0;
            buffer_write_position = 0;
            loop_flags = 0;
            decoder->ResetFile();
            i32 duration = buffer_seconds * 1000;
            if (duration < 2000) {
              duration = 2000;
            }
            u32 preload =
                (u32)(wave_format.avg_bytes_per_sec * duration) / 1000;
            stream_state = 1;
            decoded_bytes = decoder->SetOffset(current_offset);
            SqSoundBuffer *buffer = volume_sink;
            if (buffer != NULL) {
              buffer->SetCurrentPosition(0);
            }
            FillBuffer(preload, 2);
            buffer = volume_sink;
            if (buffer != NULL && buffer->SetCurrentPosition(0) >= 0) {
              if ((command_arg & 2) != 0) {
                stream_state = 3;
                loop_flags = command_arg;
                Unk_00539210(this);
                ((Unk539ac0 *)this)->Create();
                break;
              }
              buffer = volume_sink;
              if (buffer->Play(0, 0, 1) >= 0) {
                stream_flags = 1;
                stream_state = 2;
                loop_flags = command_arg;
                Unk_00539210(this);
                ((Unk539ac0 *)this)->Create();
                break;
              }
            }
            Unk_00539210();
            if (timer_id != 0) {
              g_unk02a17bfc(timer_id);
            }
            timer_id = 0;
          } else {
            if (timer_id != 0) {
              g_unk02a17bfc(timer_id);
            }
            timer_id = 0;
            Unk_00539210(this);
          }
          break;
        case 3: {
          if (timer_id != 0) {
            g_unk02a17bfc(timer_id);
          }
          timer_id = 0;
          SqSoundBuffer *buffer = volume_sink;
          if (buffer != NULL && buffer->Stop() >= 0) {
            Unk_00539210();
            buffer_write_position = 0;
            FillBuffer(buffer_seconds * wave_format.avg_bytes_per_sec, 3);
          }
          stream_state = 0;
          break;
        }
        case 4:
          if (stream_state == 2) {
            if (timer_id != 0) {
              g_unk02a17bfc(timer_id);
            }
            timer_id = 0;
            SqSoundBuffer *buffer = volume_sink;
            if (buffer != NULL && buffer->Stop() >= 0) {
              stream_state = 3;
              Unk_00539210(this);
            }
          }
          break;
        case 5:
          if (stream_state == 3 && volume_sink != NULL &&
              volume_sink->Play(0, 0, 1) >= 0) {
            stream_state = 2;
            stream_flags = 1;
            Unk_00539210(this);
            if (timer_id != 0) {
              g_unk02a17bfc(timer_id);
            }
            timer_id = g_unk02a17c00(500, 100, (void *)wait_events[0], 0, 0x21);
          }
          break;
        case 6:
          thread = 0;
          quitting = 1;
          break;
        }
        g_unk02a17934(operation_lock);
        cmd = ((Unk539420 *)this)->Pop(&command_arg);
        i32 volume = applied_volume;
        if (volume != requested_volume || applied_volume == 1) {
          g_unk02a17938(volume_lock);
          if (volume_sink != NULL) {
            volume_sink->SetVolume(requested_volume);
            Unk_00539210(serial, requested_volume, applied_volume);
            applied_volume = requested_volume;
          }
          g_unk02a17934(volume_lock);
        }
      }
      break;
    }
    case 0:
      if ((i32)decoder_state >= 0) {
        FillBuffer((u32)(buffer_seconds * wave_format.avg_bytes_per_sec) >> 2,
                   0);
        if (pending_bytes > 0 && stream_state == 2) {
          if (volume_sink != NULL) {
            volume_sink->Stop();
          }
          stream_state = 0;
          Unk_00539210();
          if (timer_id != 0) {
            g_unk02a17bfc(timer_id);
          }
          timer_id = 0;
        }
      }
      break;
    }
    i32 volume = applied_volume;
    if (volume != requested_volume || applied_volume == 1) {
      g_unk02a17938(volume_lock);
      if (volume_sink != NULL) {
        volume_sink->SetVolume(requested_volume);
        Unk_00539210(serial, requested_volume, applied_volume);
        applied_volume = requested_volume;
      }
      g_unk02a17934(volume_lock);
    }
  } while (quitting == 0);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0053a160
static u32 __stdcall SoundQueueThread(void *context) {
  return ((SoundQueue *)context)->Run();
}

static i32 g_unk009e7c18;

// Concrete decoder: only its constructor and size matter here.
class OggReader : public WavReader {
public:
  OggReader();
  u32 pad040[(0x338 - 0x40) / 4];
};

// FUNCTION: LEGOBATMAN 0x0053a170
SoundQueue::SoundQueue(SqSound *factory_value, i32 mode) {
  i32 counter = g_unk009e7c18;
  serial = counter;
  g_unk009e7c18 = counter + 1;
  factory = factory_value;
  active = 0;
  format_mode = mode;
  memset(&wave_format, 0, sizeof(wave_format));
  memset(stream_path, 0, 0x105);
  memset(current_path, 0, 0x105);
  wave_format.tag = 1;
  switch (format_mode) {
  case 1:
    wave_format.channels = 1;
    wave_format.samples_per_sec = 22050;
    wave_format.block_align = 1;
    wave_format.bits_per_sample = 8;
    buffer_seconds = 4;
    break;
  case 2:
    wave_format.channels = 1;
    wave_format.samples_per_sec = 22050;
    wave_format.block_align = 2;
    wave_format.bits_per_sample = 16;
    buffer_seconds = 3;
    break;
  case 3:
    wave_format.channels = 2;
    wave_format.samples_per_sec = 22050;
    wave_format.block_align = 2;
    wave_format.bits_per_sample = 8;
    buffer_seconds = 3;
    break;
  case 4:
    wave_format.channels = 2;
    wave_format.samples_per_sec = 22050;
    wave_format.block_align = 4;
    wave_format.bits_per_sample = 16;
    buffer_seconds = 3;
    break;
  case 5:
    wave_format.channels = 1;
    wave_format.samples_per_sec = 44100;
    wave_format.block_align = 2;
    wave_format.bits_per_sample = 16;
    buffer_seconds = 3;
    break;
  case 6:
    wave_format.channels = 2;
    wave_format.samples_per_sec = 44100;
    wave_format.block_align = 4;
    wave_format.bits_per_sample = 16;
    buffer_seconds = 4;
    break;
  case 7:
    wave_format.channels = 1;
    wave_format.samples_per_sec = 48000;
    wave_format.block_align = 2;
    wave_format.bits_per_sample = 16;
    buffer_seconds = 3;
    break;
  case 8:
    wave_format.channels = 2;
    wave_format.samples_per_sec = 48000;
    wave_format.block_align = 4;
    wave_format.bits_per_sample = 16;
    buffer_seconds = 3;
    break;
  }
  wave_format.avg_bytes_per_sec =
      wave_format.block_align * wave_format.samples_per_sec;
  memset(&descriptor, 0, sizeof(descriptor));
  descriptor.size = sizeof(descriptor);
  descriptor.flags = 0x10080;
  descriptor.bytes = buffer_seconds * wave_format.avg_bytes_per_sec;
  descriptor.format = &wave_format;
  SqSoundBuffer *temporary = NULL;
  volume_sink = NULL;
  wait_events[0] = wait_events[1] = -1;
  count = read_index = write_index = 0;
  decoder_state = -1;
  loop_flags = 0;
  stream_running = 0;
  requested_volume = 0;
  applied_volume = 1;
  decoder = new OggReader;
  if (decoder == NULL) {
    Unk_00539210();
  }
  stream_state = 0;
  InitializeCriticalSection((CRITICAL_SECTION *)lock);
  InitializeCriticalSection((CRITICAL_SECTION *)operation_lock);
  InitializeCriticalSection((CRITICAL_SECTION *)volume_lock);
  if (factory_value->CreateSoundBuffer(&descriptor, &temporary, NULL) >= 0) {
    if (temporary->QueryInterface(g_unk008a6ad4, (void **)&volume_sink) >= 0) {
      wait_events[0] = (i32)CreateEventA(NULL, FALSE, FALSE, NULL);
      wait_events[1] = (i32)CreateEventA(NULL, TRUE, FALSE, NULL);
      if (wait_events[0] != -1 && wait_events[1] != -1) {
        thread =
            (i32)CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)SoundQueueThread,
                              this, CREATE_SUSPENDED, (LPDWORD)&thread_id);
        if (thread != 0) {
          ResumeThread((HANDLE)thread);
          Unk_00539210();
          active = 1;
        }
      }
    }
    temporary->Release();
  }
  if (active == 0) {
    Unk_00539210();
  }
}

// FUNCTION: LEGOBATMAN 0x0053a480
// Debug report, compiled out.
static void WavDebugUnk0053a480(...) {}

// FUNCTION: LEGOBATMAN 0x0053a4b0
WavReader::WavReader() { file = 0; }

// FUNCTION: LEGOBATMAN 0x0053a4c0
HRESULT WavReader::Open(char *name, WAVEFORMATEX *wfx) { return E_FAIL; }

// FUNCTION: LEGOBATMAN 0x0053a4d0
WRFORMAT_s *WavReader::GetFormat() { return &format; }

// FUNCTION: LEGOBATMAN 0x0053a4e0
u32 WavReader::MakeFourCC(char *s) {
  return ((((s[3] << 8) | s[2]) << 8 | s[1]) << 8) | s[0];
}

// FUNCTION: LEGOBATMAN 0x0053a510
u32 WavReader::GetSize() {
  if (file != 0)
    return (data_end - data_start) * format.block_align;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0053a530
HRESULT WavReader::ResetFile() {
  if (file != 0) {
    position = data_start;
    return S_OK;
  }
  return E_FAIL;
}

// FUNCTION: LEGOBATMAN 0x0053a550
HRESULT WavReader::Close() {
  if (file != 0) {
    CloseHandle(file);
    file = 0;
    return S_OK;
  }
  return E_FAIL;
}

// FUNCTION: LEGOBATMAN 0x0053a580
i32 WavReader::SetOffset(f32 offset) {
  u32 align = format.block_align;
  position = (i32)((f32)(format.avg_bytes_per_sec / align) * offset);
  position = MAX(data_start, MIN(data_end, position));
  return format.block_align * position;
}

// FUNCTION: LEGOBATMAN 0x0053a5f0
BOOL WavReader::SetFilePointer64(HANDLE file, LONGLONG distance,
                                 LONGLONG *new_pos, DWORD method) {
  LARGE_INTEGER dist;
  LARGE_INTEGER pos;
  dist.QuadPart = distance;
  BOOL ok = SetFilePointerEx(file, dist, &pos, method);
  if (new_pos != 0)
    *new_pos = pos.QuadPart;
  return ok;
}

// FUNCTION: LEGOBATMAN 0x0053a630
WavReader::~WavReader() {
  if (file != 0) {
    CloseHandle(file);
    file = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0053a650
BOOL WavReader::FindChunk(HANDLE file, char *id, CHUNKINFO *ck) {
  u32 fourcc = MakeFourCC(id);
  DWORD read;
  LARGE_INTEGER pos;
  LARGE_INTEGER dist;
  while (ReadFile(file, ck, 8, &read, NULL) && read == 8) {
    if (ck->id == fourcc) {
      dist.QuadPart = 0;
      SetFilePointerEx(file, dist, &pos, FILE_CURRENT);
      ck->offset = pos.LowPart - base.LowPart;
      return TRUE;
    }
    dist.QuadPart = ck->size;
    if (SetFilePointerEx(file, dist, &pos, FILE_CURRENT) == -1)
      break;
  }
  return FALSE;
}

// FUNCTION: LEGOBATMAN 0x0053a710
BOOL WavReader::LeaveChunk(HANDLE file, CHUNKINFO *ck) {
  LARGE_INTEGER pos;
  LARGE_INTEGER dist;
  dist.QuadPart = (LONGLONG)ck->offset + ck->size + base.QuadPart;
  return SetFilePointerEx(file, dist, &pos, FILE_BEGIN) != -1;
}

// FUNCTION: LEGOBATMAN 0x0053a760
HRESULT WavReader::Open(nudathdr_s *hdr, char *name, WAVEFORMATEX *wfx) {
  struct {
    u32 riff;
    u32 size;
    u32 wave;
  } riff;
  DWORD read;
  CHUNKINFO ck;
  file = 0;
  base.QuadPart = 0;
  if (hdr != NULL) {
    u32 size;
    if (Unk006ddac0(hdr, name, &base, &size)) {
      WavDebugUnk0053a480(name);
      file = CreateFileA(hdr->file_name, GENERIC_READ, FILE_SHARE_READ, NULL,
                         OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
      if (file != INVALID_HANDLE_VALUE)
        SetFilePointer64(file, base.QuadPart, NULL, FILE_BEGIN);
      else {
        WavDebugUnk0053a480(hdr->file_name);
      }
    }
  } else {
    WavDebugUnk0053a480(name);
    file =
        CreateFileA(name, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                    FILE_FLAG_SEQUENTIAL_SCAN | FILE_ATTRIBUTE_READONLY, NULL);
  }
  if (file != INVALID_HANDLE_VALUE) {
    if (ReadFile(file, &riff, 12, &read, NULL) && read == 12 &&
        riff.riff == 0x46464952 && riff.wave == 0x45564157 &&
        FindChunk(file, "fmt ", &ck) && ck.size >= 16) {
      memset(&format, 0, sizeof(WAVEFORMATEX));
      if (ReadFile(file, &format, 16, &read, NULL) && read == 16) {
        format.cb_size = 0;
        if (wfx != NULL)
          *wfx = *(WAVEFORMATEX *)&format;
        if (format.format_tag == 1) {
          LeaveChunk(file, &ck);
          if (FindChunk(file, "data", &ck)) {
            data_offset = ck.offset;
            data_size = ck.size;
            if (ck.size != 0) {
              data_end = (i32)ck.size / format.block_align - 1;
              data_start = 0;
              position = 0;
              return S_OK;
            }
          }
        }
      }
    }
    CloseHandle(file);
    file = 0;
    return E_FAIL;
  }
  WavDebugUnk0053a480(name);
  return E_FAIL;
}

// FUNCTION: LEGOBATMAN 0x0053a990
HRESULT WavReader::Read(u8 *buf, u32 size, u32 *read) {
  if (file != 0) {
    i32 blocks = size / format.block_align;
    if (blocks >= data_end - position)
      blocks = data_end - position;
    i32 amount = blocks * format.block_align;
    i32 offset = position * format.block_align;
    if ((u32)amount != size) {
      WavDebugUnk0053a480();
      WavDebugUnk0053a480(size, amount);
    }
    DWORD got;
    if (SetFilePointer64(file, base.QuadPart + (i64)offset + data_offset, NULL,
                         FILE_BEGIN)) {
      if (ReadFile(file, buf, amount, &got, NULL) && (u32)amount == got) {
        if (read != 0)
          *read = got;
        position += blocks;
        return S_OK;
      }
      WavDebugUnk0053a480();
      WavDebugUnk0053a480(amount);
      WavDebugUnk0053a480(got);
      WavDebugUnk0053a480(size);
    } else {
      WavDebugUnk0053a480();
      WavDebugUnk0053a480(offset);
      WavDebugUnk0053a480(data_offset);
      WavDebugUnk0053a480(GetSize());
    }
  }
  if (read != 0)
    *read = 0;
  return E_FAIL;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_0053a4b0(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}

// SYNTHETIC: LEGOBATMAN 0x0053aac0 WavReader::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x0053ab00
void Unk_0053ab00(void) {}
