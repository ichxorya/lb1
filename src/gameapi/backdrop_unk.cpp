// gameapi/, file unknown: backdrop keyword parsers (0x00657f60..0x006581e0),
// reached through the Backdrop_ keyword table.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00657e40
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef struct nufpar_s NUFPAR;

i32 NuFParGetInt(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);

struct nuhspecial_s {
  void *scene;
  void *special;
  void *display_special;
};

i32 NuFParGetWord(NUFPAR *parser);
char *NuSpecialGetName(nuhspecial_s *sp);

struct BDPIECE_s {
  nuhspecial_s special;        // 0x00
  BDPIECE_s *followed_by[10];  // 0x0c
  BDPIECE_s *preceeded_by[10]; // 0x34
  i32 followed_count;          // 0x5c
  i32 preceeded_count;         // 0x60
};

struct BACKDROP_s {
  BDPIECE_s pieces[12]; // 0x000
  u8 pad4b0[0x4b8 - 0x4b0];
  f32 velx;       // 0x4b8
  f32 vely;       // 0x4bc
  f32 velz;       // 0x4c0
  f32 posx;       // 0x4c4
  f32 posy;       // 0x4c8
  f32 posz;       // 0x4cc
  f32 sizex;      // 0x4d0
  f32 sizey;      // 0x4d4
  f32 sizez;      // 0x4d8
  i32 use_bb;     // 0x4dc
  u8 piece_count; // 0x4e0
  u8 pad4e1[0x4e8 - 0x4e1];
  f32 delete_dist; // 0x4e8
};

// The backdrop piece being configured.
// GLOBAL: LEGOBATMAN 0x00ad1bfc
extern BACKDROP_s *g_unk00ad1bfc;
// The piece being configured.
// GLOBAL: LEGOBATMAN 0x00ad1c00
static BDPIECE_s *g_unk00ad1c00;

struct nugscn_s;
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);

struct BDSYS_s {
  u8 pad0[0xa00];
  BACKDROP_s backdrops[1]; // 0xa00, stride 0x4ec
  u8 pad_end[0x3168 - 0xa00 - 0x4ec];
  i32 count; // 0x3168
};

union variptr_u;

struct BDWORLD_s {
  u8 pad0[0x104];
  u8 buf104[4];
  u8 bufEnd108[4];
  u8 pad10c[0x140 - 0x10c];
  nugscn_s *current_gscn; // 0x140
  u8 pad144[0x52f4 - 0x144];
  BDSYS_s *backdrop_sys; // 0x52f4
};

// GLOBAL: LEGOBATMAN 0x00ad1c04
extern BDWORLD_s *g_unk00ad1c04;

// FUNCTION: LEGOBATMAN 0x00657e60
// only the g_unk00ad1c00 store is scheduled earlier than the original
void Backdrop_piece(NUFPAR *parser) {
  if (NuFParGetWord(parser) && g_unk00ad1bfc != 0) {
    BDPIECE_s *piece = &g_unk00ad1bfc->pieces[g_unk00ad1bfc->piece_count++];
    g_unk00ad1c00 = piece;
    if (NuSpecialFind(g_unk00ad1c04->current_gscn, &piece->special,
                      parser->word_buf, 1) == 0)
      g_unk00ad1c00 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00657ed0
void Backdrop_piece2(NUFPAR *parser) {
  if (NuFParGetWord(parser) && g_unk00ad1bfc != 0) {
    g_unk00ad1c00 = 0;
    for (i32 i = 0; i < g_unk00ad1bfc->piece_count; i++) {
      char *name = NuSpecialGetName(&g_unk00ad1bfc->pieces[i].special);
      if (name != 0 && NuStrICmp(parser->word_buf, name) == 0) {
        g_unk00ad1c00 = &g_unk00ad1bfc->pieces[i];
        return;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00657f60
void Backdrop_followed_by(NUFPAR *parser) {
  if (NuFParGetWord(parser) && g_unk00ad1bfc != 0 && g_unk00ad1c00 != 0 &&
      g_unk00ad1c00->followed_count < 10) {
    for (i32 i = 0; i < g_unk00ad1bfc->piece_count; i++) {
      char *name = NuSpecialGetName(&g_unk00ad1bfc->pieces[i].special);
      if (name != 0 && NuStrICmp(parser->word_buf, name) == 0) {
        BDPIECE_s *piece = g_unk00ad1c00;
        piece->followed_by[piece->followed_count] = &g_unk00ad1bfc->pieces[i];
        piece->followed_count++;
        return;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00658000
void Backdrop_preceeded_by(NUFPAR *parser) {
  if (NuFParGetWord(parser) && g_unk00ad1bfc != 0 && g_unk00ad1c00 != 0 &&
      g_unk00ad1c00->preceeded_count < 10) {
    for (i32 i = 0; i < g_unk00ad1bfc->piece_count; i++) {
      char *name = NuSpecialGetName(&g_unk00ad1bfc->pieces[i].special);
      if (name != 0 && NuStrICmp(parser->word_buf, name) == 0) {
        BDPIECE_s *piece = g_unk00ad1c00;
        piece->preceeded_by[piece->preceeded_count] = &g_unk00ad1bfc->pieces[i];
        piece->preceeded_count++;
        return;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00658100
void Backdrop_posx(NUFPAR *parser) {
  g_unk00ad1bfc->posx = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00658120
void Backdrop_posy(NUFPAR *parser) {
  g_unk00ad1bfc->posy = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00658140
void Backdrop_posz(NUFPAR *parser) {
  g_unk00ad1bfc->posz = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x006580a0
void Backdrop_velx(NUFPAR *parser) {
  g_unk00ad1bfc->velx = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x006580c0
void Backdrop_vely(NUFPAR *parser) {
  g_unk00ad1bfc->vely = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x006580e0
void Backdrop_velz(NUFPAR *parser) {
  g_unk00ad1bfc->velz = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00658160
void Backdrop_sizex(NUFPAR *parser) {
  g_unk00ad1bfc->sizex = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00658180
void Backdrop_sizey(NUFPAR *parser) {
  g_unk00ad1bfc->sizey = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x006581a0
void Backdrop_sizez(NUFPAR *parser) {
  g_unk00ad1bfc->sizez = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x006581c0
void Backdrop_useBB(NUFPAR *parser) {
  g_unk00ad1bfc->use_bb = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x006581e0
void Backdrop_deletedist(NUFPAR *parser) {
  g_unk00ad1bfc->delete_dist = NuFParGetFloat(parser);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_backdrop_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}

// FUNCTION: LEGOBATMAN 0x00658200
i32 BackdropIsCurrentPlatform(NUFPAR *parser) {
  i32 n = 0;
  while (NuFParGetWord(parser) != 0) {
    n++;
    if (NuStrICmp(parser->word_buf, "PC") == 0) {
      return 1;
    }
  }
  return n == 0;
}

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParPopCom(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
// GLOBAL: LEGOBATMAN 0x009673a8
extern char g_unk009673a8[];
// GLOBAL: LEGOBATMAN 0x00967410
extern char g_unk00967410[];

// FUNCTION: LEGOBATMAN 0x00658260
void BackdropSys_Configure(BDWORLD_s *world, char *config) {
  world->backdrop_sys = 0;
  if (world->current_gscn == 0) {
    return;
  }
  NUFPAR *parser = NuFParCreateMem("backdrop", config, 0xffff);
  if (parser == 0) {
    return;
  }
  world->backdrop_sys = (BDSYS_s *)GameBufferAlloc(
      (variptr_u *)world->buf104, (variptr_u *)world->bufEnd108, 0x3170);
  if (world->backdrop_sys == 0) {
    return;
  }
  g_unk00ad1c04 = world;
  g_unk00ad1c00 = 0;
  g_unk00ad1bfc = 0;
  NuFParPushCom(parser, g_unk009673a8);
  i32 inside = 0;
  while (NuFParGetLine(parser)) {
    if (NuFParGetWord(parser)) {
      if (inside) {
        if (NuStrICmp(parser->word_buf, "backdrop_end") == 0) {
          inside = 0;
        } else {
          NuFParInterpretWord(parser);
        }
      } else if (NuStrICmp(parser->word_buf, "backdrop_start") == 0 &&
                 BackdropIsCurrentPlatform(parser)) {
        g_unk00ad1bfc =
            &world->backdrop_sys->backdrops[world->backdrop_sys->count];
        inside = 1;
        world->backdrop_sys->count++;
        g_unk00ad1bfc->pieces[0].special.scene = 0;
        g_unk00ad1bfc->velx = -1.0f;
      }
    }
  }
  NuFParDestroy(parser);
  parser = NuFParCreateMem("backdrop", config, 0xffff);
  if (parser == 0) {
    return;
  }
  NuFParPushCom(parser, g_unk00967410);
  inside = 0;
  i32 n = 0;
  while (NuFParGetLine(parser)) {
    if (NuFParGetWord(parser)) {
      if (inside) {
        if (NuStrICmp(parser->word_buf, "backdrop_end") == 0) {
          inside = 0;
        } else {
          NuFParInterpretWord(parser);
        }
      } else if (NuStrICmp(parser->word_buf, "backdrop_start") == 0) {
        inside = 1;
        g_unk00ad1bfc = &world->backdrop_sys->backdrops[n];
        n++;
      }
    }
  }
  NuFParPopCom(parser);
  NuFParDestroy(parser);
  g_unk00ad1c04 = 0;
}

struct NULISTLNK;
struct NULISTHDR;
extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
extern "C" void *memset(void *dest, int c, unsigned int n);
#pragma intrinsic(memset)

// FUNCTION: LEGOBATMAN 0x00658490
void Backdrop_initLists(u8 *obj) {
  if (obj != 0) {
    NULISTHDR *list = (NULISTHDR *)(obj + 0x3160);
    memset(list, 0, 8);
    u8 *p = obj;
    i32 i = 0x20;
    do {
      NuListAppend(list, (NULISTLNK *)p);
      p += 0x50;
      i--;
    } while (i != 0);
    i += 8;
    i32 *q = (i32 *)(obj + 0xeb0);
    do {
      memset(q, 0, 8);
      q = (i32 *)((u8 *)q + 0x4ec);
      i--;
    } while (i != 0);
  }
}

extern "C" NULISTLNK *NuListGetHead(NULISTHDR *list);
extern "C" NULISTLNK *NuListGetNext(NULISTHDR *list, NULISTLNK *node);
extern "C" NULISTLNK *NuListGetTail(NULISTHDR *list);
extern "C" void NuListRemove(NULISTHDR *list, NULISTLNK *node);
extern "C" i32 NuSpecialDrawAt(void *sp, void *mtx);
extern "C" void NuSpecialGetBounds(nuhspecial_s *special, void *min, void *max);
extern "C" void NuMtxSetTranslation(void *m, void *v);
i32 qrand(void);

struct BDVec3 {
  f32 x, y, z;
};

// A live piece instance: list link, piece template, owner and draw matrix.
struct BDNODE_s {
  void *next;           // 0x00
  void *prev;           // 0x04
  BDPIECE_s *piece;     // 0x08
  BACKDROP_s *backdrop; // 0x0c
  f32 m[16];            // 0x10, translation at m[12..14] = 0x40..0x48
};

struct BDCam {
  u8 pad0[0x11c];
  f32 x, y, z; // 0x11c
};
// GLOBAL: LEGOBATMAN 0x0095f624
extern BDCam *g_unk0095f624;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 g_unk00a95fe0;

// Scroll axis/direction of the system: 0/1 = +-x, 2/3 = +-y, 4/5 = +-z.
// FUNCTION: LEGOBATMAN 0x006584f0
static BDNODE_s *FUN_006584f0(BACKDROP_s *bd, BDSYS_s *sys) {
  BDPIECE_s *next = 0;
  if (bd->piece_count == 0) {
    return 0;
  }
  BDNODE_s *node = (BDNODE_s *)NuListGetHead((NULISTHDR *)((u8 *)sys + 0x3160));
  if (node != 0) {
    NULISTHDR *list = (NULISTHDR *)((u8 *)bd + 0x4b0);
    BDNODE_s *tail = (BDNODE_s *)NuListGetTail(list);
    BDVec3 pos;
    f32 prev_size;
    f32 size;
    BDVec3 mx, mn;
    i32 mode;
    if (tail != 0) {
      i32 idx = ((u8 *)tail->piece - (u8 *)bd) / 100;
      if (bd->use_bb == 1) {
        NuSpecialGetBounds(&bd->pieces[idx].special, &mn, &mx);
      }
      mode = *(i32 *)((u8 *)sys + 0x316c);
      if (mode == 0 || mode == 1) {
        prev_size = bd->use_bb == 1 ? mx.x - mn.x : bd->sizex;
      } else if (mode == 2 || mode == 3) {
        prev_size = bd->use_bb == 1 ? mx.y - mn.y : bd->sizey;
      } else if (mode == 4 || mode == 5) {
        prev_size = bd->use_bb == 1 ? mx.z - mn.z : bd->sizez;
      }
      if (mode == 0 || mode == 2 || mode == 4) {
        if (tail->piece->preceeded_count != 0) {
          next =
              tail->piece
                  ->preceeded_by[qrand() /
                                 (0xffff / tail->piece->preceeded_count + 1)];
        } else {
          next = &bd->pieces[(idx + 1) % bd->piece_count];
        }
      } else if (mode == 1 || mode == 3 || mode == 5) {
        if (tail->piece->followed_count != 0) {
          next = tail->piece
                     ->followed_by[qrand() /
                                   (0xffff / tail->piece->followed_count + 1)];
        } else {
          next = &bd->pieces[(idx + 1) % bd->piece_count];
        }
      }
      pos.x = tail->m[12];
      pos.y = tail->m[13];
      pos.z = tail->m[14];
    } else {
      prev_size = 0.0f;
      pos.z = pos.y = pos.x = 0.0f;
      next = &bd->pieces[0];
      mode = *(i32 *)((u8 *)sys + 0x316c);
      if (mode == 0) {
        pos.x = bd->delete_dist + g_unk0095f624->x;
      } else if (mode == 1) {
        pos.x = g_unk0095f624->x - bd->delete_dist;
      } else if (mode == 2) {
        pos.y = bd->delete_dist + g_unk0095f624->y;
      } else if (mode == 3) {
        pos.y = g_unk0095f624->y - bd->delete_dist;
      } else if (mode == 4) {
        pos.z = bd->delete_dist + g_unk0095f624->z;
      } else if (mode == 5) {
        pos.z = g_unk0095f624->z - bd->delete_dist;
      }
    }
    if (bd->use_bb == 1) {
      NuSpecialGetBounds(&next->special, &mn, &mx);
    }
    mode = *(i32 *)((u8 *)sys + 0x316c);
    if (mode == 0 || mode == 1) {
      size = bd->use_bb == 1 ? mx.x - mn.x : bd->sizex;
    } else if (mode == 2 || mode == 3) {
      size = bd->use_bb == 1 ? mx.y - mn.y : bd->sizey;
    } else if (mode == 4 || mode == 5) {
      size = bd->use_bb == 1 ? mx.z - mn.z : bd->sizez;
    }
    if (mode == 0) {
      pos.x = pos.x - (size + prev_size) * 0.5;
    } else if (mode == 1) {
      pos.x = (size + prev_size) * 0.5 + pos.x;
    } else if (mode == 2) {
      pos.y = pos.y - (size + prev_size) * 0.5;
    } else if (mode == 3) {
      pos.y = (size + prev_size) * 0.5 + pos.y;
    } else if (mode == 4) {
      pos.z = pos.z - (size + prev_size) * 0.5;
    } else if (mode == 5) {
      pos.z = (size + prev_size) * 0.5 + pos.z;
    }
    NuListRemove((NULISTHDR *)((u8 *)sys + 0x3160), (NULISTLNK *)node);
    memset(node, 0, 0x50);
    NuListAppend(list, (NULISTLNK *)node);
    BDVec3 t;
    mode = *(i32 *)((u8 *)sys + 0x316c);
    if (mode == 0 || mode == 1) {
      t.x = pos.x;
      t.y = bd->posy;
      t.z = bd->posz;
    } else if (mode == 2 || mode == 3) {
      t.x = bd->posx;
      t.y = pos.y;
      t.z = bd->posz;
    } else if (mode == 4 || mode == 5) {
      t.x = bd->posx;
      t.y = bd->posy;
      t.z = pos.z;
    }
    NuMtxSetTranslation(&node->m, &t);
    node->backdrop = bd;
    node->piece = next;
  }
  return node;
}

// FUNCTION: LEGOBATMAN 0x00658950
static void FUN_00658950(BDSYS_s *sys, BDNODE_s *node) {
  if (sys != 0 && node != 0) {
    NuListRemove((NULISTHDR *)((u8 *)node->backdrop + 0x4b0),
                 (NULISTLNK *)node);
    node->next = 0;
    NuListAppend((NULISTHDR *)((u8 *)sys + 0x3160), (NULISTLNK *)node);
  }
}

// The part of BACKDROP_s from +0x4b0: the live node list and the scroll state.
struct BDSCROLL_s {
  u8 list[8];
  f32 velx, vely, velz;
  f32 posx, posy, posz;
};

// FUNCTION: LEGOBATMAN 0x00658990
void FUN_00658990(BDSYS_s *sys) {
  if (sys == 0) {
    return;
  }
  i32 *mode = (i32 *)((u8 *)sys + 0x316c);
  BACKDROP_s *bd = &sys->backdrops[0];
  if (sys->backdrops[0].velx > 0.0f) {
    *mode = 0;
  } else if (bd->velx < 0.0f) {
    *mode = 1;
  } else if (bd->vely > 0.0f) {
    *mode = 2;
  } else if (bd->vely < 0.0f) {
    *mode = 3;
  } else if (bd->velz > 0.0f) {
    *mode = 4;
  } else if (bd->velz < 0.0f) {
    *mode = 5;
  }
  for (i32 i = 0; i < sys->count; i++, bd++) {
    BDSCROLL_s *sc = (BDSCROLL_s *)((u8 *)bd + 0x4b0);
    NULISTHDR *list = (NULISTHDR *)sc;
    BDNODE_s *node = (BDNODE_s *)NuListGetHead(list);
    BDNODE_s *next;
    for (; node != 0; node = next) {
      next = (BDNODE_s *)NuListGetNext(list, (NULISTLNK *)node);
      BACKDROP_s *nbd = node->backdrop;
      node->m[12] = nbd->velx * g_unk00a95fe0 + node->m[12];
      node->m[13] = nbd->vely * g_unk00a95fe0 + node->m[13];
      node->m[14] = nbd->velz * g_unk00a95fe0 + node->m[14];
      if (*mode == 0) {
        if (node->m[12] > nbd->delete_dist + g_unk0095f624->x) {
          FUN_00658950(sys, node);
        }
      } else if (*mode == 1) {
        if (node->m[12] < g_unk0095f624->x - nbd->delete_dist) {
          FUN_00658950(sys, node);
        }
      } else if (*mode == 2) {
        if (node->m[13] > nbd->delete_dist + g_unk0095f624->y) {
          FUN_00658950(sys, node);
        }
      } else if (*mode == 3) {
        if (node->m[13] < g_unk0095f624->y - nbd->delete_dist) {
          FUN_00658950(sys, node);
        }
      } else if (*mode == 4) {
        if (node->m[14] > nbd->delete_dist + g_unk0095f624->z) {
          FUN_00658950(sys, node);
        }
      } else if (*mode == 5) {
        if (node->m[14] < g_unk0095f624->z - nbd->delete_dist) {
          FUN_00658950(sys, node);
        }
      }
    }
    BDNODE_s *tail = (BDNODE_s *)NuListGetTail(list);
    if (*mode == 0) {
      while (tail == 0 || tail->m[12] > sc->posx + g_unk0095f624->x) {
        tail = FUN_006584f0(bd, sys);
        if (tail == 0) {
          break;
        }
      }
    } else if (*mode == 1) {
      while (tail == 0 || tail->m[12] < sc->posx + g_unk0095f624->x) {
        tail = FUN_006584f0(bd, sys);
        if (tail == 0) {
          break;
        }
      }
    }
    if (*mode == 2) {
      while (tail == 0 || tail->m[13] > sc->posy + g_unk0095f624->y) {
        tail = FUN_006584f0(bd, sys);
        if (tail == 0) {
          break;
        }
      }
    } else if (*mode == 3) {
      while (tail == 0 || tail->m[13] < sc->posy + g_unk0095f624->y) {
        tail = FUN_006584f0(bd, sys);
        if (tail == 0) {
          break;
        }
      }
    }
    if (*mode == 4) {
      while (tail == 0 || tail->m[14] > sc->posz + g_unk0095f624->z) {
        tail = FUN_006584f0(bd, sys);
        if (tail == 0) {
          break;
        }
      }
    } else if (*mode == 5) {
      while (tail == 0 || tail->m[14] < sc->posz + g_unk0095f624->z) {
        tail = FUN_006584f0(bd, sys);
        if (tail == 0) {
          break;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00658dc0
void Unk00658dc0(u8 *obj) {
  if (obj) {
    for (i32 i = 0; i < *(i32 *)(obj + 0x3168); i++) {
      NULISTHDR *list = (NULISTHDR *)(obj + 0xeb0 + i * 0x4ec);
      for (NULISTLNK *n = NuListGetHead(list); n; n = NuListGetNext(list, n)) {
        NuSpecialDrawAt(*(void **)((u8 *)n + 8), (u8 *)n + 0x10);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00658e30
void FUN_00658e30(void) {}
