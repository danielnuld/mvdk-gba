#include "mus.h"

extern void LZ77UnCompWram(const void *, void *);
void sub_080734F8(struct Mus *, void *);

void sub_08073858(struct Mus *p, const void *src)
{
    void *dst = (void *)0x2000000;

    p->x00 = 0;
    LZ77UnCompWram(src, dst);
    sub_080734F8(p, dst);
}
