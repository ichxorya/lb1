// batman/unk_0067c070.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0067c070
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0067c110
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0067c120
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0067c070(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// GLOBAL: LEGOBATMAN 0x00ad3988
extern i32 g_nuWindArg;
// GLOBAL: LEGOBATMAN 0x00ad398c
extern i32 g_nuWindCount;
// GLOBAL: LEGOBATMAN 0x00ad3990
extern u8 *g_nuWindBuf;

// GLOBAL: LEGOBATMAN 0x00ad397c
extern i32 g_nuWindState0;
// GLOBAL: LEGOBATMAN 0x00ad3980
extern i32 g_nuWindState1;
// GLOBAL: LEGOBATMAN 0x00ad3984
extern i32 g_nuWindState2;

// FUNCTION: LEGOBATMAN 0x0067c140
void NuWindInit(void) {
  i32 n = g_nuWindCount;
  i32 i;
  g_nuWindState2 = 0;
  g_nuWindState1 = 0;
  g_nuWindState0 = 0;
  for (i = 0; i < n; i++) {
    *(u16 *)(g_nuWindBuf + i * 0x4c) = 0;
  }
}

struct NUWINDGROUP_s {
  u16 in_use;
  u8 pad2[0x4a];
};

// from saga-pc nu2api/nuwind.c
// FUNCTION: LEGOBATMAN 0x0067c180
u8 *NuWindAllocateGrp(void) {
  i32 index;
  for (index = 0; index < g_nuWindCount; ++index) {
    if (((NUWINDGROUP_s *)g_nuWindBuf)[index].in_use == 0) {
      ((NUWINDGROUP_s *)g_nuWindBuf)[index].in_use = 1;
      return (u8 *)&((NUWINDGROUP_s *)g_nuWindBuf)[index];
    }
  }
  return 0;
}

struct NuWMtx {
  u8 pad0[0x10];
  f32 m10;
  f32 m11;
  f32 m12;
  u8 pad1c[0x10];
  f32 m23;
  f32 m30;
  f32 m31;
  f32 m32;
  f32 m33;
};
struct NuWGrp {
  u16 in_use;
  u8 pad2[2];
  void *scene;
  void *special;
  NuWMtx *matrices;
  u8 pad10[0xc];
  u8 drawn;
  u8 visible;
  i16 matrix_count;
  u8 pad20[0x10];
  f32 near_distance;
  f32 far_distance;
  u8 pad38[0x14];
};
// ref/saga-pc nu2api/nu3d/nuhspecial.h: the 12-byte special handle.
struct NuWSpecial {
  void *scene;           // 0x00
  void *special;         // 0x04
  void *display_special; // 0x08
};
extern NuWGrp *g_nuWindCur;
extern f32 g_nuWindCamX;
extern f32 g_nuWindCamY;
extern f32 g_nuWindCamZ;
extern int NuSpecialDrawAt(u32 *sp, NuWMtx *mtx);

struct NuWSrc {
  void *scene;
  u32 pad4;
  void *display_special;
};
struct NuWNewGrp {
  u16 in_use;
  u16 flags;
  void *scene;
  void *special;
  NuWMtx *matrices;
  struct {
    f32 x, y, z;
  } center;
  u8 drawn;
  u8 visible;
  i16 matrix_count;
  f32 value20;
  f32 value24;
  f32 radius_squared;
  f32 radius;
  f32 near_distance;
  f32 far_distance;
  f32 extended_radius_squared;
  f32 distance_range;
  f32 max_bend;
  f32 max_bend_squared;
  f32 contact_stiffness;
};

// from saga-pc nu2api/nuwind.c
// FUNCTION: LEGOBATMAN 0x0067c1c0
void NuWindFreeGrp(NUWINDGROUP_s *group) {
  if (group != 0) {
    group->in_use = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0067c1d0
NuWNewGrp *NuWindCreateMtx(NuWSrc *source, NuWMtx *matrices, i16 count,
                           f32 value20, f32 value24, i32 flags,
                           f32 near_distance, f32 far_distance) {
  NuWNewGrp *group = (NuWNewGrp *)NuWindAllocateGrp();
  NuWMtx *matrix = matrices;
  i32 index;
  f32 min_x;
  f32 min_y;
  f32 min_z;
  f32 max_x;
  f32 max_y;
  f32 max_z;
  if (group == 0 || matrix == 0) {
    if (group)
      group->in_use = 0;
    return 0;
  }
  group->matrices = matrices;
  group->scene = source->scene;
  group->special = source->display_special;
  group->matrix_count = count;
  group->value20 = value20;
  group->value24 = value24;
  group->flags = (u16)flags;
  group->near_distance = near_distance;
  group->far_distance = far_distance;
  group->extended_radius_squared = far_distance * far_distance;
  group->distance_range = group->far_distance - group->near_distance;
  group->contact_stiffness = 0.2f;
  group->max_bend = 0.025f;
  group->max_bend_squared = 0.00062500004f;

  min_x = min_y = min_z = 10000000.0f;
  max_x = max_y = max_z = -10000000.0f;
  for (index = 0; index < count; ++index, ++matrix) {
    if (matrix->m30 < min_x) {
      min_x = matrix->m30;
    }
    if (matrix->m31 < min_y) {
      min_y = matrix->m31;
    }
    if (matrix->m32 < min_z) {
      min_z = matrix->m32;
    }
    if (matrix->m30 > max_x) {
      max_x = matrix->m30;
    }
    if (matrix->m31 > max_y && matrix->m31 < 2000000.0) {
      max_y = matrix->m31;
    }
    if (matrix->m32 > max_z) {
      max_z = matrix->m32;
    }
  }
  group->center.x = 0.5 * (max_x + min_x);
  group->center.y = 0.5 * (max_y + min_y);
  group->center.z = 0.5 * (max_z + min_z);
  group->radius_squared =
      1.5 + ((0.5 * (max_x - min_x)) * ((max_x - min_x) * 0.5) +
             ((max_y - min_y) * 0.5) * (0.5 * (max_y - min_y)) +
             ((max_z - min_z) * 0.5) * (0.5 * (max_z - min_z)));
  group->extended_radius_squared += group->radius_squared;
  group->radius = NuFsqrt(group->radius_squared);
  return group;
}

struct NuWVec {
  f32 x, y, z;
};

// from saga-pc nu2api/nuwind.c
// STUB: LEGOBATMAN 0x0067c6b0
void NuWindUpdateArray(NuWVec **positions) {
  i32 instance;
  i32 index;
  i32 object;
  i32 any_interaction;
  i32 closest;
  f32 scale;
  f32 contact_height;
  f32 contact_radius;
  f32 contact_x;
  f32 contact_z;
  NuWMtx *matrix;
  NuWNewGrp *group;
  f32 closest_squared;
  f32 squared;
  f32 target_x;
  f32 target_z;
  NuWVec wind;
  i32 nearby[8];

  group = (NuWNewGrp *)g_nuWindBuf;
  g_nuWindState0 += 501;
  g_nuWindState2 += 133;
  g_nuWindState1 += 377;
  wind.x = NuSinApprox(0x4000 - (i32)(NuSinApprox(g_nuWindState2) * -8192.0f)) *
               0.75f +
           NuSinApprox(g_nuWindState1 + 0x4000) * 0.15f;
  wind.z = NuSinApprox((i32)(NuSinApprox(g_nuWindState2) * 8192.0f)) * 0.75f -
           NuSinApprox(g_nuWindState1) * 0.15f;
  any_interaction = 0;
  for (index = 0; index < g_nuWindCount; ++index, ++group) {
    if (group->in_use != 0) {
      if ((group->center.x - g_nuWindCamX) * (group->center.x - g_nuWindCamX) +
              (group->center.y - g_nuWindCamY) *
                  (group->center.y - g_nuWindCamY) +
              (group->center.z - g_nuWindCamZ) *
                  (group->center.z - g_nuWindCamZ) <
          group->extended_radius_squared) {
        group->visible = 1;
        if (group->drawn != 0 && group->value20 > 0.0f) {
          matrix = group->matrices;
          if (group->flags != 0) {
            for (object = 0; object < 8; ++object) {
              if (positions[object] == 0) {
                nearby[object] = 0;
              } else if ((group->center.x - positions[object]->x) *
                                 (group->center.x - positions[object]->x) +
                             (group->center.y - positions[object]->y) *
                                 (group->center.y - positions[object]->y) +
                             (group->center.z - positions[object]->z) *
                                 (group->center.z - positions[object]->z) <
                         group->radius_squared) {
                nearby[object] = 1;
                any_interaction = 1;
              } else {
                nearby[object] = 0;
              }
            }
          }
          if (group->flags == 0 || any_interaction == 0) {
            for (instance = 0; instance < group->matrix_count;
                 ++instance, ++matrix) {
              target_x =
                  matrix->m33 * wind.x *
                  (NuSinApprox((i32)((f32)g_nuWindState0 +
                                     (matrix->m30 + matrix->m32) * 8192.0f)) *
                       0.5f +
                   1.0f);
              target_z =
                  matrix->m33 * wind.z *
                  (NuCosApprox((i32)((f32)g_nuWindState0 +
                                     (matrix->m30 + matrix->m32) * 8192.0f)) *
                       0.5f +
                   1.0f);
              matrix->m10 += (target_x - matrix->m10) * 0.2f;
              matrix->m12 += (target_z - matrix->m12) * 0.2f;
              scale = 1.0f - NuFsqrt(matrix->m10 * matrix->m10 +
                                     matrix->m12 * matrix->m12) *
                                 0.35f;
              if (scale < 0.05f) {
                scale = 0.05f;
              }
              matrix->m10 *= scale;
              matrix->m12 *= scale;
              matrix->m23 = 1.0f / scale;
              if (scale < 0.19f) {
                scale = 0.19f;
              }
              matrix->m11 = (matrix->m33 / group->value20) * scale;
            }
          } else {
            for (instance = 0; instance < group->matrix_count;
                 ++instance, ++matrix) {
              closest_squared = 1000000.0f;
              closest = -1;
              for (object = 0; object < 8; ++object) {
                if (positions[object] != 0) {
                  squared = (matrix->m30 - positions[object]->x) *
                                (matrix->m30 - positions[object]->x) +
                            (matrix->m32 - positions[object]->z) *
                                (matrix->m32 - positions[object]->z);
                  if (squared < closest_squared) {
                    closest_squared = squared;
                    closest = object;
                  }
                }
              }
              if (closest == -1) {
                break;
              }
              if (positions[closest]->y - matrix->m31 >
                  (group->value24 * matrix->m33) / group->value20) {
                contact_radius = 0.0f;
                contact_height = (matrix->m33 * 0.2f) / group->value20;
              } else {
                contact_radius = 0.45f;
                if (positions[closest]->y - matrix->m31 < 0.0f) {
                  contact_height = (matrix->m33 * 0.2f) / group->value20;
                } else {
                  contact_height =
                      (((positions[closest]->y - matrix->m31) * 0.5f + 0.2f) *
                       matrix->m33) /
                      group->value20;
                }
              }
              matrix->m10 *= matrix->m23;
              matrix->m12 *= matrix->m23;
              contact_x = (matrix->m10 * contact_height + matrix->m30) -
                          positions[closest]->x;
              contact_z = (matrix->m12 * contact_height + matrix->m32) -
                          positions[closest]->z;
              scale = contact_x * contact_x + contact_z * contact_z;
              if (scale >= contact_radius * contact_radius) {
                target_x =
                    matrix->m33 * wind.x *
                    (NuSinApprox((i32)((f32)g_nuWindState0 +
                                       (matrix->m30 + matrix->m32) * 8192.0f)) *
                         0.5f +
                     1.0f);
                target_z =
                    matrix->m33 * wind.z *
                    (NuCosApprox((i32)((f32)g_nuWindState0 +
                                       (matrix->m30 + matrix->m32) * 8192.0f)) *
                         0.5f +
                     1.0f);
                contact_x = 0.2f * (target_x - matrix->m10);
                contact_z = 0.2f * (target_z - matrix->m12);
                scale = contact_x * contact_x + contact_z * contact_z;
                if (scale > 0.000144f) {
                  scale = 0.012f / NuFsqrt(scale);
                  contact_x *= scale;
                  contact_z *= scale;
                }
                matrix->m10 += contact_x;
                matrix->m12 += contact_z;
              } else {
                if (scale == 0.0f) {
                  contact_x = contact_radius;
                  contact_z = 0.0f;
                } else {
                  scale = contact_radius / NuFsqrt(scale);
                  contact_x *= scale;
                  contact_z *= scale;
                }
                contact_x = (0.3f * ((positions[closest]->x + contact_x) -
                                     matrix->m30)) /
                            contact_height;
                contact_z = (0.3f * ((positions[closest]->z + contact_z) -
                                     matrix->m32)) /
                            contact_height;
                scale = contact_x * contact_x + contact_z * contact_z;
                if (scale > 0.25f) {
                  scale = 0.5f / NuFsqrt(scale);
                  contact_x *= scale;
                  contact_z *= scale;
                }
                contact_x =
                    (contact_x - matrix->m10) * group->contact_stiffness;
                contact_z =
                    (contact_z - matrix->m12) * group->contact_stiffness;
                scale = contact_x * contact_x + contact_z * contact_z;
                if (scale > group->max_bend_squared) {
                  scale = group->max_bend / NuFsqrt(scale);
                  contact_x *= scale;
                  contact_z *= scale;
                }
                matrix->m10 += contact_x;
                matrix->m12 += contact_z;
                target_x =
                    matrix->m33 * wind.x *
                    (1.0f + (NuSinApprox(
                                 (i32)((f32)g_nuWindState0 +
                                       (matrix->m30 + matrix->m32) * 8192.0f)) *
                             0.5f));
                target_z =
                    matrix->m33 * wind.z *
                    (NuCosApprox((i32)((f32)g_nuWindState0 +
                                       (matrix->m30 + matrix->m32) * 8192.0f)) *
                         0.5f +
                     1.0f);
                matrix->m10 += (target_x - matrix->m10) * 0.05f;
                matrix->m12 += (target_z - matrix->m12) * 0.05f;
              }
              scale = 1.0f - NuFsqrt(matrix->m10 * matrix->m10 +
                                     matrix->m12 * matrix->m12) *
                                 0.35f;
              if (scale < 0.05f) {
                scale = 0.05f;
              }
              matrix->m10 *= scale;
              matrix->m12 *= scale;
              matrix->m23 = 1.0f / scale;
              if (scale < 0.19f) {
                scale = 0.19f;
              }
              matrix->m11 = (matrix->m33 / group->value20) * scale;
            }
          }
        }
      } else {
        group->visible = 0;
      }
    }
  }
}

struct Unk67d130Args {
  int v[8];
};

// FUNCTION: LEGOBATMAN 0x0067d130
void FUN_0067d130(int a) {
  Unk67d130Args s = {0};
  s.v[0] = a;
  NuWindUpdateArray((NuWVec **)s.v);
}

// FUNCTION: LEGOBATMAN 0x0067d170
void NuWindDraw(void) {
  i32 instance;
  i32 index;
  NuWMtx *matrix;
  NuWGrp *group;
  f32 near_squared;
  f32 far_squared;
  f32 saved_m23;
  f32 saved_m33;
  f32 distance_squared;
  NuWSpecial special;
  special.special = 0;
  group = (NuWGrp *)g_nuWindBuf;
  for (index = 0; index < g_nuWindCount; ++index, ++group) {
    if (group->in_use != 0 && group->visible != 0) {
      g_nuWindCur = group;
      group->drawn = 0;
      matrix = group->matrices;
      near_squared = group->near_distance * group->near_distance;
      far_squared = group->far_distance * group->far_distance;
      for (instance = 0; instance < group->matrix_count; ++instance, ++matrix) {
        saved_m23 = matrix->m23;
        saved_m33 = matrix->m33;
        matrix->m33 = 1.0f;
        distance_squared =
            (matrix->m30 - g_nuWindCamX) * (matrix->m30 - g_nuWindCamX) +
            (matrix->m31 - g_nuWindCamY) * (matrix->m31 - g_nuWindCamY) +
            (matrix->m32 - g_nuWindCamZ) * (matrix->m32 - g_nuWindCamZ);
        if (distance_squared < far_squared) {
          if (near_squared > distance_squared) {
            matrix->m23 = 0.0f;
          } else {
            matrix->m23 = 1.0e-11f;
          }
          special.scene = group->scene;
          special.display_special = group->special;
          if (NuSpecialDrawAt((u32 *)&special, matrix) != 0) {
            group->drawn = 1;
          }
        }
        matrix->m23 = saved_m23;
        matrix->m33 = saved_m33;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0067d2a0
void NuWindSetup(u8 **mem, i32 unused, i32 arg, i32 count) {
  g_nuWindCount = count;
  g_nuWindArg = arg;
  *mem = (u8 *)(((u32)*mem + 0xf) & ~0xf);
  g_nuWindBuf = *mem;
  *mem += count * 0x4c;
}
