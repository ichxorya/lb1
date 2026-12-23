// batman/, file unknown: status screen stages (0x00481070).

#include "../gameapi/area_unk.h"
#include "../gameapi/sfx_unk.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00478110
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

extern i32 dat_009c61d8[4];
extern i32 dat_00ad1fd0[4];
extern char dat_0093d674[];
void edSpline_RegisterSplineTypes(char *);

// FUNCTION: LEGOBATMAN 0x00478140
void Status_LoadVec(void) {
  edSpline_RegisterSplineTypes(dat_0093d674);
  dat_00ad1fd0[3] = dat_009c61d8[1];
  dat_00ad1fd0[0] = dat_009c61d8[2];
  dat_00ad1fd0[2] = dat_009c61d8[0];
  dat_00ad1fd0[1] = dat_009c61d8[3];
}

// FUNCTION: LEGOBATMAN 0x00478190
void Unk_00478190(void) {}

// FUNCTION: LEGOBATMAN 0x004781a0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x004781c0
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x00478210
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004782d0
static f32 NuCosApprox(i32 angle);

struct STATUS_STAGE_s {
  u8 pad0[0xc];
  i32 type; // 0x0c
  u8 pad10[0x1c - 0x10];
  u8 shown; // 0x1c
  u8 pad1d[0x20 - 0x1d];
  i32 state;    // 0x20
  f32 timer;    // 0x24
  f32 duration; // 0x28
};

struct STATUSPACKET_s {
  u8 pad0[0x20];
  AREADATA *area; // 0x20
  u8 pad24[0x28 - 0x24];
  i32 *score;                      // 0x28
  struct STATUSMISSION_s *mission; // 0x2c
  u8 pad30[0x6c - 0x30];
  f32 f6c;          // 0x6c
  f32 elapsed_time; // 0x70
  u8 pad1[0x80 - 0x74];
  u32 original_score; // 0x80
  i32 reward_score;   // 0x84
  u8 pad88[0xa8 - 0x88];
  u32 fa8; // 0xa8
  u8 pad2[0xb2 - 0xac];
  u8 mission_state;   // 0xb2
  u8 challenge_state; // 0xb3
  u8 padb4[0xbc - 0xb4];
  u32 fbc; // 0xbc
  u8 padc0[0xc5 - 0xc0];
  u8 bc5;   // 0xc5
  char bc6; // 0xc6
  u8 padc7;
  u8 bc8; // 0xc8
  u8 bc9; // 0xc9
  u8 padca[0x128 - 0xca];
  i16 area_id; // 0x128
  u8 pad12a[0x138 - 0x12a];
  STATUS_STAGE_s *stage; // 0x138
};

struct STATUSMISSION_s {
  u8 pad0[0x10];
  u16 time; // 0x10
};

void SetDrawGoldBrick(STATUSPACKET_s *packet, i32 draw);
void NextStatusStage(STATUSPACKET_s *packet);
void NewStatusRumbleBuzz(i32 pad, f32 duration, f32 delay, i32 mode);

void NextStatusStage(i32 a);
void FUN_00650410(i32 choice);

// FUNCTION: LEGOBATMAN 0x0047e790
void FUN_0047e790(i32 unused, i32 a) { NextStatusStage(a); }

struct IconDrawName;
struct nuhspecial_s;
void FUN_0061f8f0(i32 id, IconDrawName *name, f32 x, f32 y, f32 z, f32 scale,
                  i32 special_index, f32 alpha_a, f32 alpha_b, i32 draw_icon,
                  nuhspecial_s *special);
#define FUN_0073c990(e) ((i32)(e))
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha);

struct Unk47ea60Name {
  i16 text;
};
struct Unk47ea60Table {
  char *items; // entries of 0x50 bytes
};

// GLOBAL: LEGOBATMAN 0x009c6210
static i32 g_unk009c6210;
// GLOBAL: LEGOBATMAN 0x009c61f8
static u32 g_unk009c61f8;
// GLOBAL: LEGOBATMAN 0x009c6214
extern i32 g_unk009c6214;
// GLOBAL: LEGOBATMAN 0x009c6218
extern i32 g_unk009c6218;
// GLOBAL: LEGOBATMAN 0x00965a14
extern Unk47ea60Table *g_unk00965a14;
// GLOBAL: LEGOBATMAN 0x009363bc
extern i16 g_unk009363bc;
// GLOBAL: LEGOBATMAN 0x009363c0
extern i16 g_unk009363c0;
// GLOBAL: LEGOBATMAN 0x0093dd60
extern f32 g_unk0093dd60;
// GLOBAL: LEGOBATMAN 0x00966b58
extern i32 g_unk00966b58;
// GLOBAL: LEGOBATMAN 0x00966b5c
extern i32 g_unk00966b5c;
// GLOBAL: LEGOBATMAN 0x00ad1a08
extern i32 g_unk00ad1a08;
// GLOBAL: LEGOBATMAN 0x00a957f8
extern char **g_unk00a957f8;

// GLOBAL: LEGOBATMAN 0x00aca450
extern u32 g_unk00aca450;

// FUNCTION: LEGOBATMAN 0x0047e7a0
void FUN_0047e7a0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
  f32 previous = stage->timer;
  if (stage->state >= 0) {
    stage->timer = elapsed + stage->timer;
  }
  switch (stage->state) {
  case -1:
    return;
  case 0:
    g_unk009c6210 = 0;
    g_unk009c61f8 = packet->fa8;
    stage->duration = 0.15f;
    stage->state = 1;
    break;
  case 1:
    if (stage->timer >= stage->duration) {
      g_unk009c6210++;
      stage->timer = 0.0f;
    }
    if (g_unk009c6210 < 10) {
      break;
    }
    stage->timer = 0.0f;
    stage->duration = 3.0f;
    stage->state = 2;
    g_unk009c6210 = 0;
    do {
      if ((g_unk009c61f8 & (1 << g_unk009c6210)) == 0 &&
          (g_unk00aca450 & (1 << g_unk009c6210)) != 0) {
        stage->timer = 0.0f;
        PlaySfx("LegoClicks", 0);
        g_unk009c6214 = 0;
        break;
      }
      g_unk009c6210++;
    } while (g_unk009c6210 < 10);
    if (g_unk009c6210 == 10) {
      stage->duration = 1.0f;
      stage->state = 3;
      stage->timer = 0.0f;
    }
    break;
  case 2:
    if (previous < 2.5f && stage->timer >= 2.5f) {
      NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
    } else if (stage->timer > stage->duration) {
      g_unk009c61f8 |= 1 << g_unk009c6210;
      for (g_unk009c6210++; g_unk009c6210 < 10; g_unk009c6210++) {
        if ((g_unk009c61f8 & (1 << g_unk009c6210)) == 0 &&
            (g_unk00aca450 & (1 << g_unk009c6210)) != 0) {
          stage->timer = 0.0f;
          PlaySfx("LegoClicks", 0);
          g_unk009c6214 = 0;
          break;
        }
      }
    }
    if (g_unk009c6210 == 10) {
      stage->duration = 1.0f;
      stage->state = 3;
      stage->timer = 0.0f;
    }
    break;
  case 3:
    if (stage->timer > stage->duration) {
      NextStatusStage((i32)packet);
    }
    break;
  }
}

// GLOBAL: LEGOBATMAN 0x00ad1260
extern i16 g_unk00ad1260[];
i32 FUN_006409e0(i32 id);

// FUNCTION: LEGOBATMAN 0x0047f700
void FUN_0047f700(STATUS_STAGE_s *stage, STATUSPACKET_s *packet) {
  if (stage->state <= 0) {
    stage->state = 1;
  }
  while (g_unk00ad1260[stage->state - 1] != -1) {
    FUN_006409e0(g_unk00ad1260[stage->state - 1]);
    stage->state++;
  }
  NextStatusStage((i32)packet);
}

// FUNCTION: LEGOBATMAN 0x0047f770
void FUN_0047f770(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 dt) {
  switch (stage->state) {
  case -1:
    break;
  case 0:
    stage->duration = 1.0f;
    stage->timer += dt;
    if (stage->timer >= stage->duration) {
      stage->state = 1;
      if (g_unk00ad1260[0] == -1) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
        NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
        NextStatusStage(packet);
      } else {
        stage->timer = 0.0f;
        stage->duration = 3.0f;
      }
    }
    break;
  case 100:
    stage->state = 101;
    stage->timer = 0.0f;
    stage->duration = 1.0f;
    break;
  case 101:
    stage->timer += dt;
    if (stage->timer >= stage->duration) {
      NextStatusStage(packet);
    }
    break;
  default:
    stage->timer += dt;
    if (stage->timer >= stage->duration) {
      FUN_006409e0(g_unk00ad1260[stage->state - 1]);
      PlaySfx("LegoClicks", 0);
      stage->state++;
      stage->timer = 0.0f;
      stage->duration = 3.0f;
      if (g_unk00ad1260[stage->state - 1] == -1) {
        stage->state = 100;
      }
    }
    break;
  }
}

// STUB: LEGOBATMAN 0x0047ea60
void FUN_0047ea60(STATUS_STAGE_s *stage, i32 unused, i32 draw) {
  i32 i;
  i32 off;
  i32 id;
  u32 mask;
  f32 x;
  f32 y;
  f32 q;
  f32 r;
  f32 s;
  f32 t;
  f64 a;
  f32 sc;
  IconDrawName *name;

  if (!draw)
    return;
  switch (stage->state) {
  case -1:
  case 0:
    return;
  case 1:
    if (g_unk009c6210 < 0)
      return;
    off = 0;
    for (i = 0; i <= g_unk009c6210; i++) {
      mask = (1 << i) & g_unk009c61f8;
      if (mask) {
        if (g_unk00965a14->items[off + 0x18] == 0x62)
          id = g_unk009363bc;
        else
          id = g_unk009363c0;
      } else {
        id = -1;
      }
      if (i == g_unk009c6210) {
        r = stage->timer / stage->duration;
        q = (1.0 - ((f64)NuSinApprox(0x4000 - FUN_0073c990((f64)r * -32768.0)) +
                    1.0) *
                       0.5) *
            g_unk0093dd60;
        a = (f64)i / 10.0;
        x = NuSinApprox(FUN_0073c990(a * 65536.0)) * q;
        y = NuSinApprox(0x4000 - FUN_0073c990(a * -65536.0)) * q;
        sc = (f32)((f64)r * (f64)0.2f);
      } else {
        a = (f64)i / 10.0;
        x = NuSinApprox(FUN_0073c990(a * 65536.0)) * g_unk0093dd60;
        y = NuSinApprox(0x4000 - FUN_0073c990(a * -65536.0)) * g_unk0093dd60;
        r = 1.0f;
        sc = 0.2f;
      }
      name = mask ? (IconDrawName *)(g_unk00965a14->items + off) : 0;
      FUN_0061f8f0(id, name, x, y, 0.0f, sc, 0x86, r, r, 1, 0);
      off += 0x50;
    }
    return;
  case 2:
    off = 0;
    for (i = 0; off < 0x320; i++, off += 0x50) {
      mask = (1 << i) & g_unk009c61f8;
      if (mask) {
        if (g_unk00965a14->items[off + 0x18] == 0x62)
          id = g_unk009363bc;
        else
          id = g_unk009363c0;
      } else {
        id = -1;
      }
      a = (f64)i / 10.0;
      x = NuSinApprox(FUN_0073c990(a * 65536.0)) * g_unk0093dd60;
      y = NuSinApprox(0x4000 - FUN_0073c990(a * -65536.0)) * g_unk0093dd60;
      if (i != g_unk009c6210 || stage->timer < 2.5f) {
        name = mask ? (IconDrawName *)(g_unk00965a14->items + off) : 0;
        FUN_0061f8f0(id, name, x, y, 0.0f, 0.2f, 0x86, 1.0f, 1.0f, 1, 0);
      }
    }
    off = g_unk009c6210 * 0x50;
    name = (IconDrawName *)(g_unk00965a14->items + off);
    id = g_unk009363bc;
    if (g_unk00965a14->items[off + 0x18] != 0x62)
      id = g_unk009363c0;
    if (1.0f > stage->timer) {
      t = stage->timer;
      s = (f32)(NuSinApprox(FUN_0073c990(t * 16384.0 + 32768.0) + 0x4000) +
                1.0);
      FUN_0061f8f0(id, name, 0.0f, 0.0f, 0.0f, (f32)(t * (f64)0.2f), 0x86, s, s,
                   1, 0);
      SmartTextEx(
          g_unk00a957f8[(*(Unk47ea60Name **)(g_unk00965a14->items +
                                             g_unk009c6210 * 0x50 + 0x10))
                            ->text],
          0.0f, -0.25f, 1.0f, 0.5f, 0.5f, 0.5f, 0, g_unk00966b58, g_unk00966b5c,
          g_unk00ad1a08, 1.7f, 1, 0, 0, (u16)(s * 128.0));
      return;
    }
    if (2.0f > stage->timer) {
      FUN_0061f8f0(id, name, 0.0f, 0.0f, 0.0f, 0.2f, 0x86, 1.0f, 1.0f, 1, 0);
      SmartTextEx(
          g_unk00a957f8[(*(Unk47ea60Name **)(g_unk00965a14->items +
                                             g_unk009c6210 * 0x50 + 0x10))
                            ->text],
          0.0f, -0.25f, 1.0f, 0.5f, 0.5f, 0.5f, 0, g_unk00966b58, g_unk00966b5c,
          g_unk00ad1a08, 1.7f, 1, 0, 0, 0x80);
      return;
    }
    if (2.5f > stage->timer) {
      f32 u = stage->timer - 2.0;
      f32 w = 2.0 * u;
      f32 px =
          (NuSinApprox(FUN_0073c990(w * 16384.0 + 32768.0) + 0x4000) + 1.0) *
          g_unk0093dd60;
      a = (f64)g_unk009c6210 / 10.0;
      y = NuSinApprox(0x4000 - FUN_0073c990(a * -65536.0)) * px;
      x = NuSinApprox(FUN_0073c990(a * 65536.0)) * px;
      FUN_0061f8f0(id, name, x, y, 0.0f, 0.2f, 0x86, 1.0f, 1.0f, 1, 0);
      u = (f32)(u / 0.375);
      if (u > 0.0f) {
        if (!(u <= 1.0f))
          u = 1.0f;
      } else {
        u = 0.0f;
      }
      s = (f32)(NuSinApprox(FUN_0073c990((1.0f - u) * 16384.0 + 32768.0) +
                            0x4000) +
                1.0);
      SmartTextEx(
          g_unk00a957f8[(*(Unk47ea60Name **)(g_unk00965a14->items +
                                             g_unk009c6210 * 0x50 + 0x10))
                            ->text],
          0.0f, -0.25f, 1.0f, 0.5f, 0.5f, 0.5f, 0, g_unk00966b58, g_unk00966b5c,
          g_unk00ad1a08, 1.7f, 1, 0, 0, (u16)(s * 128.0));
      if (!g_unk009c6218) {
        PlaySfx("Char_Icon_Slide", 0);
        g_unk009c6218 = 1;
      }
      return;
    }
    a = (f64)g_unk009c6210 / 10.0;
    x = NuSinApprox(FUN_0073c990(a * 65536.0)) * g_unk0093dd60;
    y = NuSinApprox(0x4000 - FUN_0073c990(a * -65536.0)) * g_unk0093dd60;
    r = stage->timer - 2.5;
    r = r + r;
    r = 1.0 - NuSinApprox(FUN_0073c990(r * 16384.0 + 49152.0) + 0x4000);
    r = r * (f64)0.1f + (f64)0.2f;
    if (!g_unk009c6214) {
      PlaySfx("Char_Icon_App", 0);
      g_unk009c6214 = 1;
    }
    name = (IconDrawName *)(g_unk00965a14->items + g_unk009c6210 * 0x50);
    FUN_0061f8f0(id, name, x, y, 0.0f, r, 0x86, 1.0f, 1.0f, 1, 0);
    return;
  case 3:
    off = 0;
    for (i = 0; off < 0x320; i++, off += 0x50) {
      mask = (1 << i) & g_unk009c61f8;
      if (mask) {
        if (g_unk00965a14->items[off + 0x18] == 0x62)
          id = g_unk009363bc;
        else
          id = g_unk009363c0;
      } else {
        id = -1;
      }
      r = 1.0f - stage->timer / stage->duration;
      a = (f64)i / 10.0;
      x = NuSinApprox(FUN_0073c990(a * 65536.0)) * g_unk0093dd60;
      y = NuSinApprox(0x4000 - FUN_0073c990(a * -65536.0)) * g_unk0093dd60;
      name = mask ? (IconDrawName *)(g_unk00965a14->items + off) : 0;
      FUN_0061f8f0(id, name, x, y, 0.0f, 0.2f, 0x86, r, r, 1, 0);
    }
    return;
  }
}

struct COLLECTION_s {
  struct COLLECTID *list; // 0x00
  u16 count_x;            // 0x04
  u16 count_y;            // 0x06
  u8 pad8[0x10 - 0x8];
  f32 unknown_10; // 0x10
};
struct CollectEntry_s;
struct Unk00640b80Collection;
struct APICHARACTERMODELLIST_s;
struct TextFontView;
struct TextResetView;
struct Unk4a6580Cdata {
  u32 f0;
  u8 pad4[0x48 - 0x4];
};

COLLECTION_s *VehicleArea_GetCollection(AREADATA *area);
void Collection_Draw(Unk00640b80Collection *collection, f32 x, f32 y, f32 scale,
                     APICHARACTERMODELLIST_s *models, f32 alpha,
                     i32 hide_selected);
i32 InCollectList_Index(i32 id, CollectEntry_s *list, i32 count);
void Collection_GetPos(COLLECTION_s *collection, i32 id, float *x, float *y);
i32 Text_SelectFont(TextFontView *t);
void TextResetState_0059ef00(TextResetView *view);

// GLOBAL: LEGOBATMAN 0x009c58b8
extern COLLECTION_s g_unk009c58b8;
// GLOBAL: LEGOBATMAN 0x00965968
extern f32 g_unk00965968;
// GLOBAL: LEGOBATMAN 0x00943810
extern f32 g_unk00943810;
// GLOBAL: LEGOBATMAN 0x00ab0578
extern u8 *g_unk00ab0578;
// GLOBAL: LEGOBATMAN 0x00960894
extern struct WORLDINFO_s *g_unk00960894;
// GLOBAL: LEGOBATMAN 0x00acb81c
extern Unk4a6580Cdata *g_unk00acb81c;

// FUNCTION: LEGOBATMAN 0x0047f9b0
void FUN_0047f9b0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 draw) {
  COLLECTION_s *collection = (packet->fbc & 0x80)
                                 ? VehicleArea_GetCollection(packet->area)
                                 : &g_unk009c58b8;
  if (!draw)
    return;
  switch (stage->state) {
  case -1:
    break;
  case 0: {
    f32 start = -((1.0f - NuFabs(g_unk00965968)) + 1.0f);
    f32 pos = (g_unk00965968 - start) *
                  NuSinApprox(FUN_0073c990(
                      NuFdiv(stage->timer, stage->duration) * 16384.0)) +
              start;
    Collection_Draw((Unk00640b80Collection *)collection, 0.0f, pos,
                    collection->unknown_10, 0, 1.0f, 0);
    break;
  }
  case 100:
  case 101: {
    f32 fade;
    if (stage->state <= 100)
      fade = 1.0f;
    else
      fade = 1.0f - NuFdiv(stage->timer, stage->duration);
    Collection_Draw((Unk00640b80Collection *)collection, 0.0f, g_unk00965968,
                    collection->unknown_10, 0, fade, 0);
    break;
  }
  default: {
    i32 id = g_unk00ad1260[stage->state - 1];
    if (id == -1)
      break;
    Collection_Draw((Unk00640b80Collection *)collection, 0.0f, g_unk00965968,
                    collection->unknown_10, 0, 1.0f, 0);
    f32 x = 0.0f;
    f32 y = 0.5f;
    f32 size = 0.4f;
    f32 alpha;
    f32 fade;
    f32 px;
    f32 py;
    f32 t;
    if (stage->timer < 0.5f) {
      if (stage->timer > 0.25f && g_unk009c6214 == 0) {
        PlaySfx("Char_Icon_App", 0);
        g_unk009c6214 = 1;
      }
      px = 0.0f;
      t = stage->timer * 2.0f;
      alpha = t;
      fade = NuSinApprox(FUN_0073c990(t * 16384.0));
    } else if (stage->timer < 2.0f) {
      fade = 1.0f;
      alpha = 1.0f;
      g_unk009c6214 = 0;
      g_unk009c6218 = 0;
    } else {
      t = (f32)(stage->timer - 2.0);
      alpha = 1.0f;
      fade = 1.0f - NuSinApprox(FUN_0073c990(t * 16384.0));
      if (g_unk009c6218 == 0) {
        PlaySfx("Char_Icon_Slide", 0);
        g_unk009c6218 = 1;
      }
      t = (f32)(1.0 -
                (NuSinApprox(0x4000 - FUN_0073c990(t * -32768.0)) + 1.0f) *
                    0.5);
      if (InCollectList_Index(id, (CollectEntry_s *)collection->list,
                              collection->count_y) != -1) {
        Collection_GetPos(collection, id, &px, &py);
        f32 target = collection->unknown_10 * g_unk00943810;
        if (g_unk00ab0578 != 0 && g_unk00ab0578[0xc] != 0)
          target = (f32)(target * 0.875);
        x = x + (px - x) * t;
        y = y + (py - y) * t;
        size = size + (target - size) * t;
      }
    }
    FUN_0061f8f0(id, 0, x, y, 0.0f, size, 0x86, alpha, alpha, 1, 0);
    Text_SelectFont((TextFontView *)g_unk00960894);
    SmartTextEx(g_unk00a957f8[g_unk00acb81c[id].f0], 0.0f, 0.06f, 1.0f, 0.5f,
                0.5f, 0.5f, 0, g_unk00966b58, g_unk00966b5c, g_unk00ad1a08,
                1.7f, 1, 0, 0, FUN_0073c990(fade * 128.0));
    TextResetState_0059ef00((TextResetView *)g_unk00960894);
    break;
  }
  }
}

// GLOBAL: LEGOBATMAN 0x009c61fc
static u16 g_unk009c61fc;
// GLOBAL: LEGOBATMAN 0x009cca78
extern f32 g_unk009cca78;

// FUNCTION: LEGOBATMAN 0x0047ff80
void FUN_0047ff80(STATUS_STAGE_s *stage, STATUSPACKET_s *packet) {
  if (stage->type == 0x1a && packet->challenge_state == 2) {
    *packet->score = packet->reward_score;
  }
  if (stage->type == 0x17 && packet->mission_state == 2) {
    *packet->score = packet->reward_score;
  }
  NextStatusStage((i32)packet);
}

// FUNCTION: LEGOBATMAN 0x0047ffe0
void FUN_0047ffe0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
  switch (stage->state) {
  case 0:
    stage->state = 1;
    stage->timer = 0.0f;
    g_unk009c61fc = 0;
    stage->duration = 4.5f;
    break;
  case 1: {
    SetDrawGoldBrick(packet, 1);
    f32 previous = stage->timer;
    stage->timer += elapsed;
    if (stage->timer < 0.5f) {
      g_unk009c61fc += (i16)((f64)elapsed * 65536.0 * 4.0);
    } else if (stage->timer < 1.0f) {
      g_unk009c61fc = 0;
    } else if (stage->timer < 1.5f) {
      g_unk009c61fc += (i16)((f64)elapsed * 65536.0 * 4.0);
    } else if (stage->timer > stage->duration - 0.5) {
      g_unk009c61fc += (i16)((f64)elapsed * 65536.0 * 4.0);
    } else {
      g_unk009c61fc = 0;
    }
    if (stage->timer >= stage->duration) {
      if (packet->stage->type == 0x1a && packet->challenge_state == 2) {
        *packet->score = packet->reward_score;
      }
      if (packet->stage->type == 0x17 && packet->mission_state == 2) {
        *packet->score = packet->reward_score;
      }
      NextStatusStage((i32)packet);
      return;
    }
    if (previous < 0.5f && stage->timer >= 0.5f) {
      if (packet->stage->type == 0x17 && packet->mission_state == 3) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      } else if (packet->stage->type == 0x1a && packet->challenge_state == 3) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      } else {
        GameAudio_PlaySfx(0x3e, 0, 0, 0);
      }
      NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
      return;
    }
    if (previous < 1.5f && stage->timer >= 1.5f) {
      if (packet->stage->type == 0x17 && packet->mission_state == 3) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      } else if (packet->stage->type == 0x1a && packet->challenge_state == 3) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      } else {
        GameAudio_PlaySfx(0x3e, 0, 0, 0);
      }
      NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
      return;
    }
    if ((packet->stage->type == 0x1a && packet->challenge_state == 2) ||
        (stage->type == 0x17 && packet->mission_state == 2)) {
      f32 reward_end = stage->duration - 0.75;
      if (previous < reward_end && stage->timer >= reward_end) {
        g_unk009cca78 = 1.5f;
        NewStatusRumbleBuzz(-1, 0.0f, 0.1f, 0);
        PlaySfx("Shop_BuyCheat", 0);
      } else if (stage->timer >= 0.75f && stage->timer < reward_end) {
        PlaySfx("PickupCoin", 0);
      }
    }
    break;
  }
  }
}

// GLOBAL: LEGOBATMAN 0x009cd74c
extern i16 g_unk009cd74c;
// GLOBAL: LEGOBATMAN 0x009cd750
extern i16 g_unk009cd750;
// GLOBAL: LEGOBATMAN 0x009cda78
extern i16 g_unk009cda78;
// GLOBAL: LEGOBATMAN 0x009cda7c
extern i16 g_unk009cda7c;
// GLOBAL: LEGOBATMAN 0x009cd898
extern i16 g_unk009cd898;
// GLOBAL: LEGOBATMAN 0x009cd6f4
extern i16 g_unk009cd6f4;
// GLOBAL: LEGOBATMAN 0x009cd70c
extern i16 g_unk009cd70c;
// GLOBAL: LEGOBATMAN 0x0093dc50
extern f32 g_unk0093dc50;
// GLOBAL: LEGOBATMAN 0x00966b50
extern f32 g_unk00966b50;
// GLOBAL: LEGOBATMAN 0x00943808
extern f32 STATSPOSY;
// GLOBAL: LEGOBATMAN 0x0094380c
extern f32 g_unk0094380c;

extern AREADATA *ADataList;
void FUN_0064c5d0(void *text, u16 angle, f32 x, f32 y, f32 scale, u32 colour,
                  i32 mode);
void IncreaseScore(u32 *total, unsigned __int64 amount, i32 apply_multiplier);
void CoinTotal_Draw(i32 total, f32 y, f32 scale, i32 remember_positions,
                    f32 icon_phase, i32 red, i32 green, i32 blue);
void Text_MakeTime(float time, i32 show_hours, i32 show_minutes,
                   i32 show_centiseconds, char *text);
extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                       f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                       u8 green, u8 blue);

#define STATUS_RGBA(r, g, b, a)                                                \
  (((((((b) & 0xff) | ((a) << 8)) << 8) | ((g) & 0xff)) << 8) | ((r) & 0xff))

// STUB: LEGOBATMAN 0x00480420
void FUN_00480420(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
  char text[256];
  if (current == 0) {
    return;
  }
  if (stage->state > 0) {
    f32 alpha1;
    f32 scale1;
    f32 alpha2;
    f32 scale2;
    u16 angle1;
    u16 angle2;
    if (stage->timer < 0.5f) {
      scale1 = alpha1 = stage->timer / 0.5f;
      angle1 = g_unk009c61fc;
      angle2 = 0;
      alpha2 = 0.0f;
      scale2 = 0.0f;
    } else if (stage->timer < 1.0f) {
      angle1 = 0;
      angle2 = 0;
      alpha1 = 1.0f;
      scale1 = 1.0f;
      alpha2 = 0.0f;
      scale2 = 0.0f;
    } else if (stage->timer < 1.5f) {
      alpha1 = 1.0f;
      angle1 = 0;
      scale1 = 1.0f;
      angle2 = (u16)-g_unk009c61fc;
      scale2 = alpha2 = (stage->timer - 1.0) / 0.5f;
    } else if (stage->timer > stage->duration - 0.5) {
      alpha2 = stage->duration - stage->timer;
      angle1 = g_unk009c61fc;
      angle2 = (u16)-g_unk009c61fc;
      alpha2 = alpha2 / 0.5f;
      scale2 = alpha2;
      alpha1 = alpha2;
      scale1 = alpha2;
    } else {
      angle2 = 0;
      angle1 = 0;
      alpha2 = 1.0f;
      scale2 = 1.0f;
      alpha1 = 1.0f;
      scale1 = 1.0f;
    }
    if (alpha1 > 0.0f) {
      i32 a1 = alpha1 * 255.0;
      i32 a2 = alpha2 * 255.0;
      if (stage->type == 0xd) {
        FUN_0064c5d0(
            g_unk00a957f8[g_unk009cd74c], angle1, 0.0f, scale1 * g_unk00966b50,
            scale1,
            STATUS_RGBA(g_unk00966b58, g_unk00966b5c, g_unk00ad1a08, a1), 0);
        FUN_0064c5d0(
            g_unk00a957f8[g_unk009cd750], angle2, 0.0f, -g_unk00966b50 * scale2,
            scale2,
            STATUS_RGBA(g_unk00966b58, g_unk00966b5c, g_unk00ad1a08, a2), 0);
      } else if (stage->type == 8) {
        FUN_0064c5d0(
            g_unk00a957f8[g_unk009cda78], angle1, 0.0f, scale1 * g_unk00966b50,
            scale1,
            STATUS_RGBA(g_unk00966b58, g_unk00966b5c, g_unk00ad1a08, a1), 0);
        FUN_0064c5d0(
            g_unk00a957f8[g_unk009cda7c], angle2, 0.0f, -g_unk00966b50 * scale2,
            scale2,
            STATUS_RGBA(g_unk00966b58, g_unk00966b5c, g_unk00ad1a08, a2), 0);
      } else if (stage->type == 0x17) {
        i32 red;
        i32 green;
        i32 blue;
        if (packet->mission_state == 2) {
          red = green = blue = 0xff;
        } else {
          red = g_unk00966b58;
          green = g_unk00966b5c;
          blue = g_unk00ad1a08;
        }
        FUN_0064c5d0(g_unk00a957f8[g_unk009cd898], angle2, 0.0f,
                     scale2 * g_unk00966b50, scale2,
                     STATUS_RGBA(red, green, blue, a2), 0);
      } else if (stage->type == 0x1a) {
        i32 red;
        i32 green;
        i32 blue;
        i32 id;
        if (packet->challenge_state == 2) {
          id = g_unk009cd6f4;
          red = green = blue = 0xff;
        } else {
          red = g_unk00966b58;
          green = g_unk00966b5c;
          blue = g_unk00ad1a08;
          id = g_unk009cd70c;
        }
        FUN_0064c5d0(g_unk00a957f8[id], angle2, 0.0f, 0.0f, g_unk0093dc50,
                     STATUS_RGBA(red, green, blue, a2), 0);
      }
    }
  }
  if (stage->type == 0x17 || stage->type == 0x1a) {
    if ((stage->type == 0x1a && packet->challenge_state == 2) ||
        (stage->type == 0x17 && packet->mission_state == 2)) {
      f32 progress;
      f32 slide;
      f32 coin_slide;
      u32 score;
      f32 time;
      if (stage->timer < 0.75f) {
        slide = stage->timer / 0.7f;
        progress = 0.0f;
      } else {
        time = stage->duration - 0.75;
        if (stage->timer < time) {
          slide = 1.0f;
          progress = (stage->timer - 0.75f) / (time - 0.75f);
        } else {
          slide = 1.0f - (stage->timer - time) / 0.75f;
          progress = 1.0f;
        }
      }
      coin_slide = slide;
      if (stage->timer >= 0.75f) {
        coin_slide = 1.0f;
      }
      score = packet->original_score;
      IncreaseScore(&score,
                    (i64)((u32)(packet->reward_score - packet->original_score) *
                          progress),
                    0);
      CoinTotal_Draw(score,
                     (STATSPOSY - g_unk0094380c) *
                             NuSinApprox((i32)(coin_slide * 16384.0)) +
                         g_unk0094380c,
                     g_unk009cca78, 1, 1.0f, g_unk00966b58, g_unk00966b5c,
                     g_unk00ad1a08);
      if (stage->type == 0x1a) {
        time = packet->mission->time - packet->elapsed_time;
        if (time < 0.0f) {
          time = 0.0f;
        }
        Text_MakeTime((1.0f - progress) * time, 0, 1, 1, text);
        Text3D(text, 0.0f,
               -((STATSPOSY - g_unk0094380c) *
                     NuSinApprox((i32)(slide * 16384.0)) +
                 g_unk0094380c),
               1.0f, 0.6f, 0.6f, 0.6f, 0, g_unk00966b58, g_unk00966b5c,
               g_unk00ad1a08);
      }
      if (stage->type == 0x17) {
        time = ADataList[packet->area_id].challenge_trial_time -
               packet->elapsed_time;
        if (time < 0.0f) {
          time = 0.0f;
        }
        Text_MakeTime((1.0f - progress) * time, 0, 1, 1, text);
        Text3D(text, 0.0f,
               -((STATSPOSY - g_unk0094380c) *
                     NuSinApprox((i32)(slide * 16384.0)) +
                 g_unk0094380c),
               1.0f, 0.6f, 0.6f, 0.6f, 0, g_unk00966b58, g_unk00966b5c,
               g_unk00ad1a08);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00480db0
void Unk_00480db0(void *stage, STATUSPACKET_s *packet) {
  NextStatusStage(packet);
}

// GLOBAL: LEGOBATMAN 0x00ad1270
extern i32 g_unk00ad1270;

// FUNCTION: LEGOBATMAN 0x00480dc0
void FUN_00480dc0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
  switch (stage->state) {
  case 0:
    stage->timer = 0.0f;
    stage->state = 1;
    stage->duration = packet->bc9 != 0 ? 4.0f : 0.5f;
    g_unk00ad1270 = 1;
    break;
  case 1: {
    f32 previous = stage->timer;
    f32 now = stage->timer + elapsed;
    stage->timer = now;
    if (stage->duration <= now) {
      NextStatusStage((i32)packet);
    } else if (packet->bc9 != 0 && previous < 0.5f && now >= 0.5f) {
      GameAudio_PlaySfx(0x3e, 0, 0, 0);
      NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
    }
    break;
  }
  }
}

// FUNCTION: LEGOBATMAN 0x00480f10
void FUN_00480f10(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
  if (current == 0) {
    return;
  }
  if (stage->state > 0 && packet->bc9 != 0) {
    f32 alpha;
    if (stage->timer < 0.5f) {
      alpha = (f64)stage->timer * 2.0;
    } else if (stage->timer < 3.5) {
      alpha = 1.0f;
    } else {
      alpha = 1.0 - ((f64)stage->timer - 3.5) * 2.0;
    }
    if (alpha > 0.0f) {
      i32 opacity = (i32)((f64)alpha * 128.0);
      SmartTextEx(g_unk00a957f8[g_unk009cd74c], 0.0f, 0.5f, 1.0f, g_unk0093dc50,
                  g_unk0093dc50, g_unk0093dc50, 0, g_unk00966b58, g_unk00966b5c,
                  g_unk00ad1a08, 1.7f, 1, 0, 0, opacity);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00481060
void Unk_00481060(void) {}

// FUNCTION: LEGOBATMAN 0x00481070
void BonusTime_Update(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 dt) {
  f32 prev;
  f32 now;
  switch (stage->state) {
  case 0:
    stage->state = 1;
    stage->timer = 0.0f;
    stage->duration = 4.0f;
    break;
  case 1:
    SetDrawGoldBrick(packet, packet->bc6);
    prev = stage->timer;
    now = stage->timer + dt;
    stage->timer = now;
    if (stage->duration <= now) {
      NextStatusStage(packet);
      return;
    }
    if (prev < 0.5f && now >= 0.5f) {
      if (packet->f6c != 0.0f)
        PlaySfx("StatusAward", 0);
      else
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
    }
    break;
  }
}

struct GIZFLOW_s;
struct FLOWBOX_s;
struct GIZAIMESSAGESYS_s;

struct GIZAIMESSAGE_s {
  u8 pad0[0x28];
  f32 value; // 0x28
};

// GLOBAL: LEGOBATMAN 0x00ad210c
extern GIZAIMESSAGESYS_s *gizaimessagesys;

GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys, const char *name,
                                  GIZAIMESSAGE_s *def);

struct Unk0064cdd0Entry;
void FUN_006506c0(Unk0064cdd0Entry *entry, u32 *src);
extern char dat_0093d7b0[];
extern char dat_009c621c[];
extern f32 flt_00851120;

struct Unk4818e0Player {
  char pad0[0xb2];
  char b2;
  char b3;
  char pad4[0x8];
  u32 flags;
  char pad_c0[8];
  char c8;
};
struct Unk4818e0State {
  char pad0[0x20];
  i32 state;
  f32 t;
  f32 limit;
};
extern f32 flt_0085898c;
i32 MenuAutosaveBusyCheck(void);
i32 TriggerAutoSave(void);
void FUN_004f9aa0(void);
extern "C" void NewMenuBatte(i32 a, i32 b, i32 c);

struct StatusPacket64;
void FUN_0064fa60(StatusPacket64 *packet, f32 position, i32 alpha);

static __forceinline f32 getFinishedStatusAlpha(STATUSPACKET_s *packet) {
  if (packet->stage->type == 12 || packet->stage->type == 11 ||
      packet->stage->type == 10)
    return 0.0f;
  if (packet->stage == 0)
    return 0.0f;
  return 1.0f;
}

// FUNCTION: LEGOBATMAN 0x004811a0
void FUN_004811a0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
  f32 alpha;
  if (current != 0) {
    if (stage->state > 0) {
      f32 time = 0.0f;
      if (stage->timer < 0.5f) {
        alpha = (f64)stage->timer + (f64)stage->timer;
      } else {
        alpha = 1.0f;
        if (stage->timer < 3.0f) {
          time = 0.0f;
        } else {
          time = (f64)stage->timer - 3.0;
        }
      }
      {
        i32 opacity = (i32)((f64)alpha * 128.0);
        i32 angle = (i32)((f64)time * -32768.0);
        f32 position = 1.0 - ((f64)NuSinApprox(0x4000 - angle) + 1.0) * 0.5;
        FUN_0064fa60((StatusPacket64 *)packet, position, opacity);
      }
    }
  } else if (stage->shown != 0) {
    alpha = getFinishedStatusAlpha(packet);
    i32 opacity = (i32)((f64)alpha * 128.0);
    FUN_0064fa60((StatusPacket64 *)packet, 1.0f, opacity);
  }
}

// FUNCTION: LEGOBATMAN 0x004812f0
void Unk_004812f0(void) {}

struct GAMEMESSAGE_s;
typedef struct ADDGAMEMSG_s {
  char *text;       // 0x00
  void *position;   // 0x04
  void *target;     // 0x08
  f32 scale;        // 0x0c
  f32 target_scale; // 0x10
  u8 red;           // 0x14
  u8 green;         // 0x15
  u8 blue;          // 0x16
  u8 alpha;         // 0x17
  u32 flags;        // 0x18
  f32 duration;     // 0x1c
  f32 delay;        // 0x20
  u32 pad24;
  void *p28; // 0x28
  u32 pad2c[3];
  void (*end_fn)(GAMEMESSAGE_s *); // 0x38
  u32 pad3c[4];
  i8 player; // 0x4c
  u8 b4d;
  u8 b4e;
  u8 b4f; // 0x4f
} ADDGAMEMSG;

void *AddGameMsg(ADDGAMEMSG *message);
void FUN_004de370(f32 y, i32 active0, i32 active1, f32 alpha, i32 *scores);
extern "C" int sprintf(char *buf, const char *fmt, ...);

// GLOBAL: LEGOBATMAN 0x00960c98
extern ADDGAMEMSG AddGameMsg_Default;
// GLOBAL: LEGOBATMAN 0x00ab0878
extern i32 g_unk00ab0878[];
// GLOBAL: LEGOBATMAN 0x00ad12a4
extern f32 g_unk00ad12a4;
// GLOBAL: LEGOBATMAN 0x00ad1958
extern u8 g_unk00ad1958[];
// GLOBAL: LEGOBATMAN 0x009cd788
extern i16 g_unk009cd788;

// FUNCTION: LEGOBATMAN 0x00481300
void BonusWin_Update(STATUS_STAGE_s *stage, STATUSPACKET_s *packet,
                     f32 elapsed) {
  switch (stage->state) {
  case 0:
    stage->state = 1;
    stage->timer = 0.0f;
    stage->duration = 4.0f;
    break;
  case 1: {
    f32 previous = stage->timer;
    f32 accumulated = stage->timer + elapsed;
    stage->timer = accumulated;
    if (stage->duration <= accumulated) {
      NextStatusStage((i32)packet);
    } else if (previous < 2.0f && accumulated >= 2.0f) {
      ADDGAMEMSG message = AddGameMsg_Default;
      char text[256];
      nuvec_s position;
      PlaySfx("TrueJedi_100pc", 0);
      NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
      g_unk00ab0878[(packet->fbc >> 5) & 1]++;
      sprintf(text, "%i", g_unk00ab0878[(packet->fbc >> 5) & 1]);
      if ((packet->fbc & 0x20) == 0) {
        position.x = -0.015f;
        message.b4f = 8;
      } else {
        position.x = 0.015f;
        message.b4f = 2;
      }
      position.y = STATSPOSY;
      position.z = 1.0f;
      message.text = text;
      message.position = &position;
      message.target = &position;
      message.scale = 0.7f;
      message.target_scale = 2.1f;
      message.flags = 0x4028;
      message.duration = 1.0f;
      AddGameMsg(&message);
    } else if (accumulated < 2.0f && (f64)NuFmod(previous, 0.2f) < (f64)0.1f &&
               (f64)NuFmod(stage->timer, 0.2f) >= (f64)0.1f) {
      PlaySfx("PickupHeart", 0);
    }
    break;
  }
  }
}

static inline f32 StatusFinishedAlpha(STATUSPACKET_s *packet) {
  if (packet->stage->type == 12 || packet->stage->type == 11 ||
      packet->stage->type == 10 || packet->stage == 0) {
    return 0.0f;
  }
  return 1.0f;
}

// FUNCTION: LEGOBATMAN 0x00481630
void BonusWin_Draw(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
  if (current != 0) {
    if (stage->state == 0) {
      g_unk00ad12a4 = 0.0f;
      return;
    }
    if (stage->timer >= 0.5f) {
      g_unk00ad12a4 = 1.0f;
    } else {
      g_unk00ad12a4 = (f64)stage->timer + (f64)stage->timer;
    }
    if (stage->timer < 2.0f && (f64)NuFmod(stage->timer, 0.2f) >= (f64)0.1f) {
      i32 second = (packet->fbc >> 5) & 1;
      f32 winner_x = second == 0 ? -0.675f : 0.675f;
      i32 opacity = (i32)((f64)g_unk00ad12a4 * 128.0);
      SmartTextEx(g_unk00a957f8[g_unk009cd788], winner_x, STATSPOSY, 1.0f, 0.7f,
                  0.7f, 0.7f, second != 0 ? 8 : 2, 0, 255, 0, 0.35f, 1, 0, 0,
                  opacity);
    }
    FUN_004de370(STATSPOSY, g_unk00ad1958[0], g_unk00ad1958[1], g_unk00ad12a4,
                 g_unk00ab0878);
  } else if (stage->shown != 0) {
    f32 alpha = StatusFinishedAlpha(packet);
    if (packet->stage->type != 0x19) {
      FUN_004de370(STATSPOSY, g_unk00ad1958[0], g_unk00ad1958[1], alpha,
                   g_unk00ab0878);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00481860
void FUN_00481860(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
  if (stage->state >= 0) {
    stage->timer = (f64)elapsed + (f64)stage->timer;
  }
  if (stage->timer >= stage->duration) {
    NextStatusStage((i32)packet);
    if (packet->bc6 < packet->bc5 - 1) {
      stage->duration = 0.1f;
    } else {
      FUN_00650410(packet->bc8);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004818e0
void FUN_004818e0(Unk4818e0State *s, Unk4818e0Player *p, f32 dt) {
  f32 x;
  switch (s->state) {
  case 0:
    s->state = 1;
    s->t = 0.0f;
    s->limit = flt_0085898c;
    return;
  case 1:
    x = dt + s->t;
    s->t = x;
    if (s->limit < x) {
      if (MenuAutosaveBusyCheck() == 0) {
        s->state = 2;
        FUN_004f9aa0();
        if (TriggerAutoSave() == 0) {
          s->state = 3;
          NewMenuBatte(1000, -1, -1);
        }
      }
    }
    return;
  case 2:
  case 3:
    if (MenuAutosaveBusyCheck() == 0) {
      s->state = 4;
      s->t = 0.0f;
      s->limit = 1.0f;
    }
    return;
  case 4:
    x = dt + s->t;
    s->t = x;
    if (s->limit <= x) {
      u32 f = p->flags;
      if (!(f & 0x400) && p->c8 == 0 && !(f & 0x40) && p->b3 == 0 &&
          p->b2 == 0) {
        p->flags = f | 0x1000;
      }
      NextStatusStage((i32)p);
    }
    return;
  }
}

// GLOBAL: LEGOBATMAN 0x00a97d70
extern f32 g_unk00a97d70;

// FUNCTION: LEGOBATMAN 0x00481a70
void FUN_00481a70(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
  switch (stage->state) {
  case 0:
    stage->state = 1;
    stage->timer = 0.0f;
    stage->duration = 0.6f;
    break;
  case 1: {
    f32 now = stage->timer;
    now += elapsed;
    stage->timer = now;
    if (stage->timer >= stage->duration) {
      FUN_00650410(packet->bc8);
      g_unk00a97d70 = 1.0f;
    }
    break;
  }
  }
}

// FUNCTION: LEGOBATMAN 0x00481af0
void FUN_00481af0(void) {
  u32 buf[12];
  memset(buf, 0, sizeof(buf));
  *(f32 *)&buf[8] = flt_00851120;
  buf[0] = (u32)dat_009c621c;
  buf[1] = 0x4014e7;
  buf[3] = 0x4012da;
  buf[2] = 0x40191a;
  buf[5] = 0x401a41;
  buf[6] = 0x64f380;
  buf[7] = 0x64f480;
  buf[4] = 0x40287e;
  FUN_006506c0((Unk0064cdd0Entry *)dat_0093d7b0, buf);
}

// FUNCTION: LEGOBATMAN 0x00482ed0
void GizAction_SetAIMessage(GIZFLOW_s *flow, FLOWBOX_s *box, char **params,
                            int count) {
  f32 value = 0.0f;
  i32 mode = 0;
  char *name = 0;
  for (i32 index = 0; index < count; index++) {
    char *argument = NuStrIStr(params[index], "Name");
    if (argument != 0)
      name = argument + NuStrLen("Name") + 1;
    else if ((argument = NuStrIStr(params[index], "Val")) != 0) {
      argument += NuStrLen("Val") + 1;
      value = NuAToF(argument);
    } else if ((argument = NuStrIStr(params[index], "increment=")) != 0) {
      argument += NuStrLen("increment=");
      value = NuAToF(argument);
      mode = 1;
    } else if ((argument = NuStrIStr(params[index], "decrement=")) != 0) {
      argument += NuStrLen("decrement=");
      value = NuAToF(argument);
      mode = -1;
    }
  }
  GIZAIMESSAGE_s *message = CheckGizAIMessage(gizaimessagesys, name, 0);
  switch (mode) {
  case 0:
    message->value = value;
    break;
  case 1:
    message->value = message->value + value;
    break;
  case -1:
    message->value = message->value - value;
    break;
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_status_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
}
