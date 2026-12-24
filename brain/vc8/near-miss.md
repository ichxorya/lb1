# the last few bytes

What closed (or clearly moved) functions that were already 85% or better. Left: what
the diff shows. Right: what the source was. All seen on the address given.

## start here: the common spots

- [likely] original loads `n` and compares the register before a loop, ours compares memory: `if (n > 0)` around the `for`.
- [confirmed] original loads a field and then `test`s the register, ours does `cmp [mem], 0`: the test went through an inline getter with its own null check (`if (e) return e->b0e; return 0;`, returning `i32` or the pointer), even right after the same check (0x00452980, 0x00445f00).
- [confirmed] a store moved across an `fld` or a constant: the global is `static` in the original (0x0047ffe0), only if no other file of `src/` declares it (`grep -rl`).
- [confirmed] pointer set up before the counter: all steps in the `for` header, `for (n = 0; n < 3; n++, i++, e++)` (0x00511010).
- [likely] extra register or stack slot on our side: one local fewer, or two locals that were one variable. On theirs: the opposite.
- [likely] registers swapped between two locals: the one with more uses wins. Declaration order, scope (inside the loop or outside), a parameter copied into a local or used directly.
- [confirmed] two flags in each other's stack slots: the tail that tests them is written the other way round (0x0046e4e0).
- [confirmed] a `push esi` later than ours: the outer `if` has its own `return 0;`, and there is one more after the last call (0x00475500).
- [confirmed] last pair of stores: an inline reset helper that takes a pointer to the pair (0x006e5060).
- [confirmed] vector code: `NuVecScaleInline(&v.x, &v.x, s)`, `NuVecSubInline`, `VuVecCopy`, `operator*`, one per line; a `VuVec` declared in its own block for each use (0x007981e0, 0x007987b0).
- [confirmed] x87 operands or an `fld`/`fmul` pair the other way round: read "Operand order" at the top of `ref/saga-pc/docs/compiler/x87.md`, then in one call try, on each float statement up to ten lines BEFORE the spot too, one loaded field or parameter copied into its own `f32` or `f64` local first. It adds no code and flips later pairs (0x0072d000, 0x005b0e00, 0x006826d0).
- [confirmed] zero stores that sit too early or late, or push another store out of place: `memset(&obj->a, 0, 12)` over the neighbours instead of `= 0` for each (0x004f6080, 0x0041de50, 0x00660250).
- [confirmed] `cmp eax, ebx` where ours has `test eax, eax`: the result went into a local that is compared again later as the known zero (0x0042ffd0).
- [confirmed] a register or stack slot kept for a result: one tail that reuses the local, `result = x; return result;` (0x0057c640); two swapped locals: `if (A || B) x = 1; else if (C) x = 1;` (0x005a39b0).
- [confirmed] pointer to an array element: `T *e = &tab[n];` with everything written through `e`, then `n++` (0x00637020); test `f->a[i].flags` first and set `c = &f->a[i]` after (0x0066ad60); flag bytes as bitfields `u8 b0 : 1` (0x0040c450).
- [confirmed] `mov cx, 0x4000; sub cx, ax` after a call: the callee returns `u16` in this file (0x005103a0); a `pop` in the middle of equal stores: they were a `for` loop (0x00514bd0).
- [confirmed] x87 pops before a jump into a body: `if (v < 0 ? (a || b) : (v > 0 && c))` (0x005a7970); a minus on the wrong constant: `x / 0.15f * -32768.0f` against `-32768.0f * (x / 0.15f)` (0x005ba620).

## constants and globals

- [confirmed] **A byte field compared with `0xff` may be `i8` compared with `-1`**: the `cmp` bytes are the
  same, the registers of every constant are not (0 kept in `ebp`, `xor ebp,ebp; cmp edi,ebp`, where
  ours uses immediates). The compares join the other `-1`s. All compares of the field together at
  0x0063a750 (one alone scored far lower), but only some at 0x0043b970 and 0x0050cc30 (the `-1` entry
  below).

- [confirmed] **`fld; fcompp` where the original has `fcomp mem`, or a store that will not
  move past a `fld`**: the `extern` float in .rdata is a literal, `0.5f` (0x005d5e80,
  0x0062fd70, 0x0063f340).
- [confirmed] **A load or store that ours moves past a global**: the file defines the
  global and the original only declared it; make it `extern` (0x005d0ab0, 0x006ab640).
  The other way round: define it `static` with its value (0x0066c3e0).
- [confirmed] **A tuning float kept on the x87 stack across a loop**: a float that only this
  function reads is a file `static` there, not `extern` (0x00449ff0). Read its value from the
  exe: the match does not check initialised data, so a wrong value still scores EXACT.
- [confirmed] **A scratch-register rotation far below a call**: pass `PLAYERS[index]` to the
  helper again instead of the cached `object` (0x0042e500).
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
  (0x0050d450), or `Player[0]`/`Player[1]` of one declared array at every use (0x004e8430, 45.9 to exact).
- [confirmed] **`mov r,[g]; mov r2,[g+4]; mov [t],r; fild [t]` where ours has `fild [g]`**: two
  neighbouring globals copied as one struct, `Size size = *(Size *)&g;` (0x006f8c00, 93.5 to 99.0; a
  `tex` local reused for both binds then closed it).
- [confirmed] **A global pointer loaded again after a store to the global beside it**: both are
  members of one struct; reach both through it, in the inlined helpers too. Then write one
  `if (...) continue;` per test instead of a `||` chain (`CustomiserSlots`: 0x00612dd0,
  0x00612340, 0x00610df0, 0x00612960).
- [confirmed] **A `double` constant that is no rounded literal** is a folded expression:
  `0.8499999940395355` is `1.0 - 0.15f` (0x0051b540).
- [confirmed] **Zero kept in a register and cleared again after an inner loop**: no accumulator
  local. Write the product at its use, `f(&m, arm * step)`; VC8 makes the running sum
  (0x005b63c0, 88.2 to 96.9).
- [confirmed] **Two constants (0 and 2) in each other's registers all the way**: a flag built in
  one `&&` chain. The original has an inline getter that returns twice, `if (p) return p->bit
  && p->q->state == 2; return 0;`. One of four sites was enough (0x00602830).
- [confirmed] **A constant or local in `ebx` where the original keeps another value, or the frame 4 too
  big, and an `i8`/`char` is tested against -1**: write one or two of those tests as `(u8)x != 0xff`
  (same bytes, one use less of the constant -1), not all: 0x0043b970 needed 2 of 5 (and clears with a
  loop, not a `memset`), 0x0050cc30 the pair in the loop. `c2trace.py registers --scratch` shows the
  `const -1` line beating or tying with the value that should win.
- [confirmed] **A byte or word compared with `0xff` / `0xffff`, registers off by one**: the field is
  signed and compared with `-1`. The `cmp` bytes are the same, but -1 is then one constant with the
  function's other `!= -1` tests and can take a register, which moves the rest (0x0063a750: -1 in ebx,
  zero to ebp; 0x00420770, 94.1 to exact). Try all compares and stores of the field together, then mixes:
  some functions want only some (above). `tools/permute.py --each signs` does it; `(i8)x == -1` in a lead
  is better written as the field's type once its other users are checked. The other way round too: an
  `i16` compared with -1 can be `u16` with `0xffff` (0x00440fd0, 70.9 to 74.2).
- [confirmed] **Two bits of one word tested, registers off**: `f & 0xa00` and `(f & 0x200) || (f & 0x800)`
  give the same test and differ in the values they hold (0x0050bcc0, 55.0 to exact; 0x004cab90).
  `tools/permute.py --each flag_tests` tries both ways.
- [confirmed] **Spellings the allocator does not see** (tried on every stub with a site, about 400): `!= 0`
  or nothing, `== 0` or `!x`, `0` or `0.0f` or `NULL` in a store, `~0` or `-1`, `x != 0` for a truth value.
  A `u` suffix or an integer compare of pointers changed three functions each.

## stores

- [confirmed] **A float-to-`u16` result added with no `movzx`, the field an `i16`**:
  `*(u16 *)&o->f = (u16)(x) + o2->g;` (0x004758e0).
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
  `if (!pos) return e;`, `o->slot = -1;`, `h.scene = p;`, `k = 2;`). The copies merge again but
  count twice in the register priorities (0x0045fdf0, 0x005aa370, 0x00615490, 0x00637200, 0x0073b110,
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
- [confirmed] **A register loaded with 1 before a constructor's zero stores**: write a store of 1
  first, then the zeros, then the other 1s (0x00524d00).

- [likely] **The zero register is lost early, cause far below**: a compound test in the `if`,
  no flag local (0x004c7390).
- [likely] **Stores before a COM call in another order**: the real `IDirect3DDevice9` from
  `<d3d9.h>`, not a stand-in (0x00595ba0).
- [likely] **`fld`/`fadd` pairs flipped far below some flag stores**: bitfield stores, not one
  mask expression (0x005cc3e0).

## loads
- [confirmed] **One `i*4` offset shared by `Player[i]` and a field array of a global struct, ours walks a
  pointer**: declare the global with its real struct type (not `extern u32` and a cast) and read
  `Player[i]` at every use; either alone does nothing (0x0064d2c0, 98.7 to exact).
- [confirmed] **`movzx dx,al; movzx ebp,dx`, then `push ebp` with no extension**: the variable is a plain
  `i16` everywhere, callee included; `i32` with casts adds a third `movzx` (0x0045c1d0).
- [confirmed] **`movsx ebx,ax` before a call, `add ebx,-1` after it**: `u32 n = p->count;` (an `i16`) before
  the call, then `f() % (n - 1)`; `count - 1` gives `sub` (0x00666a30).
- [confirmed] **A flock function far off**: every access as `f->creatures[i].field`, vectors as `nuvec_s`
  through the `NuVec*Inline` helpers, `i32` counters against a `u16` count (0x00666a30, 86 to 97.6).
- [confirmed] **Struct copy as load/load/store pairs where ours is strictly load/store**: `if {..} else
  {..}`, not `if {..; continue;}`; the source pointer was set in another block (0x006f3fe0).
- [confirmed] **A local passed by address: the original keeps it in `eax` and stores it right before the
  call**: copy it (`i32 face = corner;`), pass `&face`, index with `corner` (0x00702e00, 92.9 to exact).
- [confirmed] **Two zero stores to a local struct, each with its own `xor`**: the struct is a by-value
  copy (inlined helper's parameter, or `T key = init;`), not the filled one (0x007a46d0).
- [confirmed] **`lea ebp,[edi+0x10]` above a `switch`, used once after it, ours sinks it**: a single-use
  address is sunk, so it had a second use folded into another operand (the `switch` read the next array
  through it, 0x0052c230).
- [confirmed] **`mov ebp,20` for a `div`, then the register stored, ours stores the immediate**: the `% 20`
  came first, `u32 next = (k + 1) % 20;` in front of the store and used twice (0x0052c230).
- [confirmed] **A mask of a value just proved 0 kept, ours folds it**: `if (x != 0) {..} if (x == 0) {..}`,
  not `else`. `xor edx,edx; mov dh,bh; mov dl,[p]`: do the `or` inside the loop that uses it (0x006d4c20).
- [confirmed] **Two scratch registers swapped before a call**: a `VARIPTR` passed by value from a
  local, not a `u32` (0x00736e20).
- [confirmed] **`ecx` reloaded, or not, after a call**: VC8 keeps `ecx` across a same-file callee it
  has seen leave it alone. A reload where the callee is in the same file = that callee is `inline`
  or an in-class member (0x005ebf50, 0x006b8ed0).
- [confirmed] **Old values kept on the x87 stack and read after stores through a pointer**: separate
  file `static`s, not `extern`s or one struct, so VC8 knows the pointer can't alias them
  (0x0071e2d0). The other way round (retail loads again after a store to the neighbour) is the
  one-struct card above.
- [confirmed] **`step + *acc` operand order set by a parameter**: a parameter's position sets its
  symbol number; try other positions (0x0071e2d0).
- [confirmed] **`mov cl, [p+off]; shr cl, 2; and cl, 1`**: a test of a one-bit `u8` bitfield
  member; `& 4` on the byte gives `test byte` (0x004fe0c0).
- [confirmed] **An "unused" argument beside a 32-bit mask, `xor eax,eax; or eax,ecx` in the
  tests**: one `u64` mask tested against constants above bit 32 (0x004fcca0).
- [confirmed] **`sete cl; test cl,cl; mov [byte],cl`, the stored flag tested from the register**:
  `i32 same = a == b;` and `if (!(u8_field = same))`; a `bool` field or storing first and testing
  the field does not give it (0x00708160).
- [confirmed] **The buffer end loaded before the start pointer is copied to its register**:
  `VARIPTR *cursor = &buffer_cursor; VARIPTR *limit = &buffer_end;`, then
  `room = limit->addr - cursor->addr` and `data = cursor->void_ptr` (0x007a3550).

- [confirmed] **Two `add esp` in straight-line code**: an `if`/`else` whose arms make the same call; the
  branch left no code (0x006ec180, kept a stub: nothing confirms the condition). See "Argument pops" in
  `ref/saga-pc/docs/compiler/calls-and-hooks.md`.
- [confirmed] **A shared tail and `ret` in the middle, the big arm behind them jumping back**: test a
  second time a local the first `if` set: `light = 0; if (c) {..} else { light = v; .. } if (light != 0)
  { big } else { defaults }`. VC8 threads the test away; the block order stays (0x006ec540). See "Block
  layout" in `ref/saga-pc/docs/compiler/control-flow.md`.

- [confirmed] **`mov cx,[m]; mov dx,cx` where ours has two `movzx`**: the field is an `i16` wrapped in a
  struct whose inline `operator=` copies it and returns `*this` (`void` or a `u16` field fails),
  written `a = src; b = a;` (0x0062f070).
- [confirmed] **`movsx`/`movzx` on a pushed `i16`/`i8` field**: the callee's parameter is `i32`; fix
  its declaration, not the call (`FUN_005d50f0`, 0x004ed2d0).

- [confirmed] **Same instructions, registers shifted from a "value or default" on**: write it as one
  `x = a != -1 && t[a] != 0 ? a : b;`, not a local set by an `if` (0x004a84c0).

- [confirmed] **A global loaded again after an `if` where ours keeps it in a register across the
  join**: write the call in each arm, `if (n >= 4) f(4.0f); else f((f32)n);`, not
  `f(n >= 4 ? 4.0f : (f32)n)` (0x00499d70).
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
- [confirmed] **A mode variable without its own register beside the constant 0; a call merged or a
  field loaded once**: no pointer local, flags local or helper; write the whole chain,
  `g->victim->field`, at every use (0x00478330 with `mode = 0` at the top, 0x00601fe0).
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
- [confirmed] **A pointer set early loses its register to a loop temporary**: keep the early local and copy
  it to a second one right before the loop (0x006e6920, 64.0 to 97.6).
- [confirmed] **A counted loop whose `jle` also skips the final `mov [global],reg`**: the global is the
  counter, `g = 0; for (..) g++;` (0x0066b400).
- [confirmed] **A box test where only the max tests load the extent before the centre**: read the centre
  through `nuvec_s *center` there, the full path in the min tests (0x0066b400).
- [confirmed] **A loop counter's `sub` in the wrong place, and moving it swaps two registers**: the sum in a
  local, then the counter steps, then `size += level_size;` (0x006e6490).
- [confirmed] **`add esp` and a store swapped in a shared `switch` arm**: one identical body per `case`
  label (0x0052c230).
- [confirmed] **A later branch's pointer in the wrong register**: that branch declares its own block-scoped
  local, the earlier one stays at function scope (0x00663fb0).
- [confirmed] **A cast pointer tested before it is stored**: write the cast expression out in the
  early-out tests and assign the local only after them (0x005cb1f0).
- [confirmed] **A compare hoisted above a run of plane stores**: one row pointer per plane
  (`f32 *p3 = planes[3];`), all declared before the stores (0x00736e20).
- [confirmed] **A block both arms share is hoisted**: the separate global may really be a member of
  the neighbouring struct; use the member in both arms (0x00509a70).
- [confirmed] **A swapped operand pair that needs more entries**: `permute.py --each entries`
  finds the local that adds them (`f32 right = hi.x; d.x = right - lo.x;`, 0x00515860).
- [confirmed] **Two derived-pointer setup stores swapped before a loop**: they are set up in reverse
  order of first use in the body; move the `&tab[i]` declaration below or above the other
  indexed access (0x005081e0).
- [confirmed] **Constant stores of a vector hoisted out of a loop in retail only**: assign it through
  a local temporary member by member (`t_.x = ..; d.x = t_.x;`); `VuVecMake` plus `VuVecCopy`
  does not hoist (0x00797cb0).
- [confirmed] **An `else` block laid out far below a second test**: `x = NULL; if (a && !f(a)) x = a;
  else flag = 0; if (x) {...}`, not an `else if` chain; VC8 threads the second test
  (0x006158f0).

- [confirmed] **Two counters in the original, one down and one up**: the source has one,
  `while (rev != 0) { i = 12 - rev; ..; rev--; }`; VC8 derives the other and tests it. Two
  hand-written counters never match (0x00673610).
- [confirmed] **A loop's x87 values loaded in another order**: local `const VuVec &` references to the
  globals, declared in the order of the loads (0x0051a1e0).
- [confirmed] **A scratch register swapped around a count that is always the same**: an inlined joint
  range, `first = 0; if (first != 0) .. else joints = obj->f168; joints -= first;`, keeps the count a
  variable; the ternary without the subtraction does not (0x0072ee60).
- [confirmed] **Registers off all through a subtract-while-it-fits loop**: assign the reloaded field
  inside the condition, `while (n - (s = tab[t].score) >= 0) { ++c[t]; n -= s; }` (0x0048de90).
- [confirmed] **eax/ecx/edx rotated one off from the first `lea` on**: an early return that repeats
  the function's last lines, `if (p == 0) { s.failed = 1; return 0; }`, instead of nesting the body
  in `if (p != 0)`. VC8 merges the two tails, but the removed copy had taken a scratch register
  (0x00534180).
- [confirmed] **`test 3` with the index in a lower register**: `(f & 1) || (f & 2)`, not
  `(f & 3) != 0` (0x004cab90).
- [confirmed] **`mov dl,1; test [m],dl` where ours has `test [m],1`**: the source tests the flag
  twice and VC8 merges the tests late: `while (p && !(p->f & 1)) {...} if (p && (p->f & 1))
  return p;` (0x00461f70).
- [confirmed] **`add eax, -N` in ours, `sub eax, N` as a `switch` bias in the original**: switch on an
  inline getter written `if (c) return x; return K;`, not on a local or a `?:` (0x00674010).
- [confirmed] **The `return 0` block placed elsewhere**: one `if (..) return 0;` for each half of an
  `a || b` test (0x006723e0, 0x00610df0).
- [confirmed] **A dead `test reg, reg` with no jump**: two arms that each end in the same early exit,
  `if (n == 0) { if (!(t > 1.0f)) return; } else { if (!(t > 1.0f)) return; }` (0x00508e60).
- [confirmed] **What reads as x87 scheduling, an `fld1` that looks early, then `fcom` and a later
  `fxch`**: our constant may be wrong. Track which value is in `st(0)` at each `fcom` (0x00510a90,
  2.0f for 1.0f; `puzzle` called it "x87 only").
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

- [confirmed] **Ours threads every later test past the original's, from the top of the function on**: two
  locals start from one global and ours copies the first (`picked = entry;`). Read the global twice
  (`entry = g; picked = g;`), as saga-pc's twin does: 58 -> 84 in one edit (0x004eef50).
- [confirmed] **A pointer or counter loaded above the `if`, used in both arms**: the statement stands
  inside both arms and VC8 hoists the common part. `++level` before the `if` keeps the loads below (0x004eef50).
- [confirmed] **A literal float kept on the x87 stack over several blocks, the original loads it each
  time**: it is a named `static const f32` there (0x004eef50).
- [confirmed] **A jump past a later test, or one `je` shared by two tests**: VC8 threads a value it
  knows into a later test, so write the test once and set the value on the earlier path.
  `if (w == 0) w = 0; else w = 1;` falling into the next `case`'s `(u16)w != 0`, not `w = w != 0`
  (0x00528060). `if (b > 1) reverse = 1; else if (b < 0) reverse = 0;` then one `if (reverse)`
  (0x006cf820). `lea` in each arm, then one `mov`: a nested ternary initialiser (0x00439bf0).
  A found path in a loop with its own cleanup and `return` (0x006b3ba0).
- [confirmed] **Ours pushes a shared argument (`push -1`) once above a branch, retail in each arm
  with its own `call`**: not two calls. Set the differing argument's local in the arms (`x = -1;`)
  and write one call after the `if`; VC8 copies the call back into both arms (0x00649250,
  0x00649410).

## stack slots and x87
- [confirmed] **A field reloaded (`fmul [edx]`) where ours reuses the local that was stored into it**: the
  local was overwritten in between, one variable for the old and the new value (`x = v[0] * k; v[0] = x;
  ... x = a * x - b * v[1]; v[1] = b * v[0] + ...`), seen as two values in one stack slot. Joining the
  variables alone did nothing: `v[0] *= k; f32 x = v[0];` had to become the form above (0x005c4740).
- [confirmed] **The original keeps the address of a field (`lea ebp,[esi+eax+0x62]`), ours the index**: read
  the field in two ways in the same chain, some tests through a pointer and some as `items[i].type`; the
  index then loses its register (89 -> 96.5). Cross the ways per test, a byte local included; "all the
  same" never does it (0x004e8190). A global that only this file uses was the rest: `static`.
- [confirmed] **`movsx` where ours has `movzx` or none before a push**: test the callee with an `i32`
  parameter: if it still matches, its prototype was wrong (0x005d50f0, for 0x004e8190).
- [confirmed] **A local kept on the x87 stack that the original reloads from its slot**: recount the slot
  after every `push`; it was another local of the same formula (`1 / limit`, not `1 / quarter`,
  91 -> exact, 0x004bd970). saga-pc's twin had it right: compare which variable, not only the shape.
- [confirmed] **A slot offset that looks wrong can be a wrong variable**: allow for arguments still
  on the stack at each load before blaming the frame (0x00425ed0, a local re-read where ours
  read a matrix field).
- [confirmed] **Only x87 stack depths differ**: follow the original's stack by hand; the formula
  itself may be wrong, not its spelling (0x0079f210).
- [confirmed] **An EXACT helper can still read a table one element off** (`tab[n]; n--` against
  `n--; tab[n]`); in the caller that inlines it the sign is a misplaced `add esp` (0x00709550).
- [confirmed] **`fstp t; fld t; fst v; fstp [field]`, ours the field first or one store short**: the sum
  is an `f64` local written to both, `f64 t = p->x + dt; v = t; p->x = t;`, with `v` the function-level
  variable that is reused further down (0x006381c0; chains, `f32 t` and inline helpers all miss).
- [likely] **A float stored twice, `fstp t; fld t; fstp v`**: a scale of one as a named constant,
  `v = (f32)((f32)(x * 0.5) * kScale);` with `static const f32 kScale = 1.0f;` (0x00713f50).
- [confirmed] **Frame 12 short, scratch registers one turn off**: a local pointer array filled by
  index and never read (`T *a[3]; a[i] = p;`), a leftover in the source (0x005081e0).
- [confirmed] **A constant scratch-register shift with no instruction missing**: two causes that emit
  nothing themselves. A state global updated and then tested again in a second `if` chain (VC8 threads
  the two chains, 0x00641450); a byte-fill `do { p[n] = 0; } while (++n < 512);` that becomes `memset`
  with the address in eax (0x00523750; the `for` form inlines differently).
- [confirmed] **A sort loop's registers and a list offset off by 4**: the same store in both arms,
  `if (c == 8) out[k++] = v; else if (..) { ..; out[k++] = v; }`, not one shared store (0x004a6580).
- [confirmed] **Base and index swapped in an address far below a flag test**: test named bitfields
  (`!e->visible || e->collected`), not `state & 4` (0x00633ef0, still a STUB for another reason).
- [confirmed] **`edi`/`ebx` swapped between two locals far above an `if`/`else`**: one `return r;`
  after it, not a `return` in each arm (0x00737780).
- [confirmed] **Frame 4 short, temporaries in the parameter's home slot, and a `void *vp` cast into a
  local**: give the parameter its real type and drop the local (0x0065bed0).
- [confirmed] **Frame 4 short, temporaries in a dead parameter's home slot**: c2 lends the slot only if a
  read of the parameter that is not an argument dominates the exit, so an early `return` before that
  read is missing, even one c2 deletes (`if (header == 0) return;` after an inlined alloc that read
  through `header` leaves no code; 0x005d7a10).
- [confirmed] **A parameter's home slot lent to temporaries in ours only**: cast it
  (`T *c = (T *)p;`) after the first early return, not at the top (0x0061ce10).
- [confirmed] **A large frame with several matrix users**: declare the matrices once at the top of
  the function and reuse them in the later blocks (0x006137e0, 68.4 to 85.4).
- [confirmed] **Frame too big with address-taken temporaries**: give each section its own block
  with its own locals, so they share stack slots (0x0052c230).
- [confirmed] **One product by the float result, the next by a double copy of it** (`fld st0;
  fmul [x]`, then `fld [y]; fmul st1`): `d.x *= Sq(t); f64 k = Sq(t); d.y *= k; d.z *= k;`
  (0x006b02a0).

- [confirmed] **`add esp,0xc` after a join where ours has `add esp,0x14; sub esp,8`**: the call after the
  `if`/`else` is written at the end of both arms (0x005f0720).
- [confirmed] **Two vectors of equal size in swapped stack slots**: swap the operands of the last dot
  product, `diff.x * rot.x + diff.z * rot.z` (0x005f2270).
- [confirmed] **Stack slots and register copies off around repeated sine or cosine**: write
  `NuSinApprox(..)` out at every use, no local for the result; VC8 merges the calls itself. An operand
  pair still swapped: a local for the integer angle only (0x00567390, 0x00566770).
- [confirmed] **`fimul [m]` in the original, `fild; fmulp` in ours, on a colour byte**: put the channel
  in an `f32` local first, `f32 fb = (f32)(colour & 0xff); x = (u32)(fb * 0.5);` (0x0064c5d0). Why:
  `ref/saga-pc/docs/compiler/x87.md` ("Integer operands: `fimul`, `fiadd`, `fidivr`").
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
  1.0f ? 1.0f : t;` (0x006757a0). `fst [slot]; fldz; fcom st(1)`, a clamp kept in registers where
  ours compares memory: a self-assigned ternary on a copy, `f32 t = d; t = t < 0.0f ? 0.0f : t;`,
  not an `if` or a helper (0x0071a030). With separate constants: `f32 *s = &e->f; *s = 1.0f < *s ?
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
  (0x00602830). The same for a load moved above a vector store (0x00439850).

## inlined code
- [confirmed] **Two registers swapped around one `memset`**: the source wrote it in two nested
  else arms; they merge after register allocation, so both uses count for the pointer's
  priority (0x0052e2d0).
- [confirmed] **Two spilled locals reloaded in the other order after a loop**: test the
  reference parameter itself, not its local copy (0x006be8e0).

- [confirmed] **A vector assignment copied with `fld`/`fstp` while construction uses `mov`**: the class
  has its own member-wise `operator=` (0x0051b900).
- [confirmed] **A guarded function static that loads a pooled constant at run time**: its initialiser
  passes through an inline, `static f32 w = AtRunTime(0.7f);` (0x0051b900), or through a local,
  `f32 scale = 0.5f; static f32 sc = scale * 0.75f;` (0x00673610).
- [confirmed] **A bump allocator's result**: store the aligned value to `alloc.current`, read it back
  as the result, then `current += size` (0x00692a50).
- [confirmed] **A loop unrolled in one function and rolled where another does the same work**: the
  unrolled neighbour is one plain function, `for (i = 0; i < 2; i++, r++)` with a stepped element
  pointer. VC8 unrolls it in its own body and inlines the rolled loop into later callers in the
  file, so call it instead of writing a helper (0x0064eea0; 0x0064ef10, 80.6 to 98.2).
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
- [confirmed] **A value kept in `eax` across a call to an empty function** (`ret` only):
  `static void FUN_x(...) {}` in the calling file; variadic, so it is not inlined and the call
  stays (0x00534180). Only where the original really calls it, and a comment on the stand-in says
  which function it stands for and why.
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
- [confirmed] **An argument loaded again after a call, scratch registers rotated**: assign it to
  the same local again (`data = p->next;`), not the expression in the call (0x00721a80).
- [confirmed] **A spelling can lower the score and be right**: check "stack operands off" before
  calling it a dead end (0x00721a80: 73.8 to 62.4, 38 to 22 off; exact with the reload).
- [confirmed] **A flags argument chosen between two constants**: assign the local with `if`/`else`,
  then pass it (0x00572d90).
- [confirmed] **A swapped `fld`/`fadd` pair with nothing wrong near it**: the function's one-bit flag
  tests read bitfield members, not `flags & MASK`. The `test` is the same either way, the only trace
  is hundreds of lines further down. Convert every test in the function, some is not enough
  (0x00645f20). Also `v *= scale` that loads its operands the other way round (0x004c3ab0), and
  `|=`/`&=` on a flags word (0x0064d2c0, 78 to 85).
- [confirmed] **Two struct copies in a row come out interleaved**: both through one reused source
  pointer, `src = &a; p[0] = *src; src = &b; p[1] = *src;` (0x004c3ab0).
- [confirmed] **Repeated `cmp bl,N` tests where ours jump-threads them**: read the field each time, no
  local that caches it (0x005d0dd0). A one-bit flag tested twice (`shr dl,2; and edx,1;
  je`, then `test dx,dx`) is a `u16 x : 1` member read at both tests; a local or a mask threads
  (0x005abf70). **Every slot 4 low**: a float whose address is taken moves from
  its block to function scope (0x005d0dd0).
- [confirmed] **A second call to the failure helper at every inlined allocation**: two `else` arms,
  one per failed test, instead of one `&&` (0x006b5000, 0x006a6350).
- [confirmed] **The shared tail sits after the first arm of an `if` chain**: `if (!get) continue; goto
  found;` in that arm, the next as its own `if`, `found:` after the last. `else if` moves the tail
  to the second arm (0x005fb430).
- [confirmed] **Registers differ far from any other difference**: the same statement ends both arms;
  write it once after the `if` (0x0061e550, 85.4 to 99.7).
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
- [confirmed] **`spell.py` prints `STILL A CALL`**: plain `inline` was not enough, write the helper
  `__forceinline`, as its matched callers may already do (0x005354c0).
- [confirmed] **`xor eax, eax; push eax; push eax` where ours has `push 0` twice**: `int a[2];
  memset(a, 0, sizeof a);`, then pass `a[0], a[1]` (0x00534ff0).
- [confirmed] **A value loaded and masked in a register with no null test, ours tests the field
  pointer**: an inline getter that takes the owning object and null-checks that,
  `if (obj != NULL) return obj->data->f4 & 0x204; return 0;`. The caller knows the object is not
  null, so the test folds away and the masked value stays (0x00445230).
- [confirmed] **A pointer field loaded again after a float store to the same object**: store through
  a local, `nuvec_s *d = &o->pos; d->x = ...; d->y = ...` (0x00446470).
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
  - a guard that returns the function's own final value as `if { } else { rest }` with one shared
    `return` (0x00459330).
  - a wrong callee prototype: `AISysBufferAlloc` takes `i32 size`, not `u32` (0x006a6620, exact).
- [confirmed] **`this` saved around a tail-like call**: a constructor that keeps `this` over its only
  call did not rely on the callee's body (0x00692960). The callee may be `inline` in the same file,
  so this alone is no evidence for a file boundary (0x005ebf50, 0x006b8ed0).
- [confirmed] **`fimul` against `fild; fmulp`** (2026-12-23): `* 0.5` against `* 0.5f` on an integer
  (0x0064c5d0).
- [confirmed] **`sub reg,N` before a jump table, not `add reg,-N`**: the switch operand is an inline
  getter with two returns (0x00674010).
- [confirmed] **A frame 16 bytes too big: a by-value result should share the slot of a local whose
  address was passed** (2026-12-23): the callee is a header inline, so its body has to be visible in
  the file, not `extern` (0x005e5570).
- [confirmed] **Control word and int temporaries in the dead parameter's slot**: declare the parameter
  with its real type, not `void *` plus a cast local (0x0065bed0).
- [confirmed] **The callee's body has to be visible: check this first when the twin is exact and our
  statements are the same** (2026-12-23). VC8 uses what it knows about a function defined in the same
  file: whether it keeps `&local`, and which registers it leaves alone.
  - `&local` passed to a callee: with every callee that takes it defined in the file, a load of the local
    is no longer moved up above a branch. NuHGobjEvalDwa (0x00713250) went from 62.9% to exact with
    stand-ins (real bodies) for NuAnimDataCalcTime and NuAnimCurveCalcVal2 in its file; one of the two was
    not enough.
  - the empty hook 0x006fceb0 as `extern` costs registers over the whole function: 0x0073b470 went from
    50.0% to 86.4% with the static empty `NuErrorUnk006fceb0(...)` and its `Unk_HookUser_` in the file.
  - the same for a global only two functions use: check its users in the exe (`objdump | grep`), not in
    `src/`, where stand-ins read it too. The material pool (0x029f189c, 0x029ee864) looked shared by five
    files and is private to two functions; together in one file with `static` both match (0x007349e0,
    0x00727b60). A constant such as 0x00945620 is `static f32 x = 16.0f;` (0x0050a9f0).
  - moving a function must keep both files one run of addresses, or `make check` says `LAYOUT` (`make match`
    does not). Move everything between it and the other file along (0x006ef210 to 0x006ef800 for
    0x006f5b20), or write a stand-in. 0x00738510 matched once nuqfnt_unk.cpp was
    merged into unk_00734e80.cpp.
  - [confirmed] **Count the stand-ins**: when a file has several "lives in X.cpp" stand-ins, X and it are one
    unit. Merging four files into move_unk.cpp (saga-pc has them as one move.cpp) removed 22 stand-ins and
    ten keep-alive shims, and matched 0x004b8940, MovePlayer_NETWORK (0x004d5290) and Move_JEDI (0x004d8b60)
    without a change to their statements.
  - [confirmed] **Try the two halves together**: 0x006fb1e0 needed its globals `static` and the twin's
    stores through the global (`NuDebrisCurrentPacket->x = ...`, no local pointer). Alone each one looked
    useless (90.6 and 83.8), together they match. Retry the twin's text after every change of `static`.
  - [confirmed] **A field address kept in a register** (`lea edx,[eax+0x78]` or `mov ecx,eax; add eax,4`, then
    every access through it) means two names for one pointer, not a `T **link`. In 0x00656040 the unlink uses
    `free_head` and the insert uses `node = free_head`; in 0x00732220 `node = g_free` and then
    `g_free->next`. With one name for both VC8 folds the address into each access.
  - [confirmed] A global kept in a register over a store through a pointer is `static` (0x00732220: `[0x29f1884]`
    in the texture loops, 77.7 to 87.1). Kept over a call, the callee's body was visible too: the empty
    0x006fcec0 as a static took it to 93.5. Two globals of one list can differ: its free list is `static`,
    its head `extern`.
  - [confirmed] 0x0073a000: the twin's body scored 87.0 with locals in the inner blocks and 97.7 with the
    vectors and arrays at function scope: a frame that is short by whole locals means shared slots.
    `test` + `setg` on a flag byte is `(x & 0x20) > 0` with `x` a signed char.
  - A body that becomes visible can also turn operands around in a matched function: it shifts the
    expression numbering. Redundant parentheses shift it back (three pairs in 0x004ceac0 and 0x004d1100);
    `tools/c2trace.py operands` says by how much, `tools/permute.py --each entries` finds the places.
  - To test it: put `__declspec(noinline) T callee(...) { ... }` with a dummy body above the stub. A jump
    of several points is a lead; under two points is usually chance.
- [confirmed] **A register parameter narrowed into a bit-field**: `and eax,0xff; mov ebx,eax; shl ebx,4`
  is a store to a *signed* `i16 : 8` bit-field. With `u16 : 8` VC8 reads one byte of the parameter and
  passes it on the stack; with a hand-written mask and shift the registers swap (0x00727b60).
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
- [confirmed] **95 to 99 with several unrelated spots left and a saga-pc twin**: port the whole twin again with
  real struct types and full member paths, in place of raw offsets and cached locals (0x00409a20, exact on the
  first compile after piecemeal spellings had failed).
- [confirmed] **Two register arguments load in the wrong order**: check the static callee's parameter order
  against its twin (0x004c6ae0 calling 0x004c69f0).
- [confirmed] **A shared tail kept in the wrong arm of a long `if` chain**: the chain was an inlined helper with
  early returns (0x0051d280).
