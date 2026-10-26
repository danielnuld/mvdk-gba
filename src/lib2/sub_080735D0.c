#include "mus.h"

void sub_080735D0(struct Mus *p)
{
    s32 i;

    p->x500 = 0;
    p->x504 = 0;
    p->x4EA = p->x00->x40 * 50 / 125;
    p->x4EC = p->x00->x3E;
    p->x508 = (p->x4EC << 14) / p->x4EA;
    p->x50C = p->x508 / p->x4EC;
    p->x4F6 = 0;
    p->x4F4 = 0;
    p->x4FC = 0;
    p->x4F0 = -1;
    p->x4F8 = -1;
    p->x4F2 = 0;
    for (i = 0; i < p->x4FB; i++)
        if (p->a[i] != 1)
            p->a[i] = 0;
}
