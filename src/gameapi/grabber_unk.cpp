// gameapi/grabber_unk.cpp: Grabber_* (saga gizmos_grabber.cpp); file name
// unproven.

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/common.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00600790
static f32 NuSinApprox(i32 angle);

struct GRABBERSYS_s {
  u8 pad000[0x692];
  u8 active; // 0x692
};

// FUNCTION: LEGOBATMAN 0x00601280
i32 Grabber_IsActiveGrabber(GameObject_s *object) {
  GRABBERSYS_s *sys = WorldInfo_CurrentlyActive()->grabber_sys;
  if (sys == 0)
    return -1;
  if ((object->p54->p24->flags148 & 0x8000000) == 0)
    return -1;
  return sys->active != 0;
}

#include "../batman/leveldata_unk.h"
#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00600830
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00600840
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00600860
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// GLOBAL: LEGOBATMAN 0x00969650
extern f32 g_unk00969650[8];

// FUNCTION: LEGOBATMAN 0x00600880
static void NuMtxSetRotationZInline(f32 *m, i32 a) {
  f32 cosz = NuSinApprox(a + 0x4000);
  f32 sinz = NuSinApprox(a);
  m[0] = cosz;
  m[1] = sinz;
  m[2] = 0.0f;
  m[3] = 0.0f;
  m[4] = -sinz;
  m[5] = cosz;
  m[6] = 0.0f;
  m[7] = 0.0f;
  m[8] = g_unk00969650[0];
  m[9] = g_unk00969650[1];
  m[10] = g_unk00969650[2];
  m[11] = g_unk00969650[3];
  m[12] = g_unk00969650[4];
  m[13] = g_unk00969650[5];
  m[14] = g_unk00969650[6];
  m[15] = g_unk00969650[7];
}

// FUNCTION: LEGOBATMAN 0x00600910
static void NuMtxRotateXInline(f32 *m, i32 a);

i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);

// The grabber being configured by the Grab_ keyword parsers.
struct APICHARACTERMODEL;

struct GRABBER_s {
  numtx_s matrix; // 0x000
  u8 pad040[0x580 - 0x40];
  NUVEC initial_position; // 0x580
  u8 pad58c[0x5b0 - 0x58c];
  APICHARACTERMODEL *character_model; // 0x5b0
  u8 pad5b4[0x5fc - 0x5b4];
  nuhspecial_s special;         // 0x5fc
  nuhspecial_s shadow_special;  // 0x608
  char grab_sound_effect[0x3c]; // 0x614
  f32 scale;                    // 0x650
  f32 speed;                    // 0x654
  f32 radius;                   // 0x658
  u8 pad65c[0x674 - 0x65c];
  i32 grab_effect; // 0x674
  u8 pad678[0x67c - 0x678];
  i16 character;   // 0x67c
  i16 platform_id; // 0x67e
  i16 min_rot;     // 0x680
  i16 max_rot;     // 0x682
  i16 rot_min_cur; // 0x684
  i16 rot_max_cur; // 0x686
  u8 pad688[0x68c - 0x688];
  i16 start_ang; // 0x68c
  u8 pad68e[0x68f - 0x68e];
  u8 move;     // 0x68f, 1 = zy, 2 = x
  u8 invert_x; // 0x690
  u8 pad691[0x692 - 0x691];
  u8 active;       // 0x692
  u8 show_grabber; // 0x693
  union {
    u32 flags; // 0x694
    struct {
      u32 flags_lo : 4;
      u32 rotate : 1; // 0x10
    } bits;
  };
  i16 sfx[7]; // 0x698: idle, move, down, grab, drop, up, magnetattach
};

// GLOBAL: LEGOBATMAN 0x00aca69c
extern GRABBER_s *Grab_grabber;

// FUNCTION: LEGOBATMAN 0x006009e0
void Grab_radius(NUFPAR *parser) {
  Grab_grabber->radius = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00600a00
void Grab_speed(NUFPAR *parser) {
  Grab_grabber->speed = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00600a20
void Grab_rotate(NUFPAR *parser) {
  Grab_grabber->bits.rotate = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x00600a50
void Grab_scale(NUFPAR *parser) {
  Grab_grabber->scale = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00600a70
void Grab_move_zy(NUFPAR *parser) { Grab_grabber->move = 1; }

// FUNCTION: LEGOBATMAN 0x00600a80
void Grab_move_x(NUFPAR *parser) { Grab_grabber->move = 2; }

// FUNCTION: LEGOBATMAN 0x00600a90
void Grab_invert_x(NUFPAR *parser) { Grab_grabber->invert_x = 1; }

// FUNCTION: LEGOBATMAN 0x00600ae0
void Grab_shadow(NUFPAR *parser) {
  Grab_grabber->flags |= 0x20;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    Grab_grabber->flags &= ~0x20;
}

// FUNCTION: LEGOBATMAN 0x00600c40
void Grab_hide_grabber(NUFPAR *parser) { Grab_grabber->show_grabber = 0; }

// FUNCTION: LEGOBATMAN 0x00600c60
void Grab_can_bounce_heavy(NUFPAR *parser) { Grab_grabber->flags |= 0x100; }

// FUNCTION: LEGOBATMAN 0x00600c70
void Grab_seek_to_plug(NUFPAR *parser) { Grab_grabber->flags |= 0x80; }

// FUNCTION: LEGOBATMAN 0x00600c80
void Grab_magnet(NUFPAR *parser) { Grab_grabber->flags |= 0x800; }

// FUNCTION: LEGOBATMAN 0x00600c90
void Grab_crane(NUFPAR *parser) { Grab_grabber->flags |= 0x200; }

// FUNCTION: LEGOBATMAN 0x00600ca0
void Grab_not_active(NUFPAR *parser) { Grab_grabber->active = 0; }

// GLOBAL: LEGOBATMAN 0x00ad6900
extern i32 (*g_unk00ad6900)(char *name);

WORLDINFO_s *WorldInfo_CurrentlyLoading(void);
i32 FindGameDebris(void *debris_sys, char *name);
int NuAToI(const char *s);

// FUNCTION: LEGOBATMAN 0x00600aa0
void Grab_character(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0)
    Grab_grabber->character = g_unk00ad6900(parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00600b30
void Grab_minrot(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    Grab_grabber->min_rot = (NuAToI(parser->word_buf) << 16) / 360;
    Grab_grabber->rot_min_cur = Grab_grabber->min_rot;
  }
}

// FUNCTION: LEGOBATMAN 0x00600b90
void Grab_maxrot(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    Grab_grabber->max_rot = (NuAToI(parser->word_buf) << 16) / 360;
    Grab_grabber->rot_max_cur = Grab_grabber->max_rot;
  }
}

// FUNCTION: LEGOBATMAN 0x00600bf0
void Grab_start_ang(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0)
    Grab_grabber->start_ang = (NuAToI(parser->word_buf) << 16) / 360;
}

// FUNCTION: LEGOBATMAN 0x00600c50
void Grab_can_bounce(NUFPAR *parser) { Grab_grabber->flags |= 0x40; }

// FUNCTION: LEGOBATMAN 0x00600cb0
void Grab_swapblowup(NUFPAR *parser) { Grab_grabber->flags |= 0x400; }

// FUNCTION: LEGOBATMAN 0x00600cc0
void Grab_grabeffect(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0)
    Grab_grabber->grab_effect =
        FindGameDebris(WorldInfo_CurrentlyLoading()->p138, parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00600d00
void Grab_grabsoundeffect(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0)
    NuStrCpy(Grab_grabber->grab_sound_effect, parser->word_buf);
}

i32 GetSfxId(char *name);

// FUNCTION: LEGOBATMAN 0x00600d30
void Grab_sfx(NUFPAR *parser) {
  i16 *sfx = 0;
  if (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "idle") == 0)
      sfx = &Grab_grabber->sfx[0];
    else if (NuStrICmp(parser->word_buf, "move") == 0)
      sfx = &Grab_grabber->sfx[1];
    else if (NuStrICmp(parser->word_buf, "down") == 0)
      sfx = &Grab_grabber->sfx[2];
    else if (NuStrICmp(parser->word_buf, "grab") == 0)
      sfx = &Grab_grabber->sfx[3];
    else if (NuStrICmp(parser->word_buf, "drop") == 0)
      sfx = &Grab_grabber->sfx[4];
    else if (NuStrICmp(parser->word_buf, "up") == 0)
      sfx = &Grab_grabber->sfx[5];
    else if (NuStrICmp(parser->word_buf, "magnetattach") == 0)
      sfx = &Grab_grabber->sfx[6];
    if (sfx != 0 && NuFParGetWord(parser) != 0)
      *sfx = GetSfxId(parser->word_buf);
  }
}

// FUNCTION: LEGOBATMAN 0x00600e80
void Grab_drop_when_disabled(NUFPAR *parser) { Grab_grabber->flags |= 0x1000; }

// GLOBAL: LEGOBATMAN 0x00962c48
extern char g_unk00962c48[];
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 g_unk00aca574;

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
int NuFParGetLine(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
APICHARACTERMODEL *APICharacterLoaded(i32 character_id);
extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
void NuMemCpy(void *destination, const void *source, u32 count);
i32 GameAudio_GetSfxId(i32 sfx);

// STUB: LEGOBATMAN 0x00600e90
void Grabber_Configure(WORLDINFO_s *world, char *config) {
  nuhspecial_s special;
  NUFPAR *parser;
  u8 active;
  if (g_unk00aca574 != 0 || (world->current_level->flags & 0xe0) != 0 ||
      world->grabber_sys != 0)
    return;
  if (NuSpecialFind(world->scn140, &special, "grabber", 1) == 0)
    return;
  world->grabber_sys = (GRABBERSYS_s *)((world->buf104.addr + 15) & ~15u);
  world->buf104.void_ptr = (GRABBER_s *)world->grabber_sys + 1;
  Grab_grabber = (GRABBER_s *)world->grabber_sys;
  Grab_grabber->special = special;
  parser = NuFParCreateMem("grabbers", config, 0xffff);
  if (parser == 0)
    return;
  NuFParPushCom(parser, g_unk00962c48);
  active = 0;
  while (NuFParGetLine(parser) != 0) {
    if (NuFParGetWord(parser) != 0) {
      if (NuStrICmp(parser->word_buf, "grabber_start") == 0) {
        Grab_grabber->move = 0;
        Grab_grabber->radius = 0.5f;
        Grab_grabber->speed = 1.0f;
        Grab_grabber->flags &= ~0x10;
        Grab_grabber->scale = 1.0f;
        Grab_grabber->invert_x = 0;
        Grab_grabber->flags |= 0x20;
        active = 1;
        Grab_grabber->character = g_unk00ad6900("grabbercontrol");
        Grab_grabber->min_rot = 0;
        Grab_grabber->max_rot = 0;
        Grab_grabber->rot_min_cur = 0;
        Grab_grabber->rot_max_cur = 0;
        Grab_grabber->start_ang = 0;
        Grab_grabber->show_grabber = 1;
        Grab_grabber->active = 1;
        Grab_grabber->grab_effect = -1;
        Grab_grabber->flags &= ~0x800;
        Grab_grabber->flags &= ~0x200;
        Grab_grabber->sfx[0] = GameAudio_GetSfxId(0x89);
        Grab_grabber->sfx[1] = GameAudio_GetSfxId(0x8a);
        Grab_grabber->sfx[2] = GameAudio_GetSfxId(0x8b);
        Grab_grabber->sfx[3] = GameAudio_GetSfxId(0x8c);
        Grab_grabber->sfx[4] = GameAudio_GetSfxId(0x8d);
        Grab_grabber->sfx[5] = GameAudio_GetSfxId(0x8e);
        Grab_grabber->sfx[6] = GameAudio_GetSfxId(0x8f);
      } else if (NuStrICmp(parser->word_buf, "grabber_end") == 0) {
        break;
      } else if (active != 0) {
        NuFParInterpretWord(parser);
      }
    }
  }
  NuFParDestroy(parser);
  if (Grab_grabber->character != -1)
    Grab_grabber->character_model = APICharacterLoaded(Grab_grabber->character);
  else
    Grab_grabber->character_model = 0;
  if (Grab_grabber->character_model != 0) {
    NuSpecialSetVisibility(&Grab_grabber->special, 0);
  } else {
    NuSpecialSetVisibility(&Grab_grabber->special, 1);
    Grab_grabber->character = -1;
  }
  Grab_grabber->matrix = *NuSpecialGetDrawMtx(&Grab_grabber->special);
  NuMemCpy(&Grab_grabber->initial_position, &Grab_grabber->matrix.m30,
           sizeof(NUVEC));
  NuSpecialFind(world->scn140, &Grab_grabber->shadow_special, "grabber_shadow",
                1);
  ((GRABBER_s *)world->grabber_sys)->platform_id = -1;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_grabber_unk(f32 *v, f32 a, i32 i) {
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_grabber_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_00600910(f32 *v, i32 i) {
  NuMtxRotateXInline(v + 16, i);
}

struct GRVVec {
  f32 x, y, z;
};
struct GRVVicModel {
  char pad0[0xc];
  void **anims;
};
struct GRVVictim {
  char pad0[0x50];
  GRVVicModel *vmodel; // 0x50
  char pad54[0x5c - 0x54];
  f32 x, y, z;
  nuvec_s velocity; // 0x68
  char pad74[0x8c - 0x74];
  GRVVec start_pos; // 0x8c
  char pad98[0x1e0 - 0x98];
  f32 half_h;
  char pad1e4[0x1fc - 0x1e4];
  u32 flags_1fc; // 0x1fc
  char pad200[0x246 - 0x200];
  u16 angle;
  char pad248[0x24d - 0x248];
  u8 ground_flags; // 0x24d
  char pad24e[0x257 - 0x24e];
  u8 dead; // 0x257
  char pad258[0x94c - 0x258];
  GRVVec ext;
  char pad958[0x98c - 0x958];
  f32 ctx_timer;
  char pad990[0x998 - 0x990];
  f32 ctx_duration;
  char pad99c[0x9d0 - 0x99c];
  i16 ctx_anim;
  char pad9d2[0x9d9 - 0x9d2];
  u8 ctx_phase;
  char pad9da;
  u8 b9db;
  char pad9dc[0x1410 - 0x9dc];
  u32 flags_1410;
  char pad1414[0x1608 - 0x1414];
  GRVVec ai_pos;
};

struct GameObject_s;
void Player_ClearContext(GameObject_s *object, i32 mode);
void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 a);
void Hint_SetComplete(i32 id);
extern i16 LEGOACT_FALL;
// GLOBAL: LEGOBATMAN 0x0096054c
extern u8 g_unk0096054c;
// GLOBAL: LEGOBATMAN 0x00961a4c
extern i16 g_unk00961a4c;
// GLOBAL: LEGOBATMAN 0x00960dd8
extern i32 g_unk00960dd8;

// FUNCTION: LEGOBATMAN 0x006013b0
static void Grabber_GrabVictim(GRVVictim *victim) {
  Player_ClearContext((GameObject_s *)victim, 0);
  victim->b9db = g_unk0096054c;
  victim->ctx_anim = g_unk00961a4c;
  if (victim->vmodel->anims[victim->ctx_anim] == 0)
    victim->ctx_anim = LEGOACT_FALL;
  NewRumbleAllPlayers(0.0f, 0.1f, 0, 0);
  victim->ctx_timer = 0.0f;
  victim->ctx_duration = 0.75f;
  victim->ext = victim->start_pos;
  victim->ctx_phase = 0;
  Hint_SetComplete(g_unk00960dd8);
}

struct Unk00601460Mtx {
  u32 m[16];
};
struct Unk00601460Sub {
  char pad0[0x14];
  i32 f14;
};
struct Unk00601460 {
  char pad0[0x40];
  Unk00601460Mtx mtx;
  char pad1[0x5b0 - 0x80];
  Unk00601460Sub *sub5b0;
  char pad2[0x694 - 0x5b4];
  u8 flags694;
};

struct GrabberTerrainView {
  char pad0[0x660];
  f32 f660;
  char pad664[4];
  f32 f668;
  char pad66c[0x678 - 0x66c];
  u16 a678;
  u16 a67a;
  char pad67c[0x694 - 0x67c];
  u32 flags694;
};
struct ClimbTypeEnt {
  u32 flags;
  char pad4[0x18];
};
extern ClimbTypeEnt ClimbTypes[];
extern f32 g_unk009ca98c;
extern f32 ShadNorm[];
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
extern "C" i32 ShadowInfo(void);
extern "C" void NewTerrPlatformsOff(void);
void FindAnglesZX(void *normal, u16 *x_rotation, u16 *z_rotation);

// FUNCTION: LEGOBATMAN 0x006012c0
static i32 Grabber_Terrain(GrabberTerrainView *g, nuvec_s *pos, i32 off) {
  f32 p[3];
  p[0] = pos->x;
  p[1] = pos->y + 0.25;
  p[2] = pos->z;
  if (off != 0)
    NewTerrPlatformsOff();
  f32 h = GameShadow(0, (nuvec_s *)p, g_unk009ca98c, -1);
  if (h != 2000000.0) {
    u32 idx = ShadowInfo();
    if (idx <= 0x1f) {
      ClimbTypeEnt *c = &ClimbTypes[idx];
      if ((c->flags & 0x200) || (g->flags694 & 0x200)) {
        g->f660 = h;
        FindAnglesZX(ShadNorm, &g->a678, &g->a67a);
        if (c->flags & 2) {
          g->f668 = h;
        } else {
          g->f668 = 2000000.0f;
        }
        return 1;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00601460
void *FUN_00601460(Unk00601460 *p, Unk00601460Mtx *out) {
  if (p->sub5b0 != 0 && (p->flags694 & 1) && p->sub5b0->f14 != 0) {
    if (out != 0) {
      *out = p->mtx;
    }
    return (char *)p + 0x70;
  }
  if (out != 0) {
    *out = *(Unk00601460Mtx *)&numtx_identity;
  }
  return (char *)p + 0x58c;
}

// GLOBAL: LEGOBATMAN 0x00852224
extern f32 g_unk00852224;

struct Unk601a40Sub {
  char pad0[0x24];
  struct Unk601a40Sub2 *sub24;
};
struct Unk601a40Sub2 {
  char pad0[0x148];
  u32 flags148;
};
struct Unk601a40Obj {
  char pad0[0x54];
  Unk601a40Sub *sub54;
  char pad58[0x1fc - 0x58];
  u32 flags1fc;
  char pad200[0xc08 - 0x200];
  f32 xc08, yc08, zc08; // 0xc08
  char padc14[0x1648 - 0xc14];
};
extern Unk601a40Obj *g_unk009ca220;
extern Unk601a40Obj *g_unk00ab364c;
extern i32 g_unk00ab3648;

void GizmoActivate(void *gizmo_sys, void *gizmo, i32 active, i32 b);
i32 GizmoBlowupBlowup(void *blowup, i32 effects, i32 hit_type, i32 a, void *b,
                      i32 c);
void GizmoBlowup_SetVisibility(void *blowup, i32 visible);
extern i32 blowup_gizmotype_id;
extern const char g_unk0086b268[];

struct Unk6014c0Mtx {
  f32 m[16];
};
struct Unk6014c0Blow {
  Unk6014c0Mtx mtx;
  char pad40[0x60];
  u32 flags;
  char pad04[0xb0 - 0xa4];
  char *pb0;
};
struct Unk6014c0Part {
  Unk6014c0Mtx mtx;
  char pad40[0xa4 - 0x40];
  f32 x, y, z;
  char pad0b0[0x21a - 0xb0];
  u8 flags21a;
  char pad21b[5];
  Unk6014c0Blow *blowup;
};
struct Unk6014c0Gizmo {
  Unk6014c0Blow *blowup;
};
struct Unk6014c0Grab {
  char pad0[0x694];
  u32 flags;
};
struct Unk6014c0World {
  char pad0[0x2b0c];
  void *gizmo_sys;
  char pad2b10[0x4800 - 0x2b10];
  Unk6014c0Grab *grabber;
};

// FUNCTION: LEGOBATMAN 0x006014c0
void PartStop_Grabber(Unk6014c0Part *part) {
  Unk6014c0World *world = (Unk6014c0World *)WorldInfo_CurrentlyActive();
  Unk6014c0Blow *blowup = part->blowup;
  if (blowup != 0) {
    u32 f = part->flags21a & 1;
    Unk6014c0Mtx mtx = part->mtx;
    if (f) {
      char name[32] = "";
      NuStrCpy(name, blowup->pb0 + 0xdc);
      NuStrCat(name, "_swap1");
      Unk6014c0Gizmo *gizmo = (Unk6014c0Gizmo *)GizmoFindByName(
          (GIZMOSYS_s *)world->gizmo_sys, blowup_gizmotype_id, name);
      if (gizmo != 0) {
        Unk6014c0Blow *nb = gizmo->blowup;
        GizmoActivate(world->gizmo_sys, gizmo, 1, 0);
        GizmoBlowupBlowup(blowup, 0, -1, -1, 0, 1);
        GizmoBlowup_SetVisibility(blowup, 0);
        mtx.m[12] = part->x;
        mtx.m[13] = part->y;
        mtx.m[14] = part->z;
        blowup = nb;
      }
    }
    blowup->mtx = mtx;
    blowup->flags |= 0x10000;
    u32 g = world->grabber->flags;
    if (!(g & 0x40) && !(g & 0x100)) {
      blowup->flags |= 0x800000;
    }
    GizmoBlowup_SetVisibility(blowup, 1);
  }
}

struct GrabberBlowupType {
  u8 pad0[0xa4];
  i16 particle_types[7]; // 0xa4
};
struct GrabberCarriedBlowup {
  u8 pad0[0xb0];
  GrabberBlowupType *type; // 0xb0
};
struct GrabberPart {
  u8 pad0[0x30];
  nuvec_s position; // 0x30
  u8 pad3c[0x220 - 0x3c];
  GrabberCarriedBlowup *carried_blowup; // 0x220
};

struct GAMECAMERA_s;
struct APIDEBRISSYS_s;
struct GameObject_s;
struct EXPLOSION;
extern GAMECAMERA_s *GameCam;
void PlaySfx(char *name, nuvec_s *pos);
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis,
                    nuvec_s *source);
i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count);
EXPLOSION *AddExplosion(nuvec_s *position, float radius, float strength,
                        GameObject_s *object, i32 effect, i32 flags, i32 b);
void GameCam_NewShake(GAMECAMERA_s *camera, float amount, float duration,
                      float speed);
void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 a);
extern WORLDINFO_s *g_unk00960894;

// FUNCTION: LEGOBATMAN 0x00601630
void PartKill_Grabber(PART_s *part_in, i32 unused) {
  GrabberPart *part = (GrabberPart *)part_in;
  GrabberCarriedBlowup *blowup = part->carried_blowup;
  nuvec_s *position = &part->position;
  i32 i;
  PlaySfx("Explode2", position);
  GameCam_Judder(GameCam, 0.5f, 0, position);
  for (i = 4; i < 7; ++i) {
    if (blowup->type->particle_types[i] != -1) {
      AddGameDebris((APIDEBRISSYS_s *)g_unk00960894->p138,
                    blowup->type->particle_types[i], position);
    }
  }
  for (i = 0; i < 2; ++i) {
    if (blowup->type->particle_types[i] != -1) {
      AddFiniteShotPART(blowup->type->particle_types[i], position, 1);
    }
  }
  AddExplosion(position, 0.6f, 0.3f, 0, -1, 0x27, -1);
  GameCam_NewShake(GameCam, 0.5f, 0.5f, 1.0f);
  NewRumbleAllPlayers(0.7f, 0.0f, 0, 0);
}

struct Unk601750Hit {
  char pad0[0x10];
  f32 x10;
  f32 y14;
  f32 z18;
  char pad1c[0x40 - 0x1c];
  f32 f40;
};
struct Unk601750Obj {
  char pad0[0x30];
  nuvec_s pos;
  char pad3c[0x80 - 0x3c];
  nuvec_s vel;
  char pad8c[0xe8 - 0x8c];
  f32 fe8;
  char padec[0x220 - 0xec];
  char *p220;
};
extern f32 g_unk008510bc;
extern f32 g_unk0085d328;
extern f32 g_unk00962c44;
static f32 g_unk00962db0 = 0.5f;
void PushAway(nuvec_s *pos, f32 a, i32 b, i32 c, i32 d, i32 e, i32 f, f32 g,
              i32 h);
Unk601750Hit *Plug_FindNearest(void *list, nuvec_s *pos, f32 *out_dist,
                               i32 filter, u32 mask, void *only);
extern "C++" void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// FUNCTION: LEGOBATMAN 0x00601750
void PartMove_Grabber(Unk601750Obj *obj, f32 dt) {
  char *info = obj->p220;
  nuvec_s *pos = &obj->pos;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  nuvec_s probe = *pos;
  f32 dist;
  nuvec_s tmp;
  double temp;
  f32 temp3;
  temp3 = probe.y;
  temp = temp3 - (f64)0.4f;
  probe.y = temp;
  PushAway(&probe, g_unk008510bc, 0, 0, 0, 0, 0, g_unk0085d328, 1);
  f32 ground = GameShadow(0, pos, 1.0f, 0);
  nuvec_s probe2 = *pos;
  probe2.y = ground;
  Unk601750Hit *hit = Plug_FindNearest(world->plug_sys, &probe2, &dist, 1,
                                       *(u16 *)(info + 0xaa), 0);
  if (hit != 0) {
    if (dist < hit->f40 * hit->f40 * g_unk00962c44) {
      obj->vel.x += (hit->x10 - pos->x) * g_unk00962db0 * dt;
      obj->vel.z += dt * ((hit->z18 - pos->z) * g_unk00962db0);
      NuVecAdd(&tmp, &obj->vel, pos);
    }
  }
  pos->x += obj->vel.x * dt;
  obj->pos.y += dt * obj->vel.y;
  obj->vel.y += obj->fe8 * dt;
  obj->pos.z += obj->vel.z * dt;
}

// FUNCTION: LEGOBATMAN 0x00601a40
Unk601a40Obj *Grabber_FindControllerObj(void) {
  Unk601a40Obj *o;
  i32 i;
  if (g_unk009ca220 != 0) {
    if ((g_unk009ca220->flags1fc & 1) && (g_unk009ca220->flags1fc & 0x1000)) {
      return g_unk009ca220;
    }
    g_unk009ca220 = 0;
  }
  o = g_unk00ab364c;
  for (i = 0; i < g_unk00ab3648; i++, o++) {
    if ((o->flags1fc & 1) && (o->flags1fc & 0x1000) &&
        (o->sub54->sub24->flags148 & 0x8000000)) {
      g_unk009ca220 = o;
      return o;
    }
  }
  return 0;
}

#ifndef NULL
#define NULL 0
#endif
struct GRVAnimSet {
  char pad0[0xa];
  u8 playing : 1; // 0xa
  char padb[0x18 - 0xb];
  i32 state; // 0x18
};
struct GRVObstacle {
  char pad0[0x34];
  GRVAnimSet *anim_set; // 0x34
  char pad38[0xc8 - 0x38];
  u32 : 1; // 0xc8
  u32 visible : 1;
};
struct GRVGizmo {
  GRVObstacle *obstacle;
};
struct GRVHierarchy {
  char pad0[0x19c];
  i32 shadow_groups;         // 0x19c
  u8 suppress_shadow_points; // 0x1a0
};
struct GRVModel {
  i16 id;                  // 0x0
  GRVHierarchy *hierarchy; // 0x4
  char pad8[0xc - 8];
  void **anims; // 0xc
  char pad10[0x14 - 0x10];
  void *poi; // 0x14
};
struct GRVBlowupType {
  char pad0[0x30];
  nuhspecial_s animated_special; // 0x30
};
struct GRVBlowup {
  numtx_s matrix; // 0x0
  char pad40[0x58 - 0x40];
  nuvec_s mid_position; // 0x58
  char pad64[0xb0 - 0x64];
  GRVBlowupType *type; // 0xb0
};
struct GRVLights {
  f32 data[0x2ec / 4];
};
struct GRVCData {
  u8 pad0[0x48];
};
struct GRVGCData {
  i32 make_layer_list; // 0x0
  u8 pad4[0x240 - 4];
};
struct GRVLevelProg {
  char pad0[0x2810];
  f32 x;
  f32 y;
  f32 z;
  u8 b281c;
  u8 b281d;
};
struct GRVLevelEnt {
  char pad0[0x2800];
  u32 flags;
  char padend[0x2e90 - 0x2804];
};
struct GRVV3 {
  u32 a, b, c;
};
struct GRVObj {
  char pad0[0xd8];
  i8 b;
};
struct GRVWorldPtr {
  char pad0[0x12c];
  GRVObj *obj;
};
struct GRVDebrisEffect {
  i32 id;
  char pad4[0x14 - 4];
};
struct GRVDebris {
  char pad0[8];
  GRVDebrisEffect *effects; // 0x8
};
struct GRD;
struct GRV {
  numtx_s matrix;
  numtx_s grab_matrix; // 0x40, translation is mpos
  char pad80[0x540 - 0x80];
  numtx_s carried_matrix; // 0x540
  f32 ix, iy, iz;
  f32 gx, gy, gz;
  f32 vx, vy, vz;
  f32 tx, ty, tz;
  GRVModel *model;
  union {
    char anim[0x5fc - 0x5b4]; // 0x5b4
    struct {
      char pad5b4[0x5ea - 0x5b4];
      i16 animation_index;     // 0x5ea
      i16 previous_animation;  // 0x5ec
      i16 requested_animation; // 0x5ee
    };
  };
  nuhspecial_s special;                  // 0x5fc
  nuhspecial_s shadow_special;           // 0x608
  char grab_sound_effect[0x634 - 0x614]; // 0x614
  GRVVictim *victim;
  GRVObstacle *act;
  GRVObstacle *dir[4];
  GRVBlowup *blowup;
  f32 scale;                 // 0x650
  f32 speed;                 // 0x654
  f32 radius;                // 0x658
  f32 stuck_timer;           // 0x65c
  f32 floor_h;               // 0x660
  f32 carried_height_offset; // 0x664
  f32 shadow_h;              // 0x668
  f32 animation_timer;       // 0x66c
  f32 timer;
  i32 grab_effect;    // 0x674
  u16 shadow_z_angle; // 0x678
  u16 shadow_x_angle; // 0x67a
  char pad67c[0x67e - 0x67c];
  i16 plat;
  char pad680[0x688 - 0x680];
  u16 yaw;        // 0x688
  u16 target_yaw; // 0x68a
  u16 start_ang;  // 0x68c
  u8 state;
  u8 move;     // 0x68f, 1 = zy, 2 = x
  u8 invert_x; // 0x690
  char pad691;
  u8 b692;
  u8 b693;
  union {
    u32 flags; // 0x694
    struct {
      u32 : 1;
      u32 lifted : 1;  // 0x2
      u32 latched : 1; // 0x4
      u32 held : 1;    // 0x8
      u32 rotate : 1;  // 0x10
      u32 : 1;
      u32 bit6 : 1; // 0x40
      u32 : 1;
      u32 bit8 : 1;   // 0x100
      u32 driven : 1; // 0x200
      u32 : 1;
      u32 magnet : 1; // 0x800
      u32 bit12 : 1;  // 0x1000
    } bits;
  };
  i16 sfx[7]; // 0x698: idle, move, down, grab, drop, up, magnetattach
};
struct GRVWorld {
  char pad0[0x12c];
  GRVObj *obj;
  char pad130[4];
  GRVLevelProg *level_progress;
  GRVDebris *debris; // 0x138
  char pad13c[0x2964 - 0x13c];
  void *terrain;
  char pad2968[0x2b0c - 0x2968];
  GIZMOSYS_s *gizmo_sys;
  char pad2b10[0x4800 - 0x2b10];
  GRV *grabber;
};
extern i32 obstacle_gizmotype_id;
extern GRVWorldPtr *WORLD;
extern GRVLevelEnt *LevelProgressData;
void ResetAnimPacket(void *packet, i32 animation);
i32 NuSpecialGetInstanceix(nuhspecial_s *handle);
extern "C" i32 FindPlatInst(i32 instance);

void PlaySfxById(i32 sfx_id, nuvec_s *position);

static __forceinline GRVVec *Grabber_GetGrabPos(GRV *g) {
  if (g->model != NULL && (g->flags & 1) != 0 && g->model->poi != NULL) {
    return (GRVVec *)&g->grab_matrix.m30;
  }
  return (GRVVec *)&g->gx;
}

void rtlResetEx(char *o, i32 flag);
void FUN_0058c440(char *obj);
void rtlApplySetScale(void *a, void *b, void *c, i32 d, i32 e, f32 f, i32 g);
void EnableShadowMapRendering(i32 enable);
void ResetShadowMapRendering(void);
i32 FUN_0059b990(void *model, void *character_data, void *animation,
                 void *matrix, void *secondary, void *reflection, void *unused,
                 void *auxiliary, void *object, u32 flags, void *joints,
                 i32 joint_count, i32 paused, f32 frametime, void *output,
                 void *callback, void *debris);
i32 MatrixReflectionVU0_AXISY(numtx_s *matrix, f32 plane, f32 override_plane,
                              numtx_s *result);
i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane,
                     numtx_s *result);
int NuSpecialGetVisibilityFn(nuhspecial_s *sp);
int NuSpecialExistsFn(nuhspecial_s *sp);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
void FUN_007328a0(f32 *p, f32 r, i32 a, u16 b, u16 c, u16 d);
// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *g_unk00960894;
// GLOBAL: LEGOBATMAN 0x0095ea64
extern i32 g_unk0095ea64;
// GLOBAL: LEGOBATMAN 0x00acb81c
extern GRVCData *CDataList;
// GLOBAL: LEGOBATMAN 0x00acb82c
extern GRVGCData *g_unk00acb82c;
// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 Paused;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

// from saga-pc legogame/grabber.cpp
// FUNCTION: LEGOBATMAN 0x00601ae0
void Grabber_Draw(WORLDINFO_s *world) {
  GRV *g = (GRV *)world->grabber_sys;
  nuvec_s *grab_position = 0;
  numtx_s matrix;
  numtx_s reflection;
  nuvec_s position;
  GRVLights lights;
  numtx_s joints[64];

  if (g == 0 || g->b693 == 0) {
    return;
  }
  if (g->model != 0) {
    grab_position = (nuvec_s *)Grabber_GetGrabPos(g);
    rtlResetEx((char *)&lights, 1);
    rtlApplySetScale(g_unk00960894->rtl_set, &lights, grab_position, 0, -1,
                     1.0f, 0);
    FUN_0058c440((char *)&lights);
  } else if (!NuSpecialGetVisibilityFn(&g->special)) {
    return;
  }
  matrix = *NuSpecialGetDrawMtx(&g->special);
  if (g->floor_h != 2000000.0f) {
    if ((g->flags & 0x20) &&
        (g->model == 0 || g->model->hierarchy->shadow_groups == 0)) {
      Unk601a40Obj *grabbed;
      if ((g->flags & 0x200) && (grabbed = Grabber_FindControllerObj()) != 0) {
        position.x = grabbed->xc08;
        position.y = g->floor_h + 0.005f;
        position.z = grabbed->zc08;
      } else {
        position.x = g->gx;
        position.y = g->floor_h + 0.005f;
        position.z = g->gz;
      }
      if (NuSpecialExistsFn(&g->shadow_special)) {
        NuMtxSetRotationZInline(&reflection.m00, g->shadow_x_angle);
        NuMtxRotateXInline(&reflection.m00, g->shadow_z_angle);
        NuMtxTranslate(&reflection, &position);
        NuSpecialDrawAt(&g->shadow_special, &reflection);
      } else {
        FUN_007328a0(&position.x, g->radius, 0x80, g->shadow_z_angle, 0,
                     g->shadow_x_angle);
      }
    }
    if (g->shadow_h != 2000000.0f) {
      MatrixReflectionVU0_AXISY(&matrix, g->shadow_h,
                                g_unk00960894->current_level->reflect_y,
                                &reflection);
    }
  }
  if (g->model != 0) {
    g->flags &= ~1;
    g_unk0095ea64 = g_unk00acb82c[g->model->id].make_layer_list;
    if (g->flags & 0x20) {
      g->model->hierarchy->suppress_shadow_points = 0;
      EnableShadowMapRendering(0);
    } else {
      g->model->hierarchy->suppress_shadow_points = 1;
      ResetShadowMapRendering();
    }
    Unk601a40Obj *grabbed;
    if ((g->flags & 0x200) && (grabbed = Grabber_FindControllerObj()) != 0) {
      matrix.m30 = grabbed->xc08;
      matrix.m31 = grabbed->yc08;
      matrix.m32 = grabbed->zc08;
    }
    if (FUN_0059b990(g->model, &CDataList[g->model->id], g->anim, &matrix, 0,
                     g->shadow_h != 2000000.0f ? &reflection : 0, 0,
                     &g->grab_matrix, 0, 0xffff, 0, 0, Paused, FRAMETIME,
                     joints, 0, g_unk00960894->p138)) {
      g->flags |= 1;
    }
    if (g->flags & 0x20) {
      ResetShadowMapRendering();
    }
    g->model->hierarchy->suppress_shadow_points = 0;
  } else if (g->shadow_h != 2000000.0f) {
    NuSpecialDrawAt(&g->special, &reflection);
  }
  if (g->blowup != 0 && grab_position != 0) {
    matrix = g->carried_matrix;
    *(nuvec_s *)&matrix.m30 = *grab_position;
    matrix.m31 += g->carried_height_offset;
    NuSpecialDrawAt(&((GRVBlowup *)g->blowup)->type->animated_special, &matrix);
    if (g->shadow_h != 2000000.0f &&
        MatrixReflection(&matrix, 2, g->shadow_h,
                         g_unk00960894->current_level->reflect_y,
                         &reflection)) {
      NuSpecialDrawAt(&((GRVBlowup *)g->blowup)->type->animated_special,
                      &reflection);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00601f70
void Unk00601f70(char *a, char *b) {
  if (a && b) {
    char *p = *(char **)(a + 0x4800);
    if (p) {
      *(f32 *)(b + 0x2810) = *(f32 *)(p + 0x58c);
      *(f32 *)(b + 0x2814) = *(f32 *)(p + 0x584);
      *(f32 *)(b + 0x2818) = *(f32 *)(p + 0x594);
      *(u8 *)(b + 0x281c) = *(u8 *)(p + 0x692);
      *(u8 *)(b + 0x281d) = *(u8 *)(p + 0x693);
    } else {
      *(f32 *)(b + 0x2814) = g_unk00852224;
    }
  }
}

// STUB: LEGOBATMAN 0x00601fe0
static void Grabber_SetVictimPos(GRV *g) {
  GRVVictim *victim;
  GRVVec position;
  GRVVec start;
  f32 fraction;

  victim = g->victim;
  if (victim == NULL) {
    return;
  }
  position = *Grabber_GetGrabPos(g);
  if ((g->flags & 0x800) != 0) {
    fraction = victim->ctx_timer / victim->ctx_duration;
    start = victim->ext;
    if (fraction > 1.0f) {
      fraction = 1.0f;
    }
    g->victim->x = start.x + (position.x - start.x) * fraction;
    g->victim->y = start.y + (position.y - start.y) * fraction;
    g->victim->z = start.z + (position.z - start.z) * fraction;
    victim = g->victim;
    victim->x -= NuSinApprox(victim->angle) * victim->half_h * fraction;
    victim = g->victim;
    victim->z -=
        NuSinApprox(victim->angle + 0x4000) * victim->half_h * fraction;
    if (g->victim->ctx_phase == 0 && fraction == 1.0f) {
      PlaySfxById(g->sfx[6], (nuvec_s *)&position);
      g->victim->ctx_phase = 1;
    }
  } else if (victim->ctx_anim == LEGOACT_FALL) {
    victim->x = position.x - NuSinApprox(victim->angle) * victim->half_h;
    g->victim->y = position.y;
    victim = g->victim;
    victim->z =
        position.z - NuSinApprox(victim->angle + 0x4000) * victim->half_h;
  } else {
    *(GRVVec *)&victim->x = position;
  }
  g->victim->flags_1410 &= ~0x20000000;
  g->victim->ai_pos = *(GRVVec *)&g->victim->x;
}

#define GRV_PAD(slot, name)                                                    \
  gizmo = GizmoFindByName(world->gizmo_sys, obstacle_gizmotype_id, name);      \
  if (gizmo != NULL) {                                                         \
    grabber->slot = ((GRVGizmo *)gizmo)->obstacle;                             \
    if (grabber->slot != NULL && grabber->slot->anim_set == NULL) {            \
      grabber->slot = NULL;                                                    \
    }                                                                          \
  } else {                                                                     \
    grabber->slot = NULL;                                                      \
  }

// FUNCTION: LEGOBATMAN 0x00602270
void Grabber_Reset(GRVWorld *world) {
  GRV *grabber;
  GIZMO_s *gizmo;

  grabber = world->grabber;
  if (grabber == NULL) {
    return;
  }
  GRV_PAD(act, "pad_drop")
  GRV_PAD(dir[0], "pad_n")
  GRV_PAD(dir[1], "pad_s")
  GRV_PAD(dir[2], "pad_e")
  GRV_PAD(dir[3], "pad_w")
  grabber->gy = grabber->iy;
  if (world->level_progress != NULL && world->level_progress->y != 2000000.0f) {
    grabber->gx = world->level_progress->x;
    grabber->gz = world->level_progress->z;
  } else {
    grabber->gx = grabber->ix;
    grabber->gz = grabber->iz;
  }
  grabber->shadow_h = grabber->floor_h = 2000000.0f;
  ResetAnimPacket(&grabber->anim, -1);
  grabber->state = 0;
  if (grabber->victim != NULL) {
    Grabber_SetVictimPos(grabber);
    grabber->victim->b9db = 0xff;
  }
  grabber->victim = NULL;
  grabber->blowup = NULL;
  Grabber_Terrain((GrabberTerrainView *)grabber, (nuvec_s *)&grabber->gx, 1);
  grabber->flags &= 0xfffffffa;
  grabber->timer = grabber->tx = grabber->ty = grabber->tz = 0.0f;
  grabber->target_yaw = 0;
  grabber->yaw = 0;

  *(GRVV3 *)&grabber->vx = *(GRVV3 *)&grabber->tx;
  if (LevelProgressData[WORLD->obj->b].flags & 2) {
    grabber->b692 = ((GRVLevelProg *)&LevelProgressData[WORLD->obj->b])->b281c;
    grabber->b693 = ((GRVLevelProg *)&LevelProgressData[WORLD->obj->b])->b281d;
  }
  if (world->terrain != NULL) {
    grabber->plat =
        (i16)FindPlatInst(NuSpecialGetInstanceix(&grabber->special));
  }
}

struct GRDMtx {
  f32 m0;
  f32 m1;
  f32 m2;
  f32 m3;
  f32 m4;
  f32 m5;
  f32 m6;
  f32 m7;
  f32 m8;
  f32 m9;
  f32 m10;
  f32 m11;
  f32 m12;
  f32 m13;
  f32 m14;
  f32 m15;
};
void PlaySfx(char *name, nuvec_s *pos);
struct GRDVictim {
  char pad0[0x68];
  f32 vx, vy, vz;
  char pad74[0x9d9 - 0x74];
  u8 b9d9;
  char pad9da[1];
  u8 b9db;
};
struct GRDBlowupType {
  char pad0[0xb0];
  char *special;
};
struct GRDCarried {
  char pad0[0x14];
  u32 f14;
};
struct GRD {
  char pad0[0x58c];
  f32 gx, gy, gz;
  char pad598[0x5b0 - 0x598];
  GRDCarried *carried;
  char pad5b4[0x634 - 0x5b4];
  GRDVictim *victim;
  char pad638[0x64c - 0x638];
  GRDBlowupType *blowup;
  char pad650[0x694 - 0x650];
  u32 flags;
};
struct GRDPart {
  char pad0[0x220];
  void *blowup;
};
struct GRDAddPart {
  GRDMtx *matrix;
  u32 pad4;
  nuvec_s *velocity;
  u32 padc;
  u32 pad10;
  f32 start_radius;
  f32 end_radius;
  f32 gravity;
  u32 pad20;
  void *special;
  u32 pad28;
  u32 flags;
  u32 pad30;
  void *fn34;
  u32 pad38;
  void *fn3c;
  u32 pad40;
  void *fn44;
  u32 pad48;
  u32 pad4c;
  void *fn50;
  u32 pad_54;
  u32 pad_58;
  u32 pad_5c;
  u32 pad_60;
  u32 pad_64;
  u32 pad_68;
  u32 pad_6c;
  u32 pad_70;
  u32 pad_74;
  u32 pad_78;
  u32 pad_7c;
  u32 pad_80;
  u32 pad_84;
  u32 pad_88;
  u32 pad_8c;
  u32 pad_90;
  u32 pad_94;
  u32 pad_98;
  f32 time_step;
  u32 pad_a0;
  u32 pad_a4;
  u32 pad_a8;
  u32 pad_ac;
  u32 pad_b0;
  f32 fade_time;
  u32 pad_b8;
  u32 pad_bc;
  u32 pad_c0;
  u32 pad_c4;
  u32 pad_c8;
  u32 pad_cc;
  u32 pad_d0;
  u8 bd4;
  u8 padd5;
  u8 padd6;
  u8 padd7;
};
extern GRDAddPart Default_ADDPART;
extern f32 FRAMETIME;
void FUN_006014c0(void);
void FUN_00601630(void);
void FUN_006018d0(void);
GRDPart *AddPart(GRDAddPart *params);
void NuSpecialGetRadius(void *sp, nuvec_s *center, f32 *radius);

// FUNCTION: LEGOBATMAN 0x00602540
void Grabber_Drop(GRD *grabber, nuvec_s *previous) {
  nuvec_s centre;
  GRDAddPart params;
  GRDMtx matrix;
  nuvec_s velocity;
  GRDPart *part;
  nuvec_s *pos;

  grabber->flags |= 2;
  if (grabber->victim != NULL) {
    if ((grabber->flags & 0x800) && grabber->victim->b9d9 != 0) {
      PlaySfx("imp_C3PO_magnet_drop",
              (grabber->carried != NULL && (grabber->flags & 1) &&
               grabber->carried->f14 != 0)
                  ? (nuvec_s *)((char *)grabber + 0x70)
                  : (nuvec_s *)&grabber->gx);
    }
    Grabber_SetVictimPos((GRV *)grabber);
    grabber->victim->vx = (grabber->gx - previous->x) / FRAMETIME * 0.5;
    if (grabber->flags & 0x800) {
      grabber->victim->vy = -1.0f;
    }
    grabber->victim->vz = (grabber->gz - previous->z) / FRAMETIME * 0.5;
    grabber->victim->b9db = 0xff;
    grabber->victim = NULL;
  } else if (grabber->blowup != NULL) {
    params = Default_ADDPART;
    matrix = *(GRDMtx *)((char *)grabber + 0x540);
    pos = (grabber->carried != NULL && (grabber->flags & 1) &&
           grabber->carried->f14 != 0)
              ? (nuvec_s *)((char *)grabber + 0x70)
              : (nuvec_s *)&grabber->gx;
    *(nuvec_s *)&matrix.m12 = *pos;
    matrix.m13 += *(f32 *)((char *)grabber + 0x664);
    params.matrix = &matrix;
    velocity.x = (grabber->gx - previous->x) / FRAMETIME * 0.5;
    velocity.y = -0.1f;
    velocity.z = (grabber->gz - previous->z) / FRAMETIME * 0.5;
    params.velocity = &velocity;
    NuSpecialGetRadius(grabber->blowup->special + 0x30, &centre,
                       &params.start_radius);
    params.end_radius = params.start_radius;
    params.gravity = -6.0f;
    params.special = grabber->blowup->special + 0x30;
    if (grabber->flags & 0x400) {
      params.bd4 |= 1;
    }
    if (grabber->flags & 0x40) {
      params.flags = 0x291;
      params.fade_time = 10.0f;
      params.fn50 = (void *)FUN_006014c0;
    } else {
      params.flags = 0x311;
      if (grabber->flags & 0x100) {
        params.fade_time = 10.0f;
        params.fn50 = (void *)FUN_006014c0;
      } else {
        params.fade_time = 3.0f;
        params.fn44 = (void *)FUN_00601630;
      }
    }
    if ((grabber->flags & 0x80)) {
      params.fn34 = (void *)PartMove_Grabber;
      params.fn3c = (void *)FUN_006018d0;
    }
    params.time_step = FRAMETIME;
    part = AddPart(&params);
    if (part != NULL) {
      part->blowup = grabber->blowup;
      if (grabber->flags & 0x40) {
        *(f32 *)((char *)part + 0xec) = 0.35f;
      }
    }
    grabber->blowup = NULL;
  }
}

struct GRVPad {
  char pad0[4];
  u32 buttons_held;    // 0x4
  u32 buttons_pressed; // 0x8
  char padc[0x28 - 0xc];
  f32 input_magnitude; // 0x28
  f32 input_x;         // 0x2c
  f32 input_z;         // 0x30
};
struct GRVPickup {
  char pad0[0x18];
  u16 flags; // 0x18
};
struct GRVPickupType {
  char pad0[0x28];
  void (*collect)(GRVWorld *world, GRVPickup *pickup, i32 a,
                  GameObject_s *object, i32 b); // 0x28
  char pad2c[0x3c - 0x2c];
};
struct GRVPickupSys {
  GRVPickupType *types; // 0x0
  char pad4[0xb - 4];
  i8 type;           // 0xb
  i8 alternate_type; // 0xc
};
struct GRVAntinode {
  nuvec_s position; // 0x0
  f32 radius;       // 0xc
  f32 min_y;        // 0x10
  char pad14[0x50 - 0x14];
  i64 object_mask; // 0x50
};

struct ANIMPACKET_s;
struct CHARACTERMODEL_s;
i32 NuAtan2D(f32 dx, f32 dy);
u16 SeekRot(u16 current, u16 target, f32 rate);
f32 SeekValF(f32 current, f32 target, f32 rate);
u16 GamePad_InputAngle(GameObject_s *object, struct GAMEPAD_s *pad);
i32 Techno_FindOperator(void *target, Unk_GameObject112c **pad,
                        GameObject_s **operator_object);
i32 Cheat_PowerUpActive(i32 index);
int qrand(void);
void ConstantRumble(GameObject_s *object, float strength, float phase);
void NuMtxPreScale(numtx_s *m, nuvec_s *s);
void NuMtxPreRotateY(numtx_s *m, i32 a);
void NuSpecialSetDrawMtx(void *special, void *matrix);
void NuSpecialUpdate(nuhspecial_s *special);
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                 f32 end_frame, i32 subtract_blend_out);
void UpdateAnimPacket(void *model, ANIMPACKET_s *packet, f32 frame_step,
                      f32 movement_speed, f32 blend_step,
                      f32 backwards_multiplier);
GRVPickupSys *GetGizmoPickupSys();
GRVPickup *GizmoPickup_InBox(void *area, i32 player, f32 *centre, f32 *half);
i32 FUN_00601ac0(GameObject_s *object);
GameObject_s *FindNearestGameObject(nuvec_s *position, GameObject_s *exclude,
                                    u32 required_flags, f32 radius,
                                    f32 extra_radius, i32 animation,
                                    i32 character_id, i32 player_index,
                                    f32 *distance_squared, i32 horizontal_only,
                                    i32 (*filter)(GameObject_s *));
GRVBlowup *FUN_005de890(GRVWorld *world, nuvec_s *position, f32 range,
                        i32 require);
i32 GameAnimSet_IsAnimationReset(GRVAnimSet *set);
void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *position, i32 count,
                                       f32 time, i16 z_rotation, i16 y_rotation,
                                       numtx_s *particle_orientation);
GRVAntinode *AIAntinodeCreateSingleFrame(nuvec_s *position, f32 radius);
// GLOBAL: LEGOBATMAN 0x00960558
extern i32 LEGOCONTEXT_TECHNO;
// GLOBAL: LEGOBATMAN 0x00961a50
extern i16 g_unk00961a50; // the drop animation
// GLOBAL: LEGOBATMAN 0x00961a54
extern i16 g_unk00961a54; // the idle animation
// GLOBAL: LEGOBATMAN 0x00961a58
extern i16 g_unk00961a58; // the carrying idle animation
// GLOBAL: LEGOBATMAN 0x00961a5c
extern i16 g_unk00961a5c; // the pickup animation
// GLOBAL: LEGOBATMAN 0x00962db4
extern i32 g_unk00962db4;
// GLOBAL: LEGOBATMAN 0x00962db8
extern i32 g_unk00962db8;
// GLOBAL: LEGOBATMAN 0x0095f72c
extern u32 g_unk0095f72c;
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;
// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;

static __forceinline void Grabber_PlayNamedSfx(char *name, nuvec_s *position) {
  if (name != NULL) {
    PlaySfx(name, position);
  }
}

static __forceinline i32 Grabber_SwitchIsOn(GRVObstacle *obstacle) {
  if (obstacle != NULL) {
    return obstacle->visible && obstacle->anim_set->state == 2;
  }
  return 0;
}

// from saga-pc legogame/grabber.cpp Grabber_Update
// FUNCTION: LEGOBATMAN 0x00602830
void Grabber_Update(GRVWorld *world) {
  GRV *grabber;
  GameObject_s *control;
  GameObject_s *object;
  GRVPad *pad;
  GRVPickup *pickup;
  GRVAntinode *node;
  nuvec_s *position;
  nuvec_s next;
  nuvec_s scale;
  nuvec_s previous;
  nuvec_s high;
  nuvec_s low;
  numtx_s matrix;
  f32 *frame;
  f32 value;
  i32 moved;
  i32 minus;
  i32 plus;
  i32 found;
  i32 release;
  i32 activate;
  i32 held;
  i32 mask;
  i32 type;
  i32 i;
  u16 angle;

  pad = NULL;
  control = NULL;
  grabber = world->grabber;
  if (grabber == NULL) {
    return;
  }
  if (grabber->victim != NULL && ((grabber->victim->flags_1fc & 1) == 0 ||
                                  (grabber->victim->flags_1fc & 0x1000) == 0 ||
                                  grabber->victim->dead != 0)) {
    grabber->victim = NULL;
  }
  if (grabber->timer > 0.0f) {
    grabber->timer -= FRAMETIME;
  }
  next = *(nuvec_s *)&grabber->gx;
  grabber->tx = grabber->ty = grabber->tz = 0.0f;
  previous = *(nuvec_s *)&grabber->gx;
  moved = 0;
  control = (GameObject_s *)Grabber_FindControllerObj();
  if (control != NULL) {
    pad = (GRVPad *)control->p112c;
    if (grabber->bits.driven && grabber->b692 == 0) {
      control->yaw58 = SeekRot(control->yaw58, grabber->start_ang, 1.0f);
    }
  } else {
    Techno_FindOperator(&grabber->special, (Unk_GameObject112c **)&pad,
                        &control);
    if (pad == NULL) {
      grabber->bits.held = 0;
    }
  }
  if (control != NULL &&
      (control->p1158 != NULL ||
       (LEGOCONTEXT_TECHNO != -1 && control->b9db == LEGOCONTEXT_TECHNO)) &&
      (control->flags1fc & 0x80) != 0) {
    if (pad->input_magnitude > 0.0f) {
      if (grabber->move == 1) {
        grabber->tx = 0.0f;
        grabber->ty = pad->input_z * grabber->speed;
        if (grabber->invert_x != 0) {
          grabber->tz = pad->input_x * grabber->speed * -1.0f;
        } else {
          grabber->tz = pad->input_x * grabber->speed;
        }
      } else if (grabber->move == 2) {
        if (grabber->invert_x != 0) {
          grabber->tx = -1.0f * (grabber->speed * pad->input_x);
        } else {
          grabber->tx = grabber->speed * pad->input_x;
        }
        grabber->tz = grabber->ty = 0.0f;
      } else {
        angle = GamePad_InputAngle(control, (GAMEPAD_s *)pad);
        if (grabber->invert_x != 0) {
          grabber->tx = NuSinApprox(angle) * grabber->speed * -1.0f;
        } else {
          grabber->tx = NuSinApprox(angle) * grabber->speed;
        }
        grabber->tz = NuSinApprox(angle + 0x4000) * grabber->speed;
      }
    }
  } else {
    minus = Grabber_SwitchIsOn(grabber->dir[0]);
    plus = Grabber_SwitchIsOn(grabber->dir[1]);
    if (minus != 0) {
      if (plus == 0) {
        grabber->tx = -grabber->speed;
      }
    } else if (plus != 0) {
      grabber->tx = grabber->speed;
    }
    plus = Grabber_SwitchIsOn(grabber->dir[2]);
    minus = Grabber_SwitchIsOn(grabber->dir[3]);
    if (plus != 0) {
      if (minus == 0) {
        grabber->tz = grabber->speed;
      }
    } else if (minus != 0) {
      grabber->tz = -grabber->speed;
    }
    if (NuSpecialGetVisibilityFn(&grabber->special) == 0) {
      grabber->tx = grabber->tz = 0.0f;
    }
  }
  grabber->vx = SeekValF(grabber->vx, grabber->tx, 5.0f);
  grabber->vy = SeekValF(grabber->vy, grabber->ty, 5.0f);
  grabber->vz = SeekValF(grabber->vz, grabber->tz, 5.0f);
  if (grabber->bits.rotate && (grabber->tx != 0.0f || grabber->tz != 0.0f)) {
    grabber->target_yaw = NuAtan2D(grabber->tx, grabber->tz);
  }
  next.x += grabber->vx * FRAMETIME;
  next.y += grabber->vy * FRAMETIME;
  next.z += FRAMETIME * grabber->vz;
  if (next.x != grabber->gx || next.y != grabber->gy || next.z != grabber->gz) {
    if (grabber->sfx[1] != -1 &&
        (grabber->tx != 0.0f || grabber->ty != 0.0f || grabber->tz != 0.0f)) {
      PlaySfxById(grabber->sfx[1], (nuvec_s *)&grabber->gx);
    } else if (grabber->sfx[0] != -1) {
      PlaySfxById(grabber->sfx[0], (nuvec_s *)&grabber->gx);
    }
    if (Grabber_Terrain((GrabberTerrainView *)grabber, &next, 1) != 0) {
      moved = 1;
      grabber->gx = next.x;
      grabber->gy = next.y;
      grabber->gz = next.z;
      if ((grabber->tx != 0.0f || grabber->ty != 0.0f || grabber->tz != 0.0f) &&
          Cheat_PowerUpActive(-1) == 0) {
        value = (f32)qrand() * (1.0f / 65535.0f) * 0.3f *
                (NuVecMag((nuvec_s *)&grabber->vx) / grabber->speed);
        if (value > 1.0f) {
          value = 1.0f;
        }
        ConstantRumble(NULL, value, 0.15f);
      }
    } else {
      *(nuvec_s *)&grabber->tx = v000;
      *(nuvec_s *)&grabber->vx = *(nuvec_s *)&grabber->tx;
    }
  }
  if (grabber->bits.driven) {
    Unk601a40Obj *grabbed = Grabber_FindControllerObj();
    if (grabbed != NULL) {
      Grabber_Terrain((GrabberTerrainView *)grabber, (nuvec_s *)&grabbed->xc08,
                      1);
    }
  }
  if (grabber->bits.rotate) {
    grabber->yaw = SeekRot(grabber->yaw, grabber->target_yaw, 3.0f);
  }
  matrix = grabber->matrix;
  if (grabber->bits.rotate) {
    NuMtxPreRotateY(&matrix, grabber->yaw);
  }
  if (grabber->bits.driven && control != NULL) {
    grabber->yaw = control->u246;
    NuMtxPreRotateY(&matrix, grabber->yaw);
  }
  if (grabber->scale != 1.0f) {
    scale.x = scale.y = scale.z = grabber->scale;
    NuMtxPreScale(&matrix, &scale);
  }
  *(nuvec_s *)&matrix.m30 = *(nuvec_s *)&grabber->gx;
  NuSpecialSetDrawMtx(&grabber->special, &matrix);
  NuSpecialUpdate(&grabber->special);
  switch (grabber->state) {
  case 1:
    frame = AnimPlaying((ANIMPACKET_s *)grabber->anim, g_unk00961a5c, 1, 0);
    if (frame == NULL) {
      break;
    }
    value = grabber->animation_timer - FRAMETIME;
    grabber->animation_timer = value;
    if (value <= 0.0f) {
      if (grabber->victim != NULL || grabber->blowup != NULL) {
        grabber->stuck_timer = 0.0f;
        grabber->state = 2;
      } else {
        grabber->state = 0;
      }
      break;
    }
    if (grabber->bits.lifted) {
      break;
    }
    value = AnimListFrame((CHARACTERMODEL_s *)grabber->model, g_unk00961a5c, 0);
    if (!(value > 0.0f) || !(*frame >= value)) {
      break;
    }
    grabber->bits.lifted = 1;
    position = (nuvec_s *)Grabber_GetGrabPos(grabber);
    low.x = position->x - 0.5f;
    high.x = position->x + 0.5f;
    low.y = position->y - 0.5f;
    high.y = position->y + 0.5f;
    low.z = position->z - 0.5f;
    high.z = position->z + 0.5f;
    pickup =
        GizmoPickup_InBox(world, GetGizmoPickupSys()->type, &low.x, &high.x);
    if (pickup != NULL) {
      pickup->flags = (pickup->flags & 0xfff9) | 8;
      if ((pickup->flags & 0x40) != 0) {
        type = GetGizmoPickupSys()->alternate_type;
      } else {
        type = GetGizmoPickupSys()->type;
      }
      if (type != -1) {
        GetGizmoPickupSys()->types[type].collect(world, pickup, -1, control, 1);
      }
      NewRumbleAllPlayers(0.0f, 0.1f, 0, 0);
      Hint_SetComplete(g_unk00960dd8);
    } else {
      grabber->victim = (GRVVictim *)FindNearestGameObject(
          position, NULL, 0, 0.5f, 0.0f, -1, -1, -1, NULL, 0, FUN_00601ac0);
      if (grabber->victim != NULL) {
        Grabber_GrabVictim(grabber->victim);
      } else {
        grabber->blowup = FUN_005de890(world, position, 0.25f, 0);
        if (grabber->blowup != NULL) {
          grabber->carried_matrix = grabber->blowup->matrix;
          if (!grabber->bits.bit6 && !grabber->bits.bit8) {
            GizmoBlowupBlowup(grabber->blowup, 0, -1, -1, NULL, 1);
          } else {
            GizmoBlowup_SetVisibility(grabber->blowup, 0);
          }
          grabber->carried_height_offset =
              grabber->blowup->matrix.m31 - grabber->blowup->mid_position.y;
          NewRumbleAllPlayers(0.0f, 0.1f, 0, 0);
          Hint_SetComplete(g_unk00960dd8);
        } else if (moved == 0) {
          goto lifted;
        }
      }
    }
    PlaySfxById(grabber->sfx[3], position);
  lifted:
    PlaySfxById(grabber->sfx[5], position);
    break;
  case 3:
    frame = AnimPlaying((ANIMPACKET_s *)grabber->anim, g_unk00961a50, 1, 0);
    if (frame == NULL) {
      break;
    }
    value = grabber->animation_timer - FRAMETIME;
    grabber->animation_timer = value;
    if (value <= 0.0f) {
      grabber->state = 0;
      if (grabber->bits.lifted) {
        break;
      }
    } else {
      if (grabber->bits.lifted) {
        break;
      }
      value =
          AnimListFrame((CHARACTERMODEL_s *)grabber->model, g_unk00961a50, 0);
      if (!(value > 0.0f) || !(*frame >= value)) {
        break;
      }
    }
    Grabber_Drop((GRD *)grabber, &previous);
    break;
  case 2:
    release = 0;
    if (grabber->b692 == 0 && grabber->bits.bit12) {
      release = 1;
    }
    if (moved == 0 && grabber->victim != NULL &&
        (grabber->victim->flags_1fc & 0x80) != 0) {
      grabber->stuck_timer += FRAMETIME;
      if (grabber->stuck_timer >= 3.0f) {
        release = 1;
      }
    } else {
      grabber->stuck_timer = 0.0f;
    }
    if (release == 0) {
      if (control != NULL) {
        if (grabber->victim == NULL && grabber->blowup == NULL) {
          grabber->state = 0;
          break;
        }
        if ((pad->buttons_pressed & (g_unk0095f72c | g_unk0095f730)) == 0) {
          break;
        }
      } else {
        if (grabber->bits.latched && grabber->act != NULL &&
            grabber->act->visible &&
            GameAnimSet_IsAnimationReset(grabber->act->anim_set) != 0) {
          grabber->bits.latched = 0;
        }
        if (grabber->victim == NULL && grabber->blowup == NULL) {
          grabber->state = 0;
          break;
        }
        if (grabber->bits.latched || grabber->act == NULL ||
            !grabber->act->visible || grabber->act->anim_set->playing) {
          break;
        }
      }
    }
    if (grabber->model != NULL &&
        grabber->model->anims[g_unk00961a50] != NULL) {
      grabber->state = 3;
      grabber->animation_timer =
          AnimDuration(grabber->model->id, g_unk00961a50, 0.0f, 0.0f, 1);
      grabber->bits.lifted = 0;
      if (control == NULL) {
        grabber->bits.latched = 1;
      }
      NewRumbleAllPlayers(0.0f, 0.0f, 2, 0);
    } else {
      Grabber_Drop((GRD *)grabber, &previous);
      if (control == NULL) {
        grabber->bits.latched = 1;
      }
    }
    PlaySfxById(grabber->sfx[4], (nuvec_s *)Grabber_GetGrabPos(grabber));
    break;
  case 0:
    activate = 0;
    held = 0;
    if (pad != NULL) {
      if ((pad->buttons_pressed & (g_unk0095f72c | g_unk0095f730)) != 0) {
        grabber->bits.held = 1;
        activate = 1;
      }
      if ((pad->buttons_held & (g_unk0095f72c | g_unk0095f730)) != 0) {
        held = 1;
      }
    } else {
      if (grabber->bits.latched && grabber->act != NULL &&
          grabber->act->visible &&
          GameAnimSet_IsAnimationReset(grabber->act->anim_set) != 0) {
        grabber->bits.latched = 0;
      }
      if (!grabber->bits.latched && grabber->act != NULL &&
          grabber->act->visible && !grabber->act->anim_set->playing) {
        activate = 1;
      }
    }
    if (activate != 0) {
      if (grabber->model != NULL &&
          grabber->model->anims[g_unk00961a5c] != NULL) {
        grabber->state = 1;
        grabber->animation_timer =
            AnimDuration(grabber->model->id, g_unk00961a5c, 0.0f, 0.0f, 1);
        grabber->bits.lifted = 0;
        if (control == NULL) {
          grabber->bits.latched = 1;
        }
        NewRumbleAllPlayers(0.0f, 0.0f, 2, 0);
      } else if (grabber->bits.magnet) {
        grabber->victim = (GRVVictim *)FindNearestGameObject(
            (nuvec_s *)Grabber_GetGrabPos(grabber), NULL, 0x10, 0.5f, 0.0f, -1,
            -1, -1, NULL, 1, FUN_00601ac0);
        if (grabber->victim != NULL) {
          Grabber_GrabVictim(grabber->victim);
          grabber->stuck_timer = 0.0f;
          grabber->state = 2;
          if (control == NULL) {
            grabber->bits.latched = 1;
          }
        }
      }
      PlaySfxById(grabber->sfx[2], (nuvec_s *)Grabber_GetGrabPos(grabber));
      if (grabber->grab_effect != -1) {
        AddVariableShotDebrisEffectTimed1(
            world->debris->effects[grabber->grab_effect].id,
            (nuvec_s *)Grabber_GetGrabPos(grabber), g_unk00962db4, FRAMETIME, 0,
            0, NULL);
      }
    } else if (grabber->bits.held && held != 0 && grabber->grab_effect != -1 &&
               (grabber->model == NULL ||
                grabber->model->anims[g_unk00961a5c] == NULL)) {
      AddVariableShotDebrisEffectTimed1(
          world->debris->effects[grabber->grab_effect].id,
          (nuvec_s *)Grabber_GetGrabPos(grabber), g_unk00962db8, FRAMETIME, 0,
          0, NULL);
      Grabber_PlayNamedSfx(grabber->grab_sound_effect, (nuvec_s *)&grabber->gx);
    }
    break;
  }
  if (grabber->model != NULL) {
    grabber->previous_animation = grabber->animation_index;
    switch (grabber->state) {
    case 1:
      grabber->requested_animation = g_unk00961a5c;
      break;
    case 2:
      grabber->requested_animation = g_unk00961a58;
      break;
    case 3:
      grabber->requested_animation = g_unk00961a50;
      break;
    default:
      grabber->requested_animation = g_unk00961a54;
      break;
    }
    UpdateAnimPacket(grabber->model, (ANIMPACKET_s *)grabber->anim,
                     FRAMETIME * 30.0f, grabber->speed, FRAMETIME, 0.0f);
  }
  if (grabber->victim != NULL) {
    grabber->victim->ctx_timer += FRAMETIME;
    Grabber_SetVictimPos(grabber);
    grabber->victim->velocity.z = 0.0f;
    grabber->victim->velocity.x = 0.0f;
    grabber->victim->velocity.y = -0.1f;
    grabber->victim->ground_flags = 0;
  }
  mask = 0;
  found = 0;
  object = (GameObject_s *)g_unk00ab364c;
  for (i = 0; i < g_unk00ab3648; ++i, ++object) {
    if ((object->flags1fc & 1) == 0 || (object->flags1fc & 0x1000) == 0) {
      continue;
    }
    if ((object->p54->p24->flags13c & 0x8000) == 0) {
      mask |= (i32)((i64)1 << object->b259);
    } else {
      found = 1;
    }
  }
  if (found != 0) {
    node = AIAntinodeCreateSingleFrame((nuvec_s *)&grabber->gx, 0.25f);
    if (node != NULL) {
      node->min_y = node->position.y - 4.0f;
      node->object_mask = mask;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00603a10
void Unk_00603a10(void) {}

// FUNCTION: LEGOBATMAN 0x00603a20
void Unk_00603a20(void) {}
