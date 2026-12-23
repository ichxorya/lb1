# the last few bytes

What closed (or clearly moved) functions that were already 85% or better. Left: what
the diff shows. Right: what the source was. All seen on the address given.

## constants and globals

- [confirmed] **`fld; fcompp` where the original has `fcomp mem`, or a store that will not
  move past a `fld`**: the `extern` float in .rdata is a literal, `0.5f` (0x005d5e80,
  0x0062fd70, 0x0063f340).
- [confirmed] **A load or store that ours moves past a global**: the file defines the
  global and the original only declared it; make it `extern` (0x005d0ab0, 0x006ab640).
  The other way round: define it `static` with its value (0x0066c3e0).
- [confirmed] **Every field written through a reloaded pointer**: no local; assign the
  global and write `g->field` each time (0x00649e40).
- [confirmed] **A bump allocator**: the global cursor itself is rounded and advanced,
  only the second pointer is a local (0x00431d80).
- [confirmed] **The global tested, the register used**: set the local first, then test
  the global in the `if` (0x006183e0).
- [confirmed] **One float constant loaded ahead of the others**: a function-local
  `static f32 wait = 0.3f;`, or `static const f32` (0x005111f0, 0x006001c0).
  The same when `fld1` sits above a `switch` and the original loads it in each case
  (0x0047d990).
- [confirmed] **Neighbouring globals reloaded in the wrong order**: one array, `p[0..2]`
  (0x0050d450).
- [confirmed] **A `double` constant that is no rounded literal** is a folded expression:
  `0.8499999940395355` is `1.0 - 0.15f` (0x0051b540).
- [confirmed] **Zero kept in a register and cleared again after an inner loop**: no accumulator
  local. Write the product at its use, `f(&m, arm * step)`; VC8 makes the running sum
  (0x005b63c0, 88.2 to 96.9).
- [confirmed] **Two constants (0 and 2) in each other's registers all the way**: a flag built in
  one `&&` chain. The original has an inline getter that returns twice, `if (p) return p->bit
  && p->q->state == 2; return 0;`. One of four sites was enough (0x00602830).
- [confirmed] **`-1` kept in a register**: a `memset(x, -1, n)` near it does that (0x0043b970).
- [confirmed] **A byte or word compared with `0xff` / `0xffff`, registers off by one**: the field is
  signed and compared with `-1`. The `cmp` bytes are the same, but -1 is then one constant with the
  function's other `!= -1` tests and can take a register, which moves the rest (0x0063a750: -1 in ebx,
  zero to ebp; 0x00420770, 94.1 to exact). Change all compares and stores of the field in the function
  together; one alone can score lower. `tools/permute.py --each signs` does it; `(i8)x == -1` in a lead
  is better written as the field's type once its other users are checked. The other way round too: an
  `i16` compared with -1 can be `u16` with `0xffff` (0x00440fd0, 70.9 to 74.2).
- [confirmed] **Two bits of one word tested, registers off**: `f & 0xa00` and `(f & 0x200) || (f & 0x800)`
  give the same test and differ in the values they hold (0x0050bcc0, 55.0 to exact; 0x004cab90).
  `tools/permute.py --each flag_tests` tries both ways.
- [confirmed] **Spellings the allocator does not see** (tried on every stub with a site, about 400): `!= 0`
  or nothing, `== 0` or `!x`, `0` or `0.0f` or `NULL` in a store, `~0` or `-1`, `x != 0` for a truth value.
  A `u` suffix or an integer compare of pointers changed three functions each.

## stores

- [confirmed] **`xor ecx, ecx; mov [o+4], ecx` for an immediate 0**: `memset(o, 0, sizeof *o)`
  (0x006cc7f0). A -1 store after a `push`: `memset(&p->mask, -1, sizeof p->mask)`
  (0x0066edc0).
- [confirmed] **Everything one register off, stores in another order**: the order of
  independent stores decides who gets which register; `o->b8a = idx;` first closed
  0x00676520 from 40%. A zero store written in both arms, not once before the `if`
  (0x006b1d30).
- [confirmed] **`and word [m], imm8`**: `&= ~4`; `imm16`: `&= 0xfffb` (0x00727cc0).
- [confirmed] **Whole-struct copies**: both arms that end in the same store assign the
  whole struct (0x006adc10); a position copied to a local before three subtractions
  (0x006096c0).
- [confirmed] **`fld; or; fadd`**: `f32 *p = &o->hold; t = *p; o->flags |= 2; t += g; *p = t;`
  (0x005d6d10).
- [confirmed] **Flags set in the struct**, `p.flags |= 2; p.flags |= 0x101;`, not through a
  local (0x005f2d70).
- [confirmed] **Only a run of byte or global stores is out of order**: the emitted order is
  not the source's; try every permutation at once with
  `tools/scratch/variants.py` (0x005014a0).
- [confirmed] **A store hoisted between a compare and its jump**: the same statement written
  in both sub-branches (0x00659d40).
- [confirmed] **Two callee-saved registers swapped, or one register off down a whole
  function**: the statement after an `if` written at the end of both arms (`return 1;`,
  `if (!pos) return e;`, `o->slot = -1;`, `h.scene = p;`). The copies merge again but
  count twice in the register priorities (0x0045fdf0, 0x00615490, 0x00637200, 0x0073b110,
  0x0073b270). Or one read of a local spelled as the load it came from, `t = a[15];
  if (a[15] != 0)` (0x0070b740). The same respelling can fix the operand order of an
  x87 `fadd` (0x004883b0). `tools/permute.py --each copy_tail,reload` tries every such
  place on every stub.
- [confirmed] **A dead `cmp byte [x], 0`**: `if (flag) f = v; else f = v;` (0x00707840).
- [confirmed] **Two flag stores that merge**: signed `i32` 1-bit bitfields (0x0079d0b0).
- [confirmed] **A field stored, then passed**: `o->f = g; f(o->f)`, no second read of `g`
  (0x005e1230).
- [confirmed] **Stores between a call's `test` and its `je`**: written in both arms of the
  `if` (0x004998e0).
- [confirmed] **Two locals in each other's registers around nine dword stores**: three
  `nuvec_s` assignments, so the source pointer has fewer uses (0x00644700).
- [confirmed] **A reset that alternates integer and float zeros, ours moves the `fst`s up**:
  `for` loops over the parallel arrays; VC8 unrolls them, even with one element (0x0058bf70).
- [confirmed] **Floats copied with integer `mov`s**: `a = *(NUVEC *)&vuvec`. A vector
  `(k, k, s)` with `k = 0.0*s`: `VuVec(0, 0, 1) * s` (0x00717030).

- [likely] **The zero register is lost early, cause far below**: a compound test in the `if`,
  no flag local (0x004c7390).
- [likely] **Stores before a COM call in another order**: the real `IDirect3DDevice9` from
  `<d3d9.h>`, not a stand-in (0x00595ba0).
- [likely] **`fld`/`fadd` pairs flipped far below some flag stores**: bitfield stores, not one
  mask expression (0x005cc3e0).

## loads

- [confirmed] **The same field loaded again**: no local for it; or take the object pointer
  again from the parameter inside the `if` (0x00411890, 0x00423780). `mov eax, ecx` before
  an inline min/max: the compare goes through a getter, the values through the local
  (0x005b4150).
- [confirmed] **A field read from the source object after a struct copy**: `v = *src; v.z =
  z0 + src->z`, not `v.z += z0` (0x006b1bc0).
- [confirmed] **The loop pointer is biased to a field, or sits on an inner field**: `tab[i].field`
  written out at each use, no `T *t` (0x006f6e20, 54% to 99%); a list walked through a copy,
  `T *e = info; ... e++` (0x00618290).
- [confirmed] **`i` and `this` swapped**: the call result in a local first, `p = f(); arr[i] = p;`
  (0x007396f0). **A count read again after a store into its array**: both are one struct
  (0x00738df0). **`lea eax,[b+i*4]; mov eax,[eax+N]`**: an inline getter `if (tab[b]) return
  &tab[b][i]; return NULL;` (0x00610ce0).
- [confirmed] **The next load moves above a store to a global**: the global is `static T *g = 0;`
  in this file (0x00503970).
- [confirmed] **`mov ecx, eax` or a sign kept for nothing**: an `if (x) return 1;` right
  before `return 1;` leaves no code but keeps its register (0x0070f780).
- [confirmed] **A load that comes late, once in each arm**: the whole chain `row->a.b->c`
  written out in both arms (0x006ab640).
- [confirmed] **The array base loaded before the index is shifted**: `tab[n].field` at every
  use, no `T *e = &tab[n]` (0x00648f60).
- [confirmed] **`test reg, reg` again on a pointer known to be non-null**: test the field
  first, read it into the local afterwards (0x0062fd70).
- [confirmed] **A stepped pointer at the wrong member offset**: index the struct array,
  `d->entries[i].a[0]`, no element pointer (0x00706c90). An offset computed ahead of
  time: `i32 off = i * sizeof(S); char *p = (char *)base + off;` (0x005a7310).
- [confirmed] **`lea` operands swapped after a string search**: `s += NuStrLen("key") + 1;
  NuAToI(s);` (0x00484c00).
- [confirmed] **`movsx ax, al; movzx eax, ax`**: `u16 r = <i8 field>; ... return (i16)r;`
  (0x00637710). `__ftol2` then `shl eax, 24`: `(i64)x << 24` (0x0040c550).
- [confirmed] **A common field load hoisted over a branch**: assign the parameter itself in
  the other arm, `h = (T *)h->next;` (0x0070ae40).
- [confirmed] **`eax` cleared before the parameters are tested**: `T *out = 0; if (p && *p)
  {...} return out;` (0x006c9ca0).
- [confirmed] **A parameter loaded before the null check, ours after it**: a member's address
  above the guard, `f32 *f = &it->f20;`, and `*f` at the call (0x005f3160).
- [confirmed] **`mov eax, [g]; mov edi, eax`, registers swapped**: `i32 idx = g; i32 prev =
  idx;` (0x0049e300).
- [likely] **The element pointer appears late**: `tab[j].field` for the first test and after
  a call, `T *b = &tab[j];` only behind the test (0x0051b540, 61% to 94%).
- [likely] **`cmp edi, 2` where `edi` came back from the stack after a `push`**: the loop
  index, not a parameter (0x0049e860).

- [confirmed] **A float loaded from the slot of an earlier `x - width`**: the source computes it
  again (0x00404f30). A `volatile` global read as an ordinary float:
  `(const f32 &)FRAMETIME` (0x005bf600).
- [likely] **A later field load moves**: an inlined helper's constant argument left a dead
  branch, `first != 0 ? first + 1 : n` (0x0072e970).

- [confirmed] **Masking in `al` or `eax`, `movzx edx, al` or `mov edx, eax; and edx, 0xff`**: give the
  masked value its own `u32` local. `u32 b = (flags >> 8) & 1; return b;` from a `bool`
  function gives `and al, 1` (0x006935e0); a `u32` for one byte and an `i32` for the final sum
  fixed a colour swap (0x006ed040).

## loops and branches

- [confirmed] **The base loaded after the loop's count test**: compute `b = base + i * stride`
  in the body, do not step a pointer in the `for` header (0x00643720).
- [confirmed] **The zero register cleared again after a loop**: `&tab[n]; n++`, no
  hand-stepped byte offset (0x00658260).
- [confirmed] **A float `for` with its own variable**: `for (f32 t = cur; t < hi; t += d)`
  (0x004fa900).
- [confirmed] **Early `push esi`, doubled zero stores**: the early returns are branches of one
  `else if` chain with a single `return 0;` at the end (0x0065a100).
- [confirmed] **`goto`s to a shared tail**: write the whole tail, the whole call, in every
  branch; VC8 merges them (0x004ec310, 0x004e8d90, 0x004fdce0). A web of `goto`s was a state
  variable: `s = 0; ... if (s != 0) {} if (s == 0) {}` (0x006757a0).
- [confirmed] **The original repeats `pop; push arg; call; ret` after each branch**: nested
  `if`s with one call at the end, not `call(); return;` in each (0x004cc1e0).
- [confirmed] **The arm of an `a || b || c` test comes first**: the test is an `inline bool`
  with `if (..) return true;` for each part (0x004ba060).
- [confirmed] **A false `a > 0` falls into the `a < 0` test**: flat `if (A && B) else if
  (C && D)`, not nested (0x0064ad30).
- [confirmed] **Load order and slots off around a loop**: `if (bad) return 0;` before it
  instead of `if (ok)` around it (0x005b98a0). `fld c; fcomp [y]; jne exit`: the body sits in
  `if (y <= c && y >= -c)` (0x004b9d10).
- [confirmed] **A jump to the next test instead of the end**: that `if` follows the outer
  block, it is not nested in it (0x005f4730).
- [confirmed] **`x ? 1 : 0` of a call that is itself inlined**: `if (f(b) > 0) return 1; return
  0;` around the matched sibling (0x0060bcd0).
- [confirmed] **A loop that walks objects**: `T *obj = Obj;` in the `for` header with `i++,
  obj++`, not `&Obj[i]` (0x00452ff0). A shift loop `a[j] = a[j + 1]` is `rep movsb`
  (0x00678280). The body several times over is VC8's own unrolling of a plain `for`
  (0x005b1ec0).
- [confirmed] **`add esp, 8` and `add esp, 4` apart**: one `if (active) call(&blk);` at the
  end, no `call; return;` in the branches (0x0063f0f0).
- [confirmed] **A string or 0 picked in the middle of the pushes; a step picked by a flag**:
  the whole call in each arm, not `?:` (0x00432480, 0x005a6750).
- [confirmed] **The same statements at the end of every arm** (`if`/`else` or `switch`): write them
  once after it; VC8 copies them into the arms itself (0x0061e550).
  `tools/permute.py --each join_tail`, the other way round `copy_tail`.
- [confirmed] **EAX/ECX/EDX one or two steps on from some point to the end**: the original writes a
  tail twice (an arm returns early with its own copy of the closing statements). VC8 merges the
  copies after register allocation, but the deleted one has used its turns (0x0073a5e0;
  `c2trace.py registers --scratch` lists them). `tools/permute.py --each early_return`.
- [confirmed] **ECX, EDX or an x87 value reloaded around a call to a function of the same file**: the
  original's callee is `inline` (or defined in its class). It is still emitted and called, but VC8
  then does not rely on which registers it leaves alone (0x006b8ed0, exact).
  `tools/permute.py --callee-inline`.
- [confirmed] **One flag tested once, three paths**: `if (a && !b) {..; return;} if (!a) {..;
  return;}` (0x004cd5e0). Results cleared before `if (ptr)` and tested after it, no
  `goto` (0x0062ffc0).
- [confirmed] **`sub reg, 'A'; cmp reg, 0x19` where the original has two compares**: `str[i]`
  written out in each test, no `char c` (0x004eebe0).
- [likely] **`or ebp, -1` kept for a whole list walk**: `do { if (n >= 16) break; ...; p++; }
  while (*p != -1);` (0x004998e0, 81% to 99%).
- [confirmed] **`mov r, [n]; cmp r, ebx` before a loop**: a plain `for (i = 0; i < n; i++)`,
  no `if (n > 0) do {} while` (0x00471d90).
- [confirmed] **A one-pass search that adds the base after the loop**: an inlined `for (...)
  if (!tab[i].used) return &tab[i]; return 0;` (0x00644700).
- [likely] **A box test with `test ah; jnp`**: the rejection, `!(a < lo || a > hi || ...)`
  (0x0066b400). `fcompp; test ah, 0x41; jne` to a return: `if (!(d < r2)) return 1;`
  (0x00471d90).
- [confirmed] **An early return with its own pops**: separate `if (...) return 0;` guards, not
  one `||` chain (0x005f4270). One that jumps past `mov eax, esi`: `r = 0;` and a single
  `return r;` (0x005f0c80).
- [likely] **A call that ours sinks into the `if`**: `if (x > 0.0f ? 1 : 0)` keeps it above the
  test (0x0047e300).
- [confirmed] **`movzx eax, word [flags]; test al, 0x32` for `test byte [mem], 0x32`**: two tests
  VC8 merges, one of them a bitfield, `!s->paused && !(s->flags & 0x30)` (0x005b63c0).
- [confirmed] **A flag mask in a register across a loop**: `flags & 0x400`, not a bitfield
  (0x004b01d0).
- [confirmed] **`cdq` and `sbb` around a time difference**: an `i64` now minus an `i32` then, with
  `< 0 ? 0 : ...` (0x004b01d0). A 64-bit limit whose `jb` goes to the small arm: written `<`,
  that arm first (0x0064d2c0).
- [confirmed] **Values that stay in registers across a call to a function of the same file**: it was
  `inline` there (0x0049b440 with 0x00492c30).
- [confirmed] **`add eax, N; push eax` where ours works on bytes**: the callee takes `i32`, although
  it stores bytes (0x0064d2c0).

## stack slots and x87

- [confirmed] **`#pragma optimize("", off)` code**: the slots follow the *names* of the locals,
  not their order (0x005908a0, 0x005909e0).
- [confirmed] **A wrong frame size**: a default belongs in the `else` (0x006cf820); a local
  belongs at the top of the function, not in its branch (0x004fe0c0).
- [confirmed] **`and esp, -16`, or gaps in the frame**: vector locals of the 16-byte aligned type
  (0x005c47e0, 51% to 97%; 0x006bd6c0); a caller aligns for a struct returned by value,
  `VuMtx r; ... return r;` (0x00512c90).
- [confirmed] **A byte default that lives in the frame**: `u8 c`, `u8 g`, `u8 b` as separate
  locals ahead of the others, never `volatile` (0x0051af00).
- [confirmed] **A frame 8 bytes short, holes between the floats**: a bounds box is two whole
  `nuvec_s min, max;` with `.y` never written (0x005dda90). The compiler's own temporaries:
  write random terms straight into the field, no locals (0x0064bfd0).
- [confirmed] **A constant loaded before `sub esp`**: `if (p == 0) return 1000000000.0f;`
  first, the local of the same value declared after the others (0x0065f200).
- [confirmed] **Two float slots swapped in one branch**: declare the pair once at the top and
  use it the other way round there (0x00596f10).
- [confirmed] **x87 operands in the other order, same instructions**: redundant parentheses on
  one product, `(a * b) + c * d` (0x005129a0), or a factor through an `f64` local
  (0x004fe0c0). Sums written out, `4.5f*s*t + v*t`, not factored (0x004fa900).
- [confirmed] **`fld eps; fcomp [slot]`**: `NuFabs(a - b) <= 1e-05f`, the inline of
  `nuinline_unk.h`, no bit mask (0x006b2650). `fldz; fstp; fld`: an inlined `NuSqrtSafe`
  (0x00665c00). `fadd st0, st0`: `r * 2.0`, not `r + r` (0x004961e0).
- [confirmed] **`fldz; fld t; fcom st(1)`, then `fld1`, one store**: `t = t < 0.0f ? 0.0f : t >
  1.0f ? 1.0f : t;` (0x006757a0). With separate constants: `f32 *s = &e->f; *s = 1.0f < *s ?
  1.0f : *s;` (0x006793f0). A `je` to the `fstp`: a new local, `f32 t = lim > dt ? dt :
  lim;` (0x006792c0).
- [confirmed] **`(f32)x` kept or spilled**: the cast inside each expression, no `f32` local
  (0x006716d0). A `qword` spill: `f32 a = f(); f32 b = f(); if (a > b)` (0x0066c2c0).
- [confirmed] **`and reg, 0x7fffffff` on a slot** is `NuFabs`; an extra `push ecx` around it is
  a helper with its own `f32` result (0x00511b40, 0x005f95d0).
- [confirmed] **Sums or a maximum in adjacent slots**: one `nuvec_s`, not three floats
  (0x005b1ec0). A position moved within an object: assign the `nuvec_s`, then `= 0.0f`
  (0x00413cf0).
- [confirmed] **Sine and cosine calls**: `NuSinApprox(a)` written out at every use, no `s`/`c`
  locals (0x0071da70). `/GS` orders buffers by type, not by declaration (0x0052bec0).
- [confirmed] **A value kept in st0 over a join**: `f32 t = c ? NuFmin(x, a) : a; a = t;`
  (0x004e3060).
- [confirmed] **A frame 4 bytes too big**: put the struct or out-parameter in its own `{ }`
  block with the code that uses it, so it shares a slot (0x005f3160, 0x006f3d80).
- [likely] **Only the slots of 16-byte aligned vectors differ**: try `NUVEC` against `NUVEC4`
  for each; the order of the declarations does nothing (0x00733bf0, 83% to 99.6%).
- [confirmed] **Slots of two loops differ**: `angle` and `radius` declared once at the top, not
  per loop; `n / 2` written out in each condition (0x0071bbf0).
- [likely] **A ternary's spill in the wrong slot**: write it into the sum, `y + (c ? a : b)`,
  no local (0x004eebe0).
- [likely] **An argument slot reused for a temporary**: give the parameter its real type, no
  `void *self` with a cast into a local (0x00413470).
- [confirmed] **Locals in each other's slots, the rest exact.** Use counts decide. One local for a
  value and what is computed from it, `fraction = min.y - floor; if (fraction < hover)
  fraction = 1;` (0x005bf600). One running total for two sums in a row, `total = 0;` between
  (0x00592080). One local at the top shared by the branches (0x0049b440, 0x004de8f0). Or the
  reverse: `f32 dot`, `f32 angle` per block instead of one reused (0x00724140, 78.1 to 94.8).
- [confirmed] **A flag one reference short**: `if (A) f = 1; else if (B) f = 1;` compiles like
  `if (A || B) f = 1;` and counts more (0x005bf600).
- [confirmed] **A slot of 4 bytes missing, a later `fld`/`fadd` pair swapped**: a second pointer or
  index local for the second loop, not the first one's again (0x00443f20).
- [confirmed] **Temporaries of a packed colour in the wrong slots, frame over 0x80**: the order of
  the `|` operands (0x00724140).

- [confirmed] **Frame 4 short, a local in a parameter's dead home slot**:
  `T *&obj = (T *&)param;` (0x005dd240).
- [confirmed] **Vectors at function scope**, shared by sibling blocks, give the frame
  (0x00602830).

## inlined code

- [confirmed] **Code with its own null test, pool or copy loop inside**: a real function of
  the file; call it, with constant arguments too (0x007a0020, 0x00513240, 0x00598eb0). The
  difference may be in that function (0x0079f030).
- [confirmed] **Stores and a struct argument that settle among the pushes; a 0 kept in `ebx`**: a
  `static __inline` helper that builds the arguments and calls, used in each branch
  (0x0061d8d0, 0x006f4a80). A packet writer returns its packet, `return p;` (0x006eb650).
- [confirmed] **`call; pop ecx; ret` where ours is a `jmp`**: the forwarder has a second, unused
  parameter (0x00495d20).
- [confirmed] **A constructor inline at one `new`, called at another**: a second
  `__forceinline` overload for that one (0x0079e570).
- [confirmed] **Constants in the wrong registers around a call to Windows**: call the real
  import (`InitializeCriticalSection`), not an `extern` function pointer (0x0053a170). A
  placeholder class on an object the file knows: make it a method of the real one (0x00539290).
- [confirmed] **A repeated check and store**: a `static __inline` setter `(obj, slot, v)`
  (0x00423780). A getter with its own null check (0x00621e10).
- [confirmed] **Two argument `mov`s swapped before a call to a `static`**: the callee's
  parameters are in the other order; swap them there and at every caller (0x0062b6e0).
- [confirmed] **`esi` and `edi` swapped in a loop over a bit mask**: `static __inline` helpers
  `(u32 *mask, i32 i)` to set and clear (0x0040f480). A byte local with a dword slot of its
  own: a `__forceinline` helper with `u8` parameters (0x0067abf0).
- [confirmed] **The same register tested twice after a guard**: a `__forceinline` helper without
  parameters that reads the global into its own local (0x00614650).
- [confirmed] **Ours inlines a small callee of the same file**: `__declspec(noinline)` on it
  (0x005f4550). Pointers in other registers before a call to a `static`: try the callee's
  parameters in another order (0x00669280).
- [likely] **A global kept in a register across a call to another file**: a `static` stand-in for
  that callee shows whether this is all that is left (0x00733bf0).
- [confirmed] **`shr; and` where ours has `test`**: `x = 0; if (c) x = helper(member);`, the helper
  returning a `u8 : 1` field (0x00673420). Two and/or pairs on one word: two bitfield views
  set by an inline setter (0x006f3d80).
- [confirmed] **`fst` reused, no argument spill**: an inline helper that takes the value as `f64`,
  called in both arms (0x00669500). `fxch`/`fst` over vertex stores: `SetXYZW(x, y, z, w)`
  per vertex (0x0052b470, 82% to 91%).
- [likely] **`fld field; mov reg, [o->ptr]; fstp`**: an inline setter `(ptr, raw)` that converts
  inside. A position with 1.0 at +0xc: `p->pos = VuVec(*src, 1.0f)` (0x004c5300).
- [confirmed] **The cursor read again after the size's `mul`**: an inline `operator new[]` with
  `*cur = align(*cur); p = *cur; *cur += sz;` (0x00737320).
- [confirmed] **A shared "pointer or 0" tail after a `switch`**: a `__forceinline` yes/no helper
  (0x00640760). A tail `jmp` that writes past the arguments: one more, unused parameter
  (0x004a72d0).
- [confirmed] **`add 1` and another increment swapped at a loop's end**: only one of the two arrays
  gets a pointer local, the other stays indexed (0x00595670).
- [confirmed] **An element pointer computed late**: read `a[i].obj` into a local and return if it
  is 0, and only then take `&a[i]` (0x005347c0).
- [confirmed] **One EH state write too many in a destructor's loop**: `throw()` on the callee's
  declaration (0x00695380).
- [confirmed] **`cmp [mem],0`, then a load of the same field**: test through `(*slot)->f`, read
  through a local `p = *slot`, taken afresh per field (0x0072c390).
- [confirmed] **A size spilled early that ours computes again after a call**: write it out from the
  source field, not from the local count (0x0072bd40).
- [confirmed] **`mov ebx,esi; cmp ebx,-1`**: `r = i | FLAG; else r = i;`, not `i |= FLAG` (0x00731950).
- [confirmed] **`+9` folds into a `lea`**: the file's own `Pop()` instead of its hand-inlined copy
  (0x007a03f0). In general: look for the helper a matched sibling already uses (0x006f8a70).
- [confirmed] **A long `||` chain with `return last;`**: one `if (x) return true;` each, the last too,
  then `return false;` (0x006beea0).
- [confirmed] **A tail `jmp` where ours has a call and `add esp`**: the locals whose address is taken
  go in their own `{ }` block, the last call after it (0x006f49e0).
- [confirmed] **`ecx` live across the pushes of a `__stdcall` call**: the callee is a member that
  ignores `this` (0x00672980, 85.7 to 95.9).
- [confirmed] **Stack slots of a `?:` value**: `y = c ? a : K + a;` instead of `if`/`else` (0x005c3310,
  90 to 98.9). `w` of vectors loaded in another order: declare the vectors at the top (0x00705850).
- [confirmed] **`fld a; fmul b` in the other order far below a float initialiser**: write that
  initialiser in two statements, `x = base; x += k * f();` instead of `x = base + k * f();`
  (0x005c3310, 98.9 to exact).
- [confirmed] **8-bit arithmetic of an inlined helper in a `u8` function**: `const i32 &r = helper();
  return r;` (0x007023a0).
- [confirmed] **A vtable store after a constructor's field stores**: those fields belong to a base
  class with its own constructor (0x007386e0).
- [confirmed] **A float's slot reused for a call's result**: `f32 *p = &x; *p = NuFloorF(x);`
  (0x00738160).
- [confirmed] **Saved fields in the wrong slots across a `memset`**: some of them are an array,
  `u32 cd[2]; u32 a, b;` (0x006323a0).
- [confirmed] **A loop pointer biased to the wrong field**: test `e->flags & 1` before copying `flags`
  into a local (0x00632480); a sub-struct pointer for a block of fields (0x00658990).
- [confirmed] **A dead second compare that ours folds away**: read the field again in it (0x00410fe0).
- [confirmed] **A compare hoisted above an `if` chain, tails merged**: the same last call written in
  every inner `else`, not once after the chain (0x004e2b10).
- [confirmed] **A value kept in `edx` across a call**: the callee's `static` body is visible; include
  its header instead of an `extern` (0x005e5a80).
- [confirmed] **Arguments computed before the first statement**: no locals, the expressions straight
  in the call (0x00564da0, 95 to 99.3).
- [confirmed] **`eax` for every load where ours rotates**: one local reused for all of them
  (0x00592eb0).
- [confirmed] **A swapped `fld`/`fadd` pair with nothing wrong near it**: the function's one-bit flag
  tests read bitfield members, not `flags & MASK`. The `test` is the same either way, the only trace
  is hundreds of lines further down. Convert every test in the function, some is not enough
  (0x00645f20). Also `v *= scale` that loads its operands the other way round (0x004c3ab0), and
  `|=`/`&=` on a flags word (0x0064d2c0, 78 to 85).
- [confirmed] **Two struct copies in a row come out interleaved**: both through one reused source
  pointer, `src = &a; p[0] = *src; src = &b; p[1] = *src;` (0x004c3ab0).
- [confirmed] **Repeated `cmp bl,N` tests where ours jump-threads them**: read the field each time, no
  local that caches it (0x005d0dd0). **Every slot 4 low**: a float whose address is taken moves from
  its block to function scope (0x005d0dd0).
- [confirmed] **A second call to the failure helper at every inlined allocation**: two `else` arms,
  one per failed test, instead of one `&&` (0x006b5000, 0x006a6350).
- [confirmed] **The shared tail sits after the first arm of an `if` chain**: `if (!get) continue; goto
  found;` in that arm, the next as its own `if`, `found:` after the last. `else if` moves the tail
  to the second arm (0x005fb430).
- [confirmed] **Both arms make the same call, registers differ**: arguments inline in each arm, no
  locals before the `if` (0x00645f20).
- [confirmed] **Flag bits from 24 up**: a bitfield gives a byte `test`; keep the mask where the
  original tests a dword (0x004aee90). `(flags >> n) & 1` counts as a bitfield (0x004f3370).
- [confirmed] **A parameter loaded late**: the function is `static __declspec(noinline)` with an
  unannotated caller below it (0x004aee90).
- [confirmed] **Two tests jump to one skip**: `if (flag || Call()) continue;` instead of two `if …
  continue` (0x005ec120, 93.2 to 99.8). Shared `goto` arms: one `if (A || B) {} else {}` that reads
  the globals again (0x004aee90).
- [confirmed] **A flag clear scheduled before the next pointer test**: load that pointer into a local
  before the clear (0x0041f700).
- [confirmed] **Slots of a branch's locals**: sibling branches share locals declared outside them, and
  `if/else` stores instead of `?:` move slots (0x0061bb10). A local that sits in two of the
  original's slots is two variables, or the loop runs on another one of yours: `lb.py why` names it
  (0x006a6620, 96.6 to 98.8).
- [confirmed] **`mov eax,1` before a bit store**: `x->bit = (a && b) ? 1 : 0` (0x00599350). `?:` on an
  argument doesn't hoist the shared push, two whole calls do (0x00599350).
- [confirmed] **A tail jump at the top**: `if (x) { f(...); } else { body }` with the address-taken
  locals inside the `else` (0x006b7880).
- [confirmed] **One swapped `fld`/`fmul` pair and nothing else**: read a struct copy's source through a
  local pointer, `position = &object->position; dest = *position;`. Each one shifts the compiler's
  expression count, two of them flipped the pair (0x006b7880).
- [confirmed] **A short tail in several arms, `fldz` before `add esp`**: one statement pair after the
  whole `if/else`. A later test's load order: test the field just stored, not the local (0x004c7390).
- [confirmed] **Closing register and operand-order near misses** (2026-12-23):
  - EAX/ECX/EDX rotation one step off: write a repeated expression out at each use
    instead of naming a local (`WORLD->f12c`, 0x0060f640; `obj->tex[layer]`, 0x00695c40).
  - a "method" whose `this` gets an unwanted ecx preference: a static function whose
    argument arrives in a register (0x006063b0, 0x005d6c10).
  - operand order in a long body: natural locals shift the symbol numbers
    (0x00577680 `movement_sq`, 0x00570c80, 0x004a36c0: one local per swap).
  - an `i16` against a `u16` flags field changes how bits are moved (0x005b4b20).
  - a global used only in its file: `static` lets its load move across stores (0x005aa170).
  - load order around a call: the callee's body has to be visible in the same file
    (`CutSceneRemapFocus` for 0x006cf430).
- [confirmed] **A register swap that is really control flow** (2026-12-23). Check the shape before the
  locals:
  - early `return 1`s against one shared return behind nested conditions (0x00465d60, 0x0045c810,
    0x006bb680).
  - an `a || b` guard as two `if`s, or its arms as separate `else if`s (0x006b5e00, 0x006aa110).
  - a wrong callee prototype: `AISysBufferAlloc` takes `i32 size`, not `u32` (0x006a6620, exact).
- [confirmed] **`this` saved around a tail-like call**: a constructor that keeps `this` over its only
  call did not see the callee's body, so the two belong in different files (0x00692960).
- [confirmed] **`fimul` against `fild; fmulp`** (2026-12-23): `* 0.5` against `* 0.5f` on an integer
  (0x0064c5d0).
- [confirmed] **`sub reg,N` before a jump table, not `add reg,-N`**: the switch operand is an inline
  getter with two returns (0x00674010).
- [confirmed] **A frame 16 bytes too big: a by-value result should share the slot of a local whose
  address was passed** (2026-12-23): the callee is a header inline, so its body has to be visible in
  the file, not `extern` (0x005e5570).
- [confirmed] **Control word and int temporaries in the dead parameter's slot**: declare the parameter
  with its real type, not `void *` plus a cast local (0x0065bed0).
- [confirmed] **Five small shapes** (2026-12-23):
  - a parameter loaded at entry where ours loads it before the loop: the function is `static`
    (no jmp thunk, one caller in the file; 0x00485540).
  - a spilled register reloaded too late inside a mixed `&&`/`||` test: the inner condition is a
    local (0x004e29d0).
  - `fld`/`fmul` order wrong far below a flags clear: two clears, not one mask (0x006050c0).
  - reload order wrong after an inner loop: the variable is declared inside the loop (0x0070c860).
  - argument pushes out of order around a ternary argument: `if`/`else` before the call
    (0x00572d90).
- [confirmed] **`add esp,4` where ours has `add esp,0xc; sub esp,8`** (2026-12-23): the statement after
  the call belongs in both arms (0x006a9e20).
- [confirmed] **A shared `return 0` in the middle**: an inline `bool` helper for the range test, with
  the success path nested (0x005f9000).
- [confirmed] **`mov cx,[m]; mov dx,cx` before two stores**: store one field in the `if`/`else`, then
  copy it to the second field after it (0x0062f070).
- [confirmed] **A `?:` argument evaluated too early** can be two whole calls in an `if`/`else`
  (0x004dbe70).
- [confirmed] **The last store of a struct copy one load too early**: a float used only in this file is
  `static` with the exe's initial value (0x0060c770).
- [confirmed] **One `fld`/`fmul` pair in a long body whose loops share a counter** (2026-12-23): give
  several loops their own `for (i32 i = 0; ...)` counter at once, also loops after the spot. One loop
  alone did not help; the last three together turned the pair (rtlCalcLights 0x0058c560).
- [confirmed] **A stub ported from saga-pc that stays far off: look for a block the twin does not have** (2026-12-23).
  Follow the parameter block's stores in the original; the fields nobody writes in our source are the
  missing code. That took 0x00586870 from 45 to 75 %, and then:
  - values kept over a call only for the last of three axes: write the three as whole expressions and
    single assignments, no shared `range` local and no loop.
  - a global float loaded again where ours keeps it on the x87 stack: `extern`, not `static`.
- [confirmed] **Our frame is a few vectors too small and all else agrees**: a local array has unused elements.
  Take its size from the twin, `NUVEC axis[8]` with three used (0x007258f0, 76 % to exact).
- [confirmed] **Two stack slots of equal reference count swapped**: a local for a global
  that an earlier statement reads twice (`const i32 area = current_area;`) swapped them back,
  far from the two variables (0x494f30).
- [confirmed] **A flag set next to a struct copy**: `saved = 1; block = *source;` and the
  reverse order give the same instructions there but other registers in the whole function
  (0x5c2250, 22 spots to exact).
