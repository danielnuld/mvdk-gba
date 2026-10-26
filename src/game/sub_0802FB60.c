#include "player.h"

extern struct OamData gUnk_03000EA0[];
extern struct OamData gUnk_082EC748;

#define DMA3_SET(src, dst, ctrl)                            \
    {                                                       \
        volatile u32 *dma = (volatile u32 *)0x040000D4;     \
        dma[0] = (u32)(src);                                \
        dma[1] = (u32)(dst);                                \
        dma[2] = (ctrl);                                    \
        dma[2];                                             \
    }

void sub_0802FB60(u8 *d, u8 x, u8 y, u16 *oamIndex, u32 unused1, u32 unused2, u8 pal)
{
    u8 j;

    for (j = 0; j < 6; j++) {
        DMA3_SET(&gUnk_082EC748, &gUnk_03000EA0[*oamIndex], 0x84000002);
        gUnk_03000EA0[*oamIndex].x = x - j * 8;
        gUnk_03000EA0[*oamIndex].y = y;
        gUnk_03000EA0[*oamIndex].tileNum = d[j] * 2;
        gUnk_03000EA0[*oamIndex].paletteNum = pal;
        (*oamIndex)++;
    }
}
