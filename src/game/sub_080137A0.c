#include "player.h"

struct FrameEnt {
    u8 pad[2];
    s8 xOff;
    s8 yOff;
    u8 pad2[0x20];
};

struct FrameSet {
    u8 pad[0xC];
    struct FrameEnt *ents;
    const u32 *oam;
};

extern struct OamData gUnk_03000EA0[];
extern u16 gUnk_03000040;

#define DMA3_SET(src, dst, ctrl)                    {                                                   dma[0] = (u32)(src);                            dma[1] = (u32)(dst);                            dma[2] = (ctrl);                                dma[2];                                     }

void sub_080137A0(struct FrameSet *f, u16 tile, u8 idx, s32 pal, u8 flip, s16 x, u16 y)
{
    volatile u32 *dma = (volatile u32 *)0x040000D4;

    DMA3_SET(f->oam, &gUnk_03000EA0[gUnk_03000040], 0x84000002);
    gUnk_03000EA0[gUnk_03000040].tileNum = gUnk_03000EA0[gUnk_03000040].tileNum + tile;
    gUnk_03000EA0[gUnk_03000040].paletteNum = pal;
    gUnk_03000EA0[gUnk_03000040].x = x + f->ents[idx].xOff;
    gUnk_03000EA0[gUnk_03000040].y = y + f->ents[idx].yOff;
    gUnk_03000EA0[gUnk_03000040].hFlip = flip;
    gUnk_03000EA0[gUnk_03000040].priority = 2;
    gUnk_03000040++;
}
