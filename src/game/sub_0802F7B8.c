#include "global.h"

struct E {
    s32 x0;
    s32 x4;
    s32 x8;
    u8 d[8];
};

struct T {
    s32 n;
};

struct P {
    struct E e[4];
    struct T *x50;
};

extern s8 gUnk_03000DDC;
extern s8 gUnk_03000DE4;
extern u8 gUnk_03000DD4;

void sub_0802FB18(u8 *buf, u32 n);

s32 sub_0802F7B8(struct P *p, s32 amount)
{
    struct E *last = &p->e[p->x50->n - 2];
    s32 total = 0;
    s32 i;

    for (i = 0; i < p->x50->n - 2; i++) {
        struct E *q = &p->e[i];
        s32 v = q->x4 - amount;

        if (v < 0) {
            total += q->x4;
            q->x4 = 0;
        } else {
            q->x4 = v;
            total += amount;
        }
        sub_0802FB18(q->d, q->x4);
    }
    last->x0 += total;
    if (gUnk_03000DDC == 0) {
        if (last->x0 > last[1].x0) {
            last[1].x0 = last->x0;
            gUnk_03000DE4 = 1;
        }
    }
    if (last->x0 >= last->x4) {
        amount = 0;
        last->x0 = last->x4;
        gUnk_03000DDC = 1;
        if (gUnk_03000DE4 == 0) gUnk_03000DD4 = 1;
    }
    sub_0802FB18(last->d, last->x0);
    sub_0802FB18(last[1].d, last[1].x0);
    return amount;
}
