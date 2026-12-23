// batman/worldmap_unk.cpp: WorldMap (Mac WorldMap::*); file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00518430
static f32 NuVecMagInline(f32 *v);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00518250
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00518270
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00518330
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00518350
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00518380
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x005183b0
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x005183e0
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x00518410
static void NuVec4NormInline(f32 *out, f32 *v);

struct WORLDINFO_s;

struct nugscn_s;

// Raw view of numtl_s: only the field WorldMap resets.
struct WMMTL_s {
  u8 pad00[0x74];
  u16 u74; // 0x74
};

void NuMtlUpdate(WMMTL_s *mtl);
void NuGScnRemove(nugscn_s *scene);

// Mac: class VuVec (16-byte aligned).
struct __declspec(align(16)) VuVec {
  f32 x, y, z, w;
  VuVec() {}
  VuVec &operator=(const VuVec &v) {
    NuVec4Copy(&x, (f32 *)&v);
    return *this;
  }
  VuVec operator+(const VuVec &v) const {
    VuVec r;
    NuVecAddInline(&r.x, (f32 *)this, (f32 *)&v);
    return r;
  }
  VuVec operator-(const VuVec &v) const {
    VuVec r;
    NuVecSubInline(&r.x, (f32 *)this, (f32 *)&v);
    return r;
  }
  VuVec operator*(f32 s) const {
    VuVec r;
    NuVecScaleInline(&r.x, (f32 *)this, s);
    return r;
  }
  VuVec &operator+=(const VuVec &v) {
    NuVecAddInline(&x, (f32 *)&v, &x);
    return *this;
  }
  f32 Length() const { return NuVecMagInline((f32 *)this); }
  VuVec DividedBy(f32 s) const;
  VuVec &operator-=(const VuVec &v);
};

// Mac WorldMapLocation, see src/batman/unk_00679840.cpp.
struct WMLOCATION_s {
  VuVec pos; // 0x00
  u8 pad10[0x20 - 0x10];
  void *area; // 0x20
  u8 pad24[0x30 - 0x24];
  i32 open;     // 0x30
  i32 complete; // 0x34
  u8 pad38[0x50 - 0x38];
};

// 0x14 bytes each; only the location pointer is evidenced.
struct WMBEACON_s {
  WMLOCATION_s *location; // 0x00
  f32 f4;                 // 0x04, ring position
  f32 f8;                 // 0x08
  f32 fc;                 // 0x0c
  i32 i10;                // 0x10
};

// Raw views for UpdatePlayerCharacterIcons.
struct WMCHARMODEL_s {
  u8 pad00[0xc];
  char *file; // 0x0c
  u8 pad10[0x16 - 0x10];
  i16 icon; // 0x16
};

struct WMPLAYER_s {
  u8 pad00[0x54];
  WMCHARMODEL_s *p54; // 0x54
};

struct WMCDATA_s {
  u8 pad00[0x16];
  i16 icon; // 0x16
  u8 pad18[0x48 - 0x18];
};

// GLOBAL: LEGOBATMAN 0x00ab3960
extern WMPLAYER_s *g_unk00ab3960[2];
// GLOBAL: LEGOBATMAN 0x0096067c
extern i32 PlayerID[2];
// GLOBAL: LEGOBATMAN 0x00acb81c
extern WMCDATA_s *CDataList;
// GLOBAL: LEGOBATMAN 0x009c5870
extern i32 g_unk009c5870;
// GLOBAL: LEGOBATMAN 0x00acb6c8
extern i16 *g_unk00acb6c8;
// GLOBAL: LEGOBATMAN 0x00945e54
extern char *g_unk00945e54[]; // per-episode cutscene names

i32 GetMenuID();
i32 MenuHasParentWithId(i32 id);
void Hub_SetLevelSelectedCutscene(char *name);

class WorldMapBase {
public:
  void InitializePerm(char *name, variptr_u *buf, variptr_u *end);
  void InitializeLevel(WORLDINFO_s *world);
  void DumpLevel(WORLDINFO_s *world);
  void SetAreaOpenComplete(i32 area, i32 open, i32 complete);
  void Update(f32 dt);
};

struct numtl_s;
class DynamicMaterialManager {
public:
  void *GetMaterial(char const *a, char const *b, int c);
  static i32 IsDynamicMaterial(numtl_s *mtl);
};

// GLOBAL: LEGOBATMAN 0x00ad2af8
extern DynamicMaterialManager g_dynamicMaterialManager;

i32 NuSpecialExistsFn(nuhspecial_s *sp);
extern "C" WMMTL_s *NuSpecialGetMtl(nuhspecial_s *special, int index);
extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);

class HiresTextureManager {
public:
  i32 GetTexture_Internal(char *name, WORLDINFO_s *world);

  // GLOBAL: LEGOBATMAN 0x00ad2d78
  static HiresTextureManager m_oSingleton;
};

struct numtl_s;
union variptr_u;
struct nuvec_s;

// Slot order from the PC vtable at 0x0085d75c (src/batman/unk_004f6ca0.cpp).
class InteractiveDisplay {
public:
  virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end); // 0
  virtual void InitializeLevel(WORLDINFO_s *world);                        // 1
  virtual void ActivateLevel(WORLDINFO_s *world);                          // 2
  virtual void DumpLevel(WORLDINFO_s *world);                              // 3
  virtual i32 GetDoesLevelLoadRender() const;                              // 4
  virtual const char *GetClassNameA() const;                               // 5
  virtual i32 GetUsesStrobePattern() const;                                // 6
  virtual i32 GetUsesWhiteNoise() const;                                   // 7
  virtual i32 GetUsesInterlacePattern() const;                             // 8
  virtual i32 GetUsesOverlayTexture() const;                               // 9
  virtual void Update(f32 dt);                                             // 10
  virtual void Render();                                                   // 11
  virtual i32 ShouldUpdate() const;                                        // 12
  virtual i32 IsVisible() const;                                           // 13
  virtual i32 RenderWhenPaused() const;                                    // 14
  virtual i32 IsCameraTarget() const;                                      // 15
  virtual i32 IsInteractiveMode() const;                                   // 16

  static void *GetFirstSpecialMaterial(nugscn_s *scene, char *name);
  void RenderStrobePattern();
  void RenderInterlacePattern();
  void RenderOverlay();
  void RenderBackground(u8 r, u8 g, u8 b, numtl_s *mtl);
};

struct WMSquareMtl;
struct VuVec;

class WorldMap : public InteractiveDisplay {
public:
  virtual f32 Slot17(); // 17, called by RenderFadeLayer for the quad width
  virtual void Slot18();
  virtual void Slot19();
  virtual void Slot20();
  virtual void Slot21();
  virtual void Slot22();
  virtual void Slot23();
  virtual f32 Slot24(); // 24, radius of the ring around the pointer
  char *GetPointerSpecialName(WORLDINFO_s *world, int pointer) const;
  void InitializePerm(char *name, variptr_u *buf, variptr_u *end);
  void InitializeLevel(WORLDINFO_s *world);
  void ActivateLevel(WORLDINFO_s *world);
  void Update(f32 dt);
  void DumpLevel(WORLDINFO_s *world);
  void RenderLocations();
  void RenderFadeLayer();
  void RenderSelectedLocationInfo();
  void RenderPointer();
  void Render();
  void UpdateOverallMode();
  i32 IsBeaconVisible(int index) const;
  void ToggleInteractive(int on, int instant); // WorldMapBase
  WMLOCATION_s *GetLocation(const void *area);
  f32 GetPointerRadius() const { return pointer_radius; }
  const VuVec &GetPointerPos() const { return pointer_pos; }
  void FUN_005c40b0(void *out, WMLOCATION_s *loc);
  void RenderRectangle(VuVec *pos, f32 w, f32 h, u32 *color, WMSquareMtl *mtl,
                       f32 depth);
  void RenderTrueHeroInfo(f32 dt);
  void FUN_005c5070(void *c, f32 r, f32 w, i32 segs, WMMTL_s *mtl, u32 colour);
  void RenderSolidCircle(void *v, f32 r, i32 segs, WMMTL_s *mtl, u32 colour);
  void FUN_005c5660(void *v, i32 a, i32 b, f32 w, f32 one, WMMTL_s *mtl,
                    u32 colour, i32 z0, i32 z1, i32 z2, i32 z3);
  void FUN_0067abf0(f32 a, f32 b);
  void FUN_005c7400(const VuVec *a, const VuVec *b, f32 w);
  void FUN_004016a9(VuVec *v, i32 n, f32 s);
  void FUN_004019d8(VuVec *v, i32 a, i32 b, f32 s);
  void FUN_004027f7(VuVec *v, i32 flag, f32 s);
  i32 RenderText(char *text, void *v, f32 s, i32 a, i32 b, i32 c, i32 d, i32 e,
                 i32 f, i32 g);
  void RenderSquare(const VuVec &pos, f32 size, u32 *color, WMMTL_s *mtl,
                    f32 depth);
  u32 FUN_00401776(u32 a);
  u32 FUN_004028bf(u32 a);

  u8 pad004[0x10 - 4];
  char level_name[0x40]; // 0x010, WorldMapBase
  u8 pad050[0x22c - 0x50];
  f32 depth; // 0x22c, InteractiveDisplay render depth
  u8 pad230[0x2cc - 0x230];
  WMSquareMtl *mtl2cc; // 0x2cc
  u8 pad2d0[0x338 - 0x2d0];
  f32 f338; // 0x338
  u8 pad33c[0x344 - 0x33c];
  i32 episode_id; // 0x344, WorldMapBase
  i32 mode;       // 0x348, WorldMapBase
  u8 pad34c[0x360 - 0x34c];
  i32 current_location; // 0x360, WorldMapBase
  u8 pad364[0x370 - 0x364];
  WMLOCATION_s locations[0x10]; // 0x370, 0x50 each (count unproven)
  i32 location_count;           // 0x870
  u8 pad874[0x888 - 0x874];
  f32 pointer_radius; // 0x888
  u8 pad88c[0x930 - 0x88c];
  VuVec pointer_pos; // 0x930
  u8 pad940[0x954 - 0x940];
  void *area954;      // 0x954
  nugscn_s *scene958; // 0x958
  u8 pad95c[0x968 - 0x95c];
  i32 tick968[3];  // 0x968
  WMMTL_s *mtl974; // 0x974
  u8 pad978[0x980 - 0x978];
  WMBEACON_s *beacons;  // 0x980
  f32 f984;             // 0x984
  f32 f988;             // 0x988
  f32 location_depth;   // 0x98c
  i32 i990;             // 0x990
  WMMTL_s *mtl994;      // 0x994, circle_a
  WMMTL_s *mtl998;      // 0x998
  WMMTL_s *mtl99c;      // 0x99c
  WMMTL_s *mtl9a0;      // 0x9a0
  WMMTL_s *mtl9a4;      // 0x9a4
  f32 f9a8;             // 0x9a8
  f32 f9ac;             // 0x9ac
  WMLOCATION_s *loc9b0; // 0x9b0
  i32 i9b4;             // 0x9b4
  f32 f9b8;             // 0x9b8
  char *obj9bc;         // 0x9bc
  nugscn_s *scene;      // 0x9c0
  void *icons[8];       // 0x9c4
};

// GLOBAL: LEGOBATMAN 0x009cf69c
extern char g_unk009cf69c[]; // shared name buffer

// FUNCTION: LEGOBATMAN 0x00518470
VuVec VuVec::DividedBy(f32 s) const {
  VuVec r;
  f32 inv = 1.0f / s;
  r.x = x * inv;
  r.y = y * inv;
  r.z = z * inv;
  return r;
}

// FUNCTION: LEGOBATMAN 0x005184c0
VuVec &VuVec::operator-=(const VuVec &v) {
  x -= v.x;
  y -= v.y;
  z -= v.z;
  return *this;
}

struct ThisRet_00518560 {
  ThisRet_00518560 *Self();
};

struct Field20_00518530 {
  char pad0[0x20];
  int field20;
  bool Has20();
};

struct Depth_00518500 {
  char pad0[0x22c];
  f32 depth;
  void StepDepth();
};

struct Unk_005184f0_s {
  u8 unk_00[0x2cc];
  i32 value; // 0x2cc
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x005184f0
i32 Unk_005184f0_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00518500
void Depth_00518500::StepDepth() { depth = (f32)(depth - (f64)0.05f); }

struct Unk_00518520_s {
  u8 unk_00[0x338];
  f32 value; // 0x338
  void Clear();
};

// FUNCTION: LEGOBATMAN 0x00518520
void Unk_00518520_s::Clear() { value = 0.0f; }

// FUNCTION: LEGOBATMAN 0x00518530
bool Field20_00518530::Has20() { return field20 != 0; }

struct Unk_00518540_s {
  u8 unk_00[0x30];
  i32 value; // 0x30
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00518540
i32 Unk_00518540_s::Get() { return value; }

struct Unk_00518550_s {
  u8 unk_00[0x34];
  i32 value; // 0x34
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00518550
i32 Unk_00518550_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00518560
ThisRet_00518560 *ThisRet_00518560::Self() { return this; }

struct Field870_005185b0 {
  char pad0[0x870];
  int field870;
  int Get870();
};

struct Unk_00518570_s {
  u8 unk_00[0x20];
  i32 value; // 0x20
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00518570
i32 Unk_00518570_s::Get() { return value; }

struct Unk_00518580_s {
  u8 unk_00[0x930];
  i32 value; // 0x930
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x00518580
i32 *Unk_00518580_s::Get() { return &value; }

struct Unk_00518590_s {
  struct Item {
    u8 unk_00[0x50];
  };
  u8 unk_00[0x370];
  Item items[1]; // 0x370
  Item *Get(i32 index);
};

// FUNCTION: LEGOBATMAN 0x00518590
Unk_00518590_s::Item *Unk_00518590_s::Get(i32 index) { return &items[index]; }

// FUNCTION: LEGOBATMAN 0x005185b0
int Field870_005185b0::Get870() { return field870; }

extern VuVec g_unk00945ec0;

struct Color_00518630 {
  char pad0[0x890];
  f32 r;
  f32 g;
  f32 b;
  u32 Pack(u32 a);
};

struct Unk_005185c0_s {
  u8 unk_00[0x360];
  i32 value; // 0x360
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x005185c0
i32 Unk_005185c0_s::Get() { return value; }

static __forceinline u32 Unk_Pack(i32 r, i32 g, i32 b, i32 a) {
  return ((((a & 0xff) << 8 | (b & 0xff)) << 8 | (g & 0xff)) << 8) | (r & 0xff);
}

// FUNCTION: LEGOBATMAN 0x005185d0
u32 __stdcall Unk_005185d0(f32 r, f32 g, f32 b, u8 a) {
  return Unk_Pack((i32)(r * 255.0), (i32)(g * 255.0), (i32)(b * 255.0), a);
}

// FUNCTION: LEGOBATMAN 0x00518630
u32 Color_00518630::Pack(u32 a) {
  struct C3 {
    f32 r, g, b;
  } c = *(C3 *)&r;
  u8 ab = (u8)(i64)(c.b * 255.0);
  u16 t = (u16)(ab | ((u8)a << 8));
  return ((((u32)t << 8 | ((u32)(i64)(c.g * 255.0) & 0xff)) << 8) |
          ((u32)(i64)(c.r * 255.0) & 0xff));
}

struct Color_005186c0 {
  char pad0[0x89c];
  f32 r;
  f32 g;
  f32 b;
  u32 Pack(u32 a);
};

// FUNCTION: LEGOBATMAN 0x005186c0
u32 Color_005186c0::Pack(u32 a) {
  struct C3 {
    f32 r, g, b;
  } c = *(C3 *)&r;
  u8 ab = (u8)(i64)(c.b * 255.0);
  u16 t = (u16)(ab | ((u8)a << 8));
  return ((((u32)t << 8 | ((u32)(i64)(c.g * 255.0) & 0xff)) << 8) |
          ((u32)(i64)(c.r * 255.0) & 0xff));
}

extern f32 FRAMETIME;

struct Unk_00518750_s {
  i32 value; // 0x0
  f32 f4;    // 0x4
  f32 f8;    // 0x8
  f32 fc;    // 0xc
  i32 f10;   // 0x10
  void FUN_00518750(i32 unused);
};

// FUNCTION: LEGOBATMAN 0x00518750
void Unk_00518750_s::FUN_00518750(i32 unused) {
  f32 rest = (f32)(1.0 - f4 * (1.0 - (f64)0.15f));
  f4 += rest * FRAMETIME;
  f8 += FRAMETIME;
  if (f4 > 1.0f) {
    f4 = 0.0f;
    if (f10 < 2) {
      f32 t = f10 == 1 ? f8 : fc;
      f10++;
      fc = t;
    }
    f8 = 0.0f;
  }
}

f32 SeekValF(f32 current, f32 target, f32 rate);
void GameAudio_PlaySfx(i32 sfx, void *position, i32 flags, i32 volume);
i32 GetMenuID();

struct Unk_005187e0_s {
  i32 value; // 0x0
  f32 scale; // 0x4
  f32 f8;    // 0x8
  f32 fc;    // 0xc
  i32 f10;   // 0x10
  void Init(i32 v, f32 s);
};

// FUNCTION: LEGOBATMAN 0x005187e0
void Unk_005187e0_s::Init(i32 v, f32 s) {
  f8 = fc = 0.0f;
  f10 = 0;
  value = v;
  scale = s;
}

struct Unk_00518810_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00518810
i32 Unk_00518810_s::Get() { return value; }

struct Unk_00518820_s {
  u8 unk_00[0x4];
  f32 value; // 0x4
  f32 Scale(f32 scale);
};

// FUNCTION: LEGOBATMAN 0x00518820
f32 Unk_00518820_s::Scale(f32 scale) {
  scale *= value;
  return scale;
}

struct Unk_00518840_s {
  u8 unk_00[0x4];
  f32 value; // 0x4
  f32 Get();
};

// FUNCTION: LEGOBATMAN 0x00518840
f32 Unk_00518840_s::Get() { return value; }

struct Unk_00518850_s {
  u8 unk_00[0x8];
  f32 f8; // 0x8
  f32 fc; // 0xc
  f32 Ratio();
};

// FUNCTION: LEGOBATMAN 0x00518850
f32 Unk_00518850_s::Ratio() {
  f32 r = fc > 0.0f ? f8 / fc : 0.0f;
  return r;
}

// FUNCTION: LEGOBATMAN 0x00519f60
void WorldMap::RenderTrueHeroInfo(f32 dt) {
  VuVec pos;
  f32 target;
  void *area = area954;
  WMLOCATION_s *loc = GetLocation(area);
  if ((i32)loc != i9b4) {
    if (loc != 0) {
      FUN_005c40b0(&pos, loc);
      GameAudio_PlaySfx(0xbf, &pos, 0, 0);
    } else if (loc9b0 != 0) {
      FUN_005c40b0(&pos, loc9b0);
      GameAudio_PlaySfx(0xc0, &pos, 0, 0);
    }
    i9b4 = (i32)loc;
  }
  loc9b0 = loc != 0 ? loc : loc9b0;
  if (loc != 0 && GetMenuID() != 0x13) {
    target = 1.0f;
  } else {
    target = 0.0f;
  }
  f9ac = SeekValF(f9ac, target, (f32)(dt * 500.0));
  if (loc != 0) {
    target = 0.3f;
  } else {
    target = 1.0f;
  }
  f9b8 = SeekValF(f9b8, target, (f32)(dt * 250.0));
}

// FUNCTION: LEGOBATMAN 0x0051a0e0
VuVec FUN_0051a0e0(const VuVec &v, f32 s) {
  VuVec r = g_unk00945ec0;
  f32 q = v.y / v.x;
  f32 t = 1.0f + q * q * s * s;
  f32 u = t / (s * s);
  f32 w = 1.0f / u;
  r.x = NuFsqrt(w);
  if (v.x < 0.0f) {
    r.x = (f32)(r.x * -1.0);
  }
  r.y = r.x * q;
  return r;
}

struct WMSquareMtl {
  char pad0[0x54];
  f32 r, g, b;
};

struct WMSquare {
  char pad0[0x22c];
  f32 depth;
  char pad230[0x9d4 - 0x230];
  WMSquareMtl *mtl9d4;
  WMSquareMtl *mtl9d8;
  WMSquareMtl *mtl9dc;
  WMSquareMtl *mtl9e0;
  void RenderSquare(const VuVec &pos, f32 size, u32 *color, WMSquareMtl *mtl,
                    f32 depth);
  void FUN_0051ad50(const VuVec &pos, i32 alt, f32 alpha);
  void FUN_0051ab80(const VuVec &pos, i32 a, i32 b, f32 alpha);
};

extern const f64 g_unk00851438;
extern f32 g_unk00945f28;

// Raw view of WorldMap for the pointer-frame grid.
struct WMGrid {
  char pad0[0x22c];
  f32 depth;
  char pad230[0x9c4 - 0x230];
  WMSquareMtl *mtl9c4;
  WMSquareMtl *mtl9c8;
  WMSquareMtl *mtl9cc;
  WMSquareMtl *mtl9d0;
  void FUN_005c47e0(f32 *a, f32 *b, u32 colour, void *mtl, f32 depth, i32 z);
  void RenderSquare(f32 *pos, f32 size, u32 *color, WMSquareMtl *mtl,
                    f32 depth);
  void FUN_0051a1e0(const f32 *pos, i32 count, f32 alpha);
};

// GLOBAL: LEGOBATMAN 0x0085caec
extern const f32 g_unk0085caec;
// GLOBAL: LEGOBATMAN 0x0085f90c
extern const f32 g_unk0085f90c;
// GLOBAL: LEGOBATMAN 0x00945e70
extern f32 g_unk00945e70[3];
// GLOBAL: LEGOBATMAN 0x00945e80
extern f32 g_unk00945e80[3];
// GLOBAL: LEGOBATMAN 0x00945f2c
extern f32 g_unk00945f2c;
// GLOBAL: LEGOBATMAN 0x00945f30
extern f32 g_unk00945f30;

typedef f32(__thiscall *WMGridVFn)(void *self);

// 2x5 grid of small squares along the pointer frame; count lit squares use the
// bright material.
// STUB: LEGOBATMAN 0x0051a1e0
void WMGrid::FUN_0051a1e0(const f32 *pos, i32 count, f32 alpha) {
  static f32 s = g_unk0085f90c;
  const f32 *R = g_unk00945e70;
  const f32 *U = g_unk00945e80;
  u8 a0 = (u8)(alpha * g_unk00851438);
  f32 inv =
      (f32)(g_unk00945f28 / (f64)(*(WMGridVFn *)(*(char **)this + 0x44))(this));
  f32 step = (f32)((s - inv) / 5.0);
  f32 hw = (f32)(g_unk00945f30 * 0.5);
  f32 h[3];
  f32 v1[3];
  f32 w[3];
  f32 base[3];
  f32 b0[3];
  f32 c1;
  i32 i;
  i32 j;
  h[0] = (f32)(U[0] * 0.5);
  h[1] = (f32)(U[1] * 0.5);
  h[2] = (f32)(U[2] * 0.5);
  v1[0] = h[0] * g_unk00945f30;
  v1[1] = h[1] * g_unk00945f30;
  v1[2] = h[2] * g_unk00945f30;
  c1 = (f32)(s * 0.5 - inv);
  w[0] = c1 * R[0];
  w[1] = c1 * R[1];
  w[2] = c1 * R[2];
  base[0] = pos[0] - w[0];
  base[1] = pos[1] - w[1];
  base[2] = pos[2] - w[2];
  b0[0] = base[0] - v1[0];
  b0[1] = base[1] - v1[1];
  b0[2] = base[2] - v1[2];
  for (i = 0; i < 2; ++i) {
    f64 row = i * (f64)hw;
    for (j = 0; j < 5; ++j) {
      __declspec(align(16)) f32 va[4];
      __declspec(align(16)) f32 vb[4];
      f32 d = (f32)(row - g_unk00945f2c);
      f32 e = j * step - g_unk00945f2c;
      f32 f = hw - (g_unk00945f2c + g_unk00945f2c);
      f32 g = step - (g_unk00945f2c + g_unk00945f2c);
      f32 q0 = (e * R[0] + b0[0]) + d * U[0];
      f32 q1 = (e * R[1] + b0[1]) + d * U[1];
      WMSquareMtl *mtl;
      u8 alp;
      u8 r = 0xff;
      u8 gr = 0xff;
      u8 b = 0xff;
      va[0] = q0;
      va[1] = q1;
      va[2] = 0.0f;
      va[3] = 0.0f;
      vb[0] = (g * R[0] + q0) + f * U[0];
      vb[1] = (g * R[1] + q1) + f * U[1];
      vb[2] = 1.0f;
      vb[3] = 1.0f;
      if (count > 0) {
        mtl = mtl9d0;
        alp = a0;
      } else {
        mtl = mtl9cc;
        alp = (u8)(a0 * (f64)0.4f);
      }
      if (mtl != 0 &&
          !DynamicMaterialManager::IsDynamicMaterial((numtl_s *)mtl)) {
        r = (u8)(mtl->r * 255.0);
        gr = (u8)(mtl->g * 255.0);
        b = (u8)(mtl->b * 255.0);
      }
      FUN_005c47e0(va, vb, (((alp << 8 | b) << 8 | gr) << 8) | r, mtl, depth,
                   0);
      count -= 1;
    }
  }
  {
    __declspec(align(16)) f32 v100[4];
    f32 v2[3];
    f32 t[3];
    f32 k1 = inv + (g_unk00945f2c + g_unk00945f2c);
    f32 k2 = g_unk00945f28 - (g_unk00945f2c + g_unk00945f2c);
    f32 D = g_unk00945f30 - g_unk00945f28;
    f32 s80[3];
    f32 s50[3];
    WMSquareMtl *mtl;
    u32 color;
    u8 r = 0xff;
    u8 gr = 0xff;
    u8 b = 0xff;
    h[0] = (f32)(U[0] * 0.5);
    h[1] = (f32)(U[1] * 0.5);
    h[2] = (f32)(U[2] * 0.5);
    v2[0] = h[0] * D;
    v2[1] = h[1] * D;
    v2[2] = h[2] * D;
    t[0] = (b0[0] - k1 * R[0]) + v2[0];
    t[1] = (b0[1] - k1 * R[1]) + v2[1];
    t[2] = (b0[2] - k1 * R[2]) + v2[2];
    s80[0] = R[0] * inv + t[0];
    s80[1] = R[1] * inv + t[1];
    s80[2] = R[2] * inv + t[2];
    s50[0] = s80[0] + U[0] * k2;
    s50[1] = s80[1] + U[1] * k2;
    s50[2] = s80[2] + U[2] * k2;
    v100[0] = (f32)((t[0] + s50[0]) * 0.5);
    v100[1] = (f32)((t[1] + s50[1]) * 0.5);
    v100[2] = (f32)((t[2] + s50[2]) * 0.5);
    mtl = count >= 0 ? mtl9c8 : mtl9c4;
    if (mtl != 0 &&
        !DynamicMaterialManager::IsDynamicMaterial((numtl_s *)mtl)) {
      r = (u8)(mtl->r * 255.0);
      gr = (u8)(mtl->g * 255.0);
      b = (u8)(mtl->b * 255.0);
    }
    color = (((a0 << 8 | b) << 8 | gr) << 8) | r;
    RenderSquare(v100, g_unk00945f28, &color, mtl, depth);
  }
}

// The material's colour scaled by k, or r, g, b if it cannot be read.
static __forceinline u32 MtlColour(WMSquareMtl *mtl, u8 r, u8 g, u8 b, u8 a,
                                   f64 k) {
  i32 dyn = DynamicMaterialManager::IsDynamicMaterial((numtl_s *)mtl);
  if (mtl && !dyn) {
    r = (u8)(mtl->r * k);
    g = (u8)(mtl->g * k);
    b = (u8)(mtl->b * k);
  }
  return (((a << 8) | b) << 8 | g) << 8 | r;
}

// FUNCTION: LEGOBATMAN 0x0051ab80
void WMSquare::FUN_0051ab80(const VuVec &pos, i32 a, i32 b, f32 alpha) {
  u8 al = (u8)(alpha * g_unk00851438);
  i32 sel = (a != 0 || b != 0);
  VuVec p = pos;
  WMSquareMtl *mtl = sel ? mtl9d8 : mtl9d4;
  if (mtl != 0) {
    u32 color = MtlColour(mtl, 0xff, 0xff, 0xff, al, 255.0);
    RenderSquare(p, g_unk00945f28, &color, mtl, depth);
  }
}

// FUNCTION: LEGOBATMAN 0x0051ad50
void WMSquare::FUN_0051ad50(const VuVec &pos, i32 alt, f32 alpha) {
  u8 a = (u8)(alpha * g_unk00851438);
  VuVec p = pos;
  WMSquareMtl *mtl = alt ? mtl9e0 : mtl9dc;
  {
    u32 color = MtlColour(mtl, 0xff, 0xff, 0xff, a, 255.0);
    RenderSquare(p, g_unk00945f28, &color, mtl, depth);
  }
}

extern VuVec g_unk00945f10;

// FUNCTION: LEGOBATMAN 0x0051af00
void WorldMap::RenderFadeLayer() {
  VuVec pos;
  if (!(f9a8 < 0.001f)) {
    WMSquareMtl *mtl = mtl2cc;
    pos.x = (f32)(g_unk00945f10.x * 0.5);
    pos.y = (f32)(g_unk00945f10.y * 0.5);
    pos.z = (f32)(g_unk00945f10.z * 0.5);
    u8 al = (u8)(f9a8 * g_unk00851438);
    u32 color = MtlColour(mtl, 0, 0, 0, al, 0.0);
    WMSquareMtl *m2 = mtl2cc;
    f32 depth_ = depth;
    RenderRectangle(&pos, Slot17(), 1.0f, &color, m2, depth_);
  }
}

// FUNCTION: LEGOBATMAN 0x0051b2b0
void WorldMap::InitializeLevel(WORLDINFO_s *world) {
  ((WorldMapBase *)this)->InitializeLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    nuhspecial_s sp;
    mtl994 = 0;
    NuSpecialFind(scene958, &sp, "circle_a", 0);
    if (NuSpecialExistsFn(&sp))
      mtl994 = NuSpecialGetMtl(&sp, 0);
    if (mtl998 != 0) {
      mtl998->u74 = HiresTextureManager::m_oSingleton.GetTexture_Internal(
          "stuff/interactivedisplay/worldmap/map_locations/map_location_outer",
          world);
      NuMtlUpdate(mtl998);
    }
    if (mtl99c != 0) {
      mtl99c->u74 = HiresTextureManager::m_oSingleton.GetTexture_Internal(
          "stuff/interactivedisplay/worldmap/map_locations/map_location_inner",
          world);
      NuMtlUpdate(mtl99c);
    }
    if (mtl9a0 != 0) {
      mtl9a0->u74 = HiresTextureManager::m_oSingleton.GetTexture_Internal(
          "stuff/interactivedisplay/worldmap/map_icons/rescue_no", world);
      NuMtlUpdate(mtl9a0);
    }
    if (mtl9a4 != 0) {
      mtl9a4->u74 = HiresTextureManager::m_oSingleton.GetTexture_Internal(
          "stuff/interactivedisplay/worldmap/map_icons/rescue_yes", world);
      NuMtlUpdate(mtl9a4);
    }
    i32 plane = NuMtlSetCurrentRenderPlane(3);
    scene = NuGScnRead(
        &world->buf104, world->bufEnd108,
        "stuff\\interactivedisplay\\worldmap\\map_icons\\map_icons.gsc");
    NuMtlSetCurrentRenderPlane(plane);
    char *names[8] = {"minkit_OFF",   "minikit_ON",   "bar_OFF",
                      "bar_ON",       "truehero_OFF", "truehero_ON",
                      "redBrick_OFF", "redBrick_ON"};
    if (scene != 0) {
      for (i32 i = 0; i < 8; i++)
        icons[i] = GetFirstSpecialMaterial(scene, names[i]);
    }
    f9ac = 0.0f;
    loc9b0 = &locations[1];
    obj9bc = 0;
    f9b8 = 1.0f;
    f9a8 = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x0051b0e0
void WorldMap::InitializePerm(char *name, variptr_u *buf, variptr_u *end) {
  ((WorldMapBase *)this)->InitializePerm(name, buf, end);
  i32 count = location_count;
  beacons = (WMBEACON_s *)buf->void_ptr;
  buf->addr += count * sizeof(WMBEACON_s);
  for (i32 i = 0; i < count; i++) {
    f32 base = (f32)i / (f32)count;
    f32 pos = base + (NuRandFloat() - 0.5f) / (f32)count;
    WMBEACON_s *beacon = &beacons[i];
    beacon->location = &locations[i];
    beacon->i10 = 0;
    beacon->fc = 0.0f;
    beacon->f8 = 0.0f;
    beacon->f4 = pos;
  }
  f984 = 1.0f;
  f988 = 0.0f;
  location_depth = 0.0f;
  mtl994 = 0;
  mtl998 = (WMMTL_s *)g_dynamicMaterialManager.GetMaterial(
      "stuff/interactivedisplay/worldmap/map_locations/map_location_outer",
      level_name, 2);
  mtl99c = (WMMTL_s *)g_dynamicMaterialManager.GetMaterial(
      "stuff/interactivedisplay/worldmap/map_locations/map_location_inner",
      level_name, 2);
  mtl9a0 = (WMMTL_s *)g_dynamicMaterialManager.GetMaterial(
      "stuff/interactivedisplay/worldmap/map_icons/rescue_no", level_name, 3);
  mtl9a4 = (WMMTL_s *)g_dynamicMaterialManager.GetMaterial(
      "stuff/interactivedisplay/worldmap/map_icons/rescue_yes", level_name, 3);
  scene = 0;
  i9b4 = 0;
  f9ac = 0.0f;
  loc9b0 = &locations[1];
  f9b8 = 1.0f;
  f9a8 = 0.0f;
  obj9bc = 0;
}

// FUNCTION: LEGOBATMAN 0x00518880
void WorldMap::ActivateLevel(WORLDINFO_s *world) {
  if (NuStrICmp((char *)world, level_name) == 0)
    obj9bc = 0;
}

// FUNCTION: LEGOBATMAN 0x005188b0
void WorldMap::DumpLevel(WORLDINFO_s *world) {
  ((WorldMapBase *)this)->DumpLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    mode = 0;
    i990 = 0;
    if (mtl994 != 0)
      mtl994 = 0;
    if (mtl998 != 0) {
      mtl998->u74 = 0;
      NuMtlUpdate(mtl998);
    }
    if (mtl99c != 0) {
      mtl99c->u74 = 0;
      NuMtlUpdate(mtl99c);
    }
    if (mtl9a0 != 0) {
      mtl9a0->u74 = 0;
      NuMtlUpdate(mtl9a0);
    }
    if (mtl9a4 != 0) {
      mtl9a4->u74 = 0;
      NuMtlUpdate(mtl9a4);
    }
    if (scene != 0) {
      NuGScnRemove(scene);
      scene = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005189c0
void WorldMap::UpdateOverallMode() {
  if (g_unk009c5870 == 0 && GetMenuID() == 0x10 &&
      *g_unk00acb6c8 == episode_id) {
    if (!IsInteractiveMode()) {
      Hub_SetLevelSelectedCutscene(g_unk00945e54[episode_id]);
      ToggleInteractive(1, 0);
    }
    return;
  }
  if (MenuHasParentWithId(0x10) && *g_unk00acb6c8 == episode_id) {
    i990 = 1;
    mode = 2;
    return;
  }
  if (mode != 0)
    f338 = 0.0f;
  mode = 0;
  i990 = 0;
}

// FUNCTION: LEGOBATMAN 0x00518aa0
void UpdatePlayerCharacterIcons() {
  for (i32 i = 0; i < 2; i++) {
    if (g_unk00ab3960[i] && g_unk00ab3960[i]->p54 && PlayerID[i] >= 0 &&
        CDataList && NuStrIStr(g_unk00ab3960[i]->p54->file, "dummychar"))
      g_unk00ab3960[i]->p54->icon = CDataList[PlayerID[i]].icon;
  }
}

// FUNCTION: LEGOBATMAN 0x00518b20
i32 WorldMap::IsBeaconVisible(int index) const {
  WMLOCATION_s *const &loc = beacons[index].location;
  if (loc->area == 0)
    return 0;
  if (index == current_location)
    return 0;
  if (loc->open || loc->complete)
    return 1;
  return 0;
}

extern u8 g_unk00945f61;
extern u8 g_unk00945f62;
char *NuIToA(i32 value, char *buffer, i32 radix);

// STUB: LEGOBATMAN 0x00518b70
void WorldMap::RenderLocations() {
  for (i32 i = 0; i < location_count; i++) {
    WMBEACON_s *b = &beacons[i];
    WMLOCATION_s *loc = b->location;
    if (loc->area == 0 || i == current_location ||
        (loc->open == 0 && loc->complete == 0)) {
      continue;
    }
    WMMTL_s *m = mtl974;
    f32 inv = (f32)(1.0 - b->f4);
    volatile u8 s20 = (u8)(inv * 16.0);
    u8 g62 = g_unk00945f62;
    volatile u8 v14 = g62;
    volatile u8 v18 = g62;
    volatile u8 v1c = g62;
    volatile u8 s24 = (u8)(inv * 95.0);
    u8 r1, g1, b1;
    if (m != 0 && !DynamicMaterialManager::IsDynamicMaterial((numtl_s *)m)) {
      r1 = (u8)(((WMSquareMtl *)m)->r * (i32)v14);
      g1 = (u8)(((WMSquareMtl *)m)->g * (i32)s24);
      b1 = (u8)(((WMSquareMtl *)m)->b * (i32)v18);
    } else {
      r1 = v14;
      b1 = r1;
      g1 = s24;
    }
    u32 col1 = (((v1c << 8) | b1) << 8 | g1) << 8 | r1;

    u8 g61 = g_unk00945f61;
    volatile u8 w18 = g61;
    volatile u8 w14 = g61;
    volatile u8 w1c = g61;
    u8 r2, g2, b2;
    if (m != 0 && !DynamicMaterialManager::IsDynamicMaterial((numtl_s *)m)) {
      r2 = (u8)(((WMSquareMtl *)m)->r * (i32)w18);
      g2 = (u8)(((WMSquareMtl *)m)->g * (i32)s24);
      b2 = (u8)(((WMSquareMtl *)m)->b * (i32)w14);
    } else {
      r2 = w18;
      b2 = r2;
      g2 = s24;
    }
    u32 col2 = (((s20 << 8) | b2) << 8 | g2) << 8 | r2;

    FUN_005c5070(loc, (f32)(b->f4 * 0.35f), 0.005f, 0x40, mtl974, col2);
    FUN_005c5070(loc, (f32)(b->f4 * 0.35f - 0.005f), 0.005f, 0x40, mtl974,
                 col2);
    f32 d1 = (f32)(depth + 0.05f);
    depth = d1;
    volatile u8 hi;
    if (loc9b0 != 0 && loc9b0->area != loc->area) {
      hi = (u8)(f9b8 * 128.0);
    } else {
      hi = 0x80;
    }
    u32 haz = hi;
    u32 c3 = loc->complete != 0 ? FUN_004028bf(haz) : FUN_00401776(haz);
    RenderSquare(loc->pos, 0.06f, &c3, mtl998, d1);
    depth = (f32)(depth - 0.05f);

    f32 q = b->fc > 0.0f ? b->f8 / b->fc : 0.0f;
    f32 u = (f32)(1.0 - q);
    f32 sv = NuSinApprox((i32)((b->fc > 0.0f ? b->f8 / b->fc : 0.0f) * 360.0 *
                               182.0444444f * 3.0)) < 0.0f
                 ? 0.0f
                 : NuSinApprox((i32)((b->fc > 0.0f ? b->f8 / b->fc : 0.0f) *
                                     360.0 * 182.0444444f * 3.0));
    f32 v = sv * u;
    u32 c4;
    if (loc->complete == 0) {
      c4 = FUN_00401776((u32)(u8)(i32)(hi * v));
    } else {
      c4 = FUN_004028bf((u32)(u8)(i32)(hi * v));
    }
    RenderSquare(loc->pos, 0.09f, &c4, mtl99c, depth);

    f32 d2 = depth;
    depth = (f32)(depth + 0.05f);
    RenderSolidCircle(loc, (f32)(b->f4 * 0.35f), 0x40, mtl974, col1);
    char buf[16];
    NuIToA(((i32)((i8)((u8 *)loc->area)[0x8f])) + 1, buf, 10);
    depth = f988;
    f32 s = (f32)(v * 0.012f * u + 0.03f);
    RenderText(buf, loc, s, 0, 0xff, 0xff, 0xff, hi, 0, 0);
    depth = (f32)(d2 + 0.05f);
  }
  depth = (f32)(depth + 0.05f);
}

// FUNCTION: LEGOBATMAN 0x00519370
char *WorldMap::GetPointerSpecialName(WORLDINFO_s *world, int pointer) const {
  char *suffix = "A";
  if (pointer == 1)
    suffix = "B";
  else if (pointer == 2)
    suffix = "C";
  if (NuStrIStr((char *)world, "batcave_f") != 0)
    NuSPrintf(g_unk009cf69c, "villain_pointer_%s", suffix);
  else
    NuSPrintf(g_unk009cf69c, "hero_pointer_%s", suffix);
  return g_unk009cf69c;
}

f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
typedef f32(__thiscall *WMVFn)(WorldMap *self);

struct WMVec2 {
  f32 x, y;
};

// STUB: LEGOBATMAN 0x005193e0
void WorldMap::RenderPointer() {
  VuVec line[2];
  {
    f32 size = GetPointerRadius() + (Slot24() - GetPointerRadius()) * 1.3f;
    u32 color = MtlColour((WMSquareMtl *)mtl994, 0xff, 0xff, 0xff, 0x3c, 255.0);
    RenderSquare(GetPointerPos(), size * 2.0f, &color, mtl994, depth);
  }
  depth += 0.05f;
  FUN_0067abf0(1.0f, 1.0f);
  {
    VuVec placed[10];
    i32 count = location_count;
    f32 aspect = Slot17();
    i32 placed_count = 0;
    for (i32 i = 0; i < count; i++) {
      if (IsBeaconVisible(i)) {
        WMLOCATION_s *loc = beacons[i].location;
        VuVec dir;
        dir = loc->pos - GetPointerPos();
        dir.z = dir.w = 0.0f;
        NuVec4NormInline(&dir.x, &dir.x);
        line[0] = dir * (GetPointerRadius() + 0.0075f);
        line[0].x /= Slot17();
        f32 inner_len = line[0].Length();
        line[0] += GetPointerPos();
        line[1] = dir * (Slot24() - 0.0075f);
        line[1].x /= Slot17();
        f32 outer_len = line[1].Length();
        line[1] += GetPointerPos();
        if (outer_len > inner_len) {
          u32 color =
              MtlColour((WMSquareMtl *)mtl974, 0xff, 0xff, 0xff, 0x5a, 255.0);
          VuVec mid = (line[1] + line[0]) * 0.5f;
          f32 r = (Slot24() - GetPointerRadius()) * 0.5f - 0.0075f;
          for (i32 k = 0; k < placed_count; k++) {
            if ((mid - placed[k]).Length() < r * 2.0f) {
              depth += 0.05f;
              break;
            }
          }
          RenderSolidCircle(&mid, r, 16, mtl974, color);
          placed[placed_count] = mid;
          placed_count++;
        }
      }
    }
  }
  {
    u32 color = MtlColour((WMSquareMtl *)mtl974, 0xff, 0xff, 0xff, 0x20, 255.0);
    f32 r = Slot24() + 0.01f;
    f32 saved = depth;
    if (area954 != 0) {
      depth = location_depth;
    }
    line[0] = line[1] = GetPointerPos();
    line[0].y -= r;
    line[1].y = 0.0f;
    FUN_005c5660(line, 2, 1, 0.0025f, 1.0f, mtl974, color, 0, 0, 0, 0);
    line[0].y += r * 2.0f;
    line[1].y = 1.0f;
    FUN_005c5660(line, 2, 1, 0.0025f, 1.0f, mtl974, color, 0, 0, 0, 0);
    line[1] = line[0] = GetPointerPos();
    line[0].x -= r / Slot17();
    line[1].x = 0.0f;
    FUN_005c5660(line, 2, 1, 0.0025f, 1.0f, mtl974, color, 0, 0, 0, 0);
    line[0].x += r * 2.0f / Slot17();
    line[1].x = 1.0f;
    FUN_005c5660(line, 2, 1, 0.0025f, 1.0f, mtl974, color, 0, 0, 0, 0);
    if (area954 != 0) {
      depth = saved;
    }
  }
}

// GLOBAL: LEGOBATMAN 0x009c59cc
extern u8 *g_unk009c59cc;
// GLOBAL: LEGOBATMAN 0x00a957f8
extern char **g_unk00a957f8;
u32 FUN_004017ee(i32 r, i32 g, i32 b, i32 a, void *mtl, i32 z);
i32 SuperCounter_AreaStatus(i32 id, void *obj, i32 scale);

// STUB: LEGOBATMAN 0x0051b900
void WorldMap::RenderSelectedLocationInfo() {
  static f32 s_main = 0.7f;
  static f32 s_w = 0.15f;
  static f32 s_line = 0.004f;
  static f32 s_off = 0.045f;
  VuVec ref;
  VuVec p;
  VuVec d;
  VuVec q;
  VuVec r;
  VuVec c;
  VuVec tv;
  VuVec *pos = (VuVec *)((char *)this + 0x930);
  VuVec *ref0 = (VuVec *)((char *)this + 0x910);
  WMVFn *vt = *(WMVFn **)this;
  WMLOCATION_s *loc = loc9b0;
  u8 *area;
  f32 sc;
  f32 t_;
  f32 y;
  f32 len;
  f32 inv;
  u32 color;
  i32 flags;
  u8 *tab;

  f988 = depth;
  if (!(g_unk0085caec > f9ac) && loc != 0 && (area = (u8 *)loc->area) != 0 &&
      *(i16 *)(area + 0x78) >= 0) {
    ref = *ref0;
    t_ = 1.0f - pos->y;
    sc = t_ * t_ * 3.3f + 0.9f;
    y = pos->y;
    if (0.5f > ((f32 *)&loc->pos)[1])
      y = s_w * sc + y;
    else
      y = -s_w * sc + y;
    p = *pos;
    d.x = ref.x - p.x;
    d.y = ref.y - p.y;
    d.z = ref.z - p.z;
    NuVecNorm((nuvec_s *)&d, (nuvec_s *)&d);
    d.z = 1.0f;
    inv = 1.0f / Slot17();
    d.x = d.x * inv;
    len = vt[0x18](this);
    d.x = d.x * len;
    d.y = d.y * len;
    d.z = d.z * len;
    p.x = p.x + d.x;
    p.y = p.y + d.y;
    p.z = p.z + d.z;
    depth = (f32)(depth + (f64)0.05f);
    color = FUN_004017ee(0xff, 0xff, 0xff, (i32)(f9ac * 32.0), mtl974, 0);
    q.x = p.x - d.x * s_main;
    q.y = p.y - d.y * s_main;
    q.z = p.z - d.z * s_main;
    FUN_005c7400(&p, &q, s_line);
    depth = (f32)(depth - (f64)0.05f);
    RenderRectangle(&c, s_w, s_main, &color, (WMSquareMtl *)mtl974, depth);
    depth = (f32)(depth + 0.1);
    r.x = g_unk00945e70[0] * s_main + g_unk00945e80[0] * s_w;
    r.y = g_unk00945e70[1] * s_main + g_unk00945e80[1] * s_w;
    r.z = g_unk00945e70[2] * s_main + g_unk00945e80[2] * s_w;
    tv.x = r.x - d.x * s_line * 2.0f;
    tv.y = r.y - d.y * s_line * 2.0f;
    tv.z = r.z - d.z * s_line * 2.0f;
    tv.x = (f32)((f64)tv.x / (f64)Slot17());
    if (*(i32 *)((char *)loc + 0x34) != 0)
      color = FUN_004028bf((u32)(i32)(f9ac * 64.0));
    else
      color = FUN_00401776((u32)(i32)(f9ac * 64.0));
    FUN_005c5660(&tv, 4, 1, s_line, 1.0f, mtl974, color, 1, 1, 0, 0);
    depth = (f32)(depth + 0.1);
    static f32 s_icon = 0.02f;
    static f32 s_gap = 0.035f;
    tab = g_unk009c59cc + 0x7e10;
    flags = SuperCounter_AreaStatus(*(u8 *)((char *)area + 0x84), tab,
                                    (i32)(f9ac * (f64)0.65f * 128.0));
    if (flags & 2) {
      color = FUN_004017ee(0x80, 0x80, 0x80, (i32)(f9ac * (f64)0.65f * 128.0),
                           mtl9a4, 0);
      RenderSquare(tv, s_gap, &color, mtl9a4, depth);
    } else if (flags & 1) {
      color = FUN_004017ee(0x80, 0x80, 0x80, (i32)(f9ac * (f64)0.65f * 128.0),
                           mtl9a0, 0);
      RenderSquare(tv, s_gap, &color, mtl9a0, depth);
    }
    depth = (f32)(depth + (f64)0.05f);
    c.x = tv.x;
    c.y = tv.y;
    c.z = tv.z - s_gap * 0.5 + s_off;
    RenderText(g_unk00a957f8[*(i16 *)(area + 0x78)], &c, (f32)(f9ac * 100.0), 0,
               0x80, 0x80, 0x80, (i32)(f9ac * 100.0), 0, 0);
    c.x = s_gap * 0.5 + c.x - s_off;
    c.y = c.y - s_main * (f64)0.2f;
    FUN_004016a9(&c, g_unk009c59cc[*(u8 *)(area + 0x84) * 12 + 0x77dd],
                 (f32)(f9ac * 100.0 * 0.0078125));
    FUN_004019d8(&c, g_unk009c59cc[*(u8 *)(area + 0x84) * 12 + 0x77d8],
                 g_unk009c59cc[*(u8 *)(area + 0x84) * 12 + 0x77d9],
                 (f32)(f9ac * 100.0 * 0.0078125));
    c.y = (f32)(s_main * (f64)0.2f + c.y);
    FUN_004027f7(&c, g_unk009c59cc[*(u8 *)(area + 0x84) * 12 + 0x77df] & 1,
                 (f32)(f9ac * 100.0 * 0.0078125));
  }
}

// GLOBAL: LEGOBATMAN 0x00aca560
extern i32 g_unk00aca560;
// GLOBAL: LEGOBATMAN 0x00aca594
extern u8 *g_unk00aca594;
// GLOBAL: LEGOBATMAN 0x009c59cc
extern u8 *g_unk009c59cc;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x0085fb04
extern i32 g_unk0085fb04[3];
// GLOBAL: LEGOBATMAN 0x00960894
extern char *WORLD;
// GLOBAL: LEGOBATMAN 0x00945f64
extern char *g_unk00945f64[];
char *GetNamedGameObject(void *aisys, char *name);
i32 Episode_CountOpenAreas(i32 episode, i32 filter);

// FUNCTION: LEGOBATMAN 0x0051b540
void WorldMap::Update(f32 dt) {
  for (i32 i = 0; i < g_unk00aca560; i++) {
    ((WorldMapBase *)this)
        ->SetAreaOpenComplete(i, g_unk00aca594[i * 12 + 2],
                              g_unk009c59cc[i * 12 + 0x77db]);
  }
  UpdateOverallMode();
  UpdatePlayerCharacterIcons();
  ((WorldMapBase *)this)->Update(dt);
  RenderTrueHeroInfo(dt);
  for (i32 j = 0; j < location_count; j++) {
    WMLOCATION_s *loc = beacons[j].location;
    WMBEACON_s *b = &beacons[j];
    if (loc->area != 0 && j != current_location &&
        (loc->open != 0 || loc->complete != 0)) {
      f32 t = 1.0f - b->f4 * (1.0 - 0.15f);
      b->f4 = t * FRAMETIME + b->f4;
      b->f8 = b->f8 + FRAMETIME;
      if (b->f4 > 1.0f) {
        i32 k = b->i10;
        b->f4 = 0.0f;
        if (k < 2) {
          f32 v;
          if (k == 1) {
            v = b->f8;
          } else {
            v = b->fc;
          }
          b->i10 = k + 1;
          b->fc = v;
        }
        b->f8 = 0.0f;
      }
      if (IsInteractiveMode() != 0 && beacons[j].f4 == 0.0f) {
        VuVec pos;
        FUN_005c40b0(&pos, beacons[j].location);
        GameAudio_PlaySfx(0xc1, &pos, 0, 0);
      }
    }
  }
  f32 target = area954 != 0 ? 1.0f : 1.5f;
  f32 rate = (f32)(dt * 250.0);
  f984 = SeekValF(f984, target, rate);
  for (i32 n = 0; n < 3; n++) {
    tick968[n] += (i32)(g_unk0085fb04[n] * dt);
  }
  f32 target2 = mode == 2 ? 0.5f : 0.0f;
  if (IsInteractiveMode() != 0 || mode == 2) {
    f9a8 = SeekValF(f9a8, target2, rate);
  }
  if (WORLD != 0) {
    char *obj = obj9bc;
    if (obj == 0) {
      obj = GetNamedGameObject(*(void **)(WORLD + 0x2bf8),
                               g_unk00945f64[episode_id]);
    }
    obj9bc = obj;
    if (obj != 0 && *(char **)(obj + 0x54) != 0 &&
        *(i32 *)(*(char **)(obj + 0x54) + 0x24) != 0) {
      if (Episode_CountOpenAreas(episode_id, -1) != 0) {
        obj9bc[0x9ed] &= 0xfd;
      } else {
        obj9bc[0x9ed] |= 2;
      }
      return;
    }
    obj9bc = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0051c580
void WorldMap::Render() {
  depth = 0.0f;
  depth += 0.05f;
  RenderBackground(0x66, 0x66, 0x66, 0);
  depth += 0.05f;
  RenderLocations();
  location_depth = depth;
  depth += 0.05f;
  RenderSelectedLocationInfo();
  depth += 0.05f;
  RenderPointer();
  depth += 0.05f;
  RenderFadeLayer();
  depth += 0.05f;
  RenderInterlacePattern();
  depth += 0.05f;
  RenderStrobePattern();
  depth += 0.05f;
  RenderOverlay();
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_worldmap_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_worldmap_unk(f32 *v, f32 a, i32 i) {
  v[48] = NuVecMagInline(v);
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_00518380(f32 *v) {
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
}

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_00518410(f32 *v) { NuVec4NormInline(v, v + 4); }

// FUNCTION: LEGOBATMAN 0x0051c6a0
void Unk_0051c6a0(void) {}

// FUNCTION: LEGOBATMAN 0x0051c6b0
void Unk_0051c6b0(void) {}
