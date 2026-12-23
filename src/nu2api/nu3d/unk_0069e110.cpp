// nu2api/nu3d/unk_0069e110.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"
#include <memory>
#include <string>
#include <vector>
#include <xmemory>

extern "C" void __cdecl _invalid_parameter_noinfo(void);

struct ShaderIterDeref {
  struct View {
    char pad0[8];
    void **end;
  } *container;
  void **ptr;
  void **Deref();
};

struct Unk_0069dc40_s {
  Unk_0069dc40_s *Get();
};

// FUNCTION: LEGOBATMAN 0x0069dc40
Unk_0069dc40_s *Unk_0069dc40_s::Get() { return this; }

// FUNCTION: LEGOBATMAN 0x0069dc50
void **ShaderIterDeref::Deref() {
  if (container == 0) {
    _invalid_parameter_noinfo();
  }
  if (!(ptr < container->end)) {
    _invalid_parameter_noinfo();
  }
  return ptr;
}

struct ShaderIterDiff {
  void *container;
  void **ptr;
  i32 Diff(const ShaderIterDiff &other) const;
};

struct Unk_0069dc80_s {
  u8 unk_00[0x14];
  i32 value; // 0x14
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0069dc80
i32 Unk_0069dc80_s::Get() { return value; }

// std::string's buffer pointer, two out-of-line copies (StdString below).
struct Unk_0069dc90_s {
  u32 proxy;
  union {
    char buf[16];
    char *ptr;
  } u;
  u32 size;
  u32 cap; // 0x18
  char *Myptr();
};

// FUNCTION: LEGOBATMAN 0x0069dc90
char *Unk_0069dc90_s::Myptr() { return cap >= 16 ? u.ptr : u.buf; }

struct Unk_0069dca0_s {
  Unk_0069dca0_s *Get(i32 a);
};

// FUNCTION: LEGOBATMAN 0x0069dca0
Unk_0069dca0_s *Unk_0069dca0_s::Get(i32 a) { return this; }

// std::allocator::deallocate, out of line.
struct Unk_0069dcb0_s {
  void Deallocate(void *p, u32 n);
};

// FUNCTION: LEGOBATMAN 0x0069dcb0
void Unk_0069dcb0_s::Deallocate(void *p, u32 n) { operator delete(p); }

struct Unk_0069dcc0_s {
  Unk_0069dcc0_s *Get(i32 a);
};

// FUNCTION: LEGOBATMAN 0x0069dcc0
Unk_0069dcc0_s *Unk_0069dcc0_s::Get(i32 a) { return this; }

struct Unk_0069dcd0_s {
  void Deallocate(void *p, u32 n);
};

// FUNCTION: LEGOBATMAN 0x0069dcd0
void Unk_0069dcd0_s::Deallocate(void *p, u32 n) { operator delete(p); }

// FUNCTION: LEGOBATMAN 0x0069dd20
i32 Unk_0069dd20(void) { return 0x3fffffff; }

// FUNCTION: LEGOBATMAN 0x0069dd30
i32 ShaderIterDiff::Diff(const ShaderIterDiff &other) const {
  if (container == 0 || container != other.container) {
    _invalid_parameter_noinfo();
  }
  return ptr - other.ptr;
}

struct ShaderIterEq {
  void *container;
  void **ptr;
  bool Equal(const ShaderIterEq &other) const;
};

// FUNCTION: LEGOBATMAN 0x0069dd60
bool ShaderIterEq::Equal(const ShaderIterEq &other) const {
  if (container == 0 || container != other.container) {
    _invalid_parameter_noinfo();
  }
  return ptr == other.ptr;
}

struct Unk_0069dd90_s {
  Unk_0069dd90_s *Get(i32 a);
};

// FUNCTION: LEGOBATMAN 0x0069dd90
Unk_0069dd90_s *Unk_0069dd90_s::Get(i32 a) { return this; }

struct ShaderIterAdd {
  struct View {
    char pad0[4];
    void **begin;
    void **end;
  } *container;
  void **ptr;
  ShaderIterAdd &Add(i32 n);
};

struct Unk_0069dda0_s {
  Unk_0069dda0_s *Get();
};

// FUNCTION: LEGOBATMAN 0x0069dda0
Unk_0069dda0_s *Unk_0069dda0_s::Get() { return this; }

// FUNCTION: LEGOBATMAN 0x0069ddb0
i32 Unk_0069ddb0(void) { return -1; }

// FUNCTION: LEGOBATMAN 0x0069ddc0
ShaderIterAdd &ShaderIterAdd::Add(i32 n) {
  if (container == 0) {
    _invalid_parameter_noinfo();
  }
  void **p = ptr + n;
  if (p > container->end || p < container->begin) {
    _invalid_parameter_noinfo();
  }
  ptr += n;
  return *this;
}

struct ShaderParserInclude;

// FUNCTION: LEGOBATMAN 0x0069de00
template bool
std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_Inside(
    const char *);

// FUNCTION: LEGOBATMAN 0x0069de60
template ShaderParserInclude **
std::_Allocate<ShaderParserInclude *>(unsigned int, ShaderParserInclude **);

// FUNCTION: LEGOBATMAN 0x0069dec0
template char *std::_Allocate<char>(unsigned int, char *);

// FUNCTION: LEGOBATMAN 0x0069df40
template std::_Scalar_ptr_iterator_tag std::_Ptr_cat<char *, char *>(char *&,
                                                                     char *&);

// FUNCTION: LEGOBATMAN 0x0069df80
i32 Unk_0069df80(i32 a) { return a; }

// FUNCTION: LEGOBATMAN 0x0069df90
template std::_Scalar_ptr_iterator_tag
std::_Ptr_cat<ShaderParserInclude **, ShaderParserInclude **>(
    ShaderParserInclude **&, ShaderParserInclude **&);

// FUNCTION: LEGOBATMAN 0x0069dfa0
template ShaderParserInclude **
stdext::unchecked_copy<ShaderParserInclude **, ShaderParserInclude **>(
    ShaderParserInclude **, ShaderParserInclude **, ShaderParserInclude **);

// FUNCTION: LEGOBATMAN 0x0069e010
void Unk_0069e010(void) {}

// FUNCTION: LEGOBATMAN 0x0069e040
template std::_Undefined_move_tag
std::_Move_cat<ShaderParserInclude **>(ShaderParserInclude **const &);

typedef struct Unk_0069e050_s {
  i32 value; // 0x0
} Unk_0069e050_t;

// FUNCTION: LEGOBATMAN 0x0069e050
i32 Unk_0069e050(Unk_0069e050_t *p) { return p->value; }

// FUNCTION: LEGOBATMAN 0x0069e060
template ShaderParserInclude **stdext::_Unchecked_move_backward<
    ShaderParserInclude **, ShaderParserInclude **>(ShaderParserInclude **,
                                                    ShaderParserInclude **,
                                                    ShaderParserInclude **);

// FUNCTION: LEGOBATMAN 0x0069e090
i32 Unk_0069e090(i32 a) { return a; }

// FUNCTION: LEGOBATMAN 0x0069e0d0
template ShaderParserInclude **
stdext::_Unchecked_uninitialized_move<ShaderParserInclude **,
                                      ShaderParserInclude **,
                                      std::allocator<ShaderParserInclude *>>(
    ShaderParserInclude **, ShaderParserInclude **, ShaderParserInclude **,
    std::allocator<ShaderParserInclude *> &);

// FUNCTION: LEGOBATMAN 0x0069e100
void Unk_0069e100(void) {}

// FUNCTION: LEGOBATMAN 0x0069e110
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0069e110(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

i32 ShaderConditionPrecedence(const char *token);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOBATMAN 0x0069e370
extern "C" bool ShaderConditionHigherPrecedence(const char *left,
                                                const char *right) {
  return ShaderConditionPrecedence(left) > ShaderConditionPrecedence(right);
}

// MSVC8 std::string layout (SSO buffer of 16).
struct StdString {
  u32 proxy;
  union {
    char buf[16];
    char *ptr;
  } u;
  u32 size;
  u32 cap;

  ~StdString();
  StdString(const char *s);
  StdString &assign(const char *s, u32 n);
  StdString &FUN_006a0190(const StdString &s, u32 off, u32 n);
  void FUN_0069f110(u32 n, u32 keep);

  // Inlined xstring helpers of FUN_0069f110.
  char *Myptr() { return cap >= 16 ? u.ptr : u.buf; }
  static void Assign(char &left, const char &right) { left = right; }
  void Eos(u32 n) { Assign(Myptr()[size = n], char()); }
  StdString &assign(const char *s) { return assign(s, strlen(s)); }
  char *FUN_0069dbf0();
  void Tidy(bool built, u32 newsize = 0) {
    if (built && cap >= 16) {
      operator delete(u.ptr);
    }
    cap = 15;
    Eos(newsize);
  }
};

void operator delete(void *p);

struct ShaderIterIncB {
  struct View {
    char pad0[8];
    void **end;
  } *container;
  void **ptr;
  ShaderIterIncB &Inc();
};

extern "C" void __cdecl _invalid_parameter_noinfo(void);

// FUNCTION: LEGOBATMAN 0x0069e430
ShaderIterIncB &ShaderIterIncB::Inc() {
  if (container == 0) {
    _invalid_parameter_noinfo();
  }
  if (!(ptr < container->end)) {
    _invalid_parameter_noinfo();
  }
  ++ptr;
  return *this;
}

struct ShaderIterDerefB {
  struct View {
    char pad0[8];
    void **end;
  } *container;
  void **ptr;
  void **Deref();
};

// FUNCTION: LEGOBATMAN 0x0069e3e0
void **ShaderIterDerefB::Deref() {
  if (container == 0) {
    _invalid_parameter_noinfo();
  }
  if (!(ptr < container->end)) {
    _invalid_parameter_noinfo();
  }
  return ptr;
}

struct Unk_0069e410_s {
  Unk_0069e410_s *Get(i32 a);
};

// FUNCTION: LEGOBATMAN 0x0069e410
Unk_0069e410_s *Unk_0069e410_s::Get(i32 a) { return this; }

struct Unk_0069e420_s {
  Unk_0069e420_s *Get(i32 a);
};

// FUNCTION: LEGOBATMAN 0x0069e420
Unk_0069e420_s *Unk_0069e420_s::Get(i32 a) { return this; }

struct ShaderIterDiffB {
  void *container;
  void **ptr;
  i32 Diff(const ShaderIterDiffB &other) const;
};

// FUNCTION: LEGOBATMAN 0x0069e480
i32 Unk_0069e480(void) { return 0x3fffffff; }

// FUNCTION: LEGOBATMAN 0x0069e4b0
i32 ShaderIterDiffB::Diff(const ShaderIterDiffB &other) const {
  if (container == 0 || container != other.container) {
    _invalid_parameter_noinfo();
  }
  return ptr - other.ptr;
}

// FUNCTION: LEGOBATMAN 0x0069e4e0
template std::_Vector_const_iterator<ShaderParserInclude *,
                                     std::allocator<ShaderParserInclude *>>::
    _Vector_const_iterator(ShaderParserInclude **,
                           const std::_Container_base *);

struct ShaderIterNe {
  void *container;
  void **ptr;
  bool NotEqual(const ShaderIterNe &other) const;
};

// FUNCTION: LEGOBATMAN 0x0069e520
bool ShaderIterNe::NotEqual(const ShaderIterNe &other) const {
  if (container == 0 || container != other.container) {
    _invalid_parameter_noinfo();
  }
  return ptr != other.ptr;
}

struct ShaderIterPostInc {
  struct View {
    char pad0[8];
    void **end;
  } *container;
  void **ptr;
  ShaderIterPostInc PostInc(int);
};

struct ShaderParseNode {
  u32 w0, w1, w2, w3, w4;
};
struct ShaderParsePool {
  char pad0[4];
  u32 cur;
};
struct ShaderParseStack {
  char pad0[0x114];
  ShaderParseNode *first;
  u32 *link;
  ShaderParsePool *pool;
  char pad1[0x134 - 0x120];
  ShaderParseNode *stack[1];
  char pad2[0x2c4 - 0x138];
  i32 depth;
  ShaderParseNode *stack2[1];
  char pad3[0x458 - 0x2cc];
  i32 depth2;
  void FlushText();
  void PushNode(u32 arg);
  void PushNode2(u32 arg);
};

// FUNCTION: LEGOBATMAN 0x0069e550
i32 Unk_0069e550(void) { return -2; }

// FUNCTION: LEGOBATMAN 0x0069e620
void Unk_0069e620(void) {}

typedef struct Unk_0069e630_s {
  i32 value; // 0x0
} Unk_0069e630_t;

// FUNCTION: LEGOBATMAN 0x0069e630
i32 Unk_0069e630(Unk_0069e630_t *p) { return p->value; }

// The element types of these further std::vector instantiations are unknown.
struct Unk_0069e640Elem;

// FUNCTION: LEGOBATMAN 0x0069e640
template Unk_0069e640Elem **
stdext::_Unchecked_move_backward<Unk_0069e640Elem **, Unk_0069e640Elem **>(
    Unk_0069e640Elem **, Unk_0069e640Elem **, Unk_0069e640Elem **);

// FUNCTION: LEGOBATMAN 0x0069e6a0
// The four _Umove bodies are byte-identical; each is instantiated under another
// of the STL's names for it so that match.py can tell the symbols apart.
template Unk_0069e640Elem **
std::_Uninitialized_copy<Unk_0069e640Elem **, Unk_0069e640Elem **,
                         std::allocator<Unk_0069e640Elem *>>(
    Unk_0069e640Elem **, Unk_0069e640Elem **, Unk_0069e640Elem **,
    std::allocator<Unk_0069e640Elem *> &);

// FUNCTION: LEGOBATMAN 0x0069e920
void ShaderParseStack::PushNode(u32 arg) {
  FlushText();
  link = (u32 *)((char *)stack[depth - 1] + 0xc);
  ShaderParsePool *p = pool;
  u32 a = (p->cur + 3) & ~3u;
  p->cur = a + 0x14;
  ShaderParseNode *n;
  if (a) {
    n = (ShaderParseNode *)a;
    n->w0 = 0;
    n->w1 = 0;
    n->w2 = 0;
    n->w3 = 0;
    n->w4 = arg;
  } else {
    n = 0;
  }
  if (link == 0) {
    first = n;
    link = (u32 *)((char *)n + 4);
  } else {
    *link = (u32)n;
    link = (u32 *)((char *)n + 4);
  }
  stack[depth] = n;
  depth += 1;
  link = (u32 *)((char *)n + 8);
}

// FUNCTION: LEGOBATMAN 0x0069e860
void ShaderParseStack::PushNode2(u32 arg) {
  FlushText();
  ShaderParsePool *p = pool;
  u32 a = (p->cur + 3) & ~3u;
  p->cur = a + 0x14;
  ShaderParseNode *n;
  if (a) {
    n = (ShaderParseNode *)a;
    n->w0 = 0;
    n->w1 = 0;
    n->w2 = 0;
    n->w3 = 0;
    n->w4 = arg;
  } else {
    n = 0;
  }
  if (link == 0) {
    first = n;
    link = (u32 *)((char *)n + 4);
  } else {
    *link = (u32)n;
    link = (u32 *)((char *)n + 4);
  }
  stack[depth] = n;
  depth += 1;
  stack2[depth2] = n;
  depth2 += 1;
  link = (u32 *)((char *)n + 8);
}

struct VirtualStackAllocator;
char *ShaderCloneArenaString(const char *source, VirtualStackAllocator *arena);
struct ShaderParseStr {
  u32 w0, w1;
  char *a;
  char *b;
};
struct ShaderParseStrOwner {
  char pad0[0x114];
  ShaderParseStr *first;
  u32 *link;
  ShaderParsePool *pool;
  void FlushText();
  void PushStr(const char *s1, const char *s2);
};

// FUNCTION: LEGOBATMAN 0x0069e740
void ShaderParseStrOwner::PushStr(const char *s1, const char *s2) {
  FlushText();
  char *a = ShaderCloneArenaString(s1, (VirtualStackAllocator *)pool);
  char *b;
  if (s2) {
    b = ShaderCloneArenaString(s2, (VirtualStackAllocator *)pool);
  } else {
    b = 0;
  }
  ShaderParsePool *p = pool;
  u32 x = (p->cur + 3) & ~3u;
  p->cur = x + 0x10;
  ShaderParseStr *n;
  if (x) {
    n = (ShaderParseStr *)x;
    n->w0 = 1;
    n->w1 = 0;
    n->a = a;
    n->b = b;
  } else {
    n = 0;
  }
  if (link == 0) {
    first = n;
    link = (u32 *)((char *)n + 4);
  } else {
    *link = (u32)n;
    link = (u32 *)((char *)n + 4);
  }
}

struct ShaderParseBig {
  u32 w0, w1, w2, w3, w4;
  char *s1;
  u32 w6;
  char *s2;
  u32 w8, w9;
};
struct ShaderParseBigOwner {
  char pad0[0x114];
  ShaderParseBig *first;
  u32 *link;
  ShaderParsePool *pool;
  void FlushText();
  void PushBig(u32 a1, u32 a2, const char *s1, u32 a4, u32 a5, const char *s2,
               u32 a7, u32 a8);
};

// STUB: LEGOBATMAN 0x0069eb40
void ShaderParseBigOwner::PushBig(u32 a1, u32 a2, const char *s1, u32 a4,
                                  u32 a5, const char *s2, u32 a7, u32 a8) {
  FlushText();
  char *a;
  a = ShaderCloneArenaString(s1, (VirtualStackAllocator *)pool);
  char *b;
  if (s2) {
    b = ShaderCloneArenaString(s2, (VirtualStackAllocator *)pool);
  } else {
    b = 0;
  }
  ShaderParsePool *p = pool;
  u32 x = (p->cur + 3) & ~3u;
  p->cur = x + 0x28;
  ShaderParseBig *n;
  if (x) {
    n = (ShaderParseBig *)x;
    n->w2 = a1;
    n->w3 = a2;
    n->w4 = (u32)s1;
    n->w6 = a5;
    n->s2 = b;
    n->w0 = 3;
    n->w1 = 0;
    n->s1 = a;
    n->w8 = a7;
    n->w9 = a8;
  } else {
    n = 0;
  }
  if (link == 0) {
    first = n;
    link = (u32 *)((char *)n + 4);
  } else {
    *link = (u32)n;
    link = (u32 *)((char *)n + 4);
  }
}

// FUNCTION: LEGOBATMAN 0x0069ef60
ShaderIterPostInc ShaderIterPostInc::PostInc(int) {
  ShaderIterPostInc tmp = *this;
  if (container == 0) {
    _invalid_parameter_noinfo();
  }
  if (!(ptr < container->end)) {
    _invalid_parameter_noinfo();
  }
  ++ptr;
  return tmp;
}

// FUNCTION: LEGOBATMAN 0x0069efa0
template void
std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_Tidy(
    bool, unsigned int);

// FUNCTION: LEGOBATMAN 0x0069eff0
template std::_Vector_iterator<ShaderParserInclude *,
                               std::allocator<ShaderParserInclude *>>::
    _Vector_iterator(ShaderParserInclude **, const std::_Container_base *);

struct ShaderIterAdd2 {
  struct View {
    char pad0[4];
    void **begin;
    void **end;
  } *container;
  void **ptr;
  ShaderIterAdd2 &Add(i32 n);
};

// FUNCTION: LEGOBATMAN 0x0069e560
ShaderIterAdd2 &ShaderIterAdd2::Add(i32 n) {
  if (container == 0) {
    _invalid_parameter_noinfo();
  }
  void **p = ptr + n;
  if (p > container->end || p < container->begin) {
    _invalid_parameter_noinfo();
  }
  ptr += n;
  return *this;
}

extern "C" int __cdecl memmove_s(void *, unsigned int, const void *,
                                 unsigned int);
extern void Unk0076a091_Xran();

struct Unk0069f030String {
  char pad0[4];
  union {
    char buf[16];
    char *ptr;
  } u;
  u32 size;
  u32 res;
  char *Myptr() { return res >= 16 ? u.ptr : u.buf; }
  Unk0069f030String &erase(u32 pos, u32 n);
};

// FUNCTION: LEGOBATMAN 0x0069f030
Unk0069f030String &Unk0069f030String::erase(u32 pos, u32 n) {
  if (size < pos) {
    Unk0076a091_Xran();
  }
  u32 rem = size - pos;
  if (rem < n) {
    n = rem;
  }
  if (n > 0) {
    memmove_s(Myptr() + pos, res - pos, Myptr() + pos + n, rem - n);
    u32 newsize = size - n;
    size = newsize;
    Myptr()[newsize] = 0;
  }
  return *this;
}

// FUNCTION: LEGOBATMAN 0x0069f0c0
void __stdcall Unk_0069f0c0(i32 a, i32 b) {}

typedef std::vector<ShaderParserInclude *>::iterator ShaderIncludeIt;

// FUNCTION: LEGOBATMAN 0x0069f0d0
template ShaderIncludeIt
std::_Vector_iterator<ShaderParserInclude *,
                      std::allocator<ShaderParserInclude *>>::operator+(int)
    const;

// FUNCTION: LEGOBATMAN 0x0069f110
void StdString::FUN_0069f110(u32 n, u32 keep) {
  u32 newres = n | 15;
  if (newres > 0xfffffffe) {
    newres = n;
  } else if (newres / 3 < cap / 2 && cap <= 0xfffffffe - cap / 2) {
    newres = cap / 2 + cap;
  }
  char *p = 0;
  try {
    p = std::_Allocate<char>(newres + 1, 0);
  } catch (...) {
    newres = n;
    try {
      p = std::_Allocate<char>(newres + 1, 0);
    } catch (...) {
      Tidy(true);
      throw;
    }
  }
  if (keep > 0) {
    memcpy_s(p, newres + 1, Myptr(), keep);
  }
  Tidy(true);
  u.ptr = p;
  cap = newres;
  Eos(keep);
}

struct Unk_0069f260Elem;

// FUNCTION: LEGOBATMAN 0x0069f260
template Unk_0069f260Elem **
stdext::unchecked_copy<Unk_0069f260Elem **, Unk_0069f260Elem **>(
    Unk_0069f260Elem **, Unk_0069f260Elem **, Unk_0069f260Elem **);

// FUNCTION: LEGOBATMAN 0x0069f2a0
void FUN_0069f2a0(u32 *first, u32 *last, const u32 *value) {
  while (first != last) {
    *first = *value;
    ++first;
  }
}

extern "C" int __cdecl memmove_s(void *, unsigned int, const void *,
                                 unsigned int);

// FUNCTION: LEGOBATMAN 0x0069f2c0
int *CopyBackwardInts(int *first, int *last, int *dest_end) {
  int count = last - first;
  int *dest = dest_end - count;
  if (count > 0) {
    memmove_s(dest, count * 4, first, count * 4);
  }
  return dest;
}

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOBATMAN 0x0069fe30
StdString::~StdString() {
  if (cap >= 16) {
    operator delete(u.ptr);
  }
  cap = 15;
  size = 0;
  u.buf[0] = 0;
}

struct ShaderVecIter {
  void *container;
  void *ptr;
};

struct ShaderVecBegin {
  char pad0[4];
  void *first;
  void *last;
  ShaderVecIter Begin();
};

// FUNCTION: LEGOBATMAN 0x0069fe60
ShaderVecIter ShaderVecBegin::Begin() {
  ShaderVecIter it;
  void *p = first;
  it.container = 0;
  if (p > last) {
    _invalid_parameter_noinfo();
  }
  it.container = this;
  it.ptr = p;
  return it;
}

struct ShaderVecEnd {
  char pad0[4];
  void *first;
  void *last;
  ShaderVecIter End();
};

// FUNCTION: LEGOBATMAN 0x0069fe90
ShaderVecIter ShaderVecEnd::End() {
  ShaderVecIter it;
  void *p = last;
  it.container = 0;
  if (first > p) {
    _invalid_parameter_noinfo();
  }
  it.container = this;
  it.ptr = p;
  return it;
}

struct ShaderVecFree {
  int pad0;
  void *first;
  void *last;
  void *end;
  void Clear();
};

struct ShaderVecErase {
  char pad0[8];
  int *end;
  ShaderVecIter erase(ShaderVecIter first, ShaderVecIter last);
};

// FUNCTION: LEGOBATMAN 0x0069fec0
ShaderVecIter ShaderVecErase::erase(ShaderVecIter first, ShaderVecIter last) {
  if (first.container == 0 || first.container != last.container) {
    _invalid_parameter_noinfo();
  }
  int *f = (int *)first.ptr;
  int *l = (int *)last.ptr;
  if (f != l) {
    int count = end - l;
    int *e = f + count;
    if (count > 0) {
      memmove_s(f, count * 4, l, count * 4);
    }
    end = e;
  }
  ShaderVecIter it;
  it.container = first.container;
  it.ptr = f;
  return it;
}

// FUNCTION: LEGOBATMAN 0x0069ff20
void ShaderVecFree::Clear() {
  if (first) {
    operator delete(first);
  }
  first = 0;
  last = 0;
  end = 0;
}

// FUNCTION: LEGOBATMAN 0x0069ff50
template bool
std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_Grow(
    unsigned int, bool);

struct ExcBase070 {
  char pad4[8];
  ExcBase070();
  ExcBase070(const ExcBase070 &);
  virtual ~ExcBase070();
};

// The std::string member of std::logic_error.
struct Str070 {
  u32 proxy;
  union {
    char buf[0x10];
    char *ptr;
  } u;
  i32 size;
  u32 cap;
  ~Str070() {
    if (cap >= 16) {
      operator delete(u.ptr);
    }
    cap = 15;
    size = 0;
    u.buf[0] = 0;
  }
};

struct LogicError070 : ExcBase070 {
  Str070 msg;
  ~LogicError070();
};

// FUNCTION: LEGOBATMAN 0x006a0040
template ShaderParserInclude **
stdext::checked_uninitialized_copy<ShaderParserInclude **,
                                   ShaderParserInclude **,
                                   std::allocator<ShaderParserInclude *>>(
    ShaderParserInclude **, ShaderParserInclude **, ShaderParserInclude **,
    std::allocator<ShaderParserInclude *> &);

// FUNCTION: LEGOBATMAN 0x006a0070
LogicError070::~LogicError070() {}

struct Unk_006a00b0_s {
  u32 proxy;
  union {
    char buf[16];
    char *ptr;
  } u;
  u32 size;
  u32 cap; // 0x18
  char *Myptr();
};

// FUNCTION: LEGOBATMAN 0x006a00b0
char *Unk_006a00b0_s::Myptr() { return cap >= 16 ? u.ptr : u.buf; }

// FUNCTION: LEGOBATMAN 0x006a00c0
extern "C" const char *__fastcall logic_error_what(void *this_,
                                                   int /*unused*/) {
  struct LogicError {
    char pad0[0x10];    // offset 0x0 to 0xf
    char storage[0x10]; // offset 0x10 to 0x1f
    char pad1[0x4];     // offset 0x20 to 0x23
    u32 capacity;       // offset 0x24
  };
  LogicError *self = (LogicError *)this_;
  if (self->capacity >= 0x10u) {
    return *(const char *const *)&self->storage[0];
  }
  return self->storage;
}

// SYNTHETIC: LEGOBATMAN 0x006a00d0 LogicErrorLike::`scalar deleting destructor'

struct VirtualStackAllocator { // size 0x10
  int pad0;
  int cursor; // 0x4
  int pad8[2];

  VirtualStackAllocator(void *start, u32 length);
  ~VirtualStackAllocator();
};

struct ShaderCompilerBufferAllocator { // size 0x10
  char *data;                          // 0x0
  i32 length;                          // 0x4
  i32 capacity;                        // 0x8
  u8 owns_memory;                      // 0xc

  ~ShaderCompilerBufferAllocator();
  ShaderCompilerBufferAllocator(i32 size, bool owns);
  ShaderCompilerBufferAllocator(VirtualStackAllocator &memory, i32 size);
  void Resize(i32 size);
  void AppendBytes(const char *source, i32 count);
};
extern "C" void ShaderLexicalClassesInit(void);

void operator delete[](void *p) throw();

struct ShaderParserInclude {
  char *name;                         // 0x0
  ShaderCompilerBufferAllocator text; // 0x4

  ShaderParserInclude(char *owned_name, i32 size)
      : name(owned_name), text(size, true) {}
  ~ShaderParserInclude();
  ShaderParserInclude *Destroy(u32 flags);
};

struct ShaderLexicalSlice {
  const char *begin; // 0x0
  i32 length;        // 0x4

  ShaderLexicalSlice(const char *b, i32 n) : begin(b), length(n) {}
  bool Equals(const char *text);
  bool StartsWith(const char *text);
  i32 AsInteger(i32 skipped_prefix);
  char *HeapCopy();
  char *ArenaCopy(VirtualStackAllocator *arena);
};

struct ShaderLexicalReader {
  bool Next(ShaderCompilerBufferAllocator *input, i32 *cursor,
            ShaderLexicalSlice *slice);
  i32 IsSpecialToken(const char *token);
};

// FUNCTION: LEGOBATMAN 0x0069e130
ShaderParserInclude::~ShaderParserInclude() {
  if (name != 0) {
    delete[] name;
    name = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0069e3a0
ShaderParserInclude *ShaderParserInclude::Destroy(u32 flags) {
  this->~ShaderParserInclude();
  if (flags & 1) {
    operator delete(this);
  }
  return this;
}

#include <string.h>

// std::vector<ShaderParserInclude *> helpers (MSVC8 <vector>); the vector
// object is only `this`, unused.
struct ShaderParserIncludeVector {
  ShaderParserInclude **Ufill(ShaderParserInclude **first, u32 count,
                              ShaderParserInclude *const *value);
  ShaderParserInclude **Ucopy(ShaderParserInclude *const *first,
                              ShaderParserInclude *const *last,
                              ShaderParserInclude **dest);
};

struct ShaderParserNode {
  int pad0;
  ShaderParserNode *next;
};
struct VirtualStackAllocator;
class ShaderCompilerParser { // size 0x45c
public:
  char include_directories[0x100];             // 0x000
  std::vector<ShaderParserInclude *> includes; // 0x100
  u8 lexical_state[0x114 - 0x110];             // 0x110
  ShaderParserNode *head;                      // 0x114
  ShaderParserNode **tail;                     // 0x118
  VirtualStackAllocator *arena;                // 0x11c
  u8 emit_text;                                // 0x120
  u8 pad121[3];
  ShaderCompilerBufferAllocator alloc124;          // 0x124
  ShaderParserNode *branches[(0x2c4 - 0x134) / 4]; // 0x134
  i32 branch_count;
  ShaderParserNode *scopes[(0x458 - 0x2c8) / 4]; // 0x2c8
  i32 scope_count;

  ShaderCompilerParser();
  ~ShaderCompilerParser();
  void ClearIncludes();
  void FlushText();
  void BeginElse();
  void AddFlagNode(u8 flag);
  void AddValueNode(int value);
  void AddTextNode(const char *text);
  void AddCmdNode(int a, int b, const char *text);
  void EndIf();
  bool NextIncludeDirectory(const char *paths, i32 *cursor, char *directory);
  ShaderCompilerBufferAllocator *LoadInclude(const char *name);
  void ProcessDirective(ShaderCompilerBufferAllocator *input, i32 *cursor);
  void ParseDeclaration(ShaderCompilerBufferAllocator *input, i32 *cursor);
  u32 ParseExpression(ShaderCompilerBufferAllocator *input, i32 *cursor);
  bool ReadLine(const ShaderCompilerBufferAllocator *text, i32 *position,
                ShaderCompilerBufferAllocator *line);
  void AppendTextLine(const ShaderCompilerBufferAllocator &line) {
    alloc124.AppendBytes(line.data, line.length);
  }
  void LoadSourceLines(ShaderCompilerBufferAllocator *input, i32 offset);
  ShaderParserNode *Parse(ShaderCompilerBufferAllocator *input, i32 offset,
                          u8 emit, VirtualStackAllocator *memory);
};

// FUNCTION: LEGOBATMAN 0x0069e900
void ShaderCompilerParser::BeginElse() {
  FlushText();
  *(char **)((char *)this + 0x118) =
      ((char **)((char *)this + 0x130))[*(i32 *)((char *)this + 0x2c4)] + 0xc;
}

// FUNCTION: LEGOBATMAN 0x0069e9c0
void ShaderCompilerParser::EndIf() {
  FlushText();
  while (branches[branch_count - 1] != scopes[scope_count - 1]) {
    --branch_count;
  }
  --branch_count;
  tail = &branches[branch_count]->next;
  --scope_count;
}

struct ShaderParserTextNode {
  int type;
  ShaderParserNode *next;
  u8 flag;
};

// FUNCTION: LEGOBATMAN 0x0069ea40
void ShaderCompilerParser::AddFlagNode(u8 flag) {
  FlushText();
  VirtualStackAllocator *a = arena;
  int p = (a->cursor + 3) & ~3;
  a->cursor = p + 0xc;
  ShaderParserTextNode *n;
  if (p != 0) {
    n = (ShaderParserTextNode *)p;
    n->type = 5;
    n->next = NULL;
    n->flag = flag;
  } else {
    n = NULL;
  }
  if (tail == NULL) {
    head = (ShaderParserNode *)n;
  } else {
    *tail = (ShaderParserNode *)n;
  }
  tail = &((ShaderParserNode *)n)->next;
}

struct ShaderParserValueNode {
  int type;
  ShaderParserNode *next;
  int value;
};

// FUNCTION: LEGOBATMAN 0x0069ec10
void ShaderCompilerParser::AddValueNode(int value) {
  FlushText();
  VirtualStackAllocator *a = arena;
  int p = (a->cursor + 3) & ~3;
  a->cursor = p + 0xc;
  ShaderParserValueNode *n;
  if (p != 0) {
    n = (ShaderParserValueNode *)p;
    n->type = 6;
    n->next = NULL;
    n->value = value;
  } else {
    n = NULL;
  }
  if (tail == NULL) {
    head = (ShaderParserNode *)n;
  } else {
    *tail = (ShaderParserNode *)n;
  }
  tail = &((ShaderParserNode *)n)->next;
}

struct CharClassBits {
  u8 b0 : 1;
  u8 b1 : 1;
  u8 rest : 6;
};
extern CharClassBits g_charClassTable[];

struct ShaderConditionNode { // size 0xc
  ShaderConditionNode *left;
  ShaderConditionNode *right;
  char *token;

  ShaderConditionNode(char *token, ShaderConditionNode *left,
                      ShaderConditionNode *right)
      : left(left), right(right), token(token) {}
  ShaderConditionNode *AppendOperand(ShaderConditionNode *operand) {
    if (left != NULL) {
      if (right != NULL) {
        return NULL;
      }
      right = operand;
      return operand;
    }
    left = operand;
    return operand;
  }
};

inline i32 ShaderLexicalReader::IsSpecialToken(const char *token) {
  return (g_charClassTable[(u8)token[0]].rest & 1) != 0 ||
         strcmp(token, "defined") == 0;
}

// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOBATMAN 0x0069ec80
u32 ShaderCompilerParser::ParseExpression(ShaderCompilerBufferAllocator *input,
                                          i32 *cursor) {
  ShaderConditionNode *stack[100];
  i32 count = 0;
  ShaderConditionNode *current = NULL;
  ShaderLexicalSlice slice(NULL, 0);
  while (((ShaderLexicalReader *)lexical_state)->Next(input, cursor, &slice)) {
    char *token = slice.ArenaCopy(arena);
    void *memory = (void *)((arena->cursor + 3) & ~3);
    arena->cursor = (int)memory + sizeof(ShaderConditionNode);
    ShaderConditionNode *node =
        new (memory) ShaderConditionNode(token, NULL, NULL);
    if (current == NULL) {
      current = node;
    } else if (strcmp(token, "(") == 0) {
      stack[count++] = current;
      current = current->AppendOperand(node);
    } else if (strcmp(token, ")") == 0) {
      do {
        if (strcmp(current->token, "(") == 0) {
          break;
        }
        if (count == 0) {
          current = NULL;
          break;
        }
        current = stack[--count];
      } while (current != NULL);
      current->token[0] = '\x80';
    } else if (((ShaderLexicalReader *)lexical_state)->IsSpecialToken(token)) {
      if (strcmp(current->token, "(") == 0) {
        stack[count++] = current;
      } else if (((ShaderLexicalReader *)lexical_state)
                     ->IsSpecialToken(current->token) &&
                 ShaderConditionPrecedence(token) >
                     ShaderConditionPrecedence(current->token)) {
        stack[count++] = current;
        current = current->AppendOperand(node);
      } else {
        bool attached = false;
        while (count != 0) {
          ShaderConditionNode *parent = stack[count - 1];
          if (strcmp(parent->token, "(") == 0) {
            node->left = current;
            parent->left = node;
            current = node;
            attached = true;
            break;
          }
          if (ShaderConditionPrecedence(token) >
              ShaderConditionPrecedence(parent->token)) {
            node->left = current;
            parent->right = node;
            current = node;
            attached = true;
            break;
          }
          current = stack[--count];
        }
        if (!attached) {
          node->left = current;
          current = node;
        }
      }
    } else if (strcmp(current->token, "(") == 0 ||
               ((ShaderLexicalReader *)lexical_state)
                   ->IsSpecialToken(current->token)) {
      stack[count++] = current;
      current = current->AppendOperand(node);
    }
  }
  return (u32)stack[0];
}

char *ShaderCloneArenaString(const char *source, VirtualStackAllocator *arena);

struct ShaderParserStrNode {
  int type;
  ShaderParserNode *next;
  char *text;
};

// FUNCTION: LEGOBATMAN 0x0069e7e0
void ShaderCompilerParser::AddTextNode(const char *text) {
  FlushText();
  char *s = ShaderCloneArenaString(text, arena);
  VirtualStackAllocator *a = arena;
  int p = (a->cursor + 3) & ~3;
  a->cursor = p + 0xc;
  ShaderParserStrNode *n;
  if (p != 0) {
    n = (ShaderParserStrNode *)p;
    n->type = 2;
    n->next = NULL;
    n->text = s;
  } else {
    n = NULL;
  }
  if (tail == NULL) {
    head = (ShaderParserNode *)n;
  } else {
    *tail = (ShaderParserNode *)n;
  }
  tail = &((ShaderParserNode *)n)->next;
}

struct ShaderParserCmdNode {
  int type;
  ShaderParserNode *next;
  int a;
  int b;
  char *text;
};

// FUNCTION: LEGOBATMAN 0x0069eab0
void ShaderCompilerParser::AddCmdNode(int a, int b, const char *text) {
  FlushText();
  char *s = ShaderCloneArenaString(text, arena);
  VirtualStackAllocator *v = arena;
  int p = (v->cursor + 3) & ~3;
  v->cursor = p + 0x14;
  ShaderParserCmdNode *n;
  if (p != 0) {
    n = (ShaderParserCmdNode *)p;
    n->type = 4;
    n->next = NULL;
    n->a = a;
    n->b = b;
    n->text = s;
  } else {
    n = NULL;
  }
  if (tail == NULL) {
    head = (ShaderParserNode *)n;
  } else {
    *tail = (ShaderParserNode *)n;
  }
  tail = &((ShaderParserNode *)n)->next;
}

namespace Tokenizer {
struct Token;
}
struct GraphBuilder {
  static i32 convertToSemantic(Tokenizer::Token const &token);
};
extern "C" u32 ShaderDeclarationFlags(u8 shared, u8 vertex, u8 pixel);

static inline bool ShaderFlagsUniform(u32 flags) { return (flags & 0x20) != 0; }

// FUNCTION: LEGOBATMAN 0x0069f320
template Unk_0069f260Elem **
std::_Uninitialized_move<Unk_0069f260Elem **, Unk_0069f260Elem **,
                         std::allocator<Unk_0069f260Elem *>>(
    Unk_0069f260Elem **, Unk_0069f260Elem **, Unk_0069f260Elem **,
    std::allocator<Unk_0069f260Elem *> &);

// from saga-pc nu2api/shader_parser.cpp
// FUNCTION: LEGOBATMAN 0x0069f350
void ShaderCompilerParser::ParseDeclaration(
    ShaderCompilerBufferAllocator *input, i32 *cursor) {
  char temporary[200];
  VirtualStackAllocator memory(temporary, sizeof(temporary));
  i32 count = -1;
  i32 vertex = -1;
  i32 depth = 0;
  char *name = NULL;
  char *custom = NULL;
  i32 pixel = -1;
  i32 semantic = 1;
  u32 flags = 1;
  i32 state = 0;
  i32 type = 0;
  u8 shared = 0;
  ShaderLexicalSlice token(NULL, 0);
  while (state != 26 &&
         ((ShaderLexicalReader *)lexical_state)->Next(input, cursor, &token)) {
    switch (state) {
    case 0:
      if (token.Equals("nu2_use")) {
        state = 2;
      } else if (token.Equals("nu2_declare")) {
        state = 7;
      } else if (token.Equals("nu2_anchorPoint")) {
        state = 22;
      } else if (token.Equals("nu2_showDefine")) {
        state = 1;
      } else {
        token.Equals("nu2_debug");
        state = 26;
      }
      break;
    case 1: {
      u8 show;
      if (token.Equals("true")) {
        show = 1;
      } else if (token.Equals("false")) {
        show = 0;
      }
      AddFlagNode(show);
      state = 26;
      break;
    }
    case 2:
      if (token.Equals("(")) {
        state = 3;
      } else {
        state = 26;
      }
      break;
    case 3:
      if (token.Equals("vs_local")) {
        flags = 0x2002;
      } else if (token.Equals("fs_local")) {
        flags = 0x1004;
      } else if (token.Equals("varying")) {
        flags = 0x3008;
      } else if (token.Equals("attribute")) {
        flags = 0x2010;
      } else if (token.Equals("uniform")) {
        flags = 0x3020;
      } else {
        state = 26;
        break;
      }
      state = 4;
      break;
    case 4:
      token.Equals(",");
      state = 5;
      break;
    case 5:
      if (token.Equals("*")) {
        ++depth;
      } else {
        name = token.ArenaCopy(&memory);
        state = 6;
      }
      break;
    case 6:
      if (token.Equals(")")) {
        AddCmdNode(flags, depth, name);
      }
      state = 26;
      break;
    case 7:
      token.Equals("(");
      state = 8;
      break;
    case 8:
      if (token.Equals("vs_local")) {
        flags = 0x2002;
        state = 12;
      } else if (token.Equals("fs_local")) {
        flags = 0x1004;
        state = 12;
      } else if (token.Equals("varying")) {
        flags = 0x3008;
        state = 12;
      } else if (token.Equals("attribute")) {
        flags = 0x2010;
        state = 12;
      } else if (token.Equals("uniform")) {
        flags = 0x3020;
        state = 10;
      } else if (token.Equals("shared")) {
        state = 9;
        shared = 1;
      } else {
        state = 26;
      }
      break;
    case 9:
      if (token.Equals("uniform")) {
        flags = 0x3020;
        state = 10;
      } else {
        state = 26;
      }
      break;
    case 10:
      if (token.Equals(",")) {
        flags = 0x3020 | (shared ? 0x4000 : 0);
        state = 13;
      } else {
        if (token.StartsWith("vreg")) {
          vertex = token.AsInteger(4);
        } else if (token.StartsWith("freg")) {
          pixel = token.AsInteger(4);
        }
        state = 11;
      }
      break;
    case 11:
      if (token.Equals(",")) {
        state = 13;
        flags = ShaderDeclarationFlags(shared, vertex >= 0, pixel >= 0);
      } else {
        if (token.StartsWith("vreg")) {
          vertex = token.AsInteger(4);
        } else if (token.StartsWith("freg")) {
          pixel = token.AsInteger(4);
        }
        state = 12;
      }
      break;
    case 12: {
      token.Equals(",");
      if (ShaderFlagsUniform(flags)) {
        flags = ShaderDeclarationFlags(shared, vertex >= 0, pixel >= 0);
      }
      state = 13;
      break;
    }
    case 13:
      if (token.Equals("1")) {
        type = 1;
      } else if (token.Equals("2")) {
        type = 3;
      } else if (token.Equals("3")) {
        type = 4;
      } else if (token.Equals("4")) {
        type = 5;
      } else if (token.Equals("float")) {
        type = 1;
      } else if (token.Equals("float1")) {
        type = 2;
      } else if (token.Equals("float2")) {
        type = 3;
      } else if (token.Equals("float3")) {
        type = 4;
      } else if (token.Equals("float4")) {
        type = 5;
      } else if (token.Equals("float3x3")) {
        type = 6;
      } else if (token.Equals("float4x4")) {
        type = 7;
      } else if (token.Equals("half")) {
        type = 8;
      } else if (token.Equals("half1")) {
        type = 9;
      } else if (token.Equals("half2")) {
        type = 10;
      } else if (token.Equals("half3")) {
        type = 11;
      } else if (token.Equals("half4")) {
        type = 12;
      } else if (token.Equals("half3x3")) {
        type = 13;
      } else if (token.Equals("half4x4")) {
        type = 14;
      } else if (token.Equals("bool")) {
        type = 15;
      } else if (token.Equals("hook")) {
        type = 21;
      } else if (token.Equals("int")) {
        type = 16;
      } else if (token.Equals("sampler")) {
        type = 18;
      } else if (token.Equals("sampler1D")) {
        type = 17;
      } else if (token.Equals("sampler2D")) {
        type = 18;
      } else if (token.Equals("sampler3D")) {
        type = 19;
      } else if (token.Equals("samplerCUBE")) {
        type = 20;
      }
      state = type != 0 ? 14 : 26;
      break;
    case 14:
      if (token.Equals("[")) {
        state = 15;
      } else if (token.Equals(",")) {
        state = 18;
      } else {
        state = 26;
      }
      break;
    case 15:
      if (token.Equals("]")) {
        count = -2;
        state = 17;
      } else {
        count = token.AsInteger(0);
        state = 16;
      }
      break;
    case 16:
      if (token.Equals("]")) {
        state = 17;
      } else {
        state = 26;
      }
      break;
    case 17:
      if (token.Equals(",")) {
        state = 18;
      } else {
        state = 26;
      }
      break;
    case 18:
      name = token.ArenaCopy(&memory);
      state = 19;
      break;
    case 19:
      token.Equals(",");
      state = 20;
      break;
    case 20:
      semantic =
          GraphBuilder::convertToSemantic(*(Tokenizer::Token const *)&token);
      if (semantic == 0) {
        custom = token.ArenaCopy(&memory);
      }
      state = 21;
      break;
    case 21:
      if (token.Equals(")")) {
        ((ShaderParseBigOwner *)this)
            ->PushBig(flags, type, (const char *)count, (u32)name, semantic,
                      custom, vertex, pixel);
      }
      state = 26;
      break;
    case 22:
      token.Equals("(");
      state = 23;
      break;
    case 23:
      if (token.Equals("uniform")) {
        flags = 0x3020;
      } else if (token.Equals("attribute")) {
        flags = 0x2010;
      } else if (token.Equals("varying")) {
        flags = 0x3008;
      } else if (token.Equals("vs_local")) {
        flags = 0x2002;
      } else if (token.Equals("fs_local")) {
        flags = 0x1004;
      } else {
        state = 26;
        break;
      }
      state = 24;
      break;
    case 24:
      if (token.Equals(")")) {
        AddValueNode(flags);
      }
      state = 26;
      break;
    default:
      break;
    }
  }
}

struct ShaderParserBlobNode {
  int type;
  ShaderParserNode *next;
  char *data;
  int size;
};

// FUNCTION: LEGOBATMAN 0x0069e2e0
void ShaderCompilerParser::FlushText() {
  int n = *(int *)((char *)this + 0x128);
  if (n > 0) {
    VirtualStackAllocator *v = arena;
    char *data = (char *)v->cursor;
    v->cursor += n;
    memcpy(data, *(void **)((char *)this + 0x124), n);
    v = arena;
    int p = (v->cursor + 3) & ~3;
    v->cursor = p + 0x10;
    ShaderParserBlobNode *node;
    if (p != 0) {
      node = (ShaderParserBlobNode *)p;
      node->type = 7;
      node->next = NULL;
      node->data = data;
      node->size = n;
    } else {
      node = NULL;
    }
    if (tail == NULL) {
      head = (ShaderParserNode *)node;
    } else {
      *tail = (ShaderParserNode *)node;
    }
    tail = &((ShaderParserNode *)node)->next;
    *(int *)((char *)this + 0x128) = 0;
  }
}

bool ShaderCompilerParser::ReadLine(const ShaderCompilerBufferAllocator *text,
                                    i32 *position,
                                    ShaderCompilerBufferAllocator *line) {
  if (*position >= text->length) {
    return false;
  }
  i32 count = 0;
  for (i32 i = *position; i < text->length; ++i) {
    ++count;
    if (text->data[i] == '\n') {
      break;
    }
  }
  line->AppendBytes(text->data + *position, count);
  *position += count;
  return true;
}

static bool ShaderLineIsDirective(ShaderCompilerBufferAllocator *line,
                                  i32 *position) {
  for (i32 i = 0; i < line->length; ++i) {
    u8 c = line->data[i];
    if (c != ' ' && c != '\t') {
      if (c == '#') {
        *position = i;
        return true;
      }
      break;
    }
  }
  return false;
}

// from saga-pc nu2api/shader_parser.cpp
// STUB: LEGOBATMAN 0x0069e160
void ShaderCompilerParser::LoadSourceLines(ShaderCompilerBufferAllocator *input,
                                           i32 offset) {
  char line_memory[0x220];
  VirtualStackAllocator memory(line_memory, sizeof(line_memory));
  ShaderCompilerBufferAllocator line(memory, 0x200);
  while (ReadLine(input, &offset, &line)) {
    i32 cursor = 0;
    if (ShaderLineIsDirective(&line, &cursor)) {
      ++cursor;
      ProcessDirective(&line, &cursor);
    } else if (emit_text != 0) {
      AppendTextLine(line);
    }
    line.length = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0069e6d0
ShaderParserNode *
ShaderCompilerParser::Parse(ShaderCompilerBufferAllocator *input, i32 offset,
                            u8 emit, VirtualStackAllocator *memory) {
  arena = memory;
  emit_text = emit;
  head = NULL;
  tail = NULL;
  branch_count = 0;
  scope_count = 0;
  LoadSourceLines(input, offset);
  FlushText();
  ShaderParserNode *result = head;
  arena = NULL;
  emit_text = 0;
  return result;
}

struct ShaderVecFree2 {
  int pad0;
  void *first;
  void *last;
  void *end;
  void Clear();
};

// FUNCTION: LEGOBATMAN 0x006a0120
void ShaderVecFree2::Clear() {
  if (first) {
    operator delete(first);
  }
  first = 0;
  last = 0;
  end = 0;
}

struct ShaderVecClear : ShaderVecErase {
  void clear();
};

// FUNCTION: LEGOBATMAN 0x006a0150
void ShaderVecClear::clear() {
  int *b = (int *)*(void **)((char *)this + 8);
  if (*(void **)((char *)this + 4) > (void *)b) {
    _invalid_parameter_noinfo();
  }
  int *f = *(int **)((char *)this + 4);
  if ((void *)f > *(void **)((char *)this + 8)) {
    _invalid_parameter_noinfo();
  }
  ShaderVecIter a, z;
  a.container = this;
  a.ptr = f;
  z.container = this;
  z.ptr = b;
  erase(a, z);
}

extern "C" int memcpy_s(void *, u32, const void *, u32);
void __cdecl FUN_0076a052(void);

// FUNCTION: LEGOBATMAN 0x006a0190
StdString &StdString::FUN_006a0190(const StdString &s, u32 off, u32 n) {
  if (s.size < off) {
    Unk0076a091_Xran();
  }
  u32 cnt = s.size - off;
  if (n < cnt) {
    cnt = n;
  }
  if (this == &s) {
    ((Unk0069f030String *)this)->erase(cnt + off, (u32)-1);
    ((Unk0069f030String *)this)->erase(0, off);
    return *this;
  }
  if (cnt > 0xfffffffe) {
    FUN_0076a052();
  }
  if (cap < cnt) {
    FUN_0069f110(cnt, size);
  } else if (cnt == 0) {
    size = cnt;
    (cap >= 16 ? u.ptr : u.buf)[0] = 0;
    return *this;
  }
  if (cnt > 0) {
    memcpy_s(cap >= 16 ? u.ptr : u.buf, cap,
             (s.cap >= 16 ? s.u.ptr : s.u.buf) + off, cnt);
    size = cnt;
    (cap >= 16 ? u.ptr : u.buf)[cnt] = 0;
  }
  return *this;
}

// FUNCTION: LEGOBATMAN 0x006a0270
StdString &StdString::assign(const char *s, u32 n) {
  if (!(s < (cap >= 16 ? u.ptr : u.buf)) &&
      (cap >= 16 ? u.ptr : u.buf) + size > s) {
    char *p = cap >= 16 ? u.ptr : u.buf;
    return FUN_006a0190(*this, s - p, n);
  }
  if (n > 0xfffffffe) {
    FUN_0076a052();
  }
  if (cap < n) {
    FUN_0069f110(n, size);
  } else if (n == 0) {
    size = 0;
    (cap >= 16 ? u.ptr : u.buf)[0] = 0;
    return *this;
  }
  if (n > 0) {
    memcpy_s(cap >= 16 ? u.ptr : u.buf, cap, s, n);
    size = n;
    (cap >= 16 ? u.ptr : u.buf)[n] = 0;
  }
  return *this;
}

// from saga-pc nu2api/shader_parser.cpp
// FUNCTION: LEGOBATMAN 0x006a03a0
void ShaderCompilerParser::ClearIncludes() {
  for (std::vector<ShaderParserInclude *>::iterator i = includes.begin();
       i < includes.end(); ++i) {
    delete *i;
  }
  includes.clear();
}

// FUNCTION: LEGOBATMAN 0x006a04a0
ShaderParserInclude **
ShaderParserIncludeVector::Ufill(ShaderParserInclude **first, u32 count,
                                 ShaderParserInclude *const *value) {
  u32 n = count;
  ShaderParserInclude **ptr = first;
  for (; n > 0; --n, ++ptr) {
    *ptr = *value;
  }
  return first + count;
}

// FUNCTION: LEGOBATMAN 0x006a0370
ShaderParserInclude **
ShaderParserIncludeVector::Ucopy(ShaderParserInclude *const *first,
                                 ShaderParserInclude *const *last,
                                 ShaderParserInclude **dest) {
  i32 count = last - first;
  ShaderParserInclude **end = dest + count;
  if (count != 0) {
    memmove_s(dest, count * sizeof(*first), first, count * sizeof(*first));
  }
  return end;
}

#include <stdlib.h>

extern "C" void __cdecl _invalid_parameter_noinfo(void);

// std::_Vector_const_iterator<ShaderParserInclude *> (checked iterator).
struct ShaderParserIncludeConstIterator {
  void *container;           // 0x0
  ShaderParserInclude **ptr; // 0x4

  bool operator<(const ShaderParserIncludeConstIterator &other) const;
};

// FUNCTION: LEGOBATMAN 0x0069dbc0
bool ShaderParserIncludeConstIterator::operator<(
    const ShaderParserIncludeConstIterator &other) const {
  if (container == 0 || container != other.container) {
    _invalid_parameter_noinfo();
  }
  return ptr < other.ptr;
}

// FUNCTION: LEGOBATMAN 0x0069dbf0
char *StdString::FUN_0069dbf0() { return Myptr(); }

struct ShaderParserIncludeVecView {
  char pad0[8];
  ShaderParserInclude **end;
};

struct ShaderParserIncludeIterInc {
  ShaderParserIncludeVecView *container;
  ShaderParserInclude **ptr;
  ShaderParserIncludeIterInc &Inc();
};

// FUNCTION: LEGOBATMAN 0x0069dce0
ShaderParserIncludeIterInc &ShaderParserIncludeIterInc::Inc() {
  if (container == 0) {
    _invalid_parameter_noinfo();
  }
  if (!(ptr < container->end)) {
    _invalid_parameter_noinfo();
  }
  ++ptr;
  return *this;
}

struct Unk_0069dd10_s {
  i32 value; // 0x0
  Unk_0069dd10_s();
};

// FUNCTION: LEGOBATMAN 0x0069dd10
Unk_0069dd10_s::Unk_0069dd10_s() { value = 0; }

struct ExceptionBase0 {
  char pad0[8];
  virtual ~ExceptionBase0();
};

struct LogicErrorLike : ExcBase070 {
  std::string msg;
  LogicErrorLike(const void *what);
  virtual ~LogicErrorLike();
  LogicErrorLike(const LogicErrorLike &o);
  LogicErrorLike *Destroy(i32 flags);
};

// std::logic_error: `what` is the std::string it copies.
// FUNCTION: LEGOBATMAN 0x006a0500
LogicErrorLike::LogicErrorLike(const void *what)
    : msg(*(const std::string *)what) {}

// FUNCTION: LEGOBATMAN 0x006a0590
LogicErrorLike::~LogicErrorLike() {}

// FUNCTION: LEGOBATMAN 0x006a05d0
LogicErrorLike *LogicErrorLike::Destroy(i32 flags) {
  this->LogicErrorLike::~LogicErrorLike();
  if (flags & 1) {
    operator delete(this);
  }
  return this;
}

// FUNCTION: LEGOBATMAN 0x006a0620
ShaderCompilerParser::~ShaderCompilerParser() { ClearIncludes(); }

// FUNCTION: LEGOBATMAN 0x006a06a0
StdString::StdString(const char *s) {
  Tidy(false);
  assign(s);
}

struct PtrVecIter {
  void *container;
  int **ptr;
};

struct PtrVecPushBack {
  int pad0;
  int **first;
  int **last;
  int **end_cap;
  PtrVecIter insert(PtrVecIter where, int *const &val);
  void push_back(int *const &val);
  u32 Size() const { return first == 0 ? 0 : (u32)(last - first); }
  u32 Capacity() const { return first == 0 ? 0 : (u32)(end_cap - first); }
  PtrVecIter End() {
    int **l = last;
    if (first > l) {
      _invalid_parameter_noinfo();
    }
    PtrVecIter w;
    w.container = this;
    w.ptr = l;
    return w;
  }
};

struct StrTmpView {
  u32 proxy;
  char buf[16];
  u32 size;
  u32 cap;
  void assign(const char *s, u32 n);
  ~StrTmpView();
  StrTmpView(const char *p, u32 n) {
    cap = 15;
    size = 0;
    buf[0] = 0;
    assign(p, n);
  }
  const void *self() const { return this; }
};

struct LengthErrorLike : LogicErrorLike {
  LengthErrorLike(const void *what) : LogicErrorLike(what) {}
  virtual ~LengthErrorLike();
};

// FUNCTION: LEGOBATMAN 0x006a06e0
void ThrowVectorTooLong() {
  throw LengthErrorLike(StrTmpView("vector<T> too long", 0x12).self());
}

// FUNCTION: LEGOBATMAN 0x006a0760
LogicErrorLike::LogicErrorLike(const LogicErrorLike &o)
    : ExcBase070(o), msg(o.msg) {}

struct PtrVecInsert;

// MSVC8 <vector>'s checked iterator, as insert inlines it.
struct PtrVecIt {
  const PtrVecInsert *cont;
  int **ptr;
  PtrVecIt() {}
  PtrVecIt(int **p, const PtrVecInsert *v);
  PtrVecIt &operator+=(i32 off);
  PtrVecIt operator+(i32 off) const {
    PtrVecIt tmp = *this;
    return tmp += off;
  }
  i32 operator-(const PtrVecIt &right) const {
    if (!(cont != 0 && cont == right.cont)) {
      _invalid_parameter_noinfo();
    }
    return ptr - right.ptr;
  }
};

struct PtrVecInsert {
  char pad0[4];
  int **first;
  int **last;
  int **end;
  void InsertN(PtrVecIt where, u32 count, int *const &val);
  PtrVecIt insert(PtrVecIt where, int *const &val);
  u32 size() const { return first == 0 ? 0 : last - first; }
  PtrVecIt begin() { return PtrVecIt(first, this); }
};

inline PtrVecIt::PtrVecIt(int **p, const PtrVecInsert *v) : cont(v), ptr(p) {
  if (!(v == 0 || (v->first <= p && p <= v->last))) {
    _invalid_parameter_noinfo();
  }
}

inline PtrVecIt &PtrVecIt::operator+=(i32 off) {
  if (!(cont != 0)) {
    _invalid_parameter_noinfo();
  }
  if (!(ptr + off <= cont->last && ptr + off >= cont->first)) {
    _invalid_parameter_noinfo();
  }
  ptr += off;
  return *this;
}

// FUNCTION: LEGOBATMAN 0x006a0800
template bool std::vector<ShaderParserInclude *>::_Buy(unsigned int);

// FUNCTION: LEGOBATMAN 0x006a0850
void PtrVecInsert::InsertN(PtrVecIt where, u32 count, int *const &val) {
  ShaderParserIncludeVector *self = (ShaderParserIncludeVector *)this;
  ShaderParserInclude *tmp = (ShaderParserInclude *)val;
  u32 cap = first == 0 ? 0 : (u32)(end - first);
  if (count != 0) {
    if (0x3fffffff - (first == 0 ? 0 : (u32)(last - first)) < count) {
      ThrowVectorTooLong();
    }
    if (cap < (first == 0 ? 0 : (u32)(last - first)) + count) {
      u32 half = cap >> 1;
      if (0x3fffffff - half < cap) {
        cap = 0;
      } else {
        cap = cap + half;
      }
      if (cap < (first == 0 ? 0 : (u32)(last - first)) + count) {
        cap = (first == 0 ? 0 : (u32)(last - first)) + count;
      }
      ShaderParserInclude **nb = std::_Allocate<ShaderParserInclude *>(cap, 0);
      ShaderParserInclude **p = self->Ucopy(
          (ShaderParserInclude **)first, (ShaderParserInclude **)where.ptr, nb);
      p = self->Ufill(p, count, &tmp);
      self->Ucopy((ShaderParserInclude **)where.ptr,
                  (ShaderParserInclude **)last, p);
      u32 sz = (first == 0 ? 0 : (u32)(last - first)) + count;
      if (first != 0) {
        operator delete(first);
      }
      end = (int **)(nb + cap);
      last = (int **)(nb + sz);
      first = (int **)nb;
    } else {
      int **l = last;
      int **w = (int **)where.ptr;
      u32 bytes = count * 4;
      if ((u32)(l - w) < count) {
        self->Ucopy((ShaderParserInclude **)w, (ShaderParserInclude **)l,
                    (ShaderParserInclude **)w + count);
        self->Ufill((ShaderParserInclude **)last, count - (u32)(last - w),
                    &tmp);
        last += count;
        FUN_0069f2a0((u32 *)w, (u32 *)(last - count), (const u32 *)&tmp);
      } else {
        int **m = l - count;
        last = (int **)self->Ucopy((ShaderParserInclude **)m,
                                   (ShaderParserInclude **)l,
                                   (ShaderParserInclude **)l);
        CopyBackwardInts((int *)w, (int *)m, (int *)l);
        FUN_0069f2a0((u32 *)w, (u32 *)((char *)w + bytes), (const u32 *)&tmp);
      }
    }
  }
}

struct Unk_006a0a10_s {
  u8 unk_00[0x4];
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  i32 field_0c; // 0xc
  Unk_006a0a10_s();
};

// FUNCTION: LEGOBATMAN 0x006a0a10
Unk_006a0a10_s::Unk_006a0a10_s() {
  field_04 = 0;
  field_08 = 0;
  field_0c = 0;
}

// FUNCTION: LEGOBATMAN 0x006a0a20
PtrVecIt PtrVecInsert::insert(PtrVecIt where, int *const &val) {
  u32 off = size() == 0 ? 0 : where - begin();
  InsertN(where, (u32)1, val);
  return (begin() + off);
}

// FUNCTION: LEGOBATMAN 0x006a0ab0
ShaderCompilerParser::ShaderCompilerParser()
    : alloc124((ShaderLexicalClassesInit(), 0x1000), true) {
  include_directories[0] = 0;
  head = 0;
  tail = 0;
  emit_text = 0;
  arena = 0;
  memset(branches, 0, 0x190);
  branch_count = 0;
  memset(scopes, 0, 0x190);
  scope_count = 0;
}

// FUNCTION: LEGOBATMAN 0x006a0b70
void PtrVecPushBack::push_back(int *const &val) {
  if (Size() < Capacity()) {
    int **p = last;
    *p = val;
    last = p + 1;
  } else {
    insert(End(), val);
  }
}

extern "C" i64 NuFileOpenSize(i32 id);
int NuFileOpen(char *path, int mode);
int NuFileRead(int file, void *buf, int size);
void NuFileClose(int file);

// from saga-pc nu2api/shader_parser.cpp
// STUB: LEGOBATMAN 0x006a0be0
ShaderCompilerBufferAllocator *
ShaderCompilerParser::LoadInclude(const char *name) {
  for (std::vector<ShaderParserInclude *>::iterator i = includes.begin();
       i < includes.end(); i++) {
    ShaderParserInclude *include = *i;
    if (strcmp(include->name, name) == 0) {
      return &include->text;
    }
  }
  char directory[256];
  char path[256];
  int file = 0;
  i32 cursor = 0;

  bool more = NextIncludeDirectory(include_directories, &cursor, directory);
  while (more) {
    if (file != 0) {
      break;
    }
    sprintf(path, "%s\\%s", directory, name);
    file = NuFileOpen(path, 0);
    more = NextIncludeDirectory(include_directories, &cursor, directory);
  }
  i32 size = (i32)NuFileOpenSize(file);
  if (size <= 0) {
    return NULL;
  }
  ShaderParserInclude *include = new ShaderParserInclude(_strdup(name), size);
  ShaderCompilerBufferAllocator *buffer = &include->text;
  if (buffer->capacity < size) {
    buffer->Resize(size);
  }
  buffer->length = size;
  includes.push_back(include);
  NuFileRead(file, buffer->data, include->text.length);
  NuFileClose(file);
  return buffer;
}

// from saga-pc nu2api/shader_parser.cpp
// FUNCTION: LEGOBATMAN 0x006a0de0
void ShaderCompilerParser::ProcessDirective(
    ShaderCompilerBufferAllocator *input, i32 *cursor) {
  __declspec(align(8)) char temporary[200];
  VirtualStackAllocator memory(temporary, sizeof(temporary));
  char *name = NULL;
  ShaderLexicalSlice token(NULL, 0);
  i32 state = 0;
  while (state != 5 &&
         ((ShaderLexicalReader *)lexical_state)->Next(input, cursor, &token)) {
    switch (state) {
    case 0:
      if (token.Equals("define")) {
        state = 1;
      } else if (token.Equals("ifdef")) {
        // Not handled; the following tokens are still scanned.
      } else if (token.Equals("ifndef")) {
        // Not handled; the following tokens are still scanned.
      } else if (token.Equals("undef")) {
        state = 3;
      } else if (token.Equals("include")) {
        state = 4;
      } else if (token.Equals("pragma")) {
        ParseDeclaration(input, cursor);
        state = 5;
      } else if (token.Equals("if")) {
        ((ShaderParseStack *)this)->PushNode2(ParseExpression(input, cursor));
        state = 5;
      } else if (token.Equals("else")) {
        BeginElse();
        state = 5;
      } else if (token.Equals("elif")) {
        ((ShaderParseStack *)this)->PushNode(ParseExpression(input, cursor));
        state = 5;
      } else if (token.Equals("endif")) {
        EndIf();
        state = 5;
      } else {
        state = 5;
      }
      break;
    case 1:
      name = token.ArenaCopy(&memory);
      state = 2;
      break;
    case 2:
      ((ShaderParseStrOwner *)this)->PushStr(name, token.ArenaCopy(&memory));
      state = 5;
      break;
    case 3:
      AddTextNode(token.ArenaCopy(&memory));
      state = 5;
      break;
    case 4: {
      char *path = token.HeapCopy();
      ShaderCompilerBufferAllocator *included = LoadInclude(path + 1);
      if (included != NULL) {
        LoadSourceLines(included, 0);
      }
      delete path;
      state = 5;
      break;
    }
    }
  }
  if (state == 2) {
    ((ShaderParseStrOwner *)this)->PushStr(name, NULL);
  }
}

// FUNCTION: LEGOBATMAN 0x006a10a0
void Unk_006a10a0(void) {}

// FUNCTION: LEGOBATMAN 0x006a10b0
void Unk_006a10b0(void) {}

// FUNCTION: LEGOBATMAN 0x006a10c0
void Unk_006a10c0(void) {}
