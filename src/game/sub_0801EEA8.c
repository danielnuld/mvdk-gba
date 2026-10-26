#include "player.h"

struct Cfg {
    u8 pad0;
    u8 x01;
    u8 x02;
    u8 pad3[3];
    u8 x06;
    u8 pad7[3];
    u8 x0A;
    u8 pad0B[3];
    u8 x0E;
    u8 pad0F[3];
    u8 x12;
    u8 pad13[3];
    u8 x16;
};

extern struct Cfg *gUnk_030000D0;
extern struct Cfg *gUnk_030000D4;
extern struct Cfg *gUnk_030000D8;
extern struct OamData gUnk_03000EA0[];

#define DMA3_SET(src, dst, ctrl) { volatile u32 *dma = (volatile u32 *)0x040000D4; dma[0] = (u32)(src); dma[1] = (u32)(dst); dma[2] = (ctrl); dma[2]; }

#define BLOCK(K, A, P)                                                   \
    if (gUnk_030000D0->x01 == K) {                                       \
    *a = gUnk_030000D8->A;                                               \
    if (gUnk_030000D0->x01 == K)                                         \
        *b = gUnk_030000D4->x02;                                         \
    else                                                                 \
        *b = 0x3F;                                                       \
    DMA3_SET(0x082B30B4, 0x06010000 + *vram, 0x84000100);                \
    DMA3_SET(0x082B30AC, &gUnk_03000EA0[*idx], 0x84000002);              \
    gUnk_03000EA0[*idx].x = *a;                                          \
    *(u8 *)&gUnk_03000EA0[*idx] = *b;                                    \
    gUnk_03000EA0[*idx].tileNum = gUnk_03000EA0[*idx].tileNum + *tile;   \
    gUnk_03000EA0[*idx].priority = 0;                                    \
    gUnk_03000EA0[*idx].paletteNum = gUnk_030000D8->P;                   \
    (*idx)++;                                                            \
    *vram += 0x400;                                                      \
    *tile += 0x20;                                                       \
    DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);                     \
    }

void sub_0801EEA8(u16 *idx, s16 *tile, u16 *vram, u32 *a, u32 *b)
{
    BLOCK(0, x02, x06)
    BLOCK(1, x0A, x0E)
    BLOCK(2, x12, x16)
}
