#include "player.h"

struct Src {
    u8 pad0[0x10];
    u32 x10;
};

struct Cnt {
    u8 pad0[2];
    u16 x02;
    u8 pad4[0x16];
    u16 x1A;
};

extern struct Cnt *gUnk_03000094;
extern struct OamData gUnk_03000EA0[];
extern s8 gUnk_03000083;

#define DMA3_SET(src, dst, ctrl)                        \
    {                                                   \
        volatile u32 *dma = (volatile u32 *)0x040000D4; \
        dma[0] = (u32)(src);                            \
        dma[1] = (u32)(dst);                            \
        dma[2] = (ctrl);                                \
        dma[2];                                         \
    }

void sub_08018E38(struct Src *s, u16 x, u16 y)
{
    if (gUnk_03000083 == 0) {
        s16 xx = x;
        DMA3_SET(s->x10, &gUnk_03000EA0[gUnk_03000094->x02], 0x84000002);
        gUnk_03000EA0[gUnk_03000094->x02].tileNum = gUnk_03000094->x1A;
        gUnk_03000EA0[gUnk_03000094->x02].x = xx;
        gUnk_03000EA0[gUnk_03000094->x02].y = y;
        gUnk_03000EA0[gUnk_03000094->x02].priority = 0;
        gUnk_03000094->x02++;
    }
}
