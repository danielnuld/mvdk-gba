#include "player.h"

extern struct OamData gUnk_03000EA0[];
extern u8 gUnk_0812CA94[];
extern u8 gUnk_0812CB40[];
extern u8 gUnk_0812CBEC[];
extern u8 gUnk_0812D200[];
extern u8 gUnk_0812D2AC[];
extern u8 gUnk_0812D358[];
extern u8 gUnk_0812D404[];
extern u8 gUnk_0812D4B0[];
extern u8 gUnk_0812D55C[];
extern u8 gUnk_0812D608[];
extern u8 gUnk_0812D6B4[];
extern u8 gUnk_0812D760[];
extern u8 gUnk_0812D80C[];
extern u8 gUnk_0812D8B8[];
extern u8 gUnk_0812DA10[];
extern u8 gUnk_0812DABC[];
extern u8 gUnk_0812DB68[];
extern u8 gUnk_0812DC14[];
extern u8 gUnk_0812CA9C[];
extern u8 gUnk_0812CB48[];
extern u8 gUnk_0812CBF4[];
extern u8 gUnk_0812D208[];
extern u8 gUnk_0812D2B4[];
extern u8 gUnk_0812D360[];
extern u8 gUnk_0812D40C[];
extern u8 gUnk_0812D4B8[];
extern u8 gUnk_0812D564[];
extern u8 gUnk_0812D610[];
extern u8 gUnk_0812D6BC[];
extern u8 gUnk_0812D768[];
extern u8 gUnk_0812D814[];
extern u8 gUnk_0812D8C0[];
extern u8 gUnk_0812DA18[];
extern u8 gUnk_0812DAC4[];
extern u8 gUnk_0812DB70[];
extern u8 gUnk_0812DC1C[];

#define DMA3_SET(src, dst, ctrl) { dma = (volatile u32 *)0x040000D4; dma[0] = (u32)(src); dma[1] = (u32)(dst); dma[2] = (ctrl); dma[2]; }

#define DMA3_NEXT(src, dst, ctrl) { dma[0] = (u32)(src); dma[1] = (u32)(dst); dma[2] = (ctrl); dma[2]; }
#define TAIL gUnk_03000EA0[*oamIndex].tileNum += *tileNum; gUnk_03000EA0[*oamIndex].x = x; gUnk_03000EA0[*oamIndex].y = y;

#define INCR (*oamIndex)++; *vramOffset += 0x80; *tileNum += 4;

void sub_0806E024(u32 type, u16 x, u16 y, u16 *oamIndex, u16 *tileNum, u16 *vramOffset)
{
    u8 *src;
    volatile u32 *dma;

    switch (type) {
    case 0:
        DMA3_SET(gUnk_0812D208, 0x06010000 + *vramOffset, 0x84000020);
        src = gUnk_0812D200;
        break;
    case 1:
        DMA3_SET(gUnk_0812D2B4, 0x06010000 + *vramOffset, 0x84000020);
        src = gUnk_0812D2AC;
        break;
    case 2:
        DMA3_SET(gUnk_0812D360, 0x06010000 + *vramOffset, 0x84000020);
        src = gUnk_0812D358;
        break;
    case 3:
        DMA3_SET(gUnk_0812D40C, 0x06010000 + *vramOffset, 0x84000020);
        src = gUnk_0812D404;
        break;
    case 4:
        DMA3_SET(gUnk_0812CA9C, 0x06010000 + *vramOffset, 0x84000020);
        src = gUnk_0812CA94;
        break;
    case 5:
        DMA3_SET(gUnk_0812CA9C, 0x06010000 + *vramOffset, 0x84000020);
        DMA3_NEXT(gUnk_0812CA94, &gUnk_03000EA0[*oamIndex], 0x84000002);
        TAIL
        gUnk_03000EA0[*oamIndex].hFlip = 1;
        INCR
        return;
    case 6:
        DMA3_SET(gUnk_0812CB48, 0x06010000 + *vramOffset, 0x84000020);
        src = gUnk_0812CB40;
        break;
    case 7:
        DMA3_SET(gUnk_0812CB48, 0x06010000 + *vramOffset, 0x84000020);
        DMA3_NEXT(gUnk_0812CB40, &gUnk_03000EA0[*oamIndex], 0x84000002);
        TAIL
        gUnk_03000EA0[*oamIndex].vFlip = 1;
        INCR
        return;
    case 8:
        DMA3_SET(gUnk_0812D768, 0x06010000 + *vramOffset, 0x84000020);
        src = gUnk_0812D760;
        break;
    case 9:
        DMA3_SET(gUnk_0812D4B8, 0x06010000 + *vramOffset, 0x84000020);
        src = gUnk_0812D4B0;
        break;
    case 10:
        DMA3_SET(gUnk_0812DA18, 0x06010000 + *vramOffset, 0x84000020);
        src = gUnk_0812DA10;
        break;
    case 11:
        DMA3_SET(gUnk_0812D8C0, 0x06010000 + *vramOffset, 0x84000020);
        src = gUnk_0812D8B8;
        break;
    case 12:
        DMA3_SET(gUnk_0812DB70, 0x06010000 + *vramOffset, 0x84000020);
        src = gUnk_0812DB68;
        break;
    case 13:
        DMA3_SET(gUnk_0812D814, 0x06010000 + *vramOffset, 0x84000020);
        src = gUnk_0812D80C;
        break;
    case 14:
        DMA3_SET(gUnk_0812D610, 0x06010000 + *vramOffset, 0x84000020);
        src = gUnk_0812D608;
        break;
    case 15:
        DMA3_SET(gUnk_0812CBF4, 0x06010000 + *vramOffset, 0x84000020);
        src = gUnk_0812CBEC;
        break;
    case 16:
        DMA3_SET(gUnk_0812D6BC, 0x06010000 + *vramOffset, 0x84000020);
        src = gUnk_0812D6B4;
        break;
    case 17:
        DMA3_SET(gUnk_0812DC1C, 0x06010000 + *vramOffset, 0x84000020);
        src = gUnk_0812DC14;
        break;
    case 18:
        DMA3_SET(gUnk_0812DAC4, 0x06010000 + *vramOffset, 0x84000020);
        src = gUnk_0812DABC;
        break;
    case 19:
        DMA3_SET(gUnk_0812D564, 0x06010000 + *vramOffset, 0x84000020);
        src = gUnk_0812D55C;
        break;
    default:
        return;
    }
    DMA3_NEXT(src, &gUnk_03000EA0[*oamIndex], 0x84000002);
    TAIL
    INCR
}
