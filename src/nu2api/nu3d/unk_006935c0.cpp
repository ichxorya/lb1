// nu2api/nu3d/unk_006935c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nucore/numem.h"
#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x006935c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_006935c0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// TCS layout, from saga-pc nu2api/nu3d/ShaderObjectKey.h
struct PC_SHADER_KEY_VERTEX {
  u8 bytes[4];
  PC_SHADER_KEY_VERTEX(i32 vertex_flags);
};

class PC_SHADER_MATERIAL_FILTER {
public:
  struct Desc {
    u8 pad0[0x13c];
    u32 flags13c;
    u8 pad140[0x74];
    u8 flags1b4;
    u8 pad1b5[3];
    u32 flags1b8;
    u32 flags1bc;
  };
  Desc *desc;
  u32 pad4;
  i32 count;
  u32 padc;
  u8 filtered;
  u8 flag11;
  u8 flag12;
  u8 flag13;
  u8 flag14;
  u8 flag15;
  u8 flag16;
  u8 flag17;

  // Force-inlined copies of the layer tests GetVertexFlags expands.
  __forceinline bool LayerPresent(i32 layer) {
    switch (layer) {
    case 0:
      return true;
    case 1:
      return (desc->flags1b8 & 0x40) && ((u8 *)desc)[0x44] != 0xff;
    case 2:
      return (desc->flags1b8 & 0x80) && ((u8 *)desc)[0x45] != 0xff;
    case 3:
      return (desc->flags1b8 & 0x100) && ((u8 *)desc)[0x46] != 0xff;
    default:
      return false;
    }
  }
  __forceinline bool LayerUsed(i32 layer) {
    if (layer != 0 && count <= 1)
      return false;
    if (filtered)
      return LayerPresent(layer) && layer == 0 && (desc->flags1b4 & 1);
    return LayerPresent(layer);
  }
  __forceinline bool EnoughLayers(i32 layer) {
    if (filtered && (desc->flags1b4 & 0xf) == 0)
      return false;
    return LayerUsed(layer) && (i32)((desc->flags13c >> 9) & 3) >= layer;
  }
  __forceinline bool LayerVertexFlag8(i32 layer) {
    if ((filtered && (desc->flags1b4 & 0xf) == 0) || layer != 0)
      return false;
    return (desc->flags13c >> 8) & 1 ? true : false;
  }
  u32 GetVertexFlags();
  bool HasLayerVertexFlag8(i32 layer);
  struct LayerWord {
    u32 flags;
    u32 flags4;
  };
  LayerWord GetLayerWord();

  bool UnfilteredHasLayer(i32 layer);
  __declspec(noinline) bool HasLayer(i32 layer);
  i32 HasEnoughLayers(i32 layer);
  i32 Unk_00693840();
  i32 Unk_00693890();
  i32 Unk_006938a0();
  i32 Unk_006938b0();
  i32 Unk_006938c0();
  i32 Unk_00693a50();
};

// FUNCTION: LEGOBATMAN 0x006935e0
bool PC_SHADER_MATERIAL_FILTER::HasLayerVertexFlag8(i32 layer) {
  if ((filtered && (desc->flags1b4 & 0xf) == 0) || layer != 0)
    return false;
  u32 flag8 = (desc->flags13c >> 8) & 1;
  return flag8;
}

// FUNCTION: LEGOBATMAN 0x00693610
bool PC_SHADER_MATERIAL_FILTER::HasLayer(i32 layer) {
  if (layer != 0 && count <= 1)
    return false;
  bool r = UnfilteredHasLayer(layer);
  if (filtered)
    return r && (layer == 0 ? desc->flags1b4 & 1 : 0);
  return r;
}

// FUNCTION: LEGOBATMAN 0x00693660
i32 PC_SHADER_MATERIAL_FILTER::HasEnoughLayers(i32 layer) {
  if (filtered && (desc->flags1b4 & 0xf) == 0) {
    return 0;
  }
  if (HasLayer(layer) && (i32)((desc->flags13c >> 9) & 3) >= layer) {
    return 1;
  }
  return 0;
}

// STUB: LEGOBATMAN 0x006936b0
u32 PC_SHADER_MATERIAL_FILTER::GetVertexFlags() {
  u32 v = desc->flags13c;
  u32 result = 0;
  if ((u8)(v >> 18) & 1)
    result = 1;
  u32 colour0 = (v >> 16) & 1;
  if ((colour0 || (v & 0x20000)) && !(v & 0x400000))
    result |= 2;
  if (EnoughLayers(1))
    result |= 4;
  if (EnoughLayers(2))
    result |= 8;
  if (EnoughLayers(3))
    result |= 0x10;
  if ((colour0 || (v & 0x20000)) && (v & 0x400000))
    result |= 0x40;
  if ((u8)(v >> 19) & 1)
    result |= 0x80;
  if ((u8)(v >> 24) & 1)
    result |= 0x100;
  if ((u8)(v >> 25) & 1)
    result |= 0x400;
  if (!filtered && !flag16 && (u8)(desc->flags1b8 >> 31))
    result |= 0x800;
  if (LayerVertexFlag8(0))
    result |= 0x1000;
  return result;
}

struct Unk_00693830_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00693830
i32 Unk_00693830_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00693840
i32 PC_SHADER_MATERIAL_FILTER::Unk_00693840() { return filtered != 0; }

// FUNCTION: LEGOBATMAN 0x00693850
u8 Unk_00693850(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00693880
u8 Unk_00693880(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00693890
i32 PC_SHADER_MATERIAL_FILTER::Unk_00693890() { return flag12 != 0; }

// FUNCTION: LEGOBATMAN 0x006938a0
i32 PC_SHADER_MATERIAL_FILTER::Unk_006938a0() { return flag14 != 0; }

// FUNCTION: LEGOBATMAN 0x006938b0
i32 PC_SHADER_MATERIAL_FILTER::Unk_006938b0() { return flag13 != 0; }

// FUNCTION: LEGOBATMAN 0x006938c0
i32 PC_SHADER_MATERIAL_FILTER::Unk_006938c0() { return flag17 != 0; }

// FUNCTION: LEGOBATMAN 0x00693a50
i32 PC_SHADER_MATERIAL_FILTER::Unk_00693a50() {
  return (desc->flags1bc >> 11) & 1;
}

// FUNCTION: LEGOBATMAN 0x00693a60
PC_SHADER_MATERIAL_FILTER::LayerWord PC_SHADER_MATERIAL_FILTER::GetLayerWord() {
  LayerWord layers;
  if (filtered) {
    memset(&layers, 0, sizeof(layers));
    layers.flags |= 0x1000;
  } else {
    memcpy(&layers, &desc->flags1b8, sizeof(layers));
    layers.flags &= ~0x1c0;
    layers.flags4 &= ~0x400000;
  }
  return layers;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/ShaderObjectKey.cpp
// FUNCTION: LEGOBATMAN 0x00693ac0
PC_SHADER_KEY_VERTEX::PC_SHADER_KEY_VERTEX(i32 vertex_flags) {
  bytes[0] = vertex_flags;
  bytes[1] = vertex_flags >> 8;
  bytes[2] = vertex_flags >> 16;
  bytes[3] = vertex_flags >> 24;
}

#include <string.h>

// TCS layout, from saga-pc nu2api/nu3d/ShaderObjectKey.h
class PC_SHADER_KEY_BYTES {
public:
  u8 bytes[104];
  PC_SHADER_KEY_BYTES();
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/ShaderObjectKey.cpp
// FUNCTION: LEGOBATMAN 0x00693af0
PC_SHADER_KEY_BYTES::PC_SHADER_KEY_BYTES() { memset(this, 0, sizeof(*this)); }

extern u32 ShaderProgramHashPC[4];

extern "C" u8 NuShaderKeyHash[16];

class CRC16 {
public:
  static u32 hash(const unsigned char *, i32);
  static u32 hashInverse(const unsigned char *, i32);
};
extern u32 g_unk0099a98c;
extern u32 g_unk0099a990;

struct Unk693b10Key {
  u32 w0;
  u8 b4[8];
  u32 wc;
  u32 w10;
  u8 b14;
  u8 pad15[0x68 - 0x15];
};

// FUNCTION: LEGOBATMAN 0x00693b10
void FUN_00693b10(u32 *out, u32 a, u32 b) {
  u32 tmp[2];
  Unk693b10Key key;
  memset(&key, 0, sizeof(key));
  key.wc = g_unk0099a98c;
  key.w10 = g_unk0099a990;
  tmp[0] = a;
  key.b14 = 1;
  tmp[1] = b;
  NuMemCpy(key.b4, tmp, 8);
  *out = (i16)CRC16::hashInverse((const unsigned char *)&key, 0x68) << 16;
  *out |= (u16)CRC16::hash((const unsigned char *)&key, 0x68);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/ShaderObjectKey.cpp
// FUNCTION: LEGOBATMAN 0x00693bb0
extern "C" void NuShaderObjectKeySetUberShaderHash(const u8 *hash) {
  if (hash == NULL) {
    hash = NuShaderKeyHash;
  }
  for (i32 i = 0; i < 16; i++) {
    reinterpret_cast<u8 *>(ShaderProgramHashPC)[i] = hash[i];
  }
}
