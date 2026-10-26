#include "player.h"

struct OamCtx {
    u8 pad0[2];
    u16 index;
    u8 pad4[12];
    u16 tile10;
};

struct Cfg {
    u8 pad0[3];
    u8 x03;
    u8 x04;
    u8 pad5;
    u8 x06;
    u8 pad7[4];
    u8 x0B;
    u8 x0C;
    u8 pad0D;
    u8 x0E;
    u8 pad0F[4];
    u8 x13;
    u8 x14;
    u8 pad15;
    u8 x16;
};

extern struct Cfg *gUnk_030000D8;
extern struct OamData gUnk_03000EA0[];

#define DMA3_SET(src, dst, ctrl) { volatile u32 *dma = (volatile u32 *)0x040000D4; dma[0] = (u32)(src); dma[1] = (u32)(dst); dma[2] = (ctrl); dma[2]; }

#define BLOCK(A, B, P)                                                   \
    *a = gUnk_030000D8->A;                                               \
    *b = gUnk_030000D8->B;                                               \
    DMA3_SET(0x082AF7A8, 0x06010000 + *vram, 0x84000200);                \
    DMA3_SET(0x082AF7A0, &gUnk_03000EA0[*idx], 0x84000002);              \
    gUnk_03000EA0[*idx].x = *a;                                          \
    *(u8 *)&gUnk_03000EA0[*idx] = *b;                                    \
    gUnk_03000EA0[*idx].tileNum = gUnk_03000EA0[*idx].tileNum + *tile;   \
    gUnk_03000EA0[*idx].priority = 1;                                    \
    gUnk_03000EA0[*idx].paletteNum = gUnk_030000D8->P;                   \
    (*idx)++;                                                            \
    *vram += 0x800;                                                      \
    *tile += 0x40;                                                       \
    DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);

void sub_0801F554(u16 *idx, s16 *tile, u16 *vram, u32 *a, u32 *b)
{
    BLOCK(x03, x04, x06)
    BLOCK(x0B, x0C, x0E)
    BLOCK(x13, x14, x16)
}
