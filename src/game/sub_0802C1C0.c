#include "global.h"

struct Unk0D20 {
    u32 x00;
    u32 x04;
    u32 x08;
    u32 x0C;
    u16 x10;
    u16 x12;
};

#define DMA3_SET(src, dst, ctrl)                        \
    {                                                   \
        volatile u32 *dma = (volatile u32 *)0x040000D4; \
        dma[0] = (u32)(src);                            \
        dma[1] = (u32)(dst);                            \
        dma[2] = (ctrl);                                \
        dma[2];                                         \
    }

void sub_0802C1C0(struct Unk0D20 *p)
{
    struct Unk0D20 *h = p;

    if (p->x12 & 2)
        DMA3_SET(p->x08, 0x05000000, 0x84000080);
    if (h->x12 & 1)
        DMA3_SET(h->x0C, 0x05000200, 0x84000080);
}
