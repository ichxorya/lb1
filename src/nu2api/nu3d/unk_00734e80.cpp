// nu2api/nu3d, file unknown: NuMotionFilterGen::initResources (RTTI vtable
// 0x89842c slot 1; Mac binds four shader parameters by name).

#include "../nu2api_types.h"
#include "../nucore/common.h"
#include "../nucore/nufile.h"
#include "../nucore/numem.h"
#include "../nucore/nuthread.h"
#include "../numath/nutrig_unk.h"
#include "../numath/nuvec4.h"
#include "../numath/nuvec4_state.h"
#include "nu3d_types.h"
#include "nucamera.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

struct NuFramebuffer;
struct NuProxyAttachment;

// 12-byte port entry; only the reference count is evidenced.

// Entries first.

// Mac NuDataPort<T>: {index, manager}; the Mac assert in unregister is
// compiled out here.
template <class T> class NuDataPort {
public:
  NuDataPort() : index(-1), manager(0) {}
  ~NuDataPort() {
    if (index >= 0)
      unregister();
  }
  NuDataPortEntry *unregister() {
    NuDataPortEntry *e = &manager->ports[index];
    e->refs += -1;
    return e;
  }
  void registerData(char const *name, T data, NuDataPortManager &mgr) {
    if (index >= 0)
      unregister();
    manager = &mgr;
    index = mgr.registerPort(name, data);
  }

  i32 index;                  // 0x00
  NuDataPortManager *manager; // 0x04
};

// GLOBAL: LEGOBATMAN 0x029f82f0
extern NuDataPortManager g_unk029f82f0; // the data port manager

struct NuMotionFilterGen {
  NuMotionFilterGen();
  virtual ~NuMotionFilterGen();
  virtual void initResources();
  virtual void destroyResources();

  bool enabled;                                    // 0x04
  NuDataPort<NuFramebuffer *> out_framebuffer;     // 0x08
  NuDataPort<NuProxyAttachment *> color_buffer;    // 0x10
  NuDataPort<NuProxyAttachment *> velocity_buffer; // 0x18
  NuDataPort<NuProxyAttachment *> depth_buffer;    // 0x20
  u8 pad28[0xb0 - 0x28];
  f32 fb0;
  f32 fb4;
  f32 fb8;
};

void NuVpSetPosition2(f32 x, f32 y);

extern i32 PS2_VCNTR_X;

extern i32 PS2_VREZ_W;

extern i32 PS2_REZ_W;

extern i32 PS2_VCNTR_Y;

static f32 NuFdiv(f32 a, f32 b) {
  if (a == 0.0f || b == 0.0f) {
    return 0.0f;
  }
  return a / b;
}

extern i32 PS2_VREZ_H;

extern i32 PS2_REZ_H;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007326e0
void NuVpSetPosition(f32 x, f32 y) {
  f32 pixel_height = (f32)PS2_REZ_H;
  f32 virtual_height = (f32)PS2_VREZ_H;
  f32 y_ratio = NuFdiv(pixel_height, virtual_height);
  f32 y_offset = (f32)((f64)y * 0.0625 - ((f32)PS2_VCNTR_Y - (PS2_REZ_H >> 1)));
  f32 new_y = NuFdiv(y_offset, y_ratio);
  f32 pixel_width = (f32)PS2_REZ_W;
  f32 virtual_width = (f32)PS2_VREZ_W;
  f32 x_ratio = NuFdiv(pixel_width, virtual_width);
  f32 x_offset = (f32)((f64)x * 0.0625 - ((f32)PS2_VCNTR_X - (PS2_REZ_W >> 1)));
  f32 new_x = NuFdiv(x_offset, x_ratio);
  NuVpSetPosition2(new_x, new_y);
}

void NuVpSetSize2(f32 width, f32 height);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00732840
void NuVpSetSize(f32 width, f32 height) {
  f32 new_height = (height * 0.0625) / ((f64)PS2_REZ_H / PS2_VREZ_H);
  f32 new_width = (width * 0.0625) / ((f64)PS2_REZ_W / PS2_VREZ_W);
  NuVpSetSize2(new_width, new_height);
}

void NuTexDestroy(int);

void FUN_0071ddc0(f32 *p, f32 r, u16 a, u16 b, u16 c, u16 d, int flag);

// FUNCTION: LEGOBATMAN 0x007328a0
void FUN_007328a0(f32 *p, f32 r, i32 a, u16 b, u16 c, u16 d) {
  FUN_0071ddc0(p, r, a, b, c, d, 0);
}

struct NuTexDim734bd0 {
  i32 width;
  i32 height;
  char pad8[0x10];
  i32 ref_count;
};

// GLOBAL: LEGOBATMAN 0x029f1884
extern NuTexDim734bd0 **g_unk029f1884;

static inline NuTexDim734bd0 *Unk_TexDim(i32 id) {
  return id <= 0 ? 0 : g_unk029f1884[id - 1];
}

void NuStrCat(char *dst, const char *src);
// The original passes end too; the callee reads only two arguments.
i32 NuTexRead(char *path, u32 *cursor, i32 end);
u32 NuTexUnk006e6880(u32 *offset, i32 unused, i32 tex_id, i32 w, i32 h,
                     i32 mode);

// FUNCTION: LEGOBATMAN 0x007328d0
i32 FUN_007328d0(i32 *obj, u32 idx, char *path, u32 *buf, i32 end) {
  if (obj != 0 && idx < 8) {
    if (obj[idx] >= 0)
      NuTexDestroy(obj[idx]);
    if (obj[idx + 8] >= 0)
      NuTexDestroy(obj[idx + 8]);
    i32 id = NuTexRead(path, buf, end);
    obj[idx] = id;
    if (id != 0) {
      obj[16] = NuTexUnk006e6880(buf, end, id, Unk_TexDim(id)->width,
                                 Unk_TexDim(id)->height, 1);
      NuStrCat(path, "tree");
      id = NuTexRead(path, buf, end);
      obj[idx + 8] = id;
      if (id != 0)
        obj[17] = NuTexUnk006e6880(buf, end, id, Unk_TexDim(id)->width,
                                   Unk_TexDim(id)->height, 1);
    } else {
      obj[idx] = -1;
    }
    return obj[idx];
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x007329e0
void FUN_007329e0(int *obj, int idx) {
  if (obj != 0) {
    if (obj[idx] > 0) {
      NuTexDestroy(obj[idx]);
      obj[idx] = -1;
      obj[0x10] = 0;
    }
    if (obj[0x11] != 0) {
      NuTexDestroy(obj[idx + 8]);
      obj[idx + 8] = -1;
      obj[0x11] = 0;
    }
  }
}

struct NUDISPLAY_LIST_VIEW;
extern "C" void NuDisplayListCreate(NUDISPLAY_LIST_VIEW *scene, u32 *buffer,
                                    u32 end, i32 item_count, i32 material_count,
                                    i32 unused5, i32 unused6, i32 sort_count,
                                    i32 unused8, i32 unused9);

// 16-byte display-list item.
struct DynItem732a40 {
  u8 type;
  u8 id;
  u8 *next; // 0x04
  u32 pad8[2];
};
// Display-list special material, saga NUDISPLAYLISTSPECIAL.
struct DynList732a40 {
  void *scene;     // 0x00
  i32 material_id; // 0x04
  u32 pad8;
  DynItem732a40 *mtl_item; // 0x0c
  u32 pad10[2];
  DynItem732a40 *dynamic_geometry; // 0x18
};

struct Unk6eaf10;
void FUN_006eaf10(Unk6eaf10 *o);

extern char g_unk029f441c[];
// GLOBAL: LEGOBATMAN 0x009a7264
extern i32 g_unk009a7264;
// GLOBAL: LEGOBATMAN 0x009a7268
extern i32 g_unk009a7268;
// GLOBAL: LEGOBATMAN 0x009a7830
extern char *g_unk009a7830;
// GLOBAL: LEGOBATMAN 0x029f4424
extern DynItem732a40 *g_unk029f4424;
// GLOBAL: LEGOBATMAN 0x029f4470
extern DynList732a40 **g_unk029f4470;
// GLOBAL: LEGOBATMAN 0x029f447c
extern i32 g_unk029f447c;
extern u32 g_unk029f4490;
extern i32 g_unk029f44ac;
// GLOBAL: LEGOBATMAN 0x029f44b4
extern u32 g_unk029f44b4;
// GLOBAL: LEGOBATMAN 0x029f44b8
extern u32 g_unk029f44b8;
// GLOBAL: LEGOBATMAN 0x029f44bc
extern u8 *g_unk029f44bc;
// GLOBAL: LEGOBATMAN 0x029f44c4
extern u32 g_unk029f44c4;
// GLOBAL: LEGOBATMAN 0x029f44c8
extern u32 g_unk029f44c8;
// GLOBAL: LEGOBATMAN 0x029f44cc
extern u8 *g_unk029f44cc;
// GLOBAL: LEGOBATMAN 0x029f44d8
extern Unk6eaf10 *g_unk029f44d8;
extern DynItem732a40 *g_unk029f44e0;
// GLOBAL: LEGOBATMAN 0x029f44e4
extern DynItem732a40 *g_unk029f44e4;
// Declared as PrimMtl** further down.
struct PrimMtl;
extern PrimMtl **g_unk029f44b0;

// from saga-pc nu2api/nu3d_includes.cpp (NuDisplayListCreateDynMtlList)
// STUB: LEGOBATMAN 0x00732a40
void FUN_00732a40(int buffer_ptr, int end) {
  u32 *buffer = (u32 *)buffer_ptr;
  i32 i;
  NuDisplayListCreate((NUDISPLAY_LIST_VIEW *)g_unk029f441c, buffer, end,
                      g_unk009a7264 * 128, 128, 0, 0, 128, 0, 0);
  i32 geometry = g_unk009a7268;
  i32 block = g_unk009a7264;
  g_unk029f447c = 0;
  *(char **)g_unk029f441c = g_unk009a7830;
  for (i = 0; i < 128; i += 4) {
    g_unk029f4470[i]->mtl_item = g_unk029f4424 + i * block;
    g_unk029f4470[i]->dynamic_geometry = g_unk029f4424 + i * block + geometry;
    g_unk029f4470[i]->scene = g_unk029f441c;
    g_unk029f4470[i]->material_id = i;
    g_unk029f4470[i + 1]->mtl_item = g_unk029f4424 + (i + 1) * block;
    g_unk029f4470[i + 1]->dynamic_geometry =
        g_unk029f4424 + (i + 1) * block + geometry;
    g_unk029f4470[i + 1]->scene = g_unk029f441c;
    g_unk029f4470[i + 1]->material_id = i + 1;
    g_unk029f4470[i + 2]->mtl_item = g_unk029f4424 + (i + 2) * block;
    g_unk029f4470[i + 2]->dynamic_geometry =
        g_unk029f4424 + (i + 2) * block + geometry;
    g_unk029f4470[i + 2]->scene = g_unk029f441c;
    g_unk029f4470[i + 2]->material_id = i + 2;
    g_unk029f4470[i + 3]->mtl_item = g_unk029f4424 + (i + 3) * block;
    g_unk029f4470[i + 3]->dynamic_geometry =
        g_unk029f4424 + (i + 3) * block + geometry;
    g_unk029f4470[i + 3]->scene = g_unk029f441c;
    g_unk029f4470[i + 3]->material_id = i + 3;
  }
  *buffer = (*buffer + 15) & ~15u;
  g_unk029f44ac = 0;
  g_unk029f44b0 = (PrimMtl **)*buffer;
  *buffer += 0x200;
  g_unk029f44b4 = 0;
  g_unk029f44b8 = *buffer;
  *buffer += 0x200;
  g_unk029f44bc = (u8 *)*buffer;
  *buffer += 0x80;
  g_unk029f44cc = (u8 *)*buffer;
  *buffer += 0x80;
  memset(g_unk029f44bc, 0, 0x80);
  memset(g_unk029f44cc, 0, 0x80);
  g_unk029f44c4 = (*buffer + 15) & ~15u;
  *buffer = ((*buffer + 15) & ~15u) + 0x4000;
  g_unk029f44c8 = *buffer;
  DynItem732a40 *first = g_unk029f44e0;
  first->type = 0x8d;
  first->next = 0;
  first->id = 1;
  g_unk029f44e4 = g_unk029f44e0;
  g_unk029f44d8 = (Unk6eaf10 *)((*buffer + 3) & ~3u);
  *buffer = ((*buffer + 3) & ~3u) + 0x24;
  FUN_006eaf10(g_unk029f44d8);
  g_unk029f4490 |= 0x10;
  g_unk029f44e4 = g_unk029f44e0;
}

struct Mtl732d50 {
  u8 pad0[0x10];
  u8 type; // 0x10
  u8 pad11[0x2f - 0x10];
};
struct Obj732d50 {
  u32 pad0;
  i32 id;              // 0x04
  Unk6eaf10 *o;        // 0x08
  char *mtl;           // 0x0c
  DynItem732a40 *head; // 0x10
  DynItem732a40 *tail; // 0x14
};
struct Scene732d50 {
  u8 pad0[0x54];
  Obj732d50 **objs;     // 0x54
  u8 *material_used[2]; // 0x58
  u8 pad60[0x74 - 0x60];
  u32 flags; // 0x74
};
struct Node732d50 {
  u32 a; // 0x00
  u32 pad4;
  Node732d50 *next; // 0x08
  u32 padc[2];
  u32 flags; // 0x14
  u32 pad18;
  Scene732d50 *scene; // 0x1c
  u16 count;          // 0x20
  u16 first;          // 0x22
};
struct DynScene732d50 {
  u32 a;                // 0x00
  DynItem732a40 *items; // 0x04
  u32 pad8[3];
  u32 flags; // 0x14
  u32 pad18;
  Scene732d50 *scene; // 0x1c
  u16 count;          // 0x20
  u16 first;          // 0x22
};
struct SceneList732d50 {
  i32 count;
  void **entries;
  u32 pad8;
  u32 padc;
  DynItem732a40 item; // 0x10
};

extern u32 **g_unk029f3d18;
extern volatile i32 g_unk00adf6fc;
// GLOBAL: LEGOBATMAN 0x029f4528
extern i32 g_unk029f4528;
// GLOBAL: LEGOBATMAN 0x029f452c
extern int g_unk029f452c;
// GLOBAL: LEGOBATMAN 0x029f4530
extern i32 g_unk029f4530;
extern void *g_unk029f4534[24];

// from saga-pc nu2api/nu3d_includes.cpp (NuDisplayListAddRenderScene)
// FUNCTION: LEGOBATMAN 0x00732d50
i32 NuDisplayListAddRenderScene(void) {
  i32 n = 0;
  void **list = NULL;
  *(u32 *)g_unk029f3d18 = (*(u32 *)g_unk029f3d18 + 15) & ~15u;
  u32 *cursor = (u32 *)g_unk029f3d18;
  if (g_unk00adf6fc == 0) {
    list = (void **)*cursor;
    *cursor += g_unk029f4528 * 4 + 4;
    for (Node732d50 *node = (Node732d50 *)g_unk029f452c; node != NULL;
         node = node->next) {
      if (node->scene != NULL && (node->scene->flags & 0x10) != 0) {
        if ((node->scene->flags & 2) != 0) {
          DynScene732d50 *out = (DynScene732d50 *)((*cursor + 3) & ~3u);
          *cursor = ((*cursor + 3) & ~3u) + 0x24;
          out->a = node->a;
          out->items = (DynItem732a40 *)*cursor;
          out->scene = node->scene;
          out->count = node->count;
          out->first = node->first;
          i32 v = 0;
          for (i32 k = 0; k < node->count; ++k) {
            Obj732d50 *obj = node->scene->objs[node->first + k];
            if (obj->tail != obj->head) {
              char *mtl = obj->mtl;
              if (*(u8 *)(mtl + 0x10) == 0x80) {
                out->items[v] = *(DynItem732a40 *)(mtl + 0x10);
              } else {
                out->items[v] = *(DynItem732a40 *)(mtl + 0x30);
              }
              ++v;
              out->items[v] = *obj->head;
              ++v;
              obj->tail->next = (u8 *)&out->items[v];
              obj->tail = obj->head;
              FUN_006eaf10(obj->o);
            }
          }
          out->items[v].id = 4;
          out->items[v].next = NULL;
          out->items[v].type = 0x84;
          ++v;
          *cursor += v * 16;
          list[n] = out;
          ++n;
          out->flags |= 2;
        }
      } else if ((node->flags & 2) == 0 &&
                 (node->scene == NULL || (node->scene->flags & 6) != 0)) {
        i32 visible = 0;
        for (i32 k = 0; k < node->count; ++k) {
          Obj732d50 *obj = node->scene->objs[node->first + k];
          u8 *used = node->scene->material_used[(node->scene->flags >> 15) & 1];
          if (((1 << (obj->id % 8)) & used[obj->id / 8]) != 0) {
            ++visible;
          }
        }
        if (visible > 0) {
          list[n] = node;
          ++n;
          node->flags |= 2;
        }
      }
    }
  }
  if (n == 0 && g_unk029f44e4 == g_unk029f44e0) {
    return -1;
  }
  g_unk029f4534[g_unk029f4530] = (void *)((*cursor + 3) & ~3u);
  *cursor = ((*cursor + 3) & ~3u) + 0x20;
  ((SceneList732d50 *)g_unk029f4534[g_unk029f4530])->count = n;
  ((SceneList732d50 *)g_unk029f4534[g_unk029f4530])->entries = list;
  ((SceneList732d50 *)g_unk029f4534[g_unk029f4530])->pad8 = 0;
  ((SceneList732d50 *)g_unk029f4534[g_unk029f4530])->padc = 0;
  DynItem732a40 *end = g_unk029f44e4;
  if (end != g_unk029f44e0) {
    end->type = 0x84;
    end->next = NULL;
    end->id = 4;
    ((SceneList732d50 *)g_unk029f4534[g_unk029f4530])->item = *g_unk029f44e0;
    FUN_006eaf10(g_unk029f44d8);
    g_unk029f44e4 = g_unk029f44e0;
  } else {
    DynItem732a40 *item =
        &((SceneList732d50 *)g_unk029f4534[g_unk029f4530])->item;
    item->type = 0x84;
    item->next = NULL;
    item->id = 4;
  }
  g_unk029f4530++;
  return g_unk029f4530 - 1;
}

// A filter's destructor: the four data ports of NuMotionFilterGen's layout,
// then the base vtable.
struct Obj734e20 {
  void *vtbl;
  i32 pad4;
  NuDataPort<NuFramebuffer *> out_framebuffer;
  NuDataPort<NuProxyAttachment *> color_buffer;
  NuDataPort<NuProxyAttachment *> velocity_buffer;
  NuDataPort<NuProxyAttachment *> depth_buffer;
  void Release();
};

extern void *DAT_0089766c;

struct DrawBucket007330f0 {
  i32 n0;
  void **l0;
  i32 n1;
  void **l1;
};
extern i32 g_unk029f45f4;
extern DrawBucket007330f0 *g_unk029f4594[];
void NuDisplayListDrawItems(void *items);

// FUNCTION: LEGOBATMAN 0x007330f0
void DrawBucketFlush_007330f0(i32 idx, u8 flag) {
  NuThreadCriticalSectionBegin(g_unk029f45f4);
  DrawBucket007330f0 **slot = &g_unk029f4594[idx];
  i32 n;
  void **list;
  if (flag) {
    n = (*&g_unk029f4594[idx])->n1;
    list = (*&g_unk029f4594[idx])->l1;
  } else {
    n = (*&g_unk029f4594[idx])->n0;
    list = (*&g_unk029f4594[idx])->l0;
  }
  i32 i = 0;
  if (n != 0) {
    do {
      NuDisplayListDrawItems(((void **)list[i])[1]);
      i++;
    } while (i != n);
  }
  if (!flag) {
    NuDisplayListDrawItems((char *)*&g_unk029f4594[idx] + 0x10);
  }
  NuThreadCriticalSectionEnd(g_unk029f45f4);
}

struct Pool00734d00 {
  char items[0x2d00];
  char bits[0x20];
  i32 next;
  void *Alloc();
};

struct Unk734c60Entry {
  i32 a, b, count;
};

struct Unk734c60Table {
  i32 FUN_007022b0(const char *name, i32 value);
};

struct Unk734c60Holder {
  i32 idx;
  Unk734c60Entry *entries;
  void Set(const char *name, i32 value, Unk734c60Table *table);
  void Set2(const char *name, i32 value, Unk734c60Table *table);
  void Release();
  void Release2();
};

struct Unk007213d0Entry {
  char pad0[8];
  u32 *idx;
};

struct Unk007213d0 {
  char pad0[8];
  char *verts;
  i32 padc;
  i32 count;
  Unk007213d0Entry *entries;
  u16 *counts;
  char pad1c[0x14];
  u8 *tab[2];
  char pad38[0x30];
  f32 *vals;
  char pad6c[8];
  u32 flags;
};

struct Unk722300Tex {
  char pad0[0xf8];
  u8 f8;
  u8 f9;
  u8 fa;
};
struct Unk722300Flag {
  char pad0[1];
  u8 vis;
};
struct Unk722300Item {
  char pad0[4];
  i32 idx;
  char pad8[4];
  Unk722300Flag *flag;
};
struct Unk722300 {
  char pad0[0x4c];
  i32 count;
  Unk722300Tex **table;
  Unk722300Item **items;
  u8 *buf[2];
  char pad60[0x74 - 0x60];
  u32 flags;
};

extern void FUN_006f1c80(void *a, void *b, f32 v);
extern void Unk_0058fc70(i32 id);
extern i32 g_unk029f557c;
extern i32 g_unk009d10c4;

// Stand-in for 0x007213d0 (lives in nulgt_unk.cpp): gives FUN_00733f50 its
// register convention.
static void FUN_007213d0(Unk007213d0 *self) {
  if (self->vals == NULL) {
    return;
  }
  u8 *p = self->tab[(self->flags >> 15) & 1];
  u16 *cnt = self->counts;
  i32 groups = (self->count + 15) / 16;
  i32 i = 0;
  for (i32 g = 0; g < groups; g++, p += 4) {
    if (*(i32 *)p == 0) {
      i += 16;
      continue;
    }
    for (i32 k = 0; k < 4; k++) {
      u8 b = p[k];
      for (i32 sh = 0; sh < 8; sh += 2) {
        f32 v = self->vals[i];
        if ((b >> sh) & 3) {
          for (i32 s = 0; s < cnt[i]; s++) {
            char *q = self->verts + self->entries[i].idx[s] * 16;
            FUN_006f1c80(q - 0x10, q, v);
          }
        }
        i++;
        if (i >= self->count) {
          return;
        }
      }
    }
  }
}

// Stand-in for 0x00721520 (lives in nulgt_unk.cpp): gives FUN_00733f50 its
// register convention.
static void FUN_00721520(Unk007213d0 *self) {
  Unk007213d0 *s = self;
  Unk_0058fc70(g_unk029f557c);
  u16 *cnt = s->counts;
  u8 *prev = s->tab[(~(s->flags >> 15)) & 1];
  u8 *p = s->tab[(s->flags >> 15) & 1];
  i32 groups = (s->count + 15) / 16;
  i32 i = 0;
  for (i32 g = 0; g < groups; g++, p += 4, prev += 4) {
    if (*(i32 *)p == *(i32 *)prev) {
      i += 16;
      continue;
    }
    for (i32 k = 0; k < 4; k++) {
      u32 b = p[k];
      for (i32 sh = 0; sh < 8; sh += 2) {
        u32 m = (b >> sh) & 3;
        switch (m) {
        case 0:
          for (i32 n = 0; n < cnt[i]; n++) {
            char *q = s->verts + s->entries[i].idx[n] * 16;
            q[1] = 0;
            q[-0xf] = 0;
          }
          break;
        case 1:
          for (i32 n = 0; n < cnt[i]; n++) {
            char *q = s->verts + s->entries[i].idx[n] * 16;
            q[1] = 3;
            q[-0xf] = 3;
          }
          break;
        default:
          for (i32 n = 0; n < cnt[i]; n++) {
            char *q = s->verts + s->entries[i].idx[n] * 16;
            q[1] = 3;
            q[-0xf] = 3;
          }
          break;
        }
        i++;
        if (i >= s->count) {
          return;
        }
      }
    }
  }
}

// Stand-in for 0x00722300 (lives in nulgt_unk.cpp): gives FUN_00733f50 its
// register convention.
static void FUN_00722300(Unk722300 *s) {
  i32 e = 0;
  if (s == 0 || s->table == 0 || *(i32 *)s->table == 0) {
    return;
  }
  u8 *cur = s->buf[(s->flags >> 15) & 1];
  u8 *prev = s->buf[(~(s->flags >> 15)) & 1];
  i32 n = (u32)(s->count + 7) >> 3;
  for (i32 k = 0; k < n; k++, cur++, prev++) {
    u32 c = *cur;
    if (c == *prev) {
      e += 8;
      continue;
    }
    for (i32 b = 0; b < 8; b++) {
      Unk722300Item *it = s->items[e];
      Unk722300Tex *t = s->table[it->idx];
      u32 set = (c >> b) & 1;
      u32 ok;
      if (t == 0) {
        ok = set;
      } else if (set == 0) {
        ok = 0;
      } else if (g_unk009d10c4 != 1) {
        ok = t->f8 != 0xff;
      } else {
        ok = t->f8 != 0xff && (u32)(t->fa + t->f9 + t->f8) != 0;
      }
      it->flag->vis = ok ? 0 : 1;
      e++;
      if (e >= s->count) {
        return;
      }
    }
  }
}

void FUN_007200b0(void);
void Unk_006f1af0(void);
void FUN_00722430(void);
extern volatile i32 g_unk00adf6fc;
extern i32 g_unk029f4018;
// GLOBAL: LEGOBATMAN 0x029f401c
extern Unk007213d0 *g_unk029f401c[];
// GLOBAL: LEGOBATMAN 0x029f441c
extern char g_unk029f441c[];
// GLOBAL: LEGOBATMAN 0x029f4534
extern void *g_unk029f4534[24];

struct numtl_s;
extern "C" void NuMtlUpdatePS(numtl_s *material);
void NuMemSet128(void *dst, u8 value, i32 count);
void NuDisplaySceneAddPS(struct NuDisplayScene *scene);
i32 Unk006f1b70(struct Unk006f1b70Obj *a, struct Unk006f1b70Obj *b, u32 *cursor,
                u32 limit);
// GLOBAL: LEGOBATMAN 0x029f4640
extern i32 g_unk029f4640;
// GLOBAL: LEGOBATMAN 0x029f45f8
extern int g_unk029f45f8;

// The display scene and its parts (saga NUDISPLAY_LIST).
struct Item733170 { // size 0x10
  u8 type;          // 0x00
  u8 id;            // 0x01
  u8 pad2[2];
  void *next; // 0x04
  u32 pad8[2];
};
struct Scene733170;
struct State733170 {
  u8 pad0[0x24];
};
struct List733170 {     // size 0x44
  Scene733170 *scene;   // 0x00
  i32 material_id;      // 0x04
  State733170 *state;   // 0x08
  Item733170 *mtl_item; // 0x0c
  Item733170 *first;    // 0x10
  Item733170 *mtl_last; // 0x14
  Item733170 *dynamic;  // 0x18
  u32 pad1c[3];
  Item733170 *scene_first[2]; // 0x28
  Item733170 *scene_next;     // 0x30
  i32 scene_buffer;           // 0x34
  i32 scene_item_count;       // 0x38
  u32 pad3c[2];
};
struct Mtl733170 { // size 0x2c4
  u8 pad0[0x3c];
  List733170 *display_list; // 0x3c
  u8 pad40[0x2c0 - 0x40];
  u16 version; // 0x2c0
  u16 pad2c2;
};
struct SortPri733170 { // size 0x24
  i32 sort_pri;        // 0x00
  Item733170 *items;   // 0x04
  SortPri733170 *next; // 0x08
  u32 padc;
  SortPri733170 *self; // 0x10
  u32 pad14[2];
  Scene733170 *scene; // 0x1c
  u32 pad20;
};
struct Anim733170 { // size 0x10
  Scene733170 *scene;
  u32 pad4[2];
  i32 next;
};
struct Unk78_733170 {
  u8 pad0[0x12c];
  u32 addr12c;
};
struct Scene733170 { // size 0x90
  u32 pad0;
  i32 item_count;    // 0x04
  Item733170 *items; // 0x08
  u32 padc;
  i32 clip_count; // 0x10
  u32 pad14[7];
  void *clip_used[2]; // 0x30
  u32 pad38[5];
  u32 material_count;          // 0x4c
  Mtl733170 **materials;       // 0x50
  List733170 **material_lists; // 0x54
  void *material_used[2];      // 0x58
  i32 sort_count;              // 0x60
  SortPri733170 *sort_pris;    // 0x64
  u32 pad68[3];                // 0x68
  u32 render_flags;            // 0x74
  Unk78_733170 *p78;           // 0x78
  u32 pad7c;                   // 0x7c
  void *local_state;           // 0x80
  u32 pad84[2];                // 0x84
  Anim733170 *material_anims;  // 0x8c
};

// The scene registry: the count at 0x029f4018, the scenes right after it.
struct SceneList733170 {
  i32 count;
  Scene733170 *scenes[1];
};

#define ALIGN_UP(a, n) (((a) + ((n) - 1)) & ~((n) - 1))

// Stand-in for 0x0071f990 (lives in ../nulgt_unk.cpp): gives
// NuDisplaySceneClone its register convention (scene in esi).
static void ResetSceneBeforeFramePC(Scene733170 *scene, i32 force) {
  i32 blocks;
  u32 i;
  if (force == 0 && (scene->render_flags & 6) == 0) {
    return;
  }
  if (scene->material_count != 0) {
    NuMemSet128(scene->material_used[(scene->render_flags >> 15) & 1], 0,
                (static_cast<i32>((scene->material_count + 7) >> 3) >> 4) + 1);
  }
  if (scene->clip_count != 0) {
    blocks = (((static_cast<i32>(scene->clip_count) + 7) / 8) * 2) / 16 + 1;
    NuMemSet128(scene->clip_used[(scene->render_flags >> 15) & 1], 0, blocks);
    if (force != 0) {
      NuMemSet128(scene->clip_used[((scene->render_flags >> 15) ^ 1) & 1], 255,
                  blocks);
    }
  }
  for (i = 0; i < scene->material_count; ++i) {
    List733170 *list = scene->material_lists[i];
    list->mtl_last = list->first;
    if (force != 0) {
      list->scene_buffer = 0;
    } else {
      list->scene_buffer = list->scene_buffer == 0;
    }
    list->scene_next = list->scene_first[list->scene_buffer];
    FUN_006eaf10((Unk6eaf10 *)list->state);
  }
  scene->render_flags &= ~14u;
}

// The inlined copy of DisplayInsertSortPC (0x0071fce0).
static __forceinline void InsertSort733170(SortPri733170 *node) {
  SortPri733170 *prev = NULL;
  SortPri733170 *cur = (SortPri733170 *)g_unk029f452c;

  if (cur == NULL) {
    g_unk029f452c = (int)node;
    node->next = NULL;
  } else {
    do {
      if (cur->sort_pri >= node->sort_pri) {
        break;
      }
      prev = cur;
      cur = cur->next;
    } while (cur != NULL);
    if (prev == NULL) {
      node->next = (SortPri733170 *)g_unk029f452c;
      g_unk029f452c = (int)node;
    } else {
      node->next = cur;
      prev->next = node;
    }
  }
  g_unk029f4528++;
}

// from saga-pc nu2api/nu3d_includes.cpp (NuDisplaySceneClone)
// STUB: LEGOBATMAN 0x00733170
Scene733170 *NuDisplaySceneClone(Scene733170 *source, VARIPTR *buffer,
                                 VARIPTR buffer_end) {
  u32 original;
  Scene733170 *scene;
  List733170 *first_list;
  State733170 *states;
  Item733170 *heads;
  Mtl733170 *materials;
  i32 i;
  i32 j;
  i32 clip_bytes;
  i32 material_bytes;

  NuThreadCriticalSectionBegin(g_unk029f45f4);
  original = buffer->addr;
  scene = (Scene733170 *)ALIGN_UP(buffer->addr, 4);
  buffer->addr = ALIGN_UP(buffer->addr, 4) + sizeof(*scene);
  if (buffer->addr > buffer_end.addr) {
    buffer->addr = original;
    NuThreadCriticalSectionEnd(g_unk029f45f4);
    return NULL;
  }
  *scene = *source;
  scene->items = (Item733170 *)ALIGN_UP(buffer->addr, 4);
  buffer->addr = ALIGN_UP(buffer->addr, 4);
  buffer->addr += source->item_count * sizeof(Item733170);
  clip_bytes = (((source->clip_count + 7) / 8) * 2 / 16 + 1) * 16;
  scene->clip_used[0] = (void *)ALIGN_UP(buffer->addr, 16);
  buffer->addr = ALIGN_UP(buffer->addr, 16) + clip_bytes;
  scene->clip_used[1] = (void *)ALIGN_UP(buffer->addr, 16);
  buffer->addr = ALIGN_UP(buffer->addr, 16) + clip_bytes;
  material_bytes = (((i32)((source->material_count + 7) >> 3) >> 4) + 1) * 16;
  scene->material_used[0] = (void *)ALIGN_UP(buffer->addr, 16);
  buffer->addr = ALIGN_UP(buffer->addr, 16) + material_bytes;
  scene->material_used[1] = (void *)ALIGN_UP(buffer->addr, 16);
  buffer->addr = ALIGN_UP(buffer->addr, 16) + material_bytes;
  first_list = (List733170 *)ALIGN_UP(buffer->addr, 4);
  buffer->addr = ALIGN_UP(buffer->addr, 4);
  buffer->addr += source->material_count * sizeof(*first_list);
  scene->material_lists = (List733170 **)ALIGN_UP(buffer->addr, 4);
  buffer->addr = ALIGN_UP(buffer->addr, 4);
  buffer->addr += source->material_count * sizeof(*scene->material_lists);
  states = (State733170 *)ALIGN_UP(buffer->addr, 4);
  buffer->addr = ALIGN_UP(buffer->addr, 4);
  buffer->addr += source->material_count * sizeof(*states);
  heads = (Item733170 *)ALIGN_UP(buffer->addr, 4);
  buffer->addr = ALIGN_UP(buffer->addr, 4);
  buffer->addr += source->material_count * sizeof(*heads);
  materials = (Mtl733170 *)ALIGN_UP(buffer->addr, 4);
  buffer->addr = ALIGN_UP(buffer->addr, 4);
  buffer->addr += source->material_count * sizeof(*materials);
  scene->materials = (Mtl733170 **)ALIGN_UP(buffer->addr, 4);
  buffer->addr = ALIGN_UP(buffer->addr, 4);
  buffer->addr += source->material_count * sizeof(*scene->materials);
  if (source->material_anims != NULL) {
    scene->material_anims = (Anim733170 *)ALIGN_UP(buffer->addr, 4);
  }
  buffer->addr = ALIGN_UP(buffer->addr, 4) + sizeof(Anim733170);
  scene->local_state = (void *)ALIGN_UP(buffer->addr, 4);
  buffer->addr = ALIGN_UP(buffer->addr, 4) + 0x29c;
  if (buffer->addr > buffer_end.addr) {
    goto fail;
  }
  memcpy(scene->items, source->items, source->item_count * sizeof(Item733170));
  scene->sort_pris = (SortPri733170 *)ALIGN_UP(buffer->addr, 4);
  buffer->addr = ALIGN_UP(buffer->addr, 4);
  buffer->addr += source->sort_count * sizeof(SortPri733170);
  memset(scene->clip_used[0], 0, clip_bytes);
  memset(scene->clip_used[1], 0, clip_bytes);
  memset(scene->material_used[0], 0, material_bytes);
  memset(scene->material_used[1], 0, material_bytes);
  memset(states, 0, source->material_count * sizeof(*states));
  memset(heads, 0, source->material_count * sizeof(*heads));
  for (i = 0; i < (i32)source->material_count; ++i) {
    scene->material_lists[i] = &first_list[i];
    *scene->material_lists[i] = *source->material_lists[i];
    scene->material_lists[i]->scene = scene;
    scene->material_lists[i]->state = &states[i];
    scene->material_lists[i]->mtl_item =
        scene->items + (source->material_lists[i]->mtl_item - source->items);
    scene->material_lists[i]->dynamic =
        scene->items + (source->material_lists[i]->dynamic - source->items);
    scene->material_lists[i]->first = &heads[i];
    scene->material_lists[i]->mtl_last = scene->material_lists[i]->first;
    scene->material_lists[i]->scene_first[0] =
        (Item733170 *)ALIGN_UP(buffer->addr, 16);
    buffer->addr = ALIGN_UP(buffer->addr, 16);
    buffer->addr +=
        source->material_lists[i]->scene_item_count * sizeof(Item733170);
    scene->material_lists[i]->scene_first[1] =
        (Item733170 *)ALIGN_UP(buffer->addr, 16);
    buffer->addr = ALIGN_UP(buffer->addr, 16);
    buffer->addr +=
        source->material_lists[i]->scene_item_count * sizeof(Item733170);
    {
      Item733170 *head = scene->material_lists[i]->first;
      head->type = 0x8d;
      head->next = NULL;
      head->id = 1;
    }
  }
  for (i = 0; i < (i32)source->material_count; ++i) {
    scene->materials[i] = &materials[i];
    *scene->materials[i] = *source->materials[i];
    scene->materials[i]->display_list =
        &first_list[source->materials[i]->display_list -
                    source->material_lists[0]];
    {
      Mtl733170 *material = scene->materials[i];
      NuMtlUpdatePS((numtl_s *)material);
      ++material->version;
    }
  }
  memcpy(scene->sort_pris, source->sort_pris,
         source->sort_count * sizeof(SortPri733170));
  for (i = 0; i < source->sort_count; ++i) {
    scene->sort_pris[i].items =
        scene->items + (source->sort_pris[i].items - source->items);
    scene->sort_pris[i].scene = scene;
    scene->sort_pris[i].self = &scene->sort_pris[i];
  }
  for (i = 0; i < source->item_count; ++i) {
    switch (scene->items[i].type) {
    case 0x80: {
      void *next = source->items[i].next;
      for (j = 0; j < (i32)source->material_count; ++j) {
        if (next == source->materials[j]) {
          scene->items[i].next = scene->materials[j];
          break;
        }
      }
      break;
    }
    case 0x85:
      scene->items[i].next =
          scene->items + ((Item733170 *)source->items[i].next - source->items);
      break;
    }
  }
  if (scene->material_anims != NULL) {
    *scene->material_anims = *source->material_anims;
    scene->material_anims->scene = scene;
    scene->material_anims->next = g_unk029f45f8;
    g_unk029f45f8 = (int)scene->material_anims;
  }
  memset(scene->local_state, 0, 0x29c);
  if (!Unk006f1b70((Unk006f1b70Obj *)source, (Unk006f1b70Obj *)scene,
                   &buffer->addr, buffer_end.addr)) {
    goto fail;
  }
  {
    SceneList733170 *list = (SceneList733170 *)&g_unk029f4018;
    list->scenes[list->count] = scene;
    list->count++;
  }
  ResetSceneBeforeFramePC(scene, 1);
  for (i = 0; i < scene->sort_count; ++i) {
    scene->sort_pris[i].sort_pri &= 0x1ffff;
    if (g_unk029f4640 != 0) {
      scene->sort_pris[i].sort_pri += g_unk029f4640 << 17;
    }
    InsertSort733170(&scene->sort_pris[i]);
  }
  scene->render_flags = (scene->render_flags & ~0x10u) | 0x2000;
  {
    i32 bytes = (source->clip_count + 7) / 8;
    source->p78->addr12c = ALIGN_UP(buffer->addr, 128);
    buffer->addr = ALIGN_UP(buffer->addr, 128) + bytes;
  }
  NuDisplaySceneAddPS((NuDisplayScene *)scene);
  NuThreadCriticalSectionEnd(g_unk029f45f4);
  if (buffer->addr > buffer_end.addr) {
    buffer->addr = original;
    return NULL;
  }
  return scene;

fail:
  buffer->addr = original;
  NuThreadCriticalSectionEnd(g_unk029f45f4);
  return NULL;
}

#undef ALIGN_UP

// Display scene as the clip walkers see it (saga NUDISPLAY_LIST).
struct ClipObjects7338b0 {
  i32 material_count;
  i32 *material_ids;
  i32 pad8;
};
struct ClipScene7338b0 {
  u32 pad0[3];
  f32 *fade_ranges;                // 0x0c
  i32 clip_count;                  // 0x10
  ClipObjects7338b0 *clip_objects; // 0x14
  u32 pad18[4];
  f32 *fade_levels;     // 0x28
  f32 *far_clip_ranges; // 0x2c
  u8 *clip_used[2];     // 0x30
  u32 pad38[3];
  NUVEC4 *clip_bounds;  // 0x44
  i8 *visibility_flags; // 0x48
  u32 pad4c[3];
  u8 *material_used[2]; // 0x58
  u32 pad60[2];
  f32 *alpha_values; // 0x68
  u32 pad6c[2];
  u32 render_flags; // 0x74
  struct {
    u8 pad[0x12c];
    u8 *bits12c;
  } *p78; // 0x78
};
struct ClipVisibility7338b0 {
  u32 pad0[6];
  void *portal_marker; // 0x18
  u8 *portal_bits;     // 0x1c
  u32 pad20;
  u8 *instance_tree_bits; // 0x24
};

extern u32 **g_unk029f3d18;
// GLOBAL: LEGOBATMAN 0x009a7214
extern i32 PCPortalsEnabled;
extern f32 g_unk029f3d50;
extern f32 g_unk029f3d54;
extern f32 g_unk029f3d58;
i32 FUN_00716bc0(NUVEC4 *min, NUVEC4 *max, f32 far_clip);
f32 DisplaySceneDistanceFadePC(f32 distance, f32 start, f32 end);
struct Unk0072bd40Obj;
void FUN_0072bd40(Unk0072bd40Obj *obj);

// Stand-in register convention: `scene` in esi.
// from saga-pc nu2api/nu3d_includes.cpp (DisplayClipFallbackPC)
// STUB: LEGOBATMAN 0x007338b0
static void FUN_007338b0(ClipScene7338b0 *scene,
                         ClipVisibility7338b0 *visibility) {
  i32 instance_index = 0;
  i32 fade_mask = 0;
  i32 clip_index;
  scene->alpha_values = NULL;
  if (scene->fade_ranges != NULL) {
    *(u32 *)g_unk029f3d18 = (*(u32 *)g_unk029f3d18 + 15) & ~15u;
    u32 *cursor = (u32 *)g_unk029f3d18;
    scene->alpha_values = (f32 *)((*cursor + 3) & ~3u);
    *cursor = (*cursor + 3) & ~3u;
    *cursor += scene->clip_count * sizeof(f32);
    fade_mask = 0x40;
  }
  memset(scene->p78->bits12c, 0, (scene->clip_count + 7) / 8);
  for (clip_index = 0; clip_index < scene->clip_count;
       ++clip_index, ++instance_index) {
    i32 visible = 1;
    i32 flags;
    if (visibility != NULL && visibility->instance_tree_bits != NULL) {
      visible = (visibility->instance_tree_bits[instance_index >> 3] >>
                 (instance_index % 8)) &
                1;
    }
    flags = scene->visibility_flags[instance_index];
    if (visibility->portal_marker != NULL && PCPortalsEnabled != 0) {
      if ((flags & 8) != 0) {
        visible = 1;
      } else {
        visible = (visibility->portal_bits[instance_index >> 3] >>
                   (instance_index & 7)) &
                  1;
      }
    }
    if (visible == 1 && (flags & 1) != 0) {
      __declspec(align(16)) NUVEC4 delta;
      delta.x = g_unk029f3d50 - scene->clip_bounds[instance_index * 2].x;
      delta.y = g_unk029f3d54 - scene->clip_bounds[instance_index * 2].y;
      delta.z = g_unk029f3d58 - scene->clip_bounds[instance_index * 2].z;
      f32 distance =
          (delta.x * delta.x + delta.y * delta.y) + delta.z * delta.z;
      if (scene->fade_levels[clip_index] != 0.0f) {
        while (distance < scene->fade_levels[clip_index]) {
          ++clip_index;
        }
      }
      scene->p78->bits12c[(u32)clip_index >> 3] |=
          (u8)(1 << ((u32)clip_index % 8));
      f32 far_clip = scene->far_clip_ranges[clip_index];
      i32 fades = flags & fade_mask;
      if (fades != 0 && scene->fade_ranges[instance_index * 2 + 1] >
                            scene->fade_ranges[instance_index * 2]) {
        far_clip = scene->fade_ranges[instance_index * 2 + 1];
      }
      i32 result =
          FUN_00716bc0(&scene->clip_bounds[instance_index * 2],
                       &scene->clip_bounds[instance_index * 2 + 1], far_clip);
      if (result != 0) {
        if (scene->alpha_values != NULL) {
          scene->alpha_values[clip_index] = 1.0f;
          if (fades != 0) {
            scene->alpha_values[clip_index] = DisplaySceneDistanceFadePC(
                distance, scene->fade_ranges[instance_index * 2],
                scene->fade_ranges[instance_index * 2 + 1]);
          }
        }
        for (i32 material = 0;
             material < scene->clip_objects[clip_index].material_count;
             ++material) {
          u32 index =
              (u32)scene->clip_objects[clip_index].material_ids[material];
          scene->material_used[(scene->render_flags >> 15) & 1][index >> 3] |=
              (u8)(1u << (index & 7));
        }
        scene->clip_used[(scene->render_flags >> 15) & 1][clip_index >> 2] |=
            (u8)(result << ((clip_index & 3) * 2));
      }
    } else {
      scene->p78->bits12c[(u32)clip_index >> 3] |=
          (u8)(1 << ((u32)clip_index % 8));
    }
    while (scene->fade_levels[clip_index] != 0.0f) {
      ++clip_index;
    }
  }
  FUN_0072bd40((Unk0072bd40Obj *)scene);
}

void Unk_InlineUser_007338b0(ClipScene7338b0 *scene,
                             ClipVisibility7338b0 *visibility) {
  FUN_007338b0(scene, visibility);
}

// Stand-in for 0x007055c0 (lives in unk_007040c0.cpp): a reduced body, shows
// FUN_00733bf0 that the call writes no global, so the set stays in ebx.
namespace {
class Frustum00733bf0 {
public:
  f32 planes[24];
  __declspec(noinline) bool TestBox(const NUVEC *minimum, const NUVEC *maximum,
                                    i32 group_index) {
    const f32 *p = &planes[group_index * 4];
    return p[0] * minimum->x + p[1] * minimum->y + p[2] * maximum->z + p[3] >
           0.0f;
  }
};
} // namespace
struct DynLight738df0;
extern DynLight738df0 *nuspecial_shadow_manager;

static __forceinline bool TestBounds00733bf0(Frustum00733bf0 *set,
                                             const NUVEC4 *bounds,
                                             const NUVEC4 *half, i32 group) {
  __declspec(align(16)) NUVEC extent;
  extent.x = half->x;
  extent.y = half->y;
  extent.z = half->z;
  __declspec(align(16)) NUVEC4 centre;
  centre.x = bounds[0].x;
  centre.y = bounds[0].y;
  centre.z = bounds[0].z;
  __declspec(align(16)) NUVEC maximum;
  __declspec(align(16)) NUVEC minimum;
  minimum.x = centre.x - extent.x;
  minimum.y = centre.y - extent.y;
  minimum.z = centre.z - extent.z;
  maximum.x = centre.x + extent.x;
  maximum.y = centre.y + extent.y;
  maximum.z = centre.z + extent.z;
  return set->TestBox(&minimum, &maximum, group);
}

// Stand-in register convention: `scene` in esi.
// from saga-pc nu2api/nu3d_includes.cpp (DisplayClipMaterialsPC)
// FUNCTION: LEGOBATMAN 0x00733bf0
static void FUN_00733bf0(ClipScene7338b0 *scene) {
  i32 clip_index = 0;
  i32 group_index = 0;
  while (clip_index < scene->clip_count) {
    f32 *range = &scene->fade_levels[clip_index];
    if (*range != 0.0f) {
      if ((scene->visibility_flags[group_index] & 0x20) != 0) {
        __declspec(align(16)) NUVEC4 delta;
        delta.x = g_unk029f3d50 - scene->clip_bounds[group_index * 2].x;
        delta.y = g_unk029f3d54 - scene->clip_bounds[group_index * 2].y;
        delta.z = g_unk029f3d58 - scene->clip_bounds[group_index * 2].z;
        f32 distance =
            (delta.x * delta.x + delta.y * delta.y) + delta.z * delta.z;
        while (*range > distance) {
          ++range;
          ++clip_index;
        }
        if (TestBounds00733bf0(
                (Frustum00733bf0 *)nuspecial_shadow_manager,
                &scene->clip_bounds[group_index * 2],
                &scene->clip_bounds[group_index * 2 + 1],
                *(i32 *)((u8 *)nuspecial_shadow_manager + 0x12e8))) {
          for (i32 material = 0;
               material < scene->clip_objects[clip_index].material_count;
               ++material) {
            u32 index =
                (u32)scene->clip_objects[clip_index].material_ids[material];
            scene->material_used[(scene->render_flags >> 15) & 1][index >> 3] |=
                (u8)(1u << (index & 7));
          }
          scene->clip_used[(scene->render_flags >> 15) & 1][clip_index >> 2] |=
              (u8)(1u << ((clip_index & 3) * 2));
        }
      }
      range = &scene->fade_levels[clip_index];
      while (*range != 0.0f) {
        ++range;
        ++clip_index;
      }
    } else if ((scene->visibility_flags[group_index] & 0x20) != 0) {
      if (TestBounds00733bf0(
              (Frustum00733bf0 *)nuspecial_shadow_manager,
              &scene->clip_bounds[group_index * 2],
              &scene->clip_bounds[group_index * 2 + 1],
              *(i32 *)((u8 *)nuspecial_shadow_manager + 0x12e8))) {
        for (i32 material = 0;
             material < scene->clip_objects[clip_index].material_count;
             ++material) {
          u32 index =
              (u32)scene->clip_objects[clip_index].material_ids[material];
          scene->material_used[(scene->render_flags >> 15) & 1][index >> 3] |=
              (u8)(1u << (index & 7));
        }
        scene->clip_used[(scene->render_flags >> 15) & 1][clip_index >> 2] |=
            (u8)(1u << ((clip_index & 3) * 2));
      }
    }
    ++group_index;
    ++clip_index;
  }
}

void Unk_InlineUser_00733bf0(ClipScene7338b0 *scene) { FUN_00733bf0(scene); }

// FUNCTION: LEGOBATMAN 0x00733f50
void FUN_00733f50(void) {
  NuThreadCriticalSectionBegin(g_unk029f45f4);
  if (g_unk00adf6fc == 0) {
    FUN_007200b0();
    Unk_006f1af0();
    FUN_00722300((Unk722300 *)g_unk029f441c);
    i32 i = 0;
    if (i < g_unk029f4018) {
      Unk007213d0 **slot = g_unk029f401c;
      do {
        Unk007213d0 *scene = *slot;
        if (scene->flags & 4) {
          FUN_00721520(scene);
          FUN_007213d0(scene);
        }
        if (scene->flags & 6) {
          FUN_00722300((Unk722300 *)scene);
        }
        i++;
        slot++;
      } while (i < g_unk029f4018);
    }
    FUN_00722430();
  }
  for (i32 i = 0; i < 24; i++) {
    ((void **)g_unk029f4594)[i] = g_unk029f4534[i];
  }
  NuThreadCriticalSectionEnd(g_unk029f45f4);
}

struct NuTex734bd0;
void *FUN_006f3890(i32 id);
void NuEffectTexDestroy(void *p);
void NuTexDestroyPS(NuTexDim734bd0 *p);

struct Unk727b60Flags1f0 {
  u32 lo : 18;
  u32 is_2d : 1;
  u32 hi : 13;
};
struct PrimMtl {
  u32 pad0[0x40 / 4];
  u32 f0 : 4;
  u32 f4 : 8;
  u32 f12 : 2;
  u32 f14 : 2;
  u32 f16 : 16;
  u8 pad44[0x74 - 0x44];
  i16 texture_id;
  u8 pad76[0x2c0 - 0x76];
  u16 version;
};
extern i32 g_unk029f44ac;
extern PrimMtl **g_unk029f44b0;
extern u8 *g_unk029ee864;
extern i32 g_unk029f189c;
extern PrimMtl *g_unk029edb64;
extern PrimMtl *g_unk029de420;
extern PrimMtl *g_unk029e3c5c;
struct NUMTL_PS;
void NuMtlCreatePS(NUMTL_PS *mtl, i32 is_3d);
static void NuErrorUnk006fceb0(...) {}
void Unk_HookUser_006fceb0(void *p) { NuErrorUnk006fceb0(p); }

// Stand-in for 0x00727b60 (lives in numtl_unk.cpp): gives FUN_007349e0 its
// register convention (count in ecx, plane in eax).
static __declspec(noinline) PrimMtl *FUN_00727b60(i32 is_3d, i32 count,
                                                  u32 plane) {
  PrimMtl *m = NULL;
  PrimMtl *prev = NULL;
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
      m = (PrimMtl *)p;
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
      ((Unk727b60Flags1f0 *)(p + 0x1f0))->is_2d = is_3d == 0;
      *(PrimMtl **)(p + 0x30) = prev;
      prev = m;
    } while (--n != 0);
  }
  NuMtlCreatePS((NUMTL_PS *)m, is_3d);
  return m;
}

struct Mtl7340f0 {
  u8 pad0[0x74];
  i16 texture_id;
};

struct BloomParams7340f0 {
  u32 unk_0x00;
  f32 near_angle;           // 0x04
  f32 near_scale;           // 0x08
  f32 far_angle;            // 0x0c
  f32 far_scale;            // 0x10
  f32 intensity;            // 0x14
  i32 clear_screen;         // 0x18
  u32 unk_0x1c[3];          // 0x1c
  i32 directional;          // 0x28
  NUVEC direction;          // 0x2c
  f32 direction_near_angle; // 0x38
  f32 direction_far_scale;  // 0x3c
  f32 direction_far_angle;  // 0x40
  f32 direction_near_scale; // 0x44
  f32 direction_bias;       // 0x48
};

struct RPV_PREFIX {
  u32 words[16];
};
// GLOBAL: LEGOBATMAN 0x009a19e8
extern RPV_PREFIX RenderPostViewportPrefix;
// GLOBAL: LEGOBATMAN 0x029f3d20
extern NUCAMERA global_camera;
// GLOBAL: LEGOBATMAN 0x029e6410
extern u8 g_unk029e6410[];

void RenderPostViewportReset(void);
extern "C" void RenderPostClearScreen(void);
extern "C" u8 NuPrim2DAddCLR(i32 minimum_unused, i32 maximum_unused, f32 value);
float NuVecNorm(nuvec_s *out, nuvec_s *v);
void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);
float NuVecDot(nuvec_s *a, nuvec_s *b);
f32 NuPow(f32 x, f32 y);
void FUN_006ef3d0(i32 mode);
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);
void FUN_006f5b20(u32 primitive_type, u32 vertex_format, PrimMtl *material);
i16 NuASin(f32 sin);

struct Unk029dcd34 {
  f32 x, y, z; // 0x00
  u32 colour;  // 0x0c
  f32 u, v;    // 0x10
};
// GLOBAL: LEGOBATMAN 0x029dcc13
extern u8 g_unk029dcc13;
// GLOBAL: LEGOBATMAN 0x029dcd34
extern Unk029dcd34 **g_unk029dcd34;
// GLOBAL: LEGOBATMAN 0x029dcd40
extern i32 g_unk029dcd40; // coordinate-system stack depth
// GLOBAL: LEGOBATMAN 0x00b0bab8
extern i32 g_unk00b0bab8[];

// The three prim helpers below are the per-TU inlines of nuinline_unk.h, which
// this file cannot include (it has its own NuFdiv).
static void NuPrim2DAddCLR(u32 c) {
  if (g_unk029dcc13)
    (*g_unk029dcd34)->colour = ((c >> 16) & 0xff) + ((c & 0xff) << 16) +
                               (c & 0xff000000) + (c & 0xff00);
  else
    (*g_unk029dcd34)->colour = ((c >> 1) & 0x7f00) + ((c & 0xfe) << 15) +
                               ((c >> 17) & 0x7f) + (c & 0xff000000);
}

static void NuPrim2DAddUVInline(f32 u, f32 v) {
  Unk029dcd34 *vtx = *g_unk029dcd34;
  vtx->u = u;
  vtx->v = v;
}

// FUNCTION: LEGOBATMAN 0x007340f0
void FUN_007340f0(i32 rows, i32 cols, Mtl7340f0 *material,
                  i32 use_pixel_offsets, BloomParams7340f0 *parameters) {
  f32 inv_col = 1.0f / (cols - 1);
  f32 inv_row = 1.0f / (rows - 1);
  f32 x0 = (0.0f * inv_row) * 2.0f - 1.0f;
  f32 y0 = 0.0f * inv_col * 2.0f - 1.0f;
  f32 y_start = y0;
  f32 x1 = inv_row * 2.0f - 1.0f;
  f32 step_y = inv_col * 2.0f;
  f32 step_x = inv_row * 2.0f;
  f32 near_scale = parameters->near_scale * 128.0f;
  f32 far_scale = parameters->far_scale * 128.0f;
  f32 near_angle = parameters->near_angle / 180.0f;
  f32 far_angle = parameters->far_angle / 180.0f;
  f32 scale_delta = far_scale - near_scale;
  f32 angle_delta = far_angle - near_angle;
  RPV_PREFIX saved_prefix = RenderPostViewportPrefix;
  __declspec(align(16)) NUCAMERA camera;
  // GLOBAL: LEGOBATMAN 0x02a11964
  static f32 pixelOffsetX = 0;
  // GLOBAL: LEGOBATMAN 0x02a11960
  static f32 pixelOffsetY = 0;
  // GLOBAL: LEGOBATMAN 0x009a7834
  static i32 first = 1;
  // GLOBAL: LEGOBATMAN 0x02a1195c
  static f32 camFov = 0;
  // GLOBAL: LEGOBATMAN 0x02a11958
  static f32 adjacent = 0;
  // GLOBAL: LEGOBATMAN 0x02a11954
  static i32 row = 0;
  // GLOBAL: LEGOBATMAN 0x02a11950
  static i32 col = 0;
  RenderPostViewportReset();

  camera = global_camera;
  if (parameters->clear_screen != 0) {
    RenderPostClearScreen();
  }
  if (parameters->directional) {
    NuVecNorm(&parameters->direction, &parameters->direction);
  }

  if (use_pixel_offsets) {
    pixelOffsetX = 0.5f / (f32)g_unk029f1884[material->texture_id - 1]->width;
    pixelOffsetY = 0.5f / (f32)g_unk029f1884[material->texture_id - 1]->height;
  }

  if (first) {
    f32 half_fov;
    camFov = camera.fov;
    half_fov = camera.fov * 0.5f;
    f32 sine = NuSinApprox((i32)(half_fov * 10430.378f));
    adjacent =
        1.0f / (sine / NuSinApprox(0x4000 - (i32)(half_fov * -10430.378f)));
    first = 0;
  }
  if (camFov != camera.fov) {
    f32 half_fov = camera.fov * 0.5f;
    f32 sine = NuSinApprox((i32)(half_fov * 10430.378f));
    adjacent =
        1.0f / (sine / NuSinApprox(0x4000 - (i32)(half_fov * -10430.378f)));
    camera.fov = camFov;
  }
  camera.mtx.m30 = 0.0f;
  camera.mtx.m31 = 0.0f;
  camera.mtx.m32 = 0.0f;
  camera.mtx.m33 = 1.0f;

  g_unk029dcd40++;
  FUN_006ef3d0(1);
  for (row = 0; row < rows - 1; ++row) {
    const i32 strip_row = row > 0;
    FUN_006f5b20(13, 7, (PrimMtl *)material);
    for (col = 0; col < cols; ++col, y0 += step_y) {
      NUVEC4 direction;
      f32 brightness;
      const f32 direction_y = ((1.0f + y0) - 1.0f) * -camera.aspect;
      direction.x = (1.0f + x0) - 1.0f;
      direction.y = direction_y;
      direction.z = adjacent;
      NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
      direction.w = 1.0f;
      NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction,
                        &camera.mtx);
      NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
      direction.w = 1.0f;
      brightness = direction.y * 0.5 + 0.5;
      if (strip_row) {
        NuPrim2DAddCLR(((u32)g_unk029e6410[col] << 24) | 0x808080);
      } else {
        if (brightness <= near_angle) {
          brightness = parameters->intensity * near_scale;
        } else if (brightness >= far_angle) {
          brightness = parameters->intensity * far_scale;
        } else {
          brightness = ((brightness - near_angle) * scale_delta / angle_delta +
                        near_scale) *
                       parameters->intensity;
        }
        if (parameters->directional) {
          f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
          f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.0054931640625;
          if (angle < parameters->direction_near_angle) {
            brightness += parameters->direction_far_scale * 128.0;
          } else if (!(angle > parameters->direction_far_angle)) {
            brightness +=
                ((1.0f -
                  (parameters->direction_bias == 1.0f
                       ? (angle - parameters->direction_near_angle) /
                             (parameters->direction_far_angle -
                              parameters->direction_near_angle)
                       : NuPow((angle - parameters->direction_near_angle) /
                                   (parameters->direction_far_angle -
                                    parameters->direction_near_angle),
                               parameters->direction_bias))) *
                     (parameters->direction_far_scale -
                      parameters->direction_near_scale) +
                 parameters->direction_near_scale) *
                128.0;
          }
        }
        NuPrim2DAddCLR(((u32)NuPrim2DAddCLR(0, 255, brightness) << 24) |
                       0x808080);
      }
      NuPrim2DAddUVInline((f32)row * inv_row + pixelOffsetX,
                          ((f32)col * inv_col + pixelOffsetY) * 0.9f);
      NuPrim2DAddXYZ(x0, y0 * -1.0f, 0.0f);

      direction.x = (1.0f + x1) - 1.0f;
      direction.y = direction_y;
      direction.z = adjacent;
      NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
      direction.w = 1.0f;
      NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction,
                        &camera.mtx);
      NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
      direction.w = 1.0f;
      brightness = direction.y * 0.5 + 0.5;
      if (brightness <= near_angle) {
        brightness = parameters->intensity * near_scale;
      } else if (brightness >= far_angle) {
        brightness = parameters->intensity * far_scale;
      } else {
        brightness = ((brightness - near_angle) * scale_delta / angle_delta +
                      near_scale) *
                     parameters->intensity;
      }
      if (parameters->directional) {
        f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
        f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.0054931640625;
        if (angle < parameters->direction_near_angle) {
          brightness += parameters->direction_far_scale * 128.0;
        } else if (!(angle > parameters->direction_far_angle)) {
          brightness +=
              ((1.0f - (parameters->direction_bias == 1.0f
                            ? (angle - parameters->direction_near_angle) /
                                  (parameters->direction_far_angle -
                                   parameters->direction_near_angle)
                            : NuPow((angle - parameters->direction_near_angle) /
                                        (parameters->direction_far_angle -
                                         parameters->direction_near_angle),
                                    parameters->direction_bias))) *
                   (parameters->direction_far_scale -
                    parameters->direction_near_scale) +
               parameters->direction_near_scale) *
              128.0;
        }
      }
      g_unk029e6410[col] =
          (u8)(MAX(0.0f, brightness) > 255.0f ? 255.0f : MAX(0.0f, brightness));
      NuPrim2DAddCLR(((u32)g_unk029e6410[col] << 24) | 0x808080);
      NuPrim2DAddUVInline((f32)(row + 1) * inv_row + pixelOffsetX,
                          ((f32)col * inv_col + pixelOffsetY) * 0.9f);
      NuPrim2DAddXYZ(x1, y0 * -1.0f, 0.0f);
    }
    NuPrimFlushCount();
    y0 = y_start;
    x0 += step_x;
    x1 += step_x;
  }
  i32 restore_mode = g_unk00b0bab8[--g_unk029dcd40];
  FUN_006ef3d0(restore_mode);
  RenderPostViewportPrefix = saved_prefix;
}

struct MtlShaderDescBlob {
  u32 flags;
  i32 diffuse_map_ids[4];
  u32 diffuse_colours[4];
  f32 default_scale;
  u8 pad28[0x13c - 0x28];
  u32 vertex_format;
  u8 pad140[0x1b8 - 0x140];
  u32 layer_flags;
  u8 pad1bc[0x208 - 0x1bc];
};
struct MtlColourView;
void NuMtlSetShaderDesc(MtlColourView *mtl, MtlShaderDescBlob *src);
struct numtl_s;
extern "C" void NuMtlUpdatePS(numtl_s *material);
void FUN_006fce60(u32 *buffer);

// STUB: LEGOBATMAN 0x007349e0
void FUN_007349e0(u32 *buffer, i32 material_count) {
  MtlShaderDescBlob desc2d;
  MtlShaderDescBlob desc3d;
  PrimMtl *material;
  FUN_006fce60(buffer);
  g_unk029f189c = material_count;
  u32 addr = *buffer;
  g_unk029ee864 = (u8 *)((addr + 15u) & ~15u);
  *buffer = ((addr + 15u) & ~15u) + material_count * sizeof(PrimMtl);
  PrimMtl *pool = (PrimMtl *)((addr + 15u) & ~15u);
  memset(pool, 0, material_count * sizeof(PrimMtl));
  g_unk029de420 = FUN_00727b60(1, 1, numtl_renderplane);
  g_unk029e3c5c = FUN_00727b60(1, 1, numtl_renderplane);
  g_unk029edb64 = FUN_00727b60(0, 1, numtl_renderplane);
  g_unk029edb64->f14 = 3;
  memset(&desc2d, 0, sizeof(desc2d));
  desc2d.default_scale = 1.0f;
  desc2d.vertex_format |= 0x40101;
  desc2d.layer_flags |= 0x1000;
  desc2d.flags = 0x1000;
  desc2d.diffuse_map_ids[0] = 0;
  desc2d.diffuse_colours[0] = 0xffffffff;
  memset(&desc3d, 0, sizeof(desc3d));
  desc3d.layer_flags |= 0x1000;
  desc3d.default_scale = 1.0f;
  desc3d.vertex_format |= 0x101;
  desc3d.flags = 0x1000;
  desc3d.diffuse_map_ids[0] = 0;
  desc3d.diffuse_colours[0] = 0xffffffff;
  NuMtlSetShaderDesc((MtlColourView *)g_unk029edb64, &desc2d);
  NuMtlSetShaderDesc((MtlColourView *)g_unk029de420, &desc3d);
  g_unk029e3c5c->f14 = 1;
  g_unk029e3c5c->f0 = 1;
  g_unk029e3c5c->f12 = 2;
  material = g_unk029edb64;
  NuMtlUpdatePS((numtl_s *)material);
  ++material->version;
  material = g_unk029de420;
  NuMtlUpdatePS((numtl_s *)material);
  ++material->version;
  material = g_unk029e3c5c;
  NuMtlUpdatePS((numtl_s *)material);
  ++material->version;
}

// FUNCTION: LEGOBATMAN 0x00734bd0
void NuTexDestroyId(i32 texture_id) {
  if (texture_id == 0) {
    return;
  }
  bool persistent = false;
  if (texture_id > 0) {
    NuTexDim734bd0 *dimensions = g_unk029f1884[texture_id - 1];
    persistent = dimensions != 0 && dimensions->ref_count == -1;
  }
  if (!persistent) {
    void *render_texture = FUN_006f3890(texture_id);
    if (render_texture != 0) {
      NuEffectTexDestroy(render_texture);
    }
    NuTexDestroyPS(g_unk029f1884[texture_id - 1]);
  }
  g_unk029f1884[texture_id - 1] = 0;
}

// FUNCTION: LEGOBATMAN 0x00734c40
void Unk734c60Holder::Release() {
  if (idx >= 0) {
    Unk734c60Entry *e = &entries[idx];
    e->count--;
    e = entries + idx;
  }
}

// FUNCTION: LEGOBATMAN 0x00734c60
void Unk734c60Holder::Set(const char *name, i32 value, Unk734c60Table *table) {
  if (idx >= 0) {
    Unk734c60Entry *e = &entries[idx];
    e->count--;
    e = entries + idx;
  }
  entries = (Unk734c60Entry *)table;
  idx = table->FUN_007022b0(name, value);
}

// FUNCTION: LEGOBATMAN 0x00734ca0
void Unk734c60Holder::Release2() {
  if (idx >= 0) {
    Unk734c60Entry *e = &entries[idx];
    e->count--;
    e = entries + idx;
  }
}

// FUNCTION: LEGOBATMAN 0x00734cc0
void Unk734c60Holder::Set2(const char *name, i32 value, Unk734c60Table *table) {
  if (idx >= 0) {
    Unk734c60Entry *e = &entries[idx];
    e->count--;
    e = entries + idx;
  }
  entries = (Unk734c60Entry *)table;
  idx = table->FUN_007022b0(name, value);
}
// FUNCTION: LEGOBATMAN 0x00734d00
void *Pool00734d00::Alloc() {
  i32 i;
  for (i = next; i < 0xf0; i++) {
    if (!((bits[i >> 3] >> (i & 7)) & 1)) {
      bits[i >> 3] |= (u8)(1 << (i & 7));
      next = (i + 1) % 0xf0;
      return items + i * 0x30;
    }
  }
  for (i = 0; i < next; i++) {
    if (!((bits[i >> 3] >> (i & 7)) & 1)) {
      bits[i >> 3] |= (u8)(1 << (i & 7));
      next = (i + 1) % 0xf0;
      return items + i * 0x30;
    }
  }
  return 0;
}

struct PairUnk00734de0 {
  i32 id;
  i32 value;
};

// FUNCTION: LEGOBATMAN 0x00734de0
NuMotionFilterGen::NuMotionFilterGen()
    : enabled(false), fb0(0.0f), fb4(0.0f), fb8(1.0f) {}

// FUNCTION: LEGOBATMAN 0x00734e20
void Obj734e20::Release() {
  depth_buffer.~NuDataPort();
  velocity_buffer.~NuDataPort();
  color_buffer.~NuDataPort();
  out_framebuffer.~NuDataPort();
  vtbl = &DAT_0089766c;
}

// FUNCTION: LEGOBATMAN 0x00734e80
void NuMotionFilterGen::initResources() {
  out_framebuffer.registerData("postEffect.outFramebuffer", 0, g_unk029f82f0);
  color_buffer.registerData("postEffect.colorBuffer", 0, g_unk029f82f0);
  velocity_buffer.registerData("postEffect.velocityBuffer", 0, g_unk029f82f0);
  depth_buffer.registerData("postEffect.depthBuffer", 0, g_unk029f82f0);
}

struct Unk007325c0Obj;
void NuGScnRemove(Unk007325c0Obj *obj);
void Unk_006fced0();

extern void *DAT_008984bc;

struct Unk00734f40Obj {
  void **vtbl;
  u8 flag;
  u8 pad5[3];
  PairUnk00734de0 slots[4]; // 0x8
  u8 pad28[0xb0 - 0x28];
  f32 fb0;
  f32 fb4;
  f32 fb8;
  Unk00734f40Obj();
};

// FUNCTION: LEGOBATMAN 0x00734f40
Unk00734f40Obj::Unk00734f40Obj() : flag(0) {
  slots[0].value = 0;
  slots[0].id = -1;
  for (i32 i = 1; i < 4; i++) {
    slots[i].id = -1;
    slots[i].value = 0;
  }
  fb0 = 0.0f;
  fb4 = 0.0f;
  vtbl = (void **)&DAT_008984bc;
  fb8 = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x00734f90
void FUN_00734f90(Unk007325c0Obj **obj) {
  Unk_006fced0();
  NuGScnRemove(*obj);
}

#include "../numath/numtx.h"
#include "nucamera.h"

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
  u8 unknown_10[4];                     // 0x10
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
  void Clear();
};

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
  void AddOccluder(const NUVEC *, const NUVEC *, const NUVEC *, const NUVEC *);
  void AddOccluder(const NUVEC *, f32);
  void AddOccluder(const NUVEC *, const NUVEC *, const NUMTX *);
  bool IsInitialized();
  bool IsActive();
  void SetOccluderDotThreshold(f32 threshold);
  void SetOccluderScreenThreshold(f32 threshold);
  OccluderSet *GetCurrentSet();
  void SetEnabled(bool value);
};

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00734fb0
void OcclusionManager::Init(u32 capacity, VARIPTR *buffer, VARIPTR buffer_end) {
  if (capacity != 0) {
    sets[0].Init(capacity, buffer, buffer_end);
    sets[1].Init(capacity, buffer, buffer_end);
    occluder_dot_threshold = 0.3f;
    building_set = &sets[0];
    current_set = &sets[1];
    occluder_screen_threshold = -1.0f;
    initialized = true;
    enabled = true;
  }
}

#include <stddef.h>

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

void NuQFntPrintCharW(VUFNT *font, u16 *text, u32 flags);

// FUNCTION: LEGOBATMAN 0x00735020
bool OcclusionManager::IsOccludedSphere(const NUVEC *center, f32 radius) {
  if (!initialized || !enabled) {
    return false;
  }
  if (!current_set->queries_prepared) {
    current_set->PrepareForQueries(&vmtx, &g_unk009a6fd0);
  }
  query_count++;
  bool r = current_set->IsOccludedSphere(center, radius);
  if (r) {
    occluded_count++;
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x00735080
bool OcclusionManager::IsOccludedOBB(const NUVEC *a, const NUVEC *b,
                                     const NUMTX *m) {
  if (!initialized || !enabled) {
    return false;
  }
  if (!current_set->queries_prepared) {
    current_set->PrepareForQueries(&vmtx, &g_unk009a6fd0);
  }
  query_count++;
  bool r = current_set->IsOccludedOBB(a, b, m);
  if (r) {
    occluded_count++;
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x007350e0
extern "C" void NuOcclusionManagerInit(u32 capacity, VARIPTR *buffer,
                                       VARIPTR buffer_end) {
  g_OcclusionManager.Init(capacity, buffer, buffer_end);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00735100
extern "C" i32 NuOcclusionManagerIsOccludedSphere(const NUVEC *center,
                                                  f32 radius) {
  return g_OcclusionManager.IsOccludedSphere(center, radius) ? 1 : 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00735120
extern "C" i32 NuOcclusionManagerIsOccludedOBB(const NUVEC *minimum,
                                               const NUVEC *maximum,
                                               const NUMTX *matrix) {
  return g_OcclusionManager.IsOccludedOBB(minimum, maximum, matrix) ? 1 : 0;
}

struct FrustumSub00736e20 {
  u32 pad[0x2d0 / 4];
  void FUN_0072b080(void *mem, VARIPTR end);
};
// Light-like object: mode 0/1 use the sub-object array at +0x180, mode 2 the
// matrices and planes that overlap it.
struct Frustum00736e20 {
  i32 mode;
  u16 pad04;
  u8 on;
  u8 pad07;
  u32 pad08[2];
  f32 pos[4];
  f32 dir[4];
  u32 pad30;
  f32 f34;
  f32 f38;
  f32 f3c;
  f32 f40;
  u32 pad44[7];
  NUMTX m060;
  NUMTX m0a0;
  NUMTX m0e0;
  NUMTX m120;
  u32 pad160[8];
  union {
    FrustumSub00736e20 subs[6];
    struct {
      NUMTX m180;
      NUMTX m1c0;
      NUMTX m200;
      u32 pad240[(0x300 - 0x240) / 4];
      f32 planes[6][4];
      u32 pad360[24];
      i32 count;
    };
  };
  i32 i1260;
  f32 f1264;
  f32 f1268;
  void FUN_00736e20();
  void FUN_00737020();
};

extern u32 **g_unk029f3d18;
extern u32 g_unk029ee87c;
extern f32 g_unk029f3d60;
extern f32 g_unk029f3d68;
extern f32 g_unk029f3d6c;
extern f32 g_unk029f3d70;
extern NUMTX g_unk029f3d20;
extern f32 g_unk009a7878[3];
extern i32 g_unk00adf718;
extern i32 g_unk00adf71c;
void NuMtxTranspose(numtx_s *m, numtx_s *m0);
void NuMtxInv(numtx_s *m, numtx_s *m0);
void NuMtxLookAtD3D(void *m, f32 *from, f32 *to, f32 *up);
void FUN_006889b0(NUMTX *mtx, f32 fovy, f32 aspect, f32 zNear, f32 zFar);

void PostShadowComputeFrustumCube(const NUCAMERA *camera, NUVEC4 *corners,
                                  NUVEC4 *plane);
i32 PostShadowComputePlanes(const NUVEC4 *direction, const NUVEC4 *corners,
                            NUVEC4 *planes);
void PostShadowComputeCapsule(const NUVEC4 *direction, const NUVEC4 *corners,
                              NUVEC4 *center, NUVEC4 *endpoint, f32 *radius);

// One cascade of the light below, saga NURNDRLIGHTRECORD.
struct Unk72b080 {
  NUMTX view;       // 0x000
  NUMTX projection; // 0x040
  NUMTX viewproj;   // 0x080
  u32 padc0[8];
  NUVEC4 corners[10]; // 0x0e0
  NUVEC4 planes[12];  // 0x180
  i32 plane_count;    // 0x240
  u32 pad244[3];
  NUVEC4 far_plane; // 0x250
  NUVEC4 center;    // 0x260
  NUVEC4 endpoint;  // 0x270
  f32 radius;       // 0x280
  u32 pad284[0x4c / 4];
  void Init(u32 *mem, u32 end);
};

// Same object as Frustum00736e20, seen as saga PC_SPECIAL_SHADOW_LIGHT.
struct Unk736ba0 {
  u32 pad0[8];
  NUVEC4 direction; // 0x020
  u32 pad30[12];
  NUMTX inverse_view; // 0x060
  NUMTX perspective;  // 0x0a0
  NUMTX view;         // 0x0e0
  NUMTX projection;   // 0x120
  u32 pad160[8];
  Unk72b080 sets[6];      // 0x180
  i32 set_count;          // 0x1260
  f32 distances[7];       // 0x1264
  NUVEC4 split_planes[6]; // 0x1280
  void FUN_00736ba0(void *camera, f32 *splits, i32 count);
};

// from saga-pc nu2api/nu3d_includes.cpp (SetupCustomCameraFrustum)
// FUNCTION: LEGOBATMAN 0x00736ba0
void Unk736ba0::FUN_00736ba0(void *camera_ptr, f32 *splits, i32 count) {
  if (g_unk00adf718 != 0 && g_unk00adf71c != 0) {
    return;
  }
  NUCAMERA *camera = (NUCAMERA *)camera_ptr;
  f32 aspect = 1.0f / camera->aspect;
  f32 fov = (f32)(((f64)camera->fov * 180.0) / 3.1415927410125732);
  FUN_006889b0(&perspective, fov, aspect, camera->near_clip, camera->far_clip);
  NuMtxInv(&inverse_view, &camera->mtx);
  i32 cascades = count - 1;
  set_count = cascades;
  for (i32 i = 0; i < count; ++i) {
    distances[i] = splits[i];
  }
  *(u32 *)g_unk029f3d18 = (*(u32 *)g_unk029f3d18 + 15) & ~15u;
  f32 near_clip = camera->near_clip;
  u32 *mem = (u32 *)g_unk029f3d18;
  u32 end = g_unk029ee87c;
  f32 far_clip = camera->far_clip;
  for (i32 j = 0; j < cascades; ++j) {
    Unk72b080 &set = sets[j];
    set.Init(mem, end);
    camera->near_clip = splits[j];
    camera->far_clip = splits[j + 1];
    PostShadowComputeFrustumCube(camera, set.corners, &set.far_plane);
    set.plane_count =
        PostShadowComputePlanes(&direction, set.corners, set.planes);
    set.view = view;
    set.projection = projection;
    NuMtxMulH(&set.viewproj, &set.view, &set.projection);
    PostShadowComputeCapsule(&direction, set.corners, &set.center,
                             &set.endpoint, &set.radius);
  }
  for (i32 k = 0; k < cascades; ++k) {
    split_planes[k].x = 0.0f;
    split_planes[k].y = 0.0f;
    split_planes[k].z = 1.0f / splits[k + 1];
    split_planes[k].w = -1.0f;
  }
  camera->near_clip = near_clip;
  camera->far_clip = far_clip;
}

struct DynLight738df0 {
  void *f0;
  char f4;
  char pad[0x12e4 - 5];
  int f12e4;
  char pad2[0x12f0 - 0x12e8];
};
extern DynLight738df0 g_dynamicLights[20];
extern char g_dynamicLightUsed[20];

// FUNCTION: LEGOBATMAN 0x00735150
void FUN_00735150(DynLight738df0 *light) {
  for (i32 i = 0; i < 20; i++) {
    if (&g_dynamicLights[i] == light)
      g_dynamicLightUsed[i] = 0;
  }
}

// STUB: LEGOBATMAN 0x00736e20
void Frustum00736e20::FUN_00736e20() {
  NUMTX t;
  f32 *m = &t.m00;
  NUMTX *tp = &t;
  i32 i;
  f32 *p;
  f32 inv;
  i1260 = 1;
  f1264 = f3c;
  f1268 = f34;
  *g_unk029f3d18 = (u32 *)(((u32)*g_unk029f3d18 + 15) & ~15);
  VARIPTR end = *(VARIPTR *)&g_unk029ee87c;
  subs[0].FUN_0072b080(g_unk029f3d18, end);
  NuMtxMulH(&t, &m0e0, &m120);
  NuMtxTranspose(tp, tp);
  count = 6;
  p = &planes[0][0];
  p[0] = m[12] - m[8];
  p[1] = m[13] - m[9];
  p[2] = m[14] - m[10];
  p[3] = m[15] - m[11];
  planes[1][0] = m[0] + m[12];
  planes[1][1] = m[1] + m[13];
  planes[1][2] = m[2] + m[14];
  planes[1][3] = m[3] + m[15];
  planes[2][0] = m[12] - m[0];
  planes[2][1] = m[13] - m[1];
  planes[2][2] = m[14] - m[2];
  planes[2][3] = m[15] - m[3];
  i = 0;
  planes[3][0] = m[12] - m[4];
  planes[3][1] = m[13] - m[5];
  planes[3][2] = m[14] - m[6];
  planes[3][3] = m[15] - m[7];
  planes[4][0] = m[4] + m[12];
  planes[4][1] = m[5] + m[13];
  planes[4][2] = m[6] + m[14];
  planes[4][3] = m[7] + m[15];
  planes[5][0] = m[8];
  planes[5][1] = m[9];
  planes[5][2] = m[10];
  planes[5][3] = m[11];
  p = &planes[0][0];
  if (count != 0) {
    do {
      inv = 1.0f / NuVecMag((nuvec_s *)p);
      i++;
      p[0] = inv * p[0];
      p[1] *= inv;
      p[2] *= inv;
      p[3] = inv * p[3];
      p += 4;
    } while (i != count);
  }
}

// FUNCTION: LEGOBATMAN 0x00737020
void Frustum00736e20::FUN_00737020() {
  if (mode == 2) {
    __declspec(align(16)) nuvec_s t;
    f32 *pp = pos;
    t.x = dir[0] + pp[0];
    t.y = dir[1] + pp[1];
    t.z = dir[2] + pp[2];
    NuMtxLookAtD3D(&m0e0, pp, &t.x, g_unk009a7878);
    m180 = m0e0;
    FUN_006889b0(&m120, f38, f40, f3c, f34);
    m1c0 = m120;
    NuMtxMulH(&m200, &m180, &m1c0);
    FUN_006889b0(&m0a0, g_unk029f3d60 * 180.0 / 3.1415927410125732,
                 1.0f / g_unk029f3d68, g_unk029f3d6c, g_unk029f3d70);
    NuMtxInv(&m060, &g_unk029f3d20);
    if (on != 0) {
      FUN_00736e20();
    }
    return;
  }
  if (mode == 1) {
    FUN_006889b0(&m0a0, g_unk029f3d60 * 180.0 / 3.1415927410125732,
                 1.0f / g_unk029f3d68, g_unk029f3d6c, g_unk029f3d70);
    NuMtxInv(&m060, &g_unk029f3d20);
    if (on != 0) {
      *g_unk029f3d18 = (u32 *)(((u32)*g_unk029f3d18 + 15) & ~15);
      u32 **g = g_unk029f3d18;
      VARIPTR g2 = *(VARIPTR *)&g_unk029ee87c;
      i32 i = 0;
      if (i1260 != 0) {
        FrustumSub00736e20 *s = &subs[0];
        do {
          s->FUN_0072b080(g, g2);
          i++;
          s++;
        } while (i != i1260);
      }
    }
    i1260 = 0;
    return;
  }
  if (mode != 0) {
    return;
  }
  if (g_unk00adf718 == 0) {
    return;
  }
  if (g_unk00adf71c == 0) {
    return;
  }
  FUN_006889b0(&m0a0, g_unk029f3d60 * 180.0 / 3.1415927410125732,
               1.0f / g_unk029f3d68, g_unk029f3d6c, g_unk029f3d70);
  NuMtxInv(&m060, &g_unk029f3d20);
  if (on != 0) {
    *g_unk029f3d18 = (u32 *)(((u32)*g_unk029f3d18 + 15) & ~15);
    u32 **g = g_unk029f3d18;
    VARIPTR g2 = *(VARIPTR *)&g_unk029ee87c;
    i32 i = 0;
    if (i1260 != 0) {
      FrustumSub00736e20 *s = &subs[0];
      do {
        s->FUN_0072b080(g, g2);
        i++;
        s++;
      } while (i != i1260);
    }
  }
  i1260 = 0;
}

struct ShadowItem00737410 {
  u8 type;
  u8 id;
  u16 pad2;
  void *next;
};
struct ShadowList00737410 {
  u32 u0;
  u32 u4;
  u32 u8;
  u32 uc;
  ShadowItem00737410 *first;
  ShadowItem00737410 *last;
};
struct ShadowSet00737410 {
  ShadowList00737410 *lists[2];
  i32 count;
  i32 *pending;
  f32 mtx[16];
};
struct ShadowMtx00737410 {
  f32 m[16];
};
extern u32 g_unk009a1a7c;
extern u32 g_unk009696a0[4];
extern u32 g_unk00b109c0[4];
extern f32 g_unk008510a4;
void FUN_006e7280(void *dst, void *mtx);
void PostShadowSelectHandlers(i32 mode);
extern "C" void PCDeviceSetRenderState(i32 state, u32 value);

// Cursor-bump placement allocators (16-byte aligned), as in the callers.
inline void *operator new(size_t sz, char **cur) {
  u32 p = ((u32)*cur + 15) & ~15;
  *cur = (char *)(p + sz);
  return (void *)p;
}
inline void *operator new[](size_t sz, char **cur) {
  *cur = (char *)(((u32)*cur + 15) & ~15);
  void *p = *cur;
  *cur += sz;
  return p;
}

struct Item00737320 {
  u8 pad0[0x284];
  i32 f284;
  i32 f288;
  u32 pad28c[(0x2ac - 0x28c) / 4];
  u32 list[8];
  i32 count; // 0x2cc
};
struct Out00737320 {
  i32 f0;
  i32 f4;
  i32 count;
  u32 *list;
  u32 mtx[0x20];
};
struct Src00737320 {
  i32 first;
};
void FUN_0072b170(Out00737320 *out, Src00737320 *src, Item00737320 *in);
void NuMtxInvH(NUMTX *mi, const NUMTX *m0);
extern NUMTX g_unk00897df0;

struct Unk707da0Mtx {
  f32 f[16];
};

// Stand-in for 0x00707da0 (lives in unk_007040c0.cpp): gives FUN_00737320 its
// register convention.
static void FUN_00707da0(Item00737320 *in, Out00737320 *out) {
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
  NuMtxMulH((NUMTX *)&a, (NUMTX *)in, (NUMTX *)in + 1);
  b = a;
  NuMtxMulH((NUMTX *)&c, (NUMTX *)&b, (NUMTX *)&m);
  *(Unk707da0Mtx *)((char *)out + 0x10) = c;
}

// Stand-in for 0x00707e60 (lives in unk_007040c0.cpp): gives FUN_00737320 its
// register convention.
static void FUN_00707e60(Item00737320 *in, Out00737320 *out) {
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
  NuMtxMulH((NUMTX *)&a, (NUMTX *)in, (NUMTX *)in + 1);
  b = a;
  NuMtxMulH((NUMTX *)&c, (NUMTX *)&b, (NUMTX *)&m);
  *(Unk707da0Mtx *)((char *)out + 0x10) = c;
}

// Stand-in for 0x00707f20 (lives in unk_007040c0.cpp): gives FUN_00737320 its
// register convention.
static void FUN_00707f20(Src00737320 *src, Out00737320 *out) {
  NUMTX inv;
  NUMTX copy1;
  NUMTX product;
  NUMTX copy2;
  NUMTX result;
  NuMtxInvH(&inv, (const NUMTX *)((char *)src + 0x60));
  copy1 = inv;
  NuMtxMulH(&product, &copy1, (NUMTX *)((char *)out + 0x10));
  copy2 = product;
  NuMtxMulH(&result, &copy2, &g_unk00897df0);
  *(NUMTX *)((char *)out + 0x50) = result;
}

// FUNCTION: LEGOBATMAN 0x00737320
Out00737320 *FUN_00737320(Src00737320 *src, Item00737320 *item, char **cursor,
                          i32 arg) {
  Out00737320 *out = new (cursor) Out00737320;
  out->f0 = item->f284;
  out->f4 = item->f288;
  out->count = item->count;
  out->list = new (cursor) u32[item->count];
  for (i32 i = 0; i < item->count; i++) {
    out->list[i] = item->list[i];
  }
  if (src->first == 0) {
    if (g_unk00adf718 != 0 && g_unk00adf71c != 0) {
      FUN_00707e60(item, out);
    } else {
      FUN_0072b170(out, src, item);
    }
  } else {
    FUN_00707da0(item, out);
  }
  FUN_00707f20(src, out);
  return out;
}

// FUNCTION: LEGOBATMAN 0x00737410
void FUN_00737410(ShadowSet00737410 *set) {
  ShadowMtx00737410 axis;
  axis.m[0] = 1.0f;
  axis.m[1] = 0.0f;
  axis.m[2] = 0.0f;
  axis.m[3] = 0.0f;
  axis.m[4] = 0.0f;
  axis.m[5] = 1.0f;
  axis.m[6] = 0.0f;
  axis.m[7] = 0.0f;
  axis.m[8] = 0.0f;
  axis.m[9] = 0.0f;
  axis.m[10] = g_unk008510a4;
  axis.m[11] = 0.0f;
  axis.m[12] = 0.0f;
  axis.m[13] = 0.0f;
  axis.m[14] = g_unk008510a4;
  axis.m[15] = 1.0f;
  if (set->count <= 0) {
    i32 k;
    ShadowList00737410 *p;
    for (k = 0; k < 2; k++) {
      p = set->lists[k];
      if (p != 0 && p->first != p->last) {
        goto go;
      }
    }
    return;
  }
go:
  FUN_006e7280(set->mtx, &axis);
  PostShadowSelectHandlers(1);
  for (i32 i = 0; i < 2; i++) {
    if (set->lists[i]->last != set->lists[i]->first) {
      ShadowItem00737410 *it = set->lists[i]->last;
      it->type = 0x84;
      it->next = 0;
      it->id = 4;
      g_unk009a1a7c = 0;
      PCDeviceSetRenderState(7, 1);
      PCDeviceSetRenderState(0xe, 1);
      PCDeviceSetRenderState(0x17, 4);
      g_unk00b109c0[0] = g_unk009696a0[0];
      g_unk00b109c0[1] = g_unk009696a0[1];
      g_unk00b109c0[2] = g_unk009696a0[2];
      g_unk00b109c0[3] = g_unk009696a0[3];
      FUN_00692d10(0x37, g_unk009696a0);
      NuDisplayListDrawItems(set->lists[i]->first);
    }
  }
  for (i32 i = 0; i < set->count; i++) {
    i32 idx = set->pending[i];
    NuThreadCriticalSectionBegin(g_unk029f45f4);
    DrawBucket007330f0 **slot = &g_unk029f4594[idx];
    i32 n = (*slot)->n0;
    void **list = (*slot)->l0;
    i32 j = 0;
    if (n != 0) {
      do {
        NuDisplayListDrawItems(((void **)list[j])[1]);
        j++;
      } while (j != n);
    }
    NuDisplayListDrawItems((char *)*slot + 0x10);
    NuThreadCriticalSectionEnd(g_unk029f45f4);
  }
  PostShadowSelectHandlers(0);
}

extern "C" void *NuPtrBlockFix(void *block);
extern void FUN_0070b740(void *a, u32 base, u32 extra);
extern void *FUN_0072c390(void *h, u32 base, i32 mode, u32 extra);
extern void Unk_006fceb0(void);
struct Fix0072c220A;
extern Fix0072c220A *FUN_0072c220(Fix0072c220A *a, u32 base);
extern "C" int NuFileLoadBuffer(char *filepath, void *buf, int buf_size);

struct AnimHeader007375e0 {
  i32 size;
  u32 base;
  Fix0072c220A *animation;
};

// FUNCTION: LEGOBATMAN 0x007375e0
extern "C" void *NuAnimData2Load(char *path, VARIPTR *buffer,
                                 VARIPTR *buffer_end) {
  buffer->addr = (buffer->addr + 15) & ~15u;
  i32 size = NuFileLoadBuffer(path, buffer->void_ptr,
                              (i32)(buffer_end->addr - buffer->addr));
  if (size == 0) {
    // The empty diagnostic stub leaves the caller's EAX, reused as the size.
    size = ((i32 (*)(char *))Unk_006fceb0)(path);
  }
  AnimHeader007375e0 *header = (AnimHeader007375e0 *)buffer->void_ptr;
  buffer->addr += size;
  if (header->size != 1) {
    ((void (*)(char *))Unk_006fceb0)(path);
  }
  header->base = (u32)header - header->base;
  header->animation = FUN_0072c220(header->animation, header->base);
  return header->animation;
}

struct Hdr00737650 {
  u32 a;
  u32 off;
  u8 *ptr;
};

// FUNCTION: LEGOBATMAN 0x00737650
void *FUN_00737650(u16 tag, Hdr00737650 **pp) {
  Hdr00737650 *p = *pp;
  u32 a = p->a;
  if ((p->off & 0xffffff00) == 0x414e4900) {
    return NuPtrBlockFix(p);
  }
  if ((a & 0xffffff00) == 0x414e4900) {
    FUN_0070b740(p, (u32)p, 0);
    return p;
  }
  if (a != 2) {
    Unk_006fceb0();
  }
  u32 base = (u32)p - p->off;
  (*pp)->ptr = (u8 *)FUN_0072c390(p->ptr, base, 0, 0);
  *(u16 *)((*pp)->ptr + 0xa) = tag;
  (*pp)->off = (u32)*pp;
  return (*pp)->ptr;
}

struct HdrView;
struct RelocHdr;
i32 FUN_0070ae40(HdrView *h);
void FUN_0070ae80(RelocHdr *h, i32 d);

// FUNCTION: LEGOBATMAN 0x007376e0
void *FUN_007376e0(void **data, VARIPTR *cursor) {
  void *source = *data;
  if (source == 0)
    return 0;
  if ((*(u32 *)source & 0xffffff00) == 0x414e4900) {
    u32 size = FUN_0070ae40((HdrView *)source);
    void *destination = (void *)((cursor->addr + 15) & ~15u);
    cursor->addr = ((cursor->addr + 15) & ~15u) + size;
    *data = destination;
    NuMemCpy(destination, source, size);
    FUN_0070ae80((RelocHdr *)destination,
                 (i32)((u32)destination - (u32)source));
    return destination;
  }
  cursor->addr = (cursor->addr + 15) & ~15u;
  source = *data;
  NuMemCpy(cursor->void_ptr, source, *(i16 *)((char *)source + 0xa));
  u32 delta = cursor->addr - (u32)source;
  void *result = FUN_0072c390(source, delta, 0, 0);
  cursor->addr += *(i16 *)((char *)result + 0xa);
  return result;
}

extern void FUN_0072d640(i32 a, i32 b, f32 c, i32 d);

extern "C" i64 NuFileOpenSize(i32 id);
extern "C" i32 NuFileRead(i32 file, void *buf, i32 size);
extern void FUN_006fcea0(...);
extern void FUN_006fcec0(...);

// STUB: LEGOBATMAN 0x00737780
void *FUN_00737780(i32 a, i32 b, i32 c, i32 *out) {
  u32 *cursor = (u32 *)b;
  u32 limit = (u32)c;
  *out = 0;
  u32 start = *cursor;
  u8 *buf;
  i32 size;
  i32 f;
  if (start < limit && start != 0 && limit != 0) {
    f = NuFileOpen((char *)a, 0);
    if (f == 0) {
      FUN_006fcec0(a);
      return 0;
    }
    size = (i32)NuFileOpenSize(f);
    u32 al = *cursor + 0xf;
    u32 end = (al & 0xfffffff0) + size;
    buf = (u8 *)(al & 0xfffffff0);
    *cursor = end;
    if (*cursor > limit) {
      FUN_006fcea0(a);
      *cursor = start;
      NuFileClose(f);
      return 0;
    }
    NuFileRead(f, buf, size);
    NuFileClose(f);
    if ((*(u32 *)(buf + 4) & 0xffffff00) == 0x414e4900) {
      void *r = NuPtrBlockFix(buf);
      *out = (i32)r;
      return r;
    }
    *out = (i32)buf;
    return FUN_00737650(size, (Hdr00737650 **)out);
  }
  FUN_006fcea0(a, start, limit);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00737910
void FUN_00737910(i32 a, i32 b, f32 c, i32 d) { FUN_0072d640(a, b, c, d); }

// FUNCTION: LEGOBATMAN 0x00737880
void FUN_00737880(i32 a, i32 b, i32 c) {
  i32 v = 0;
  FUN_00737780(a, b, c, &v);
}

struct nuanimdatachunk_s;
void NuAnimDataChunkDestroy(nuanimdatachunk_s *chunk);
extern "C" void NuMemFreeFn(void *addr, const char *file, int line);

struct NuAnimData7378b0 {
  i32 unk00;                  // 0x00
  char *name;                 // 0x04
  i32 chunk_count;            // 0x08
  nuanimdatachunk_s **chunks; // 0x0c
};

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007378b0
void NuAnimDataDestroy(NuAnimData7378b0 *data) {
  for (i32 i = 0; i < data->chunk_count; ++i) {
    NuAnimDataChunkDestroy(data->chunks[i]);
  }
  if (data->name != NULL) {
    NuMemFreeFn(data->name,
                "c:\\tt\\legobatman1_clean\\batman_resub2\\nu2api\\nu3d\\"
                "nuanim_gen.cpp",
                0x513);
  }
  NuMemFreeFn(data,
              "c:\\tt\\legobatman1_clean\\batman_resub2\\nu2api\\nu3d\\"
              "nuanim_gen.cpp",
              0x515);
}
// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00737930
void NuQFntPrintCharWHook(void *, VUFNT *font, u16 *text, u32 flags) {
  NuQFntPrintCharW(font, text, flags);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00737950
void NuQFntPrintW(VUFNT *font, u16 *text) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL) {
    NuQFntPrintCharW(font, text, NuQFntMode);
  }
}

void NuQFntUTF8toQCode(VUFNT *font, char *text, u16 *encoded);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00737980
void NuQFntPrintU(VUFNT *font, char *text) {
  u16 encoded[1024];
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL && text != NULL) {
    NuQFntUTF8toQCode(font, text, encoded);
    NuQFntPrintCharW(font, encoded, NuQFntMode);
  }
}

#include "nuspecial.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef void (*ANI3_ROOT_CALLBACK)(NUMTX *, void *, NUVEC *, NUVEC *, NUVEC *,
                                   f32);

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

#include "nuhgobj_unk.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct ANI3_HEADER { // size 0x3c
  i32 magic;                 // 0x00
  u16 node_count;            // 0x04
  u16 key_count;             // 0x06
  u16 key_stride;            // 0x08
  u16 frame_count;           // 0x0a
  u16 curve_count;           // 0x0c
  u16 first_frame;           // 0x0e
  u8 end_frame;              // 0x10
  u8 constant_index;         // 0x11
  u8 fixed_up;               // 0x12 (pointers fixed up after loading)
  u8 format_flags;           // 0x13
  u16 next_block;            // 0x14
  u16 declared_end_frame;    // 0x16
  u8 pad_18[4];              // 0x18
  f32 minimum;               // 0x1c
  f32 scale;                 // 0x20
  ANI3_SCALEMIN *scale_min;  // 0x24
  i16 *constants;            // 0x28
  u16 *curve_types;          // 0x2c
  u8 *keys;                  // 0x30
  u8 *node_flags;            // 0x34
  void *extra_data;          // 0x38
} ANI3_HEADER;

void NuHGobjEvalAnim2Root(NUHGOBJ_EVAL *, ANI3_HEADER *, f32, i32,
                          NUHGOBJ_JOINT_OVERRIDE *, struct numtx_s *,
                          ANI3_ROOT_CALLBACK, void *);

extern i32 g_unk029f3f38;

// FUNCTION: LEGOBATMAN 0x007379f0
void NuQFntPrintVU(VUFNT *font, const char *fmt, va_list args) {
  char buf[0x400];
  vsprintf(buf, fmt, args);
  NuQFntPrintU(font, buf);
}

void NuQFntMoveRS(void *stream, VUFNT *font, f32 x, f32 y, f32 z);
f32 FUN_007106b0(VUFNT *font, char *text);

// FUNCTION: LEGOBATMAN 0x00737a50
void NuQFntPrintEx(VUFNT *font, i32 x, i32 y, i32 alignment, const char *format,
                   ...) {
  char text[1024];
  va_list arguments;
  i32 width;
  i32 left;

  if (g_unk029f3f40 < 16) {
    g_unk029edb20[g_unk029f3f40++] = g_unk029f3f38;
  }
  g_unk029f3f38 = 2;
  va_start(arguments, format);
  vsprintf(text, format, arguments);
  va_end(arguments);
  width = (i32)FUN_007106b0(font, text);
  switch (alignment) {
  case 0x10:
    left = x;
    break;
  case 0x20:
    left = x - width;
    break;
  case 0x40:
    left = x - width / 2;
    break;
  default:
    left = x;
    break;
  }
  {
    VUFNT *f = font;
    if (f == NULL) {
      f = system_qfont;
    }
    if (f != NULL) {
      void *stream;
      if (g_unk029f3f38 & 2) {
        stream = NULL;
      } else {
        stream = (char *)*(void **)((char *)f + 0x40) + 4;
      }
      NuQFntMoveRS(stream, f, (f32)left, (f32)y, 0.0f);
    }
  }
  NuQFntPrintU(font, text);
  if (g_unk029f3f40 > 0) {
    g_unk029f3f38 = g_unk029edb20[--g_unk029f3f40];
  }
}

// FUNCTION: LEGOBATMAN 0x00737b90
void NuQFntPrint2dW(VUFNT *font, u16 *text) {
  if (g_unk029f3f40 < 16) {
    g_unk029edb20[g_unk029f3f40++] = NuQFntMode;
  }
  NuQFntMode = 2;
  NuQFntPrintW(font, text);
  if (g_unk029f3f40 > 0) {
    NuQFntMode = g_unk029edb20[--g_unk029f3f40];
  }
}

// FUNCTION: LEGOBATMAN 0x00737c00
void NuQFntPrint2dU(VUFNT *font, char *text) {
  if (g_unk029f3f40 < 16) {
    g_unk029edb20[g_unk029f3f40++] = g_unk029f3f38;
  }
  g_unk029f3f38 = 2;
  NuQFntPrintU(font, text);
  if (g_unk029f3f40 > 0) {
    g_unk029f3f38 = g_unk029edb20[--g_unk029f3f40];
  }
}

// FUNCTION: LEGOBATMAN 0x00737c60
void NuQFntPrint3DW(VUFNT *font, u16 *text) {
  if (g_unk029f3f40 < 16) {
    g_unk029edb20[g_unk029f3f40++] = NuQFntMode;
  }
  NuQFntMode = 4;
  NuQFntPrintW(font, text);
  if (g_unk029f3f40 > 0) {
    NuQFntMode = g_unk029edb20[--g_unk029f3f40];
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00737cd0
void NuQFntPrint3DU(VUFNT *font, char *text) {
  if (g_unk029f3f40 < 16) {
    g_unk029edb20[g_unk029f3f40++] = g_unk029f3f38;
  }
  g_unk029f3f38 = 4;
  NuQFntPrintU(font, text);
  if (g_unk029f3f40 > 0) {
    g_unk029f3f38 = g_unk029edb20[--g_unk029f3f40];
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00737d30
void NuHGobjEvalAnim2(NUHGOBJ_EVAL *object, ANI3_HEADER *animation, f32 time,
                      i32 override_count, NUHGOBJ_JOINT_OVERRIDE *overrides,
                      NUMTX *matrices) {
  NuHGobjEvalAnim2Root(object, animation, time, override_count, overrides,
                       matrices, NULL, NULL);
}

struct Unk7386c0 {
  void FUN_00734e20();
  Unk7386c0 *FUN_007386c0(unsigned int flags);
};

extern void FUN_0073d2ca(void *p);

extern void NuRndrEndScene(void);

void FUN_006fceb0(void);
void FUN_0072ee60(i32 a, u32 *b, f32 c, i32 d, f32 e, f32 f, i32 g, i32 h,
                  i32 i, i32 j, i32 k);

// FUNCTION: LEGOBATMAN 0x00737d60
void FUN_00737d60(i32 a, u32 *b, f32 c, i32 d, f32 e, f32 f, i32 g, i32 h,
                  i32 i) {
  if ((*b & 0xffffff00) == 0x414e4900) {
    FUN_0072ee60(a, b, c, d, e, f, g, h, i, 0, 0);
    return;
  }
  FUN_006fceb0();
}

// FUNCTION: LEGOBATMAN 0x00737e10
void FUN_00737e10(void) { NuRndrEndScene(); }

// Also defined static in nuanim_gen.cpp, which creates both materials. Static
// is needed for the match: FUN_00737e20 does not reload after storing through.
// GLOBAL: LEGOBATMAN 0x029f3f94
static PrimMtl *g_unk029f3f94 = 0; // z-clear material
// GLOBAL: LEGOBATMAN 0x029f3f98
static PrimMtl *g_unk029f3f98 = 0; // alpha mask material
i32 FUN_00713a10(void);
void NuRndrEndScene(void);

static inline void NuPrim2DColourUV(f32 u, f32 v) {
  NuPrim2DAddCLR(0xff000000);
  Unk029dcd34 *vertex = *g_unk029dcd34;
  vertex->u = u;
  vertex->v = v;
}

static inline void NuMtlUpdate(PrimMtl *material) {
  NuMtlUpdatePS((numtl_s *)material);
  ++material->version;
}

// from saga-pc nu2api/nu3d_includes.cpp (RndrMaskScreen)
// FUNCTION: LEGOBATMAN 0x00737e20
void FUN_00737e20(i32 texture, f32 clear_x, f32 clear_y, f32 clear_width,
                  f32 clear_height, f32 mask_x, f32 mask_y, f32 mask_width,
                  f32 mask_height, i32 coordinate_mode) {
  g_unk029f3f98->texture_id = (i16)texture;
  NuMtlUpdate(g_unk029f3f98);
  FUN_00713a10();
  g_unk029dcd40++;
  FUN_006ef3d0(coordinate_mode);
  FUN_006f5b20(13, 7, g_unk029f3f94);
  NuPrim2DColourUV(0.0f, 0.0f);
  NuPrim2DAddXYZ(clear_x, clear_y, 0.0f);
  NuPrim2DColourUV(0.0f, 0.0f);
  f32 clear_right = clear_x + clear_width;
  NuPrim2DAddXYZ(clear_right, clear_y, 0.0f);
  NuPrim2DColourUV(0.0f, 0.0f);
  f32 clear_bottom = clear_y + clear_height;
  NuPrim2DAddXYZ(clear_x, clear_bottom, 0.0f);
  NuPrim2DColourUV(0.0f, 0.0f);
  NuPrim2DAddXYZ(clear_right, clear_bottom, 0.0f);
  NuPrimFlushCount();
  FUN_006ef3d0(g_unk00b0bab8[--g_unk029dcd40]);
  g_unk029dcd40++;
  FUN_006ef3d0(coordinate_mode);
  FUN_006f5b20(13, 7, g_unk029f3f98);
  NuPrim2DColourUV(0.0f, 0.0f);
  NuPrim2DAddXYZ(mask_x, mask_y, 1.0f);
  NuPrim2DColourUV(1.0f, 0.0f);
  f32 mask_right = mask_x + mask_width;
  NuPrim2DAddXYZ(mask_right, mask_y, 1.0f);
  NuPrim2DColourUV(0.0f, 1.0f);
  f32 mask_bottom = mask_y + mask_height;
  NuPrim2DAddXYZ(mask_x, mask_bottom, 1.0f);
  NuPrim2DColourUV(1.0f, 1.0f);
  NuPrim2DAddXYZ(mask_right, mask_bottom, 1.0f);
  NuPrimFlushCount();
  FUN_006ef3d0(g_unk00b0bab8[--g_unk029dcd40]);
  NuRndrEndScene();
}

struct Unk00737dc0Scene {
  i32 scene_id;
  char pad4[0x34];
  i32 dyn_light_count;
  char pad3c[0x25c - 0x3c];
};
extern Unk00737dc0Scene g_unk029f2b30;
extern Unk00737dc0Scene g_unk029e3dc0[];
extern i32 g_unk029df988;
i32 NuDisplayListAddRenderScene(void);

// FUNCTION: LEGOBATMAN 0x00737dc0
void NuRndrEndScene(void) {
  i32 scene_id = NuDisplayListAddRenderScene();
  g_unk029f2b30.scene_id = scene_id;
  if (g_unk029f2b30.dyn_light_count != 0 && scene_id != -1) {
    g_unk029f2b30.scene_id = -1;
  }
  g_unk029e3dc0[g_unk029df988] = g_unk029f2b30;
  g_unk029df988 += 1;
}

struct Unk7380a0SourceScene {
  char pad0[0x1c];
  i32 num_instances;
};
struct Unk7380a0Result {
  i32 instance_count;
  char pad4[4];
  Unk7380a0SourceScene *source_scene;
  char padc[0x14 - 0xc];
  void *instance_tree;
  void *portal_marker;
  char pad1c[0x20 - 0x1c];
  u8 *clip_results;
  u8 *instance_tree_bits;
  u32 flags;
};
struct Unk7380a0Scene {
  char pad0[0x1c];
  i32 num_instances;
  char pad20[0x120 - 0x20];
  Unk7380a0Result visibility;
};
extern i32 g_unk009a6eb8;
// GLOBAL: LEGOBATMAN 0x009a7210
extern i32 do_InstTree;
extern void *g_unk029f3fac;
extern i32 g_unk029f3fb8;
extern i32 g_unk029f3d90;
struct PortalScene;
void SetCameraUnk716b20(void *cam);
i32 NuPortalVisibility(PortalScene *scene);
void NuVisiInstTree(void *result, void *scene);
void FUN_006f1e80(i32 a);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007380a0
void *FUN_007380a0(void *scene_in, void *context) {
  Unk7380a0Scene *scene = (Unk7380a0Scene *)scene_in;
  Unk7380a0Result *result;
  if (context == 0 || g_unk009a6eb8 == 0) {
    return 0;
  }
  SetCameraUnk716b20(g_unk029f3fac);
  result = &scene->visibility;
  result->clip_results = 0;
  result->instance_tree_bits = 0;
  if (result->source_scene != 0) {
    result->instance_count = result->source_scene->num_instances;
  } else {
    result->instance_count = scene->num_instances;
  }
  result->flags &= ~0x15u;
  if (result->portal_marker != 0 && PCPortalsEnabled != 0) {
    NuPortalVisibility((PortalScene *)scene);
  } else if (result->instance_tree != 0 && do_InstTree != 0) {
    result->clip_results = (u8 *)context;
    NuVisiInstTree(result, scene);
    result->flags |= 1;
  }
  if (g_unk029f3fb8 == 1) {
    FUN_006f1e80((i32)&g_unk029f3d90);
  }
  return result;
}

struct STATE_ANIM;
i32 StateAnimEvaluate2(STATE_ANIM *state, u8 *index, u8 *value, f32 frame);
struct Unk0072d640Anim;
struct numtx_s;
void FUN_0072d640(Unk0072d640Anim *anim, i32 node, f32 frame, numtx_s *matrix);
f32 NuFloorF(f32 x);

// Stand-in for 0x006fd7b0 (lives in numainfilter_gen_unk.cpp): gives
// FUN_00738160 its register convention.
static __declspec(noinline) void NuMtxCopyRaw(f32 *dst, f32 *src) {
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

struct AnimHeader738160 {
  u32 magic;
  u8 pad4[6];
  u16 length_a; // 0x0a
  u8 padc[2];
  u16 length_b; // 0x0e
  u8 pad10[6];
  u16 frames; // 0x16
};
struct Lookup738160 {
  u16 pad0;
  u16 end_frame; // 0x02
  u32 pad4[2];
};
struct Instance738160 {
  f32 m[12];
  f32 tx, ty, tz, tw; // 0x30
  f32 tfactor;        // 0x40
  f32 first_frame;    // 0x44
  f32 interval;       // 0x48
  f32 ltime;          // 0x4c
  u32 flags;          // 0x50
  u32 pad54;
  f32 prev_eval_time; // 0x58
  u16 anim_index;     // 0x5c
  u16 special_index;  // 0x5e
};
struct Special738160 {
  u8 pad0[0x70];
  f32 tx, ty, tz; // 0x70
  u8 pad7c[0xb8 - 0x7c];
  u32 flags; // 0xb8
  u8 padbc[0xd0 - 0xbc];
};
struct Display738160 {
  u8 pad0[0x70];
  Special738160 *specials; // 0x70
};
struct Gscn738160 {
  u8 pad0[0x48];
  i16 num_instances;         // 0x48
  i16 num_anims;             // 0x4a
  Instance738160 *instances; // 0x4c
  u8 *matrices;              // 0x50
  AnimHeader738160 **anims;  // 0x54
  u8 pad58[0x110 - 0x58];
  Display738160 *display; // 0x110
  u8 pad114[0x1e0 - 0x114];
  Lookup738160 *lookups; // 0x1e0
};

// from saga-pc nu2api/nu3d_includes.cpp (NuGScnUpdate)
// FUNCTION: LEGOBATMAN 0x00738160
void FUN_00738160(void *scene, f32 delta) {
  Gscn738160 *gscn = (Gscn738160 *)scene;
  u8 *matrix = gscn->matrices;
  f32 frame = 0.0f;
  if (gscn->anims == NULL) {
    return;
  }
  Display738160 *display = gscn->display;
  Instance738160 *instance = gscn->instances;
  if (gscn->lookups != NULL && ((i32 *)gscn->lookups)[-1] < 2) {
    gscn->lookups = NULL;
  }
  for (i32 i = 0; i < gscn->num_instances; ++i, ++instance, matrix += 0x40) {
    i32 visible = 1;
    if (instance->anim_index >= gscn->num_anims) {
      continue;
    }
    Special738160 *special = &display->specials[instance->special_index];
    if ((special->flags & 2) == 0) {
      visible = 0;
    }
    Lookup738160 *lookup = NULL;
    if ((instance->flags >> 22) != 0 && gscn->lookups != NULL) {
      lookup = &gscn->lookups[(instance->flags >> 22) - 1];
    } else if (!visible) {
      continue;
    }
    AnimHeader738160 *anim = gscn->anims[instance->anim_index];
    f32 end_frame;
    if (anim != NULL) {
      if ((anim->magic & 0xffffff00) == 0x414e4900) {
        if (anim->frames != 0) {
          end_frame = (f32)(i32)anim->frames;
        } else {
          end_frame = (f32)(anim->length_b + anim->length_a);
        }
      } else {
        end_frame = *(f32 *)anim;
      }
    } else if (lookup != NULL) {
      end_frame = (f32)lookup->end_frame;
    } else {
      continue;
    }
    if (end_frame == 0.0f) {
      continue;
    }
    if ((instance->flags & 1) != 0) {
      instance->ltime = delta * instance->tfactor + instance->ltime;
      if ((instance->flags & 4) != 0 &&
          instance->ltime >= instance->first_frame) {
        instance->flags &= ~4u;
        instance->ltime -= instance->first_frame - 1.0f;
      }
      if ((instance->flags & 4) == 0) {
        if (instance->ltime >= instance->interval + end_frame) {
          if ((instance->flags & 8) != 0) {
            // Floored through a pointer: by name, the period is kept across
            // the call.
            f32 *repeats = &frame;
            frame = (instance->ltime - 1.0f) /
                    (instance->interval + end_frame - 1.0f);
            *repeats = NuFloorF(frame);
            f32 elapsed = (instance->interval + end_frame - 1.0f) * *repeats;
            instance->ltime -= elapsed;
            frame = instance->ltime;
          } else {
            instance->flags &= ~1u;
            instance->ltime = end_frame;
            frame = end_frame;
          }
        } else if (instance->ltime > end_frame) {
          frame = end_frame;
        } else if (instance->ltime < 1.0f) {
          instance->flags &= ~1u;
          instance->ltime = 1.0f;
          frame = 1.0f;
        } else {
          frame = instance->ltime;
        }
        if ((instance->flags & 2) != 0) {
          frame = end_frame + 1.0f - frame;
        }
      }
    } else {
      frame = instance->ltime;
    }
    if (frame != instance->prev_eval_time) {
      if (lookup != NULL) {
        u32 flags = instance->flags;
        u8 index = (u8)(flags >> 14);
        u8 value;
        i32 changed =
            StateAnimEvaluate2((STATE_ANIM *)lookup, &index, &value, frame);
        instance->flags = (flags & ~0x3fc000u) | ((u32)index << 14);
        if (changed != 0) {
          u8 shown = value;
          i32 special_index = instance->special_index;
          if (special_index != 0xffff) {
            special = &display->specials[special_index];
            if (shown != 0) {
              special->flags |= 2;
            } else {
              special->flags &= ~2u;
            }
          }
          if (shown == 0) {
            anim = NULL;
          }
        }
      }
      if (anim != NULL) {
        FUN_0072d640((Unk0072d640Anim *)anim, 0, frame, (numtx_s *)matrix);
      }
      instance->prev_eval_time = frame;
    }
    if (anim != NULL) {
      NuMtxCopyRaw(instance->m, (f32 *)matrix);
      instance->tx += special->tx;
      instance->ty += special->ty;
      instance->tz += special->tz;
    }
  }
}

struct Gscn738510 { // size 0x25c
  u8 pad0[0x40];
  Gscn738510 **copies; // 0x40
  u8 pad44[0x110 - 0x44];
  Scene733170 *display; // 0x110
  u8 pad114[0x25c - 0x114];
};

void Unk_006fcea0(char *path);
void FUN_00720900(NUDISPLAY_LIST_VIEW *sc);
extern "C" i32 NuFileExtConvert(char *dest, char *path, i32 size);
i64 NuFileOpenSize(i32 file);
i32 NuFileRead(i32 file, void *dest, i32 size);
struct Unk007325c0Obj;
void NuGScnRemove(Unk007325c0Obj *obj);

// Stand-in for 0x00731b70 (lives in nuqfnt_unk.cpp): gives FUN_00738510 its
// register convention.
static __declspec(noinline) Gscn738510 *FUN_00731b70(char *path, VARIPTR *buf,
                                                     VARIPTR end, u32 *data) {
  char pathbuf[0x400];
  if (data == 0) {
    NuFileExtConvert(pathbuf, path, 0x400);
    if (buf->addr >= end.addr || buf->addr == 0 || end.addr == 0)
      return 0;
    i32 file = NuFileOpen(pathbuf, 0);
    if (file == 0) {
      Unk_006fcea0(pathbuf);
      return 0;
    }
    i32 size = (i32)NuFileOpenSize(file);
    data = (u32 *)((buf->addr + 0x1f) & 0xffffffe0);
    buf->addr = (u32)data + size;
    if (buf->addr > end.addr) {
      Unk_006fcea0(pathbuf);
      return 0;
    }
    char *p = (char *)data;
    i32 done = 0;
    for (i32 k = 0; k < size; k += 0x100000) {
      i32 chunk = 0x100000;
      if (done + 0x100000 > size)
        chunk = size - done;
      NuFileRead(file, p, chunk);
      p += chunk;
      done += chunk;
    }
    NuFileClose(file);
  }
  return (Gscn738510 *)data[6];
}

// STUB: LEGOBATMAN 0x00738510
Gscn738510 *FUN_00738510(VARIPTR *buf, VARIPTR end, char *name, i32 count) {
  u32 original = buf->addr;
  Gscn738510 *scene = FUN_00731b70(name, buf, end, 0);
  if (scene != 0 && count != 1) {
    Gscn738510 **copies = (Gscn738510 **)((buf->addr + 0x1f) & 0xffffffe0);
    buf->addr = ((buf->addr + 0x1f) & 0xffffffe0) + count * 4;
    i32 i;
    for (i = 0; i < count - 1; i++) {
      copies[i] = (Gscn738510 *)((buf->addr + 0x1f) & 0xffffffe0);
      buf->addr = ((buf->addr + 0x1f) & 0xffffffe0) + sizeof(Gscn738510);
    }
    if (buf->addr > end.addr) {
      NuGScnRemove((Unk007325c0Obj *)scene);
      buf->addr = original;
      Unk_006fcea0(name);
      return 0;
    }
    for (i = 0; i < count - 1; i++) {
      *copies[i] = *scene;
      copies[i]->display = NuDisplaySceneClone(scene->display, buf, end);
      if (copies[i]->display == 0) {
        for (i32 j = 0; j < i; j++)
          FUN_00720900((NUDISPLAY_LIST_VIEW *)copies[j]->display);
        NuGScnRemove((Unk007325c0Obj *)scene);
        buf->addr = original;
        Unk_006fcea0(name);
        return 0;
      }
      copies[i]->display->p78 = (Unk78_733170 *)copies[i];
    }
    copies[count - 1] = 0;
    scene->copies = copies;
  }
  return scene;
}

// FUNCTION: LEGOBATMAN 0x007386b0
void *FUN_007386b0(void *unused, Pool00734d00 *pool) { return pool->Alloc(); }

// FUNCTION: LEGOBATMAN 0x007386c0
Unk7386c0 *Unk7386c0::FUN_007386c0(unsigned int flags) {
  FUN_00734e20();
  if (flags & 1) {
    FUN_0073d2ca(this);
  }
  return this;
}

// The post filter set-up: each filter is bump-allocated from the permanent
// buffer (16-byte aligned) and constructed in place.
struct NuPostFilterBase {
  NuPostFilterBase() : enabled(false) {}
  virtual ~NuPostFilterBase() {}
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  virtual void reset();
  virtual void resetAll();
  virtual bool isEnabled();

  bool enabled; // 0x04
};

struct NuMainFilter : NuPostFilterBase {
  NuMainFilter();
};
struct NuProcessColourFilter : NuPostFilterBase {
  NuProcessColourFilter();
};
struct NuSSAOFilter : NuPostFilterBase {
  NuSSAOFilter();
};
struct Unk729390 : NuPostFilterBase {
  Unk729390();
};

// The vtable pointer is stored after the members a constructor sets, so
// those belong to a base class of the filter.
struct PortSlot7386e0 {
  PortSlot7386e0() : index(-1), manager(0) {}
  i32 index;
  void *manager;
};
struct NuMotionFilterBase7386e0 : NuPostFilterBase {
  __forceinline NuMotionFilterBase7386e0() {
    f_b0 = 0.0f;
    f_b4 = 0.0f;
  }
  PortSlot7386e0 port_out;      // 0x08
  PortSlot7386e0 port_color;    // 0x10
  PortSlot7386e0 port_velocity; // 0x18
  PortSlot7386e0 port_depth;    // 0x20
  u8 pad28[0xb0 - 0x28];
  f32 f_b0;
  f32 f_b4;
};
struct NuMotionFilter : NuMotionFilterBase7386e0 {
  __forceinline NuMotionFilter() : f_b8(1.0f) {}
  f32 f_b8;
};
struct NuMotionAccumFilterBase7386e0 : NuPostFilterBase {
  NuMotionAccumFilterBase7386e0()
      : f10(0), f14(1.0f), f18(0.0f), f1c(1), f20(0), f24(0), f28(0), f29(0) {}
  u8 pad08[0x10 - 0x8];
  i32 f10;
  f32 f14;
  f32 f18;
  i32 f1c;
  i32 f20;
  i32 f24;
  u8 f28;
  u8 f29;
  u8 pad2a[0xb0 - 0x2a];
};
struct NuMotionAccumFilter : NuMotionAccumFilterBase7386e0 {};
struct NuSpeedBlurFilter : NuPostFilterBase {
  u8 pad08[0x20 - 0x8];
};
struct NuDeferredFilterBase7386e0 : NuPostFilterBase {
  NuDeferredFilterBase7386e0() : f38(0), f3c(0.0f) {}
  u8 pad08[0x38 - 0x8];
  i32 f38;
  f32 f3c;
  u8 pad40[0x54 - 0x40];
};
struct NuDeferredFilter : NuDeferredFilterBase7386e0 {};
struct Unk897c70Filter : NuPostFilterBase {
  u8 pad08[0x10 - 0x8];
};

inline void *operator new(size_t, void *p) { return p; }

// GLOBAL: LEGOBATMAN 0x029f1960
extern u32 g_unk029f1960;
// GLOBAL: LEGOBATMAN 0x029f3f74
extern u32 g_unk029f3f74;
// GLOBAL: LEGOBATMAN 0x029f3f78
extern u32 g_unk029f3f78;
// GLOBAL: LEGOBATMAN 0x029f464c
extern u32 g_unk029f464c;
// GLOBAL: LEGOBATMAN 0x029f3e04
extern NuPostFilterBase *g_unk029f3e04;
// GLOBAL: LEGOBATMAN 0x029f3e08
extern NuPostFilterBase *g_unk029f3e08;
// GLOBAL: LEGOBATMAN 0x029f3e0c
extern NuPostFilterBase *g_unk029f3e0c;
// GLOBAL: LEGOBATMAN 0x029f3e10
extern NuPostFilterBase *g_unk029f3e10;
// GLOBAL: LEGOBATMAN 0x029f3e14
extern NuPostFilterBase *g_unk029f3e14;
// GLOBAL: LEGOBATMAN 0x029f3e18
extern NuPostFilterBase *g_unk029f3e18;
// GLOBAL: LEGOBATMAN 0x029f3e1c
extern NuPostFilterBase *g_unk029f3e1c;
// GLOBAL: LEGOBATMAN 0x029f3e20
extern NuPostFilterBase *g_unk029f3e20;
// GLOBAL: LEGOBATMAN 0x029f3e24
extern NuPostFilterBase *g_unk029f3e24;
// GLOBAL: LEGOBATMAN 0x029f3e28
extern u32 g_unk029f3e28;
// GLOBAL: LEGOBATMAN 0x029df984
extern u32 g_unk029df984;
// GLOBAL: LEGOBATMAN 0x029f2d98
extern u32 g_unk029f2d98;
// GLOBAL: LEGOBATMAN 0x029f3dfc
extern i32 g_unk029f3dfc;
// GLOBAL: LEGOBATMAN 0x029f3e00
extern u8 g_unk029f3e00;
void Unk_006e4790(u32 *a, i32 b);
i32 Unk_006e47a0(void);
void FUN_006f6f50(u32 a, u32 b);
void Unk_006fced0(f64 seconds);
void InitPostFilterPrograms(u32 *a, i32 b, u32 w, u32 h);

#define PFPTR g_unk029f464c
#define PFALIGN (PFPTR = (PFPTR + 15) & ~15u)

// FUNCTION: LEGOBATMAN 0x007386e0
void FUN_007386e0(u32 flags, u32 *time, i32 arg2) {
  u32 w = g_unk029f3f74;
  u32 h = g_unk029f3f78;
  g_unk029f1960 = flags;
  if (flags & 0xc) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x168;
    NuPostFilterBase *r = m ? new (m) NuMainFilter() : 0;
    g_unk029f3e04 = r;
  }
  if (flags & 0x10) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0xbc;
    NuPostFilterBase *r = m ? new (m) NuMotionFilter() : 0;
    g_unk029f3e0c = r;
    g_unk029f3e28 |= 0x20;
  }
  if (flags & 0x40) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0xb0;
    NuPostFilterBase *r = m ? new (m) NuMotionAccumFilter() : 0;
    g_unk029f3e10 = r;
  }
  if (flags & 0x80) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x20;
    NuPostFilterBase *r = m ? new (m) NuSpeedBlurFilter() : 0;
    g_unk029f3e14 = r;
  }
  if (flags & 0x200) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x1c;
    NuPostFilterBase *r = m ? new (m) NuProcessColourFilter() : 0;
    g_unk029f3e18 = r;
  }
  if (flags & 0x400) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x218;
    NuPostFilterBase *r = m ? new (m) NuSSAOFilter() : 0;
    g_unk029f3e1c = r;
  }
  if (flags & 0x100) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x28;
    NuPostFilterBase *r = m ? new (m) Unk729390() : 0;
    g_unk029f3e20 = r;
  }
  if (flags & 0x20) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x54;
    NuPostFilterBase *r = m ? new (m) NuDeferredFilter() : 0;
    g_unk029f3e08 = r;
    g_unk029f3e28 |= 0x10;
  }
  PFALIGN;
  void *m = (void *)PFPTR;
  PFPTR += 0x10;
  NuPostFilterBase *r = m ? new (m) Unk897c70Filter() : 0;
  g_unk029f3e24 = r;
  g_unk029df984 = *time;
  Unk_006e4790(time, arg2);
  FUN_006f6f50(w, h);
  if (flags & 0xc) {
    g_unk029f3e04->initTextureResources(w, h);
  }
  if (flags & 0x10) {
    g_unk029f3e0c->initTextureResources(w, h);
  }
  if (flags & 0x40) {
    g_unk029f3e10->initTextureResources(w, h);
  }
  if (flags & 0x80) {
    g_unk029f3e14->initTextureResources(w, h);
  }
  if (flags & 0x200) {
    g_unk029f3e18->initTextureResources(w, h);
  }
  if (flags & 0x400) {
    g_unk029f3e1c->initTextureResources(w, h);
  }
  if (flags & 0x100) {
    g_unk029f3e20->initTextureResources(w, h);
  }
  if (flags & 0x20) {
    g_unk029f3e08->initTextureResources(w, h);
  }
  g_unk029f3e24->initTextureResources(w, h);
  Unk_006e47a0();
  u32 now = *time;
  g_unk029f2d98 = now;
  now -= g_unk029df984;
  Unk_006fced0((f32)now * 9.5367431640625e-07);
  InitPostFilterPrograms(time, arg2, w, h);
  if (flags & 0xc) {
    g_unk029f3e04->initResources();
  }
  if (flags & 0x10) {
    g_unk029f3e0c->initResources();
  }
  if (flags & 0x40) {
    g_unk029f3e10->initResources();
  }
  if (flags & 0x80) {
    g_unk029f3e14->initResources();
  }
  if (flags & 0x200) {
    g_unk029f3e18->initResources();
  }
  if (flags & 0x400) {
    g_unk029f3e1c->initResources();
  }
  if (flags & 0x100) {
    g_unk029f3e20->initResources();
  }
  if (flags & 0x20) {
    g_unk029f3e08->initResources();
  }
  g_unk029f3e24->initResources();
  g_unk029f3dfc = 0;
  g_unk029f3e00 = 0;
}

struct Unk738b70 {
  void FUN_00734e20();
  Unk738b70 *FUN_00738b70(unsigned int flags);
};

// FUNCTION: LEGOBATMAN 0x00738b70
Unk738b70 *Unk738b70::FUN_00738b70(unsigned int flags) {
  FUN_00734e20();
  if (flags & 1) {
    FUN_0073d2ca(this);
  }
  return this;
}

extern f32 g_unk008570a4;
extern Pool00734d00 g_pool029f5580;

struct Unk738fb0 {
  char pad0[0xc0];
  f32 f0c0;
  f32 f0c4;
  char pad1[8];
  f32 f0d0;
  char pad2[0x240 - 0xd4];
  i32 f240;
  char pad3[0x284 - 0x244];
  i32 e[2];
  char padx[4];
  char pad4[0x2cc - 0x290];
  i32 f2cc;
  Unk738fb0 *FUN_00738fb0();
};

extern DynLight738df0 *nuspecial_shadow_manager;
// The array at 0x029e6384 and the count after it, one object: the count is
// read again after each store into the array.
struct DynList738df0 {
  int items[32];
  int count;
};
extern DynList738df0 g_unk029e6384;

// GLOBAL: LEGOBATMAN 0x029f3f2c
extern f32 g_unk029f3f2c;
// GLOBAL: LEGOBATMAN 0x009a6dc8
extern f32 g_NuSpecialF_009a6dc8;
// GLOBAL: LEGOBATMAN 0x009a6dcc
extern f32 g_NuSpecialF_009a6dcc;
// GLOBAL: LEGOBATMAN 0x009a6dc0
extern f32 g_unk009a6dc0;
// GLOBAL: LEGOBATMAN 0x009a6dc4
extern f32 g_unk009a6dc4;
// GLOBAL: LEGOBATMAN 0x029f3f24
extern f32 g_unk029f3f24;
// GLOBAL: LEGOBATMAN 0x029f3f28
extern f32 g_unk029f3f28;
// GLOBAL: LEGOBATMAN 0x029f3f34
extern i32 g_unk029f3f34;
// GLOBAL: LEGOBATMAN 0x009a2334
extern i32 g_unk009a2334;

extern i32 NuRndrDoingScreenGrab;
extern i32 NuQFntCSModeStack[16];
extern i32 NuQFntCSModeStackIndex;
void NuQFntPushPrintMode(u32 mode);
i32 NuQFntSetCoordinateSystem(i32 mode);
void NuQFntSetScale(VUFNT *font, f32 x_scale, f32 y_scale);
void NuQFntSetPointSize(VUFNT *fontp, f32 width, f32 height);
void NuQFntMove2d(VUFNT *font, f32 x, f32 y, f32 z);
void NuQFntSetColour2d(VUFNT *font, u32 colour);
extern "C" int sprintf(char *, const char *, ...);

struct VuFntHead00738b90 {
  u8 pad[0x1c];
  f32 space_width; // 0x1c
  i32 mode;        // 0x20
};

// NuQFntPushCoordinateSystem (lives in nuspecial_unk.cpp) with the
// NuQFNT_CS_SIXTEENTHS case of NuQFntSetCoordinateSystem folded in.
static __forceinline void PushCoordinateSystemSixteenths00738b90() {
  if (NuQFntCSModeStackIndex < 16) {
    NuQFntCSModeStack[NuQFntCSModeStackIndex++] = g_unk029f3f34;
  }
  g_unk029f3f34 = 1;
  g_unk009a6dc4 = g_unk009a6dc0 = 0.0625f;
  g_unk029f3f28 = g_unk029f3f24 = 0.0f;
  g_NuSpecialF_009a6dcc = g_NuSpecialF_009a6dc8 = 16.0f;
}

static inline void SetFont00738b90(VUFNT *font) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL) {
    ((VuFntHead00738b90 *)font)->mode = 1;
    g_unk029f3f2c = ((VuFntHead00738b90 *)font)->space_width;
  }
}

// FUNCTION: LEGOBATMAN 0x00738b90
void OcclusionManager::RenderStats() const {
  if (!initialized || !enabled || NuRndrDoingScreenGrab != 0) {
    return;
  }
  NuQFntPushPrintMode(2);
  PushCoordinateSystemSixteenths00738b90();
  SetFont00738b90(system_qfont);
  NuQFntSetScale(system_qfont, 0.7f, 0.7f);
  NuQFntSetPointSize(system_qfont, 0.7f, 0.7f);
  NuQFntMove2d(system_qfont, 112.0f, 112.0f, 0.0f);
  NuQFntSetColour2d(system_qfont, 0x80000000);
  char text[256];
  sprintf(text, "Occluders : %2d, Queries : %2d, Occluded : %2d, Visible : %2d",
          current_set->count, query_count, occluded_count,
          query_count - occluded_count);
  NuQFntPrint2dU(system_qfont, text);
  NuQFntMove2d(system_qfont, 112.0 - g_NuSpecialF_009a6dc8,
               112.0 - g_NuSpecialF_009a6dcc, 0.0f);
  NuQFntSetColour2d(system_qfont, 0xff00ffff);
  NuQFntPrint2dU(system_qfont, text);
  if (NuQFntCSModeStackIndex > 0) {
    NuQFntSetCoordinateSystem(NuQFntCSModeStack[--NuQFntCSModeStackIndex]);
  }
  if (g_unk029f3f40 > 0) {
    NuQFntMode = g_unk029edb20[--g_unk029f3f40];
  }
  if (g_unk009a2334 != 0) {
    current_set->RenderOccluders(false);
  }
}

// FUNCTION: LEGOBATMAN 0x00738dc0
void FUN_00738dc0() { g_OcclusionManager.RenderStats(); }

// FUNCTION: LEGOBATMAN 0x00738dd0
void FUN_00738dd0(Unk736ba0 *self, void *camera_ptr, f32 *splits, i32 count) {
  self->FUN_00736ba0(camera_ptr, splits, count);
}

// FUNCTION: LEGOBATMAN 0x00738df0
void FUN_00738df0() {
  for (int i = 0; i != 20; i++) {
    DynLight738df0 *l = &g_dynamicLights[i];
    if (g_dynamicLightUsed[i] && l->f4 && l->f12e4 == 0) {
      if (l->f0 == 0) {
        nuspecial_shadow_manager = l;
      } else {
        g_unk029e6384.items[g_unk029e6384.count] = (int)l;
        g_unk029e6384.count++;
      }
      l->f12e4 = 1;
      ((Frustum00736e20 *)l)->FUN_00737020();
    }
  }
}

struct __declspec(align(16)) ClipV4 {
  f32 x, y, z, w;
  void Set(f32 v) {
    x = v;
    y = v;
    z = v;
    w = v;
  }
  ClipV4 &operator=(const ClipV4 &o) {
    x = o.x;
    y = o.y;
    z = o.z;
    w = o.w;
    return *this;
  }
};
struct ClipV3 {
  f32 x, y, z;
};
struct ClipBox00738e60 {
  ClipV4 mn;
  ClipV4 mx;
};
// GLOBAL: LEGOBATMAN 0x0094c0a4
extern char g_unk0094c0a4;
// GLOBAL: LEGOBATMAN 0x0094c09c
extern i32 g_shadowMethod;

// Local copies of the vec4 min/max statics of unk_007040c0.cpp (register
// convention only reproduces with a same-TU definition).
__declspec(noinline) static ClipV4 *ClipVec4Min(ClipV4 *out, const ClipV4 *a,
                                                const ClipV4 *b) {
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
__declspec(noinline) static ClipV4 *ClipVec4Max(ClipV4 *out, const ClipV4 *a,
                                                const ClipV4 *b) {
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

struct ClipLight738e60 {
  i32 type;
  char pad04[0x2e0 - 4];
  ClipBox00738e60 boxes[1]; // stride 0x2d0
  char pad300[0x1260 - 0x300];
  i32 count;
  int FUN_00738e60(ClipV4 *a, ClipV4 *b);
  int FUN_00735180(ClipV4 *a, ClipV4 *b);
  int FUN_00736250(ClipV4 *a, ClipV4 *b);
};
class PCFrustumClipSet {
public:
  bool TestBox(const NUVEC *minimum, const NUVEC *maximum, i32 group_index);
};

void NuMtxLookAtD3D(NUMTX *mtx, NUVEC *eye, NUVEC *center, NUVEC *up);
void FUN_00688cf0(void *m, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);
// GLOBAL: LEGOBATMAN 0x009a2338
extern f32 g_unk009a2338;
// GLOBAL: LEGOBATMAN 0x009a233c
extern f32 g_unk009a233c;

void NuVec4MtxTransform(ClipV4 *out, const NUVEC *v, const NUMTX *m);
void NuVec4Mtx4Transform(ClipV4 *out, const ClipV4 *v, const NUMTX *m);
void FUN_00688a70(NUMTX *mtx, f32 w, f32 h, f32 n, f32 f);
int FUN_00716930(nuvec_s *pts, int count, numtx_s *m);
// GLOBAL: LEGOBATMAN 0x009a2340
extern f32 g_unk009a2340;

static inline void ClipSubTo(NUVEC *r, const NUVEC *a, const NUVEC *b) {
  r->x = a->x - b->x;
  r->y = a->y - b->y;
  r->z = a->z - b->z;
}
static inline f32 ClipLenSq(const NUVEC *a) {
  return a->x * a->x + a->y * a->y + a->z * a->z;
}
static inline f32 ClipFabs(f32 v) {
  u32 bits = *(u32 *)&v & 0x7fffffff;
  return *(f32 *)&bits;
}

struct ClipShadowItem { // stride 0x2d0
  NUMTX view;
  NUMTX proj;     // 0x40
  NUMTX viewproj; // 0x80
  f32 fc0;
  f32 fc4;
  char padc8[0x160 - 0xc8];
  ClipV4 mn; // 0x160
  ClipV4 mx; // 0x170
  char pad180[0x2d0 - 0x180];
};
struct ClipSpotLight { // ClipLight738e60 of type 1
  i32 type;
  char pad04[0xc];
  NUVEC pos; // 0x10
  char pad1c[0x34 - 0x1c];
  f32 range; // 0x34
  char pad38[0x180 - 0x38];
  ClipShadowItem items[6]; // 0x180
  i32 count;               // 0x1260
};

// Finds or makes the shadow frustum of a point light that covers the box a-b;
// returns the bit of the frustum used, 0 when there is none.
// STUB: LEGOBATMAN 0x00735180
int ClipLight738e60::FUN_00735180(ClipV4 *a, ClipV4 *b) {
  ClipSpotLight *light = (ClipSpotLight *)this;
  ClipV4 corner[8];
  corner[0].x = a->x;
  corner[0].y = a->y;
  corner[0].z = a->z;
  corner[0].w = 1.0f;
  corner[1].x = a->x;
  corner[1].y = b->y;
  corner[1].z = a->z;
  corner[1].w = 1.0f;
  corner[2].x = b->x;
  corner[2].y = b->y;
  corner[2].z = a->z;
  corner[2].w = 1.0f;
  corner[3].x = b->x;
  corner[3].y = a->y;
  corner[3].z = a->z;
  corner[3].w = 1.0f;
  corner[4].x = a->x;
  corner[4].y = a->y;
  corner[4].z = b->z;
  corner[4].w = 1.0f;
  corner[5].x = a->x;
  corner[5].y = b->y;
  corner[5].z = b->z;
  corner[5].w = 1.0f;
  corner[6].x = b->x;
  corner[6].y = b->y;
  corner[6].z = b->z;
  corner[6].w = 1.0f;
  corner[7].x = b->x;
  corner[7].y = a->y;
  corner[7].z = b->z;
  corner[7].w = 1.0f;

  f32 range_sq = light->range * light->range;
  i32 i;
  bool in_range = false;
  for (i = 0; i != 8; i++) {
    NUVEC d;
    ClipSubTo(&d, (NUVEC *)&corner[i], &light->pos);
    f32 dist_sq = ClipLenSq(&d);
    if (dist_sq < range_sq) {
      in_range = true;
      break;
    }
  }
  if (!in_range) {
    return 0;
  }

  {
    ClipV4 sum;
    sum.x = a->x + b->x;
    sum.y = a->y + b->y;
    sum.z = a->z + b->z;
    ClipV4 centre;
    centre.x = sum.x * 0.5;
    centre.y = sum.y * 0.5;
    centre.z = sum.z * 0.5;
    ClipV4 dir;
    dir.x = centre.x - light->pos.x;
    dir.y = centre.y - light->pos.y;
    dir.z = centre.z - light->pos.z;
    NuVecNorm((nuvec_s *)&dir, (nuvec_s *)&dir);
    dir.w = 1.0f;
    f32 step = light->range / 3.0;
    dir.x = step * dir.x;
    dir.y = step * dir.y;
    dir.z = step * dir.z;
    NUVEC pts[8];
    for (i = 0; i != 8; i++) {
      pts[i] = *(NUVEC *)&corner[i];
    }
    if (FUN_00716930((nuvec_s *)pts, 8, NULL)) {
      bool visible = false;
      for (i = 0; i != 3; i++) {
        for (i32 k = 0; k != 8; k++) {
          pts[k].x += dir.x;
          pts[k].y += dir.y;
          pts[k].z += dir.z;
        }
        if (!FUN_00716930((nuvec_s *)pts, 8, NULL)) {
          visible = true;
          break;
        }
      }
      if (!visible) {
        return 0;
      }
    }
  }

  f32 fov = g_unk009a2340;
  f32 half = fov * 0.5;
  f32 tangent = NuSinApprox((i32)(half * 182.04444885253906)) /
                NuSinApprox(0x4000 - (i32)(half * -182.04444885253906));
  i32 best = -1;
  NUMTX best_view;
  NUMTX best_proj;
  NUMTX best_viewproj;
  for (i = 0; i != light->count; i++) {
    ClipShadowItem *it = &light->items[i];
    ClipV4 t0;
    ClipV4 t1;
    ClipV4 *lo = ClipVec4Min(&t0, &it->mn, a);
    ClipV4 *hi = ClipVec4Max(&t1, &it->mx, b);
    ClipV4 sum;
    sum.x = lo->x + hi->x;
    sum.y = lo->y + hi->y;
    sum.z = lo->z + hi->z;
    ClipV4 at;
    at.x = sum.x * 0.5;
    at.y = sum.y * 0.5;
    at.z = sum.z * 0.5;
    ClipV4 up;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    NUMTX view;
    NuMtxLookAtD3D(&view, &light->pos, (NUVEC *)&at, (NUVEC *)&up);
    NUMTX proj;
    FUN_006889b0(&proj, fov, 1.0f, 1.0f, 100.0f);
    NUMTX viewproj;
    NuMtxMulH(&viewproj, &view, &proj);
    ClipV4 mn;
    ClipV4 mx;
    mn.Set(3.4028234663852886e+38f);
    mx.Set(-3.4028234663852886e+38f);
    for (i32 k = 0; k != 8; k++) {
      ClipV4 p;
      NuVec4Mtx4Transform(&p, &corner[k], &viewproj);
      if (p.w < 0.0f) {
        mx.w = -1.0f;
        break;
      }
      p.x /= p.w;
      p.y /= p.w;
      p.z /= p.w;
      ClipV4 lo;
      mn = *ClipVec4Min(&lo, &mn, &p);
      ClipV4 hi;
      mx = *ClipVec4Max(&hi, &mx, &p);
    }
    if (mx.w <= 0.0f) {
      continue;
    }
    if (mn.w <= 0.0f) {
      return 0;
    }
    if (mx.x > 1.0f || mx.y > 1.0f || mn.x < -1.0f || mn.y < -1.0f) {
      continue;
    }
    ClipV4 mn2;
    ClipV4 mx2;
    mn2.Set(3.4028234663852886e+38f);
    mx2.Set(-3.4028234663852886e+38f);
    ClipV4 corner2[8];
    corner2[0].x = it->mn.x;
    corner2[0].y = it->mn.y;
    corner2[0].z = it->mn.z;
    corner2[0].w = 1.0f;
    corner2[1].x = it->mn.x;
    corner2[1].y = it->mx.y;
    corner2[1].z = it->mn.z;
    corner2[1].w = 1.0f;
    corner2[2].x = it->mx.x;
    corner2[2].y = it->mx.y;
    corner2[2].z = it->mn.z;
    corner2[2].w = 1.0f;
    corner2[3].x = it->mx.x;
    corner2[3].y = it->mn.y;
    corner2[3].z = it->mn.z;
    corner2[3].w = 1.0f;
    corner2[4].x = it->mn.x;
    corner2[4].y = it->mn.y;
    corner2[4].z = it->mx.z;
    corner2[4].w = 1.0f;
    corner2[5].x = it->mn.x;
    corner2[5].y = it->mx.y;
    corner2[5].z = it->mx.z;
    corner2[5].w = 1.0f;
    corner2[6].x = it->mx.x;
    corner2[6].y = it->mx.y;
    corner2[6].z = it->mx.z;
    corner2[6].w = 1.0f;
    corner2[7].x = it->mx.x;
    corner2[7].y = it->mn.y;
    corner2[7].z = it->mx.z;
    corner2[7].w = 1.0f;
    for (i32 k = 0; k != 8; k++) {
      ClipV4 p;
      NuVec4Mtx4Transform(&p, &corner2[k], &viewproj);
      if (p.w < 0.0f) {
        mn2.w = -1.0f;
        break;
      }
      p.x /= p.w;
      p.y /= p.w;
      p.z /= p.w;
      ClipV4 lo;
      mn2 = *ClipVec4Min(&lo, &mn2, &p);
      ClipV4 hi;
      mx2 = *ClipVec4Max(&hi, &mx2, &p);
    }
    if (mn2.w <= 0.0f) {
      continue;
    }
    if (mx2.x > 1.0f || mx2.y > 1.0f || mn2.x < -1.0f || mn2.y < -1.0f) {
      continue;
    }
    f32 mw = MAX(MAX(mx2.x, mx.x), MAX(ClipFabs(mn2.x), ClipFabs(mn.x)));
    f32 mh = MAX(MAX(mx2.y, mx.y), MAX(ClipFabs(mn2.y), ClipFabs(mn.y)));
    f32 tw = mw * tangent;
    f32 th = mh * tangent;
    f32 zn = MAX(0.05f, MIN(mn2.w, mn.w));
    f32 w = tw * zn;
    f32 h = th * zn;
    f32 zf = MAX(mx2.w, mx.w);
    FUN_00688a70(&proj, w * 2.0, h * 2.0, zn, zf);
    if (best >= 0) {
      f32 size = 1.0f / MIN(proj.m00, proj.m11);
      f32 best_size = 1.0f / MIN(best_proj.m00, best_proj.m11);
      if (!(size < best_size)) {
        continue;
      }
    }
    best = i;
    best_view = view;
    best_proj = proj;
    NuMtxMulH(&best_viewproj, &best_view, &best_proj);
  }

  ClipShadowItem *it;
  if (best == -1) {
    best = light->count++;
    if (light->count >= 6) {
      light->count--;
      return 0;
    }
    it = &light->items[best];
    ClipV4 sum;
    sum.x = a->x + b->x;
    sum.y = a->y + b->y;
    sum.z = a->z + b->z;
    ClipV4 at;
    at.x = sum.x * 0.5;
    at.y = sum.y * 0.5;
    at.z = sum.z * 0.5;
    ClipV4 up;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    NuMtxLookAtD3D(&light->items[best].view, &light->pos, (NUVEC *)&at,
                   (NUVEC *)&up);
    ClipV4 mn;
    ClipV4 mx;
    mn.Set(3.4028234663852886e+38f);
    mx.Set(-3.4028234663852886e+38f);
    for (i32 k = 0; k != 8; k++) {
      ClipV4 p;
      NuVec4MtxTransform(&p, (NUVEC *)&corner[k], &light->items[best].view);
      ClipV4 lo;
      mn = *ClipVec4Min(&lo, &mn, &p);
      ClipV4 hi;
      mx = *ClipVec4Max(&hi, &mx, &p);
    }
    f32 zn = MAX(0.05f, mn.z);
    f32 w = mx.x - mn.x;
    f32 h = mx.y - mn.y;
    f32 ratio = MAX(w, h) * 0.5 / zn;
    if (ratio > tangent) {
      light->count--;
      return 0;
    }
    FUN_00688a70(&light->items[best].proj, w, h, zn, light->range);
    NuMtxMulH(&light->items[best].viewproj, &light->items[best].view,
              &light->items[best].proj);
    *g_unk029f3d18 = (u32 *)(((u32)*g_unk029f3d18 + 15) & ~15);
    VARIPTR end = *(VARIPTR *)&g_unk029ee87c;
    ((FrustumSub00736e20 *)&light->items[best])
        ->FUN_0072b080(g_unk029f3d18, end);
    light->items[best].fc0 = g_unk009a2338;
    light->items[best].fc4 = g_unk009a233c;
  } else {
    it = &light->items[best];
    it->view = best_view;
    it->proj = best_proj;
    it->viewproj = best_viewproj;
  }
  {
    ClipV4 lo;
    it->mn = *ClipVec4Min(&lo, &it->mn, a);
  }
  {
    ClipV4 hi;
    it->mx = *ClipVec4Max(&hi, &it->mx, b);
  }
  return 1 << best;
}

// FUNCTION: LEGOBATMAN 0x00736250
int ClipLight738e60::FUN_00736250(ClipV4 *a, ClipV4 *b) {
  ClipV4 corner[8];
  NUMTX view;
  NUMTX proj;
  i32 best = -1;
  bool refit = false;

  corner[0].x = a->x;
  corner[0].y = a->y;
  corner[0].z = a->z;
  corner[0].w = 1.0f;
  corner[1].x = a->x;
  corner[1].y = b->y;
  corner[1].z = a->z;
  corner[1].w = 1.0f;
  corner[2].x = b->x;
  corner[2].y = b->y;
  corner[2].z = a->z;
  corner[2].w = 1.0f;
  corner[3].x = b->x;
  corner[3].y = a->y;
  corner[3].z = a->z;
  corner[3].w = 1.0f;
  corner[4].x = a->x;
  corner[4].y = a->y;
  corner[4].z = b->z;
  corner[4].w = 1.0f;
  corner[5].x = a->x;
  corner[5].y = b->y;
  corner[5].z = b->z;
  corner[5].w = 1.0f;
  corner[6].x = b->x;
  corner[6].y = b->y;
  corner[6].z = b->z;
  corner[6].w = 1.0f;
  corner[7].x = b->x;
  corner[7].y = a->y;
  corner[7].z = b->z;
  corner[7].w = 1.0f;

  for (i32 i = 0; i != count; i++) {
    char *it = (char *)this + 0x180 + i * 0x2d0;
    ClipV4 mn;
    ClipV4 mx;
    mn.Set(3.4028234663852886e+38f);
    mx.Set(-3.4028234663852886e+38f);
    for (i32 k = 0; k < 8; k++) {
      ClipV4 v;
      NuVecMtxTransform((nuvec_s *)&v, (nuvec_s *)&corner[k], (numtx_s *)it);
      ClipV4 lo;
      mn = *ClipVec4Min(&lo, &mn, &v);
      ClipV4 hi;
      mx = *ClipVec4Max(&hi, &mx, &v);
    }
    mx.z += 20.0;
    f32 sx = 1.0f / *(f32 *)(it + 0x40);
    f32 sy = 1.0f / *(f32 *)(it + 0x54);
    if (mn.x >= -sx && mn.y >= -sy && mx.x <= sx && mx.y <= sy) {
      best = i;
      refit = false;
      f32 zn = -*(f32 *)(it + 0x78) / *(f32 *)(it + 0x68);
      f32 zf = zn + 1.0f / *(f32 *)(it + 0x68);
      f32 z0 = MIN(zn, mn.z);
      f32 z1 = MAX(zf, mx.z);
      FUN_00688cf0(it + 0x40, -sx, sx, -sy, sy, z0, z1);
      break;
    }
    f32 w = MAX(mx.x, sx) - MIN(mn.x, -sx);
    f32 h = MAX(mx.y, sy) - MIN(mn.y, -sy);
    if (MAX(w, h) < 10.0f) {
      if (best >= 0) {
        f32 current = 2.0 / MIN(proj.m00, proj.m11);
        if (!(MAX(w, h) < current)) {
          continue;
        }
      }
      best = i;
      refit = true;
      f32 zn = -*(f32 *)(it + 0x78) / *(f32 *)(it + 0x68);
      f32 zf = zn + 1.0f / *(f32 *)(it + 0x68);
      f32 z0 = MIN(zn, mn.z);
      f32 z1 = MAX(zf, mx.z);
      view = *(NUMTX *)it;
      view.m30 -=
          (MAX(mx.x - sx, 0.0f) + (mn.x + sx < 0.0f ? sx + mn.x : 0.0f)) * 0.5;
      view.m31 -= (MAX(mx.y - sy, 0.0f) + MIN(mn.y + sy, 0.0f)) * 0.5;
      FUN_00688cf0(&proj, -w * 0.5, w * 0.5, -h * 0.5, h * 0.5, z0, z1);
    }
  }

  if (best == -1) {
    best = count;
    count = best + 1;
    if (count >= 6) {
      count--;
      return 0;
    }
    char *it = (char *)this + 0x180 + best * 0x2d0;
    {
      ClipV4 sum;
      sum.x = a->x + b->x;
      sum.y = a->y + b->y;
      sum.z = a->z + b->z;
      ClipV4 c;
      c.x = sum.x * 0.5;
      c.y = sum.y * 0.5;
      c.z = sum.z * 0.5;
      f32 *dir = (f32 *)((char *)this + 0x20);
      ClipV4 back;
      back.x = dir[0] * 100.0;
      back.y = dir[1] * 100.0;
      back.z = dir[2] * 100.0;
      ClipV4 eye;
      eye.x = c.x - back.x;
      eye.y = c.y - back.y;
      eye.z = c.z - back.z;
      ClipV4 up;
      up.x = 0.0f;
      up.y = 1.0f;
      up.z = 0.0f;
      NuMtxLookAtD3D((NUMTX *)it, (NUVEC *)&eye, (NUVEC *)&c, (NUVEC *)&up);
    }
    ClipV4 mn;
    ClipV4 mx;
    mn.Set(3.4028234663852886e+38f);
    mx.Set(-3.4028234663852886e+38f);
    for (i32 k = 0; k < 8; k++) {
      ClipV4 v;
      NuVecMtxTransform((nuvec_s *)&v, (nuvec_s *)&corner[k], (numtx_s *)it);
      ClipV4 lo;
      mn = *ClipVec4Min(&lo, &mn, &v);
      ClipV4 hi;
      mx = *ClipVec4Max(&hi, &mx, &v);
    }
    mx.z += 20.0;
    FUN_00688cf0(it + 0x40, mn.x, mx.x, mn.y, mx.y, mn.z, mx.z);
    NuMtxMulH((numtx_s *)(it + 0x80), (numtx_s *)it, (numtx_s *)(it + 0x40));
    *g_unk029f3d18 = (u32 *)(((u32)*g_unk029f3d18 + 15) & ~15);
    VARIPTR end = *(VARIPTR *)&g_unk029ee87c;
    ((FrustumSub00736e20 *)it)->FUN_0072b080(g_unk029f3d18, end);
    *(f32 *)(it + 0xc0) = g_unk009a2338;
    *(f32 *)(it + 0xc4) = g_unk009a233c;
  } else if (refit) {
    char *it = (char *)this + 0x180 + best * 0x2d0;
    *(NUMTX *)it = view;
    *(NUMTX *)(it + 0x40) = proj;
    NuMtxMulH((numtx_s *)(it + 0x80), (numtx_s *)&view, (numtx_s *)&proj);
  }
  char *it = (char *)this + 0x180 + best * 0x2d0;
  {
    ClipV4 lo;
    *(ClipV4 *)(it + 0x160) = *ClipVec4Min(&lo, (ClipV4 *)(it + 0x160), a);
  }
  {
    ClipV4 hi;
    *(ClipV4 *)(it + 0x170) = *ClipVec4Max(&hi, (ClipV4 *)(it + 0x170), b);
  }
  return 1 << best;
}

// FUNCTION: LEGOBATMAN 0x00738e60
int ClipLight738e60::FUN_00738e60(ClipV4 *a, ClipV4 *b) {
  i32 i = 0;
  if (g_unk0094c0a4 == 0 || g_shadowMethod != 2) {
    return 0;
  }
  ClipV4 mn;
  i = 0;

  ClipV4 mx;
  ClipVec4Min(&mn, a, b);
  ClipVec4Max(&mx, a, b);
  if (type == 1) {
    return FUN_00735180(&mn, &mx);
  }
  if (type == 0 && g_unk00adf718 != 0 && g_unk00adf71c != 0) {
    return FUN_00736250(&mn, &mx);
  }
  i32 mask = 0;
  if (count != 0) {
    char *box = (char *)this + 0x2e8;
    do {
      if (((PCFrustumClipSet *)this)->TestBox((NUVEC *)&mn, (NUVEC *)&mx, i)) {
        ClipV4 t0;
        ClipV4 t1;
        ClipBox00738e60 *bx = (ClipBox00738e60 *)(box - 8);
        mask |= 1 << i;
        ClipV4 *r0 = ClipVec4Min(&t0, &bx->mn, &mn);
        bx->mn.x = r0->x;
        bx->mn.y = r0->y;
        bx->mn.z = r0->z;
        bx->mn.w = r0->w;
        ClipV4 *r1 = ClipVec4Max(&t1, &bx->mx, &mx);
        bx->mx.x = r1->x;
        bx->mx.y = r1->y;
        bx->mx.z = r1->z;
        bx->mx.w = r1->w;
      }
      i++;
      box += 0x2d0;
    } while (i != count);
  }
  return mask;
}

// FUNCTION: LEGOBATMAN 0x00738fb0
Unk738fb0 *Unk738fb0::FUN_00738fb0() {
  f0c0 = g_unk008570a4;
  f2cc = 0;
  f240 = 0;
  f0c4 = 0.0f;
  f0d0 = 1.0f;
  i32 *p = e;
  for (int i = 2; i != 0; i--) {
    *(void **)(p + 2) = g_pool029f5580.Alloc();
    *p = 0;
    p++;
  }
  return this;
}

struct Item739020 {
  numtx_s m0;
  numtx_s proj;
  char pad80[0x2d0 - 0x80];
};

struct Unk73a5e0Light {
  i32 type;
  u8 b4;
  u8 b5;
  u8 b6;
  u8 pad7[9];
  nuvec_s pos;
  u32 pad1c;
  nuvec_s dir;
  u32 pad2c;
  f32 f30, f34, f38, f3c, f40;
  f32 i44, i48, i4c, i50;
  f32 f54, f58, f5c;
  numtx_s m60;
  char pad_a0[0x180 - 0xa0];
  Item739020 items[6];
  i32 count;
};

struct Unk73a5e0Out {
  i32 type;
  u8 b4, b5, pad6[2];
  nuvec_s pos;
  nuvec_s dir;
  nuvec_s tpos;
  u32 pad2c;
  nuvec_s tdir;
  u32 pad3c;
  f32 f40, f44, f48, f4c, f50;
  i32 i54;
  numtx_s inv;
  u8 b98;
  u8 pad99[3];
  f32 i9c, ia0, ia4;
  f32 fa8, fac, fb0;
  nuvec_s v_b4;
  f32 fc0, fc4, fc8, fcc, fd0, fd4, fd8, fdc, fe0;
  numtx_s sm;
  i32 count;
  i32 *arr;
  char padx[0x23c - 0x12c];
};

struct Src007396f0;
void *FUN_00737320(Src007396f0 *src, void *item, char **cursor, int arg);
void FUN_00707840(Unk73a5e0Out *d, int arg);
extern "C++" int NuCameraClipTestSphere(nuvec_s *v, f32 r, numtx_s *m);
void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
void NuMtxGetPerspectiveD3D(numtx_s *m, f32 *fovy, f32 *aspect, f32 *zn,
                            f32 *zf);
// GLOBAL: LEGOBATMAN 0x00851018
extern f64 g_unk00851018;
// GLOBAL: LEGOBATMAN 0x00856f30
extern f64 g_unk00856f30;

// STUB: LEGOBATMAN 0x00739020
void FUN_00739020(Unk73a5e0Light *l, char **cursor, i32 arg, void **arr,
                  i32 *out) {
  *out = 0;
  if (NuCameraClipTestSphere(&l->pos, l->f34, &numtx_identity)) {
    return;
  }
  if (l->b5 != 0) {
    Unk73a5e0Out *d = (Unk73a5e0Out *)(((u32)*cursor + 0xf) & ~0xf);
    *cursor = (char *)d + 0x23c;
    arr[*out] = d;
    *out += 1;
    d->type = 1;
    d->b4 = 1;
    d->b5 = 0;
    d->pos = l->pos;
    NuVecMtxTransform(&d->tpos, &l->pos, &l->m60);
    d->f40 = l->f30;
    d->f44 = l->f34;
    *(i32 *)&d->i9c = *(i32 *)&l->i48;
    *(i32 *)&d->ia0 = *(i32 *)&l->i4c;
    *(i32 *)&d->ia4 = *(i32 *)&l->i50;
    d->fa8 = l->f54;
    d->fac = l->f58;
    d->fb0 = l->f5c;
    d->v_b4 = d->tpos;
    d->fc0 = 1.0f / (d->f44 - d->f40);
    d->fc4 = d->i9c;
    d->fc8 = d->ia0;
    d->fcc = d->ia4;
    d->fd0 = d->f40;
    d->fd4 = d->fb0;
    d->fd8 = d->fa8;
    d->fdc = d->fac;
    d->fe0 = 0.0f;
  }
  if (g_unk0094c0a4 != 0 && g_shadowMethod == 2 && l->b6 != 0 &&
      l->count != 0) {
    Item739020 *item = l->items;
    for (i32 i = 0; i != l->count; i++, item++) {
      numtx_s invm;
      f32 fovy, aspect, zn, zf;
      NuMtxInv(&invm, &item->m0);
      NuMtxGetPerspectiveD3D(&item->proj, &fovy, &aspect, &zn, &zf);
      f32 half = (f32)(fovy * g_unk00851018);
      i32 ang = (i32)(half * g_unk00856f30);
      f64 t = NuSinApprox(ang) * zn;
      f32 h = (f32)(t / NuSinApprox(ang + 0x4000));
      f32 w = h * aspect;
      f32 r = zf / zn;
      nuvec_s pts[8];
      pts[0].x = -w;
      pts[0].y = -h;
      pts[0].z = zn;
      pts[1].x = -w;
      pts[1].y = h;
      pts[1].z = zn;
      pts[2].x = w;
      pts[2].y = h;
      pts[2].z = zn;
      pts[3].x = w;
      pts[3].y = -h;
      pts[3].z = zn;
      pts[4].x = -w * r;
      pts[4].y = -h * r;
      pts[4].z = zf;
      pts[5].x = -w * r;
      pts[5].y = h * r;
      pts[5].z = zf;
      pts[6].x = w * r;
      pts[6].y = h * r;
      pts[6].z = zf;
      pts[7].x = w * r;
      pts[7].y = -h * r;
      pts[7].z = zf;
      if (FUN_00716930(pts, 8, &invm)) {
        continue;
      }
      Unk73a5e0Out *d = (Unk73a5e0Out *)(((u32)*cursor + 0xf) & ~0xf);
      *cursor = (char *)d + 0x23c;
      arr[*out] = d;
      *out += 1;
      d->type = 2;
      d->b4 = 0;
      d->b5 = 1;
      d->pos = l->pos;
      d->dir.x = *(f32 *)((u8 *)item + 0x00);
      d->dir.y = *(f32 *)((u8 *)item + 0x10);
      d->dir.z = *(f32 *)((u8 *)item + 0x20);
      NuVecMtxTransform(&d->tpos, &l->pos, &l->m60);
      NuVecMtxRotate(&d->tdir, &d->dir, &l->m60);
      d->f40 = l->f30;
      d->f44 = l->f34;
      *(i32 *)&d->i9c = *(i32 *)&l->i48;
      *(i32 *)&d->ia0 = *(i32 *)&l->i4c;
      *(i32 *)&d->ia4 = *(i32 *)&l->i50;
      d->fa8 = l->f54;
      d->fac = l->f58;
      d->fb0 = l->f5c;
      d->f48 = h;
      d->f4c = aspect;
      d->f50 = r;
      d->i54 = -1;
      d->inv = invm;
      d->v_b4 = d->tpos;
      d->b98 = 1;
      d->fc0 = 1.0f / (d->f44 - d->f40);
      d->fc4 = d->i9c;
      d->fc8 = d->ia0;
      d->fcc = d->ia4;
      d->fd0 = d->f40;
      d->fd4 = d->fb0;
      d->fd8 = d->fa8;
      d->fdc = d->fac;
      d->fe0 = 0.0f;
      NuMtxInv(&d->sm, &l->m60);
      NuMtxMulH(&d->sm, &d->sm, &item->m0);
      NuMtxMulH(&d->sm, &d->sm, &item->proj);
      NuMtxTranspose(&d->sm, &d->sm);
      d->count = 1;
      i32 *p = (i32 *)(((u32)*cursor + 0xf) & ~0xf);
      *cursor = (char *)(p + 1);
      d->arr = p;
      *d->arr = (i32)FUN_00737320((Src007396f0 *)l, item, cursor, arg);
      FUN_00707840(d, arg);
    }
  }
}

struct Src007396f0 {
  char pad0[0x180];
  char items[1];
  char pad1[0x1260 - 0x181];
  int count;
};

struct Dst007396f0 {
  char pad0[0x124];
  int count;
  void **arr;
};

void *FUN_00737320(Src007396f0 *src, void *item, char **cursor, int arg);

struct Src007395c0 {
  char pad0[6];
  char f6;
  char pad7[0x10 - 7];
  int f10, f14, f18;
  char pad1c[4];
  int f20, f24, f28;
  char pad2c[0x180 - 0x2c];
  char items[1];
  char pad181[0x1260 - 0x181];
  int count;
};

struct Dst007395c0 {
  int f0;
  char f4;
  char f5;
  char pad6[2];
  int f8, fc, f10, f14, f18, f1c;
  char pad20[0x124 - 0x20];
  int f124;
  int *f128;
  char pad12c[0x23c - 0x12c];
};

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
static __declspec(noinline) void FUN_00707840(Unk707840Dest *dest,
                                              Unk707840Light *light, i32 face) {
  Unk707da0Mtx inv;
  Unk707da0Mtx tmp;
  Unk707da0Mtx bias;
  i32 i;
  NUVEC *dir;
  f32 far_plane;
  Unk707840Face *src;
  if (light->type == 0) {
    NuMtxInvH((NUMTX *)&inv, (NUMTX *)&light->me0);
    dest->f12c = 0.0f;
    dir = (NUVEC *)&dest->f12c;
    dest->f130 = 0.0f;
    dest->f134 = -1.0f;
    dest->f138 = 0.0f;
    NuVecMtxRotate(dir, dir, (numtx_s *)&inv);
    NuVecMtxRotate(dir, dir, (numtx_s *)&light->m60);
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
    NuMtxInvH((NUMTX *)&tmp, (NUMTX *)&src->m);
    NuMtxTranspose((numtx_s *)&dest->entries[i].m, (numtx_s *)&view->m50);
    NuMtxMulH((NUMTX *)&inv, (NUMTX *)&tmp, (NUMTX *)&view->m10);
    NuMtxMulH((NUMTX *)&inv, (NUMTX *)&inv, (NUMTX *)&bias);
    NuMtxInvH((NUMTX *)&inv, (NUMTX *)&inv);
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

// STUB: LEGOBATMAN 0x007395c0
static void FUN_007395c0(Src007395c0 *src, char **cursor, int arg, void **arr,
                         int *out) {
  *out = 0;
  if (src->f6 == 0) {
    return;
  }
  for (int i = 0; i != src->count; i++) {
    char *item = src->items + i * 0x2d0;
    Dst007395c0 *d = (Dst007395c0 *)(((unsigned)*cursor + 0xf) & ~0xf);
    *cursor = (char *)d + 0x23c;
    arr[*out] = d;
    *out += 1;
    d->f5 = 1;
    d->f0 = 0;
    d->f4 = 0;
    d->f8 = src->f10;
    d->fc = src->f14;
    d->f10 = src->f18;
    d->f14 = src->f20;
    d->f18 = src->f24;
    d->f1c = src->f28;
    d->f124 = 1;
    d->f128 = (int *)new (cursor) u32[d->f124];
    *d->f128 = (int)FUN_00737320((Src007396f0 *)src, item, cursor, arg);
    FUN_00707840((Unk707840Dest *)d, (Unk707840Light *)src, arg);
  }
}

void Unk_InlineUser_007395c0(Src007395c0 *src, char **cursor, int arg,
                             void **arr, int *out) {
  FUN_007395c0(src, cursor, arg, arr, out);
  *out = 0;
  FUN_007395c0(src, cursor, arg, arr, out);
}

inline void *operator new[](size_t sz, VARIPTR *cur) {
  cur->addr = (cur->addr + 15) & ~15;
  void *p = cur->void_ptr;
  cur->addr += sz;
  return p;
}

struct Obj007396d0 {
  char pad0[0x128];
  ShadowSet00737410 **sets; // 0x128
};

// FUNCTION: LEGOBATMAN 0x007396d0
void FUN_007396d0(Obj007396d0 *obj, i32 index) {
  FUN_00737410(obj->sets[index]);
}

// FUNCTION: LEGOBATMAN 0x007396f0
static void FUN_007396f0(Dst007396f0 *self, Src007396f0 *src, char **cursor,
                         int arg) {
  self->count = src->count;
  self->arr = new ((VARIPTR *)cursor) void *[self->count];
  for (int i = 0; i < self->count; i++) {
    void *p = FUN_00737320(src, src->items + i * 0x2d0, cursor, arg);
    self->arr[i] = p;
  }
}

// Keeps FUN_007396f0 alive and static until its caller (0x0073a5e0) is in this
// file.
void Unk_InlineUser_007396f0(Dst007396f0 *self, Src007396f0 *src, char **cursor,
                             int arg) {
  FUN_007396f0(self, src, cursor, arg);
  self->count = 0;
  FUN_007396f0(self, src, cursor, arg);
}

struct M16_00739780 {
  f32 m[16];
};
struct Set00739780 {
  char pad00[0x124];
  i32 count;
  i32 *sets;
};
struct Pass00739780 {
  char pad00[0x20];
  void *depth[2];
  void *color[2];
  void FUN_00739780(Set00739780 *set);
};
// GLOBAL: LEGOBATMAN 0x00b109d0
extern M16_00739780 g_unkb109d0;
// GLOBAL: LEGOBATMAN 0x029965b0
extern M16_00739780 g_unk029965b0;
// GLOBAL: LEGOBATMAN 0x029dcbec
extern void *g_nutex_029dcbec;
// GLOBAL: LEGOBATMAN 0x029dcbf0
extern void *g_nutex_029dcbf0;
// GLOBAL: LEGOBATMAN 0x009d1020
extern char g_unk009d1020;
void FUN_006930d0(struct ShaderPair *s);
void FUN_006f4a80(void *color, void *depth, u32 level);
void FUN_006ea560(char flag);
void NuMovieGrabClear(u32 flags, u32 color, f32 z);

// FUNCTION: LEGOBATMAN 0x00739780
void Pass00739780::FUN_00739780(Set00739780 *set) {
  M16_00739780 saved_a = g_unkb109d0;
  M16_00739780 saved_b = g_unk029965b0;
  Set00739780 *set_local = set;
  g_nutex_029dcbec = 0;
  g_nutex_029dcbf0 = 0;
  FUN_006930d0(0);
  for (i32 i = 0; i < set_local->count; i++) {
    FUN_006f4a80(color[i], depth[i], 0);
    if (g_unk009d1020 == 0) {
      FUN_006ea560(1);
    }
    NuMovieGrabClear(0x300, 0xffffffff, 1.0f);
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 1);
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0x17, 4);
    FUN_00737410((ShadowSet00737410 *)set_local->sets[i]);
    if (g_unk009d1020 == 0) {
      FUN_006ea560(0);
    }
  }
  PCDeviceSetRenderState(0x34, 0);
  FUN_006e7280(&saved_a, &saved_b);
}

// FUNCTION: LEGOBATMAN 0x007398c0
void *FUN_007398c0(Hdr00737650 *block, int tag) {
  int fixed = 0;
  void *r = block;
  if (tag == 0) {
    return 0;
  }
  if ((*(u32 *)((char *)block + 4) & 0xffffff00) == 0x414e4900) {
    fixed = 1;
    r = NuPtrBlockFix(block);
  }
  block = (Hdr00737650 *)r;
  if (fixed == 0) {
    r = FUN_00737650(tag, &block);
  }
  return r;
}

extern int nuspecial_nshadowlights;
extern void *nuspecial_shadowlights[4];
struct QFntViewUnk;
f32 NuQFntPrintLenW(QFntViewUnk *font, u16 *str);
u16 UnicodeToIndexFast(VUCHARIDX *map, i32 count, u16 unicode);
extern int nuspecial_shadowLightClipOverrides[4];
extern int nuspecial_shadowLightHaveClipOverrides;

// FUNCTION: LEGOBATMAN 0x00739910
extern "C" i32 _NuSpecialClipTestShadowLights(ClipV3 *minimum, ClipV3 *maximum,
                                              i32 force) {
  i32 any = 0;
  if (force) {
    nuspecial_shadowLightHaveClipOverrides = 0;
  }
  if (nuspecial_shadowLightHaveClipOverrides) {
    for (i32 light = 0; light != nuspecial_nshadowlights; ++light) {
      if (nuspecial_shadowLightClipOverrides[light] > 0) {
        any = 1;
        break;
      }
    }
  } else {
    ClipV4 min_copy;
    ClipV4 max_copy;
    for (i32 light = 0; light != nuspecial_nshadowlights; ++light) {
      ClipLight738e60 *clip = (ClipLight738e60 *)nuspecial_shadowlights[light];
      *(ClipV3 *)&min_copy = *minimum;
      *(ClipV3 *)&max_copy = *maximum;
      ClipV4 min_box;
      ClipV4 max_box;
      max_box.x = max_copy.x;
      max_box.y = max_copy.y;
      max_box.z = max_copy.z;
      max_box.w = max_copy.w;
      min_box.x = min_copy.x;
      min_box.y = min_copy.y;
      min_box.z = min_copy.z;
      min_box.w = min_copy.w;
      i32 result = clip->FUN_00738e60(&min_box, &max_box);
      nuspecial_shadowLightClipOverrides[light] = result;
      if (result > 0) {
        any = 1;
      }
    }
    nuspecial_shadowLightHaveClipOverrides = 1;
  }
  return any;
}

struct QfRender739a50 {
  u32 colour; // 0x00
  f32 x, y, z;
  NUMTX matrix; // 0x10
};

struct vufnt_s { // size 0x4c
  u8 unknown_0000[0x10];
  i32 unicode_count;           // 0x10
  f32 height;                  // 0x14
  f32 baseline;                // 0x18
  f32 space_width;             // 0x1c
  i32 mode;                    // 0x20
  f32 ic_gap;                  // 0x24
  void *legacy_font;           // 0x28
  f32 *x_scale;                // 0x2c
  f32 *y_scale;                // 0x30
  void *glyphs;                // 0x34
  VUCHARIDX *unicode_map;      // 0x38
  void *hdr;                   // 0x3c
  struct numtl_s *material;    // 0x40
  u32 *color_abgr;             // 0x44
  QfRender739a50 *render_data; // 0x48
};

// GLOBAL: LEGOBATMAN 0x009a6dd0
extern f32 g_unk009a6dd0;
// GLOBAL: LEGOBATMAN 0x009a6dd4
extern f32 g_unk009a6dd4;

static inline void SetICGap739a50(VUFNT *font, f32 ic_gap) {
  font->ic_gap = ic_gap;
}

static inline void SetSpaceWidth739a50(VUFNT *font, f32 width) {
  g_unk029f3f2c = width;
}

static inline f32 PrintLen739a50(VUFNT *font, u16 *text) {
  return NuQFntPrintLenW((QFntViewUnk *)font, text);
}

static inline void SetMtx739a50(void *stream, VUFNT *font, NUMTX *matrix) {
  font->render_data->matrix = *matrix;
}

static inline void SetScale739a50(void *stream, VUFNT *font, f32 x_scale,
                                  f32 y_scale) {
  VUFNT *vufnt = font;
  *vufnt->x_scale = x_scale;
  if (g_unk029f3f38 & 4) {
    *vufnt->y_scale = y_scale;
  } else {
    *vufnt->y_scale = (f32)(y_scale * 0.5);
  }
}

static inline void SetColour739a50(void *stream, VUFNT *font, u32 colour) {
  font->render_data->colour = colour;
}

static inline void Move739a50(void *stream, VUFNT *font, f32 x, f32 y, f32 z) {
  if (g_unk029f3f34 != 4) {
    x = x * g_unk009a6dc0 + g_unk029f3f24;
    y = y * g_unk009a6dc4 + g_unk029f3f28 - font->baseline * *font->y_scale;
  }
  font->render_data->x = x;
  font->render_data->y = y;
  font->render_data->z = z;
}

// from saga-pc nu2api/nu3d_includes.cpp (NuQFntPrintJustifiedRSW)
// STUB: LEGOBATMAN 0x00739a50
f32 NuQFntPrintJustifiedRSW(void *stream, VUFNT *font, u16 *text, f32 x, f32 y,
                            f32 z, f32 sx, f32 sy, f32 width, f32 line_spacing,
                            u32 colour, NUMTX *matrix) {
  u16 line[256];
  u16 *word_start;
  u16 *line_start;
  i32 length;
  i32 words;
  i32 line_number;
  i32 punctuation_spaces;
  i32 extra_spaces;
  f32 word_width;
  f32 printed_space_width;
  f32 words_width;
  f32 line_height;
  f32 space_width;
  f32 saved_space_width;
  f32 saved_ic_gap;
  f32 scale;
  u16 hyphen;
  {
    // Scoped: the original shares this slot with word_start and scale.
    u16 encoded_space[2] = {0x20, 0};
    saved_space_width = g_unk029f3f2c;
    saved_ic_gap = font->ic_gap;
    space_width = g_unk029f3f2c == 0.0f ? font->space_width : g_unk029f3f2c;
    SetColour739a50(stream, font, colour);
    SetScale739a50(stream, font, sx, sy);
    SetSpaceWidth739a50(font, space_width);
    printed_space_width = PrintLen739a50(font, encoded_space);
  }
  line_number = 0;
  if (matrix != NULL) {
    SetMtx739a50(stream, font, matrix);
  }
  line_height = font->height * *font->y_scale * g_NuSpecialF_009a6dcc;
  hyphen = UnicodeToIndexFast(font->unicode_map, font->unicode_count, '-');
  do {
    words = 0;
    words_width = 0.0f;
    punctuation_spaces = 0;
    line_start = text;
    SetICGap739a50(font, saved_ic_gap);
    SetScale739a50(stream, font, sx, sy);
    for (;;) {
      word_start = text;
      length = 0;
      extra_spaces = 0;
      while (*text != 0 && *text != hyphen &&
             (*text != 0x20 || text[1] == '!' || text[1] == '?' ||
              text[1] == '.' || text[1] == ',')) {
        if (*text == 0x20) {
          ++extra_spaces;
        } else {
          line[length] = *text;
          line[length + 1] = 0;
          if (PrintLen739a50(font, line) > width) {
            line[length] = 0;
            break;
          }
          ++length;
        }
        ++text;
      }
      if (length > 256) {
        NuErrorUnk006fceb0();
      }
      if (*text == hyphen) {
        line[length++] = hyphen;
        ++text;
      }
      while (*text == 0x20) {
        ++text;
      }
      line[length] = 0;
      word_width = PrintLen739a50(font, line);
      if (words == 0 || (f32)(words + punctuation_spaces + extra_spaces) *
                                    printed_space_width +
                                (word_width + words_width) <=
                            width * g_unk009a6dd0) {
        words_width += word_width;
        ++words;
        punctuation_spaces += extra_spaces;
      } else {
        text = word_start;
        break;
      }
      if (*text == 0) {
        word_start = text;
        break;
      }
    }
    if ((word_start - line_start) > 256) {
      NuErrorUnk006fceb0();
    }
    length = 0;
    while (line_start < word_start) {
      if (*line_start == 0x20) {
        line[length++] = *line_start++;
        while (*line_start == 0x20) {
          ++line_start;
        }
      } else {
        line[length++] = *line_start++;
      }
    }
    line[length] = 0;
    if (*text == 0) {
      scale = MIN(1.0f, width / ((f32)(words - 1 + punctuation_spaces) *
                                     printed_space_width +
                                 words_width));
    } else if (words == 1) {
      scale = width / words_width;
    } else {
      scale =
          MIN(g_unk009a6dd4, width / ((f32)(words - 1 + punctuation_spaces) *
                                          printed_space_width +
                                      words_width));
    }
    SetScale739a50(stream, font, sx * scale, sy);
    words_width *= scale;
    if (*text == 0) {
      SetSpaceWidth739a50(font, space_width * scale);
    } else if (words == 1) {
      SetSpaceWidth739a50(font, space_width);
    } else {
      SetSpaceWidth739a50(font, (width - words_width) * space_width /
                                    (scale * printed_space_width *
                                     MAX(0, words - 1 + punctuation_spaces)));
    }
    Move739a50(stream, font, x,
               (f32)line_number * line_height * line_spacing + y, z);
    if (matrix != NULL) {
      NuQFntPrintCharW(font, line, 4);
    } else {
      NuQFntPrintCharW(font, line, 0);
    }
    ++line_number;
  } while (*text != 0);
  SetSpaceWidth739a50(font, saved_space_width);
  SetICGap739a50(font, saved_ic_gap);
  return (f32)line_number * line_height * line_spacing;
}
