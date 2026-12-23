// nu2api/nu3d, file unknown: ShaderBuilderGen (RTTI vtable 0x86f83c; Mac
// ShaderBuilderGen::*).

#include "../nu2api_types.h"
#include "../nucore/common.h"
#include "../numath/nuinline_unk.h"
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00694350
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct nushadermtldesc_s;
struct numtl_s;

class PreInterpretor {
public:
  void addSymbol(char const *name, char const *value, bool constant);
};

// Members with destructors (types unknown; dtors at 0x697e40, 0x699d00,
// 0x6d7440).
class ShaderBuilderUnk20c {
public:
  ~ShaderBuilderUnk20c();
  u8 pad[0xca0 - 0x20c];
};

class ShaderBuilderUnkca0 {
public:
  ~ShaderBuilderUnkca0();
  u8 pad[0x10];
};

class ShaderBuilderUnkcb0 {
public:
  ~ShaderBuilderUnkcb0();
  u8 pad[4];
};

struct StringBuffer {
  char *data;
  i32 length;
  i32 pad[2];
  const char *c_str() const { return data; }
  i32 size() const { return length; }
  void clear() { length = 0; }
};

class ShaderBuilderGen {
public:
  virtual ~ShaderBuilderGen();
  virtual void Vfn1();
  virtual void Vfn2();
  virtual void Vfn3();
  virtual void Vfn4();
  // MSVC lays overloaded virtuals out in reverse: desc is slot 5, filter 6.
  virtual void buildHeader(ShaderMtlDescFilter const *filter,
                           PreInterpretor &interp);
  virtual void buildHeader(nushadermtldesc_s const *desc,
                           PreInterpretor &interp);

  void buildShaderCode(ShaderMtlDescFilter const *filter, StringBuffer *a,
                       StringBuffer *b);
  void SetIncludeDirectories(char const *dirs);
  void SetSaveDirectory(char const *dir);

  char save_dir[0x100];     // 0x4
  char include_dirs[0x104]; // 0x104
  i32 f208;                 // 0x208
  ShaderBuilderUnk20c m20c; // 0x20c
  ShaderBuilderUnkca0 mca0; // 0xca0
  ShaderBuilderUnkcb0 mcb0; // 0xcb0
};

struct PC_SHADER_PARAMETER_LOCAL {
  i16 register_index;
  u16 unknown_02;
  u32 metadata;
  PC_SHADER_PARAMETER_LOCAL *next;
  void SetValuesByType(i32 first_element, i32 count, const f32 *values);
  void SetTransposedMatrixValues(i32 first_element, i32 count,
                                 const f32 *values);
  void SetValues(i32 first_element, i32 count, const f32 *values);
  void SetClassValues(i32 first_element, i32 count, const f32 *values);
  void FUN_00694140(i32 first_element, i32 count, const f32 *values);
};

struct ShaderParamTableView {
  char pad0[0x1c];
  PC_SHADER_PARAMETER_LOCAL params[1];
};

// FUNCTION: LEGOBATMAN 0x00694370
void PC_SHADER_PARAMETER_LOCAL::SetValuesByType(i32 first_element, i32 count,
                                                const f32 *values) {
  PC_SHADER_PARAMETER_LOCAL *p = this;
  switch ((i32)(p->metadata << 4) >> 28) {
  case 1:
    p->SetValues(first_element, count, values);
    return;
  case 2:
    p->SetClassValues(first_element, count, values);
    return;
  case 3:
    p->FUN_00694140(first_element, count, values);
    return;
  case 4:
    return;
  }
}

extern void NudxFw_D3DBeginCriticalSection(void);
extern void NudxFw_D3DEndCriticalSection(void);
void FUN_00696130(void *p);

struct ComLike {
  struct VT {
    void *s0;
    void *s1;
    void(__stdcall *release)(ComLike *);
  } *vt;
};

struct Obj00694660 {
  char pad0[0x5a4];
  ComLike *a;
  ComLike *b;
};

struct D3dxUnknown {
  virtual long __stdcall QueryInterface(const void *iid, void **object);
  virtual u32 __stdcall AddRef();
  virtual u32 __stdcall Release();
};
struct D3dxBuffer : public D3dxUnknown {
  virtual void *__stdcall GetBufferPointer();
};
struct ID3DXConstantTable : public D3dxUnknown {};

struct NUSHADEROBJECT;
struct IDirect3DVertexShader9;
struct IDirect3DPixelShader9;
struct PCShaderObjectView {
  char pad0[0x5a4];
  IDirect3DVertexShader9 *vertex_shader; // 0x5a4
  IDirect3DPixelShader9 *pixel_shader;   // 0x5a8
};

extern "C" long __stdcall
D3DXCompileShader(const char *source, u32 length, const void *defines,
                  void *include, const char *function_name, const char *profile,
                  u32 flags, D3dxBuffer **shader, D3dxBuffer **errors,
                  ID3DXConstantTable **constants);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
extern "C" void PCDeviceCreateVertexShader(const unsigned long *function,
                                           IDirect3DVertexShader9 **shader);
extern "C" void PCDeviceCreatePixelShader(const unsigned long *function,
                                          IDirect3DPixelShader9 **shader);
void NuShaderObjectInit(NUSHADEROBJECT *shader, const u32 *key, i32 index,
                        const char *vertex_source, i32 vertex_length,
                        const char *pixel_source, i32 pixel_length,
                        i32 version);
void PCShaderProbeHLSLConstants(NUSHADEROBJECT *shader,
                                ID3DXConstantTable *vertex_constants,
                                ID3DXConstantTable *pixel_constants);
int bgProcIsBgThread(void);
u8 PcGetFlag009d58f8(void);

// FUNCTION: LEGOBATMAN 0x006943f0
void PCShaderObjectInitHLSLPc(NUSHADEROBJECT *shader, const u32 *key, i32 index,
                              const char *vertex_source, i32 vertex_length,
                              const char *pixel_source, i32 pixel_length,
                              i32 version) {
  NuShaderObjectInit(shader, key, index, vertex_source, vertex_length,
                     pixel_source, pixel_length, version);
  D3dxBuffer *vertex_code = NULL;
  D3dxBuffer *pixel_code = NULL;
  D3dxBuffer *errors = NULL;
  ID3DXConstantTable *vertex_constants = NULL;
  ID3DXConstantTable *pixel_constants = NULL;
  const char *vertex_profile;
  const char *pixel_profile;
  u32 flags;
  switch (version) {
  case 1:
    vertex_profile = "vs_1_1";
    pixel_profile = "ps_1_1";
    break;
  case 2:
    vertex_profile = "vs_2_0";
    pixel_profile = "ps_2_0";
    break;
  case 3:
    vertex_profile = "vs_2_a";
    pixel_profile = "ps_2_a";
    break;
  default:
    vertex_profile = "vs_3_0";
    pixel_profile = "ps_3_0";
    break;
  }
  flags = 0x200;
  if (version < 2) {
    flags = 0x10200;
  }
  if (D3DXCompileShader(vertex_source, vertex_length, NULL, NULL,
                        "vertexProgram", vertex_profile, flags, &vertex_code,
                        &errors, &vertex_constants) != 0) {
    if (vertex_code != NULL) {
      vertex_code->Release();
      vertex_code = NULL;
    }
    if (errors != NULL) {
      errors->Release();
      errors = NULL;
    }
    if (vertex_constants != NULL) {
      vertex_constants->Release();
    }
    return;
  }
  if (pixel_source != NULL) {
    if (D3DXCompileShader(pixel_source, pixel_length, NULL, NULL,
                          "fragmentProgram", pixel_profile, flags, &pixel_code,
                          &errors, &pixel_constants) != 0) {
      errors->GetBufferPointer();
      if (vertex_code != NULL) {
        vertex_code->Release();
        vertex_code = NULL;
      }
      if (pixel_code != NULL) {
        pixel_code->Release();
        pixel_code = NULL;
      }
      if (errors != NULL) {
        errors->Release();
        errors = NULL;
      }
      if (pixel_constants != NULL) {
        pixel_constants->Release();
      }
      return;
    }
  }
  NudxFw_D3DBeginCriticalSection();
  PCDeviceCreateVertexShader(
      (const unsigned long *)vertex_code->GetBufferPointer(),
      &((PCShaderObjectView *)shader)->vertex_shader);
  NudxFw_D3DEndCriticalSection();
  if (pixel_source != NULL) {
    if (bgProcIsBgThread() && PcGetFlag009d58f8()) {
      Sleep(10);
    }
    NudxFw_D3DBeginCriticalSection();
    PCDeviceCreatePixelShader(
        (const unsigned long *)pixel_code->GetBufferPointer(),
        &((PCShaderObjectView *)shader)->pixel_shader);
    NudxFw_D3DEndCriticalSection();
  }
  PCShaderProbeHLSLConstants(shader, vertex_constants, pixel_constants);
  if (vertex_code != NULL) {
    vertex_code->Release();
    vertex_code = NULL;
  }
  if (pixel_code != NULL) {
    pixel_code->Release();
    pixel_code = NULL;
  }
  if (errors != NULL) {
    errors->Release();
    errors = NULL;
  }
  if (vertex_constants != NULL) {
    vertex_constants->Release();
    vertex_constants = NULL;
  }
  if (pixel_constants != NULL) {
    pixel_constants->Release();
    pixel_constants = NULL;
  }
}

// FUNCTION: LEGOBATMAN 0x00694660
void FUN_00694660(Obj00694660 *o) {
  NudxFw_D3DBeginCriticalSection();
  if (o->a) {
    o->a->vt->release(o->a);
    o->a = 0;
  }
  if (o->b) {
    o->b->vt->release(o->b);
    o->b = 0;
  }
  NudxFw_D3DEndCriticalSection();
  FUN_00696130(o);
}

// FUNCTION: LEGOBATMAN 0x006946c0
void ShaderParamSetValuesByIndex(ShaderParamTableView *table, i32 index,
                                 i32 first_element, i32 count,
                                 const f32 *values) {
  PC_SHADER_PARAMETER_LOCAL *p = &table->params[index];
  if (p->register_index >= 0) {
    switch ((i32)(p->metadata << 4) >> 28) {
    case 1:
      p->SetValues(first_element, count, values);
      return;
    case 2:
      p->SetClassValues(first_element, count, values);
      return;
    case 3:
      p->FUN_00694140(first_element, count, values);
      return;
    case 4:
      return;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00694740
void FUN_00694740(ShaderParamTableView *t, i32 index, i32 first_element,
                  i32 count, const f32 *values) {
  PC_SHADER_PARAMETER_LOCAL *p = &t->params[index];
  if (p->register_index >= 0) {
    switch ((i32)(p->metadata << 4) >> 28) {
    case 1:
      p->SetValues(first_element, count, values);
      break;
    case 2:
      p->SetClassValues(first_element, count, values);
      break;
    case 3:
      p->SetTransposedMatrixValues(first_element, count, values);
      break;
    case 4:
      return;
    default:
      break;
    }
  }
}

struct Unk_006947c0_s {
  u8 unk_00[0x15];
  u8 value; // 0x15
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006947c0
i32 Unk_006947c0_s::Get() { return value != 0; }

// FUNCTION: LEGOBATMAN 0x006947f0
static __declspec(noinline) void Unk_006947f0(i32 *p) { p[0] = 0; }

// FUNCTION: LEGOBATMAN 0x00694800
static __declspec(noinline) i32 Unk_00694800(i32 *a, i32 *b) {
  return *a == *b;
}

// Keeps the two functions above alive and static until their callers are
// matched.
i32 Unk_InlineUser_006947f0(i32 *a, i32 *b) {
  Unk_006947f0(a);
  return Unk_00694800(a, b);
}

struct Unk_00694840_s {
  u8 unk_00[0x4];
  i32 value; // 0x4
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00694840
i32 Unk_00694840_s::Get() { return value; }

struct Unk_00694850_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00694850
i32 Unk_00694850_s::Get() { return value; }

struct Unk_00694860_s {
  u8 unk_00[0x4];
  i32 value; // 0x4
  void Set();
};

// FUNCTION: LEGOBATMAN 0x00694860
void Unk_00694860_s::Set() { value = 0; }

struct Unk_00694870_s {
  u8 unk_00[0xa60];
  u8 value; // 0xa60
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x00694870
u8 Unk_00694870_s::Get() { return value; }

struct Unk_00694880_s {
  u8 unk_00[0xa64];
  i32 value; // 0xa64
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00694880
i32 Unk_00694880_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00694890
ShaderBuilderGen::~ShaderBuilderGen() { f208 = 0; }

struct Unk_00694940_s {
  u8 unk_00[0xa60];
  u8 value; // 0xa60
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x00694940
void Unk_00694940_s::Set(u8 v) { value = v; }

// SYNTHETIC: LEGOBATMAN 0x00694950 ShaderBuilderGen::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x00694970
void ShaderBuilderGen::SetIncludeDirectories(char const *dirs) {
  strcpy(include_dirs, dirs);
}

// FUNCTION: LEGOBATMAN 0x00694990
void ShaderBuilderGen::SetSaveDirectory(char const *dir) {
  strcpy(save_dir, dir);
}

struct ShaderBuilderFlagView {
  char pad0[0xc6c];
  char flag;
  void SetFlag(char v);
};

struct ShaderBuilderSub {
  void FUN_00697eb0();
};

struct ShaderBuilderFwdView {
  char pad0[0x20c];
  ShaderBuilderSub sub;
  void FUN_006949b0();
};

// FUNCTION: LEGOBATMAN 0x006949b0
void ShaderBuilderFwdView::FUN_006949b0() { sub.FUN_00697eb0(); }

struct UnkNameList {
  void FUN_00697f00(const char *name, i32 value);
};

struct ShaderBuilderNameView {
  char pad0[0x20c];
  UnkNameList names;
  void FUN_006949c0(const char *name, i32 value);
};

// FUNCTION: LEGOBATMAN 0x006949c0
void ShaderBuilderNameView::FUN_006949c0(const char *name, i32 value) {
  names.FUN_00697f00(name, value);
}

// FUNCTION: LEGOBATMAN 0x006949d0
void ShaderBuilderFlagView::SetFlag(char v) { flag = v; }

struct Unk_006949e0_s {
  u8 unk_00[0xc6c];
  u8 value; // 0xc6c
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x006949e0
u8 Unk_006949e0_s::Get() { return value; }

struct Unk_006949f0_s {
  u8 unk_00[0xc70];
  i32 value; // 0xc70
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006949f0
i32 Unk_006949f0_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00694a00
void ShaderBuilderGen::buildHeader(nushadermtldesc_s const *desc,
                                   PreInterpretor &interp) {
  ShaderMtlDescFilter filter(desc, 0, 0, 0);
  buildHeader(&filter, interp);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_00694a00(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}

struct Unk00695120Elem {
  ~Unk00695120Elem();
  char pad[0x5b0];
};

class Unk00695120Table {
public:
  virtual ~Unk00695120Table();
  Unk00695120Table *Destroy(u32 flags);
  Unk00695120Elem elems[1000];
};

void NuShaderObjectInit(char *shader);

struct NuShaderObject {
  NuShaderObject();
  void InitHLSL(const u32 *key, i32 index, const char *vertex_source,
                i32 vertex_length, const char *pixel_source, i32 pixel_length,
                i32 version);
};

struct Unk_00694a70_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00694a70
i32 Unk_00694a70_s::Get() { return value >= 0; }

// FUNCTION: LEGOBATMAN 0x00694a80
static __declspec(noinline) void Unk_00694a80(i32 *p) { p[1]++; }

// FUNCTION: LEGOBATMAN 0x00694a90
static __declspec(noinline) i32 Unk_00694a90(i32 *p) { return p[1]; }

// FUNCTION: LEGOBATMAN 0x00694aa0
static __declspec(noinline) i32 Unk_00694aa0(i32 *p) { return p[0]; }

// FUNCTION: LEGOBATMAN 0x00694ab0
static __declspec(noinline) char *Unk_00694ab0(char *p) { return p + 8; }

// Keeps the four accessors above alive and static until their callers are
// matched.
i32 Unk_InlineUser_00694a90(i32 *p) {
  Unk_00694a80(p);
  return Unk_00694a90(p) + Unk_00694aa0(p) + *Unk_00694ab0((char *)p);
}

struct Unk_00694ac0_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00694ac0
i32 Unk_00694ac0_s::Get() { return value >= 0; }

// FUNCTION: LEGOBATMAN 0x00694ad0
static __declspec(noinline) i32 Unk_00694ad0(i32 *p) { return p[0]; }

// FUNCTION: LEGOBATMAN 0x00694ae0
static __declspec(noinline) void Unk_00694ae0(i32 *p) { p[1]++; }

// FUNCTION: LEGOBATMAN 0x00694af0
static __declspec(noinline) i32 Unk_00694af0(i32 *p) { return p[1]; }

// FUNCTION: LEGOBATMAN 0x00694b00
static __declspec(noinline) char *Unk_00694b00(char *p) { return p + 8; }

// Keeps the four accessors above alive and static until their callers are
// matched.
i32 Unk_InlineUser_00694ad0(i32 *p) {
  Unk_00694ae0(p);
  return Unk_00694ad0(p) + Unk_00694af0(p) + *Unk_00694b00((char *)p);
}

struct Unk_00694b10_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00694b10
i32 Unk_00694b10_s::Get() { return value >= 0; }

// FUNCTION: LEGOBATMAN 0x00694b20
static __declspec(noinline) i32 Unk_00694b20(i32 *p) { return p[0]; }

// FUNCTION: LEGOBATMAN 0x00694b30
static __declspec(noinline) void Unk_00694b30(i32 *p) { p[1]++; }

// FUNCTION: LEGOBATMAN 0x00694b40
static __declspec(noinline) char *Unk_00694b40(char *p) { return p + 8; }

// FUNCTION: LEGOBATMAN 0x00694b50
static __declspec(noinline) i32 Unk_00694b50(i32 *p) { return p[1]; }

// Keeps the four accessors above alive and static until their callers are
// matched.
i32 Unk_InlineUser_00694b20(i32 *p) {
  Unk_00694b30(p);
  return Unk_00694b20(p) + Unk_00694b50(p) + *Unk_00694b40((char *)p);
}

// FUNCTION: LEGOBATMAN 0x00694b70
NuShaderObject::NuShaderObject() { NuShaderObjectInit((char *)this); }

// Incremental-link thunk to NuShaderObjectDestroy.
void FUN_00694290(void *shader);

struct NuShaderObjectUnk {
  void Unk00694b80();
};

// FUNCTION: LEGOBATMAN 0x00694b80
void NuShaderObjectUnk::Unk00694b80() { FUN_00694290(this); }

// FUNCTION: LEGOBATMAN 0x00694b90
void NuShaderObject::InitHLSL(const u32 *key, i32 index,
                              const char *vertex_source, i32 vertex_length,
                              const char *pixel_source, i32 pixel_length,
                              i32 version) {
  PCShaderObjectInitHLSLPc((NUSHADEROBJECT *)this, key, index, vertex_source,
                           vertex_length, pixel_source, pixel_length, version);
}

void FUN_00693c70(u32 *key, ShaderMtlDescFilter *filter, i32 c);

struct Unk694f70Slot {
  char pad0[0x5ac];
  u32 flags;
};

struct Unk694f70Mgr {
  char pad0[0x16378c];
  ShaderBuilderGen *gen;
  StringBuffer b0;
  StringBuffer b1;
  bool Build(ShaderMtlDescFilter *filter, bool c, Unk694f70Slot *slot, u32 key);
  void AdaptDescriptor(struct AdaptDesc *desc, struct AdaptMaterial *material);
};

struct AdaptDesc {
  u32 flags; // 0x00
  char pad4[0x38 - 4];
  i32 lightmap_tid1; // 0x38
  char pad3c[0x88 - 0x3c];
  f32 shininess; // 0x88
  char pad8c[0x13c - 0x8c];
  u32 vertex_format; // 0x13c
  char pad140[0x1b4 - 0x140];
  u8 bits1b4_low : 4; // 0x1b4
  u8 count1b4 : 3;
  u8 bit1b4 : 1;
  char pad1b5[3];
  u32 layer_flags;  // 0x1b8
  u32 layer_flags2; // 0x1bc
};
struct AdaptMaterial {
  char pad0[0x40];
  u32 attribs; // 0x40
};

struct Unk_00694bc0_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00694bc0
i32 Unk_00694bc0_s::Get() { return value; }

// GLOBAL: LEGOBATMAN 0x009d10c4
extern i32 g_unk009d10c4;

// FUNCTION: LEGOBATMAN 0x00694bd0
i32 Unk_00694bd0(void) { return g_unk009d10c4; }

// after saga-pc nu2api/ShaderObjectKey_pc.cpp
// FUNCTION: LEGOBATMAN 0x00694be0
void Unk694f70Mgr::AdaptDescriptor(AdaptDesc *desc, AdaptMaterial *material) {
  if ((desc->vertex_format & 0x4000000) != 0) {
    desc->layer_flags |= 0x80000000;
    desc->flags |= 0x200000;
  }
  desc->flags &= 0xffbfffff;
  desc->layer_flags &= 0xfffdffff;
  switch (*(i32 *)((char *)gen + 0xc70)) {
  case 3:
    desc->flags &= 0xff77dffb;
    desc->layer_flags &= 0xe7fadffb;
    break;
  case 2:
    desc->flags &= 0xff7efffb;
    desc->layer_flags &= 0xbffbfffb;
    if ((desc->flags & 0x20) != 0) {
      desc->flags &= ~8;
      desc->layer_flags &= ~8;
    }
    if ((desc->flags & 0x20) != 0) {
      desc->flags &= 0xfffdffff;
      desc->layer_flags &= 0xffff7fff;
    }
    if ((desc->flags & 0x20) != 0) {
      desc->flags &= ~3;
      desc->layer_flags &= ~3;
    }
    if ((desc->flags & 0x20000) != 0 || (desc->layer_flags & 0x8000) != 0) {
      desc->flags &= ~8;
      desc->layer_flags &= ~8;
    }
    if ((desc->flags & 3) != 0) {
      desc->flags &= 0xbfffffef;
      desc->layer_flags &= 0xfdffffef;
    }
    if ((desc->flags & 2) != 0) {
      desc->flags = (desc->flags & ~2) | 1;
      desc->layer_flags = (desc->layer_flags & ~2) | 1;
    }
    if ((desc->flags & 0x60) == 0x60) {
      desc->flags &= ~1;
      desc->layer_flags &= ~1;
    }
    if ((desc->flags & 0x80) != 0) {
      desc->flags &= ~1;
      desc->layer_flags &= ~1;
    }
    if ((desc->flags & 0x25) == 0x25) {
      desc->flags &= ~1;
      desc->layer_flags &= ~1;
    }
    if ((desc->flags & 1) != 0 && desc->lightmap_tid1 != 0) {
      desc->flags &= ~1;
      desc->layer_flags &= ~1;
    }
    desc->flags &= 0xffff9bff;
    desc->layer_flags &= 0xffff9bff;
    if ((desc->layer_flags & 8) != 0 && (desc->layer_flags & 0x80000) != 0) {
      desc->layer_flags &= ~3;
    }
    desc->flags &= 0xfdffffef;
    desc->layer_flags &= 0xffefffef;
    if ((desc->flags & 0x49) == 0x49) {
      desc->flags &= ~1;
      desc->layer_flags &= ~1;
    }
    if ((desc->flags & 0x100) != 0 && (desc->flags & 8) != 0) {
      desc->flags &= ~8;
      desc->layer_flags &= ~8;
    }
    if ((desc->flags & 0x80201000) == 0x80201000) {
      desc->flags &= ~9;
      desc->layer_flags &= ~9;
    }
    desc->flags &= 0xfff7ffff;
    desc->layer_flags &= 0xe7feffff;
    desc->layer_flags2 &= 0xffffffe7;
    if ((desc->layer_flags2 & 0x1000) != 0) {
      desc->layer_flags &= ~0x20;
    }
    if (desc->count1b4 > 0 || (desc->bit1b4 > 0) > 0) {
      desc->flags &= ~8;
      desc->layer_flags &= ~8;
    }
    break;
  case 1: {
    bool layer = (desc->layer_flags & 0x400) != 0;
    if ((desc->layer_flags & 0x20000200) == 0) {
      desc->flags &= ~0x400;
      desc->layer_flags &= ~0x400;
    }
    if (layer && (desc->layer_flags & 0x400) == 0 &&
        (material->attribs & 0x700000) != 0x100000) {
      material->attribs &= 0x807fffff;
    }
    if ((desc->flags & 0x4000) != 0) {
      desc->shininess = (f32)(desc->shininess * (f64)0.4f);
    }
    desc->layer_flags &= 0xffff9ffc;
    desc->flags &= 0xffff9ffc;
    if ((desc->flags & 0x10000) == 0) {
      if ((desc->flags & 0x20) != 0) {
        desc->flags &= ~8;
        desc->layer_flags &= ~8;
      }
    } else {
      desc->flags &= ~0x20;
      desc->layer_flags &= ~0x20;
    }
    if ((desc->flags & 3) != 0) {
      desc->flags &= ~8;
      desc->layer_flags &= ~8;
    }
    desc->flags &= 0xf916fffb;
    desc->layer_flags &= 0x27c8fffb;
    if ((desc->layer_flags & 0x4000000) != 0) {
      desc->flags &= ~0x28;
      desc->layer_flags &= ~0x28;
    }
    break;
  }
  }
  if (*((char *)gen + 0xc6c) != 0) {
    desc->flags &= 0xfffffbd7;
    desc->layer_flags &= 0xfffffbd7;
  }
}

// STUB: LEGOBATMAN 0x00694f70
bool Unk694f70Mgr::Build(ShaderMtlDescFilter *filter, bool c,
                         Unk694f70Slot *slot, u32 key) {
  u32 key2 = 0;
  char *f = (char *)filter;
  FUN_00693c70(&key2, filter, c != 0);
  b0.clear();
  b1.clear();
  StringBuffer *ps = &b1;
  StringBuffer *vs = &b0;
  gen->buildShaderCode(filter, vs, ps);
  PCShaderObjectInitHLSLPc((NUSHADEROBJECT *)slot, &key2, key, vs->c_str(),
                           vs->size(), ps->c_str(), ps->size(),
                           *(i32 *)((char *)gen + 0xc70));
  struct Bits {
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 b6 : 1;
  };
  Bits *bits = (Bits *)&slot->flags;
  bits->b0 = f[0x10] == 0;
  bits->b1 = f[0x12] != 0;
  u8 v2;
  if (f[0x10]) {
    v2 = 0;
  } else {
    v2 = *(u8 *)(*(char **)f + 0x1ba) & 1;
  }
  bits->b2 = v2;
  bits->b3 = f[0x15] != 0;
  bits->b4 = f[0x14] != 0;
  bits->b5 = f[0x10] != 0;
  bits->b6 = f[0x17] != 0;
  return true;
}

// FUNCTION: LEGOBATMAN 0x00695120
Unk00695120Table::~Unk00695120Table() {}

// FUNCTION: LEGOBATMAN 0x00695140
extern "C" bool __stdcall CreateShader(i32 a, i32 b, i32 c, i32 d) {
  return false;
}

// FUNCTION: LEGOBATMAN 0x00695150
extern "C" void __stdcall FUN_00695150(i32 a, i32 b) {}

// FUNCTION: LEGOBATMAN 0x00695160
Unk00695120Table *Unk00695120Table::Destroy(u32 flags) {
  this->Unk00695120Table::~Unk00695120Table();
  if (flags & 1) {
    operator delete(this);
  }
  return this;
}

// FUNCTION: LEGOBATMAN 0x006951a0
void Unk_006951a0(void) {}
