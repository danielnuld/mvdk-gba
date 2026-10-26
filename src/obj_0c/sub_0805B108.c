#include "player.h"

extern s32 gUnk_030009C4;
extern u8 gUnk_0300042E;
extern s16 gUnk_03000440;
extern s32 gUnk_03000448;
extern s16 gUnk_030012A0;
extern s16 gUnk_03001710;
extern struct Player *gUnk_030019AC;
extern struct OamData gUnk_03000EA0[];
extern const u8 gUnk_0854337C[];
extern const u8 gUnk_08543384[];
extern const u8 gUnk_0851F560[];
extern const u8 gUnk_0851F568[];

#define DMA3_SET(src, dst, ctrl)                                \
    {                                                           \
        volatile u32 *dma = (volatile u32 *)0x040000D4;         \
        dma[0] = (u32)(src);                                    \
        dma[1] = (u32)(dst);                                    \
        dma[2] = (ctrl);                                        \
        dma[2];                                                 \
    }

void sub_0805B108(u16 *oamIndex, u16 *tileNum, u16 *vramOffset)
{
    if (gUnk_030009C4 == 0x1F)
        return;
    if (gUnk_0300042E == 1) {
        DMA3_SET(gUnk_0854337C, &gUnk_03000EA0[*oamIndex], 0x84000002);
        DMA3_SET(gUnk_08543384 + gUnk_03000440 * 0x400, 0x06010000 + *vramOffset, 0x84000100);
        gUnk_03000EA0[*oamIndex].tileNum += *tileNum;
        gUnk_03000EA0[*oamIndex].hFlip = 1;
        gUnk_03000EA0[*oamIndex].paletteNum = 0;
        gUnk_03000EA0[*oamIndex].x = (gUnk_03000448 >> 8) - (gUnk_030012A0 >> 1);
        gUnk_03000EA0[*oamIndex].y = (gUnk_030019AC->y >> 8) - (gUnk_03001710 >> 1);
        (*oamIndex)++;
        *tileNum += 0x20;
        *vramOffset += 0x400;
    } else if (gUnk_0300042E == 2) {
        DMA3_SET(gUnk_0851F560, &gUnk_03000EA0[*oamIndex], 0x84000002);
        DMA3_SET(gUnk_0851F568 + gUnk_03000440 * 0x400, 0x06010000 + *vramOffset, 0x84000100);
        gUnk_03000EA0[*oamIndex].tileNum += *tileNum;
        gUnk_03000EA0[*oamIndex].hFlip = 1;
        gUnk_03000EA0[*oamIndex].paletteNum = 0;
        gUnk_03000EA0[*oamIndex].x = (gUnk_03000448 >> 8) - (gUnk_030012A0 >> 1);
        gUnk_03000EA0[*oamIndex].y = (gUnk_030019AC->y >> 8) - (gUnk_03001710 >> 1);
        (*oamIndex)++;
        *tileNum += 0x20;
        *vramOffset += 0x400;
    }
}
