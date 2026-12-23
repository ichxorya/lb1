// nu2api/nu3d/unk_006951b0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nucore/numem.h"
#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"
#include "../numath/nuvec4_state.h"
#include <stddef.h>

// FUNCTION: LEGOBATMAN 0x006951b0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_006951b0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// TCS layout, from saga-pc gamelib/util/CRC16.h
class CRC16 {
public:
  CRC16();
  static u32 hash(const unsigned char *, i32);
  static u32 hashInverse(const unsigned char *, i32);
};

extern u32 CRC16TablePC[256];

class ShaderBuilderGen {
public:
  virtual ~ShaderBuilderGen();
  ShaderBuilderGen *ScalarDelete(u32 flags);
};

// FUNCTION: LEGOBATMAN 0x006951d0
ShaderBuilderGen *ShaderBuilderGen::ScalarDelete(u32 flags) {
  this->ShaderBuilderGen::~ShaderBuilderGen();
  if (flags & 1) {
    operator delete(this);
  }
  return this;
}

class Unk695a70Gen {
public:
  ~Unk695a70Gen();
  Unk695a70Gen *ScalarDelete(u32 flags);
};

struct Obj00694660;
void FUN_00694660(Obj00694660 *o) throw();

// The vector iterators construct and destroy these with 0x694b70/0x694b80.
struct NuShaderObject {
  i32 state;
  i32 refs;
  u32 key;
  char pad[0x5a4];
  NuShaderObject();
  ~NuShaderObject();
  void AddRef() { refs++; }
};

struct ShaderCompilerBufferAllocator {
  char *data;
  i32 length;
  i32 capacity;
  char pad[4];
  ShaderCompilerBufferAllocator(i32 size, bool owns);
  ~ShaderCompilerBufferAllocator();
};

struct VirtualStackAllocator { // size 0x10
  char *start;
  char *cursor;
  char *end;
  char pad0c[4];
  void *Alloc(i32 size) {
    char *memory = (char *)((u32)(cursor + 0xf) & 0xfffffff0);
    cursor = memory + size;
    return memory;
  }
};

struct Unk69a610VSA;

class Unk69a610Obj {
public:
  Unk69a610Obj(Unk69a610VSA &a, int lang);
  virtual ~Unk69a610Obj();
};

struct UnkNameList {
  char pad0[0xa34];
  void FUN_00697f00(const char *name, i32 value);
};

class HLSLShaderBuilder : public Unk69a610Obj {
public:
  HLSLShaderBuilder(VirtualStackAllocator &a)
      : Unk69a610Obj((Unk69a610VSA &)a, 0) {}
  virtual void SetIncludeDirectories(const char *dirs);
  virtual void SetSaveDirectory(const char *dir);
  virtual void SetProfile(i32 profile, i32 major, i32 minor);
  virtual void SetForceMode(i32 force);

  void *operator new(size_t size, VirtualStackAllocator &a) throw() {
    return a.Alloc(size);
  }
  void operator delete(void *, VirtualStackAllocator &) throw() {}

  char pad04[0x20c - 4];
  UnkNameList dictionary;
  char padc40[0xc70 - 0x20c - 0xa34];
  i32 profile;
  char padc74[0xcc0 - 0xc74];
};

struct ShaderBuildView {
  bool compileInto(void *a, void *b);
};

// The uber shader source and its length.
// GLOBAL: LEGOBATMAN 0x0096a100
extern char g_unk0096a100[];
// GLOBAL: LEGOBATMAN 0x009d10c4
extern i32 g_unk009d10c4;
extern u8 g_unk009d10c8;

struct Unk695380Base {
  NuShaderObject slots[1000];
  i32 current;
  i32 f163788;
  Unk695380Base() {
    f163788 = 0;
    current = -1;
    slots[0].AddRef();
  }
  virtual ~Unk695380Base() {}
};

struct ShaderManagerHLSL : Unk695380Base {
  HLSLShaderBuilder *compiler;
  ShaderCompilerBufferAllocator a;
  ShaderCompilerBufferAllocator b;
  ShaderManagerHLSL(VirtualStackAllocator &allocator);
  ~ShaderManagerHLSL();
  void BuildPrecompiledShader(i32 flags, i32 selector, const char *vertex_text,
                              i32 vertex_length, const char *pixel_text,
                              i32 pixel_length);
};

// FUNCTION: LEGOBATMAN 0x006951f0
ShaderManagerHLSL::ShaderManagerHLSL(VirtualStackAllocator &allocator)
    : a(0x10000, true), b(0x10000, true) {
  compiler = new (allocator) HLSLShaderBuilder(allocator);
  compiler->SetSaveDirectory("C:\\genShaders");
  compiler->SetIncludeDirectories(
      "./shaders;../nu2api/shaderBuilder;C:\\projects\\nu2api\\shaderBuilder");
  ((ShaderBuildView *)compiler)->compileInto(g_unk0096a100, (void *)0x3088b);
  compiler->SetProfile(g_unk009d10c4, 8, 2);
  compiler->dictionary.FUN_00697f00("skinMatrix", 8);
  compiler->dictionary.FUN_00697f00("blendShapes", 8);
  compiler->SetForceMode(g_unk009d10c8);
}

// FUNCTION: LEGOBATMAN 0x00695380
ShaderManagerHLSL::~ShaderManagerHLSL() {
  for (i32 i = 0; i < 1000; i++) {
    if (slots[i].state >= 0) {
      FUN_00694660((Obj00694660 *)&slots[i]);
    }
  }
}

struct Unk695430Mgr {
  char pad0[4];
  NuShaderObject slots[1000];
  char pad1[0x16378c - 4 - 1000 * 0x5b0];
  char *dev;
  void FUN_006954e0(u32 idx, f32 *data);
  void FUN_00695610(u32 idx, u32 off, f32 *data);
  void FUN_00695760(u32 idx, u32 first, i32 count, f32 *data);
  void FUN_00695920(u32 idx, u32 first, i32 count, f32 *data);
};
void FUN_00693b10(u32 *out, u32 a, u32 b);
struct Unk00692f20Mgr {
  Obj00694660 *Alloc(int *out_index);
};
void PCShaderObjectInitHLSLPc(struct nushaderobject_s *shader, const u32 *key,
                              i32 index, const char *vertex_source,
                              i32 vertex_length, const char *pixel_source,
                              i32 pixel_length, i32 version);

// STUB: LEGOBATMAN 0x00695430
void ShaderManagerHLSL::BuildPrecompiledShader(i32 flags, i32 selector,
                                               const char *vertex_text,
                                               i32 vertex_length,
                                               const char *pixel_text,
                                               i32 pixel_length) {
  u32 key = 0;
  FUN_00693b10(&key, flags, selector);
  NuShaderObject *shader = NULL;
  for (i32 i = 0; i < 1000; i++) {
    if (key == slots[i].key) {
      shader = &slots[i];
      break;
    }
  }
  i32 index;
  if (shader != NULL) {
    index = shader->state;
    FUN_00694660((Obj00694660 *)shader);
  } else {
    shader = (NuShaderObject *)((Unk00692f20Mgr *)this)->Alloc(&flags);
    index = flags;
  }
  PCShaderObjectInitHLSLPc((struct nushaderobject_s *)shader, &key, index,
                           vertex_text, vertex_length, pixel_text, pixel_length,
                           compiler->profile);
}

struct Unk6954e0Ent {
  char pad0[8];
  i32 count;
  i32 kind;
  u32 flags;
  u32 reg;
  i32 mode;
  char data[0x40];
};
extern Unk6954e0Ent g_unk0099af10[];
void ShaderParamSetValuesByIndex(void *table, i32 index, i32 first, i32 count,
                                 const f32 *values);
extern "C" void NuMtxTranspose(void *m, void *m0);
extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data,
                                                  u32 count);
extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data,
                                                 u32 count);

// FUNCTION: LEGOBATMAN 0x006954e0
void Unk695430Mgr::FUN_006954e0(u32 idx, f32 *data) {
  Unk6954e0Ent *uniform = &g_unk0099af10[idx];
  if (*(i32 *)(dev + 0xc70) != 4) {
    if (uniform->mode != 0 || FUN_006930a0() == NULL) {
      if (uniform->count <= 4) {
        memcpy(uniform->data, data, uniform->count * 16);
      } else {
        FUN_006930a0();
      }
    }
    if ((uniform->mode == 0 || uniform->mode == 2) && FUN_006930a0() != NULL) {
      char *bound = FUN_006930a0();
      if (*(i16 *)(bound + idx * 12 + 0x1c) >= 0) {
        ShaderParamSetValuesByIndex(FUN_006930a0(), idx, 0, 1, data);
      }
    }
    return;
  }
  f32 transposed[16];
  const f32 *submitted;
  if (uniform->kind == 4) {
    NuMtxTranspose(transposed, data);
    submitted = transposed;
  } else {
    submitted = data;
  }
  switch (uniform->flags & 3) {
  case 3:
    PCDeviceSetVertexShaderConstantsF(uniform->reg, submitted, uniform->count);
    PCDeviceSetPixelShaderConstantsF(uniform->reg, submitted, uniform->count);
    break;
  case 2:
    PCDeviceSetPixelShaderConstantsF(uniform->reg, submitted, uniform->count);
    break;
  case 1:
    PCDeviceSetVertexShaderConstantsF(uniform->reg, submitted, uniform->count);
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x00695610
void Unk695430Mgr::FUN_00695610(u32 idx, u32 off, f32 *data) {
  Unk6954e0Ent *e = &g_unk0099af10[idx];
  f32 tmp[16];
  if (*(i32 *)(dev + 0xc70) != 4) {
    if (e->mode != 0 || FUN_006930a0() == 0) {
      if (e->count <= 4) {
        memcpy(e->data, data, e->count << 4);
      } else {
        FUN_006930a0();
      }
    }
    if (e->mode == 0 || e->mode == 2) {
      if (FUN_006930a0() != 0 &&
          *(i16 *)(FUN_006930a0() + idx * 12 + 0x1c) >= 0) {
        ShaderParamSetValuesByIndex(FUN_006930a0(), idx, off, 1, data);
      }
    }
    return;
  }
  f32 *src;
  if (e->kind == 4) {
    NuMtxTranspose(tmp, data);
    src = tmp;
  } else {
    src = data;
  }
  switch (e->flags & 3) {
  case 1:
    PCDeviceSetVertexShaderConstantsF(e->reg + off, src, e->kind);
    break;
  case 2:
    PCDeviceSetPixelShaderConstantsF(e->reg + off, src, e->kind);
    break;
  case 3:
    PCDeviceSetVertexShaderConstantsF(e->reg + off, src, e->kind);
    PCDeviceSetPixelShaderConstantsF(e->reg + off, src, e->kind);
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x00695760
void Unk695430Mgr::FUN_00695760(u32 idx, u32 first, i32 count, f32 *data) {
  Unk6954e0Ent *e = &g_unk0099af10[idx];
  f32 tmp[16][16];
  if (*(i32 *)(dev + 0xc70) != 4) {
    if (e->mode != 0 || FUN_006930a0() == 0) {
      if (e->count <= 4) {
        memcpy(e->data, data, e->count << 4);
      } else {
        FUN_006930a0();
      }
    }
    if (e->mode == 0 || e->mode == 2) {
      if (FUN_006930a0() != 0 &&
          *(i16 *)(FUN_006930a0() + idx * 12 + 0x1c) >= 0) {
        ShaderParamSetValuesByIndex(FUN_006930a0(), idx, first, count, data);
      }
    }
    return;
  }
  f32 *src;
  if (e->kind == 4) {
    f32 *matrices = data;
    for (i32 i = 0; i < count; i++) {
      NuMtxTranspose(tmp[i], matrices);
      matrices += 16;
    }
    first *= 4;
    src = tmp[0];
  } else {
    src = data;
  }
  switch (e->flags & 3) {
  case 1:
    PCDeviceSetVertexShaderConstantsF(e->reg + first, src, e->kind * count);
    break;
  case 2:
    PCDeviceSetPixelShaderConstantsF(e->reg + first, src, e->kind * count);
    break;
  case 3:
    PCDeviceSetVertexShaderConstantsF(e->reg + first, src, e->kind * count);
    PCDeviceSetPixelShaderConstantsF(e->reg + first, src, e->kind * count);
    break;
  }
}

void FUN_00694740(void *table, i32 index, i32 first, i32 count,
                  const f32 *values);

// FUNCTION: LEGOBATMAN 0x00695920
void Unk695430Mgr::FUN_00695920(u32 idx, u32 first, i32 count, f32 *data) {
  Unk6954e0Ent *e = &g_unk0099af10[idx];
  if (*(i32 *)(dev + 0xc70) != 4) {
    if (e->mode != 0 || FUN_006930a0() == 0) {
      if (e->count <= 4) {
        memcpy(e->data, data, e->count << 4);
      } else {
        FUN_006930a0();
      }
    }
    if (e->mode == 0 || e->mode == 2) {
      if (FUN_006930a0() != 0 &&
          *(i16 *)(FUN_006930a0() + idx * 12 + 0x1c) >= 0) {
        FUN_00694740(FUN_006930a0(), idx, first, count, data);
      }
    }
    return;
  }
  switch (e->flags & 3) {
  case 1:
    PCDeviceSetVertexShaderConstantsF(e->reg + first, data, e->kind * count);
    break;
  case 2:
    PCDeviceSetPixelShaderConstantsF(e->reg + first, data, e->kind * count);
    break;
  case 3:
    PCDeviceSetVertexShaderConstantsF(e->reg + first, data, e->kind * count);
    PCDeviceSetPixelShaderConstantsF(e->reg + first, data, e->kind * count);
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x00695a70
Unk695a70Gen *Unk695a70Gen::ScalarDelete(u32 flags) {
  this->~Unk695a70Gen();
  if (flags & 1) {
    operator delete(this);
  }
  return this;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/ShaderManagerHLSL.cpp
// FUNCTION: LEGOBATMAN 0x00695a90
CRC16::CRC16() {
  for (i32 i = 0; i < 256; ++i) {
    i32 value = 0;
    u32 input = i << 8;
    for (i32 bit = 0; bit < 8; ++bit) {
      if ((value ^ input) & 0x8000) {
        value = (value << 1) ^ 0x1021;
      } else {
        value <<= 1;
      }
      input <<= 1;
      value &= 0xffff;
    }
    CRC16TablePC[i] = value;
  }
}

// from saga-pc nu2api/CRC16.cpp
// FUNCTION: LEGOBATMAN 0x00695b90
u32 CRC16::hash(const unsigned char *data, i32 length) {
  i32 crc = 0xffff;
  for (i32 i = 0; i < length; ++i) {
    crc = ((crc << 8) ^ CRC16TablePC[((crc >> 8) ^ *data++) & 0xff]) & 0xffff;
  }
  return crc;
}

// from saga-pc nu2api/CRC16.cpp
// FUNCTION: LEGOBATMAN 0x00695bd0
u32 CRC16::hashInverse(const unsigned char *data, i32 length) {
  data += length;
  i32 crc = 0xffff;
  for (i32 i = 0; i < length; ++i) {
    crc = ((crc << 8) ^ CRC16TablePC[((crc >> 8) ^ *--data) & 0xff]) & 0xffff;
  }
  return crc;
}

// TCS layout, from saga-pc nu2api/nu3d/nushaderobject.h
struct PC_SHADER_PARAMETER_LOCAL { // size 0xc
  i16 register_index;              // 0x0
  u16 unknown_02;                  // 0x2

  union { // size 0x4
    u32 metadata;

    struct {             // size 0x4
      u8 register_count; // 0x4
      u8 array_count;    // 0x5
      u8 semantic;       // 0x6
      u8 type_stage;     // 0x7
    };
  }; // 0x4

  PC_SHADER_PARAMETER_LOCAL *next; // 0x8
#ifdef __cplusplus
  void SetScalarValues(i32 first_element, i32 count, const f32 *values);
  void SetVectorValues(i32 first_element, i32 count, const f32 *values);
  void SetMatrixValues(i32 first_element, i32 count, const f32 *values);
  void SetTransposedMatrixValues(i32 first_element, i32 count,
                                 const f32 *values);
  void SetScalar(f32 value);
  void SetVector(const f32 *values);
  void SetVectorElement(i32 index, const f32 *values);
  void SetFloat2(const f32 *values);
  void SetFloat3(const f32 *values);
  void SetValues(i32 first_element, i32 count, const f32 *values);
  i32 GetRegisterIndex();
  PC_SHADER_PARAMETER_LOCAL *GetNext();
  void SetNext(PC_SHADER_PARAMETER_LOCAL *parameter);
  PC_SHADER_PARAMETER_LOCAL *fun_007421b0();
  void SetMatrixValue(i32 first_element, const f32 *values);
  void SetElementValues(i32 index, const f32 *values);
  i32 IsBound();
  void SetClassValues(i32 first_element, i32 count, const f32 *values);
#endif
};

struct Unk_00695c30_s {
  u8 unk_00[0x14];
  i32 value; // 0x14
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00695c10
static void NuVec4Set695c10(f32 *v, f32 x, f32 y, f32 z, f32 w) {
  v[0] = x;
  v[1] = y;
  v[2] = z;
  v[3] = w;
}

// Keeps NuVec4Set695c10 alive and static until its caller is matched.
void Unk_InlineUser_00695c10(f32 *v, f32 a) { NuVec4Set695c10(v, a, a, a, a); }

// FUNCTION: LEGOBATMAN 0x00695c30
i32 Unk_00695c30_s::Get() { return value >= 0; }

struct NUNATIVETEX {
  u8 pad0[0x7c];
  i32 value; // 0x7c
};
NUNATIVETEX *NuTextureGetDimensions(i32 tex_id);

struct Unk00695c40Obj {
  u8 pad0[0x74];
  i16 tex74; // 0x74
  u8 pad76[0xb8 - 0x76];
  i32 tex[1]; // 0xb8
};

// FUNCTION: LEGOBATMAN 0x00695c40
i32 __fastcall FUN_00695c40(Unk00695c40Obj *obj, u8 layer) {
  NUNATIVETEX *tex;
  if (layer == 0 && obj->tex74 != 0) {
    tex = NuTextureGetDimensions(obj->tex74);
  } else {
    if (obj->tex[layer] == 0)
      return 0;
    tex = NuTextureGetDimensions(obj->tex[layer]);
  }
  return tex->value;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nushaderobject.cpp
// FUNCTION: LEGOBATMAN 0x00695c70
i32 PC_SHADER_PARAMETER_LOCAL::GetRegisterIndex() { return register_index; }

// TCS layout, from saga-pc nu2api/nu3d/ShaderManager.h (only the fields up
// to 0x18, which is what's written here; full size 0x4d8)
struct nushaderobject_s {
  i32 field0;                                   // 0x00
  i32 field1;                                   // 0x04
  u32 key;                                      // 0x08
  i32 field3;                                   // 0x0c
  PC_SHADER_PARAMETER_LOCAL *active_parameters; // 0x10
  i32 version;                                  // 0x14
  u32 compiled_state;                           // 0x18
};
typedef nushaderobject_s NUSHADEROBJECT;

struct nushaderobjectbase_s; // defined in unk_0069c950.cpp
typedef struct nushaderobjectbase_s NUSHADEROBJECTBASE;
void NuShaderObjectBaseCreate(NUSHADEROBJECTBASE *shader);
void NuShaderObjectBaseInit(NUSHADEROBJECTBASE *shader, const u32 *key,
                            i32 index);

struct ShaderUniformRecord {
  const char *vertex_name;   // 0x00
  const char *fragment_name; // 0x04
  u32 pad08[2];
  u32 stage_mask;     // 0x10
  i32 register_index; // 0x14
  i32 binding_scope;  // 0x18
  u8 pad1c[0x5c - 0x1c];
};
extern ShaderUniformRecord ShaderUniformRecords[118];
extern "C" PC_SHADER_PARAMETER_LOCAL *
PCShaderAllocateParameter(PC_SHADER_PARAMETER_LOCAL *base, i32 index);

struct D3DX_CONSTANT_DESCRIPTION {
  const char *name;
  i32 register_set;
  u32 register_index;
  u32 register_count;
  i32 class_kind;
  i32 type_kind;
  u32 rows;
  u32 columns;
  u32 elements;
  u32 struct_members;
  u32 bytes;
  const void *default_value;
};

struct ID3DXConstantTable {
  virtual long __stdcall v0();
  virtual long __stdcall v1();
  virtual long __stdcall v2();
  virtual long __stdcall v3();
  virtual long __stdcall v4();
  virtual long __stdcall v5();
  virtual long __stdcall GetConstantDesc(const char *handle,
                                         D3DX_CONSTANT_DESCRIPTION *desc,
                                         u32 *count);
  virtual long __stdcall v7();
  virtual long __stdcall v8();
  virtual const char *__stdcall GetConstantByName(const char *parent,
                                                  const char *name);
};

extern "C" void PCDeviceSetSamplerState(u32 stage, i32 state, u32 value);

struct Unk_00695c80_s {
  u8 unk_00[0x8];
  i32 value; // 0x8
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00695c80
i32 Unk_00695c80_s::Get() { return value; }

struct Unk_00695c90_s {
  u8 unk_00[0x8];
  i32 value; // 0x8
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x00695c90
void Unk_00695c90_s::Set(i32 v) { value = v; }

struct Unk_00695ca0_s {
  Unk_00695ca0_s *Get();
};

// FUNCTION: LEGOBATMAN 0x00695ca0
Unk_00695ca0_s *Unk_00695ca0_s::Get() { return this; }

// FUNCTION: LEGOBATMAN 0x00695cb0
i32 Unk_00695cb0(void) { return g_unk009d10c4; }

// GLOBAL: LEGOBATMAN 0x00b109d0
extern u8 g_unk00b109d0[];

// FUNCTION: LEGOBATMAN 0x00695cc0
u8 *Unk_00695cc0(void) { return g_unk00b109d0; }

// GLOBAL: LEGOBATMAN 0x029dcc08
extern i32 g_unk029dcc08;

// FUNCTION: LEGOBATMAN 0x00695cd0
i32 Unk_00695cd0(void) { return g_unk029dcc08; }

// FUNCTION: LEGOBATMAN 0x00695ce0
void Unk_00695ce0(void) {}

// FUNCTION: LEGOBATMAN 0x00695cf0
static f32 *NuColourUnpackToFloats4(u32 colour, f32 *out) {
  out[0] = (f32)(colour & 0xff) / 255.0;
  out[1] = (f32)((colour >> 8) & 0xff) / 255.0;
  out[2] = (f32)((colour >> 16) & 0xff) / 255.0;
  out[3] = (f32)(colour >> 24) / 255.0;
  return out;
}

// Keeps NuColourUnpackToFloats4 alive and static until its caller is in this
// file.
void Unk_InlineUser_00695cf0(u32 *c, f32 *o) {
  NuColourUnpackToFloats4(c[0], o);
  NuColourUnpackToFloats4(c[1], o + 4);
  NuColourUnpackToFloats4(c[2], o + 8);
}

// FUNCTION: LEGOBATMAN 0x00695d50
static f32 *NuColourUnpackToFloats(u32 colour, f32 *out, f32 alpha) {
  out[0] = (f32)(colour & 0xff) / 255.0;
  out[1] = (f32)((colour >> 8) & 0xff) / 255.0;
  out[2] = (f32)((colour >> 16) & 0xff) / 255.0;
  out[3] = alpha;
  return out;
}

// Keeps NuColourUnpackToFloats alive and static until its caller (0x6964a0) is
// in this file.
struct Unk00695d50Src {
  char pad[0xc8];
  u32 c[4];
  f32 a[4];
};
void Unk_InlineUser_00695d50(Unk00695d50Src *s) {
  f32 o[16];
  NuColourUnpackToFloats(s->c[0], o, s->a[0]);
  NuColourUnpackToFloats(s->c[1], o + 4, s->a[1]);
  NuColourUnpackToFloats(s->c[2], o + 8, s->a[2]);
  NuColourUnpackToFloats(s->c[3], o + 12, s->a[3]);
}

extern f32 g_clampMax_86f904;
extern f64 g_clampLimit_86f908;

static inline f32 ClampF32(f32 x) {
  return x < 0.0f ? 0.0f : (x > g_clampLimit_86f908 ? g_clampMax_86f904 : x);
}

// FUNCTION: LEGOBATMAN 0x00695da0
i32 Unk_00695da0(i32 a) { return a; }

// FUNCTION: LEGOBATMAN 0x00695db0
i32 ClampPositiveF32(f32 x) {
  f32 r = ClampF32(x);
  return *(i32 *)&r;
}

// FUNCTION: LEGOBATMAN 0x00695df0
// from saga-pc nu2api/nushaderobject.cpp
static void PCShaderSamplerWrap(i32 u_mode, u32 stage, i32 v_mode) {
  switch (u_mode) {
  case 1:
    PCDeviceSetSamplerState(stage, 1, 3);
    break;
  case 2:
    PCDeviceSetSamplerState(stage, 1, 2);
    break;
  case 3:
    PCDeviceSetSamplerState(stage, 1, 4);
    break;
  default:
    PCDeviceSetSamplerState(stage, 1, 1);
    break;
  }
  switch (v_mode) {
  case 1:
    PCDeviceSetSamplerState(stage, 2, 3);
    break;
  case 2:
    PCDeviceSetSamplerState(stage, 2, 2);
    break;
  case 3:
    PCDeviceSetSamplerState(stage, 2, 4);
    break;
  default:
    PCDeviceSetSamplerState(stage, 2, 1);
    break;
  }
}

// Keeps PCShaderSamplerWrap alive, emitted out-of-line with the original's
// convention, until its real caller (0x6964a0) is matched.
void Unk_InlineUser_00695df0(i32 u_mode, u32 stage, i32 v_mode) {
  PCShaderSamplerWrap(u_mode, stage, v_mode);
}

// FUNCTION: LEGOBATMAN 0x00695e70
// from saga-pc nu2api/nushaderobject.cpp
static const char *PCShaderFindConstant(ShaderUniformRecord *uniform,
                                        ID3DXConstantTable *table,
                                        const char *name, i32 stage) {
  const char *handle;
  if (name != NULL && table != NULL) {
    handle = table->GetConstantByName(NULL, name);
  } else {
    handle = NULL;
  }
  if (handle != NULL && uniform->register_index >= 0) {
    uniform->stage_mask |= stage;
  }
  return handle;
}

// FUNCTION: LEGOBATMAN 0x00695ea0
void PCShaderProbeHLSLConstants(NUSHADEROBJECT *shader,
                                ID3DXConstantTable *vertex_constants,
                                ID3DXConstantTable *pixel_constants) {
  i32 i;
  shader->active_parameters = NULL;
  for (i = 0; i < 118; ++i) {
    ShaderUniformRecord *uniform = &ShaderUniformRecords[i];
    ID3DXConstantTable *table = vertex_constants;
    const char *handle;
    i32 stage = 1;
    PC_SHADER_PARAMETER_LOCAL *parameter;
    D3DX_CONSTANT_DESCRIPTION description;
    u32 description_count;
    handle = PCShaderFindConstant(uniform, table, uniform->vertex_name, stage);
    if (handle == NULL) {
      table = pixel_constants;
      stage = 2;
      handle =
          PCShaderFindConstant(uniform, table, uniform->fragment_name, stage);
    }
    if (handle == NULL) {
      continue;
    }
    if (g_unk009d10c4 == 4 && uniform->register_index >= 0) {
      continue;
    }
    parameter =
        PCShaderAllocateParameter((PC_SHADER_PARAMETER_LOCAL *)shader, i);
    parameter->metadata =
        (parameter->metadata & 0x0fffffff) | ((u32)stage << 28);
    description_count = 1;
    table->GetConstantDesc(handle, &description, &description_count);
    if (description.type_kind == 3) {
      if (description.class_kind == 0) {
        parameter->metadata = (parameter->metadata & 0xf1ffffff) | 0x01000000;
      } else if (description.class_kind == 1) {
        parameter->metadata = (parameter->metadata & 0xf2ffffff) | 0x02000000;
      } else if (description.class_kind == 3 || description.class_kind == 2) {
        parameter->metadata = (parameter->metadata & 0xf3ffffff) | 0x03000000;
      }
    } else if (description.type_kind == 10 || description.type_kind == 11 ||
               description.type_kind == 12 || description.type_kind == 13 ||
               description.type_kind == 14) {
      parameter->metadata = (parameter->metadata & 0xf4ffffff) | 0x04000000;
    }
    parameter->register_index = (i16)description.register_index;
    parameter->register_count = (u8)description.register_count;
    parameter->array_count = (u8)description.elements;
    if ((uniform->stage_mask & 1) != 0 &&
        (description.type_kind == 10 || description.type_kind == 11 ||
         description.type_kind == 12 || description.type_kind == 13 ||
         description.type_kind == 14)) {
      parameter->register_index = (i16)(description.register_index + 0x101);
    }
    if ((g_unk009d10c4 != 4 && uniform->binding_scope != 0) ||
        uniform->register_index < 0) {
      PC_SHADER_PARAMETER_LOCAL *previous = shader->active_parameters;
      if (previous != NULL &&
          parameter->register_index > previous->register_index) {
        while (previous->next != NULL &&
               previous->next->register_index <= parameter->register_index) {
          previous = previous->next;
        }
        parameter->next = previous->next;
        previous->next = parameter;
      } else {
        parameter->next = previous;
        shader->active_parameters = parameter;
      }
    }
  }
}

// from saga-pc nu2api/nushaderobject.cpp
// FUNCTION: LEGOBATMAN 0x006960e0
void NuShaderObjectCreate(NUSHADEROBJECT *shader) {
  NuShaderObjectBaseCreate((NUSHADEROBJECTBASE *)shader);
  shader->active_parameters = 0;
  shader->compiled_state = 0;
}

// from saga-pc nu2api/nushaderobject.cpp
// FUNCTION: LEGOBATMAN 0x00696100
void NuShaderObjectInit(NUSHADEROBJECT *shader, const u32 *key, i32 index,
                        const char *vertex_source, i32 vertex_length,
                        const char *pixel_source, i32 pixel_length,
                        i32 version) {
  NuShaderObjectBaseInit((NUSHADEROBJECTBASE *)shader, key, index);
  shader->version = version;
}

// GLOBAL: LEGOBATMAN 0x009d0920
extern u32 g_unk009d0920;

// FUNCTION: LEGOBATMAN 0x00696140
u32 Unk_00696140(void) { return (g_unk009d0920 & 0x400) != 0 ? 3 : 2; }

// FUNCTION: LEGOBATMAN 0x00696160
u32 Unk_00696160(void) { return (g_unk009d0920 & 0x4000000) != 0 ? 3 : 2; }
