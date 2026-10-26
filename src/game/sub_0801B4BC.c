#include "global.h"

struct E {
    u16 w;
    u16 pad;
};

struct Rec {
    u8 pad[8];
    struct E e[1];
};

struct Item {
    u32 x0;
    u32 x4;
    u8 x8;
    u8 x9;
    u16 xA;
    struct Rec *xC;
};

struct Dma {
    volatile u32 src;
    volatile u32 dst;
    volatile u32 cnt;
};

extern struct Item *gUnk_03000098;
extern s32 gUnk_0300009C;

void sub_0801B4BC(void)
{
    s32 i;

    for (i = 0; i < gUnk_0300009C; i++) {
        struct Item *it = &gUnk_03000098[i];
        struct Dma *d = (struct Dma *)0x040000D4;
        d->src = it->x0 + it->xC->e[it->x8].w;
        d->dst = it->x4;
        d->cnt = (it->x9 >> 1) | 0x80000000;
        d->cnt;
    }
}
