#include "mus.h"

void sub_080738D4(struct Mus *p, s32 i)
{
    u32 v;

    if (p->x510[i] == 0)
        i = 7 - i;
    else
        i = p->x510[i] - 1;
    v = p->a[i];
    if (v > 1)
        ((u8 *)v)[0x1D] &= 0xFE;
    p->a[i] = 1;
}
