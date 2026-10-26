#include "player.h"

struct Cfg {
    u8 x00;
    u8 x01;
    u8 pad2;
    u8 x03;
    u8 pad4[7];
    u8 x0B;
};

struct Ent {
    u8 type;
    u8 pad[7];
};

struct Frame {
    u8 x0;
    u8 pad1[2];
    s8 x3;
    u8 pad4[0x20];
};

extern struct Cfg *gUnk_030000D0;
extern struct Ent *gUnk_030000D8;
extern struct OamData gUnk_03000EA0[];
extern struct Frame gUnk_0811C010[], gUnk_0811F5F4[];
extern u8 gUnk_0811C1C8[], gUnk_0811F7AC[];

#define DMA3_SET(src, dst, ctrl) { volatile u32 *dma = (volatile u32 *)0x040000D4; dma[0] = (u32)(src); dma[1] = (u32)(dst); dma[2] = (ctrl); dma[2]; }

#define BLOCK(K, T, S1, SH, C1, S2, PAL, VR, TL)                                \
    if (gUnk_030000D8[gUnk_030000D0->x01].type == K) {                   \
    *b = T[gUnk_030000D0->x03].x3 + gUnk_030000D0->x00;     \
    DMA3_SET(&S1[T[gUnk_030000D0->x03].x0 * SH],            \
             0x06010000 + *vram, C1);                                    \
    DMA3_SET(S2, &gUnk_03000EA0[*idx], 0x84000002);                      \
    gUnk_03000EA0[*idx].x = *a;                                          \
    *(u8 *)&gUnk_03000EA0[*idx] = *b;                                    \
    gUnk_03000EA0[*idx].tileNum = gUnk_03000EA0[*idx].tileNum + *tile;   \
    gUnk_03000EA0[*idx].priority = 1;                                    \
    PAL                                                                  \
    (*idx)++;                                                            \
    *vram += VR;                                                         \
    *tile += TL;                                                         \
    DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);                     \
    }

#define PAL_D0 gUnk_03000EA0[*idx].paletteNum = gUnk_030000D0->x0B;
#define PAL_4 gUnk_03000EA0[*idx].paletteNum = 4;
#define PAL_NONE

void sub_0801E3E8(u16 *idx, s16 *tile, u16 *vram, u32 *a, u32 *b)
{
    if (gUnk_030000D0->x01 == 0)
        *a = 0x10;
    else if (gUnk_030000D0->x01 == 1)
        *a = 0x58;
    else
        *a = 0xA0;
    BLOCK(5, gUnk_0811C010, gUnk_0811C1C8, 0x800, 0x84000200, 0x0811C1C0, PAL_D0, 0x800, 0x40)
    BLOCK(4, gUnk_0811C010, gUnk_0811C1C8, 0x800, 0x84000200, 0x0811C1C0, PAL_D0, 0x800, 0x40)
    BLOCK(1, gUnk_0811C010, gUnk_0811C1C8, 0x800, 0x84000200, 0x0811C1C0, PAL_4, 0x800, 0x40)
    BLOCK(3, gUnk_0811F5F4, gUnk_0811F7AC, 0x1000, 0x84000400, 0x0811F7A4, PAL_NONE, 0x1000, 0x80)
    BLOCK(2, gUnk_0811C010, gUnk_0811C1C8, 0x800, 0x84000200, 0x0811C1C0, PAL_D0, 0x800, 0x40)
}
