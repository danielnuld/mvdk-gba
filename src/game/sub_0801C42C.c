#include "global.h"

struct Row {
    u8 b;
    u8 pad[35];
};

extern struct Row gUnk_085DED1C[];
extern struct Row gUnk_085DF3AC[];
extern struct Row gUnk_085DFA3C[];
extern u8 gUnk_085DEFAC[];
extern u8 gUnk_085DF63C[];
extern u8 gUnk_085DFCCC[];
extern u8 gUnk_030000C2;
extern u16 gUnk_0300192C;
extern u16 gUnk_030000B8[];
extern u16 gUnk_03001930;

#define DMA3_SET(src, dst, ctrl) { volatile u32 *dma = (volatile u32 *)0x040000D4; dma[0] = (u32)(src); dma[1] = (u32)(dst); dma[2] = (ctrl); dma[2]; }

void sub_0801C42C(void)
{
    DMA3_SET(&gUnk_085DEFAC[gUnk_085DED1C[gUnk_030000C2].b << 7], gUnk_0300192C + 0x06010000, 0x84000020);
    gUnk_030000B8[0] = gUnk_03001930;
    gUnk_03001930 += 4;
    gUnk_0300192C += 0x80;
    DMA3_SET(&gUnk_085DF63C[gUnk_085DF3AC[gUnk_030000C2].b << 7], gUnk_0300192C + 0x06010000, 0x84000020);
    gUnk_030000B8[1] = gUnk_03001930;
    gUnk_03001930 += 4;
    gUnk_0300192C += 0x80;
    DMA3_SET(&gUnk_085DFCCC[gUnk_085DFA3C[gUnk_030000C2].b << 7], gUnk_0300192C + 0x06010000, 0x84000020);
    gUnk_030000B8[2] = gUnk_03001930;
    gUnk_03001930 += 4;
    gUnk_0300192C += 0x80;
}
