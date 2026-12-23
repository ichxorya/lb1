// batman/unk_00506e80.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005070a0
static void NuVecZeroInline(f32 *v);

// FUNCTION: LEGOBATMAN 0x00506e80
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00506ea0
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x00506ee0
static i16 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x005070b0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x005070d0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00506e80(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[5] = NuFsign(a);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_00506e80(f32 *v, f32 a, i32 i) {
  NuVecZeroInline(v + 80);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_00506ee0(f32 a) { return NuASin(a); }

// FUNCTION: LEGOBATMAN 0x00507070
static i16 NuACos(f32 cos) { return 0x4000 - NuASin(cos); }

// Keeps NuACos alive and static until its caller is known.
i32 Unk_InlineUser_00507070(f32 a, f32 b) { return NuACos(a) + NuACos(b); }

void FUN_00401a28(void *);

struct nuvec_s;
void *AddGameMessage(char *text, nuvec_s *position, float scale,
                     nuvec_s *target_position, float target_scale,
                     unsigned char red, unsigned char green, unsigned char blue,
                     u32 flags, float duration);
extern f32 AreaPickupScale;
extern char g_unk00859b84[];
void FUN_005d4220(void);

struct Obj00507460A {
  char pad0[0x130];
  char *p130;
};
struct Obj00507460B {
  char pad0[0x20];
  char *p20;
};

struct Unk507100Cfg {
  char pad0[0x13c];
  u32 f13c;
};
struct Unk507100Inner {
  char pad0[0x24];
  Unk507100Cfg *c;
};
struct Unk507100Obj {
  char pad0[0x54];
  Unk507100Inner *a;
  char pad1[0x1fc - 0x58];
  u8 f1fc;
  char pad2[0x251 - 0x1fd];
  u8 f251;
  char pad3[0x257 - 0x252];
  u8 f257;
  char pad4[0x1648 - 0x258];
};
extern i32 HIGHGAMEOBJECT;
extern Unk507100Obj *GAMEOBJECT_unk;
extern "C" i32 Player_HasInvincibility(void *object);
extern "C" void ObjHitObj(void *a, void *target, i32 damage, i32 b, i32 c,
                          i32 context);

// FUNCTION: LEGOBATMAN 0x00507100
void FUN_00507100(void) {
  Unk507100Obj *o = GAMEOBJECT_unk;
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
    if (o && (o->f1fc & 1) && o->f257 == 0 && o->f251 == 10 &&
        !(o->a->c->f13c & 0x4000000) && Player_HasInvincibility(o) == 0) {
      ObjHitObj(0, o, 4, 1, 0, 1);
    }
  }
}

// GLOBAL: LEGOBATMAN 0x009ca180
extern u8 **g_unk009ca180;
// GLOBAL: LEGOBATMAN 0x009ca23c
extern GIZMOBLOWUP_s *g_unk507d70_blowups[];
// GLOBAL: LEGOBATMAN 0x009455e4
extern i32 g_unk009455e4;
extern GameObject_s *g_unk507d70_boss;
extern i32 door_gizmotype_id;
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);

// FUNCTION: LEGOBATMAN 0x005071a0
void TheHarbourC_Reset(WORLDINFO_s *world) {
  g_unk507d70_blowups[0] = GizmoBlowUp_FindByName(world, "PS_Drag_BU_B1");
  g_unk507d70_blowups[1] = GizmoBlowUp_FindByName(world, "PS_Drag_BU_B2");
  g_unk507d70_blowups[2] = GizmoBlowUp_FindByName(world, "PS_Torp_BU3");
  g_unk507d70_blowups[3] = GizmoBlowUp_FindByName(world, "PS_Torp_BU4");
  g_unk507d70_blowups[4] = GizmoBlowUp_FindByName(world, "PS_Shoot_BU1");
  g_unk507d70_blowups[5] = GizmoBlowUp_FindByName(world, "PS_Shoot_BU2");
  g_unk009ca180 = (u8 **)GizmoFindByName(world->gizmoSys2b0c, door_gizmotype_id,
                                         "Harbour_C_to_B1");
  g_unk009455e4 = 6;
  g_unk507d70_boss = GetNamedGameObject(world->aiSys2bf8, "boss");
  if (g_unk507d70_blowups[0] != 0 &&
      (*((u8 *)g_unk507d70_blowups[0] + 0xa0) & 1)) {
    g_unk009455e4--;
  }
  if (g_unk507d70_blowups[1] != 0 &&
      (*((u8 *)g_unk507d70_blowups[1] + 0xa0) & 1)) {
    g_unk009455e4--;
  }
  if (g_unk507d70_blowups[2] != 0 &&
      (*((u8 *)g_unk507d70_blowups[2] + 0xa0) & 1)) {
    g_unk009455e4--;
  }
  if (g_unk507d70_blowups[3] != 0 &&
      (*((u8 *)g_unk507d70_blowups[3] + 0xa0) & 1)) {
    g_unk009455e4--;
  }
  if (g_unk507d70_blowups[4] != 0 &&
      (*((u8 *)g_unk507d70_blowups[4] + 0xa0) & 1)) {
    g_unk009455e4--;
  }
  if (g_unk507d70_blowups[5] != 0 &&
      (*((u8 *)g_unk507d70_blowups[5] + 0xa0) & 1)) {
    g_unk009455e4--;
  }
}

// The object a level's message points at.
struct Unk5073f0Sfx {
  char pad0[0x62];
  i16 id62;
};
// GLOBAL: LEGOBATMAN 0x009608a0
extern i32 g_unk009608a0;
// GLOBAL: LEGOBATMAN 0x009ca804
extern Unk5073f0Sfx *g_unk009ca804;
// GLOBAL: LEGOBATMAN 0x009ca808
extern Unk5073f0Sfx *g_unk009ca808;
// GLOBAL: LEGOBATMAN 0x009ca830
extern Unk5073f0Sfx *g_unk009ca830;
// GLOBAL: LEGOBATMAN 0x009ca834
extern Unk5073f0Sfx *g_unk009ca834;
i32 InStory();

// FUNCTION: LEGOBATMAN 0x00507330
void FUN_00507330(void) {
  if (g_unk009ca180 != 0 && *g_unk009ca180 != 0 && g_unk009ca804 != 0 &&
      g_unk009ca808 != 0 && g_unk507d70_boss != 0 &&
      *((u8 *)g_unk507d70_boss + 0x15c7) == 0) {
    if (InStory()) {
      g_unk009608a0 = g_unk009ca804->id62;
    } else {
      g_unk009608a0 = g_unk009ca808->id62;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005073c0
void EvilDocks_C_Reset(WORLDINFO_s *world) {
  g_unk009ca180 = (u8 **)GizmoFindByName(world->gizmoSys2b0c, door_gizmotype_id,
                                         "door_c_to_b1");
}

// FUNCTION: LEGOBATMAN 0x005073f0
void EvilDocks_C_AlwaysUpdate(WORLDINFO_s *world) {
  u8 *o;
  if (g_unk009ca180 != 0 && (o = *g_unk009ca180) != 0 && o[0xfb] != 0 &&
      g_unk009ca830 != 0 && g_unk009ca834 != 0) {
    if (InStory()) {
      g_unk009608a0 = g_unk009ca830->id62;
    } else {
      g_unk009608a0 = g_unk009ca834->id62;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00507460
static void SearchLight_Reticule(Obj00507460B *self, Obj00507460A *o) {
  f32 s;
  if (o->p130 != 0) {
    s = *(f32 *)(o->p130 + 0xb8);
  } else {
    s = AreaPickupScale;
  }
  char *m =
      (char *)AddGameMessage(g_unk00859b84, (nuvec_s *)(self->p20 + 0x5c),
                             s * 2.5, 0, 0.0f, 0xff, 0, 0xff, 0x10c7, 0.0f);
  if (m != 0) {
    m[0x102] = 4;
    *(void **)(m + 0x110) = (void *)FUN_005d4220;
    m[0xf4] = 0xff;
    m[0xf5] = 0x3f;
    m[0xf6] = 0;
  }
}

struct Obj00507520X {
  char pad0[0xe4];
  char *pe4;
  char pad_e8[0x12d - 0xe8];
  i8 b12d;
  char pad_12e[0x13a - 0x12e];
  u16 flags;
};
struct Obj00507520Z {
  char pad0[0x60];
  f32 f60;
};
struct Obj00507520Y {
  char pad0[4];
  u8 b4;
  char pad5[3];
  f32 f8;
  char pad_c[0x40 - 0xc];
  f32 f40;
  char pad_44[0x84 - 0x44];
  char *p84;
};
struct Obj00507520 {
  Obj00507520X *x;
  char pad4[0x1c - 4];
  Obj00507520Y *y;
  char *z;
  void *w;
};
struct BoltSlotFind *Bolt_Find(i32 type, struct nuvec_s *pos, void *owner);

// FUNCTION: LEGOBATMAN 0x00507520
static void SearchLight_UpdateTarget(Obj00507520 *self, Obj00507460A *o) {
  if (self->z == 0 || self->z[0x257] != 0)
    return;
  Obj00507520X *x = self->x;
  if ((x->pe4 != 0 && !(x->flags & 0x80)) ||
      (self->w != 0 && *(i16 *)((char *)self->w + 0x100) == 0)) {
    x->flags |= 2;
    self->x->flags &= 0xffef;
    self->y->f8 = 0.0f;
    self->x->flags |= 0x80;
  } else if (self->x->flags & 0x80) {
    self->x->flags |= 0x10;
    self->w = Bolt_Find(self->x->b12d, 0, 0);
  }
  self->x->pe4 = self->z;
  if (self->w != 0)
    self->y->p84 = self->x->pe4;
  if (self->z != 0 && self->y->p84 != 0) {
    self->y->f40 = *(f32 *)(self->z + 0x60);
    self->y->b4 = 4;
  }
  SearchLight_Reticule((Obj00507460B *)self, o);
}

struct TORPEDOPACKET;
void FreeTorpedoPacket(TORPEDOPACKET **packet);
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x009cebf4
extern Obj00507520Y *g_unk009cebf4;

struct GIZTURRETSYS_s;
struct GIZTURRET_s;
struct TORPEDOPACKET_s;
struct AIAREA_s;
struct GIZAIMESSAGE_s;
struct GIZAIMESSAGESYS_s;

GIZTURRET_s *GizTurret_FindByName(GIZTURRETSYS_s *system, char *name);
AIAREA_s *AISysFindArea(AISYS_s *sys, char *name);
TORPEDOPACKET_s *GetTorpedoPacket(void);
struct GIZOBSTACLE_s *GizObstacle_FindByName(struct GIZOBSTACLESYS_s *sys,
                                             char *name);

// GLOBAL: LEGOBATMAN 0x00ad210c
extern GIZAIMESSAGESYS_s *gizaimessagesys;
// GLOBAL: LEGOBATMAN 0x009cebd8
extern GIZTURRET_s *g_unk009cebd8;
// GLOBAL: LEGOBATMAN 0x009cebdc
extern struct GIZOBSTACLE_s *g_unk009cebdc;
// GLOBAL: LEGOBATMAN 0x009cebe0
extern GIZAIMESSAGE_s *g_unk009cebe0;
// GLOBAL: LEGOBATMAN 0x009cebe4
extern nuhspecial_s g_unk009cebe4;
// GLOBAL: LEGOBATMAN 0x009cebf0
extern AIAREA_s *g_unk009cebf0;

// FUNCTION: LEGOBATMAN 0x00507640
void EvilHarbourA_Reset(WORLDINFO_s *world) {
  g_unk009cebd8 = GizTurret_FindByName(
      *(GIZTURRETSYS_s **)((u8 *)world + 0x47cc), "turret2");
  g_unk009cebdc =
      GizObstacle_FindByName(g_unk00960894->giz_obstacle_sys, "PENG_SILO_1");
  g_unk009cebe0 = CheckGizAIMessage(gizaimessagesys, "Onspotlight", 0);
  g_unk009cebf0 = AISysFindArea(world->aiSys2bf8, "Spot1");
  NuSpecialFind(world->scn140, &g_unk009cebe4, "detect1", 1);
  if (g_unk009cebf4 == 0) {
    g_unk009cebf4 = (Obj00507520Y *)GetTorpedoPacket();
  }
}

struct GIZTURRET_s {
  char pad0[0xe4];
  u32 fe4; // 0xe4, cleared when the turret is shut down
  char pade8[0x13a - 0xe8];
  union {
    u16 flags; // 0x13a
    struct {
      u16 f13a_0 : 1;
      u16 shooting : 1;
      u16 f13a_2 : 3;
      u16 f13a_5 : 1;
    };
  };
};
i32 NuSpecialExistsFn(nuhspecial_s *special);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *special);
// GLOBAL: LEGOBATMAN 0x009cebf8
extern u8 *g_unk009cebf8;
// GLOBAL: LEGOBATMAN 0x009cebfc
extern u8 *g_unk009cebfc;
// FUNCTION: LEGOBATMAN 0x00507700
void EvilHarbourA_Update(WORLDINFO_s *world) {
  if (g_unk009cebf0 != 0 && NuSpecialExistsFn(&g_unk009cebe4)) {
    nuvec_s *pos = NuSpecialGetDrawPos(&g_unk009cebe4);
    *(f32 *)((u8 *)g_unk009cebf0 + 0x10) = pos->x;
    *(f32 *)((u8 *)g_unk009cebf0 + 0x18) = pos->z;
  }
  FUN_00507100();
  if (*(f32 *)((u8 *)g_unk009cebe0 + 0x28) == 1.0f) {
    g_unk009cebf8 = *(u8 **)((u8 *)world->aiSys2bf8 + 0x1698);
  } else if (*(f32 *)((u8 *)g_unk009cebe0 + 0x28) == 2.0f) {
    g_unk009cebf8 = *(u8 **)((u8 *)world->aiSys2bf8 + 0x169c);
  }
  if (*(f32 *)((u8 *)g_unk009cebe0 + 0x28) != 0.0f && !g_unk009cebd8->f13a_5) {
    SearchLight_UpdateTarget((Obj00507520 *)&g_unk009cebd8,
                             (Obj00507460A *)world);
  } else if (g_unk009cebf8 != 0 && g_unk009cebf8[0x257] == 0 &&
             !(g_unk009cebf4->f8 > 5.5f) &&
             (g_unk009cebfc == 0 || *(i16 *)(g_unk009cebfc + 0x100) == 0)) {
    g_unk009cebf4->f8 += FRAMETIME;
    SearchLight_Reticule((Obj00507460B *)&g_unk009cebd8, (Obj00507460A *)world);
  } else {
    g_unk009cebd8->shooting = 0;
    g_unk009cebfc = 0;
    g_unk009cebf8 = 0;
    g_unk009cebd8->fe4 = 0;
    g_unk009cebf4->p84 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005078a0
void EvilHarbourA_End(WORLDINFO_s *world) {
  FreeTorpedoPacket((TORPEDOPACKET **)&g_unk009cebf4);
}

// GLOBAL: LEGOBATMAN 0x009ceb88
extern GIZTURRET_s *g_unk009ceb88;
// GLOBAL: LEGOBATMAN 0x009ceb8c
extern struct GIZOBSTACLE_s *g_unk009ceb8c;
// GLOBAL: LEGOBATMAN 0x009ceb90
extern GIZAIMESSAGE_s *g_unk009ceb90;
// GLOBAL: LEGOBATMAN 0x009ceb94
extern nuhspecial_s g_unk009ceb94;
// GLOBAL: LEGOBATMAN 0x009ceba0
extern AIAREA_s *g_unk009ceba0;
// GLOBAL: LEGOBATMAN 0x009ceba4
extern void *g_unk009ceba4;
// GLOBAL: LEGOBATMAN 0x009cebb0
extern GIZTURRET_s *g_unk009cebb0;
// GLOBAL: LEGOBATMAN 0x009cebb4
extern struct GIZOBSTACLE_s *g_unk009cebb4;
// GLOBAL: LEGOBATMAN 0x009cebb8
extern GIZAIMESSAGE_s *g_unk009cebb8;
// GLOBAL: LEGOBATMAN 0x009cebbc
extern nuhspecial_s g_unk009cebbc;
// GLOBAL: LEGOBATMAN 0x009cebc8
extern AIAREA_s *g_unk009cebc8;
// GLOBAL: LEGOBATMAN 0x009cebcc
extern void *g_unk009cebcc;

// FUNCTION: LEGOBATMAN 0x005078b0
void EvilHarbourB_Reset(WORLDINFO_s *world) {
  g_unk009ceb88 = GizTurret_FindByName(
      *(GIZTURRETSYS_s **)((u8 *)world + 0x47cc), "BEAM_TURR1");
  g_unk009ceb8c =
      GizObstacle_FindByName(g_unk00960894->giz_obstacle_sys, "PUSHSWITCH_3");
  g_unk009ceb90 = CheckGizAIMessage(gizaimessagesys, "Onspotlight1", 0);
  g_unk009ceba0 = AISysFindArea(world->aiSys2bf8, "Spot1");
  NuSpecialFind(world->scn140, &g_unk009ceb94, "detect1", 1);
  if (g_unk009ceba4 == 0) {
    g_unk009ceba4 = GetTorpedoPacket();
  }
  g_unk009cebb0 = GizTurret_FindByName(
      *(GIZTURRETSYS_s **)((u8 *)world + 0x47cc), "BEAM_TERR2");
  g_unk009cebb4 =
      GizObstacle_FindByName(g_unk00960894->giz_obstacle_sys, "PUSHSWITCH_4");
  g_unk009cebb8 = CheckGizAIMessage(gizaimessagesys, "Onspotlight2", 0);
  g_unk009cebc8 = AISysFindArea(world->aiSys2bf8, "Spot2");
  NuSpecialFind(world->scn140, &g_unk009cebbc, "detect2", 1);
  if (g_unk009cebcc == 0) {
    g_unk009cebcc = GetTorpedoPacket();
  }
}

// GLOBAL: LEGOBATMAN 0x009ceba8
extern u8 *g_unk009ceba8;
// GLOBAL: LEGOBATMAN 0x009cebac
extern u8 *g_unk009cebac;
// GLOBAL: LEGOBATMAN 0x009cebd0
extern u8 *g_unk009cebd0;
// GLOBAL: LEGOBATMAN 0x009cebd4
extern u8 *g_unk009cebd4;

// FUNCTION: LEGOBATMAN 0x00507a20
void EvilHarbourB_Update(WORLDINFO_s *world) {
  if (g_unk009ceba0 != 0 && NuSpecialExistsFn(&g_unk009ceb94)) {
    nuvec_s *pos = NuSpecialGetDrawPos(&g_unk009ceb94);
    *(f32 *)((u8 *)g_unk009ceba0 + 0x10) = pos->x;
    *(f32 *)((u8 *)g_unk009ceba0 + 0x18) = pos->z;
  }
  if (g_unk009cebc8 != 0 && NuSpecialExistsFn(&g_unk009cebbc)) {
    nuvec_s *pos = NuSpecialGetDrawPos(&g_unk009cebbc);
    *(f32 *)((u8 *)g_unk009cebc8 + 0x10) = pos->x;
    *(f32 *)((u8 *)g_unk009cebc8 + 0x18) = pos->z;
  }
  FUN_00507100();
  if (*(f32 *)((u8 *)g_unk009ceb90 + 0x28) == 1.0f) {
    g_unk009ceba8 = *(u8 **)((u8 *)world->aiSys2bf8 + 0x1698);
  } else if (*(f32 *)((u8 *)g_unk009ceb90 + 0x28) == 2.0f) {
    g_unk009ceba8 = *(u8 **)((u8 *)world->aiSys2bf8 + 0x169c);
  }
  if (*(f32 *)((u8 *)g_unk009cebb8 + 0x28) == 1.0f) {
    g_unk009cebd0 = *(u8 **)((u8 *)world->aiSys2bf8 + 0x1698);
  } else if (*(f32 *)((u8 *)g_unk009cebb8 + 0x28) == 2.0f) {
    g_unk009cebd0 = *(u8 **)((u8 *)world->aiSys2bf8 + 0x169c);
  }

  if (*(f32 *)((u8 *)g_unk009ceb90 + 0x28) != 0.0f &&
      !(g_unk009ceb88->flags & 0x20)) {
    SearchLight_UpdateTarget((Obj00507520 *)&g_unk009ceb88,
                             (Obj00507460A *)world);
    *(u32 *)((u8 *)g_unk009ceb8c + 0xc8) &= ~1;
  } else if (g_unk009ceba8 != 0 && g_unk009ceba8[0x257] == 0 &&
             (g_unk009ceba4 == 0 ||
              !(((Obj00507520Y *)g_unk009ceba4)->f8 > 5.5f)) &&
             (g_unk009cebac == 0 || *(i16 *)(g_unk009cebac + 0x100) != 0)) {
    ((Obj00507520Y *)g_unk009ceba4)->f8 += FRAMETIME;
    SearchLight_Reticule((Obj00507460B *)&g_unk009ceb88, (Obj00507460A *)world);
  } else {
    ((Obj00507520Y *)g_unk009ceba4)->p84 = 0;
    g_unk009ceb88->flags &= ~2;
    *(u32 *)((u8 *)g_unk009ceb8c + 0xc8) |= 1;
    g_unk009ceba8 = 0;
    g_unk009cebac = 0;
  }

  if (*(f32 *)((u8 *)g_unk009cebb8 + 0x28) != 0.0f &&
      !(g_unk009cebb0->flags & 0x20)) {
    SearchLight_UpdateTarget((Obj00507520 *)&g_unk009cebb0,
                             (Obj00507460A *)world);
    *(u32 *)((u8 *)g_unk009cebb4 + 0xc8) &= ~1;
  } else if (g_unk009cebd0 != 0 && g_unk009cebd0[0x257] == 0 &&
             !(((Obj00507520Y *)g_unk009cebcc)->f8 > 5.5f) &&
             (g_unk009cebd4 == 0 || *(i16 *)(g_unk009cebd4 + 0x100) != 0)) {
    ((Obj00507520Y *)g_unk009cebcc)->f8 += FRAMETIME;
    SearchLight_Reticule((Obj00507460B *)&g_unk009cebb0, (Obj00507460A *)world);
  } else {
    ((Obj00507520Y *)g_unk009cebcc)->p84 = 0;
    g_unk009cebb0->flags &= ~2;
    *(u32 *)((u8 *)g_unk009cebb4 + 0xc8) |= 1;
    g_unk009cebd0 = 0;
    g_unk009cebd4 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00507d50
void EvilHarbourB_End(void *) {
  FUN_00401a28((void *)0x9ceba4);
  FUN_00401a28((void *)0x9cebcc);
}

struct Unk507d70Anim {
  char pad0[0x50];
  u32 f50;
};

i32 NuSpecialExistsFn(nuhspecial_s *special);
Unk507d70Anim *NuSpecialGetInstAnim(nuhspecial_s *special);
void NuSpecialSetVisibility(nuhspecial_s *special, i32 visible);

// A searchlight turret of the harbour boss fight, 0x28 bytes.
struct Unk507d70Turret {
  GIZTURRET_s *turret;       // 0x00
  u32 unknown_04;            // 0x04
  GIZAIMESSAGE_s *spotlight; // 0x08
  nuhspecial_s detect;       // 0x0c
  AIAREA_s *area;            // 0x18
  TORPEDOPACKET_s *packet;   // 0x1c
  u32 unknown_20[2];         // 0x20
};

// GLOBAL: LEGOBATMAN 0x009ceaf0
extern Unk507d70Turret g_unk507d70_turrets[3];
// GLOBAL: LEGOBATMAN 0x009ceaf0
extern GIZTURRET_s *g_unk507d70_turret1;
// GLOBAL: LEGOBATMAN 0x009ceaf8
extern GIZAIMESSAGE_s *g_unk507d70_spotlight1;
// GLOBAL: LEGOBATMAN 0x009ceafc
extern nuhspecial_s g_unk507d70_detect1;
// GLOBAL: LEGOBATMAN 0x009ceb08
extern AIAREA_s *g_unk507d70_area1;
// GLOBAL: LEGOBATMAN 0x009ceb0c
extern TORPEDOPACKET_s *g_unk507d70_packet1;
// GLOBAL: LEGOBATMAN 0x009ceb18
extern GIZTURRET_s *g_unk507d70_turret2;
// GLOBAL: LEGOBATMAN 0x009ceb20
extern GIZAIMESSAGE_s *g_unk507d70_spotlight2;
// GLOBAL: LEGOBATMAN 0x009ceb24
extern nuhspecial_s g_unk507d70_detect2;
// GLOBAL: LEGOBATMAN 0x009ceb30
extern AIAREA_s *g_unk507d70_area2;
// GLOBAL: LEGOBATMAN 0x009ceb34
extern TORPEDOPACKET_s *g_unk507d70_packet2;
// GLOBAL: LEGOBATMAN 0x009ceb40
extern GIZTURRET_s *g_unk507d70_turret3;
// GLOBAL: LEGOBATMAN 0x009ceb48
extern GIZAIMESSAGE_s *g_unk507d70_spotlight3;
// GLOBAL: LEGOBATMAN 0x009ceb4c
extern nuhspecial_s g_unk507d70_detect3;
// GLOBAL: LEGOBATMAN 0x009ceb58
extern AIAREA_s *g_unk507d70_area3;
// GLOBAL: LEGOBATMAN 0x009ceb5c
extern TORPEDOPACKET_s *g_unk507d70_packet3;
// GLOBAL: LEGOBATMAN 0x009ca300
extern nuhspecial_s g_unk507d70_beams[3];
// GLOBAL: LEGOBATMAN 0x009ca324
extern nuhspecial_s g_unk507d70_searchlights[3];
// GLOBAL: LEGOBATMAN 0x009ceb68
extern Unk507d70Anim *g_unk507d70_anims[3];
// GLOBAL: LEGOBATMAN 0x009c9fd0
extern GameObject_s *g_unk507d70_boss;
// GLOBAL: LEGOBATMAN 0x009ceb7c
extern i32 g_unk507d70_boss_state;
// GLOBAL: LEGOBATMAN 0x009ceb80
extern AIAREA_s *g_unk507d70_boss_area;
// GLOBAL: LEGOBATMAN 0x009ceb84
extern GIZAIMESSAGE_s *g_unk507d70_attack_message;

// FUNCTION: LEGOBATMAN 0x00507d70
void EvilHarbourC_Reset(WORLDINFO_s *world) {
  g_unk507d70_turret1 = GizTurret_FindByName(
      *(GIZTURRETSYS_s **)((u8 *)world + 0x47cc), "turret1");
  g_unk507d70_spotlight1 =
      CheckGizAIMessage(gizaimessagesys, "Onspotlight1", 0);
  g_unk507d70_area1 = AISysFindArea(world->aiSys2bf8, "Spot1");
  NuSpecialFind(world->scn140, &g_unk507d70_detect1, "detect1", 1);
  if (g_unk507d70_packet1 == 0) {
    g_unk507d70_packet1 = GetTorpedoPacket();
  }
  g_unk507d70_turret2 = GizTurret_FindByName(
      *(GIZTURRETSYS_s **)((u8 *)world + 0x47cc), "turret4");
  g_unk507d70_spotlight2 =
      CheckGizAIMessage(gizaimessagesys, "Onspotlight2", 0);
  g_unk507d70_area2 = AISysFindArea(world->aiSys2bf8, "Spot2");
  NuSpecialFind(world->scn140, &g_unk507d70_detect2, "detect2", 1);
  if (g_unk507d70_packet2 == 0) {
    g_unk507d70_packet2 = GetTorpedoPacket();
  }
  g_unk507d70_turret3 = GizTurret_FindByName(
      *(GIZTURRETSYS_s **)((u8 *)world + 0x47cc), "turret3");
  g_unk507d70_spotlight3 =
      CheckGizAIMessage(gizaimessagesys, "Onspotlight3", 0);
  g_unk507d70_area3 = AISysFindArea(world->aiSys2bf8, "Spot3");
  NuSpecialFind(world->scn140, &g_unk507d70_detect3, "detect3", 1);
  if (g_unk507d70_packet3 == 0) {
    g_unk507d70_packet3 = GetTorpedoPacket();
  }
  g_unk507d70_boss = GetNamedGameObject(world->aiSys2bf8, "boss");
  NuSpecialFind(world->scn140, &g_unk507d70_beams[0], "beam1", 0);
  NuSpecialFind(world->scn140, &g_unk507d70_beams[1], "beam2", 0);
  NuSpecialFind(world->scn140, &g_unk507d70_beams[2], "beam3", 0);
  NuSpecialFind(world->scn140, &g_unk507d70_searchlights[0], "searchlight1", 0);
  NuSpecialFind(world->scn140, &g_unk507d70_searchlights[1], "searchlight2", 0);
  NuSpecialFind(world->scn140, &g_unk507d70_searchlights[2], "searchlight3", 0);
  if (NuSpecialExistsFn(&g_unk507d70_searchlights[0])) {
    g_unk507d70_anims[0] = NuSpecialGetInstAnim(&g_unk507d70_searchlights[0]);
  }
  if (NuSpecialExistsFn(&g_unk507d70_searchlights[1])) {
    g_unk507d70_anims[1] = NuSpecialGetInstAnim(&g_unk507d70_searchlights[1]);
  }
  if (NuSpecialExistsFn(&g_unk507d70_searchlights[2])) {
    g_unk507d70_anims[2] = NuSpecialGetInstAnim(&g_unk507d70_searchlights[2]);
  }
  if (g_unk507d70_boss != 0) {
    g_unk507d70_boss_state = *(i8 *)((u8 *)g_unk507d70_boss + 0x15c7);
  } else {
    g_unk507d70_boss_state = 1;
  }
  g_unk507d70_blowups[0] = GizmoBlowUp_FindByName(world, "panel_blowup4");
  g_unk507d70_blowups[1] = GizmoBlowUp_FindByName(world, "panel_blowup5");
  g_unk507d70_blowups[2] = GizmoBlowUp_FindByName(world, "panel_blowup6");
  g_unk507d70_blowups[3] = GizmoBlowUp_FindByName(world, "boss_blowup1");
  Unk507d70Anim **anim = g_unk507d70_anims;
  Unk507d70Turret *turret = g_unk507d70_turrets;
  for (nuhspecial_s *beam = g_unk507d70_beams;
       (i32)beam < (i32)(g_unk507d70_beams + 3); beam++, turret++, anim++) {
    if (turret->turret != 0 && NuSpecialExistsFn(&turret->detect) &&
        NuSpecialExistsFn(beam) && *anim != 0) {
      NuSpecialSetVisibility(&turret->detect, 0);
      NuSpecialSetVisibility(beam, 0);
      turret->turret->flags &= 0xfffd;
      turret->turret->fe4 = 0;
      (*anim)->f50 &= 0xfffffffe;
    }
  }
  g_unk507d70_boss_area = AISysFindArea(world->aiSys2bf8, "BossArea");
  g_unk507d70_attack_message =
      CheckGizAIMessage(gizaimessagesys, "AttackBoss", 0);
}

struct CHEAT_s;
i32 Cheat_IsOn(CHEAT_s *cheat);
i32 NuSpecialGetVisibilityFn(nuhspecial_s *special);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *special);

struct Unk5081e0Player {
  char pad0[0x114c];
  char *f114c; // 0x114c
  char pad1150[0x15b0 - 0x1150];
  u16 f15b0; // 0x15b0
};
struct Unk5081e0Message {
  char pad0[0x28];
  f32 state; // 0x28
};
struct Unk5081e0Blowup {
  char pad0[0xa0];
  u32 flags; // 0xa0
};
struct Unk5081e0Area {
  char pad0[0x10];
  f32 x; // 0x10
  f32 unknown_14;
  f32 z; // 0x18
};
struct Unk5081e0Ai {
  char pad0[0x1698];
  i32 f1698;
  i32 f169c;
};
struct Unk5081e0World {
  char pad0[0x130];
  char *f130; // 0x130, +0xb8 is a scale
  char pad134[0x2bf8 - 0x134];
  Unk5081e0Ai *ai; // 0x2bf8
};
struct Unk5081e0Entry {      // 0x28 bytes at 0x9ceaf0
  GIZTURRET_s *turret;       // 0x00
  u32 unknown_04;            // 0x04
  Unk5081e0Message *message; // 0x08
  nuhspecial_s detect;       // 0x0c
  Unk5081e0Area *area;       // 0x18
  Obj00507520Y *packet;      // 0x1c
  char *target;              // 0x20
  void *spotlight_light;     // 0x24
};
struct Unk5081e0Anim {
  char pad0[0x50];
  u32 flags;
};

// GLOBAL: LEGOBATMAN 0x009ceaf0
extern Unk5081e0Entry g_unk5081e0_entries[3];
// GLOBAL: LEGOBATMAN 0x009ceb84
extern Unk5081e0Message *g_unk5081e0_attack_message;
// GLOBAL: LEGOBATMAN 0x009ca248
extern Unk5081e0Blowup *g_unk5081e0_boss_blowup;
// GLOBAL: LEGOBATMAN 0x009ca23c
extern Unk5081e0Blowup *g_unk5081e0_blowups[3];
// GLOBAL: LEGOBATMAN 0x009ceb68
extern Unk5081e0Anim *g_unk5081e0_anims[3];
// GLOBAL: LEGOBATMAN 0x009ca300
extern nuhspecial_s g_unk5081e0_lights[6]; // beams, then searchlights
// GLOBAL: LEGOBATMAN 0x00ab3960
extern Unk5081e0Player *g_unk5081e0_players[8];
// GLOBAL: LEGOBATMAN 0x00936474
extern u16 g_unk00936474;
// GLOBAL: LEGOBATMAN 0x009371d0
extern CHEAT_s g_unk009371d0;

// STUB: LEGOBATMAN 0x005081e0
void EvilHarbourC_Update(Unk5081e0World *world) {
  FUN_00507100();
  void *message = 0;
  if (g_unk507d70_boss != 0) {
    g_unk507d70_boss_state = *(i8 *)((u8 *)g_unk507d70_boss + 0x15c7);
  } else {
    g_unk507d70_boss_state = 1;
  }
  Unk5081e0Player **player = g_unk5081e0_players;
  Unk5081e0Entry *entry = g_unk5081e0_entries;
  for (i32 index = 0; index < 3; index++, entry++) {
    nuhspecial_s *beam = &g_unk5081e0_lights[index];
    nuhspecial_s *searchlight = &g_unk5081e0_lights[index + 3];
    if (g_unk507d70_boss_state <= 1) {
      Unk5081e0Player *p = *player;
      if (p != 0 && p->f114c != 0 && *p->f114c != 0 &&
          p->f15b0 != g_unk00936474 && !Cheat_IsOn(&g_unk009371d0)) {
        *(*player)->f114c = 0;
      }
      if (!(g_unk5081e0_anims[index]->flags & 1)) {
        g_unk5081e0_anims[index]->flags |= 1;
      }
      if (!NuSpecialGetVisibilityFn(beam)) {
        NuSpecialSetVisibility(beam, 1);
      }
      if (!NuSpecialGetVisibilityFn(searchlight)) {
        NuSpecialSetVisibility(searchlight, 1);
      }
      if (!NuSpecialGetVisibilityFn(&entry->detect)) {
        NuSpecialSetVisibility(&entry->detect, 1);
      }
      Unk5081e0Blowup *blowup = g_unk5081e0_boss_blowup;
      if (blowup != 0 && (blowup->flags & 0x800000)) {
        f32 scale;
        if (world->f130 != 0) {
          scale = *(f32 *)(world->f130 + 0xb8);
        } else {
          scale = AreaPickupScale;
        }
        message =
            AddGameMessage(g_unk00859b84, (nuvec_s *)((u8 *)blowup + 0x40),
                           scale * 2.5, 0, 0.0f, 0xff, 0, 0xff, 0x10c7, 0.0f);
      }
      if (message != 0) {
        ((char *)message)[0x102] = 4;
        *(void **)((char *)message + 0x110) = (void *)FUN_005d4220;
        ((char *)message)[0xf4] = 0xff;
        ((char *)message)[0xf5] = 0x3f;
        ((char *)message)[0xf6] = 0;
      }
      if (entry->area != 0 && NuSpecialExistsFn(&entry->detect)) {
        nuvec_s *position = NuSpecialGetDrawPos(&entry->detect);
        entry->area->x = position->x;
        entry->area->z = position->z;
      }
      Unk5081e0Message *spotlight = entry->message;
      if (spotlight->state == 1.0f) {
        entry->target = (char *)world->ai->f1698;
      } else if (spotlight->state == 2.0f) {
        entry->target = (char *)world->ai->f169c;
      }
      if (spotlight->state != 0.0f) {
        if (entry->turret != 0 && !(entry->turret->flags & 0x20)) {
          SearchLight_UpdateTarget((Obj00507520 *)entry, (Obj00507460A *)world);
          goto after;
        }
      }
      if (entry->target != 0 && entry->target[0x257] == 0 &&
          (entry->packet == 0 || !(entry->packet->f8 > 5.5f)) &&
          (entry->spotlight_light == 0 ||
           *(i16 *)((char *)entry->spotlight_light + 0x100) != 0)) {
        entry->packet->f8 += FRAMETIME;
        Unk5081e0Message *attack = g_unk5081e0_attack_message;
        if ((attack->state == 1.0f && (i32)entry->target == world->ai->f1698) ||
            (attack->state == 2.0f && (i32)entry->target == world->ai->f169c)) {
          *(void **)((char *)entry->packet + 0x84) = g_unk5081e0_boss_blowup;
          entry->packet->b4 = 1;
        } else {
          SearchLight_Reticule((Obj00507460B *)entry, (Obj00507460A *)world);
        }
      } else {
        *(void **)((char *)entry->packet + 0x84) = 0;
        entry->turret->flags &= 0xfffd;
        *(void **)((char *)entry->packet + 0x84) = 0;
        entry->target = 0;
        entry->spotlight_light = 0;
      }
    after:
      Unk5081e0Blowup *boss_blowup = g_unk5081e0_boss_blowup;
      if (boss_blowup != 0 && (boss_blowup->flags & 0x800)) {
        if (g_unk507d70_boss != 0) {
          ObjHitObj(0, g_unk507d70_boss, 1, 1, 1, 1);
          g_unk5081e0_boss_blowup->flags &= 0xfffff7ff;
          entry->turret->fe4 = 0;
          entry->turret->flags &= 0xfffd;
          *(void **)((char *)entry->packet + 0x84) = 0;
        }
      }
      player++;
    } else {
      Unk5081e0Blowup *blowup = g_unk5081e0_blowups[index];
      if (blowup != 0 && (blowup->flags & 0x800) && g_unk507d70_boss != 0) {
        ObjHitObj(0, g_unk507d70_boss, 1, 1, 1, 1);
        g_unk5081e0_blowups[index]->flags &= 0xfffff7ff;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005086f0
void EvilHarbourC_End(void *) {
  FUN_00401a28((void *)0x9ceb0c);
  FUN_00401a28((void *)0x9ceb34);
  FUN_00401a28((void *)0x9ceb5c);
}

extern GIZTURRET_s *g_unk009ceaf0;
extern void *g_unk009ceb0c;
extern GIZTURRET_s *g_unk009ceb18;
extern void *g_unk009ceb34;
extern GIZTURRET_s *g_unk009ceb40;
extern void *g_unk009ceb5c;

// FUNCTION: LEGOBATMAN 0x00508720
void *GetTurretTorpedoPacket() {
  if (g_unk009cebd8 != 0 && (g_unk009cebd8->flags & 2) && g_unk009cebf4 != 0) {
    return g_unk009cebf4;
  }
  if (g_unk009ceb88 != 0 && (g_unk009ceb88->flags & 2) && g_unk009ceba4 != 0) {
    return g_unk009ceba4;
  }
  if (g_unk009cebb0 != 0 && (g_unk009cebb0->flags & 2) && g_unk009cebcc != 0) {
    return g_unk009cebcc;
  }
  if (g_unk009ceaf0 != 0 && (g_unk009ceaf0->flags & 2) && g_unk009ceb0c != 0) {
    return g_unk009ceb0c;
  }
  if (g_unk009ceb18 != 0 && (g_unk009ceb18->flags & 2) && g_unk009ceb34 != 0) {
    return g_unk009ceb34;
  }
  if (g_unk009ceb40 != 0 && (g_unk009ceb40->flags & 2) && g_unk009ceb5c != 0) {
    return g_unk009ceb5c;
  }
  return 0;
}

struct Unk508840Table {
  char pad0[0x244];
  char *base244;
};
struct Unk508840Entry {
  char pad0[0x38];
  Unk508840Table *f38;
};
struct Unk508840Cfg {
  char pad0[0xc8];
  u32 fc8;
};
struct Unk508840Player {
  char pad0[0x1fc];
  u32 f1fc;
  char pad200[0x278 - 0x200];
  u64 f278;
};
extern Unk508840Cfg *g_unk009ca128;
extern Unk508840Entry *g_unk009ca160;
extern Unk508840Player *g_unk00ab3960[8];

// FUNCTION: LEGOBATMAN 0x005087f0
void NastySewersA_Reset(WORLDINFO_s *world) {
  g_unk009ca128 =
      (Unk508840Cfg *)GizObstacle_FindByName(world->giz_obstacle_sys, "WD1");
  g_unk009ca160 = (Unk508840Entry *)AISysFindArea(world->aiSys2bf8, "Jammin");
}

// FUNCTION: LEGOBATMAN 0x00508840
i32 NastySewersA_DiscoOn() {
  if (g_unk009ca128 != 0 && g_unk009ca160 != 0 && (g_unk009ca128->fc8 & 1)) {
    Unk508840Entry *e = g_unk009ca160;
    for (Unk508840Player **pp = g_unk00ab3960;
         (i32)pp < (i32)(g_unk00ab3960 + 8); pp++) {
      Unk508840Player *p = *pp;
      if (p != 0 && (p->f1fc & 0x1000)) {
        if ((1ULL << (((char *)e - e->f38->base244) >> 6)) & p->f278) {
          return 1;
        }
      }
    }
  }
  return 0;
}
