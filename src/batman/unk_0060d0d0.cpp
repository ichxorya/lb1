// batman/unk_0060d0d0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/common.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0060d0d0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0060d0d0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// GLOBAL: LEGOBATMAN 0x00aca8cc
extern i32 g_unk_00aca8cc;
// GLOBAL: LEGOBATMAN 0x00aca8d0
extern i32 g_unk_00aca8d0;
// FUNCTION: LEGOBATMAN 0x0060d0f0
void Unk_SetPair_0060d0f0(i32 a, i32 b) {
  g_unk_00aca8cc = a;
  g_unk_00aca8d0 = b;
}

typedef struct LEVELDATA_s {
  char dir[0x40];       // 0x00
  char name[0x20];      // 0x40
  i16 name_id;          // 0x60
  i16 index;            // 0x62
  u32 flags;            // 0x64
  void (*fns[8])(void); // 0x68
  u8 pad88[0x90 - 0x88];
  f32 farclip_hack;          // 0x90
  f32 nearclip;              // 0x94
  i16 farclip;               // 0x98
  u8 backr_top;              // 0x9a
  u8 backr_bottom;           // 0x9b
  u8 backg_top;              // 0x9c
  u8 backg_bottom;           // 0x9d
  u8 backb_top;              // 0x9e
  u8 backb_bottom;           // 0x9f
  i16 sfx_ambient;           // 0xa0
  i16 max_ter_platforms;     // 0xa2
  i16 max_ter_groups;        // 0xa4
  i16 music_other_index;     // 0xa6
  u8 mipmapmode;             // 0xa8
  u8 blobshadow_alpha;       // 0xa9
  char dfs_mode;             // 0xaa
  char area_index;           // 0xab
  f32 cam_tilt;              // 0xac
  f32 hover_height;          // 0xb0
  u8 waterripple_startcol_r; // 0xb4
  u8 waterripple_startcol_g; // 0xb5
  u8 waterripple_startcol_b; // 0xb6
  u8 waterripple_startcol_a; // 0xb7
  u8 waterripple_endcol_r;   // 0xb8
  u8 waterripple_endcol_g;   // 0xb9
  u8 waterripple_endcol_b;   // 0xba
  u8 waterripple_endcol_a;   // 0xbb
  f32 waterripple_life;      // 0xbc
  f32 cam_pullback_dist;     // 0xc0
  f32 cam_lateral_dist;      // 0xc4
  f32 cam_look_rot_mul_x;    // 0xc8
  f32 cam_look_rot_mul_y;    // 0xcc
  f32 reflect_y;             // 0xd0
  i32 shadowtype;            // 0xd4
  char area_level_index;     // 0xd8
  u8 blob_shadow_fade_near;  // 0xd9
  u8 blob_shadow_fade_far;   // 0xda
  u8 campos_seek;            // 0xdb
  u8 camang_seek;            // 0xdc
  u8 reflect_range;          // 0xdd
  u8 raycaststep;            // 0xde
  u8 plat_scan_dist;         // 0xdf
  f32 conveyor_x_speed;      // 0xe0
  f32 conveyor_z_speed;      // 0xe4
  f32 char_clip_dist;        // 0xe8
  u8 padec[0x130 - 0xec];
  i32 music_tracks[3][2];  // 0x130
  f32 slide_speed;         // 0x148
  f32 lateral_slide_speed; // 0x14c
} LEVELDATA;

struct NuPadUnk006dd5b0;
void NuPadUnk006dd5b0(struct NuPadUnk006dd5b0 *p);
NUFPAR *NuFParCreate(char *filename);
int NuFParGetLine(NUFPAR *parser);
int NuFParGetWord(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
int NuStrICmp(const char *a, const char *b);
int NuStrLen(const char *s);
int NuStrCpy(char *dst, const char *src);
void Unk_0060d010(void);

// GLOBAL: LEGOBATMAN 0x00963184
extern i32 g_unk00963184;
// GLOBAL: LEGOBATMAN 0x00aca8ac
extern LEVELDATA *g_unk00aca8ac;
// GLOBAL: LEGOBATMAN 0x00aca8b0
extern LEVELDATA *g_unk00aca8b0;

// FUNCTION: LEGOBATMAN 0x0060d110
LEVELDATA *Levels_ConfigureList(char *path, VARIPTR *buffer,
                                VARIPTR *buffer_end, i32 max_count,
                                i32 *count_out,
                                void (*set_defaults_fn)(LEVELDATA *)) {
  NUFPAR *parser;
  LEVELDATA *level_data;
  LEVELDATA *current_level;
  i32 in_level_config;
  i32 level_count;

  parser = NuFParCreate(path);
  if (parser == 0) {
    ((void (*)(char *))Unk_0060d010)(path);
  }
  g_unk00963184 = max_count;
  level_data = (LEVELDATA *)((buffer->addr + 3) & ~3u);
  buffer->void_ptr = level_data;
  current_level = level_data;
  level_count = 0;
  in_level_config = 0;

  while (NuFParGetLine(parser) != 0) {
    NuFParGetWord(parser);
    if (parser->word_buf[0] == '\0') {
      continue;
    }

    if (in_level_config) {
      if (NuStrICmp(parser->word_buf, "level_end") == 0) {
        in_level_config = 0;
        if (current_level->dir[0] == '\0' || current_level->name[0] == '\0' ||
            (current_level->flags & 0x200) != 0) {
          continue;
        }

        if ((current_level->flags & 0x10000) != 0) {
          g_unk00aca8ac = current_level;
        }
        if ((current_level->flags & 0x20000) != 0) {
          g_unk00aca8b0 = current_level;
        }

        level_count++;
        current_level++;
        continue;
      }

      if (NuStrICmp(parser->word_buf, "dir") == 0) {
        if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 0x40) {
          NuStrCpy(current_level->dir, parser->word_buf);
        }
      } else if (NuStrICmp(parser->word_buf, "file") == 0) {
        if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 0x20) {
          NuStrCpy(current_level->name, parser->word_buf);
        }
      }

      if (NuStrICmp(parser->word_buf, "test_level") == 0) {
        current_level->flags |= 0x200;
      } else if (NuStrICmp(parser->word_buf, "hub_level") == 0) {
        current_level->flags |= 0x1000000;
      } else if (NuStrICmp(parser->word_buf, "shop_level") == 0) {
        current_level->flags |= 0x8000000;
      } else if (NuStrICmp(parser->word_buf, "minikit_level") == 0) {
        current_level->flags |= 0x2000000;
      } else if (NuStrICmp(parser->word_buf, "customiser_level") == 0) {
        current_level->flags |= 0x4000000;
      } else if (NuStrICmp(parser->word_buf, "intro_level") == 0) {
        current_level->flags |= 0x20;
      } else if (NuStrICmp(parser->word_buf, "midtro_level") == 0 ||
                 NuStrICmp(parser->word_buf, "cutscene_level") == 0) {
        current_level->flags |= 0x40;
      } else if (NuStrICmp(parser->word_buf, "outro_level") == 0) {
        current_level->flags |= 0x80;
      } else if (NuStrICmp(parser->word_buf, "status_level") == 0) {
        current_level->flags &= ~2;
        current_level->flags &= ~8;
        current_level->flags |= 0x400;
      } else if (NuStrICmp(parser->word_buf, "newgame_level") == 0) {
        if (g_unk00aca8ac == 0) {
          current_level->flags |= 0x10000;
        }
      } else if (NuStrICmp(parser->word_buf, "loadgame_level") == 0) {
        if (g_unk00aca8b0 == 0) {
          current_level->flags |= 0x20000;
        }
      } else if (NuStrICmp(parser->word_buf, "name_id") == 0 ||
                 NuStrICmp(parser->word_buf, "name") == 0) {
        current_level->name_id = NuFParGetInt(parser);
      }
      continue;
    }

    if (NuStrICmp(parser->word_buf, "level_start") == 0 &&
        level_count < g_unk00963184) {
      in_level_config = 1;
      current_level->dir[0] = '\0';
      current_level->name[0] = '\0';
      current_level->name_id = -1;
      current_level->index = (i16)level_count;
      current_level->flags = 0xe;
      current_level->fns[0] = 0;
      current_level->fns[1] = 0;
      current_level->fns[2] = 0;
      current_level->fns[3] = 0;
      current_level->fns[4] = 0;
      current_level->fns[5] = 0;
      current_level->fns[6] = 0;
      current_level->fns[7] = 0;

      current_level->farclip_hack = 0.1f;
      current_level->nearclip = 0.15f;
      current_level->farclip = 20000;
      current_level->backr_bottom = 0;
      current_level->backr_top = 0;
      current_level->backg_bottom = 0;
      current_level->backg_top = 0;
      current_level->backb_bottom = 0;
      current_level->backb_top = 0;

      current_level->sfx_ambient = -1;
      current_level->max_ter_platforms = 0x80;
      current_level->max_ter_groups = 0x100;
      current_level->music_other_index = -1;
      current_level->mipmapmode = 3;
      current_level->blobshadow_alpha = 0x7f;
      current_level->dfs_mode = -1;
      current_level->area_index = -1;
      current_level->cam_tilt = 0.0f;
      current_level->hover_height = 0.0f;

      current_level->waterripple_startcol_r = 0x50;
      current_level->waterripple_startcol_g = 0x50;
      current_level->waterripple_startcol_b = 0x50;
      current_level->waterripple_startcol_a = 0x32;
      current_level->waterripple_endcol_r = 0;
      current_level->waterripple_endcol_g = 0;
      current_level->waterripple_endcol_b = 0;
      current_level->waterripple_endcol_a = 0;

      current_level->waterripple_life = 0.5f;
      current_level->cam_pullback_dist = 0.0f;
      current_level->cam_lateral_dist = 0.0f;
      current_level->cam_look_rot_mul_x = 1.0f;
      current_level->cam_look_rot_mul_y = 1.0f;
      current_level->reflect_y = 2000000.0f;
      current_level->shadowtype = 0;
      current_level->area_level_index = -1;
      current_level->blob_shadow_fade_near = 5;
      current_level->blob_shadow_fade_far = 10;
      current_level->campos_seek = 5;
      current_level->camang_seek = 5;
      current_level->reflect_range = 10;
      current_level->raycaststep = 5;
      current_level->plat_scan_dist = 5;
      current_level->conveyor_x_speed = 0.0f;
      current_level->conveyor_z_speed = 0.0f;
      current_level->char_clip_dist = 0.0f;

      current_level->music_tracks[0][0] = -1;
      current_level->music_tracks[1][0] = -1;
      current_level->music_tracks[2][0] = -1;
      current_level->music_tracks[0][1] = -1;
      current_level->music_tracks[1][1] = -1;
      current_level->music_tracks[2][1] = -1;

      if (set_defaults_fn != 0) {
        set_defaults_fn(current_level);
      }
    }
  }

  NuPadUnk006dd5b0((struct NuPadUnk006dd5b0 *)parser);
  if (level_count > 0) {
    buffer->void_ptr = current_level;
    if (count_out != 0) {
      *count_out = level_count;
    }
    return level_data;
  }
  ((void (*)(char *))Unk_0060d010)(path);
  return 0;
}
