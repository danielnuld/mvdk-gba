# Matching with agbcc: what we have learned

Patterns found while matching the player group (phase 3) and Mario's check functions (phase 4). Each one is an asm shape in the ROM and the C that gives it.

| ROM shape | C that gives it |
|---|---|
| a call shared by two branches (`b` to one tail) | both branches end with the same call **and** the same statements after it; cross-jumping needs 2+ identical tail insns |
| `mov r4, sp` then field stores | `r = &local; memset(r, 0, n); r->f = ...` |
| a register copy mid-function (`adds r6, r4, #0`) | a second variable holding the same value (`struct Player *p = o;`) |
| `ldrb r0; movs r1,#2; orrs r0,r1` | a bitfield set (`F(p)->b1 = 1`); `x \|= 2` gives `ldrb r1; movs r0,#2; orrs r0,r1` |
| loads in odd places (after an `ands`, spilled) | gcc's PRE: no local, repeat the expression (`a->x1C`, `p->x84`) |
| `ldrb; lsls #0x1b; cmp; bge` | `(s8)(byte << 3) < 0`; a u8/u16 bitfield test gives `ands` |
| `lsls; adds 0xFFFC0000; lsrs` range test | `((u32)(v << 16) - (k << 16)) >> 16 <= 1` |
| `-1` passed where the prototype says u16 | call through a cast prototype with an `s32` argument |
| a search loop then a separate bound check | `for (...; i < 20; i++) if (!x) break;` then `if (i > 0x13) return 0xFF;` |
| ldrsh / ldrsb on a field | the field is signed in the struct; a cast at the access is not enough (values stay in registers) |

| `muls r0, r4, r0` with gPlayer loaded first | index `gPlayer[id].f` each time instead of a `p = &gPlayer[id]` local (CSE still shares the address) |
| a call result in r3 instead of r0 after a join | the variable lives across blocks, so global allocation picks it last: duplicate the tail into each branch with a block-scoped variable; cross-jumping merges the tails back |
| `ldr rX, =-C; adds` on one bound, `movs/lsls` +C on the other | a margin parameter of a `static inline` (`f(p, e, 0x200)`): substituted at inline time, it escapes CSE's "minus of the positive register"; a literal `- 0x200` gives `subs` |
| `movs r0,#1` / `movs r0,#0` then `cmp r0,#0; beq` | a `static inline` returning u8 (a box-overlap test, etc.) |
| `movs r0,#0; lsls #0x18; asrs #0x18` before an s8 return | the returned value comes from an inline with a `return` in each branch |
| `bne L; b ret0; L: movs r0,#1` | `if (!x) return 0; return 1;` |
| a shared `return 1` block placed early, later failures jumping back to it | nested positive ifs whose inner success returns 0, `return 1;` after the nest; early `return 1`s put it at the end |
| `beq ret0; b body` | the body written in both branches and cross-jumped into one |
| one duplicated `return 1` kept, the others `b` to it | the ROM keeps the last one in the source |
| call arguments computed in r4/r6 then moved to r0..r3 | function-scope variables reused in every branch (global allocation, not tied to r0..r3) |
| a constant held in r8 and compared twice | `r = f(); if (r == K) { r = g(); if (r == K) ...` with one variable; `&&` lets CSE compare with the saved result |
| a constant kept in a register across a call (unwanted) | early `return 0` for the first checks, a nested `if (!(...)) { ...; return 1; } return 0;` for the last |
| `movs rI,#0` before `ldr base` | `for (i = 0, o = gPlayer; ...)`; a separate `o = gPlayer;` reverses them |
| loop increments in the order i then j | `for (...; i++, j--)`, not `j--` at the end of the body |
| a loop counter spilled around a call in one loop, a high register in another | a block-scoped `u8 i` per loop (caller-save profitability counts calls per pseudo) |
| one loaded u8 stored to two globals | `A = q->f; B = A;` |
| `eors rX, rFlag` with rFlag = the 1 of `flag = 1` | `if (c && x == K) flag = 0;` |
| abs value whose later `g = 0` reuses a register known 0 | a ternary `(a - b >= 0 ? a - b : b - a)`: an `if (d < 0) d = ...` block lets CSE carry "reg == 0" across it |
| a loop with an invariant flag hoisted, other loads not | `for (...) { if (g & 1) return 0; if (...) return 1; }`; `break` or a flag rotates/duplicates the test |
| `bge fail; b common` at the end of one arm | the whole final condition and body duplicated into both arms |
| `x + K + a` in that order | `p->x += K + a;` (`p->x = p->x - K + a` reassociates) |
| two stack slots for two branch-local structs | declare both at function scope; block-scoped ones share a slot |
| a reused constant (`adds r1, #0xff` from a live 1) instead of `movs #0x80; lsls` | split `!(a & 1) && (b & 0x100)` into separate `if`s with returns |
| the pointer argument copied to r2 | an unused second parameter passed on to the callee, `f(p, a)` |
| `s8` result with `beq` to `movs #0` | `s32 r; if (g) r = f(); else r = 0; return r;` |
| `mov sl, rX` copy after the first test of an inlined search | a block-scoped alias (`struct Player *q = o;`) in the `if (o->x98)` body |
| operand order of `ands` / `cmp` loads | follows the source: `g & a->x07` loads the global first; `g >= a->x0C`, not `a->x0C <= g` |
| a dead `ldrb` of a global | only a `volatile` access reproduced it (sub_08048818) |
| which 0/1 return sits at the branch target | `if (c) return A; return B;` puts B right after the branch and A at the target: if the order comes out mirrored, invert the test and swap the returns; with `&&` plus a call, `if (!a \|\| !b) return 0; return 1;` |
| `movs r1,#0; cmp; bne; movs r1,#1; adds r0,r1,#0` | `u8 r = 0; if (cond) r = 1; return r;` |
| a pointer or 0 returned, the 0 path at the branch target | a local: `if (i < 20) r = &gPlayer[i]; else r = 0; return r;` |
| `ldr rN, =global` before a `bl`, `str r0,[rN]` after | `u32 *dst = &global; *dst = f();` |
| `ands` with two separate pool masks | two statements, `x &= ~A; x &= ~B;` |
| a temp in a fresh register before a call argument | reuse the parameter: `x = (x + 8) >> 1; f(id, x, 0);` |
| a 10-bit field (`lsls #6; lsrs #0x16`) compared signed | `(s32)((x >> 16) & 0x3FF) > K` |
| a different scratch register for `movs rX,#k; ldrsh` | reload rotates scratch registers round-robin in insn order: duplicate the tail into each branch (cross-jumping merges it back) |
| a u16 field kept in its own register (lsls/lsrs, `strh` spill) and loaded twice | compare `o->x00` directly each time; a u16/s32 local promotes it to SImode and gcse/PRE merges the loads |
| call arguments set up in an odd order inside an inlined helper | make the call in the caller (or a macro): integrate.c folds constant pseudos into the argument moves |
| `ldrb; orrs #0xFF; strb` for a byte set to -1 | an 8-bit bitfield in a u16 unit (`struct { u16 v:8; } *l = (void *)&p->x43; l->v = 0xFF;`); a `u8 v:8` or `= -1` folds to a constant store |
| `movs rX,#0; ldrsb rX,[rA,rX]` vs `ldrb; lsl; asr` | register allocation only: the first form appears when the destination equals the address register |
| which of two identical tails cross-jumping keeps | the jump processed first (earliest in insn order) is redirected to the other copy |
| `muls` with the `&gPlayer` literal loaded before the multiply | `struct Player *o = &gPlayer[slot]; o->x`; `gPlayer[slot].x` gives `ldr; ldr; muls` |
| one `x += 8` reached from a loop's skip test and the fallthrough | `if (s[i] == ' ') { x += 8; continue; }` plus `x += 8` again at the end of the body (raises x's priority; cross-jumped back) |
| `ldrb; adds #1; strb; lsls/lsrs #0x18; cmp` | `g.f++; if (g.f > K) g.f = 0;`, not `if (++g.f > K)` |
| `movs #0xff; orrs r0, rSaved; strb` with an early `ldrb` | `u32 id = (u8)m->x43;` at the top, `m->x43 = id \| 0xFF;` |
| an s8 compared then stored from the same `ldrsb` register | an `s32` local: `(b = o->x0B) == p->x3D` … `o->x43 = b;` |
| an alias copy placed after a loop body's first test | `struct T *q;` at loop scope, `q = e;` inside the `if` |
| two loads into separate registers instead of load + sum | the sum is a new variable: `bottom = y + hgt;`, not `hgt += y` |
| the shared `return 0` right after a call | `if (a == 0 \|\| f(...) != 0) return 0;` (two `if`s lay out differently) |
| a ROM string | `extern const char gUnk_ADDR[]`; a literal would land in this object's rodata |
| a masked u8 field ANDed with the masked byte in r0 | `x & (a->f % 16)`; `& 0xF` swaps the `ands` operands (or the source was `(p->x5C & 0xF) & a->x06`) |
| `cmp #0xb; beq; cmp #0xa; bne` (not folded into a range) | `(r &= 0x7F) == 0xB \|\| r == 0xA` |
| an out-of-line else arm branching back into a shared compare (abs) | `if (a > b) { if (a - b > K) return 0; } else if (b - a > K) return 0;` |
| registers tied by declaration order | the order of the local declarations matters (`s32 top, left, bottom, right;`): try every order |
| `a[i] = b[i] = 0` store and pool order | chained assignments; separate statements do not hoist all the addresses |
| `adds t, s, #K; adds r, x, t` | `p->x + 0x400 + s`; `p->x + (s + K)` gives x+K then +s |
| `ldr =-0x100` inside the branch of a sign helper | a ternary macro; an inline with if/else hoists the literal load |
| `lsls #0x10; lsrs #0x15` from a stored u16 | `e->x32 = d->x04; e->x34 = e->x32 >> 5;`; a u16 local gives `lsrs #5` |
| a linear `cmp/beq` chain re-extending a u16 | an `\|\|` chain; a sparse `switch` becomes a binary tree |
| `lsls #0x1b; lsrs #0x1f` copying a 1-bit field then testing it | `u32 flip = a->oam.hFlip; b->oam.hFlip = flip; if (flip)` |
| `ldr =gPlayer` before `muls`, the value loaded after | index inside a `static inline` taking the s8 slot |
| `ldrb [rX, #imm]; lsls; asrs` instead of `ldrsb` | a `(s8)` cast of a u8 field (Thumb ldrsb has only reg+reg) |
| symbol addresses hoisted to entry before a loop | globals stored after the loop; which ones depends on register priority |
| `gStruct.field` with no base register copy | write the global each time; a `t = &gStruct` local adds copies |
| high registers given out | on Thumb in the order ip, r8, sb, sl; `-dg` .greg lists refs and live length |
| a global's address loaded early, a u16 `ldrh & 0xF` stored to it as a byte | a chained assignment, `g = p->oam.paletteNum = d->x06;` (separate statements narrow to `ldrb`) |
| one arm keeps `bl; b join` while the other is cross-jumped | `if (c) f(2); else f(3); TAIL;` with the tail after the if/else, not in each arm |
| `pop {r1}; bx r1` with r0 meaningless on most paths | a non-void function with bare `return;` statements |
| a dead `subs` with no use | an abs-difference local never used: the branch goes, the first subtraction stays |
| `strh rN` of a register just tested as 0 | plain `o->x3A = 0;` (CSE substitutes the known-0 register) |
| `cmp d,#0; blt L; cmp d,K; bgt hit; b miss; L: subs; cmp; ble miss` | `if (d >= 0 ? d > K : b - a > K)`; `(d >= 0 ? d : b - a) > K` lays out differently |
| signed compares / `ldrsh` on fields player.h declares unsigned | `(s32)o->x50`, `*(s16 *)&o->x36`, `*(s8 *)&o->x0A` at the access |

| two identical tails not merged (a call emitted twice) | a call that falls straight into a join label gets a `(use (const_int 0))` nop (flow.c), so its tail differs: put the same statement (e.g. the shared store and `return`) after the call in every branch. See it with `-dJ` (grep `.jump2` for `use (const_int 0)`) |
| a call's argument set-up slightly out of order | change the parameter types in the callee's prototype (e.g. a function pointer's `s32` to `s16`) |

| `ldr base` before `muls`, then `adds rD, rMul, rBase` | `(T *)(i * sizeof(T) + (u32)base)` with an integer base local; pointer arithmetic orders the operands differently |
| `cmp rX, r8` where r8 holds `old` | after `if (old == K && ...)` CSE swaps K for old's register: the source is `x == K`, not `x == old` |
| one ldrh, then lsls/asrs again in every block | repeated reads of an s16 field (GCSE merges loads, not the sign extensions); an s16 local makes PRE hoist the shift |

| a constant in r2, stored to a struct right before a call | it is the call's third argument: check the callee's prototype in callers that already match before fighting the allocator |
| `mov ip, rX` right before a join, ip used after it | a GCSE reaching register that reload put in ip (`.lreg`: a high pseudo set by a copy with `REG_EQUIV symbol_ref`) |
| `add rIdx, rBase; strh [rIdx, #off]` | `((struct S *)&((u16 *)sym)[i])->field`; `((u16 *)sym)[i + k]` folds into `adds rT, rBase, #2k; adds rT, rIdx` |

| `lsls #0x17; lsrs #0x17` before a 9-bit bitfield store | store from a narrow local, `s16 x = expr; o->x = x;`, one per branch; an s32 value or a hand `& 0x1FF` gives a pooled 0x1FF + `ands` |
| `local = *pp;` swaps registers and adds a copy | drop the local and repeat `(*pp)->f` |
| two near-identical branches that share a join, a GCSE reg (ip) used in one branch where the other uses the local | the join was never a join: write the whole tail in every branch with a block-scoped local (`struct OamData *base = sym;` per branch); jump2 cross-jumps the identical tails into one copy, and the register choice changes with the scoping (the CSE canonical-register rule). sub_0803D64C: ~5000 single-join variants failed, the duplicated-tail form matched at once |

Stack-slot order of spilled gcse temps follows pseudo number, which follows hash bucket (`hash % size`, size =
`(insns / 2) | 1`, "Expression hash table (N buckets" in `-dG`). A rewrite that changes the insn count by ~4 without
changing the final code (e.g. a temp's type) can fix the slot order.

CSE canonical register: after `new = old`, CSE uses `new` for the rest of the block only if `new` lives past the extended
basic block and its last use is later than `old`'s; assigning a cross-block variable mid-block switches the register.

check.py's diff stops at the first literal pool; for every remaining difference, disassemble the whole function with
capstone `skipdata=True` and diff with difflib.

To see why a register is wrong: agbcc `-dl -dg` and look in the `.lreg` dump for a "user var" register used across
blocks, or "set N times".

Strict aliasing is on: a `u32` store does not force a reload of a pointer-typed load.

The permuter (tools/permute.py) "cheats" on these: its best scores tend to come from an early return. Check its outputs with check.py before believing them.

Moving a file from src/ to src/nonmatching/ leaves its build/src/*.s behind: delete it and build/rom.s before
`make compare`. A scratch script named dis.py shadows Python's `dis` and breaks capstone. From Git Bash, WSL scripts
need `MSYS_NO_PATHCONV=1`.

tools/permute.py zeroes the permuter's statement-removal, block-insertion and condition weights, the source of its
"cheating" outputs.

check.py can report a difference that fulldiff.py does not show: fulldiff normalises branch targets, so then only a
target differs (it prints the differing addresses), often a `return` where the ROM falls through.

## Phase 5 (engine, menus, libraries)

| ROM shape | C that gives it |
|---|---|
| stack slots of address-taken locals in an unexpected order | u8[n] arrays are placed when declared; address-taken scalars and word arrays (s32[2]) after everything else, the later-declared one lower; `volatile` scalars when declared; a `u16 x[1]` array instead of a scalar moves it (and keeps `&x` in a callee-saved register across calls) |
| agbcc rounds struct locals to 4 bytes | two u16 fill locals next to struct locals only get separate slots when each is declared inside its own case block |
| DMA3 register base reloaded in every block | a block-scoped `volatile u32 *dma = (volatile u32 *)0x040000D4;` inside the macro; a function-scope pointer is hoisted, a constant cast gives `adds r1,#4` chains |
| a pooled base plus `adds #K` before an `ldrb` | the base is a symbol (`gUnk_X[...]`) and K a field beyond the 0-31 range; an integer constant folds into one pool word |
| pool constants 8 bytes apart kept separate | each is a real `extern` symbol; bare numbers or locals get CSE'd into `subs r2,#8` |
| `0x06010000 + off` reloaded from the pool at each use | `extern u8 gUnk_06010000[]` + offset; a literal is CSE'd into one long-lived register |
| `x = a + b` with the ROM's operands the other way round | write the sum into a new variable (`bottom = y + h`), or `x = a; x += b;` to give x more refs |
| an s8 global sign-extended (`lsls/asrs`) before `cmp #1` | hard: combine folds it when the upper bits are known; an `s32`-parameter inline compare sometimes keeps it |
| a constant kept in a register for a compare (`movs r3,#0x68; cmp`) | agbcc folds a literal; a compare against an inline's s32 parameter keeps the register form |
| a value set in branches and passed as a call argument | a function-scope `s32`, not a block-scoped u8 |
| a callee's argument zero-extended where the ROM passes the bare value | declare the callee's parameter `s32`/`u32` instead of u8/u16 in the prototype |
| `% 6` calling `__umodsi3` instead of `__modsi3` | the callee returning the value is declared `s32` |
| equal-priority hoisted symbol addresses in the wrong registers | gcse numbers temps by the hash of the pool label (`.LCn`): a `static inline` helper defined above, or a different insn count, reorders them |
| `case 0: default:` | gives the `beq; cmp; ble default` tree |
| `!(x & 0x80)` | gives `bics` |
| `* 0x40` vs `<< 6` | changes the add operand order |
| the AGB SDK flash library | built at -O1 (src/flash/); at -O2 the `bics`/two-load idioms never come out |
| hand-written assembly (ARM startup, interrupts, mixer, SWI wrappers, `bx` stubs) | group `asm` in groups.txt: the disassembly is their source |
| `add rX, sp, #k` before `movs r0,#0; strh` for a slot passed to a callee | `volatile u32 v;` declared before `u16 w; u16 *p = &w; *p = 0;` (or a plain `u16 z` passed as `&z` next to the volatile) |
| hoisted loop invariants or stack/address order wrong in a repeated loop or DMA block | move the block into a `static inline` with its own locals, structs passed by pointer (`put(b, &xy)`) |
| a matched function inlined inside another | copy it as a `static inline`, constants passed as arguments |
| a global's address loaded before an `if` but used only inside it | a block-scoped `u8 *f = &global;` just before the `if`, stores through `*f` |
| a global's address kept in one register across tests and stores | an `st = &global` pointer local; or the opposite (an extra `adds rX, rBase, #0`): drop the local and use the global directly |
| base loaded before the index shift (`ldr base; lsls idx; adds`) | a block-scoped integer base: `{ u32 b = (u32)gArr; e = (T *)(i * sizeof(T) + b); }` |
| `ldr sym; adds #K` instead of one pool word | `({ u8 *b = (u8 *)&sym; b += K; *(u32 *)(b + o); })`; the index type fixes the registers |
| a `cmp` re-zero-extending a byte | read the field twice (`... \| s->f;` then `!= s->f`), no u8 local |
| a constant set between a value's computation and its store | a statement expression: `G = ({ s32 t = expr; z = 0; t; });` |
| a loop-invariant copy (`mov ip, rX`) at a loop head | recompute the expression in the body (`+ (x >> 3)`) |
| one inner loop counting up while its twin is reversed | `if (i < n) do {...} while (++i < n);` (no loop top, so no reversal) |
| `subs rX,#1` reusing a constant already in rX | `if (c) {...; return 1;}` falling to the shared `return 0`; `if (!c) return 0;` puts a label between them |
| value loaded into the index register and decremented in place | reuse the index (`i = tbl[i]`) and test with `(u16)v--` |
| a constant OR'd in a tail after an `if` chain | write the test-and-OR tail in every arm; cross-jumping merges them |
| a `goto` into another block loses a value kept in a register | duplicate the code at the goto site |
| `ble ok; b cont` in an abs test | `if (d-X >= 0) { if (d-X <= dist) goto ok; } else if (X-d <= dist) goto ok; continue; ok:` |
| a dead copy of a u8 parameter in r7, tests on the zero-extended register | `switch (a)` (but it emits a decision tree, not a compare chain) |
| an argument register still live into the next `bl` | check the callee's real prototype: it may take that value |
| `*(u8 *)p = x \| 0xFF` stored as a constant | the front end folds it (all ones in u8); an s8 store gives -1, which cannot share a 0xFF register |
| a value or constant in the wrong register, nothing else works | last resort: `register T x asm("rN")` (not on temps or hoisted values: pinning stops the hoisting); every pinned match is listed in tools/agents/pinned.txt, to be retired if pins are dropped |
| gcse temp order (`.LCn` hash) | an unused `static inline` storing to k extern globals shifts every `.LCn` by k (repeats every 10); compiled, not emitted |
| `check.py` OK but `make compare` fails by the pool size | the function's size in symbols.txt must include its final literal pool |
| a loop with the test at the top and `b` back at the bottom, nothing hoisted | a goto loop: `L: if (c) { ...; goto L; }`; the loop optimiser does not see it |
| two pseudos in each other's registers, nearly equal priority (`floor_log2(refs)*refs/live_length`, ties to the lower register) | wrap the uses of the one that should win in `do { ... } while (0)`: the loop depth weights its refs, the code does not change; or a cast at one use (`(u16)v--`) |
| a 1-use constant (-1) or the `asrs` of a sign-extension left inside a loop | loop.c moves it only if `threshold*savings*life >= insn_count` (threshold 13 with a call, -3 per hoist): more insns in the loop (`x1C[i]`, `i` counting up) keep it inside (`-dL`) |
| an outer `i++` moved above an inner loop | gcse PRE (`-dG`), not loop.c |
| a loop pointer kept as a register copy of `sp+k` | a block-scoped copy inside the loop body; a pointer set before the loop gets a REG_EQUIV and folds back |
| struct-array giv initialised after the loop's entry test | `{ struct L *l = t->x00; f(&l->o[i]); }` inside the body |
| `add rX, sp, #k` for a call argument ahead of the simple ones | pass it through a `static inline` wrapper parameter |
| an arg-register copy (`mov sb, r1`) after earlier computations | copy the parameter into a local once (`u8 *dst = out;`); a parameter given a new value in one branch: reassign the parameter |
| `ldr rX,=A; b join` / `ldr rX,=B` before one shared call | call in both arms and repeat the next statement after each call; a ternary argument hoists one literal above the `cmp` |
| `cmp #0x12; blt` instead of `cmp #0x11; ble` | compare against a local `s32 lim = 0x12` |
| `adds rD, rSrc, #0; ands rD, rConst` | narrow the AND: `u8 m = x & K` |
| `mov r0, r8; strh` reusing a known 0 for a wrap | `if (x < K) x++; else x = 0;` (a ternary gives `movs #0`) |
| hoisted constant registers before a loop (`movs r0,#5; mov r8,r0`) | a block-scoped `s32 k; ... k = 5;` before the loop; an inline's constant args become pseudos in parameter order |
| `adds rT, n, #3; adds rE, rT, len` | `end = n; end += 3 + len;` |
| a u16 search loop, first test peeled, test at the bottom | `for (i = 0; i < n && a[i] != x; i++);` |
| a size constant whose register is then reused | one variable assigned in the call (`f(..., v = 0x1000)`), then `v = ...` |
| `ldr base; movs rK,#0x84; lsls; adds base,rK` | a struct-field array: `((struct G *)ptr)->t[i]` |
| stack slots of address-taken scalars | in the order each address is first taken during expansion (volatile ones at declaration); plain scalars beat `u16 *` locals pointing at them |
| a matched sibling exists | read it first: it often has the exact forms; and diff the whole function before blaming register allocation (an extra `\|\|` test is easy to miss) |
| `subs #k; lsls #5; adds rK` with K a ROM data address | the address is an extern symbol (`gUnk_X + ((v - k) << 5)`); integer constants fold, and in big DMA/OAM functions they change register allocation everywhere: convert them all first |
| a variable's store after the compare (`adds r0,#k; cmp r0,#9; bgt; str`) | assign it inside the branch: `if (g + k < 10) { d = g + k; ...}` |
| an exit block placed before the loop | `for (...) { if (match) { ...; break; } }` (loop.c moves it to the nearest barrier) |
| `g = expr + g` with the constant reassociated | `g = (s16)(expr) + g;` |
| `(u8)a`/`(s8)a` as `lsrs`/`asrs #24` of one kept `a << 24` | `s32 t = a << 24;` and `(t >> 24)` at each use |
| a value computed before a loop, used after it, in its own stack slot | a `volatile s32` local read once into a plain local (stops gcse PRE hoisting) |
| `rsbs; lsrs #0x1f` bit flag | `(u32)-(x & C) >> 31` |
| `cmp #5; bgt; cmp #4; bge end` in a switch | an explicit `case 4: case 5: break;` |
| `ldrb; lsrs #7` 1-bit test | bitfields in a u32 container (`u32 x0E:7; u32 x0E7:1;`); a u8 container gives `ands #0x80` |
| a register reused as a call argument right after `cmp rX,#0; beq` | the source passed a literal 0 |
| spill-slot order | follows the declaration order of the spilled locals |
| `ldrh` and `ldrsh` of the same field | two separate reads: signed compare on the field, `(u16)(*(u16 *)&f - 4) <= 1` for the unsigned one |
| `__umodsi3` and `__modsi3` on the same callee | cast at one use: `(s32)f() % 3` |
| `ldr base; ldr [base,#4]` then `ldrb [base]` | `*(u32 *)((t = sym) + 4); t[0]` |
| DMA source loaded before the register base | `u32 s_ = (u32)(src);` ahead of the `volatile u32 *dma` line in the macro |
| the outer loop not rotated after a hand-written test-at-top loop | drop the assignment from the condition (`while (s != end && *s)`, not `(c = *s)`) |
| unwanted fold of `yy + K - k - C` | three statements: `h = yy + K; h -= k; h -= C;` |
| fulldiff count misleading on big functions | compare with registers and stack offsets normalised; a wrong signedness can lower the raw count while the code gets worse |
| two values swapped between registers, or a constant avoiding r1/r2 | `do { ... } while (0)` around one set or use of the variable that should win (each level adds a weighted ref; up to 6 nested levels were needed); it removed several `register asm` pins |
| two values the ROM keeps apart share one register in ours | give the second its own narrow local (`u8 snd = c ? 0x14 : 8;`) instead of reassigning a dying parameter |
| a fresh `movs rX,#0` before a store where ours reuses a zero register | a variable set once at the top with a dead `id--` after its use (`id++` is wrong: CSE reuses its 1) |
| parameters stored to `[sp,#4]`/`[sp,#8]` at entry and reloaded | they are one struct passed by value |
| a 5th (stack) parameter in the wrong high register | copy it into a local at the top (`struct Desc *desc = desc_;`); a u8 parameter extended too early: declare it `u32 t_` and `u8 t = t_;` after |
| both array addresses loaded before both values | pointer locals: `s32 *pa = A, *pb = B; a = pa[1]; b = pb[1];` |
| a failing `&&` arm jumping past `movs rX,#0` into a shared call | nest the ifs and write the else call in each branch |
| a flag in a low register copied to a high one at the join | `{ u8 t = 0; if (c) t = 1; flag = t; }` |
| `lsls; adds K<<24; lsrs` for `(u8)(x + K)` | declare x `s8` |
| a global pointer that should stay loaded inside the loop is hoisted | compute the index first (`{ u8 j = i - start; e = &g[j]; }`): the shorter life is below loop.c's threshold |
| a CSE'd address spilled, shifting reload's round-robin | write that read as another symbol plus offset (`((u16 *)&gUnk_030005D8)[3]`) |
| `_call_via_rN` with the pointer in the wrong register | check the function pointer's real prototype (it may take an argument already in r1) |
| ROM constants given as numbers (`0x06010000`, data tables) | use the extern symbols; it can fix registers far from the constant |
| a sibling's `static inline` | may match a whole function outright: check matched callers before tuning registers |
| `fulldiff.py \| grep -c` prints 0 | also when the file fails to compile: confirm with check.py |
| a register swap: one value set in both arms of an if/else, used right after the join | write the shared tail in each arm with literal constants (no join variable); jump2 merges the tails after reload |
| `bhi; b ret0; b ret1` trampoline | `if (c) goto ret0; goto ret1;` with a `ret0:` label on the final `return 0` |
| a temp in the register of an existing variable | reuse that variable for the temp (`i = p[1] >> 11; ... i = t[i] & 0x7f`) |
| a `cmp #1` sign extension | survives only if the byte variable is assigned more than once (`(m = (s8)m) == 1`) |
| the default call placed after the shared call | `else goto dflt; call(v); return; dflt: call(8);` |
| `(s8)a == (s8)b` with b a u32 parameter | gives the `lsls #24` compare pair |
| `ldrsb` of a field stored to an s8 global | an `s32 t = cur->x00; g = t;` temp; a direct store gives `ldrb` |
| gcse PRE temps' stack-slot order | hash-bucket order, (k + regno + shift) mod S, S = n_insns/2\|1 at gcse: a dead branch only gcse sees (`k = a1;` on every path, `if (k != a1) { asm(""); ... }`) changes S and emits nothing (sub_08013A48) |
| which operand a 2-address OR is tied to | regmove (`-dN`) ties the result to an input that dies there; a `static inline` wrapping `*d = v \| k` changes it |
| `x = (*pp)->f` gives pp the register of `*pp` | set_preference in global alloc |
| a constant folded into `cmp #K` that the ROM keeps in a register (`movs r3,#0x68` at entry) | CSE folds it (follow-jumps, cost 0 under 256); no pin-free form found yet (sub_0802BCA4/BE18) |
| pool-label (`.LCn`) gaps between stores | a dead `{ u32 t_ = (u32)(&sym + n); }` takes the next label and emits nothing (sub_0804A794; listed in tools/agents/tricks.txt) |
| `add rX, sp, #4` hoisted by gcse | the call and read in a `static inline` with its own `u8 buf[4]`, plus `volatile` on the earlier fill word |
| pool order of a chained store | `A = B = 0` puts B's pool word first |
| two identical "call; movs; b" tails the ROM keeps apart | call through a value-returning cast in one arm (`((s32 (*)())f)(...)`): call_value differs from call, jump2 can't merge |
| a constant pseudo set early (`movs r2,#0xf` long before its `ands`) | pass the constant as a `static inline` parameter |
| a constant kept in a callee-saved register across a re-test | repeat the whole if-chain inside the `else`; cross-jumping merges the bodies back |
| `base + i*4` kept as `lsls; adds` in a loop (not strength-reduced) | `(i << 2)` in a `for` loop with `i++` in the header; a do-while with `i++` in the body becomes a pointer step |
| `do { } while (0)` on a `static inline` call | the weight reaches the inline's locals (3 levels in sub_0804E364); deep nesting (20+) lifts a value above a DImode pair |
| four box values spilled after the address-taken arrays | two `s32 st[2], en[2]` arrays (not address-taken: DImode pairs; a dead half shows as an unused register copy); `box[4]` lands at sp+0 |
| one symbol loaded from 2-3 separate pool words, nothing shared | the source used different constants with that value: aliased externs (`extern s32 b[] asm("gUnk_X")`, tricks.txt) |
| `adds rX, rLo, #0; orrs` copy kept | `lo = ...; hi = ...; do { x = lo \| hi; } while (0);` (regmove never scans back past a loop note) |
| a 1 for `\| o` loaded early into a register | `u8 o = 1;` (a u32 is rewritten as a byte constant at the OR) |
| `mov r0, sl; adds #0x30; adds rD, rIdx, r0` in a loop | a block-scoped `T *p = h->field; p[i]` with `h` a pointer local |
| a symbol address reused across calls into later arms | write the earlier use in both arms of its own if/else |
| parameters copied to r7/r6 at entry, temps in r0/r1 | the parameters live across a block boundary that emits no code; not reproduced yet (sub_08042580) |
| a dead `&x` | does not keep a scalar in memory (ADDRESSOF puts it back in a register) |
| parameters copied to r7/r6 at entry (a block boundary that emits no code) | `asm("" :: "X"(&&L)); L: ;` (address-taken label; tricks.txt); no plain-C boundary survives |
| `s32 w = 0x140; s32 k = 0x80;` built as `adds w, k, #0xC0` | declare w before k |
| gcse copy of an address in a run of `(*px)--`/`++` arms | a block-scoped `u16 *px = &global` around the run |
| a field reload the ROM repeats | `((struct T volatile *)t)->h[i]` |
| else arm placed between the then arm and the shared code | `if (ok) {A} else { B; goto end; } C; end:` |
| a symbol address reloaded at each use instead of kept across a call | a function-scope `T **pt = &sym;`, read `(*pt)->f` |
| an index pseudo tied to its `idx*2` | assign every index through one function-scope `s32 j` (`f(j = y*64 + i)`) |
| two zero variables merged into one register across `if (c) x--;` | a redundant `r = 0;` inside that if-body |
| a dead `ldrb; subs #1` | an unused abs-difference block `{ s32 d = e->x09 - 1; if (d < 0) d = -d; }` |
| a u8 parameter's zero-extension too early | declare it `u32 m_` and copy `u8 m = m_;` (also a priority lever) |
| `lsrs` from a saved `t = a << 24` | `(u32)t >> 24`; `(t >> 24)` is CSE'd to the `asrs` register |
| a store whose address is computed before the value | put the value's statement in a statement expression on the right-hand side |
| a linear `cmp #0 / #2 / #3` chain | an `if`/`goto` chain; a switch gives a tree, `\|\|` a range test |
| u16 field stores of 0xFFFF/0 compiled as bitfield read-modify-write | `*(s16 *)&f = -1` |
| greedy do-while searches | score with a register-normalised diff too; the raw count rewards control-flow changes |
| gcse PRE hoists a loop's `i + 1` above an inner loop | empty `asm("" : "+r"(i))` at the end of the outer body (code-free trick: list it in tricks.txt) |
| regmove ties a 2-address op's output to its input (ROM shows a copy) | empty `asm("" :: "r"(x))` after the op keeps x live |
| a value that must be a global pseudo / live past a shift | empty `asm("" :: "r"(x))` in the next block; each one adds a ref (finer priority lever than do-while(0)) |
| combine folds an `(s8)` extension of a byte load into the `cmp` | `({ asm("" : "=r"(m) : "0"(m)); (s8)m; })` |
| reload reuses a value the ROM reloads (`mov r1, ip` before `cmp`) | address-taken label between them: `asm("" :: "X"(&&L)); L:` (reload reuse is per basic block) |
| a block-local pseudo grabs r4 before the globals | address-taken label after its set makes it global; do-while(0) nesting then decides r4 |
| a giv init in the wrong order in a loop preheader | assign inside the store: `a[i].x = v = expr;` |
| two global pseudos of equal priority allocated in the wrong order | they go by pseudo number; one `do { } while (0)` around the set flips it |
| two equal constants merged by CSE | one `asm("" : "+r"(a), "+r"(b))` after both sets (separate asms or `"r"` inputs don't work) |
| an `and` tied to the loaded value, ROM ties it to the constant | `u32 m = K; asm("" : "+r"(m)); ... m & f` |
| a large constant the ROM keeps in one register across uses | `u32 k = K; asm("" : "+r"(k));` (no longer a constant, no pool reloads) |
| a block-local pseudo takes r4 before the globals | `do { asm("" :: "r"(x)); } while (0)` after its last use in a later block makes it global + high priority |
| a loop pointer reduced (giv) that the ROM recomputes from the counter | `asm("" :: "r"(j))` at the end of the loop body |
| a store's `movs` constant scheduled before the address `adds` | address into a block local, `asm("" :: "r"(a))`, then the store |
| a store address that should tie to the call's r0 copy | make the call result a function-scope variable reused in another block (global pseudo) |
| reload registers rotated by one in a compare chain | duplicate the shared tail into the preceding arm + `continue` (reload round-robin counts insns cross-jump later deletes) |
| `s32 a[2]` (DImode) spilled when r4-r6 are taken | DImode pairs only start at r0-r6; order the competing pseudos so the pair gets one |
| tuning register order blindly | `agbcc -dg -dl`: read "Register dispositions" in .greg (priority = floor_log2(refs)·refs/live_length) |
| `gUnk[e->pal].x10[c]` computes `c*2` first | pass the index through a `static inline` (`D(e->pal)`) |
| greedy searches | an asm use of an uninitialised variable can lower the count while adding a load/spill: inspect each accepted step |
| a sign extension combine folds into a `cmp` after PRE | copy into an SImode local in the condition, extend through `asm("" : "=r"(m) : "0"(m)); (s16)m` |
| `&&L` labels in a loop body break loop.c's constant handling (2-insn constant moves to the top) | make a body-local global with `asm("" :: "r"(v))` after the loop instead |
| `muls` ties to the wrong operand | keep the lsls source alive (`asm("" :: "r"(t))` after the lsrs) so op1 is free to tie |
| an instruction combine moves after a copy (asrs after `p = sym`) | `({ r = expr; asm("" :: "X"(&&L)); L: p = sym; r; })` |
| a constant the ROM keeps in a register, loaded in the loop preheader | `m = K; asm("" : "+r"(m));` inside the loop (non-volatile asm: loop.c hoists it) |
| a pseudo avoids the register the ROM gives it (a param prefers its incoming reg) | `y = y_; asm("" : "+r"(y));` drops the preference |
| a u8 param's zero-extension / copy in the wrong place at entry | take it as `u32 p_`, `u8 p = p_;` in the body |
| an s8 local set in two arms adds `lsrs; lsls` before the extend | use an s32 holding the s8 call result |
| global priority flips by one ref | refs 16/32 bump floor_log2; each ref counts loop depth (+1 per do-while(0) level) |
| each branch loads a different pointer then shares code | write the full computation per branch (macro); cross-jumping merges the copies |
| a global inherits bad hard-reg preferences from `(plus g k)` copies | block-scoped copy of the function-wide pointer for that case |
| `t[i + 1]` folds the +1 into the offset/pool symbol | `t++; *(u8 *)(i + (s32)t)` |
| helper scripts | /root/scratch/helpers: gprio.py/pr.py (global priorities in allocation order), dump.sh/d.sh (-dg -dl), t.sh (raw + normalised diff), hc.py (do-while level search) |
| CSE merges equal constants the ROM keeps separate inside a loop | `k = K; asm volatile("" : "+r"(k));` per use (volatile: loop.c won't hoist it) |
| a pool constant equal to another symbol + K | write it as `sym + K`: CSE ties later `sym` uses to it (changes which pseudo stays in memory) |
| ROM loads an address constant at each use into the add's register | extern symbol + `({ T *p = sym; asm volatile("" : "+r"(p)); p; })` |
| lower a pseudo's priority without adding refs | empty `asm("")` fillers: each adds 1 to the live length of every pseudo live across it |
| a low register busy with no visible use | dummy `asm("" : "=l"(dm))` ... `asm("" :: "l"(dm))` over the range ("l", not "r") |
| an expand_mult copy kept (`adds rX, idx, #0`, lsls on the copy, copy reused as call arg) | copy through `asm("" : "=r"(c) : "0"(c))`, write `((c << 2) + idx) << 3` |
| a block-local value that must go to global alloc | `x = expr; asm("" : "+r"(x));` (local-alloc only takes one-death, non-STACK_REG-preferring pseudos) |
| a forced constant that should lose its register and be rematerialised | `x += (k = K);` plus `asm("" :: "r"(k))` near the end |
| `asm("" :: "r"(K))` on a literal does nothing to the CSE'd constant | use a variable set at its first use (`ctrl = K` inside the first macro call) |
| `t->a = t->b = expr` adds `& 0xFFFF` | make `b` s16 |
| `(s16)n + s8field` folds the extensions | go through `s32 d = field; s32 m = (s16)n + d; n = m;` |
| two zero registers in one block (SI zero + byte-store zero) | an inline taking u32 and u8 zero parameters |
| `-dg` allocations out of priority order | read the ";; N preferences:" lines: a pseudo avoids registers others prefer |
| reload round-robin skips a register in the ROM | keep a value live in that register over the reload's insn: `asm("" :: "r"(f))` after it |
| a "hard reg conflict" in block 0 | often a block-0 local (REG_EQUIV pool-address load): check `;; Register N in R.` in .lreg |
| a constant the ROM rematerialises through its reload register | function-scope `v = K` at the top + `asm("" :: "g"(v))` at the end (no register, reloaded per use; "g" adds no code) |
| a stack slot loaded/stored through reload registers | a spilled pseudo, not a volatile: non-volatile local, declaration order sets the slot, `asm("" :: "g"(x))` places the load |
| CSE shares a repeated subexpression the ROM recomputes | route the source through a tied copy `asm("" : "=r"(w) : "0"(v))` |
| one extra reload need (4th reload reg) shifts every reload register | remove that one need; the whole rotation follows |
| a dead parameter copy and a test reading it | write the full else-if chain of the sibling, including arms that just return the default |
| `u8load & 0xFF` folded away | `x & m` with a function-scope `u32 m = 0xFF` |
| a variable assigned twice never gets local-allocated | separate block-scoped variable for the second use |
| a loop-invariant constant with life 1 not hoisted ("not desirable" in -dL) | read it into a block local with `asm("" : "+r"(v))`; loop.c hoists when threshold·savings·lifetime ≥ insn_count (every extra insn can block other hoists) |
| PRE's hoisted copies in the wrong order | they follow the order each expression first appears in the source |
| `a + K + b` | agbcc computes b's address before a's |
| ROM keeps reading a param's incoming register while its long-lived copy is elsewhere | copy through `asm("" : "=r"(c) : "0"(p))`; copy later params the same way + an asm use of the originals for ROM order |
| ROM passes the object pointer in two registers (one copied from the other) | `obj = &arr[i]; ...; o = obj;` and call `(obj, o, ...)` |
| a `(s16)` argument truncated instead of sign-extended | unprototyped `void f();` |
| a u8 call result in the wrong register after a shared call | block-local `u8 r` declared in each branch |
| a global address pseudo in a low register the ROM uses only for a reload in that insn | `asm("" ::: "rN")` inside its live range after the insn |
| low registers busy in the ROM with no visible use (global goes to r8) | a pair of dummy `"=l"` outputs over the range, raised with do-while(0); one is not enough |
| tail temps in the wrong registers after a call | use the callee's real prototype: live params passed as arguments keep r0/r1 busy |
| PRE-hoisted addresses get registers in the wrong order | gcse hashes `.LCn` labels by name: a dead `{ u32 t_ = (u32)&sym; }` early gives sym LC0 (hash order only) |
| PRE stack temps in the wrong slot order | slots follow gcse bucket order (`n_insns/2 \| 1` buckets): each `asm("")` filler changes the bucket count |
| an inline called twice with one local keeps one pseudo with combined refs | split the variable per call site |
| lower one pseudo's priority only | fillers in a region where only it is live |
| a priority-tunable zero (asm `"r"` on a constant param folds to const_int) | `x = 0; asm("" : "+r"(x));` |
| a param copied to a high register at entry (`mov sb, r3`) | reload evicted it from r3 (used as a reload register) and reallocated it |
| hoisted address loads emitted in the wrong order | chained store `a = b = 0` puts a's address load first (stores stay b, a) |
| a PRE stack temp inserted too late among the hoisted temps | give the expression an earlier dead occurrence: a 2-insn cycle of otherwise-unused locals (`u = t + n; ... t = u + (n << 1);`) survives cse, flow deletes it |
| an invariant add the ROM keeps inside the loop (loop.c hoists it) | put the code in an inline: integrate.c folds constants into insns, reload materialises them per use |
| inline call argument order | expression args are all evaluated first, then copied into the param pseudos in order |
| `base + 0x63` becomes `(base + 0x69) - 6` | cse related values in one ebb: the declaration order of the two pointers decides |
| a LO_REGS pseudo should land in r8/ip | only via the alternate class: r4-r7 must all be taken or conflicting when it is allocated (no REG_ALLOC_ORDER: lowest free register) |
| local-alloc chain in the wrong register | a block-local dummy `"=l"` live over the chain's first insn moves it to the next register |
| a single-block function's long-lived low-priority local takes a high register | local-alloc hands out r8-sl too; make the right pseudo global (label before the last call + `asm("" :: "g"(x))` after) |
| reload spill choice per insn | free registers first (call-used before call-saved, by number), then lowest uses; /root/scratch/gccdbg + helpers/rd.sh print the costs |
| an addsi3 reload in the 2-operand form (`adds rX, rY, #0; adds rX, #k`) | both operands needed reloads; an input already in a hard register gives the 3-operand form |
| reload pass-1 spill choice | cost = Σ REG_N_REFS·(12 − regno) of pseudos live at the insn (lowest wins, ties to lower regno); free spill regs first; final pass rotates round-robin over them |
| a constant the ROM rematerialises (`movs; lsls`) | let its pseudo win local-alloc for the register reload will spill (asm "g" use + a filler lengthening the competitor): reload substitutes the REG_EQUIV constant |
| reload spills a hard reg | every pseudo live there is kicked: keep the constant pseudo's uses below the temps' at that insn |
| a giv with a constant step the ROM materialises in the loop | index it with a second biv `k += n` used only by that giv |
| preheader hoist order | follows the source order of the movables in the loop body; explicit `x = K; asm("" : "+r"(x))` pseudos come first, in source order |
| a dead `adds rD, rT, #0` copy of a user var before a `*8` | block temp y, `asm("" : "=r"(b) : "0"(y))` with y used after + an asm use of b after the call |
| PRE temps placed before an inner loop's `movs rT, #N` | write the inner loop counting up (loop reversal inserts its init after PRE) |
| the first global pseudo pushed out of r0-r7 | always takes ip (call-used regs count as used in pass 0); ROM order ip, r8, sb, sl = allocation order |
| `u * 2 * t` shifts t (ROM shifts u) | `(u + u) * t` |
| an entry test's symbol pointer stays live through the preheader | read it through `T **pp = &sym; asm("" : "+r"(pp))` |
| `p = &local` rematerialised as `add R, sp, #k` (ROM: ldr/str of a stack slot) | `asm("" : "+r"(p))` after the set |
| a shift count from an s8 field: ROM `movs #0; ldrsb` | no `(u8)` cast |
| ROM `movs rZ, #0` before two stores | `{ u8 zero = 0; ...; *p = zero; }` |
| ROM `adds rD, rIdx, rBase` for an array store | integer sum through a one-field struct: `((struct H *)((i << 1) + ((u32)b + off)))->h` with `off` a variable (literals get reassociated) |
| an invariant `x + 1` after the PRE copies, computed in place and spilled | dead `f2 = x + 1` at the end of the loop body + the real use after the loop |
| loop entry test `bhs`, ROM `bge` | cast the entry test like the loop's own: `(s32)i < n` |
| a loop variable takes a preferred register it shouldn't | load into a separate `y0`, `for (y = y0; ...)`: the load inherits the pointer's preference, y stays free |
| `ldr base; lsls idx; ldr K; adds; adds` (EXPAND_SUM order) | write both sides as array refs (`a->m[t]` twice); `m = base; m += t` adds the constant first |
| a branch near the 254-byte limit turns into a long jump | each `asm("")` counts 2 bytes in shorten_branches: no asm tricks between such a branch and its target (`agbcc -dp` shows addresses) |
| `asm("" : "+r"(x))` right after `x = p->f` moves the load later | combine folds the load into the asm; reload re-emits it just before |
| a block-local zero takes r4 from a global | globals are invisible to local-alloc ("Register N in 4." in .lreg) |
| a non-constant spilled pseudo built by `movs; lsls`, with `adds`/`orrs` derived counts | `c = 0x84; asm("" : "+r"(c)); c <<= 24;` then `c + K` / `c \| K` |
| `asm("" :: "m"(x))` | forces a stack home but keeps x's own width (strh/ldrsh), unlike a spilled pseudo (ldr + shifts); `u32 m[2]` arrays are scalarised |
| ROM `lsls #16; adds (K<<16); lsrs #16` for a u16 `y += K` | `y = ((u32)(y << 16) + (K << 16)) >> 16` |
| a plain copy can't keep the source pseudo alive | cse make_regs_eqv makes the longer-lived copy canonical and rewrites later uses |
