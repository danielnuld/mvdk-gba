# Matching with agbcc: what we have learned

Patterns found while matching the player group (phase 3). Each one is an asm shape in the ROM and the C that gives it.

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
