// gameapi/unk_00674d10.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include <stddef.h>

// FUNCTION: LEGOBATMAN 0x00674d10
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00674d10(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct IdEntry16 {
  char pad0[6];
  short id;
  char pad8[8];
};
struct IdListOwner {
  char pad0[0x47e8];
  int count;
  IdEntry16 *entries;
};

struct IdListInit {
  char pad0[0x104];
  unsigned int pos;
  char pad108[0x47e0 - 0x108];
  int f47e0;
  char *buf47e4;
  int f47e8;
  char *buf47ec;
};

// FUNCTION: LEGOBATMAN 0x00674d30
int Unk_InitIdList(IdListInit *o) {
  if (o == 0)
    return 0;
  o->pos = (o->pos + 3) & ~3;
  o->buf47e4 = (char *)o->pos;
  o->pos += 0x780;
  o->f47e0 = 0;
  memset(o->buf47e4, 0, 0x780);
  o->pos = (o->pos + 0xf) & ~0xf;
  o->buf47ec = (char *)o->pos;
  o->pos = (o->pos + 0x603) & ~3;
  o->f47e8 = 0;
  memset(o->buf47ec, 0, 0x600);
  return 1;
}

struct SpecialSfxEvent { // size 0x10
  f32 previous_frame;    // 0x00
  union {
    u8 flags; // 0x04
    struct {
      u8 playing : 1;
      u8 looping : 1;
      u8 forward : 1;
      u8 backward : 1;
      u8 on_visible : 1;
    };
  };
  char pad5;
  i16 sfx_id;            // 0x06
  f32 trigger_frame;     // 0x08
  SpecialSfxEvent *next; // 0x0c
};
struct SpecialSfxEntry { // size 0x14
  u8 type : 4;           // 0x00
  char pad1;
  i8 event_count;          // 0x02
  u8 animation_playing;    // 0x03
  nuhspecial_s special;    // 0x04
  SpecialSfxEvent *events; // 0x10
};
struct SpecialSfxWorld {
  char pad0[0x140];
  nugscn_s *current_gscn; // 0x140
  char pad144[0x47e0 - 0x144];
  i32 count;                // 0x47e0
  SpecialSfxEntry *entries; // 0x47e4
  i32 event_count;          // 0x47e8
  SpecialSfxEvent *events;  // 0x47ec
};

extern "C" void EdFileSetMedia(i32 media);
extern "C" i32 EdFileOpen(char *filepath, i32 mode);
extern "C" i32 EdFileClose(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" f32 EdFileReadFloat(void);
extern "C" i32 EdFileReadInt(void);
extern "C" i16 EdFileReadShort(void);
extern "C" char EdFileReadChar(void);
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 flags);
i32 GetSfxId(const char *name);
i32 IsSfxLooping(i32 id);

// FUNCTION: LEGOBATMAN 0x00674dc0
void Unk_00674dc0(void) {}

struct PortalRefOut;
struct RiaScene;
struct WORLDINFO_s;
void NuGScnGetSpecial(PortalRefOut *out, RiaScene *scene, i32 idx);
extern WORLDINFO_s *g_unk00960894;

// FUNCTION: LEGOBATMAN 0x00674dd0
i32 SpecialSfxLoad(char *path, SpecialSfxWorld *world) {
  i32 version;
  i32 count;
  i32 i;
  i32 j;
  char name[64];
  i32 length;
  SpecialSfxEntry *entry;
  SpecialSfxEvent *event;
  SpecialSfxEvent *previous;

  if (world == NULL)
    return 0;
  EdFileSetMedia(1);
  if (EdFileOpen(path, 0) == 0)
    return 0;
  version = EdFileReadInt();
  if (version > 3) {
    EdFileClose();
    return 0;
  }
  count = EdFileReadInt();
  if (count > 96)
    count = 96;
  EdFileReadInt();
  world->count = 0;
  for (i = 0; i < count; ++i) {
    entry = &world->entries[i];
    length = EdFileReadShort();
    EdFileRead(name, length);
    name[length] = 0;
    NuSpecialFind(world->current_gscn, &entry->special, name, 1);
    entry->event_count = EdFileReadChar();
    if (version >= 2)
      entry->type = EdFileReadChar();
    ++world->count;
  }
  event = world->events;
  for (i = 0; i < count; ++i) {
    entry = &world->entries[i];
    for (j = 0; j < entry->event_count; ++j, ++event) {
      length = EdFileReadShort();
      EdFileRead(name, length);
      name[length] = 0;
      event->sfx_id = (i16)GetSfxId(name);
      event->flags = EdFileReadChar();
      event->looping = IsSfxLooping(event->sfx_id);
      event->trigger_frame = EdFileReadFloat();
      event->previous_frame = EdFileReadFloat();
      ++world->event_count;
    }
  }
  event = world->events;
  for (i = 0; i < world->count; ++i) {
    entry = &world->entries[i];
    entry->events = event;
    previous = event;
    if (event == world->events + world->event_count) {
      event = NULL;
    } else {
      ++event;
    }
    for (j = 0; j < entry->event_count - 1; ++j) {
      previous->next = event;
      previous = event;
      ++event;
    }
    if (previous != NULL)
      previous->next = NULL;
  }
  EdFileClose();
  return 1;
}

struct nuinstanim_s;
typedef struct nuinstanim_s NUINSTANIM;
struct SpecialSfxInstAnim {
  char pad0[0x4c];
  f32 ltime;      // 0x4c
  u8 playing : 1; // 0x50
  char pad51[0x5c - 0x51];
  u16 animation_index; // 0x5c
};
struct SpecialSfxScene {
  char pad0[0x54];
  void **instance_animation_data; // 0x54
};

int NuSpecialExistsFn(nuhspecial_s *sp);
int NuSpecialGetVisibilityFn(nuhspecial_s *sp);
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
i32 GetAnimDirection(NUINSTANIM *animation);
extern "C" float NuAnimEndFrame_0070b990(void *animation_data);
void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32);

#define SPECIALSFX_WORLD ((SpecialSfxWorld *)g_unk00960894)

// FUNCTION: LEGOBATMAN 0x00675030
i32 FUN_00675030(i32 special_index) {
  nuhspecial_s special;
  SpecialSfxEntry *entry;

  if (SPECIALSFX_WORLD->count < 96) {
    NuGScnGetSpecial((PortalRefOut *)&special,
                     (RiaScene *)SPECIALSFX_WORLD->current_gscn, special_index);
    if (NuSpecialExistsFn(&special) != 0) {
      entry = &SPECIALSFX_WORLD->entries[SPECIALSFX_WORLD->count];
      entry->type = 0;
      entry->special = special;
      entry->events = NULL;
      entry->event_count = 0;
      return ++SPECIALSFX_WORLD->count;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x006750d0
void UpdateSpecialSfx(SpecialSfxWorld *world) {
  i32 i;
  i32 j;
  i32 direction;
  i32 play;
  SpecialSfxEntry *entry;
  SpecialSfxEvent *event;
  SpecialSfxInstAnim *animation;
  nuvec_s *position = NULL;
  f32 end_frame;
  f32 frame;

  for (i = 0; i < world->count; ++i) {
    entry = &world->entries[i];
    event = entry->events;
    if (NuSpecialExistsFn(&entry->special) == 0)
      continue;
    animation = (SpecialSfxInstAnim *)NuSpecialGetInstAnim(&entry->special);
    if (animation == NULL) {
      position = NuSpecialGetDrawPos(&entry->special);
      i32 visible = NuSpecialGetVisibilityFn(&entry->special);
      for (j = 0; j < entry->event_count; ++j) {
        if (event != NULL) {
          if (event->on_visible) {
            if (!visible)
              goto next;
          } else if (visible) {
            goto next;
          }
          GameAudio_PlaySfxById(event->sfx_id, position, 0, 0);
        }
      next:
        event = event->next;
      }
      continue;
    }
    if (((SpecialSfxScene *)entry->special.scene)
            ->instance_animation_data[animation->animation_index] == NULL)
      continue;
    if (NuSpecialGetVisibilityFn(&entry->special) == 0)
      continue;
    end_frame = NuAnimEndFrame_0070b990(
        ((SpecialSfxScene *)entry->special.scene)
            ->instance_animation_data[animation->animation_index]);
    frame = animation->ltime;
    if (!animation->playing && entry->animation_playing == 0) {
      for (j = 0; j < entry->event_count; ++j) {
        if (event != NULL) {
          event->playing = 0;
          if (!event->looping && frame < end_frame)
            event->previous_frame = 0.0f;
        }
        event = event->next;
      }
      entry->animation_playing = 0;
      continue;
    }
    position = NuSpecialGetDrawPos(&entry->special);
    direction = GetAnimDirection((NUINSTANIM *)animation);
    for (j = 0; j < entry->event_count; ++j) {
      if (event != NULL) {
        play = 0;
        if (event->looping) {
          if ((direction == 0 && event->forward) ||
              (direction == 1 && event->backward) ||
              (event->forward && event->backward)) {
            if (event->trigger_frame <= frame && frame <= event->previous_frame)
              play = 1;
          }
        } else if (event->forward && event->backward) {
          if ((event->previous_frame < event->trigger_frame &&
               event->trigger_frame <= frame) ||
              (event->previous_frame > event->trigger_frame &&
               frame <= event->trigger_frame))
            play = 1;
        } else if (event->forward) {
          if ((event->previous_frame < event->trigger_frame &&
               event->trigger_frame <= frame) ||
              (event->previous_frame == 0.0f && event->trigger_frame == 1.0f))
            play = 1;
        } else if (event->backward) {
          if ((event->previous_frame > event->trigger_frame &&
               frame <= event->trigger_frame) ||
              (event->previous_frame == end_frame &&
               event->trigger_frame == end_frame))
            play = 1;
        }
        if (play != 0)
          GameAudio_PlaySfxById(event->sfx_id, position, 0, 0);
        if (!event->looping)
          event->previous_frame = frame;
      }
      event = event->next;
    }
    entry->animation_playing = animation->playing;
  }
}

// FUNCTION: LEGOBATMAN 0x006753d0
void Unk_CollectEntryIds(int *out, int *out_count, IdListOwner *owner) {
  if (owner != 0 && owner->count > 0) {
    for (int i = 0; i < owner->count; i++) {
      int id = owner->entries[i].id;
      if (id != -1) {
        out[*out_count] = id;
        (*out_count)++;
      }
    }
  }
}
