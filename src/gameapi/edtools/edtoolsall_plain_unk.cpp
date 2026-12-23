// gameapi/edtools/edtoolsall_plain.cpp (saga), between oggreader and
// terrain.c: the edbits registration setters.

#include "../../nu2api/nucore/common.h"
#include "../../nu2api/nucore/nustring.h"
#include "../gameapi_types.h"

struct nugscn_s;

// GLOBAL: LEGOBATMAN 0x00a28d00
void *unk_00a28d00;
// GLOBAL: LEGOBATMAN 0x00a28d04
struct nugscn_s *edbits_things_scene;
// GLOBAL: LEGOBATMAN 0x00a28d08
void *unk_00a28d08;

// FUNCTION: LEGOBATMAN 0x00561560
extern "C" void SetUnk00a28d00(void *value) { unk_00a28d00 = value; }

// FUNCTION: LEGOBATMAN 0x00561570
extern "C" void edbitsRegisterThingsScene(struct nugscn_s *scene) {
  edbits_things_scene = scene;
}

// FUNCTION: LEGOBATMAN 0x00561580
extern "C" void SetUnk00a28d08(void *value) { unk_00a28d08 = value; }

#include "../../nu2api/numath/nuvec.h"

// TCS layout, from saga-pc gameapi/edptl.h
typedef struct PC_EDGRAINDIVIDUAL { // size 0x20
  NUVEC position;                   // 0x00
  f32 scale;                        // 0x0c
  i16 rotation_z;                   // 0x10
  i16 rotation_y;                   // 0x12
  u8 unknown_14[0xc];               // 0x14
} PC_EDGRAINDIVIDUAL;

extern i32 EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP;

extern PC_EDGRAINDIVIDUAL *IndGrassClumps;

extern i8 edbits_what_game;

extern char edbits_level_filename[256];

struct SpecialBuf {
  i32 b[3];
};
char *NuSpecialGetName(SpecialBuf *sp);
int NuStrNICmp(const char *a, const char *b, int n);
i32 NuGScnNumSpecials(struct nugscn_s *scene);
void NuGScnGetSpecial(SpecialBuf *out, struct nugscn_s *scene, i32 idx);

// FUNCTION: LEGOBATMAN 0x005615d0
i32 edbitsFindSpecialByName(char *name, struct nugscn_s *scene) {
  if (scene != 0) {
    for (i32 i = 0; i < NuGScnNumSpecials(scene); i++) {
      SpecialBuf special;
      NuGScnGetSpecial(&special, scene, i);
      if (NuStrNICmp(NuSpecialGetName(&special), name, 0x13) == 0) {
        return i;
      }
    }
  }
  return -1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00561640
void edbitsRegisterLevel(char *filename, i8 game) {
  if (filename) {
    NuStrCpy(edbits_level_filename, filename);
  } else {
    edbits_level_filename[0] = '\0';
  }
  edbits_what_game = game;
}

extern char edbits_level_save_extension[256];

extern char edbits_level_save_name[256];

extern char edbits_level_save_directory[256];

extern char edbits_general_save_extension[256];

extern char edbits_general_save_name[256];

extern char edbits_general_save_directory[256];

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00561680
void edbitsRegisterSaveFormat(char *general_save_directory,
                              char *general_save_name,
                              char *general_save_extension,
                              char *level_save_directory, char *level_save_name,
                              char *level_save_extension) {
  if (general_save_directory) {
    NuStrCpy(edbits_general_save_directory, general_save_directory);
  } else {
    edbits_general_save_directory[0] = '\0';
  }
  if (general_save_name) {
    NuStrCpy(edbits_general_save_name, general_save_name);
  } else {
    edbits_general_save_name[0] = '\0';
  }
  if (general_save_extension) {
    NuStrCpy(edbits_general_save_extension, general_save_extension);
  } else {
    edbits_general_save_extension[0] = '\0';
  }
  if (level_save_directory) {
    NuStrCpy(edbits_level_save_directory, level_save_directory);
  } else {
    edbits_level_save_directory[0] = '\0';
  }
  if (level_save_name) {
    NuStrCpy(edbits_level_save_name, level_save_name);
  } else {
    edbits_level_save_name[0] = '\0';
  }
  if (level_save_extension) {
    NuStrCpy(edbits_level_save_extension, level_save_extension);
  } else {
    edbits_level_save_extension[0] = '\0';
  }
}

extern char edbits_datapath[256];

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00561740
void edbitsRegisterDataPath(char *path) {
  if (path) {
    NuStrCpy(edbits_datapath, path);
  } else {
    edbits_datapath[0] = '\0';
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00561780
PC_EDGRAINDIVIDUAL *GetIndGrassClump(i32 clump, i32 element) {
  return &IndGrassClumps[clump * EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP +
                         element];
}

#include "../../nu2api/numath/numtx.h"

// LB1 layout, offsets from the edgra code (0x561840).
struct PC_EDGRACLUMP { // size 0x50
  u32 unknown_00;
  i32 element_count;    // 0x04
  NUVEC position;       // 0x08
  f32 size;             // 0x14
  f32 wind;             // 0x18
  u32 unknown_1c;       // 0x1c
  u32 unknown_20;       // 0x20
  i8 page;              // 0x24
  i8 area_shape;        // 0x25
  i8 distribution;      // 0x26
  i8 kind;              // 0x27
  u32 seed;             // 0x28
  f32 min_model_size;   // 0x2c
  f32 max_model_size;   // 0x30
  i16 rotation_z;       // 0x34
  i16 rotation_y;       // 0x36
  u32 unknown_38;       // 0x38
  u32 unknown_3c;       // 0x3c
  i16 individual_index; // 0x40
  i8 follow_terrain;    // 0x42
  i8 follow_slope;      // 0x43
  f32 terrain_offset;   // 0x44
  NUMTX *matrices;      // 0x48
  NUVEC *vector_buffer; // 0x4c
};

extern i32 EdgraMaxIndividualClumps; // 0x00a29520
extern PC_EDGRACLUMP *GrassClumps;   // 0x00a29528

void NuWindSetup(u8 **mem, i32 unused, i32 arg, i32 count);
void NuFadeObjSetup(VARIPTR *buffer, VARIPTR *buffer_end, i32 max_data,
                    i32 max_groups);

// FUNCTION: LEGOBATMAN 0x005617a0
void edgraSetup(VARIPTR *buffer, VARIPTR *end, i32 clumps,
                i32 individual_clumps, i32 units_per_clump) {
  EdgraMaxClumps = clumps;
  EdgraMaxIndividualClumps = individual_clumps;
  EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP = units_per_clump;
  if (units_per_clump == 0) {
    EdgraMaxIndividualClumps = 0;
  }
  buffer->addr = (buffer->addr + 15) & ~15u;
  GrassClumps = (PC_EDGRACLUMP *)buffer->void_ptr;
  buffer->addr += EdgraMaxClumps * sizeof(PC_EDGRACLUMP);
  IndGrassClumps = (PC_EDGRAINDIVIDUAL *)buffer->void_ptr;
  buffer->addr += EdgraMaxIndividualClumps *
                  EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP *
                  sizeof(PC_EDGRAINDIVIDUAL);
  IndGrassClumpsUsed = (i32 *)buffer->void_ptr;
  buffer->addr += EdgraMaxIndividualClumps * sizeof(i32);
  NuWindSetup((u8 **)buffer, (i32)end, 0x3000, clumps);
  NuFadeObjSetup(buffer, end, 0x3000, clumps);
}

struct EdgraSample {
  f32 x;
  f32 y;
  f32 z;
  f32 w;
};

// GLOBAL: LEGOBATMAN 0x009f795c
extern NUMTX *edgra_page_matrix_stack[8];

#include "../../nu2api/numath/nutrig_unk.h"
extern "C" f32 NuFsqrt(f32 f);
u32 NuRandIntSeeded(u32 *seed);
f32 NuRandFloatSeeded(u32 *seed);
void NuVecRotateZ(NUVEC *out, NUVEC *v, i32 angle);
void NuVecRotateY(NUVEC *out, NUVEC *v, i32 angle);
f32 *FUN_0067b920(f32 *out, void *pos);
void NuMtxSetIdentity(NUMTX *m);
void NuMtxRotateX(NUMTX *m, i32 a);
void NuMtxRotateY(NUMTX *m, i32 a);
void NuMtxRotateZ(NUMTX *m, i32 a);
void NuMtxPreRotateY(NUMTX *m, i32 a);
void NuMtxScale(NUMTX *m, NUVEC *s);
void NuMtxTranslate(NUMTX *m, NUVEC *v);

// from saga-pc gameapi/gameliball.cpp (edgraCalculatePage)
// FUNCTION: LEGOBATMAN 0x00561840
void edgraCalculatePage(i8 page, i32 calculate_vectors) {
  EdgraSample samples[256];
  NUVEC offset;
  i32 clump_index;
  i32 element;
  i32 count;
  f32 height_offset;
  i32 terrain_enabled;
  i32 slope_enabled;
  NUMTX *matrix_stack;
  NUMTX *matrix;
  u32 seed;
  if (!edgra_page_used[page] || !edgra_page_scene[page] ||
      !edgra_page_matrix_stack[page] || edgra_page_on[page]) {
    return;
  }
  matrix_stack = edgra_page_matrix_stack[page];
  for (clump_index = 0; clump_index < EdgraMaxClumps; ++clump_index) {
    if (GrassClumps[clump_index].element_count == 0 ||
        (i8)GrassClumps[clump_index].page != page) {
      continue;
    }
    count = GrassClumps[clump_index].element_count;
    if (count <= 0) {
      continue;
    }
    height_offset = GrassClumps[clump_index].terrain_offset;
    terrain_enabled = (i8)GrassClumps[clump_index].follow_terrain;
    slope_enabled = (i8)GrassClumps[clump_index].follow_slope;
    if (GrassClumps[clump_index].kind == 1) {
      slope_enabled = 0;
    }
    if (!terrain_enabled) {
      slope_enabled = 0;
    }
    seed = GrassClumps[clump_index].seed;
    for (element = 0; element < count; ++element) {
      if (GrassClumps[clump_index].kind == 3) {
        samples[element].x =
            IndGrassClumps[GrassClumps[clump_index].individual_index *
                               EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP +
                           element]
                .position.x;
        samples[element].y =
            IndGrassClumps[GrassClumps[clump_index].individual_index *
                               EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP +
                           element]
                .position.y;
        samples[element].z =
            IndGrassClumps[GrassClumps[clump_index].individual_index *
                               EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP +
                           element]
                .position.z;
      } else {
        switch ((i8)GrassClumps[clump_index].area_shape) {
        case 1: {
          i32 angle = NuRandIntSeeded(&seed) & 0xffff;
          f32 radius = NuRandFloatSeeded(&seed) * GrassClumps[clump_index].size;
          offset.x = NuSinApprox(angle) * radius;
          offset.y = 0.0f;
          offset.z = NuSinApprox(0x4000 + angle) * radius;
          samples[element].w =
              NuFsqrt(offset.x * offset.x + offset.z * offset.z);
          offset.x *= samples[element].w + 1.5;
          offset.z *= samples[element].w + 1.5;
          NuVecRotateZ(&offset, &offset, GrassClumps[clump_index].rotation_z);
          NuVecRotateY(&offset, &offset, GrassClumps[clump_index].rotation_y);
          samples[element].x = offset.x;
          samples[element].y = offset.y;
          samples[element].z = offset.z;
          break;
        }
        case 2: {
          i32 angle = NuRandIntSeeded(&seed) & 0xffff;
          f32 radius = NuRandFloatSeeded(&seed) * GrassClumps[clump_index].size;
          offset.x = NuSinApprox(angle) * radius;
          offset.y = 0.0f;
          offset.z = NuSinApprox(0x4000 + angle) * radius;
          samples[element].w =
              NuFsqrt(offset.x * offset.x + offset.z * offset.z);
          NuVecRotateZ(&offset, &offset, GrassClumps[clump_index].rotation_z);
          NuVecRotateY(&offset, &offset, GrassClumps[clump_index].rotation_y);
          samples[element].x = offset.x;
          samples[element].y = offset.y;
          samples[element].z = offset.z;
          break;
        }
        case 3: {
          offset.x = (NuRandFloatSeeded(&seed) * 2.0f - 1.0) *
                     GrassClumps[clump_index].size;
          offset.y = 0.0f;
          offset.z = (NuRandFloatSeeded(&seed) * 2.0f - 1.0) *
                     GrassClumps[clump_index].size;
          samples[element].w =
              NuFsqrt(offset.x * offset.x + offset.z * offset.z);
          NuVecRotateZ(&offset, &offset, GrassClumps[clump_index].rotation_z);
          NuVecRotateY(&offset, &offset, GrassClumps[clump_index].rotation_y);
          samples[element].x = offset.x;
          samples[element].y = offset.y;
          samples[element].z = offset.z;
          break;
        }
        case 4: {
          i32 rows;
          i32 columns;
          f32 spacing_x;
          f32 spacing_z;

          rows = (i32)NuFsqrt((f32)count);
          columns = (count - 1 + rows) / rows;
          spacing_x =
              (GrassClumps[clump_index].size + GrassClumps[clump_index].size) /
              (f32)(rows - 1);
          spacing_z =
              (GrassClumps[clump_index].size + GrassClumps[clump_index].size) /
              (f32)(columns - 1);
          offset.x = (f32)(element / columns) * spacing_x -
                     GrassClumps[clump_index].size;
          offset.y = 0.0f;
          offset.z = (f32)(element % columns) * spacing_z -
                     GrassClumps[clump_index].size;
          samples[element].w =
              NuFsqrt(offset.x * offset.x + offset.z * offset.z);
          NuVecRotateZ(&offset, &offset, GrassClumps[clump_index].rotation_z);
          NuVecRotateY(&offset, &offset, GrassClumps[clump_index].rotation_y);
          samples[element].x = offset.x;
          samples[element].y = offset.y;
          samples[element].z = offset.z;
          break;
        }
        }
      }
      samples[element].x += GrassClumps[clump_index].position.x;
      samples[element].y += GrassClumps[clump_index].position.y;
      samples[element].z += GrassClumps[clump_index].position.z;
      if (GrassClumps[clump_index].kind == 3) {
        samples[element].w =
            IndGrassClumps[GrassClumps[clump_index].individual_index *
                               EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP +
                           element]
                .scale *
            (GrassClumps[clump_index].max_model_size -
             GrassClumps[clump_index].min_model_size);
        samples[element].w += GrassClumps[clump_index].min_model_size;
      } else {
        switch ((i8)GrassClumps[clump_index].distribution) {
        case 1: {
          f32 random;

          random = NuRandFloatSeeded(&seed) - 0.25;
          samples[element].w = samples[element].w * 1.25;
          samples[element].w =
              ((f64)1.2f - samples[element].w) + random * random;
          samples[element].w = samples[element].w / (f64)1.7625f *
                               GrassClumps[clump_index].max_model_size;
          if (samples[element].w < GrassClumps[clump_index].min_model_size) {
            samples[element].w = GrassClumps[clump_index].min_model_size;
          }
          break;
        }
        case 2:
          samples[element].w = NuRandFloatSeeded(&seed) *
                               (GrassClumps[clump_index].max_model_size -
                                GrassClumps[clump_index].min_model_size);
          samples[element].w += GrassClumps[clump_index].min_model_size;
          break;
        case 3:
          samples[element].w =
              samples[element].w < GrassClumps[clump_index].size
                  ? samples[element].w
                  : GrassClumps[clump_index].size;
          samples[element].w = samples[element].w /
                               GrassClumps[clump_index].size *
                               (GrassClumps[clump_index].max_model_size -
                                GrassClumps[clump_index].min_model_size);
          samples[element].w =
              GrassClumps[clump_index].max_model_size - samples[element].w;
          break;
        case 4:
          samples[element].w =
              samples[element].w < GrassClumps[clump_index].size
                  ? samples[element].w
                  : GrassClumps[clump_index].size;
          samples[element].w = NuSinApprox(
              0x4000 -
              (i32)(-(samples[element].w / GrassClumps[clump_index].size) *
                    16384.0));
          samples[element].w =
              samples[element].w * (GrassClumps[clump_index].max_model_size -
                                    GrassClumps[clump_index].min_model_size);
          samples[element].w += GrassClumps[clump_index].min_model_size;
          break;
        }
      }
    }
    matrix = matrix_stack;
    seed = GrassClumps[clump_index].seed;
    for (element = 0; element < count; ++element) {
      NUVEC position;
      NUVEC scale;

      scale.x = scale.y = scale.z = samples[element].w;
      position.x = samples[element].x;
      position.y = samples[element].y;
      position.z = samples[element].z;
      if (GrassClumps[clump_index].kind == 3) {
        if (terrain_enabled && calculate_vectors) {
          f32 tmp[3];
          NUVEC terrain = *(NUVEC *)FUN_0067b920(tmp, &position);
          GrassClumps[clump_index].vector_buffer[element] = terrain;
        }
        NuMtxSetIdentity(matrix);
        NuMtxRotateZ(matrix,
                     IndGrassClumps[GrassClumps[clump_index].individual_index *
                                        EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP +
                                    element]
                         .rotation_z);
        NuMtxRotateY(matrix,
                     IndGrassClumps[GrassClumps[clump_index].individual_index *
                                        EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP +
                                    element]
                         .rotation_y);
        if (slope_enabled) {
          NuMtxRotateZ(matrix,
                       (i32)GrassClumps[clump_index].vector_buffer[element].z);
          NuMtxRotateX(matrix,
                       (i32)GrassClumps[clump_index].vector_buffer[element].x);
        }
        NuMtxScale(matrix, &scale);
        if (terrain_enabled) {
          position.y =
              height_offset + GrassClumps[clump_index].vector_buffer[element].y;
        }
        NuMtxTranslate(matrix, &position);
      } else {
        if (terrain_enabled && calculate_vectors) {
          f32 tmp[3];
          NUVEC terrain = *(NUVEC *)FUN_0067b920(tmp, &position);
          GrassClumps[clump_index].vector_buffer[element] = terrain;
        }
        NuMtxSetIdentity(matrix);
        NuMtxPreRotateY(matrix, NuRandIntSeeded(&seed) & 0xffff);
        if (slope_enabled) {
          NuMtxRotateZ(matrix,
                       (i32)GrassClumps[clump_index].vector_buffer[element].z);
          NuMtxRotateX(matrix,
                       (i32)GrassClumps[clump_index].vector_buffer[element].x);
        }
        NuMtxScale(matrix, &scale);
        if (terrain_enabled) {
          position.y =
              height_offset + GrassClumps[clump_index].vector_buffer[element].y;
        }
        NuMtxTranslate(matrix, &position);
        if (GrassClumps[clump_index].kind == 1) {
          matrix->m33 = GrassClumps[clump_index].wind * samples[element].w;
        }
      }
      ++matrix;
    }
    GrassClumps[clump_index].matrices = matrix_stack;
    matrix_stack += count;
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00562100
void edgraClumpsReset(void) {
  i32 i;
  for (i = 0; i < EdgraMaxClumps; ++i) {
    GrassClumps[i].element_count = 0;
  }
  for (i = 0; i < 8; ++i) {
    edgra_page_used[i] = 0;
    edgra_page_scene[i] = 0;
    edgra_page_on[i] = 0;
  }
  edgra_clumps_used = 0;
  for (i = 0; i < EdgraMaxIndividualClumps; ++i) {
    IndGrassClumpsUsed[i] = 0;
  }
  edgra_ind_clumps_used = 0;
}

#include "../../nu2api/numusic/debris_types.h"

extern "C" void EdFileRead(void *buf, i32 len);
extern "C" f32 EdFileReadFloat(void);
extern "C" i32 EdFileReadInt(void);
extern "C" i16 EdFileReadShort(void);
extern "C" char EdFileReadChar(void);
extern "C" u8 EdFileReadUnsignedChar(void);
i32 FindSfxByName(const char *name, i32 n);

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOBATMAN 0x00562210
void FileLoadSingleEffectType(DEBRIS_INFO *destination, i32 version,
                              i8 category) {
  DEBRIS_INFO *effect = destination;
  i32 i;
  char sound_name[16];
  EdFileRead(effect->name, sizeof(effect->name));
  effect->category = (u8)(category);
  if (version < 28) {
    i16 rate = EdFileReadShort();
    if (rate > 0) {
      effect->frequency = (i16)(rate * 60);
    } else if (rate < 0) {
      effect->frequency = (i16)(-60 / rate);
    } else {
      effect->frequency = 0;
    }
  } else {
    effect->frequency = EdFileReadShort();
  }
  effect->max_particles = EdFileReadShort();
  if (version < 28) {
    effect->emission_start_offset = (f32)(EdFileReadShort()) / 60.0f;
    effect->emission_period = (f32)(EdFileReadShort()) / 60.0f;
    effect->emission_period_random = (f32)(EdFileReadShort()) / 60.0f;
    effect->emission_pause = (f32)(EdFileReadShort()) / 60.0f;
    effect->emission_pause_random = (f32)(EdFileReadShort()) / 60.0f;
  } else {
    effect->emission_start_offset = EdFileReadFloat();
    effect->emission_period = EdFileReadFloat();
    effect->emission_period_random = EdFileReadFloat();
    effect->emission_pause = EdFileReadFloat();
    effect->emission_pause_random = EdFileReadFloat();
  }
  if ((f32)effect->frequency != 0.0f &&
      effect->emission_period < 1.0f / (f32)effect->frequency) {
    effect->emission_period = 1.0f / (f32)effect->frequency;
  }

  effect->generator_type = (u8)(EdFileReadChar());
  effect->momentum_adjustment_type = (u8)(EdFileReadChar());
  if (version < 35) {
    effect->cutscene_only = 0;
  } else {
    effect->cutscene_only = (u8)(EdFileReadChar());
  }
  effect->disabled = 0;
  effect->particle_type = (u8)(EdFileReadChar());
  if (version < 39) {
    EdFileReadChar();
  }
  effect->status = 1;
  if (version < 40) {
    effect->camera_facing = 0;
  } else {
    effect->camera_facing = (u8)(EdFileReadChar());
  }

  effect->fade_delay = EdFileReadFloat();
  if (version < 6) {
    effect->cut_on = 0.0f;
    effect->clip_extent = 25.0f;
  } else {
    effect->cut_on = EdFileReadFloat();
    effect->clip_extent = EdFileReadFloat();
  }
  if (version < 10) {
    effect->sound_range = 0.0f;
  } else {
    effect->sound_range = EdFileReadFloat();
  }
  if (version < 23) {
    effect->sound_range_override = 0.0f;
  } else {
    effect->sound_range_override = EdFileReadFloat();
  }
  if (version >= 24) {
    effect->camera_cutoff_radius = EdFileReadFloat();
  } else {
    effect->camera_cutoff_radius = 0.5f;
  }
  if (version < 7) {
    EdFileReadInt();
    EdFileReadInt();
  }
  effect->momentum_base = EdFileReadFloat();
  effect->momentum_random_x = EdFileReadFloat();
  effect->rotor_speed_x = EdFileReadFloat();
  effect->rotor_speed_y = EdFileReadFloat();
  if (version < 18) {
    EdFileReadFloat();
    EdFileReadFloat();
    EdFileReadFloat();
  }
  effect->emitter_random_extent.x = EdFileReadFloat();
  effect->emitter_random_extent.y = EdFileReadFloat();
  effect->emitter_random_extent.z = EdFileReadFloat();
  if (version < 18) {
    EdFileReadFloat();
    EdFileReadFloat();
    EdFileReadFloat();
  }
  if ((version == 18 || version == 19) && effect->generator_type == 6) {
    effect->rotor_speed_y = (f32)(effect->rotor_speed_y * 2.0);
    effect->emitter_random_extent.z =
        (f32)(effect->emitter_random_extent.z * 2.0);
  }
  if (version >= 29) {
    effect->emitter_velocity.x = EdFileReadFloat();
    effect->emitter_velocity.y = EdFileReadFloat();
    effect->emitter_velocity.z = EdFileReadFloat();
  } else {
    effect->emitter_velocity.x = effect->emitter_velocity.y =
        effect->emitter_velocity.z = 0.0f;
  }

  effect->file_parameters[0] = EdFileReadFloat();
  effect->file_parameters[1] = EdFileReadFloat();
  effect->file_parameters[2] = EdFileReadFloat();
  effect->file_parameters[3] = EdFileReadFloat();
  effect->file_parameters[4] = EdFileReadFloat();
  effect->file_parameters[5] = EdFileReadFloat();
  effect->file_parameters[6] = EdFileReadFloat();
  effect->file_parameters[7] = EdFileReadFloat();
  effect->file_parameters[8] = EdFileReadFloat();
  effect->file_parameters[9] = EdFileReadFloat();
  effect->file_parameters[10] = EdFileReadFloat();
  effect->file_parameters[11] = EdFileReadFloat();
  effect->gravity = EdFileReadFloat();
  effect->particle_lifetime = EdFileReadFloat();
  effect->texture_frames = EdFileReadShort();
  effect->texture_rows = (u8)(EdFileReadChar());
  effect->frame_divisor = (u8)(EdFileReadChar());
  effect->animation_rate.rate = EdFileReadFloat();
  effect->jib_x_frequency = EdFileReadFloat();
  effect->jib_x_amplitude = EdFileReadFloat();
  effect->jib_y_frequency = EdFileReadFloat();
  effect->jib_y_amplitude = EdFileReadFloat();
  if (version >= 33) {
    for (i = 0; i < 8; ++i) {
      effect->colour_keys[i].time = EdFileReadFloat();
      effect->colour_keys[i].red = EdFileReadUnsignedChar();
      effect->colour_keys[i].green = EdFileReadUnsignedChar();
      effect->colour_keys[i].blue = EdFileReadUnsignedChar();
      effect->colour_keys[i].alpha_unused = EdFileReadUnsignedChar();
    }
  } else {
    for (i = 0; i < 8; ++i) {
      effect->colour_keys[i].time = EdFileReadFloat();
      effect->colour_keys[i].red = (u8)((i32)(EdFileReadFloat()));
      effect->colour_keys[i].green = (u8)((i32)(EdFileReadFloat()));
      effect->colour_keys[i].blue = (u8)((i32)(EdFileReadFloat()));
    }
  }
  for (i = 0; i < 8; ++i) {
    effect->alpha_keys[i].time = EdFileReadFloat();
    effect->alpha_keys[i].value = EdFileReadFloat();
  }
  if (version < 21) {
    effect->particle_parameter_a = 0.125f;
    effect->particle_parameter_b = 0.125f;
  } else {
    effect->particle_parameter_a = EdFileReadFloat();
    effect->particle_parameter_b = EdFileReadFloat();
  }
  effect->min_size = EdFileReadFloat();
  effect->max_size = EdFileReadFloat();
  for (i = 0; i < 8; ++i) {
    effect->width_keys[i].time = EdFileReadFloat();
    effect->width_keys[i].value = EdFileReadFloat();
  }
  for (i = 0; i < 8; ++i) {
    effect->height_keys[i].time = EdFileReadFloat();
    effect->height_keys[i].value = EdFileReadFloat();
  }
  effect->min_rotation = EdFileReadFloat();
  effect->max_rotation = EdFileReadFloat();
  for (i = 0; i < 8; ++i) {
    effect->rotation_keys[i].time = EdFileReadFloat();
    effect->rotation_keys[i].value = EdFileReadFloat();
  }
  for (i = 0; i < 8; ++i) {
    effect->scale_keys[i].time = EdFileReadFloat();
    effect->scale_keys[i].value = EdFileReadFloat();
  }
  for (i = 0; i < 8; ++i) {
    effect->extra_keys[i].time = EdFileReadFloat();
    effect->extra_keys[i].value = EdFileReadFloat();
  }
  effect->texture_u0 = EdFileReadFloat();
  effect->texture_v0 = EdFileReadFloat();
  effect->texture_u1 = EdFileReadFloat();
  effect->texture_v1 = EdFileReadFloat();

  if (version >= 3) {
    for (i = 0; i < 8; ++i) {
      effect->collision_keys[i].time = EdFileReadFloat();
      effect->collision_keys[i].value = EdFileReadFloat();
    }
    effect->process_spheres = (u8)(EdFileReadChar());
  } else {
    effect->process_spheres = 0;
  }
  if (version >= 17) {
    effect->time_group = EdFileReadChar();
  } else {
    effect->time_group = 0;
  }
  if (effect->particle_type == 7) {
    effect->time_group = 2;
  }
  if (version >= 31) {
    effect->collision_flags = (u8)(EdFileReadChar());
  } else {
    effect->collision_flags = 3;
  }
  if (version >= 32) {
    effect->use_explicit_clip_box = (u8)(EdFileReadChar());
    effect->particle_box.x = EdFileReadFloat();
    effect->particle_box.y = EdFileReadFloat();
    effect->particle_box.z = EdFileReadFloat();
  } else {
    effect->use_explicit_clip_box = 0;
    effect->particle_box.x = 1.0f;
    effect->particle_box.y = 1.0f;
    effect->particle_box.z = 1.0f;
  }
  if (version >= 36) {
    f32 thinning = EdFileReadFloat();
    effect->thinning = thinning;
    if (version == 36 && thinning < 4.0f) {
      effect->thinning = 4.0f;
    }
  } else {
    effect->thinning = 4.0f;
  }
  if (version >= 30) {
    effect->torus_radius1 = EdFileReadFloat();
    effect->torus_radius2 = EdFileReadFloat();
    effect->torus_lifetime = EdFileReadFloat();
    for (i = 0; i < 8; ++i) {
      effect->torus_keys1[i].time = EdFileReadFloat();
      effect->torus_keys1[i].value = EdFileReadFloat();
    }
    for (i = 0; i < 8; ++i) {
      effect->torus_keys2[i].time = EdFileReadFloat();
      effect->torus_keys2[i].value = EdFileReadFloat();
    }
    for (i = 0; i < 8; ++i) {
      effect->torus_keys3[i].time = EdFileReadFloat();
      effect->torus_keys3[i].value = EdFileReadFloat();
    }
  } else {
    effect->torus_radius1 = 1.0f;
    effect->torus_radius2 = 0.1f;
    effect->torus_lifetime = 0.0f;
    effect->torus_keys1[0].time = 0.0f;
    effect->torus_keys1[0].value = 0.0f;
    effect->torus_keys2[0].time = 0.0f;
    effect->torus_keys2[0].value = 0.0f;
    effect->torus_keys3[0].time = 0.0f;
    effect->torus_keys3[0].value = 0.0f;
    effect->torus_keys1[1].time = 1.0f;
    effect->torus_keys1[1].value = 1.0f;
    effect->torus_keys2[1].time = 1.0f;
    effect->torus_keys2[1].value = 1.0f;
    effect->torus_keys3[1].time = 1.0f;
    effect->torus_keys3[1].value = 1.0f;
  }

  for (i = 0; i < 8; ++i) {
    effect->particle_keys[i] = -1;
  }
  if (version >= 23) {
    const i32 sound_count = EdFileReadInt();
    for (i = 0; i < sound_count; ++i) {
      EdFileRead(sound_name, sizeof(sound_name));
      effect->sound_data[i * 3] = FindSfxByName(sound_name, sizeof(sound_name));
      effect->sound_data[i * 3 + 1] = EdFileReadInt();
      effect->sound_data[i * 3 + 2] = EdFileReadInt();
    }
    for (i = sound_count; i < 4; ++i) {
      effect->sound_data[i * 3] = -1;
    }
  } else {
    for (i = 0; i < 4; ++i) {
      if (version >= 11) {
        effect->sound_data[i * 3] = EdFileReadInt();
        effect->sound_data[i * 3 + 1] = EdFileReadInt();
        effect->sound_data[i * 3 + 2] = EdFileReadInt();
      } else {
        effect->sound_data[i * 3] = -1;
        effect->sound_data[i * 3 + 1] = 0;
        effect->sound_data[i * 3 + 2] = 0;
      }
    }
  }
  if (version >= 16) {
    if (version >= 41) {
      effect->trail_count = EdFileReadChar();
    } else {
      effect->trail_count = (i8)EdFileReadInt();
    }
    effect->trail_time = EdFileReadFloat();
  } else {
    effect->trail_count = 0;
    effect->trail_time = 0.0f;
  }
  if (version >= 25) {
    if (version >= 41) {
      effect->radial_segments = (u8)EdFileReadChar();
    } else {
      effect->radial_segments = (u8)EdFileReadInt();
    }
    effect->radial_floor = EdFileReadFloat();
  } else {
    effect->radial_segments = 5;
    effect->radial_floor = 0.5f;
  }
  if (version >= 26) {
    effect->scale_in_time = EdFileReadFloat();
  } else {
    effect->scale_in_time = 0.0f;
  }
  effect->scale = 1.0f;
  effect->base_effect_index = 0;
  if (version >= 42) {
    effect->unknown_413 = (u8)EdFileReadChar();
  } else {
    effect->unknown_413 = 0;
  }
}

struct Unk00562be0Entry {
  i32 first;
  char pad[0x54];
};
extern Unk00562be0Entry g_unk009eaf08[512];
extern i32 edpp_page_used[8];

// FUNCTION: LEGOBATMAN 0x00562be0
void FUN_00562be0(void) {
  i32 i;
  for (i = 0; i < 512; ++i) {
    g_unk009eaf08[i].first = -1;
  }
  for (i = 0; i < 8; ++i) {
    edpp_page_used[i] = 0;
    g_unk00a0fa1c[i] = 0;
    g_unk009e8954[i] = 0;
  }
  g_unk00a29550 = 0;
  g_unk009e89a8 = 0;
}
