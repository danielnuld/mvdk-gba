#include "mus.h"

void sub_08073914(struct Mus *p, s32 i)
{

    if (p->x510[i] == 0)
        i = 7 - i;
    else
        i = p->x510[i] - 1;
    if (p->a[i] == 1)
        p->a[i] = 0;
}
