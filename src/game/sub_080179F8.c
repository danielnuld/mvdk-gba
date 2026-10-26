#include "player.h"

struct OamCtx {
    u8 pad0[2];
    u16 index;
    u8 pad4[0xA];
    u16 tile0E;
};

struct Frame {
    u8 pad0[0x10];
    u32 src;
    u8 pad14[4];
};

extern s8 gUnk_03000081;
extern struct Frame gUnk_08078CC4[];
extern struct OamCtx *gUnk_03000094;
extern struct OamData gUnk_03000EA0[];

#define DMA3_SET(src, dst, ctrl)                         {                                                        volatile u32 *dma = (volatile u32 *)0x040000D4;         dma[0] = (u32)(src);                                 dma[1] = (u32)(dst);                                 dma[2] = (ctrl);                                     dma[2];                                          }

u8 sub_08014BD0(void);

void sub_080179F8(void)
{
    s8 i = 0;

    if (gUnk_03000081 == 6)
        i = 1;
    if (!sub_08014BD0())
        return;
    DMA3_SET(gUnk_08078CC4[i].src, &gUnk_03000EA0[gUnk_03000094->index], 0x84000002);
    gUnk_03000EA0[gUnk_03000094->index].tileNum += gUnk_03000094->tile0E;
    gUnk_03000EA0[gUnk_03000094->index].x = 0xB8;
    *(u8 *)&gUnk_03000EA0[gUnk_03000094->index] = 0xFC;
    gUnk_03000EA0[gUnk_03000094->index].priority = 0;
    gUnk_03000094->index++;
}
