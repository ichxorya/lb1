// batman/unk_004117f0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x004117f0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00411810
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x00411860
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004117f0(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  NuVec4Set(v, a, a, a, a);
}

#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))
extern u16 DAT_009618fc;

struct GameObject_s;
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
struct AISYS_s;
i32 Ledge_AttachPoint(void *a, void *b, f32 *pos, f32 *dir, f32 *c, i32 *out,
                      i32 *d, i32 *e, i32 f);
void Ledge_AttachTo(void *o, i32 hit, f32 *pos, i32 v);
void AISysGetCharacterPathPos(AISYS_s *system, void *object, void *packet,
                              i32 checks, i32 ground);
struct nuhspecial_s;
struct TeleportNodeView;
struct UnkAIResetView;
struct TechnoView_005adb00;
struct BugPitCyl;
struct Unk5e2220Entry;
struct Unk5e2220Table;
struct Unk5e22c0;
typedef i32 (*Unk5e2220Cb)(Unk5e2220Entry *, Unk5e22c0 *, i32, u8, u8);
i32 FUN_00411890(GameObject_s *o);
i32 FUN_0044c150(GameObject_s *object, TeleportNodeView *node, i32 tightrope,
                 i32 (*callback)(GameObject_s *));
i32 FUN_004121f0(void *self, void *p2, void *p3);
Unk5e2220Entry *FUN_005e2220(Unk5e2220Table *t, Unk5e22c0 *p, i32 id, u8 a,
                             u8 b, Unk5e2220Cb cb);
i32 FUN_005e22c0(Unk5e22c0 *p, u8 v);
i32 BugPitPosInCylinder(nuvec_s *pos, BugPitCyl *cyl);
i32 StartBigJump(GameObject_s *, nuvec_s *, i32, f32, f32, i32, i32);
void UnkAISet(UnkAIResetView *o, u32 a, u32 b, u8 c);
void UnkAIReset(UnkAIResetView *o);
void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 b,
                         f32 time);
i32 FUN_005adb00(TechnoView_005adb00 *t);
i32 NuSpecialExistsFn(nuhspecial_s *special);
// GLOBAL: LEGOBATMAN 0x00960894
extern char *WORLD_;
// GLOBAL: LEGOBATMAN 0x0096048c
extern i32 g_unk0096048c;
// GLOBAL: LEGOBATMAN 0x00935980
extern f32 g_unk00935980;
// GLOBAL: LEGOBATMAN 0x00935984
extern f32 g_unk00935984;
// GLOBAL: LEGOBATMAN 0x00935988
extern f32 g_unk00935988;
// GLOBAL: LEGOBATMAN 0x0093598c
extern i32 g_unk0093598c;
// GLOBAL: LEGOBATMAN 0x00935990
extern f32 g_unk00935990;
// GLOBAL: LEGOBATMAN 0x0095f728
extern u32 g_unk0095f728;
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;
// GLOBAL: LEGOBATMAN 0x00ab3790
extern nuvec_s plr_lastpos;
// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;

#define TAIL_411890(tpv)                                                       \
  {                                                                            \
    UAT(UAT(o, 0x360, char *), 0x5c, nuvec_s) = *(nuvec_s *)(tpv);             \
    char *t = UAT(o, 0x360, char *);                                           \
    UAT(o, 0x98, nuvec_s) = UAT(t, 0x5c, nuvec_s);                             \
    UAT(o, 0x80, nuvec_s) = UAT(t, 0x5c, nuvec_s);                             \
    plr_lastpos = UAT(o, 0x80, nuvec_s);                                       \
    UAT(o, 0x8c, nuvec_s) = UAT(o, 0x80, nuvec_s);                             \
    UAT(o, 0x68, nuvec_s) = v000;                                              \
    if (UAT(o, 0x15d0, i32) != 0) {                                            \
      if (FUN_005e22c0((Unk5e22c0 *)o, 2) == 0)                                \
        UAT(o, 0x15d0, i32) = 0;                                               \
    }                                                                          \
    if (UAT(o, 0x15d0, i32) == 0)                                              \
      UAT(o, 0x15d0, void *) =                                                 \
          FUN_005e2220(UAT(WORLD_, 0x4784, Unk5e2220Table *), (Unk5e22c0 *)o,  \
                       UAT(o, 0x3ec, i32), UAT(o, 0x3f0, u8), 2, 0);           \
    if (UAT(o, 0x15d0, i32) != 0)                                              \
      GameObjectSetCanUse(go,                                                  \
                          UAT(UAT(o, 0x15d0, char *),                          \
                              4 + (UAT(o, 0x3f0, u8) == 0) * 4, void *),       \
                          6, 0, 1.0f);                                         \
    loc[0] = UAT(o, 0x80, u32);                                                \
    loc[1] = UAT(o, 0x84, u32);                                                \
    loc[2] = UAT(o, 0x88, u32);                                                \
    hit = Ledge_AttachPoint(o, WORLD_, (f32 *)loc, 0, 0, &out, 0, 0, 0);       \
    if (hit != 0)                                                              \
      Ledge_AttachTo(o, hit, (f32 *)loc, out);                                 \
    AISysGetCharacterPathPos(UAT(WORLD_, 0x2bf8, AISYS_s *), o, o + 0x290,     \
                             0xff, 1);                                         \
    return 1;                                                                  \
  }

// FUNCTION: LEGOBATMAN 0x00411890
i32 FUN_00411890(GameObject_s *go) {
  char *o = (char *)go;
  char *e = UAT(o, 0x418, char *);
  u32 *tp;
  i32 hit, out;
  u32 loc[3];
  if (e != 0) {
    if (UAT(o, 0x15ca, u8) == 9) {
      tp = (u32 *)(e + 4);
      TAIL_411890(tp)
    }
  } else {
    char *s = UAT(o, 4, char *);
    if (UAT(UAT(s, 0x15c, char *), UAT(s, 0x160, u8) * 4, u32) &
        UAT(s, 0x1fc, u32) & 0x1000000) {
      char *g = UAT(go, 4, char *);
      tp = (u32 *)(UAT(UAT(g, 0x15c, char *), (UAT(g, 0x160, u8) == 0) + 0x10,
                       u8) *
                       0x5c +
                   4 + UAT(UAT(g, 0x158, char *), 0x7c, char *));
      TAIL_411890(tp)
    }
  }
  return 0;
}

struct AIPATH;
struct AIPATHNODE;
i32 NuSpecialGetInstanceix(nuhspecial_s *handle);
void FUN_006a9f40(void *context, AIPATH *path, AIPATHNODE *node);
// GLOBAL: LEGOBATMAN 0x009f78f4
extern void *CurTerr;

struct PathNode00411d90 { // 0x5c
  char pad0[4];
  nuvec_s position;
  f32 radius;
  f32 radius_squared;
  f32 min_height;
  char pad1c[0x2a - 0x1c];
  u8 has_special;
  u8 runtime_flags;
  char pad2c[0x40 - 0x2c];
  char special_handle[0x5c - 0x40];
};
struct Path00411d90 {
  char pad0[0x18];
  u8 updated_node_bits[0x38 - 0x18];
  u8 inside_node_bits[0x7c - 0x38];
  PathNode00411d90 *nodes;
};
struct Connection00411d90 {
  u32 traversal_flags[4];
  u8 node_indices[4];
  char pad14[0x1c - 0x14];
  f32 horizontal_distance;
};
struct Flags00411d90 { // GameObject +0x140c
  u32 low : 16;
  u32 jump_pending : 1;
  u32 high : 15;
};
struct Packet00411d90 {
  char pad0[0x104];
  nuvec_s movement_destination;
  f32 movement_stopping_distance;
  char pad114[0x120 - 0x114];
  f32 mover_height;
  i16 inside_path_node;
  char pad126[0x139 - 0x126];
  u8 path_connection_state;
  char pad13a[0x158 - 0x13a];
  Path00411d90 *path;
  Connection00411d90 *connection;
  u8 direction;
  char pad161[0x166 - 0x161];
  u8 path_flags;
  char pad167;
  f32 path_distance;
  char pad16c[0x1ec - 0x16c];
  nuvec_s *movement_look_target;
  u32 flags;
  char pad1f4[0x1fc - 0x1f4];
  u32 capabilities;
};

// from saga-pc legogame/batman_gameai.cpp (Batman_MidSpecialMove_Default)
// FUNCTION: LEGOBATMAN 0x00411d90
i32 FUN_00411d90(void *system, Packet00411d90 *packet, void **object) {
  char *go = (char *)*object;
  u32 capabilities = packet->connection->traversal_flags[packet->direction] &
                     packet->capabilities;
  PathNode00411d90 *destination =
      &packet->path
           ->nodes[packet->connection->node_indices[packet->direction == 0]];
  PathNode00411d90 *source =
      &packet->path->nodes[packet->connection->node_indices[packet->direction]];
  nuvec_s *look = (nuvec_s *)(go + 0x15dc);
  NuVecSub(look, &destination->position, &source->position);
  NuVecNorm(look, look);
  NuVecAdd(look, look, &destination->position);
  packet->movement_look_target = look;
  if (capabilities & 0x1000000) {
    if (UAT(go, 0x15d0, i32) != 0) {
      if (FUN_005e22c0((Unk5e22c0 *)go, 2) == 0)
        UAT(go, 0x15d0, i32) = 0;
    }
    if (UAT(go, 0x15d0, i32) == 0)
      UAT(go, 0x15d0, void *) =
          FUN_005e2220(UAT(WORLD_, 0x4784, Unk5e2220Table *), (Unk5e22c0 *)go,
                       UAT(go, 0x3ec, i32), UAT(go, 0x3f0, u8), 2, 0);
    if (UAT(go, 0x15d0, char *) != 0)
      GameObjectSetCanUse((GameObject_s *)go,
                          UAT(UAT(go, 0x15d0, char *),
                              4 + (packet->direction == 0) * 4, void *),
                          6, 0, 1.0f);
    else
      GameObjectSetCanUse((GameObject_s *)go, 0, 6, 0, 1.0f);
    if (UAT(go, 0x9db, i8) == g_unk0096048c) {
      UnkAIReset((UnkAIResetView *)go);
      return 0;
    }
  } else {
    i8 context = UAT(go, 0x9db, i8);
    if (context != 0x5b && context != 0x55)
      GameObjectSetCanUse((GameObject_s *)go, 0, 6, 0, 1.0f);
    else
      UAT(UAT(go, 0x112c, char *), 8, u32) |= g_unk0095f728;
  }
  PathNode00411d90 *node = UAT(go, 0x418, PathNode00411d90 *);
  i32 skip_inside;
  if (node->has_special != 0 && (node->runtime_flags & 2) != 0) {
    Path00411d90 *path = UAT(go, 0x3e8, Path00411d90 *);
    skip_inside = 1;
    if (path != 0) {
      i32 index = node - path->nodes;
      if ((path->updated_node_bits[index / 8] & (1 << (index % 8))) == 0)
        FUN_006a9f40(system, (AIPATH *)path, (AIPATHNODE *)node);
    }
    if (UAT(go, 0x24d, u8) != 0 && UAT(go, 0x24a, i16) != -1 && CurTerr != 0 &&
        NuSpecialGetInstanceix(
            (nuhspecial_s *)UAT(go, 0x418, PathNode00411d90 *)
                ->special_handle) == UAT(UAT(CurTerr, 0x68, char *),
                                         UAT(go, 0x24a, i16) * 0x6c + 0x4a,
                                         i16))
      skip_inside = 0;
  } else {
    skip_inside = 0;
  }
  if (UAT(object, 0x1d8, f32) > 2.0f ||
      (skip_inside == 0 &&
       UAT(go, 0x3b4, i16) == UAT(go, 0x418, PathNode00411d90 *) -
                                  UAT(go, 0x3e8, Path00411d90 *)->nodes &&
       (capabilities & 0x1000000) == 0 &&
       (UAT(go, 0x24d, u8) != 0 || UAT(go, 0x6c, f32) < 0.0f))) {
    UnkAIReset((UnkAIResetView *)go);
  } else if (UAT(go, 0x9db, u8) != 0 &&
             (UAT(go, 0x60, f32) <
                  UAT(go, 0x418, PathNode00411d90 *)->min_height ||
              (packet->connection->traversal_flags[packet->direction] &
               0x80000000) != 0)) {
    UnkAIReset((UnkAIResetView *)go);
  }
  if (UAT(go, 0x418, char *) == 0)
    return 0;
  if ((capabilities & 0x40) == 0) {
    if (UAT(go, 0x140c, Flags00411d90).jump_pending &&
        UAT(go, 0x6c, f32) < 0.0f) {
      UAT(UAT(go, 0x112c, char *), 8, u32) |= g_unk0095f728;
      UAT(go, 0x140c, Flags00411d90).jump_pending = 0;
    }
    if ((capabilities & 4) != 0)
      UAT(UAT(go, 0x112c, char *), 4, u32) |= g_unk0095f728;
  }
  UAT(go, 0x394, nuvec_s) = UAT(go, 0x418, PathNode00411d90 *)->position;
  UAT(go, 0x3a0, f32) = 0.0f;
  UAT(object, 0x25e, u16) |= 0x4000;
  return 1;
}
struct Unk5e5a20Obj;
int FUN_005e5a20(Unk5e5a20Obj *o);
int NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);
extern f32 ai_moveradius;
// GLOBAL: LEGOBATMAN 0x00935974
extern f32 BatmanJumpDistance[];
// GLOBAL: LEGOBATMAN 0x0093afa0
extern f32 jump_stuck_time;
// GLOBAL: LEGOBATMAN 0x00ab3648
extern i32 g_unk00ab3648;
// GLOBAL: LEGOBATMAN 0x00ab364c
extern char *g_unk00ab364c;
// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;

enum {
  AIJUMP_NONE,
  AIJUMP_APPROACH,
  AIJUMP_BACK_UP,
  AIJUMP_RUN_UP,
  AIJUMP_TAKE_OFF,
  AIJUMP_JUMP
};

// from saga-pc legogame/batman_gameai.cpp (Batman_PrepareJump)
// FUNCTION: LEGOBATMAN 0x004121f0
i32 FUN_004121f0(void *self, void *p2, void *p3) {
  Packet00411d90 *packet = (Packet00411d90 *)self;
  i32 index;
  char *owner;
  u32 flags;
  i32 destination_index = 0;
  PathNode00411d90 *source = 0;
  PathNode00411d90 *destination = 0;
  nuvec_s offset;
  Connection00411d90 *connection;
  f32 distance;
  f32 radius;
  i32 ready = 0;
  f32 jump_distance;
  char *other;

  owner = UAT(p2, 0, char *);
  flags = packet->connection->traversal_flags[packet->direction] &
          packet->capabilities;
  if (packet->path_flags & 1) {
    source = &packet->path
                  ->nodes[packet->connection->node_indices[packet->direction]];
    destination_index =
        packet->connection->node_indices[packet->direction == 0];
    destination = &packet->path->nodes[destination_index];
    if ((flags & 0x1000000) == 0 && UAT(owner, 0x9db, i8) != g_unk0096048c) {
      distance = NuVecXZDistSqr((nuvec_s *)((char *)p2 + 0x5c),
                                &destination->position, &offset);
      if (!(distance < destination->radius_squared)) {
        if ((packet->connection->traversal_flags[packet->direction] & 0x200) ==
                0 &&
            packet->inside_path_node != destination_index &&
            (packet->path->inside_node_bits[destination_index / 8] &
             (1 << (destination_index % 8))) != 0) {
          if (FUN_0044c150((GameObject_s *)owner,
                           (TeleportNodeView *)destination, 0, 0) != 0)
            return 1;
          packet->path_connection_state = AIJUMP_APPROACH;
        } else if (packet->path_connection_state == AIJUMP_NONE) {
          distance =
              packet->path_distance * packet->connection->horizontal_distance;
          packet->path_connection_state = AIJUMP_APPROACH;
          if (packet->direction != 0) {
            if (distance < source->radius)
              packet->path_connection_state = AIJUMP_NONE;
          } else if (distance > packet->connection->horizontal_distance -
                                    destination->radius) {
            packet->path_connection_state = AIJUMP_NONE;
          }
        }
      } else {
        packet->path_connection_state = AIJUMP_NONE;
      }
    } else {
      if (UAT(owner, 0x9db, i8) == g_unk0096048c) {
        nuvec_s pos;
        pos.x = UAT(owner, 0x5c, f32);
        pos.y = UAT(owner, 0x950, f32);
        pos.z = UAT(owner, 0x64, f32);
        if (BugPitPosInCylinder(&pos, (BugPitCyl *)destination) != 0)
          return 0;
      }
      if (packet->path_connection_state == AIJUMP_NONE)
        packet->path_connection_state = AIJUMP_APPROACH;
    }
  } else {
    packet->path_connection_state = AIJUMP_NONE;
  }
  if (packet->path_connection_state != AIJUMP_NONE) {
    offset.x = destination->position.x - source->position.x;
    offset.y = 0.0f;
    offset.z = destination->position.z - source->position.z;
    radius = source->radius;
    if (radius < 0.0f)
      radius = 0.0f;
    NuVecScale(&offset, &offset,
               radius / packet->connection->horizontal_distance);
    NuVecAdd(&packet->movement_destination, &source->position, &offset);
    distance = NuVecXZDistSqr((nuvec_s *)((char *)p2 + 0x5c),
                              &packet->movement_destination, &offset);
    if (p3 != 0 &&
        (distance < ai_moveradius * ai_moveradius ||
         UAT(owner, 0x1d8, f32) > jump_stuck_time || (flags & 0x1000000) != 0 ||
         UAT(owner, 0x9db, i8) == g_unk0096048c ||
         UAT(owner, 0x9db, i8) == 0x44)) {
      ready = 1;
      packet->movement_destination = *(nuvec_s *)((char *)p2 + 0x5c);
    }
    packet->movement_stopping_distance = 0.0f;
    if (flags & 4)
      jump_distance = BatmanJumpDistance[2];
    else if (flags & 2)
      jump_distance = BatmanJumpDistance[1];
    else if (flags & 0x20)
      jump_distance = BatmanJumpDistance[1];
    else
      jump_distance = BatmanJumpDistance[0];
    if (packet->connection->traversal_flags[packet->direction] & 0x800) {
      packet->flags |= 0x800000;
      packet->path_connection_state = AIJUMP_APPROACH;
    }
    switch (packet->path_connection_state) {
    case AIJUMP_APPROACH:
      if (ready != 0) {
        u32 traversal = packet->connection->traversal_flags[packet->direction];
        if ((traversal & 0x200) == 0 &&
            packet->inside_path_node != destination_index &&
            (packet->path->inside_node_bits[destination_index / 8] &
             (1 << (destination_index % 8))) != 0) {
          if (FUN_0044c150((GameObject_s *)owner,
                           (TeleportNodeView *)destination, 0, 0) != 0)
            return 1;
        } else if ((traversal & 0x800) == 0) {
          if ((traversal & 0x400) != 0 ||
              ((destination->runtime_flags | source->runtime_flags) & 2) == 0 ||
              NuSpecialCompare((nuhspecial_s *)source->special_handle,
                               (nuhspecial_s *)destination->special_handle) !=
                  0)
            packet->path_connection_state = AIJUMP_TAKE_OFF;
          else
            packet->path_connection_state = AIJUMP_BACK_UP;
        }
      }
      break;
    case AIJUMP_BACK_UP:
      if (packet->connection->traversal_flags[packet->direction] & 0x400) {
        packet->path_connection_state = AIJUMP_TAKE_OFF;
      } else {
        distance = NuVecDist((nuvec_s *)((char *)p2 + 0x5c),
                             &destination->position, &offset);
        if (((destination->runtime_flags | source->runtime_flags) & 2) == 0 ||
            distance - destination->radius > jump_distance) {
          packet->path_connection_state = AIJUMP_RUN_UP;
          if ((destination->runtime_flags & 2) == 0)
            UAT(owner, 0x13e8, f32) = distance;
          else
            UAT(owner, 0x13e8, f32) = 0.0f;
        }
      }
      break;
    case AIJUMP_RUN_UP:
      if (packet->connection->traversal_flags[packet->direction] & 0x400) {
        packet->path_connection_state = AIJUMP_TAKE_OFF;
      } else {
        distance = NuVecDist((nuvec_s *)((char *)p2 + 0x5c),
                             &destination->position, &offset);
        if (((destination->runtime_flags | source->runtime_flags) & 2) == 0 ||
            distance - destination->radius < jump_distance) {
          if (((destination->runtime_flags | source->runtime_flags) & 2) == 0)
            UAT(owner, 0x13e8, f32) = 0.0f;
          if (distance > UAT(owner, 0x13e8, f32)) {
            packet->path_connection_state = AIJUMP_TAKE_OFF;
            UAT(owner, 0x13e8, f32) = 0.0f;
          } else {
            UAT(owner, 0x13e8, f32) = distance;
          }
        }
      }
      break;
    case AIJUMP_TAKE_OFF:
      if (packet->connection->traversal_flags[packet->direction] & 0x26) {
        if (UAT(owner, 0x11c4, f32) <= 0.0f) {
          packet->path_connection_state = AIJUMP_JUMP;
          UAT(owner, 0x140c, Flags00411d90).jump_pending = 1;
        }
        break;
      }
      packet->path_connection_state = AIJUMP_JUMP;
      UAT(owner, 0x140c, Flags00411d90).jump_pending = 0;
    case AIJUMP_JUMP:
      if (FUN_0044c150((GameObject_s *)owner, (TeleportNodeView *)destination,
                       0, 0) != 0)
        return 1;
      connection = packet->connection;
      if ((connection->traversal_flags[packet->direction] & 0x200) == 0) {
        other = g_unk00ab364c;
        for (index = 0; index < g_unk00ab3648; ++index, other += 0x1648) {
          if ((UAT(other, 0x1fc, u32) & 1) == 0 || other == owner ||
              (UAT(other, 0x1fc, u32) & 0x1000) == 0 ||
              UAT(other, 0x257, u8) != 0)
            continue;
          if (other != (char *)player &&
              UAT(other, 0x3ec, Connection00411d90 *) == connection &&
              UAT(other, 0x418, void *) == 0 &&
              UAT(other, 0x3c9, u8) < packet->path_connection_state)
            continue;
          if (UAT(owner, 0x17c, f32) >
              destination->position.y + 0.5 * ai_moveradius) {
            if (UAT(other, 0x17c, f32) >
                destination->position.y + 0.5 * ai_moveradius)
              continue;
          } else if (destination->position.y - 0.5 * ai_moveradius >
                         UAT(owner, 0x17c, f32) &&
                     destination->position.y - 0.5 * ai_moveradius >
                         UAT(other, 0x17c, f32)) {
            continue;
          }
          radius = UAT(other, 0x3b0, f32) + UAT(other, 0x3b0, f32) +
                   packet->mover_height;
          offset.x = UAT(other, 0x5c, f32) - destination->position.x;
          if (!(offset.x < radius && offset.x > -radius))
            continue;
          offset.z = UAT(other, 0x64, f32) - destination->position.z;
          if (!(offset.z < radius && offset.x > -radius) ||
              !(UAT(other, 0x188, f32) >= destination->position.y) ||
              !(UAT(other, 0x17c, f32) <=
                destination->position.y + UAT(owner, 0xb4, f32)))
            continue;
          distance = offset.x * offset.x + offset.z * offset.z;
          if (!(distance < radius * radius))
            continue;
          packet->path_connection_state = AIJUMP_APPROACH;
          UAT(p2, 0x25e, u16) |= 0x2000;
          return 1;
        }
      }
      UnkAISet((UnkAIResetView *)owner, (u32)destination, 0, 1);
      UAT(UAT(owner, 0x112c, char *), 8, u32) |= g_unk0095f728;
      break;
    }
    UAT(p2, 0x25e, u16) |= 0x2000;
    return 1;
  }
  return 0;
}

struct Owner00412f80 {
  char pad0[0x418];
  char *node; // 0x418
  char pad41c[0x958 - 0x41c];
  nuvec_s launch_origin; // 0x958
  char pad964[0x9db - 0x964];
  u8 context; // 0x9db
};

struct Object00412f80 {
  Owner00412f80 *owner;
  char pad4[0x25e - 4];
  u16 flags; // 0x25e
};

// from saga-pc legogame/hub.cpp (Indy_PrepareWhipSwing)
// FUNCTION: LEGOBATMAN 0x00412be0
i32 FUN_00412be0(Packet00411d90 *packet, Object00412f80 *object) {
  char *owner = (char *)object->owner;
  if (UAT(owner, 0x15d4, f32) <= 0.0f) {
    PathNode00411d90 *destination =
        &packet->path
             ->nodes[packet->connection->node_indices[packet->direction == 0]];
    if (UAT(owner, 0x9db, u8) == 0xf) {
      packet->movement_destination = destination->position;
      packet->movement_stopping_distance = 0.0f;
      UnkAISet((UnkAIResetView *)owner, (u32)destination, 0, 2);
      object->flags |= 0x2000;
      return 1;
    }
    if (FUN_0044c150((GameObject_s *)owner, (TeleportNodeView *)destination, 0,
                     0) != 0)
      return 1;
    packet->movement_destination =
        packet->path->nodes[packet->connection->node_indices[packet->direction]]
            .position;
    packet->movement_stopping_distance = 0.0f;
    UAT(UAT(owner, 0x112c, char *), 4, u32) |= g_unk0095f730;
    UAT(UAT(owner, 0x112c, char *), 8, u32) |= g_unk0095f730;
    GameObjectSetCanUse((GameObject_s *)owner, 0, 3, 1, 0.0f);
    object->flags |= 0x2000;
    return 1;
  } else {
    packet->movement_destination = UAT(object, 0x5c, nuvec_s);
    packet->movement_stopping_distance = 0.0f;
    object->flags |= 0x2000;
    return 1;
  }
}

// FUNCTION: LEGOBATMAN 0x00412da0
i32 FUN_00412da0(AISYS_s *system, Packet00411d90 *packet,
                 Object00412f80 *object) {
  char *owner = (char *)object->owner;
  if (UAT(owner, 0x9db, u8) == 0xf) {
    char *node = UAT(owner, 0x418, char *);
    UAT(owner, 0x394, nuvec_s) = *(nuvec_s *)(node + 4);
    UAT(owner, 0x3a0, f32) = 0.0f;
    object->flags |= 0x4000;
    return 1;
  }
  UAT(owner, 0x15d4, f32) = 1.0f;
  u32 flags = UAT(owner, 0x48c, u32);
  UAT(owner, 0x15cb, u8) = 1;
  UAT(owner, 0x48c, u32) = flags & ~0x10;
  AISysGetCharacterPathPos(system, owner, owner + 0x290, 0xff, 1);
  UAT(owner, 0x48c, u32) = flags;
  UnkAIReset((UnkAIResetView *)owner);
  return 0;
}

// from saga-pc legogame/hub.cpp (Indy_PrepareBigJump)
// FUNCTION: LEGOBATMAN 0x00412e60
i32 FUN_00412e60(Packet00411d90 *packet, Object00412f80 *object) {
  char *owner = (char *)object->owner;
  PathNode00411d90 *destination =
      &packet->path
           ->nodes[packet->connection->node_indices[packet->direction == 0]];
  if ((packet->connection->traversal_flags[packet->direction] & 0x800) != 0) {
    packet->movement_destination =
        packet->path->nodes[packet->connection->node_indices[packet->direction]]
            .position;
    packet->flags |= 0x800000;
    packet->movement_stopping_distance = 0.0f;
    object->flags |= 0x2000;
    return 1;
  }
  if (FUN_0044c150((GameObject_s *)owner, (TeleportNodeView *)destination, 0,
                   0) != 0)
    return 1;
  StartBigJump((GameObject_s *)owner, &destination->position, 0, 0.5f, 1.0f, 0,
               0);
  UnkAISet((UnkAIResetView *)owner, (u32)destination, 0, 3);
  return 0;
}

// from saga-pc legogame/starwars_gameai.cpp (StarWars_MidSpecialMove_BigJump)
// FUNCTION: LEGOBATMAN 0x00412f80
i32 FUN_00412f80(void *system, void *packet, Object00412f80 *object) {
  Owner00412f80 *owner = object->owner;
  if (owner->context == 0x1f) {
    owner->launch_origin = *(nuvec_s *)(owner->node + 4);
    object->flags |= 0x4000;
    return 1;
  }
  UnkAIReset((UnkAIResetView *)owner);
  return 0;
}

// from saga-pc legogame/batman_gameai.cpp (Batman_PrepareGlide)
// FUNCTION: LEGOBATMAN 0x00412fe0
i32 FUN_00412fe0(Packet00411d90 *packet, Object00412f80 *object) {
  PathNode00411d90 *destination =
      &packet->path
           ->nodes[packet->connection->node_indices[packet->direction == 0]];
  char *owner = (char *)object->owner;
  if (FUN_0044c150((GameObject_s *)owner, (TeleportNodeView *)destination, 1,
                   0) != 0)
    return 1;
  if (UAT(owner, 0x9db, i8) != 0x44 && UAT(owner, 0x15d4, f32) <= 0.0f) {
    UnkAISet((UnkAIResetView *)owner, (u32)destination, 0, 4);
    object->flags |= 0x2000;
    return 1;
  }
  return 0;
}

// from saga-pc legogame/batman_gameai.cpp (Batman_MidSpecialMove_Glide)
// FUNCTION: LEGOBATMAN 0x00413080
i32 FUN_00413080(void *system, void *packet, Object00412f80 *object) {
  char *owner = (char *)object->owner;
  UAT(owner, 0x394, nuvec_s) = UAT(UAT(owner, 0x418, char *), 4, nuvec_s);
  UAT(owner, 0x3a0, f32) = 0.0f;
  object->flags |= 0x4000;
  UAT(owner, 0x1414, u32) |= 0x20000;
  if (UAT(owner, 0x15cb, u8) == 0) {
    if (UAT(owner, 0x9db, u8) == 0) {
      UAT(owner, 0x15cb, u8) = 1;
    } else {
      UAT(UAT(owner, 0x112c, char *), 8, u32) |= g_unk0095f728;
      return 1;
    }
  }
  if (UAT(owner, 0x9db, u8) == 0x44 ||
      (UAT(owner, 0x9db, u8) != 0 &&
       (UAT(owner, 0x24d, u8) != 0 ||
        UAT(owner, 0x60, f32) < UAT(UAT(owner, 0x418, char *), 0x18, f32)))) {
    UnkAIReset((UnkAIResetView *)owner);
    return 0;
  }
  return 1;
}

typedef struct climb_slot_s {   // size 0x20
  nuvec_s normal;               // 0x00
  f32 impact_x;                 // 0x0c
  f32 impact_z;                 // 0x10
  struct AIPATHCNX *connection; // 0x14
  struct AIPATH *path;          // 0x18
  u32 flags;                    // 0x1c
} CLIMB_SLOT;
typedef struct climb_system_s CLIMB_SYSTEM;
CLIMB_SLOT *FindClimbObject(CLIMB_SYSTEM *system, struct AIPATHCNX *connection);
// GLOBAL: LEGOBATMAN 0x00850fac
extern const f32 g_unk00850fac;

// from saga-pc legogame/hub.cpp (Indy_PrepareClimb)
// FUNCTION: LEGOBATMAN 0x00413160
i32 FUN_00413160(Packet00411d90 *packet, Object00412f80 *object) {
  char *owner = (char *)object->owner;
  CLIMB_SLOT *slot = UAT(owner, 0x15f8, CLIMB_SLOT *);
  if (slot == 0 || slot->connection != (struct AIPATHCNX *)packet->connection) {
    UAT(owner, 0x15f8, CLIMB_SLOT *) =
        FindClimbObject(UAT(WORLD_, 0x478c, CLIMB_SYSTEM *),
                        (struct AIPATHCNX *)packet->connection);
  }
  if (UAT(owner, 0x15f8, CLIMB_SLOT *) != 0) {
    PathNode00411d90 *destination =
        &packet->path
             ->nodes[packet->connection->node_indices[packet->direction == 0]];
    PathNode00411d90 *source =
        &packet->path
             ->nodes[packet->connection->node_indices[packet->direction]];
    if ((packet->connection->traversal_flags[packet->direction] & 0x200000) ==
        0) {
      if (FUN_0044c150((GameObject_s *)owner, (TeleportNodeView *)destination,
                       0, 0) != 0)
        return 1;
    }
    if ((packet->connection->traversal_flags[packet->direction] & 0x200000) !=
        0) {
      GameObjectSetCanUse((GameObject_s *)owner, 0, 0xb, 0, g_unk00850fac);
      if (UAT(owner, 0x9db, u8) != 0x43) {
        packet->movement_destination.x =
            UAT(owner, 0x15f8, CLIMB_SLOT *)->impact_x -
            UAT(owner, 0x15f8, CLIMB_SLOT *)->normal.x;
        packet->movement_destination.y = UAT(owner, 0x60, f32);
        packet->movement_destination.z =
            UAT(owner, 0x15f8, CLIMB_SLOT *)->impact_z -
            UAT(owner, 0x15f8, CLIMB_SLOT *)->normal.z;
        UAT(owner, 0x3a0, f32) = 0.0f;
        return 1;
      }
    } else {
      if (destination->position.y > source->position.y) {
        UnkAISet((UnkAIResetView *)owner, (u32)destination, (u32)source, 5);
      } else {
        if (UAT(owner, 0x24d, u8) != 0 &&
            UAT(owner, 0x60, f32) < source->min_height)
          return 0;
        UnkAISet((UnkAIResetView *)owner, (u32)destination, (u32)source, 6);
      }
    }
  }
  return 1;
}

static __inline i32 Stop413470(Packet00411d90 *packet, void *p2) {
  packet->movement_stopping_distance = 0.0f;
  UAT(p2, 0x25e, u16) |= 0x2000;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00413330
i32 FUN_00413330(void *system, Packet00411d90 *packet, Object00412f80 *object) {
  Owner00412f80 *owner = object->owner;
  if (owner->context == 0x1f && UAT(owner, 0x9d9, u8) == 1) {
    owner->launch_origin = *(nuvec_s *)(owner->node + 4);
    owner->launch_origin.y = owner->launch_origin.y -
                             (UAT(owner, 0x194, f32) - UAT(owner, 0x60, f32));
    object->flags |= 0x4000;
    return 1;
  }
  GameObjectSetCanUse(
      (GameObject_s *)owner,
      UAT(UAT(owner, 0x15d0, char *), 4 + (packet->direction == 0) * 4, void *),
      6, 0, 1.0f);
  UnkAIReset((UnkAIResetView *)owner);
  nuvec_s pos = UAT(owner, 0x80, nuvec_s);
  i32 angle;
  i32 hit = Ledge_AttachPoint(owner, WORLD_, &pos.x, 0, 0, &angle, 0, 0, 0);
  if (hit != 0)
    Ledge_AttachTo(owner, hit, &pos.x, angle);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00413470
i32 FUN_00413470(Packet00411d90 *packet, void *p2, void *p3) {
  char *go = UAT(p2, 0, char *);
  nuvec_s pos;
  if (UAT(go, 0x15d4, f32) <= g_unk00935990) {
    Connection00411d90 *connection = packet->connection;
    u8 dir = packet->direction;
    PathNode00411d90 *source =
        &packet->path->nodes[connection->node_indices[dir]];
    PathNode00411d90 *destination =
        &packet->path->nodes[connection->node_indices[dir == 0]];
    if (connection->traversal_flags[dir] & 0x800) {
      packet->movement_destination = source->position;
      packet->flags |= 0x800000;
      return Stop413470(packet, p2);
    }
    if (FUN_0044c150((GameObject_s *)go, (TeleportNodeView *)destination, 0,
                     FUN_00411890))
      return 1;
    if (UAT(go, 0x15d0, i32) != 0) {
      if (FUN_005e22c0((Unk5e22c0 *)go, 2) == 0)
        UAT(go, 0x15d0, i32) = 0;
    }
    if (UAT(go, 0x15d0, i32) == 0)
      UAT(go, 0x15d0, void *) =
          FUN_005e2220(UAT(WORLD_, 0x4784, Unk5e2220Table *), (Unk5e22c0 *)go,
                       UAT(go, 0x3ec, i32), UAT(go, 0x3f0, u8), 2, 0);
    if (UAT(go, 0x15d0, i32) != 0) {
      void *other = UAT(UAT(go, 0x15d0, char *),
                        4 + (packet->direction == 0) * 4, void *);
      if (UAT(go, 0x9db, i8) == g_unk0096048c &&
          (other == UAT(go, 0x9bc, void *) || other == 0)) {
        pos.x = UAT(go, 0x5c, f32);
        pos.y = UAT(go, 0x950, f32);
        pos.z = UAT(go, 0x64, f32);
        if (BugPitPosInCylinder((nuvec_s *)&pos, (BugPitCyl *)destination) != 0)
          return 0;
      }
      pos = destination->position;
      pos.y = pos.y - (UAT(go, 0x194, f32) - UAT(go, 0x60, f32));
      StartBigJump((GameObject_s *)go, &pos, 0, g_unk00935980, 1.0f, 0, 0);
      if (UAT(go, 0x9db, i8) == 0x1f) {
        if (other != 0) {
          UAT(go, 0x246, i16) = UAT(go, 0x58, i16) = UAT(go, 0x5a, i16) =
              UAT(other, 0x44, i16) + (i16)0x8000;
        }
        UnkAISet((UnkAIResetView *)go, (u32)destination, 0, 9);
        f32 d = g_unk0093598c != 0 ? NuVecDist(&source->position, &pos, 0)
                                   : NuVecDist((nuvec_s *)(go + 0x80), &pos, 0);
        if (g_unk00935984 > 0.0f) {
          d = NuFdiv(
              d, g_unk00935984 *
                     UAT(UAT(UAT(go, 0x54, char *), 0x24, char *), 0xb0, f32));
          UAT(go, 0x998, f32) = d;
          if (UAT(go, 0x998, f32) < g_unk00935988)
            UAT(go, 0x998, f32) = g_unk00935988;
        }
      }
    } else {
      return FUN_004121f0(packet, p2, p3);
    }
  }
  packet->movement_destination = *(nuvec_s *)((char *)p2 + 0x5c);
  return Stop413470(packet, p2);
}

// GLOBAL: LEGOBATMAN 0x00935994
extern i32 g_unk00935994;

// FUNCTION: LEGOBATMAN 0x00413830
i32 FUN_00413830(Packet00411d90 *packet, void *p2, void *p3) {
  char *go = UAT(p2, 0, char *);
  u32 flags = packet->connection->traversal_flags[packet->direction];
  if (flags & 0x27) {
    if (packet->capabilities & flags & 0x27) {
      if (g_unk00935994 != 0)
        return FUN_00413470(packet, p2, p3);
      return FUN_004121f0(packet, p2, p3);
    }
    return 1;
  }
  GameObjectSetCanUse((GameObject_s *)go, 0, 6, 0, 1.0f);
  PathNode00411d90 *destination =
      &packet->path
           ->nodes[packet->connection->node_indices[packet->direction == 0]];
  return FUN_0044c150((GameObject_s *)go, (TeleportNodeView *)destination, 0,
                      FUN_00411890) != 0;
}

// FUNCTION: LEGOBATMAN 0x00413910
i32 FUN_00413910(void *system, Packet00411d90 *packet, Object00412f80 *object) {
  char *owner = (char *)object->owner;
  char *zip = UAT(owner, 0x15f8, char *);
  if (zip != 0 && UAT(zip, 0x14, Connection00411d90 *) == packet->connection) {
    char *node = UAT(owner, 0x418, char *);
    if (UAT(owner, 0x194, f32) > UAT(node, 0x20, f32)) {
      UAT(UAT(owner, 0x112c, char *), 8, u32) |= g_unk0095f728;
      UnkAISet((UnkAIResetView *)owner, UAT(owner, 0x418, u32), 0, 0);
      return 1;
    }
    if (UAT(owner, 0x9db, u8) == 0x43) {
      packet->movement_destination.x = UAT(zip, 0xc, f32) - UAT(zip, 0, f32);
      packet->movement_destination.y = UAT(owner, 0x60, f32);
      char *zip2 = UAT(owner, 0x15f8, char *);
      packet->movement_destination.z = UAT(zip2, 0x10, f32) - UAT(zip2, 8, f32);
      UAT(owner, 0x3a0, f32) = 0.0f;
      return 1;
    }
    UAT(owner, 0x394, f32) = UAT(zip, 0xc, f32);
    UAT(owner, 0x398, f32) = UAT(node, 8, f32);
    UAT(owner, 0x39c, f32) = UAT(zip, 0x10, f32);
    UAT(owner, 0x3a0, f32) = 0.0f;
    return 1;
  }
  UnkAIReset((UnkAIResetView *)owner);
  return 0;
}

static __forceinline i32 BelowLimit00413a30(char *owner) {
  u8 b = UAT(owner, 0x24d, u8);
  return b != 0 &&
         UAT(owner, 0x60, f32) < UAT(UAT(owner, 0x15d8, char *), 0x18, f32);
}

// FUNCTION: LEGOBATMAN 0x00413a30
i32 FUN_00413a30(void *system, Packet00411d90 *packet, Object00412f80 *object) {
  char *owner = (char *)object->owner;
  char *zip = UAT(owner, 0x15f8, char *);
  if (zip != 0 && UAT(zip, 0x14, Connection00411d90 *) == packet->connection) {
    if (UAT(owner, 0x9db, u8) == 0x43) {
      packet->movement_destination.x = UAT(zip, 0xc, f32) + UAT(zip, 0, f32);
      packet->movement_destination.y = UAT(owner, 0x60, f32);
      char *zip2 = UAT(owner, 0x15f8, char *);
      packet->movement_destination.z = UAT(zip2, 0x10, f32) + UAT(zip2, 8, f32);
      packet->movement_stopping_distance = 0.0f;
      return 1;
    }
    if (BelowLimit00413a30(owner))
      goto reset;
    if (UAT(owner, 0x24d, u8) != 0) {
      UAT(owner, 0x394, nuvec_s) = *(nuvec_s *)(UAT(owner, 0x418, char *) + 4);
      UAT(owner, 0x3a0, f32) = 0.0f;
      return 1;
    }
    char *node = UAT(owner, 0x418, char *);
    UAT(owner, 0x394, f32) = UAT(zip, 0xc, f32);
    UAT(owner, 0x398, f32) = UAT(node, 8, f32);
    UAT(owner, 0x39c, f32) = UAT(zip, 0x10, f32);
    UAT(owner, 0x3a0, f32) = 0.0f;
    return 1;
  }
reset:
  UnkAIReset((UnkAIResetView *)owner);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00413b70
i32 Unk_00413b70(void) { return 0; }

// from saga-pc legogame/batman_gameai.cpp (Batman_PrepareGrapple)
// FUNCTION: LEGOBATMAN 0x00413b80
i32 FUN_00413b80(Packet00411d90 *packet, Object00412f80 *object) {
  char *owner = (char *)object->owner;
  PathNode00411d90 *source =
      &packet->path->nodes[packet->connection->node_indices[packet->direction]];
  PathNode00411d90 *destination =
      &packet->path
           ->nodes[packet->connection->node_indices[packet->direction == 0]];
  if (FUN_0044c150((GameObject_s *)owner, (TeleportNodeView *)destination, 0,
                   0) == 0) {
    object->flags |= 0x2000;
    if (UAT(owner, 0x9db, u8) != 0x46 && UAT(owner, 0x9db, u8) != 0x6b &&
        UAT(owner, 0x9db, u8) != 0x6c) {
      packet->movement_destination = source->position;
      packet->movement_stopping_distance = 0.0f;
      if (UAT(owner, 0x15d4, f32) <= 0.0f) {
        GameObjectSetCanUse((GameObject_s *)owner, 0, 1, 0x32, 0.0f);
        UAT(UAT(owner, 0x112c, char *), 4, u32) |= g_unk0095f730;
        UAT(UAT(owner, 0x112c, char *), 8, u32) |= g_unk0095f730;
      }
      return 0;
    }
    GameObjectSetCanUse((GameObject_s *)owner, UAT(owner, 0x9bc, void *), 1,
                        0x32, 0.0f);
    UnkAISet((UnkAIResetView *)owner, (u32)destination, (u32)source, 8);
    UAT(owner, 0x15d4, f32) = 1.0f;
    return 1;
  } else {
    return 1;
  }
}

// FUNCTION: LEGOBATMAN 0x00413cf0
i32 FUN_00413cf0(void *self, void *unused, void *p3) {
  char *go = UAT(p3, 0, char *);
  char *n =
      UAT(UAT(go, 0x3ec, char *), (UAT(go, 0x3f0, u8) == 0) + 0x10, u8) * 0x5c +
      UAT(UAT(go, 0x3e8, char *), 0x7c, char *);
  i8 t = UAT(go, 0x9db, i8);
  char *tg;
  char *p;
  char *c;
  f32 d1, d2;
  if (t == 0x46 || t == 0x6b || t == 0x6c) {
    GameObjectSetCanUse((GameObject_s *)go, UAT(go, 0x9bc, void *), 1, 0x32,
                        0.0f);
    if (NuSpecialExistsFn((nuhspecial_s *)(UAT(go, 0x9bc, char *) + 0x17c)) !=
        0) {
      p = UAT(go, 0x15d8, char *);
      c = go + 0x80;
      if (NuFabs(UAT(p, 8, f32) - UAT(n, 8, f32)) >
          UAT(p, 0x14, f32) + UAT(n, 0x14, f32)) {
        d1 = NuVecDistSqr((nuvec_s *)c, (nuvec_s *)(p + 4), 0);
        d2 = NuVecDistSqr((nuvec_s *)c, (nuvec_s *)(n + 4), 0);
      } else {
        d1 = NuVecXZDistSqr((nuvec_s *)c, (nuvec_s *)(p + 4), 0);
        d2 = NuVecXZDistSqr((nuvec_s *)c, (nuvec_s *)(n + 4), 0);
      }
      if (d1 > UAT(UAT(go, 0x15d8, char *), 0x14, f32) + 0.5 &&
          d2 > UAT(n, 0x14, f32) + 0.5) {
        UAT(go, 0x15cb, u8) = 1;
        UAT(UAT(go, 0x112c, char *), 4, u32) |= g_unk0095f730;
        UAT(go, 0x394, nuvec_s) = UAT(go, 0x5c, nuvec_s);
        UAT(go, 0x3a0, f32) = 0.0f;
        return 1;
      }
      if (UAT(go, 0x15cb, u8) == 0) {
        if (UAT(go, 0x15d4, f32) < 0.0f) {
          UnkAIReset((UnkAIResetView *)go);
          return 0;
        }
        UAT(UAT(go, 0x112c, char *), 4, u32) |= g_unk0095f730;
        UAT(go, 0x394, nuvec_s) = UAT(go, 0x5c, nuvec_s);
        UAT(go, 0x3a0, f32) = 0.0f;
        return 1;
      } else {
        UAT(go, 0x394, nuvec_s) = UAT(UAT(go, 0x418, char *), 4, nuvec_s);
        UAT(go, 0x3a0, f32) = 0.0f;
        UAT(UAT(go, 0x112c, char *), 8, u32) |= g_unk0095f728;
        UnkAISet((UnkAIResetView *)go, UAT(go, 0x418, u32), 0, 0);
        UAT(go, 0x15cb, u8) = 0;
        return 1;
      }
    } else {
      tg = UAT(go, 0x418, char *);
      if (UAT(tg, 8, f32) > UAT(UAT(go, 0x15d8, char *), 8, f32)) {
        if (FUN_005adb00((TechnoView_005adb00 *)go) != 0) {
          UAT(go, 0x394, nuvec_s) = UAT(UAT(go, 0x418, char *), 4, nuvec_s);
          UAT(go, 0x3a0, f32) = 0.0f;
          UAT(UAT(go, 0x112c, char *), 8, u32) |= g_unk0095f728;
          UnkAISet((UnkAIResetView *)go, UAT(go, 0x418, u32), 0, 0);
          return 1;
        } else {
          UAT(go, 0x15be, u8) = 1;
          UAT(go, 0x394, nuvec_s) = UAT(go, 0x5c, nuvec_s);
          UAT(go, 0x3a0, f32) = 0.0f;
          return 1;
        }
      } else if ((UAT(go, 0x1310, u32) & 0x400) != 0) {
        UAT(go, 0x394, nuvec_s) = UAT(UAT(go, 0x418, char *), 4, nuvec_s);
        UAT(go, 0x3a0, f32) = 0.0f;
        UAT(UAT(go, 0x112c, char *), 8, u32) |= g_unk0095f728;
        UnkAISet((UnkAIResetView *)go, UAT(go, 0x418, u32), 0, 0);
        return 1;
      } else {
        UAT(go, 0x15be, u8) = 2;
        UAT(go, 0x394, nuvec_s) = UAT(go, 0x5c, nuvec_s);
        UAT(go, 0x3a0, f32) = 0.0f;
        return 1;
      }
    }
  }
  UnkAIReset((UnkAIResetView *)go);
  return 0;
}

// from saga-pc legogame/starwars_gameai.cpp
// (StarWars_MidSpecialMove_StartJump)
// FUNCTION: LEGOBATMAN 0x004140a0
i32 FUN_004140a0(void *system, void *packet, Object00412f80 *object) {
  char *owner = (char *)object->owner;
  if (UAT(owner, 0x9db, i8) == 0) {
    UnkAISet((UnkAIResetView *)owner, UAT(owner, 0x418, u32), 0, 0);
    UAT(owner, 0x394, nuvec_s) = UAT(UAT(owner, 0x418, char *), 4, nuvec_s);
    UAT(owner, 0x3a0, f32) = 0.0f;
  } else {
    UAT(UAT(owner, 0x112c, char *), 8, u32) |= g_unk0095f728;
    object->flags |= 0x4000;
  }
  return 1;
}

// from saga-pc legogame/starwars_gameai.cpp (StarWars_PrepareObstacle)
// FUNCTION: LEGOBATMAN 0x00414140
i32 FUN_00414140(Packet00411d90 *packet, Object00412f80 *object) {
  i32 far_index;
  if (packet->path_distance > 0.5f) {
    far_index = 0;
  } else {
    far_index = 1;
  }
  PathNode00411d90 *near_node =
      &packet->path->nodes[packet->connection->node_indices[far_index == 0]];
  PathNode00411d90 *far_node =
      &packet->path->nodes[packet->connection->node_indices[far_index]];
  nuvec_s offset;
  offset.x = far_node->position.x - near_node->position.x;
  offset.y = 0.0f;
  offset.z = far_node->position.z - near_node->position.z;
  f32 radius = near_node->radius - packet->mover_height;
  if (radius < 0.0f) {
    radius = 0.0f;
  }
  NuVecScale(&offset, &offset,
             radius / packet->connection->horizontal_distance);
  NuVecAdd(&packet->movement_destination, &near_node->position, &offset);
  offset.x = UAT(packet, 0x16c, f32);
  offset.y = 0.0f;
  offset.z = 0.0f;
  NuVecRotateY(&offset, &offset, UAT(packet->connection, 0x12, i16));
  NuVecAdd(&packet->movement_destination, &packet->movement_destination,
           &offset);
  packet->movement_stopping_distance = 0.0f;
  f32 distance = NuVecXZDistSqr((nuvec_s *)((char *)object + 0x5c),
                                &packet->movement_destination, &offset);
  if (distance < ai_moveradius * ai_moveradius) {
    Connection00411d90 *current = packet->connection;
    i32 reset = 0;
    if (UAT(packet, 0x1d4, Connection00411d90 *) == current) {
      f32 edge = far_node->radius / current->horizontal_distance;
      if (far_index != 0) {
        if (UAT(packet, 0x1e0, f32) < 1.0f - edge) {
          reset = 1;
        }
      } else if (UAT(packet, 0x1e0, f32) > edge) {
        reset = 1;
      }
    }
    if (reset) {
      packet->path_connection_state = 0;
    } else {
      if (packet->direction == far_index) {
        return 0;
      }
      switch (packet->path_connection_state) {
      case 0:
        if (UAT(current, 0x16, u8) == 0) {
          packet->path_connection_state = 1;
        }
        break;
      case 1:
        if (UAT(current, 0x16, u8) != 0) {
          UnkAISet((UnkAIResetView *)object->owner, (u32)far_node, 0, 0);
        }
        break;
      }
    }
  } else {
    packet->path_connection_state = 0;
  }
  object->flags |= 0x2000;
  return 1;
}

// from saga-pc legogame/starwars_gameai.cpp (StarWars_PrepareHoverTube)
// FUNCTION: LEGOBATMAN 0x004143a0
i32 FUN_004143a0(Packet00411d90 *packet, Object00412f80 *object) {
  char *owner = (char *)object->owner;
  Connection00411d90 *connection = packet->connection;
  i32 from = connection->node_indices[packet->direction];
  i32 to = connection->node_indices[packet->direction == 0];
  PathNode00411d90 *target = &packet->path->nodes[to];
  packet->movement_destination = packet->path->nodes[from].position;
  packet->movement_stopping_distance = 0.0f;
  if ((connection->traversal_flags[packet->direction] & 0x200) == 0 &&
      (packet->path->inside_node_bits[to / 8] & (1 << (to % 8))) != 0) {
    if (FUN_0044c150((GameObject_s *)owner, (TeleportNodeView *)target, 0, 0) !=
        0)
      return 1;
    packet->path_connection_state = 0;
  } else {
    if (packet->path_connection_state != 0 &&
        FUN_0044c150((GameObject_s *)owner, (TeleportNodeView *)target, 0, 0) !=
            0)
      return 1;
    switch (packet->path_connection_state) {
    case 0:
      if (FUN_005e5a20((Unk5e5a20Obj *)owner) == 0)
        break;
      packet->path_connection_state = 1;
    case 1:
      if (FUN_005e5a20((Unk5e5a20Obj *)owner) != 0 &&
          !(UAT(owner, 0x17c, f32) >
                UAT(UAT(owner, 0x9bc, char *), 0x38, f32) &&
            UAT(owner, 0x6c, f32) > 0.0f))
        break;
      packet->path_connection_state = 2;
    case 2:
      packet->path_connection_state = 0;
      UnkAISet((UnkAIResetView *)owner, (u32)target, 0, 0);
      packet->movement_destination = target->position;
      packet->movement_stopping_distance = 0.0f;
      break;
    }
  }
  object->flags |= 0x2000;
  return 1;
}

void ReleaseTakeOver(GameObject_s *obj, i32 a);

// from saga-pc legogame/starwars_gameai.cpp (StarWars_PrepareTakeOverJump)
// FUNCTION: LEGOBATMAN 0x004145c0
i32 FUN_004145c0(Packet00411d90 *packet, Object00412f80 *object) {
  char *owner = (char *)object->owner;
  if (UAT(UAT(UAT(owner, 0x54, char *), 0x24, char *), 0x13c, u8) & 0x40) {
    GameObject_s *participant = UAT(owner, 0x1158, GameObject_s *);
    if (participant != 0) {
      PathNode00411d90 *destination =
          &packet->path->nodes[packet->connection
                                   ->node_indices[packet->direction == 0]];
      ReleaseTakeOver(participant, 1);
      StartBigJump(participant, &destination->position, 0, 0.5f, 1.0f, 0, 0);
      UnkAISet((UnkAIResetView *)participant, (u32)destination, 0, 3);
    }
    return 1;
  }
  return 0;
}

struct Unk006be0e0Proc;
i32 AIScriptSetBaseScriptStateByName(Unk006be0e0Proc *processor, char *name);
// GLOBAL: LEGOBATMAN 0x009c600c
extern f32 drop_back_in_timer;
typedef i32 (*PrepareSpecialMoveFn00414670)(Packet00411d90 *, Object00412f80 *,
                                            i32);
struct PrepareSpecialMove00414670 {
  u32 capabilities;
  PrepareSpecialMoveFn00414670 prepare;
};
// GLOBAL: LEGOBATMAN 0x009359c0
extern PrepareSpecialMove00414670 g_unk009359c0[];

// from saga-pc legogame/starwars_gameai.cpp
// (StarWars_PreparingForSpecialMove)
// FUNCTION: LEGOBATMAN 0x00414670
i32 Batman_PreparingForSpecialMove(Packet00411d90 *packet,
                                   Object00412f80 *object, i32 checks) {
  char *owner = (char *)object->owner;
  u32 capabilities;
  PrepareSpecialMove00414670 *entry;

  if (packet->connection->traversal_flags[packet->direction] != 0 &&
      (packet->connection->traversal_flags[packet->direction] & 0x40000000) ==
          0) {
    capabilities = packet->connection->traversal_flags[packet->direction] &
                   packet->capabilities;
    if ((packet->connection->traversal_flags[packet->direction] & 0x8000) !=
            0 &&
        (UAT(UAT(UAT(owner, 0x54, char *), 0x24, char *), 0x13c, u8) & 0x40) ==
            0 &&
        UAT(owner, 0x13bc, void *) == 0 && UAT(owner, 0x9db, u8) != 0x3c &&
        (capabilities & 0xffff7fff) == 0) {
      AIScriptSetBaseScriptStateByName(UAT(object, 4, Unk006be0e0Proc *),
                                       "TakeOverJump");
      return 1;
    }
    if (capabilities != 0 &&
        (packet->connection->traversal_flags[packet->direction] & 0x98000000) ==
            0) {
      for (entry = g_unk009359c0; entry->prepare != 0; ++entry) {
        if ((entry->capabilities & capabilities) != 0) {
          if (entry->prepare(packet, object, checks) != 0)
            return 1;
          break;
        }
      }
    } else {
      packet->movement_destination = UAT(object, 0x5c, nuvec_s);
      packet->movement_stopping_distance = 0.0f;
      object->flags |= 0x2000;
      return 1;
    }
  }
  if ((packet->flags & 0x20000000) != 0 && (UAT(owner, 0x9ed, u8) & 2) == 0 &&
      drop_back_in_timer > 0.0f &&
      (packet->connection->traversal_flags[packet->direction] & 0xd8000000) ==
          0) {
    FUN_0044c150(
        (GameObject_s *)owner,
        (TeleportNodeView *)&packet->path
            ->nodes[packet->connection->node_indices[packet->direction == 0]],
        0, 0);
  }
  return 0;
}

extern f32 FRAMETIME;
typedef i32 (*MidSpecialMoveFn00414850)(void *, void *, Object00412f80 *);
// GLOBAL: LEGOBATMAN 0x00935998
extern MidSpecialMoveFn00414850 g_unk00935998[];

// from saga-pc legogame/batman_gameai.cpp (Batman_MidSpecialMove)
// FUNCTION: LEGOBATMAN 0x00414850
i32 FUN_00414850(void *system, void *packet, Object00412f80 *object) {
  char *owner = (char *)object->owner;
  UAT(owner, 0x15d4, f32) -= FRAMETIME;
  if (UAT(owner, 0x418, char *) != 0) {
    if (UAT(owner, 0x15ca, u8) != 4 &&
        FUN_0044c150((GameObject_s *)owner,
                     UAT(owner, 0x418, TeleportNodeView *), 0,
                     FUN_00411890) != 0) {
      UnkAIReset((UnkAIResetView *)owner);
    } else {
      MidSpecialMoveFn00414850 function = g_unk00935998[UAT(owner, 0x15ca, i8)];
      if (function != 0)
        return function(system, packet, object);
    }
  }
  return 0;
}

i32 NuRndrLine3d(void *vertices, i32 a, i32 b);

struct LineVertex004148f0 {
  nuvec_s position;
  nuvec_s normal;
  u32 colour;
  f32 u;
  f32 v;
};

// from saga-pc gameapi/aisysall.c (pathEditorDrawConnectionInfo, arrow part)
// FUNCTION: LEGOBATMAN 0x004148f0
void FUN_004148f0(nuvec_s *start, f32 size, nuvec_s *end, u32 flags,
                  u32 colour) {
  nuvec_s direction;
  f32 length;
  LineVertex004148f0 vertices[2];

  if (flags == 0)
    return;
  length = NuVecXZDist(end, start, &direction);
  if (length > 0.0f) {
    direction.x /= length;
    direction.z /= length;
  }
  vertices[0].position = *start;
  vertices[0].colour = colour;
  vertices[1].position = *end;
  vertices[1].colour = colour;
  NuRndrLine3d(vertices, 0, 0);
  NuVecScale(&vertices[0].position, &direction, size * 0.5);
  vertices[0].position.y = 0.0f;
  NuVecAdd(&vertices[0].position, &vertices[0].position, start);
  vertices[1].position = *start;
  vertices[1].position.x += size * direction.z * 0.5;
  vertices[1].position.z -= size * direction.x * 0.5;
  NuRndrLine3d(vertices, 0, 0);
  vertices[1].position = *start;
  vertices[1].position.x -= size * direction.z * 0.5;
  vertices[1].position.z += size * direction.x * 0.5;
  NuRndrLine3d(vertices, 0, 0);
  if (flags & 2) {
    nuvec_s centre = vertices[0].position;
    NuVecScale(&vertices[0].position, &direction, size);
    vertices[0].position.y = 0.0f;
    NuVecAdd(&vertices[0].position, &vertices[0].position, start);
    vertices[1].position = centre;
    vertices[1].position.x += size * direction.z * 0.5;
    vertices[1].position.z -= size * direction.x * 0.5;
    NuRndrLine3d(vertices, 0, 0);
    vertices[1].position = centre;
    vertices[1].position.x -= size * direction.z * 0.5;
    vertices[1].position.z += size * direction.x * 0.5;
    NuRndrLine3d(vertices, 0, 0);
  } else if (flags & 4) {
    nuvec_s centre = vertices[0].position;
    vertices[1].position = centre;
    vertices[1].position.x += size * direction.z * 0.25;
    vertices[1].position.z -= size * direction.x * 0.25;
    NuRndrLine3d(vertices, 0, 0);
    vertices[1].position = centre;
    vertices[1].position.x -= size * direction.z * 0.25;
    vertices[1].position.z += size * direction.x * 0.25;
    NuRndrLine3d(vertices, 0, 0);
  } else if (flags & 8) {
    nuvec_s centre = vertices[0].position;
    vertices[1].position = centre;
    vertices[1].position.x += size * direction.z * 0.25;
    vertices[1].position.z -= size * direction.x * 0.25;
    NuRndrLine3d(vertices, 0, 0);
    vertices[1].position = centre;
    vertices[1].position.x -= size * direction.z * 0.25;
    vertices[1].position.z += size * direction.x * 0.25;
    NuRndrLine3d(vertices, 0, 0);
  } else if (flags & 0x10) {
    nuvec_s centre = vertices[0].position;
    vertices[1].position = centre;
    vertices[1].position.x += size * direction.z * 0.25;
    vertices[1].position.z -= size * direction.x * 0.25;
    NuRndrLine3d(vertices, 0, 0);
    vertices[1].position = centre;
    vertices[1].position.x -= size * direction.z * 0.25;
    vertices[1].position.z += size * direction.x * 0.25;
    NuRndrLine3d(vertices, 0, 0);
  } else if (flags & 0x40) {
    nuvec_s centre = vertices[0].position;
    vertices[1].position = centre;
    vertices[1].position.x += size * direction.z * 0.25;
    vertices[1].position.z -= size * direction.x * (f64)0.15f;
    NuRndrLine3d(vertices, 0, 0);
    vertices[1].position = centre;
    vertices[1].position.x -= size * direction.z * 0.25;
    vertices[1].position.z += size * direction.x * (f64)0.15f;
    NuRndrLine3d(vertices, 0, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x00414f80
void BuildObjectStateFlags(void *obj) {
  void *s = UAT(obj, 0x54, void *);
  void *d = UAT(obj, 0x50, void *);
  UAT(obj, 0x48c, u32) = UAT(s, 0x40, u32) | 0x22000040;
  if (UAT(UAT(d, 0xc, void *), 0x220, i32) != 0 &&
      UAT(UAT(d, 0xc, void *), 0x224, i32) != 0) {
    if (UAT(UAT(s, 0x24, void *), 0x13c, u32) & 0x80000)
      UAT(obj, 0x48c, u32) |= 0x40000;
    else
      UAT(obj, 0x48c, u32) |= 0x80000;
  }
  void *c = UAT(d, 0xc, void *);
  if (UAT(c, 0x228, i32) != 0 && UAT(c, 0x22c, i32) != 0 &&
      UAT(c, 0x230, i32) != 0)
    UAT(obj, 0x48c, u32) |= 0x400000;
  if (UAT(UAT(d, 0xc, void *), 0x338, i32) != 0)
    UAT(obj, 0x48c, u32) |= 0x100000;
  if (UAT(UAT(d, 0xc, void *), 0x18, i32) != 0)
    UAT(obj, 0x48c, u32) |= 1;
  if (UAT(UAT(s, 0x24, void *), 0x13c, u32) & 0x400000)
    UAT(obj, 0x48c, u32) |= 0x20;
  if (UAT(UAT(s, 0x24, void *), 0x13c, u32) & 0x40000000)
    UAT(obj, 0x48c, u32) |= 2;
  void *p = UAT(obj, 0x1144, void *);
  if (p != 0)
    UAT(obj, 0x48c, u32) |= UAT(p, 0x44, u32);
  if (UAT(UAT(s, 0x24, void *), 0x144, u32) & 0x40000)
    UAT(obj, 0x48c, u32) |= 4;
  u32 f = UAT(obj, 0x1f8, u32);
  if (f & 1)
    UAT(obj, 0x48c, u32) |= 0x100;
  else if (!(f & 4))
    UAT(obj, 0x48c, u32) |= 0x80;
  UAT(obj, 0x48c, u32) |= 0x1000;
  if (UAT(s, 4, u32) & 0x40000) {
    u32 g = UAT(obj, 0x48c, u32);
    g |= 0x10;
    UAT(obj, 0x48c, u32) = g;
  }
  if (UAT(s, 4, u32) & 0x100000)
    UAT(obj, 0x48c, u32) |= 8;
  if (UAT(s, 4, u32) & 0x2000)
    UAT(obj, 0x48c, u32) |= 0x10000;
  if ((UAT(s, 4, u8) & 0x88) != 0 ||
      (UAT(UAT(s, 0x24, void *), 0x13c, u8) & 0x40) != 0)
    UAT(obj, 0x48c, u32) |= 0x8000;
  if (UAT(obj, 0x24c, u8) != 0xff)
    UAT(obj, 0x48c, u32) |= 0x20000;
  if (UAT(UAT(s, 0x24, void *), 0x13c, u32) & 0x4000000)
    UAT(obj, 0x48c, u32) |= 0x800000;
  u16 idx = DAT_009618fc;
  if ((short)idx != -1 && UAT(UAT(d, 0xc, void *), (short)idx * 4, i32) != 0)
    UAT(obj, 0x48c, u32) |= 0x1000000;
}

i32 RotDiff(u16 current, u16 target);
void *FUN_005e2180(void *t, void *id, u8 b, i32 c, u8 d);
// GLOBAL: LEGOBATMAN 0x008515ec
extern const f32 g_unk008515ec;
// GLOBAL: LEGOBATMAN 0x00851344
extern const f32 g_unk00851344;

// FUNCTION: LEGOBATMAN 0x004151c0
void FUN_004151c0(void *ent) {
  u8 *grp;
  if (ent != 0 && UAT(ent, 0x2bf8, void *) != 0 &&
      (grp = UAT(UAT(ent, 0x2bf8, void *), 0x21c, u8 *)) != 0) {
    for (i32 gi = 0; gi < UAT(UAT(ent, 0x2bf8, void *), 0x21c, u8 *)[0]; gi++) {
      void *o = UAT(UAT(UAT(UAT(ent, 0x2bf8, void *), 0x21c, u8 *), 4, void *),
                    gi * 4, void *);
      if (o != 0) {
        u8 *e = UAT(o, 0x80, u8 *);
        for (i32 k = 0; k < UAT(o, 0x12, u16); k++, e += 0x28) {
          for (u16 j = 0; j < 2; j++) {
            if ((UAT(e, j * 4, u32) & 0x1000000) != 0) {
              j = 0xff;
              i32 flag = 0;
              char *b = UAT(o, 0x7c, char *) + e[0x10] * 0x5c;
              char *a = UAT(o, 0x7c, char *) + e[0x11] * 0x5c;
              nuvec_s pos;
              nuvec_s mx;
              nuvec_s mn;
              i32 out;
              pos.x = (UAT(a, 4, f32) + UAT(b, 4, f32)) * 0.5;
              pos.y = (UAT(a, 8, f32) + UAT(b, 8, f32)) * 0.5;
              pos.z = (UAT(a, 0xc, f32) + UAT(b, 0xc, f32)) * 0.5;
              mn.x = -1000000000.0f;
              mn.y = (UAT(a, 0x18, f32) + UAT(b, 0x18, f32)) * 0.5;
              mn.z = -1000000000.0f;
              mx.x = 1000000000.0f;
              mx.y = (UAT(a, 0x20, f32) + UAT(b, 0x20, f32)) * 0.5;
              mx.z = 1000000000.0f;
              if (Ledge_AttachPoint(0, ent, &pos.x, &mn.x, &mx.x, &out, 0, 0,
                                    0) != 0 &&
                  RotDiff(UAT(e, 0x12, u16), out) < 0)
                flag = 1;
              pos = UAT(b, 4, nuvec_s);
              mn.y = UAT(b, 0x18, f32);
              mx.y = UAT(b, 0x20, f32);
              i32 r1 = Ledge_AttachPoint(0, ent, &pos.x, &mn.x, &mx.x, &out, 0,
                                         0, 0);
              pos = UAT(a, 4, nuvec_s);
              mn.y = UAT(a, 0x18, f32);
              mx.y = UAT(a, 0x20, f32);
              i32 r2 = Ledge_AttachPoint(0, ent, &pos.x, &mn.x, &mx.x, &out, 0,
                                         0, 0);
              void *n = FUN_005e2180(UAT(ent, 0x4784, void *), e, 0xff, r1, 2);
              if (n != 0) {
                UAT(n, 0xe, u8) = flag;
                UAT(n, 8, i32) = r2;
              }
            }
          }
        }
      }
    }
  }
}

extern u32 LEGO_AIPATHCNX_VARIANT_FLAG0, LEGO_AIPATHCNX_VARIANT_FLAG1;
extern u32 LEGO_AIPATHCNX_BLOCKAGE, LEGO_AIPATHCNX_WALLSHUFFLE;
extern u32 LEGO_AIPATHCNX_JUMP, LEGO_AIPATHCNX_FORGOODIES,
    LEGO_AIPATHCNX_FORBADDIES;
extern u32 LEGO_AIPATHCNX_BIGJUMP, LEGO_AIPATHCNX_REQUIRESPERMISSION;
extern u32 LEGO_AIPATHCNX_NO_DESTINATION_CHECK, LEGO_AIPATHCNX_JUMP_NOW;
extern u32 LEGO_AIPATHCNX_DONT_JUMP_NOW, LEGO_AIPATHCNX_UNK1000000,
    LEGO_AIPATHCNX_UNK8, LEGO_AIPATHCNX_UNK2000000;
extern u32 g_unkac74ec;
void AISysClearAllPathCnxTypes(void);
void AISysRegisterDefaultPathCnxTypes(void);
void AISysRegisterPathCnxType(char *name, char *short_name, u32 connection_flag,
                              void *context, u32 flags);
void SetUnk00ad6954(i32 v);
void SetUnk00ad6958(i32 v);
void Batman_PathCnxCallback(void);
void Batman_MidSpecialMove(void);

// FUNCTION: LEGOBATMAN 0x004154e0
void Batman_GameAISysInit(void) {
  AISysClearAllPathCnxTypes();
  AISysRegisterDefaultPathCnxTypes();
  AISysRegisterPathCnxType("Link With Jump", "Jump", 0x1,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Link With Combat Roll", "CombatRoll", 0x2,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Link With Super Jump", "SuperJump", 0x20,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Link Bat Glide", "BatGlide", 0x4,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Link Grapple", "Grapple", 0x8,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Link Use Hatch", "UseHatch", 0x10,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Link HoverTube", "HoverTube", 0x40,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Link BigJump", "BigJump", 0x1000,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("NoDestinationCheck", "NoDestCheck", 0x200,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("JumpNow", "JumpNow", 0x400,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("DontJumpNow", "DontJumpNow", 0x800,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("For Goodies", "ForGoodies", 0x80,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("For Baddies", "ForBaddies", 0x100,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Requires Permission", "ReqPermission", 0x2000,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Link Blockage", "Blockage", 0x4000,
                           (void *)Batman_PathCnxCallback, 1);
  AISysRegisterPathCnxType("TakeOver Jump Link", "TakeOver", 0x8000,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Vehicle Only", "Vehicle", 0x10000,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Party Only", "Party", 0x20000,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Tightrope (Robin)", "TightropeRobin", 0x40000,
                           (void *)Batman_PathCnxCallback, 1);
  AISysRegisterPathCnxType("Tightrope (Batman)", "TightropeBatman", 0x80000,
                           (void *)Batman_PathCnxCallback, 1);
  AISysRegisterPathCnxType("Link with Climb", "Climb", 0x100000,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Link with Magnet", "MagnetClimb", 0x200000,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("WallShuffle", "WallShuffle", 0x400000,
                           (void *)Batman_PathCnxCallback, 1);
  AISysRegisterPathCnxType("HazardProtection", "HazardProtection", 0x800000,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("LedgeMove", "LedgeMove", 0x1000000,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("DontToggle", "DontToggle", 0x2000000,
                           (void *)Batman_PathCnxCallback, 0);
  LEGO_AIPATHCNX_BLOCKAGE = 0x4000;
  LEGO_AIPATHCNX_WALLSHUFFLE = 0x400000;
  LEGO_AIPATHCNX_VARIANT_FLAG0 = 0x100000;
  LEGO_AIPATHCNX_VARIANT_FLAG1 = 0x200000;
  LEGO_AIPATHCNX_JUMP = 1;
  LEGO_AIPATHCNX_FORGOODIES = 0x80;
  LEGO_AIPATHCNX_FORBADDIES = 0x100;
  LEGO_AIPATHCNX_BIGJUMP = 0x1000;
  LEGO_AIPATHCNX_REQUIRESPERMISSION = 0x2000;
  LEGO_AIPATHCNX_NO_DESTINATION_CHECK = 0x200;
  LEGO_AIPATHCNX_JUMP_NOW = 0x400;
  LEGO_AIPATHCNX_DONT_JUMP_NOW = 0x800;
  LEGO_AIPATHCNX_UNK1000000 = 0x1000000;
  LEGO_AIPATHCNX_UNK8 = 8;
  LEGO_AIPATHCNX_UNK2000000 = 0x2000000;
  SetUnk00ad6954((i32)Batman_PreparingForSpecialMove);
  SetUnk00ad6958((i32)Batman_MidSpecialMove);
  g_unkac74ec = 0x402653;
}
