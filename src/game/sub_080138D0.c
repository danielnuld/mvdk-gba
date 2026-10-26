#include "player.h"

struct FrameEnt {
    u8 count;
    u8 pad[1];
    s8 xOff;
    s8 yOff;
    u8 pad2[0x20];
};

struct FrameSet {
    u8 pad[4];
    u16 x4;
    u16 tiles;
    u16 bytes;
    u8 padA[2];
    struct FrameEnt *ents;
    const u32 *oam;
    const u8 *gfx;
};

extern struct OamData gUnk_03000EA0[];
extern u16 gUnk_03000040;
extern u16 gUnk_03001930;
extern u16 gUnk_0300192C;

#define DMA3_SET(src, dst, ctrl)                    {                                                   dma[0] = (u32)(src);                            dma[1] = (u32)(dst);                            dma[2] = (ctrl);                                dma[2];                                     }

void sub_080138D0(struct FrameSet *f, u8 idx, s8 pal, s16 x, u16 y)
{
    volatile u32 *dma = (volatile u32 *)0x040000D4;

    DMA3_SET(f->gfx + f->ents[idx].count * f->x4 * 4, 0x06010000 + gUnk_0300192C, 0x84000000 | (f->bytes >> 2));
    DMA3_SET(f->oam, &gUnk_03000EA0[gUnk_03000040], 0x84000002);
    gUnk_03000EA0[gUnk_03000040].tileNum = gUnk_03000EA0[gUnk_03000040].tileNum + gUnk_03001930;
    gUnk_03000EA0[gUnk_03000040].x = x + f->ents[idx].xOff;
    gUnk_03000EA0[gUnk_03000040].y = y + f->ents[idx].yOff;
    if (pal > 1)
        gUnk_03000EA0[gUnk_03000040].paletteNum = pal;
    else
        gUnk_03000EA0[gUnk_03000040].paletteNum = gUnk_03000EA0[gUnk_03000040].paletteNum + pal;
    gUnk_03000EA0[gUnk_03000040].priority = 2;
    gUnk_03001930 += f->tiles;
    gUnk_0300192C += f->bytes;
    gUnk_03000040++;
}
