// gameapi/unk_005d77c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x005d77c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005d77c0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

#include "../nu2api/numath/nuvec.h"

void NuVecScale(NUVEC *dst, NUVEC *src, f32 scale);

void NuVecAdd(NUVEC *dst, const NUVEC *a, const NUVEC *b);

// from saga-pc legoapi/streaks.cpp
// FUNCTION: LEGOBATMAN 0x005d78d0
static void StreakBezierPointPrivate(NUVEC *result, NUVEC *start, NUVEC *end,
                                     NUVEC *start_tangent, NUVEC *end_tangent,
                                     i32 negate_start, i32 negate_end,
                                     f32 amount) {
  NUVEC negative_start;
  NUVEC negative_end;
  NUVEC control_a;
  NUVEC control_b;
  if (negate_start != 0) {
    NuVecScale(&negative_start, start_tangent, -1.0f);
    start_tangent = &negative_start;
  }
  if (negate_end != 0) {
    NuVecScale(&negative_end, end_tangent, -1.0f);
    end_tangent = &negative_end;
  }
  NuVecAdd(&control_a, start, start_tangent);
  NuVecAdd(&control_b, end, end_tangent);
  f32 inverse = 1.0f - amount;
  f32 start_weight = inverse * inverse * inverse;
  f32 end_weight = amount * amount * amount;
  f64 three_amount = static_cast<f64>(amount) * 3.0;
  f32 control_a_weight = static_cast<f32>(inverse * three_amount * inverse);
  f32 control_b_weight = static_cast<f32>(amount * three_amount * inverse);
  result->x = start->x * start_weight + control_a.x * control_a_weight +
              control_b.x * control_b_weight + end->x * end_weight;
  result->y = start->y * start_weight + control_a.y * control_a_weight +
              control_b.y * control_b_weight + end->y * end_weight;
  result->z = start->z * start_weight + control_a.z * control_a_weight +
              control_b.z * control_b_weight + end->z * end_weight;
}

struct Unk5d83f0A {
  Unk5d83f0A *next;
  Unk5d83f0A *prev;
  char pad8[4];
  short idx;
  char padE[6];
  int f14;
  char pad18[8];
};
struct Unk5d83f0B {
  Unk5d83f0B *next;
  Unk5d83f0B *prev;
  char pad8[0xe0];
};
extern Unk5d83f0A *g_unk00ac6f68;
extern Unk5d83f0A *g_unk00ac6f60;
struct Unk5d7ee0Node;
// GLOBAL: LEGOBATMAN 0x00ac6f64
static Unk5d7ee0Node *g_unk00ac6f64 = 0;
static Unk5d83f0B *g_unk00ac6f50;
static int g_unk00ac6f58;
static Unk5d83f0B *g_unk00ac6f5c;

struct Unk5d7ee0Child {
  Unk5d7ee0Child *next;
  Unk5d7ee0Child *prev;
  NUVEC position;
  NUVEC previous_position;
  NUVEC start_tangent;
  NUVEC end_tangent;
  NUVEC positions[7];
  NUVEC tangents[7];
  i32 segment_count;
  f32 time;
};
struct Unk5d7ee0Node {
  Unk5d7ee0Node *next;
  Unk5d7ee0Node *prev;
  Unk5d7ee0Child *child;
  char padC[2];
  u8 flags;
  int f10;
  Unk5d7ee0Node **f14;
  u32 colour;
  void *owner;
};

extern f32 FRAMETIME;
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecAddScale(nuvec_s *v, nuvec_s *v0, nuvec_s *v1, f32 k);
float NuVecNorm(nuvec_s *out, nuvec_s *v);

static inline Unk5d7ee0Node *StreakHeaderAlloc005d7a10(void) {
  Unk5d7ee0Node *header = (Unk5d7ee0Node *)g_unk00ac6f60;
  if (header != 0) {
    g_unk00ac6f60 = (Unk5d83f0A *)header->next;
    Unk5d7ee0Node *used = g_unk00ac6f64;
    header->next = used;
    if (used != 0)
      used->prev = header;
    header->prev = 0;
    g_unk00ac6f64 = header;
    header->child = 0;
  }
  return header;
}

static inline Unk5d7ee0Child *StreakNodeAlloc005d7a10(Unk5d7ee0Node *header) {
  Unk5d7ee0Child *node = (Unk5d7ee0Child *)g_unk00ac6f5c;
  if (node != 0) {
    Unk5d7ee0Child *first;
    g_unk00ac6f5c = (Unk5d83f0B *)node->next;
    first = header->child;
    node->next = first;
    if (first != 0)
      first->prev = node;
    node->prev = 0;
    header->child = node;
  }
  return node;
}

// from saga-pc legoapi/streaks.cpp AddStreakPoints
// STUB: LEGOBATMAN 0x005d7a10
void FUN_005d7a10(NUVEC *points, f32 duration, u32 colour,
                  Unk5d7ee0Node **handle, i32 mode, void *owner) {
  NUVEC incoming;
  NUVEC outgoing;
  NUVEC edge_a;
  NUVEC edge_b;
  Unk5d7ee0Node *header = *handle;
  if (header == 0) {
    header = StreakHeaderAlloc005d7a10();
    if (header->f14 != 0) {
      *header->f14 = 0;
      header->f14 = 0;
    }
    header->f14 = handle;
    *handle = header;
    header->colour = colour;
    header->flags = (u8)mode;
    header->owner = owner;
  }
  if (header->owner != owner) {
    *handle = 0;
    FUN_005d7a10(points, duration, colour, handle, mode, owner);
    return;
  }
  header->f10 = 1;
  header->colour = colour;
  StreakNodeAlloc005d7a10(header);
  if (header->child == 0)
    return;
  header->child->position = points[0];
  header->child->previous_position = points[1];
  header->child->time = duration;
  if (header->child->next == 0)
    return;
  NuVecSub(&header->child->start_tangent, &header->child->next->position,
           &header->child->position);
  NuVecSub(&header->child->end_tangent, &header->child->next->previous_position,
           &header->child->previous_position);
  NuVecScale(&header->child->start_tangent, &header->child->start_tangent,
             0.33333334f);
  NuVecScale(&header->child->end_tangent, &header->child->end_tangent,
             0.33333334f);
  if (header->child->next->next != 0) {
    NUVEC *older_position = &header->child->next->position;
    NUVEC *oldest_position = &header->child->next->next->position;
    NuVecSub(&incoming, older_position, &header->child->position);
    NuVecSub(&outgoing, oldest_position, older_position);
    NuVecAddScale(&header->child->next->start_tangent, &incoming, &outgoing,
                  0.5f);
    NUVEC *older_previous = &header->child->next->previous_position;
    NUVEC *oldest_previous = &header->child->next->next->previous_position;
    NuVecSub(&incoming, older_previous, &header->child->previous_position);
    NuVecSub(&outgoing, oldest_previous, older_previous);
    NuVecAddScale(&header->child->next->end_tangent, &incoming, &outgoing,
                  0.5f);
    NuVecScale(&header->child->next->start_tangent,
               &header->child->next->start_tangent, 0.33333334f);
    NuVecScale(&header->child->next->end_tangent,
               &header->child->next->end_tangent, 0.33333334f);
    for (i32 index = 1; index < header->child->next->next->segment_count;
         ++index) {
      Unk5d7ee0Child *newer = header->child->next;
      Unk5d7ee0Child *segment = newer->next;
      StreakBezierPointPrivate(
          &segment->positions[index - 1], &newer->position, &segment->position,
          &newer->start_tangent, &segment->start_tangent, 0, 1,
          (1.0f / (f32)segment->segment_count) * (f32)index);
      newer = header->child->next;
      segment = newer->next;
      StreakBezierPointPrivate(
          &segment->tangents[index - 1], &newer->previous_position,
          &segment->previous_position, &newer->end_tangent,
          &segment->end_tangent, 0, 1,
          (1.0f / (f32)segment->segment_count) * (f32)index);
    }
  } else {
    NuVecSub(&header->child->next->start_tangent,
             &header->child->next->position, &header->child->position);
    NuVecSub(&header->child->next->end_tangent,
             &header->child->next->previous_position,
             &header->child->previous_position);
    NuVecScale(&header->child->next->start_tangent,
               &header->child->next->start_tangent, 0.33333334f);
    NuVecScale(&header->child->next->end_tangent,
               &header->child->next->end_tangent, 0.33333334f);
  }
  Unk5d7ee0Child *node = header->child;
  NuVecSub(&edge_a, &node->previous_position, &node->position);
  NuVecSub(&edge_b, &header->child->next->previous_position,
           &header->child->next->position);
  NuVecNorm(&edge_a, &edge_a);
  NuVecNorm(&edge_b, &edge_b);
  f64 count = (f64)FRAMETIME * 60.0;
  count += count;
  header->child->next->segment_count = (i32)(8.0 > count ? count : 8.0);
  for (i32 index = 1; index < header->child->next->segment_count; ++index) {
    Unk5d7ee0Child *newer = header->child;
    Unk5d7ee0Child *segment = newer->next;
    StreakBezierPointPrivate(&segment->positions[index - 1], &newer->position,
                             &segment->position, &newer->start_tangent,
                             &segment->start_tangent, 0, 1,
                             (1.0f / (f32)segment->segment_count) * (f32)index);
    newer = header->child;
    segment = newer->next;
    StreakBezierPointPrivate(
        &segment->tangents[index - 1], &newer->previous_position,
        &segment->previous_position, &newer->end_tangent, &segment->end_tangent,
        0, 1, (1.0f / (f32)segment->segment_count) * (f32)index);
  }
}

// FUNCTION: LEGOBATMAN 0x005d7ee0
void FUN_005d7ee0(f32 dt) {
  if (dt != 0.0f) {
    Unk5d7ee0Node *n = g_unk00ac6f64;
    if (n != 0) {
      Unk5d7ee0Node *free_list = (Unk5d7ee0Node *)g_unk00ac6f60;
      do {
        Unk5d7ee0Node *next = n->next;
        if (n->f10 == 0) {
          Unk5d7ee0Node **p = n->f14;
          if (p != 0 && *p == n) {
            *p = 0;
            n->f14 = 0;
          }
        }
        Unk5d7ee0Child *c = n->child;
        n->f10 = 0;
        while (c != 0) {
          f32 t = c->time - dt;
          c->time = t;
          if (t <= 0.0f && c->next == 0) {
            if (c->prev != 0) {
              c->prev->next = c->next;
            } else {
              n->child = c->next;
            }
            if (c->next != 0) {
              c->next->prev = c->prev;
            }
            c->next = (Unk5d7ee0Child *)g_unk00ac6f5c;
            g_unk00ac6f5c = (Unk5d83f0B *)c;
            break;
          }
          c = c->next;
        }
        if (n->child == 0) {
          if (n->prev != 0) {
            n->prev->next = n->next;
          } else {
            g_unk00ac6f64 = n->next;
          }
          if (n->next != 0) {
            n->next->prev = n->prev;
          }
          Unk5d7ee0Node **p = n->f14;
          n->next = free_list;
          free_list = n;
          if (p != 0) {
            *p = 0;
            n->f14 = 0;
          }
        }
        n = next;
      } while (n != 0);
      g_unk00ac6f60 = (Unk5d83f0A *)free_list;
    }
  }
}

struct Unk5d7fe0Vtx {
  NUVEC position;
  NUVEC normal;
  u32 colour;
  f32 u;
  f32 v;
};
struct Unk5d8480Mtl;
// GLOBAL: LEGOBATMAN 0x00ac6f6c
extern Unk5d8480Mtl *g_unk00ac6f6c;
// GLOBAL: LEGOBATMAN 0x00ac6f54
extern Unk5d8480Mtl *g_unk00ac6f54;
// GLOBAL: LEGOBATMAN 0x00961054
extern f32 g_unk00961054;
i32 NuRndrStrip3d(void *vertices, i32 count, void *matrix, void *material);

#define STREAK_MAX(a, b) ((a) > (b) ? (a) : (b))
#define STREAK_ALPHA(c, t)                                                     \
  (((f64)(i32)((c) >> 24) * STREAK_MAX(0.0f, t) * g_unk00961054) > 255.0       \
       ? 255.0                                                                 \
       : ((f64)(i32)((c) >> 24) * STREAK_MAX(0.0f, t) * g_unk00961054))

// from saga-pc legoapi/streaks.cpp DrawStreaks
// FUNCTION: LEGOBATMAN 0x005d7fe0
void FUN_005d7fe0(void) {
  Unk5d7fe0Vtx vertices[256];
  for (Unk5d7ee0Node *header = g_unk00ac6f64; header; header = header->next) {
    i32 vertex_count = 0;
    u32 colour;
    for (Unk5d7ee0Child *node = header->child; node != 0; node = node->next) {
      colour = header->colour;
      ((u8 *)&colour)[3] = (u8)STREAK_ALPHA(colour, node->time);
      vertices[vertex_count].position = node->position;
      vertices[vertex_count].u = 0.01f;
      vertices[vertex_count].colour = colour;
      vertices[vertex_count + 1].position = node->previous_position;
      vertices[vertex_count + 1].u = 0.99f;
      vertices[vertex_count + 1].colour = colour;
      vertex_count += 2;
      if (node->next != 0) {
        for (i32 index = 1; index < node->next->segment_count; ++index) {
          colour = header->colour;
          ((u8 *)&colour)[3] = (u8)STREAK_ALPHA(colour, node->time);
          vertices[vertex_count].position = node->next->positions[index - 1];
          vertices[vertex_count].u = 0.01f;
          vertices[vertex_count].colour = colour;
          ++vertex_count;
          colour = header->colour;
          ((u8 *)&colour)[3] = (u8)STREAK_ALPHA(colour, node->time);
          vertices[vertex_count].position = node->next->tangents[index - 1];
          vertices[vertex_count].u = 1.01f;
          vertices[vertex_count].colour = colour;
          ++vertex_count;
        }
      }
    }
    for (i32 index = 0; index < vertex_count; index += 2) {
      f32 v = (f32)((f64)index / (f32)vertex_count * (f64)0.99f);
      vertices[index].v = v;
      vertices[index + 1].v = v;
    }
    NuRndrStrip3d(vertices, vertex_count, 0,
                  header->flags != 0 ? g_unk00ac6f54 : g_unk00ac6f6c);
  }
}

// FUNCTION: LEGOBATMAN 0x005d83f0
void FUN_005d83f0(void) {
  Unk5d83f0B *b;
  Unk5d83f0A *a = g_unk00ac6f68;
  int i;
  for (i = 0; i < 32; i++) {
    a[i].next = &a[i + 1];
    a[i].idx = i;
    a[i].f14 = 0;
    a[i].prev = &a[i - 1];
  }
  a[i - 1].next = 0;
  a->prev = 0;
  g_unk00ac6f60 = a;
  b = g_unk00ac6f50;
  g_unk00ac6f64 = 0;
  for (i = 0; i < 128; i++) {
    b[i].next = &b[i + 1];
    b[i].prev = &b[i - 1];
  }
  b[i - 1].next = 0;
  b->prev = 0;
  g_unk00ac6f58 = 0;
  g_unk00ac6f5c = b;
}

struct Unk5d8480Mtl {
  char pad0[0x40];
  u32 flags40;
  char pad44[0x64 - 0x44];
  f32 f64;
  char pad68[0x70 - 0x68];
  f32 f70;
  u16 s74;
  u16 s76;
  char pad78[0x99 - 0x78];
  u8 b99;
  char pad9a[0x270 - 0x9a];
  u32 flags270;
};
extern "C" Unk5d8480Mtl *NuMtlCreate3D(i32 count);
void NuMtlUpdate(Unk5d8480Mtl *mtl);
i32 FUN_006e6060(char *path, u32 *cursor, void *tex);
extern u32 g_unk00ac6f68_u;
extern u32 g_unk00ac6f50_u;

// FUNCTION: LEGOBATMAN 0x005d8480
void FUN_005d8480(u32 *cursor, void *tex, char *path) {
  g_unk00ac6f50_u = (*cursor + 3) & 0xfffffffc;
  g_unk00ac6f68_u = (g_unk00ac6f50_u + 0x7403) & 0xfffffffc;
  *cursor = g_unk00ac6f68_u + 0x400;
  g_unk00ac6f6c = NuMtlCreate3D(1);
  g_unk00ac6f6c->flags40 &= 0xfffffcff;
  g_unk00ac6f6c->flags40 &= 0xfffff3ff;
  g_unk00ac6f6c->f70 = 1.0f;
  g_unk00ac6f6c->flags40 = (g_unk00ac6f6c->flags40 & 0xffff7fff) | 0x4000;
  g_unk00ac6f6c->flags40 = (g_unk00ac6f6c->flags40 & 0xfffffff2) | 2;
  g_unk00ac6f6c->flags40 = (g_unk00ac6f6c->flags40 & 0xffffffdf) | 0x10;
  g_unk00ac6f6c->s76 = 500;
  g_unk00ac6f6c->flags40 = (g_unk00ac6f6c->flags40 & 0xfffeffff) | 0x20000;
  g_unk00ac6f6c->flags40 |= 0x40000;
  *cursor = (*cursor + 3) & 0xfffffffc;
  g_unk00ac6f6c->b99 = 0x90;
  g_unk00ac6f6c->f64 = 5.0f;
  g_unk00ac6f6c->s74 = FUN_006e6060(path, cursor, tex);
  g_unk00ac6f6c->flags270 |= 0x100000;
  g_unk00ac6f6c->flags270 |= 0x4000;
  NuMtlUpdate(g_unk00ac6f6c);
  g_unk00ac6f54 = NuMtlCreate3D(1);
  g_unk00ac6f54->flags40 &= 0xfffffcff;
  g_unk00ac6f54->flags40 &= 0xfffff3ff;
  g_unk00ac6f54->f70 = 1.0f;
  g_unk00ac6f54->flags40 &= 0xffff3fff;
  g_unk00ac6f54->flags40 = (g_unk00ac6f54->flags40 & 0xfffffff2) | 2;
  g_unk00ac6f54->flags40 = (g_unk00ac6f54->flags40 & 0xffffffdf) | 0x10;
  g_unk00ac6f54->flags40 = (g_unk00ac6f54->flags40 & 0xfffeffff) | 0x20000;
  g_unk00ac6f54->flags40 |= 0x40000;
  g_unk00ac6f54->b99 = 0x90;
  g_unk00ac6f54->f64 = 5.0f;
  g_unk00ac6f54->s76 = 1;
  g_unk00ac6f54->s74 = g_unk00ac6f6c->s74;
  NuMtlUpdate(g_unk00ac6f54);
}
