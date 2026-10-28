/* NONMATCHING: the loop body; ROM keeps two separate (G + 0x108) + i*4 address computations with 0x108 rematerialized, we CSE them into one Tried ~400 load/store address spellings (h->tbl[i], ((u32 *)h)[i + 0x42], byte offsets), value association orders, with and without the h local: best 22 lines.. Round 7: an inline fix(h, i), a v = tbl[i] temp (24), u32 *t, byte-pointer forms, tbl[i] += in two steps
 * Round 8: a block boundary between the load and the store (if (v) store; else store; goto label; a dummy if): gcse/cse2 still share base + 0x108 (44).
 * Round 11: load through h->tbl[i] and store through `*(u32 *)((u8 *)h + off + i * 4)` with `off = 0x108` set before
 * the loop keeps the two addresses apart as in the ROM, but loop.c then hoists the load's 0x108 too (30-44 lines);
 * the ROM's two rematerialised 0x108s look like one hoisted pseudo spilled by reload.
 * Round 12: off/off2 = 0x108 locals for load/value/store (38-46), a v temp split by address-taken labels / empty asm
 * (greedy, 28 at best from a 44 base): no better than 22. The load and value 0x108s look combined into `adds` (each
 * reloaded with movs/lsls) while the store's is hoisted to r5.
 * Round 13 (22 -> 14): `v = h->tbl[i] + 0x108; asm("" : "+r"(h2)); h2->tbl[i] = (u32)h + v;` (h2 = h) gives the ROM's
 * insn order and a separately computed store address. Left: one 264 pseudo (CSE canonicalises all three to the first)
 * hoisted to r5 for all uses, and an `adds r0, r2, #0` copy for h2. loop.c (-dL): with 18 insns a life-1 constant is
 * "not desirable" once G's pool load has been moved (threshold - 3), so three unmerged 264 pseudos would give the ROM
 * (load/value folded and rematerialised, store's moved): the missing piece is keeping CSE from merging them. An
 * address-taken label between them breaks the loop shape (54); hiding a store offset `o` with asm: 28-44.
 */
#include "global.h"

struct H {
    u32 a;
    u32 count;
    u8 pad[0x100];
    u32 tbl[1];
};

extern struct H *gUnk_08078210;
void sub_08034790();

u32 sub_08006968(u8 *p)
{
    u32 i;

    sub_08034790(p + *(s32 *)(p + 0x70), gUnk_08078210, 0);
    for (i = 0; i < gUnk_08078210->count; i++) {
        struct H *h = gUnk_08078210;
        struct H *h2 = h;
        u32 v = h->tbl[i] + 0x108;
        asm("" : "+r"(h2));
        h2->tbl[i] = (u32)h + v;
    }
    return (u32)gUnk_08078210;
}
