// nu2api/nu3d: NuSSAOFilterGen (RTTI vtable 0x897dc4; saga
// nupostfilter_generic.cpp). File boundary unproven.

#include <stdlib.h>
#include <string.h>

#include "../nu2api_types.h"
#include "../nucore/common.h"
#include "../nucore/nuthread.h"
#include "../numath/numtx.h"
#include "../numath/nutrig_unk.h"
#include "nu3d_types.h"
#include "nucamera.h"

extern "C" f32 NuFsqrt(f32 f);

// GLOBAL: LEGOBATMAN 0x00897ae8
extern u16 PostShadowCubeFaceIndices[6][4];
// GLOBAL: LEGOBATMAN 0x00897b60
extern u16 cubeEdgeIndices[12][2];
// GLOBAL: LEGOBATMAN 0x00897b90
extern i32 cubeEdgeTopologies[12][2];
// GLOBAL: LEGOBATMAN 0x009a76c8
extern f32 PostShadowPlaneExtrusion;

// operator-'s result: 16-byte temporaries in AddOccluder
struct __declspec(align(16)) NUVEC3A : nuvec_s {};
struct __declspec(align(16)) NUVEC4 {
  f32 x, y, z, w;

  NUVEC4() {}
  NUVEC3A operator-(const NUVEC4 &o) const;
  NUVEC4 operator+(const NUVEC4 &o) const {
    NUVEC4 result;
    result.x = x + o.x;
    result.y = y + o.y;
    result.z = z + o.z;
    return result;
  }
  NUVEC4 operator-() const {
    NUVEC4 result;
    result.x = -x;
    result.y = -y;
    result.z = -z;
    result.w = 1.0f;
    return result;
  }
};
void NuVec4MtxTransform(NUVEC4 *out, const NUVEC *v, const NUMTX *m);

void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecMtxTransform(NUVEC *out, NUVEC *v, NUMTX *m);
void NuVecCross(NUVEC *out, const NUVEC *l, const NUVEC *r);
f32 NuVecNorm(NUVEC *out, NUVEC *v);
f32 NuVecMtxTransformH(NUVEC *out, NUVEC *v, NUMTX *m);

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

struct NuSSAOFilterGen : NuPostFilterGen {
  NuSSAOFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
};

// FUNCTION: LEGOBATMAN 0x007040c0
NuSSAOFilterGen::NuSSAOFilterGen() {}

struct Obj_007040d0 {
  char pad0[0x10];
  i32 v;
};
extern Obj_007040d0 *g_unk029f3e1c;

// FUNCTION: LEGOBATMAN 0x007040d0
void SetUnk029f3e1c_v(i32 v) {
  if (g_unk029f3e1c) {
    g_unk029f3e1c->v = v;
  }
}

struct Zero5_00704280 {
  i32 a, b, c, d, e;
  Zero5_00704280();
};

struct Unk_007041d0_s {
  u8 unk_00[0xc];
  i32 value; // 0xc
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x007041d0
i32 Unk_007041d0_s::Get() { return value; }

struct Unk_007041e0_s {
  u8 unk_00[0x8];
  i32 value; // 0x8
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x007041e0
i32 Unk_007041e0_s::Get() { return value; }

struct Unk_007041f0_s {
  u8 unk_00[0x14];
  u8 value; // 0x14
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x007041f0
u8 Unk_007041f0_s::Get() { return value; }

struct Unk_00704200_s {
  u8 value; // 0x0
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x00704200
u8 Unk_00704200_s::Get() { return value; }

struct Unk_00704260_s {
  u8 unk_00[0x1];
  u8 value; // 0x1
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x00704260
void Unk_00704260_s::Set(u8 v) { value = v; }

// FUNCTION: LEGOBATMAN 0x00704270
void Unk_00704270(void) {}

// FUNCTION: LEGOBATMAN 0x00704280
Zero5_00704280::Zero5_00704280() : a(0), b(0), c(0), d(0), e(0) {}

// FUNCTION: LEGOBATMAN 0x007042a0
void Unk_007042a0(void) {}

// TCS layout, from saga-pc legoapi/legoapi_types.h
struct OccluderSet { // size 0xa0
  OccluderSet();
  ~OccluderSet();
  static struct numtl_s *ms_pZOnlyMtl3D;
  static struct numtl_s *ms_pZOnlyMtl2D;
  static struct numtl_s *ms_pAlphaMtl2D;
  void Init(u32, VARIPTR *, VARIPTR);
  struct PC_OCCLUDER_RECORD *occluders; // 0x00
  u32 *indices;                         // 0x04
  u32 capacity;                         // 0x08
  u32 count;                            // 0x0c
  u32 valid_count;                      // 0x10
  bool queries_prepared;                // 0x14
  u8 unknown_15[11];                    // 0x15
  NUMTX projection_matrix;              // 0x20
  NUMTX query_matrix;                   // 0x60
  bool IsOccludedOBB(const NUVEC *, const NUVEC *, const NUMTX *);
  void AddOccluder(const NUVEC *, const NUVEC *, const NUVEC *, const NUVEC *);
  void RenderOccluders(bool) const;
  void OnCameraSet();
  bool IsOccludedSphere(const NUVEC *, f32);
  void PrepareForQueries(const NUMTX *, const NUMTX *);
  static i32 SortByDepth(const void *, const void *);
  u32 GetCount();
  u32 GetCapacity();
  bool QueriesPrepared();
  void ResetQueries();
  void Clear();
};

struct PC_OCCLUDER_RECORD { // size 0xa0
  NUVEC4 vertices[4];       // 0x00
  NUVEC4 transformed[4];    // 0x40
  f32 min_x;                // 0x80
  f32 max_x;                // 0x84
  f32 min_y;                // 0x88
  f32 max_y;                // 0x8c
  f32 min_depth;            // 0x90
  f32 depth;                // 0x94
  u8 unknown_98[8];         // 0x98
};

static inline void OccluderVertexSet(NUVEC4 *v, f32 x, f32 y, f32 z, f32 w) {
  v->x = x;
  v->y = y;
  v->z = z;
  v->w = w;
}

// FUNCTION: LEGOBATMAN 0x007042b0
void OccluderSet::Clear() {
  count = 0;
  valid_count = 0;
  queries_prepared = false;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007042c0
void OccluderSet::AddOccluder(const NUVEC *a, const NUVEC *b, const NUVEC *c,
                              const NUVEC *d) {
  if (count < capacity) {
    queries_prepared = false;
    OccluderVertexSet(&occluders[count].vertices[0], a->x, a->y, a->z, 1.0f);
    OccluderVertexSet(&occluders[count].vertices[1], b->x, b->y, b->z, 1.0f);
    OccluderVertexSet(&occluders[count].vertices[2], c->x, c->y, c->z, 1.0f);
    OccluderVertexSet(&occluders[count].vertices[3], d->x, d->y, d->z, 1.0f);
    ++count;
  }
}

// GLOBAL: LEGOBATMAN 0x009a7488
extern f32 g_unk009a7488;

// FUNCTION: LEGOBATMAN 0x00704ff0
void Unk_00704ff0(f32 value) { g_unk009a7488 = value; }

// GLOBAL: LEGOBATMAN 0x009a748c
extern f32 g_unk009a748c;

// FUNCTION: LEGOBATMAN 0x00705000
void Unk_00705000(f32 value) { g_unk009a748c = value; }

// FUNCTION: LEGOBATMAN 0x00705010
extern "C" void NuOcclusionManagerEndFrame() {}

struct Cam00705500 {
  i32 f0;
  u8 b4, b5, b6;
  char pad7[0x30 - 7];
  f32 f30, f34, f38, f3c, f40;
  char pad44[0x54 - 0x44];
  f32 f54, f58, f5c;
  char pad60[0x160 - 0x60];
  f32 f160, f164, f168, f16c, f170, f174;
  char pad178[0x1260 - 0x178];
  i32 f1260;
  char pad1264[0x12e0 - 0x1264];
  i32 f12e0, f12e4;
  void Init();
};

struct PcShadowLight00705430 {
  void SetParameterf(i32 parameter, f32 value);
};

// GLOBAL: LEGOBATMAN 0x029f44d0
extern u8 g_unk029f44d0[];

// FUNCTION: LEGOBATMAN 0x00705020
u8 *Unk_00705020(void) { return g_unk029f44d0; }

// GLOBAL: LEGOBATMAN 0x029ee87c
extern i32 g_unk029ee87c;

// GLOBAL: LEGOBATMAN 0x029f3d18
extern u32 *g_unk029f3d18;

// FUNCTION: LEGOBATMAN 0x00705030
u32 *Unk_00705030(void) {
  *g_unk029f3d18 = (*g_unk029f3d18 + 15) & ~15u;
  return g_unk029f3d18;
}

// FUNCTION: LEGOBATMAN 0x00705050
i32 Unk_00705050(void) { return g_unk029ee87c; }

// Display list item helpers (saga-pc nu2api/nu3d_includes.cpp). The
// Unk_InlineUser functions keep them alive and static until their callers are
// in this file.
struct DlItem {
  u8 type;      // 0x0
  u8 id;        // 0x1
  u8 pad_02[2]; // 0x2
  void *next;   // 0x4
};

// FUNCTION: LEGOBATMAN 0x00705060
static __declspec(noinline) void Nu3dIncludesItemSetNext(DlItem *item,
                                                         void *next) {
  item->next = next;
}

void Unk_InlineUser_00705060(DlItem *item, void *next) {
  Nu3dIncludesItemSetNext(item, next);
}

// FUNCTION: LEGOBATMAN 0x00705070
static __declspec(noinline) void *Unk_00705070(DlItem *item) {
  return item->next;
}

void *Unk_InlineUser_00705070(DlItem *item) { return Unk_00705070(item); }

// FUNCTION: LEGOBATMAN 0x00705080
static __declspec(noinline) void Unk_00705080(DlItem *item) { item->id = 3; }

void Unk_InlineUser_00705080(DlItem *item) { Unk_00705080(item); }

// FUNCTION: LEGOBATMAN 0x00705090
static __declspec(noinline) void Unk_00705090(DlItem *item) { item->id = 0; }

void Unk_InlineUser_00705090(DlItem *item) { Unk_00705090(item); }

// FUNCTION: LEGOBATMAN 0x007050a0
static __declspec(noinline) void Unk_007050a0(DlItem *item) { item->id = 1; }

void Unk_InlineUser_007050a0(DlItem *item) { Unk_007050a0(item); }

// FUNCTION: LEGOBATMAN 0x007050b0
static __declspec(noinline) void Unk_007050b0(DlItem *item) { item->id = 4; }

void Unk_InlineUser_007050b0(DlItem *item) { Unk_007050b0(item); }

// FUNCTION: LEGOBATMAN 0x007050c0
static __declspec(noinline) void Unk_007050c0(DlItem *item, u8 mode) {
  switch (mode) {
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

void Unk_InlineUser_007050c0(DlItem *item, u8 mode) {
  Unk_007050c0(item, mode);
}

struct DlCursor_00705100 {
  u8 pad_00[0x24];
  char *current; // 0x24
};

// FUNCTION: LEGOBATMAN 0x00705100
static __declspec(noinline) DlItem *Unk_00705100(DlCursor_00705100 *list,
                                                 u8 type, void *next) {
  ((DlItem *)list->current)->type = type;
  ((DlItem *)list->current)->id = 3;
  ((DlItem *)list->current)->next = next;
  list->current += 0x10;
  return (DlItem *)(list->current - 0x10);
}

DlItem *Unk_InlineUser_00705100(DlCursor_00705100 *list, u8 type, void *next) {
  return Unk_00705100(list, type, next);
}

// FUNCTION: LEGOBATMAN 0x00705130
static __declspec(noinline) void Unk_00705130(DlItem *item, u8 type, u8 mode,
                                              void *next) {
  item->type = type;
  item->next = next;
  switch (mode) {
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

void Unk_InlineUser_00705130(DlItem *item, u8 type, u8 mode, void *next) {
  Unk_00705130(item, type, mode, next);
}

__declspec(noinline) static void Nu3dIncludesAddMaterialState(DlItem *item,
                                                              void *material);

// FUNCTION: LEGOBATMAN 0x00705180
static __declspec(noinline) void Unk_00705180(DlItem *item) {
  item->type = 0x87;
  item->next = 0;
  item->id = 0;
}

void Unk_InlineUser_00705180(DlItem *item) { Unk_00705180(item); }

// FUNCTION: LEGOBATMAN 0x00705190
static __declspec(noinline) void Unk_00705190(DlItem *item) {
  item->type = 0x87;
  item->next = 0;
  item->id = 0;
}

void Unk_InlineUser_00705190(DlItem *item) { Unk_00705190(item); }

// FUNCTION: LEGOBATMAN 0x007051a0
static void Nu3dIncludesAddMaterialState(DlItem *item, void *material) {
  item->type = 0x80;
  item->next = material;
  item->id = 3;
}

void Unk_InlineUser_007051a0(DlItem *item, void *material) {
  Nu3dIncludesAddMaterialState(item, material);
}

// FUNCTION: LEGOBATMAN 0x007051b0
static __declspec(noinline) void Unk_007051b0(DlItem *item) {
  item->type = 0x87;
  item->next = 0;
  item->id = 0;
}

void Unk_InlineUser_007051b0(DlItem *item) { Unk_007051b0(item); }

// FUNCTION: LEGOBATMAN 0x007051c0
static __declspec(noinline) void Unk_007051c0(DlItem *item) {
  item->type = 0x87;
  item->next = 0;
  item->id = 0;
}

void Unk_InlineUser_007051c0(DlItem *item) { Unk_007051c0(item); }

// FUNCTION: LEGOBATMAN 0x007051d0
void Unk_007051d0(void) {}

#include "../numath/nuplane.h"

static inline f32 PlnDot(const NUVEC *left, const NUVEC *right) {
  return left->x * right->x + left->y * right->y + left->z * right->z;
}

// FUNCTION: LEGOBATMAN 0x007051e0
f32 Unk_007051e0(NUPLANE *plane, NUVEC *point) {
  f32 distance = PlnDot(point, (const NUVEC *)plane) + plane->d;
  return distance;
}

struct Unk_00705380_s {
  u8 unk_00[4];
  u8 value; // 0x4
};

// FUNCTION: LEGOBATMAN 0x00705380
i32 Unk_00705380(Unk_00705380_s *p) { return p->value; }

// FUNCTION: LEGOBATMAN 0x00705390
void Unk_00705390(Unk_00705380_s *p, i32 value) { p->value = value == 1; }

typedef struct Unk_007053a0_s {
  u8 unk_00[0x1260];
  i32 value; // 0x1260
} Unk_007053a0_t;

// FUNCTION: LEGOBATMAN 0x007053a0
i32 Unk_007053a0(Unk_007053a0_t *p) { return p->value; }

// FUNCTION: LEGOBATMAN 0x007053b0
void Unk_007053b0(void) {}

// Lives in gameapi/lighting_unk.cpp.
struct Light63dba0 {
  void SetLookAt(NUVEC *eye, NUVEC *target, NUVEC *up);
};

// FUNCTION: LEGOBATMAN 0x007053c0
void Unk_007053c0(Light63dba0 *light, NUVEC *eye, NUVEC *target, NUVEC *up) {
  light->SetLookAt(eye, target, up);
}

struct Unk_007053e0_s {
  u8 unk_000[0x268];
  u32 flags : 4; // 0x268
};

struct Unk_007053e0_entry {
  i32 value_404;
  i32 value_408;
  u8 unk_40c[0x2d0 - 8];
};

struct Unk_007053e0_owner {
  u8 unk_000[0x404];
  Unk_007053e0_entry entries[1]; // 0x404
};

// FUNCTION: LEGOBATMAN 0x007053e0
i32 FUN_007053e0(Unk_007053e0_owner *owner, i32 index, Unk_007053e0_s *p) {
  if (p->flags > 0) {
    return owner->entries[index].value_408;
  }
  return owner->entries[index].value_404;
}

// FUNCTION: LEGOBATMAN 0x00705420
u8 *Unk_00705420(u8 *p) { return p + 0xe0; }

// FUNCTION: LEGOBATMAN 0x00705430
extern "C" void NuDynamicLightSetParameterf(PcShadowLight00705430 *light,
                                            i32 parameter, f32 value) {
  light->SetParameterf(parameter, value);
}

struct NuPostFilterParams_fee10 {
  f32 Get(i32 which);
};

// FUNCTION: LEGOBATMAN 0x00705450
f32 Unk_00705450(NuPostFilterParams_fee10 *p, i32 which) {
  return p->Get(which);
}

// FUNCTION: LEGOBATMAN 0x00705460
void Unk_00705460(i32 *out, i32 which, i32 value) {
  switch (which) {
  case 4:
    *out = value;
    return;
  case 5:
    return;
  }
}

// FUNCTION: LEGOBATMAN 0x00705480
i32 Unk_00705480(i32 *p, i32 which) {
  switch (which) {
  case 4:
    return *p;
  case 5:
    return 0;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x007054a0
void Unk_007054a0(void) {}

typedef struct Unk_007054b0_s {
  u8 unk_00[0x12e0];
  i32 value; // 0x12e0
} Unk_007054b0_t;

// FUNCTION: LEGOBATMAN 0x007054b0
i32 Unk_007054b0(Unk_007054b0_t *p) { return p->value; }

// FUNCTION: LEGOBATMAN 0x007054c0
void Unk_007054c0(Unk_007054b0_t *p, i32 value) { p->value = value; }

struct Unk007054d0 {
  ~Unk007054d0();
};

Unk007054d0::~Unk007054d0() {}

// SYNTHETIC: LEGOBATMAN 0x007054d0 Unk007054d0::`scalar deleting destructor'

// The explicit destructor call that leaves the deleting destructor above.
void Unk_InlineUser_007054d0(Unk007054d0 *p) { p->~Unk007054d0(); }

struct Unk_007054f0_s {
  Unk_007054f0_s *Get();
};

// FUNCTION: LEGOBATMAN 0x007054f0
Unk_007054f0_s *Unk_007054f0_s::Get() { return this; }

// FUNCTION: LEGOBATMAN 0x00705500
void Cam00705500::Init() {
  f30 = 1.0f;
  f0 = 0;
  f34 = 2.0f;
  b4 = 0;
  b5 = 1;
  f38 = 60.0f;
  b6 = 0;
  f1260 = 0;
  f12e0 = 0;
  f12e4 = 0;
  f40 = 1.0f;
  f3c = 1.0f;
  f54 = 0.0f;
  f5c = 0.0f;
  f58 = 1.0f;
  f164 = 100.0f;
  f168 = 0.0f;
  f160 = 0.8f;
  f16c = 0.0f;
  f170 = 100.0f;
  f174 = 110.0f;
}

// LB1 layout, from tools/disasm.py of 0x7055c0: groups start at 0x180, stride
// 0x2d0.
struct PcFrustumGroup07055c0 {
  u8 unknown_0000[0x180];
  NUPLANE planes[12]; // 0x180
  i32 plane_count;    // 0x240
  u8 unknown_0244[0x8c];
};

class PCFrustumClipSet {
public:
  u8 unknown_0000[0x180];
  PcFrustumGroup07055c0 first_group; // 0x180
  bool TestBox(const NUVEC *minimum, const NUVEC *maximum, i32 group_index);
};

struct PlaneDotPoint {
  f32 x, y, z, w;
};

static inline f32 PlaneDot(const NUPLANE *plane, PlaneDotPoint p) {
  f32 y = p.y;
  return plane->a * p.x + plane->b * y + plane->c * p.z;
}

struct DynLight : Cam00705500 {
  char padx[0x12f0 - sizeof(Cam00705500)];
};
extern unsigned char g_dynamicLightUsed[20];
extern DynLight g_dynamicLights[];

// FUNCTION: LEGOBATMAN 0x00705590
DynLight *Unk_00705590(i32 index) {
  if (g_dynamicLightUsed[index]) {
    return &g_dynamicLights[index];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x007055b0
i32 Unk_007055b0(void) { return 20; }

// FUNCTION: LEGOBATMAN 0x007055c0
bool PCFrustumClipSet::TestBox(const NUVEC *minimum, const NUVEC *maximum,
                               i32 group_index) {
  PcFrustumGroup07055c0 *group = &first_group + group_index;
  NUVEC4 corners[8];
  corners[0].x = minimum->x;
  corners[0].y = minimum->y;
  corners[0].z = minimum->z;
  corners[1].x = minimum->x;
  corners[1].y = maximum->y;
  corners[1].z = minimum->z;
  corners[2].x = maximum->x;
  corners[2].y = maximum->y;
  corners[2].z = minimum->z;
  corners[3].x = maximum->x;
  corners[3].y = minimum->y;
  corners[3].z = minimum->z;
  corners[4].x = minimum->x;
  corners[4].y = minimum->y;
  corners[4].z = maximum->z;
  corners[5].x = minimum->x;
  corners[5].y = maximum->y;
  corners[5].z = maximum->z;
  corners[6].x = maximum->x;
  corners[6].y = maximum->y;
  corners[6].z = maximum->z;
  corners[7].x = maximum->x;
  corners[7].y = minimum->y;
  corners[7].z = maximum->z;
  for (i32 plane_index = 0; plane_index < group->plane_count; ++plane_index) {
    const NUPLANE *plane = &group->planes[plane_index];
    i32 corner_index;
    for (corner_index = 0; corner_index < 8; ++corner_index) {
      f32 distance = PlaneDot(plane, *(PlaneDotPoint *)&corners[corner_index]);
      distance += plane->d;
      if (distance > 0.0f) {
        break;
      }
    }
    if (corner_index == 8) {
      return false;
    }
  }
  return true;
}

// FUNCTION: LEGOBATMAN 0x00705850
i32 rawClip(const NUVEC4 *input, NUVEC4 *output, i32, const NUVEC4 *plane) {
  i32 count = 0;
  NUVEC4 *dst;
  for (i32 edge = 0; edge < 12; ++edge) {
    const NUVEC4 *a = &input[cubeEdgeIndices[edge][0]];
    const NUVEC4 *b = &input[cubeEdgeIndices[edge][1]];
    NUVEC4 point1;
    __declspec(align(16)) NUVEC4 point2;
    f32 dot_a = a->y * plane->y + a->x * plane->x + a->z * plane->z;
    f32 da = dot_a + plane->w;
    f32 py = plane->y;
    f32 dot_b = py * b->y + plane->x * b->x + b->z * plane->z;
    f32 db = dot_b + plane->w;
    if (da > 0.0f) {
      dst = &output[count++];
      dst->x = a->x;
      dst->y = a->y;
      dst->z = a->z;
      dst->w = a->w;
      if (db > 0.0f) {
        dst = &output[count++];
        dst->x = b->x;
        dst->y = b->y;
        dst->z = b->z;
        dst->w = b->w;
      } else {
        dst = &output[count++];
        f32 t = da / (da - db);
        NUVEC4 delta;
        delta.x = b->x - a->x;
        delta.y = b->y - a->y;
        delta.z = b->z - a->z;
        NUVEC4 scaled;
        scaled.x = delta.x * t;
        scaled.y = delta.y * t;
        scaled.z = delta.z * t;
        point1.x = scaled.x + a->x;
        point1.y = scaled.y + a->y;
        point1.z = scaled.z + a->z;
        dst->x = point1.x;
        dst->y = point1.y;
        dst->z = point1.z;
        dst->w = point1.w;
      }
    } else if (db > 0.0f) {
      dst = &output[count++];
      dst->x = b->x;
      dst->y = b->y;
      dst->z = b->z;
      dst->w = b->w;
      dst = &output[count++];
      f32 t = -da / (db - da);
      NUVEC4 delta;
      delta.x = b->x - a->x;
      delta.y = b->y - a->y;
      delta.z = b->z - a->z;
      NUVEC4 scaled;
      scaled.x = delta.x * t;
      scaled.y = delta.y * t;
      scaled.z = delta.z * t;
      point2.x = scaled.x + a->x;
      point2.y = scaled.y + a->y;
      point2.z = scaled.z + a->z;
      dst->x = point2.x;
      dst->y = point2.y;
      dst->z = point2.z;
      dst->w = point2.w;
    }
  }
  return count;
}

static inline void NuVec4Transform(NUVEC4 *out, const NUVEC4 *in,
                                   const NUMTX *matrix) {
  out->x = in->y * matrix->m10 + in->x * matrix->m00 + matrix->m20 * in->z +
           matrix->m30;
  out->y = in->y * matrix->m11 + matrix->m01 * in->x + in->z * matrix->m21 +
           matrix->m31;
  out->z = in->y * matrix->m12 + matrix->m02 * in->x + in->z * matrix->m22 +
           matrix->m32;
  out->w = in->y * matrix->m13 + matrix->m03 * in->x + in->z * matrix->m23 +
           matrix->m33;
}

// GLOBAL: LEGOBATMAN 0x009a74a0
extern NUVEC4 PostShadowSymmetricCorners[8];
// GLOBAL: LEGOBATMAN 0x009a7520
extern NUVEC4 PostShadowPositiveCorners[8];

void NuMtxSetOrthoBlend(NUMTX *mtx, f32 l, f32 r, f32 b, f32 t, f32 n, f32 f);

// FUNCTION: LEGOBATMAN 0x00705ab0
void PostShadowComputeBoundingSpace(const NUVEC4 *points, NUMTX *matrix) {
  f32 min_x = 3.402823466e38f;
  f32 max_x = -3.402823466e38f;
  f32 min_y = 3.402823466e38f;
  f32 max_y = -3.402823466e38f;
  f32 min_z = 3.402823466e38f;
  f32 max_z = -3.402823466e38f;
  for (i32 i = 0; i < 8; i++) {
    if (points[i].x < min_x) {
      min_x = points[i].x;
    } else if (points[i].x > max_x) {
      max_x = points[i].x;
    }
    if (points[i].y < min_y) {
      min_y = points[i].y;
    } else if (points[i].y > max_y) {
      max_y = points[i].y;
    }
    if (points[i].z < min_z) {
      min_z = points[i].z;
    } else if (points[i].z > max_z) {
      max_z = points[i].z;
    }
  }
  NuMtxSetOrthoBlend(matrix, min_x, max_x, min_y, max_y, min_z, max_z);
}

static inline void PostShadowDivide(NUVEC4 &v, f32 d) {
  f32 inverse = 1.0f / d;
  v.x *= inverse;
  v.y *= inverse;
  v.z *= inverse;
}

// FUNCTION: LEGOBATMAN 0x00705d70
void PostShadowComputeClippingPlanes(const NUMTX *matrix, bool zero_near,
                                     NUVEC4 *left, NUVEC4 *right,
                                     NUVEC4 *bottom, NUVEC4 *top,
                                     NUVEC4 *near_plane, NUVEC4 *far_plane) {
  const NUVEC4 *source =
      zero_near ? PostShadowPositiveCorners : PostShadowSymmetricCorners;
  NUVEC4 corners[8];
  for (i32 i = 0; i < 8; ++i) {
    NUVEC4 &out = corners[i];
    const NUVEC4 *in = &source[i];
    out.x = (in->x * matrix->m00) + (in->y * matrix->m10) +
            (in->z * matrix->m20) + matrix->m30;
    out.y = (in->x * matrix->m01) + (in->y * matrix->m11) +
            (in->z * matrix->m21) + matrix->m31;
    out.z = (in->x * matrix->m02) + (in->y * matrix->m12) +
            (in->z * matrix->m22) + matrix->m32;
    out.w = (in->x * matrix->m03) + (in->y * matrix->m13) +
            (in->z * matrix->m23) + matrix->m33;
    PostShadowDivide(corners[i], corners[i].w);
  }
  NUVEC4 depth_left;
  depth_left.x = corners[4].x - corners[0].x;
  depth_left.y = corners[4].y - corners[0].y;
  depth_left.z = corners[4].z - corners[0].z;
  NUVEC4 near_up;
  near_up.x = corners[1].x - corners[0].x;
  near_up.y = corners[1].y - corners[0].y;
  near_up.z = corners[1].z - corners[0].z;
  NUVEC4 near_right;
  near_right.x = corners[3].x - corners[0].x;
  near_right.y = corners[3].y - corners[0].y;
  near_right.z = corners[3].z - corners[0].z;
  NUVEC4 far_down;
  far_down.x = corners[7].x - corners[6].x;
  far_down.y = corners[7].y - corners[6].y;
  far_down.z = corners[7].z - corners[6].z;
  NUVEC4 depth_right;
  depth_right.x = corners[2].x - corners[6].x;
  depth_right.y = corners[2].y - corners[6].y;
  depth_right.z = corners[2].z - corners[6].z;
  NUVEC4 far_left;
  far_left.x = corners[5].x - corners[6].x;
  far_left.y = corners[5].y - corners[6].y;
  far_left.z = corners[5].z - corners[6].z;
  NuVecCross((NUVEC *)left, (NUVEC *)&near_up, (NUVEC *)&depth_left);
  NuVecNorm((NUVEC *)left, (NUVEC *)left);
  f32 dot = (left->y * corners[0].y + left->x * corners[0].x) +
            left->z * corners[0].z;
  left->w = -dot;
  NuVecCross((NUVEC *)right, (NUVEC *)&depth_right, (NUVEC *)&far_down);
  NuVecNorm((NUVEC *)right, (NUVEC *)right);
  dot = (right->y * corners[6].y + right->x * corners[6].x) +
        right->z * corners[6].z;
  right->w = -dot;
  NuVecCross((NUVEC *)top, (NUVEC *)&far_left, (NUVEC *)&depth_right);
  NuVecNorm((NUVEC *)top, (NUVEC *)top);
  dot = (top->y * corners[6].y + top->x * corners[6].x) + top->z * corners[6].z;
  top->w = -dot;
  NuVecCross((NUVEC *)bottom, (NUVEC *)&depth_left, (NUVEC *)&near_right);
  NuVecNorm((NUVEC *)bottom, (NUVEC *)bottom);
  dot = (bottom->y * corners[0].y + bottom->x * corners[0].x) +
        bottom->z * corners[0].z;
  bottom->w = -dot;
  NuVecCross((NUVEC *)far_plane, (NUVEC *)&far_down, (NUVEC *)&far_left);
  NuVecNorm((NUVEC *)far_plane, (NUVEC *)far_plane);
  dot = (far_plane->y * corners[6].y + far_plane->x * corners[6].x) +
        far_plane->z * corners[6].z;
  far_plane->w = -dot;
  NuVecCross((NUVEC *)near_plane, (NUVEC *)&near_right, (NUVEC *)&near_up);
  NuVecNorm((NUVEC *)near_plane, (NUVEC *)near_plane);
  dot = (near_plane->y * corners[0].y + near_plane->x * corners[0].x) +
        near_plane->z * corners[0].z;
  near_plane->w = -dot;
}

// FUNCTION: LEGOBATMAN 0x00706150
static void PostShadowMakePlanePrivate(const NUVEC4 *origin,
                                       const NUVEC4 *point_a,
                                       const NUVEC4 *point_b, NUVEC4 *plane) {
  __declspec(align(16)) NUVEC a = {
      point_a->x - origin->x, point_a->y - origin->y, point_a->z - origin->z};
  __declspec(align(16)) NUVEC b = {
      point_b->x - origin->x, point_b->y - origin->y, point_b->z - origin->z};
  NuVecCross((NUVEC *)plane, &a, &b);
  NuVecNorm((NUVEC *)plane, (NUVEC *)plane);
  plane->w = 1.0f;
  f32 dot = origin->y * plane->y + origin->x * plane->x + origin->z * plane->z;
  plane->w = -dot;
}

// Register helper (eax source, ecx destination); its single caller is the
// frustum cube below.
static __declspec(noinline) void NuMtxCopyRaw(NUMTX *destination,
                                              const NUMTX *source) {
  destination->m00 = source->m00;
  destination->m01 = source->m01;
  destination->m02 = source->m02;
  destination->m03 = source->m03;
  destination->m10 = source->m10;
  destination->m11 = source->m11;
  destination->m12 = source->m12;
  destination->m13 = source->m13;
  destination->m20 = source->m20;
  destination->m21 = source->m21;
  destination->m22 = source->m22;
  destination->m23 = source->m23;
  destination->m30 = source->m30;
  destination->m31 = source->m31;
  destination->m32 = source->m32;
  destination->m33 = source->m33;
}

#define POST_SHADOW_FAR_CORNER_X(corners, far_scale, i, x_expr)                \
  do {                                                                         \
    __declspec(align(16)) NUVEC4 scaled;                                       \
    scaled.x = x_expr;                                                         \
    scaled.y = corners[i].y * far_scale;                                       \
    scaled.z = corners[i].z * far_scale;                                       \
    OccluderVertexSet(&corners[(i) + 4], scaled.x, scaled.y, scaled.z,         \
                      scaled.w);                                               \
  } while (0)

#define POST_SHADOW_FAR_CORNER(corners, far_scale, i)                          \
  POST_SHADOW_FAR_CORNER_X(corners, far_scale, i, corners[i].x *far_scale)

// STUB: LEGOBATMAN 0x007061e0
void PostShadowComputeFrustumCube(const NUCAMERA *camera, NUVEC4 *corners,
                                  NUVEC4 *plane) {
  f32 half_fov = (f32)((f64)camera->fov * 0.5);
  i32 angle = (i32)(10430.3779296875 * ((f64)half_fov));
  f32 height =
      NuSinApprox(angle) * camera->near_clip / NuSinApprox(angle + 0x4000);
  f32 width = height / camera->aspect;
  f32 far_scale = camera->far_clip / camera->near_clip;
  OccluderVertexSet(&corners[0], -width, -height, camera->near_clip, 1.0f);
  OccluderVertexSet(&corners[1], -width, height, camera->near_clip, 1.0f);
  OccluderVertexSet(&corners[2], width, height, camera->near_clip, 1.0f);
  OccluderVertexSet(&corners[3], width, -height, camera->near_clip, 1.0f);
  POST_SHADOW_FAR_CORNER(corners, far_scale, 0);
  POST_SHADOW_FAR_CORNER(corners, far_scale, 1);
  POST_SHADOW_FAR_CORNER(corners, far_scale, 2);
  POST_SHADOW_FAR_CORNER(corners, far_scale, 3);
  NUMTX matrix;
  NuMtxCopyRaw(&matrix, &camera->mtx);
  for (i32 i = 0; i < 8; ++i) {
    NuVecMtxTransform((NUVEC *)&corners[i], (NUVEC *)&corners[i], &matrix);
  }
  PostShadowMakePlanePrivate(&corners[4], &corners[5], &corners[6], plane);
}

static inline f32 NuGeometryVecDot(const NUVEC *a, const NUVEC *b) {
  return a->y * b->y + a->x * b->x + a->z * b->z;
}

// FUNCTION: LEGOBATMAN 0x00706410
static void PostShadowMakePlaneFromNormal(const NUVEC4 *origin,
                                          const NUVEC *normal, NUVEC4 *plane) {
  OccluderVertexSet(plane, normal->x, normal->y, normal->z, 0.0f);
  NuVecNorm((NUVEC *)plane, (NUVEC *)plane);
  plane->w = 1.0f;
  plane->w = -NuGeometryVecDot((const NUVEC *)origin, (const NUVEC *)plane);
}

// STUB: LEGOBATMAN 0x00706470
i32 PostShadowComputePlanes(const NUVEC4 *direction, const NUVEC4 *corners,
                            NUVEC4 *planes) {
  f32 extrusion = -PostShadowPlaneExtrusion;
  u8 positive[6];
  NUVEC4 b;
  NUVEC4 a;
  NUVEC4 normal;
  i32 count = 0;
  NUVEC4 offset;
  offset.x = direction->x * extrusion;
  offset.y = direction->y * extrusion;
  offset.z = direction->z * extrusion;
  for (i32 face = 0; face < 6; ++face) {
    i32 origin_index = PostShadowCubeFaceIndices[face][0];
    i32 index_a = PostShadowCubeFaceIndices[face][1];
    i32 index_b = PostShadowCubeFaceIndices[face][2];
    const NUVEC4 *origin = &corners[origin_index];
    const NUVEC4 *point_a = &corners[index_a];
    const NUVEC4 *point_b = &corners[index_b];
    b.x = point_b->x - origin->x;
    b.y = point_b->y - origin->y;
    b.z = point_b->z - origin->z;
    a.x = point_a->x - origin->x;
    a.y = point_a->y - origin->y;
    a.z = point_a->z - origin->z;
    NuVecCross((NUVEC *)&normal, (NUVEC *)&a, (NUVEC *)&b);
    f32 dot = (normal.y * offset.y + normal.x * offset.x) + normal.z * offset.z;
    positive[face] = dot >= 0.0f ? 1 : 0;
    if (positive[face] == 0) {
      NUVEC4 inward = -normal;
      PostShadowMakePlaneFromNormal(origin, (NUVEC *)&inward, &planes[count++]);
    }
  }
  for (i32 edge = 0; edge < 12 && count < 9; ++edge) {
    i32 first_face = cubeEdgeTopologies[edge][0];
    i32 second_face = cubeEdgeTopologies[edge][1];
    if (positive[first_face] != positive[second_face]) {
      const NUVEC4 *origin = &corners[cubeEdgeIndices[edge][0]];
      const NUVEC4 *other = &corners[cubeEdgeIndices[edge][1]];
      NUVEC4 extruded = *origin + offset;
      if (positive[first_face] != 0) {
        PostShadowMakePlanePrivate(origin, other, &extruded, &planes[count++]);
      } else {
        PostShadowMakePlanePrivate(&extruded, other, origin, &planes[count++]);
      }
    }
  }
  return count;
}

struct SscVec {
  f32 x, y, z;
};
static inline f32 SscLenSq(const SscVec &v) {
  return v.x * v.x + v.y * v.y + v.z * v.z;
}
static inline void SscAdd(SscVec &o, const SscVec &a, const SscVec &b) {
  o.x = a.x + b.x;
  o.y = a.y + b.y;
  o.z = a.z + b.z;
}
static inline void SscScale(SscVec &o, const SscVec &v, f32 s) {
  o.x = v.x * s;
  o.y = v.y * s;
  o.z = v.z * s;
}
static inline f32 SscDot(const SscVec &a, const SscVec &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
static inline void SscSub(SscVec &o, const SscVec &a, const SscVec &b) {
  o.x = a.x - b.x;
  o.y = a.y - b.y;
  o.z = a.z - b.z;
}

// FUNCTION: LEGOBATMAN 0x00706700
void PostShadowComputeCapsule(const NUVEC4 *direction, const NUVEC4 *corners,
                              NUVEC4 *center, NUVEC4 *endpoint, f32 *radius) {
  center->x = corners[0].x;
  center->y = corners[0].y;
  center->z = corners[0].z;
  center->w = corners[0].w;
  for (i32 i = 1; i < 8; ++i) {
    SscAdd(*(SscVec *)center, *(const SscVec *)&corners[i], *(SscVec *)center);
  }
  SscScale(*(SscVec *)center, *(SscVec *)center, 0.125f);
  *radius = 0.0f;
  f32 distance;
  NUVEC4 delta;
  for (i32 i = 0; i < 8; ++i) {
    SscSub(*(SscVec *)&delta, *(SscVec *)center, *(SscVec *)&corners[i]);
    distance = SscLenSq(*(SscVec *)&delta);
    if (distance > *radius) {
      *radius = distance;
    }
  }
  *radius = NuFsqrt(distance);
  NUVEC4 scaled;
  SscScale(*(SscVec *)&scaled, *(const SscVec *)direction, 100.0f);
  SscSub(*(SscVec *)&delta, *(SscVec *)center, *(SscVec *)&scaled);
  OccluderVertexSet(endpoint, delta.x, delta.y, delta.z, delta.w);
}

// FUNCTION: LEGOBATMAN 0x007069d0
static i32 ShadowSegmentClip(const SscVec *start, const SscVec *end,
                             const SscVec *point, f32 radius0, f32 radius1) {
  __declspec(align(16)) SscVec segment;
  SscVec delta;
  SscSub(segment, *end, *start);
  f32 length = SscLenSq(segment);
  SscSub(delta, *point, *start);
  f32 dot = SscDot(segment, delta);
  f32 inverse = 1.0f / length;
  f32 projection = inverse * dot;
  projection *= projection > 0.0f;
  projection = (projection > 1.0f) + projection * (projection <= 1.0f);
  f32 distance = SscLenSq(delta);
  distance =
      distance + length * projection * projection - dot * 2.0f * projection;
  f64 sum = (f64)radius0 + radius1;
  if (distance > (f32)(sum * sum)) {
    return 0;
  }
  f64 difference = (f64)radius0 - radius1;
  f32 difference_squared = difference * difference;
  return difference_squared > distance ? 1 : 2;
}

struct Unk00706b80Set { // stride 0x2d0
  SscVec endpoint0;     // 0x00
  f32 w0;
  SscVec endpoint1; // 0x10
  f32 w1;
  f32 shadow_radius; // 0x20
  u8 unknown_24[0x2d0 - 0x24];
};

class Unk00706b80Light {
public:
  u8 unknown_0000[0x3e0];
  Unk00706b80Set sets[1]; // 0x3e0
  i32 TestSphere(const SscVec *center, f32 radius, i32 set);
};

// FUNCTION: LEGOBATMAN 0x00706b80
i32 Unk00706b80Light::TestSphere(const SscVec *center, f32 radius, i32 set) {
  return ShadowSegmentClip(&sets[set].endpoint0, &sets[set].endpoint1, center,
                           sets[set].shadow_radius, radius);
}

extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data,
                                                 u32 count);

struct Unk706c90Light {
  f32 m[4][4];
  f32 a[4];
  f32 b[4];
  f32 c[4];
};
struct Unk706c90 {
  char pad0[0x15c];
  Unk706c90Light lights[8];
};

// FUNCTION: LEGOBATMAN 0x00706bc0
i32 Unk_00706bc0(i32 size, i32 *offset, i32 unused, i32 align) {
  i32 start = (*offset + align - 1) & ~(align - 1);
  *offset = start + size;
  return start;
}

// FUNCTION: LEGOBATMAN 0x00706be0
i32 Unk_00706be0(i32 size, i32 *offset, i32 unused, i32 align) {
  i32 start = (*offset + align - 1) & ~(align - 1);
  *offset = start + size;
  return start;
}

// FUNCTION: LEGOBATMAN 0x00706c00
i32 Unk_00706c00(i32 a) { return a; }

// FUNCTION: LEGOBATMAN 0x00706c10
void FUN_00706c10(f32 *m, f32 m00, f32 m01, f32 m02, f32 m03, f32 m10, f32 m11,
                  f32 m12, f32 m13, f32 m20, f32 m21, f32 m22, f32 m23, f32 m30,
                  f32 m31, f32 m32, f32 m33) {
  m[0] = m00;
  m[1] = m01;
  m[2] = m02;
  m[3] = m03;
  m[4] = m10;
  m[5] = m11;
  m[6] = m12;
  m[7] = m13;
  m[8] = m20;
  m[9] = m21;
  m[10] = m22;
  m[11] = m23;
  m[12] = m30;
  m[13] = m31;
  m[14] = m32;
  m[15] = m33;
}

// FUNCTION: LEGOBATMAN 0x00706c90
void FUN_00706c90(char *p) {
  PCDeviceSetPixelShaderConstantsF(0x85, (f32 *)(p + 0x12c), 1);
  PCDeviceSetPixelShaderConstantsF(0x86, (f32 *)(p + 0x13c), 1);
  PCDeviceSetPixelShaderConstantsF(0x88, (f32 *)(p + 0x14c), 1);
  for (i32 i = 0; i < *(i32 *)(p + 0x124); i++) {
    PCDeviceSetPixelShaderConstantsF(0x89 + i * 7,
                                     &((Unk706c90 *)p)->lights[i].m[0][0], 4);
    PCDeviceSetPixelShaderConstantsF(0x8d + i * 7,
                                     ((Unk706c90 *)p)->lights[i].a, 1);
    PCDeviceSetPixelShaderConstantsF(0x8e + i * 7,
                                     ((Unk706c90 *)p)->lights[i].b, 1);
    PCDeviceSetPixelShaderConstantsF(0x8f + i * 7,
                                     ((Unk706c90 *)p)->lights[i].c, 1);
  }
}
struct UnkGraphicsRenderTexture;
struct PCEffectTexView;
struct IDirect3DVertexShader9;
struct IDirect3DPixelShader9;
struct Unk006fe540Shaders {
  IDirect3DVertexShader9 *vertex;
  IDirect3DPixelShader9 *pixel;
};
extern "C" void PCDeviceSetVertexShader(IDirect3DVertexShader9 *shader);
extern "C" void PCDeviceSetPixelShader(IDirect3DPixelShader9 *shader);
// GLOBAL: LEGOBATMAN 0x029dcbec
extern IDirect3DVertexShader9 *g_nutex_029dcbec;
// GLOBAL: LEGOBATMAN 0x029dcbf0
extern IDirect3DPixelShader9 *g_nutex_029dcbf0;

// Stand-in for 0x006fe540 (lives in numainfilter_gen_unk.cpp): gives
// FUN_00706d40 its register convention.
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
u32 *PCGraphicsEffectTextureSampler(UnkGraphicsRenderTexture *texture);
void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple);
void PCGraphicsBindEffectTexture(PCEffectTexView *texture, u32 stage);
extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
void NuMtxSetIdentity(numtx_s *m);
void FUN_00692d70(i32 a, i32 b, i32 c, numtx_s *m);
void FUN_006ea560(char flag);
void FUN_006e84c0(char flag);
void FUN_006e84e0(f32 *p, f32 x, f32 y, f32 z, f32 w, i32 b);

// GLOBAL: LEGOBATMAN 0x0094e324
extern char g_unk0094e324;
// GLOBAL: LEGOBATMAN 0x009d6b64
extern i32 g_unk009d6b64;
// GLOBAL: LEGOBATMAN 0x00b09808
extern i32 g_unk00b09808[][2];
// GLOBAL: LEGOBATMAN 0x029dcc0c
extern PCEffectTexView *g_unk029dcc0c;
// GLOBAL: LEGOBATMAN 0x029f3e50
extern Unk006fe540Shaders *g_unk029f3e50;
// GLOBAL: LEGOBATMAN 0x029f3e90
extern Unk006fe540Shaders *g_unk029f3e90;
// GLOBAL: LEGOBATMAN 0x029f3e94
extern Unk006fe540Shaders *g_unk029f3e94;

static void Unk_BindSampled706d40(PCEffectTexView *tex, u32 stage) {
  if (tex != 0) {
    u32 *s = PCGraphicsEffectTextureSampler((UnkGraphicsRenderTexture *)tex);
    if (g_unk00b09808[stage][0] != (i32)s[0] ||
        g_unk00b09808[stage][1] != (i32)s[1]) {
      PCGraphicsSetSamplerTuple(stage, PCGraphicsEffectTextureSampler(
                                           (UnkGraphicsRenderTexture *)tex));
    }
  }
  PCGraphicsBindEffectTexture(tex, stage);
}

struct Unk706d40Light {
  i32 type; // 0x0
  u32 pad4[1];
  f32 f08, f0c, f10;
  u32 pad14[(0x44 - 0x14) / 4];
  f32 f44, f48, f4c, f50;
  u32 pad54[1];
  f32 f58;
  u32 pad5c[(0xb4 - 0x5c) / 4];
  f32 fb4;
};

// FUNCTION: LEGOBATMAN 0x00706d40
void FUN_00706d40(Unk706d40Light *light, PCEffectTexView *tex6,
                  PCEffectTexView *tex2, PCEffectTexView *tex0) {
  numtx_s m;
  if (light->type == 1) {
    f32 s = light->f44 * 2.0f;
    m.m00 = s;
    m.m01 = 0.0f;
    m.m02 = 0.0f;
    m.m03 = light->f08;
    m.m10 = 0.0f;
    m.m11 = s;
    m.m12 = 0.0f;
    m.m13 = light->f0c;
    m.m20 = 0.0f;
    m.m21 = 0.0f;
    m.m22 = s;
    m.m23 = light->f10;
    m.m30 = 0.0f;
    m.m31 = 0.0f;
    m.m32 = 0.0f;
    m.m33 = 1.0f;
  } else if (light->type == 2) {
    NuMtxSetIdentity(&m);
  }
  FUN_00692d70(0x11, 0, 1, &m);
  FUN_006ea560(1);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 1);
  PCDeviceSetRenderState(0xe, 0);
  PCDeviceSetRenderState(0x17, 4);
  PCDeviceSetRenderState(0x34, 1);
  PCDeviceSetRenderState(0xb9, 1);
  PCDeviceSetRenderState(0x38, 8);
  PCDeviceSetRenderState(0xbd, 8);
  PCDeviceSetRenderState(0x36, 8);
  PCDeviceSetRenderState(0xbb, 7);
  PCDeviceSetRenderState(0x37, 1);
  PCDeviceSetRenderState(0xbc, 1);
  PCDeviceSetRenderState(0x39, 0xff);
  PCDeviceSetRenderState(0x3a, 0xff);
  PCDeviceSetRenderState(0x3b, 0xff);
  Nu3dSetShaders(g_unk029f3e50);
  if (light->type == 1) {
    FUN_006e84c0(0);
  } else {
    FUN_006e84e0(&light->f58, light->f48, light->f50, light->f4c, light->f44,
                 0);
  }
  FUN_006ea560(0);
  PCDeviceSetRenderState(0x16, 2);
  PCDeviceSetRenderState(0xb9, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x38, 3);
  PCDeviceSetRenderState(0x39, 1);
  PCDeviceSetRenderState(0x37, 2);
  PCDeviceSetRenderState(0x36, 1);
  PCDeviceSetRenderState(0x35, 1);
  PCDeviceSetRenderState(0x3a, 0xff);
  PCDeviceSetRenderState(0x3b, 0xff);
  if (!g_unk0094e324 || g_unk009d6b64 != 2) {
    PCDeviceSetRenderState(0xce, 0);
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(0xab, 1);
    PCDeviceSetRenderState(0x13, 5);
    PCDeviceSetRenderState(0x14, 2);
    g_unk009d6b64 = 2;
  }
  if (light->type == 1) {
    Nu3dSetShaders(g_unk029f3e90);
    PCDeviceSetPixelShaderConstantsF(0xaa, &light->fb4, 3);
  } else if (light->type == 2) {
    Nu3dSetShaders(g_unk029f3e94);
    PCDeviceSetPixelShaderConstantsF(0xaa, &light->fb4, 7);
  }
  Unk_BindSampled706d40(tex0, 0);
  Unk_BindSampled706d40(g_unk029dcc0c, 1);
  Unk_BindSampled706d40(tex2, 2);
  Unk_BindSampled706d40(tex6, 6);
  if (light->type == 1) {
    FUN_006e84c0(0);
  } else {
    FUN_006e84e0(&light->f58, light->f48, light->f50, light->f4c, light->f44,
                 1);
  }
  PCDeviceSetRenderState(0x34, 0);
}

struct Unk707da0Mtx {
  f32 f[16];
};

void NuMtxSetIdentity(Unk707da0Mtx *m);
void NuVecNeg(NUVEC *out, NUVEC *v);
void NuMtxInv(Unk707da0Mtx *m, Unk707da0Mtx *m0);

void NuMtxTranspose(Unk707da0Mtx *m, Unk707da0Mtx *m0);
void NuVecMtxRotate(NUVEC *out, NUVEC *v, Unk707da0Mtx *m);
void FUN_00692930(Unk707da0Mtx *out, Unk707da0Mtx *a, Unk707da0Mtx *b);
void NuMtxInvH(Unk707da0Mtx *mi, Unk707da0Mtx *m0);

// Views of the light and of the shader-constant block this fills.
struct Unk707840Face {
  Unk707da0Mtx m; // 0x0
  u8 pad40[0xc0 - 0x40];
  f32 f0c0;
  f32 f0c4;
  u8 pad0c8[0x2d0 - 0xc8];
};
struct Unk707840Light {
  i32 type; // 0x0
  u8 pad4;
  u8 f05;
  u8 pad6[0x60 - 6];
  Unk707da0Mtx m60;
  u8 pada0[0xe0 - 0xa0];
  Unk707da0Mtx me0;
  u8 pad120[0x160 - 0x120];
  f32 f160;
  f32 f164;
  f32 f168;
  f32 f16c;
  f32 f170;
  f32 f174;
  u8 pad178[8];
  Unk707840Face faces[5]; // 0x180
  u8 padf90[0x1268 - 0xf90];
  f32 f1268;
};
struct Unk707840View {
  u8 pad0[0x10];
  Unk707da0Mtx m10;
  Unk707da0Mtx m50;
};
struct Unk707840Entry {
  Unk707da0Mtx m;
  f32 a[4];
  f32 b[4];
  f32 c[4];
};
struct Unk707840Dest {
  u8 pad0[0x20];
  f32 f20, f24, f28, f2c;
  u8 pad30[0x40 - 0x30];
  f32 f40, f44;
  u8 pad48[4];
  f32 f4c;
  u8 pad50[0x124 - 0x50];
  i32 count;
  Unk707840View **views;
  f32 f12c, f130, f134, f138;
  f32 f13c;
  f32 f140, f144;
  f32 f148;
  f32 f14c, f150, f154, f158;
  Unk707840Entry entries[1]; // 0x15c
};

extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data,
                                                  u32 count);

class CD3DCore {
public:
  void FUN_0052b370(char flag);
  void FUN_0052b3f0(char flag);
  void FUN_0052bb00(char a, char b, i32 mode);
};
// GLOBAL: LEGOBATMAN 0x009d08d0
extern CD3DCore g_unk009d08d0;
// GLOBAL: LEGOBATMAN 0x009a2348
extern i32 g_unk009a2348;
// GLOBAL: LEGOBATMAN 0x0094c0a8
extern i32 g_unk0094c0a8;
// GLOBAL: LEGOBATMAN 0x009d0968
extern u32 g_unk009d0968;
// GLOBAL: LEGOBATMAN 0x009d10c4
extern i32 g_unk009d10c4;
// GLOBAL: LEGOBATMAN 0x00b08080
extern Unk707da0Mtx g_unkb08080;
struct Unk7150Shaders {
  IDirect3DVertexShader9 *vs;
  IDirect3DPixelShader9 *ps;
};
struct Unk7150Ctl {
  i32 mode; // 0x0: 1 or 2
  u8 pad4[4];
  f32 f8, fc, f10;
  u8 pad14[0x40 - 0x14];
  f32 f40, f44, f48;
  u8 pad4c[0x58 - 0x4c];
  Unk707da0Mtx m58;
  u8 pad98[0xac - 0x98];
  f32 fac;
};

static void Unk7150BindShaders(Unk7150Shaders *s) {
  if (s != 0) {
    if (g_nutex_029dcbec != s->vs) {
      PCDeviceSetVertexShader(s->vs);
      g_nutex_029dcbec = s->vs;
    }
    if (g_nutex_029dcbf0 != s->ps) {
      PCDeviceSetPixelShader(s->ps);
      g_nutex_029dcbf0 = s->ps;
    }
  } else {
    PCDeviceSetVertexShader(0);
    PCDeviceSetPixelShader(0);
    g_nutex_029dcbec = 0;
    g_nutex_029dcbf0 = 0;
  }
}

// Draws the stacked shadow/light slices; the original takes the context and a
// level (stack args).
// FUNCTION: LEGOBATMAN 0x00707150
void FUN_00707150(Unk7150Ctl *p, i32 level) {
  i32 count = (i32)((p->f44 - p->f40) / 0.10000000149011612);
  i32 n = count < g_unk009a2348 ? count : g_unk009a2348;
  if (g_unk0094c0a8 == 0 || p->mode == 2)
    n = 1;
  for (i32 i = 0; i < n; i++) {
    f32 fi = (f32)i;
    f32 t = fi / (f32)(n - 1);
    f32 w;
    if (n == 1)
      w = 1.0f;
    else
      w = (1.0f - (fi / n)) + fi / n * 0.0;
    Unk707da0Mtx proj;
    if (p->mode == 1) {
      f32 scale;
      if (n == 1)
        scale = p->f44;
      else
        scale = (1.0f - t) * p->f40 + t * p->f44;
      proj.f[0] = scale;
      proj.f[1] = 0.0f;
      proj.f[2] = 0.0f;
      proj.f[3] = p->f8;
      proj.f[4] = 0.0f;
      proj.f[5] = scale;
      proj.f[6] = 0.0f;
      proj.f[7] = p->fc;
      proj.f[8] = 0.0f;
      proj.f[9] = 0.0f;
      proj.f[10] = scale;
      proj.f[11] = p->f10;
      proj.f[12] = 0.0f;
      proj.f[13] = 0.0f;
      proj.f[14] = 0.0f;
      proj.f[15] = 1.0f;
    } else if (p->mode == 2) {
      Unk707da0Mtx tm;
      NuMtxTranspose(&tm, &p->m58);
      f32 hh = p->f44;
      f32 ang = p->f48 * 0.5;
      f32 s = NuSinApprox((i32)(ang * 182.04444885253906));
      f32 ww = s / NuSinApprox(0x4000 - (i32)(ang * -182.04444885253906)) * hh;
      Unk707da0Mtx d;
      d.f[0] = ww;
      d.f[1] = 0.0f;
      d.f[2] = 0.0f;
      d.f[3] = 0.0f;
      d.f[4] = 0.0f;
      d.f[5] = ww;
      d.f[6] = 0.0f;
      d.f[7] = 0.0f;
      d.f[8] = 0.0f;
      d.f[9] = 0.0f;
      d.f[10] = hh;
      d.f[11] = 0.0f;
      d.f[12] = 0.0f;
      d.f[13] = 0.0f;
      d.f[14] = 0.0f;
      d.f[15] = 1.0f;
      NuMtxMulH((NUMTX *)&proj, (NUMTX *)&tm, (NUMTX *)&d);
    }
    Unk707da0Mtx vp;
    NuMtxTranspose(&vp, &g_unkb08080);
    PCDeviceSetVertexShaderConstantsF(0, vp.f, 4);
    PCDeviceSetVertexShaderConstantsF(0x10, proj.f, 4);
    g_unk009d08d0.FUN_0052bb00(1, 1, 0);
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 0);
    PCDeviceSetRenderState(0x17, 4);
    Unk7150BindShaders((Unk7150Shaders *)g_unk029f3e50);
    if (g_unk009d0968 & 0x100) {
      PCDeviceSetRenderState(0x34, 1);
      PCDeviceSetRenderState(0xb9, 1);
      PCDeviceSetRenderState(0x38, 6);
      PCDeviceSetRenderState(0xbd, 6);
      PCDeviceSetRenderState(0x36, 6);
      PCDeviceSetRenderState(0xbb, 6);
      PCDeviceSetRenderState(0x37, 1);
      PCDeviceSetRenderState(0xbc, 1);
      PCDeviceSetRenderState(0x35, 1);
      PCDeviceSetRenderState(0xba, 1);
      PCDeviceSetRenderState(0x39, 0);
      PCDeviceSetRenderState(0x3a, 0);
      PCDeviceSetRenderState(0x3b, 0);
      PCDeviceSetRenderState(0x39, level + 1);
      PCDeviceSetRenderState(0x3a, 0x7f);
      PCDeviceSetRenderState(0x3b, 0x80);
      if (p->mode == 1)
        g_unk009d08d0.FUN_0052b370(0);
      else
        g_unk009d08d0.FUN_0052b3f0(0);
    } else {
      PCDeviceSetRenderState(0x16, 2);
      PCDeviceSetRenderState(0x34, 1);
      PCDeviceSetRenderState(0xb9, 0);
      PCDeviceSetRenderState(0x38, 6);
      PCDeviceSetRenderState(0x36, 6);
      PCDeviceSetRenderState(0x37, 1);
      PCDeviceSetRenderState(0x35, 1);
      PCDeviceSetRenderState(0x39, 0);
      PCDeviceSetRenderState(0x3a, 0);
      PCDeviceSetRenderState(0x3b, 0);
      PCDeviceSetRenderState(0x39, level + 1);
      PCDeviceSetRenderState(0x3a, 0x7f);
      PCDeviceSetRenderState(0x3b, 0x80);
      if (p->mode == 1)
        g_unk009d08d0.FUN_0052b370(0);
      else
        g_unk009d08d0.FUN_0052b3f0(0);
      PCDeviceSetRenderState(0x16, 3);
      PCDeviceSetRenderState(0x34, 1);
      PCDeviceSetRenderState(0xb9, 0);
      PCDeviceSetRenderState(0x38, 6);
      PCDeviceSetRenderState(0x36, 6);
      PCDeviceSetRenderState(0x37, 1);
      PCDeviceSetRenderState(0x35, 1);
      PCDeviceSetRenderState(0x39, 0);
      PCDeviceSetRenderState(0x3a, 0);
      PCDeviceSetRenderState(0x3b, 0);
      PCDeviceSetRenderState(0x39, level + 1);
      PCDeviceSetRenderState(0x3a, 0x7f);
      PCDeviceSetRenderState(0x3b, 0x80);
      if (p->mode == 1)
        g_unk009d08d0.FUN_0052b370(0);
      else
        g_unk009d08d0.FUN_0052b3f0(0);
    }
    g_unk009d08d0.FUN_0052bb00(0, 1, 0);
    PCDeviceSetRenderState(0x16, 2);
    PCDeviceSetRenderState(0xb9, 0);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x38, 6);
    PCDeviceSetRenderState(0x36, 1);
    PCDeviceSetRenderState(0x37, 3);
    PCDeviceSetRenderState(0x35, 1);
    PCDeviceSetRenderState(0x39, 0);
    PCDeviceSetRenderState(0x3a, 0);
    PCDeviceSetRenderState(0x3b, 0);
    PCDeviceSetRenderState(0x39, level + 1);
    PCDeviceSetRenderState(0x3a, 0x80);
    PCDeviceSetRenderState(0x3b, 0xff);
    PCDeviceSetRenderState(0x1b, 1);
    if (g_unk0094c0a8 == 0) {
      PCDeviceSetRenderState(0x13, 9);
      PCDeviceSetRenderState(0x14, 3);
      PCDeviceSetRenderState(0xab, 1);
    } else {
      PCDeviceSetRenderState(0x13, 2);
      PCDeviceSetRenderState(0x14, 2);
      PCDeviceSetRenderState(0xab, 1);
    }
    f32 v = w * p->fac * 0.5;
    f32 ps[4];
    ps[0] = v;
    ps[1] = v;
    ps[2] = v;
    ps[3] = 1.0f;
    PCDeviceSetPixelShaderConstantsF(g_unk009d10c4 >= 4 ? 0x85 : 0, ps, 1);
    Unk7150BindShaders((Unk7150Shaders *)g_unk029f3e50);
    if (p->mode == 1)
      g_unk009d08d0.FUN_0052b370(0);
    else
      g_unk009d08d0.FUN_0052b3f0(0);
  }
  PCDeviceSetRenderState(0xab, 1);
  PCDeviceSetRenderState(0x34, 0);
}

// FUNCTION: LEGOBATMAN 0x00707840
static void FUN_00707840(Unk707840Dest *dest, Unk707840Light *light, i32 face) {
  Unk707da0Mtx inv;
  Unk707da0Mtx tmp;
  Unk707da0Mtx bias;
  i32 i;
  NUVEC *dir;
  f32 far_plane;
  Unk707840Face *src;
  if (light->type == 0) {
    NuMtxInv(&inv, &light->me0);
    dest->f12c = 0.0f;
    dir = (NUVEC *)&dest->f12c;
    dest->f130 = 0.0f;
    dest->f134 = -1.0f;
    dest->f138 = 0.0f;
    NuVecMtxRotate(dir, dir, &inv);
    NuVecMtxRotate(dir, dir, &light->m60);
    NuVecNorm(dir, dir);
  } else {
    struct V4 {
      f32 x, y, z, w;
    };
    *(V4 *)&dest->f12c = *(V4 *)&dest->f20;
  }
  // Both arms are the same in the original: the flag is still tested.
  if (light->f05) {
    dest->f13c = light->f160;
  } else {
    dest->f13c = light->f160;
  }
  dest->f140 = light->f164 > 0.0f ? 1.0f / light->f164 : 0.0f;
  dest->f144 = 1.0f - light->f168;
  dest->f148 = light->f16c;
  far_plane = dest->count == 1 ? 1000.0f : light->f1268;
  dest->f14c = far_plane;
  dest->f150 = dest->f40;
  dest->f154 = 1.0f / (dest->f44 - dest->f40);
  dest->f158 = dest->f4c;
  bias.f[0] = 0.5f;
  bias.f[1] = 0.0f;
  bias.f[2] = 0.0f;
  bias.f[3] = 0.0f;
  bias.f[4] = 0.0f;
  bias.f[5] = -0.5f;
  bias.f[6] = 0.0f;
  bias.f[7] = 0.0f;
  bias.f[8] = 0.0f;
  bias.f[9] = 0.0f;
  bias.f[10] = 0.5f;
  bias.f[11] = 0.0f;
  bias.f[12] = 0.5f;
  bias.f[13] = 0.5f;
  bias.f[14] = 0.5f;
  bias.f[15] = 1.0f;
  for (i = 0; i < dest->count; i++) {
    Unk707840View *view = dest->views[i];
    src = light->type == 1 ? &light->faces[face] : &light->faces[i];
    NuMtxInv(&tmp, &src->m);
    NuMtxTranspose(&dest->entries[i].m, &view->m50);
    FUN_00692930(&inv, &tmp, &view->m10);
    FUN_00692930(&inv, &inv, &bias);
    NuMtxInvH(&inv, &inv);
    dest->entries[i].a[0] = inv.f[2];
    dest->entries[i].a[1] = inv.f[6];
    dest->entries[i].a[2] = inv.f[10];
    dest->entries[i].a[3] = inv.f[14];
    dest->entries[i].b[0] = inv.f[3];
    dest->entries[i].b[1] = inv.f[7];
    dest->entries[i].b[2] = inv.f[11];
    dest->entries[i].b[3] = inv.f[15];
    dest->entries[i].c[0] = src->f0c0;
    dest->entries[i].c[1] = 1.0f - src->f0c4;
    dest->entries[i].c[2] = light->f170;
    dest->entries[i].c[3] = 1.0f / (light->f174 - light->f170);
  }
}

// Keeps FUN_00707840 alive and static until its caller (0x739020) is in this
// file.
void Unk_InlineUser_00707840(Unk707840Light *light, Unk707840Dest *dest,
                             i32 face) {
  FUN_00707840(dest, light, face);
  FUN_00707840(dest, light, -1);
}

struct VuVec00707bc0 {
  f32 x, y, z, w;

  VuVec00707bc0() {}
  VuVec00707bc0(f32 vx, f32 vy, f32 vz, f32 vw) {
    x = vx;
    y = vy;
    z = vz;
    w = vw;
  }
};

// FUNCTION: LEGOBATMAN 0x00707b20
static __declspec(noinline) NUMTX *Unk_00707b20(NUMTX *dst, const NUMTX *a,
                                                const NUMTX *b) {
  NuMtxMulH(dst, a, b);
  return dst;
}

NUMTX *Unk_InlineUser_00707b20(NUMTX *dst, const NUMTX *a, const NUMTX *b) {
  return Unk_00707b20(dst, a, b);
}

// FUNCTION: LEGOBATMAN 0x00707b30
static __declspec(noinline) NUVEC *Unk_00707b30(NUVEC *out, NUVEC *v,
                                                NUMTX *m) {
  NuVecMtxTransformH(out, v, m);
  return out;
}

NUVEC *Unk_InlineUser_00707b30(NUVEC *out, NUVEC *v, NUMTX *m) {
  return Unk_00707b30(out, v, m);
}

// FUNCTION: LEGOBATMAN 0x00707b40
static __declspec(noinline) Unk707da0Mtx *Unk_00707b40(Unk707da0Mtx *mi,
                                                       Unk707da0Mtx *m0) {
  NuMtxInvH(mi, m0);
  return mi;
}

Unk707da0Mtx *Unk_InlineUser_00707b40(Unk707da0Mtx *mi, Unk707da0Mtx *m0) {
  return Unk_00707b40(mi, m0);
}

// FUNCTION: LEGOBATMAN 0x00707b50
static __declspec(noinline) Unk707da0Mtx *Unk_00707b50(Unk707da0Mtx *m,
                                                       Unk707da0Mtx *m0) {
  NuMtxInv(m, m0);
  return m;
}

Unk707da0Mtx *Unk_InlineUser_00707b50(Unk707da0Mtx *m, Unk707da0Mtx *m0) {
  return Unk_00707b50(m, m0);
}

// FUNCTION: LEGOBATMAN 0x00707b60
void Unk_00707b60(void) {}

// FUNCTION: LEGOBATMAN 0x00707b70
static __declspec(noinline) NUVEC *Unk_00707b70(NUVEC *out, NUVEC *v) {
  NuVecNeg(out, v);
  return out;
}

NUVEC *Unk_InlineUser_00707b70(NUVEC *out, NUVEC *v) {
  return Unk_00707b70(out, v);
}

// FUNCTION: LEGOBATMAN 0x00707b80
static __declspec(noinline) NUVEC *Unk_00707b80(NUVEC *out, NUVEC *v) {
  NuVecNorm(out, v);
  return out;
}

NUVEC *Unk_InlineUser_00707b80(NUVEC *out, NUVEC *v) {
  return Unk_00707b80(out, v);
}

// FUNCTION: LEGOBATMAN 0x00707b90
static __declspec(noinline) NUVEC *Unk_00707b90(NUVEC *out, const NUVEC *l,
                                                const NUVEC *r) {
  NuVecCross(out, l, r);
  return out;
}

NUVEC *Unk_InlineUser_00707b90(NUVEC *out, const NUVEC *l, const NUVEC *r) {
  return Unk_00707b90(out, l, r);
}

float NuVecDot(nuvec_s *a, nuvec_s *b);

// FUNCTION: LEGOBATMAN 0x00707ba0
static __declspec(noinline) float Unk_00707ba0(nuvec_s *a, nuvec_s *b) {
  return NuVecDot(a, b);
}

float Unk_InlineUser_00707ba0(nuvec_s *a, nuvec_s *b) {
  return Unk_00707ba0(a, b);
}

// FUNCTION: LEGOBATMAN 0x00707bb0
static __declspec(noinline) NUVEC *Unk_00707bb0(NUVEC *out, NUVEC *a,
                                                NUVEC *b) {
  NuVecAdd(out, a, b);
  return out;
}

NUVEC *Unk_InlineUser_00707bb0(NUVEC *out, NUVEC *a, NUVEC *b) {
  return Unk_00707bb0(out, a, b);
}

// FUNCTION: LEGOBATMAN 0x00707bc0
static VuVec00707bc0 FUN_00707bc0(const VuVec00707bc0 &a,
                                  const VuVec00707bc0 &b) {
  return VuVec00707bc0(a.x < b.x ? a.x : b.x, a.y < b.y ? a.y : b.y,
                       a.z < b.z ? a.z : b.z, 1.0f);
}

// FUNCTION: LEGOBATMAN 0x00707c30
static VuVec00707bc0 FUN_00707c30(const VuVec00707bc0 &a,
                                  const VuVec00707bc0 &b) {
  return VuVec00707bc0(a.x > b.x ? a.x : b.x, a.y > b.y ? a.y : b.y,
                       a.z > b.z ? a.z : b.z, 1.0f);
}

// Keeps FUN_00707bc0 and FUN_00707c30 alive and static; their callers are
// unknown.
void Unk_InlineUser_00707bc0(VuVec00707bc0 *out, const VuVec00707bc0 *a,
                             const VuVec00707bc0 *b) {
  out[0] = FUN_00707bc0(a[0], b[0]);
  out[1] = FUN_00707c30(a[0], b[0]);
  out[2] = FUN_00707bc0(a[1], b[1]);
  out[3] = FUN_00707c30(a[1], b[1]);
}

// FUNCTION: LEGOBATMAN 0x00707ca0
void Unk_00707ca0(void) {}

// FUNCTION: LEGOBATMAN 0x00707cb0
static void BuildLookMtx_00707cb0(Unk707da0Mtx *m, NUVEC *a, NUVEC *b,
                                  Unk707da0Mtx *out) {
  Unk707da0Mtx inv;
  NuMtxSetIdentity(m);
  NUVEC *r0 = (NUVEC *)&m->f[0];
  NUVEC *r1 = (NUVEC *)&m->f[4];
  NUVEC *r2 = (NUVEC *)&m->f[8];
  NUVEC v;
  NuVecNeg(&v, a);
  *r1 = v;
  NuVecCross(&v, b, r1);
  NUVEC up = v;
  {
    NUVEC n;
    NuVecCross(&n, r1, &up);
    *r2 = n;
  }
  {
    NUVEC n;
    NuVecNorm(&n, r2);
    *r2 = n;
  }
  {
    NUVEC n;
    NuVecCross(&n, r1, r2);
    *r0 = n;
  }
  NuMtxInv(&inv, m);
  *out = inv;
}

// FUNCTION: LEGOBATMAN 0x00707da0
static void FUN_00707da0(Unk707da0Mtx *in, char *out) {
  Unk707da0Mtx m;
  Unk707da0Mtx a;
  Unk707da0Mtx b;
  Unk707da0Mtx c;
  m.f[0] = 1.0f;
  m.f[1] = 0.0f;
  m.f[2] = 0.0f;
  m.f[3] = 0.0f;
  m.f[4] = 0.0f;
  m.f[5] = 1.0f;
  m.f[6] = 0.0f;
  m.f[7] = 0.0f;
  m.f[8] = 0.0f;
  m.f[9] = 0.0f;
  m.f[10] = 2.0f;
  m.f[11] = 0.0f;
  m.f[12] = 0.0f;
  m.f[13] = 0.0f;
  m.f[14] = -1.0f;
  m.f[15] = 1.0f;
  NuMtxMulH((NUMTX *)&a, (NUMTX *)in, (NUMTX *)(in + 1));
  b = a;
  NuMtxMulH((NUMTX *)&c, (NUMTX *)&b, (NUMTX *)&m);
  *(Unk707da0Mtx *)(out + 0x10) = c;
}

// FUNCTION: LEGOBATMAN 0x00707e60
static void FUN_00707e60(Unk707da0Mtx *in, char *out) {
  Unk707da0Mtx m;
  Unk707da0Mtx a;
  Unk707da0Mtx b;
  Unk707da0Mtx c;
  m.f[0] = 1.0f;
  m.f[1] = 0.0f;
  m.f[2] = 0.0f;
  m.f[3] = 0.0f;
  m.f[4] = 0.0f;
  m.f[5] = 1.0f;
  m.f[6] = 0.0f;
  m.f[7] = 0.0f;
  m.f[8] = 0.0f;
  m.f[9] = 0.0f;
  m.f[10] = 2.0f;
  m.f[11] = 0.0f;
  m.f[12] = 0.0f;
  m.f[13] = 0.0f;
  m.f[14] = -1.0f;
  m.f[15] = 1.0f;
  NuMtxMulH((NUMTX *)&a, (NUMTX *)in, (NUMTX *)(in + 1));
  b = a;
  NuMtxMulH((NUMTX *)&c, (NUMTX *)&b, (NUMTX *)&m);
  *(Unk707da0Mtx *)(out + 0x10) = c;
}

// Stand-in callers (originals are in other TUs): keep the statics emitted.
void Unk_00707da0_Caller(Unk707da0Mtx *in, char *out) {
  FUN_00707da0(in, out);
  FUN_00707e60(in, out);
}

void NuMtxInvH(NUMTX *mi, const NUMTX *m0);
// GLOBAL: LEGOBATMAN 0x00897df0
extern NUMTX g_unk00897df0;

// FUNCTION: LEGOBATMAN 0x00707f20
static void FUN_00707f20(char *light, char *out) {
  NUMTX inv;
  NUMTX copy1;
  NUMTX product;
  NUMTX copy2;
  NUMTX result;
  NuMtxInvH(&inv, (const NUMTX *)(light + 0x60));
  copy1 = inv;
  NuMtxMulH(&product, &copy1, (NUMTX *)(out + 0x10));
  copy2 = product;
  NuMtxMulH(&result, &copy2, &g_unk00897df0);
  *(NUMTX *)(out + 0x50) = result;
}

void Unk_00707f20_Caller(char *light, char *out) { FUN_00707f20(light, out); }

// FUNCTION: LEGOBATMAN 0x00707fb0
static void PostShadowProjectBounds(const NUVEC4 *vertices, i32 count,
                                    NUVEC *offset, f32 scale, f32 *xmin_out,
                                    f32 *xmax_out, f32 *ymin_out,
                                    f32 *ymax_out) {
  f32 xmin = 3.402823466e38f;
  f32 xmax = -3.402823466e38f;
  f32 ymin = 3.402823466e38f;
  f32 ymax = -3.402823466e38f;
  for (i32 i = 0; i < count; ++i) {
    NUVEC result;
    NuVecAdd(&result, (NUVEC *)&vertices[i], offset);
    f32 x = result.x * scale / result.z;
    f32 y = result.y * scale / result.z;
    if (x < xmin) {
      xmin = x;
    } else if (x > xmax) {
      xmax = x;
    }
    if (y < ymin) {
      ymin = y;
    } else if (y > ymax) {
      ymax = y;
    }
  }
  *xmin_out = xmin;
  *xmax_out = xmax;
  *ymin_out = ymin;
  *ymax_out = ymax;
}

struct Unk_007080b0_item {
  u8 unk_00[0x10];
  i32 value_10;
  i32 value_14;
};

struct Unk_007080b0_s {
  Unk_007080b0_item *items[2];
  i32 count; // 0x8
};

// FUNCTION: LEGOBATMAN 0x007080b0
static bool FUN_007080b0(Unk_007080b0_s *p) {
  if (p->count > 0) {
    return false;
  }
  for (i32 i = 0; i < 2; ++i) {
    Unk_007080b0_item *item = p->items[i];
    if (item != 0 && item->value_10 != item->value_14) {
      return false;
    }
  }
  return true;
}

// Keeps FUN_007080b0 alive and static; no caller of it exists in the exe.
bool Unk_InlineUser_007080b0(Unk_007080b0_s *p) { return FUN_007080b0(p); }

// SYNTHETIC: LEGOBATMAN 0x00729d30 NuSSAOFilterGen::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x007040f0
void NuSSAOFilterGen::initResources() {}

// FUNCTION: LEGOBATMAN 0x00704100
void NuSSAOFilterGen::destroyResources() {}

// FUNCTION: LEGOBATMAN 0x00704110
void NuSSAOFilterGen::initTextureResources(i32 width, i32 height) {}

// FUNCTION: LEGOBATMAN 0x00704120
void NuSSAOFilterGen::destroyTextureResources() {}

// FUNCTION: LEGOBATMAN 0x00704130
void NuSSAOFilterGen::render() {}

struct Unk_00704140_item {
  nuvec_s angle;    // 0x0
  nuvec_s velocity; // 0xc
};

struct Unk_00704140_buf {
  struct Unk_00704140_src *src;
  Unk_00704140_item items[0x100];
};

struct Unk_00704140_src {
  u8 pad0[0x168];
  i32 count;                      // 0x168
  struct Unk_00704140_bone *p16c; // 0x16c
  NUMTX *p170;                    // 0x170
  u8 pad174[0x1f0 - 0x174];
  struct Unk_00704140_params *p1f0; // 0x1f0
  i32 i1f4;                         // 0x1f4
};

struct Unk_00704140_bone {
  u8 pad0[0x50];
  u8 parent; // 0x50, 0xff for a root
  u8 pad51[0x60 - 0x51];
};

struct Unk_00704140_params {
  i32 unk0;
  f32 *stiffness; // 0x4
};

// FUNCTION: LEGOBATMAN 0x00704140
Unk_00704140_buf *FUN_00704140(Unk_00704140_src *src, VARIPTR *buf) {
  if (!src)
    return 0;
  if (src->i1f4 < 2)
    return 0;
  if (!src->p1f0)
    return 0;
  Unk_00704140_buf *p = (Unk_00704140_buf *)((buf->addr + 0xf) & ~0xf);
  buf->addr = ((buf->addr + 0xf) & ~0xf) + sizeof(Unk_00704140_buf);
  memset(p, 0, sizeof(Unk_00704140_buf));
  p->src = src;
  for (i32 i = 0; i < p->src->count; i++) {
    p->items[i].angle.x = p->items[i].angle.y = p->items[i].angle.z = 0.0f;
    p->items[i].velocity.x = p->items[i].velocity.y = p->items[i].velocity.z =
        0.0f;
  }
  return p;
}

// TCS layout, from saga-pc legoapi/legoapi_types.h
struct OcclusionManager { // size 0x170
  OcclusionManager();
  ~OcclusionManager();
  void Init(u32, VARIPTR *, VARIPTR);
  bool initialized;              // 0x000
  bool enabled;                  // 0x001
  u8 unknown_02[14];             // 0x002
  OccluderSet sets[2];           // 0x010
  OccluderSet *building_set;     // 0x150
  OccluderSet *current_set;      // 0x154
  f32 occluder_dot_threshold;    // 0x158
  f32 occluder_screen_threshold; // 0x15c
  u32 occluded_count;            // 0x160
  u32 query_count;               // 0x164
  u8 unknown_168[8];             // 0x168
  bool IsOccludedOBB(const NUVEC *, const NUVEC *, const NUMTX *);
  bool IsOccludedSphere(const NUVEC *, f32);
  void EndFrame();
  void BeginFrame();
  void OnCameraSet();
  void RenderZPass() const;
  void RenderStats() const;
  void FUN_0072a240(const NUVEC *, const NUVEC *, const NUVEC *, const NUVEC *);
  void AddOccluder(const NUVEC *, f32);
  void AddOccluder(const NUVEC *, const NUVEC *, const NUMTX *);
  bool IsInitialized();
  bool IsActive();
  void SetOccluderDotThreshold(f32 threshold);
  void SetOccluderScreenThreshold(f32 threshold);
  OccluderSet *GetCurrentSet();
  void SetEnabled(bool value);
  void FUN_0072a220();
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00704210
bool OcclusionManager::IsActive() { return initialized && enabled; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00704230
void OcclusionManager::SetOccluderDotThreshold(f32 threshold) {
  occluder_dot_threshold = threshold;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00704240
void OcclusionManager::SetOccluderScreenThreshold(f32 threshold) {
  occluder_screen_threshold = threshold;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00704250
OccluderSet *OcclusionManager::GetCurrentSet() { return current_set; }

struct OccCorner {
  f32 x, y, z, w;
};

#include "../numath/numtx_inline_unk.h"

static f32 Nu3dIncludesFabs(f32 f) {
  f32 rv;

  *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
  return rv;
}

static inline void OccluderCross(NUVEC *dst, const NUVEC &a, const NUVEC &b) {
  NuVecCross(dst, (NUVEC *)&a, (NUVEC *)&b);
}

// FUNCTION: LEGOBATMAN 0x0072abf0
void OccluderSet::PrepareForQueries(const NUMTX *query,
                                    const NUMTX *projection) {
  projection_matrix = *projection;
  query_matrix = *query;
  for (u32 index = 0; index != count; ++index) {
    PC_OCCLUDER_RECORD &record = occluders[index];
    record.min_x = 1000000.0f;
    record.min_y = 1000000.0f;
    record.min_depth = 1000000.0f;
    record.max_x = -1000000.0f;
    record.max_y = -1000000.0f;
    record.depth = -1000000.0f;
    bool valid = true;
    for (u32 vertex = 0; vertex != 4; ++vertex) {
      NuVec4MtxTransform(&record.transformed[vertex],
                         (NUVEC *)&record.vertices[vertex], &projection_matrix);
      if (!(record.transformed[vertex].w > 0.0f)) {
        valid = false;
        break;
      }
      record.transformed[vertex].x /= record.transformed[vertex].w;
      record.transformed[vertex].y /= record.transformed[vertex].w;
      record.transformed[vertex].z /= record.transformed[vertex].w;
      record.min_x = record.transformed[vertex].x < record.min_x
                         ? record.transformed[vertex].x
                         : record.min_x;
      record.min_y = record.transformed[vertex].y < record.min_y
                         ? record.transformed[vertex].y
                         : record.min_y;
      record.max_x = record.transformed[vertex].x > record.max_x
                         ? record.transformed[vertex].x
                         : record.max_x;
      record.max_y = record.transformed[vertex].y > record.max_y
                         ? record.transformed[vertex].y
                         : record.max_y;
      record.min_depth = record.transformed[vertex].w < record.min_depth
                             ? record.transformed[vertex].w
                             : record.min_depth;
      record.depth = record.transformed[vertex].w > record.depth
                         ? record.transformed[vertex].w
                         : record.depth;
    }
    if (valid && (record.depth < 0.0f || record.min_depth < 0.0f ||
                  record.max_x < -1.0f || record.min_x > 1.0f ||
                  record.max_y < -1.0f || record.min_y > 1.0f)) {
      valid = false;
    }
    if (valid) {
      indices[index] = index;
    } else {
      indices[index] = 0xffffffffu;
    }
  }
  qsort(indices, count, sizeof(*indices), SortByDepth);
  valid_count = count;
  for (u32 i = 0; i != count; ++i) {
    if (indices[i] == 0xffffffffu) {
      valid_count = i;
      break;
    }
  }
  queries_prepared = true;
}

// FUNCTION: LEGOBATMAN 0x007043b0
i32 OccluderSet::SortByDepth(const void *left, const void *right) {
  i32 a = *static_cast<const i32 *>(left);
  i32 b = *static_cast<const i32 *>(right);
  if (a == -1) {
    return 1;
  }
  if (b == -1) {
    return -1;
  }
  PC_OCCLUDER_RECORD *records = g_OcclusionManager.current_set->occluders;
  return records[a].depth < records[b].depth ? -1 : 1;
}

struct VuVec00704400 {
  f32 x, y, z, w;
};

static f32 VuVecDot00704400(const VuVec00704400 &a, const VuVec00704400 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}

// STUB: LEGOBATMAN 0x00704400
bool OccluderSet::IsOccludedSphere(const NUVEC *center, f32 radius) {
  if (!queries_prepared || valid_count == 0) {
    return false;
  }
  NUVEC4 projected;
  NuVec4MtxTransform(&projected, center, &projection_matrix);
  if (projected.w < radius) {
    return false;
  }
  projected.x /= projected.w;
  projected.y /= projected.w;
  projected.z /= projected.w;
  f32 screen_radius = radius / projected.w;
  i32 limit = static_cast<i32>(count) > 100 ? 100 : static_cast<i32>(count);
  for (i32 i = 0; i != limit; ++i) {
    if (indices[i] == 0xffffffffu) {
      continue;
    }
    PC_OCCLUDER_RECORD &record = occluders[indices[i]];
    if (record.depth > projected.w - radius - 2.0) {
      return false;
    }
    if (projected.x - screen_radius > record.max_x ||
        projected.y - screen_radius > record.max_y ||
        projected.x + screen_radius < record.min_x ||
        projected.y + screen_radius < record.min_y) {
      continue;
    }
    NUVEC cross;
    OccluderCross(&cross, record.transformed[2] - record.transformed[0],
                  record.transformed[1] - record.transformed[0]);
    bool clockwise = cross.z > 0.0f;
    __declspec(align(16)) NUVEC4 normal;
    normal.z = normal.w = 0.0f;
    i32 edge;
    for (edge = 0; edge != 4; ++edge) {
      i32 start = edge;
      i32 end = (edge + 1) % 4;
      if (!clockwise) {
        end = 3 - end;
        start = 3 - edge;
      }
      const NUVEC4 &first = record.transformed[start];
      const NUVEC4 &second = record.transformed[end];
      normal.x = second.y - first.y;
      normal.y = -(second.x - first.x);
      NuVecNorm((NUVEC *)&normal, (NUVEC *)&normal);
      normal.z = normal.w = 0.0f;
      __declspec(align(16)) NUVEC4 delta;
      delta.x = projected.x - first.x;
      delta.y = projected.y - first.y;
      delta.z = 0.0f;
      f32 distance =
          VuVecDot00704400(*(VuVec00704400 *)&normal, *(VuVec00704400 *)&delta);
      if (distance - screen_radius < 0.0) {
        break;
      }
    }
    if (edge == 4) {
      return true;
    }
  }
  return false;
}

// NUVEC4 with its inline operators; 16-byte aligned like every value here.
struct __declspec(align(16)) OccluderVec4 {
  f32 x, y, z, w;

  OccluderVec4() {}

  f32 Dot(const OccluderVec4 &o) const { return x * o.x + y * o.y + z * o.z; }
  void Cross(const OccluderVec4 &a, const OccluderVec4 &b) {
    NuVecCross((NUVEC *)this, (const NUVEC *)&a, (const NUVEC *)&b);
  }
};

static inline OccluderVec4 OccluderSub(const NUVEC4 &a, const NUVEC4 &b) {
  OccluderVec4 result;
  result.x = a.x - b.x;
  result.y = a.y - b.y;
  result.z = a.z - b.z;
  return result;
}

// STUB: LEGOBATMAN 0x007046f0
bool OccluderSet::IsOccludedOBB(const NUVEC *minimum, const NUVEC *maximum,
                                const NUMTX *matrix) {
  f32 min_x = 1000000.0f;
  f32 min_y = 1000000.0f;
  f32 max_x = -1000000.0f;
  f32 max_y = -1000000.0f;
  f32 min_depth = 1000000.0f;
  if (!valid_count || !queries_prepared) {
    return false;
  }
  NUVEC4 corners[8];
  OccluderVertexSet(&corners[0], minimum->x, maximum->y, minimum->z, 1.0f);
  OccluderVertexSet(&corners[1], minimum->x, maximum->y, maximum->z, 1.0f);
  OccluderVertexSet(&corners[2], maximum->x, maximum->y, maximum->z, 1.0f);
  OccluderVertexSet(&corners[3], maximum->x, maximum->y, minimum->z, 1.0f);
  OccluderVertexSet(&corners[4], minimum->x, minimum->y, minimum->z, 1.0f);
  OccluderVertexSet(&corners[5], minimum->x, minimum->y, maximum->z, 1.0f);
  OccluderVertexSet(&corners[6], maximum->x, minimum->y, maximum->z, 1.0f);
  OccluderVertexSet(&corners[7], maximum->x, minimum->y, minimum->z, 1.0f);
  NUMTX transform;
  if (matrix) {
    NuMtxMulH(&transform, (NUMTX *)matrix, &projection_matrix);
  } else {
    NuMtxCopyRaw(&transform, &projection_matrix);
  }
  for (u32 i = 0; i != 8; ++i) {
    NuVec4MtxTransform(&corners[i], (NUVEC *)&corners[i], &transform);
    if (corners[i].w <= 0.0f) {
      return false;
    }
    corners[i].x /= corners[i].w;
    corners[i].y /= corners[i].w;
    corners[i].z /= corners[i].w;
    if (corners[i].x < min_x) {
      min_x = corners[i].x;
    }
    if (corners[i].y < min_y) {
      min_y = corners[i].y;
    }
    if (corners[i].x > max_x) {
      max_x = corners[i].x;
    }
    if (corners[i].y > max_y) {
      max_y = corners[i].y;
    }
    if (corners[i].w < min_depth) {
      min_depth = corners[i].w;
    }
  }
  i32 limit = 100;
  if (static_cast<i32>(count) <= 100) {
    limit = static_cast<i32>(count);
  }
  for (i32 i = 0; i != limit; ++i) {
    if (indices[i] == 0xffffffffu) {
      continue;
    }
    PC_OCCLUDER_RECORD &record = occluders[indices[i]];
    if (record.depth > min_depth - 2.0) {
      return false;
    }
    if (min_x > record.max_x || min_y > record.max_y || max_x < record.min_x ||
        max_y < record.min_y) {
      continue;
    }
    OccluderVec4 cross;
    cross.Cross(OccluderSub(record.transformed[2], record.transformed[0]),
                OccluderSub(record.transformed[1], record.transformed[0]));
    bool clockwise = cross.z > 0.0f;
    OccluderVec4 normal;
    normal.z = 0.0f;
    normal.w = 0.0f;
    bool separated = false;
    for (i32 edge = 0; edge != 4; ++edge) {
      i32 start = edge;
      i32 end = (edge + 1) % 4;
      if (!clockwise) {
        start = 3 - edge;
        end = 3 - (edge + 1) % 4;
      }
      const NUVEC4 &first = record.transformed[start];
      const NUVEC4 &second = record.transformed[end];
      normal.x = second.y - first.y;
      normal.y = -(second.x - first.x);
      NuVecNorm((NUVEC *)&normal, (NUVEC *)&normal);
      normal.z = normal.w = 0.0f;
      for (i32 corner = 0; corner != 8; ++corner) {
        OccluderVec4 delta = OccluderSub(corners[corner], first);
        delta.z = 0.0f;
        f32 distance = normal.Dot(delta);
        if (distance < 0.01f) {
          separated = true;
          break;
        }
      }
      if (separated) {
        break;
      }
    }
    if (!separated) {
      return true;
    }
  }
  return false;
}

// Prim state shared with nuinline_unk.h (declared locally; this TU needs
// only a few of its statics).
struct Unk029dcd34V {
  f32 x, y, z;
  u32 colour;
  f32 u, v;
};
// GLOBAL: LEGOBATMAN 0x029dcc13
extern u8 g_unk029dcc13;
// GLOBAL: LEGOBATMAN 0x029dcd34
extern struct Unk029dcd34V **g_unk029dcd34;
// GLOBAL: LEGOBATMAN 0x029dcd38
extern i32 g_unk029dcd38;
// GLOBAL: LEGOBATMAN 0x029dcd40
extern i32 g_unk029dcd40;
// GLOBAL: LEGOBATMAN 0x00b0bab8
extern i32 g_unk00b0bab8[];
// GLOBAL: LEGOBATMAN 0x029f3e60
extern struct numtl_s *g_unk029f3e60;
// GLOBAL: LEGOBATMAN 0x029f3e64
extern struct numtl_s *g_unk029f3e64;
// GLOBAL: LEGOBATMAN 0x029f3e68
extern struct numtl_s *g_unk029f3e68;
// GLOBAL: LEGOBATMAN 0x029f3e6c
extern struct numtl_s *g_unk029f3e6c;

void Unk006ef3d0(i32 cs);
void FUN_006f5b20(i32 a, i32 b, struct numtl_s *c);
void FUN_006f5cc0(i32 a, i32 b, struct numtl_s *c, i32 d);
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);
void NuPrimFlushCount2(void);
u32 NuRandInt(void);

static void NuPrim2DAddCLR(u32 c) {
  if (g_unk029dcc13)
    (*g_unk029dcd34)->colour = ((c >> 16) & 0xff) + ((c & 0xff) << 16) +
                               (c & 0xff000000) + (c & 0xff00);
  else
    (*g_unk029dcd34)->colour = ((c >> 1) & 0x7f00) + ((c & 0xfe) << 15) +
                               ((c >> 17) & 0x7f) + (c & 0xff000000);
}

static void NuPrim3DAddXYZInline(f32 x, f32 y, f32 z) {
  (*g_unk029dcd34)->x = x;
  (*g_unk029dcd34)->y = y;
  (*g_unk029dcd34)->z = z;
  (*g_unk029dcd34)++;
  g_unk029dcd38++;
}

// FUNCTION: LEGOBATMAN 0x00704be0
void OccluderSet::RenderOccluders(bool depth_only) const {
  struct numtl_s *material;
  if (depth_only) {
    material = queries_prepared ? g_unk029f3e64 : g_unk029f3e60;
  } else {
    material = queries_prepared ? g_unk029f3e68 : g_unk029f3e6c;
  }
  u32 colour;
  if (queries_prepared) {
    g_unk029dcd40++;
    Unk006ef3d0(1);
    FUN_006f5b20(12, 5, material);
    for (u32 i = 0; i != count; ++i) {
      if (indices[i] == 0xffffffffu) {
        continue;
      }
      const PC_OCCLUDER_RECORD &record = occluders[indices[i]];
      if (record.min_depth < 0.0f || record.depth < 0.0f) {
        continue;
      }
      colour = NuRandInt() | 0xff000000u;
      NuPrim2DAddCLR(colour);
      NuPrim2DAddXYZ(record.transformed[0].x, record.transformed[0].y,
                     record.transformed[0].z);
      NuPrim2DAddCLR(colour);
      NuPrim2DAddXYZ(record.transformed[1].x, record.transformed[1].y,
                     record.transformed[1].z);
      NuPrim2DAddCLR(colour);
      NuPrim2DAddXYZ(record.transformed[2].x, record.transformed[2].y,
                     record.transformed[2].z);
      NuPrim2DAddCLR(colour);
      NuPrim2DAddXYZ(record.transformed[2].x, record.transformed[2].y,
                     record.transformed[2].z);
      NuPrim2DAddCLR(colour);
      NuPrim2DAddXYZ(record.transformed[3].x, record.transformed[3].y,
                     record.transformed[3].z);
      NuPrim2DAddCLR(colour);
      NuPrim2DAddXYZ(record.transformed[0].x, record.transformed[0].y,
                     record.transformed[0].z);
    }
    NuPrimFlushCount();
    g_unk029dcd40--;
    Unk006ef3d0(g_unk00b0bab8[g_unk029dcd40]);
  } else {
    FUN_006f5cc0(12, 5, material, 0);
    for (u32 i = 0; i != count; ++i) {
      const PC_OCCLUDER_RECORD &record = occluders[i];
      colour = NuRandInt() | 0xff000000u;
      NuPrim2DAddCLR(colour);
      NuPrim3DAddXYZInline(record.vertices[0].x, record.vertices[0].y,
                           record.vertices[0].z);
      NuPrim2DAddCLR(colour);
      NuPrim3DAddXYZInline(record.vertices[1].x, record.vertices[1].y,
                           record.vertices[1].z);
      NuPrim2DAddCLR(colour);
      NuPrim3DAddXYZInline(record.vertices[2].x, record.vertices[2].y,
                           record.vertices[2].z);
      NuPrim2DAddCLR(colour);
      NuPrim3DAddXYZInline(record.vertices[2].x, record.vertices[2].y,
                           record.vertices[2].z);
      NuPrim2DAddCLR(colour);
      NuPrim3DAddXYZInline(record.vertices[3].x, record.vertices[3].y,
                           record.vertices[3].z);
      NuPrim2DAddCLR(colour);
      NuPrim3DAddXYZInline(record.vertices[0].x, record.vertices[0].y,
                           record.vertices[0].z);
    }
    NuPrimFlushCount2();
  }
}

// FUNCTION: LEGOBATMAN 0x00704f90
void OccluderSet::ResetQueries() { queries_prepared = false; }

// GLOBAL: LEGOBATMAN 0x009a7330
extern OcclusionManager g_OcclusionManager;

// FUNCTION: LEGOBATMAN 0x00704fa0
extern "C" i32 NuOcclusionManagerIsInitialized(void) {
  return g_OcclusionManager.initialized != 0;
}

// FUNCTION: LEGOBATMAN 0x00704fb0
extern "C" i32 NuOcclusionManagerIsEnabled(void) {
  // The int ternary narrowed to bool gives `mov eax, 1` / `test al, al`.
  return (bool)(g_OcclusionManager.initialized && g_OcclusionManager.enabled
                    ? 1
                    : 0) != 0;
}

// FUNCTION: LEGOBATMAN 0x00704fe0
extern "C" void NuOcclusionManagerSetEnabled(i32 value) {
  g_OcclusionManager.enabled = value != 0;
}

// FUNCTION: LEGOBATMAN 0x00705210
static NUVEC4 *NuVec4Min(NUVEC4 *out, const NUVEC4 *a, const NUVEC4 *b) {
  struct {
    f32 x, y, z, w;
  } r;
  r.w = a->w < b->w ? a->w : b->w;
  r.z = a->z < b->z ? a->z : b->z;
  r.y = a->y < b->y ? a->y : b->y;
  r.x = a->x < b->x ? a->x : b->x;
  out->x = r.x;
  out->y = r.y;
  out->z = r.z;
  out->w = r.w;
  return out;
}

// FUNCTION: LEGOBATMAN 0x007052a0
static NUVEC4 *NuVec4Max(NUVEC4 *out, const NUVEC4 *a, const NUVEC4 *b) {
  struct {
    f32 x, y, z, w;
  } r;
  r.w = a->w > b->w ? a->w : b->w;
  r.z = a->z > b->z ? a->z : b->z;
  r.y = a->y > b->y ? a->y : b->y;
  r.x = a->x > b->x ? a->x : b->x;
  out->x = r.x;
  out->y = r.y;
  out->z = r.z;
  out->w = r.w;
  return out;
}

struct PcShadowLight00705330 {
  i32 parameter_4; // 0x000
  u8 unknown_004[0x120 - 4];
  NUMTX projection; // 0x120
};

void NuMtxSetOrthoBlend(NUMTX *mtx, f32 l, f32 r, f32 b, f32 t, f32 n, f32 f);

// FUNCTION: LEGOBATMAN 0x00705330
extern "C" void NuDynamicLightSetDirectional(PcShadowLight00705330 *light,
                                             f32 left, f32 right, f32 bottom,
                                             f32 top, f32 near_plane,
                                             f32 far_plane) {
  light->parameter_4 = 0;
  NuMtxSetOrthoBlend(&light->projection, left, right, bottom, top, near_plane,
                     far_plane);
}

void Unk_NuVec4MinMax_Caller(NUVEC4 *o, NUVEC4 *a, NUVEC4 *b) {
  NuVec4Min(o, a, b);
  NuVec4Max(o + 1, a, b);
}

// FUNCTION: LEGOBATMAN 0x0072a1c0
OcclusionManager::~OcclusionManager() {}

// FUNCTION: LEGOBATMAN 0x0072a1e0
void OcclusionManager::BeginFrame() {
  if (initialized && enabled) {
    OccluderSet *previous = building_set;
    building_set = current_set;
    current_set = previous;
    building_set->Clear();
    occluded_count = 0;
    query_count = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0072a220
void OcclusionManager::FUN_0072a220() {
  if (initialized && enabled) {
    current_set->queries_prepared = false;
  }
}

// FUNCTION: LEGOBATMAN 0x0072a240
void OcclusionManager::FUN_0072a240(const NUVEC *a, const NUVEC *b,
                                    const NUVEC *c, const NUVEC *d) {
  if (!initialized || !enabled ||
      building_set->count >= building_set->capacity) {
    return;
  }
  if (occluder_dot_threshold > 0.0f || occluder_screen_threshold > 0.0f) {
    __declspec(align(16)) NUVEC4 projected[4];
    NuVec4MtxTransform(&projected[0], a, &g_unk009a6fd0);
    NuVec4MtxTransform(&projected[1], b, &g_unk009a6fd0);
    NuVec4MtxTransform(&projected[2], c, &g_unk009a6fd0);
    if (occluder_dot_threshold > 0.0f) {
      __declspec(align(16)) NUVEC normal;
      OccluderCross(&normal, projected[1] - projected[0],
                    projected[2] - projected[0]);
      NuVecNorm(&normal, &normal);
      if (Nu3dIncludesFabs(normal.z) < occluder_dot_threshold) {
        return;
      }
    }
    NuVec4MtxTransform(&projected[3], d, &g_unk009a6fd0);
    f32 min_x = 1000000.0f;
    f32 min_y = 1000000.0f;
    f32 max_x = -1000000.0f;
    f32 max_y = -1000000.0f;
    f32 min_depth = 1000000.0f;
    for (u32 i = 0; i != 4; ++i) {
      if (projected[i].w < 0.001f) {
        return;
      }
      projected[i].x /= projected[i].w;
      projected[i].y /= projected[i].w;
      projected[i].z /= projected[i].w;
      if (min_x > projected[i].x) {
        min_x = projected[i].x;
      }
      if (projected[i].y < min_y) {
        min_y = projected[i].y;
      }
      if (max_x < projected[i].x) {
        max_x = projected[i].x;
      }
      if (max_y < projected[i].y) {
        max_y = projected[i].y;
      }
      if (projected[i].w < min_depth) {
        min_depth = projected[i].w;
      }
    }
    if (occluder_screen_threshold > 0.0f) {
      f32 area = (max_y - min_y) * (max_x - min_x);
      if (area * 0.25 < occluder_screen_threshold) {
        return;
      }
    }
  }
  building_set->AddOccluder(a, b, c, d);
}

// FUNCTION: LEGOBATMAN 0x0072a4d0
void OcclusionManager::AddOccluder(const NUVEC *center, f32 radius) {
  if (initialized && enabled) {
    __declspec(align(16)) OccCorner v[4];
    __declspec(align(16)) f32 m[16];
    NuMtxCopyInline(m, (f32 *)&vmtx);
    OccCorner r, u, f;
    r.x = m[0] * radius, r.y = m[4] * radius, r.z = m[8] * radius;
    u.x = m[1] * radius, u.y = m[5] * radius, u.z = m[9] * radius;
    f.x = m[2] * radius, f.y = m[6] * radius, f.z = m[10] * radius;
    v[0].x = center->x;
    v[0].y = center->y;
    v[0].z = center->z;
    v[0].w = 1.0f;
    v[1].x = center->x;
    v[1].y = center->y;
    v[1].z = center->z;
    v[1].w = 1.0f;
    v[2].x = center->x;
    v[2].y = center->y;
    v[2].z = center->z;
    v[2].w = 1.0f;
    v[3].x = center->x;
    v[3].y = center->y;
    v[3].z = center->z;
    v[3].w = 1.0f;
    v[0].x += u.x;
    v[0].y += u.y;
    v[0].z += u.z;
    v[0].x -= r.x;
    v[0].y -= r.y;
    v[0].z -= r.z;
    v[0].x -= f.x;
    v[0].y -= f.y;
    v[0].z -= f.z;
    v[1].x += u.x;
    v[1].y += u.y;
    v[1].z += u.z;
    v[1].x += r.x;
    v[1].y += r.y;
    v[1].z += r.z;
    v[1].x += f.x;
    v[1].y += f.y;
    v[1].z += f.z;
    v[2].x -= u.x;
    v[2].y -= u.y;
    v[2].z -= u.z;
    v[2].x += r.x;
    v[2].y += r.y;
    v[2].z += r.z;
    v[2].x += f.x;
    v[2].y += f.y;
    v[2].z += f.z;
    v[3].x -= u.x;
    v[3].y -= u.y;
    v[3].z -= u.z;
    v[3].x -= r.x;
    v[3].y -= r.y;
    v[3].z -= r.z;
    v[3].x -= f.x;
    v[3].y -= f.y;
    v[3].z -= f.z;
    FUN_0072a240((const NUVEC *)&v[0], (const NUVEC *)&v[1],
                 (const NUVEC *)&v[2], (const NUVEC *)&v[3]);
  }
}

// FUNCTION: LEGOBATMAN 0x0072a790
void OcclusionManager::AddOccluder(const NUVEC *min, const NUVEC *max,
                                   const NUMTX *mtx) {
  OccCorner la, lb;
  if (initialized && enabled) {
    __declspec(align(16)) OccCorner c[8];
    OccCorner *p = c;
    OcclusionManager *self = this;
    la.x = min->x;
    la.y = min->y;
    la.z = min->z;
    lb.x = max->x;
    lb.y = max->y;
    lb.z = max->z;
    f32 ax = la.x, ay = la.y, az = la.z;
    f32 bx = lb.x, by = lb.y, bz = lb.z;
    c[0].x = ax;
    c[0].y = by;
    c[0].z = az;
    c[0].w = 1.0f;
    c[1].x = bx;
    c[1].y = by;
    c[1].z = bz;
    c[1].w = 1.0f;
    c[2].x = bx;
    c[2].y = ay;
    c[2].z = bz;
    c[2].w = 1.0f;
    c[3].x = ax;
    c[3].y = ay;
    c[3].z = az;
    c[3].w = 1.0f;
    c[4].x = ax;
    c[4].y = by;
    c[4].z = bz;
    c[4].w = 1.0f;
    c[5].x = bx;
    c[5].y = by;
    c[5].z = az;
    c[5].w = 1.0f;
    c[6].x = bx;
    c[6].y = ay;
    c[6].z = az;
    c[6].w = 1.0f;
    c[7].x = ax;
    c[7].y = ay;
    c[7].z = bz;
    c[7].w = 1.0f;
    i32 i = 8;
    do {
      NuVecMtxTransform((nuvec_s *)p, (nuvec_s *)p, (numtx_s *)mtx);
      ++p;
    } while (--i != 0);
    self->FUN_0072a240((const NUVEC *)&c[0], (const NUVEC *)&c[1],
                       (const NUVEC *)&c[2], (const NUVEC *)&c[3]);
    self->FUN_0072a240((const NUVEC *)&c[4], (const NUVEC *)&c[5],
                       (const NUVEC *)&c[6], (const NUVEC *)&c[7]);
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0072a920
void OcclusionManager::RenderZPass() const {
  if (initialized && enabled) {
    current_set->RenderOccluders(true);
  }
}

// What 0x00727b60 (lives in numtl_unk.cpp) reads.
struct NUMTL_PS;
void NuMtlCreatePS(NUMTL_PS *mtl, i32 is_3d);
extern i32 g_unk029f45f4;
extern i32 g_unk029f44ac;
extern NUMTL_PS **g_unk029f44b0;
extern u8 *g_unk029ee864;
extern i32 g_unk029f189c;
extern i32 numtl_renderplane;

struct MtlPSFlags1f0 {
  u32 lo : 18;
  u32 is_2d : 1;
  u32 hi : 13;
};

static void NuErrorUnk006fceb0(...) {}

// Keeps the calls to the empty hook alive.
void Unk_HookUser_006fceb0_007040c0(void *p) { NuErrorUnk006fceb0(p); }

// Stand-in for 0x00727b60 (lives in numtl_unk.cpp): gives OccluderSet::Init
// its register convention.
static __declspec(noinline) NUMTL_PS *FUN_00727b60(i32 is_3d, i32 count,
                                                   u32 plane) {
  NUMTL_PS *m = NULL;
  NUMTL_PS *prev = NULL;
  i32 i;
  if (count > 0) {
    i32 planebits = (plane & 0xff) << 4;
    i32 n = count;
    do {
      u8 *p = NULL;
      u8 *q = g_unk029ee864;
      for (i = 0; i < g_unk029f189c; i++) {
        if (!(*q & 1) && *(i32 *)(q + 0x3c) == 0) {
          p = g_unk029ee864 + i * 0x2c4;
          break;
        }
        q += 0x2c4;
      }
      if (p == NULL) {
        NuErrorUnk006fceb0();
      }
      m = (NUMTL_PS *)p;
      memset(p, 0, 0x2c4);
      *(f32 *)(p + 0x54) = 1.0f;
      *(f32 *)(p + 0x58) = 1.0f;
      *(f32 *)(p + 0x5c) = 1.0f;
      *(f32 *)(p + 0x70) = 1.0f;
      *(u32 *)(p + 0x44) |= 0x10;
      *(u16 *)p = (*(u16 *)p & 0xf00f) | planebits | 5;
      *(u32 *)(p + 0x40) = (*(u32 *)(p + 0x40) & 0xbf9e2fd0) | 0x3f962010;
      if (is_3d != 0) {
        NuThreadCriticalSectionBegin(g_unk029f45f4);
        if (g_unk029f44ac == 0x80) {
          NuErrorUnk006fceb0();
        } else {
          g_unk029f44b0[g_unk029f44ac] = m;
          g_unk029f44ac++;
          NuThreadCriticalSectionEnd(g_unk029f45f4);
        }
      } else {
        *(u32 *)(p + 0x44) |= 0x800000;
      }
      ((MtlPSFlags1f0 *)(p + 0x1f0))->is_2d = is_3d == 0;
      *(NUMTL_PS **)(p + 0x30) = prev;
      prev = m;
    } while (--n != 0);
  }
  NuMtlCreatePS(m, is_3d);
  return m;
}

extern struct numtl_s *g_unk029f3e60;
extern struct numtl_s *g_unk029f3e64;
extern struct numtl_s *g_unk029f3e68;
extern struct numtl_s *g_unk029f3e6c;

struct MtlShaderDescBlob {
  u32 w[0x82];
};
// The same 0x208 bytes; the char arrays give Init its /GS cookie.
struct OccluderShaderDesc {
  u32 flags;          // 0x000
  u32 diffuse_map_id; // 0x004
  char pad8[0x13c - 8];
  u32 vertex_format; // 0x13c
  char pad140[0x208 - 0x140];
};
struct MtlColourView;
void NuMtlSetShaderDesc(MtlColourView *mtl, MtlShaderDescBlob *src);
typedef struct numtl_s NUMTL;
extern "C" void NuMtlUpdatePS(NUMTL *material);

// The fields of a material OccluderSet::Init sets.
struct OccluderMtlView {
  u8 pad0[0x40];
  u32 alpha_mode : 4;
  u32 attribs4 : 8;
  u32 cull_mode : 2;
  u32 z_mode : 2;
  u32 attribs16 : 3;
  u32 alpha_write : 1;
  u32 attribs20 : 12;
  u8 pad44[0x2c0 - 0x44];
  u16 version; // 0x2c0
};

static inline void OccluderMtlUpdate(struct numtl_s *material) {
  NuMtlUpdatePS(material);
  ((OccluderMtlView *)material)->version++;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0072a940
void OccluderSet::Init(u32 max_occluders, VARIPTR *buffer, VARIPTR buffer_end) {
  capacity = max_occluders;
  count = 0;
  valid_count = 0;
  occluders = (PC_OCCLUDER_RECORD *)((buffer->addr + 15) & ~15);
  buffer->addr = (buffer->addr + 15) & ~15;
  buffer->addr += capacity * 0xa0;
  indices = (u32 *)((buffer->addr + 3) & ~3);
  buffer->addr = (buffer->addr + 3) & ~3;
  buffer->addr += capacity * sizeof(u32);
  if (g_unk029f3e60 == NULL) {
    g_unk029f3e60 = (struct numtl_s *)FUN_00727b60(1, 1, numtl_renderplane);
    g_unk029f3e64 = (struct numtl_s *)FUN_00727b60(0, 1, numtl_renderplane);
    g_unk029f3e68 = (struct numtl_s *)FUN_00727b60(0, 1, numtl_renderplane);
    g_unk029f3e6c = (struct numtl_s *)FUN_00727b60(1, 1, numtl_renderplane);
    OccluderShaderDesc desc2d;
    memset(&desc2d, 0, sizeof(desc2d));
    desc2d.flags = 0x1000;
    desc2d.diffuse_map_id = 0;
    desc2d.vertex_format |= 0x40001;
    NuMtlSetShaderDesc((MtlColourView *)g_unk029f3e64,
                       (MtlShaderDescBlob *)&desc2d);
    ((OccluderMtlView *)g_unk029f3e64)->z_mode = 0;
    ((OccluderMtlView *)g_unk029f3e64)->alpha_mode = 13;
    ((OccluderMtlView *)g_unk029f3e64)->alpha_write = 0;
    ((OccluderMtlView *)g_unk029f3e64)->cull_mode = 2;
    OccluderMtlUpdate(g_unk029f3e64);
    OccluderShaderDesc desc3d;
    memset(&desc3d, 0, sizeof(desc3d));
    desc3d.flags = 0x1000;
    desc3d.diffuse_map_id = 0;
    desc3d.vertex_format |= 1;
    NuMtlSetShaderDesc((MtlColourView *)g_unk029f3e60,
                       (MtlShaderDescBlob *)&desc3d);
    ((OccluderMtlView *)g_unk029f3e60)->z_mode = 0;
    ((OccluderMtlView *)g_unk029f3e60)->alpha_mode = 13;
    ((OccluderMtlView *)g_unk029f3e60)->alpha_write = 0;
    ((OccluderMtlView *)g_unk029f3e60)->cull_mode = 2;
    OccluderMtlUpdate(g_unk029f3e60);
    ((OccluderMtlView *)g_unk029f3e68)->z_mode = 1;
    ((OccluderMtlView *)g_unk029f3e68)->alpha_mode = 1;
    ((OccluderMtlView *)g_unk029f3e68)->cull_mode = 2;
    OccluderMtlUpdate(g_unk029f3e68);
    ((OccluderMtlView *)g_unk029f3e6c)->z_mode = 1;
    ((OccluderMtlView *)g_unk029f3e6c)->alpha_mode = 1;
    ((OccluderMtlView *)g_unk029f3e6c)->cull_mode = 2;
    OccluderMtlUpdate(g_unk029f3e6c);
  }
}

// FUNCTION: LEGOBATMAN 0x0072aec0
void OcclusionManagerEndFrame_0072aec0(void) {
  if (g_OcclusionManager.initialized && g_OcclusionManager.enabled) {
    OccluderSet *old_building = g_OcclusionManager.building_set;
    OccluderSet *s = g_OcclusionManager.current_set;
    g_OcclusionManager.building_set = s;
    g_OcclusionManager.current_set = old_building;
    s->count = 0;
    s->valid_count = 0;
    s->queries_prepared = false;
    g_OcclusionManager.occluded_count = 0;
    g_OcclusionManager.query_count = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0072af00
void Unk_0072af00(void) {
  if (g_OcclusionManager.initialized && g_OcclusionManager.enabled) {
    g_OcclusionManager.current_set->queries_prepared = false;
  }
}

// FUNCTION: LEGOBATMAN 0x0072af20
void Unk_0072af20(const NUVEC *a, const NUVEC *b, const NUVEC *c,
                  const NUVEC *d) {
  g_OcclusionManager.FUN_0072a240(a, b, c, d);
}

struct Unk_00729d50_wind {
  u8 pad0[0x50];
  f32 speed; // 0x50
  u8 pad54[0x6c - 0x54];
  f32 damping; // 0x6c
  f32 drag;    // 0x70
  f32 weight;  // 0x74
};
struct nuwind_s;
extern nuwind_s *g_unk00adf6cc;

struct Unk71f3f0View;
void FUN_0071f3f0(Unk71f3f0View *obj, f32 *out, f32 a, f32 b);
void FUN_0071f6b0(Unk71f3f0View *obj, f32 *out, f32 a, f32 b);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecInvMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);
void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);
struct NuAngVecUnk {
  i32 x, y, z;
};
void NuMtxSetRotateXYZUnk(numtx_s *m, NuAngVecUnk *a);

static __forceinline i32 Unk_00729d50_Ang(f32 turns) {
  return (i32)(turns * 10430.378f);
}

// STUB: LEGOBATMAN 0x00729d50
void FUN_00729d50(Unk_00704140_buf *buf, NUMTX *out, f32 dt) {
  Unk_00729d50_wind *wind = (Unk_00729d50_wind *)g_unk00adf6cc;
  f32 speed = !wind ? 0.0f : wind->speed;
  f32 time = speed * dt;
  nuvec_s windDir;
  FUN_0071f3f0((Unk71f3f0View *)g_unk00adf6cc, &windDir.x, buf->src->p170->m30,
               buf->src->p170->m32);

  for (u8 i = 0; i < buf->src->count; i++) {
    NUMTX *mtx = &out[i];
    NUMTX *bind = &buf->src->p170[i];
    Unk_00704140_item *item = &buf->items[i];
    if (buf->src->p16c[i].parent == 0xff) {
      *mtx = *bind;
      continue;
    }
    nuvec_s arm = {1.0f, 0.0f, 0.0f};
    nuvec_s torque = {0.0f, 0.0f, 0.0f};
    f32 damping = 0.0f;
    f32 drag = 0.0f;
    f32 stiffness = 0.0f;
    f32 weight = 0.0f;
    f32 strength = 0.0f;
    NUMTX *parent = &out[buf->src->p16c[i].parent];
    NuMtxMulVU0(mtx, bind, parent);

    nuvec_s offset;
    NuVecSub(&offset, (nuvec_s *)&parent->m30, (nuvec_s *)&bind->m30);
    arm.x *= NuVecMag(&offset);

    if (buf->src->p1f0->stiffness[i] > 0.0f) {
      nuvec_s gust;
      FUN_0071f6b0((Unk71f3f0View *)g_unk00adf6cc, &gust.x, mtx->m30, mtx->m32);
      strength = NuVecMag(&gust);
      NuVecInvMtxRotate(&gust, &gust, bind);
      NuVecInvMtxRotate(&gust, &gust, parent);
      NuVecCross(&torque, &arm, &gust);
    }

    nuvec_s local;
    NuVecInvMtxRotate(&local, &windDir, bind);
    NuVecInvMtxRotate(&local, &local, parent);
    nuvec_s push;
    NuVecCross(&push, &arm, &local);

    if (g_unk00adf6cc) {
      Unk_00729d50_wind *w = (Unk_00729d50_wind *)g_unk00adf6cc;
      damping = w->damping;
      drag = w->drag;
      stiffness = buf->src->p1f0->stiffness[i];
      weight = w->weight * mtx->m31 / 10.0f;
    }

    nuvec_s acc;
    acc.x = (strength * 0.1f - item->angle.x + push.x * weight) * damping -
            drag * item->velocity.x + torque.x * stiffness;
    acc.y = (strength * 0.1f - item->angle.y + push.y * weight) * damping -
            drag * item->velocity.y + torque.y * stiffness;
    acc.z = (strength * 0.1f - item->angle.z + push.z * weight) * damping -
            drag * item->velocity.z + torque.z * stiffness;

    item->velocity.x += acc.x * time;
    item->velocity.y += acc.y * time;
    item->velocity.z += acc.z * time;
    item->angle.x += item->velocity.x * time;
    item->angle.y += item->velocity.y * time;
    item->angle.z += item->velocity.z * time;

    NuAngVecUnk ang;
    ang.x = Unk_00729d50_Ang(item->angle.x / 6.2831855f);
    ang.y = Unk_00729d50_Ang(item->angle.y / 6.2831855f);
    ang.z = Unk_00729d50_Ang(item->angle.z / 6.2831855f);

    NUMTX rot;
    NuMtxSetRotateXYZUnk(&rot, &ang);
    NuMtxMulVU0(&rot, bind, &rot);
    NuMtxMulVU0(mtx, &rot, parent);
  }
}

// FUNCTION: LEGOBATMAN 0x0072a160
OcclusionManager::OcclusionManager() : initialized(false), enabled(true) {
  occluder_dot_threshold = 0.3f;
  building_set = 0;
  current_set = 0;
  occluder_screen_threshold = -1.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0072af40
void NuOcclusionManagerAddOccluderSphere(const NUVEC *center, f32 radius) {
  g_OcclusionManager.AddOccluder(center, radius);
}

// Lives in nuanim_gen.cpp under another type.
struct Unk0072ffc0Occlusion;
extern Unk0072ffc0Occlusion g_unk009a7330;

// FUNCTION: LEGOBATMAN 0x0072af60
void FUN_0072af60(const NUVEC *min, const NUVEC *max, const NUMTX *mtx) {
  ((OcclusionManager *)&g_unk009a7330)->AddOccluder(min, max, mtx);
}

struct InstSurfSlot;
struct ShadowSlotView {
  char pad0[6];
  char flag;
  char pad1[0x12e8 - 7];
  int value;
};
extern InstSurfSlots nuspecial_shadow_manager;
extern int g_ShadowDirty;

// FUNCTION: LEGOBATMAN 0x0072af80
void NuOcclusionManagerRenderZPass(void) {
  if (g_OcclusionManager.initialized && g_OcclusionManager.enabled) {
    g_OcclusionManager.current_set->RenderOccluders(true);
  }
}

// FUNCTION: LEGOBATMAN 0x0072afa0
void NuShadowSlotAdd(ShadowSlotView *slot, int value) {
  if (slot->flag) {
    nuspecial_shadow_manager.Add((InstSurfSlot *)slot);
    slot->value = value;
    g_ShadowDirty = 1;
  }
}

extern unsigned char g_dynamicLightsInit;
extern void Unk_006fceb0(void);

// FUNCTION: LEGOBATMAN 0x0072afd0
Cam00705500 *NuDynamicLightAlloc(void) {
  if (!g_dynamicLightsInit) {
    memset(g_dynamicLightUsed, 0, 20);
    g_dynamicLightsInit = 1;
  }
  int i = 0;
  do {
    if (!g_dynamicLightUsed[i]) {
      g_dynamicLightUsed[i] = 1;
      g_dynamicLights[i].Init();
      return &g_dynamicLights[i];
    }
    i++;
  } while (i != 20);
  Unk_006fceb0();
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00adf718
extern i32 g_unk00adf718;
// GLOBAL: LEGOBATMAN 0x009a782c
extern f32 g_unk009a782c;
// GLOBAL: LEGOBATMAN 0x009a7828
extern f32 g_unk009a7828;
// GLOBAL: LEGOBATMAN 0x00898390
extern NUMTX g_unk00898390;

struct Vec4Copy007287d0 {
  f32 x, y, z, w;
};
void FUN_007287d0(Vec4Copy007287d0 *dst, Vec4Copy007287d0 *src, i32 n);
void NuMtxGetPerspectiveD3D(NUMTX *mtx, f32 *fovy, f32 *aspect, f32 *znear,
                            f32 *zfar);
f32 NuVecDot(NUVEC *a, NUVEC *b);
void NuMtxSetTranslation(NUMTX *m, NUVEC *v);
void NuMtxSetFrustumBlend(NUMTX *m, f32 left, f32 right, f32 bottom, f32 top,
                          f32 znear, f32 zfar);

// Copied float by float, unlike NUVEC4.
struct __declspec(align(16)) ShadowVec4 {
  union {
    struct {
      f32 x, y, z, w;
    };
    NUVEC xyz;
  };
  ShadowVec4() {}
  ShadowVec4(f32 vx, f32 vy, f32 vz, f32 vw) {
    x = vx;
    y = vy;
    z = vz;
    w = vw;
  }
  ShadowVec4(const NUVEC &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    w = 1.0f;
  }
  void Set(f32 vx, f32 vy, f32 vz, f32 vw) {
    x = vx;
    y = vy;
    z = vz;
    w = vw;
  }
  ShadowVec4 &operator=(const ShadowVec4 &o) {
    x = o.x;
    y = o.y;
    z = o.z;
    w = o.w;
    return *this;
  }
  ShadowVec4 operator+(const ShadowVec4 &o) const {
    ShadowVec4 result;
    result.x = x + o.x;
    result.y = y + o.y;
    result.z = z + o.z;
    return result;
  }
  ShadowVec4 operator-(const ShadowVec4 &o) const {
    ShadowVec4 result;
    result.x = x - o.x;
    result.y = y - o.y;
    result.z = z - o.z;
    return result;
  }
};

struct Out00737320;
struct Src00737320;
struct Item00737320;
struct ShadowLightView { // Src00737320
  u8 pad00[0x20];
  NUVEC direction; // 0x20
  u8 pad2c[0x60 - 0x2c];
  NUMTX view;       // 0x60
  NUMTX projection; // 0xa0
};
struct ShadowSetView { // Item00737320
  NUMTX view;
  NUMTX projection; // 0x40
  u8 pad80[0xd0 - 0x80];
  f32 near_scale; // 0xd0
  u8 padd4[0xe0 - 0xd4];
  Vec4Copy007287d0 corners[8]; // 0xe0
  NUVEC box_min;               // 0x160
  f32 pad16c;
  NUVEC box_max; // 0x170
};
struct ShadowOutView { // Out00737320
  u8 pad00[0x10];
  NUMTX matrix; // 0x10
};

static inline ShadowVec4 ShadowVecMin(const ShadowVec4 &a,
                                      const ShadowVec4 &b) {
  return ShadowVec4(a.x < b.x ? a.x : b.x, a.y < b.y ? a.y : b.y,
                    a.z < b.z ? a.z : b.z, 1.0f);
}

static inline ShadowVec4 ShadowVecMax(const ShadowVec4 &a,
                                      const ShadowVec4 &b) {
  return ShadowVec4(a.x > b.x ? a.x : b.x, a.y > b.y ? a.y : b.y,
                    a.z > b.z ? a.z : b.z, 1.0f);
}

static inline NUMTX ShadowMtxMul(const NUMTX &a, const NUMTX &b) {
  NUMTX result;
  NuMtxMulH(&result, &a, &b);
  return result;
}

static inline NUMTX ShadowMtxInvH(const NUMTX &m) {
  NUMTX result;
  NuMtxInvH(&result, &m);
  return result;
}

static inline NUVEC ShadowVecTransformH(const NUVEC &v, const NUMTX &m) {
  NUVEC result;
  NuVecMtxTransformH(&result, (NUVEC *)&v, (NUMTX *)&m);
  return result;
}

static inline NUMTX ShadowMtxInv(const NUMTX &m) {
  NUMTX result;
  NuMtxInv((Unk707da0Mtx *)&result, (Unk707da0Mtx *)&m);
  return result;
}

static inline NUVEC ShadowVecNeg(NUVEC &v) {
  NUVEC result;
  NuVecNeg(&result, &v);
  return result;
}

static inline ShadowVec4 ShadowVecScale(const NUVEC &v, f64 s) {
  ShadowVec4 result;
  result.x = v.x * s;
  result.y = v.y * s;
  result.z = v.z * s;
  return result;
}

// Fits the shadow projection of one item to the light: a basis along the light
// that faces the camera, the bounds of the item's corners in it, and with
// g_unk00adf718 set the bounds of the scene box as well.
// FUNCTION: LEGOBATMAN 0x0072b170
void FUN_0072b170(Out00737320 *out_, Src00737320 *light_, Item00737320 *set_) {
  ShadowOutView *out = (ShadowOutView *)out_;
  ShadowLightView *light = (ShadowLightView *)light_;
  ShadowSetView *set = (ShadowSetView *)set_;
  NUMTX *projection = &light->projection;
  NUMTX combined = ShadowMtxMul(set->view, set->projection);
  NUMTX combined_inverse = ShadowMtxInvH(combined);
  NUMTX original_inverse = ShadowMtxInv(set->view);
  NUMTX captured_inverse = ShadowMtxInvH(light->view);
  NUMTX look;
  NUMTX basis;
  BuildLookMtx_00707cb0((Unk707da0Mtx *)&look, (NUVEC *)&original_inverse.m20,
                        (NUVEC *)&captured_inverse.m20, (Unk707da0Mtx *)&basis);
  ShadowVec4 corners[10];
  FUN_007287d0((Vec4Copy007287d0 *)corners, set->corners, 8);
  corners[8] = corners[0] + ShadowVecScale(light->direction, 200.0);
  corners[9] = corners[0] - ShadowVecScale(light->direction, 200.0);

  NUVEC minimum;
  minimum.x = 3.402823466e38f;
  minimum.y = 3.402823466e38f;
  minimum.z = 3.402823466e38f;
  NUVEC maximum;
  maximum.x = -3.402823466e38f;
  maximum.y = -3.402823466e38f;
  maximum.z = -3.402823466e38f;
  ShadowVec4 projected[10];
  for (i32 i = 0; i < 10; i++) {
    ShadowVec4 point = ShadowVecTransformH(corners[i].xyz, basis);
    projected[i] = point;
    minimum = ShadowVecMin(point, minimum).xyz;
    maximum = ShadowVecMax(point, maximum).xyz;
  }
  if (g_unk00adf718) {
    NUVEC &lo = set->box_min;
    NUVEC &hi = set->box_max;
    NUVEC box[8];
    box[0] = lo;
    box[1] = hi;
    box[2].x = lo.x;
    box[2].y = hi.y;
    box[2].z = hi.z;
    box[3].x = hi.x;
    box[3].y = lo.y;
    box[3].z = lo.z;
    box[4].x = lo.x;
    box[4].y = hi.y;
    box[4].z = lo.z;
    box[5].x = hi.x;
    box[5].y = lo.y;
    box[5].z = hi.z;
    box[6].x = lo.x;
    box[6].y = lo.y;
    box[6].z = hi.z;
    box[7].x = hi.x;
    box[7].y = hi.y;
    box[7].z = lo.z;
    NUVEC box_minimum;
    box_minimum.x = 3.402823466e38f;
    box_minimum.y = 3.402823466e38f;
    box_minimum.z = 3.402823466e38f;
    NUVEC box_maximum;
    box_maximum.x = -3.402823466e38f;
    box_maximum.y = -3.402823466e38f;
    box_maximum.z = -3.402823466e38f;
    for (i32 k = 0; k < 8; k++) {
      box[k] = ShadowVecTransformH(box[k], basis);
      box_minimum = ShadowVecMin(box_minimum, box[k]).xyz;
      box_maximum = ShadowVecMax(box_maximum, box[k]).xyz;
    }
    minimum = ShadowVecMax(box_minimum, minimum).xyz;
    maximum = ShadowVecMin(box_maximum, maximum).xyz;
    minimum.z = box_minimum.z;
    maximum.z = box_maximum.z;
  }

  f32 fovy;
  f32 aspect;
  f32 near_plane;
  f32 far_plane;
  NuMtxGetPerspectiveD3D(projection, &fovy, &aspect, &near_plane, &far_plane);
  far_plane = maximum.z - minimum.z;
  f32 dot =
      NuVecDot((NUVEC *)&captured_inverse.m20, (NUVEC *)&original_inverse.m20);
  u32 bits = *(u32 *)&dot & 0x7fffffff;
  f32 absolute = *(f32 *)&bits;
  f32 range = NuFsqrt(near_plane * far_plane) + near_plane;
  f32 distance = set->near_scale * range / (f32)(1.0f - absolute);
  NUVEC camera_position;
  camera_position.x = captured_inverse.m30;
  camera_position.y = captured_inverse.m31;
  camera_position.z = captured_inverse.m32;
  NUVEC position = ShadowVecTransformH(camera_position, basis);
  NUVEC shift;
  shift.x = position.x;
  f32 centre_y = (maximum.y + minimum.y) * 0.5;
  shift.y = centre_y;
  f32 centre_z = minimum.z - distance;
  shift.z = centre_z;
  NUVEC offset = ShadowVecNeg(shift);
  f32 xmin;
  f32 xmax;
  f32 ymin;
  f32 ymax;
  PostShadowProjectBounds((NUVEC4 *)projected, 10, &offset, distance, &xmin,
                          &xmax, &ymin, &ymax);
  NUMTX translation;
  NuMtxSetTranslation(&translation, &offset);
  f32 far_distance = maximum.z - minimum.z + distance;
  NUMTX frustum;
  NuMtxSetFrustumBlend(&frustum, xmin, xmax, ymin, ymax, distance,
                       far_distance);
  if (g_unk00adf718) {
    NUVEC centre;
    centre.x = (maximum.x + minimum.x) * 0.5;
    centre.y = centre_y;
    centre.z = centre_z;
    NUVEC centre_offset = ShadowVecNeg(centre);
    NuMtxSetTranslation(&translation, &centre_offset);
    f32 width = maximum.x - minimum.x;
    f32 height = maximum.y - minimum.y;
    NuMtxSetFrustumBlend(&frustum, -width * g_unk009a7828 * 0.5,
                         width * g_unk009a7828 * 0.5,
                         -height * g_unk009a782c * 0.5,
                         height * g_unk009a782c * 0.5, distance, far_distance);
  }
  out->matrix = ShadowMtxMul(
      ShadowMtxMul(ShadowMtxMul(basis, translation), frustum), g_unk00898390);
}
