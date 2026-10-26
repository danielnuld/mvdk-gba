#include "player.h"

struct Frame {
    u8 x0;
    u8 pad1[7];
};

struct Row {
    u8 x0;
    u8 pad1[2];
    s8 x3;
    u8 pad4[0x20];
};

extern u8 *gUnk_030000E8;
extern struct Frame *gUnk_030000F8;
extern struct OamData gUnk_03000EA0[];
extern struct Row gUnk_0811C010[];
extern struct Row gUnk_0811F5F4[];
extern const u8 gUnk_0811C1C8[];
extern const u8 gUnk_0811C1C0[];
extern const u8 gUnk_0811F7AC[];
extern const u8 gUnk_0811F7A4[];

#define DMA3_SET(src, dst, ctrl)                                \
    {                                                           \
        volatile u32 *dma = (volatile u32 *)0x040000D4;         \
        dma[0] = (u32)(src);                                    \
        dma[1] = (u32)(dst);                                    \
        dma[2] = (ctrl);                                        \
        dma[2];                                                 \
    }

#define PAL(p) gUnk_03000EA0[*oamIndex].paletteNum = (p);

#define BLOCK(T, S1, S2, C1, PALSET, SH, V, TL)                                       \
    {                                                                                 \
        DMA3_SET(S1 + T[gUnk_030000E8[10]].x0 * SH, 0x06010000 + *vramOffset, C1);    \
        DMA3_SET(S2, &gUnk_03000EA0[*oamIndex], 0x84000002);                          \
        gUnk_03000EA0[*oamIndex].x = *a;                                              \
        *(u8 *)&gUnk_03000EA0[*oamIndex] = *b;                                        \
        gUnk_03000EA0[*oamIndex].tileNum = gUnk_03000EA0[*oamIndex].tileNum + *tileNum; \
        gUnk_03000EA0[*oamIndex].priority = 1;                                        \
        PALSET                                                                        \
        (*oamIndex)++;                                                                \
        *vramOffset += V;                                                             \
        *tileNum += TL;                                                               \
        DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);                              \
    }

#define SMALL(P) BLOCK(gUnk_0811C010, gUnk_0811C1C8, gUnk_0811C1C0, 0x84000200, PAL(P), 0x800, 0x800, 0x40)
#define BIG BLOCK(gUnk_0811F5F4, gUnk_0811F7AC, gUnk_0811F7A4, 0x84000400, , 0x1000, 0x1000, 0x80)

#define GROUP(slot, X)                                                \
    *a = X;                                                           \
    *b = *gUnk_030000E8;                                              \
    if (gUnk_030000F8[gUnk_030000E8[slot]].x0 == 1) SMALL(4)          \
    else if (gUnk_030000F8[gUnk_030000E8[slot]].x0 == 2) SMALL(5)     \
    else if (gUnk_030000F8[gUnk_030000E8[slot]].x0 == 3) BIG          \
    else if (gUnk_030000F8[gUnk_030000E8[slot]].x0 == 4) SMALL(0xC)   \
    else if (gUnk_030000F8[gUnk_030000E8[slot]].x0 == 5) SMALL(0xB)

void sub_08022890(u16 *oamIndex, u16 *tileNum, u16 *vramOffset, u32 *a, u32 *b)
{
    GROUP(1, 0x10)
    GROUP(2, 0x58)
    GROUP(3, 0xA0)
}
