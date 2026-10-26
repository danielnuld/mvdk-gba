#include "player.h"

extern u8 gUnk_03000B78;
extern struct OamData gUnk_03000EA0[];
extern const u8 gUnk_082E8908[];
extern const u8 gUnk_082E8900[];

#define DMA3_SET(src, dst, ctrl)                            \
    {                                                       \
        volatile u32 *dma = (volatile u32 *)0x040000D4;     \
        dma[0] = (u32)(src);                                \
        dma[1] = (u32)(dst);                                \
        dma[2] = (ctrl);                                    \
        dma[2];                                             \
    }

u32 sub_080322A8(u16 *oi, u16 *tile, u16 *vram)
{
    if (gUnk_03000B78 != 0) {
        DMA3_SET(gUnk_082E8908, 0x06010000 + *vram, 0x84000040);
        DMA3_SET(gUnk_082E8900, &gUnk_03000EA0[*oi], 0x84000002);
        gUnk_03000EA0[*oi].tileNum = *tile;
        gUnk_03000EA0[*oi].x = 0xC8;
        gUnk_03000EA0[*oi].y = 0x8C;
        gUnk_03000EA0[*oi].priority = 0;
        *tile += 8;
        *vram += 0x100;
        *oi += 1;
    }
}
