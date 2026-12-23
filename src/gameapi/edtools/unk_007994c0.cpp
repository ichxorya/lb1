// gameapi/edtools, file unknown: EdRef::GetMemberObject (saga
// edtoolsall.cpp), between edstring.cpp and edspecial.cpp.

#include "../../nu2api/nucore/common.h"
#include "edref_unk.h"

#include <string.h>

#include "../../nu2api/nu3d/nuhspecial.h"
#include "../../nu2api/nucore/nustring.h"
#include "../../nu2api/numath/nuvec.h"

#include "../../nu2api/numath/nufloat.h"
#include "../../nu2api/numath/numtx.h"
#include "../../nu2api/numath/numtx_inline_unk.h"
#include "../gameapi_types.h"
#include "edtools_types.h"
#include <stddef.h>

// TCS layout, from saga-pc editor/edlevelall.cpp

struct EdClass;
struct numtx_s;
// GLOBAL: LEGOBATMAN 0x00969630
extern f32 g_unk00969630[16];

// LB1 view of the editor object-class interface (saga EdClassInterface).
class EdClassInterface {
public:
  virtual ~EdClassInterface();
  virtual void ClearLevel(i32);
  virtual void Flush() = 0;
  virtual i32 GetNumObjects() = 0;
  virtual void *GetNextObject(void *object, i32 (*filter)(void *));
  virtual void *GetNextObject(void *object) = 0;
  EdClass *object_class; // 0x4
};

// LB1 editor object class; only the interface pointer is evidenced here.
struct EdClass { // size 0x28
  u8 unknown_00[0x24];
  EdClassInterface *object_interface; // 0x24
};

// The two render slots of the interface (vtable offsets 0x34 and 0x38).
struct EdClassRenderSlots {
  virtual void unknown_slot0();
  virtual void unknown_slot1();
  virtual void unknown_slot2();
  virtual void unknown_slot3();
  virtual void unknown_slot4();
  virtual void unknown_slot5();
  virtual void unknown_slot6();
  virtual void unknown_slot7();
  virtual void unknown_slot8();
  virtual void unknown_slot9();
  virtual void unknown_slot10();
  virtual void unknown_slot11();
  virtual void unknown_slot12();
  virtual void Render(void *object, i32 flags);
  virtual void Unk_Slot14(void *object, i32 flags);
};

struct EdObjectNotifier {
  virtual void NotifyCreateObject(void *object, EdClass *object_class,
                                  void *source, i32 index, i32 context,
                                  i32 flags) = 0;
  virtual void NotifyDestroyObject(void *object, EdClass *object_class,
                                   i32 index, i32 flags) = 0;
  virtual void NotifyDefunctObject(void *object, EdClass *object_class,
                                   i32 flags) = 0;
  virtual void NotifyReviveObject(void *object, EdClass *object_class,
                                  i32 flags) = 0;
};

struct EdRegistryNameMapping {
  char *source;
  char *destination;
};

// LB1 view of the editor registry: tables of (pointer, count); only offsets
// used by the ported functions are evidenced.
struct EdRegistry {
  i32 initialised; // 0x0
  u32 unknown_04[4];
  u8 *table_14;                    // 0x14, 0x20-byte entries, inline name
  u8 *table_18;                    // 0x18, 0x10-byte entries, name first
  u8 *table_1c;                    // 0x1c, 0x28-byte entries, name first
  EdRegistryNameMapping *mappings; // 0x20
  EdObjectNotifier **notifiers;    // 0x24
  u32 unknown_28;
  i32 table_14_capacity; // 0x2c
  i32 table_14_count;    // 0x30
  i32 table_18_cap;      // 0x34
  i32 table_18_count;    // 0x38
  i32 table_1c_cap;      // 0x3c
  i32 table_1c_count;    // 0x40
  i32 mapping_cap;       // 0x44
  i32 mapping_count;     // 0x48
  i32 notifier_cap;      // 0x4c
  i32 notifier_count;    // 0x50
  i32 AddTable14Name(char *name);
  u32 *AddTable1cEntry(u32 a, u32 *prev, u32 b, char *name);

  void Initialise(VARIPTR &buffer, VARIPTR &unused, i32 table_1c_capacity,
                  i32 table_18_capacity, i32 mapping_capacity,
                  i32 notifier_capacity, i32 table_14_capacity);
  char *MapName(char *name);
  i32 FindTable14Index(char *name);
  u8 *FindTable14Entry(char *name);
  i32 FindTable18Index(char *name);
  u8 *FindTable18Entry(char *name);
  i32 FindTable1cIndex(char *name);
  u8 *FindTable1cEntry(char *name);
  void NotifyCreateObject(void *object, EdClass *object_class, void *source,
                          i32 index, i32 context, i32 flags);
  void NotifyDestroyObject(void *object, EdClass *object_class, i32 index,
                           i32 flags);
  void NotifyDefunctObject(void *object, EdClass *object_class, i32 flags);
  void NotifyReviveObject(void *object, EdClass *object_class, i32 flags);
  EdClass *GetClass(i32 id) {
    if (id >= 0 && id < table_1c_count)
      return &((EdClass *)table_1c)[id];
    return 0;
  }
  void ClassIFaceRender(i32 class_id, void *object, i32 flags);
  void Unk_00799c00(i32 class_id, void *object, i32 flags);
};

// TCS layout, from saga-pc editor/edlevelall.h

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00799360
void SerialiseString(EdStream &stream, void *data, i32 count) {
  stream.SerialiseString(static_cast<char *>(data), count);
}

i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);
char *NuSpecialGetName(nuhspecial_s *sp);

struct Unk_007993a0_SceneSlot {
  nugscn_s *scene; // 0x00
  u8 unknown_04[0xa4];
};

// GLOBAL: LEGOBATMAN 0x02a126d8
extern i32 g_unk02a126d8;
// GLOBAL: LEGOBATMAN 0x02a1277c
extern Unk_007993a0_SceneSlot g_unk02a1277c[32];

static inline nugscn_s *Unk_007993a0_GetScene(i32 index) {
  if ((u32)index <= 31) {
    return g_unk02a1277c[index].scene;
  }
  return NULL;
}

// saga: SerialiseNuHSpecial
// FUNCTION: LEGOBATMAN 0x007993a0
void Unk_007993a0(EdStream &stream, void *data, i32) {
  nuhspecial_s *special = static_cast<nuhspecial_s *>(data);
  if (stream.mode == 2) {
    char *name = NuSpecialGetName(special);
    stream.SerialiseString(name, 0);
  }
  if (stream.mode == 1) {
    char name[128];
    stream.SerialiseString(name, 128);
    NuSpecialFind(NULL, special, name, 0);
    for (i32 index = 0; index < g_unk02a126d8; index++) {
      if (NuSpecialFind(Unk_007993a0_GetScene(index), special, name, 0)) {
        break;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00799470
void *EdClassInterface::GetNextObject(void *current, i32 (*filter)(void *)) {
  void *next = GetNextObject(current);
  while (next != NULL && filter(next) == 0) {
    next = GetNextObject(next);
  }
  return next;
}

// FUNCTION: LEGOBATMAN 0x007994c0
void *EdRef::GetMemberObject(void *object) {
  void *member = (u8 *)object + member_offset;
  if (member != 0) {
    if (attributes & 0x40000000)
      return *(void **)member;
    return member;
  }
  return 0;
}

// TCS layout, from saga-pc editor/edlevelall.h
class EdInputStream : public EdStream {
public:
  EdInputStream() { mode = 1; }

  EdInputStream(MemoryBuffer *buffer, MemoryBuffer *secondary);

  virtual ~EdInputStream() {}

  virtual i32 SerialiseString(char *text, i32 count);
  virtual i32 SerialiseString(char **text);
  virtual i32 SerialiseString(char **text, i32 count);

  void Unk_0079b120(i32, i32);
  i32 Unk_0079b130(i32, i32, i32);
};

// TCS layout, from saga-pc editor/edlevelall.h
class EditorSettings { // size 0xc
public:
  EditorSettings();
  virtual ~EditorSettings();
  void AddMenuItems(struct eduimenu_s *menu);
  void Serialise(EdStream &stream);
  f32 cursor_radius; // 0x4
  i32 snap_terrain;  // 0x8
};

// FUNCTION: LEGOBATMAN 0x007994e0
void __stdcall Unk_007994e0(i32 a, i32 b, i32 c, i32 d) {}

// FUNCTION: LEGOBATMAN 0x00799620
void EdRegistry::Initialise(VARIPTR &buffer, VARIPTR &, i32 table_1c_capacity,
                            i32 table_18_capacity, i32 mapping_capacity,
                            i32 notifier_capacity, i32 table_14_capacity) {
  if (table_14_capacity < 1)
    table_14_capacity = 1;
  this->table_14_capacity = table_14_capacity;
  table_18_cap = table_18_capacity;
  table_1c_cap = table_1c_capacity;
  mapping_cap = mapping_capacity;
  notifier_cap = notifier_capacity;
  table_14_count = 1;
  table_18_count = 0;
  table_1c_count = 0;
  mapping_count = 0;
  notifier_count = 0;
  table_14 = (u8 *)((buffer.addr + 15) & ~15);
  buffer.addr = (buffer.addr + 15) & ~15;
  buffer.addr += this->table_14_capacity * 0x20;
  memset(table_14, 0, this->table_14_capacity * 0x20);
  table_18 = (u8 *)((buffer.addr + 15) & ~15);
  buffer.addr = (buffer.addr + 15) & ~15;
  buffer.addr += table_18_cap * 0x10;
  memset(table_18, 0, table_18_cap * 0x10);
  table_1c = (u8 *)((buffer.addr + 15) & ~15);
  buffer.addr = (buffer.addr + 15) & ~15;
  buffer.addr += table_1c_cap * 0x28;
  memset(table_1c, 0, table_1c_cap * 0x28);
  mappings = (EdRegistryNameMapping *)((buffer.addr + 15) & ~15);
  buffer.addr = (buffer.addr + 15) & ~15;
  buffer.addr += mapping_cap * 8;
  memset(mappings, 0, mapping_cap * 8);
  notifiers = (EdObjectNotifier **)((buffer.addr + 15) & ~15);
  buffer.addr = (buffer.addr + 15) & ~15;
  buffer.addr += notifier_cap * 4;
  memset(notifiers, 0, notifier_cap * 4);
  initialised = 1;
}

struct Unk_00799780_s {
  u8 unk_00[0x38];
  i32 unk_38; // 0x38
  i32 unk_3c; // 0x3c
  i32 unk_40; // 0x40
  i32 unk_44; // 0x44
  i32 unk_48; // 0x48
  void Unk_00799780();
};

// FUNCTION: LEGOBATMAN 0x00799780
void Unk_00799780_s::Unk_00799780() {
  unk_38 = 0;
  unk_40 = 0;
  unk_48 = 0;
}

// FUNCTION: LEGOBATMAN 0x007997c0
i32 EdRegistry::AddTable14Name(char *name) {
  if (name == 0)
    return 0;
  i32 index = 1;
  while (index < table_14_count) {
    if (NuStrICmp((char *)(table_14 + index * 0x20), name) == 0)
      return index;
    index++;
  }
  index = table_14_count;
  table_14_count++;
  NuStrNCpy((char *)(table_14 + index * 0x20), name, 0x20);
  return index;
}

// FUNCTION: LEGOBATMAN 0x00799860
u32 *EdRegistry::AddTable1cEntry(u32 a, u32 *prev, u32 b, char *name) {
  i32 slot = table_1c_count;
  table_1c_count = slot + 1;
  u32 *entry = (u32 *)(table_1c + slot * 0x28);
  entry[0] = a;
  entry[9] = (u32)prev;
  entry[1] = b;
  entry[2] = AddTable14Name(name);
  if (prev != 0)
    prev[1] = (u32)entry;
  return entry;
}

// FUNCTION: LEGOBATMAN 0x007998e0
char *EdRegistry::MapName(char *name) {
  for (i32 index = 0; index < mapping_count; index++) {
    if (NuStrICmp(mappings[index].source, name) == 0) {
      return mappings[index].destination;
    }
  }
  return name;
}

// FUNCTION: LEGOBATMAN 0x00799930
i32 EdRegistry::FindTable14Index(char *name) {
  for (i32 index = 0; index < table_14_count; index++) {
    if (NuStrICmp((char *)(table_14 + index * 0x20), name) == 0) {
      return index;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00799980
u8 *EdRegistry::FindTable14Entry(char *name) {
  for (i32 index = 0; index < table_14_count; index++) {
    if (NuStrICmp((char *)(table_14 + index * 0x20), name) == 0) {
      return table_14 + index * 0x20;
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x007999f0
i32 EdRegistry::FindTable18Index(char *name) {
  for (i32 index = 0; index < table_18_count; index++) {
    if (NuStrICmp(*(char **)(table_18 + index * 0x10), name) == 0) {
      return index;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00799a40
u8 *EdRegistry::FindTable18Entry(char *name) {
  for (i32 index = 0; index < table_18_count; index++) {
    if (NuStrICmp(*(char **)(table_18 + index * 0x10), name) == 0) {
      return table_18 + index * 0x10;
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00799ab0
i32 EdRegistry::FindTable1cIndex(char *name) {
  for (i32 index = 0; index < table_1c_count; index++) {
    if (NuStrICmp(*(char **)(table_1c + index * 0x28), name) == 0) {
      return index;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00799b20
u8 *EdRegistry::FindTable1cEntry(char *name) {
  for (i32 index = 0; index < table_1c_count; index++) {
    if (NuStrICmp(*(char **)(table_1c + index * 0x28), name) == 0) {
      return table_1c + index * 0x28;
    }
  }
  return NULL;
}

// saga: EdRegistry::ClassIFaceRender
// FUNCTION: LEGOBATMAN 0x00799b90
void EdRegistry::ClassIFaceRender(i32 class_id, void *object, i32 flags) {
  EdClass *object_class = GetClass(class_id);
  if (object_class != NULL && object_class->object_interface != NULL) {
    ((EdClassRenderSlots *)object_class->object_interface)
        ->Render(object, flags);
  }
}

// FUNCTION: LEGOBATMAN 0x00799c00
void EdRegistry::Unk_00799c00(i32 class_id, void *object, i32 flags) {
  EdClass *object_class = GetClass(class_id);
  if (object_class != NULL && object_class->object_interface != NULL) {
    ((EdClassRenderSlots *)object_class->object_interface)
        ->Unk_Slot14(object, flags);
  }
}

// FUNCTION: LEGOBATMAN 0x00799c90
void EdRegistry::NotifyCreateObject(void *object, EdClass *object_class,
                                    void *source, i32 index, i32 context,
                                    i32 flags) {
  for (i32 i = 0; i < notifier_count; i++) {
    notifiers[i]->NotifyCreateObject(object, object_class, source, index,
                                     context, flags);
  }
}

// FUNCTION: LEGOBATMAN 0x00799ce0
void EdRegistry::NotifyDestroyObject(void *object, EdClass *object_class,
                                     i32 index, i32 flags) {
  for (i32 i = 0; i < notifier_count; i++) {
    notifiers[i]->NotifyDestroyObject(object, object_class, index, flags);
  }
}

// FUNCTION: LEGOBATMAN 0x00799d20
void EdRegistry::NotifyDefunctObject(void *object, EdClass *object_class,
                                     i32 flags) {
  for (i32 i = 0; i < notifier_count; i++) {
    notifiers[i]->NotifyDefunctObject(object, object_class, flags);
  }
}

// FUNCTION: LEGOBATMAN 0x00799d60
void EdRegistry::NotifyReviveObject(void *object, EdClass *object_class,
                                    i32 flags) {
  for (i32 i = 0; i < notifier_count; i++) {
    notifiers[i]->NotifyReviveObject(object, object_class, flags);
  }
}

// The LB1 stream keeps its flags at 0x20 (EdStreamUnk below).
struct EdStreamFlagsView {
  u8 unknown_00[0x20];
  i32 flags; // 0x20
};

// saga: EdStreamIncludesMember
// FUNCTION: LEGOBATMAN 0x00799da0
static i32 EdStreamIncludesMember(EdStreamFlagsView &stream, EdRef *member,
                                  i32 *class_mapping) {
  i32 result = 1;
  if (stream.flags & 0x400000) {
    if (member->attributes & 0x400000) {
      result = 0;
    }
  } else {
    if (member->attributes & 0x10000000) {
      result = 0;
    }
    if ((member->attributes & 0x80000000) && class_mapping != NULL &&
        class_mapping[member->type_id] == -1) {
      result = 0;
    }
  }
  return result;
}

// Keeps EdStreamIncludesMember alive and static until its caller is in this
// file.
i32 Unk_InlineUser_00799da0(EdStreamFlagsView &stream, EdRef *members,
                            i32 *class_mapping) {
  i32 count = 0;
  for (EdRef *member = members; member != NULL; member = member->next) {
    if (EdStreamIncludesMember(stream, member, class_mapping))
      count++;
  }
  for (EdRef *member = members; member != NULL; member = member->next) {
    if (EdStreamIncludesMember(stream, member, class_mapping))
      count--;
  }
  return count;
}

// saga: EdRef::GetAttributeData; EdRef.h has no declaration for it yet.
struct EdRefAttribute : EdRef {
  i32 GetAttributeData(void *object, i32 attribute, i32 requested_type,
                       void *data, i32 data_size);
  i32 SetAttributeData(void *object, i32 attribute, i32 requested_type,
                       void *data, i32 data_size);
};

void NuMemCpy(void *destination, const void *source, u32 count);

// saga: EdType_VuMtx
// GLOBAL: LEGOBATMAN 0x02a12604
extern i32 g_unk02a12604;

struct EdMatrixValue {
  f32 m[16];
};

// FUNCTION: LEGOBATMAN 0x007994f0
i32 EdRefAttribute::GetAttributeData(void *object, i32 attribute,
                                     i32 requested_type, void *data,
                                     i32 data_size) {
  if (attributes & attribute) {
    if ((attribute & 8) && type_id == g_unk02a12604) {
      __declspec(align(16)) EdMatrixValue matrix;
      GetMemberData(object, g_unk02a12604, &matrix, 0);
      NuMemCpy(data, &matrix.m[12], 0x10);
      return 1;
    }
    GetMemberData(object, requested_type, data, data_size);
    return 1;
  }
  return 0;
}

// saga: EdRef::SetAttributeData
// FUNCTION: LEGOBATMAN 0x00799570
i32 EdRefAttribute::SetAttributeData(void *object, i32 attribute,
                                     i32 requested_type, void *data,
                                     i32 data_size) {
  if (attributes & attribute) {
    if ((attribute & 8) && type_id == g_unk02a12604) {
      __declspec(align(16)) EdMatrixValue matrix;
      GetMemberData(object, g_unk02a12604, &matrix, 0);
      NuMemCpy(&matrix.m[12], data, 0x10);
      SetMemberData(object, g_unk02a12604, &matrix, 0, 0);
      return 1;
    }
    SetMemberData(object, requested_type, data, data_size, 0);
    return 1;
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00799de0
EditorSettings::EditorSettings() {
  cursor_radius = 1.0f;
  snap_terrain = 1;
}

// saga: SpecialObject (only the special handle at 0x18 is evidenced).
struct SpecialObject {
  u32 unknown_00[6];
  nuhspecial_s special; // 0x18
  i32 GetCollision() const;
  void SetCollision(i32 enabled);
  f32 GetRadius() const;
  void Render(numtx_s *matrix) const;
  void *GetMtl(i32 index);
  i32 Exists();
  const char *GetName();
  i32 GetNumMtls();
  i32 GetVisibility();
  void Unk_00799fb0(void *);
  void SetVisibility(i32 visible);
  void GetMtxCopy(numtx_s *out);
  void SetMtx(numtx_s *matrix);
  void SetDrawMtx(numtx_s *matrix);
  void SetDrawPos(nuvec_s *position);
  void GetDrawMtxCopy(numtx_s *out);
  void GetPosCopy(nuvec_s *out);
  void GetDrawPosCopy(nuvec_s *out);
};

extern "C" void *NuSpecialGetMtl(nuhspecial_s *special, i32 index);
extern "C" void _NuSpecialSetVisibility(nuhspecial_s *sp, i32 visible);
numtx_s *NuSpecialGetMtx(nuhspecial_s *sp);
void NuSpecialSetMtx(nuhspecial_s *sp, numtx_s *matrix);
void NuSpecialSetDrawMtx(nuhspecial_s *sp, numtx_s *matrix);
void NuSpecialSetDrawPos(nuhspecial_s *sp, nuvec_s *position);
nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);

i32 NuSpecialExistsFn(nuhspecial_s *sp);
char *NuSpecialGetName(nuhspecial_s *sp);
i32 NuSpecialNumMtls(nuhspecial_s *special);
i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);

// FUNCTION: LEGOBATMAN 0x00799e00
i32 SpecialObject::Exists() { return NuSpecialExistsFn(&special); }

// FUNCTION: LEGOBATMAN 0x00799e10
const char *SpecialObject::GetName() { return NuSpecialGetName(&special); }

// FUNCTION: LEGOBATMAN 0x00799e20
i32 SpecialObject::GetNumMtls() { return NuSpecialNumMtls(&special); }

// FUNCTION: LEGOBATMAN 0x00799e50
i32 SpecialObject::GetVisibility() {
  return NuSpecialGetVisibilityFn(&special);
}

// FUNCTION: LEGOBATMAN 0x00799e30
void *SpecialObject::GetMtl(i32 index) {
  return NuSpecialGetMtl(&special, index);
}

// FUNCTION: LEGOBATMAN 0x00799e60
void SpecialObject::SetVisibility(i32 visible) {
  _NuSpecialSetVisibility(&special, visible);
}

i32 NuSpecialExistsFn(nuhspecial_s *sp);
void NuSpecialGetRadius(nuhspecial_s *sp, NUVEC *centre, f32 *radius);
i32 NuSpecialGetCollision(nuhspecial_s *sp);
void NuSpecialSetCollision(nuhspecial_s *sp, i32 on);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *matrix);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

// FUNCTION: LEGOBATMAN 0x00799e80
i32 SpecialObject::GetCollision() const {
  return NuSpecialGetCollision(const_cast<nuhspecial_s *>(&special)) != 0;
}

// FUNCTION: LEGOBATMAN 0x00799ea0
void SpecialObject::SetCollision(i32 enabled) {
  NuSpecialSetCollision(const_cast<nuhspecial_s *>(&special), enabled);
}

// FUNCTION: LEGOBATMAN 0x00799ec0
f32 SpecialObject::GetRadius() const {
  f32 radius = 1.0f;
  f32 centre[3];
  nuhspecial_s *sp = const_cast<nuhspecial_s *>(&special);
  if (NuSpecialExistsFn(sp)) {
    NuSpecialGetRadius(sp, (NUVEC *)centre, &radius);
  }
  return radius;
}

// FUNCTION: LEGOBATMAN 0x00799f00
void SpecialObject::GetMtxCopy(numtx_s *out) {
  *out = *NuSpecialGetMtx(&special);
}

// FUNCTION: LEGOBATMAN 0x00799f20
void SpecialObject::SetMtx(numtx_s *matrix) {
  NuSpecialSetMtx(&special, matrix);
}

// FUNCTION: LEGOBATMAN 0x00799f40
void SpecialObject::GetDrawMtxCopy(numtx_s *out) {
  *out = *NuSpecialGetDrawMtx(&special);
}

// FUNCTION: LEGOBATMAN 0x00799f60
void SpecialObject::SetDrawMtx(numtx_s *matrix) {
  NuSpecialSetDrawMtx(&special, matrix);
}

// FUNCTION: LEGOBATMAN 0x00799f80
void SpecialObject::GetPosCopy(nuvec_s *out) {
  *out = *NuSpecialGetPos(&special);
}

// FUNCTION: LEGOBATMAN 0x00799fb0
void SpecialObject::Unk_00799fb0(void *) {}

// FUNCTION: LEGOBATMAN 0x00799fc0
void SpecialObject::GetDrawPosCopy(nuvec_s *out) {
  *out = *NuSpecialGetDrawPos(&special);
}

// FUNCTION: LEGOBATMAN 0x00799ff0
void SpecialObject::SetDrawPos(nuvec_s *position) {
  NuSpecialSetDrawPos(&special, position);
}

// FUNCTION: LEGOBATMAN 0x0079a010
void SpecialObject::Render(numtx_s *matrix) const {
  if (matrix != NULL) {
    NuSpecialDrawAt((nuhspecial_s *)&special, matrix);
  } else {
    NuSpecialDrawAt((nuhspecial_s *)&special,
                    NuSpecialGetDrawMtx((nuhspecial_s *)&special));
  }
}

struct EdVec4 {
  f32 x, y, z, w;
};

static inline void EdCopyVec4(EdVec4 &dst, const EdVec4 &src) {
  dst.x = src.x;
  dst.y = src.y;
  dst.z = src.z;
  dst.w = src.w;
}

// TCS layout, from saga-pc editor/edlevelall.cpp; the vtable here shows LB1's
// GetInitialTransform/GetCurrentTransform copy into the caller's buffer
// instead of returning a pointer (0x79a060/0x79a080, still todo).
class SceneInstance { // size 0xd0
public:
  u32 unknown_00[6];                               // 0x00
  nuhspecial_s special;                            // 0x18
  u32 unknown_24[7];                               // 0x24
  __declspec(align(16)) f32 initial_transform[16]; // 0x40
  union {
    f32 m[16]; // 0x80
    struct {
      f32 pad[12];
      EdVec4 translation; // 0xb0: the translation row
    };
  } current_transform;
  i32 visibility; // 0xc0

  i32 GetVisibility() const;
  void SetVisibility(i32 visible);
  void SetInitialTransform(const f32 *matrix);
  void SetCurrentTransform(const f32 *matrix);
  void GetCurrentTransform(f32 *out);
  void SetInitialPosition(const EdVec4 &position);
  void SetCurrentPosition(const EdVec4 &position);
  void GetInitialPosition(EdVec4 &out) const;
  void GetCurrentPosition(EdVec4 &out) const;
  void Render(const f32 *matrix) const;
  void Unk_0079a060(f32 *out);
  void Unk_0079a210(i32, i32);
  void Unk_0079a220(i32, i32);
};

struct Unk0079a230View {
  virtual void v00();
  virtual void v04();
  virtual void v08();
  virtual void v0c();
  virtual void v10();
  virtual void v14();
  virtual void v18();
  virtual void v1c();
  virtual void v20();
  virtual void v24();
  virtual void v28();
  virtual void v2c();
  virtual void v30();
  virtual void v34();
  virtual void v38();
  virtual void v3c();
  virtual void v40();
  virtual void v44();
  virtual void v48();
  virtual void v4c();
  virtual void v50();
  virtual void v54();
  virtual void v58(i32);
  void Unk_0079a230(i32);
};

// FUNCTION: LEGOBATMAN 0x0079a040
i32 SceneInstance::GetVisibility() const { return visibility; }

// FUNCTION: LEGOBATMAN 0x0079a050
void SceneInstance::SetVisibility(i32 visible) { visibility = visible; }

// FUNCTION: LEGOBATMAN 0x0079a060
void SceneInstance::Unk_0079a060(f32 *out) {
  NuMtxCopyInline(out, initial_transform);
}

// FUNCTION: LEGOBATMAN 0x0079a070
void SceneInstance::SetInitialTransform(const f32 *matrix) {
  NuMtxCopyInline(initial_transform, const_cast<f32 *>(matrix));
}

// FUNCTION: LEGOBATMAN 0x0079a0a0
void SceneInstance::SetCurrentTransform(const f32 *matrix) {
  NuMtxCopyInline(current_transform.m, const_cast<f32 *>(matrix));
}

// FUNCTION: LEGOBATMAN 0x0079a080
void SceneInstance::GetCurrentTransform(f32 *out) {
  NuMtxCopyInline(out, current_transform.m);
}

// FUNCTION: LEGOBATMAN 0x0079a0c0
void SceneInstance::GetInitialPosition(EdVec4 &out) const {
  __declspec(align(16)) EdVec4 position;
  EdCopyVec4(position, *(const EdVec4 *)&initial_transform[12]);
  EdCopyVec4(out, position);
}

// FUNCTION: LEGOBATMAN 0x0079a1f0
void SceneInstance::Render(const f32 *) const {
  NuSpecialDrawAt(const_cast<nuhspecial_s *>(&special),
                  (numtx_s *)current_transform.m);
}

// FUNCTION: LEGOBATMAN 0x0079a210
void SceneInstance::Unk_0079a210(i32, i32) {}

// FUNCTION: LEGOBATMAN 0x0079a220
void SceneInstance::Unk_0079a220(i32, i32) {}

// FUNCTION: LEGOBATMAN 0x0079a230
void Unk0079a230View::Unk_0079a230(i32 a) { v58(a); }

// FUNCTION: LEGOBATMAN 0x0079a110
void SceneInstance::SetInitialPosition(const EdVec4 &position) {
  EdCopyVec4(current_transform.translation, position);
  current_transform.translation.w = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x0079a150
void SceneInstance::GetCurrentPosition(EdVec4 &out) const {
  __declspec(align(16)) EdVec4 position;
  EdCopyVec4(position, current_transform.translation);
  EdCopyVec4(out, position);
}

// FUNCTION: LEGOBATMAN 0x0079a1b0
void SceneInstance::SetCurrentPosition(const EdVec4 &position) {
  EdCopyVec4(current_transform.translation, position);
  current_transform.translation.w = 1.0f;
}

// TCS layout, from saga-pc nu2api/nucore/nuvuvectype.h
struct __declspec(align(16)) VuVec { // size 0x10

  union { // size 0xc

    struct { // size 0xc
      f32 x; // 0x0
      f32 y; // 0x4
      f32 z; // 0x8
    };

    NUVEC xyz;
  }; // 0x0

  f32 w; // 0xc
#ifdef __cplusplus
  VuVec() {}
  VuVec &operator=(const VuVec &other);
  f32 Length();
  void SetOrigin();
  void SetUnitX();
  void SetUnitY();
  void SetUnitZ();
  f32 &Component(i32 index);
  VuVec DividedBy(f32 value) const;
  f32 Dot(const VuVec &other) const;
  VuVec operator+(const VuVec &other) const;
  VuVec operator-(const VuVec &other) const;
  VuVec operator*(f32 scale) const;
#endif
};

static inline void VuVecCopy(VuVec &destination, const VuVec &source) {
  destination.x = source.x;
  destination.y = source.y;
  destination.z = source.z;
  destination.w = source.w;
}

static inline void VuVecAdd(VuVec &sum, const VuVec &a, const VuVec &b) {
  sum.x = a.x + b.x;
  sum.y = a.y + b.y;
  sum.z = a.z + b.z;
}

static inline void VuVecScale(VuVec &product, const VuVec &a, f32 scale) {
  product.x = a.x * scale;
  product.y = a.y * scale;
  product.z = a.z * scale;
}

static inline void VuVecSub(VuVec &difference, const VuVec &a, const VuVec &b) {
  difference.x = a.x - b.x;
  difference.y = a.y - b.y;
  difference.z = a.z - b.z;
}

inline VuVec &VuVec::operator=(const VuVec &other) {
  VuVecCopy(*this, other);
  return *this;
}

inline VuVec VuVec::operator+(const VuVec &other) const {
  VuVec sum;
  VuVecAdd(sum, *this, other);
  return sum;
}

inline VuVec VuVec::operator-(const VuVec &other) const {
  VuVec difference;
  VuVecSub(difference, *this, other);
  return difference;
}

inline VuVec VuVec::operator*(f32 scale) const {
  VuVec product;
  VuVecScale(product, *this, scale);
  return product;
}

// GLOBAL: LEGOBATMAN 0x009a922c
extern f32 BezierLineTolerance;
// GLOBAL: LEGOBATMAN 0x009a9230
extern i32 BezierLineMaxDepth;
// GLOBAL: LEGOBATMAN 0x02a12608
extern i32 bezierline_depth;

f32 BezierLineLength(VuVec &start, VuVec &first_control, VuVec &end,
                     VuVec &second_control);

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079a260
f32 BezierLineLength(VuVec &start, VuVec &first_control, VuVec &end,
                     VuVec &second_control) {
  VuVec points[6];
  points[0] = (first_control + second_control) * 0.5;
  points[1] = (start + first_control) * 0.5;
  points[2] = (end + second_control) * 0.5;
  points[3] = (points[1] + points[0]) * 0.5;
  points[4] = (points[0] + points[2]) * 0.5;
  points[5] = (points[3] + points[4]) * 0.5;
  VuVec error = (start + end) * 0.5 - points[5];
  f32 length =
      NuFsqrt(error.x * error.x + error.y * error.y + error.z * error.z);
  if (!(length < BezierLineTolerance) &&
      bezierline_depth < BezierLineMaxDepth) {
    bezierline_depth++;
    length = BezierLineLength(start, points[1], points[5], points[3]);
    length += BezierLineLength(points[5], points[4], end, points[2]);
    bezierline_depth--;
  } else {
    VuVec chord = start - end;
    length = NuFsqrt(chord.x * chord.x + chord.y * chord.y + chord.z * chord.z);
  }
  return length;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079a620
f32 BezierLineLength(VuVec &start, VuVec &first_control, VuVec &end,
                     VuVec &second_control, f32 t) {
  __declspec(align(16)) VuVec points[6];
  VuVecCopy(points[0], first_control * t + second_control * (1.0f - t));
  VuVecCopy(points[1], start * t + first_control * (1.0f - t));
  VuVecCopy(points[2], second_control * t + end * (1.0f - t));
  VuVecCopy(points[3], points[1] * t + points[0] * (1.0f - t));
  VuVecCopy(points[4], points[0] * t + points[2] * (1.0f - t));
  VuVecCopy(points[5], points[3] * t + points[4] * (1.0f - t));
  return BezierLineLength(start, points[1], points[5], points[3]);
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079a9b0
i32 BezierLinePos(VuVec &result, VuVec &start, VuVec &first_control, VuVec &end,
                  VuVec &second_control, f32 distance) {
  f32 t = 0.5f;
  f32 step = 0.25f;
  VuVec points[6];
  for (i32 count = 0; count < 256; count++) {
    VuVecCopy(points[0], first_control * t + second_control * (1.0f - t));
    VuVecCopy(points[1], start * t + first_control * (1.0f - t));
    VuVecCopy(points[2], second_control * t + end * (1.0f - t));
    VuVecCopy(points[3], points[1] * t + points[0] * (1.0f - t));
    VuVecCopy(points[4], points[0] * t + points[2] * (1.0f - t));
    VuVecCopy(points[5], points[3] * t + points[4] * (1.0f - t));
    points[5].w = 1.0f;
    f32 length = BezierLineLength(start, points[1], points[5], points[3]);
    f32 difference = distance - length;
    if (difference < 0.0f) {
      difference = -difference;
    }
    if (!(difference > BezierLineTolerance)) {
      break;
    }
    if (distance < length) {
      t += step;
    } else {
      t -= step;
    }
    step *= 0.5;
  }
  result.x = points[5].x;
  result.y = points[5].y;
  result.z = points[5].z;
  result.w = points[5].w;
  return 1;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079af10
void BezierLineEval(VuVec &result, VuVec &start, VuVec &first_control,
                    VuVec &end, VuVec &second_control, f32 along) {
  f32 squared = along * along;
  f32 complement = 1.0f - along;
  f32 complement_squared = complement * complement;
  f32 start_weight = complement_squared * complement;
  f32 first_weight = (along * 3.0) * complement_squared;
  f32 second_weight = (3.0 * squared) * complement;
  f32 end_weight = squared * along;
  __declspec(align(16)) VuVec point =
      start * start_weight + first_control * first_weight +
      second_control * second_weight + end * end_weight;
  result.x = point.x;
  result.y = point.y;
  result.z = point.z;
  result.w = point.w;
}

// FUNCTION: LEGOBATMAN 0x0079b090
void Unk_0079b090(void) {}

// FUNCTION: LEGOBATMAN 0x0079b0a0
void Unk_0079b0a0(void) {}

// FUNCTION: LEGOBATMAN 0x0079b0b0
void Unk_0079b0b0(void) {}

// FUNCTION: LEGOBATMAN 0x0079b0f0
void Unk_0079b0f0(void) {}

// FUNCTION: LEGOBATMAN 0x0079b100
void Unk_0079b100(void) {}

// FUNCTION: LEGOBATMAN 0x0079b110
void __stdcall Unk_0079b110(i32 a, i32 b, i32 c, i32 d) {}

// FUNCTION: LEGOBATMAN 0x0079b120
void EdInputStream::Unk_0079b120(i32, i32) {}

// FUNCTION: LEGOBATMAN 0x0079b130
i32 EdInputStream::Unk_0079b130(i32, i32, i32) { return 0; }

// LB1's stream is 4 bytes larger than the shared EdStream: version at 0x4 and
// the buffers at 0x18/0x1c.
class EdStreamUnk { // size 0x24
public:
  i32 version;                    // 0x04
  i32 mode;                       // 0x08
  i32 swap_endianness;            // 0x0c
  i32 unknown_10[2];              // 0x10
  MemoryBuffer *memory_buffer;    // 0x18
  MemoryBuffer *secondary_buffer; // 0x1c
  i32 flags;                      // 0x20

  EdStreamUnk() {
    memory_buffer = NULL;
    secondary_buffer = NULL;
    version = 6;
    mode = 0;
    swap_endianness = 0;
    flags = 0;
  }
  EdStreamUnk(MemoryBuffer *buffer, MemoryBuffer *secondary);
  virtual ~EdStreamUnk() {}
};

// FUNCTION: LEGOBATMAN 0x0079b1a0
EdStreamUnk::EdStreamUnk(MemoryBuffer *buffer, MemoryBuffer *secondary) {
  memory_buffer = buffer;
  secondary_buffer = secondary;
  version = 6;
  mode = 0;
  swap_endianness = 0;
  flags = 0;
}

class EdInputStreamUnk : public EdStreamUnk {
public:
  EdInputStreamUnk(MemoryBuffer *buffer, MemoryBuffer *secondary);
  virtual ~EdInputStreamUnk() {}
};

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079b1d0
i32 EdInputStream::SerialiseString(char **text, i32 count) {
  if (*text != NULL) {
    return SerialiseString(*text, count);
  }
  return SerialiseString(text);
}

// TCS layout, from saga-pc editor/edlevelall.h
class EdOutputStream : public EdStream {
public:
  EdOutputStream() { mode = 2; }

  virtual ~EdOutputStream() {}

  virtual i32 SerialiseString(char *text, i32 count);
  virtual i32 SerialiseString(char **text);
  virtual i32 SerialiseString(char **text, i32 count);
};

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079b200
i32 EdOutputStream::SerialiseString(char **text) {
  return SerialiseString(*text, 0);
}

// from saga-pc editor/edlevelall.cpp; the two incoming arg slots are reused
// by the tail call, so this is 6 bytes longer than the one-arg override.
// FUNCTION: LEGOBATMAN 0x0079b220
i32 EdOutputStream::SerialiseString(char **text, i32) {
  return SerialiseString(*text, 0);
}

i64 NuFileSeek(i32 file, i64 offset, i32 whence);
i32 NuFileRead(i32 file, void *buffer, i32 size);
i32 NuFileWrite(i32 file, void *data, i32 size);
extern "C" void EdFileSwapEndianess16(void *value);
extern "C" void EdFileSwapEndianess32(void *value);

struct EdFileBlockUnk { // size 0xc
  i32 position;
  i32 size;
  i32 name_offset;
};

struct EdFileBlockStackUnk {
  EdFileBlockUnk items[8]; // 0x0
  i32 count;               // 0x60
  EdFileBlockStackUnk();
};

struct Unk_0079bbc0_Stack {
  i32 items[8]; // 0x0
  i32 count;    // 0x20
  Unk_0079bbc0_Stack();
  i32 Pop();
};

class EdFileInputStream : public EdInputStreamUnk {
public:
  EdFileBlockStackUnk blocks;   // 0x24
  char block_names[0x100];      // 0x88
  i32 name_length;              // 0x188
  EdFileBlockUnk pending_block; // 0x18c
  i32 pending;                  // 0x198
  i32 file;                     // 0x19c
  EdFileInputStream(MemoryBuffer *buffer, MemoryBuffer *secondary);
  virtual i32 SerialiseBuffer(void *data, i32 size, i32 count);
  i64 Skip(i32 size, i32 count);
  i32 Unk_0079b2d0(i32, i32);
};

// FUNCTION: LEGOBATMAN 0x0079b240
i64 EdFileInputStream::Skip(i32 size, i32 count) {
  return NuFileSeek(file, (i64)(size * count), 1);
}

class EdFileOutputStream : public EdStream {
public:
  u32 unknown_20[10];
  i32 file; // 0x48
  virtual i32 SerialiseBuffer(void *data, i32 size, i32 count);
};

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079b260
i32 EdFileInputStream::SerialiseBuffer(void *data, i32 size, i32 count) {
  i32 result;
  u8 *cursor;
  i32 i;
  result = NuFileRead(file, data, size * count);
  if (swap_endianness && size > 1) {
    cursor = (u8 *)data;
    for (i = 0; i < count; i++) {
      switch (size) {
      case 2:
        EdFileSwapEndianess16(cursor);
        break;
      case 4:
        EdFileSwapEndianess32(cursor);
        break;
      }
      cursor += size;
    }
  }
  return result;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079b2d0
i32 EdFileInputStream::Unk_0079b2d0(i32, i32) { return 0; }

// FUNCTION: LEGOBATMAN 0x0079b2e0
i32 EdFileOutputStream::SerialiseBuffer(void *data, i32 size, i32 count) {
  i32 result;
  u8 *cursor;
  i32 i;
  if (swap_endianness && size > 1) {
    cursor = (u8 *)data;
    for (i = 0; i < count; i++) {
      switch (size) {
      case 2:
        EdFileSwapEndianess16(cursor);
        break;
      case 4:
        EdFileSwapEndianess32(cursor);
        break;
      }
      cursor += size;
    }
  }
  result = NuFileWrite(file, data, size * count);
  if (swap_endianness && size > 1) {
    cursor = (u8 *)data;
    for (i = 0; i < count; i++) {
      switch (size) {
      case 2:
        EdFileSwapEndianess16(cursor);
        break;
      case 4:
        EdFileSwapEndianess32(cursor);
        break;
      }
      cursor += size;
    }
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x0079b390
void Unk_0079b390(void) {}

extern "C" f32 NewShadow(NUVEC *position, f32 a, f32 height, i32 terrain_mask);
// GLOBAL: LEGOBATMAN 0x02a12610
extern i32 g_unk02a12610;

// FUNCTION: LEGOBATMAN 0x0079b3a0
f32 Unk_0079b3a0(NUVEC *position, f32 height_above, f32 height_below,
                 i32 terrain_mask) {
  f32 height;
  if (g_unk02a12610 == 0) {
    height = NewShadow(position, height_above, height_below, terrain_mask);
  }
  return height;
}

// FUNCTION: LEGOBATMAN 0x0079b3e0
i32 Unk_0079b3e0(void) { return 0; }

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079b3f0
f32 LineToPointDistance(VuVec &origin, VuVec &direction, VuVec &point,
                        VuVec *closest) {
  f32 length = NuFsqrt(direction.x * direction.x + direction.y * direction.y +
                       direction.z * direction.z);
  f32 inverse_length = 1.0f / length;
  VuVec normal;
  __declspec(align(16)) VuVec offset;
  f32 projection;
  f32 distance;
  normal.x = direction.x * inverse_length;
  normal.y = direction.y * inverse_length;
  normal.z = direction.z * inverse_length;
  offset.x = point.x - origin.x;
  offset.y = point.y - origin.y;
  offset.z = point.z - origin.z;
  projection = offset.x * normal.x + offset.y * normal.y + offset.z * normal.z;
  if (projection <= 0.0f) {
    normal.x = origin.x;
    normal.y = origin.y;
    normal.z = origin.z;
    normal.w = origin.w;
  } else {
    if (projection >= length) {
      offset.x = origin.x + direction.x;
      offset.y = origin.y + direction.y;
      offset.z = origin.z + direction.z;
    } else {
      normal.x *= projection;
      normal.y *= projection;
      normal.z *= projection;
      offset.x = origin.x + normal.x;
      offset.y = origin.y + normal.y;
      offset.z = origin.z + normal.z;
    }
    normal.x = offset.x;
    normal.y = offset.y;
    normal.z = offset.z;
    normal.w = offset.w;
  }
  offset.x = normal.x - point.x;
  offset.y = normal.y - point.y;
  offset.z = normal.z - point.z;
  distance =
      NuFsqrt(offset.x * offset.x + offset.y * offset.y + offset.z * offset.z);
  if (closest != NULL) {
    closest->x = normal.x;
    closest->y = normal.y;
    closest->z = normal.z;
    closest->w = normal.w;
  }
  return distance;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079b5f0
f32 LineToPlaneDistance(VuVec &origin, VuVec &direction, VuVec &plane) {
  __declspec(align(16)) VuVec end;
  f32 dot;
  f32 start_distance;
  f32 end_distance;
  end.x = origin.x + direction.x;
  end.y = direction.y + origin.y;
  end.z = direction.z + origin.z;
  dot = (origin.x * plane.x) + (origin.y * plane.y) + (origin.z * plane.z);
  start_distance = dot + plane.w;
  dot = (plane.x * end.x) + (end.y * plane.y) + (end.z * plane.z);
  end_distance = dot + plane.w;
  if (start_distance < 0.0f && end_distance < 0.0f) {
    return start_distance > end_distance ? start_distance : end_distance;
  }
  if (start_distance > 0.0f && end_distance > 0.0f) {
    return start_distance < end_distance ? start_distance : end_distance;
  }
  return 0.0f;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079b700
i32 LineToPlaneIntersecion(VuVec &origin, VuVec &direction, VuVec &plane,
                           VuVec *intersection) {
  __declspec(align(16)) VuVec end;
  f32 dot;
  f32 start_distance;
  f32 end_distance;
  end.x = origin.x + direction.x;
  end.y = origin.y + direction.y;
  end.z = origin.z + direction.z;
  dot = (origin.x * plane.x) + (origin.y * plane.y) + (origin.z * plane.z);
  start_distance = dot + plane.w;
  dot = (plane.x * end.x) + (end.y * plane.y) + (end.z * plane.z);
  end_distance = dot + plane.w;
  if (start_distance * end_distance < 0.0) {
    if (intersection != NULL) {
      f32 t = -start_distance / (end_distance - start_distance);
      end.x = direction.x * t;
      end.y = direction.y * t;
      end.z = direction.z * t;
      intersection->x = end.x;
      intersection->y = end.y;
      intersection->z = end.z;
      intersection->w = end.w;
      intersection->x += origin.x;
      intersection->y += origin.y;
      intersection->z += origin.z;
    }
    return 1;
  }
  return 0;
}

// TCS layout, from saga-pc editor/edlevelall.h

static inline f32 VuFabs(f32 value) {
  u32 bits = *(u32 *)&value & 0x7fffffff;
  return *(f32 *)&bits;
}

static inline f32 VuVecDot(const VuVec &a, const VuVec &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline f32 VuVecLengthSq(const VuVec &v) {
  return v.x * v.x + v.y * v.y + v.z * v.z;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079b820
i32 LineToSphereIntersection(VuVec &origin, VuVec &direction, VuVec &center,
                             f32 radius, VuVec *far_intersection,
                             VuVec *near_intersection) {
  VuVec &start = origin;
  VuVec end = origin + direction;
  VuVec delta = end - origin;
  f32 c = VuVecLengthSq(center);
  f32 a = (delta.z * delta.z) + (delta.x * delta.x + delta.y * delta.y);
  VuVec offset = origin - center;
  f32 b = 2 * VuVecDot(delta, offset);
  c += VuVecLengthSq(start);
  c -= 2.0 * VuVecDot(center, start);
  c -= radius * radius;
  f32 discriminant = b * b - 4.0 * a * c;
  if (VuFabs(a) < 1.1920929e-7f || discriminant < 0.0f) {
    return 0;
  }
  f32 far_t = (-b + NuFsqrt(discriminant)) / (2.0 * a);
  f32 near_t = (-b - NuFsqrt(discriminant)) / (2.0 * a);
  if (far_intersection != NULL) {
    *far_intersection = origin + direction * far_t;
  }
  if (near_intersection != NULL) {
    *near_intersection = origin + direction * near_t;
  }
  return 1;
}

// Editor classes with an empty virtual destructor (vtables 0x90ac70,
// 0x86805c, 0x90aca8); only their scalar deleting destructors are in the exe.
struct Unk0079c630Obj {
  virtual ~Unk0079c630Obj() {}
};
struct Unk0079c680Obj {
  virtual ~Unk0079c680Obj() {}
};
struct Unk0079c6f0Obj {
  virtual ~Unk0079c6f0Obj() {}
};
struct Unk0079c750Obj {
  virtual ~Unk0079c750Obj() {}
};
struct Unk0079c9b0Obj {
  virtual ~Unk0079c9b0Obj() {}
};
struct Unk0079cde0Obj {
  virtual ~Unk0079cde0Obj() {}
};
struct Unk0079ce60Obj {
  virtual ~Unk0079ce60Obj() {}
};

// Constructing each class emits its vtable and with it the scalar deleting
// destructor annotated below (no matched caller in this file yet).
Unk0079c630Obj *Unk0079c630Make() { return new Unk0079c630Obj; }
Unk0079c680Obj *Unk0079c680Make() { return new Unk0079c680Obj; }
Unk0079c6f0Obj *Unk0079c6f0Make() { return new Unk0079c6f0Obj; }
Unk0079c750Obj *Unk0079c750Make() { return new Unk0079c750Obj; }
Unk0079c9b0Obj *Unk0079c9b0Make() { return new Unk0079c9b0Obj; }
Unk0079cde0Obj *Unk0079cde0Make() { return new Unk0079cde0Obj; }
Unk0079ce60Obj *Unk0079ce60Make() { return new Unk0079ce60Obj; }

// FUNCTION: LEGOBATMAN 0x0079bb00
EdFileBlockStackUnk::EdFileBlockStackUnk() {
  EdFileBlockStackUnk *stack = this;
  if (stack != NULL) {
    stack->count = 0;
  }
}

struct Unk_0079bb10_s {
  u8 unk_00[0x60];
  i32 value; // 0x60
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0079bb10
i32 Unk_0079bb10_s::Get() { return value; }

struct Unk_0079bb20_Block { // size 0xc
  i32 position;
  i32 size;
  i32 name_offset;
};

struct Unk_0079bb20_s {
  Unk_0079bb20_Block items[8]; // 0x0
  i32 count;                   // 0x60
  void Push(Unk_0079bb20_Block item);
  Unk_0079bb20_Block *Top();
};

// FUNCTION: LEGOBATMAN 0x0079bb20
void Unk_0079bb20_s::Push(Unk_0079bb20_Block item) {
  if (count < 8) {
    items[count++] = item;
  }
}

// FUNCTION: LEGOBATMAN 0x0079bb80
Unk_0079bb20_Block *Unk_0079bb20_s::Top() { return &items[count - 1]; }

// FUNCTION: LEGOBATMAN 0x0079bb90
Unk_0079bbc0_Stack::Unk_0079bbc0_Stack() {
  Unk_0079bbc0_Stack *stack = this;
  if (stack != NULL) {
    stack->count = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0079bbc0
i32 Unk_0079bbc0_Stack::Pop() { return items[--count]; }

struct Unk_0079bbd0_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0079bbd0
i32 Unk_0079bbd0_s::Get() { return value; }

struct Unk_0079bbe0_Link {
  i32 unk_00;                  // 0x0
  Unk_0079bbe0_Link *next;     // 0x4
  Unk_0079bbe0_Link *previous; // 0x8
};

struct Unk_0079bbe0_List {
  Unk_0079bbe0_Link *first; // 0x0
  Unk_0079bbe0_Link *last;  // 0x4
  i32 count;                // 0x8
  void InsertAfter(Unk_0079bbe0_Link *entry, Unk_0079bbe0_Link *position);
};

// saga: CSList<T>::InsertAfter
// FUNCTION: LEGOBATMAN 0x0079bbe0
void Unk_0079bbe0_List::InsertAfter(Unk_0079bbe0_Link *entry,
                                    Unk_0079bbe0_Link *position) {
  if (position != NULL) {
    entry->previous = position;
    entry->next = position->next;
    if (position->next != NULL) {
      position->next->previous = entry;
    } else {
      last = entry;
    }
    position->next = entry;
    count++;
  } else {
    entry->next = NULL;
    entry->previous = last;
    if (last != NULL) {
      last->next = entry;
    }
    last = entry;
    if (first == NULL) {
      first = entry;
    }
    count++;
  }
}

struct Unk_0079bc70_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0079bc70
i32 Unk_0079bc70_s::Get() { return value; }

struct Unk_0079bc80_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0079bc80
i32 Unk_0079bc80_s::Get() { return value; }

struct Unk_0079bc90_Link {
  Unk_0079bc90_Link *next;     // 0x0
  Unk_0079bc90_Link *previous; // 0x4
};

struct Unk_0079bc90_List {
  Unk_0079bc90_Link *first; // 0x0
  Unk_0079bc90_Link *last;  // 0x4
  i32 count;                // 0x8
  void InsertAfter(Unk_0079bc90_Link *entry, Unk_0079bc90_Link *position);
};

// saga: CSList<T>::InsertAfter
// FUNCTION: LEGOBATMAN 0x0079bc90
void Unk_0079bc90_List::InsertAfter(Unk_0079bc90_Link *entry,
                                    Unk_0079bc90_Link *position) {
  if (position != NULL) {
    entry->previous = position;
    entry->next = position->next;
    if (position->next != NULL) {
      position->next->previous = entry;
    } else {
      last = entry;
    }
    position->next = entry;
    count++;
  } else {
    entry->next = NULL;
    entry->previous = last;
    if (last != NULL) {
      last->next = entry;
    }
    last = entry;
    if (first == NULL) {
      first = entry;
    }
    count++;
  }
}

struct Unk_0079bd10_s {
  i32 field_00; // 0x0
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  Unk_0079bd10_s();
};

// FUNCTION: LEGOBATMAN 0x0079bd10
Unk_0079bd10_s::Unk_0079bd10_s() {
  field_00 = 0;
  field_04 = 0;
  field_08 = 0;
}

struct Unk_0079bd20_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0079bd20
i32 Unk_0079bd20_s::Get() { return value; }

struct Unk_0079bd90_Link {
  Unk_0079bd90_Link *next;     // 0x0
  Unk_0079bd90_Link *previous; // 0x4
};

struct Unk_0079bd90_List {
  Unk_0079bd90_Link *first; // 0x0
  Unk_0079bd90_Link *last;  // 0x4
  i32 count;                // 0x8
  void InsertAfter(Unk_0079bd90_Link *entry, Unk_0079bd90_Link *position);
  void Remove(Unk_0079bd90_Link *entry);
};

// saga: CSList<T>::InsertAfter
// FUNCTION: LEGOBATMAN 0x0079bd30
void Unk_0079bd90_List::InsertAfter(Unk_0079bd90_Link *entry,
                                    Unk_0079bd90_Link *position) {
  if (position != NULL) {
    entry->previous = position;
    entry->next = position->next;
    if (position->next != NULL) {
      position->next->previous = entry;
    } else {
      last = entry;
    }
    position->next = entry;
    count++;
  } else {
    entry->next = NULL;
    entry->previous = last;
    if (last != NULL) {
      last->next = entry;
    }
    last = entry;
    if (first == NULL) {
      first = entry;
    }
    count++;
  }
}

// saga: CSList<T>::Remove
// FUNCTION: LEGOBATMAN 0x0079bd90
void Unk_0079bd90_List::Remove(Unk_0079bd90_Link *entry) {
  if (entry->next != NULL) {
    entry->next->previous = entry->previous;
  } else {
    last = entry->previous;
  }
  if (entry->previous != NULL) {
    entry->previous->next = entry->next;
  } else {
    first = entry->next;
  }
  entry->next = NULL;
  entry->previous = NULL;
  count--;
}

struct Unk_0079bdf0_s {
  i32 field_00; // 0x0
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  Unk_0079bdf0_s();
};

// FUNCTION: LEGOBATMAN 0x0079bdf0
Unk_0079bdf0_s::Unk_0079bdf0_s() {
  field_00 = 0;
  field_04 = 0;
  field_08 = 0;
}

struct Unk_0079be00_Link {
  Unk_0079be00_Link *next;     // 0x0
  Unk_0079be00_Link *previous; // 0x4
};

struct Unk_0079be00_List {
  Unk_0079be00_Link *first; // 0x0
  Unk_0079be00_Link *last;  // 0x4
  i32 count;                // 0x8
  void InsertAfter(Unk_0079be00_Link *entry, Unk_0079be00_Link *position);
};

// saga: CSList<T>::InsertAfter
// FUNCTION: LEGOBATMAN 0x0079be00
void Unk_0079be00_List::InsertAfter(Unk_0079be00_Link *entry,
                                    Unk_0079be00_Link *position) {
  if (position != NULL) {
    entry->previous = position;
    entry->next = position->next;
    if (position->next != NULL) {
      position->next->previous = entry;
    } else {
      last = entry;
    }
    position->next = entry;
    count++;
  } else {
    entry->next = NULL;
    entry->previous = last;
    if (last != NULL) {
      last->next = entry;
    }
    last = entry;
    if (first == NULL) {
      first = entry;
    }
    count++;
  }
}

struct Unk_0079be80_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0079be80
i32 Unk_0079be80_s::Get() { return value; }

struct Unk_0079bec0_Stack {
  i32 items[16]; // 0x0
  i32 count;     // 0x40
  Unk_0079bec0_Stack();
  i32 Pop();
  i32 *Top();
};

// FUNCTION: LEGOBATMAN 0x0079be90
Unk_0079bec0_Stack::Unk_0079bec0_Stack() {
  Unk_0079bec0_Stack *stack = this;
  if (stack != NULL) {
    stack->count = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0079bec0
i32 Unk_0079bec0_Stack::Pop() { return items[--count]; }

// FUNCTION: LEGOBATMAN 0x0079bed0
i32 *Unk_0079bec0_Stack::Top() { return &items[count - 1]; }

struct Unk_0079bee0_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0079bee0
i32 Unk_0079bee0_s::Get() { return value; }

struct Unk_0079bef0_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0079bef0
i32 Unk_0079bef0_s::Get() { return value; }

struct Unk_0079bf00_s {
  i32 field_00; // 0x0
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  Unk_0079bf00_s();
};

// FUNCTION: LEGOBATMAN 0x0079bf00
Unk_0079bf00_s::Unk_0079bf00_s() {
  field_00 = 0;
  field_04 = 0;
  field_08 = 0;
}

struct Unk_0079bf10_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0079bf10
i32 Unk_0079bf10_s::Get() { return value; }

struct Unk_0079bf20_Link {
  i32 unk_00;                  // 0x0
  Unk_0079bf20_Link *next;     // 0x4
  Unk_0079bf20_Link *previous; // 0x8
};

struct Unk_0079bf20_List {
  Unk_0079bf20_Link *first; // 0x0
  Unk_0079bf20_Link *last;  // 0x4
  i32 count;                // 0x8
  void InsertAfter(Unk_0079bf20_Link *entry, Unk_0079bf20_Link *position);
};

// saga: CSList<T>::InsertAfter
// FUNCTION: LEGOBATMAN 0x0079bf20
void Unk_0079bf20_List::InsertAfter(Unk_0079bf20_Link *entry,
                                    Unk_0079bf20_Link *position) {
  if (position != NULL) {
    entry->previous = position;
    entry->next = position->next;
    if (position->next != NULL) {
      position->next->previous = entry;
    } else {
      last = entry;
    }
    position->next = entry;
    count++;
  } else {
    entry->next = NULL;
    entry->previous = last;
    if (last != NULL) {
      last->next = entry;
    }
    last = entry;
    if (first == NULL) {
      first = entry;
    }
    count++;
  }
}

struct Unk_0079bf90_s {
  u8 unk_00[0x8];
  i32 value; // 0x8
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0079bf90
i32 Unk_0079bf90_s::Get() { return value; }

struct Unk_0079bfc0_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0079bfc0
i32 Unk_0079bfc0_s::Get() { return value; }

struct Unk_0079bff0_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0079bff0
i32 Unk_0079bff0_s::Get() { return value; }

struct Unk_0079c000_s {
  i32 field_00; // 0x0
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  Unk_0079c000_s();
};

// FUNCTION: LEGOBATMAN 0x0079c000
Unk_0079c000_s::Unk_0079c000_s() {
  field_00 = 0;
  field_04 = 0;
  field_08 = 0;
}

struct Unk_0079c010_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0079c010
i32 Unk_0079c010_s::Get() { return value; }

struct Unk_0079c100_s {
  i32 value; // 0x0
  i32 Get();
};

struct Unk_0079c090_Link {
  void *unknown_00;            // 0x0
  Unk_0079c090_Link *next;     // 0x4
  Unk_0079c090_Link *previous; // 0x8
};

struct Unk_0079c090_List {
  Unk_0079c090_Link *first; // 0x0
  Unk_0079c090_Link *last;  // 0x4
  i32 count;                // 0x8
  void InsertAfter(Unk_0079c090_Link *entry, Unk_0079c090_Link *position);
  void Remove(Unk_0079c090_Link *entry);
};

// saga: CSList<T>::InsertAfter
// FUNCTION: LEGOBATMAN 0x0079c020
void Unk_0079c090_List::InsertAfter(Unk_0079c090_Link *entry,
                                    Unk_0079c090_Link *position) {
  if (position != NULL) {
    entry->previous = position;
    entry->next = position->next;
    if (position->next != NULL) {
      position->next->previous = entry;
    } else {
      last = entry;
    }
    position->next = entry;
    count++;
  } else {
    entry->next = NULL;
    entry->previous = last;
    if (last != NULL) {
      last->next = entry;
    }
    last = entry;
    if (first == NULL) {
      first = entry;
    }
    count++;
  }
}

// saga: CSList<T>::Remove
// FUNCTION: LEGOBATMAN 0x0079c090
void Unk_0079c090_List::Remove(Unk_0079c090_Link *entry) {
  if (entry->next != NULL) {
    entry->next->previous = entry->previous;
  } else {
    last = entry->previous;
  }
  if (entry->previous != NULL) {
    entry->previous->next = entry->next;
  } else {
    first = entry->next;
  }
  entry->next = NULL;
  entry->previous = NULL;
  count--;
}

// FUNCTION: LEGOBATMAN 0x0079c100
i32 Unk_0079c100_s::Get() { return value; }

struct Unk_0079c110_s {
  u8 unk_00[0x4];
  i32 value; // 0x4
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0079c110
i32 Unk_0079c110_s::Get() { return value; }

struct Unk_0079c120_s {
  i32 field_00; // 0x0
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  Unk_0079c120_s();
};

// FUNCTION: LEGOBATMAN 0x0079c120
Unk_0079c120_s::Unk_0079c120_s() {
  field_00 = 0;
  field_04 = 0;
  field_08 = 0;
}

struct Unk_0079c130_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0079c130
i32 Unk_0079c130_s::Get() { return value; }

struct Unk_0079c140_s {
  u8 unk_00[0x4];
  i32 value; // 0x4
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0079c140
i32 Unk_0079c140_s::Get() { return value; }

struct Unk_0079c200_s {
  u8 unk_00[0x8];
  i32 value; // 0x8
  i32 Get();
};

struct Unk_0079c1c0_Link {
  Unk_0079c1c0_Link *next;     // 0x0
  Unk_0079c1c0_Link *previous; // 0x4
};

struct Unk_0079c1c0_List {
  Unk_0079c1c0_Link *first; // 0x0
  Unk_0079c1c0_Link *last;  // 0x4
  i32 count;                // 0x8
  void InsertAfter(Unk_0079c1c0_Link *entry, Unk_0079c1c0_Link *position);
  void Remove(Unk_0079c1c0_Link *entry);
  void Clear();
};

// FUNCTION: LEGOBATMAN 0x0079c150
void Unk_0079c1c0_List::Clear() {
  last = NULL;
  first = NULL;
  count = 0;
}

// saga: CSList<T>::InsertAfter
// FUNCTION: LEGOBATMAN 0x0079c160
void Unk_0079c1c0_List::InsertAfter(Unk_0079c1c0_Link *entry,
                                    Unk_0079c1c0_Link *position) {
  if (position != NULL) {
    entry->previous = position;
    entry->next = position->next;
    if (position->next != NULL) {
      position->next->previous = entry;
    } else {
      last = entry;
    }
    position->next = entry;
    count++;
  } else {
    entry->next = NULL;
    entry->previous = last;
    if (last != NULL) {
      last->next = entry;
    }
    last = entry;
    if (first == NULL) {
      first = entry;
    }
    count++;
  }
}

// saga: CSList<T>::Remove
// FUNCTION: LEGOBATMAN 0x0079c1c0
void Unk_0079c1c0_List::Remove(Unk_0079c1c0_Link *entry) {
  if (entry->next != NULL) {
    entry->next->previous = entry->previous;
  } else {
    last = entry->previous;
  }
  if (entry->previous != NULL) {
    entry->previous->next = entry->next;
  } else {
    first = entry->next;
  }
  entry->next = NULL;
  entry->previous = NULL;
  count--;
}

// FUNCTION: LEGOBATMAN 0x0079c200
i32 Unk_0079c200_s::Get() { return value; }

struct Unk_0079c210_s {
  i32 field_00; // 0x0
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  Unk_0079c210_s();
};

// FUNCTION: LEGOBATMAN 0x0079c210
Unk_0079c210_s::Unk_0079c210_s() {
  field_00 = 0;
  field_04 = 0;
  field_08 = 0;
}

struct Unk_0079c220_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0079c220
i32 Unk_0079c220_s::Get() { return value; }

struct Unk_0079c300_s {
  u8 unk_00[0x8];
  i32 value; // 0x8
  i32 Get();
};

struct Unk_0079c2b0_Link {
  u8 unknown_00[0x18];
  Unk_0079c2b0_Link *next;     // 0x18
  Unk_0079c2b0_Link *previous; // 0x1c
};

struct Unk_0079c2b0_List {
  Unk_0079c2b0_Link *first; // 0x0
  Unk_0079c2b0_Link *last;  // 0x4
  i32 count;                // 0x8
  void InsertAfter(Unk_0079c2b0_Link *entry, Unk_0079c2b0_Link *position);
  void Remove(Unk_0079c2b0_Link *entry);
  void Clear();
};

// FUNCTION: LEGOBATMAN 0x0079c230
void Unk_0079c2b0_List::Clear() {
  last = NULL;
  first = NULL;
  count = 0;
}

// saga: CSList<T>::InsertAfter
// FUNCTION: LEGOBATMAN 0x0079c240
void Unk_0079c2b0_List::InsertAfter(Unk_0079c2b0_Link *entry,
                                    Unk_0079c2b0_Link *position) {
  if (position != NULL) {
    entry->previous = position;
    entry->next = position->next;
    if (position->next != NULL) {
      position->next->previous = entry;
    } else {
      last = entry;
    }
    position->next = entry;
    count++;
  } else {
    entry->next = NULL;
    entry->previous = last;
    if (last != NULL) {
      last->next = entry;
    }
    last = entry;
    if (first == NULL) {
      first = entry;
    }
    count++;
  }
}

// saga: CSList<T>::Remove
// FUNCTION: LEGOBATMAN 0x0079c2b0
void Unk_0079c2b0_List::Remove(Unk_0079c2b0_Link *entry) {
  if (entry->next != NULL) {
    entry->next->previous = entry->previous;
  } else {
    last = entry->previous;
  }
  if (entry->previous != NULL) {
    entry->previous->next = entry->next;
  } else {
    first = entry->next;
  }
  entry->next = NULL;
  entry->previous = NULL;
  count--;
}

// FUNCTION: LEGOBATMAN 0x0079c300
i32 Unk_0079c300_s::Get() { return value; }

struct Unk_0079c330_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0079c330
i32 Unk_0079c330_s::Get() { return value; }

struct Unk_0079c340_s {
  i32 field_00; // 0x0
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  Unk_0079c340_s();
};

// FUNCTION: LEGOBATMAN 0x0079c340
Unk_0079c340_s::Unk_0079c340_s() {
  field_00 = 0;
  field_04 = 0;
  field_08 = 0;
}

struct Unk_0079c350_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0079c350
i32 Unk_0079c350_s::Get() { return value; }

struct Unk_0079c360_Link {
  i32 unk_00;                  // 0x0
  Unk_0079c360_Link *next;     // 0x4
  Unk_0079c360_Link *previous; // 0x8
};

struct Unk_0079c360_List {
  Unk_0079c360_Link *first; // 0x0
  Unk_0079c360_Link *last;  // 0x4
  i32 count;                // 0x8
  void InsertAfter(Unk_0079c360_Link *entry, Unk_0079c360_Link *position);
};

// saga: CSList<T>::InsertAfter
// FUNCTION: LEGOBATMAN 0x0079c360
void Unk_0079c360_List::InsertAfter(Unk_0079c360_Link *entry,
                                    Unk_0079c360_Link *position) {
  if (position != NULL) {
    entry->previous = position;
    entry->next = position->next;
    if (position->next != NULL) {
      position->next->previous = entry;
    } else {
      last = entry;
    }
    position->next = entry;
    count++;
  } else {
    entry->next = NULL;
    entry->previous = last;
    if (last != NULL) {
      last->next = entry;
    }
    last = entry;
    if (first == NULL) {
      first = entry;
    }
    count++;
  }
}

struct Unk_0079c3f0_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0079c3f0
i32 Unk_0079c3f0_s::Get() { return value; }

struct Unk_0079c400_s {
  i32 field_00; // 0x0
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  Unk_0079c400_s();
};

// FUNCTION: LEGOBATMAN 0x0079c400
Unk_0079c400_s::Unk_0079c400_s() {
  field_00 = 0;
  field_04 = 0;
  field_08 = 0;
}

struct Unk_0079c410_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0079c410
i32 Unk_0079c410_s::Get() { return value; }

struct Unk_0079c4a0_Link {
  u8 unknown_00[0x2c];
  Unk_0079c4a0_Link *next;     // 0x2c
  Unk_0079c4a0_Link *previous; // 0x30
};

struct Unk_0079c4a0_List {
  Unk_0079c4a0_Link *first; // 0x0
  Unk_0079c4a0_Link *last;  // 0x4
  i32 count;                // 0x8
  void InsertAfter(Unk_0079c4a0_Link *entry, Unk_0079c4a0_Link *position);
  void Remove(Unk_0079c4a0_Link *entry);
  void Clear();
};

// FUNCTION: LEGOBATMAN 0x0079c420
void Unk_0079c4a0_List::Clear() {
  last = NULL;
  first = NULL;
  count = 0;
}

// saga: CSList<T>::InsertAfter
// FUNCTION: LEGOBATMAN 0x0079c430
void Unk_0079c4a0_List::InsertAfter(Unk_0079c4a0_Link *entry,
                                    Unk_0079c4a0_Link *position) {
  if (position != NULL) {
    entry->previous = position;
    entry->next = position->next;
    if (position->next != NULL) {
      position->next->previous = entry;
    } else {
      last = entry;
    }
    position->next = entry;
    count++;
  } else {
    entry->next = NULL;
    entry->previous = last;
    if (last != NULL) {
      last->next = entry;
    }
    last = entry;
    if (first == NULL) {
      first = entry;
    }
    count++;
  }
}

// saga: CSList<T>::Remove
// FUNCTION: LEGOBATMAN 0x0079c4a0
void Unk_0079c4a0_List::Remove(Unk_0079c4a0_Link *entry) {
  if (entry->next != NULL) {
    entry->next->previous = entry->previous;
  } else {
    last = entry->previous;
  }
  if (entry->previous != NULL) {
    entry->previous->next = entry->next;
  } else {
    first = entry->next;
  }
  entry->next = NULL;
  entry->previous = NULL;
  count--;
}

struct Unk_0079c4f0_s {
  u8 unk_00[0x8];
  i32 value; // 0x8
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0079c4f0
i32 Unk_0079c4f0_s::Get() { return value; }

struct Unk_0079c520_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0079c520
i32 Unk_0079c520_s::Get() { return value; }

struct Unk_0079c5f0_Mtx {
  f32 m[16]; // 0x0
  void SetIdentity();
};

// FUNCTION: LEGOBATMAN 0x0079c5f0
void Unk_0079c5f0_Mtx::SetIdentity() { NuMtxCopyInline(m, g_unk00969630); }

// FUNCTION: LEGOBATMAN 0x0079c600
EdInputStreamUnk::EdInputStreamUnk(MemoryBuffer *buffer,
                                   MemoryBuffer *secondary)
    : EdStreamUnk(buffer, secondary) {
  mode = 1;
}

// SYNTHETIC: LEGOBATMAN 0x0079c630 Unk0079c630Obj::`scalar deleting destructor'

// SYNTHETIC: LEGOBATMAN 0x0079c680 Unk0079c680Obj::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x0079c6a0
EdFileInputStream::EdFileInputStream(MemoryBuffer *buffer,
                                     MemoryBuffer *secondary)
    : EdInputStreamUnk(buffer, secondary) {
  file = 0;
  name_length = 0;
  pending = 0;
}

// SYNTHETIC: LEGOBATMAN 0x0079c6f0 Unk0079c6f0Obj::`scalar deleting destructor'

class EdOutputStreamUnk : public EdStreamUnk {
public:
  EdOutputStreamUnk() { mode = 2; }
  virtual ~EdOutputStreamUnk() {}
};

class EdFileOutputStreamUnk : public EdOutputStreamUnk {
public:
  Unk_0079bbc0_Stack block_positions; // 0x24
  i32 file;                           // 0x48
  EdFileOutputStreamUnk();
  virtual ~EdFileOutputStreamUnk() {}
};

// FUNCTION: LEGOBATMAN 0x0079c710
EdFileOutputStreamUnk::EdFileOutputStreamUnk() { file = 0; }

// SYNTHETIC: LEGOBATMAN 0x0079c750 Unk0079c750Obj::`scalar deleting destructor'

struct Unk_0079c7c0_s {
  u32 unknown_00[2];
  EdString name; // 0x8
  void SetName(const char *value);
};

// FUNCTION: LEGOBATMAN 0x0079c7c0
void Unk_0079c7c0_s::SetName(const char *value) { name.Set(value); }

// TCS layout, from saga-pc editor/edlevelall.h

// Placeable virtuals whose inline bodies are instantiated elsewhere.
struct PlaceableInlineView {
  u32 unknown_00[3];
  EdString name; // 0xc
  void *Unk_0079c820(i32);
  void Unk_0079c830();
  f32 Unk_0079c860() const;
  void Unk_0079c870(const void *);
  void Unk_0079c880(const void *);
  void Unk_0079c890(const void *) const;
  void Unk_0079c940(const char *value);
};

// FUNCTION: LEGOBATMAN 0x0079c820
void *PlaceableInlineView::Unk_0079c820(i32) { return NULL; }

// FUNCTION: LEGOBATMAN 0x0079c830
void PlaceableInlineView::Unk_0079c830() {}

// out-of-line copy of the virtual (saga-pc edlevelall.cpp: Placeable::GetName)
// FUNCTION: LEGOBATMAN 0x0079c840
const char *Placeable::GetName() const {
  const char *value = name.data ? name.data + 1 : NULL;
  return value ? value : "No Name";
}

// FUNCTION: LEGOBATMAN 0x0079c860
f32 PlaceableInlineView::Unk_0079c860() const { return 1.0f; }

// FUNCTION: LEGOBATMAN 0x0079c870
void PlaceableInlineView::Unk_0079c870(const void *) {}

// FUNCTION: LEGOBATMAN 0x0079c880
void PlaceableInlineView::Unk_0079c880(const void *) {}

// FUNCTION: LEGOBATMAN 0x0079c890
void PlaceableInlineView::Unk_0079c890(const void *) const {}

// GLOBAL: LEGOBATMAN 0x02a125cc
extern ChainOwnerB *g_unk02a125cc;

// Placeable destructor body: the string members release themselves.
struct DtorString {
  u8 *data;
  ~DtorString() {
    if (data != NULL)
      g_unk02a125cc->Release((ChainNodeB *)data, *data, 0);
  }
};

struct PlaceableDtorView {
  u32 unknown_04;
  u32 unknown_08;
  DtorString name;   // 0xc
  DtorString params; // 0x10
  virtual ~PlaceableDtorView();
};

// FUNCTION: LEGOBATMAN 0x0079c8a0
PlaceableDtorView::~PlaceableDtorView() {}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079c930
void Placeable::SetParams(const char *value) { params.Set(value); }

struct SplinePointBlock {
  virtual ~SplinePointBlock();
  SplinePointBlock *previous; // 0x4
  SplinePointBlock *next;     // 0x8
};

// from saga-pc editor/edlevelall.cpp
struct SplinePointList {
  SplinePointBlock *last;  // 0x0
  SplinePointBlock *first; // 0x4
  i32 count;               // 0x8
  ~SplinePointList();
};

struct EdIdentityCopy {
  void CopyIdentityA(f32 *dst);
  void CopyIdentityB(f32 *dst);
};

// FUNCTION: LEGOBATMAN 0x0079c940
void PlaceableInlineView::Unk_0079c940(const char *value) { name.Set(value); }

// FUNCTION: LEGOBATMAN 0x0079c950
void EdIdentityCopy::CopyIdentityA(f32 *dst) {
  NuMtxCopyInline(dst, g_unk00969630);
}

// FUNCTION: LEGOBATMAN 0x0079c970
void EdIdentityCopy::CopyIdentityB(f32 *dst) {
  NuMtxCopyInline(dst, g_unk00969630);
}

// SYNTHETIC: LEGOBATMAN 0x0079c990 PlaceableDtorView::`scalar deleting destructor'

// SYNTHETIC: LEGOBATMAN 0x0079c9b0 Unk0079c9b0Obj::`scalar deleting destructor'

struct Unk_0079c9d0_s {
  i32 field_00; // 0x0
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  Unk_0079c9d0_s();
};

// FUNCTION: LEGOBATMAN 0x0079c9d0
Unk_0079c9d0_s::Unk_0079c9d0_s() {
  field_00 = 0;
  field_04 = 0;
  field_08 = 0;
}

// FUNCTION: LEGOBATMAN 0x0079c9e0
SplinePointList::~SplinePointList() {
  SplinePointBlock *block;
  while ((block = last) != NULL) {
    if (block->previous != NULL) {
      block->previous->next = block->next;
    } else {
      first = block->next;
    }
    if (block->next != NULL) {
      block->next->previous = block->previous;
    } else {
      last = block->previous;
    }
    block->previous = NULL;
    block->next = NULL;
    count--;
    delete block;
  }
}

struct ChainNodeB {
  ChainNodeB *next;
};

static inline void EdPoolPush(ChainNodeB **head, ChainNodeB *node) {
  node->next = *head;
  *head = node;
}

// ChainOwnerB::Release with the 0x60-byte bucket (index 2) of SplineKnot and
// SplineObject folded in.
static inline void EdPoolDelete(ChainOwnerB *pool, void *memory) {
  if (memory == NULL)
    return;
  pool->Unlink((char *)memory, 0x60);
  EdPoolPush(&pool->bucket[2], (ChainNodeB *)memory);
  pool->count++;
  pool->bucket_count[2]++;
}

struct SplineKnot {
  SplineKnot *next;     // 0x0
  SplineKnot *previous; // 0x4
  static void operator delete(void *memory) {
    EdPoolDelete(g_unk02a125cc, memory);
  }
};

// saga: CSList<SplineKnot>
struct SplineKnotList {
  SplineKnot *first; // 0x0
  SplineKnot *last;  // 0x4
  i32 count;         // 0x8
  void Remove(SplineKnot *entry) {
    if (entry->next != NULL) {
      entry->next->previous = entry->previous;
    } else {
      last = entry->previous;
    }
    if (entry->previous != NULL) {
      entry->previous->next = entry->next;
    } else {
      first = entry->next;
    }
    entry->next = NULL;
    entry->previous = NULL;
    count--;
  }
  ~SplineKnotList();
};

struct Unk_0079ca60_s {
  i32 field_00; // 0x0
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  Unk_0079ca60_s();
};

// FUNCTION: LEGOBATMAN 0x0079ca60
Unk_0079ca60_s::Unk_0079ca60_s() {
  field_00 = 0;
  field_04 = 0;
  field_08 = 0;
}

// saga: SplineKnotList::~SplineKnotList
// FUNCTION: LEGOBATMAN 0x0079ca70
SplineKnotList::~SplineKnotList() {
  SplineKnot *knot;
  while ((knot = first) != NULL) {
    Remove(knot);
    delete knot;
  }
}

// GLOBAL: LEGOBATMAN 0x02a125bf
extern u8 g_Placeable_CurrentLedFile;

struct EdPlaceableLink {
  EdPlaceableLink *next;
  EdPlaceableLink *previous;
  EdPlaceableLink() {
    EdPlaceableLink *link = this;
    if (link != NULL) {
      link->next = NULL;
      link->previous = NULL;
    }
  }
};

// Placeable-shaped base (saga Placeable); LB1's led_file is one byte.
struct EdPlaceableBase {
  virtual ~EdPlaceableBase();
  u16 scene_id;
  u8 led_file;
  i32 attributes;
  EdString name;
  EdString params;
  i32 reserved_14;
  EdPlaceableBase()
      : scene_id(0), led_file(g_Placeable_CurrentLedFile), attributes(0),
        reserved_14(0) {}
};

struct EdPlaceableDerived : EdPlaceableBase, EdPlaceableLink { // link: 0x18
  u32 unknown_20;
  u32 unknown_24;
  u32 unknown_28;
  u32 unknown_2c;
  u32 unknown_30;
  u32 unknown_34;
  EdPlaceableDerived();
  virtual ~EdPlaceableDerived();
};

// FUNCTION: LEGOBATMAN 0x0079caf0
EdPlaceableDerived::EdPlaceableDerived() {
  unknown_20 = 0;
  unknown_24 = 0;
  unknown_28 = 0;
  unknown_2c = 0;
  unknown_30 = 0;
  unknown_34 = 0;
}

static inline void EdRow(f32 *r, f32 a, f32 b, f32 c, f32 d) {
  r[0] = a;
  r[1] = b;
  r[2] = c;
  r[3] = d;
}

// Translation matrix: identity with the position in the last row (matrix in
// eax, position in ecx).
// FUNCTION: LEGOBATMAN 0x0079cb40
static void EdTranslationMatrix(f32 *m, nuvec_s *position) {
  EdRow(m, 1.0f, 0.0f, 0.0f, 0.0f);
  EdRow(m + 4, 0.0f, 1.0f, 0.0f, 0.0f);
  EdRow(m + 8, 0.0f, 0.0f, 1.0f, 0.0f);
  f32 y = position->y;
  f32 z = position->z;
  m[12] = position->x;
  m[13] = y;
  m[14] = z;
  m[15] = 1.0f;
}

void EdTranslationMatrixUse(f32 *m, nuvec_s *position) {
  EdTranslationMatrix(m, position);
}

// Two virtual transform getters of an editor placeable-like class: the
// position vector lives at 0x40.
struct EdPositionObject {
  u32 unknown_00[16];
  f32 position[3]; // 0x40
  f32 position_w;  // 0x4c
  void GetTransformA(f32 *out);
  void GetTransformB(f32 *out);
  void GetPositionA(EdVec4 *out);
  void GetPositionB(EdVec4 *out);
};

// FUNCTION: LEGOBATMAN 0x0079cc00
void EdPositionObject::GetTransformA(f32 *out) {
  __declspec(align(16)) f32 m[16];
  m[0] = 1.0f;
  m[1] = 0.0f;
  m[2] = 0.0f;
  m[3] = 0.0f;
  m[4] = 0.0f;
  m[5] = 1.0f;
  m[6] = 0.0f;
  m[7] = 0.0f;
  m[8] = 0.0f;
  m[9] = 0.0f;
  m[10] = 1.0f;
  m[11] = 0.0f;
  m[12] = position[0];
  m[13] = position[1];
  m[14] = position[2];
  m[15] = 1.0f;
  NuMtxCopyInline(out, m);
}

// FUNCTION: LEGOBATMAN 0x0079cc70
void EdPositionObject::GetTransformB(f32 *out) {
  __declspec(align(16)) f32 m[16];
  m[0] = 1.0f;
  m[1] = 0.0f;
  m[2] = 0.0f;
  m[3] = 0.0f;
  m[4] = 0.0f;
  m[5] = 1.0f;
  m[6] = 0.0f;
  m[7] = 0.0f;
  m[8] = 0.0f;
  m[9] = 0.0f;
  m[10] = 1.0f;
  m[11] = 0.0f;
  m[12] = position[0];
  m[13] = position[1];
  m[14] = position[2];
  m[15] = 1.0f;
  NuMtxCopyInline(out, m);
}

// FUNCTION: LEGOBATMAN 0x0079cce0
void EdPositionObject::GetPositionA(EdVec4 *out) {
  EdCopyVec4(*out, *(EdVec4 *)position);
}

// FUNCTION: LEGOBATMAN 0x0079cd00
void EdPositionObject::GetPositionB(EdVec4 *out) {
  EdCopyVec4(*out, *(EdVec4 *)position);
}

// saga: SplineObject; vtable 0x90af8c, size 0x60 (only the members with
// destructors are declared).
class SplineObject : public PlaceableDtorView {
public:
  virtual ~SplineObject();
  static void operator delete(void *memory) {
    EdPoolDelete(g_unk02a125cc, memory);
  }

  u32 unknown_14[3];      // 0x14
  SplineKnotList knots;   // 0x20
  SplinePointList points; // 0x2c
  u32 unknown_38[10];     // 0x38
};

// FUNCTION: LEGOBATMAN 0x0079cd20
SplineObject::~SplineObject() {}

// SYNTHETIC: LEGOBATMAN 0x0079cd90 SplineObject::`scalar deleting destructor'

struct Unk_0079cdd0_s {
  i32 field_00; // 0x0
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  Unk_0079cdd0_s();
};

// FUNCTION: LEGOBATMAN 0x0079cdd0
Unk_0079cdd0_s::Unk_0079cdd0_s() {
  field_00 = 0;
  field_04 = 0;
  field_08 = 0;
}

// SYNTHETIC: LEGOBATMAN 0x0079cde0 Unk0079cde0Obj::`scalar deleting destructor'

struct Unk0079ce50Obj {
  const char *Unk_0079ce50();
};

struct Unk_0079ce20_s {
  i32 field_00; // 0x0
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  Unk_0079ce20_s();
};

// FUNCTION: LEGOBATMAN 0x0079ce20
Unk_0079ce20_s::Unk_0079ce20_s() {
  field_00 = 0;
  field_04 = 0;
  field_08 = 0;
}

// FUNCTION: LEGOBATMAN 0x0079ce50
const char *Unk0079ce50Obj::Unk_0079ce50() { return "Class Editor"; }

// SYNTHETIC: LEGOBATMAN 0x0079ce60 Unk0079ce60Obj::`scalar deleting destructor'

struct ClassObjectUnk { // size 0xc
  EdClass *editor_class;
  void *object;
  EdRef *reference;
};

struct ClassObjectListEntryUnk {
  ClassObjectListEntryUnk *next;     // 0x0
  ClassObjectListEntryUnk *previous; // 0x4
  ClassObjectUnk item;               // 0x8
};

struct ClassObjectList {
  ClassObjectListEntryUnk *first; // 0x0
  i32 IsInList(ClassObjectUnk object);
  i32 IsInList(void *object, EdRef *reference);
  i32 IsInList(EdClass *editor_class);
};

// FUNCTION: LEGOBATMAN 0x0079ce80
i32 ClassObjectList::IsInList(ClassObjectUnk object) {
  for (ClassObjectListEntryUnk *entry = first; entry != NULL;
       entry = entry->next) {
    if (entry->item.object == object.object &&
        entry->item.reference == object.reference) {
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0079ceb0
i32 ClassObjectList::IsInList(void *object, EdRef *reference) {
  for (ClassObjectListEntryUnk *entry = first; entry != NULL;
       entry = entry->next) {
    if (entry->item.object == object &&
        (reference == NULL || entry->item.reference == reference)) {
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0079cef0
i32 ClassObjectList::IsInList(EdClass *editor_class) {
  for (ClassObjectListEntryUnk *entry = first; entry != NULL;
       entry = entry->next) {
    if (entry->item.editor_class == editor_class) {
      return 1;
    }
  }
  return 0;
}

// View-list item (size 0x20) and view (stack of items at 0x10, count 0x50).
struct ViewLink {
  ViewLink *next;     // 0x0
  ViewLink *previous; // 0x4
  ViewLink() {
    ViewLink *link = this;
    if (link != NULL) {
      link->next = NULL;
      link->previous = NULL;
    }
  }
};

struct ViewItemList {
  struct ViewListItem *first;
  struct ViewListItem *last;
  i32 count;
  ViewItemList() : first(NULL), last(NULL), count(0) {}
};

struct ViewListItem : ViewLink {
  EdString name; // 0x8
  u32 unknown_0c;
  u32 unknown_10;
  ViewItemList list; // 0x14
  static void *operator new(size_t size) {
    return g_unk02a125cc->Alloc(size, 1, (i32) "EdViewItem", 0);
  }
};

struct ViewStackOwner {
  u32 unknown_00[2];
  EdString name;           // 0x8
  ViewListItem *current;   // 0xc
  ViewListItem *items[16]; // 0x10: items[count - 1] is the current item
  i32 count;               // 0x50
  void AddItem(char *text);
  void PopItem();
};

// FUNCTION: LEGOBATMAN 0x0079cf40
void ViewStackOwner::AddItem(char *text) {
  ViewListItem *item = new ViewListItem;
  item->name.Set(text);
  ViewItemList *list = &items[count - 1]->list;
  item->next = NULL;
  item->previous = (ViewLink *)list->last;
  if (list->last != NULL)
    list->last->next = item;
  list->last = item;
  if (list->first == NULL)
    list->first = item;
  list->count++;
  if (count < 16)
    items[count++] = item;
}

// FUNCTION: LEGOBATMAN 0x0079cfd0
void ViewStackOwner::PopItem() { count--; }

struct BaseEditor {
  virtual void unknown_slot0();
  virtual void unknown_slot1();
  virtual void unknown_slot2();
  virtual void unknown_slot3();
  virtual void unknown_slot4();
  virtual void unknown_slot5();
  virtual void unknown_slot6(i32 scene);
  virtual void ClearLevel(i32 level);
  virtual void Flush();
  BaseEditor *next;     // 0x4
  BaseEditor *previous; // 0x8
};

// from saga-pc editor/edlevelall.cpp
struct LevelEditor {
  u32 unknown_00[12];
  i32 reset_pending; // 0x30
  struct SceneEntry {
    char name[0x20];
    u32 unknown_20[0x20];
    u32 value;     // 0xa0
    i32 flag0 : 1; // 0xa4
    i32 flag1 : 2;
    i32 flag3 : 1;
  } scenes[0x20];          // 0x34
  BaseEditor *editors;     // 0x1534
  BaseEditor *last_editor; // 0x1538
  i32 editor_count;        // 0x153c
  void RegisterEditor(BaseEditor *editor);
  void Flush();
  i32 AddScene(char *name, u32 value, u32 flag, u32 extra);
  void ClearLevel(i32 index);
};

struct Unk_0079d060_s {
  i32 field_00; // 0x0
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  Unk_0079d060_s();
};

// FUNCTION: LEGOBATMAN 0x0079d060
Unk_0079d060_s::Unk_0079d060_s() {
  field_00 = 0;
  field_04 = 0;
  field_08 = 0;
}

// saga: EdSystem::RegisterSubSystem
// FUNCTION: LEGOBATMAN 0x0079d070
void LevelEditor::RegisterEditor(BaseEditor *editor) {
  editor->next = NULL;
  editor->previous = last_editor;
  if (last_editor != NULL) {
    last_editor->next = editor;
  }
  editor_count++;
  last_editor = editor;
  if (editors == NULL) {
    editors = editor;
  }
}

// FUNCTION: LEGOBATMAN 0x0079d0b0
i32 LevelEditor::AddScene(char *name, u32 value, u32 flag, u32 extra) {
  i32 found = -1;
  for (i32 i = 0; i < reset_pending; i++) {
    if (NuStrICmp(scenes[i].name, name) == 0) {
      scenes[i].value = value;
      scenes[i].flag0 = flag;
      scenes[i].flag3 = flag;
      found = i;
    }
  }
  if (found == -1 && reset_pending < 0x20) {
    found = reset_pending++;
    NuStrNCpy(scenes[found].name, name, 0x20);
    scenes[found].value = value;
    scenes[found].flag0 = flag;
    scenes[found].flag3 = flag;
  }
  for (BaseEditor *editor = editors; editor != NULL; editor = editor->next)
    editor->unknown_slot6(found);
  return found;
}

// FUNCTION: LEGOBATMAN 0x0079d1b0
void LevelEditor::ClearLevel(i32 index) {
  scenes[index].flag0 = 0;
  scenes[index].value = 0;
  for (BaseEditor *editor = editors; editor != NULL; editor = editor->next) {
    editor->ClearLevel(index);
  }
}

// FUNCTION: LEGOBATMAN 0x0079d200
void LevelEditor::Flush() {
  for (BaseEditor *editor = editors; editor != NULL; editor = editor->next) {
    editor->Flush();
  }
  reset_pending = 0;
  memset(scenes, 0, sizeof(scenes));
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079d240
void SerialiseChar(EdStream &stream, void *data, i32) {
  stream.SerialiseBuffer(data, 1, 1);
}

// GLOBAL: LEGOBATMAN 0x02a125e0
extern i32 g_unk02a125e0;
void Unk007992a0(i32 type, void *dst, i32 unused, void *src, i32 size);

// FUNCTION: LEGOBATMAN 0x0079d290
void SerialiseConvertedInt(EdStream &stream, void *data, i32 unused, i32 type) {
  if (type != -1 && type != g_unk02a125e0) {
    i32 original = type;
    stream.SerialiseBuffer(&type, 4, 1);
    Unk007992a0(original, data, unused, &type, 4);
    return;
  }
  stream.SerialiseBuffer(data, 4, 1);
}

// theRegistry
// GLOBAL: LEGOBATMAN 0x009a92f0
extern EdRegistry g_unk009a92f0;
void Unk007958e0(char *a, ...); // empty in the release build

// saga: EdRef::EdRef; edref_unk.h has no constructor declaration yet.
struct EdRefLink {
  EdRefLink *next;
  EdRefLink *previous;
  EdRefLink() {
    EdRefLink **link = &next;
    if (link != NULL) {
      link[0] = NULL;
      link[1] = NULL;
    }
  }
};

struct EdRefConstruct : EdRefLink {
  virtual void *GetMemberObject(void *object);
  virtual void GetMemberData(void *object, i32 type, void *data, i32 size);
  virtual void SetMemberData(void *object, i32 type, void *data, i32 size,
                             i16 *changed);
  i32 type_id;
  char *name;
  i32 member_offset;
  i32 size;
  i32 attributes;
  EdControl *control;
  i32 replication_group;
  EdRefConstruct(char *type_name, char *member_name, i32 offset,
                 i32 member_size, i32 member_attributes, EdControl *control,
                 i32 group);
};

// FUNCTION: LEGOBATMAN 0x0079d330
EdRefConstruct::EdRefConstruct(char *type_name, char *member_name, i32 offset,
                               i32 member_size, i32 member_attributes,
                               EdControl *member_control, i32 group) {
  char direct_type[32];
  i32 length;
  attributes = 0;
  length = NuStrLen(type_name);
  if (length > 0 && type_name[length - 1] == '*') {
    NuStrCpy(direct_type, type_name);
    attributes |= 0x40000000;
    direct_type[length - 1] = '\0';
    type_name = direct_type;
  }
  type_id = g_unk009a92f0.FindTable18Index(g_unk009a92f0.MapName(type_name));
  if (type_id >= 0) {
    u8 *type = type_id < g_unk009a92f0.table_18_count
                   ? g_unk009a92f0.table_18 + type_id * 0x10
                   : NULL;
    if (*(i32 *)(type + 4) < 0 && member_size <= 0) {
      Unk007958e0(*(char **)type);
    }
  } else {
    type_id = g_unk009a92f0.FindTable1cIndex(type_name);
    attributes |= 0x80000000;
  }
  name = member_name;
  member_offset = offset;
  size = member_size;
  attributes |= member_attributes;
  control = member_control;
  replication_group = group;
}

// saga: EdRef::Serialise; edref_unk.h has no declaration for it yet.
struct EdRefSerialise : EdRef {
  void Serialise(EdStream &stream, i32 *class_mapping);
};

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079d440
void EdRefSerialise::Serialise(EdStream &stream, i32 *class_mapping) {
  if (stream.version == 0) {
    stream.SerialiseBuffer(&type_id, 4, 1);
    stream.SerialiseString(&name);
    stream.SerialiseBuffer(&member_offset, 4, 1);
    stream.SerialiseBuffer(&attributes, 4, 1);
    return;
  }
  if ((attributes & 0x80000000) && class_mapping != NULL) {
    stream.SerialiseBuffer(&class_mapping[type_id], 4, 1);
  } else {
    stream.SerialiseBuffer(&type_id, 4, 1);
  }
  stream.SerialiseString(&name);
  stream.SerialiseBuffer(&member_offset, 4, 1);
  stream.SerialiseBuffer(&size, 4, 1);
  stream.SerialiseBuffer(&attributes, 4, 1);
}
