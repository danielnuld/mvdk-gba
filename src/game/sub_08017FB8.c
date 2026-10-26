#include "player.h"

struct OamCtx {
    u8 pad0[2];
    u16 index;
};

extern u16 gUnk_0300192C;
extern u16 gUnk_03001930;
extern s8 gUnk_03000BBC;
extern struct OamCtx *gUnk_03000094;
extern struct OamData gUnk_03000EA0[];

void sub_08017E4C(u32, u32, u32, u32);

#define DMA3_SET(src, dst, ctrl)                         {                                                        volatile u32 *dma = (volatile u32 *)0x040000D4;         dma[0] = (u32)(src);                                 dma[1] = (u32)(dst);                                 dma[2] = (ctrl);                                     dma[2];                                          }

void sub_08017FB8(void)
{
    DMA3_SET(0x085D0900, 0x06010000 + gUnk_0300192C, 0x84000040);
    DMA3_SET(0x085D08F8, &gUnk_03000EA0[gUnk_03000094->index], 0x84000002);
    gUnk_03000EA0[gUnk_03000094->index].tileNum += gUnk_03001930;
    gUnk_03000EA0[gUnk_03000094->index].x = 8;
    *(u8 *)&gUnk_03000EA0[gUnk_03000094->index] = 0x88;
    gUnk_03000EA0[gUnk_03000094->index].priority = 0;
    gUnk_03001930 += 8;
    gUnk_0300192C += 0x100;
    gUnk_03000094->index++;
    sub_08017E4C(0x22, 0x8C, 2, (u16)gUnk_03000BBC);
}
