#include "player.h"

struct Frame {
    u8 pad0[2];
    u8 x2;
    u8 pad3[2];
    u8 x5;
    u8 x6;
    u8 pad7;
};

struct Ctx18 {
    u8 pad[0x18];
    u8 x18;
};

extern u8 *gUnk_030000E8;
extern struct Frame *gUnk_030000F8;
extern struct Ctx18 *gUnk_030000F4;
extern struct OamData gUnk_03000EA0[];
extern const u8 gUnk_082B30B4[];
extern const u8 gUnk_082B30AC[];

#define DMA3_SET(src, dst, ctrl)                                \
    {                                                           \
        volatile u32 *dma = (volatile u32 *)0x040000D4;         \
        dma[0] = (u32)(src);                                    \
        dma[1] = (u32)(dst);                                    \
        dma[2] = (ctrl);                                        \
        dma[2];                                                 \
    }

#define BLOCK(n)                                                                      \
    if (gUnk_030000F8[gUnk_030000E8[n]].x5 != 0) {                                    \
        *a = gUnk_030000F8[gUnk_030000E8[n]].x2;                                      \
        *b = gUnk_030000F4->x18;                                                      \
        DMA3_SET(gUnk_082B30B4, 0x06010000 + *vramOffset, 0x84000100);                \
        DMA3_SET(gUnk_082B30AC, &gUnk_03000EA0[*oamIndex], 0x84000002);               \
        gUnk_03000EA0[*oamIndex].x = *a;                                              \
        *(u8 *)&gUnk_03000EA0[*oamIndex] = *b;                                        \
        gUnk_03000EA0[*oamIndex].tileNum = gUnk_03000EA0[*oamIndex].tileNum + *tileNum; \
        gUnk_03000EA0[*oamIndex].priority = 1;                                        \
        gUnk_03000EA0[*oamIndex].paletteNum = gUnk_030000F8[gUnk_030000E8[n]].x6;     \
        (*oamIndex)++;                                                                \
        *vramOffset += 0x400;                                                         \
        *tileNum += 0x20;                                                             \
        DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);                              \
    }

void sub_080240D0(u16 *oamIndex, u16 *tileNum, u16 *vramOffset, u32 *a, u32 *b)
{
    BLOCK(1)
    BLOCK(2)
    BLOCK(3)
}
