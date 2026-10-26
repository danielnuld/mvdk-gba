#include "global.h"

void sub_080065B4(s32 x, s32 y, u16 *r, u16 *base, s32 shift, u16 val)
{
    s32 yend = y + r[1];
    s32 xend = x + r[0];

    while (y < yend) {
        s32 idx = (y << shift) + x;
        s32 xx = x;
        y++;
        for (; xx < xend; xx++, idx++)
            base[idx] = val;
    }
}
