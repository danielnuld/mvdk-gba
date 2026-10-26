#include "global.h"

extern u32 gUnk_03000008[];

struct Dma {
    u32 src, dst, cnt;
};

void sub_08006D94(void)
{
    if (gUnk_03000008[5] != 0) {
        volatile struct Dma *d = (volatile struct Dma *)0x040000B0;
        d->src = gUnk_03000008[4];
        d->dst = 0x05000000;
        d->cnt = 0x80000100;
        d->cnt;
    }
}
