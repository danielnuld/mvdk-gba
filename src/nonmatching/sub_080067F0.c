/* NONMATCHING: registers only (ROM keeps y0 in a dead r7 and spills the &pt alias in r3 across the call; we keep it in r6)
 * Round 4: for-loop forms and an if-guarded do-while with p set inside: same allocation (alias in r6/r7); the permuter only cheats (early return).. Round 7: if (y0 < y1), the alias p block-scoped inside the guard (puts mov sp after the test as in the ROM but in r7: y0 never gets its own r7 pseudo)
 * Round 8: extra later uses of y0 (`pt[1] = y0;` before `pt[1] = y1`, `y0 = y1`, a y local, `return y0 == y0`) leave the code unchanged; the ROM's r7 copy must be live across the loops at global-alloc time (uses removed later, by combine or copy propagation), so the callee-saved regs run out and p lands in r3.
 * Round 11: `for (pt[1] = y = y0; y < y1; y = pt[1] += 8)` with plain for loops gives 21 lines: mov sp copy after the guard,
 * x0 r6 / x1 r4 as in the ROM; left: no r7 copy of y0, so y1 takes r7 and the sp copy r5 instead of a spill. y0 needs a
 * high-priority global pseudo (beats y1 and the LO_REGS-only sp copy, which then spills): asm("" :: "r"(y0)) x3 after the
 * loop does that (15 lines) but then the first str/cmp use r7, not r1.
 * Round 12 (21 -> 13): asm("" :: "r"(y1)) at the top of the outer loop body: x0 r6 / x1 r4 / y1 r5 and the str/cmp on
 * r1 as in the ROM; left only the dead r7 copy of y0 (so the sp alias takes r7 instead of r3 + spill). asm uses of y0
 * after the loops / at the end make it live in r7 or r8 but then the entry str/cmp use that register, not r1 (15-22).
 * Round 13: `y = y0; asm("" : "+r"(y))` before the loop and/or an asm use of y0 at the end: 22-26 (worse).
 * Round 14 (13 -> 4): global priorities tuned with code-free asm uses at the end: asm(x0) (x0 just above y0), 2 empty
 * asm("") fillers (count in y0 live_length), 5x asm(y0): y0 now gets r7 and the alias spills to r3 as in the ROM. Left:
 * the entry str/cmp use r7 (ROM r1). In the ROM they read r1 though y0 is in r7: not reload_cse (it never replaces
 * register operands) and combine substitutes a hard reg only into an adjacent insn; with y0 in r8 reload inheritance
 * gives str r1 but cmp r8. A y copy with asm("+r"): local y gets r0 (adds r0, r7). Searched 0-6 asm(y0) plain/do-while,
 * 0-2 asm(x0), 0-8 fillers on 3 loop forms: best 4.
 * Round 15: wrapping the body in a static inline with the 4 params (outer pseudos die at the inline's param copies):
 * without the asm tricks str/cmp read r1 as in the ROM but y0's r7 copy disappears (31); with them: same 4; an
 * extra asm use of the outer y0 after the call / a `yy = y0` copy passed in: 22-31. A separate `yc = y0` copy for
 * the asm uses: CSE makes yc canonical (longer-lived), 22.
 */
#include "global.h"

u8 *sub_08002390();
u32 sub_080067F0(s32 x0, s32 y0, s32 x1, s32 y1)
{
    s32 pt[2]; s32 a[2]; s32 b; s32 c; u8 *o;
    s32 y;
    for (pt[1] = y = y0; y < y1; y = (pt[1] += 8)) {
        asm("" :: "r"(y1));
        for (pt[0] = x0; pt[0] < x1; pt[0] += 8) {
            o = sub_08002390(pt, a, &b);
            if (o == 0 || o[4] != 8) return 0;
        }
    }
    pt[1] = y = y1;
    for (pt[0] = x0; pt[0] < x1; pt[0] += 8) {
        o = sub_08002390(pt, a, &c);
        if (o == 0 || o[4] != 8) return 0;
    }
    asm("" :: "r"(x0)); asm(""); asm(""); asm("" :: "r"(y0)); asm("" :: "r"(y0)); asm("" :: "r"(y0)); asm("" :: "r"(y0)); asm("" :: "r"(y0));
    return 1;
}
