#include "player.h"

struct Row {
    u8 b;
    u8 pad[35];
};

extern struct Row gUnk_080C87B0[];
extern u8 gUnk_080C8E30[];
extern u8 gUnk_080C8E28[];
extern u8 gUnk_080797A8[];
extern s16 gUnk_08076AD8[];
extern u8 gUnk_030000C6;
extern u8 gUnk_030000C0;
extern u16 gUnk_030000BE;
extern u16 gUnk_0300192C;
extern u16 gUnk_03001930;
extern struct OamData gUnk_03000EA0[];

#define DMA3_SET(src, dst, ctrl) { volatile u32 *dma = (volatile u32 *)0x040000D4; dma[0] = (u32)(src); dma[1] = (u32)(dst); dma[2] = (ctrl); dma[2]; }

void sub_0801C758(u8 a, u8 b)
{
    u32 f = (b + (gUnk_030000C6 >> 2) * 255) * 64 & 0xFF;

    DMA3_SET(&gUnk_080C8E30[gUnk_080C87B0[a].b << 7], gUnk_0300192C + 0x06010000, 0x84000020);
    DMA3_SET(gUnk_080C8E28, &gUnk_03000EA0[gUnk_030000BE], 0x84000002);
    gUnk_03000EA0[gUnk_030000BE].tileNum += gUnk_03001930;
    gUnk_03000EA0[gUnk_030000BE].x = gUnk_080797A8[b];
    if (gUnk_030000C0 != 0)
        *(u8 *)&gUnk_03000EA0[gUnk_030000BE] = 0x21 - gUnk_030000C0;
    else
        *(u8 *)&gUnk_03000EA0[gUnk_030000BE] = 0x21 - (gUnk_08076AD8[f] >> 7);
    gUnk_03000EA0[gUnk_030000BE].paletteNum = 9;
    gUnk_03000EA0[gUnk_030000BE].priority = 0;
    gUnk_03001930 += 4;
    gUnk_0300192C += 0x80;
    gUnk_030000BE++;
}
