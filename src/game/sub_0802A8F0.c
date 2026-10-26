#include "player.h"

struct Item {
    s16 x00;
    u16 x02;
    u8 pad04[2];
    u16 x06;
    u16 x08;
    u8 pad0A[6];
    u32 x10;
    u32 x14;
};
struct Group {
    struct Item *items;
    s16 count;
    s16 pad;
};
extern struct Group gUnk_0807A92C[];
extern u8 gUnk_03000133;
extern struct OamData gUnk_03000EA0[];

#define DMA3_SET(src, dst, ctrl) { dma[0] = (u32)(src); dma[1] = (u32)(dst); dma[2] = (ctrl); dma[2]; }

void sub_0802A8F0(u16 *idx, u16 *tile, u16 *vram)
{
    s16 i;

    for (i = 0; i < gUnk_0807A92C[gUnk_03000133].count; i++) {
        struct Item *it = &gUnk_0807A92C[gUnk_03000133].items[i];
        volatile u32 *dma = (volatile u32 *)0x040000D4;
        DMA3_SET(it->x14, *vram + 0x06010000, (it->x08 >> 2) | 0x84000000);
        DMA3_SET(it->x10, &gUnk_03000EA0[*idx], 0x84000002);
        gUnk_03000EA0[*idx].tileNum = *tile;
        gUnk_03000EA0[*idx].x = it->x00;
        gUnk_03000EA0[*idx].y = it->x02;
        gUnk_03000EA0[*idx].priority = 0;
        *tile += it->x06;
        *vram += it->x08;
        (*idx)++;
    }
}
