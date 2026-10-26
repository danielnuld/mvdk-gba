#include "player.h"

struct OamCtx {
    u8 pad0[2];
    u16 index;
};

struct Part {
    u8 frame;
    u8 pad1[0x23];
};

struct Sprite {
    s16 x;
    u16 y;
    u16 w;
    u16 tiles;
    u16 vramSize;
    struct Part *parts;
    u32 oamSrc;
    u32 vramSrc;
};

extern u16 gUnk_0300192C;
extern u16 gUnk_03001930;
extern struct OamCtx *gUnk_03000094;
extern struct OamData gUnk_03000EA0[];

#define DMA3_SET(src, dst, ctrl)                         {                                                        volatile u32 *dma = (volatile u32 *)0x040000D4;         dma[0] = (u32)(src);                                 dma[1] = (u32)(dst);                                 dma[2] = (ctrl);                                     dma[2];                                          }

void sub_080187C0(struct Sprite *s, u8 k, u8 pal)
{
    DMA3_SET(s->vramSrc + s->parts[k].frame * s->w * 4, 0x06010000 + gUnk_0300192C, (s->vramSize >> 2) | 0x84000000);
    DMA3_SET(s->oamSrc, &gUnk_03000EA0[gUnk_03000094->index], 0x84000002);
    gUnk_03000EA0[gUnk_03000094->index].tileNum = gUnk_03001930;
    gUnk_03000EA0[gUnk_03000094->index].x = s->x;
    *(u8 *)&gUnk_03000EA0[gUnk_03000094->index] = s->y;
    gUnk_03000EA0[gUnk_03000094->index].paletteNum = pal;
    gUnk_03000EA0[gUnk_03000094->index].priority = 2;
    gUnk_03001930 += s->tiles;
    gUnk_0300192C += s->vramSize;
    gUnk_03000094->index++;
}
