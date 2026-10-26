#include "player.h"

struct SprEntry {
    u8 x00;
    u8 x01;
    s8 x02;
    u8 x03;
    u8 pad_04[0x20];
};

struct SprSet {
    u8 pad_00[4];
    u16 x04;
    u16 x06;
    u16 x08;
    u8 pad_0A[2];
    struct SprEntry *x0C;
    const u8 *x10;
    const u8 *x14;
};

extern struct OamData gUnk_03000EA0[];
extern u16 gUnk_030002D0;
extern u16 gUnk_0300192C;
extern u16 gUnk_03001930;
extern u8 gUnk_06010000[];

#define DMA3_SET(src, dst, ctrl)                    {                                                   dma[0] = (u32)(src);                            dma[1] = (u32)(dst);                            dma[2] = (ctrl);                                dma[2];                                     }

/* sub_08035F4C with the tiles of entry idx as the source (as sub_08035E2C) */
void sub_08036084(struct SprSet *set, u8 idx, u8 pri, s16 x, u16 y)
{
    volatile u32 *dma = (volatile u32 *)0x040000D4;

    DMA3_SET(set->x14 + set->x0C[idx].x00 * set->x04 * 4, gUnk_06010000 + gUnk_0300192C, 0x84000000 | set->x08 >> 2);
    DMA3_SET(set->x10, &gUnk_03000EA0[gUnk_030002D0], 0x84000002);
    gUnk_03000EA0[gUnk_030002D0].tileNum += gUnk_03001930;
    gUnk_03000EA0[gUnk_030002D0].x = x + set->x0C[idx].x02;
    gUnk_03000EA0[gUnk_030002D0].y = y + set->x0C[idx].x03;
    gUnk_03000EA0[gUnk_030002D0].priority = pri;
    gUnk_03001930 += set->x06;
    gUnk_0300192C += set->x08;
    gUnk_030002D0++;
}
