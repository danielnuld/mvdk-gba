/* NONMATCHING: registers: &gUnk_030002B0 is kept in a callee-saved reg across the first __divsi3 (ROM reloads it in the second half). Taking &gUnk_030002C8[1] through a block pointer stopped C8 being shared across halves (68 -> 60 diff lines); the same trick for B0 did not help. Also tried: the halves as a static inline (index or pointer params; a s16 *lim param gets hoisted), block pointers for B0/B8/C8 in every combination (best stays 60), the second half duplicated into both arms of the first (110+).
 * Round 7: -dG shows PRE treating the bb0 &gUnk_030002B0 load (LC1) as redundant at the second-half join ("PRE: redundant insn ... reaching reg"); the ROM reloads it, so either the ROM second half uses a different expression/symbol for 0x030002B0 or bb0 does not record it. Not solved. */
#include "global.h"

extern s32 gUnk_030002B0[];
extern s32 gUnk_030002B8[];
extern s32 gUnk_030002C0[];
extern s32 gUnk_030002C8[];
extern s16 gUnk_03001720;
extern s16 gUnk_0300170C;

void sub_080334C4(s32 d)
{
    s32 x = gUnk_030002C0[0];
    s32 y = gUnk_030002C0[1];
    if (gUnk_030002B0[0] == x) {
        gUnk_030002C8[0] = 0;
    } else {
        gUnk_030002B8[0] = x;
        if (x < 0)
            gUnk_030002B8[0] = 0;
        if ((gUnk_030002B8[0] >> 8) + 0xF0 >= gUnk_03001720)
            gUnk_030002B8[0] = (gUnk_03001720 - 0xF0) << 8;
        gUnk_030002C8[0] = (gUnk_030002B8[0] - gUnk_030002B0[0]) / d;
    }
    if (gUnk_030002B0[1] == y) {
        gUnk_030002C8[1] = 0;
    } else {
        gUnk_030002B8[1] = y;
        if (y < 0)
            gUnk_030002B8[1] = 0;
        if ((gUnk_030002B8[1] >> 8) + 0xA0 >= gUnk_0300170C)
            gUnk_030002B8[1] = (gUnk_0300170C - 0xA0) << 8;
        {
        s32 *p = &gUnk_030002C8[1];
        *p = (gUnk_030002B8[1] - gUnk_030002B0[1]) / d;
        }
    }
}
