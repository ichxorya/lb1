// gameapi/edtools/unk_00795900.cpp: TU of unknown name between
// job_occlusion.cpp and edstring.cpp, found by its header-static copies (the
// functions after them are not matched yet).

#include "../../nu2api/numath/nuinline_unk.h"
#include "../../nu2api/numath/numtx_inline_unk.h"
#include "../../nu2api/numath/nutrig_unk.h"
#include "edtools_types.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h/
// numtx_inline_unk.h).
// FUNCTION: LEGOBATMAN 0x00795900
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00795920
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x00795960
static i32 NuAngSubInline(i32 a, i32 b);
// FUNCTION: LEGOBATMAN 0x00795980
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00795a20
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00795a30
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00795a50
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00795a70
static void NuVec4ZeroW1Inline(f32 *v);
// FUNCTION: LEGOBATMAN 0x00795a80
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x00795aa0
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x00795ac0
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x00795ae0
static f32 NuVecDotInline(f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x00795b00
static f32 NuVecMagSqrInline(f32 *v);
// FUNCTION: LEGOBATMAN 0x00795b30
static f32 NuVecMagInline(f32 *v);
// FUNCTION: LEGOBATMAN 0x00795b60
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00795bc0
static void NuVecMtxTransformInline(f32 *out, f32 *v, f32 *m);
// FUNCTION: LEGOBATMAN 0x00795bd0
static void NuMtxSetTransInline(f32 *m, f32 *v);

// FUNCTION: LEGOBATMAN 0x00795bf0
static __declspec(noinline) f32 *NuMtxGetTransInline(f32 *m) { return m + 12; }

#include "../../nu2api/numath/nuvec.h"

// TCS layout, from saga-pc nu2api/nucore/nuvuvectype.h
struct VuVec { // size 0x10

  union { // size 0xc

    struct { // size 0xc
      f32 x; // 0x0
      f32 y; // 0x4
      f32 z; // 0x8
    };

    NUVEC xyz;
  }; // 0x0

  f32 w; // 0xc
#ifdef __cplusplus
  f32 Length();
  void SetOrigin();
  void SetUnitX();
  void SetUnitY();
  void SetUnitZ();
  f32 &Component(i32 index);
  VuVec DividedBy(f32 value) const;
  VuVec &operator*=(f32 scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  VuVec &operator/=(i32 scale);
  f32 Dot(const VuVec &other) const;
#endif
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00795c00
void VuVec::SetUnitY() {
  x = 0.0f;
  y = 1.0f;
  z = 0.0f;
  w = 1.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00795c10
void VuVec::SetUnitZ() {
  x = 0.0f;
  y = 0.0f;
  z = 1.0f;
  w = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x00795c20
VuVec &VuVec::operator/=(i32 scale) { return *this *= 1.0f / scale; }

// Array of 16-byte elements at offset 0 of a class of unknown name.
struct Unk_00795c50_s {
  u8 entries[1][0x10];
  u8 *Get(i32 i);
};

// FUNCTION: LEGOBATMAN 0x00795c50
u8 *Unk_00795c50_s::Get(i32 i) { return entries[i]; }

// FUNCTION: LEGOBATMAN 0x00795c60
void Unk_00795c60(void) {}

// FUNCTION: LEGOBATMAN 0x00795c70
static void NuPrim2DAddCLR(u32 c);
// FUNCTION: LEGOBATMAN 0x00795ce0
static void NuPrim2DAddXYZInline(f32 x, f32 y, f32 z);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00795900(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[5] = (f32)NuAngSubInline(i, (i32)a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
  NuVec4ZeroW1Inline(v + 12);
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
  NuVecScaleInline(v + 8, v, a);
  v[6] = NuVecDotInline(v, v + 4);
  v[7] = NuVecMagSqrInline(v);
  v[48] = NuVecMagInline(v);
  NuMtxCopyInline(v + 32, v + 16);
  NuVecMtxTransformInline(v, v + 4, v + 8);
  NuMtxSetTransInline(v + 16, v);
  v[49] = NuMtxGetTransInline(v + 32)[0];
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_00795c70(f32 *v, i32 i) { NuPrim2DAddCLR((u32)i); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_00795ce0(f32 *v, i32 i) {
  NuPrim2DAddXYZInline(v[0], v[1], v[2]);
}

#define EDDRAW_PRIM_TRIANGLES 3

#define EDDRAW_PRIM_LINES 2

#define EDDRAW_PRIM_NONE 0

void NuPrim3DEnd(void);

extern i32 NewPrim;

#include <stddef.h>

// TCS layout, from saga-pc editor/edlevelall.h

struct Unk_00795d20_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00795d20
i32 Unk_00795d20_s::Get() { return value; }

struct Unk_00795d30_s {
  u8 unk_00[0x4];
  i32 value; // 0x4
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00795d30
i32 Unk_00795d30_s::Get() { return value; }

struct Unk_00795d40_s {
  u8 unk_00[0xc];
  i32 value; // 0xc
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00795d40
i32 Unk_00795d40_s::Get() { return value; }

// Header inline (edtools_types.h); its out-of-line copy is kept alive by
// Unk_AllocateUser at the end of this file.
// FUNCTION: LEGOBATMAN 0x00795d80
#if 0
void *MemoryBuffer::Allocate(u32 size, u32 alignment, i32 clear);
#endif

// Constructor that clears its only member.
struct Unk_00795de0_s {
  i32 value;
  Unk_00795de0_s();
};

// FUNCTION: LEGOBATMAN 0x00795de0
Unk_00795de0_s::Unk_00795de0_s() : value(0) {}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00795df0
char *EdString::GetText() {
  if (data != NULL) {
    return data + 1;
  }
  return NULL;
}

// First byte of a string that may be missing.
struct Unk_00795e00_s {
  u8 *data;
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00795e00
i32 Unk_00795e00_s::Get() {
  if (data != NULL) {
    return *data;
  }
  return 0;
}

#include <string.h>

// TCS layout, from saga-pc editor/edlevelall.cpp

// TCS layout, from saga-pc editor/edlevelall.h

struct Unk_00795e20_s {
  u8 unk_00[0x4];
  i32 value; // 0x4
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00795e20
i32 Unk_00795e20_s::Get() { return value; }

struct Unk_00795e30_s {
  u8 unk_00[0x8];
  i32 value; // 0x8
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00795e30
i32 Unk_00795e30_s::Get() { return value; }

struct Unk_00795e40_s {
  u8 unk_00[0x10];
  i32 value; // 0x10
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00795e40
i32 Unk_00795e40_s::Get() { return value; }

struct Unk_00795e50_s {
  u8 unk_00[0x14];
  i32 value; // 0x14
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00795e50
i32 Unk_00795e50_s::Get() { return value; }

struct Unk_00795e60_s {
  u8 unk_00[0x10];
  i32 value; // 0x10
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x00795e60
void Unk_00795e60_s::Set(i32 v) { value = v; }

// EdStream's destructor body again, for another derived-class destructor.
struct Unk_EdStreamDtorC : EdStream {
  ~Unk_EdStreamDtorC();
};

// FUNCTION: LEGOBATMAN 0x00795e10
Unk_EdStreamDtorC::~Unk_EdStreamDtorC() {}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00795e70
void EdStream::SetMemoryBuffer(MemoryBuffer *buffer) { memory_buffer = buffer; }

// SYNTHETIC: LEGOBATMAN 0x00795e80 EdStream::`scalar deleting destructor'

// EdStream's destructor body (sets the vptr only), as emitted for two
// derived-class destructors.
struct Unk_EdStreamDtorA : EdStream {
  ~Unk_EdStreamDtorA();
};
struct Unk_EdStreamDtorB : EdStream {
  ~Unk_EdStreamDtorB();
};

struct Unk_EdStreamDtorD : EdStream {
  ~Unk_EdStreamDtorD();
};
struct Unk_EdStreamDtorE : EdStream {
  ~Unk_EdStreamDtorE();
};

// FUNCTION: LEGOBATMAN 0x00795ea0
Unk_EdStreamDtorD::~Unk_EdStreamDtorD() {}

// FUNCTION: LEGOBATMAN 0x00795eb0
Unk_EdStreamDtorE::~Unk_EdStreamDtorE() {}

struct Unk_00795ec0_s {
  u8 unk_00[0x19c];
  i32 value; // 0x19c
  void Set();
};

// FUNCTION: LEGOBATMAN 0x00795ec0
void Unk_00795ec0_s::Set() { value = 0; }

// FUNCTION: LEGOBATMAN 0x00795ed0
Unk_EdStreamDtorA::~Unk_EdStreamDtorA() {}

struct Unk_00795ee0_s {
  u8 unk_00[0x48];
  i32 value; // 0x48
  void Set();
};

// FUNCTION: LEGOBATMAN 0x00795ee0
void Unk_00795ee0_s::Set() { value = 0; }

// FUNCTION: LEGOBATMAN 0x00795ef0
Unk_EdStreamDtorB::~Unk_EdStreamDtorB() {}

// FUNCTION: LEGOBATMAN 0x00795f00
i32 Unk_00795f00(i32 a, i32 b) { return b; }

// FUNCTION: LEGOBATMAN 0x00795f10
void Unk_00795f10(void) {}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00795f20
i32 EdStream::HasFlags(i32 mask) { return (flags & mask) != 0; }

// The pool allocator (layout as in gameapi_types.h).
struct ChainNodeB {
  ChainNodeB *next;
};
static __forceinline i32 PoolMax(i32 a, i32 b) { return a > b ? a : b; }
struct ChainOwnerB {
  i32 count;              // 0x00
  i32 peak;               // 0x04
  i32 flag8;              // 0x08
  i32 bucket_count[0x8b]; // 0x0c
  u8 pad_0x238[0x20];
  ChainNodeB *bucket[0x8b]; // 0x258
  char *Alloc(i32 size, i32 clear, i32 a3, i32 a4);
  void Unlink(char *arg, i32 unused);
  void Release(ChainNodeB *node, i32 size, char keep);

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

  // A string block with its capacity (rounded up to 32) in the first byte.
  __forceinline void AllocString(char *&out, i32 size) {
    i32 last = PoolMax(size - 1, 0);
    out = Alloc(size, 1,
                (i32) "c:\\tt\\legobatman1_clean\\batman_resub2\\gameapi"
                      "\\edlevel\\edstring.cpp",
                0x28);
    *out = (char)((last / 32 + 1) * 32);
  }
};
// GLOBAL: LEGOBATMAN 0x02a125cc
extern ChainOwnerB *g_unk02a125cc;

struct Unk_00795f40_s {
  u8 unk_00[0x30];
  i32 value; // 0x30
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00795f40
i32 Unk_00795f40_s::Get() { return value; }

// Pool delete of a 0x60-byte class.
// FUNCTION: LEGOBATMAN 0x00795fd0
void Unk_00795fd0(void *p) { g_unk02a125cc->Free(p, 0x60); }

// Empty virtual bodies of the BaseEditor vtable (0x90aca8), as members of a
// local struct.
struct Unk_BaseEditorBodies {
  const char *GetName();
  i32 ReadBlock(i32);
  void V4(i32);
  void V5(i32);
  void V6(i32);
  void V7(i32);
  void Flush();
  void Enter();
  void Exit();
  void V11(i32);
  void V12();
};

struct Unk_00796010_s {
  u8 unk_00[0x8];
  char *data; // 0x8
  char *GetText();
};

// FUNCTION: LEGOBATMAN 0x00796010
char *Unk_00796010_s::GetText() {
  if (data != NULL) {
    return data + 1;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00796020
i32 Unk_00796020(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00796030
i32 Unk_00796030(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00796040
i32 Unk_00796040(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00796050
i32 Unk_00796050(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00796060
i32 Unk_00796060(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00796070
i32 Unk_00796070(void) { return 0; }

struct ClassObject {
  void *ed_class; // 0x00
  void *object;   // 0x04
  void ClearObject();
};

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00796080
void ClassObject::ClearObject() {
  ed_class = NULL;
  object = NULL;
}

struct Unk_00796090_s {
  u8 unk_00[0x4];
  i32 value; // 0x4
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00796090
i32 Unk_00796090_s::Get() { return value != 0; }

// FUNCTION: LEGOBATMAN 0x007960d0
i32 Unk_007960d0(void) { return 0; }

// classes of unknown name (vtables 0x90aca8, 0x90ace0); their scalar deleting
// destructors are kept alive at the end of this file.
struct Unk007961a0 {
  Unk007961a0();
  virtual ~Unk007961a0() {}
  virtual void Unk1();
};
struct Unk007961e0 {
  Unk007961e0();
  virtual ~Unk007961e0() {}
  virtual void Unk1();
};

// Their destructor bodies (set the vptr only), as emitted for derived-class
// destructors.
struct Unk_007961a0DtorA : Unk007961a0 {
  ~Unk_007961a0DtorA();
};
struct Unk_007961a0DtorB : Unk007961a0 {
  ~Unk_007961a0DtorB();
};
struct Unk_007961e0DtorA : Unk007961e0 {
  ~Unk_007961e0DtorA();
};

// FUNCTION: LEGOBATMAN 0x007960e0
Unk_007961a0DtorA::~Unk_007961a0DtorA() {}

// FUNCTION: LEGOBATMAN 0x007960f0
const char *Unk_BaseEditorBodies::GetName() { return ""; }

// FUNCTION: LEGOBATMAN 0x00796100
i32 Unk_BaseEditorBodies::ReadBlock(i32) { return 0; }

// FUNCTION: LEGOBATMAN 0x00796110
void Unk_BaseEditorBodies::V4(i32) {}

// FUNCTION: LEGOBATMAN 0x00796120
void Unk_BaseEditorBodies::V5(i32) {}

// FUNCTION: LEGOBATMAN 0x00796130
void Unk_BaseEditorBodies::V6(i32) {}

// FUNCTION: LEGOBATMAN 0x00796140
void Unk_BaseEditorBodies::V7(i32) {}

// FUNCTION: LEGOBATMAN 0x00796150
void Unk_BaseEditorBodies::Flush() {}

// FUNCTION: LEGOBATMAN 0x00796160
void Unk_BaseEditorBodies::Enter() {}

// FUNCTION: LEGOBATMAN 0x00796170
void Unk_BaseEditorBodies::Exit() {}

// FUNCTION: LEGOBATMAN 0x00796180
void Unk_BaseEditorBodies::V11(i32) {}

// FUNCTION: LEGOBATMAN 0x00796190
void Unk_BaseEditorBodies::V12() {}

// TCS layout, from saga-pc editor/edlevelall.h

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc editor/edlevelall.cpp
// SYNTHETIC: LEGOBATMAN 0x007961a0 Unk007961a0::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x007961c0
Unk_007961a0DtorB::~Unk_007961a0DtorB() {}

// FUNCTION: LEGOBATMAN 0x007961d0
Unk_007961e0DtorA::~Unk_007961e0DtorA() {}

// SYNTHETIC: LEGOBATMAN 0x007961e0 Unk007961e0::`scalar deleting destructor'

struct Unk_00796200_s {
  u8 unk_00[0x8];
  i32 value; // 0x8
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00796200
i32 Unk_00796200_s::Get() { return value; }

struct Unk_00796210_s {
  u8 unk_00[0x8];
  i32 value; // 0x8
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x00796210
void Unk_00796210_s::Set(i32 v) { value = v; }

// FUNCTION: LEGOBATMAN 0x00796230
char *Placeable::GetParams() { return params.data ? params.data + 1 : NULL; }

struct Unk_00796240_s {
  u8 unk_00[0x14];
  i32 value; // 0x14
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00796240
i32 Unk_00796240_s::Get() { return value; }

struct Unk_00796250_s {
  u8 unk_00[0x6];
  i8 value; // 0x6
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00796250
i32 Unk_00796250_s::Get() { return value; }

struct Unk_00796260_s {
  u8 unk_00[0x6];
  u8 value; // 0x6
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x00796260
void Unk_00796260_s::Set(u8 v) { value = v; }

struct Unk_00796290_s {
  u8 unk_00[0x8];
  i32 value; // 0x8
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00796290
i32 Unk_00796290_s::Get() { return value; }

// Base with only a virtual destructor (vtable 0x86805c), and its destructor
// body as emitted for two derived-class destructors.
struct EdClassInterface {
  virtual ~EdClassInterface() {}
};
struct Unk_InterfaceDtorA : EdClassInterface {
  ~Unk_InterfaceDtorA();
};
struct Unk_InterfaceDtorB : EdClassInterface {
  ~Unk_InterfaceDtorB();
};

// FUNCTION: LEGOBATMAN 0x007962a0
Unk_InterfaceDtorA::~Unk_InterfaceDtorA() {}

// Pool delete of a 0x20-byte class.
// FUNCTION: LEGOBATMAN 0x007962d0
void Unk_007962d0(void *p) { g_unk02a125cc->Free(p, 0x20); }

// Empty virtual bodies of the vtable at 0x90ae1c.
struct Unk_SubSystemBodies {
  void V0();
  void V1(i32, i32, i32);
  void V2();
  void V3(i32);
  void V4(i32);
  void V5();
};

// Class whose instances are never heap-deleted: the scalar deleting destructor
// only sets the vptr.
struct EdSubSystem {
  virtual ~EdSubSystem() {}
  static void operator delete(void *) {}
};

struct Unk_00796310_s {
  u8 unk_00[0xc];
  i32 value; // 0xc
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x00796310
void Unk_00796310_s::Set(i32 v) { value = v; }

// FUNCTION: LEGOBATMAN 0x007963e0
Unk_InterfaceDtorB::~Unk_InterfaceDtorB() {}

// FUNCTION: LEGOBATMAN 0x00796400
void Unk_SubSystemBodies::V0() {}

// EdSubSystem's destructor body, as emitted for a derived-class destructor.
struct Unk_SubSystemDtor : EdSubSystem {
  ~Unk_SubSystemDtor();
};
// EdClassInterface's, for a third derived class.
struct Unk_InterfaceDtorC : EdClassInterface {
  ~Unk_InterfaceDtorC();
};

// FUNCTION: LEGOBATMAN 0x00796410
Unk_InterfaceDtorC::~Unk_InterfaceDtorC() {}

// FUNCTION: LEGOBATMAN 0x00796420
Unk_SubSystemDtor::~Unk_SubSystemDtor() {}

// FUNCTION: LEGOBATMAN 0x00796430
void Unk_00796430(void) {}

// FUNCTION: LEGOBATMAN 0x00796440
void Unk_SubSystemBodies::V1(i32, i32, i32) {}

// FUNCTION: LEGOBATMAN 0x00796450
void Unk_SubSystemBodies::V2() {}

// FUNCTION: LEGOBATMAN 0x00796460
void Unk_SubSystemBodies::V3(i32) {}

// FUNCTION: LEGOBATMAN 0x00796470
void Unk_SubSystemBodies::V4(i32) {}

// FUNCTION: LEGOBATMAN 0x00796480
void Unk_SubSystemBodies::V5() {}

// SYNTHETIC: LEGOBATMAN 0x00796490 EdSubSystem::`scalar deleting destructor'

i32 NuFileWriteInt(i32 file, i32 value);

class BaseEditor {
public:
  u32 unknown_00[3]; // 0x00: vptr + CSListLink, not modelled
  i32 id;            // 0x0c
  void Initialise(void *begin, void *finish, i32 value);
  static void WriteMetaData(i32 file, i32 type, i32 version, i32 count);
  static void WriteBeginBlock(i32 file, i32 type);
  static void WriteEndBlock(i32 file);
};

struct Unk_00796500_s {
  u8 unk_00[0x24];
  i32 value; // 0x24
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00796500
i32 Unk_00796500_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x007965a0
i32 Unk_007965a0(void) { return 0; }

struct Unk_007965b0_s {
  u8 unk_00[0x1648];
  i32 value; // 0x1648
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x007965b0
void Unk_007965b0_s::Set(u8 v) { value = v; }

struct Unk_007965c0_s {
  u8 unk_00[0x24];
  u8 value; // 0x24
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x007965c0
void Unk_007965c0_s::Set(u8 v) { value = v; }

struct Unk_007965d0_s {
  u8 unk_00[0x25];
  u8 value; // 0x25
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x007965d0
void Unk_007965d0_s::Set(u8 v) { value = v; }

struct Unk_007965e0_s {
  u8 unk_00[0x1540];
  i32 value; // 0x1540
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x007965e0
void Unk_007965e0_s::Set(i32 v) { value = v; }

struct Unk_007965f0_s {
  u8 unk_00[0x164c];
  u8 value; // 0x164c
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x007965f0
void Unk_007965f0_s::Set(u8 v) { value = v; }

struct Unk_00796600_s {
  u8 unk_00[0x30];
  i32 value; // 0x30
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00796600
i32 Unk_00796600_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00796610
void BaseEditor::Initialise(void *begin, void *finish, i32 value) {
  id = value;
}

__int64 NuFilePos(i32 file);

// GLOBAL: LEGOBATMAN 0x02a12598
extern i32 g_unk02a12598[8]; // saga BaseEditor::blockStart
// GLOBAL: LEGOBATMAN 0x02a125b8
extern i32 g_unk02a125b8; // saga BaseEditor::blockDepth

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00796620
void BaseEditor::WriteBeginBlock(i32 file, i32 type) {
  g_unk02a12598[g_unk02a125b8++] = (i32)NuFilePos(file);
  NuFileWriteInt(file, type);
  NuFileWriteInt(file, 0);
  NuFileWriteInt(file, 0);
  NuFileWriteInt(file, 0);
}

int NuFileAlign(int file, int mask);
__int64 NuFileSeek(int file, __int64 offset, int whence);

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00796670
void BaseEditor::WriteEndBlock(i32 file) {
  g_unk02a125b8--;
  NuFileAlign(file, 15);
  i32 end = (i32)NuFilePos(file);
  NuFileSeek(file, g_unk02a12598[g_unk02a125b8] + 4, 0);
  NuFileWriteInt(file, end - g_unk02a12598[g_unk02a125b8]);
  NuFileSeek(file, end, 0);
}

// FUNCTION: LEGOBATMAN 0x007966d0
void BaseEditor::WriteMetaData(i32 file, i32 type, i32 version, i32 count) {
  NuFileWriteInt(file, 1);
  NuFileWriteInt(file, type);
  NuFileWriteInt(file, version);
  NuFileWriteInt(file, count);
}

// LB1 vtable of the per-class object interface (slot = offset / 4); only the
// slots the editor loops below call are typed.
struct EdClassIfaceView {
  virtual void V0() = 0;
  virtual void V1() = 0;
  virtual void V2() = 0;
  virtual void V3() = 0;
  virtual void V4() = 0;
  virtual void V5() = 0;
  virtual void V6() = 0;
  virtual void V7() = 0;
  virtual void V8() = 0;
  virtual void V9() = 0;
  virtual void V10() = 0;
  virtual void V11() = 0;
  virtual void V12() = 0;
  virtual void V13() = 0;
  virtual void V14() = 0;
  virtual void V15() = 0;
  virtual void V16() = 0;
  virtual void V17() = 0;
  virtual void V18() = 0;
  virtual void V19(i32 a) = 0;
  virtual void V20(i32 a) = 0;
  virtual void V21(MemoryBuffer *a, MemoryBuffer *b) = 0;
  virtual void V22(MemoryBuffer *a, MemoryBuffer *b) = 0;
  virtual void V23(MemoryBuffer *a, MemoryBuffer *b) = 0;
  virtual void V24() = 0;
  virtual void V25() = 0;
};

// theRegistry class table entry (0x28 bytes in LB1).
struct EdClassView {
  u32 unk00[9];
  EdClassIfaceView *object_interface; // 0x24
};

// GLOBAL: LEGOBATMAN 0x009a930c
extern EdClassView *g_unk009a930c; // theRegistry.classes
// GLOBAL: LEGOBATMAN 0x009a9330
extern i32 g_unk009a9330; // theRegistry.class_count

// saga ClassEditor: broadcasts to every registered class interface.
struct ClassEditorView {
  void Unk796760(i32 level);
  void Unk7967b0(i32 level);
  void Unk796800();
  void Unk796840();
  void Unk796880();
  void Unk7968c0(MemoryBuffer *a, MemoryBuffer *b);
  void Unk796910(MemoryBuffer *a, MemoryBuffer *b);
  void Unk796960(MemoryBuffer *a, MemoryBuffer *b);
  void Unk7969b0();
  void Unk7969f0();
};

// Empty virtual bodies of the vtable at 0x90afc8.
struct Unk_ClassEditorBodies {
  i32 V3(i32);
  void V4(i32);
};

// FUNCTION: LEGOBATMAN 0x00796740
i32 Unk_ClassEditorBodies::V3(i32) { return 0; }

// FUNCTION: LEGOBATMAN 0x00796750
void Unk_ClassEditorBodies::V4(i32) {}

// FUNCTION: LEGOBATMAN 0x00796760
void ClassEditorView::Unk796760(i32 level) {
  i32 i;
  for (i = 0; i < g_unk009a9330; i++) {
    if (g_unk009a930c[i].object_interface != NULL) {
      g_unk009a930c[i].object_interface->V19(level);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x007967b0
void ClassEditorView::Unk7967b0(i32 level) {
  i32 i;
  for (i = 0; i < g_unk009a9330; i++) {
    if (g_unk009a930c[i].object_interface != NULL) {
      g_unk009a930c[i].object_interface->V20(level);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00796800
void ClassEditorView::Unk796800() {
  i32 i;
  for (i = 0; i < g_unk009a9330; i++) {
    if (g_unk009a930c[i].object_interface != NULL) {
      g_unk009a930c[i].object_interface->V1();
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00796840
void ClassEditorView::Unk796840() {
  i32 i;
  for (i = 0; i < g_unk009a9330; i++) {
    if (g_unk009a930c[i].object_interface != NULL) {
      g_unk009a930c[i].object_interface->V15();
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00796880
void ClassEditorView::Unk796880() {
  i32 i;
  for (i = 0; i < g_unk009a9330; i++) {
    if (g_unk009a930c[i].object_interface != NULL) {
      g_unk009a930c[i].object_interface->V16();
    }
  }
}

// FUNCTION: LEGOBATMAN 0x007968c0
void ClassEditorView::Unk7968c0(MemoryBuffer *a, MemoryBuffer *b) {
  i32 i;
  for (i = 0; i < g_unk009a9330; i++) {
    EdClassView *c = &g_unk009a930c[i];
    if (c->object_interface != NULL) {
      c->object_interface->V21(a, b);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00796910
void ClassEditorView::Unk796910(MemoryBuffer *a, MemoryBuffer *b) {
  i32 i;
  for (i = 0; i < g_unk009a9330; i++) {
    EdClassView *c = &g_unk009a930c[i];
    if (c->object_interface != NULL) {
      c->object_interface->V22(a, b);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00796960
void ClassEditorView::Unk796960(MemoryBuffer *a, MemoryBuffer *b) {
  i32 i;
  for (i = 0; i < g_unk009a9330; i++) {
    EdClassView *c = &g_unk009a930c[i];
    if (c->object_interface != NULL) {
      c->object_interface->V23(a, b);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x007969b0
void ClassEditorView::Unk7969b0() {
  i32 i;
  for (i = 0; i < g_unk009a9330; i++) {
    EdClassView *c = &g_unk009a930c[i];
    if (c->object_interface != NULL) {
      c->object_interface->V24();
    }
  }
}

// FUNCTION: LEGOBATMAN 0x007969f0
void ClassEditorView::Unk7969f0() {
  i32 i;
  for (i = 0; i < g_unk009a9330; i++) {
    EdClassView *c = &g_unk009a930c[i];
    if (c->object_interface != NULL) {
      c->object_interface->V25();
    }
  }
}

// GLOBAL: LEGOBATMAN 0x009a9224
extern f32 g_unk009a9224;
// GLOBAL: LEGOBATMAN 0x029f3d50
extern NUVEC g_unk029f3d50;

// FUNCTION: LEGOBATMAN 0x00796a30
void Unk_00796a30(f32 value) { g_unk009a9224 = value; }

// FUNCTION: LEGOBATMAN 0x00796a40
f32 Unk_00796a40(void) { return g_unk009a9224; }

// FUNCTION: LEGOBATMAN 0x00796a50
i32 Unk796a50(NUVEC *p) {
  __declspec(align(16)) NUVEC a;
  __declspec(align(16)) NUVEC d;
  f32 dist;
  i32 result = 1;

  if (g_unk009a9224 > 0.0f) {
    a = g_unk029f3d50;
    d.x = a.x - p->x;
    d.y = a.y - p->y;
    d.z = a.z - p->z;
    dist = d.x * d.x + d.y * d.y + d.z * d.z;
    if (dist > g_unk009a9224 * g_unk009a9224) {
      result = 0;
    }
  }
  return result;
}

// from saga-pc nu3d/numtl.h (attribs word at 0x40)
typedef struct numtl_s {
  u8 pad0[0x40];
  u32 alpha_mode : 4;
  u32 filter_mode : 2;
  u32 mip_mode : 2;
  u32 u_address : 2;
  u32 v_address : 2;
  u32 cull_mode : 2;
  u32 z_mode : 2;
  u32 attrib16 : 2;
  u32 attrib18 : 1;
  u32 attrib19 : 13;
} NUMTL;

NUMTL *NuMtlCreate3D(i32 count);
void NuMtlUpdate(NUMTL *mtl);

// GLOBAL: LEGOBATMAN 0x02a12590
extern NUMTL *EdDrawMtl[2];

// saga EdDrawBegin's first-use material setup; LB1 splits it off.
// FUNCTION: LEGOBATMAN 0x00796af0
void Unk796af0(void) {
  if (EdDrawMtl[0] == NULL) {
    EdDrawMtl[0] = NuMtlCreate3D(1);
    EdDrawMtl[0]->cull_mode = 2;
    EdDrawMtl[0]->alpha_mode = 1;
    NuMtlUpdate(EdDrawMtl[0]);
    EdDrawMtl[1] = NuMtlCreate3D(1);
    EdDrawMtl[1]->cull_mode = 2;
    EdDrawMtl[1]->z_mode = 3;
    EdDrawMtl[1]->alpha_mode = 1;
    NuMtlUpdate(EdDrawMtl[1]);
  }
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00796bb0
void EdDrawEnd(void) {
  if (NewPrim != EDDRAW_PRIM_NONE) {
    if (NewPrim == EDDRAW_PRIM_LINES || NewPrim == EDDRAW_PRIM_TRIANGLES) {
      NuPrim3DEnd();
    }
    NewPrim = EDDRAW_PRIM_NONE;
  }
}

#include "../../nu2api/nucore/nustring.h"
#include "../../nu2api/numath/numtx.h"
#include "../../nu2api/numath/nutrig.h"
#include "../../nu2api/numath/nuvec4.h"

char *NuStrRChr(char *s, char c);

// saga nuvec.h NUANGVEC
struct NUANGVEC {
  i32 x;
  i32 y;
  i32 z;
};

#define EDDRAW_PRIM_PENDING 1

// GLOBAL: LEGOBATMAN 0x02a125c4
extern i32 NewMtl;
// GLOBAL: LEGOBATMAN 0x02a125c8
extern NUMTX *NewMtx;

// from saga-pc editor/edlevelall.cpp (EdDrawMtx)
// FUNCTION: LEGOBATMAN 0x00796be0
void Unk00796be0(NUMTX *matrix) {
  EdDrawEnd();
  Unk796af0();
  NewPrim = EDDRAW_PRIM_PENDING;
  NewMtl = 0;
  NewMtx = matrix;
}

void Unk006f5cc0(i32 type, i32 format, NUMTL *mtl, NUMTX *mtx);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuMtxTranslate(NUMTX *m, nuvec_s *v);
void NuMtxTranslateNeg(NUMTX *m, nuvec_s *v);
void Unk00691d10(NUMTX *m, NUANGVEC *angles); // saga NuMtxSetRotateXYZVU0
void Unk00797cb0(NUMTX *matrix, f32 half_height, f32 radius, f32 top_radius,
                 i32 segments, i32 colour, i32 cap_bottom, i32 cap_top);

void NuPrimFlushCount2(void);

// FUNCTION: LEGOBATMAN 0x00796c30
void Unk00796c30(NUVEC *a, NUVEC *b, NUVEC *c, i32 *colour) {
  Unk006f5cc0(0xc, 5, EdDrawMtl[0], NewMtx);
  u32 vertex_colour = 0xffff0000;
  if (colour != NULL) {
    vertex_colour = *colour;
  }
  NuPrim2DAddCLR(vertex_colour);
  NuPrim2DAddXYZInline(a->x, a->y, a->z);
  NuPrim2DAddCLR(vertex_colour);
  NuPrim2DAddXYZInline(b->x, b->y, b->z);
  NuPrim2DAddCLR(vertex_colour);
  NuPrim2DAddXYZInline(c->x, c->y, c->z);
  NuPrimFlushCount2();
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00797910
void EdDrawPolyTri(NUVEC *a, NUVEC *b, NUVEC *c, i32 colour) {
  i32 vertex_colour = colour;
  if (NewPrim == EDDRAW_PRIM_PENDING) {
    Unk006f5cc0(0xc, 5, EdDrawMtl[NewMtl], NewMtx);
    NewPrim = EDDRAW_PRIM_TRIANGLES;
  }
  NuPrim2DAddCLR(vertex_colour);
  NuPrim2DAddXYZInline(a->x, a->y, a->z);
  NuPrim2DAddCLR(vertex_colour);
  NuPrim2DAddXYZInline(b->x, b->y, b->z);
  NuPrim2DAddCLR(vertex_colour);
  NuPrim2DAddXYZInline(c->x, c->y, c->z);
}

// saga-pc editor/edlevelall.cpp VuVec helpers
static inline void VuVecCopy(VuVec &destination, const VuVec &source) {
  destination.x = source.x;
  destination.y = source.y;
  destination.z = source.z;
  destination.w = source.w;
}

static inline void VuVecScale(VuVec &product, const VuVec &a, f32 scale) {
  product.x = a.x * scale;
  product.y = a.y * scale;
  product.z = a.z * scale;
}

static inline VuVec operator+(const VuVec &a, const VuVec &b) {
  VuVec sum;
  sum.x = a.x + b.x;
  sum.y = a.y + b.y;
  sum.z = a.z + b.z;
  return sum;
}

static inline VuVec operator-(const VuVec &a, const VuVec &b) {
  VuVec difference;
  difference.x = a.x - b.x;
  difference.y = a.y - b.y;
  difference.z = a.z - b.z;
  return difference;
}

static inline VuVec operator*(const VuVec &a, f32 scale) {
  VuVec product;
  product.x = a.x * scale;
  product.y = a.y * scale;
  product.z = a.z * scale;
  return product;
}

static inline f32 VuVecLengthSq(const VuVec &v) {
  return v.y * v.y + v.x * v.x + v.z * v.z;
}

static inline f32 VuVecLength(const VuVec &v) {
  f32 length_squared = VuVecLengthSq(v);
  return NuFsqrt(length_squared);
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00798470
void EdDrawPolyArrow(NUVEC *from, NUVEC *to, i32 segments, i32 colour,
                     f32 min_radius, f32 max_radius, f32 radius_scale,
                     f32 radius_bias) {
  __declspec(align(16)) NUMTX matrix;
  VuVec delta;
  __declspec(align(16)) NUVEC4 rotated;
  NUVEC4 position;
  NUANGVEC angles;
  f32 length;
  f32 inverse;
  f32 half_length;
  f32 radius;

  NuVecSubInline(&delta.x, &to->x, &from->x);
  length = NuFsqrt(delta.y * delta.y + delta.x * delta.x + delta.z * delta.z);
  if (length > 0.0f) {
    inverse = 1.0f / length;
    VuVecCopy(*(VuVec *)&rotated, delta * inverse);
    half_length = length * (f64)0.4f;
    radius = half_length * radius_scale + radius_bias;
    if (rotated.x == 0.0f && rotated.z == 0.0f) {
      angles.x = -0x4000;
      angles.y = 0;
    } else {
      angles.y = NuAtan2D(rotated.x, rotated.z);
      NuVecRotateY((nuvec_s *)&rotated, (nuvec_s *)&rotated, -angles.y);
      angles.x = -NuAtan2D(rotated.y, rotated.z);
    }
    angles.z = 0;
    if (radius < min_radius) {
      radius = min_radius;
    }
    if (radius > max_radius) {
      radius = max_radius;
    }
    VuVecCopy(*(VuVec *)&position, *(VuVec *)from + delta * 0.4f);
    Unk00691d10(&matrix, &angles);
    NuMtxTranslate(&matrix, (nuvec_s *)&position);
    Unk00797cb0(&matrix, half_length, radius, radius, segments, colour, 1, 0);
    NuMtxTranslateNeg(&matrix, (nuvec_s *)&position);
    VuVecCopy(*(VuVec *)&position, *(VuVec *)to - delta * 0.1f);
    NuMtxTranslate(&matrix, (nuvec_s *)&position);
    radius *= (f64)1.6f;
    half_length *= 0.25f;
    Unk00797cb0(&matrix, half_length, radius, 0.0f, segments, colour, 1, 0);
  }
}

// theClassEditor (0x009a92e0) broadcasts; 0x796910 / 0x796960 are saga's
// PreLoadInitialisation / PostLoadInitialisation (call sites in the multi-load
// pair). from saga-pc editor/edlevelall.cpp
struct LevelEditor {
  u32 unk00[10];
  i32 editor_buffer_from_front; // 0x28
  u32 unk2c;
  i32 reset_pending; // 0x30 (scene count)
  struct Scene {
    char name[0xa0];
    void *scene;    // 0xa0
    i32 active : 1; // 0xa4
    i32 editable : 1;
  } scenes[32]; // 0x34, stride 0xa8
  u32 unk1534[4];
  char save_filename[0x80];   // 0x1544
  char editor_filename[0x80]; // 0x15c4
  u32 unk1644;
  i32 multi_load_active; // 0x1648
  u8 current_led_file;   // 0x164c
  u8 unk164d[3];
  VARIPTR editor_buffer_cursor; // 0x1650
  VARIPTR editor_buffer_begin;  // 0x1654
  VARIPTR editor_buffer_end;    // 0x1658

  void BeginMultiLoad(VARIPTR *buffer, VARIPTR *buffer_end);
  void EndMultiLoad(VARIPTR *buffer, VARIPTR *buffer_end);
  void SetSaveFilename(char *name);
  void *FindScene(char *name);
  i32 FindSceneId(char *name);
  i32 IsSceneActive(void *scene);
  i32 IsEditable(i32 index);
};

// GLOBAL: LEGOBATMAN 0x009a9228
extern char *EdLevelFileExtension;
// GLOBAL: LEGOBATMAN 0x009a92e0
extern ClassEditorView theClassEditor;

// FUNCTION: LEGOBATMAN 0x007989b0
void LevelEditor::BeginMultiLoad(VARIPTR *buffer, VARIPTR *buffer_end) {
  MemoryBuffer source;
  MemoryBuffer scratch;
  source.Set(buffer, buffer_end);
  if (editor_buffer_from_front == 0) {
    editor_buffer_end = *buffer_end;
    editor_buffer_begin.addr = buffer_end->addr - 0x40000;
  }
  editor_buffer_cursor = editor_buffer_begin;
  scratch.Set(&editor_buffer_cursor, &editor_buffer_end);
  multi_load_active = 1;
  theClassEditor.Unk796910(&source, &scratch);
}

// FUNCTION: LEGOBATMAN 0x00798a50
void LevelEditor::EndMultiLoad(VARIPTR *buffer, VARIPTR *buffer_end) {
  MemoryBuffer source;
  MemoryBuffer scratch;
  source.Set(buffer, buffer_end);
  if (editor_buffer_from_front == 0) {
    editor_buffer_end = *buffer_end;
    editor_buffer_begin.addr = buffer_end->addr - 0x40000;
  }
  editor_buffer_cursor = editor_buffer_begin;
  scratch.Set(&editor_buffer_cursor, &editor_buffer_end);
  theClassEditor.Unk796960(&source, &scratch);
  multi_load_active = 0;
  current_led_file = 0xff;
}

// FUNCTION: LEGOBATMAN 0x00798af0
i32 Unk_00798af0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00798b00
void LevelEditor::SetSaveFilename(char *name) {
  if (name != NULL) {
    NuStrCpy(save_filename, name);
    NuStrCpy(editor_filename, save_filename);
    char *extension = NuStrRChr(editor_filename, '.');
    if (extension != NULL) {
      *extension = 0;
    }
    NuStrCat(editor_filename, EdLevelFileExtension);
  } else {
    save_filename[0] = 0;
    editor_filename[0] = 0;
  }
}

struct Unk_00798b60_s {
  u8 unk_00[0x30];
  i32 value; // 0x30
  void Set();
};

// FUNCTION: LEGOBATMAN 0x00798b60
void Unk_00798b60_s::Set() { value = 0; }

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00798b70
i32 LevelEditor::FindSceneId(char *name) {
  for (i32 i = 0; i < 32; i++) {
    if (NuStrICmp(scenes[i].name, name) == 0) {
      return i;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00798bb0
void *LevelEditor::FindScene(char *name) {
  for (i32 i = 0; i < reset_pending; i++) {
    if (NuStrICmp(name, scenes[i].name) == 0) {
      return scenes[i].scene;
    }
  }
  return NULL;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00798c40
i32 LevelEditor::IsSceneActive(void *scene) {
  for (i32 i = 0; i < reset_pending; i++) {
    if (scene == scenes[i].scene) {
      return scenes[i].active;
    }
  }
  return 0;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00798c90
i32 LevelEditor::IsEditable(i32 index) {
  if (index == -1) {
    return 1;
  }
  if ((u32)index <= 31 && (scenes[index].editable || !scenes[index].active)) {
    return 1;
  }
  return 0;
}

struct Unk00798d40String {
  u8 *data;
  ~Unk00798d40String();
};

// Empty virtual bodies of the vtable at 0x90b3b0.
struct Unk_Vt90b3b0Bodies {
  void V4(i32);
  void V7(i32);
};

// FUNCTION: LEGOBATMAN 0x00798d20
void Unk_Vt90b3b0Bodies::V4(i32) {}

// FUNCTION: LEGOBATMAN 0x00798d30
void Unk_Vt90b3b0Bodies::V7(i32) {}

// FUNCTION: LEGOBATMAN 0x00798d40
Unk00798d40String::~Unk00798d40String() {
  if (data != NULL)
    g_unk02a125cc->Release((ChainNodeB *)data, *data, 0);
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00798d60
void EdString::Set(const char *value) {
  if (value != NULL) {
    u32 size = NuStrLen(value) + 2;
    if (data != NULL && size > *(u8 *)data) {
      g_unk02a125cc->Release((ChainNodeB *)data, *(u8 *)data, 0);
      data = NULL;
    }
    if (data == NULL) {
      g_unk02a125cc->AllocString(data, size);
    }
    NuStrNCpy(data + 1, value, 250);
  } else if (data != NULL) {
    g_unk02a125cc->Release((ChainNodeB *)data, *(u8 *)data, 0);
    data = NULL;
  }
}

// Interface whose matrix getters (slots 6 and 8) the functions below wrap.
struct Unk_MtxSourceView {
  virtual void V0() = 0;
  virtual void V1() = 0;
  virtual void V2() = 0;
  virtual void V3() = 0;
  virtual void V4() = 0;
  virtual void V5() = 0;
  virtual void V6(NUMTX *m) = 0;
  virtual void V7() = 0;
  virtual void V8(NUMTX *m) = 0;

  void Unk798e20(VuVec *out);
  void Unk798e60(NUVEC *v);
  void Unk798e90(VuVec *out);
  void Unk798ed0(NUVEC *v);
};

// FUNCTION: LEGOBATMAN 0x00798e20
void Unk_MtxSourceView::Unk798e20(VuVec *out) {
  __declspec(align(16)) NUMTX m;
  V6(&m);
  VuVecCopy(*out, *(VuVec *)&m.m30);
}

// FUNCTION: LEGOBATMAN 0x00798e60
void Unk_MtxSourceView::Unk798e60(NUVEC *v) {
  __declspec(align(16)) NUMTX m;
  V6(&m);
  NuMtxTranslate(&m, v);
}

// FUNCTION: LEGOBATMAN 0x00798e90
void Unk_MtxSourceView::Unk798e90(VuVec *out) {
  __declspec(align(16)) NUMTX m;
  V8(&m);
  VuVecCopy(*out, *(VuVec *)&m.m30);
}

// FUNCTION: LEGOBATMAN 0x00798ed0
void Unk_MtxSourceView::Unk798ed0(NUVEC *v) {
  __declspec(align(16)) NUMTX m;
  V8(&m);
  NuMtxTranslate(&m, v);
}

// from saga-pc editor/edlevelall.cpp
struct PlaceableInterface {
  virtual void V0() = 0;
  virtual void V1() = 0;
  virtual void V2() = 0;
  virtual void V3() = 0;
  virtual void *GetNextObject(void *object) = 0;

  void *object_class; // 0x04

  Placeable *Find(char *name);
  i32 Find(char *name, Placeable **objects, i32 capacity);
  i32 DebugOutputObjects();
};

// FUNCTION: LEGOBATMAN 0x00798f00
Placeable *PlaceableInterface::Find(char *name) {
  for (Placeable *object = static_cast<Placeable *>(GetNextObject(NULL));
       object != NULL;
       object = static_cast<Placeable *>(GetNextObject(object))) {
    if (NuStrICmp(name, (char *)object->GetName()) == 0) {
      return object;
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00798f50
i32 PlaceableInterface::Find(char *name, Placeable **objects, i32 capacity) {
  Placeable *object = static_cast<Placeable *>(GetNextObject(NULL));
  i32 count = 0;
  while (object != NULL && count < capacity) {
    if (NuStrIStr((char *)object->GetName(), name) != NULL) {
      objects[count++] = object;
    }
    object = static_cast<Placeable *>(GetNextObject(object));
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x00798fc0
i32 PlaceableInterface::DebugOutputObjects() {
  void *object = GetNextObject(NULL);
  i32 count = 0;
  while (object != NULL) {
    count++;
    object = GetNextObject(object);
  }
  return count;
}

// Another constructor that clears its only member.
struct Unk_00798ff0_s {
  i32 value;
  Unk_00798ff0_s();
};

// FUNCTION: LEGOBATMAN 0x00798ff0
Unk_00798ff0_s::Unk_00798ff0_s() : value(0) {}

struct PlaceableHelper {
  struct ObjectType {
    char *name;
    PlaceableInterface *object_interface;
  };

  i32 object_type_count;       // 0x00
  i32 iteration_object_type;   // 0x04
  ObjectType object_types[16]; // 0x08

  void *GetNextObject(void *object);
  void *GetNextObject(void *object, i32 (*filter)(void *));
  Placeable *FindObject(char *name);
  Placeable *Find(char *name);
  i32 Find(char *name, Placeable **objects, i32 capacity);
  i32 IsEditorObject(ClassObject &object);
};

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00799020
Placeable *PlaceableHelper::FindObject(char *name) {
  for (i32 index = 0; index < object_type_count; index++) {
    PlaceableInterface *object_interface = object_types[index].object_interface;
    for (Placeable *object =
             static_cast<Placeable *>(object_interface->GetNextObject(NULL));
         object != NULL; object = static_cast<Placeable *>(
                             object_interface->GetNextObject(object))) {
      if (NuStrICmp((char *)object->GetName(), name) == 0) {
        return object;
      }
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x007990a0
void *PlaceableHelper::GetNextObject(void *object) {
  void *next = NULL;
  if (object == NULL) {
    iteration_object_type = 0;
  }
  if (iteration_object_type < object_type_count) {
    while (next == NULL && iteration_object_type < object_type_count) {
      next =
          object_types[iteration_object_type].object_interface->GetNextObject(
              object);
      if (next == NULL) {
        iteration_object_type++;
        object = NULL;
      }
    }
  }
  return next;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x007990e0
void *PlaceableHelper::GetNextObject(void *object, i32 (*filter)(void *)) {
  for (object = GetNextObject(object); object != NULL;
       object = GetNextObject(object)) {
    if (filter(object) != 0) {
      break;
    }
  }
  return object;
}

// FUNCTION: LEGOBATMAN 0x00799150
Placeable *PlaceableHelper::Find(char *name) {
  for (i32 index = 0; index < object_type_count; index++) {
    Placeable *object = object_types[index].object_interface->Find(name);
    if (object != NULL) {
      return object;
    }
  }
  return NULL;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00799190
i32 PlaceableHelper::Find(char *name, Placeable **objects, i32 capacity) {
  i32 count = 0;
  for (i32 index = 0; index < object_type_count; index++) {
    PlaceableInterface *object_interface = object_types[index].object_interface;
    count += object_interface->Find(name, objects + count, capacity - count);
  }
  return count;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x007991e0
i32 PlaceableHelper::IsEditorObject(ClassObject &object) {
  if (object.object != NULL) {
    for (i32 index = 0; index < object_type_count; index++) {
      if (object_types[index].object_interface->object_class ==
          object.ed_class) {
        return 1;
      }
    }
  }
  return 0;
}

// Value type ids registered by the class editor.
// GLOBAL: LEGOBATMAN 0x02a125d8
extern i32 g_unk02a125d8; // "Char"
// GLOBAL: LEGOBATMAN 0x02a125dc
extern i32 g_unk02a125dc; // "Short"
// GLOBAL: LEGOBATMAN 0x02a125e4
extern i32 g_unk02a125e4; // "Int64"
// GLOBAL: LEGOBATMAN 0x02a125e8
extern i32 g_unk02a125e8; // "Float"

// Stores an integer source value as the given member type.
// FUNCTION: LEGOBATMAN 0x007992a0
void Unk007992a0(i32 type, void *dst, i32 unused, void *src, i32 size) {
  if (type == g_unk02a125d8) {
    *(char *)dst = *(char *)src;
  } else if (type == g_unk02a125dc) {
    *(i16 *)dst = *(i16 *)src;
  } else if (type == g_unk02a125e4) {
    *(__int64 *)dst = *(i32 *)src;
  } else if (type == g_unk02a125e8) {
    *(f32 *)dst = (f32) * (i32 *)src;
  }
}

void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecRotateZ(nuvec_s *v, nuvec_s *v0, i32 a);
// LB1 draw-range test on a point (camera distance against a threshold).
i32 Unk00796a50(VuVec *point);
// EdDrawLineSegment
void Unk00796d40(NUVEC *a, NUVEC *b, i32 colour);

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00796d40
void Unk00796d40(NUVEC *a, NUVEC *b, i32 colour) {
  if (Unk796a50(a) && Unk796a50(b)) {
    if (NewPrim == EDDRAW_PRIM_PENDING) {
      Unk006f5cc0(0xe, 5, EdDrawMtl[NewMtl], NewMtx);
      NewPrim = EDDRAW_PRIM_LINES;
    }
    NuPrim2DAddCLR(colour);
    NuPrim2DAddXYZInline(a->x, a->y, a->z);
    NuPrim2DAddCLR(colour);
    NuPrim2DAddXYZInline(b->x, b->y, b->z);
  }
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00796e40
void Unk00796e40(NUVEC *position, f32 size, i32 colour) {
  if (Unk796a50(position)) {
    VuVec start;
    __declspec(align(16)) VuVec end;
    start.y = end.y = position->y;
    start.z = end.z = position->z;
    start.x = position->x - size;
    end.x = position->x + size;
    Unk00796d40(&start.xyz, &end.xyz, colour);
    start.x = end.x = position->x;
    start.y = position->y - size;
    end.y = position->y + size;
    Unk00796d40(&start.xyz, &end.xyz, colour);
    start.y = end.y = position->y;
    start.z = position->z - size;
    end.z = position->z + size;
    Unk00796d40(&start.xyz, &end.xyz, colour);
  }
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00796f20
void EdDrawLineCircleX(VuVec *centre, f32 radius, i32 colour, i32 segments) {
  if (Unk00796a50(centre)) {
    VuVec base;
    VuVec point;
    __declspec(align(16)) VuVec previous;
    i32 i;
    base.x = 0.0f;
    base.y = 0.0f;
    base.z = radius;
    VuVecCopy(point, base + *centre);
    for (i = 1; i <= segments; i++) {
      VuVecCopy(previous, point);
      NuVecRotateX(&point.xyz, &base.xyz, i * (0x10000 / segments));
      VuVecCopy(point, point + *centre);
      Unk00796d40(&previous.xyz, &point.xyz, colour);
    }
  }
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00797050
void EdDrawLineCircleY(VuVec *centre, f32 radius, i32 colour, i32 segments) {
  if (Unk00796a50(centre)) {
    VuVec base;
    VuVec point;
    __declspec(align(16)) VuVec previous;
    i32 i;
    base.x = 0.0f;
    base.y = 0.0f;
    base.z = radius;
    VuVecCopy(point, base + *centre);
    for (i = 1; i <= segments; i++) {
      VuVecCopy(previous, point);
      NuVecRotateY(&point.xyz, &base.xyz, i * (0x10000 / segments));
      VuVecCopy(point, point + *centre);
      Unk00796d40(&previous.xyz, &point.xyz, colour);
    }
  }
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00797180
void EdDrawLineCircleZ(VuVec *centre, f32 radius, i32 colour, i32 segments) {
  i32 colour_local = colour;
  if (Unk00796a50(centre)) {
    VuVec base;
    VuVec point;
    __declspec(align(16)) VuVec previous;
    i32 i;
    base.x = 0.0f;
    base.y = radius;
    base.z = 0.0f;
    VuVecCopy(point, base + *centre);
    for (i = 1; i <= segments; i++) {
      VuVecCopy(previous, point);
      NuVecRotateZ(&point.xyz, &base.xyz, i * (0x10000 / segments));
      VuVecCopy(point, point + *centre);
      Unk00796d40(&previous.xyz, &point.xyz, colour_local);
    }
  }
}

static inline void VuVecMtxTransform(VuVec &result, VuVec &v, NUMTX *matrix) {
  NuVecMtxTransform(&result.xyz, &v.xyz, (numtx_s *)matrix);
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x007972b0
void EdDrawLineArrow(NUMTX *transform, f32 size, i32 colour) {
  VuVec points[4];
  __declspec(align(16)) VuVec point;
  i32 i;
  if (Unk00796a50((VuVec *)&transform->m30)) {
    point.x = 0.0f;
    point.y = 0.0f;
    point.z = -size;
    point.w = 0.0f;
    VuVecCopy(points[0], point);
    point.x = 0.0f;
    point.y = 0.0f;
    point.z = size;
    point.w = 0.0f;
    VuVecCopy(points[1], point);
    point.x = size * 0.5f;
    point.y = 0.0f;
    point.z = 0.0f;
    point.w = 0.0f;
    VuVecCopy(points[2], point);
    point.x = -size * 0.5f;
    point.y = 0.0f;
    point.z = 0.0f;
    point.w = 0.0f;
    VuVecCopy(points[3], point);
    for (i = 0; i < 4; i++) {
      VuVecMtxTransform(points[i], points[i], transform);
    }
    Unk00796d40(&points[0].xyz, &points[1].xyz, colour);
    Unk00796d40(&points[1].xyz, &points[2].xyz, colour);
    Unk00796d40(&points[1].xyz, &points[3].xyz, colour);
    Unk00796d40(&points[2].xyz, &points[3].xyz, colour);
  }
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x007973b0
void EdDrawLineCube(NUMTX *transform, f32 size, i32 colour) {
  VuVec points[9];
  __declspec(align(16)) VuVec point;
  i32 i;
  if (Unk00796a50((VuVec *)&transform->m30)) {
    point.x = size;
    point.y = size;
    point.z = -size;
    point.w = 0.0f;
    VuVecCopy(points[0], point);
    point.x = size;
    point.y = size;
    point.z = size;
    point.w = 0.0f;
    VuVecCopy(points[1], point);
    point.x = -size;
    point.y = size;
    point.z = size;
    point.w = 0.0f;
    VuVecCopy(points[2], point);
    point.x = -size;
    point.y = size;
    point.z = -size;
    point.w = 0.0f;
    VuVecCopy(points[3], point);
    point.x = size;
    point.y = -size;
    point.z = -size;
    point.w = 0.0f;
    VuVecCopy(points[4], point);
    point.x = size;
    point.y = -size;
    point.z = size;
    point.w = 0.0f;
    VuVecCopy(points[5], point);
    point.x = -size;
    point.y = -size;
    point.z = size;
    point.w = 0.0f;
    VuVecCopy(points[6], point);
    point.x = -size;
    point.y = -size;
    point.z = -size;
    point.w = 0.0f;
    VuVecCopy(points[7], point);
    point.x = 0.0f;
    point.y = 0.0f;
    point.z = size;
    point.w = 0.0f;
    VuVecCopy(points[8], point);
    for (i = 0; i < 9; i++) {
      VuVecMtxTransform(points[i], points[i], transform);
    }
    Unk00796d40(&points[0].xyz, &points[1].xyz, colour);
    Unk00796d40(&points[1].xyz, &points[2].xyz, colour);
    Unk00796d40(&points[2].xyz, &points[3].xyz, colour);
    Unk00796d40(&points[3].xyz, &points[0].xyz, colour);
    Unk00796d40(&points[0].xyz, &points[2].xyz, colour);
    Unk00796d40(&points[1].xyz, &points[3].xyz, colour);
    Unk00796d40(&points[4].xyz, &points[5].xyz, colour);
    Unk00796d40(&points[5].xyz, &points[6].xyz, colour);
    Unk00796d40(&points[6].xyz, &points[7].xyz, colour);
    Unk00796d40(&points[7].xyz, &points[4].xyz, colour);
    Unk00796d40(&points[0].xyz, &points[4].xyz, colour);
    Unk00796d40(&points[1].xyz, &points[5].xyz, colour);
    Unk00796d40(&points[2].xyz, &points[6].xyz, colour);
    Unk00796d40(&points[3].xyz, &points[7].xyz, colour);
    Unk00796d40(&points[5].xyz, &points[8].xyz, colour);
    Unk00796d40(&points[6].xyz, &points[8].xyz, colour);
  }
}

static inline VuVec VuVecMake(f32 x, f32 y, f32 z, f32 w) {
  VuVec v;
  v.x = x;
  v.y = y;
  v.z = z;
  v.w = w;
  return v;
}

// from saga-pc editor/edlevelall.cpp _EdDrawLineSphere
// FUNCTION: LEGOBATMAN 0x00797690
void EdDrawLineSphere(NUVEC *center, f32 radius, f32 scale, i32 colour) {
  NUVEC *center_local = center;
  VuVec first;
  __declspec(align(16)) VuVec second;
  f64 radius_squared;
  f32 first_radius;
  f32 second_radius;
  f32 first_height;
  f32 second_height;
  i32 latitude;
  i32 angle;
  f32 cosine;
  f32 sine;
  if (Unk796a50(center_local)) {
    radius_squared = radius * radius;
    for (latitude = 0; latitude < 8; latitude++) {
      if (latitude < 4) {
        first_radius = NuSinApprox(latitude * 0x1000) * radius;
      } else {
        first_radius = NuSinApprox((8 - latitude) * 0x1000) * radius;
      }
      if (latitude < 3) {
        second_radius = NuSinApprox((latitude + 1) * 0x1000) * radius;
      } else {
        second_radius = NuSinApprox((7 - latitude) * 0x1000) * radius;
      }
      first_height =
          NuFsqrt((f32)(radius_squared - first_radius * first_radius)) * scale;
      second_height =
          NuFsqrt((f32)(radius_squared - second_radius * second_radius)) *
          scale;
      if (latitude > 4) {
        first_height = -first_height;
      }
      if (latitude > 3) {
        second_height = -second_height;
      }
      first_height += center_local->y;
      second_height += center_local->y;
      for (angle = 0; angle < 0x10000; angle += 0x2000) {
        cosine = NuCosApprox(angle);
        sine = NuSinApprox(angle);
        VuVecCopy(first,
                  VuVecMake(center_local->x + first_radius * cosine,
                            first_height, center_local->z + first_radius * sine,
                            1.0f));
        VuVecCopy(second,
                  VuVecMake(center_local->x + second_radius * cosine,
                            second_height,
                            center_local->z + second_radius * sine, 1.0f));
        Unk00796d40(&first.xyz, &second.xyz, colour);
        if (latitude != 0) {
          VuVecCopy(
              second,
              VuVecMake(
                  center_local->x + first_radius * NuCosApprox(angle + 0x2000),
                  first_height,
                  center_local->z + first_radius * NuSinApprox(angle + 0x2000),
                  1.0f));
          Unk00796d40(&first.xyz, &second.xyz, colour);
        }
      }
    }
  }
}

static inline i32 VuAngleDifference(i32 from, i32 to) {
  i32 difference = (from - to) & 0xffff;
  if (difference >= 0x8000) {
    difference -= 0x10000;
  }
  return difference;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00797a30
void EdDrawPolySector(NUVEC *center, f32 radius, i32 axis, i32 first_angle,
                      i32 last_angle, i32 colour, i32 segments) {
  __declspec(align(16)) VuVec first;
  __declspec(align(16)) VuVec second;
  i32 step;
  i32 angle;
  i32 remaining;
  if (segments == 0) {
    segments = 16;
  }
  step = 0x10000 / segments;
  if (first_angle < last_angle) {
    remaining = VuAngleDifference(last_angle, first_angle);
    angle = first_angle;
  } else {
    remaining = VuAngleDifference(first_angle, last_angle);
    angle = last_angle;
  }
  if (remaining <= 0) {
    return;
  }
  do {
    i32 delta;
    if (remaining > step) {
      delta = step;
      remaining -= step;
    } else {
      delta = remaining;
      remaining = 0;
    }
    i32 next_angle = angle + delta;
    switch (axis) {
    case 1:
      first.SetUnitZ();
      VuVecScale(first, first, -radius);
      NuVecRotateY(&first.xyz, &first.xyz, -angle);
      second.SetUnitZ();
      VuVecScale(second, second, -radius);
      NuVecRotateY(&second.xyz, &second.xyz, -next_angle);
      break;
    case 2:
      first.SetUnitY();
      VuVecScale(first, first, radius);
      NuVecRotateZ(&first.xyz, &first.xyz, -angle);
      second.SetUnitY();
      VuVecScale(second, second, radius);
      NuVecRotateZ(&second.xyz, &second.xyz, -next_angle);
      break;
    case 0:
      first.SetUnitZ();
      VuVecScale(first, first, radius);
      NuVecRotateX(&first.xyz, &first.xyz, -angle);
      second.SetUnitZ();
      VuVecScale(second, second, radius);
      NuVecRotateX(&second.xyz, &second.xyz, -next_angle);
      break;
    }
    first.x += center->x;
    first.y += center->y;
    first.z += center->z;
    second.x += center->x;
    second.y += center->y;
    second.z += center->z;
    EdDrawPolyTri(center, &first.xyz, &second.xyz, colour);
    angle = next_angle;
  } while (remaining > 0);
}

void NuPrimFlushCount2(void);

#define VUSET(d, e)                                                            \
  {                                                                            \
    VuVec t_ = e;                                                              \
    VuVecCopy(d, t_);                                                          \
  }

// from saga-pc editor/edlevelall.cpp EdDrawPolyCylinder
// STUB: LEGOBATMAN 0x00797cb0
void Unk00797cb0(NUMTX *matrix, f32 half_height, f32 radius, f32 top_radius,
                 i32 segments, u32 colour, i32 cap_bottom, i32 cap_top) {
  VuVec a;
  __declspec(align(16)) VuVec b;
  VuVec c;
  f32 scale = top_radius / radius;
  u32 dark = ((((colour >> 16) & 0xff) * 0xdc00) & 0xff0000) |
             ((((colour & 0xff) * 0xdc) >> 8) & 0xff) |
             ((((colour >> 8) & 0xff) * 0xdc) & 0xff00) | (colour & 0xff000000);
  u32 tri_colour = 0;
  f32 s0;
  f32 c0;
  f32 s1;
  f32 c1;
  f32 s2;
  f32 c2;
  f32 top_s;
  f32 top_c;
  i32 i;
  i32 count;

  if (NewPrim != EDDRAW_PRIM_NONE) {
    if (NewPrim == EDDRAW_PRIM_LINES || NewPrim == EDDRAW_PRIM_TRIANGLES) {
      NuPrimFlushCount2();
    }
    NewPrim = EDDRAW_PRIM_NONE;
  }
  Unk796af0();
  NewPrim = EDDRAW_PRIM_PENDING;
  NewMtl = 0;
  NewMtx = matrix;
  s0 = NuSinApprox(0) * radius;
  c0 = NuCosApprox(0) * radius;
  for (i = 0; i < segments; i++) {
    i32 angle;
    tri_colour = (i & 1) ? dark : colour;
    angle = ((i + 1) << 16) / segments;
    s1 = NuSinApprox(angle) * radius;
    c1 = NuCosApprox(angle) * radius;
    top_s = s0 * scale;
    top_c = c0 * scale;
    VUSET(a, VuVecMake(top_s, top_c, half_height, 1.0f));
    VUSET(b, VuVecMake(s1 * scale, c1 * scale, half_height, 1.0f));
    VUSET(c, VuVecMake(s1, c1, -half_height, 1.0f));
    EdDrawPolyTri(&a.xyz, &b.xyz, &c.xyz, tri_colour);
    VUSET(a, VuVecMake(top_s, top_c, half_height, 1.0f));
    VUSET(b, VuVecMake(s1, c1, -half_height, 1.0f));
    VUSET(c, VuVecMake(s0, c0, -half_height, 1.0f));
    EdDrawPolyTri(&a.xyz, &b.xyz, &c.xyz, tri_colour);
    s0 = s1;
    c0 = c1;
  }
  if (cap_bottom != 0 || cap_top != 0) {
    i32 angle = 0x10000 / segments;
    s0 = NuSinApprox(0) * radius;
    c0 = NuCosApprox(0) * radius;
    s1 = NuSinApprox(angle) * radius;
    c1 = NuCosApprox(angle) * radius;
    for (count = segments - 2, i = 0x20000; count > 0; count--, i += 0x10000) {
      angle = i / segments;
      s2 = NuSinApprox(angle) * radius;
      c2 = NuCosApprox(angle) * radius;
      if (cap_top != 0) {
        VUSET(a, VuVecMake(s0 * scale, c0 * scale, half_height, 1.0f));
        VUSET(b, VuVecMake(s2 * scale, c2 * scale, half_height, 1.0f));
        VUSET(c, VuVecMake(s1 * scale, c1 * scale, half_height, 1.0f));
        EdDrawPolyTri(&a.xyz, &b.xyz, &c.xyz, tri_colour);
      }
      if (cap_bottom != 0) {
        VUSET(a, VuVecMake(s0, c0, -half_height, 1.0f));
        VUSET(b, VuVecMake(s1, c1, -half_height, 1.0f));
        VUSET(c, VuVecMake(s2, c2, -half_height, 1.0f));
        EdDrawPolyTri(&a.xyz, &b.xyz, &c.xyz, tri_colour);
      }
      s1 = s2;
      c1 = c2;
    }
  }
  if (NewPrim != EDDRAW_PRIM_NONE) {
    if (NewPrim == EDDRAW_PRIM_LINES || NewPrim == EDDRAW_PRIM_TRIANGLES) {
      NuPrimFlushCount2();
    }
    NewPrim = EDDRAW_PRIM_NONE;
  }
  Unk796af0();
  NewPrim = EDDRAW_PRIM_PENDING;
  NewMtl = 0;
  NewMtx = 0;
}

// Declared here as in unk_0079e2d0.cpp.
class BaseThing {
public:
  virtual ~BaseThing();
  u32 unknown_04;
  u32 flags;
  i32 timed;
};

// Destructor of a BaseThing with a member of the 0x90ace0 interface.
struct __declspec(novtable) Unk_007989a0_s : BaseThing {
  Unk007961e0 member; // 0x10
  ~Unk_007989a0_s();
};

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x007987b0
void EdDrawPolyAxis(NUMTX *transform, f32 size, i32 opacity) {
  NUVEC *origin = (NUVEC *)&transform->m30;
  __declspec(align(16)) VuVec tip;
  tip.x = transform->m00 * size;
  tip.y = transform->m01 * size;
  tip.z = transform->m02 * size;
  VuVecCopy(tip, *(VuVec *)origin + tip);
  EdDrawPolyArrow(origin, &tip.xyz, 8, ((opacity & 0xff) | 0xff000000),
                  size * (f64)0.02f, size * (f64)0.02f, 0.02f, 0.0f);
  {
    VuVec axis;
    axis.x = transform->m10 * size;
    axis.y = transform->m11 * size;
    axis.z = transform->m12 * size;
    VuVecCopy(tip, *(VuVec *)origin + axis);
    EdDrawPolyArrow(origin, &tip.xyz, 8, (((opacity & 0xff) << 8) | 0xff000000),
                    size * (f64)0.02f, size * (f64)0.02f, 0.02f, 0.0f);
  }
  {
    VuVec axis;
    axis.x = transform->m20 * size;
    axis.y = transform->m21 * size;
    axis.z = transform->m22 * size;
    VuVecCopy(tip, *(VuVec *)origin + axis);
    EdDrawPolyArrow(origin, &tip.xyz, 8,
                    (((opacity & 0xff) << 16) | 0xff000000), size * (f64)0.02f,
                    size * (f64)0.02f, 0.02f, 0.0f);
  }
}

// FUNCTION: LEGOBATMAN 0x007989a0
Unk_007989a0_s::~Unk_007989a0_s() {}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x007981e0
void EdDrawPolyCylinderEx(VuVec *start, VuVec *end, i32 sides, i32 colour,
                          i32 cap_colour, f32 radius, f32 limit, f32 offset) {
  __declspec(align(16)) NUMTX transform;
  VuVec direction;
  VuVec center;
  NUANGVEC angles;
  f32 length;
  f32 inverse_length;
  f32 half_length;
  f32 first_radius;
  f32 second_radius;
  VuVecCopy(direction, *end - *start);
  length = VuVecLength(direction);
  if (length > 0.0f) {
    NuVecScaleInline(&direction.x, &direction.x, 1.0f / length);
    if (direction.x == 0.0f && direction.z == 0.0f) {
      angles.x = 0x2000;
      angles.y = 0;
    } else {
      angles.y = NuAtan2D(direction.x, direction.z);
      NuVecRotateY(&direction.xyz, &direction.xyz, -angles.y);
      angles.x = -NuAtan2D(direction.y, direction.z);
    }
    angles.z = 0;
    VuVecCopy(center, (*end + *start) * 0.5f);
    Unk00691d10(&transform, &angles);
    NuMtxTranslate(&transform, &center.xyz);
    half_length = length * 0.5f;
    first_radius = radius * half_length;
    second_radius = first_radius * 0.1f;
    if (limit > first_radius) {
      first_radius = limit;
    }
    if (first_radius > offset) {
      first_radius = offset;
    }
    if (limit > second_radius) {
      second_radius = limit;
    }
    if (second_radius > offset) {
      second_radius = offset;
    }
    Unk00797cb0(&transform, half_length, first_radius, second_radius, sides,
                colour, 1, 1);
  }
}

#pragma auto_inline(off)
void Unk_SubSystemUser() { delete new EdSubSystem; }

// Keeps MemoryBuffer::Allocate(u32, u32, i32) (inline in edtools_types.h)
// alive as an out-of-line copy in this TU.
void *Unk_AllocateUser(MemoryBuffer *buffer, u32 size, u32 alignment,
                       i32 clear) {
  return buffer->Allocate(size, alignment, clear);
}
#pragma auto_inline()

// keep-alive for EdStream's vtable (scalar deleting destructor at 0x795e80)
#pragma auto_inline(off)
struct Unk_StreamUser : EdStream {
  Unk_StreamUser(MemoryBuffer *buffer) : EdStream(buffer, buffer) {}
  i32 Eat(i32, i32) { return 0; }
  i32 SerialiseBuffer(void *, i32, i32) { return 0; }
  i32 SerialiseString(char *, i32) { return 0; }
  i32 SerialiseString(char **) { return 0; }
  i32 SerialiseString(char **, i32) { return 0; }
  char const *BeginBlock(char const *) { return 0; }
  void EndBlock() {}
};
void Unk_StreamUserFn(MemoryBuffer *buffer) {
  delete new Unk_StreamUser(buffer);
}

Unk007961a0::Unk007961a0() {}
Unk007961e0::Unk007961e0() {}
void Unk_DtorUsers() {
  delete new Unk007961a0;
  delete new Unk007961e0;
}
#pragma auto_inline()
