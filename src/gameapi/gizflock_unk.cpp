// gameapi/gizflock_unk.cpp: flock_extras config parser, between rtleditor.cpp
// and listman_gen.cpp; Mac puts it in the GizFlock file. File name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "gameobject_unk.h"
#include "gizmo_unk.h"
#include "sfx_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00665780
static f32 NuFabs(f32 f);

// FUNCTION: LEGOBATMAN 0x006657a0
f32 FUN_006657a0(f32 x, f32 a, f32 b) {
  if (x > 0.0f)
    x = a;
  else
    x = b;
  return x;
}

// FUNCTION: LEGOBATMAN 0x006657d0
f32 NuSinApproxRad_006657d0(f32 angle) {
  f32 t;
  f64 x2;
  f64 x3;
  f64 x5;
  f64 x7;
  f64 x9;

  t = (f32)(angle + 1.5707963705062866);
  angle = NuFabs(t);
  t = (f32)(angle - 3.1415927410125732);
  if (t > 0.0f) {
    angle = (f32)(6.2831854820251465 - angle);
  }
  t = -angle;
  if (t > 0.0f) {
    angle = t;
  }
  angle = (f32)(angle - 1.5707963705062866);
  x2 = angle * angle;
  x3 = angle * x2;
  x5 = x3 * x2;
  x7 = x5 * x2;
  x9 = x7 * x2;
  return angle + (x3 * -0.16666657f) + (x5 * 0.0083330255f) +
         (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

#define POW2(x) ((x) * (x))
#define POW3(x) ((x) * POW2(x))
#define POW4(x) (POW2(x) * POW2(x))
#define POW5(x) (POW2(x) * POW3(x))
extern "C" f32 NuFmin(f32 a, f32 b);
extern "C" f32 NuFmax(f32 a, f32 b);

// FUNCTION: LEGOBATMAN 0x006658a0
f32 NuASinRad_006658a0(f32 sin) {
  f32 abs;
  union {
    f32 value;
    u32 bits;
  } magnitude;
  magnitude.value = sin;
  magnitude.bits &= 0x7fffffff;
  abs = magnitude.value;
  f32 sqrt = NuFsqrt(1.0f - sin * sin);
  f32 a = NuFmin(sqrt, abs);
  f32 b = NuFmax((((abs - 0.70710677f) * 3.40282e+38f) < 1.0f
                      ? ((abs - 0.70710677f) * 3.40282e+38f)
                      : 1.0f),
                 -1.0f);
  f32 c = NuFmin(sin * 3.40282e+38f, 1.0f);
  c = NuFmax(c, -1.0f);
  f32 d = b * c + c;
  return (d * 0.785398f + (-1.0f * (b * c * a)) +
          (-0.166667f * (b * c * a) * POW2(b * c * a)) +
          (-0.075f * POW2(b * c * a) * POW3(b * c * a)) +
          (-0.0446429f * POW3(b * c * a) * POW4(b * c * a)) +
          (-0.0303819f * POW4(b * c * a) * POW5(b * c * a)));
}

// FUNCTION: LEGOBATMAN 0x006659f0
f32 FUN_006659f0(f32 angle) {
  angle = (f32)(angle + 1.5707963705062866);
  return NuSinApproxRad_006657d0(angle);
}

// FUNCTION: LEGOBATMAN 0x00665a10
f32 FUN_00665a10(f32 sin) {
  f32 r = (f32)(1.5707963705062866 - NuASinRad_006658a0(sin));
  return r;
}

// FUNCTION: LEGOBATMAN 0x00665a40
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00665a60
f32 FUN_00665a60(f32 x) {
  x *= x;
  return x;
}
// FUNCTION: LEGOBATMAN 0x00665a70
static __declspec(noinline) f32 FUN_00665a70(void) {
  f32 r = (f32)(NuRandFloat() * 2.0f - 1.0);
  return r;
}

// Keeps FUN_00665a70 alive and static; no caller is known.
f32 Unk_InlineUser_00665a70(void) { return FUN_00665a70(); }

// FUNCTION: LEGOBATMAN 0x00665a90
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x00665ab0
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x00665a30
static void NuVecZeroInline(f32 *v);
// FUNCTION: LEGOBATMAN 0x00665ad0
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x00665af0
static f32 NuVecDotInline(f32 *a, f32 *b);

#include <math.h>

static __forceinline f32 FlockSq(f32 x) { return x * x; }

// FUNCTION: LEGOBATMAN 0x00665b10
f32 NuSqrtSafe(f32 x) {
  if (x <= 0.000001f) {
    return 0.0f;
  }
  return (f32)sqrt(x);
}

// FUNCTION: LEGOBATMAN 0x00665b40
static f32 NuVecMagSqrInline(f32 *v);

static __forceinline void FlockVecSub(f32 *out, f32 *a, f32 *b) {
  out[0] = a[0] - b[0];
  out[1] = a[1] - b[1];
  out[2] = a[2] - b[2];
}

static __forceinline f32 FlockVecMagSqr(f32 *v) {
  return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

// FUNCTION: LEGOBATMAN 0x00665b70
static f32 NuVecDistSqrUnk(f32 *v0, f32 *v1, f32 *d) {
  f32 dist[3];
  if (d != 0) {
    FlockVecSub(d, v0, v1);
    return FlockVecMagSqr(d);
  } else {
    FlockVecSub(dist, v0, v1);
    return FlockVecMagSqr(dist);
  }
}

// Keeps NuVecDistSqrUnk alive and static until its caller is in this file.
f32 Unk_InlineUser_00665b70(f32 *a, f32 *b, f32 *d) {
  return NuVecDistSqrUnk(a, b, d) + NuVecDistSqrUnk(b, a, d);
}

typedef struct nufpar_s NUFPAR;

f32 NuFParGetFloat(NUFPAR *parser);

typedef struct GIZFLOCKEXTRA_s {
  u32 pad0;
  f32 anim_speed; // 0x04
} GIZFLOCKEXTRA;

// GLOBAL: LEGOBATMAN 0x00ad258c
extern GIZFLOCKEXTRA *g_unk00ad258c;

extern u8 g_unk00ad2590;

extern "C" f64 FUN_00742510(f64 x);

// FUNCTION: LEGOBATMAN 0x00665c00
static f32 NuVec3NormaliseUnk(const f32 *src, f32 *dst) {
  f32 len2 = src[0] * src[0] + src[1] * src[1] + src[2] * src[2];
  f32 len = NuSqrtSafe(len2);
  f32 scale;
  if (len > 0.000001f) {
    scale = 1.0f / len;
  } else {
    scale = 0.0f;
  }
  dst[0] = src[0] * scale;
  dst[1] = src[1] * scale;
  dst[2] = src[2] * scale;
  return len;
}

// Keeps NuVec3NormaliseUnk alive and static until its caller (0x00667c60) is in
// this file.
f32 Unk_InlineUser_00665c00(const f32 *src, f32 *dst) {
  return NuVec3NormaliseUnk(src, dst);
}

// FUNCTION: LEGOBATMAN 0x00665c90
static __declspec(noinline) void FUN_00665c90(f32 *out, f32 *in, f32 angle) {
  f32 c = NuSinApproxRad_006657d0((f32)(angle + (f64)1.5707964f));
  f32 s = NuSinApproxRad_006657d0(angle);
  f32 x = in[0] * c + in[2] * s;
  out[2] = in[2] * c - in[0] * s;
  out[0] = x;
  out[1] = in[1];
}

// Keeps FUN_00665c90 alive and static; no caller is known.
void Unk_InlineUser_00665c90(f32 *out, f32 *in, f32 angle) {
  FUN_00665c90(out, in, angle);
}

// FUNCTION: LEGOBATMAN 0x00665d00
static __declspec(noinline) void FUN_00665d00(f32 *out, f32 *in, f32 s, f32 c) {
  f32 x = in[0] * c + in[2] * s;
  out[2] = in[2] * c - in[0] * s;
  out[0] = x;
  out[1] = in[1];
}

// Keeps FUN_00665d00 alive and static; no caller is known.
void Unk_InlineUser_00665d00(f32 *out, f32 *in, f32 s, f32 c) {
  FUN_00665d00(out, in, s, c);
}

// FUNCTION: LEGOBATMAN 0x00665dc0
static __declspec(noinline) void FUN_00665dc0(f32 *out, f32 *in) {
  out[0] = -in[0];
  out[2] = -in[2];
}

// FUNCTION: LEGOBATMAN 0x00665d40
static __declspec(noinline) void FUN_00665d40(f32 *out, f32 *in) {
  out[0] = -in[2];
  out[1] = 0.0f;
  out[2] = in[0];
}

// Keeps FUN_00665d40 alive and static; no caller is known.
void Unk_InlineUser_00665d40(f32 *out, f32 *in) { FUN_00665d40(out, in); }

// FUNCTION: LEGOBATMAN 0x00665d60
static __declspec(noinline) void FUN_00665d60(f32 *out, f32 *in) {
  out[0] = in[2];
  out[1] = 0.0f;
  out[2] = -in[0];
}

// Keeps FUN_00665d60 alive and static; no caller is known.
void Unk_InlineUser_00665d60(f32 *out, f32 *in) { FUN_00665d60(out, in); }

// FUNCTION: LEGOBATMAN 0x00665d80
static __declspec(noinline) void FUN_00665d80(f32 *out, f32 *a, f32 *b) {
  out[0] = a[0] + b[0];
  out[2] = a[2] + b[2];
}

// Keeps FUN_00665d80 alive and static; no caller is known.
void Unk_InlineUser_00665d80(f32 *out, f32 *a, f32 *b) {
  FUN_00665d80(out, a, b);
}

// FUNCTION: LEGOBATMAN 0x00665da0
static __declspec(noinline) void FUN_00665da0(f32 *out, f32 *a, f32 *b) {
  out[0] = a[0] - b[0];
  out[2] = a[2] - b[2];
}

// Keeps FUN_00665da0 alive and static; no caller is known.
void Unk_InlineUser_00665da0(f32 *out, f32 *a, f32 *b) {
  FUN_00665da0(out, a, b);
}

// Keeps FUN_00665dc0 alive and static; no caller is known.
void Unk_InlineUser_00665dc0(f32 *out, f32 *in) { FUN_00665dc0(out, in); }

// FUNCTION: LEGOBATMAN 0x00665dd0
static __declspec(noinline) void FUN_00665dd0(f32 *out, f32 *in, f32 s) {
  out[0] = in[0] * s;
  out[2] = in[2] * s;
}

// Keeps FUN_00665dd0 alive and static; no caller is known.
void Unk_InlineUser_00665dd0(f32 *out, f32 *in, f32 s) {
  FUN_00665dd0(out, in, s);
}

// FUNCTION: LEGOBATMAN 0x00665df0
static __declspec(noinline) f32 FUN_00665df0(f32 *a, f32 *b) {
  f32 r = a[0] * b[0] + a[2] * b[2];
  return r;
}

// Keeps FUN_00665df0 alive and static; no caller is known.
f32 Unk_InlineUser_00665df0(f32 *a, f32 *b) { return FUN_00665df0(a, b); }

// FUNCTION: LEGOBATMAN 0x00665e10
static __declspec(noinline) f32 FUN_00665e10(f32 *v) {
  f32 r = v[0] * v[0] + v[2] * v[2];
  return r;
}

// Keeps FUN_00665e10 alive and static; no caller is known.
f32 Unk_InlineUser_00665e10(f32 *v) { return FUN_00665e10(v); }

// FUNCTION: LEGOBATMAN 0x00665e30
static __declspec(noinline) f32 FUN_00665e30(f32 *in, f32 *out) {
  f32 len2 = in[0] * in[0] + in[2] * in[2];
  f32 len = NuSqrtSafe(len2);
  f32 scale;
  if (len > 0.000001f) {
    scale = 1.0f / len;
  } else {
    scale = 0.0f;
  }
  out[0] = in[0] * scale;
  out[2] = in[2] * scale;
  return len;
}

// Keeps FUN_00665e30 alive and static; no caller is known.
f32 Unk_InlineUser_00665e30(f32 *in, f32 *out) { return FUN_00665e30(in, out); }

// FUNCTION: LEGOBATMAN 0x00665eb0
static __declspec(noinline) void FUN_00665eb0(f32 *out, f32 *in, f32 s, f32 c) {
  f32 x = in[0] * c + in[2] * s;
  out[2] = in[2] * c - in[0] * s;
  out[0] = x;
}

// Keeps FUN_00665eb0 alive and static; no caller is known.
void Unk_InlineUser_00665eb0(f32 *out, f32 *in, f32 s, f32 c) {
  FUN_00665eb0(out, in, s, c);
}

// FUNCTION: LEGOBATMAN 0x00665ee0
void SetUnk00ad2590(u8 v) { g_unk00ad2590 = v; }

// GLOBAL: LEGOBATMAN 0x00ad2594
extern u16 g_unk00ad2594;

// FUNCTION: LEGOBATMAN 0x00665ef0
void SetUnk00ad2594(u16 v) { g_unk00ad2594 = v; }

extern u8 g_unk00ad2591;

// FUNCTION: LEGOBATMAN 0x00665f00
void FUN_00665f00(u8 v) { g_unk00ad2591 = v; }

struct Unk6665f10Inner {
  char pad0[0x34];
  struct {
    void *ptr;
    i32 extra;
  } ents[1];
  char pad1[0x5c - 0x3c];
  u8 count;
};
struct Unk665f10 {
  char pad0[0x4818];
  Unk6665f10Inner *inner;
};
extern void NuGScnRemove(void *p);

// FUNCTION: LEGOBATMAN 0x00665f10
void FUN_00665f10(Unk665f10 *o) {
  if (o != 0) {
    Unk6665f10Inner *in = o->inner;
    if (in != 0) {
      for (i32 i = 0; i < in->count; i++) {
        if (in->ents[i].ptr != 0) {
          NuGScnRemove(in->ents[i].ptr);
          in->ents[i].ptr = 0;
        }
      }
    }
  }
}

// keyword "anim_speed" in table 0x00967db8
// FUNCTION: LEGOBATMAN 0x00665f60
void GizFlock_Config_anim_speed(NUFPAR *parser) {
  g_unk00ad258c->anim_speed = NuFParGetFloat(parser);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_gizflock_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
  NuVecZeroInline(v + 80);
}

// The gizmo callbacks (Mac GizFlock_*), named by their RegisterGizmo
// 0x66c150 slot.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct GIZFLOCKCREATURE_s {
  u8 pad0[0x38];
} GIZFLOCKCREATURE;

// Editor waypoints of a flock, 0x60 bytes each.
typedef struct GIZFLOCKPOINT_s {
  nuvec_s pos;    // 0x00
  nuvec_s v0c;    // 0x0c
  f32 f18;        // 0x18
  u8 type;        // 0x1c
  u8 flags;       // 0x1d, 1 moved to the end
  u16 pad1e;      // 0x1e
  u32 name[0x10]; // 0x20
} GIZFLOCKPOINT;

typedef struct sGizFlock {
  char name[0x10];             // 0x00
  GIZFLOCKCREATURE *creatures; // 0x10
  u16 creature_count;          // 0x14
  u16 pad16;
  u32 flags_lo : 16;     // 0x18
  u32 extra_special : 1; // 0x18 bit 16
  u32 char_special : 1;  // 0x18 bit 17
  u32 flags_hi : 14;
  nuvec_s position; // 0x1c
  u8 pad28[0x2c - 0x28];
  f32 f2c; // 0x2c
  u8 pad30[0x34 - 0x30];
  f32 f34[4]; // 0x34
  f32 f44[4]; // 0x44
  u16 w54;    // 0x54
  u16 pad56;
  f32 f58[5]; // 0x58
  f32 f6c[5]; // 0x6c
  f32 f80;    // 0x80
  u8 pad84[0x90 - 0x84];
  f32 f90;               // 0x90
  nuvec_s v94;           // 0x94
  f32 fa0;               // 0xa0
  GIZFLOCKPOINT *points; // 0xa4
  u16 point_count;       // 0xa8
  u16 padaa;
  void *pac; // 0xac
  u8 padb0[0xb4 - 0xb0];
  f32 fb4;              // 0xb4
  f32 fb8;              // 0xb8
  nuhspecial_s special; // 0xbc
  f32 anim_speed;       // 0xc8
  u8 padcc[0xd0 - 0xcc];
  u16 char_id; // 0xd0
  u8 padd2[0x188 - 0xd2];
  f32 f188; // 0x188
  f32 f18c; // 0x18c
  u8 b190;  // 0x190
  u8 b191;  // 0x191
  u8 pad192[2];
  nuvec_s v194; // 0x194
  f32 f1a0;     // 0x1a0
  nuvec_s v1a4; // 0x1a4
  nuvec_s v1b0; // 0x1b0
  u16 w1bc;     // 0x1bc
  u8 pad1be[0x1c4 - 0x1be];
  nuvec_s v1c4; // 0x1c4
  u16 b0 : 1;
  u16 active : 1;    // 0x1d0 bit 1
  u16 triggered : 1; // 0x1d0 bit 2
  u16 finished : 1;  // 0x1d0 bit 3
  u16 b4 : 1;        // 0x1d0 bit 4
  u8 pad1d2[0x1d4 - 0x1d2];
} GIZFLOCK;

typedef struct GIZFLOCKEXTRASCENE_s {
  nugscn_s *scene; // 0x00
  f32 anim_speed;  // 0x04
} GIZFLOCKEXTRASCENE;

struct sGizFlockSys {
  GIZFLOCK *flocks; // 0x00
  u16 count;        // 0x04
  u16 pad6;
  GIZFLOCKCREATURE *creatures; // 0x08
  GIZFLOCK *dyn_flocks;        // 0x0c
  u16 dyn_count;               // 0x10
  u16 pad12;
  GIZFLOCKCREATURE *dyn_creatures; // 0x14
  GIZFLOCKPOINT *points;           // 0x18
  u16 point_count;                 // 0x1c
  u16 pad1e;
  GIZFLOCKPOINT *points_end; // 0x20
  u16 moved_count;           // 0x24
  u16 pad26;
  GIZFLOCKPOINT *points_top; // 0x28
  u16 w2c;                   // 0x2c
  u16 pad2e;
  void *p30;                    // 0x30
  GIZFLOCKEXTRASCENE extras[5]; // 0x34
  u8 extra_count;               // 0x5c
  u8 pad5d;
  u16 dyn_flock_cap;    // 0x5e
  u16 dyn_creature_cap; // 0x60
  u16 dyn_point_cap;    // 0x62
};

typedef struct GIZFLOCKPROGRESS_s {
  u32 a0[1]; // 0x00
  u32 a4[1]; // 0x04
  u32 a8[1]; // 0x08
  u32 ac[1]; // 0x0c
} GIZFLOCKPROGRESS;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

i32 NuSpecialExistsFn(nuhspecial_s *special);

#include "../nu2api/nufile/nufpar.h"

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
nugscn_s *NuGScnRead(variptr_u *buf, variptr_u buf_end, char *path);
// GLOBAL: LEGOBATMAN 0x00967db8
extern void *g_unk00967db8[];

// FUNCTION: LEGOBATMAN 0x00665f80
void GizFlock_ConfigureExtras(WORLDINFO_s *world, const char *config,
                              u32 load_swarm) {
  sGizFlockSys *sys;
  NUFPAR *parser;
  i32 inside;
  char path[0x40];

  if (world == 0)
    return;
  sys = world->gizflock_sys;
  if (sys == 0 || config == 0)
    return;
  parser = NuFParCreateMem("flock_extras", (char *)config, 0xffff);
  if (parser == 0)
    return;
  inside = 0;
  NuFParPushCom(parser, g_unk00967db8);
  while (NuFParGetLine(parser)) {
    if (NuFParGetWord(parser) == 0)
      continue;
    g_unk00ad258c = (GIZFLOCKEXTRA *)&sys->extras[sys->extra_count];
    if (inside) {
      if (NuStrICmp(parser->word_buf, "flock_extra_end") == 0) {

        inside = 0;
        ++sys->extra_count;
        if (sys->extra_count >= 5)
          break;
      } else if (NuStrICmp(parser->word_buf, "name") == 0) {
        if (NuFParGetWord(parser) != 0) {
          NuStrCpy(path, "stuff\\extra\\");
          NuStrCat(path, parser->word_buf);
          NuStrCat(path, ".gsc");
          if (NuStrICmp(parser->word_buf, "BatSwarm") == 0)
            load_swarm = 0;
          world->buf104.addr = (world->buf104.addr + 3) & ~3;
          *(nugscn_s **)g_unk00ad258c =
              NuGScnRead(&world->buf104, world->bufEnd108, path);
        }
      } else {
        NuFParInterpretWord(parser);
      }
    } else if (NuStrICmp(parser->word_buf, "flock_extra_start") == 0) {
      inside = 1;
      GIZFLOCKEXTRA *e = g_unk00ad258c;
      e->anim_speed = 0.0f;
      e->pad0 = 0;
    }
  }
  NuFParDestroy(parser);
  if (load_swarm != 0 && sys->extra_count < 5) {
    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    sys->extras[sys->extra_count].scene = NuGScnRead(
        &world->buf104, world->bufEnd108, "stuff\\extra\\BatSwarm.gsc");
    sys->extras[sys->extra_count].anim_speed = 24.0f;
    sys->extra_count++;
  }
}

// FUNCTION: LEGOBATMAN 0x006661b0
i32 Unk006661b0(char *world, nuhspecial_s *special, char *name) {
  char *sys;
  i32 i;
  if (world == NULL || (sys = *(char **)(world + 0x4818)) == NULL) {
    return 0;
  }
  for (i = 0; i < (i32) * (u8 *)(sys + 0x5c); i++) {
    NuSpecialFind(*(nugscn_s **)(sys + 0x34 + i * 8), special, name, 1);
    if (NuSpecialExistsFn(special)) {
      return 1;
    }
  }
  return 0;
}

struct Ent006662d0 {
  char pad0[0x20];
  char name[0x40];
};
struct List006662d0 {
  char pad0[0x18];
  Ent006662d0 *a;
  u16 a_count;
  char pad1e[0x28 - 0x1e];
  Ent006662d0 *b;
  u16 b_count;
};
WORLDINFO_s *WorldInfo_CurrentlyActive(void);

// FUNCTION: LEGOBATMAN 0x00666220
GIZFLOCK *GizFlock_FindByName(const char *name) {
  WORLDINFO_s *wi = WorldInfo_CurrentlyActive();
  sGizFlockSys *sys;
  if (wi == NULL || (sys = *(sGizFlockSys **)((char *)wi + 0x4818)) == NULL) {
    return NULL;
  }
  i32 i;
  for (i = 0; i < sys->count; i++) {
    if (NuStrCmp(sys->flocks[i].name, name) == 0) {
      return &sys->flocks[i];
    }
  }
  for (i = 0; i < sys->dyn_count; i++) {
    if (NuStrCmp(sys->dyn_flocks[i].name, name) == 0) {
      return &sys->dyn_flocks[i];
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006662d0
Ent006662d0 *GizFlock_FindAntinodeByName(char *name) {
  WORLDINFO_s *wi = WorldInfo_CurrentlyActive();
  List006662d0 *l;
  i32 i;
  if (wi != 0) {
    l = *(List006662d0 **)((char *)wi + 0x4818);
    if (l != 0) {
      for (i = 0; i < l->a_count; i++) {
        if (NuStrCmp(l->a[i].name, name) == 0) {
          return &l->a[i];
        }
      }
      for (i = 0; i < l->b_count; i++) {
        if (NuStrCmp(l->b[i].name, name) == 0) {
          return &l->b[i];
        }
      }
      return 0;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00666380
void GizFlock_ActivateAntinode(char *p, int on) {
  if (p) {
    if (on)
      p[0x1d] |= 4;
    else
      p[0x1d] &= ~4;
  }
}

struct Entry006663a0 {
  u32 pos[3];
  char pad0[0x18 - 12];
  f32 val;
  u8 b1c;
  u8 b1d;
  char pad1[0x60 - 0x1e];
};

struct Pool006663a0 {
  char pad0[4];
  u16 enabled;
  char pad1[0x28 - 6];
  Entry006663a0 *entries;
  u16 used;
  char pad2[0x62 - 0x2e];
  u16 capacity;
};

struct Owner006663a0 {
  char pad0[0x4818];
  Pool006663a0 *pool;
};

// FUNCTION: LEGOBATMAN 0x006663a0
Entry006663a0 *GizFlock_AddDynamicAntinodeSphere(Owner006663a0 *o,
                                                 Entry006663a0 *src, f32 val) {
  Pool006663a0 *p;
  if (o && (p = o->pool) && p->enabled && p->used < p->capacity) {
    Entry006663a0 *e = &p->entries[p->used++];
    e->b1d = 0xc;
    e->b1c = 0;
    e->pos[0] = src->pos[0];
    e->pos[1] = src->pos[1];
    e->pos[2] = src->pos[2];
    e->val = val;
    return e;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00666400
i32 GizFlock_GetMaxGizmos(void *world_ptr) {
  return ((WORLDINFO_s *)world_ptr)->current_level->max_flocks;
}

// FUNCTION: LEGOBATMAN 0x00666420
void GizFlock_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                        void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world == NULL)
    return;
  for (i32 i = 0; i < world->gizflock_sys->count; i++) {
    if (NuStrLen(world->gizflock_sys->flocks[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->gizflock_sys->flocks[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x00666490
i32 Unk_00666490(i32 a) { return a; }

// FUNCTION: LEGOBATMAN 0x006664a0
GIZFLOCK *GizFlock_FindByName(const char *name, WORLDINFO_s *world) {
  i32 i;
  for (i = 0; i < world->gizflock_sys->count; i++) {
    if (NuStrICmp(world->gizflock_sys->flocks[i].name, name) == 0)
      return &world->gizflock_sys->flocks[i];
  }
  for (i = 0; i < world->gizflock_sys->dyn_count; i++) {
    if (NuStrICmp(world->gizflock_sys->dyn_flocks[i].name, name) == 0)
      return &world->gizflock_sys->dyn_flocks[i];
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00666560
char *GizFlock_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((GIZFLOCK *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x00666570
i32 GizFlock_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
  if (gizmo != NULL && gizmo->object != NULL) {
    GIZFLOCK *flock = (GIZFLOCK *)gizmo->object;
    if (flock->active || b != 0) {
      switch (output) {
      case 0:
        if (flock->triggered)
          return 1;
        break;
      case 1:
        if (flock->finished)
          return 1;
        break;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006665c0
char *GizFlock_GetOutputName(GIZMO *gizmo, i32 output) {
  switch (output) {
  case 0:
    return "Triggered";
  case 1:
    return "Finished";
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006665e0
i32 GizFlock_GetNumOutputs(GIZMO *gizmo) { return 2; }

// FUNCTION: LEGOBATMAN 0x006665f0
nuvec_s *GizFlock_GetPos(GIZMO *gizmo) {
  if (gizmo != NULL && gizmo->object != NULL)
    return &((GIZFLOCK *)gizmo->object)->position;
  return NULL;
}

i32 edSpline_GetNumSplines(char *p);
i32 edSpline_GetSplineType(char *p, i32 i);
i16 *edSpline_GetSplinePtr(char *p, i32 i);
extern i32 g_unk00ad1fd0;

// FUNCTION: LEGOBATMAN 0x00666610
void GizFlock_CalcSplineLengths(char *p) {
  if (p != 0) {
    char *s = *(char **)(p + 0x4818);
    if (s != 0) {
      u32 n = edSpline_GetNumSplines(p);
      f32 *acc = *(f32 **)(s + 0x30);
      for (u32 i = 0; i < n; i++) {
        if (edSpline_GetSplineType(p, i) == g_unk00ad1fd0) {
          i16 *e = edSpline_GetSplinePtr(p, i);
          *acc++ = 0.0f;
          if (e[0] > 1) {
            for (u32 j = 0; j < (u32)(e[0] - 1);) {
              i32 st = e[1];
              char *base = *(char **)(e + 4);
              f32 *a = (f32 *)(base + st * j);
              j++;
              f32 *b = (f32 *)(base + st * j);
              f32 d[3];
              d[0] = b[0] - a[0];
              d[1] = b[1] - a[1];
              d[2] = b[2] - a[2];
              f64 dx = d[0];
              *acc++ = NuSqrtSafe(dx * dx + d[1] * d[1] + d[2] * d[2]);
            }
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00666750
void GizFlockSpline_SetLengthPtr(char *p, i32 *q) {
  if (p != 0) {
    char *s = *(char **)(p + 0x4818);
    if (s != 0) {
      u32 n = edSpline_GetNumSplines(p);
      i32 acc = *(i32 *)(s + 0x30);
      for (u32 i = 0; i < n; i++) {
        if (edSpline_GetSplineType(p, i) == g_unk00ad1fd0) {
          i16 *e = edSpline_GetSplinePtr(p, i);
          if ((i16 *)q[0] == e) {
            q[1] = acc;
            return;
          }
          acc += *e * 4;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006667c0
i32 FUN_006667c0(i16 **p) { return **p; }

struct Unk006667f0Hdr {
  i16 count;
  i16 stride;
  char pad4[4];
  char *data;
};

struct Unk006667f0Spline {
  Unk006667f0Hdr *hdr;
  f32 *lens;
};

// FUNCTION: LEGOBATMAN 0x006667d0
char *FUN_006667d0(Unk006667f0Spline *s, i32 i) {
  Unk006667f0Hdr *h = s->hdr;
  return h->data + h->stride * i;
}

// FUNCTION: LEGOBATMAN 0x006667f0
void FUN_006667f0(Unk006667f0Spline *s, f32 *out, i32 i) {
  f32 zero = 0.0f;
  i32 n = i + 1;
  Unk006667f0Hdr *h = s->hdr;
  if (n == h->count)
    n = 0;
  f32 *len = &s->lens[n];
  if (*len > zero) {
    f32 *p0 = (f32 *)(h->data + h->stride * i);
    f32 *p1 = (f32 *)(h->data + h->stride * n);
    out[0] = p1[0] - p0[0];
    out[1] = p1[1] - p0[1];
    out[2] = p1[2] - p0[2];
    f32 inv = 1.0f / *len;
    out[0] *= inv;
    out[1] *= inv;
    out[2] *= inv;
  } else {
    out[2] = zero;
    out[1] = zero;
    out[0] = zero;
  }
}

struct FlockRawVec3 {
  u32 x, y, z;
};
struct FlockVecF {
  f32 x, y, z;
};

// Advance along the spline from segment *seg / fraction *frac by dist; writes
// the position to pos. Returns 1 when the end is reached without wrapping.
// FUNCTION: LEGOBATMAN 0x00666890
i32 FUN_00666890(Unk006667f0Spline *s, f32 *pos, i32 *seg, f32 *frac, f32 dist,
                 i32 wrap) {

  i32 n = 1 + *seg;
  i32 count = s->hdr->count;

  f32 *temp15;
  if (n == count)
    n = 0;
  f32 zero = 0.0f;
  f32 *len;
  f32 d = *frac * s->lens[n];
  dist = d + dist;
  while (dist > s->lens[n]) {
    dist = dist - s->lens[n];
    n++;
    if (n == count) {
      if (wrap == 0) {
        *frac = 1.0f;
        *(FlockRawVec3 *)pos =
            *(FlockRawVec3 *)(s->hdr->data + s->hdr->stride * (*seg + 1));
        return 1;
      }
      n = 0;
    }
    (*seg)++;
    if (*seg == count)
      *seg = 0;
  }
  len = &s->lens[n];
  if (*len > 0.0f) {
    *frac = dist / *len;
    *(FlockRawVec3 *)pos =
        *(FlockRawVec3 *)(s->hdr->data + s->hdr->stride * *seg);
    f32 *p1 = (f32 *)(s->hdr->data + s->hdr->stride * n);
    f32 df[3];
    df[0] = p1[0] - pos[0];
    df[1] = p1[1] - pos[1];
    df[2] = p1[2] - pos[2];
    dist = *frac;
    df[0] *= dist;
    df[1] *= dist;
    df[2] *= dist;
    pos[0] += df[0];
    pos[1] = pos[1] + df[1];
    pos[2] += df[2];
    return 0;
  }
  *frac = zero;
  *(FlockRawVec3 *)pos =
      *(FlockRawVec3 *)(s->hdr->data + s->hdr->stride * *seg);
  return 0;
}

#include <stdlib.h>

struct GameObject_s;
struct MINIANIMPACKET_s;
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 flags);
void ResetMiniAnimPacket(MINIANIMPACKET_s *packet, i32 animation);

// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;
// GLOBAL: LEGOBATMAN 0x00961a54
extern i16 g_unk00961a54;

struct FlockInitCreature {
  nuvec_s pos; // 0x00
  nuvec_s vel; // 0x0c
  f32 f18;     // 0x18
  f32 f1c;     // 0x1c
  u8 pad20[4];
  f32 f24; // 0x24
  u8 b28;  // 0x28
  u8 b29;  // 0x29
  u8 pad2a[2];
  f32 f2c; // 0x2c
  f32 f30; // 0x30
  f32 f34; // 0x34
};

struct FlockInitView {
  u8 pad00[0x10];
  FlockInitCreature *creatures; // 0x10
  u16 count;                    // 0x14
  u8 pad16[2];
  u32 flags;      // 0x18
  nuvec_s pos;    // 0x1c
  nuvec_s center; // 0x28
  f32 f34[4];     // 0x34
  u8 pad44[0x28];
  f32 f6c; // 0x6c
  u8 pad70[0xc];
  f32 f7c; // 0x7c
  u8 pad80[4];
  f32 f84;     // 0x84
  u32 i88;     // 0x88
  u32 i8c;     // 0x8c
  f32 f90;     // 0x90
  nuvec_s v94; // 0x94
  u8 padA0[0xc];
  Unk006667f0Spline spline; // 0xac
  u8 padB4[4];
  f32 fb8; // 0xb8
  u8 padBC[0x10];
  f32 anim_time; // 0xcc
  u8 padD0[4];
  u8 packets[5][0x24]; // 0xd4
  u8 pad188[8];
  u8 kind; // 0x190
  u8 pad191[3];
  nuvec_s v194;  // 0x194
  f32 f1a0;      // 0x1a0
  f32 f1a4;      // 0x1a4
  f32 f1a8;      // 0x1a8
  f32 f1ac;      // 0x1ac
  nuvec_s v1b0;  // 0x1b0
  u16 hit_count; // 0x1bc
  u8 pad1be[0x12];
  u16 b0 : 1; // 0x1d0
  u16 active : 1;
  u16 triggered : 1;
  u16 finished : 1;
  u16 b4 : 1;
};

#define FLOCK_MAX(a, b) ((a) > (b) ? (a) : (b))

// Resets a flock: places the creatures (on the spline, at the centre or at
// random), relaxes overlaps, drops them onto the floor and clears state.
// STUB: LEGOBATMAN 0x00666a30
void FUN_00666a30(FlockInitView *f) {
  f32 ra, rb, rc;
  u32 i;
  FlockInitCreature *c;
  Unk006667f0Spline *sp;

  if (f->flags & 4) {
    ra = f->f90;
    rb = ra;
    rc = ra;
  } else if (f->flags & 8) {
    ra = f->v94.x;
    rb = f->v94.y;
    rc = f->v94.z;
  }
  f->f84 = 0.0f;
  f->center = f->pos;
  f->i88 = 0;
  f->i8c = 0;
  for (i = 0; i < f->count; i++) {
    f->creatures[i].f1c = f->f6c;
    *(nuvec_s *)&f->creatures[i].vel = v001;
    f->creatures[i].f18 = 0.0f;
    f->creatures[i].f2c = 0.0f;
    f->creatures[i].f30 = 0.0f;
    f->creatures[i].f34 = 0.0f;
    f->creatures[i].b28 = 0;
    f->creatures[i].b29 = 0;
    f->creatures[i].f24 = 0.0f;
    f->creatures[i].b28 = 0;
  }
  sp = &f->spline;
  if (sp->hdr != 0 && (f->flags & 0x200000)) {
    for (i = 0; i < f->count; i++) {
      c = &f->creatures[i];
      if (!(f->flags & 0x100000)) {
        i16 n = sp->hdr->count;
        if ((u16)n > 1)
          c->b29 = (u8)((u32)rand() % (u32)(n - 1));
      }
      c = &f->creatures[i];
      c->pos = *(nuvec_s *)(sp->hdr->data + sp->hdr->stride * c->b29);
      FUN_006667f0(sp, &c->vel.x, c->b29);
      {
        f32 vx = f->fb8 * (NuRandFloat() * 2.0f - 1.0f) * 0.5;
        f32 vy = f->fb8 * (NuRandFloat() * 2.0f - 1.0f) * 0.5;
        f32 vz = f->fb8 * (NuRandFloat() * 2.0f - 1.0f) * 0.5;
        if (!(f->flags & 2))
          vy = 0.0f;
        c = &f->creatures[i];
        c->pos.x += vx;
        c->pos.y += vy;
        c->pos.z += vz;
      }
      if (f->f34[0] > 0.0f)
        f->creatures[i].f2c = f->f34[1] * (NuRandFloat() * 2.0f - 1.0f);
      if (!(f->flags & 2) && f->f34[2] > 0.0f)
        f->creatures[i].f30 = f->f34[3] * (NuRandFloat() * 2.0f - 1.0f);
    }
  } else if (f->flags & 0x100000) {
    for (i = 0; i < f->count; i++)
      f->creatures[i].pos = f->center;
  } else {
    for (i = 0; i < f->count; i++) {
      f32 px = (NuRandFloat() * 2.0f - 1.0f) * ra;
      f32 py = (NuRandFloat() * 2.0f - 1.0f) * rb;
      f32 pz = (NuRandFloat() * 2.0f - 1.0f) * rc;
      f32 vx, vy, vz;
      if (!(f->flags & 2) || (f->flags & 0x40000))
        py = 0.0f;
      c = &f->creatures[i];
      c->pos.x = px;
      c->pos.y = py;
      c->pos.z = pz;
      vx = NuRandFloat() * 2.0f - 1.0f;
      vy = NuRandFloat() - 0.5;
      vz = NuRandFloat() * 2.0f - 1.0f;
      if (!(f->flags & 2)) {
        vy = 0.0f;
      } else if (f->flags & 0x40000) {
        if (vy < 0.0f)
          vy = -vy;
        if (vy < 0.3f)
          vy = 0.3f;
      }
      c = &f->creatures[i];
      c->vel.x = vx;
      c->vel.y = vy;
      c->vel.z = vz;
    }
    {
      f32 r = f->f7c;
      f32 rsq = r * r;
      i32 pass = 8;
      do {
        for (u32 a = 0; a < f->count; a++) {
          f32 sx = 0.0f, sy = 0.0f, sz = 0.0f;
          for (u32 b = 0; b < f->count; b++) {
            f32 dx = f->creatures[a].pos.x - f->creatures[b].pos.x;
            f32 dy = f->creatures[a].pos.y - f->creatures[b].pos.y;
            f32 dz = f->creatures[a].pos.z - f->creatures[b].pos.z;
            f32 d2 = dx * dx + dy * dy + dz * dz;
            if (d2 < rsq) {
              sx += dx;
              sy += dy;
              sz += dz;
            }
          }
          f->creatures[a].pos.x += sx;
          f->creatures[a].pos.y += sy;
          f->creatures[a].pos.z += sz;
        }
      } while (--pass != 0);
    }
    for (i = 0; i < f->count; i++) {
      f->creatures[i].pos.x = f->center.x + f->creatures[i].pos.x;
      f->creatures[i].pos.y += f->center.y;
      f->creatures[i].pos.z += f->center.z;
    }
  }
  if (f->flags & 0x80000) {
    for (i = 0; i < f->count; i++)
      f->creatures[i].pos.y = GameShadow(0, &f->creatures[i].pos, 1.0f, -1);
  }
  f->finished = 0;
  f->triggered = (f->kind == 0);
  f->b0 = !((f->flags >> 15) & 1);
  f->active = 1;
  f->b4 = (f->kind == 2 || f->kind == 3 || f->kind == 4 || f->kind == 5);
  f->v1b0.x = f->pos.x + f->v194.x;
  f->v1b0.y = f->pos.y + f->v194.y;
  f->v1b0.z = f->pos.z + f->v194.z;
  if (f->kind == 4 || f->kind == 5)
    f->f1a0 = FLOCK_MAX(f->f1a4, FLOCK_MAX(f->f1a8, f->f1ac));
  f->anim_time = 0.0f;
  if (f->flags & 0x20000) {
    for (i = 0; i < 5; i++)
      ResetMiniAnimPacket((MINIANIMPACKET_s *)f->packets[i], g_unk00961a54);
  }
  f->hit_count = 0;
}

// FUNCTION: LEGOBATMAN 0x00667170
void GizFlock_Reset(void *world, void *data, void *progress_ptr) {
  if (world == NULL)
    return;
  sGizFlockSys *sys = (sGizFlockSys *)data;
  if (sys == NULL)
    return;
  GIZFLOCKPROGRESS *progress = (GIZFLOCKPROGRESS *)progress_ptr;
  i32 i;
  if (sys->count != 0) {
    GIZFLOCK *f = sys->flocks;
    for (i = 0; i < sys->count; i++, f++) {
      if (progress != NULL && i < 16) {
        f->b0 = (progress->a0[i / 32] & (1 << (i & 31))) != 0;
        f->active = (progress->a4[i / 32] & (1 << (i & 31))) != 0;
        f->triggered = (progress->a8[i / 32] & (1 << (i & 31))) != 0;
        f->finished = (progress->ac[i / 32] & (1 << (i & 31))) != 0;
      }
    }
  }
  for (i = 0; i < sys->count; i++) {
    FUN_00666a30((FlockInitView *)&sys->flocks[i]);
  }
  sys->dyn_count = 0;
  for (i = 0; i < sys->point_count; i++) {
    sys->points[i].flags &= ~4;
    if (sys->points[i].flags & 2)
      sys->points[i].flags |= 4;
  }
}

// FUNCTION: LEGOBATMAN 0x006672c0
void GizFlock_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo && gizmo->object) {
    GIZFLOCK *f = (GIZFLOCK *)gizmo->object;
    if (active) {
      if (!f->active) {
        FUN_00666a30((FlockInitView *)f);
      }
    } else {
      f->active = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00667300
void *GizFlock_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(GIZFLOCKPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x00667320
void GizFlock_ClearProgress(void *world, void *progress_ptr) {
  GIZFLOCKPROGRESS *progress = (GIZFLOCKPROGRESS *)progress_ptr;
  if (progress != NULL) {
    progress->a0[0] = 0xffffffff;
    progress->a4[0] = 0xffffffff;
    progress->a8[0] = 0;
    progress->ac[0] = 0;
  }
}

extern "C" i32 EdFileReadInt(void);
extern "C" u32 EdFileReadUnsignedInt(void);
extern "C" i16 EdFileReadShort(void);
extern "C" char EdFileReadChar(void);
extern "C" u8 EdFileReadUnsignedChar(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
i32 edSpline_GetNumSplines(WORLDINFO_s *world);
i32 edSpline_GetSplineType(WORLDINFO_s *world, i32 index);
i16 *edSpline_GetSplinePtr(WORLDINFO_s *world, i32 index);
void *edSpline_SplineFind(WORLDINFO_s *world, char *name);
void GizFlock_CalcSplineLengths(WORLDINFO_s *world);
void GizFlockSpline_SetLengthPtr(WORLDINFO_s *world, void **p);
// GLOBAL: LEGOBATMAN 0x00ad1fd0
extern i32 g_unk00ad1fd0;
// GLOBAL: LEGOBATMAN 0x00ad68fc
extern i32 (*g_unk00ad68fc)(i32 id);
// GLOBAL: LEGOBATMAN 0x00ad6904
extern char *(*g_unk00ad6904)(i32 id);

struct Rec00667340 {
  char pad0[0x1d0];
  u8 mask;
  char pad1d1[0x1d4 - 0x1d1];
};
struct Set00667340 {
  Rec00667340 *recs;
  u16 count;
};

// FUNCTION: LEGOBATMAN 0x00667340
void FUN_00667340(i32 enable, Set00667340 *set, u32 *bits) {
  Rec00667340 *rec;
  i32 i;
  if (bits == NULL) {
    return;
  }
  if (set == NULL) {
    return;
  }
  bits[0] = 0xffffffffu;
  bits[1] = 0xffffffffu;
  bits[2] = 0;
  bits[3] = 0;
  if (enable == 0 || set->count == 0) {
    return;
  }
  rec = set->recs;
  for (i = 0; i < set->count; ++i, ++rec) {
    i32 word;
    u32 mask;
    word = i / 32;
    mask = 1u << (i & 31);
    if (!(rec->mask & 1)) {
      bits[word] &= ~mask;
    }
    if (!(rec->mask & 2)) {
      bits[word + 1] &= ~mask;
    }
    if (rec->mask & 4) {
      bits[word + 2] |= mask;
    }
    if (rec->mask & 8) {
      bits[word + 3] |= mask;
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00851344
extern f32 g_unk00851344; // 1.0e9: "no hit" distance

// Distance along dir d from o to the entry of a sphere at c (radius t, margin
// x); g_unk00851344 when the ray points away or misses. original takes d/o in
// eax/ecx.
// FUNCTION: LEGOBATMAN 0x006673f0
static f32 FlockRaySphere_006673f0(f32 *c, f32 *o, f32 *d, f32 a, f32 x,
                                   f32 y) {
  f32 v[3];
  f32 b, len2, t, u, disc;
  v[0] = o[0] - c[0];
  v[1] = o[1] - c[1];
  v[2] = o[2] - c[2];
  b = d[1] * v[1] + d[0] * v[0] + d[2] * v[2];
  if (b < 0.0f) {
    t = a + y;
    f32 vx = v[0];
    len2 = vx * vx + v[1] * v[1] + v[2] * v[2];
    u = t + x;
    if (len2 < FlockSq(u)) {
      disc = len2 - FlockSq(t);
      disc = FlockSq(b) - disc;
      if (disc > 0.0f) {
        return -b - NuSqrtSafe(disc);
      }
    }
  }
  return g_unk00851344;
}
// Keeps FlockRaySphere_006673f0 alive and static until its caller
// (0x00667c60) is in this file.
f32 Unk_InlineUser_006673f0(f32 *c, f32 *o, f32 *d, f32 a, f32 x, f32 y) {
  return FlockRaySphere_006673f0(c, o, d, a, x, y) +
         FlockRaySphere_006673f0(c + 3, o + 3, d + 3, x, a, y);
}

// FUNCTION: LEGOBATMAN 0x00667530
static f32 FlockRayHit(f32 *q, f32 *p, f32 *d, f32 a, f32 x, f32 y) {
  f32 v[3];
  f32 t, w, len2, b, disc;
  t = a + y;
  if (x > t)
    return 0.1f;
  NuVecSubInline(v, p, q);
  len2 = NuVecMagSqrInline(v);
  w = t - x;
  if (len2 > FlockSq(w)) {
    b = NuVecDotInline(v, d);
    disc = len2 - FlockSq(t);
    disc = FlockSq(b) - disc;
    return NuSqrtSafe(disc) - b;
  }
  return g_unk00851344;
}

// Pushes pos back onto the sphere of radius a + b around center when it left
// it (rescales the offset), and damps vel[1] when the push is mostly vertical.
// original takes pos/center in esi/edi.
// FUNCTION: LEGOBATMAN 0x00667680
static void FlockClampSphere_00667680(f32 *center, f32 *pos, f32 a, f32 *vel,
                                      f32 b) {
  f32 d[3];
  f32 scale = b;
  a = a + scale;
  d[0] = pos[0] - center[0];
  d[1] = pos[1] - center[1];
  d[2] = pos[2] - center[2];
  f32 dx = d[0];
  f32 len2 = dx * dx + d[1] * d[1] + d[2] * d[2];
  if (len2 > FlockSq(a)) {
    scale = a / NuSqrtSafe(len2);
    d[0] = d[0] * scale;
    d[1] = d[1] * scale;
    d[2] = d[2] * scale;
    if (NuFabs(d[1]) > a * (f64)0.9f) {
      vel[1] = -vel[1] * (f64)0.5f;
    }
    pos[0] = center[0] + d[0];
    pos[1] = center[1] + d[1];
    pos[2] = center[2] + d[2];
  }
}
// Keeps FlockClampSphere_00667680 alive and static until its caller is in
// this file.
void Unk_InlineUser_00667680(f32 *pos, f32 *center, f32 a, f32 *vel, f32 b) {
  FlockClampSphere_00667680(center, pos, a, vel, b);
  FlockClampSphere_00667680(center + 3, pos + 3, b, vel + 3, a);
}

// xz form of FlockRaySphere_006673f0 (circle); a negative result becomes
// 0.0001. original takes d/o in eax/ecx.
// FUNCTION: LEGOBATMAN 0x00668f60
static f32 FlockRayCircle_00668f60(f32 *c, f32 *o, f32 *d, f32 a, f32 x,
                                   f32 y) {
  f32 v[3];
  f32 b, len2, t, u, disc, r;
  v[0] = o[0] - c[0];
  v[2] = o[2] - c[2];
  b = d[2] * v[2] + d[0] * v[0];
  if (b < 0.0f) {
    t = a + y;
    f32 vx = v[0];
    len2 = vx * vx + v[2] * v[2];
    u = t + x;
    if (len2 < FlockSq(u)) {
      disc = len2 - FlockSq(t);
      disc = FlockSq(b) - disc;
      if (disc > 0.0f) {
        r = -b - NuSqrtSafe(disc);
        if (r < 0.0f) {
          return 0.0001f;
        }
        return r;
      }
    }
  }
  return g_unk00851344;
}
// Keeps FlockRayCircle_00668f60 alive and static until its caller
// (0x006696e0) is in this file.
f32 Unk_InlineUser_00668f60(f32 *c, f32 *o, f32 *d, f32 a, f32 x, f32 y) {
  return FlockRayCircle_00668f60(c, o, d, a, x, y) +
         FlockRayCircle_00668f60(c + 3, o + 3, d + 3, x, a, y);
}

// Far (exit) hit of a ray from o along d with the xz circle at c, for a point
// o that lies inside radius t - x: g_unk00851344 otherwise. original takes
// o/d in eax/edx.
// FUNCTION: LEGOBATMAN 0x006690a0
static f32 FlockRayCircleExit_006690a0(f32 *c, f32 *d, f32 *o, f32 a, f32 x,
                                       f32 y) {
  f32 v[3];
  f32 t, w, len2, b, disc;
  t = a + y;
  v[0] = o[0] - c[0];
  v[2] = o[2] - c[2];
  y = v[2];
  len2 = y * y + v[0] * v[0];
  w = t - x;
  if (len2 > FlockSq(w)) {
    b = v[2] * d[2] + v[0] * d[0];
    disc = len2 - FlockSq(t);
    disc = FlockSq(b) - disc;
    return NuSqrtSafe(disc) - b;
  }
  return g_unk00851344;
}
// Keeps FlockRayCircleExit_006690a0 alive and static until its caller
// (0x006696e0) is in this file.
f32 Unk_InlineUser_006690a0(f32 *o, f32 *d, f32 *c, f32 a, f32 x, f32 y) {
  return FlockRayCircleExit_006690a0(c, d, o, a, x, y) +
         FlockRayCircleExit_006690a0(c + 3, d + 3, o + 3, x, a, y);
}

static __inline void FlockSetX_00669500(FlockVecF *p, f64 x, const f32 *u) {
  p->x = x;
  p->z = x * u[2] / u[0];
}
static __inline void FlockSetZ_00669500(FlockVecF *p, f64 z, const f32 *u) {
  p->x = u[0] * z / u[2];
  p->z = z;
}
static __inline void FlockScale_00669280(FlockVecF *p, const f32 *u, f32 s) {
  p->x = u[0] * s;
  p->z = u[2] * s;
}
static __inline f32 FlockSqr_00669280(f32 a) {
  f32 r = a * a;
  return r;
}

// 3D form of FlockRayBox_00669280 (y is carried, never clipped).
// original takes u/a/b in ecx/eax/esi.
// FUNCTION: LEGOBATMAN 0x006677c0
static f32 FlockRayBox3_006677c0(f32 *b, f32 *ext, f32 *u, f32 *a, f32 len,
                                 f32 margin) {
  FlockVecF p;
  FlockVecF h = *(FlockVecF *)ext;
  h.x += margin;
  h.z += margin;
  FlockVecF d;
  d.x = a[0] - b[0];
  d.y = a[1] - b[1];
  d.z = a[2] - b[2];
  f32 d2 = d.x * d.x + d.y * d.y + d.z * d.z;
  f32 m = h.x > h.z ? h.x : h.z;
  f32 s = m * (f64)1.4142135f + len;
  if (d2 < FlockSqr_00669280(s)) {
    p.x = u[0] * len;
    p.y = u[1] * len;
    p.z = u[2] * len;
    p.x += d.x;
    p.y += d.y;
    p.z += d.z;
    if ((-h.x > d.x && p.x < -h.x) || (d.x > h.x && p.x > h.x) ||
        (-h.z > d.z && p.z < -h.z) || (d.z > h.z && p.z > h.z)) {
      return g_unk00851344;
    }
    if (u[0] > 0.0f) {
      if (d.x < 0.0f) {
        FlockSetX_00669500(&p, -h.x - d.x, u);
      }
    } else if (d.x > 0.0f) {
      FlockSetX_00669500(&p, h.x - d.x, u);
    }
    f32 d_a = p.x * p.x + p.y * p.y + p.z * p.z;
    if (u[2] > 0.0f) {
      if (d.z < 0.0f) {
        FlockSetZ_00669500(&p, -h.z - d.z, u);
      }
    } else if (d.z > 0.0f) {
      FlockSetZ_00669500(&p, h.z - d.z, u);
    }
    f32 d_b = p.x * p.x + p.y * p.y + p.z * p.z;
    return d_a < d_b ? d_a : d_b;
  }
  return g_unk00851344;
}

static __inline void FlockSetZ_00667aa0(FlockVecF *p, f64 z, const f32 *u) {
  p->x = u[0] * z / u[2];
  p->z = z;
}

static __inline void FlockSetX_00667aa0(FlockVecF *p, f64 x, const f32 *u) {
  p->x = x;
  p->y = 0.0f;
  p->z = x * u[2] / u[0];
}

// 669500 without the near-parallel early out. Original takes u/a/b in
// ecx/edx/esi.
// FUNCTION: LEGOBATMAN 0x00667aa0
static f32 FlockRayBox2_00667aa0(f32 *ext, f32 *u, f32 *b, f32 *a, f32 margin) {
  FlockVecF p;
  FlockVecF h = *(FlockVecF *)ext;
  h.x += margin;
  h.z += margin;
  FlockVecF d;
  d.x = a[0] - b[0];
  d.z = a[2] - b[2];
  if (u[0] < 0.0f) {
    FlockSetX_00667aa0(&p, -h.x - d.x, u);
  } else {
    FlockSetX_00667aa0(&p, h.x - d.x, u);
  }
  f32 d_a = NuVecMagSqrInline(&p.x);
  if (u[2] < 0.0f) {
    FlockSetZ_00667aa0(&p, -h.z - d.z, u);
  } else {
    FlockSetZ_00667aa0(&p, h.z - d.z, u);
  }
  f32 d_b = NuVecMagSqrInline(&p.x);
  return d_a < d_b ? d_a : d_b;
}

// Keeps FlockRayBox3_006677c0 alive and static until its caller (0x00667c60)
// is in this file.
f32 Unk_InlineUser_006677c0(f32 *u, f32 *a, f32 *b, f32 *ext, f32 len,
                            f32 margin) {
  return FlockRayBox3_006677c0(b, ext, u, a, len, margin) +
         FlockRayBox3_006677c0(b + 3, ext + 3, u + 3, a + 3, len, margin);
}

// FUNCTION: LEGOBATMAN 0x00667ba0
static void FlockBounce_00667ba0(f32 *vec, f32 *vel, f32 *pos, f32 *s, f32 f) {
  FlockVecF b = *(FlockVecF *)vec;
  b.x += f;
  b.z += f;
  if (vel[0] < 0.0f) {
    if (pos[0] < s[0] - b.x) {
      pos[0] = s[0] - b.x;
      vel[0] = -vel[0];
    }
  } else {
    if (pos[0] > s[0] + b.x) {
      pos[0] = s[0] + b.x;
      vel[0] = -vel[0];
    }
  }
  if (vel[2] < 0.0f) {
    if (pos[2] < s[2] - b.z) {
      pos[2] = s[2] - b.z;
      vel[2] = -vel[2];
    }
  } else {
    if (pos[2] > s[2] + b.z) {
      pos[2] = s[2] + b.z;
      vel[2] = -vel[2];
    }
  }
}

static void GizFlock_UpdateBoids(GIZFLOCK *flocks, u16 count,
                                 sGizFlockSys *sys);

// FUNCTION: LEGOBATMAN 0x006691c0
static void FUN_006691c0(f32 *q, f32 *p, f32 a, f32 b) {
  f32 d[3];
  a = a + b;
  d[0] = p[0] - q[0];
  d[2] = p[2] - q[2];
  f64 x = d[0];
  f32 len2 = x * x + d[2] * d[2];
  if (len2 > FlockSq(a)) {
    a = a / NuSqrtSafe(len2);
    d[0] = d[0] * a;
    d[2] = d[2] * a;
    p[0] = q[0] + d[0];
    p[2] = q[2] + d[2];
  }
}

// Keeps FUN_006691c0 alive and static until its caller (0x006696e0) is in this
// file.
void Unk_InlineUser_006691c0(f32 *p, f32 *q, f32 a, f32 b) {
  FUN_006691c0(q, p, a, b);
}

// Squared distance along (u * len) from point a-b to the entry face of an
// xz box of half extents ext[0..1] + margin; g_unk00851344 on a miss.
// original takes u/a/b in ecx/edx/esi.
// FUNCTION: LEGOBATMAN 0x00669280
static f32 FlockRayBox_00669280(f32 *b, f32 *ext, f32 *u, f32 *a, f32 len,
                                f32 margin) {
  FlockVecF p;
  FlockVecF h = *(FlockVecF *)ext;
  h.x += margin;
  h.z += margin;
  FlockVecF d;
  d.x = a[0] - b[0];
  d.z = a[2] - b[2];
  f32 d2 = d.x * d.x + d.z * d.z;
  f32 m = h.x > h.z ? h.x : h.z;
  f32 s = m * (f64)1.4142135f + len;
  if (d2 < FlockSqr_00669280(s)) {
    FlockScale_00669280(&p, u, len);
    p.x += d.x;
    p.z += d.z;
    if ((-h.x > d.x && p.x < -h.x) || (d.x > h.x && p.x > h.x) ||
        (-h.z > d.z && p.z < -h.z) || (d.z > h.z && p.z > h.z)) {
      return g_unk00851344;
    }
    if (u[0] > 0.0f) {
      if (d.x < 0.0f) {
        FlockSetX_00669500(&p, -h.x - d.x, u);
      }
    } else if (d.x > 0.0f) {
      FlockSetX_00669500(&p, h.x - d.x, u);
    }
    f32 d_a = p.x * p.x + p.z * p.z;
    if (u[2] > 0.0f) {
      if (d.z < 0.0f) {
        FlockSetZ_00669500(&p, -h.z - d.z, u);
      }
    } else if (d.z > 0.0f) {
      FlockSetZ_00669500(&p, h.z - d.z, u);
    }
    f32 d_b = p.x * p.x + p.z * p.z;
    return d_a < d_b ? d_a : d_b;
  }
  return g_unk00851344;
}
// Keeps FlockRayBox_00669280 alive and static until its caller (0x006696e0)
// is in this file.
f32 Unk_InlineUser_00669280(f32 *u, f32 *a, f32 *b, f32 *ext, f32 len,
                            f32 margin) {
  return FlockRayBox_00669280(b, ext, u, a, len, margin) +
         FlockRayBox_00669280(b + 3, ext + 3, u + 3, a + 3, len, margin);
}

// Like FlockRayBox_00669280 but with a single entry face pick per axis, and a
// near-parallel early out. Original takes u/a/b in ecx/edx/esi.
// FUNCTION: LEGOBATMAN 0x00669500
static f32 FlockRayBox2_00669500(f32 *ext, f32 *u, f32 *b, f32 *a, f32 margin) {
  FlockVecF p;
  FlockVecF h = *(FlockVecF *)ext;
  h.x += margin;
  h.z += margin;
  FlockVecF d;
  d.x = a[0] - b[0];
  d.z = a[2] - b[2];
  if (NuFabs(u[2] + u[0]) < (f64)0.0001f) {
    return g_unk00851344;
  }
  if (u[0] < 0.0f) {
    FlockSetX_00669500(&p, -h.x - d.x, u);
  } else {
    FlockSetX_00669500(&p, h.x - d.x, u);
  }
  f32 d_a = p.x * p.x + p.z * p.z;
  if (u[2] < 0.0f) {
    FlockSetZ_00669500(&p, -h.z - d.z, u);
  } else {
    FlockSetZ_00669500(&p, h.z - d.z, u);
  }
  f32 d_b = p.x * p.x + p.z * p.z;
  return d_a < d_b ? d_a : d_b;
}

// Keeps FlockRayHit, FlockRayBox2_00667aa0 and FlockBounce_00667ba0 alive and
// static until their caller (0x00667c60) is in this file.
f32 Unk_InlineUser_00667c60(f32 *u, f32 *a, f32 *b, f32 *ext, f32 len,
                            f32 margin) {
  FlockBounce_00667ba0(ext, u, a, b, len);
  FlockBounce_00667ba0(ext + 3, u + 3, a + 3, b + 3, margin);
  return FlockRayHit(a, u, b, ext[0], len, margin) +
         FlockRayHit(a + 3, u + 3, b + 3, ext[3], margin, len) +
         FlockRayBox2_00667aa0(ext, u, b, a, margin) +
         FlockRayBox2_00667aa0(ext + 3, u + 3, b + 3, a + 3, len);
}

// Same body as FlockBounce_00667ba0, a second copy.
// original takes vel/pos/s in ecx/edx/esi.
// FUNCTION: LEGOBATMAN 0x00669620
static void FlockBounce_00669620(f32 *vec, f32 *vel, f32 *pos, f32 *s, f32 f) {
  FlockVecF b = *(FlockVecF *)vec;
  b.x += f;
  b.z += f;
  if (vel[0] < 0.0f) {
    if (pos[0] < s[0] - b.x) {
      pos[0] = s[0] - b.x;
      vel[0] = -vel[0];
    }
  } else {
    if (pos[0] > s[0] + b.x) {
      pos[0] = s[0] + b.x;
      vel[0] = -vel[0];
    }
  }
  if (vel[2] < 0.0f) {
    if (pos[2] < s[2] - b.z) {
      pos[2] = s[2] - b.z;
      vel[2] = -vel[2];
    }
  } else {
    if (pos[2] > s[2] + b.z) {
      pos[2] = s[2] + b.z;
      vel[2] = -vel[2];
    }
  }
}

// Keeps FlockRayBox2_00669500 and FlockBounce_00669620 alive and static until
// their caller (0x006696e0) is in this file.
f32 Unk_InlineUser_006696e0(f32 *u, f32 *a, f32 *b, f32 *ext, f32 len,
                            f32 margin) {
  FlockBounce_00669620(ext, u, a, b, len);
  FlockBounce_00669620(ext + 3, u + 3, a + 3, b + 3, margin);
  return FlockRayBox2_00669500(ext, u, b, a, margin) +
         FlockRayBox2_00669500(ext + 3, u + 3, b + 3, a + 3, len);
}

struct Boid0066b400 {
  u16 kind;
  u16 pad2;
  f32 pos[3];
  f32 scale;
  f32 w;
};
// GLOBAL: LEGOBATMAN 0x00ad2288
extern Boid0066b400 g_unk00ad2288[32];
// GLOBAL: LEGOBATMAN 0x00ad2588
static i32 g_unk00ad2588;
// GLOBAL: LEGOBATMAN 0x00ab3648
extern i32 g_unk00ab3648;
// GLOBAL: LEGOBATMAN 0x00ab364c
extern char *g_unk00ab364c;
void FUN_006696e0(void *a, void *flock);
void FUN_00667c60(void *a, void *flock);
#define GFO(p, T, o) (*(T *)((char *)(p) + (o)))

// STUB: LEGOBATMAN 0x0066b400
static void GizFlock_UpdateBoids(GIZFLOCK *flocks, u16 count,
                                 sGizFlockSys *sys) {
  if (flocks == NULL)
    return;
  GIZFLOCK *flock = flocks;
  for (i32 n = 0; n < count; n++, flock++) {
    u16 *fl = (u16 *)((char *)flock + 0x1d0);
    if ((*fl & 2) == 0)
      continue;
    if ((*fl & 0xc) == 0) {
      if ((*fl & 0x10) != 0) {
        for (i32 i = 0; i < g_unk00ab3648; i++) {
          GameObject_s *obj = (GameObject_s *)g_unk00ab364c + i;
          if ((obj->flags1fc & 0x1000) == 0 || obj->b257 != 0)
            continue;
          u8 mask = flock->b191;
          if ((mask & 1) != 0 && obj->b24c == -1)
            continue;
          if ((mask & 2) != 0 && (obj->flags1f8 & 1) == 0)
            continue;
          if ((mask & 4) != 0 && (obj->p54->model_flags & 0x2000) == 0)
            continue;
          nuvec_s d;
          NuVecSubInline(&d.x, &obj->v80.x, &flock->v1b0.x);
          if (NuVecMagSqrInline(&d.x) < flock->f1a0 * flock->f1a0 &&
              (flock->b190 != 4 && flock->b190 != 5 ||
               !(obj->v80.x < flock->v1b0.x - flock->v1a4.x ||
                 obj->v80.x > flock->v1a4.x + flock->v1b0.x ||
                 obj->v80.z < flock->v1b0.z - flock->v1a4.z ||
                 obj->v80.z > flock->v1a4.z + flock->v1b0.z ||
                 obj->v80.y < flock->v1b0.y - flock->v1a4.y ||
                 obj->v80.y > flock->v1a4.y + flock->v1b0.y))) {
            *fl |= 5;
            break;
          }
        }
      }
    } else {
      i32 k = 0;
      g_unk00ad2588 = 0;
      if ((flock->flags_lo & 0x200) != 0) {
        Boid0066b400 *b = g_unk00ad2288;
        for (i32 i = 0; i < g_unk00ab3648; i++) {
          GameObject_s *obj = (GameObject_s *)g_unk00ab364c + i;
          if ((obj->flags1fc & 1) != 0 && (obj->flags1fc & 0x1000) != 0 &&
              obj->b257 == 0) {
            b->kind = 0;
            *(nuvec_s *)b->pos = obj->v80;
            if ((flock->flags_lo & 2) == 0)
              b->pos[1] = flock->f2c;
            b->kind = 0;
            b->scale = obj->collision_radius * 3.0;
            b->w = 1.0f;
            if ((obj->flags1f8 & 1) != 0) {
              if ((flock->flags_lo & 0x800) != 0) {
                b->kind = 1;
                b->scale = flock->f188 * b->scale;
                b->w = 1.0f;
              } else if ((flock->flags_lo & 0x2000) != 0) {
                b->kind = 2;
                b->scale = flock->f18c * b->scale;
                b->w = -1.0f;
              }
            } else {
              if ((flock->flags_lo & 0x400) != 0) {
                b->kind = 1;
                b->scale = flock->f188 * b->scale;
                b->w = 1.0f;
              } else if ((flock->flags_lo & 0x1000) != 0) {
                b->kind = 2;
                b->scale = flock->f18c * b->scale;
                b->w = -1.0f;
              }
            }
            k++;
            b++;
          }
        }
        g_unk00ad2588 = k;
      }
      if (flock->w1bc != 0)
        GameAudio_PlaySfxById(GetSfxId("Bat_Swarm"), &flock->v1c4, 0, 0);
      if (flock->flags_lo & 2)
        FUN_00667c60(sys, flock);
      else
        FUN_006696e0(sys, flock);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0066b740
void GizFlock_UpdateAllBoids(void *unused, sGizFlockSys *sys) {
  u8 *p = (u8 *)sys;
  if (*(u16 *)(p + 4) != 0) {
    GizFlock_UpdateBoids(*(GIZFLOCK **)p, *(u16 *)(p + 4), sys);
  }
  if (*(u16 *)(p + 0x10) != 0) {
    GizFlock_UpdateBoids(*(GIZFLOCK **)(p + 0xc), *(u16 *)(p + 0x10), sys);
  }
  *(u16 *)(p + 0x2c) = 0;
}

#include "../nu2api/numath/numtx.h"

struct MINIANIMPACKET_s {
  f32 current_time;           // 0x00
  f32 previous_time;          // 0x04
  f32 blend_elapsed;          // 0x08
  f32 blend_duration;         // 0x0c
  f32 blend_source_time;      // 0x10
  f32 blend_target_time;      // 0x14
  u8 flags;                   // 0x18
  u8 blending;                // 0x19
  i16 blend_animation_a;      // 0x1a
  i16 blend_animation_b;      // 0x1c
  i16 current_animation_id;   // 0x1e
  i16 previous_animation_id;  // 0x20
  i16 requested_animation_id; // 0x22
};
struct ANIMPACKET_s {
  u32 words[0x12];
};
struct CHARACTER_MODEL_LAYERS;
struct Blk8 {
  f32 weight; // 0x00
  i32 f1;
  i32 idx;  // 0x08
  i32 next; // 0x0c
  i32 a;    // 0x10
  i32 b;    // 0x14
  i32 c;    // 0x18
  i32 d;    // 0x1c
};

// GLOBAL: LEGOBATMAN 0x00961adc
extern i16 g_unk00961adc;
// GLOBAL: LEGOBATMAN 0x00961a54
extern i16 g_unk00961a54;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern "C" f32 FRAMETIME;
extern "C" f32 NuAnimEndFrame(void *animation_data);
void ResetMiniAnimPacket(MINIANIMPACKET_s *packet, i32 animation);
void UpdateMiniAnimPacket(CHARACTER_MODEL_LAYERS *model,
                          MINIANIMPACKET_s *mini_packet, f32 frame_step,
                          f32 movement_speed, f32 blend_step);
void AnimPacket_MiniToFull(MINIANIMPACKET_s *mini_packet, ANIMPACKET_s *packet);
void NuMtxSetRotationY(numtx_s *m, i32 a);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
i32 SetRndrBlock(Blk8 *src, i32 value);
void FUN_00401c58(void *a, void *b, void *c, i32 d, i32 e, i32 f, i32 g, i32 h,
                  void *i);

struct FlockCharModel {
  u32 pad0[3];
  void **animations; // 0x0c
  u32 pad10[(0x6c - 0x10) / 4];
};
struct FlockCharSys {
  u32 pad0[6];
  FlockCharModel *models; // 0x18
  i16 *model_ids;         // 0x1c
  u8 *char_data;          // 0x20
};
// GLOBAL: LEGOBATMAN 0x00a94740
extern FlockCharSys *apicharsys;

struct FlockPlayerView {
  u32 pad0[0x17];
  nuvec_s pos; // 0x5c
  u32 pad68[(0x1fc - 0x68) / 4];
  u32 flags; // 0x1fc
};
// GLOBAL: LEGOBATMAN 0x00ab3960
extern FlockPlayerView *g_unk00ab3960;
// GLOBAL: LEGOBATMAN 0x00ab3964
extern FlockPlayerView *g_unk00ab3964;

struct FlockCreatureView {
  nuvec_s pos; // 0x00
  u32 pad0c[3];
  f32 angle; // 0x18
  u32 pad1c[3];
  u8 flags; // 0x28
  u8 pad29[3];
  u32 pad2c[3];
};

struct FlockDrawView {
  u32 pad0[4];
  FlockCreatureView *creatures; // 0x10
  u16 count;                    // 0x14
  u16 pad16;
  u32 flags; // 0x18
  u32 pad1c[(0xbc - 0x1c) / 4];
  nuhspecial_s special; // 0xbc
  f32 anim_speed;       // 0xc8
  f32 anim_time;        // 0xcc
  u16 char_id;          // 0xd0
  u16 padd2;
  MINIANIMPACKET_s packets[5]; // 0xd4
  u32 pad188[(0x1bc - 0x188) / 4];
  u16 hit_count; // 0x1bc
  u16 pad1be;
  f32 min_dist;    // 0x1c0
  nuvec_s min_pos; // 0x1c4
  u8 b1d0;         // 0x1d0
  u8 pad1d1[3];
  u32 pad1d4;
};

void FUN_00667c60(void *world, GIZFLOCK *f);
void FUN_006696e0(void *world, GIZFLOCK *f);

struct FlockCreature_00667c60 {
  nuvec_s pos; // 0x00
  nuvec_s dir; // 0x0c
  f32 angle;   // 0x18
  f32 speed;   // 0x1c
  f32 dist2;   // 0x20, to the creature being moved
  f32 frac;    // 0x24, along the spline segment
  u8 flags;    // 0x28, 1 alive, 2 finished
  u8 segment;  // 0x29
  u8 pad2a[2];
  f32 turn;       // 0x2c
  f32 climb;      // 0x30
  f32 rest_timer; // 0x34
};

struct FlockView_00667c60 {
  u8 pad00[0x10];
  FlockCreature_00667c60 *creatures; // 0x10
  u16 count;                         // 0x14
  u8 pad16[2];
  u32 flags;        // 0x18
  nuvec_s position; // 0x1c
  nuvec_s center;   // 0x28
  f32 turn_rate;    // 0x34
  f32 turn_max;     // 0x38
  f32 climb_rate;   // 0x3c
  f32 climb_max;    // 0x40
  f32 rest_min;     // 0x44
  f32 rest_max;     // 0x48
  u8 pad4c[0x54 - 0x4c];
  u16 crowd_count; // 0x54
  u8 pad56[2];
  f32 cohesion;          // 0x58
  f32 cohesion_radius;   // 0x5c
  f32 away_radius;       // 0x60
  f32 alignment;         // 0x64
  f32 alignment_radius;  // 0x68
  f32 max_speed;         // 0x6c
  f32 slow_factor;       // 0x70
  f32 scared_factor;     // 0x74
  f32 look_time;         // 0x78
  f32 radius;            // 0x7c
  f32 spawn_interval;    // 0x80
  f32 spawn_timer;       // 0x84
  u32 spawned_count;     // 0x88
  u32 finished_count;    // 0x8c
  f32 area_radius;       // 0x90
  nuvec_s area_size;     // 0x94
  f32 center_pull;       // 0xa0
  GIZFLOCKPOINT *points; // 0xa4
  u16 point_count;       // 0xa8
  u8 padaa[2];
  Unk006667f0Spline spline; // 0xac
  f32 spline_speed;         // 0xb4
  f32 spline_radius;        // 0xb8
  u8 padbc[0x1bc - 0xbc];
  u16 hit_count; // 0x1bc
  u8 pad1be[2];
  f32 min_dist;    // 0x1c0
  nuvec_s min_pos; // 0x1c4
  u16 b0 : 1;
  u16 active : 1;    // 0x1d0 bit 1
  u16 triggered : 1; // 0x1d0 bit 2
  u16 finished : 1;  // 0x1d0 bit 3
};

// Inlined copies of the flat (xz) vector helpers above.
static __inline void FlockPerp_00667c60(f32 *out, f32 *in) {
  out[0] = -in[2];
  out[1] = 0.0f;
  out[2] = in[0];
}
static __inline void FlockAddXZ_00667c60(f32 *out, f32 *a, f32 *b) {
  out[0] = a[0] + b[0];
  out[2] = a[2] + b[2];
}
static __inline void FlockNegXZ_00667c60(f32 *out, f32 *in) {
  out[0] = -in[0];
  out[2] = -in[2];
}
static __inline void FlockScaleXZ_00667c60(f32 *out, f32 *in, f32 s) {
  out[0] = in[0] * s;
  out[2] = in[2] * s;
}

// Same rotation as FUN_00665c90, inlined.
static __inline void FlockRotateY_00667c60(f32 *out, const f32 *in, f32 angle) {
  f32 c = NuSinApproxRad_006657d0((f32)(angle + (f64)1.5707964f));
  f32 s = NuSinApproxRad_006657d0(angle);
  f32 x = in[0] * c + in[2] * s;
  out[2] = in[2] * c - in[0] * s;
  out[0] = x;
  out[1] = in[1];
}

static __inline f32 FlockRandSigned_00667c60(void) {
  f32 r = (f32)(NuRandFloat() * 2.0f - 1.0);
  return r;
}

static __inline f32 FlockAngle_00667c60(f32 *dir) {
  f32 angle = FUN_00665a10(NuVecDotInline(dir, &v001.x));
  if (dir[0] < 0.0f) {
    angle = 6.2831854820251465 - angle;
  }
  return angle;
}

// Moves the creatures of a flying flock: steers each one away from flock
// points, scared-of objects and the area border, along the spline or at random
// with the flock (cohesion and alignment), then turns and moves it.
// STUB: LEGOBATMAN 0x00667c60
void FUN_00667c60(void *world, GIZFLOCK *f) {
  FlockView_00667c60 *flock = (FlockView_00667c60 *)f;
  f32 max_speed = flock->max_speed;
  f32 slow_speed = flock->slow_factor * flock->max_speed;
  f32 scared_speed = flock->scared_factor * flock->max_speed;
  f32 look_time = flock->look_time;
  f32 spline_speed = flock->spline_speed * max_speed;
  f32 rest_from = flock->rest_max + 5.0;
  f32 rest_to = flock->rest_max + 8.0;
  i32 segment = 0;
  i32 spawn = 0;
  FlockCreature_00667c60 *creature;
  u32 i;
  flock->spawn_timer -= FRAMETIME;
  if (flock->spawn_timer < 0.0f) {
    spawn = 1;
  }
  flock->min_dist = 1000000000.0f;
  flock->hit_count = 0;
  creature = flock->creatures;
  for (i = 0; i < flock->count; i++, creature++) {
    u8 flags = creature->flags;
    if (flags & 2) {
      continue;
    }
    if (flags & 1) {
      nuvec_s pos;
      nuvec_s dir;
      nuvec_s step;
      nuvec_s delta;
      nuvec_s hit;
      nuvec_s side;
      nuvec_s target;
      f32 speed;
      f32 target_speed;
      f32 look;
      f32 nearest;
      f32 nearest2;
      f32 sign;
      f32 angle;
      f32 dist;
      f32 dist2;
      f32 limit;
      i32 hit_type; // kind of the nearest hit, then the number of close
                    // creatures
      i32 avoiding;
      i32 scared;
      u32 j;
      pos = creature->pos;
      speed = creature->speed;
      dir = creature->dir;
      NuVecScaleInline(&step.x, &dir.x, speed);
      target_speed = max_speed;
      look = speed * look_time;
      if (look < flock->radius) {
        look = flock->radius;
      }
      nearest = look;
      nearest2 = look * look;
      hit_type = 0;
      avoiding = 0;
      scared = 0;
      GIZFLOCKPOINT *point = flock->points;
      for (j = 0;
           j < (u32)(flock->point_count + ((sGizFlockSys *)world)->moved_count +
                     ((sGizFlockSys *)world)->w2c);
           j++, point++) {
        if (j == flock->point_count) {
          point = ((sGizFlockSys *)world)->points_end;
        }
        if (point->flags & 4) {
          if (point->type == 0) {
            dist = FlockRaySphere_006673f0(&point->pos.x, &pos.x, &dir.x,
                                           point->f18, look, flock->radius);
            if (dist < nearest) {
              nearest = dist;
              nearest2 = dist * dist;
              hit = point->pos;
              sign = 1.0f;
              hit_type = 1;
            }
          } else {
            dist = FlockRayBox3_006677c0(&point->pos.x, &point->v0c.x, &dir.x,
                                         &pos.x, look, flock->radius);
            if (dist < nearest2) {
              nearest = NuSqrtSafe(dist);
              nearest2 = dist;
              hit = point->pos;
              sign = 1.0f;
              hit_type = 2;
            }
          }
        }
      }
      for (j = 0; j < (u32)g_unk00ad2588; j++) {
        Boid0066b400 *boid = &g_unk00ad2288[j];
        NuVecSubInline(&delta.x, &pos.x, boid->pos);
        dist = look + boid->scale;
        if (NuVecMagSqrInline(&delta.x) < FlockSq(dist)) {
          target_speed = scared_speed;
          creature->rest_timer = 0.0f;
          if (speed < slow_speed) {
            speed = slow_speed;
          }
          scared = 1;
          dist = FlockRaySphere_006673f0(boid->pos, &pos.x, &dir.x, boid->scale,
                                         look, 0.0f);
          if (dist < nearest) {
            nearest = dist;
            nearest2 = dist * dist;
            hit = *(nuvec_s *)boid->pos;
            sign = 1.0f;
            hit_type = 3;
          }
        }
      }
      if (!(flock->flags & 0x4000)) {
        if (flock->flags & 8) {
          dist =
              FlockRayBox2_00667aa0(&flock->area_size.x, &dir.x,
                                    &flock->center.x, &pos.x, -flock->radius);
          if (dist < nearest2) {
            nearest = NuSqrtSafe(dist);
            hit = flock->center;
            sign = -1.0f;
            hit_type = 4;
          }
        } else {
          dist = FlockRayHit(&flock->center.x, &pos.x, &dir.x,
                             flock->area_radius, look, -flock->radius);
          if (dist < nearest) {
            nearest = dist;
            hit = flock->center;
            sign = -1.0f;
            hit_type = 4;
          }
        }
      }
      if (hit_type != 0) {
        avoiding = 1;
      }
      if (hit_type != 0) {
        FlockPerp_00667c60(&side.x, &dir.x);
        NuVecSubInline(&delta.x, &pos.x, &hit.x);
        dist2 = NuVecMagSqrInline(&delta.x);
        NuVecAddInline(&delta.x, &delta.x, &side.x);
        if (dist2 > NuVecMagSqrInline(&delta.x)) {
          FlockNegXZ_00667c60(&side.x, &side.x);
        }
        creature->flags = flags & 0xf3;
        FlockScaleXZ_00667c60(&side.x, &side.x, sign);
        if (nearest > 0.0f) {
          f32 k;
          FlockScaleXZ_00667c60(&side.x, &side.x, speed * 0.03f);
          if (scared) {
            target_speed = max_speed;
          } else {
            k = (target_speed - slow_speed) * (nearest / look);
            target_speed = slow_speed + k;
          }
        } else {
          FlockScaleXZ_00667c60(&side.x, &side.x, 0.03f);
          target_speed = slow_speed;
        }
        FlockAddXZ_00667c60(&step.x, &step.x, &side.x);
      } else {
        creature->flags = flags & 0xf3;
      }
      if (flock->spline.hdr != NULL) {
        segment = creature->segment;
        if (creature->rest_timer <= flock->rest_max) {
          i32 at_end;
          f32 radius2;
          at_end =
              FUN_00666890(&flock->spline, &target.x, &segment, &creature->frac,
                           FRAMETIME * spline_speed, (flock->flags >> 7) & 1);
          NuVecSubInline(&delta.x, &target.x, &pos.x);
          dist2 = NuVecMagSqrInline(&delta.x);
          radius2 = FlockSq(flock->spline_radius);
          if (at_end) {
            if (dist2 > radius2) {
              step.x = delta.x * 0.01f;
              step.y = delta.y * 0.01f;
              step.z = delta.z * 0.01f;
              goto pull;
            }
            if (flock->flags & 0x40) {
              pos = *(nuvec_s *)flock->spline.hdr->data;
              creature->frac = 0.0f;
              segment = 0;
            } else {
              flock->finished_count++;
              creature->flags |= 2;
              if (flock->finished_count == flock->count) {
                flock->b0 = 0;
                flock->active = 1;
                flock->triggered = 1;
                flock->finished = 1;
              }
            }
          } else if (radius2 > 0.0f) {
            f32 k;
            if (dist2 > radius2) {
              k = dist2 / radius2 * 0.005f;
            } else {
              k = dist2 / radius2 * 0.002f;
            }
            NuVecScaleInline(&delta.x, &delta.x, k);
            NuVecAddInline(&step.x, &step.x, &delta.x);
          }
        }
      }
      if (!avoiding && !scared) {
        if (flock->rest_max > 0.0f) {
          if (creature->rest_timer <= flock->rest_max) {
            creature->rest_timer += FRAMETIME;
            if (creature->rest_timer > flock->rest_max) {
              creature->rest_timer =
                  NuRandFloat() * (rest_to - rest_from) + flock->rest_max;
              target_speed = 0.01f;
            }
          } else {
            creature->rest_timer += FRAMETIME;
            target_speed = 0.01f;
            if (creature->rest_timer > rest_to) {
              creature->rest_timer =
                  NuRandFloat() * (flock->rest_max - flock->rest_min);
              speed = slow_speed;
            }
          }
        }
        if (creature->rest_timer <= flock->rest_max) {
          if (flock->turn_rate > 0.0f) {
            creature->turn +=
                FlockRandSigned_00667c60() * flock->turn_rate * FRAMETIME;
            limit = -flock->turn_max;
            if (creature->turn < limit) {
              creature->turn = limit;
            } else if (creature->turn > flock->turn_max) {
              creature->turn = flock->turn_max;
            }
            FlockRotateY_00667c60(&delta.x, &v001.x, creature->turn * 0.2f);
            NuVecAddInline(&delta.x, &delta.x, &v001.x);
            NuVecScaleInline(&delta.x, &delta.x, 0.5f);
            FlockRotateY_00667c60(&step.x, &step.x,
                                  FlockAngle_00667c60(&delta.x));
          }
          if (flock->climb_rate > 0.0f) {
            creature->climb +=
                FlockRandSigned_00667c60() * flock->climb_rate * FRAMETIME;
            limit = -flock->climb_max;
            if (creature->climb < limit) {
              creature->climb = limit;
            } else if (creature->climb > flock->climb_max) {
              creature->climb = flock->climb_max;
            }
            step.y += creature->climb * 0.5f;
          }
          if (flock->flags & 1) {
            f32 k;
            u32 n;
            for (j = 0; j < flock->count; j++) {
              FlockCreature_00667c60 *other = &flock->creatures[j];
              NuVecSubInline(&delta.x, &other->pos.x, &pos.x);
              other->dist2 = NuVecMagSqrInline(&delta.x);
            }
            NuVecZeroInline(&delta.x);
            n = 0;
            dist2 = FlockSq(flock->cohesion_radius);
            for (j = 0; j < flock->count; j++) {
              if (j != i && flock->creatures[j].dist2 < dist2) {
                n++;
                NuVecAddInline(&delta.x, &delta.x, &flock->creatures[j].pos.x);
              }
            }
            if (n != 0) {
              NuVecScaleInline(&delta.x, &delta.x, 1.0f / n);
              NuVecSubInline(&delta.x, &delta.x, &pos.x);
              if (n > flock->crowd_count) {
                k = flock->cohesion * -0.01f;
              } else {
                k = flock->cohesion * 0.01f;
              }
              NuVecScaleInline(&delta.x, &delta.x, k);
              NuVecAddInline(&step.x, &step.x, &delta.x);
            }
            NuVecZeroInline(&delta.x);
            n = 0;
            dist2 = FlockSq(flock->alignment_radius);
            for (j = 0; j < flock->count; j++) {
              if (j != i && flock->creatures[j].dist2 < dist2) {
                n++;
                NuVecAddInline(&delta.x, &delta.x, &flock->creatures[j].dir.x);
              }
            }
            if (n != 0) {
              NuVecScaleInline(&delta.x, &delta.x, 1.0f / n);
              NuVecSubInline(&delta.x, &delta.x, &step.x);
              if (n > flock->crowd_count) {
                k = flock->alignment * -4.0f;
              } else {
                k = flock->alignment * 4.0f;
              }
              NuVecScaleInline(&delta.x, &delta.x, k);
              NuVecAddInline(&step.x, &step.x, &delta.x);
            }
          }
        }
      }
    pull:
      if (flock->center_pull > 0.0f) {
        NuVecSubInline(&delta.x, &flock->center.x, &pos.x);
        NuVecScaleInline(&delta.x, &delta.x, flock->center_pull);
        NuVecAddInline(&step.x, &step.x, &delta.x);
      }
      if (speed > target_speed) {
        speed *= 1.0f - FRAMETIME * 2.0f;
        if (speed < target_speed) {
          speed = target_speed;
        }
      } else if (speed < target_speed) {
        speed *= 1.0f + FRAMETIME * 2.0f;
        if (speed > target_speed) {
          speed = target_speed;
        }
      }
      NuVec3NormaliseUnk(&step.x, &step.x);
      dir = step;
      NuVecScaleInline(&step.x, &step.x, speed);
      angle = FlockAngle_00667c60(&dir.x);
      NuVecScaleInline(&step.x, &step.x, FRAMETIME);
      NuVecAddInline(&pos.x, &pos.x, &step.x);
      if (!(flock->flags & 0x4000)) {
        if (flock->flags & 8) {
          FlockBounce_00667ba0(&flock->area_size.x, &dir.x, &pos.x,
                               &flock->center.x, -flock->radius);
          if (dir.y < 0.0f) {
            if (pos.y < flock->center.y - flock->area_size.y - flock->radius) {
              pos.y = flock->center.y - flock->area_size.y - flock->radius;
              dir.y = dir.y * -0.25f;
              creature->climb = 0.0f;
            }
          } else {
            if (pos.y > flock->area_size.y + flock->center.y - flock->radius) {
              pos.y = flock->area_size.y + flock->center.y - flock->radius;
              dir.y = dir.y * -0.25f;
              creature->climb = 0.0f;
            }
          }
        } else {
          FlockClampSphere_00667680(&flock->center.x, &pos.x,
                                    flock->area_radius, &dir.x, -flock->radius);
        }
      }
      creature->pos = pos;
      creature->angle = angle;
      creature->speed = speed;
      creature->dir = dir;
      creature->segment = (u8)segment;
    } else if (spawn) {
      creature->flags = flags | 1;
      flock->spawn_timer += flock->spawn_interval;
      flock->spawned_count++;
      if (flock->spawn_timer > 0.0f) {
        spawn = 0;
      }
    }
  }
}

static __inline void FlockPerpXZ_006696e0(f32 *out, f32 *in) {
  out[0] = -in[2];
  out[2] = in[0];
}
static __inline void FlockRight_006696e0(f32 *out, f32 *in) {
  out[0] = in[2];
  out[2] = -in[0];
}
static __inline void FlockSubXZ_006696e0(f32 *out, f32 *a, f32 *b) {
  out[0] = a[0] - b[0];
  out[2] = a[2] - b[2];
}
static __inline f32 FlockMagSqrXZ_006696e0(f32 *v) {
  f32 r = v[0] * v[0] + v[2] * v[2];
  return r;
}
static __inline void FlockTurnXZ_006696e0(f32 *out, f32 *in, f32 s, f32 c) {
  f32 x = in[0] * c + in[2] * s;
  out[2] = in[2] * c - in[0] * s;
  out[0] = x;
}
static __inline void FlockNormaliseXZ_006696e0(f32 *in, f32 *out) {
  f32 len = NuSqrtSafe(FlockMagSqrXZ_006696e0(in));
  f32 scale;
  if (len > 0.000001f) {
    scale = 1.0f / len;
  } else {
    scale = 0.0f;
  }
  out[0] = in[0] * scale;
  out[2] = in[2] * scale;
}
static __inline f32 FlockAngleXZ_006696e0(f32 *dir) {
  f32 dot = dir[0] * v001.x + dir[2] * v001.z;
  f32 angle = FUN_00665a10(dot);
  if (dir[0] < 0.0f) {
    angle = 6.2831854820251465 - angle;
  }
  return angle;
}

// Moves the creatures of a walking flock: the flat (xz) form of FUN_00667c60.
// A creature that is about to hit something also looks 20 degrees to both
// sides and turns to the free one.
// STUB: LEGOBATMAN 0x006696e0
void FUN_006696e0(void *world, GIZFLOCK *f) {
  FlockView_00667c60 *flock = (FlockView_00667c60 *)f;
  f32 max_speed = flock->max_speed;
  i32 segment = 0;
  f32 slow_speed = flock->slow_factor * flock->max_speed;
  f32 scared_speed = flock->scared_factor * flock->max_speed;
  f32 look_time = flock->look_time;
  f32 spline_speed = flock->spline_speed * max_speed;
  f32 side_sin = NuSinApproxRad_006657d0(0.34906587f);
  f32 side_cos = NuSinApproxRad_006657d0(1.9198623f);
  nuvec_s rays[2]; // the view direction turned to each side
  rays[0].y = 0.0f;
  rays[1].y = 0.0f;
  f32 rest_from = flock->rest_max + 5.0;
  f32 rest_to = flock->rest_max + 8.0;
  i32 spawn = 0;
  FlockCreature_00667c60 *creature;
  u32 i;
  flock->spawn_timer -= FRAMETIME;
  if (flock->spawn_timer < 0.0f) {
    spawn = 1;
  }
  creature = flock->creatures;
  for (i = 0; i < flock->count; i++, creature++) {
    u8 flags = creature->flags;
    if (flags & 1) {
      nuvec_s pos;
      nuvec_s dir;
      nuvec_s step;
      nuvec_s delta;
      nuvec_s hit;
      nuvec_s side;
      nuvec_s target;
      nuvec_s away;
      f32 dists[2];
      f32 hits[2]; // kind of each side's nearest hit
      f32 speed;
      f32 target_speed;
      f32 look;
      f32 nearest;
      f32 nearest2;
      f32 sign;
      f32 angle;
      f32 dist;
      f32 dist2;
      f32 limit;
      i32 hit_type; // kind of the nearest hit
      i32 avoiding;
      i32 scared;
      i32 spread;
      i32 both_clear; // nothing ahead on either side
      u32 j;
      pos = creature->pos;
      speed = creature->speed;
      dir = creature->dir;
      FlockScaleXZ_00667c60(&step.x, &dir.x, speed);
      target_speed = max_speed;
      look = speed * look_time;
      nearest = look;
      nearest2 = look * look;
      side.x = 0.0f;
      side.z = 0.0f;
      hit_type = 0;
      avoiding = 0;
      scared = 0;
      spread = 0;
      GIZFLOCKPOINT *point = flock->points;
      for (j = 0;
           j < (u32)(flock->point_count + ((sGizFlockSys *)world)->moved_count +
                     ((sGizFlockSys *)world)->w2c);
           j++, point++) {
        if (j == flock->point_count) {
          point = ((sGizFlockSys *)world)->points_end;
        }
        if (point->flags & 4) {
          if (point->type == 0) {
            dist = FlockRayCircle_00668f60(&point->pos.x, &pos.x, &dir.x,
                                           point->f18, look, flock->radius);
            if (dist < nearest) {
              nearest = dist;
              nearest2 = dist * dist;
              hit = point->pos;
              sign = 1.0f;
              hit_type = 1;
            }
          } else {
            dist = FlockRayBox_00669280(&point->pos.x, &point->v0c.x, &dir.x,
                                        &pos.x, look, flock->radius);
            if (dist < nearest2) {
              nearest = NuSqrtSafe(dist);
              nearest2 = dist;
              hit = point->pos;
              sign = 1.0f;
              hit_type = 2;
            }
          }
        }
      }
      for (j = 0; j < (u32)g_unk00ad2588; j++) {
        Boid0066b400 *boid = &g_unk00ad2288[j];
        FlockSubXZ_006696e0(&delta.x, &pos.x, boid->pos);
        dist = look + boid->scale;
        if (FlockMagSqrXZ_006696e0(&delta.x) < FlockSq(dist)) {
          target_speed = scared_speed;
          if (speed < slow_speed) {
            speed = slow_speed;
          }
          scared = 1;
          dist = FlockRayCircle_00668f60(boid->pos, &pos.x, &dir.x, boid->scale,
                                         look, 0.0f);
          if (dist < nearest) {
            nearest = dist;
            nearest2 = dist * dist;
            hit = *(nuvec_s *)boid->pos;
            sign = 1.0f;
            hit_type = 3;
          }
        }
      }
      if (!(flock->flags & 0x4000)) {
        if (flock->flags & 8) {
          dist =
              FlockRayBox2_00669500(&flock->area_size.x, &dir.x,
                                    &flock->center.x, &pos.x, -flock->radius);
          if (dist < nearest2) {
            nearest = NuSqrtSafe(dist);
            hit = flock->center;
            sign = -1.0f;
            hit_type = 4;
          }
        } else {
          dist = FlockRayCircleExit_006690a0(&flock->center.x, &dir.x, &pos.x,
                                             flock->area_radius, look,
                                             -flock->radius);
          if (dist < nearest) {
            nearest = dist;
            hit = flock->center;
            sign = -1.0f;
            hit_type = 4;
          }
        }
      }
      if (hit_type != 0) {
        u32 k;
        avoiding = 1;
        both_clear = 0;
        FlockTurnXZ_006696e0(&rays[0].x, &dir.x, -side_sin, side_cos);
        FlockTurnXZ_006696e0(&rays[1].x, &dir.x, side_sin, side_cos);
        for (k = 0; k < 2; k++) {
          dists[k] = look;
          point = flock->points;
          for (j = 0; j < (u32)(flock->point_count +
                                ((sGizFlockSys *)world)->moved_count +
                                ((sGizFlockSys *)world)->w2c);
               j++, point++) {
            if (j == flock->point_count) {
              point = ((sGizFlockSys *)world)->points_end;
            }
            if (point->flags & 4) {
              if (point->type == 0) {
                dist =
                    FlockRayCircle_00668f60(&point->pos.x, &pos.x, &rays[k].x,
                                            point->f18, look, flock->radius);
                if (dist < dists[k]) {
                  dists[k] = dist;
                  hits[k] = 1.0f;
                }
              } else {
                dist = FlockRayBox_00669280(&point->pos.x, &point->v0c.x,
                                            &rays[k].x, &pos.x, look,
                                            flock->radius);
                if (dist < FlockSq(dists[k])) {
                  dist = NuSqrtSafe(dist);
                  dists[k] = dist;
                  hits[k] = 2.0f;
                }
              }
            }
          }
          for (j = 0; j < (u32)g_unk00ad2588; j++) {
            Boid0066b400 *boid = &g_unk00ad2288[j];
            dist = FlockRayCircle_00668f60(boid->pos, &pos.x, &rays[k].x,
                                           boid->scale, look, 0.0f);
            if (dist < dists[k]) {
              dists[k] = dist;
              hits[k] = 3.0f;
            }
          }
          if (!(flock->flags & 0x4000)) {
            if (flock->flags & 8) {
              dist = FlockRayBox2_00669500(&flock->area_size.x, &rays[k].x,
                                           &flock->center.x, &pos.x,
                                           -flock->radius);
              if (dist < FlockSq(dists[k])) {
                dist = NuSqrtSafe(dist);
                dists[k] = dist;
                hits[k] = 4.0f;
              }
            } else {
              dist = FlockRayCircleExit_006690a0(&flock->center.x, &rays[k].x,
                                                 &pos.x, flock->area_radius,
                                                 look, -flock->radius);
              if (dist < dists[k]) {
                dists[k] = dist;
                hits[k] = 4.0f;
              }
            }
          }
        }
        if (dists[0] == look && dists[1] == look) {
          both_clear = 1;
        } else {
          if (flags & 4) {
            FlockPerpXZ_006696e0(&side.x, &dir.x);
          } else if (flags & 8) {
            FlockRight_006696e0(&side.x, &dir.x);
          } else if (dists[1] < dists[0]) {
            FlockPerpXZ_006696e0(&side.x, &dir.x);
            flags = (flags & ~8) | 4;
            creature->flags = flags;
          } else {
            FlockRight_006696e0(&side.x, &dir.x);
            flags = (flags & ~4) | 8;
            creature->flags = flags;
          }
          flags = creature->flags;
          if (flags & 4) {
            if (nearest > dists[1]) {
              nearest = dists[1];
            }
          } else {
            if (nearest > dists[0]) {
              nearest = dists[0];
            }
          }
        }
      }
      if (hit_type != 0) {
        if (both_clear) {
          FlockPerpXZ_006696e0(&side.x, &dir.x);
          FlockSubXZ_006696e0(&delta.x, &pos.x, &hit.x);
          dist2 = FlockMagSqrXZ_006696e0(&delta.x);
          FlockAddXZ_00667c60(&delta.x, &delta.x, &side.x);
          if (dist2 > FlockMagSqrXZ_006696e0(&delta.x)) {
            FlockNegXZ_00667c60(&side.x, &side.x);
          }
          creature->flags = flags & 0xf3;
          FlockScaleXZ_00667c60(&side.x, &side.x, sign);
        }
        if (nearest != 0.0f) {
          f32 k;
          FlockScaleXZ_00667c60(&side.x, &side.x, speed * 0.03f);
          k = (target_speed - slow_speed) * (nearest / look);
          target_speed = slow_speed + k;
        } else {
          FlockScaleXZ_00667c60(&side.x, &side.x, 0.03f);
          target_speed = slow_speed;
        }
        FlockAddXZ_00667c60(&step.x, &step.x, &side.x);
      } else {
        flags &= 0xf3;
        creature->flags = flags;
      }
      if (flock->spline.hdr != NULL) {
        segment = creature->segment;
        if (!FUN_00666890(&flock->spline, &target.x, &segment, &creature->frac,
                          FRAMETIME * spline_speed, 0)) {
          f32 radius2;
          NuVecSubInline(&delta.x, &pos.x, &target.x);
          radius2 = FlockSq(flock->spline_radius);
          if (radius2 > 0.0f) {
            NuVecScaleInline(&delta.x, &delta.x,
                             NuVecMagSqrInline(&delta.x) / radius2 * -0.002f);
            NuVecAddInline(&step.x, &step.x, &delta.x);
          }
        }
      }
      if (!avoiding && !scared) {
        if (flock->rest_max > 0.0f) {
          if (creature->rest_timer <= flock->rest_max) {
            creature->rest_timer += FRAMETIME;
            if (creature->rest_timer > flock->rest_max) {
              creature->rest_timer =
                  NuRandFloat() * (rest_to - rest_from) + flock->rest_max;
              target_speed = 0.01f;
            }
          } else {
            creature->rest_timer += FRAMETIME;
            target_speed = 0.01f;
            if (creature->rest_timer > rest_to) {
              creature->rest_timer =
                  NuRandFloat() * (flock->rest_max - flock->rest_min);
              speed = slow_speed;
            }
          }
        }
        if (creature->rest_timer <= flock->rest_max) {
          if (flock->turn_rate > 0.0f) {
            creature->turn +=
                FlockRandSigned_00667c60() * flock->turn_rate * FRAMETIME;
            limit = -flock->turn_max;
            if (creature->turn < limit) {
              creature->turn = limit;
            } else if (creature->turn > flock->turn_max) {
              creature->turn = flock->turn_max;
            }
            FlockRotateY_00667c60(&delta.x, &v001.x, creature->turn * 0.2f);
            NuVecAddInline(&delta.x, &delta.x, &v001.x);
            NuVecScaleInline(&delta.x, &delta.x, 0.5f);
            FlockRotateY_00667c60(&step.x, &step.x,
                                  FlockAngle_00667c60(&delta.x));
          }
          if (flock->flags & 1) {
            f32 k;
            u32 n;
            for (j = 0; j < flock->count; j++) {
              FlockCreature_00667c60 *other = &flock->creatures[j];
              FlockSubXZ_006696e0(&delta.x, &other->pos.x, &pos.x);
              other->dist2 = FlockMagSqrXZ_006696e0(&delta.x);
            }
            away.x = 0.0f;
            away.z = 0.0f;
            spread = 1;
            dist2 = FlockSq(flock->away_radius);
            for (j = 0; j < flock->count; j++) {
              if (j != i && flock->creatures[j].dist2 < dist2) {
                FlockSubXZ_006696e0(&delta.x, &flock->creatures[j].pos.x,
                                    &pos.x);
                FlockSubXZ_006696e0(&away.x, &away.x, &delta.x);
              }
            }
            delta.x = 0.0f;
            delta.z = 0.0f;
            n = 0;
            dist2 = FlockSq(flock->cohesion_radius);
            for (j = 0; j < flock->count; j++) {
              if (j != i && flock->creatures[j].dist2 < dist2) {
                n++;
                FlockAddXZ_00667c60(&delta.x, &delta.x,
                                    &flock->creatures[j].pos.x);
              }
            }
            if (n != 0) {
              FlockScaleXZ_00667c60(&delta.x, &delta.x, 1.0f / n);
              FlockSubXZ_006696e0(&delta.x, &delta.x, &pos.x);
              if (n > flock->crowd_count) {
                k = flock->cohesion * -0.01f;
              } else {
                k = flock->cohesion * 0.01f;
              }
              FlockScaleXZ_00667c60(&delta.x, &delta.x, k);
              FlockAddXZ_00667c60(&step.x, &step.x, &delta.x);
            }
            delta.x = 0.0f;
            delta.z = 0.0f;
            n = 0;
            dist2 = FlockSq(flock->alignment_radius);
            for (j = 0; j < flock->count; j++) {
              if (j != i && flock->creatures[j].dist2 < dist2) {
                n++;
                FlockAddXZ_00667c60(&delta.x, &delta.x,
                                    &flock->creatures[j].dir.x);
              }
            }
            if (n != 0) {
              FlockScaleXZ_00667c60(&delta.x, &delta.x, 1.0f / n);
              FlockSubXZ_006696e0(&delta.x, &delta.x, &step.x);
              if (n > flock->crowd_count) {
                k = flock->alignment * -4.0f;
              } else {
                k = flock->alignment * 4.0f;
              }
              FlockScaleXZ_00667c60(&delta.x, &delta.x, k);
              FlockAddXZ_00667c60(&step.x, &step.x, &delta.x);
            }
          }
          if (flock->center_pull > 0.0f) {
            FlockSubXZ_006696e0(&delta.x, &flock->center.x, &pos.x);
            FlockScaleXZ_00667c60(&delta.x, &delta.x, flock->center_pull);
            FlockAddXZ_00667c60(&step.x, &step.x, &delta.x);
          }
        }
      }
      if (speed > target_speed) {
        speed *= 1.0f - FRAMETIME * 2.0f;
        if (speed < target_speed) {
          speed = target_speed;
        }
      } else if (speed < target_speed) {
        speed *= 1.0f + FRAMETIME * 2.0f;
        if (speed > target_speed) {
          speed = target_speed;
        }
      }
      FlockNormaliseXZ_006696e0(&step.x, &step.x);
      dir = step;
      FlockScaleXZ_00667c60(&step.x, &step.x, speed);
      angle = FlockAngleXZ_006696e0(&dir.x);
      if (spread) {
        FlockAddXZ_00667c60(&step.x, &step.x, &away.x);
      }
      FlockScaleXZ_00667c60(&step.x, &step.x, FRAMETIME);
      FlockAddXZ_00667c60(&pos.x, &pos.x, &step.x);
      if (!(flock->flags & 0x4000)) {
        if (flock->flags & 8) {
          FlockBounce_00669620(&flock->area_size.x, &dir.x, &pos.x,
                               &flock->center.x, -flock->radius);
        } else {
          FUN_006691c0(&flock->center.x, &pos.x, flock->area_radius,
                       -flock->radius);
        }
      }
      creature->pos = pos;
      creature->angle = angle;
      creature->speed = speed;
      creature->dir = dir;
      creature->segment = (u8)segment;
    } else if (spawn) {
      creature->flags = flags | 1;
      flock->spawn_timer += flock->spawn_interval;
      flock->spawned_count++;
      if (flock->spawn_timer > 0.0f) {
        spawn = 0;
      }
    }
  }
}
// FUNCTION: LEGOBATMAN 0x0066acd0
static __declspec(noinline) void FUN_0066acd0(void *world, GIZFLOCK *f) {
  if (f->w1bc != 0) {
    GameAudio_PlaySfxById(GetSfxId("Bat_Swarm"), &f->v1c4, 0, 0);
  }
  if (f->flags_lo & 2) {
    FUN_00667c60(world, f);
  } else {
    FUN_006696e0(world, f);
  }
}

// Keeps FUN_0066acd0 alive and static; no caller is known.
void Unk_InlineUser_0066acd0(void *world, GIZFLOCK *f) {
  FUN_0066acd0(world, f);
}

// FUNCTION: LEGOBATMAN 0x0066ad20
static __declspec(noinline) void FUN_0066ad20(numtx_s *m, nuvec_s *pos,
                                              f32 angle) {
  NuMtxSetRotationY(m, 0x8000 - (i32)(angle * (f64)-10430.378f));
  m->m30 = pos->x;
  m->m31 = pos->y;
  m->m32 = pos->z;
}

// Keeps FUN_0066ad20 alive and static; no caller is known.
void Unk_InlineUser_0066ad20(numtx_s *m, nuvec_s *pos, f32 angle) {
  FUN_0066ad20(m, pos, angle);
}

// Animates one flock's creature models (char special) or draws its creature
// specials (extra special); the flock arrives in esi.
// FUNCTION: LEGOBATMAN 0x0066ad60
static void FUN_0066ad60(FlockDrawView *f) {
  Blk8 blks[5];
  ANIMPACKET_s full;
  numtx_s mtx;
  nuvec_s d;
  FlockPlayerView *p1;
  FlockPlayerView *p2;
  MINIANIMPACKET_s *pk;
  FlockCreatureView *c;
  FlockCharModel *model;
  f32 t;
  f32 dist;
  f32 step;
  f32 acc;
  i32 i;
  i32 b;
  i32 per;
  i32 idx;
  i32 nxt;

  if (f->flags & 0x10000) {
    t = f->anim_time;
    memset(blks, 0, sizeof(blks));
    for (i = 0; i < 5; i++) {
      idx = (i32)t;
      blks[i].idx = idx;
      nxt = idx + 1;
      blks[i].weight = 1.0f - (t - idx);
      if (nxt >= 8)
        nxt = 0;
      t = (f32)(t + 1.3333333730697632);
      blks[i].next = nxt;
      blks[i].d = 0x20;
      blks[i].c = 0x80;
      blks[i].b = 0x80;
      blks[i].a = 0x80;
      if (t >= 8.0f)
        t = (f32)(t - 8.0);
    }
    f->anim_time = f->anim_speed * FRAMETIME + f->anim_time;
    if (f->anim_time >= 8.0f)
      f->anim_time = 0.0f;
  } else if (f->flags & 0x20000) {
    if ((i16)f->char_id >= 0) {
      if (f->b1d0 & 4) {
        if (f->packets[0].requested_animation_id != g_unk00961adc) {
          step = NuAnimEndFrame(
                     apicharsys->models[apicharsys->model_ids[(i16)f->char_id]]
                         .animations[g_unk00961adc]) /
                 6.0;
          acc = 0.0f;
          for (i = 0; i < 5; i++) {
            f->packets[i].requested_animation_id = g_unk00961adc;
            ResetMiniAnimPacket(&f->packets[i], g_unk00961adc);
            f->packets[i].previous_time = acc;
            f->packets[i].current_time = acc;
            acc = acc + step;
          }
        }
      } else if (f->packets[0].requested_animation_id != g_unk00961a54) {
        step = NuAnimEndFrame(
                   apicharsys->models[apicharsys->model_ids[(i16)f->char_id]]
                       .animations[g_unk00961a54]) /
               6.0;
        acc = 0.0f;
        for (i = 0; i < 5; i++) {
          f->packets[i].requested_animation_id = g_unk00961a54;
          ResetMiniAnimPacket(&f->packets[i], g_unk00961a54);
          f->packets[i].previous_time = acc;
          f->packets[i].current_time = acc;
          acc = acc + step;
        }
      }
    }
  }
  if ((f->flags & 0x20000) && (i16)f->char_id >= 0) {
    per = (i32)f->count / 5;
    pk = &f->packets[0];
    b = 0;
    UpdateMiniAnimPacket((CHARACTER_MODEL_LAYERS *)&apicharsys
                             ->models[apicharsys->model_ids[(i16)f->char_id]],
                         pk, FRAMETIME * 30.0, 1.0f, FRAMETIME);
    AnimPacket_MiniToFull(pk, &full);
    for (i = 0; i < f->count; i++) {
      if ((f->creatures[i].flags & 1) && !(f->creatures[i].flags & 2)) {
        c = &f->creatures[i];
        NuMtxSetRotationY(&mtx, 0x8000 - (i32)(c->angle * -10430.3779296875));
        mtx.m30 = c->pos.x;
        mtx.m31 = c->pos.y;
        mtx.m32 = c->pos.z;
        FUN_00401c58(
            &apicharsys->models[apicharsys->model_ids[(i16)f->char_id]], &full,
            &mtx, 0, 0, 0, 0,
            *(i32 *)(*(u8 **)(apicharsys->char_data + (i16)f->char_id * 0x48 +
                              0x24) +
                     0x160),
            0);
        if (--per == 0) {
          per = (i32)f->count / 5;
          b++;
          if (b < 5) {
            UpdateMiniAnimPacket(
                (CHARACTER_MODEL_LAYERS *)&apicharsys
                    ->models[apicharsys->model_ids[(i16)f->char_id]],
                &f->packets[b], FRAMETIME * 30.0, 1.0f, FRAMETIME);
            AnimPacket_MiniToFull(&f->packets[b], &full);
          }
        }
      }
    }
  } else {
    c = f->creatures;
    p1 = 0;
    p2 = 0;
    if (g_unk00ab3960 != 0 && (g_unk00ab3960->flags & 1) &&
        (g_unk00ab3960->flags & 0x1000) && (g_unk00ab3960->flags & 0x80))
      p1 = g_unk00ab3960;
    if (g_unk00ab3964 != 0 && (g_unk00ab3964->flags & 1) &&
        (g_unk00ab3964->flags & 0x1000) && (g_unk00ab3964->flags & 0x80))
      p2 = g_unk00ab3964;
    per = (i32)f->count / 5;
    b = 0;
    SetRndrBlock(&blks[0], 1);
    for (i = 0; i < f->count; i++) {
      if ((c->flags & 1) && !(c->flags & 2)) {
        NuMtxSetRotationY(&mtx, 0x8000 - (i32)(c->angle * -10430.3779296875));
        mtx.m30 = c->pos.x;
        mtx.m31 = c->pos.y;
        mtx.m32 = c->pos.z;
        if (NuSpecialDrawAt(&f->special, &mtx)) {
          f->hit_count++;
          if (p1 != 0) {
            d.x = p1->pos.x - c->pos.x;
            d.y = p1->pos.y - c->pos.y;
            d.z = p1->pos.z - c->pos.z;
            dist = d.x * d.x + d.y * d.y + d.z * d.z;
            if (dist < f->min_dist) {
              f->min_dist = dist;
              f->min_pos = c->pos;
            }
            if (p2 != 0) {
              d.x = p2->pos.x - c->pos.x;
              d.y = p2->pos.y - c->pos.y;
              d.z = p2->pos.z - c->pos.z;
              dist = d.x * d.x + d.y * d.y + d.z * d.z;
              if (dist < f->min_dist) {
                f->min_dist = dist;
                f->min_pos = c->pos;
              }
            }
          }
        }
        if (--per == 0) {
          per = (i32)f->count / 5;
          b++;
          if (b < 5)
            SetRndrBlock(&blks[b], 1);
        }
      }
      c++;
    }
  }
}

struct FlockEntry {
  u8 pad0[0x1d0];
  u8 flags;
  u8 pad1d1[3];
};

// FUNCTION: LEGOBATMAN 0x0066b780
void FUN_0066b780(void *unused, u8 *sys) {
  i32 i, j;
  for (i = 0; i < *(u16 *)(sys + 4); i++) {
    if ((*(FlockEntry **)sys)[i].flags & 1)
      FUN_0066ad60((FlockDrawView *)&(*(FlockEntry **)sys)[i]);
  }
  for (j = 0; j < *(u16 *)(sys + 0x10); j++) {
    if ((*(FlockEntry **)(sys + 0xc))[j].flags & 1)
      FUN_0066ad60((FlockDrawView *)&(*(FlockEntry **)(sys + 0xc))[j]);
  }
}

// FUNCTION: LEGOBATMAN 0x0066b7f0
static i32 GizFlock_AssignCreatures(WORLDINFO_s *world) {
  sGizFlockSys *sys;
  GIZFLOCKCREATURE *creature;
  i16 remaining;
  i32 i;

  if (world == NULL || (sys = world->gizflock_sys) == NULL)
    return 0;
  remaining = world->current_level->max_flock_creatures;
  creature = sys->creatures;
  for (i = 0; i < sys->count; i++) {
    if (remaining <= 0) {
      sys->flocks[i].creatures = NULL;
      sys->flocks[i].creature_count = 0;
    } else {
      GIZFLOCK *flocks = sys->flocks;

      flocks[i].creatures = creature;
      if (sys->flocks[i].creature_count > remaining)
        sys->flocks[i].creature_count = remaining;
      creature += sys->flocks[i].creature_count;
      remaining -= sys->flocks[i].creature_count;
    }
  }
  return 1;
}

struct GizFlockAlloc {
  char pad0[0xc];
  GIZFLOCK *items; // 0x0c
  u16 next;        // 0x10
  u16 pad12;
  GIZFLOCKCREATURE *creatures; // 0x14
  char pad18[0x5e - 0x18];
  u16 capacity; // 0x5e
  u16 max_creatures;
};
struct GizFlockAllocOwner {
  char pad0[0x4818];
  GizFlockAlloc *alloc;
};

// FUNCTION: LEGOBATMAN 0x0066b8b0
static GIZFLOCKCREATURE *FUN_0066b8b0(GizFlockAllocOwner *owner, u16 *out) {
  GizFlockAlloc *a;
  GIZFLOCKCREATURE *creature;
  i16 remaining;
  i32 i;

  if (owner == NULL || (a = owner->alloc) == NULL)
    return NULL;
  creature = a->creatures;
  if (creature == NULL)
    return NULL;
  remaining = a->max_creatures;
  i = a->next;
  if (i > 0) {
    u8 *p = (u8 *)a->items + 0x14;
    do {
      remaining -= *(u16 *)p;
      creature += *(u16 *)p;
      p += 0x1d4;
    } while (--i != 0);
  }
  if (remaining <= 0)
    goto none;
  if (remaining < *out)
    *out = remaining;
  return creature;
none:
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0066b920
char *FUN_0066b920(GizFlockAllocOwner *owner, u16 value) {
  GizFlockAlloc *a = owner->alloc;
  GIZFLOCK *item = NULL;
  u16 idx = a->next;
  if (idx < a->capacity) {
    item = a->items + idx;
    GIZFLOCKCREATURE *r = FUN_0066b8b0(owner, &value);
    item->creatures = r;
    if (r == 0) {
      return NULL;
    }
    item->creature_count = value;
    a->next += 1;
  }
  return (char *)item;
}

// GLOBAL: LEGOBATMAN 0x00ad2591
extern u8 g_unk00ad2591;
// GLOBAL: LEGOBATMAN 0x00ad2594
extern u16 g_unk00ad2594;

// FUNCTION: LEGOBATMAN 0x0066b970
sGizFlockSys *FUN_0066b970(WORLDINFO_s *world) {
  sGizFlockSys *sys;
  sys =
      (sGizFlockSys *)GameBufferAlloc(&world->buf104, &world->bufEnd108, 0x64);
  if (world->current_level->max_flocks > 0) {
    sys->flocks =
        (GIZFLOCK *)GameBufferAlloc(&world->buf104, &world->bufEnd108,
                                    world->current_level->max_flocks * 0x1d4);
  }
  if ((u16)world->current_level->max_flock_creatures > 0) {
    sys->creatures = (GIZFLOCKCREATURE *)GameBufferAlloc(
        &world->buf104, &world->bufEnd108,
        (u16)world->current_level->max_flock_creatures * 0x38);
  }
  i32 points = world->current_level->max_dynamic_flock_antinodes +
               world->current_level->max_flock_antinodes + g_unk00ad2591;
  if (points != 0) {
    sys->points = (GIZFLOCKPOINT *)GameBufferAlloc(
        &world->buf104, &world->bufEnd108, points * 0x60);
    sys->points_top = sys->points + world->current_level->max_flock_antinodes;
  }
  sys->dyn_point_cap =
      world->current_level->max_dynamic_flock_antinodes + g_unk00ad2591;
  sys->dyn_flock_cap = world->current_level->max_dynamic_flocks + g_unk00ad2590;
  if (sys->dyn_flock_cap != 0) {
    sys->dyn_flocks = (GIZFLOCK *)GameBufferAlloc(
        &world->buf104, &world->bufEnd108, sys->dyn_flock_cap * 0x1d4);
  }
  sys->dyn_creature_cap =
      world->current_level->max_dynamic_flock_creatures + g_unk00ad2594;
  if (sys->dyn_creature_cap != 0) {
    sys->dyn_creatures = (GIZFLOCKCREATURE *)GameBufferAlloc(
        &world->buf104, &world->bufEnd108, sys->dyn_creature_cap * 0x38);
  }
  sys->count = 0;
  sys->dyn_count = 0;
  sys->point_count = 0;
  sys->w2c = 0;
  world->gizflock_sys = sys;
  return sys;
}

// FUNCTION: LEGOBATMAN 0x0066baf0
static void GizFlock_SortPoints(sGizFlockSys *sys) {
  GIZFLOCKPOINT tmp;
  GIZFLOCKPOINT *last;
  i32 i;
  i32 j;
  i32 k;

  sys->points_end = sys->points_top = &sys->points[sys->point_count];
  last = sys->points_end - 1;
  sys->moved_count = 0;
  for (i = 0; i < sys->point_count; i++) {
    if (sys->points[i].flags & 1) {
      tmp = sys->points[i];
      sys->point_count--;
      for (j = i; j < sys->point_count + sys->moved_count; j++)
        sys->points[j] = sys->points[j + 1];
      *last = tmp;
      sys->points_end--;
      sys->moved_count++;
      for (k = 0; k < sys->count; k++) {
        if (sys->flocks[k].points > &sys->points[i])
          sys->flocks[k].points--;
      }
      i--;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0066bc00
static i32 GizFlock_FindExtraSpecial(WORLDINFO_s *world, nuhspecial_s *special,
                                     char *name, f32 *anim_speed) {
  sGizFlockSys *sys;
  i32 i;

  if (world == NULL || (sys = world->gizflock_sys) == NULL || special == NULL)
    return 0;
  for (i = 0; i < sys->extra_count; i++) {
    nugscn_s *scene = sys->extras[i].scene;
    if (NuSpecialFind(scene, special, name, 1)) {
      *anim_speed = sys->extras[i].anim_speed;
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0066bc70
i32 GizFlock_Load(void *world_ptr, void *sys_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  sGizFlockSys *sys = (sGizFlockSys *)sys_ptr;
  char name[0x100];
  GIZFLOCK *flock;
  i32 version;
  u32 count;
  u32 total;
  u32 i;
  i32 j;
  i32 n;
  GIZFLOCKPOINT *point;

  if (sys->count == 0) {
    count = edSpline_GetNumSplines(world);
    total = 0;
    for (i = 0; i < count; i++) {
      if (edSpline_GetSplineType(world, i) == g_unk00ad1fd0)
        total += *edSpline_GetSplinePtr(world, i);
    }
    if (total > 0) {
      sys->p30 = GameBufferAlloc(&world->buf104, &world->bufEnd108, total * 4);
      GizFlock_CalcSplineLengths(world);
    }
    version = EdFileReadInt();
    sys->count = EdFileReadShort();
    point = sys->points;
    flock = sys->flocks;
    for (i = 0; i < sys->count; i++, flock++) {
      n = EdFileReadChar();
      if (n != 0) {
        EdFileRead(flock->name, n);
        flock->name[n] = 0;
      }
      n = EdFileReadChar();
      memset(&flock->special, 0, sizeof(flock->special));
      if (n != 0) {
        EdFileRead(name, n);
        name[n] = 0;
      } else {
        NuStrCpy(name, "Bat_Special");
      }
      if (GizFlock_FindExtraSpecial(world, &flock->special, name,
                                    &flock->anim_speed)) {
        flock->char_special = 0;
        flock->extra_special = 1;
      } else if (g_unk00ad68fc != NULL && g_unk00ad6904 != NULL) {
        i32 id;
        for (j = 0; (id = g_unk00ad68fc(j)) != -1; j++) {
          if (NuStrCmp(name, g_unk00ad6904(id)) == 0) {
            flock->char_id = id;
            flock->extra_special = 0;
            flock->char_special = 1;
            break;
          }
        }
      }
      flock->creature_count = EdFileReadShort();
      *(u32 *)((u8 *)flock + 0x18) = EdFileReadUnsignedInt();
      EdFileReadNuVec(&flock->position);
      flock->f34[0] = EdFileReadFloat();
      flock->f34[1] = EdFileReadFloat();
      flock->f34[2] = EdFileReadFloat();
      flock->f34[3] = EdFileReadFloat();
      if (version > 1) {
        flock->f44[0] = EdFileReadFloat();
        flock->f44[1] = EdFileReadFloat();
        flock->f44[2] = EdFileReadFloat();
        flock->f44[3] = EdFileReadFloat();
      }
      flock->w54 = EdFileReadShort();
      flock->f58[0] = EdFileReadFloat();
      flock->f58[1] = EdFileReadFloat();
      flock->f58[2] = EdFileReadFloat();
      flock->f58[3] = EdFileReadFloat();
      flock->f58[4] = EdFileReadFloat();
      if (version > 1)
        flock->f80 = EdFileReadFloat();
      flock->f6c[0] = EdFileReadFloat();
      flock->f6c[1] = EdFileReadFloat();
      flock->f6c[2] = EdFileReadFloat();
      flock->f6c[3] = EdFileReadFloat();
      flock->f6c[4] = EdFileReadFloat();
      flock->f90 = EdFileReadFloat();
      EdFileReadNuVec(&flock->v94);
      flock->fa0 = EdFileReadFloat();
      n = EdFileReadChar();
      if (n != 0) {
        EdFileRead(name, n);
        name[n] = 0;
        flock->pac = edSpline_SplineFind(world, name);
        if (flock->pac != NULL)
          GizFlockSpline_SetLengthPtr(world, &flock->pac);
      }
      flock->fb4 = EdFileReadFloat();
      flock->fb8 = EdFileReadFloat();
      flock->f188 = EdFileReadFloat();
      flock->f18c = EdFileReadFloat();
      flock->point_count = EdFileReadShort();
      if (flock->point_count != 0) {
        flock->points = point;
        for (j = 0; j < flock->point_count; point++, j++) {
          flock->points[j].type = EdFileReadUnsignedChar();
          flock->points[j].flags = EdFileReadUnsignedChar();
          n = EdFileReadChar();
          if (n != 0) {
            EdFileRead(flock->points[j].name, n);
            flock->points[j].name[n] = 0;
          }
          EdFileReadNuVec(&flock->points[j].pos);
          if (flock->points[j].type == 0)
            flock->points[j].f18 = EdFileReadFloat();
          else if (flock->points[j].type == 1)
            EdFileReadNuVec(&flock->points[j].v0c);
          sys->point_count++;
        }
      }
      flock->b190 = EdFileReadUnsignedChar();
      flock->b191 = EdFileReadUnsignedChar();
      EdFileReadNuVec(&flock->v194);
      if (flock->b190 == 2 || flock->b190 == 3)
        flock->f1a0 = EdFileReadFloat();
      else if (flock->b190 == 4 || flock->b190 == 5)
        EdFileReadNuVec(&flock->v1a4);
    }
    GizFlock_AssignCreatures(world);
    GizFlock_SortPoints(sys);
    return 1;
  }
  return 0;
}

void GizFlock_EarlyUpdate(void *world, void *sys, f32 dt);
void GizFlock_Draw(void *world, void *sys, f32 dt);
void GizFlock_Activate(GIZMO *gizmo, i32 active);
void GizFlock_StoreProgress(void *world, void *unused, void *progress);
void GizFlock_Reset(void *world, void *unused, void *progress);
void *GizFlock_ReserveBufferSpace(void *world);

// GLOBAL: LEGOBATMAN 0x00967db4
i32 flock_gizmotype_id = -1;

// FUNCTION: LEGOBATMAN 0x0066c150
ADDGIZMOTYPE *GizFlock_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00ad2598
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.progress_size = 0;
  addtype.fns.late_update_fn = NULL;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = NULL;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  flock_gizmotype_id = type_id;
  addtype.name = "GizFlock";
  addtype.prefix = "";
  addtype.fns.get_max_gizmos_fn = GizFlock_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = GizFlock_AddGizmos;
  addtype.fns.early_update_fn = GizFlock_EarlyUpdate;
  addtype.fns.draw_fn = GizFlock_Draw;
  addtype.fns.get_gizmo_name_fn = GizFlock_GetGizmoName;
  addtype.fns.get_output_fn = GizFlock_GetOutput;
  addtype.fns.get_output_name_fn = GizFlock_GetOutputName;
  addtype.fns.get_num_outputs_fn = GizFlock_GetNumOutputs;
  addtype.fns.activate_fn = GizFlock_Activate;
  addtype.fns.get_pos_fn = GizFlock_GetPos;
  addtype.fns.allocate_progress_data_fn = GizFlock_AllocateProgressData;
  addtype.fns.clear_progress_fn = GizFlock_ClearProgress;
  addtype.fns.store_progress_fn = GizFlock_StoreProgress;
  addtype.fns.reset_fn = GizFlock_Reset;
  addtype.fns.reserve_buffer_space_fn = GizFlock_ReserveBufferSpace;
  addtype.fns.load_fn = GizFlock_Load;
  return &addtype;
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_00665a90(f32 *v) {
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
}

// Keeps the vector dot/magnitude copies above alive.
void Unk_InlineUser_Dot_00665af0(f32 *v) {
  v[12] = NuVecDotInline(v, v + 4);
  v[13] = NuVecMagSqrInline(v);
}

// FUNCTION: LEGOBATMAN 0x0066c270
void Unk_0066c270(void) {}
