// gameapi/, file unknown: Customiser (Mac Customiser::*; saga
// legoapi/characters/core/customiser.cpp).

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec4.h"
#include "gameapi_types.h"
#include <stdio.h>
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0060fa50
static f32 NuVecMagInline(f32 *v);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0060fa80
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x0060fae0
static void NuMtxSetTransInline(f32 *m, f32 *v);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0060f8e0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0060f980
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0060f990
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x0060f9b0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x0060f9d0
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x0060f9f0
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x0060fa10
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x0060fa30
static void NuVec4NormInline(f32 *out, f32 *v);

struct nuvec_s;

void PlaySfx(char *name, nuvec_s *position);
extern "C" void Hub_ClearStats(void);
void Text_FillInExtendedSaveInfo();
extern "C" i32 TriggerAutoSave(void);
extern "C" void NewMenuBatte(i32 a, i32 b, i32 c);

struct TIMER_s;
extern "C" void MenuRememberCursor(GAMEMENU_s *menu);
void MenuReset(void);
void ResetTimer(TIMER_s *timer, float time);

// GLOBAL: LEGOBATMAN 0x00ad69d0
extern GAMEMENU_s GameMenu[10];
// GLOBAL: LEGOBATMAN 0x0099e384
extern i32 GameMenuLevel;
// GLOBAL: LEGOBATMAN 0x00a9600c
extern TIMER_s g_unk00a9600c; // customiser timer
// GLOBAL: LEGOBATMAN 0x00aca830
extern u8 g_unk00aca830;
// GLOBAL: LEGOBATMAN 0x00aca850
extern f32 g_unk00aca850;
// GLOBAL: LEGOBATMAN 0x00acad78
extern i32 g_unk00acad78;

// GLOBAL: LEGOBATMAN 0x009c59d0
extern u8 *g_unk009c59d0; // the current character settings (0x78 bytes)
// GLOBAL: LEGOBATMAN 0x00acad30
extern u8 *g_unk00acad30; // the settings as last saved

// GLOBAL: LEGOBATMAN 0x00ab0950
extern i32 g_unk00ab0950;
// GLOBAL: LEGOBATMAN 0x00acad64
extern i32 g_unk00acad64;

struct WORLDINFO_s;
class Customiser {
public:
  static void Configure(char *filename, variptr_u *buffer,
                        variptr_u *buffer_end, i32 first_character,
                        i32 second_character, i32 menu_id, i32 special_index,
                        i32 camera_index, i32 (*weapon_from_name)(char *));
  static i32 HasChangedSinceSave();
  static void MenuEnd();
  static void MenuSaveAndExit();
  static void LoadAll(WORLDINFO_s *world);
  static void Draw3D();
};

extern u32 g_unk00acaf84;
extern u32 g_unk00acaf88;
extern u32 g_unk00acaf8c;
extern u32 g_unk00acaf90;

extern i32 g_unk00acacf4;

// FUNCTION: LEGOBATMAN 0x0060fb00
static void CustomiserEulerToMtxUnk(i32 *angles, f32 *m) {
  f32 c0 = NuSinApprox(angles[0] + 0x4000);
  f32 s0 = NuSinApprox(angles[0]);
  f32 c1 = NuSinApprox(angles[1] + 0x4000);
  f32 s1 = NuSinApprox(angles[1]);
  f32 c2 = NuSinApprox(angles[2] + 0x4000);
  f32 s2 = NuSinApprox(angles[2]);
  m[0] = c1 * c2;
  m[1] = c1 * s2;
  m[2] = -s1;
  volatile f32 t7 = m[7];
  f64 s0s1 = s0 * s1;
  m[4] = s0s1 * c2 - c0 * s2;
  m[5] = c0 * c2 + s2 * s0s1;
  m[6] = s0 * c1;
  m[7] = t7;
  volatile f32 t11 = m[11];
  m[8] = c2 * (s1 * c0) + s2 * s0;
  m[9] = s2 * (s1 * c0) - s0 * c2;
  m[10] = c1 * c0;
  m[11] = t11;
}

// FUNCTION: LEGOBATMAN 0x0060fc10
static void CustomiserMtxMulUnk(f32 *dst, f32 *a, f32 *b) {
  __declspec(align(16)) f32 t[16];
  t[0] = (a[0] * b[0]) + a[1] * b[4] + a[2] * b[8] + a[3] * b[12];
  t[1] = a[1] * b[5] + a[0] * b[1] + a[2] * b[9] + a[3] * b[13];
  t[2] = a[1] * b[6] + a[0] * b[2] + a[2] * b[10] + a[3] * b[14];
  t[3] = 0.0f;
  t[4] = a[5] * b[4] + b[0] * a[4] + a[6] * b[8] + b[12] * a[7];
  t[5] = a[5] * b[5] + a[4] * b[1] + a[6] * b[9] + b[13] * a[7];
  t[6] = a[5] * b[6] + a[4] * b[2] + a[6] * b[10] + b[14] * a[7];
  t[7] = 0.0f;
  t[8] = a[9] * b[4] + b[0] * a[8] + a[10] * b[8] + a[11] * b[12];
  t[9] = a[9] * b[5] + a[8] * b[1] + a[10] * b[9] + a[11] * b[13];
  t[10] = a[9] * b[6] + a[8] * b[2] + a[10] * b[10] + a[11] * b[14];
  t[11] = 0.0f;
  t[12] = a[13] * b[4] + b[0] * a[12] + a[14] * b[8] + a[15] * b[12];
  t[13] = a[13] * b[5] + a[12] * b[1] + a[14] * b[9] + a[15] * b[13];
  t[14] = a[13] * b[6] + a[12] * b[2] + a[14] * b[10] + a[15] * b[14];
  t[15] = 1.0f;
  NuMtxCopyInline(dst, t);
}

struct PC_GEOMETRY_BASIS_VECTOR {
  f32 x, y, z, w;
  PC_GEOMETRY_BASIS_VECTOR(const NUVEC4 &vector);
};

static inline void SetGeometryBasisVector(PC_GEOMETRY_BASIS_VECTOR &output,
                                          f32 x, f32 y, f32 z, f32 w) {
  output.x = x;
  output.y = y;
  output.z = z;
  output.w = w;
}

struct Unk_0060fdd0_s {
  u8 unk_00[0x30];
  i32 value; // 0x30
};

// FUNCTION: LEGOBATMAN 0x0060fdd0
static __declspec(noinline) i32 *Unk_0060fdd0(Unk_0060fdd0_s *p) {
  return &p->value;
}

// Keeps Unk_0060fdd0 alive and static until its caller is in this file.
i32 *Unk_InlineUser_0060fdd0(Unk_0060fdd0_s *p) { return Unk_0060fdd0(p); }

struct Unk_0060fde0_s {
  f32 x;
  f32 y;
  f32 z;
  f32 w;
  Unk_0060fde0_s(const Unk_0060fde0_s &v);
};

// FUNCTION: LEGOBATMAN 0x0060fde0
Unk_0060fde0_s::Unk_0060fde0_s(const Unk_0060fde0_s &v) {
  x = v.x;
  y = v.y;
  z = v.z;
  w = v.w;
}

// FUNCTION: LEGOBATMAN 0x0060fe00
PC_GEOMETRY_BASIS_VECTOR::PC_GEOMETRY_BASIS_VECTOR(const NUVEC4 &vector) {
  SetGeometryBasisVector(*this, vector.x, vector.y, vector.z, vector.w);
}

struct Unk_0060fe40_s {
  u8 unk_00[0x30];
  i32 value; // 0x30
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x0060fe40
i32 *Unk_0060fe40_s::Get() { return &value; }

struct Unk_0060fe50_s {
  u8 unk_00[0x48];
  i32 value; // 0x48
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0060fe50
i32 Unk_0060fe50_s::Get() { return value; }

struct Unk_0060fe60_s {
  u8 unk_00[0x48];
  i32 value; // 0x48
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x0060fe60
void Unk_0060fe60_s::Set(i32 v) { value = v; }

struct Unk_0060fe70_s {
  u8 unk_00[0x7c];
  i32 value; // 0x7c
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0060fe70
i32 Unk_0060fe70_s::Get() { return value; }

struct Unk_0060fe80_s {
  Unk_0060fe80_s *Get();
};

// FUNCTION: LEGOBATMAN 0x0060fe80
Unk_0060fe80_s *Unk_0060fe80_s::Get() { return this; }

struct PlayerView00610300 {
  char pad0[0x1fc];
  u8 flags_1fc; // 0x1fc, 0x80 = active
  char pad1fd[0x15b0 - 0x1fd];
  i16 id;
};
extern PlayerView00610300 *Player[8];

// FUNCTION: LEGOBATMAN 0x0060fe90
i32 Customiser_BothPlayersActive(void) {
  return Player[0] != NULL && (Player[0]->flags_1fc & 0x80) != 0 &&
         Player[1] != NULL && (Player[1]->flags_1fc & 0x80) != 0;
}

extern i32 g_unk00963504;

// FUNCTION: LEGOBATMAN 0x0060fec0
i32 Unk_0060fec0(void) { return g_unk00963504; }

// FUNCTION: LEGOBATMAN 0x0060fed0
void Unk_0060fed0(i32 flags) { g_unk00acacf4 |= flags; }

// FUNCTION: LEGOBATMAN 0x0060fee0
void Unk_0060fee0(i32 flags) { g_unk00acacf4 &= ~flags; }

// FUNCTION: LEGOBATMAN 0x0060fef0
i32 Customiser_GetUnk00acacf4(void) { return g_unk00acacf4; }

extern i32 g_unk00963594;

// FUNCTION: LEGOBATMAN 0x0060ff00
void Unk_0060ff00(i32 v) { g_unk00963594 = v; }

// FUNCTION: LEGOBATMAN 0x0060ff10
i32 Unk_0060ff10(void) { return g_unk00963594; }

extern i32 g_unk_acad38[];
extern i32 g_unk_acad5c[];

// FUNCTION: LEGOBATMAN 0x0060ff20
void Unk_0060ff20(i32 i, i32 v) {
  g_unk_acad5c[i] = 0;
  g_unk_acad38[i] = v;
}

// FUNCTION: LEGOBATMAN 0x0060ff40
void Unk0060ff40(u32 *buf, u32 buf_end) {
  g_unk00acaf90 = 0;
  g_unk00acaf8c = 0;
  g_unk00acaf88 = 0;
  g_unk00acaf84 = 0;
  u32 cur = *buf;
  if (cur + 0x200000 <= buf_end) {
    g_unk00acaf88 = cur;
    g_unk00acaf84 = cur;
    *buf += 0x200000;
    g_unk00acaf8c = *buf;
  }
}

// FUNCTION: LEGOBATMAN 0x0060ff90
u8 *Unk_0060ff90(i32 idx, i32 saved) {
  if (saved)
    return (u8 *)((i32(*)[15])g_unk00acad30 + idx);
  return (u8 *)((i32(*)[15])g_unk009c59d0 + idx);
}

// STUB: LEGOBATMAN 0x0060ffc0
// inlined memcmp gets different registers (count in esi, pointers ecx/edx)
i32 Customiser::HasChangedSinceSave() {
  u8 *saved = g_unk00acad30;
  u8 *cur = g_unk009c59d0;
  if (memcmp(cur, saved, 0x78) != 0 ||
      memcmp(cur + 0x18, saved + 0x18, 0x20) != 0 || cur[0x38] != saved[0x38] ||
      cur[0x74] != saved[0x74])
    return 1;
  return 0;
}

struct Cls00673370 {
  void Fn();
};
struct Unk672490View {
  void Fn(i32 a, i32 b);
};
struct Cust006130b0Obj;
extern struct Cust006130b0Obj g_obj00acad30;

// FUNCTION: LEGOBATMAN 0x00610110
void FUN_00610110() {
  ((Cls00673370 *)&g_obj00acad30)->Fn();
  ((Unk672490View *)&g_obj00acad30)->Fn(0, 0xb);
  ((Unk672490View *)&g_obj00acad30)->Fn(1, 0xb);
  g_unk00acad78 = 1;
}

// FUNCTION: LEGOBATMAN 0x00610150
void Unk_00610150(void) {}

// FUNCTION: LEGOBATMAN 0x00610160
void Customiser::MenuEnd() {
  g_unk00aca830 = 1;
  g_unk00aca850 = 0.6f;
  MenuRememberCursor(&GameMenu[GameMenuLevel]);
  MenuReset();
  ResetTimer(&g_unk00a9600c, 0.0f);
  g_unk00acad78 = 0;
}

extern f32 g_unk00969630[16];

struct Mtx006101b0 {
  f32 m[16];
  void Unk_006101b0();
};

// FUNCTION: LEGOBATMAN 0x006101b0
void Mtx006101b0::Unk_006101b0() { NuMtxCopyInline(m, g_unk00969630); }

struct CustomiserChars {
  char pad0[0x84];
  i16 id_a;
  i16 id_b;
};

struct CustomiserModel {
  char pad0[3];
  u8 loaded;
};

extern CustomiserChars *g_unk00acad34;
CustomiserModel *APICharacterLoaded(i32 character_id);

extern i32 g_unk009c5874;
extern i32 g_unk00963508;
struct CustomiserOwnerView {
  char pad0[0x2b08];
  i32 *table;
};

struct Chars00610300 {
  char pad0[0x84];
  i16 ids[2];
};
extern i32 g_unk00acad38[];

struct Customiser006101c0 {
  i32 f0;
  char pad4[0x24];
  f32 f28;
  i32 f2c;
  i32 f30;
  char pad34[0xc];
  i32 f40;
  i32 f44;
  i32 f48;
  char pad4c[0x30];
  i32 f7c;
  char pad80[0x40];
  i32 fc0;
  i32 fc4;
  i32 fc8;
  i32 fcc;
  char padd0[0x190];
  i32 f260;
  void FUN_00672490(i32 a, i32 b);
  Customiser006101c0 *Init();
};

// FUNCTION: LEGOBATMAN 0x006101c0
Customiser006101c0 *Customiser006101c0::Init() {
  Customiser006101c0 *p = this;
  i32 z = 0;
  p->f0 = z;
  p->f260 = z;
  p->fcc = z;
  p->fc8 = z;
  p->fc4 = z;
  p->fc0 = z;
  p->f48 = z;
  p->FUN_00672490(z, 0xf);
  p->FUN_00672490(1, 0xf);
  p->f7c = z;
  p->f28 = 0.0f;
  p->f44 = z;
  p->f40 = z;
  p->f30 = z;
  p->f2c = z;
  return p;
}

extern f32 g_unk00acae00[32];
extern i32 g_unk00acaea0[6];
extern f32 g_unk00acae30_pos[][16];

// FUNCTION: LEGOBATMAN 0x00610220
f32 *Unk_00610220(i32 i) { return g_unk00acae30_pos[i]; }

// FUNCTION: LEGOBATMAN 0x00610230
i32 Unk_00610230(i32 i) { return g_unk00acaea0[i * 3]; }

// FUNCTION: LEGOBATMAN 0x00610240
i32 Unk_00610240(i32 i) { return g_unk00acaea0[i * 3 + 2]; }

// FUNCTION: LEGOBATMAN 0x00610250
f32 *Unk_00610250(i32 i) { return &g_unk00acae00[i * 16]; }

struct Unk610260Item {
  char *name;
  char pad[0x18];
  char unk1c[0x10];
};
struct Unk610260Chars {
  char pad[0x38];
  Unk610260Item *items;
};
i16 PlayerItemType_FindIXFromName(char *name);
PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);

// FUNCTION: LEGOBATMAN 0x00610260
void *Unk_FindItemType_00610260(i32 i) {
  Unk610260Item *it = ((Unk610260Chars *)g_unk00acad34)->items +
                      ((u16 *)g_unk009c59d0)[i * 30 + 3];
  if (it == NULL) {
    return NULL;
  }
  i32 t = (u16)PlayerItemType_FindIXFromName(it->name);
  return PlayerItemType_FindFromIx((i16)t);
}

// FUNCTION: LEGOBATMAN 0x006102a0
void *Unk_006102a0(i32 i) {
  Unk610260Item *it = ((Unk610260Chars *)g_unk00acad34)->items +
                      ((u16 *)g_unk009c59d0)[i * 30 + 3];
  if (it != NULL) {
    return it->unk1c;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006102d0
char *Unk_006102d0(i32 i) {
  Unk610260Item *it = ((Unk610260Chars *)g_unk00acad34)->items +
                      ((u16 *)g_unk009c59d0)[i * 30 + 3];
  if (it != NULL) {
    return it->name;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00610300
i32 Customiser_GetSlotState_00610300(i32 i) {
  if (g_unk00acad38[i] == 2) {
    PlayerView00610300 *p = Player[0];
    Chars00610300 *c = (Chars00610300 *)g_unk00acad34;
    if (p == NULL || p->id != c->ids[i]) {
      if (Player[1] == NULL || Player[1]->id != c->ids[i]) {
        g_unk00acad38[i] = 0;
      }
    }
  }
  return g_unk00acad38[i];
}

struct Item00610c80 {
  i32 id;
  u32 flags;
  char pad[0x28 - 8];
};
struct CData00610c80 {
  char pad0[0x10];
  Item00610c80 *items;
  char pad1[0x48 - 0x14];
};
extern CData00610c80 *CDataList;

struct CustomPiece00610360 {
  char *name;
  i16 character_id;
  i16 icon_character_id;
  i16 weapon_model;
  i16 part_slots[3];
  i8 bonus_group;
  i8 variant;
  u16 flags;
  u32 name_flags_a;
  u32 name_flags_b;
  char pad1c[0x28 - 0x1c];
  i32 all_minikits;
};
struct CustomSet00963510 {
  const char *name;
  i32 f4;
  i32 f8;
};
struct Customiser00610360 {
  CustomSet00963510 *categories[11];
  CustomPiece00610360 *piece_sets[11];
  i32 piece_counts[11];
  i16 character_ids[2];
  char pad88[0x170 - 0x88];
  i8 locator_indices[12];
  i8 layer_indices[12];
  char pad188[0xda4 - 0x188];
  i16 default_pieces[2][12];
  f32 x_offsets[11];
  f32 y_offsets[11];
  f32 z_offsets[11];
};
// GLOBAL: LEGOBATMAN 0x00963510
extern CustomSet00963510 g_unk00963510[11];
extern i32 g_unk00963504;
extern i32 g_unk00963508;
extern i32 g_unk0096350c;
struct CustomiserInternal {
  void MenuDrawNames();
  i32 FindSetFromName(char *name);
  void FUN_00672220(CustomPiece00610360 *piece, NUFPAR *parser);
};
i32 CharIDFromName(char *name);
i32 CharVariant_Find(char *name);
void NuFParDestroy(NUFPAR *parser);
NUFPAR *NuFParCreate(char *filename);
int NuFParGetLine(NUFPAR *parser);
int NuFParGetWord(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);
int NuStrCpy(char *dst, const char *src);
int NuStrLen(const char *s);
int NuAToI(const char *s);

// FUNCTION: LEGOBATMAN 0x00610360
void Customiser::Configure(char *filename, variptr_u *buffer,
                           variptr_u *buffer_end, i32 first_character,
                           i32 second_character, i32 menu_id, i32 special_index,
                           i32 camera_index, i32 (*weapon_from_name)(char *)) {
  NUFPAR *parser;
  i32 category;
  i32 index;
  i32 locators[11];
  i32 layers[11];
  f32 x_offsets[11];
  f32 y_offsets[11];
  f32 z_offsets[11];
  u8 categories[440];
  CustomPiece00610360 pieces[440];
  char *names;
  i32 count;

  g_unk00963504 = menu_id;
  g_unk00963508 = special_index;
  g_unk0096350c = camera_index;
  if (first_character == -1 && second_character == -1) {
    return;
  }
  if (g_unk00acad34 != NULL) {
    return;
  }
  g_unk00acad30 = NULL;
  parser = NuFParCreate(filename);
  if (parser == NULL) {
    return;
  }

  for (category = 0; category < 11; category++) {
    z_offsets[category] = y_offsets[category] = x_offsets[category] = 0.0f;
  }
  for (category = 0; category < 11; category++) {
    layers[category] = locators[category] = -1;
  }
  memset(pieces, 0, sizeof(pieces));
  count = 0;
  names = buffer->char_ptr;
  while (count < 440) {
    if (NuFParGetLine(parser) == 0) {
      break;
    }
    if (NuFParGetWord(parser) == 0) {
      break;
    }
    category = ((CustomiserInternal *)&g_unk00acad30)
                   ->FindSetFromName(parser->word_buf);
    if (category != -1 && NuFParGetWord(parser) != 0) {
      CustomPiece00610360 *piece = &pieces[count];
      categories[count] = category;
      piece->name = names;
      piece->weapon_model = -1;
      piece->character_id = -1;
      piece->icon_character_id = -1;
      piece->part_slots[0] = -1;
      piece->part_slots[1] = -1;
      piece->part_slots[2] = -1;
      piece->bonus_group = -1;
      piece->variant = -1;
      piece->flags = 0;
      piece->name_flags_a = 0;
      piece->name_flags_b = 0;
      piece->all_minikits = 0;
      NuStrCpy(names, parser->word_buf);
      names += NuStrLen(parser->word_buf) + 1;
      NuStrLen(parser->word_buf);
      if (g_unk00963510[category].name == NULL && weapon_from_name != NULL) {
        piece->weapon_model = weapon_from_name(piece->name);
      }
      while (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "from") == 0) {
          if (NuFParGetWord(parser) != 0) {
            piece->character_id = CharIDFromName(parser->word_buf);
          }
        } else if (NuStrICmp(parser->word_buf, "icon_from") == 0) {
          if (NuFParGetWord(parser) != 0) {
            piece->icon_character_id = CharIDFromName(parser->word_buf);
          }
        } else if (NuStrICmp(parser->word_buf, "from_variant") == 0) {
          if (NuFParGetWord(parser) != 0) {
            piece->variant = CharVariant_Find(parser->word_buf);
          }
        } else if (NuStrICmp(parser->word_buf, "no_hat") == 0) {
          piece->flags |= 1;
        } else if (NuStrICmp(parser->word_buf, "hat_off") == 0) {
          piece->flags |= 0x20;
        } else if (NuStrICmp(parser->word_buf, "part_off") == 0) {
          piece->flags |= 0x40;
        } else if (NuStrICmp(parser->word_buf, "helmet") == 0) {
          piece->flags |= 2;
        } else if (NuStrICmp(parser->word_buf, "big_head") == 0) {
          piece->flags |= 4;
        } else if (NuStrICmp(parser->word_buf, "big_hat") == 0) {
          piece->flags |= 8;
        } else if (NuStrICmp(parser->word_buf, "not_demo") == 0) {
          piece->flags |= 0x10;
        } else if (NuStrICmp(parser->word_buf, "100_percent") == 0) {
          if (NuFParGetWord(parser) != 0) {
            i32 side = NuAToI(parser->word_buf);
            if (side == 1) {
              piece->flags |= 0x80;
            } else if (side == 2) {
              piece->flags |= 0x100;
            }
          }
        } else if (NuStrICmp(parser->word_buf, "default") == 0) {
          if (NuFParGetWord(parser) != 0) {
            i32 side = NuAToI(parser->word_buf);
            if (side == 1) {
              piece->flags |= 0x200;
            } else if (side == 2) {
              piece->flags |= 0x400;
            }
          }
        } else if (NuStrICmp(parser->word_buf, "allminikits_hero") == 0) {
          piece->all_minikits = 1;
        } else if (NuStrICmp(parser->word_buf, "allminikits_villain") == 0) {
          piece->all_minikits = 2;
        } else {
          ((CustomiserInternal *)&g_unk00acad30)->FUN_00672220(piece, parser);
        }
      }
      count++;
    } else if (NuStrICmp(parser->word_buf, "locator") == 0) {
      if (NuFParGetWord(parser) != 0) {
        category = ((CustomiserInternal *)&g_unk00acad30)
                       ->FindSetFromName(parser->word_buf);
        if (category != -1) {
          locators[category] = NuFParGetInt(parser);
          if (locators[category] < 0 || locators[category] >= 20) {
            locators[category] = -1;
          }
          while (NuFParGetWord(parser) != 0) {
            if (NuStrICmp(parser->word_buf, "xoffset") == 0) {
              x_offsets[category] = NuFParGetFloat(parser);
            } else if (NuStrICmp(parser->word_buf, "yoffset") == 0) {
              y_offsets[category] = NuFParGetFloat(parser);
            } else if (NuStrICmp(parser->word_buf, "zoffset") == 0) {
              z_offsets[category] = NuFParGetFloat(parser);
            }
          }
        }
      }
    } else if (NuStrICmp(parser->word_buf, "layer") == 0) {
      if (NuFParGetWord(parser) != 0) {
        category = ((CustomiserInternal *)&g_unk00acad30)
                       ->FindSetFromName(parser->word_buf);
        if (category != -1) {
          layers[category] = NuFParGetInt(parser);
          if (layers[category] < 0 || layers[category] >= 32) {
            layers[category] = -1;
          }
        }
      }
    }
  }
  NuFParDestroy(parser);
  if (count != 0) {
    Customiser00610360 *customiser;
    buffer->addr = ((u32)names + 3) & ~3u;
    customiser = (Customiser00610360 *)buffer->void_ptr;
    g_unk00acad34 = (CustomiserChars *)customiser;
    memset(customiser, 0, sizeof(*customiser));
    buffer->addr = (buffer->addr + sizeof(*customiser) + 3) & ~3u;
    customiser->character_ids[0] = first_character;
    customiser->character_ids[1] = second_character;
    for (category = 0; category < 11; category++) {
      CustomPiece00610360 *output;
      customiser->categories[category] = &g_unk00963510[category];
      customiser->piece_sets[category] =
          (CustomPiece00610360 *)buffer->void_ptr;
      customiser->piece_counts[category] = 0;
      customiser->locator_indices[category] = locators[category];
      customiser->layer_indices[category] = layers[category];
      customiser->x_offsets[category] = x_offsets[category];
      customiser->y_offsets[category] = y_offsets[category];
      customiser->z_offsets[category] = z_offsets[category];
      output = customiser->piece_sets[category];
      for (index = 0; index < count; index++) {
        if (categories[index] == category) {
          NuMemCpy(output, &pieces[index], sizeof(*output));
          customiser->piece_counts[category]++;
          output++;
        }
      }
      if (customiser->piece_counts[category] > 0) {
        buffer->addr = ((u32)output + 3) & ~3u;
      }
    }
    for (category = 0; category < 11; category++) {
      i32 second_found = 0;
      i32 first_found = 0;
      for (index = 0; index < customiser->piece_counts[category]; index++) {
        if (first_found && second_found) {
          break;
        }
        if (customiser->piece_sets[category][index].flags & 0x200) {
          customiser->default_pieces[0][category] = index;
          first_found = 1;
        }
        if (customiser->piece_sets[category][index].flags & 0x400) {
          customiser->default_pieces[1][category] = index;
          second_found = 1;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00610c80
void Customiser_ClearFlags_00610c80(i32 keep) {
  if (g_unk00acad34 != NULL) {
    for (i32 k = 0; k < 2; k++) {
      Item00610c80 *it =
          CDataList[((Chars00610300 *)g_unk00acad34)->ids[k]].items;
      if (it != NULL && it->id != 0) {
        do {
          if (keep == 0) {
            it->flags &= ~0x400;
          }
          it++;
        } while (it->id != 0);
      }
    }
  }
}

struct Ent00610ce0 {
  i32 v;
  char padA[0x10];
  i32 w;
  char padB[12];
};
struct World00610ce0 {
  char pad0[0x5294];
  Ent00610ce0 *tbl[1];
};
extern World00610ce0 *WORLD;

static __inline Ent00610ce0 *Ent00610ce0At(i32 b, i32 i) {
  if (WORLD->tbl[b])
    return &WORLD->tbl[b][i];
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00610ce0
i32 Customiser_Lookup_00610ce0(i32 a, i32 b) {
  if (WORLD->tbl[b] == NULL)
    return 0;
  if ((g_unk00acacf4 == 0) & 2)
    return 0;
  i32 r = -1;
  if (((CustomiserChars *)g_unk00acad34)->id_a == a)
    r = 0;
  if (((CustomiserChars *)g_unk00acad34)->id_b == a)
    r = 1;
  else if (r < 0)
    return 0;
  Ent00610ce0 *e = Ent00610ce0At(b, ((u16 *)g_unk009c59d0)[r * 30 + b]);
  return e->v;
}

// FUNCTION: LEGOBATMAN 0x00610d60
i32 Customiser_Lookup_00610d60(i32 a, i32 b) {
  if (WORLD->tbl[b] == NULL)
    return 0;
  if ((g_unk00acacf4 == 0) & 2)
    return 0;
  i32 r = -1;
  if (((CustomiserChars *)g_unk00acad34)->id_a == a)
    r = 0;
  if (((CustomiserChars *)g_unk00acad34)->id_b == a)
    r = 1;
  else if (r < 0)
    return 0;
  Ent00610ce0 *e = Ent00610ce0At(b, ((u16 *)g_unk009c59d0)[r * 30 + b]);
  return e->w;
}

struct CustSlot611070 {
  i32 ptr0;
  char pad4[0xc];
  i16 v10;
  char pad12[2];
  i32 p14;
  char pad18[4];
  i32 idx1c;
  struct CustSlotHolder611070 *h20;
};
struct CustSlotMtlList611070 {
  char pad0[0xc];
  void **arr;
};
struct CustSlotHolder611070 {
  char pad0[4];
  CustSlotMtlList611070 *list;
};
struct CustSlotMtl611070 {
  char pad0[0x74];
  i16 v74;
};
struct CustApiChars611070 {
  char pad0[0x1c];
  i16 *tab;
};
struct CustCategory611070 {
  i32 name;
};
struct CustomiserCfg611070 {
  CustCategory611070 *categories[11];
  char pad2c[0x84 - 0x2c];
  i16 ids[2];
};
extern CustSlot611070 g_unkaca988[2][11];
extern CustApiChars611070 *apicharsys;
void NuGScnRemove(void *p);
void NuTexDestroy(void *p);
void NuMtlUpdate(CustSlotMtl611070 *mtl);

// FUNCTION: LEGOBATMAN 0x00611070
void CustomiserFlushMaterials(i32 a) {
  i32 side;
  i32 category;
  CustSlot611070 *resource;
  if (a != 0 || g_unk00acad34 == NULL || !(g_unk00acacf4 & 1)) {
    return;
  }
  g_unk00acacf4 &= ~1;
  for (side = 0; side < 2; ++side) {
    if (apicharsys->tab[((CustomiserCfg611070 *)g_unk00acad34)->ids[side]] ==
        -1) {
      continue;
    }
    resource = g_unkaca988[side];
    for (category = 0; category < 11; ++category, ++resource) {
      if (((CustomiserCfg611070 *)g_unk00acad34)->categories[category]->name ==
              NULL ||
          category == 4) {
        continue;
      }
      if (resource->ptr0 != 0) {
        NuGScnRemove((void *)resource->ptr0);
        resource->ptr0 = 0;
      } else if (resource->p14 != 0) {
        i32 material_index = resource->idx1c;
        ((CustSlotMtl611070 *)resource->h20->list->arr[material_index])->v74 =
            resource->v10;
        NuMtlUpdate(
            (CustSlotMtl611070 *)resource->h20->list->arr[material_index]);
        NuTexDestroy((void *)resource->p14);
      }
    }
  }
}

struct M16_00610df0 {
  f32 m[16];
};
struct Res00610df0 {
  i32 pad0;
  i32 special[8];
};
struct Piece00610df0 {
  char pad0[0x12];
  u8 f12;
  char pad13[0x19];
};
struct CharData00610df0 {
  char pad0[0x214];
  i8 loc214;
  char pad215[3];
  i8 loc218;
};
struct Model00610df0 {
  char pad0[0x14];
  i32 poi[1];
};
struct Obj00610df0 {
  char pad0[0x50];
  Model00610df0 *model;
  struct {
    char pad0[0x24];
    CharData00610df0 *data;
  } *cd;
  char pad58[0xb98 - 0x58];
  M16_00610df0 locators[1];
  char padbd8[0x1548 - 0xbd8];
  f32 f1548;
  char pad154c[0x1574 - 0x154c];
  i32 helmet;
  char pad1578[0x15b0 - 0x1578];
  i16 id;
  char pad15b2[0x15c3 - 0x15b2];
  u8 f15c3;
  u8 f15c4;
};
struct Cust00610df0 {
  char pad0[0x2c];
  Piece00610df0 *sets[11];
  i32 counts[11];
  i16 ids[2];
  char pad88[0xdd4 - 0x88];
  f32 vx[11];
  f32 vy[11];
  f32 vz[11];
};
struct World00610df0 {
  char pad0[0x12c];
  struct {
    char pad0[0xd0];
    f32 f_d0;
  } *level;
};

// GLOBAL: LEGOBATMAN 0x00aca988
extern Res00610df0 g_unk00aca988[];
// GLOBAL: LEGOBATMAN 0x00969630
extern f32 g_unk00969630[16];
i32 NuSpecialExistsFn(void *special);
i32 NuSpecialDrawAt(void *special, f32 *mtx);
i32 MatrixReflection(f32 *matrix, i32 axis, f32 plane, f32 override_plane,
                     f32 *out);
extern "C" void NuRndrStartReflectionRender(i32 value);
extern "C" void NuRndrEndReflectionRender(void);

// STUB: LEGOBATMAN 0x00610df0
void FUN_00610df0(Obj00610df0 *obj, f32 *matrices) {
  CharData00610df0 *cd = obj->cd->data;
  Cust00610df0 *c = (Cust00610df0 *)g_unk00acad34;
  i32 side;
  i32 cat;
  if (c != 0) {
    side = obj->id != c->ids[0];
    for (cat = 0; cat < 11; cat++) {
      i32 joint;
      Res00610df0 *res = &g_unk00aca988[side * 11 + cat];
      if (cat == 0) {
        joint = cd->loc218;
      } else if (cat == 2 || cat == 1) {
        joint = cd->loc214;
      } else {
        continue;
      }
      if ((joint == -1 || obj->model->poi[joint] != 0) && c->counts[cat] > 0 &&
          cat != 3 && cat != 4) {
        if (cat == 0) {
          u8 *p = Unk_0060ff90(side, 0);
          if (p[0x3a] == 0 || (c->sets[0][*(u16 *)p].f12 & 0x20) != 0 ||
              (c->sets[2][((u16 *)p)[2]].f12 & 1) != 0 || obj->helmet != 0) {
            continue;
          }
        } else if (cat == 1) {
          u8 *p = Unk_0060ff90(side, 0);
          if (p[0x3a] != 0) {
            continue;
          }
        }
        if (NuSpecialExistsFn(res->special) != 0) {
          __declspec(align(16)) f32 draw[16];
          __declspec(align(16)) f32 trans[16];
          __declspec(align(16)) f32 tmp[16];
          __declspec(align(16)) f32 refl[16];
          __declspec(align(16)) f32 v[4];
          f32 *src;
          if (matrices != 0) {
            memcpy(draw, matrices + joint * 16, 0x40);
          } else {
            memcpy(draw, &obj->locators[joint], 0x40);
          }
          v[0] = ((Cust00610df0 *)g_unk00acad34)->vx[cat];
          v[1] = ((Cust00610df0 *)g_unk00acad34)->vy[cat];
          v[2] = ((Cust00610df0 *)g_unk00acad34)->vz[cat];
          NuMtxCopyInline(trans, g_unk00969630);
          trans[12] = v[0];
          trans[13] = v[1];
          trans[14] = v[2];
          trans[15] = 1.0f;
          CustomiserMtxMulUnk(tmp, trans, draw);
          NuMtxCopyInline(draw, tmp);
          NuSpecialDrawAt(res->special, draw);
          if (obj->f15c4 != 0 &&
              MatrixReflection(draw, obj->f15c3, obj->f1548,
                               ((World00610df0 *)WORLD)->level->f_d0,
                               refl) != 0) {
            NuRndrStartReflectionRender(0);
            NuSpecialDrawAt(res->special, refl);
            NuRndrEndReflectionRender();
          }
        }
        c = (Cust00610df0 *)g_unk00acad34;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00611160
i32 CustomiserEntryLoaded(CustomiserOwnerView *o) {
  if (g_unk00acad34 != NULL && g_unk009c5874 == 0 && g_unk00963508 > -1 &&
      o != NULL && o->table != NULL && o->table[g_unk00963508] != 0) {
    return 1;
  }
  return 0;
}

struct Cat006111a0 {
  char *name;
  u8 uses_special;
  i8 material_tag;
  i16 pad6;
  char *scene_file;
};
struct Piece006111a0 {
  char *name;
  i32 pad4[10];
};
struct Cust006111a0 {
  Cat006111a0 *cats[11];
  Piece006111a0 *sets[11];
  i32 counts[11];
};
struct Res006111a0 {
  void *scene;
  i32 special[4];
  i32 tex;
  i32 pad18[3];
};
struct World006111a0 {
  char pad0[0x104];
  variptr_u buf;
  variptr_u buf_end;
  char pad10c[0x5294 - 0x10c];
  Res006111a0 *res[11];
  void *shared[11];
  void *pack;
};
struct Mtl006111a0 {
  char pad0[0x40];
  u32 flags;
  char pad44[0x10];
  f32 f54;
  f32 f58;
  f32 f5c;
  char pad60[0x10];
  f32 f70;
  i16 f74;
  char pad76[0x9a - 0x76];
  u8 f9a;
};

// GLOBAL: LEGOBATMAN 0x00acacf0
extern i32 g_unk00acacf0;
// GLOBAL: LEGOBATMAN 0x00963594
extern i32 g_unk00963594;
// GLOBAL: LEGOBATMAN 0x00acaf80
extern void *g_unk00acaf80;
#define MTL006111A0 ((Mtl006111a0 *)g_unk00acaf80)
void Unk_0060f8d0(char *path);
void *NuGScnRead(variptr_u *buf, variptr_u buf_end, char *path);
i32 NuTexRead(char *path, variptr_u *buf, variptr_u buf_end);
i32 NuSpecialFind(void *scene, i32 *out, char *name, i32 flags);
struct NUMTL *NuMtlCreate(i32 count);
void NuMtlUpdate(Mtl006111a0 *mtl);

// STUB: LEGOBATMAN 0x006111a0
void Customiser::LoadAll(WORLDINFO_s *world_in) {
#define world ((World006111a0 *)world_in)
  Cust006111a0 *c;
  char icon_path[0x400];
  char piece_name[0x80];
  char path[0x80];
  i32 cat;
  i32 piece;
  if (g_unk00acad34 == NULL || g_unk009c5874 != 0 || g_unk00963508 <= -1 ||
      world == NULL || ((CustomiserOwnerView *)world)->table == NULL ||
      ((CustomiserOwnerView *)world)->table[g_unk00963508] == 0) {
    return;
  }
  g_unk00acacf0 = (i32)world;
  world->buf.addr = (world->buf.addr + 3) & ~3u;
  for (cat = 0; cat < 11; cat++) {
    c = (Cust006111a0 *)g_unk00acad34;
    if (c->counts[cat] > 0 && c->cats[cat]->name != NULL) {
      void *p = world->buf.void_ptr;
      i32 size = ((Cust006111a0 *)g_unk00acad34)->counts[cat] * 0x24;
      world->res[cat] = (Res006111a0 *)p;
      memset(p, 0, size);
      world->buf.addr += ((Cust006111a0 *)g_unk00acad34)->counts[cat] * 0x24;
    } else {
      world->res[cat] = NULL;
    }
  }
  g_unk00acad30 = (u8 *)((world->buf.addr + 3) & ~3u);
  world->buf.addr += 0x78;
  NuStrCpy(icon_path, "chars\\weirdo\\icons\\MENUICON_ALL.gsc");
  world->pack = NuGScnRead(&world->buf, world->buf_end, icon_path);
  for (cat = 0; cat < 11; cat++) {
    Res006111a0 *res = world->res[cat];
    world->shared[cat] = NULL;
    if (res != NULL) {
      c = (Cust006111a0 *)g_unk00acad34;
      if (g_unk00963594 != 0 && c->cats[cat]->uses_special != 0 &&
          c->cats[cat]->scene_file != NULL) {
        world->shared[cat] =
            NuGScnRead(&world->buf, world->buf_end, c->cats[cat]->scene_file);
        Unk_0060f8d0(((Cust006111a0 *)g_unk00acad34)->cats[cat]->scene_file);
      }
      for (piece = 0; piece < ((Cust006111a0 *)g_unk00acad34)->counts[cat];
           piece++, res++) {
        c = (Cust006111a0 *)g_unk00acad34;
        NuStrCpy(piece_name, c->sets[cat][piece].name);
        NuStrCpy(path, "chars\\weirdo\\");
        NuStrCat(path, ((Cust006111a0 *)g_unk00acad34)->cats[cat]->name);
        NuStrCat(path, "\\");
        NuStrCat(path, piece_name);
        if (((Cust006111a0 *)g_unk00acad34)->cats[cat]->uses_special != 0) {
          if (world->shared[cat] != NULL) {
            res->scene = world->shared[cat];
          } else {
            NuStrCat(path, ".gsc");
            world->buf.addr = (world->buf.addr + 0x3f) & ~0x3fu;
            res->scene = NuGScnRead(&world->buf, world->buf_end, path);
            if (res->scene != NULL) {
              Unk_0060f8d0(path);
            } else {
              Unk_0060f8d0(path);
            }
          }
          if (res->scene != NULL) {
            NuSpecialFind(res->scene, res->special, piece_name, 1);
          }
        } else if (((Cust006111a0 *)g_unk00acad34)->cats[cat]->material_tag !=
                   -1) {
          NuStrCat(path, ".pnt");
          if (res->tex == 0) {
            res->tex = NuTexRead(path, &world->buf, world->buf_end);
            if (res->tex != 0) {
              Unk_0060f8d0(path);
            } else {
              Unk_0060f8d0(path);
            }
          }
        }
      }
    }
  }
  g_unk00acaf80 = NuMtlCreate(1);
  MTL006111A0->f54 = 0.0f;
  MTL006111A0->f58 = 0.0f;
  MTL006111A0->f5c = 0.0f;
  MTL006111A0->flags = (MTL006111A0->flags & 0xffffefff) | 0x2000;
  MTL006111A0->flags &= 0xffff3fff;
  MTL006111A0->f70 = 1.0f;
  MTL006111A0->f74 = 0;
  NuMtlUpdate(MTL006111A0);
  g_unk00acacf4 |= 2;
}
#undef world

struct Chars006115a0 {
  char pad0[0x118];
  i32 v[22];
  __forceinline void Reset() {
    v[21] = v[20] = v[19] = v[18] = v[17] = v[16] = v[15] = v[14] = v[13] =
        v[12] = v[11] = v[10] = v[9] = v[8] = v[7] = v[6] = v[5] = v[4] = v[3] =
            v[2] = v[1] = v[0] = -1;
  }
};

// STUB: LEGOBATMAN 0x006115a0
void FUN_006115a0() {
  if (g_unk00acad34 != 0) {
    ((Chars006115a0 *)g_unk00acad34)->Reset();
  }
}

struct Obj00672ed0 {
  i16 Fn(i32 i);
  i32 FnSetUp(u16 *sel, i32 a, void *cfg, i32 b);
  i32 FnDist(i32 i);
};
struct CData00611850 {
  char pad0[0x16];
  i16 f16;
  char pad18[0x48 - 0x18];
};
extern char **TTab;
extern i16 g_unk009cdaac;

struct Unk611640Mtl {
  char pad0[0x74];
  u16 f74;
  char pad76[0x9a - 0x76];
  u8 f9a;
};
struct Unk611640List {
  char pad0[0xc];
  Unk611640Mtl **arr;
  i32 count;
};
struct Unk611640Model {
  char pad0[3];
  u8 loaded;
  Unk611640List *list;
};
struct Unk611640Slot {
  char pad0[5];
  i8 f5;
};
void NuMtlUpdate(Unk611640Mtl *mtl);
struct Unk611640Chars {
  Unk611640Slot *slots[11];
  char pad2c[0x84 - 0x2c];
  i16 ids[2];
  char pad88[0x118 - 0x88];
  i32 vals[2][11];
};

// FUNCTION: LEGOBATMAN 0x00611640
void FUN_00611640() {
  Unk611640Chars *obj = (Unk611640Chars *)g_unk00acad34;
  if (obj) {
    for (i32 i = 0; i < 2; i++) {
      Unk611640Model *model = (Unk611640Model *)APICharacterLoaded(obj->ids[i]);
      if (model && model->loaded) {
        for (i32 j = 0; j < 11; j++) {
          if (obj->vals[i][j] != -1) {
            for (i32 k = 0; k < model->list->count; k++) {
              if (model->list->arr[k]->f9a == obj->slots[j]->f5) {
                model->list->arr[k]->f74 = (u16)obj->vals[i][j];
                NuMtlUpdate(model->list->arr[k]);
              }
            }
          }
        }
      }
    }
  }
}

struct Unk00611730Piece {
  char pad0[0x12];
  u16 flags;
  char pad14[0x2c - 0x14];
};
struct Unk00611730Cust {
  char pad0[0x2c];
  Unk00611730Piece *sets[11];
  i32 counts[11];
};

struct Unk006117b0Piece {
  const char *name;
  char pad4[0x2c - 0x4];
};
struct Unk006117b0Cust {
  char pad0[0x2c];
  Unk006117b0Piece *sets[11];
  i32 counts[11];
};

// FUNCTION: LEGOBATMAN 0x00611730
void FUN_00611730() {
  Unk00611730Cust *c = (Unk00611730Cust *)g_unk00acad34;
  if (c != NULL) {
    for (i32 cat = 0; cat < 11; cat++) {
      if (c->counts[cat] > 0) {
        for (i32 i = 0; i < c->counts[cat]; i++) {
          if (c->sets[cat][i].flags & 0x80) {
            ((u16 *)Unk_0060ff90(0, 0))[cat] = i;
          }
          if (c->sets[cat][i].flags & 0x100) {
            ((u16 *)Unk_0060ff90(1, 0))[cat] = i;
          }
        }
      }
    }
  }
}

// from saga-pc legoapi/customiser.cpp (Customiser_FindPieceByName)
// FUNCTION: LEGOBATMAN 0x006117b0
Unk006117b0Piece *FUN_006117b0(char *name, i32 *category, i32 *index) {
  if (g_unk00acad34 == NULL) {
    return NULL;
  }
  for (i32 i = 0; i < 11; i++) {
    for (i32 j = 0; j < ((Unk006117b0Cust *)g_unk00acad34)->counts[i]; j++) {
      if (NuStrICmp(name,
                    ((Unk006117b0Cust *)g_unk00acad34)->sets[i][j].name) == 0) {
        if (category != NULL) {
          *category = i;
        }
        if (index != NULL) {
          *index = j;
        }
        return &((Unk006117b0Cust *)g_unk00acad34)->sets[i][j];
      }
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00611850
static void FUN_00611850(i32 a, i32 b) {
  for (i32 i = 0; i < 2; i++) {
    if (a == -1 || i == a) {
      CustomiserChars *c = g_unk00acad34;
      if (c != NULL) {
        ((CData00611850 *)CDataList)[(&c->id_a)[i]].f16 =
            ((Obj00672ed0 *)&g_unk00acad30)->Fn(i);
      }
      if (b == 0) {
        char *p = (char *)g_unk009c59d0 + i * 0x3c + 0x18;
        *p = 0;
        sprintf(p, "%s %i", TTab[g_unk009cdaac], i + 1);
      }
    }
  }
}

struct Cust006118e0 {
  char pad0[0x38];
  u8 *specials;
  char pad3c[0x58 - 0x3c];
  i32 counts[11];
  u16 ids[2];
  char pad88[0xb88 - 0x88];
  u8 flag_b88[2];
  char padb8a[2];
  f32 f_b8c[2];
};
struct Obj00672e50 {
  i32 Fn(i32 start, i32 cat, i32 step);
};
struct Obj00672ed0b {
  i16 Fn(i32 i);
};
struct Obj00672020 {
  void SetRandomZ(f32 *v);
};
struct CData006118e0 {
  char pad0[0x16];
  i16 f16;
  char pad18[0x48 - 0x18];
};
struct World006118e0 {
  char pad0[0x2b08];
  i32 **table;
};
extern f32 g_unk00acae00[32];
extern i32 g_unk00acaea0[6];
extern f32 g_unk00acacc8[];
extern f32 g_unk00aca960[];
extern f32 g_unk00acaca0[];
extern f32 g_unk00acaeec[];
extern i32 g_unk00acad5c[2];
extern f32 g_unk00acad58;
extern f32 g_unk00acad54;
extern f32 g_unk00acad48;
extern f32 g_unk00acad44;
extern f32 g_unk00acad40;
extern void *g_unk00a958ac;
extern CData006118e0 *g_unk00acb81c;
void ResetAnimPacket(void *packet, i32 animation);
i32 NuSpecialFind(struct nugscn_s *scene, struct nuhspecial_s *out, char *name);
u8 *Unk_0060ff90(i32 idx, i32 saved);

// STUB: LEGOBATMAN 0x006118e0
void FUN_006118e0(World006118e0 *world) {
  Cust006118e0 *c = (Cust006118e0 *)g_unk00acad34;
  if (c == 0 || g_unk009c5874 != 0 || g_unk00963508 <= -1 || world == 0 ||
      world->table == 0 || world->table[g_unk00963508] == 0) {
    return;
  }
  i32 i;
  for (i = 0; i < 2; i++) {
    ResetAnimPacket((char *)c + 0x88 + i * 0x48, -1);
    c = (Cust006118e0 *)g_unk00acad34;
    c->f_b8c[i] = 0.0f;
    c = (Cust006118e0 *)g_unk00acad34;
    c->flag_b88[i] = 2;
    c = (Cust006118e0 *)g_unk00acad34;
    i16 id = c->ids[i];
    if (Player[0]->id != id && Player[1]->id != id) {
      g_unk00acad5c[i] = 0;
      g_unk00acad38[i] = 0;
      c = (Cust006118e0 *)g_unk00acad34;
    }
  }
  if (((World006118e0 *)WORLD)->table[g_unk00963508] != 0) {
    i32 k;
    for (k = 0; k < 2; k++) {
      f32 *m = &g_unk00acae00[k * 16];
      m[0] = g_unk00969630[0];
      m[1] = g_unk00969630[1];
      m[2] = g_unk00969630[2];
      m[3] = g_unk00969630[3];
      m[4] = g_unk00969630[4];
      m[5] = g_unk00969630[5];
      m[6] = g_unk00969630[6];
      m[7] = g_unk00969630[7];
      m[8] = g_unk00969630[8];
      m[9] = g_unk00969630[9];
      m[10] = g_unk00969630[10];
      m[11] = g_unk00969630[11];
      m[12] = g_unk00969630[12];
      m[13] = g_unk00969630[13];
      m[14] = g_unk00969630[14];
      m[15] = g_unk00969630[15];
      f32 *p = (f32 *)((World006118e0 *)WORLD)->table[g_unk00963508][2] + k * 6;
      f32 a[3];
      f32 b[3];
      __declspec(align(16)) f32 d[4];
      __declspec(align(16)) f32 e[4];
      a[0] = p[0];
      a[1] = p[1];
      a[2] = p[2];
      b[0] = p[3];
      b[1] = p[4];
      b[2] = p[5];
      d[0] = b[0] - a[0];
      d[1] = b[1] - a[1];
      d[2] = b[2] - a[2];
      NuVecNorm((struct nuvec_s *)d, (struct nuvec_s *)d);
      d[3] = 1.0f;
      e[0] = d[0];
      e[1] = 0.0f;
      e[2] = d[2];
      e[3] = d[3];
      NuVecNorm((struct nuvec_s *)e, (struct nuvec_s *)e);
      e[3] = 1.0f;
      g_unk00acaea0[k * 3] = 0;
      g_unk00acaea0[k * 3 + 1] = NuAtan2D(d[0], d[2]) + 0x8000;
      CustomiserEulerToMtxUnk(&g_unk00acaea0[k * 3], &g_unk00acae00[k * 16]);
      g_unk00acae00[k * 16 + 12] = a[0];
      g_unk00acae00[k * 16 + 13] = a[1];
      g_unk00acae00[k * 16 + 14] = a[2];
      g_unk00acae00[k * 16 + 15] = 1.0f;
      ((Obj00672020 *)&g_unk00acad30)->SetRandomZ(&g_unk00acacc8[k * 5]);
      ((Obj00672020 *)&g_unk00acad30)->SetRandomZ(&g_unk00aca960[k * 5]);
      ((Obj00672020 *)&g_unk00acad30)->SetRandomZ(&g_unk00acaca0[k * 5]);
    }
    c = (Cust006118e0 *)g_unk00acad34;
  }
  for (i = 0; i < 2; i++) {
    if (c != 0) {
      i16 r = ((Obj00672ed0b *)&g_unk00acad30)->Fn(i);
      ((CData006118e0 *)g_unk00acb81c)[(i16)c->ids[i]].f16 = r;
      c = (Cust006118e0 *)g_unk00acad34;
    }
  }
  g_unk00acad58 = 0.0f;
  i32 j;
  for (j = 0; j < 2; j++) {
    c = (Cust006118e0 *)g_unk00acad34;
    for (i = 0; i < 11; i++) {
      if (c->counts[i] > 0) {
        u16 *row = (u16 *)Unk_0060ff90(j, 0);
        i32 v = ((Obj00672e50 *)&g_unk00acad30)->Fn(row[i] - 1, i, 1);
        ((u16 *)Unk_0060ff90(j, 0))[i] = (u16)v;
        if (i == 3) {
          i32 n;
          for (n = 0; n < ((Cust006118e0 *)g_unk00acad34)->counts[3]; n++) {
            u8 *s = ((Cust006118e0 *)g_unk00acad34)->specials + n * 0x2c;
            NuSpecialFind(g_unk00a958ac, (i32 *)(s + 0x1c), *(char **)s, 0);
          }
        }
        c = (Cust006118e0 *)g_unk00acad34;
      }
    }
    g_unk00acaeec[j * 24] = 1000.0f;
  }
  g_unk00acad54 = 0.0f;
  g_unk00acad48 = 0.0f;
  g_unk00acad44 = 1.0f;
  g_unk00acad40 = 1.0f;
}

struct CamSlot00611d20 {
  f32 x;
  f32 y;
  f32 z;
  f32 pad[13];
};
struct V3_00611d20 {
  f32 x;
  f32 y;
  f32 z;
};
struct V4_00611d20 {
  f32 x;
  f32 y;
  f32 z;
  f32 w;
};
struct CamObj00611d20 {
  char pad0[8];
  f32 *pos;
};
struct CamWorld00611d20 {
  char pad0[0x2b08];
  CamObj00611d20 **table;
};
struct Obj00672ad0 {
  void GetModes(i32 *a, i32 *b);
};
// GLOBAL: LEGOBATMAN 0x0096350c
extern i32 g_unk0096350c;
struct Hold00612dd0;
// GLOBAL: LEGOBATMAN 0x00acae30
extern Hold00612dd0 g_unk00acae30[2];
// GLOBAL: LEGOBATMAN 0x00aca818
extern u8 HubMissionActive0;
// GLOBAL: LEGOBATMAN 0x00a96020
extern f32 g_unk00a96020;
// GLOBAL: LEGOBATMAN 0x00acadac
extern i32 g_unk00acadac;
f32 NuFmod(f32 a, f32 b);

// FUNCTION: LEGOBATMAN 0x00611d20
void FUN_00611d20(V3_00611d20 *position, V3_00611d20 *target) {
  __declspec(align(16)) V3_00611d20 look;
  __declspec(align(16)) V3_00611d20 cur;
  i32 mode_a = 0;
  i32 mode_b = 0;
  if (g_unk0096350c >= 0) {
    f32 *p = ((CamWorld00611d20 *)WORLD)->table[g_unk0096350c]->pos;
    cur.x = p[0];
    cur.y = p[1];
    cur.z = p[2];
    cur.y = cur.y - (f64)0.9f;
    ((Obj00672ad0 *)&g_unk00acad30)->GetModes(&mode_a, &mode_b);
#define CAMSLOTS ((CamSlot00611d20 *)g_unk00acae30)
    look.x = CAMSLOTS[0].x;
    look.y = CAMSLOTS[0].y;
    look.z = CAMSLOTS[0].z;
    NuVecAddInline(&look.x, &CAMSLOTS[1].x, &look.x);
    NuVecScaleInline(&look.x, &look.x, 0.5f);
    look.y = look.y + (f64)0.34f;
    if (mode_b == 1) {
      i32 idx = g_unk00acadac;
      if (HubMissionActive0 == 0) {
        idx = (idx + 1) % 2;
      }
      look.x = CAMSLOTS[idx].x;
      look.z = CAMSLOTS[idx].z;
      V4_00611d20 diff;
      V4_00611d20 step;
      NuVecSubInline(&diff.x, &look.x, &cur.x);
      NuVecScaleInline(&step.x, &diff.x, 0.55f);
      NuVecAddInline(&cur.x, &cur.x, &step.x);
    } else {
      V4_00611d20 diff;
      V4_00611d20 step;
      NuVecSubInline(&step.x, &look.x, &cur.x);
      NuVecScaleInline(&diff.x, &step.x, 0.42f);
      NuVecAddInline(&cur.x, &cur.x, &diff.x);
    }
    cur.x = cur.x + NuSinApprox((u16)(NuFmod(g_unk00a96020, 9.321f) /
                                      (f64)9.321f * 65536.0)) *
                        0.03000000163912775;
    cur.y = cur.y + NuSinApprox((u16)(NuFmod(g_unk00a96020, 5.792f) /
                                      (f64)5.792f * 65536.0)) *
                        0.015000000819563875;
    cur.z = cur.z + NuSinApprox((u16)(NuFmod(g_unk00a96020, 7.183f) /
                                      (f64)7.183f * 65536.0)) *
                        0.015000000819563875;
    *position = cur;
    *target = look;
#undef CAMSLOTS
  }
}

struct Piece00612090 {
  char *name;
  char pad4[2];
  i16 f6;
  char pad8[0xa];
  u8 f12;
  char pad13;
  u32 f14;
  u32 f18;
  char pad1c[0x10];
};
struct Cust00612090 {
  char pad0[0x2c];
  Piece00612090 *sets[11];
  i32 counts[11];
  i16 ids[2];
};
struct CharCfg00612090 {
  char pad0[0x13c];
  u32 f13c;
  char pad140[0x14];
  i32 f154;
  i32 f158;
  i32 f15c;
  i32 f160;
  i32 f164;
  char pad168[0x62];
  i16 f1ca;
  i16 f1cc;
  char pad1ce[0x67];
  i8 f235;
};
struct CData00612090 {
  char pad0[4];
  u32 flags;
  char pad8[0xe];
  i16 f16;
  char pad18[0xc];
  CharCfg00612090 *cfg;
  char pad28[0x20];
};
#define CDL ((CData00612090 *)CDataList)
i32 LevelObject_FindIndexFromName(char *name);

// FUNCTION: LEGOBATMAN 0x00612090
void FUN_00612090() {
  Cust00612090 *c = (Cust00612090 *)g_unk00acad34;
  u16 *sel = (u16 *)g_unk009c59d0;
  i32 side;
  if (c != 0) {
    for (side = 0; side < 2; side++, sel += 0x1e) {
      i32 id = c->ids[side];
      if (id != -1) {
        CData00612090 *cd = &CDL[id];
        CharCfg00612090 *cfg = cd->cfg;
        i32 cat;
        i32 base;
        cfg->f13c = 0x80000;
        base = c->sets[0][sel[0]].f6;
        cfg->f235 = base >= 0 ? CDL[base].cfg->f235 : -1;
        i32 r = ((Obj00672ed0 *)&g_unk00acad30)->FnSetUp(sel, -1, cfg, 0);
        cfg->f154 = r;
        cfg->f158 = r;
        cfg->f15c = r;
        cfg->f160 = r;
        cfg->f164 = r;
        cd->flags &= 3;
        for (cat = 0; cat < 11; cat++) {
          if (c->counts[cat] > 0) {
            if (cat != 0 || (c->sets[2][sel[2]].f12 & 1) == 0) {
              cd->flags |= c->sets[cat][sel[cat]].f14;
            }
            {
              u32 f = cd->flags;
              if ((f & 0x80) != 0) {
                f |= 0x10000000;
                cd->flags = f;
              }
            }
            cfg->f13c |= c->sets[cat][sel[cat]].f18 | 0x10000000;
          }
        }
        if ((c->sets[2][sel[2]].f12 & 1) != 0) {
          cfg->f13c |= 0x10;
        }
        {
          Piece00612090 *p =
              &((Cust00612090 *)g_unk00acad34)
                   ->sets[3][((u16 *)g_unk009c59d0)[side * 0x1e + 3]];
          cfg->f1cc = PlayerItemType_FindIXFromName(p->name);
        }
        {
          Piece00612090 *p =
              &((Cust00612090 *)g_unk00acad34)
                   ->sets[3][((u16 *)g_unk009c59d0)[side * 0x1e + 3]];
          cfg->f1ca = LevelObject_FindIndexFromName(p ? p->name : 0);
        }
      }
    }
    for (side = 0; side < 2; side++) {
      Cust00612090 *c2 = (Cust00612090 *)g_unk00acad34;
      if (c2 != 0) {
        CDL[c2->ids[side]].f16 = ((Obj00672ed0 *)&g_unk00acad30)->Fn(side);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00612290
i32 CustomiserCharactersLoaded() {
  CustomiserModel *a;
  CustomiserModel *b;
  if (g_unk00acad34 == NULL) {
    return 0;
  }
  a = APICharacterLoaded(g_unk00acad34->id_a);
  b = APICharacterLoaded(g_unk00acad34->id_b);
  if (a != NULL && a->loaded != 0 && b != NULL) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006122e0
void Customiser::MenuSaveAndExit() {
  PlaySfx("menuBack", 0);
  g_unk00acad64 = 1;
  if (g_unk00ab0950 == 0 && HasChangedSinceSave()) {
    Hub_ClearStats();
    Text_FillInExtendedSaveInfo();
    if (TriggerAutoSave() != 0) {
      MenuEnd();
      return;
    }
    MenuEnd();
    NewMenuBatte(1000, -1, -1);
    return;
  }
  MenuEnd();
}

// GLOBAL: LEGOBATMAN 0x00ad72c8
extern i32 g_unk00ad72c8;
// GLOBAL: LEGOBATMAN 0x00aca814
extern i16 HubFreePlayModel[2];
// GLOBAL: LEGOBATMAN 0x00aca819
extern u8 HubMissionActive1;
// GLOBAL: LEGOBATMAN 0x00acadac
extern i32 g_unk00acadac;
// GLOBAL: LEGOBATMAN 0x009437e8
extern f32 g_unk009437e8;
// GLOBAL: LEGOBATMAN 0x00943808
extern f32 STATSPOSY;
// GLOBAL: LEGOBATMAN 0x00943810
extern f32 g_unk00943810;
// GLOBAL: LEGOBATMAN 0x00943814
extern f32 g_unk00943814;
// GLOBAL: LEGOBATMAN 0x009631b0
extern i32 g_unk009631b0;
// GLOBAL: LEGOBATMAN 0x009cd8bc
extern i16 g_unk009cd8bc;
// GLOBAL: LEGOBATMAN 0x009cd8c0
extern i16 g_unk009cd8c0;
// GLOBAL: LEGOBATMAN 0x009cdb54
extern i16 g_unk009cdb54;
// GLOBAL: LEGOBATMAN 0x009cda70
extern i16 g_unk009cda70;

struct Unk672520View {
  i32 Get(i32 i);
};
#include "../nu2api/nu3d/nuhspecial.h"
void FUN_0061f8f0(i32 id, struct IconDrawName *name, f32 x, f32 y, f32 z,
                  f32 scale, i32 special_index, f32 alpha_a, f32 alpha_b,
                  i32 draw_icon, NUHSPECIAL *special);
void DrawPlayerIconPrompts(i32, i32, f32, i32, i32, i32, i32, i32, i32, f32,
                           i32, i32, i32, i32);

// STUB: LEGOBATMAN 0x00612340
void FUN_00612340() {
  i32 select[2] = {1, 1};
  i32 cancel[2] = {1, 1};
  i32 action[2] = {1, 1};
  if (g_unk00ad72c8 != 0) {
    return;
  }
  for (i32 i = 0; i < 2; i++) {
    i32 side;
    f32 alpha;
    if ((HubMissionActive0 == 0 || HubMissionActive1 == 0) &&
        g_unk00acadac != 0) {
      side = (i + 1) % 2;
    } else {
      side = i;
    }
    // HubMissionActive0/1 lie right after HubFreePlayModel[2].
    alpha = ((u8 *)&HubFreePlayModel[2])[i] != 0 ? 1.0f : g_unk009437e8;
    FUN_0061f8f0(HubFreePlayModel[i], 0, (i != 0 ? 1 : -1) * g_unk00943814,
                 STATSPOSY, 0.0f, g_unk00943810, g_unk009631b0, alpha, alpha, 1,
                 0);
    i32 type = ((Unk672520View *)&g_unk00acad30)->Get(i);
    cancel[i] &= type != 16;
    action[i] = cancel[i];
    action[i] = (Customiser_GetSlotState_00610300(side) == 0) & cancel[i];
    select[i] &= cancel[i];
    select[i] = (Customiser_GetSlotState_00610300(side) == 0) & (type >= 11) &
                select[i];
  }
  DrawPlayerIconPrompts(HubMissionActive0, select[0] ? g_unk009cd8bc : -1, 1.0f,
                        action[0] ? g_unk009cdb54 : -1,
                        cancel[0] ? g_unk009cd8c0 : -1, -1, g_unk009cda70,
                        HubMissionActive1, select[1] ? g_unk009cd8bc : -1, 1.0f,
                        action[1] ? g_unk009cdb54 : -1,
                        cancel[1] ? g_unk009cd8c0 : -1, -1, g_unk009cda70);
  ((CustomiserInternal *)&g_unk00acad30)->MenuDrawNames();
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_customiser_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_customiser_unk(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_3_customiser_unk(f32 *v, f32 a, i32 i) {
  v[48] = NuVecMagInline(v);
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_0060f9d0(f32 *v) {
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
}

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_0060fa30(f32 *v) { NuVec4NormInline(v, v + 4); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_0060fae0(f32 *v, i32 i) {
  NuMtxSetTransInline(v + 16, v);
}

typedef Res00610df0 Res00612960;
struct AddPart00612960 {
  void *matrix;
  u32 p4;
  f32 *vel;
  u32 pc[2];
  f32 f14;
  f32 f18;
  f32 f1c;
  u32 p20;
  i32 *special;
  u32 p28;
  u32 flags;
  u32 p30[3];
  void (*f3c)(void *);
  u32 p40[4];
  void (*f50)(void *);
  u32 p54;
  void (*f58)(void *);
  u32 p5c[16];
  f32 time_step;
  u32 pa0;
  void *owner;
  u32 pa8[12];
};
struct Slot00612960 {
  char pad0[0x14];
  i32 tbl[11];
};
struct Chr00612960 {
  char pad0[0x24];
  i8 pad24[0x217 - 0x24];
};
struct Obj00612960 {
  char pad0[0x50];
  Slot00612960 *slots;
  char *pad54;
  char pad58[0x530 - 0x58];
  char pad530[0x15b0 - 0x530];
  u16 f15b0;
};
struct World00612960 {
  char pad0[0x5294];
  char *res[11];
};
struct Cv00612960 {
  char pad0[0x2c];
  char *sets[11];
  char pad58[0x84 - 0x58];
  u16 f84;
};
extern AddPart00612960 Default_ADDPART;
extern f32 DAT_008514cc;
extern f32 DAT_00854284;
extern f64 DAT_00851088;
extern f32 FRAMETIME;
extern char DAT_00ad05d8[];
void SetKillPartMom(f32 *v);
void *AddPart(AddPart00612960 *p);
u64 Cheats_CheckFlags(u64 flags);
void PartStop_Flickerer(void *);
void FUN_005f7bb0(void *);
void FUN_005f7d00(void *);

struct ModelRef006125f0 {
  i16 id;
  i16 pad2;
};
struct Hier006125f0 {
  char pad0[0xc];
  Mtl006111a0 **materials;
  i32 material_count;
};
struct Model006125f0 {
  i32 pad0;
  Hier006125f0 *hierarchy;
  char pad8[0x6c - 8];
};
struct ApiChars006125f0 {
  char pad0[0x18];
  Model006125f0 *models;
  i16 *tab;
};
struct Special006125f0 {
  void *scene;
  void *special;
  void *instance;
};
struct Res006125f0 {
  void *scene;
  Special006125f0 special;
  i32 original_tex;
  i32 tex;
  i32 pad18;
  i32 material_index;
  Model006125f0 *model;
};
extern "C" void *NuGScnRead(u32 *buf, u32 buf_end, char *path);

// from saga-pc legoapi/customiser.cpp (Customiser_LoadAccessories)
// STUB: LEGOBATMAN 0x006125f0
void FUN_006125f0(i32 list, void *buf, u32 buf_end, i32 mode) {
  ModelRef006125f0 *models = (ModelRef006125f0 *)list;
  Model006125f0 *model;
  i32 side;
  i32 cat;
  i32 i;
  i32 id;
  char piece_name[0x80];
  char path[0x80];
  if (g_unk00acad34 == NULL) {
    return;
  }
  if (mode == 2) {
    Unk0060ff40((u32 *)buf, buf_end);
    return;
  }
  id = models != NULL ? models->id : g_unk00acad34->id_a;
  while (id != -1) {
    if (id == g_unk00acad34->id_a) {
      side = 0;
    } else if (id == g_unk00acad34->id_b) {
      side = 1;
    } else {
      goto next;
    }
    {
      model = &((ApiChars006125f0 *)apicharsys)
                   ->models[((ApiChars006125f0 *)apicharsys)->tab[id]];
      for (cat = 0; cat < 11; ++cat) {
        u16 piece;
        Res006125f0 *res = &((Res006125f0 *)g_unk00aca988)[side * 11 + cat];
        memset(res, 0, sizeof(*res));
        if (((Cust006111a0 *)g_unk00acad34)->cats[cat]->name == NULL ||
            ((Cust006111a0 *)g_unk00acad34)->counts[cat] <= 0) {
          continue;
        }
        ((Res006125f0 *)g_unk00aca988)[side * 11 + cat].model = model;
        piece = ((u16 *)Unk_0060ff90(side, 0))[cat];
        NuStrCpy(piece_name,
                 ((Cust006111a0 *)g_unk00acad34)->sets[cat][piece].name);
        NuStrCpy(path, "chars\\weirdo\\");
        NuStrCat(path, ((Cust006111a0 *)g_unk00acad34)->cats[cat]->name);
        NuStrCat(path, "\\");
        NuStrCat(path, piece_name);
        if (((Cust006111a0 *)g_unk00acad34)->cats[cat]->uses_special != 0) {
          NuStrCat(path, ".gsc");
          if (mode == 3) {
            res->scene = (void *)Customiser_Lookup_00610ce0(id, cat);
          } else {
            res->scene = NuGScnRead((u32 *)buf, buf_end, path);
          }
          if (res->scene != NULL) {
            NuSpecialFind(res->scene, (i32 *)&res->special, piece_name, 1);
          }
        } else {
          if (((Cust006111a0 *)g_unk00acad34)->cats[cat]->material_tag == -1) {
            continue;
          }
          NuStrCat(path, ".pnt");
          if (mode == 3) {
            res->tex = Customiser_Lookup_00610d60(id, cat);
          } else {
            res->tex =
                NuTexRead(path, (variptr_u *)buf, *(variptr_u *)&buf_end);
          }
          if (res->tex == 0) {
            continue;
          }
          for (i = 0; i < model->hierarchy->material_count; ++i) {
            Mtl006111a0 *mtl = model->hierarchy->materials[i];
            if (mtl->f9a !=
                ((Cust006111a0 *)g_unk00acad34)->cats[cat]->material_tag) {
              continue;
            }
            res->material_index = i;
            if (mode != 0) {
              res->original_tex =
                  ((Chars006115a0 *)g_unk00acad34)->v[side * 11 + cat];
            } else {
              res->original_tex = model->hierarchy->materials[i]->f74;
            }
            model->hierarchy->materials[i]->f74 = (i16)res->tex;
            NuMtlUpdate(model->hierarchy->materials[i]);
          }
        }
      }
    }
  next:
    if (models != NULL) {
      models++;
      id = models->id;
    } else {
      if (id != g_unk00acad34->id_a) {
        break;
      }
      id = g_unk00acad34->id_b;
    }
  }
  if (mode != 3) {
    g_unk00acacf4 |= 1;
  }
}

static __inline i32 Network00612960() {
  return Customiser_GetSlotState_00610300(0) == 2 ||
         Customiser_GetSlotState_00610300(1) == 2;
}

// STUB: LEGOBATMAN 0x00612960
void FUN_00612960(Obj00612960 *o, i32 a, i32 b, f32 off) {
  i32 cat = *(i8 *)(*(i32 *)(o->pad54 + 0x24) + 0x217);
  Cv00612960 *cv = (Cv00612960 *)g_unk00acad34;
  if (cv != NULL && cat != -1 && o->slots->tbl[cat] != 0) {
    i32 k;
    i32 side = cv->f84 != o->f15b0;
    for (k = 0; k < 11; k++) {
      World00612960 *w;
      Res00612960 *r;
      if ((Customiser_GetSlotState_00610300(0) != 2 &&
           Customiser_GetSlotState_00610300(1) != 2) ||
          ((w = (World00612960 *)WORLD) != NULL && w->res[k] != 0)) {
        w = (World00612960 *)WORLD;
        if (Network00612960())
          r = (Res00612960 *)(w->res[k] +
                              ((u16 *)Unk_0060ff90(side, 0))[k] * 0x24);
        else
          r = &g_unk00aca988[side * 11 + k];
        if (r != NULL && k != 3 && k != 4) {
          if (k == 0) {
            u8 *p = Unk_0060ff90(side, 0);
            if (p[0x3a] == 0)
              continue;
            if ((((Cv00612960 *)g_unk00acad34)
                     ->sets[2][*(u16 *)(p + 4) * 0x2c + 0x12] &
                 1) ||
                (((Cv00612960 *)g_unk00acad34)
                     ->sets[0][*(u16 *)p * 0x2c + 0x12] &
                 0x20))
              continue;
          } else {
            if (k == 1 && Unk_0060ff90(side, 0)[0x3a] != 0)
              continue;
            if (((Cv00612960 *)g_unk00acad34)
                    ->sets[k][((u16 *)Unk_0060ff90(side, 0))[k] * 0x2c + 0x12] &
                0x40)
              continue;
          }
          if (NuSpecialExistsFn(r->special) != 0) {
            f32 mom[3];
            AddPart00612960 p;
            SetKillPartMom(mom);
            mom[1] = mom[1] + off;
            if (a != -1)
              mom[1] = (f32)((f64)mom[1] + DAT_00851088);
            p = Default_ADDPART;
            p.f14 = DAT_008514cc;
            p.f18 = DAT_008514cc;
            p.f1c = DAT_00854284;
            p.matrix = (char *)o + cat * 0x40 + 0xb98;
            p.vel = mom;
            p.special = r->special;
            if (Cheats_CheckFlags(1) != 0)
              p.owner = DAT_00ad05d8;
            else
              p.owner = (char *)o + 0x530;
            p.time_step = FRAMETIME;
            p.flags = (b != 0 ? 0xfffffc10 : 0) + 0x480;
            p.f50 = PartStop_Flickerer;
            p.f58 = FUN_005f7d00;
            p.f3c = FUN_005f7bb0;
            AddPart(&p);
          }
        }
      }
    }
  }
}

#define G9C (*(char **)&g_unk009c59d0)
char *FUN_0060ff90(i32 a, i32 b);

struct CustItem00612c20 {
  i32 ptr0;
  char pad4[0x10];
  i32 p14;
  char pad18[0xc];
};
struct CustOwner00612c20 {
  char pad0[0x5294];
  CustItem00612c20 *items[0xb];
  i32 slots[0xb];
  i32 f52ec;
};
struct CustCounts00612c20 {
  char pad0[0x58];
  i32 counts[0xb];
};
extern i32 g_unk00acacf0;
extern void *g_unk00acaf80;
void FUN_00611640();
void NuMtlDestroy(void *material);

// FUNCTION: LEGOBATMAN 0x00612c20
void FUN_00612c20(CustOwner00612c20 *owner) {
  if (g_unk00acad34 != NULL && (g_unk00acacf4 & 2)) {
    g_unk00acacf4 &= ~2;
    if (g_unk00acacf4 == 0) {
      FUN_00611640();
    }
    if (owner == NULL) {
      owner = (CustOwner00612c20 *)g_unk00acacf0;
      if (owner == NULL) {
        return;
      }
    }
    for (i32 i = 0; i < 0xb; i++) {
      CustItem00612c20 *it = owner->items[i];
      if (it != NULL) {
        for (i32 j = 0; j < ((CustCounts00612c20 *)g_unk00acad34)->counts[i];
             j++, it++) {
          if (it->ptr0 != 0) {
            if (it->ptr0 != owner->slots[i]) {
              NuGScnRemove((void *)it->ptr0);
            }
            it->ptr0 = 0;
          } else if (it->p14 != 0) {
            NuTexDestroy((void *)it->p14);
          }
        }
        if (owner->slots[i] != 0) {
          NuGScnRemove((void *)owner->slots[i]);
          owner->slots[i] = 0;
        }
      }
    }
    if (g_unk00acaf80 != NULL) {
      NuMtlDestroy(g_unk00acaf80);
    }
    if (owner->f52ec != 0) {
      NuGScnRemove((void *)owner->f52ec);
      owner->f52ec = 0;
    }
    g_unk00acad30 = NULL;
    g_unk00acacf0 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00612d50
void Customiser_UpperNames_00612d50(void) {
  i32 i;
  i32 len;
  for (i = 0; i < 2; i++) {
    NuStrUpr(G9C + i * 0x3c + 0x18, G9C + i * 0x3c + 0x18);
    len = NuStrLen(G9C + i * 0x3c + 0x18);
    for (; len < 0xc; len++) {
      FUN_0060ff90(i, 0)[len + 0x18] = ' ';
    }
    G9C[i * 0x3c + 0x24] = 0;
    FUN_00611850(i, 0);
  }
}

struct Pl00612dd0 {
  char pad0[0x5c];
  f32 pos[3];
  char pad68[0x1fc - 0x68];
  u8 f1fc;
  char pad1fd[0x15b0 - 0x1fd];
  i16 id;
};
struct Hold00612dd0 {
  f32 pos[3];
  f32 pad0c[13];
};
struct Near00612dd0 {
  i32 active;
  f32 f4;
  i32 pad8[22];
};
struct Ids00612dd0 {
  char pad0[0x84];
  i16 ids[2];
};
struct WorldHdr00612dd0 {
  char pad0[0x12c];
  char *level;
};
// Mac: class VuVec (16 bytes, 16-aligned).
struct __declspec(align(16)) VuVec00612dd0 {
  f32 x, y, z, w;
  f32 LengthSq() const { return x * x + y * y + z * z; }
  f32 Length() const { return NuFsqrt(LengthSq()); }
};
#define PL00612DD0(n) ((Pl00612dd0 *)Player[n])
#define IDS00612DD0 ((Ids00612dd0 *)g_unk00acad34)
// GLOBAL: LEGOBATMAN 0x00acae30
extern Hold00612dd0 g_unk00acae30[2];
// GLOBAL: LEGOBATMAN 0x00acaee4
extern Near00612dd0 g_unk00acaee4[2];
// GLOBAL: LEGOBATMAN 0x00acadf8
extern i32 g_unk00acadf8[2];
extern "C" f32 NuFsqrt(f32 f);
void *WorldInfo_CurrentlyActive(void);

// STUB: LEGOBATMAN 0x00612dd0
i32 FUN_00612dd0(void) {
  i32 res[2];
  res[0] = 0;
  res[1] = 0;
  char *lvl = ((WorldHdr00612dd0 *)WorldInfo_CurrentlyActive())->level;
  if (lvl != NULL && (*(u32 *)(lvl + 0x64) & 0x4000000) == 0)
    return 0;
  for (i32 i = 0; i < 2; i++) {
    if (g_unk00acad38[i] == 2) {
      if ((Player[0] == NULL || PL00612DD0(0)->id != IDS00612DD0->ids[i]) &&
          (Player[1] == NULL || PL00612DD0(1)->id != IDS00612DD0->ids[i]))
        g_unk00acad38[i] = 0;
    }
    if (g_unk00acad38[i] != 2) {
      res[i] = 0;
      continue;
    }
    i32 who = ((Obj00672ed0 *)&g_unk00acad30)->FnDist(i);
    if (who < 0) {
      res[i] = 0;
      continue;
    }
    Pl00612dd0 *pl = PL00612DD0(who);
    if (pl->id != IDS00612DD0->ids[0] && pl->id != IDS00612DD0->ids[1]) {
      res[i] = 0;
      continue;
    }
    VuVec00612dd0 a, b, v;
    a.x = g_unk00acae30[i].pos[0];
    a.y = g_unk00acae30[i].pos[1];
    a.z = g_unk00acae30[i].pos[2];
    b.x = pl->pos[0];
    b.y = pl->pos[1];
    b.z = pl->pos[2];
    v.x = b.x - a.x;
    v.y = b.y - a.y;
    v.z = b.z - a.z;
    f32 d = v.Length();
    if (g_unk00acaee4[i].active == 0) {
      if (d > 0.15f && g_unk00acaee4[i].f4 > 1.0f) {
        g_unk00acaee4[i].active = 1;
        res[i] = 0;
      } else {
        g_unk00acaee4[i].active = 0;
        res[i] = 0;
      }
    } else {
      res[i] = d <= 0.15f;
    }
  }
  if (g_unk00acad38[0] == 2) {
    if ((Player[0] == NULL || PL00612DD0(0)->id != IDS00612DD0->ids[0]) &&
        (Player[1] == NULL || PL00612DD0(1)->id != IDS00612DD0->ids[0]))
      g_unk00acad38[0] = 0;
    else
      g_unk00acadf8[0] = res[0];
  }
  if (g_unk00acad38[1] == 2) {
    if ((Player[0] == NULL || PL00612DD0(0)->id != IDS00612DD0->ids[1]) &&
        (Player[1] == NULL || PL00612DD0(1)->id != IDS00612DD0->ids[1]))
      g_unk00acad38[1] = 0;
    else
      g_unk00acadf8[1] = res[1];
  }
  if (Player[0] != NULL && (PL00612DD0(0)->f1fc & 0x80) != 0 &&
      Player[1] != NULL && (PL00612DD0(1)->f1fc & 0x80) != 0) {
    if (res[0] != 0 && res[1] != 0)
      return 1;
  } else if (res[0] != 0 || res[1] != 0) {
    return 1;
  }
  return 0;
}

struct Cust006130b0Obj {
  void GetModes(i32 *a, i32 *b);
  i32 Check(i32 i);
  void Fn(f32 dt, i32 i);
  void Seek(i32 *value, i32 target, i32 rate);
};
// GLOBAL: LEGOBATMAN 0x00acad30
extern Cust006130b0Obj g_obj00acad30;
// GLOBAL: LEGOBATMAN 0x00acafa0
extern f32 g_unk00acafa0;
// GLOBAL: LEGOBATMAN 0x00acaee8
extern f32 g_unk00acaee8[];
// GLOBAL: LEGOBATMAN 0x00acad00
extern f32 g_unk00acad00[];
// GLOBAL: LEGOBATMAN 0x00acad58
extern f32 g_unk00acad58;
// GLOBAL: LEGOBATMAN 0x00acaeb8
extern f32 g_unk00acaeb8[];
// GLOBAL: LEGOBATMAN 0x00acae80
extern f32 g_unk00acae80[][4];
// GLOBAL: LEGOBATMAN 0x00acacc8
extern i32 g_arr00acacc8[][10];
// GLOBAL: LEGOBATMAN 0x00aca960
extern i32 g_arr00aca960[][10];
// GLOBAL: LEGOBATMAN 0x00acaca0
extern i32 g_arr00acaca0[][10];
// GLOBAL: LEGOBATMAN 0x00acae30
extern f32 g_unk00acae30_pos[][16];
// GLOBAL: LEGOBATMAN 0x009618a4
extern u16 g_unk009618a4;
// GLOBAL: LEGOBATMAN 0x0096195c
extern u16 g_unk0096195c;
// GLOBAL: LEGOBATMAN 0x00963504
extern i32 g_unk00963504;
// GLOBAL: LEGOBATMAN 0x009635a0
extern f32 g_unk009635a0[3];
// GLOBAL: LEGOBATMAN 0x009635b0
extern f32 g_unk009635b0[3];
// GLOBAL: LEGOBATMAN 0x009635c0
extern f32 g_unk009635c0[3];
i32 Unk_JumpSlotFromId(i32 id, i32 *next_out);
extern f32 g_unk00acad68[];
void FUN_0059ab00(void *model, void *anim, f32 a, f32 b, f32 c, f32 d);
void PushAway(void *pos, f32 a, i32 b, i32 c, i32 d, i32 e, i32 f, f32 g,
              i32 h);
f32 SeekValF(f32 current, f32 target, f32 rate);
float SeekLinearF(float current, float target, float step);
i32 GetMenuID();
extern f32 g_unk00851084;

struct Cust6130b0 {
  Cat006111a0 *cats[11];
  u8 *sets[11];
  i32 counts[11];
  i16 ids[2];
};

// STUB: LEGOBATMAN 0x006130b0
void FUN_006130b0(CustomiserOwnerView *o) {
  Cust6130b0 *c = (Cust6130b0 *)g_unk00acad34;
  if ((g_unk00acacf4 & 2) == 0 || c == NULL) {
    return;
  }
  if (CustomiserEntryLoaded(o) == 0) {
    return;
  }
  i32 modes[2];
  g_obj00acad30.GetModes(&modes[0], &modes[1]);
  g_unk00acafa0 = FRAMETIME + g_unk00acafa0;
  for (i32 i = 0; i < 2; i++) {
    if (Customiser_GetSlotState_00610300(i) == 2) {
      g_unk00acaee8[i * 24] = g_unk00acaee8[i * 24] + FRAMETIME;
    }
    if (g_obj00acad30.Check(i) != 0) {
      g_obj00acad30.Fn(FRAMETIME, i);
    }
    g_obj00acad30.Seek(g_arr00acacc8[i], 0xd556, 0x2aaa);
    g_obj00acad30.Seek(g_arr00aca960[i], 0x1555, 0x4000);
    g_obj00acad30.Seek(g_arr00acaca0[i], 0xe000, 0x4000);
    f32 t0 = g_unk009c59d0[i * 0x3c + 0x3a] != 0 ? (f64)0.42f * 0.4f : 0.0;
    g_unk00acad00[i * 6] = SeekValF(g_unk00acad00[i * 6], t0, g_unk00851084);
    f32 t1 = g_unk009c59d0[i * 0x3c + 0x3a] == 0 ? (f64)0.42f * 0.4f : 0.0;
    g_unk00acad00[i * 6 + 6] =
        SeekValF(g_unk00acad00[i * 6 + 6], t1, g_unk00851084);
    g_unk00acad68[i] = g_unk00acad68[i] + FRAMETIME;
    Unk611640Model *model = (Unk611640Model *)APICharacterLoaded(c->ids[i]);
    if (model != NULL && model->loaded != 0) {
      Unk_JumpSlotFromId(
          *(i16 *)(c->sets[3] + ((u16 *)g_unk009c59d0)[i * 30 + 3] * 0x2c + 8),
          0);
      u8 *cnt = (u8 *)c + 0xb88 + i;
      if (*cnt > 0) {
        *((u8 *)c + 0xb88 + i) = *cnt - 1;
      }
      u8 *cc = (u8 *)g_unk00acad34;
      *(u16 *)(cc + i * 0x48 + 0xc0) = *(u16 *)(cc + i * 0x48 + 0xbe);
      u8 *item = (u8 *)Unk_FindItemType_00610260(i);
      if (item != NULL) {
        *(u16 *)((u8 *)g_unk00acad34 + i * 0x48 + 0xc2) = *(u16 *)(item + 0xce);
      } else if (Customiser_GetSlotState_00610300(i) == 2) {
        *(u16 *)((u8 *)g_unk00acad34 + i * 0x48 + 0xc2) = g_unk009618a4;
      } else {
        *(u16 *)((u8 *)g_unk00acad34 + i * 0x48 + 0xc2) = g_unk0096195c;
      }
      f32 seek = SeekValF(g_unk00acaeb8[i], 1.0f, FRAMETIME * 80.0);
      g_unk00acaeb8[i] = seek;
      FUN_0059ab00(model, (u8 *)c + i * 0x48 + 0x88, seek * (FRAMETIME * 30.0),
                   0.0f, FRAMETIME, 0.0f);
      f32 x = (i != 0 ? 0.56f : 0.0f) + g_unk00acafa0;
      f32 d = i != 0 ? 0.64f : 0.0f;
      f32 y = g_unk00acafa0 + d;
      f32 w[4];
      w[0] = g_unk009635a0[0] * (f64)0.01f;
      w[1] = g_unk009635a0[1] * (f64)0.01f;
      w[2] = g_unk009635a0[2] * (f64)0.01f;
      f32 s = NuSinApprox((i32)(NuFmod((f32)(y * 360.0 * (f64)0.3f), 360.0f) *
                                182.04444885253906));
      f32 *out = g_unk00acae80[i];
      __declspec(align(16)) f32 v[4];
      v[0] = w[0] * s;
      v[1] = w[1] * s;
      v[2] = w[2] * s;
      out[0] = v[0];
      out[1] = v[1];
      out[2] = v[2];
      out[3] = w[3];
      f32 w2[3];
      w2[0] = g_unk009635c0[0] * (f64)0.025f;
      w2[1] = g_unk009635c0[1] * (f64)0.025f;
      w2[2] = g_unk009635c0[2] * (f64)0.025f;
      f32 s2 = NuSinApprox((i32)(NuFmod((f32)(x * 360.0 * (f64)0.18f), 360.0f) *
                                 182.04444885253906));
      f32 v2[3];
      v2[0] = w2[0] * s2;
      v2[1] = w2[1] * s2;
      v2[2] = w2[2] * s2;
      out[0] = out[0] + v2[0];
      out[1] = out[1] + v2[1];
      out[2] = out[2] + v2[2];
      f32 w3[3];
      w3[0] = g_unk009635b0[0] * (f64)0.2f;
      w3[1] = g_unk009635b0[1] * (f64)0.2f;
      w3[2] = g_unk009635b0[2] * (f64)0.2f;
      out[0] = w3[0] + out[0];
      out[1] = out[1] + w3[1];
      out[2] = w3[2] + out[2];
      if (Customiser_GetSlotState_00610300(0) != 2 &&
          Customiser_GetSlotState_00610300(1) != 2) {
        for (i32 j = 0; j < 11; j++) {
          u8 *entry = ((u8 **)o)[0x14a5 + j];
          if (((i32 *)c)[0x58 / 4 + j] > 0 && c->cats[j] != NULL &&
              entry != NULL) {
            Cat006111a0 *cat = c->cats[j];
            if (c->cats[j]->uses_special == 0 && cat->material_tag != -1) {
              u8 *row = Unk_0060ff90(i, 0);
              u8 *p = entry + ((u16 *)row)[j] * 0x24;
              if (*(i32 *)(p + 0x14) != 0) {
                for (i32 k = 0; k < model->list->count; k++) {
                  Unk611640Mtl *mtl = model->list->arr[k];
                  if (mtl->f9a == cat->material_tag &&
                      (i16)mtl->f74 != *(i32 *)(p + 0x14)) {
                    i32 *slot = &((i32 *)c)[0x118 / 4 + i * 11 + j];
                    if (*slot == -1) {
                      *slot = (i16)mtl->f74;
                    }
                    model->list->arr[k]->f74 = (u16) * (i32 *)(p + 0x14);
                    NuMtlUpdate(model->list->arr[k]);
                  }
                }
              }
            }
          }
        }
      }
    }
    f32 e = g_unk00acad78 != 0 ? 1.5f : 0.5f;
    if (Customiser_GetSlotState_00610300(i) != 2) {
      if (e > 0.0f) {
        PushAway(g_unk00acae30_pos[i], e, 0, 0, 0, 0, 0, 2.5f, 5);
      }
    }
  }
  f32 want = GetMenuID() == g_unk00963504 && g_unk00acad64 == 0 ? 1.0f : 0.0f;
  g_unk00acad58 = SeekLinearF(g_unk00acad58, want, FRAMETIME * 1.5);
}

struct Unk672310View {
  u32 Mask(u16 *idx, i32 sel, i32 unused, i32 mode);
};
struct Unk6723e0View {
  i32 Select(i32 arg);
};
struct Unk672460View {
  i32 Check(i32 i);
};
struct Cls00673be0 {
  void Fn(i32 a);
};
struct Cust6137e0World {
  char pad0[0x2af4];
  void *lights;
  char pad2af8[0x2b08 - 0x2af8];
  i32 **table;
  char pad2b0c[0x5294 - 0x2b0c];
  u8 *specials[11];
};
struct Cust6137e0Model {
  char pad0[3];
  u8 loaded;
  char pad4[0x10];
  i32 tbl[1];
};
struct Cust6137e0Cat {
  char pad0[4];
  u8 uses_special;
};
struct Unk5a73d0World;
struct nuvec_s;
struct Unk429060Mtx;
void FloorTarget_Draw(Unk5a73d0World *world, nuvec_s *position, u16 x_rotation,
                      u16 z_rotation, f32 alpha, f32 scale, i32 object0,
                      i32 object1);
void rtlResetEx(void *a, i32 b);
void rtlApplySetScale(void *a, void *b, void *c, i32 d, i32 e, f32 f, i32 g);
void FUN_0063de30(void *a, f32 b);
void FUN_0071ddc0(f32 *p, f32 r, u16 a, u16 b, u16 c, u16 d, int flag);
void _NuRndrCurve(f32 *pts, i32 n, i32 flag, f32 w, f32 a, void *mtl, i32 z,
                  f32 f);
i32 GameDrawCharacterModel(char *model, void *animation, Unk429060Mtx *matrix,
                           Unk429060Mtx *secondary, Unk429060Mtx *reflection,
                           Unk429060Mtx *auxiliary, char *object, u32 flags,
                           void *character_data);
void VuMtxSetTranslation(f32 *m, f32 *v);
void NuMtxPreRotateX(void *m, i32 a);
void NuMtxPreRotateY(void *m, i32 a);
void FUN_00686340(void *m, i32 a);
void FUN_006863f0(void *m, void *angles);
char *NuSpecialGetName(void *sp);
i32 NuStrICmp(const char *a, const char *b);
i32 GetMenuID();
void SetLevelLights(void *set, f32 scale);
void *WorldInfo_CurrentlyActive();
// GLOBAL: LEGOBATMAN 0x00acb82c
extern u8 *g_unk00acb82c;
// GLOBAL: LEGOBATMAN 0x00acad70
extern i32 g_unk00acad70[];
// GLOBAL: LEGOBATMAN 0x00acafb0
extern f32 g_unk00acafb0[4];
// GLOBAL: LEGOBATMAN 0x00acafc0
extern u32 g_unk00acafc0;
// GLOBAL: LEGOBATMAN 0x00acafa4
extern i32 g_unk00acafa4;
// GLOBAL: LEGOBATMAN 0x00963640
extern i32 g_unk00963640;
// GLOBAL: LEGOBATMAN 0x00963644
extern i32 g_unk00963644;
// GLOBAL: LEGOBATMAN 0x00a95ff0
extern f32 g_unk00a95ff0;
// GLOBAL: LEGOBATMAN 0x00acaf80
extern void *g_unk00acaf80;

// STUB: LEGOBATMAN 0x006137e0
void Customiser::Draw3D() {
  __declspec(align(16)) f32 lightA[5];
  __declspec(align(16)) f32 lightB[5];
  __declspec(align(16)) f32 m[16];
  __declspec(align(16)) f32 bm[16];
  __declspec(align(16)) f32 id16[16];
  __declspec(align(16)) f32 tmp[16];
  __declspec(align(16)) f32 hm[16];
  __declspec(align(16)) f32 hr[16];
  __declspec(align(16)) f32 hi[16];
  __declspec(align(16)) f32 ht[16];
  i32 ang[3];
  f32 p[3];
  f32 q[4];
  f32 pts[12];
  f32 t[3];
  Cust6137e0World *world = (Cust6137e0World *)WorldInfo_CurrentlyActive();
  i32 inMenu = GetMenuID() == g_unk00963504 && g_unk00acad64 == 0;
  f32 pulse =
      (f32)(NuSinApprox((i32)(g_unk00a95ff0 * 360.0 * 3.0 * 65536.0 / 360.0)) *
                0.5 +
            1.0);
  if (g_unk00acad34 != NULL && g_unk009c5874 == 0 && g_unk00963508 > -1 &&
      world != NULL && world->table != NULL &&
      world->table[g_unk00963508] != NULL && (g_unk00acacf4 & 2)) {
    for (i32 i = 0; i < 2; i++) {
      u8 *cc = (u8 *)g_unk00acad34;
      u8 *row = g_unk009c59d0 + i * 0x3c;
      f32 *pos = g_unk00acae30_pos[i];
      if (((Unk6723e0View *)&g_unk00acad30)->Select(i) >= 0 &&
          Customiser_GetSlotState_00610300(i) == 2) {
        f32 s = g_unk00acadf8[(i + 1) % 2] != 0 ? pulse : 1.0f;
        FloorTarget_Draw((Unk5a73d0World *)WORLD, (nuvec_s *)pos, 0, 0,
                         1.0f + (s - 1.0f), 1.0f, -1, -1);
        continue;
      }
      i32 id = *(i16 *)(cc + 0x84 + i * 2);
      Cust6137e0Model *model = (Cust6137e0Model *)APICharacterLoaded(id);
      if (model == NULL || model->loaded == 0 || cc[0xb88 + i] > 0) {
        continue;
      }
      u8 *mtl = g_unk00acb82c + id * 0x240;
      i32 sel = inMenu ? g_unk00acad70[i] : -1;
      if (((Unk672520View *)&g_unk00acad30)->Get(i) >= 0xb) {
        sel = -1;
      }
      rtlResetEx(lightA, 1);
      rtlApplySetScale(world->lights, lightB, pos, 0, -1, 1.0f, 0);
      FUN_0063de30(lightA, 1.0f);
      ((Cls00673be0 *)&g_unk00acad30)->Fn((i32)row);
      u32 r[2];
      r[0] =
          ((Unk672310View *)&g_unk00acad30)->Mask((u16 *)row, sel, (i32)mtl, 0);
      r[1] =
          ((Unk672310View *)&g_unk00acad30)->Mask((u16 *)row, sel, (i32)mtl, 1);
      i32 drawn = 0;
      i32 j = 0;
      do {
        if (j != 0) {
          SetLevelLights(world->lights, pulse);
        }
        if (((Unk672460View *)&g_unk00acad30)->Check(i)) {
          f32 *v = &g_unk00acaee8[i * 0x18];
          ang[0] = (i32)v[-2];
          ang[1] = (i32)v[6];
          ang[2] = (i32)v[0];
          NuMtxCopyInline(m, g_unk00969630);
          CustomiserEulerToMtxUnk(ang, m);
          p[0] = v[-2];
          p[1] = v[-1];
          p[2] = v[0];
        } else {
          NuMtxCopyInline(m, &g_unk00acae00[i * 16]);
          p[0] = g_unk00acae80[i][0] + m[12];
          p[1] = g_unk00acae80[i][1] + m[13];
          p[2] = m[14] + g_unk00acae80[i][2];
        }
        m[12] = p[0];
        m[13] = p[1];
        m[14] = p[2];
        m[15] = 1.0f;
        drawn = GameDrawCharacterModel(
            (char *)model, cc + 0x88 + i * 0x48, (Unk429060Mtx *)m, 0, 0,
            (Unk429060Mtx *)(cc + i * 0x500 + 0x188), 0, r[j],
            (void *)(((u8 *)g_unk00acb81c) + id * 0x48));
        if (j != 0) {
          SetLevelLights(world->lights, 1.0f);
        }
        j++;
      } while (r[1] != 0 && j < 2);

      f32 *bp = (f32 *)(cc + i * 0x500);
      q[0] = bp[0x2b8 / 4];
      q[1] = pos[1];
      q[2] = bp[0x2c0 / 4];
      q[3] = bp[0x2c4 / 4];
      FUN_0071ddc0(q, 0.1f, 0x32, 0, 0, 0, 1);
      q[0] = bp[0x2f8 / 4];
      q[1] = pos[1];
      q[2] = bp[0x300 / 4];
      q[3] = bp[0x304 / 4];
      FUN_0071ddc0(q, 0.1f, 0x32, 0, 0, 0, 1);
      q[0] = bp[0x5b8 / 4];
      q[1] = pos[1];
      q[2] = bp[0x5c0 / 4];
      q[3] = bp[0x5c4 / 4];
      FUN_0071ddc0(q, 0.275f, 0x64, 0, 0, 0, 1);

      if (drawn != 0) {
        pts[0] = bp[0x1b8 / 4];
        pts[1] = bp[0x1bc / 4];
        pts[2] = bp[0x1c0 / 4];
        pts[3] = bp[0x1c4 / 4];
        pts[4] = bp[0x1b8 / 4];
        pts[5] = bp[0x1bc / 4];
        pts[6] = bp[0x1c0 / 4];
        pts[7] = bp[0x1c4 / 4];
        t[0] = g_unk009635b0[0] * 1.25f;
        t[1] = g_unk009635b0[1] * 1.25f;
        t[2] = g_unk009635b0[2] * 1.25f;
        pts[8] = pos[0] + t[0];
        pts[9] = pos[1] + t[1];
        pts[10] = pos[2] + t[2];
        _NuRndrCurve(pts, 3, 1, 4.0f, 1.0f, g_unk00acaf80, 0, 0.0f);
      }

      for (i32 k = 0; k < 0xb; k++) {
        i32 idx;
        if (k == 0) {
          idx = (i8)mtl[0x218];
        } else if (k == 1 || k == 2) {
          idx = (i8)mtl[0x214];
        } else {
          continue;
        }
        if (idx != -1 && model->tbl[idx] == 0) {
          continue;
        }
        u8 *sp = world->specials[k];
        if (sp == NULL || ((i32 *)(cc + 0x58))[k] <= 0 ||
            ((Cust6137e0Cat **)cc)[k]->uses_special == 0) {
          continue;
        }
        u8 *special = sp + ((u16 *)row)[k] * 0x24 + 4;
        if (NuSpecialExistsFn(special) == 0) {
          continue;
        }
        u32 *src = (u32 *)(cc + (i * 0x14 + idx) * 0x40 + 0x188);
        for (i32 n = 0; n < 16; n++) {
          ((u32 *)bm)[n] = src[n];
        }
        NuMtxCopyInline(id16, g_unk00969630);
        id16[12] = ((f32 *)(cc + 0xdd4))[k];
        id16[13] = ((f32 *)(cc + 0xe00))[k];
        id16[14] = ((f32 *)(cc + 0xe2c))[k];
        id16[15] = 1.0f;
        CustomiserMtxMulUnk(tmp, bm, id16);
        NuMtxCopyInline(bm, tmp);
        if (k == sel) {
          SetLevelLights(world->lights, pulse);
        }
        NuSpecialDrawAt(special, bm);
        if (k == sel) {
          SetLevelLights(world->lights, 1.0f);
        }
      }

      if (((i32 *)(cc + 0x58))[3] > 0) {
        u8 *entry = ((u8 **)(cc + 0x2c))[3] +
                    *(u16 *)(g_unk009c59d0 + i * 0x3c + 6) * 0x2c;
        u8 *itemType = NULL;
        u8 *dp;
        if (entry != NULL) {
          i16 ix = PlayerItemType_FindIXFromName(*(char **)entry);
          itemType = (u8 *)PlayerItemType_FindFromIx(ix);
        }
        if (itemType != NULL) {
          dp = itemType + 0x100;
        } else {
          dp = entry != NULL ? entry + 0x1c : NULL;
        }
        if (dp == NULL) {
          continue;
        }
        i32 idx = 1;
        if (itemType != NULL) {
          idx = *(i16 *)(itemType + 0x5c);
          if (idx == -1) {
            continue;
          }
        }
        if (model->tbl[idx] == 0) {
          continue;
        }
        if (sel == 3) {
          SetLevelLights(world->lights, pulse);
        }
        u32 *src = (u32 *)(cc + (i * 0x14 + idx) * 0x40 + 0x188);
        for (i32 n = 0; n < 16; n++) {
          ((u32 *)hm)[n] = src[n];
        }
        NuMtxCopyInline(hr, g_unk00969630);
        if (itemType != NULL) {
          FUN_006863f0(hr, itemType + 0x6c);
        }
        CustomiserMtxMulUnk(hr, hm, hr);
        if (itemType == NULL) {
          if (NuStrICmp(NuSpecialGetName(dp), "MachineGun") == 0) {
            NuMtxPreRotateX(hr, -5000);
          }
          if (NuStrICmp(NuSpecialGetName(dp), "batarang") == 0) {
            FUN_00686340(hr, g_unk00963644);
            NuMtxPreRotateY(hr, g_unk00963640);
            FUN_00686340(hr, g_unk00acafa4);
            if (!(g_unk00acafc0 & 1)) {
              g_unk00acafc0 |= 1;
              g_unk00acafb0[0] = 0.01f;
              g_unk00acafb0[1] = -0.01f;
              g_unk00acafb0[2] = 0.005f;
              g_unk00acafb0[3] = 1.0f;
            }
            NuMtxCopyInline(hi, g_unk00969630);
            VuMtxSetTranslation(hi, g_unk00acafb0);
            CustomiserMtxMulUnk(ht, hr, hi);
            NuMtxCopyInline(hr, ht);
          }
        }
        NuSpecialDrawAt(dp, hr);
        if (sel == 3) {
          SetLevelLights(world->lights, 1.0f);
        }
      }
    }
    SetLevelLights(world->lights, 1.0f);
  }
}

// The customiser settings object at 0xacad30, as this function sees it.
struct Cls00674420 {
  void Fn();
};
struct Cls00674610 {
  void Fn(i32 a);
};
struct Obj00614400 {
  char pad0[0xc0];
  i32 fc0[2]; // 0xc0
  i32 fc8[2]; // 0xc8
};
struct Player00614400 {
  char pad0[0x1fc];
  u32 pad1fc : 7;
  u32 active : 1;
};
void FUN_006125f0(i32 list, void *buf, u32 buf_end, i32 mode);

static __forceinline i32 Unk_PlayerActive00614400(i32 i) {
  Player00614400 **players = (Player00614400 **)Player;
  return players[i] != NULL && players[i]->active;
}

static __forceinline i32 Unk_PlayersPressed00614400(i32 first, i32 second) {
  if (Unk_PlayerActive00614400(0) && Unk_PlayerActive00614400(1) &&
      first == 1 && second == 1) {
    return 1;
  }
  if (!(Unk_PlayerActive00614400(0) && Unk_PlayerActive00614400(1)) &&
      (first || second)) {
    return 1;
  }
  return 0;
}

// STUB: LEGOBATMAN 0x00614400
void FUN_00614400(f32 *timer) {
  Obj00614400 *obj = (Obj00614400 *)&g_obj00acad30;
  if (*timer > 0.5f) {
    ((Cls00674420 *)obj)->Fn();
  }
  if (Unk_PlayersPressed00614400(obj->fc0[0], obj->fc0[1])) {
    Customiser::MenuSaveAndExit();
  }
  if (Unk_PlayersPressed00614400(obj->fc8[0], obj->fc8[1])) {
    if (obj->fc8[0] != 0 && Customiser_GetSlotState_00610300(0) != 2) {
      obj->fc8[0] = 0;
      ((Cls00674610 *)obj)->Fn(0);
    }
    if (obj->fc8[1] != 0 && Customiser_GetSlotState_00610300(1) != 2) {
      obj->fc8[1] = 0;
      ((Cls00674610 *)obj)->Fn(1);
    }
    if (Customiser_GetSlotState_00610300(0) == 2 ||
        Customiser_GetSlotState_00610300(1) == 2) {
      CustomiserFlushMaterials(0);
      g_unk00acaf88 = g_unk00acaf84;
      FUN_006125f0(0, &g_unk00acaf88, g_unk00acaf8c, 3);
      g_unk00acaf90 = 1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00614590
void FUN_00614590() {
  void FUN_006125f0(i32 a, void *b, u32 c, i32 d);
  if (g_unk00acaf90 == 1) {
    g_unk00acaf90 = 2;
    FUN_006125f0(0, &g_unk00acaf88, g_unk00acaf8c, 1);
    g_unk00acaf90 = 3;
  }
}

// FUNCTION: LEGOBATMAN 0x006145d0
void Customiser_CopyNames_006145d0(void) {
  if (g_unk00acad34 != NULL) {
    for (i32 i = 0; i < 2; i++) {
      for (i32 k = 0; k < 11; k++) {
        ((u16 *)Unk_0060ff90(i, 0))[k] =
            *(u16 *)((u8 *)g_unk00acad34 + 0xda4 + i * 0x18 + k * 2);
      }
      g_unk009c59d0[i * 0x3c + 0x3a] = 1;
    }
  }
  Customiser_UpperNames_00612d50();
}

extern f32 g_unk00acad68[];
void FUN_006125f0(i32 a, void *b, u32 c, i32 d);
void ResetAnimPacket(struct ANIMPACKET_s *packet, i32 animation);
void SetAnimTimeRandom(void *model, void *packet);

struct Chars00614650 {
  char pad0[0x84];
  i16 ids[2];
  char anim[2][0x48];
  char pad118[0xb88 - 0x118];
  u8 flag_b88[2];
  u8 padb8a[2];
  f32 f_b8c[2];
};

static __forceinline void Reset00614650(void) {
  Chars00614650 *c = (Chars00614650 *)g_unk00acad34;
  if (c != NULL) {
    for (i32 i = 0; i < 2; i++) {
      g_unk00acad68[i] = 0.0f;
      ResetAnimPacket(c->anim[i], -1);
      void *m = APICharacterLoaded(((Chars00614650 *)g_unk00acad34)->ids[i]);
      if (m) {
        SetAnimTimeRandom(m, c->anim[i]);
      }
      c->f_b8c[i] = 0.0f;
      c->flag_b88[i] = 2;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00614650
void FUN_00614650(CustomiserOwnerView *o) {
  if (g_unk00acaf90 == 1) {
    g_unk00acaf90 = 2;
    FUN_006125f0(0, &g_unk00acaf88, g_unk00acaf8c, 1);
    g_unk00acaf90 = 3;
  }
  if (g_unk00acad34 != NULL && g_unk009c5874 == 0 && g_unk00963508 > -1 &&
      o != NULL && o->table != NULL && o->table[g_unk00963508] != 0) {
    Reset00614650();
  }
}

// FUNCTION: LEGOBATMAN 0x00614750
void Unk_00614750(void) {}
