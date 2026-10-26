#include "global.h"

struct Unk0C90 {
    u32 x00;
    u32 x04;
    u16 x08;
    u16 x0A;
};

struct Dma {
    u32 src;
    u32 dst;
    u32 ctl;
};

extern struct Unk0C90 gUnk_03000C90;
extern u16 gUnk_040000BA;

void sub_0802C080(void)
{
    struct Dma *d = (struct Dma *)0x040000B0;

    gUnk_040000BA = 0;
    if (gUnk_03000C90.x08 < 3) {
        d->src = gUnk_03000C90.x04;
        d->dst = gUnk_03000C90.x00;
        d->ctl = gUnk_03000C90.x0A | 0xA2600000;
    }
}
