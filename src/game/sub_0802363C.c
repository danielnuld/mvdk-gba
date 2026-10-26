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

#define BLOCK(kind, T, S1, S2, C1, PALSET, SH, V, TL)                                 \
    if (gUnk_030000F8[gUnk_030000E8[2]].x0 == kind) {                                 \
        *a = 0x58;                                                                    \
        *b = *gUnk_030000E8 + T[gUnk_030000E8[10]].x3;                                \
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

void sub_0802363C(u16 *oamIndex, u16 *tileNum, u16 *vramOffset, u32 *a, u32 *b)
{
    BLOCK(5, gUnk_0811C010, gUnk_0811C1C8, gUnk_0811C1C0, 0x84000200, PAL(0xB), 0x800, 0x800, 0x40)
    BLOCK(4, gUnk_0811C010, gUnk_0811C1C8, gUnk_0811C1C0, 0x84000200, PAL(0xC), 0x800, 0x800, 0x40)
    BLOCK(1, gUnk_0811C010, gUnk_0811C1C8, gUnk_0811C1C0, 0x84000200, PAL(4), 0x800, 0x800, 0x40)
    BLOCK(3, gUnk_0811F5F4, gUnk_0811F7AC, gUnk_0811F7A4, 0x84000400, , 0x1000, 0x1000, 0x80)
    BLOCK(2, gUnk_0811C010, gUnk_0811C1C8, gUnk_0811C1C0, 0x84000200, PAL(5), 0x800, 0x800, 0x40)
}
