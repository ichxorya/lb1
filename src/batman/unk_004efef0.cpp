// batman/unk_004efef0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/gizmo_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x004efef0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004effb0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004effd0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x004f0000
static void NuMtxRotateZInline(f32 *m, i32 a);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004efef0(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// The rest of this TU is the Mac's Signal file (saga
// legoapi/props/objects/signal.cpp, .. Signals_RegisterGizmo 0x4f2170);
// callbacks named by their RegisterGizmo slot.

#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <math.h>
#include <stddef.h>
#include <string.h>

typedef struct SIGNAL_s {
  u8 pad0[0x30];
  nuvec_s v30; // 0x30
  u32 pad3c;
  char name[0x10];  // 0x40
  nuvec_s position; // 0x50
  u32 special5c[3]; // 0x5c, nuhspecial_s
  i16 s68;          // 0x68
  u16 ang6a;        // 0x6a
  u16 ang6c;        // 0x6c
  u16 s6e, s70, s72;
  char b74; // 0x74
  char b75; // 0x75
  u8 pad76;
  u8 visible : 1;                                    // 0x77
  u8 active : 1;                                     // 0x77 bit 1
  u8 b77_2 : 1;                                      // 0x77 bit 2
  u8 has_platform : 1;                               // 0x77 bit 3
  u8 cnt : 2;                                        // 0x77 bits 4-5
  u8 b77_6 : 1;                                      // 0x77 bit 6
  f32 f78, f7c;                                      // 0x78
  nuvec_s v80;                                       // 0x80
  char *item8c;                                      // 0x8c
  nuvec_s v90;                                       // 0x90
  nuvec_s v9c;                                       // 0x9c
  i16 platform_id;                                   // 0xa8
  u16 saa;                                           // 0xaa
  u16 sac;                                           // 0xac
  i16 sae;                                           // 0xae
  struct GIZMOBLOWUP_s *blowups[(0x3d0 - 0xb0) / 4]; // 0xb0
  f32 f3d0;                                          // 0x3d0
  f32 f3d4;                                          // 0x3d4
} SIGNAL;

typedef struct SIGNALPROGRESS_s {
  u8 suit_letters[0x20]; // 0x00
  u32 active_mask;       // 0x20
  u32 visible_mask;      // 0x24
} SIGNALPROGRESS;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
extern "C" i16 EdFileReadShort(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
extern "C" u8 EdFileReadUnsignedChar(void);
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name);
int NuSpecialExistsFn(nuhspecial_s *sp);
struct GIZMOBLOWUP_s *GizmoBlowUp_FindByName(WORLDINFO_s *world, char *name);

// FUNCTION: LEGOBATMAN 0x004f0100
i32 Signals_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  char special_name[0x100];
  char blowup_name[0x100];
  i32 i = 0;
  if (world->signal_count == 0) {
    i32 version = EdFileReadInt();
    world->signal_count = EdFileReadInt();
    for (i = 0; i < world->signal_count; i++) {
      SIGNAL *sig = &world->signals[i];
      EdFileRead(world->signals[i].name, 0x10);
      EdFileReadNuVec(&world->signals[i].position);
      world->signals[i].b74 = EdFileReadChar();
      if (version >= 2) {
        world->signals[i].b75 = EdFileReadChar();
        world->signals[i].s68 = EdFileReadShort();
      } else {
        world->signals[i].b75 = 'b';
        world->signals[i].s68 = 0;
      }
      if (version >= 4) {
        world->signals[i].saa = EdFileReadShort();
        EdFileReadNuVec(&world->signals[i].v9c);
        if (version < 6 && !(world->signals[i].saa & 1)) {
          world->signals[i].saa |= 1;
          world->signals[i].v9c = world->signals[i].position;
        }
      } else {
        world->signals[i].saa = 0;
        world->signals[i].v9c = world->signals[i].position;
      }
      if (version >= 5) {
        i32 len = EdFileReadChar();
        if (len != 0) {
          memset(special_name, 0, sizeof(special_name));
          EdFileRead(special_name, len);
          NuSpecialFind(world->scn140,
                        (nuhspecial_s *)world->signals[i].special5c,
                        special_name, 0);
          if (!NuSpecialExistsFn((nuhspecial_s *)world->signals[i].special5c))
            memset(world->signals[i].special5c, 0,
                   sizeof(world->signals[i].special5c));
        }
      }
      if (version >= 7) {
        i32 n = EdFileReadUnsignedChar();
        i32 k = 0;
        for (i32 j = 0; j < n; j++) {
          i32 len = EdFileReadChar();
          if (len != 0) {
            EdFileRead(blowup_name, len);
            blowup_name[len] = 0;
            struct GIZMOBLOWUP_s *b =
                GizmoBlowUp_FindByName(world, blowup_name);
            if (b != NULL) {
              world->signals[i].blowups[k] = b;
              k++;
            }
          }
        }
      }
    }
    return 1;
  }
  return 0;
}

struct PickupHolder_s {
  char pad0[0x51d4];
  char *items;
  i32 count;
};
extern "C" i16 NewPlatPickupInst(void *object, i32 type);

// FUNCTION: LEGOBATMAN 0x004f0440
void Signals_InitTerrain(PickupHolder_s *w) {
  i32 i;
  for (i = 0; i < w->count; i++) {
    *(i16 *)(w->items + i * 0x3d8 + 0xa8) =
        NewPlatPickupInst(w->items + i * 0x3d8, 2);
  }
}

// FUNCTION: LEGOBATMAN 0x004f04a0
void *Signals_ReserveBufferSpace(void *world_info) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_info;
  world->signals = NULL;
  world->signal_count = 0;
  if (world->current_level->max_signals > 0) {
    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    world->signals = (SIGNAL *)world->buf104.void_ptr;
    world->buf104.addr += world->current_level->max_signals * sizeof(SIGNAL);
  }
  return world->signals;
}

// FUNCTION: LEGOBATMAN 0x004f0510
void Signal_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo != NULL)
    ((SIGNAL *)gizmo->object)->active = active != 0;
}

// FUNCTION: LEGOBATMAN 0x004f0540
i32 Signal_ActivateRev(GIZMO *gizmo, i32 active, i32 reverse) {
  if (gizmo == NULL || gizmo->object == NULL)
    return 0;
  SIGNAL *signal = (SIGNAL *)gizmo->object;
  if ((reverse & 1) != 0)
    return active == signal->active;
  signal->active = active == 0;
  return 1;
}

extern "C" i16 NewPlatPickupInst(void *m, i32 type);
extern "C" i32 DeletePlatinst(i32 index);

// FUNCTION: LEGOBATMAN 0x004f05a0
static void Signal_SetVisibility(SIGNAL *signal, i32 visible) {
  u8 was_visible = signal->visible;
  signal->visible = visible != 0;
  if (signal->visible && !was_visible) {
    signal->platform_id = NewPlatPickupInst(signal, 2);
    signal->has_platform = 1;
  } else if (!signal->visible && was_visible) {
    DeletePlatinst(signal->platform_id);
  }
}

// FUNCTION: LEGOBATMAN 0x004f0610
void Signal_SetGizmoVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL)
    Signal_SetVisibility((SIGNAL *)gizmo->object, visible);
}

// FUNCTION: LEGOBATMAN 0x004f0630
nuvec_s *Signal_GetPos(GIZMO *gizmo) {
  if (gizmo != NULL && gizmo->object != NULL)
    return &((SIGNAL *)gizmo->object)->position;
  return NULL;
}

struct Unk004f0650View {
  char pad0[0x30];
  nuvec_s pos; // 0x30
  char pad3c[0x50 - 0x3c];
  nuvec_s pos2; // 0x50
};

// FUNCTION: LEGOBATMAN 0x004f0650
void Unk_004f0650(Unk004f0650View *view, const nuvec_s *pos) {
  if (view != NULL && pos != NULL) {
    view->pos2 = *pos;
    view->pos = *pos;
  }
}

struct Unk4f0c80Cam {
  char pad0[0x11c];
  f32 x, y, z;
};
struct Unk4f0c80Sig {
  char pad0[0x50];
  f32 x, y, z;
  char pad1[0x76 - 0x5c];
  u8 b76;
};
extern Unk4f0c80Cam *GameCam;
extern u32 PickupFlickerFrame;
extern const f32 g_unk0085d324;
extern const f32 g_unk0085d328;

extern char *Unk_FindItemByByte19(char key);
extern "C" void NewTerrPlatformsOff(void);
extern "C" void NuMtxSetRotationY(numtx_s *m, i32 a);
extern "C" void NuMtxRotateZ(numtx_s *m, i32 a);
extern "C" void NuMtxRotateX(numtx_s *m, i32 a);
extern "C" void NuMtxTranslate(numtx_s *m, nuvec_s *v);
extern "C" void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);
extern "C" void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
extern "C" void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void FUN_00684ad0(nuvec_s *out, nuvec_s *in, i32 a);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
void FUN_0063e260(void *c, void *b, void *a);
extern "C" nuvec_s ShadNorm;
extern "C" f32 ShadRoofY;
extern nuvec_s g_unk0095fd20;
extern f32 g_unk009ca98c;
extern f32 g_unk00943e94;
extern i16 g_unk009363bc;
extern i16 g_unk009363c0;
extern char **g_unk00965a14;
struct SignalAnimView;
static void Signal_ResetAnim(SignalAnimView *signal);

// FUNCTION: LEGOBATMAN 0x004f0700
static void FUN_004f0700(SIGNAL *s) {
  u8 b;
  s->f3d4 = 1.0f;
  if (NuSpecialExistsFn((nuhspecial_s *)s->special5c) == 0) {
    f32 y;
    f32 d;
    NewTerrPlatformsOff();
    y = GameShadow(0, &s->position, g_unk009ca98c, -1);
    if (y != 2000000.0) {
      s->position.y = y;
      FindAnglesZX(&ShadNorm, &s->ang6a, &s->ang6c);
    }
    if (ShadRoofY != 2000000.0) {
      d = ShadRoofY - s->position.y;
      if (d > 0.0f && d < g_unk00943e94) {
        s->f3d4 = d / g_unk00943e94;
      }
    }
  }
  s->f78 = 0.85f;
  s->f7c = 1.0f;
  FUN_00684ad0(&s->v80, &g_unk0095fd20, s->ang6c);
  NuVecRotateX(&s->v80, &s->v80, s->ang6a);
  NuVecScale(&s->v90, &s->v80, 0.6f);
  NuVecAdd(&s->v90, &s->v90, &s->position);
  s->item8c = Unk_FindItemByByte19(s->b75);
  if (s->item8c == 0) {
    s->item8c = *g_unk00965a14;
  }
  s->b74 = s->item8c[0x18];
  s->b75 = s->item8c[0x19];
  if (s->b74 == 'r') {
    s->s6e = 0x29;
    s->s70 = 0x2a;
    s->s72 = 0x2b;
    s->sae = g_unk009363c0;
  } else {
    s->s6e = 0x26;
    s->s70 = 0x27;
    s->s72 = 0x28;
    s->sae = g_unk009363bc;
  }
  b = *((u8 *)s + 0x77) & 0xbb | 3;
  *((u8 *)s + 0x77) = b;
  if (s->saa & 1) {
    b &= 0xf7;
  } else {
    b |= 8;
  }
  *((u8 *)s + 0x77) = b;
  NuMtxSetRotationY((numtx_s *)s, (u16)s->s68);
  NuMtxRotateZ((numtx_s *)s, s->ang6c);
  NuMtxRotateX((numtx_s *)s, s->ang6a);
  NuMtxTranslate((numtx_s *)s, &s->position);
  FUN_0063e260(&s->position, (char *)s + 0xc0,
               WorldInfo_CurrentlyActive()->rtl_set);
  Signal_ResetAnim((SignalAnimView *)s);
}

struct Unk4f0970Sig {
  char pad0[0x77];
  u8 b0 : 1;
  u8 b1 : 1;
};

// FUNCTION: LEGOBATMAN 0x004f0970
void FUN_004f0970(PickupHolder_s *w, i32 unused, char *data) {
  char *s;
  i32 i;
  if (w == NULL) {
    return;
  }
  s = w->items;
  if (s == NULL) {
    return;
  }
  for (i = 0; i < w->count; i++, s += 0x3d8) {
    FUN_004f0700((SIGNAL *)s);
    if (data != NULL && i < 32) {
      i32 idx = i / 32;
      u32 mask = 1 << (i & 0x1f);
      if (*(u8 *)(data + i) != 0) {
        *(char **)(s + 0x8c) = Unk_FindItemByByte19(*(u8 *)(data + i));
      }
      Signal_SetVisibility((SIGNAL *)s,
                           (*(u32 *)(data + idx * 4 + 0x24) & mask) != 0);
      ((Unk4f0970Sig *)s)->b1 = (*(u32 *)(data + idx * 4 + 0x20) & mask) != 0;
    }
  }
}

struct Unk4f0a70Item {
  char pad0[0x50];
  nuvec_s position;
  char pad5c[0x77 - 0x5c];
  u8 b0 : 1;
  u8 b1 : 1;
  u8 b2 : 4;
  u8 b6 : 1;
  char pad78[0x8c - 0x78];
  char *item;
  char pad90[0xae - 0x90];
  i16 id;
  char padb0[0x3d8 - 0xb0];
};

#define UNK_4F0A70_PLAYER(j) ((Unk4f0a70Object *)g_unk00ab3960[j])

struct Unk4f0a70Object {
  char pad0[0x80];
  nuvec_s position;
  char pad8c[0x1fc - 0x8c];
  u32 flags;
  char pad200[0x257 - 0x200];
  u8 state257;
  char pad258[0x1144 - 0x258];
  char *item;
  char pad1148[0x15b0 - 0x1148];
  i16 id;
};

extern char *g_unk00ab3960[8];
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
char *Unk_FindItemByIds(i32 id);

// FUNCTION: LEGOBATMAN 0x004f0a70
i32 Unk_004f0a70(i16 *type) {
  PickupHolder_s *w = (PickupHolder_s *)WorldInfo_CurrentlyActive();
  Unk4f0a70Item *item = (Unk4f0a70Item *)w->items;
  i32 i;
  i32 j;
  for (i = 0; i < w->count; i++, item++) {
    switch (*type) {
    case 0x194:
      for (j = 0; j < 8; j++) {
        if (UNK_4F0A70_PLAYER(j) != NULL &&
            (UNK_4F0A70_PLAYER(j)->flags & 0x1000) != 0 &&
            UNK_4F0A70_PLAYER(j)->state257 == 0 &&
            (UNK_4F0A70_PLAYER(j)->flags & 0x80) != 0 &&
            NuVecDistSqr(&item->position, &UNK_4F0A70_PLAYER(j)->position,
                         NULL) < 2.25f &&
            item->b1 && item->b0 && item->id == UNK_4F0A70_PLAYER(j)->id) {
          return 1;
        }
      }
    case 0x195:
      for (j = 0; j < 8; j++) {
        if (UNK_4F0A70_PLAYER(j) != NULL &&
            (UNK_4F0A70_PLAYER(j)->flags & 0x1000) != 0 &&
            UNK_4F0A70_PLAYER(j)->state257 == 0 &&
            (UNK_4F0A70_PLAYER(j)->flags & 0x80) != 0 &&
            UNK_4F0A70_PLAYER(j)->item !=
                Unk_FindItemByIds(UNK_4F0A70_PLAYER(j)->id) &&
            NuVecDistSqr(&item->position, &UNK_4F0A70_PLAYER(j)->position,
                         NULL) < 2.25f &&
            item->b1 && item->b0) {
          u16 id = UNK_4F0A70_PLAYER(j)->id;
          if ((u16)item->id == id && item->item == Unk_FindItemByIds((i16)id)) {
            return 1;
          }
        }
      }
      break;
    case 0x193:
      if (item->b1 && item->b0 && item->b6) {
        return 1;
      }
      break;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f0c80
void FUN_004f0c80(Unk4f0c80Sig *s) {
  f32 dx = GameCam->x - s->x;
  f32 dy = GameCam->y - s->y;
  f32 dz = GameCam->z - s->z;
  f32 d = NuFsqrt(dx * dx + dy * dy + dz * dz);
  if (PickupFlickerFrame > 0) {
    if (d > 5.5f) {
      s->b76 = 3;
    } else if (d > 2.75f) {
      s->b76 = 2;
    } else {
      s->b76 = 1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004f0d60
void Signals_EarlyUpdate(void *world_info, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_info;
  for (i32 i = 0; i < world->signal_count; i++)
    world->signals[i].f3d0 = 1.0f;
}

struct MINIANIMPACKET_s;
struct CHARACTERMODEL_s;
void ResetMiniAnimPacket(MINIANIMPACKET_s *packet, i32 animation);
void SetMiniAnimTimeRandom(CHARACTERMODEL_s *model, MINIANIMPACKET_s *packet);
struct SignalCharModelInner {
  char pad0[0x550];
  i32 f550;
};
struct SignalCharModel {
  char pad0[0xc];
  SignalCharModelInner *inner;
  char pad10[0x6c - 0x10];
};
struct SignalCharSys {
  char pad0[0x18];
  SignalCharModel *models;
  i16 *model_ids;
};
extern SignalCharSys *apicharsys;
struct SignalAnimView {
  char pad0[0xae];
  i16 char_index;
};

// FUNCTION: LEGOBATMAN 0x004f0690
static void Signal_ResetAnim(SignalAnimView *signal) {
  SignalCharSys *sys = apicharsys;
  i16 *ids = sys->model_ids;
  SignalCharModel *model = NULL;
  i32 anim = 0x154;
  i32 id = ids[signal->char_index];
  if (id != -1) {
    model = &sys->models[id];
    if (model->inner->f550 == 0)
      anim = 1;
  }
  ResetMiniAnimPacket((MINIANIMPACKET_s *)((char *)signal + 0x3ac), anim);
  SetMiniAnimTimeRandom((CHARACTERMODEL_s *)model,
                        (MINIANIMPACKET_s *)((char *)signal + 0x3ac));
}

extern f32 g_unk00851344;
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

extern "C" f32 FRAMETIME;
extern char *g_unk00ab3960[8];
extern "C" void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" f32 NuVecDot(nuvec_s *a, nuvec_s *b);
extern "C" i32 qrand(void);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
f32 SeekLinearF(f32 current, f32 target, f32 step);
void UpdateMiniAnimPacket(CHARACTERMODEL_s *model,
                          MINIANIMPACKET_s *mini_packet, f32 frame_step,
                          f32 movement_speed, f32 blend_step);

// FUNCTION: LEGOBATMAN 0x004f0db0
void FUN_004f0db0(WORLDINFO_s *world) {
  SIGNAL *s = world->signals;
  i32 i = 0;
  if (world->signal_count > 0) {
    do {
      f32 target;
      s->f78 = (f32)qrand() * 1.5259021893143654e-05 * 0.10000000149011612 +
               0.800000011920929;
      if (NuSpecialExistsFn((nuhspecial_s *)s->special5c) != 0) {
        nuvec_s *dp = NuSpecialGetDrawPos((nuhspecial_s *)s->special5c);
        if (dp != 0) {
          s->position = *dp;
          s->v30 = *dp;
        }
      }
      if (!s->visible || !s->active) {
        s->f7c = 0.0f;
        s->b77_2 = 0;
      } else {
        if (s->b77_2) {
          i32 j = 0;
          do {
            char *p = g_unk00ab3960[j];
            if (p != 0 && (*(u32 *)(p + 0x1fc) & 1) != 0 &&
                (*(u32 *)(p + 0x1fc) & 0x1000) != 0) {
              char *q = s->item8c;
              if (*(u16 *)(p + 0x15b0) == *(u16 *)(q + 0x48) ||
                  *(u16 *)(p + 0x15b0) == *(u16 *)(q + 0x4a)) {
                if (NuVecDistSqr((nuvec_s *)(p + 0x80), &s->v90, 0) <=
                    0.49000006914138794) {
                  nuvec_s off;
                  f32 along, dist, r, lat;
                  NuVecSub(&off, (nuvec_s *)(p + 0x80), &s->position);
                  along = NuVecDot(&off, &s->v80);
                  dist = NuVecMag(&off);
                  r = *(f32 *)(p + 0x1dc) + 0.30000001192092896;
                  lat = dist * dist - along * along;
                  if (lat < r * r) {
                    break;
                  }
                }
              }
            }
            j++;
          } while (j < 8);
          if (j == 8) {
            s->b77_2 = 0;
          }
          target = 0.0f;
        } else {
          target = s->f3d0;
        }
        FUN_004f0c80((Unk4f0c80Sig *)s);
        s->f7c = SeekLinearF(s->f7c, target, FRAMETIME * 3.0);
        if (s->cnt > 0) {
          s->cnt = s->cnt - 1;
        }
        FUN_0063e260(&s->position, (char *)s + 0xc0, world->rtl_set);
        if (s->sae != -1) {
          if (s->b74 == 'b') {
            i16 m = apicharsys->model_ids[g_unk009363bc];
            if (m != -1) {
              UpdateMiniAnimPacket((CHARACTERMODEL_s *)&apicharsys->models[m],
                                   (MINIANIMPACKET_s *)((char *)s + 0x3ac),
                                   FRAMETIME * 30.0, 1.0f, FRAMETIME);
            }
          } else if (s->b74 == 'r') {
            i16 m = apicharsys->model_ids[g_unk009363c0];
            if (m != -1) {
              UpdateMiniAnimPacket((CHARACTERMODEL_s *)&apicharsys->models[m],
                                   (MINIANIMPACKET_s *)((char *)s + 0x3ac),
                                   FRAMETIME * 30.0, 1.0f, FRAMETIME);
            }
          }
        }
      }
      i++;
      s++;
    } while (i < world->signal_count);
  }
}
struct Unk4f11a0World {
  char pad0[0x51d4];
  char *signals;
  i32 signal_count;
};
struct Unk4f11a0Item {
  u8 pad0[0x48];
  u16 id48; // 0x48
  u16 id4a; // 0x4a
};
struct Unk4f11a0Object {
  u8 pad0[0x15b0];
  i16 character_id; // 0x15b0
};

// FUNCTION: LEGOBATMAN 0x004f11a0
char *FUN_004f11a0(char *w, nuvec_s *position, char *object, f32 *distance,
                   i32 flag) {
  SIGNAL *nearest = NULL;
  f32 nearest_distance;
  SIGNAL *signal;
  i32 index;
  signal = (SIGNAL *)((Unk4f11a0World *)w)->signals;
  nearest_distance = g_unk00851344;
  for (index = 0; index < ((Unk4f11a0World *)w)->signal_count;
       ++index, ++signal) {
    f32 signal_distance;
    if (object != NULL) {
      if (!signal->visible || !signal->active || signal->b77_2 ||
          (flag != 0 && (((Unk4f11a0Item *)signal->item8c)->id48 !=
                             (u16)((Unk4f11a0Object *)object)->character_id ||
                         ((Unk4f11a0Item *)signal->item8c)->id4a !=
                             (u16)((Unk4f11a0Object *)object)->character_id))) {
        continue;
      }
      signal_distance = NuVecDistSqr(position, &signal->v90, NULL);
    } else {
      signal_distance = NuVecDistSqr(position, &signal->position, NULL);
    }
    if (signal_distance < nearest_distance) {
      nearest_distance = signal_distance;
      nearest = signal;
    }
  }
  if (distance != NULL) {
    *distance = nearest_distance;
  }
  return (char *)nearest;
}

// FUNCTION: LEGOBATMAN 0x004f12c0
char *FindPickupByName(PickupHolder_s *w, char *name) {
  char *item = w->items;
  for (i32 i = 0; i < w->count; i++) {
    if (NuStrICmp(item + 0x40, name) == 0)
      return item;
    item += 0x3d8;
  }
  return NULL;
}

struct Unk4f1550Mtx {
  f32 m[16];
};
extern "C" void NuMtxSetScale(numtx_s *m, nuvec_s *s);
extern "C" void NuMtxMulR(numtx_s *m, numtx_s *m0, numtx_s *m1);
int NuSpecialDrawAtAlpha(nuhspecial_s *sp, numtx_s *mtx, f32 alpha);
extern f32 g_unk00a96020;
extern WORLDINFO_s *g_unk00960894;

// Draws the two rotating marker specials (level objects 200 and 201) at pos.
// pos arrives in edi (register convention), scale and alpha on the stack.
// FUNCTION: LEGOBATMAN 0x004f1330
static void FUN_004f1330(nuvec_s *pos, f32 scale, f32 alpha) {
  WORLDINFO_s *w = WorldInfo_CurrentlyActive();
  Unk4f1550Mtx mtx;
  numtx_s *m = (numtx_s *)&mtx;
  nuvec_s s;
  if (pos == NULL)
    return;
  s.x = s.y = s.z = scale;
  if (w->lev_objs[200].active != 0) {
    NuMtxSetScale(m, &s);
    NuMtxRotateZInline(
        mtx.m, -(u16)(i32)(NuFmod(g_unk00a96020, 15.0f) / 15.0 * 65536.0));
    NuMtxMulR(m, m, (numtx_s *)((char *)GameCam + 0xb8));
    NuMtxTranslate(m, pos);
    NuSpecialDrawAtAlpha(&g_unk00960894->lev_objs[200].special, m, alpha);
  }
  if (w->lev_objs[201].active != 0) {
    NuMtxSetScale(m, &s);
    NuMtxRotateZInline(
        mtx.m, (u16)(i32)(NuFmod(g_unk00a96020, 15.0f) / 15.0 * 65536.0));
    NuMtxMulR(m, m, (numtx_s *)((char *)GameCam + 0xb8));
    NuMtxTranslate(m, pos);
    NuSpecialDrawAtAlpha(&g_unk00960894->lev_objs[201].special, m, alpha);
  }
}

struct Unk4f1550Anim {
  f32 first;
  u32 rest[0x44 / 4];
};
struct MINIANIMPACKET_s;
// GLOBAL: LEGOBATMAN 0x00acb81c
extern char *CDataList;
// GLOBAL: LEGOBATMAN 0x009363d4
extern i16 g_unk009363d4;
// GLOBAL: LEGOBATMAN 0x009364e4
extern u16 g_unk009364e4;
// GLOBAL: LEGOBATMAN 0x009364e8
extern i16 g_unk009364e8;
// GLOBAL: LEGOBATMAN 0x00a96020
extern f32 g_unk00a96020;
// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *g_unk00960894;
extern "C" void NuMtxPreScale(numtx_s *m, nuvec_s *s);
void AnimPacket_MiniToFull(MINIANIMPACKET_s *mini, Unk4f1550Anim *packet);
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
i32 FUN_00401c58(char *model, void *animation, numtx_s *matrix,
                 numtx_s *secondary, numtx_s *reflection, Unk4f1550Mtx *aux,
                 char *object, u32 flags, void *character_data);

// FUNCTION: LEGOBATMAN 0x004f1550
static void FUN_004f1550(SIGNAL *s, f32 scale) {
  i32 special;
  u32 flags = 0;
  special = -1;
  Unk4f1550Anim anim = {0.0f};
  Unk4f1550Mtx m;
  char *model = NULL;
  char *cd = NULL;
  char *model2 = NULL;
  Unk4f1550Mtx mtxs[20] = {};
  nuvec_s pos;
  nuvec_s sv;
  f32 h;
  if (s->item8c == NULL) {
    return;
  }
  if (s->b74 == 'b') {
    i16 a = g_unk009363bc;
    u16 t;
    if (a != -1 && (i16)(t = apicharsys->model_ids[a]) != -1) {
      cd = CDataList + a * 0x48;
      h = *(f32 *)(cd + 0x38) - *(f32 *)(cd + 0x34);
      model = (char *)apicharsys->models + (i16)t * 0x6c;
    } else {
      a = g_unk009364e8;
      if (a != -1 && (i16)(t = apicharsys->model_ids[a]) != -1) {
        cd = CDataList + a * 0x48;
        h = *(f32 *)(cd + 0x38) - *(f32 *)(cd + 0x34);
        model = (char *)apicharsys->models + (i16)t * 0x6c;
      }
    }
    if (*(u8 *)(s->item8c + 0x14) & 2) {
      u16 u = apicharsys->model_ids[g_unk009363d4];
      if ((i16)u != -1) {
        model2 = (char *)apicharsys->models + (i16)u * 0x6c;
      }
    }
    u8 kind = *(u8 *)(s->item8c + 0x4c);
    if (kind == 3) {
      special = 0x48;
    } else if (kind == 4) {
      special = 0x49;
    }
  } else if (s->b74 == 'r') {
    u16 a = g_unk009363c0;
    u16 t;
    if (a != 0xffff && (i16)(t = apicharsys->model_ids[(i16)a]) != -1) {
      cd = CDataList + g_unk009363bc * 0x48;
      h = *(f32 *)(CDataList + (i16)a * 0x48 + 0x38) -
          *(f32 *)(CDataList + (i16)a * 0x48 + 0x34);
      model = (char *)apicharsys->models + (i16)t * 0x6c;
      if (*(u8 *)(s->item8c + 0x4c) == 9) {
        special = 0x4a;
      }
    } else {
      a = g_unk009364e4;
      if (a == 0xffff) {
        return;
      }
      t = apicharsys->model_ids[(i16)a];
      if ((i16)t == -1) {
        return;
      }
      cd = CDataList + (i16)a * 0x48;
      h = *(f32 *)(cd + 0x38) - *(f32 *)(cd + 0x34);
      model = (char *)apicharsys->models + (i16)t * 0x6c;
      if (*(u8 *)(s->item8c + 0x4c) == 9) {
        special = 0x4b;
      }
    }
  } else {
    return;
  }
  if (model == NULL) {
    return;
  }
  pos = s->v90;
  pos.y = pos.y - h * 0.5;
  NuMtxSetRotationY((numtx_s *)&m,
                    (u16)(i32)(NuFmod(g_unk00a96020, 5.0f) / 5.0 * 65536.0));
  NuMtxTranslate((numtx_s *)&m, &pos);
  sv.x = sv.y = sv.z = scale;
  NuMtxPreScale((numtx_s *)&m, &sv);
  AnimPacket_MiniToFull((MINIANIMPACKET_s *)((char *)s + 0x3ac), &anim);
  switch (*(i8 *)((char *)s + 0x76)) {
  case 1:
  case 4:
    flags = *(u32 *)(s->item8c + 0x34);
    break;
  case 2:
    flags = *(u32 *)(s->item8c + 0x38);
    break;
  case 3:
    flags = *(u32 *)(s->item8c + 0x3c);
    break;
  }
  FUN_00401c58(model, &anim, (numtx_s *)&m, NULL, NULL, mtxs, NULL, flags,
               NULL);
  if (model2 != NULL) {
    FUN_00401c58(model2, &anim, (numtx_s *)&m, NULL, NULL, mtxs, NULL,
                 0xffffffff, NULL);
  }
  {
    u8 kb = *(u8 *)(*(char **)(cd + 0x24) + 0x208);
    if (kb == 0xff) {
      return;
    }
    i32 k = (i8)kb;
    if (k == -1 || *(i32 *)(model + 0x14 + k * 4) == 0) {
      return;
    }
    m = mtxs[k];
    if (special != -1) {
      if (g_unk00960894->lev_objs[special].active != 0) {
        NuSpecialDrawAt(&g_unk00960894->lev_objs[special].special,
                        (numtx_s *)&m);
      }
    }
  }
}

struct Unk4f1a00Blowup {
  u8 pad0[0x40];
  nuvec_s pos;
  u8 pad4c[0xa0 - 0x4c];
  u32 flags;
};
void FUN_0063de30(void *a, f32 b);
int NuSpecialGetVisibilityFn(nuhspecial_s *sp);

// FUNCTION: LEGOBATMAN 0x004f1a00
static void Signals_Draw(void *world, void *unused, f32 dt) {
  WORLDINFO_s *w = (WORLDINFO_s *)world;
  SIGNAL *s = (SIGNAL *)((PickupHolder_s *)world)->items;
  i32 i;
  Unk4f1550Mtx mtx, mtx2;
  for (i = 0; i < ((PickupHolder_s *)world)->count; i++, s++) {
    FUN_0063de30((char *)s + 0xc0, 1.0f);
    nuhspecial_s *special = (nuhspecial_s *)s->special5c;
    if ((NuSpecialExistsFn(special) && !NuSpecialGetVisibilityFn(special)) ||
        !s->visible) {
      if (!s->has_platform) {
        if (s->blowups[0] == NULL) {
          FUN_004f1330(&s->v9c, 1.0f, 1.0f);
        } else {
          s->has_platform = 1;
          for (i32 j = 0; j < 4; j++) {
            Unk4f1a00Blowup *b = (Unk4f1a00Blowup *)s->blowups[j];
            if (b == NULL) {
              break;
            }
            if (b->flags & 0x4000) {
              FUN_004f1330(&b->pos, 1.0f, 1.0f);
              s->has_platform = 0;
            }
          }
        }
      }
    } else {
      mtx = *(Unk4f1550Mtx *)s;
      if (w->lev_objs[37].active != 0) {
        s->b77_6 =
            NuSpecialDrawAt(&w->lev_objs[37].special, (numtx_s *)&mtx) != 0;
      }
      if (s->active) {
        if (s->b77_6) {
          if (w->lev_objs[(i16)s->s70].active != 0) {
            NuSpecialDrawAt(&w->lev_objs[(i16)s->s70].special, (numtx_s *)&mtx);
          }
        }
        if (w->lev_objs[(i16)s->s72].active != 0) {
          f32 size = s->f78;
          f32 alpha = 1.0f;
          nuvec_s diff;
          NuVecSub(&diff, (nuvec_s *)((char *)GameCam + 0x11c), &s->position);
          f32 dot = NuVecDot(&diff, &s->v80);
          f32 mag = NuVecMag(&diff);
          f32 d = mag * mag - dot * dot;
          if (d < 2.25f) {
            f32 t;
            if (d <= 0.5625f) {
              t = 0.0f;
            } else {
              d = NuFsqrt(d);
              t = (d - 0.75) / 0.75;
            }
            if (dot < 0.0f || dot > 2.0f) {
              if (dot >= 0.0f) {
                d = dot - 2.0;
              } else {
                d = -dot;
              }
              if (d < 0.75f) {
                t += (1.0f - t) * (d / 0.75);
              } else {
                t = 1.0f;
              }
            }
            size *= t;
            alpha = t;
          }
          size *= s->f7c;
          alpha *= s->f7c;
          if (size > 0.0f) {
            mtx2 = mtx;
            f32 ys = s->f3d4;
            if (ys != 1.0f) {
              nuvec_s sv;
              sv.x = sv.z = 1.0f;
              sv.y = s->f3d4;
              NuMtxPreScale((numtx_s *)&mtx2, &sv);
            }
            NuSpecialDrawAtAlpha(&w->lev_objs[(i16)s->s72].special,
                                 (numtx_s *)&mtx2, size);
          }
          if (alpha > 0.0f && s->cnt == 0) {
            FUN_004f1550(s, NuSinApprox((i32)(alpha * 16384.0)));
          }
        }
      } else if (s->b77_6) {
        if (w->lev_objs[(i16)s->s6e].active != 0) {
          NuSpecialDrawAt(&w->lev_objs[(i16)s->s6e].special, (numtx_s *)&mtx);
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004f1f10
i32 Signals_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_signals;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f1f30
void Signals_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_info,
                       void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_info;
  for (i32 i = 0; i < world->signal_count; i++) {
    if (NuStrLen(world->signals[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->signals[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x004f1fb0
char *Signal_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((SIGNAL *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x004f1fd0
i32 Signal_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
  SIGNAL *signal = (SIGNAL *)gizmo->object;
  if (signal->visible && signal->active)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f1ff0
char *Signal_GetOutputName(GIZMO *gizmo, i32 output) { return "Active"; }

// FUNCTION: LEGOBATMAN 0x004f2000
i32 Signal_GetNumOutputs(GIZMO *gizmo) { return 1; }

// FUNCTION: LEGOBATMAN 0x004f2010
void *Signals_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(SIGNALPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x004f2030
void Signals_ClearProgress(void *world, void *progress_data) {
  SIGNALPROGRESS *progress = (SIGNALPROGRESS *)progress_data;
  if (progress != NULL) {
    memset(progress->suit_letters, 0, sizeof(progress->suit_letters));
    progress->active_mask = 0xffffffff;
    progress->visible_mask = 0xffffffff;
  }
}

void Signals_LateUpdate(void *world, void *unused, f32 dt);
static void Signals_Draw(void *world, void *unused, f32 dt);
void Signals_StoreProgress(void *world, void *unused, void *progress);
void Signals_Reset(void *world, void *unused, void *progress);
i32 Signals_Load(void *world, void *unused);

struct SignalWorldView {
  char pad0[0x51d4];
  char *signals;
  i32 signal_count;
};

struct Unk4f2070Signal {
  char pad0[0x77];
  u8 f77;
  char pad78[0x8c - 0x78];
  char *p8c;
  char pad90[0x3d8 - 0x90];
};
struct Unk4f2070Progress {
  char state[0x20];
  i32 m20[1];
  i32 m24[1];
};

// FUNCTION: LEGOBATMAN 0x004f2070
void Signals_StoreProgress(void *world, void *unused, void *progress) {
  SignalWorldView *w = (SignalWorldView *)world;
  Unk4f2070Progress *p = (Unk4f2070Progress *)progress;
  if (p == NULL)
    return;
  memset(p->state, 0, sizeof(p->state));
  p->m20[0] = -1;
  p->m24[0] = -1;
  if (w == NULL || w->signals == NULL)
    return;
  Unk4f2070Signal *s = (Unk4f2070Signal *)w->signals;
  for (i32 i = 0; i < w->signal_count && i < 32; i++, s++) {
    i32 word = i / 32;
    i32 bit = 1 << (i & 0x1f);
    p->state[i] = ((Unk4f2070Signal *)w->signals)[i].p8c[0x19];
    if ((s->f77 & 1) == 0)
      p->m24[word] &= ~bit;
    if ((s->f77 & 2) == 0)
      p->m20[word] &= ~bit;
  }
}

// FUNCTION: LEGOBATMAN 0x004f2170
ADDGIZMOTYPE *Signals_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00943f64
  static char *name = "Signal";
  // GLOBAL: LEGOBATMAN 0x009ccdb8
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(SIGNALPROGRESS);
  addtype.fns.get_max_gizmos_fn = Signals_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = Signals_AddGizmos;
  addtype.fns.early_update_fn = Signals_EarlyUpdate;
  addtype.fns.late_update_fn = Signals_LateUpdate;
  addtype.fns.draw_fn = Signals_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = Signal_GetGizmoName;
  addtype.fns.get_output_fn = Signal_GetOutput;
  addtype.fns.get_output_name_fn = Signal_GetOutputName;
  addtype.fns.get_num_outputs_fn = Signal_GetNumOutputs;
  addtype.fns.activate_fn = Signal_Activate;
  addtype.fns.activate_rev_fn = Signal_ActivateRev;
  addtype.fns.set_visibility_fn = Signal_SetGizmoVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = Signal_GetPos;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = Signals_AllocateProgressData;
  addtype.fns.clear_progress_fn = Signals_ClearProgress;
  addtype.fns.store_progress_fn = Signals_StoreProgress;
  addtype.fns.reset_fn = Signals_Reset;
  addtype.fns.reserve_buffer_space_fn = Signals_ReserveBufferSpace;
  addtype.fns.load_fn = Signals_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  return &addtype;
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_004f0000(f32 *v, i32 i) {
  NuMtxRotateZInline(v + 16, i);
}

struct PlayerCheckInfo {
  char pad0[0x48];
  u16 id_a;
  u16 id_b;
};

struct PlayerCheckA {
  char pad0[0x1fc];
  u32 flags;
  char pad1[0x1144 - 0x200];
  void *target;
  char pad2[0x15b0 - 0x1148];
  u16 id;
};

struct PlayerCheckB {
  char pad0[0x7c];
  f32 value;
  char pad1[0x8c - 0x80];
  PlayerCheckInfo *info;
};

// FUNCTION: LEGOBATMAN 0x004f22e0
static i32 PlayerTargetCheck(PlayerCheckA *a, PlayerCheckB *b) {
  void *target;
  PlayerCheckInfo *info;
  if ((a->flags & 0x80) == 0) {
    return 0;
  }
  target = a->target;
  if (target == NULL) {
    return 0;
  }
  info = b->info;
  if (a->id != info->id_a && a->id != info->id_b) {
    return 0;
  }
  if (target == info) {
    return 0;
  }
  if (b->value < 0.25f) {
    return 0;
  }
  return 1;
}

struct ANIMPACKET_s;
extern "C" f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target,
                            i32 source);
extern "C" f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
extern "C" f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                            f32 end_frame, i32 subtract_blend_out);
struct NetCharView;
i32 NetCharMatches(NetCharView *p, i32 v);
void Unk005cf920(char *obj);
struct nupad_s;
void NewRumble(nupad_s *pad, float strength, i32);
void NewBuzz(nupad_s *pad, float duration, i32);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

struct SignalSuit {
  u8 pad0[0x44];
  u32 character_flags; // 0x44
  u8 pad48[0x50 - 0x48];
};
struct SignalSuitTable {
  SignalSuit *items;
  i32 count;
};
struct SignalMoveModel {
  u8 pad0[0xc];
  void **animations; // 0x0c
};
struct SignalContextInfo {
  u8 pad0[8];
  u64 flags; // 0x08
};
struct SignalPad {
  nupad_s *nupad;
};
struct SignalObject {
  u8 pad0[0x50];
  SignalMoveModel *model; // 0x50
  u8 pad54[0x80 - 0x54];
  nuvec_s position; // 0x80
  u8 pad8c[0x1fc - 0x8c];
  u32 flags1fc; // 0x1fc
  u8 pad200[0x246 - 0x200];
  u16 h246; // 0x246
  u8 pad248[0x24d - 0x248];
  u8 f24d; // 0x24d
  u8 pad24e[0x48c - 0x24e];
  u32 capabilities; // 0x48c
  u8 pad490[0x98c - 0x490];
  f32 context_timer; // 0x98c
  u8 pad990[0x998 - 0x990];
  f32 context_duration; // 0x998
  u8 pad99c[0x9bc - 0x99c];
  SIGNAL *signal; // 0x9bc
  u8 pad9c0[0x9c4 - 0x9c0];
  SIGNAL *f9c4; // 0x9c4
  u8 pad9c8[0x9ca - 0x9c8];
  u16 h9ca; // 0x9ca
  u8 pad9cc[0x9d0 - 0x9cc];
  i16 context_animation; // 0x9d0
  u8 pad9d2[0x9db - 0x9d2];
  signed char context; // 0x9db
  u8 pad9dc[0x9e4 - 0x9dc];
  u32 context_flags; // 0x9e4
  u8 pad9e8[0x112c - 0x9e8];
  SignalPad *pad; // 0x112c
  u8 pad1130[0x1144 - 0x1130];
  SignalSuit *suit; // 0x1144
  u8 pad1148[0x15b0 - 0x1148];
  i16 character_id; // 0x15b0
  u8 pad15b2[0x15b8 - 0x15b2];
  i16 platform_id; // 0x15b8
};

// GLOBAL: LEGOBATMAN 0x00aca450
extern u32 g_unk00aca450;
// GLOBAL: LEGOBATMAN 0x0094176c
extern SignalContextInfo *CInfo;

// FUNCTION: LEGOBATMAN 0x004f2340
void Signal_MoveCode(char *world, SignalObject *object) {
  if (object->context == 0x4c) {
    f32 *animation_time = 0;
    if (object->model->animations[object->context_animation] == 0 ||
        (animation_time = AnimPlaying((ANIMPACKET_s *)((char *)object + 8),
                                      object->context_animation, 1, 0)) != 0) {
      i32 exchange = 0;
      object->signal->cnt = 2;
      f32 elapsed = object->context_timer + FRAMETIME;
      object->context_timer = elapsed;
      if (elapsed >= object->context_duration) {
        object->context = -1;
        if ((object->context_flags & 0x40) == 0) {
          exchange = 1;
        }
        Unk005cf920((char *)object);
      } else if ((object->context_flags & 0x40) == 0 && animation_time != 0) {
        f32 frame = AnimListFrame((CHARACTERMODEL_s *)object->model,
                                  object->context_animation, 0);
        if (frame >= 1.0f && *animation_time >= frame) {
          exchange = 1;
        }
      }
      if (exchange != 0) {
        object->signal->b77_2 = 1;
        object->context_flags |= 0x40;
        object->capabilities &= ~object->suit->character_flags;
        SIGNAL *signal = object->signal;
        SignalSuit *old_suit = object->suit;
        object->suit = (SignalSuit *)signal->item8c;
        signal->item8c = (char *)old_suit;
        object->capabilities |= object->suit->character_flags;
        for (i32 i = 0; i < ((SignalSuitTable *)g_unk00965a14)->count; i++) {
          if (object->suit == &((SignalSuitTable *)g_unk00965a14)->items[i]) {
            g_unk00aca450 |= 1 << i;
            break;
          }
        }
        Signal_ResetAnim((SignalAnimView *)object->signal);
        NewBuzz(object->pad->nupad, 0.1f, 0);
        NewRumble(object->pad->nupad, 0.4f, 0);
      }
      if ((object->context_flags & 0x40) == 0) {
        NewRumble(object->pad->nupad,
                  (f32)(qrand() * (f64)(1.0f / 65535.0f) * (f64)0.4f), 0);
      }
    }
  }
  f32 distance;
  SIGNAL *signal = (SIGNAL *)FUN_004f11a0(world, &object->position,
                                          (char *)object, &distance, 0);
  if (signal != 0 && distance <= 0.49000006914138794) {
    if (PlayerTargetCheck((PlayerCheckA *)object, (PlayerCheckB *)signal) ==
        0) {
      distance =
          0.12250001728534698 > distance
              ? 0.0f
              : (f32)((distance - 0.12250001728534698) / 0.36750005185604095);
      if (distance < signal->f3d0) {
        signal->f3d0 = distance;
      }
    } else if (object->flags1fc & 0x80) {
      if (!NetCharMatches((NetCharView *)object, 0x4c) ||
          object->f9c4 != signal) {
        if (!(distance < 0.1224999949336052) &&
            !(object->f24d != 0 &&
              object->platform_id == signal->platform_id)) {
          return;
        }
        if (object->f24d != 0 && object->platform_id != signal->platform_id) {
          return;
        }
        if (object->context == 0x4c || object->context == 0x1f ||
            object->context == 0x2b || object->context == 0x4b ||
            (CInfo[object->context].flags & 0x800) != 0) {
          return;
        }
      }
      object->context_timer = 0.0f;
      object->context = 0x4c;
      object->signal = signal;
      object->context_animation = 0x96;
      object->context_duration =
          AnimDuration(object->character_id, 0x96, 0.0f, 0.0f, 1);
      if (object->context_duration <= 0.0f) {
        object->context_duration = 1.0f;
      }
      object->context_flags &= ~0x40;
      object->h9ca = object->h246;
      GameAudio_PlaySfx(0x79, &object->position, 0, 0);
    }
  }
}

// Stands in for the unmatched callers (Move_JEDI and 0x004dabe0).
void Unk_StandIn_004f2340(char *world, SignalObject *object) {
  Signal_MoveCode(world, object);
}

struct Unk004f2810Target {
  char pad0[0x90];
  f32 x;
  f32 y;
  f32 z;
};
struct Unk004f2810 {
  char pad0[0x80];
  f32 px;
  f32 py;
  f32 pz;
  char pad1[0x9bc - 0x8c];
  Unk004f2810Target *target;
  char pad2[0x1440 - 0x9c0];
  f32 vx;
  f32 vy;
  f32 vz;
};

// FUNCTION: LEGOBATMAN 0x004f2810
i32 FUN_004f2810(Unk004f2810 *p) {
  Unk004f2810Target *t = p->target;
  p->vx = (t->x - p->px) * 5.0;
  p->vy = (t->y - p->py) * 5.0;
  p->vz = (t->z - p->pz) * 5.0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004f2880
f32 FUN_004f2880(f32 x) {
  x = fabsf(x);
  return x;
}

// FUNCTION: LEGOBATMAN 0x004f28a0
f32 FUN_004f28a0(f32 x) {
  x = fabsf(x);
  return x;
}
