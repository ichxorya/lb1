// gameapi/unk_00629750.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gizmo_unk.h"

// FUNCTION: LEGOBATMAN 0x00629750
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006297f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00629750(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// The rest of this TU is the Mac's SecurityDoor file (SecurityDoors_Load ..
// SecurityDoors_RegisterGizmo 0x62bd30); callbacks named by their
// RegisterGizmo slot.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct SECURITYDOOR_s {
  u8 pad0[0x140];
  char name[0x10];  // 0x140
  nuvec_s position; // 0x150
  u8 pad15c[0x160 - 0x15c];
  i16 plats[5];    // 0x160, -1 = none
  i16 s16a;        // 0x16a
  u16 active : 1;  // 0x16c
  u16 visible : 1; // 0x16c bit 1
  u16 open : 1;    // 0x16c bit 2
  u16 b3 : 1;
  u16 b4 : 1;
  u16 b5 : 1;
  u16 b6 : 1;
  u16 b7 : 1; // 0x16c bit 7, cleared every frame
  u16 b8 : 1; // 0x16c bit 8, cleared every frame
  u16 state;  // 0x16e, 8 = fully open
  u8 pad170[0x1ba - 0x170];
  char type; // 0x1ba
  u8 pad1bb[0x1c4 - 0x1bb];
  u32 special1c4[3]; // 0x1c4, nuhspecial_s
} SECURITYDOOR;

typedef struct SECURITYDOORSYS_s {
  SECURITYDOOR *doors; // 0x00
  i32 count;           // 0x04
} SECURITYDOORSYS;

typedef struct SECURITYDOORPROGRESS_s {
  u32 visible[1]; // 0x00
  u32 active[1];  // 0x04
  u32 open[1];    // 0x08
} SECURITYDOORPROGRESS;

// GLOBAL: LEGOBATMAN 0x00964b08
extern char *SecurityDoor_OutputName;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
extern "C" void PlatOnOff(i32 index, i32 enabled);

typedef struct SECURITYDOORTYPE_s {
  char *name;
  u8 pad4[0x8c - 4];
} SECURITYDOORTYPE;

// GLOBAL: LEGOBATMAN 0x00acd774
static SECURITYDOORTYPE *SecurityDoorTypes = 0;

extern i32 g_unk00964b04;

// FUNCTION: LEGOBATMAN 0x00629810
void SecurityDoorType_SetTable(SECURITYDOORTYPE *types) {
  SecurityDoorTypes = types;
  g_unk00964b04 = -1;
  if (types != 0) {
    i32 i = 0;
    if (types->name != 0) {
      do {
        if (types[i].pad4[0x44 - 4] & 2) {
          g_unk00964b04 = i;
          return;
        }
        i++;
      } while (types[i].name != 0);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00629850
i32 SecurityDoor_FindTypeIX(char *name) {
  SECURITYDOORTYPE *t = SecurityDoorTypes;
  if (t != 0) {
    i32 i = 0;
    if (t->name != 0) {
      do {
        if (NuStrICmp(name, t->name) == 0)
          return i;
        t++;
        i++;
      } while (t->name != 0);
    }
  }
  return -1;
}

extern "C" i32 NewPlatPickupInst(void *object, i32 type);

struct PosRotView {
  char pad0[0x150];
  f32 pos[3];
  char pad15c[0x16a - 0x15c];
  i16 rot;
  char pad16c[0x1c4 - 0x16c];
  u32 special[3];
};
struct DrawMtxView {
  char pad0[0x20];
  f32 f20;
  char pad24[4];
  f32 f28;
  char pad2c[4];
  f32 pos[3];
};
int NuSpecialExistsFn(void *sp);
DrawMtxView *NuSpecialGetDrawMtx(void *sp);

// FUNCTION: LEGOBATMAN 0x006298a0
char *SecurityDoor_GetTypeName(u32 ix) {
  SECURITYDOORTYPE *t = SecurityDoorTypes;
  for (u32 i = 0; t->name != 0; i++, t++) {
    if (i == ix)
      return t->name;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006298d0
static void SecurityDoor_GetCurrentPosAndYRot(PosRotView *o, f32 *pos,
                                              i16 *rot) {
  *(nuvec_s *)pos = *(nuvec_s *)o->pos;
  *rot = o->rot;
  if (NuSpecialExistsFn(o->special)) {
    DrawMtxView *m = NuSpecialGetDrawMtx(o->special);
    *rot = (i16)NuAtan2D(m->f20, m->f28);
    *(nuvec_s *)pos = *(nuvec_s *)m->pos;
  }
}

void EvalAnim(void *special, f32 frame, void *matrix, i32 flags);

struct Unk629950Type {
  char *name; // 0x00
  char pad4[6 - 4];
  i16 anim0;     // 0x06
  u16 pad8;      // 0x08
  i16 anim1;     // 0x0a
  u16 pad0c;     // 0x0c
  i16 anim2;     // 0x0e
  u16 pad10;     // 0x10
  i16 anim3;     // 0x12
  u16 pad14;     // 0x14
  i16 anim4;     // 0x16
  char pad18[4]; // 0x18
  f32 a[3];      // 0x1c
  f32 b[3];      // 0x28
  char pad34[0x48 - 0x34];
  char *sfx_name[2]; // 0x48
  char pad50[0x52 - 0x50];
  i16 anim5; // 0x52
  char pad54[0x70 - 0x54];
  f32 f70;    // 0x70
  f32 f74;    // 0x74
  f32 f78;    // 0x78
  f32 f7c;    // 0x7c
  i16 sfx[2]; // 0x80
  f32 f84;    // 0x84
  f32 f88;    // 0x88
};
struct Unk629950World {
  char pad0[0x2b04];
  char *anims; // 0x2b04, 0x10 bytes each
};

#define DT (((Unk629950Type *)SecurityDoorTypes)[door->type])

// FUNCTION: LEGOBATMAN 0x00629950
static void FUN_00629950(SECURITYDOOR *door, Unk629950World *world, f32 frame_a,
                         f32 frame_b) {
  nuvec_s pos;
  nuvec_s v = {0.0f, 0.0f, 0.0f};
  i16 rot;
  char *m = (char *)door;
  SecurityDoor_GetCurrentPosAndYRot((PosRotView *)door, &pos.x, &rot);
  if (DT.anim0 != -1) {
    NuMtxSetTranslation((numtx_s *)m, &v);
    NuMtxRotateY((numtx_s *)m, (u16)rot);
    NuMtxTranslate((numtx_s *)m, &pos);
  }
  {
    i16 a = DT.anim3;
    if (a != -1) {
      EvalAnim(world->anims + (a << 4), frame_b, m + 0xc0, 0);
      v.x = DT.b[0];
      v.y = DT.b[1];
      v.z = DT.b[2];
      NuMtxTranslate((numtx_s *)(m + 0xc0), &v);
      NuMtxRotateY((numtx_s *)(m + 0xc0), (u16)rot);
      NuMtxTranslate((numtx_s *)(m + 0xc0), &pos);
    }
  }
  {
    i16 a = DT.anim4;
    if (a != -1) {
      EvalAnim(world->anims + (a << 4), frame_b, m + 0x100, 0);
      v.x = -DT.b[0];
      v.y = DT.b[1];
      v.z = DT.b[2];
      NuMtxTranslate((numtx_s *)(m + 0x100), &v);
      NuMtxRotateY((numtx_s *)(m + 0x100), (u16)rot);
      NuMtxTranslate((numtx_s *)(m + 0x100), &pos);
    }
  }
  {
    i16 a = DT.anim1;
    if (a != -1) {
      EvalAnim(world->anims + (a << 4), frame_a, m + 0x40, 0);
      if (DT.anim3 != -1) {
        v.x = DT.a[0] - DT.b[0];
        v.y = DT.a[1] - DT.b[0];
        v.z = DT.a[2] - DT.b[0];
        NuMtxTranslate((numtx_s *)(m + 0x40), &v);
        NuMtxMul((numtx_s *)(m + 0x40), (numtx_s *)(m + 0x40),
                 (numtx_s *)(m + 0xc0));
      } else {
        v.x = DT.a[0];
        v.y = DT.a[1];
        v.z = DT.a[2];
        NuMtxTranslate((numtx_s *)(m + 0x40), &v);
        NuMtxRotateY((numtx_s *)(m + 0x40), (u16)rot);
        NuMtxTranslate((numtx_s *)(m + 0x40), &pos);
      }
    }
  }
  {
    i16 a = DT.anim2;
    if (a != -1) {
      EvalAnim(world->anims + (a << 4), frame_a, m + 0x80, 0);
      if (DT.anim4 != -1) {
        v.x = -DT.a[0] - -DT.b[0];
        v.y = DT.a[1] - DT.b[1];
        v.z = DT.a[2] - DT.b[2];
        NuMtxTranslate((numtx_s *)(m + 0x80), &v);
        NuMtxMul((numtx_s *)(m + 0x80), (numtx_s *)(m + 0x80),
                 (numtx_s *)(m + 0x100));
      } else {
        v.x = -DT.a[0];
        v.y = DT.a[1];
        v.z = DT.a[2];
        NuMtxTranslate((numtx_s *)(m + 0x80), &v);
        NuMtxRotateY((numtx_s *)(m + 0x80), (u16)rot);
        NuMtxTranslate((numtx_s *)(m + 0x80), &pos);
      }
    }
  }
}
#undef DT

// FUNCTION: LEGOBATMAN 0x00629e10
void SecurityDoor_CreatePlats(SECURITYDOOR *door) {
  i32 i = 0;
  char *obj = (char *)door;
  i16 *plat = door->plats;
  do {
    struct E {
      u16 v;
      u16 p;
    };
    struct T {
      char pad[8];
      E e[1];
      char pad2[0x8c - 12];
    };
    u16 t;
    T *types;
    *plat = -1;
    types = (T *)SecurityDoorTypes;
    t = types[door->type].e[i].v;
    if (t != 0xffff)
      *plat = NewPlatPickupInst(obj, (i16)t);
    i++;
    plat++;
    obj += 0x40;
  } while (i < 5);
}

// FUNCTION: LEGOBATMAN 0x00629e70
static __declspec(noinline) void SecurityDoor_PlatsOnOff(SECURITYDOOR *door,
                                                         i32 on) {
  i16 *plat = door->plats;
  i32 n = 5;
  do {
    if (*plat != -1)
      PlatOnOff(*plat, on);
    plat++;
  } while (--n);
}

extern "C" i32 EdFileReadInt(void);
extern "C" i16 EdFileReadShort(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
i32 GizmoFileReadName(char *name);
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name);

// FUNCTION: LEGOBATMAN 0x00629ce0
i32 SecurityDoors_Load(void *world_ptr, void *sys_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
  char name[0x40];
  if (world != NULL && sys != NULL && sys->count == 0) {
    i32 version = EdFileReadInt();
    i32 count = EdFileReadInt();
    SECURITYDOOR *door = sys->doors;
    for (i32 i = 0; i < count; i++) {
      EdFileRead(door->name, 0x10);
      EdFileReadNuVec(&door->position);
      door->s16a = EdFileReadShort();
      door->type = 0;
      if (version >= 2 && GizmoFileReadName(name))
        door->type = SecurityDoor_FindTypeIX(name);
      memset(door->special1c4, 0, sizeof(door->special1c4));
      if (version >= 3 && GizmoFileReadName(name))
        NuSpecialFind(world->scn140, (nuhspecial_s *)door->special1c4, name, 1);
      if (door->type != -1) {
        sys->count++;
        door++;
      }
    }
    return 1;
  }
  return 0;
}

struct Unk629eb0List {
  char *data;
  i32 count;
};
struct Unk629eb0Obj {
  char pad0[0x521c];
  Unk629eb0List *list;
};

// FUNCTION: LEGOBATMAN 0x00629eb0
void Unk_00629eb0(Unk629eb0Obj *obj) {
  if (obj) {
    Unk629eb0List *l = obj->list;
    if (l) {
      for (i32 i = 0; i < l->count; i++) {
        SecurityDoor_CreatePlats((SECURITYDOOR *)(l->data + i * 0x1d0));
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00629ef0
void *SecurityDoors_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  SECURITYDOORSYS *sys = NULL;
  if (world->current_level->max_securitydoors > 0) {
    sys = (SECURITYDOORSYS *)GameBufferAlloc(&world->buf104, &world->bufEnd108,
                                             sizeof(SECURITYDOORSYS));
    if (sys != NULL) {
      world->securitydoor_sys = sys;
      sys->doors = (SECURITYDOOR *)GameBufferAlloc(
          &world->buf104, &world->bufEnd108,
          world->current_level->max_securitydoors * sizeof(SECURITYDOOR));
    }
  }
  return sys;
}

// FUNCTION: LEGOBATMAN 0x00629f60
void SecurityDoor_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL && gizmo->object != NULL) {
    SECURITYDOOR *door = (SECURITYDOOR *)gizmo->object;
    door->visible = visible != 0;
    SecurityDoor_PlatsOnOff(door, door->visible);
  }
}

// GLOBAL: LEGOBATMAN 0x008510bc
extern f32 g_unk008510bc;
// GLOBAL: LEGOBATMAN 0x009ca98c
extern f32 g_unk009ca98c;
// GLOBAL: LEGOBATMAN 0x00851338
extern f64 g_unk00851338;
// GLOBAL: LEGOBATMAN 0x00851370
extern f64 g_unk00851370;
// GLOBAL: LEGOBATMAN 0x009f7a44
extern f32 g_unk009f7a44[];
// GLOBAL: LEGOBATMAN 0x00a94740
extern char *g_unk00a94740;
// GLOBAL: LEGOBATMAN 0x00acd774
extern char *g_unk00acd774;
// GLOBAL: LEGOBATMAN 0x00961ae4
extern i16 g_unk00961ae4;
// GLOBAL: LEGOBATMAN 0x00961ae8
extern i16 g_unk00961ae8;
// GLOBAL: LEGOBATMAN 0x00961aec
extern i16 g_unk00961aec;
// GLOBAL: LEGOBATMAN 0x00961af0
extern i16 g_unk00961af0;
// GLOBAL: LEGOBATMAN 0x00961af4
extern i16 g_unk00961af4;
// GLOBAL: LEGOBATMAN 0x00961b04
extern i16 g_unk00961b04;
// GLOBAL: LEGOBATMAN 0x00961b08
extern i16 g_unk00961b08;
extern "C" void NewTerrPlatformsOff(void);
f32 GameShadow(void *object, void *position, f32 probe_height, i32 a);
void FindAnglesZX(void *normal, u16 *x_rotation, u16 *z_rotation);
extern "C" void PlatInstRotate(i32 index, i32 rotate);
void ResetMiniAnimPacket(void *packet, i32 animation);

struct Ent629fa0 {
  i16 id;
  char pad0[0xc - 2];
  i32 *tab;
  char pad1[0x6c - 0x10];
};
struct Data629fa0 {
  char pad0[0x234];
  i8 c234;
};
struct Char629fa0 {
  char pad0[0x24];
  Data629fa0 *data;
  char pad1[0x48 - 0x28];
};
struct Sys629fa0 {
  char pad0[0x10];
  i32 count;
  char pad1[4];
  Ent629fa0 *ents;
  char pad2[4];
  Char629fa0 *chars;
};
// FUNCTION: LEGOBATMAN 0x00629fa0
static void FUN_00629fa0(char *o) {
  i32 i;
  i16 *pi;
  i32 n;
  f32 shadow;
  *(f32 *)(o + 0x178) = 0.0f;
  *(f32 *)(o + 0x174) = 0.0f;
  *(f32 *)(o + 0x17c) = g_unk008510bc;
  NuVecRotateY((nuvec_s *)(o + 0x174), (nuvec_s *)(o + 0x174),
               *(u16 *)(o + 0x16a));
  NuVecAdd((nuvec_s *)(o + 0x174), (nuvec_s *)(o + 0x174),
           (nuvec_s *)(o + 0x150));
  NewTerrPlatformsOff();
  shadow = GameShadow(0, o + 0x174, g_unk009ca98c, -1);
  i = 0;
  *(f32 *)(o + 0x178) = shadow;
  if (shadow != g_unk00851338) {
    *(f32 *)(o + 0x178) = shadow + g_unk00851370;
    FindAnglesZX(g_unk009f7a44, (u16 *)(o + 0x18c), (u16 *)(o + 0x18e));
  }
  *(f32 *)(o + 0x1c0) = 1.0f;
  *(f32 *)(o + 0x1bc) = 0.0f;
  *(i16 *)(o + 0x16e) = 0;
  *(u16 *)(o + 0x16c) = (*(u16 *)(o + 0x16c) & 0xffb3) | 3;
  *(f32 *)(o + 0x190) = 1.0f;
  FUN_00629950((SECURITYDOOR *)o, (Unk629950World *)g_unk00960894, 1.0f, 1.0f);
  pi = (i16 *)(o + 0x160);
  n = 5;
  do {
    PlatInstRotate(*pi, 1);
    pi++;
    n--;
  } while (n != 0);
  *(u16 *)(o + 0x16c) &= 0xc3ff;
  *(i16 *)(o + 0x1b8) = -1;
  for (i = 0; i < ((Sys629fa0 *)g_unk00a94740)->count; i++) {
    i16 s = ((Sys629fa0 *)g_unk00a94740)->ents[i].id;
    if (((Sys629fa0 *)g_unk00a94740)->chars[s].data->c234 ==
        *(i8 *)(o + 0x1ba)) {
      *(i16 *)(o + 0x1b8) = s;
      if (g_unk00961b04 != -1 &&
          ((Sys629fa0 *)g_unk00a94740)->ents[i].tab[g_unk00961b04] != 0) {
        *(u16 *)(o + 0x16c) |= 0x400;
      }
      if (g_unk00961b08 != -1 &&
          ((Sys629fa0 *)g_unk00a94740)->ents[i].tab[g_unk00961b08] != 0) {
        *(u16 *)(o + 0x16c) |= 0x2000;
      }
      if (g_unk00961ae8 != -1 &&
          ((Sys629fa0 *)g_unk00a94740)->ents[i].tab[g_unk00961ae8] != 0) {
        *(u16 *)(o + 0x16c) |= 0x1000;
      }
      if (g_unk00961aec != -1 &&
          ((Sys629fa0 *)g_unk00a94740)->ents[i].tab[g_unk00961aec] != 0 &&
          g_unk00961af0 != -1 &&
          ((Sys629fa0 *)g_unk00a94740)->ents[i].tab[g_unk00961af0] != 0 &&
          g_unk00961af4 != -1 &&
          ((Sys629fa0 *)g_unk00a94740)->ents[i].tab[g_unk00961af4] != 0) {
        *(u16 *)(o + 0x16c) |= 0x800;
        break;
      }
    }
  }
  if ((*(u8 *)(*(i8 *)(o + 0x1ba) * 0x8c + 0x44 + g_unk00acd774) & 1) &&
      (*(u16 *)(o + 0x16c) & 0x400)) {
    ResetMiniAnimPacket(o + 0x194, g_unk00961b04);
  } else {
    ResetMiniAnimPacket(o + 0x194, g_unk00961ae4);
  }
}

struct nuhspecial_s;
struct SpecialEndView;
struct Unk62a250InstAnim {
  char pad0[0x40];
  f32 tfactor; // 0x40
};
struct Unk62a250Anim {
  char pad0[0xe];
  char exists; // 0x0e
  char padf;
};
Unk62a250InstAnim *NuSpecialGetInstAnim(nuhspecial_s *sp);
f32 NuSpecialGetAnimEndFrame(SpecialEndView *special);
i32 GetSfxId(const char *name);

#define ANIM_PTR(ix) (&((Unk62a250Anim *)world->anims)[ix])
#define DT (((Unk629950Type *)SecurityDoorTypes)[door->type])

static inline void LoadSfx(i16 *sfx, const char *name) {
  if (name != NULL)
    *sfx = GetSfxId(name);
}

// FUNCTION: LEGOBATMAN 0x0062a250
void SecurityDoors_Reset(void *world_ptr, void *sys_ptr, void *progress_ptr) {
  Unk629950World *world = (Unk629950World *)world_ptr;
  SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
  SECURITYDOORPROGRESS *progress = (SECURITYDOORPROGRESS *)progress_ptr;
  f32 frame = 0.0f;
  if (world != NULL && sys != NULL) {
    for (Unk629950Type *t = (Unk629950Type *)SecurityDoorTypes;
         t != NULL && t->name != NULL; t++) {
      t->f7c = t->f78 = 1.0f;
      if (t->anim3 != -1 && ANIM_PTR(t->anim3)->exists) {
        t->f78 = NuSpecialGetAnimEndFrame((SpecialEndView *)ANIM_PTR(t->anim3));
        Unk62a250InstAnim *a =
            NuSpecialGetInstAnim((nuhspecial_s *)ANIM_PTR(t->anim3));
        if (a != NULL)
          t->f7c = a->tfactor;
      }
      if (t->anim4 != -1 && ANIM_PTR(t->anim4)->exists) {
        frame = NuSpecialGetAnimEndFrame((SpecialEndView *)ANIM_PTR(t->anim4));
        Unk62a250InstAnim *a =
            NuSpecialGetInstAnim((nuhspecial_s *)ANIM_PTR(t->anim4));
        if (a != NULL)
          t->f7c = a->tfactor;
      }
      if (frame > t->f78)
        t->f78 = frame;
      t->f74 = t->f70 = 1.0f;
      if (t->anim1 != -1 && ANIM_PTR(t->anim1)->exists) {
        t->f70 = NuSpecialGetAnimEndFrame((SpecialEndView *)ANIM_PTR(t->anim1));
        Unk62a250InstAnim *a =
            NuSpecialGetInstAnim((nuhspecial_s *)ANIM_PTR(t->anim1));
        if (a != NULL)
          t->f74 = a->tfactor;
      }
      if (t->anim2 != -1 && ANIM_PTR(t->anim2)->exists) {
        frame = NuSpecialGetAnimEndFrame((SpecialEndView *)ANIM_PTR(t->anim2));
        Unk62a250InstAnim *a =
            NuSpecialGetInstAnim((nuhspecial_s *)ANIM_PTR(t->anim2));
        if (a != NULL)
          t->f74 = a->tfactor;
      }
      if (frame > t->f70)
        t->f70 = frame;
      t->sfx[0] = -1;
      LoadSfx(&t->sfx[0], t->sfx_name[0]);
      LoadSfx(&t->sfx[1], t->sfx_name[1]);
      t->f88 = 1.0f;
      if (t->anim5 != -1 && ANIM_PTR(t->anim5)->exists) {
        Unk62a250InstAnim *a =
            NuSpecialGetInstAnim((nuhspecial_s *)ANIM_PTR(t->anim5));
        if (a != NULL)
          t->f88 = a->tfactor;
        t->f84 = NuSpecialGetAnimEndFrame((SpecialEndView *)ANIM_PTR(t->anim5));
      }
    }
    SECURITYDOOR *door = sys->doors;
    if (door != NULL) {
      for (i32 i = 0; i < sys->count; i++, door++) {
        FUN_00629fa0((char *)door);
        if (progress != NULL && i < 32) {
          i32 word = i / 32;
          u32 bit = 1 << (i & 31);
          door->visible = (progress->visible[word] & bit) != 0;
          door->active = (progress->active[word] & bit) != 0;
          door->open = (progress->open[word] & bit) != 0;
          if (door->open) {
            *(f32 *)((char *)door + 0x190) = 1.0f;
            door->state = 8;
            *(i32 *)((char *)door + 0x15c) = 0;
            FUN_00629950(door, world, DT.f70, DT.f78);
          }
        }
        SecurityDoor_PlatsOnOff(door, door->visible);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0062a5c0
void SecurityDoors_EarlyUpdate(void *world, void *sys_ptr, f32 dt) {
  SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
  if (world != NULL && sys != NULL) {
    SECURITYDOOR *door = sys->doors;
    if (door != NULL) {
      for (i32 i = 0; i < sys->count; i++, door++) {
        door->b7 = 0;
        door->b8 = 0;
      }
    }
  }
}

struct Unk62a600Obj {
  char pad0[0x257];
  u8 f257;
  char pad258[0x9db - 0x258];
  i8 f9db;
};

// 0x8c-byte SecurityDoorTypes entry, fields the late update reads.
struct Unk62a600Type {
  char pad0[0x34];
  nuvec_s hold; // 0x34
  char pad40[0x44 - 0x40];
  u32 type_flags; // 0x44
  char pad48[0x52 - 0x48];
  u16 anim52; // 0x52
  char pad54[0x68 - 0x54];
  void (*callback)(void *door, nuvec_s *pos, i32 arg); // 0x68
  char pad6c[0x70 - 0x6c];
  f32 frame_max;  // 0x70
  f32 frame_rate; // 0x74
  char pad78[0x80 - 0x78];
  u16 sfx_open;  // 0x80
  u16 sfx_close; // 0x82
  f32 f84;       // 0x84
  f32 f88;       // 0x88
};

struct Unk62a600Door {
  char pad0[0x150];
  nuvec_s pos;       // 0x150
  Unk62a600Obj *obj; // 0x15c
  char pad160[0x16c - 0x160];
  u16 flags; // 0x16c
  u16 state; // 0x16e
  char pad170[0x190 - 0x170];
  f32 frame;   // 0x190
  u32 mini[6]; // 0x194
  u8 f1ac;     // 0x1ac
  char pad1ad[0x1b2 - 0x1ad];
  i16 s1b2; // 0x1b2
  i16 s1b4; // 0x1b4
  i16 s1b6; // 0x1b6
  u16 s1b8; // 0x1b8
  i8 type;  // 0x1ba
  char pad1bb[0x1bc - 0x1bb];
  f32 f1bc; // 0x1bc
  f32 f1c0; // 0x1c0
  char pad1c4[0x1d0 - 0x1c4];
};

struct MINIANIMPACKET_s;
struct CHARACTERMODEL_s;
struct ANIMPACKET_s;
struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x009cabf4
extern i32 g_unk009cabf4;
// GLOBAL: LEGOBATMAN 0x0096059c
extern i32 g_unk0096059c;
f32 SeekLinearF(f32 current, f32 target, f32 step);
void UpdateMiniAnimPacket(CHARACTERMODEL_s *model,
                          MINIANIMPACKET_s *mini_packet, f32 frame_step,
                          f32 movement_speed, f32 blend_step);
void AnimPacket_MiniToFull(MINIANIMPACKET_s *mini, ANIMPACKET_s *packet);
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
void PlayGruntSfx(GameObject_s *object);
void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags,
                           i32 volume);
void GameAudio_PlaySfx(i32 sfx, void *position, i32 flags, i32 volume);
void NewRumbleAllPlayers(f32 a, f32 b, i32 c, i32 d);

#define UNK62A600_TYPE(d) (&((Unk62a600Type *)SecurityDoorTypes)[(d)->type])

static __forceinline void SecurityDoor_Close(Unk62a600Door *door,
                                             Unk62a600Type *type) {
  door->state = 6;
  door->frame = type->frame_max;
  if (door->flags & 0x800) {
    door->s1b6 = g_unk00961af4;
  }
  if (type->sfx_close != 0xffff) {
    GameAudio_PlaySfxById((i16)type->sfx_close, &door->pos, 0, 0);
  }
  NewRumbleAllPlayers(0.0f, 0.0f, 2, 0);
}
// FUNCTION: LEGOBATMAN 0x0062a600
void SecurityDoors_LateUpdate(void *world_ptr, void *sys_ptr, f32 dt) {
  Unk629950World *world = (Unk629950World *)world_ptr;
  SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
  if (world == NULL || sys == NULL) {
    return;
  }
  Unk62a600Door *door = (Unk62a600Door *)sys->doors;
  if (door == NULL) {
    return;
  }
  for (i32 i = 0; i < sys->count; i++, door++) {
    Unk62a600Type *type = UNK62A600_TYPE(door);
    f32 t;
    f32 want;
    if (type->type_flags & 1) {
      door->flags |= 0x4000;
    } else {
      door->flags &= 0xbfff;
    }
    switch (door->state) {
    case 0:
      if (door->flags & 0x80) {
        door->frame = 1.0f;
        door->state = 1;
        if (door->flags & 0x800) {
          door->flags |= 0x4000;
          if (type->type_flags & 1) {
            door->s1b6 = g_unk00961aec;
          } else {
            ResetMiniAnimPacket(&door->mini, g_unk00961aec);
          }
          if (type->sfx_open != 0xffff) {
            GameAudio_PlaySfxById((i16)type->sfx_open, &door->pos, 0, 0);
          }
        } else {
          if (type->sfx_open != 0xffff) {
            GameAudio_PlaySfxById((i16)type->sfx_open, &door->pos, 0, 0);
          }
        }
        NewRumbleAllPlayers(0.0f, 0.0f, 2, 0);
      }
      break;
    case 1:
      door->flags |= 0x4000;
      t = (f32)(FRAMETIME * 60.0 * type->frame_rate + door->frame);
      door->frame = t;
      if (type->frame_max <= t) {
        door->frame = type->frame_max;
        if (door->flags & 0x800) {
          door->flags |= 0x4000;
          if (door->f1ac & 1) {
            door->state = 2;
            door->s1b6 = g_unk00961af0;
          }
        } else {
          door->state = 2;
        }
      }
      t = door->frame;
      goto call_frames;
    case 2:
      door->flags |= 0x4000;
      if (!(door->flags & 0x80)) {
        SecurityDoor_Close(door, type);
      }
      break;
    case 3:
      door->flags |= 0x4000;
      if (door->obj == NULL || (door->f1ac & 1)) {
        door->flags |= 4;
      }
      if (door->flags & 4) {
        SecurityDoor_Close(door, type);
      }
      break;
    case 4:
      door->flags |= 0x4000;
      if (door->flags & 0x800) {
        if (door->f1ac & 1) {
          door->state = 2;
          door->s1b6 = g_unk00961af0;
        }
      } else {
        door->state = 2;
      }
      if (door->state == 2) {
        Unk62a600Obj *o = door->obj;
        if (o != NULL && o->f9db == g_unk0096059c) {
          o->f9db = -1;
        }
      }
      break;
    case 5:
      door->flags |= 0x4000;
      break;
    case 6:
      door->flags |= 0x4000;
      {
        u32 full[18];
        if (!(door->flags & 0x800) || door->s1b6 != g_unk00961af4 ||
            (AnimPacket_MiniToFull((MINIANIMPACKET_s *)&door->mini,
                                   (ANIMPACKET_s *)full),
             AnimPlaying((ANIMPACKET_s *)full, door->s1b6, 1, 0) != NULL)) {
          door->state = 7;
        }
      }
      if (door->state != 7) {
        break;
      }
    case 7:
      door->flags |= 0x4000;
      t = (f32)(door->frame - FRAMETIME * 60.0 * type->frame_rate);
      door->frame = t;
      if (t <= 1.0f) {
        door->frame = 1.0f;
        if (door->flags & 0x800) {
          door->flags |= 0x4000;
          if (door->f1ac & 1) {
            door->state = 0;
          }
        } else {
          door->state = 0;
        }
      }
      t = door->frame;
      if ((door->flags & 4) && door->state == 0) {
        door->state = 8;
      }
    call_frames:
      FUN_00629950((SECURITYDOOR *)door, world, t, 1.0f);
      break;
    }
    if ((door->flags & 0x4000) && (i16)door->s1b8 >= 0) {
      door->s1b4 = door->s1b2;
      UpdateMiniAnimPacket(
          (CHARACTERMODEL_s *)(*(char **)(g_unk00a94740 + 0x18) +
                               ((i16 *)*(char **)(g_unk00a94740 +
                                                  0x1c))[(i16)door->s1b8] *
                                   0x6c),
          (MINIANIMPACKET_s *)&door->mini, (f32)(FRAMETIME * 30.0), 1.0f,
          FRAMETIME);
    }
    if (g_unk009cabf4 != 0) {
      want = 1.0f;
    } else if ((door->flags & 1) && (door->flags & 2) && !(door->flags & 4) &&
               door->state != 0 && door->state != 1 && door->state != 6 &&
               door->state != 7 && door->state != 8) {
      want = 1.0f;
    } else {
      want = 0.0f;
    }
    if (UNK62A600_TYPE(door)->callback != NULL) {
      nuvec_s pos;
      i16 rot;
      nuvec_s v;
      SecurityDoor_GetCurrentPosAndYRot((PosRotView *)door, &pos.x, &rot);
      v = type->hold;
      NuVecRotateY(&v, &v, (u16)rot + 0x8000);
      NuVecAdd(&v, &v, &pos);
      UNK62A600_TYPE(door)->callback(door, &v, 0);
    }
    if (door->f1bc != want) {
      door->f1bc = SeekLinearF(door->f1bc, want, (f32)(FRAMETIME * 4.0));
    }
    if (door->flags & 0x40) {
      u16 a = type->anim52;
      if (a != 0xffff && world->anims[((i16)a << 4) + 0xe] != 0) {
        f32 prev = door->f1c0;
        f32 cur = (f32)(FRAMETIME * 60.0 * type->f88 + door->f1c0);
        door->f1c0 = cur;
        if (type->f84 <= cur) {
          door->f1c0 = type->f84;
        }
        Unk62a600Obj *o = door->obj;
        if (o != NULL && o->f257 == 0) {
          if (25.0 > prev && door->f1c0 >= 25.0) {
            PlayGruntSfx((GameObject_s *)o);
          }
        }
        if (prev < 40.0f && door->f1c0 >= 40.0f) {
          GameAudio_PlaySfx(0x97, &door->pos, 0, 0);
        }
      }
    }
  }
}

struct Unk62acf0Entry {
  char pad0[0x150];
  nuvec_s pos150;
  nuvec_s pos15c_pad;
  char pad168[4];
  u16 flags16c;
  char pad16e[6];
  nuvec_s pos174;
  char pad180[0x1ba - 0x180];
  i8 f1ba;
  char pad1bb[0x1d0 - 0x1bb];
};
struct Unk62acf0List {
  Unk62acf0Entry *entries;
  i32 count;
};
struct Unk62acf0World {
  char pad0[0x521c];
  Unk62acf0List *list;
};
extern const f32 g_unk00851344;

struct numtx_s;
struct nuhspecial_s;
struct APICHARACTERMODEL;
struct SecCharSys_0062b540;
extern SecCharSys_0062b540 *apicharsys;
APICHARACTERMODEL *APICharacterLoaded(i32 character_id);
unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);
void SetZeroLights(void);
void SetLevelLights(void *set, f32 scale);
i32 FUN_00401c58(char *model, void *animation, void *matrix, void *secondary,
                 void *reflection, void *auxiliary, char *object, u32 flags,
                 void *character_data);
void FloorTarget_Draw(WORLDINFO_s *world, nuvec_s *position, u16 x_rotation,
                      u16 z_rotation, f32 alpha, f32 scale, i32 object0,
                      i32 object1);
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
extern const f32 g_unk00850fac;
extern const f32 g_unk008510a4;
// GLOBAL: LEGOBATMAN 0x00a96020
extern f32 g_unk00a96020;
// GLOBAL: LEGOBATMAN 0x00a96028
extern f32 g_unk00a96028;

struct Unk62adf0AnimPacket {
  u32 data[0x12];
};
struct Unk62adf0Special {
  char pad0[0xe];
  u8 active; // 0x0e
  u8 padf;
};
struct Unk62adf0World {
  char pad0[0x2af4];
  void *rtl_set; // 0x2af4
  char pad2af8[0x2b04 - 0x2af8];
  Unk62adf0Special *specials; // 0x2b04
};
struct Unk62adf0Door {
  numtx_s mtx[5];
  char pad140[0x16c - 0x140];
  u16 flags;  // 0x16c
  u16 pad16e; // 0x16e
  u16 yrot;   // 0x170
  u16 pad172;
  nuvec_s target;  // 0x174
  nuvec_s locator; // 0x180
  u16 target_xrot; // 0x18c
  u16 target_zrot; // 0x18e
  u32 pad190;      // 0x190
  u32 mini[8];     // 0x194
  u8 pad1b4[0x1b8 - 0x1b4];
  i16 character_id; // 0x1b8
  i8 type;          // 0x1ba
  u8 pad1bb;
  f32 target_alpha; // 0x1bc
  f32 frame;        // 0x1c0
  char pad1c4[0x1d0 - 0x1c4];
};
struct Unk62adf0Anim {
  i16 id;
  u16 pad2;
};
struct Unk62adf0Type {
  char pad0[6];
  Unk62adf0Anim anim[5]; // 0x06
  char pad1a[0x34 - 0x1a];
  nuvec_s hold; // 0x34
  char pad40[0x52 - 0x40];
  i16 anim5;      // 0x52
  nuvec_s offset; // 0x54
  char pad60[0x64 - 0x60];
  u32 (*callback)(void *door, void *character_data, u32 flags); // 0x64
  char pad68[0x84 - 0x68];
  f32 frame_max; // 0x84
  char pad88[0x8c - 0x88];
};
struct Unk62adf0CharInfo {
  char pad0[0x158];
  u32 draw_flags; // 0x158
  char pad15c[0x214 - 0x15c];
  i8 locator; // 0x214
  char pad215[0x229 - 0x215];
  i8 hide_layer; // 0x229
};
struct Unk62adf0CharData {
  char pad0[0x24];
  Unk62adf0CharInfo *info; // 0x24
  char pad28[0x48 - 0x28];
};
struct Unk62adf0Model {
  char pad0[0x6c];
};
struct Unk62adf0CharSys {
  char pad0[0x18];
  Unk62adf0Model *models;       // 0x18
  i16 *model_ids;               // 0x1c
  Unk62adf0CharData *char_data; // 0x20
};

#define UNK62ADF0_SYS ((Unk62adf0CharSys *)apicharsys)

// FUNCTION: LEGOBATMAN 0x0062adf0
void SecurityDoors_Draw(void *world_ptr, void *sys_ptr, f32 dt) {
  if (world_ptr == NULL)
    return;
  SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
  if (sys == NULL)
    return;
  Unk62adf0World *world = (Unk62adf0World *)world_ptr;
  if (sys->doors == NULL || ((Unk62adf0Door *)sys->doors)->type < 0)
    return;
  Unk62adf0Door *door = (Unk62adf0Door *)sys->doors;
  NuFmod(g_unk00a96020, g_unk00850fac);
  NuFmod(g_unk00a96028, g_unk008510a4);
  for (i32 i = 0; i < sys->count; i++, door++) {
    Unk62adf0Type *type;
    nuvec_s pos;
    u16 rot;
    numtx_s mtx;
    door->flags &= 0x7ff7;
    if (!(door->flags & 2))
      continue;
    type = &((Unk62adf0Type *)SecurityDoorTypes)[door->type];
    for (i16 k = 0; k < 5; k++) {
      if (type->anim[k].id != -1 && world->specials[type->anim[k].id].active) {
        mtx = door->mtx[k];
        if (NuSpecialDrawAt((nuhspecial_s *)&world->specials[type->anim[k].id],
                            (numtx_s *)&mtx))
          door->flags |= 8;
      }
    }
    SecurityDoor_GetCurrentPosAndYRot((PosRotView *)door, (f32 *)&pos,
                                      (i16 *)&rot);
    if (door->character_id >= 0 && (door->flags & 0x4000) &&
        APICharacterLoaded(door->character_id) != NULL) {
      Unk62adf0AnimPacket packet;
      numtx_s locators[20];
      NuMtxSetTranslation(&mtx, &type->hold);
      NuMtxRotateY(&mtx, rot + 0x8000);
      NuMtxTranslate(&mtx, &pos);
      AnimPacket_MiniToFull((MINIANIMPACKET_s *)door->mini,
                            (ANIMPACKET_s *)&packet);
      if (Cheats_CheckFlags(1))
        SetZeroLights();
      u32 flags = UNK62ADF0_SYS->char_data[door->character_id].info->draw_flags;
      i32 layer = UNK62ADF0_SYS->char_data[door->character_id].info->hide_layer;
      if (layer != -1)
        flags &= ~(1 << layer);
      if (((Unk62adf0Type *)SecurityDoorTypes)[door->type].callback != 0)
        flags = ((Unk62adf0Type *)SecurityDoorTypes)[door->type].callback(
            door, &UNK62ADF0_SYS->char_data[door->character_id], flags);
      if (FUN_00401c58(
              (char *)&UNK62ADF0_SYS
                  ->models[UNK62ADF0_SYS->model_ids[door->character_id]],
              &packet, &mtx, NULL, NULL, locators, NULL, flags,
              &UNK62ADF0_SYS->char_data[door->character_id]))
        door->flags |= 8;
      if (Cheats_CheckFlags(1))
        SetLevelLights(world->rtl_set, 1.0f);
      i32 locator = UNK62ADF0_SYS->char_data[door->character_id].info->locator;
      if (locator != -1) {
        NuMtxGetTranslation((numtx_s *)&locators[locator], &door->locator);
        door->flags |= 0x8000;
      }
    }
    if (door->target_alpha > 0.0f)
      FloorTarget_Draw((WORLDINFO_s *)world, &door->target, door->target_xrot,
                       door->target_zrot, door->target_alpha, 1.0f, -1, -1);
    if (type->anim5 != -1 && (door->flags & 0x40) &&
        door->frame < type->frame_max && world->specials[type->anim5].active) {
      EvalAnim(&world->specials[type->anim5], door->frame, &mtx, 0);
      NuMtxTranslate(&mtx, &type->offset);
      NuMtxRotateY(&mtx, rot);
      NuMtxTranslate(&mtx, &pos);
      NuMtxPreRotateY((numtx_s *)&mtx, door->yrot);
      NuSpecialDrawAt((nuhspecial_s *)&world->specials[type->anim5],
                      (numtx_s *)&mtx);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0062acf0
Unk62acf0Entry *SecurityDoor_FindNearest(Unk62acf0World *world, nuvec_s *pos,
                                         i32 mode, f32 *out, i32 id1, i32 id2) {
  f32 best = g_unk00851344;
  Unk62acf0Entry *result;
  Unk62acf0Entry *e;
  Unk62acf0List *list;
  i32 i;
  result = 0;
  if (world == 0)
    return 0;
  list = world->list;
  if (list == 0)
    return 0;
  e = list->entries;
  for (i = 0; i < list->count; i++, e++) {
    f32 d;
    if (id1 != -1 && e->f1ba != id1)
      continue;
    if (id2 != -1 && e->f1ba == id2)
      continue;
    if (mode != 0) {
      if (!(e->flags16c & 2) || !(e->flags16c & 1) || (e->flags16c & 4))
        continue;
      d = NuVecDistSqr(pos, &e->pos174, 0);
    } else {
      d = NuVecDistSqr(pos, &e->pos150, 0);
    }
    if (d < best) {
      best = d;
      result = e;
    }
  }
  if (out != 0)
    *out = best;
  return result;
}

// FUNCTION: LEGOBATMAN 0x0062b240
i32 SecurityDoors_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_securitydoors;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062b260
void SecurityDoors_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world,
                             void *sys_ptr) {
  SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
  if (sys == NULL)
    return;
  for (i32 i = 0; i < sys->count; i++) {
    if (NuStrLen(sys->doors[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &sys->doors[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x0062b2c0
char *SecurityDoor_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((SECURITYDOOR *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x0062b2e0
i32 SecurityDoor_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
  SECURITYDOOR *door = (SECURITYDOOR *)gizmo->object;
  if (door->open && door->state == 8)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062b310
char *SecurityDoor_GetOutputName(GIZMO *gizmo, i32 output) {
  return SecurityDoor_OutputName;
}

// FUNCTION: LEGOBATMAN 0x0062b320
i32 SecurityDoor_GetNumOutputs(GIZMO *gizmo) { return 1; }

// FUNCTION: LEGOBATMAN 0x0062b330
void *SecurityDoors_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(SECURITYDOORPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x0062b350
void SecurityDoors_ClearProgress(void *world, void *progress_ptr) {
  SECURITYDOORPROGRESS *progress = (SECURITYDOORPROGRESS *)progress_ptr;
  if (progress != NULL) {
    progress->visible[0] = 0xffffffff;
    progress->active[0] = 0xffffffff;
    progress->open[0] = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0062b370
void SecurityDoors_StoreProgress(void *world, void *sys_ptr,
                                 void *progress_ptr) {
  SECURITYDOORPROGRESS *progress = (SECURITYDOORPROGRESS *)progress_ptr;
  SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
  SecurityDoors_ClearProgress(NULL, progress);
  if (sys != NULL && progress != NULL) {
    SECURITYDOOR *door = sys->doors;
    for (i32 i = 0; i < sys->count; i++, door++) {
      if (i >= 32)
        break;
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      if (!door->visible)
        progress->visible[word] &= ~bit;
      if (!door->active)
        progress->active[word] &= ~bit;
      if (door->open)
        progress->open[word] |= bit;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0062b400
nuvec_s *SecurityDoor_GetPos(GIZMO *gizmo) {
  if (gizmo == NULL)
    return NULL;
  return &((SECURITYDOOR *)gizmo->object)->position;
}

void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);

// FUNCTION: LEGOBATMAN 0x0062b420
void SecurityDoors_AddLevelSfx(void *world, void *sys_ptr, i32 *ids, i32 *count,
                               i32 capacity) {
  SECURITYDOORSYS *sys = (SECURITYDOORSYS *)sys_ptr;
  if (sys != NULL) {
    for (Unk629950Type *t = (Unk629950Type *)SecurityDoorTypes;
         t != NULL && t->name != NULL; t++) {
      t->sfx[0] = -1;
      LoadSfx(&t->sfx[0], t->sfx_name[0]);
      LoadSfx(&t->sfx[1], t->sfx_name[1]);
    }
    if (SecurityDoorTypes != NULL) {
      SECURITYDOOR *door = sys->doors;
      for (i32 i = 0; i < sys->count; i++, door++) {
        if (DT.sfx[0] != -1)
          AddLevelSfxFromId(DT.sfx[0], ids, count, capacity);
        if (DT.sfx[1] != -1)
          AddLevelSfxFromId(DT.sfx[1], ids, count, capacity);
      }
    }
  }
}

void SecurityDoor_Activate(GIZMO *gizmo, i32 active);

struct SteerTarget {
  char pad0[0x174];
  f32 x;
  char pad1[4];
  f32 z;
};

struct SteerObj {
  char pad0[0x5c];
  f32 px;
  char pad1[4];
  f32 pz;
  char pad2[0x9bc - 0x68];
  SteerTarget *target;
  char pad3[0x1440 - 0x9c0];
  f32 outx;
  char pad4[4];
  f32 outz;
};

struct SecDoorView_0062b680 {
  char pad0[0x1ba];
  signed char type;
};
struct SecChar_0062b680 {
  char pad0[0x13c];
  u32 flags;
  char pad1[0x235 - 0x140];
  signed char c235;
};
struct SecLink_0062b680 {
  char pad0[0x24];
  SecChar_0062b680 *ch;
};
struct SecPlayer_0062b680 {
  char pad0[0x54];
  SecLink_0062b680 *l54;
  char pad1[0x1574 - 0x58];
  SecLink_0062b680 *l1574;
};

struct SecCharEnt_0062b540 {
  char pad0[0xc];
  i32 *tab;
  char pad1[0x6c - 0x10];
};
struct SecCharSys_0062b540 {
  char pad0[0x18];
  SecCharEnt_0062b540 *ents;
  i16 *map;
};
struct SecDoorView_0062b540 {
  char pad0[0x1b8];
  i16 c1b8;
  signed char type;
};
struct SecObj_0062b540 {
  char pad0[0x50];
  SecCharEnt_0062b540 *ent;
};
extern SecCharSys_0062b540 *apicharsys;
extern i16 DAT_00961ae0;
extern i16 DAT_00961ae4;
extern i16 DAT_00961af8;
extern i16 DAT_00961b00;
extern char DAT_00853230[];
extern char DAT_00853264[];

// FUNCTION: LEGOBATMAN 0x0062b540
static i32 FUN_0062b540(SecDoorView_0062b540 *door, SecObj_0062b540 *a,
                        i16 *out2, i16 *out1) {
  if (a == 0 || door == 0 || out2 == 0 || out1 == 0) {
    return 0;
  }
  *out1 = -1;
  *out2 = -1;
  if (door->type == SecurityDoor_FindTypeIX(DAT_00853230)) {
    if (DAT_00961b00 != -1 && door->c1b8 >= 0 &&
        apicharsys->ents[apicharsys->map[door->c1b8]].tab[DAT_00961b00] != 0) {
      *out1 = DAT_00961b00;
    }
  } else if (door->type == SecurityDoor_FindTypeIX(DAT_00853264)) {
    if (DAT_00961af8 != -1 && door->c1b8 >= 0 &&
        apicharsys->ents[apicharsys->map[door->c1b8]].tab[DAT_00961af8] != 0) {
      *out1 = DAT_00961af8;
    }
  }
  if (*out1 == -1 && DAT_00961ae4 != -1 && door->c1b8 >= 0 &&
      apicharsys->ents[apicharsys->map[door->c1b8]].tab[DAT_00961ae4] != 0) {
    *out1 = DAT_00961ae4;
  }
  if (DAT_00961ae0 != -1 && a->ent->tab[DAT_00961ae0] != 0) {
    *out2 = DAT_00961ae0;
  }
  if (*out1 == -1 || *out2 == -1) {
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0062b680
static i32 FUN_0062b680(SecPlayer_0062b680 *pl, SecDoorView_0062b680 *door) {
  signed char t = door->type;
  if (SecurityDoorTypes[t].pad4[0] != 0) {
    SecChar_0062b680 *c = pl->l54->ch;
    if ((c->flags & 0x2000000) == 0 && c->c235 != t) {
      SecLink_0062b680 *l = pl->l1574;
      if (l == 0 || l->ch->c235 != t) {
        return 0;
      }
    }
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x0096059c
extern i32 g_unk0096059c;
// GLOBAL: LEGOBATMAN 0x009618a4
extern i16 ClimbDefault;
// GLOBAL: LEGOBATMAN 0x00961ae8
extern i16 DAT_00961ae8;
// GLOBAL: LEGOBATMAN 0x00851af4
extern const f32 g_unk00851af4;
extern "C" f32 _AnimDuration(i32 a, i32 b, f32 c, f32 d, i32 e);
void GameAudio_PlaySfx(i32 sfx, void *position, i32 flags, i32 volume);
void NewRumbleAllPlayers(f32 a, f32 b, i32 c, i32 d);
// Player in esi (custom convention), door on the stack.
// FUNCTION: LEGOBATMAN 0x0062b6e0
static void FUN_0062b6e0(char *pl, char *door) {
  i16 anim;
  i16 alt;
  f32 dur;
  if (*(i16 *)(door + 0x16e) != 2) {
    return;
  }
  if (FUN_0062b680((SecPlayer_0062b680 *)pl, (SecDoorView_0062b680 *)door)) {
    *(i16 *)(door + 0x16e) = 3;
    *(i32 *)(door + 0x15c) = 0;
    if (FUN_0062b540((SecDoorView_0062b540 *)door, (SecObj_0062b540 *)pl, &anim,
                     &alt) == 0) {
      return;
    }
    *(u8 *)(pl + 0x9db) = (u8)g_unk0096059c;
    *(f32 *)(pl + 0x98c) = 0.0f;
    *(u32 *)(pl + 0x9e4) &= 0xffffffbf;
    *(i16 *)(pl + 0x9d0) = anim;
    *(char **)(pl + 0x9bc) = door;
    *(u8 *)(pl + 0x9df) = 0;
    *(char **)(door + 0x15c) = pl;
    dur = _AnimDuration(*(i16 *)(pl + 0x15b0), *(i16 *)(pl + 0x9d0), 0.0f, 0.0f,
                        1);
    *(f32 *)(pl + 0x998) = dur;
    if (dur <= 0.0f) {
      *(f32 *)(pl + 0x998) = 1.0f;
    }
    *(i16 *)(door + 0x1b6) = alt;
    *(char **)(door + 0x15c) = pl;
    *(i16 *)(pl + 0x5a) = *(i16 *)(door + 0x16a) + (i16)0x8000;
    struct Flags16c {
      u16 b0 : 9;
      u16 b9 : 1;
    };
    ((Flags16c *)(door + 0x16c))->b9 = *(u32 *)(pl + 0x1fc) >> 7;
    return;
  }
  if (*(u16 *)(door + 0x16c) & 0x1000) {
    *(i16 *)(door + 0x16e) = 4;
    *(i16 *)(door + 0x1b6) = DAT_00961ae8;
    if (ClimbDefault != -1 &&
        (*(i32 **)(*(char **)(pl + 0x50) + 0xc))[ClimbDefault] != 0) {
      *(u8 *)(pl + 0x9db) = (u8)g_unk0096059c;
      *(char **)(pl + 0x9bc) = door;
      *(i16 *)(pl + 0x9d0) = ClimbDefault;
      *(f32 *)(pl + 0x98c) = 0.0f;
      *(u32 *)(pl + 0x9e4) &= 0xffffffbf;
      *(u8 *)(pl + 0x9df) = 0;
      *(char **)(door + 0x15c) = pl;
      dur = _AnimDuration(*(i16 *)(pl + 0x15b0), *(i16 *)(pl + 0x9d0), 0.0f,
                          0.0f, 1);
      *(f32 *)(pl + 0x998) = dur;
      if (dur <= 0.0f) {
        *(f32 *)(pl + 0x998) = 1.0f;
      }
      *(char **)(door + 0x15c) = pl;
      *(i16 *)(pl + 0x5a) = *(i16 *)(door + 0x16a) + (i16)0x8000;
    }
  }
  GameAudio_PlaySfx(0x45, 0, 0, 0);
  NewRumbleAllPlayers(0.0f, g_unk00851af4, 0, 1);
}

struct Unk62b910Obj {
  char pad0[0x19c];
  nuvec_s pos19c;
  char pad1a8[0x1dc - 0x1a8];
  f32 f1dc;
};
extern void *g_unk00ac739c;
void *SuperCarry_CarryingType(void *object, void *type);

static inline bool IsLess(f32 a, f32 b) { return a < b; }

// FUNCTION: LEGOBATMAN 0x0062b910
i32 FUN_0062b910(Unk62acf0World *world, Unk62b910Obj *obj) {
  f32 y;
  f32 d;
  if (SuperCarry_CarryingType(obj, g_unk00ac739c) != 0) {
    y = obj->f1dc + 0.25;
    if (SecurityDoor_FindNearest(world, &obj->pos19c, (i32)obj, &d,
                                 g_unk00964b04, -1) != 0) {
      if (IsLess(d, y * y)) {
        return 1;
      }
    }
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00960500
extern i32 g_unk00960500;
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x008513c0
extern const f64 g_unk008513c0;
// GLOBAL: LEGOBATMAN 0x008513a0
extern const f64 g_unk008513a0;
f32 *AnimPlaying(void *packet, i32 animation, i32 target, i32 source);
f32 AnimListFrame(void *model, i32 animation, i32 frame);
i32 ObjLandReady(char *obj);

// FUNCTION: LEGOBATMAN 0x0062b9a0
void FUN_0062b9a0(Unk62acf0World *world, char *o) {
  f32 *playing = 0;
  if (g_unk0096059c == -1) {
    return;
  }
  i32 id2 = -1;
  if (*(i8 *)(o + 0x9db) == g_unk0096059c) {
    Unk62acf0Entry *cur = *(Unk62acf0Entry **)(o + 0x9bc);
    if (cur != 0) {
      cur->flags16c |= 0x80;
      cur = *(Unk62acf0Entry **)(o + 0x9bc);
      if (FUN_0062b680((SecPlayer_0062b680 *)o, (SecDoorView_0062b680 *)cur)) {
        cur->flags16c |= 0x100;
      }
    }
    if ((*(i32 **)(*(char **)(o + 0x50) + 0xc))[*(i16 *)(o + 0x9d0)] == 0 ||
        (playing = AnimPlaying(o + 8, *(i16 *)(o + 0x9d0), 1, 0)) != 0) {
      f32 t = FRAMETIME;
      t = *(f32 *)(o + 0x98c) + t;
      *(f32 *)(o + 0x98c) = t;
      if (*(f32 *)(o + 0x998) <= t) {
        *(i8 *)(o + 0x9db) = -1;
        return;
      }
      if (playing != 0) {
        AnimListFrame(*(char **)(o + 0x50), *(i16 *)(o + 0x9d0), 0);
      }
    }
  } else if (*(i8 *)(o + 0x24c) != -1) {
    i32 carry = 0;
    i32 id1 = -1;
    f32 d;
    f32 rad;
    char *res;
    if (ObjLandReady(o) != 0) {
      id2 = g_unk00964b04;
      carry = 1;
    } else if (g_unk00964b04 != -1 &&
               SuperCarry_CarryingType(o, g_unk00ac739c) != 0 &&
               (g_unk00960500 == -1 || *(u8 *)(o + 0x9d9) != g_unk00960500)) {
      id1 = g_unk00964b04;
      carry = 1;
    }
    rad = *(f32 *)(o + 0x1dc) + g_unk008513c0;
    res = (char *)SecurityDoor_FindNearest(world, (nuvec_s *)(o + 0x19c),
                                           (i32)o, &d, id1, id2);
    if (res == 0) {
      return;
    }
    f32 dist = d;
    rad *= rad;
    if (dist < rad) {
      *(u16 *)(res + 0x16c) |= 0x80;
      if (FUN_0062b680((SecPlayer_0062b680 *)o, (SecDoorView_0062b680 *)res)) {
        *(u16 *)(res + 0x16c) |= 0x100;
      }
      if (carry != 0) {
        rad = *(f32 *)(o + 0x1dc) + g_unk008513a0;
        rad *= rad;
        if (dist < rad) {
          if (*(u32 *)(*(char **)(o + 0x112c) + 8) & g_unk0095f730) {
            FUN_0062b6e0(o, res);
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0062bbc0
i32 SteerTowardsTarget(SteerObj *o) {
  SteerTarget *t = o->target;
  o->outx = (t->x - o->px) * 5.0;
  o->outz = (t->z - o->pz) * 5.0;
  return 0;
}

struct GameObject_s;
extern GameObject_s *Player[8];
extern i32 g_unk00960e94;

#define SEC_FLAGS(p) (((SecPlayer_0062b680 *)(p))->l54->ch->flags)

// FUNCTION: LEGOBATMAN 0x0062bc00
i32 FUN_0062bc00(i16 *id) {
  GameObject_s *o;
  if (Player[0] != NULL && (SEC_FLAGS(Player[0]) & 0x2000000))
    o = Player[0];
  else if (Player[1] != NULL && (SEC_FLAGS(Player[0]) & 0x2000000))
    o = Player[1];
  else
    return 0;
  WORLDINFO_s *world = (WORLDINFO_s *)WorldInfo_CurrentlyActive();
  if (world != NULL) {
    SECURITYDOORSYS *sys = world->securitydoor_sys;
    if (sys != NULL) {
      SECURITYDOOR *door = sys->doors;
      for (i32 i = 0; i < sys->count; i++, door++) {
        if (door->b7 && o != NULL && *id == g_unk00960e94)
          return 1;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062bcb0
void SecurityDoor_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo != NULL) {
    SECURITYDOOR *door = (SECURITYDOOR *)gizmo->object;
    if (door != NULL) {
      if (active != 0 && !door->active) {
        i32 visible = door->visible;
        FUN_00629fa0((char *)door);
        door->visible = visible;
        SecurityDoor_PlatsOnOff(door, door->visible);
      }
      door->active = active != 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0062bd30
ADDGIZMOTYPE *SecurityDoors_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00964bb0
  static char *name = "SecurityDoor";
  // GLOBAL: LEGOBATMAN 0x00acd778
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(SECURITYDOORPROGRESS);
  addtype.fns.get_max_gizmos_fn = SecurityDoors_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = SecurityDoors_AddGizmos;
  addtype.fns.early_update_fn = SecurityDoors_EarlyUpdate;
  addtype.fns.late_update_fn = SecurityDoors_LateUpdate;
  addtype.fns.draw_fn = SecurityDoors_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = SecurityDoor_GetGizmoName;
  addtype.fns.get_output_fn = SecurityDoor_GetOutput;
  addtype.fns.get_output_name_fn = SecurityDoor_GetOutputName;
  addtype.fns.get_num_outputs_fn = SecurityDoor_GetNumOutputs;
  addtype.fns.activate_fn = SecurityDoor_Activate;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = SecurityDoor_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = SecurityDoor_GetPos;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = SecurityDoors_AllocateProgressData;
  addtype.fns.clear_progress_fn = SecurityDoors_ClearProgress;
  addtype.fns.store_progress_fn = SecurityDoors_StoreProgress;
  addtype.fns.reset_fn = SecurityDoors_Reset;
  addtype.fns.reserve_buffer_space_fn = SecurityDoors_ReserveBufferSpace;
  addtype.fns.load_fn = SecurityDoors_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = SecurityDoors_AddLevelSfx;
  return &addtype;
}
