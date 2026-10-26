/* NONMATCHING: ROM's second inner loop counts i up (adds/cmp/blt) while ours becomes a count-down; x2/val registers swapped; address sum order (G+C)+idx */
#include "global.h"

extern u32 gUnk_0807820C;

void sub_08006C5C(s32 x, s32 y0, s32 x2, s32 y2, u32 val)
{
    s32 y, i;

    for (y = y0; y <= y0; y++) {
        for (i = x; i < x2; i++)
            ((u16 *)(gUnk_0807820C + 0x400C))[y * 64 + i] = val;
    }
    if (val > 4)
        val = 0xe;
    for (; y < y2; y++) {
        for (i = x; i < x2; i++)
            ((u16 *)(gUnk_0807820C + 0x400C))[y * 64 + i] = val;
    }
}
