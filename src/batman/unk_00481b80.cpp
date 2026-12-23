// batman/unk_00481b80.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include <string.h>

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00481b80
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00481b80(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct Special00481d70 {
  int a, b, c;
};
struct World00481d70 {
  char pad0[0x140];
  void *scn140;
};
extern World00481d70 *WORLD;
int NuSpecialFind(void *scene, Special00481d70 *out, char *name, i32 flags);
int NuSpecialExistsFn(Special00481d70 *sp);
void NuSpecialSetVisibility(Special00481d70 *special, i32 visible);

// FUNCTION: LEGOBATMAN 0x00481d70
void GizAction_SetVisibility(void *a, void *b, char **args, i32 count) {
  i32 visible = 1;
  Special00481d70 special;
  memset(&special, 0, sizeof(special));
  for (i32 i = 0; i < count; i++) {
    char *s = NuStrIStr(args[i], "name=");
    if (s != 0) {
      s += NuStrLen("name=");
      NuSpecialFind(WORLD->scn140, &special, s, 1);
    } else if (NuStrIStr(args[i], "FALSE") != 0) {
      visible = 0;
    }
  }
  if (NuSpecialExistsFn(&special) != 0)
    NuSpecialSetVisibility(&special, visible);
}

i32 GizmoGetTypeIDByName(void *gizmo_sys, char *name);
void *GizmoFindByName(void *gizmo_sys, i32 type_id, char *name);
void GizmoSetVisibility(void *gizmo_sys, void *gizmo, i32 visible, i32 a);

// FUNCTION: LEGOBATMAN 0x00481e60
void GizAction_SetGizmoVisibility(void **sys, void *b, char **args, i32 count) {
  i32 i = 0;
  char *name = 0;
  i32 visible = 1;
  i32 type_id = -1;
  for (; i < count; i++) {
    char *s = NuStrIStr(args[i], "name=");
    if (s != 0) {
      name = s + NuStrLen("name=");
    } else if ((s = NuStrIStr(args[i], "type=")) != 0) {
      s += NuStrLen("name=");
      type_id = GizmoGetTypeIDByName(*sys, s);
    } else if (NuStrIStr(args[i], "FALSE") != 0) {
      visible = 0;
    }
  }
  if (name != 0) {
    void *gizmo = GizmoFindByName(*sys, type_id, name);
    if (gizmo != 0)
      GizmoSetVisibility(*sys, gizmo, visible, 1);
  }
}

void GizmoActivate(void *gizmo_sys, void *gizmo, i32 active, i32 b);

struct Entry00482180 {
  char pad0[0xa];
  u16 bit0 : 1;
  u16 bit1 : 1;
  u16 pad1 : 6;
  u16 bit8 : 1;
  u16 pad2 : 7;
  char pad3[0x1c - 0xc];
  char *name;
};
struct List00482180 {
  int a;
  int count;
  char *entries;
};

struct Entry00481fa0 {
  char pad0[0x17];
  u8 id;
  u16 f0 : 1;
  u16 f1 : 1;
  u16 f2 : 1;
  u16 f3 : 1;
  u16 f4 : 3;
  u16 f7 : 1;
  char pad1a[0x2c - 0x1a];
};
struct List00481fa0 {
  Entry00481fa0 *first;
  int b;
  int count;
};
struct World00481fa0 {
  char pad0[0x5220];
  List00481fa0 *list;
};
struct WORLDINFO_s;
struct Unk_WorldInfo5220Entry;
Unk_WorldInfo5220Entry *GizmoPickup_FindByName(WORLDINFO_s *world, char *name);
i32 NuAToI(const char *s);

// FUNCTION: LEGOBATMAN 0x00481fa0
void GizAction_SetPickupVisibility(void *flow, void *box, char **params,
                                   i32 count) {
  i32 i;
  i32 id = -1;
  i32 visible = 1;
  Entry00481fa0 *pickup = NULL;
  for (i = 0; i < count; ++i) {
    char *value = NuStrIStr(params[i], "name=");
    if (value != NULL) {
      value += NuStrLen("name=");
      pickup =
          (Entry00481fa0 *)GizmoPickup_FindByName((WORLDINFO_s *)WORLD, value);
    } else if ((value = NuStrIStr(params[i], "id=")) != NULL) {
      value += NuStrLen("id") + 1;
      id = NuAToI(value);
    } else if (NuStrIStr(params[i], "FALSE") != NULL) {
      visible = 0;
    }
  }
  if (pickup != NULL) {
    pickup->f1 = visible;
    pickup->f2 = visible;
    pickup->f7 = visible;
    return;
  }
  if (id < 0) {
    return;
  }
  pickup = ((World00481fa0 *)WORLD)->list->first;
  for (i = 0; pickup != NULL && i < ((World00481fa0 *)WORLD)->list->count;
       ++i, ++pickup) {
    if (pickup->f3 == 0 && pickup->id == id) {
      pickup->f1 = visible;
      pickup->f2 = visible;
      pickup->f7 = visible;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00482180
void GizAction_TurnOnFlowBox(List00482180 *list, void *b, char **args,
                             i32 count) {
  i32 i = 0;
  char *name = 0;
  i32 flag = 1;
  i32 complete = 0;
  for (; i < count; i++) {
    char *s = NuStrIStr(args[i], "name=");
    if (s != 0) {
      name = s + NuStrLen("name") + 1;
    } else if (NuStrICmp(args[i], "FALSE") == 0) {
      flag = 0;
    } else if (NuStrICmp(args[i], "Complete") == 0) {
      complete = 1;
    }
  }
  if (list != 0 && name != 0) {
    for (i32 j = 0; j < list->count; j++) {
      i32 off = j * 0x20;
      char *n = *(char **)(list->entries + off + 0x1c);
      if (n != 0 && NuStrICmp(n, name) == 0) {
        ((Entry00482180 *)(list->entries + off))->bit0 = flag;
        if (flag == 0) {
          ((Entry00482180 *)(list->entries + off))->bit8 = 0;
        } else if (complete != 0) {
          ((Entry00482180 *)(list->entries + off))->bit1 = 1;
          ((Entry00482180 *)(list->entries + off))->bit0 = 0;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004823d0
void GizAction_ActivateGizmo(void **sys, void *b, char **args, i32 count) {
  i32 i = 0;
  char *name = 0;
  i32 active = 1;
  i32 type_id = -1;
  for (; i < count; i++) {
    char *s = NuStrIStr(args[i], "name=");
    if (s != 0) {
      name = s + NuStrLen("name=");
    } else if ((s = NuStrIStr(args[i], "type=")) != 0) {
      s += NuStrLen("type=");
      type_id = GizmoGetTypeIDByName(*sys, s);
    } else if (NuStrIStr(args[i], "FALSE") != 0) {
      active = 0;
    }
  }
  if (name != 0) {
    void *gizmo = GizmoFindByName(*sys, type_id, name);
    if (gizmo != 0)
      GizmoActivate(*sys, gizmo, active, 1);
  }
}

extern i32 g_unk00960a3c;
extern i32 g_unk009656d8;
extern char *g_unk00ab3960[2];
void *ActivateCharacter(char *name, void *pos, i32 has_roty, i32 roty);
void DeactivateCharacter(char *name);
void ReleaseTakeOver(void *obj, i32 a);
void FUN_005cc940(void *p);
i32 FUN_0073c990(f32 v);
i32 NuAToI(const char *s);
char *WorldInfo_CurrentlyActive(void);

// FUNCTION: LEGOBATMAN 0x00482510
void GizAction_ActivateChar(void **flow, void *b, char **params, i32 count) {
  char *name = 0;
  i32 activate = 1;
  i32 has_roty = 0;
  char *buildit = 0;
  char *mechanic = 0;
  char *world = WorldInfo_CurrentlyActive();
  i32 roty = 0;
  for (i32 i = 0; i < count; i++) {
    char *value = NuStrIStr(params[i], "name=");
    if (value != 0) {
      name = value + NuStrLen("name=");
    } else if (NuStrICmp(params[i], "TRUE") == 0) {
      activate = 1;
    } else if (NuStrICmp(params[i], "FALSE") == 0) {
      activate = 0;
    } else if ((value = NuStrIStr(params[i], "buildit=")) != 0) {
      value += NuStrLen("buildit=");
      void **gizmo = (void **)GizmoFindByName(*flow, g_unk00960a3c, value);
      if (gizmo != 0 && *gizmo != 0)
        buildit = (char *)*gizmo;
    } else if ((value = NuStrIStr(params[i], "mechanic=")) != 0) {
      value += NuStrLen("mechanic=");
      void **gizmo = (void **)GizmoFindByName(*flow, g_unk009656d8, value);
      if (gizmo != 0 && *gizmo != 0)
        mechanic = (char *)*gizmo;
    } else if ((value = NuStrIStr(params[i], "roty=")) != 0) {
      value += NuStrLen("roty=");
      roty = (i32)(NuAToI(value) * 182.04444885253906);
      has_roty = 1;
    }
  }
  if (activate != 0) {
    if (name != 0) {
      char *pos = 0;
      if (buildit != 0) {
        pos = buildit + 0x34;
        if (has_roty == 0) {
          roty = *(u16 *)(buildit + 0x78);
          has_roty = 1;
        }
      }
      if (mechanic != 0)
        pos = mechanic + 0x10;
      if (ActivateCharacter(name, pos, has_roty, roty) == 0 && buildit != 0)
        FUN_005cc940(buildit);
    }
  } else if (name != 0) {
    if (g_unk00ab3960[0] != 0 &&
        (*(u32 *)(g_unk00ab3960[0] + 0x1fc) & 0x1000) &&
        *(u8 *)(g_unk00ab3960[0] + 0x257) == 0 &&
        *(u8 *)(g_unk00ab3960[0] + 0x3c8) != 0xff) {
      char *c = (char *)(*(char **)(*(char **)(world + 0x2bf8) + 0x224)) +
                *(u8 *)(g_unk00ab3960[0] + 0x3c8) * 0xa8;
      if (c != 0 && NuStrICmp(c, name) == 0)
        ReleaseTakeOver(g_unk00ab3960[0], 0);
    }
    if (g_unk00ab3960[1] != 0 &&
        (*(u32 *)(g_unk00ab3960[1] + 0x1fc) & 0x1000) &&
        *(u8 *)(g_unk00ab3960[1] + 0x257) == 0 &&
        *(u8 *)(g_unk00ab3960[1] + 0x3c8) != 0xff) {
      char *c = (char *)(*(char **)(*(char **)(world + 0x2bf8) + 0x224)) +
                *(u8 *)(g_unk00ab3960[0] + 0x3c8) * 0xa8;
      if (c != 0 && NuStrICmp(c, name) == 0)
        ReleaseTakeOver(g_unk00ab3960[1], 0);
    }
    DeactivateCharacter(name);
  }
}

struct Techno00482aa0 {
  u8 pad0[0x82];
  u8 movement;    // 0x82
  u8 target_mode; // 0x83
  u8 pad84[0x8b - 0x84];
  u8 f8b_0 : 3;
  u8 complete : 1;
  u8 f8b_4 : 4;
  char target_name[0x10]; // 0x8c
  u8 pad9c[0xb8 - 0x9c];
  void *controlled; // 0xb8
};
struct Operator00482aa0 {
  u8 pad0[0x9db];
  u8 character_context; // 0x9db
};
struct GizWorld00482aa0 {
  u8 pad0[0x2b0c];
  void *gizmo_sys; // 0x2b0c
};
struct GameObject_s;
struct GAMEPAD_s;
// GLOBAL: LEGOBATMAN 0x0095ff24
extern i32 obstacle_gizmotype_id;

// from saga-pc legogame/gizactions.cpp
// FUNCTION: LEGOBATMAN 0x004828d0
void GizActions_ChangeObstTriggerType(void **flow, void *box, char **params,
                                      i32 count) {
  i32 i;
  i32 mode = -1;
  char *name = NULL;
  for (i = 0; i < count; ++i) {
    char *value = NuStrIStr(params[i], "name=");
    if (value != NULL) {
      name = value + NuStrLen("name=");
    } else if (NuStrICmp(params[i], "AUTOSTART") == 0) {
      mode = 0;
    } else if (NuStrICmp(params[i], "PROXIMITY") == 0) {
      mode = 1;
    } else if (NuStrICmp(params[i], "PROXIMITYGROUND") == 0) {
      mode = 2;
    } else if (NuStrICmp(params[i], "NOTRIGGER") == 0) {
      mode = 3;
    } else if (NuStrICmp(params[i], "TECHNOONLY") == 0) {
      mode = 4;
    } else if (NuStrICmp(params[i], "INBOXANDGROUND") == 0) {
      mode = 6;
    } else if (NuStrICmp(params[i], "INBOX") == 0) {
      mode = 5;
    } else if (NuStrICmp(params[i], "PUSHONLY") == 0) {
      mode = 7;
    }
  }
  if (name == NULL || mode == -1) {
    return;
  }
  void **gizmo = (void **)GizmoFindByName(*flow, obstacle_gizmotype_id, name);
  if (gizmo != NULL && *gizmo != NULL) {
    ((u8 *)*gizmo)[0xc5] = (u8)mode;
  }
}

struct GAMECAMERA_s;
struct TechnoTarget_s;
// GLOBAL: LEGOBATMAN 0x0095f624
extern GAMECAMERA_s *GameCam;
i32 Techno_FindOperator(void *target, GAMEPAD_s **pad,
                        GameObject_s **operator_object);
void *Technos_FindTgt(TechnoTarget_s *techno);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);

// FUNCTION: LEGOBATMAN 0x00482aa0
void GizAction_ChangeTechnoTgt(void *flow, void *box, char **params,
                               i32 count) {
  char *techno_name = 0;
  char *target_name = 0;
  char old_name[16] = "";
  i32 target_kind = 0;
  Operator00482aa0 *operator_object = 0;
  u8 movement = 0xff;
  for (i32 index = 0; index < count; ++index) {
    char *value = NuStrIStr(params[index], "techno=");
    if (value != 0) {
      techno_name = value + NuStrLen("techno=");
    } else if ((value = NuStrIStr(params[index], "target=")) != 0) {
      target_name = value + NuStrLen("target=");
    } else if (NuStrICmp(value, "Move_Waggle") == 0) {
      movement = 1;
    } else if (NuStrICmp(value, "Move_Spin") == 0) {
      movement = 2;
    } else if (NuStrICmp(value, "Move_Horizontal") == 0) {
      movement = 4;
    } else if (NuStrICmp(value, "Move_Vertical") == 0) {
      movement = 3;
    } else if (NuStrICmp(value, "Move_Hold") == 0) {
      movement = 0;
    } else if (NuStrICmp(params[index], "GIZMO") == 0) {
      target_kind = 3;
    } else if (NuStrICmp(params[index], "HSPECIAL") == 0) {
      target_kind = 2;
    } else if (NuStrICmp(params[index], "CREATURE") == 0) {
      target_kind = 1;
    } else if (NuStrICmp(params[index], "NO_TARGET") == 0) {
      target_kind = -1;
    }
  }
  if (techno_name == 0 || (target_name == 0 && target_kind != -1)) {
    return;
  }
  void **gizmo = (void **)GizmoFindByName(
      ((GizWorld00482aa0 *)WORLD)->gizmo_sys,
      GizmoGetTypeIDByName(((GizWorld00482aa0 *)WORLD)->gizmo_sys, "Techno"),
      techno_name);
  Techno00482aa0 *techno = (Techno00482aa0 *)(gizmo != 0 ? *gizmo : 0);
  if (techno == 0) {
    return;
  }
  if (movement != 0xff) {
    techno->movement = movement;
  }
  if (target_kind == -1) {
    Techno_FindOperator(techno->controlled, 0,
                        (GameObject_s **)&operator_object);
    techno->controlled = 0;
    NuStrCpy(techno->target_name, "");
    techno->complete = 0;
    techno->target_mode = 0;
    if (operator_object != 0) {
      operator_object->character_context = 0xff;
    }
  }
  void *old_controlled = techno->controlled;
  NuStrCpy(old_name, techno->target_name);
  i32 old_complete = techno->complete;
  techno->controlled = 0;
  NuStrNCpy(techno->target_name, target_name, sizeof(techno->target_name));
  techno->target_mode = (u8)target_kind;
  techno->complete = 0;
  GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
  if (Technos_FindTgt((TechnoTarget_s *)techno) == 0) {
    techno->target_mode = 0;
    if (Technos_FindTgt((TechnoTarget_s *)techno) == 0) {
      NuStrCpy(techno->target_name, old_name);
      techno->complete = old_complete;
      techno->target_mode = (u8)target_kind;
      techno->controlled = old_controlled;
    }
  }
}
