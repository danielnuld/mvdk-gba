#include "player.h"

struct Row {
    u8 b;
    u8 pad[35];
};

extern struct Row gUnk_085F61B4[];
extern u8 gUnk_085F6390[];
extern u8 gUnk_085F6388[];
extern u8 gUnk_080797B8[];
extern s16 gUnk_08076AD8[];
extern u8 gUnk_030000C6;
extern u8 gUnk_030000C7;
extern u8 gUnk_030000C8;
extern u16 gUnk_030000BE;
extern u16 gUnk_0300192C;
extern u16 gUnk_03001930;
extern struct OamData gUnk_03000EA0[];

#define DMA3_SET(src, dst, ctrl) { volatile u32 *dma = (volatile u32 *)0x040000D4; dma[0] = (u32)(src); dma[1] = (u32)(dst); dma[2] = (ctrl); dma[2]; }

void sub_0801C5E0(u8 a, s16 x, u16 y)
{
    u32 f = (a + (gUnk_030000C6 >> 2) * 255) * 32 & 0xFF;

    DMA3_SET(&gUnk_085F6390[gUnk_085F61B4[a].b << 7], gUnk_0300192C + 0x06010000, 0x84000020);
    DMA3_SET(gUnk_085F6388, &gUnk_03000EA0[gUnk_030000BE], 0x84000002);
    gUnk_03000EA0[gUnk_030000BE].tileNum += gUnk_03001930;
    gUnk_03000EA0[gUnk_030000BE].x = x + gUnk_080797B8[a];
    if (gUnk_030000C7 != 0 && gUnk_030000C8 > 0x1D)
        *(u8 *)&gUnk_03000EA0[gUnk_030000BE] = y - (gUnk_08076AD8[f] >> 7);
    else
        *(u8 *)&gUnk_03000EA0[gUnk_030000BE] = y;
    gUnk_03000EA0[gUnk_030000BE].priority = 0;
    gUnk_03001930 += 4;
    gUnk_0300192C += 0x80;
    gUnk_030000BE++;
}
