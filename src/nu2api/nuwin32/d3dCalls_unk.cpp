// nu2api/nuwin32/d3dCalls_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nucore/common.h"
#include "../nucore/nufile.h"
#include <d3d9.h>
#include <stddef.h>
#include <stdio.h>
#include <windows.h>

extern void *g_unk009d08d8;
extern i32 PCDeviceLastResult;
extern "C" i32 __stdcall D3DXCreateTextureFromFileInMemoryEx(
    void *device, const void *data, u32 size, u32 width, u32 height, u32 levels,
    u32 usage, i32 format, i32 pool, u32 filter, u32 mip_filter, u32 colour_key,
    void *information, void *palette, void **resource);

extern "C" i32 __stdcall Unk_0076a146(void *device, u32 a, u32 b, u32 c);

extern "C" i64 NuFileSize(char *filepath);
extern "C" void *NuFileLoad(char *filepath);
extern "C" void NuMemFreeFn(void *p, const char *file, i32 line);
extern void BeginUnk009d58f4Section(void);
extern void EndUnk009d58f4Section(void);

// FUNCTION: LEGOBATMAN 0x00531230
extern "C" void PCDeviceLoadFileLockedUnk(char *path, u32 c) {
  BeginUnk009d58f4Section();
  u32 size = (u32)NuFileSize(path);
  if (size > 0) {
    void *data = NuFileLoad(path);
    if (data != NULL) {
      PCDeviceLastResult = Unk_0076a146(g_unk009d08d8, (u32)data, size, c);
      NuMemFreeFn(data, ".\\d3dCalls.cpp", 0x41c);
    }
  }
  EndUnk009d58f4Section();
}

// FUNCTION: LEGOBATMAN 0x00531350
extern "C" void PCDeviceUnk00531350(u32 a, u32 b, u32 c) {
  PCDeviceLastResult = Unk_0076a146(g_unk009d08d8, a, b, c);
}

// FUNCTION: LEGOBATMAN 0x00531370
extern "C" void PCDeviceUnk00531370(u32 a, u32 b, u32 c) {
  PCDeviceLastResult = Unk_0076a146(g_unk009d08d8, a, b, c);
}

// FUNCTION: LEGOBATMAN 0x00531390
extern "C" void PCDeviceCreateTextureFromMemoryEx(
    const void *data, u32 size, u32 width, u32 height, u32 levels, u32 usage,
    i32 format, i32 pool, u32 filter, u32 mip_filter, u32 colour_key,
    void *information, void *palette, void **resource) {
  PCDeviceLastResult = D3DXCreateTextureFromFileInMemoryEx(
      g_unk009d08d8, data, size, width, height, levels, usage, format, pool,
      filter, mip_filter, colour_key, information, palette, resource);
}

extern "C" i32 __stdcall Unk_0076a164(void *device, u32 a, u32 b, u32 c);

// FUNCTION: LEGOBATMAN 0x005313f0
extern "C" void PCDeviceUnk005313f0(u32 a, u32 b, u32 c) {
  PCDeviceLastResult = Unk_0076a164(g_unk009d08d8, a, b, c);
}

extern "C" i64 NuFileSize(char *filepath);
extern "C" void *NuFileLoad(char *filepath);
extern "C" void NuMemFreeFn(void *p, const char *file, i32 line);

// FUNCTION: LEGOBATMAN 0x00531410
extern "C" void PCDeviceLoadFileUnk(char *path, u32 c) {
  u32 size = (u32)NuFileSize(path);
  if (size > 0) {
    void *data = NuFileLoad(path);
    if (data != NULL) {
      PCDeviceLastResult = Unk_0076a164(g_unk009d08d8, (u32)data, size, c);
      NuMemFreeFn(data, ".\\d3dCalls.cpp", 0x470);
    }
  }
}

extern u8 PCDeviceStateCacheEnabled;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
// FUNCTION: LEGOBATMAN 0x00531660
extern "C" void PCDeviceToggleStateCache(void) {
  PCDeviceStateCacheEnabled = PCDeviceStateCacheEnabled == 0;
}

extern "C" const char *WINAPI DXGetErrorString9A(HRESULT hr);
int NuFileWrite(int file, void *data, int size);

// FUNCTION: LEGOBATMAN 0x00531670
extern "C" void NuPCSaveSurfaceToFile(const char *prefix,
                                      IDirect3DSurface9 *surface) {
  IDirect3DSurface9 *copy;
  IDirect3DTexture9 *texture;
  D3DSURFACE_DESC desc;
  D3DLOCKED_RECT locked;
  BITMAPFILEHEADER file_header;
  BITMAPINFOHEADER info_header;
  char path[256];
  IDirect3DDevice9 *device;
  int file;
  u8 *row;
  i32 width;
  i32 height;
  i32 pitch;
  i32 index;
  i32 y;

  BeginUnk009d58f4Section();
  surface->GetDesc(&desc);
  width = desc.Width;
  height = desc.Height;
  device = (IDirect3DDevice9 *)g_unk009d08d8;
  PCDeviceLastResult = device->CreateTexture(width, height, 1, 0, desc.Format,
                                             D3DPOOL_SYSTEMMEM, &texture, NULL);
  texture->GetSurfaceLevel(0, &copy);
  index = 0;
  sprintf(path, "%s_pc%03d.bmp", prefix, index++);
  while (NuFileSize(path) > 0) {
    sprintf(path, "%s_pc%03d.bmp", prefix, index++);
  }
  device = (IDirect3DDevice9 *)g_unk009d08d8;
  DXGetErrorString9A(device->GetRenderTargetData(surface, copy));
  file_header.bfType = 0x4d42;
  file_header.bfSize = width * height * 4 + 0x36;
  file_header.bfReserved1 = 0;
  file_header.bfReserved2 = 0;
  file_header.bfOffBits = 0x36;
  info_header.biSize = 0x28;
  info_header.biWidth = width;
  info_header.biHeight = height;
  info_header.biPlanes = 1;
  info_header.biBitCount = 0x20;
  info_header.biCompression = 0;
  info_header.biSizeImage = width * height * 4;
  info_header.biXPelsPerMeter = 1;
  info_header.biYPelsPerMeter = 1;
  info_header.biClrUsed = 0;
  info_header.biClrImportant = 0;
  copy->LockRect(&locked, NULL, D3DLOCK_READONLY);
  file = NuFileOpen(path, 1);
  NuFileWrite(file, &file_header, sizeof(file_header));
  NuFileWrite(file, &info_header, sizeof(info_header));
  pitch = locked.Pitch;
  row = (u8 *)locked.pBits + (height - 1) * pitch;
  for (y = 0; y < height; y++) {
    NuFileWrite(file, row, width * 4);
    row -= pitch;
  }
  NuFileClose(file);
  copy->UnlockRect();
  if (texture != NULL) {
    texture->Release();
    texture = NULL;
  }
  if (copy != NULL) {
    copy->Release();
    copy = NULL;
  }
  EndUnk009d58f4Section();
}

struct PC_DEVICE_STATE_CACHE {
  PC_DEVICE_STATE_CACHE();
  void Invalidate();
};
// FUNCTION: LEGOBATMAN 0x005318b0
PC_DEVICE_STATE_CACHE::PC_DEVICE_STATE_CACHE() { Invalidate(); }

struct CpuVendorWords {
  i32 word0;
  i32 word1;
  i32 word2;
};

// GLOBAL: LEGOBATMAN 0x009d6c60
extern i32 CpuVendor;
// GLOBAL: LEGOBATMAN 0x009d6c64
extern u32 CpuHas3dNow;
// GLOBAL: LEGOBATMAN 0x009d6c68
extern u32 CpuHasSse;
// GLOBAL: LEGOBATMAN 0x009d6c6c
extern u32 CpuHasSse2;
// GLOBAL: LEGOBATMAN 0x009d6c70
extern u32 CpuExtendedLeafMax;
// GLOBAL: LEGOBATMAN 0x009d6c74
extern u32 CpuExtendedFeatures;
// GLOBAL: LEGOBATMAN 0x009d6c7c
extern i32 CpuHasCpuid;
// GLOBAL: LEGOBATMAN 0x009d6c80
extern i32 CpuBasicLeafMax;
// GLOBAL: LEGOBATMAN 0x009d6c84
extern u32 CpuProcessorType;
// GLOBAL: LEGOBATMAN 0x009d6c88
extern u32 CpuFamily;
// GLOBAL: LEGOBATMAN 0x009d6c8c
extern u32 CpuModel;
// GLOBAL: LEGOBATMAN 0x009d6c90
extern u32 CpuStepping;
// GLOBAL: LEGOBATMAN 0x009d6c94
extern u8 CpuBrandIndex;
// GLOBAL: LEGOBATMAN 0x009d6c9c
extern u32 CpuHasFpu;
// GLOBAL: LEGOBATMAN 0x009d6ca0
extern u32 CpuHasVme;
// GLOBAL: LEGOBATMAN 0x009d6ca4
extern u32 CpuHasDe;
// GLOBAL: LEGOBATMAN 0x009d6ca8
extern u32 CpuHasPse;
// GLOBAL: LEGOBATMAN 0x009d6cac
extern u32 CpuHasTsc;
// GLOBAL: LEGOBATMAN 0x009d6cb0
extern u32 CpuHasMsr;
// GLOBAL: LEGOBATMAN 0x009d6cb4
extern u32 CpuHasPae;
// GLOBAL: LEGOBATMAN 0x009d6cb8
extern u32 CpuHasMce;
// GLOBAL: LEGOBATMAN 0x009d6cbc
extern u32 CpuHasCx8;
// GLOBAL: LEGOBATMAN 0x009d6cc0
extern u32 CpuHasApic;
// GLOBAL: LEGOBATMAN 0x009d6cc4
extern u32 CpuHasMtrr;
// GLOBAL: LEGOBATMAN 0x009d6cc8
extern u32 CpuHasPge;
// GLOBAL: LEGOBATMAN 0x009d6ccc
extern u32 CpuHasMca;
// GLOBAL: LEGOBATMAN 0x009d6cd0
extern u32 CpuHasCmov;
// GLOBAL: LEGOBATMAN 0x009d6cd4
extern u32 CpuHasMmx;
// GLOBAL: LEGOBATMAN 0x009d6d08
extern i32 CpuFeaturesDetected;
// GLOBAL: LEGOBATMAN 0x0094e440
extern CpuVendorWords CpuVendorAmd;
// GLOBAL: LEGOBATMAN 0x0094e450
extern CpuVendorWords CpuVendorCyrix;
// GLOBAL: LEGOBATMAN 0x0094e460
extern CpuVendorWords CpuVendorName;
// GLOBAL: LEGOBATMAN 0x0094e470
extern CpuVendorWords CpuVendorNoCpuid;
// GLOBAL: LEGOBATMAN 0x0094e480
extern CpuVendorWords CpuVendorIntel;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
// FUNCTION: LEGOBATMAN 0x005318c0
extern "C" void CpuDetectFeatures(void) {
  __asm {
    pushfd
    pop eax
    mov ecx, eax
    xor eax, 0x200000
    push eax
    popfd
    pushfd
    pop eax
    xor eax, ecx
    jne has_cpuid
    mov CpuHasCpuid, 0
    mov CpuBasicLeafMax, 0
    mov ebx, CpuVendorNoCpuid.word0
    mov edx, CpuVendorNoCpuid.word1
    mov ecx, CpuVendorNoCpuid.word2
    mov CpuVendorName.word0, ebx
    mov CpuVendorName.word1, edx
    mov CpuVendorName.word2, ecx
    jmp done
  has_cpuid:
    mov CpuHasCpuid, 1
    mov eax, 0
    cpuid
    mov CpuBasicLeafMax, eax
    mov CpuVendorName.word0, ebx
    mov CpuVendorName.word1, edx
    mov CpuVendorName.word2, ecx
    cmp ebx, CpuVendorIntel.word0
    jne not_intel
    cmp edx, CpuVendorIntel.word1
    jne not_intel
    cmp ecx, CpuVendorIntel.word2
    jne not_intel
    mov CpuVendor, 1
    jmp vendor_known
  not_intel:
    cmp ebx, CpuVendorAmd.word0
    jne not_amd
    cmp edx, CpuVendorAmd.word1
    jne not_amd
    cmp ecx, CpuVendorAmd.word2
    jne not_amd
    mov CpuVendor, 2
    jmp vendor_known
  not_amd:
    cmp ebx, CpuVendorCyrix.word0
    jne not_cyrix
    cmp edx, CpuVendorCyrix.word1
    jne not_cyrix
    cmp ecx, CpuVendorCyrix.word2
    jne not_cyrix
    mov CpuVendor, 3
    jmp vendor_known
  not_cyrix:
    mov CpuVendor, 0
  vendor_known:
    cmp eax, 0
    je done
    mov eax, 1
    cpuid
    mov edi, eax
    and edi, 0x3000
    shr edi, 12
    mov CpuProcessorType, edi
    mov edi, eax
    and edi, 0xf00
    shr edi, 8
    mov CpuFamily, edi
    mov edi, eax
    and edi, 0xf0
    shr edi, 4
    mov CpuModel, edi
    mov edi, eax
    and edi, 0xf
    shr edi, 0
    mov CpuStepping, edi
    mov CpuBrandIndex, bl
    mov edi, edx
    and edi, 0x1
    shr edi, 0
    mov CpuHasFpu, edi
    mov edi, edx
    and edi, 0x2
    shr edi, 1
    mov CpuHasVme, edi
    mov edi, edx
    and edi, 0x1
    shr edi, 0
    mov CpuHasFpu, edi
    mov edi, edx
    and edi, 0x4
    shr edi, 2
    mov CpuHasDe, edi
    mov edi, edx
    and edi, 0x8
    shr edi, 3
    mov CpuHasPse, edi
    mov edi, edx
    and edi, 0x10
    shr edi, 4
    mov CpuHasTsc, edi
    mov edi, edx
    and edi, 0x20
    shr edi, 5
    mov CpuHasMsr, edi
    mov edi, edx
    and edi, 0x40
    shr edi, 6
    mov CpuHasPae, edi
    mov edi, edx
    and edi, 0x80
    shr edi, 7
    mov CpuHasMce, edi
    mov edi, edx
    and edi, 0x100
    shr edi, 8
    mov CpuHasCx8, edi
    mov edi, edx
    and edi, 0x200
    shr edi, 9
    mov CpuHasApic, edi
    mov edi, edx
    and edi, 0x1000
    shr edi, 12
    mov CpuHasMtrr, edi
    mov edi, edx
    and edi, 0x2000
    shr edi, 13
    mov CpuHasPge, edi
    mov edi, edx
    and edi, 0x4000
    shr edi, 14
    mov CpuHasMca, edi
    mov edi, edx
    and edi, 0x8000
    shr edi, 15
    mov CpuHasCmov, edi
    mov edi, edx
    and edi, 0x800000
    shr edi, 23
    mov CpuHasMmx, edi
    mov eax, CpuVendor
    cmp eax, 1
    je intel_features
    cmp eax, 2
    je amd_features
    cmp eax, 3
    je cyrix_features
    jmp done
  intel_features:
    mov edi, edx
    and edi, 0x2000000
    shr edi, 25
    mov CpuHasSse, edi
    mov edi, edx
    and edi, 0x4000000
    shr edi, 26
    mov CpuHasSse2, edi
    jmp done
  amd_features:
    mov edi, edx
    and edi, 0x2000000
    shr edi, 25
    mov CpuHasSse, edi
    mov eax, 0x80000000
    cpuid
    mov CpuExtendedLeafMax, eax
    test eax, eax
    je done
    mov eax, 0x80000001
    cpuid
    mov CpuExtendedFeatures, edx
    mov edi, edx
    and edi, 0x80000000
    shr edi, 31
    mov CpuHas3dNow, edi
    jmp done
  cyrix_features:
    mov eax, 0x80000000
    cpuid
    mov CpuExtendedLeafMax, eax
    cmp eax, 0x80000000
    jl done
    mov eax, 0x80000001
    cmp eax, CpuExtendedLeafMax
    ja done
    cpuid
    mov CpuExtendedFeatures, edx
    jmp done
  done:
  }
  // The OS must also save the SSE registers: probe with an SSE instruction that
  // faults without that support.
  if (CpuVendor == 2 && CpuHasSse != 0) {
    __try {
      __asm orps xmm0, xmm0
    } __except (1) { // EXCEPTION_EXECUTE_HANDLER
      CpuHasSse = 0;
    }
  }
  CpuFeaturesDetected = 1;
}
