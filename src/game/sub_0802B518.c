#include "player.h"

extern u8 gUnk_03000154;
extern u8 gUnk_03000155;
extern struct OamData gUnk_03000EA0[];
extern u8 gUnk_082E29F4[];
extern u8 gUnk_082E29EC[];

#define DMA3_SET(src, dst, ctrl) { dma[0] = (u32)(src); dma[1] = (u32)(dst); dma[2] = (ctrl); dma[2]; }

void sub_0802B518(u16 *idx, u16 *tile, u16 *vram)
{
    u16 i;
    u16 j;
    u16 base;
    u16 xo;
    u16 yo;

    {
        volatile u32 *dma = (volatile u32 *)0x040000D4;
        DMA3_SET(gUnk_082E29F4, *vram + 0x06010000, 0x84000100);
    }
    base = *tile;
    *tile += 0x20;
    *vram += 0x400;
    xo = (0xF0 - (s8)gUnk_03000154 * 32) >> 1;
    yo = (0xA0 - (s8)gUnk_03000155 * 32) >> 1;
    for (i = 0; i < (s8)gUnk_03000155; i++) {
        for (j = 0; j < (s8)gUnk_03000154; j++) {
            volatile u32 *dma = (volatile u32 *)0x040000D4;
            DMA3_SET(gUnk_082E29EC, &gUnk_03000EA0[*idx], 0x84000002);
            gUnk_03000EA0[*idx].tileNum = base;
            gUnk_03000EA0[*idx].x = j * 32 + xo;
            gUnk_03000EA0[*idx].y = i * 32 + yo;
            gUnk_03000EA0[*idx].paletteNum = 0;
            gUnk_03000EA0[*idx].priority = 0;
            (*idx)++;
        }
    }
}
