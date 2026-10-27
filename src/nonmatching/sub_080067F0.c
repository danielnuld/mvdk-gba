/* NONMATCHING: registers only (ROM keeps y0 in a dead r7 and spills the &pt alias in r3 across the call; we keep it in r6)
 * Round 4: for-loop forms and an if-guarded do-while with p set inside: same allocation (alias in r6/r7); the permuter only cheats (early return).. Round 7: if (y0 < y1), the alias p block-scoped inside the guard (puts mov sp after the test as in the ROM but in r7: y0 never gets its own r7 pseudo)
 * Round 8: extra later uses of y0 (`pt[1] = y0;` before `pt[1] = y1`, `y0 = y1`, a y local, `return y0 == y0`) leave the code unchanged; the ROM's r7 copy must be live across the loops at global-alloc time (uses removed later, by combine or copy propagation), so the callee-saved regs run out and p lands in r3. */
#include "global.h"

u8 *sub_08002390();

u32 sub_080067F0(s32 x0, s32 y0, s32 x1, s32 y1)
{
    s32 pt[2];
    s32 a[2];
    s32 b;
    s32 c;
    s32 *p = pt;
    u8 *o;

    pt[1] = y0;
    if (pt[1] < y1) do {
        pt[0] = x0;
        while (pt[0] < x1) {
            o = sub_08002390(pt, a, &b);
            if (o == 0 || o[4] != 8)
                return 0;
            pt[0] += 8;
        }
    } while ((p[1] += 8) < y1);
    pt[1] = y1;
    pt[0] = x0;
    while (pt[0] < x1) {
        o = sub_08002390(pt, a, &c);
        if (o == 0 || o[4] != 8)
            return 0;
        pt[0] += 8;
    }
    return 1;
}
