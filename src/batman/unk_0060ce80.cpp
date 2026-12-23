// batman/unk_0060ce80.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0060ce80
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x0060d030
static f32 NuSinApprox(i32 angle);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0060ce80(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
  v[0] = NuSinApprox(i);
}

struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
i32 GetMenuID();
struct Unk60f560Entry {
  i32 *key;
  u32 mask;
  u16 idx;
};
struct Unk60f560Obj {
  char pad0[0x12c];
  char *f12c;
  char *f130;
};
extern Unk60f560Entry *g_unk00aca90c;
extern i8 *GameCam;
extern char **TTab;
extern u16 *g_unk00a9581c;

static __forceinline char *Unk60f560Find(Unk60f560Obj *obj) {
  Unk60f560Entry *e = g_unk00aca90c;
  if (e) {
    if (GameCam[1] >= 0 && GameCam[1] < 32) {
      u32 bit = 1 << GameCam[1];
      for (; e->key; e++) {
        if (*(i32 *)&obj->f12c == *e->key && (e->mask & bit) &&
            (i16)e->idx != -1 && (!g_unk00a9581c || e->idx != *g_unk00a9581c) &&
            TTab[(i16)e->idx] != 0)
          return TTab[(i16)e->idx];
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0060f560
char *FUN_0060f560(Unk60f560Obj *obj) {
  char *r = Unk60f560Find(obj);
  if (r)
    return r;
  char *o = obj->f12c;
  u16 i = *(u16 *)(o + 0x60);
  if (i == 0xffff || (g_unk00a9581c && i == *g_unk00a9581c) ||
      TTab[(i16)i] == 0) {
    if (obj->f130) {
      u16 j = *(u16 *)(obj->f130 + 0x78);
      if (j != 0xffff && (!g_unk00a9581c || j != *g_unk00a9581c) &&
          TTab[(i16)j] != 0)
        return TTab[(i16)j];
    }
    return o + 0x40;
  }
  return TTab[(i16)i];
}

extern f32 g_unk00aca890;
extern char *g_unk00aca8a8;
extern char *g_unk00aca8c0;
extern f32 g_unk00a97d70;
extern f64 g_unk00851130;
extern f32 g_unk00963450;
extern f32 g_unk00963454;
extern f32 g_unk00963458;
extern f32 g_unk0096345c;
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha);

// FUNCTION: LEGOBATMAN 0x0060f640
void FUN_0060f640(void) {
  GetMenuID();
  if (g_unk00aca890 > 0.0f) {
    if ((*(u8 *)(((Unk60f560Obj *)WORLD)->f12c + 0x64) & 0xe0) == 0 &&
        ((Unk60f560Obj *)WORLD)->f12c != g_unk00aca8a8 &&
        ((Unk60f560Obj *)WORLD)->f12c != g_unk00aca8c0) {
      char *text = FUN_0060f560((Unk60f560Obj *)WORLD);
      if (text != 0) {
        f32 s = NuSinApprox((i32)(g_unk00aca890 * 16384.0));
        if (g_unk00a97d70 > 0.0f) {
          s = (f32)((1.0 - (g_unk00a97d70 - g_unk00851130)) * s);
        }
        u8 alpha = (u8)(s * 64.0);
        SmartTextEx(text, 0.0f, g_unk00963450, 1.0f,
                    g_unk00963454 * g_unk00963458, g_unk00963454, g_unk00963454,
                    0, 0xff, 0xff, 0xff, g_unk0096345c, 1, 0, 0, alpha);
      }
    }
  }
}
