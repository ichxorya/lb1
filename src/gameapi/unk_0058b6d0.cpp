#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "edtools/edref_unk.h"
#include "gameapi_types.h"
#include <stdio.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00588d80
static void NuVecZeroInline(f32 *v);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00589050
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x005890b0
static void NuMtxSetTransInline(f32 *m, f32 *v);

struct Unk005890d0 {
  char *Get(i32 index);
  i32 Unk_005890e0(i32 count);
  i32 Unk_00589100(i32 count);
};

// FUNCTION: LEGOBATMAN 0x005890d0
char *Unk005890d0::Get(i32 index) { return (char *)this + index * 16; }

// FUNCTION: LEGOBATMAN 0x005890e0
i32 Unk005890d0::Unk_005890e0(i32 count) {
  return (count - 1 > 0 ? count - 1 : 0) / 32;
}

// FUNCTION: LEGOBATMAN 0x00589100
i32 Unk005890d0::Unk_00589100(i32 count) {
  return ((count - 1 > 0 ? count - 1 : 0) / 32 + 1) * 32;
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00588c90
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x00588cd0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00588d70
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00588fd0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00588ff0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00589010
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x00589030
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
struct V3 {
  f32 x, y, z;
};
void FUN_006eaf90(V3 *a0, V3 *a1, V3 *a2, V3 *a3, V3 *a4, V3 *a5);
void FUN_006eb080(V3 *a0, V3 *a1, V3 *a2, V3 *a3, V3 *a4, V3 *a5);
// GLOBAL: LEGOBATMAN 0x029f1b4c
extern V3 g_unk029f1b4c;
// GLOBAL: LEGOBATMAN 0x029f1b58
extern V3 g_unk029f1b58;
// GLOBAL: LEGOBATMAN 0x029f1b64
extern V3 g_unk029f1b64;
// GLOBAL: LEGOBATMAN 0x029f1b70
extern V3 g_unk029f1b70;
// GLOBAL: LEGOBATMAN 0x029f1b7c
extern V3 g_unk029f1b7c;
// GLOBAL: LEGOBATMAN 0x029f1b88
extern V3 g_unk029f1b88;
// GLOBAL: LEGOBATMAN 0x029f1b94
extern V3 g_unk029f1b94;
// GLOBAL: LEGOBATMAN 0x029f1ba0
extern V3 g_unk029f1ba0;
// GLOBAL: LEGOBATMAN 0x029f1bac
extern V3 g_unk029f1bac;
// GLOBAL: LEGOBATMAN 0x029f1bb8
extern V3 g_unk029f1bb8;
// GLOBAL: LEGOBATMAN 0x029f1bc4
extern V3 g_unk029f1bc4;
// GLOBAL: LEGOBATMAN 0x029f1bd0
extern V3 g_unk029f1bd0;

// FUNCTION: LEGOBATMAN 0x00588d90
static void FUN_00588d90(V3 *q0, V3 *q1, V3 *q2, V3 *q3, V3 *q4, V3 *q5) {
  g_unk029f1b4c = *q0;
  g_unk029f1b58 = *q2;
  g_unk029f1b64 = *q4;
  g_unk029f1b70 = *q1;
  g_unk029f1b7c = *q3;
  g_unk029f1b88 = *q5;
  FUN_006eaf90(q0, q1, q2, q3, q4, q5);
}

// FUNCTION: LEGOBATMAN 0x00588e50
static void FUN_00588e50(V3 *q0, V3 *q1, V3 *q2, V3 *q3, V3 *q4, V3 *q5) {
  g_unk029f1b94 = *q0;
  g_unk029f1ba0 = *q2;
  g_unk029f1bac = *q4;
  g_unk029f1bb8 = *q1;
  g_unk029f1bc4 = *q3;
  g_unk029f1bd0 = *q5;
  FUN_006eb080(q0, q1, q2, q3, q4, q5);
}

#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec4.h"

extern i32 NuRndrSetSpecularLightPS(const NUVEC *direction,
                                    const NUVEC4 *intensity);
i32 NuRndrSetAmbientLightPS(NUVEC *colour);

struct Unk4a84c0Vec {
  f32 x, y, z;
};
// GLOBAL: LEGOBATMAN 0x029f1b40
extern Unk4a84c0Vec g_unk029f1b40;

// FUNCTION: LEGOBATMAN 0x00588f10
static __declspec(noinline) i32 FUN_00588f10(Unk4a84c0Vec *colour) {
  g_unk029f1b40 = *colour;
  return NuRndrSetAmbientLightPS((NUVEC *)colour);
}

// Keeps FUN_00588f10 alive and static until its caller is in this file.
void Unk_InlineUser_00588f10(Unk4a84c0Vec *colour) { FUN_00588f10(colour); }

// GLOBAL: LEGOBATMAN 0x029f1bdc
extern NUVEC g_unk029f1bdc;
// GLOBAL: LEGOBATMAN 0x029f1be8
extern i32 g_unk029f1be8;
// GLOBAL: LEGOBATMAN 0x029f1bec
extern NUVEC4 g_unk029f1bec;
// GLOBAL: LEGOBATMAN 0x029f1bfc
extern i32 g_unk029f1bfc;

// FUNCTION: LEGOBATMAN 0x00588f40
static void FUN_00588f40(const NUVEC *direction, const NUVEC4 *intensity) {
  if (direction != NULL) {
    g_unk029f1bdc = *direction;
    g_unk029f1be8 = 0;
  } else {
    g_unk029f1be8 = 1;
  }
  if (intensity != NULL) {
    g_unk029f1bec = *intensity;
    g_unk029f1bfc = 1;
  } else {
    g_unk029f1bfc = 0;
  }
  NuRndrSetSpecularLightPS(direction, intensity);
}

// Keeps FUN_00588f40 alive and static until its caller is in this file.
void Unk_InlineUser_00588f40(const NUVEC *direction, const NUVEC4 *intensity) {
  FUN_00588f40(direction, intensity);
  FUN_00588f40(intensity != NULL ? direction : NULL, intensity);
}

// gameapi/, file unknown (between terrain.c and rtleditor.cpp by link order).

// GLOBAL: LEGOBATMAN 0x0095e230
int g_unk_0095e230 = 1;

struct nulsthdr_s;
struct nulnkhdr_s;

// GLOBAL: LEGOBATMAN 0x00a37468
extern struct nulsthdr_s *rtl_dynamic_pool;
// GLOBAL: LEGOBATMAN 0x00a3746c
extern int rtl_dynamic_max;
// GLOBAL: LEGOBATMAN 0x00a37470
static int rtl_dynamic_cnt = 0;

struct nulnkhdr_s *NuLstGetByIdx(struct nulsthdr_s *list, int index);
void NuLstFree(struct nulnkhdr_s *node);

#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec4.h"

// TCS layout, from saga-pc nu2api/numath/nuvec.h
typedef struct BURN_OUT { // size 0x24
  i32 active;             // 0x00
  NUVEC position;         // 0x04
  f32 threshold;          // 0x10
  f32 intensity;          // 0x14
  f32 flare;              // 0x18
  f32 radius;             // 0x1c
  f32 falloff;            // 0x20
} BURN_OUT;

// TCS layout, from saga-pc legoapi/render/fx/game_deb.h

// TCS layout, from saga-pc legoapi/render/core/rtl.h
typedef struct BURN_SET {          // size 0x564
  BURN_PARAMETERS parameters;      // 0x000
  BURN_PARAMETERS parameters_copy; // 0x054
  i32 overshooting_up;             // 0x0a8
  i32 overshooting_down;           // 0x0ac
  i32 settling;                    // 0x0b0
  i32 snap_next;                   // 0x0b4
  f32 normal_rate;                 // 0x0b8
  f32 overshoot_rate;              // 0x0bc
  f32 overshoot_cutin;             // 0x0c0
  f32 overshoot_amount;            // 0x0c4
  f32 overbright_cap;              // 0x0c8
  f32 overdark_cap;                // 0x0cc
  BURN_OUT burnouts[32];           // 0x0d0
  i32 active_count;                // 0x550
  i32 selected_index;              // 0x554
  f32 default_radius;              // 0x558
  f32 default_falloff;             // 0x55c
  i32 loaded;                      // 0x560
} BURN_SET;

struct FOGV3 {
  f32 x, y, z;
};
struct RTL_FOG_VIEW {
  u8 pad00[8];
  union {
    u8 colour_bytes[4]; // 0x08
    u32 colour;
  };
  i32 low_quality_density; // 0x0c
  union {
    u8 low_quality_colour_bytes[4]; // 0x10
    u32 low_quality_colour;
  };
  u8 pad14[4];
  u8 depth_of_field_fstop; // 0x18
  u8 pad19[7];
  FOGV3 position; // 0x20
};

// GLOBAL: LEGOBATMAN 0x02a125cc
extern ChainOwnerB *g_unk02a125cc;

// saga: EdRef::EdRef (0x0079d330, matched in edtools/unk_007994c0.cpp).
struct EdRefConstruct : EdRef {
  EdRefConstruct(char *type_name, char *member_name, i32 offset,
                 i32 member_size, i32 member_attributes, EdControl *control,
                 i32 group);
  static void *operator new(size_t) {
    return g_unk02a125cc->Alloc(0x28, 1, (i32) "EdRef", 0);
  }
  static void operator delete(void *p) {
    g_unk02a125cc->Release((ChainNodeB *)p, 0x28, 0);
  }
};

struct EdRefFog : EdRefConstruct {
  EdRefFog(char *type_name, char *member_name, i32 offset, i32 member_size,
           i32 member_attributes, EdControl *control);
  virtual void *GetMemberObject(void *object);
  virtual void GetMemberData(void *object, i32 type, void *data, i32 size);
  virtual void SetMemberData(void *object, i32 type, void *data, i32 size,
                             i16 *changed);
};

struct V3I {
  f32 x, y, z;
};
struct RTL_LIGHT_VIEW {
  V3I position;
  V3I direction;
  char pad18[0x24];
  f32 inner_radius;
  f32 outer_radius;
  char pad44[0x14];
  u8 type;
  u8 flag_disabled : 1;
  u8 flag_shadow : 1;
  u8 flag_specular : 1;
  u8 flag_extra : 1;
  char pad5a[4];
  i16 association_mask;
  i16 exclusion_mask;
  char pad62[6];
  u16 user_id;
  char pad6a[0xe];
  u8 group_id;
  char pad79[2];
  i8 modifier;
};

struct EdRefRTL : EdRefConstruct {
  EdRefRTL(char *type_name, char *member_name, i32 offset, i32 member_size,
           i32 member_attributes, EdControl *control);
  virtual void *GetMemberObject(void *object);
  virtual void GetMemberData(void *object, i32 type, void *data, i32 size);
  virtual void SetMemberData(void *object, i32 type, void *data, i32 size,
                             i16 *changed);
};

struct Unk005893f0 {
  void Fn(i32 a);
};

#include <string.h>

struct Unk00589130 {
  char pad[0x240];
  unsigned *cur;
  unsigned *end;
  unsigned last;
  int used;
  int remain;
  char *Alloc(unsigned size, unsigned align, int clear);
};

// FUNCTION: LEGOBATMAN 0x00589130
char *Unk00589130::Alloc(unsigned size, unsigned align, int clear) {
  char *p = 0;
  if (size < *end - *cur) {
    *cur = (*cur + align - 1) & ~(align - 1);
    p = (char *)*cur;
    *cur += size;
    if (clear) {
      memset(p, 0, size);
    }
    used += size;
    remain -= size;
    last = *cur;
  }
  return p;
}

struct Flag254View : Unk00589130 {
  int GetBit();
  int GetBit2();
  char *Unk589130Pad(int n, unsigned align, int clear);
};

// FUNCTION: LEGOBATMAN 0x005891b0
char *Flag254View::Unk589130Pad(int n, unsigned align, int clear) {
  int a = n - 1 > 0 ? n - 1 : 0;
  int total = (GetBit2() + ((a / 32) + 1) * 16) * 2 + GetBit();
  char *p = Alloc(total, align, clear);
  NuMemCpy(p + GetBit(), "BAADFOODBAADFOOD", GetBit2());
  NuMemCpy(p + total - GetBit2(), "BAADFOODBAADFOOD", GetBit2());
  return p + GetBit2() + GetBit();
}

struct ChainNodeB {
  ChainNodeB *next;
};

struct ChainOwner2;

// FUNCTION: LEGOBATMAN 0x00589260
char *ChainOwnerB::Alloc(i32 size, i32 clear, i32 a3, i32 a4) {
  i32 m = size - 1;
  i32 a = ((m <= 0) - 1) & m;
  i32 rounded = ((a / 32) + 1) * 32;
  m = rounded - 1;
  a = ((m <= 0) - 1) & m;
  i32 idx = a / 32;
  char *node;
  if (idx < 0x8b && (node = (char *)bucket[idx]) != 0) {
    bucket[idx] = ((ChainNodeB *)node)->next;
    count--;
    bucket_count[idx]--;
  } else {
    node = 0;
    if (flag8 != 0 && rounded <= peak) {
      node = Fn590df0(rounded);
    }
  }
  if (node == 0) {
    node = ((Flag254View *)this)->Unk589130Pad(rounded, 16, 1);
    Fn591f90(count);
  }
  if (node != 0) {
    Link(node, rounded, a3, a4);
    if (clear != 0) {
      memset(node, 0, rounded);
    }
  }
  return node;
}

// FUNCTION: LEGOBATMAN 0x00589330
void ChainOwnerB::Release(ChainNodeB *node, i32 size, char keep) {
  if (node == NULL)
    return;
  i32 m = size - 1;
  i32 a = ((m <= 0) - 1) & m;
  i32 rounded = ((a / 32) + 1) * 32;
  m = rounded - 1;
  a = ((m <= 0) - 1) & m;
  i32 idx = a / 32;
  Unlink((char *)node, rounded);
  if (idx < 0x8b && keep == 0) {
    node->next = bucket[idx];
    bucket[idx] = node;
    count++;
    bucket_count[idx]++;
    return;
  }
  i32 r = Fn590ca0(node, rounded);
  if (r > peak)
    peak = r;
}

struct Unk005893d0 {
  virtual void V() = 0;
  i32 f4;
  Unk005893d0();
};

// FUNCTION: LEGOBATMAN 0x005893d0
Unk005893d0::Unk005893d0() : f4(0) {}

// Classes of unknown name whose destructor only restores the vtable (0x86805c).
struct Unk005893e0 {
  virtual ~Unk005893e0();
};

// FUNCTION: LEGOBATMAN 0x005893e0
Unk005893e0::~Unk005893e0() {}

// FUNCTION: LEGOBATMAN 0x005893f0
void Unk005893f0::Fn(i32 a) {}

// FUNCTION: LEGOBATMAN 0x00589400
void __stdcall Unk_00589400(i32 a) {}

// FUNCTION: LEGOBATMAN 0x00589410
void __stdcall Unk_00589410(i32 a, i32 b) {}

// FUNCTION: LEGOBATMAN 0x00589420
i32 __stdcall Unk_00589420(i32 a) { return 0; }

// FUNCTION: LEGOBATMAN 0x00589430
i32 __stdcall Unk_00589430(i32 a, i32 b, i32 c) { return 0; }

// FUNCTION: LEGOBATMAN 0x00589440
void __stdcall Unk_00589440(i32 a, i32 b) {}

// FUNCTION: LEGOBATMAN 0x00589450
void __stdcall Unk_00589450(i32 a, i32 b) {}

// FUNCTION: LEGOBATMAN 0x00589460
void __stdcall Unk_00589460(i32 a, i32 b) {}

// FUNCTION: LEGOBATMAN 0x00589470
void Unk_00589470(void) {}

// FUNCTION: LEGOBATMAN 0x00589480
void Unk_00589480(void) {}

// FUNCTION: LEGOBATMAN 0x00589490
void Unk_00589490(void) {}

// FUNCTION: LEGOBATMAN 0x005894a0
void Unk_005894a0(void) {}

// FUNCTION: LEGOBATMAN 0x005894b0
void __stdcall Unk_005894b0(i32 a) {}

// FUNCTION: LEGOBATMAN 0x005894c0
void __stdcall Unk_005894c0(i32 a) {}

// FUNCTION: LEGOBATMAN 0x005894d0
void __stdcall Unk_005894d0(i32 a, i32 b) {}

// FUNCTION: LEGOBATMAN 0x005894e0
void __stdcall Unk_005894e0(i32 a, i32 b) {}

// FUNCTION: LEGOBATMAN 0x005894f0
void __stdcall Unk_005894f0(i32 a, i32 b) {}

// FUNCTION: LEGOBATMAN 0x00589500
void Unk_00589500(void) {}

// FUNCTION: LEGOBATMAN 0x00589510
void Unk_00589510(void) {}

// FUNCTION: LEGOBATMAN 0x00589520
void __stdcall Unk_00589520(i32 a, i32 b) {}

// FUNCTION: LEGOBATMAN 0x00589530
i32 __stdcall Unk_00589530(i32 a) { return 0; }

// FUNCTION: LEGOBATMAN 0x00589540
void Unk_00589540(void) {}

// Classes of unknown name with an empty virtual destructor (vtable 0x86805c);
// only their scalar deleting destructors are in the exe. Constructing one
// emits its vtable and with it the destructor annotated below.
struct Unk00589550Obj {
  virtual ~Unk00589550Obj() {}
};
Unk00589550Obj *Unk00589550Make() { return new Unk00589550Obj; }

// SYNTHETIC: LEGOBATMAN 0x00589550 Unk00589550Obj::`scalar deleting destructor'

struct ChainOwner {
  void Unlink(char *arg, i32 unused);
};
extern ChainOwner *g_chain_owner;

struct ChainPool : ChainOwnerB {
  // Release() with a constant size, as inlined into the class deletes.
  __forceinline void Free(void *p, i32 size) {
    if (p != NULL) {
      Unlink((char *)p, size);
      i32 index = (size - 1) / 32;
      ((ChainNodeB *)p)->next = bucket[index];
      bucket[index] = (ChainNodeB *)p;
      count++;
      bucket_count[index]++;
    }
  }
};

// FUNCTION: LEGOBATMAN 0x00589570
char *Unk_00589570(i32 size) {
  return g_unk02a125cc->Alloc(size, 1, (i32) "EdRef", 0);
}

// FUNCTION: LEGOBATMAN 0x00589590
void ChainPush(void *p) { ((ChainPool *)g_unk02a125cc)->Free(p, 0x40); }

#include <string.h>
extern void *g_unk_vtbl_008680e4[];
struct Unk00589670 {
  void **vtbl;
  i32 f4;
  i32 f8;
  char data[0x80];
  Unk00589670 *Init();
};

// FUNCTION: LEGOBATMAN 0x005895d0
i32 Unk_005895d0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x005895e0
i32 Unk_005895e0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x005895f0
i32 Unk_005895f0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00589600
i32 Unk_00589600(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00589610
i32 Unk_00589610(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00589620
i32 Unk_00589620(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00589630
i32 Unk_00589630(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00589640
i32 Unk_00589640(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00589650
i32 Unk_00589650(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00589660
i32 Unk_00589660(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00589670
Unk00589670 *Unk00589670::Init() {
  f4 = 0;
  vtbl = g_unk_vtbl_008680e4;
  memset(data, 0, 0x80);
  return this;
}

// FUNCTION: LEGOBATMAN 0x005896a0
void Unk_005896a0(void) {}

struct Unk005896b0 {
  virtual ~Unk005896b0();
};

// FUNCTION: LEGOBATMAN 0x005896b0
Unk005896b0::~Unk005896b0() {}

struct Unk005896c0Base {
  i32 f0;
  Unk005896c0Base() : f0(0) {}
};
struct Unk005896c0 : Unk005896c0Base {
  virtual void V() = 0;
  Unk005896c0();
};

// FUNCTION: LEGOBATMAN 0x005896c0
Unk005896c0::Unk005896c0() {}

struct Unk005896d0 {
  virtual ~Unk005896d0();
};

// FUNCTION: LEGOBATMAN 0x005896d0
Unk005896d0::~Unk005896d0() {}

// FUNCTION: LEGOBATMAN 0x005896e0
EdRefRTL::EdRefRTL(char *type_name, char *member_name, i32 offset,
                   i32 member_size, i32 member_attributes, EdControl *control)
    : EdRefConstruct(type_name, member_name, offset, member_size,
                     member_attributes, control, 0) {}

// FUNCTION: LEGOBATMAN 0x00589720
void EdRefRTL::SetMemberData(void *object, i32 requested_type, void *data, i32,
                             i16 *) {
  RTL_LIGHT_VIEW *light = static_cast<RTL_LIGHT_VIEW *>(object);
  f32 radius;
  CheckType(requested_type);
  switch (member_offset) {
  case 0x80000003: {
    f32 *matrix = static_cast<f32 *>(data);
    light->position = *reinterpret_cast<V3I *>(matrix + 12);
    light->direction = *reinterpret_cast<V3I *>(matrix + 8);
    break;
  }
  case 0x80000004:
    light->type = *static_cast<u8 *>(data);
    break;
  case 0x80000005:
    light->flag_disabled = *static_cast<u8 *>(data);
    break;
  case 0x80000006:
    light->flag_shadow = *static_cast<u8 *>(data);
    break;
  case 0x80000007:
    light->flag_specular = *static_cast<u8 *>(data);
    break;
  case 0x80000008:
    light->flag_extra = *static_cast<u8 *>(data);
    if (*static_cast<i32 *>(data) != 0) {
      light->flag_specular = 1;
    }
    break;
  case 0x80000009:
    if (*static_cast<f32 *>(data) < static_cast<f64>(0.1f)) {
      *static_cast<f32 *>(data) = 0.1f;
    }
    radius = *static_cast<f32 *>(data);
    light->inner_radius = radius;
    if (light->outer_radius < radius) {
      light->outer_radius = radius;
    }
    break;
  case 0x8000000a:
    if (*static_cast<f32 *>(data) < static_cast<f64>(0.1f)) {
      *static_cast<f32 *>(data) = 0.1f;
    }
    radius = *static_cast<f32 *>(data);
    light->outer_radius = radius;
    if (light->inner_radius > radius) {
      light->inner_radius = radius;
    }
    break;
  case 0x8000000b:
    light->association_mask = *static_cast<i16 *>(data);
    light->exclusion_mask &= ~light->association_mask;
    break;
  case 0x8000000c:
    light->exclusion_mask = *static_cast<i16 *>(data);
    light->association_mask &= ~light->exclusion_mask;
    break;
  case 0x8000000d:
    light->user_id = *static_cast<u16 *>(data);
    break;
  case 0x8000000e:
    light->group_id = *static_cast<u8 *>(data);
    break;
  case 0x8000000f:
    light->modifier = *static_cast<i8 *>(data);
    break;
  }
}

struct Unk0079dac0Obj;
extern Unk0079dac0Obj g_unk009a92f0;
struct EdRegistry {
  u32 *AddTable1cEntry(u32 a, u32 *prev, u32 b, char *name);
};
struct Unk0079df00Table {
  void FUN_0079df00(EdRef *member);
};

// FUNCTION: LEGOBATMAN 0x00589920
void __fastcall FUN_00589920(u32 *prev) {
  Unk0079df00Table *table =
      (Unk0079df00Table *)((EdRegistry *)&g_unk009a92f0)
          ->AddTable1cEntry((u32) "Light", prev, 0x8400000, "_rtl");
  table->FUN_0079df00(
      new EdRefRTL("String", "Name", 0x80000002, 0x40, 0x10000002, 0));
  table->FUN_0079df00(
      new EdRefConstruct("Char", "LEDFile", 0x80, 0, 0x10000100, 0, 0));
  table->FUN_0079df00(
      new EdRefConstruct("Char", "Platform", 0x81, 0, 0x200, 0, 0));
  table->FUN_0079df00(new EdRefRTL("Int", "Type", 0x80000004, 0, 0, 0));
  table->FUN_0079df00(
      new EdRefConstruct("Colour3", "Hi Col", 0x24, 0, 0, 0, 0));
  table->FUN_0079df00(
      new EdRefConstruct("Colour3", "Lo Col", 0x30, 0, 0, 0, 0));
  table->FUN_0079df00(
      new EdRefConstruct("Float", "Multiplier", 0x6c, 0, 0, 0, 0));
  table->FUN_0079df00(
      new EdRefConstruct("Float", "High Time", 0x44, 0, 0, 0, 0));
  table->FUN_0079df00(
      new EdRefConstruct("Float", "High Rand", 0x48, 0, 0, 0, 0));
  table->FUN_0079df00(
      new EdRefConstruct("Float", "Low Time", 0x4c, 0, 0, 0, 0));
  table->FUN_0079df00(
      new EdRefConstruct("Float", "Low Rand", 0x50, 0, 0, 0, 0));
  table->FUN_0079df00(new EdRefRTL("VuMtx", "Pos/Rot", 0x80000003, 0, 0x18, 0));
  table->FUN_0079df00(new EdRefRTL("Float", "Inner", 0x80000009, 0, 0, 0));
  table->FUN_0079df00(new EdRefRTL("Float", "Outer", 0x8000000a, 0, 0, 0));
  table->FUN_0079df00(
      new EdRefRTL("Int", "Associate IDs", 0x8000000b, 0, 0, 0));
  table->FUN_0079df00(new EdRefRTL("Int", "Exclude IDs", 0x8000000c, 0, 0, 0));
  table->FUN_0079df00(new EdRefRTL("Int", "User ID", 0x8000000d, 0, 0, 0));
  table->FUN_0079df00(new EdRefRTL("Int", "Group ID", 0x8000000e, 0, 0, 0));
  table->FUN_0079df00(new EdRefRTL("Int", "Modifier Id", 0x8000000f, 0, 0, 0));
  table->FUN_0079df00(new EdRefRTL("Int", "Cast Shadows", 0x80000006, 0, 0, 0));
  table->FUN_0079df00(new EdRefRTL("Int", "Specular", 0x80000007, 0, 0, 0));
  table->FUN_0079df00(
      new EdRefRTL("Int", "Specular Only", 0x80000008, 0, 0, 0));
  table->FUN_0079df00(
      new EdRefConstruct("Float", "Spot Cosine", 0x84, 0, 0, 0, 0));
}

struct Counter0058a240 {
  i32 pad0[3];
  char *tables[0x20];

  i32 Count(void);
  char *FindNext(char *prev);
};

struct ChainOwner3 : ChainOwner {
  i32 Measure(char *arg, i32 n);
  void Drop(char *t) {
    Unlink(t, 0x6fc0);
    i32 r = Measure(t, 0x6fc0);
    if (r > *(i32 *)((char *)this + 4)) {
      *(i32 *)((char *)this + 4) = r;
    }
  }
};

struct Counter0058a1e0 : Counter0058a240 {
  void Release();
};

struct Counter0058a160 : Counter0058a240 {
  char *Get(i32 i);
  void Free(i32 i);
};

// FUNCTION: LEGOBATMAN 0x0058a160
char *Counter0058a160::Get(i32 i) {
  if (tables[i] == 0) {
    tables[i] = g_unk02a125cc->Alloc(
        0x6fac, 1,
        (i32) "c:\\tt\\legobatman1_clean\\batman_resub2\\gameapi\\rtl\\"
              "rtleditor.cpp",
        0x16d);
    *(i32 *)(tables[i] + 0x4f84) = 0;
  }
  return tables[i];
}

// FUNCTION: LEGOBATMAN 0x0058a1b0
void Counter0058a160::Free(i32 i) {
  if (tables[i] != 0) {
    g_unk02a125cc->Release((ChainNodeB *)tables[i], 0x6fac, 0);
    tables[i] = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0058a1e0
void Counter0058a1e0::Release() {
  char **p = tables;
  i32 i = 0x20;
  do {
    char *t = *p;
    if (t) {
      ((ChainOwner3 *)g_chain_owner)->Drop(t);
      *p = 0;
    }
    p++;
  } while (--i != 0);
}

// FUNCTION: LEGOBATMAN 0x0058a240
i32 Counter0058a240::Count(void) {
  i32 n = 0;
  for (i32 i = 0; i < 0x20; i++) {
    char *p = tables[i];
    if (p) {
      p += 0xe8;
      for (i32 j = 0; j < 0x80; j++) {
        if (p[-0x8c])
          n++;
        p += 0x8c;
      }
    }
  }
  return n;
}

// FUNCTION: LEGOBATMAN 0x0058a2b0
char *Counter0058a240::FindNext(char *prev) {
  if (!prev) {
    for (i32 i = 0; i < 0x20; i++) {
      char *t = tables[i];
      if (t) {
        for (i32 j = 0; j < 0x80; j++) {
          if (t[0x5c + j * 0x8c])
            return t + j * 0x8c + 4;
        }
      }
    }
    return 0;
  }
  i32 i = *(signed char *)(prev + 0x80);
  if (!tables[*(signed char *)(prev + 0x80)])
    return 0;
  char **p = &tables[i];
  char *t = *p;
  if (!t)
    return 0;
  i32 j = (prev - t - 4) / 0x8c + 1;
  for (; i < 0x20; i++, p++, j = 0) {
    t = *p;
    if (t) {
      for (; j < 0x80; j++) {
        if (t[0x5c + j * 0x8c])
          return t + j * 0x8c + 4;
      }
    }
  }
  return 0;
}

struct Unk0079dac0Obj {
  void FUN_0079dac0(void *a, char *b, i32 c, i32 d);
};
extern Unk0079dac0Obj g_unk009a92f0;
extern char g_unk0095e41c[];
extern char g_unk0095e390[];

struct Counter0058a390 {
  i32 pad0[3];
  char *tables[0x20];
  void Flush(i32 pi);
};

// FUNCTION: LEGOBATMAN 0x0058a390
void Counter0058a390::Flush(i32 pi) {
  char *p = tables[pi];
  if (p != 0) {
    i32 j = 0;
    char *a = p + 4;
    i32 *b = (i32 *)(p + 0x5c);
    for (; j < 0x80; j++, b = (i32 *)((char *)b + 0x8c), a += 0x8c) {
      if (*(char *)b != 0) {
        g_unk009a92f0.FUN_0079dac0(g_unk0095e390, a, 0, 0);
        j--;
        b = (i32 *)((char *)b - 0x8c);
        a -= 0x8c;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0058a3f0
void __stdcall Unk_0058a3f0(i32 a, i32 b) {}

// FUNCTION: LEGOBATMAN 0x0058a400
void __stdcall Unk_0058a400(i32 a, i32 b) {}

// FUNCTION: LEGOBATMAN 0x0058a410
void Unk_0058a410(void) {}

// FUNCTION: LEGOBATMAN 0x0058a420
void Unk_0058a420(void) {}

// FUNCTION: LEGOBATMAN 0x0058a430
EdRefFog::EdRefFog(char *type_name, char *member_name, i32 offset,
                   i32 member_size, i32 member_attributes, EdControl *control)
    : EdRefConstruct(type_name, member_name, offset, member_size,
                     member_attributes, control, 0) {}

// FUNCTION: LEGOBATMAN 0x0058a470
void EdRefFog::GetMemberData(void *object, i32 requested_type, void *data,
                             i32) {
  RTL_FOG_VIEW *fog = static_cast<RTL_FOG_VIEW *>(object);
  CheckType(requested_type);
  switch (member_offset) {
  case 0x80000002:
    sprintf(static_cast<char *>(data), "Fog%d", ((i32)fog >> 6) & 0xfff);
    break;
  case 0x80000003: {
    f32 *colour = static_cast<f32 *>(data);
    u8 *bytes = fog->colour_bytes;
    f32 channel;
    channel = bytes[0];
    colour[0] = channel * (1.0f / 255.0f);
    channel = bytes[1];
    colour[1] = channel * (1.0f / 255.0f);
    channel = bytes[2];
    colour[2] = channel * (1.0f / 255.0f);
    break;
  }
  case 0x80000004:
    *static_cast<f32 *>(data) = fog->colour_bytes[3] * (1.0f / 128.0f);
    break;
  case 0x80000005: {
    f32 *colour = static_cast<f32 *>(data);
    u8 *bytes = fog->low_quality_colour_bytes;
    f32 channel;
    channel = bytes[0];
    colour[0] = channel * (1.0f / 255.0f);
    channel = bytes[1];
    colour[1] = channel * (1.0f / 255.0f);
    channel = bytes[2];
    colour[2] = channel * (1.0f / 255.0f);
    break;
  }
  case 0x80000006:
    *static_cast<f32 *>(data) =
        fog->low_quality_colour_bytes[3] * (1.0f / 128.0f);
    break;
  case 0x80000007:
    *static_cast<f32 *>(data) = fog->low_quality_density * (1.0f / 128.0f);
    break;
  case 0x80000008:
    *static_cast<f32 *>(data) = fog->depth_of_field_fstop * 0.1f;
    break;
  case 0x80000009: {
    *static_cast<FOGV3 *>(data) = fog->position;
    break;
  }
  }
}

// FUNCTION: LEGOBATMAN 0x0058a5f0
void EdRefFog::SetMemberData(void *object, i32 requested_type, void *data, i32,
                             i16 *) {
  RTL_FOG_VIEW *fog = static_cast<RTL_FOG_VIEW *>(object);
  CheckType(requested_type);
  switch (member_offset) {
  case 0x80000003: {
    f32 *colour = static_cast<f32 *>(data);
    fog->colour = (fog->colour & 0xff000000) |
                  (((static_cast<u32>(colour[2] * 255.0f) & 0xff) << 8 |
                    (static_cast<u32>(colour[1] * 255.0f) & 0xff))
                   << 8) |
                  (static_cast<u32>(colour[0] * 255.0f) & 0xff);
    break;
  }
  case 0x80000004:
    fog->colour_bytes[3] = 0;
    fog->colour |= static_cast<u32>(*static_cast<f32 *>(data) * 128.0f) << 24;
    break;
  case 0x80000005: {
    f32 *colour = static_cast<f32 *>(data);
    fog->low_quality_colour =
        (fog->low_quality_colour & 0xff000000) |
        (((static_cast<u32>(colour[2] * 255.0f) & 0xff) << 8 |
          (static_cast<u32>(colour[1] * 255.0f) & 0xff))
         << 8) |
        (static_cast<u32>(colour[0] * 255.0f) & 0xff);
    break;
  }
  case 0x80000006:
    fog->low_quality_colour_bytes[3] = 0;
    fog->low_quality_colour |=
        static_cast<u32>(*static_cast<f32 *>(data) * 128.0f) << 24;
    break;
  case 0x80000007:
    fog->low_quality_density =
        static_cast<i32>(*static_cast<f32 *>(data) * 128.0f);
    break;
  case 0x80000008:
    fog->depth_of_field_fstop =
        static_cast<u8>(*static_cast<f32 *>(data) * 10.0f);
    break;
  case 0x80000009:
    fog->position = *static_cast<FOGV3 *>(data);
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x0058a880
void __fastcall FUN_0058a880(u32 *prev) {
  Unk0079df00Table *table =
      (Unk0079df00Table *)((EdRegistry *)&g_unk009a92f0)
          ->AddTable1cEntry((u32) "Fog", prev, 0x8400000, "_rtl");
  table->FUN_0079df00(
      new EdRefFog("String", "Name", 0x80000002, 0x40, 0x10000002, 0));
  table->FUN_0079df00(
      new EdRefConstruct("Char", "LEDFile", 0x38, 0, 0x10000100, 0, 0));
  table->FUN_0079df00(
      new EdRefConstruct("Char", "Platform", 0x39, 0, 0x200, 0, 0));
  table->FUN_0079df00(
      new EdRefFog("Colour3", "Fog Colour", 0x80000003, 0, 0, 0));
  table->FUN_0079df00(
      new EdRefFog("Float", "Fog Alpha", 0x80000004, 0, 0x10000000, 0));
  table->FUN_0079df00(
      new EdRefConstruct("Float", "Fog Density", 0x2c, 0, 0, 0, 0));
  table->FUN_0079df00(new EdRefConstruct("Float", "Fog Start", 0, 0, 0, 0, 0));
  table->FUN_0079df00(new EdRefConstruct("Float", "Fog End", 4, 0, 0, 0, 0));
  table->FUN_0079df00(
      new EdRefFog("Colour3", "Haze Colour", 0x80000005, 0, 0, 0));
  table->FUN_0079df00(
      new EdRefFog("Float", "Haze Density", 0x80000006, 0, 0x10000000, 0));
  table->FUN_0079df00(
      new EdRefFog("Float", "Blur Density", 0x80000007, 0, 0, 0));
  table->FUN_0079df00(new EdRefFog("Float", "DOF F-Stop", 0x80000008, 0, 0, 0));
  table->FUN_0079df00(new EdRefConstruct("Float", "Range", 0x1c, 0, 0, 0, 0));
  table->FUN_0079df00(new EdRefFog("VuVec", "Position", 0x80000009, 0, 8, 0));
}

// FUNCTION: LEGOBATMAN 0x0058adb0
void Unk_0058adb0(void) {}

// FUNCTION: LEGOBATMAN 0x0058adc0
i32 FUN_0058adc0(void) {
  i32 n = 0;
  i32 i;
  for (i = 0; i < 32; i++) {
    char *p = g_unk0095e39c[i];
    if (p != 0) {
      i32 j;
      char *q = p + 0x4664;
      for (j = 0; j < 32; j++) {
        if (*(i32 *)(q - 0x4c) != 0)
          n++;
        q += 0x4c;
      }
    }
  }
  return n;
}

// FUNCTION: LEGOBATMAN 0x0058ae20
char *__stdcall FUN_0058ae20(char *item) {
  i32 i;
  i32 j;
  if (item == 0) {
    for (i = 0; i < 32; i++) {
      char *p = g_unk0095e39c[i];
      if (p != 0) {
        for (j = 0; j < 32; j++) {
          if (*(i32 *)(p + 0x4618 + j * 0x4c) != 0)
            return p + 0x4604 + j * 0x4c;
        }
      }
    }
    return 0;
  }
  {
    if (g_unk0095e39c[item[0x38]] == 0)
      return 0;
    i = item[0x38];
    char *p = g_unk0095e39c[i];
    if (p == 0)
      return 0;
    j = (item - p - 0x4604) / 0x4c + 1;
    for (; i < 32; i++) {
      p = g_unk0095e39c[i];
      if (p != 0) {
        for (; j < 32; j++) {
          if (*(i32 *)(p + 0x4618 + j * 0x4c) != 0)
            return p + 0x4604 + j * 0x4c;
        }
      }
      j = 0;
    }
    return 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0058af00
void __stdcall FUN_0058af00(i32 pi) {
  char *p = g_unk0095e39c[pi];
  if (p != 0) {
    i32 j = 0;
    char *a = p + 0x4604;
    i32 *b = (i32 *)(p + 0x4618);
    for (; j < 32; j++, b = (i32 *)((char *)b + 0x4c), a += 0x4c) {
      if (*b != 0) {
        g_unk009a92f0.FUN_0079dac0(g_unk0095e41c, a, 0, 0);
        j--;
        b = (i32 *)((char *)b - 0x4c);
        a -= 0x4c;
      }
    }
  }
}

// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058af60
void edrtlInitBurnset(BURN_SET *set) {
  i32 i;
  set->parameters.enabled = 1;
  set->parameters.start_angle = 0.0f;
  set->parameters.min_intensity = 0.0f;
  set->parameters.end_angle = 180.0f;
  set->parameters.max_intensity = 1.0f;
  set->parameters.intensity = 0.0f;
  set->parameters.intensity_mode = 0;
  set->parameters.dispersion = 0.0f;
  set->parameters.fragment_glow = 4.0f;
  set->parameters.threshold = 0.0f;
  set->parameters.source_available = 0;
  set->parameters.source_direction_x = 0.577f;
  set->parameters.source_direction_y = 0.577f;
  set->parameters.source_direction_z = 0.577f;
  set->parameters.source_inner_radius = 0.0f;
  set->parameters.source_inner_intensity = 1.0f;
  set->parameters.source_outer_radius = 180.0f;
  set->parameters.source_outer_intensity = 0.0f;
  set->parameters.source_falloff_power = 1.0f;
  set->parameters.source_fade_start = 0.0f;
  set->parameters.source_fade_end = 0.0f;
  set->parameters_copy = set->parameters;
  set->overshooting_up = 0;
  set->overshooting_down = 0;
  set->settling = 0;
  set->snap_next = 1;
  set->normal_rate = 1.0f;
  set->overshoot_rate = 4.0f;
  set->overshoot_cutin = 0.2f;
  set->overshoot_amount = 0.5f;
  set->overbright_cap = 1.9f;
  set->overdark_cap = 0.0f;
  set->active_count = 0;
  set->selected_index = -1;
  set->default_radius = 1.0f;
  set->default_falloff = 0.2f;
  set->loaded = 0;
  for (i = 0; i < 32; ++i) {
    set->burnouts[i].active = 0;
  }
}

struct RtlDynLightUnk {
  f32 px, py, pz;
  f32 dx, dy, dz;
  char pad0[0x24 - 0x18];
  f32 c0, c1, c2;
  f32 s0, s1, s2;
  f32 inner, outer;
  f32 p0, p1, p2, p3;
  f32 phase;
  u8 type;
  u8 flags;
  i16 pitch;
  i16 yaw;
  i16 assoc;
  i16 excl;
  f32 blend;
  char pad1[2];
  i16 uid;
  f32 intensity;
  char pad2[0x79 - 0x70];
  i8 prev;
  i8 next;
  u8 modifier;
  void *chain;
  char pad3[0x82 - 0x80];
  i16 w82;
  f32 f84;
  i16 w88;
};
// GLOBAL: LEGOBATMAN 0x0095e248
static u16 rtl_uid_unk = 1;
struct nulstnode_s;
nulstnode_s *NuLstAllocTail(struct nulsthdr_s *list);
void NuVecRotateX(NUVEC *v, NUVEC *v0, i32 a);
void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);

// FUNCTION: LEGOBATMAN 0x0058b120
int RtlDynamicAllocUnk(void) {
  RtlDynLightUnk *light;
  if (rtl_dynamic_pool == 0) {
    return -1;
  }
  light = (RtlDynLightUnk *)NuLstAllocTail(rtl_dynamic_pool);
  if (light != 0) {
    light->px = light->py = light->pz = 0.0f;
    light->inner = 1.0f;
    light->outer = 2.0f;
    light->c0 = 1.0f;
    light->c1 = 1.0f;
    light->c2 = 1.0f;
    light->s0 = 0.5f;
    light->s1 = 0.5f;
    light->s2 = 0.5f;
    light->type = 2;
    light->flags &= 0xfe;
    light->assoc = 0;
    light->excl = 0;
    light->p0 = 0.1f;
    light->p1 = 0.1f;
    light->p2 = 0.1f;
    light->p3 = 0.1f;
    light->phase = 0.0f;
    light->pitch = 0;
    light->yaw = 0;
    light->dx = 0.0f;
    light->dy = 0.0f;
    light->dz = 1.0f;
    light->blend = 0.0f;
    light->intensity = 1.0f;
    light->f84 = 0.5f;
    light->next = -1;
    light->prev = -1;
    light->modifier = 0;
    light->chain = 0;
    light->w82 = 0;
    light->w88 = 0;
    NuVecRotateX((NUVEC *)&light->dx, (NUVEC *)&light->dx, light->pitch);
    NuVecRotateY((NUVEC *)&light->dx, (NUVEC *)&light->dx, light->yaw);
    light->uid = rtl_uid_unk;
    if ((rtl_uid_unk = rtl_uid_unk + 1) == 0) {
      rtl_uid_unk = 1;
    }
    ++rtl_dynamic_cnt;
    return ((u16 *)light)[-2];
  }
  return -1;
}

// from saga legoapi/render/core/rtl.c
// FUNCTION: LEGOBATMAN 0x0058b230
extern "C" void rtlDynamicFree(int id) {
  if (rtl_dynamic_pool != 0 && id >= 0 && id < rtl_dynamic_max) {
    struct nulnkhdr_s *light = NuLstGetByIdx(rtl_dynamic_pool, id);
    if (light != 0) {
      NuLstFree(light);
      --rtl_dynamic_cnt;
    }
  }
}

#include <stddef.h>

// TCS layout, from saga-pc legoapi/render/core/rtl.h
typedef struct RTL_LIGHT { // size 0x8c
  NUVEC position;          // 0x00
  NUVEC direction;         // 0x0c
  NUVEC ambient;           // 0x18
  NUVEC colour;            // 0x24
  NUVEC secondary_colour;  // 0x30
  f32 inner_radius;        // 0x3c
  f32 outer_radius;        // 0x40
  f32 parameters[4];       // 0x44
  f32 phase_timer;         // 0x54
  u8 type;                 // 0x58

  union { // size 0x1
    u8 flags;

    struct {                 // size 0x1
      u8 disabled : 1;       // 0x59:0
      u8 cast_shadow : 1;    // 0x59:1
      u8 has_specular : 1;   // 0x59:2
      u8 reserved_flags : 5; // 0x59:3
    };
  }; // 0x59

  i16 pitch;                      // 0x5a
  i16 yaw;                        // 0x5c
  i16 association_mask;           // 0x5e
  i16 exclusion_mask;             // 0x60
  u8 unknown_62[2];               // 0x62
  f32 blend_period;               // 0x64
  u16 user_id;                    // 0x68
  i16 uid;                        // 0x6a
  f32 intensity;                  // 0x6c
  f32 blend_rate;                 // 0x70
  f32 blend;                      // 0x74
  u8 group_id;                    // 0x78
  i8 next_index;                  // 0x79
  i8 previous_index;              // 0x7a
  i8 modifier;                    // 0x7b
  struct RTL_LIGHT *chain_lights; // 0x7c
  i16 led_file;
  /* Placeable::CurrentLedFile when the editor creates it */ // 0x80
  u8 unknown_82[2];                                          // 0x82
  f32 cone_cosine;                                           // 0x84
  u8 unknown_88[4];                                          // 0x88
} RTL_LIGHT;

struct RtlDirectionEntry;
extern "C" i32 rtlFindByUserId(RtlDirectionEntry *entries, u32 user_id);
// FUNCTION: LEGOBATMAN 0x0058b270
i32 rtlDynamicAllocTemplate(char *set, i32 user_id) {
  i32 template_id;
  i32 id;
  RTL_LIGHT *light;
  template_id = rtlFindByUserId((RtlDirectionEntry *)set, user_id);
  if (template_id >= 0) {
    id = RtlDynamicAllocUnk();
    if (id >= 0) {
      light = (RTL_LIGHT *)NuLstGetByIdx(rtl_dynamic_pool, id);
      *light = ((RTL_LIGHT *)(set + 4))[template_id];
      return id;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0058b2d0
i32 rtlDynamicSetType(i32 id, i32 type) {
  RTL_LIGHT *light;
  if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
    return 0;
  }
  if ((u32)(type - 1) <= 8) {
    light = (RTL_LIGHT *)NuLstGetByIdx(rtl_dynamic_pool, id);
    if (light != NULL) {
      light->type = (u8)type;
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0058b320
i32 rtlDynamicSetPos(i32 id, NUVEC *position) {
  RTL_LIGHT *light;
  if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
    return 0;
  }
  light = (RTL_LIGHT *)NuLstGetByIdx(rtl_dynamic_pool, id);
  if (light != NULL && position != NULL) {
    light->position = *position;
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0058b370
i32 FUN_0058b370(i32 id, NUVEC *position) {
  RTL_LIGHT *light;
  if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
    return 0;
  }
  light = (RTL_LIGHT *)NuLstGetByIdx(rtl_dynamic_pool, id);
  if (light != NULL && position != NULL) {
    *position = light->position;
    return 1;
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058b3c0
i32 rtlDynamicSetRadii(i32 id, f32 inner, f32 outer) {
  RTL_LIGHT *light;
  if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
    return 0;
  }
  light = (RTL_LIGHT *)NuLstGetByIdx(rtl_dynamic_pool, id);
  if (light != NULL) {
    light->inner_radius = inner;
    light->outer_radius = inner > outer ? inner : outer;
    return 1;
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058b430
i32 rtlDynamicSetColours(i32 id, NUVEC *colour, NUVEC *secondary) {
  RTL_LIGHT *light;
  if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
    return 0;
  }
  light = (RTL_LIGHT *)NuLstGetByIdx(rtl_dynamic_pool, id);
  if (light == NULL || (colour == NULL && secondary == NULL)) {
    return 0;
  }
  if (colour != NULL) {
    light->colour = *colour;
  }
  if (secondary != NULL) {
    light->secondary_colour = *secondary;
  }
  return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058b4a0
i32 rtlDynamicEnable(i32 id, i32 enabled) {
  RTL_LIGHT *light;
  i32 previous;
  if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
    return 0;
  }
  light = (RTL_LIGHT *)NuLstGetByIdx(rtl_dynamic_pool, id);
  if (light != NULL) {
    previous = !light->disabled;
    light->disabled = enabled == 0;
    return previous;
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058b4f0
i32 rtlDynamicSetDirection(i32 id, NUVEC *direction) {
  RTL_LIGHT *light;
  if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
    return 0;
  }
  light = (RTL_LIGHT *)NuLstGetByIdx(rtl_dynamic_pool, id);
  if (light != NULL && direction != NULL) {
    light->direction = *direction;
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0058b540
i32 Unk_0058b540(i32 id, f32 value) {
  if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
    return 0;
  }
  RtlDynLightUnk *light = (RtlDynLightUnk *)NuLstGetByIdx(rtl_dynamic_pool, id);
  if (light != NULL) {
    *(u16 *)&light->w82 = (u16)(value * 65535.0f);
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0058b5b0
i32 Unk_0058b5b0(i32 id, f32 value) {
  if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
    return 0;
  }
  RtlDynLightUnk *light = (RtlDynLightUnk *)NuLstGetByIdx(rtl_dynamic_pool, id);
  if (light != NULL) {
    value = 0.0f > (value < 2.0f ? value : 2.0f)
                ? 0.0f
                : (value < 2.0f ? value : 2.0f);
    *(u16 *)&light->w88 = (u16)(value * 0.5 * 65535.0);
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0058b690
i32 Unk_0058b690(i32 id, f32 value) {
  if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
    return 0;
  }
  RtlDynLightUnk *light = (RtlDynLightUnk *)NuLstGetByIdx(rtl_dynamic_pool, id);
  if (light != NULL) {
    light->f84 = value;
    return 1;
  }
  return 0;
}

// Called with 0/1 around level loading; returns the previous value.
// FUNCTION: LEGOBATMAN 0x0058b6d0
int SetUnk0095e230(int value) {
  int old = g_unk_0095e230;
  g_unk_0095e230 = value;
  return old;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_0058b6d0(f32 *v, f32 a, i32 i) {
  v[3] = NuFdiv(a, v[4]);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_unk_0058b6d0(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_3_unk_0058b6d0(f32 *v, f32 a, i32 i) {
  NuVecZeroInline(v + 80);
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_00589010(f32 *v) { NuVecAddInline(v, v + 4, v + 8); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_005890b0(f32 *v, i32 i) {
  NuMtxSetTransInline(v + 16, v);
}

// TCS layout, from saga-pc legoapi/render/core/rtl.h
typedef struct rtl_fog_migration_s { // size 0x4c
  f32 start;                         // 0x00
  f32 end;                           // 0x04

  union { // size 0x4
    u32 colour;
    u8 colour_bytes[4]; /* r, g, b and the fog alpha (against 128) */
  }; // 0x08

  i32 low_quality_density; // 0x0c

  union { // size 0x4
    u32 low_quality_colour;
    u8 low_quality_colour_bytes[4]; /* r, g, b and the haze density (against
                                       128) */
  }; // 0x10

  i32 type;                // 0x14
  u8 depth_of_field_fstop; // 0x18
  u8 unknown_19[3];        // 0x19
  f32 radius;              // 0x1c
  NUVEC position;          // 0x20
  f32 density;             // 0x2c
  f32 start_psp;           // 0x30
  f32 end_psp;             // 0x34
  i16 led_file;
  /* Placeable::CurrentLedFile when the editor creates it */ // 0x38
  u8 unknown_3a[2];                                          // 0x3a
  f32 density_wii;                                           // 0x3c
  u8 unknown_40[0xc];                                        // 0x40
} RTL_FOG_MIGRATION;

// TCS layout, from saga-pc legoapi/render/core/rtl.h
typedef struct RTL_SET { // size 0x4f84
  u32 header;            // 0x0000

  union { // size 0x4600
    RTL_LIGHT lights[128];

    /* Version 2 and 3 files kept their fog table in the light slots from 64
     * onwards. */
    struct {                            // size 0x2c80
      RTL_LIGHT low_lights[64];         // 0x0004
      RTL_FOG_MIGRATION legacy_fog[32]; // 0x2304
    };
  }; // 0x0004

  RTL_FOG_MIGRATION fog[32]; // 0x4604
} RTL_SET;

extern RTL_SET *curr_set;

struct nulst_s *NuLstCreateBuff(int count, int size, VARIPTR *buffer,
                                VARIPTR end, int alignment);

typedef struct nulnkhdr_s { // size 0x10
  struct nulsthdr_s *owner; // 0x0
  struct nulnkhdr_s *next;  // 0x4
  struct nulnkhdr_s *prev;  // 0x8
  u16 id;                   // 0xc
  u16 is_used : 1;          // 0xe:0
} NULNKHDR;

struct nulsthdr_s {       // size 0x20
  NULNKHDR *free;         // 0x00
  NULNKHDR *free_tail;    // 0x04
  NULNKHDR *head;         // 0x08
  NULNKHDR *tail;         // 0x0c
  u16 element_count;      // 0x10
  u16 element_size;       // 0x12
  u16 element_size_total; // 0x14
  i16 used_count;         // 0x16
  u32 safe_thread;        // 0x18
  u16 padding[2];         // 0x1c
};
typedef struct nulsthdr_s NULSTHDR;

NULNKHDR *NuLstGetNext(NULSTHDR *list, NULNKHDR *node);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058b6e0
i32 rtlResetDynamic(void) {
  if (rtl_dynamic_pool != NULL) {
    NULNKHDR *entry = NuLstGetNext(rtl_dynamic_pool, NULL);
    while (entry != NULL) {
      NULNKHDR *next = NuLstGetNext(rtl_dynamic_pool, entry);
      NuLstFree(entry);
      entry = next;
    }
    rtl_dynamic_cnt = 0;
  }
  return rtl_dynamic_max;
}

// FUNCTION: LEGOBATMAN 0x0058b730
// from saga-pc gameapi/rtl.cpp
i32 rtlInitDynamic(VARIPTR *buffer, VARIPTR end, i32 max_lights) {
  rtl_dynamic_pool = (struct nulsthdr_s *)NuLstCreateBuff(
      max_lights, sizeof(RTL_LIGHT), buffer, end, 0x10);
  rtl_dynamic_max = max_lights;
  rtl_dynamic_cnt = 0;
  return max_lights;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058b770
RTL_LIGHT *rtlAlloc(void) {
  i32 i;
  if (curr_set != NULL) {
    for (i = 0; i < 128; ++i) {
      if (curr_set->lights[i].type == 0) {
        return &curr_set->lights[i];
      }
    }
  }
  return NULL;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058b7b0
void rtlFree(RTL_LIGHT *light) {
  i32 index;
  RTL_LIGHT *entry;
  RTL_LIGHT *next;
  if (light->next_index != -1 && light->previous_index == -1) {
    while (light->next_index != -1) {
      rtlFree(&curr_set->lights[light->next_index]);
    }
  }
  if (light->previous_index != -1) {
    curr_set->lights[light->previous_index].next_index = light->next_index;
    if (light->next_index != -1) {
      curr_set->lights[light->next_index].previous_index =
          light->previous_index;
    }
  }
  index = light - curr_set->lights;
  for (entry = curr_set->lights; entry < &curr_set->lights[128]; ++entry) {
    if (entry->next_index >= index) {
      --entry->next_index;
    }
    if (entry->previous_index >= index) {
      --entry->previous_index;
    }
  }
  next = light + 1;
  while (light < &curr_set->lights[128] && light->type != 0) {
    *light = *next;
    ++light;
    ++next;
  }
  --light;
  light->type = 0;
}

// FUNCTION: LEGOBATMAN 0x0058b8f0
void Unk_0058b8f0(i32 type) {
  i32 i = 0;
  while (i < 128) {
    if (curr_set->lights[i].type == type) {
      rtlFree(&curr_set->lights[i]);
      i = 0;
    } else {
      i++;
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058b940
RTL_FOG_MIGRATION *fogAlloc(void) {
  i32 i;
  if (curr_set != NULL) {
    for (i = 0; i < 32; ++i) {
      if (curr_set->fog[i].type == 0) {
        return &curr_set->fog[i];
      }
    }
  }
  return NULL;
}

extern i32 modifier_cnt;

extern char **modifier_names;

// GLOBAL: LEGOBATMAN 0x0095e258
extern f32 *modifiers;

typedef struct RTL_DATA {                  // size 0x2ec
  struct RTL_LIGHT *directional_lights[3]; // 0x000
  f32 directional_strengths[3];            // 0x00c
  struct RTL_LIGHT *ambient_lights[3];     // 0x018
  f32 ambient_strengths[3];                // 0x024
  struct RTL_LIGHT *anti_lights[3];        // 0x030
  f32 anti_strengths[3];                   // 0x03c
  i32 anti_light_count;                    // 0x048
  struct RTL_LIGHT *point_lights[5];       // 0x04c
  f32 point_strengths[5];                  // 0x060
  i32 point_light_count;                   // 0x074
  struct RTL_LIGHT *spot_lights[1];        // 0x078
  f32 spot_strengths[1];                   // 0x07c
  i32 spot_light_count;                    // 0x080
  struct RTL_LIGHT *cached_light;          // 0x084
  NUVEC shadow_direction;                  // 0x088
  f32 cached_value;                        // 0x094
  NUVEC previous_shadow_direction;         // 0x098
  f32 previous_shadow_value;               // 0x0a4
  f32 shadow_blend;                        // 0x0a8
  u16 cached_light_uid;                    // 0x0ac
  u16 unknown_ae;                          // 0x0ae
  NUVEC intensity_vectors[3];              // 0x0b0
  NUVEC direction[3];                      // 0x0d4
  NUVEC ambient;                           // 0x0f8
  NUVEC point_colours[5];                  // 0x104
  NUVEC4 point_positions[5];               // 0x140
  NUVEC spot_colours[1];                   // 0x190
  NUVEC4 spot_positions[1];                // 0x19c
  NUVEC4 spot_directions[1];               // 0x1ac
  u32 unknown_1bc[0x44];                   // 0x1bc
  NUVEC blended_shadow_direction;          // 0x2cc
  f32 blended_shadow_value;                // 0x2d8
  NUVEC specular_direction;                // 0x2dc
  f32 specular_value;                      // 0x2e8
} RTL_DATA;

struct Unk0058b970Elem {
  char d[0x4c];
};
struct Unk0058b970Owner {
  char pad[0x4f84];
};
extern Unk0058b970Owner *g_unk00a37420;

// FUNCTION: LEGOBATMAN 0x0058b970
void FUN_0058b970(Unk0058b970Elem *e) {
  *(i32 *)(e->d + 0x14) = 0;
  Unk0058b970Elem *n = e + 1;
  while (n < (Unk0058b970Elem *)((char *)g_unk00a37420 + 0x4f84)) {
    *e = *n;
    n++;
    e++;
  }
  memset(e, 0, 0x4c);
}

// GLOBAL: LEGOBATMAN 0x0095e23c
static NUVEC g_unk0095e23c = {0.1f, 0.1f, 0.1f};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058b9d0
void rtlSetShadowFlickerScale(NUVEC *scale) { g_unk0095e23c = *scale; }

// GLOBAL: LEGOBATMAN 0x0095e238
extern f32 g_unk0095e238;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058b9f0
void rtlSetShadowFlickerBlendTime(f32 time) {
  if (time != 0.0f) {
    g_unk0095e238 = 1.0f / time;
  } else {
    g_unk0095e238 = 10000.0f;
  }
}

// Lookup grid stored behind an RTL_SET by FUN_0058ba30.
struct RtlIndexGrid { // size 0x28
  i32 enabled;        // 0x00
  u32 pad04[2];
  i32 width;    // 0x0c
  i32 depth;    // 0x10
  f32 scale;    // 0x14
  f32 offset_x; // 0x18
  f32 offset_z; // 0x1c
  i8 **cells;   // 0x20
  u32 pad24;
};

#include <float.h>
#ifndef MIN
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif

// FUNCTION: LEGOBATMAN 0x0058ba20
void Unk_0058ba20(void) {}

// from saga-pc gameapi/rtl.cpp (IndexLights)
// STUB: LEGOBATMAN 0x0058ba30
void FUN_0058ba30(RTL_SET *set, VARIPTR *buffer, void *buffer_end) {
  RTL_LIGHT *light;
  f32 minimum_x;
  f32 maximum_x;
  f32 maximum_z;
  f32 minimum_z;
  i32 column;
  i32 row;
  i32 index;
  i32 count;
  RtlIndexGrid *grid;
  f32 size_x;
  f32 size_z;
  i8 *indices;

  grid = (RtlIndexGrid *)buffer->void_ptr;
  buffer->addr += sizeof(RtlIndexGrid);
  memset(grid, 0, sizeof(*grid));
  minimum_x = FLT_MAX;
  maximum_x = -FLT_MAX;
  minimum_z = FLT_MAX;
  maximum_z = -FLT_MAX;
  for (light = set->lights; light->type != 0; ++light) {
    minimum_x = MIN(minimum_x, light->position.x - light->outer_radius);
    maximum_x = MAX(maximum_x, light->position.x + light->outer_radius);
    minimum_z = MIN(minimum_z, light->position.z - light->outer_radius);
    maximum_z = MAX(maximum_z, light->position.z + light->outer_radius);
  }

  if (minimum_x > maximum_x || minimum_z > maximum_z) {
    return;
  }
  grid->offset_x = -minimum_x;
  grid->offset_z = -minimum_z;
  size_x = maximum_x - minimum_x;
  size_z = maximum_z - minimum_z;
  if (size_x <= 0.0f || size_z <= 0.0f) {
    return;
  }
  if (size_x > size_z) {
    grid->width = 16;
    count = (i32)((size_z * 16.0f) / size_x) + 1;
    grid->depth = count > 16 ? 16 : count;
    grid->scale = 16.0f / size_x;
  } else {
    grid->depth = 16;
    count = (i32)((size_x * 16.0f) / size_z) + 1;
    grid->width = count > 16 ? 16 : count;
    grid->scale = 16.0f / size_z;
  }

  grid->cells = (i8 **)((buffer->addr + 3) & ~3u);
  buffer->addr = (buffer->addr + 3) & ~3u;
  buffer->addr += grid->width * grid->depth * sizeof(char *);

  for (row = 0; row < grid->depth; ++row) {
    minimum_z = (f32)(row) / grid->scale - grid->offset_z;
    maximum_z = (f32)(row + 1) / grid->scale - grid->offset_z;
    for (column = 0; column < grid->width; ++column) {
      grid->cells[row * grid->width + column] = (i8 *)buffer->void_ptr;
      ++buffer->addr;
      indices = grid->cells[row * grid->width + column];
      *indices = 0;
      minimum_x = (f32)(column) / grid->scale - grid->offset_x;
      maximum_x = (f32)(column + 1) / grid->scale - grid->offset_x;
      for (index = 0, light = set->lights; light->type != 0; ++index, ++light) {
        if (light->type == 5 ||
            !(light->position.x + light->outer_radius < minimum_x ||
              light->position.x - light->outer_radius > maximum_x ||
              light->position.z + light->outer_radius < minimum_z ||
              light->position.z - light->outer_radius > maximum_z)) {
          ++*indices;
          indices[*indices] = (i8)index;
          ++buffer->addr;
        }
      }
    }
  }
  grid->enabled = 1;
}

// GLOBAL: LEGOBATMAN 0x0095e234
extern i32 g_unk0095e234;
// GLOBAL: LEGOBATMAN 0x00851084
extern const f32 g_unk00851084;
void Unk_00588c70(char *path);
extern "C" i32 NuFileLoadBuffer(char *filepath, void *buf, i32 buf_size);

static inline void RtlVecClear(NUVEC *v) { v->x = v->y = v->z = 0.0f; }

// from saga-pc gameapi/rtl.cpp (rtlLoadSet)
// FUNCTION: LEGOBATMAN 0x0058bd60
void *FUN_0058bd60(const char *path, u32 *buffer, void *buffer_end) {
  RTL_SET *set;
  i32 i;
  *buffer = (*buffer + 3) & ~3u;
  set = (RTL_SET *)*buffer;
  memset(set, 0, sizeof(*set));
  NuFileLoadBuffer((char *)path, (void *)*buffer, (u32)buffer_end - *buffer);
  switch (set->header) {
  case 1:
    Unk_00588c70((char *)path);
    break;
  case 2:
    set->legacy_fog[0].radius = g_unk00851084;
    RtlVecClear(&set->legacy_fog[0].position);
    set->legacy_fog[0].type = 1;
    for (i = 1; i < 32; ++i) {
      set->legacy_fog[i].type = 0;
    }
  case 3:
    i = 32;
    while (i--) {
      set->fog[i] = set->legacy_fog[i];
    }
    for (i = 64; i < 128; ++i) {
      set->lights[i].type = 0;
    }
  case 4:
    for (i = 0; i < 128; ++i) {
      set->lights[i].next_index = -1;
      set->lights[i].previous_index = -1;
      set->lights[i].modifier = 0;
      set->lights[i].intensity = 1.0f;
    }
  case 5:
    for (i = 0; i < 32; ++i) {
      if (set->fog[i].type != 0) {
        *(f32 *)&set->fog[i].unknown_40[0] = 0.0f;
        *(f32 *)&set->fog[i].unknown_40[4] = 1.0f;
      }
    }
  case 6:
    for (i = 0; i < 32; ++i) {
      set->fog[i].unknown_19[0] = set->fog[i].depth_of_field_fstop <= 220;
    }
  default:
    for (i = 0; i < 128; ++i) {
      set->lights[i].uid = rtl_uid_unk++;
      if (rtl_uid_unk == 0) {
        rtl_uid_unk = 1;
      }
      set->lights[i].chain_lights = set->lights;
    }
    break;
  }
  set->header = g_unk0095e234;
  *buffer += sizeof(*set);
  FUN_0058ba30(set, (VARIPTR *)buffer, buffer_end);
  return set;
}

struct Unk58bf70Vec {
  f32 x, y, z;
};
extern Unk58bf70Vec g_unk009695f8;

int NuFileOpen(char *path, int mode);
int NuFileWrite(int file, void *data, int size);
void NuFileClose(int file);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058bf20
void rtlSaveSet(char *path, RTL_SET *set) {
  int file = NuFileOpen(path, 1);
  if (file != 0) {
    NuFileWrite(file, set, sizeof(RTL_SET));
    NuFileClose(file);
  }
}

// FUNCTION: LEGOBATMAN 0x0058bf60
Unk0058b970Owner *Unk_0058bf60(void) { return g_unk00a37420; }

// FUNCTION: LEGOBATMAN 0x0058bf70
void rtlResetEx(char *o, i32 flag) {
  Unk58bf70Vec zero;
  zero.x = 0.0f;
  zero.y = 0.0f;
  zero.z = 0.0f;
#define F(off) (*(f32 *)(o + (off)))
#define I(off) (*(i32 *)(o + (off)))
  for (i32 i = 0; i < 3; i++) {
    ((void **)o)[i] = 0;
    ((f32 *)(o + 0xc))[i] = 0.0f;
  }
  for (i32 j = 0; j < 3; j++) {
    ((f32 *)(o + 0x24))[j] = 0.0f;
    ((void **)(o + 0x18))[j] = 0;
  }
  I(0x48) = 0;
  for (i32 k = 0; k < 5; k++) {
    F(0x60 + k * 4) = 0.0f;
    I(0x4c + k * 4) = 0;
  }
  I(0x74) = 0;
  for (i32 n = 0; n < 1; n++) {
    F(0x7c + n * 4) = 0.0f;
    I(0x78 + n * 4) = 0;
  }
  (*(Unk58bf70Vec *)(o + 0xf8)) = zero;
  F(0x2c8) = 1.0f;
  I(0x80) = 0;
  for (i32 q = 0; q < 3; q++) {
    ((Unk58bf70Vec *)(o + 0xb0))[q] = zero;
    ((Unk58bf70Vec *)(o + 0xd4))[q] = g_unk009695f8;
  }
  F(0x2dc) = 1.0f;
  F(0x2e0) = 0.0f;
  F(0x2e4) = 0.0f;
  if (flag != 0) {
    F(0x94) = 0.0f;
    I(0x84) = 0;
    F(0xa8) = 0.0f;
    *(u16 *)(o + 0xac) = 0;
    F(0x2d8) = 0.0f;
  }
#undef F
#undef I
}

// GLOBAL: LEGOBATMAN 0x00a3747c
extern i32 g_unk00a3747c;

// FUNCTION: LEGOBATMAN 0x0058c0f0
void Unk_0058c0f0(char *o) { rtlResetEx(o, 0); }

// FUNCTION: LEGOBATMAN 0x0058c100
// Original: edx = lighting data, edi = light, strength and flag on the stack
// (register convention; callers are in 0x58cc00).
// Top-N insertion sort of a light into the per-kind slot tables of the data.
static void FUN_0058c100(char *d, RTL_LIGHT *light, f32 v, i32 flag) {
  i32 i;
  i32 j;
#define IDS(o) ((RTL_LIGHT **)(d + (o)))
#define VALS(o) ((f32 *)(d + (o)))
  switch (light->type) {
  default:
    if (flag != 0) {
      if (light->type == 9) {
        for (i = 0; i < 1; i++) {
          if (VALS(0x7c)[i] < v) {
            for (j = 0; j != i; j--) {
              IDS(0x78)[j] = IDS(0x78)[j - 1];
              VALS(0x7c)[j] = VALS(0x7c)[j - 1];
            }
            IDS(0x78)[i] = light;
            VALS(0x7c)[i] = v;
            i32 *n = (i32 *)(d + 0x80);
            *n = *n + 1 < 1 ? *n + 1 : 1;
            return;
          }
        }
      } else {
        for (i = 0; i < 5; i++) {
          if (VALS(0x60)[i] < v) {
            for (j = 4; j != i; j--) {
              IDS(0x4c)[j] = IDS(0x4c)[j - 1];
              VALS(0x60)[j] = VALS(0x60)[j - 1];
            }
            IDS(0x4c)[i] = light;
            VALS(0x60)[i] = v;
            i32 *n = (i32 *)(d + 0x74);
            *n = *n + 1 < 5 ? *n + 1 : 5;
            return;
          }
        }
      }
    } else {
      for (i = 0; i < 3; i++) {
        if (VALS(0x0c)[i] < v) {
          for (j = 2; j != i; j--) {
            IDS(0x00)[j] = IDS(0x00)[j - 1];
            VALS(0x0c)[j] = VALS(0x0c)[j - 1];
          }
          IDS(0x00)[i] = light;
          VALS(0x0c)[i] = v;
          return;
        }
      }
    }
    break;
  case 1:
    for (i = 0; i < 3; i++) {
      if (VALS(0x24)[i] < v) {
        for (j = 2; j != i; j--) {
          IDS(0x18)[j] = IDS(0x18)[j - 1];
          VALS(0x24)[j] = VALS(0x24)[j - 1];
        }
        IDS(0x18)[i] = light;
        VALS(0x24)[i] = v;
        return;
      }
    }
    break;
  }
#undef IDS
#undef VALS
  g_unk00a3747c = 1;
}

// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058c2b0
static __declspec(noinline) void InsertAntiLight(RTL_LIGHT *light,
                                                 RTL_DATA *data, f32 strength) {
  if (data->anti_light_count < 3) {
    data->anti_lights[data->anti_light_count] = light;
    data->anti_strengths[data->anti_light_count] = strength;
    ++data->anti_light_count;
  }
}

// Keeps InsertAntiLight alive and static until its caller (0x58cc00) is in
// this file.
void Unk_InlineUser_0058c2b0(RTL_LIGHT *light, RTL_DATA *data, f32 strength) {
  InsertAntiLight(light, data, strength);
}

// from saga-pc gameapi/rtl.cpp
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058c2d0
static f32 ApplyAntilights(RTL_LIGHT *light, RTL_DATA *lighting_data,
                           f32 strength) {
  i32 index;
  f32 anti_strength = 0.0f;
  for (index = 0; index < lighting_data->anti_light_count; ++index) {
    if (lighting_data->anti_lights[index]->association_mask == 0 ||
        ((u16)(lighting_data->anti_lights[index]->association_mask) &
         (u16)(light->association_mask)) != 0) {
      anti_strength = anti_strength > lighting_data->anti_strengths[index]
                          ? anti_strength
                          : lighting_data->anti_strengths[index];
    }
  }
  strength *= 1.0f - anti_strength;
  return strength;
}

// Keeps ApplyAntilights alive, emitted out-of-line with the
// original's convention, until its real caller (0x58c560) is matched.
void Unk_InlineUser_0058c2d0(RTL_LIGHT *light, RTL_DATA *lighting_data,
                             f32 strength) {
  ApplyAntilights(light, lighting_data, strength);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058c410
void rtlSetModifiers(f32 *values, char **names, i32 count) {
  modifiers = values;
  modifier_names = names;
  modifier_cnt = count > 32 ? 32 : count;
}

// GLOBAL: LEGOBATMAN 0x0095e268
extern char *g_unk0095e268[16];
// GLOBAL: LEGOBATMAN 0x0095e2a8
extern char *g_unk0095e2a8[16];

// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058b070
void rtlSetAssocName(i32 index, char *name) {
  if (index < 16) {
    g_unk0095e268[index] = name;
  }
}

// FUNCTION: LEGOBATMAN 0x0058b090
void rtlSetUserIdName(i32 index, char *name) {
  if (index < 16 && index > 0) {
    g_unk0095e2a8[index] = name;
  }
}

struct RtlDirectionEntry { // size 0x8c
  u8 pad00[0x5c];
  u8 active; // 0x5c
  u8 pad5d[0x0f];
  u16 user_id; // 0x6c
  u8 pad6e[0x1e];
};

// FUNCTION: LEGOBATMAN 0x0058b0b0
extern "C" i32 rtlFindByUserId(RtlDirectionEntry *entries, u32 user_id) {
  if (entries != NULL) {
    for (i32 i = 0; i < 0x80; i++) {
      if (entries[i].active != 0 && entries[i].user_id == user_id) {
        return i;
      }
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0058b0f0
extern "C" i32 rtlGetDirection(RtlDirectionEntry *entries, u32 index,
                               void **out) {
  if (entries != NULL && out != NULL && index <= 0x80) {
    *out = (u8 *)&entries[index] + 0x10;
    return 1;
  }
  return 0;
}

extern i32 rtltimer1;
extern f32 rtltimer1adv;
void NuTimeBarSlotReset(i32 a, i32 b);

static __inline void NuVecClear(NUVEC *v) { v->x = v->y = v->z = 0.0f; }

extern "C" i32 dat_029f1b40;
extern "C" i32 dat_029f1b44;
extern "C" i32 dat_029f1b48;
// FUNCTION: LEGOBATMAN 0x0058c440
void FUN_0058c440(char *obj) {
  FUN_00588d90((V3 *)(obj + 0xd4), (V3 *)(obj + 0xb0), (V3 *)(obj + 0xe0),
               (V3 *)(obj + 0xbc), (V3 *)(obj + 0xec), (V3 *)(obj + 0xc8));
  i32 *amb = (i32 *)(obj + 0xf8);
  dat_029f1b40 = amb[0];
  dat_029f1b44 = amb[1];
  dat_029f1b48 = amb[2];
  NuRndrSetAmbientLightPS((NUVEC *)amb);
}

// FUNCTION: LEGOBATMAN 0x0058c4b0
void FUN_0058c4b0(char *obj) {
  FUN_00588e50((V3 *)(obj + 0xd4), (V3 *)(obj + 0xb0), (V3 *)(obj + 0xe0),
               (V3 *)(obj + 0xbc), (V3 *)(obj + 0xec), (V3 *)(obj + 0xc8));
}

// FUNCTION: LEGOBATMAN 0x0058c4f0
void FUN_0058c4f0(char *obj) {
  if (*(f32 *)(obj + 0x2e8) > 0.0f) {
    FUN_00588f40((NUVEC *)(obj + 0x2dc), NULL);
  }
}

void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
// GLOBAL: LEGOBATMAN 0x029f3d20
extern NUMTX CameraMtx;
// GLOBAL: LEGOBATMAN 0x00969604
extern NUVEC g_unk00969604;
// GLOBAL: LEGOBATMAN 0x00ad3b80
extern NUVEC4 g_unk00ad3b80;

// FUNCTION: LEGOBATMAN 0x0058c560
static void rtlCalcLights(NUVEC *position, NUMTX *rotation, f32 scale,
                          RTL_DATA *lighting_data) {
  i32 slot;
  f32 strength;
  NUVEC zero;
  zero.z = zero.y = zero.x = 0.0f;
  for (slot = 0; slot < 3; ++slot) {
    if (lighting_data->directional_lights[slot] != NULL) {
      i32 invalid = 0;
      switch (lighting_data->directional_lights[slot]->type) {
      case 4:
        lighting_data->direction[slot] =
            lighting_data->directional_lights[slot]->direction;
        break;
      case 2:
        if (position == NULL) {
          invalid = 1;
        } else {
          NuVecSub(&lighting_data->direction[slot],
                   &lighting_data->directional_lights[slot]->position,
                   position);
          NuVecNorm(&lighting_data->direction[slot],
                    &lighting_data->direction[slot]);
        }
        break;
      case 9:
        if (position == NULL) {
          invalid = 1;
        } else {
          NuVecSub(&lighting_data->direction[slot],
                   &lighting_data->directional_lights[slot]->position,
                   position);
          NuVecNorm(&lighting_data->direction[slot],
                    &lighting_data->direction[slot]);
        }
        break;
      case 3:
      case 6:
      case 8:
        if (position == NULL) {
          invalid = 1;
        } else {
          NuVecSub(&lighting_data->direction[slot],
                   &lighting_data->directional_lights[slot]->position,
                   position);
          NuVecNorm(&lighting_data->direction[slot],
                    &lighting_data->direction[slot]);
        }
        break;
      default:
        lighting_data->direction[slot].x = 0;
        lighting_data->direction[slot].y = 0;
        lighting_data->direction[slot].z = 1;
        NuVecRotateX(&lighting_data->direction[slot],
                     &lighting_data->direction[slot],
                     lighting_data->directional_lights[slot]->pitch);
        NuVecRotateY(&lighting_data->direction[slot],
                     &lighting_data->direction[slot],
                     lighting_data->directional_lights[slot]->yaw);
        NuVecMtxRotate(&lighting_data->direction[slot],
                       &lighting_data->direction[slot], &CameraMtx);
        lighting_data->directional_strengths[slot] = 1.0f;
        break;
      }
      if (invalid) {
        lighting_data->intensity_vectors[slot] = zero;
      } else {
        strength = ApplyAntilights(
            lighting_data->directional_lights[slot], lighting_data,
            lighting_data->directional_strengths[slot] *
                lighting_data->directional_lights[slot]->intensity);
        lighting_data->intensity_vectors[slot].x =
            lighting_data->directional_lights[slot]->ambient.x * strength;
        lighting_data->intensity_vectors[slot].y =
            lighting_data->directional_lights[slot]->ambient.y * strength;
        lighting_data->intensity_vectors[slot].z =
            lighting_data->directional_lights[slot]->ambient.z * strength;
      }
    } else {
      lighting_data->intensity_vectors[slot] = zero;
      lighting_data->direction[slot] = g_unk00969604;
    }
    if (rotation != NULL) {
      NuVecMtxRotate(&lighting_data->direction[slot],
                     &lighting_data->direction[slot], rotation);
    }
  }
  for (slot = 0; slot < lighting_data->point_light_count; ++slot) {
    if (lighting_data->point_lights[slot] != NULL) {
      i32 invalid = 0;
      switch (lighting_data->point_lights[slot]->type) {
      case 2:
        *(NUVEC *)&lighting_data->point_positions[slot] =
            lighting_data->point_lights[slot]->position;
        lighting_data->point_positions[slot].w =
            MAX(lighting_data->point_lights[slot]->inner_radius,
                lighting_data->point_lights[slot]->outer_radius);
        break;
      default:
        invalid = 1;
        break;
      }
      if (invalid) {
        lighting_data->point_colours[slot] = zero;
      } else {
        strength = lighting_data->point_lights[slot]->intensity *
                   lighting_data->point_strengths[slot];
        lighting_data->point_colours[slot].x =
            lighting_data->point_lights[slot]->ambient.x * strength;
        lighting_data->point_colours[slot].y =
            lighting_data->point_lights[slot]->ambient.y * strength;
        lighting_data->point_colours[slot].z =
            lighting_data->point_lights[slot]->ambient.z * strength;
      }
    } else {
      lighting_data->point_colours[slot] = zero;
      lighting_data->point_positions[slot] = g_unk00ad3b80;
    }
    if (rotation != NULL) {
      NuVecMtxTransform((NUVEC *)&lighting_data->point_positions[slot],
                        (NUVEC *)&lighting_data->point_positions[slot],
                        rotation);
    }
  }
  for (slot = 0; slot < lighting_data->spot_light_count; ++slot) {
    if (lighting_data->spot_lights[slot] != NULL) {
      i32 invalid = 0;
      switch (lighting_data->spot_lights[slot]->type) {
      case 9:

        *(NUVEC *)&lighting_data->spot_positions[slot] =
            lighting_data->spot_lights[slot]->position;
        lighting_data->spot_positions[slot].w =
            MAX(lighting_data->spot_lights[slot]->inner_radius,
                lighting_data->spot_lights[slot]->outer_radius);
        *(NUVEC *)&lighting_data->spot_directions[slot] =
            lighting_data->spot_lights[slot]->direction;
        lighting_data->spot_directions[slot].w =
            lighting_data->spot_lights[slot]->cone_cosine;
        break;
      default:
        invalid = 1;
        break;
      }
      if (invalid) {
        lighting_data->spot_colours[slot] = zero;
      } else {
        strength = lighting_data->spot_lights[slot]->intensity *
                   lighting_data->spot_strengths[slot];
        lighting_data->spot_colours[slot].x =
            lighting_data->spot_lights[slot]->ambient.x * strength;
        lighting_data->spot_colours[slot].y =
            lighting_data->spot_lights[slot]->ambient.y * strength;
        lighting_data->spot_colours[slot].z =
            lighting_data->spot_lights[slot]->ambient.z * strength;
      }
    } else {
      lighting_data->spot_colours[slot] = zero;
      lighting_data->spot_positions[slot] = g_unk00ad3b80;
      lighting_data->spot_directions[slot] = g_unk00ad3b80;
    }
    if (rotation != NULL) {
      NuVecMtxTransform((NUVEC *)&lighting_data->spot_positions[slot],
                        (NUVEC *)&lighting_data->spot_positions[slot],
                        rotation);
      NuVecMtxRotate((NUVEC *)&lighting_data->spot_directions[slot],
                     (NUVEC *)&lighting_data->spot_directions[slot], rotation);
    }
  }
  if (scale != 1.0f) {
    NuVecScale(&lighting_data->intensity_vectors[0],
               &lighting_data->intensity_vectors[0], scale);
    NuVecScale(&lighting_data->intensity_vectors[1],
               &lighting_data->intensity_vectors[1], scale);
    NuVecScale(&lighting_data->intensity_vectors[2],
               &lighting_data->intensity_vectors[2], scale);
    for (i32 i = 0; i < lighting_data->point_light_count; ++i) {
      NuVecScale(&lighting_data->point_colours[i],
                 &lighting_data->point_colours[i], scale);
    }
    for (i32 i = 0; i < lighting_data->spot_light_count; ++i) {
      NuVecScale(&lighting_data->spot_colours[i],
                 &lighting_data->spot_colours[i], scale);
    }
  }
  NuVecClear(&lighting_data->ambient);
  for (i32 i = 0; i < 3; ++i) {
    if (lighting_data->ambient_lights[i] != NULL) {
      strength =
          ApplyAntilights(lighting_data->ambient_lights[i], lighting_data,
                          lighting_data->ambient_lights[i]->intensity *
                              lighting_data->ambient_strengths[i]);
      lighting_data->ambient.x =
          MIN(1.0f, lighting_data->ambient.x +
                        lighting_data->ambient_lights[i]->ambient.x * strength);
      lighting_data->ambient.y =
          MIN(1.0f, lighting_data->ambient.y +
                        lighting_data->ambient_lights[i]->ambient.y * strength);
      lighting_data->ambient.z =
          MIN(1.0f, lighting_data->ambient.z +
                        lighting_data->ambient_lights[i]->ambient.z * strength);
    }
  }
  if (scale != 1.0f) {
    NuVecScale(&lighting_data->ambient, &lighting_data->ambient, scale);
  }
  NuVecNorm(&lighting_data->specular_direction,
            &lighting_data->specular_direction);
}

// FUNCTION: LEGOBATMAN 0x0058cb50
static RTL_LIGHT *GetNextRTL(RTL_SET *set, RTL_LIGHT *light, i8 *indices,
                             i32 *index) {
  if (set != NULL) {
    if (indices != NULL && index != NULL) {
      if (*index >= *indices) {
        light = NULL;
      } else {
        i32 light_index;
        ++*index;
        light_index = indices[*index];
        light = &set->lights[light_index];
      }
    } else {
      ++light;
    }
  } else {
    light = (RTL_LIGHT *)(NuLstGetNext(rtl_dynamic_pool, (NULNKHDR *)(light)));
  }
  return light;
}

// Keeps GetNextRTL alive, emitted out-of-line with the original's convention,
// until its real caller (0x58cc00) is matched.
void Unk_InlineUser_0058cb50(RTL_SET *set, RTL_LIGHT *light, i8 *indices,
                             i32 *index) {
  GetNextRTL(set, light, indices, index);
}

// FUNCTION: LEGOBATMAN 0x0058cba0
f32 rtlSpecularValue(char *p) {
  if (p != 0)
    return *(f32 *)(p + 0x2e8);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0058cbc0
void Unk_0058cbc0(char *p, f32 v) {
  if (p != 0)
    *(f32 *)(p + 0x2e8) = v;
}

// GLOBAL: LEGOBATMAN 0x00a3748c
extern i32 g_unk00a3748c; // point and spot tables in use
// GLOBAL: LEGOBATMAN 0x0095e2e8
extern f32 rtlwob;

// FUNCTION: LEGOBATMAN 0x0058cbe0
void Unk_0058cbe0(i32 v) { g_unk00a3748c = v; }

// FUNCTION: LEGOBATMAN 0x0058cbf0
void Unk_0058cbf0(void) {}

struct RtlSrchView {
  u32 pad0[0x68 / 4];
  u16 pad0b;
  u16 f6a;
  u32 pad1[(0x84 - 0x6c) / 4];
  void *f84;
  NUVEC f88;
  f32 f94;
  NUVEC f98;
  f32 fa4;
  f32 fa8;
  u16 fac;
  u16 pad4b;
  u32 pad4[(0x2cc - 0xb0) / 4];
  NUVEC f2cc;
  f32 f2d8;
  u32 pad5[(0x2ec - 0x2dc) / 4];
};
extern char DAT_0086841c[];
void rtlResetEx(void *a, i32 b);
void FUN_0058cc00(RTL_SET *set, RTL_DATA *data, NUVEC *position, NUMTX *view,
                  NUMTX *projection, i32 identity, i32 spots, i32 mode);
void NuTimeBarSlotBegin(i32 bar, i32 slot, const char *value);
i32 NuTimeBarSlotEnd(i32 bar, i32 slot);

struct RtlGridView {
  i32 enabled; // 0x00
  u32 pad04[2];
  i32 width;    // 0x0c
  i32 depth;    // 0x10
  f32 scale;    // 0x14
  f32 offset_x; // 0x18
  f32 offset_z; // 0x1c
  i8 **cells;   // 0x20
};
// GLOBAL: LEGOBATMAN 0x00a37494
extern void *dbg_rtlindex;
extern "C" f32 NuFsqrt(f32 f);
f32 NuVecDot(nuvec_s *a, nuvec_s *b);
void NuVec4MtxTransform(NUVEC4 *out, const NUVEC *v, const NUMTX *m);
#define MIN(a, b) ((a) < (b) ? (a) : (b))

// STUB: LEGOBATMAN 0x0058cc00
// Per-object light gather (saga-pc rtlApplySetScaleLoop) with LB1's extra
// arguments. The object is either a point (position) or a box given by its
// world to local matrix and that box's projection (view, projection).
// spots: fill the point and spot tables instead of the directional ones.
void FUN_0058cc00(RTL_SET *set, RTL_DATA *data, NUVEC *position, NUMTX *view,
                  NUMTX *projection, i32 identity, i32 spots, i32 mode) {

  RTL_LIGHT *light;
  i8 *indices = NULL;
  i32 index;
  i32 restricted;
  f32 distance_sq;
  f32 distance;
  f32 strength;

  data->specular_value = 0.0f;
  if (set != NULL) {
    light = set->lights;
    RtlGridView *grid = (RtlGridView *)((char *)set + 0x4f84);
    dbg_rtlindex = grid;
    if (grid->enabled != 0 && position != NULL) {
      i32 x = (i32)((position->x + grid->offset_x) * grid->scale);
      if (x < grid->width && x >= 0) {
        i32 z = (i32)((position->z + grid->offset_z) * grid->scale);
        if (z < grid->depth && z >= 0) {
          indices = grid->cells[x + grid->width * z];
          index = 0;
          light = GetNextRTL(set, light, indices, &index);
        }
      }
    }
  } else {
    light = (RTL_LIGHT *)NuLstGetNext(rtl_dynamic_pool, NULL);
  }
  if (identity < 0) {
    restricted = 0;
  } else {
    restricted = (identity & 0x10) ? 1 : 0;
    identity &= 15;
  }
  if (light != NULL) {
    while (light != NULL) {
      if (light->type == 0)
        break;
      if (light->previous_index != -1) {
        light = GetNextRTL(set, light, indices, &index);
        continue;
      }
      if (mode == 2 && !(light->flags & 4)) {
        light = GetNextRTL(set, light, indices, &index);
        continue;
      }
      if (identity >= 0 && light->type != 7) {
        if ((1 << identity) & (u16)light->exclusion_mask) {
          light = GetNextRTL(set, light, indices, &index);
          continue;
        }
        if (light->association_mask != 0 && light->type == 5 &&
            (identity == -1 ||
             !((1 << identity) & (u16)light->association_mask))) {
          light = GetNextRTL(set, light, indices, &index);
          continue;
        }
        if (spots == 0 && restricted != 0 && light->association_mask == 0) {
          light = GetNextRTL(set, light, indices, &index);
          continue;
        }
      }
      if (!(light->flags & 1)) {
        switch (light->type) {
        case 1:
          if (position != NULL) {
            distance_sq = (position->x - light->position.x) *
                              (position->x - light->position.x) +
                          (position->y - light->position.y) *
                              (position->y - light->position.y) +
                          (position->z - light->position.z) *
                              (position->z - light->position.z);
          } else {
            distance_sq = 0.0f;
          }
          if (distance_sq < light->outer_radius * light->outer_radius) {
            if (light->outer_radius <= light->inner_radius) {
              strength = 1.0f;
            } else {
              distance = NuFsqrt(distance_sq);
              strength =
                  1.0f -
                  MAX(0.0f, MIN(1.0f, NuFdiv(distance - light->inner_radius,
                                             light->outer_radius -
                                                 light->inner_radius)));
            }
            if (light->next_index == -1 && light->previous_index == -1)
              strength *= modifiers[light->modifier];
            if (strength != 0.0f && data->ambient_strengths[2] <= strength)
              FUN_0058c100((char *)data, light, strength, spots);
          }
          break;
        case 2:
        case 3:
        case 4:
        case 6:
        case 8:
        case 9:
          if (position != NULL) {
            distance_sq = (position->x - light->position.x) *
                              (position->x - light->position.x) +
                          (position->y - light->position.y) *
                              (position->y - light->position.y) +
                          (position->z - light->position.z) *
                              (position->z - light->position.z);
          } else if (view != NULL && projection != NULL) {
            f32 radius = MAX(light->inner_radius, light->outer_radius);
            NUVEC centre;
            NUVEC4 v;
            NUVEC4 p;
            distance_sq = 0.0f;
            if (light->type == 9) {
              NuVecScale(&centre, &light->direction, radius * 0.5);
              NuVecAdd(&centre, &centre, &light->position);
            } else {
              centre = light->position;
            }
            NuVec4MtxTransform(&v, &light->position, view);
            if (v.z < -radius) {
              distance_sq = 10000.0f;
            } else if (v.z > radius) {
              v.x -= radius;
              v.y -= radius;
              v.z -= radius;
              NuVec4MtxTransform(&p, (NUVEC *)&v, projection);
              if (p.x > p.w || p.y > p.w) {
                distance_sq = 10000.0f;
              } else {
                v.x += radius * 2.0f;
                v.y += radius * 2.0f;
                v.z += radius * 2.0f;
                NuVec4MtxTransform(&p, (NUVEC *)&v, projection);
                if (p.x < -p.w || p.y < -p.w)
                  distance_sq = 10000.0f;
              }
            }
          } else {
            distance_sq = 0.0f;
          }
          if (distance_sq < light->outer_radius * light->outer_radius) {
            i32 skip = 1;
            if (light->type == 9) {
              strength = 1.0f;
              if (position != NULL) {
                NUVEC to_object;
                f32 dot;
                distance_sq = (position->x - light->position.x) *
                                  (position->x - light->position.x) +
                              (position->y - light->position.y) *
                                  (position->y - light->position.y) +
                              (position->z - light->position.z) *
                                  (position->z - light->position.z);
                distance = NuFsqrt(distance_sq);
                strength =
                    1.0f -
                    MAX(0.0f, MIN(1.0f, NuFdiv(distance - light->inner_radius,
                                               light->outer_radius -
                                                   light->inner_radius)));
                NuVecSub(&to_object, position, &light->position);
                NuVecNorm(&to_object, &to_object);
                dot = NuVecDot(&to_object, &light->direction);
                strength *=
                    MAX(0.0f, MIN(1.0f, (dot - light->cone_cosine) /
                                            (1.0f - light->cone_cosine)));
              }
            } else if (light->outer_radius <= light->inner_radius) {
              strength = 1.0f;
            } else {
              distance = NuFsqrt(distance_sq);
              strength =
                  1.0f -
                  MAX(0.0f, MIN(1.0f, NuFdiv(distance - light->inner_radius,
                                             light->outer_radius -
                                                 light->inner_radius)));
            }

            if (light->next_index == -1 && light->previous_index == -1)
              strength *= modifiers[light->modifier];
            if (strength != 0.0f) {
              if (spots == 0) {
                if (data->directional_strengths[2] <= strength)
                  skip = 0;
              } else if (spots == 1) {
                if (light->type == 2 && data->point_light_count != 0 &&
                    data->point_strengths[data->point_light_count - 1] <=
                        strength)
                  skip = 0;
                if (light->type == 9 && data->spot_light_count != 0 &&
                    data->spot_strengths[data->spot_light_count - 1] <=
                        strength)
                  skip = 0;
              }
            }
            if ((mode != 0 || !(light->flags & 8)) && !skip &&
                (light->ambient.x != 0.0f || light->ambient.y != 0.0f ||
                 light->ambient.z != 0.0f)) {
              if (g_unk00a3748c != 0) {
                if (set != NULL) {
                  if (light->type == 2 && spots != 0)
                    FUN_0058c100((char *)data, light, strength, 1);
                  else
                    FUN_0058c100((char *)data, light, strength, 0);
                } else
                  FUN_0058c100((char *)data, light, strength, spots);
              } else {
                FUN_0058c100((char *)data, light, strength, spots);
              }
            }
            if (position != NULL && (light->flags & 4)) {
              data->specular_direction.x += light->direction.x * strength;
              data->specular_direction.y += light->direction.y * strength;
              data->specular_direction.z += light->direction.z * strength;
              data->specular_value += strength;
              if (light->intensity > 16.0f) {
                data->specular_direction.x +=
                    NuSinApprox((u16)rtltimer1 * ((i32)light->intensity >> 4)) *
                    strength * ((i32)light->intensity & 15) * rtlwob;
                data->specular_direction.y +=
                    NuCosApprox((u16)rtltimer1 * ((i32)light->intensity >> 4)) *
                    strength * ((i32)light->intensity & 15) * rtlwob;
                data->specular_direction.z +=
                    NuCosApprox((u16)rtltimer1 * ((i32)light->intensity >> 4)) *
                    strength * ((i32)light->intensity & 15) * rtlwob;
              }
            }
            if (position != NULL && (light->flags & 2)) {
              if (light != data->cached_light) {
                if (strength != 0.0f && data->cached_value < strength) {
                  data->cached_light = light;
                  data->cached_light_uid = light->uid;
                  data->cached_value = strength;
                  if (light->type == 4) {
                    NuVecScale(&data->shadow_direction, &light->direction,
                               -1.0f);
                    data->shadow_blend = 1.0f;
                  } else {
                    NuVecSub(&data->shadow_direction, position,
                             &light->position);
                    data->shadow_blend = 1.0f;
                  }
                }
              } else {
                data->cached_value = strength;
                if (light->type == 4)
                  NuVecScale(&data->shadow_direction, &light->direction, -1.0f);
                else
                  NuVecSub(&data->shadow_direction, position, &light->position);
              }
            }
          } else if (data->cached_light == light) {
            data->cached_value = 0.0000001f;
          }
          break;
        case 7:
          if (position != NULL &&
              (distance_sq = (position->x - light->position.x) *
                                 (position->x - light->position.x) +
                             (position->y - light->position.y) *
                                 (position->y - light->position.y) +
                             (position->z - light->position.z) *
                                 (position->z - light->position.z)) <
                  light->outer_radius * light->outer_radius) {
            if (light->outer_radius <= light->inner_radius) {
              strength = 1.0f;
            } else {
              distance = NuFsqrt(distance_sq);
              strength =
                  1.0f -
                  MAX(0.0f, MIN(1.0f, NuFdiv(distance - light->inner_radius,
                                             light->outer_radius -
                                                 light->inner_radius)));
            }
            if (light->next_index == -1 && light->previous_index == -1)
              strength *= modifiers[light->modifier];
            if (strength != 0.0f && data->anti_light_count < 3) {
              data->anti_lights[data->anti_light_count] = light;
              data->anti_strengths[data->anti_light_count] = strength;
              data->anti_light_count++;
            }
          }
          break;
        case 5:
          FUN_0058c100((char *)data, light, 2.0f, spots);
          break;
        }
      }
      light = GetNextRTL(set, light, indices, &index);
    }
    if (data->specular_value != 0.0f)
      NuVecNorm(&data->specular_direction, &data->specular_direction);
  }
}

void NuVecLerp(nuvec_s *out, nuvec_s *a, nuvec_s *b, f32 t);

extern f32 g_unk00a37484;
f32 NuRandFloat(void);

// from saga-pc gameapi/rtl.cpp (rtlCalcShadow)
// FUNCTION: LEGOBATMAN 0x0058dad0
static void FUN_0058dad0(RtlSrchView *data) {
  if (data->f84 != 0 && g_unk00a37484 != 0.0f &&
      (*((u8 *)data->f84 + 0x58) == 3 || *((u8 *)data->f84 + 0x58) == 8)) {
    data->f88.x += (NuRandFloat() - 0.5) * g_unk0095e23c.x;
    data->f88.y += (NuRandFloat() - 0.5) * g_unk0095e23c.y;
    data->f88.z += (NuRandFloat() - 0.5) * g_unk0095e23c.z;
  }

  if (data->f94 != 0.0f) {
    NuVecNorm((nuvec_s *)&data->f88, (nuvec_s *)&data->f88);
  }

  if (data->fa8 != 0.0f) {
    if (data->fa8 == 1.0f) {
      data->f98 = data->f2cc;
      data->fa4 = data->f2d8;
      data->fa8 = 0.999f;
    }

    if (data->f98.x == 0.0f && data->f98.y == 0.0f && data->f98.z == 0.0f) {
      data->f2cc = data->f88;
    } else {
      NuVecLerp((nuvec_s *)&data->f2cc, (nuvec_s *)&data->f98,
                (nuvec_s *)&data->f88, data->fa8);
    }
    NuVecNorm((nuvec_s *)&data->f2cc, (nuvec_s *)&data->f2cc);
    data->f2d8 = data->fa4 * data->fa8 + (1.0f - data->fa8) * data->f94;
    data->fa8 = 0.0f > data->fa8 - g_unk00a37484 * g_unk0095e238
                    ? 0.0f
                    : data->fa8 - g_unk00a37484 * g_unk0095e238;
  } else {
    data->f2cc = data->f88;
    data->f2d8 = data->f94;
  }
}

// FUNCTION: LEGOBATMAN 0x0058dce0
void rtlApplySetScale(void *a, RtlSrchView *p, void *c, i32 d, void *e, f32 f,
                      i32 g) {
  RtlSrchView buf;
  NuTimeBarSlotBegin(0, 6, DAT_0086841c);
  if (p == 0) {
    p = &buf;
    rtlResetEx(p, 1);
  } else {
    rtlResetEx(p, 0);
    if (p->f84 != 0 && ((RtlSrchView *)p->f84)->f6a != p->fac) {
      p->f84 = 0;
      p->f94 = 0.0f;
      p->fac = 0;
    }
  }
  if (rtl_dynamic_pool != 0 && g_unk_0095e230 != 0) {
    FUN_0058cc00(0, (RTL_DATA *)p, (NUVEC *)c, 0, 0, (i32)e, 0, g);
  }
  if (a != 0) {
    FUN_0058cc00((RTL_SET *)a, (RTL_DATA *)p, (NUVEC *)c, 0, 0, (i32)e, 0, g);
  }
  rtlCalcLights((NUVEC *)c, (NUMTX *)d, f, (RTL_DATA *)p);
  FUN_0058dad0(p);
  NuTimeBarSlotEnd(0, 6);
}

// FUNCTION: LEGOBATMAN 0x0058dde0
void FUN_0058dde0(void *a, RtlSrchView *p, NUMTX *d, NUMTX *e, void *mtx,
                  void *identity, f32 scale, i32 h) {
  RtlSrchView buf;
  NuTimeBarSlotBegin(0, 6, DAT_0086841c);
  if (p == 0) {
    p = &buf;
    rtlResetEx(p, 1);
  } else {
    rtlResetEx(p, 0);
    if (p->f84 != 0 && ((RtlSrchView *)p->f84)->f6a != p->fac) {
      p->f84 = 0;
      p->f94 = 0.0f;
      p->fac = 0;
    }
  }
  if (rtl_dynamic_pool != 0 && g_unk_0095e230 != 0) {
    FUN_0058cc00(0, (RTL_DATA *)p, 0, d, e, (i32)identity, 1, h);
  }
  if (a != 0) {
    FUN_0058cc00((RTL_SET *)a, (RTL_DATA *)p, 0, d, e, (i32)identity,
                 g_unk00a3748c, h);
  }
  rtlCalcLights(NULL, (NUMTX *)mtx, scale, (RTL_DATA *)p);
  FUN_0058dad0(p);
  NuTimeBarSlotEnd(0, 6);
}

struct Unk58df00Obj {
  u8 pad0[0x58];
  u8 kind; // 0x58
};
struct Unk58df00Vec {
  f32 x, y, z;
};
struct Unk58df00View {
  Unk58df00Obj *o0; // 0x00
  Unk58df00Obj *o4; // 0x04
  Unk58df00Obj *o8; // 0x08
  u32 pad0c[(0xb0 - 0x0c) / 4];
  Unk58df00Vec dirs[3]; // 0xb0
  Unk58df00Vec axes[3]; // 0xd4
  Unk58df00Vec tail;    // 0xf8
};
// GLOBAL: LEGOBATMAN 0x00adf700
extern f32 g_unkadf700;
// GLOBAL: LEGOBATMAN 0x00adf704
extern f32 g_unkadf704;
// GLOBAL: LEGOBATMAN 0x00adf708
extern f32 g_unkadf708;
f32 NuVecDot(nuvec_s *a, nuvec_s *b);
i32 FUN_00703d20(void *obj, void *v, void *out, void *axes);

// FUNCTION: LEGOBATMAN 0x0058df00
i32 FUN_0058df00(void *a, Unk58df00View *p, void *obj, void *v) {
  Unk58df00Vec out[3];
  Unk58df00Vec axes[3];
  i32 i;
  i32 j;
  i32 hit = 0;
  rtlResetEx(p, 1);
  if (a != 0) {
    rtlApplySetScale(a, (RtlSrchView *)p, v, 0, (void *)-1, 1.0f, 0);
    if (p->o0 != 0 && p->o0->kind != 3 && p->o0->kind != 8) {
      p->dirs[0].x = 0.0f;
      p->dirs[0].y = 0.0f;
      p->dirs[0].z = 0.0f;
    }
    if (p->o4 != 0 && p->o4->kind != 3 && p->o4->kind != 8) {
      p->dirs[1].x = 0.0f;
      p->dirs[1].y = 0.0f;
      p->dirs[1].z = 0.0f;
    }
    if (p->o8 != 0 && p->o8->kind != 3 && p->o8->kind != 8) {
      p->dirs[2].x = 0.0f;
      p->dirs[2].y = 0.0f;
      p->dirs[2].z = 0.0f;
    }
  }
  if (obj != 0) {
    hit = FUN_00703d20(obj, v, out, axes);
    if (hit != 0) {
      for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
          f32 d = NuVecDot((nuvec_s *)&axes[i], (nuvec_s *)&p->axes[j]);
          if (d >= 0.0f) {
            out[i].x += p->dirs[j].x * (1.0f - d);
            out[i].y += p->dirs[j].y * (1.0f - d);
            out[i].z += p->dirs[j].z * (1.0f - d);
          }
        }
      }
      p->dirs[0].x = out[0].x;
      p->dirs[0].y = out[0].y;
      p->dirs[0].z = out[0].z;
      p->axes[0].x = axes[0].x;
      p->axes[0].y = axes[0].y;
      p->axes[0].z = axes[0].z;
      p->dirs[1].x = out[1].x;
      p->dirs[1].y = out[1].y;
      p->dirs[1].z = out[1].z;
      p->axes[1].x = axes[1].x;
      p->axes[1].y = axes[1].y;
      p->axes[1].z = axes[1].z;
      p->dirs[2].x = out[2].x;
      p->dirs[2].y = out[2].y;
      p->dirs[2].z = out[2].z;
      p->axes[2].x = axes[2].x;
      p->axes[2].y = axes[2].y;
      p->axes[2].z = axes[2].z;
      p->tail.x = g_unkadf700;
      p->tail.y = g_unkadf704;
      p->tail.z = g_unkadf708;
    }
  }
  return hit;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058e140
static void RtlApplyModifiersToChainPrivate(RTL_LIGHT *light) {
  const NUVEC zero = {0.0f, 0.0f, 0.0f};
  RTL_LIGHT *source;
  if (light->chain_lights != NULL && light->next_index != -1) {
    light->colour = zero;
    light->secondary_colour = zero;
    NuVecClear(&light->direction);
    source = &light->chain_lights[light->next_index];
    for (;;) {
      f32 scale = modifiers[source->modifier];
      light->colour.x += source->colour.x * scale;
      light->colour.y += source->colour.y * scale;
      light->colour.z += source->colour.z * scale;
      light->secondary_colour.x += source->secondary_colour.x * scale;
      light->secondary_colour.y += source->secondary_colour.y * scale;
      light->secondary_colour.z += source->secondary_colour.z * scale;
      light->direction.x += source->direction.x * scale;
      light->direction.y += source->direction.y * scale;
      light->direction.z += source->direction.z * scale;
      if (source->next_index == -1) {
        break;
      }
      source = &light->chain_lights[source->next_index];
    }
    NuVecNorm(&light->direction, &light->direction);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058e2e0
static void RtlApplyModifiersToSinglePrivate(RTL_LIGHT *light) {
  f32 scale;
  if (light->next_index == -1 && light->previous_index == -1) {
    return;
  }
  scale = modifiers[light->modifier];
  light->ambient.x += light->colour.x * scale;
  light->ambient.y += light->colour.y * scale;
  light->ambient.z += light->colour.z * scale;
}

extern f32 g_unk00a37484;
extern i32 rtl_light_mask;
struct RtlUpdItem {
  char pad0[0x18];
  f32 f18[3];
  f32 f24[3];
  f32 f30[3];
  char pad3c[0x44 - 0x3c];
  f32 f44, f48, f4c, f50, f54;
  u8 f58;
  char pad1[0x79 - 0x59];
  u8 f79;
  u8 f7a;
  char pad2[0x81 - 0x7b];
  char f81;
  char pad3[0x8c - 0x82];
};
f32 NuRandFloat(void);
// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058e330
static __declspec(noinline) void RtlProcessLightPrivate(RTL_LIGHT *light,
                                                        f32 elapsed) {
  f32 blend;
  if (light->next_index != -1 && light->previous_index == -1) {
    RtlApplyModifiersToChainPrivate(light);
  }

  switch (light->type) {
  case 0:
    return;
  case 3:
    if (light->phase_timer >= 0.0f) {
      light->phase_timer -= elapsed;
      light->ambient = light->colour;
      if (light->phase_timer <= 0.0f) {
        light->phase_timer =
            -light->parameters[2] - NuRandFloat() * light->parameters[3];
      }
    } else {
      light->phase_timer += elapsed;
      light->ambient = light->secondary_colour;
      if (light->phase_timer >= 0.0f) {
        light->phase_timer =
            light->parameters[0] + NuRandFloat() * light->parameters[1];
      }
    }
    break;
  case 6:
    if (light->blend_period == 0.0f) {
      light->ambient.x = light->colour.x;
      light->ambient.y = light->colour.y;
      light->ambient.z = light->colour.z;
      break;
    }
    if (light->blend_period > 0.0f) {
      light->phase_timer += elapsed;
      blend = MIN(1.0f, MAX(0.0f, light->phase_timer / light->blend_period));
      light->ambient.x =
          light->colour.x * blend + light->secondary_colour.x * (1.0f - blend);
      light->ambient.y =
          light->colour.y * blend + light->secondary_colour.y * (1.0f - blend);
      light->ambient.z =
          light->colour.z * blend + light->secondary_colour.z * (1.0f - blend);
      if (light->phase_timer >= light->blend_period) {
        light->blend_period =
            -light->parameters[2] - (NuRandFloat() * light->parameters[3]);
        light->phase_timer = 0.0f;
      }
    } else {
      light->phase_timer -= elapsed;
      blend = MIN(1.0f, MAX(0.0f, light->phase_timer / light->blend_period));
      light->ambient.x =
          light->secondary_colour.x * blend + light->colour.x * (1.0f - blend);
      light->ambient.y =
          light->secondary_colour.y * blend + light->colour.y * (1.0f - blend);
      light->ambient.z =
          light->secondary_colour.z * blend + light->colour.z * (1.0f - blend);
      if (light->phase_timer <= light->blend_period) {
        light->blend_period =
            light->parameters[0] + NuRandFloat() * light->parameters[1];
        light->phase_timer = 0.0f;
      }
    }
    break;
  case 8:
    light->ambient.x = light->secondary_colour.x * light->blend +
                       light->colour.x * (1.0f - light->blend);
    light->ambient.y = light->secondary_colour.y * light->blend +
                       light->colour.y * (1.0f - light->blend);
    light->ambient.z = light->secondary_colour.z * light->blend +
                       light->colour.z * (1.0f - light->blend);
    light->blend += light->blend_rate * elapsed;
    light->blend = MAX(0.0f, MIN(1.0f, light->blend));
    light->phase_timer -= elapsed;
    if (light->phase_timer <= 0.0f) {
      light->phase_timer = light->parameters[2];
      if (light->blend_rate >= 0.0f) {
        light->blend_rate =
            -(light->parameters[0] + NuRandFloat() * light->parameters[1]);
      } else {
        light->blend_rate =
            light->parameters[0] + NuRandFloat() * light->parameters[1];
      }
    }
    break;
  default:
    light->ambient = light->colour;
    break;
  }

  if (light->next_index == -1 && light->previous_index == -1) {
    RtlApplyModifiersToSinglePrivate(light);
  }
}
struct RtlUpdView {
  char pad0[4];
  RtlUpdItem items[0x80];
};

// FUNCTION: LEGOBATMAN 0x0058e6f0
void FUN_0058e6f0(RtlUpdView *view, f32 v) {
  g_unk00a37484 = v;
  if (rtl_dynamic_pool != 0 && g_unk_0095e230 != 0) {
    NULNKHDR *n = NuLstGetNext(rtl_dynamic_pool, NULL);
    while (n != NULL) {
      RtlProcessLightPrivate((RTL_LIGHT *)n, v);
      n = NuLstGetNext(rtl_dynamic_pool, n);
    }
  }
  if (view != NULL) {
    RtlUpdItem *it = view->items;
    i32 i;
    for (i = 0; i < 0x80; i++, it++) {
      if (it->f58 == 0)
        break;
      if (it->f7a == 0xff) {
        char m = it->f81;
        if (m == 0 || rtl_light_mask == 0 || (rtl_light_mask & m) != 0) {
          RtlProcessLightPrivate((RTL_LIGHT *)it, v);
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0058e7b0
void rtlFrameUpdate(f32 frame_time) {
  *(u16 *)&rtltimer1 += (u16)(i32)(rtltimer1adv * frame_time);
  NuTimeBarSlotReset(0, 6);
}

extern BURN_SET *edrtl_edit_burnset;
extern "C++" f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);

// GLOBAL: LEGOBATMAN 0x00a37488
extern i32 rtl_light_mask;
struct RtlLightView {
  char pad0[0x14];
  i32 type;
  char pad1[4];
  f32 radius;
  f32 x, y, z;
  char pad2[0x39 - 0x2c];
  char mask;
  char pad3[0x4c - 0x3a];
};

// FUNCTION: LEGOBATMAN 0x0058e800
RtlLightView *rtlFindNearestLight(char *base, NUVEC *pos) {
  i32 best = -1;
  if (base == NULL)
    return NULL;
  struct S {
    char pad[0x4604];
    RtlLightView lights[32];
  };
  S *s = (S *)base;
  for (i32 i = 0; i < 32; i++) {
    if (s->lights[i].mask != 0 && rtl_light_mask != 0 &&
        (rtl_light_mask & s->lights[i].mask) == 0)
      continue;
    if (s->lights[i].type == 0 || s->lights[i].type >= 2)
      continue;
    f32 d = (pos->x - s->lights[i].x) * (pos->x - s->lights[i].x) +
            (pos->y - s->lights[i].y) * (pos->y - s->lights[i].y) +
            (pos->z - s->lights[i].z) * (pos->z - s->lights[i].z);
    if (d < s->lights[i].radius * s->lights[i].radius) {
      if (best == -1)
        best = i;
      else if (s->lights[i].radius < s->lights[best].radius)
        best = i;
    }
  }
  switch (best) {
  case -1:
    return NULL;
  default:
    return &s->lights[best];
  }
}

// FUNCTION: LEGOBATMAN 0x0058e8d0
// from saga-pc gameapi/rtl.cpp
void edrtlCalculateBurnout(BURN_SET *set, f32 *threshold, f32 *intensity,
                           f32 *dispersion, NUVEC *camera_position,
                           f32 frame_time) {
  i32 i;
  f32 nearest_distance = -1.0f;
  i32 nearest_index = -1;
  f32 desired_threshold;
  f32 desired_intensity;
  f32 desired_dispersion;
  if (set == NULL) {
    set = edrtl_edit_burnset;
  }
  if (set == NULL) {
    *threshold = 0.0f;
    *intensity = 0.0f;
    *dispersion = 0.0f;
    return;
  }

  for (i = 0; i < 32; ++i) {
    if (set->burnouts[i].active) {
      f32 distance =
          NuVecDist(camera_position, &set->burnouts[i].position, NULL);
      if (distance < set->burnouts[i].radius + set->burnouts[i].falloff &&
          (nearest_distance < 0.0f || distance < nearest_distance)) {
        nearest_index = i;
        nearest_distance = distance;
      }
    }
  }

  if (nearest_index != -1) {
    if (nearest_distance > set->burnouts[nearest_index].radius) {
      f32 fraction = (nearest_distance - set->burnouts[nearest_index].radius) /
                     set->burnouts[nearest_index].falloff;
      desired_threshold =
          (set->burnouts[nearest_index].threshold * (1.0f - fraction)) +
          (set->parameters.threshold * fraction);
      desired_intensity =
          set->burnouts[nearest_index].intensity * (1.0f - fraction) +
          set->parameters.intensity * fraction;
      desired_dispersion =
          set->burnouts[nearest_index].flare * (1.0f - fraction) +
          set->parameters.dispersion * fraction;
    } else {
      desired_threshold = set->burnouts[nearest_index].threshold;
      desired_intensity = set->burnouts[nearest_index].intensity;
      desired_dispersion = set->burnouts[nearest_index].flare;
    }
  } else {
    desired_threshold = set->parameters.threshold;
    desired_intensity = set->parameters.intensity;
    desired_dispersion = set->parameters.dispersion;
  }

  if (set->snap_next) {
    set->parameters_copy.threshold = desired_threshold;
    *threshold = set->parameters_copy.threshold;
    set->parameters_copy.intensity = desired_intensity;
    *intensity = set->parameters_copy.intensity;
    set->parameters_copy.dispersion = desired_dispersion;
    *dispersion = set->parameters_copy.dispersion;
    set->snap_next = 0;
    return;
  } else {
    f32 step = set->normal_rate * frame_time;
    if (desired_threshold > set->parameters_copy.threshold) {
      set->parameters_copy.threshold =
          (set->parameters_copy.threshold + step) > desired_threshold
              ? desired_threshold
              : (set->parameters_copy.threshold + step);
    } else if (desired_threshold < set->parameters_copy.threshold) {
      set->parameters_copy.threshold =
          desired_threshold > (set->parameters_copy.threshold - step)
              ? desired_threshold
              : (set->parameters_copy.threshold - step);
    }
    if (desired_dispersion > set->parameters_copy.dispersion) {
      set->parameters_copy.dispersion =
          desired_dispersion > (set->parameters_copy.dispersion + step)
              ? desired_dispersion
              : (set->parameters_copy.dispersion + step);
    } else if (desired_dispersion < set->parameters_copy.dispersion) {
      set->parameters_copy.dispersion =
          (set->parameters_copy.dispersion - step) > desired_dispersion
              ? desired_dispersion
              : (set->parameters_copy.dispersion - step);
    }

    if (!set->settling && !set->overshooting_up && !set->overshooting_down) {
      if (desired_intensity >=
          set->overshoot_cutin + set->parameters_copy.intensity) {
        set->overshooting_up = 1;
      } else if (set->parameters_copy.intensity - set->overshoot_cutin >=
                 desired_intensity) {
        set->overshooting_down = 1;
      }
    }

    if (set->overshooting_up || set->overshooting_down) {
      f32 intensity_target;
      step = set->overshoot_rate * frame_time;
      if (set->overshooting_up) {
        intensity_target = desired_intensity + set->overshoot_amount;
        if (intensity_target > set->overbright_cap) {
          intensity_target = desired_intensity > set->overbright_cap
                                 ? desired_intensity
                                 : set->overbright_cap;
        }
      } else {
        intensity_target = desired_intensity - set->overshoot_amount;
        if (intensity_target < set->overdark_cap) {
          intensity_target = set->overdark_cap > desired_intensity
                                 ? desired_intensity
                                 : set->overdark_cap;
        }
      }
      desired_intensity = intensity_target;
    }
    if (desired_intensity > set->parameters_copy.intensity) {
      set->parameters_copy.intensity =
          (set->parameters_copy.intensity + step) > desired_intensity
              ? desired_intensity
              : (set->parameters_copy.intensity + step);
    } else if (desired_intensity < set->parameters_copy.intensity) {
      set->parameters_copy.intensity =
          desired_intensity > (set->parameters_copy.intensity - step)
              ? desired_intensity
              : (set->parameters_copy.intensity - step);
    }
    if (set->settling && desired_intensity == set->parameters_copy.intensity) {
      set->settling = 0;
    }
    if ((set->overshooting_up || set->overshooting_down) &&
        desired_intensity == set->parameters_copy.intensity) {
      set->overshooting_up = 0;
      set->overshooting_down = 0;
      set->settling = 1;
    }
  }
  *threshold = set->parameters_copy.threshold;
  *intensity = set->parameters_copy.intensity;
  *dispersion = set->parameters_copy.dispersion;
}

// FUNCTION: LEGOBATMAN 0x0058ed40
#include <string.h>
// from saga-pc gameapi/rtl.cpp
void edrtlCalculateBurnoutEx(BURN_SET *set, BURN_PARAMETERS *parameters,
                             NUVEC *camera_position, f32 frame_time) {
  memcpy(parameters, &set->parameters, sizeof(*parameters));
  edrtlCalculateBurnout(set, &parameters->threshold, &parameters->intensity,
                        &parameters->dispersion, camera_position, frame_time);
}

struct Unk0058f070 {
  virtual ~Unk0058f070() {}
};
struct Unk0058f090 {
  virtual ~Unk0058f090() {}
};
Unk0058f070 *Unk0058f070Make() { return new Unk0058f070; }
Unk0058f090 *Unk0058f090Make() { return new Unk0058f090; }

extern "C" void EdFileSetMedia(i32 media);
extern "C" i32 EdFileOpen(char *filepath, i32 mode);
extern "C" void EdFileSetReadWrongEndianess(i32 value);
extern "C" i32 EdFileReadInt(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" i32 EdFileClose(void);
extern "C" void EdFileReadNuVec(nuvec_s *out);

// from saga-pc gameapi/rtl.cpp (edrtlBurnoutLoadSet)
// FUNCTION: LEGOBATMAN 0x0058ed80
i32 edrtlBurnoutLoadSet(char *filename, BURN_SET *set) {
  i32 i;
  i32 max_version;
  i32 version;
  i32 count;
  i32 slot;
  max_version = 5;
  if (!set) {
    return 0;
  }
  EdFileSetMedia(1);
  if (EdFileOpen(filename, 0)) {
    EdFileSetReadWrongEndianess(1);
    version = EdFileReadInt();
    if (version > max_version) {
      EdFileSetReadWrongEndianess(0);
      EdFileClose();
      return 0;
    }
    count = EdFileReadInt();
    set->parameters.threshold = EdFileReadFloat();
    set->parameters.intensity = EdFileReadFloat();
    set->parameters.dispersion = EdFileReadFloat();
    if (version >= 2) {
      set->normal_rate = EdFileReadFloat();
      set->overshoot_rate = EdFileReadFloat();
      set->overshoot_cutin = EdFileReadFloat();
      set->overshoot_amount = EdFileReadFloat();
      if (version == 2) {
        set->overshoot_amount = set->overshoot_amount - 1.0;
      }
      set->overbright_cap = EdFileReadFloat();
      set->overdark_cap = EdFileReadFloat();
    } else {
      set->normal_rate = 1.0f;
      set->overshoot_rate = 4.0f;
      set->overshoot_cutin = 0.2f;
      set->overshoot_amount = 0.5f;
      set->overbright_cap = 1.9f;
      set->overdark_cap = 0.0f;
    }
    if (set->active_count + count > 32) {
      count = 32 - set->active_count;
    }
    slot = 0;
    for (i = 0; i < count; ++i) {
      while (set->burnouts[slot].active && slot < 32) {
        ++slot;
      }
      if (slot < 32) {
        set->burnouts[slot].active = 1;
        EdFileReadNuVec((nuvec_s *)&set->burnouts[slot].position);
        set->burnouts[slot].threshold = EdFileReadFloat();
        set->burnouts[slot].intensity = EdFileReadFloat();
        set->burnouts[slot].flare = EdFileReadFloat();
        set->burnouts[slot].radius = EdFileReadFloat();
        set->burnouts[slot].falloff = EdFileReadFloat();
        set->active_count = set->active_count + 1;
      }
    }
    if (version >= 5) {
      set->parameters.start_angle = EdFileReadFloat();
      set->parameters.min_intensity = EdFileReadFloat();
      set->parameters.end_angle = EdFileReadFloat();
      set->parameters.max_intensity = EdFileReadFloat();
      set->parameters.fragment_glow = EdFileReadFloat();
      set->parameters.source_available = EdFileReadInt();
      set->parameters.source_direction_x = EdFileReadFloat();
      set->parameters.source_direction_y = EdFileReadFloat();
      set->parameters.source_direction_z = EdFileReadFloat();
      set->parameters.source_inner_radius = EdFileReadFloat();
      set->parameters.source_inner_intensity = EdFileReadFloat();
      set->parameters.source_outer_radius = EdFileReadFloat();
      set->parameters.source_outer_intensity = EdFileReadFloat();
      set->parameters.source_falloff_power = EdFileReadFloat();
    }
    EdFileSetReadWrongEndianess(0);
    EdFileClose();
    set->snap_next = 1;
    set->selected_index = -1;
    return 1;
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/rtl.cpp
// FUNCTION: LEGOBATMAN 0x0058f000
BURN_SET *edrtlBurnoutLoad(char *filename, VARIPTR *buffer, i32 unused_end) {
  BURN_SET *set;
  buffer->addr = (buffer->addr + 3) & ~3u;
  set = (BURN_SET *)buffer->addr;
  edrtlInitBurnset(set);
  set->loaded = edrtlBurnoutLoadSet(filename, set);
  edrtl_edit_burnset = set;
  buffer->addr += sizeof(BURN_SET);
  return set;
}

// FUNCTION: LEGOBATMAN 0x0058f040
i32 Unk_0058f040(void) { return 0; }

extern f32 g_unk00969630[16];

struct Unk0058f050 {
  f32 m[16];
  void CopyFromGlobal();
  void CopyFromGlobal2();
};

// FUNCTION: LEGOBATMAN 0x0058f050
void Unk0058f050::CopyFromGlobal() { NuMtxCopyInline(m, g_unk00969630); }

// FUNCTION: LEGOBATMAN 0x0058f060
void Unk0058f050::CopyFromGlobal2() { NuMtxCopyInline(m, g_unk00969630); }

// SYNTHETIC: LEGOBATMAN 0x0058f070 Unk0058f070::`scalar deleting destructor'

// SYNTHETIC: LEGOBATMAN 0x0058f090 Unk0058f090::`scalar deleting destructor'

void NuMtxAlignZ(f32 *m, V3I *v);
// FUNCTION: LEGOBATMAN 0x0058f0b0

void EdRefRTL::GetMemberData(void *object, i32 requested_type, void *data,
                             i32) {
  RTL_LIGHT_VIEW *light = static_cast<RTL_LIGHT_VIEW *>(object);
  CheckType(requested_type);
  switch (member_offset) {
  case 0x80000002:
    sprintf(static_cast<char *>(data), "Light%d", ((i32)light >> 6) & 0xfff);
    break;
  case 0x80000003: {
    f32 *matrix = static_cast<f32 *>(data);
    NuMtxCopyInline(matrix, (f32 *)&vumtx_identity);
    *reinterpret_cast<V3I *>(matrix + 12) = light->position;
    NuMtxAlignZ(matrix, &light->direction);
    break;
  }
  case 0x80000004:
    *static_cast<i32 *>(data) = light->type;
    break;
  case 0x80000005:
    *static_cast<i32 *>(data) = light->flag_disabled;
    break;
  case 0x80000006:
    *static_cast<i32 *>(data) = light->flag_shadow;
    break;
  case 0x80000007:
    *static_cast<i32 *>(data) = light->flag_specular;
    break;
  case 0x80000008:
    *static_cast<i32 *>(data) = light->flag_extra;
    break;
  case 0x80000009:
    *static_cast<f32 *>(data) = light->inner_radius;
    break;
  case 0x8000000a:
    *static_cast<f32 *>(data) = light->outer_radius;
    break;
  case 0x8000000b:
    *static_cast<i32 *>(data) = static_cast<u16>(light->association_mask);
    break;
  case 0x8000000c:
    *static_cast<i32 *>(data) = static_cast<u16>(light->exclusion_mask);
    break;
  case 0x8000000d:
    *static_cast<i32 *>(data) = light->user_id;
    break;
  case 0x8000000e:
    *static_cast<i32 *>(data) = light->group_id;
    break;
  case 0x8000000f:
    *static_cast<i32 *>(data) = light->modifier;
    break;
  }
}

extern f32 g_unk0095e224;
extern "C" void FUN_006878f0(f32 *m, f32 *rot);

struct Unk58f250V4 {
  f32 x, y, z, w;
  void Store(f32 *dst) const {
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
    dst[3] = w;
  }
};

// STUB: LEGOBATMAN 0x0058f250
void __stdcall FUN_0058f250(f32 *m, f32 *p) {
  __declspec(align(16)) V3 pos = *(V3 *)p;
  __declspec(align(16)) V3 rot = *(V3 *)(p + 3);
  __declspec(align(16)) V3 off;
  __declspec(align(16)) Unk58f250V4 t;
  NuVecScaleInline(&rot.x, &rot.x, -g_unk0095e224);
  NuMtxCopyInline(m, (f32 *)&vumtx_identity);
  FUN_006878f0(m, (f32 *)&rot);
  off.x = rot.x * -0.5;
  off.y = rot.y * -0.5;
  off.z = -0.5 * rot.z;
  t.x = pos.x + off.x;
  t.y = pos.y + off.y;
  t.z = pos.z + off.z;
  t.Store(m + 12);
  m[15] = 1.0f;
}
