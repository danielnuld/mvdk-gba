#include "player.h"

struct SprEntry {
    u8 x00;
    u8 x01;
    s8 x02;
    u8 x03;
    u8 pad_04[0x20];
};

struct SprSet {
    u8 pad_00[0xC];
    struct SprEntry *x0C;
    const u8 *x10;
};

extern struct OamData gUnk_03000EA0[];
extern u16 gUnk_030002D0;

#define DMA3_SET(src, dst, ctrl)                    {                                                   dma[0] = (u32)(src);                            dma[1] = (u32)(dst);                            dma[2] = (ctrl);                                dma[2];                                     }

/* sub_080361CC, and the palette number goes up by one */
void sub_080362C4(struct SprSet *set, u16 a, u8 idx, u8 pri, s16 x, u16 y)
{
    volatile u32 *dma = (volatile u32 *)0x040000D4;

    DMA3_SET(set->x10, &gUnk_03000EA0[gUnk_030002D0], 0x84000002);
    gUnk_03000EA0[gUnk_030002D0].tileNum += a;
    gUnk_03000EA0[gUnk_030002D0].paletteNum += 1;
    gUnk_03000EA0[gUnk_030002D0].x = x + set->x0C[idx].x02;
    gUnk_03000EA0[gUnk_030002D0].y = y + set->x0C[idx].x03;
    gUnk_03000EA0[gUnk_030002D0].priority = pri;
    gUnk_030002D0++;
}
