#include "global.h"

struct E {
    u8 pad[0xB];
    u8 x0B;
};
struct G {
    struct E *a[6];
    u32 x18;
};
extern struct G gUnk_03000C40;

void sub_0802BB20(struct E *e, u32 n)
{
    struct G *g = &gUnk_03000C40;
    struct E **p;
    s32 i;
    g->x18 = n;
    p = g->a;
    for (i = 2; i >= 0; i--) {
        p[0] = e;
        e = (struct E *)((u8 *)e + e->x0B * n);
        p[1] = e;
        p += 2;
    }
}
