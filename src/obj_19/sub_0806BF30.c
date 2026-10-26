#include "obj19.h"

extern struct OamData gUnk_03000EA0[];
extern const u8 gUnk_0820850C[];

#define DMA3_SET(src, dst, ctrl)                        \
    {                                                   \
        volatile u32 *dma = (volatile u32 *)0x040000D4; \
        dma[0] = (u32)(src);                            \
        dma[1] = (u32)(dst);                            \
        dma[2] = (ctrl);                                \
        dma[2];                                         \
    }

void sub_0806BF30(u16 *oamIndex)
{
    if (gUnk_030006E4->x00->x04 <= 8) {
        DMA3_SET(gUnk_0820850C, &gUnk_03000EA0[*oamIndex], 0x84000002);
        gUnk_03000EA0[*oamIndex].tileNum = gUnk_030006E4->x1A0;
        gUnk_03000EA0[*oamIndex].x = gUnk_030006E4->x180 >> 8;
        gUnk_03000EA0[*oamIndex].y = gUnk_030006E4->x184 >> 8;
        gUnk_03000EA0[*oamIndex].priority = 3;
        gUnk_03000EA0[*oamIndex].hFlip = 1;
        (*oamIndex)++;
        DMA3_SET(gUnk_0820850C, &gUnk_03000EA0[*oamIndex], 0x84000002);
        gUnk_03000EA0[*oamIndex].tileNum = gUnk_030006E4->x1A0;
        gUnk_03000EA0[*oamIndex].x = gUnk_030006E4->x188 >> 8;
        gUnk_03000EA0[*oamIndex].y = gUnk_030006E4->x18C >> 8;
        gUnk_03000EA0[*oamIndex].priority = 3;
        (*oamIndex)++;
    }
}
