#include "player.h"

struct OamCtx {
    u8 pad0[2];
    u16 index;
    u8 pad4[14];
    u16 tile12;
};

struct OamSrc {
    s16 x;
    u16 y;
    u8 pad4[0xC];
    u32 src;
};

extern struct OamCtx *gUnk_03000094;
extern struct OamData gUnk_03000EA0[];

#define DMA3_SET(src, dst, ctrl)                         {                                                        volatile u32 *dma = (volatile u32 *)0x040000D4;         dma[0] = (u32)(src);                                 dma[1] = (u32)(dst);                                 dma[2] = (ctrl);                                     dma[2];                                          }

void sub_08018528(struct OamSrc *s, u32 pal)
{
    DMA3_SET(s->src, &gUnk_03000EA0[gUnk_03000094->index], 0x84000002);
    gUnk_03000EA0[gUnk_03000094->index].tileNum = gUnk_03000094->tile12;
    gUnk_03000EA0[gUnk_03000094->index].x = s->x;
    *(u8 *)&gUnk_03000EA0[gUnk_03000094->index] = s->y;
    gUnk_03000EA0[gUnk_03000094->index].paletteNum = pal;
    gUnk_03000EA0[gUnk_03000094->index].priority = 2;
    gUnk_03000094->index++;
}
