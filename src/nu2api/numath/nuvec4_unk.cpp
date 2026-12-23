// nu2api/numath/nuvec4_unk.cpp: VU0-named generic fallbacks after NuFsqrt
// (0x00691b30), like saga's numaths.c.

#include "../nu2api_types.h"
#include "./nuinline_unk.h"
#include "./nutrig_unk.h"
#include "numath.h"
#include "numath_types.h"
#include "nuvec4.h"
#include "nuvec4_state.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00691c20
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00691cc0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00691cd0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// TCS layout, from saga-pc externals.h
typedef struct D3DXMATRIX D3DXMATRIX;

D3DXMATRIX *__stdcall D3DXMatrixMultiply(D3DXMATRIX *, const D3DXMATRIX *,
                                         const D3DXMATRIX *);

// FUNCTION: LEGOBATMAN 0x00691d00
i32 Unk_00691d00(void) { return 0; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00691d30
void NuMtxMulArrayVU0(NUMTX *out, NUMTX *left, NUMTX *right, i32 count) {
  while (count-- != 0) {
    D3DXMatrixMultiply(((D3DXMATRIX *)(out)), ((D3DXMATRIX *)(left)),
                       ((D3DXMATRIX *)(right)));
    ++out;
    ++left;
    ++right;
  }
}

void NuVec4Scale(NUVEC4 *out, NUVEC4 *input, f32 scale);

// FUNCTION: LEGOBATMAN 0x00691d80
void Unk_00691d80(NUVEC4 *out, NUVEC4 *input, f32 scale) {
  NuVec4Scale(out, input, scale);
}

// FUNCTION: LEGOBATMAN 0x00691db0
extern "C" void NuVec4MtxTransformVU0(nuvec4_s *out, nuvec4_s *in, numtx_s *m) {
  f32 y = in->x * m->m01 + in->y * m->m11 + in->z * m->m21 + in->w * m->m31;
  f32 z = in->x * m->m02 + in->y * m->m12 + in->z * m->m22 + in->w * m->m32;
  f32 w = in->x * m->m03 + in->y * m->m13 + in->z * m->m23 + in->w * m->m33;
  out->x = in->x * m->m00 + in->y * m->m10 + in->z * m->m20 + in->w * m->m30;
  out->y = y;
  out->z = z;
  out->w = w;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_nuvec4_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// d3dx9math.h
extern "C" numtx_s *__stdcall
D3DXMatrixMultiply(numtx_s *out, const numtx_s *m1, const numtx_s *m2);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00691e60
void NuVec4MtxRotateVU0(NUVEC4 *out, NUVEC4 *input, NUMTX *matrix) {
  f32 y =
      matrix->m01 * input->x + matrix->m11 * input->y + matrix->m21 * input->z;
  f32 z =
      matrix->m02 * input->x + matrix->m12 * input->y + matrix->m22 * input->z;
  out->x =
      matrix->m10 * input->y + input->x * matrix->m00 + matrix->m20 * input->z;
  out->y = y;
  out->z = z;
  out->w = input->w;
}

// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00691ed0
void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right) {
  D3DXMatrixMultiply(result, left, right);
}

#include <stdarg.h>

void NuMtxMul(numtx_s *m, numtx_s *m0, numtx_s *m1);

// FUNCTION: LEGOBATMAN 0x00691ef0
void FUN_00691ef0(numtx_s *m, numtx_s *m0, ...) {
  va_list args;
  va_start(args, m0);
  NuMtxMul(m, m0, *va_arg(args, numtx_s **));
  va_end(args);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00691f10
void NuVec4MtxTransformVU0x2(NUVEC4 *out, NUVEC4 *in, NUMTX *m) {
  i32 i;
  for (i = 0; i < 2; ++i) {
    f32 y =
        ((in->y * m->m11 + in->x * m->m01) + (in->z * m->m21)) + in->w * m->m31;
    f32 z =
        (((in->y * m->m12) + in->x * m->m02) + in->z * m->m22) + in->w * m->m32;
    f32 w = (((m->m03 * in->x) + (m->m13 * in->y)) + in->z * m->m23) +
            in->w * m->m33;
    f32 x =
        ((in->x * m->m00 + in->y * m->m10) + in->z * m->m20) + in->w * m->m30;
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
    ++out;
    ++in;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00691fe0
void NuVec4MtxTransformVU0x3(NUVEC4 *out, NUVEC4 *in, NUMTX *m) {
  i32 i;
  for (i = 0; i < 3; ++i) {
    f32 y =
        ((in->y * m->m11 + in->x * m->m01) + (in->z * m->m21)) + in->w * m->m31;
    f32 z =
        (((in->y * m->m12) + in->x * m->m02) + in->z * m->m22) + in->w * m->m32;
    f32 w = (((m->m03 * in->x) + (m->m13 * in->y)) + in->z * m->m23) +
            in->w * m->m33;
    f32 x =
        ((in->x * m->m00 + in->y * m->m10) + in->z * m->m20) + in->w * m->m30;
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
    ++out;
    ++in;
  }
}

#include <stdlib.h>

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x006920b0
void NuVec4MtxTransformVU0x4(NUVEC4 *out, NUVEC4 *in, NUMTX *m) {
  i32 i;
  for (i = 0; i < 4; ++i) {
    f32 y =
        ((in->y * m->m11 + in->x * m->m01) + (in->z * m->m21)) + in->w * m->m31;
    f32 z =
        (((in->y * m->m12) + in->x * m->m02) + in->z * m->m22) + in->w * m->m32;
    f32 w = (((m->m03 * in->x) + (m->m13 * in->y)) + in->z * m->m23) +
            in->w * m->m33;
    f32 x =
        ((in->x * m->m00 + in->y * m->m10) + in->z * m->m20) + in->w * m->m30;
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
    ++out;
    ++in;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00692180
void NuMtxPreScaleUVU0(NUMTX *matrix, f32 scale) {
  matrix->m00 *= scale;
  matrix->m01 *= scale;
  matrix->m02 *= scale;
  matrix->m10 *= scale;
  matrix->m11 *= scale;
  matrix->m12 *= scale;
  matrix->m20 *= scale;
  matrix->m21 *= scale;
  matrix->m22 *= scale;
}

// FUNCTION: LEGOBATMAN 0x006921e0
void FUN_006921e0(NUMTX *m, i32 *a) {
  f32 cosx = NuSinApprox(a[0] + 0x4000);
  f32 sinx = NuSinApprox(a[0]);
  f32 cosy = NuSinApprox(a[1] + 0x4000);
  f32 siny = NuSinApprox(a[1]);
  f32 cosz = NuSinApprox(0x4000);
  f32 sinz = NuSinApprox(0);

  m->m00 = cosy * cosz;
  m->m01 = cosy * sinz;
  m->m02 = -siny;
  m->m03 = 0.0f;
  m->m10 = sinx * siny * cosz - cosx * sinz;
  m->m11 = sinx * siny * sinz + cosx * cosz;
  m->m12 = sinx * cosy;
  m->m13 = 0.0f;
  m->m20 = cosx * siny * cosz + sinx * sinz;
  m->m21 = cosx * siny * sinz - sinx * cosz;
  m->m22 = cosx * cosy;
  m->m23 = 0.0f;
  m->m30 = 0.0f;
  m->m31 = 0.0f;
  m->m32 = 0.0f;
  m->m33 = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x006922f0
void FUN_006922f0(NUMTX *m, NUMTX *m0) {
  f32 t;

  f32 tx = -m0->m30;
  f32 ty = -m0->m31;
  f32 tz = -m0->m32;

  t = m0->m01;
  m->m01 = m0->m10;
  m->m10 = t;
  t = m0->m02;
  m->m02 = m0->m20;
  m->m20 = t;
  t = m0->m12;
  m->m12 = m0->m21;
  m->m21 = t;
  m->m00 = m0->m00;
  m->m11 = m0->m11;
  m->m22 = m0->m22;
  m->m30 = m->m00 * tx + m->m10 * ty + m->m20 * tz;
  m->m31 = m->m01 * tx + m->m11 * ty + m->m21 * tz;
  m->m32 = m->m02 * tx + m->m12 * ty + m->m22 * tz;
  m->m23 = 0.0f;
  m->m13 = m->m23;
  m->m03 = m->m13;
  m->m33 = 1.0f;
}

// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x006923d0
f32 randyfloat(void) { return rand() / 32767.0; }

static NUVEC tempvec = {0};

// FUNCTION: LEGOBATMAN 0x006923f0
i32 Unk_006923f0(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00692400
void NuVecInvMtxRotateTranslate_00692400(NUVEC *out, NUVEC *v, NUMTX *m) {
  f32 x = v->x - m->m30;
  f32 y = v->y - m->m31;
  f32 z = v->z - m->m32;
  out->x = x * m->m00 + y * m->m01 + z * m->m02;
  out->y = x * m->m10 + y * m->m11 + z * m->m12;
  out->z = x * m->m20 + y * m->m21 + z * m->m22;
}

// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00692480
NUVEC *makenuvec(f32 x, f32 y, f32 z) {
  tempvec.x = x;
  tempvec.y = y;
  tempvec.z = z;
  return &tempvec;
}

static NUVEC4 tempvec4 = {0};

// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x006924b0
NUVEC4 *makenuvec4(f32 x, f32 y, f32 z, f32 w) {
  tempvec4.x = x;
  tempvec4.y = y;
  tempvec4.z = z;
  tempvec4.w = w;
  return &tempvec4;
}

// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x006924e0
u32 NuVecToRGBA(NUVEC *v, f32 alpha) {
  u32 red = (v->x + 1.0f) * 127.5f;
  u32 green = (v->y + 1.0f) * 127.5f;
  u32 blue = (v->z + 1.0f) * 127.5f;
  u32 opacity = alpha * 255.0f;
  return (opacity << 24) + (red << 16) + (green << 8) + blue;
}

// TCS layout, from saga-pc nu2api/numath/nuquat.h

void NuMtxInv(numtx_s *m, numtx_s *m0);

#include <math.h>
#include <string.h>

static __forceinline f32 FsqrtInl(f32 f) {
  f32 r = (f32)sqrt((double)f);
  return r;
}
static __forceinline f32 VecMagSqrInl(NUVEC *v) {
  return v->x * v->x + v->y * v->y + v->z * v->z;
}
static __forceinline f32 VecMagInl(NUVEC *v) {
  f32 m = FsqrtInl(VecMagSqrInl(v));
  return m;
}
// FUNCTION: LEGOBATMAN 0x006925b0
f32 NuVecNormVU0(NUVEC *out, NUVEC *v) {
  f32 magnitude = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
  NUVEC normalized;
  if (magnitude != 0.0f) {
    normalized.x = v->x / magnitude;
    normalized.y = v->y / magnitude;
    normalized.z = v->z / magnitude;
  } else {
    normalized.x = 0.0f;
    normalized.y = 0.0f;
    normalized.z = 0.0f;
  }
  out->x = normalized.x;
  out->y = normalized.y;
  out->z = normalized.z;
  return magnitude;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00692650
void NuVec4MtxInvTransformVU0(NUVEC4 *out, NUVEC4 *v, NUMTX *matrix) {
  NUMTX inverse;
  NuMtxInv(&inverse, matrix);
  NuVec4MtxTransformVU0(out, v, &inverse);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00692680
void NuVec4MtxInvRotVU0(NUVEC4 *out, NUVEC4 *v, NUMTX *m) {
  f32 y = v->x * m->m10 + v->y * m->m11 + v->z * m->m12;
  f32 z = v->x * m->m20 + v->y * m->m21 + v->z * m->m22;
  f32 w = v->x * m->m30 + v->y * m->m31 + v->z * m->m32;
  out->x = v->x * m->m00 + v->y * m->m01 + v->z * m->m02;
  out->y = y;
  out->z = z;
  out->w = w;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00692710
f32 NuVecDiffVU0(NUVEC *a, NUVEC *b) {
  f32 x = a->x - b->x;
  f32 y = a->y - b->y;
  f32 z = a->z - b->z;
  f32 squared = x * x + y * y + z * z;
  return NuFsqrt(squared);
}

// FUNCTION: LEGOBATMAN 0x00692770
f32 NuVecMagVU0(NUVEC *v) { return VecMagInl(v); }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x006927b0
f32 NuVecDiffSqrVU0(NUVEC *a, NUVEC *b) {
  f32 x = a->x - b->x;
  f32 y = a->y - b->y;
  f32 z = a->z - b->z;
  f32 squared = x * x + y * y + z * z;
  return squared;
}

// from saga-pc nu2api/numaths.c
// FUNCTION: LEGOBATMAN 0x00692800
void NuQuatLerp2(NUQUAT *out, NUQUAT *from, NUQUAT *to, f32 t) {
  f32 dot =
      to->x * from->x + to->y * from->y + to->z * from->z + to->w * from->w;
  if (dot < 0.0f) {
    out->x = (to->x + from->x) * t - from->x;
    out->y = (to->y + from->y) * t - from->y;
    out->z = (to->z + from->z) * t - from->z;
    out->w = (to->w + from->w) * t - from->w;
  } else {
    out->x = (to->x - from->x) * t + from->x;
    out->y = (to->y - from->y) * t + from->y;
    out->z = (to->z - from->z) * t + from->z;
    out->w = (to->w - from->w) * t + from->w;
  }
}

// from saga-pc nushadermanager_gen.cpp: ref_count at 0x4 (ShaderManager.h
// NuShaderObject)
struct Unk00693010Shader {
  i32 marker;
  i32 ref_count;
};

extern "C" NUMTX *__stdcall Unk_0076a176(NUMTX *, const NUMTX *, const NUMTX *);

// FUNCTION: LEGOBATMAN 0x006928c0
void FUN_006928c0(NUVEC *out, NUVEC *v, NUMTX *m) {
  f32 y = m->m01 * v->x + m->m11 * v->y + m->m21 * v->z + m->m31;
  f32 z = m->m02 * v->x + m->m12 * v->y + m->m22 * v->z + m->m32;
  out->x = m->m10 * v->y + v->x * m->m00 + m->m20 * v->z + m->m30;
  out->y = y;
  out->z = z;
}

// FUNCTION: LEGOBATMAN 0x00692930
NUMTX *NuMtxMulH(NUMTX *dst, const NUMTX *a, const NUMTX *b) {
  return Unk_0076a176(dst, a, b);
}

// Nothing in the exe calls this one; its callers build the filter in place.
struct Unk692960Filter : ShaderMtlDescFilter {
  Unk692960Filter(nushadermtldesc_s const *desc, numtl_s const *mtl, i32 a,
                  i32 b);
};

// FUNCTION: LEGOBATMAN 0x00692960
Unk692960Filter::Unk692960Filter(nushadermtldesc_s const *desc,
                                 numtl_s const *mtl, i32 a, i32 b)
    : ShaderMtlDescFilter(desc, mtl, a, b) {}

// FUNCTION: LEGOBATMAN 0x00692990
static __declspec(noinline) void Unk_00692990(i32 *p) { *p = 0; }

// Keeps Unk_00692990 alive and static: it has no direct caller in the exe.
void Unk_InlineUser_00692990(i32 *p) { Unk_00692990(p); }

// FUNCTION: LEGOBATMAN 0x006929a0
static __declspec(noinline) i32 Unk_006929a0(i32 *a, i32 *b) {
  return *a == *b;
}

// Keeps Unk_006929a0 alive and static: it has no direct caller in the exe.
i32 Unk_InlineUser_006929a0(i32 *a, i32 *b) { return Unk_006929a0(a, b); }

void FUN_00693c70(u32 *key, ShaderMtlDescFilter *filter, i32 c);

class ShaderObjectKey {
public:
  u32 key; // 0x0

  ShaderObjectKey(ShaderMtlDescFilter *filter, bool flag);
  bool operator==(const ShaderObjectKey &other) const;
};

// FUNCTION: LEGOBATMAN 0x006929b0
ShaderObjectKey::ShaderObjectKey(ShaderMtlDescFilter *filter, bool flag) {
  key = 0;
  FUN_00693c70(&key, filter, flag != 0);
}

// FUNCTION: LEGOBATMAN 0x006929e0
bool ShaderObjectKey::operator==(const ShaderObjectKey &other) const {
  return key == other.key;
}

class VirtualStackAllocator {
public:
  i32 base;    // 0x0
  i32 current; // 0x4
  i32 end;     // 0x8
  i32 start;   // 0xc

  i32 GetUsed2() const;
  i32 Alloc(i32 size, i32 align);
};

// FUNCTION: LEGOBATMAN 0x00692a00
i32 VirtualStackAllocator::Alloc(i32 size, i32 align) {
  if (align <= 0) {
    align = size;
    if (size >= 0x10) {
      align = 0x10;
    }
  }
  i32 result = (current + align - 1) & ~(align - 1);
  current = result + size;
  return result;
}

// FUNCTION: LEGOBATMAN 0x00692a40
i32 VirtualStackAllocator::GetUsed2() const { return current - start; }

// FUNCTION: LEGOBATMAN 0x00692a50
void *Unk_00692a50(i32 size, VirtualStackAllocator *allocator, i32 align) {
  if (align <= 0)
    align = size < 0x10 ? size : 0x10;
  i32 result = (allocator->current + align - 1) & ~(align - 1);
  allocator->current = result + size;
  return (void *)result;
}

// FUNCTION: LEGOBATMAN 0x00692a90
void Unk_00692a90(void) {}

extern "C" void PCDeviceSetVertexShader(void *shader);
extern "C" void PCDeviceSetPixelShader(void *shader);

struct Unk00692c00Obj {
  void Unk00692c00();
  char pad[0x5a4];
  void *vertex_shader;
  void *pixel_shader;
};

struct Unk_00692aa0_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00692aa0
i32 Unk_00692aa0_s::Get() { return value >= 0; }

// Handle accessors (the value and the payload after the header). Static and
// noinline: the original takes the pointer in eax.
struct Unk_00692ad0_s {
  i32 marker;    // 0x0
  i32 ref_count; // 0x4
  u8 data[4];    // 0x8
};

// FUNCTION: LEGOBATMAN 0x00692ab0
static __declspec(noinline) void Unk_00692ab0(Unk_00692ad0_s *p) {
  p->ref_count++;
}

// FUNCTION: LEGOBATMAN 0x00692ac0
static __declspec(noinline) void Unk_00692ac0(Unk_00692ad0_s *p) {
  p->ref_count--;
}

// FUNCTION: LEGOBATMAN 0x00692ad0
static __declspec(noinline) i32 Unk_00692ad0(Unk_00692ad0_s *p) {
  return p->ref_count;
}

// FUNCTION: LEGOBATMAN 0x00692ae0
static __declspec(noinline) u8 *Unk_00692ae0(Unk_00692ad0_s *p) {
  return p->data;
}

struct Unk_00692af0_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00692af0
i32 Unk_00692af0_s::Get() { return value >= 0; }

// FUNCTION: LEGOBATMAN 0x00692b00
void Unk_00692b00(void) {}

// FUNCTION: LEGOBATMAN 0x00692b10
void Unk_00692b10(void) {}

// FUNCTION: LEGOBATMAN 0x00692b20
static __declspec(noinline) void Unk_00692b20(Unk_00692ad0_s *p) {
  p->ref_count++;
}

// FUNCTION: LEGOBATMAN 0x00692b30
static __declspec(noinline) void Unk_00692b30(Unk_00692ad0_s *p) {
  p->ref_count--;
}

// FUNCTION: LEGOBATMAN 0x00692b40
static __declspec(noinline) i32 Unk_00692b40(Unk_00692ad0_s *p) {
  return p->ref_count;
}

// FUNCTION: LEGOBATMAN 0x00692b50
static __declspec(noinline) u8 *Unk_00692b50(Unk_00692ad0_s *p) {
  return p->data;
}

struct Unk_00692b60_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00692b60
i32 Unk_00692b60_s::Get() { return value >= 0; }

// FUNCTION: LEGOBATMAN 0x00692b70
static __declspec(noinline) void Unk_00692b70(Unk00692c00Obj *s) {
  PCDeviceSetVertexShader(s->vertex_shader);
  PCDeviceSetPixelShader(s->pixel_shader);
}

// Keeps Unk_00692b70 alive and static: it has no direct caller in the exe.
void Unk_InlineUser_00692b70(Unk00692c00Obj *s) {
  Unk_00692b70(s);
  Unk_00692b70(s);
}

// FUNCTION: LEGOBATMAN 0x00692b90
void Unk_00692b90(void) {}

// FUNCTION: LEGOBATMAN 0x00692ba0
static __declspec(noinline) void Unk_00692ba0(Unk_00692ad0_s *p) {
  p->ref_count++;
}

// FUNCTION: LEGOBATMAN 0x00692bb0
static __declspec(noinline) void Unk_00692bb0(Unk_00692ad0_s *p) {
  p->ref_count--;
}

// FUNCTION: LEGOBATMAN 0x00692bc0
static __declspec(noinline) u8 *Unk_00692bc0(Unk_00692ad0_s *p) {
  return p->data;
}

// FUNCTION: LEGOBATMAN 0x00692bd0
static __declspec(noinline) i32 Unk_00692bd0(Unk_00692ad0_s *p) {
  return p->ref_count;
}

struct Unk_00692bf0_s {
  i32 value; // 0x0
  i32 Get();
};

struct Obj00694660;
void FUN_00694660(Obj00694660 *o);

// FUNCTION: LEGOBATMAN 0x00692be0
void __fastcall Unk_00692be0(Obj00694660 *o) { FUN_00694660(o); }

// FUNCTION: LEGOBATMAN 0x00692bf0
i32 Unk_00692bf0_s::Get() { return value >= 0; }

// Keeps the accessors above alive and static until their callers are in this
// file.
void Unk_InlineUser_00692ad0(Unk_00692ad0_s **p, i32 *v, u8 **d) {
  v[0] = Unk_00692ad0(p[0]);
  d[0] = Unk_00692ae0(p[1]);
  v[1] = Unk_00692b40(p[2]);
  d[1] = Unk_00692b50(p[3]);
  d[2] = Unk_00692bc0(p[4]);
  v[2] = Unk_00692bd0(p[5]);
  Unk_00692ab0(p[6]);
  Unk_00692ac0(p[7]);
  Unk_00692b20(p[8]);
  Unk_00692b30(p[9]);
  Unk_00692ba0(p[10]);
  Unk_00692bb0(p[11]);
}

// FUNCTION: LEGOBATMAN 0x00692c00
void Unk00692c00Obj::Unk00692c00() {
  PCDeviceSetVertexShader(vertex_shader);
  PCDeviceSetPixelShader(pixel_shader);
}

struct Obj00694660;
void FUN_00694660(Obj00694660 *o);

struct Unk00692f20Slot {
  int marker; // 0x0, < 0 = unused
  int count;  // 0x4
  u32 key;    // 0x8
  char padc[0x5a4 - 0xc];
  void *vertex_shader; // 0x5a4
  void *pixel_shader;  // 0x5a8
  int pad5ac;
};

struct Unk00692f20Mgr {
  char pad0[4];
  Unk00692f20Slot slots[1000];
  int cur;                // 0x163784
  Unk00692f20Slot *bound; // 0x163788
  Obj00694660 *Alloc(int *out_index);
  void DestroyShaders();
  void BindShader(Unk00692f20Slot *slot);
  Unk00692f20Slot *FindShader(const u32 *key);
  void DestroyShader(u32 index);
  Unk00692f20Slot *GetShader(u32 index);
};

struct NuPadUnk006d7400 {
  int pad0;
  char *cur;
  int pad1;
  char *start;
  // The default constructor at 0x006d7400; the name NuPadUnk006d7400 itself
  // belongs to the (pool, size) constructor.
  NuPadUnk006d7400() { Unk006d7400(); }
  void Unk006d7400() throw();
  ~NuPadUnk006d7400() throw();
  void setExternalMemoryPool(void *pool, unsigned long size) throw();
};

struct ShaderManagerHLSL {
  ShaderManagerHLSL(NuPadUnk006d7400 &a) throw();
  void BuildPrecompiledShader(i32 flags, i32 selector, const char *vertex_text,
                              i32 vertex_length, const char *pixel_text,
                              i32 pixel_length);
};

extern ShaderManagerHLSL *g_unk00ad3c1c_sm;

inline void *operator new(size_t, void *p, int) { return p; }

// FUNCTION: LEGOBATMAN 0x00692c20
void Unk_00692c20(void) {}

struct Unk_00692c50_s {
  u8 unk_00[0x4];
  i32 value; // 0x4
  i32 Get();
};

struct NuShaderObject {
  i32 marker;    // 0x0
  i32 ref_count; // 0x4
  void IncRefCount();
  void DecRefCount();
};

// FUNCTION: LEGOBATMAN 0x00692c30
void NuShaderObject::IncRefCount() { ref_count++; }

// FUNCTION: LEGOBATMAN 0x00692c40
void NuShaderObject::DecRefCount() { ref_count--; }

// FUNCTION: LEGOBATMAN 0x00692c50
i32 Unk_00692c50_s::Get() { return value; }

struct Unk_00692c60_s {
  u8 unk_00[0x8];
  i32 value; // 0x8
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x00692c60
i32 *Unk_00692c60_s::Get() { return &value; }

// FUNCTION: LEGOBATMAN 0x00692c70
void FUN_00692c70(char **mem, char *end) {
  NuPadUnk006d7400 a;
  a.setExternalMemoryPool(*mem, end - *mem);
  a.cur = (char *)((unsigned long)(a.cur + 0xf) & 0xfffffff0);
  char *p = a.cur;
  a.cur += 0x1637b0;
  ShaderManagerHLSL *r = p ? new (p, 0) ShaderManagerHLSL(a) : 0;
  *mem += a.cur - a.start;
  g_unk00ad3c1c_sm = r;
}

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOBATMAN 0x00692ce0
extern "C" void NuShaderManagerBuildPrecompiledShader(i32 flags, i32 selector,
                                                      const char *vertex_text,
                                                      i32 vertex_length,
                                                      const char *pixel_text,
                                                      i32 pixel_length) {
  g_unk00ad3c1c_sm->BuildPrecompiledShader(
      flags, selector, vertex_text, vertex_length, pixel_text, pixel_length);
}

// GLOBAL: LEGOBATMAN 0x00969d60
extern char g_unk00969d60[];

// FUNCTION: LEGOBATMAN 0x00692da0
void Unk_00692da0(const char *src) { strcpy(g_unk00969d60, src); }

// FUNCTION: LEGOBATMAN 0x00692dc0
void __stdcall Unk_00692dc0(i32 a, i32 b, i32 c) {}

// FUNCTION: LEGOBATMAN 0x00692dd0
void __stdcall ReleaseShader(Unk00693010Shader *shader) { --shader->ref_count; }

// FUNCTION: LEGOBATMAN 0x00692de0
void Unk00692f20Mgr::DestroyShaders() {
  Unk00692f20Slot *slot = slots;
  for (i32 i = 0; i < 1000; ++i, ++slot) {
    if (slot->marker >= 0) {
      FUN_00694660((Obj00694660 *)slot);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00692e10
void Unk00692f20Mgr::DestroyShader(u32 index) {
  if (index <= 999) {
    Unk00692f20Slot *slot = &slots[index];
    if (slot->marker >= 0) {
      FUN_00694660((Obj00694660 *)slot);
    }
  }
}

struct Unk_00692e40_s {
  u8 unk_00[0x163788];
  i32 value; // 0x163788
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x00692e40
void Unk_00692e40_s::Set(i32 v) { value = v; }

struct Unk_00692e50_s {
  u8 unk_00[0x163788];
  i32 value; // 0x163788
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00692e50
i32 Unk_00692e50_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00692e60
Unk00692f20Slot *Unk00692f20Mgr::GetShader(u32 index) {
  if (index <= 1000) {
    return &slots[index];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00692e80
void Unk00692f20Mgr::BindShader(Unk00692f20Slot *slot) {
  if (bound == slot) {
    return;
  }
  bound = slot;
  if (slot != 0) {
    PCDeviceSetVertexShader(slot->vertex_shader);
    PCDeviceSetPixelShader(slot->pixel_shader);
  }
}

// GLOBAL: LEGOBATMAN 0x00969f00
extern f32 g_unk00969f00;

// FUNCTION: LEGOBATMAN 0x00692ec0
void Unk_00692ec0(f32 value) { g_unk00969f00 = value; }

// FUNCTION: LEGOBATMAN 0x00692ed0
f32 Unk_00692ed0(void) { return g_unk00969f00; }

// FUNCTION: LEGOBATMAN 0x00692ee0
Unk00692f20Slot *Unk00692f20Mgr::FindShader(const u32 *key) {
  for (i32 i = 0; i < 1000; ++i) {
    if (*key == slots[i].key) {
      return &slots[i];
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00692f20
Obj00694660 *Unk00692f20Mgr::Alloc(int *out_index) {
  i32 i;
  for (i = cur + 1; i < 1000; ++i) {
    if (slots[i].count <= 0) {
      cur = i;
      FUN_00694660((Obj00694660 *)&slots[i]);
      *out_index = i;
      return (Obj00694660 *)&slots[i];
    }
  }
  for (i = 0; i < cur; ++i) {
    if (slots[i].count <= 0) {
      cur = i;
      FUN_00694660((Obj00694660 *)&slots[i]);
      *out_index = i;
      return (Obj00694660 *)&slots[i];
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00692fa0
static __declspec(noinline) void Unk_00692fa0(NUVEC4 *out, f32 x, f32 y, f32 z,
                                              f32 w) {
  out->x = x;
  out->y = y;
  out->z = z;
  out->w = w;
}

// Keeps Unk_00692fa0 alive and static: it has no direct caller in the exe.
void Unk_InlineUser_00692fa0(NUVEC4 *out, f32 *v) {
  Unk_00692fa0(out, v[0], v[1], v[2], v[3]);
  Unk_00692fa0(out + 1, v[4], v[5], v[6], v[7]);
}

// FUNCTION: LEGOBATMAN 0x00692fc0
void FUN_00692fc0(void) {
  ((Unk00692f20Mgr *)g_unk00ad3c1c_sm)->DestroyShaders();
  g_unk00ad3c1c_sm = 0;
}

// FUNCTION: LEGOBATMAN 0x00693000
void Unk_00693000(void) {}

// FUNCTION: LEGOBATMAN 0x00693010
void NuShaderManagerReleaseShader(Unk00693010Shader *shader) {
  --shader->ref_count;
}

extern char *g_unk00ad3c1c;

// FUNCTION: LEGOBATMAN 0x00693050
void FUN_00693050(u32 index) {
  if (index <= 999) {
    i32 *slot = (i32 *)(g_unk00ad3c1c + index * 0x5b0 + 4);
    if (*slot >= 0)
      FUN_00694660((Obj00694660 *)slot);
  }
}

// FUNCTION: LEGOBATMAN 0x00693020
void FUN_00693020(void) {
  ((Unk00692f20Mgr *)g_unk00ad3c1c_sm)->DestroyShaders();
}

// FUNCTION: LEGOBATMAN 0x00693080
void FUN_00693080(i32 value) {
  *(i32 *)((char *)g_unk00ad3c1c_sm + 0x163788) = value;
}

extern f32 g_nuvec4Unk00969f00;

extern char *g_unk00ad3c1c;
// FUNCTION: LEGOBATMAN 0x006930a0
char *FUN_006930a0(void) { return *(char **)(g_unk00ad3c1c + 0x163788); }

struct Unk006954e0Obj {
  void FUN_006954e0(i32 a, i32 b);
};

// FUNCTION: LEGOBATMAN 0x00692d10
void FUN_00692d10(i32 id, void *data) {
  ((Unk006954e0Obj *)g_unk00ad3c1c)->FUN_006954e0(id, (i32)data);
}

struct Unk00695610Obj {
  void FUN_00695610(i32 a, i32 b, i32 c);
};

// FUNCTION: LEGOBATMAN 0x00692d30
void FUN_00692d30(i32 a, i32 b, i32 c) {
  ((Unk00695610Obj *)g_unk00ad3c1c)->FUN_00695610(a, b, c);
}

struct Unk00695760Obj {
  void FUN_00695760(i32 a, i32 b, i32 c, i32 d);
};

// FUNCTION: LEGOBATMAN 0x00692d50
void FUN_00692d50(i32 a, i32 b, i32 c, i32 d) {
  ((Unk00695760Obj *)g_unk00ad3c1c)->FUN_00695760(a, b, c, d);
}

struct Unk00695920Obj {
  void FUN_00695920(i32 a, i32 b, i32 c, i32 d);
};

// FUNCTION: LEGOBATMAN 0x00692d70
void FUN_00692d70(i32 a, i32 b, i32 c, i32 d) {
  ((Unk00695920Obj *)g_unk00ad3c1c)->FUN_00695920(a, b, c, d);
}

// FUNCTION: LEGOBATMAN 0x00692d90
char *FUN_00692d90(void) { return g_unk00ad3c1c; }

// FUNCTION: LEGOBATMAN 0x006930b0
char *Unk_006930b0(u32 index) {
  if (index <= 1000) {
    return g_unk00ad3c1c + index * 0x5b0 + 4;
  }
  return 0;
}

struct ShaderPair {
  char pad0[0x5a4];
  void *vs;
  void *ps;
};
struct RenderState {
  char pad0[0x163788];
  ShaderPair *cur;
};

extern "C" void PCDeviceSetVertexShader(void *shader);
extern "C" void PCDeviceSetPixelShader(void *shader);
// FUNCTION: LEGOBATMAN 0x006930d0
void FUN_006930d0(ShaderPair *s) {
  RenderState *r = (RenderState *)g_unk00ad3c1c;
  if (r->cur != s) {
    r->cur = s;
    if (s) {
      PCDeviceSetVertexShader(s->vs);
      PCDeviceSetPixelShader(s->ps);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00693110
void Unk_00693110(f32 value) { g_unk00969f00 = value; }

// FUNCTION: LEGOBATMAN 0x00693120
f32 NuVec4Unk00969f00(void) { return g_nuvec4Unk00969f00; }

struct PcShaderSlotsView {
  void *Retrieve(const void *desc, const void *mtl, i32 a, i32 b, bool c);
};
extern PcShaderSlotsView *PCShaderSlots;

struct nushadermtldesc_s;
struct numtl_s;
struct ShaderSlotEntry {
  i32 unk0;
  i32 refcount;
  u32 key;
  char pad[0x5b0 - 12];
};
class ShaderSlotsRetr {
public:
  virtual void v0();
  virtual bool v1(ShaderMtlDescFilter *filter, char c, ShaderSlotEntry *slot,
                  u32 key);
  virtual void v2(nushadermtldesc_s const *desc, numtl_s const *mtl);
  ShaderSlotEntry entries[1000];
  ShaderSlotEntry *FUN_00692f20(u32 *out);
  ShaderSlotEntry *Retrieve(nushadermtldesc_s const *desc, numtl_s const *mtl,
                            i32 a, i32 b, char c);
};
void FUN_00693c70(u32 *key, ShaderMtlDescFilter *filter, i32 c);

// FUNCTION: LEGOBATMAN 0x00693130
ShaderSlotEntry *ShaderSlotsRetr::Retrieve(nushadermtldesc_s const *desc,
                                           numtl_s const *mtl, i32 a, i32 b,
                                           char c) {
  ShaderSlotsRetr *self = this;
  self->v2(desc, mtl);
  ShaderMtlDescFilter filter(desc, mtl, a, b);
  u32 key = 0;
  u32 out;
  ShaderSlotEntry *slot;
  i32 i;
  FUN_00693c70(&key, &filter, c != 0);
  for (i = 0; i < 1000; i++) {
    if (key == self->entries[i].key) {
      slot = &self->entries[i];
      if (slot) {
        slot->refcount++;
        return slot;
      }
      break;
    }
  }
  slot = self->FUN_00692f20(&out);
  if (self->v1(&filter, c, slot, out)) {
    slot->refcount++;
    return slot;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00693200
extern "C" void *NuShaderManagerRetrieveShader(const void *desc,
                                               const void *material) {
  return PCShaderSlots->Retrieve(desc, material, 0, 0, false);
}

// FUNCTION: LEGOBATMAN 0x00693220
extern "C" void *NuShaderManagerRetrieveShaderVariant(const void *desc,
                                                      const void *material,
                                                      i32 variant) {
  return PCShaderSlots->Retrieve(desc, material, variant, 0, false);
}
