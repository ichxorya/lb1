// gameapi/unk_005a1700.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x005a1700
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005a1700(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nuvec.h"

typedef struct KEEP_SCREEN_PLANE { // size 0x18
  NUVEC point;                     // 0x00
  NUVEC normal;                    // 0x0c
} KEEP_SCREEN_PLANE;

struct CamResetView {
  u8 pad0[0x218];
  f32 f218, f21c, f220, f224, f228, f22c, f230, f234, f238, f23c;
};
extern CamResetView *GameCam;

// FUNCTION: LEGOBATMAN 0x005a1720
void CamResetFloats_005a1720(CamResetView *cam) {
  if (cam == 0) {
    cam = GameCam;
  }
  cam->f238 = 0.0f;
  cam->f23c = 0.0f;
  cam->f230 = 0.0f;
  cam->f234 = 0.0f;
  cam->f228 = 0.0f;
  cam->f22c = 0.0f;
  cam->f218 = 0.0f;
  cam->f21c = 0.0f;
  cam->f220 = 0.0f;
  cam->f224 = 1.0f;
}

struct Unk5a1770Raw {
  u8 pad0[0x90];
  u8 lx, ly, rx, ry; // 0x90..0x93
};
struct Unk5a1770Pad {
  Unk5a1770Raw *raw; // 0x00
  u32 btn;           // 0x04
  u8 pad8[0x1d];
  u8 type; // 0x25
};
struct Unk5a1770Pl {
  u8 pad0[0x1fc];
  u32 flags; // 0x1fc
  u8 pad200[0x112c - 0x200];
  Unk5a1770Pad *pad; // 0x112c
};
struct Unk5a1770Wx {
  u8 pad0[0xc8];
  f32 fc8, fcc;
};
struct Unk5a1770World {
  u8 pad0[0x12c];
  Unk5a1770Wx *f12c;
};
f32 SeekLinearF(f32 current, f32 target, f32 step);
f32 SeekValF(f32 current, f32 target, f32 step);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
i32 qrand(void);
// GLOBAL: LEGOBATMAN 0x009c5828
extern i32 g_unk009c5828;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern Unk5a1770Pl *g_unk00ab3960[2];
// GLOBAL: LEGOBATMAN 0x00a96094
extern i32 (*g_unk00a96094)(Unk5a1770Pl *);
// GLOBAL: LEGOBATMAN 0x0095f740
extern u32 g_unk0095f740;
// GLOBAL: LEGOBATMAN 0x0095f744
extern u32 g_unk0095f744;
// GLOBAL: LEGOBATMAN 0x0095f748
extern u32 g_unk0095f748;
// GLOBAL: LEGOBATMAN 0x0095f74c
extern u32 g_unk0095f74c;
// GLOBAL: LEGOBATMAN 0x0095f630
extern i32 g_unk0095f630;
// GLOBAL: LEGOBATMAN 0x0095f634
extern i32 g_unk0095f634;
// GLOBAL: LEGOBATMAN 0x00960894
extern Unk5a1770World *WORLD;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00ab399c
extern f32 g_unk00ab399c;
// GLOBAL: LEGOBATMAN 0x00ab39a0
extern f32 g_unk00ab39a0;
// GLOBAL: LEGOBATMAN 0x00869d58
extern f32 g_unk00869d58;
// GLOBAL: LEGOBATMAN 0x00851084
extern f32 g_unk00851084;
// GLOBAL: LEGOBATMAN 0x00859dc4
extern f32 g_unk00859dc4;
// GLOBAL: LEGOBATMAN 0x0085cc50
extern f32 g_unk0085cc50;

// STUB: LEGOBATMAN 0x005a1770
void CamPadSway_005a1770(CamResetView *cam) {
  f32 n;
  if (cam == 0) {
    cam = GameCam;
  }
  cam->f228 = 0.0f;
  cam->f22c = 0.0f;
  n = 0.0f;
  if (g_unk009c5828 == 0) {
    for (i32 i = 0; i < 2; i++) {
      Unk5a1770Pl *pl = g_unk00ab3960[i];
      if (pl != 0 && (pl->flags & 0x80) && pl->pad->raw != 0) {
        i32 mode = 1;
        if (g_unk00a96094 != 0)
          mode = g_unk00a96094(pl);
        if (mode == 2) {
          Unk5a1770Pad *pad = g_unk00ab3960[i]->pad;
          f32 xv, yv;
          if (pad->type == 1) {
            u32 btn = pad->btn;
            u32 m = btn & (g_unk0095f74c | g_unk0095f748);
            if (m == g_unk0095f748)
              xv = -1.0f;
            else if (m == g_unk0095f74c)
              xv = 1.0f;
            else
              xv = 0.0f;
            m = btn & (g_unk0095f744 | g_unk0095f740);
            if (m == g_unk0095f740)
              yv = -1.0f;
            else if (m == g_unk0095f744)
              yv = 1.0f;
            else
              yv = 0.0f;
          } else {
            Unk5a1770Raw *raw = pad->raw;
            xv = (f32)(raw->rx - 127.5);
            xv = xv * (1.0f / 127.5f);
            yv = (f32)(raw->ry - 127.5);
            yv = yv * (1.0f / 127.5f);
          }
          Unk5a1770Wx *wx = WORLD->f12c;
          cam->f228 =
              (f32)((g_unk0095f630 << 16) / 360) * yv * wx->fc8 + cam->f228;
          cam->f22c =
              (f32)((g_unk0095f634 << 16) / 360) * xv * wx->fcc + cam->f22c;
          n = n + 1.0;
        } else if (mode == 1) {
          Unk5a1770Raw *raw = g_unk00ab3960[i]->pad->raw;
          Unk5a1770Wx *wx = WORLD->f12c;
          f32 xv = (f32)(raw->lx - 127.5);
          xv = xv * (1.0f / 127.5f);
          f32 yv = (f32)(raw->ly - 127.5);
          yv = yv * (1.0f / 127.5f);
          cam->f228 =
              yv * (f32)((g_unk0095f630 << 16) / 360) * wx->fc8 + cam->f228;
          cam->f22c =
              (f32)((g_unk0095f634 << 16) / 360) * xv * wx->fcc + cam->f22c;
          n = n + 1.0;
        }
        if (n > 1.0f) {
          f32 inv = 1.0f / n;
          cam->f228 = cam->f228 * inv;
          cam->f22c = cam->f22c * inv;
        }
      }
    }
  }
  {
    f32 c1 = cam->f228;
    f32 c2 = cam->f22c;
    f32 s3;
    if (g_unk00869d58 > NuFabs(cam->f228) &&
        g_unk00869d58 > NuFabs(cam->f22c) && g_unk00851084 <= g_unk00ab399c &&
        g_unk00851084 <= g_unk00ab39a0) {
      cam->f218 = cam->f218 + FRAMETIME;
      if (ParticlesPerSecond(g_unk00859dc4, FRAMETIME) > 0) {
        f32 a = (g_unk0095f630 << 16) / 360;
        cam->f21c = qrand() * 1.5259021893143654e-5 * a * 2.0 - a;
        f32 b = (g_unk0095f634 << 16) / 360;
        cam->f220 = qrand() * 1.5259021893143654e-5 * b * 2.0 - b;
        if (g_unk00851084 > cam->f218) {
          f32 s = cam->f218 / 10.0;
          cam->f21c = cam->f21c * s;
          cam->f220 = cam->f220 * s;
        }
      }
      c1 = cam->f21c;
      c2 = cam->f220;
      s3 = FRAMETIME * 3.0;
      cam->f224 = SeekLinearF(cam->f224, g_unk0085cc50, s3);
    } else {
      cam->f218 = 0.0f;
      cam->f21c = 0.0f;
      cam->f220 = 0.0f;
      s3 = FRAMETIME * 1.5;
      cam->f224 = SeekLinearF(cam->f224, 1.0f, s3);
    }
    s3 = cam->f224 * 3.0;
    cam->f230 = SeekLinearF(cam->f230, c1,
                            ((g_unk0095f630 << 16) / 360) * FRAMETIME * 2.0f);
    cam->f234 = SeekLinearF(cam->f234, c2,
                            ((g_unk0095f634 << 16) / 360) * FRAMETIME * 2.0f);
    cam->f238 = SeekValF(cam->f238, cam->f230, s3);
    cam->f23c = SeekValF(cam->f23c, cam->f234, s3);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/camera.cpp
// FUNCTION: LEGOBATMAN 0x005a1db0
static void MakePlayPlane(KEEP_SCREEN_PLANE *plane, NUVEC *a, NUVEC *b,
                          NUVEC *c, NUVEC *d) {
  NUVEC first_edge;
  NUVEC second_edge;
  plane->point.x = (a->x + b->x + c->x + d->x) * 0.25f;
  plane->point.y = (a->y + b->y + c->y + d->y) * 0.25f;
  plane->point.z = (a->z + b->z + c->z + d->z) * 0.25f;
  NuVecSub(&first_edge, b, a);
  NuVecSub(&second_edge, c, a);
  NuVecCross(&plane->normal, &first_edge, &second_edge);
  NuVecNorm(&plane->normal, &plane->normal);
}

struct PlayCorner {
  NUVEC near_point;
  NUVEC far_point;
};
#include "../nu2api/numath/numtx.h"
struct PlayCam {
  u8 pad0[0x78];
  numtx_s target_mtx;
  numtx_s render_mtx;
  u8 pad_f8[0x24];
  NUVEC position;
};
extern f32 PANEL3DMULX;
extern f32 PANEL3DMULY;
extern NUVEC PlayPlaneCorners[4];
extern f32 PP_dist;
extern i32 PlayPlanesUseRenderMtx;
extern KEEP_SCREEN_PLANE PlayPlane[6];

// FUNCTION: LEGOBATMAN 0x005a1e30
void MakePlayPlanes(PlayCam *camera) {
  NUVEC ray;
  PlayCorner corners[4];
  i32 i;
  for (i = 0; i < 4; i++) {
    ray.x = PlayPlaneCorners[i].x * PANEL3DMULX;
    ray.y = PlayPlaneCorners[i].y * PANEL3DMULY;
    ray.z = PlayPlaneCorners[i].z;
    NuVecMtxRotate(&ray, &ray,
                   PlayPlanesUseRenderMtx != 0 ? &camera->render_mtx
                                               : &camera->target_mtx);
    NuVecAdd(&corners[i].near_point, &ray, &camera->position);
    NuVecNorm(&ray, &ray);
    corners[i].far_point.x = corners[i].near_point.x + PP_dist * ray.x;
    corners[i].far_point.y = (PP_dist * ray.y) + corners[i].near_point.y;
    corners[i].far_point.z = corners[i].near_point.z + PP_dist * ray.z;
  }
  // Plane order is near, left, right, top, bottom, far.
  MakePlayPlane(&PlayPlane[1], &corners[0].near_point, &corners[0].far_point,
                &corners[2].far_point, &corners[2].near_point);
  MakePlayPlane(&PlayPlane[2], &corners[1].far_point, &corners[1].near_point,
                &corners[3].near_point, &corners[3].far_point);
  MakePlayPlane(&PlayPlane[3], &corners[0].near_point, &corners[1].near_point,
                &corners[1].far_point, &corners[0].far_point);
  MakePlayPlane(&PlayPlane[4], &corners[2].near_point, &corners[2].far_point,
                &corners[3].far_point, &corners[3].near_point);
  MakePlayPlane(&PlayPlane[0], &corners[0].near_point, &corners[2].near_point,
                &corners[3].near_point, &corners[1].near_point);
  MakePlayPlane(&PlayPlane[5], &corners[0].far_point, &corners[1].far_point,
                &corners[3].far_point, &corners[2].far_point);
}
