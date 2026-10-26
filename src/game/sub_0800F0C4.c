#include "global.h"

#define DMA3_SET(src, dst, ctrl)                        \
    {                                                   \
        volatile u32 *dma = (volatile u32 *)0x040000D4; \
        dma[0] = (u32)(src);                            \
        dma[1] = (u32)(dst);                            \
        dma[2] = (ctrl);                                \
        dma[2];                                         \
    }

u16 sub_0800F0C4(u32 src, u16 *tileNum, u16 *vramOffset, u16 size)
{
    DMA3_SET(src, 0x06010000 + *vramOffset, 0x84000000 | (size >> 2));
    *vramOffset += size;
    return *tileNum += size >> 5;
}
