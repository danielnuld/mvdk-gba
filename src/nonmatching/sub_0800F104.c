/* NONMATCHING: registers only (ROM keeps the y byte in r8 and x+0x28 in sb; ours has them swapped). Tried: xx/yy local types and declaration orders, x/y/pal parameter types, x + 0x28 - i * 8 inline: none closer. */
#include "player.h"

extern struct OamData gUnk_03000EA0[];
extern u8 gUnk_082EC748[];
extern u32 gUnk_03001B30[];

#define DMA3_SET(src, dst, ctrl)                        \
    {                                                   \
        volatile u32 *dma = (volatile u32 *)0x040000D4; \
        dma[0] = (u32)(src);                            \
        dma[1] = (u32)(dst);                            \
        dma[2] = (ctrl);                                \
        dma[2];                                         \
    }

void sub_0800F104(u8 *tiles, u8 x, u8 y, u16 *oamIndex, s32 a4, s32 a5, u8 pal)
{
    u8 i;
    u8 xx = x + 0x28;

    for (i = 0; i < 6; i++) {
        DMA3_SET(gUnk_082EC748, &gUnk_03000EA0[*oamIndex], 0x84000002);
        gUnk_03000EA0[*oamIndex].x = xx - i * 8;
        gUnk_03000EA0[*oamIndex].y = y;
        gUnk_03000EA0[*oamIndex].tileNum = tiles[i] * 2 + gUnk_03001B30[1];
        gUnk_03000EA0[*oamIndex].paletteNum = pal;
        (*oamIndex)++;
    }
}
