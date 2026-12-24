// gameapi/, file unknown: cut scene script keyword parsers
// (0x00618d00..0x0061a040), reached through the CS_ keyword table.

#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "../nu2api/numusic/sfx_id.h"
#include "area_unk.h"
#include "gameapi_types.h"

#include <stddef.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00618710
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00618730
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef struct nufpar_s NUFPAR;

i32 NuFParGetInt(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);

struct CUTSCENEPLAYEROBJ_s {
  nuhspecial_s special; // 0x00
  u8 flags;             // 0x0c: 1 show, 2 hide, 4 anim end
  u8 padd[3];
};

struct instnugcutscene_s {
  u8 pad0[0x18];
  NUMTX matrix; // 0x18
  u8 pad58[0x88 - 0x58];
  u32 flags88; // 0x88: 2 playing, 8 loop
  u8 pad8c[0x90 - 0x8c];
  f32 current_frame; // 0x90
  u8 pad94[0x98 - 0x94];
  f32 rate; // 0x98
};

struct CUTINFO_s {
  void *scene;                        // 0x00
  struct instnugcutscene_s *instance; // 0x04
  char name[0x40];                    // 0x08
  CUTSCENEPLAYEROBJ_s *state_entries; // 0x48
  u8 state_count;                     // 0x4c
  u8 unknown_4d;
  u8 pad4e;
  u8 end_flags;          // 0x4f
  u32 flags;             // 0x50
  f32 instance_frame;    // 0x54: the instance's frame at the last update
  f32 previous_frame;    // 0x58
  f32 current_frame;     // 0x5c
  f32 frames_per_second; // 0x60
  f32 burnout_threshold; // 0x64
  f32 burnout_intensity; // 0x68
  f32 burnout_flare;     // 0x6c
  f32 near_clip;         // 0x70
  struct {
    i16 id;   // 0x00
    u8 flags; // 0x02
    u8 pad3;
    f32 frame;           // 0x04
    f32 x, y, z;         // 0x08
  } sfx[6];              // 0x74
  u16 far_clip;          // 0xec
  u16 map_overlay_count; // 0xee
  struct CUTSCENEMAPOVERLAY_s {
    f32 start_time;         // 0x00
    f32 end_time;           // 0x04
    i32 start_location;     // 0x08
    i32 end_location;       // 0x0c
    f32 fade_time;          // 0x10
    f32 max_alpha;          // 0x14
  } *map_overlays;          // 0xf0
  i16 goto_level;           // 0xf4
  i16 skip_level;           // 0xf6
  i16 suit_character;       // 0xf8
  u8 linked_audio;          // 0xfa
  u8 blob_shadow_alpha;     // 0xfb
  u8 blob_shadow_fadenear;  // 0xfc
  u8 blob_shadow_fadefar;   // 0xfd
  u8 reflect_range;         // 0xfe
  i8 render_group;          // 0xff
  char door_name[0x10];     // 0x100
  char next_cutscene[0x40]; // 0x110
  struct CUTINFO_texanim_s {
    f32 frame;             // 0x00
    i32 index;             // 0x04
  } texture_animations[4]; // 0x150
  struct {
    f32 time, r, g, b;
  } fades[2];          // 0x170
  u8 fade_type[2];     // 0x190
  u16 subtitle_count;  // 0x192
  void *subtitle_data; // 0x194
  i32 music_handle;    // 0x198
  f32 stop_debris;     // 0x19c
  f32 unknown_1a0;     // 0x1a0, cleared on start, read by CS_fade_factor
  f32 fade_up_time;    // 0x1a4
  f32 fade_down_time;  // 0x1a8
};

// GLOBAL: LEGOBATMAN 0x00acb77c
static CUTINFO_s *CS_CutInfo;

i32 NuFParGetWord(NUFPAR *parser);
f32 NuAToF(char *string);

// GLOBAL: LEGOBATMAN 0x00acb75c
static i32 g_unk00acb75c;

// GLOBAL: LEGOBATMAN 0x0096397c
extern f32 g_unk0096397c;

extern void *g_unk00acb71c;
extern f32 g_unk00963988;
extern double g_unk00851460;

struct Unk_00618750_s {
  u8 unk_00[0x34];
  i32 value; // 0x34
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x00618750
void Unk_00618750_s::Set(i32 v) { value = v; }

// FUNCTION: LEGOBATMAN 0x00618760
f32 CS_fade_factor(f32 a) {
  if (a <= 0.0f) {
    return 0.0f;
  }
  if (g_unk00851124 > a) {
    return *(f32 *)((char *)g_unk00acb71c + 0x1a0) / g_unk00851460;
  }
  f32 t = (f32)(g_unk00963988 - g_unk00851460);
  if (t < a) {
    return (f32)(1.0 - (a - t) / g_unk00851460);
  }
  return 1.0f;
}

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha);
void FUN_004024dc(char *buf);
i32 FUN_0073c990(f32 v);
extern i32 g_unk00acb7f0;
extern f32 g_unk0096398c;
extern f32 g_unk00963990;
extern u32 g_unk00963994;
extern f32 g_unk00963998;
extern const f32 g_unk008510a4;
extern const f32 g_unk00858ae4;

// FUNCTION: LEGOBATMAN 0x006187e0
void CS_DrawSubtitle(void) {
  char buf[0x40];
  if (g_unk00acb71c != 0 && *(f32 *)((char *)g_unk00acb71c + 0x1a0) > 0.0f &&
      g_unk00acb7f0 != 0) {
    FUN_004024dc(buf);
    SmartTextEx(buf, g_unk0096398c, g_unk00963990, 1.0f, g_unk008510a4,
                g_unk008510a4, g_unk008510a4, g_unk00963994, 255, 255, 255,
                g_unk00858ae4, 1, 0, 0,
                (i32)(g_unk00963998 * 128.0 *
                      CS_fade_factor(*(f32 *)((char *)g_unk00acb71c + 0x1a0))));
  }
}

struct CutNameEntry_unk {
  char *directory;
  const char *name;
  i16 id;
  i16 pad2;
};
extern CutNameEntry_unk *g_unk00acb7f4;
extern i32 g_unk00acb7f8;
struct LEVELDATA_s;
extern LEVELDATA_s *LDataList;
LEVELDATA_s *Level_FindByName(char *name, i32 *idx_out);
NUFPAR *NuFParCreate(char *filename);
i32 NuFParGetLine(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
void Unk_00618700(char *, char *, char *);

// FUNCTION: LEGOBATMAN 0x006188c0
void CutScenes_ConfigureList(char *filename, VARIPTR *buffer, VARIPTR end) {
  CutNameEntry_unk entries[1000];
  char file[128];
  char path[128];
  NUFPAR *fp;
  char *cursor;
  u32 size;
  i32 duplicate;
  i32 level;
  i32 i;
  i32 done;
  g_unk00acb7f4 = 0;
  g_unk00acb7f8 = 0;
  fp = NuFParCreate(filename);
  if (fp == 0) {
    return;
  }
  buffer->addr = (buffer->addr + 3) & ~3U;
  cursor = buffer->char_ptr;
  while (g_unk00acb7f8 < 1000 && NuFParGetLine(fp) != 0) {
    if (NuFParGetWord(fp) == 0 ||
        NuStrICmp(fp->word_buf, "cutscene_start") != 0) {
      continue;
    }
    path[0] = '\0';
    file[0] = '\0';
    entries[g_unk00acb7f8].id = -1;
    done = 0;
    while (done == 0 && NuFParGetLine(fp) != 0 && NuFParGetWord(fp) != 0) {
      if (NuStrICmp(fp->word_buf, "cutscene_end") == 0) {
        done = 1;
        if (path[0] == '\0' || file[0] == '\0' ||
            entries[g_unk00acb7f8].id == -1) {
          continue;
        }
        duplicate = 0;
        i = 0;
        while (i < g_unk00acb7f8 && duplicate == 0) {
          if (NuStrICmp(path, entries[i].directory) == 0 &&
              NuStrICmp(file, entries[i].name) == 0 &&
              entries[g_unk00acb7f8].id == entries[i].id) {
            duplicate = 1;
          } else {
            ++i;
          }
        }
        if (duplicate != 0) {
          Unk_00618700(path, file,
                       (char *)LDataList + entries[g_unk00acb7f8].id * 0x150 +
                           0x40);
        } else {
          entries[g_unk00acb7f8].directory = cursor;
          NuStrCpy(cursor, path);
          cursor += NuStrLen(path);
          *cursor++ = '\0';
          entries[g_unk00acb7f8].name = cursor;
          NuStrCpy(cursor, file);
          cursor += NuStrLen(file);
          *cursor++ = '\0';
          ++g_unk00acb7f8;
        }
      } else if (NuStrICmp(fp->word_buf, "dir") == 0 ||
                 NuStrICmp(fp->word_buf, "path") == 0) {
        if (NuFParGetWord(fp) != 0 && NuStrLen(fp->word_buf) < 0x80) {
          NuStrCpy(path, fp->word_buf);
        }
      } else if (NuStrICmp(fp->word_buf, "file") == 0 ||
                 NuStrICmp(fp->word_buf, "filename") == 0) {
        if (NuFParGetWord(fp) != 0 && NuStrLen(fp->word_buf) < 0x40) {
          NuStrCpy(file, fp->word_buf);
        }
      } else if (NuStrICmp(fp->word_buf, "level") == 0 ||
                 NuStrICmp(fp->word_buf, "in_level") == 0) {
        if (NuFParGetWord(fp) != 0) {
          Level_FindByName(fp->word_buf, &level);
          entries[g_unk00acb7f8].id = (i16)level;
        }
      }
    }
  }
  NuFParDestroy(fp);
  if (g_unk00acb7f8 > 0) {
    buffer->addr = ((u32)cursor + 3) & ~3U;
    g_unk00acb7f4 = (CutNameEntry_unk *)buffer->void_ptr;
    size = g_unk00acb7f8 * sizeof(CutNameEntry_unk);
    NuMemCpy(g_unk00acb7f4, entries, size);
    buffer->addr += size;
  }
}

// FUNCTION: LEGOBATMAN 0x00618d00
void CS_fpsec(NUFPAR *parser) {
  CS_CutInfo->frames_per_second = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00618f10
void CS_in_game(NUFPAR *parser) {
  CS_CutInfo->flags = (CS_CutInfo->flags & ~3) | 0x800;
}

// FUNCTION: LEGOBATMAN 0x00618f30
void CS_blobshadow_alpha(NUFPAR *parser) {
  i32 alpha = NuFParGetInt(parser);
  if (alpha > 0xfe)
    alpha = 0xfe;
  else if (alpha < 0)
    alpha = 0;
  CS_CutInfo->blob_shadow_alpha = alpha;
}

// FUNCTION: LEGOBATMAN 0x00618f70
void CS_blobshadow_fadenear(NUFPAR *parser) {
  CS_CutInfo->blob_shadow_fadenear = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x00618f90
void CS_blobshadow_fadefar(NUFPAR *parser) {
  CS_CutInfo->blob_shadow_fadefar = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x00618fb0
void CS_reflect_range(NUFPAR *parser) {
  CS_CutInfo->reflect_range = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x00618fd0
void CS_render_group(NUFPAR *parser) {
  CS_CutInfo->render_group = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x00618ff0
void CS_deb_page(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "level") == 0)
      CS_CutInfo->flags |= 8;
    else
      CS_CutInfo->flags &= ~8;
  }
}

// FUNCTION: LEGOBATMAN 0x00619060
void CS_fade_up_at_start(NUFPAR *parser) {
  CS_CutInfo->fade_up_time = g_unk0096397c;
  if (NuFParGetWord(parser) != 0)
    CS_CutInfo->fade_up_time = NuAToF(parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x006190a0
void CS_fade_down_at_end(NUFPAR *parser) {
  CS_CutInfo->fade_down_time = g_unk0096397c;
  if (NuFParGetWord(parser) != 0)
    CS_CutInfo->fade_down_time = NuAToF(parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00619030
void CS_stop_debris(NUFPAR *parser) {
  CS_CutInfo->stop_debris = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00619150
void CS_burnout_threshold(NUFPAR *parser) {
  CS_CutInfo->burnout_threshold = NuFParGetFloat(parser);
  CS_CutInfo->flags |= 0x80;
}

// FUNCTION: LEGOBATMAN 0x00619170
void CS_burnout_intensity(NUFPAR *parser) {
  CS_CutInfo->burnout_intensity = NuFParGetFloat(parser);
  CS_CutInfo->flags |= 0x80;
}

// FUNCTION: LEGOBATMAN 0x00619190
void CS_burnout_flare(NUFPAR *parser) {
  CS_CutInfo->burnout_flare = NuFParGetFloat(parser);
  CS_CutInfo->flags |= 0x80;
}

// FUNCTION: LEGOBATMAN 0x00618d20
void CS_no_fog(NUFPAR *parser) { CS_CutInfo->flags |= 4; }

// FUNCTION: LEGOBATMAN 0x00618d30
void CS_draw_world(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "on") == 0)
      CS_CutInfo->flags |= 2;
    else if (NuStrICmp(parser->word_buf, "off") == 0)
      CS_CutInfo->flags &= ~2;
  }
}

// FUNCTION: LEGOBATMAN 0x00618d90
void CS_draw_gizmo_sys(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "on") == 0)
      CS_CutInfo->flags |= 0x8000;
    else if (NuStrICmp(parser->word_buf, "off") == 0)
      CS_CutInfo->flags &= ~0x8000;
  }
}

// FUNCTION: LEGOBATMAN 0x00618df0
void CS_update_gizmo_flow(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "on") == 0)
      CS_CutInfo->flags |= 0x20000;
    else if (NuStrICmp(parser->word_buf, "off") == 0)
      CS_CutInfo->flags &= ~0x20000;
  }
}

// FUNCTION: LEGOBATMAN 0x00618e50
void CS_always_load(NUFPAR *parser) { CS_CutInfo->flags |= 0x10000; }

// FUNCTION: LEGOBATMAN 0x00618e60
void CS_unskippable(NUFPAR *parser) { CS_CutInfo->flags |= 0x40000; }

// FUNCTION: LEGOBATMAN 0x00619050
void CS_snap_out(NUFPAR *parser) { CS_CutInfo->flags |= 0x10; }

// FUNCTION: LEGOBATMAN 0x006190e0
void CS_cam_only(NUFPAR *parser) { CS_CutInfo->flags |= 0x20; }

// FUNCTION: LEGOBATMAN 0x006190f0
void CS_wipe_out(NUFPAR *parser) { CS_CutInfo->flags |= 0x100; }

// FUNCTION: LEGOBATMAN 0x00619100
void CS_new_mode(NUFPAR *parser) { CS_CutInfo->flags |= 0x400; }

// FUNCTION: LEGOBATMAN 0x00619110
void CS_replace_players(NUFPAR *parser) { CS_CutInfo->flags |= 0x40; }

// FUNCTION: LEGOBATMAN 0x00619120
void CS_looping(NUFPAR *parser) { CS_CutInfo->flags |= 0x200; }

// FUNCTION: LEGOBATMAN 0x00619130
void CS_start_cam(NUFPAR *parser) { CS_CutInfo->flags |= 0x2000; }

// FUNCTION: LEGOBATMAN 0x00619140
void CS_super_widescreen(NUFPAR *parser) { CS_CutInfo->flags |= 0x4000; }

// FUNCTION: LEGOBATMAN 0x006191b0
void CS_go_through_door(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 0x10)
    NuStrCpy(CS_CutInfo->door_name, parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00619200
void CS_sfx(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0)
    CS_CutInfo->music_handle = music_man.GetTrackHandle(0x10, parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00619240
void CS_play_sfx(NUFPAR *fp) {
  if (NuFParGetWord(fp) == 0)
    return;
  i32 sfx_id = GetSfxId(fp->word_buf);
  if (sfx_id == -1)
    return;
  i32 slot;
  for (slot = 0; slot < 6 && CS_CutInfo->sfx[slot].id != -1; ++slot) {
  }
  if (slot >= 6)
    return;
  CS_CutInfo->sfx[slot].id = sfx_id;
  CS_CutInfo->sfx[slot].flags &= ~1;
  while (NuFParGetWord(fp) != 0) {
    if (NuStrICmp(fp->word_buf, "frame") == 0) {
      CS_CutInfo->sfx[slot].frame = NuFParGetFloat(fp);
      if (CS_CutInfo->sfx[slot].frame < 1.0f)
        CS_CutInfo->sfx[slot].frame = 1.0f;
    } else if (NuStrICmp(fp->word_buf, "pos") == 0) {
      if (NuFParGetFloat(fp) == 0.0f)
        continue;
      CS_CutInfo->sfx[slot].x = NuAToF(fp->word_buf);
      if (NuFParGetFloat(fp) == 0.0f)
        continue;
      CS_CutInfo->sfx[slot].y = NuAToF(fp->word_buf);
      if (NuFParGetFloat(fp) == 0.0f)
        continue;
      CS_CutInfo->sfx[slot].z = NuAToF(fp->word_buf);
      CS_CutInfo->sfx[slot].flags |= 1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006194f0
void CS_next_cut_scene(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 0x40 &&
      NuStrICmp(parser->word_buf, CS_CutInfo->next_cutscene) != 0) {
    NuStrCpy(CS_CutInfo->next_cutscene, parser->word_buf);
    CS_CutInfo->linked_audio = 1;
  }
}

i32 CharIDFromName(char *name);

// FUNCTION: LEGOBATMAN 0x00618e70
void CS_replace_suits(NUFPAR *parser) {
  CS_CutInfo->flags |= 0x80000;
  while (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "no_offsets") == 0) {
      CS_CutInfo->flags |= 0x100000;
    } else if (NuStrICmp(parser->word_buf, "only") == 0) {
      if (NuFParGetWord(parser) != 0)
        CS_CutInfo->suit_character = CharIDFromName(parser->word_buf);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00619570
void CS_level_intro(NUFPAR *parser) { CS_CutInfo->flags |= 0x1000; }

// FUNCTION: LEGOBATMAN 0x00619580
void CS_nearclip(NUFPAR *parser) {
  CS_CutInfo->near_clip = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x006195a0
void CS_farclip(NUFPAR *parser) {
  CS_CutInfo->far_clip = (u16)NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x006195c0
void CS_hold_audio(NUFPAR *parser) { CS_CutInfo->linked_audio = 1; }

// FUNCTION: LEGOBATMAN 0x0061a020
void CS_playonce(NUFPAR *parser) { CS_CutInfo->end_flags |= 1; }

// FUNCTION: LEGOBATMAN 0x0061a030
void CS_nextcutscene_inplayablelevel(NUFPAR *parser) {
  CS_CutInfo->end_flags |= 2;
}

#include "../batman/leveldata_unk.h"

LEVELDATA *Level_FindByName(char *name, i32 *idx_out);
LEVELDATA *Area_FindStatusLevel(AREADATA *area, i32 *indexDest);

// GLOBAL: LEGOBATMAN 0x00aca8b4
extern LEVELDATA *g_unk00aca8b4;
extern LEVELDATA *LDataList;
extern AREADATA *ADataList;
// GLOBAL: LEGOBATMAN 0x00acb720
extern i32 CS_area;

// FUNCTION: LEGOBATMAN 0x006193f0
static void CS_level(NUFPAR *parser, i16 *dest) {
  i32 level_index;
  i32 status_index;
  if (NuFParGetWord(parser) == 0)
    return;
  if (g_unk00aca8b4 != 0 && NuStrICmp(parser->word_buf, "hub") == 0)
    level_index = g_unk00aca8b4->index;
  else
    Level_FindByName(parser->word_buf, &level_index);
  if (level_index != -1 && (LDataList[level_index].flags & 0x1000000) &&
      CS_area != -1) {
    Area_FindStatusLevel(&ADataList[CS_area], &status_index);
    if (status_index != -1)
      level_index = status_index;
  }
  *dest = (i16)level_index;
}

// FUNCTION: LEGOBATMAN 0x006194b0
void CS_goto_level(NUFPAR *parser) {
  CS_level(parser, &CS_CutInfo->goto_level);
}

// FUNCTION: LEGOBATMAN 0x006194d0
void CS_skipto_level(NUFPAR *parser) {
  CS_level(parser, &CS_CutInfo->skip_level);
}

// GLOBAL: LEGOBATMAN 0x00acb79c
static i32 g_unk00acb79c;

// GLOBAL: LEGOBATMAN 0x00acb738
static i32 CS_texanimcount;

// FUNCTION: LEGOBATMAN 0x006195d0
void CS_tex_anim(NUFPAR *fp) {
  if (CS_texanimcount >= 4) {
    return;
  }
  if ((CS_CutInfo->texture_animations[CS_texanimcount].index =
           NuFParGetInt(fp)) == -1) {
    return;
  }
  if ((CS_CutInfo->texture_animations[CS_texanimcount].frame =
           NuFParGetFloat(fp)) >= 1.0f) {
    ++CS_texanimcount;
  }
}

// FUNCTION: LEGOBATMAN 0x00619630
static void CS_fade(NUFPAR *parser, i32 type) {
  f32 f;
  if (g_unk00acb79c < 2) {
    f = NuFParGetFloat(parser);
    CS_CutInfo->fades[g_unk00acb79c].time = f;
    if (f >= 0.0f) {
      f = NuFParGetFloat(parser);
      CS_CutInfo->fades[g_unk00acb79c].r = f;
      if (f >= 0.0f) {
        f = NuFParGetFloat(parser);
        CS_CutInfo->fades[g_unk00acb79c].g = f;
        if (f >= 0.0f) {
          f = NuFParGetFloat(parser);
          CS_CutInfo->fades[g_unk00acb79c].b = f;
          if (f >= 0.0f) {
            CS_CutInfo->fade_type[g_unk00acb79c] = type;
            g_unk00acb79c++;
          }
        }
      }
    }
  }
}

struct CS_WORLDINFO_s {
  u8 pad0[0x140];
  struct nugscn_s *current_gscn; // 0x140
};

// GLOBAL: LEGOBATMAN 0x00acb790
extern CS_WORLDINFO_s *CS_worldinfo;

i32 NuSpecialFind(struct nugscn_s *scene, void *out, char *name, i32 a);

// GLOBAL: LEGOBATMAN 0x00acb768
extern VARIPTR *CS_buffptr;

// FUNCTION: LEGOBATMAN 0x00619e20
void CS_map_overlay(NUFPAR *fp) {
  if (CS_CutInfo->map_overlays == 0)
    CS_CutInfo->map_overlays =
        (CUTINFO_s::CUTSCENEMAPOVERLAY_s *)CS_buffptr->addr;
  CUTINFO_s::CUTSCENEMAPOVERLAY_s *overlay =
      &CS_CutInfo->map_overlays[CS_CutInfo->map_overlay_count];
  overlay->start_time = 0.0f;
  overlay->end_time = 0.0f;
  overlay->start_location = -1;
  overlay->end_location = -1;
  overlay->fade_time = 0.0f;
  overlay->max_alpha = 0.0f;
  while (NuFParGetWord(fp) != 0) {
    if (NuStrICmp(fp->word_buf, "start_location") == 0) {
      overlay->start_location = NuFParGetInt(fp);
    } else if (NuStrICmp(fp->word_buf, "end_location") == 0) {
      overlay->end_location = NuFParGetInt(fp);
    } else if (NuStrICmp(fp->word_buf, "start_time") == 0) {
      overlay->start_time = NuFabs(NuFParGetFloat(fp));
    } else if (NuStrICmp(fp->word_buf, "end_time") == 0) {
      overlay->end_time = NuFabs(NuFParGetFloat(fp));
    } else if (NuStrICmp(fp->word_buf, "fade_time") == 0) {
      overlay->fade_time = NuFabs(NuFParGetFloat(fp));
    } else if (NuStrICmp(fp->word_buf, "max_alpha") == 0) {
      overlay->max_alpha = NuFabs(NuFParGetFloat(fp));
    }
  }
  if (overlay->end_time > overlay->start_time && overlay->fade_time >= 0.0f &&
      overlay->max_alpha > 0.0f && overlay->start_location >= 0 &&
      overlay->end_location >= 0) {
    if (overlay->fade_time * 2.0f > overlay->end_time - overlay->start_time)
      overlay->fade_time = 0.0f;
    CS_buffptr->addr += sizeof(CUTINFO_s::CUTSCENEMAPOVERLAY_s);
    CS_CutInfo->map_overlay_count++;
  }
}

// FUNCTION: LEGOBATMAN 0x0061a040
void CS_cutsceneplayerobj(NUFPAR *fp) {
  if (CS_CutInfo->state_count >= 0x20 || NuFParGetWord(fp) == 0)
    return;
  if (NuSpecialFind(CS_worldinfo->current_gscn,
                    &CS_CutInfo->state_entries[CS_CutInfo->state_count].special,
                    fp->word_buf, 1) == 0)
    return;
  CS_CutInfo->state_entries[CS_CutInfo->state_count].flags &= ~1;
  CS_CutInfo->state_entries[CS_CutInfo->state_count].flags &= ~2;
  while (NuFParGetWord(fp) != 0) {
    if (NuStrICmp(fp->word_buf, "on") == 0) {
      CS_CutInfo->state_entries[CS_CutInfo->state_count].flags |= 1;
      CS_CutInfo->state_entries[CS_CutInfo->state_count].flags &= ~2;
    } else if (NuStrICmp(fp->word_buf, "off") == 0) {
      CS_CutInfo->state_entries[CS_CutInfo->state_count].flags &= ~1;
      CS_CutInfo->state_entries[CS_CutInfo->state_count].flags |= 2;
    } else if (NuStrICmp(fp->word_buf, "end_anim") == 0 ||
               NuStrICmp(fp->word_buf, "endanim") == 0 ||
               NuStrICmp(fp->word_buf, "anim_end") == 0 ||
               NuStrICmp(fp->word_buf, "animend") == 0) {
      CS_CutInfo->state_entries[CS_CutInfo->state_count].flags &= ~1;
      CS_CutInfo->state_entries[CS_CutInfo->state_count].flags &= ~2;
      CS_CutInfo->state_entries[CS_CutInfo->state_count].flags |= 4;
    }
  }
  CS_CutInfo->state_count++;
}

// FUNCTION: LEGOBATMAN 0x00619720
void CS_fadescreen(NUFPAR *parser) { CS_fade(parser, 0); }

// FUNCTION: LEGOBATMAN 0x00619740
void CS_fadefog(NUFPAR *parser) { CS_fade(parser, 1); }

struct CUT_LOAD_SUBTITLE {
  i16 text_id;     // 0x00
  u8 red;          // 0x02
  u8 green;        // 0x03
  u8 blue;         // 0x04
  u8 alpha;        // 0x05
  u8 alignment;    // 0x06: 1 top, 2 left, 4 bottom, 8 right
  u8 pad7;         // 0x07
  f32 start_frame; // 0x08
  f32 end_frame;   // 0x0c
  f32 x;           // 0x10
  f32 y;           // 0x14
  f32 x_scale;     // 0x18
  f32 y_scale;     // 0x1c
  f32 max_width;   // 0x20
  f32 fade_time;   // 0x24
};

// GLOBAL: LEGOBATMAN 0x00963968
extern u8 CUTSUBTITLEDEFAULT_R;
// GLOBAL: LEGOBATMAN 0x00963969
extern u8 CUTSUBTITLEDEFAULT_G;
// GLOBAL: LEGOBATMAN 0x0096396a
extern u8 CUTSUBTITLEDEFAULT_B;
// GLOBAL: LEGOBATMAN 0x0096396b
extern u8 CUTSUBTITLEDEFAULT_A;
// GLOBAL: LEGOBATMAN 0x00acb7bc
extern u8 CUTSUBTITLEDEFAULT_ALIGN;
// GLOBAL: LEGOBATMAN 0x00acb7c0
extern f32 CUTSUBTITLEDEFAULT_X;
// GLOBAL: LEGOBATMAN 0x0096396c
extern f32 CUTSUBTITLEDEFAULT_Y;
// GLOBAL: LEGOBATMAN 0x00963970
extern f32 CUTSUBTITLEDEFAULT_SCALEX;
// GLOBAL: LEGOBATMAN 0x00963974
extern f32 CUTSUBTITLEDEFAULT_SCALEY;
// GLOBAL: LEGOBATMAN 0x00963978
extern f32 CUTSUBTITLEDEFAULT_FITWIDTH;
// GLOBAL: LEGOBATMAN 0x00a957f8
extern char **TTab;

i32 Text_GetMaxOverallStrings(void);

// FUNCTION: LEGOBATMAN 0x00619760
void CS_subtitle(NUFPAR *fp) {
  if (CS_CutInfo->subtitle_data == NULL)
    CS_CutInfo->subtitle_data = (void *)CS_buffptr->addr;
  CUT_LOAD_SUBTITLE *subtitle =
      &((CUT_LOAD_SUBTITLE *)
            CS_CutInfo->subtitle_data)[CS_CutInfo->subtitle_count];
  subtitle->text_id = -1;
  subtitle->red = CUTSUBTITLEDEFAULT_R;
  subtitle->green = CUTSUBTITLEDEFAULT_G;
  subtitle->blue = CUTSUBTITLEDEFAULT_B;
  subtitle->alpha = CUTSUBTITLEDEFAULT_A;
  subtitle->alignment = CUTSUBTITLEDEFAULT_ALIGN;
  subtitle->start_frame = 0.0f;
  subtitle->end_frame = 0.0f;
  subtitle->x = CUTSUBTITLEDEFAULT_X;
  subtitle->y = CUTSUBTITLEDEFAULT_Y;
  subtitle->x_scale = CUTSUBTITLEDEFAULT_SCALEX;
  subtitle->y_scale = CUTSUBTITLEDEFAULT_SCALEY;
  subtitle->max_width = CUTSUBTITLEDEFAULT_FITWIDTH;
  subtitle->fade_time = 0.0f;
  while (NuFParGetWord(fp) != 0) {
    if (NuStrICmp(fp->word_buf, "text_id") == 0) {
      subtitle->text_id = (i16)NuFParGetInt(fp);
    } else if (NuStrICmp(fp->word_buf, "colour") == 0) {
      subtitle->red = (u8)(NuFParGetFloat(fp) * 255.0f);
      subtitle->green = (u8)(NuFParGetFloat(fp) * 255.0f);
      subtitle->blue = (u8)(NuFParGetFloat(fp) * 255.0f);
      subtitle->alpha = (u8)(NuFParGetFloat(fp) * 128.0f);
    } else if (NuStrICmp(fp->word_buf, "r") == 0) {
      subtitle->red = (u8)(NuFParGetFloat(fp) * 255.0f);
    } else if (NuStrICmp(fp->word_buf, "g") == 0) {
      subtitle->green = (u8)(NuFParGetFloat(fp) * 255.0f);
    } else if (NuStrICmp(fp->word_buf, "b") == 0) {
      subtitle->blue = (u8)(NuFParGetFloat(fp) * 255.0f);
    } else if (NuStrICmp(fp->word_buf, "a") == 0) {
      subtitle->alpha = (u8)(NuFParGetFloat(fp) * 128.0f);
    } else if (NuStrICmp(fp->word_buf, "align") == 0) {
      if (NuStrICmp(fp->word_buf, "centre") == 0) {
        subtitle->alignment = 0;
      } else if (NuStrICmp(fp->word_buf, "top") == 0) {
        subtitle->alignment = 1;
      } else if (NuStrICmp(fp->word_buf, "top_right") == 0) {
        subtitle->alignment = 1 | 8;
      } else if (NuStrICmp(fp->word_buf, "right") == 0) {
        subtitle->alignment = 8;
      } else if (NuStrICmp(fp->word_buf, "bottom_right") == 0) {
        subtitle->alignment = 4 | 8;
      } else if (NuStrICmp(fp->word_buf, "bottom") == 0) {
        subtitle->alignment = 4;
      } else if (NuStrICmp(fp->word_buf, "bottom_left") == 0) {
        subtitle->alignment = 4 | 2;
      } else if (NuStrICmp(fp->word_buf, "left") == 0) {
        subtitle->alignment = 2;
      } else if (NuStrICmp(fp->word_buf, "top_left") == 0) {
        subtitle->alignment = 1 | 2;
      }
    } else if (NuStrICmp(fp->word_buf, "start_time") == 0) {
      subtitle->start_frame = NuFabs(NuFParGetFloat(fp));
    } else if (NuStrICmp(fp->word_buf, "end_time") == 0) {
      subtitle->end_frame = NuFabs(NuFParGetFloat(fp));
    } else if (NuStrICmp(fp->word_buf, "pos") == 0) {
      subtitle->x = NuFParGetFloat(fp);
      subtitle->y = NuFParGetFloat(fp);
    } else if (NuStrICmp(fp->word_buf, "x") == 0) {
      subtitle->x = NuFParGetFloat(fp);
    } else if (NuStrICmp(fp->word_buf, "y") == 0) {
      subtitle->y = NuFParGetFloat(fp);
    } else if (NuStrICmp(fp->word_buf, "scale") == 0) {
      subtitle->y_scale = subtitle->x_scale = NuFParGetFloat(fp);
    } else if (NuStrICmp(fp->word_buf, "x_scale") == 0) {
      subtitle->x_scale = NuFParGetFloat(fp);
    } else if (NuStrICmp(fp->word_buf, "y_scale") == 0) {
      subtitle->y_scale = NuFParGetFloat(fp);
    } else if (NuStrICmp(fp->word_buf, "fit_width") == 0) {
      subtitle->max_width = NuFabs(NuFParGetFloat(fp));
    } else if (NuStrICmp(fp->word_buf, "fade_time") == 0) {
      subtitle->fade_time = NuFabs(NuFParGetFloat(fp));
    }
  }
  if (subtitle->text_id >= 0 &&
      subtitle->text_id < Text_GetMaxOverallStrings() &&
      TTab[subtitle->text_id] != NULL &&
      subtitle->end_frame > subtitle->start_frame) {
    if (subtitle->fade_time > 0.0f &&
        subtitle->fade_time * 2.0f >
            subtitle->end_frame - subtitle->start_frame)
      subtitle->fade_time = 0.0f;
    CS_buffptr->addr += sizeof(CUT_LOAD_SUBTITLE);
    CS_CutInfo->subtitle_count++;
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_cutscene_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}

typedef CUTINFO_s CUTINFO;

// TCS layout, from saga-pc legoapi/legoapi_types.h
struct cutsys_s {      // size 0xc
  CUTINFO **records;   // 0x0
  i32 count;           // 0x4
  u32 *character_bits; // 0x8
};

// TCS layout, from saga-pc legoapi/legoapi_types.h
typedef struct cutsys_s CUTSYS;

struct CutLevelProgress {
  u8 pad0[0x2800];
  u8 flags; // 0x2800
  u8 pad2801[0x2824 - 0x2801];
  u32 progress_state; // 0x2824
};

struct CutWorld {
  u8 pad0[0x120];
  i32 level_index; // 0x120
  i32 area_index;  // 0x124
  u8 pad128[0x12c - 0x128];
  struct LEVELDATA_s *current_level; // 0x12c
  AREADATA *area;                    // 0x130
  CutLevelProgress *level_progress;  // 0x134
  u8 pad138[0x2af0 - 0x138];
  CUTSYS *cutscene_sys; // 0x2af0
};

struct CutLoadEnt {
  char pad0[0x40];
  i32 f40;
  char pad44[0xc];
  i32 f50;
  i32 f54;
  u8 f58pad[4];
  u8 flags5c;
  u8 pad5d;
  u8 f5e;
  u8 pad5f;
  u8 f60;
};
struct CutLoadChars {
  CutLoadEnt *characters;
  u16 count;
};
struct CutLoadSys {
  char pad0[0x18];
  CutLoadChars *chars; // 0x18
  i32 **f1c;           // 0x1c
};
i32 Unk_00618700(char *name);
void *FUN_0061a460(char *name, i32 flag, i32 *out);

// GLOBAL: LEGOBATMAN 0x009639a0
extern char CutScene_ConfigKeywords[];
// GLOBAL: LEGOBATMAN 0x00acb718
static VARIPTR *CS_buffend;
extern i32 g_unk00acb7e0;
NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 size);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
void NuFParDestroy(NUFPAR *parser);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);

// FUNCTION: LEGOBATMAN 0x0061a230
static void CutScene_Configure(CUTINFO_s *cut, char *name, VARIPTR *buf,
                               VARIPTR *buf_end) {
  struct StateSlot {
    u32 a, b, c, d;
  } states[32];
  CS_buffend = buf_end;
  CS_CutInfo = cut;
  CS_buffptr = buf;
  for (i32 i = 0; i < 6; ++i) {
    cut->sfx[i].id = -1;
  }
  cut->frames_per_second = 30.0f;
  cut->state_entries = (CUTSCENEPLAYEROBJ_s *)states;
  cut->burnout_threshold = 1.0f;
  cut->state_count = 0;
  cut->burnout_intensity = 0.0f;
  cut->burnout_flare = 0.0f;
  cut->music_handle = -1;
  cut->linked_audio = 0;
  cut->blob_shadow_alpha = 0xff;
  cut->render_group = 2;
  cut->goto_level = -1;
  cut->skip_level = -1;
  cut->blob_shadow_fadenear = 0xff;
  cut->blob_shadow_fadefar = 0xff;
  cut->reflect_range = 0xff;
  cut->door_name[0] = 0;
  cut->next_cutscene[0] = 0;
  cut->flags = 3;
  if (g_unk00acb7e0 != 0) {
    cut->flags = 0x28003;
  }
  cut->end_flags &= 0xfc;
  cut->near_clip = 0.0f;
  cut->far_clip = 0;
  for (i32 i = 0; i < 4; ++i) {
    cut->texture_animations[i].index = -1;
  }
  for (i32 i = 0; i < 2; ++i) {
    cut->fades[i].b = 0.0f;
    cut->fades[i].g = 0.0f;
    cut->fades[i].r = 0.0f;
    cut->fades[i].time = 0.0f;
  }
  cut->subtitle_data = NULL;
  cut->stop_debris = 0.0f;
  cut->subtitle_count = 0;
  cut->fade_up_time = 0.0f;
  cut->map_overlays = NULL;
  cut->fade_down_time = 0.0f;
  cut->map_overlay_count = 0;
  cut->unknown_4d = 0;
  cut->suit_character = -1;
  NUFPAR *fp = NuFParCreate(name);
  if (fp == NULL) {
    Unk_00618700(name);
    return;
  }
  CS_texanimcount = 0;
  g_unk00acb79c = 0;
  NuFParPushCom(fp, CutScene_ConfigKeywords);
  while (NuFParGetLine(fp) != 0) {
    if (NuFParGetWord(fp) != 0) {
      NuFParInterpretWord(fp);
    }
  }
  NuFParDestroy(fp);
  CUTINFO_s *current = CS_CutInfo;
  if (current->blob_shadow_fadenear > current->blob_shadow_fadefar) {
    current->blob_shadow_fadenear = current->blob_shadow_fadefar;
  }
  if (current->subtitle_data != NULL && current->subtitle_count <= 0) {
    current->subtitle_data = NULL;
  }
  if (current->state_count > 0) {
    buf->addr = (buf->addr + 3) & ~3U;
    current->state_entries = (CUTSCENEPLAYEROBJ_s *)buf->void_ptr;
    u32 bytes = current->state_count * sizeof(CUTSCENEPLAYEROBJ_s);
    NuMemCpy(current->state_entries, states, bytes);
    buf->addr += bytes;
  } else {
    current->state_entries = NULL;
  }
}

struct CutCharEntry {
  i16 id; // 0x00
  u8 pad2[0x6c - 2];
};
struct CutCharList {
  u8 pad0[0x10];
  i32 count; // 0x10
  u32 pad14;
  CutCharEntry *chars; // 0x18
  i16 *map;            // 0x1c
};
struct CutCharData {
  u8 pad0[0x8];
  char *dir;  // 0x08
  char *name; // 0x0c
  u32 pad10[14];
};
struct CutPlayerName {
  u8 pad0[0xc];
  char *name; // 0x0c
};
struct CutPlayerPad {
  u8 pad0[8];
  i32 pressed; // 0x08
};
struct CutPlayerObj {
  u8 pad0[0x54];
  CutPlayerName *info; // 0x54
  u8 pad58[0x1fc - 0x58];
  u32 flags; // 0x1fc
  u8 pad200[0x112c - 0x200];
  CutPlayerPad *pad; // 0x112c
};
struct CutLevelChar {
  i16 id;
  i16 alt;
};
struct CutLevelChars {
  u8 pad0[0xa3];
  u8 count;           // 0xa3
  CutLevelChar *list; // 0xa4
};
struct CutWorld2 {
  u8 pad0[0x130];
  CutLevelChars *level_chars; // 0x130
  u8 pad134[0x5398 - 0x134];
  CutCharEntry *chars; // 0x5398
  i32 char_count;      // 0x539c
};
// GLOBAL: LEGOBATMAN 0x00a94740
extern CutCharList *apicharsys;
// GLOBAL: LEGOBATMAN 0x00acb81c
extern CutCharData *CDataList;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern CutPlayerObj *Player[8];

// FUNCTION: LEGOBATMAN 0x0061a460
static void *FUN_0061a460(char *name, i32 flag, i32 *out) {
  CutWorld2 *world = (CutWorld2 *)CS_worldinfo;
  i32 i;
  if (out != NULL) {
    *out = -1;
  }
  if (flag != 0) {
    for (i = 0; i < apicharsys->count; i++) {
      if (NuStrICmp(name, CDataList[apicharsys->chars[i].id].name) == 0) {
        if (out != NULL) {
          *out = apicharsys->chars[i].id;
        }
        return &apicharsys->chars[i];
      }
    }
    if (world != NULL) {
      for (i = 0; i < world->char_count; i++) {
        if (NuStrICmp(name, CDataList[world->chars[i].id].name) == 0) {
          if (out != NULL) {
            *out = world->chars[i].id;
          }
          return &world->chars[i];
        }
      }
      if (world->level_chars != NULL && world->level_chars->list != NULL) {
        for (i = 0; i < world->level_chars->count; i++) {
          if (NuStrICmp(name, CDataList[world->level_chars->list[i].id].name) ==
              0) {
            i32 idx = apicharsys->map[world->level_chars->list[i].alt];
            if (idx != -1) {
              if (out != NULL) {
                *out = apicharsys->chars[idx].id;
              }
              return &apicharsys->chars[idx];
            }
          }
        }
      }
    }
  } else {
    i32 p = (i32)Player;
    do {
      CutPlayerObj *pl = *(CutPlayerObj **)p;
      if (pl != NULL && (pl->flags & 1) &&
          NuStrICmp(pl->info->name, name) == 0) {
        return pl;
      }
      p += 4;
    } while (p < (i32)&Player[8]);
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0061a680
static void FUN_0061a680(CUTSYS *sys, CutLoadEnt *e, CutLoadSys *ls) {
  i32 idx;
  e->flags5c |= 2;
  e->f50 = (i32)FUN_0061a460((char *)e->f40, e->flags5c & 2, &idx);
  if (e->f50 == 0) {
    Unk_00618700((char *)e->f40);
  } else if (idx != -1) {
    sys->character_bits[idx / 32] |= 1 << (idx & 31);
  }
  i32 **pp = ls->f1c;
  if (e->f5e != 0 && e->f54 < 0xff) {
    e->f60 = (u8)e->f54;
    e->f54 = e->f54 * 100 + (i32)*pp;
  } else {
    e->f60 = 0xff;
  }
}

// GLOBAL: LEGOBATMAN 0x00acb794
static CUTSYS *CS_cutsys;

// FUNCTION: LEGOBATMAN 0x0061a710
void CutScene_Cb_0061a710(CutLoadSys *scene) {
  CutLoadChars *system = scene->chars;
  for (i32 i = 0; i < system->count; ++i) {
    FUN_0061a680(CS_cutsys, &system->characters[i], scene);
  }
}

extern i32 g_unk00acb820;
extern i32 g_unk00acb7f8;
extern void (*g_unk00acb7dc)(char *, i32, i32);
void NuStrLwr(char *dst, const char *src);
NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 size);
extern f32 g_unk00a95fe4;
extern struct nugscn_s *g_unk00a958c8;
i32 InStory(void);
void *FUN_006ce9a0(char *path, VARIPTR *buf, VARIPTR *buf_end, i32 zero);
void NuGCutSceneFixUp(void *asset, void *gscene, void *extra, i32 mode);
void NuGCutSceneFixUpExtra(void *asset, void *gscene);
struct instnugcutscene_s *FUN_006ceef0(void *scene, i32 a, i32 b, char *name,
                                       VARIPTR *buf, i32 c, i32 d);

// STUB: LEGOBATMAN 0x0061a760
static CUTSYS *CutScenesLoadListed(struct nugscn_s *gscn1,
                                   struct nugscn_s *gscn2, i32 fixup_mode,
                                   VARIPTR *buf, VARIPTR *buf_end, i32 area,
                                   i32 level, CS_WORLDINFO_s *world) {
  CUTSYS *sys;
  void *initial;
  CUTINFO_s *cut;
  CUTINFO_s *entries[32];
  char path[128];
  char config_path[128];
  CS_area = area;
  initial = buf->void_ptr;
  sys = (CUTSYS *)(((u32)initial + 3) & ~3U);
  buf->addr = ((u32)sys + 15) & ~3U;
  CS_worldinfo = world;
  sys->count = 0;
  sys->character_bits = buf->u32_ptr;
  buf->addr = (buf->addr + ((g_unk00acb820 + 31) / 32) * 4 + 3) & ~3U;
  CS_cutsys = sys;
  for (i32 i = 0; i < g_unk00acb7f8; ++i) {
    if (g_unk00acb7f4[i].id != level) {
      continue;
    }
    void *mark = buf->void_ptr;
    entries[sys->count] = (CUTINFO_s *)mark;
    buf->addr = (buf->addr + sizeof(CUTINFO_s) + 3) & ~3U;
    cut = entries[sys->count];
    NuStrCpy(path, "cut\\");
    NuStrCat(path, g_unk00acb7f4[i].directory);
    NuStrCat(path, "\\");
    NuStrCat(path, (char *)g_unk00acb7f4[i].name);
    NuStrCpy(config_path, path);
    NuStrCat(config_path, ".txt");
    CutScene_Configure(cut, config_path, buf, buf_end);
    if ((cut->flags & 0x10800) != 0 || InStory() != 0 ||
        (*((u8 *)LDataList + level * 0x150 + 0x64) & 0xe0) != 0) {
      NuStrCpy(config_path, path);
      NuStrCat(config_path, ".cu2");
      cut->scene = FUN_006ce9a0(config_path, buf, buf_end, 0);
      if (cut->scene != NULL) {
        NuStrCpy(cut->name, (char *)g_unk00acb7f4[i].name);
        if (cut->skip_level == -1) {
          cut->skip_level = cut->goto_level;
        }
        NuGCutSceneFixUp(cut->scene, gscn1, 0, fixup_mode);
        NuGCutSceneFixUpExtra(cut->scene, gscn2);
        NuGCutSceneFixUpExtra(cut->scene, g_unk00a958c8);
        cut->instance = FUN_006ceef0(cut->scene, 0, 0,
                                     (char *)g_unk00acb7f4[i].name, buf, 0, 0);
        if (cut->instance != NULL) {
          cut->instance->rate = cut->frames_per_second * g_unk00a95fe4;
          buf->addr = (buf->addr + 15) & ~15U;
        }
        ++sys->count;
        continue;
      }
    }
    buf->void_ptr = mark;
  }
  if (sys->count > 0) {
    sys->records = (CUTINFO_s **)buf->void_ptr;
    i32 size = sys->count * sizeof(CUTINFO_s *);
    NuMemCpy(sys->records, entries, size);
    buf->addr = buf->addr + sys->count * size + 3;
    buf->addr &= ~3U;
    return sys;
  }
  buf->void_ptr = initial;
  return NULL;
}

// STUB: LEGOBATMAN 0x0061aa60
CUTSYS *CutScenes_Load(char *config, struct nugscn_s *gscn1,
                       struct nugscn_s *gscn2, i32 param1, VARIPTR *buf,
                       VARIPTR *buf_end, i32 param2, i32 param3,
                       CS_WORLDINFO_s *world) {
  NUFPAR *fp;
  CUTSYS *sys;
  void *initial;
  CUTINFO_s *cut;
  char name[128];
  char full_path[128];
  char config_name[128];
  CUTINFO_s *entries[32];

  if (g_unk00acb7f4 != NULL && g_unk00acb7f8 > 0) {
    return CutScenesLoadListed(gscn1, gscn2, param1, buf, buf_end, param2,
                               param3, world);
  }
  if (config == NULL) {
    return NULL;
  }

  fp = NuFParCreateMem("cutscenes", config, 0xffff);
  if (fp == NULL) {
    return NULL;
  }

  initial = buf->void_ptr;
  sys = (CUTSYS *)((buf->addr + 3) & ~3U);
  buf->addr = ((u32)sys + 15) & ~3U;
  sys->character_bits = buf->u32_ptr;
  CS_area = param2;
  CS_worldinfo = world;
  CS_cutsys = sys;
  buf->addr = (buf->addr + ((g_unk00acb820 + 31) / 32) * 4 + 3) & ~3U;

  while (NuFParGetLine(fp) != 0) {
    if (NuFParGetWord(fp) == 0 || NuStrICmp(fp->word_buf, "cutscene") != 0 ||
        sys->count >= 32 || NuFParGetWord(fp) == 0) {
      continue;
    }

    void *mark = buf->void_ptr;
    entries[sys->count] = (CUTINFO_s *)mark;
    buf->addr = (buf->addr + sizeof(CUTINFO_s) + 3) & ~3U;
    cut = entries[sys->count];
    NuStrLwr(name, fp->word_buf);
    i32 dot = NuStrLen(name) - 1;
    while (dot > 0 && name[dot] != '.') {
      --dot;
    }
    if (name[dot] == '.') {
      name[dot] = '\0';
    }

    if (name[0] == 'c' && name[1] == 'u' && name[2] == 't' && name[3] == '\\') {
      NuStrCpy(name, name + 4);
    }
    NuStrCpy(config_name, name);
    if (g_unk00acb7dc != NULL) {
      g_unk00acb7dc(config_name, param2, param3);
    }
    NuStrCpy(full_path, "cut\\");
    NuStrCat(full_path, config_name);
    NuStrCat(full_path, ".txt");
    CutScene_Configure(cut, full_path, buf, buf_end);
    NuStrCpy(full_path, "cut\\");
    NuStrCat(full_path, name);
    NuStrCat(full_path, ".txt");

    if ((cut->flags & 0x10800) != 0 || InStory() != 0 ||
        (*((u8 *)LDataList + param3 * 0x150 + 0x64) & 0xe0) != 0) {
      buf->addr = (buf->addr + 63) & ~63U;
      NuStrCpy(full_path, "cut\\");
      NuStrCat(full_path, name);
      NuStrCat(full_path, ".cu2");
      cut->scene = FUN_006ce9a0(full_path, buf, buf_end, 0);
      if (cut->scene == NULL) {
        NuStrCpy(full_path, "cut\\");
        NuStrCat(full_path, name);
        NuStrCat(full_path, ".cut");
        cut->scene = FUN_006ce9a0(full_path, buf, buf_end, 0);
      }
      if (cut->scene != NULL) {
        i32 separator = NuStrLen(name) - 1;
        while (separator >= 0 && name[separator] != '\\') {
          --separator;
        }
        if (separator < 0) {
          NuStrCpy(cut->name, name);
        } else {
          NuStrCpy(cut->name, name + separator + 1);
        }
        NuGCutSceneFixUp(cut->scene, gscn1, 0, param1);
        NuGCutSceneFixUpExtra(cut->scene, gscn2);
        NuGCutSceneFixUpExtra(cut->scene, g_unk00a958c8);
        cut->instance = FUN_006ceef0(cut->scene, 0, 0, name, buf, 0, 0);
        if (cut->instance != NULL) {
          cut->instance->rate = cut->frames_per_second * g_unk00a95fe4;
          buf->addr = (buf->addr + 15) & ~15U;
        }
        sys->count++;
        continue;
      }
    }
    buf->void_ptr = mark;
  }
  NuFParDestroy(fp);
  if (sys->count > 0) {
    sys->records = (CUTINFO_s **)buf->void_ptr;
    u32 size = sys->count * sizeof(CUTINFO_s *);
    NuMemCpy(sys->records, entries, size);
    buf->addr = (buf->addr + sys->count * size + 3) & ~3U;
    return sys;
  }
  buf->void_ptr = initial;
  return NULL;
}

// from saga-pc legoapi/cutscenes.cpp
// FUNCTION: LEGOBATMAN 0x0061afb0
void *CutScene_FindInst(CUTSYS *system, char *name) {
  if (system == NULL) {
    return NULL;
  }
  for (i32 index = 0; index < system->count; ++index) {
    if (NuStrICmp(system->records[index]->name, name) == 0) {
      return system->records[index]->instance;
    }
  }
  return NULL;
}

// from saga-pc legoapi/cutscenes.cpp
// FUNCTION: LEGOBATMAN 0x0061b000
CUTINFO *CutScene_Find(CUTSYS *system, char *name) {
  i32 index;

  if (system != NULL && name != NULL) {
    for (index = 0; index < system->count; ++index) {
      if (NuStrICmp(system->records[index]->name, name) == 0) {
        return system->records[index];
      }
    }
  }
  return NULL;
}

void NuGCutSceneDestroy(void *);

void instNuGCutSceneDestroy(struct instnugcutscene_s *);

extern void *g_unk00acb71c;
extern void *g_unk00acb73c[];
extern i32 g_unk00acb7b4;

extern u32 texanimbits;

struct CutRbDef {
  char pad0[0x40];
  char *name;
  char pad1[0xc];
  void *model;
  char pad2[0x10];
};
struct CutRbDefSys {
  CutRbDef *characters;
  u16 count;
};
struct CutRbState {
  void *model;
  char pad0[0x10];
  u8 flags;
  char pad1[0x0];
};
struct CutRbStateSys {
  CutRbState *characters;
};
struct CutRbScene {
  char pad0[0x18];
  CutRbDefSys *character_system;
};
struct CutRbInst {
  char pad0[0xa4];
  CutRbStateSys *character_instance;
};
struct CutRbInfo {
  CutRbScene *scene;
  CutRbInst *instance;
};
struct CutRbSys {
  CutRbInfo **records;
  i32 count;
};
void *CutSceneFindModel(char *name, u32 flags, void *unused);
// FUNCTION: LEGOBATMAN 0x0061b050
void CutSceneRebindPlayerCharactersPrivate(CutRbSys *system) {
  if (system == 0) {
    return;
  }
  for (i32 i = 0; i < system->count; ++i) {
    CutRbInfo *cut = system->records[i];
    if (cut->instance != 0) {
      CutRbDefSys *definitions = cut->scene->character_system;
      CutRbStateSys *states = cut->instance->character_instance;
      if (definitions != 0 && states != 0) {
        for (i32 j = 0; j < definitions->count; ++j) {
          CutRbDef *definition = &definitions->characters[j];
          CutRbState *state = &states->characters[j];
          if (state->model == (void *)1) {
            if ((state->flags & 2) != 0) {
              state->model = 0;
            } else {
              state->model =
                  CutSceneFindModel(definition->name, state->flags & 2, 0);
            }
            definition->model = state->model;
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0061b130
static void CutSceneResetTextureAnimationsPrivate(CUTINFO *cut) {
  for (i32 i = 0; i < 4; ++i) {
    i32 index = cut->texture_animations[i].index;
    if (index != -1) {
      texanimbits &= ~(1U << index);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0061b1a0
static void CutSceneUpdateTextureAnimationsPrivate(CUTINFO *cut) {
  for (i32 i = 0; i < 4; ++i) {
    i32 index = cut->texture_animations[i].index;
    if (index != -1) {
      if ((texanimbits & (1U << index)) == 0 &&
          cut->instance->current_frame >= cut->texture_animations[i].frame) {
        texanimbits |= (1U << index);
      }
    }
  }
}

typedef struct cut_load_character_s CUT_LOAD_CHARACTER;
struct cut_load_character_s {
  u8 pad0[0x50];
  struct CutEvalObject *model; // 0x50
  u8 pad54[0x5c - 0x54];
  u8 flags; // 0x5c: 2 model only
};
struct CutEvalCharacterInstance {
  struct CutEvalObject *model;
};
struct CutEvalObject {
  u8 pad0[0x5c];
  NUVEC position; // 0x5c
  u8 pad68[0xb8 - 0x68];
  NUMTX transform; // 0xb8
};

void NuGCutCharAnimProcess(CUT_LOAD_CHARACTER *character, f32 frame,
                           NUMTX *matrix, i32 *visible, u32 *animation_index,
                           f32 *animation_rate, f32 *blend_time,
                           f32 *start_frame, i32 *layer_mask);
void NuMtxMul(NUMTX *m, NUMTX *m0, NUMTX *m1);

// FUNCTION: LEGOBATMAN 0x0061b290
void CutScene_EvalCharacter(instnugcutscene_s *owner, void *load,
                            CutEvalCharacterInstance *instance,
                            CUT_LOAD_CHARACTER *character, f32 frame) {
  CutEvalObject *object = 0;
  NUMTX matrix;
  i32 visible;
  if ((character->flags & 2) == 0) {
    object = instance->model;
  }
  NuGCutCharAnimProcess(character, frame, &matrix, &visible, 0, 0, 0, 0, 0);
  instnugcutscene_s *state = owner;
  if ((state->flags88 & 0x80) != 0) {
    NuMtxMul(&matrix, &matrix, &state->matrix);
  }
  if (object != 0) {
    object->transform = matrix;
    object->position = *(NUVEC *)&matrix.m30;
  }
}

// FUNCTION: LEGOBATMAN 0x0061b320
static void
CutScene_CreateCharacterInstance(CUT_LOAD_CHARACTER *character,
                                 CutEvalCharacterInstance *instance) {
  if ((character->flags & 2) != 0) {
    instance->model = character->model;
  }
}

// FUNCTION: LEGOBATMAN 0x0061b340
static i32 CutScenePlayOncePrivate(CutWorld *world, CUTINFO *cut) {
  CUTSYS *system = world->cutscene_sys;
  i16 index = -1;
  if (system != NULL) {
    for (i32 i = 0; i < system->count; ++i) {
      if (system->records[i] == cut) {
        index = i;
      }
    }
    if (world->level_progress != NULL) {
      u32 bit = 1 << index;
      if (index != -1 && (cut->end_flags & 1) != 0 &&
          (world->level_progress->progress_state & bit) != 0) {
        return 1;
      }
      world->level_progress->progress_state |= bit;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0061b3b0
void *NewCutScene(void *info, CUTSYS *system, char *name) {
  if (info == NULL) {
    if (system == NULL || name == NULL) {
      return NULL;
    }
    info = CutScene_Find(system, name);
    if (info == NULL) {
      return NULL;
    }
  }
  if (g_unk00acb7b4 < 8 && !(*(u8 *)(*(i32 *)((char *)info + 4) + 0x88) & 2)) {
    g_unk00acb73c[g_unk00acb7b4] = info;
    g_unk00acb7b4++;
    return info;
  }
  return NULL;
}

// from saga-pc legoapi/cutscenes.cpp
// FUNCTION: LEGOBATMAN 0x0061b410
i32 CutScene_PlayingOrRequested(void *cutscene) {
  i32 i;
  if (cutscene != NULL) {
    if (cutscene == g_unk00acb71c) {
      return 1;
    }
    for (i = 0; i < g_unk00acb7b4; i++) {
      if (cutscene == g_unk00acb73c[i]) {
        return 1;
      }
    }
  } else if (g_unk00acb71c != NULL || g_unk00acb7b4 != 0) {
    return 1;
  }
  return 0;
}

void instNuGCutSceneStop(struct instnugcutscene_s *);

struct CutsceneHolder_unk {
  int pad0;
  struct instnugcutscene_s *inst;
};

extern i32 g_unk00acb798;
extern i32 g_unk00acb728;
extern f32 g_unk00aca83c;
extern f32 g_unk00aca890;
void SetUnk00a28cd0(i32 v);
void PcSetFlag009d58f8(u8 v);

struct Unk0061b460List {
  i32 *items;
  i32 count;
};
struct Unk0061b460Inner {
  char pad0[0x2824];
  u32 mask;
};
struct Unk0061b460World {
  char pad0[0x134];
  Unk0061b460Inner *inner;
  char pad138[0x2af0 - 0x138];
  Unk0061b460List *list;
};
Unk0061b460World *WorldInfo_CurrentlyActive(void);

// FUNCTION: LEGOBATMAN 0x0061b460
i32 FUN_0061b460(i32 *key) {
  Unk0061b460List *list = WorldInfo_CurrentlyActive()->list;
  if (list && key) {
    i32 found = -1;
    i32 count = list->count;
    i32 i = 0;
    i32 *p;
    if (count > 0) {
      p = list->items;
      for (; i < count; i++, p++) {
        if (*p == (i32)key) {
          found = i;
        }
      }
    }
    if (found != -1) {
      return (WorldInfo_CurrentlyActive()->inner->mask & (1 << found)) != 0;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0061b4d0
static void SetStopCutFlags(CUTINFO *cut) {
  CUTSTOPGAME = 1;
  g_unk00acb71c = cut;
  g_unk00acb798 = cut->flags & 2;
  g_unk00acb728 = cut->flags & 4;
  SetUnk00a28cd0(cut->render_group);
  g_unk00aca83c = 0.0f;
  g_unk00aca890 = 0.0f;
  PcSetFlag009d58f8(1);
}

void FUN_006d1200(void *p);

// FUNCTION: LEGOBATMAN 0x0061b520
void FUN_0061b520(CutsceneHolder_unk *h) {
  if (h != NULL) {
    FUN_006d1200(h->inst);
  }
}

// FUNCTION: LEGOBATMAN 0x0061b540
void FUN_0061b540(CutsceneHolder_unk *h) {
  if (h != NULL) {
    instNuGCutSceneStop(h->inst);
  }
}

// FUNCTION: LEGOBATMAN 0x0061b560
void Unk_0061b560(void) {}

// FUNCTION: LEGOBATMAN 0x0061b570
// from saga-pc legoapi/cutscenes.cpp
void CutScenes_Stop(CUTSYS *system) {
  if (system == NULL) {
    return;
  }
  for (i32 i = 0; i < system->count; ++i) {
    struct instnugcutscene_s *instance = system->records[i]->instance;
    if (instance != NULL) {
      instNuGCutSceneStop(instance);
    }
  }
}

// from saga-pc legoapi/cutscenes.cpp
// FUNCTION: LEGOBATMAN 0x0061b5b0
void CutScenes_Destroy(CUTSYS *system) {
  i32 i;
  if (system == NULL) {
    return;
  }
  for (i = 0; i < system->count; ++i) {
    if (system->records[i]->instance != NULL) {
      instNuGCutSceneDestroy(system->records[i]->instance);
      system->records[i]->instance = NULL;
    }
  }
  for (i = 0; i < system->count; ++i) {
    if (system->records[i]->scene != NULL) {
      NuGCutSceneDestroy(system->records[i]->scene);
      system->records[i]->scene = NULL;
    }
  }
}

// names from saga-pc legoapi/cutscenes/cutscenes.h
typedef struct cut_player_clip_config_s { // size 0x48
  i16 level_id;                           // 0x00
  u8 type;                                // 0x02
  i8 guest_episode;                       // 0x03
  char name[64];                          // 0x04
  i16 text_id;                            // 0x44
  i8 movie;                               // 0x46
  i8 b47;                                 // 0x47
} CUT_PLAYER_CLIP_CONFIG;

typedef struct CUT_PLAYER_ACTIVE { // size 0x28
  CUT_PLAYER_CLIP_CONFIG *clips;   // 0x00
  CUT_PLAYER_CLIP_CONFIG *active;  // 0x04
  u16 clip_count;                  // 0x08
  i16 return_door;                 // 0x0a
  i16 *clip_text;                  // 0x0c
  i16 *intro_text;                 // 0x10
  i16 *midtro_text;                // 0x14
  i16 *outro_text;                 // 0x18
  i16 *ending_text;                // 0x1c
  i16 *text20;                     // 0x20
  i16 *text24;                     // 0x24
} CUT_PLAYER_ACTIVE;

extern struct CUT_PLAYER_ACTIVE *CutScenePlayer;

struct GIZMOSYS_s;
void GizmoSysDraw(GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time);
extern f32 FRAMETIME;

extern char *g_unkaca56c;
extern char *g_unkaca894;
extern char *g_unkaca8c0;
i32 FUN_00648e40(u8 mask, i32 *total);

extern char *g_unk00aca8a8;
extern f32 g_unk00a97d70;
extern LEVELDATA *g_unk00aca89c;

// FUNCTION: LEGOBATMAN 0x0061b620
i32 FUN_0061b620(char *a, char *b) {
  char *p = *(char **)(a + 0x12c);
  if (p != g_unk00aca8a8 && !(*(u32 *)(p + 0x64) & 0x1000400) &&
      g_unk00a97d70 == 0.0f && NewMode == 0 && g_unk00aca89c == 0 && b != 0 &&
      !(*(u32 *)(b + 0x50) & 0x40000)) {
    if (g_unk00acb71c == b && g_unk00acb788 != 0 && g_unk00acb75c != 0) {
      return 0;
    }
    return 1;
  }
  return 0;
}

struct AnimHdrView;
typedef struct cut_load_locator_s CUT_LOAD_LOCATOR;
struct cut_load_locator_s {
  u8 pad0[0x40];
  NUVEC pivot; // 0x40
  u8 pad4c[0x50 - 0x4c];
  AnimHdrView *animation; // 0x50
  u8 pad54[0x58 - 0x54];
  u8 flags; // 0x58
};
struct DcoCutScene {
  u8 pad0[4];
  i16 blaster_object_0; // 0x4
  i16 blaster_object_1; // 0x6
};
extern DcoCutScene *CutSceneSys;

void NuAnimDataCalcTimeV2(AnimHdrView *animation, f32 frame,
                          NUANIM_TIME2 *time);
i32 NuGCutLocatorIsVisble(CUT_LOAD_LOCATOR *locator, f32 frame,
                          NUANIM_TIME2 *time, f32 *scale, f32 *rate);
f32 *NuGCutLocatorCalcMtx(CUT_LOAD_LOCATOR *locator, f32 frame, NUMTX *matrix,
                          NUANIM_TIME2 *time);
i32 Draw3DObjectMtx(struct WORLDINFO_s *world, i32 object_index, numtx_s *mtx);

// FUNCTION: LEGOBATMAN 0x0061b690
void LocatorFunction_Blaster(void *owner, void *system, void *instance,
                             CUT_LOAD_LOCATOR *locator, f32 frame,
                             NUMTX *parent, i32 unused) {
  NUANIM_TIME2 time;
  NuAnimDataCalcTimeV2(locator->animation, frame, &time);
  if (NuGCutLocatorIsVisble(locator, frame, &time, 0, 0) == 0) {
    return;
  }
  NUMTX matrix;
  NuGCutLocatorCalcMtx(locator, frame, &matrix, &time);
  if ((locator->flags & 4) != 0) {
    NuMtxPreTranslate(&matrix, &locator->pivot);
  }
  if (parent != 0) {
    NuMtxMul(&matrix, &matrix, parent);
  }
  Draw3DObjectMtx(0, CutSceneSys->blaster_object_0, &matrix);
  Draw3DObjectMtx(0, CutSceneSys->blaster_object_1, &matrix);
}

struct CutResetState {
  i32 pad0;
  f32 blend_progress; // 0x4
  u8 pad8[0x14 - 0x8];
  u8 flags;             // 0x14
  u8 current_animation; // 0x15
  u8 pad16[2];
};
struct CutResetStates {
  CutResetState *characters;
};
struct CutResetSystem {
  i32 pad0;
  u16 count; // 0x4
};
struct CutResetScene {
  u8 pad0[0x18];
  CutResetSystem *character_system; // 0x18
};
struct CutResetInstance {
  u8 pad0[0x58];
  CutResetScene *scene; // 0x58
  u8 pad5c[0xa4 - 0x5c];
  CutResetStates *character_instance; // 0xa4
};

// FUNCTION: LEGOBATMAN 0x0061b750
void CutScene_ResetCharacters(CutResetInstance *instance) {
  CutResetSystem *system = instance->scene->character_system;
  CutResetStates *states = instance->character_instance;
  for (i32 i = 0; i < system->count; ++i) {
    CutResetState *state = &states->characters[i];
    state->blend_progress = 0;
    state->flags = 0;
    state->current_animation = 0xff;
  }
}

// FUNCTION: LEGOBATMAN 0x0061b7a0
static char *FUN_0061b7a0(char *obj) {
  char *p = *(char **)(obj + 0x130);
  i32 total;
  if (p != g_unkaca56c && (*(u32 *)(p + 0x7c) & 0x4000) &&
      g_unkaca56c != NULL && FUN_00648e40(1, &total) == total) {
    return g_unkaca894 + *(i16 *)(g_unkaca56c + 0x60) * 0x150;
  }
  return g_unkaca8c0;
}

extern i32 g_unk00acb7ac;
// GLOBAL: LEGOBATMAN 0x00acb724
static u8 g_unk00acb724;
// GLOBAL: LEGOBATMAN 0x00acb780
static f32 g_unk00acb780;
// GLOBAL: LEGOBATMAN 0x00acb7a0
static f32 g_unk00acb7a0;
// GLOBAL: LEGOBATMAN 0x00acb734
static f32 g_unk00acb734;
// GLOBAL: LEGOBATMAN 0x00acb730
static f32 g_unk00acb730;
void SetLevelLights(void *set, f32 scale);
void NuGCutSceneSysRender(i32 paused);
void FUN_006f04f0(void *scene);

struct CutDrawWorld {
  u8 pad0[0x12c];
  LEVELDATA *current_level; // 0x12c
  u8 pad130[0x140 - 0x130];
  void *current_gscn; // 0x140
  u8 pad144[0x2af0 - 0x144];
  void *cutscene_sys; // 0x2af0
  void *rtl_set;      // 0x2af4
};

// FUNCTION: LEGOBATMAN 0x0061b7f0
void FUN_0061b7f0(char *w) {
  CutDrawWorld *world = (CutDrawWorld *)w;
  if (world->cutscene_sys == NULL || g_unk00acb7ac <= 0) {
    return;
  }
  SetLevelLights(world->rtl_set, 1.0f);
  CUTINFO_s *cut = (CUTINFO_s *)g_unk00acb71c;
  if (cut != NULL) {
    const i32 fade_near = cut->blob_shadow_fadenear;
    const u8 alpha = cut->blob_shadow_alpha;
    const i32 reflection = cut->reflect_range;
    g_unk00acb724 = alpha;
    const i32 fade_far = cut->blob_shadow_fadefar;
    g_unk00acb780 = static_cast<f32>(fade_near);
    g_unk00acb7a0 = static_cast<f32>(fade_far);
    g_unk00acb734 = static_cast<f32>(reflection);
  } else {
    LEVELDATA *level = world->current_level;
    const i32 fade_near = level->blob_shadow_fade_near;
    const u8 alpha = level->blobshadow_alpha;
    const i32 reflection = level->reflect_range;
    g_unk00acb724 = alpha;
    const i32 fade_far = level->blob_shadow_fade_far;
    g_unk00acb780 = static_cast<f32>(fade_near);
    g_unk00acb7a0 = static_cast<f32>(fade_far);
    g_unk00acb734 = static_cast<f32>(reflection);
  }
  g_unk00acb730 = g_unk00acb734 * g_unk00acb734;
  NuGCutSceneSysRender(Paused);
  if (g_unk00acb798 != 0 && world->current_gscn != NULL) {
    SetLevelLights(world->rtl_set, 1.0f);
    FUN_006f04f0(world->current_gscn);
  }
}

// FUNCTION: LEGOBATMAN 0x0061b920
void CutScene_DrawGizmos(char *world) {
  GIZMOSYS_s *gizmo_sys;
  if (world != NULL && (gizmo_sys = *(GIZMOSYS_s **)(world + 0x2b0c)) != NULL &&
      g_unk00acb71c != NULL &&
      (*(u32 *)((char *)g_unk00acb71c + 0x50) & 0x8000)) {
    GizmoSysDraw(gizmo_sys, world, FRAMETIME);
  }
}

struct GCutscene;
typedef void (*GCutsceneCallback)(void *);
typedef void (*GCutsceneItemCallback)(int index, GCutscene *cs, float t,
                                      void *user);
extern i32 g_unk00963964;
extern i32 g_unk00963b88;
void Unk_006c9050(i32 v);
void GCutsceneSetCallback_ad7590(GCutsceneItemCallback fn);
void GCutsceneSetCallback_ad7598(GCutsceneCallback fn);
void GCutsceneSetCallback_ad759c(GCutsceneCallback fn);
void GCutsceneSetCallback_ad75a4(GCutsceneCallback fn);
void GCutsceneSetCallback_ad75a8(GCutsceneCallback fn);
void GCutsceneSetCallback_ad75b4(GCutsceneCallback fn);
void CutScene_Cb_0061bb10(int index, GCutscene *cs, float t, i32 paused);
void CutScene_Cb_0061b750(void *p);
void CutScene_Cb_0061b290(void *p);
void CutScene_Cb_0061b9d0(void *rigid, nuhspecial_s *instance, NUMTX *matrix);

// GLOBAL: LEGOBATMAN 0x00ad7578
extern int g_cutSceneLoadingInstance_ad7578;
// GLOBAL: LEGOBATMAN 0x00acb7fc
extern volatile int g_streamCutIssued_acb7fc;
void bgLoadStreamCutScene_0061b970(void *);
void bgAckStreamCutScene_0061b960(void *);
struct BGPROCREQ *bgPostRequest(void *fn, void *param, void *data, int size);
void NuGCutSceneSysPostBackgroundLoad_006c91b0();

// FUNCTION: LEGOBATMAN 0x0061b960
void bgAckStreamCutScene_0061b960(void *param) { g_streamCutIssued_acb7fc = 0; }

// GLOBAL: LEGOBATMAN 0x009d5844
extern volatile i32 g_unk009d5844;
void instNuGCutSceneServiceLoad(void);

// FUNCTION: LEGOBATMAN 0x0061b970
void bgLoadStreamCutScene_0061b970(void *param) {
  if (g_cutSceneLoadingInstance_ad7578) {
    Unk_00618700((char *)g_unk009d5844);
    instNuGCutSceneServiceLoad();
  }
}

// FUNCTION: LEGOBATMAN 0x0061b990
void CutScenes_BGLoadManager() {
  if (g_cutSceneLoadingInstance_ad7578 != 0 && g_streamCutIssued_acb7fc == 0) {
    g_streamCutIssued_acb7fc = 1;
    bgPostRequest((void *)bgLoadStreamCutScene_0061b970,
                  (void *)bgAckStreamCutScene_0061b960, 0, 0);
  }
  NuGCutSceneSysPostBackgroundLoad_006c91b0();
}

struct CamResetView;
extern CamResetView *GameCam;
struct Unk0061b9d0Surf {
  u32 pad0;
  u32 flags;
  u32 pad8[5];
};
extern Unk0061b9d0Surf TerSurface[32];
extern i32 (*g_unk00acb800)();
extern f32 g_unk009ca98c;
struct CutLevelObject {
  nuhspecial_s special;
  u32 pad;
};
struct CutReflectWorld {
  u8 pad0[0x2b04];
  CutLevelObject *level_objects; // 0x2b04
};
f32 GameShadow(void *object, void *position, f32 probe_height, i32 mask);
extern "C" i32 ShadowInfo(void);
char *NuSpecialGetName(nuhspecial_s *sp);
i32 LevelObject_FindIndexFromName_RefOnly(char *name);
i32 LevelObject_GetReflection(i32 index);
extern "C" void NuRndrStartReflectionRender(i32 value);
extern "C" void NuRndrEndReflectionRender(void);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

// FUNCTION: LEGOBATMAN 0x0061b9d0
void CutScene_Cb_0061b9d0(void *rigid, nuhspecial_s *instance, NUMTX *matrix) {
  CutReflectWorld *world = (CutReflectWorld *)WorldInfo_CurrentlyActive();
  if (g_unk00acb800 == 0 || g_unk00acb800() == 0) {
    return;
  }
  NUVEC *position = (NUVEC *)&matrix->m30;
  if (!(NuVecDistSqr(position, (nuvec_s *)((char *)GameCam + 0xe8), 0) <
        g_unk00acb730)) {
    return;
  }
  f32 ground = GameShadow(0, position, g_unk009ca98c, -1);
  if ((f64)ground == 2000000.0) {
    return;
  }
  i32 surface = ShadowInfo();
  if (static_cast<u32>(surface) > 0x20 ||
      (TerSurface[surface].flags & 2) == 0) {
    return;
  }
  NUMTX reflection = *matrix;
  reflection.m01 = -reflection.m01;
  reflection.m11 = -reflection.m11;
  reflection.m21 = -reflection.m21;
  reflection.m31 = ground - (reflection.m31 - ground);
  nuhspecial_s *special = NULL;
  i32 index = LevelObject_FindIndexFromName_RefOnly(NuSpecialGetName(instance));
  if (index != -1) {
    index = LevelObject_GetReflection(index);
    if (index != -1) {
      special = &world->level_objects[index].special;
    }
  }
  if (special == NULL) {
    special = instance;
  }
  NuRndrStartReflectionRender(0);
  NuSpecialDrawAt(special, &reflection);
  NuRndrEndReflectionRender();
}

struct CutDrawAnimConfig {
  u32 pad0;
  u8 flags; // 0x04: 2 cycle
};

struct CutDrawHier {
  u8 pad0[0x168];
  i32 layer_count; // 0x168
  u8 pad16c[0x1a0 - 0x16c];
  u8 suppress_shadow_points; // 0x1a0
};

struct CutDrawModel {
  i16 model_id; // 0x00
  u8 pad2[2];
  CutDrawHier *hierarchy;                // 0x04
  CutDrawAnimConfig **animation_configs; // 0x08
  void **model_data_b;                   // 0x0c
  void **model_data_c;                   // 0x10
  void *points_of_interest[20];          // 0x14
  u8 pad64[0x6c - 0x64];
};

struct CutDrawGameData { // size 0x240
  i32 (*make_layer_list)(CutDrawModel *model, i16 *indices, u32 layer_mask);
  u8 pad4[0x120 - 4];
  f32 shadow_radius; // 0x120
  u8 pad124[0x13c - 0x124];
  u32 flags_13c; // 0x13c
  u8 pad140[0x144 - 0x140];
  u32 flags_144; // 0x144
  u8 pad148[0x154 - 0x148];
  i32 layer_mask_special; // 0x154
  i32 layer_mask;         // 0x158
  u8 pad15c[0x174 - 0x15c];
  u32 shadow_locators; // 0x174
  u8 pad178[0x1da - 0x178];
  u8 blob_shadow_alpha; // 0x1da
  u8 pad1db[0x214 - 0x1db];
  i8 head_locator; // 0x214
  u8 pad215;
  i8 thingy_locator; // 0x216
  u8 pad217[0x240 - 0x217];
};

struct CutDrawCharData { // size 0x48
  u32 pad0;
  u32 model_flags; // 0x04
  u8 pad8[0x24 - 8];
  CutDrawGameData *game_character; // 0x24
  u8 pad28[0x30 - 0x28];
  f32 collision_radius; // 0x30
  u8 pad34[0x3c - 0x34];
  f32 model_scale; // 0x3c
  u8 flags;        // 0x40
  u8 pad41[0x48 - 0x41];
};

struct CutDrawCharSys {
  u8 pad0[0x18];
  CutDrawModel *models;       // 0x18
  i16 *playermodelids;        // 0x1c
  CutDrawCharData *char_data; // 0x20
};

struct CutDrawSuit {
  u8 pad0[0x14];
  u32 flags; // 0x14
  u32 pad18;
  i32 layer_mask; // 0x1c
};

struct CutDrawObject {
  u8 pad0[0x50];
  CutDrawModel *character_model; // 0x50
  u8 pad54[0x5c - 0x54];
  NUVEC position; // 0x5c
  u8 pad68[0xb8 - 0x68];
  NUMTX transform; // 0xb8
  u8 padf8[0x1144 - 0xf8];
  CutDrawSuit *suit; // 0x1144
  u8 pad1148[0x15b0 - 0x1148];
  i16 character_id; // 0x15b0
};

struct CutDrawCharacter { // size 0x64
  u8 pad0[0x48];
  void *face_animation;  // 0x48
  void *extra_animation; // 0x4c
  u8 pad50[0x5c - 0x50];
  u8 flags; // 0x5c: 2 model only, 0x10 shadow, 0x20 reflection
  u8 animation_index;
  u8 locator_count; // 0x5e
  u8 pad5f;
  u8 locator_index; // 0x60
  u8 pad61[3];
};

struct CutDrawCharInst { // size 0x18
  void *model;           // 0x00
  f32 blend_progress;    // 0x04
  u8 pad8[4];
  f32 frame_a;          // 0x0c
  f32 frame_b;          // 0x10
  u8 flags;             // 0x14
  u8 current_animation; // 0x15
  u8 animation_a;       // 0x16
  u8 animation_b;       // 0x17
};

struct CutDrawLocator { // size 0x64
  u8 pad0[0x5a];
  u8 joint_index; // 0x5a
  u8 pad5b[0x64 - 0x5b];
};

struct CutDrawLocatorSys {
  CutDrawLocator *locators;
};

struct CutDrawLocatorInst { // size 0x08
  u32 pad[2];
};

struct CutDrawLocatorInstSys {
  CutDrawLocatorInst *locators;
};

struct CutDrawScene {
  u8 pad0[0x18];
  CutDrawCharacter **characters;     // 0x18
  CutDrawLocatorSys *locator_system; // 0x1c
  u8 pad20[0x41 - 0x20];
  u8 unknown_41; // 0x41
};

struct GCutscene {
  u8 pad0[0x18];
  NUMTX matrix;           // 0x18
  CutDrawScene *cutscene; // 0x58
  u8 pad5c[0x88 - 0x5c];
  u8 flags_88; // 0x88
  u8 pad89[0xa4 - 0x89];
  CutDrawCharInst **character_instance;    // 0xa4
  CutDrawLocatorInstSys *locator_instance; // 0xa8
};

struct CutDrawSystem {
  void *cheat; // 0x00
  u32 pad4;
  i16 object_id;    // 0x08
  u8 normal_layers; // 0x0a
};

struct CutDrawItem { // size 0x50
  u8 pad0[0x1a];
  i16 model_id; // 0x1a
  u8 pad1c[0x50 - 0x1c];
};
struct CutDrawItemList {
  CutDrawItem *items;
};

// GLOBAL: LEGOBATMAN 0x00acb7d8
extern i32 (*g_unk00acb7d8)(CUTINFO_s *cut, CutDrawCharacter *character);
// GLOBAL: LEGOBATMAN 0x00acb7ec
extern i32 (*g_unk00acb7ec)(CutDrawWorld *world, CUTINFO_s *cut,
                            i32 character_id);
// GLOBAL: LEGOBATMAN 0x00966470
extern i32 g_unk00966470;
extern CutDrawItemList *g_unk00965a14;
extern f32 g_unk00ad0c04;
extern f32 g_unk00ad0c08;
extern CutDrawGameData *g_unk00acb82c;
extern i32 g_shadowMethod;
extern "C" NUVEC ShadNorm;
extern char *WORLD;
extern i32 dco_id;
extern f32 dco_reflectcoord;
extern void *dco_gcdata;
extern void *dco_cmodel;
extern i32 dco_reflectaxis;

void NuGCutCharAnimProcess(CutDrawCharacter *character, f32 frame,
                           NUMTX *matrix, i32 *visible, u32 *animation_index,
                           f32 *animation_rate, f32 *blend_time,
                           f32 *start_frame, i32 *layer_mask);
i32 FUN_005e7ab0(i32 key);
void FUN_00737d60(CutDrawHier *hierarchy, void *animation_a, f32 frame_a,
                  void *animation_b, f32 frame_b, f32 blend, i32 override_count,
                  void *overrides, NUMTX *matrices);
void NuHGobjEvalAnim2(CutDrawHier *hierarchy, void *animation, f32 time,
                      i32 override_count, void *overrides, NUMTX *matrices);
void FUN_00713060(CutDrawHier *hierarchy, i32 override_count, void *overrides,
                  NUMTX *matrices);
void **NuHGobjEvalDwaBlend2(i32 count, i16 *indices, void *animation_a,
                            f32 frame_a, void *animation_b, f32 frame_b,
                            f32 blend);
void **NuHGobjEvalDwaBlend(i32 count, i16 *indices, void *animation, f32 frame);
f32 AnimEndFrame(CutDrawModel *model, i32 animation);
void StoreLocatorCoordinates(CutDrawModel *model, NUMTX *world, NUMTX *joints,
                             NUVEC *positions, NUMTX *matrices);
void EnableShadowMapRendering(i32 enable);
void ResetShadowMapRendering(void);
unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);
i32 Cheat_IsOn(void *cheat);
void SetZeroLights(void);
void FUN_0063e330(void *position, f32 scale, void *set, void *buf);
void FUN_0059b860(CutDrawHier *hierarchy, NUMTX *world, i32 render_count,
                  i16 *indices, NUMTX *joints, void **weights,
                  i32 render_flags);
void SetUnk029f400c(u8 a, u8 b);
i32 FUN_0073ab20(CutDrawHier *hierarchy, NUMTX *world, i32 render_count,
                 i16 *indices, NUMTX *joints, void **weights, i32 render_flags);
void CharScene_Draw(CutDrawWorld *world, i32 id, NUMTX *mtx,
                    NUMTX *reflection_mtx);
f32 BlobShadowFade(NUVEC *position, f32 fade_start, f32 fade_end, f32 alpha);
void FindAnglesZX(NUVEC *normal, u16 *x_rotation, u16 *z_rotation);
void FUN_007328a0(NUVEC *position, f32 radius, i32 alpha, i32 x_rotation,
                  i32 y_rotation, i32 z_rotation);
extern "C" i32 NewShadowOnPlatform(void);
f32 FindReflectionNoPlatforms(NUVEC *position);
i32 MatrixReflection(NUMTX *matrix, i32 axis, f32 plane, f32 override_plane,
                     NUMTX *out);
void DrawObjectOnCharacter(struct WORLDINFO_s *world, struct GameObject_s *gobj,
                           i32 object_id, struct nuhspecial_s *special,
                           i32 locator, i32 second_locator,
                           struct numtx_s *joints, i32 reflect, u32 layers,
                           struct numtx_s *rotation,
                           struct nuvec_s *translation, f32 alpha, f32 scale,
                           i32 extra, struct numtx_s *out);
void *APICharacterLoaded(i32 id);
i32 NuHGobjRndr(CutDrawHier *hierarchy, NUMTX *matrix, i32 count, i16 *layers);
void FUN_006d0ba0(GCutscene *inst, CutDrawLocatorSys *system,
                  CutDrawLocatorInst *state, CutDrawLocator *locator, f32 frame,
                  NUMTX *matrix, i32 paused);

// FUNCTION: LEGOBATMAN 0x0061bb10
void CutScene_Cb_0061bb10(int index, GCutscene *cs, float frame, i32 paused) {
  f32 animation_start_frame = 1.0f;
  f32 reflection_height = 2000000.0f;
  i32 visible;
  i32 layer_mask = -1;
  CutDrawObject *scene_object = NULL;
  CutDrawWorld *world = (CutDrawWorld *)WorldInfo_CurrentlyActive();
  CutDrawCharInst *instance = &cs->character_instance[0][index];
  if (instance->model == NULL) {
    return;
  }
  CutDrawScene *cutscene = cs->cutscene;
  CutDrawCharacter *character = &cutscene->characters[0][index];
  CUTSYS *cutscene_system = (CUTSYS *)world->cutscene_sys;
  if (cutscene_system == NULL) {
    return;
  }

  CUTINFO_s *cut = NULL;
  for (i32 i = 0; i < cutscene_system->count && cut == NULL; ++i) {
    CUTINFO_s *candidate = cutscene_system->records[i];
    if ((GCutscene *)candidate->instance == cs) {
      cut = candidate;
    }
  }

  CutDrawModel *model;
  i32 replacement_id;
  if (cut != NULL && g_unk00acb7d8 != NULL &&
      (replacement_id = g_unk00acb7d8(cut, character)) != -1 &&
      ((CutDrawCharSys *)apicharsys)->playermodelids[replacement_id] != -1) {
    model = &((CutDrawCharSys *)apicharsys)
                 ->models[((CutDrawCharSys *)apicharsys)
                              ->playermodelids[replacement_id]];
  } else if ((character->flags & 2) != 0) {
    model = (CutDrawModel *)instance->model;
  } else {
    scene_object = (CutDrawObject *)instance->model;
    model = scene_object->character_model;
  }
  CutDrawHier *hierarchy = model->hierarchy;
  if (hierarchy == NULL) {
    return;
  }

  const i32 character_id = model->model_id;
  CutDrawCharData *character_data =
      &((CutDrawCharSys *)apicharsys)->char_data[character_id];
  CutDrawGameData *game_data = character_data->game_character;
  NUMTX world_matrix;
  u32 animation_index;
  f32 animation_rate;
  f32 blend_time;
  NuGCutCharAnimProcess(character, frame, &world_matrix, &visible,
                        &animation_index, &animation_rate, &blend_time,
                        &animation_start_frame, &layer_mask);
  if (paused != 0) {
    animation_rate = 0.0f;
  }
  f32 up_offset = 0.0f;
  i32 extra_id = -1;
  if (layer_mask == -1) {
    if (((CutDrawSystem *)g_unk00963964)->normal_layers != 0) {
      layer_mask = game_data->layer_mask;
    } else {
      layer_mask = game_data->layer_mask_special;
    }
    if (cut != NULL && (cut->flags & 0x80000) != 0) {
      for (i32 i = 0; i < 8; ++i) {
        CutDrawObject *object = (CutDrawObject *)Player[i];
        if (object != NULL && object->character_id == character_id &&
            (cut->suit_character == -1 ||
             character_id == cut->suit_character)) {
          object = (CutDrawObject *)Player[i];
          if (object->suit != NULL && (object->suit->flags & 2) == 0) {
            layer_mask = object->suit->layer_mask;
            if ((object->suit->flags & 0x10) != 0) {
              up_offset = g_unk00ad0c04;
            } else if ((object->suit->flags & 0x40) != 0) {
              up_offset = g_unk00ad0c08;
            } else if ((object->suit->flags & 2) != 0) {
              if (g_unk00966470 != -1) {
                extra_id = g_unk00965a14->items[g_unk00966470].model_id;
              }
            }
          }
          break;
        }
      }
    }
  }
  if ((cs->flags_88 & 0x80) != 0) {
    NuMtxMul(&world_matrix, &world_matrix, &cs->matrix);
  }
  if (scene_object != NULL) {
    scene_object->transform = world_matrix;
    scene_object->position = *(NUVEC *)&world_matrix.m30;
  }
  NUVEC up;
  if (up_offset != 0.0f && cut != NULL && (cut->flags & 0x100000) == 0) {
    NuVecNorm(&up, (NUVEC *)&world_matrix.m10);
    NuVecScale(&up, &up, up_offset);
    NuVecAdd((NUVEC *)&world_matrix.m30, (NUVEC *)&world_matrix.m30, &up);
  }
  if (visible == 0) {
    return;
  }

  i16 render_indices[32];
  const i32 render_count =
      game_data->make_layer_list(model, render_indices, layer_mask);
  if (render_count < 1) {
    return;
  }

  if (animation_index != instance->current_animation) {
    if (!(blend_time > 0.0f) || instance->current_animation == 0xff) {
      instance->animation_a = static_cast<u8>(animation_index);
      if (animation_start_frame > 1.0f) {
        instance->frame_a = animation_start_frame;
      } else {
        instance->frame_a = 1.0f;
      }
    } else {
      if ((instance->flags & 1) != 0) {
        instance->animation_a = instance->animation_b;
        instance->frame_a = instance->frame_b;
      } else if (instance->current_animation > 0) {
        instance->animation_a = instance->current_animation;
      } else {
        instance->animation_a = static_cast<u8>(animation_index);
        instance->frame_a = frame;
      }
      instance->animation_b = static_cast<u8>(animation_index);
      if (animation_start_frame > 1.0f) {
        instance->frame_b = animation_start_frame;
      } else {
        instance->frame_b = 1.0f;
      }
      if (instance->animation_b != instance->animation_a) {
        instance->blend_progress = 0.0f;
        instance->flags |= 1;
      }
    }
    instance->current_animation = static_cast<u8>(animation_index);
  }

  if ((instance->flags & 1) != 0) {
    if (blend_time <= 0.0f) {
      instance->blend_progress = 1.0f;
    } else {
      instance->blend_progress += (1.0f / blend_time) * (FRAMETIME * 60.0f);
    }
    if (instance->blend_progress >= 1.0f) {
      instance->blend_progress = 0.0f;
      instance->frame_a = instance->frame_b;
      instance->animation_a = instance->animation_b;
      instance->flags ^= 1;
    }
  }

  void *animation_a;
  void *dwa_animation_a;
  if (instance->animation_a == 0) {
    instance->frame_a = frame;
    animation_a = character->face_animation;
    dwa_animation_a = character->extra_animation;
  } else {
    i32 current_animation = FUN_005e7ab0(instance->animation_a);
    if (current_animation == -1) {
      current_animation = instance->animation_a - 1;
    }
    animation_a = model->model_data_b[current_animation];
    dwa_animation_a = model->model_data_c[current_animation];
  }

  NUMTX joint_matrices[64];
  void **dwa;
  f32 end_frame;
  if ((instance->flags & 1) != 0) {
    void *animation_b;
    void *dwa_animation_b;
    if (instance->animation_b == 0) {
      instance->frame_b = frame;
      animation_b = character->face_animation;
      dwa_animation_b = character->extra_animation;
    } else {
      i32 current_animation = FUN_005e7ab0(instance->animation_b);
      if (current_animation == -1) {
        current_animation = instance->animation_b - 1;
      }
      animation_b = model->model_data_b[current_animation];
      dwa_animation_b = model->model_data_c[current_animation];
    }
    if (animation_a != NULL) {
      if (animation_b != NULL) {
        FUN_00737d60(hierarchy, animation_a, instance->frame_a, animation_b,
                     instance->frame_b, instance->blend_progress, 0, NULL,
                     joint_matrices);
      } else {
        NuHGobjEvalAnim2(hierarchy, animation_a, instance->frame_a, 0, NULL,
                         joint_matrices);
      }
    } else if (animation_b != NULL) {
      NuHGobjEvalAnim2(hierarchy, animation_b, instance->frame_b, 0, NULL,
                       joint_matrices);
    } else {
      FUN_00713060(hierarchy, 0, NULL, joint_matrices);
    }

    if (dwa_animation_a != NULL && dwa_animation_b != NULL) {
      dwa = NuHGobjEvalDwaBlend2(render_count, render_indices, dwa_animation_a,
                                 instance->frame_a, dwa_animation_b,
                                 instance->frame_b, instance->blend_progress);
    } else {
      dwa = NULL;
    }

    if (animation_b != NULL && instance->animation_b != 0xff &&
        instance->animation_b > 0 &&
        (cut == NULL || cut != g_unk00acb71c || g_unk00acb788 == 0)) {
      i32 current_animation = FUN_005e7ab0(instance->animation_b);
      if (current_animation == -1) {
        current_animation = instance->animation_b - 1;
      }
      end_frame = AnimEndFrame(model, current_animation);
      instance->frame_b += FRAMETIME * 60.0f * animation_rate;
      if (instance->frame_b > end_frame) {
        CutDrawAnimConfig *animation_info =
            model->animation_configs[current_animation];
        if ((animation_info->flags & 2) != 0) {
          instance->frame_b = instance->frame_b - end_frame + 1.0f;
        } else {
          instance->frame_b = end_frame;
        }
      }
    }
  } else {
    if (animation_a != NULL) {
      NuHGobjEvalAnim2(hierarchy, animation_a, instance->frame_a, 0, NULL,
                       joint_matrices);
    } else {
      FUN_00713060(hierarchy, 0, NULL, joint_matrices);
    }
    if (dwa_animation_a != NULL) {
      dwa = NuHGobjEvalDwaBlend(render_count, render_indices, dwa_animation_a,
                                instance->frame_a);
    } else {
      dwa = NULL;
    }
  }

  NUVEC locator_positions[20];
  NUMTX locator_matrices[20];
  NUMTX locator_parent;
  StoreLocatorCoordinates(model, &world_matrix, joint_matrices,
                          locator_positions, locator_matrices);

  if (animation_a != NULL && instance->animation_a != 0xff &&
      instance->animation_a > 0 &&
      (cut == NULL || cut != g_unk00acb71c || g_unk00acb788 == 0)) {
    i32 current_animation = FUN_005e7ab0(instance->animation_a);
    if (current_animation == -1) {
      current_animation = instance->animation_a - 1;
    }
    end_frame = AnimEndFrame(model, current_animation);
    instance->frame_a += FRAMETIME * 60.0f * animation_rate;
    if (instance->frame_a > end_frame) {
      CutDrawAnimConfig *animation_info =
          model->animation_configs[current_animation];
      if ((animation_info->flags & 2) != 0) {
        instance->frame_a = instance->frame_a - end_frame + 1.0f;
      } else {
        instance->frame_a = end_frame;
      }
    }
  }

  EnableShadowMapRendering(0);
  if (Cheats_CheckFlags(1) != 0) {
    SetZeroLights();
  } else {
    FUN_0063e330(&world_matrix.m30, 1.0f, world->rtl_set, NULL);
  }

  if (g_unk00acb7ec != NULL && g_unk00acb7ec(world, cut, character_id) != 0) {
    hierarchy->suppress_shadow_points = 1;
  } else if ((character->flags & 0x20) == 0 &&
             (character_data->model_flags & 0x10000) != 0 &&
             (character->flags & 0x10) != 0) {
    hierarchy->suppress_shadow_points = 0;
  } else {
    hierarchy->suppress_shadow_points = 1;
  }

  if ((game_data->flags_13c & 0x8000) != 0) {
    FUN_0059b860(hierarchy, &world_matrix, render_count, render_indices,
                 joint_matrices, dwa, character->flags & 8);
  }
  if (hierarchy->layer_count > 1) {
    SetUnk029f400c(cutscene->unknown_41, 1);
  }
  FUN_0073ab20(hierarchy, &world_matrix, render_count, render_indices,
               joint_matrices, dwa, character->flags & 8);

  NUMTX *attachment_matrix = NULL;
  if ((game_data->flags_144 & 0x400) != 0) {
    i32 locator = game_data->thingy_locator;
    if (locator != -1 && model->points_of_interest[locator] != NULL) {
      attachment_matrix = &locator_matrices[locator];
    } else {
      attachment_matrix = &world_matrix;
    }
    CharScene_Draw(world, character_id, attachment_matrix, NULL);
  }
  ResetShadowMapRendering();

  f32 ground_height = 2000000.0f;
  i32 surface = -1;
  i32 platform = -1;
  i32 shadow_sampled = 0;
  NUMTX shadow_matrix;
  if (g_shadowMethod != 2 && (character->flags & 0x10) != 0 &&
      g_unk00acb724 > 0 && (character_data->model_flags & 0x10000) == 0) {
    i32 shadow_alpha;
    if (game_data->blob_shadow_alpha < 0xff) {
      shadow_alpha = game_data->blob_shadow_alpha;
    } else {
      shadow_alpha = g_unk00acb724;
    }
    if (shadow_alpha > 0) {
      f32 shadow_radius;
      f32 alpha;
      u16 x_rotation;
      u16 z_rotation;
      if (game_data->shadow_locators != 0) {
        if (game_data->shadow_radius < 99.0f) {
          shadow_radius = game_data->shadow_radius;
        } else {
          shadow_radius =
              character_data->model_scale * character_data->collision_radius;
        }
        if (shadow_radius > 0.0f) {
          alpha = BlobShadowFade((NUVEC *)&world_matrix.m30, g_unk00acb780,
                                 g_unk00acb7a0, 1.0f);
          if (alpha > 0.0f) {
            const f32 scaled_alpha = alpha * shadow_alpha;
            for (i32 i = 0; i < 20; ++i) {
              if ((game_data->shadow_locators & (1 << i)) != 0 &&
                  model->points_of_interest[i] != NULL) {
                NUVEC shadow_position;
                shadow_position.x = locator_positions[i].x;
                shadow_position.y =
                    GameShadow(NULL, &locator_positions[i], g_unk009ca98c, -1);
                shadow_position.z = locator_positions[i].z;
                if (shadow_position.y != 2000000.0f && ShadNorm.y > 0.0f) {
                  shadow_position.y += 0.005f;
                  FindAnglesZX(&ShadNorm, &x_rotation, &z_rotation);
                  FUN_007328a0(&shadow_position, shadow_radius,
                               static_cast<i32>(scaled_alpha * ShadNorm.y),
                               x_rotation, 0, z_rotation);
                }
              }
            }
          }
        }
      } else {
        if (game_data->shadow_radius < 99.0f) {
          shadow_radius = game_data->shadow_radius;
        } else {
          shadow_radius = character_data->model_scale *
                          character_data->collision_radius * 2.0f;
        }
        if (shadow_radius > 0.0f) {
          ground_height =
              GameShadow(NULL, &world_matrix.m30, g_unk009ca98c, -1);
          shadow_sampled = 1;
          if (ground_height != 2000000.0f) {
            platform = NewShadowOnPlatform();
            surface = ShadowInfo();
            if (ShadNorm.y > 0.0f) {
              shadow_matrix.m30 = world_matrix.m30;
              shadow_matrix.m31 = ground_height + 0.005f;
              shadow_matrix.m32 = world_matrix.m32;
              alpha = BlobShadowFade((NUVEC *)&shadow_matrix.m30, g_unk00acb780,
                                     g_unk00acb7a0, ShadNorm.y);
              if (alpha > 0.0f) {
                FindAnglesZX(&ShadNorm, &x_rotation, &z_rotation);
                FUN_007328a0(
                    (NUVEC *)&shadow_matrix.m30, shadow_radius,
                    static_cast<i32>(shadow_alpha * alpha * ShadNorm.y),
                    x_rotation, 0, z_rotation);
              }
            }
          }
        }
      }
    }
  }

  if ((character->flags & 0x20) != 0 && (game_data->flags_13c & 0x8000) == 0 &&
      NuVecDistSqr((nuvec_s *)&world_matrix.m30,
                   (nuvec_s *)((char *)GameCam + 0xe8), NULL) < g_unk00acb730) {
    if (shadow_sampled == 0) {
      ground_height = GameShadow(NULL, &world_matrix.m30, g_unk009ca98c, -1);
      if (ground_height != 2000000.0f) {
        platform = NewShadowOnPlatform();
        surface = ShadowInfo();
      }
    }
    if (surface < 0 || surface > 31 || (TerSurface[surface].flags & 2) == 0) {
      ground_height = 2000000.0f;
    }
    if (ground_height == 2000000.0f && platform != -1) {
      ground_height = FindReflectionNoPlatforms((NUVEC *)&world_matrix.m30);
    }
    if (ground_height != 2000000.0f) {
      NUMTX reflection_matrix;
      reflection_height = ground_height;
      if (MatrixReflection(&world_matrix, 2, ground_height,
                           *(f32 *)(*(char **)(WORLD + 0x12c) + 0xd0),
                           &reflection_matrix) != 0) {
        NuRndrStartReflectionRender(0);
        FUN_0073ab20(hierarchy, &reflection_matrix, render_count,
                     render_indices, joint_matrices, dwa, character->flags & 8);
        if (attachment_matrix != NULL) {
          NUMTX attachment_reflection;
          if (MatrixReflection(attachment_matrix, 2, ground_height,
                               *(f32 *)(*(char **)(WORLD + 0x12c) + 0xd0),
                               &attachment_reflection) != 0) {
            CharScene_Draw(world, character_id, NULL, &attachment_reflection);
          }
        }
        NuRndrEndReflectionRender();
      }
    }
  }

  if (((CutDrawSystem *)g_unk00963964)->object_id != -1 &&
      ((CutDrawSystem *)g_unk00963964)->cheat != NULL &&
      Cheat_IsOn(((CutDrawSystem *)g_unk00963964)->cheat) != 0) {
    dco_id = character_id;
    dco_gcdata = game_data;
    dco_cmodel = model;
    dco_reflectaxis = reflection_height != 2000000.0f ? 2 : 0;
    dco_reflectcoord = reflection_height;
    DrawObjectOnCharacter(NULL, NULL,
                          ((CutDrawSystem *)g_unk00963964)->object_id, NULL,
                          game_data->head_locator, -1, locator_matrices,
                          reflection_height != 2000000.0f, layer_mask, NULL,
                          NULL, 1.0f, 1.0f, 0, NULL);
  }

  if (extra_id != -1) {
    CutDrawModel *extra_model = (CutDrawModel *)APICharacterLoaded(extra_id);
    if (extra_model != NULL) {
      i32 count = g_unk00acb82c[extra_id].make_layer_list(
          extra_model, render_indices, layer_mask);
      if (count > 0) {
        NuHGobjRndr(extra_model->hierarchy, &world_matrix, count,
                    render_indices);
      }
    }
  }

  if (character->locator_index != 0xff) {
    CutDrawLocatorSys *locator_system = cutscene->locator_system;
    CutDrawLocatorInstSys *locator_instance = cs->locator_instance;
    for (i32 i = 0; i < character->locator_count; ++i) {
      i32 locator_index = character->locator_index + i;
      if (locator_system->locators[locator_index].joint_index == 0xff) {
        FUN_006d0ba0(cs, locator_system,
                     &locator_instance->locators[locator_index],
                     &locator_system->locators[locator_index], frame,
                     &world_matrix, paused);
      } else {
        NuMtxMulVU0(&locator_parent,
                    &joint_matrices[locator_system->locators[locator_index]
                                        .joint_index],
                    &world_matrix);
        FUN_006d0ba0(cs, locator_system,
                     &locator_instance->locators[locator_index],
                     &locator_system->locators[locator_index], frame,
                     &locator_parent, paused);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0061cc40
void CutScenes_InitSystem(i32 system) {
  g_unk00963964 = system;
  Unk_006c9050((i32)&g_unk00963b88);
  GCutsceneSetCallback_ad7590((GCutsceneItemCallback)CutScene_Cb_0061bb10);
  GCutsceneSetCallback_ad759c((GCutsceneCallback)CutScene_Cb_0061a710);
  GCutsceneSetCallback_ad75a8(
      (GCutsceneCallback)CutScene_CreateCharacterInstance);
  GCutsceneSetCallback_ad75a4(CutScene_Cb_0061b750);
  GCutsceneSetCallback_ad7598(CutScene_Cb_0061b290);
  GCutsceneSetCallback_ad75b4((GCutsceneCallback)CutScene_Cb_0061b9d0);
}

extern char **TTab;

struct CSSubEntry {
  i16 text;
  u8 red;
  u8 green;
  u8 blue;
  u8 alpha;
  u8 align;
  u8 pad7;
  f32 start;
  f32 end;
  f32 x;
  f32 y;
  f32 xs;
  f32 ys;
  f32 max_width;
  f32 fade;
};

// FUNCTION: LEGOBATMAN 0x0061cca0
void CS_DrawSubtitles(void) {
  if ((CUTINFO_s *)g_unk00acb71c == NULL) {
    return;
  }
  CSSubEntry *subtitle =
      (CSSubEntry *)((CUTINFO_s *)g_unk00acb71c)->subtitle_data;
  if (subtitle == NULL) {
    return;
  }
  for (i32 i = 0; i < ((CUTINFO_s *)g_unk00acb71c)->subtitle_count;
       ++i, ++subtitle) {
    if (((CUTINFO_s *)g_unk00acb71c)->current_frame >= subtitle->start &&
        ((CUTINFO_s *)g_unk00acb71c)->current_frame <= subtitle->end) {
      f32 alpha = 1.0f;
      if (subtitle->fade > 0.0f) {
        f32 fade = subtitle->start + subtitle->fade;
        if (((CUTINFO_s *)g_unk00acb71c)->current_frame < fade) {
          alpha =
              (((CUTINFO_s *)g_unk00acb71c)->current_frame - subtitle->start) /
              (fade - subtitle->start);
        } else {
          fade = subtitle->end - subtitle->fade;
          if (((CUTINFO_s *)g_unk00acb71c)->current_frame > fade) {
            alpha =
                1.0f - (((CUTINFO_s *)g_unk00acb71c)->current_frame - fade) /
                           (subtitle->end - fade);
          }
        }
      }
      SmartTextEx(TTab[subtitle->text], subtitle->x, subtitle->y, 1.0f,
                  subtitle->xs, subtitle->ys, 1.0f, subtitle->align,
                  subtitle->red, subtitle->green, subtitle->blue,
                  subtitle->max_width, 1, NULL, 0,
                  (i32)((f32)subtitle->alpha * alpha));
    }
  }
}

struct CutFadeScene {
  u8 pad0[8];
  f32 end;
};
struct CutFadeInst {
  u8 pad0[0x90];
  f32 frame;
};
struct CutFadeCut {
  CutFadeScene *scene;
  CutFadeInst *inst;
  u8 pad8[0x58];
  f32 fps;
  u8 pad64[0x10c];
  f32 fades[2][4];
  u8 types[2];
  u8 pad192[0x12];
  f32 up;
  f32 down;
};

// GLOBAL: LEGOBATMAN 0x00a97cf0
extern void *g_unk00a97cf0;
void FUN_0071af80(i32 x, i32 y, i32 w, i32 h, u32 colour, void *material);

// FUNCTION: LEGOBATMAN 0x0061ce10
void FUN_0061ce10(void *p) {
  struct {
    f32 value;
  } s;
  struct {
    f32 time, r, g, b;
  } f;
  if (g_unk00a97cf0 == 0) {
    return;
  }
  CutFadeCut *c = (CutFadeCut *)p;
  if (c->down > 0.0f) {
    s.value = c->fps * c->down;
    f.time = c->scene->end - s.value;
    if (c->inst->frame > f.time) {
      s.value = (c->inst->frame - f.time) / s.value;
      if (s.value > 1.0f) {
        s.value = 1.0f;
      }
      if (s.value == 0.0f) {
        return;
      }
      FUN_0071af80(0, 0, 0x2800, 0xe00, (u32)(s.value * 128.0) << 24,
                   g_unk00a97cf0);
      return;
    }
  }
  if (c->up > 0.0f) {
    s.value = c->fps * c->up;
    f.r = s.value + 1.0f;
    bool fading = c->inst->frame < f.r;
    if (fading) {
      s.value = 1.0f - (c->inst->frame - 1.0f) / s.value;
      if (s.value < 0.0f || s.value == 0.0f) {
        return;
      }
      FUN_0071af80(0, 0, 0x2800, 0xe00, (u32)(s.value * 128.0) << 24,
                   g_unk00a97cf0);
      return;
    }
  }
  for (i32 i = 0; i < 2; i++) {
    if (c->types[i] == 0) {
      if ((f.time = c->fades[i][0]) >= 1.0f && (f.r = c->fades[i][1]) >= 1.0f &&
          (f.g = c->fades[i][2]) >= 1.0f && (f.b = c->fades[i][3]) >= 1.0f &&
          f.r >= f.time && f.r <= f.g && f.b >= f.g) {
        s.value = c->inst->frame;
        if (s.value >= f.time && s.value <= f.b) {
          if (f.time < f.r && s.value < f.r) {
            s.value = (s.value - f.time) / (f.r - f.time);
            if (s.value == 0.0f) {
              return;
            }
          } else if (f.r < f.g && s.value < f.g) {
            s.value = 1.0f;
          } else if (f.b > f.g && f.b > s.value) {
            s.value = 1.0f - (s.value - f.g) / (f.b - f.g);
            if (s.value == 0.0f) {
              return;
            }
          } else {
            return;
          }
          FUN_0071af80(0, 0, 0x2800, 0xe00, (u32)(s.value * 128.0) << 24,
                       g_unk00a97cf0);
          return;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0061d160
i32 CutScene_FindNameId(const char *name) {
  i32 i;
  for (i = 0; i < g_unk00acb7f8; i++) {
    if (NuStrICmp(name, g_unk00acb7f4[i].name) == 0) {
      return g_unk00acb7f4[i].id;
    }
  }
  return -1;
}

struct CfgClip_unk {
  i16 level_id;
  u8 type;
  u8 flag3;
  char name[64];
  i16 text_id;
  i8 b46;
  i8 b47;
};

struct CfgPlayer_unk {
  CfgClip_unk *clips;
  void *active;
  u16 clip_count;
  i16 *texts[7];
};

NUFPAR *NuFParCreate(char *filename);
i32 NuFParGetLine(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
void Unk_00618700(void);
i32 FUN_00674860(const char *name);
AREADATA *Area_FindByName(char *name, i32 *indexDest);
extern int (*g_cutAccept_acb808)(CfgClip_unk *);
extern void *g_CutsceneValue_00acb804;

// FUNCTION: LEGOBATMAN 0x0061d1b0
void CutScenePlayer_Configure(char *file, VARIPTR *buffer, VARIPTR *end,
                              i16 *a4, i16 *a5, i16 *a6, i16 *a7, i16 *a8,
                              i16 *a9, i16 *a10) {
  NUFPAR *fp;
  CfgPlayer_unk player;
  CfgClip_unk *clip;
  i32 level;
  i32 wii;

  fp = NuFParCreate(file);
  if (fp == NULL) {
    Unk_00618700(file);
    return;
  }
  buffer->addr = (buffer->addr + 3) & ~3U;
  player.clips = (CfgClip_unk *)buffer->void_ptr;
  player.active = NULL;
  player.clip_count = 0;
  player.texts[0] = a4;
  player.texts[1] = a5;
  player.texts[2] = a6;
  player.texts[3] = a7;
  player.texts[4] = a8;
  player.texts[5] = a9;
  player.texts[6] = a10;
  while (NuFParGetLine(fp)) {
    clip = &player.clips[player.clip_count];
    clip->level_id = -1;
    clip->type = 0;
    clip->flag3 = 0;
    clip->name[0] = 0;
    clip->b46 = -1;
    clip->text_id = -1;
    clip->b47 = -1;
    wii = 0;
    if (!NuFParGetWord(fp) || NuStrICmp(fp->word_buf, "clip") != 0) {
      continue;
    }
    while (NuFParGetWord(fp)) {
      if (NuStrICmp(fp->word_buf, "movie") == 0) {
        if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 64) {
          i8 c = (i8)FUN_00674860(fp->word_buf);
          clip->b46 = c;
          if (c != -1) {
            NuStrCpy(clip->name, fp->word_buf);
          }
        }
      } else if (NuStrICmp(fp->word_buf, "text_id") == 0) {
        clip->text_id = (i16)NuFParGetInt(fp);
      } else if (NuStrICmp(fp->word_buf, "in_level") == 0) {
        if (NuFParGetWord(fp)) {
          if (Level_FindByName(fp->word_buf, &level) != NULL) {
            clip->level_id = (i16)level;
          } else {
            Unk_00618700(fp->word_buf);
          }
        }
      } else if (NuStrICmp(fp->word_buf, "name") == 0) {
        if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 64) {
          clip->b46 = -1;
          NuStrCpy(clip->name, fp->word_buf);
          if (clip->level_id == -1) {
            clip->level_id = (i16)CutScene_FindNameId(clip->name);
          }
        }
      } else if (NuStrICmp(fp->word_buf, "intro") == 0) {
        clip->type = 0;
      } else if (NuStrICmp(fp->word_buf, "midtro") == 0) {
        clip->type = 1;
      } else if (NuStrICmp(fp->word_buf, "outro") == 0) {
        clip->type = 2;
      } else if (NuStrICmp(fp->word_buf, "ending") == 0) {
        clip->type = 3;
      } else if (NuStrICmp(fp->word_buf, "episode_intro") == 0) {
        clip->type = 4;
      } else if (NuStrICmp(fp->word_buf, "episode_outro") == 0) {
        clip->type = 5;
      } else if (NuStrICmp(fp->word_buf, "debug") == 0) {
        clip->type = 6;
      } else if (NuStrICmp(fp->word_buf, "always_available") == 0 ||
                 NuStrICmp(fp->word_buf, "open") == 0) {
        clip->flag3 = 4;
      } else if (NuStrICmp(fp->word_buf, "check") == 0) {
        if (NuFParGetWord(fp)) {
          if (NuStrICmp(fp->word_buf, "off") == 0) {
            clip->flag3 = 4;
          } else if (NuStrICmp(fp->word_buf, "hero_complete") == 0) {
            clip->flag3 = 1;
          } else if (NuStrICmp(fp->word_buf, "villain_complete") == 0) {
            clip->flag3 = 2;
          } else if (NuStrICmp(fp->word_buf, "100_percent") == 0) {
            clip->flag3 = 3;
          } else if (NuStrICmp(fp->word_buf, "area") == 0) {
            clip->flag3 = 0;
            if (NuFParGetWord(fp)) {
              if (Area_FindByName(fp->word_buf, &level) != NULL) {
                clip->b47 = (i8)level;
              }
            }
          }
        }
      } else if (NuStrICmp(fp->word_buf, "wii_only") == 0) {
        wii = 1;
      }
    }
    if ((clip->level_id != -1 || clip->b46 != -1) && wii == 0 &&
        clip->type != 6 &&
        (g_cutAccept_acb808 == NULL || g_cutAccept_acb808(clip) != 0)) {
      ++player.clip_count;
    }
  }
  NuFParDestroy(fp);
  if (player.clip_count > 0) {
    buffer->void_ptr = player.clips + player.clip_count;
    NuMemCpy(buffer->void_ptr, &player, sizeof(player));
    u32 a = buffer->addr;
    g_CutsceneValue_00acb804 = (void *)a;
    buffer->addr = a + sizeof(player);
  } else {
    Unk_00618700(file);
  }
}

// from saga-pc legoapi/cutscenes.cpp
// FUNCTION: LEGOBATMAN 0x0061d710
void CutScenePlayer_Reset(void) {
  if (CutScenePlayer != NULL) {
    CutScenePlayer->active = NULL;
  }
}

extern void *g_CutsceneValue_00acb804;
// FUNCTION: LEGOBATMAN 0x0061d730
void *CutScenePlayer_Active_0061d730(void) { return g_CutsceneValue_00acb804; }

// FUNCTION: LEGOBATMAN 0x0061d740
i32 CutScenePlayer_GetId_0061d740(void) {
  char *p = (char *)g_CutsceneValue_00acb804;
  if (p) {
    return *(u16 *)(p + 8);
  }
  return 0;
}

// from saga-pc legoapi/cutscenes.cpp
// FUNCTION: LEGOBATMAN 0x0061d760
void *CutScenePlayer_Active(void) {
  return CutScenePlayer != NULL ? CutScenePlayer->active : NULL;
}

// TCS layout, from saga-pc legoapi/text_tables.h
typedef struct CUT_PLAYER_INST_ANIM {
  u8 unknown_00[0x4c];
  f32 time;
  u32 flags;
} CUT_PLAYER_INST_ANIM;

nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);

f32 NuSpecialGetAnimEndFrame(nuhspecial_s *special);

extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);

struct FadeSystem {
  void SetStage(char stage);
  i32 SetFade(FADETYPE const &type, u32 frames);
};
extern FadeSystem g_unk00a97d6c;
struct Unk61d8d0Ent {
  i16 area;
  char pad02[0x44];
  i8 b46;
  char b47;
};
struct Unk61d8d0Table {
  char *entries;
  char *cur;
  u16 count;
  u8 padA;
};
extern Unk61d8d0Table *g_unk00acb804;
extern char *WORLD;
extern LEVELDATA *g_unk00aca89c;
extern i32 g_unk009686d4;
extern i32 g_unk00ab0884;
extern i32 FreePlay;
void FUN_0060f100(void *cur, i32 b, i32 c, i32 d);

struct Unk61d770Area {
  char pad0[0x7c];
  u8 f7c;
  char pad7d[0x8e - 0x7d];
  i8 f8e;
  char pad8f[0xbc - 0x8f];
};
struct Unk61d770Save {
  char pad0[3];
  u8 b3;
  char pad4[8];
};
extern Unk61d770Save *Game_AreaSave;
extern "C" i32 Game_100PercentComplete();
i32 Episode_CountOpenAreas(void *list, i32 *num_done);
extern char *EDataList;

// FUNCTION: LEGOBATMAN 0x0061d770
i32 FUN_0061d770(i32 index) {
  Unk61d8d0Table *t = g_unk00acb804;
  if (t != NULL && index >= 0 && index < t->count) {
    char *e = t->entries + index * 0x48;
    if (e[2] == 6)
      return 1;
    u8 k = e[3];
    if (k == 4)
      return 1;
    if (k == 3) {
      if (Game_100PercentComplete() == 0)
        return 0;
    } else if (k == 1 || k == 2) {
      u8 bl = (k != 1) + 1;
      for (i32 i = 0; i < EPISODECOUNT; i++) {
        char *ep = (char *)EDataList + i * 0x20;
        if ((u8)ep[0x1b] & bl) {
          if (Episode_CountOpenAreas(ep, 0) == 0)
            return 0;
        }
      }
    } else if (k == 0) {
      i32 a;
      if ((u8)e[0x47] != 0xff) {
        a = (i8)e[0x47];
      } else {
        a = *(i16 *)e;
        if (a == -1)
          return 0;
        a = ((i8 *)LDataList)[a * 0x150 + 0xab];
      }
      if (a == -1)
        return 0;
      if (((Unk61d770Area *)ADataList)[a].f7c & 2) {
        i32 x = ((Unk61d770Area *)ADataList)[a].f8e;
        if (x == -1)
          return 0;
        if (Episode_CountOpenAreas((char *)EDataList + x * 0x20, 0) != 0)
          return 2;
      } else if (Game_AreaSave != NULL && Game_AreaSave[a].b3 != 0) {
        return 1;
      }
      return 0;
    }
    return 1;
  }
  return 0;
}

static __inline void Unk61d8d0Fade(i32 n) {
  FADETYPE type;
  type.type = n;
  g_unk00a97d6c.SetFade(type, 2);
}

// FUNCTION: LEGOBATMAN 0x0061d8d0
i32 FUN_0061d8d0(i32 index) {
  Unk61d8d0Table *t = g_unk00acb804;
  if (t != NULL && index >= 0 && index < t->count) {
    if (((Unk61d8d0Ent *)t->entries)[index].b46 != -1) {
      g_unk00aca89c = *(LEVELDATA **)(WORLD + 0x12c);
      t = g_unk00acb804;
      g_unk009686d4 = ((Unk61d8d0Ent *)t->entries)[index].b46;
    } else {
      FADETYPE type;
      FUN_0060f100(&LDataList[((Unk61d8d0Ent *)t->entries)[index].area], -1, -1,
                   1);
      t = g_unk00acb804;
      t->cur = (char *)&((Unk61d8d0Ent *)t->entries)[index];
      t->padA = 1;
      Unk61d8d0Fade(6);
      g_unk00ab0884 = 0;
      FreePlay = 0;
      return 1;
    }
  }
  return 0;
}

extern char **TTab;
extern i16 *g_unk00a9581c;

struct CutEpisodeData_unk { // size 0x20
  i16 name_id;              // 0x00
  i16 text_id;              // 0x02
  u8 pad4[0x1c];
};

// FUNCTION: LEGOBATMAN 0x0061d990
void CutScenePlayer_GetText(i32 id, char *title, char *subtitle, i32 mode) {
  char buf[0x40];
  if (CutScenePlayer == NULL) {
    if (title != NULL) {
      NuStrCpy(title, "?");
    }
    if (subtitle != NULL) {
      NuStrCpy(subtitle, "?");
    }
    return;
  }
  CUT_PLAYER_CLIP_CONFIG *clip = &CutScenePlayer->clips[id];
  if (mode != 0 && (clip->movie != -1 ||
                    (clip->text_id != -1 && TTab[clip->text_id] != NULL &&
                     clip->type != 4 && clip->type != 5))) {
    mode = 0;
  }
  i16 *clip_text = CutScenePlayer->clip_text;
  if (clip_text != NULL) {
    NuStrCpy(buf, TTab[*clip_text]);
  } else {
    NuStrCpy(buf, "Clip %i");
  }
  if (title != NULL) {
    NuSPrintf(title, buf, id + 1);
    if (clip->type == 6) {
      NuStrCat(title, " - Debug");
    } else if (mode != 0) {
      switch (clip->type) {
      case 0:
        if (CutScenePlayer->intro_text != NULL) {
          NuStrCat(title, " - ");
          NuStrCat(title, TTab[*CutScenePlayer->intro_text]);
        }
        break;
      case 1:
        if (CutScenePlayer->midtro_text != NULL) {
          NuStrCat(title, " - ");
          NuStrCat(title, TTab[*CutScenePlayer->midtro_text]);
        }
        break;
      case 2:
        if (CutScenePlayer->outro_text != NULL) {
          NuStrCat(title, " - ");
          NuStrCat(title, TTab[*CutScenePlayer->outro_text]);
        }
        break;
      case 3:
        if (CutScenePlayer->ending_text != NULL) {
          NuStrCat(title, " - ");
          NuStrCat(title, TTab[*CutScenePlayer->ending_text]);
        }
        break;
      case 4:
        if (CutScenePlayer->text20 != NULL) {
          NuStrCat(title, " - ");
          NuStrCat(title, TTab[*CutScenePlayer->text20]);
        }
        break;
      case 5:
        if (CutScenePlayer->text24 != NULL) {
          NuStrCat(title, " - ");
          NuStrCat(title, TTab[*CutScenePlayer->text24]);
        }
        break;
      }
    }
  }
  if (subtitle != NULL) {
    if (clip->text_id != -1 && TTab[clip->text_id] != NULL) {
      NuStrCpy(subtitle, TTab[clip->text_id]);
    } else if (clip->movie != -1) {
      NuSPrintf(subtitle, "'%s'", clip->name);
      return;
    } else {
      LEVELDATA *levels = LDataList;
      i32 id2 = clip->level_id;
      i32 area = levels[id2].area_index;
      LEVELDATA *level = &LDataList[id2];
      if (area != -1) {
        if (ADataList[area].flags & 2) {
          i32 episode = level->dfs_mode;
          if (episode != -1) {
            i32 text = ((CutEpisodeData_unk *)EDataList)[episode].text_id;
            if (text != 0 &&
                (g_unk00a9581c == NULL || text != *g_unk00a9581c) &&
                TTab[text] != NULL) {
              NuStrCpy(subtitle, TTab[text]);
              return;
            }
          }
        } else {
          // levels[12] doubles as the area's name id
          i32 text = ADataList[area].levels[12];
          if (text != -1 && (g_unk00a9581c == NULL || text != *g_unk00a9581c) &&
              TTab[text] != NULL) {
            NuStrCpy(subtitle, TTab[text]);
            return;
          }
        }
      }
      NuStrCpy(subtitle, level->name);
    }
  }
}

// from saga-pc legoapi/cutscenes.cpp
// FUNCTION: LEGOBATMAN 0x0061dca0
void CutScenePlayer_SetObjects(CUTINFO *owner) {
  // MATCH-EXCEPTION: owner->state_entries at each use; a local copy lets VC8
  // pack the end frame into the dead parameter slot.
  i32 i;
  if (CutScenePlayer == NULL || CutScenePlayer->active == NULL) {
    return;
  }
  if (owner->state_entries == NULL) {
    return;
  }
  for (i = 0; i < owner->state_count; ++i) {
    u8 flags = owner->state_entries[i].flags;
    if ((flags & 1) != 0) {
      NuSpecialSetVisibility(&owner->state_entries[i].special, 1);
    } else if ((flags & 2) != 0) {
      NuSpecialSetVisibility(&owner->state_entries[i].special, 0);
    } else if ((flags & 4) != 0) {
      f32 time = NuSpecialGetAnimEndFrame(&owner->state_entries[i].special);
      CUT_PLAYER_INST_ANIM *animation =
          (CUT_PLAYER_INST_ANIM *)NuSpecialGetInstAnim(
              &owner->state_entries[i].special);
      if (animation != NULL) {
        animation->flags |= 1;
        animation->time = time;
      }
    }
  }
}

struct WORLDINFO_s;
struct CutLCWorld {
  u8 pad0[0x104];
  u32 buffptr;   // 0x104
  void *buffend; // 0x108
  u8 pad10c[0x5398 - 0x10c];
  void *entries;   // 0x5398
  i32 entry_count; // 0x539c
};
struct CutLCEntry { // size 0x6c
  i16 id;           // 0x00
  u8 flags;         // 0x02
  u8 pad3;
  void *obj; // 0x04
  u32 z8, zc, z10;
  void *poi[20]; // 0x14
  u32 size;      // 0x64
  u32 z68;
};
struct CutLCListEntry {
  i16 id;
  i16 pad;
};
i32 InModelList(CutLCListEntry *list, i32 id, i32 *out_index);
void *APICharacterLoaded(i32 id);
void *NuHGobjGetPOI(void *object, u8 index);
void *FUN_00732530(char *name, u32 *p, void *end);

// FUNCTION: LEGOBATMAN 0x0061dd40
void CutScenes_LoadLevelCharacters(WORLDINFO_s *w, char *buffer, i32 *abort) {
  CutLCWorld *world = (CutLCWorld *)w;
  CutLCListEntry list[17];
  CutLCEntry entries[16];
  char path[0x80];
  i32 id = 0;
  NUFPAR *fp;
  i32 count;
  CutLCEntry *entry;
  world->entries = NULL;
  world->entry_count = 0;
  fp = NuFParCreateMem("cutscenechars", buffer, 0xffff);
  if (fp == NULL) {
    return;
  }
  count = 0;
  list[0].id = -1;
  entry = entries;
  while (NuFParGetLine(fp) != 0) {
    if (abort != NULL && *abort != 0) {
      break;
    }
    if (NuFParGetWord(fp) != 0 &&
        NuStrICmp(fp->word_buf, "cutscene_character") == 0 &&
        NuFParGetWord(fp) != 0) {
      id = CharIDFromName(fp->word_buf);
      if (id != -1 && APICharacterLoaded(id) == 0 &&
          InModelList(list, id, NULL) == 0 &&
          (InStory() != 0 || (NuFParGetWord(fp) != 0 &&
                              NuStrICmp(fp->word_buf, "always_load") == 0))) {
        u32 start;
        NuStrCpy(path, "chars\\");
        NuStrCat(path, CDataList[id].dir);
        NuStrCat(path, "\\");
        NuStrCat(path, CDataList[id].name);
        NuStrCat(path, ".ghg");
        start = world->buffptr;
        world->buffptr = (start + 3) & ~3U;
        entry->obj = FUN_00732530(path, &world->buffptr, world->buffend);
        if (entry->obj != NULL) {
          entry->flags &= 0xfe;
          entry->id = (i16)id;
          entry->z8 = 0;
          entry->zc = 0;
          entry->z10 = 0;
          entry->size = world->buffptr - start;
          entry->z68 = 0;
          for (i32 i = 0; i < 20; i++) {
            entry->poi[i] = NuHGobjGetPOI(entry->obj, (u8)i);
          }
          list[count].id = (i16)id;
          count++;
          entry++;
          list[count].id = -1;
        }
      }
    }
  }
  NuFParDestroy(fp);
  world->buffptr = (world->buffptr + 3) & ~3U;
  world->entries = (void *)world->buffptr;
  if ((world->entry_count = count) > 0) {
    u32 size = count * sizeof(CutLCEntry);
    NuMemCpy(world->entries, entries, size);
    world->buffptr += size;
  }
}

struct CutsceneEntry_s {
  i16 id; // 0x0
  i16 pad2;
  void *ptr;
  char pad8[0x64];
};
struct CutsceneOwner_s {
  char pad0[0x5398];
  CutsceneEntry_s *entries;
  i32 count;
};
void FUN_00732690(void *p);

// FUNCTION: LEGOBATMAN 0x0061e000
i32 FUN_0061e000(CutsceneOwner_s *o, i32 id) {
  for (i32 i = 0; i < o->count; i++) {
    if (o->entries[i].id == id) {
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0061e040
void FUN_0061e040(CutsceneOwner_s *o) {
  for (i32 i = 0; i < o->count; i++) {
    FUN_00732690(o->entries[i].ptr);
  }
}

extern void (*g_unk00acb7c4)(CUTINFO *);
extern i32 g_unk0096399c;
extern i32 g_unk00adf68c;
// GLOBAL: LEGOBATMAN 0x00acb784
static i32 g_unk00acb784;
extern i32 g_unk00acb7a4;
void Panel_Clear(void);
void PauseGameAudio(i32 ignored);
void SetLinkedCutSceneMusic(void *context, i32 state);
void GameFog_Reset(void);
void Unk_006cf0c0(struct instnugcutscene_s *p);
void instNuGCutSceneStart(struct instnugcutscene_s *instance);
void instNuGCutScenePause(struct instnugcutscene_s *cutscene, i32 paused);

// FUNCTION: LEGOBATMAN 0x0061e080
static i32 CutScene_Start(CutWorld *world, CUTINFO *cut) {
  if (cut == NULL || cut->instance == NULL ||
      CutScenePlayOncePrivate(world, cut) != 0) {
    return 0;
  }
  Unk_006cf0c0(cut->instance);
  if (g_unk00acb7c4 != NULL) {
    g_unk00acb7c4(cut);
  }
  if (CutScenePlayer != NULL && CutScenePlayer->active != NULL) {
    CutScenePlayer_SetObjects(cut);
  }
  f32 rate = cut->frames_per_second * FRAMETIME;
  cut->instance->rate = rate;
  instNuGCutSceneStart(cut->instance);
  if ((cut->flags & 0x200) != 0) {
    cut->instance->flags88 |= 8;
  } else {
    cut->instance->flags88 &= ~8;
  }
  cut->end_flags &= ~4;
  cut->previous_frame = 0.0f;
  cut->current_frame = 0.0f;
  cut->unknown_1a0 = 0.0f;
  if (cut->music_handle != -1) {
    if (!music_man.SelectTrackByHandle(16, cut->music_handle)) {
      Unk_00618700((char *)cut->music_handle);
    }
    i32 status = music_man.PlayTrack(16, 1);
    g_unk0096399c = g_unk00adf68c;
    if (status != 1) {
      status = Unk_00618700((char *)status);
    }
    cut->instance->rate = 0.0f;
    if ((cut->flags & 1) != 0 && status == 1) {
      g_unk00acb788 = 1;
      PauseGameAudio(0);
      g_unk00acb75c = 1;
    } else {
      g_unk00acb75c = 0;
    }
  } else {
    PauseGameAudio(0);
    SetLinkedCutSceneMusic(cut->instance, cut->linked_audio != 0 ? 13 : 11);
    rate = cut->frames_per_second * FRAMETIME;
    cut->instance->rate = rate;
    if ((cut->flags & 1) == 0) {
      return 1;
    }
    g_unk00acb788 = 0;
    g_unk00acb75c = 0;
  }
  if ((cut->flags & 1) == 0) {
    return 1;
  }
  Panel_Clear();
  i32 i;
  for (g_unk00acb784 = i = 0; i < world->cutscene_sys->count; ++i) {
    if ((world->cutscene_sys->records[i]->instance->flags88 & 2) != 0) {
      if (world->cutscene_sys->records[i] != cut &&
          world->cutscene_sys->records[i]->instance != NULL &&
          (world->cutscene_sys->records[i]->flags & 1) != 0) {
        world->cutscene_sys->records[i]->instance->rate = 0.0f;
        instNuGCutSceneStop(world->cutscene_sys->records[i]->instance);
      } else {
        world->cutscene_sys->records[i]->instance->rate = 0.0f;
        instNuGCutScenePause(world->cutscene_sys->records[i]->instance, 1);
      }
    }
  }
  SetStopCutFlags(cut);
  g_unk00a97d4c = 1.0f;
  g_unk00acb7ac = 1;
  g_unk00acb7a4 = 0;
  GameFog_Reset();
  CutSceneResetTextureAnimationsPrivate(cut);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0061e300
void CutScenes_Start(CutWorld *world) {
  for (i32 i = 0; i < g_unk00acb7b4; ++i) {
    CutScene_Start(world, (CUTINFO *)g_unk00acb73c[i]);
  }
  g_unk00acb7b4 = 0;
}

struct CamResetView;
extern CamResetView *GameCam;
void GameCam_Reset(CamResetView *cam);
void FUN_006d1200(void *p);
extern i32 CutInstEndCount;
extern i32 g_unk00acb72c;
extern void *g_unk00acb76c[];
extern i32 g_unk00a97da0;

extern i32 g_unk009c5a58;
extern i32 g_unk00acb7b0;
extern CUTINFO *(*g_unk00acb7d4)(CutWorld *);

// FUNCTION: LEGOBATMAN 0x0061e350
void CutScenes_Reset(CutWorld *world) {
  CutSceneRebindPlayerCharactersPrivate((CutRbSys *)world->cutscene_sys);
  g_unk00a97d4c = 0.0f;
  g_unk00acb71c = NULL;
  g_unk00acb788 = 0;
  g_unk00acb75c = 0;
  if (world->cutscene_sys != NULL && g_unk009c5a58 != 0 &&
      ((world->current_level->flags & 0xe0) != 0 ||
       world->level_progress == NULL ||
       (world->level_progress->flags & 2) == 0)) {
    CUTINFO *cut = NULL;
    CUTSYS *system = world->cutscene_sys;
    if (CutScenePlayer != NULL) {
      CUT_PLAYER_CLIP_CONFIG *clip = CutScenePlayer->active;
      if (clip != NULL && system->count > 0) {
        if (clip->name[0] != 0) {
          cut = CutScene_Find(system, clip->name);
        }
        if (cut == NULL) {
          system = world->cutscene_sys;
          cut = system->records[0];
        }
      }
    }
    if (cut == NULL && g_unk00acb7d4 != NULL) {
      cut = g_unk00acb7d4(world);
    }
    if (cut == NULL) {
      system = world->cutscene_sys;
      for (i32 i = 0; cut == NULL && i < system->count;) {
        CUTINFO *record = system->records[i];
        if ((record->flags & 0x1000) != 0 &&
            (g_unk00acb7b0 == 0 ||
             (world->current_level->flags & 0x4e2) != 2)) {
          cut = record;
        } else {
          ++i;
        }
      }
    }
    if (cut != NULL && CutScene_Start(world, cut) != 0) {
      g_unk00a97d4c = 1.0f;
    }
  }
  g_unk00acb7b4 = 0;
  g_unk00acb7a4 = 0;
  g_unk00acb7b0 = 0;
}

// FUNCTION: LEGOBATMAN 0x0061e4a0
void FUN_0061e4a0() {
  if (g_unk00acb804 != NULL && g_unk00acb804->cur != NULL &&
      g_unk00aca89c != 0 && (g_unk00aca89c->flags & 0x1000000)) {
    FADETYPE type;
    type.type = 6;
    g_unk00a97d6c.SetFade(type, 2);
    g_unk00a97da0 = 1;
    return;
  }
  if (CutInstEndCount > 0) {
    for (i32 i = 0; i < CutInstEndCount; i++) {
      FUN_006d1200(g_unk00acb76c[i]);
      if (i == g_unk00acb72c) {
        CUTSTOPGAME = 0;
        g_unk00acb71c = NULL;
        GameCam_Reset(GameCam);
        PcSetFlag009d58f8(0);
      }
    }
  }
}

extern i32 g_unk0095f750;
extern i32 g_unk00acb760;
extern i32 g_unk00acb764;
extern i32 g_unk00acb78c;
extern i32 g_unk00acb7e8;
extern i32 g_unk00a28b4c;
extern i32 g_unk00a28b50;
extern void (*g_unk00acb7c8)(CUTINFO *);
extern void (*g_unk00acb7cc)(void);
extern void (*g_unk00acb7d0)(CUTINFO *);
extern i32 (*g_unk009441a0)(void);
extern i32 g_unk00963984;
extern LEVELDATA *g_unk00aca8a0;
extern LEVELDATA *g_unk00aca8b8;
extern LEVELDATA *g_unk00aca8bc;
extern LEVELDATA *g_unk00aca950;
extern LEVELDATA *g_unk00aca954;
extern AREADATA *g_unk00aca568;
extern i32 RenderHubFromCutscenePlayer;
extern i32 g_unk00ab0898;
extern i32 g_unk00ab39d0;
extern volatile i32 g_unk00ab39dc;
extern i32 g_unk00963954;
struct DOOR_s;
struct GameObject_s;
void FUN_006d1e40(i32 a, i32 b, f32 f);
void PlaySfxById(i32 sfx_id, nuvec_s *position);
void DebFreeAllChunksInstantly(void);
i32 instNuGCutSceneIsFinished(void *cutscene);
LEVELDATA *Area_FindNextPlayLevel(i32 levelIdx);
void Unk_00719d90Set(i32 v);
void NeedScreenGrab(i32 needed);
void PauseGameCut(void);
void NuSound3Update();
DOOR_s *Door_FindByName(WORLDINFO_s *world, char *name);
void FUN_006158f0(WORLDINFO_s *world, DOOR_s *door, GameObject_s *object,
                  i32 mode);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

static __inline i32 CutScene_SkipPressed(void) {
  if (Player[0] != NULL && (Player[0]->flags & 0x80) != 0 &&
      (Player[0]->pad->pressed & g_unk0095f750) != 0) {
    return 1;
  }
  if (Player[1] != NULL && (Player[1]->flags & 0x80) != 0 &&
      (Player[1]->pad->pressed & g_unk0095f750) != 0) {
    return 1;
  }
  return 0;
}

static __inline void CutScene_AddEnded(CUTINFO *cut) {
  if (CutInstEndCount < 4) {
    struct instnugcutscene_s *instance = cut->instance;
    g_unk00acb76c[CutInstEndCount] = instance;
    instance->flags88 |= 2;
    CutInstEndCount++;
  }
}

// The name is ours: saga-pc has no such function.
__inline i32 instNuGCutSceneIsPlaying(struct instnugcutscene_s *cutscene) {
  return (cutscene->flags88 & 2) != 0;
}

// FUNCTION: LEGOBATMAN 0x0061e550
void CutScenes_Update(CutWorld *world, i32 arg) {
  i32 active[32];
  i32 i;
  i32 stop;
  if (g_unk00acb804 != NULL && g_unk00acb804->cur != NULL &&
      g_unk00acb71c != NULL) {
    CutScenePlayer_SetObjects((CUTINFO *)g_unk00acb71c);
  }
  g_unk00acb76c[0] = NULL;
  CutInstEndCount = 0;
  g_unk00acb72c = -1;
  CUTSTOPGAME = 0;
  g_unk00acb760 = 0;
  g_unk00acb71c = NULL;
  g_unk00acb798 = 0;
  g_unk00acb764 = 0;
  g_unk00acb728 = 0;
  g_unk00acb78c = 0;
  PcSetFlag009d58f8(0);
  if (world->cutscene_sys == NULL) {
    return;
  }
  for (stop = 0; stop < world->cutscene_sys->count; stop++) {
    CUTINFO *cut = world->cutscene_sys->records[stop];
    if (cut->instance != NULL && instNuGCutSceneIsPlaying(cut->instance)) {
      if ((cut->flags & 1) != 0) {
        SetStopCutFlags(cut);
        g_unk00acb784++;
        goto found;
      }
      if ((cut->flags & 0x20) != 0) {
        g_unk00acb760 = 1;
      }
    }
  }
  stop = -1;
  SetUnk00a28cd0(1);
found:
  g_unk00acb7ac = 0;
  for (i32 i = 0; i < world->cutscene_sys->count; i++) {
    CUTINFO *cut = world->cutscene_sys->records[i];
    if (cut->instance != NULL) {
      if (instNuGCutSceneIsPlaying(cut->instance)) {
        active[i] = 1;
        cut->instance_frame = cut->instance->current_frame;
        cut->previous_frame += FRAMETIME;
        if (g_unk00acb75c != 0 && cut->previous_frame >= 23.0f) {
          g_unk00acb75c = 0;
        }
        if (stop != -1 && i != stop) {
          cut->instance->rate = 0.0f;
          instNuGCutScenePause(cut->instance, 1);
        } else {
          if (g_unk00a28b4c == 0 && g_unk00a28b50 == 0 && i == stop &&
              cut->music_handle != -1 && cut->instance->rate == 0.0f &&
              g_unk00acb75c != 0 && music_man.GetStatus(16, NULL) != 4) {
            cut->instance->rate = 0.0f;
            g_unk00acb788 = 1;
          } else if (g_unk0096399c != -1 && g_unk00adf68c < g_unk0096399c + 5) {
            cut->instance->rate = 0.0f;
            g_unk00acb788 = 1;
          } else {
            if (g_unk0096399c != -1) {
              g_unk0096399c = -1;
              music_man.PlayTrack(16, 0);
            }
            f32 rate = cut->frames_per_second * FRAMETIME;
            cut->instance->rate = rate;
            if (i == stop && g_unk00acb788 != 0) {
              g_unk00acb788 = 0;
              g_unk00acb75c = 0;
            }
            cut->current_frame += FRAMETIME;
          }
          instNuGCutScenePause(cut->instance, 0);
          if (g_unk00acb7c8 != NULL) {
            g_unk00acb7c8(cut);
          }
          CutSceneUpdateTextureAnimationsPrivate(cut);
        }
        g_unk00acb7ac++;
      } else {
        active[i] = 0;
      }
    }
  }
  FUN_006d1e40(arg, 0, 1.0f);
  if (g_unk00acb7cc != NULL) {
    g_unk00acb7cc();
  }
  if (arg == 0) {
    for (i = 0; i < world->cutscene_sys->count; i++) {
      CUTINFO *cut = world->cutscene_sys->records[i];
      if (cut->instance != NULL) {
        if (active[i] != 0 && cut->instance->rate > 0.0f) {
          for (i32 j = 0; j < 6; j++) {
            if (cut->sfx[j].id != -1 &&
                cut->instance_frame < cut->sfx[j].frame &&
                cut->instance->current_frame >= cut->sfx[j].frame) {
              PlaySfxById(cut->sfx[j].id, (cut->sfx[j].flags & 1) != 0
                                              ? (nuvec_s *)&cut->sfx[j].x
                                              : NULL);
            }
          }
          if ((cut->end_flags & 4) == 0 &&
              cut->instance_frame < cut->stop_debris &&
              cut->instance->current_frame >= cut->stop_debris) {
            DebFreeAllChunksInstantly();
            cut->end_flags |= 4;
          }
        }
        if ((stop == -1 || i != stop) && active[i] != 0 &&
            instNuGCutSceneIsFinished(cut->instance) != 0) {
          if (g_unk00acb7d0 != NULL) {
            g_unk00acb7d0(cut);
          }
          CutScene_AddEnded(cut);
        }
      }
    }
  }
  if (stop == -1 || g_unk00aca89c != NULL || NewMode != 0) {
    return;
  }
  CUTINFO *cut = world->cutscene_sys->records[stop];
  i32 skipped = 0;
  i32 pressed = CutScene_SkipPressed();
  if (FUN_0061b620((char *)world, (char *)cut) != 0) {
    if (pressed != 0) {
      if (!(CS_fade_factor(cut->unknown_1a0) >= 1.0f) && g_unk00acb7f0 != 0) {
        if (cut->unknown_1a0 <= 0.0f) {
          cut->unknown_1a0 = g_unk00963988;
        }
      } else {
        FUN_006d1200(cut->instance);
        g_unk00acb78c = 1;
        cut->unknown_1a0 = 0.0f;
        if (g_unk00963984 != 0) {
          skipped = 1;
        }
      }
    } else if (cut->unknown_1a0 > 0.0f) {
      cut->unknown_1a0 -= FRAMETIME;
    }
  } else {
    cut->unknown_1a0 = 0.0f;
  }
  GameFog_Reset();
  if (instNuGCutSceneIsFinished(cut->instance) == 0) {
    return;
  }
  if (g_unk00aca89c == NULL ||
      *(LEVELDATA **)(WORLD + 0x12c) == g_unk00aca89c ||
      (g_unk00aca89c->flags & 0x1000000) == 0) {
    FADETYPE type;
    type.type = g_unk009441a0();
    g_unk00a97d6c.SetFade(type, 0);
  }
  if (g_unk00acb7d0 != NULL) {
    g_unk00acb7d0(cut);
  }
  CutSceneResetTextureAnimationsPrivate(cut);
  i32 goto_level;
  if (skipped != 0) {
    if (cut->music_handle != -1) {
      music_man.StopAll(0);
    }
    if (g_unk00acb804 != NULL && g_unk00acb804->cur != NULL) {
      FUN_0060f100(g_unk00aca8b8, -1, -1, 1);
      RenderHubFromCutscenePlayer = 1;
    } else if (world->area != NULL && world->area == g_unk00aca568) {
      FUN_0060f100(g_unk00aca950 != NULL ? g_unk00aca950 : g_unk00aca8b4, -1,
                   -1, 1);
      if (g_unk00aca954 != NULL) {
        g_unk00aca8a0 = g_unk00aca954;
      } else {
        g_unk00aca8a0 = g_unk00aca8b4;
      }
    } else if (world->area != NULL &&
               ((world->area->flags & 2) != 0 ||
                world->area == (AREADATA *)g_unkaca56c)) {
      g_unk00aca89c = (LEVELDATA *)FUN_0061b7a0((char *)world);
    } else if (g_unk00aca8a0 != NULL &&
               (world->area == NULL || (world->area->flags & 0x40) == 0)) {
      g_unk00aca89c = g_unk00aca8a0;
      g_unk00aca8a0 = NULL;
    } else {
      CUTINFO *last = cut;
      while (last->next_cutscene[0] != 0) {
        CUTINFO *next = CutScene_Find(world->cutscene_sys, last->next_cutscene);
        if (next == NULL) {
          break;
        }
        last = next;
      }
      i32 skip_level = last->skip_level;
      if (skip_level != -1 && skip_level != world->level_index) {
        g_unk00aca89c = &LDataList[skip_level];
        if (g_unk00aca89c->area_index != world->area_index) {
          FUN_0060f100(g_unk00aca8b4, -1, -1, 1);
        } else {
          LEVELDATA *level;
          if ((world->current_level->flags & 0x80) != 0 &&
              (level = Area_FindStatusLevel(world->area, NULL)) != NULL) {
            g_unk00aca89c = level;
          } else {
            level = Area_FindNextPlayLevel(world->level_index);
            if (level != NULL && level->index != world->level_index) {
              g_unk00acb7b0 = 1;
              g_unk00aca89c = level;
            }
          }
        }
      }
    }
    if (g_unk00aca89c != NULL) {
      if (g_unk00ab39dc != -1 && g_unk00ab39dc != g_unk00aca89c->index &&
          g_unk00ab39d0 == 0) {
        Unk_00719d90Set(1);
        g_unk00ab39d0 = 1;
      }
      NeedScreenGrab(1);
      g_unk00a97d70 = 1.0f;
    } else {
      FADETYPE type;
      type.type = g_unk009441a0();
      g_unk00a97d6c.SetFade(type, 0);
      NeedScreenGrab(1);
      g_unk00a97d6c.SetStage(1);
      g_unk00acb7e8 = 1;
    }
  } else if ((goto_level = cut->goto_level) != -1 &&
             goto_level != world->level_index) {
    i32 grab = 0;
    g_unk00aca89c = &LDataList[goto_level];
    if ((g_unk00acb804 == NULL || g_unk00acb804->cur == NULL) &&
        world->area != NULL && world->area == g_unk00aca568 &&
        g_unk00aca89c->area_index != g_unk00aca568->index) {
      FUN_0060f100(g_unk00aca950 != NULL ? g_unk00aca950 : g_unk00aca8b4, -1,
                   -1, 1);
      g_unk00aca8a0 = g_unk00aca954 != NULL ? g_unk00aca954 : g_unk00aca8b4;
      grab = 1;
    } else if ((g_unk00aca89c->flags & 0x1000000) != 0) {
      if (g_unk00acb804 != NULL && g_unk00acb804->cur != NULL) {
        FUN_0060f100(g_unk00aca8b8, -1, -1, 1);
        RenderHubFromCutscenePlayer = 1;
        grab = 1;
      } else if (world->area != NULL &&
                 ((world->area->flags & 2) != 0 ||
                  world->area == (AREADATA *)g_unkaca56c)) {
        if (g_unk00ab0898 != 0) {
          g_unk00aca89c = g_unk00aca8bc;
        } else {
          g_unk00aca89c = (LEVELDATA *)FUN_0061b7a0((char *)world);
        }
      } else if (g_unk00aca8a0 != NULL &&
                 (world->area == NULL || (world->area->flags & 0x40) == 0)) {
        g_unk00aca89c = g_unk00aca8a0;
        g_unk00aca8a0 = NULL;
      }
    } else if (g_unk00acb804 != NULL && g_unk00acb804->cur != NULL &&
               (g_unk00aca89c->flags & 0xe0) == 0 &&
               (cut->end_flags & 2) == 0) {
      FUN_0060f100(g_unk00aca8b8, -1, -1, 1);
      RenderHubFromCutscenePlayer = 1;
      grab = 1;
    } else {
      FADETYPE type;
      type.type = 5;
      g_unk00a97d6c.SetFade(type, 2);
      NeedScreenGrab(1);
      g_unk00a97d70 = 1.0f;
    }
    if ((cut->flags & 0x10) != 0 || grab != 0) {
      NeedScreenGrab(1);
      g_unk00a97d70 = 1.0f;
    }
    if (g_unk00ab39dc != -1) {
      g_unk00acb7a4 = 1;
      PauseGameCut();
      music_man.PauseTrack(16);
      NuSound3Update();
      g_unk00963954 = 1;
    }
  } else {
    void *next = NewCutScene(NULL, world->cutscene_sys, cut->next_cutscene);
    if (g_unk00acb804 != NULL && g_unk00acb804->cur != NULL && next == NULL) {
      FUN_0060f100(g_unk00aca8b8, -1, -1, 1);
      RenderHubFromCutscenePlayer = 1;
    } else if ((cut->flags & 0x400) != 0) {
      NewMode = 1;
    } else if (cut->door_name[0] != 0) {
      DOOR_s *door = Door_FindByName((WORLDINFO_s *)world, cut->door_name);
      if (door != NULL) {
        FUN_006158f0((WORLDINFO_s *)world, door, NULL, 1);
      }
    } else if ((cut->flags & 0x100) != 0) {
      FADETYPE type;
      type.type = g_unk009441a0();
      g_unk00a97d6c.SetFade(type, 0);
      NeedScreenGrab(1);
      g_unk00a97d6c.SetStage(1);
      GameAudio_PlaySfx(0x40, NULL, 0, 0);
      g_unk00acb7e8 = 1;
    } else if ((cut->flags & 0x10) != 0) {
      NeedScreenGrab(1);
      g_unk00a97d70 = 1.0f;
    }
  }
  g_unk00acb728 = 0;
  if (CutInstEndCount < 4) {
    struct instnugcutscene_s *instance = cut->instance;
    g_unk00acb76c[CutInstEndCount] = instance;
    instance->flags88 |= 2;
    g_unk00acb72c = CutInstEndCount;
    CutInstEndCount++;
  }
}
