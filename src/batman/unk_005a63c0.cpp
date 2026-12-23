
// The rest of this TU is the Mac's Techno file (.. Technos_RegisterGizmo
// 0x5a82d0); callbacks named by their RegisterGizmo slot.

#include "../gameapi/anim_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gizmo_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>

typedef struct TECHNO_s {
  u8 pad0[0x40];
  char name[0x10];  // 0x40
  nuvec_s position; // 0x50
  nuvec_s v5c;      // 0x5c
  f32 f68;
  f32 f6c; // 0x6c
  u8 pad70[0x78 - 0x70];
  struct TECHNOTYPE_s *type; // 0x78
  i16 s7c;                   // 0x7c
  u16 s7e;
  u16 s80;
  u8 b82;  // 0x82
  u8 b83;  // 0x83
  i32 i84; // 0x84
  u16 s88;
  u8 pad8a;
  u8 active : 1;  // 0x8b
  u8 visible : 1; // 0x8b bit 1
  u8 b2 : 1;
  u8 b3 : 1;
  u8 done : 1;       // 0x8b bit 4
  char name8c[0x10]; // 0x8c
  char name9c[0x20]; // 0x9c
  f32 fbc;
  f32 fc0;
  f32 fc4;  // 0xc4
  i16 inst; // 0xc8, pickup platform instance, -1 when hidden
  u8 padca[0xcc - 0xca];
} TECHNO;

typedef struct TECHNOPROGRESS_s {
  u32 active[1];  // 0x00
  u32 visible[1]; // 0x04
  u32 done[1];    // 0x08
} TECHNOPROGRESS;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

// GLOBAL: LEGOBATMAN 0x0095fb50
static char *Techno_OutputNames[3] = {"Active", "Special Button Down",
                                      "Got Handle"};

typedef struct TECHNOTYPE_s {
  char *name; // 0x00
  u8 pad4[0x14 - 4];
  u8 b14;   // 0x14
  char b15; // 0x15, pickup platform type, -1 for none
  u8 pad16[0xa0 - 0x16];
} TECHNOTYPE;

// GLOBAL: LEGOBATMAN 0x0095fb48
extern TECHNOTYPE **g_unk0095fb48;

extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
extern "C" i16 EdFileReadShort(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
i32 GizmoFileReadName(char *name);

// FUNCTION: LEGOBATMAN 0x005a6ae0
static TECHNOTYPE *Techno_FindTypeUnk005a6ae0(char *name) {
  if (name != NULL && *g_unk0095fb48 != NULL) {
    for (TECHNOTYPE *type = *g_unk0095fb48; type != NULL && type->name != NULL;
         type++) {
      if (!NuStrICmp(name, type->name))
        return type;
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005a6b20
i32 Technos_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  char name[0x40];
  if (world->techno_count == 0) {
    i32 version = EdFileReadInt();
    world->techno_count = EdFileReadInt();
    for (i32 i = 0; i < world->techno_count; i++) {
      EdFileRead(world->technos[i].name, 0x10);
      EdFileReadNuVec(&world->technos[i].position);
      world->technos[i].s7c = EdFileReadShort();
      if (version >= 8 && GizmoFileReadName(name))
        world->technos[i].type = Techno_FindTypeUnk005a6ae0(name);
      if (world->technos[i].type == NULL)
        world->technos[i].type = *g_unk0095fb48;
      if (version >= 2) {
        world->technos[i].b83 = EdFileReadChar();
        EdFileRead(world->technos[i].name9c, EdFileReadInt());
        NuStrCpy(world->technos[i].name8c, world->technos[i].name9c);
        if (version >= 3) {
          world->technos[i].b82 = EdFileReadChar();
          if (version < 6) {
            u8 *p = &world->technos[i].b82;
            if (*p & 1)
              *p = 1;
            else if (*p & 2)
              *p = 2;
            else if (*p & 4)
              *p = 3;
            else if (*p & 8)
              *p = 4;
          }
        } else {
          world->technos[i].b82 = 1;
        }
      }
      if (version >= 4)
        world->technos[i].f6c = EdFileReadFloat();
      else
        world->technos[i].f6c = 1.0f;
      if (version >= 5)
        world->technos[i].i84 = EdFileReadInt();
      else
        world->technos[i].i84 = 0;
      if (version >= 7)
        world->technos[i].fc4 = EdFileReadFloat();
      else
        world->technos[i].fc4 = 100.0f;
      if (world->technos[i].type->b14 != 0xff)
        world->technos[i].b82 = world->technos[i].type->b14;
    }
    return 1;
  }
  return 0;
}

extern "C" i32 NewPlatPickupInst(void *object, i32 type);
extern "C" void PlatInstRotate(i32 index, i32 rotate);

struct PickupTypeView {
  char pad0[0x15];
  char b15;
};
struct PickupTechno {
  char pad0[0x78];
  PickupTypeView *type;
  char pad7c[0xc8 - 0x7c];
  short inst;
  char padca[0xcc - 0xca];
};
struct PickupWorld {
  char pad0[0x51ec];
  PickupTechno *technos;
  i32 count;
};

// FUNCTION: LEGOBATMAN 0x005a6d70
void Techno_InitPickups(PickupWorld *world) {
  if (world->technos != NULL) {
    for (i32 i = 0; i < world->count; i++) {
      if (world->technos[i].type->b15 != -1) {
        world->technos[i].inst =
            NewPlatPickupInst(&world->technos[i], world->technos[i].type->b15);
        PlatInstRotate(world->technos[i].inst, 1);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005a6df0
void *Technos_ReserveBufferSpace(WORLDINFO_s *world) {
  world->technos = NULL;
  world->techno_count = 0;
  if (world->current_level->max_technos > 0) {
    world->buf104.addr = (world->buf104.addr + 0xf) & ~0xfu;
    world->technos = (TECHNO_s *)world->buf104.addr;
    world->buf104.addr += world->current_level->max_technos * sizeof(TECHNO);
  }
  return world->technos;
}

void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" void NewTerrPlatformsOff(void);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
void NuMtxSetRotationY(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
int qrand(void);
// GLOBAL: LEGOBATMAN 0x009ca98c
extern f32 g_unk009ca98c;
// GLOBAL: LEGOBATMAN 0x009f7a44
extern "C" nuvec_s ShadNorm;

// FUNCTION: LEGOBATMAN 0x005a6e40
static void FUN_005a6e40(TECHNO *t) {
  t->v5c = *(nuvec_s *)((char *)t->type + 4);
  NuVecRotateY(&t->v5c, &t->v5c, (u16)t->s7c);
  NuVecAdd(&t->v5c, &t->v5c, &t->position);
  NewTerrPlatformsOff();
  f32 h = GameShadow(NULL, &t->v5c, g_unk009ca98c, -1);
  t->v5c.y = h;
  if (h != 2000000.0f) {
    t->v5c.y = h + 0.005f;
    FindAnglesZX(&ShadNorm, &t->s7e, &t->s80);
  }
  t->f68 = 0.0f;
  t->active = 1;
  t->visible = 1;
  t->b2 = 0;
  t->done = (t->i84 & 2) == 0;
  t->s88 = qrand();
  NuStrCpy(t->name8c, t->name9c);
  t->fbc = 0.0f;
  t->fc0 = 0.0f;
  NuMtxSetRotationY((numtx_s *)t, (u16)t->s7c);
  NuMtxTranslate((numtx_s *)t, &t->position);
}

extern "C" i32 NewPlatPickupInst(void *object, i32 type);
extern "C" void PlatInstRotate(i32 index, i32 rotate);
extern "C" i32 DeletePlatinst(i32 index);

// FUNCTION: LEGOBATMAN 0x005a6f40
void Techno_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo == NULL || gizmo->object == NULL) {
    return;
  }
  TECHNO *t = (TECHNO *)gizmo->object;
  i32 was_visible = t->visible;
  t->visible = visible != 0;
  if (t->type->b15 != -1) {
    if (t->visible && !was_visible) {
      t->inst = NewPlatPickupInst(t, t->type->b15);
      PlatInstRotate(t->inst, 1);
    } else if (!t->visible && was_visible) {
      DeletePlatinst(t->inst);
      t->inst = -1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005a6fe0
void Techno_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo != NULL)
    ((TECHNO *)gizmo->object)->active = active != 0;
}

struct TechnoViewFlags {
  char pad0[0x12];
  u16 flags;
};
struct TechnoViewTech {
  char pad0[0x78];
  TechnoViewFlags *type;
};
struct TechnoViewInfo {
  char pad0[0x13c];
  u8 f13c;
  char pad13d[0x148 - 0x13d];
  u32 f148;
};
struct TechnoViewOwner {
  char pad0[0x24];
  TechnoViewInfo *info;
};
struct TechnoViewExtra {
  char pad0[0x14];
  u8 f14;
};
struct TechnoViewWorld {
  char pad0[0x54];
  TechnoViewOwner *owner;
  char pad58[0x1144 - 0x58];
  TechnoViewExtra *extra;
};

struct Unk5a7010World {
  char pad0[0x51ec];
  TECHNO *ents;
  i32 count;
};
// FUNCTION: LEGOBATMAN 0x005a7010
void FUN_005a7010(Unk5a7010World *world, i32 unused, u32 *mask) {
  if (world) {
    TECHNO *t = world->ents;
    if (t) {
      for (i32 i = 0; i < world->count; i++, t++) {
        FUN_005a6e40(t);
        if (mask && i < 0x20) {
          u32 bit = 1 << (i & 0x1f);
          i32 w = i / 32;
          t->visible = (mask[w + 1] & bit) != 0;
          t->active = (mask[w] & bit) != 0;
          i32 d = ((t->i84 & 2) && !(mask[w + 2] & bit)) ? 0 : 1;
          t->done = d;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005a70e0
i32 Techno_CheckFlag(TechnoViewWorld *world, TechnoViewTech *techno) {
  if (world && techno) {
    u16 flags = techno->type->flags;
    if (flags & 2) {
      if (world->extra && (world->extra->f14 & 0x20))
        return 1;
      return world->owner->info->f13c & 1;
    }
    if (!(flags & 0x80))
      return 1;
    return (world->owner->info->f148 >> 26) & 1;
  }
  return 0;
}

extern f32 g_unk00851344;
f32 NuVecDistSqr(void *a, void *b, void *d);

struct Unk5a7140Ent {
  char pad0[0x50];
  f32 p50[3];
  f32 p5c[3];
  f32 f68;
  char pad6c[0x8b - 0x6c];
  u8 flags8b;
  char pad8c[0xcc - 0x8c];
};
struct Unk5a7140World {
  char pad0[0x51ec];
  Unk5a7140Ent *ents;
  i32 count;
};

// FUNCTION: LEGOBATMAN 0x005a7140
Unk5a7140Ent *FindNearestTechno(Unk5a7140World *world, f32 *pos,
                                TechnoViewWorld *tw, f32 *out) {
  Unk5a7140Ent *res = 0;
  Unk5a7140Ent *e = world->ents;
  f32 d;
  f32 best = g_unk00851344;
  for (i32 i = 0; i < world->count; i++, e++) {
    if (tw != 0) {
      if ((e->flags8b & 2) && (e->flags8b & 1) &&
          *(f32 *)((char *)e + 0x60) != 2000000.0 &&
          Techno_CheckFlag(tw, (TechnoViewTech *)e))
        d = NuVecDistSqr(pos, e->p5c, 0);
      else
        continue;
    } else {
      d = NuVecDistSqr(pos, e->p50, 0);
    }
    if (d < best) {
      best = d;
      res = e;
    }
  }
  if (out != 0)
    *out = best;
  return res;
}

struct Unk5a73d0Special {
  char pad0[0xe];
  u8 active;
  char padf;
};
struct Unk5a73d0SlotA {
  i16 id;
  i8 axis;
  u8 scale;
  u16 angle;
  u16 pad6;
  nuvec_s v;
};
struct Unk5a73d0SlotB {
  i16 id;
  char pad2[6];
  nuvec_s v;
};
struct Unk5a73d0Type {
  char pad0[0x12];
  u16 f12;
  char pad14[0x16 - 0x14];
  i16 id16;
  char pad18[0x1c - 0x18];
  Unk5a73d0SlotA a[4];
  Unk5a73d0SlotB b[2];
};
struct Unk5a73d0PlayerRec {
  char pad0[0x13c];
  u32 f13c;
  char pad140[0x148 - 0x140];
  u32 f148;
};
struct Unk5a73d0PlayerMid {
  char pad0[0x24];
  Unk5a73d0PlayerRec *rec;
};
struct Unk5a73d0Link {
  char pad0[0x14];
  u8 b14;
};
struct Unk5a73d0Player {
  char pad0[0x54];
  Unk5a73d0PlayerMid *mid;
  char pad58[0x1144 - 0x58];
  Unk5a73d0Link *link;
};
struct Unk5a73d0Ent {
  char pad0[0x50];
  nuvec_s p50;
  nuvec_s p5c;
  f32 f68;
  char pad6c[0x78 - 0x6c];
  Unk5a73d0Type *type;
  i16 s7c;
  i16 s7e;
  i16 s80;
  char pad82[0x88 - 0x82];
  i16 s88;
  char pad8a;
  u8 flags8b;
  char pad8c[0xc0 - 0x8c];
  f32 fc0;
  char padc4[0xcc - 0xc4];
};
struct Unk5a73d0World {
  char pad0[0x2b04];
  Unk5a73d0Special *specials;
  char pad2b08[0x51ec - 0x2b08];
  Unk5a73d0Ent *ents;
  i32 count;
};

// GLOBAL: LEGOBATMAN 0x00a96028
extern f32 g_unk00a96028;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern Unk5a73d0Player *g_unk00ab3960;
// GLOBAL: LEGOBATMAN 0x00ab3964
extern Unk5a73d0Player *g_unk00ab3964;

f32 NuFmod(f32 a, f32 b);
f32 NuSinApprox(i32 angle);
void NuMtxSetRotationY(numtx_s *m, i32 a);
void NuMtxTranslate(void *m, nuvec_s *v);
void NuMtxRotateY(void *m, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
i32 NuSpecialDrawAt(Unk5a73d0Special *sp, void *mtx);
i32 NuSpecialDrawAtAlpha(Unk5a73d0Special *sp, void *mtx, f32 alpha);
void NuMtxSetTranslation(void *m, nuvec_s *v);
void NuMtxSetRotationX(void *m, i32 a);
void NuMtxSetRotationY(void *m, i32 a);
void NuMtxSetRotationZ(void *m, i32 a);

// FUNCTION: LEGOBATMAN 0x005a7310
// ent in ecx and index in eax: custom convention, reproduces only as a static
// function with a caller in this file.
static void FUN_005a7310(Unk5a73d0Ent *ent, i32 index, void *mtx) {
  i32 off = index * sizeof(Unk5a73d0SlotA);
  i8 axis = ent->type->a[index].axis;
  char *slot = (char *)ent->type + off;
  if (axis != 0) {
    u16 turn;
    if (axis < 0) {
      turn = -(*(u8 *)(slot + 0x1f) * ent->s88);
    } else {
      turn = *(u8 *)(slot + 0x1f) * ent->s88;
    }
    turn += ent->type->a[index].angle;
    if (ent->type->a[index].axis == 1) {
      NuMtxSetRotationX(mtx, turn);
    } else if (axis == 2) {
      NuMtxSetRotationY(mtx, turn);
    } else {
      NuMtxSetRotationZ(mtx, turn);
    }
    NuMtxTranslate(mtx, &ent->type->a[index].v);
  } else {
    NuMtxSetTranslation(mtx, (nuvec_s *)(slot + 0x24));
  }
  NuMtxRotateY(mtx, (u16)ent->s7c);
  NuMtxTranslate(mtx, &ent->p50);
}
void FloorTarget_Draw(Unk5a73d0World *world, nuvec_s *position, u16 x_rotation,
                      u16 z_rotation, f32 alpha, f32 scale, i32 object0,
                      i32 object1);

static i32 Unk5a73d0_Wants(Unk5a73d0Player *p, Unk5a73d0Ent *ent) {
  if (p == 0)
    return 0;
  u16 flags = ent->type->f12;
  if (flags & 2) {
    if (p->link != 0 && (p->link->b14 & 0x20))
      return 1;
    if (p->mid->rec->f13c & 1)
      return 1;
    return 0;
  }
  if (!(flags & 0x80))
    return 1;
  if (p->mid->rec->f148 & 0x4000000)
    return 1;
  return 0;
}

// STUB: LEGOBATMAN 0x005a73d0
void FUN_005a73d0(Unk5a73d0World *world) {
  Unk5a73d0Ent *ent = world->ents;
  f32 mtx[16];
  f32 pulse;
  i32 n, i, a;
  if (ent == 0)
    return;
  NuFmod(g_unk00a96028, 0.5f);
  pulse =
      NuSinApprox((i32)(NuFmod(g_unk00a96028, 0.5f) * 2.0f * 65536.0)) * 0.15f +
      0.85f;
  for (n = 0; n < world->count; n++, ent++) {
    if (!(ent->flags8b & 2))
      continue;
    for (i = 0; i < 4; i++) {
      if (i != 3 || (ent->flags8b & 0x10)) {
        i32 off = i * sizeof(Unk5a73d0SlotA);
        i16 id = *(i16 *)((char *)ent->type + off + 0x1c);
        if (id != -1 && world->specials[id].active) {
          FUN_005a7310(ent, i, mtx);
          NuSpecialDrawAt(
              &world->specials[*(i16 *)((char *)ent->type + off + 0x1c)], mtx);
          if (i == 3 && (ent->flags8b & 1)) {
            i32 id16 = ent->type->id16;
            if (id16 != -1 && world->specials[id16].active)
              NuSpecialDrawAtAlpha(&world->specials[id16], mtx, pulse);
          }
        }
      }
    }
    for (i = 0; i < 2; i++) {
      i16 id = ent->type->b[i].id;
      if (id != -1 && world->specials[id].active) {
        a = (i32)((1.0 -
                   (NuSinApprox(0x4000 - (i32)(ent->f68 * -32768.0)) + 1.0f) *
                       0.5) *
                  29127.0);
        if (i != 0)
          a = -a;
        NuMtxSetRotationY(mtx, a);
        NuMtxTranslate(mtx, &ent->type->b[i].v);
        NuMtxRotateY(mtx, (u16)ent->s7c);
        NuVecAdd((nuvec_s *)&mtx[12], (nuvec_s *)&mtx[12], &ent->p50);
        NuSpecialDrawAt(&world->specials[ent->type->b[i].id], mtx);
      }
    }
    if (ent->fc0 > 0.0f) {
      if (Unk5a73d0_Wants(g_unk00ab3960, ent) ||
          Unk5a73d0_Wants(g_unk00ab3964, ent)) {
        FloorTarget_Draw(world, &ent->p5c, ent->s7e, ent->s80, ent->fc0, 1.0f,
                         -1, -1);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005a7710
i32 Technos_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_technos;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005a7730
void Technos_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_info,
                       void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_info;
  for (i32 i = 0; i < world->techno_count; i++) {
    if (NuStrLen(world->technos[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->technos[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x005a77a0
char *Techno_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((TECHNO *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x005a77c0
i32 Techno_GetNumOutputs(GIZMO *gizmo) { return 3; }

// FUNCTION: LEGOBATMAN 0x005a77d0
char *Techno_GetOutputName(GIZMO *gizmo, i32 output_index) {
  if ((u32)output_index <= 2)
    return Techno_OutputNames[output_index];
  return "Unknown";
}

// FUNCTION: LEGOBATMAN 0x005a77f0
void *Technos_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(TECHNOPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x005a7810
void Technos_ClearProgress(void *world, void *progress_ptr) {
  TECHNOPROGRESS *progress = (TECHNOPROGRESS *)progress_ptr;
  if (progress != NULL) {
    progress->active[0] = 0xffffffff;
    progress->visible[0] = 0xffffffff;
    progress->done[0] = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005a7830
void Technos_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  TECHNOPROGRESS *progress = (TECHNOPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  Technos_ClearProgress(NULL, progress);
  if (world != NULL && world->technos != NULL) {
    TECHNO *techno = world->technos;
    for (i32 i = 0; i < world->techno_count; i++, techno++) {
      if (i >= 32)
        break;
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      if (!techno->visible)
        progress->visible[word] &= ~bit;
      if (!techno->active)
        progress->active[word] &= ~bit;
      if (techno->done)
        progress->done[word] |= bit;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005a78d0
nuvec_s *Techno_GetPos(GIZMO *gizmo) {
  if (gizmo != NULL && gizmo->object != NULL)
    return &((TECHNO *)gizmo->object)->position;
  return NULL;
}

void Technos_EarlyUpdate(void *world, void *unused, f32 dt);
void Technos_LateUpdate(void *world, void *unused, f32 dt);
void Technos_Draw(void *world, void *unused, f32 dt);
i32 Techno_GetOutput(GIZMO *gizmo, i32 output, i32 b);
void Techno_SetVisibility(GIZMO *gizmo, i32 visible);
void Technos_Reset(void *world, void *unused, void *progress);
void *Technos_ReserveBufferSpace(void *world);
i32 Technos_Load(void *world, void *unused);

// GLOBAL: LEGOBATMAN 0x0095fb5c
i32 techno_gizmotype_id = -1;

struct TechnoFlagView {
  char pad0[0x1418];
  u32 flags;
};

struct GameObject_s;
struct nuvec_s;
i32 StartBigJump(GameObject_s *obj, nuvec_s *dest, i32 mode, f32 height_scale,
                 f32 b, i32 c, i32 d);
void FUN_005a6750(void *a, i32 b);
struct Unk5a78f0Inner {
  char pad0[0x12];
  u8 flags;
};
struct Unk5a78f0Target {
  char pad0[0x5c];
  char pos[12];
  char pad68[0x78 - 0x68];
  Unk5a78f0Inner *inner;
};
struct Unk5a78f0Obj {
  char pad0[0x5a];
  u16 f5a;
  char pad5c[0x9bc - 0x5c];
  Unk5a78f0Target *target;
  char pad9c0[0x9db - 0x9c0];
  i8 b9db;
  char pad9dc[0x9ed - 0x9dc];
  u8 b9ed;
};

// FUNCTION: LEGOBATMAN 0x005a78f0
static void Unk5a78f0(Unk5a78f0Obj *obj) {
  if (obj && obj->b9db == LEGOCONTEXT_TECHNO) {
    Unk5a78f0Target *t = obj->target;
    if (t->inner->flags & 0x80) {
      StartBigJump((GameObject_s *)obj, (nuvec_s *)t->pos, 0, 0.5f, 1.0f, 0, 0);
      return;
    }
    obj->b9ed |= 1;
    obj->b9db = -1;
    if (t->inner->flags & 1) {
      obj->f5a += 0x8000;
    }
    FUN_005a6750(t, 0);
  }
}

struct Unk5a7b30Obj {
  char pad0[0x83];
  u8 kind;
  char pad84[0xb8 - 0x84];
  void *target;
};
struct Unk5a7b30Target {
  char pad0[0x1fc];
  u32 flags;
};

void Technos_FindTgt(char *obj);
i32 NuSpecialGetVisibilityFn(void *sp);

struct Unk5a7970Vt {
  char pad0[0x34];
  char *f34;
};
struct Unk5a7970Gz {
  Unk5a7970Vt *vt;
  char pad4[2];
  u8 type;
};
struct Unk5a7970Anim {
  char pad0[0x12];
  u8 flags12;
  char pad13[0x9e - 0x13];
  i16 sfx;
};
struct Unk5a7970Ent {
  char pad0[0x50];
  nuvec_s pos;
  char pad5c[0x74 - 0x5c];
  f32 f74;
  Unk5a7970Anim *anim;
  char pad7c[0x83 - 0x7c];
  u8 f83;
  u8 f84;
  char pad85[0x8b - 0x85];
  u8 f8b;
  char pad8c[0xb8 - 0x8c];
  Unk5a7970Gz *gz;
};
struct Unk5a7970Obj {
  char pad0[8];
  char packet[0x9bc - 8];
  Unk5a7970Ent *ent;
  char pad9c0[0x9d0 - 0x9c0];
  i16 f9d0;
  char pad9d2[0x9db - 0x9d2];
  i8 f9db;
  char pad9dc[0x112c - 0x9dc];
  void **pad;
};
extern i32 obstacle_gizmotype_id;
extern f32 FRAMETIME;
void PlaySfxById(i32 sfx_id, nuvec_s *position);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
void NewBuzzFrames(void *pad, i32 frames, i32);

// FUNCTION: LEGOBATMAN 0x005a7970
i32 FUN_005a7970(Unk5a7970Obj *obj, i32 anim, f32 *out) {
  if (LEGOCONTEXT_TECHNO != -1 && obj->f9db == LEGOCONTEXT_TECHNO &&
      obj->ent != 0 && anim != -1 && obj->f9d0 == anim &&
      AnimPlaying((ANIMPACKET_s *)obj->packet, anim, 0, 0) != 0) {
    i32 kind = -1;
    Unk5a7970Gz *gz = obj->ent->gz;
    if (gz != 0 && obj->ent->f83 == 3 && gz->type == obstacle_gizmotype_id) {
      kind = *(i32 *)(gz->vt->f34 + 0x18);
    }
    f32 val = obj->ent->f74;
    *out = val;
    if (!(obj->ent->f8b & 0x20)) {
      if (val < 0.0f ? (kind == 0 || (obj->ent->f84 & 1))
                     : (val > 0.0f && kind == 2)) {
        PlaySfxById(obj->ent->anim->sfx, &obj->ent->pos);
        f32 a = *out;
        u32 bits = *(u32 *)&a;
        bits &= 0x7fffffff;
        a = *(f32 *)&bits;
        if (ParticlesPerSecond(a * 2.5, FRAMETIME) > 0) {
          NewBuzzFrames(*obj->pad, 1, 0);
        } else {
          *out = 0.0f;
        }
      }
    }
    if (obj->ent->anim->flags12 & 4) {
      *out = -*out;
    }
    if (*out < -1.0f) {
      *out = -1.0f;
    } else if (*out > 1.0f) {
      *out = 1.0f;
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005a7b30
i32 Unk5a7b30(Unk5a7b30Obj *obj) {
  if (obj) {
    if (obj->target == 0) {
      Technos_FindTgt((char *)obj);
    }
    switch (obj->kind) {
    case 1: {
      Unk5a7b30Target *t = (Unk5a7b30Target *)obj->target;
      if (t && (t->flags & 1) && (t->flags & 0x1000)) {
        return 1;
      }
      break;
    }
    case 2:
      if (NuSpecialGetVisibilityFn(obj->target)) {
        return 1;
      }
      break;
    case 3:
      if (obj->target != 0) {
        return 1;
      }
      break;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005a7bb0
u32 Techno_GetFlag25(TechnoFlagView *t) { return (t->flags >> 25) & 1; }

// FUNCTION: LEGOBATMAN 0x005a82d0
ADDGIZMOTYPE *Technos_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x0095fc00
  static char *name = "Techno";
  // GLOBAL: LEGOBATMAN 0x00a97dc8
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(TECHNOPROGRESS);
  addtype.fns.get_max_gizmos_fn = Technos_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = Technos_AddGizmos;
  addtype.fns.early_update_fn = Technos_EarlyUpdate;
  addtype.fns.late_update_fn = Technos_LateUpdate;
  addtype.fns.draw_fn = Technos_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = Techno_GetGizmoName;
  addtype.fns.get_output_fn = Techno_GetOutput;
  addtype.fns.get_output_name_fn = Techno_GetOutputName;
  addtype.fns.get_num_outputs_fn = Techno_GetNumOutputs;
  addtype.fns.activate_fn = Techno_Activate;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = Techno_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = Techno_GetPos;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = Technos_AllocateProgressData;
  addtype.fns.clear_progress_fn = Technos_ClearProgress;
  addtype.fns.store_progress_fn = Technos_StoreProgress;
  addtype.fns.reset_fn = Technos_Reset;
  addtype.fns.reserve_buffer_space_fn = Technos_ReserveBufferSpace;
  addtype.fns.load_fn = Technos_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  techno_gizmotype_id = type_id;
  return &addtype;
}

// GLOBAL: LEGOBATMAN 0x0095f624
extern GAMECAMERA_s *g_unk0095f624;
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;
// GLOBAL: LEGOBATMAN 0x0095f734
extern u32 g_unk0095f734;
// GLOBAL: LEGOBATMAN 0x00960550
extern u8 g_unk00960550;
// GLOBAL: LEGOBATMAN 0x00960dfc
extern i32 g_unk00960dfc;
// GLOBAL: LEGOBATMAN 0x00961acc
extern i16 g_unk00961acc;
// GLOBAL: LEGOBATMAN 0x00966624
extern i32 g_unk00966624;
// GLOBAL: LEGOBATMAN 0x00a97dbc
extern f32 g_unk00a97dbc[2];

f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void *FUN_005a7dd0(char *obj);
i32 FUN_0073c990(f32 v);
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void KillGameObject(GameObject_s *obj, i32 a, i32 b);
nuvec_s *FUN_00447740(char *ctx, char *obj);
void FUN_00415d00(f32 *pos, i32 a, f32 b);
void AddVariableShotDebrisEffect(i32 effect, f32 *pos, i32 a, i32 b, i32 c);
unsigned __int64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *object);
u8 *Unk_005f40d0(u8 *obj, u64 need, u64 excl, i32 c, i32 b);
void FUN_0062c880(char *obj, i32 item, i32 flag);
char *FUN_0062c4c0(char *obj);
i32 ObjLandReady(char *obj);
void Hint_SetComplete(i32 id);
struct Unk0062bf50;
bool IsUnk0062bf50Clear(Unk0062bf50 *p);

// STUB: LEGOBATMAN 0x005a8400
void FUN_005a8400(char *world, char *obj) {
  i32 ctx = -1;
  if (LEGOCONTEXT_TECHNO == -1)
    return;
  u32 flag21 = (*(u32 *)(obj + 0x1418) >> 21) & 1;
  *(u32 *)(obj + 0x1418) &= 0xffdfffff;
  if (*(i8 *)(obj + 0x9db) == LEGOCONTEXT_TECHNO) {
    if (!(*(u32 *)(obj + 0x1fc) & 0x80)) {
      Unk5a78f0((Unk5a78f0Obj *)obj);
      return;
    }
    char *&t = *(char **)(obj + 0x9bc);
    if (t == 0) {
      *(i8 *)(obj + 0x9db) = (i8)ctx;
      return;
    }
    *(f32 *)(obj + 0x98c) += FRAMETIME;
    f32 dsq = NuVecDistSqr(obj + 0x19c, t + 0x5c, 0);
    f32 rad = *(f32 *)(obj + 0x1dc) + 0.25;
    if (!(t && (*(u8 *)(*(char **)(t + 0x78) + 0x12) & 0x80)) &&
        !(dsq <= rad * rad)) {
      *(i8 *)(obj + 0x9db) = (i8)ctx;
      return;
    }
    if (*(u8 *)(*(char **)(t + 0x78) + 0x12) & 0x80) {
      nuvec_s v;
      v.x = 0.0f;
      v.y = -0.15f;
      v.z = 0.0f;
      NuVecRotateY(&v, &v, *(u16 *)(t + 0x7c));
      NuVecAdd(&v, &v, (nuvec_s *)(t + 0x50));
      *(u16 *)(obj + 0x5a) = *(u16 *)(t + 0x7c);
      switch (*(u8 *)(obj + 0x9d9)) {
      case 0: {
        if (*(f32 *)(obj + 0x98c) < *(f32 *)(obj + 0x998)) {
          f32 r = *(f32 *)(obj + 0x98c) / *(f32 *)(obj + 0x998);
          *(f32 *)(obj + 0x5c) =
              (v.x - *(f32 *)(obj + 0x94c)) * r + *(f32 *)(obj + 0x94c);
          *(f32 *)(obj + 0x64) =
              (v.z - *(f32 *)(obj + 0x954)) * r + *(f32 *)(obj + 0x954);
          *(f32 *)(obj + 0x60) =
              NuSinApprox(FUN_0073c990(r * 32768.0)) * 0.5 +
              ((v.y - *(f32 *)(obj + 0x950)) * r + *(f32 *)(obj + 0x950));
          break;
        }
        *(nuvec_s *)(obj + 0x5c) = v;
        *(i16 *)(obj + 0x9d0) = *(i16 *)(*(char **)(t + 0x78) + 0x10);
        if (!(*(f32 *)(obj + 0x998) + 0.5 < *(f32 *)(obj + 0x98c)))
          break;
        *(u8 *)(obj + 0x9d9) = 1;
      }
      case 1:
        *(nuvec_s *)(obj + 0x5c) = v;
        break;
      }
    }
    char *partner = *(char **)(t + 0xb8);
    if (partner && *(u8 *)(partner + 0x257) == 0) {
      nuvec_s dv;
      f32 dist =
          NuVecDist((nuvec_s *)(t + 0x50), (nuvec_s *)FUN_005a7dd0(t), &dv);
      if (*(f32 *)(t + 0xc4) < dist) {
        nuvec_s *n = FUN_00447740(
            *(char **)((char *)WorldInfo_CurrentlyActive() + 0x2bf8),
            partner + 0x290);
        *(u32 *)(partner + 0x140c) |= 0x1000000;
        AddVariableShotDebrisEffect(
            ((i32 *)*(char **)(world + 0x138 + 8))[g_unk00966624 * 5],
            (f32 *)(partner + 0x80), 1, 0, 0);
        FUN_00415d00((f32 *)(partner + 0x80), 7, 1.0f);
        KillGameObject((GameObject_s *)partner, 4, 0);
        *(nuvec_s *)(partner + 0x1b4) = *n;
        *(f32 *)(partner + 0x1544) = 1.0f;
        *(u32 *)(partner + 0x1414) |= 0x4000000;
        return;
      }
    }
    *(char **)(t + 0x70) = obj;
    *(u8 *)(t + 0x8b) |= 4;
    {
      i32 anim = *(i16 *)(obj + 0x9d0);
      if (*(i32 *)(*(char **)(obj + 0x50) + 0xc + anim * 4) != 0 &&
          AnimPlaying((ANIMPACKET_s *)(obj + 8), anim, 1, 0) == 0)
        return;
    }
    GameAudio_PlaySfx(0xb3, (nuvec_s *)(obj + 0x80), 0, 0);
    if (!(*(u32 *)(*(char **)(obj + 0x112c) + 8) & g_unk0095f734)) {
      if (Techno_CheckFlag((TechnoViewWorld *)obj, (TechnoViewTech *)t) &&
          (*(u8 *)(t + 0x8b) & 1)) {
        FUN_005a6750(t, (i32)obj);
        return;
      }
    }
    if (0.0f < *(f32 *)(t + 0x6c))
      GameCam_Blend(g_unk0095f624, 0.75f, 0.0f, 1);
    Unk5a78f0((Unk5a78f0Obj *)obj);
    return;
  }

  f32 r1 = *(f32 *)(obj + 0x1dc) + 0.25;
  f32 r2 = r1 * 2.5;
  if (IsUnk0062bf50Clear((Unk0062bf50 *)obj)) {
    f32 d;
    char *e =
        (char *)FindNearestTechno((Unk5a7140World *)world, (f32 *)(obj + 0x19c),
                                  (TechnoViewWorld *)obj, &d);
    if (d < r2 * r2) {
      *(u8 *)(e + 0x8b) |= 4;
      *(u32 *)(obj + 0x1418) |= 0x200000;
      u8 fl = *(u8 *)(e + 0x8b);
      if (!(fl & 0x10) && (fl & 4) &&
          (PlayerItems_GetAllCarriedItemFlags((GameObject_s *)obj) & 0x200) &&
          flag21 == 0)
        Unk_005f40d0((u8 *)obj, 0x200, 0, 1, 0);
      if (d < r1 * r1) {
        i32 ok;
        if (*(u8 *)(e + 0x8b) & 0x10)
          ok = Unk5a7b30((Unk5a7b30Obj *)e) != 0;
        else
          ok = (PlayerItems_GetAllCarriedItemFlags((GameObject_s *)obj) &
                0x200) != 0;
        if (ok)
          FUN_0062c880(obj, (i32)e, 0x20);
      }
    }
  }
  if (*(i32 *)(obj + 0xb64) == 0 || *(u8 *)(obj + 0xb82) != 0x20)
    return;
  char *e = FUN_0062c4c0(obj);
  if (e == 0 || *(u8 *)(obj + 0x24d) == 0 || !ObjLandReady(obj))
    return;
  nuvec_s *pe = (nuvec_s *)(e + 0x5c);
  f32 d2 = NuVecDistSqr(obj + 0x19c, pe, 0);
  u8 b8b = *(u8 *)(e + 0x8b);
  u32 mask = g_unk0095f730;
  u8 bit4 = (b8b >> 4) & 1;
  if (bit4 && d2 < r1 * r1 &&
      ((*(u32 *)(*(char **)(obj + 0x112c) + 8) & mask) ||
       *(u8 *)(obj + 0x1420) == 2)) {
    if (Unk5a7b30((Unk5a7b30Obj *)e)) {
      *(i8 *)(obj + 0x9db) = (i8)LEGOCONTEXT_TECHNO;
      *(char **)(obj + 0x9bc) = e;
      *(i16 *)(obj + 0x9d0) = *(i16 *)(*(char **)(e + 0x78) + 0x10);
      if (*(u8 *)(*(char **)(e + 0x78) + 0x12) & 0x80) {
        i16 a = *(u16 *)(obj + 0x1640);
        *(i16 *)(obj + 0x9d0) = a;
        *(u8 *)(obj + 0x9d9) = 0;
        *(f32 *)(obj + 0x998) =
            AnimDuration(*(i16 *)(obj + 0x15b0), a, 0.0f, 0.0f, 1);
        *(f32 *)(obj + 0x94c) = *(f32 *)(obj + 0x5c);
        *(f32 *)(obj + 0x950) = *(f32 *)(obj + 0x60);
        *(f32 *)(obj + 0x954) = *(f32 *)(obj + 0x64);
        *(i16 *)(obj + 0x9ca) = *(i16 *)(*(char **)(obj + 0x9bc) + 0x7c);
      } else {
        *(u8 *)(obj + 0x9d9) = 1;
      }
      *(f32 *)(obj + 0x98c) = 0.0f;
      char *t = *(char **)(obj + 0x9bc);
      *(char **)(t + 0x70) = obj;
      t = *(char **)(obj + 0x9bc);
      *(u16 *)(obj + 0x5a) = *(u16 *)(t + 0x7c);
      if (0.0f < *(f32 *)(t + 0x6c))
        GameCam_Blend(g_unk0095f624, 0.75f, 0.0f, 1);
      i8 b = *(i8 *)(obj + 0x24c);
      if (b == 0 || b == 1)
        g_unk00a97dbc[b] = 0.0f;
      t = *(char **)(obj + 0x9bc);
      *(f32 *)(obj + 0x98c) = 0.0f;
      *(u32 *)(obj + 0x9e4) &= 0xffdfffff;
      if (*(u8 *)(t + 0x82) != 2)
        return;
      if (*(u32 *)(obj + 0x1fc) & 0x80)
        Hint_SetComplete(g_unk00960dfc);
      if (*(u8 *)(*(char **)(e + 0x78) + 0x12) & 0x40)
        return;
      if (!(*(u8 *)(*(char **)(obj + 0x9bc) + 0x84) & 4))
        return;
      *(u32 *)(obj + 0x9e4) |= 0x200000;
      return;
    }
    GameAudio_PlaySfx(0x45, (nuvec_s *)(e + 0x50), 0, 0);
    return;
  }
  if (!(*(u32 *)(*(char **)(obj + 0x112c) + 8) & mask))
    return;
  if (bit4 || !(b8b & 4))
    return;
  if (!(PlayerItems_GetAllCarriedItemFlags((GameObject_s *)obj) & 0x200))
    return;
  u8 *r = Unk_005f40d0((u8 *)obj, 0x200, 0, 1, 1);
  if (r == 0)
    return;
  *(i8 *)(obj + 0x9db) = (i8)g_unk00960550;
  *(u8 *)(obj + 0x9d9) = 7;
  *(u8 **)(obj + 0x9bc) = r;
  *(char **)(obj + 0x9b8) = e;
  *(i16 *)(obj + 0x9d0) = g_unk00961acc;
  *(nuvec_s *)(obj + 0x94c) = *pe;
  *(u16 *)(obj + 0x5a) = *(u16 *)(e + 0x7c);
  f32 dur = AnimDuration(*(i16 *)(obj + 0x15b0), *(i16 *)(obj + 0x9d0), 0.0f,
                         0.0f, 1);
  *(f32 *)(obj + 0x98c) = dur;
  if (!(0.0f < dur))
    *(f32 *)(obj + 0x98c) = 0.5f;
}

// FUNCTION: LEGOBATMAN 0x005a8c80
void Unk_005a8c80(void) {}
