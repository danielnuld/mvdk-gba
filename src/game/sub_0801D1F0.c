#include "player.h"

extern u8 *gUnk_030000D0;
extern u8 *gUnk_030000D8;
extern struct OamData gUnk_03000EA0[];
extern u8 gUnk_0811BCB0[];
extern u8 gUnk_0811BCB8[];
extern u8 gUnk_0811BD5C[];
extern u8 gUnk_0811BD64[];
extern u8 gUnk_0811BC04[];
extern u8 gUnk_0811BC0C[];
extern u8 gUnk_081257D0[];
extern u8 gUnk_081257D8[];
extern u8 gUnk_08125928[];
extern u8 gUnk_08125930[];

#define DMA3_SET(src, dst, ctrl) { volatile u32 *dma = (volatile u32 *)0x040000D4; dma[0] = (u32)(src); dma[1] = (u32)(dst); dma[2] = (ctrl); dma[2]; }

#define LOAD(gfx, oam)                                                   \
    {                                                                    \
        DMA3_SET(gfx, *c + 0x06010000, 0x84000020);                      \
        DMA3_SET(oam, &gUnk_03000EA0[*a], 0x84000002);                   \
        gUnk_03000EA0[*a].x = *d;                                        \
        *(u8 *)&gUnk_03000EA0[*a] = *e;                                  \
        gUnk_03000EA0[*a].tileNum += *b;                                 \
        gUnk_03000EA0[*a].priority = 1;                                  \
        (*a)++;                                                          \
        *c += 0x80;                                                      \
        *b += 4;                                                         \
        DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);                 \
    }

#define ITEM(kind)                                                       \
    if ((kind) == 1)                                                     \
        LOAD(gUnk_0811BCB8, gUnk_0811BCB0)                               \
    else if ((kind) == 2)                                                \
        LOAD(gUnk_0811BD64, gUnk_0811BD5C)                               \
    else if ((kind) == 3)                                                \
        LOAD(gUnk_0811BC0C, gUnk_0811BC04)                               \
    else if ((kind) == 4)                                                \
        LOAD(gUnk_081257D8, gUnk_081257D0)                               \
    else if ((kind) == 5)                                                \
        LOAD(gUnk_08125930, gUnk_08125928)

void sub_0801D1F0(u16 *a, u16 *b, u16 *c, s32 *d, s32 *e)
{
    *d = 0x1E;
    *e = *gUnk_030000D0 + 0x32;
    ITEM(gUnk_030000D8[0]);
    *d = 0x66;
    *e = *gUnk_030000D0 + 0x32;
    ITEM(gUnk_030000D8[8]);
    *d = 0xAE;
    *e = *gUnk_030000D0 + 0x32;
    ITEM(gUnk_030000D8[0x10]);
}
