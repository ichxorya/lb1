// batman/unk_00514340.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00514520
static __declspec(noinline) void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x005145a0
static void NuMtxSetTransInline(f32 *m, f32 *v);

// FUNCTION: LEGOBATMAN 0x00514340
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00514360
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00514420
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00514440
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00514460
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00514490
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x005144c0
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x005144f0
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00514340(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_00514340(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_00514490(f32 *v) {
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_005145a0(f32 *v, i32 i) {
  NuMtxSetTransInline(v + 16, v);
}

struct FloatAt8 {
  char pad0[4];
  i32 count;
  f32 value;
  char pad1[0x14 - 0xc];
  f32 ratio_a;
  f32 ratio_b;
  char pad2[4];
  i32 index;
  f32 GetValue();
  void SetIndex(i32 idx, i32 update_ratio);
};

struct __declspec(align(16)) Vec3At514820 {
  f32 x, y, z;
  Vec3At514820 Add(const Vec3At514820 &o);
};

// FUNCTION: LEGOBATMAN 0x005145f0
static void NuMtxMulInline(f32 *dst, f32 *a, f32 *b) {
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

// Keeps NuMtxMulInline alive and static until its caller (0x00516e90) is in
// this file.
void Unk_InlineUser_005145f0(f32 *d, f32 *a, f32 *b) {
  NuMtxMulInline(d, a, b);
  NuMtxMulInline(a, b, d);
}

// FUNCTION: LEGOBATMAN 0x00514820
Vec3At514820 Vec3At514820::Add(const Vec3At514820 &o) {
  Vec3At514820 r;
  r.x = o.x + x;
  r.y = o.y + y;
  r.z = o.z + z;
  return r;
}

extern f32 SeekValF(f32 current, f32 target, f32 rate);
extern const f32 g_c85caec;

struct SeekSixAt514880 {
  f32 cur[6];
  f32 tgt[6];
  i32 best;
  void Update(f32 dt);
};

struct Unk_00514860_s {
  u8 unk_00[0x230];
  i32 value; // 0x230
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x00514860
void Unk_00514860_s::Set(i32 v) { value = v; }

struct Unk_00514870_s {
  u8 unk_00[0x338];
  f32 value; // 0x338
  f32 Get();
};

// FUNCTION: LEGOBATMAN 0x00514870
f32 Unk_00514870_s::Get() { return value; }

// STUB: LEGOBATMAN 0x00514880
void SeekSixAt514880::Update(f32 dt) {
  f32 bestVal = 0.0f;
  f32 diff;
  i32 i;
  dt = dt * 100.0;
  best = 0;
  for (i = 0; i < 6; i++) {
    diff = SeekValF(cur[i], tgt[i], dt);
    cur[i] = diff;
    diff = diff - tgt[i];
    f32 mag;
    if ((mag = NuFabs(diff)) < g_c85caec) {
      tgt[i] = NuRandFloat();
    }
    if (cur[i] > bestVal) {
      best = i;
      bestVal = cur[i];
    }
  }
}

struct Unk_00514950_s {
  u8 unk_00[0x30];
  i32 value; // 0x30
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00514950
i32 Unk_00514950_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00514960
i32 Unk_00514960(void) { return 6; }

struct Unk_00514970_s {
  f32 Get(i32 idx);
};

// FUNCTION: LEGOBATMAN 0x00514970
f32 Unk_00514970_s::Get(i32 idx) { return ((f32 *)this)[idx]; }

struct Unk_005149e0_s {
  i32 *values; // 0x0
  i32 Get(i32 idx);
};

// FUNCTION: LEGOBATMAN 0x005149e0
i32 Unk_005149e0_s::Get(i32 idx) { return values[idx]; }

// FUNCTION: LEGOBATMAN 0x005149f0
void FloatAt8::SetIndex(i32 idx, i32 update_ratio) {
  i32 n, c;
  f32 ratio;
  if (idx >= 0) {
    n = count;
    index = idx;
    if (n - 1 < idx) {
      c = n - 1;
    } else {
      c = idx;
    }
    index = c;
    if (update_ratio != 0) {
      ratio = (f32)c / n;
      ratio_b = ratio;
      ratio_a = ratio;
    }
  }
}

struct Unk_00514a50_s {
  u8 unk_00[0x20];
  i32 value; // 0x20
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00514a50
i32 Unk_00514a50_s::Get() { return value; }

struct Unk_00514a60_s {
  u8 unk_00[0x18];
  f32 value; // 0x18
  f32 Get();
};

// FUNCTION: LEGOBATMAN 0x00514a60
f32 Unk_00514a60_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00514a70
f32 FloatAt8::GetValue() { return value; }

struct Unk00514ab0 {
  char pad0[0x24];
  i32 mode;
  bool IsMode1Or3();
};

struct Unk_00514a80_s {
  u8 unk_00[0x1c];
  f32 value; // 0x1c
  f32 Get();
};

// FUNCTION: LEGOBATMAN 0x00514a80
f32 Unk_00514a80_s::Get() { return value; }

struct Unk_00514a90_s {
  u8 unk_00[0x4];
  i32 value; // 0x4
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00514a90
i32 Unk_00514a90_s::Get() { return value; }

struct Unk_00514aa0_s {
  u8 unk_00[0x10];
  f32 *values; // 0x10
  f32 Get(i32 idx);
};

// FUNCTION: LEGOBATMAN 0x00514aa0
f32 Unk_00514aa0_s::Get(i32 idx) { return values[idx]; }

// FUNCTION: LEGOBATMAN 0x00514ab0
bool Unk00514ab0::IsMode1Or3() { return mode == 1 || mode == 3; }

struct Unk00514b80 {
  char pad0[0x380];
  f32 v;
  u8 ScaledByte();
};

struct Unk_00514ad0_s {
  u8 unk_00[0x24];
  i32 value; // 0x24
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x00514ad0
void Unk_00514ad0_s::Set(i32 v) { value = v; }

// FUNCTION: LEGOBATMAN 0x00514b80
u8 Unk00514b80::ScaledByte() {
  f32 dummy = 0.0f;
  return (u8)(v * 128.0f);
}
