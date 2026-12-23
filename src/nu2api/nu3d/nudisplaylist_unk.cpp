// nu2api/nu3d/nudisplaylist_unk.cpp: between nuanim_gen.cpp (0x0072c750) and
// job_occlusion.cpp (0x0073bbc0); NuSpecialDrawAt sits next to the display
// list renderer it calls.

#include "../nu2api_types.h"
#include "nu3d_types.h"
#include "nuspecial.h"

int NuDisplayListRndrSpecial(nuhspecial_s *sp, numtx_s *mtx, int a, int b,
                             int c);

#include <stddef.h>

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
struct vufnt_s {                              // size 0x4c
  u8 unknown_0000[6];                         // 0x00
  u16 flags;                                  // 0x06
  i32 size;                                   // 0x08
  i32 glyph_count;                            // 0x0c
  i32 unicode_count;                          // 0x10
  f32 height;                                 // 0x14
  f32 baseline;                               // 0x18
  f32 space_width;                            // 0x1c
  i32 mode;                                   // 0x20
  f32 ic_gap;                                 // 0x24
  void *legacy_font;                          // 0x28
  f32 *x_scale;                               // 0x2c
  f32 *y_scale;                               // 0x30
  VUFNTCHAR *glyphs;                          // 0x34
  VUCHARIDX *unicode_map;                     // 0x38
  void *hdr;                                  // 0x3c
  struct numtl_s *material;                   // 0x40
  u32 *color_abgr;                            // 0x44
  struct nuqfnt_render_data_s *platform_data; // 0x48
};

// TCS layout, from saga-pc nu2api/nu3d_includes.cpp
typedef struct font_stream_anchor_s { // size 0x5
  u8 prefix[4];                       // 0x0
  u8 stream_anchor;                   // 0x4
} FONT_STREAM_ANCHOR;

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

f32 NuQFntPrintJustifiedRSW(void *, VUFNT *, u16 *, f32, f32, f32, f32, f32,
                            f32, f32, u32, NUMTX *);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00739f90
f32 NuQFntPrintJustifiedW(VUFNT *font, u16 *text, f32 x, f32 y, f32 z, f32 sx,
                          f32 sy, f32 width, f32 line_spacing, u32 colour,
                          NUMTX *matrix) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font == NULL) {
    return 0.0f;
  }
  return NuQFntPrintJustifiedRSW(
      &((FONT_STREAM_ANCHOR *)font->material)->stream_anchor, font, text, x, y,
      z, sx, sy, width, line_spacing, colour, matrix);
}

// Display-list view of a material.
struct Unk73a000Material {
  u8 pad0[0x30];
  Unk73a000Material *next; // 0x30
  u8 pad34[8];
  struct Unk73a000List *list; // 0x3c
  u8 pad40[0x5a];
  u8 override_slot; // 0x9a
  u8 pad9b[0x5d];
  u8 blend_ops[3]; // 0xf8
  u8 padfb[0xf5];
  i32 vertex_format; // 0x1f0
  u8 pad1f4[0x74];
  u8 shadow_set : 4; // 0x268
};

struct Unk73a000Scene {
  u8 pad0[0x58];
  u8 *material_used[2]; // 0x58
  u8 pad60[0x14];
  u32 flags; // 0x74
};

struct Unk73a000Item {
  u8 type;
  u8 id;
  u8 pad2[2];
  void *next;
  u32 pad8[2];
};

struct Unk73a000List {
  void *scene; // 0x00
  i32 material_id;
  u8 pad8[0x1c];
  Unk73a000Item *items; // 0x24
};

struct Unk73a000Object {
  i32 material_count;
  i32 *material_ids;
  i32 *item_indices;
};

struct Unk73a000Special {
  u8 pad0[0x80];
  NUVEC bounds_min; // 0x80
  u32 pad8c;
  NUVEC bounds_max; // 0x90
  u8 pad9c[0x14];
  Unk73a000Object *clip_objects; // 0xb0
  u32 padb4;
  u32 flags;       // 0xb8
  f32 *clip_range; // 0xbc
  i32 instance_ix; // 0xc0
  u32 padc4;
  i16 wind_scale; // 0xc8
  i16 wind_speed; // 0xca
};

struct Unk73a000Display {
  u8 pad0[8];
  Unk73a000Item *items; // 0x08
  f32 *fade_ranges;     // 0x0c
  u8 pad10[0x38];
  u8 *visibility_flags; // 0x48
  u32 pad4c;
  Unk73a000Material **materials; // 0x50
};

struct Unk73a000GScene {
  u8 pad0[0x110];
  Unk73a000Display *display_list; // 0x110
};

struct Unk73a000Handle {
  Unk73a000GScene *scene;
  u32 pad4;
  Unk73a000Special *display_special; // 0x08
};

struct Unk73a000Light {
  u8 pad0[0x404];
  u8 sets[6 * 0x2d0]; // shadow list pairs, one per 0x2d0 record
  u8 pad14e4[1];
};

struct nuspecial_s;
struct PartList_s;
struct Unk006f16d0Item;
struct Unk006f5070List;
struct Unk006f5070State;
struct Unk728050Obj;

void NuDisplayListLinkItems(struct Unk006f16d0Item *item, i32 count);
i32 NuCameraClipTestExtents(NUVEC *min, NUVEC *max, NUMTX *world, f32 far_clip,
                            i32 clip_screen);
void FUN_006f4d60(PartList_s *list_in, void *global_in);
void Unk_006f5070(Unk006f5070List *list, Unk006f5070State *src);
void FUN_00703f10(char *a);
void WindShear(NUMTX *output, NUMTX *input, i32 wind_scale, i32 wind_speed);
f32 DisplaySceneDistanceFadePC(f32 distance, f32 start, f32 end);
void DisplayListProcessSpecialItemPC(void *material, void *list, void *geometry,
                                     i32 index, void **output, void *matrix,
                                     void **packet, void *skin, void *weights,
                                     f32 alpha, i32 shadow);
Unk728050Obj *FUN_00728050(Unk728050Obj *a, void *b);
i32 _NuSpecialClipTestShadowLights(NUVEC *min, NUVEC *max, i32 force);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, float s);
float NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);

extern int nuspecial_clip_state;
extern i32 nuspecial_nshadowlights;
extern i32 nuspecial_shadowLightHaveClipOverrides;
extern f32 g_unk008510a4;
extern i32 g_unk009d10c4;
extern u8 g_unkb102c8[];
// GLOBAL: LEGOBATMAN 0x029f3f60
extern i32 g_unk029f3f60;
// GLOBAL: LEGOBATMAN 0x029f3f64
extern Unk73a000Material *g_unk029f3f64;
// GLOBAL: LEGOBATMAN 0x029f3f68
extern Unk73a000Material **g_unk029f3f68;
// GLOBAL: LEGOBATMAN 0x029f3f20
extern i32 g_unk029f3f20;
// GLOBAL: LEGOBATMAN 0x029edc84
extern struct nulight_s *nuspecial_shadowlights[4];
// GLOBAL: LEGOBATMAN 0x029ee850
extern u32 g_unk029ee850[];
extern NUVEC g_unk029f3d50;

// from saga-pc nu2api/nu3d_includes.cpp
// STUB: LEGOBATMAN 0x0073a000
int NuDisplayListRndrSpecial(nuhspecial_s *sp, numtx_s *mtx, int skinned,
                             int skin, int weights) {
  Unk73a000Handle *handle = (Unk73a000Handle *)sp;
  if (handle == 0) {
    return 0;
  }
  Unk73a000Special *special = handle->display_special;
  NUMTX *matrix = mtx;
  if (special->flags & 0x1000) {
    FUN_00703f10((char *)matrix);
  }
  NUMTX wind_matrix;
  if (special->wind_speed != 0) {
    WindShear(&wind_matrix, matrix, special->wind_scale, special->wind_speed);
    matrix = &wind_matrix;
  }
  i32 clip = nuspecial_clip_state;
  if (clip == -1) {
    clip = NuCameraClipTestExtents(&special->bounds_min, &special->bounds_max,
                                   matrix, 0.0f, 0);
  }
  Unk73a000Display *scene = handle->scene->display_list;
  i32 previous_shadow;
  i32 shadow_clip;
  if ((scene->visibility_flags[special->instance_ix] & 0x20) != 0 &&
      nuspecial_nshadowlights > 0) {
    NUVEC minimum;
    NUVEC maximum;
    previous_shadow = nuspecial_shadowLightHaveClipOverrides;
    NuVecMtxTransform(&minimum, &special->bounds_min, matrix);
    NuVecMtxTransform(&maximum, &special->bounds_max, matrix);
    shadow_clip = _NuSpecialClipTestShadowLights(&minimum, &maximum, 0);
  } else {
    previous_shadow = 0;
    shadow_clip = 0;
  }
  if (clip == 0 && shadow_clip == 0) {
    if (previous_shadow == 0) {
      nuspecial_shadowLightHaveClipOverrides = 0;
    }
    return 0;
  }
  NUVEC center;
  NuVecAdd(&center, &special->bounds_min, &special->bounds_max);
  NuVecScale(&center, &center, g_unk008510a4);
  NuVecMtxTransform(&center, &center, matrix);
  f32 distance = NuVecDistSqr(&center, &g_unk029f3d50, 0);
  if (distance < 0.0f) {
    distance = 0.0f;
  }
  Unk73a000Object *object;
  f32 *range = special->clip_range;
  if (range[0] != 0.0f) {
    i32 lod = 0;
    if (g_unk029f3f60 != 0) {
      while (range[lod] != 0.0f && lod != g_unk029f3f60) {
        ++lod;
      }
    } else {
      while (range[lod] > distance) {
        ++lod;
      }
    }
    object = &special->clip_objects[lod];
  } else {
    object = special->clip_objects;
  }
  f32 alpha = 1.0f;
  if (scene->fade_ranges != 0 &&
      (scene->visibility_flags[special->instance_ix] & 0x40) != 0) {
    alpha = DisplaySceneDistanceFadePC(
        distance, scene->fade_ranges[special->instance_ix * 2],
        scene->fade_ranges[special->instance_ix * 2 + 1]);
    if (alpha == 0.0f) {
      return 0;
    }
  }
  void *packet = 0;
  void *output[3];
  for (u32 i = 0; i < (u32)object->material_count; ++i) {
    Unk73a000Material *material = scene->materials[object->material_ids[i]];
    Unk73a000Material *replacement;
    if (g_unk029f3f68 != 0 && material->override_slot != 0 &&
        g_unk029f3f68[material->override_slot] != 0) {
      replacement = g_unk029f3f68[material->override_slot];
    } else {
      replacement = g_unk029f3f64;
    }
    if (replacement != 0) {
      if (material->vertex_format != replacement->vertex_format) {
        material = (Unk73a000Material *)FUN_00728050((Unk728050Obj *)material,
                                                     replacement);
      } else {
        material = replacement;
      }
    }
    for (; material != 0; material = material->next) {
      if (g_unk009d10c4 == 1) {
        if (material->blend_ops[0] != 255 && material->blend_ops[0] +
                                                     material->blend_ops[1] +
                                                     material->blend_ops[2] !=
                                                 0) {
          continue;
        }
      } else if (material->blend_ops[0] == 255) {
        continue;
      }
      if (clip != 0) {
        Unk73a000List *list = material->list;
        ((Unk73a000Scene *)list->scene)->flags |= 2;
        Unk73a000Scene *owner = (Unk73a000Scene *)list->scene;
        u8 *used = owner->material_used[(owner->flags >> 15) & 1];
        used[list->material_id / 8] |= (u8)(1 << (list->material_id % 8));
        FUN_006f4d60((PartList_s *)list, g_unkb102c8);
        i32 index = object->item_indices[i];
        DisplayListProcessSpecialItemPC(
            material, list, &scene->items[index], index, output, matrix,
            &packet, (void *)skin, (void *)weights, alpha,
            (scene->visibility_flags[special->instance_ix] & 0x20) > 0);
      }
      if (shadow_clip != 0 && g_unk029f3f20 == 0) {
        for (i32 n = 0; n != nuspecial_nshadowlights; ++n) {
          u8 *light = (u8 *)nuspecial_shadowlights[n];
          i32 count = *(i32 *)(light + 0x1260);
          u32 visible = nuspecial_shadowLightHaveClipOverrides == 0
                            ? ~0u
                            : g_unk029ee850[n];
          for (i32 set = 0; set < count; ++set) {
            if (((visible >> set) & 1) == 0) {
              continue;
            }
            Unk73a000List **lists =
                (Unk73a000List **)(light + 0x404 + set * 0x2d0);
            Unk73a000List *list =
                material->shadow_set > 0 ? lists[1] : lists[0];
            list->scene = scene;
            NuDisplayListLinkItems((Unk006f16d0Item *)list, 1);
            list->items->type = 0x80;
            list->items->id = 3;
            list->items->next = material;
            list->items++;
            Unk_006f5070((Unk006f5070List *)list,
                         (Unk006f5070State *)g_unkb102c8);
            i32 index = object->item_indices[i];
            DisplayListProcessSpecialItemPC(
                material, list, &scene->items[index], index, output, matrix,
                &packet, (void *)skin, (void *)weights, alpha, 1);
          }
        }
      }
    }
  }
  if (previous_shadow == 0) {
    nuspecial_shadowLightHaveClipOverrides = 0;
  }
  return clip;
}

struct Unk0073a5b0 {
  char pad[0x180];
  char sub[6][0x2d0];
  Unk0073a5b0 *Init();
};
struct Unk00738fb0 {
  void Init();
};

// FUNCTION: LEGOBATMAN 0x0073a5b0
Unk0073a5b0 *Unk0073a5b0::Init() {
  char *p = sub[0];
  for (int i = 5; i >= 0; i--) {
    ((Unk00738fb0 *)p)->Init();
    p += 0x2d0;
  }
  return this;
}

struct Src007395c0;
struct Dst007396f0;
struct Src007396f0;
struct Unk707840Light;
struct Unk707840Dest;

// Light description read by the display list builder.
struct Unk73a5e0Light {
  i32 type; // 0x00: 0 point/dir, 1, 2 spot
  u8 b4;    // 0x04
  u8 b5;    // 0x05
  u8 b6;    // 0x06
  u8 pad7[9];
  nuvec_s pos; // 0x10
  u32 pad1c;
  nuvec_s dir; // 0x20
  u32 pad2c;
  f32 f30;        // 0x30
  f32 f34;        // 0x34
  f32 f38;        // 0x38
  f32 f3c;        // 0x3c
  f32 f40;        // 0x40
  i32 i44;        // 0x44
  nuvec_s colour; // 0x48
  f32 f54;        // 0x54
  f32 f58;        // 0x58
  f32 f5c;        // 0x5c
  numtx_s m60;    // 0x60
  numtx_s ma0;    // 0xa0
  numtx_s me0;    // 0xe0
  numtx_s m120;   // 0x120
};

struct Unk73a5e0Out {
  i32 type; // 0x00
  u8 b4;    // 0x04
  u8 b5;    // 0x05
  u8 pad6[2];
  nuvec_s pos;  // 0x08
  nuvec_s dir;  // 0x14
  nuvec_s tpos; // 0x20
  u32 pad2c;
  nuvec_s tdir; // 0x30
  u32 pad3c;
  f32 f40;     // 0x40
  f32 f44;     // 0x44
  f32 f48;     // 0x48
  f32 f4c;     // 0x4c
  f32 f50;     // 0x50
  i32 i54;     // 0x54
  numtx_s inv; // 0x58
  u8 b98;      // 0x98
  u8 pad99[3];
  nuvec_s colour; // 0x9c
  f32 fa8;        // 0xa8
  f32 fac;        // 0xac
  f32 fb0;        // 0xb0
  nuvec_s v_b4;   // 0xb4
  f32 fc0;        // 0xc0
  f32 fc4, fc8, fcc, fd0, fd4, fd8, fdc, fe0;
  numtx_s sm; // 0xe4
  char padx[0x23c - 0x124];
};

// GLOBAL: LEGOBATMAN 0x00adf718
extern i32 g_unk00adf718;
// GLOBAL: LEGOBATMAN 0x00adf71c
extern i32 g_unk00adf71c;
// GLOBAL: LEGOBATMAN 0x0094c0a4
extern char g_unk0094c0a4;
// GLOBAL: LEGOBATMAN 0x0094c09c
extern i32 g_shadowMethod;

static inline void NuVecScaleInline(nuvec_s *out, nuvec_s *v, f32 s) {
  out->x = v->x * s;
  out->y = v->y * s;
  out->z = v->z * s;
}

static inline void NuVecAddInline(nuvec_s *out, nuvec_s *a, nuvec_s *b) {
  out->x = a->x + b->x;
  out->y = a->y + b->y;
  out->z = a->z + b->z;
}

void FUN_00739020(Unk73a5e0Light *light, char **cursor, i32 arg, void **arr,
                  i32 *out);
void FUN_007395c0(Src007395c0 *src, char **cursor, int arg, void **arr,
                  int *out);
void FUN_007396f0(Dst007396f0 *self, Src007396f0 *src, char **cursor, int arg);
void FUN_00707840(Unk707840Light *light, Unk707840Dest *dest, i32 face);
extern "C++" int NuCameraSphereCulled(nuvec_s *v, f32 r, numtx_s *m);
void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
void NuMtxInv(numtx_s *m, numtx_s *m0);
void NuMtxTranspose(numtx_s *m, numtx_s *m0);

// STUB: LEGOBATMAN 0x0073a5e0
void FUN_0073a5e0(Unk73a5e0Light *light, char **cursor, i32 arg, void **arr,
                  i32 *out) {
  __declspec(align(16)) nuvec_s a;
  __declspec(align(16)) nuvec_s b;
  Unk73a5e0Out *d;
  if (light->b4 == 0) {
    *out = 0;
    return;
  }
  if (light->type == 0 && light->b6 == 0) {
    *out = 0;
    return;
  }
  i32 type = light->type;
  if (type == 1) {
    FUN_00739020(light, cursor, arg, arr, out);
    return;
  }
  if (type == 0 && g_unk00adf718 != 0 && g_unk00adf71c != 0) {
    FUN_007395c0((Src007395c0 *)light, cursor, arg, arr, out);
    return;
  }
  if (type == 2) {
    NuVecScaleInline(&b, &light->dir, light->f34 * 0.5);
    NuVecAddInline(&a, &light->pos, &b);
    b = a;
    f32 len = light->f34;
    if (NuCameraSphereCulled(&b, 0.5 * len, &numtx_identity) != 0)
      return;
  }
  d = (Unk73a5e0Out *)(((u32)*cursor + 0xf) & 0xfffffff0);
  *cursor = (char *)d + 0x23c;
  d->type = light->type;
  d->b4 = light->b5;
  d->b5 = light->b6;
  d->pos = light->pos;
  d->dir = light->dir;
  NuVecMtxTransform(&d->tpos, &light->pos, &light->m60);
  NuVecMtxRotate(&d->tdir, &light->dir, &light->m60);
  d->f40 = light->f30;
  d->f44 = light->f34;
  if (light->type == 2) {
    d->f48 = light->f38;
    d->f50 = light->f40;
    d->f4c = light->f3c;
    d->i54 = light->i44;
  }
  d->colour = light->colour;
  d->fa8 = light->f54;
  d->fac = light->f58;
  d->fb0 = light->f5c;
  d->b98 = 0;
  if (light->type == 2)
    NuMtxInv(&d->inv, &light->me0);
  if (light->b5 != 0) {
    d->v_b4 = d->tpos;
    d->fc0 = 1.0f / (d->f44 - d->f40);
    d->fc4 = d->colour.x;
    d->fc8 = d->colour.y;
    d->fcc = d->colour.z;
    d->fd0 = d->f40;
    d->fd4 = d->fb0;
    d->fd8 = d->fa8;
    d->fdc = d->fac;
    d->fe0 = 0.0f;
    if (light->type == 2) {
      NuMtxInv(&d->sm, &light->m60);
      NuMtxMulH(&d->sm, &d->sm, &light->me0);
      NuMtxMulH(&d->sm, &d->sm, &light->m120);
      NuMtxTranspose(&d->sm, &d->sm);
    }
  }
  if (g_unk0094c0a4 != 0 && g_shadowMethod == 2 && light->b6 != 0) {
    FUN_007396f0((Dst007396f0 *)d, (Src007396f0 *)light, cursor, arg);
    FUN_00707840((Unk707840Light *)light, (Unk707840Dest *)d, -1);
  }
  *arr = d;
  *out = 1;
}

struct Unk0073a920Item {
  char pad0[5];
  char flag5;
};
extern int g_unk00b09808[32];
struct Unk0073a920 {
  char pad0[0xc];
  int f0c;
  int f10;
  int f14;
  char pad18[0x30];
  Unk0073a920Item *f48;
  Unk0073a920Item **list;
  int count;
  void FUN_00739780(Unk0073a920Item *item);
  void FUN_0073b9c0();
  void FUN_007082f0(Unk0073a920Item *item, bool first, int a, int b);
  int Run(int a, int b);
};

// FUNCTION: LEGOBATMAN 0x0073a920
int Unk0073a920::Run(int a, int b) {
  int i;
  int n;
  int total;
  int *g;
  for (g = &g_unk00b09808[1]; g != &g_unk00b09808[33]; g += 2) {
    g[-1] = -1;
    g[0] = -1;
  }
  Unk0073a920Item *first = f48;
  total = 0;
  if (first) {
    total = 1;
  }
  for (i = 0; i != count; i++) {
    if (list[i]->flag5) {
      total++;
    }
  }
  f14 = (total % 2) ? f0c : f10;
  n = 0;
  if (first) {
    FUN_00739780(first);
    FUN_007082f0(f48, 1, a, b);
    n = 1;
  }
  for (i = 0; i != count; i++) {
    if (list[i]->flag5) {
      FUN_00739780(list[i]);
      FUN_007082f0(list[i], n == 0, a, b);
      n++;
    }
  }
  return n > 0;
}

// FUNCTION: LEGOBATMAN 0x0073aa10
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx) {
  if (sp && sp->scene && sp->display_special)
    return NuDisplayListRndrSpecial(sp, mtx, 0, 0, 0);
  return 0;
}

#include "../numath/nuvec4.h"

#include "nugscn_unk.h"

void NuDisplaySceneRndr(struct nudisplay_list_s *);

void NuMtxMul(numtx_s *m, numtx_s *m0, numtx_s *m1);
int NuRndrGobj(void *object, numtx_s *matrix);

// FUNCTION: LEGOBATMAN 0x0073aaa0
i32 NuSpecialDrawWith(nuhspecial_s *special, NUMTX *matrix) {
  NUMTX combined;
  if (special->scene == NULL) {
    return 0;
  }
  if (special->display_special != NULL) {
    NuMtxMul(&combined, &special->display_special->instance_mtx, matrix);
    return NuDisplayListRndrSpecial(special, &combined, 0, 0, 0);
  }
  NuMtxMul(&combined, (numtx_s *)special->special, matrix);
  return NuRndrGobj(
      special->scene->objects[special->special->instance->object_index],
      &combined);
}

struct Unk73ab20Part {
  const char *name;
  nuhspecial_s **rigid;
  nuhspecial_s *smooth;
  nuhspecial_s **alt_rigid;
  nuhspecial_s *alt_smooth;
};

struct Unk73ab20Hier {
  char pad0[0x168];
  i32 joint_count;
  char pad16c[0x174 - 0x16c];
  NUMTX *inverse_bind;
  char pad178[0x190 - 0x178];
  i32 render_count;
  Unk73ab20Part *parts;
  char pad198[4];
  void *shadow_groups;
  char pad1a0[0x1fc - 0x1a0];
  u8 *remap;
  Unk73ab20Hier *alt;
};

struct Unk6eac90Obj;
struct Unk006f2db0Obj;
struct NUHGOBJ_EVAL;

// GLOBAL: LEGOBATMAN 0x029e6514
extern i32 nuspecial_nshadowlights;
// GLOBAL: LEGOBATMAN 0x029f1964
extern i32 nuspecial_shadowLightHaveClipOverrides;
// GLOBAL: LEGOBATMAN 0x009a248c
extern int nuspecial_clip_state;
extern u32 *g_unk029f3d18;

i32 FUN_00719db0(NUHGOBJ_EVAL *object, NUMTX *mtx, NUMTX *mtxs);
void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);
void NuMtxMulArrayVU0(NUMTX *out, NUMTX *left, NUMTX *right, i32 count);
extern "C" i32 _NuSpecialClipTestShadowLights(struct ClipV3 *minimum,
                                              struct ClipV3 *maximum,
                                              i32 force);
i32 Unk_006f2db0(Unk006f2db0Obj *obj);
void FUN_006eac90(Unk6eac90Obj *obj, NUMTX *parent, NUMTX *base, u8 *remap);
i32 FUN_0073c990(f32 value);
void *NuScratchAlloc128(i32 size);
extern "C" void NuScratchRelease(void);

// STUB: LEGOBATMAN 0x0073ab20
i32 FUN_0073ab20(Unk73ab20Hier *hier, NUMTX *world, i32 render_count,
                 i16 *render_indices, NUMTX *joints, void **weights) {
  NUMTX matrix;
  NUVEC min, max;
  i32 scratch_depth = 0;
  void *blend = NULL;
  void *skin = NULL;
  i32 drawn = 0;
  i32 index = 0;
  i32 shadow;
  i32 clip;
  i32 old_clip;
  i32 remap = 0;
  Unk73ab20Hier *src = hier;
  u8 *remap_table = NULL;
  i32 i;

  clip = nuspecial_clip_state;
  if (clip == -1) {
    clip = FUN_00719db0((NUHGOBJ_EVAL *)hier, world, joints);
  }
  if (nuspecial_nshadowlights <= 0) {
    shadow = 0;
  } else {
    min.x = min.y = min.z = 3.402823466e+38f;
    max.x = max.y = max.z = -3.402823466e+38f;
    for (i = 0; i < hier->joint_count; i++) {
      NuMtxMulVU0(&matrix, &joints[i], world);
      if (matrix.m30 <= min.x)
        min.x = matrix.m30;
      if (matrix.m31 <= min.y)
        min.y = matrix.m31;
      if (matrix.m32 <= min.z)
        min.z = matrix.m32;
      if (matrix.m30 >= max.x)
        max.x = matrix.m30;
      if (matrix.m31 >= max.y)
        max.y = matrix.m31;
      if (matrix.m32 >= max.z)
        max.z = matrix.m32;
    }
    min.x -= 0.2f;
    min.y -= 0.2f;
    min.z -= 0.2f;
    max.x += 0.2f;
    max.y += 0.2f;
    max.z += 0.2f;
    min.x = (f32)FUN_0073c990((min.x - 0.12f) / 0.2f) * 0.2f;
    min.y = (f32)FUN_0073c990((min.y - 0.12f) / 0.2f) * 0.2f;
    min.z = (f32)FUN_0073c990((min.z - 0.12f) / 0.2f) * 0.2f;
    max.x = (f32)FUN_0073c990((max.x + 0.12f) / 0.2f) * 0.2f;
    max.y = (f32)FUN_0073c990((max.y + 0.12f) / 0.2f) * 0.2f;
    max.z = (f32)FUN_0073c990((max.z + 0.12f) / 0.2f) * 0.2f;
    shadow = _NuSpecialClipTestShadowLights(&min, &max, 1);
  }
  if (clip == 0 && shadow == 0) {
    nuspecial_shadowLightHaveClipOverrides = 0;
    return 0;
  }
  old_clip = nuspecial_clip_state;
  nuspecial_clip_state = clip;
  if (Unk_006f2db0((Unk006f2db0Obj *)hier)) {
    remap = 1;
    if (hier->shadow_groups == NULL && hier->alt != NULL) {
      src = hier->alt;
    }
    remap_table = src->remap;
  }
  FUN_006eac90((Unk6eac90Obj *)src, world, joints, remap_table);
  if (remap) {
    for (i = 0; i < hier->joint_count; i++) {
      if (hier->remap[i] != i) {
        joints[i] = joints[hier->remap[i]];
      }
    }
  }
  for (index = 0; index < render_count; index++) {
    i32 layer;
    Unk73ab20Part *part;
    if (render_indices != NULL) {
      layer = render_indices[index];
      if (layer < 0 || layer >= hier->render_count) {
        continue;
      }
    } else {
      render_count = 1;
      layer = 0;
    }
    part = &hier->parts[layer];
    if (part->smooth != NULL || part->alt_smooth != NULL) {
      *g_unk029f3d18 = (*g_unk029f3d18 + 15) & ~15u;
      skin = NuScratchAlloc128(hier->joint_count << 6);
      scratch_depth++;
    }
    blend = weights != NULL ? weights[index] : NULL;
    if (part->rigid != NULL) {
      for (i = 0; i < hier->joint_count; i++) {
        if (part->rigid[i] != NULL) {
          nuhspecial_s *h;
          NuMtxMulVU0(&matrix, &joints[i], world);
          h = part->rigid[i];
          drawn |= (h != NULL && h->scene != NULL && h->display_special != NULL)
                       ? NuDisplayListRndrSpecial(h, &matrix, 0, 0, 0)
                       : 0;
        }
      }
    }
    if (part->alt_rigid != NULL) {
      for (i = 0; i < hier->joint_count; i++) {
        if (part->alt_rigid[i] != NULL) {
          nuhspecial_s *h;
          NuMtxMulVU0(&matrix, &joints[i], world);
          h = part->alt_rigid[i];
          drawn |= (h != NULL && h->scene != NULL && h->display_special != NULL)
                       ? NuDisplayListRndrSpecial(h, &matrix, 0, 0, 0)
                       : 0;
        }
      }
    }
    if (part->smooth != NULL || part->alt_smooth != NULL) {
      NUMTX wcopy;
      nuhspecial_s *h;
      NuMtxMulArrayVU0((NUMTX *)skin, hier->inverse_bind, joints,
                       hier->joint_count);
      wcopy = *world;
      h = part->smooth;
      if (h != NULL) {
        drawn |=
            (h->scene == NULL || h->display_special == NULL)
                ? 0
                : NuDisplayListRndrSpecial(h, &wcopy, 2, (int)skin, (int)blend);
      }
      h = part->alt_smooth;
      if (h != NULL) {
        drawn |=
            (h->scene == NULL || h->display_special == NULL)
                ? 0
                : NuDisplayListRndrSpecial(h, &wcopy, 2, (int)skin, (int)blend);
      }
    }
    if (scratch_depth > 0) {
      NuScratchRelease();
      scratch_depth--;
    }
  }
  nuspecial_clip_state = old_clip;
  nuspecial_shadowLightHaveClipOverrides = 0;
  return drawn;
}

struct Unk73b110Entry {
  char pad0[0xb8];
  u8 flags;
  char padb9[7];
  i32 idx;
  i32 handle;
  char pad[0xd0 - 0xc8];
};

struct Unk73b110Item {
  char pad0[0x48];
  u8 *bits;
  char pad4c[0x20];
  i32 count;
  Unk73b110Entry *entries;
  char pad74[2];
  u8 flags;
  char pad77;
  void *vis;
};

struct Unk73b110Vis {
  char pad0[0x18];
  i32 f18;
  u8 *bits;
};

struct Unk73b110Local {
  i32 pad0[0x44];
  Unk73b110Item *item;
  i32 pad114[0x52];
};

extern i32 g_unk009a7270;
extern i32 g_unk029f4618;
extern i32 nuspecial_shadow_manager;
void *FUN_007380a0(void *a, void *b);
int NuDisplayListRndrSpecial(void *sp, void *mtx, int a, int b, int c);

// FUNCTION: LEGOBATMAN 0x0073b110
void FUN_0073b110(Unk73b110Item *item, Unk73b110Vis *vis, i32 param3) {
  i32 a, b, i;
  Unk73b110Local local;
  void *p;
  Unk73b110Entry *e;
  struct {
    void *scene;
    void *special;
    void *e;
  } h;

  vis = (Unk73b110Vis *)FUN_007380a0(item->vis, &param3);
  a = (vis != 0 && g_unk009a7270 != 0 && vis->f18 != 0 && g_unk009a7214 != 0);
  b = (g_unk029f2b68 != 0 && nuspecial_shadow_manager != 0);
  if ((item->flags & 1) == 0 && g_unk029f4618 == 0) {
    p = item->vis;
    if (p == 0) {
      local.item = item;
      h.scene = &local;
    } else {
      h.scene = p;
    }
    for (i = 0; i < item->count; i++) {
      if ((item->entries[i].flags & 2) == 0) {
        continue;
      }
      e = &item->entries[i];
      h.e = e;
      if (b != 0 && (item->bits[e->idx] & 0x20) == 0) {
        continue;
      }
      if (a != 0 && (item->bits[e->idx] & 8) == 0 &&
          ((vis->bits[e->idx >> 3] >> (e->idx & 7)) & 1) == 0) {
        continue;
      }
      if (e != 0 && e->handle != -1 && e->handle != 0) {
        NuDisplayListRndrSpecial(&h, (void *)e->handle, 0, 0, 0);
      } else {
        NuDisplayListRndrSpecial(&h, (char *)e + 0x40, 0, 0, 0);
      }
    }
  }
}

struct nudisplay_list_s {
  u32 pad0[3];
  f32 *fade_ranges; // 0x0c
  i32 clip_count;   // 0x10
  u32 pad14[5];
  f32 *fade_levels; // 0x28
  u32 pad2c[6];
  NUVEC4 *clip_bounds;  // 0x44
  u8 *visibility_flags; // 0x48
  u32 pad4c[8];
  i32 special_count;        // 0x6c
  Unk73b110Entry *specials; // 0x70
  u32 render_flags;         // 0x74: bit 2 clipped, byte 0x76 bit 0 hidden
  Unk73b110Item *gscene;    // 0x78
  u32 pad7c;
  struct MovieInitBlock *local_state; // 0x80
};

// GLOBAL: LEGOBATMAN 0x029f4614
extern i32 g_unk029f4614;

struct MovieInitBlock;
void FUN_006eb810(MovieInitBlock *p);
void Unk_006f1b00(void *scene);
void Unk_006fcec0(void);
i32 FUN_00716bc0(NUVEC4 *min, NUVEC4 *max, f32 far_clip);

// Stand-in for 0x007338b0 (lives in unk_00734e80.cpp): gives
// NuDisplaySceneRndr its register convention (scene in esi).
static __declspec(noinline) void FUN_007338b0(nudisplay_list_s *scene,
                                              Unk73b110Vis *visibility) {
  i32 clip_index = 0;
  for (i32 i = 0; i < scene->clip_count; ++i) {
    if (visibility == 0 || (scene->visibility_flags[i] & 1) != 0) {
      __declspec(align(16)) NUVEC4 delta;
      delta.x = scene->clip_bounds[i * 2].x;
      delta.y = scene->clip_bounds[i * 2].y;
      delta.z = scene->clip_bounds[i * 2].z;
      if (scene->fade_levels[clip_index] != 0.0f) {
        ++clip_index;
      }
      FUN_00716bc0(&delta, &scene->clip_bounds[i * 2 + 1],
                   scene->fade_ranges[clip_index]);
    }
  }
}

// Stand-in for 0x00733bf0 (lives in unk_00734e80.cpp): same convention, with
// no stack argument.
static __declspec(noinline) void FUN_00733bf0(nudisplay_list_s *scene) {
  i32 clip_index = 0;
  for (i32 i = 0; i < scene->clip_count; ++i) {
    if ((scene->visibility_flags[i] & 0x20) != 0) {
      __declspec(align(16)) NUVEC4 delta;
      delta.x = scene->clip_bounds[i * 2].x;
      delta.y = scene->clip_bounds[i * 2].y;
      delta.z = scene->clip_bounds[i * 2].z;
      if (scene->fade_levels[clip_index] != 0.0f) {
        ++clip_index;
      }
      FUN_00716bc0(&delta, &scene->clip_bounds[i * 2 + 1],
                   scene->fade_ranges[clip_index]);
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0073b270
void NuDisplaySceneRndr(nudisplay_list_s *scene) {
  u8 visibility_context[0x2800];
  Unk73b110Local temporary_scene;
  Unk73b110Vis *visibility;
  Unk73b110Item *gscene;
  struct {
    void *scene;
    void *special;
    void *e;
  } handle;
  i32 portal_filter;
  if (g_unk029f4614 != 0) {
    return;
  }
  if ((scene->render_flags & 4) != 0) {
    Unk_006fcec0();
    return;
  }
  FUN_006eb810(scene->local_state);
  visibility = (Unk73b110Vis *)FUN_007380a0(scene->gscene, visibility_context);
  if (g_unk029f2b68 != 0 && nuspecial_shadow_manager != 0) {
    if (visibility == 0 || (*((u8 *)visibility + 0x28) & 1) == 0) {
      FUN_00733bf0(scene);
    }
  } else {
    if (visibility == 0 || (*((u8 *)visibility + 0x28) & 1) == 0) {
      FUN_007338b0(scene, visibility);
    }
  }
  if (scene->clip_count != 0) {
    scene->render_flags |= 4;
  }
  Unk_006f1b00(scene);
  gscene = scene->gscene;
  if (gscene == 0) {
    temporary_scene.item = (Unk73b110Item *)scene;
    handle.scene = &temporary_scene;
  } else {
    handle.scene = gscene;
  }
  portal_filter =
      g_unk009a7270 != 0 && visibility->f18 != 0 && g_unk009a7214 != 0;
  if ((*((u8 *)scene + 0x76) & 1) != 0 || g_unk029f4618 != 0) {
    return;
  }
  for (i32 i = 0; i < scene->special_count; ++i) {
    if ((scene->specials[i].flags & 2) == 0) {
      continue;
    }
    handle.e = &scene->specials[i];
    Unk73b110Entry *special = &scene->specials[i];
    if (portal_filter != 0 &&
        (scene->visibility_flags[special->idx] & 8) == 0 &&
        ((visibility->bits[special->idx >> 3] >> (special->idx & 7)) & 1) ==
            0) {
      continue;
    }
    if (special != 0 && special->handle != -1 && special->handle != 0) {
      NuDisplayListRndrSpecial(&handle, (void *)special->handle, 0, 0, 0);
    } else {
      NuDisplayListRndrSpecial(&handle, (char *)special + 0x40, 0, 0, 0);
    }
  }
}

struct UnkGraphicsRenderTexture;
struct UnkRenderTexFilter;
struct PCEffectTexView;
struct Unk006fe540Shaders {
  void *vertex;
  void *pixel;
};
struct DeferredItemList {
  char pad0[0x4c];
  void FUN_00708c80(i32 a, i32 b, i32 c);
  void FUN_00708a40(i32 a, i32 b, i32 c);
};

// GLOBAL: LEGOBATMAN 0x009d0fbc
extern PCEffectTexView *g_unk009d0fbc;
// GLOBAL: LEGOBATMAN 0x009d0fc0
extern UnkRenderTexFilter *g_unk009d0fc0;
// GLOBAL: LEGOBATMAN 0x009d0fc4
extern UnkRenderTexFilter *g_unk009d0fc4;
// GLOBAL: LEGOBATMAN 0x009d0fc8
extern UnkRenderTexFilter *g_unk009d0fc8;
// GLOBAL: LEGOBATMAN 0x009d0ff8
extern UnkRenderTexFilter *g_unk009d0ff8;
// GLOBAL: LEGOBATMAN 0x029dcc24
extern i32 g_unk029dcc24;
// GLOBAL: LEGOBATMAN 0x029f3e2c
extern Unk006fe540Shaders *g_unk029f3e2c;

void NuMovieGrabClear(u32 flags, u32 color, f32 z);
void FUN_006f49e0(i32 mode);
extern "C" void PCDeviceSetVertexShader(void *shader);
extern "C" void PCDeviceSetPixelShader(void *shader);
extern void *g_nutex_029dcbec;
extern void *g_nutex_029dcbf0;

// Stand-in for 0x006fe540 (lives in numainfilter_gen_unk.cpp): gives
// FUN_0073b9c0 its register convention.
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
void FUN_006e84a0();
void Unk_006ea580(i32 *width, i32 *height);
i32 PCGraphicsEffectTextureWidth(UnkGraphicsRenderTexture *texture);
i32 PCGraphicsEffectTextureHeight(UnkGraphicsRenderTexture *texture);
void PCGraphicsEffectTextureSetFilterFields(UnkRenderTexFilter *texture,
                                            i32 first, i32 second, i32 third);
class PCFrustumClipSet {
public:
  bool TestBox(const NUVEC *minimum, const NUVEC *maximum, i32 group_index);
};

struct SscVec {
  f32 x, y, z;
};
static inline f32 SscLenSq(const SscVec &v) {
  return v.x * v.x + v.y * v.y + v.z * v.z;
}
static inline f32 SscDot(const SscVec &a, const SscVec &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
static inline void SscSub(SscVec &o, const SscVec &a, const SscVec &b) {
  o.x = a.x - b.x;
  o.y = a.y - b.y;
  o.z = a.z - b.z;
}

// Stand-in for 0x007069d0 (lives in unk_007040c0.cpp): gives
// FUN_0073b470 its register convention.
static __declspec(noinline) i32 ShadowSegmentClip(const SscVec *start,
                                                  const SscVec *end,
                                                  const SscVec *point,
                                                  f32 radius0, f32 radius1) {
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

struct Unk73b470Item {
  u8 type;
  u8 id;
  u8 pad2[2];
  void *next;
  u32 pad8[2];
};

struct Unk73b470List {
  u8 pad0[0x14];
  Unk73b470Item *mtl_last;         // 0x14
  Unk73b470Item *dynamic_geometry; // 0x18
  u8 pad1c[8];
  Unk73b470Item *items; // 0x24
  u8 pad28[0x1c];
};

struct Unk73b470Record {
  u8 pad0[0x260];
  SscVec endpoint0; // 0x260
  u32 pad26c;
  SscVec endpoint1; // 0x270
  u32 pad27c;
  f32 shadow_radius;       // 0x280
  Unk73b470List *lists[2]; // 0x284
  u8 pad28c[8];
  Unk73b470Item *cursor[2]; // 0x294
  Unk73b470Item *first[2];  // 0x29c
  Unk73b470Item *last[2];   // 0x2a4
  u8 pad2ac[0x2d0 - 0x2ac];
};

struct Unk73b470Material {
  u8 pad0[0x268];
  u8 shadow_set : 4; // 0x268
};

struct Unk73b470Object {
  i32 material_count;
  i32 *material_ids;
  i32 *item_indices;
};

struct Unk73b470Display {
  u8 pad0[8];
  Unk73b470Item *items; // 0x08
  u32 pad0c;
  i32 clip_count;                // 0x10
  Unk73b470Object *clip_objects; // 0x14
  u8 pad18[0x10];
  f32 *fade_levels; // 0x28
  u8 pad2c[0x18];
  NUVEC4 *clip_bounds;  // 0x44
  u8 *visibility_flags; // 0x48
};

struct Unk73b470Bounds {
  NUVEC4 center;
  NUVEC4 extent;
};

struct Unk73b470Scene {
  u8 pad0[0xc];
  Unk73b470Material **materials; // 0x0c
  u8 pad10[0xec];
  Unk73b470Bounds *portal_boxes; // 0xfc
  u8 pad100[0x10];
  Unk73b470Display *display_list; // 0x110
};

void NuDisplayListLinkItems(struct Unk006f16d0Item *item, i32 count);
void Unk_006fceb0(void);
// GLOBAL: LEGOBATMAN 0x029f3d50
extern NUVEC g_unk029f3d50;

struct Unk73b470Shadows {
  u8 pad0[0x180];
  Unk73b470Record render_sets[6]; // 0x180
  i32 render_set_count;           // 0x1260
  void FUN_0073b470(Unk73b470Scene *scene);
};

struct __declspec(align(16)) Unk73b470Vec {
  f32 x, y, z, w;
};

static inline void Unk73b470VecSub(Unk73b470Vec &difference,
                                   const Unk73b470Vec &a,
                                   const Unk73b470Vec &b) {
  difference.x = a.x - b.x;
  difference.y = a.y - b.y;
  difference.z = a.z - b.z;
}

static inline void Unk73b470VecAdd(Unk73b470Vec &sum, const Unk73b470Vec &a,
                                   const Unk73b470Vec &b) {
  sum.x = a.x + b.x;
  sum.y = a.y + b.y;
  sum.z = a.z + b.z;
}

static inline u32 *Unk73b470StreamAlign16() {
  *g_unk029f3d18 = (*g_unk029f3d18 + 15) & ~15u;
  return g_unk029f3d18;
}

static inline void Unk73b470ItemSetCall(Unk73b470Item *item) { item->id = 3; }

static inline void Unk73b470ItemInit(Unk73b470Item *item, u8 type, u8 op,
                                     void *next) {
  item->type = type;
  item->next = next;
  item->id = op;
}

static inline void Unk73b470AppendItem(Unk73b470List *list, u8 type,
                                       void *next) {
  list->items->type = type;
  Unk73b470ItemSetCall(list->items);
  list->items->next = next;
  list->items++;
}

static inline void Unk73b470AppendJump(Unk73b470List *list, void *next,
                                       Unk73b470Item *item) {
  list->mtl_last->next = next;
  Unk73b470Item *target = &list->dynamic_geometry[1];
  item->type = 0x8d;
  item->next = target;
  item->id = 1;
  list->mtl_last = item;
}

// from saga-pc nu2api/nu3d_includes.cpp
// (PC_SPECIAL_SHADOW_LIGHT::RenderSceneShadow)
// STUB: LEGOBATMAN 0x0073b470
void Unk73b470Shadows::FUN_0073b470(Unk73b470Scene *scene) {
  if (g_unk00adf718 != 0 && g_unk00adf71c != 0) {
    return;
  }
  i32 set;
  for (set = 0; set < render_set_count; ++set) {
    for (i32 variant = 0; variant < 2; ++variant) {
      render_sets[set].last[variant] = render_sets[set].first[variant] =
          render_sets[set].cursor[variant] = 0;
    }
  }
  Unk73b470Display *display = scene->display_list;
  i32 instance = 0;
  for (i32 clip = 0; clip < display->clip_count; ++clip) {
    if ((display->visibility_flags[instance] & 0x21) != 0x21) {
      while (display->fade_levels[clip] != 0.0f) {
        ++clip;
      }
      ++instance;
      continue;
    }
    NUVEC4 *bounds = display->clip_bounds + instance * 2;
    __declspec(align(16)) NUVEC delta = {g_unk029f3d50.x - bounds->x,
                                         g_unk029f3d50.y - bounds->y,
                                         g_unk029f3d50.z - bounds->z};
    if (display->fade_levels[clip] != 0.0f) {
      f32 distance =
          (delta.x * delta.x + delta.y * delta.y) + delta.z * delta.z;
      while (display->fade_levels[clip] > distance) {
        ++clip;
      }
    }
    Unk73b470Object *object = &display->clip_objects[clip];
    for (set = 0; set < render_set_count; ++set) {
      Unk73b470Record &record = render_sets[set];
      Unk73b470Vec sphere;
      sphere.x = scene->portal_boxes[instance].center.x;
      sphere.y = scene->portal_boxes[instance].center.y;
      sphere.z = scene->portal_boxes[instance].center.z;
      sphere.w = scene->portal_boxes[instance].center.w;
      if (ShadowSegmentClip(&record.endpoint0, &record.endpoint1,
                            (SscVec *)&sphere, record.shadow_radius,
                            scene->portal_boxes[instance].center.w) != 0) {
        Unk73b470Vec extent;
        Unk73b470Vec center;
        extent.x = scene->portal_boxes[instance].extent.x;
        extent.y = scene->portal_boxes[instance].extent.y;
        extent.z = scene->portal_boxes[instance].extent.z;
        center.x = scene->portal_boxes[instance].center.x;
        center.y = scene->portal_boxes[instance].center.y;
        center.z = scene->portal_boxes[instance].center.z;
        Unk73b470Vec minimum;
        Unk73b470Vec maximum;
        Unk73b470VecSub(minimum, center, extent);
        Unk73b470VecAdd(maximum, center, extent);
        if (((PCFrustumClipSet *)this)
                ->TestBox((NUVEC *)&minimum, (NUVEC *)&maximum, set)) {
          for (i32 i = 0; i < object->material_count; ++i) {
            Unk73b470Material *material =
                scene->materials[object->material_ids[i]];
            Unk73b470List *list =
                material->shadow_set > 0 ? record.lists[1] : record.lists[0];
            i32 variant = list - record.lists[0];
            if (record.cursor[variant] >= record.last[variant]) {
              if (record.cursor[variant] > record.last[variant]) {
                Unk_006fceb0();
              }
              u32 *stream = Unk73b470StreamAlign16();
              record.cursor[variant] = (Unk73b470Item *)((*stream + 15) & ~15u);
              *stream = ((*stream + 15) & ~15u) + 0x310;
              if (record.last[variant] != 0) {
                Unk73b470ItemInit(record.last[variant], 0x8d, 1,
                                  record.cursor[variant]);
              } else {
                record.first[variant] = record.cursor[variant];
              }
              record.last[variant] = (Unk73b470Item *)(*stream - 0x10);
            }
            Unk73b470ItemInit(record.cursor[variant], 0x80, 3,
                              scene->materials[object->material_ids[i]]);
            record.cursor[variant][1] =
                display->items[object->item_indices[i] - 1];
            record.cursor[variant][2] = display->items[object->item_indices[i]];
            Unk73b470ItemSetCall(&record.cursor[variant][1]);
            Unk73b470ItemSetCall(&record.cursor[variant][2]);
            record.cursor[variant] += 3;
          }
        }
      }
    }
    while (display->fade_levels[clip] != 0.0f) {
      ++clip;
    }
    ++instance;
  }
  FUN_0073b110((Unk73b110Item *)display, 0, 0);
  for (set = 0; set < render_set_count; ++set) {
    Unk73b470Record &record = render_sets[set];
    for (i32 variant = 0; variant < 2; ++variant) {
      if (record.first[variant] != 0) {
        Unk73b470List *list = record.lists[variant];
        NuDisplayListLinkItems((Unk006f16d0Item *)list, 1);
        Unk73b470AppendItem(list, 0x80, scene->materials[0]);
        Unk73b470AppendJump(list, record.first[variant],
                            record.cursor[variant]);
      }
    }
  }
}

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);

// FUNCTION: LEGOBATMAN 0x0073b9c0
void Unk0073a920::FUN_0073b9c0() {
  PCEffectTexView *tex = g_unk009d0fbc;
  i32 mode = g_unk029dcc24;
  UnkRenderTexFilter *b = g_unk009d0fc4;
  UnkRenderTexFilter *a = g_unk009d0fc0;
  UnkRenderTexFilter *c = g_unk009d0ff8 != 0 ? g_unk009d0ff8 : g_unk009d0fc8;
  i32 width;
  NuMovieGrabClear(0x800, 0, 1.0f);
  char ok = (char)Run((i32)a, (i32)c);
  FUN_006f49e0(mode);
  if (mode == 3) {
    Nu3dSetShaders(g_unk029f3e2c);
    if (tex != 0) {
      u32 *s = PCGraphicsEffectTextureSampler((UnkGraphicsRenderTexture *)tex);
      if (g_unk00b09808[0] != (i32)s[0] || g_unk00b09808[1] != (i32)s[1]) {
        PCGraphicsSetSamplerTuple(
            0, PCGraphicsEffectTextureSampler((UnkGraphicsRenderTexture *)tex));
      }
    }
    PCGraphicsBindEffectTexture(tex, 0);
    FUN_006e84a0();
  }
  i32 w = 0;
  i32 h = 0;
  Unk_006ea580(&w, &h);
  i32 filter;
  width = PCGraphicsEffectTextureWidth((UnkGraphicsRenderTexture *)b);
  if (width == w &&
      PCGraphicsEffectTextureHeight((UnkGraphicsRenderTexture *)b) == h) {
    filter = 1;
  } else {
    filter = 2;
  }
  PCGraphicsEffectTextureSetFilterFields(a, 1, 1, 0);
  PCGraphicsEffectTextureSetFilterFields(b, filter, filter, 0);
  PCGraphicsEffectTextureSetFilterFields(c, 1, 1, 0);
  ((DeferredItemList *)this)->FUN_00708c80((i32)b, (i32)a, (i32)c);
  if (ok != 0) {
    ((DeferredItemList *)this)->FUN_00708a40((i32)b, (i32)a, (i32)c);
  }
  PCGraphicsBindEffectTexture(0, 0);
  PCGraphicsBindEffectTexture(0, 2);
  PCGraphicsBindEffectTexture(0, 6);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  PCDeviceSetRenderState(0x34, 0);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0073bb60
void NuGScnRndr(NUGSCN *scene) {
  if (scene->additional_scenes != NULL && scene->frame_reset_marker > 0) {
    NuDisplaySceneRndr(
        scene->additional_scenes[scene->frame_reset_marker - 1]->display_list);
  } else {
    NuDisplaySceneRndr(scene->display_list);
  }
  ++scene->frame_reset_marker;
}
