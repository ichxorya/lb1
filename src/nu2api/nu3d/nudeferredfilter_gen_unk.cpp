// nu2api/nu3d: NuDeferredFilterGen (RTTI vtable 0x897e34; saga
// NuDeferredFilterGen.h, nupostfilter_generic.cpp). PC layout; file name by
// analogy with the nuprocesscolourfilter_gen.cpp anchor; unproven.

#include "../nucore/common.h"
#include "../nucore/nuapi_unk.h"

struct nueffecttex_s;

void NuEffectTexDestroy(nueffecttex_s *tex); // releases the effect texture
extern "C" nueffecttex_s *NuEffectTexCreate2D(i32 width, i32 height, i32 levels,
                                              i32 format, i32 usage);
void Unk006e4980(nueffecttex_s *tex, i32 a, i32 b); // NuEffectTexSetLODs
void Unk006e4b90(nueffecttex_s *tex, i32 a,
                 i32 b);                          // NuEffectTexSetAddressing2D
void Unk006e49b0(nueffecttex_s *tex, i32 colour); // NuEffectTexSetBorderColour
void Unk006e49c0(nueffecttex_s *tex, i32 a, i32 b,
                 i32 c);                      // NuEffectTexSetFilters
i32 Unk006e4900(nueffecttex_s *tex);          // NuEffectTexGetWidth
i32 Unk006e4910(nueffecttex_s *tex);          // NuEffectTexGetHeight
i32 NuEffectTexGetLevels(nueffecttex_s *tex); // NuEffectTexGetLevels

struct nushaderprogram_s;
void Unk00530ca0(i32 state, i32 value); // render state

struct NuPostFilter {
  static void copy(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst,
                   i32 dst_level, nushaderprogram_s *program,
                   nueffecttex_s *extra);
  static void blur7x7(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst,
                      i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                      nushaderprogram_s *program);
};

// GLOBAL: LEGOBATMAN 0x029f3e2c
extern nushaderprogram_s *g_unk029f3e2c; // copy program
// GLOBAL: LEGOBATMAN 0x029f3e48
extern nushaderprogram_s *g_unk029f3e48; // blur program

// GLOBAL: LEGOBATMAN 0x029dcc08
extern nueffecttex_s *g_unk029dcc08; // default effect texture

struct NuPostFilterGen {
  virtual ~NuPostFilterGen() {}
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  virtual void reset();
  virtual void resetAll();
  virtual bool isEnabled();

  bool enabled; // 0x04
  i32 program;  // 0x08
};

struct NuDeferredFilterGen : NuPostFilterGen {
  NuDeferredFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void resetAll();
  virtual bool isEnabled();
  virtual void template_blurLuminanceMap(); // 9

  nueffecttex_s *tex0c;    // 0x0c
  nueffecttex_s *i10;      // 0x10
  nueffecttex_s *i14;      // 0x14
  nueffecttex_s *tex18;    // 0x18
  bool b1c;                // 0x1c
  nueffecttex_s *tex20[2]; // 0x20
  nueffecttex_s *tex28[2]; // 0x28
  nueffecttex_s *tex30[2]; // 0x30
  i32 i38;                 // 0x38
  union {
    i32 i3c; // 0x3c, zeroed as an int in resetAll
    f32 f3c; // and as a float in the ctor
  };
  i32 i40;                     // 0x40
  i32 i44;                     // 0x44
  i32 dynamic_light_count;     // 0x48
  i32 i4c;                     // 0x4c
  i32 deferred_geometry_count; // 0x50
};

// FUNCTION: LEGOBATMAN 0x007080e0
NuDeferredFilterGen::NuDeferredFilterGen() {
  enabled = false;
  i38 = 0;
  f3c = 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00708100
bool NuDeferredFilterGen::isEnabled() {
  return enabled && (dynamic_light_count != 0 || deferred_geometry_count > 0);
}

// SYNTHETIC: LEGOBATMAN 0x00708120 NuDeferredFilterGen::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x00708140
void NuDeferredFilterGen::initResources() { resetAll(); }

// FUNCTION: LEGOBATMAN 0x00708150
void NuDeferredFilterGen::destroyResources() {}

// STUB: LEGOBATMAN 0x00708160
// b1c = (width / 2 == width): original materialises it via xor ecx/sete cl
// with width in esi; 10 spellings tried
void NuDeferredFilterGen::initTextureResources(i32 width, i32 height) {
  for (i32 i = 0; i < 2; i++) {
    tex30[i] = tex20[i];
    Unk006e4980(tex20[i], 0, 1);
    Unk006e4b90(tex20[i], 3, 3);
    Unk006e49b0(tex20[i], -1);
    Unk006e49c0(tex20[i], 1, 1, 0);
  }
  b1c = width / 2 == width;
  if (!b1c)
    tex0c = g_unk029dcc08;
  else
    tex0c = NuEffectTexCreate2D(width, height, 1, 0x21, 2);
  if (nuapi.unkcc != 0) {
    i32 h = Unk006e4910(tex0c);
    i32 w = Unk006e4900(tex0c);
    i10 = NuEffectTexCreate2D(w, h, 1, 0x21, 2);
  } else
    i10 = 0;
  i14 = tex0c;
  if (!b1c)
    tex18 = g_unk029dcc08;
  else
    tex18 = NuEffectTexCreate2D(0x200, 0x200, 4, 0x21, 2);
  program = NuEffectTexGetLevels(tex18) > 4 ? 4 : NuEffectTexGetLevels(tex18);
  if (program == 0)
    program = 4;
}

// FUNCTION: LEGOBATMAN 0x00708280
void NuDeferredFilterGen::destroyTextureResources() {
  for (i32 i = 0; i < 2; i++) {
    if (tex28[i] != 0) {
      NuEffectTexDestroy(tex28[i]);
      tex28[i] = 0;
    }
    if (tex20[i] != 0) {
      NuEffectTexDestroy(tex20[i]);
      tex20[i] = 0;
    }
  }
  i14 = 0;
  i10 = 0;
}

// FUNCTION: LEGOBATMAN 0x007082d0
void NuDeferredFilterGen::resetAll() {
  i38 = 0;
  i3c = 0;
  i40 = 0;
  i44 = 0;
  dynamic_light_count = 0;
  i4c = 0;
  deferred_geometry_count = 0;
}

// STUB: LEGOBATMAN 0x007082f0
void FUN_007082f0() {}

// FUNCTION: LEGOBATMAN 0x007089c0
void NuDeferredFilterGen::template_blurLuminanceMap() {
  Unk00530ca0(0x16, 1);
  Unk00530ca0(0xf, 0);
  Unk00530ca0(0x1b, 0);
  Unk00530ca0(7, 0);
  Unk00530ca0(0x34, 0);
  NuPostFilter::copy(tex18, 0, i14, 0, g_unk029f3e2c, 0);
  NuPostFilter::blur7x7(tex18, 0, tex18, 1, 2, program - 1, true, 1.0f,
                        g_unk029f3e48);
}

i32 NuFileWrite(i32 file, void *data, i32 size);
i32 NuFileWriteInt(i32 file, i32 value);
i32 NuFilePos(i32 file);
extern i32 g_unk029e6518;
extern i32 g_unk029f18a0[];

struct PCEffectTexView;
void PCGraphicsBindEffectTexture(PCEffectTexView *texture, u32 stage);
struct DeferredItem {
  i32 pad0;
  char flag;
};
void FUN_00706d40(DeferredItem *item, i32 a, i32 b, i32 c);
struct DeferredItemList {
  char pad0[0x4c];
  DeferredItem **items;
  i32 count;
  void FUN_00708c80(i32 a, i32 b, i32 c);
  void FUN_00708a40(i32 a, i32 b, i32 c);
};

struct UnkGraphicsRenderTexture;
struct UnkRenderTexFilter;
struct Unk006fe540Shaders {
  void *vertex;
  void *pixel;
};
extern "C" void PCDeviceSetPixelShader(void *shader);
extern "C" void PCDeviceSetVertexShader(void *shader);
extern void *g_nutex_029dcbec;
extern void *g_nutex_029dcbf0;
u32 *PCGraphicsEffectTextureSampler(UnkGraphicsRenderTexture *texture);
void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple);
void FUN_006e84a0();
void PCGraphicsEffectTextureSetFilterFields(UnkRenderTexFilter *texture,
                                            i32 first, i32 second, i32 third);
extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data,
                                                 u32 count);
struct CD3DCoreView {
  void FUN_0052bb00(char a, char b, i32 mode);
};

// GLOBAL: LEGOBATMAN 0x0094e324
extern char g_unk0094e324;
// GLOBAL: LEGOBATMAN 0x009d6b64
extern i32 g_unk009d6b64;
// GLOBAL: LEGOBATMAN 0x009d08d0
extern CD3DCoreView g_d3dCoreGrab;
// GLOBAL: LEGOBATMAN 0x00851018
extern f64 g_unk00851018;
// GLOBAL: LEGOBATMAN 0x00851088
extern f64 g_unk00851088;
// GLOBAL: LEGOBATMAN 0x029f3e88
extern Unk006fe540Shaders *g_unk029f3e88;
// GLOBAL: LEGOBATMAN 0x029dcc0c
extern PCEffectTexView *g_unk029dcc0c;
// GLOBAL: LEGOBATMAN 0x00b09808
extern i32 g_unk00b09808[][2];

static void Unk_BindSampled(PCEffectTexView *tex, u32 stage) {
  if (tex != 0) {
    u32 *s = PCGraphicsEffectTextureSampler((UnkGraphicsRenderTexture *)tex);
    if (g_unk00b09808[stage][0] != (i32)s[0] ||
        g_unk00b09808[stage][1] != (i32)s[1]) {
      PCGraphicsSetSamplerTuple(stage, PCGraphicsEffectTextureSampler(
                                           (UnkGraphicsRenderTexture *)tex));
    }
  }
  PCGraphicsBindEffectTexture(tex, stage);
}

// Stand-in for 0x006fe540 (lives in numainfilter_gen_unk.cpp): gives the
// callers here its register convention.
static void Nu3dSetShaders(Unk006fe540Shaders *shaders) {
  if (shaders != 0) {
    if (g_nutex_029dcbec != shaders->vertex) {
      PCDeviceSetVertexShader(shaders->vertex);
      g_nutex_029dcbec = shaders->vertex;
    }
    if (g_nutex_029dcbf0 != shaders->pixel) {
      PCDeviceSetPixelShader(shaders->pixel);
      g_nutex_029dcbf0 = shaders->pixel;
    }
  } else {
    PCDeviceSetVertexShader(0);
    PCDeviceSetPixelShader(0);
    g_nutex_029dcbec = 0;
    g_nutex_029dcbf0 = 0;
  }
}

struct DeferredFilterView {
  char pad0[8];
  i32 program; // 0x08
  char pad1[8];
  UnkRenderTexFilter *filter14; // 0x14
  char pad2[4];
  char b1c; // 0x1c
  char pad3[0x1f];
  f32 f3c; // 0x3c
  f32 f40; // 0x40
  f32 f44; // 0x44
};

// FUNCTION: LEGOBATMAN 0x00708a40
void DeferredItemList::FUN_00708a40(i32 a, i32 b, i32 c) {
  DeferredFilterView *f = (DeferredFilterView *)this;
  PCEffectTexView *t2 = (PCEffectTexView *)b;
  PCEffectTexView *t0 = (PCEffectTexView *)c;
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  if (g_unk0094e324 == 0 || g_unk009d6b64 != 1) {
    PCDeviceSetRenderState(0xce, 0);
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(0xab, 1);
    PCDeviceSetRenderState(0x13, 5);
    PCDeviceSetRenderState(0x14, 6);
    g_unk009d6b64 = 1;
  }
  f32 v = 0.0f;
  if (f->f3c > 0.0f) {
    v = (f32)((f64)f->program - g_unk00851088);
  }
  Nu3dSetShaders(g_unk029f3e88);
  Unk_BindSampled(t0, 0);
  Unk_BindSampled(t2, 2);
  Unk_BindSampled(g_unk029dcc0c, 6);
  f32 data[4];
  f32 x = (f32)(f->f3c * g_unk00851018);
  data[0] = x;
  data[1] = v;
  data[2] = f->f40;
  data[3] = f->f44;
  PCDeviceSetPixelShaderConstantsF(0xa0, data, 1);
  i32 n = f->b1c ? 1 : 2;
  PCGraphicsEffectTextureSetFilterFields(f->filter14, n, n, 0);
  Unk_BindSampled((PCEffectTexView *)f->filter14, 5);
  g_d3dCoreGrab.FUN_0052bb00(0, 1, 0);
  FUN_006e84a0();
  g_d3dCoreGrab.FUN_0052bb00(0, 0, 0);
  PCGraphicsBindEffectTexture(0, 5);
}

// FUNCTION: LEGOBATMAN 0x00708c80
void DeferredItemList::FUN_00708c80(i32 a, i32 b, i32 c) {
  for (i32 i = 0; i != 8; i++) {
    PCGraphicsBindEffectTexture(0, i);
  }
  for (i32 i = 0; i != count; i++) {
    DeferredItem *item = items[i];
    if (item->flag != 0) {
      FUN_00706d40(item, a, b, c);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00708ce0
static __declspec(noinline) u32 Unk_00708ce0(u32 value, u32 align) {
  return (value + align - 1) & ~(align - 1);
}

// Keeps Unk_00708ce0 alive and static: its callers are not known.
u32 Unk_InlineUser_00708ce0(u32 value, u32 align) {
  return Unk_00708ce0(value, align);
}

void Unk_0058fc70(i32 id);
// GLOBAL: LEGOBATMAN 0x029f557c
extern i32 g_unk029f557c;

// FUNCTION: LEGOBATMAN 0x00708cf0
void FUN_00708cf0(void) { Unk_0058fc70(g_unk029f557c); }

// FUNCTION: LEGOBATMAN 0x00708d00
static i32 NuFileWriteBlockHeader(i32 file, void *data, void *data2) {
  NuFileWrite(file, data, 4);
  g_unk029f18a0[g_unk029e6518] = NuFilePos(file);
  g_unk029e6518++;
  NuFileWriteInt(file, 0);
  if (data2 != 0) {
    NuFileWrite(file, data2, 4);
  }
  return g_unk029e6518 - 1;
}

u32 NuFileWriteUnsignedInt(i32 file, u32 value);

// FUNCTION: LEGOBATMAN 0x00708d50
static i32 FUN_00708d50(u32 size, u32 *extra, i32 file, const char *tag) {
  char buf[12];
  *(u32 *)buf = *(const u32 *)tag;
  *(u32 *)(buf + 4) = size;
  if (extra)
    *(u32 *)(buf + 8) = *extra;
  NuFileWrite(file, buf, 4);
  NuFileWriteUnsignedInt(file, *(u32 *)(buf + 4));
  if (extra)
    NuFileWrite(file, buf + 8, 4);
  return g_unk029e6518;
}

__int64 NuFileSeek(i32 file, __int64 offset, i32 whence);

// FUNCTION: LEGOBATMAN 0x00708dc0
static void NuFileEndBlock(i32 file) {
  i32 start = g_unk029f18a0[g_unk029e6518];
  g_unk029e6518--;
  i32 end = NuFilePos(file);
  NuFileSeek(file, start, 0);
  NuFileWriteInt(file, end - start - 4);
  NuFileSeek(file, end, 0);
}

u32 NuFileWriteUnsignedInt(i32 file, u32 value);
i32 NuFileWriteUnsignedShort(i32 file, u16 value);

struct Unk708e10Data {
  u32 a, b, c;
  u16 d, e;
  u32 f, g, h, i, j, k;
};

// FUNCTION: LEGOBATMAN 0x00708e10
static void Unk_WriteHeader(i32 file, Unk708e10Data *s) {
  NuFileWriteUnsignedInt(file, s->a);
  NuFileWriteUnsignedInt(file, s->b);
  NuFileWriteUnsignedInt(file, s->c);
  NuFileWriteUnsignedShort(file, s->d);
  NuFileWriteUnsignedShort(file, s->e);
  NuFileWriteUnsignedInt(file, s->f);
  NuFileWriteUnsignedInt(file, s->g);
  NuFileWriteUnsignedInt(file, s->h);
  NuFileWriteUnsignedInt(file, s->i);
  NuFileWriteUnsignedInt(file, s->j);
  NuFileWriteUnsignedInt(file, s->k);
}

// FUNCTION: LEGOBATMAN 0x00708e90
static void FUN_00708e90(i32 file, u32 *values) {
  NuFileWriteInt(file, values[0]);
  NuFileWriteInt(file, values[1]);
  NuFileWriteInt(file, values[2]);
  NuFileWriteInt(file, values[3]);
}

// Keeps FUN_00708e90 alive and static until its caller is in this file.
void Unk_InlineUser_00708e90(u32 *a, u32 *b, i32 file) {
  FUN_00708e90(file, a);
  FUN_00708e90(file, b);
}

// FUNCTION: LEGOBATMAN 0x00708ec0
static void FUN_00708ec0(i32 file, u32 *header) {
  NuFileWriteInt(file, header[0]);
  NuFileWriteInt(file, header[1]);
  NuFileWriteInt(file, header[2]);
  NuFileWriteInt(file, header[3]);
  NuFileWriteInt(file, header[4]);
  NuFileWriteInt(file, header[5]);
  NuFileWriteInt(file, header[6]);
  NuFileWriteInt(file, header[7]);
  NuFileWriteInt(file, header[8]);
  NuFileWriteInt(file, header[9]);
  NuFileWriteInt(file, header[10]);
  NuFileWriteInt(file, header[11]);
  NuFileWriteInt(file, header[12]);
  NuFileWriteInt(file, header[13]);
}

i32 NuFileWriteShort(i32 file, i16 value);
struct Unk708f60Data {
  i32 i[12];
  u16 left, top, right, bottom;
};
// FUNCTION: LEGOBATMAN 0x00708f60
static void Unk_WriteBody(i32 file, Unk708f60Data *d) {
  NuFileWriteInt(file, d->i[0]);
  NuFileWriteInt(file, d->i[1]);
  NuFileWriteInt(file, d->i[2]);
  NuFileWriteInt(file, d->i[3]);
  NuFileWriteInt(file, d->i[4]);
  NuFileWriteInt(file, d->i[5]);
  NuFileWriteInt(file, d->i[6]);
  NuFileWriteInt(file, d->i[7]);
  NuFileWriteInt(file, d->i[8]);
  NuFileWriteInt(file, d->i[9]);
  NuFileWriteInt(file, d->i[10]);
  NuFileWriteInt(file, d->i[11]);
  NuFileWriteShort(file, d->left);
  NuFileWriteShort(file, d->top);
  NuFileWriteShort(file, d->right);
  NuFileWriteShort(file, d->bottom);
}

// FUNCTION: LEGOBATMAN 0x00709010
static __declspec(noinline) void Unk_00709010(i32 file, i32 *value) {
  NuFileWriteInt(file, *value);
}

// Keeps Unk_00709010 alive and static: its callers are not known.
void Unk_InlineUser_00709010(i32 file, i32 *value) {
  Unk_00709010(file, value);
}

#include <stdio.h>

extern "C" void *NuMemAllocFn(i32 size, const char *file, i32 line);
extern "C" void NuMemFreeFn(void *ptr, const char *file, i32 line);
i32 NuFileOpen(char *path, i32 mode);
void NuFileClose(i32 file);
void NuFileGetAppDirectory(char *dest);

struct numoviegrabinfo_s {
  i32 width;    // 0x00
  i32 height;   // 0x04
  i32 bpp;      // 0x08
  void *buffer; // 0x0c
  i32 pad10;    // 0x10
  i32 pad14;    // 0x14
  i32 flags;    // 0x18: 0x5a when compressing
  i32 size;     // 0x1c: compressed size of the last frame
};

i32 NuMovieGrabAttachFrameBuffer(numoviegrabinfo_s *info);
void NuMovieGrabDetachFrameBuffer(numoviegrabinfo_s *info);
i32 NuMovieGrabGetFrame(numoviegrabinfo_s *info);
// GLOBAL: LEGOBATMAN 0x029f1940
extern numoviegrabinfo_s g_unk029f1940;
// GLOBAL: LEGOBATMAN 0x029f1898
extern i32 g_unk029f1898;
// GLOBAL: LEGOBATMAN 0x029f3ea0
extern i32 g_unk029f3ea0;
// GLOBAL: LEGOBATMAN 0x029f3ea4
extern i32 g_unk029f3ea4;
// GLOBAL: LEGOBATMAN 0x029f3ea8
extern i32 g_unk029f3ea8;
// GLOBAL: LEGOBATMAN 0x029f3eac
extern i32 g_unk029f3eac;
// GLOBAL: LEGOBATMAN 0x029f3eb0
extern i32 g_unk029f3eb0;
// GLOBAL: LEGOBATMAN 0x029f3eb4
extern i32 g_unk029f3eb4;
// GLOBAL: LEGOBATMAN 0x029f3eb8
extern i32 g_unk029f3eb8;
// GLOBAL: LEGOBATMAN 0x029f3e9c
extern i32 g_unk029f3e9c;
// GLOBAL: LEGOBATMAN 0x009a2350
extern i32 g_unk009a2350;
// GLOBAL: LEGOBATMAN 0x009a2354
extern i32 g_unk009a2354;
// GLOBAL: LEGOBATMAN 0x009a2358
extern i32 g_unk009a2358;
// GLOBAL: LEGOBATMAN 0x009a235c
extern i32 g_unk009a235c;
// GLOBAL: LEGOBATMAN 0x009a234c
extern u32 g_unk009a234c;
// GLOBAL: LEGOBATMAN 0x009a2360
extern char g_unk009a2360[];
// GLOBAL: LEGOBATMAN 0x029e3ad0
extern i32 g_unk029e3ad0;
// GLOBAL: LEGOBATMAN 0x029df928
extern i32 g_unk029df928;
// GLOBAL: LEGOBATMAN 0x029df92c
extern i32 g_unk029df92c;
// GLOBAL: LEGOBATMAN 0x029ee86c
extern i32 g_unk029ee86c;
// GLOBAL: LEGOBATMAN 0x029f1a18
extern i32 g_unk029f1a18;
// GLOBAL: LEGOBATMAN 0x029ee7a4
extern u32 *g_unk029ee7a4;
// GLOBAL: LEGOBATMAN 0x029edc94
extern u32 *g_unk029edc94;

// STUB: LEGOBATMAN 0x00709080
extern "C" i32 NuMovieGrabBegin(void) {
  char path[0x100];
  char app_dir[0x100];
  char message[0x400];
  Unk708e10Data hdr;
  u32 avih[14];
  u32 strh[14];
  u32 dmlh;
  i32 file;
  i32 pos;

  if (g_unk029f1898 == 0) {
    g_unk029f1940.width = g_unk029f3ea8;
    g_unk029f1940.height = g_unk029f3eac;
    g_unk029f1940.bpp = (g_unk029f3ea0 != 0) + 3;
    g_unk029f1940.flags = g_unk029f3eb8 != 0 ? 0x5a : 0;
    if (NuMovieGrabAttachFrameBuffer(&g_unk029f1940) == 0)
      return 0;
    g_unk009a2354 = g_unk029f1940.height;
    g_unk009a2350 = g_unk029f1940.width;
    g_unk009a234c =
        0x7ffff800u / (u32)(g_unk029f1940.height * g_unk029f1940.width * 3);
    g_unk029e6518 = 0;
    g_unk029e3ad0 = 0;
    g_unk029df928 = 0;
    NuFileGetAppDirectory(app_dir);
    if (g_unk029f3ea0 != 0) {
      sprintf(path, "%s_%05d.tga", g_unk009a2360,
              g_unk029f3ea4 + g_unk029e3ad0);
    } else {
      sprintf(path, "%s_%03d.avi", g_unk009a2360, g_unk029f3e9c);
      if (g_unk029f3eb0 == 0) {
        for (;;) {
          file = NuFileOpen(path, 0);
          if (file == 0)
            goto opened;
          NuFileClose(file);
          g_unk029f3e9c++;
          sprintf(path, "%s_%03d.avi", g_unk009a2360, g_unk029f3e9c);
          if (g_unk029f3eb0 != 0)
            break;
        }
      }
      g_unk029f3eb0 = 0;
    }
  opened:
    file = NuFileOpen(path, 1);
    g_unk029f1898 = file;
    if (file == 0) {
      sprintf_s(message, 0x400, "Failed to write TGA to path %s!", path);
      NuMovieGrabDetachFrameBuffer(&g_unk029f1940);
      return 0;
    }
    if (g_unk029f3ea0 != 0) {
      NuFileClose(file);
      g_unk029f1898 = 0;
      return 1;
    }
    g_unk029ee7a4 =
        (u32 *)NuMemAllocFn(0x46500,
                            "c:\\tt\\legobatman1_clean\\batman_"
                            "resub2\\nu2api\\nu3d\\numoviegrab_gen.cpp",
                            0x1a1);
    g_unk029edc94 =
        (u32 *)NuMemAllocFn(0x46500,
                            "c:\\tt\\legobatman1_clean\\batman_"
                            "resub2\\nu2api\\nu3d\\numoviegrab_gen.cpp",
                            0x1a2);
    NuFileWriteBlockHeader(file, (void *)"RIFF", (void *)"AVI ");
    NuFileWriteBlockHeader(file, (void *)"LIST", (void *)"hdrl");
    NuFileWriteBlockHeader(file, (void *)"avih", 0);
    g_unk029ee86c = NuFilePos(file);
    NuFileWrite(file, avih, 0x38);
    NuFileEndBlock(file);
    NuFileWriteBlockHeader(file, (void *)"LIST", (void *)"strl");
    NuFileWriteBlockHeader(file, (void *)"strh", 0);
    g_unk029f1a18 = NuFilePos(file);
    NuFileWrite(file, strh, 0x38);
    NuFileEndBlock(file);
    NuFileWriteBlockHeader(file, (void *)"strf", 0);
    hdr.a = 0x28;
    hdr.b = g_unk009a2350;
    hdr.c = g_unk009a2354;
    hdr.d = 1;
    hdr.e = 0x18;
    hdr.f = g_unk029f3eb8 != 0 ? 0x47504a4d : 0;
    hdr.g = g_unk009a2354 * g_unk009a2350 * 3;
    hdr.h = g_unk029f3eb8 == 0;
    hdr.i = hdr.h;
    hdr.j = 0;
    hdr.k = 0;
    Unk_WriteHeader(file, &hdr);
    NuFileEndBlock(file);
    NuFileEndBlock(file);
    if (g_unk029f3eb8 != 0) {
      NuFileWriteBlockHeader(file, (void *)"LIST", (void *)"odml");
      NuFileWriteBlockHeader(file, (void *)"dmlh", 0);
      g_unk029df92c = NuFilePos(file);
      NuFileWrite(file, &dmlh, 4);
      NuFileEndBlock(file);
      NuFileEndBlock(file);
    }
    NuFileEndBlock(file);
    NuFileWriteBlockHeader(file, (void *)"JUNK", 0);
    pos = NuFilePos(file);
    if (pos < 0x7f4)
      NuFileWrite(file, g_unk029ee7a4, 0x7f4 - pos);
    NuFileEndBlock(file);
    NuFileWriteBlockHeader(file, (void *)"LIST", (void *)"movi");
    return 1;
  }
  return 0;
}

// STUB: LEGOBATMAN 0x00709550
void FUN_00709550(void) {
  u32 avih[14];
  Unk708f60Data strh;
  i32 file;
  i32 i;
  i32 raw_size;

  if (g_unk029f1898 == 0)
    return;
  NuMovieGrabDetachFrameBuffer(&g_unk029f1940);
  NuFileEndBlock(g_unk029f1898);
  file = g_unk029f1898;
  if (g_unk029f3eb8 == 0) {
    NuFileWriteBlockHeader(file, (void *)"idx1", 0);
    raw_size = g_unk009a2354 * g_unk009a2350 * 3;
    for (i = 0; i < g_unk029e3ad0; i++) {
      file = g_unk029f1898;
      NuFileWriteInt(file, 0x62643030);
      NuFileWriteInt(file, 0x10);
      NuFileWriteInt(file, g_unk029ee7a4[i]);
      NuFileWriteInt(file, raw_size);
    }
  } else {
    NuFileWriteBlockHeader(file, (void *)"idx1", 0);
    for (i = 0; i < g_unk029e3ad0; i++) {
      file = g_unk029f1898;
      NuFileWriteInt(file, 0x62643030);
      NuFileWriteInt(file, 0x10);
      NuFileWriteInt(file, g_unk029ee7a4[i]);
      NuFileWriteInt(file, g_unk029edc94[i]);
    }
  }
  NuFileEndBlock(g_unk029f1898);
  NuFileEndBlock(g_unk029f1898);
  NuFileSeek(g_unk029f1898, g_unk029ee86c, 0);
  avih[0] = g_unk009a235c * 1000000 / g_unk009a2358;
  avih[1] = g_unk009a2358 * g_unk009a2354 * g_unk009a2350 * 3 / g_unk009a235c;
  avih[2] = 0;
  avih[3] = g_unk029f3eb8 != 0 ? 0x1f : 0x810;
  avih[4] = g_unk029e3ad0;
  avih[5] = 0;
  avih[6] = 1;
  avih[7] = g_unk029f3eb8 != 0 ? 0 : g_unk009a2354 * g_unk009a2350 * 4;
  avih[8] = g_unk009a2350;
  avih[9] = g_unk009a2354;
  avih[10] = 0;
  avih[11] = 0;
  avih[12] = 0;
  avih[13] = 0;
  FUN_00708ec0(g_unk029f1898, avih);
  NuFileSeek(g_unk029f1898, g_unk029f1a18, 0);
  strh.i[0] = 0x73646976;
  strh.i[1] = g_unk029f3eb8 != 0 ? 0x67706a6d : 0x20424944;
  strh.i[2] = 0;
  strh.i[3] = 0;
  strh.i[4] = 0;
  strh.i[5] = g_unk009a235c;
  strh.i[6] = g_unk009a2358;
  strh.i[7] = 0;
  strh.i[8] = g_unk029e3ad0;
  strh.i[9] = g_unk009a2354 * g_unk009a2350 * 4;
  strh.i[10] = 1;
  strh.i[11] = 0;
  strh.left = 0;
  strh.top = 0;
  strh.right = g_unk009a2350;
  strh.bottom = g_unk009a2354;
  Unk_WriteBody(g_unk029f1898, &strh);
  if (g_unk029f3eb8 != 0) {
    NuFileSeek(g_unk029f1898, g_unk029df92c, 0);
    NuFileWriteInt(g_unk029f1898, g_unk029e3ad0);
  }
  NuMemFreeFn(g_unk029ee7a4,
              "c:\\tt\\legobatman1_clean\\batman_"
              "resub2\\nu2api\\nu3d\\numoviegrab_gen.cpp",
              0x24d);
  NuMemFreeFn(g_unk029edc94,
              "c:\\tt\\legobatman1_clean\\batman_"
              "resub2\\nu2api\\nu3d\\numoviegrab_gen.cpp",
              0x24e);
  NuFileClose(g_unk029f1898);
  g_unk029f1898 = 0;
  g_unk029f3eb8 = 0;
}

// STUB: LEGOBATMAN 0x00709970
extern "C" i32 NuMovieGrabFrame(void) {
  char path[0x100];
  char app_dir[0x100];
  i32 zero; // every zero TGA header field is written from here
  u8 image_type;
  u8 bits_per_pixel;
  i32 file;

  if (g_unk029f3ea0 != 0) {
    if (g_unk029f3eb4 != 0) {
      if (g_unk029f3ea0 == 1) {
        if (NuMovieGrabBegin() == 0) {
          g_unk029f3eb4 = 0;
          return 0;
        }
        g_unk029f3ea0 = 2;
      }
      NuMovieGrabGetFrame(&g_unk029f1940);
      NuFileGetAppDirectory(app_dir);
      sprintf(path, "%s_%05d.tga", g_unk009a2360,
              g_unk029f3ea4 + g_unk029e3ad0);
      file = NuFileOpen(path, 1);
      if (file == 0)
        return 0;
      zero = 0;
      image_type = 2;
      bits_per_pixel = 0x20;
      NuFileWrite(file, &zero, 1);
      NuFileWrite(file, &zero, 1);
      NuFileWrite(file, &image_type, 1);
      NuFileWrite(file, &zero, 2);
      NuFileWrite(file, &zero, 2);
      NuFileWrite(file, &zero, 1);
      NuFileWrite(file, &zero, 2);
      NuFileWrite(file, &zero, 2);
      NuFileWrite(file, &g_unk009a2350, 2);
      NuFileWrite(file, &g_unk009a2354, 2);
      NuFileWrite(file, &bits_per_pixel, 1);
      NuFileWrite(file, &zero, 1);
      NuFileWrite(file, g_unk029f1940.buffer,
                  g_unk029f1940.bpp * g_unk009a2354 * g_unk009a2350);
      NuFileClose(file);
      g_unk029e3ad0++;
      return 1;
    }
    if (g_unk029f3ea0 == 2)
      g_unk029f3ea0 = 1;
    return 1;
  }
  if (g_unk029f1898 == 0 && g_unk029f3eb4 != 0)
    NuMovieGrabBegin();
  if (g_unk029f1898 != 0) {
    if (g_unk029f3eb4 == 0) {
      FUN_00709550();
      return 0;
    }
    if ((u32)g_unk029e3ad0 >= g_unk009a234c) {
      FUN_00709550();
      NuMovieGrabBegin();
    }
    if (g_unk029f3eb8 != 0) {
      NuMovieGrabGetFrame(&g_unk029f1940);
      if (g_unk029f1940.size % 2 != 0)
        g_unk029f1940.size++;
      i32 n = g_unk029e3ad0 * 4;
      i32 pos = NuFilePos(g_unk029f1898);
      file = g_unk029f1898;
      *(u32 *)((char *)g_unk029ee7a4 + n) =
          pos - g_unk029f18a0[g_unk029e6518 - 1] - 4;
      *(u32 *)((char *)g_unk029edc94 + n) = g_unk029f1940.size;
      FUN_00708d50(g_unk029f1940.size, 0, file, "00dc");
      NuFileWrite(g_unk029f1898,
                  (char *)g_unk029f1940.buffer +
                      g_unk029f1940.width * g_unk029f1940.height * 3,
                  g_unk029f1940.size);
      g_unk029e3ad0++;
      return 1;
    }
    i32 pos = NuFilePos(g_unk029f1898);
    g_unk029ee7a4[g_unk029e3ad0] = pos - g_unk029f18a0[g_unk029e6518 - 1] - 4;
    NuMovieGrabGetFrame(&g_unk029f1940);
    FUN_00708d50(g_unk009a2354 * g_unk009a2350 * 3, 0, g_unk029f1898, "00db");
    NuFileWrite(g_unk029f1898, g_unk029f1940.buffer,
                g_unk009a2354 * g_unk009a2350 * 3);
    g_unk029e3ad0++;
    return 1;
  }
  if (g_unk029f3eb4 != 0)
    NuMovieGrabBegin();
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00709d30
void Unk_00709d30(i32 value) { g_unk029f3eb4 = value; }

// GLOBAL: LEGOBATMAN 0x009a246c
extern i32 g_unk009a246c;
// GLOBAL: LEGOBATMAN 0x009a2470
extern i32 g_unk009a2470;
// GLOBAL: LEGOBATMAN 0x009a2474
extern i32 g_unk009a2474;
// GLOBAL: LEGOBATMAN 0x009a2478
extern i32 g_unk009a2478;
extern i32 g_unk009a2460;

// FUNCTION: LEGOBATMAN 0x00709d70
void Unk_00709d70(i32 value) {
  g_unk009a2460 = value;
  g_unk009a246c = 1;
  g_unk009a2470 = 1;
  g_unk009a2478 = g_unk009a2474 = value != 0;
}

// GLOBAL: LEGOBATMAN 0x009a2464
extern i32 g_unk009a2464;

// FUNCTION: LEGOBATMAN 0x00709da0
void Unk_00709da0(i32 value) { g_unk009a2464 = value; }

// GLOBAL: LEGOBATMAN 0x009a2460
extern i32 g_unk009a2460;

// FUNCTION: LEGOBATMAN 0x00709db0
i32 Unk_00709db0(void) { return g_unk009a2460; }
