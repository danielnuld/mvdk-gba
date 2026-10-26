#include "player.h"

struct Frame {
    u8 x0;
    u8 pad1[2];
    u8 x3;
    u8 x4;
    u8 pad5;
    u8 x6;
    u8 pad7;
};

struct Ctx2 {
    u8 pad[2];
    u8 x2;
};

extern struct Ctx2 *gUnk_030000F0;
extern u8 *gUnk_030000E8;
extern struct Frame *gUnk_030000F8;
extern struct OamData gUnk_03000EA0[];
extern u8 gUnk_082AFFA8[];
extern u8 gUnk_082B0088[];
extern u8 gUnk_082B0080[];
extern u8 gUnk_082AF7A8[];
extern u8 gUnk_082AF7A0[];

#define DMA3_SET(src, dst, ctrl)                                \
    {                                                           \
        volatile u32 *dma = (volatile u32 *)0x040000D4;         \
        dma[0] = (u32)(src);                                    \
        dma[1] = (u32)(dst);                                    \
        dma[2] = (ctrl);                                        \
        dma[2];                                                 \
    }

#define TAIL(n)                                                                         \
    gUnk_03000EA0[*oamIndex].x = *a;                                                    \
    *(u8 *)&gUnk_03000EA0[*oamIndex] = *b;                                              \
    gUnk_03000EA0[*oamIndex].tileNum = gUnk_03000EA0[*oamIndex].tileNum + *tileNum;     \
    gUnk_03000EA0[*oamIndex].priority = 1;                                              \
    gUnk_03000EA0[*oamIndex].paletteNum = gUnk_030000F8[gUnk_030000E8[n]].x6;           \
    (*oamIndex)++;                                                                      \
    *vramOffset += 0x800;                                                               \
    *tileNum += 0x40;                                                                   \
    DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);

void sub_08024404(u16 *oamIndex, u16 *tileNum, u16 *vramOffset, u32 *a, u32 *b)
{
    if (gUnk_030000F0->x2 == 0) {
        *a = gUnk_030000F8[gUnk_030000E8[1]].x3;
        *b = gUnk_030000F8[gUnk_030000E8[1]].x4;
        DMA3_SET(gUnk_082B0088 + gUnk_082AFFA8[gUnk_030000E8[9] * 0x24] * 0x800, 0x06010000 + *vramOffset, 0x84000200);
        DMA3_SET(gUnk_082B0080, &gUnk_03000EA0[*oamIndex], 0x84000002);
        TAIL(1)
    } else {
        *a = gUnk_030000F8[gUnk_030000E8[1]].x3;
        *b = gUnk_030000F8[gUnk_030000E8[1]].x4;
        DMA3_SET(gUnk_082AF7A8, 0x06010000 + *vramOffset, 0x84000200);
        DMA3_SET(gUnk_082AF7A0, &gUnk_03000EA0[*oamIndex], 0x84000002);
        TAIL(1)
    }
    if (gUnk_030000F0->x2 == 1) {
        *a = gUnk_030000F8[gUnk_030000E8[2]].x3;
        *b = gUnk_030000F8[gUnk_030000E8[2]].x4;
        DMA3_SET(gUnk_082B0088 + gUnk_082AFFA8[gUnk_030000E8[9] * 0x24] * 0x800, 0x06010000 + *vramOffset, 0x84000200);
        DMA3_SET(gUnk_082B0080, &gUnk_03000EA0[*oamIndex], 0x84000002);
        TAIL(2)
    } else {
        *a = gUnk_030000F8[gUnk_030000E8[2]].x3;
        *b = gUnk_030000F8[gUnk_030000E8[2]].x4;
        DMA3_SET(gUnk_082AF7A8, 0x06010000 + *vramOffset, 0x84000200);
        DMA3_SET(gUnk_082AF7A0, &gUnk_03000EA0[*oamIndex], 0x84000002);
        TAIL(2)
    }
    if (gUnk_030000F0->x2 == 2) {
        *a = gUnk_030000F8[gUnk_030000E8[3]].x3;
        *b = gUnk_030000F8[gUnk_030000E8[3]].x4;
        DMA3_SET(gUnk_082B0088 + gUnk_082AFFA8[gUnk_030000E8[9] * 0x24] * 0x800, 0x06010000 + *vramOffset, 0x84000200);
        DMA3_SET(gUnk_082B0080, &gUnk_03000EA0[*oamIndex], 0x84000002);
        TAIL(3)
    } else {
        *a = gUnk_030000F8[gUnk_030000E8[3]].x3;
        *b = gUnk_030000F8[gUnk_030000E8[3]].x4;
        DMA3_SET(gUnk_082AF7A8, 0x06010000 + *vramOffset, 0x84000200);
        DMA3_SET(gUnk_082AF7A0, &gUnk_03000EA0[*oamIndex], 0x84000002);
        TAIL(3)
    }
}
