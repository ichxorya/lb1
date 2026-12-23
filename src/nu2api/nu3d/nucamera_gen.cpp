// nu2api/nu3d/nucamera_gen.cpp: __FILE__ anchor at 0x007151e0
// (NuCameraDestroy).

#include "../nu2api_types.h"
#include "../numath/nufloat.h"
#include "../numath/numtx.h"
#include "../numath/nuvec.h"
#include "nu3d_types.h"

#include "nucamera.h"

void NuMtxSetIdentity(NUMTX *m);
extern "C" void *NuMemAllocFn(int size, const char *file, int line);

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

// FUNCTION: LEGOBATMAN 0x00715180
NUCAMERA *NuCameraCreate() {
  NUCAMERA *cam = (NUCAMERA *)NuMemAllocFn(sizeof(NUCAMERA), __FILE__, 0x12a);

  NuMtxSetIdentity(&cam->mtx);

  cam->fov = 0.75f;
  cam->unknown_44 = 0.0f;
  cam->near_clip = 0.15f;
  cam->portal_nearclip = 0.0f;
  cam->far_clip = 10000.0f;
  cam->aspect = 0.75f;
  cam->scale.z = 1.0f;
  cam->scale.y = 1.0f;
  cam->scale.x = 1.0f;
  cam->far_clip_override = 0.0f;
  cam->near_clip_override = 0.0f;

  return cam;
}

// FUNCTION: LEGOBATMAN 0x007151e0
void NuCameraDestroy(NUCAMERA *camera) {
  if (camera != 0) {
    NuMemFreeFn(camera, __FILE__, 0x147);
  }
}

#include "../numath/nuvec4.h"

#include "nugscn_unk.h"

// TCS layout, from saga-pc nu2api/nu3d_includes.cpp
typedef struct nuvisiboxtreenode_s { // size 0x20
  NUVEC minimum;                     // 0x00
  NUVEC maximum;                     // 0x0c
  u16 children[2];                   // 0x18
  u16 instance_count;                // 0x1c
  u16 first_instance;                // 0x1e
} NUVISIBOXTREENODE;

// TCS layout, from saga-pc nu2api/nu3d_includes.cpp
typedef struct nuvisiboxtree_s { // size 0x1c
  u32 unknown_00;                // 0x00
  u32 root_count;                // 0x04
  u32 *roots;                    // 0x08
  f32 *far_clip;                 // 0x0c
  u16 *instances;                // 0x10
  u32 unknown_14;                // 0x14
  NUVISIBOXTREENODE *nodes;      // 0x18
} NUVISIBOXTREE;

i32 NuCameraClipTestExtents(NUVEC *, NUVEC *, NUMTX *, f32, i32);

f32 NuAtan2DAF(f32 dx, f32 dy);

#include <float.h>
#include <stddef.h>
#include <string.h>

extern NUMTX vpc_sci_mtx;

extern NUMTX vpc_vport_mtx;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct nucamerareflect_s { // size 0x84
  u32 unknown_00;                  // 0x00
  NUMTX mtx;                       // 0x04
  u32 unknown_44[16];              // 0x44
} NUCAMERAREFLECT;

void NuCameraSet(NUCAMERA *camera);

extern NUCAMERAREFLECT global_reflect;

struct Unk7162f0Block {
  u32 d[27];
};
extern Unk7162f0Block g_unk029f3d20;

struct CamProjView {
  char pad0[0x40];
  f32 m[16];
  u32 flags;
  f32 near_z;
  f32 far_z;
  f32 f8c;
  f32 f90;
};
struct CamSrcView {
  char pad0[0x40];
  f32 fov;
  f32 pad44;
  f32 aspect;
};
extern "C" void *FUN_0073cb80(void *p, int v, u32 n);
#include "../numath/nutrig_unk.h"
extern double g_unk00851018;
extern double g_unk008543d8;
extern double g_unk00852290;
extern double g_unk0085ca08;
extern NUMTX g_unk02a10b60;
void FUN_006922f0(NUMTX *m, NUMTX *m0);
void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);

// FUNCTION: LEGOBATMAN 0x00715200
void FUN_00715200(CamProjView *c, CamSrcView *src, int skip) {
  if (!skip || !(c->flags & 1)) {
    f32 a = c->near_z;
    c->flags |= 1;
    f32 b = c->far_z;
    f32 h = src->fov * g_unk00851018;
    i32 ang = (i32)(h * g_unk008543d8);
    f32 cs = NuSinApprox(ang + 0x4000);
    f32 s = cs / NuSinApprox(ang);
    f32 x = c->f8c * src->aspect * s;
    f32 y = s * c->f90;
    FUN_0073cb80(&c->m[0], 0, 0x40);
    c->m[0] = x;
    c->m[5] = y;
    c->m[10] = g_unk00852290 / (a - b);
    c->m[11] = 1.0f;
    c->m[14] = (b * g_unk0085ca08) / (a - b);
  }
  FUN_006922f0(&g_unk02a10b60, (NUMTX *)src);
  NuMtxMulVU0((NUMTX *)c, &g_unk02a10b60, (NUMTX *)&c->m[0]);
}

// GLOBAL: LEGOBATMAN 0x009a1e48
extern i32 g_unk009a1e48;
// GLOBAL: LEGOBATMAN 0x009a1e4c
extern i32 g_unk009a1e4c;
// GLOBAL: LEGOBATMAN 0x029f3f74
extern i32 g_unk029f3f74;
// GLOBAL: LEGOBATMAN 0x029f3f78
extern i32 g_unk029f3f78;
// GLOBAL: LEGOBATMAN 0x009a6f10
extern NUMTX g_unk009a6f10;
// GLOBAL: LEGOBATMAN 0x029e3c70
extern f32 g_unk029e3c70[16];
// GLOBAL: LEGOBATMAN 0x029e3cb0
extern f32 g_unk029e3cb0[16];
// GLOBAL: LEGOBATMAN 0x029e3cf0
extern f32 g_unk029e3cf0[16];
// GLOBAL: LEGOBATMAN 0x029e3d40
extern f32 g_unk029e3d40[16];
// GLOBAL: LEGOBATMAN 0x029e3d80
extern f32 g_unk029e3d80[16];
// GLOBAL: LEGOBATMAN 0x029f3d40
extern f32 g_unk029f3d40[3];
// GLOBAL: LEGOBATMAN 0x029f3d6c
extern f32 g_unk029f3d6c;
// GLOBAL: LEGOBATMAN 0x029f3d70
extern f32 g_unk029f3d70;

static inline f32 Fabs32(f32 v) {
  union {
    f32 f;
    u32 u;
  } c;
  c.f = v;
  c.u &= 0x7fffffff;
  return c.f;
}

// Gribb/Hartmann extraction of the four side planes (right, left, top,
// bottom) from a clip matrix, four floats per plane, one column at a time.
static void ExtractSidePlanes(f32 *out, const f32 *m) {
  for (i32 c = 0; c < 4; c++) {
    out[0 + c] = m[c * 4 + 3] - m[c * 4 + 0];
    out[4 + c] = m[c * 4 + 3] + m[c * 4 + 0];
    out[8 + c] = m[c * 4 + 3] - m[c * 4 + 1];
    out[12 + c] = m[c * 4 + 3] + m[c * 4 + 1];
  }
}

static void NormalizePlane(f32 *p) {
  f32 l2 = p[1] * p[1] + p[0] * p[0] + p[2] * p[2];
  f32 len = NuFsqrt(l2);
  if (0.0f < len) {
    f32 inv = 1.0f / len;
    p[0] *= inv;
    p[1] *= inv;
    p[2] *= inv;
    p[3] *= inv;
  }
}

static void AbsTable(f32 *ab, const f32 *p) {
  ab[0] = Fabs32(p[0]);
  ab[1] = Fabs32(p[5]);
  ab[2] = Fabs32(p[8]);
  ab[3] = Fabs32(p[12]);
  ab[4] = Fabs32(p[9]);
  ab[5] = Fabs32(p[13]);
  ab[6] = Fabs32(p[10]);
  ab[7] = Fabs32(p[14]);
  ab[8] = Fabs32(p[1]);
  ab[9] = Fabs32(p[4]);
  ab[10] = Fabs32(p[2]);
  ab[11] = Fabs32(p[6]);
  ab[12] = ab[13] = ab[14] = ab[15] = p[13];
}

// STUB: LEGOBATMAN 0x00715310
void FUN_00715310() {
  f32 pa[16];
  f32 pb[16];
  NUMTX m;
  NUMTX r;

  ExtractSidePlanes(pa, (f32 *)&g_unk009a6fd0);

  f32 sx = 1.0f / ((f32)g_unk009a1e48 / g_unk029f3f74);
  f32 sy = 1.0f / ((f32)g_unk009a1e4c / g_unk029f3f78);

  m = g_unk009a6f10;
  f32 *mf = (f32 *)&m;
  for (i32 i = 0; i < 16; i += 4) {
    mf[i] *= sx;
    mf[i + 1] *= sy;
  }
  NuMtxMulH(&r, &g_unk009a6ed0, &m);
  ExtractSidePlanes(pb, (f32 *)&r);

  for (i32 i = 0; i < 16; i += 4) {
    NormalizePlane(&pa[i]);
    NormalizePlane(&pb[i]);
  }

  for (i32 k = 0; k < 16; k++) {
    g_unk029e3c70[(k & 3) * 4 + (k >> 2)] = pa[k];
    g_unk029e3cb0[(k & 3) * 4 + (k >> 2)] = pb[k];
  }

  // |nx|,|ny|,|nz| tables for box tests [guess on ordering and leftovers]
  f32 *ab = g_unk029e3d40;
  AbsTable(ab, pa);

  f32 *np = g_unk029e3cf0;
  f32 s = ab[5] * pa[0] + ab[4] * pa[1] + ab[6] * pa[2];
  f32 t = s + g_unk029f3d70;
  np[0] = -g_unk029f3d40[0];
  np[4] = -g_unk029f3d40[1];
  np[8] = -g_unk029f3d40[2];
  np[12] = t;
  np[1] = np[5] = np[9] = t;
  np[13] = -t - g_unk029f3d6c;
  for (i32 i = 0; i < 4; i++) {
    np[2 + i * 4] = Fabs32(np[i * 4]);
    np[3 + i * 4] = Fabs32(np[1 + i * 4]);
  }

  AbsTable(g_unk029e3d80, pb);
}

void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);
void NuMtxMul(numtx_s *m, numtx_s *m0, numtx_s *m1);

// GLOBAL: LEGOBATMAN 0x029e640c
extern f32 zx;
// GLOBAL: LEGOBATMAN 0x029f3414
extern f32 zy;
// GLOBAL: LEGOBATMAN 0x029e3c6c
extern f32 g_unk029e3c6c;
// GLOBAL: LEGOBATMAN 0x029edc9c
extern f32 g_unk029edc9c;

#define NUCAMERA_CLIP_CODE_EX(code, v, near_enabled, far_clip, horizontal,     \
                              vertical)                                        \
  {                                                                            \
    if ((v).z < g_unk029f3d6c && (near_enabled))                               \
      (code) |= 0x20;                                                          \
    if ((v).z > (far_clip))                                                    \
      (code) |= 0x10;                                                          \
    if ((v).x < -(v).z * (horizontal))                                         \
      (code) |= 1;                                                             \
    if ((v).x > (v).z * (horizontal))                                          \
      (code) |= 2;                                                             \
    if ((v).y < -(v).z * (vertical))                                           \
      (code) |= 8;                                                             \
    if ((v).y > (v).z * (vertical))                                            \
      (code) |= 4;                                                             \
  }

// from saga-pc nu2api/nu3d_includes.cpp (NuCameraClipTestExtentsGeneric)
// FUNCTION: LEGOBATMAN 0x00715be0
i32 FUN_00715be0(NUVEC *min, NUVEC *max, NUMTX *world_mtx, f32 far_clip,
                 i32 flags, f32 *min_depth) {
  NUMTX transform;
  NUVEC corners[8];
  NUVEC view[8];
  char results[8];
  i32 i;
  if (far_clip == 0.0f) {
    far_clip = g_unk029f3d70;
  }
  if (world_mtx == NULL || world_mtx == &numtx_identity) {
    transform = vmtx;
  } else {
    NuMtxMul(&transform, world_mtx, &vmtx);
  }
  corners[0].x = min->x;
  corners[0].y = min->y;
  corners[0].z = min->z;
  corners[1].x = max->x;
  corners[1].y = max->y;
  corners[1].z = max->z;
  corners[2].x = min->x;
  corners[2].y = min->y;
  corners[2].z = max->z;
  corners[3].x = max->x;
  corners[3].y = max->y;
  corners[3].z = min->z;
  corners[4].x = min->x;
  corners[4].y = max->y;
  corners[4].z = min->z;
  corners[5].x = min->x;
  corners[5].y = max->y;
  corners[5].z = max->z;
  corners[6].x = max->x;
  corners[6].y = min->y;
  corners[6].z = min->z;
  corners[7].x = max->x;
  corners[7].y = min->y;
  corners[7].z = max->z;
  NuVecMtxTransform(&view[0], &corners[0], &transform);
  NuVecMtxTransform(&view[1], &corners[1], &transform);
  NuVecMtxTransform(&view[2], &corners[2], &transform);
  NuVecMtxTransform(&view[3], &corners[3], &transform);
  NuVecMtxTransform(&view[4], &corners[4], &transform);
  NuVecMtxTransform(&view[5], &corners[5], &transform);
  NuVecMtxTransform(&view[6], &corners[6], &transform);
  NuVecMtxTransform(&view[7], &corners[7], &transform);
  *min_depth = FLT_MAX;
  ((i32 *)results)[0] = 0;
  ((i32 *)results)[1] = 0;
  for (i = 0; i < 8; ++i) {
    if (view[i].z < *min_depth) {
      *min_depth = view[i].z;
    }
    NUCAMERA_CLIP_CODE_EX(results[i], view[i], (flags & 2) == 0, far_clip, zx,
                          zy);
  }
  if ((results[0] & results[1] & results[2] & results[3] & results[4] &
       results[5] & results[6] & results[7]) != 0) {
    return 0;
  }
  if ((results[0] | results[1] | results[2] | results[3] | results[4] |
       results[5] | results[6] | results[7]) == 0) {
    return 1;
  }
  if ((flags & 1) != 0) {
    return 2;
  }
  ((i32 *)results)[0] = 0;
  ((i32 *)results)[1] = 0;
  for (i = 0; i < 8; i += 4) {
    NUCAMERA_CLIP_CODE_EX(results[i], view[i], (flags & 2) == 0, far_clip,
                          g_unk029e3c6c, g_unk029edc9c);
    NUCAMERA_CLIP_CODE_EX(results[i + 1], view[i + 1], (flags & 2) == 0,
                          far_clip, g_unk029e3c6c, g_unk029edc9c);
    NUCAMERA_CLIP_CODE_EX(results[i + 2], view[i + 2], (flags & 2) == 0,
                          far_clip, g_unk029e3c6c, g_unk029edc9c);
    NUCAMERA_CLIP_CODE_EX(results[i + 3], view[i + 3], (flags & 2) == 0,
                          far_clip, g_unk029e3c6c, g_unk029edc9c);
  }
  if ((results[0] & results[1] & results[2] & results[3] & results[4] &
       results[5] & results[6] & results[7]) != 0 ||
      (results[0] | results[1] | results[2] | results[3] | results[4] |
       results[5] | results[6] | results[7]) == 0) {
    return 1;
  }
  return 2;
}

// GLOBAL: LEGOBATMAN 0x029f3fc4
extern i32 g_unk029f3fc4;

// FUNCTION: LEGOBATMAN 0x007162e0
void Unk_007162e0(i32 value) { g_unk029f3fc4 = value; }

// FUNCTION: LEGOBATMAN 0x007162f0
void GetUnk7162f0(Unk7162f0Block *out) { *out = g_unk029f3d20; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00716310
extern "C" void NuCameraSetReflect(NUCAMERA *camera, NUCAMERAREFLECT *reflect) {
  global_reflect = *reflect;
  NuCameraSet(camera);
  *reflect = global_reflect;
}

extern NUVEC cam_axes;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00716350
void NuCameraSetAxes(NUVEC *axes) { cam_axes = *axes; }

// FUNCTION: LEGOBATMAN 0x00716390
NUVEC *NuCameraGetAxes(void) { return &cam_axes; }

// FUNCTION: LEGOBATMAN 0x007163a0
NUVEC *NuCameraGetAxes2(void) { return &cam_axes; }

// FUNCTION: LEGOBATMAN 0x007163b0
NUMTX *NuCameraGetViewportMtx(void) { return &vpc_vport_mtx; }

// FUNCTION: LEGOBATMAN 0x007163c0
NUMTX *NuCameraGetScissorMtx(void) { return &vpc_sci_mtx; }

// GLOBAL: LEGOBATMAN 0x009a6f50
extern u8 g_unk009a6f50[];

// FUNCTION: LEGOBATMAN 0x007163d0
u8 *Unk_007163d0(void) { return g_unk009a6f50; }

// GLOBAL: LEGOBATMAN 0x009a6f90
extern u8 g_unk009a6f90[];

// FUNCTION: LEGOBATMAN 0x007163e0
u8 *Unk_007163e0(void) { return g_unk009a6f90; }

// GLOBAL: LEGOBATMAN 0x009a70d0
extern u8 g_unk009a70d0[];

// FUNCTION: LEGOBATMAN 0x007163f0
u8 *Unk_007163f0(void) { return g_unk009a70d0; }

// GLOBAL: LEGOBATMAN 0x009a7050
extern u8 g_unk009a7050[];

// FUNCTION: LEGOBATMAN 0x00716400
u8 *Unk_00716400(void) { return g_unk009a7050; }

// FUNCTION: LEGOBATMAN 0x00716410
NUMTX *Unk_00716410(void) { return &g_unk009a6fd0; }

// GLOBAL: LEGOBATMAN 0x009a7090
extern u8 g_unk009a7090[];

// FUNCTION: LEGOBATMAN 0x00716420
u8 *Unk_00716420(void) { return g_unk009a7090; }

extern NUMTX g_unk009a7150;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00716430
void NuCameraGetClipMtx(NUMTX *viewport, NUMTX *scissor) {
  if (viewport != NULL) {
    *viewport = vpc_vport_mtx;
  }
  if (scissor != NULL) {
    *scissor = vpc_sci_mtx;
  }
}

// FUNCTION: LEGOBATMAN 0x00716460
NUMTX *Unk_00716460(void) { return &g_unk009a7150; }

void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);

extern NUCAMERA global_camera;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00716470
extern "C" void NuCameraRayCast(NUVEC *point, f32 x, f32 y) {
  point->x = x * zx;
  point->y = y * zy;
  point->z = 1.0f;
  NuVecMtxRotate(point, point, &global_camera.mtx);
}

void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);

void NuMtxMul(numtx_s *m, numtx_s *m0, numtx_s *m1);

// GLOBAL: LEGOBATMAN 0x029f3fb4
extern i32 g_unk029f3fb4;

// FUNCTION: LEGOBATMAN 0x007164b0
void Unk_007164b0(void) { g_unk029f3fb4 = 0; }

// The six clip-plane tables from 0x29e3c70, saved as one block
struct CameraClipPlanesBlock {
  f32 m[0x54];
};

// TCS layout, from saga-pc CAMERA_SAVED_STATE
struct CameraSavedState { // size 0x410
  NUCAMERA camera;
  NUMTX view;
  NUMTX projection;
  NUMTX screen;
  NUMTX view_projection;
  NUMTX view_projection_scissor;
  NUMTX view_projection_viewport;
  NUMTX viewport;
  NUMTX view_projection_screen;
  NUMTX projection_screen;
  i32 effects;
  f32 zx;
  f32 zy;
  f32 zxs;
  f32 zys;
  CameraClipPlanesBlock planes;
};

// GLOBAL: LEGOBATMAN 0x029df990
extern CameraSavedState CameraSavedStates[];
// GLOBAL: LEGOBATMAN 0x009a7010
extern NUMTX g_unk009a7010;
// GLOBAL: LEGOBATMAN 0x009a7110
extern NUMTX g_unk009a7110;
// GLOBAL: LEGOBATMAN 0x029f3fb0
extern i32 g_unk029f3fb0;

// from saga-pc nu2api/nu3d_includes.cpp (NuCameraSaveState)
// FUNCTION: LEGOBATMAN 0x007164c0
i32 FUN_007164c0(void) {
  i32 index = -1;
  if (g_unk029f3fb4 < 16) {
    CameraSavedState *state;
    index = g_unk029f3fb4++;
    state = &CameraSavedStates[index];
    state->zx = zx;
    state->camera = global_camera;
    state->zy = zy;
    state->zxs = g_unk029e3c6c;
    state->zys = g_unk029edc9c;
    state->view = g_unk009a6ed0;
    state->projection = g_unk009a6f10;
    state->screen = *(NUMTX *)g_unk009a6f90;
    state->view_projection = g_unk009a6fd0;
    state->view_projection_scissor = g_unk009a7010;
    state->view_projection_viewport = *(NUMTX *)g_unk009a7050;
    state->viewport = *(NUMTX *)g_unk009a7090;
    state->view_projection_screen = *(NUMTX *)g_unk009a70d0;
    state->projection_screen = g_unk009a7110;
    state->effects = g_unk029f3fb0;
    state->planes = *(CameraClipPlanesBlock *)g_unk029e3c70;
  }
  return index + 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007165f0
void NuCameraTransformView(NUVEC *view, NUVEC *world, i32 count,
                           NUMTX *matrix) {
  NUMTX transform;
  NUVEC *end = world + count;
  if (matrix != NULL) {
    NuMtxMul(&transform, matrix, &vmtx);
  } else {
    transform = vmtx;
  }
  while (world < end) {
    NuVecMtxTransform(view++, world++, &transform);
  }
}

extern nuvec_s g_unk029f3d50;
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

f32 NuVecMtxTransformH(NUVEC *, NUVEC *, struct numtx_s *);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00716660
void NuCameraTransformScreenClip(NUVEC *screen, NUVEC *world, i32 count,
                                 NUMTX *matrix) {
  NUMTX transform;
  NUVEC *end = world + count;
  if (matrix != NULL) {
    NuMtxMulH(&transform, matrix, &vpc_vport_mtx);
    while (world < end) {
      NuVecMtxTransformH(screen++, world++, &transform);
    }
  } else {
    while (world < end) {
      NuVecMtxTransformH(screen++, world++, &vpc_vport_mtx);
    }
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007166f0
void FUN_007166f0(NUVEC *screen, NUVEC *world, i32 count, NUMTX *matrix) {
  NUMTX transform;
  NUVEC *end = world + count;
  if (matrix != NULL) {
    NuMtxMulH(&transform, matrix, &g_unk009a7010);
  } else {
    transform = g_unk009a7010;
  }
  while (world < end) {
    NuVecMtxTransformH(screen++, world++, &transform);
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00716770
void FUN_00716770(NUVEC *screen, NUVEC *world, i32 count, NUMTX *matrix) {
  NUMTX transform;
  NUVEC *end = world + count;
  if (matrix != NULL) {
    NuMtxMulH(&transform, matrix, (NUMTX *)g_unk009a70d0);
  } else {
    transform = *(NUMTX *)g_unk009a70d0;
  }
  while (world < end) {
    NuVecMtxTransformH(screen++, world++, &transform);
  }
}

// 0x00692950 is a jmp thunk to NuVec4MtxTransformVU0.
void FUN_00692950(NUVEC4 *out, NUVEC4 *in, NUMTX *m);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007167f0
extern "C" void NuCameraTransformScreenVU0(NUVEC4 *screen, NUVEC4 *world,
                                           i32 count, NUMTX *matrix) {
  NUMTX transform;
  NUVEC4 *end = world + count;
  if (matrix != NULL) {
    NuMtxMulVU0(&transform, matrix, (NUMTX *)g_unk009a70d0);
  } else {
    transform = *(NUMTX *)g_unk009a70d0;
  }
  while (world < end) {
    FUN_00692950(screen++, world++, &transform);
  }
}

extern f32 g_unk029f3d70;
extern NUMTX g_unk009a7150;
void NuVec4MtxTransform(NUVEC4 *out, const NUVEC *v, const NUMTX *m);

// FUNCTION: LEGOBATMAN 0x00716860
i32 NuCameraClipTestSphere(NUVEC *v, f32 r, NUMTX *m) {
  NUVEC a;
  NUVEC4 b;
  NuVecMtxTransform(&a, v, m);
  NuVecMtxTransform(&a, &a, &vmtx);
  if (!(0.0f > (a.z - g_unk029f3d6c) + r) &&
      !(0.0f > (g_unk029f3d70 - a.z) + r)) {
    NuVec4MtxTransform(&b, &a, &g_unk009a7150);
    r = -r;
    if (!(b.x < r) && !(b.y < r) && !(b.z < r) && !(b.w < r))
      return 0;
  }
  return 1;
}

extern f32 DAT_029f3d6c;
extern f32 DAT_029f3d70;
extern f32 DAT_029e640c;
extern f32 DAT_029f3414;

// FUNCTION: LEGOBATMAN 0x00716930
int FUN_00716930(NUVEC *pts, int count, NUMTX *m) {
  NUMTX mtx;
  int common;
  int i;
  if (m != 0) {
    NuMtxMulH(&mtx, m, &vmtx);
  } else {
    mtx = vmtx;
  }
  common = -1;
  for (i = 0; i < count; ++i) {
    NUVEC t;
    int flags;
    NuVecMtxTransform(&t, &pts[i], &mtx);
    flags = 0;
    if (t.z < DAT_029f3d6c) {
      flags |= 0x20;
    }
    if (t.z > DAT_029f3d70) {
      flags |= 0x10;
    }
    if (t.x < -t.z * DAT_029e640c) {
      flags |= 1;
    }
    if (t.x > t.z * DAT_029e640c) {
      flags |= 2;
    }
    if (t.y < -t.z * DAT_029f3414) {
      flags |= 8;
    }
    if (t.y > t.z * DAT_029f3414) {
      flags |= 4;
    }
    common &= flags;
  }
  return common;
}

// FUNCTION: LEGOBATMAN 0x00716a80
f32 DistSqrToUnk716a80(nuvec_s *a) {
  return NuVecDistSqr(a, &g_unk029f3d50, 0);
}

// FUNCTION: LEGOBATMAN 0x00716ae0
void GetUnk716ae0(nuvec_s *out) { *out = g_unk029f3d50; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00716b00
extern "C" void NuCameraGetClippingRatios(f32 *horizontal, f32 *vertical) {
  *horizontal = zx;
  *vertical = zy;
}

struct Cam716b20 {
  int d[27];
};
extern Cam716b20 g_cam29f2de0;
extern Cam716b20 g_cam29f3d90;
extern Cam716b20 *g_cam29f3fb8;
void FUN_006f1e80(i32 a);

// FUNCTION: LEGOBATMAN 0x00716b20
void SetCameraUnk716b20(Cam716b20 *cam) {
  if (cam != g_cam29f3fb8 && g_cam29f3fb8 == 0) {
    g_cam29f2de0 = *(Cam716b20 *)&global_camera;
  }
  if (cam != 0) {
    g_cam29f3d90 = *(Cam716b20 *)&global_camera;
    FUN_006f1e80((i32)&g_cam29f2de0);
  }
  g_cam29f3fb8 = cam;
}

static inline f32 CamDot(const nuvec_s *v, const f32 *m) {
  return v->x * m[0] + v->y * m[4] + v->z * m[8];
}
static inline f32 CamDotW(const nuvec_s *v, const f32 *m) {
  return v->x * m[0] + v->y * m[4] + v->z * m[8] + m[12];
}
// from saga-pc nu2api/nu3d_includes.cpp
// STUB: LEGOBATMAN 0x00716bc0
i32 NuCameraClipTestExtentsAxisAligned(nuvec_s *center, nuvec_s *extent,
                                       f32 far_clip) {
  struct __declspec(align(16)) BoundProjection {
    nuvec_s sides;
    f32 fourth;
    f32 far_plane;
    f32 near_plane;
  } distance;
  struct BoundProjection radius;

  f32 saved_far = g_unk029e3cf0[12];
  if (far_clip != 0.0f) {
    g_unk029e3cf0[12] -= g_unk029f3d70;
    g_unk029e3cf0[12] += far_clip;
  }
  NuVecMtxTransform(&distance.sides, center, (numtx_s *)g_unk029e3c70);
  distance.fourth = CamDotW(center, g_unk029e3c70 + 3);
  distance.far_plane = CamDotW(center, g_unk029e3cf0);
  distance.near_plane = CamDotW(center, g_unk029e3cf0 + 1);
  NuVecMtxTransform(&radius.sides, extent, (numtx_s *)g_unk029e3d40);
  radius.fourth = CamDot(extent, g_unk029e3d40 + 3);
  radius.far_plane = CamDot(extent, g_unk029e3cf0 + 2);
  radius.near_plane = CamDot(extent, g_unk029e3cf0 + 3);
  g_unk029e3cf0[12] = saved_far;

  if (distance.sides.x < -radius.sides.x ||
      distance.sides.y < -radius.sides.y ||
      distance.sides.z < -radius.sides.z || distance.fourth < -radius.fourth ||
      distance.far_plane < -radius.far_plane ||
      distance.near_plane < -radius.near_plane) {
    return 0;
  }
  if (distance.sides.x < radius.sides.x || distance.sides.y < radius.sides.y ||
      distance.sides.z < radius.sides.z || distance.fourth < radius.fourth) {
    NuVecMtxTransform(&distance.sides, center, (numtx_s *)g_unk029e3cb0);
    distance.fourth = center->x * g_unk029e3cb0[3] +
                      center->y * g_unk029e3cb0[7] +
                      center->z * g_unk029e3cb0[11] + g_unk029e3cb0[15];
    NuVecMtxTransform(&radius.sides, extent, (numtx_s *)g_unk029e3d80);
    radius.fourth = extent->x * g_unk029e3d80[3] +
                    extent->y * g_unk029e3d80[7] +
                    extent->z * g_unk029e3d80[11] + g_unk029e3d80[15];
    if (distance.sides.x < radius.sides.x ||
        distance.sides.y < radius.sides.y ||
        distance.sides.z < radius.sides.z || distance.fourth < radius.fourth) {
      return 2;
    }
  }
  return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00716ee0
f32 NuCameraFocalLenToFOV(f32 focal_length) {
  // 17.5 here; TCS (saga-pc) has 18.0
  f32 ratio = (f32)(17.5 / focal_length);
  f32 result = (f32)(NuAtan2DAF(ratio, 1.0f) * PCAtan2RadianScale * 2.0);
  return result;
}

// FUNCTION: LEGOBATMAN 0x00716f20
f32 NuCameraFOVToFocalLen(f32 fov) {
  fov = (f32)(fov * 0.5);
  f32 s = NuSinApprox((i32)(fov * 10430.3779296875));
  return (f32)(17.5 /
               (s / NuSinApprox(0x4000 - (i32)(fov * -10430.3779296875))));
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00716f80
extern "C" f32 NuCameraCalcAperture(f32 focal_length, f32 root_fstop) {
  f32 aperture;

  root_fstop = root_fstop * root_fstop;
  if (focal_length == 0.0f || root_fstop == 0.0f) {
    aperture = 0.0f;
  } else {
    aperture = focal_length / root_fstop;
  }
  return aperture;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00716fd0
extern "C" f32 NuCameraCalcRootFStop(f32 focal_length, f32 aperture) {
  f32 ratio;

  if (focal_length == 0.0f || aperture == 0.0f) {
    ratio = 0.0f;
  } else {
    ratio = focal_length / aperture;
  }
  return NuFsqrt(ratio);
}

struct __declspec(align(16)) VuVec {
  VuVec() {}
  VuVec(f32 x, f32 y, f32 z) : x(x), y(y), z(z) {}
  VuVec &operator=(const VuVec &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  VuVec operator+(const VuVec &v) const {
    return VuVec(x + v.x, y + v.y, z + v.z);
  }
  VuVec operator*(f32 s) const { return VuVec(x * s, y * s, z * s); }
  f32 x, y, z, w;
};

// FUNCTION: LEGOBATMAN 0x00717030
void FUN_00717030(f32 x, f32 y, NUVEC *out_near, NUVEC *out_far,
                  NUCAMERA *cam) {
  NUVEC a, b;
  if (cam == 0) {
    cam = (NUCAMERA *)&g_unk029f3d20;
  }
  f32 half = cam->fov * 0.5;
  i32 ang = (i32)(half * 10430.3779296875);
  f32 s = NuSinApprox(ang);
  f32 t = s / NuSinApprox(ang + 0x4000);
  f32 vx = (x * 2.0 - 1.0) * t / cam->aspect;
  f32 vy = (1.0 - y * 2.0) * t;
  a.x = vx * cam->near_clip;
  a.y = vy * cam->near_clip;
  a.z = cam->near_clip;
  b.x = vx * cam->far_clip;
  b.y = vy * cam->far_clip;
  b.z = cam->far_clip;
  if (cam->unknown_44 > 0.0f) {
    VuVec c, d;
    c.x = cam->unknown_44 * (x - 0.5);
    c.y = -((y - 0.5) * cam->unknown_44 * cam->aspect);
    c.z = cam->near_clip;
    a = *(NUVEC *)&c;
    d = VuVec(0.0f, 0.0f, 1.0f) * cam->far_clip;
    d = d + c;
    b = *(NUVEC *)&d;
  }
  NuVecMtxTransform(out_near, &a, (NUMTX *)cam);
  NuVecMtxTransform(out_far, &b, (NUMTX *)cam);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00717200
void BoxTreeRndrRec(NUVISIBOXTREE *tree, u8 *results, NUVISIBOXTREENODE *node,
                    i32 instance_count, f32 far_clip, NUGSCN *scene) {
  if (node->children[0] == 0xffff) {
    i32 clip = NuCameraClipTestExtents(&node->minimum, &node->maximum,
                                       &NuMtxSetIdentityTemplate, far_clip, 0);
    u32 instance = tree->instances[node->first_instance];
    results[instance >> 2] |= clip << ((instance & 3) * 2);
  } else {
    i32 clip = NuCameraClipTestExtents(&node->minimum, &node->maximum,
                                       &NuMtxSetIdentityTemplate, far_clip, 1);
    if (clip == 0) {
      return;
    }
    if (clip == 1) {
      for (i32 i = 0; i < node->instance_count; ++i) {
        u32 instance = tree->instances[node->first_instance + i];
        results[instance >> 2] |= 1 << ((instance & 3) * 2);
      }
    } else {
      BoxTreeRndrRec(tree, results, &tree->nodes[node->children[0]],
                     instance_count, far_clip, scene);
      BoxTreeRndrRec(tree, results, &tree->nodes[node->children[1]],
                     instance_count, far_clip, scene);
    }
  }
}

// GLOBAL: LEGOBATMAN 0x029f3fc8
extern i32 g_unk029f3fc8;

struct NuBoxTreeVisibility {
  i32 instance_count;  // 0x00
  u32 unknown_04;      // 0x04
  NUVISIBOXTREE *tree; // 0x08
  u32 unknown_0c[5];   // 0x0c
  u8 *clip_results;    // 0x20
  u32 unknown_24;      // 0x24
  u32 state;           // 0x28
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00717300
void NuVisiBoxTree(NuBoxTreeVisibility *visibility, NUGSCN *scene) {
  if (visibility->tree != NULL && g_unk029f3fc8 != 0) {
    for (u32 i = 0; i < visibility->tree->root_count; ++i) {
      NUVISIBOXTREE *tree = visibility->tree;
      BoxTreeRndrRec(tree, visibility->clip_results,
                     &tree->nodes[tree->roots[i]], visibility->instance_count,
                     tree->far_clip[i], scene);
    }
    visibility->state |= 8;
  } else {
    visibility->state &= ~8;
  }
}

extern void *g_timeBarTable[16];
void Unk_006fceb0(void);

// FUNCTION: LEGOBATMAN 0x00717370
i32 TimeBarAddSet(void *timebar) {
  for (i32 i = 0; i < 16; ++i) {
    if (g_timeBarTable[i] == NULL) {
      g_timeBarTable[i] = timebar;
      return i - 1;
    }
  }
  Unk_006fceb0();
  return 0;
}

// g_timeBarTable[0] is the slot TimeBarAddSet reports as -1.
// FUNCTION: LEGOBATMAN 0x007173a0
static __declspec(noinline) void TimeBarRemoveSet(i32 set) {
  g_timeBarTable[set + 1] = NULL;
}

// Keeps TimeBarRemoveSet alive and static: its callers are not known.
void Unk_InlineUser_007173a0(i32 set) { TimeBarRemoveSet(set); }

// FUNCTION: LEGOBATMAN 0x007173b0
static __declspec(noinline) void *TimeBarGetSet(i32 set) {
  return g_timeBarTable[set + 1];
}

// Keeps TimeBarGetSet alive and static: its callers are not known.
void *Unk_InlineUser_007173b0(i32 set) { return TimeBarGetSet(set); }
