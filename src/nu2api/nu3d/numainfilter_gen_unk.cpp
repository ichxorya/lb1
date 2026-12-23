// nu2api/nu3d: NuMainFilterGen (RTTI vtable 0x8982bc; saga
// nupostfilter_generic.cpp). File name by analogy with the
// nuprocesscolourfilter_gen.cpp anchor at 0x701e80; unproven.

#include "../nucore/common.h"
#include "../numath/nuinline_unk.h"
#include "../numath/numtx.h"
#include "../numath/numtx_inline_unk.h"
#include "../numath/nutrig_unk.h"

#include <math.h>
#include <string.h>

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
extern "C" void PCDeviceCreateVertexDeclaration(const void *elements,
                                                void **out);
struct NUNATIVETEX;
i32 NuTexCreateNative(NUNATIVETEX *tex);
i32 Unk006fc310(i32 count, ...);

struct Nu360DistortTex {
  char pad0[0x74];
  const void *image;
  i32 size;
  char pad1[0x80 - 0x7c];
};

extern i32 g_unk009d10c4;
extern u8 g_unk00895b70[], g_unk00895ca0[], g_unk00895d50[], g_unk00895eb8[];
extern u8 g_unk008960a8[], g_unk00896208[], g_unk008962e0[], g_unk00896708[];
extern u8 g_unk00896838[], g_unk008969a8[], g_unk00896a58[], g_unk00896b08[];
extern u8 g_unk00896b98[], g_unk00896c48[], g_unk00896db8[], g_unk00896fd8[];
extern u8 g_unk00897090[], g_unk008971b8[], g_unk008972b0[], g_unk008974f0[];
extern u8 g_unk00897590[], g_unk008731b8[], g_unk008733b0[], g_unk00873458[];
extern u8 g_unk009a1df8[], g_unk009a1dd8[], g_unk009a1db8[], g_unk009a1a80[];
extern i32 g_unk029dcd58, g_unk029dcd5c, g_unk029dcd60, g_unk029dcd64;
extern i32 g_unk029dcd68, g_unk029dcd6c, g_unk029dcd70, g_unk029dcd74;
extern i32 g_unk029dcd78, g_unk029dcd7c, g_unk029dcd80, g_unk029dcd84;
extern void *g_unk029dcd88, *g_unk029dcd8c, *g_unk029dcd90;
extern i32 g_unk029dcd94;

// FUNCTION: LEGOBATMAN 0x006fcc80
extern "C" void Nu360MtlInit(void) {
  g_unk029dcd58 = Unk006fc310(2, g_unk00895b70, g_unk00895ca0);
  if (g_unk009d10c4 > 1) {
    g_unk029dcd5c = Unk006fc310(2, g_unk00895d50, g_unk00895eb8);
  } else {
    g_unk029dcd5c = Unk006fc310(2, g_unk008960a8, g_unk00896208);
  }
  if (g_unk009d10c4 > 1) {
    g_unk029dcd60 = Unk006fc310(2, g_unk008962e0, g_unk00896838);
  }
  g_unk029dcd64 = Unk006fc310(2, g_unk008962e0, g_unk00896708);
  if (g_unk009d10c4 >= 4) {
    g_unk029dcd6c = Unk006fc310(2, g_unk00896b98, g_unk00896db8);
    g_unk029dcd68 = Unk006fc310(2, g_unk00896c48, g_unk00896db8);
  } else {
    g_unk029dcd6c = Unk006fc310(2, g_unk00896b98, g_unk00896fd8);
    g_unk029dcd68 = Unk006fc310(2, g_unk00896c48, g_unk00896fd8);
  }
  g_unk029dcd70 = Unk006fc310(2, g_unk008969a8, g_unk00896a58);
  g_unk029dcd74 = Unk006fc310(2, g_unk00873458, g_unk00896b08);
  g_unk029dcd78 = Unk006fc310(2, g_unk00897090, g_unk008971b8);
  if (g_unk009d10c4 >= 4) {
    g_unk029dcd7c = Unk006fc310(2, g_unk008731b8, g_unk008972b0);
    g_unk029dcd80 = Unk006fc310(2, g_unk008731b8, g_unk008733b0);
  }
  g_unk029dcd84 = Unk006fc310(2, g_unk008974f0, g_unk00897590);
  PCDeviceCreateVertexDeclaration(g_unk009a1df8, &g_unk029dcd8c);
  PCDeviceCreateVertexDeclaration(g_unk009a1dd8, &g_unk029dcd88);
  PCDeviceCreateVertexDeclaration(g_unk009a1db8, &g_unk029dcd90);
  Nu360DistortTex *tex = (Nu360DistortTex *)NuMemAllocFn(
      0x80,
      "c:\\tt\\legobatman1_clean\\batman_resub2\\nu2api\\nu3d\\pc\\numtl_dlist."
      "cpp",
      0x14d);
  memset(tex, 0, 0x80);
  tex->image = g_unk009a1a80;
  tex->size = 0x338;
  g_unk029dcd94 = NuTexCreateNative((NUNATIVETEX *)tex);
}

// FUNCTION: LEGOBATMAN 0x006fcea0
void Unk_006fcea0(void) {}

// FUNCTION: LEGOBATMAN 0x006fceb0
void Unk_006fceb0(void) {}

// FUNCTION: LEGOBATMAN 0x006fcec0
void Unk_006fcec0(void) {}

// FUNCTION: LEGOBATMAN 0x006fced0
void Unk_006fced0(void) {}

// GLOBAL: LEGOBATMAN 0x029f3f9c
extern i32 g_unk029f3f9c;

// FUNCTION: LEGOBATMAN 0x006fcf20
i32 Unk_006fcf20(void) { return g_unk029f3f9c; }

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006fd1d0
static void NuVecZeroInline(f32 *v);
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x006fd1e0
static void Nu3dIncludesMtxFlipZ(NUMTX *matrix) {
  matrix->m02 = -matrix->m02;
  matrix->m12 = -matrix->m12;
  matrix->m20 = -matrix->m20;
  matrix->m21 = -matrix->m21;
  matrix->m23 = -matrix->m23;
  matrix->m32 = -matrix->m32;
}

// Keeps Nu3dIncludesMtxFlipZ alive until its real caller is matched.
void Unk_InlineUser_006fd1e0(NUMTX *matrix) { Nu3dIncludesMtxFlipZ(matrix); }

struct V3_6d {
  f32 x, y, z;
};
void FUN_006eaf90(V3_6d *a0, V3_6d *a1, V3_6d *a2, V3_6d *a3, V3_6d *a4,
                  V3_6d *a5);
extern V3_6d g_29f1b4c[6];

// FUNCTION: LEGOBATMAN 0x006fd220
static void SetGlobalsAndCall(V3_6d *a0, V3_6d *a1, V3_6d *a2, V3_6d *a3,
                              V3_6d *a4, V3_6d *a5) {
  g_29f1b4c[0] = *a0;
  g_29f1b4c[1] = *a2;
  g_29f1b4c[2] = *a4;
  g_29f1b4c[3] = *a1;
  g_29f1b4c[4] = *a3;
  g_29f1b4c[5] = *a5;
  FUN_006eaf90(a0, a1, a2, a3, a4, a5);
}

#include "../numath/nuvec.h"
#include "../numath/nuvec4.h"

// GLOBAL: LEGOBATMAN 0x029f1bdc
extern NUVEC g_unk029f1bdc;
// GLOBAL: LEGOBATMAN 0x029f1be8
extern i32 g_unk029f1be8;
// GLOBAL: LEGOBATMAN 0x029f1bec
extern NUVEC4 g_unk029f1bec;
// GLOBAL: LEGOBATMAN 0x029f1bfc
extern i32 g_unk029f1bfc;
i32 NuRndrSetSpecularLightPS(const NUVEC *direction, const NUVEC4 *intensity);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x006fd310
static void Unk_006fd310(NUVEC *direction, NUVEC4 *intensity) {
  if (direction != 0) {
    g_unk029f1bdc = *direction;
    g_unk029f1be8 = 0;
  } else {
    g_unk029f1be8 = 1;
  }
  if (intensity != 0) {
    g_unk029f1bec = *intensity;
    g_unk029f1bfc = 1;
  } else {
    g_unk029f1bfc = 0;
  }
  NuRndrSetSpecularLightPS(direction, intensity);
}

// Keeps Unk_006fd310 alive until its real caller is matched.
void Unk_InlineUser_006fd310(NUVEC *direction, NUVEC4 *intensity) {
  Unk_006fd310(direction, intensity);
}

// Keeps SetGlobalsAndCall alive and static until its caller (0x00703f10) is in
// this file.
void Unk_InlineUser_006fd220(V3_6d *a, V3_6d *b, V3_6d *c, V3_6d *d, V3_6d *e,
                             V3_6d *f) {
  SetGlobalsAndCall(a, b, c, d, e, f);
}

// FUNCTION: LEGOBATMAN 0x006fd500
static void AnimQuatNegate(f32 *q) {
  _mm_store_ps(q, _mm_sub_ps(_mm_setzero_ps(), _mm_load_ps(q)));
}

// FUNCTION: LEGOBATMAN 0x006fd520
static f32 Vec4Dot(const f32 *a, const f32 *o) {
  __m128 b = _mm_mul_ps(_mm_load_ps(o), _mm_load_ps(a));
  __m128 t = _mm_add_ps(_mm_shuffle_ps(b, b, 0x4e), b);
  t = _mm_add_ss(_mm_shuffle_ps(t, t, 0xb1), t);
  return t.m128_f32[0];
}

// FUNCTION: LEGOBATMAN 0x006fd560
// from saga-pc nu2api/nu3d_includes.cpp
static void AnimQuatAlign(f32 *quat, const f32 *reference) {
  if (Vec4Dot(reference, quat) < 0.0f) {
    AnimQuatNegate(quat);
  }
}

// Keeps AnimQuatAlign (and Vec4Dot) alive, emitted out-of-line with the
// original's convention, until its real caller is matched.
void Unk_InlineUser_006fd560(f32 *quat, const f32 *reference) {
  AnimQuatAlign(quat, reference);
}

// FUNCTION: LEGOBATMAN 0x006fd5b0
// from saga-pc nu2api/nu3d_includes.cpp (AnimQuatLerp)
static void AnimQuatLerp(f32 *out, const f32 *a, const f32 *b, f32 fraction) {
  _mm_store_ps(out,
               _mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_load_ps(b), _mm_load_ps(a)),
                                     _mm_set1_ps(fraction)),
                          _mm_load_ps(a)));
}

// Keeps AnimQuatLerp alive, emitted out-of-line with the original's
// convention, until its real caller is matched.
void Unk_InlineUser_006fd5b0(f32 *out, const f32 *a, const f32 *b,
                             f32 fraction) {
  AnimQuatLerp(out, a, b, fraction);
}

// FUNCTION: LEGOBATMAN 0x006fd5e0
static void VuVecNormaliseSse(f32 *out, f32 *src_) {
  __m128 v = _mm_load_ps(src_);
  __m128 sq = _mm_mul_ps(v, v);
  __m128 t = _mm_add_ps(_mm_shuffle_ps(sq, sq, 0x4e), sq);
  t = _mm_add_ps(_mm_shuffle_ps(t, t, 0xb1), t);
  __m128 inv = _mm_div_ss(_mm_load_ps((f32 *)&vumtx_identity), _mm_sqrt_ss(t));
  _mm_store_ps(out, _mm_mul_ps(_mm_shuffle_ps(inv, inv, 0), v));
}

// Keeps VuVecNormaliseSse alive, emitted out-of-line with the original's
// convention, until its real caller is matched.
void Unk_InlineUser_006fd5e0(f32 *out, f32 *src_) {
  VuVecNormaliseSse(out, src_);
}

// STUB: LEGOBATMAN 0x006fd630
// from saga-pc nu2api/nu3d_includes.cpp (NuQuatMulAligned)
static void NuQuatMulAligned(f32 *out, const f32 *parent, const f32 *rotation) {
  __m128 q = _mm_load_ps(rotation);
  __m128 p = _mm_load_ps(parent);
  __m128 a = q;
  __m128 b;
  __m128 c;
  __m128 d;
  __m128 lo0;
  __m128 lo1;
  __m128 hi1;
  __m128 sum;
  q = _mm_shuffle_ps(q, q, 0x1b);
  b = q;
  q = _mm_shuffle_ps(q, q, 0xb1);
  c = q;
  a = _mm_sub_ps(_mm_setzero_ps(), _mm_mul_ps(a, p));
  b = _mm_mul_ps(b, p);
  c = _mm_mul_ps(c, p);
  q = _mm_shuffle_ps(q, q, 0x1b);
  d = _mm_mul_ps(q, p);
  c = _mm_shuffle_ps(c, c, 0x36);
  d = _mm_shuffle_ps(d, d, 0x6c);
  b = _mm_shuffle_ps(b, b, 0xb4);
  lo0 = _mm_unpacklo_ps(d, a);
  d = _mm_unpackhi_ps(d, a);
  lo1 = _mm_unpacklo_ps(b, c);
  hi1 = _mm_unpackhi_ps(b, c);
  sum = _mm_add_ps(_mm_add_ps(_mm_movelh_ps(lo1, lo0), _mm_movehl_ps(lo0, lo1)),
                   _mm_movelh_ps(hi1, d));
  _mm_store_ps(out, _mm_sub_ps(sum, _mm_movehl_ps(d, hi1)));
}

// Keeps NuQuatMulAligned alive, emitted out-of-line with the original's
// convention, until its caller (0x0072c870) is matched.
void Unk_InlineUser_006fd630(f32 *out, const f32 *parent, const f32 *rotation) {
  NuQuatMulAligned(out, parent, rotation);
}

static __forceinline void NuVec4FabsStore(f32 &destination, f32 source) {
  union {
    f32 value;
    u32 bits;
  } storage;
  u32 bits;
  storage.value = source;
  bits = storage.bits;
  bits &= 0x7fffffff;
  storage.bits = bits;
  destination = storage.value;
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006fd700
static f32 NuVecMagInline(f32 *v);

// FUNCTION: LEGOBATMAN 0x006fd730
static void NuVec4AbsPrivate(f32 *out, const f32 *in) {
  NuVec4FabsStore(out[0], in[0]);
  NuVec4FabsStore(out[1], in[1]);
  NuVec4FabsStore(out[2], in[2]);
  NuVec4FabsStore(out[3], in[3]);
}

// Keeps NuVec4AbsPrivate alive, emitted out-of-line with the original's
// convention, until its caller (0x00720f40) can call it across files.
void Unk_InlineUser_006fd730(f32 *out, const f32 *in) {
  NuVec4AbsPrivate(out, in);
}

// FUNCTION: LEGOBATMAN 0x006fd790
static void NuVecMinInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006fd7a0
static void NuVecMaxInline(f32 *out, f32 *a, f32 *b);

// FUNCTION: LEGOBATMAN 0x006fd7b0
static void NuMtxCopyRaw(f32 *dst, f32 *src) {
  dst[0] = src[0];
  dst[1] = src[1];
  dst[2] = src[2];
  dst[3] = src[3];
  dst[4] = src[4];
  dst[5] = src[5];
  dst[6] = src[6];
  dst[7] = src[7];
  dst[8] = src[8];
  dst[9] = src[9];
  dst[10] = src[10];
  dst[11] = src[11];
  dst[12] = src[12];
  dst[13] = src[13];
  dst[14] = src[14];
  dst[15] = src[15];
}

// Keeps NuMtxCopyRaw alive, emitted out-of-line with the original's convention,
// until its real caller is matched.
void Unk_InlineUser_006fd7b0(f32 *dst, f32 *src) { NuMtxCopyRaw(dst, src); }

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006fd810
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x006fd870
static void NuVecMtxTransformInline(f32 *out, f32 *v, f32 *m);

#include "../numath/nuvec4.h"

#include "../numath/nuvec.h"

#include "../numath/numtx.h"

struct VuVec { // size 0x10

  union { // size 0xc

    struct { // size 0xc
      f32 x; // 0x0
      f32 y; // 0x4
      f32 z; // 0x8
    };

    NUVEC xyz;
  }; // 0x0

  f32 w; // 0xc
#ifdef __cplusplus
  f32 Length();
  void SetOrigin();
  void SetUnitX();
  void SetUnitY();
  void SetUnitZ();
  f32 &Component(i32 index);
  VuVec DividedBy(f32 value) const;
  f32 Dot(const VuVec &other) const;
#endif
};

/* Unit-length copy of a direction, as a point (w = 1). */
static inline void VuVecNormalise(VuVec &destination, VuVec &source);

struct __declspec(align(16)) ScaleVec {
  f32 x, y, z, w;
  __forceinline ScaleVec(f32 s) : w(s) {}
};

struct Vec3Scale {
  f32 x, y, z;
  void scale(f32 *out, int n);
};

// FUNCTION: LEGOBATMAN 0x006fda00
void Vec3Scale::scale(f32 *out, int n) {
  ScaleVec s((f32)n);
  out[0] = x * s.w;
  out[1] = y * s.w;
  out[2] = z * s.w;
}

struct Vec4Copy {
  f32 v[4];
  Vec4Copy *assign(const Vec4Copy *o);
};

// FUNCTION: LEGOBATMAN 0x006fd970
Vec4Copy *Vec4Copy::assign(const Vec4Copy *o) {
  f32 y = o->v[1];
  f32 z = o->v[2];
  f32 w = o->v[3];
  v[0] = o->v[0];
  v[1] = y;
  v[2] = z;
  v[3] = w;
  return this;
}

struct __declspec(align(16)) Unk006fd9d0Vec4 {
  f32 x, y, z, w;
  Unk006fd9d0Vec4 operator-() const;
};

// FUNCTION: LEGOBATMAN 0x006fd9d0
Unk006fd9d0Vec4 Unk006fd9d0Vec4::operator-() const {
  Unk006fd9d0Vec4 result;
  result.x = -x;
  result.y = -y;
  result.z = -z;
  result.w = 1.0f;
  return result;
}

struct Unk006fda40Mtx {
  f32 m[16];
  Unk006fda40Mtx *Unk_006fda40(f32 *src);
};

// FUNCTION: LEGOBATMAN 0x006fda40
Unk006fda40Mtx *Unk006fda40Mtx::Unk_006fda40(f32 *src) {
  NuMtxCopyRaw(m, src);
  return this;
}

// FUNCTION: LEGOBATMAN 0x006fda80
void Unk_006fda80(void) {}

// FUNCTION: LEGOBATMAN 0x006fda90
static void NuPrim2DAddCLR(u32 c);
// FUNCTION: LEGOBATMAN 0x006fdb00
static void NuPrim2DAddUVInline(f32 u, f32 v);
// FUNCTION: LEGOBATMAN 0x006fdb20
static void NuPrim2DAddXYZInline(f32 x, f32 y, f32 z);
// FUNCTION: LEGOBATMAN 0x006fdb60
static void NuPrimPushCoordSystemInline(i32 cs);
// FUNCTION: LEGOBATMAN 0x006fdb70
static void NuPrimPopCoordSystemInline(void);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006fcf30
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x006fcf50
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x006fcf90
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x006fcfc0
static i32 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x006fd120
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006fd1c0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006fd400
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x006fd420
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x006fd440
static void NuVec4ZeroW1Inline(f32 *v);
// FUNCTION: LEGOBATMAN 0x006fd450
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006fd470
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006fd490
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x006fd4d0
static void NuVec4NormInline(f32 *out, f32 *v);
// FUNCTION: LEGOBATMAN 0x006fd4f0
static void NuVecCrossInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006fd6b0
static f32 NuVecDotInline(f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006fd6d0
static f32 NuVecMagSqrInline(f32 *v);

struct nueffecttex_s;

extern "C" nueffecttex_s *NuEffectTexCreate2D(i32 width, i32 height, i32 levels,
                                              i32 format, i32 usage);
u32 NuEffectTexGetLevels(nueffecttex_s *tex); // NuEffectTexGetLevels
void NuEffectTexDestroy(nueffecttex_s *tex);  // releases the effect texture

struct NuPostFilterGen {
  NuPostFilterGen();
  virtual ~NuPostFilterGen() {}
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  virtual void reset();
  virtual void resetAll();
  virtual bool isEnabled();
  void releaseAllResources();

  bool enabled; // 0x04
  i32 program;  // 0x08
};

struct nushaderprogram_s;
struct UnkRenderTexFilter;
struct UnkRenderTexWrap;
struct UnkGraphicsRenderTexture;
struct Unk006fe540Shaders;
struct Unk006fe5bloom { // bloom parameters, only the fields used here
  u32 pad0[7];
  f32 iterations; // 0x1c
  u32 pad20;
  f32 threshold; // 0x24
};

struct NU_POST_DOF_PARAMETERS {
  u32 unk0;
  f32 strength;      // 0x04
  f32 near_distance; // 0x08
  f32 far_distance;  // 0x0c
  i32 mode;          // 0x10
  i32 bias;          // 0x14
};

struct NuMainFilterGen : NuPostFilterGen {
  void SetFilterEnabled(i32 filter, bool enable);
  void SetDofParameters(const NU_POST_DOF_PARAMETERS *parameters);
  void SetMotion(const NUMTX *previous, const NUMTX *current, f32 scale,
                 f32 maximum, f32 falloff);
  void Unk_006fdda0(i32 a, f32 b, f32 c, i32 d);
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void reset();
  void preprocessBlurTextures(nueffecttex_s *color, UnkRenderTexFilter *normal);
  void preprocessDofMotionBlur(UnkGraphicsRenderTexture *depth);

  // +8 (program) .. +0x18: the dof / motion blur shader variants
  Unk006fe540Shaders *program0c;
  Unk006fe540Shaders *program10;
  Unk006fe540Shaders *program14;
  Unk006fe540Shaders *program18;
  u8 pad1c[0x44 - 0x1c];
  nushaderprogram_s *program44; // 0x44
  nushaderprogram_s *program48; // 0x48
  u8 pad4c[4];
  Unk006fe540Shaders *program50; // 0x50
  u16 u54; // 0x54, saga's dof_enabled/bloom_enabled (one word store here)
  bool motion_blur_enabled;          // 0x56
  u8 u57;                            // 0x57
  i32 active_filter_count;           // 0x58
  nueffecttex_s *blur_texture;       // 0x5c
  nueffecttex_s *downsample_texture; // 0x60
  nueffecttex_s *texture64;          // 0x64
  i32 texture64_size;                // 0x68
  u32 texture64_levels;              // 0x6c
  f32 blur_gain;                     // 0x70
  u32 downsample_lod;                // 0x74
  f32 blur_radius;                   // 0x78
  Unk006fe5bloom *bloom;             // 0x7c
  f32 dof_strength;                  // 0x80
  f32 dof_near;                      // 0x84
  f32 dof_far;                       // 0x88
  f32 dof_blur;                      // 0x8c
  i32 dof_mode;                      // 0x90
  i32 dof_bias;                      // 0x94
  NUMTX motion_previous;             // 0x98
  NUMTX motion_current;              // 0xd8
  f32 motion_scale;                  // 0x118
  f32 motion_maximum;                // 0x11c
  f32 motion_falloff;                // 0x120
  i32 unk124;                        // 0x124
  f32 unk128;                        // 0x128
  f32 unk12c;                        // 0x12c
  i32 unk130;                        // 0x130
};

struct NuPostFilter : NuPostFilterGen {
  NuPostFilter();
  static void copy(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst,
                   i32 dst_level, nushaderprogram_s *program,
                   nueffecttex_s *extra);
  static void blur7x7(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst,
                      i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                      nushaderprogram_s *program);
};

struct Unk006fdb90Obj {
  int pad0[2];
  int field8;
  Unk006fdb90Obj *Clear();
};
// FUNCTION: LEGOBATMAN 0x006fdb90
Unk006fdb90Obj *Unk006fdb90Obj::Clear() {
  field8 = 0;
  return this;
}

// FUNCTION: LEGOBATMAN 0x006fdba0
void Unk_006fdba0(void) {}

struct Unk_006fdbe0_s {
  u8 unk_00[0x8];
  i32 value; // 0x8
  void Dec();
};

// FUNCTION: LEGOBATMAN 0x006fdbe0
void Unk_006fdbe0_s::Dec() { --value; }

struct Unk_006fdbf0_s {
  u8 unk_00[0x8];
  i32 value; // 0x8
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fdbf0
i32 Unk_006fdbf0_s::Get() { return value; }

struct Unk_006fdc00_s {
  i32 value; // 0x0
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x006fdc00
void Unk_006fdc00_s::Set(i32 v) { value = v; }

struct Unk_006fdc10_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fdc10
i32 Unk_006fdc10_s::Get() { return value; }

struct Unk_006fdc60_s {
  struct Entry {
    i32 value;
    i32 unk_04[2];
  };
  i32 Unk_006fdc60(i32 i);
};

// FUNCTION: LEGOBATMAN 0x006fdc60
i32 Unk_006fdc60_s::Unk_006fdc60(i32 i) { return ((Entry *)this)[i].value; }

// FUNCTION: LEGOBATMAN 0x006fdc70
u8 Unk_006fdc70(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006fdc80
NuPostFilterGen::NuPostFilterGen() : enabled(false) {}

// FUNCTION: LEGOBATMAN 0x006fdc90
void NuPostFilterGen::releaseAllResources() {
  destroyTextureResources();
  destroyResources();
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x006fdcb0
void NuMainFilterGen::SetFilterEnabled(i32 filter, bool enable) {
  bool &flag = ((bool *)&u54)[filter];
  if (enable) {
    if (!flag) {
      ++active_filter_count;
      flag = true;
    }
  } else if (flag) {
    --active_filter_count;
    flag = false;
  }
}

// FUNCTION: LEGOBATMAN 0x006fdcf0
void NuMainFilterGen::SetDofParameters(
    const NU_POST_DOF_PARAMETERS *parameters) {
  dof_strength = parameters->strength;
  dof_near = parameters->near_distance;
  dof_far = parameters->far_distance;
  dof_bias = parameters->bias;
  dof_mode = parameters->mode;
}

// FUNCTION: LEGOBATMAN 0x006fdd50
void NuMainFilterGen::SetMotion(const NUMTX *previous, const NUMTX *current,
                                f32 scale, f32 maximum, f32 falloff) {
  motion_previous = *previous;
  motion_current = *current;
  motion_scale = scale;
  motion_maximum = maximum;
  motion_falloff = falloff;
}

// FUNCTION: LEGOBATMAN 0x006fdda0
void NuMainFilterGen::Unk_006fdda0(i32 a, f32 b, f32 c, i32 d) {
  unk124 = a;
  unk128 = b;
  unk12c = c;
  unk130 = d;
}

// FUNCTION: LEGOBATMAN 0x006fddf0
void __fastcall Unk_006fddf0(nueffecttex_s *tex) { NuEffectTexDestroy(tex); }

// FUNCTION: LEGOBATMAN 0x006fde00
u32 __fastcall Unk_006fde00(nueffecttex_s *tex) {
  return NuEffectTexGetLevels(tex);
}

// FUNCTION: LEGOBATMAN 0x006fde50
i32 Unk_006fde50(void) { return g_unk009d10c4; }

struct UnkGraphicsRenderTexture;
u32 *PCGraphicsEffectTextureSampler(UnkGraphicsRenderTexture *texture);
void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple);
void PCGraphicsBindEffectTexture(UnkGraphicsRenderTexture *texture, u32 stage);
extern u32 PCDeviceSamplerInvalidation[][2];
// FUNCTION: LEGOBATMAN 0x006fde60
// from saga-pc nu2api/nu3d_includes.cpp
static void Nu3dIncludesBindEffectTexture(UnkGraphicsRenderTexture *texture,
                                          u32 stage) {
  if (texture != 0) {
    u32 *sampler_tuple = PCGraphicsEffectTextureSampler(texture);
    if ((u32)PCDeviceSamplerInvalidation[stage][0] != sampler_tuple[0] ||
        (u32)PCDeviceSamplerInvalidation[stage][1] != sampler_tuple[1]) {
      PCGraphicsSetSamplerTuple(stage, PCGraphicsEffectTextureSampler(texture));
    }
  }
  PCGraphicsBindEffectTexture(texture, stage);
}

// Keeps Nu3dIncludesBindEffectTexture alive (emitted out-of-line with its
// custom convention) until its real caller is matched.
void Unk_InlineUser_006fde60(UnkGraphicsRenderTexture *texture, u32 stage) {
  Nu3dIncludesBindEffectTexture(texture, stage);
}

struct Unk006fe540Shaders {
  void *vertex;
  void *pixel;
};
extern "C" void PCDeviceSetPixelShader(void *shader);
extern "C" void PCDeviceSetVertexShader(void *shader);
extern void *g_nutex_029dcbec;
extern void *g_nutex_029dcbf0;

// GLOBAL: LEGOBATMAN 0x00b109d0
extern u8 g_unk00b109d0[];

// FUNCTION: LEGOBATMAN 0x006fded0
u8 *Unk_006fded0(void) { return g_unk00b109d0; }

// GLOBAL: LEGOBATMAN 0x029965b0
extern NUMTX g_unk029965b0;

// FUNCTION: LEGOBATMAN 0x006fdee0
NUMTX *Unk_006fdee0(void) { return &g_unk029965b0; }

// GLOBAL: LEGOBATMAN 0x00b08080
extern char g_unkb08080[];

// FUNCTION: LEGOBATMAN 0x006fdef0
char *Unk_006fdef0(void) { return g_unkb08080; }

// GLOBAL: LEGOBATMAN 0x00b109c0
extern NUVEC4 g_unk00b109c0;
void FUN_00692d10(i32 a, i32 b);

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006fdf00
static void Unk_006fdf00(const NUVEC4 *tint) {
  g_unk00b109c0 = *tint;
  FUN_00692d10(0x37, (i32)&tint->x);
}

// Keeps Unk_006fdf00 alive until its real caller is matched.
void Unk_InlineUser_006fdf00(const NUVEC4 *tint) { Unk_006fdf00(tint); }

// GLOBAL: LEGOBATMAN 0x009a1a7c
extern i32 g_unk009a1a7c;
extern "C" void PCDeviceSetRenderState(i32 state, u32 value);

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006fdf30
static void Unk_006fdf30(i32 mode) {
  switch (mode) {
  case 0:
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x34, 0);
    break;
  case 2:
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 0);
    PCDeviceSetRenderState(0x17, 4);
    break;
  case 1:
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 1);
    PCDeviceSetRenderState(0x17, 8);
    break;
  case 4:
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 1);
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0x17, 4);
    break;
  }
}

// Keeps Unk_006fdf30 alive and static until its real caller is matched.
void Unk_InlineUser_006fdf30(i32 mode) { Unk_006fdf30(mode); }

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006fe2d0
static void Unk_006fe2d0(i32 mode) {
  g_unk009a1a7c = mode;
  switch (mode) {
  case 0:
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 1);
    PCDeviceSetRenderState(0x17, 4);
    break;
  case 1:
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 0);
    PCDeviceSetRenderState(0x17, 4);
    break;
  case 2:
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 1);
    PCDeviceSetRenderState(0x17, 8);
    break;
  case 3:
    PCDeviceSetRenderState(7, 0);
    break;
  }
}

// Keeps Unk_006fe2d0 alive until its real caller is matched.
void Unk_InlineUser_006fe2d0(i32 mode) { Unk_006fe2d0(mode); }

// FUNCTION: LEGOBATMAN 0x006fe480
void Unk_006fe480(void) {}

// FUNCTION: LEGOBATMAN 0x006fe490
void Unk_006fe490(void) {}

// FUNCTION: LEGOBATMAN 0x006fe540
static void Nu3dSetShaders(Unk006fe540Shaders *shaders) {
  if (shaders != 0) {
    if (g_nutex_029dcbec != shaders->vertex) {
      PCDeviceSetVertexShader(shaders->vertex);
      g_nutex_029dcbec = shaders->vertex;
    }
    if (g_nutex_029dcbf0 != shaders->pixel) {
      PCDeviceSetPixelShader(shaders->pixel);
      g_nutex_029dcbf0 = shaders->pixel;
    }
  } else {
    PCDeviceSetVertexShader(0);
    PCDeviceSetPixelShader(0);
    g_nutex_029dcbec = 0;
    g_nutex_029dcbf0 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006fe5b0
void Unk_006fe5b0(void) {
  g_nutex_029dcbec = 0;
  g_nutex_029dcbf0 = 0;
}

// GLOBAL: LEGOBATMAN 0x029dcc0c
extern nueffecttex_s *g_unk029dcc0c;

// FUNCTION: LEGOBATMAN 0x006fe5c0
nueffecttex_s *Unk_006fe5c0(void) { return g_unk029dcc0c; }

// FUNCTION: LEGOBATMAN 0x006fe5d0
NuPostFilter::NuPostFilter() {}

// SYNTHETIC: LEGOBATMAN 0x006fe5e0 NuPostFilter::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x006fe600
void NuMainFilterGen::initTextureResources(i32 width, i32 height) {
  texture64_size = 0x200;
  texture64_levels = 4;
  blur_texture = NuEffectTexCreate2D(0x200, 0x200, 2, 0x21, 2);
  downsample_lod = 0;
  i32 w = width, h = height;
  for (i32 i = 0; i < 3; ++i) {
    if (w < 128 || h < 128)
      break;
    ++downsample_lod;
    w /= 2;
    h /= 2;
  }
  downsample_texture = NuEffectTexCreate2D(w, h, 1, 0x21, 2);
  texture64 = NuEffectTexCreate2D(texture64_size, texture64_size,
                                  texture64_levels, 0x21, 2);
  texture64_levels = NuEffectTexGetLevels(texture64);
  if (downsample_lod >= texture64_levels)
    downsample_lod = texture64_levels - 1;
  if (height < 704) {
    dof_blur -= 1.0f;
    blur_radius -= 0.85f;
    blur_gain -= 0.5f;
  }
}

// FUNCTION: LEGOBATMAN 0x006fe6f0
void NuMainFilterGen::destroyTextureResources() {
  NuEffectTexDestroy(blur_texture);
  NuEffectTexDestroy(downsample_texture);
  NuEffectTexDestroy(texture64);
}

// FUNCTION: LEGOBATMAN 0x006fe720
void NuMainFilterGen::reset() {
  enabled = false;
  u54 = 0;
  motion_blur_enabled = false;
  active_filter_count = 0;
}

extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data,
                                                  u32 count);
void PCGraphicsEffectTextureSetFilterFields(UnkRenderTexFilter *texture,
                                            i32 first, i32 second, i32 third);
void PCGraphicsEffectTextureSetWrapFields(UnkRenderTexWrap *texture, i32 first,
                                          i32 second);
// GLOBAL: LEGOBATMAN 0x029f3e2c
extern Unk006fe540Shaders *g_unk029f3e2c;
// GLOBAL: LEGOBATMAN 0x029f3e48
extern nushaderprogram_s *g_unk029f3e48;
extern nueffecttex_s *g_unk029dcc0c;
// GLOBAL: LEGOBATMAN 0x009a7620
extern f32 g_unk009a7620[4];

// FUNCTION: LEGOBATMAN 0x006fe730
void NuMainFilterGen::preprocessBlurTextures(nueffecttex_s *color,
                                             UnkRenderTexFilter *normal) {
  if (*(u8 *)&u54 != 0 || *((u8 *)&u54 + 1) != 0) {
    if (normal == 0 || *((u8 *)&u54 + 1) == 0) {
      NuPostFilter::copy(texture64, 0, color, 0,
                         (nushaderprogram_s *)g_unk029f3e2c, 0);
    } else {
      PCGraphicsEffectTextureSetFilterFields(normal, 2, 2, 0);
      PCGraphicsEffectTextureSetWrapFields((UnkRenderTexWrap *)normal, 2, 2);
      NuPostFilter::copy(texture64, 0, color, 0, program48, g_unk029dcc0c);
    }
    i32 levels;
    if (*(u8 *)&u54 != 0)
      levels = texture64_levels - 1;
    else
      levels = downsample_lod;
    NuPostFilter::blur7x7(texture64, 0, texture64, 1, 1, levels, true, 1.0f,
                          g_unk029f3e48);
    if (*((u8 *)&u54 + 1) != 0) {
      f32 threshold[4];
      threshold[0] = bloom->threshold < 0.0f
                         ? 0.0f
                         : (bloom->threshold > 1.0f ? 1.0f : bloom->threshold);
      threshold[1] = 0.0f;
      threshold[2] = 0.0f;
      threshold[3] = 0.0f;
      Nu3dSetShaders(program50);
      PCDeviceSetVertexShaderConstantsF(0xae, threshold, 1);
      PCDeviceSetVertexShaderConstantsF(0xaf, g_unk009a7620, 1);
      NuPostFilter::copy(downsample_texture, 0, texture64, downsample_lod,
                         (nushaderprogram_s *)program50, 0);
      if (bloom->iterations >= 1.0f) {
        NuPostFilter::blur7x7(downsample_texture, 0, downsample_texture, 0,
                              (i32)bloom->iterations, 1, false, 1.0f,
                              g_unk029f3e48);
      }
    }
  }
}

void NuMtxGetPerspectiveD3D(NUMTX *mtx, f32 *fovy, f32 *aspect, f32 *zNear,
                            f32 *zFar);
void NuMtxInvH(NUMTX *mi, const NUMTX *m0);
void NuMtxTranspose(numtx_s *m, numtx_s *m0);
extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data,
                                                 u32 count);
void FUN_006f4a80(void *info, i32 zero, void *tex);
void FUN_006e84a0();
extern NUMTX g_unk029965b0;
// GLOBAL: LEGOBATMAN 0x009a7630
extern f32 g_unk009a7630;

// FUNCTION: LEGOBATMAN 0x006fe8b0
// from saga-pc nu2api/nu3d_includes.cpp
void NuMainFilterGen::preprocessDofMotionBlur(UnkGraphicsRenderTexture *depth) {
  Unk006fe540Shaders *shaders;
  if (*(u8 *)&u54 != 0) {
    if (dof_bias == 1) {
      shaders = motion_blur_enabled ? program18 : program14;
    } else {
      shaders = motion_blur_enabled ? program10 : (Unk006fe540Shaders *)program;
    }
  } else {
    shaders = program0c;
  }
  Nu3dSetShaders(shaders);
  if (*(u8 *)&u54 != 0) {
    f32 fov;
    f32 aspect;
    f32 near_z;
    f32 far_z;
    NuMtxGetPerspectiveD3D(&g_unk029965b0, &fov, &aspect, &near_z, &far_z);
    f32 projection_scale = far_z / (far_z - near_z);
    f32 product = dof_strength * dof_near * dof_far;
    f32 denominator = near_z * projection_scale * (dof_far - dof_near);
    f32 values[4];
    values[0] = product / denominator;
    values[1] = dof_strength * dof_near / (dof_far - dof_near) -
                projection_scale * product / denominator;
    values[2] = dof_blur;
    values[3] = 0.0f;
    PCDeviceSetVertexShaderConstantsF(0x83, values, 1);
  }
  if (motion_blur_enabled) {
    NUMTX bias = {0.5f, 0.0f, 0.0f, 0.0f, 0.0f, -0.5f, 0.0f, 0.0f,
                  0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.5f,  0.0f, 1.0f};
    NUMTX inverse_bias;
    NUMTX inverse_previous;
    NUMTX transform;
    NuMtxInvH(&inverse_bias, &bias);
    NuMtxInvH(&inverse_previous, &motion_previous);
    NuMtxMulH(&transform, &inverse_bias, &inverse_previous);
    NuMtxMulH(&transform, &transform, &motion_current);
    NuMtxMulH(&transform, &transform, &bias);
    NuMtxTranspose(&transform, &transform);
    PCDeviceSetPixelShaderConstantsF(0x84, (f32 *)&transform, 4);
  }
  if (*(u8 *)&u54 != 0 || motion_blur_enabled) {
    PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)depth, 1, 1,
                                           0);
    Nu3dIncludesBindEffectTexture(depth, 2);
    FUN_006f4a80(blur_texture, 0, 0);
    FUN_006e84a0();
    PCGraphicsBindEffectTexture(0, 2);
    if (dof_mode > 0) {
      NuPostFilter::blur7x7(blur_texture, 0, blur_texture, 1, dof_mode, 1, true,
                            g_unk009a7630, program44);
    }
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_numainfilter_gen_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[5] = NuFsign(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_numainfilter_gen_unk(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_3_numainfilter_gen_unk(f32 *v, f32 a, i32 i) {
  v[48] = NuVecMagInline(v);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_4_numainfilter_gen_unk(f32 *v, f32 a, i32 i) {
  NuVecZeroInline(v + 80);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_006fcfc0(f32 a) { return NuASin(a); }

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_006fd450(f32 *v) {
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
}

// Keeps the vector dot/magnitude copies above alive.
void Unk_InlineUser_Dot_006fd6b0(f32 *v) {
  v[12] = NuVecDotInline(v, v + 4);
  v[13] = NuVecMagSqrInline(v);
}

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_006fd4d0(f32 *v) {
  NuVec4NormInline(v, v + 4);
  NuVecCrossInline(v, v + 4, v + 8);
  NuVecMinInline(v, v + 4, v + 8);
  NuVecMaxInline(v, v + 4, v + 8);
  NuVecMtxTransformInline(v, v + 4, v + 8);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_006fd440(f32 *v, i32 i) { NuVec4ZeroW1Inline(v + 12); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_006fda90(f32 *v, i32 i) { NuPrim2DAddCLR((u32)i); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_006fdb00(f32 *v, i32 i) {
  NuPrim2DAddUVInline(v[0], v[1]);
  NuPrim2DAddXYZInline(v[0], v[1], v[2]);
  NuPrimPushCoordSystemInline(i);
  NuPrimPopCoordSystemInline();
}

extern u8 NuPostLastFrameEffect;

extern i32 NuPostEffectsRan;

struct PC_POST_BUFFER_PROXY {
  char pad0[4];
  i32 kind;
  u8 enabled;
  u8 resolved;
  void Resolve();
};

void Unk_006e5f60(i32, u8);

struct Unk_006feb80_s {
  u8 unk_00[0x9];
  u8 value; // 0x9
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x006feb80
u8 Unk_006feb80_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x006feb90
void PC_POST_BUFFER_PROXY::Resolve() {
  Unk_006e5f60(kind, enabled);
  resolved = 1;
}

struct Unk_006febb0_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006febb0
i32 Unk_006febb0_s::Get() { return value; }

struct Unk_006febc0_s {
  u8 unk_00[0x4];
  u8 value; // 0x4
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x006febc0
void Unk_006febc0_s::Set(u8 v) { value = v; }

struct NuMotionFilterGen_febd0 {
  u8 unk_00[0x30];
  NUMTX previous; // 0x30
  NUMTX current;  // 0x70
  f32 scale;      // 0xb0
  f32 maximum;    // 0xb4
  f32 falloff;    // 0xb8
  void SetMotion(const NUMTX *previous, const NUMTX *current, f32 scale,
                 f32 maximum, f32 falloff);
};

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x006febd0
void NuMotionFilterGen_febd0::SetMotion(const NUMTX *previous,
                                        const NUMTX *current, f32 scale,
                                        f32 maximum, f32 falloff) {
  this->previous = *previous;
  this->current = *current;
  this->scale = scale;
  this->maximum = maximum;
  this->falloff = falloff;
}

// FUNCTION: LEGOBATMAN 0x006fec40
void Unk_006fec40(void) {}

// FUNCTION: LEGOBATMAN 0x006fec50
void Unk_006fec50(void) {}

extern char NuPostFilterGen_vtable[];

struct NuPostFilterParams_fee10 {
  char pad0[0x160];
  f32 f160, f164, f168, f16c, f170, f174;
  char pad178[0x240 - 0x178];
  f32 f240;
  char pad244[0x250 - 0x244];
  f32 f250;
  char pad254[0x514 - 0x254];
  f32 f514;
  char pad518[0x520 - 0x518];
  f32 f520;
  f32 Get(i32 which);
};

struct Unk_006fec60_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fec60
i32 Unk_006fec60_s::Get() { return value; }

struct Unk_006fec70_s {
  u8 unk_00[0x5];
  u8 value; // 0x5
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x006fec70
u8 Unk_006fec70_s::Get() { return value; }

struct Unk_006fec80_s {
  u8 unk_00[0x6];
  u8 value; // 0x6
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x006fec80
u8 Unk_006fec80_s::Get() { return value; }

struct Unk_006fec90_s {
  u8 unk_00[0x10];
  i32 value; // 0x10
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x006fec90
i32 *Unk_006fec90_s::Get() { return &value; }

struct Unk_006feca0_s {
  u8 unk_00[0x20];
  i32 value; // 0x20
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x006feca0
i32 *Unk_006feca0_s::Get() { return &value; }

struct Unk_006fecb0_s {
  u8 unk_00[0x30];
  f32 value; // 0x30
  f32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fecb0
f32 Unk_006fecb0_s::Get() { return value; }

struct Unk_006fecc0_s {
  u8 unk_00[0x34];
  f32 value; // 0x34
  f32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fecc0
f32 Unk_006fecc0_s::Get() { return value; }

struct Unk_006fecd0_s {
  u8 unk_00[0x38];
  f32 value; // 0x38
  f32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fecd0
f32 Unk_006fecd0_s::Get() { return value; }

struct Unk_006fece0_s {
  u8 unk_00[0x3c];
  f32 value; // 0x3c
  f32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fece0
f32 Unk_006fece0_s::Get() { return value; }

struct Unk_006fecf0_s {
  u8 unk_00[0x40];
  f32 value; // 0x40
  f32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fecf0
f32 Unk_006fecf0_s::Get() { return value; }

struct Unk_006fed00_s {
  u8 unk_00[0x44];
  i32 value; // 0x44
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fed00
i32 Unk_006fed00_s::Get() { return value; }

struct Unk_006fed30_s {
  u8 unk_00[0x54];
  f32 value; // 0x54
  f32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fed30
f32 Unk_006fed30_s::Get() { return value; }

struct Unk_006fed40_s {
  u8 unk_00[0x58];
  f32 value; // 0x58
  f32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fed40
f32 Unk_006fed40_s::Get() { return value; }

struct Unk_006fed50_s {
  u8 unk_00[0x5c];
  f32 value; // 0x5c
  f32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fed50
f32 Unk_006fed50_s::Get() { return value; }

struct Unk_006fedc0_s {
  u8 unk_00[0x1260];
  i32 value; // 0x1260
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fedc0
i32 Unk_006fedc0_s::Get() { return value; }

struct Unk_006fedd0_s {
  Unk_006fedd0_s *Get();
};

// FUNCTION: LEGOBATMAN 0x006fedd0
Unk_006fedd0_s *Unk_006fedd0_s::Get() { return this; }

struct Unk_006fede0_s {
  u8 unk_00[0x1264];
  i32 value; // 0x1264
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x006fede0
i32 *Unk_006fede0_s::Get() { return &value; }

struct Unk_006fedf0_s {
  u8 unk_00[0xe0];
  i32 value; // 0xe0
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x006fedf0
i32 *Unk_006fedf0_s::Get() { return &value; }

struct Unk_006fee00_s {
  u8 unk_00[0x120];
  i32 value; // 0x120
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x006fee00
i32 *Unk_006fee00_s::Get() { return &value; }

// FUNCTION: LEGOBATMAN 0x006fee10
f32 NuPostFilterParams_fee10::Get(i32 which) {
  switch (which) {
  case 0:
    return f160;
  case 1:
    return f164;
  case 2:
    return f168;
  case 3:
    return f16c;
  case 6:
  case 7:
    return f250;
  case 8:
    return f520;
  case 9:
  case 10:
  case 11:
  case 15:
  case 16:
    return f514;
  case 12:
  case 13:
  case 14:
  case 17:
  case 18:
    return f240;
  case 19:
    return f170;
  case 20:
    return f174;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006fef10
void __stdcall Unk_006fef10(i32 a, i32 b) {}

struct Unk_006fef20_s {
  u8 unk_00[0x12e0];
  i32 value; // 0x12e0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fef20
i32 Unk_006fef20_s::Get() { return value; }

struct Unk_006fef30_s {
  u8 unk_00[0x12e0];
  i32 value; // 0x12e0
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x006fef30
void Unk_006fef30_s::Set(i32 v) { value = v; }

struct Unk_006fef40_s {
  u8 unk_00[0x12e4];
  i32 value; // 0x12e4
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x006fef40
void Unk_006fef40_s::Set(i32 v) { value = v; }

struct Unk_006fef50_s {
  u8 unk_00[0x12e4];
  i32 value; // 0x12e4
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fef50
i32 Unk_006fef50_s::Get() { return value; }

struct Unk_006fef60_s {
  u8 unk_00[0x4];
  u8 value; // 0x4
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x006fef60
void Unk_006fef60_s::Set(u8 v) { value = v; }

struct Unk_006fef70_s {
  u8 unk_00[0x50];
  i32 value; // 0x50
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fef70
i32 Unk_006fef70_s::Get() { return value; }

struct Unk_006fef80_s {
  u8 unk_00[0x4c];
  i32 value; // 0x4c
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006fef80
i32 Unk_006fef80_s::Get() { return value; }

// GLOBAL: LEGOBATMAN 0x029f3e90
extern i32 g_unk029f3e90;

// FUNCTION: LEGOBATMAN 0x006fefb0
i32 Unk_006fefb0(void) { return g_unk029f3e90; }

// GLOBAL: LEGOBATMAN 0x029f3e94
extern i32 g_unk029f3e94;

// FUNCTION: LEGOBATMAN 0x006fefc0
i32 Unk_006fefc0(void) { return g_unk029f3e94; }

struct Unk_006fefd0_s {
  u8 unk_00[0x24];
  i32 value; // 0x24
  void Set();
};

// FUNCTION: LEGOBATMAN 0x006fefd0
void Unk_006fefd0_s::Set() { value = 0; }

struct Unk_006fefe0_s {
  u8 unk_00[0x4];
  u8 value; // 0x4
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x006fefe0
void Unk_006fefe0_s::Set(u8 v) { value = v; }

struct Unk_006ff020_s {
  u8 unk_00[0x4];
  u8 value; // 0x4
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x006ff020
void Unk_006ff020_s::Set(u8 v) { value = v; }

struct Unk_006ff030_s {
  u8 unk_00[0x18];
  i32 value; // 0x18
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x006ff030
void Unk_006ff030_s::Set(i32 v) { value = v; }

struct Unk_006ff040_s {
  u8 unk_00[0x14];
  u8 value; // 0x14
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x006ff040
void Unk_006ff040_s::Set(u8 v) { value = v; }

struct Unk_006ff050_s {
  u8 unk_00[0x14];
  u8 value; // 0x14
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x006ff050
u8 Unk_006ff050_s::Get() { return value; }

struct Unk_006ff060_s {
  u8 unk_00[0x4];
  u8 value; // 0x4
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x006ff060
void Unk_006ff060_s::Set(u8 v) { value = v; }

struct Unk_006ff070_s {
  u8 unk_00[0xc];
  i32 value; // 0xc
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x006ff070
void Unk_006ff070_s::Set(i32 v) { value = v; }

struct Unk_006ff080_s {
  u8 unk_00[0x4];
  u8 value; // 0x4
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x006ff080
void Unk_006ff080_s::Set(u8 v) { value = v; }

struct Unk_006ff090_s {
  u8 unk_00[0x4];
  u8 value; // 0x4
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x006ff090
void Unk_006ff090_s::Set(u8 v) { value = v; }

struct Unk_006ff0a0_s {
  u8 unk_00[0x10];
  i32 value; // 0x10
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x006ff0a0
void Unk_006ff0a0_s::Set(i32 v) { value = v; }

struct Unk897c70Filter : NuPostFilterGen {
  Unk897c70Filter();
};

// FUNCTION: LEGOBATMAN 0x006ff0b0
Unk897c70Filter::Unk897c70Filter() {}

// FUNCTION: LEGOBATMAN 0x006ff0c0
void __fastcall Unk_006ff0c0(void **self) { *self = NuPostFilterGen_vtable; }

// FUNCTION: LEGOBATMAN 0x006ff0d0
void __fastcall Unk_006ff0d0(void **self) { *self = NuPostFilterGen_vtable; }

// FUNCTION: LEGOBATMAN 0x006ff0e0
void __fastcall Unk_006ff0e0(void **self) { *self = NuPostFilterGen_vtable; }

// FUNCTION: LEGOBATMAN 0x006ff0f0
void __fastcall Unk_006ff0f0(void **self) { *self = NuPostFilterGen_vtable; }

// FUNCTION: LEGOBATMAN 0x006ff100
void __fastcall Unk_006ff100(void **self) { *self = NuPostFilterGen_vtable; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x006ff130
void NuPostEffectReset(void) {
  NuPostEffectsRan = 0;
  NuPostLastFrameEffect = 0;
}

extern u32 NuPostEffectInitialisedFlags;

extern NuPostFilterGen *g_unk029f3e04;
extern NuPostFilterGen *g_unk029f3e08;
extern NuPostFilterGen *g_unk029f3e0c;
extern NuPostFilterGen *g_unk029f3e10;

// FUNCTION: LEGOBATMAN 0x006ff140
void NuPostFiltersResetAll(void) {
  if (g_unk029f3e08) {
    g_unk029f3e08->resetAll();
  }
  if (g_unk029f3e04) {
    g_unk029f3e04->resetAll();
  }
  if (g_unk029f3e0c) {
    g_unk029f3e0c->resetAll();
  }
  if (g_unk029f3e10) {
    g_unk029f3e10->resetAll();
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x006ff190
i32 NuPostEffectIsInitialised(u32 mask) {
  return (NuPostEffectInitialisedFlags & mask) != 0;
}

#include <math.h>

struct Blk28 {
  i32 d[7];
};

struct FilterParamsSrc {
  char pad0[4];
  f32 a, b, c;
  u32 d, e;
};
struct FilterParamsDst {
  char pad0[0x80];
  f32 a, b, c;
  f32 pad1;
  u32 d, e;
};
extern FilterParamsDst *g_filterParams_29f3e04;

extern u32 g_unk029f1960;
struct Unk006ff7c0Filter18 : NuPostFilterGen {
  u8 pad0c[0x14 - 0xc];
  u8 f14; // 0x14
};
extern NuPostFilterGen *g_unk029f3e14;
extern Unk006ff7c0Filter18 *g_unk029f3e18;
extern NuPostFilterGen *g_unk029f3e1c;
extern NuPostFilterGen *g_unk029f3e20;

static __inline void Mark6ff1a0(char *base, char *b) {
  if (*b == 0) {
    *(i32 *)(base + 0x58) += 1;
    *b = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x006ff1a0
void FUN_006ff1a0(i32 flag) {
  if ((g_unk029f1960 & flag) == 0) {
    return;
  }
  switch (flag) {
  case 4:
    Mark6ff1a0((char *)g_unk029f3e04, &((char *)g_unk029f3e04)[0x55]);
    return;
  case 8:
    Mark6ff1a0((char *)g_unk029f3e04, &((char *)g_unk029f3e04)[0x54]);
    return;
  case 0x20:
    g_unk029f3e08->enabled = true;
    break;
  case 0x10:
    g_unk029f3e0c->enabled = true;
    break;
  case 0x40:
    g_unk029f3e10->enabled = true;
    break;
  case 0x80:
    g_unk029f3e14->enabled = true;
    break;
  case 0x100:
    g_unk029f3e20->enabled = true;
    break;
  case 0x200:
    g_unk029f3e18->enabled = true;
    break;
  case 0x400:
    g_unk029f3e1c->enabled = true;
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x006ff4c0
void FilterParamsSet(FilterParamsSrc *s) {
  FilterParamsDst *p = g_filterParams_29f3e04;
  if (p != 0) {
    p->a = s->a;
    p->b = s->b;
    p->c = s->c;
    p->e = s->e;
    p->d = s->d;
  }
}

// FUNCTION: LEGOBATMAN 0x006ff500
void Unk_006ff500(Blk28 *src) {
  if (g_unk029f3e08 != 0)
    *(Blk28 *)((char *)g_unk029f3e08 + 0x38) = *src;
}

// FUNCTION: LEGOBATMAN 0x006ff520
i32 Unk_006ff520(void) {
  if (g_unk029f3e08 != 0)
    return *(i32 *)((char *)g_unk029f3e08 + 0x50);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006ff530
i32 Unk_006ff530(void) {
  if (g_unk029f3e08 != 0)
    return *(i32 *)((char *)g_unk029f3e08 + 0x4c);
  return 0;
}

struct Unk_006ff540Arg {
  char pad0[0x1c];
  f32 v;
};

// FUNCTION: LEGOBATMAN 0x006ff540
void Unk_006ff540(Unk_006ff540Arg *a) {
  Unk_006ff540Arg **slot = (Unk_006ff540Arg **)g_unk029f3e04;
  if (slot) {
    slot += 0x7c / 4;
    *slot = a;
    if ((*slot)->v <= 1.0f) {
      (*slot)->v = 1.0f;
    }
  }
}

struct Unk_006ff570Main {
  char pad0[0x98];
  NUMTX previous; // 0x98
  NUMTX current;  // 0xd8
  f32 scale;      // 0x118
  f32 maximum;    // 0x11c
  f32 falloff;    // 0x120
};

struct Unk_006ff570Motion {
  char pad0[0x30];
  NUMTX previous; // 0x30
  NUMTX current;  // 0x70
  f32 scale;      // 0xb0
  f32 maximum;    // 0xb4
  f32 falloff;    // 0xb8
};

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x006ff570
void Unk_006ff570(const NUMTX *previous, const NUMTX *current, f32 scale,
                  f32 maximum, f32 falloff) {
  Unk_006ff570Main *main = (Unk_006ff570Main *)g_unk029f3e04;
  if (main == 0) {
    return;
  }
  main->previous = *previous;
  main->current = *current;
  main->scale = scale;
  main->maximum = maximum;
  main->falloff = falloff;
  Unk_006ff570Motion *motion = (Unk_006ff570Motion *)g_unk029f3e0c;
  motion->previous = *previous;
  motion->current = *current;
  motion->scale = scale;
  motion->maximum = maximum;
  motion->falloff = falloff;
}

struct View6ff600A {
  char pad0[0x124];
  i32 f124;
  f32 f128;
  f32 f12c;
  i32 f130;
};

struct View6ff600B {
  char pad0[0x10];
  i32 f10;
  f32 f14;
  f32 f18;
  i32 f1c;
  i32 f20;
};

extern View6ff600A *g_v6ff600A;
extern View6ff600B *g_v6ff600B;

// STUB: LEGOBATMAN 0x006ff600
void FUN_006ff600(i32 a, f32 b, f32 c, i32 d) {
  View6ff600A *p = g_v6ff600A;
  if (p != 0) {
    p->f128 = b;
    p->f12c = c;
    p->f124 = a;
    p->f130 = d;
    View6ff600B *q = g_v6ff600B;
    if (q != 0) {
      q->f18 = c;
      q->f14 = b;
      i32 *r = (i32 *)q;
      r += 0x10 / 4;
      *r = a;
      if (d < 1) {
        d = 1;
      }
      q->f1c = d;
      q->f20 = *r;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006ff660
void Unk_006ff660(i32 v) {
  if (g_unk029f3e14 != 0)
    *(i32 *)((char *)g_unk029f3e14 + 0x18) = v;
}

struct nueffecttex_s;
extern "C" nueffecttex_s *NuEffectTexCreate2D(i32 width, i32 height, i32 levels,
                                              i32 format, i32 usage);
extern i32 g_unk009a18ec;
extern i32 g_unk009a18e8;
extern nueffecttex_s *g_unk029f3e5c;

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data,
                                                 u32 count);
extern "C" void PCDisplayHandlerSetZModeHook(i32 mode);
void FUN_006e84a0();
extern Unk006fe540Shaders *g_unk029f3e38;

struct Unk6ff9c0Obj {
  void m8570(i32 a, i32 b);
  void m8ca0(i32 a, i32 b);
  void m8ce0(i32 a, i32 b);
  void m8810(i32 a, i32 b);
};
extern i32 g_unk029f3f74;
extern i32 g_unk029f3f78;
void FUN_006e83b0(u32 width, u32 height);

struct Unk6ff680Params {
  f32 f0, f4, f8, fc, f10, f14, f18, f1c;
  i32 f20;
};
struct Unk6ff680Obj {
  char pad0[0xc];
  void *ptr;
  char pad1[0x14 - 0x10];
  u8 flag;
};
struct Unk6ff680Dst {
  f32 f0, f4, f8, fc, f10, f14, f18, f1c;
  i32 f20;
};
extern Unk6ff680Dst g_unk02a109b0;

// FUNCTION: LEGOBATMAN 0x006ff680
void FUN_006ff680(Unk6ff680Params *p) {
  u8 ok = 0;
  if (p->f20 != 0) {
    if (p->f0 == 1.0f && p->f4 == 1.0f && p->f8 == 1.0f && p->fc == 1.0f &&
        p->f10 == 0.5f && p->f14 == 0.5f && p->f18 == 0.5f) {
      ok = 1;
    }
  }
  Unk6ff680Obj *o = (Unk6ff680Obj *)g_unk029f3e18;
  if (o != 0) {
    o->flag = ok;
    if (!ok) {
      g_unk02a109b0.f0 = p->f0 - 1.0;
      g_unk02a109b0.f4 = p->f4;
      g_unk02a109b0.f8 = p->f8;
      f32 v = 0.25f > p->fc ? 0.25f : p->fc;
      v = (f32)sqrt((f64)v);
      g_unk02a109b0.fc = v * 0.3606737554073334 + 0.50390625;
      g_unk02a109b0.f10 = p->f10;
      g_unk02a109b0.f14 = p->f14;
      g_unk02a109b0.f18 = p->f18;
      g_unk02a109b0.f1c = p->f1c;
      g_unk02a109b0.f20 = p->f20;
      ((Unk6ff680Obj *)g_unk029f3e18)->ptr = &g_unk02a109b0;
    }
  }
}

void FUN_006f49e0(i32 mode);
// GLOBAL: LEGOBATMAN 0x029f3dfc
extern i32 g_unk029f3dfc;

// FUNCTION: LEGOBATMAN 0x006ff7a0
i32 Unk_006ff7a0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006ff7b0
i32 Unk_006ff7b0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006ff7c0
void FUN_006ff7c0(i32 final_pass) {
  NuPostFilterGen *active[10];
  i32 n = 0;
  i32 i;
  active[0] = 0;
  if (g_unk029f3e14 && g_unk029f3e14->isEnabled()) {
    active[0] = g_unk029f3e14;
    n = 1;
  }
  if (g_unk029f3e1c && g_unk029f3e1c->isEnabled()) {
    active[n] = g_unk029f3e1c;
    n++;
  }
  if (g_unk029f3e08 && g_unk029f3e08->isEnabled()) {
    active[n] = g_unk029f3e08;
    n++;
  }
  if (g_unk029f3e18 && g_unk029f3e18->isEnabled() && g_unk029f3e18->f14 == 0) {
    active[n] = g_unk029f3e18;
    n++;
  }
  if (g_unk029f3e04 && g_unk029f3e04->isEnabled()) {
    active[n] = g_unk029f3e04;
    n++;
  }
  if (g_unk029f3e0c && g_unk029f3e0c->isEnabled()) {
    active[n] = g_unk029f3e0c;
    n++;
  }
  if (g_unk029f3e10 && g_unk029f3e10->isEnabled()) {
    active[n] = g_unk029f3e10;
    n++;
  }
  if (g_unk029f3e20 && g_unk029f3e20->isEnabled()) {
    active[n] = g_unk029f3e20;
    n++;
  }
  g_nutex_029dcbec = 0;
  g_nutex_029dcbf0 = 0;
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  for (i = 0; i != 8; i++) {
    PCGraphicsBindEffectTexture(0, i);
  }
  for (i = 0; i < n; i++) {
    if (final_pass == 0 || i != n - 1)
      FUN_006f49e0(2);
    else
      FUN_006f49e0(3);
    active[i]->render();
    active[i]->reset();
  }
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 1);
  PCDeviceSetRenderState(0x1b, 1);
  PCDeviceSetRenderState(7, 1);
  PCDeviceSetRenderState(0x17, 4);
  g_unk029f3dfc++;
}

// FUNCTION: LEGOBATMAN 0x006ff9c0
void FUN_006ff9c0() {
  i32 a = g_unk029f3f74;
  i32 b = g_unk029f3f78;
  if (g_unk029f3e04) {
    ((Unk6ff9c0Obj *)g_unk029f3e04)->m8570(a, b);
  }
  if (g_unk029f3e14) {
    ((Unk6ff9c0Obj *)g_unk029f3e14)->m8ca0(a, b);
  }
  if (g_unk029f3e18) {
    ((Unk6ff9c0Obj *)g_unk029f3e18)->m8ce0(a, b);
  }
  if (g_unk029f3e08) {
    ((Unk6ff9c0Obj *)g_unk029f3e08)->m8810(a, b);
  }
  FUN_006e83b0(a, b);
}

// FUNCTION: LEGOBATMAN 0x006ffa60
void FUN_006ffa60(UnkGraphicsRenderTexture *texture, f32 x, f32 y) {
  f32 v[4];
  PCDeviceSetRenderState(0xa8, 0);
  Nu3dSetShaders(g_unk029f3e38);
  v[0] = x;
  v[1] = y;
  v[2] = 0.0f;
  v[3] = 0.0f;
  PCDeviceSetPixelShaderConstantsF(0xaf, v, 1);
  if (texture != 0) {
    u32 *sampler_tuple = PCGraphicsEffectTextureSampler(texture);
    if ((u32)PCDeviceSamplerInvalidation[5][0] != sampler_tuple[0] ||
        (u32)PCDeviceSamplerInvalidation[5][1] != sampler_tuple[1]) {
      PCGraphicsSetSamplerTuple(5, PCGraphicsEffectTextureSampler(texture));
    }
  }
  PCGraphicsBindEffectTexture(texture, 5);
  PCDisplayHandlerSetZModeHook(2);
  FUN_006e84a0();
  PCDeviceSetRenderState(0xa8, -1);
}

// FUNCTION: LEGOBATMAN 0x006ffb10
void Unk_006ffb10(void) {
  i32 w = g_unk009a18e8;
  i32 h = g_unk009a18ec;
  g_unk029f3e5c = NuEffectTexCreate2D(w, h, 1, 0x11, 2);
}

// FUNCTION: LEGOBATMAN 0x006ffb40
void Unk_006ffb40(void) {}

struct UnkRenderTexFilter;
i32 PCGraphicsEffectTextureWidth(UnkGraphicsRenderTexture *texture);
i32 PCGraphicsEffectTextureHeight(UnkGraphicsRenderTexture *texture);
void PCGraphicsEffectTextureSetFilterFields(UnkRenderTexFilter *texture,
                                            i32 first, i32 second, i32 third);
void FUN_006e5fc0(void *p);
i32 FUN_006e5ec0(void *p);
i32 FUN_006e5ed0(void *p);

void NuEffectTexDestroy(nueffecttex_s *p);
// FUNCTION: LEGOBATMAN 0x006ffb50
void FUN_006ffb50() {
  if (g_unk029f3e5c != 0) {
    NuEffectTexDestroy(g_unk029f3e5c);
    g_unk029f3e5c = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006ffb70
void Unk_006ffb70(void) {}

// FUNCTION: LEGOBATMAN 0x006ffb80
void FUN_006ffb80(UnkGraphicsRenderTexture *texture, void *src) {
  FUN_006e5fc0(src);
  i32 w = FUN_006e5ec0(src);
  i32 h = FUN_006e5ed0(src);
  i32 tw = PCGraphicsEffectTextureWidth(texture);
  i32 th = PCGraphicsEffectTextureHeight(texture);
  i32 filter;
  if (tw == w && th == h) {
    filter = 1;
  } else {
    filter = 2;
  }
  Nu3dSetShaders(g_unk029f3e2c);
  PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)texture, filter,
                                         filter, 0);
  if (texture != 0) {
    u32 *sampler_tuple = PCGraphicsEffectTextureSampler(texture);
    if ((u32)PCDeviceSamplerInvalidation[0][0] != sampler_tuple[0] ||
        (u32)PCDeviceSamplerInvalidation[0][1] != sampler_tuple[1]) {
      PCGraphicsSetSamplerTuple(0, PCGraphicsEffectTextureSampler(texture));
    }
  }
  PCGraphicsBindEffectTexture(texture, 0);
  FUN_006e84a0();
  PCGraphicsBindEffectTexture(0, 0);
}

void FUN_006e5ef0(void *p, i32 a, i32 *b);

// FUNCTION: LEGOBATMAN 0x006ffc40
void FUN_006ffc40(UnkGraphicsRenderTexture *texture, void *src) {
  i32 d[2];
  f32 v[4];
  d[0] = 4;
  FUN_006e5ef0(src, 1, d);
  FUN_006e5fc0(src);
  i32 w = FUN_006e5ec0(src);
  d[1] = FUN_006e5ed0(src);
  i32 tw = PCGraphicsEffectTextureWidth(texture);
  i32 th = PCGraphicsEffectTextureHeight(texture);
  i32 filter;
  if (tw == w && th == d[1]) {
    filter = 1;
  } else {
    filter = 2;
  }
  Nu3dSetShaders(g_unk029f3e38);
  PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)texture, filter,
                                         filter, 0);
  if (texture != 0) {
    u32 *sampler_tuple = PCGraphicsEffectTextureSampler(texture);
    if ((u32)PCDeviceSamplerInvalidation[5][0] != sampler_tuple[0] ||
        (u32)PCDeviceSamplerInvalidation[5][1] != sampler_tuple[1]) {
      PCGraphicsSetSamplerTuple(5, PCGraphicsEffectTextureSampler(texture));
    }
  }
  PCGraphicsBindEffectTexture(texture, 5);
  v[0] = 1.0f;
  v[1] = 0.0f;
  v[2] = 0.0f;
  v[3] = 0.0f;
  PCDeviceSetPixelShaderConstantsF(0xaf, v, 1);
  FUN_006e84a0();
  FUN_006e5ef0(src, 0, 0);
  PCGraphicsBindEffectTexture(0, 5);
}

extern "C" void PCGraphicsEffectTextureDimensions(void *info, void *tex, i32 *a,
                                                  i32 *b);
void FUN_006f4a80(void *info, i32 zero, void *tex);
void PCGraphicsEffectTextureSetLowNibbles(UnkGraphicsRenderTexture *texture,
                                          u32 low, u32 high);
extern u32 g_unk00b09808[2];
extern u32 g_unk00b09810[2];
void Unk_006e5f60(void);

extern Unk006fe540Shaders *g_unk029f3e30;
extern u32 g_unk00b09830[2];

// FUNCTION: LEGOBATMAN 0x006ffd40
void FUN_006ffd40(UnkGraphicsRenderTexture *tex0,
                  UnkGraphicsRenderTexture *tex1, void *src) {
  f32 v[4];
  FUN_006e5fc0(src);
  Nu3dSetShaders(g_unk029f3e30);
  i32 tw = PCGraphicsEffectTextureWidth(tex0);
  i32 th = PCGraphicsEffectTextureHeight(tex0);
  i32 filter;
  if (FUN_006e5ec0(src) == tw && FUN_006e5ed0(src) == th) {
    filter = 1;
  } else {
    filter = 2;
  }
  PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)tex0, filter,
                                         filter, 0);
  PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)tex1, filter,
                                         filter, 0);
  if (tex0 != 0) {
    u32 *t = PCGraphicsEffectTextureSampler(tex0);
    if (g_unk00b09808[0] != t[0] || g_unk00b09808[1] != t[1]) {
      PCGraphicsSetSamplerTuple(0, PCGraphicsEffectTextureSampler(tex0));
    }
  }
  PCGraphicsBindEffectTexture(tex0, 0);
  if (tex1 != 0) {
    u32 *t = PCGraphicsEffectTextureSampler(tex1);
    if (g_unk00b09830[0] != t[0] || g_unk00b09830[1] != t[1]) {
      PCGraphicsSetSamplerTuple(5, PCGraphicsEffectTextureSampler(tex1));
    }
  }
  PCGraphicsBindEffectTexture(tex1, 5);
  v[0] = 1.0f;
  v[1] = 0.0f;
  v[2] = 0.0f;
  v[3] = 0.0f;
  PCDeviceSetPixelShaderConstantsF(0xaf, v, 1);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 1);
  PCDeviceSetRenderState(0xe, 1);
  PCDeviceSetRenderState(0x17, 8);
  FUN_006e84a0();
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  PCGraphicsBindEffectTexture(0, 0);
  PCGraphicsBindEffectTexture(0, 5);
}

extern u32 g_unk00b09818[2];

// FUNCTION: LEGOBATMAN 0x006ffee0
void FUN_006ffee0(UnkGraphicsRenderTexture *tex0,
                  UnkGraphicsRenderTexture *tex1,
                  UnkGraphicsRenderTexture *tex2, void *src) {
  f32 v[4];
  FUN_006e5fc0(src);
  Nu3dSetShaders(g_unk029f3e30);
  i32 tw = PCGraphicsEffectTextureWidth(tex0);
  i32 th = PCGraphicsEffectTextureHeight(tex0);
  i32 filter;
  if (FUN_006e5ec0(src) == tw && FUN_006e5ed0(src) == th) {
    filter = 1;
  } else {
    filter = 2;
  }
  PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)tex0, filter,
                                         filter, 0);
  PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)tex1, filter,
                                         filter, 0);
  PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)tex2, filter,
                                         filter, 0);
  if (tex0 != 0) {
    u32 *t = PCGraphicsEffectTextureSampler(tex0);
    if (g_unk00b09808[0] != t[0] || g_unk00b09808[1] != t[1]) {
      PCGraphicsSetSamplerTuple(0, PCGraphicsEffectTextureSampler(tex0));
    }
  }
  PCGraphicsBindEffectTexture(tex0, 0);
  if (tex1 != 0) {
    u32 *t = PCGraphicsEffectTextureSampler(tex1);
    if (g_unk00b09818[0] != t[0] || g_unk00b09818[1] != t[1]) {
      PCGraphicsSetSamplerTuple(2, PCGraphicsEffectTextureSampler(tex1));
    }
  }
  PCGraphicsBindEffectTexture(tex1, 2);
  if (tex2 != 0) {
    u32 *t = PCGraphicsEffectTextureSampler(tex2);
    if (g_unk00b09830[0] != t[0] || g_unk00b09830[1] != t[1]) {
      PCGraphicsSetSamplerTuple(5, PCGraphicsEffectTextureSampler(tex2));
    }
  }
  PCGraphicsBindEffectTexture(tex2, 5);
  v[0] = 1.0f;
  v[1] = 0.0f;
  v[2] = 0.0f;
  v[3] = 0.0f;
  PCDeviceSetPixelShaderConstantsF(0xaf, v, 1);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 1);
  PCDeviceSetRenderState(0xe, 1);
  PCDeviceSetRenderState(0x17, 8);
  FUN_006e84a0();
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  PCGraphicsBindEffectTexture(0, 0);
  PCGraphicsBindEffectTexture(0, 2);
  PCGraphicsBindEffectTexture(0, 5);
}

// FUNCTION: LEGOBATMAN 0x007000d0
void FUN_007000d0(void *info, void *src, UnkGraphicsRenderTexture *tex0,
                  i32 nib, Unk006fe540Shaders *shaders,
                  UnkGraphicsRenderTexture *tex1) {
  i32 w, h;
  PCGraphicsEffectTextureDimensions(info, src, &w, &h);
  FUN_006f4a80(info, 0, src);
  Nu3dSetShaders(shaders);
  PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)tex0, 2, 2, 1);
  PCGraphicsEffectTextureSetLowNibbles(tex0, nib, nib);
  if (tex0 != 0) {
    u32 *t = PCGraphicsEffectTextureSampler(tex0);
    if (g_unk00b09808[0] != t[0] || g_unk00b09808[1] != t[1]) {
      PCGraphicsSetSamplerTuple(0, PCGraphicsEffectTextureSampler(tex0));
    }
  }
  PCGraphicsBindEffectTexture(tex0, 0);
  if (tex1 != 0) {
    u32 *t = PCGraphicsEffectTextureSampler(tex1);
    if (g_unk00b09810[0] != t[0] || g_unk00b09810[1] != t[1]) {
      PCGraphicsSetSamplerTuple(1, PCGraphicsEffectTextureSampler(tex1));
    }
    PCGraphicsBindEffectTexture(tex1, 1);
  }
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  FUN_006e84a0();
  Unk_006e5f60(0, 1);
  PCGraphicsBindEffectTexture(0, 0);
  if (tex1 != 0) {
    PCGraphicsBindEffectTexture(0, 1);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
struct UnkPostBlurTex { // the effect texture array element
  u8 pad[0x38];
};
struct UnkPostBlurVec4 {
  f32 x, y, z, w;
};
void NuTexSetViewport(int x, int y, int w, int h);
// GLOBAL: LEGOBATMAN 0x02a109d8
extern f32 g_unk02a109d8; // saga: PostBlurDirectInputBias
// GLOBAL: LEGOBATMAN 0x02a109d4
extern f32 g_unk02a109d4; // saga: PostBlurDirectOutputBias

static __forceinline void PostBlurTapSet(UnkPostBlurVec4 *v, f32 x, f32 y,
                                         f32 z, f32 w) {
  v->x = x;
  v->y = y;
  v->z = z;
  v->w = w;
}

// GLOBAL: LEGOBATMAN 0x009a7654
extern f32 g_unk009a7654; // saga: PostBlurHighInputBias
// GLOBAL: LEGOBATMAN 0x009a7650
extern f32 g_unk009a7650; // saga: PostBlurHighOutputBias
// GLOBAL: LEGOBATMAN 0x029f3e40
extern Unk006fe540Shaders *g_unk029f3e40; // saga: PostCombineProgram

// from saga-pc nu2api/nu3d_includes.cpp (PostFilterCombineTextures)
// FUNCTION: LEGOBATMAN 0x00700200
void FUN_00700200(UnkGraphicsRenderTexture *tex0,
                  UnkGraphicsRenderTexture *tex1, void *framebuffer) {
  FUN_006e5fc0(framebuffer);
  Nu3dSetShaders(g_unk029f3e40);
  if (tex0 != 0) {
    u32 *t = PCGraphicsEffectTextureSampler(tex0);
    if (g_unk00b09808[0] != t[0] || g_unk00b09808[1] != t[1]) {
      PCGraphicsSetSamplerTuple(0, PCGraphicsEffectTextureSampler(tex0));
    }
  }
  PCGraphicsBindEffectTexture(tex0, 0);
  if (tex1 != 0) {
    u32 *t = PCGraphicsEffectTextureSampler(tex1);
    if (g_unk00b09810[0] != t[0] || g_unk00b09810[1] != t[1]) {
      PCGraphicsSetSamplerTuple(1, PCGraphicsEffectTextureSampler(tex1));
    }
  }
  PCGraphicsBindEffectTexture(tex1, 1);
  FUN_006e84a0();
  PCGraphicsBindEffectTexture(0, 0);
  PCGraphicsBindEffectTexture(0, 1);
}

// GLOBAL: LEGOBATMAN 0x029f3e4c
extern Unk006fe540Shaders *g_unk029f3e4c; // saga: PostBlur7x7Program

// FUNCTION: LEGOBATMAN 0x007002c0
// from saga-pc nu2api/nu3d_includes.cpp (PostBlur7x7High)
void Unk007002c0(nueffecttex_s *source, i32 source_lod, nueffecttex_s *textures,
                 i32 first_lod, i32 iterations, i32 levels, bool mip_chain,
                 f32 radius, nushaderprogram_s *program) {
  f32 offset = 0.0f;
  f32 rounded_radius = (f32)ceil((f64)radius);
  i32 guard = (i32)rounded_radius * 3;
  i32 work_width =
      PCGraphicsEffectTextureWidth((UnkGraphicsRenderTexture *)g_unk029f3e5c);
  i32 work_height =
      PCGraphicsEffectTextureHeight((UnkGraphicsRenderTexture *)g_unk029f3e5c);
  for (i32 stage = 0; stage != 8; ++stage) {
    PCGraphicsBindEffectTexture(0, stage);
  }
  Nu3dSetShaders((Unk006fe540Shaders *)program);
  for (i32 lod = 0; lod < levels; ++lod) {
    UnkPostBlurTex *input =
        lod == 0    ? (UnkPostBlurTex *)source
        : mip_chain ? (UnkPostBlurTex *)textures
                    : (UnkPostBlurTex *)textures + first_lod + lod - 1;
    i32 input_lod = lod == 0 ? source_lod : mip_chain ? first_lod + lod - 1 : 0;
    UnkPostBlurTex *output = mip_chain
                                 ? (UnkPostBlurTex *)textures
                                 : (UnkPostBlurTex *)textures + first_lod + lod;
    i32 output_lod = mip_chain ? first_lod + lod : 0;
    for (i32 pass = 0; pass < iterations; ++pass) {
      i32 width;
      i32 height;
      i32 output_width;
      i32 output_height;
      PCGraphicsEffectTextureDimensions(input, (void *)input_lod, &width,
                                        &height);
      PCGraphicsEffectTextureDimensions(output, (void *)output_lod,
                                        &output_width, &output_height);
      f32 dx = radius / (f32)width;
      f32 dy = radius / (f32)height;
      __declspec(align(16)) UnkPostBlurVec4 horizontal[7];
      UnkPostBlurVec4 vertical[7];
      PostBlurTapSet(&horizontal[0], dx * offset, 0, .34f, 0);
      PostBlurTapSet(&vertical[0], 0, dy * offset, .34f, 0);
      PostBlurTapSet(&horizontal[1], dx, 0, .18f, 0);
      PostBlurTapSet(&vertical[1], 0, dy, .18f, 0);
      PostBlurTapSet(&horizontal[2], (f32)(dx * 2.0), 0, .10f, 0);
      PostBlurTapSet(&vertical[2], 0, (f32)(dy * 2.0), .10f, 0);
      PostBlurTapSet(&horizontal[3], (f32)(dx * 3.0), 0, .05f, 0);
      PostBlurTapSet(&vertical[3], 0, (f32)(dy * 3.0), .05f, 0);
      PostBlurTapSet(&horizontal[4], (f32) - (dx * (offset + 1.0)), 0, .18f, 0);
      PostBlurTapSet(&vertical[4], 0, (f32) - (dy * (offset + 1.0)), .18f, 0);
      PostBlurTapSet(&horizontal[5], (f32) - (dx * 2.0), 0, .10f, 0);
      PostBlurTapSet(&vertical[5], 0, (f32) - (dy * 2.0), .10f, 0);
      PostBlurTapSet(&horizontal[6], (f32) - (dx * 3.0), 0, .05f, 0);
      PostBlurTapSet(&vertical[6], 0, (f32) - (dy * 3.0), .05f, 0);
      f32 bias[4] = {1, 1, g_unk009a7654 / (f32)width,
                     g_unk009a7654 / (f32)height};
      f32 output_bias[4] = {(f32)output_width / (f32)work_width,
                            (f32)output_height / (f32)work_height,
                            g_unk009a7650 / (f32)work_width,
                            g_unk009a7650 / (f32)work_height};
      FUN_006f4a80(g_unk029f3e5c, 0, 0);
      NuTexSetViewport(0, 0, output_width, output_height);
      PCDeviceSetVertexShaderConstantsF(0xa0, &horizontal[0].x, 7);
      PCDeviceSetVertexShaderConstantsF(0xad, bias, 1);
      PCGraphicsEffectTextureSetWrapFields((UnkRenderTexWrap *)input, 2, 2);
      if (width <= output_width && height <= output_height) {
        PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)input, 1,
                                               1, 1);
      } else {
        PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)input, 2,
                                               2, 1);
      }
      PCGraphicsEffectTextureSetLowNibbles((UnkGraphicsRenderTexture *)input,
                                           input_lod, input_lod);
      Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)input, 0);
      FUN_006e84a0();
      Nu3dSetShaders(g_unk029f3e4c);
      Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)input, 0);
      if (output_height < work_height) {
        f32 edge[4] = {1, 0, 0, 1};
        PCDeviceSetVertexShaderConstantsF(0x80, edge, 1);
        NuTexSetViewport(0, output_height, output_width, guard);
        FUN_006e84a0();
      }
      if (output_width < work_width) {
        f32 edge[4] = {0, 1, 1, 0};
        NuTexSetViewport(output_width, 0, guard, output_height);
        PCDeviceSetVertexShaderConstantsF(0x80, edge, 1);
        FUN_006e84a0();
      }
      Unk_006e5f60(0, 1);
      FUN_006f4a80(output, 0, (void *)output_lod);
      NuTexSetViewport(0, 0, output_width, output_height);
      Nu3dSetShaders((Unk006fe540Shaders *)program);
      PCDeviceSetVertexShaderConstantsF(0xa0, &vertical[0].x, 7);
      PCDeviceSetVertexShaderConstantsF(0xad, output_bias, 1);
      PCGraphicsEffectTextureSetWrapFields((UnkRenderTexWrap *)output, 2, 2);
      PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)output, 1, 1,
                                             1);
      PCGraphicsEffectTextureSetLowNibbles((UnkGraphicsRenderTexture *)output,
                                           output_lod, output_lod);
      PCGraphicsEffectTextureSetWrapFields((UnkRenderTexWrap *)g_unk029f3e5c, 2,
                                           2);
      PCGraphicsEffectTextureSetFilterFields(
          (UnkRenderTexFilter *)g_unk029f3e5c, 1, 1, 0);
      Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)g_unk029f3e5c,
                                    0);
      FUN_006e84a0();
      Unk_006e5f60(0, 1);
      input = output;
      input_lod = output_lod;
    }
  }
  PCGraphicsBindEffectTexture(0, 0);
}

// STUB: LEGOBATMAN 0x00700ac0
// from saga-pc nu2api/nu3d_includes.cpp
extern "C" void PostBlur7x7Direct(UnkPostBlurTex *source, i32 source_lod,
                                  UnkPostBlurTex *textures, i32 first_lod,
                                  i32 iterations, i32 levels, bool mip_chain,
                                  f32 radius, Unk006fe540Shaders *program) {
  f32 offset = 0.0f;
  Nu3dSetShaders(program);
  for (i32 lod = 0; lod < levels; ++lod) {
    UnkPostBlurTex *input;
    i32 input_lod;
    i32 output_lod = 0;
    if (lod == 0) {
      input = source;
      input_lod = source_lod;
    } else if (mip_chain) {
      input = textures;
      input_lod = first_lod + lod - 1;
    } else {
      input = textures + first_lod + lod - 1;
      input_lod = 0;
    }
    UnkPostBlurTex *output = textures;
    if (mip_chain) {
      output_lod = first_lod + lod;
    } else {
      output = textures + first_lod + lod;
    }
    for (i32 pass = 0; pass < iterations; ++pass) {
      i32 width;
      i32 height;
      i32 output_width;
      i32 output_height;
      PCGraphicsEffectTextureDimensions(input, (void *)input_lod, &width,
                                        &height);
      PCGraphicsEffectTextureDimensions(output, (void *)output_lod,
                                        &output_width, &output_height);
      f32 dx = radius / (f32)width;
      f32 dy = radius / (f32)height;
      __declspec(align(16)) UnkPostBlurVec4 horizontal[7];
      UnkPostBlurVec4 vertical[7];
      PostBlurTapSet(&horizontal[0], dx * offset, 0, .34f, 0);
      PostBlurTapSet(&vertical[0], 0, dy * offset, .34f, 0);
      PostBlurTapSet(&horizontal[1], dx, 0, .18f, 0);
      PostBlurTapSet(&vertical[1], 0, dy, .18f, 0);
      PostBlurTapSet(&horizontal[2], (f32)(dx * 2.0), 0, .10f, 0);
      PostBlurTapSet(&vertical[2], 0, (f32)(dy * 2.0), .10f, 0);
      PostBlurTapSet(&horizontal[3], (f32)(dx * 3.0), 0, .05f, 0);
      PostBlurTapSet(&vertical[3], 0, (f32)(dy * 3.0), .05f, 0);
      PostBlurTapSet(&horizontal[4], (f32) - (dx * (offset + 1.0)), 0, .18f, 0);
      PostBlurTapSet(&vertical[4], 0, (f32) - (dy * (offset + 1.0)), .18f, 0);
      PostBlurTapSet(&horizontal[5], (f32) - (dx * 2.0), 0, .10f, 0);
      PostBlurTapSet(&vertical[5], 0, (f32) - (dy * 2.0), .10f, 0);
      PostBlurTapSet(&horizontal[6], (f32) - (dx * 3.0), 0, .05f, 0);
      PostBlurTapSet(&vertical[6], 0, (f32) - (dy * 3.0), .05f, 0);
      f32 bias[4] = {1, 1, g_unk02a109d8 / (f32)width,
                     g_unk02a109d8 / (f32)height};
      f32 output_bias[4] = {1, 1, g_unk02a109d4 / output_width,
                            g_unk02a109d4 / output_height};
      FUN_006f4a80(output, 0, (void *)output_lod);
      NuTexSetViewport(0, 0, output_width, output_height);
      PCGraphicsEffectTextureSetWrapFields((UnkRenderTexWrap *)input, 2, 2);
      if (width <= output_width && height <= output_height) {
        PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)input, 1,
                                               1, 1);
      } else {
        PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)input, 2,
                                               2, 1);
      }
      PCGraphicsEffectTextureSetLowNibbles((UnkGraphicsRenderTexture *)input,
                                           input_lod, input_lod);
      Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)input, 0);
      PCDeviceSetVertexShaderConstantsF(0xa0, &horizontal[0].x, 7);
      PCDeviceSetVertexShaderConstantsF(0xad, bias, 1);
      FUN_006e84a0();
      Unk_006e5f60(0, 1);
      FUN_006f4a80(output, 0, (void *)output_lod);
      NuTexSetViewport(0, 0, output_width, output_height);
      PCGraphicsEffectTextureSetWrapFields((UnkRenderTexWrap *)output, 2, 2);
      PCGraphicsEffectTextureSetFilterFields((UnkRenderTexFilter *)output, 1, 1,
                                             1);
      PCGraphicsEffectTextureSetLowNibbles((UnkGraphicsRenderTexture *)output,
                                           output_lod, output_lod);
      Nu3dIncludesBindEffectTexture((UnkGraphicsRenderTexture *)output, 0);
      PCDeviceSetVertexShaderConstantsF(0xa0, &vertical[0].x, 7);
      PCDeviceSetVertexShaderConstantsF(0xad, output_bias, 1);
      FUN_006e84a0();
      Unk_006e5f60(0, 1);
      input = output;
      input_lod = output_lod;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00701000
extern "C" f32 PostGaussianWeight(f32 x, f32 y, f32 sigma) {
  f32 exponent = -(x * x + y * y) / (2.0f * sigma * sigma);
  f32 numerator = (f32)exp((f64)exponent);
  f32 variance = 6.2831855f * sigma * sigma;
  f32 denominator = (f32)sqrt((f64)variance);
  return numerator / denominator;
}

/* The SDK's inline NuFabs (nufloat.h): a masked copy of the float bits. */
static f32 Nu3dIncludesFabs(f32 f) {
  f32 rv;

  *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
  return rv;
}

// FUNCTION: LEGOBATMAN 0x00701070
// from saga-pc nu2api/nu3d_includes.cpp (PostGaussianKernel)
// The 13 diamond taps (|x| + |y| <= 2) of a unit-sigma Gaussian, z weights
// normalised to scale.
extern "C" void PostGaussianKernel(i32 width, i32 height, NUVEC4 *taps,
                                   f32 scale) {
  f32 texel_width = 1.0f / (f32)width;
  f32 texel_height = 1.0f / (f32)height;
  f32 total = 0.0f;
  i32 count = 0;
  i32 i;
  i32 j;
  __declspec(align(16)) NUVEC4 white = {1.0f, 1.0f, 1.0f, 1.0f};

  for (i = -2; i <= 2; i++) {
    for (j = -2; j <= 2; j++) {
      if (Nu3dIncludesFabs((f32)i) + Nu3dIncludesFabs((f32)j) > 2.0) {
        continue;
      }
      taps[count].x = (f32)i * texel_width;
      taps[count].y = (f32)j * texel_height;
      taps[count].z = white.x * PostGaussianWeight((f32)i, (f32)j, 1.0f);
      taps[count].w = 0.0f;
      total += taps[count].z;
      count++;
    }
  }
  for (i = 0; i < count; i++) {
    f32 normalised = taps[i].z / total;
    taps[i].z = normalised * scale;
  }
}

// FUNCTION: LEGOBATMAN 0x00701270
void Unk_00701270(void) {}

// FUNCTION: LEGOBATMAN 0x00701280
void Unk_00701280(void) {}

// FUNCTION: LEGOBATMAN 0x00701290
void Unk_00701290(void) {}

// FUNCTION: LEGOBATMAN 0x007012a0
void Unk_007012a0(void) {}

// FUNCTION: LEGOBATMAN 0x007012b0
void Unk_007012b0(void) {}

// FUNCTION: LEGOBATMAN 0x007012c0
void Unk_007012c0(void) {}

// FUNCTION: LEGOBATMAN 0x007012d0
void Unk_007012d0(void) {}

// FUNCTION: LEGOBATMAN 0x007012e0
void __stdcall Unk_007012e0(i32 a) {}

// FUNCTION: LEGOBATMAN 0x007012f0
void Unk_007012f0(void) {}
