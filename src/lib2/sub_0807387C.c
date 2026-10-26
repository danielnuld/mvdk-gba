#include "mus.h"

void sub_080735D0(struct Mus *);

void sub_0807387C(struct Mus *p, s32 a, s32 b, u8 *c)
{
    s32 i;

    p->x4E8 = a;
    p->x4EE = b;
    if (c) {
        for (i = 0; i < 3; i++)
            p->x510[i] = c[i];
    } else {
        u8 *q;
        u8 z = 0;
        i = 2;
        q = &p->x510[2];
        for (; i >= 0; i--)
            *q-- = z;
    }
    sub_080735D0(p);
}
