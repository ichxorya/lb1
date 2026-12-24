// gameapi/edtools, file unknown (just before edspecial.cpp's anchor at
// 0x79e570): EdRefSpecialObject (saga edtoolsall.cpp).

#include "../../nu2api/nucore/common.h"
#include "../../nu2api/nucore/numem.h"
#include "../../nu2api/nucore/nustring.h"
#include "../../nu2api/numath/nuinline_unk.h"
#include "../../nu2api/numath/numtx.h"
#include "../../nu2api/numath/numtx_inline_unk.h"
#include "../gameapi_types.h"
#include "edref_unk.h"
#include <d3d9.h>
#include <stddef.h>
#include <string.h>

#include "../../nu2api/nu3d/nuhspecial.h"

// saga: SpecialObject; only the special is evidenced.
struct EDSPECIALOBJECT_s {
  u8 pad00[0x18];
  nuhspecial_s special; // 0x18
};

void NuSpecialClear(nuhspecial_s *special) throw();
void NuSpecialSetAppData(nuhspecial_s *sp, void *data);
i32 NuSpecialGetCollision(nuhspecial_s *sp);
i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);
void NuSpecialSetCollision(nuhspecial_s *sp, i32 on);
void NuSpecialSetVisibility(nuhspecial_s *sp, i32 on);

// saga EdRef::EdRef (0x79d330, defined in unk_007994c0.cpp); allocated from the
// "EdRef" pool.
struct EdRefConstruct : EdRef {
  EdRefConstruct(char *type_name, char *member_name, i32 offset,
                 i32 member_size, i32 member_attributes,
                 EdControl *member_control, i32 group) throw();
  static void *operator new(size_t size);
};

struct EdRefSpecialObject : EdRefConstruct {
  EdRefSpecialObject(char *type_name, char *member_name, i32 offset,
                     i32 member_size, i32 member_attributes,
                     EdControl *member_control, i32 group) throw()
      : EdRefConstruct(type_name, member_name, offset, member_size,
                       member_attributes, member_control, group) {}
  void GetMemberData(void *object, i32 type, void *data, i32 size);
  void SetMemberData(void *object, i32 type, void *data, i32 size,
                     i16 *changed);
};

// FUNCTION: LEGOBATMAN 0x0079e2d0
void EdRefSpecialObject::GetMemberData(void *object, i32 type, void *data,
                                       i32 size) {
  EDSPECIALOBJECT_s *special_object = (EDSPECIALOBJECT_s *)object;
  CheckType(type);
  switch (member_offset) {
  case (i32)0x80000009:
    *(nuhspecial_s *)data = special_object->special;
    break;
  case (i32)0x8000000a:
    *(i32 *)data = NuSpecialGetVisibilityFn(&special_object->special);
    break;
  case (i32)0x8000000b:
    *(i32 *)data = NuSpecialGetCollision(&special_object->special);
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x0079e350
void EdRefSpecialObject::SetMemberData(void *object, i32 type, void *data,
                                       i32 size, i16 *changed) {
  EDSPECIALOBJECT_s *special_object = (EDSPECIALOBJECT_s *)object;
  CheckType(type);
  switch (member_offset) {
  case (i32)0x80000009:
    special_object->special = *(nuhspecial_s *)data;
    break;
  case (i32)0x8000000a:
    NuSpecialSetVisibility(&special_object->special, *(i32 *)data);
    break;
  case (i32)0x8000000b:
    NuSpecialSetCollision(&special_object->special, *(i32 *)data);
    break;
  }
}

// Types for the editor classes below (saga edlevelall.cpp / edlevelall.h);
// LB1's layouts, from the disassembly. Placeable is private to this file: its
// led_file is a byte here.
struct VuVec { // size 0x10
  union {
    struct {
      f32 x;
      f32 y;
      f32 z;
    };
    NUVEC xyz;
  };
  f32 w;
};

struct VuMtx {
  NUMTX matrix;
};

template <class T> class CSListLink {
public:
  CSListLink() {
    CSListLink *link = this;
    if (link != NULL) {
      link->next = NULL;
      link->previous = NULL;
    }
  }
  T *next;
  T *previous;
};

template <class T> class CSList {
public:
  CSList() : first(NULL), last(NULL), count(0) {}
  T *First();
  T *Last();
  void Clear() {
    last = NULL;
    first = NULL;
    count = 0;
  }
  void InsertBefore(T *entry, T *position);
  void InsertAfter(T *entry, T *position);
  void Remove(T *entry);
  i32 Count();

  T *first;
  T *last;
  i32 count;
};

// GLOBAL: LEGOBATMAN 0x02a125bf
char Placeable_CurrentLedFile;

struct EdString { // size 0x4
  char *data;     // 0x0
  EdString() : data(NULL) {}
  void Assign(char const *text); // 0x798d60
};

class Placeable { // size 0x18
public:
  i16 scene_id;    // 0x04
  u8 led_file;     // 0x06
  i32 attributes;  // 0x08
  EdString name;   // 0x0c
  EdString params; // 0x10
  u32 reserved_14; // 0x14

  Placeable()
      : scene_id(0), led_file(Placeable_CurrentLedFile), attributes(0),
        reserved_14(0) {}
  virtual ~Placeable();
  virtual Placeable *Clone(i32) const { return NULL; }
  virtual void Reset() {}
  virtual const char *GetName() const {
    const char *value = name.data ? name.data + 1 : NULL;
    return value ? value : "No Name";
  }
  virtual void SetName(const char *value) {}
  virtual f32 GetRadius() const { return 1.0f; }
  virtual void Unk18() {}
  virtual void SetInitialTransform(const struct VuMtx *) {}
  virtual void GetCurrentTransform(struct VuMtx *) const {}
  virtual void SetCurrentTransform(const struct VuMtx *) {}
};

class SpecialObject : public Placeable { // size 0x24
public:
  __forceinline SpecialObject() { NuSpecialClear(&special); }
  nuhspecial_s special; // 0x18
};

// theSceneObjectHelper.unknown_04 is its registered class.
struct EdClass;

class SceneObject : public SpecialObject { // size 0x2c
public:
  SceneObject();
  // The body of SceneObject() again, inlined where LoadSlot constructs one.
  __forceinline SceneObject(i32 owned);
  static void *operator new(size_t size);
  static void operator delete(void *memory);
  virtual Placeable *Clone(i32 attributes) const;
  i32 editor_owned; // 0x24
  i32 hidden;       // 0x28
};

template <class T> T *CSList<T>::First() { return first; }

template <class T> T *CSList<T>::Last() { return last; }

template <class T> void CSList<T>::Remove(T *entry) {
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

// A NULL position appends at the tail.
template <class T> void CSList<T>::InsertAfter(T *entry, T *position) {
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

// GLOBAL: LEGOBATMAN 0x02a126cd
extern u8 g_unk02a126cd; // saga: theLevelEditor.destroying_objects

class SceneInstance : public SceneObject, public CSListLink<SceneInstance> {
public:
  SceneInstance();
  static void *operator new(size_t size);
  static void operator delete(void *memory);
  const char *GetName() const;
  void SetName(const char *value);
  __declspec(align(16)) VuMtx initial_transform; // 0x40
  VuMtx current_transform;                       // 0x80
  i32 visibility;                                // 0xc0
};

struct SceneInstanceList : public CSList<SceneInstance> {};

// The registered editor classes (saga EdClassInterface); only slot 1 is
// evidenced here.
class SceneClassInterface {
public:
  virtual void Unk00(void *object, i32 scene_id, i32 a, i32 b, i32 c, i32 d);
  virtual void DefunctObject(void *object, i32 scene_id, i32 a, i32 b);
};

// GLOBAL: LEGOBATMAN 0x009a9340
extern i32 g_unk009a9340;
// GLOBAL: LEGOBATMAN 0x009a9314
extern SceneClassInterface **g_unk009a9314;

// saga EdSubSystem link: vptr, then the list's next/previous. Instances are
// never heap-deleted.
struct EdSubSystemLink : public CSListLink<EdSubSystemLink> {
  virtual ~EdSubSystemLink() {}
  static void operator delete(void *) {}
};

// theEdSystem.subsystems
struct EdSubSystemList {
  EdSubSystemLink *first;
  EdSubSystemLink *last;
  i32 count;
};

// LB1 theRegistry class table entry, 0x28 bytes.
struct EdClassEntry {
  char *name;             // 0x00
  i32 flags;              // 0x04
  u32 unknown_08;         // 0x08
  u32 members[6];         // 0x0c
  void *object_interface; // 0x24

  void AddType(EdRef *member);
};

// GLOBAL: LEGOBATMAN 0x009a930c
extern EdClassEntry *g_unk009a930c; // theRegistry.classes
// GLOBAL: LEGOBATMAN 0x009a9330
extern i32 g_unk009a9330; // theRegistry.class_count
// GLOBAL: LEGOBATMAN 0x02a12614
extern EdSubSystemList g_unk02a12614; // theEdSystem.subsystems
struct PlaceableObjectType {
  char *name;
  void *object_interface;
};
struct PlaceableHelperView {
  i32 object_type_count;
  u32 unknown_04;
  PlaceableObjectType object_types[1];

  void Initialise();
};
// GLOBAL: LEGOBATMAN 0x02a12620
extern PlaceableHelperView g_unk02a12620; // thePlaceableHelper

// The primary base of SceneObjectHelper (vtable 0x86805c).
struct SceneObjectClassBase {
  SceneObjectClassBase() : unknown_04(0) {}
  virtual ~SceneObjectClassBase() {}
  u32 unknown_04; // 0x04
};

struct SceneObjectInterface : public SceneObjectClassBase {
  SceneObjectInterface() : scene_id(-1) {}
  virtual ~SceneObjectInterface() {}
  i32 scene_id; // 0x08
};

class SceneObjectHelper : public SceneObjectInterface,
                          public EdSubSystemLink { // 0x0c
public:
  SceneObjectHelper();
  virtual void Unk04();
  virtual void Unk08();
  virtual void Unk0c();
  virtual void *GetNextObject(void *object);
  virtual SceneInstance *CreateObject(i32 a, i32 b, i32 c);
  virtual void DestroyObject(void *object, i32 flags);
  virtual void Unk1c();
  virtual void Unk20();
  virtual void Unk24();
  virtual void Unk28();
  virtual void Unk2c();
  virtual void Unk30();
  virtual void Unk34();
  virtual void Unk38();
  virtual void Unk3c();
  virtual void Unk40();
  virtual void Unk44();
  virtual void Unk48();
  virtual void Unk4c();
  virtual void ResetSlot(i32 index);
  void ClearScene();
  i32 GetObjectTotal() const;
  void LoadSlot(u32 slot);
  void Initialise();

  u32 unknown_18;
  u32 slots_1c[32]; // 0x1c
  u32 slots_9c[32]; // 0x9c
  u32 unknown_11c[1];
  i32 iteration_object_index; // 0x120
  i32 iteration_scene_index;  // 0x124
  char scene_filter[0x20];    // 0x128
  SceneInstanceList owned;    // 0x148
  i32 show_hidden_solid;      // 0x154
  i32 show_hidden_wire;       // 0x158
};

// GLOBAL: LEGOBATMAN 0x009a9350
extern SceneObjectHelper theSceneObjectHelper;
// GLOBAL: LEGOBATMAN 0x00969630
extern NUMTX g_unk00969630;

// FUNCTION: LEGOBATMAN 0x0079e3d0
SceneObject::SceneObject() {
  scene_id = (i16)theSceneObjectHelper.scene_id;
  editor_owned = 0;
}

// FUNCTION: LEGOBATMAN 0x0079e430
SceneInstance::SceneInstance() {
  scene_id = (i16)theSceneObjectHelper.scene_id;
  editor_owned = 1;
  NuMtxCopyInline(&initial_transform.matrix.m00, &g_unk00969630.m00);
  NuMtxCopyInline(&current_transform.matrix.m00, &g_unk00969630.m00);
  visibility = 1;
}

// FUNCTION: LEGOBATMAN 0x0079e490
const char *SceneInstance::GetName() const {
  return name.data != NULL ? name.data + 1 : NULL;
}

// FUNCTION: LEGOBATMAN 0x0079e4a0
void SceneInstance::SetName(const char *value) { name.Assign(value); }

// FUNCTION: LEGOBATMAN 0x0079e4c0
void SceneObjectHelper::ClearScene() {
  for (i32 index = 0; index < 32; index++) {
    ResetSlot(index);
    slots_1c[index] = 0;
    slots_9c[index] = 0;
  }
  SceneInstance *next;
  for (SceneInstance *instance = owned.first; instance != NULL;
       instance = next) {
    next = instance->next;
    if (instance->reserved_14 != 0) {
      g_unk02a126cd = 1;
      i32 scene = unknown_04;
      for (i32 index = 0; index < g_unk009a9340; index++) {
        g_unk009a9314[index]->DefunctObject(instance, scene, 0, 0);
      }
      DestroyObject(instance, 0);
      g_unk02a126cd = 0;
    }
  }
  owned.Clear();
}

// GLOBAL: LEGOBATMAN 0x02a125cc
extern ChainOwnerB *g_unk02a125cc;

void *SceneObject::operator new(size_t size) {
  return g_unk02a125cc->Alloc(size, 1, (i32) "SceneObject", 0);
}

inline void *SceneInstance::operator new(size_t size) {
  return g_unk02a125cc->Alloc(size, 1, (i32) "SceneInstance", 0);
}

inline void *EdRefConstruct::operator new(size_t size) {
  return g_unk02a125cc->Alloc(size, 1, (i32) "EdRef", 0);
}

// The pool as the class deletes use it: returns a block of an already rounded
// size to the free list for that size.
struct ScenePool : public ChainOwnerB {
  __forceinline void Free(void *memory, i32 size) {
    i32 slot = (size - 1) / 32;
    Unlink((char *)memory, size);
    *(ChainNodeB **)memory = bucket[slot];
    bucket[slot] = (ChainNodeB *)memory;
    count += 1;
    bucket_count[slot] += 1;
  }
  // ChainOwnerB::Release, inlined with the size rounded at run time.
  __forceinline void ReleaseBlock(void *memory, i32 size) {
    if (memory == NULL) {
      return;
    }
    i32 rounded = ((((size - 1) > 0 ? size - 1 : 0) / 32) + 1) * 32;
    i32 slot = (rounded - 1 > 0 ? rounded - 1 : 0) / 32;
    Unlink((char *)memory, rounded);
    if (slot < 0x8b) {
      *(ChainNodeB **)memory = bucket[slot];
      bucket[slot] = (ChainNodeB *)memory;
      count++;
      bucket_count[slot]++;
      return;
    }
    i32 used = Fn590ca0((ChainNodeB *)memory, rounded);
    if (used > peak) {
      peak = used;
    }
  }
  __forceinline void Delete(void *memory, i32 size) {
    if (memory == NULL) {
      return;
    }
    Free(memory, size);
  }
};

inline void SceneObject::operator delete(void *memory) {
  ((ScenePool *)g_unk02a125cc)->Delete(memory, 0x40);
}

inline void SceneInstance::operator delete(void *memory) {
  ((ScenePool *)g_unk02a125cc)->Delete(memory, 0xe0);
}

struct PortalRefOut;
struct RiaScene;
i32 NuGScnNumSpecials(RiaScene *scene);
void NuGScnGetSpecial(PortalRefOut *out, RiaScene *scene, i32 idx);

struct SceneSlotEntry {
  RiaScene *scene; // 0x00
  i32 unknown_04_0 : 3;
  i32 visible : 1;
  i32 unknown_04_4 : 28;
  u32 unknown_08[0x28];
};

// GLOBAL: LEGOBATMAN 0x02a1277c
extern SceneSlotEntry g_unk02a1277c[32];

__forceinline SceneObject::SceneObject(i32 owned) {
  scene_id = (i16)theSceneObjectHelper.scene_id;
  editor_owned = owned;
}

// FUNCTION: LEGOBATMAN 0x0079e570
void SceneObjectHelper::LoadSlot(u32 slot) {
  if (slot > 0x1f) {
    return;
  }
  RiaScene *scene = g_unk02a1277c[slot].scene;
  if (scene == NULL) {
    return;
  }
  i32 count = NuGScnNumSpecials(scene);
  slots_9c[slot] = count;
  slots_1c[slot] = (u32)g_unk02a125cc->Alloc(
      count * 4, 1,
      (i32) "c:\\tt\\legobatman1_clean\\batman_resub2\\gameapi\\edlevel\\"
            "edspecial.cpp",
      0x173);
  for (i32 index = 0; index < (i32)slots_9c[slot]; index++) {
    SceneObject *object = new SceneObject(0);
    ((SceneObject **)slots_1c[slot])[index] = object;
    NuGScnGetSpecial((PortalRefOut *)&object->special, scene, index);
    object->attributes = 0x12400000;
    object->led_file = (char)slot;
    NuSpecialSetAppData(&object->special, object);
    i32 scene_id_copy = unknown_04;
    for (i32 client = 0; client < g_unk009a9340; client++) {
      g_unk009a9314[client]->Unk00(object, scene_id_copy, 0, 0, 0, 0);
    }
    unknown_11c[0]++;
  }
}

struct EdClass;
class EdStream;

// theEdRegistry (0x799ce0 is NotifyDestroyObject, see unk_007994c0.cpp).
class EdStream;
struct EdClass;

// theRegistry's type table entry (saga EdType).
struct EdType { // size 0x10
  char *name;   // 0x0
  i32 size;     // 0x4
  void (*serialise)(EdStream &stream, void *data, i32 size, i32 type_id); // 0x8
  void (*extra)();                                                        // 0xc
};

struct EdNameMapping {
  char *source;
  char *destination;
};

struct EdDefunctListEntry : public CSListLink<EdDefunctListEntry> {
  EdClass *object_class; // 0x8
  void *object;          // 0xc
};

struct EdDefunctInterfaceView;

struct EdRegistry { // size 0x60
  static void *operator new(size_t, void *memory) { return memory; }
  EdRegistry() {
    unknown_04 = 0x10;
    unknown_08 = 0x10;
    unknown_0c = 0x10;
  }
  i32 initialised; // 0x00
  i32 unknown_04;
  i32 unknown_08;
  i32 unknown_0c;
  u32 unknown_10[2];
  EdType *types;           // 0x18
  EdClassEntry *classes;   // 0x1c
  EdNameMapping *mappings; // 0x20
  u32 unknown_24[5];
  i32 type_count; // 0x38
  u32 unknown_3c;
  i32 class_count; // 0x40
  u32 unknown_44;
  i32 mapping_count; // 0x48
  u32 unknown_4c[2];
  CSList<EdDefunctListEntry> defunct_objects; // 0x54

  void GetStreamClassMapping(EdStream &stream, i32 *mapping, i32 &count,
                             i32 capacity);
  u8 *FindTable1cEntry(char *name);
  char *MapName(char *name);
  u8 *FindTable18Entry(char *name);

  EdType *GetType(i32 id) {
    if (id >= 0 && id < type_count) {
      return &types[id];
    }
    return NULL;
  }
  EdClass *GetClass(i32 id) {
    if (id >= 0 && id < class_count) {
      return (EdClass *)&classes[id];
    }
    return NULL;
  }

  void Serialise(EdStream &stream);
  void SerialiseObjects(EdStream &stream, EdRegistry *source);
  void Initialise(VARIPTR &buffer, VARIPTR &buffer_end, i32 table_1c_capacity,
                  i32 table_18_capacity, i32 mapping_capacity,
                  i32 notifier_capacity, i32 table_14_capacity);
  void RegisterBaseTypes();
  void DefunctObject(EdDefunctInterfaceView *object_interface, void *object,
                     i32 index, i32 flags);
  void NotifyDefunctObject(void *object, EdClass *object_class, i32 flags);
  void NotifyDestroyObject(void *object, EdClass *object_class, i32 index,
                           i32 flags);
  void NotifyCreateObject(void *object, EdClass *object_class, void *source,
                          i32 index, i32 context, i32 flags);
  void *CreateObject(struct EdClassInterface *object_interface, void *source,
                     i32 index, i32 guid, i32 flags); // 0x79da20
  void *Unk_007a06d0(struct EdClassInterface *object_interface, void *source,
                     i32 flags);
};

// GLOBAL: LEGOBATMAN 0x009a92f0
extern EdRegistry g_unk009a92f0;

static inline void SceneDefunctObject(void *object, i32 scene) {
  for (i32 client = 0; client < g_unk009a9340; client++) {
    g_unk009a9314[client]->DefunctObject(object, scene, 0, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x0079e700
void SceneObjectHelper::ResetSlot(i32 index) {
  SceneInstance *following;
  SceneInstance *instance = owned.first;
  while (instance != NULL) {
    following = instance->next;
    if ((char)instance->led_file == index) {
      g_unk02a126cd = 1;
      g_unk009a92f0.NotifyDestroyObject(instance, (EdClass *)unknown_04, 0, 0);
      DestroyObject(instance, 0);
      g_unk02a126cd = 0;
    }
    instance = following;
  }
  i32 count = slots_9c[index];
  for (i32 i = 0; i < count; i++) {
    SceneObject *object = ((SceneObject **)slots_1c[index])[i];
    NuSpecialSetAppData(&object->special, 0);
    SceneDefunctObject(((SceneObject **)slots_1c[index])[i], unknown_04);
    if (object != NULL) {
      delete object;
    }
    unknown_11c[0]--;
  }
  ((ScenePool *)g_unk02a125cc)
      ->ReleaseBlock((void *)slots_1c[index], slots_9c[index] * 4);
  slots_1c[index] = 0;
  slots_9c[index] = 0;
}

// FUNCTION: LEGOBATMAN 0x0079e8e0
i32 SceneObjectHelper::GetObjectTotal() const {
  return owned.count + unknown_11c[0];
}

// FUNCTION: LEGOBATMAN 0x0079e8f0
void *SceneObjectHelper::GetNextObject(void *object) {
  if (object == NULL) {
    iteration_object_index = 0;
    iteration_scene_index = 0;
  } else {
    iteration_object_index++;
  }
  while (iteration_scene_index < 32) {
    while (iteration_object_index < (i32)slots_9c[iteration_scene_index]) {
      if (((SceneObject **)
               slots_1c[iteration_scene_index])[iteration_object_index]
              ->hidden == 0) {
        if (scene_filter[0] == 0 ||
            NuStrIStr((char *)((SceneObject **)slots_1c[iteration_scene_index])
                          [iteration_object_index]
                              ->GetName(),
                      scene_filter) == NULL) {
          return ((SceneObject **)
                      slots_1c[iteration_scene_index])[iteration_object_index];
        }
      }
      iteration_object_index++;
    }
    iteration_scene_index++;
    iteration_object_index = 0;
  }
  if (object != NULL) {
    if (((SceneObject *)object)->editor_owned == 0) {
      return owned.first;
    }
    return ((SceneInstance *)object)->next;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0079ea20
SceneInstance *SceneObjectHelper::CreateObject(i32 a, i32, i32) {
  SceneInstance *object = new SceneInstance;
  if (object != NULL) {
    owned.InsertAfter(object, NULL);
    if (a != 0) {
      object->SetName((const char *)a);
    } else {
      object->SetName("object");
    }
  }
  return object;
}

// FUNCTION: LEGOBATMAN 0x0079eac0
void SceneObjectHelper::DestroyObject(void *object, i32) {
  SceneInstance *instance = (SceneInstance *)object;
  g_unk02a126cd = 1;
  if (instance->editor_owned == 0) {
    return;
  }
  owned.Remove(instance);
  delete instance;
}

#define EDSPLINE_FILE                                                          \
  ((i32) "c:\\tt\\legobatman1_clean\\batman_resub2\\gameapi\\edlevel\\"        \
         "edspline.cpp")

class SplineObject;

struct SplineKnot : public CSListLink<SplineKnot> { // size 0x50
  static void *operator new(size_t size) {
    return g_unk02a125cc->Alloc(size, 1, (i32) "SplineKnot", 0);
  }

  static void operator delete(void *memory);

  SplineKnot() { led_file = Placeable_CurrentLedFile; }

  void Smooth();

  __declspec(align(16)) VuVec position; // 0x10
  VuVec in_tangent;                     // 0x20
  VuVec out_tangent;                    // 0x30
  SplineObject *spline;                 // 0x40
  i16 led_file;                         // 0x44
};

inline void SplineKnot::operator delete(void *memory) {
  ((ScenePool *)g_unk02a125cc)->Delete(memory, 0x60);
}

struct SplineKnotList : public CSList<SplineKnot> {
  i32 GetPoint(i32 index, VuVec &point);
  ~SplineKnotList() throw();
};

class SplinePointBlock : public CSListLink<SplinePointBlock> { // size 0x18
public:
  static void *operator new(size_t size) {
    return g_unk02a125cc->Alloc(size, 1, (i32) "SplinePointBlock", 0);
  }

  SplinePointBlock();
  SplinePointBlock(i32 requested_capacity);
  virtual ~SplinePointBlock() {
    if (points != NULL) {
      g_unk02a125cc->Release((ChainNodeB *)points, capacity * sizeof(VuVec), 0);
    }
  }
  static void operator delete(void *memory) {
    ((ScenePool *)g_unk02a125cc)->Free(memory, 0x20);
  }

  i32 capacity;    // 0x0c
  i32 point_count; // 0x10
  VuVec *points;   // 0x14
};

// An alternative, flat point array: i16 count at +0, 12-byte points at +8.
struct SplinePointArray {
  i16 count; // 0x00
  i16 unknown_02;
  u32 unknown_04;
  NUVEC *points; // 0x08
};

struct SplinePointList : public CSList<SplinePointBlock> {
  i32 Count();
  void AddPoint(VuVec &point);
  void Clear();
  i32 GetPoint(i32 index, VuVec &point);

  SplinePointArray *array; // 0x0c
};

f32 BezierLineLength(VuVec &start, VuVec &first_control, VuVec &end,
                     VuVec &second_control);
void BezierLinePos(VuVec &result, VuVec &start, VuVec &first_control,
                   VuVec &end, VuVec &second_control, f32 t);

class SplineObject { // size unknown
public:
  virtual ~SplineObject();
  virtual void Unk04();
  virtual void Unk08();
  virtual const char *GetName();
  virtual void SetName(const char *name);
  i16 scene_id;           // 0x04
  char led_file;          // 0x06
  u32 attributes;         // 0x08
  u32 unknown_0c[3];      // 0x0c
  SplineObject *next;     // 0x18
  SplineObject *previous; // 0x1c
  SplineKnotList knots;   // 0x20
  SplinePointList points; // 0x2c
  u32 unknown_3c;         // 0x3c
  VuVec centre;           // 0x40
  f32 step;               // 0x50
  f32 height;             // 0x54
  i32 drop;               // 0x58
  i32 closed;             // 0x5c

  void DropPoint(VuVec &point);
  i32 ContainsPoint(VuVec *point);
  void GenBezierPoints();
  void GenLinearPoints();
  void ReverseKnots();
  void GenPointsAndCentre();
  void SmoothKnots();
  SplineObject *Clone(i32 unused);
};

// Editor streams (saga edlevelall.h); LB1's EdStream is 0x24 bytes.
struct MemoryBuffer { // size 0x10
  VARIPTR *position;  // 0x0
  VARIPTR *end;       // 0x4
  u32 used;           // 0x8
  u32 remaining;      // 0xc

  MemoryBuffer() {
    position = NULL;
    end = NULL;
  }

  void *Allocate(u32 size) {
    void *allocation = NULL;
    if (size < end->addr - position->addr) {
      position->addr = (position->addr + 15) & ~15;
      allocation = position->void_ptr;
      position->addr += size;
      memset(allocation, 0, size);
      used += size;
      remaining -= size;
    }
    return allocation;
  }

  void Skip(u32 size) {
    if (size < end->addr - position->addr) {
      position->addr += size;
      used += size;
      remaining -= size;
    }
  }

  void Set(VARIPTR *start, VARIPTR *limit) {
    position = start;
    end = limit;
    used = 0;
    remaining = end->addr - position->addr;
  }
};

class EdStream { // size 0x24
public:
  EdStream(MemoryBuffer *buffer, MemoryBuffer *secondary) {
    memory_buffer = buffer;
    secondary_buffer = secondary;
    version = 6;
    mode = 0;
    swap_endianness = 0;
    flags = 0;
  }
  virtual ~EdStream() {}
  virtual i32 Eat(i32, i32) = 0;
  virtual i32 SerialiseBuffer(void *data, i32 size, i32 count) = 0;
  // Overloaded virtuals are laid out in reverse declaration order.
  virtual i32 SerialiseString(char *text, i32 count) = 0;
  virtual i32 SerialiseString(char **text) = 0;
  virtual i32 SerialiseString(char **text, i32 count) = 0;
  virtual char const *BeginBlock(char const *name) = 0;
  virtual void EndBlock() = 0;

  i32 version;                    // 0x04
  i32 mode;                       // 0x08
  i32 swap_endianness;            // 0x0c
  i32 led_file;                   // 0x10
  i32 layer;                      // 0x14
  MemoryBuffer *memory_buffer;    // 0x18
  MemoryBuffer *secondary_buffer; // 0x1c
  i32 flags;                      // 0x20
};

class EdOutputStream : public EdStream {
public:
  EdOutputStream() : EdStream(NULL, NULL) { mode = 2; }
  virtual i32 SerialiseString(char *text, i32 count);
  virtual i32 SerialiseString(char **text);
  virtual i32 SerialiseString(char **text, i32 count);
};

class EdInputStream : public EdStream {
public:
  EdInputStream(MemoryBuffer *buffer, MemoryBuffer *secondary)
      : EdStream(buffer, secondary) {
    mode = 1;
  }
  virtual i32 SerialiseString(char *text, i32 count);
  virtual i32 SerialiseString(char **text);
  virtual i32 SerialiseString(char **text, i32 count);
};

// EdMessage / EdTrace: 0x7958f0 takes strings, 0x7958e0 nothing; both are
// cdecl and empty in the release build.
// Stand-in for 0x007958f0 (lives in batman/job_occlusion.cpp): the callers
// keep registers across the call only when they see the body is empty. Not
// static, or the arguments are dropped.
void Unk007958f0(char *a, ...) {}
// Stand-in for 0x007958e0 (lives in batman/job_occlusion.cpp), same reason.
static void Unk007958e0(...) {}
void Unk_HookUser_007958e0(void *p) { Unk007958e0(p); }

template <class T, i32 N> class EdStack {
public:
  EdStack() {
    EdStack *stack = this;
    if (stack != NULL) {
      stack->count = 0;
    }
  }
  i32 Count() { return count; }
  void Push(T item) {
    if (count < N) {
      items[count++] = item;
    } else {
      Unk007958e0();
    }
  }
  T Pop() {
    if (count < 1) {
      Unk007958e0();
    }
    return items[--count];
  }
  T &Top() {
    if (count < 1) {
      Unk007958e0();
    }
    return items[count - 1];
  }

  T items[N];
  i32 count;
};

class EdFileOutputStream : public EdOutputStream {
public:
  EdFileOutputStream() { file = 0; }
  void Open(i32 handle);
  void Close() { file = 0; }
  virtual i32 Eat(i32 size, i32 count);
  virtual i32 SerialiseBuffer(void *data, i32 size, i32 count);
  virtual char const *BeginBlock(char const *name);
  virtual void EndBlock();

  EdStack<i32, 8> block_positions; // 0x24
  i32 file;                        // 0x48
};

class EdFileInputStream : public EdInputStream {
public:
  struct Block { // size 0xc
    i32 position;
    i32 size;
    i32 name_offset;
  };

  EdFileInputStream(MemoryBuffer *buffer, MemoryBuffer *secondary)
      : EdInputStream(buffer, secondary) {
    file = 0;
    name_length = 0;
    pending = 0;
  }
  void Close() { file = 0; }

  virtual i32 Eat(i32 size, i32 count);
  virtual i32 SerialiseBuffer(void *data, i32 size, i32 count);
  virtual char const *BeginBlock(char const *name);
  virtual void EndBlock();
  void Open(i32 handle);

  EdStack<Block, 8> blocks; // 0x24
  char block_names[256];    // 0x88
  i32 name_length;          // 0x188
  Block pending_block;      // 0x18c
  i32 pending;              // 0x198
  i32 file;                 // 0x19c
};

i32 NuFilePos(i32 file);
i32 NuFileOpen(char *path, i32 mode);
void NuFileClose(i32 file);
i32 NuFileWrite(i32 file, void *data, i32 size);
i32 NuMemFileOpen(void *buf, i32 size, i32 mode);
i32 NuFileExtractPath(char *dest, char *path);
i32 NuFileExtractFile(char *dest, char *path);
extern "C" i32 NuFileLoadBuffer(char *name, void *buffer, i32 size);
int sprintf(char *buf, const char *fmt, ...);

struct ClassEditorView {
  void Serialise(EdStream &stream);
  void Unk796910(MemoryBuffer *a, MemoryBuffer *b);
  void Unk796960(MemoryBuffer *a, MemoryBuffer *b);
  void Unk7969b0();
  void Unk7969f0();
};
// GLOBAL: LEGOBATMAN 0x009a92e0
extern ClassEditorView theClassEditor;

struct ClassObjectList;
// GLOBAL: LEGOBATMAN 0x009a9304
extern char *g_unk009a9304;
// GLOBAL: LEGOBATMAN 0x009a9320
extern i32 g_unk009a9320;
__int64 NuFileSeek(i32 file, __int64 offset, i32 whence);

struct EdRefAttribute : EdRef {
  i32 GetAttributeData(void *object, i32 attribute, i32 requested_type,
                       void *data, i32 data_size);
};

struct EdMember { // size 0x8
  void *object;
  EdRefAttribute *reference;

  __forceinline i32 GetAttributeValue(i32 attribute, i32 requested_type,
                                      void *data, i32 data_size) {
    return reference->GetAttributeData(object, attribute, requested_type, data,
                                       data_size);
  }
};

struct EdClass;

struct EdClass { // size 0x28
  char *name;
  i32 flags;
  u32 unknown_08;
  CSList<EdRef> members;  // 0x0c
  u32 unknown_18[3];      // 0x18
  void *object_interface; // 0x24

  void Serialise(EdStream &stream, i32 *class_mapping);
  void SerialiseObject(EdStream &stream, void *object, EdClass *stream_class,
                       EdRegistry *source);
  void AddType(EdRef *member);
  EdRef *FindTypeRef(char *member_name, i32 recursive);
  i32 FindMember(EdMember *result, void *object, i32 attributes, i32 recursive);
  i32 GetStreamClasses(EdStream &stream, i32 *stream_classes, i32 &count,
                       i32 capacity);
  void SerialiseObject(EdStream &stream, void *object);
  void CopyObject(void *destination, void *source);
  void *FindObject(char *object_name);
  i32 Unk_007a0680(void *object, i32 attribute, i32 requested_type, void *data,
                   i32 data_size);

  // saga-pc's EdClass::GetAttributeData with 0x7994f0 left out of line.
  __forceinline i32 ForwardAttributeData(void *object, i32 attribute,
                                         i32 requested_type, void *data,
                                         i32 data_size) {
    EdMember member;
    if (FindMember(&member, object, attribute, 1)) {
      return member.GetAttributeValue(attribute, requested_type, data,
                                      data_size);
    }
    return 0;
  }

  __forceinline i32 GetAttributeData(void *object, i32 attribute,
                                     i32 requested_type, void *data,
                                     i32 data_size) {
    EdMember member;
    if (FindMember(&member, object, attribute, 1)) {
      EdRef *reference = (EdRef *)member.reference;
      if ((reference->attributes & attribute) != 0) {
        // Attribute 8 asks a matrix member for its translation.
        if ((attribute & 8) != 0) {
          __declspec(align(16)) NUMTX matrix;
          reference->GetMemberData(member.object, requested_type, &matrix, 0);
          memcpy(data, &matrix.m30, 4 * sizeof(float));
          return 1;
        }
        reference->GetMemberData(member.object, requested_type, data,
                                 data_size);
        return 1;
      }
    }
    return 0;
  }
};

struct ClassObject { // size 0xc
  EdClass *ed_class;
  void *object;
  EdRefAttribute *reference;

  i32 GetAttributeData(i32 attribute, i32 requested_type, void *data,
                       i32 data_size);
  void Set(char *name);
  void GetName(char *destination, i32 size);
};

struct SplineObjectList : public CSList<SplineObject> {};

struct EdClassInterface {
  EdClassInterface();
  virtual ~EdClassInterface() {}

  f32 DistanceToObject(VuVec &origin, VuVec &direction, void *object,
                       EdRef **reference);
  f32 DistanceToObject(VuVec &origin, void *object, EdRef **reference);

  EdClass *object_class; // 0x04
};

struct SplineHelper : public EdClassInterface { // size 0x20
  SplineHelper();
  virtual ~SplineHelper() {}
  virtual void ClearScene();
  virtual void Unk08();
  virtual void Unk0c();
  virtual void *GetNextObject(void *current);
  virtual SplineObject *CreateObject(i32 a, i32 b, i32 c);
  virtual void DestroyObject(void *object, i32 flags);
  virtual void Unk1c();
  virtual void Unk20();
  virtual void Unk24(void *object, i32 flags);
  virtual void Unk28();
  virtual void Unk2c();
  virtual void Unk30();
  virtual void Unk34();
  virtual void Unk38();
  virtual void Unk3c();
  virtual void Unk40();
  virtual void Unk44();
  virtual void Unk48();
  virtual void Unk4c();
  virtual void ClearLevel(i32 level);
  virtual void Unk54(i32 a, i32 b);
  virtual void Unk58();
  virtual void GeneratePoints(i32 a, i32 b);

  u32 unknown_08;
  SplineObjectList objects; // 0x0c
  i32 auto_generate_points; // 0x18
  u32 unknown_1c;

  void SerialiseObject(EdStream &stream, void *object);
  i32 GetObjectCount() const;
  void Initialise();
  void LoadSceneSplines(u32 slot);
  SplineObject *Unk_0079ff10(const char *name);
  i32 Unk_0079ff50(char *name, SplineObject **found, i32 capacity);
};

struct KnotHelper { // size 0x14
  virtual void Unk00();
  virtual void Unk04();
  virtual i32 GetObjectCount();
  virtual void Unk0c();
  virtual void Unk10();
  virtual void Unk14();
  EdClass *object_class;
  EdRef *position_member;    // 0x08
  EdRef *in_tangent_member;  // 0x0c
  EdRef *out_tangent_member; // 0x10

  void *GetNextObject(void *current);
  virtual void DestroyObject(void *object, i32 flags);
};

// GLOBAL: LEGOBATMAN 0x009a94b0
extern SplineHelper theSplineHelper;
// GLOBAL: LEGOBATMAN 0x009a94d0
extern KnotHelper theKnotHelper;

void Unk796af0(void);
void NuPrimFlushCount2(void);
// GLOBAL: LEGOBATMAN 0x02a125c0
// The draw state is private to this TU here: SubRender only schedules like the
// original when the compiler knows nothing else aliases it.
static i32 g_unk02a125c0;
// GLOBAL: LEGOBATMAN 0x02a125c4
static i32 NewMtl;
// GLOBAL: LEGOBATMAN 0x02a126c4
extern i32 g_unk02a126c4;

// Slot 14 draws a scene instance.
struct SceneInstanceRenderView {
  virtual void Unk00();
  virtual void Unk04();
  virtual void Unk08();
  virtual void Unk0c();
  virtual void Unk10();
  virtual void Unk14();
  virtual void Unk18();
  virtual void Unk1c();
  virtual void Unk20();
  virtual void Unk24();
  virtual void Unk28();
  virtual void Unk2c();
  virtual void Unk30();
  virtual void Unk34();
  virtual void Render(void *context);
};

// SceneObjectHelper as seen from its EdSubSystemLink base (this + 0x0c).
struct SceneObjectSubSystemView {
  u8 unknown_000[0x13c];
  SceneInstanceList owned; // 0x13c
  i32 show_hidden_solid;   // 0x148

  void SubRender();
};

static inline void EdDrawBegin(i32 mtl) {
  Unk796af0();
  g_unk02a125c0 = 1;
  NewMtl = mtl;
}

static inline void EdDrawEnd() {
  if (g_unk02a125c0 != 0) {
    if (g_unk02a125c0 == 2 || g_unk02a125c0 == 3) {
      NuPrimFlushCount2();
    }
    g_unk02a125c0 = 0;
  }
}

// Objects outside any scene are always visible.
static inline i32 SceneSlotVisible(i32 scene) {
  if (scene < 0) {
    return 1;
  }
  if (scene < 32) {
    return g_unk02a1277c[scene].visible;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0079eb30
void SceneObjectSubSystemView::SubRender() {
  for (SceneInstance *object = owned.first; object != NULL;
       object = object->next) {
    if (object->hidden != 0) {
      continue;
    }
    if (SceneSlotVisible((char)object->led_file) != 0) {
      if (object->visibility == 0 &&
          (show_hidden_solid == 0 || g_unk02a126c4 == 0)) {
        continue;
      }
      EdDrawBegin(0);
      ((SceneInstanceRenderView *)object)->Render(NULL);
      EdDrawEnd();
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0079ebe0
__declspec(noinline) SplinePointBlock::SplinePointBlock() {
  capacity = 16;
  points = (VuVec *)g_unk02a125cc->Alloc(capacity * sizeof(VuVec), 1,
                                         EDSPLINE_FILE, 0x105);
}

// SYNTHETIC: LEGOBATMAN 0x0079ec30 SplinePointBlock::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x0079ec90
SplinePointBlock::SplinePointBlock(i32 requested_capacity) {
  capacity = requested_capacity;
  points = (VuVec *)g_unk02a125cc->Alloc(requested_capacity * sizeof(VuVec), 1,
                                         EDSPLINE_FILE, 0x10b);
}

// FUNCTION: LEGOBATMAN 0x0079ece0
inline i32 SplinePointList::Count() {
  i32 total = 0;
  if (array != NULL) {
    total = array->count;
  } else {
    for (SplinePointBlock *block = first; block != NULL; block = block->next) {
      total += block->point_count;
    }
  }
  return total;
}

// FUNCTION: LEGOBATMAN 0x0079ed00
i32 SplinePointList::GetPoint(i32 index, VuVec &point) {
  if (array != NULL) {
    if (index >= 0 && index < array->count) {
      NUVEC *source = &array->points[index];
      *(NUVEC *)&point = *source;
      return 1;
    }
  } else {
    for (SplinePointBlock *block = first; block != NULL; block = block->next) {
      if (index < block->point_count) {
        VuVec *source = &block->points[index];
        point.x = source->x;
        point.y = source->y;
        point.z = source->z;
        point.w = source->w;
        return 1;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0079ed80
void SplinePointList::AddPoint(VuVec &point) {
  SplinePointBlock *block;
  VuVec *slot;
  for (block = first; block != NULL; block = block->next) {
    if (block->point_count < block->capacity) {
      slot = &block->points[block->point_count++];
      slot->x = point.x;
      slot->y = point.y;
      slot->z = point.z;
      slot->w = point.w;
      return;
    }
  }
  block = new SplinePointBlock;
  if (block != NULL) {
    slot = &block->points[block->point_count++];
    slot->x = point.x;
    slot->y = point.y;
    slot->z = point.z;
    slot->w = point.w;
    InsertAfter(block, NULL);
  }
}

// FUNCTION: LEGOBATMAN 0x0079eea0
void SplinePointList::Clear() {
  SplinePointBlock *next;
  for (SplinePointBlock *block = first; block != NULL; block = next) {
    next = block->next;
    if (block->capacity == 16) {
      Remove(block);
      delete block;
    } else {
      block->point_count = 0;
    }
  }
}

static inline void VuVecCopy(VuVec &destination, const VuVec &source) {
  destination.x = source.x;
  destination.y = source.y;
  destination.z = source.z;
  destination.w = source.w;
}

// FUNCTION: LEGOBATMAN 0x0079ef00
i32 SplineKnotList::GetPoint(i32 index, VuVec &point) {
  SplineKnot *knot = first;
  while (index != 0) {
    if (knot == NULL) {
      return 0;
    }
    index--;
    knot = knot->next;
  }
  if (knot != NULL) {
    VuVecCopy(point, knot->position);
    return 1;
  }
  return 0;
}

// Stand-in for 0x0079ca70 (lives in unk_007994c0.cpp): ReverseKnots keeps the
// list's members in registers only when it sees the body.
SplineKnotList::~SplineKnotList() throw() {
  SplineKnot *knot;
  while ((knot = first) != NULL) {
    Remove(knot);
    delete knot;
  }
}

// FUNCTION: LEGOBATMAN 0x0079ef50
void SplineObject::ReverseKnots() {
  SplineKnotList reversed = knots;
  knots.Clear();
  SplineKnot *knot;
  while ((knot = reversed.Last()) != NULL) {
    reversed.Remove(knot);
    knot->previous = knots.last;
    if (knots.last != NULL) {
      knots.last->next = knot;
    }
    knots.last = knot;
    if (knots.first == NULL) {
      knots.first = knot;
    }
    knots.count++;
  }
}

// FUNCTION: LEGOBATMAN 0x0079f000
void SplineObject::DropPoint(VuVec &point) {
  if (drop != 0) {
    __declspec(align(16)) VuVec start;
    start.x = point.x;
    start.y = point.y;
    start.z = point.z;
    point.y -= 10.0;
  }
}

// FUNCTION: LEGOBATMAN 0x0079f030
void SplineObject::GenLinearPoints() {
  points.Clear();
  VuVec point;
  SplineKnot *knot;
  for (knot = knots.first; knot != NULL; knot = knot->next) {
    point.x = knot->position.x;
    point.y = knot->position.y;
    point.z = knot->position.z;
    point.w = knot->position.w;
    DropPoint(point);
    point.y += height;
    points.AddPoint(point);
  }
  if (closed != 0 && knots.first != NULL) {
    knot = knots.first;
    point.x = knot->position.x;
    point.y = knot->position.y;
    point.z = knot->position.z;
    point.w = knot->position.w;
    DropPoint(point);
    point.y += height;
    points.AddPoint(point);
  }
}

// FUNCTION: LEGOBATMAN 0x0079f100
void SplineObject::GenBezierPoints() {
  i32 closing = 0;
  points.Clear();
  f32 distance = 0.0f;
  SplineKnot *start = knots.first;
  if (start == NULL) {
    return;
  }
  SplineKnot *end = start->next;
  while (start != NULL && end != NULL) {
    f32 length = BezierLineLength(start->position, start->out_tangent,
                                  end->position, end->in_tangent);
    for (; distance < length; distance += step) {
      VuVec point;

      BezierLinePos(point, start->position, start->out_tangent, end->position,
                    end->in_tangent, distance);
      DropPoint(point);
      point.y += height;
      points.AddPoint(point);
    }
    distance -= length;
    start = end;
    end = end->next;
    if (closing) {
      return;
    }
    if (end == NULL && closed != 0) {
      end = knots.first;
      closing = 1;
    }
  }
}

#define EDREF_SPLINE_STEP ((i32)0x80000001)
#define EDREF_SPLINE_HEIGHT ((i32)0x80000002)
#define EDREF_SPLINE_DROP ((i32)0x80000003)
#define EDREF_SPLINE_CLOSED ((i32)0x80000004)

// EdRef::GetMemberData (0x79d600), visible here so it is inlined.
inline void EdRef::GetMemberData(void *object, i32 requested_type, void *data,
                                 i32 data_size) {
  void *member = (u8 *)object + member_offset;
  i32 type_size = GetTypeSize(requested_type, data_size);
  if (member != 0) {
    if (attributes & 0x40000000)
      member = *(void **)member;
    NuMemCpy(data, member, type_size);
  }
}

static inline f32 SplineSafeDivide(f32 numerator, f32 denominator) {
  if (numerator == 0.0f || denominator == 0.0f) {
    return 0.0f;
  }
  return numerator / denominator;
}

#define SPLINE_CROSSING(a, b)                                                  \
  if ((a.x < px && b.x >= px) || (a.x > px && b.x <= px)) {                    \
    if (a.z >= pz && b.z >= pz) {                                              \
      crossings++;                                                             \
    } else if (a.z >= pz || b.z >= pz) {                                       \
      t = SplineSafeDivide(px - a.x, b.x - a.x);                               \
      f32 hit = (b.z - a.z) * t + a.z;                                         \
      if (hit >= pz) {                                                         \
        crossings++;                                                           \
      }                                                                        \
    }                                                                          \
  }

// FUNCTION: LEGOBATMAN 0x0079f210
i32 SplineObject::ContainsPoint(VuVec *point) {
  SplinePointList *list = &points;
  i32 i = 0;
  i32 crossings = 0;
  f32 t;
  i32 last = list->Count();
  f32 px = point->x;
  f32 pz = point->z;
  __declspec(align(16)) VuVec a;
  VuVec b;
  list->GetPoint(i, a);
  list->GetPoint(i + 1, b);
  last--;
  while (i < last) {
    SPLINE_CROSSING(a, b);
    i++;
    list->GetPoint(i, a);
    list->GetPoint(i + 1, b);
  }
  if (closed == 0) {
    list->GetPoint(last, a);
    if (list->array != NULL) {
      if (list->array->count > 0) {
        NUVEC *first_point = list->array->points;
        *(NUVEC *)&b = *first_point;
      }
    } else {
      for (SplinePointBlock *block = list->first; block != NULL;
           block = block->next) {
        if (block->point_count > 0) {
          VuVec *first_point = block->points;
          b.x = first_point->x;
          b.z = first_point->z;
          break;
        }
      }
    }
    SPLINE_CROSSING(a, b);
  }
  return crossings & 1;
}

struct EdRefSpline : EdRefConstruct {
  EdRefSpline(char *type_name, char *member_name, i32 offset, i32 member_size,
              i32 member_attributes, EdControl *member_control) throw();
  void GetMemberData(void *object, i32 type, void *data, i32 size);
  void SetMemberData(void *object, i32 type, void *data, i32 size,
                     i16 *changed);
};

// FUNCTION: LEGOBATMAN 0x0079f590
void EdRefSpline::GetMemberData(void *object, i32 requested_type, void *data,
                                i32 data_size) {
  SplineObject *spline = static_cast<SplineObject *>(object);
  CheckType(requested_type);
  switch (member_offset) {
  case EDREF_SPLINE_STEP:
    *static_cast<f32 *>(data) = spline->step;
    break;
  case EDREF_SPLINE_HEIGHT:
    *static_cast<f32 *>(data) = spline->height;
    break;
  case EDREF_SPLINE_DROP:
    *static_cast<i32 *>(data) = spline->drop != 0;
    break;
  case EDREF_SPLINE_CLOSED:
    *static_cast<i32 *>(data) = spline->closed;
    break;
  default:
    EdRef::GetMemberData(object, requested_type, data, data_size);
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x0079f650
void EdRefSpline::SetMemberData(void *object, i32 requested_type, void *data,
                                i32 data_size, i16 *) {
  SplineObject *spline = static_cast<SplineObject *>(object);
  CheckType(requested_type);
  switch (member_offset) {
  case EDREF_SPLINE_STEP:
    spline->step = *static_cast<f32 *>(data);
    if (theSplineHelper.auto_generate_points) {
      spline->points.Clear();
    }
    break;
  case EDREF_SPLINE_HEIGHT:
    spline->height = *static_cast<f32 *>(data);
    if (theSplineHelper.auto_generate_points) {
      spline->points.Clear();
    }
    break;
  case EDREF_SPLINE_DROP:
    spline->drop = *static_cast<i32 *>(data) != 0;
    if (theSplineHelper.auto_generate_points) {
      spline->points.Clear();
    }
    break;
  case EDREF_SPLINE_CLOSED:
    spline->closed = *static_cast<i32 *>(data);
    if (theSplineHelper.auto_generate_points) {
      spline->points.Clear();
    }
    break;
  default:
    EdRef::GetMemberData(object, requested_type, data, data_size);
    break;
  }
}

struct EdRefPlaceable : EdRefConstruct {
  EdRefPlaceable(char *type_name, char *member_name, i32 offset,
                 i32 member_size, i32 member_attributes,
                 EdControl *member_control) throw();
  void GetMemberData(void *object, i32 type, void *data, i32 size);
  void SetMemberData(void *object, i32 type, void *data, i32 size,
                     i16 *changed);
};

struct EdRefKnot : EdRefConstruct {
  EdRefKnot(char *type_name, char *member_name, i32 offset, i32 member_size,
            i32 member_attributes, EdControl *member_control) throw();
  void GetMemberData(void *object, i32 type, void *data, i32 size);
  void SetMemberData(void *object, i32 type, void *data, i32 size,
                     i16 *changed);
};

// FUNCTION: LEGOBATMAN 0x0079f720
void EdRefKnot::GetMemberData(void *object, i32 requested_type, void *data,
                              i32 data_size) {
  SplineKnot *knot = static_cast<SplineKnot *>(object);
  CheckType(requested_type);
  switch (member_offset) {
  case (i32)0x80000001:
    NuStrNCpy(static_cast<char *>(data), knot->spline->GetName(), data_size);
    break;
  case (i32)0x80000002:
    *static_cast<f32 *>(data) = 1.0f;
    break;
  case (i32)0x80000003:
    VuVecCopy(*static_cast<VuVec *>(data), knot->position);
    break;
  case (i32)0x80000004:
    VuVecCopy(*static_cast<VuVec *>(data), knot->in_tangent);
    break;
  case (i32)0x80000005:
    VuVecCopy(*static_cast<VuVec *>(data), knot->out_tangent);
    break;
  case (i32)0x80000006:
    *static_cast<char *>(data) = knot->spline->led_file;
    break;
  default:
    EdRef::GetMemberData(object, requested_type, data, data_size);
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x0079f850
void EdRefKnot::SetMemberData(void *object, i32 requested_type, void *data,
                              i32 data_size, i16 *) {
  SplineKnot *knot = (SplineKnot *)object;
  CheckType(requested_type);
  switch (member_offset) {
  case (i32)0x80000001:
  case (i32)0x80000002:
  case (i32)0x80000006:
    return;
  case (i32)0x80000003: {
    VuVec *position = (VuVec *)data;
    __declspec(align(16)) VuVec delta;
    delta.x = position->x - knot->position.x;
    delta.y = position->y - knot->position.y;
    delta.z = position->z - knot->position.z;
    VuVec &moved = knot->position;
    moved.x += delta.x;
    moved.y += delta.y;
    moved.z += delta.z;
    knot->position.w = 1.0f;
    if (theSplineHelper.auto_generate_points && knot->spline != NULL) {
      knot->spline->points.Clear();
    }
    break;
  }
  case (i32)0x80000004:
    VuVecCopy(knot->in_tangent, *(VuVec *)data);
    if (theSplineHelper.auto_generate_points && knot->spline != NULL) {
      knot->spline->points.Clear();
    }
    break;
  case (i32)0x80000005:
    VuVecCopy(knot->out_tangent, *(VuVec *)data);
    if (theSplineHelper.auto_generate_points && knot->spline != NULL) {
      knot->spline->points.Clear();
    }
    break;
  default:
    EdRef::GetMemberData(object, requested_type, data, data_size);
    return;
  }
}

struct SceneSplineEntry { // size 0xc, read as a SplinePointArray
  i16 point_count;        // 0x00
  i16 unknown_02;
  i32 name; // 0x04
  i32 unknown_08;
};

struct SceneSplineSource {
  u32 unknown_00[12];
  i32 spline_count;          // 0x30
  SceneSplineEntry *splines; // 0x34
};

// FUNCTION: LEGOBATMAN 0x0079f980
void SplineHelper::ClearScene() {
  for (i32 level = 0; level < 32; level++) {
    ClearLevel(level);
  }
  objects.Clear();
}

// GLOBAL: LEGOBATMAN 0x009a9318
extern i32 (*g_unk009a9318)(i32);

// FUNCTION: LEGOBATMAN 0x0079f9b0
void SplineHelper::LoadSceneSplines(u32 slot) {
  if (unknown_1c != 0 || slot > 0x1f) {
    return;
  }
  SceneSplineSource *scene = (SceneSplineSource *)g_unk02a1277c[slot].scene;
  if (scene == NULL) {
    return;
  }
  SceneSplineEntry *entry = scene->splines;
  for (i32 index = 0; index < scene->spline_count; index++, entry++) {
    i32 hook_result = 0;
    if (g_unk009a9318 != NULL && object_class != NULL &&
        (object_class->flags & 0x100000) != 0) {
      hook_result = g_unk009a9318(6);
    }
    SplineObject *spline = CreateObject(0, 0, 6);
    if (spline != NULL) {
      Unk24(spline, hook_result);
      spline->led_file = (char)slot;
      spline->SetName((const char *)entry->name);
      spline->points.array = (SplinePointArray *)entry;
      spline->attributes = 0x32000000;
      __declspec(align(16)) VuVec first;
      VuVec last;
      spline->points.GetPoint(0, first);
      i32 total = 0;
      total = spline->points.Count();
      spline->points.GetPoint(total - 1, last);
      VuVec delta;
      delta.x = first.x - last.x;
      delta.y = first.y - last.y;
      delta.z = first.z - last.z;
      f32 length = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
      if (length < 0.1f) {
        spline->closed = 1;
      }
      g_unk009a92f0.NotifyCreateObject(spline, object_class, 0, 0, 0, 4);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0079fb60
void SplineHelper::ClearLevel(i32 level) {
  if (level != -1) {
    SplineObject *spline = objects.first;
    while (spline != NULL) {
      SplineObject *next = spline->next;
      if (spline->led_file == level) {
        if (spline->knots.count == 0) {
          g_unk02a126cd = 1;
          g_unk009a92f0.NotifyDestroyObject(spline, object_class, 0, 0);
          DestroyObject(spline, 0);
          g_unk02a126cd = 0;
        } else {
          SplineKnot *knot = spline->knots.first;
          while (knot != NULL) {
            SplineKnot *following = knot->next;
            i32 knot_class = (i32)theKnotHelper.object_class;
            g_unk02a126cd = 1;
            for (i32 index = 0; index < g_unk009a9340; index++) {
              g_unk009a9314[index]->DefunctObject(knot, knot_class, 0, 0);
            }
            KnotHelper &helper = theKnotHelper;
            helper.DestroyObject(knot, 0);
            g_unk02a126cd = 0;
            knot = following;
          }
        }
      }
      spline = next;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0079fc50
void SplineHelper::SerialiseObject(EdStream &stream, void *object) {
  SplineObject *spline = static_cast<SplineObject *>(object);
  i32 knot_count;
  if (stream.mode == 2) {
    knot_count = spline->knots.count;
    stream.SerialiseBuffer(&knot_count, sizeof(knot_count), 1);
    for (SplineKnot *knot = spline->knots.first; knot != NULL;
         knot = knot->next) {
      theKnotHelper.object_class->SerialiseObject(stream, knot);
    }
  }
  if (stream.mode == 1) {
    stream.SerialiseBuffer(&knot_count, sizeof(knot_count), 1);
    for (i32 index = 0; index < knot_count; index++) {
      SplineKnot *knot = new SplineKnot;
      theKnotHelper.object_class->SerialiseObject(stream, knot);
      if (knot != NULL) {
        knot->spline = spline;
        knot->next = NULL;
        knot->previous = spline->knots.last;
        if (spline->knots.last != NULL) {
          spline->knots.last->next = knot;
        }
        spline->knots.last = knot;
        if (spline->knots.first == NULL) {
          spline->knots.first = knot;
        }
        spline->knots.count++;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0079fd50
i32 SplineHelper::GetObjectCount() const { return objects.count; }

// GLOBAL: LEGOBATMAN 0x02a1260c
extern i32 g_unk02a1260c;

// FUNCTION: LEGOBATMAN 0x0079fd60
void *SplineHelper::GetNextObject(void *current) {
  if (current == NULL) {
    return objects.first;
  }
  return static_cast<SplineObject *>(current)->next;
}

// The spline constructor is the one unk_007994c0.cpp names
// EdPlaceableDerived::EdPlaceableDerived.
struct EdPlaceableDerived {
  static void *operator new(size_t size) {
    return g_unk02a125cc->Alloc(size, 1, (i32) "SplineObject", 0);
  }
  EdPlaceableDerived() throw();
  u32 unknown_00[0x60 / 4];
};

// FUNCTION: LEGOBATMAN 0x0079fd80
SplineObject *SplineHelper::CreateObject(i32, i32, i32) {
  SplineObject *spline = (SplineObject *)new EdPlaceableDerived;
  if (spline != NULL) {
    objects.InsertAfter(spline, NULL);
  }
  return spline;
}

// FUNCTION: LEGOBATMAN 0x0079fde0
void SplineHelper::DestroyObject(void *object, i32) {
  g_unk02a126cd = 1;
  SplineObject *spline = (SplineObject *)object;
  for (SplineObject *other = objects.first; other != NULL;
       other = other->next) {
    if (other == spline) {
      if (spline->knots.count == 0) {
        objects.Remove(spline);
        delete spline;
        return;
      }
      if (g_unk02a1260c != 0) {
        SplineKnot *knot = spline->knots.first;
        while (knot != NULL) {
          SplineKnot *following = knot->next;
          i32 knot_class = (i32)theKnotHelper.object_class;
          g_unk02a126cd = 1;
          for (i32 index = 0; index < g_unk009a9340; index++) {
            g_unk009a9314[index]->DefunctObject(knot, knot_class, 0, 0);
          }
          KnotHelper &helper = theKnotHelper;
          helper.DestroyObject(knot, 0);
          g_unk02a126cd = 0;
          knot = following;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0079ff10
SplineObject *SplineHelper::Unk_0079ff10(const char *name) {
  SplineObject *spline = objects.first;
  while (spline != NULL) {
    if (NuStrICmp(name, spline->GetName()) == 0) {
      return spline;
    }
    spline = spline->next;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0079ff50
i32 SplineHelper::Unk_0079ff50(char *name, SplineObject **found, i32 capacity) {
  i32 count = 0;
  for (SplineObject *spline = objects.first; spline != NULL && count < capacity;
       spline = spline->next) {
    if (NuStrIStr((char *)spline->GetName(), name) != NULL) {
      found[count++] = spline;
    }
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x0079ffa0
i32 KnotHelper::GetObjectCount() {
  i32 total = 0;
  for (SplineObject *spline = theSplineHelper.objects.first; spline != NULL;
       spline = spline->next) {
    total += spline->knots.count;
  }
  return total;
}

// FUNCTION: LEGOBATMAN 0x0079ffc0
void *KnotHelper::GetNextObject(void *current) {
  SplineKnot *next = NULL;
  if (current == NULL) {
    for (SplineObject *spline = theSplineHelper.objects.first; spline != NULL;
         spline = spline->next) {
      if (spline->knots.count != 0) {
        return spline->knots.first;
      }
    }
  } else {
    next = static_cast<SplineKnot *>(current)->next;
    if (next == NULL) {
      for (SplineObject *spline =
               static_cast<SplineKnot *>(current)->spline->next;
           spline != NULL; spline = spline->next) {
        if (spline->knots.count != 0) {
          return spline->knots.first;
        }
      }
      return NULL;
    }
  }
  return next;
}

// FUNCTION: LEGOBATMAN 0x007a0020
void KnotHelper::DestroyObject(void *object, i32) {
  SplineKnot *knot = static_cast<SplineKnot *>(object);
  g_unk02a126cd = 1;
  SplineObject *spline = knot->spline;
  spline->knots.Remove(knot);
  delete knot;
  if (spline->knots.count == 0) {
    g_unk02a126cd = 1;
    g_unk009a92f0.NotifyDestroyObject(spline, theSplineHelper.object_class, 0,
                                      0);
    SplineHelper &helper = theSplineHelper;
    helper.DestroyObject(spline, 0);
    g_unk02a126cd = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x007a00d0
i32 EdInputStream::SerialiseString(char *text, i32 count) {
  i32 length;
  char buffer[256];
  SerialiseBuffer(&length, sizeof(length), 1);
  if (length > count) {
    SerialiseBuffer(buffer, 1, sizeof(buffer));
    NuStrNCpy(text, buffer, count);
    text[count - 1] = 0;
    Unk007958f0(buffer, text);
    return count;
  }
  return SerialiseBuffer(text, 1, length);
}

// FUNCTION: LEGOBATMAN 0x007a0170
i32 EdInputStream::SerialiseString(char **text) {
  i32 length;
  SerialiseBuffer(&length, sizeof(length), 1);
  char *allocation = (char *)memory_buffer->Allocate(length);
  *text = allocation;
  return SerialiseBuffer(allocation, 1, length);
}

// FUNCTION: LEGOBATMAN 0x007a01e0
i32 EdOutputStream::SerialiseString(char *text, i32) {
  i32 length;
  i32 written;
  if (text == NULL) {
    text = (char *)"(NULL)";
  }
  length = NuStrLen(text) + 1;
  written = SerialiseBuffer(&length, sizeof(length), 1);
  return written + SerialiseBuffer(text, 1, length);
}

// FUNCTION: LEGOBATMAN 0x007a0230
void EdFileInputStream::Open(i32 handle) {
  file = handle;
  version = 0;
  if (BeginBlock("StreamInfo")) {
    SerialiseBuffer(&version, sizeof(version), 1);
    EndBlock();
  }
  if (version != 6) {
    Unk007958f0((char *)version, 6);
  }
}

// FUNCTION: LEGOBATMAN 0x007a0290
char const *EdFileInputStream::BeginBlock(char const *name) {
  i32 position = NuFilePos(file);
  char *block_name;
  if (blocks.Count() > 0) {
    Block &parent = blocks.Top();
    if (position >= parent.position + parent.size) {
      Unk007958f0(block_names + parent.name_offset);
      return NULL;
    }
  }
  if (!pending) {
    pending_block.position = position;
    pending_block.name_offset = name_length;
    pending = 1;
    SerialiseBuffer(&pending_block.size, sizeof(pending_block.size), 1);
    block_name = block_names + name_length;
    SerialiseString(block_name, sizeof(block_names) - name_length);
    name_length += NuStrLen(block_name) + 1;
  } else {
    block_name = block_names + pending_block.name_offset;
  }
  if (name != NULL && NuStrICmp(name, block_name)) {
    Unk007958f0((char *)name, block_name);
    return NULL;
  }
  blocks.Push(pending_block);
  pending = 0;
  return block_name;
}

// FUNCTION: LEGOBATMAN 0x007a03f0
void EdFileInputStream::EndBlock() {
  Block block = blocks.Pop();
  i32 end = block.position + block.size;
  if (NuFilePos(file) != end) {
    NuFileSeek(file, end, 0);
  }
  name_length = block.name_offset;
}

// FUNCTION: LEGOBATMAN 0x007a0460
void EdFileOutputStream::Open(i32 handle) {
  file = handle;
  version = 6;
  if (BeginBlock("StreamInfo")) {
    SerialiseBuffer(&version, sizeof(version), 1);
    EndBlock();
  }
}

// FUNCTION: LEGOBATMAN 0x007a04a0
char const *EdFileOutputStream::BeginBlock(char const *name) {
  i32 position = NuFilePos(file);
  if (block_positions.count < 8) {
    block_positions.items[block_positions.count++] = position;
  } else {
    Unk007958e0();
  }
  SerialiseBuffer(&position, sizeof(position), 1);
  SerialiseString((char *)name, 0);
  return name;
}

// FUNCTION: LEGOBATMAN 0x007a0500
void EdFileOutputStream::EndBlock() {
  i32 position;
  i32 end;
  i32 size;
  if (block_positions.count < 1) {
    Unk007958e0();
  }
  position = block_positions.items[--block_positions.count];
  end = (i32)NuFilePos(file);
  size = end - position;
  NuFileSeek(file, position, 0);
  SerialiseBuffer(&size, sizeof(size), 1);
  NuFileSeek(file, end, 0);
}

struct Unk_007a0570_s {
  i32 field_00; // 0x0
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  Unk_007a0570_s();
};

// FUNCTION: LEGOBATMAN 0x007a0570
Unk_007a0570_s::Unk_007a0570_s() {
  field_00 = 0;
  field_04 = 0;
  field_08 = 0;
}

// saga EdSubSystem: slot 1 is SubInitialise; only that slot is evidenced here.
struct EdSubSystem : CSListLink<EdSubSystem> {
  virtual void Unk00();
  virtual void SubInitialise(VARIPTR &buffer, VARIPTR &buffer_end,
                             i32 from_front);
  virtual void SubReset();
  virtual void Unk0c(f32 value);
  virtual void Unk10(f32 value);
  virtual void Unk14();
};

struct EdSystem {
  CSList<EdSubSystem> subsystems;

  void RegisterSubSystem(EdSubSystem *subsystem);
  void Initalise(VARIPTR &buffer, VARIPTR &buffer_end, i32 from_front);
  void Reset();
  void Process(f32 value);
  void Unk_007a0630(f32 value);
  void Unk_007a0660();
};

// FUNCTION: LEGOBATMAN 0x007a0580
void EdSystem::RegisterSubSystem(EdSubSystem *subsystem) {
  subsystems.InsertAfter(subsystem, NULL);
}

// FUNCTION: LEGOBATMAN 0x007a05b0
void EdSystem::Initalise(VARIPTR &buffer, VARIPTR &buffer_end, i32 from_front) {
  for (EdSubSystem *subsystem = subsystems.First(); subsystem != NULL;
       subsystem = subsystem->next) {
    subsystem->SubInitialise(buffer, buffer_end, from_front);
  }
}

// FUNCTION: LEGOBATMAN 0x007a05e0
void EdSystem::Reset() {
  for (EdSubSystem *subsystem = subsystems.First(); subsystem != NULL;
       subsystem = subsystem->next) {
    subsystem->SubReset();
  }
}

// FUNCTION: LEGOBATMAN 0x007a0600
void EdSystem::Process(f32 value) {
  for (EdSubSystem *subsystem = subsystems.First(); subsystem != NULL;
       subsystem = subsystem->next) {
    subsystem->Unk0c(value);
  }
}

// FUNCTION: LEGOBATMAN 0x007a0630
void EdSystem::Unk_007a0630(f32 value) {
  for (EdSubSystem *subsystem = subsystems.First(); subsystem != NULL;
       subsystem = subsystem->next) {
    subsystem->Unk10(value);
  }
}

// FUNCTION: LEGOBATMAN 0x007a0660
void EdSystem::Unk_007a0660() {
  for (EdSubSystem *subsystem = subsystems.First(); subsystem != NULL;
       subsystem = subsystem->next) {
    subsystem->Unk14();
  }
}

// FUNCTION: LEGOBATMAN 0x007a0680
i32 EdClass::Unk_007a0680(void *object, i32 attribute, i32 requested_type,
                          void *data, i32 data_size) {
  return ForwardAttributeData(object, attribute, requested_type, data,
                              data_size);
}

// FUNCTION: LEGOBATMAN 0x007a06d0
void *EdRegistry::Unk_007a06d0(EdClassInterface *object_interface, void *source,
                               i32 flags) {
  return CreateObject(object_interface, source, 4, 0, flags);
}

// FUNCTION: LEGOBATMAN 0x007a06f0
i32 ClassObject::GetAttributeData(i32 attribute, i32 requested_type, void *data,
                                  i32 data_size) {
  if (reference != NULL &&
      reference->GetAttributeData(object, attribute, requested_type, data,
                                  data_size)) {
    return 1;
  }
  return ed_class->ForwardAttributeData(object, attribute, requested_type, data,
                                        data_size);
}

struct EdViewItem : public CSListLink<EdViewItem> { // size 0x20
  static void *operator new(size_t size) {
    return g_unk02a125cc->Alloc(size, 1, (i32) "EdViewItem", 0);
  }

  EdViewItem() : unknown_14(0), unknown_18(0), unknown_1c(0) {}

  EdString name;  // 0x08
  u32 unknown_0c; // 0x0c
  u32 unknown_10; // 0x10
  u32 unknown_14; // 0x14
  u32 unknown_18; // 0x18
  u32 unknown_1c; // 0x1c
};

// EdString with a real destructor (0x798bb0 family); the destructor shows in
// EdView's constructor as an unwind state.
struct EdViewString : public EdString {
  ~EdViewString();
};

struct EdView : public CSListLink<EdView> { // size 0x54
  static void *operator new(size_t size) {
    return g_unk02a125cc->Alloc(size, 1, (i32) "EdView", 0);
  }

  EdView();

  EdViewString name;               // 0x08
  EdViewItem *current;             // 0x0c
  EdStack<EdViewItem *, 16> items; // 0x10
};

// FUNCTION: LEGOBATMAN 0x007a0780
EdRefPlaceable::EdRefPlaceable(char *type_name, char *member_name, i32 offset,
                               i32 member_size, i32 member_attributes,
                               EdControl *member_control) throw()
    : EdRefConstruct(type_name, member_name, offset, member_size,
                     member_attributes, member_control, 0) {}

// FUNCTION: LEGOBATMAN 0x007a07c0
EdRefSpline::EdRefSpline(char *type_name, char *member_name, i32 offset,
                         i32 member_size, i32 member_attributes,
                         EdControl *member_control) throw()
    : EdRefConstruct(type_name, member_name, offset, member_size,
                     member_attributes, member_control, 0) {}

// FUNCTION: LEGOBATMAN 0x007a0800
EdRefKnot::EdRefKnot(char *type_name, char *member_name, i32 offset,
                     i32 member_size, i32 member_attributes,
                     EdControl *member_control) throw()
    : EdRefConstruct(type_name, member_name, offset, member_size,
                     member_attributes, member_control, 0) {}

struct Unk007a0840Base {
  Unk007a0840Base() : unknown_04(0), unknown_08(-1) {}
  virtual void Unk00();

  i32 unknown_04;
  i32 unknown_08;
};

struct Unk007a0840 : public Unk007a0840Base {
  Unk007a0840();
  virtual void Unk00();

  i32 unknown_0c;
  i32 unknown_10;
  i32 unknown_14;
  i32 unknown_18;
};

// FUNCTION: LEGOBATMAN 0x007a0840
Unk007a0840::Unk007a0840()
    : unknown_0c(0), unknown_10(0), unknown_14(0), unknown_18(1) {}

// FUNCTION: LEGOBATMAN 0x007a0870
void SplineHelper::Unk54(i32 a, i32 b) { GeneratePoints(a, b); }

// Emits SplineHelper's vtable in this TU, so the deleting destructor below is
// generated (the real constructor is not located yet).
SplineHelper::SplineHelper() {}

// SYNTHETIC: LEGOBATMAN 0x007a0880 SplineHelper::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x007a08a0
SceneObjectHelper::SceneObjectHelper() : show_hidden_wire(1) {}

// SYNTHETIC: LEGOBATMAN 0x007a0900 SceneObjectHelper::`vector deleting destructor'`adjustor{12}'
// SYNTHETIC: LEGOBATMAN 0x007a0910 SceneObjectHelper::`scalar deleting destructor'

// An editor object of unknown name (vtable 0x90afcc); slot 1 sets up the
// registry and ignores `this`.
struct Unk007a0940Obj {
  virtual ~Unk007a0940Obj();
  virtual void Initialise(VARIPTR &buffer, VARIPTR &buffer_end, i32 unused);
};

// FUNCTION: LEGOBATMAN 0x007a0940
void Unk007a0940Obj::Initialise(VARIPTR &buffer, VARIPTR &buffer_end, i32) {
  g_unk009a92f0.Initialise(buffer, buffer_end, 0x20, 0x20, 0xa, 4, 4);
  g_unk009a92f0.RegisterBaseTypes();
}

struct ClassObjectListEntry {
  ClassObjectListEntry *next; // 0x00
  u32 unknown_04;
  ClassObject object; // 0x08
};

struct ClassObjectList {
  ClassObjectListEntry *first;

  i32 GetAveragePosition(VuVec &average);
  i32 GetAveragePosition(VuVec &average, f32 &radius);
};

// The class's object interface; slot 4 walks the objects.
struct EdObjectWalkView {
  virtual void Unk00();
  virtual void Unk04();
  virtual void Unk08();
  virtual void Unk0c();
  virtual void *GetNextObject(void *current);
};

// GLOBAL: LEGOBATMAN 0x02a125f0
extern i32 g_unk02a125f0;
// GLOBAL: LEGOBATMAN 0x02a12604
extern i32 g_unk02a12604; // saga: EdType_VuMtx

// EdRefAttribute::GetAttributeData (0x7994f0) as inlined into its callers.
static __forceinline void EdMemberGetValue(EdMember &member, i32 attribute,
                                           i32 requested_type, void *data,
                                           i32 data_size) {
  EdRefAttribute *reference = member.reference;
  if (reference->attributes & attribute) {
    if ((attribute & 8) && reference->type_id == g_unk02a12604) {
      __declspec(align(16)) NUMTX matrix;
      reference->GetMemberData(member.object, g_unk02a12604, &matrix, 0);
      NuMemCpy(data, &matrix.m30, 0x10);
    } else {
      reference->GetMemberData(member.object, requested_type, data, data_size);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x007a0970
void ClassObject::Set(char *name) {
  ed_class = NULL;
  object = NULL;
  char *separator = NuStrChr(name, '.');
  if (separator == NULL) {
    return;
  }
  char class_name[128];
  char object_name[128];
  char candidate_name[128];
  EdMember member;
  *separator = '\0';
  NuStrCpy(class_name, name);
  *separator = '.';
  NuStrCpy(object_name, separator + 1);
  ed_class = (EdClass *)g_unk009a92f0.FindTable1cEntry(class_name);
  if (ed_class == NULL || !(ed_class->flags & 2) ||
      ((EdClassEntry *)ed_class)->object_interface == NULL) {
    return;
  }
  for (object =
           ((EdObjectWalkView *)((EdClassEntry *)ed_class)->object_interface)
               ->GetNextObject(NULL);
       object != NULL;
       object =
           ((EdObjectWalkView *)((EdClassEntry *)ed_class)->object_interface)
               ->GetNextObject(object)) {
    if (ed_class->FindMember(&member, object, 2, 1)) {
      EdMemberGetValue(member, 2, g_unk02a125f0, candidate_name,
                       sizeof(candidate_name));
      if (NuStrICmp(object_name, candidate_name) == 0) {
        break;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x007a0ab0
void ClassObject::GetName(char *destination, i32 size) {
  if (object != NULL) {
    char name[128];
    if (!GetAttributeData(2, g_unk02a125f0, name, sizeof(name))) {
      NuStrCpy(name, "NoName");
    }
    sprintf(destination, "%s.%s", ed_class->name, name);
  } else {
    NuStrNCpy(destination, "None", size);
  }
}

// GLOBAL: LEGOBATMAN 0x02a125fc
extern i32 g_unk02a125fc; // saga: EdType_VuVec
// GLOBAL: LEGOBATMAN 0x02a125e8
extern i32 g_unk02a125e8; // saga: EdType_Float

// FUNCTION: LEGOBATMAN 0x007a0b50
i32 ClassObjectList::GetAveragePosition(VuVec &average) {
  average.x = 0.0f;
  average.y = 0.0f;
  average.z = 0.0f;
  average.w = 1.0f;
  i32 count = 0;
  for (ClassObjectListEntry *entry = first; entry != NULL;
       entry = entry->next) {
    __declspec(align(16)) VuVec position;
    if (entry->object.GetAttributeData(8, g_unk02a125fc, &position, 0) &&
        entry->object.ed_class != theSplineHelper.object_class) {
      average.x += position.x;
      average.y += position.y;
      average.z += position.z;
      count++;
    }
  }
  if (count > 0) {
    f32 scale = 1.0f / count;
    average.x *= scale;
    average.y *= scale;
    average.z *= scale;
  }
  return count;
}

static __forceinline f32 VuVecMagnitude(VuVec &vector) {
  f32 z = vector.z;
  f32 y = vector.y;
  f64 x = vector.x;
  f32 squared = x * x + y * y + z * z;
  return NuFsqrt(squared);
}

static inline VuVec operator-(const VuVec &a, const VuVec &b) {
  VuVec difference;
  difference.x = a.x - b.x;
  difference.y = a.y - b.y;
  difference.z = a.z - b.z;
  return difference;
}

static inline VuVec operator+(const VuVec &a, const VuVec &b) {
  VuVec sum;
  sum.x = a.x + b.x;
  sum.y = a.y + b.y;
  sum.z = a.z + b.z;
  return sum;
}

static inline VuVec operator*(const VuVec &a, f32 scale) {
  VuVec product;
  product.x = a.x * scale;
  product.y = a.y * scale;
  product.z = a.z * scale;
  return product;
}

// FUNCTION: LEGOBATMAN 0x007a0c10
i32 ClassObjectList::GetAveragePosition(VuVec &average, f32 &radius) {
  VuVec positions[64];
  __declspec(align(16)) f32 radii[64];
  i32 count = 0;
  average.x = 0.0f;
  average.y = 0.0f;
  average.z = 0.0f;
  average.w = 1.0f;
  for (ClassObjectListEntry *entry = first; entry != NULL && count < 64;
       entry = entry->next) {
    if (entry->object.GetAttributeData(8, g_unk02a125fc, &positions[count],
                                       0)) {
      average.x += positions[count].x;
      average.y += positions[count].y;
      average.z += positions[count].z;
      radii[count] = 1.0f;
      entry->object.GetAttributeData(0x40, g_unk02a125e8, &radii[count], 0);
      count++;
    }
  }
  if (count > 0) {
    f32 scale = 1.0f / count;
    average.x *= scale;
    average.y *= scale;
    average.z *= scale;
    radius = 0.0f;
    for (i32 i = 0; i < count; i++) {
      VuVec difference;
      VuVecCopy(difference, average - positions[i]);
      f32 length =
          NuFsqrt(difference.y * difference.y + difference.x * difference.x +
                  difference.z * difference.z);
      if (radii[i] + length > radius) {
        radius = radii[i] + length;
      }
    }
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x007a0da0
EdView::EdView() {
  EdViewItem *item = new EdViewItem;
  item->name.Assign("View");
  current = item;
  items.Push(item);
}

// BaseThing (unk_005912b0.cpp) as far as LevelEditor needs it; the base
// destructor stays out of line.
class BaseThing {
public:
  BaseThing();
  virtual ~BaseThing();
  virtual const char *GetName();
  u32 unknown_04;
  u32 flags;
  i32 timed;
};

// Inline destructor: only the vptr store shows in ~LevelEditor.
class EditorSettings {
public:
  EditorSettings() {
    cursor_radius = 1.0f;
    snap_terrain = 1;
  }
  virtual ~EditorSettings() {}
  f32 cursor_radius;
  i32 snap_terrain;
};

class LevelEditor : public BaseThing {
public:
  LevelEditor();
  virtual const char *GetName();
  i32 Load(char *filename, VARIPTR *buffer, VARIPTR *buffer_end, i32 flags);
  i32 Save();
  i32 ReadStream(EdFileInputStream &stream);
  i32 WriteStream(EdFileOutputStream &stream);
  i32 LoadState(VARIPTR *buffer, VARIPTR *buffer_end, VARIPTR *scratch_begin,
                VARIPTR *scratch_end, VARIPTR *file_begin, VARIPTR *file_end);
  i32 SaveState(VARIPTR *buffer, VARIPTR *buffer_end);
  i32 SaveState(i32 scene_index, VARIPTR *buffer, VARIPTR *buffer_end);
  void SetSaveFilename(char *name);
  i32 AddScene(char *name, u32 value, u32 flag, u32 extra);
  void SubInitialise(VARIPTR &buffer, VARIPTR &buffer_limit, i32 from_front);

  EditorSettings settings; // 0x10
  u32 unknown_1c;
  i32 active;   // 0x20
  char loading; // 0x24
  char unknown_25[3];
  i32 buffer_from_front; // 0x28
  u32 unknown_2c[2];
  struct Scene { // size 0xa8
    char name[0x20];
    char directory[0x80];
    u32 value;
    u32 flags;                 // 2 editable, 4 saved
  } scenes[0x20];              // 0x34
  CSList<EdSubSystem> editors; // 0x1534
  EdSubSystem *current_editor; // 0x1540
  char save_filename[0x80];    // 0x1544
  char editor_filename[0x80];  // 0x15c4
  i32 file_version;            // 0x1644
  i32 multi_load_active;       // 0x1648
  char led_file_id;            // 0x164c
  VARIPTR buffer_cursor;       // 0x1650
  VARIPTR buffer_begin;        // 0x1654
  VARIPTR buffer_end;          // 0x1658
};

// FUNCTION: LEGOBATMAN 0x007a0e60
LevelEditor::LevelEditor() {
  active = 0;
  unknown_2c[1] = 0;
}

// FUNCTION: LEGOBATMAN 0x007a0ea0
const char *LevelEditor::GetName() { return "LevelEditor"; }

// SYNTHETIC: LEGOBATMAN 0x007a0eb0 LevelEditor::`scalar deleting destructor'

// An entry of the level editor's editor list.
struct LevelEditorEntry {
  virtual void Unk00();
  virtual void Unk04();
  virtual const char *GetName();
  virtual void Unk0c();
  virtual void Unk10();
  virtual void Serialise(EdStream &stream);
  LevelEditorEntry *next; // 0x04
};

// FUNCTION: LEGOBATMAN 0x007a0ee0
void LevelEditor::SubInitialise(VARIPTR &buffer, VARIPTR &buffer_limit,
                                i32 from_front) {
  buffer_from_front = from_front;
  if (from_front) {
    buffer_begin.addr = (buffer.addr + 0xf) & ~0xf;
    buffer.addr = ((buffer.addr + 0xf) & ~0xf) + 0x40000;
    buffer_end = buffer;
  }
  editors.InsertAfter((EdSubSystem *)&theClassEditor, NULL);
  for (EdSubSystem *editor = editors.First(); editor != NULL;
       editor = editor->next) {
    editor->SubInitialise(buffer, buffer_limit, from_front);
  }
  current_editor = (EdSubSystem *)&theClassEditor;
  ((EdSystem *)&g_unk02a12614)->Initalise(buffer, buffer_limit, from_front);
}

// FUNCTION: LEGOBATMAN 0x007a0fc0
i32 LevelEditor::ReadStream(EdFileInputStream &stream) {
  if (stream.BeginBlock("FileInfo")) {
    stream.SerialiseBuffer(&file_version, sizeof(file_version), 1);
    stream.EndBlock();
  }
  if (stream.BeginBlock("Settings")) {
    stream.SerialiseBuffer(&settings.cursor_radius,
                           sizeof(settings.cursor_radius), 1);
    stream.SerialiseBuffer(&settings.snap_terrain,
                           sizeof(settings.snap_terrain), 1);
    stream.EndBlock();
  }
  if (stream.BeginBlock("Editors")) {
    i32 count;
    stream.SerialiseBuffer(&count, sizeof(count), 1);
    for (i32 index = 0; index < count; index++) {
      char const *name = stream.BeginBlock(NULL);
      for (LevelEditorEntry *editor = (LevelEditorEntry *)editors.first;
           editor != NULL; editor = editor->next) {
        if (NuStrICmp(editor->GetName(), name) == 0) {
          editor->Serialise(stream);
          break;
        }
      }
      stream.EndBlock();
    }
    stream.EndBlock();
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x007a10f0
i32 LevelEditor::WriteStream(EdFileOutputStream &stream) {
  file_version++;
  stream.BeginBlock("FileInfo");
  stream.SerialiseBuffer(&file_version, sizeof(file_version), 1);
  stream.EndBlock();
  stream.BeginBlock("Settings");
  stream.SerialiseBuffer(&settings.cursor_radius,
                         sizeof(settings.cursor_radius), 1);
  stream.SerialiseBuffer(&settings.snap_terrain, sizeof(settings.snap_terrain),
                         1);
  stream.EndBlock();
  stream.BeginBlock("Editors");
  i32 count = editors.count;
  stream.SerialiseBuffer(&count, sizeof(count), 1);
  for (LevelEditorEntry *editor = (LevelEditorEntry *)editors.first;
       editor != NULL; editor = editor->next) {
    stream.BeginBlock(editor->GetName());
    editor->Serialise(stream);
    stream.EndBlock();
  }
  stream.EndBlock();
  return 1;
}

// FUNCTION: LEGOBATMAN 0x007a11e0
void PlaceableHelperView::Initialise() {
  i32 class_index = g_unk009a9330++;
  EdClassEntry *object_class = &g_unk009a930c[class_index];
  object_class->name = "Placeable";
  object_class->object_interface = NULL;
  object_class->flags = 0;
  object_class->unknown_08 = 0;
  object_class->AddType(
      new EdRefConstruct("Int", "Attributes", 8, 0, 1, NULL, 0));
  object_class->AddType(
      new EdRefPlaceable("String", "Name", 0x80000004, 250, 2, NULL));
  object_class->AddType(
      new EdRefPlaceable("String", "Params", 0x80000006, 250, 0, NULL));
  object_class->AddType(
      new EdRefConstruct("Char", "LEDFile", 6, 0, 0x10000100, NULL, 0));
  object_class->AddType(
      new EdRefConstruct("Char", "Platform", 7, 0, 0x200, NULL, 0));
  object_class->AddType(
      new EdRefPlaceable("VuMtx", "Mtx", 0x80000007, 0, 0x38, NULL));
}

// LB1's Placeable vtable layout (slots 3..9 as the callers below use them).
// FUNCTION: LEGOBATMAN 0x007a13e0
void EdRefPlaceable::GetMemberData(void *object, i32 requested_type, void *data,
                                   i32 data_size) {
  Placeable *placeable = (Placeable *)object;
  CheckType(requested_type);
  switch (member_offset) {
  case (i32)0x80000004: {
    const char *object_name = placeable->GetName();
    if (object_name != NULL) {
      NuStrNCpy((char *)data, object_name, data_size);
    } else {
      NuStrNCpy((char *)data, "", data_size);
    }
    break;
  }
  case (i32)0x80000006: {
    const char *params =
        placeable->params.data ? placeable->params.data + 1 : NULL;
    if (name != NULL) {
      NuStrNCpy((char *)data, params, data_size);
    } else {
      NuStrNCpy((char *)data, "", data_size);
    }
    break;
  }
  case (i32)0x80000007:
    placeable->GetCurrentTransform((VuMtx *)data);
    break;
  case (i32)0x80000008:
    *(f32 *)data = placeable->GetRadius();
    break;
  }
}

// Stand-in for 0x00795b00 (lives in unk_00795900.cpp): gives SetMemberData its
// out-of-line third row test.
__declspec(noinline) static f32 NuVecMagSqrOutline(f32 *v) {
  return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

static __forceinline void EdSetRow(f32 *row, f32 x, f32 y, f32 z) {
  row[0] = x;
  row[1] = y;
  row[2] = z;
  row[3] = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x007a14c0
void EdRefPlaceable::SetMemberData(void *object, i32 requested_type, void *data,
                                   i32, i16 *) {
  Placeable *placeable = (Placeable *)object;
  CheckType(requested_type);
  switch (member_offset) {
  case (i32)0x80000004:
    if (NuStrLen((char *)data) > 0) {
      placeable->SetName((char *)data);
    } else {
      placeable->SetName(NULL);
    }
    break;
  case (i32)0x80000006:
    if (NuStrLen((char *)data) > 0) {
      placeable->params.Assign((char *)data);
    } else {
      u8 *text = (u8 *)placeable->params.data;
      if (text != NULL) {
        g_unk02a125cc->Release((ChainNodeB *)text, *text, 0);
        placeable->params.data = NULL;
      }
    }
    break;
  case (i32)0x80000007: {
    f32 *m = (f32 *)data;
    __declspec(align(16)) f32 sq; // the original realigns the frame here
    if ((sq = NuVecMagSqrInline(&m[0])) == 0.0f ||
        (sq = NuVecMagSqrInline(&m[4])) == 0.0f ||
        (sq = NuVecMagSqrOutline(&m[8])) == 0.0f) {
      EdSetRow(&m[0], 1.0f, 0.0f, 0.0f);
      EdSetRow(&m[4], 0.0f, 1.0f, 0.0f);
      EdSetRow(&m[8], 0.0f, 0.0f, 1.0f);
      m[15] = 1.0f;
    }
    placeable->SetInitialTransform((VuMtx *)data);
    placeable->SetCurrentTransform((VuMtx *)data);
    break;
  }
  }
}

// An editor object that owns a list of views (list at 0x18).
struct EdViewOwner {
  u32 unknown_00[6];
  EdView *first; // 0x18
  EdView *last;  // 0x1c
  i32 count;     // 0x20

  EdView *AddView(char const *name);
};

// GLOBAL: LEGOBATMAN 0x02a125d8
extern i32 g_unk02a125d8;
// GLOBAL: LEGOBATMAN 0x02a125e0
extern i32 g_unk02a125e0;

static inline i32 EdStreamIncludesClass(EdStream &stream,
                                        EdClassEntry *object_class) {
  i32 result = 1;
  if (stream.flags & 0x400000) {
    if (object_class->flags & 0x400000) {
      result = 0;
    }
  } else {
    if (object_class->flags & 0x10000000) {
      result = 0;
    }
    if ((i32)object_class->unknown_08 != stream.layer) {
      result = 0;
    }
  }
  return result;
}

f32 LineToPointDistance(VuVec &origin, VuVec &direction, VuVec &point,
                        VuVec *closest);

// FUNCTION: LEGOBATMAN 0x007a1640
f32 EdClassInterface::DistanceToObject(VuVec &origin, VuVec &direction,
                                       void *object, EdRef **reference) {
  __declspec(align(16)) VuVec position;
  f32 radius = 1.0f;
  EdMember member;
  f32 distance = 3.402823466e38f;
  if (object_class->FindMember(&member, object, 8, 1)) {
    EdMemberGetValue(member, 8, g_unk02a125fc, &position, 0);
    if (object_class->FindMember(&member, object, 0x40, 1)) {
      EdMemberGetValue(member, 0x40, g_unk02a125e8, &radius, 0);
    }
    f32 line_distance = LineToPointDistance(origin, direction, position, NULL);
    distance = line_distance - radius;
    if (distance < 0.0f) {
      distance = 0.0f;
    }
  }
  if (reference != NULL) {
    *reference = NULL;
  }
  return distance;
}

// FUNCTION: LEGOBATMAN 0x007a1760
f32 EdClassInterface::DistanceToObject(VuVec &origin, void *object,
                                       EdRef **reference) {
  __declspec(align(16)) VuVec position;
  f32 radius = 1.0f;
  EdMember member;
  f32 distance = 3.402823466e38f;
  if (object_class->FindMember(&member, object, 8, 1)) {
    EdMemberGetValue(member, 8, g_unk02a125fc, &position, 0);
    if (object_class->FindMember(&member, object, 0x40, 1)) {
      EdMemberGetValue(member, 0x40, g_unk02a125e8, &radius, 0);
    }
    VuVec delta;
    VuVecCopy(delta, origin - position);
    distance = VuVecMagnitude(delta) - radius;
    if (distance < 0.0f) {
      distance = 0.0f;
    }
  }
  if (reference != NULL) {
    *reference = NULL;
  }
  return distance;
}

struct Unk007a18c0 {
  u32 unknown_00;
  i32 unknown_04;
  i32 unknown_08;
  i32 unknown_0c;
  u8 unknown_10[0x54 - 0x10];
  i32 unknown_54;
  i32 unknown_58;
  i32 unknown_5c;

  Unk007a18c0();
};

// FUNCTION: LEGOBATMAN 0x007a18c0
Unk007a18c0::Unk007a18c0() : unknown_54(0), unknown_58(0), unknown_5c(0) {
  unknown_04 = 16;
  unknown_08 = 16;
  unknown_0c = 16;
}

// FUNCTION: LEGOBATMAN 0x007a18e0
void EdRegistry::GetStreamClassMapping(EdStream &stream, i32 *mapping,
                                       i32 &count, i32) {
  i32 used_classes[64];
  memset(used_classes, 0, sizeof(used_classes));
  for (i32 index = 0; index < class_count; index++) {
    EdClassEntry *object_class = &classes[index];
    if (!EdStreamIncludesClass(stream, object_class)) {
      continue;
    }
    i32 stream_classes[64];
    i32 stream_class_count = 0;
    ((EdClass *)object_class)
        ->GetStreamClasses(stream, stream_classes, stream_class_count, 64);
    for (i32 stream_class = 0; stream_class < stream_class_count;
         stream_class++) {
      used_classes[stream_classes[stream_class]] = 1;
    }
  }
  count = 0;
  for (i32 other = 0; other < class_count; other++) {
    if (used_classes[other]) {
      mapping[other] = count;
      count++;
    } else {
      mapping[other] = -1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x007a19e0
static i32 IsStreamObject(EdStream &stream, EdClass *object_class,
                          void *object) {
  i32 result = 1;
  char group = 0;
  i32 object_flags = 0;
  object_class->GetAttributeData(object, 1, g_unk02a125e0, &object_flags, 0);
  object_class->GetAttributeData(object, 0x100, g_unk02a125d8, &group, 0);
  if (stream.led_file != group) {
    result = 0;
  }
  if (stream.flags & 0x400000) {
    if (object_flags & 0x400000) {
      result = 0;
    }
  } else if (object_flags & 0x10000000) {
    result = 0;
  }
  return result;
}

// Keeps IsStreamObject alive and static until its caller (0x007a3b70) is in
// this file.
i32 Unk_InlineUser_007a19e0(EdStream &stream, EdClass *object_class,
                            void **objects, i32 count) {
  i32 total = 0;
  for (i32 index = 0; index < count; index++) {
    if (IsStreamObject(stream, object_class, objects[index])) {
      total++;
    }
  }
  for (i32 other = 0; other < count; other++) {
    if (IsStreamObject(stream, object_class, objects[other])) {
      total--;
    }
  }
  return total;
}

// The object-class interface as far as DefunctObject needs it.
struct EdDefunctInterfaceView {
  virtual void Unk00();
  virtual void Unk04();
  virtual void Unk08();
  virtual void Unk0c();
  virtual void Unk10();
  virtual void Unk14();
  virtual void Unk18();
  virtual void DefunctObject(void *object);

  EdClass *object_class; // 0x04
};

// FUNCTION: LEGOBATMAN 0x007a1ab0
void EdRegistry::DefunctObject(EdDefunctInterfaceView *object_interface,
                               void *object, i32, i32 flags) {
  if (object != NULL) {
    if (!(flags & 2)) {
      NotifyDefunctObject(object, object_interface->object_class, flags);
    }
    object_interface->DefunctObject(object);
    EdDefunctListEntry *entry = new EdDefunctListEntry;
    entry->object_class = object_interface->object_class;
    entry->object = object;
    defunct_objects.InsertAfter(entry, NULL);
  }
}

// FUNCTION: LEGOBATMAN 0x007a2140
void *EdClass::FindObject(char *object_name) {
  // LB1's class entry keeps the object interface at 0x24.
  EdClassEntry *entry = (EdClassEntry *)this;
  for (void *object =
           ((EdObjectWalkView *)entry->object_interface)->GetNextObject(NULL);
       object != NULL; object = ((EdObjectWalkView *)entry->object_interface)
                                    ->GetNextObject(object)) {
    char name[256];
    if (GetAttributeData(object, 2, g_unk02a125f0, name, sizeof(name)) &&
        NuStrICmp(object_name, name) == 0) {
      return object;
    }
  }
  return NULL;
}

// An EdRef read from a stream: EdRef (0x79d440 serialises it) with its list
// link constructed.
struct __declspec(novtable) EdRefSerialise : EdRef {
  static void *operator new(size_t, void *memory) throw() {
    if (memory != NULL) {
      EdRef **link = &((EdRef *)memory)->next;
      if (link != NULL) {
        link[0] = NULL;
        link[1] = NULL;
      }
    }
    return memory;
  }
  void Serialise(EdStream &stream, i32 *class_mapping);
};

static __forceinline i32 EdStreamIncludesMember(EdStream &stream, EdRef *member,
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

// FUNCTION: LEGOBATMAN 0x007a1b40
void EdClass::Serialise(EdStream &stream, i32 *class_mapping) {
  i32 count;
  if (stream.BeginBlock("Class") == NULL) {
    return;
  }
  stream.SerialiseString(&name);
  if (stream.version == 0) {
    i32 version_count;
    stream.SerialiseBuffer(&version_count, sizeof(version_count), 1);
  }
  if (stream.mode == 2) {
    count = 0;
    for (EdRef *member = members.First(); member != NULL;
         member = member->next) {
      if (!EdStreamIncludesMember(stream, member, class_mapping)) {
        continue;
      }
      count++;
    }
    stream.SerialiseBuffer(&count, sizeof(count), 1);
    for (EdRef *member = members.First(); member != NULL;
         member = member->next) {
      if (!EdStreamIncludesMember(stream, member, class_mapping)) {
        continue;
      }
      ((EdRefSerialise *)member)->Serialise(stream, class_mapping);
    }
  }
  if (stream.mode == 1) {
    if (stream.version < 3) {
      stream.SerialiseBuffer(&count, sizeof(count), 1);
      for (i32 index = 0; index < count; index++) {
        EdRefSerialise *member =
            new (stream.secondary_buffer->Allocate(sizeof(EdRef)))
                EdRefSerialise;
        member->Serialise(stream, NULL);
        AddType(member);
      }
    }
    stream.SerialiseBuffer(&count, sizeof(count), 1);
    for (i32 index = 0; index < count; index++) {
      EdRefSerialise *member =
          new (stream.secondary_buffer->Allocate(sizeof(EdRef))) EdRefSerialise;
      if (member != NULL) {
        member->Serialise(stream, NULL);
        AddType(member);
      } else {
        Unk007958e0();
      }
    }
  }
  stream.EndBlock();
}

// The object interface's slot 26 serialises the class-specific data.
struct EdObjectSerialiseView {
  virtual void Unk00();
  virtual void Unk04();
  virtual void Unk08();
  virtual void Unk0c();
  virtual void Unk10();
  virtual void Unk14();
  virtual void Unk18();
  virtual void Unk1c();
  virtual void Unk20();
  virtual void Unk24();
  virtual void Unk28();
  virtual void Unk2c();
  virtual void Unk30();
  virtual void Unk34();
  virtual void Unk38();
  virtual void Unk3c();
  virtual void Unk40();
  virtual void Unk44();
  virtual void Unk48();
  virtual void Unk4c();
  virtual void Unk50();
  virtual void Unk54();
  virtual void Unk58();
  virtual void Unk5c();
  virtual void Unk60();
  virtual void Unk64();
  virtual void SerialiseObject(EdStream &stream, void *object);
};

// GLOBAL: LEGOBATMAN 0x009a9308
extern EdType *g_unk009a9308; // theRegistry.types
// GLOBAL: LEGOBATMAN 0x009a9328
extern i32 g_unk009a9328; // theRegistry.type_count

// FUNCTION: LEGOBATMAN 0x007a1de0
void EdClass::SerialiseObject(EdStream &stream, void *object,
                              EdClass *stream_class, EdRegistry *source) {
  if (stream.BeginBlock("Object") == NULL) {
    return;
  }
  if (object != NULL) {
    u8 data[256];
    for (EdRef *stream_member = stream_class->members.first;
         stream_member != NULL; stream_member = stream_member->next) {
      EdRef *member = FindTypeRef(stream_member->name, 0);
      if (member != NULL) {
        if (stream.mode == 1 ||
            (stream.mode == 2 &&
             EdStreamIncludesMember(stream, member, NULL))) {
          if (member->attributes & 0x80000000) {
            EdClass *source_class = source->GetClass(stream_member->type_id);
            EdClass *member_class = g_unk009a92f0.GetClass(member->type_id);
            void *member_object = member->GetMemberObject(object);
            member_class->SerialiseObject(stream, member_object, source_class,
                                          source);
          } else {
            EdType *stream_type = source->GetType(stream_member->type_id);
            u8 *entry = g_unk009a92f0.FindTable18Entry(
                g_unk009a92f0.MapName(stream_type->name));
            EdType *type = g_unk009a92f0.GetType(member->type_id);
            i32 type_size = member->size > 0 ? member->size : type->size;
            if (stream.mode == 2) {
              member->GetMemberData(object, member->type_id, data,
                                    sizeof(data));
            }
            ((EdType *)entry)
                ->serialise(stream, data, type_size, member->type_id);
            if (stream.mode == 1) {
              member->SetMemberData(object, member->type_id, data, sizeof(data),
                                    NULL);
            }
          }
        }
      } else {
        EdType *stream_type = source->GetType(stream_member->type_id);
        if (stream_member->size > 0) {
          if (NuStrICmp(stream_type->name, "String") == 0) {
            i32 length;
            stream.SerialiseBuffer(&length, sizeof(length), 1);
            stream.Eat(length, 1);
          } else {
            stream.Eat(stream_member->size, 1);
          }
        } else {
          stream.Eat(stream_type->size, 1);
        }
      }
    }
    if (object_interface != NULL) {
      ((EdObjectSerialiseView *)object_interface)
          ->SerialiseObject(stream, object);
    }
  }
  stream.EndBlock();
}

// FUNCTION: LEGOBATMAN 0x007a2090
EdView *EdViewOwner::AddView(char const *name) {
  EdView *view = new EdView;
  view->name.Assign(name);
  view->next = NULL;
  view->previous = last;
  if (last != NULL) {
    last->next = view;
  }
  last = view;
  if (first == NULL) {
    first = view;
  }
  count++;
  return view;
}

// SYNTHETIC: LEGOBATMAN 0x007a2220 SpecialObject::`scalar deleting destructor'

// SYNTHETIC: LEGOBATMAN 0x007a2240 SceneObject::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x007a2280
Placeable *SceneObject::Clone(i32 new_attributes) const {
  SceneInstance *clone = theSceneObjectHelper.CreateObject(0, 0, 0);
  if (clone != NULL) {
    ((EdClass *)theSceneObjectHelper.unknown_04)
        ->CopyObject(clone, (void *)this);
    clone->attributes = new_attributes;
  }
  return clone;
}

// SYNTHETIC: LEGOBATMAN 0x007a22c0 SceneInstance::`scalar deleting destructor'

// GLOBAL: LEGOBATMAN 0x009a9234
extern f32 g_unk009a9234; // saga: SplineMinStep

// FUNCTION: LEGOBATMAN 0x007a2310
void SceneObjectHelper::Initialise() {
  i32 class_index = g_unk009a9330++;
  EdClassEntry *object_class = &g_unk009a930c[class_index];
  object_class->name = "SceneObject";
  object_class->object_interface = this;
  object_class->flags = 0x100;
  object_class->unknown_08 = 0;
  if (this != NULL) {
    unknown_04 = (u32)object_class;
  }
  object_class->AddType(
      new EdRefConstruct("Placeable", "Placeable", 0, 0, 0, NULL, 0));
  object_class->AddType(new EdRefSpecialObject("NuHSpecial", "Object",
                                               0x80000009, 0, 0, NULL, 0));
  object_class->AddType(
      new EdRefSpecialObject("Int", "Visible", 0x8000000a, 0, 0, NULL, 0));
  object_class->AddType(
      new EdRefSpecialObject("Int", "Collision", 0x8000000b, 0, 0, NULL, 0));
  object_class->AddType(
      new EdRefPlaceable("Int", "Attributes", 0x80000003, 0, 0x10400000, NULL));
  object_class->AddType(
      new EdRefPlaceable("Short", "LEDFile", 0x80000001, 0, 0x10400000, NULL));
  object_class->AddType(
      new EdRefPlaceable("String", "Name", 0x80000004, 250, 0x10400000, NULL));
  object_class->AddType(
      new EdRefPlaceable("VuMtx", "Pos", 0x80000007, 0, 0x10400000, NULL));
  PlaceableObjectType *type =
      &g_unk02a12620.object_types[g_unk02a12620.object_type_count++];
  type->name = "Scene Object";
  type->object_interface = this;
  scene_id = g_unk02a12620.object_type_count;
  EdSubSystemLink *link = &static_cast<EdSubSystemLink &>(*this);
  link->next = NULL;
  link->previous = g_unk02a12614.last;
  if (g_unk02a12614.last != NULL) {
    g_unk02a12614.last->next = link;
  }
  i32 was_empty = g_unk02a12614.first == NULL;
  g_unk02a12614.last = link;
  if (was_empty) {
    g_unk02a12614.first = link;
  }
  g_unk02a12614.count++;
  for (i32 index = 0; index < 32; index++) {
    slots_9c[index] = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x007a26e0
void SplineKnot::Smooth() {
  VuVec before;
  VuVec after;
  VuVec centre;
  __declspec(align(16)) VuVec out;
  VuVec in;
  before.x = 0.0f;
  before.y = 0.0f;
  before.z = 0.0f;
  after.x = 0.0f;
  after.y = 0.0f;
  after.z = 0.0f;
  VuVecCopy(centre, position);
  if (previous != NULL && next != NULL) {
    VuVecCopy(before, next->position);
    VuVecCopy(after, previous->position);
  } else {
    if (next != NULL) {
      VuVecCopy(before, next->position);
      VuVecCopy(after, position);
    }
    if (previous != NULL) {
      VuVecCopy(before, position);
      VuVecCopy(after, previous->position);
    }
  }
  VuVec delta = (before - after) * 0.1f;
  VuVecCopy(out, delta + centre);
  VuVecCopy(in, centre - delta);
  if (spline != NULL) {
    if (spline->drop) {
      out.y = out.y - 10.0;
    }
    if (spline->drop) {
      in.y = in.y - 10.0;
    }
  }
  VuVecCopy(out_tangent, out);
  VuVecCopy(in_tangent, in);
}

// FUNCTION: LEGOBATMAN 0x007a28b0
void SplineObject::SmoothKnots() {
  for (SplineKnot *knot = knots.First(); knot != NULL; knot = knot->next) {
    knot->Smooth();
  }
}

// FUNCTION: LEGOBATMAN 0x007a28d0
void SplineObject::GenPointsAndCentre() {
  if ((attributes & 0x2000000) == 0) {
    if (step < g_unk009a9234) {
      GenLinearPoints();
    } else {
      GenBezierPoints();
    }
  }
  i32 index = 0;
  i32 total = points.Count();
  centre.x = 0.0f;
  centre.y = 0.0f;
  centre.z = 0.0f;
  centre.w = 1.0f;
  if (total != 0) {
    __declspec(align(16)) VuVec point;
    for (index = 0; index < total; index++) {
      points.GetPoint(index, point);
      NuVecAddInline(&centre.x, &centre.x, &point.x);
    }
    f32 scale = 1.0f / total;
    NuVecScaleInline(&centre.x, &centre.x, scale);
  }
}

// STUB: LEGOBATMAN 0x007a29b0
SplineObject *SplineObject::Clone(i32) {
  SplineObject *clone = (SplineObject *)new EdPlaceableDerived;
  const char *name = GetName();
  clone->SetName(name);
  SplineKnot *source = knots.first;
  for (i32 index = 0; index < knots.count; index++) {
    SplineKnot *knot = new SplineKnot;
    knot->spline = clone;
    clone->knots.InsertAfter(knot, NULL);
    VuVecCopy(knot->position, source->position);
    VuVecCopy(knot->in_tangent, source->in_tangent);
    VuVecCopy(knot->out_tangent, source->out_tangent);
    source = source->next;
  }
  clone->step = step;
  clone->height = height;
  clone->drop = drop;
  clone->closed = closed;
  clone->GenPointsAndCentre();
  return clone;
}

// Stand-in for 0x0079df00 (lives in unk_0079d510.cpp): its body shows the
// caller below that ECX survives the call.
namespace {
struct EdClassAddStandIn : EdClass {
  void AddType(EdRef *member);
};

// Out of class: VC8 takes no register summary from an inline function.
__declspec(noinline) void EdClassAddStandIn::AddType(EdRef *member) {
  member->next = NULL;
  member->previous = members.last;
  if (members.last != NULL) {
    members.last->next = member;
  }
  if (members.first == NULL) {
    members.first = member;
  }
  members.last = member;
  members.count++;
  flags |= member->attributes & 0x17a;
  if (member->attributes & 0x80000000) {
    i32 id = member->type_id;
    EdClassEntry *member_class =
        id >= 0 && id < g_unk009a9330 ? &g_unk009a930c[id] : NULL;
    flags |= member_class->flags & 0x17a;
  }
}
} // namespace

// FUNCTION: LEGOBATMAN 0x007a2ae0
void SplineHelper::Initialise() {
  i32 class_index = g_unk009a9330++;
  EdClass *spline_class = (EdClass *)&g_unk009a930c[class_index];
  spline_class->name = "Spline";
  spline_class->object_interface = this;
  spline_class->flags = 0x8400100;
  spline_class->unknown_08 = 0;
  if (this != NULL) {
    object_class = spline_class;
  }
  spline_class->AddType(
      new EdRefConstruct("Placeable", "Placeable", 0, 0, 0, NULL, 0));
  spline_class->AddType(
      new EdRefSpline("Float", "Height", 0x80000002, 0, 0, NULL));
  spline_class->AddType(
      new EdRefSpline("Float", "Step", 0x80000001, 0, 0, NULL));
  spline_class->AddType(new EdRefSpline("Int", "Drop", 0x80000003, 0, 0, NULL));
  spline_class->AddType(
      new EdRefSpline("Int", "Closed", 0x80000004, 0, 0, NULL));
  spline_class->AddType(
      new EdRefPlaceable("Short", "LEDFile", 0x80000001, 0, 0x10400000, NULL));
  spline_class->AddType(new EdRefPlaceable("String", "Spline", 0x80000004, 250,
                                           0x10400000, NULL));
  PlaceableObjectType *type =
      &g_unk02a12620.object_types[g_unk02a12620.object_type_count++];
  type->name = "Spline Object";
  type->object_interface = this;
  unknown_08 = g_unk02a12620.object_type_count;

  class_index = g_unk009a9330++;
  EdClassAddStandIn *knot_class =
      (EdClassAddStandIn *)&g_unk009a930c[class_index];
  knot_class->name = "Knot";
  knot_class->object_interface = &theKnotHelper;
  knot_class->flags = 0x18400000;
  knot_class->unknown_08 = 0;
  theKnotHelper.object_class = knot_class;
  EdRef *position = new EdRefKnot("VuVec", "Pos", 0x80000003, 0, 8, NULL);
  theKnotHelper.position_member = position;
  EdRef *in_tangent = new EdRefKnot("VuVec", "In", 0x80000004, 0, 8, NULL);
  theKnotHelper.in_tangent_member = in_tangent;
  EdRef *out_tangent = new EdRefKnot("VuVec", "Out", 0x80000005, 0, 8, NULL);
  theKnotHelper.out_tangent_member = out_tangent;
  knot_class->AddType(
      new EdRefKnot("String", "Spline", 0x80000001, 0x20, 0x10000002, NULL));
  knot_class->AddType(
      new EdRefKnot("Char", "LEDFile", 0x80000006, 0, 0x10000100, NULL));
  knot_class->AddType(theKnotHelper.position_member);
  knot_class->AddType(theKnotHelper.in_tangent_member);
  knot_class->AddType(theKnotHelper.out_tangent_member);
  knot_class->AddType(
      new EdRefKnot("Float", "Radius", 0x80000002, 0, 0x10000040, NULL));
}

// FUNCTION: LEGOBATMAN 0x007a2fa0
void SplineHelper::GeneratePoints(i32, i32) {
  for (SplineObject *spline = objects.first; spline != NULL;
       spline = spline->next) {
    spline->GenPointsAndCentre();
  }
}

struct Unk_007a2fc0_s {
  i32 field_00; // 0x0
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  Unk_007a2fc0_s();
};

// FUNCTION: LEGOBATMAN 0x007a2fc0
Unk_007a2fc0_s::Unk_007a2fc0_s() {
  field_00 = 0;
  field_04 = 0;
  field_08 = 0;
}

// FUNCTION: LEGOBATMAN 0x007a2fd0
EdRegistry *Unk_007a2fd0(MemoryBuffer *buffer) {
  EdRegistry *object = NULL;
  void *memory = buffer->Allocate(sizeof(EdRegistry));
  if (memory != NULL) {
    object = new (memory) EdRegistry();
  }
  return object;
}

// FUNCTION: LEGOBATMAN 0x007a3040
i32 LevelEditor::Load(char *filename, VARIPTR *buffer, VARIPTR *buffer_end_in,
                      i32 flags) {
  MemoryBuffer source;
  MemoryBuffer scratch;
  i32 loaded;
  i32 scene;
  char scene_name[0x20];
  char directory[0x80];
  char path[0x80];
  source.Set(buffer, buffer_end_in);
  if (buffer_from_front == 0) {
    buffer_end = *buffer_end_in;
    buffer_begin.addr = buffer_end_in->addr - 0x40000;
  }
  NuFileExtractPath(directory, filename);
  NuFileExtractFile(scene_name, filename);
  Placeable_CurrentLedFile = AddScene(scene_name, 0, 1, 1);
  scene = Placeable_CurrentLedFile;
  if (scene != -1) {
    NuStrCpy(scenes[scene].directory, directory);
  }
  led_file_id = scene;
  buffer_cursor = buffer_begin;
  scratch.Set(&buffer_cursor, &buffer_end);
  SetSaveFilename(filename);
  if (multi_load_active == 0) {
    theClassEditor.Unk796910(&source, &scratch);
  }
  char *suffix = NULL;
  loaded = 0;
  for (i32 level = 0; level < g_unk009a9320; level++) {
    if (level >= 0 && level < g_unk009a9320) {
      suffix = (char *)g_unk009a9304 + level * 0x20;
    } else {
      suffix = NULL;
    }
    sprintf(path, "%s%s%s.led", directory, scene_name, suffix);
    void *data = scratch.position->void_ptr;
    i32 size = NuFileLoadBuffer(path, data, scratch.remaining);
    if (size > 0) {
      scratch.Skip(size);
      i32 file = NuMemFileOpen(data, size, 0);
      if (file != 0) {
        EdFileInputStream stream(&source, &scratch);
        if (flags != 0) {
          stream.flags = 0x200000;
        }
        stream.Open(file);
        loaded |= ReadStream(stream);
        stream.Close();
        NuFileClose(file);
      } else {
        Unk007958f0(save_filename);
      }
    } else {
      Unk007958f0(save_filename);
    }
  }
  if (multi_load_active == 0) {
    theClassEditor.Unk796960(&source, &scratch);
  }
  if (loaded != 0) {
    scenes[scene].flags |= 2;
    Placeable_CurrentLedFile = -1;
    return scene;
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x007a33b0
i32 LevelEditor::LoadState(VARIPTR *buffer, VARIPTR *buffer_end_in,
                           VARIPTR *scratch_begin, VARIPTR *scratch_end,
                           VARIPTR *file_begin, VARIPTR *file_end) {
  i32 result;
  loading = 1;
  MemoryBuffer source;
  MemoryBuffer scratch;
  scratch.Set(scratch_begin, scratch_end);
  result = 0;
  if (multi_load_active == 0) {
    theClassEditor.Unk796910(&source, &scratch);
  }
  i32 file_size = file_end->addr - file_begin->addr;
  i32 file = NuMemFileOpen(file_begin->void_ptr, file_size, 0);
  if (file != 0) {
    EdFileInputStream stream(&source, &scratch);
    stream.Open(file);
    stream.flags = 0x400000;
    result = ReadStream(stream);
    stream.Close();
    NuFileClose(file);
  }
  if (multi_load_active == 0) {
    theClassEditor.Unk796960(&source, &scratch);
  }
  loading = 0;
  return result;
}

// FUNCTION: LEGOBATMAN 0x007a3550
i32 LevelEditor::Save() {
  if (active == 0) {
    return 0;
  }
  i32 saved_any = 0;
  for (i32 scene = 0; scene < 0x20; scene++) {
    theClassEditor.Unk7969b0();
    for (i32 level = 0; level < g_unk009a9320; level++) {
      char *suffix;
      if (level >= 0 && level < g_unk009a9320) {
        suffix = (char *)g_unk009a9304 + level * 0x20;
      } else {
        suffix = NULL;
      }
      sprintf(save_filename, "%s/%s%s.led", scenes[scene].directory,
              scenes[scene].name, suffix);
      if ((scenes[scene].flags & 2) && save_filename) {
        buffer_cursor = buffer_begin;
        VARIPTR *cursor = &buffer_cursor;
        VARIPTR *limit = &buffer_end;
        i32 room = limit->addr - cursor->addr;
        void *data = cursor->void_ptr;
        i32 file = NuMemFileOpen(data, room, 1);
        if (file != 0) {
          EdFileOutputStream stream;
          stream.Open(file);
          stream.led_file = scene;
          stream.layer = level;
          WriteStream(stream);
          i32 size = NuFilePos(file);
          stream.Close();
          NuFileClose(file);
          i32 output = NuFileOpen(save_filename, 1);
          if (output != 0) {
            NuFileWrite(output, data, size);
            NuFileClose(output);
            scenes[scene].flags |= 4;
            saved_any = 1;
          } else {
            scenes[scene].flags &= ~4;
            Unk007958f0(save_filename);
          }
        } else {
          Unk007958f0(save_filename);
        }
      }
    }
  }
  theClassEditor.Unk7969f0();
  return saved_any;
}

// FUNCTION: LEGOBATMAN 0x007a37c0
i32 LevelEditor::SaveState(i32 scene_index, VARIPTR *buffer,
                           VARIPTR *buffer_end) {
  i32 size = buffer_end->addr - buffer->addr;
  i32 file = NuMemFileOpen(buffer->void_ptr, size, 1);
  if (file != 0) {
    loading = 1;
    EdFileOutputStream stream;
    stream.Open(file);
    stream.flags = 0x400000;
    stream.led_file = scene_index;
    WriteStream(stream);
    size = NuFilePos(file);
    stream.Close();
    NuFileClose(file);
  } else {
    Unk007958f0(editor_filename);
  }
  loading = 0;
  return size;
}

// FUNCTION: LEGOBATMAN 0x007a38e0
i32 LevelEditor::SaveState(VARIPTR *buffer, VARIPTR *buffer_end) {
  i32 size = buffer_end->addr - buffer->addr;
  i32 result = 0;
  i32 file = NuMemFileOpen(buffer->void_ptr, size, 1);
  if (file != 0) {
    loading = 1;
    EdFileOutputStream stream;
    stream.Open(file);
    stream.flags = 0x400000;
    result = WriteStream(stream);
    NuFilePos(file);
    stream.Close();
    NuFileClose(file);
  } else {
    Unk007958f0(editor_filename);
  }
  loading = 0;
  return result;
}

// FUNCTION: LEGOBATMAN 0x007a3a00
void EdRegistry::Serialise(EdStream &stream) {
  if (stream.BeginBlock("TypeList")) {
    stream.SerialiseBuffer(&type_count, sizeof(type_count), 1);
    for (i32 index = 0; index < type_count; index++) {
      EdType *type = &types[index];
      if (stream.BeginBlock("Type")) {
        stream.SerialiseString(&type->name);
        stream.SerialiseBuffer(&type->size, sizeof(type->size), 1);
        stream.EndBlock();
      }
    }
    stream.EndBlock();
  }
  if (stream.BeginBlock("ClassList")) {
    if (stream.mode == 2) {
      i32 count = 0;
      i32 mapping[64];
      GetStreamClassMapping(stream, mapping, count, 64);
      stream.SerialiseBuffer(&count, sizeof(count), 1);
      for (i32 index = 0; index < class_count; index++) {
        if (mapping[index] != -1) {
          ((EdClass *)&classes[index])->Serialise(stream, mapping);
        }
      }
    }
    if (stream.mode == 1) {
      stream.SerialiseBuffer(&class_count, sizeof(class_count), 1);
      for (i32 index = 0; index < class_count; index++) {
        ((EdClass *)&classes[index])->Serialise(stream, NULL);
      }
    }
    stream.EndBlock();
  }
}

void Unk_007958e0();

// The class-facing view of an object interface.
struct EdObjectClassView {
  virtual void Unk00();
  virtual void Unk04();
  virtual void Unk08();
  virtual void Unk0c();
  virtual void *GetNextObject(void *current);
  virtual void *CreateObject(void *source, i32 attributes, i32 context);
  virtual void Unk18();
  virtual void Unk1c();
  virtual void Unk20();
  virtual void Unk24(void *object, i32 hook_result);

  EdClass *object_class; // 0x04
};

static __forceinline EdClass *FindClass(EdRegistry *registry, char *name) {
  for (i32 index = 0; index < registry->class_count; index++) {
    if (NuStrICmp(registry->classes[index].name, name) == 0) {
      return (EdClass *)&registry->classes[index];
    }
  }
  return NULL;
}

static __forceinline char *MapClassName(EdRegistry *registry, char *name) {
  for (i32 index = 0; index < registry->mapping_count; index++) {
    if (NuStrICmp(registry->mappings[index].source, name) == 0) {
      return registry->mappings[index].destination;
    }
  }
  return name;
}

static __forceinline void *CreateClassObject(EdObjectClassView *interface_view,
                                             void *source, i32 context) {
  i32 hook_result = 0;
  if (g_unk009a9318 != NULL && interface_view->object_class != NULL &&
      (interface_view->object_class->flags & 0x100000) != 0) {
    hook_result = g_unk009a9318(context);
  }
  void *object = interface_view->CreateObject(source, 4, context);
  if (object != NULL) {
    interface_view->Unk24(object, hook_result);
  }
  return object;
}

static __forceinline void
NotifyCreateClassObject(void *object, EdClass *object_class, i32 flags) {
  for (i32 client = 0; client < g_unk009a9340; client++) {
    g_unk009a9314[client]->Unk00(object, (i32)object_class, 0, 0, 0, flags);
  }
}

// STUB: LEGOBATMAN 0x007a3b70
void EdRegistry::SerialiseObjects(EdStream &stream, EdRegistry *source) {
  i32 object_flags;
  i32 layer_mask;
  char object_name[256];
  i32 object_count;
  i32 count;
  i32 index;
  EdClass *source_class;
  i32 object_index;
  void *object;

  if (stream.mode == 2) {
    count = 0;
    for (index = 0; index < class_count; index++) {
      EdClassEntry *object_class = &classes[index];
      if (object_class->object_interface == NULL) {
        continue;
      }
      if (!EdStreamIncludesClass(stream, object_class)) {
        continue;
      }
      count++;
    }
    stream.SerialiseBuffer(&count, sizeof(count), 1);
    for (index = 0; index < class_count; index++) {
      EdClass *object_class = (EdClass *)&classes[index];
      if (object_class->object_interface == NULL) {
        continue;
      }
      if (!EdStreamIncludesClass(stream, (EdClassEntry *)object_class)) {
        continue;
      }
      stream.BeginBlock("ObjectList");
      stream.SerialiseString(&object_class->name);
      object_count = 0;
      for (object = ((EdObjectClassView *)object_class->object_interface)
                        ->GetNextObject(NULL);
           object != NULL;
           object = ((EdObjectClassView *)object_class->object_interface)
                        ->GetNextObject(object)) {
        if (IsStreamObject(stream, object_class, object)) {
          object_count++;
        }
      }
      stream.SerialiseBuffer(&object_count, sizeof(object_count), 1);
      for (object = ((EdObjectClassView *)object_class->object_interface)
                        ->GetNextObject(NULL);
           object != NULL;
           object = ((EdObjectClassView *)object_class->object_interface)
                        ->GetNextObject(object)) {
        if (!IsStreamObject(stream, object_class, object)) {
          continue;
        }
        stream.BeginBlock("Object");
        object_flags = 0;
        object_class->GetAttributeData(object, 1, g_unk02a125e0, &object_flags,
                                       0);
        stream.SerialiseBuffer(&object_flags, sizeof(object_flags), 1);
        layer_mask = 0;
        object_class->GetAttributeData(object, 0x200, g_unk02a125d8,
                                       &layer_mask, 0);
        stream.SerialiseBuffer(&layer_mask, sizeof(layer_mask), 1);
        if ((object_flags & 0x2000000) != 0 ||
            (object_class->flags & 0x4000000) != 0) {
          object_class->GetAttributeData(object, 4, g_unk02a125f0, object_name,
                                         sizeof(object_name));
          stream.SerialiseString(object_name, sizeof(object_name));
        }
        object_class->SerialiseObject(stream, object);
        stream.EndBlock();
      }
      stream.EndBlock();
    }
  }

  if (stream.mode == 1) {
    if (stream.version > 3) {
      stream.SerialiseBuffer(&count, sizeof(count), 1);
      for (index = 0; index < count; index++) {
        if (stream.BeginBlock("ObjectList") != NULL) {
          char class_name[128];
          stream.SerialiseString(class_name, sizeof(class_name));
          source_class = FindClass(source, class_name);
          EdClass *object_class =
              FindClass(this, MapClassName(this, source_class->name));
          if (object_class != NULL && object_class->object_interface != NULL) {
            stream.SerialiseBuffer(&object_count, sizeof(object_count), 1);
            if (object_count > 0 &&
                NuStrICmp(object_class->name, "aiscript") == 0) {
              Unk_007958e0();
              object_count = 0;
            }
            for (object_index = 0; object_index < object_count;
                 object_index++) {
              if (stream.version > 5) {
                stream.BeginBlock("Object");
              }
              stream.SerialiseBuffer(&object_flags, sizeof(object_flags), 1);
              layer_mask = 0;
              if (stream.version > 5) {
                stream.SerialiseBuffer(&layer_mask, sizeof(layer_mask), 1);
              }
              if (layer_mask != 0 && (unknown_0c & layer_mask) == 0) {
                unknown_10[0]++;
              } else {
                if (object_flags & 0x2000000) {
                  stream.SerialiseString(object_name, sizeof(object_name));
                  object = object_class->FindObject(object_name);
                } else if (object_class->flags & 0x4000000) {
                  stream.SerialiseString(object_name, sizeof(object_name));
                  object = object_class->FindObject(object_name);
                  object = object != NULL
                               ? CreateClassObject(
                                     (EdObjectClassView *)
                                         object_class->object_interface,
                                     object, 6)
                               : NULL;
                } else {
                  object = CreateClassObject(
                      (EdObjectClassView *)object_class->object_interface, NULL,
                      6);
                }
                object_class->SerialiseObject(stream, object, source_class,
                                              source);
                if (object != NULL) {
                  NotifyCreateClassObject(object, object_class, 4);
                }
              }
              if (stream.version > 5) {
                stream.EndBlock();
              }
            }
          }
        }
        stream.EndBlock();
      }
    } else {
      for (index = 0; index < source->class_count; index++) {
        source_class = source->GetClass(index);
        EdClass *object_class =
            FindClass(this, MapClassName(this, source_class->name));
        if (object_class != NULL && object_class->object_interface != NULL) {
          if (stream.BeginBlock("ObjectList") != NULL) {
            stream.SerialiseBuffer(&object_count, sizeof(object_count), 1);
            for (object_index = 0; object_index < object_count;
                 object_index++) {
              stream.SerialiseBuffer(&object_flags, sizeof(object_flags), 1);
              if (object_flags & 0x2000000) {
                stream.SerialiseString(object_name, sizeof(object_name));
                object = object_class->FindObject(object_name);
              } else if (object_class->flags & 0x4000000) {
                stream.SerialiseString(object_name, sizeof(object_name));
                object = object_class->FindObject(object_name);
                object =
                    object != NULL
                        ? CreateClassObject((EdObjectClassView *)
                                                object_class->object_interface,
                                            object, 2)
                        : NULL;
              } else {
                object = CreateClassObject(
                    (EdObjectClassView *)object_class->object_interface, NULL,
                    2);
              }
              object_class->SerialiseObject(stream, object, source_class,
                                            source);
              if (object != NULL) {
                NotifyCreateClassObject(object, object_class, 0);
              }
            }
          }
          stream.EndBlock();
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x007a4520
void ClassEditorView::Serialise(EdStream &stream) {
  if (stream.mode == 2) {
    g_unk009a92f0.Serialise(stream);
    g_unk009a92f0.SerialiseObjects(stream, NULL);
  }
  if (stream.mode == 1) {
    MemoryBuffer *saved = stream.memory_buffer;
    stream.memory_buffer = stream.secondary_buffer;
    EdRegistry *source = Unk_007a2fd0(stream.secondary_buffer);
    source->Initialise(*stream.secondary_buffer->position,
                       *stream.secondary_buffer->end, 50, 50, 0, 0, 1);
    source->Serialise(stream);
    stream.memory_buffer = saved;
    g_unk009a92f0.SerialiseObjects(stream, source);
  }
}

// GLOBAL: LEGOBATMAN 0x009d10c4
extern i32 g_unk009d10c4;

// FUNCTION: LEGOBATMAN 0x007a45a0
i32 Unk_007a45a0() { return g_unk009d10c4; }

// saga-pc VertexDeclarations.cpp PCVertexElementFill
// FUNCTION: LEGOBATMAN 0x007a45c0
static void PCVertexElementFill(D3DVERTEXELEMENT9 *element, u16 stream,
                                u16 offset, u8 type, u8 method, u8 usage,
                                u8 usage_index) {
  element->Stream = stream;
  element->Offset = offset;
  element->Type = type;
  element->Method = method;
  element->Usage = usage;
  element->UsageIndex = usage_index;
}

// Keeps PCVertexElementFill alive and static until its caller is in this file.
void Unk_InlineUser_007a45c0(D3DVERTEXELEMENT9 *element, u16 stream, u16 offset,
                             u8 type, u8 method, u8 usage, u8 usage_index) {
  PCVertexElementFill(element, stream, offset, type, method, usage,
                      usage_index);
  PCVertexElementFill(element + 1, stream, offset, type, method, usage,
                      usage_index);
}

// Constructor of an unidentified class: clears its two dwords.
struct Unk007a45b0 {
  u32 unknown_00;
  u32 unknown_04;
  Unk007a45b0();
};

// FUNCTION: LEGOBATMAN 0x007a45b0
Unk007a45b0::Unk007a45b0() : unknown_00(0), unknown_04(0) {}

// Constructor of an unidentified class: clears the two dwords after the first.
struct Unk007a45f0 {
  u32 unknown_00;
  u32 unknown_04;
  u32 unknown_08;
  Unk007a45f0();
};

// FUNCTION: LEGOBATMAN 0x007a45f0
Unk007a45f0::Unk007a45f0() : unknown_04(0), unknown_08(0) {}

struct Unk007a4600Value {
  u32 first;
  u32 second;
};

struct Unk007a4600 {
  u32 key;
  Unk007a4600Value value;

  Unk007a4600(const u32 &new_key, const Unk007a4600Value &new_value);
};

// FUNCTION: LEGOBATMAN 0x007a4600
Unk007a4600::Unk007a4600(const u32 &new_key, const Unk007a4600Value &new_value)
    : key(new_key), value(new_value) {}

// FUNCTION: LEGOBATMAN 0x007a4640
static __declspec(noinline) void Unk_007a4640(f32 *out, f32 x, f32 y, f32 z,
                                              f32 w) {
  out[0] = x;
  out[1] = y;
  out[2] = z;
  out[3] = w;
}

// Keeps Unk_007a4640 alive and static until its caller is in this file.
void Unk_InlineUser_007a4640(f32 *out, const f32 *v) {
  Unk_007a4640(out, v[0], v[1], v[2], v[3]);
  Unk_007a4640(out + 4, v[4], v[5], v[6], v[7]);
}

// Unsigned comparisons on the first dword of an unidentified class.
struct Unk007a4620 {
  u32 key;
  i32 Unk_007a4620(const Unk007a4620 &other) const;
  i32 Unk_007a4630(const Unk007a4620 &other) const;
};

// FUNCTION: LEGOBATMAN 0x007a4620
i32 Unk007a4620::Unk_007a4620(const Unk007a4620 &other) const {
  return key < other.key;
}

// FUNCTION: LEGOBATMAN 0x007a4630
i32 Unk007a4620::Unk_007a4630(const Unk007a4620 &other) const {
  return key > other.key;
}

// A 12-byte entry of a table sorted by its key.
struct Unk007a4660Entry {
  u32 key;
  u32 unknown_04;
  u32 unknown_08;
};

// FUNCTION: LEGOBATMAN 0x007a4660
Unk007a4660Entry *Unk_007a4660(const Unk007a4660Entry *key,
                               Unk007a4660Entry *first, i32 count, u8 *found) {
  Unk007a4660Entry *last = first + count - 1;
  Unk007a4660Entry *middle;
  while (first <= last) {
    middle = first + (last - first) / 2;
    if (middle->key < key->key) {
      first = middle + 1;
    } else if (middle->key > key->key) {
      last = middle - 1;
    } else {
      *found = 1;
      return middle;
    }
  }
  *found = 0;
  return first;
}

// GLOBAL: LEGOBATMAN 0x02a141a8
extern i32 g_unk02a141a8;
// GLOBAL: LEGOBATMAN 0x02a141b0
extern Unk007a4660Entry g_unk02a141b0[];

void NudxFw_D3DBeginCriticalSection(void);
void NudxFw_D3DEndCriticalSection(void);
extern "C" void
PCDeviceCreateVertexDeclaration(const D3DVERTEXELEMENT9 *elements,
                                IDirect3DVertexDeclaration9 **decl);

static __forceinline void Unk007a46d0ElementSet(D3DVERTEXELEMENT9 *element,
                                                i32 stream, i32 offset,
                                                i32 type, i32 usage,
                                                i32 usage_index) {
  element->Stream = stream;
  element->Offset = offset;
  element->Type = type;
  element->Method = 0;
  element->Usage = usage;
  element->UsageIndex = usage_index;
}

// Returns the cached vertex declaration for a vertex format descriptor,
// building it on first use.
// STUB: LEGOBATMAN 0x007a46d0
i32 FUN_007a46d0(i32 a, i32 b) {
  u32 descriptor = a;
  i32 *stride = (i32 *)b;
  Unk007a4660Entry key;
  u8 found = 0;
  key.unknown_04 = 0;
  key.unknown_08 = 0;
  key.key = descriptor;
  Unk007a4660Entry *record =
      Unk_007a4660(&key, g_unk02a141b0, g_unk02a141a8, &found);
  if (!found) {
    D3DVERTEXELEMENT9 elements[24];
    i32 position;
    i32 normal;
    i32 tangent;
    i32 binormal;
    i32 diffuse;
    i32 specular;
    i32 texture_mode;
    i32 half_texture_mode;
    i32 weights;
    i32 colour2;
    i32 skinned;
    i32 instanced;
    i32 element_count;
    i32 offset;
    i32 offset1;
    NuMemCpy(record + 1, record,
             (g_unk02a141a8 - (record - g_unk02a141b0)) * sizeof(*record));
    ++g_unk02a141a8;
    if (descriptor & 0x10000000) {
      position = 2;
    } else {
      position = descriptor & 1;
    }
    if ((descriptor & 8) != 0 || (descriptor & 0x880000) != 0) {
      normal = 2;
    } else {
      normal = (descriptor >> 2) & 1;
    }
    if ((descriptor & 0x20) != 0 || (descriptor & 0x1000000) != 0) {
      tangent = 2;
    } else {
      tangent = (descriptor >> 4) & 1;
    }
    if ((descriptor & 0x80) != 0 || (descriptor & 0x2000000) != 0) {
      binormal = 2;
    } else {
      binormal = (descriptor >> 6) & 1;
    }
    diffuse = (descriptor >> 8) & 1;
    specular = (descriptor & 0x600) != 0;
    if ((descriptor >> 27) & 1) {
      texture_mode = 0;
    } else {
      texture_mode = (descriptor >> 11) & 7;
    }
    if ((descriptor >> 27) & 1) {
      half_texture_mode = (descriptor >> 11) & 7;
    } else {
      half_texture_mode = 0;
    }
    weights = (descriptor & 0x8000) ? 2 : (descriptor >> 14) & 1;
    colour2 = (descriptor & 0x20000) ? 2 : (descriptor >> 16) & 1;
    instanced = (descriptor >> 22) & 1;
    skinned = (descriptor >> 26) & 1;
    element_count = 0;
    offset = 0;
    offset1 = 0;
    switch (position) {
    case 1:
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_POSITION, 0);
      ++element_count;
      offset += 12;
      break;
    case 2:
      Unk007a46d0ElementSet(&elements[element_count], 1, offset,
                            D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_POSITION, 0);
      ++element_count;
      offset1 = 12;
      Unk007a46d0ElementSet(&elements[element_count], 2, 0, D3DDECLTYPE_FLOAT3,
                            D3DDECLUSAGE_POSITION, 1);
      ++element_count;
      break;
    }
    switch (normal) {
    case 1:
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_NORMAL, 0);
      ++element_count;
      offset += 12;
      break;
    case 2:
      if (g_unk009d10c4 > 1) {
        Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                              D3DDECLTYPE_UBYTE4N, D3DDECLUSAGE_NORMAL, 0);
        ++element_count;
        offset += 4;
      } else {
        Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                              D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_NORMAL, 0);
        ++element_count;
        offset += 4;
      }
      break;
    }
    switch (tangent) {
    case 1:
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_TANGENT, 0);
      ++element_count;
      offset += 12;
      break;
    case 2:
      if (g_unk009d10c4 > 1) {
        Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                              D3DDECLTYPE_UBYTE4N, D3DDECLUSAGE_TANGENT, 0);
        ++element_count;
        offset += 4;
      } else {
        Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                              D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_TANGENT, 0);
        ++element_count;
        offset += 4;
      }
      break;
    }
    switch (binormal) {
    case 1:
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_TANGENT, 1);
      ++element_count;
      offset += 12;
      break;
    case 2:
      if (g_unk009d10c4 > 1) {
        Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                              D3DDECLTYPE_UBYTE4N, D3DDECLUSAGE_TANGENT, 1);
        ++element_count;
        offset += 4;
      } else {
        Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                              D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_TANGENT, 1);
        ++element_count;
        offset += 4;
      }
      break;
    }
    if (diffuse) {
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_COLOR, 0);
      ++element_count;
      offset += 4;
    }
    if (specular) {
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_COLOR, 1);
      ++element_count;
      offset += 4;
    }
    switch (texture_mode) {
    case 1:
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT2, D3DDECLUSAGE_TEXCOORD, 0);
      ++element_count;
      offset += 8;
      break;
    case 2:
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT4, D3DDECLUSAGE_TEXCOORD, 0);
      ++element_count;
      offset += 16;
      break;
    case 3:
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT4, D3DDECLUSAGE_TEXCOORD, 0);
      ++element_count;
      offset += 16;
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT2, D3DDECLUSAGE_TEXCOORD, 1);
      ++element_count;
      offset += 8;
      break;
    case 4:
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT4, D3DDECLUSAGE_TEXCOORD, 0);
      ++element_count;
      offset += 16;
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT4, D3DDECLUSAGE_TEXCOORD, 1);
      ++element_count;
      offset += 16;
      break;
    }
    switch (half_texture_mode) {
    case 1:
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT16_2, D3DDECLUSAGE_TEXCOORD, 0);
      ++element_count;
      offset += 4;
      break;
    case 2:
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT16_4, D3DDECLUSAGE_TEXCOORD, 0);
      ++element_count;
      offset += 8;
      break;
    case 3:
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT16_4, D3DDECLUSAGE_TEXCOORD, 0);
      ++element_count;
      offset += 8;
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT16_2, D3DDECLUSAGE_TEXCOORD, 1);
      ++element_count;
      offset += 4;
      break;
    case 4:
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT16_4, D3DDECLUSAGE_TEXCOORD, 0);
      ++element_count;
      offset += 8;
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT16_4, D3DDECLUSAGE_TEXCOORD, 1);
      ++element_count;
      offset += 8;
      break;
    }
    switch (weights) {
    case 1:
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT2, D3DDECLUSAGE_BLENDWEIGHT, 0);
      ++element_count;
      offset += 8;
      break;
    case 2:
      if (g_unk009d10c4 > 1) {
        Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                              D3DDECLTYPE_UBYTE4N, D3DDECLUSAGE_BLENDWEIGHT, 0);
        ++element_count;
        offset += 4;
      } else {
        Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                              D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_BLENDWEIGHT,
                              0);
        ++element_count;
        offset += 4;
      }
      break;
    }
    switch (colour2) {
    case 1:
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_BLENDINDICES, 0);
      ++element_count;
      offset += 12;
      break;
    case 2:
      if (g_unk009d10c4 > 1) {
        Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                              D3DDECLTYPE_UBYTE4, D3DDECLUSAGE_BLENDINDICES, 0);
        ++element_count;
        offset += 4;
      } else {
        Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                              D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_BLENDINDICES,
                              0);
        ++element_count;
        offset += 4;
      }
      break;
    }
    if (skinned) {
      if (g_unk009d10c4 > 1) {
        Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                              D3DDECLTYPE_UBYTE4N, D3DDECLUSAGE_TEXCOORD, 6);
        ++element_count;
        offset += 4;
      } else {
        Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                              D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_TEXCOORD, 6);
        ++element_count;
        offset += 4;
      }
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_TEXCOORD, 7);
      ++element_count;
      offset += 4;
    }
    switch (instanced) {
    case 1:
      Unk007a46d0ElementSet(&elements[element_count], 1, offset1,
                            D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_POSITION, 1);
      ++element_count;
      break;
    }
    Unk007a46d0ElementSet(&elements[element_count], 0xff, 0, D3DDECLTYPE_UNUSED,
                          0, 0);
    record->key = descriptor;
    NudxFw_D3DBeginCriticalSection();
    PCDeviceCreateVertexDeclaration(
        elements, (IDirect3DVertexDeclaration9 **)&record->unknown_04);
    NudxFw_D3DEndCriticalSection();
    record->unknown_08 = offset;
  }
  if (stride != NULL) {
    *stride = record->unknown_08;
  }
  return record->unknown_04;
}
