# inlining and translation units

saga-pc's notes on the same compiler: [`inlining.md`](https://github.com/opensagadev/saga-pc/blob/main/docs/compiler/inlining.md), [`symbol-ids.md`](https://github.com/opensagadev/saga-pc/blob/main/docs/compiler/symbol-ids.md) (local copy under `ref/saga-pc/docs/compiler/`).

Same-TU inlining, header statics, what VC8 knows about the rest of the TU, and TU boundaries found so far.

## inlined helpers and `__forceinline`

- [confirmed] **Callees from another file that appear inlined** (`NuStrCpy`, small file
  readers) match when copied in as a `static inline` helper or an open-coded
  loop; large ones need `__forceinline`.
- [confirmed] **Inlined struct-copy helpers** (AIMoveInstruction) need `__forceinline`.
- [confirmed] **Known TUs**: 0x6a19a0..0x6b3370 (aiscript + aistate + start of AIBugPit),
  0x6ac0d0..0x6bbf62 (formation). `tools/brief.py ADDR` lists callers under "called by".
- [confirmed] **`x = p ? (p->Init(), p) : NULL`** gives the `xor esi, esi; mov [x], esi`
  null arm of an inlined constructor.
- [confirmed] **A search loop whose miss gives 0** matches as an inline helper with
  `return i` / `return 0`, not as goto.
- [confirmed] **Inline budget**: when ours stops inlining a repeated callee (second
  NuStrCpyW), open-code that copy.
- [confirmed] **Inlined memcmp**: the original branches straight to the mismatch path;
  ours computing -1/0/1 first means a different source shape.
- [confirmed] **A chain the original inlines** matched written in place; a
  `__forceinline` helper moved a pointer from edi to the stack.
- [confirmed] **A same-TU helper with a constant-size memset** is inlined at that call
  site only; calls with a variable size stay calls (GizmoBufferAlloc in
  CreateGizmoSys).
- [confirmed] **A dead store survives only through an inlined helper**: SetTrans has to
  call NuVec4Copy and then set `w`; writing the fields directly drops a store.
- [confirmed] **`mov eax, 1; mov [x], al` plus a tail-duplicated store** is an inlined
  static helper returning int.
- [confirmed] **Inlined copies keep the source's store order** even when the standalone
  copy of the callee was scheduled differently: trust the inlined one.

## empty debug functions and varargs hooks

- [confirmed] **An empty static debug function** (0x6a10a0, varargs hooks too) vanishes
  from callers, even through an inline helper, unless an earlier call in the file
  passes it a pointer. Then its calls are kept, with or without arguments, and VC8
  knows it clobbers nothing (LoadGizmoSys; the earlier real caller is
  RegisterGizmoTypes 0x5bbb40). Declare it `static void F(...) {}`. Declaring it
  `extern` keeps the call but loses that knowledge (eax dies).
- [confirmed] **An empty callee (bare `ret`) that keeps its call and clobbers nothing**
  is such a hook, called once with a pointer by an unannotated function above the
  caller (0x718570 with 0x6fceb0, 0x6cb1e0, 0x6b19c0). No sink global or volatile
  store is needed.
- [open] **Empty debug hooks inlined into many copies** are dropped in early
  functions but kept in later ones in the original; ours keeps no-arg calls
  everywhere and drops string-arg calls everywhere. Unsolved (0x6d2fe0,
  NuFilePatchAddress, NuDatFileLoadBuffer).
- [confirmed] **Identical empty functions may be folded by the linker (ICF)**: declare
  one extern (call kept) and define another in the TU (caller keeps its
  registers); matched 0x6d07b0.

## what VC8 knows about the rest of the file

- [confirmed] **A callee defined in the same file changes the caller's register
  allocation**, even without `/GL`: if a caller stops matching when its callee
  is added next to it, they were in different files.
- [confirmed] **Earlier functions in the TU change codegen**: VC8 reuses what it knows
  about them (callee-preserved registers, "never returns"). CD3DCore::
  PreInitialize only matched in its own file, where ExitNow isn't visibly
  noreturn.
- [confirmed] **Same-TU callee inlining**: an `extern "C"` callee defined in the TU got
  inlined, the same callee as C++ did not (NuEffectTexCreate2D).
- [confirmed] **VC8 knows every function defined anywhere in the TU**, even later in the
  file: it inlines them, knows which don't write memory
  (`for (j < NuStrLen(s))` becomes one call before the loop), and drops
  calls to empty bodies.

## header statics and stand-ins

- [confirmed] **Header-static copies**: VC8 emits an out-of-line copy of every static a
  TU references, even when every call was inlined (unreferenced ones are not
  emitted), and its custom register convention comes out identical from the
  same source. Shared bodies live in `nu2api/numath/nuinline_unk.h` and
  `numtx_inline_unk.h`. A TU whose real code is not written yet gets an
  `unk_<addr>.cpp` with the annotated prototypes and an unannotated
  `Unk_InlineUser_<addr>` that references them. **Replace that function with
  the TU's real code** when you match it. `tools/scratch/families.py` ranks groups
  of byte-identical functions (calls masked) and names the copy already matched,
  so each remaining copy is an annotation in its own TU. A prototype used from C
  and C++ TUs wants `struct tag` parameter types (NuVecNorm).
- [confirmed] **A 10-byte `mov eax, offset global; jmp copy`** is `NuMtxCopyInline(dst, global)`
  with `dst` passed on untouched in `ecx`. So the function itself takes `dst` in `ecx`: a
  member function (0x00499ff0), `__fastcall` (0x005c71c0, and 0x00728910 with `NuMtxCopyRaw`),
  or a `static __declspec(noinline)` with an `Unk_InlineUser_` caller (0x00426fc0, 0x004fe0b0).

## VC8's own STL

The bodies are in `$VC8/include` (`vector`, `xutility`, `xmemory`, `memory`, `xstring`).
Do not write them by hand: one explicit instantiation under the annotation matches.

- [confirmed] **Members, protected ones too**:
  `template bool std::vector<T *>::_Buy(unsigned int);` (0x006a0800), `basic_string::_Tidy`
  (0x0069efa0), `basic_string::_Inside` (0x0069de00).
- [confirmed] **A 46 to 62 byte helper around `memmove_s`** is a copy algorithm: with `jle`
  `stdext::unchecked_copy` (0x0069dfa0) or `stdext::_Unchecked_move_backward` (0x006f6c30),
  with `je` an uninitialized copy or move.
- [confirmed] **Two identical checked-iterator constructors** are `_Vector_const_iterator` and
  `_Vector_iterator`: instantiate one of each (0x0069e4e0, 0x0069eff0).
- [confirmed] **Several copies of one algorithm in a file** need a local struct of the same
  size for each address (0x006f6c30, 0x006f6c70).
- [confirmed] **A forwarder that loads an argument early only to fill a tag slot**
  (`mov ecx, [dest]`) is the inlined chain: call an inline wrapper with `_Move_cat(dest)`,
  which takes `T *const &`, as an unused argument (0x006fb740, 0x006fb770, 0x006fa5d0).
- [confirmed] **A 7-byte `push ecx; mov al, [esp+3]; pop ecx; ret`** returns an empty tag struct
  nobody set: instantiate `std::_Ptr_cat<T *, T *>` (0x0069df40, 0x0069df90) or `std::_Move_cat`
  (0x0069e040). With no STL type known, `struct Cat {}; Cat f(void) { Cat c; return c; }`
  gives the same bytes (0x006f3440, 0x006f3450).

## translation unit boundaries

- [confirmed] **A `__forceinline` wrapper lays out differently** from the same body
  written in place (AIMoveInstruction).
- [confirmed] **Unity TUs**: 0x6d24b0..~0x6e0e16 is ONE translation unit holding what
  saga splits into nufile, nufpar, implode, nufilepak, nuqt, nurdp, nuheap and the pad
  code (in our tree `src/nu2api/nucore/nupad_gen.cpp`; it starts before 0x6d5700).
  Static helpers' conventions only match with all their callers in that file. Expect
  more engine code to be built this way: check "called by" in `tools/brief.py` before
  splitting a range into saga's file layout.
- [confirmed] **TU extents**: the nucore unity TU runs to 0x6e1b86
  (NuFileSmallFileManager::Init at 0x6e1b40); numem is its own TU from
  0x6e1b90 (own empty debug statics at 0x6e1b90/0x6e1bb0); 0x6d5320 inlines
  NuTimeSub (shares a TU with nutime).
- [guess] **`nufile_pc.cpp` + `nufile_ps_unk.cpp` (+ probably `nutime_pc.cpp`) are
  one TU**: getpointer and NuThreadCriticalSectionBegin inline into
  NuPSFileOpen.
