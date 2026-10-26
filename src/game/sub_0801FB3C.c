#include "player.h"

struct Cfg {
    u8 pad0;
    u8 x01;
    u8 x02;
    u8 x03;
    u8 x04;
    u8 x05;
    u8 x06;
    u8 x07;
    u8 x08;
    u8 x09;
    u8 x0A;
    u8 pad0B[3];
    u8 x0E;
    u8 pad0F[2];
    u8 x11;
    u8 x12;
    u8 pad13[3];
    u8 x16;
};

struct Row {
    u8 b0;
    u8 pad[35];
};

extern struct Cfg *gUnk_030000D0;
extern struct Cfg *gUnk_030000D4;
extern struct Cfg *gUnk_030000D8;
extern struct OamData gUnk_03000EA0[];
extern struct Row gUnk_082B34B4[];
extern struct Row gUnk_082B55E4[];
extern u8 gUnk_082B354C[];
extern u8 gUnk_082B3544[];
extern u8 gUnk_082B567C[];
extern u8 gUnk_082B5674[];

#define DMA3_SET(src, dst, ctrl) { volatile u32 *dma = (volatile u32 *)0x040000D4; dma[0] = (u32)(src); dma[1] = (u32)(dst); dma[2] = (ctrl); dma[2]; }

#define TAIL(SRC, OAMSRC, P)                                             \
    DMA3_SET(SRC, 0x06010000 + *vram, 0x84000100);                       \
    DMA3_SET(OAMSRC, &gUnk_03000EA0[*idx], 0x84000002);                  \
    gUnk_03000EA0[*idx].x = *a;                                          \
    *(u8 *)&gUnk_03000EA0[*idx] = *b;                                    \
    gUnk_03000EA0[*idx].tileNum = gUnk_03000EA0[*idx].tileNum + *tile;   \
    gUnk_03000EA0[*idx].priority = 1;                                    \
    gUnk_03000EA0[*idx].paletteNum = gUnk_030000D8->P;                   \
    (*idx)++;                                                            \
    *vram += 0x400;                                                      \
    *tile += 0x20;                                                       \
    DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);                     \
    }

#define BLOCK_A(K, A, P)                                                 \
    if (gUnk_030000D0->x01 != K) {                                       \
    *a = gUnk_030000D8->A + 0xF;                                         \
    *b = gUnk_030000D4->x03 - 0x10;                                      \
    TAIL((gUnk_082B34B4[gUnk_030000D0->x04].b0 << 10) + (u32)gUnk_082B354C, gUnk_082B3544, P)

#define BLOCK_B(K, A, P)                                                 \
    if (gUnk_030000D0->x01 != K) {                                       \
    *a = gUnk_030000D8->A;                                               \
    *b = gUnk_030000D4->x02 - 0xA;                                       \
    TAIL((gUnk_082B55E4[gUnk_030000D0->x05].b0 << 10) + (u32)gUnk_082B567C, gUnk_082B5674, P)

void sub_0801FB3C(u16 *idx, s16 *tile, u16 *vram, u32 *a, u32 *b)
{
    if (gUnk_030000D0->x08 != 0) {
        BLOCK_A(0, x01, x06)
        BLOCK_A(1, x09, x0E)
        BLOCK_A(2, x11, x16)
    }
    if (gUnk_030000D0->x07 != 0) {
        BLOCK_B(0, x02, x06)
        BLOCK_B(1, x0A, x0E)
        BLOCK_B(2, x12, x16)
    }
}
