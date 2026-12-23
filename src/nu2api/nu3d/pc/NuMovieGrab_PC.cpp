// nu2api/nu3d/pc/NuMovieGrab_PC.cpp: __FILE__ anchors at
// 0x006ea240..0x006ea2d0.

#include "../../nucore/common.h"
#include "../../nucore/numem.h"
#include "../../nucore/nustub.h"
#include "../nu3d_types.h"
#include "pc_types.h"
#include <stdio.h>

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

typedef struct numoviegrabinfo_s {
  i32 width;    // 0x00
  i32 height;   // 0x04
  i32 bpp;      // 0x08
  void *buffer; // 0x0c
} NUMOVIEGRABINFO;

typedef struct nudisplaymode_s {
  i32 width;
  i32 height;
  i32 f8;
  i32 fc;
} NUDISPLAYMODE;

// GLOBAL: LEGOBATMAN 0x009d0eec
extern NUDISPLAYMODE *g_unk009d0eec; // display mode table

// GLOBAL: LEGOBATMAN 0x009d0ef0
extern i32 g_unk009d0ef0; // current display mode index

void NuEffectTexDestroy(void *shader);

// GLOBAL: LEGOBATMAN 0x029f1b38
extern void *g_nuInstSurfGeomUnk029f1b38;
// GLOBAL: LEGOBATMAN 0x029f1b3c
extern void *g_nuInstSurfGeomUnk029f1b3c;

// FUNCTION: LEGOBATMAN 0x006e8f20
i32 NuInstSurfGeom::DestroyPS() {
  NuEffectTexDestroy(g_nuInstSurfGeomUnk029f1b38);
  NuEffectTexDestroy(g_nuInstSurfGeomUnk029f1b3c);
  return 1;
}

// GLOBAL: LEGOBATMAN 0x029dcc11
extern char g_nuScreenDumpPending;
// GLOBAL: LEGOBATMAN 0x029d1048
extern char *g_nuScreenDumpName;
// GLOBAL: LEGOBATMAN 0x029d104c
extern i32 g_nuScreenDumpIndex;
// GLOBAL: LEGOBATMAN 0x029d1050
extern i32 g_nuScreenDumpUnk029d1050;
// GLOBAL: LEGOBATMAN 0x029d1054
extern i32 g_nuScreenDumpUnk029d1054;

void NudxFw_GrabThumbnailScreenshotAsBMP(i32 a, i32 b);
void *Unk006dd970(char *name, i32 mode);
i32 Unk00529c10();
i32 Unk00529c20();
void Unk006d3260(void *file, i32 a, i32 b);
void Unk006dcb00(void *file);
void NudxFw_ReleaseThumbnailScreenshotData();

extern i32 PCDeviceHardwareVertexProcessingPC;

struct MovieGrabChunk {
  i32 f0;
  i32 f4;
  i32 f8;
  i32 fc;
};
extern i32 g_unk029f1ab4[];
extern MovieGrabChunk g_unk029f1ac4[];
// The worker thread count, handles and work chunks are one object: writes to
// the chunks reload the count.
struct MovieGrabThreads {
  i32 count;
  i32 handles[4];
  MovieGrabChunk chunks[4];
};
// GLOBAL: LEGOBATMAN 0x029f1ab0
extern MovieGrabThreads g_movieGrabThreads;
extern i32(__stdcall *g_unk02a17948)(i32, i32, void *, void *, i32, i32);
i32 FUN_006e8f40(i32 n, i32 *handles);

extern "C" __declspec(dllimport) unsigned long __stdcall
WaitForMultipleObjectsEx(unsigned long, void *const *, int, unsigned long, int);
extern "C" __declspec(dllimport) int __stdcall
GetExitCodeThread(void *, unsigned long *);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);

// Waits for the worker threads and closes their handles; 0 on failure.
// FUNCTION: LEGOBATMAN 0x006e8f40
i32 FUN_006e8f40(i32 n, i32 *handles) {
  if (n > 1) {
    if (WaitForMultipleObjectsEx(n, (void *const *)handles, 1, 0xffffffff, 1)) {
      Unk_006e40d0();
      return 0;
    }
    for (i32 i = 0; i < n; i++) {
      i32 code;
      if (GetExitCodeThread((void *)handles[i], (unsigned long *)&code) ==
              0x103 ||
          !CloseHandle((void *)handles[i])) {
        Unk_006e40d0();
        return 0;
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006e8fc0
i32 NuMovieGrabRunThreads(i32 start, i32 end, i32 minsz,
                          u32(__stdcall *fn)(void *)) {
  i32 n = g_movieGrabThreads.count;
  i32 chunk = (end - start) / n;
  if (chunk < minsz) {
    chunk = minsz;
  }
  if (chunk > end - start) {
    chunk = end - start;
  }
  i32 count = 0;
  i32 pos = 0;
  for (i32 i = 0; i < g_movieGrabThreads.count; i++) {

    g_movieGrabThreads.chunks[i].fc = -1;
    g_movieGrabThreads.chunks[i].f4 = pos;
    pos = pos += chunk;

    if (pos > end) {
      g_movieGrabThreads.chunks[i].f0 = -1;
      g_movieGrabThreads.chunks[i].f4 = 0;
      g_movieGrabThreads.chunks[i].f8 = 0;
      break;
    }
    g_movieGrabThreads.chunks[i].f0 = i;
    g_movieGrabThreads.chunks[i].f8 = pos;
    count++;
  }
  g_movieGrabThreads.chunks[count - 1].f8 = end;
  for (i32 i = 1; i < count; i++) {
    g_movieGrabThreads.handles[i] =
        g_unk02a17948(0, 0, (void *)fn, &g_movieGrabThreads.chunks[i], 0, 0);
  }
  fn(&g_movieGrabThreads.chunks[0]);
  return FUN_006e8f40(count - 1, &g_movieGrabThreads.handles[1]) != 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e90a0
i32 PcGeometryBackendAvailable(void) {
  return PCDeviceHardwareVertexProcessingPC >= 4;
}

struct MovieVtx {
  f32 x, y, z, rhw;
  u32 color;
  f32 u, v;
};

struct MovieVB;
struct MovieVBVtbl {
  void *pad0[2];
  u32(__stdcall *Release)(MovieVB *);
  void *pad1[8];
  i32(__stdcall *Lock)(MovieVB *, u32, u32, void **, u32);
  i32(__stdcall *Unlock)(MovieVB *);
};
struct MovieVB {
  MovieVBVtbl *vtbl;
};

extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage, u32 pool,
                                           u32 fvf, void *out);
extern "C" void PCDeviceCreateIndexBuffer(u32 size, u32 usage, i32 format,
                                          i32 pool, void **resource,
                                          struct HANDLE *shared_handle);

struct Unk_VtObj;
i32 FUN_00531520(Unk_VtObj *o);
struct Unk_VtObj2;
void FUN_005314f0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o);

struct GeomStripEntry { // size 0x78
  u8 pad0[0x18];
  i32 segments; // 0x18
  u8 pad1c[0x78 - 0x1c];
};
struct GeomStripDesc {
  i32 f0;
  i32 count; // 0x04
  i32 f8;
  GeomStripEntry *entries; // 0x0c
};
struct GeomStrip {
  GeomStripDesc *desc; // 0x00
  u8 pad4[0x18 - 4];
  void *instances; // 0x18
  void *vertices;  // 0x1c
  void *indices;   // 0x20
};
struct GeomStripVtx { // size 0x10
  f32 u, v;
  f32 pad8[2];
};

// Creates the instance, strip vertex and strip index buffers.
// FUNCTION: LEGOBATMAN 0x006e90b0
i32 FUN_006e90b0(GeomStrip *g, i32 count) {
  g->instances = 0;
  PCDeviceCreateVertexBuffer(count * 0x50, 0x208, 0, 0, &g->instances);
  i32 segments = g->desc ? g->desc->entries[g->desc->count - 1].segments : 5;
  i32 nverts = segments * 2 + 2;
  PCDeviceCreateVertexBuffer(nverts * 0x10, 0, 0, 0, &g->vertices);
  GeomStripVtx *verts = 0;
  FUN_005314f0(0, 0, (i32)&verts, 0, (Unk_VtObj2 *)g->vertices);
  for (i32 i = 0; i < nverts; i++) {
    verts[i].u = (f32)(i - 1) / (f32)(nverts - 3);
    if (verts[i].u < 0.0f) {
      verts[i].u = 0.0f;
    }
    if (verts[i].u > 1.0f) {
      verts[i].u = 1.0f;
    }
    verts[i].v = (i & 1) == 0 ? 0.5f : -0.5f;
  }
  FUN_00531520((Unk_VtObj *)g->vertices);
  PCDeviceCreateIndexBuffer(nverts * 2, 0, 0x65, 0, &g->indices, 0);
  u16 *idx;
  MovieVB *ib = (MovieVB *)g->indices;
  ib->vtbl->Lock(ib, 0, 0, (void **)&idx, 0);
  for (i32 j = 0; j < nverts; j++) {
    idx[j] = (u16)j;
  }
  ((MovieVB *)g->indices)->vtbl->Unlock((MovieVB *)g->indices);
  return 1;
}

#include "../../numath/nuvec4.h"

#include "../../numath/nuvec.h"

// TCS layout, from saga-pc nu2api/nucore/nuvuvectype.h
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

// TCS layout, from saga-pc nu2api/nu3d_pc_includes.cpp
typedef __declspec(align(16)) VuVec PC_GEOMETRY_BASIS_VECTOR;

// TCS layout, from saga-pc nu2api/nu3d_pc_includes.cpp
typedef struct PC_GEOMETRY_CORNER { // size 0x10
  NUVEC position;                   // 0x0
  f32 w;                            // 0xc
} PC_GEOMETRY_CORNER;

// TCS layout, from saga-pc nu2api/nuinstsurfgeom_gen.h
struct PC_GEOMETRY_SORT_ITEM { // size 0xc
  u32 output_index;            // 0x0
  f32 distance_squared;        // 0x4
  u32 unknown_08;              // 0x8
};

// TCS layout, from saga-pc nu2api/nu3d_pc_includes.cpp
typedef struct PC_GEOMETRY_OUTPUT { // size 0x50
  PC_GEOMETRY_CORNER corners[4];    // 0x00
  NUVEC basis_axis;                 // 0x40
  f32 distance_squared;             // 0x4c
} PC_GEOMETRY_OUTPUT;

static f32 Nu3dPcIncludesVuVecLengthSq(const VuVec &v) {
  return v.x * v.x + v.y * v.y + v.z * v.z;
}

static void fun_005f7500(NUVEC &difference, const NUVEC &a, const NUVEC &b) {
  difference.x = a.x - b.x;
  difference.y = a.y - b.y;
  difference.z = a.z - b.z;
}

extern "C" NUVEC4 PcGeometryDistanceOrigin;

struct Unk_VtObj;
i32 FUN_00531520(Unk_VtObj *o);

struct Unk_VtObj2;
void FUN_005314f0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o);

// FUNCTION: LEGOBATMAN 0x006e9250
i32 FUN_006e9250(char *p, i32 arg) {
  FUN_005314f0(0, 0, arg, 0x2000, *(Unk_VtObj2 **)(p + 0x18));
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006e9280
i32 FUN_006e9280(char *p) {
  FUN_00531520(*(Unk_VtObj **)(p + 0x18));
  return 1;
}

struct RelObj {
  virtual void __stdcall v0();
  virtual void __stdcall v1();
  virtual void __stdcall Release();
};
struct RelHolder {
  char pad0[0x18];
  RelObj *a;
  RelObj *b;
  RelObj *c;
};
// FUNCTION: LEGOBATMAN 0x006e92a0
i32 FUN_006e92a0(RelHolder *h) {
  if (h->c)
    h->c->Release();
  if (h->b)
    h->b->Release();
  if (h->a)
    h->a->Release();
  return 1;
}

struct Unk006e94b0Arg {
  char pad0[4];
  u32 start;
  u32 end;
  u32 done;
};
extern char *g_nuInstSurfGeomUnk029f3ecc;
extern f32 NuVecNorm(void *out, void *v);
extern void NuVecCross(void *out, void *l, void *r);

extern void NuVecAdd(void *out, void *a, void *b);
extern void NuVecSub(void *out, void *a, void *b);

struct Unk006e92e0Geom {
  char pad0[0x10];
  u32 *tris;
};
// GLOBAL: LEGOBATMAN 0x029f1b04
extern Unk006e92e0Geom *g_unk029f1b04;

// Accumulates per-vertex normal and tangent over a range of triangles
// (vertices are 0x40 bytes: normal at +0x10, tangent at +0x20, v at +0x34).
// FUNCTION: LEGOBATMAN 0x006e92e0
i32 __stdcall FUN_006e92e0(Unk006e94b0Arg *a) {
  f32 e1[3], e2[3], n1[3], n2[3], c[3], t[3];
  for (u32 i = a->start; i < a->end; i++) {
    struct Tri {
      u32 a, b, c;
    };
    Tri tri = ((Tri *)g_unk029f1b04->tris)[i];
    char *v0 = g_nuInstSurfGeomUnk029f3ecc + tri.a * 0x40;
    char *v1 = g_nuInstSurfGeomUnk029f3ecc + tri.b * 0x40;
    char *v2 = g_nuInstSurfGeomUnk029f3ecc + tri.c * 0x40;
    NuVecSub(e1, v1, v0);
    f32 dv1 = *(f32 *)(v1 + 0x34) - *(f32 *)(v0 + 0x34);
    NuVecSub(e2, v2, v1);
    f32 dv2 = *(f32 *)(v2 + 0x34) - *(f32 *)(v1 + 0x34);
    NuVecNorm(n1, e1);
    NuVecNorm(n2, e2);
    NuVecCross(c, n2, n1);
    NuVecNorm(c, c);
    t[0] = e1[0] * dv2 - e2[0] * dv1;
    t[1] = e1[1] * dv2 - e2[1] * dv1;
    t[2] = e1[2] * dv2 - e2[2] * dv1;
    NuVecNorm(t, t);
    NuVecAdd(v0 + 0x10, v0 + 0x10, c);
    NuVecAdd(v1 + 0x10, v1 + 0x10, c);
    NuVecAdd(v2 + 0x10, v2 + 0x10, c);
    NuVecAdd(v0 + 0x20, v0 + 0x20, t);
    NuVecAdd(v1 + 0x20, v1 + 0x20, t);
    NuVecAdd(v2 + 0x20, v2 + 0x20, t);
  }
  a->done = 1;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006e94b0
i32 __stdcall FUN_006e94b0(Unk006e94b0Arg *a) {
  f32 t1[3];
  for (u32 i = a->start; i < a->end; i++) {
    char *p = g_nuInstSurfGeomUnk029f3ecc + i * 0x40;
    NuVecNorm(p + 0x10, p + 0x10);
    NuVecNorm(p + 0x20, p + 0x20);
    NuVecCross(t1, p + 0x10, p + 0x20);
    NuVecCross(p + 0x20, t1, p + 0x10);
  }
  a->done = 1;
  return 1;
}

// TCS layout, from saga-pc nu2api/nu3d_pc_includes.cpp
struct PC_GEOMETRY_INPUT {       // size 0x70
  PC_GEOMETRY_CORNER corners[4]; // 0x00
  NUVEC basis_weights;           // 0x40
  u32 pad4c;
  f32 output_w[4];     // 0x50
  i32 skin_indices[3]; // 0x60
  u8 skin_weights[4];  // 0x6c
};
struct PC_GEOMETRY_GROUP { // size 0xc
  u32 element_count;       // 0x0
  u32 first_element;       // 0x4
  u32 transform_index;     // 0x8
};
struct PC_DYNAMIC_GEOMETRY {
  u32 pad0[2];
  u32 matrix_count; // 0x08
  u32 padc[2];
  NUMTX *matrices; // 0x14
};

struct Unk006e9c90Arg {
  char pad0[8];
  i32 f8;
  PC_GEOMETRY_INPUT *elements; // 0x0c
  PC_GEOMETRY_GROUP *groups;   // 0x10
};
struct Unk006e9c90Item {
  i32 v;
  i32 pad[3];
};
extern PC_DYNAMIC_GEOMETRY *g_unk029f1b14;
extern Unk006e9c90Arg *g_unk029f1b18;
extern i32 g_unk029f1b1c;
extern Unk006e9c90Item g_unk029f1ad0[];
extern PC_GEOMETRY_OUTPUT *g_nuInstSurfGeomUnk029f3ed8;
void FUN_006e8fc0(i32 a, i32 b, i32 c, i32(__stdcall *fn)(void *));
void NuVecMtxTransform(struct nuvec_s *out, struct nuvec_s *v,
                       struct numtx_s *m);
void NuVecScale(struct nuvec_s *out, struct nuvec_s *v, float s);

static void fun_005f74e0(NUVEC &result, const NUVEC &a, const NUVEC &b) {
  result.x = a.x + b.x;
  result.y = a.y + b.y;
  result.z = a.z + b.z;
}

static void PcVecScale(NUVEC &result, const NUVEC &v, f64 scale) {
  f32 s = (f32)scale;
  result.x = v.x * s;
  result.y = v.y * s;
  result.z = v.z * s;
}

// Thread job: places the surface quads of groups start..end on their triangle
// (weighted sum of its three vertex matrices), skinning the corners first.
// STUB: LEGOBATMAN 0x006e9550
i32 __stdcall FUN_006e9550(void *arg) {
  Unk006e94b0Arg *a = (Unk006e94b0Arg *)arg;
  u32 done = 0;
  for (u32 i = a->start; i < a->end; ++i) {
    PC_GEOMETRY_GROUP *group = &g_unk029f1b18->groups[i];
    NUMTX *matrices = (NUMTX *)g_nuInstSurfGeomUnk029f3ecc;
    u32 *tri = &g_unk029f1b04->tris[group->transform_index * 3];
    NUMTX *m[3] = {&matrices[tri[0]], &matrices[tri[1]], &matrices[tri[2]]};
    for (u32 element = 0; element < group->element_count; ++element) {
      PC_GEOMETRY_INPUT *input =
          &g_unk029f1b18->elements[group->first_element + element];
      PC_GEOMETRY_OUTPUT *output =
          &g_nuInstSurfGeomUnk029f3ed8[g_unk029f1b1c + group->first_element +
                                       element];
      PC_GEOMETRY_BASIS_VECTOR p00;
      PC_GEOMETRY_BASIS_VECTOR p01;
      PC_GEOMETRY_BASIS_VECTOR p02;
      PC_GEOMETRY_BASIS_VECTOR partial0;
      PC_GEOMETRY_BASIS_VECTOR row0;
      PcVecScale(p02.xyz, *(NUVEC *)&m[2]->m00, input->basis_weights.z);
      PcVecScale(p01.xyz, *(NUVEC *)&m[1]->m00, input->basis_weights.y);
      PcVecScale(p00.xyz, *(NUVEC *)&m[0]->m00, input->basis_weights.x);
      fun_005f74e0(partial0.xyz, p00.xyz, p01.xyz);
      fun_005f74e0(row0.xyz, partial0.xyz, p02.xyz);
      PC_GEOMETRY_BASIS_VECTOR p10;
      PC_GEOMETRY_BASIS_VECTOR p11;
      PC_GEOMETRY_BASIS_VECTOR p12;
      PC_GEOMETRY_BASIS_VECTOR partial1;
      PC_GEOMETRY_BASIS_VECTOR row1;
      PcVecScale(p12.xyz, *(NUVEC *)&m[2]->m10, input->basis_weights.z);
      PcVecScale(p11.xyz, *(NUVEC *)&m[1]->m10, input->basis_weights.y);
      PcVecScale(p10.xyz, *(NUVEC *)&m[0]->m10, input->basis_weights.x);
      fun_005f74e0(partial1.xyz, p10.xyz, p11.xyz);
      fun_005f74e0(row1.xyz, partial1.xyz, p12.xyz);
      PC_GEOMETRY_BASIS_VECTOR p20;
      PC_GEOMETRY_BASIS_VECTOR p21;
      PC_GEOMETRY_BASIS_VECTOR p22;
      PC_GEOMETRY_BASIS_VECTOR partial2;
      PC_GEOMETRY_BASIS_VECTOR row2;
      PcVecScale(p22.xyz, *(NUVEC *)&m[2]->m20, input->basis_weights.z);
      PcVecScale(p21.xyz, *(NUVEC *)&m[1]->m20, input->basis_weights.y);
      PcVecScale(p20.xyz, *(NUVEC *)&m[0]->m20, input->basis_weights.x);
      fun_005f74e0(partial2.xyz, p20.xyz, p21.xyz);
      fun_005f74e0(row2.xyz, partial2.xyz, p22.xyz);
      row2.x = -row2.x;
      row2.y = -row2.y;
      row2.z = -row2.z;
      PC_GEOMETRY_BASIS_VECTOR cross;
      NuVecCross(&cross.xyz, &row1.xyz, &row2.xyz);
      PC_GEOMETRY_CORNER *corners = output->corners;
      if (input->skin_indices[0] >= 0 && g_unk029f1b14->matrix_count > 1) {
        corners[0] = input->corners[0];
        for (i32 corner = 1; corner < 4; ++corner) {
          NUVEC delta;
          NuVecSub(&delta, &input->corners[corner].position,
                   &input->corners[corner - 1].position);
          corners[corner] = corners[corner - 1];
          for (i32 j = 0; j < 3; ++j) {
            i32 index = input->skin_indices[j];
            if (index >= 0 && index < (i32)g_unk029f1b14->matrix_count) {
              NUVEC transformed;
              f32 weight = (f64)input->skin_weights[j] * (1.0f / 255.0f);
              NuVecMtxTransform(
                  &transformed, &delta,
                  &g_unk029f1b14->matrices[index * 3 + corner - 1]);
              NuVecScale(&transformed, &transformed, weight);
              NuVecAdd(&corners[corner].position, &corners[corner].position,
                       &transformed);
            }
          }
        }
      } else {
        for (i32 corner = 0; corner < 4; ++corner) {
          corners[corner] = input->corners[corner];
        }
      }
      NUMTX matrix;
      matrix.m00 = row2.x;
      matrix.m01 = row2.y;
      matrix.m02 = row2.z;
      matrix.m03 = 0;
      matrix.m10 = cross.x;
      matrix.m11 = cross.y;
      matrix.m12 = cross.z;
      matrix.m13 = 0;
      matrix.m20 = row1.x;
      matrix.m21 = row1.y;
      matrix.m22 = row1.z;
      matrix.m23 = 0;
      matrix.m30 = row0.x;
      matrix.m31 = row0.y;
      matrix.m32 = row0.z;
      matrix.m33 = 1;
      for (i32 corner = 0; corner < 4; ++corner) {
        NuVecMtxTransform(&corners[corner].position, &corners[corner].position,
                          &matrix);
      }
      output->basis_axis.x = row1.x;
      output->basis_axis.y = row1.y;
      output->basis_axis.z = row1.z;
      output->distance_squared = 0;
      for (i32 corner = 0; corner < 4; ++corner) {
        corners[corner].w = input->output_w[corner];
      }
      ++done;
    }
  }
  a->done = done;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006e9c90
u8 FUN_006e9c90(i32 a, Unk006e9c90Arg *b, i32 *c) {
  g_unk029f1b14 = (PC_DYNAMIC_GEOMETRY *)a;
  g_unk029f1b18 = b;
  g_unk029f1b1c = *c;
  FUN_006e8fc0(0, b->f8, 0x64, FUN_006e9550);
  for (i32 i = 0; i < g_unk029f1ab0; i++) {
    if (g_unk029f1ad0[i].v > 0) {
      *c += g_unk029f1ad0[i].v;
    }
  }
  return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e9cf0
i32 PcUpdateGeometryDistances(PC_GEOMETRY_OUTPUT *output,
                              PC_GEOMETRY_SORT_ITEM *items, i32 count) {
  PC_GEOMETRY_BASIS_VECTOR origin;
  origin.x = PcGeometryDistanceOrigin.x;
  origin.y = PcGeometryDistanceOrigin.y;
  origin.z = PcGeometryDistanceOrigin.z;
  for (i32 i = 0; i < count; ++i) {
    PC_GEOMETRY_BASIS_VECTOR delta;
    NUVEC *position = &output[i].corners[2].position;
    NUVEC difference;
    fun_005f7500(difference, origin.xyz, *position);
    delta.xyz = difference;
    output[i].distance_squared = Nu3dPcIncludesVuVecLengthSq(delta);
  }
  for (i32 i = 0; i < count; ++i) {
    items[i].distance_squared = output[items[i].output_index].distance_squared;
  }
  return 1;
}

struct MovieGrabSrc {
  char pad0[0xc];
  i32 *indices;
};

struct MovieSortElem {
  int a;
  float key;
  int c;
};

// FUNCTION: LEGOBATMAN 0x006e9f50
int MovieQuickSort(MovieSortElem *items, int output, int left, int right) {
  MovieSortElem pivot;
  MovieSortElem swap;
  int first = left;
  int last = right;
  int middle = first + (last - first) / 2;
  swap = items[left];
  items[left] = items[middle];
  items[middle] = swap;
  pivot = items[left];
  while (left < right) {
    while (items[right].key < pivot.key && left < right) {
      right--;
    }
    if (left != right) {
      swap = items[left];
      items[left] = items[right];
      items[right] = swap;
      left++;
    }
    while (items[left].key > pivot.key && left < right) {
      left++;
    }
    if (left != right) {
      swap = items[right];
      items[right] = items[left];
      items[left] = swap;
      right--;
    }
    items[left] = pivot;
  }
  middle = left;
  left = first;
  right = last;
  if (left < middle) {
    MovieQuickSort(items, output, left, middle - 1);
  }
  if (right > middle) {
    MovieQuickSort(items, output, middle + 1, right);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006ea120
i32 NuMovieGrabCopyEntries(MovieGrabSrc *src, PC_GEOMETRY_OUTPUT *dest,
                           i32 count) {
  i32 i;
  for (i = 0; i < count; ++i) {
    dest[i] = g_nuInstSurfGeomUnk029f3ed8[src->indices[i * 3]];
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006ea170
void NuScreenDumpRequest_006ea170(char *name, i32 index, i32 a, i32 b) {
  g_nuScreenDumpName = name;
  g_nuScreenDumpPending = 1;
  g_nuScreenDumpIndex = index;
  g_nuScreenDumpUnk029d1050 = a;
  g_nuScreenDumpUnk029d1054 = b;
}

// FUNCTION: LEGOBATMAN 0x006ea1a0
extern "C" void NuScreenDump(void) {
  char name[0x100];
  if (g_nuScreenDumpPending) {
    sprintf(name, "%s_%d.bmp", g_nuScreenDumpName, g_nuScreenDumpIndex);
    NudxFw_GrabThumbnailScreenshotAsBMP(g_nuScreenDumpUnk029d1050,
                                        g_nuScreenDumpUnk029d1054);
    void *file = Unk006dd970(name, 1);
    if (file != NULL) {
      Unk006d3260(file, Unk00529c20(), Unk00529c10());
      Unk006dcb00(file);
    }
    NudxFw_ReleaseThumbnailScreenshotData();
    g_nuScreenDumpPending = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006ea240
i32 NuMovieGrabAttachFrameBuffer(NUMOVIEGRABINFO *info) {
  NUDISPLAYMODE mode = g_unk009d0eec[g_unk009d0ef0];
  info->width = mode.width;
  info->height = mode.height;
  info->buffer =
      NuMemAllocFn(info->bpp * mode.height * mode.width + 0x3c, __FILE__, 0x2e);
  return info->buffer != 0;
}

// FUNCTION: LEGOBATMAN 0x006ea2a0
void NuMovieGrabDetachFrameBuffer(NUMOVIEGRABINFO *info) {
  if (info->buffer != 0) {
    NuMemFreeFn(info->buffer, __FILE__, 0x3f);
    info->buffer = 0;
  }
}

// GLOBAL: LEGOBATMAN 0x009d08d0
extern CD3DCoreGrab g_d3dCoreGrab;

// Grabs the back buffer as a .bmp image and copies its pixels out.
// FUNCTION: LEGOBATMAN 0x006ea2d0
i32 NuMovieGrabGetFrame(NUMOVIEGRABINFO *info) {
  if (info->buffer == 0)
    return 0;
  i32 width = info->width;
  i32 height = info->height;
  u8 *bitmap = 0;
  i32 size = g_d3dCoreGrab.SaveBackBufferAsBMPInMemory(width, height, &bitmap);
  if (size == *(i32 *)(bitmap + 2)) {
    u8 *pixels = bitmap + 0x36;
    if (info->bpp == 4) {
      memcpy(info->buffer, pixels, width * height * 4);
    } else if (info->bpp == 3) {
      for (i32 y = 0; y < info->height; y++) {
        for (i32 x = 0; x < info->width; x++) {
          ((u8 *)info->buffer)[(info->width * y + x) * 3] =
              pixels[(info->width * y + x) * 4];
          ((u8 *)info->buffer)[(info->width * y + x) * 3 + 1] =
              pixels[(info->width * y + x) * 4 + 1];
          ((u8 *)info->buffer)[(info->width * y + x) * 3 + 2] =
              pixels[(info->width * y + x) * 4 + 2];
        }
      }
    }
    NuMemFreeFn(bitmap, __FILE__, 0x87);
    return 1;
  }
  NuMemFreeFn(bitmap, __FILE__, 0x8c);
  return 0;
}

// TCS layout, from saga-pc nu2api/nustencilshadows_PC.h
struct PC_HG_SHADOW_STATE { // size 0x10

  union { // size 0xc

    struct {      // size 0xc
      i32 state0; // 0x0
      i32 state1; // 0x4
      i32 state2; // 0x8
    };

    NUVEC direction;
  }; // 0x0

  union { // size 0x4

    struct {            // size 0x4
      u8 unknown_0c[3]; // 0xc
      i8 state_byte;    // 0xf
    };

    u32 packed_colour;
  }; // 0xc
};

extern f32 PCShadowFarValue;

extern f32 PCShadowNearValue;

extern struct PC_HG_SHADOW_STATE PCShadowState;

// FUNCTION: LEGOBATMAN 0x006ea3d0
void Unk_006ea3d0(void) {}

struct Unk006ea580Surface {
  char pad0[4];
  u16 width;
  u16 height;
};
extern i32 g_unk_029dcc24;
extern Unk006ea580Surface *g_unk_029dcc28;
extern i32 g_unk_009d0a10;
extern i32 g_unk_009d0a14;

struct Unk006ea3e0Surface {
  char pad0[0x34];
  i32 f34;
};
extern i32 g_unk_029dcc2c;
extern i32 g_unk_00adf68c;
extern "C" void PCDeviceClear(u32 count, const struct RECT *rectangles,
                              u32 flags, u32 colour, f32 depth, u32 stencil);

// FUNCTION: LEGOBATMAN 0x006ea3e0
void NuMovieGrabClear(u32 flags, u32 color, f32 z) {
  i32 mode = g_unk_029dcc24;
  u32 f = 0;
  if (mode != 4 || g_unk_029dcc28 != 0) {
    if (flags & 0x100)
      f = 1;
  }
  if (mode != 4 || g_unk_029dcc2c != 0) {
    if (flags & 0x200)
      f |= 6;
    if (flags & 0x800)
      f |= 4;
  }
  if (flags != 0) {
    PCDeviceClear(0, 0, f,
                  ((color & 0xff) << 16) + ((color >> 16) & 0xff) +
                      (color & 0xff000000) + (color & 0xff00),
                  z, 0);
    mode = g_unk_029dcc24;
  }
  if (mode > 0) {
    if (mode > 2) {
      if (mode == 4 && g_unk_029dcc28 != 0) {
        ((Unk006ea3e0Surface *)g_unk_029dcc28)->f34 = g_unk_00adf68c;
        return;
      }
    } else {
      g_d3dCoreGrab.FUN_0052b0e0(mode == 2);
    }
  }
}

struct Unk006ea520Obj {
  char pad0[0x30];
  i32 f30;
};
extern i32 g_unk_009a2194;
extern Unk006ea520Obj *g_unk029dcc08;
void FUN_006ea4b0(Unk006ea520Obj *obj);

struct Unk006ea4b0Grab {
  void FUN_0052d240(Unk006ea520Obj *obj);
  void FUN_0052d320(Unk006ea520Obj *obj);
};
void FUN_006e40d0(Unk006ea520Obj *obj);

// FUNCTION: LEGOBATMAN 0x006ea4b0
void FUN_006ea4b0(Unk006ea520Obj *obj) {
  switch (g_unk_029dcc24) {
  case 1:
  case 2:
    if (obj != 0)
      obj->f30 = g_unk_00adf68c;
    ((Unk006ea4b0Grab *)&g_d3dCoreGrab)->FUN_0052d240(obj);
    return;
  case 3:
    if (obj != 0)
      obj->f30 = g_unk_00adf68c;
    ((Unk006ea4b0Grab *)&g_d3dCoreGrab)->FUN_0052d320(obj);
    return;
  case 4:
    FUN_006e40d0(obj);
    return;
  default:
    FUN_006e40d0(obj);
  }
}

// FUNCTION: LEGOBATMAN 0x006ea520
void FUN_006ea520(i32 v) {
  if (g_unk_009a2194 == v) {
    if (v != -1) {
      return;
    }
  } else if (v != -1) {
    g_unk_009a2194 = v;
  }
  if (g_unk029dcc08 != 0) {
    g_unk029dcc08->f30 = g_unk_00adf68c;
  }
  FUN_006ea4b0(g_unk029dcc08);
}

// FUNCTION: LEGOBATMAN 0x006ea560
void FUN_006ea560(char flag) { g_d3dCoreGrab.FUN_0052bb00(flag, flag, 0); }

// FUNCTION: LEGOBATMAN 0x006ea580
void Unk_006ea580(i32 *width, i32 *height) {
  if (g_unk_029dcc24 > 0) {
    if (g_unk_029dcc24 > 3) {
      if (g_unk_029dcc24 == 4) {
        *width = g_unk_029dcc28->width;
        *height = g_unk_029dcc28->height;
        return;
      }
    } else {
      *width = g_unk_009d0a10;
      *height = g_unk_009d0a14;
      return;
    }
  }
  Unk_006e40d0();
  *height = 0;
  *width = 0;
}

struct PcEffSurfReset {
  void Reset();
};
extern PcEffSurfReset g_unk_029dddd0;
extern PcEffSurfReset g_unk_029ddd94;

// FUNCTION: LEGOBATMAN 0x006ea5f0
void FUN_006ea5f0(void) {
  g_unk_029dddd0.Reset();
  g_unk_029ddd94.Reset();
}

// FUNCTION: LEGOBATMAN 0x006ea610
void Unk_006ea610(void) {}

// FUNCTION: LEGOBATMAN 0x006ea620
void FUN_006ea620(void) { g_d3dCoreGrab.FUN_0052b1c0(); }

// FUNCTION: LEGOBATMAN 0x006ea630
void Unk_006ea630(void) {}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006ea640
void NuRndrShadowDirCol(const NUVEC *direction, u32 colour, f32 near_distance,
                        f32 far_distance) {
  PCShadowState.direction = *direction;
  PCShadowNearValue = near_distance;
  PCShadowFarValue = far_distance;
  PCShadowState.packed_colour =
      ((colour >> 1) & 0x007f7f7fu) + (colour & 0xff000000u) * 2u;
}

#include "../../numath/numtx.h"

// TCS layout, from saga-pc nu2api/nustencilshadows_PC.h
struct PC_HG_SHADOW_PACKET { // size 0x68
  NUMTX matrix;              // 0x00
  void *ellipse;             // 0x40
  void *cylinder;            // 0x44
  void *third_shape;         // 0x48
  i32 state0;                // 0x4c
  i32 state1;                // 0x50
  i32 state2;                // 0x54
  i32 state_byte;            // 0x58
  f32 near_value;            // 0x5c
  f32 far_value;             // 0x60
  u8 ellipse_count;          // 0x64
  u8 cylinder_count;         // 0x65
  u8 third_count;            // 0x66
  u8 sequence;               // 0x67
};

extern i32 PCShadowPacketSequence;

extern struct PC_HG_SHADOW_PACKET PCShadowPackets[280];

extern i32 PCShadowPacketCount;

extern i32 g_unk029dcc50;
extern "C" void PCDeviceReleaseTexture(void **texture);
extern void *g_unk029dcc44;

extern "C" void PCDeviceDrawPrimitiveUPPc(i32 type, u32 count, void *data,
                                          u32 stride);
extern i32 g_unk029f4634;
extern char *g_unk029f4638;
extern u32 g_unk029f463c;
extern u32 *g_unk029e3c58;
extern i32 *g_unk029ee870;

extern "C" void PCDeviceSetVertexShader(struct IDirect3DVertexShader9 *shader);
extern "C" void PCDeviceSetPixelShader(struct IDirect3DPixelShader9 *shader);
extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
extern "C" void PCDeviceSetTexture(u32 stage, void *texture);
extern "C" void PCDeviceSetTextureStageState(u32 stage, u32 type, u32 value);
extern "C" void PCDeviceSetVertexDeclaration(void *decl);
extern "C" void PCDeviceSetStreamSource(u32 stream, void *buffer, u32 offset,
                                        u32 stride);
extern "C" void PCDeviceDrawPrimitive(i32 type, u32 start, u32 count);
extern void *g_unk009d0fb4;
extern void *g_unk029dcc30;

extern MovieVB *g_unk029dcc30_vb;
extern u32 g_unk009d0a10;
extern u32 g_unk009d0a14;

// FUNCTION: LEGOBATMAN 0x006ea690
void MovieGrab_CreateQuadVB() {
  MovieVtx *v;
  if (g_unk029dcc30_vb) {
    g_unk029dcc30_vb->vtbl->Release(g_unk029dcc30_vb);
    g_unk029dcc30_vb = 0;
  }
  PCDeviceCreateVertexBuffer(0x70, 0, 0, 1, &g_unk029dcc30_vb);
  if (g_unk029dcc30_vb->vtbl->Lock(g_unk029dcc30_vb, 0, 0, (void **)&v, 0) >=
      0) {
    v[0].x = 0.0f;
    v[0].y = 0.0f;
    v[0].z = 0.5f;
    v[0].rhw = 1.0f;
    v[0].color = 0x80000000;
    v[1].x = (f32)g_unk009d0a10;
    v[1].y = 0.0f;
    v[1].z = 0.5f;
    v[1].rhw = 1.0f;
    v[1].color = 0x80000000;
    v[2].x = (f32)g_unk009d0a10;
    v[2].y = (f32)g_unk009d0a14;
    v[2].z = 0.5f;
    v[2].rhw = 1.0f;
    v[2].color = 0x80000000;
    v[3].x = 0.0f;
    v[3].y = (f32)g_unk009d0a14;
    v[3].z = 0.5f;
    v[3].rhw = 1.0f;
    v[3].color = 0x80000000;
    g_unk029dcc30_vb->vtbl->Unlock(g_unk029dcc30_vb);
  }
}

// FUNCTION: LEGOBATMAN 0x006ea7e0
void MovieGrab_SetupQuadState() {
  PCDeviceSetVertexShader(0);
  PCDeviceSetPixelShader(0);
  PCDeviceSetRenderState(0xe, 0);
  PCDeviceSetRenderState(0x89, 0);
  PCDeviceSetRenderState(0x1d, 0);
  PCDeviceSetTexture(0, 0);
  PCDeviceSetTextureStageState(0, 1, 2);
  PCDeviceSetTextureStageState(0, 2, 0);
  PCDeviceSetTextureStageState(0, 4, 2);
  PCDeviceSetTextureStageState(0, 5, 0);
  PCDeviceSetTextureStageState(1, 1, 1);
  PCDeviceSetTextureStageState(1, 4, 1);
  PCDeviceSetRenderState(0x34, 1);
  PCDeviceSetRenderState(0xb9, 0);
  PCDeviceSetRenderState(0x38, 6);
  PCDeviceSetRenderState(0x37, 2);
  PCDeviceSetRenderState(0x35, 2);
  PCDeviceSetRenderState(0x36, 2);
  PCDeviceSetRenderState(0x39, 0);
  PCDeviceSetRenderState(0x3a, 0xff);
  PCDeviceSetRenderState(0x3b, 0xff);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0x1b, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0xab, 1);
  PCDeviceSetRenderState(0x13, 8);
  PCDeviceSetRenderState(0x14, 7);
  PCDeviceSetVertexDeclaration(g_unk009d0fb4);
  PCDeviceSetStreamSource(0, g_unk029dcc30, 0, 0x1c);
  PCDeviceDrawPrimitive(6, 0, 2);
}

// FUNCTION: LEGOBATMAN 0x006ea930
void FUN_006ea930() {
  PCDeviceDrawPrimitiveUPPc(4, g_unk029f4634 / 3, g_unk029f4638, 0xc);
  for (u32 i = 0; i < g_unk029f463c; i++) {
    PCDeviceDrawPrimitiveUPPc(6, g_unk029ee870[i] - 2,
                              g_unk029f4638 + g_unk029e3c58[i] * 12, 0x48);
  }
}

extern i32 g_shadowMethod;
extern "C" void PCDeviceSetWorldIdentity(void);
extern u8 g_unk0094c0a4;
extern i32 g_unk029f4630;
extern void *g_unk029dcc40;
void FUN_00727880(i32 a, i32 b);

// FUNCTION: LEGOBATMAN 0x006ea9b0
void FUN_006ea9b0() {
  if (!g_unk0094c0a4 || g_shadowMethod != 1 || !g_unk029f4630) {
    g_unk029f4630 = 0;
    g_unk029f4634 = 0;
    g_unk029f463c = 0;
    return;
  }
  FUN_00727880(0x80, 0);
  PCDeviceSetVertexShader(0);
  PCDeviceSetPixelShader(0);
  PCDeviceSetTexture(0, 0);
  PCDeviceSetWorldIdentity();
  PCDeviceSetVertexDeclaration(g_unk029dcc40);
  PCDeviceSetRenderState(0xe, 0);
  PCDeviceSetRenderState(7, 1);
  PCDeviceSetRenderState(0x17, 4);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 1);
  PCDeviceSetRenderState(0x13, 1);
  PCDeviceSetRenderState(0x14, 2);
  g_d3dCoreGrab.FUN_0052bb00(1, 1, 0);
  PCDeviceSetRenderState(0x34, 1);
  PCDeviceSetRenderState(0xb9, 0);
  PCDeviceSetRenderState(0x38, 8);
  PCDeviceSetRenderState(0x37, 1);
  PCDeviceSetRenderState(0x35, 1);
  PCDeviceSetRenderState(0x36, 1);
  PCDeviceSetRenderState(0x39, 0xff);
  PCDeviceSetRenderState(0x3a, 0xff);
  PCDeviceSetRenderState(0x3b, 0xff);
  PCDeviceSetRenderState(0x16, 2);
  PCDeviceSetRenderState(0x36, 4);
  FUN_006ea930();
  PCDeviceSetRenderState(0x16, 3);
  PCDeviceSetRenderState(0x36, 5);
  FUN_006ea930();
  PCDeviceSetRenderState(0x1b, 0);
  g_d3dCoreGrab.FUN_0052bb00(0, 0, 0);
  MovieGrab_SetupQuadState();
  PCDeviceSetRenderState(7, 1);
  PCDeviceSetRenderState(0x34, 0);
  PCDeviceSetRenderState(0xe, 1);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(0x16, 3);
  g_unk029f463c = 0;
  g_unk029f4634 = 0;
  g_unk029f4630 = 0;
}

// FUNCTION: LEGOBATMAN 0x006eab50
void FUN_006eab50() { PCDeviceReleaseTexture(&g_unk029dcc44); }

void FUN_006ea690(void);

// FUNCTION: LEGOBATMAN 0x006eab60
void MovieReleaseTextureAndFinish() {
  PCDeviceReleaseTexture(&g_unk029dcc44);
  FUN_006ea690();
}

// FUNCTION: LEGOBATMAN 0x006eab80
void FUN_006eab80(i32 v) { g_unk029dcc50 = v; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006eabc0
void PCEnqueueHierarchyShadowGroup(NUMTX *matrix, void *ellipse,
                                   i32 ellipse_count, void *cylinder,
                                   i32 cylinder_count, void *third,
                                   i32 third_count) {
  if (PCShadowPacketCount >= 280) {
    return;
  }
  PCShadowPackets[PCShadowPacketCount].near_value = PCShadowNearValue;
  PCShadowPackets[PCShadowPacketCount].far_value = PCShadowFarValue;
  PCShadowPackets[PCShadowPacketCount].state0 = PCShadowState.state0;
  PCShadowPackets[PCShadowPacketCount].state1 = PCShadowState.state1;
  PCShadowPackets[PCShadowPacketCount].state2 = PCShadowState.state2;
  PCShadowPackets[PCShadowPacketCount].state_byte = PCShadowState.state_byte;
  PCShadowPackets[PCShadowPacketCount].matrix = *matrix;
  PCShadowPackets[PCShadowPacketCount].ellipse = ellipse;
  PCShadowPackets[PCShadowPacketCount].ellipse_count = (u8)ellipse_count;
  PCShadowPackets[PCShadowPacketCount].cylinder = cylinder;
  PCShadowPackets[PCShadowPacketCount].cylinder_count = (u8)cylinder_count;
  PCShadowPackets[PCShadowPacketCount].third_shape = third;
  PCShadowPackets[PCShadowPacketCount].third_count = (u8)third_count;
  PCShadowPackets[PCShadowPacketCount].sequence = (u8)PCShadowPacketSequence;
  ++PCShadowPacketCount;
  ++PCShadowPacketSequence;
}

// GLOBAL: LEGOBATMAN 0x00b102d4
extern i32 PCRndrGlobalId;
// GLOBAL: LEGOBATMAN 0x00b102d8
extern u16 PCRndrAmbientId;
// GLOBAL: LEGOBATMAN 0x00b102ec
extern i32 PCRndrAmbientFlag;
// GLOBAL: LEGOBATMAN 0x00b102f0
extern f32 PCRndrAmbientR;
// GLOBAL: LEGOBATMAN 0x00b102f4
extern f32 PCRndrAmbientG;
// GLOBAL: LEGOBATMAN 0x00b102f8
extern f32 PCRndrAmbientB;

struct Unk6eaf10 {
  i32 f0;
  i32 f4;
  char pad8[2];
  i16 fa;
  i32 fc;
  i16 f10;
  char pad12[6];
  i16 f18;
  i16 f1a;
  char pad1c[4];
  i16 f20;
};

struct Unk6eac90Group {
  void *ellipse;
  void *cylinder;
  void *third;
  u8 ellipse_count;
  u8 cylinder_count;
  u8 third_count;
  u8 joint;
};
struct Unk6eac90Obj {
  char pad0[0x19c];
  Unk6eac90Group *groups;
  u8 disabled;
};
extern u8 g_shadowsEnabled;
extern i32 g_shadowMethod;
extern i32 g_unk009a727c;
void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);

// FUNCTION: LEGOBATMAN 0x006eac90
void FUN_006eac90(Unk6eac90Obj *obj, NUMTX *parent, NUMTX *base, u8 *remap) {
  if (g_shadowsEnabled != 0 && g_shadowMethod == 1) {
    Unk6eac90Group *g = obj->groups;
    if (g != NULL && obj->disabled == 0 && g->joint != 0xff) {
      do {
        if (PCShadowPacketCount < 0x118 && g_unk009a727c != 0) {
          NUMTX tmp;
          if (remap != NULL)
            NuMtxMulVU0(&tmp, &base[remap[g->joint]], parent);
          else
            NuMtxMulVU0(&tmp, &base[g->joint], parent);
          PCEnqueueHierarchyShadowGroup(&tmp, g->ellipse, g->ellipse_count,
                                        g->cylinder, g->cylinder_count,
                                        g->third, g->third_count);
          g_unk029f2b34 = 1;
        }
        g++;
      } while (g->joint != 0xff);
    }
  }
}

// GLOBAL: LEGOBATMAN 0x029f44d0
extern u8 g_unk029f44d0[];

// FUNCTION: LEGOBATMAN 0x006ead80
u8 *Unk_006ead80(void) { return g_unk029f44d0; }

// GLOBAL: LEGOBATMAN 0x029ee87c
extern i32 g_unk029ee87c;
// GLOBAL: LEGOBATMAN 0x029dcac4
extern i32 g_unk029dcac4;
// GLOBAL: LEGOBATMAN 0x029f3d18
extern u32 **g_unk029f3d18;
// GLOBAL: LEGOBATMAN 0x00b05ffc
extern char g_unk00b05ffc[];
void Unk_006e40e0(void);

// FUNCTION: LEGOBATMAN 0x006ead90
void Unk_006ead90(void) {
  g_unk029f3d18 = (u32 **)g_unk00b05ffc;
  g_unk029ee87c = g_unk029dcac4;
}

// FUNCTION: LEGOBATMAN 0x006eadb0
u32 **Unk_006eadb0(void) {
  *g_unk029f3d18 = (u32 *)(((u32)*g_unk029f3d18 + 15) & ~15);
  return g_unk029f3d18;
}

// FUNCTION: LEGOBATMAN 0x006eadd0
i32 Unk_006eadd0(void) { return g_unk029ee87c; }

// FUNCTION: LEGOBATMAN 0x006eade0
void NuDisplayListCheckStreamOverflow(void) {
  if ((u32)*g_unk029f3d18 > (u32)g_unk029ee87c) {
    Unk_006e40e0();
  }
}

struct Unk006eae00Obj {
  i32 f0;
  i32 f4;
};

// FUNCTION: LEGOBATMAN 0x006eae00
static __declspec(noinline) void Unk_006eae00(Unk006eae00Obj *o, i32 v) {
  o->f4 = v;
}

// Keeps Unk_006eae00 alive and static; the exe has no reference to it.
void Unk_InlineUser_006eae00(Unk006eae00Obj *o, i32 v) { Unk_006eae00(o, v); }

struct Unk006eae10Obj {
  u8 f0;
  u8 f1;
};

// FUNCTION: LEGOBATMAN 0x006eae10
static __declspec(noinline) void Unk_006eae10(Unk006eae10Obj *o) { o->f1 = 3; }

// Keeps Unk_006eae10 alive and static; the exe has no reference to it.
void Unk_InlineUser_006eae10(Unk006eae10Obj *o) { Unk_006eae10(o); }

// FUNCTION: LEGOBATMAN 0x006eae20
static __declspec(noinline) void Unk_006eae20(Unk006eae10Obj *o) { o->f1 = 0; }

// Keeps Unk_006eae20 alive and static; the exe has no reference to it.
void Unk_InlineUser_006eae20(Unk006eae10Obj *o) { Unk_006eae20(o); }

// FUNCTION: LEGOBATMAN 0x006eae30
static __declspec(noinline) void Unk_006eae30(Unk006eae10Obj *o) { o->f1 = 1; }

// Keeps Unk_006eae30 alive and static; the exe has no reference to it.
void Unk_InlineUser_006eae30(Unk006eae10Obj *o) { Unk_006eae30(o); }

// FUNCTION: LEGOBATMAN 0x006eae40
static __declspec(noinline) void Unk_006eae40(Unk006eae10Obj *o) { o->f1 = 4; }

// Keeps Unk_006eae40 alive and static; the exe has no reference to it.
void Unk_InlineUser_006eae40(Unk006eae10Obj *o) { Unk_006eae40(o); }

struct PcDlItem { // size 0x10
  u8 type;        // 0x0
  u8 id;          // 0x1
  u8 pad2[2];
  void *next; // 0x4
  u32 data[2];
};

static __forceinline void PcItemSetOpCases(PcDlItem *item, u8 op) {
  switch (op) {
  case 3:
    item->id = 3;
    break;
  case 0:
    item->id = 0;
    break;
  case 1:
    item->id = 1;
    break;
  case 4:
    item->id = 4;
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x006eae50
static __declspec(noinline) void PcItemSetOp(PcDlItem *item, u8 op) {
  PcItemSetOpCases(item, op);
}

// Keeps PcItemSetOp alive and static; the exe has no reference to it.
void Unk_InlineUser_006eae50(PcDlItem *item, u8 *op) {
  PcItemSetOp(item, op[0]);
  PcItemSetOp(item + 1, op[1]);
}

// FUNCTION: LEGOBATMAN 0x006eaec0
static __declspec(noinline) void PcItemInit(PcDlItem *item, u8 type, u8 op,
                                            void *next) {
  item->type = type;
  item->next = next;
  PcItemSetOpCases(item, op);
}

struct PcDlStream {
  u8 pad0[0x24];
  PcDlItem *cursor; // 0x24
};

// FUNCTION: LEGOBATMAN 0x006eae90
static __declspec(noinline) PcDlItem *PcStreamAdd(PcDlStream *s, u8 type,
                                                  void *next) {
  s->cursor->type = type;
  s->cursor->id = 3;
  s->cursor->next = next;
  s->cursor++;
  return s->cursor - 1;
}

// Keeps PcStreamAdd alive and static; the exe has no reference to it.
void Unk_InlineUser_006eae90(PcDlStream *s, u8 *type, void **next) {
  PcStreamAdd(s, type[0], next[0]);
  PcStreamAdd(s + 1, type[1], next[1]);
}

// Keeps PcItemInit alive and static; the exe has no reference to it.
void Unk_InlineUser_006eaec0(PcDlItem *item, u8 *op, void **next) {
  PcItemInit(item, op[0], op[1], next[0]);
  PcItemInit(item + 1, op[2], op[3], next[1]);
}

// FUNCTION: LEGOBATMAN 0x006eaf10
void FUN_006eaf10(Unk6eaf10 *o) {
  o->f0 = 0;
  o->f4 = -1;
  o->fc = -1;
  o->f10 = -1;
  o->f18 = -1;
  o->f1a = -1;
  o->fa = -1;
  o->f20 = -1;
}
// write it here

// FUNCTION: LEGOBATMAN 0x006eaf40
void Unk_006eaf40(void) {}

// FUNCTION: LEGOBATMAN 0x006eaf50
void NuRndrSetAmbientLightPS(NUVEC *colour) {
  PCRndrAmbientR = colour->x;
  PCRndrAmbientG = colour->y;
  PCRndrAmbientB = colour->z;
  PCRndrGlobalId++;
  PCRndrAmbientId++;
  PCRndrAmbientFlag = 0;
}

struct SpecMtx {
  f32 m[16];
};
struct SpecState {
  SpecMtx mtx;
  NUVEC colour;
  NUVEC direction;
};
extern SpecState PCRndrSpecular; // 0x00b10448

struct ViewportMtxCopy;
ViewportMtxCopy *FUN_007163b0(void);
struct V3 {
  f32 x, y, z;
};
extern V3 g_unkb102fc, g_unkb10308, g_unkb10314, g_unkb10320, g_unkb1032c,
    g_unkb10338;
void NuVecMtxRotate(V3 *out, V3 *v, void *m);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);

// FUNCTION: LEGOBATMAN 0x006eaf90
void FUN_006eaf90(V3 *a0, V3 *a1, V3 *a2, V3 *a3, V3 *a4, V3 *a5) {
  void *vp = (void *)FUN_007163b0();
  g_unkb10320 = *a1;
  g_unkb1032c = *a3;
  g_unkb10338 = *a5;
  NuVecMtxRotate(&g_unkb102fc, a0, vp);
  NuVecMtxRotate(&g_unkb10308, a2, vp);
  NuVecMtxRotate(&g_unkb10314, a4, vp);
  NuVecNorm(&g_unkb102fc, &g_unkb102fc);
  NuVecNorm(&g_unkb10308, &g_unkb10308);
  NuVecNorm(&g_unkb10314, &g_unkb10314);
  ++PCRndrGlobalId;
  ++PCRndrAmbientId;
  PCRndrAmbientFlag = 0;
}

extern V3 g_unkb10344, g_unkb10350, g_unkb1035c, g_unkb10368, g_unkb10374,
    g_unkb10380;

// FUNCTION: LEGOBATMAN 0x006eb080
void FUN_006eb080(V3 *a0, V3 *a1, V3 *a2, V3 *a3, V3 *a4, V3 *a5) {
  void *vp = (void *)FUN_007163b0();
  g_unkb10368 = *a1;
  g_unkb10374 = *a3;
  g_unkb10380 = *a5;
  NuVecMtxRotate(&g_unkb10344, a0, vp);
  NuVecMtxRotate(&g_unkb10350, a2, vp);
  NuVecMtxRotate(&g_unkb1035c, a4, vp);
  NuVecNorm(&g_unkb10344, &g_unkb10344);
  NuVecNorm(&g_unkb10350, &g_unkb10350);
  NuVecNorm(&g_unkb1035c, &g_unkb1035c);
  ++PCRndrGlobalId;
  ++PCRndrAmbientId;
  PCRndrAmbientFlag = 0;
}

struct Unk_b1038c {
  V3 pos;
  f32 invw;
};

// GLOBAL: LEGOBATMAN 0x00b1038c
extern Unk_b1038c g_unkb1038c[5];
// GLOBAL: LEGOBATMAN 0x00b103dc
extern V3 g_unkb103dc[5];
// GLOBAL: LEGOBATMAN 0x00b104a0
extern u8 g_unkb104a0;

// FUNCTION: LEGOBATMAN 0x006eb170
i32 FUN_006eb170(nuvec4_s *position, V3 *colour, u32 count) {
  numtx_s *vp = (numtx_s *)FUN_007163b0();
  g_unkb104a0 = (u8)count;
  NuMemCpy(g_unkb103dc, colour, count * sizeof(V3));
  for (u32 i = 0; i != count; i++) {
    NuVecMtxTransform((nuvec_s *)&g_unkb1038c[i].pos, (nuvec_s *)&position[i],
                      vp);
    g_unkb1038c[i].invw = 1.0f / position[i].w;
  }
  ++PCRndrGlobalId;
  ++PCRndrAmbientId;
  PCRndrAmbientFlag = 0;
  return 1;
}

// GLOBAL: LEGOBATMAN 0x00b10418
extern V3 g_unkb10418;
// GLOBAL: LEGOBATMAN 0x00b10424
extern V3 g_unkb10424;
// GLOBAL: LEGOBATMAN 0x00b10430
extern f32 g_unkb10430;
// GLOBAL: LEGOBATMAN 0x00b10434
extern V3 g_unkb10434;
// GLOBAL: LEGOBATMAN 0x00b10440
extern f32 g_unkb10440;

// FUNCTION: LEGOBATMAN 0x006eb200
void FUN_006eb200(nuvec4_s *position, nuvec4_s *direction, V3 *colour) {
  numtx_s *vp = (numtx_s *)FUN_007163b0();
  g_unkb10418 = *colour;
  NuVecMtxTransform((nuvec_s *)&g_unkb10424, (nuvec_s *)position, vp);
  NuVecMtxRotate(&g_unkb10434, (V3 *)direction, vp);
  g_unkb10430 = 1.0f / position->w;
  g_unkb10440 = direction->w;
  ++PCRndrGlobalId;
  ++PCRndrAmbientId;
  PCRndrAmbientFlag = 0;
}

// FUNCTION: LEGOBATMAN 0x006eb280
i32 NuRndrStateSetSpecularLight(const SpecMtx *matrix, const NUVEC *colour) {
  PCRndrSpecular.mtx = *matrix;
  PCRndrSpecular.colour = *colour;
  ++PCRndrGlobalId;
  ++PCRndrAmbientId;
  PCRndrAmbientFlag = 0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006eb2d0
void NuRndrStateSetSpecularLightEx(const NUVEC *direction,
                                   const SpecMtx *matrix, const NUVEC *colour) {
  PCRndrSpecular.mtx = *matrix;
  PCRndrSpecular.colour = *colour;
  PCRndrSpecular.direction = *direction;
  ++PCRndrGlobalId;
  ++PCRndrAmbientId;
  PCRndrAmbientFlag = 0;
}

struct DLVertexGroupCursor {
  union {
    u32 addr;
    u32 *u32_ptr;
    f32 *f32_ptr;
    void *void_ptr;
  };
};

// The render state as 0x006eb680 and 0x006eb840 see it.
struct MovieRndrState {
  u8 pad000[0x24];
  void *light_packet_cache; // 0x024
  u8 pad028[0x1d9 - 0x28];
  u8 const_alpha_enabled; // 0x1d9
  u8 state_01da;          // 0x1da
  u8 pad1db[0x1f0 - 0x1db];
  void *camera_packet_cache; // 0x1f0
  u8 pad1f4[0x24c - 0x1f4];
  void *fog_packet_cache;   // 0x24c
  u32 fog_state_word;       // 0x250
  f32 fog_value_0254;       // 0x254
  f32 fog_value_0258;       // 0x258
  u32 fog_pointer_025c;     // 0x25c
  f32 fog_density;          // 0x260
  f32 fog_value_0264;       // 0x264
  f32 fog_value_0268;       // 0x268
  void *konst_packet_cache; // 0x26c
  u8 pad270[0x284 - 0x270];
  void *reflection_packet_cache; // 0x284
};
struct DLVertexGroupSource {
  u8 count;
  u8 pad1;
  u8 flags;
  u8 pad3;
  i8 *values;
};
extern DLVertexGroupCursor *NuDisplayListStreamCursor;
extern DLVertexGroupSource *NuPrimVertexGroupSource;

struct ViewportMtxCopy {
  f32 m[16];
};
extern ViewportMtxCopy g_unkb104bc;
extern i32 g_unkb104b8;
extern f32 g_unkb104fc, g_unkb10500, g_unkb10504, g_unkb10508, g_unkb1050c,
    g_unkb10510;
extern f32 g_unkb10538, g_unkb1053c, g_unkb10540, g_unkb10544;
extern u16 g_unkb102e0;
extern i32 g_unk029f3f74, g_unk029f3f78;
ViewportMtxCopy *FUN_007163b0(void);
f32 *FUN_007163c0(void);
void NuVpGetPosition2(f32 *x, f32 *y);
void NuVpGetSize2(f32 *width, f32 *height);

// FUNCTION: LEGOBATMAN 0x006eb340
void FUN_006eb340(void) {
  f32 *scissor = FUN_007163c0();
  g_unkb104bc = *FUN_007163b0();
  g_unkb104fc = scissor[0];
  g_unkb10500 = scissor[5];
  g_unkb10504 = scissor[10];
  g_unkb10508 = scissor[11];
  g_unkb1050c = scissor[14];
  g_unkb10510 = scissor[15];
  NuVpGetPosition2(&g_unkb10538, &g_unkb1053c);
  NuVpGetSize2(&g_unkb10540, &g_unkb10544);
  {
    f64 sx = (f64)g_unk029f3f74 / 640.0;
    g_rndr_state_global_id += 1;
    g_unkb102e0 += 1;
    g_unkb104b8 = 0;
    g_unkb10538 *= sx;
    g_unkb10540 *= sx;
  }
  {
    f64 sy = (f64)g_unk029f3f78 / 224.0;
    g_unkb1053c *= sy;
    g_unkb10544 *= sy;
  }
}

// GLOBAL: LEGOBATMAN 0x00b10518
extern i32 g_unk00b10518;
// GLOBAL: LEGOBATMAN 0x00b10514
extern i32 g_unk00b10514;
// GLOBAL: LEGOBATMAN 0x00b102e2
extern u16 g_unk00b102e2;

// FUNCTION: LEGOBATMAN 0x006eb420
void FUN_006eb420(i32 value) {
  g_unk00b10518 = value;
  PCRndrGlobalId += 1;
  g_unk00b102e2 += 1;
  g_unk00b10514 = 0;
}

struct Unk6eb4c0Out {
  VuVec pos;
  VuVec a[3];
  VuVec b[3];
  VuVec c[3];
  VuVec d[3];
  numtx_s mtx;
  NUVEC t;
};
struct Unk6eb4c0Src {
  u8 pad0[0x28];
  NUVEC pos;  // 0x28
  NUVEC b[3]; // 0x34
  NUVEC a[3]; // 0x58
  NUVEC d[3]; // 0x7c
  NUVEC c[3]; // 0xa0
  u8 pad_c4[0x180 - 0xc4];
  numtx_s mtx; // 0x180
  NUVEC t;     // 0x1c0
};
struct RndrGlobal;

// FUNCTION: LEGOBATMAN 0x006eb450
i32 Unk_006eb450(void) { return g_unk00b10518; }

// GLOBAL: LEGOBATMAN 0x00b1051c
extern f32 g_unk00b1051c;
// GLOBAL: LEGOBATMAN 0x00b10520
extern f32 g_unk00b10520;
// GLOBAL: LEGOBATMAN 0x00b10524
extern u32 g_unk00b10524;
// GLOBAL: LEGOBATMAN 0x00b10528
extern f32 g_unk00b10528;
// GLOBAL: LEGOBATMAN 0x00b1052c
extern f32 g_unk00b1052c;
// GLOBAL: LEGOBATMAN 0x00b10530
extern f32 g_unk00b10530;

// FUNCTION: LEGOBATMAN 0x006eb460
void NuRndrStateSetFogState(f32 near_distance, f32 far_distance, u32 colour,
                            f32 density, f32 a, f32 b) {
  g_unk00b1051c = near_distance;
  g_unk00b10520 = far_distance;
  g_unk00b10524 = colour;
  g_unk00b10528 = density;
  g_unk00b10514 = 0;
  g_unk00b1052c = a;
  g_unk00b10530 = b;
  ++PCRndrGlobalId;
  ++g_unk00b102e2;
}

// FUNCTION: LEGOBATMAN 0x006eb4c0
void *FUN_006eb4c0(RndrGlobal *g) {
  Unk6eb4c0Src *o = (Unk6eb4c0Src *)g;
  NuDisplayListStreamCursor->addr =
      (NuDisplayListStreamCursor->addr + 0xf) & ~0xfU;
  DLVertexGroupCursor *cursor = NuDisplayListStreamCursor;
  Unk6eb4c0Out *out = (Unk6eb4c0Out *)cursor->void_ptr;
  cursor->addr += sizeof(Unk6eb4c0Out);
  out->pos.x = o->pos.x;
  out->pos.y = o->pos.y;
  out->pos.z = o->pos.z;
  out->pos.w = 1.0f;
  i32 i;
  for (i = 0; i != 3; i++) {
    out->a[i].x = o->a[i].x;
    out->a[i].y = o->a[i].y;
    out->a[i].z = o->a[i].z;
    out->a[i].w = 1.0f;
    out->b[i].xyz = o->b[i];
    out->b[i].w = 1.0f;
  }
  for (i = 0; i != 3; i++) {
    out->c[i].x = o->c[i].x;
    out->c[i].y = o->c[i].y;
    out->c[i].z = o->c[i].z;
    out->c[i].w = 1.0f;
    out->d[i].xyz = o->d[i];
    out->d[i].w = 1.0f;
  }
  out->mtx = o->mtx;
  out->t = o->t;
  return out;
}

// FUNCTION: LEGOBATMAN 0x006eb5c0
void *FUN_006eb5c0(char *o) {
  NuDisplayListStreamCursor->addr =
      (NuDisplayListStreamCursor->addr + 0xf) & ~0xfU;
  DLVertexGroupCursor *cursor = NuDisplayListStreamCursor;
  void *packet = cursor->void_ptr;
  *cursor->u32_ptr = *(u8 *)(o + 0x1d9);
  cursor->addr += sizeof(u32);
  f32 *&p = cursor->f32_ptr;
  f32 **c = &p;
  if (*(u8 *)(o + 0x1d9) != 0) {
    *(*c)++ = *(f32 *)(o + 0x1dc);
  } else {
    *(*c)++ = 1.0f;
  }
  if (*(u8 *)(o + 0x1da) != 0) {
    *(*c)++ = *(f32 *)(o + 0x1e4);
    *(*c)++ = *(f32 *)(o + 0x1e8);
    *(*c)++ = *(f32 *)(o + 0x1ec);
  } else {
    *(*c)++ = 1.0f;
    *(*c)++ = 1.0f;
    *(*c)++ = 1.0f;
  }
  return packet;
}

// FUNCTION: LEGOBATMAN 0x006eb650
void *FUN_006eb650(char *o) {
  NuDisplayListStreamCursor->addr =
      (NuDisplayListStreamCursor->addr + 0xf) & ~0xfU;
  DLVertexGroupCursor *cursor = NuDisplayListStreamCursor;
  void *packet = cursor->void_ptr;
  *cursor->u32_ptr = *(u32 *)(o + 0x280);
  cursor->addr += sizeof(u32);
  return packet;
}

// FUNCTION: LEGOBATMAN 0x006eb680
void *FUN_006eb680(char *o) {
  MovieRndrState *state = (MovieRndrState *)o;
  DLVertexGroupCursor *cursor;
  void *packet;
  f32 *field;
  NuDisplayListStreamCursor->addr =
      (NuDisplayListStreamCursor->addr + 0xf) & ~0xfU;
  cursor = NuDisplayListStreamCursor;
  packet = cursor->void_ptr;
  *cursor->u32_ptr = state->fog_state_word;
  cursor->addr += sizeof(u32);
  if (state->fog_state_word != 0) {
    *cursor->u32_ptr = state->fog_pointer_025c;
    cursor->addr += sizeof(u32);
    field = cursor->f32_ptr;
    *field = state->fog_value_0254;
    cursor->void_ptr = field + 1;
    field = cursor->f32_ptr;
    *field = state->fog_value_0258;
    cursor->void_ptr = field + 1;
    field = cursor->f32_ptr;
    *field = state->fog_density;
    cursor->void_ptr = field + 1;
    field = cursor->f32_ptr;
    *field = state->fog_value_0264;
    cursor->void_ptr = field + 1;
    field = cursor->f32_ptr;
    *field = state->fog_value_0268;
    cursor->void_ptr = field + 1;
  }
  return packet;
}

// FUNCTION: LEGOBATMAN 0x006eb710
void *DisplayListBuildVertexGroupPacket(void *unused) {
  DLVertexGroupCursor *cursor;
  u32 *packet;
  f32 *output;
  i8 *values;
  i32 i;

  if (NuPrimVertexGroupSource != 0) {
    NuDisplayListStreamCursor->addr =
        (NuDisplayListStreamCursor->addr + 0xf) & ~0xfU;
    cursor = NuDisplayListStreamCursor;
    packet = cursor->u32_ptr;
    *packet = NuPrimVertexGroupSource->count;
    cursor->addr += sizeof(u32);
    *cursor->u32_ptr = NuPrimVertexGroupSource->flags;
    cursor->addr += sizeof(u32);
    output = cursor->f32_ptr;
    cursor->addr += ((NuPrimVertexGroupSource->count + 3) / 4) * 0x10;
    values = NuPrimVertexGroupSource->values;
    for (i = 0; i < NuPrimVertexGroupSource->count; ++i) {
      *output++ = (f32)*values++;
    }
    return packet;
  }
  return 0;
}

struct MovieInitBlock {
  int d[0xa7];
};
extern MovieInitBlock DAT_00b102c8;

// FUNCTION: LEGOBATMAN 0x006eb810
void FUN_006eb810(MovieInitBlock *p) {
  *p = DAT_00b102c8;
  p->d[0x24c / 4] = 0;
  p->d[0x1f0 / 4] = 0;
  p->d[0x24 / 4] = 0;
  p->d[0x26c / 4] = 0;
}

// GLOBAL: LEGOBATMAN 0x029f3f14
extern i32 nuspecial_vertex_noffsets;
// GLOBAL: LEGOBATMAN 0x029f3f18
extern u32 nuspecial_vertex_offsets;

// FUNCTION: LEGOBATMAN 0x006eb7b0
u32 *NuDisplayListWriteVertexOffsets(void) {
  DLVertexGroupCursor *cursor;
  u32 *packet;

  if (nuspecial_vertex_noffsets > 0) {
    NuDisplayListStreamCursor->addr =
        (NuDisplayListStreamCursor->addr + 15) & ~15;
    cursor = NuDisplayListStreamCursor;
    packet = cursor->u32_ptr;
    *packet = nuspecial_vertex_noffsets;
    cursor->addr += 4;
    NuMemCpy(cursor->u32_ptr, (void *)nuspecial_vertex_offsets,
             nuspecial_vertex_noffsets * 16);
    cursor->addr += nuspecial_vertex_noffsets * 16;
    return packet;
  }
  return 0;
}

extern u8 DAT_00b104a1;
extern u8 DAT_00b104a2;
extern f32 DAT_00b104a4;
extern f32 DAT_00b104ac;
extern f32 DAT_00b104b0;
extern f32 DAT_00b104b4;
extern u16 DAT_00b102d2;
extern i32 DAT_00b10534;

void FUN_006eb840(char *p);

// FUNCTION: LEGOBATMAN 0x006eb8a0
void FUN_006eb8a0(void) { FUN_006eb840((char *)&DAT_00b102c8); }

// GLOBAL: LEGOBATMAN 0x029960d0
extern NUMTX RndrStateTransform;
// GLOBAL: LEGOBATMAN 0x00b05940
extern NUMTX RndrStateScaledTransform;
// GLOBAL: LEGOBATMAN 0x009a1958
extern f32 RndrStateTransformScale;
extern i32 g_i00b10514, g_i00b10518;
void NuMtxSetIdentity(numtx_s *m);

// GLOBAL: LEGOBATMAN 0x00b102c8
extern u8 g_unk00b102c8[];

// FUNCTION: LEGOBATMAN 0x006eb8b0
u8 *Unk_006eb8b0(void) { return g_unk00b102c8; }

// FUNCTION: LEGOBATMAN 0x006eb8c0
void FUN_006eb8c0(void) {
  memset(&DAT_00b102c8, 0, 0x29c);
  NuMtxSetIdentity(&RndrStateTransform);
  NuMtxSetIdentity(&RndrStateScaledTransform);
  RndrStateTransformScale = 1.0f;
  g_rndr_state_global_id += 1;
  DAT_00b102e2 += 1;
  g_i00b10518 = 0;
  g_i00b10514 = 0;
  FUN_006eb340();
}

// FUNCTION: LEGOBATMAN 0x006eb920
void RndrStateSetConstAlphaTint(u8 a, u8 b, f32 c, f32 *v) {
  DAT_00b104a4 = c;
  DAT_00b104a1 = a;
  DAT_00b104a2 = b;
  if (v) {
    DAT_00b104ac = v[0];
    DAT_00b104b0 = v[1];
    DAT_00b104b4 = v[2];
  }
  i32 one = 1;
  PCRndrGlobalId += one;
  DAT_00b102d2 += one;
  DAT_00b10534 = 0;
}

struct NuRndrStateMtl {
  u8 pad0[0x30];
  NuRndrStateMtl *next; // 0x30
  u8 pad34[0x60 - 0x34];
  f32 transform_scale; // 0x60
  u8 pad64[0x99 - 0x64];
  u8 material_kind; // 0x99
};
void NuMtxPreScale(numtx_s *m, nuvec_s *s);

// FUNCTION: LEGOBATMAN 0x006eb980
void NuRndrStateGetTransform(NUMTX *output, const NuRndrStateMtl *material) {
  const NuRndrStateMtl *selected = material;
  f32 scale;
  NUVEC scaling;

  if (selected->next != 0) {
    selected = selected->next;
  }
  if (selected->material_kind != 0x81 && selected->material_kind != 0x85) {
    *output = RndrStateTransform;
    return;
  }
  scale = selected->transform_scale != 0.0f ? selected->transform_scale : 1.0f;
  if (scale != RndrStateTransformScale) {
    RndrStateTransformScale = scale;
    RndrStateScaledTransform = RndrStateTransform;
    if (scale != 1.0f) {
      scaling.z = scale;
      scaling.y = scale;
      scaling.x = scale;
      NuMtxPreScale(&RndrStateScaledTransform, &scaling);
    }
  }
  *output = RndrStateScaledTransform;
}

// FUNCTION: LEGOBATMAN 0x006eba50
void NuRndrStateSetTransform(const NUMTX *matrix) {
  f32 temporary;

  RndrStateTransformScale = 1.0f;
  RndrStateTransform = *matrix;
  temporary = RndrStateTransform.m01;
  RndrStateTransform.m01 = RndrStateTransform.m10;
  RndrStateTransform.m10 = temporary;
  temporary = RndrStateTransform.m02;
  RndrStateTransform.m02 = RndrStateTransform.m20;
  RndrStateTransform.m20 = temporary;
  temporary = RndrStateTransform.m21;
  RndrStateTransform.m21 = RndrStateTransform.m12;
  RndrStateTransform.m12 = temporary;
  RndrStateScaledTransform = RndrStateTransform;
}

extern u16 DAT_00b102e0;
extern u16 DAT_00b102e8;

// FUNCTION: LEGOBATMAN 0x006eb840
void FUN_006eb840(char *p) {
  MovieRndrState *state = (MovieRndrState *)p;
  state->const_alpha_enabled = 0;
  state->state_01da = 0;
  state->fog_packet_cache = NULL;
  state->light_packet_cache = NULL;
  state->camera_packet_cache = NULL;
  state->konst_packet_cache = NULL;
  state->reflection_packet_cache = NULL;

  DAT_00b102c8.d[0] = 0;
  DAT_00b102c8.d[1] = -1;
  PCRndrGlobalId = -1;
  memset(&PCRndrAmbientId, 0xff, sizeof(PCRndrAmbientId));
  memset(&DAT_00b102e0, 0xff, sizeof(DAT_00b102e0));
  memset(&DAT_00b102e2, 0xff, sizeof(DAT_00b102e2));
  memset(&DAT_00b102d2, 0xff, sizeof(DAT_00b102d2));
  memset(&DAT_00b102e8, 0xff, sizeof(DAT_00b102e8));
}
