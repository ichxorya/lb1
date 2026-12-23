// nu2api/nu3d: NuEdgeAAFilterGen (RTTI vtable 0x897d7c; saga
// nupostfilter_generic.cpp), after the nuprocesscolourfilter_gen.cpp anchor
// at 0x701e80. File boundary unproven.

#include "../nucore/common.h"
#include "../nucore/nustring.h"

struct NuPostFilterGen {
  NuPostFilterGen() : enabled(false) {}
  virtual ~NuPostFilterGen() {}
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  virtual void reset();
  virtual void resetAll();
  virtual bool isEnabled();

  bool enabled; // 0x04
  i32 program;  // 0x08
};

struct NuEdgeAAFilterGen : NuPostFilterGen {
  NuEdgeAAFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
};

// FUNCTION: LEGOBATMAN 0x00702160
NuEdgeAAFilterGen::NuEdgeAAFilterGen() {}

// SYNTHETIC: LEGOBATMAN 0x00702170 NuEdgeAAFilterGen::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x00702190
void NuEdgeAAFilterGen::initResources() {}

// FUNCTION: LEGOBATMAN 0x007021a0
void NuEdgeAAFilterGen::destroyResources() {}

// FUNCTION: LEGOBATMAN 0x007021b0
void NuEdgeAAFilterGen::initTextureResources(i32 width, i32 height) {}

// FUNCTION: LEGOBATMAN 0x007021c0
void NuEdgeAAFilterGen::destroyTextureResources() {}

// FUNCTION: LEGOBATMAN 0x007021d0
void NuEdgeAAFilterGen::render() {}

extern const f32 g_unk008510a4;

extern u8 g_unk009a2330[];

// FUNCTION: LEGOBATMAN 0x007021e0
static i32 FUN_007021e0(i32 n, const i16 *p) {
  i32 hash = n;
  if (n <= 0 || p == 0)
    return 0;
  i32 rem = n & 3;
  n >>= 2;
  for (; n > 0; n--) {
    hash += p[0];
    hash ^= (p[1] ^ (hash << 5)) << 11;
    p += 2;
    hash += hash >> 11;
  }
  switch (rem) {
  case 3:
    hash += p[0];
    hash ^= hash << 16;
    hash ^= ((i8) * (const char *)(p + 1)) << 18;
    hash += hash >> 11;
    break;
  case 2:
    hash += p[0];
    hash ^= hash << 11;
    hash += hash >> 17;
    break;
  case 1:
    hash += *(const i8 *)p;
    hash ^= hash << 10;
    hash += hash >> 1;
    break;
  }
  hash ^= hash << 3;
  hash += hash >> 5;
  hash ^= hash << 4;
  hash += hash >> 17;
  hash ^= hash << 25;
  hash += hash >> 6;
  return hash;
}

extern u32 g_unk009a22f0[];
extern i32 g_unk009a2310[];

struct Unk7022b0Entry {
  i32 value;
  i32 hash;
  i32 count;
};

struct Unk7022b0Table {
  Unk7022b0Entry e[256];
  i32 FUN_007022b0(const char *name, i32 value);
  i32 FUN_00702340(const char *name);
};

// FUNCTION: LEGOBATMAN 0x007022b0
i32 Unk7022b0Table::FUN_007022b0(const char *name, i32 value) {
  i32 h = FUN_007021e0(NuStrLen(name), (const i16 *)name);
  Unk7022b0Entry *end = e + 256;
  Unk7022b0Entry *p;
  for (p = e; p < end; p++) {
    if (p->count > 0 && p->hash == h) {
      p->value = value;
      return p - e;
    }
  }
  for (p = e; p < end; p++) {
    if (p->count == 0) {
      p->count++;
      p->hash = h;
      p->value = value;
      return p - e;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00702340
i32 Unk7022b0Table::FUN_00702340(const char *name) {
  i32 h = FUN_007021e0(NuStrLen(name), (const i16 *)name);
  Unk7022b0Entry *end = e + 256;
  for (Unk7022b0Entry *p = e; p < end; p++) {
    if (p->count > 0 && p->hash == h)
      return p - e;
  }
  return -1;
}

static __forceinline i32 Unk007023a0Gather(i32 m, i32 s) {
  i32 r = !(m & (1 << (s + 11)));
  r = !(m & (1 << (s + 2))) + r * 2;
  r = !(m & (1 << (s + 12))) + r * 2;
  r = !(m & (1 << (s + 3))) + r * 2;
  r = !(m & (1 << (s + 8))) + r * 2;
  r = !(m & (1 << (s - 1))) + r * 2;
  r = !(m & (1 << (s + 9))) + r * 2;
  r = !(m & (1 << s)) + r * 2;
  return r;
}

// FUNCTION: LEGOBATMAN 0x007023a0
u8 FUN_007023a0(i32 *idx, u32 *mask) {
  i32 i = *idx * 4;
  i32 m = *(u32 *)((char *)g_unk009a22f0 + i) & *mask;
  if (m == 0)
    return m | 0xff;
  // Bound by reference so the helper's arithmetic is not narrowed to u8.
  const i32 &r = Unk007023a0Gather(m, *(i32 *)((char *)g_unk009a2310 + i));
  return r;
}

// Blends two 3x4-byte colour sets by *t (each set: three RGB triples at byte
// offsets 0, 4, 8, stored b,g,r) into three float vec3s, scaled to 0..1.
// A set is only used when its flag byte is non-zero.
// STUB: LEGOBATMAN 0x00702480
void FUN_00702480(u8 *c1, u8 *c2, f32 *t, u8 *f1, u8 *f2, f32 *o0, f32 *o1,
                  f32 *o2) {
  f32 w0 = (f32)((1.0f - *t) / 255.0);
  f32 w1 = (f32)(*t / 255.0);
  u8 a = *f1;
  if (a) {
    if (*f2) {
      f32 b1 = c1[0];
      f32 b2 = c2[0];
      o0[2] = b1 * w0 + b2 * w1;
      o0[1] = (f32)c1[1] * w0 + (f32)c2[1] * w1;
      o0[0] = (f32)c1[2] * w0 + (f32)c2[2] * w1;
      o1[2] = (f32)c1[4] * w0 + (f32)c2[4] * w1;
      o1[1] = (f32)c1[5] * w0 + (f32)c2[5] * w1;
      o1[0] = (f32)c1[6] * w0 + (f32)c2[6] * w1;
      o2[2] = (f32)c1[8] * w0 + (f32)c2[8] * w1;
      o2[1] = (f32)c1[9] * w0 + (f32)c2[9] * w1;
      o2[0] = (f32)c1[10] * w0 + (f32)c2[10] * w1;
    } else {
      f32 b0 = c1[0];
      o0[2] = b0 * w0;
      o0[1] = (f32)c1[1] * w0;
      o0[0] = (f32)c1[2] * w0;
      o1[2] = (f32)c1[4] * w0;
      o1[1] = (f32)c1[5] * w0;
      o1[0] = (f32)c1[6] * w0;
      o2[2] = (f32)c1[8] * w0;
      o2[1] = (f32)c1[9] * w0;
      o2[0] = (f32)c1[10] * w0;
    }
  } else if (*f2) {
    o0[2] = (f32)c2[0] * w1;
    o0[1] = (f32)c2[1] * w1;
    o0[0] = (f32)c2[2] * w1;
    o1[2] = (f32)c2[4] * w1;
    o1[1] = (f32)c2[5] * w1;
    o1[0] = (f32)c2[6] * w1;
    o2[2] = (f32)c2[8] * w1;
    o2[1] = (f32)c2[9] * w1;
    o2[0] = (f32)c2[10] * w1;
  } else if (!a) {
    o0[0] = 0.0f;
    o0[1] = 0.0f;
    o0[2] = 0.0f;
    o1[0] = 0.0f;
    o1[1] = 0.0f;
    o1[2] = 0.0f;
    o2[0] = 0.0f;
    o2[1] = 0.0f;
    o2[2] = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x007027a0
u8 FUN_007027a0(u32 *face, u8 *mask) {
  u32 f = *face;
  u8 m = g_unk009a2330[f] & *mask;
  if (m == 0) {
    return 0xf;
  }
  u8 r;
  switch (f) {
  case 0:
    r = (~(m >> 2) & 8) + (~(m >> 5) & 2) + (~(m >> 1) & 4) + 1;
    break;
  case 1:
    r = (~(m << 2) & 4) + (~(m >> 1) & 1) + (~m & 8) + 2;
    break;
  case 2:
    r = (~(m >> 3) & 8) + (~(m >> 6) & 2) + (~(m >> 4) & 1) + 4;
    break;
  case 3:
    r = (~(m >> 3) & 2) + (~(m >> 2) & 1) + (~(m * 2) & 4) + 8;
    break;
  }
  return r;
}

struct nuvec_s;
struct numtx_s;
void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);

struct Unk702b80View {
  char pad0[0x40];
  char mtx[0x40];
  f32 f80;
  f32 f84;
  f32 f88;
  u32 f8c;
  u32 f90;
  u32 f94;
  u8 *f98;
};

// Byte-for-byte twin of FUN_00702480 (same code, different address).
// STUB: LEGOBATMAN 0x00702860
void FUN_00702860(u8 *c1, u8 *c2, f32 *t, u8 *f1, u8 *f2, f32 *o0, f32 *o1,
                  f32 *o2) {
  f32 w0 = (f32)((1.0f - *t) / 255.0);
  f32 w1 = (f32)(*t / 255.0);
  u8 a = *f1;
  if (a) {
    if (*f2) {
      f32 b1 = c1[0];
      f32 b2 = c2[0];
      o0[2] = b1 * w0 + b2 * w1;
      o0[1] = (f32)c1[1] * w0 + (f32)c2[1] * w1;
      o0[0] = (f32)c1[2] * w0 + (f32)c2[2] * w1;
      o1[2] = (f32)c1[4] * w0 + (f32)c2[4] * w1;
      o1[1] = (f32)c1[5] * w0 + (f32)c2[5] * w1;
      o1[0] = (f32)c1[6] * w0 + (f32)c2[6] * w1;
      o2[2] = (f32)c1[8] * w0 + (f32)c2[8] * w1;
      o2[1] = (f32)c1[9] * w0 + (f32)c2[9] * w1;
      o2[0] = (f32)c1[10] * w0 + (f32)c2[10] * w1;
    } else {
      f32 b0 = c1[0];
      o0[2] = b0 * w0;
      o0[1] = (f32)c1[1] * w0;
      o0[0] = (f32)c1[2] * w0;
      o1[2] = (f32)c1[4] * w0;
      o1[1] = (f32)c1[5] * w0;
      o1[0] = (f32)c1[6] * w0;
      o2[2] = (f32)c1[8] * w0;
      o2[1] = (f32)c1[9] * w0;
      o2[0] = (f32)c1[10] * w0;
    }
  } else if (*f2) {
    o0[2] = (f32)c2[0] * w1;
    o0[1] = (f32)c2[1] * w1;
    o0[0] = (f32)c2[2] * w1;
    o1[2] = (f32)c2[4] * w1;
    o1[1] = (f32)c2[5] * w1;
    o1[0] = (f32)c2[6] * w1;
    o2[2] = (f32)c2[8] * w1;
    o2[1] = (f32)c2[9] * w1;
    o2[0] = (f32)c2[10] * w1;
  } else if (!a) {
    o0[0] = 0.0f;
    o0[1] = 0.0f;
    o0[2] = 0.0f;
    o1[0] = 0.0f;
    o1[1] = 0.0f;
    o1[2] = 0.0f;
    o2[0] = 0.0f;
    o2[1] = 0.0f;
    o2[2] = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x00702b80
bool FUN_00702b80(Unk702b80View *a, f32 *v) {
  f32 t[3];
  NuVecMtxTransform((nuvec_s *)t, (nuvec_s *)v, (numtx_s *)a->mtx);
  if (t[0] >= 0.0f && t[0] < (f32)(a->f8c + 1) * a->f80 && t[1] >= 0.0f &&
      t[1] < (f32)(a->f90 + 1) * a->f84 && t[2] >= 0.0f &&
      t[2] < (f32)(a->f94 + 1) * a->f88) {
    return true;
  }
  return false;
}

// Grid-space transform of v, then clamp each axis to [0.5, extent - 0.51] and
// shift by -0.5.
// FUNCTION: LEGOBATMAN 0x00702c60
void FUN_00702c60(Unk702b80View *a, f32 *v, f32 *out) {
  const f32 lo = 0.5f;
  const f64 half = 0.5;
  const f64 hi = (f64)0.51f;
  NuVecMtxTransform((nuvec_s *)out, (nuvec_s *)v, (numtx_s *)a->mtx);
  if (out[0] < lo) {
    out[0] = lo;
  } else {
    f64 t = (f32)a->f8c * a->f80;
    if (out[0] >= t - half) {
      out[0] = (f32)(t - hi);
    }
  }
  out[0] = (f32)(out[0] - half);
  if (out[1] < lo) {
    out[1] = lo;
  } else {
    f64 t = (f32)a->f90 * a->f84;
    if (out[1] >= t - half) {
      out[1] = (f32)(t - hi);
    }
  }
  out[1] = (f32)(out[1] - half);
  if (out[2] < lo) {
    out[2] = lo;
  } else {
    f64 t = (f32)a->f94 * a->f88;
    if (out[2] >= t - half) {
      out[2] = (f32)(t - hi);
    }
  }
  out[2] = (f32)(out[2] - half);
}

// FUNCTION: LEGOBATMAN 0x00702d90
i32 FUN_00702d90(f32 *p, u32) {
  f32 h = 0.5f;
  if (p[0] < h) {
    if (p[2] < h) {
      if (p[1] < h) {
        return 0;
      }
      return 4;
    }
    if (p[1] < h) {
      return 2;
    }
    return 6;
  }
  if (p[2] < h) {
    if (p[1] < h) {
      return 1;
    }
    return 5;
  }
  if (p[1] < h) {
    return 3;
  }
  return 7;
}

void FUN_00702c60(Unk702b80View *o, f32 *pos, f32 *out);

static __forceinline void Unk702e00Lerp9(f32 *d, f32 *a, f32 *b, f32 wa,
                                         f32 wb) {
  d[0] = a[0] * wa + b[0] * wb;
  d[1] = a[1] * wa + b[1] * wb;
  d[2] = a[2] * wa + b[2] * wb;
  d[3] = a[3] * wa + b[3] * wb;
  d[4] = a[4] * wa + b[4] * wb;
  d[5] = a[5] * wa + b[5] * wb;
  d[6] = a[6] * wa + b[6] * wb;
  d[7] = a[7] * wa + b[7] * wb;
  d[8] = a[8] * wa + b[8] * wb;
}

// Trilinear sample of a lighting grid: transforms the point into grid space,
// picks the 8 surrounding 16-byte cells (three colour triples + a mask each),
// blends the cell pairs along x, then along z, then along y, into out[9].
// STUB: LEGOBATMAN 0x00702e00
void FUN_00702e00(char *a, f32 *pos, f32 *out) {
  Unk702b80View *o = (Unk702b80View *)a;
  f32 v[3];
  FUN_00702c60(o, pos, v);
  v[0] *= o->f80;
  v[1] *= o->f84;
  v[2] *= o->f88;
  u32 idx = (((u32)v[0] * o->f90 + (u32)v[1]) * o->f94) + (u32)v[2];
  f32 fr[3];
  fr[0] = v[0] - (f32)(i32)v[0];
  fr[1] = v[1] - (f32)(i32)v[1];
  fr[2] = v[2] - (f32)(i32)v[2];
  i32 k = FUN_00702d90(fr, idx);
  u8 *t[8];
  u8 *base = o->f98;
  t[0] = base + idx * 16;
  t[1] = base + (idx + o->f90 * o->f94) * 16;
  t[2] = t[0] + 16;
  t[3] = t[1] + 16;
  t[4] = base + (idx + o->f94) * 16;
  t[5] = base + (idx + (o->f90 + 1) * o->f94) * 16;
  t[6] = t[4] + 16;
  t[7] = t[5] + 16;
  u8 bits = FUN_007023a0(&k, (u32 *)(t[k] + 12));
  u8 f0 = bits & 1, f1 = bits & 2, f2 = bits & 4, f3 = bits & 8;
  u8 f4 = bits & 0x10, f5 = bits & 0x20, f6 = bits & 0x40, f7 = bits & 0x80;
  f32 A[9], B[9], C[9], D[9];
  FUN_00702480(t[0], t[1], &fr[0], &f0, &f1, A, A + 3, A + 6);
  FUN_00702480(t[2], t[3], &fr[0], &f2, &f3, B, B + 3, B + 6);
  f64 w = 1.0f - fr[2];
  f32 E[9];
  Unk702e00Lerp9(E, A, B, (f32)w, fr[2]);
  FUN_00702480(t[4], t[5], &fr[0], &f4, &f5, C, C + 3, C + 6);
  FUN_00702480(t[6], t[7], &fr[0], &f6, &f7, D, D + 3, D + 6);
  Unk702e00Lerp9(C, C, D, (f32)w, fr[2]);
  Unk702e00Lerp9(out, E, C, 1.0f - fr[1], fr[1]);
}

struct nuvec_s;
struct numtx_s;
void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);

struct Unk703350View {
  char pad0[0x34];
  f32 f34;
  char pad38[0x40 - 0x38];
  char mtx[0x40];
  f32 f80;
  f32 f84;
  u32 f88;
  u32 f8c;
};

static f32 Fabs703350(f32 f) {
  u32 bits = *(u32 *)&f & 0x7fffffff;
  return *(f32 *)&bits;
}

// FUNCTION: LEGOBATMAN 0x00703350
bool FUN_00703350(Unk703350View *a, f32 *v, f32 *out) {
  f32 t[3];
  NuVecMtxTransform((nuvec_s *)t, (nuvec_s *)v, (numtx_s *)a->mtx);
  if (t[0] >= 0.0f && t[0] < (f32)(a->f88 + 1) * a->f80 && t[2] >= 0.0f &&
      t[2] < (f32)(a->f8c + 1) * a->f84) {
    f32 d = Fabs703350(v[1] - a->f34);
    if (d > *out)
      return false;
    *out = d;
    return true;
  }
  return false;
}

extern const double g_unk00851018;
extern const double g_unk00897da0;

// FUNCTION: LEGOBATMAN 0x00703430
void FUN_00703430(Unk703350View *a, f32 *v, f32 *out) {
  const f32 lo = 0.5f;
  const f64 half = 0.5;
  const f64 hi = (f64)0.51f;
  NuVecMtxTransform((nuvec_s *)out, (nuvec_s *)v, (numtx_s *)a->mtx);
  if (out[0] < lo) {
    out[0] = lo;
  } else {
    f64 t = (f32)a->f88 * a->f80;
    if (out[0] >= t - half) {
      out[0] = (f32)(t - hi);
    }
  }
  out[0] = (f32)(out[0] - half);
  if (out[2] < lo) {
    out[2] = lo;
  } else {
    f64 t = (f32)a->f8c * a->f84;
    if (out[2] >= t - half) {
      out[2] = (f32)(t - hi);
    }
  }
  out[2] = (f32)(out[2] - half);
}

struct Unk703550View {
  char pad0[0x80];
  f32 f80;
  f32 f84;
  u32 f88;
  u32 f8c;
  char *f90;
};

static __forceinline void Unk703550Frac(f32 *fr, f32 *p) {
  fr[0] = p[0] - (f32)(i32)p[0];
  fr[2] = p[2] - (f32)(i32)p[2];
}

static __forceinline u32 Unk703550Face(f32 *fr) {
  if (fr[0] < 0.5f) {
    if (fr[2] < 0.5f)
      return 0;
    return 2;
  }
  if (fr[2] < 0.5f)
    return 1;
  return 3;
}

// FUNCTION: LEGOBATMAN 0x00703510
i32 FUN_00703510(f32 *v) { return Unk703550Face(v); }

static __forceinline u8 Unk703550Mask(u32 face, u8 **cells) {
  return FUN_007027a0(&face, cells[face] + 0xc);
}

// FUNCTION: LEGOBATMAN 0x00703550
void FUN_00703550(Unk703550View *a, f32 *v, f32 *out) {
  f32 p[3];
  f32 fr[3];
  f32 o1[9];
  f32 o2[9];
  u8 *cells[4];
  u32 face;
  FUN_00703430((Unk703350View *)a, v, p);
  p[0] = a->f80 * p[0];
  p[2] = a->f84 * p[2];
  u32 idx = (u32)p[0] * a->f8c;
  idx += (u32)p[2];
  Unk703550Frac(fr, p);
  face = Unk703550Face(fr);
  cells[0] = (u8 *)a->f90 + idx * 16;
  cells[1] = (u8 *)a->f90 + (idx + a->f8c) * 16;
  cells[2] = (u8 *)a->f90 + (idx + 1) * 16;
  cells[3] = (u8 *)a->f90 + (idx + a->f8c + 1) * 16;
  u8 *c0 = cells[0];
  u8 *c1 = cells[1];
  u8 m = Unk703550Mask(face, cells);
  u8 f1 = m & 2;
  u8 f0 = m & 1;
  FUN_00702860(c0, c1, fr, &f0, &f1, &o1[0], &o1[3], &o1[6]);
  u8 f3 = m & 8;
  u8 f2 = m & 4;
  FUN_00702860(cells[2], cells[3], fr, &f2, &f3, &o2[0], &o2[3], &o2[6]);
  f64 w = 1.0f - fr[2];
  out[0] = o1[0] * w + o2[0] * fr[2];
  out[1] = o1[1] * w + o2[1] * fr[2];
  out[2] = o1[2] * w + o2[2] * fr[2];
  out[3] = o1[3] * w + o2[3] * fr[2];
  out[4] = o1[4] * w + o2[4] * fr[2];
  out[5] = o1[5] * w + o2[5] * fr[2];
  out[6] = o1[6] * w + o2[6] * fr[2];
  out[7] = o1[7] * w + o2[7] * fr[2];
  out[8] = o1[8] * w + o2[8] * fr[2];
}

// FUNCTION: LEGOBATMAN 0x007037d0
bool FUN_007037d0(Unk703350View *a, f32 *v, f32 *out) {
  f32 t[3];
  NuVecMtxTransform((nuvec_s *)t, (nuvec_s *)v, (numtx_s *)a->mtx);
  if (t[0] >= 0.0f && t[0] < (f32)(a->f88 + 1) * a->f80 && t[2] >= 0.0f &&
      t[2] < (f32)(a->f8c + 1) * a->f84) {
    f32 d = Fabs703350(v[1] - a->f34);
    if (d > *out)
      return false;
    *out = d;
    return true;
  }
  return false;
}

struct V3_703f {
  f32 x, y, z;
};
struct Unk703f10Obj {
  char pad[0x20c];
  void *f20c;
};
extern Unk703f10Obj *g_adf710;
extern f32 g_adf700, g_adf704, g_adf708;
extern V3_703f g_29f1b40;
i32 FUN_00703d20(void *obj, V3_703f *v, V3_703f *out, V3_703f *axes);
extern V3_703f g_29f1b4c[6];
void FUN_006eaf90(V3_703f *a0, V3_703f *a1, V3_703f *a2, V3_703f *a3,
                  V3_703f *a4, V3_703f *a5);
// Stand-in for 0x006fd220 (lives in numainfilter_gen_unk.cpp): gives
// FUN_00703f10 its register convention.
static void SetGlobalsAndCall(V3_703f *a0, V3_703f *a3, V3_703f *a1,
                              V3_703f *a4, V3_703f *a2, V3_703f *a5) {
  g_29f1b4c[0] = *a0;
  g_29f1b4c[1] = *a1;
  g_29f1b4c[2] = *a2;
  g_29f1b4c[3] = *a3;
  g_29f1b4c[4] = *a4;
  g_29f1b4c[5] = *a5;
  FUN_006eaf90(a0, a1, a2, a3, a4, a5);
}
void NuRndrSetAmbientLightPS(V3_703f *colour);

struct Unk7038b0View {
  char pad0[0x34];
  f32 f34;
  char pad38[0x40 - 0x38];
  char mtx[0x40];
  f32 f80;
  f32 f84;
  u32 f88;
  u32 f8c;
  u32 f90;
  f32 f94;
  f32 *f98;
};

// FUNCTION: LEGOBATMAN 0x007038b0
void FUN_007038b0(Unk7038b0View *a, f32 *v, f32 *out) {
  const f32 lo = 0.5f;
  const f64 half = 0.5;
  const f64 hi = (f64)0.51f;
  NuVecMtxTransform((nuvec_s *)out, (nuvec_s *)v, (numtx_s *)a->mtx);
  if (out[0] < lo) {
    out[0] = lo;
  } else {
    f64 t = (f32)a->f88 * a->f80;
    if (out[0] >= t - half) {
      out[0] = (f32)(t - hi);
    }
  }
  out[0] = (f32)(out[0] - half);
  if (out[2] < lo) {
    out[2] = lo;
  } else {
    f64 t = (f32)a->f8c * a->f84;
    if (out[2] >= t - half) {
      out[2] = (f32)(t - hi);
    }
  }
  out[2] = (f32)(out[2] - half);
  f32 h = a->f98[(i32)out[0] * a->f8c + (i32)out[2]];
  out[1] = 0.0f;
  for (u32 i = 0; i < a->f90; i++) {
    f32 fi = (f32)i;
    if (v[1] <= a->f94 * fi + h)
      break;
    out[1] = fi;
  }
}

struct Unk703a70View {
  char pad0[0x80];
  f32 f80;
  f32 f84;
  u32 f88;
  u32 f8c;
  char pad90[0x9c - 0x90];
  char *f9c;
};

// FUNCTION: LEGOBATMAN 0x00703a70
void FUN_00703a70(Unk703a70View *a, f32 *v, f32 *out) {
  f32 p[3];
  f32 fr[3];
  f32 o1[9];
  f32 o2[9];
  u8 *cells[4];
  u32 face;
  FUN_007038b0((Unk7038b0View *)a, v, p);
  p[0] = a->f80 * p[0];
  p[2] = a->f84 * p[2];
  u32 idx = ((u32)p[1] * a->f88 + (u32)p[0]) * a->f8c + (u32)p[2];
  Unk703550Frac(fr, p);
  face = Unk703550Face(fr);
  cells[0] = (u8 *)a->f9c + idx * 16;
  cells[1] = (u8 *)a->f9c + (idx + a->f8c) * 16;
  cells[2] = (u8 *)a->f9c + (idx + 1) * 16;
  cells[3] = (u8 *)a->f9c + (idx + a->f8c + 1) * 16;
  u8 *c0 = cells[0];
  u8 *c1 = cells[1];
  u8 m = Unk703550Mask(face, cells);
  u8 f1 = m & 2;
  u8 f0 = m & 1;
  FUN_00702860(c0, c1, fr, &f0, &f1, &o1[0], &o1[3], &o1[6]);
  u8 f3 = m & 8;
  u8 f2 = m & 4;
  FUN_00702860(cells[2], cells[3], fr, &f2, &f3, &o2[0], &o2[3], &o2[6]);
  f64 w = 1.0f - fr[2];
  out[0] = o1[0] * w + o2[0] * fr[2];
  out[1] = o1[1] * w + o2[1] * fr[2];
  out[2] = o1[2] * w + o2[2] * fr[2];
  out[3] = o1[3] * w + o2[3] * fr[2];
  out[4] = o1[4] * w + o2[4] * fr[2];
  out[5] = o1[5] * w + o2[5] * fr[2];
  out[6] = o1[6] * w + o2[6] * fr[2];
  out[7] = o1[7] * w + o2[7] * fr[2];
  out[8] = o1[8] * w + o2[8] * fr[2];
}

struct Unk703d20Set {
  u32 n0, n1, n2;
  char *a0;
  char *a1;
  char *a2;
};

extern const f32 g_unk0085ca5c;
extern const f32 g_unk00897da8, g_unk00897dac, g_unk00897db0, g_unk00897db4;
extern const f32 g_unk00867c98, g_unk00adf70c;
void FUN_00702e00(char *a, f32 *v, f32 *out);

// FUNCTION: LEGOBATMAN 0x00703d20
i32 FUN_00703d20(void *obj, V3_703f *pv, V3_703f *pout, V3_703f *paxes) {
  f32 *v = (f32 *)pv;
  u32 i;
  Unk703d20Set *s = (Unk703d20Set *)obj;
  f32 best = 1000.0f;
  i32 count = 0;
  f32 *out = (f32 *)pout;
  V3_703f *a0 = &paxes[0];
  V3_703f *a1 = &paxes[1];
  V3_703f *a2 = &paxes[2];
  out[0] = 0.0f;
  out[1] = 0.0f;
  out[2] = 0.0f;
  out[3] = 0.0f;
  out[4] = 0.0f;
  out[5] = 0.0f;
  pout[2].x = 0.0f;
  pout[2].y = 0.0f;
  pout[2].z = 0.0f;
  a0->x = 0.8164966f;
  a0->y = 0.57735026f;
  a0->z = 0.0f;
  a1->x = -0.40824828f;
  a1->y = 0.57735026f;
  a1->z = -0.70710677f;
  a2->x = -0.40824828f;
  a2->y = 0.57735026f;
  a2->z = 0.70710677f;
  if (s->a0) {
    for (i = 0; i < s->n0; i++) {
      if (FUN_00702b80((Unk702b80View *)(s->a0 + i * 0x9c), v)) {
        FUN_00702e00(s->a0 + i * 0x9c, v, out);
        count++;
      }
    }
  }
  if (s->a1) {
    for (i = 0; i < s->n1; i++) {
      if (FUN_00703350((Unk703350View *)(s->a1 + i * 0x94), v, &best)) {
        FUN_00703550((Unk703550View *)(s->a1 + i * 0x94), v, out);
        count++;
      }
    }
  }
  if (s->a2) {
    for (i = 0; i < s->n2; i++) {
      if (FUN_007037d0((Unk703350View *)(s->a2 + i * 0xa0), v, &best)) {
        FUN_00703a70((Unk703a70View *)(s->a2 + i * 0xa0), v, out);
        count++;
      }
    }
  }
  if (count != 0) {
    f32 k = g_unk00adf70c + g_unk00adf70c;
    out[0] = k * out[0];
    out[1] = k * out[1];
    out[2] = k * out[2];
    out[3] = k * out[3];
    out[4] = k * out[4];
    out[5] = k * out[5];
    f32 *o3 = out + 6;
    o3[0] *= k;
    o3[1] *= k;
    o3[2] *= k;
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00703f10
void FUN_00703f10(char *a) {
  if (g_adf710 != 0 && g_adf710->f20c != 0) {
    V3_703f v[7];
    FUN_00703d20(g_adf710->f20c, (V3_703f *)(a + 0x30), &v[4], &v[1]);
    v[0].x = g_adf700;
    v[0].y = g_adf704;
    v[0].z = g_adf708;
    SetGlobalsAndCall(&v[1], &v[4], &v[2], &v[5], &v[3], &v[6]);
    g_29f1b40 = v[0];
    NuRndrSetAmbientLightPS(&v[0]);
  }
}

// FUNCTION: LEGOBATMAN 0x00703fc0
void FUN_00703fc0(char *a, V3_703f *out) {
  out->x = 0.0f;
  out->y = 0.0f;
  out->z = 0.0f;
  void *obj;
  if (g_adf710 != 0 && (obj = g_adf710->f20c) != 0) {
    V3_703f p[3];
    V3_703f axes[3];
    if (FUN_00703d20(obj, (V3_703f *)(a + 0x30), p, axes)) {
      f32 x = out->x + p[0].x;
      x += p[1].x;
      x += p[2].x;
      out->x = x * (f64)0.33333f;
      f32 y = out->y + p[0].y;
      y += p[1].y;
      y += p[2].y;
      out->y = y * (f64)0.33333f;
      f32 z = out->z + p[0].z;
      z += p[1].z;
      z += p[2].z;
      out->z = z * (f64)0.33333f;
    }
    out->x += g_adf700;
    out->y += g_adf704;
    out->z += g_adf708;
  }
}
