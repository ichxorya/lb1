// nu2api/nu3d/nuscratch_android_unk.cpp: placed by tools/new.py; file name
// unproven.

#include "../nucore/common.h"
#include "../numath/nuinline_unk.h"
#include "nu3d_types.h"
#include <stddef.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00528690
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// GLOBAL: LEGOBATMAN 0x009d17b0
u8 PS2_SCRATCH_BASE[0x8000];

// GLOBAL: LEGOBATMAN 0x0094d4a0
static u8 *ps2_scratch_free;

// FUNCTION: LEGOBATMAN 0x005288a0
void NuScratchReset(void) { ps2_scratch_free = PS2_SCRATCH_BASE; }

// FUNCTION: LEGOBATMAN 0x005288b0
extern "C" void *NuScratchAlloc32(i32 size) {
  u8 *previous = ps2_scratch_free;
  u8 *allocation = (u8 *)(((u32)ps2_scratch_free + 3) & ~3);
  ps2_scratch_free = allocation + ((size + 3) & ~3);
  *(u8 **)ps2_scratch_free = previous;
  ps2_scratch_free += sizeof(previous);
  return allocation;
}

// FUNCTION: LEGOBATMAN 0x005288e0
void *NuScratchAlloc64(i32 size) {
  u8 *previous = ps2_scratch_free;
  u8 *allocation = (u8 *)(((u32)ps2_scratch_free + 7) & ~7);
  ps2_scratch_free = allocation + ((size + 3) & ~3);
  *(u8 **)ps2_scratch_free = previous;
  ps2_scratch_free += sizeof(previous);
  return allocation;
}

// FUNCTION: LEGOBATMAN 0x00528910
void *NuScratchAlloc128(i32 size) {
  u8 *previous = ps2_scratch_free;
  u8 *allocation = (u8 *)(((u32)ps2_scratch_free + 15) & ~15);
  ps2_scratch_free = allocation + ((size + 3) & ~3);
  *(u8 **)ps2_scratch_free = previous;
  ps2_scratch_free += sizeof(previous);
  return allocation;
}

// FUNCTION: LEGOBATMAN 0x00528940
extern "C" void NuScratchRelease(void) {
  ps2_scratch_free = *(u8 **)((u32)ps2_scratch_free - sizeof(ps2_scratch_free));
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_nuscratch_android_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}

// TCS layout, from saga-pc gameapi/edtools/edui.h

i32 GamePadReadBackend(struct FRAME_PAD *pad, i32 ignored);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/Stubs.cpp
// FUNCTION: LEGOBATMAN 0x005289b0
i32 NuDebugPadRead(FRAME_PAD *pad) { return GamePadReadBackend(pad, -1); }

// FUNCTION: LEGOBATMAN 0x00528a10
void Unk_00528a10(void) {}

// One half of a 16-byte PS2 DMA tag: the transfer words, then the two VIF
// codes.
struct DmaTagHalfPc {
  u32 word0;
  u32 word1;
};

struct DmaTagPc {
  DmaTagHalfPc transfer;
  DmaTagHalfPc vif_codes;
};

// GLOBAL: LEGOBATMAN 0x0094d5a0
extern DmaTagPc g_dmaTag0094d5a0;

// GLOBAL: LEGOBATMAN 0x009d57b0
extern u32 *g_dmaPacket009d57b0;

// from saga-pc nu2api/nuwin32/Stubs.cpp
// FUNCTION: LEGOBATMAN 0x00528a70
u32 *FUN_00528a70(u32 *packet, u32 vif_code0, u32 vif_code1) {
  DmaTagPc *tag = (DmaTagPc *)packet;
  DmaTagHalfPc vif_codes = {vif_code0, vif_code1};
  g_dmaPacket009d57b0 = packet;
  tag->transfer = g_dmaTag0094d5a0.transfer;
  tag->vif_codes = vif_codes;
  g_dmaTag0094d5a0.vif_codes = vif_codes;
  return packet + 4;
}

// from saga-pc nu2api/nuwin32/Stubs.cpp
// FUNCTION: LEGOBATMAN 0x00528bc0
i32 NuPs2ApplyDeadZone(i32 v, i32 deadrng) {
  i32 dx;

  v -= 128;
  if (v > deadrng) {
    dx = (v - deadrng) * 127 / (127 - deadrng);
  } else if (v < -deadrng) {
    dx = (v + deadrng) * 127 / (127 - deadrng);
  } else {
    dx = 0;
  }
  return dx;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/Stubs.cpp
// FUNCTION: LEGOBATMAN 0x00528ca0
extern "C" i32 fun_006decf0(i32 *value) {
  *value = 0;
  return 0;
}
