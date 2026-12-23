// batman/unk_0067aa10.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0067aa10
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
struct Unk_0067aa30_s {
  i32 unk_00;
  i32 unk_04;
  i32 unk_08;
  Unk_0067aa30_s();
};

// FUNCTION: LEGOBATMAN 0x0067aa30
Unk_0067aa30_s::Unk_0067aa30_s() : unk_04(0), unk_08(0) {}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0067aa10(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }
