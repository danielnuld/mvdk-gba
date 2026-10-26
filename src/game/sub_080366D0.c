#include "player.h"

extern struct OamData gUnk_03000EA0[];
extern u16 gUnk_0300192C;
extern u16 gUnk_03001930;
extern u16 gUnk_030002D0;
extern u8 gUnk_06010000[];
extern const u8 gUnk_085D0900[];
extern const u8 gUnk_085D08F8[];

s8 sub_08014A34(void);
void sub_08035CCC(u8, u8, u8, u16);

#define DMA3_SET(src, dst, ctrl)                    {                                                   dma[0] = (u32)(src);                            dma[1] = (u32)(dst);                            dma[2] = (ctrl);                                dma[2];                                     }

void sub_080366D0(void)
{
    volatile u32 *dma = (volatile u32 *)0x040000D4;

    DMA3_SET(gUnk_085D0900, gUnk_06010000 + gUnk_0300192C, 0x84000040);
    DMA3_SET(gUnk_085D08F8, &gUnk_03000EA0[gUnk_030002D0], 0x84000002);
    gUnk_03000EA0[gUnk_030002D0].tileNum += gUnk_03001930;
    gUnk_03000EA0[gUnk_030002D0].x = 0x1A;
    gUnk_03000EA0[gUnk_030002D0].y = 0x86;
    gUnk_03000EA0[gUnk_030002D0].priority = 0;
    gUnk_03001930 += 8;
    gUnk_0300192C += 0x100;
    gUnk_030002D0++;
    sub_08035CCC(0x32, 0x8B, 2, sub_08014A34());
}
