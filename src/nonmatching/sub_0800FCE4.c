/* NONMATCHING: 2 diff lines: the a == 1 test reads the dead copy of a (cmp r7, ROM cmp r3). Round 5: wrapping the a == 4 test in do { } while (0) raises a's zero-extension temp above b (ROM r3/r5). cse2 then still canonicalises the a == 1 test to the user-var copy (a == 0 and a == 4 use the temp). Tried on top: (u8)a / (s32)a / 1 == a / !(a ^ 1) / a - 1 == 0, if (a != 1) return 0, a nested single-case switch (a), switch (a) { case 0 } + default chain, separate ifs; full switch on 0/4/1 still gives the cmp #1-first tree (case values 1, 4 are control chars, so no cost table).
 * Round 8: also tried wrapping the a == 1 test / the a == 0 if-else / both tests in (nested) do-while(0), a != 4 && a == 1, (u8)(a - 1) == 0, a <= 1, a goto into the a == 1 block, a two-case switch (4, 1) in the else (case 4 folds into default), the a == 1 branch written with a return per arm like the a == 0 one (96).
 * Round 11: -ds/-dt dumps: cse1 leaves a == 4 on the zext pseudo (22) and a == 1 on the copy (24); cse2 then swaps
 * them (the zext now sets 24, 22 = 24) and rewrites only its own path, so a == 1 ends on the copy. The ROM's dead
 * `adds r7, r3` looks like a copy whose uses reload_cse_regs rewrote (same basic block). Tried empty asm ("r"(a)) /
 * address-taken labels at the top, before a == 0 and between the a == 4 / a == 1 tests: 2-30 lines; permuter 600 s:
 * only behaviour-changing outputs.
 * Round 12: greedy empty-asm ("+r"/"r" on a, b, c) and address-taken label insertion at 37 points: never below 2;
 * u32 a_ / u8 a_ with `u8 a = a_;` copies: 8-30.
 * Round 13: -ds/-dt traces: cse1 rewrites only the a == 1 test to the copy (24), cse2 swaps the zext/copy and
 * leaves a == 1 on the copy; a local copy `T m = a` (T = u8/u16/s16/u32/s32/int) used by any subset of the
 * three tests, with and without the do-while(0): never below 2. 
 * Round 14: not worked (time).
 */
#include "global.h"

struct Slot {
    u8 x0, x1, x2;
    u8 flags;
    u8 x4, x5, x6, x7;
};

struct Big {
    u8 pad[0x10];
    struct Slot a[0x30];
    struct Slot c[0x30];
};

extern struct Big *gUnk_08078900;
extern u8 *gUnk_080788F4;
extern s8 gUnk_03000BB4;

u8 sub_0800FCE4(u8 a, u8 b, u8 c)
{
    struct Big *p = (struct Big *)((u8 *)gUnk_08078900 + *gUnk_080788F4 * 0x37C);
    u8 v;

    if (gUnk_03000BB4 != 0)
        return 0;
    if (a == 0) {
        if (c > 7)
            c = 7;
        if (b > 5)
            b = 5;
        if (!(p->a[b * 8 + c].flags & 0x80))
            return 0;
        if (c == 6) {
            if ((p->a[b * 8 + 6].flags & 7) <= 5)
                return 0;
            if (p->a[b * 8 + 6].flags & 0x40)
                return 1;
            return 0;
        }
        if (c == 7) {
            if ((p->a[b * 8 + 7].flags & 7) <= 5)
                return 0;
            if (p->a[b * 8 + 7].flags & 0x40)
                return 1;
            return 0;
        }
        v = p->a[b * 8 + c].x1 * 2 + p->a[b * 8 + c].x0;
        v = v + p->a[b * 8 + c].x2 * 4;
        if (v <= 6)
            return 0;
        if (p->a[b * 8 + c].flags & 0x40)
            return 1;
        return 0;
    } else {
    do { if (a == 4) return 0; } while (0);
    if (a == 1) {
        if (c > 6)
            c = 6;
        if (b > 5)
            b = 5;
        if (!(p->c[b * 8 + c].flags & 0x80))
            return 0;
        if (c == 6) {
            if ((p->c[b * 8 + 6].flags & 7) <= 5)
                return 0;
        } else {
            v = p->c[b * 8 + c].x0 + p->c[b * 8 + c].x1 * 2;
            v = v + p->c[b * 8 + c].x2 * 4;
            if (v <= 6)
                return 0;
        }
        if (p->c[b * 8 + c].flags & 0x40)
            return 1;
        return 0;
    }
    }
    return 0;
}
