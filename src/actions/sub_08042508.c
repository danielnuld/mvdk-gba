#include "player.h"

extern struct { u8 pad[0x20]; u32 x20; u32 x24; } gUnk_03001A70;
extern u8 gUnk_082E6768[];
extern u8 gUnk_082E8198[];

#define DMA3_SET(src, dst, ctrl)                            \
    {                                                       \
        volatile u32 *dma = (volatile u32 *)0x040000D4;     \
        dma[0] = (u32)(src);                                \
        dma[1] = (u32)(dst);                                \
        dma[2] = (ctrl);                                    \
        dma[2];                                             \
    }

void sub_08042508(u16 *tileNum, u16 *vramOffset)
{
    u32 t;

    gUnk_03001A70.x24 = *tileNum;
    DMA3_SET(gUnk_082E6768, 0x06010000 + *vramOffset, 0x84000040);
    t = *tileNum + 8;
    gUnk_03001A70.x20 = (u16)t;
    *vramOffset += 0x100;
    DMA3_SET(gUnk_082E8198, 0x06010000 + *vramOffset, 0x84000040);
    *tileNum = t + 8;
    *vramOffset += 0x100;
}
