# loops and switch

saga-pc's notes on the same compiler: [`control-flow.md`](https://github.com/opensagadev/saga-pc/blob/main/docs/compiler/control-flow.md) (local copy under `ref/saga-pc/docs/compiler/`).

Loop guards, rotation, unrolling, search loops, and switch/case lowering.

- [confirmed] **A twin's extra guard before a `for`** (`if (first && 0 < count) for (i = 0;
  i < count; ...)`) can cost a callee-saved register. If only the original saves `ebx`,
  drop the `0 < count` part (0x46ea00, 57.8% to exact).
- [confirmed] **A loop guard read straight from memory** (`cmp [count]`) means no explicit
  `count > 0` check before the `for`.
- [confirmed] **An explicit `argc > 0` check** loads argc into a register first
  (`mov reg, [argc]; cmp; jle`); a plain `for` guard compares from memory.
- [confirmed] **`while (n--)` vs `for (; n != 0; n--)`**, and `count > bitcount` vs
  `bitcount < count`, compile differently.
- [confirmed] **`for (i = 0; i != N; i++)` over a global array** gives `cmp esi, addr; jne`.
- [confirmed] **`case 0: break; case 1: break;`** gives the `sub eax, 0; je` chain;
  merged labels give a range check.
- [confirmed] **A constant 8-iteration inner loop is fully unrolled** (`CRC_Init`).
- [confirmed] **A search whose miss returns directly** is
  `for (...) if (c) goto found; return; found:`.
- [confirmed] **`mov eax, [x]; sub eax, N; jne` around one body** is a `switch` with a second
  case that does nothing but isn't empty: `case 5: return;` (0x705460) or a call that inlines
  to nothing (0x6feed0). One case alone, or `case 5: break;`, gives `cmp [x], N`.
- [confirmed] **Jump-table switches can match**: write the case bodies in jump-target
  address order.
- [confirmed] **Progress-bit loops** that matched four times:
  `if (!p) return; Clear(NULL, p); for (...; i++, obj++) { if (i >= N) break;
  i32 word = i / 32; u32 bit = 1 << (i & 31); ... }`; use `i % 32` where the
  original has `and 0x8000001f; jns`.
- [confirmed] **`i != n` as a loop condition** gives `jne`.
- [confirmed] **`case 0: return;`** gives the `sub eax, 0; je` chain; an explicit
  `return 0` per case keeps separate tails.
- [confirmed] **`goto next` at the loop end** reproduces an out-of-line "found" block
  jumping to the outer loop's increment.
- [confirmed] **A search loop VC8 rotates** (header duplicated) matches as
  `do { ... } while (loc != NULL)`.
- [confirmed] **`T *p = base; for (...; i++, p++)`** folds counter and pointer into one
  register; `&Obj[i]` in the loop does not.
- [confirmed] **`do { p--; a = p->x; n--; if (a) ... } while (n != 0)`** puts the
  decrement before the test (SaveSceneObjectAnimTFactors).
- [confirmed] **`&save[i]` indexing** matched where `save++` did not (GizSpinner_ResetAll).
- [confirmed] **Inlined find-index loop** (`cmp eax, -1; jne` after it): `found = -1;
  for (...) if (...) { found = i; break; } if (found == -1) return X;`.
- [confirmed] **Unrolled vs loop is per function**: RotateTerrain's 4 vertices matched
  written out (a loop changed the first/last vertex's x87 order), while
  DeRotateTerrain matched as a loop; terrainpickupinit's bounds loop only
  matched fully unrolled. Try both (terrain.c).
- [confirmed] **`for (i < 128) a[i] = -1` is `rep stosd`; `memset(a, 0xff, sizeof a)`
  stays a call** (terrain.c).
- [confirmed] **Count-down loops** come from `for (j = n; j > 0; j--, p++)` (terrain.c).
- [likely] **A min/max stored only when it changes** (`if (a < m) m = a;`) is not
  saga's MIN/MAX macro (terrain.c).
- [confirmed] **Index the array each time** (`arr[i].field`), with no element pointer or
  running offset: VC8 builds the original's induction variables itself (0x4e5e80,
  0x612c20, 0x637880, 0x65f0d0).
- [confirmed] **`(n + 1 < K) ? n + 1 : K` gives `jl`; `(n + 1 > K) ? K : n + 1` gives
  `jle`** (0x58c100).
- [confirmed] **A trip limit belongs in the loop condition**: `while (t <= end && ++i < 100)`
  gives the same branches as `while (t <= end) { if (++i >= 100) break; ... }` but another
  register to a pointer used inside the loop (0x57c890: `edi` for the wrong parameter until
  the limit moved).
