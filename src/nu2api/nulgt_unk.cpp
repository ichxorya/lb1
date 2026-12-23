// nu2api/nulgt_unk.cpp: placed by tools/new.py; file name unproven.

#include "nucore/common.h"
#include "numath/nutrig_unk.h"
#include <stddef.h>

#include "nucore/numem.h"
#include "nucore/nuthread.h"
#include "numath/nufloat.h"
#include "numath/nuvec.h"

#define NU_LGT_RAND() ((i32)(NuLgtSeed = (NuLgtSeed * 0x24cd + 1) & 0xffff))

typedef struct nulgtlaser_s { // size 0x38
  NUVEC start;                // 0x00
  NUVEC end;                  // 0x0c
  f32 width;                  // 0x18
  f32 segment_length;         // 0x1c
  f32 width_wobble;           // 0x20
  f32 end_width_ratio;        // 0x24
  f32 length;                 // 0x28
  u8 type;                    // 0x2c
  u8 arc;                     // 0x2d
  u8 padding[2];              // 0x2e
  u32 colour;                 // 0x30
  i32 seed;                   // 0x34
} NULGTLASER;

extern i32 NuLgtSeed;

extern i32 NuLgtArcLaserCnt;

extern i32 NuLgtArcLaserFrame;

extern NULGTLASER NuLgtLaserData[64];

extern i32 NuLgtLaserCnt;

#define NUDLISTITEM_JUMP 1 /* continue at the item `next` points to */

#define NUDLIST_NEXT 0x8d

// TCS layout, from saga-pc nu2api/nu3d/nudlist.h
typedef struct nudisplaylistitem_s { // size 0x10
  u8 type;                           // 0x0
  u8 id;                             // 0x1
  u8 unknown_02[2];                  // 0x2
  void *next;                        // 0x4
  u32 data[2];                       // 0x8
} NUDISPLAYLISTITEM;

// TCS layout, from saga-pc nu2api/nu3d/nudlist.h
typedef struct nudisplaylist_s {       // size 0x44
  struct nudisplay_list_s *scene;      // 0x00
  i32 material_id;                     // 0x04
  struct nurndrlibstate_s *state;      // 0x08
  NUDISPLAYLISTITEM *mtl_item;         // 0x0c
  NUDISPLAYLISTITEM *first;            // 0x10
  NUDISPLAYLISTITEM *mtl_last;         // 0x14
  NUDISPLAYLISTITEM *dynamic_geometry; // 0x18
  u32 texture_slots;                   // 0x1c
  u32 bitfield;                        // 0x20
  NUDISPLAYLISTITEM *items;            // 0x24
  NUDISPLAYLISTITEM *scene_first[2];   // 0x28
  NUDISPLAYLISTITEM *scene_next;       // 0x30
  i32 scene_buffer;                    // 0x34
  i32 scene_item_count;                // 0x38
  u8 unknown_003c[8];                  // 0x3c
} NUDISPLAYLIST;

extern i32 g_unk029f45f4;

typedef struct nudisplaysortnode_s {
  i32 key;
  i32 unknown_04;
  struct nudisplaysortnode_s *next;
} NUDISPLAYSORTNODE;

extern i32 g_unk029f4528;
extern NUDISPLAYSORTNODE *g_unk029f452c;

typedef struct nuwind_s { // size 0x38
  u8 pad0[0x54];
  f32 phase;                   // 0x54
  f32 phase_speed_scale;       // 0x58
  f32 accumulated_time;        // 0x5c
  f32 scaled_accumulated_time; // 0x60
  f32 scale64;                 // 0x64
} NUWIND;

const f64 nu_wind_phase_scale = 1.0 / 256.0;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071f370
void NuWindAnimate(NUWIND *wind, f32 frame_time) {
  if (wind != NULL) {
    f32 phase =
        (f32)(nu_wind_phase_scale * wind->phase_speed_scale * frame_time +
              wind->phase);
    wind->phase = phase;
    if (phase >= 1.0f) {
      wind->phase = NuFmod(phase, 1.0f);
    }
    wind->accumulated_time += frame_time;
    wind->scaled_accumulated_time += wind->scale64 * frame_time;
  }
}

struct Unk6eaf10;
void FUN_006eaf10(Unk6eaf10 *o);
void NuMemSet128(void *dst, u8 value, i32 count);

#include "nu3d/numtl.h"

// TCS layout, from saga-pc nu2api/nu3d/nudlist.h
typedef struct nusortpri_s {
  i32 sort_pri;                 // 0x00
  NUDISPLAYLISTITEM *items;     // 0x04
  struct nusortpri_s *sys_next; // 0x08
  u8 unknown_0c[0xc];
  u32 sort_flags;                         // 0x18
  struct nudisplay_list_s *display_scene; // 0x1c
  u16 nmtls;                              // 0x20
  u16 mtl_first;                          // 0x22
} NUSORTPRI;

typedef struct nudisplay_scene_view_s {
  u8 pad0[4];
  i32 item_count;           // 0x04
  NUDISPLAYLISTITEM *items; // 0x08
  u8 padc[4];
  u32 clip_count; // 0x10
  u8 pad14[0x14];
  f32 *fade_levels;     // 0x28
  f32 *far_clip_ranges; // 0x2c
  void *clip_used[2];   // 0x30
  u8 pad38[0x10];
  i8 *material_flags;             // 0x48
  u32 material_count;             // 0x4c
  NUMTL **display_materials;      // 0x50
  NUDISPLAYLIST **material_lists; // 0x54
  void *material_used[2];         // 0x58
  i32 sort_count;                 // 0x60
  NUSORTPRI *sort_pris;           // 0x64
  u8 pad68[0xc];
  u32 render_flags; // 0x74
  u8 pad78[8];
  void *local_state; // 0x80
} NUDISPLAY_LIST_VIEW;

f32 NuFloorF(f32 x);

// GLOBAL: LEGOBATMAN 0x00851018
extern f64 g_unk00851018;
// GLOBAL: LEGOBATMAN 0x00851088
extern f64 g_unk00851088;
// GLOBAL: LEGOBATMAN 0x0085ad50
extern f64 g_unk0085ad50;
// GLOBAL: LEGOBATMAN 0x00898298
extern f64 g_unk00898298;
// GLOBAL: LEGOBATMAN 0x008982a0
extern f64 g_unk008982a0;

// Vertex-colour/normal lookup: reads the 256x256 table at +0x40 (+0x44 in
// the twin below) bilinearly at the wrapped (a, b) position.
struct Unk71f3f0View {
  i32 slots[16];
  f32 *tab40;
  f32 *tab44;
  i32 idx;
  f32 scale;
  i32 pad50;
  f32 off;
};

// One cell holds x in its integer part and z in its fraction.
static __forceinline void Unk71f3f0Lookup(f32 *table, f32 *out, f32 u, f32 v) {
  nuvec_s c0, c1, c2, c3, r0, r1;
  f32 cell;
  f64 t, t2;
  i32 iy = (i32)(v * g_unk008982a0);
  i32 ix = (i32)(u * g_unk008982a0);
  f32 *p = table - (((iy << 8) + ix) << 2);
  cell = *p++;
  c0.x = NuFloorF(cell);
  c0.z = ((cell - c0.x) - g_unk00851018) * 2.0f;
  c0.x = c0.x * g_unk0085ad50 - g_unk00851088;
  cell = *p++;
  c1.x = NuFloorF(cell);
  c1.z = ((cell - c1.x) - g_unk00851018) * 2.0f;
  c1.x = c1.x * g_unk0085ad50 - g_unk00851088;
  cell = *p++;
  c2.x = NuFloorF(cell);
  c2.z = ((cell - c2.x) - g_unk00851018) * 2.0f;
  c2.x = c2.x * g_unk0085ad50 - g_unk00851088;
  cell = *p++;
  c3.x = NuFloorF(cell);
  c3.z = ((cell - c3.x) - g_unk00851018) * 2.0f;
  c3.x = c3.x * g_unk0085ad50 - g_unk00851088;
  t = u * g_unk00898298;
  f32 fu = t - NuFloorF(t);
  r0.x = c0.x * (1.0f - fu) + c1.x * fu;
  r0.z = c0.z * (1.0f - fu) + c1.z * fu;
  r1.x = c2.x * (1.0f - fu) + c3.x * fu;
  r1.z = c2.z * (1.0f - fu) + c3.z * fu;
  t2 = v * g_unk00898298;
  cell = t2 - NuFloorF(t2);
  ((nuvec_s *)out)->x = r0.x * (1.0f - cell) + r1.x * cell;
  ((nuvec_s *)out)->z = r0.z * (1.0f - cell) + r1.z * cell;
  out[1] = 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0071f3f0
void FUN_0071f3f0(Unk71f3f0View *obj, f32 *out, f32 a, f32 b) {
  if (obj != 0 && obj->idx >= 0 && obj->slots[obj->idx] >= 0) {
    f64 h = obj->scale * g_unk00851018;
    f32 u = (a + h) / obj->scale + obj->off;
    f32 v = (h + b) / obj->scale + obj->off;
    if (u >= 1.0f) {
      u = NuFmod(u, 1.0f);
    }
    if (v >= 1.0f) {
      v = NuFmod(v, 1.0f);
    }
    Unk71f3f0Lookup(obj->tab40, out, u, v);
    return;
  }
  out[0] = 0.0f;
  out[2] = 0.0f;
  out[1] = 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0071f6b0
void FUN_0071f6b0(Unk71f3f0View *obj, f32 *out, f32 a, f32 b) {
  if (obj != 0 && obj->idx >= 0 && obj->slots[obj->idx] >= 0) {
    f64 h = obj->scale * g_unk00851018;
    f32 u = (a + h) / obj->scale + obj->off;
    f32 v = (h + b) / obj->scale + obj->off;
    if (u >= 1.0f) {
      u = NuFmod(u, 1.0f);
    }
    if (v >= 1.0f) {
      v = NuFmod(v, 1.0f);
    }
    Unk71f3f0Lookup(obj->tab44, out, u, v);
    return;
  }
  out[0] = 0.0f;
  out[2] = 0.0f;
  out[1] = 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0071f970
void Unk_0071f970(void) {}

// GLOBAL: LEGOBATMAN 0x00b05ffc
extern u8 g_unk00b05ffc[];

// FUNCTION: LEGOBATMAN 0x0071f980
u8 *Unk_0071f980(void) { return g_unk00b05ffc; }

// FUNCTION: LEGOBATMAN 0x0071f990
static void ResetSceneBeforeFramePC(NUDISPLAY_LIST_VIEW *scene, i32 force) {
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
    NUDISPLAYLIST *list = scene->material_lists[i];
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

extern "C" void *memset(void *, int, unsigned int);
void Unk_006f1640(void);

// from saga nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071fa80
extern "C" void NuDisplayListCreate(NUDISPLAY_LIST_VIEW *scene, u32 *buffer,
                                    u32 end, i32 item_count, i32 material_count,
                                    i32 unused5, i32 unused6, i32 sort_count,
                                    i32 unused8, i32 allocate_materials) {
  i32 i;
  i32 used_size;
  NUDISPLAYLIST *lists;
  NUDISPLAYLISTITEM *first;
  *buffer = (*buffer + 15) & ~15u;
  scene->item_count = item_count;
  scene->items = (NUDISPLAYLISTITEM *)((*buffer + 15) & ~15u);
  *buffer = ((*buffer + 15) & ~15u) + item_count * sizeof(NUDISPLAYLISTITEM);
  scene->material_count = material_count;
  *buffer = (*buffer + 15) & ~15u;
  scene->display_materials = (NUMTL **)((*buffer + 15) & ~15u);
  *buffer = ((*buffer + 15) & ~15u) + material_count * sizeof(NUMTL *);
  scene->material_lists = (NUDISPLAYLIST **)((*buffer + 15) & ~15u);
  *buffer = ((*buffer + 15) & ~15u) + material_count * sizeof(NUDISPLAYLIST *);
  memset(scene->display_materials, 0, material_count * sizeof(NUMTL *));
  memset(scene->material_lists, 0, material_count * sizeof(NUDISPLAYLIST *));
  if (allocate_materials != 0) {
    u8 *materials = (u8 *)((*buffer + 15) & ~15u);
    *buffer = ((*buffer + 15) & ~15u) + material_count * 0x2c4;
    for (i = 0; i < material_count; ++i) {
      scene->display_materials[i] = (NUMTL *)(materials + i * 0x2c4);
    }
  }
  lists = (NUDISPLAYLIST *)((*buffer + 15) & ~15u);
  *buffer = ((*buffer + 15) & ~15u) + material_count * sizeof(*lists);
  memset(lists, 0, material_count * sizeof(*lists));
  first = (NUDISPLAYLISTITEM *)((*buffer + 15) & ~15u);
  *buffer = ((*buffer + 15) & ~15u) + material_count * sizeof(*first);
  memset(first, 0, material_count * sizeof(*first));
  for (i = 0; i < material_count; ++i) {
    scene->material_lists[i] = lists;
    lists->state = (struct nurndrlibstate_s *)((*buffer + 3) & ~3u);
    *buffer = ((*buffer + 3) & ~3u) + 0x24;
    lists->first = &first[i];
    FUN_006eaf10((Unk6eaf10 *)lists->state);
    ++lists;
  }
  scene->local_state = NULL;
  for (i = 0; (u32)i < scene->material_count; ++i) {
    NUDISPLAYLISTITEM *item = scene->material_lists[i]->first;
    item->type = NUDLIST_NEXT;
    item->next = NULL;
    item->id = NUDLISTITEM_JUMP;
  }
  used_size = (((material_count + 7) / 8) / 16 + 1) * 16;
  scene->material_used[0] = (void *)((*buffer + 15) & ~15u);
  *buffer = ((*buffer + 15) & ~15u) + used_size;
  scene->material_used[1] = (void *)((*buffer + 15) & ~15u);
  *buffer = ((*buffer + 15) & ~15u) + used_size;
  scene->sort_count = sort_count;
  scene->sort_pris = (NUSORTPRI *)*buffer;
  *buffer += sort_count * sizeof(NUSORTPRI);
  memset(scene->sort_pris, 0, sort_count * sizeof(NUSORTPRI));
  for (i = 0; i < sort_count; ++i) {
    scene->sort_pris[i].display_scene = (struct nudisplay_list_s *)scene;
    scene->sort_pris[i].nmtls = 0;
    scene->sort_pris[i].mtl_first = 0;
  }
  ((void (*)(NUDISPLAY_LIST_VIEW *, u32 *, u32))Unk_006f1640)(scene, buffer,
                                                              end);
  ResetSceneBeforeFramePC(scene, 1);
}

// FUNCTION: LEGOBATMAN 0x0071fce0
void __fastcall DisplayInsertSortPC(NUDISPLAYSORTNODE *node) {
  NUDISPLAYSORTNODE *head = g_unk029f452c;
  NUDISPLAYSORTNODE *prev = NULL;
  NUDISPLAYSORTNODE *cur = head;

  if (head == NULL) {
    g_unk029f452c = node;
    node->next = NULL;
    g_unk029f4528++;
    return;
  }
  do {
    if (cur->key >= node->key) {
      break;
    }
    prev = cur;
    cur = cur->next;
  } while (cur != NULL);
  if (prev == NULL) {
    node->next = head;
    g_unk029f4528++;
    g_unk029f452c = node;
    return;
  }
  node->next = cur;
  prev->next = node;
  g_unk029f4528++;
}

struct MtlView74 {
  char pad0[0x74];
  i16 texture_id;
};
struct MtlCursor {
  u8 *addr;
};
// GLOBAL: LEGOBATMAN 0x009a7264
static i32 g_unk009a7264 = 8;
extern "C" {
void FUN_006f15e0(void *, i32);
void FUN_006f15f0(void *, i32);
void NuDisplayListAddMaterialState(void *, void *);
void FUN_006f1620(void *, void *);
void FUN_006f1630(void *, void *);
}

static void Nu3dIncludesItemSetNext(NUDISPLAYLISTITEM *item, void *next) {
  item->next = next;
}

static void Nu3dIncludesItemSetOp(NUDISPLAYLISTITEM *item, u8 op) {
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

static void Nu3dIncludesItemInit(NUDISPLAYLISTITEM *item, u8 type, u8 op,
                                 void *next) {
  item->type = type;
  Nu3dIncludesItemSetNext(item, next);
  Nu3dIncludesItemSetOp(item, op);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071fd40
static void DisplayRemoveSortPC(NUSORTPRI *sort) {
  NUSORTPRI *previous = NULL;
  NUSORTPRI *current = (NUSORTPRI *)g_unk029f452c;
  while (current != sort) {
    previous = current;
    current = current->sys_next;
  }
  if (previous == NULL) {
    g_unk029f452c = (NUDISPLAYSORTNODE *)current->sys_next;
  } else {
    previous->sys_next = current->sys_next;
  }
  --g_unk029f4528;
}

// Keeps DisplayRemoveSortPC alive and static until its callers use it.
void Unk_InlineUser_0071fd40(NUSORTPRI *a, NUSORTPRI *b) {
  DisplayRemoveSortPC(a);
  DisplayRemoveSortPC(b);
}

// FUNCTION: LEGOBATMAN 0x0071fd80
NUDISPLAYLISTITEM *NuDisplayListCreateMtlDlist(NUDISPLAYLISTITEM *unused,
                                               MtlView74 *material,
                                               MtlCursor *cursor, u8 *end) {
  NUDISPLAYLISTITEM *items = (NUDISPLAYLISTITEM *)cursor->addr;
  MtlView74 *view = material;
  cursor->addr += 0x80;
  Nu3dIncludesItemInit(&items[0], 0x85, 1, items + g_unk009a7264 - 1);
  FUN_006f15e0(items + 1, view->texture_id);
  FUN_006f15f0(items + 2, view->texture_id);
  NuDisplayListAddMaterialState(items + 3, material);
  FUN_006f1620(items + 4, material);
  FUN_006f1630(items + 5, material);
  items[6].next = items + g_unk009a7264 - 1;
  items[6].type = 0x8b;
  items[6].id = 1;
  Nu3dIncludesItemInit(&items[7], 0x84, 4, NULL);
  return items;
}

// FUNCTION: LEGOBATMAN 0x0071fe20
extern "C" void NuDisplayListBeginCriticalSection() {
  NuThreadCriticalSectionBegin(g_unk029f45f4);
}

// FUNCTION: LEGOBATMAN 0x0071fe30
extern "C" void NuDisplayListEndCriticalSection() {
  NuThreadCriticalSectionEnd(g_unk029f45f4);
}

extern i32 g_unk029f44ac;
extern NUMTL **g_unk029f44b0;
void Unk_006fceb0(void);

// FUNCTION: LEGOBATMAN 0x0071fe40
void NuDisplayListCreateMtl(NUMTL *material) {
  NuThreadCriticalSectionBegin(g_unk029f45f4);
  if (g_unk029f44ac == 0x80) {
    Unk_006fceb0();
    return;
  }
  g_unk029f44b0[g_unk029f44ac++] = material;
  NuThreadCriticalSectionEnd(g_unk029f45f4);
}

struct nudisplay_list_s {
  u8 unknown_00[0x50];
  NUMTL **display_materials; // 0x50
  u8 unknown_54[0x60 - 0x54];
  i32 sort_count;       // 0x60
  NUSORTPRI *sort_pris; // 0x64
};

struct Unk71fe90Obj {
  char pad0[0x3c];
  i32 flag;
};
extern u32 g_unk029f4468;
extern Unk71fe90Obj **g_unk029f446c;
extern u32 g_unk029f44b4;
extern Unk71fe90Obj **g_unk029f44b8;
void Unk_006fceb0(void);
#define Unk006fceb0Ret() ((i32 (*)(void))Unk_006fceb0)()

// FUNCTION: LEGOBATMAN 0x0071fe90
void NuDisplayListDestroyMtl(Unk71fe90Obj *obj) {
  u32 index;
  i32 found = -1;
  NuThreadCriticalSectionBegin(g_unk029f45f4);
  if (obj->flag == 0) {
    NuThreadCriticalSectionEnd(g_unk029f45f4);
    return;
  }
  for (index = 0; index < g_unk029f4468; ++index) {
    if (g_unk029f446c[index] == obj) {
      found = (i32)index;
      break;
    }
  }
  if (found == -1) {
    NuThreadCriticalSectionEnd(g_unk029f45f4);
    return;
  }
  if (g_unk029f44b4 == 0x80) {
    Unk_006fceb0();
    NuThreadCriticalSectionEnd(g_unk029f45f4);
    return;
  }
  g_unk029f44b8[g_unk029f44b4] = obj;
  g_unk029f44b4++;
  NuThreadCriticalSectionEnd(g_unk029f45f4);
}

struct DLNode71ff40 {
  u8 op;
  u8 b;
  u8 pad[2];
  void *arg;
  u8 pad2[8];
};

struct DLState71ff40 {
  void *cur;
  i32 val;
};

struct DLCtx71ff40 {
  char pad0[8];
  DLState71ff40 *st;
  char pad1[8];
  DLNode71ff40 *last;
};

struct DLMtl71ff40 {
  char pad[0x74];
  i16 id;
};

extern char **g_unk029f3d18;

// FUNCTION: LEGOBATMAN 0x0071ff40
void FUN_0071ff40(DLCtx71ff40 *ctx, DLMtl71ff40 *mtl) {
  if (mtl == ctx->st->cur) {
    return;
  }
  *g_unk029f3d18 = (char *)(((u32)*g_unk029f3d18 + 15) & ~15);
  char **g = g_unk029f3d18;
  ctx->last->arg = *g;
  char *base;
  if (mtl->id > 0 && mtl->id != ctx->st->val) {
    base = *g;
    *g = base + 0x60;
    ((DLNode71ff40 *)base)->op = 0x87;
    ((DLNode71ff40 *)base)->arg = 0;
    ((DLNode71ff40 *)base)->b = 0;
    base += 0x10;
    ((DLNode71ff40 *)base)->op = 0x87;
    ((DLNode71ff40 *)base)->arg = 0;
    ((DLNode71ff40 *)base)->b = 0;
    i32 id = mtl->id;
    base += 0x10;
    ctx->st->val = id;
  } else {
    base = *g;
    *g = base + 0x40;
  }
  DLNode71ff40 *p = (DLNode71ff40 *)base;
  p->op = 0x80;
  p->arg = mtl;
  p->b = 3;
  p++;
  p->op = 0x87;
  p->arg = 0;
  p->b = 0;
  p++;
  p->op = 0x87;
  p->arg = 0;
  p->b = 0;
  p++;
  p->op = 0x8d;
  p->arg = 0;
  p->b = 1;
  ctx->last = p;
  ctx->st->cur = mtl;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00720000
extern "C" void
NuDisplayListRecalculateMaterialStartsPC(struct nudisplay_list_s *scene) {
  i32 total = 0;
  i32 i;
  i32 j;
  for (i = 0; i < scene->sort_count; ++i) {
    total += scene->sort_pris[i].nmtls;
  }
  for (i = 0; i < scene->sort_count; ++i) {
    NUSORTPRI *sort = &scene->sort_pris[i];
    if (sort->nmtls != 0) {
      for (j = 0; j < total; ++j) {
        NUMTL *material = scene->display_materials[j];
        i32 key = material->sort_layer * 131072 + material->sort_priority;
        if (key == sort->sort_pri) {
          scene->sort_pris[i].mtl_first = (u16)j;
          break;
        }
      }
    }
  }
}

extern NUDISPLAY_LIST_VIEW g_unk029f441c;
extern i32 g_unk029f44ac;
extern NUMTL **g_unk029f44b0;
extern u8 *g_unk029f44bc;
extern u32 g_unk029f44c0;
extern u32 g_unk029f44c4;
extern u8 *g_unk029f44c8;
extern u8 *g_unk029f44cc;
extern i32 g_unk009a7268;
static i32 g_unk009a726c = 7;

// from saga-pc nu2api/nu3d_includes.cpp
// STUB: LEGOBATMAN 0x007200b0
void FUN_007200b0(void) {
  NUDISPLAY_LIST_VIEW *scene = &g_unk029f441c;
  if (g_unk029f44ac == 0 && (i32)g_unk029f44b4 == 0) {
    return;
  }
  for (i32 queued = 0; queued < (i32)g_unk029f44b4; ++queued) {
    NUMTL *material = ((NUMTL **)g_unk029f44b8)[queued];
    NUDISPLAYLISTITEM *items;
    NUSORTPRI *sort;
    i32 index;
    i32 key;
    i32 sort_index;
    i32 i;
    i32 count;
    i32 found;
    if (material->display_list == NULL) {
      continue;
    }
    index = -1;
    for (i = 0; i < (i32)scene->material_count; ++i) {
      if (scene->display_materials[i] == material) {
        index = i;
        break;
      }
    }
    if (index == -1) {
      continue;
    }
    if (--g_unk029f44bc[index] > 0) {
      continue;
    }
    key = material->sort_layer * 131072 + material->sort_priority;
    sort_index = -1;
    for (i = 0; i < scene->sort_count; ++i) {
      if (scene->sort_pris[i].sort_pri == key) {
        sort_index = i;
      }
    }
    items = material->display_list->mtl_item;
    found = 1;
    if (scene->sort_pris[sort_index].items == items) {
      scene->sort_pris[sort_index].items =
          (NUDISPLAYLISTITEM *)items[g_unk009a726c].next;
    } else {
      count = scene->sort_pris[sort_index].nmtls;
      found = 0;
      for (i = 0; i < count; ++i) {
        NUDISPLAYLISTITEM *previous =
            (scene->display_materials[scene->sort_pris[sort_index].mtl_first +
                                      i])
                ->display_list->mtl_item;
        if (previous[g_unk009a726c].next == items) {
          previous[g_unk009a726c].next = items[g_unk009a726c].next;
          found = 1;
          break;
        }
      }
    }
    if (found) {
      items[g_unk009a726c].id = 4;
      items[g_unk009a726c].next = NULL;
      items[g_unk009a726c].type = 0x84;
    }
    for (i = 0; i < (i32)scene->material_count; ++i) {
      if (g_unk029f44cc[i] != 0 &&
          items == (NUDISPLAYLISTITEM *)(g_unk029f44c4 + (u32)i * 0x80)) {
        g_unk029f44cc[i] = 0;
        break;
      }
    }
    if (--scene->sort_pris[sort_index].nmtls == 0) {
      NUSORTPRI *previous = NULL;
      NUSORTPRI *current = (NUSORTPRI *)g_unk029f452c;
      sort = &scene->sort_pris[sort_index];
      while (current != sort) {
        previous = current;
        current = current->sys_next;
      }
      if (previous == NULL) {
        g_unk029f452c = (NUDISPLAYSORTNODE *)sort->sys_next;
      } else {
        previous->sys_next = sort->sys_next;
      }
      --g_unk029f4528;
      for (i = sort_index; i < scene->sort_count - 1; ++i) {
        scene->sort_pris[i] = scene->sort_pris[i + 1];
      }
      --scene->sort_count;
    }
    {
      NUDISPLAYLIST *removed = scene->material_lists[index];
      for (i = index; i < (i32)scene->material_count - 1; ++i) {
        scene->display_materials[i] = scene->display_materials[i + 1];
        scene->material_lists[i] = scene->material_lists[i + 1];
        g_unk029f44bc[i] = g_unk029f44bc[i + 1];
      }
      scene->material_lists[scene->material_count - 1] = removed;
      g_unk029f44bc[scene->material_count - 1] = 0;
    }
    for (i = 0; i < (i32)scene->material_count; ++i) {
      if (g_unk029f44bc[i] != 0) {
        NUMTL *used = scene->display_materials[i];
        used->display_list->material_id = i;
      }
    }
    NuDisplayListRecalculateMaterialStartsPC((struct nudisplay_list_s *)scene);
    material->display_list = NULL;
  }
  g_unk029f44b4 = 0;
  for (i32 queued = 0; queued < g_unk029f44ac; ++queued) {
    NUMTL *material = g_unk029f44b0[queued];
    NUDISPLAYLIST *unused;
    NUDISPLAYLISTITEM *items;
    MtlCursor cursor;
    i32 index;
    i32 insert;
    i32 stream_index;
    i32 key;
    i32 sort_index;
    i32 i;
    index = -1;
    for (i = 0; i < (i32)scene->material_count; ++i) {
      if (scene->display_materials[i] == material) {
        index = i;
        break;
      }
    }
    if (index != -1) {
      ++g_unk029f44bc[index];
      continue;
    }
    for (i = 0; i < (i32)scene->material_count; ++i) {
      if (g_unk029f44bc[i] == 0) {
        index = i;
        break;
      }
    }
    if (index == -1) {
      Unk_006fceb0();
      continue;
    }
    stream_index = -1;
    for (i = 0; i < (i32)scene->material_count; ++i) {
      if (g_unk029f44cc[i] == 0) {
        g_unk029f44cc[i] = 1;
        stream_index = i;
        break;
      }
    }
    key = material->sort_layer * 131072 + material->sort_priority;
    sort_index = -1;
    for (i = 0; i < scene->sort_count; ++i) {
      if (scene->sort_pris[i].sort_pri == key) {
        sort_index = i;
      }
    }
    insert = -1;
    for (i = 0; i < (i32)scene->material_count; ++i) {
      if (g_unk029f44bc[i] != 0) {
        NUMTL *other = scene->display_materials[i];
        if (key <= other->sort_layer * 131072 + other->sort_priority) {
          insert = i;
          break;
        }
      }
    }
    if (insert == -1) {
      insert = index;
    }
    unused = scene->material_lists[scene->material_count - 1];
    for (i = (i32)scene->material_count - 2; i >= insert; --i) {
      scene->display_materials[i + 1] = scene->display_materials[i];
      scene->material_lists[i + 1] = scene->material_lists[i];
      g_unk029f44bc[i + 1] = g_unk029f44bc[i];
    }
    scene->material_lists[insert] = unused;
    g_unk029f44bc[insert] = 0;
    for (i = 0; i < (i32)scene->material_count; ++i) {
      if (g_unk029f44bc[i] != 0) {
        (scene->display_materials[i])->display_list->material_id = i;
      }
    }
    g_unk029f44bc[insert] = 1;
    material->display_list = scene->material_lists[insert];
    cursor.addr = (u8 *)(g_unk029f44c4 + (stream_index << 7));
    items = NuDisplayListCreateMtlDlist(material->display_list->mtl_item,
                                        (MtlView74 *)material, &cursor,
                                        g_unk029f44c8);
    scene->display_materials[insert] = material;
    material->display_list->mtl_item = items;
    material->display_list->dynamic_geometry = items + g_unk009a7268;
    material->display_list->scene = (struct nudisplay_list_s *)scene;
    material->display_list->material_id = insert;
    if (sort_index != -1) {
      if (insert != 0 &&
          scene->display_materials[insert - 1]->sort_layer * 131072 +
                  scene->display_materials[insert - 1]->sort_priority ==
              key) {
        NUDISPLAYLISTITEM *anchor =
            (scene->display_materials[insert - 1])->display_list->mtl_item;
        items[g_unk009a726c].type = NUDLIST_NEXT;
        items[g_unk009a726c].next = anchor[g_unk009a726c].next;
        items[g_unk009a726c].id = NUDLISTITEM_JUMP;
        anchor[g_unk009a726c].next = items;
      } else {
        NUDISPLAYLISTITEM *head = scene->sort_pris[sort_index].items;
        items[g_unk009a726c].type = NUDLIST_NEXT;
        items[g_unk009a726c].next = head;
        items[g_unk009a726c].id = NUDLISTITEM_JUMP;
        scene->sort_pris[sort_index].items = items;
      }
    } else {
      sort_index = scene->sort_count;
      if (sort_index >= 0x80) {
        Unk_006fceb0();
      }
      scene->sort_pris[sort_index].sort_pri = key;
      scene->sort_pris[sort_index].items = items;
      scene->sort_pris[sort_index].sort_flags = g_unk029f44c0;
      scene->sort_pris[sort_index].nmtls = 0;
      DisplayInsertSortPC((NUDISPLAYSORTNODE *)&scene->sort_pris[sort_index]);
      ++scene->sort_count;
    }
    ++scene->sort_pris[sort_index].nmtls;
    NuDisplayListRecalculateMaterialStartsPC((struct nudisplay_list_s *)scene);
  }
  g_unk029f44ac = 0;
}

extern "C" f32 NuFsqrt(f32 f);

struct Unk720790Entry {
  char pad0[8];
  i32 count;
};
extern Unk720790Entry *g_unk029f4594[];

// FUNCTION: LEGOBATMAN 0x00720790
bool IsUnk720790Positive(i32 index) { return g_unk029f4594[index]->count > 0; }

// FUNCTION: LEGOBATMAN 0x007207b0
void Unk_007207b0(void) {}

// FUNCTION: LEGOBATMAN 0x007207c0
void Unk_007207c0(void) {}

extern i32 g_unk029f4018;
extern NUDISPLAY_LIST_VIEW *g_unk029f401c[];
extern i32 g_unk029f4640;
extern u8 *g_unk029f45f8;
struct NuDisplayScene;
void NuDisplaySceneAddPS(NuDisplayScene *scene);

struct Unk720810Node {
  i32 key;
  char pad4[0x20];
};
struct Unk720810Obj {
  char pad0[0x12c];
  u32 f12c;
};
struct Unk720810Tail {
  char pad0[0xc];
  u8 *next;
};
struct Unk720810Scene {
  char pad0[0x10];
  i32 f10;
  char pad14[0x60 - 0x14];
  i32 node_count;
  Unk720810Node *nodes;
  i32 f68;
  char pad6c[0x74 - 0x6c];
  u32 f74;
  Unk720810Obj *f78;
  char pad7c[0x8c - 0x7c];
  Unk720810Tail *f8c;
};

// FUNCTION: LEGOBATMAN 0x007207d0
void FUN_007207d0(NUDISPLAY_LIST_VIEW *sc, u32 *p) {
  Unk720810Scene *scene = (Unk720810Scene *)sc;
  Unk720810Obj *o = scene->f78;
  i32 size = (scene->f10 + 7) / 8;

  o->f12c = (*p + 0x7f) & ~0x7f;
  *p = ((*p + 0x7f) & ~0x7f) + size;
}

// FUNCTION: LEGOBATMAN 0x00720810
void FUN_00720810(NUDISPLAY_LIST_VIEW *sc, u32 *p) {
  Unk720810Scene *scene = (Unk720810Scene *)sc;
  Unk720810Obj *o;
  i32 t;
  NuThreadCriticalSectionBegin(g_unk029f45f4);
  i32 n = g_unk029f4018;
  if (n >= 0x100)
    n = Unk006fceb0Ret();
  g_unk029f401c[n] = (NUDISPLAY_LIST_VIEW *)scene;
  *(volatile i32 *)&g_unk029f4018 += 1;
  ResetSceneBeforeFramePC((NUDISPLAY_LIST_VIEW *)scene, 1);
  for (i32 i = 0; i < scene->node_count; i++) {
    if (g_unk029f4640 != 0)
      scene->nodes[i].key += g_unk029f4640 << 17;
    DisplayInsertSortPC((NUDISPLAYSORTNODE *)&scene->nodes[i]);
  }
  if (scene->f8c) {
    scene->f8c->next = g_unk029f45f8;
    g_unk029f45f8 = (u8 *)scene->f8c;
  }
  t = (scene->f10 + 7) / 8;
  scene->f74 &= 0xffffdfef;
  o = scene->f78;
  scene->f68 = 0;
  o->f12c = (*p + 0x7f) & 0xffffff80;
  *p = t + ((*p + 0x7f) & 0xffffff80);
  NuDisplaySceneAddPS((NuDisplayScene *)scene);
  NuThreadCriticalSectionEnd(g_unk029f45f4);
}

void Unk_006f1b50(void *scene);
// Empty varargs diagnostic hook (0x006fced0): VC8 sees that it clobbers
// nothing.
static void Unk_006fced0(...) {}
void Unk_HookUser_006fced0(void *p) { Unk_006fced0(p); }
struct Unk720900Link {
  char pad0[0xc];
  Unk720900Link *next;
};
struct Unk720900Scene {
  i32 f0;
  char pad4[0x5c];
  i32 node_count;
  u8 *nodes;
  char pad68[0x8c - 0x68];
  Unk720900Link *f8c;
};

struct Unk720900Views {
  i32 count;
  NUDISPLAY_LIST_VIEW *views[0x100];
};

// FUNCTION: LEGOBATMAN 0x00720900
void FUN_00720900(NUDISPLAY_LIST_VIEW *sc) {
  Unk720900Scene *scene = (Unk720900Scene *)sc;
  i32 removed = 0;
  if (sc != NULL) {
    NuThreadCriticalSectionBegin(g_unk029f45f4);
    Unk_006f1b50(sc);
    Unk720900Views *list = (Unk720900Views *)&g_unk029f4018;
    i32 found = 0;
    i32 i;
    for (i = 0; i < list->count; i++) {
      if (list->views[i] == sc) {
        found = 1;
        Unk_006fced0(scene->f0);
        break;
      }
    }
    if (!found) {
      Unk_006fceb0();
      for (;;) {
      }
    }
    for (i = 0; i < scene->node_count; i++) {
      NUDISPLAYSORTNODE *target =
          (NUDISPLAYSORTNODE *)&((char (*)[0x24])scene->nodes)[i];
      NUDISPLAYSORTNODE *prev = NULL;
      NUDISPLAYSORTNODE *cur = g_unk029f452c;
      while (cur != target) {
        prev = cur;
        cur = cur->next;
      }
      if (prev == NULL)
        g_unk029f452c = cur->next;
      else
        prev->next = cur->next;
      g_unk029f4528 -= 1;
    }
    Unk720900Link *l = scene->f8c;
    if (l != NULL) {
      Unk720900Link *q = (Unk720900Link *)g_unk029f45f8;
      if (q == l) {
        g_unk029f45f8 = (u8 *)l->next;
      } else {
        if (q->next != l) {
          do {
            q = q->next;
          } while (q->next != l);
        }
        q->next = q->next->next;
      }
    }
    // The count and the views are one object in the original: storing a view
    // may change the count.
    for (i32 j = 0; j < list->count; j++) {
      list->views[j - removed] = list->views[j];
      if (list->views[j] == sc)
        removed++;
    }
    if (removed != 0)
      list->count -= 1;
    NuThreadCriticalSectionEnd(g_unk029f45f4);
  }
}

#define NU_FABS_STORE(destination, source)                                     \
  do {                                                                         \
    union {                                                                    \
      f32 value;                                                               \
      u32 bits;                                                                \
    } storage;                                                                 \
    u32 bits;                                                                  \
    storage.value = (source);                                                  \
    bits = storage.bits;                                                       \
    bits &= 0x7fffffff;                                                        \
    storage.bits = bits;                                                       \
    (destination) = storage.value;                                             \
  } while (0)

#include "numath/numtx.h"
#include "numath/nuvec4.h"

struct Unk720f40Disp {
  char pad0[0x40];
  NUMTX mtx;
  f32 min_x, min_y, min_z;
  f32 padsix;
  f32 max_x, max_y, max_z;
  char pad9c[0xc0 - 0x9c];
  i32 ix;
  NUMTX *override;
};

struct Unk720f40Inst {
  char pad0[0x40];
  struct {
    char pad0[0x48];
    NUMTX *m;
  } *mtx;
};

struct Unk720f40List {
  char pad0[0x44];
  NUVEC4 *clip;
  char pad48[0x74 - 0x48];
  u32 render_flags;
};

struct Unk720f40Scene {
  char pad0[0x110];
  Unk720f40List *list;
};

struct Unk720f40Special {
  Unk720f40Scene *scene;
  Unk720f40Inst *inst;
  Unk720f40Disp *disp;
};

void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);
void FUN_006f1bc0(Unk720f40Special *special, NUMTX *m);

static __declspec(noinline) void Unk720f40Abs(NUVEC4 *destination,
                                              NUVEC4 *source) {
  NU_FABS_STORE(destination->x, source->x);
  NU_FABS_STORE(destination->y, source->y);
  NU_FABS_STORE(destination->z, source->z);
  NU_FABS_STORE(destination->w, source->w);
}

void NuVecMin(nuvec_s *dst, nuvec_s *a, nuvec_s *b);
void NuVecMax(nuvec_s *dst, nuvec_s *a, nuvec_s *b);

// from saga nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00720a30
void xxxNuDisplayListUpdateSpecial(Unk720f40Special *special) {
  Unk720f40List *scene = special->scene->list;
  Unk720f40Disp *display = special->disp;
  NUMTX *src;
  if (special->inst) {
    src = special->inst->mtx->m;
    if (src == 0)
      src = (NUMTX *)special->inst->mtx;
  } else if (display) {
    src = display->override;
    if (src == (NUMTX *)-1 || src == 0)
      src = &display->mtx;
  } else {
    src = 0;
  }
  NUMTX matrix = *src;
  NUVEC4 corners[8];
  NUVEC4 maximum;
  NUVEC4 minimum;

  corners[0].x = display->min_x;
  corners[0].y = display->min_y;
  corners[0].z = display->min_z;
  corners[1].x = display->max_x;
  corners[1].y = display->max_y;
  corners[1].z = display->max_z;
  corners[2].x = display->min_x;
  corners[2].y = display->min_y;
  corners[2].z = display->max_z;
  corners[3].x = display->max_x;
  corners[3].y = display->max_y;
  corners[3].z = display->min_z;
  corners[4].x = display->min_x;
  corners[4].y = display->max_y;
  corners[4].z = display->min_z;
  corners[5].x = display->min_x;
  corners[5].y = display->max_y;
  corners[5].z = display->max_z;
  corners[6].x = display->max_x;
  corners[6].y = display->min_y;
  corners[6].z = display->min_z;
  corners[7].x = display->max_x;
  corners[7].y = display->min_y;
  corners[7].z = display->max_z;
  NuVecMtxTransform((nuvec_s *)&corners[0], (nuvec_s *)&corners[0], &matrix);
  NuVecMtxTransform((nuvec_s *)&corners[1], (nuvec_s *)&corners[1], &matrix);
  NuVecMtxTransform((nuvec_s *)&corners[2], (nuvec_s *)&corners[2], &matrix);
  NuVecMtxTransform((nuvec_s *)&corners[3], (nuvec_s *)&corners[3], &matrix);
  NuVecMtxTransform((nuvec_s *)&corners[4], (nuvec_s *)&corners[4], &matrix);
  NuVecMtxTransform((nuvec_s *)&corners[5], (nuvec_s *)&corners[5], &matrix);
  NuVecMtxTransform((nuvec_s *)&corners[6], (nuvec_s *)&corners[6], &matrix);
  NuVecMtxTransform((nuvec_s *)&corners[7], (nuvec_s *)&corners[7], &matrix);
  NuVecMin((nuvec_s *)&minimum, (nuvec_s *)&corners[0], (nuvec_s *)&corners[1]);
  NuVecMin((nuvec_s *)&minimum, (nuvec_s *)&minimum, (nuvec_s *)&corners[2]);
  NuVecMin((nuvec_s *)&minimum, (nuvec_s *)&minimum, (nuvec_s *)&corners[3]);
  NuVecMin((nuvec_s *)&minimum, (nuvec_s *)&minimum, (nuvec_s *)&corners[4]);
  NuVecMin((nuvec_s *)&minimum, (nuvec_s *)&minimum, (nuvec_s *)&corners[5]);
  NuVecMin((nuvec_s *)&minimum, (nuvec_s *)&minimum, (nuvec_s *)&corners[6]);
  NuVecMin((nuvec_s *)&minimum, (nuvec_s *)&minimum, (nuvec_s *)&corners[7]);
  NuVecMax((nuvec_s *)&maximum, (nuvec_s *)&corners[0], (nuvec_s *)&corners[1]);
  NuVecMax((nuvec_s *)&maximum, (nuvec_s *)&maximum, (nuvec_s *)&corners[2]);
  NuVecMax((nuvec_s *)&maximum, (nuvec_s *)&maximum, (nuvec_s *)&corners[3]);
  NuVecMax((nuvec_s *)&maximum, (nuvec_s *)&maximum, (nuvec_s *)&corners[4]);
  NuVecMax((nuvec_s *)&maximum, (nuvec_s *)&maximum, (nuvec_s *)&corners[5]);
  NuVecMax((nuvec_s *)&maximum, (nuvec_s *)&maximum, (nuvec_s *)&corners[6]);
  NuVecMax((nuvec_s *)&maximum, (nuvec_s *)&maximum, (nuvec_s *)&corners[7]);
  if ((scene->render_flags & 0x4000) != 0) {
    NUVEC4 center;
    __declspec(align(16)) NUVEC4 extent;
    center.x = minimum.x + maximum.x;
    center.y = minimum.y + maximum.y;
    center.z = minimum.z + maximum.z;
    center.x *= 0.5f;
    center.y *= 0.5f;
    center.z *= 0.5f;
    extent.x = maximum.x - minimum.x;
    extent.y = maximum.y - minimum.y;
    extent.z = maximum.z - minimum.z;
    extent.x *= 0.5f;
    extent.y *= 0.5f;
    extent.z *= 0.5f;
    center.w = NuFsqrt(extent.y + extent.x + extent.z);
    scene->clip[display->ix * 2] = center;
    scene->clip[display->ix * 2 + 1] = extent;
  } else {
    scene->clip[display->ix * 2] = minimum;
    scene->clip[display->ix * 2 + 1] = maximum;
  }
  FUN_006f1bc0(special, &matrix);
}

// FUNCTION: LEGOBATMAN 0x00720f40
void NuDisplayListUpdateSpecial(Unk720f40Special *special) {
  Unk720f40Disp *display = special->disp;
  Unk720f40List *display_scene = special->scene->list;
  NUMTX *src;
  if (special->inst) {
    src = special->inst->mtx->m;
    if (src == 0)
      src = (NUMTX *)special->inst->mtx;
  } else if (display) {
    src = display->override;
    if (src == (NUMTX *)-1 || src == 0)
      src = &display->mtx;
  } else {
    src = 0;
  }
  NUMTX draw_matrix = *src;
  NUVEC4 extent;
  __declspec(align(16)) NUVEC4 center;
  NUMTX absolute;

  extent.x = display->max_x - display->min_x;
  extent.y = display->max_y - display->min_y;
  extent.z = display->max_z - display->min_z;
  extent.x *= 0.5;
  extent.y *= 0.5;
  extent.z *= 0.5;
  center.x = display->max_x + display->min_x;
  center.y = display->max_y + display->min_y;
  center.z = display->max_z + display->min_z;
  center.x *= 0.5;
  center.y *= 0.5;
  center.z *= 0.5;

  NU_FABS_STORE(absolute.m00, draw_matrix.m00);
  NU_FABS_STORE(absolute.m01, draw_matrix.m01);
  NU_FABS_STORE(absolute.m02, draw_matrix.m02);
  Unk720f40Abs((NUVEC4 *)&absolute.m10, (NUVEC4 *)&draw_matrix.m10);
  Unk720f40Abs((NUVEC4 *)&absolute.m20, (NUVEC4 *)&draw_matrix.m20);
  f32 extent_x = absolute.m00 * extent.x + absolute.m10 * extent.y +
                 absolute.m20 * extent.z;
  f32 extent_y = absolute.m01 * extent.x + absolute.m11 * extent.y +
                 absolute.m21 * extent.z;
  extent.z = absolute.m02 * extent.x + absolute.m12 * extent.y +
             absolute.m22 * extent.z;
  extent.x = extent_x;
  extent.y = extent_y;
  NuVecMtxTransform((nuvec_s *)&center, (nuvec_s *)&center, &draw_matrix);
  center.w = NuFsqrt(extent.x + extent.y + extent.z);
  if ((display_scene->render_flags & 0x4000) != 0) {
    display_scene->clip[display->ix * 2] = center;
    display_scene->clip[display->ix * 2 + 1] = extent;
  } else {
    NUVEC4 maximum;
    maximum.x = center.x + extent.x;
    maximum.y = center.y + extent.y;
    maximum.z = center.z + extent.z;
    extent.x = center.x - extent.x;
    extent.y = center.y - extent.y;
    extent.z = center.z - extent.z;
    display_scene->clip[display->ix * 2] = extent;
    display_scene->clip[display->ix * 2 + 1] = maximum;
  }
  FUN_006f1bc0(special, &draw_matrix);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00721270
f32 DisplaySceneDistanceFadePC(f32 distance, f32 start, f32 end) {
  f32 alpha;
  if (end > start) {
    alpha = 1.0f;
    if (distance > start * start) {
      alpha = (end - NuFsqrt(distance)) / (end - start);
      if (alpha < 0.0f) {
        alpha = 0.0f;
      }
    }
  } else {
    alpha = 0.0f;
    if (distance > end * end) {
      alpha = (NuFsqrt(distance) - end) / (start - end);
      if (alpha > 1.0f) {
        alpha = 1.0f;
      }
    }
  }
  return alpha;
}

extern volatile i32 g_unk00adf6fc;
extern i32 g_unk029f4018;
extern NUDISPLAY_LIST_VIEW *g_unk029f401c[];
extern NUDISPLAY_LIST_VIEW g_unk029f441c;
extern i32 g_unk029f4530;
void FUN_006eb8a0(void);

struct Unk7216d0Node {
  char pad0[8];
  Unk7216d0Node *next;
  char padc[8];
  u32 flags;
};
struct Unk7216d0Scene {
  char pad0[0x78];
  struct Unk7216d0Sub *sub;
};
struct Unk7216d0Sub {
  char pad0[0x44];
  i32 f44;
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

extern void FUN_006f1c80(void *a, void *b, f32 v);

// FUNCTION: LEGOBATMAN 0x00721340
void FUN_00721340(NUDISPLAY_LIST_VIEW *scene) {
  i32 i;
  for (i = 0; i < (i32)scene->clip_count; ++i) {
    if (scene->fade_levels[i] != 0.0f) {
      scene->fade_levels[i] = 99999.0f;
    }
  }
}

struct Unk007213b0Data {
  char pad0[0x12c];
  u8 *bits;
};
struct Unk007213b0Obj {
  char pad0[0x10];
  i32 count;
  char pad14[0x64];
  Unk007213b0Data *data; // 0x78
};

// FUNCTION: LEGOBATMAN 0x00721380
void __fastcall FUN_00721380(Unk007213b0Obj *o) {
  memset(o->data->bits, 0, (o->count + 7) / 8);
}

// FUNCTION: LEGOBATMAN 0x007213b0
void __fastcall FUN_007213b0(u32 i, Unk007213b0Obj *o) {
  u32 byte = i >> 3;
  o->data->bits[byte] |= 1 << (i - byte * 8);
}

// FUNCTION: LEGOBATMAN 0x007213d0
static void FUN_007213d0(Unk007213d0 *self) {
  if (self->vals == NULL) {
    return;
  }
  u8 *p = self->tab[(self->flags >> 15) & 1];
  u16 *cnt = self->counts;
  i32 groups = (self->count + 15) / 16;
  i32 i = 0;
  for (i32 g = 0; g < groups; g++) {
    if (((i32 *)p)[g] == 0) {
      i += 16;
      continue;
    }
    for (i32 k = 0; k < 4; k++) {
      u8 b = p[g * 4 + k];
      for (i32 sh = 0; sh < 8; sh += 2) {
        u32 *idx = self->entries[i].idx;
        f32 v = self->vals[i];
        if ((b >> sh) & 3) {
          for (i32 s = 0; s < cnt[i]; s++) {
            char *q = self->verts + idx[s] * 16;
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

extern i32 g_unk029f557c;
extern void Unk_0058fc70(i32 id);

// FUNCTION: LEGOBATMAN 0x00721520
static void FUN_00721520(Unk007213d0 *scene) {
  Unk_0058fc70(g_unk029f557c);
  u32 *current = (u32 *)scene->tab[(scene->flags >> 15) & 1];
  u32 *other = (u32 *)scene->tab[~(scene->flags >> 15) & 1];
  u16 *counts = scene->counts;
  i32 object = 0;
  i32 word;
  i32 byte_index;
  i32 shift;
  i32 index;
  i32 words = (scene->count + 15) / 16;
  u8 bits;
  u32 code;
  i32 *indices;
  NUDISPLAYLISTITEM *item;

  for (word = 0; word < words; word++) {
    if (current[word] == other[word]) {
      object += 16;
      continue;
    }
    for (byte_index = 0; byte_index < 4; byte_index++) {
      bits = ((u8 *)&current[word])[byte_index];
      for (shift = 0; shift < 8; shift += 2) {
        indices = (i32 *)scene->entries[object].idx;
        code = (bits >> shift) & 3;
        if (code == 0) {
          for (index = 0; index < counts[object]; index++) {
            item = &((NUDISPLAYLISTITEM *)scene->verts)[indices[index]];
            item->id = 0;
            item[-1].id = 0;
          }
        } else if (code == 1) {
          for (index = 0; index < counts[object]; index++) {
            item = &((NUDISPLAYLISTITEM *)scene->verts)[indices[index]];
            item->id = 3;
            item[-1].id = 3;
          }
        } else {
          for (index = 0; index < counts[object]; index++) {
            item = &((NUDISPLAYLISTITEM *)scene->verts)[indices[index]];
            item->id = 3;
            item[-1].id = 3;
          }
        }
        if (++object >= scene->count) {
          return;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x007216d0
void FUN_007216d0(void) {
  Unk7216d0Node *sort;
  i32 i;
  NuThreadCriticalSectionBegin(g_unk029f45f4);
  g_unk029f441c.render_flags = (g_unk029f441c.render_flags & ~0x8000u) |
                               (~g_unk029f441c.render_flags & 0x8000u);
  ResetSceneBeforeFramePC(&g_unk029f441c, 0);
  if (g_unk00adf6fc == 0) {
    i = 0;
    if (g_unk029f4018 > 0) {
      NUDISPLAY_LIST_VIEW **scenes = g_unk029f401c;
      do {
        NUDISPLAY_LIST_VIEW *scene = *scenes;
        scene->render_flags =
            (scene->render_flags & ~0x8000u) | (~scene->render_flags & 0x8000u);
        ResetSceneBeforeFramePC(scene, 0);
        if (((Unk7216d0Scene *)scene)->sub != NULL) {
          ((Unk7216d0Scene *)scene)->sub->f44 = 0;
        }
        ++i;
        ++scenes;
      } while (i < g_unk029f4018);
    }
    for (sort = (Unk7216d0Node *)g_unk029f452c; sort != NULL;
         sort = sort->next) {
      sort->flags &= ~2u;
    }
  }
  g_unk029f4530 = 0;
  FUN_006eb8a0();
  NuThreadCriticalSectionEnd(g_unk029f45f4);
}

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOBATMAN 0x007217a0
void NuDisplayListFlagScenes(void) {
  i32 i;
  NuThreadCriticalSectionBegin(g_unk029f45f4);
  i = 0;
  if (g_unk029f4018 > 0) {
    NUDISPLAY_LIST_VIEW **scenes = g_unk029f401c;
    do {
      NUDISPLAY_LIST_VIEW *scene = *scenes;
      if ((scene->render_flags & 6) != 0) {
        scene->render_flags |= 8;
      }
      ++i;
      ++scenes;
    } while (i < g_unk029f4018);
  }
  if ((g_unk029f441c.render_flags & 2) != 0) {
    g_unk029f441c.render_flags |= 8;
  }
  NuThreadCriticalSectionEnd(g_unk029f45f4);
}

struct Unk721800Set {
  struct nudisplay_list_s *scene; // 0x00
  i32 material_count;             // 0x04
  i32 *material_indices;          // 0x08
  Unk721800Set *next;             // 0x0c
};
extern f32 g_unk02a10c44;
f32 NuFloorF(f32 x);
void NuMtlSetUVOffsetPS(NUMTL *mtl, u32 layer, f32 u, f32 v);

// FUNCTION: LEGOBATMAN 0x00721800
void FUN_00721800(f32 frame_time) {
  Unk721800Set *set;
  g_unk02a10c44 += frame_time;
  NuThreadCriticalSectionBegin(g_unk029f45f4);
  for (set = (Unk721800Set *)g_unk029f45f8; set != NULL; set = set->next) {
    i32 index;
    NUDISPLAY_LIST_VIEW *scene = (NUDISPLAY_LIST_VIEW *)set->scene;
    for (index = 0; index < set->material_count; ++index) {
      NUMTL *material = scene->display_materials[set->material_indices[index]];
      i32 layer;
      if (material->disable_u == 1 || material->disable_v == 1) {
        continue;
      }
      for (layer = 0; layer < 4; ++layer) {
        NUMTLUVANIM *animation;
        f32 u;
        f32 v;
        if (material->shader.animation_ids[layer] == -1) {
          continue;
        }
        animation = &material->uv_animations[layer];
        u = 0.0f;
        switch (animation->u_mode) {
        case 2:
          material->shader.animation_offsets[layer][0] +=
              animation->u_frequency * frame_time;
          material->shader.animation_offsets[layer][0] -=
              NuFloorF(material->shader.animation_offsets[layer][0]);
          u = material->shader.animation_offsets[layer][0];
          break;
        case 3:
          u = NuSinApprox((i32)((animation->u_frequency * g_unk02a10c44) *
                                (f32)65536.0)) *
              animation->u_amplitude;
          break;
        case 4:
          u = NuSinApprox(0x4000 -
                          (i32)((animation->u_frequency * g_unk02a10c44) *
                                (f32)-65536.0)) *
              animation->u_amplitude;
          break;
        }
        v = 0.0f;
        switch (animation->v_mode) {
        case 2:
          material->shader.animation_offsets[layer][1] +=
              animation->v_frequency * frame_time;
          material->shader.animation_offsets[layer][1] -=
              NuFloorF(material->shader.animation_offsets[layer][1]);
          v = material->shader.animation_offsets[layer][1];
          break;
        case 3:
          v = NuSinApprox((i32)((animation->v_frequency * g_unk02a10c44) *
                                (f32)65536.0)) *
              animation->v_amplitude;
          break;
        case 4:
          v = NuSinApprox(0x4000 -
                          (i32)((animation->v_frequency * g_unk02a10c44) *
                                (f32)-65536.0)) *
              animation->v_amplitude;
          break;
        }
        NuMtlSetUVOffsetPS(material, layer, u, v);
      }
    }
  }
  NuThreadCriticalSectionEnd(g_unk029f45f4);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00721a40
extern "C" void NuDisplayListAppendJump(NUDISPLAYLIST *list, void *next,
                                        NUDISPLAYLISTITEM *item) {
  list->mtl_last->next = next;
  NUDISPLAYLISTITEM *target = &list->dynamic_geometry[1];
  item->type = NUDLIST_NEXT;
  item->next = target;
  item->id = NUDLISTITEM_JUMP;
  list->mtl_last = item;
}

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct nurndrlibstate_s { // size 0x34
  u32 unknown_00[2];              // 0x00
  struct numtl_s *mtl;            // 0x08
  u32 unknown_0c[2];              // 0x0c
  i32 tex_id;                     // 0x14
  u16 unknown_18;                 // 0x18
  u16 unknown_1a;                 // 0x1a
  u16 unknown_1c;                 // 0x1c
  i16 konst_id;                   // 0x1e
  i32 global_id;                  // 0x20
  i16 lights_id;                  // 0x24
  u16 unknown_26;                 // 0x26
  u16 unknown_28;                 // 0x28
  u16 unknown_2a;                 // 0x2a
  i16 camera_id;                  // 0x2c
  i16 fog_id;                     // 0x2e
  i16 vertex_groups_id;           // 0x30
  i16 reflection_id;              // 0x32
} NURNDRLIBSTATE;

void NuDisplayListResetStateCache(NURNDRLIBSTATE *state);

struct Unk006f16d0Item;
struct DLVari;
struct DLMtx;
struct DLVec;
struct SkinCursor;
struct SkinWeights;
struct SkinGeometry;
struct Unk006f1c80Obj;
struct Unk006f1cd0Obj;
struct numtx_s;

VARIPTR *NuDisplayListLinkItems(Unk006f16d0Item *item, i32 count);
void *DisplayListCreateGeomTransformPS(DLVari *buffer, DLMtx *matrix,
                                       void *material, void *geometry,
                                       void *existing);
i32 Unk_006f18b0(i32 a, i32 b, i32 c);
void *FUN_006f18c0(SkinCursor *buffer, numtx_s *skin, SkinWeights *weights,
                   SkinGeometry *geometry_in, void **render_geometry,
                   void *unused);
DLMtx *FUN_006f17b0(DLVari *buffer, DLMtx *matrix, DLVec *vec, i32 *flag);
i32 Unk_006f1b10(i32 a, i32 b, i32 c);
void NuSetInnerClamped(Unk006f1c80Obj *obj, i32 b, f32 v);
void Unk_006f1cd0(Unk006f1cd0Obj *obj, i32 b, i32 c);

static __forceinline NUDISPLAYLISTITEM *
DisplayListAppendCall(NUDISPLAYLIST *list, u8 type, void *next) {
  list->items->type = type;
  list->items->id = 3;
  list->items->next = next;
  list->items++;
  return list->items - 1;
}

static __forceinline void *DisplayListItemGetNext(NUDISPLAYLISTITEM *item) {
  return item->next;
}

#define DisplayListMaterial(list)                                              \
  (((NUDISPLAY_LIST_VIEW *)(list)->scene)                                      \
       ->display_materials[(list)->material_id])

#define DisplayListSetAlphaPS(first, last, alpha)                              \
  NuSetInnerClamped((Unk006f1c80Obj *)(first), (i32)(last), alpha)

#define DisplayListSetShadowCasterFlagPS(first, last, shadow)                  \
  Unk_006f1cd0((Unk006f1cd0Obj *)(first), (i32)(last), shadow)
struct PartList_s;
void FUN_006f4d60(PartList_s *list, void *state);
i32 NuCameraClipTestExtents(NUVEC *min, NUVEC *max, NUMTX *world, f32 far_clip,
                            i32 clip_screen);
extern u8 g_unkb102c8[];

// The fields NuDisplayListBurstRndrSpecial reads.
struct Unk721a80ClipObject { // size 0xc
  i32 material_count;        // 0x00
  i32 *material_ids;         // 0x04
  i32 *item_indices;         // 0x08
};
struct Unk721a80Special {
  u8 pad00[0x80];
  NUVEC bounds_min; // 0x80
  u8 pad8c[4];
  NUVEC bounds_max; // 0x90
  u8 pad9c[0x14];
  Unk721a80ClipObject *clip_objects; // 0xb0
  u8 padb4[8];
  f32 *clip_range;    // 0xbc
  i32 material_index; // 0xc0
};
struct Unk721a80Scene {
  u8 pad00[0x110];
  NUDISPLAY_LIST_VIEW *display_list; // 0x110
};
#include "nu3d/nuhspecial.h"

// GLOBAL: LEGOBATMAN 0x009a7274
extern i32 g_unk009a7274;

// FUNCTION: LEGOBATMAN 0x00721a70
void Unk_00721a70(i32 value) { g_unk009a7274 = value; }

// from saga-pc nu2api/nu3d_includes.cpp
// STUB: LEGOBATMAN 0x00721a80
void NuDisplayListBurstRndrSpecial(nuhspecial_s *handle, u32 count,
                                   NUMTX *matrices, i32 clip) {
  u16 visible[1024];
  if (handle == NULL) {
    return;
  }
  Unk721a80Special *special = (Unk721a80Special *)handle->display_special;
  u32 visible_count;
  if (clip != 0) {
    visible_count = 0;
    for (u32 i = 0; i < count; ++i) {
      i32 result = NuCameraClipTestExtents(
          &special->bounds_min, &special->bounds_max, &matrices[i], 0.0f, 0);
      if (static_cast<u8>(result) != 0) {
        visible[visible_count++] = static_cast<u16>(i | (result << 8));
      }
    }
  } else {
    visible_count = count;
  }
  if (visible_count == 0) {
    return;
  }
  i32 lod = 0;
  Unk721a80ClipObject *object = &special->clip_objects[lod];
  while (special->clip_range[lod] > 0.0f &&
         static_cast<u32>(object->material_count) <= 0) {
    ++lod;
    object = &special->clip_objects[lod];
  }
  NUDISPLAY_LIST_VIEW *scene = ((Unk721a80Scene *)handle->scene)->display_list;
  scene->render_flags |= 2;
  for (u32 material = 0; material < static_cast<u32>(object->material_count);
       ++material) {
    NUMTL *display_material =
        scene->display_materials[object->material_ids[material]];
    NUDISPLAYLIST *list = display_material->display_list;
    u8 *used = (u8 *)scene->material_used[(scene->render_flags >> 15) & 1];
    used[list->material_id / 8] |= 1 << (list->material_id % 8);
    FUN_006f4d60((PartList_s *)list, g_unkb102c8);
    VARIPTR *buffer =
        NuDisplayListLinkItems((Unk006f16d0Item *)list, visible_count * 2);
    u32 i;
    if (scene->items[object->item_indices[material]].type != 0x8f) {
      void *geometry_data = scene->items[object->item_indices[material]].next;
      for (i = 0; i < visible_count; ++i) {
        NUMTX *matrix =
            clip != 0 ? &matrices[static_cast<u8>(visible[i])] : &matrices[i];
        void *transform = DisplayListCreateGeomTransformPS(
            (DLVari *)buffer, (DLMtx *)matrix,
            scene->display_materials[list->material_id], geometry_data, NULL);
        list->items->type = 0x8c;
        list->items->id = 3;
        list->items->next = transform;
        list->items++;
        NUDISPLAYLISTITEM *first = list->items - 1;
        list->items->type = 0x82;
        list->items->id = 3;
        list->items->next = geometry_data;
        list->items++;
        NUDISPLAYLISTITEM *last = list->items - 1;
        DisplayListSetAlphaPS(first, last, 1.0f);
        DisplayListSetShadowCasterFlagPS(
            first, last,
            (scene->material_flags[special->material_index] & 0x20) > 0);
      }
    } else {
      for (i = 0; i < visible_count; ++i) {
        NUMTX *matrix =
            clip != 0 ? &matrices[static_cast<u8>(visible[i])] : &matrices[i];
        void *geometry_data = scene->items[object->item_indices[material]].next;
        void *transform =
            FUN_006f17b0((DLVari *)buffer, (DLMtx *)matrix,
                         (DLVec *)scene->display_materials[list->material_id],
                         (i32 *)geometry_data);
        void *faceon = (void *)Unk_006f1b10(
            (i32)buffer, (i32)scene->items[object->item_indices[material]].next,
            (i32)matrix);
        list->items->type = 0x90;
        list->items->id = 3;
        list->items->next = transform;
        list->items++;
        NUDISPLAYLISTITEM *first = list->items - 1;
        list->items->type = 0x8f;
        list->items->id = 3;
        list->items->next = faceon;
        list->items++;
        NUDISPLAYLISTITEM *last = list->items - 1;
        DisplayListSetAlphaPS(first, last, 1.0f);
        DisplayListSetShadowCasterFlagPS(
            first, last,
            (scene->material_flags[special->material_index] & 0x20) > 0);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00721e50
static void DisplayListProcessGeomPC(NUDISPLAYLIST *list,
                                     NUDISPLAYLISTITEM *geometry,
                                     NUDISPLAYLISTITEM **output, void *matrix,
                                     void **packet, f32 alpha, i32 shadow) {
  VARIPTR *buffer = NuDisplayListLinkItems((Unk006f16d0Item *)list, 2);
  void *next = geometry->next;
  void *prepared = (void *)Unk_006f18b0((i32)buffer, (i32)next,
                                        (i32)DisplayListMaterial(list));
  void *transform = DisplayListCreateGeomTransformPS(
      (DLVari *)buffer, (DLMtx *)matrix, DisplayListMaterial(list), prepared,
      *packet);
  *packet = transform;
  output[0] = DisplayListAppendCall(list, 0x8c, transform);
  output[1] = DisplayListAppendCall(list, 0x82, prepared);
  DisplayListSetAlphaPS(output[0], output[1], alpha);
  DisplayListSetShadowCasterFlagPS(output[0], output[1], shadow);
}

// FUNCTION: LEGOBATMAN 0x00721f10
static void DisplayListProcessLightmappedPC(NUDISPLAYLIST *list,
                                            NUDISPLAYLISTITEM *geometry,
                                            NUDISPLAYLISTITEM **output,
                                            void *matrix, void **packet,
                                            f32 alpha) {
  *g_unk029f3d18 = (char *)(((u32)*g_unk029f3d18 + 15) & ~15);
  VARIPTR *buffer = NuDisplayListLinkItems((Unk006f16d0Item *)list, 3);
  void *next = geometry->next;
  void *lightmap = geometry[-2].next;
  output[0] = DisplayListAppendCall(list, geometry[-2].type, lightmap);
  void *transform = DisplayListCreateGeomTransformPS(
      (DLVari *)buffer, (DLMtx *)matrix, DisplayListMaterial(list), next,
      *packet);
  *packet = transform;
  output[1] = DisplayListAppendCall(list, 0x8c, transform);
  output[2] = DisplayListAppendCall(list, 0x82, next);
  DisplayListSetAlphaPS(output[1], output[2], alpha);
}

// FUNCTION: LEGOBATMAN 0x00721ff0
static void DisplayListProcessSkinPC(NUDISPLAYLIST *list,
                                     NUDISPLAYLISTITEM *geometry,
                                     NUDISPLAYLISTITEM **output, void *matrix,
                                     void **packet, numtx_s *skin,
                                     void *weights, i32 shadow) {
  *g_unk029f3d18 = (char *)(((u32)*g_unk029f3d18 + 15) & ~15);
  VARIPTR *buffer = NuDisplayListLinkItems((Unk006f16d0Item *)list, 3);
  void *next = geometry->next;
  void *render_geometry;
  void *skin_packet =
      FUN_006f18c0((SkinCursor *)buffer, skin, (SkinWeights *)weights,
                   (SkinGeometry *)next, &render_geometry, output + 2);
  void *transform = DisplayListCreateGeomTransformPS(
      (DLVari *)buffer, (DLMtx *)matrix, DisplayListMaterial(list),
      render_geometry, *packet);
  *packet = transform;
  output[0] = DisplayListAppendCall(list, 0x8c, transform);
  output[1] = DisplayListAppendCall(list, 0x99, skin_packet);
  output[1] = DisplayListAppendCall(list, 0x98, render_geometry);
  DisplayListSetAlphaPS(output[0], output[1], 1.0f);
  DisplayListSetShadowCasterFlagPS(output[0], output[1], shadow);
}

// FUNCTION: LEGOBATMAN 0x007220f0
static void DisplayListProcessFaceonPC(NUDISPLAYLIST *list,
                                       NUDISPLAYLISTITEM *geometry,
                                       NUDISPLAYLISTITEM **output, void *matrix,
                                       f32 alpha) {
  VARIPTR *buffer = NuDisplayListLinkItems((Unk006f16d0Item *)list, 2);
  void *packet = FUN_006f17b0((DLVari *)buffer, (DLMtx *)matrix,
                              (DLVec *)DisplayListMaterial(list),
                              (i32 *)DisplayListItemGetNext(geometry));
  output[0] = DisplayListAppendCall(list, 0x90, packet);
  packet = (void *)Unk_006f1b10(
      (i32)buffer, (i32)DisplayListItemGetNext(geometry), (i32)matrix);
  output[1] = DisplayListAppendCall(list, 0x8f, packet);
  DisplayListSetAlphaPS(output[0], output[1], alpha);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00722190
static void DisplayListProcessSpecialItemPC(
    NUMTL *material, NUDISPLAYLIST *list, NUDISPLAYLISTITEM *geometry,
    i32 index, NUDISPLAYLISTITEM **output, void *matrix, void **packet,
    numtx_s *skin, void *weights, f32 alpha, i32 shadow) {
  if (geometry->type != 0x8f) {
    if (skin == NULL) {
      if ((*(u32 *)((u8 *)material + 0xb4) & 0x80000000u) != 0 && index > 1 &&
          (geometry[-2].type == 0xb0 || geometry[-2].type == 0xae ||
           geometry[-2].type == 0xaf)) {
        DisplayListProcessLightmappedPC(list, geometry, output, matrix, packet,
                                        alpha);
      } else {
        DisplayListProcessGeomPC(list, geometry, output, matrix, packet, alpha,
                                 shadow);
      }
    } else {
      DisplayListProcessSkinPC(list, geometry, output, matrix, packet, skin,
                               weights, shadow);
    }
  } else {
    DisplayListProcessFaceonPC(list, geometry, output, matrix, alpha);
  }
}

// Keeps DisplayListProcessSpecialItemPC alive and static until its callers
// (0x0073a000, 0x0073a020) are in this file.
void Unk_InlineUser_00722190(NUMTL *material, NUDISPLAYLIST *list,
                             NUDISPLAYLISTITEM *geometry, i32 count,
                             NUDISPLAYLISTITEM **output, numtx_s *matrix,
                             void **packet, numtx_s *skin, void *weights,
                             f32 alpha) {
  for (i32 i = 0; i < count; i++) {
    DisplayListProcessSpecialItemPC(material, list, &geometry[i], i, output,
                                    &matrix[i], packet, skin, weights, alpha,
                                    0);
    DisplayListProcessSpecialItemPC(material, &list[i], &geometry[i], i, output,
                                    matrix, packet, skin, weights, alpha, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x00722240
void Unk_00722240(void) {}

// FUNCTION: LEGOBATMAN 0x00722250
void Unk_00722250(void) {}

// FUNCTION: LEGOBATMAN 0x00722260
void Unk_00722260(void) {}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00722270
void NuDisplayListResetMaterialCursor(NUDISPLAYLIST *list) {
  NuDisplayListResetStateCache(list->state);
  list->mtl_last = list->first;
}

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
extern i32 g_unk009d10c4;

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOBATMAN 0x00722290
void fun_005e0b60(NUDISPLAY_LIST_VIEW *scene) {
  i32 i;
  for (i = 0; i < (i32)scene->material_count; ++i) {
    scene->material_lists[i]->mtl_item->id = 0;
  }
  for (i = 0; i < (i32)scene->clip_count; ++i) {
    ((u8 *)scene->clip_used[(scene->render_flags >> 15) & 1])[i >> 2] |=
        (u8)(1 << (i % 4 * 2));
  }
}

// STUB: LEGOBATMAN 0x00722300
static void FUN_00722300(Unk722300 *s) {
  i32 e = 0;
  if (s == 0 || s->table == 0 || *(i32 *)s->table == 0) {
    return;
  }
  u8 *cur = s->buf[(s->flags >> 15) & 1];
  Unk722300Item **items = s->items;
  u8 *prev = s->buf[(~(s->flags >> 15)) & 1];
  for (i32 k = 0; k < (u32)(s->count + 7) >> 3; k++, cur++, prev++) {
    u32 c = *cur;
    if (c == *prev) {
      e += 8;
      continue;
    }
    for (i32 b = 0; b < 8; b++) {
      Unk722300Item *it = items[e];
      Unk722300Tex *t = s->table[it->idx];
      u32 set = (*cur >> b) & 1;
      u32 ok;
      if (s->table[it->idx] == 0) {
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

// Keeps FUN_007213d0, FUN_00721520 and FUN_00722300 alive and static until
// their caller (0x733f50) is in this file.
void Unk_InlineUser_00733f50(void) {
  FUN_00722300((Unk722300 *)&g_unk029f441c);
  for (i32 i = 0; i < g_unk029f4018; i++) {
    Unk007213d0 *v = (Unk007213d0 *)g_unk029f401c[i];
    if (v->flags & 4) {
      FUN_00721520(v);
      FUN_007213d0(v);
    }
    if (v->flags & 6) {
      FUN_00722300((Unk722300 *)v);
    }
  }
}

struct PartList_s;
void FUN_006f4d60(PartList_s *list, void *state);
void FUN_006eb840(char *p);
void Unk_006eaf40(void);

struct Unk722430Node {
  char pad0[8];
  Unk722430Node *next;
  char padc[0x10];
  NUDISPLAY_LIST_VIEW *scene;
  u16 nmtls;
  u16 mtl_first;
};
struct Unk722430State {
  u32 words[9];
};
struct Unk722430Mtl {
  char pad0[0x44];
  u32 word2;
};

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00722430
void FUN_00722430(void) {
  Unk722430State state;
  NUDISPLAY_LIST_VIEW *last_local;
  Unk722430Node *sort;
  NUDISPLAY_LIST_VIEW **p;
  i32 i;
  i32 j;
  FUN_006eaf10((Unk6eaf10 *)&state);
  sort = (Unk722430Node *)g_unk029f452c;
  last_local = NULL;
  for (; sort != NULL; sort = sort->next) {
    NUDISPLAY_LIST_VIEW *scene = sort->scene;
    if ((scene->render_flags & 6) != 0) {
      for (i = 0; i < sort->nmtls; ++i) {
        i32 off = (sort->mtl_first + i) * 4;
        NUDISPLAYLIST *list =
            *(NUDISPLAYLIST **)((u8 *)scene->material_lists + off);
        Unk722430Mtl *material;
        if (list->mtl_item->id != 0) {
          continue;
        }
        material = *(Unk722430Mtl **)((u8 *)scene->display_materials + off);
        if (scene->local_state != NULL && (scene->render_flags & 4) != 0) {
          if (list->mtl_last != list->first) {
            FUN_006f4d60((PartList_s *)list, scene->local_state);
            last_local = (NUDISPLAY_LIST_VIEW *)scene->local_state;
          } else if (last_local != scene->local_state) {
            FUN_006f4d60((PartList_s *)list, scene->local_state);
            last_local = (NUDISPLAY_LIST_VIEW *)scene->local_state;
          }
        } else {
          last_local = NULL;
        }
        if (list->mtl_last != list->first) {
          *list->dynamic_geometry = *list->first;
          if ((scene->render_flags & 4) == 0) {
            list->mtl_last->next = list->mtl_item->next;
          } else if (list->scene_first[list->scene_buffer] !=
                     list->scene_next) {
            list->mtl_last->next = list->scene_first[list->scene_buffer];
            list->scene_next->type = NUDLIST_NEXT;
            list->scene_next->id = NUDLISTITEM_JUMP;
            list->scene_next->next = list->dynamic_geometry + 1;
          }
          list->mtl_last = list->first;
        } else if (list->scene_first[list->scene_buffer] != list->scene_next) {
          list->dynamic_geometry->next = list->scene_first[list->scene_buffer];
          list->scene_next->type = NUDLIST_NEXT;
          list->scene_next->id = NUDLISTITEM_JUMP;
          list->scene_next->next = list->dynamic_geometry + 1;
        } else {
          list->dynamic_geometry->next = list->dynamic_geometry + 1;
        }
        ((void (*)(Unk722430State *, Unk722430Mtl *,
                   NUDISPLAYLISTITEM *))Unk_006eaf40)(&state, material,
                                                      list->mtl_item);
        if ((u8)(scene->render_flags >> 5) != 0 &&
            ((u8)(scene->render_flags >> 5) & (u8)(material->word2 >> 14)) !=
                0) {
          list->mtl_item->id = NUDLISTITEM_JUMP;
          ((u8 *)scene->material_used[(scene->render_flags >> 15) &
                                      1])[list->material_id / 8] &=
              (u8) ~(1u << (list->material_id % 8));
        }
      }
    }
  }
  j = 0;
  if (g_unk029f4018 > 0) {
    p = g_unk029f401c;
    do {
      NUDISPLAY_LIST_VIEW *v = *p;
      if (v->local_state != NULL) {
        FUN_006eb840((char *)v->local_state);
      }
      j++;
      p++;
    } while (j < g_unk029f4018);
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00722660
void NuDisplaySceneResetClipRanges(NUDISPLAY_LIST_VIEW *scene) {
  i32 i;
  for (i = 0; i < (i32)scene->clip_count; ++i) {
    if (scene->fade_levels[i] != 0.0f) {
      scene->fade_levels[i] = 3.402823466e+38f;
    }
    scene->far_clip_ranges[i] = 3.402823466e+38f;
  }
}

// FUNCTION: LEGOBATMAN 0x007226a0
void NuDisplayListExecute(NUDISPLAYLISTITEM *item, void (**handlers)(void *)) {
  i32 done = 0;
  while (!done) {
    switch (item->id) {
    case 3: {
      void (*handler)(void *) = handlers[item->type - 0x80];
      if (handler != NULL) {
        handler(item->next);
      }
    }
    // fall through
    case 0:
      ++item;
      break;
    case 1:
      item = (NUDISPLAYLISTITEM *)item->next;
      break;
    case 4:
      done = 1;
      break;
    default:
      for (;;) {
      }
    }
  }
}

// GLOBAL: LEGOBATMAN 0x009a7278
extern i32 g_unk009a7278;

// FUNCTION: LEGOBATMAN 0x00722700
void Unk_00722700(void) {
  g_unk009a7278 = (g_unk009a7278 * 0x24cd + 1) & 0xffff;
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x007227b0
void NuLgtLaser(i32 type, f32 width, f32 segment_length, f32 width_wobble,
                NUVEC *start, NUVEC *delta, u32 colour, f32 end_width,
                f32 length) {
  i32 i;
  if (NuLgtLaserCnt >= 64) {
    return;
  }

  NuLgtLaserData[NuLgtLaserCnt].arc = 0;
  NuLgtLaserData[NuLgtLaserCnt].type = (u8)type;
  NuLgtLaserData[NuLgtLaserCnt].width = width;
  NuLgtLaserData[NuLgtLaserCnt].width_wobble = width_wobble;
  NuLgtLaserData[NuLgtLaserCnt].segment_length = segment_length;
  NuLgtLaserData[NuLgtLaserCnt].end_width_ratio = end_width / width;
  NuLgtLaserData[NuLgtLaserCnt].length = length;
  NuLgtLaserData[NuLgtLaserCnt].start = *start;
  NuLgtLaserData[NuLgtLaserCnt].end.x = delta->x + start->x;
  NuLgtLaserData[NuLgtLaserCnt].end.y = delta->y + start->y;
  NuLgtLaserData[NuLgtLaserCnt].end.z = delta->z + start->z;
  NuLgtLaserData[NuLgtLaserCnt].colour = colour;
  // The original tests the arc cursor here, even for a straight laser.
  if ((NuLgtArcLaserFrame & 1) == 0 ||
      NuLgtLaserData[NuLgtArcLaserCnt].seed == 0) {
    NuLgtLaserData[NuLgtLaserCnt].seed = NU_LGT_RAND();
  }
  for (i = 0; i < 6; ++i) {
    NU_LGT_RAND();
  }
  ++NuLgtLaserCnt;
}

#define MAX(a, b) ((a) > (b) ? (a) : (b))

#define MIN(a, b) ((a) < (b) ? (a) : (b))

struct Unk00723da0Entry {
  NUVEC a;
  NUVEC b;
  NUVEC c;
  f32 f4, f5, f6, f7;
  u8 t;
  char pad35[3];
  u32 color;
  u32 k9;
  i32 rnd;
};
// GLOBAL: LEGOBATMAN 0x029e6520
extern Unk00723da0Entry g_unk029e6520[16];
// GLOBAL: LEGOBATMAN 0x029f1a1c
extern i32 g_unk029f1a1c;
extern u32 g_unk029f2d9c;
extern i32 g_unk009a7278;

// GLOBAL: LEGOBATMAN 0x029e3ad4
extern i32 g_unk029e3ad4;
// GLOBAL: LEGOBATMAN 0x029ee7f0
extern i32 g_unk029ee7f0;
// GLOBAL: LEGOBATMAN 0x029ee7f4
extern f32 g_unk029ee7f4;
// GLOBAL: LEGOBATMAN 0x029ee7f8
extern f32 g_unk029ee7f8;
// GLOBAL: LEGOBATMAN 0x029ee7fc
extern f32 g_unk029ee7fc;
// GLOBAL: LEGOBATMAN 0x029ee800
extern f32 g_unk029ee800;
// GLOBAL: LEGOBATMAN 0x009a7050
extern NUMTX g_unk009a7050;
// GLOBAL: LEGOBATMAN 0x009a6f90
extern NUMTX g_unk009a6f90;
// GLOBAL: LEGOBATMAN 0x029f3f74
extern i32 g_unk029f3f74;
// GLOBAL: LEGOBATMAN 0x029f3f78
extern i32 g_unk029f3f78;
extern i32 g_unk009a1e40;
extern i32 g_unk009a1e44;
// Two of the header's statics, renamed: this file also defines the global
// NuPrim2DAddCLR (0x723fc0), and calls an external NuASin.
#define NuPrim2DAddCLR NuPrim2DAddCLRLocal
#define NuASin NuASinLocal
#include "numath/nuinline_unk.h"
#undef NuASin
#undef NuPrim2DAddCLR
void Unk006f5b20(i32 a, i32 b, void *c);
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);
void *NuScratchAlloc128(i32 size);
extern "C" void NuScratchRelease(void);
extern "C" void NuVec4MtxTransformVU0(nuvec4_s *out, nuvec4_s *in, numtx_s *m);
void Unk_00691d80(NUVEC4 *out, NUVEC4 *input, f32 scale);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
extern "C" f32 NuFsqrt(f32 f);

// STUB: LEGOBATMAN 0x007228d0
void FUN_007228d0(i32 paused) {
  u8 *bytes;
  i32 i;
  i32 k;
  f32 tex_v[4];
  f32 tex_u[4];
  u32 saved_seed;
  NUVEC4 *vertices;
  f32 aspect;
  u32 colour;
  i32 red;
  i32 green;
  i32 blue;
  i32 alpha;
  i32 blues[2];
  i32 greens[2];
  i32 reds[2];
  i32 alphas[2];
  NUVEC offset;
  f32 dx;
  f32 dy;
  f32 dz;
  f32 remaining;
  f32 length;
  f32 step;
  f32 width_scale;
  f32 fraction;
  f64 next_fraction;
  f64 wobble_limit;
  NUVEC perpendicular;
  f32 wobble_x;
  f32 wobble_y;
  if (paused) {
    NuLgtLaserCnt = g_unk029e3ad4;
  }
  if (g_unk029ee7f0 == 0 || NuLgtLaserCnt == 0) {
    g_unk029e3ad4 = 0;
    return;
  }

  tex_v[0] = g_unk029ee7f8;
  tex_v[1] = g_unk029ee7f8;
  tex_v[2] = g_unk029ee800;
  tex_v[3] = g_unk029ee800;
  saved_seed = g_unk009a7278;
  vertices = (NUVEC4 *)NuScratchAlloc128(0x80);
  g_unk009a6f90.m22 = 1.0f;
  NuMtxMulH(&g_unk009a7050, &g_unk009a7050, &g_unk009a6f90);
  aspect = (f32)g_unk029f3f74 / g_unk029f3f78;

  for (i = 0; i < NuLgtLaserCnt; ++i) {
    vertices[4].x = NuLgtLaserData[i].start.x;
    vertices[4].y = NuLgtLaserData[i].start.y;
    vertices[4].z = NuLgtLaserData[i].start.z;
    vertices[4].w = 1.0f;
    NuVec4MtxTransformVU0(&vertices[4], &vertices[4], &g_unk009a7050);
    vertices[5].x = NuLgtLaserData[i].end.x;
    vertices[5].y = NuLgtLaserData[i].end.y;
    vertices[5].z = NuLgtLaserData[i].end.z;
    vertices[5].w = 1.0f;
    NuVec4MtxTransformVU0(&vertices[5], &vertices[5], &g_unk009a7050);
    if (!(vertices[4].w >= 0.5f) && !(vertices[5].w >= 0.5f)) {
      continue;
    }

    if (vertices[4].w < 0.5f) {
      if (NuLgtLaserData[i].arc == 0) {
        colour = NuLgtLaserData[i].colour;
        bytes = (u8 *)&colour;
        red = colour & 0xff;
        green = (colour >> 8) & 0xff;
        blue = bytes[2];
        alpha = bytes[3];
      } else {
        red = (i32)((i32)(NuLgtLaserData[i].colour & 0xff) *
                    (vertices[5].w - 0.5) / (vertices[5].w - vertices[4].w));
        green = (i32)((((i32)NuLgtLaserData[i].colour >> 8) & 0xff) *
                      (vertices[5].w - 0.5) / (vertices[5].w - vertices[4].w));
        blue = (i32)((((i32)NuLgtLaserData[i].colour >> 16) & 0xff) *
                     (vertices[5].w - 0.5) / (vertices[5].w - vertices[4].w));
        alpha = (i32)((((i32)NuLgtLaserData[i].colour >> 24) & 0xff) *
                      (vertices[5].w - 0.5) / (vertices[5].w - vertices[4].w));
      }
      vertices[6].x = (NuLgtLaserData[i].start.x - NuLgtLaserData[i].end.x) *
                          (vertices[5].w - 0.5) /
                          (vertices[5].w - vertices[4].w) +
                      NuLgtLaserData[i].end.x;
      vertices[6].y = (NuLgtLaserData[i].start.y - NuLgtLaserData[i].end.y) *
                          (vertices[5].w - 0.5) /
                          (vertices[5].w - vertices[4].w) +
                      NuLgtLaserData[i].end.y;
      vertices[6].z = (NuLgtLaserData[i].start.z - NuLgtLaserData[i].end.z) *
                          (vertices[5].w - 0.5) /
                          (vertices[5].w - vertices[4].w) +
                      NuLgtLaserData[i].end.z;
    } else {
      colour = NuLgtLaserData[i].colour;
      bytes = (u8 *)&colour;
      red = colour & 0xff;
      green = (colour >> 8) & 0xff;
      blue = bytes[2];
      alpha = bytes[3];
      vertices[6].x = NuLgtLaserData[i].start.x;
      vertices[6].y = NuLgtLaserData[i].start.y;
      vertices[6].z = NuLgtLaserData[i].start.z;
    }
    vertices[6].w = 1.0f;

    remaining = (vertices[6].x - NuLgtLaserData[i].end.x) *
                    (vertices[6].x - NuLgtLaserData[i].end.x) +
                (vertices[6].y - NuLgtLaserData[i].end.y) *
                    (vertices[6].y - NuLgtLaserData[i].end.y) +
                (vertices[6].z - NuLgtLaserData[i].end.z) *
                    (vertices[6].z - NuLgtLaserData[i].end.z);
    remaining = NuFsqrt(remaining);
    if (vertices[5].w < 0.5f) {
      vertices[7].x = (NuLgtLaserData[i].end.x - NuLgtLaserData[i].start.x) *
                          (vertices[4].w - 0.5) /
                          (vertices[4].w - vertices[5].w) +
                      NuLgtLaserData[i].start.x;
      vertices[7].y = (NuLgtLaserData[i].end.y - NuLgtLaserData[i].start.y) *
                          (vertices[4].w - 0.5) /
                          (vertices[4].w - vertices[5].w) +
                      NuLgtLaserData[i].start.y;
      vertices[7].z = (NuLgtLaserData[i].end.z - NuLgtLaserData[i].start.z) *
                          (vertices[4].w - 0.5) /
                          (vertices[4].w - vertices[5].w) +
                      NuLgtLaserData[i].start.z;
    } else {
      vertices[7].x = NuLgtLaserData[i].end.x;
      vertices[7].y = NuLgtLaserData[i].end.y;
      vertices[7].z = NuLgtLaserData[i].end.z;
    }
    vertices[7].w = 1.0f;
    NuVec4MtxTransformVU0(&vertices[4], &vertices[6], &g_unk009a7050);
    Unk_00691d80(&vertices[4], &vertices[4], 1.0f / vertices[4].w);
    NuVec4MtxTransformVU0(&vertices[5], &vertices[7], &g_unk009a7050);
    Unk_00691d80(&vertices[5], &vertices[5], 1.0f / vertices[5].w);
    if (vertices[4].x < 0.0f && vertices[5].x < 0.0f) {
      continue;
    }
    if (vertices[4].x > (f32)g_unk029f3f74 &&
        vertices[5].x > (f32)g_unk029f3f74) {
      continue;
    }
    if (vertices[4].y < 0.0f && vertices[5].y < 0.0f) {
      continue;
    }
    if (vertices[4].y > (f32)g_unk029f3f78 &&
        vertices[5].y > (f32)g_unk029f3f78) {
      continue;
    }

    perpendicular.x = (vertices[5].y - vertices[4].y) * aspect;
    perpendicular.y = vertices[4].x - vertices[5].x;
    perpendicular.z = 0.0f;
    NuVecNorm(&perpendicular, &perpendicular);
    static f32 height_scale = (f32)g_unk029f3f78 / 720.0;
    perpendicular.x =
        perpendicular.x *
        (aspect * (NuLgtLaserData[i].width * 500.0) * height_scale);
    perpendicular.y =
        (NuLgtLaserData[i].width * 500.0) * height_scale * perpendicular.y;
    dx = vertices[7].x - vertices[6].x;
    vertices[7].x = dx;
    dy = vertices[7].y - vertices[6].y;
    vertices[7].y = dy;
    dz = vertices[7].z - vertices[6].z;
    vertices[7].z = dz;
    vertices[7].w -= vertices[6].w;
    length = dx * dx + dy * dy + dz * dz;
    length = NuFsqrt(length);
    if (!(length > 0.0f)) {
      continue;
    }

    step = NuLgtLaserData[i].segment_length / length;
    g_unk009a7278 = NuLgtLaserData[i].seed;
    if (step > 1.0f) {
      step = 1.0f;
    }

    tex_u[0] = tex_u[2] = g_unk029ee7f4;
    tex_u[1] = tex_u[3] = g_unk029ee7fc;
    vertices[4].x = vertices[6].x;
    vertices[4].y = vertices[6].y;
    vertices[4].z = vertices[6].z;
    vertices[4].w = 1.0f;
    NuVec4MtxTransformVU0(&vertices[4], &vertices[4], &g_unk009a7050);
    width_scale = 1.0f / vertices[4].w;
    Unk_00691d80(&vertices[4], &vertices[4], width_scale);
    if (remaining < NuLgtLaserData[i].length) {
      if (remaining < 0.0f) {
        width_scale *= NuLgtLaserData[i].end_width_ratio;
      } else {
        width_scale +=
            (NuLgtLaserData[i].end_width_ratio * width_scale - width_scale) *
            (NuLgtLaserData[i].length - remaining) / NuLgtLaserData[i].length;
      }
    }
    offset.x = width_scale * perpendicular.x;
    offset.y = width_scale * perpendicular.y;
    reds[1] = reds[0] = red;
    greens[1] = greens[0] = green;
    blues[1] = blues[0] = blue;
    alphas[1] = alphas[0] = alpha;
    vertices[1].x = vertices[4].x - offset.x;
    vertices[1].y = vertices[4].y - offset.y;
    vertices[3].x = vertices[4].x + offset.x;
    vertices[3].y = vertices[4].y + offset.y;
    vertices[1].z = vertices[4].z;
    vertices[3].z = vertices[4].z;
    remaining -= NuLgtLaserData[i].segment_length;

    fraction = 0.0f;
    wobble_limit = 1.0 - 1.5 * step;
    while (fraction < 1.0f) {
      next_fraction = fraction + step;
      if (next_fraction >= 1.0f) {
        if (NuLgtLaserData[i].arc) {
          alphas[1] = 0;
        }
        vertices[5].x = vertices[7].x + vertices[6].x;
        vertices[5].y = vertices[7].y + vertices[6].y;
        vertices[5].z = vertices[7].z + vertices[6].z;
        tex_u[0] = tex_u[2] =
            g_unk029ee7fc +
            (1.0f - fraction) * (g_unk029ee7f4 - g_unk029ee7fc) / step;
      } else {
        if (NuLgtLaserData[i].arc) {
          alphas[1] = (i32)((1.0f - fraction - step) * alpha);
        }
        vertices[5].x = vertices[7].x * next_fraction + vertices[6].x;
        vertices[5].y = vertices[7].y * next_fraction + vertices[6].y;
        vertices[5].z = vertices[7].z * next_fraction + vertices[6].z;
      }
      vertices[5].w = 1.0f;
      NuVec4MtxTransformVU0(&vertices[5], &vertices[5], &g_unk009a7050);
      width_scale = 1.0f / vertices[5].w;
      Unk_00691d80(&vertices[5], &vertices[5], width_scale);
      if (remaining < NuLgtLaserData[i].length) {
        if (remaining < 0.0f) {
          width_scale *= NuLgtLaserData[i].end_width_ratio;
        } else {
          width_scale +=
              (width_scale * NuLgtLaserData[i].end_width_ratio - width_scale) *
              (NuLgtLaserData[i].length - remaining) / NuLgtLaserData[i].length;
        }
      }

      if (fraction < wobble_limit && NuLgtLaserData[i].seed != 0) {
        wobble_y = (f32)((NU_LGT_RAND() & 0xff) - 128);
        wobble_x = wobble_y * perpendicular.x * NuLgtLaserData[i].width_wobble *
                   width_scale;
        wobble_y = wobble_y * perpendicular.y * NuLgtLaserData[i].width_wobble *
                   width_scale;
      } else {
        wobble_x = 0.0f;
        wobble_y = 0.0f;
      }
      offset.x = width_scale * perpendicular.x;
      offset.y = width_scale * perpendicular.y;
      vertices[0].x = vertices[5].x - offset.x + wobble_x;
      vertices[0].y = vertices[5].y - offset.y + wobble_y;
      vertices[2].x = vertices[5].x + offset.x + wobble_x;
      vertices[2].y = vertices[5].y + offset.y + wobble_y;
      vertices[0].z = vertices[5].z;
      vertices[2].z = vertices[5].z;
      ++g_unk029dcd40;
      Unk006ef3d0(0);
      Unk006f5b20(13, 7, (void *)g_unk029ee7f0);
      for (k = 0; k < 4; ++k) {
        NuPrim2DAddCLRLocal(
            (alphas[1 - (k & 1)] << 24) | ((blues[1 - (k & 1)] & 0xff) << 16) |
            ((greens[1 - (k & 1)] & 0xff) << 8) | (reds[1 - (k & 1)] & 0xff));
        Unk029dcd34 *vertex = *g_unk029dcd34;
        vertex->u = tex_u[k];
        vertex->v = tex_v[k];
        NuPrim2DAddXYZ(vertices[k].x * ((f32)g_unk009a1e40 / g_unk029f3f74),
                       vertices[k].y * ((f32)g_unk009a1e44 / g_unk029f3f78),
                       vertices[k].z);
      }
      NuPrimFlushCount();
      i32 restore = g_unk00b0bab8[--g_unk029dcd40];
      Unk006ef3d0(restore);
      vertices[1].x = vertices[0].x;
      vertices[1].y = vertices[0].y;
      vertices[1].z = vertices[0].z;
      vertices[3].x = vertices[2].x;
      vertices[3].y = vertices[2].y;
      vertices[3].z = vertices[2].z;
      alphas[0] = alphas[1];
      fraction = (f32)next_fraction;
      remaining -= NuLgtLaserData[i].segment_length;
    }
  }
  g_unk009a7278 = saved_seed;
  g_unk029e3ad4 = NuLgtLaserCnt;
  NuLgtLaserCnt = 0;
  NuScratchRelease();
}

// GLOBAL: LEGOBATMAN 0x009a70d0
extern NUMTX g_unk009a70d0;
// GLOBAL: LEGOBATMAN 0x029e6408
extern i32 g_unk029e6408;
struct Unk007233b0Entry {
  f32 a[3];
  f32 b[3];
  f32 c[3];
  f32 f4, f5, f6, f7;
  u8 t;
  char pad35[3];
  u32 color;
  i32 group;
  i32 seed;
};
extern Unk007233b0Entry g_arr029e6520[16];
struct Unk007233b0Slot {
  i32 material;
  f32 u0, v0, u1, v1;
};
// GLOBAL: LEGOBATMAN 0x029ee7f0
extern Unk007233b0Slot g_arr029ee7f0[4];

#define e (&g_arr029e6520[j])
// STUB: LEGOBATMAN 0x007233b0
void FUN_007233b0(i32 paused) {
  i32 j;
  i32 g;
  i32 k;
  i32 counts[4];
  f32 tex_v[4];
  f32 tex_u[4];
  u32 saved_seed;
  NUVEC4 *vertices;
  f32 aspect;
  f32 dx;
  f32 dy;
  f32 dz;
  NUVEC perpendicular;
  f32 length;
  f32 step;
  f32 norm;
  f32 width_scale;
  f32 fraction;
  f64 next_fraction;
  f64 wobble_limit;
  f32 offset_x;
  f32 offset_y;
  f32 wobble_x;
  f32 wobble_y;
  saved_seed = g_unk009a7278;
  if (paused == 0) {
    ++g_unk029f2d9c;
  } else {
    g_unk029f1a1c = g_unk029e6408;
  }
  if (g_unk029ee7f0 == 0 || g_unk029f1a1c == 0) {
    g_unk029e6408 = 0;
    return;
  }
  counts[0] = counts[1] = counts[2] = counts[3] = 0;
  for (j = 0; j < g_unk029f1a1c; ++j) {
    i32 idx = g_arr029e6520[j].group;
    if (idx >= 0 || idx < 4) {
      ++counts[idx];
    }
  }
  vertices = (NUVEC4 *)NuScratchAlloc128(0x80);
  aspect = (f32)g_unk029f3f74 / g_unk029f3f78;

  for (g = 0; g < 4; ++g) {
    if (counts[g] == 0) {
      continue;
    }
    tex_v[0] = g_arr029ee7f0[g].v0;
    tex_v[1] = g_arr029ee7f0[g].v0;
    tex_v[2] = g_arr029ee7f0[g].v1;
    tex_v[3] = g_arr029ee7f0[g].v1;
    for (j = 0; j < g_unk029f1a1c; ++j) {
      if (e->group != g) {
        continue;
      }
      vertices[4].x = e->a[0];
      vertices[4].y = e->a[1];
      vertices[4].z = e->a[2];
      vertices[4].w = 1.0f;
      NuVec4MtxTransformVU0(&vertices[4], &vertices[4], &g_unk009a70d0);
      vertices[5].x = e->b[0];
      vertices[5].y = e->b[1];
      vertices[5].z = e->b[2];
      vertices[5].w = 1.0f;
      NuVec4MtxTransformVU0(&vertices[5], &vertices[5], &g_unk009a70d0);
      if (!(vertices[4].w >= 0.5f) && !(vertices[5].w >= 0.5f)) {
        continue;
      }
      if (vertices[4].w < 0.5f) {
        vertices[6].x = (e->a[0] - e->b[0]) * (vertices[5].w - 0.5) /
                            (vertices[5].w - vertices[4].w) +
                        e->b[0];
        vertices[6].y = (e->a[1] - e->b[1]) * (vertices[5].w - 0.5) /
                            (vertices[5].w - vertices[4].w) +
                        e->b[1];
        vertices[6].z = (e->a[2] - e->b[2]) * (vertices[5].w - 0.5) /
                            (vertices[5].w - vertices[4].w) +
                        e->b[2];
      } else {
        vertices[6].x = e->a[0];
        vertices[6].y = e->a[1];
        vertices[6].z = e->a[2];
      }
      vertices[6].w = 1.0f;
      NuFsqrt((vertices[6].x - e->b[0]) * (vertices[6].x - e->b[0]) +
              (vertices[6].y - e->b[1]) * (vertices[6].y - e->b[1]) +
              (vertices[6].z - e->b[2]) * (vertices[6].z - e->b[2]));
      if (vertices[5].w < 0.5f) {
        vertices[7].x = (e->b[0] - e->a[0]) * (vertices[4].w - 0.5) /
                            (vertices[4].w - vertices[5].w) +
                        e->a[0];
        vertices[7].y = (e->b[1] - e->a[1]) * (vertices[4].w - 0.5) /
                            (vertices[4].w - vertices[5].w) +
                        e->a[1];
        vertices[7].z = (e->b[2] - e->a[2]) * (vertices[4].w - 0.5) /
                            (vertices[4].w - vertices[5].w) +
                        e->a[2];
      } else {
        vertices[7].x = e->b[0];
        vertices[7].y = e->b[1];
        vertices[7].z = e->b[2];
      }
      vertices[7].w = 1.0f;
      NuVec4MtxTransformVU0(&vertices[4], &vertices[6], &g_unk009a70d0);
      Unk_00691d80(&vertices[4], &vertices[4], 1.0f / vertices[4].w);
      NuVec4MtxTransformVU0(&vertices[5], &vertices[7], &g_unk009a70d0);
      Unk_00691d80(&vertices[5], &vertices[5], 1.0f / vertices[5].w);
      if (vertices[4].x < 0.0f && vertices[5].x < 0.0f) {
        continue;
      }
      if (vertices[4].x > (f32)g_unk029f3f74 &&
          vertices[5].x > (f32)g_unk029f3f74) {
        continue;
      }
      if (vertices[4].y < 0.0f && vertices[5].y < 0.0f) {
        continue;
      }
      if (vertices[4].y > (f32)g_unk029f3f78 &&
          vertices[5].y > (f32)g_unk029f3f78) {
        continue;
      }
      perpendicular.x = (vertices[5].y - vertices[4].y) * aspect;
      perpendicular.y = vertices[4].x - vertices[5].x;
      perpendicular.z = 0.0f;
      NuVecNorm(&perpendicular, &perpendicular);
      perpendicular.x = perpendicular.x * (aspect * (e->f4 * 200.0));
      perpendicular.y = (e->f4 * 200.0) * perpendicular.y;
      dx = vertices[7].x - vertices[6].x;
      vertices[7].x = dx;
      dy = vertices[7].y - vertices[6].y;
      vertices[7].y = dy;
      dz = vertices[7].z - vertices[6].z;
      vertices[7].z = dz;
      vertices[7].w -= vertices[6].w;
      length = dx * dx + dy * dy + dz * dz;
      length = NuFsqrt(length);
      if (!(length > 0.0f)) {
        continue;
      }
      vertices[10].x = e->c[0];
      vertices[10].y = e->c[1];
      vertices[10].z = e->c[2];
      norm = vertices[10].x * vertices[10].x + vertices[10].y * vertices[10].y +
             vertices[10].z * vertices[10].z;
      if (norm > 0.0f) {
        norm = e->f7 / NuFsqrt(norm);
      }
      vertices[10].x *= norm;
      vertices[10].y *= norm;
      vertices[10].z *= norm;
      g_unk009a7278 = e->seed;
      step = e->f5 / length;
      if (step > 1.0f) {
        step = 1.0f;
      }
      tex_u[0] = tex_u[2] = g_arr029ee7f0[g].u0;
      tex_u[1] = tex_u[3] = g_arr029ee7f0[g].u1;
      vertices[4].x = vertices[6].x;
      vertices[4].y = vertices[6].y;
      vertices[4].z = vertices[6].z;
      vertices[4].w = 1.0f;
      NuVec4MtxTransformVU0(&vertices[4], &vertices[4], &g_unk009a70d0);
      width_scale = 1.0f / vertices[4].w;
      Unk_00691d80(&vertices[4], &vertices[4], width_scale);
      offset_x = width_scale * perpendicular.x;
      offset_y = width_scale * perpendicular.y;
      vertices[1].x = vertices[4].x - offset_x;
      vertices[1].y = vertices[4].y - offset_y;
      vertices[3].x = vertices[4].x + offset_x;
      vertices[3].y = vertices[4].y + offset_y;
      vertices[1].z = vertices[4].z;
      vertices[3].z = vertices[4].z;

      fraction = 0.0f;
      wobble_limit = 1.0 - 1.5 * step;
      while (fraction < 1.0f) {
        next_fraction = fraction + step;
        if (next_fraction >= 1.0f) {
          vertices[5].x = vertices[7].x + vertices[6].x;
          vertices[5].y = vertices[7].y + vertices[6].y;
          vertices[5].z = vertices[7].z + vertices[6].z;
          tex_u[0] = tex_u[2] =
              g_arr029ee7f0[g].u1 +
              (1.0f - fraction) * (g_arr029ee7f0[g].u0 - g_arr029ee7f0[g].u1) /
                  step;
        } else {
          f32 bump = NuSinApprox((i32)(next_fraction * 32768.0));
          vertices[5].x = vertices[7].x * next_fraction + vertices[6].x +
                          bump * vertices[10].x;
          vertices[5].y = vertices[7].y * next_fraction + vertices[6].y +
                          bump * vertices[10].y;
          vertices[5].z = vertices[7].z * next_fraction + vertices[6].z +
                          bump * vertices[10].z;
        }
        vertices[5].w = 1.0f;
        NuVec4MtxTransformVU0(&vertices[5], &vertices[5], &g_unk009a70d0);
        width_scale = 1.0f / vertices[5].w;
        Unk_00691d80(&vertices[5], &vertices[5], width_scale);
        if (fraction < wobble_limit && g_unk009a7278 != 0) {
          wobble_y = (f32)((NU_LGT_RAND() & 0xff) - 128);
          wobble_x = wobble_y * perpendicular.x * e->f6 * width_scale;
          wobble_y = wobble_y * perpendicular.y * e->f6 * width_scale;
        } else {
          wobble_x = wobble_y = 0.0f;
        }
        offset_x = width_scale * perpendicular.x;
        offset_y = width_scale * perpendicular.y;
        vertices[0].x = vertices[5].x - offset_x + wobble_x;
        vertices[0].y = vertices[5].y - offset_y + wobble_y;
        vertices[2].x = vertices[5].x + offset_x + wobble_x;
        vertices[2].y = vertices[5].y + offset_y + wobble_y;
        vertices[0].z = vertices[5].z;
        vertices[2].z = vertices[5].z;
        ++g_unk029dcd40;
        Unk006ef3d0(0);
        Unk006f5b20(13, 7, (void *)g_unk029ee7f0);
        for (k = 0; k < 4; ++k) {
          NuPrim2DAddCLRLocal(e->color);
          Unk029dcd34 *vertex = *g_unk029dcd34;
          vertex->u = tex_u[k];
          vertex->v = tex_v[k];
          NuPrim2DAddXYZ(vertices[k].x * ((f32)g_unk009a1e40 / g_unk029f3f74),
                         vertices[k].y * ((f32)g_unk009a1e44 / g_unk029f3f78),
                         vertices[k].z);
        }
        NuPrimFlushCount();
        i32 restore = g_unk00b0bab8[--g_unk029dcd40];
        Unk006ef3d0(restore);
        vertices[1].x = vertices[0].x;
        vertices[1].y = vertices[0].y;
        vertices[1].z = vertices[0].z;
        vertices[3].x = vertices[2].x;
        vertices[3].y = vertices[2].y;
        vertices[3].z = vertices[2].z;
        fraction = (f32)next_fraction;
      }
    }
  }
  g_unk009a7278 = saved_seed;
  g_unk029e6408 = g_unk029f1a1c;
  g_unk029f1a1c = 0;
  NuScratchRelease();
}
#undef e

// FUNCTION: LEGOBATMAN 0x00723da0
void FUN_00723da0(u8 t, NUVEC *a, NUVEC *b, NUVEC *c, f32 f4, f32 f5, f32 f6,
                  f32 f7, i32 colour, u32 k9) {
  i32 i;
  u32 red;
  u32 green;
  u32 blue;
  u32 alpha;
  u32 channel;
  u8 *bytes = (u8 *)&colour;

  channel = ((u32)colour >> 24) * 2;
  if (channel > 255) {
    channel = 255;
  }
  alpha = channel << 24;
  blue = bytes[2] * 2;
  if (blue > 255) {
    blue = 255;
  }
  green = ((u32)colour & 0xff00) * 2;
  if (green > 0xff00) {
    green = 0xff00;
  }
  red = (colour & 0xff) * 2;
  if (red > 255) {
    red = 255;
  }

  if (g_unk029f1a1c >= 16) {
    return;
  }

  g_unk029e6520[g_unk029f1a1c].t = t;
  g_unk029e6520[g_unk029f1a1c].a = *a;
  g_unk029e6520[g_unk029f1a1c].b = *b;
  g_unk029e6520[g_unk029f1a1c].c = *c;
  g_unk029e6520[g_unk029f1a1c].f4 = f4;
  g_unk029e6520[g_unk029f1a1c].f5 = f5;
  g_unk029e6520[g_unk029f1a1c].f6 = f6;
  g_unk029e6520[g_unk029f1a1c].f7 = f7;
  g_unk029e6520[g_unk029f1a1c].color = (red << 16) | green | blue | alpha;
  g_unk029e6520[g_unk029f1a1c].k9 = k9;
  if ((g_unk029f2d9c & 1) == 0 || g_unk029e6520[g_unk029f1a1c].rnd == 0) {
    g_unk029e6520[g_unk029f1a1c].rnd =
        (g_unk009a7278 = (g_unk009a7278 * 0x24cd + 1) & 0xffff);
  }
  for (i = 0; i < 6; ++i) {
    g_unk009a7278 = (g_unk009a7278 * 0x24cd + 1) & 0xffff;
  }
  ++g_unk029f1a1c;
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x00723f20
void NuLgtArcLaser(u8 type, NUVEC *start, NUVEC *end, NUVEC *bend, f32 width,
                   f32 segment_length, f32 wobble, f32 bend_amount,
                   i32 colour) {
  FUN_00723da0(type, start, end, bend, width, segment_length, wobble,
               bend_amount, colour, 0);
}

// FUNCTION: LEGOBATMAN 0x00723f70
void Unk_00723f70(void) {}

// FUNCTION: LEGOBATMAN 0x00723f80
void Unk_00723f80(void) {}

// FUNCTION: LEGOBATMAN 0x00723f90
void Unk_00723f90(void) {}

// GLOBAL: LEGOBATMAN 0x029edc98
extern i32 g_unk029edc98;

// FUNCTION: LEGOBATMAN 0x00723fa0
i32 Unk_00723fa0(void) { return g_unk029edc98 + g_unk029f1a1c > 0; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00723fc0
extern "C" u8 NuPrim2DAddCLR(i32 minimum_unused, i32 maximum_unused,
                             f32 value) {
  return (u8)MIN(255.0f, MAX(0.0f, value));
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x00722720
void NuLgtSetArcMatEx(i32 type, i32 material, f32 u0, f32 v0, f32 u1, f32 v1) {
  if (type >= 4) {
    return;
  }
  g_arr029ee7f0[type].material = material;
  g_arr029ee7f0[type].u0 = u0;
  g_arr029ee7f0[type].v0 = v0;
  g_arr029ee7f0[type].u1 = u1;
  g_arr029ee7f0[type].v1 = v1;
}

// FUNCTION: LEGOBATMAN 0x00722770
extern "C" void NuLgtSetArcMat(i32 mat, f32 a, f32 b, f32 c, f32 d) {
  g_unk029ee7f4 = a;
  g_unk029ee7f0 = mat;
  g_unk029ee7f8 = b;
  g_unk029ee7fc = c;
  g_unk029ee800 = d;
}

// FUNCTION: LEGOBATMAN 0x00724040
extern "C" void RenderPostClearScreen(void) {
  i32 restore_mode;
  Unk029dcd34 *vertex;
  ++g_unk029dcd40;
  Unk006ef3d0(1);
  Unk006f5b20(13, 7, NULL);
  NuPrim2DAddCLRLocal(0x80000000);
  vertex = *g_unk029dcd34;
  vertex->u = 0.0f;
  vertex->v = 0.0f;
  NuPrim2DAddXYZ(-1.0f, -1.0f, 0.0f);
  NuPrim2DAddCLRLocal(0x80000000);
  vertex = *g_unk029dcd34;
  vertex->u = 1.0f;
  vertex->v = 0.0f;
  NuPrim2DAddXYZ(1.0f, -1.0f, 0.0f);
  NuPrim2DAddCLRLocal(0x80000000);
  vertex = *g_unk029dcd34;
  vertex->u = 0.0f;
  vertex->v = 1.0f;
  NuPrim2DAddXYZ(-1.0f, 1.0f, 0.0f);
  NuPrim2DAddCLRLocal(0x80000000);
  vertex = *g_unk029dcd34;
  vertex->u = 1.0f;
  vertex->v = 1.0f;
  NuPrim2DAddXYZ(1.0f, 1.0f, 0.0f);
  NuPrimFlushCount();
  restore_mode = g_unk00b0bab8[g_unk029dcd40 - 1];
  --g_unk029dcd40;
  Unk006ef3d0(restore_mode);
}

#include "nu3d/nucamera.h"

struct NU_POST_BLOOM_PARAMETERS { // size 0x54
  i32 enabled;                    // 0x00
  f32 near_angle;                 // 0x04
  f32 near_scale;                 // 0x08
  f32 far_angle;                  // 0x0c
  f32 far_scale;                  // 0x10
  f32 intensity;                  // 0x14
  i32 clear_screen;               // 0x18
  f32 blur_iterations;            // 0x1c
  f32 blend;                      // 0x20
  f32 threshold;                  // 0x24
  i32 directional;                // 0x28
  NUVEC direction;                // 0x2c
  f32 direction_near_angle;       // 0x38
  f32 direction_far_scale;        // 0x3c
  f32 direction_far_angle;        // 0x40
  f32 direction_near_scale;       // 0x44
  f32 direction_bias;             // 0x48
  f32 unknown_4c;                 // 0x4c
  f32 unknown_50;                 // 0x50
};

// GLOBAL: LEGOBATMAN 0x029f3d20
extern NUCAMERA global_camera;
f32 NuVecDot(nuvec_s *a, nuvec_s *b);
f32 NuPow(f32 x, f32 y);
i16 NuASin(f32 sin);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00724140
void DrawAlphaGrid(i32 rows, i32 cols, NU_POST_BLOOM_PARAMETERS *parameters) {
  f32 inv_col = 1.0f / (cols - 1);
  f32 inv_row = 1.0f / (rows - 1);
  f32 x0 = 0.0f * inv_row * 2.0f - 1.0f;
  f32 y0 = 2.0f * (0.0f * inv_col) - 1.0f;
  f32 y_start = y0;
  f32 x1 = inv_row * 2.0f - 1.0f;
  f32 y1 = inv_col * 2.0f - 1.0f;
  f32 y_next = y1;
  f32 step_y = 2.0f * inv_col;
  f32 step_x = 2.0f * inv_row;
  f32 near_scale = 128.0f * parameters->near_scale;
  f32 far_scale = parameters->far_scale * 128.0f;
  f32 near_angle = parameters->near_angle / 180.0f;
  f32 far_angle = parameters->far_angle / 180.0f;
  f32 angle_delta = far_angle - near_angle;
  __declspec(align(16)) NUVEC4 direction;
  f32 scale_delta = far_scale - near_scale;
  NUCAMERA camera;
  f32 brightness;
  f32 half_fov;
  // GLOBAL: LEGOBATMAN 0x009a7798
  static i32 first = 1;
  // GLOBAL: LEGOBATMAN 0x02a10c5c
  static f32 saved_fov = 0;
  // GLOBAL: LEGOBATMAN 0x02a10c58
  static f32 adjacent = 0;
  // GLOBAL: LEGOBATMAN 0x02a10c54
  static i32 row = 0;
  // GLOBAL: LEGOBATMAN 0x02a10c50
  static i32 col = 0;
  camera = global_camera;
  if (first) {
    saved_fov = camera.fov;
    half_fov = saved_fov * 0.5f;
    f32 sine = NuSinApprox((i32)(half_fov * 10430.378f));
    adjacent =
        1.0f / (sine / NuSinApprox(0x4000 - (i32)(half_fov * -10430.378f)));
    first = 0;
  }
  if (saved_fov != camera.fov) {
    half_fov = camera.fov * 0.5f;
    f32 sine = NuSinApprox((i32)(half_fov * 10430.378f));
    adjacent =
        1.0f / (sine / NuSinApprox(0x4000 - (i32)(half_fov * -10430.378f)));
    // The original writes the saved FOV back into this camera copy.
    camera.fov = saved_fov;
  }
  camera.mtx.m30 = 0.0f;
  camera.mtx.m31 = 0.0f;
  camera.mtx.m32 = 0.0f;
  camera.mtx.m33 = 1.0f;
  ++g_unk029dcd40;
  Unk006ef3d0(1);
  for (row = 0; row < rows - 1; ++row) {
    Unk006f5b20(14, 5, NULL);
    for (col = 0; col < cols; ++col) {
      {
        u32 colour;
        direction.x = x0;
        direction.y = -y0 * camera.aspect;
        direction.z = adjacent;
        NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
        direction.w = 1.0f;
        NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction,
                          &camera.mtx);
        NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
        direction.w = 1.0f;
        brightness = direction.y * 0.5f + 0.5f;
        if (brightness <= near_angle) {
          brightness = near_scale * parameters->intensity;
        } else if (brightness >= far_angle) {
          brightness = far_scale * parameters->intensity;
        } else {
          brightness = ((brightness - near_angle) * scale_delta / angle_delta +
                        near_scale) *
                       parameters->intensity;
        }
        if (parameters->directional) {
          f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
          f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.005493164f;
          if (angle < parameters->direction_near_angle) {
            brightness += 128.0f * parameters->direction_far_scale;
          } else if (!(angle > parameters->direction_far_angle)) {
            brightness +=
                128.0f *
                ((1.0f - NuPow((angle - parameters->direction_near_angle) /
                                   (parameters->direction_far_angle -
                                    parameters->direction_near_angle),
                               parameters->direction_bias)) *
                     (parameters->direction_far_scale -
                      parameters->direction_near_scale) +
                 parameters->direction_near_scale);
          }
        }
        colour = ((u32)(u8)MIN(255.0f, MAX(0.0f, brightness)) << 16) |
                 ((u32)(u8)MIN(255.0f, MAX(0.0f, brightness)) << 8) |
                 (u32)(u8)MIN(255.0f, MAX(0.0f, brightness)) | ((u32)128 << 24);
        NuPrim2DAddCLRLocal(colour);
        NuPrim2DAddXYZ(x0, y0 * -1.0f, 0.0f);
      }
      {
        u32 colour;
        direction.x = x1;
        direction.y = -y0 * camera.aspect;
        direction.z = adjacent;
        NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
        direction.w = 1.0f;
        NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction,
                          &camera.mtx);
        NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
        direction.w = 1.0f;
        brightness = direction.y * 0.5f + 0.5f;
        if (brightness <= near_angle) {
          brightness = near_scale * parameters->intensity;
        } else if (brightness >= far_angle) {
          brightness = far_scale * parameters->intensity;
        } else {
          brightness = ((brightness - near_angle) * scale_delta / angle_delta +
                        near_scale) *
                       parameters->intensity;
        }
        if (parameters->directional) {
          f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
          f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.005493164f;
          if (angle < parameters->direction_near_angle) {
            brightness += 128.0f * parameters->direction_far_scale;
          } else if (!(angle > parameters->direction_far_angle)) {
            brightness +=
                128.0f *
                ((1.0f - NuPow((angle - parameters->direction_near_angle) /
                                   (parameters->direction_far_angle -
                                    parameters->direction_near_angle),
                               parameters->direction_bias)) *
                     (parameters->direction_far_scale -
                      parameters->direction_near_scale) +
                 parameters->direction_near_scale);
          }
        }
        colour = ((u32)(u8)MIN(255.0f, MAX(0.0f, brightness)) << 16) |
                 ((u32)(u8)MIN(255.0f, MAX(0.0f, brightness)) << 8) |
                 (u32)(u8)MIN(255.0f, MAX(0.0f, brightness)) | ((u32)128 << 24);
        NuPrim2DAddCLRLocal(colour);
        NuPrim2DAddXYZ(x1, y0 * -1.0f, 0.0f);
      }
      if (col != cols - 1) {
        {
          u32 colour;
          direction.x = x0;
          direction.y = -y0 * camera.aspect;
          direction.z = adjacent;
          NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
          direction.w = 1.0f;
          NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction,
                            &camera.mtx);
          NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
          direction.w = 1.0f;
          brightness = direction.y * 0.5f + 0.5f;
          if (brightness <= near_angle) {
            brightness = near_scale * parameters->intensity;
          } else if (brightness >= far_angle) {
            brightness = far_scale * parameters->intensity;
          } else {
            brightness =
                ((brightness - near_angle) * scale_delta / angle_delta +
                 near_scale) *
                parameters->intensity;
          }
          if (parameters->directional) {
            f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
            f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.005493164f;
            if (angle < parameters->direction_near_angle) {
              brightness += 128.0f * parameters->direction_far_scale;
            } else if (!(angle > parameters->direction_far_angle)) {
              brightness +=
                  128.0f *
                  ((1.0f - NuPow((angle - parameters->direction_near_angle) /
                                     (parameters->direction_far_angle -
                                      parameters->direction_near_angle),
                                 parameters->direction_bias)) *
                       (parameters->direction_far_scale -
                        parameters->direction_near_scale) +
                   parameters->direction_near_scale);
            }
          }
          {
            const u8 component = NuPrim2DAddCLR(0, 255, brightness);
            colour = (component | (component << 8) | (component << 16) |
                      ((u32)128 << 24));
          }
          NuPrim2DAddCLRLocal(colour);
          NuPrim2DAddXYZ(x0, y0 * -1.0f, 0.0f);
        }
        {
          u32 colour;
          direction.x = x0;
          direction.y = -y1 * camera.aspect;
          direction.z = adjacent;
          NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
          direction.w = 1.0f;
          NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction,
                            &camera.mtx);
          NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
          direction.w = 1.0f;
          brightness = direction.y * 0.5f + 0.5f;
          if (brightness <= near_angle) {
            brightness = near_scale * parameters->intensity;
          } else if (brightness >= far_angle) {
            brightness = far_scale * parameters->intensity;
          } else {
            brightness =
                ((brightness - near_angle) * scale_delta / angle_delta +
                 near_scale) *
                parameters->intensity;
          }
          if (parameters->directional) {
            f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
            f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.005493164f;
            if (angle < parameters->direction_near_angle) {
              brightness += 128.0f * parameters->direction_far_scale;
            } else if (!(angle > parameters->direction_far_angle)) {
              brightness +=
                  128.0f *
                  ((1.0f - NuPow((angle - parameters->direction_near_angle) /
                                     (parameters->direction_far_angle -
                                      parameters->direction_near_angle),
                                 parameters->direction_bias)) *
                       (parameters->direction_far_scale -
                        parameters->direction_near_scale) +
                   parameters->direction_near_scale);
            }
          }
          {
            const u8 component = NuPrim2DAddCLR(0, 255, brightness);
            colour = (component | (component << 8) | (component << 16) |
                      ((u32)128 << 24));
          }
          NuPrim2DAddCLRLocal(colour);
          NuPrim2DAddXYZ(x0, y1 * -1.0f, 0.0f);
        }
        {
          u32 colour;
          direction.x = x1;
          direction.y = -y0 * camera.aspect;
          direction.z = adjacent;
          NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
          direction.w = 1.0f;
          NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction,
                            &camera.mtx);
          NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
          direction.w = 1.0f;
          brightness = direction.y * 0.5f + 0.5f;
          if (brightness <= near_angle) {
            brightness = near_scale * parameters->intensity;
          } else if (brightness >= far_angle) {
            brightness = far_scale * parameters->intensity;
          } else {
            brightness =
                ((brightness - near_angle) * scale_delta / angle_delta +
                 near_scale) *
                parameters->intensity;
          }
          if (parameters->directional) {
            f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
            f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.005493164f;
            if (angle < parameters->direction_near_angle) {
              brightness += 128.0f * parameters->direction_far_scale;
            } else if (!(angle > parameters->direction_far_angle)) {
              brightness +=
                  128.0f *
                  ((1.0f - NuPow((angle - parameters->direction_near_angle) /
                                     (parameters->direction_far_angle -
                                      parameters->direction_near_angle),
                                 parameters->direction_bias)) *
                       (parameters->direction_far_scale -
                        parameters->direction_near_scale) +
                   parameters->direction_near_scale);
            }
          }
          {
            const u8 component = NuPrim2DAddCLR(0, 255, brightness);
            colour = (component | (component << 8) | (component << 16) |
                      ((u32)128 << 24));
          }
          NuPrim2DAddCLRLocal(colour);
          NuPrim2DAddXYZ(x1, y0 * -1.0f, 0.0f);
        }
        {
          u32 colour;
          direction.x = x1;
          direction.y = -y1 * camera.aspect;
          direction.z = adjacent;
          NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
          direction.w = 1.0f;
          NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction,
                            &camera.mtx);
          NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
          direction.w = 1.0f;
          brightness = direction.y * 0.5f + 0.5f;
          if (brightness <= near_angle) {
            brightness = near_scale * parameters->intensity;
          } else if (brightness >= far_angle) {
            brightness = far_scale * parameters->intensity;
          } else {
            brightness =
                ((brightness - near_angle) * scale_delta / angle_delta +
                 near_scale) *
                parameters->intensity;
          }
          if (parameters->directional) {
            f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
            f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.005493164f;
            if (angle < parameters->direction_near_angle) {
              brightness += 128.0f * parameters->direction_far_scale;
            } else if (!(angle > parameters->direction_far_angle)) {
              brightness +=
                  128.0f *
                  ((1.0f - NuPow((angle - parameters->direction_near_angle) /
                                     (parameters->direction_far_angle -
                                      parameters->direction_near_angle),
                                 parameters->direction_bias)) *
                       (parameters->direction_far_scale -
                        parameters->direction_near_scale) +
                   parameters->direction_near_scale);
            }
          }
          {
            const u8 component = NuPrim2DAddCLR(0, 255, brightness);
            colour = (component | (component << 8) | (component << 16) |
                      ((u32)128 << 24));
          }
          NuPrim2DAddCLRLocal(colour);
          NuPrim2DAddXYZ(x1, y1 * -1.0f, 0.0f);
        }
        {
          u32 colour;
          direction.x = x1;
          direction.y = -y0 * camera.aspect;
          direction.z = adjacent;
          NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
          direction.w = 1.0f;
          NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction,
                            &camera.mtx);
          NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
          direction.w = 1.0f;
          brightness = direction.y * 0.5f + 0.5f;
          if (brightness <= near_angle) {
            brightness = near_scale * parameters->intensity;
          } else if (brightness >= far_angle) {
            brightness = far_scale * parameters->intensity;
          } else {
            brightness =
                ((brightness - near_angle) * scale_delta / angle_delta +
                 near_scale) *
                parameters->intensity;
          }
          if (parameters->directional) {
            f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
            f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.005493164f;
            if (angle < parameters->direction_near_angle) {
              brightness += 128.0f * parameters->direction_far_scale;
            } else if (!(angle > parameters->direction_far_angle)) {
              brightness +=
                  128.0f *
                  ((1.0f - NuPow((angle - parameters->direction_near_angle) /
                                     (parameters->direction_far_angle -
                                      parameters->direction_near_angle),
                                 parameters->direction_bias)) *
                       (parameters->direction_far_scale -
                        parameters->direction_near_scale) +
                   parameters->direction_near_scale);
            }
          }
          {
            const u8 component = NuPrim2DAddCLR(0, 255, brightness);
            colour = (component | (component << 8) | (component << 16) |
                      ((u32)128 << 24));
          }
          NuPrim2DAddCLRLocal(colour);
          NuPrim2DAddXYZ(x1, y0 * -1.0f, 0.0f);
        }
        {
          u32 colour;
          direction.x = x0;
          direction.y = -y1 * camera.aspect;
          direction.z = adjacent;
          NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
          direction.w = 1.0f;
          NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction,
                            &camera.mtx);
          NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
          direction.w = 1.0f;
          brightness = direction.y * 0.5f + 0.5f;
          if (brightness <= near_angle) {
            brightness = near_scale * parameters->intensity;
          } else if (brightness >= far_angle) {
            brightness = far_scale * parameters->intensity;
          } else {
            brightness =
                ((brightness - near_angle) * scale_delta / angle_delta +
                 near_scale) *
                parameters->intensity;
          }
          if (parameters->directional) {
            f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
            f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.005493164f;
            if (angle < parameters->direction_near_angle) {
              brightness += 128.0f * parameters->direction_far_scale;
            } else if (!(angle > parameters->direction_far_angle)) {
              brightness +=
                  128.0f *
                  ((1.0f - NuPow((angle - parameters->direction_near_angle) /
                                     (parameters->direction_far_angle -
                                      parameters->direction_near_angle),
                                 parameters->direction_bias)) *
                       (parameters->direction_far_scale -
                        parameters->direction_near_scale) +
                   parameters->direction_near_scale);
            }
          }
          {
            const u8 component = NuPrim2DAddCLR(0, 255, brightness);
            colour = (component | (component << 8) | (component << 16) |
                      ((u32)128 << 24));
          }
          NuPrim2DAddCLRLocal(colour);
          NuPrim2DAddXYZ(x0, y1 * -1.0f, 0.0f);
        }
      }
      y0 += step_y;
      y1 += step_y;
    }
    NuPrimFlushCount();
    y0 = y_start;
    y1 = y_next;
    x0 += step_x;
    x1 += step_x;
  }
  --g_unk029dcd40;
  Unk006ef3d0(g_unk00b0bab8[g_unk029dcd40]);
}

extern u32 g_unk029f4638;
extern u32 g_unk029e3c58;
extern void *g_unk029ee870;

// FUNCTION: LEGOBATMAN 0x00725880
void FUN_00725880(u32 *cursor) {
  g_unk029f4638 = (*cursor + 3) & ~3;
  *cursor = ((*cursor + 3) & ~3) + 0x3d860;
  g_unk029e3c58 = (*cursor + 3) & ~3;
  *cursor = ((*cursor + 3) & ~3) + 0x7d0;
  g_unk029ee870 = (void *)((*cursor + 3) & ~3);
  *cursor = ((*cursor + 3) & ~3) + 0x7d0;
  memset(g_unk029ee870, 0, 0x7d0);
}

struct Unk726b80Vtx {
  f32 x, y, z;
};
// GLOBAL: LEGOBATMAN 0x029f4634
extern i32 g_unk029f4634;
// GLOBAL: LEGOBATMAN 0x029f463c
extern u32 g_unk029f463c;
// GLOBAL: LEGOBATMAN 0x029f1968
extern NUVEC g_unk029f1968[8];
// GLOBAL: LEGOBATMAN 0x029f2b14
extern i32 g_unk029f2b14;

static f32 Unk726b80Fdiv(f32 a, f32 b) {
  if (a == 0.0f || b == 0.0f)
    return 0.0f;
  return a / b;
}

// STUB: LEGOBATMAN 0x00726b80
void FUN_00726b80(NUVEC *axes, NUMTX *matrix, NUVEC *offset, f32 near_value,
                  f32 far_value) {
  NUVEC4 v[32];
  NUVEC4 centre;
  NUVEC axis[3];
  NUVEC local;
  f32 scale[3];
  i32 i;
  Unk726b80Vtx *data = *(Unk726b80Vtx **)&g_unk029f4638;

  v[4].x = axes[0].x;
  v[4].y = axes[0].y;
  v[4].z = axes[0].z;
  v[4].w = 1.0f;
  NuVec4MtxTransformVU0(&centre, &v[4], matrix);
  v[0].x = axes[2].x + axes[0].x;
  v[0].y = axes[2].y + axes[0].y;
  v[0].z = axes[2].z + axes[0].z;
  v[0].w = 1.0f;
  NuVec4MtxTransformVU0(&v[0], &v[0], matrix);
  axis[0].x = v[0].x - centre.x;
  axis[0].y = v[0].y - centre.y;
  axis[0].z = v[0].z - centre.z;
  v[1].x = axes[1].x + axes[0].x;
  v[1].y = axes[1].y + axes[0].y;
  v[1].z = axes[1].z + axes[0].z;
  v[1].w = 1.0f;
  NuVec4MtxTransformVU0(&v[1], &v[1], matrix);
  axis[1].x = v[1].x - centre.x;
  axis[1].y = v[1].y - centre.y;
  axis[1].z = v[1].z - centre.z;
  v[2].x = axes[3].x + axes[0].x;
  v[2].y = axes[3].y + axes[0].y;
  v[2].z = axes[3].z + axes[0].z;
  v[2].w = 1.0f;
  NuVec4MtxTransformVU0(&v[2], &v[2], matrix);
  axis[2].x = v[2].x - centre.x;
  axis[2].y = v[2].y - centre.y;
  axis[2].z = v[2].z - centre.z;
  scale[0] = Unk726b80Fdiv(1.0f, NuFsqrt(axis[0].x * axis[0].x +
                                         axis[0].y * axis[0].y +
                                         axis[0].z * axis[0].z));
  scale[1] = Unk726b80Fdiv(1.0f, NuFsqrt(axis[1].x * axis[1].x +
                                         axis[1].y * axis[1].y +
                                         axis[1].z * axis[1].z));
  scale[2] = Unk726b80Fdiv(1.0f, NuFsqrt(axis[2].x * axis[2].x +
                                         axis[2].y * axis[2].y +
                                         axis[2].z * axis[2].z));
  if (g_unk029f463c < 250) {
    ((u32 *)g_unk029e3c58)[g_unk029f463c] = g_unk029f4634;
    ((u32 *)g_unk029ee870)[g_unk029f463c] = 8;
    g_unk029f463c++;
  }
  for (i = 0; i < 8; i++) {
    g_unk029f2b14 += 2;
    local.x = (g_unk029f1968[i].x * axis[0].x + g_unk029f1968[i].y * axis[0].y +
               g_unk029f1968[i].z * axis[0].z) *
              scale[0];
    local.y = (g_unk029f1968[i].x * axis[1].x + g_unk029f1968[i].y * axis[1].y +
               g_unk029f1968[i].z * axis[1].z) *
              scale[1];
    local.z = (g_unk029f1968[i].x * axis[2].x + g_unk029f1968[i].y * axis[2].y +
               g_unk029f1968[i].z * axis[2].z) *
              scale[2];
    v[0].x = axis[0].x * local.x + axis[1].x * local.y + axis[2].x * local.z;
    v[0].y = axis[0].y * local.x + axis[1].y * local.y + axis[2].y * local.z;
    v[0].z = axis[0].z * local.x + axis[1].z * local.y + axis[2].z * local.z;
    local.x = (g_unk029f1968[(i + 1) & 7].x * axis[0].x +
               g_unk029f1968[(i + 1) & 7].y * axis[0].y +
               g_unk029f1968[(i + 1) & 7].z * axis[0].z) *
              scale[0];
    local.y = (g_unk029f1968[(i + 1) & 7].x * axis[1].x +
               g_unk029f1968[(i + 1) & 7].y * axis[1].y +
               g_unk029f1968[(i + 1) & 7].z * axis[1].z) *
              scale[1];
    local.z = (g_unk029f1968[(i + 1) & 7].x * axis[2].x +
               g_unk029f1968[(i + 1) & 7].y * axis[2].y +
               g_unk029f1968[(i + 1) & 7].z * axis[2].z) *
              scale[2];
    v[1].x = axis[0].x * local.x + axis[1].x * local.y + axis[2].x * local.z;
    v[1].y = axis[0].y * local.x + axis[1].y * local.y + axis[2].y * local.z;
    v[1].z = axis[0].z * local.x + axis[1].z * local.y + axis[2].z * local.z;
    v[0].x += centre.x;
    v[0].y += centre.y;
    v[0].z += centre.z;
    v[1].x += centre.x;
    v[1].y += centre.y;
    v[1].z += centre.z;
    v[2].x = v[0].x + offset->x * 5.0;
    v[2].y = v[0].y + offset->y * 5.0;
    v[2].z = v[0].z + offset->z * 5.0;
    v[3].x = v[1].x + offset->x * 5.0;
    v[3].y = v[1].y + offset->y * 5.0;
    v[3].z = v[1].z + offset->z * 5.0;
    data = *(Unk726b80Vtx **)&g_unk029f4638;
    data[g_unk029f4634].x = v[0].x;
    data[g_unk029f4634].y = v[0].y;
    data[g_unk029f4634].z = v[0].z;
    data[g_unk029f4634 + 1].x = v[2].x;
    data[g_unk029f4634 + 1].y = v[2].y;
    data[g_unk029f4634 + 1].z = v[2].z;
    data[g_unk029f4634 + 2].x = v[3].x;
    data[g_unk029f4634 + 2].y = v[3].y;
    data[g_unk029f4634 + 2].z = v[3].z;
    data[g_unk029f4634 + 3].x = v[0].x;
    data[g_unk029f4634 + 3].y = v[0].y;
    data[g_unk029f4634 + 3].z = v[0].z;
    data[g_unk029f4634 + 4].x = v[3].x;
    data[g_unk029f4634 + 4].y = v[3].y;
    data[g_unk029f4634 + 4].z = v[3].z;
    data[g_unk029f4634 + 5].x = v[1].x;
    data[g_unk029f4634 + 5].y = v[1].y;
    data[g_unk029f4634 + 5].z = v[1].z;
    g_unk029f4634 += 6;
  }
}

void NuVecCross(nuvec_s *out, const nuvec_s *left, const nuvec_s *right);

struct Unk7258f0Cyl {
  f32 centre[3];
  f32 axis[3];
  f32 side[3];
  f32 unk24;
  f32 up[3];
};

// FUNCTION: LEGOBATMAN 0x007258f0
void FUN_007258f0(Unk7258f0Cyl *cylinder, NUMTX *matrix, NUVEC *offset) {
  NUVEC axis[8];
  u32 count = g_unk029f463c;
  NUVEC4 v[32];
  NUVEC4 centre;
  NUVEC length;
  NUVEC perp;
  f32 scale;
  f32 inv_length;
  f32 dot2;
  i32 i;

  if (*(u8 *)cylinder & 1) {
    if (count < 250) {
      ((u32 *)g_unk029e3c58)[g_unk029f463c] = g_unk029f4634;
      ((u32 *)g_unk029ee870)[g_unk029f463c] = 10;
      g_unk029f463c++;
    }
    v[4].x = cylinder->centre[0];
    v[4].y = cylinder->centre[1];
    v[4].z = cylinder->centre[2];
    v[4].w = 1.0f;
    NuVec4MtxTransformVU0(&centre, &v[4], matrix);
    v[0].x = cylinder->axis[0] + cylinder->centre[0];
    v[0].y = cylinder->axis[1] + cylinder->centre[1];
    v[0].z = cylinder->axis[2] + cylinder->centre[2];
    v[0].w = 1.0f;
    NuVec4MtxTransformVU0(&v[0], &v[0], matrix);
    axis[0].x = v[0].x - centre.x;
    axis[0].y = v[0].y - centre.y;
    axis[0].z = v[0].z - centre.z;
    v[1].x = cylinder->side[0] + cylinder->centre[0];
    v[1].y = cylinder->side[1] + cylinder->centre[1];
    v[1].z = cylinder->side[2] + cylinder->centre[2];
    v[1].w = 1.0f;
    NuVec4MtxTransformVU0(&v[1], &v[1], matrix);
    axis[1].x = v[1].x - centre.x;
    axis[1].y = v[1].y - centre.y;
    axis[1].z = v[1].z - centre.z;
    v[2].x = cylinder->up[0] + cylinder->centre[0];
    v[2].y = cylinder->up[1] + cylinder->centre[1];
    v[2].z = cylinder->up[2] + cylinder->centre[2];
    v[2].w = 1.0f;
    NuVec4MtxTransformVU0(&v[2], &v[2], matrix);
    axis[2].x = v[2].x - centre.x;
    axis[2].y = v[2].y - centre.y;
    axis[2].z = v[2].z - centre.z;
    length.x = axis[0].x;
    length.y = axis[0].y;
    length.z = axis[0].z;
    NuVecCross(&perp, &axis[0], offset);
    scale = perp.x * perp.x + perp.y * perp.y + perp.z * perp.z;
    if (scale > 0.0f) {
      scale = Unk726b80Fdiv(1.0f, NuFsqrt(scale));
    }
    perp.x *= scale;
    perp.y *= scale;
    perp.z *= scale;
    inv_length =
        length.x * length.x + length.y * length.y + length.z * length.z;
    if (inv_length > 0.0f) {
      inv_length = Unk726b80Fdiv(1.0f, NuFsqrt(inv_length));
    } else {
      inv_length = 0.0f;
    }
    scale = perp.x * axis[1].x + perp.y * axis[1].y + perp.z * axis[1].z;
    dot2 = perp.x * axis[2].x + perp.y * axis[2].y + perp.z * axis[2].z;
    dot2 = dot2 * dot2 + scale * scale;
    scale = NuFsqrt(dot2);
    for (i = 0; i < 10; i++) {
      g_unk029f2b14 += 2;
      switch (i) {
      case 0:
        v[0].x = perp.x * scale + length.x;
        v[0].y = perp.y * scale + length.y;
        v[0].z = perp.z * scale + length.z;
        v[1].x = perp.x * scale - length.x;
        v[1].y = perp.y * scale - length.y;
        v[1].z = perp.z * scale - length.z;
        break;
      case 1:
        v[0].x = perp.x * scale - length.x;
        v[0].y = perp.y * scale - length.y;
        v[0].z = perp.z * scale - length.z;
        v[1].x = perp.x * scale * 0.707f - length.x -
                 inv_length * length.x * scale * 0.707f;
        v[1].y = perp.y * scale * 0.707f - length.y -
                 inv_length * length.y * scale * 0.707f;
        v[1].z = perp.z * scale * 0.707f - length.z -
                 inv_length * length.z * scale * 0.707f;
        break;
      case 2:
        v[0].x = perp.x * scale * 0.707f - length.x -
                 inv_length * length.x * scale * 0.707f;
        v[0].y = perp.y * scale * 0.707f - length.y -
                 inv_length * length.y * scale * 0.707f;
        v[0].z = perp.z * scale * 0.707f - length.z -
                 inv_length * length.z * scale * 0.707f;
        v[1].x = -length.x - scale * length.x * inv_length;
        v[1].y = -length.y - scale * length.y * inv_length;
        v[1].z = -length.z - scale * length.z * inv_length;
        break;
      case 3:
        v[0].x = -length.x - scale * length.x * inv_length;
        v[0].y = -length.y - scale * length.y * inv_length;
        v[0].z = -length.z - scale * length.z * inv_length;
        v[1].x = -length.x - perp.x * scale * 0.707f -
                 inv_length * length.x * scale * 0.707f;
        v[1].y = -length.y - perp.y * scale * 0.707f -
                 inv_length * length.y * scale * 0.707f;
        v[1].z = -length.z - perp.z * scale * 0.707f -
                 inv_length * length.z * scale * 0.707f;
        break;
      case 4:
        v[0].x = -length.x - perp.x * scale * 0.707f -
                 inv_length * length.x * scale * 0.707f;
        v[0].y = -length.y - perp.y * scale * 0.707f -
                 inv_length * length.y * scale * 0.707f;
        v[0].z = -length.z - perp.z * scale * 0.707f -
                 inv_length * length.z * scale * 0.707f;
        v[1].x = -length.x - perp.x * scale;
        v[1].y = -length.y - perp.y * scale;
        v[1].z = -length.z - perp.z * scale;
        break;
      case 5:
        v[0].x = -length.x - perp.x * scale;
        v[0].y = -length.y - perp.y * scale;
        v[0].z = -length.z - perp.z * scale;
        v[1].x = length.x - perp.x * scale;
        v[1].y = length.y - perp.y * scale;
        v[1].z = length.z - perp.z * scale;
        break;
      case 6:
        v[0].x = length.x - perp.x * scale;
        v[0].y = length.y - perp.y * scale;
        v[0].z = length.z - perp.z * scale;
        v[1].x = length.x - perp.x * scale * 0.707f +
                 scale * length.x * inv_length * 0.707f;
        v[1].y = length.y - perp.y * scale * 0.707f +
                 scale * length.y * inv_length * 0.707f;
        v[1].z = length.z - perp.z * scale * 0.707f +
                 scale * length.z * inv_length * 0.707f;
        break;
      case 7:
        v[0].x = length.x - perp.x * scale * 0.707f +
                 scale * length.x * inv_length * 0.707f;
        v[0].y = length.y - perp.y * scale * 0.707f +
                 scale * length.y * inv_length * 0.707f;
        v[0].z = length.z - perp.z * scale * 0.707f +
                 scale * length.z * inv_length * 0.707f;
        v[1].x = length.x + scale * length.x * inv_length;
        v[1].y = length.y + scale * length.y * inv_length;
        v[1].z = length.z + scale * length.z * inv_length;
        break;
      case 8:
        v[0].x = length.x + scale * length.x * inv_length;
        v[0].y = length.y + scale * length.y * inv_length;
        v[0].z = length.z + scale * length.z * inv_length;
        v[1].x = perp.x * scale * 0.707f + length.x +
                 scale * length.x * inv_length * 0.707f;
        v[1].y = perp.y * scale * 0.707f + length.y +
                 scale * length.y * inv_length * 0.707f;
        v[1].z = perp.z * scale * 0.707f + length.z +
                 scale * length.z * inv_length * 0.707f;
        break;
      case 9:
        v[0].x = perp.x * scale * 0.707f + length.x +
                 scale * length.x * inv_length * 0.707f;
        v[0].y = perp.y * scale * 0.707f + length.y +
                 scale * length.y * inv_length * 0.707f;
        v[0].z = perp.z * scale * 0.707f + length.z +
                 scale * length.z * inv_length * 0.707f;
        v[1].x = length.x + perp.x * scale;
        v[1].y = length.y + perp.y * scale;
        v[1].z = length.z + perp.z * scale;
        break;
      }
      v[0].x += centre.x;
      v[0].y += centre.y;
      v[0].z += centre.z;
      v[1].x += centre.x;
      v[1].y += centre.y;
      v[1].z += centre.z;
      v[2].x = v[0].x + offset->x * 5.0;
      v[2].y = v[0].y + offset->y * 5.0;
      v[2].z = v[0].z + offset->z * 5.0;
      v[3].x = v[1].x + offset->x * 5.0;
      v[3].y = v[1].y + offset->y * 5.0;
      v[3].z = v[1].z + offset->z * 5.0;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 0].x = v[0].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 0].y = v[0].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 0].z = v[0].z;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 1].x = v[2].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 1].y = v[2].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 1].z = v[2].z;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 2].x = v[3].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 2].y = v[3].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 2].z = v[3].z;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 3].x = v[0].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 3].y = v[0].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 3].z = v[0].z;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 4].x = v[3].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 4].y = v[3].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 4].z = v[3].z;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 5].x = v[1].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 5].y = v[1].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 5].z = v[1].z;
      g_unk029f4634 += 6;
    }
  } else {
    if (count < 250) {
      ((u32 *)g_unk029e3c58)[g_unk029f463c] = g_unk029f4634;
      ((u32 *)g_unk029ee870)[g_unk029f463c] = 4;
      g_unk029f463c++;
    }
    v[4].x = cylinder->centre[0];
    v[4].y = cylinder->centre[1];
    v[4].z = cylinder->centre[2];
    v[4].w = 1.0f;
    NuVec4MtxTransformVU0(&centre, &v[4], matrix);
    v[0].x = cylinder->axis[0] + cylinder->centre[0];
    v[0].y = cylinder->axis[1] + cylinder->centre[1];
    v[0].z = cylinder->axis[2] + cylinder->centre[2];
    v[0].w = 1.0f;
    NuVec4MtxTransformVU0(&v[0], &v[0], matrix);
    axis[0].x = v[0].x - centre.x;
    axis[0].y = v[0].y - centre.y;
    axis[0].z = v[0].z - centre.z;
    v[1].x = cylinder->side[0] + cylinder->centre[0];
    v[1].y = cylinder->side[1] + cylinder->centre[1];
    v[1].z = cylinder->side[2] + cylinder->centre[2];
    v[1].w = 1.0f;
    NuVec4MtxTransformVU0(&v[1], &v[1], matrix);
    axis[1].x = v[1].x - centre.x;
    axis[1].y = v[1].y - centre.y;
    axis[1].z = v[1].z - centre.z;
    v[2].x = cylinder->up[0] + cylinder->centre[0];
    v[2].y = cylinder->up[1] + cylinder->centre[1];
    v[2].z = cylinder->up[2] + cylinder->centre[2];
    v[2].w = 1.0f;
    NuVec4MtxTransformVU0(&v[2], &v[2], matrix);
    axis[2].x = v[2].x - centre.x;
    axis[2].y = v[2].y - centre.y;
    axis[2].z = v[2].z - centre.z;
    length.x = axis[0].x;
    length.y = axis[0].y;
    length.z = axis[0].z;
    NuVecCross(&perp, &axis[0], offset);
    scale = perp.x * perp.x + perp.y * perp.y + perp.z * perp.z;
    if (scale > 0.0f) {
      scale = Unk726b80Fdiv(1.0f, NuFsqrt(scale));
    }
    perp.x *= scale;
    perp.y *= scale;
    perp.z *= scale;
    inv_length =
        length.x * length.x + length.y * length.y + length.z * length.z;
    if (inv_length > 0.0f) {
      inv_length = Unk726b80Fdiv(1.0f, NuFsqrt(inv_length));
    } else {
      inv_length = 0.0f;
    }
    scale = perp.x * axis[1].x + perp.y * axis[1].y + perp.z * axis[1].z;
    dot2 = perp.x * axis[2].x + perp.y * axis[2].y + perp.z * axis[2].z;
    dot2 = dot2 * dot2 + scale * scale;
    scale = NuFsqrt(dot2);
    perp.x *= scale;
    perp.y *= scale;
    perp.z *= scale;
    for (i = 0; i < 4; i++) {
      switch (i) {
      case 0:
        v[0].x = perp.x + length.x;
        v[0].y = perp.y + length.y;
        v[0].z = perp.z + length.z;
        v[1].x = perp.x - length.x;
        v[1].y = perp.y - length.y;
        v[1].z = perp.z - length.z;
        break;
      case 1:
        v[0].x = perp.x - length.x;
        v[0].y = perp.y - length.y;
        v[0].z = perp.z - length.z;
        v[1].x = -length.x - perp.x;
        v[1].y = -length.y - perp.y;
        v[1].z = -length.z - perp.z;
        break;
      case 2:
        v[0].x = -length.x - perp.x;
        v[0].y = -length.y - perp.y;
        v[0].z = -length.z - perp.z;
        v[1].x = length.x - perp.x;
        v[1].y = length.y - perp.y;
        v[1].z = length.z - perp.z;
        break;
      case 3:
        v[0].x = length.x - perp.x;
        v[0].y = length.y - perp.y;
        v[0].z = length.z - perp.z;
        v[1].x = perp.x + length.x;
        v[1].y = perp.y + length.y;
        v[1].z = perp.z + length.z;
        break;
      }
      v[0].x += centre.x;
      v[0].y += centre.y;
      v[0].z += centre.z;
      v[1].x += centre.x;
      v[1].y += centre.y;
      v[1].z += centre.z;
      v[2].x = v[0].x + offset->x * 5.0;
      v[2].y = v[0].y + offset->y * 5.0;
      v[2].z = v[0].z + offset->z * 5.0;
      v[3].x = v[1].x + offset->x * 5.0;
      v[3].y = v[1].y + offset->y * 5.0;
      v[3].z = v[1].z + offset->z * 5.0;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 0].x = v[0].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 0].y = v[0].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 0].z = v[0].z;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 1].x = v[2].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 1].y = v[2].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 1].z = v[2].z;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 2].x = v[3].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 2].y = v[3].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 2].z = v[3].z;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 3].x = v[0].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 3].y = v[0].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 3].z = v[0].z;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 4].x = v[3].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 4].y = v[3].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 4].z = v[3].z;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 5].x = v[1].x;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 5].y = v[1].y;
      ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 5].z = v[1].z;
      g_unk029f4634 += 6;
    }
  }
}

struct Unk7272d0Face {
  f32 x, y, z;
  i32 count; // vertices in the face
};

void NuVec4MtxRotateVU0(NUVEC4 *out, NUVEC4 *input, NUMTX *matrix);

// FUNCTION: LEGOBATMAN 0x007272d0
void FUN_007272d0(NUMTX *matrix, Unk7272d0Face *face, NUVEC4 *verts,
                  NUVEC *light) {
  u32 buf[0x100];
  NUVEC4 *v = (NUVEC4 *)(((u32)buf + 15) & ~15);
  NUMTX *mat = (NUMTX *)v;
  v += 4;
  *mat = *matrix;
  NUVEC4 *cursor;
  i32 j;
  i32 faces = *(i32 *)&verts[0].w;
  for (; faces > 0; faces--, face++) {
    *(NUVEC *)&v[0] = *(NUVEC *)face;
    f32 *w = &v[0].w;
    *w = 1.0f;
    NuVec4MtxRotateVU0(&v[0], &v[0], mat);
    if (!(v[0].x * light->x + v[0].y * light->y + v[0].z * light->z > 0.0)) {
      cursor = verts;
      u32 slot = g_unk029f463c;
      if (slot < 250) {
        ((u32 *)g_unk029e3c58)[g_unk029f463c] = g_unk029f4634;
        ((u32 *)g_unk029ee870)[g_unk029f463c] = face->count;
        g_unk029f463c++;
      }
      for (j = face->count; j > 0; j--) {
        g_unk029f2b14 += 6;
        v[0] = *cursor;
        v[0].w = 1.0f;
        NuVec4MtxTransformVU0(&v[0], &v[0], mat);
        if (j == 1) {
          v[1] = verts[0];
        } else {
          v[1] = cursor[1];
        }
        v[1].w = 1.0f;
        NuVec4MtxTransformVU0(&v[1], &v[1], mat);
        v[2].x = v[0].x + light->x;
        v[2].y = v[0].y + light->y;
        v[2].z = v[0].z + light->z;
        v[2].w = 1.0f;
        v[3].x = v[1].x + light->x;
        v[3].y = v[1].y + light->y;
        f32 lz = light->z;
        v[3].z = v[1].z + lz;
        v[3].w = 1.0f;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 0].x = v[0].x;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 0].y = v[0].y;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 0].z = v[0].z;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 1].x = v[2].x;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 1].y = v[2].y;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 1].z = v[2].z;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 2].x = v[3].x;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 2].y = v[3].y;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 2].z = v[3].z;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 3].x = v[0].x;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 3].y = v[0].y;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 3].z = v[0].z;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 4].x = v[3].x;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 4].y = v[3].y;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 4].z = v[3].z;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 5].x = v[1].x;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 5].y = v[1].y;
        ((Unk726b80Vtx *)g_unk029f4638)[g_unk029f4634 + 5].z = v[1].z;
        g_unk029f4634 += 6;
        cursor++;
      }
      NUVEC4 *last = &v[8];
      *last = v[1];
    }
    verts += face->count;
  }
}
