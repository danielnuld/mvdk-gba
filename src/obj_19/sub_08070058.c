#include "player.h"

struct Slot4 {
    u8 a;
    u8 b;
    s16 x;
};

extern struct OamData gUnk_03000EA0[];
extern struct Slot4 gUnk_03000720;
extern struct Slot4 gUnk_03000728[];
extern u8 gUnk_03001BC8;
extern s16 gUnk_030012A0;
extern s16 gUnk_03001710;
extern struct Player *gUnk_030019AC;
extern struct Player *gUnk_03001BB0[];
extern const u8 gUnk_0854337C[];
extern const u8 gUnk_08543384[];
extern const u8 gUnk_085BD588[];
extern const u8 gUnk_085BD590[];

#define DMA3_SET(src, dst, ctrl)                                \
    {                                                           \
        volatile u32 *dma = (volatile u32 *)0x040000D4;         \
        dma[0] = (u32)(src);                                    \
        dma[1] = (u32)(dst);                                    \
        dma[2] = (ctrl);                                        \
        dma[2];                                                 \
    }

void sub_08070058(u16 *oamIndex, u16 *tileNum, u16 *vramOffset)
{
    u8 i;
    DMA3_SET(gUnk_0854337C, &gUnk_03000EA0[*oamIndex], 0x84000002);
    DMA3_SET(gUnk_08543384 + gUnk_03000720.a * 0x400, 0x06010000 + *vramOffset, 0x84000100);
    gUnk_03000EA0[*oamIndex].tileNum += *tileNum;
    gUnk_03000EA0[*oamIndex].hFlip = 1;
    gUnk_03000EA0[*oamIndex].paletteNum = 0;
    gUnk_03000EA0[*oamIndex].x = gUnk_03000720.x - (gUnk_030012A0 >> 1);
    gUnk_03000EA0[*oamIndex].y = (gUnk_030019AC->y >> 8) - (gUnk_03001710 >> 1);
    (*oamIndex)++;
    *tileNum += 0x20;
    *vramOffset += 0x400;
    for (i = 0; i < gUnk_03001BC8; i++) {
        DMA3_SET(gUnk_085BD588, &gUnk_03000EA0[*oamIndex], 0x84000002);
        DMA3_SET(gUnk_085BD590 + gUnk_03000728[i].a * 0x100, 0x06010000 + *vramOffset, 0x84000040);
        gUnk_03000EA0[*oamIndex].tileNum += *tileNum;
        gUnk_03000EA0[*oamIndex].hFlip = 1;
        gUnk_03000EA0[*oamIndex].paletteNum = 15;
        gUnk_03000EA0[*oamIndex].x = gUnk_03000728[i].x - (gUnk_030012A0 >> 1);
        gUnk_03000EA0[*oamIndex].y = (gUnk_03001BB0[i]->y >> 8) - (gUnk_03001710 >> 1);
        (*oamIndex)++;
        *tileNum += 8;
        *vramOffset += 0x100;
    }
}
