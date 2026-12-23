// nu2api/nu3d/nuqfnt_unk.cpp: saga keeps NuQFntDuplicate in
// nu2api/nu3d/nuqfnt.cpp; file name unproven.

#include "../nu2api_types.h"
#include "../nucore/common.h"
#include "../nucore/numem.h"
#include "nu3d_types.h"
#include "nurndr_dbg.h"
#include <stddef.h>
#include <string.h>

// An empty function (0x006fceb0 is a lone `ret`) in another TU.
extern void Unk_006fceb0(void);

#include "numtl.h"

typedef struct vufnt_s {
  u8 pad0[6];
  u16 flags; // 0x06
  i32 size;  // 0x08
  u8 padc[0x34 - 0xc];
  u32 glyphs;      // 0x34
  u32 unicode_map; // 0x38
  u8 pad3c[0x40 - 0x3c];
  NUMTL *mtl; // 0x40
} VUFNT;

// GLOBAL: LEGOBATMAN 0x029f4640
extern i32 numtl_renderplane;

extern "C" void NuMtlUpdatePS(NUMTL *material);

#include "../nucore/nuthread.h"
extern i32 g_unk029f45f4;
extern i32 g_unk029f44ac;
struct QFntLoadMtl;
extern QFntLoadMtl **g_unk029f44b0;
extern u8 *g_unk029ee864;
extern i32 g_unk029f189c;
// Empty varargs diagnostic hooks (0x006fceb0, 0x006fced0): VC8 sees that they
// clobber nothing.
static void NuErrorUnk006fceb0(...) {}
void Unk_HookUser_006fceb0(void *p) { NuErrorUnk006fceb0(p); }
static void Unk_006fced0(...) {}
void Unk_HookUser_006fced0(void *p) { Unk_006fced0(p); }

struct QFntLoadMtl {
  char pad0[0x40];
  u32 word;
  char pad1[0x54 - 0x44];
  f32 r, g, b;
  char pad2[0x70 - 0x60];
  f32 opacity;
  i16 tex;
  char pad3[0x2c0 - 0x76];
  u16 count;
};
struct QFntMtlFlags1f0 {
  u32 lo : 18;
  u32 is_2d : 1;
  u32 hi : 13;
};
struct NUMTL_PS;
void NuMtlCreatePS(NUMTL_PS *mtl, i32 is_3d);
// Stand-in for 0x00727b60 (lives in numtl_unk.cpp): gives the NuQFnt functions
// its register convention (count in ecx, plane in eax).
static __declspec(noinline) QFntLoadMtl *FUN_00727b60(i32 is_3d, i32 count,
                                                      u32 plane) {
  QFntLoadMtl *m = NULL;
  QFntLoadMtl *prev = NULL;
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
      m = (QFntLoadMtl *)p;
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
      ((QFntMtlFlags1f0 *)(p + 0x1f0))->is_2d = is_3d == 0;
      *(QFntLoadMtl **)(p + 0x30) = prev;
      prev = m;
    } while (--n != 0);
  }
  NuMtlCreatePS((NUMTL_PS *)m, is_3d);
  return m;
}

static inline NUMTL *NuMtlCreate(i32 count) {
  return (NUMTL *)FUN_00727b60(0, count, numtl_renderplane);
}

static inline NUMTL *NuMtlCreate3D(i32 count) {
  return (NUMTL *)FUN_00727b60(1, count, numtl_renderplane);
}

static inline i32 NuMtlSetCurrentRenderPlane(i32 plane) {
  i32 old;
  if (plane >= 24 || plane < 0) {
    NuErrorUnk006fceb0();
  }
  old = numtl_renderplane;
  numtl_renderplane = plane;
  return old;
}

static inline void NuMtlUpdate(NUMTL *mtl) {
  NuMtlUpdatePS(mtl);
  mtl->version++;
}

// from saga nu2api/nu3d/nuqfnt.cpp
// FUNCTION: LEGOBATMAN 0x0072e150
VUFNT *NuQFntDuplicate(VUFNT *font, i32 flags, i32 plane, VARIPTR *buffer,
                       VARIPTR *end) {
  VUFNT *reader = font;
  VUFNT *duplicate;
  i32 previous_plane;
  if (font == NULL) {
    NuErrorUnk006fceb0();
  }
  duplicate = (VUFNT *)((buffer->addr + 15) & ~15U);
  buffer->addr = (buffer->addr + 15) & ~15U;
  buffer->addr += reader->size;
  if (buffer->addr < end->addr) {
    NuMemCpy((unsigned char *)duplicate, (unsigned char *)font, reader->size);
    duplicate->flags |= 1;
    duplicate->glyphs = duplicate->glyphs + (u32)duplicate - (u32)font;
    duplicate->unicode_map =
        duplicate->unicode_map + (u32)duplicate - (u32)font;
  }
  previous_plane = NuMtlSetCurrentRenderPlane(plane);
  if (flags & 8) {
    duplicate->mtl = NuMtlCreate3D(1);
  } else {
    duplicate->mtl = NuMtlCreate(1);
  }
  duplicate->mtl->attribs = font->mtl->attribs;
  duplicate->mtl->tex_id = font->mtl->tex_id;
  duplicate->mtl->sort_priority = font->mtl->sort_priority;
  duplicate->mtl->attribs.word =
      (duplicate->mtl->attribs.word & ~0x10000U) | 0x20000U;
  if (flags & 8) {
    duplicate->mtl->attribs.word2 &= ~0x800000U;
  }
  if (flags & 0x40) {
    duplicate->mtl->attribs.word &= ~0xc000U;
  }
  NuMtlUpdate(duplicate->mtl);
  NuMtlSetCurrentRenderPlane(previous_plane);
  return duplicate;
}

void NuTimeBarInitEx(VARIPTR *buffer, VARIPTR end);

void NuQFntMoveRS(void *stream, VUFNT *font, f32 x, f32 y, f32 z);
extern VUFNT *g_unk029f3f30;
extern i32 g_unk029f3f38;

// The platform data NuQFntLoadPtr appends to a font.
struct QFntRenderData {
  u32 colour;
  char pad4[0x50 - 4];
  f32 x_scale;
  f32 y_scale;
};
struct QFntLoadView {
  char pad0[0x2c];
  f32 *x_scale;
  f32 *y_scale;
  u32 glyphs;
  u32 unicode_map;
  char pad3c[0x40 - 0x3c];
  QFntLoadMtl *mtl;
  u32 *color_abgr;
  QFntRenderData *platform_data;
};
extern "C" int sprintf(char *, const char *, ...);
extern "C" int NuFileLoadBuffer(char *filepath, void *buf, int buf_size);
struct QFntLoadResult *FUN_0072db50(char *name, u32 *cursor, u32 limit);
i32 NuTexRead(char *path, u32 *cursor, u32 limit);
void NuTexDestroy(int);
// FUNCTION: LEGOBATMAN 0x0072e270
void *FUN_0072e270(char *name, char *texture_path, i32 flags, i32 plane,
                   VARIPTR *buffer, VARIPTR *end) {
  VARIPTR saved;
  i32 texture_id;
  char filename[1024];
  QFntRenderData *platform;
  QFntLoadView *reader;
  i32 size;
  QFntLoadView *font =
      (QFntLoadView *)FUN_0072db50(name, (u32 *)buffer, end->addr);
  u32 address;
  char unused;
  if (font != NULL) {
    return font;
  }
  saved = *buffer;
  buffer->addr = (buffer->addr + 15) & ~15U;
  sprintf(filename, "%s.qfn", name);
  address = buffer->addr;
  size = NuFileLoadBuffer(filename, buffer->void_ptr, end->addr - address);
  if (size != 0) {
    u32 unicode_map;
    u32 relocated;
    font = (QFntLoadView *)buffer->void_ptr;
    reader = font;
    reader->glyphs = reader->glyphs + (u32)font;
    relocated = reader->unicode_map + (u32)font;
    unicode_map = relocated;
    reader->unicode_map = unicode_map;
    buffer->addr = (buffer->addr + size + 15) & ~15U;
    platform = (QFntRenderData *)buffer->void_ptr;
    reader->platform_data = platform;
    buffer->addr += sizeof(*platform);
    platform = reader->platform_data;
    reader->x_scale = &platform->x_scale;
    reader->y_scale = &platform->y_scale;
    reader->color_abgr = &platform->colour;
    if (texture_path == NULL) {
      sprintf(filename, "%s", name);
    } else {
      sprintf(filename, "%s", texture_path);
    }
    texture_id = NuTexRead(filename, (u32 *)buffer, end->addr);
    if (texture_id != 0) {
      font->mtl = (QFntLoadMtl *)NuMtlCreate(1);
      if (font->mtl != NULL) {
        u32 attribs;
        QFntLoadMtl *material;
        font->mtl->r = 1.0f;
        font->mtl->g = 1.0f;
        font->mtl->b = 1.0f;
        material = font->mtl;
        material->word = (font->mtl->word & ~0x1000U) | 0x2000U;
        attribs = font->mtl->word;
        font->mtl->word = attribs | 0xc000U;
        font->mtl->opacity = 1.0f;
        font->mtl->word = (font->mtl->word & ~14U) | 1U;
        font->mtl->word |= 0x40000U;
        font->mtl->tex = (i16)texture_id;
        NuMtlUpdate((NUMTL *)font->mtl);
        return font;
      }
      NuTexDestroy(texture_id);
    }
  }
  Unk_006fced0(name);
  *buffer = saved;
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0072e8f0
void NuQFntMove2d(VUFNT *font, f32 x, f32 y, f32 z) {
  if (g_unk029f3f40 < 16) {
    g_unk029edb20[g_unk029f3f40++] = g_unk029f3f38;
  }
  g_unk029f3f38 = 2;
  if (font == NULL) {
    font = g_unk029f3f30;
  }
  if (font != NULL) {
    NuQFntMoveRS(0, font, x, y, z);
  }
  if (g_unk029f3f40 > 0) {
    g_unk029f3f38 = g_unk029edb20[--g_unk029f3f40];
  }
}

struct Unk0072e970Buf {
  i32 joint_count;
  i16 max_joints;
  void *joints;
  u8 *joint_flags;
};
struct Unk0072e970Anim {
  char pad0[4];
  u16 count;
};
struct Unk0072e970Obj {
  char pad0[0x168];
  i32 f168;
};
struct Unk0072e970Glob {
  char pad0[4];
  i16 count;
};
extern Unk0072e970Glob *globalbuffer;
extern void (*JointProcAnimFn)(Unk0072e970Buf *, Unk0072e970Obj *, void *,
                               void *);
extern "C" void *NuScratchAlloc32(i32 size);
extern "C" void NuScratchRelease(void);
void FUN_0070c860(Unk0072e970Anim *anim, f32 t, Unk0072e970Buf *buf, i32 a,
                  i32 b, Unk0072e970Obj *obj);
void FUN_0072d000(Unk0072e970Buf *buf, Unk0072e970Obj *obj, void *a, void *b,
                  f32 *v, void *c);

// FUNCTION: LEGOBATMAN 0x0072e970
void FUN_0072e970(Unk0072e970Obj *obj, Unk0072e970Anim *anim, f32 time,
                  void *a4, void *a5, void *a6, void *a7, void *a8) {
  Unk0072e970Buf buffer;
  NUVEC root_translation;
  f32 adjusted_time;
  root_translation.x = root_translation.y = root_translation.z = 0.0f;
  buffer.max_joints = globalbuffer->count;
  buffer.joint_count = 0;
  buffer.joints =
      (void *)(((u32)NuScratchAlloc32((buffer.max_joints + 1) * 48) + 15u) &
               ~15u);
  buffer.joint_flags = (u8 *)NuScratchAlloc32(buffer.max_joints);
  buffer.joint_count = anim->count;
  adjusted_time = time - 1.0;
  // FUN_0072d530's joint range, with no first joint.
  i32 first_joint = 0;
  i32 count = first_joint != 0 ? first_joint + 1 : obj->f168;
  FUN_0070c860(anim, adjusted_time, &buffer, count, first_joint, obj);
  if (a4 != NULL && JointProcAnimFn != NULL) {
    JointProcAnimFn(&buffer, obj, a4, a5);
  }
  FUN_0072d000(&buffer, obj, a6, a7, &root_translation.x, a8);
  NuScratchRelease();
  NuScratchRelease();
}

struct nuanimbuff_s;
void NuAnimBuffCreateScratch(nuanimbuff_s *buffer);
void NuAnimBuffDestroyScratch(nuanimbuff_s *buffer);
struct NUHGOBJ_EVAL;
struct numtx_s;
void FUN_00713060(NUHGOBJ_EVAL *object, i32 override_count, void *override_data,
                  numtx_s *matrices);

// FUNCTION: LEGOBATMAN 0x0072ea60
i32 FUN_0072ea60(Unk0072e970Obj *obj, Unk0072e970Anim *anim, f32 time,
                 void *matrices, i32 count) {
  i32 joint_count = obj->f168;
  if (joint_count < count) {
    return 0;
  }
  if (anim == NULL) {
    obj->f168 = count;
    FUN_00713060((NUHGOBJ_EVAL *)obj, 0, anim, (numtx_s *)matrices);
    obj->f168 = joint_count;
    return 1;
  }
  if (anim->count != joint_count) {
    return 0;
  }
  if (anim->count < count) {
    return 0;
  }
  Unk0072e970Buf buffer;
  NUVEC root_translation;
  anim->count = count;
  obj->f168 = count;
  NuAnimBuffCreateScratch((nuanimbuff_s *)&buffer);
  buffer.joint_count = anim->count;
  f32 adjusted_time = time - 1.0;
  // FUN_0072d530's joint range, with no first joint (as in FUN_0072e970).
  i32 first_joint = 0;
  i32 joints = first_joint != 0 ? first_joint + 1 : obj->f168;
  FUN_0070c860(anim, adjusted_time, &buffer, joints, first_joint, obj);
  FUN_0072d000(&buffer, obj, matrices, NULL, &root_translation.x, NULL);
  NuAnimBuffDestroyScratch((nuanimbuff_s *)&buffer);
  anim->count = joint_count;
  obj->f168 = joint_count;
  return 1;
}

union DWA_CURVE_CELL;
struct AnimHdrView;
void NuAnimDataCalcTimeV2(AnimHdrView *animation, f32 frame,
                          NUANIM_TIME2 *time);
void PCBuildLegacySkeletalJoint(DWA_CURVE_CELL *curves, i8 *formats,
                                u8 node_flags, NUANIM_TIME2 *time,
                                NUHGOBJ_EVAL_JOINT *joint, NUVEC *scale,
                                NUVEC *parent_scale, NUMTX *matrix,
                                NUHGOBJ_JOINT_OVERRIDE *override,
                                NUVEC *root_translation,
                                NUVEC *locator_translation);
void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);
// GLOBAL: LEGOBATMAN 0x029f3f58
extern i32 ddmaxjoints;
// GLOBAL: LEGOBATMAN 0x009696f0
extern NUMTX numtx_identity;

struct Unk0072eb50Obj {
  char pad0[0x168];
  i32 joint_count;            // 0x168
  NUHGOBJ_EVAL_JOINT *joints; // 0x16c
  char pad170[0x178 - 0x170];
  i32 override_map_count; // 0x178
  u8 *override_map;       // 0x17c
};
struct Unk0072eb50Anim {
  u32 magic;              // 0x00
  i16 node_count;         // 0x04
  i16 curve_count;        // 0x06
  u32 pad8;               // 0x08
  DWA_CURVE_CELL *curves; // 0x0c
  i8 *curve_types;        // 0x10
  i8 *node_flags;         // 0x14
};
typedef void (*Unk0072eb50RootFn)(NUMTX *, void *, NUVEC *, void *, NUVEC *,
                                  f32);

// FUNCTION: LEGOBATMAN 0x0072eb50
void FUN_0072eb50(Unk0072eb50Obj *object, Unk0072eb50Anim *animation, f32 time,
                  i32 override_count, NUHGOBJ_JOINT_OVERRIDE *overrides,
                  NUMTX *matrices, Unk0072eb50RootFn root_fn, void *root_data) {
  NUVEC scales[256];
  NUHGOBJ_JOINT_OVERRIDE *joint_overrides[256];
  NUANIM_TIME2 anim_time;
  NUMTX local_matrix;
  NUVEC translation;
  NUVEC locator_translation;
  u8 i;
  if ((animation->magic & 0xffffff00) == 0x414e4900) {
    FUN_0072e970((Unk0072e970Obj *)object, (Unk0072e970Anim *)animation, time,
                 (void *)override_count, overrides, matrices, (void *)root_fn,
                 root_data);
    return;
  }
  if (object->joint_count > ddmaxjoints) {
    ddmaxjoints = object->joint_count;
  }
  scales[255].x = 1.0f;
  scales[255].y = 1.0f;
  scales[255].z = 1.0f;
  NuAnimDataCalcTimeV2((AnimHdrView *)animation, time, &anim_time);
  if (override_count != 0) {
    memset(joint_overrides, 0, object->joint_count * 4);
    for (i = 0; (i32)i < override_count; ++i) {
      if ((i32)overrides[i].joint_index < object->override_map_count) {
        u8 index = object->override_map[overrides[i].joint_index];
        if (index != 255) {
          joint_overrides[index] = &overrides[i];
        }
      }
    }
  }
  for (i = 0; (i32)i < object->joint_count; ++i) {
    NUMTX *output = &matrices[i];
    NUHGOBJ_JOINT_OVERRIDE *override_anim;
    DWA_CURVE_CELL *curves;
    i8 *types;
    i32 flags;
    if ((i32)i >= animation->node_count) {
      *output = numtx_identity;
      continue;
    }
    override_anim = override_count != 0 ? joint_overrides[i] : NULL;
    curves = (DWA_CURVE_CELL *)((u32)animation->curves +
                                i * animation->curve_count * 4);
    types = &animation->curve_types[i * animation->curve_count];
    flags = animation->node_flags[i];
    if (i == 0) {
      PCBuildLegacySkeletalJoint(
          curves, types, flags, &anim_time, &object->joints[i], &scales[i],
          &scales[object->joints[i].parent_index], &local_matrix, override_anim,
          &translation, &locator_translation);
    } else {
      PCBuildLegacySkeletalJoint(curves, types, flags, &anim_time,
                                 &object->joints[i], &scales[i],
                                 &scales[object->joints[i].parent_index],
                                 &local_matrix, override_anim, NULL, NULL);
    }
    if (i == 0 && root_fn != NULL) {
      root_fn(&local_matrix, root_data, &translation, NULL,
              &locator_translation, 0.0f);
    }
    u8 parent = object->joints[i].parent_index;
    if (parent == 255) {
      if (flags & 0x40) {
        scales[i].x = 1.0f;
        scales[i].y = 1.0f;
        scales[i].z = 1.0f;
      }
      *output = local_matrix;
    } else {
      NuMtxMulVU0(output, &local_matrix, &matrices[parent]);
    }
  }
}

struct Unk0072ee60Anim {
  char pad0[4];
  u16 count;
  char pad6[0xd];
  u8 flag;
};
extern unsigned char ForceEulerToQuat;
extern int NumQuatPushes;
extern unsigned char QuatPushes[4];
void FUN_0072d530(Unk0072e970Buf *buf, Unk0072ee60Anim *anim, f32 t, i32 a,
                  f32 b, i32 c, Unk0072e970Obj *obj, f32 *v);
void FUN_0070d900(Unk0072ee60Anim *anim, f32 t, Unk0072e970Buf *buf, f32 w,
                  i32 a, i32 b, f32 *out, Unk0072e970Obj *obj);

// STUB: LEGOBATMAN 0x0072ee60
void FUN_0072ee60(Unk0072e970Obj *obj, Unk0072ee60Anim *a1, f32 t1,
                  Unk0072ee60Anim *a2, f32 t2, f32 w, void *a4, void *a5,
                  void *a6, void *a7, void *a8) {
  Unk0072e970Buf buf;
  NUVEC root;
  __declspec(align(16)) f32 blend[12];
  buf.max_joints = globalbuffer->count;
  buf.joint_count = 0;
  void *p = NuScratchAlloc32((buf.max_joints + 1) * 0x30);
  buf.joints = (void *)(((u32)p + 0xf) & ~0xf);
  buf.joint_flags = (u8 *)NuScratchAlloc32(buf.max_joints);
  root.x = root.y = root.z = 0.0f;
  unsigned char prev = ForceEulerToQuat;
  unsigned char nv = (a1->flag | a2->flag) & 1 | prev;
  if (NumQuatPushes < 4) {
    QuatPushes[NumQuatPushes++] = ForceEulerToQuat;
    ForceEulerToQuat = nv;
  } else {
    Unk_006fceb0();
  }
  FUN_0072d530(&buf, a1, t1, 1, 0.0f, 0, obj, blend);
  buf.joint_count = a2->count;
  f32 adjusted = t2 - 1.0;
  FUN_0070d900(a2, adjusted, &buf, w, obj->f168, 0, blend, obj);
  if (a4 != NULL && JointProcAnimFn != NULL) {
    JointProcAnimFn(&buf, obj, a4, a5);
  }
  FUN_0072d000(&buf, obj, a6, a7, &root.x, a8);
  NuScratchRelease();
  NuScratchRelease();
  if (NumQuatPushes != 0) {
    ForceEulerToQuat = QuatPushes[--NumQuatPushes];
  } else {
    Unk_006fceb0();
  }
}

// FUNCTION: LEGOBATMAN 0x0072efe0
void Unk_0072efe0(Unk0072e970Obj *obj, Unk0072ee60Anim *a1, f32 t1,
                  Unk0072ee60Anim *a2, f32 t2, f32 w, void *a4, void *a5,
                  void *a6, void *a7, void *a8) {
  if ((*(u32 *)a1 & 0xffffff00) == 0x414e4900) {
    FUN_0072ee60(obj, a1, t1, a2, t2, w, a4, a5, a6, a7, a8);
    return;
  }
  Unk_006fceb0();
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00730880
void NuTimeBarInit(void) {
  VARIPTR unused_buffer;
  unused_buffer.addr = 0;
  NuTimeBarInitEx(NULL, unused_buffer);
}

#include "../numath/numtx.h"

#include "../numath/nuvec.h"

#include "nucamera.h"

extern NUCAMERA NuPortalRestoreCamera;

void NuRndrBoundingBox(NUVEC *minimum, NUVEC *maximum, NUMTX *matrix,
                       u32 colour);

void NuCameraSet(NUCAMERA *camera);

extern NUCAMERA NuPortalDebugCamera;

extern i32 NuPortalCameraSelect;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00730890
void NuPortalDrawDebugBox(NUVEC *center, NUVEC *extent, i32 colour) {
  __declspec(align(16)) NUVEC maximum;
  __declspec(align(16)) NUVEC minimum;
  maximum.x = center->x + extent->x;
  maximum.y = center->y + extent->y;
  maximum.z = center->z + extent->z;
  minimum.x = center->x - extent->x;
  minimum.y = center->y - extent->y;
  minimum.z = center->z - extent->z;
  if (NuPortalCameraSelect == 1) {
    NuCameraSet(&NuPortalDebugCamera);
  }
  NuRndrBoundingBox(&minimum, &maximum, &NuMtxSetIdentityTemplate, colour);
  if (NuPortalCameraSelect == 1) {
    NuCameraSet(&NuPortalRestoreCamera);
  }
}

#include "../numath/nuplane.h"

// TCS layout, from saga-pc nu2api/nu3d_includes.cpp
typedef struct NUPORTAL { // size 0x20
  NUPLANE plane;          // 0x00
  NUVEC *vertices;        // 0x10
  i16 vertex_count;       // 0x14
  u16 front_room;         // 0x16
  u16 back_room;          // 0x18
  i8 id;                  // 0x1a
  u8 unknown_1b[0x1];     // 0x1b
  u32 flags;              // 0x1c
} NUPORTAL;

typedef struct NUGSCNROOM_s { // size 0x18
  i16 *instance_indices;      // 0x00
  NUPLANE *planes;            // 0x04
  i16 *portal_indices;        // 0x08
  i16 instance_count;         // 0x0c
  u8 plane_count;             // 0x0e
  u8 portal_count;            // 0x0f
  u32 flags;                  // 0x10
  u8 priority;                // 0x14
  u8 unknown_15[3];           // 0x15
} NUGSCNROOM;

void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
f32 NuPlnLine3(NUPLANE *plane, NUVEC *pnt, NUVEC *v, NUVEC *out);
f32 NuVecNorm(NUVEC *out, NUVEC *v);
extern i32 NuPortalDebugEnabled;

// FUNCTION: LEGOBATMAN 0x00730930
static void drawFullPortal(NUPORTAL *portal, NUGSCNROOM *room) {
  i32 i;
  NUVEC nearest;
  NUVEC direction;
  if (NuPortalDebugEnabled == 0) {
    return;
  }
  if (NuPortalCameraSelect == 1) {
    NuCameraSet(&NuPortalDebugCamera);
  }
  for (i = 0; i < portal->vertex_count; ++i) {
    NUVEC *a = &portal->vertices[i];
    NUVEC *b = &portal->vertices[(i + 1) % portal->vertex_count];
    NuVecSub(&direction, a, b);
    NuRndrLine3dDbg(a->x, a->y, a->z, b->x, b->y, b->z, (i32)0xffff00ffU);
  }
  for (i = 0; i < portal->vertex_count; ++i) {
    f32 nearest_distance;
    i32 plane_index;
    NuVecSub(&direction, &portal->vertices[i], &NuPortalWorldCamera);
    NuVecNorm(&direction, &direction);
    nearest_distance = 3.402823466e+38f;
    nearest.x = 0.0f;
    nearest.y = 0.0f;
    nearest.z = 0.0f;
    for (plane_index = 0; plane_index < room->plane_count; ++plane_index) {
      NUVEC point;
      f32 distance = NuPlnLine3(&room->planes[plane_index],
                                &portal->vertices[i], &direction, &point);
      if (distance > 0.0f && distance < nearest_distance) {
        nearest = point;
        nearest_distance = distance;
      }
    }
    NuRndrLine3dDbg(nearest.x, nearest.y, nearest.z, portal->vertices[i].x,
                    portal->vertices[i].y, portal->vertices[i].z,
                    (i32)0xffff00ffU);
  }
  if (NuPortalCameraSelect == 1) {
    NuCameraSet(&NuPortalRestoreCamera);
  }
}

struct Unk00731950Tex {
  char pad0[8];
  char name[16];
  i32 refcnt;
};
struct Unk00731950List {
  i32 *ids;
  i32 count;
  Unk00731950Tex **tex;
};
extern Unk00731950Tex **g_unk029f1884;
int NuTexGetUnresolvedTextureTIDPS();
void Unk_006fcec0(void);

typedef struct NUPORTAL_FRUSTUM { // size 0xa0
  f32 transposed_planes[32];      // 0x00
  NUPLANE *planes;                // 0x80
  NUVEC minimum;                  // 0x84
  NUVEC maximum;                  // 0x90
  i16 plane_count;                // 0x9c
  i16 room_id;                    // 0x9e
} NUPORTAL_FRUSTUM;

// Partial view of the scene (TCS NUGSCN layout, offsets checked against
// 0x731560, 0x731370 and 0x731140).
typedef struct PortalScene {
  char pad0[0x6c];
  i32 max_portals;   // 0x6c
  NUPORTAL *portals; // 0x70
  i32 num_rooms;     // 0x74
  NUGSCNROOM *rooms; // 0x78
  char pad7c[0x9c - 0x7c];
  NUPORTAL_FRUSTUM *portal_frusta[16]; // 0x9c
  i32 num_portal_frusta;               // 0xdc
  i32 camera_room;                     // 0xe0
  i32 portal_depth;                    // 0xe4
  char pade8[0xf0 - 0xe8];
  i32 sphere_count;          // 0xf0
  i32 portal_instance_count; // 0xf4
  char *spheres;             // 0xf8
} PortalScene;
void FUN_0071d800(void *center, f32 radius, u32 colour, f32 a);

void NuVecMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);
void NuVecScale(NUVEC *out, NUVEC *v, float s);
void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
extern NUCAMERA global_camera;

struct Unk00730b40Vert {
  f32 x, y, z, w;
  u32 col;
  f32 u, v;
};
i32 FUN_0071b1e0(f32 *p, void *material, i32 count);
extern const f64 g_unk00851018;

// FUNCTION: LEGOBATMAN 0x00730b40
static void drawPortalRectangle(NUVEC *minimum, NUVEC *maximum, i32 colour) {
  Unk00730b40Vert vertices[8];
  vertices[0].x = minimum->x * 0.5 + 0.5;
  vertices[0].y = 0.5 - minimum->y * 0.5;
  vertices[0].z = 1.0f;
  vertices[0].col = (u32)colour;
  vertices[1].x = minimum->x * 0.5 + 0.5;
  vertices[1].y = 0.5 - maximum->y * 0.5;
  vertices[1].z = 1.0f;
  vertices[1].col = (u32)colour;
  vertices[2].x = minimum->x * 0.5 + 0.5;
  vertices[2].y = 0.5 - maximum->y * 0.5;
  vertices[2].z = 1.0f;
  vertices[2].col = (u32)colour;
  vertices[3].x = maximum->x * 0.5 + 0.5;
  vertices[3].y = 0.5 - maximum->y * 0.5;
  vertices[3].z = 1.0f;
  vertices[3].col = (u32)colour;
  vertices[4].x = maximum->x * 0.5 + 0.5;
  vertices[4].y = 0.5 - maximum->y * 0.5;
  vertices[4].z = 1.0f;
  vertices[4].col = (u32)colour;
  vertices[5].x = maximum->x * 0.5 + 0.5;
  vertices[5].y = 0.5 - minimum->y * 0.5;
  vertices[5].z = 1.0f;
  vertices[5].col = (u32)colour;
  vertices[6].x = maximum->x * 0.5 + 0.5;
  vertices[6].y = 0.5 - minimum->y * 0.5;
  vertices[6].z = 1.0f;
  vertices[6].col = (u32)colour;
  vertices[7].x = minimum->x * 0.5 + 0.5;
  vertices[7].y = 0.5 - minimum->y * 0.5;
  vertices[7].z = 1.0f;
  vertices[7].col = (u32)colour;
  FUN_0071b1e0((f32 *)vertices, 0, 8);
}

// FUNCTION: LEGOBATMAN 0x00730c80
void drawInitialFrustum(void) {
  NUVEC rays[4];
  NUVEC corners[4];
  i32 i;
  if (NuPortalDebugEnabled == 0) {
    return;
  }
  rays[0].x = zx * -1.0;
  rays[0].y = zy * -1.0;
  rays[0].z = 1.0f;
  NuVecMtxRotate(&rays[0], &rays[0], &global_camera.mtx);
  rays[1].x = zx * -1.0;
  rays[1].y = zy;
  rays[1].z = 1.0f;
  NuVecMtxRotate(&rays[1], &rays[1], &global_camera.mtx);
  rays[2].x = zx;
  rays[2].y = zy;
  rays[2].z = 1.0f;
  NuVecMtxRotate(&rays[2], &rays[2], &global_camera.mtx);
  rays[3].x = zx;
  rays[3].y = zy * -1.0;
  rays[3].z = 1.0f;
  NuVecMtxRotate(&rays[3], &rays[3], &global_camera.mtx);
  for (i = 0; i < 4; ++i) {
    NuVecScale(&corners[i], &rays[i], 0.2f);
    NuVecAdd(&corners[i], &corners[i], &NuPortalWorldCamera);
  }
  if (NuPortalCameraSelect == 1) {
    NuCameraSet(&NuPortalDebugCamera);
  }
  for (i = 0; i < 4; ++i) {
    NUVEC *a = &corners[i];
    NUVEC *b = &corners[(i + 1) % 4];
    NuRndrLine3dDbg(NuPortalWorldCamera.x, NuPortalWorldCamera.y,
                    NuPortalWorldCamera.z, a->x, a->y, a->z, -1);
    NuRndrLine3dDbg(a->x, a->y, a->z, b->x, b->y, b->z, (i32)0xffff0000U);
  }
  if (NuPortalCameraSelect == 1) {
    NuCameraSet(&NuPortalRestoreCamera);
  }
}

// FUNCTION: LEGOBATMAN 0x00730e70
static void drawPartialPortal(NUPORTAL *portal, NUGSCNROOM *room,
                              NUVEC *minimum, NUVEC *maximum) {
  NUVEC rays[4];
  NUVEC corners[4];
  NUVEC nearest;
  i32 i;
  f32 temp3;
  if (NuPortalDebugEnabled == 0) {
    return;
  }
  temp3 = minimum->x;
  rays[0].x = temp3 * zx;
  rays[0].y = zy * minimum->y;
  rays[0].z = 1.0f;
  NuVecMtxRotate(&rays[0], &rays[0], &global_camera.mtx);
  rays[1].x = minimum->x * zx;
  rays[1].y = maximum->y * zy;
  rays[1].z = 1.0f;
  NuVecMtxRotate(&rays[1], &rays[1], &global_camera.mtx);
  rays[2].x = maximum->x * zx;
  rays[2].y = maximum->y * zy;
  rays[2].z = 1.0f;
  NuVecMtxRotate(&rays[2], &rays[2], &global_camera.mtx);
  rays[3].x = maximum->x * zx;
  rays[3].y = zy * minimum->y;
  rays[3].z = 1.0f;
  NuVecMtxRotate(&rays[3], &rays[3], &global_camera.mtx);
  for (i = 0; i < 4; ++i) {
    NuPlnLine3(&portal->plane, &NuPortalWorldCamera, &rays[i], &corners[i]);
  }
  if (NuPortalCameraSelect == 1) {
    NuCameraSet(&NuPortalDebugCamera);
  }
  drawPortalRectangle(minimum, maximum, 0xff00);
  for (i = 0; i < 4; ++i) {
    NUVEC *a = &corners[i];
    NUVEC *b = &corners[(i + 1) % 4];
    NuRndrLine3dDbg(a->x, a->y, a->z, b->x, b->y, b->z, (i32)0xff0000ffU);
  }
  for (i = 0; i < 4; ++i) {
    f32 nearest_distance;
    i32 plane_index;
    NuVecNorm(&rays[i], &rays[i]);
    nearest_distance = 3.402823466e+38f;
    nearest.x = 0.0f;
    nearest.y = 0.0f;
    nearest.z = 0.0f;
    for (plane_index = 0; plane_index < room->plane_count; ++plane_index) {
      NUVEC point;
      f32 distance =
          NuPlnLine3(&room->planes[plane_index], &corners[i], &rays[i], &point);
      if (distance > 0.0f && nearest_distance > distance) {
        nearest = point;
        nearest_distance = distance;
      }
    }
    NuRndrLine3dDbg(nearest.x, nearest.y, nearest.z, corners[i].x, corners[i].y,
                    corners[i].z, (i32)0xff0000ffU);
  }
  if (NuPortalCameraSelect == 1) {
    NuCameraSet(&NuPortalRestoreCamera);
  }
}

// FUNCTION: LEGOBATMAN 0x00731140
static void drawSceneSphere(PortalScene *scene, i32 sphere_index) {
  if (sphere_index != -1 && sphere_index < scene->sphere_count) {
    char *sphere = scene->spheres + sphere_index * 16;
    FUN_0071d800(sphere, *(f32 *)(sphere + 0xc), 0x400000, 1.0f);
  }
}

NUPORTAL_FRUSTUM *buildFrustrum(NUVEC *minimum, NUVEC *maximum, i16 room_id);
NUPORTAL_FRUSTUM *copyFrustrum(NUPORTAL_FRUSTUM *source);
void computePortalExtents(NUPORTAL *portal, NUVEC *maximum, NUVEC *minimum);
NUPORTAL_FRUSTUM *allocateFrustrum(i32 plane_count);
void transposeClipPlanes(NUPORTAL_FRUSTUM *frustum);
void NuVecCross(NUVEC *out, const NUVEC *left, const NUVEC *right);
extern NUMTX NuPortalLocalView;

// Stand-in for 0x00719470 (lives in nuportal_unk.cpp): gives clipPartialPortal
// its register convention.
static i32 intersectPortalExtents(NUVEC *minimum, NUVEC *maximum,
                                  NUVEC *first_minimum, NUVEC *first_maximum,
                                  NUVEC *second_minimum,
                                  NUVEC *second_maximum) {
  if (second_maximum->x <= first_minimum->x ||
      second_maximum->y <= first_minimum->y ||
      second_minimum->x >= first_maximum->x ||
      second_minimum->y >= first_maximum->y) {
    return 0;
  }
  if (second_minimum->x > first_minimum->x) {
    minimum->x = second_minimum->x;
  } else {
    minimum->x = first_minimum->x;
  }
  if (second_minimum->y > first_minimum->y) {
    minimum->y = second_minimum->y;
  } else {
    minimum->y = first_minimum->y;
  }
  if (second_maximum->x < first_maximum->x) {
    maximum->x = second_maximum->x;
  } else {
    maximum->x = first_maximum->x;
  }
  if (second_maximum->y < first_maximum->y) {
    maximum->y = second_maximum->y;
  } else {
    maximum->y = first_maximum->y;
  }
  return 1;
}

// Stand-in for 0x00719110 (lives in nuportal_unk.cpp): gives roomRecursive its
// register convention.
static i32 clipPortalAgainstFrustrum(PortalScene *scene, i16 room_id,
                                     NUPORTAL *portal,
                                     NUPORTAL_FRUSTUM *frustum, i16 next_room) {
  i32 total_inside;
  i32 plane_index;
  if (scene->rooms[room_id].priority < scene->rooms[next_room].priority) {
    f32 distance = portal->plane.a * NuPortalWorldCamera.x +
                   portal->plane.b * NuPortalWorldCamera.y +
                   portal->plane.c * NuPortalWorldCamera.z + portal->plane.d;
    if (portal->back_room == (u16)room_id && distance < 0.0f) {
      return 0;
    }
    if (portal->front_room == (u16)room_id && distance > 0.0f) {
      return 0;
    }
  }
  total_inside = 0;
  for (plane_index = 0; plane_index < frustum->plane_count; ++plane_index) {
    i32 outside = 0;
    i32 vertex_index;
    for (vertex_index = 0; vertex_index < portal->vertex_count;
         ++vertex_index) {
      f32 distance =
          portal->vertices[vertex_index].x * frustum->planes[plane_index].a +
          portal->vertices[vertex_index].y * frustum->planes[plane_index].b +
          frustum->planes[plane_index].c * portal->vertices[vertex_index].z +
          frustum->planes[plane_index].d;
      if (distance >= 0.0f) {
        ++total_inside;
      } else {
        ++outside;
      }
    }
    if (outside == portal->vertex_count) {
      return 0;
    }
  }
  return total_inside == frustum->plane_count * portal->vertex_count ? 1 : 2;
}

// Stand-in for 0x00719530 (lives in nuportal_unk.cpp): gives roomRecursive its
// register convention.
static NUPORTAL_FRUSTUM *buildPortalFrustrum(NUPORTAL *portal, i32 room_id) {
  NUPORTAL_FRUSTUM *frustum = allocateFrustrum(portal->vertex_count);
  NUVEC camera_position;
  frustum->room_id = room_id;
  camera_position.x = NuPortalLocalView.m30;
  camera_position.y = NuPortalLocalView.m31;
  camera_position.z = NuPortalLocalView.m32;
  f32 camera_side = portal->plane.a * NuPortalLocalView.m30 +
                    portal->plane.b * NuPortalLocalView.m31 +
                    portal->plane.c * NuPortalLocalView.m32 + portal->plane.d;
  i32 i;
  for (i = 0; i < portal->vertex_count; ++i) {
    NUVEC normal;
    NUVEC second;
    NuVecSub(&normal, &camera_position, &portal->vertices[i]);
    NuVecSub(&second, &camera_position,
             &portal->vertices[(i + 1) % portal->vertex_count]);
    NuVecCross(&normal, &normal, &second);
    NuVecNorm(&normal, &normal);
    if (camera_side < 0.0f) {
      frustum->planes[i].a = normal.x;
      frustum->planes[i].b = normal.y;
      frustum->planes[i].c = normal.z;
      frustum->planes[i].d =
          -(normal.x * camera_position.x + normal.y * camera_position.y +
            normal.z * camera_position.z);
    } else {
      frustum->planes[i].a = -normal.x;
      frustum->planes[i].b = -normal.y;
      frustum->planes[i].c = -normal.z;
      frustum->planes[i].d = normal.x * camera_position.x +
                             normal.y * camera_position.y +
                             normal.z * camera_position.z;
    }
  }
  computePortalExtents(portal, &frustum->maximum, &frustum->minimum);
  transposeClipPlanes(frustum);
  return frustum;
}

extern NUPLANE NuPortalCameraPlane;
struct PFR_ROOM;
struct PFR_SCN;
void PortalFlagRoomVisible(PFR_ROOM *room, PFR_SCN *scene);
void FUN_006ef5e0(PortalScene *scene, NUGSCNROOM *room,
                  NUPORTAL_FRUSTUM *frustum);

// FUNCTION: LEGOBATMAN 0x00731180
// drawPartialPortal's caller.
static i32 clipPartialPortal(NUPORTAL *portal, NUGSCNROOM *room, i32 room_id,
                             NUPORTAL_FRUSTUM *frustum,
                             NUPORTAL_FRUSTUM **result) {
  i32 i;
  i32 in_front = 0;
  NUVEC portal_minimum;
  NUVEC portal_maximum;
  for (i = 0; i < portal->vertex_count; ++i) {
    NUVEC *vertex = &portal->vertices[i];
    f32 distance = NuPortalCameraPlane.a * vertex->x +
                   NuPortalCameraPlane.b * vertex->y +
                   NuPortalCameraPlane.c * vertex->z + NuPortalCameraPlane.d;
    if (distance > 0.0f) {
      ++in_front;
    }
  }
  if (in_front == 0) {
    return 0;
  }
  if (in_front != portal->vertex_count) {
    return 4;
  }
  computePortalExtents(portal, &portal_maximum, &portal_minimum);
  if (!intersectPortalExtents(&portal_minimum, &portal_maximum,
                              &frustum->minimum, &frustum->maximum,
                              &portal_minimum, &portal_maximum)) {
    return 0;
  }
  drawPartialPortal(portal, room, &portal_minimum, &portal_maximum);
  *result = buildFrustrum(&portal_minimum, &portal_maximum, room_id);
  return 1;
}

extern i16 NuPortalRoomsVisited[16];
extern i16 NuPortalCameraRoom;

// FUNCTION: LEGOBATMAN 0x00731370
static void roomRecursive(PortalScene *scene, NUPORTAL_FRUSTUM *frustum,
                          i16 room_id, i16 previous_room, i32 depth) {
  NUGSCNROOM *room = &scene->rooms[room_id];
  NUPORTAL_FRUSTUM *next;
  i32 i;
  for (i = 0; i < depth - 1; ++i) {
    if (NuPortalRoomsVisited[i] == room_id) {
      return;
    }
  }
  if (depth < 16) {
    NuPortalRoomsVisited[depth] = room_id;
    if (room_id == NuPortalCameraRoom) {
      PortalFlagRoomVisible((PFR_ROOM *)room, (PFR_SCN *)scene);
    } else {
      FUN_006ef5e0(scene, room, frustum);
    }
    room->flags |= 4;
    if (depth >= scene->portal_depth) {
      return;
    }
    for (i = 0; (u32)i < room->portal_count; ++i) {
      NUPORTAL *portal = &scene->portals[room->portal_indices[i]];
      i16 next_room = portal->front_room;
      i32 clip;
      if (portal->front_room == (u16)room_id) {
        next_room = portal->back_room;
      }
      if (next_room == previous_room) {
        continue;
      }
      clip = (portal->flags & 1) != 0
                 ? clipPortalAgainstFrustrum(scene, room_id, portal, frustum,
                                             next_room)
                 : 0;
      switch (clip) {
      case 0:
        break;
      case 1: {
        drawFullPortal(portal, &scene->rooms[next_room]);
        next = buildPortalFrustrum(portal, next_room);
        roomRecursive(scene, next, next_room, room_id, depth + 1);
        break;
      }
      case 2: {
        switch (clipPartialPortal(portal, &scene->rooms[next_room], next_room,
                                  frustum, &next)) {
        case 1:
          roomRecursive(scene, next, next_room, room_id, depth + 1);
          break;
        case 4:
          next = copyFrustrum(frustum);
          next->room_id = next_room;
          roomRecursive(scene, next, next_room, room_id, depth + 1);
          break;
        }
        break;
      }
      default:
        roomRecursive(scene, frustum, next_room, room_id, depth + 1);
        break;
      }
    }
  } else {
    Unk_006fcec0();
  }
}

// GLOBAL: LEGOBATMAN 0x029f3ff0
extern NUVEC *NuPortalOverrideCamera;
// GLOBAL: LEGOBATMAN 0x009a7214
extern i32 PCPortalsEnabled;
// GLOBAL: LEGOBATMAN 0x029e3c64
extern i32 *NuPortalFrustumCount;
// GLOBAL: LEGOBATMAN 0x029e3ad8
extern NUPORTAL_FRUSTUM **NuPortalFrusta;
// GLOBAL: LEGOBATMAN 0x029ee868
extern NUCAMERA *NuPortalCamera;
// GLOBAL: LEGOBATMAN 0x029df930
extern NUMTX NuPortalLocalView;
// GLOBAL: LEGOBATMAN 0x029f1d00
extern NUPLANE NuPortalNearPlane;
// GLOBAL: LEGOBATMAN 0x029e3c48
extern NUPLANE NuPortalCameraPlane;
// GLOBAL: LEGOBATMAN 0x009695ec
extern NUVEC NuPortalBoundsMinusOne;
// GLOBAL: LEGOBATMAN 0x009695e0
extern NUVEC NuPortalBoundsOne;
// GLOBAL: LEGOBATMAN 0x009a7218
extern i32 NuPortalDebugDraw;
extern "C" void Initialise_PS(void *state);
struct SAIV_SCN;
void SetAllInstancesVisible(SAIV_SCN *scene);
void SetAllInstancesHidden(SAIV_SCN *scene);
i16 NuPortalWhichRoom(PortalScene *scene, NUVEC *position);

// FUNCTION: LEGOBATMAN 0x00731560
i32 NuPortalVisibility(PortalScene *scene) {
  NUVEC *camera_position;
  f32 near_clip;
  NUVEC near_position;
  NUPORTAL_FRUSTUM *frustum;
  i16 camera_room;
  u32 i;
  Initialise_PS(scene);
  camera_position = NuPortalOverrideCamera != NULL ? NuPortalOverrideCamera
                                                   : &NuPortalWorldCamera;
  if (PCPortalsEnabled == 0) {
    SetAllInstancesVisible((SAIV_SCN *)scene);
    return 0;
  }
  if (scene->max_portals == 0 || scene->num_rooms == 0 ||
      scene->portal_instance_count == 0) {
    return 0;
  }
  NuPortalFrustumCount = &scene->num_portal_frusta;
  scene->num_portal_frusta = 0;
  NuPortalFrusta = scene->portal_frusta;
  SetAllInstancesHidden((SAIV_SCN *)scene);
  NuPortalCamera = &global_camera;
  NuPortalLocalView = global_camera.mtx;
  NuPortalWorldCamera = *(NUVEC *)&global_camera.mtx.m30;
  near_clip = global_camera.near_clip;
  camera_room = NuPortalCameraRoom = NuPortalWhichRoom(scene, camera_position);
  scene->camera_room = camera_room;
  if (camera_room == -1) {
    return 0;
  }
  NuPortalCameraPlane.a = NuPortalNearPlane.a = NuPortalLocalView.m20;
  NuPortalCameraPlane.b = NuPortalNearPlane.b = NuPortalLocalView.m21;
  NuPortalCameraPlane.c = NuPortalNearPlane.c = NuPortalLocalView.m22;
  near_position.x = near_clip * NuPortalLocalView.m20 + NuPortalWorldCamera.x;
  near_position.y = near_clip * NuPortalLocalView.m21 + NuPortalWorldCamera.y;
  near_position.z = near_clip * NuPortalLocalView.m22 + NuPortalWorldCamera.z;
  NuPortalNearPlane.d = -(NuPortalNearPlane.a * near_position.x +
                          NuPortalNearPlane.b * near_position.y +
                          NuPortalNearPlane.c * near_position.z);
  NuPortalCameraPlane.d = -(NuPortalCameraPlane.a * NuPortalWorldCamera.x +
                            NuPortalCameraPlane.b * NuPortalWorldCamera.y +
                            NuPortalCameraPlane.c * NuPortalWorldCamera.z);
  frustum = buildFrustrum(&NuPortalBoundsMinusOne, &NuPortalBoundsOne, -2);
  drawInitialFrustum();
  for (i = 0; i < (u32)scene->num_rooms; ++i) {
    u32 *flags = &scene->rooms[i].flags;
    *flags &= ~4U;
  }
  roomRecursive(scene, frustum, (u16)NuPortalCameraRoom, -1, 0);
  drawSceneSphere(scene, NuPortalDebugDraw);
  return 1;
}

void Unk_006fcec0(i32 x);
struct Unk00731760Scene {
  i32 *table;
  i32 count;
  char pad8[0x110 - 8];
  i32 *p110;
};
int FUN_00728340(Unk00731760Scene *scene, int id);
// Stand-in for 0x007282e0 (lives in numtl_unk.cpp): lets FUN_00731760 see
// that the call preserves edx. The Unk00731760Scene parameter keeps the symbol
// distinct from the real NuTexAddReference.
__declspec(noinline) void NuTexAddReference(i32 tex_id,
                                            Unk00731760Scene *scene) {
  if (tex_id <= 0)
    return;
  Unk00731950Tex *tex = g_unk029f1884[tex_id - 1];
  if (tex != 0)
    tex->refcnt++;
}

// FUNCTION: LEGOBATMAN 0x00731760
int FUN_00731760(Unk00731760Scene *scene, int id) {
  if (id == -1) {
    return 0;
  }
  int idx = id & 0x3fff;
  if (idx < scene->count && idx >= 0) {
    if (id & 0x4000) {
      int r = FUN_00728340(scene, id);
      if (r != 0) {
        return r;
      }
      Unk_006fcec0();
      int tid = NuTexGetUnresolvedTextureTIDPS();
      NuTexAddReference(tid, scene);
      return tid;
    }
    return scene->table[id];
  }
  Unk_006fcec0(*scene->p110);
  return 0;
}

struct Unk007317d0Mtl {
  char pad0[0x44];
  u32 flags44;
  char pad48[0x74 - 0x48];
  i16 w74;
  char pad76[0xb8 - 0x76];
  i32 f_b8, f_bc, f_c0, f_c4;
  char pad_c8[0xe8 - 0xc8];
  i32 f_e8, f_ec;
  char pad_f0[0xfc - 0xf0];
  i32 f_fc, f_100, f_104, f_108, f_10c, f_110;
  char pad114[0x24c - 0x114];
  i32 f_24c;
  char pad250[0x298 - 0x250];
  i32 f_298, f_29c;
  char pad2a0[0x2c0 - 0x2a0];
  u16 w2c0;
};
struct Unk007317d0Scene {
  char pad0[0xc];
  Unk007317d0Mtl **mtls;
  i32 count;
};
void _NuMtlUpdatePS(Unk007317d0Mtl *m);
void FUN_006f0c00(Unk007317d0Scene *s);

// FUNCTION: LEGOBATMAN 0x007317d0
void FUN_007317d0(Unk007317d0Scene *s) {
  i32 i;
  for (i = 0; i < s->count; i++) {
    Unk007317d0Mtl *m = s->mtls[i];
    s->mtls[i]->w74 = 0;
    m->f_fc = FUN_00731760((Unk00731760Scene *)s, m->f_fc);
    m->f_e8 = FUN_00731760((Unk00731760Scene *)s, m->f_e8);
    m->f_100 = FUN_00731760((Unk00731760Scene *)s, m->f_100);
    m->f_ec = FUN_00731760((Unk00731760Scene *)s, m->f_ec);
    m->f_104 = FUN_00731760((Unk00731760Scene *)s, m->f_104);
    m->f_24c = FUN_00731760((Unk00731760Scene *)s, m->f_24c);
    m->f_108 = FUN_00731760((Unk00731760Scene *)s, m->f_108);
    m->f_b8 = FUN_00731760((Unk00731760Scene *)s, m->f_b8);
    m->f_bc = FUN_00731760((Unk00731760Scene *)s, m->f_bc);
    m->f_c0 = FUN_00731760((Unk00731760Scene *)s, m->f_c0);
    m->f_c4 = FUN_00731760((Unk00731760Scene *)s, m->f_c4);
    m->f_10c = FUN_00731760((Unk00731760Scene *)s, m->f_10c);
    m->f_110 = FUN_00731760((Unk00731760Scene *)s, m->f_110);
    m->f_298 = FUN_00731760((Unk00731760Scene *)s, m->f_298);
    m->f_29c = FUN_00731760((Unk00731760Scene *)s, m->f_29c);
    s->mtls[i]->flags44 &= 0xffbfffff;
    Unk007317d0Mtl *m2 = s->mtls[i];
    _NuMtlUpdatePS(m2);
    m2->w2c0 += 1;
  }
  FUN_006f0c00(s);
}

// FUNCTION: LEGOBATMAN 0x00731950
int FUN_00731950(Unk00731950List *list, int tid) {
  Unk00731950Tex *texture;
  i32 result = -1;
  u32 i;
  i32 j;
  i32 matched;

  if (tid != 0) {
    if (tid == NuTexGetUnresolvedTextureTIDPS()) {
      if (tid > 0) {
        Unk00731950Tex *ref_texture = g_unk029f1884[tid - 1];
        if (ref_texture != NULL) {
          --ref_texture->refcnt;
        }
      }
    } else {
      texture = tid <= 0 ? NULL : g_unk029f1884[tid - 1];
      for (i = 0; i != (u32)list->count; ++i) {
        matched = 1;
        for (j = 0; j < 16; ++j) {
          if (texture->name[j] != list->tex[i]->name[j]) {
            matched = 0;
            break;
          }
        }
        if (!matched) {
          continue;
        }
        if (list->ids[i] != tid) {
          continue;
        }
        if (list->tex[i]->refcnt < 0) {
          if (tid > 0) {
            Unk00731950Tex *ref_texture = g_unk029f1884[tid - 1];
            if (ref_texture != NULL) {
              --ref_texture->refcnt;
            }
          }
          result = i | 0x4000;
        } else {
          result = i;
        }
        break;
      }
      if (result == -1) {
        Unk_006fcec0();
      }
    }
  }
  return result;
}

void FUN_006f0cd0(Unk00731950List *list);

struct Unk00731a50Sub {
  int pad0;
  int f4, f8, fc, f10;
  char pad14[0x34 - 0x14];
  int f34, f38;
  char pad3c[0x48 - 0x3c];
  int f48, f4c, f50, f54, f58, f5c;
  char pad60[0x198 - 0x60];
  int f198;
  char pad19c[0x1e4 - 0x19c];
  int f1e4, f1e8;
};
struct Unk00731a50Item {
  char pad0[0xb4];
  Unk00731a50Sub sub;
};

// FUNCTION: LEGOBATMAN 0x00731a50
void FUN_00731a50(Unk00731950List *list) {
  for (int i = 0; i < *(int *)((char *)list + 0x10); i++) {
    Unk00731a50Sub *s = &(*(Unk00731a50Item ***)((char *)list + 0xc))[i]->sub;
    s->f48 = FUN_00731950(list, s->f48);
    s->f34 = FUN_00731950(list, s->f34);
    s->f4c = FUN_00731950(list, s->f4c);
    s->f38 = FUN_00731950(list, s->f38);
    s->f50 = FUN_00731950(list, s->f50);
    s->f198 = FUN_00731950(list, s->f198);
    s->f54 = FUN_00731950(list, s->f54);
    s->f4 = FUN_00731950(list, s->f4);
    s->f8 = FUN_00731950(list, s->f8);
    s->fc = FUN_00731950(list, s->fc);
    s->f10 = FUN_00731950(list, s->f10);
    s->f58 = FUN_00731950(list, s->f58);
    s->f5c = FUN_00731950(list, s->f5c);
    s->f1e4 = FUN_00731950(list, s->f1e4);
    s->f1e8 = FUN_00731950(list, s->f1e8);
  }
  FUN_006f0cd0(list);
}

#include "../nucore/nufile.h"
#include "../nucore/nustring.h"
#include "../nucore/nuthread.h"

extern "C" int NuFileExtConvert(char *dest, char *path, i32 size);
extern "C" i32 NuFileRead(i32 file, void *buf, i32 size);
extern "C" i64 NuFileOpenSize(i32 id);
extern "C" void *NuPtrBlockFix(void *block);
i32 NuFileReadInt(int file);
u32 NuFileReadUnsignedInt(int file);
extern void FUN_006fcea0(...);
extern void FUN_006fcec0(...);
i32 FUN_006f0520(u32 *buf, u32 end, i32 file, char *path, void *scene);
i32 NuTexCreateNative(void *tex);
struct NuTexAnm;
NuTexAnm *NuTexAnimEnvCreate(int *heap, int p2, int p3, int p4);
struct NUDISPLAY_LIST_VIEW;
void FUN_00720810(NUDISPLAY_LIST_VIEW *sc, u32 *p);

struct Unk00731b70Tex {
  char pad0[0x18];
  i32 refcnt;
};
struct Unk00731b70Anim {
  Unk00731b70Anim *next; // 0x00
  Unk00731b70Anim *prev; // 0x04
  u32 ids;               // 0x08
  i16 count;             // 0x0c
  u8 flags;              // 0x0e
  u8 pad0f;
  u32 mtl;              // 0x10
  NuTexAnm *env;        // 0x14
  u32 pad18;            // 0x18
  const char *progname; // 0x1c
};
struct Unk00731b70Prog {
  Unk00731b70Prog *next; // 0x00
  u32 f4;
  char name[1]; // 0x08
};
struct Unk00731b70Node {
  void *list;            // 0x00
  Unk00731b70Node *link; // 0x04
  Unk00731b70Node *back; // 0x08
};
struct Unk00731b70Dl {
  char pad0[0x48];
  u8 *vis; // 0x48
  char pad4c[0x6c - 0x4c];
  i32 vcount; // 0x6c
  char pad70[0x80 - 0x70];
  u32 local_state; // 0x80
};
struct Unk00731b70Scene {
  u32 *tids;             // 0x00
  i32 ntex;              // 0x04
  Unk00731b70Tex **texs; // 0x08
  u32 *mtls;             // 0x0c
  char pad10[0x40 - 0x10];
  u32 f40, f44;
  char pad48[0x60 - 0x48];
  i32 nanim;              // 0x60
  Unk00731b70Anim *anims; // 0x64
  u16 *idtab;             // 0x68
  u32 f6c;
  char pad70[0xe4 - 0x70];
  u32 fe4;
  char pade8[0x110 - 0xe8];
  Unk00731b70Dl *dl; // 0x110
  char pad114[0x168 - 0x114];
  i32 charver; // 0x168
  char pad16c[0x1d4 - 0x16c];
  u32 f1d4, f1d8;
  char pad1dc[0x1f4 - 0x1dc];
  i32 legacy; // 0x1f4
};
i32 NuInitItemLinks(Unk00731b70Scene *scene, u32 *buf, u32 end, char *path);
void FUN_007317d0(Unk007317d0Scene *s);
void FUN_006f0da0(Unk00731b70Scene *scene);

// GLOBAL: LEGOBATMAN 0x029f4004
extern i32 g_unk029f4004;
// GLOBAL: LEGOBATMAN 0x029f3f4c
extern Unk00731b70Node *g_unk029f3f4c;
// GLOBAL: LEGOBATMAN 0x029f3f50
extern Unk00731b70Node *g_unk029f3f50;
// GLOBAL: LEGOBATMAN 0x009a6ddc
extern i32 g_unk009a6ddc;
// GLOBAL: LEGOBATMAN 0x00adf6d8
extern i32 g_unk00adf6d8;
// GLOBAL: LEGOBATMAN 0x029f3f48
extern Unk00731b70Prog *g_texAnmProgs;
// GLOBAL: LEGOBATMAN 0x00adf6d4
extern int DAT_00adf6d4;

static __forceinline void QfntTexAnimAddList(Unk00731b70Anim *anims) {
  Unk00731b70Node *node;
  if (anims == 0) {
    return;
  }
  NuThreadCriticalSectionBegin(g_unk009a6ddc);
  node = g_unk029f3f50;
  if (node != 0) {
    Unk00731b70Node **link = &node->link;
    Unk00731b70Node *tail;
    if (*link == 0) {
      FUN_006fcea0();
    }
    g_unk029f3f50 = *link;
    tail = g_unk029f3f4c;
    *link = tail;
    node->back = 0;
    node->list = anims;
    if (tail != 0) {
      tail->back = node;
    }
    g_unk029f3f4c = node;
  }
  NuThreadCriticalSectionEnd(g_unk009a6ddc);
}

// STUB: LEGOBATMAN 0x00731b70
static Unk00731b70Scene *FUN_00731b70(char *path, u32 *buf, variptr_u end,
                                      u32 *data) {
  char converted_path[1024 + 1];
  Unk00731b70Scene *scene;
  i32 file;
  i32 size = 0;
  i32 version;
  i32 max_version;
  i32 i;
  u32 start = 0;
  u32 data_start;
  g_unk029f4004 = 0;
  if (data == 0) {
    u32 magic;
    u32 file_version;
    u32 gfx_offset;
    NuFileExtConvert(converted_path, path, sizeof(converted_path) - 1);
    if (*buf >= end.addr || *buf == 0 || end.addr == 0) {
      return 0;
    }
    start = *buf;
    file = NuFileOpen(converted_path, 0);
    if (file == 0) {
      FUN_006fcec0(converted_path);
      goto fail;
    }
    magic = NuFileReadUnsignedInt(file);
    size = -NuFileReadInt(file);
    file_version = NuFileReadUnsignedInt(file);
    gfx_offset = NuFileReadUnsignedInt(file);
    if (magic != 0x3032554e) {
      i32 remaining;
      i32 uploaded;
      i32 done;
      i32 chunk;
      i32 k;
      char *dest;
      u32 *header;
      NuFileClose(file);
      file = NuFileOpen(converted_path, 0);
      remaining = (i32)NuFileOpenSize(file);
      *buf = (*buf + 31) & ~31u;
      data_start = *buf;
      uploaded = FUN_006f0520(buf, end.addr, file, converted_path, 0);
      if (uploaded < 0) {
        goto fail;
      }
      remaining -= uploaded;
      *buf = (*buf + 31) & ~31u;
      header = (u32 *)*buf;
      *buf += remaining;
      if (*buf > end.addr) {
        FUN_006fcea0(converted_path);
        goto fail;
      }
      done = 0;
      dest = (char *)header;
      for (k = 0; k < remaining; k += 0x100000) {
        chunk = 0x100000;
        if (done + 0x100000 > remaining) {
          chunk = remaining - done;
        }
        NuFileRead(file, dest, chunk);
        dest += chunk;
        done += chunk;
        if (g_unk029f4004 != 0) {
          goto fail;
        }
      }
      size = remaining;
      header += 2;
      version = header[0];
      header += 4;
      scene = *(Unk00731b70Scene **)NuPtrBlockFix(header);
      NuFileClose(file);
      file = -1;
    } else {
      i32 done;
      i32 chunk;
      i32 k;
      i32 remaining;
      char *dest;
      if (gfx_offset == 0) {
        size = (i32)NuFileOpenSize(file);
      }
      data_start = (*buf + 31) & ~31u;
      *buf = data_start + size;
      if (*buf > end.addr) {
        FUN_006fcea0(converted_path);
        goto fail;
      }
      ((u32 *)data_start)[0] = 0x3032554e;
      ((u32 *)data_start)[1] = size;
      ((u32 *)data_start)[2] = file_version;
      ((u32 *)data_start)[3] = gfx_offset;
      dest = (char *)data_start + 16;
      remaining = size - 16;
      done = 0;
      for (k = 0; k < remaining; k += 0x100000) {
        chunk = 0x100000;
        if (done + 0x100000 > remaining) {
          chunk = size - done - 16;
        }
        NuFileRead(file, dest, chunk);
        dest += chunk;
        done += chunk;
        if (g_unk029f4004 != 0) {
          goto fail;
        }
      }
      version = ((u32 *)data_start)[2];
      scene = *(Unk00731b70Scene **)NuPtrBlockFix((u32 *)data_start + 6);
      if (gfx_offset != 0) {
        *buf = (*buf + 31) & ~31u;
        if (FUN_006f0520(buf, end.addr, file, converted_path, scene) < 0) {
          goto fail;
        }
      }
      NuFileClose(file);
      file = -1;
    }
  } else {
    data_start = (u32)data;
    version = data[2];
    scene = *(Unk00731b70Scene **)NuPtrBlockFix(data + 6);
  }
  if (scene == 0) {
    return 0;
  }
  max_version = 3;
  if (scene->charver > 0) {
    max_version = 4;
  }
  if (version < 0 || version > max_version) {
    FUN_006fcea0(converted_path, version, 0, max_version);
    goto fail;
  }
  if (version < 2) {
    scene->legacy = 1;
  }
  scene->dl->local_state = (*buf + 15) & ~15u;
  *buf = ((*buf + 15) & ~15u) + 0x29c;
  if (*buf > end.addr) {
    FUN_006fcea0(converted_path);
    goto fail;
  }
  memset((void *)scene->dl->local_state, 0, 0x29c);
  scene->f1d4 = start;
  if (data == 0) {
    scene->f1d8 = size;
  } else {
    scene->f1d8 = 0;
  }
  if (NuInitItemLinks(scene, buf, end.addr, converted_path) == 0) {
    goto fail;
  }
  for (i = 0; i < scene->ntex; i++) {
    Unk00731b70Tex *texture = scene->texs[i];
    if (texture->refcnt < 0) {
      scene->tids[i] = 0xabcdabcd;
    } else {
      scene->tids[i] = NuTexCreateNative(texture);
      if (scene->tids[i] == 0) {
        FUN_006fcea0(converted_path);
        goto fail;
      }
    }
  }
  FUN_007317d0((Unk007317d0Scene *)scene);
  {
    i32 texture_count = 0;
    i32 last;
    for (i = 0; i < scene->nanim; i++) {
      last = scene->anims[i].ids + scene->anims[i].count;
      if (last > texture_count) {
        texture_count = last;
      }
    }
    for (i = 0; i < texture_count; i++) {
      u16 index = scene->idtab[i];
      scene->idtab[i] = (u16)scene->tids[index];
    }
  }
  for (i = 0; i < scene->nanim; i++) {
    Unk00731b70Anim *anim = &scene->anims[i];
    Unk00731b70Prog *prog;
    const char *name;
    anim->next = 0;
    anim->prev = 0;
    anim->ids = (u32)(scene->idtab + anim->ids);
    anim->flags = 0;
    anim->mtl = scene->mtls[anim->mtl];
    name = anim->progname;
    prog = g_texAnmProgs;
    while (prog != 0) {
      if (NuStrICmp(name, prog->name) == 0) {
        break;
      }
      prog = prog->next;
    }
    anim->env = NuTexAnimEnvCreate((int *)buf, anim->mtl, anim->ids, (int)prog);
  }
  for (i = 0; i < scene->nanim - 1; i++) {
    scene->anims[i].next = &scene->anims[i + 1];
    scene->anims[i + 1].prev = &scene->anims[i];
  }
  QfntTexAnimAddList(scene->anims);
  if (scene->dl != 0) {
    FUN_00720810((NUDISPLAY_LIST_VIEW *)scene->dl, buf);
  }
  scene->fe4 = scene->f6c;
  FUN_006f0da0(scene);
  scene->f1d8 = *buf - data_start;
  scene->f40 = 0;
  scene->f44 = 0;
  for (i = 0; i != scene->dl->vcount; i++) {
    if (DAT_00adf6d4 != 0) {
      if (g_unk00adf6d8 != 0) {
        scene->dl->vis[i] |= 0x20;
      }
    } else {
      scene->dl->vis[i] &= ~0x20;
    }
  }
  return scene;
fail:
  if (file > 0) {
    NuFileClose(file);
  }
  if (start != 0) {
    i32 used = *buf - start;
    if (used > 0) {
      memset((void *)start, 0, used);
    }
    *buf = start;
  }
  g_unk029f4004 = 0;
  return 0;
}

void FUN_00712d80(i32 key);
void NuTexDestroyPS(Unk00731950Tex *tex);
void FUN_00720900(i32 v);
void NuPtrBlockRelocate(void *block, unsigned int base);
struct NUGSCN;
// The original passes buf and size too; the callee reads only two arguments.
void PCRebaseNativeScene(NUGSCN *scene, u32 delta, u32 *buf, u32 size);
// Stand-in for 0x006f10b0 (empty, lives in unk_006f3b70.cpp).
static void Unk_006f10b0(...) {}
struct NuTex;
void NuTexCreatePS(NuTex *tex);
// GLOBAL: LEGOBATMAN 0x029ee878
extern i32 g_unk029ee878;
// GLOBAL: LEGOBATMAN 0x029f1aac
extern i32 *g_unk029f1aac;
// GLOBAL: LEGOBATMAN 0x029e6510
extern i32 g_unk029e6510;

static inline Unk00731950Tex *QfntTexGetDimensions(i32 tid) {
  if (tid <= 0) {
    return 0;
  }
  return g_unk029f1884[tid - 1];
}
static inline i32 QfntTexGetRefCount(i32 tid) {
  Unk00731950Tex *t = QfntTexGetDimensions(tid);
  if (t != 0) {
    return t->refcnt;
  }
  return 0;
}
static inline void QfntTexDestroy(i32 tid) {
  i32 index = tid - 1;
  if (QfntTexGetRefCount(tid) <= 0) {
    NuTexDestroyPS(g_unk029f1884[index]);
    g_unk029f1884[index] = 0;
  } else {
    Unk00731950Tex *t = g_unk029f1884[index];
    if (t != 0) {
      --t->refcnt;
    }
  }
}
static inline i32 QfntTexCreateNative(Unk00731950Tex *tex) {
  if (tex == 0) {
    return 0;
  }
  for (i32 i = 0; i < g_unk029ee878; i++) {
    if (g_unk029f1884[i] == 0) {
      g_unk029f1884[i] = tex;
      g_unk029f1aac[i] = g_unk029e6510++;
      NuTexCreatePS((NuTex *)tex);
      return i + 1;
    }
  }
  Unk_006fcec0();
  return 0;
}

// STUB: LEGOBATMAN 0x00732220
Unk00731b70Scene *FUN_00732220(Unk00731b70Scene *scene, u32 *buf) {
  u32 saved[0xa7];
  u32 size;
  u8 *source;
  i32 delta;
  i32 i;
  size = scene->f1d8;
  source = (u8 *)scene->f1d4;
  *buf = (*buf + 0x1f) & 0xffffffe0;
  delta = (u8 *)*buf - source;
  if (size == 0 || source == 0) {
    Unk_006fceb0();
    return 0;
  }
  NuMemCpy((unsigned char *)saved, (unsigned char *)scene->dl->local_state,
           0x29c);
  FUN_00731a50((Unk00731950List *)scene);
  FUN_00712d80((i32)scene->anims);
  FUN_00720900((i32)scene->dl);
  for (i = 0; i < scene->ntex; i++) {
    QfntTexDestroy(scene->tids[i]);
  }
  Unk_006f10b0(scene);
  Unk_006fced0(source, *buf);
  NuMemCpy((unsigned char *)*buf, source, size);
  Unk00731b70Scene *moved = (Unk00731b70Scene *)((u8 *)scene + delta);
  u32 data = moved->f1d4 + delta;
  NuPtrBlockRelocate(source + delta + 0x18, delta);
  moved->f1d4 = data;
  *buf += size;
  PCRebaseNativeScene((NUGSCN *)moved, delta, buf, size);
  for (i = 0; i != moved->nanim; i++) {
    Unk00731b70Anim *a = &moved->anims[i];
    a->mtl += delta;
    a->env = (NuTexAnm *)((u8 *)a->env + delta);
  }
  for (i = 0; i < moved->nanim - 1; i++) {
    moved->anims[i].next =
        (Unk00731b70Anim *)((u8 *)moved->anims[i].next + delta);
    moved->anims[i + 1].prev =
        (Unk00731b70Anim *)((u8 *)moved->anims[i + 1].prev + delta);
  }
  for (i = 0; i < moved->ntex; i++) {
    moved->tids[i] = QfntTexCreateNative((Unk00731950Tex *)moved->texs[i]);
  }
  FUN_007317d0((Unk007317d0Scene *)moved);
  QfntTexAnimAddList(moved->anims);
  moved->dl->local_state = (*buf + 0xf) & 0xfffffff0;
  *buf = ((*buf + 0xf) & 0xfffffff0) + 0x29c;
  NuMemCpy((unsigned char *)moved->dl->local_state, (unsigned char *)saved,
           0x29c);
  moved->f40 = 0;
  moved->f44 = 0;
  if (moved->dl != 0) {
    FUN_00720810((NUDISPLAY_LIST_VIEW *)moved->dl, buf);
  }
  return moved;
}

// FUNCTION: LEGOBATMAN 0x00732510
extern "C" void *_NuGScnRead(u32 *buf, variptr_u end, char *path) {
  return FUN_00731b70(path, buf, end, 0);
}

struct Unk00732530Obj {
  char pad0[0xc];
  int *items;
  int count;
};
extern int DAT_00adf6d4;
void _NuMtlUpdatePS(void *mtl);

// FUNCTION: LEGOBATMAN 0x00732530
Unk00732530Obj *FUN_00732530(char *path, u32 *buf, variptr_u end) {
  int i = 0;
  DAT_00adf6d4 = 1;
  Unk00732530Obj *obj = (Unk00732530Obj *)FUN_00731b70(path, buf, end, 0);
  if (obj != 0 && obj->count != 0) {
    do {
      char *m = (char *)obj->items[i];
      *(unsigned *)(m + 0x270) |= 0x400000;
      char *m2 = (char *)obj->items[i];
      _NuMtlUpdatePS(m2);
      *(short *)(m2 + 0x2c0) += 1;
      i++;
    } while (i != obj->count);
    DAT_00adf6d4 = 0;
    return obj;
  }
  DAT_00adf6d4 = i;
  return obj;
}

// FUNCTION: LEGOBATMAN 0x007326a0
Unk00731b70Scene *FUN_007326a0(u32 *data) {
  variptr_u end;
  end.void_ptr = 0;
  return FUN_00731b70(0, 0, end, data);
}

// FUNCTION: LEGOBATMAN 0x007326c0
Unk00731b70Scene *FUN_007326c0(u32 *data, u32 *buf, variptr_u end) {
  return FUN_00731b70(0, buf, end, data);
}
