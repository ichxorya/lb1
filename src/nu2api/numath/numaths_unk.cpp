// nu2api/numath/numaths_unk.cpp: the TU after the nutrig_gen.cpp anchor
// (0x006900c0); NuVecMag is inlined into NuVecDist, so they share it.

#include "../nu2api_types.h"
#include "../nucore/nufile.h"
#include "nufloat.h"
#include "numath.h"
#include "numath_types.h"
#include "nutrig.h"
#include "nuvec4.h"

// Same-TU copy: NuVecDist only matches with this inlined, not hand-expanded.
static void NuVecSub(nuvec_s *v, nuvec_s *v0, nuvec_s *v1) {
  v->x = v0->x - v1->x;
  v->y = v0->y - v1->y;
  v->z = v0->z - v1->z;
}

// FUNCTION: LEGOBATMAN 0x006903d0
f32 NuVecMag(nuvec_s *v) {
  f32 sqr = v->x * v->x + v->y * v->y + v->z * v->z;
  return NuFsqrt(sqr);
}

// FUNCTION: LEGOBATMAN 0x00690410
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d) {
  nuvec_s dist;
  if (d) {
    NuVecSub(d, v0, v1);
    return NuVecMag(d);
  }
  NuVecSub(&dist, v0, v1);
  return NuVecMag(&dist);
}

#include <stddef.h>

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x006904d0
f32 NuVecXZDist(NUVEC *v0, NUVEC *v1, NUVEC *d) {
  NUVEC dist;

  if (d != NULL) {
    d->x = v0->x - v1->x;
    d->y = 0.0f;
    d->z = v0->z - v1->z;
    return NuVecMag(d);
  } else {
    dist.x = v0->x - v1->x;
    dist.y = 0.0f;
    dist.z = v0->z - v1->z;
    return NuVecMag(&dist);
  }
}

static void NuVecCross(NUVEC *out, const NUVEC *left, const NUVEC *right) {
  f32 y;
  f32 z;

  y = (left->z * right->x) - (left->x * right->z);
  z = left->x * right->y - left->y * right->x;
  out->x = left->y * right->z - left->z * right->y;
  out->y = y;
  out->z = z;
}

static f32 NuMtxDet3(NUMTX *m) {
  return m->m00 * (m->m11 * m->m22 - m->m12 * m->m21) -
         m->m01 * (m->m10 * m->m22 - m->m12 * m->m20) +
         m->m02 * (m->m10 * m->m21 - m->m11 * m->m20);
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00690570
i32 NuLineLineIntersect(NUVEC *pnt0, NUVEC *v0, NUVEC *pnt1, NUVEC *v1, f32 *s,
                        f32 *t) {
  f32 *t_local = t;
  NUVEC cross;
  NUVEC *v0_local = v0;
  f32 len;
  f32 inv_len;
  NUMTX m;

  NuVecCross(&cross, v0_local, v1);
  len = NuVecMag(&cross);

  if (len == 0.0f) {
    inv_len = 0.0f;
  } else {
    inv_len = 1.0f / len;
  }

  inv_len *= inv_len;

  m.m00 = pnt1->x - pnt0->x;
  m.m01 = pnt1->y - pnt0->y;
  m.m02 = pnt1->z - pnt0->z;

  m.m10 = v1->x;
  m.m11 = v1->y;
  m.m12 = v1->z;

  m.m20 = cross.x;
  m.m21 = cross.y;
  m.m22 = cross.z;

  *s = NuMtxDet3(&m) * inv_len;

  m.m10 = v0_local->x;
  m.m11 = v0_local->y;
  m.m12 = v0_local->z;

  *t_local = NuMtxDet3(&m) * inv_len;

  if (inv_len != 0.0f) {
    return 1;
  }

  return 0;
}

// Same bytes as 0x00684810, so the linker folds the two (/OPT:ICF).
// BoundingBoxToLine only schedules its second call right when the body is in
// this file.
__declspec(noinline) void NuVecInvMtxTransform(NUVEC *out, NUVEC *v, NUMTX *m) {
  f32 x = v->x - m->m30;
  f32 y = v->y - m->m31;
  f32 z = v->z - m->m32;
  out->x = x * m->m00 + y * m->m01 + z * m->m02;
  out->y = x * m->m10 + y * m->m11 + z * m->m12;
  out->z = x * m->m20 + y * m->m21 + z * m->m22;
}
i32 NuPointRelToBoundingBox(NUVEC *point, NUVEC *maximum, NUVEC *minimum);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
void NuClipXPlane(NUVEC *out, NUVEC *point, NUVEC *direction, f32 *plane);
void NuClipYPlane(NUVEC *out, NUVEC *point, NUVEC *direction, f32 *plane);
void NuClipZPlane(NUVEC *out, NUVEC *point, NUVEC *direction, f32 *plane);
// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00690740
i32 BoundingBoxToLine(NUVEC *minimum, NUVEC *maximum, NUMTX *matrix,
                      NUVEC *start, NUVEC *end, f32 expansion,
                      NUVEC *intersection) {
  NUVEC a;
  NUVEC direction;
  NUVEC hit;
  NUVEC lo;
  NUVEC hi;
  i32 ca;
  i32 cb;
  lo.x = minimum->x - expansion;
  lo.y = minimum->y - expansion;
  lo.z = minimum->z - expansion;
  hi.x = maximum->x + expansion;
  hi.y = maximum->y + expansion;
  hi.z = maximum->z + expansion;
  NuVecInvMtxTransform(&a, start, matrix);
  ca = NuPointRelToBoundingBox(&a, &hi, &lo);
  if (!ca && !intersection) {
    return 1;
  }
  NuVecInvMtxTransform(&hit, end, matrix);
  cb = NuPointRelToBoundingBox(&hit, &hi, &lo);
  if (!cb && !intersection) {
    return 1;
  }
  if (!ca && !cb) {
    if (intersection) {
      intersection->z = intersection->y = intersection->x = 0.0f;
    }
    return 1;
  }
  if (ca & cb) {
    return 0;
  }
  NuVecSub(&direction, &hit, &a);
  NuVecNorm(&direction, &direction);
  if (ca & 1) {
    NuClipXPlane(&hit, &a, &direction, &hi.x);
    if (hit.y < hi.y && hit.y > lo.y && hit.z < hi.z && hit.z > lo.z) {
      if (intersection) {
        *intersection = hit;
      }
      return 1;
    }
  } else if (ca & 8) {
    NuClipXPlane(&hit, &a, &direction, &lo.x);
    if (hit.y < hi.y && hit.y > lo.y && hit.z < hi.z && hit.z > lo.z) {
      if (intersection) {
        *intersection = hit;
      }
      return 1;
    }
  }
  if (ca & 2) {
    NuClipYPlane(&hit, &a, &direction, &hi.y);
    if (hit.x < hi.x && hit.x > lo.x && hit.z < hi.z && hit.z > lo.z) {
      if (intersection) {
        *intersection = hit;
      }
      return 1;
    }
  } else if (ca & 16) {
    NuClipYPlane(&hit, &a, &direction, &lo.y);
    if (hit.x < hi.x && hit.x > lo.x && hit.z < hi.z && hit.z > lo.z) {
      if (intersection) {
        *intersection = hit;
      }
      return 1;
    }
  }
  if (ca & 4) {
    NuClipZPlane(&hit, &a, &direction, &hi.z);
    if (hit.x < hi.x && hit.x > lo.x && hit.y < hi.y && hit.y > lo.y) {
      if (intersection) {
        *intersection = hit;
      }
      return 1;
    }
  } else if (ca & 32) {
    NuClipZPlane(&hit, &a, &direction, &lo.z);
    if (hit.x < hi.x && hit.x > lo.x && hit.y < hi.y && hit.y > lo.y) {
      if (intersection) {
        *intersection = hit;
      }
      return 1;
    }
  }
  return 0;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00690bc0
extern "C" i32 NuVecCompareTolerance(NUVEC *a, NUVEC *b, f32 tolerance) {
  NUVEC diff;
  NuVecSub(&diff, a, b);
  if (NuVecMag(&diff) > tolerance) {
    return 0;
  }
  return 1;
}

// from saga-pc nu2api/numath_includes.cpp
static __inline f32 NuHalfToFloat(i16 value) {
  u16 bits = (u16)value;

  union {
    u32 bits;
    f32 value;
  } packed;

  if (bits == 0) {
    return 0.0f;
  }
  packed.bits = ((u32)(bits >> 15) << 31) |
                ((u32)(((bits >> 10) & 31) + 112) << 23) |
                ((u32)(bits & 0x3ff) << 13);
  return packed.value;
}

struct NUHALFVEC4 {
  i16 x, y, z, w;
};

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00690c90
void NuHalfVec4ToNuVec4(NUHALFVEC4 *v, NUVEC4 *out) {
  out->x = NuHalfToFloat(v->x);
  out->y = NuHalfToFloat(v->y);
  out->z = NuHalfToFloat(v->z);
  out->w = NuHalfToFloat(v->w);
}

typedef i32 NUANG;

void NuMtxVecToEulerXYZ(NUVEC *, NUVEC *, NUANG *, NUANG *, NUANG *);

#include "./nutrig_unk.h"

static __inline void NuMtxRotateAng(NUANG angle, f32 x, f32 z, f32 *rx,
                                    f32 *rz) {
  f32 sine = NuSinApprox(angle);
  f32 cosine = NuSinApprox(angle + 0x4000);
  *rx = x * cosine - z * sine;
  *rz = x * sine + z * cosine;
}

// FUNCTION: LEGOBATMAN 0x00690dc0
void NuMtxVecToEulerXYZ(NUVEC *XVec, NUVEC *ZVec, NUANG *x, NUANG *y,
                        NUANG *z) {
  NUVEC XVec2;
  NUVEC ZVec2;
  *z = NuAtan2D(XVec->y, XVec->x);
  NuMtxRotateAng(-*z, XVec->x, XVec->y, &XVec2.x, &XVec2.y);
  XVec2.z = XVec->z;
  NuMtxRotateAng(-*z, ZVec->x, ZVec->y, &ZVec2.x, &ZVec2.y);
  ZVec2.z = ZVec->z;
  *y = -NuAtan2D(XVec2.z, XVec2.x);
  NuMtxRotateAng(*y, ZVec2.x, ZVec2.z, &ZVec2.x, &ZVec2.z);
  *x = -NuAtan2D(ZVec2.y, ZVec2.z);
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00690ee0
void NuMtxGetEulerXYZ(NUMTX *matrix, NUANG *x, NUANG *y, NUANG *z) {
  NUVEC x_vector;
  NUVEC z_vector;
  x_vector.x = matrix->m00;
  x_vector.y = matrix->m01;
  x_vector.z = matrix->m02;
  z_vector.x = matrix->m20;
  z_vector.y = matrix->m21;
  z_vector.z = matrix->m22;
  NuMtxVecToEulerXYZ(&x_vector, &z_vector, x, y, z);
}

i16 NuASin(f32);

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00690f40
extern "C" void NuEulerXYZFromQuat(NUANG *x, NUANG *y, NUANG *z,
                                   NUQUAT *input) {
  NUQUAT q = *input;
  f32 sin_y = -2.0f * (q.x * q.z - q.w * q.y);
  if (sin_y < -1.0f) {
    sin_y = -1.0f;
  }
  if (sin_y > 1.0f) {
    sin_y = 1.0f;
  }

  *y = NuASin(sin_y);
  *x = NuAtan2D(2.0f * (q.y * q.z + q.w * q.x),
                q.w * q.w - q.x * q.x - q.y * q.y + q.z * q.z);
  *z = NuAtan2D(2.0f * (q.x * q.y + q.w * q.z),
                q.w * q.w + q.x * q.x - q.y * q.y - q.z * q.z);
}

#include "nuplane.h"

i32 NuPtInPolyXZ(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2);

i32 NuPtInPolyZX(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2);

i32 NuPtInPolyYX(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2);

i32 NuPtInPolyXY(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2);

i32 NuPtInPolyZY(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2);

i32 NuPtInPolyYZ(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2);

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00691070
i32 NuPtInPoly(NUVEC *pnt, NUVEC *t0, NUVEC *t1, NUVEC *t2, NUPLANE *plane) {
  union {
    f32 value;
    u32 bits;
  } magnitude;

  f32 abs_a;
  f32 abs_b;
  f32 abs_c;
  magnitude.value = plane->a;
  magnitude.bits &= 0x7fffffff;
  abs_a = magnitude.value;
  magnitude.value = plane->b;
  magnitude.bits &= 0x7fffffff;
  abs_b = magnitude.value;
  magnitude.value = plane->c;
  magnitude.bits &= 0x7fffffff;
  abs_c = magnitude.value;
  if (abs_a > abs_b) {
    if (abs_a > abs_c) {
      if (plane->a <= 0.0f) {
        return NuPtInPolyYZ(pnt, t0, t1, t2);
      }
      return NuPtInPolyZY(pnt, t0, t1, t2);
    }
    if (plane->c <= 0.0f) {
      return NuPtInPolyXY(pnt, t0, t1, t2);
    }
    return NuPtInPolyYX(pnt, t0, t1, t2);
  }
  if (abs_b > abs_c) {
    if (plane->b <= 0.0f) {
      return NuPtInPolyZX(pnt, t0, t1, t2);
    }
    return NuPtInPolyXZ(pnt, t0, t1, t2);
  }
  if (plane->c <= 0.0f) {
    return NuPtInPolyXY(pnt, t0, t1, t2);
  }
  return NuPtInPolyYX(pnt, t0, t1, t2);
}

void NuVecCross(NUVEC *dst, const NUVEC *a, const NUVEC *b);

f32 NuVecDot(NUVEC *a, NUVEC *b);

// from saga-pc nu2api/numath_includes.cpp

void NuVecScale(NUVEC *dst, NUVEC *src, f32 scale);

void NuVecAdd(NUVEC *dst, const NUVEC *a, const NUVEC *b);

f32 NuVecDistSqr(NUVEC *v0, NUVEC *v1, NUVEC *delta);

// Inline copies of NuFdiv (nuinline_unk.h, which clashes with this file),
// NuVecScale, NuVecDot and NuVecAdd (nuvec_unk.cpp) for the function below,
// which has them inlined.
static inline f32 NuFdivInline(f32 a, f32 b) {
  if (a == 0.0f || b == 0.0f)
    return 0.0f;
  return a / b;
}

static inline void NuVecScaleInline(NUVEC *out, NUVEC *v, f32 s) {
  out->x = v->x * s;
  out->y = v->y * s;
  out->z = v->z * s;
}

static inline f32 NuVecDotInline(NUVEC *a, NUVEC *b) {
  return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void NuVecAddInline(NUVEC *out, NUVEC *a, NUVEC *b) {
  out->x = a->x + b->x;
  out->y = a->y + b->y;
  out->z = a->z + b->z;
}

// FUNCTION: LEGOBATMAN 0x00691210
f32 NuLineSegToPointDistSqrEx(NUVEC *start, NUVEC *end, NUVEC *point,
                              NUVEC *closest) {
  NUVEC s_to_e;
  f32 len;
  NUVEC pnt_to_s;
  f32 dot;
  f32 dist;

  NuVecSub(&s_to_e, end, start);
  len = NuVecMag(&s_to_e);

  NuVecScaleInline(&s_to_e, &s_to_e, NuFdivInline(1.0f, len));

  NuVecSub(&pnt_to_s, point, start);
  dot = NuVecDotInline(&s_to_e, &pnt_to_s);

  if (dot <= 0.0f) {
    s_to_e = *start;
  } else if (dot >= len) {
    s_to_e = *end;
  } else {
    NuVecScaleInline(&s_to_e, &s_to_e, dot);
    NuVecAddInline(&s_to_e, &s_to_e, start);
  }

  dist = NuVecDistSqr(&s_to_e, point, &pnt_to_s);

  if (closest != NULL) {
    *closest = s_to_e;
  }

  return dist;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x006913f0
f32 NuInfiniteLineToPointDistSqrEx(NUVEC *start, NUVEC *end, NUVEC *point,
                                   NUVEC *closest) {
  f32 length;
  f32 projection;
  f32 distance;
  NUVEC direction;
  NUVEC relative;
  NuVecSub(&direction, end, start);
  length = NuFsqrt(direction.y * direction.y + direction.x * direction.x +
                   direction.z * direction.z);
  length = 1.0f / length;
  direction.x *= length;
  direction.y *= length;
  direction.z *= length;
  NuVecSub(&relative, point, start);
  projection = relative.x * direction.x + relative.y * direction.y +
               relative.z * direction.z;
  direction.x *= projection;
  direction.y *= projection;
  direction.z *= projection;
  direction.x += start->x;
  direction.y += start->y;
  direction.z += start->z;
  distance = NuVecDistSqr(&direction, point, &relative);
  if (closest != NULL) {
    *closest = direction;
  }
  return distance;
}

// FUNCTION: LEGOBATMAN 0x00691540
f32 FUN_00691540(NUVEC *start, NUVEC *end, NUVEC *point) {
  return NuInfiniteLineToPointDistSqrEx(start, end, point, NULL);
}

// FUNCTION: LEGOBATMAN 0x00691560
extern "C" f32 NuLineToLineDist(NUVEC *a, NUVEC *b, NUVEC *c, NUVEC *d) {
  NUVEC offset;
  NUVEC first;
  NUVEC second;
  NUVEC normal;
  f32 dot;
  NuVecSub(&offset, c, a);
  NuVecSub(&first, b, a);
  NuVecSub(&second, d, c);
  normal.x = first.y * second.z - first.z * second.y;
  normal.y = first.z * second.x - first.x * second.z;
  normal.z = first.x * second.y - first.y * second.x;
  dot = offset.x * normal.x + offset.y * normal.y + offset.z * normal.z;
  return dot / NuFsqrt(normal.x * normal.x + normal.y * normal.y +
                       normal.z * normal.z);
}

int NuFileWrite(int file, void *data, int size);
extern "C" i32 nugraphFileLoadGraphOnlyToFile(nugraph_s *graph, i32 file);

// Inlined into nugraphFileSaveGraphOnly; its own copy is in nugraph_gen.cpp.
static i32 nugraphFileSaveGraphOnlyToFile(nugraph_s *graph, i32 file) {
  i32 version = 2;
  if (file != 0) {
    NuFileWrite(file, &version, sizeof(version));
    NuFileWrite(file, graph, sizeof(*graph));
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00691680
extern "C" i32 nugraphFileSaveGraphOnly(nugraph_s *graph, char *filename) {
  i32 result = 0;
  i32 file = NuFileOpen(filename, 1);
  if (file != 0) {
    result = nugraphFileSaveGraphOnlyToFile(graph, file);
    NuFileClose(file);
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x006916d0
extern "C" i32 nugraphFileLoadGraphOnly(nugraph_s *graph, char *filename) {
  i32 result = 0;
  i32 file = NuFileOpen(filename, 0);
  if (file != 0) {
    result = nugraphFileLoadGraphOnlyToFile(graph, file);
    NuFileClose(file);
  }
  return result;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00691710
f32 NuAtan2(f32 x, f32 y) { return (f32)(NuAtan2D(x, y) * PCAtan2RadianScale); }

i32 NuPlnLine(NUPLANE *plane, NUVEC *s, NUVEC *e, NUVEC *out);

f32 NuLog10(f32 x);
f32 NuExp10(f32 x);
// FUNCTION: LEGOBATMAN 0x00691750
f32 NuPow(f32 x, f32 y) {
  if (x == 0.0f) {
    return 0.0f;
  }
  return NuExp10(NuLog10(x) * y);
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00691790
void NuMtxGetPerspectiveD3D(NUMTX *mtx, f32 *fovy, f32 *aspect, f32 *zNear,
                            f32 *zFar) {
  f32 Q = mtx->m22;
  *zNear = -mtx->m32 / Q;
  *zFar = (*zNear * Q) / (Q - 1.0f);
  *aspect = mtx->m11 / mtx->m00;
  f32 angle = NuAtan2D(1.0f / mtx->m11, 1.0f);
  f32 degrees = angle * 9.58738019107841e-05;
  *fovy = (degrees * 360.0f) / 3.1415927410125732;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00691820
extern "C" void NuMtxGetPerspectivePS3(NUMTX *mtx, f32 *fovy, f32 *aspect,
                                       f32 *zNear, f32 *zFar) {
  f32 Q = mtx->m22;
  f32 B = mtx->m32;

  *zNear = -B / (Q + 1.0f);
  *zFar = (*zNear * B) / (*zNear * 2.0f + B);
  *aspect = mtx->m11 / mtx->m00;
  f32 angle = NuAtan2D(1.0f / mtx->m11, 1.0f);
  f32 degrees = angle * 9.58738019107841e-05;
  *fovy = (degrees * 360.0f) / 3.1415927410125732;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x006918c0
extern "C" void NuMtxGetPerspectiveOGL(NUMTX *mtx, f32 *fovy, f32 *aspect,
                                       f32 *zNear, f32 *zFar) {
  f32 depth = mtx->m22;
  *zNear = 2.0f * depth / mtx->m32 - 1.0f;
  *zFar = (*zNear * depth) / (depth - 1.0f);
  *aspect = mtx->m11 / mtx->m00;
  f32 angle = NuAtan2D(1.0f / mtx->m11, 1.0f);
  f32 degrees = angle * 9.58738019107841e-05;
  *fovy = (degrees * 360.0f) / 3.1415927410125732;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00691950
extern "C" void NuMtxGetPerspectiveBlend(NUMTX *mtx, f32 *fovy, f32 *aspect,
                                         f32 *zNear, f32 *zFar) {
  f32 Q = (mtx->m22 + 1.0f) * 0.5f;
  *zNear = -(mtx->m32 * 0.5f) / Q;
  *zFar = (*zNear * Q) / (Q - 1.0f);
  *aspect = mtx->m11 / mtx->m00;
  f32 angle = NuAtan2D(1.0f / mtx->m11, 1.0f);
  f32 degrees = angle * 9.58738019107841e-05;
  *fovy = (degrees * 360.0f) / 3.1415927410125732;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x006919f0
extern "C" i32 NuPlnLine2(NUPLANE *plane, NUVEC *a, NUVEC *b, NUVEC *c,
                          NUVEC *start, NUVEC *end, NUVEC *out, f32 *distance,
                          f32 *fraction) {
  if (NuPlnLine(plane, start, end, out)) {
    if (NuPtInPoly(out, a, b, c, plane)) {
      if (distance != NULL || fraction != NULL) {
        f32 hit_distance;
        f32 line_length;
        NUVEC delta;
        NUVEC line;
        NuVecSub(&delta, out, start);
        hit_distance = NuVecMag(&delta);
        if (distance != NULL) {
          *distance = hit_distance;
        }
        if (fraction != NULL) {
          NuVecSub(&line, end, start);
          line_length = NuVecMag(&line);
          *fraction = hit_distance / line_length;
        }
      }
      return 1;
    }
  }
  return 0;
}
