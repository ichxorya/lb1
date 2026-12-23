// nu2api/nu3d/nuscratch_android_unk.cpp: placed by tools/new.py; file name
// unproven.

#include "../nucore/common.h"
#include "../numath/nuinline_unk.h"
#include "../numath/numtx.h"
#include "../numath/nuvec.h"
#include "nu3d_types.h"
#include <stddef.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00528690
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// GLOBAL: LEGOBATMAN 0x009d17b0
u8 PS2_SCRATCH_BASE[0x8000];

// GLOBAL: LEGOBATMAN 0x0094d4a0
static u8 *ps2_scratch_free;

// FUNCTION: LEGOBATMAN 0x005286b0
void Unk_005286b0(void) {}

// FUNCTION: LEGOBATMAN 0x005286c0
void Unk_005286c0(void) {}

// FUNCTION: LEGOBATMAN 0x005286d0
void Unk_005286d0(void) {}

// FUNCTION: LEGOBATMAN 0x005286e0
void Unk_005286e0(void) {}

// FUNCTION: LEGOBATMAN 0x005286f0
i32 Unk_005286f0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00528700
void Unk_00528700(void) {}

// FUNCTION: LEGOBATMAN 0x00528710
void Unk_00528710(void) {}

// FUNCTION: LEGOBATMAN 0x00528720
void Unk_00528720(void) {}

// FUNCTION: LEGOBATMAN 0x00528730
void Unk_00528730(void) {}

// FUNCTION: LEGOBATMAN 0x00528740
void Unk_00528740(void) {}

// FUNCTION: LEGOBATMAN 0x00528750
void Unk_00528750(void) {}

struct BGPROC_HANDLER {
  BGPROC_HANDLER *next;  // 0x0
  u32 unk4;              // 0x4
  void (*handler)(void); // 0x8
};

// GLOBAL: LEGOBATMAN 0x009d57fc
extern i32 PcHandlersRunning;
// GLOBAL: LEGOBATMAN 0x009d5808
extern BGPROC_HANDLER *PcFrameHandlers;
// GLOBAL: LEGOBATMAN 0x009d580c
extern i32 g_unk009d580c;
// GLOBAL: LEGOBATMAN 0x009d5810
extern i32 PcVBlankHandlersEnabled;
// GLOBAL: LEGOBATMAN 0x009d5818
extern BGPROC_HANDLER *PcVBlankHandlers;
// GLOBAL: LEGOBATMAN 0x009d5844
extern volatile i32 g_unk009d5844;

// FUNCTION: LEGOBATMAN 0x00528760
i32 BgProcRunHandlers(void) {
  BGPROC_HANDLER *handler;

  PcHandlersRunning = 1;
  for (handler = PcFrameHandlers; handler != NULL; handler = handler->next) {
    handler->handler();
  }
  PcHandlersRunning = 0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005287a0
void Unk_005287a0(void) {}

// FUNCTION: LEGOBATMAN 0x005287b0
void Unk_005287b0(void) {}

// FUNCTION: LEGOBATMAN 0x005287c0
void Unk_005287c0(void) {}

// FUNCTION: LEGOBATMAN 0x005287d0
void Unk_005287d0(void) {}

// FUNCTION: LEGOBATMAN 0x005287e0
i32 PcRunVBlankHandlers(void) {
  BGPROC_HANDLER *handler;

  PcHandlersRunning = 1;
  ++g_unk009d5844;
  if (PcVBlankHandlersEnabled) {
    for (handler = PcVBlankHandlers; handler != NULL; handler = handler->next) {
      handler->handler();
    }
  }
  PcHandlersRunning = 0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00528840
void Unk_00528840(void) {}

// FUNCTION: LEGOBATMAN 0x00528850
void Unk_00528850(void) {}

// FUNCTION: LEGOBATMAN 0x00528860
void Unk_00528860(void) {
  if (PcVBlankHandlersEnabled) {
    PcRunVBlankHandlers();
  }
}

// FUNCTION: LEGOBATMAN 0x00528870
void Unk_00528870(void) {
  if (g_unk009d580c) {
    BgProcRunHandlers();
  }
}

// FUNCTION: LEGOBATMAN 0x00528880
void Unk_00528880(void) {}

// FUNCTION: LEGOBATMAN 0x00528890
void Unk_00528890(void) {}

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

// FUNCTION: LEGOBATMAN 0x00528950
void Unk_00528950(void) {}

// FUNCTION: LEGOBATMAN 0x00528960
void Unk_00528960(void) {}

// FUNCTION: LEGOBATMAN 0x00528970
void Unk_00528970(void) {}

// FUNCTION: LEGOBATMAN 0x00528980
void Unk_00528980(void) {}

// FUNCTION: LEGOBATMAN 0x00528990
i32 Unk_00528990(void) { return -1; }

// FUNCTION: LEGOBATMAN 0x005289a0
i32 Unk_005289a0(void) { return 1; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/Stubs.cpp
// FUNCTION: LEGOBATMAN 0x005289b0
i32 NuDebugPadRead(FRAME_PAD *pad) { return GamePadReadBackend(pad, -1); }

// FUNCTION: LEGOBATMAN 0x005289c0
void Unk_005289c0(void) {}

// FUNCTION: LEGOBATMAN 0x005289d0
void Unk_005289d0(void) {}

// FUNCTION: LEGOBATMAN 0x005289e0
void Unk_005289e0(void) {}

// FUNCTION: LEGOBATMAN 0x005289f0
void Unk_005289f0(void) {}

// FUNCTION: LEGOBATMAN 0x00528a00
i32 Unk_00528a00(void) { return 0; }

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

// FUNCTION: LEGOBATMAN 0x00528a20
void Unk_00528a20(void) {}

// FUNCTION: LEGOBATMAN 0x00528a30
void Unk_00528a30(void) {}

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

// FUNCTION: LEGOBATMAN 0x00528ab0
void Unk_00528ab0(void) {}

// GLOBAL: LEGOBATMAN 0x009d1798
extern i32 g_unk009d1798;

// FUNCTION: LEGOBATMAN 0x00528ac0
i32 Unk_00528ac0(void) { return g_unk009d1798; }

// FUNCTION: LEGOBATMAN 0x00528ad0
void Unk_00528ad0(void) {}

// FUNCTION: LEGOBATMAN 0x00528ae0
i32 Unk_00528ae0(void) { return 0; }

// GLOBAL: LEGOBATMAN 0x009d5834
extern i32 g_unk009d5834;

// FUNCTION: LEGOBATMAN 0x00528af0
void Unk_00528af0(void) { g_unk009d5834 = 1; }

// GLOBAL: LEGOBATMAN 0x009d57b8
extern NUMTX g_unk009d57b8;

// FUNCTION: LEGOBATMAN 0x00528b00
void Unk_00528b00(NUVEC *out, NUVEC *in) {
  out->x = in->z * g_unk009d57b8.m20 +
           (in->x * g_unk009d57b8.m00 + in->y * g_unk009d57b8.m10) +
           g_unk009d57b8.m30;
  out->y = in->z * g_unk009d57b8.m21 +
           (in->x * g_unk009d57b8.m01 + in->y * g_unk009d57b8.m11) +
           g_unk009d57b8.m31;
  out->z = in->z * g_unk009d57b8.m22 +
           (in->x * g_unk009d57b8.m02 + in->y * g_unk009d57b8.m12) +
           g_unk009d57b8.m32;
}

// FUNCTION: LEGOBATMAN 0x00528b80
i32 Unk_00528b80(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00528b90
i32 Unk_00528b90(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00528ba0
void Unk_00528ba0(void) {}

// FUNCTION: LEGOBATMAN 0x00528bb0
void Unk_00528bb0(void) {}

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

// FUNCTION: LEGOBATMAN 0x00528c00
i32 Unk_00528c00(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00528c10
i32 Unk_00528c10(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00528c20
void Unk_00528c20(void) {}

// FUNCTION: LEGOBATMAN 0x00528c30
void Unk_00528c30(void) {}

// FUNCTION: LEGOBATMAN 0x00528c40
i32 Unk_00528c40(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00528c50
i32 Unk_00528c50(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00528c60
i32 Unk_00528c60(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00528c70
i32 Unk_00528c70(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00528c80
i32 Unk_00528c80(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00528c90
void Unk_00528c90(void) {}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/Stubs.cpp
// FUNCTION: LEGOBATMAN 0x00528ca0
extern "C" i32 fun_006decf0(i32 *value) {
  *value = 0;
  return 0;
}
