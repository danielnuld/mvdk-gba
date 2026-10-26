/* NONMATCHING: register allocation (-1 and zero constants get r9/r7 instead of r7/spill) */
#include "global.h"

struct Q {
    s32 x00;
    s32 x04;
    s32 x08;
    s32 x0C;
};

struct E {
    s32 x00;
    u8 x04;
    struct Q *x08;
};

struct G {
    u8 pad[0x1C];
    struct E *x1C;
    s32 x20;
};
extern struct G gUnk_030001E8;

void *sub_08034854(u32 size);
struct Q *sub_0802BA00(void);

void sub_08031018(void)
{
    s32 i;
    s32 off;
    s32 z;
    struct G *g;
    void *p;
    if (gUnk_030001E8.x1C != NULL)
        return;
    p = sub_08034854(0x54);
    g = &gUnk_030001E8;
    g->x1C = p;
    z = 0;
    off = 0;
    for (i = 6; i >= 0; i--) {
        struct E *e = (struct E *)((u8 *)g->x1C + off);
        struct Q *q;
        s32 m;
        e->x00 = m = -1;
        q = sub_0802BA00();
        e->x08 = q;
        q->x0C = z;
        q->x08 = z;
        off += 12;
    }
    gUnk_030001E8.x20 = -1;
}
