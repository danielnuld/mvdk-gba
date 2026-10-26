#include "player.h"

extern u8 gUnk_03000152;
extern u8 gUnk_03000153;
extern u8 gUnk_03000154;
extern u8 gUnk_03000155;
extern u8 gUnk_03000156;
extern u8 gUnk_03000157;
extern struct OamData gUnk_03000EA0[];
extern u8 gUnk_08342EB4[];
extern u8 gUnk_08342EAC[];

#define DMA3_SET(src, dst, ctrl) { dma[0] = (u32)(src); dma[1] = (u32)(dst); dma[2] = (ctrl); dma[2]; }

void sub_0802B31C(u16 *idx, u16 *tile, u16 *vram)
{
    u16 y;
    u16 x;
    u16 base;

    {
        volatile u32 *dma = (volatile u32 *)0x040000D4;
        DMA3_SET(gUnk_08342EB4, *vram + 0x06010000, 0x84000040);
    }
    base = *tile;
    *tile += 8;
    *vram += 0x100;
    for (y = (s8)gUnk_03000157; y < (s8)gUnk_03000155; y += 2) {
        for (x = (s8)gUnk_03000152; x < (s8)gUnk_03000154; x += 2) {
            volatile u32 *dma = (volatile u32 *)0x040000D4;
            DMA3_SET(gUnk_08342EAC, &gUnk_03000EA0[*idx], 0x84000002);
            gUnk_03000EA0[*idx].tileNum = base;
            gUnk_03000EA0[*idx].x = x * 8;
            gUnk_03000EA0[*idx].y = y * 8;
            gUnk_03000EA0[*idx].paletteNum = 0;
            gUnk_03000EA0[*idx].priority = 1;
            (*idx)++;
        }
    }
}
