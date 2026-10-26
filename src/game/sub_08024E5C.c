#include "player.h"

struct A {
    u8 x00, x01, x02, x03;
};

struct E {
    u8 x00, x01, x02, x03, x04, x05, x06, x07;
};

extern struct A *gUnk_030000E8;
extern struct E *gUnk_030000F8;
extern struct OamData gUnk_03000EA0[];

#define DMA3_SET(src, dst, ctrl)                        \
    {                                                   \
        volatile u32 *dma = (volatile u32 *)0x040000D4; \
        dma[0] = (u32)(src);                            \
        dma[1] = (u32)(dst);                            \
        dma[2] = (ctrl);                                \
        dma[2];                                         \
    }

#define BLOCK(f)                                                                         \
    if (gUnk_030000F8[gUnk_030000E8->f].x05 != 0) {                                      \
        *xOut = gUnk_030000F8[gUnk_030000E8->f].x03;                                     \
        *yOut = gUnk_030000F8[gUnk_030000E8->f].x04;                                     \
        DMA3_SET(0x082AF7A8, 0x06010000 + *vram, 0x84000200);                            \
        DMA3_SET(0x082AF7A0, &gUnk_03000EA0[*idx], 0x84000002);                          \
        gUnk_03000EA0[*idx].x = *xOut;                                                   \
        *(u8 *)&gUnk_03000EA0[*idx] = *yOut;                                             \
        gUnk_03000EA0[*idx].tileNum += *tile;                                            \
        gUnk_03000EA0[*idx].priority = 1;                                                \
        gUnk_03000EA0[*idx].paletteNum = gUnk_030000F8[gUnk_030000E8->f].x06;            \
        (*idx)++;                                                                        \
        *vram += 0x800;                                                                  \
        *tile += 0x40;                                                                   \
        DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);                                 \
    }

void sub_08024E5C(u16 *idx, u16 *tile, u16 *vram, u32 *xOut, u32 *yOut)
{
    BLOCK(x01)
    BLOCK(x02)
    BLOCK(x03)
}
