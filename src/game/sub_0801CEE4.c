#include "player.h"

extern u8 *gUnk_030000D0;
extern u8 *gUnk_030000D8;
extern u8 *gUnk_030000D4;
extern const u8 gUnk_082AEF7C[];
extern const u8 gUnk_082AEF74[];
extern struct OamData gUnk_03000EA0[];

#define DMA3_SET(src, dst, ctrl) { volatile u32 *dma = (volatile u32 *)0x040000D4; dma[0] = (u32)(src); dma[1] = (u32)(dst); dma[2] = (ctrl); dma[2]; }

#define BLOCK(v, pal)                                                                         \
    *t1 = gUnk_030000D8[v];                                                                   \
    *t2 = gUnk_030000D4[3];                                                                   \
    DMA3_SET(gUnk_082AEF7C, *vram + 0x06010000, 0x84000200);                                  \
    DMA3_SET(gUnk_082AEF74, &gUnk_03000EA0[*idx], 0x84000002);                                \
    gUnk_03000EA0[*idx].x = *t1;                                                              \
    *(u8 *)&gUnk_03000EA0[*idx] = *t2;                                                        \
    gUnk_03000EA0[*idx].tileNum = gUnk_03000EA0[*idx].tileNum + *tile;                        \
    gUnk_03000EA0[*idx].priority = 1;                                                         \
    gUnk_03000EA0[*idx].paletteNum = gUnk_030000D8[pal];                                      \
    (*idx)++;                                                                                 \
    *vram += 0x800;                                                                           \
    *tile += 0x40;                                                                            \
    DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);

void sub_0801CEE4(u16 *idx, u16 *tile, u16 *vram, s32 *t1, s32 *t2)
{
    if (gUnk_030000D0[1] == 0) {
        BLOCK(1, 6)
    }
    if (gUnk_030000D0[1] == 1) {
        BLOCK(9, 0xE)
    }
    if (gUnk_030000D0[1] == 2) {
        BLOCK(0x11, 0x16)
    }
}
