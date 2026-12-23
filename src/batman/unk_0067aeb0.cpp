// batman/unk_0067aeb0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "batman_types.h"

// FUNCTION: LEGOBATMAN 0x0067aeb0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0067aeb0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

#include <stddef.h>

#include <stdio.h>

extern char *fullslotname(i32);

extern i32 saveload_slotcode[6];

// Defined here: PCSaveSlot only matches when the array is not extern.
// GLOBAL: LEGOBATMAN 0x00ad33f0
i32 saveload_slotused[6] = {0};

#include <string.h>
extern char g_savePath1[];
extern char g_savePath2[];
extern void PcCreateUserFolder(char *path);
extern void _NuFileCreateDir(char *path);

// FUNCTION: LEGOBATMAN 0x0067af00
char *FUN_0067af00(void) {
  PcCreateUserFolder(g_savePath1);
  strcat(g_savePath1, "Saved Games");
  return g_savePath1;
}

// FUNCTION: LEGOBATMAN 0x0067af40
void FUN_0067af40(i32 slot) {
  i32 i;
  PcCreateUserFolder(g_savePath1);
  strcat(g_savePath1, "Saved Games");
  i = 0;
  do {
    g_savePath2[i] = g_savePath1[i];
  } while (g_savePath1[i++] != 0);
  _NuFileCreateDir(g_savePath2);
}

extern char g_savePath3[];
extern char g_saveGameName[];

// FUNCTION: LEGOBATMAN 0x0067afa0
char *FUN_0067afa0(i32 slot) {
  i32 i;
  PcCreateUserFolder(g_savePath1);
  strcat(g_savePath1, "Saved Games");
  i = 0;
  do {
    g_savePath3[i] = g_savePath1[i];
  } while (g_savePath1[i++] != 0);
  strcat(g_savePath3, "\\");
  sprintf(g_saveGameName, "SaveGame%d.%s_SavedGame", slot, g_unk0094d3ac);
  strcat(g_savePath3, g_saveGameName);
  return g_savePath3;
}

// GLOBAL: LEGOBATMAN 0x00ad3850
extern char g_savePath4[];

// FUNCTION: LEGOBATMAN 0x0067b070
char *FUN_0067b070(void) {
  i32 i;
  PcCreateUserFolder(g_savePath1);
  strcat(g_savePath1, "Saved Games");
  i = 0;
  do {
    g_savePath4[i] = g_savePath1[i];
  } while (g_savePath1[i++] != 0);
  strcat(g_savePath4, "\\");
  strcat(g_savePath4, "code.bin");
  return g_savePath4;
}

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOBATMAN 0x0067b120
i32 saveload_getinfo(void) {
  i32 count;
  i32 slot;
  char *path;
  FILE *file;
  saveload_savepresent = 0;
  count = 0;
  for (slot = 0; slot < 6; ++slot) {
    saveload_slotused[slot] = 0;
    saveload_slotcode[slot] = 0;
    path = fullslotname(slot);
    file = fopen(path, "rb");
    if (file != NULL) {
      ++count;
      saveload_slotused[slot] = 1;
      fseek(file, -4, SEEK_END);
      fread(&saveload_slotcode[slot], 4, 1, file);
      saveload_savepresent = 1;
      fclose(file);
    }
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x0067b1b0
i32 Unk_0067b1b0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x0067b1c0
i32 Unk_0067b1c0(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x0067b1d0
i32 Unk_0067b1d0(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x0067b1e0
i32 Unk_0067b1e0(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x0067b1f0
i32 Unk_0067b1f0(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x0067b200
i32 Unk_0067b200(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x0067b210
i32 Unk_0067b210(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x0067b220
i32 Unk_0067b220(void) { return 0; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOBATMAN 0x0067b230
i32 saveloadCheckSlotsUsed(void) {
  i32 used = 0;
  i32 slot;
  char *name;
  FILE *file;
  for (slot = 0; slot < 6; ++slot) {
    name = fullslotname(slot);
    file = fopen(name, "rb");
    if (file != NULL) {
      ++used;
      fclose(file);
    }
  }
  return used;
}

#include "../nu2api/nucore/nuapi_unk.h"

#include <windows.h>

static i32 statuswait;

static u32 savetimer;

i32 saveloadLoadSlot(i32 slot, void *buffer, i32 size);

i32 SaveloadPending = 0;

i32 saveload_slotid = 0;

i32 PCSaveSlot(i32 slot, void *buffer, i32 size, u32 hash);

struct PC_SAVE_HEADER {
  u32 magic;
  u32 version;
  u32 size;
  u32 reserved_0c;
  u32 reserved_10;
  u32 api_data_size;
  u8 metadata[16];
  WCHAR title[1024];            // 0x28
  WCHAR slot_caption[1024];     // 0x828
  WCHAR reserved_caption[1024]; // 0x1028
  WCHAR date_time[1024];        // 0x1828
};

extern "C++" i32 FUN_00529c10(void);
extern "C++" void *FUN_00529c20(void);

// FUNCTION: LEGOBATMAN 0x0067b270
i32 PCSaveSlot(i32 slot, void *buffer, i32 size, u32 hash) {
  PC_SAVE_HEADER header;
  char date_time[1024];
  char time[64];
  char *name;
  FILE *file;
  if (saveload_slotused[slot] == 0) {
    FUN_0067af40(slot);
  }
  name = FUN_0067afa0(slot);
  file = fopen(name, "wb");
  memset(&header, 0, sizeof(header));
  header.magic = 0x52474d48;
  header.version = 1;
  header.size = sizeof(header);
  header.reserved_0c = 0;
  header.reserved_10 = 0;
  header.api_data_size = FUN_00529c10();
  NuMemCpy(header.metadata, g_unk009d1340, 16);
  header.reserved_caption[0] = 0;
  GetDateFormatA(LOCALE_USER_DEFAULT, 0, NULL, NULL, date_time, 64);
  strcat(date_time, " ");
  GetTimeFormatA(LOCALE_USER_DEFAULT, 0, NULL, NULL, time, 64);
  strcat(date_time, time);
  MultiByteToWideChar(0, 0, date_time, 1024, header.date_time, 1024);
  MultiByteToWideChar(0, 0, (char *)g_unk0094d3a4, 1024, header.title, 1024);
  sprintf(date_time, "Save Slot %d", slot);
  MultiByteToWideChar(0, 0, date_time, 1024, header.slot_caption, 1024);
  fwrite(&header, sizeof(header), 1, file);
  if (FUN_00529c20() != NULL) {
    fwrite(FUN_00529c20(), FUN_00529c10(), 1, file);
  }
  fwrite(buffer, size, 1, file);
  fwrite(&hash, 4, 1, file);
  fclose(file);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0067b4d0
i32 saveloadLoadSlot(i32 slot, void *buffer, i32 size) {
  PC_SAVE_HEADER header;
  char *name = fullslotname(slot);
  FILE *file = fopen(name, "rb");
  if (file != NULL) {
    fread(&header, sizeof(header), 1, file);
    if (header.api_data_size != 0) {
      fseek(file, header.api_data_size, SEEK_CUR);
    }
    fread(buffer, size, 1, file);
    fclose(file);
    return 1;
  }
  return 0;
}

extern "C++" void Unk_00743174(char *s);
extern i32 g_unk0094d3ac;

// FUNCTION: LEGOBATMAN 0x0067b590
i32 FUN_0067b590(i32 slot) {
  sprintf(g_saveGameName, "SaveGame%d.%s_SavedGame", slot, g_unk0094d3ac);
  Unk_00743174(g_saveGameName);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0067b5c0
i32 Unk_0067b5c0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x0067b5d0
i32 Unk_0067b5d0(void) { return 0; }

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOBATMAN 0x0067b5e0
void saveloadASSave(i32 slot, void *buffer, i32 size, u32 hash) {
  SaveloadPending = 1;
  savetimer = GetTickCount();
  saveload_status = 11;
  PCSaveSlot(slot, buffer, size, hash);
  saveload_autosave = slot;
  saveload_slotid = slot;
}

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOBATMAN 0x0067b630
void saveloadASLoad(i32 slot, void *buffer, i32 size) {
  u32 tick;
  saveload_status = 7;
  saveloadLoadSlot(slot, buffer, size);
  SaveloadPending = 1;
  tick = GetTickCount();
  saveload_slotid = slot;
  saveload_autosave = slot;
  savetimer = tick;
}

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOBATMAN 0x0067b680
void saveloadASCallEachFrame(void) {
  if (statuswait != 0 && (i32)(GetTickCount() - savetimer) > 1000) {
    statuswait = 0;
    saveload_getinfo();
    saveload_status = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x0067b6c0
void Unk_0067b6c0(void) {}

int sprintf(char *buf, const char *fmt, ...);
extern "C++" void Unk_00743174(char *s);
// GLOBAL: LEGOBATMAN 0x0094d3ac
extern i32 g_unk0094d3ac;
// GLOBAL: LEGOBATMAN 0x00ad3450
extern char g_saveGameName[];
// GLOBAL: LEGOBATMAN 0x00ad3408
extern i32 g_saveSlot;
// GLOBAL: LEGOBATMAN 0x0096901c
extern i32 g_saveSlotPrev;

// FUNCTION: LEGOBATMAN 0x0067b6d0
void SaveGame_SetSlotName(i32 slot) {
  sprintf(g_saveGameName, "SaveGame%d.%s_SavedGame", slot, g_unk0094d3ac);
  Unk_00743174(g_saveGameName);
  g_saveSlot = slot;
  if (g_saveSlotPrev == slot) {
    g_saveSlotPrev = -1;
  }
}

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOBATMAN 0x0067b720
void saveloadInit(VARIPTR *buffer, VARIPTR end, i32 size, const char *product,
                  const char *icon, const char *title, i32 flags) {
  saveload_getinfo();
  saveload_status = 1;
  saveload_autosave = -1;
}

void saveloadASSave(i32 slot, void *buffer, i32 size, u32 hash);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOBATMAN 0x0067b740
i32 saveloadAutoSave(void *buffer, i32 size, u32 hash) {
  if (saveload_autosave == -1 || saveload_autosave >= 6) {
    return 0;
  }
  saveloadASSave(saveload_autosave, buffer, size, hash);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0067b770
void Unk_0067b770(void) {}
