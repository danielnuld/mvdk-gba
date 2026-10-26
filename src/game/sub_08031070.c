#include "global.h"

struct Ent {
    u8 pad[0xB];
    u8 x0B;
};

struct G {
    struct Ent *a[3][2];
    s32 x18;
};
extern struct G gUnk_030001E8;

void sub_08031070(struct Ent *p, s32 stride)
{
    s32 i;
    struct Ent **d;
    struct G *g = &gUnk_030001E8;
    g->x18 = stride;
    d = g->a[0];
    for (i = 2; i >= 0; i--) {
        d[0] = p;
        p = (struct Ent *)((u8 *)p + stride * p->x0B);
        d[1] = p;
        d += 2;
    }
}
