#include "player.h"

struct Src {
    u8 pad0[4];
    u16 x04;
    u16 x06;
    u16 x08;
    u8 *x0C;
    u32 x10;
    u32 x14;
};

struct Cnt {
    u16 x00;
    u16 x02;
};

extern struct Cnt *gUnk_03000094;
extern struct OamData gUnk_03000EA0[];
extern u16 gUnk_03001930;
extern u16 gUnk_0300192C;

#define DMA3_SET(src, dst, ctrl)                        \
    {                                                   \
        volatile u32 *dma = (volatile u32 *)0x040000D4; \
        dma[0] = (u32)(src);                            \
        dma[1] = (u32)(dst);                            \
        dma[2] = (ctrl);                                \
        dma[2];                                         \
    }

void sub_08018BE8(struct Src *s, u8 id, u32 pal, u16 x, u8 y)
{
    DMA3_SET(s->x14 + s->x0C[id * 0x24] * s->x04 * 4, 0x06010000 + gUnk_0300192C, (s->x08 >> 2) | 0x84000000);
    DMA3_SET(s->x10, &gUnk_03000EA0[gUnk_03000094->x02], 0x84000002);
    gUnk_03000EA0[gUnk_03000094->x02].tileNum = gUnk_03001930;
    gUnk_03000EA0[gUnk_03000094->x02].x = x;
    gUnk_03000EA0[gUnk_03000094->x02].y = y;
    gUnk_03000EA0[gUnk_03000094->x02].paletteNum = pal;
    gUnk_03000EA0[gUnk_03000094->x02].priority = 2;
    gUnk_03001930 += s->x06;
    gUnk_0300192C += s->x08;
    gUnk_03000094->x02++;
}
