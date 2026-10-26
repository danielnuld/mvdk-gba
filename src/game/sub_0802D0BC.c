#include "global.h"

struct Pair {
    u8 *a;
    u8 *b;
};

struct Unk0170 {
    struct Pair pair[3];
    u32 x18;
};

extern struct Unk0170 gUnk_03000170;

void sub_0802D0BC(u8 *p, u32 stride)
{
    struct Unk0170 *g = &gUnk_03000170;
    struct Pair *q;
    s32 i;

    g->x18 = stride;
    q = g->pair;
    for (i = 2; i >= 0; i--) {
        q->a = p;
        p += p[0xB] * stride;
        q->b = p;
        q++;
    }
}
