#include "player.h"

extern struct OamData gUnk_03000EA0[];
extern u16 gUnk_03000040;
extern u16 gUnk_03001930;
extern u16 gUnk_0300192C;
extern const u8 gUnk_08617B04[];
extern const u8 gUnk_08617AFC[];

#define DMA3_SET(src, dst, ctrl)                    {                                                   dma[0] = (u32)(src);                            dma[1] = (u32)(dst);                            dma[2] = (ctrl);                                dma[2];                                     }

void sub_080133D4(u8 x, u8 y, u8 n, u16 value, u8 pal)
{
    s32 i;
    s32 base = x + (n - 1) * 8;

    for (i = 0; i < n; i++) {
        volatile u32 *dma = (volatile u32 *)0x040000D4;
        DMA3_SET(gUnk_08617B04 + ((u16)(value % 10) << 5), 0x06010000 + gUnk_0300192C, 0x84000008);
        DMA3_SET(gUnk_08617AFC, &gUnk_03000EA0[gUnk_03000040], 0x84000002);
        gUnk_03000EA0[gUnk_03000040].tileNum = gUnk_03000EA0[gUnk_03000040].tileNum + gUnk_03001930;
        gUnk_03000EA0[gUnk_03000040].x = base - i * 8;
        gUnk_03000EA0[gUnk_03000040].y = y;
        gUnk_03000EA0[gUnk_03000040].paletteNum = gUnk_03000EA0[gUnk_03000040].paletteNum + pal;
        gUnk_03000EA0[gUnk_03000040].priority = 2;
        gUnk_03001930 += 1;
        gUnk_0300192C += 0x20;
        gUnk_03000040++;
        value /= 10;
    }
}
